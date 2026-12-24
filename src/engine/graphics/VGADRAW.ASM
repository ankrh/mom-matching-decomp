; Segment at file offset 0xB9C0, written in assembly (ASSEMBLY.md: files written in assembly).
; Drawing primitives for unchained 320x200 256-colour mode: a filled rectangle, a pixel, solid
; and patterned lines, rectangles remapped through a colour table (shaded or greyed), and
; rectangles filled with a dithered colour cycle or with two-colour noise.
;
; Video memory is addressed as in FONT.ASM: row y of the page that draw_page_seg points at starts at
; segment draw_page_seg + y * VGA_ROW_PARAS, and pixel x of it is at byte x / 4 in plane x mod 4. The
; routines write a plane at a time through the sequencer's map mask; the remaps also read one
; through the graphics controller's read map. None of them clips: the caller passes points on
; the screen, and x1 <= x2, y1 <= y2 for the rectangles.
;
; A `db 90h` after a forward `jmp short` is the nop that TASM's single pass leaves where it had
; reserved a near jump.

        INCLUDE HARDWARE.INC

; 8.8 fixed point, which the lines and the colour-cycle fills step in
FIX_ONE         EQU     100h                    ; 1.0
FIX_HALF        EQU     80h                     ; 0.5

; Positions in the colour cycle: the bits of a position's whole part that are kept before it is
; reduced below the cycle's length (color_cycle holds 64 bytes)
CYCLE_MASK      EQU     3Fh

; Next_Random_Register: the state that a state of 0, which the shift register would never leave,
; is replaced by
LFSR_RESTART    EQU     35C8h

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _draw_page_seg:WORD                    ; segment the drawing routines write to
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
        EXTRN   _palette_seg:WORD                    ; segment of the shadow palette, DAC_BYTES bytes
        EXTRN   _grey_remap_seg:WORD                    ; segment of Greyscale_Rectangle's grey remap table, 256 bytes
        EXTRN   _left_plane_masks:WORD                    ; map-mask bits of planes n to 3: a span's left byte
        EXTRN   _right_plane_masks:WORD                    ; map-mask bits of planes 0 to n: a span's right byte
        EXTRN   _plane_masks:WORD                    ; map-mask bit of plane n
        EXTRN   _color_cycle:WORD                    ; the colour cycle Build_Color_Cycle builds, 64 bytes
        EXTRN   _random_table:WORD                    ; 256 random bytes: dither offsets, noise masks
_DATA   ENDS

VGADRAW_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:VGADRAW_TEXT, DS:DGROUP
        PUBLIC  _VGA_Fill_Rectangle, _VGA_Draw_Pixel, _VGA_Draw_Line, _VGA_Draw_Pattern_Line, _Build_Color_Cycle
        PUBLIC  _Fill_Diagonal_Color_Cycle, _Next_Random_Register, _Remap_Rect_Colors, _Greyscale_Rectangle
        PUBLIC  _Fill_Vertical_Color_Bands
        PUBLIC  _Fill_Two_Color_Noise

; Variables in the code segment, which Remap_Rect_Colors and Greyscale_Rectangle reach through CS while DS points
; at their remap table: the rectangle's rows, and for each plane the first byte of its pixels in
; a row and how many bytes of it the row has
cs_rows LABEL WORD                              ; rows of the rectangle
        db      0, 0
cs_plane0_first LABEL WORD                      ; plane 0: first byte of a row
        db      0, 0
cs_plane0_bytes LABEL WORD                      ; plane 0: bytes per row
        db      0, 0
cs_plane1_first LABEL WORD                      ; plane 1: first byte of a row
        db      0, 0
cs_plane1_bytes LABEL WORD                      ; plane 1: bytes per row
        db      0, 0
cs_plane2_first LABEL WORD                      ; plane 2: first byte of a row
        db      0, 0
cs_plane2_bytes LABEL WORD                      ; plane 2: bytes per row
        db      0, 0
cs_plane3_first LABEL WORD                      ; plane 3: first byte of a row
        db      0, 0
cs_plane3_bytes LABEL WORD                      ; plane 3: bytes per row
        db      0, 0
cs_rows_left LABEL WORD                         ; rows left to remap in the current plane
        db      0, 0

; void far VGA_Fill_Rectangle(int x1, int y1, int x2, int y2, int colour)
;
; Fills the rectangle from (x1, y1) to (x2, y2), both included, on the page that draw_page_seg
; points at with colour (its low byte).
;
; It goes a byte column at a time: the left and right edge bytes with the planes of their pixels
; selected, and the bytes between with all four, a row at a time. A rectangle within one byte
; column is written once, with the planes of both edges.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK. Local rows holds the rows; the slot above
; it is unused.
_VGA_Fill_Rectangle PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, colour:WORD
        LOCAL   unused_slot:WORD, rows:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    ds
        push    di
        push    si
        push    es

        ; Point the sequencer's index at the map mask, for the plane selections below
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; x1 and x2 in different byte columns: fill_columns
        mov     ax, word ptr x2
        mov     bx, word ptr x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        cmp     ax, bx
        jne     fill_columns

        ; One byte column: select planes x1 mod 4 to 3 that are also planes 0 to x2 mod 4
        mov     di, ax
        mov     si, offset DGROUP:_left_plane_masks
        mov     ax, word ptr x1
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        mov     bl, al
        mov     si, offset DGROUP:_right_plane_masks
        mov     ax, word ptr x2
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        and     bl, al
        mov     dx, SC_DATA
        mov     al, bl
        out     dx, al

        ; CX = rows; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr y1
        mov     dx, ax
        mov     cx, word ptr y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Fill the byte down the rows
        mov     al, byte ptr colour
fill_one_column_row:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    fill_one_column_row
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret

fill_columns:
        ; Several byte columns: rows = y2 - y1 + 1; ES = segment of row y1
        mov     dx, word ptr y2
        mov     bx, word ptr y1
        sub     dx, bx
        inc     dx
        mov     word ptr rows, dx
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Left edge, byte x1 / 4: select planes x1 mod 4 to 3, fill it down the rows
        mov     di, word ptr x1
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_left_plane_masks
        mov     al, byte ptr [bx]
        mov     dx, SC_DATA
        out     dx, al
        mov     cx, word ptr rows
        mov     al, byte ptr colour
fill_left_edge_row:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    fill_left_edge_row

        ; Right edge, byte x2 / 4: select planes 0 to x2 mod 4, fill it down the rows
        mov     di, word ptr x2
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_right_plane_masks
        mov     al, byte ptr [bx]
        mov     dx, SC_DATA
        out     dx, al
        mov     cx, word ptr rows
        mov     al, byte ptr colour
fill_right_edge_row:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    fill_right_edge_row

        ; Select all four planes for the bytes between the edges
        mov     al, SC_MAP_ALL
        mov     dx, SC_DATA
        out     dx, al

        ; BX = bytes between the edges; none: done
        mov     bx, word ptr x2
        shr     bx, 1
        shr     bx, 1
        mov     ax, word ptr x1
        shr     ax, 1
        shr     ax, 1
        sub     bx, ax
        dec     bx
        je      fill_done

        ; DI = the first of them in row y1, DX = from past a row's last to the next row's first,
        ; SI = rows
        mov     di, ax
        inc     di
        mov     dx, VGA_ROW_BYTES
        sub     dx, bx
        mov     si, word ptr rows
        mov     al, byte ptr colour
fill_inner_row:
        ; Fill a row of them, four pixels a byte
        mov     cx, bx
        rep stosb
        add     di, dx
        dec     si
        jne     fill_inner_row
fill_done:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_VGA_Fill_Rectangle ENDP

; void far VGA_Draw_Pixel(int x, int y, int colour)
;
; Sets pixel (x, y) of the page that draw_page_seg points at to colour (its low byte).
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX and DX; saves DI and ES.
; Leaves the sequencer's index at SC_MAP_MASK and the pixel's plane selected.
_VGA_Draw_Pixel PROC FAR
        ARG     x:WORD, y:WORD, colour:WORD
        push    bp
        mov     bp, sp
        push    di
        push    es

        ; DI = byte x / 4; AH = map-mask bit of plane x mod 4
        mov     bx, word ptr x
        mov     di, bx
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_plane_masks
        mov     ah, byte ptr [bx]

        ; Select that plane for writing
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al

        ; ES = segment of row y: draw_page_seg + y * VGA_ROW_PARAS
        mov     ax, word ptr y
        mov     dx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Write the pixel
        mov     al, byte ptr colour
        stosb
        pop     es
        pop     di
        pop     bp
        ret
_VGA_Draw_Pixel ENDP

; void far VGA_Draw_Line(int x1, int y1, int x2, int y2, int colour)
;
; Draws a line of colour (its low byte) from (x1, y1) to (x2, y2), both ends included, on the page
; that draw_page_seg points at.
;
; It swaps the ends in its own argument slots so that it runs left to right, then steps a pixel
; along the longer axis and along the shorter one in 8.8 fixed point, from one half, so that it
; rounds. It selects a plane again only when x moves.
;
; Returns nothing. Changes AX, BX, CX and DX; saves ES, DS, SI and DI. Leaves the sequencer's
; index at SC_MAP_MASK. Locals: y_step and x_step, the steps per pixel in 8.8 fixed point;
; pixels_left; row_step, the segment step a row down or up; the fifth slot is unused.
_VGA_Draw_Line PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, colour:WORD
        LOCAL   y_step:WORD, pixels_left:WORD, x_step:WORD, row_step:WORD, unused_slot:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Run left to right: swap the ends if x2 < x1
        mov     ax, word ptr x2
        cmp     ax, word ptr x1
        jns     line_deltas
        mov     si, ax
        mov     ax, word ptr x1
        mov     word ptr x2, ax
        mov     word ptr x1, si
        mov     si, word ptr y2
        mov     ax, word ptr y1
        mov     word ptr y2, ax
        mov     word ptr y1, si
line_deltas:
        ; CX = x2 - x1; DX = |y2 - y1|, and the row step down, or up if y2 < y1
        mov     ax, word ptr x1
        mov     bx, word ptr y1
        mov     cx, word ptr x2
        mov     dx, word ptr y2
        sub     cx, ax
        sub     dx, bx
        mov     word ptr row_step, VGA_ROW_PARAS
        jns     line_steps
        neg     dx
        mov     word ptr row_step, -VGA_ROW_PARAS
line_steps:
        ; Steep: |dy| + 1 pixels, a row each, x step = (x2 - x1) * 100h / |dy|
        cmp     cx, dx
        jns     line_flat
        inc     dx
        mov     word ptr pixels_left, dx
        mov     word ptr y_step, FIX_ONE
        dec     dx
        je      line_start                      ; never: |dy| > x2 - x1 >= 0 here
        mov     bx, dx
        mov     ah, cl                          ; DX:AX = (x2 - x1) * 100h
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr x_step, ax
        jmp     short line_start
        db      90h
line_flat:
        ; Flat: x2 - x1 + 1 pixels, a column each, y step = |dy| * 100h / (x2 - x1); a single
        ; point needs no steps
        inc     cx
        mov     word ptr pixels_left, cx
        dec     cx
        je      line_start
        mov     word ptr x_step, FIX_ONE
        mov     ah, dl                          ; DX:AX = |dy| * 100h
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr y_step, ax
line_start:
        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     bx, word ptr y1
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = byte x1 / 4; AH = map-mask bit of plane x1 mod 4; AL = the colour
        mov     cx, word ptr x1
        mov     ax, cx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        and     cx, VGA_PLANES - 1
        mov     ax, SC_MAP_PLANE0
        shl     ax, cl
        mov     ah, al
        mov     al, byte ptr colour

        ; BX, CX = the fractions of x and y
        mov     bx, FIX_HALF
        mov     cx, FIX_HALF

        ; Select plane x1 mod 4 for writing (SI keeps AX)
        mov     si, ax
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        mov     ax, si
        jmp     short line_plot
        db      90h
line_next_pixel:
        ; Step x; on a whole pixel, the next plane, or plane 0 of the next byte after plane 3
        add     bx, word ptr x_step
        cmp     bh, 0
        je      line_step_y
        xor     bh, bh
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      line_select_plane
        mov     ah, SC_MAP_PLANE0
        inc     di
line_select_plane:
        ; Select the new plane for writing (SI keeps AX)
        mov     si, ax
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     ax, si
line_step_y:
        ; Step y; on a whole pixel, ES moves a row down or up
        add     cx, word ptr y_step
        cmp     ch, 0
        je      line_plot
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr row_step
        mov     es, dx
line_plot:
        ; Plot the pixel, until the last
        mov     byte ptr es:[di], al
        dec     word ptr pixels_left
        jne     line_next_pixel
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Draw_Line ENDP

; void far VGA_Draw_Pattern_Line(int x1, int y1, int x2, int y2, char *pattern, int len, int phase)
;
; Draws the line from (x1, y1) to (x2, y2) on the page that draw_page_seg points at in the len
; colours of pattern, a colour a pixel from colour phase on, leaving a pixel of colour 0 as it is.
;
; It steps as VGA_Draw_Line does. Pattern is a near pointer into DS; phase must be below len. After
; the pattern's last colour it starts again from its first. When x2 < x1 the ends are swapped, so
; that the pattern starts at (x2, y2).
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI
; and DI. Leaves the sequencer's index at SC_MAP_MASK. Locals as VGA_Draw_Line's, and
; pattern_end, the offset just past the pattern; the fifth slot is unused.
_VGA_Draw_Pattern_Line PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, pattern:WORD, len:WORD, phase:WORD
        LOCAL   y_step:WORD, pixels_left:WORD, x_step:WORD, row_step:WORD, unused_slot:WORD, \
                pattern_end:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Run left to right: swap the ends if x2 < x1
        mov     ax, word ptr x2
        cmp     ax, word ptr x1
        jns     pline_deltas
        mov     si, ax
        mov     ax, word ptr x1
        mov     word ptr x2, ax
        mov     word ptr x1, si
        mov     si, word ptr y2
        mov     ax, word ptr y1
        mov     word ptr y2, ax
        mov     word ptr y1, si
pline_deltas:
        ; CX = x2 - x1; DX = |y2 - y1|, and the row step down, or up if y2 < y1
        mov     ax, word ptr x1
        mov     bx, word ptr y1
        mov     cx, word ptr x2
        mov     dx, word ptr y2
        sub     cx, ax
        sub     dx, bx
        mov     word ptr row_step, VGA_ROW_PARAS
        jns     pline_steps
        neg     dx
        mov     word ptr row_step, -VGA_ROW_PARAS
pline_steps:
        ; Steep: |dy| + 1 pixels, a row each, x step = (x2 - x1) * 100h / |dy|
        cmp     cx, dx
        jns     pline_flat
        inc     dx
        mov     word ptr pixels_left, dx
        mov     word ptr y_step, FIX_ONE
        dec     dx
        je      pline_start                     ; never: |dy| > x2 - x1 >= 0 here
        mov     bx, dx
        mov     ah, cl                          ; DX:AX = (x2 - x1) * 100h
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr x_step, ax
        jmp     short pline_start
        db      90h
pline_flat:
        ; Flat: x2 - x1 + 1 pixels, a column each, y step = |dy| * 100h / (x2 - x1); a single
        ; point needs no steps
        inc     cx
        mov     word ptr pixels_left, cx
        dec     cx
        je      pline_start
        mov     word ptr x_step, FIX_ONE
        mov     ah, dl                          ; DX:AX = |dy| * 100h
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr y_step, ax
pline_start:
        ; SI = the pattern's colour at phase; its end
        mov     ax, word ptr pattern
        mov     si, ax
        add     si, word ptr phase
        add     ax, word ptr len
        mov     word ptr pattern_end, ax

        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     bx, word ptr y1
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = byte x1 / 4; AH = map-mask bit of plane x1 mod 4
        mov     cx, word ptr x1
        mov     ax, cx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        and     cx, VGA_PLANES - 1
        mov     ax, SC_MAP_PLANE0
        shl     ax, cl
        mov     ah, al

        ; BX, CX = the fractions of x and y
        mov     bx, FIX_HALF
        mov     cx, FIX_HALF

        ; Select plane x1 mod 4 for writing
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        jmp     short pline_plot
        db      90h
pline_next_pixel:
        ; Step x; on a whole pixel, the next plane, or plane 0 of the next byte after plane 3
        add     bx, word ptr x_step
        cmp     bh, 0
        je      pline_step_y
        xor     bh, bh
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      pline_select_plane
        mov     ah, SC_MAP_PLANE0
        inc     di
pline_select_plane:
        ; Select the new plane for writing
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
pline_step_y:
        ; Step y; on a whole pixel, ES moves a row down or up
        add     cx, word ptr y_step
        cmp     ch, 0
        je      pline_plot
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr row_step
        mov     es, dx
pline_plot:
        ; Plot the pattern's next colour, unless it is 0
        lodsb
        cmp     al, 0
        je      pline_next_colour
        mov     byte ptr es:[di], al
pline_next_colour:
        ; Past the pattern's end: from its start again (pline_wrap); until the last pixel
        cmp     si, word ptr pattern_end
        je      pline_wrap
        dec     word ptr pixels_left
        jne     pline_next_pixel
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
pline_wrap:
        mov     si, word ptr pattern
        dec     word ptr pixels_left
        jne     pline_next_pixel
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Draw_Pattern_Line ENDP

; void far Build_Color_Cycle(/* DX = colours, BX = count */)
;
; Builds in color_cycle the colour cycle that Fill_Diagonal_Color_Cycle and Fill_Vertical_Color_Bands
; draw: a run of count colours and then the same run backwards, 2 * count bytes.
;
; Takes its arguments in registers, not on the stack. A DX of 100h or more is the near offset in
; DS of the run's colours; a DX below 100h makes the run the colours DX, DX + 1, ..., DX + BX - 1.
; BX, the count, must be 1 to 32, since color_cycle holds 64 bytes, and DS must be DGROUP.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, CX, SI and DI; saves BX, DX
; and ES.
_Build_Color_Cycle PROC FAR
        ; ES:DI = color_cycle
        push    es
        mov     ax, ds
        mov     es, ax
        mov     di, offset DGROUP:_color_cycle
        cmp     dx, 100h
        jb      cycle_from_colour

        ; DX an offset: copy the run, then from its last colour back to its first
        mov     si, dx
        mov     cx, bx
        rep movsb
        dec     si
        mov     cx, bx
cycle_copy_back:
        movsb
        sub     si, 2
        loop    cycle_copy_back
        pop     es
        ret

cycle_from_colour:
        ; DX a colour: the colours from it up, a byte each
        mov     al, dl
        mov     cx, bx
cycle_count_up:
        stosb
        inc     al
        loop    cycle_count_up

        ; Then from the last of them back down to DX (SI is stepped as in the copy above, to
        ; no effect)
        dec     al
        dec     si
        mov     cx, bx
cycle_count_down:
        stosb
        sub     si, 2
        dec     al
        loop    cycle_count_down
        pop     es
        ret
_Build_Color_Cycle ENDP

; void far Fill_Diagonal_Color_Cycle(int x1, int y1, int x2, int y2, int colours, int count, int scale,
;                    int seed)
;
; Fills the rectangle from (x1, y1) to (x2, y2) on the page that draw_page_seg points at with
; diagonal bands of a colour cycle, dithered (mode 7 of Draw_Rectangle_Effect).
;
; Build_Color_Cycle builds the cycle in color_cycle from colours and count: 2 * count entries. A
; pixel's position in it, in 8.8 fixed point, moves on by count * scale / 2 entries across the
; width and as much down the height, plus twice a byte of the random table random_table, read in
; turn from byte seed (its low byte) on. Its whole part, masked to 0-3Fh and then reduced below
; 2 * count, picks the entry. It fills a column at a time, selecting its plane once.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI
; and DI. Leaves the sequencer's index at SC_MAP_MASK. Locals: col_step and row_step, the steps of
; the position a column right and a row down; col_pos, the column's position, and pos, the
; pixel's; rows; cols_left, the columns left to fill; plane_mask, the map-mask bit of the column's
; plane; col_byte, the column's byte in a row; rand_index, the next byte of random_table (0-255);
; cycle_len, the entries in the cycle.
_Fill_Diagonal_Color_Cycle PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, colours:WORD, count:WORD, scale:WORD, seed:WORD
        LOCAL   col_step:WORD, row_step:WORD, col_pos:WORD, pos:WORD, rows:WORD, cols_left:WORD, \
                plane_mask:WORD, col_byte:WORD, rand_index:WORD, cycle_len:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; Cycle length = 2 * count; the first byte of random_table = seed
        mov     ax, word ptr count
        shl     ax, 1
        mov     word ptr cycle_len, ax
        mov     ax, word ptr seed
        xor     ah, ah
        mov     word ptr rand_index, ax

        ; Build the cycle in color_cycle
        mov     bx, word ptr count
        mov     dx, word ptr colours
        call    _Build_Color_Cycle

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Column step = count * 80h * scale / width
        mov     bx, word ptr x2
        sub     bx, word ptr x1
        inc     bx
        mov     cx, FIX_HALF
        mov     ax, word ptr count
        mul     cx
        mov     cx, word ptr scale
        mul     cx
        div     bx
        mov     word ptr col_step, ax

        ; Row step = count * 80h * scale / height
        mov     bx, word ptr y2
        sub     bx, word ptr y1
        inc     bx
        mov     cx, FIX_HALF
        mov     ax, word ptr count
        mul     cx
        mov     cx, word ptr scale
        mul     cx
        div     bx
        mov     word ptr row_step, ax

        ; Position 0; columns = width, rows = height
        mov     word ptr col_pos, 0
        mov     ax, word ptr x2
        sub     ax, word ptr x1
        inc     ax
        mov     word ptr cols_left, ax
        mov     ax, word ptr y2
        sub     ax, word ptr y1
        inc     ax
        mov     word ptr rows, ax

        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr y1
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; The first column: byte x1 / 4, map-mask bit of plane x1 mod 4
        mov     cx, word ptr x1
        mov     bx, cx
        shr     bx, 1
        shr     bx, 1
        mov     word ptr col_byte, bx
        mov     al, SC_MAP_PLANE0
        and     cx, VGA_PLANES - 1
        je      diag_first_mask
        shl     al, cl
diag_first_mask:
        xor     ah, ah
        mov     word ptr plane_mask, ax
        mov     bx, offset DGROUP:_color_cycle  ; BX = the cycle, for the whole fill
        jmp     short diag_column
        db      90h
diag_next_column:
        ; Next column: the next plane, or plane 0 of the next byte after plane 3
        mov     al, byte ptr plane_mask
        shl     al, 1
        cmp     al, SC_MAP_PLANE3 + 1
        js      diag_column
        mov     al, SC_MAP_PLANE0
        inc     word ptr col_byte
diag_column:
        ; Select the column's plane for writing; DI = its byte in row y1
        mov     byte ptr plane_mask, al
        mov     di, word ptr col_byte
        mov     dx, SC_DATA
        out     dx, al

        ; Move the column's position on; its pixels' positions start from it
        mov     ax, word ptr col_pos
        add     ax, word ptr col_step
        mov     word ptr col_pos, ax
        mov     word ptr pos, ax
        mov     cx, word ptr rows
diag_next_pixel:
        ; Move the position on a row; DX = it plus twice the next byte of random_table
        mov     dx, word ptr pos
        add     dx, word ptr row_step
        mov     word ptr pos, dx
        mov     si, word ptr rand_index
        inc     byte ptr rand_index             ; wraps within the table's 256 bytes
        add     si, offset DGROUP:_random_table
        lodsb
        xor     ah, ah
        shl     ax, 1
        add     dx, ax

        ; AX = its whole part, 0-3Fh, reduced below the cycle's length
        mov     al, dh
        and     ax, CYCLE_MASK
diag_reduce:
        cmp     ax, word ptr cycle_len
        js      diag_copy
        sub     ax, word ptr cycle_len
        jmp     short diag_reduce
diag_copy:
        ; Copy that entry of the cycle to the pixel; a row down
        add     ax, bx
        mov     si, ax
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    diag_next_pixel

        ; Until the last column
        dec     word ptr cols_left
        jne     diag_next_column
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Fill_Diagonal_Color_Cycle ENDP

; unsigned far Next_Random_Register(/* AX = state */)
;
; Steps the random generator of Fill_Two_Color_Noise and Dissolve_Bitmap, a 16-bit shift register,
; eight times from state AX and returns its new state.
;
; Takes its argument in AX, not on the stack. Each step shifts the register right, with bits 0, 1,
; 2, 4, 6 and 15 XORed together as the new bit 15. A state of 0, which would stay 0, is replaced
; by LFSR_RESTART (35C8h) first.
;
; Returns the new state in AX. Changes AX and the flags; saves BX, CX and DX. The byte after it,
; CBh (retf), is never reached.
_Next_Random_Register PROC FAR
        push    bx
        push    cx
        push    dx
        cmp     ax, 0
        je      lfsr_zero
lfsr_run:
        mov     cx, 8
lfsr_step:
        ; Bit 0 of AX = bits 0, 1, 2, 4, 6 and 15 of the state XORed (DX keeps the state)
        mov     dx, ax
        mov     bx, ax
        shr     bx, 1
        xor     ax, bx                          ; ^ bit 1
        shr     bx, 1
        xor     ax, bx                          ; ^ bit 2
        shr     bx, 1
        shr     bx, 1
        xor     ax, bx                          ; ^ bit 4
        shr     bx, 1
        shr     bx, 1
        xor     ax, bx                          ; ^ bit 6
        shr     bx, 1
        xor     al, bh                          ; ^ bit 15, bit 0 of the state shifted right 7

        ; Shift that bit into the state from the top
        shr     ax, 1
        rcr     dx, 1
        mov     ax, dx
        loop    lfsr_step
        pop     dx
        pop     cx
        pop     bx
        ret
lfsr_zero:
        mov     ax, LFSR_RESTART
        jmp     short lfsr_run
        db      0CBh                            ; a retf that is never reached
_Next_Random_Register ENDP

; void far Remap_Rect_Colors(int x1, int y1, int x2, int y2, int remap_table)
;
; Remaps the rectangle from (x1, y1) to (x2, y2) on the page that draw_page_seg points at through
; colour-remap table remap_table (0-23) of remap_tables_seg: a pixel of colour c becomes byte c of
; the table (modes 3 and 15 of Draw_Rectangle_Effect, which shade and tint).
;
; It works a plane at a time, selecting it for both reading (the read map) and writing (the map
; mask), and reads, looks up and writes back each of the plane's bytes in the rectangle. It keeps
; the planes' spans in the CS variables cs_rows to cs_rows_left, since DS points at the table.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK and the graphics controller's at
; GC_READ_MAP, both with plane 3 selected.
_Remap_Rect_Colors PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, remap_table:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es

        ; Each plane's bytes per row = x2 / 4 - x1 / 4 + 1, trimmed at the edges below
        mov     ax, word ptr x2
        mov     bx, word ptr x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        sub     ax, bx
        inc     ax
        mov     word ptr cs:cs_plane0_bytes, ax
        mov     word ptr cs:cs_plane1_bytes, ax
        mov     word ptr cs:cs_plane2_bytes, ax
        mov     word ptr cs:cs_plane3_bytes, ax

        ; Each plane's first byte = x1 / 4
        mov     bx, word ptr x1
        mov     ax, bx
        shr     ax, 1
        shr     ax, 1
        mov     word ptr cs:cs_plane0_first, ax
        mov     word ptr cs:cs_plane1_first, ax
        mov     word ptr cs:cs_plane2_first, ax
        mov     word ptr cs:cs_plane3_first, ax

        ; Left edge: the planes below x1 mod 4 start a byte later, with a byte fewer (each case
        ; falls through to the lower planes)
        and     bx, VGA_PLANES - 1
        cmp     bx, 0
        je      remap_right_edge
        cmp     bx, 1
        je      remap_left_plane0
        cmp     bx, 2
        je      remap_left_plane1
        inc     word ptr cs:cs_plane2_first
        dec     word ptr cs:cs_plane2_bytes
remap_left_plane1:
        inc     word ptr cs:cs_plane1_first
        dec     word ptr cs:cs_plane1_bytes
remap_left_plane0:
        inc     word ptr cs:cs_plane0_first
        dec     word ptr cs:cs_plane0_bytes
remap_right_edge:
        ; Right edge: the planes above x2 mod 4 have a byte fewer (each case falls through to
        ; the higher planes)
        mov     bx, word ptr x2
        and     bx, VGA_PLANES - 1
        cmp     bx, 3
        je      remap_rows
        cmp     bx, 2
        je      remap_right_plane3
        cmp     bx, 1
        je      remap_right_plane2
        dec     word ptr cs:cs_plane1_bytes
remap_right_plane2:
        dec     word ptr cs:cs_plane2_bytes
remap_right_plane3:
        dec     word ptr cs:cs_plane3_bytes
remap_rows:
        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS (CX, the rows, goes unused)
        mov     ax, word ptr y1
        mov     dx, ax
        mov     cx, word ptr y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Rows = y2 - y1 + 1
        mov     dx, word ptr y2
        mov     bx, word ptr y1
        sub     dx, bx
        inc     dx
        mov     word ptr cs:cs_rows, dx

        ; DS = segment of remap table n: remap_tables_seg + n * 16 paragraphs
        mov     ax, word ptr remap_table
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        add     ax, word ptr _remap_tables_seg
        mov     ds, ax

        ; Plane 0: select it for writing and for reading
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE0
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 0
        out     dx, al

        ; SI = DI = its first byte in row y1, DX = its bytes per row; none: next plane
        mov     di, word ptr cs:cs_plane0_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane0_bytes
        cmp     dx, 0
        jbe     remap_plane1
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
remap_plane0_row:
        mov     cx, dx
remap_plane0_byte:
        ; Read a pixel, write back its colour from the table
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    remap_plane0_byte

        ; On to the row below
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     remap_plane0_row
remap_plane1:
        ; Plane 1, as plane 0 (the load into AX goes unused)
        mov     ax, word ptr cs:cs_plane1_bytes
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE1
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 1
        out     dx, al
        mov     di, word ptr cs:cs_plane1_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane1_bytes
        cmp     dx, 0
        jbe     remap_plane2
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
remap_plane1_row:
        mov     cx, dx
remap_plane1_byte:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    remap_plane1_byte
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     remap_plane1_row
remap_plane2:
        ; Plane 2, as plane 0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE2
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 2
        out     dx, al
        mov     di, word ptr cs:cs_plane2_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane2_bytes
        cmp     dx, 0
        jbe     remap_plane3
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
remap_plane2_row:
        mov     cx, dx
remap_plane2_byte:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    remap_plane2_byte
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     remap_plane2_row
remap_plane3:
        ; Plane 3, as plane 0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE3
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 3
        out     dx, al
        mov     di, word ptr cs:cs_plane3_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane3_bytes
        cmp     dx, 0
        jbe     remap_done
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
remap_plane3_row:
        mov     cx, dx
remap_plane3_byte:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    remap_plane3_byte
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     remap_plane3_row
remap_done:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_Remap_Rect_Colors ENDP

; void far Greyscale_Rectangle(int x1, int y1, int x2, int y2, int base_colour)
;
; Turns the rectangle from (x1, y1) to (x2, y2) on the page that draw_page_seg points at into
; shades of grey, the 16 colours from base_colour on (mode 16 of Draw_Rectangle_Effect).
;
; It first builds in segment grey_remap_seg a remap table that sends each colour to base_colour
; plus its brightness in the shadow palette (palette_seg), (red * 1.5 + green * 1.5 + blue) / 16,
; 0-15, each half rounded down; then it remaps the rectangle through the table a plane at a time,
; as Remap_Rect_Colors does, with the planes' spans in cs_rows to cs_rows_left.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK and the graphics controller's at
; GC_READ_MAP, both with plane 3 selected.
_Greyscale_Rectangle PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, base_colour:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds                              ; DS again, for the palette's segment below

        ; DX = base_colour; DS:SI = the shadow palette, ES:DI = the grey table, a byte per colour
        mov     dx, word ptr base_colour
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, DAC_ENTRIES
        xor     ah, ah
grey_next_colour:
        ; BX = red * 1.5 + green * 1.5 + blue, 0-251
        xor     bx, bx
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax

        ; The colour's grey: base_colour + BX / 16
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        add     bx, dx
        mov     al, bl
        stosb
        loop    grey_next_colour
        pop     ds

        ; Each plane's bytes per row = x2 / 4 - x1 / 4 + 1, trimmed at the edges below
        mov     ax, word ptr x2
        mov     bx, word ptr x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        sub     ax, bx
        inc     ax
        mov     word ptr cs:cs_plane0_bytes, ax
        mov     word ptr cs:cs_plane1_bytes, ax
        mov     word ptr cs:cs_plane2_bytes, ax
        mov     word ptr cs:cs_plane3_bytes, ax

        ; Each plane's first byte = x1 / 4
        mov     bx, word ptr x1
        mov     ax, bx
        shr     ax, 1
        shr     ax, 1
        mov     word ptr cs:cs_plane0_first, ax
        mov     word ptr cs:cs_plane1_first, ax
        mov     word ptr cs:cs_plane2_first, ax
        mov     word ptr cs:cs_plane3_first, ax

        ; Left edge: the planes below x1 mod 4 start a byte later, with a byte fewer (each case
        ; falls through to the lower planes)
        and     bx, VGA_PLANES - 1
        cmp     bx, 0
        je      grey_right_edge
        cmp     bx, 1
        je      grey_left_plane0
        cmp     bx, 2
        je      grey_left_plane1
        inc     word ptr cs:cs_plane2_first
        dec     word ptr cs:cs_plane2_bytes
grey_left_plane1:
        inc     word ptr cs:cs_plane1_first
        dec     word ptr cs:cs_plane1_bytes
grey_left_plane0:
        inc     word ptr cs:cs_plane0_first
        dec     word ptr cs:cs_plane0_bytes
grey_right_edge:
        ; Right edge: the planes above x2 mod 4 have a byte fewer (each case falls through to
        ; the higher planes)
        mov     bx, word ptr x2
        and     bx, VGA_PLANES - 1
        cmp     bx, 3
        je      grey_rows
        cmp     bx, 2
        je      grey_right_plane3
        cmp     bx, 1
        je      grey_right_plane2
        dec     word ptr cs:cs_plane1_bytes
grey_right_plane2:
        dec     word ptr cs:cs_plane2_bytes
grey_right_plane3:
        dec     word ptr cs:cs_plane3_bytes
grey_rows:
        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS (CX, the rows, goes unused)
        mov     ax, word ptr y1
        mov     dx, ax
        mov     cx, word ptr y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Rows = y2 - y1 + 1
        mov     dx, word ptr y2
        mov     bx, word ptr y1
        sub     dx, bx
        inc     dx
        mov     word ptr cs:cs_rows, dx

        ; DS = the grey table's segment
        mov     ax, word ptr _grey_remap_seg
        mov     ds, ax

        ; Plane 0: select it for writing and for reading
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE0
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 0
        out     dx, al

        ; SI = DI = its first byte in row y1, DX = its bytes per row; none: next plane
        mov     di, word ptr cs:cs_plane0_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane0_bytes
        cmp     dx, 0
        jbe     grey_plane1
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
grey_plane0_row:
        mov     cx, dx
grey_plane0_byte:
        ; Read a pixel, write back its colour from the table
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    grey_plane0_byte

        ; On to the row below
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     grey_plane0_row
grey_plane1:
        ; Plane 1, as plane 0 (the load into AX goes unused)
        mov     ax, word ptr cs:cs_plane1_bytes
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE1
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 1
        out     dx, al
        mov     di, word ptr cs:cs_plane1_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane1_bytes
        cmp     dx, 0
        jbe     grey_plane2
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
grey_plane1_row:
        mov     cx, dx
grey_plane1_byte:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    grey_plane1_byte
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     grey_plane1_row
grey_plane2:
        ; Plane 2, as plane 0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE2
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 2
        out     dx, al
        mov     di, word ptr cs:cs_plane2_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane2_bytes
        cmp     dx, 0
        jbe     grey_plane3
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
grey_plane2_row:
        mov     cx, dx
grey_plane2_byte:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    grey_plane2_byte
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     grey_plane2_row
grey_plane3:
        ; Plane 3, as plane 0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, SC_MAP_PLANE3
        out     dx, al
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, 3
        out     dx, al
        mov     di, word ptr cs:cs_plane3_first
        mov     si, di
        mov     dx, word ptr cs:cs_plane3_bytes
        cmp     dx, 0
        jbe     grey_done
        xor     bh, bh
        mov     ax, word ptr cs:cs_rows
        mov     word ptr cs:cs_rows_left, ax
grey_plane3_row:
        mov     cx, dx
grey_plane3_byte:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    grey_plane3_byte
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:cs_rows_left
        jne     grey_plane3_row
grey_done:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_Greyscale_Rectangle ENDP

; void far Fill_Vertical_Color_Bands(int x1, int y1, int x2, int y2, int colours, int count, int scale,
;                    int seed)
;
; Fills the rectangle from (x1, y1) to (x2, y2) on the page that draw_page_seg points at with
; vertical bands of a colour cycle, dithered (mode 5 of Draw_Rectangle_Effect).
;
; As Fill_Diagonal_Color_Cycle, with the cycle that Build_Color_Cycle builds in color_cycle from
; colours and count, but a pixel's position in it moves on by count * scale entries across the
; width and not at all down a column, plus twice a byte of the random table random_table, read in
; turn from byte seed (its low byte) on. Its whole part, masked to 0-3Fh and then reduced below
; 2 * count, picks the entry.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI
; and DI. Leaves the sequencer's index at SC_MAP_MASK. Locals as Fill_Diagonal_Color_Cycle's,
; without row_step and pos; three slots are unused.
_Fill_Vertical_Color_Bands PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, colours:WORD, count:WORD, scale:WORD, seed:WORD
        LOCAL   col_step:WORD, unused_slot:WORD, col_pos:WORD, unused_slot2:WORD, rows:WORD, \
                cols_left:WORD, plane_mask:WORD, col_byte:WORD, rand_index:WORD, \
                unused_slot3:WORD, cycle_len:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; Cycle length = 2 * count; the first byte of random_table = seed
        mov     ax, word ptr count
        shl     ax, 1
        mov     word ptr cycle_len, ax
        mov     ax, word ptr seed
        xor     ah, ah
        mov     word ptr rand_index, ax

        ; Build the cycle in color_cycle
        mov     bx, word ptr count
        mov     dx, word ptr colours
        call    _Build_Color_Cycle

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Column step = count * 100h * scale / width
        mov     bx, word ptr x2
        sub     bx, word ptr x1
        inc     bx
        mov     cx, FIX_ONE
        mov     ax, word ptr count
        mul     cx
        mov     cx, word ptr scale
        mul     cx
        div     bx
        mov     word ptr col_step, ax

        ; Position 0; columns = width, rows = height
        mov     word ptr col_pos, 0
        mov     ax, word ptr x2
        sub     ax, word ptr x1
        inc     ax
        mov     word ptr cols_left, ax
        mov     ax, word ptr y2
        sub     ax, word ptr y1
        inc     ax
        mov     word ptr rows, ax

        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr y1
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; The first column: byte x1 / 4, map-mask bit of plane x1 mod 4
        mov     cx, word ptr x1
        mov     bx, cx
        shr     bx, 1
        shr     bx, 1
        mov     word ptr col_byte, bx
        mov     al, SC_MAP_PLANE0
        and     cx, VGA_PLANES - 1
        je      bands_first_mask
        shl     al, cl
bands_first_mask:
        xor     ah, ah
        mov     word ptr plane_mask, ax
        mov     bx, offset DGROUP:_color_cycle  ; BX = the cycle, for the whole fill
        jmp     short bands_column
        db      90h
bands_next_column:
        ; Next column: the next plane, or plane 0 of the next byte after plane 3
        mov     al, byte ptr plane_mask
        shl     al, 1
        cmp     al, SC_MAP_PLANE3 + 1
        js      bands_column
        mov     al, SC_MAP_PLANE0
        inc     word ptr col_byte
bands_column:
        ; Select the column's plane for writing; DI = its byte in row y1
        mov     byte ptr plane_mask, al
        mov     di, word ptr col_byte
        mov     dx, SC_DATA
        out     dx, al

        ; Move the column's position on: DX, the same down the column
        mov     ax, word ptr col_pos
        add     ax, word ptr col_step
        mov     word ptr col_pos, ax
        mov     dx, ax
        mov     cx, word ptr rows
bands_next_pixel:
        ; AX = the position plus twice the next byte of random_table: its whole part, 0-3Fh
        mov     si, word ptr rand_index
        inc     byte ptr rand_index             ; wraps within the table's 256 bytes
        add     si, offset DGROUP:_random_table
        lodsb
        xor     ah, ah
        shl     ax, 1
        add     ax, dx
        mov     al, ah
        and     ax, CYCLE_MASK
bands_reduce:
        ; Reduced below the cycle's length
        cmp     ax, word ptr cycle_len
        js      bands_copy
        sub     ax, word ptr cycle_len
        jmp     short bands_reduce
bands_copy:
        ; Copy that entry of the cycle to the pixel; a row down
        add     ax, bx
        mov     si, ax
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    bands_next_pixel

        ; Until the last column
        dec     word ptr cols_left
        jne     bands_next_column
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Fill_Vertical_Color_Bands ENDP

; void far Fill_Two_Color_Noise(int x1, int y1, int x2, int y2, int colour_a, int colour_b,
;                    int unused_arg3, int seed)
;
; Fills the rectangle from (x1, y1) to (x2, y2) on the page that draw_page_seg points at with
; random noise of colour_a and colour_b (their low bytes; mode 13 of Draw_Rectangle_Effect).
;
; It writes each byte twice: all its pixels in colour_a, then in colour_b those whose plane bit is
; set in a byte of the random table random_table. The table is read in turn down the left edge's
; byte column, down the right edge's, and along each row of the bytes between, each from a start
; that the generator Next_Random_Register gives, seeded with seed. A rectangle within one byte
; column is filled with colour_a alone, with no noise. Unused_arg3, Draw_Rectangle_Effect's arg3,
; is not read.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK. Locals: rows; rand_state, the generator's
; state, whose low byte is a start in random_table; row_skip, from past a row's last inner byte to
; the next row's first; inner_bytes, the bytes between the edges; two slots are unused.
_Fill_Two_Color_Noise PROC FAR
        ARG     x1:WORD, y1:WORD, x2:WORD, y2:WORD, colour_a:WORD, colour_b:WORD, unused_arg3:WORD, \
                seed:WORD
        LOCAL   unused_slot:WORD, rows:WORD, rand_state:WORD, unused_slot2:WORD, row_skip:WORD, \
                inner_bytes:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    ds
        push    di
        push    si
        push    es

        ; The generator's first state, from the seed
        mov     ax, word ptr seed
        call    _Next_Random_Register
        mov     word ptr rand_state, ax

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; x1 and x2 in different byte columns: noise_columns
        mov     ax, word ptr x2
        mov     bx, word ptr x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        cmp     ax, bx
        jne     noise_columns

        ; One byte column: select planes x1 mod 4 to 3 that are also planes 0 to x2 mod 4
        mov     di, ax
        mov     si, offset DGROUP:_left_plane_masks
        mov     ax, word ptr x1
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        mov     bl, al
        mov     si, offset DGROUP:_right_plane_masks
        mov     ax, word ptr x2
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        and     bl, al
        mov     dx, SC_DATA
        mov     al, bl
        out     dx, al

        ; CX = rows; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr y1
        mov     dx, ax
        mov     cx, word ptr y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Fill the byte down the rows in colour_a alone
        mov     al, byte ptr colour_a
noise_one_column_row:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    noise_one_column_row
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret

noise_columns:
        ; Several byte columns: rows = y2 - y1 + 1; ES = segment of row y1
        mov     dx, word ptr y2
        mov     bx, word ptr y1
        sub     dx, bx
        inc     dx
        mov     word ptr rows, dx
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Left edge, byte x1 / 4: AH = planes x1 mod 4 to 3; BX = the start in random_table
        mov     di, word ptr x1
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_left_plane_masks
        mov     ah, byte ptr [bx]
        mov     bl, byte ptr rand_state
        xor     bh, bh
        mov     cx, word ptr rows
        mov     dx, SC_DATA
noise_left_row:
        ; Colour_a to the edge's planes, then colour_b to those of them in the random byte
        mov     al, ah
        out     dx, al
        mov     al, byte ptr colour_a
        stosb
        dec     di
        mov     al, byte ptr _random_table[bx]
        and     al, ah
        out     dx, al
        mov     al, byte ptr colour_b
        stosb

        ; A row down, the next random byte
        add     di, VGA_ROW_BYTES - 1
        inc     bl
        loop    noise_left_row

        ; The generator's next state
        mov     ax, word ptr rand_state
        call    _Next_Random_Register
        mov     word ptr rand_state, ax

        ; Right edge, byte x2 / 4: AH = planes 0 to x2 mod 4; BX = the start in random_table
        mov     di, word ptr x2
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_right_plane_masks
        mov     ah, byte ptr [bx]
        mov     bl, byte ptr rand_state
        xor     bh, bh
        mov     cx, word ptr rows
        mov     dx, SC_DATA
noise_right_row:
        ; Colour_a to the edge's planes, then colour_b to those of them in the random byte
        mov     al, ah
        out     dx, al
        mov     al, byte ptr colour_a
        stosb
        dec     di
        mov     al, byte ptr _random_table[bx]
        and     al, ah
        out     dx, al
        mov     al, byte ptr colour_b
        stosb

        ; A row down, the next random byte
        add     di, VGA_ROW_BYTES - 1
        inc     bl
        loop    noise_right_row

        ; The generator's next state
        mov     ax, word ptr rand_state
        call    _Next_Random_Register
        mov     word ptr rand_state, ax

        ; BX = bytes between the edges; none: done
        mov     bx, word ptr x2
        shr     bx, 1
        shr     bx, 1
        mov     ax, word ptr x1
        shr     ax, 1
        shr     ax, 1
        sub     bx, ax
        dec     bx
        je      noise_done

        ; DI = the first of them in row y1; their count and the skip to the next row; BX = the
        ; start in random_table; SI = rows
        mov     di, ax
        inc     di
        mov     dx, VGA_ROW_BYTES
        sub     dx, bx
        mov     word ptr row_skip, dx
        mov     word ptr inner_bytes, bx
        mov     bl, byte ptr rand_state
        xor     bh, bh
        mov     si, word ptr rows
        mov     dx, SC_DATA
noise_inner_row:
        mov     cx, word ptr inner_bytes
noise_inner_byte:
        ; Colour_a to all four planes, then colour_b to those in the random byte; the next byte
        mov     al, SC_MAP_ALL
        out     dx, al
        mov     al, byte ptr colour_a
        stosb
        dec     di
        mov     al, byte ptr _random_table[bx]
        and     al, SC_MAP_ALL
        out     dx, al
        mov     al, byte ptr colour_b
        stosb
        inc     bl
        loop    noise_inner_byte

        ; Next row, from a new start in random_table that the generator gives
        add     di, word ptr row_skip
        mov     ax, word ptr rand_state
        call    _Next_Random_Register
        mov     word ptr rand_state, ax
        mov     bl, al
        dec     si
        jne     noise_inner_row
noise_done:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_Fill_Two_Color_Noise ENDP

VGADRAW_TEXT ENDS
        END
