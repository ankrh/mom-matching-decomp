; Segment at file offset 0xB9C0, written in assembly (ASSEMBLY.md: TASM segments).
; Drawing primitives for unchained 320x200 256-colour mode: a filled rectangle, a pixel, solid
; and patterned lines, rectangles remapped through a colour table (shaded or greyed), and
; rectangles filled with a dithered colour cycle or with two-colour noise.
;
; Video memory is addressed as in S0DE20.ASM: row y of the page that draw_page_seg points at starts at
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

S0B9C0_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S0B9C0_TEXT, DS:DGROUP
        PUBLIC  _VGA_Fill_Rectangle, _VGA_Draw_Pixel, _VGA_Draw_Line, _VGA_Draw_Pattern_Line, _Build_Color_Cycle
        PUBLIC  _Fill_Diagonal_Color_Cycle, _Next_Random_Register, _Remap_Rect_Colors, _Greyscale_Rectangle, _Fill_Vertical_Color_Bands
        PUBLIC  _Fill_Two_Color_Noise

; Variables in the code segment, which Remap_Rect_Colors and Greyscale_Rectangle reach through CS while DS points
; at their remap table: the rectangle's rows, and for each plane the first byte of its pixels in
; a row and how many bytes of it the row has
L0B9CC LABEL BYTE                               ; rows of the rectangle
        db      0, 0
L0B9CE LABEL BYTE                               ; plane 0: first byte of a row
        db      0, 0
L0B9D0 LABEL BYTE                               ; plane 0: bytes per row
        db      0, 0
L0B9D2 LABEL BYTE                               ; plane 1: first byte of a row
        db      0, 0
L0B9D4 LABEL BYTE                               ; plane 1: bytes per row
        db      0, 0
L0B9D6 LABEL BYTE                               ; plane 2: first byte of a row
        db      0, 0
L0B9D8 LABEL BYTE                               ; plane 2: bytes per row
        db      0, 0
L0B9DA LABEL BYTE                               ; plane 3: first byte of a row
        db      0, 0
L0B9DC LABEL BYTE                               ; plane 3: bytes per row
        db      0, 0
L0B9DE LABEL BYTE                               ; rows left to remap in the current plane
        db      0, 0

; Stack slots of the rectangle and line routines (far call: [bp+2] return offset, [bp+4]
; return segment)
arg_x1          EQU     <[bp+6]>                ; left x; a line's first x
arg_y1          EQU     <[bp+8]>                ; top y; a line's first y
arg_x2          EQU     <[bp+0Ah]>              ; right x; a line's last x
arg_y2          EQU     <[bp+0Ch]>              ; bottom y; a line's last y

; Stack slots of VGA_Fill_Rectangle
fr_colour       EQU     <[bp+0Eh]>              ; the colour, its low byte
fr_rows         EQU     <[bp-4]>                ; rows of the rectangle

; void far VGA_Fill_Rectangle(int x1, int y1, int x2, int y2, int colour)
;
; Fills the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]), both
; included, on the page that draw_page_seg points at with colour [bp+0Eh] (low byte). It goes a byte
; column at a time: the left and right edge bytes with the planes of their pixels selected, and
; the bytes between with all four, a row at a time. A rectangle within one byte column is
; written once, with the planes of both edges.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK. [bp-4] holds the rows; [bp-2] is unused.
_VGA_Fill_Rectangle PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    ds
        push    di
        push    si
        push    es

        ; Point the sequencer's index at the map mask, for the plane selections below
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; x1 and x2 in different byte columns: L0BA4E
        mov     ax, word ptr arg_x2
        mov     bx, word ptr arg_x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        cmp     ax, bx
        jne     L0BA4E

        ; One byte column: select planes x1 mod 4 to 3 that are also planes 0 to x2 mod 4
        mov     di, ax
        mov     si, offset DGROUP:_left_plane_masks
        mov     ax, word ptr arg_x1
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        mov     bl, al
        mov     si, offset DGROUP:_right_plane_masks
        mov     ax, word ptr arg_x2
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        and     bl, al
        mov     dx, SC_DATA
        mov     al, bl
        out     dx, al

        ; CX = rows; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr arg_y1
        mov     dx, ax
        mov     cx, word ptr arg_y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Fill the byte down the rows
        mov     al, byte ptr fr_colour
L0BA40:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L0BA40
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret

L0BA4E:
        ; Several byte columns: rows = y2 - y1 + 1; ES = segment of row y1
        mov     dx, word ptr arg_y2
        mov     bx, word ptr arg_y1
        sub     dx, bx
        inc     dx
        mov     word ptr fr_rows, dx
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Left edge, byte x1 / 4: select planes x1 mod 4 to 3, fill it down the rows
        mov     di, word ptr arg_x1
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_left_plane_masks
        mov     al, byte ptr [bx]
        mov     dx, SC_DATA
        out     dx, al
        mov     cx, word ptr fr_rows
        mov     al, byte ptr fr_colour
L0BA84:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L0BA84

        ; Right edge, byte x2 / 4: select planes 0 to x2 mod 4, fill it down the rows
        mov     di, word ptr arg_x2
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_right_plane_masks
        mov     al, byte ptr [bx]
        mov     dx, SC_DATA
        out     dx, al
        mov     cx, word ptr fr_rows
        mov     al, byte ptr fr_colour
L0BAA6:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L0BAA6

        ; Select all four planes for the bytes between the edges
        mov     al, SC_MAP_ALL
        mov     dx, SC_DATA
        out     dx, al

        ; BX = bytes between the edges; none: done
        mov     bx, word ptr arg_x2
        shr     bx, 1
        shr     bx, 1
        mov     ax, word ptr arg_x1
        shr     ax, 1
        shr     ax, 1
        sub     bx, ax
        dec     bx
        je      L0BADC

        ; DI = the first of them in row y1, DX = from past a row's last to the next row's first,
        ; SI = rows
        mov     di, ax
        inc     di
        mov     dx, VGA_ROW_BYTES
        sub     dx, bx
        mov     si, word ptr fr_rows
        mov     al, byte ptr fr_colour
L0BAD3:
        ; Fill a row of them, four pixels a byte
        mov     cx, bx
        rep stosb
        add     di, dx
        dec     si
        jne     L0BAD3
L0BADC:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_VGA_Fill_Rectangle ENDP

; Stack slots of VGA_Draw_Pixel
px_x            EQU     <[bp+6]>                ; x of the pixel
px_y            EQU     <[bp+8]>                ; y of the pixel
px_colour       EQU     <[bp+0Ah]>              ; its colour, the low byte

; void far VGA_Draw_Pixel(int x, int y, int colour)
;
; Sets pixel (x [bp+6], y [bp+8]) of the page that draw_page_seg points at to colour [bp+0Ah] (low
; byte).
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX and DX; saves DI and ES.
; Leaves the sequencer's index at SC_MAP_MASK and the pixel's plane selected.
_VGA_Draw_Pixel PROC FAR
        push    bp
        mov     bp, sp
        push    di
        push    es

        ; DI = byte x / 4; AH = map-mask bit of plane x mod 4
        mov     bx, word ptr px_x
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
        mov     ax, word ptr px_y
        mov     dx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Write the pixel
        mov     al, byte ptr px_colour
        stosb
        pop     es
        pop     di
        pop     bp
        ret
_VGA_Draw_Pixel ENDP

; Stack slots of VGA_Draw_Line and VGA_Draw_Pattern_Line (and arg_x1 to arg_y2)
ln_ystep        EQU     <[bp-2]>                ; y step per pixel, 8.8 fixed point
ln_count        EQU     <[bp-4]>                ; pixels left to draw
ln_xstep        EQU     <[bp-6]>                ; x step per pixel, 8.8 fixed point
ln_rowstep      EQU     <[bp-8]>                ; segment step a row down (or up)
ln_colour       EQU     <[bp+0Eh]>              ; VGA_Draw_Line: the colour, its low byte
lp_pattern      EQU     <[bp+0Eh]>              ; VGA_Draw_Pattern_Line: near pointer to the pattern's colours
lp_len          EQU     <[bp+10h]>              ; VGA_Draw_Pattern_Line: colours in the pattern
lp_phase        EQU     <[bp+12h]>              ; VGA_Draw_Pattern_Line: the pattern's colour at the first pixel
lp_end          EQU     <[bp-0Ch]>              ; VGA_Draw_Pattern_Line: offset just past the pattern

; void far VGA_Draw_Line(int x1, int y1, int x2, int y2, int colour)
;
; Draws a line of colour [bp+0Eh] (low byte) from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah],
; y2 [bp+0Ch]), both ends included, on the page that draw_page_seg points at. It swaps the ends in its
; own argument slots so that it runs left to right, then steps a pixel along the longer axis and
; along the shorter one in 8.8 fixed point, from one half, so that it rounds. It selects a plane
; again only when x moves.
;
; Returns nothing. Changes AX, BX, CX and DX; saves ES, DS, SI and DI. Leaves the sequencer's
; index at SC_MAP_MASK. Locals: [bp-2] y step, [bp-4] pixels left, [bp-6] x step, [bp-8] the
; row's segment step; [bp-0Ah] is unused.
_VGA_Draw_Line PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        push    es
        push    ds
        push    si
        push    di

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Run left to right: swap the ends if x2 < x1
        mov     ax, word ptr arg_x2
        cmp     ax, word ptr arg_x1
        jns     L0BB4D
        mov     si, ax
        mov     ax, word ptr arg_x1
        mov     word ptr arg_x2, ax
        mov     word ptr arg_x1, si
        mov     si, word ptr arg_y2
        mov     ax, word ptr arg_y1
        mov     word ptr arg_y2, ax
        mov     word ptr arg_y1, si
L0BB4D:
        ; CX = x2 - x1; DX = |y2 - y1|, and the row step down, or up if y2 < y1
        mov     ax, word ptr arg_x1
        mov     bx, word ptr arg_y1
        mov     cx, word ptr arg_x2
        mov     dx, word ptr arg_y2
        sub     cx, ax
        sub     dx, bx
        mov     word ptr ln_rowstep, VGA_ROW_PARAS
        jns     L0BB6B
        neg     dx
        mov     word ptr ln_rowstep, -VGA_ROW_PARAS
L0BB6B:
        ; Steep: |dy| + 1 pixels, a row each, x step = (x2 - x1) * 100h / |dy|
        cmp     cx, dx
        jns     L0BB8F
        inc     dx
        mov     word ptr ln_count, dx
        mov     word ptr ln_ystep, FIX_ONE
        dec     dx
        je      L0BBA8
        mov     bx, dx
        mov     ah, cl
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr ln_xstep, ax
        jmp     short L0BBA8
        db      90h
L0BB8F:
        ; Flat: x2 - x1 + 1 pixels, a column each, y step = |dy| * 100h / (x2 - x1); a single
        ; point needs no steps
        inc     cx
        mov     word ptr ln_count, cx
        dec     cx
        je      L0BBA8
        mov     word ptr ln_xstep, FIX_ONE
        mov     ah, dl
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr ln_ystep, ax
L0BBA8:
        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     bx, word ptr arg_y1
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = byte x1 / 4; AH = map-mask bit of plane x1 mod 4; AL = the colour
        mov     cx, word ptr arg_x1
        mov     ax, cx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        and     cx, VGA_PLANES - 1
        mov     ax, SC_MAP_PLANE0
        shl     ax, cl
        mov     ah, al
        mov     al, byte ptr ln_colour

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
        jmp     short L0BC17
        db      90h
L0BBE8:
        ; Step x; on a whole pixel, the next plane, or plane 0 of the next byte after plane 3
        add     bx, word ptr ln_xstep
        cmp     bh, 0
        je      L0BC06
        xor     bh, bh
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L0BBFC
        mov     ah, SC_MAP_PLANE0
        inc     di
L0BBFC:
        ; Select the new plane for writing (SI keeps AX)
        mov     si, ax
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     ax, si
L0BC06:
        ; Step y; on a whole pixel, ES moves a row down or up
        add     cx, word ptr ln_ystep
        cmp     ch, 0
        je      L0BC17
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr ln_rowstep
        mov     es, dx
L0BC17:
        ; Plot the pixel, until the last
        mov     byte ptr es:[di], al
        dec     word ptr ln_count
        jne     L0BBE8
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
; VGA_Draw_Line with a pattern: draws the line from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah],
; y2 [bp+0Ch]) on the page that draw_page_seg points at in the len [bp+10h] colours at DS:pattern
; [bp+0Eh], a colour a pixel, from colour phase [bp+12h] (below len) on, back to the first after
; the last. A colour 0 leaves its pixel as it is. When x2 < x1 the ends are swapped, so that
; the pattern starts at (x2, y2).
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI
; and DI. Leaves the sequencer's index at SC_MAP_MASK. Locals as VGA_Draw_Line's, and [bp-0Ch] the
; pattern's end; [bp-0Ah] is unused.
_VGA_Draw_Pattern_Line PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ch
        push    es
        push    ds
        push    si
        push    di

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Run left to right: swap the ends if x2 < x1
        mov     ax, word ptr arg_x2
        cmp     ax, word ptr arg_x1
        jns     L0BC56
        mov     si, ax
        mov     ax, word ptr arg_x1
        mov     word ptr arg_x2, ax
        mov     word ptr arg_x1, si
        mov     si, word ptr arg_y2
        mov     ax, word ptr arg_y1
        mov     word ptr arg_y2, ax
        mov     word ptr arg_y1, si
L0BC56:
        ; CX = x2 - x1; DX = |y2 - y1|, and the row step down, or up if y2 < y1
        mov     ax, word ptr arg_x1
        mov     bx, word ptr arg_y1
        mov     cx, word ptr arg_x2
        mov     dx, word ptr arg_y2
        sub     cx, ax
        sub     dx, bx
        mov     word ptr ln_rowstep, VGA_ROW_PARAS
        jns     L0BC74
        neg     dx
        mov     word ptr ln_rowstep, -VGA_ROW_PARAS
L0BC74:
        ; Steep: |dy| + 1 pixels, a row each, x step = (x2 - x1) * 100h / |dy|
        cmp     cx, dx
        jns     L0BC98
        inc     dx
        mov     word ptr ln_count, dx
        mov     word ptr ln_ystep, FIX_ONE
        dec     dx
        je      L0BCB1
        mov     bx, dx
        mov     ah, cl
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr ln_xstep, ax
        jmp     short L0BCB1
        db      90h
L0BC98:
        ; Flat: x2 - x1 + 1 pixels, a column each, y step = |dy| * 100h / (x2 - x1); a single
        ; point needs no steps
        inc     cx
        mov     word ptr ln_count, cx
        dec     cx
        je      L0BCB1
        mov     word ptr ln_xstep, FIX_ONE
        mov     ah, dl
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr ln_ystep, ax
L0BCB1:
        ; SI = the pattern's colour at phase; its end
        mov     ax, word ptr lp_pattern
        mov     si, ax
        add     si, word ptr lp_phase
        add     ax, word ptr lp_len
        mov     word ptr lp_end, ax

        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     bx, word ptr arg_y1
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = byte x1 / 4; AH = map-mask bit of plane x1 mod 4
        mov     cx, word ptr arg_x1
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
        jmp     short L0BD1F
        db      90h
L0BCF4:
        ; Step x; on a whole pixel, the next plane, or plane 0 of the next byte after plane 3
        add     bx, word ptr ln_xstep
        cmp     bh, 0
        je      L0BD0E
        xor     bh, bh
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L0BD08
        mov     ah, SC_MAP_PLANE0
        inc     di
L0BD08:
        ; Select the new plane for writing
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
L0BD0E:
        ; Step y; on a whole pixel, ES moves a row down or up
        add     cx, word ptr ln_ystep
        cmp     ch, 0
        je      L0BD1F
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr ln_rowstep
        mov     es, dx
L0BD1F:
        ; Plot the pattern's next colour, unless it is 0
        lodsb
        cmp     al, 0
        je      L0BD27
        mov     byte ptr es:[di], al
L0BD27:
        ; Past the pattern's end: from its start again (L0BD39); until the last pixel
        cmp     si, word ptr lp_end
        je      L0BD39
        dec     word ptr ln_count
        jne     L0BCF4
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L0BD39:
        mov     si, word ptr lp_pattern
        dec     word ptr ln_count
        jne     L0BCF4
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Draw_Pattern_Line ENDP

; Build_Color_Cycle (far; DX = the run's colours or first colour, BX = colours in the run)
;
; Builds in color_cycle the colour cycle that Fill_Diagonal_Color_Cycle and Fill_Vertical_Color_Bands draw: 2 * BX
; bytes, a run of BX colours and then the same run backwards. A DX of 100h or more is the near
; offset in DS of the run's colours; a DX below 100h makes the run the colours DX, DX + 1, ...,
; DX + BX - 1. BX must be 1 to 32, since color_cycle holds 64 bytes, and DS must be DGROUP.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, CX, SI and DI; saves ES.
_Build_Color_Cycle PROC FAR
        push    es
        mov     ax, ds
        mov     es, ax
        mov     di, offset DGROUP:_color_cycle
        cmp     dx, 100h
        jb      L0BD68
        mov     si, dx
        mov     cx, bx
        rep movsb
        dec     si
        mov     cx, bx
L0BD60:
        movsb
        sub     si, 2
        loop    L0BD60
        pop     es
        ret
L0BD68:
        mov     al, dl
        mov     cx, bx
L0BD6C:
        stosb
        inc     al
        loop    L0BD6C
        dec     al
        dec     si
        mov     cx, bx
L0BD76:
        stosb
        sub     si, 2
        dec     al
        loop    L0BD76
        pop     es
        ret
_Build_Color_Cycle ENDP

; Stack slots of Fill_Diagonal_Color_Cycle and Fill_Vertical_Color_Bands (and arg_x1 to arg_y2)
cy_colours      EQU     <[bp+0Eh]>              ; Build_Color_Cycle's DX: the run's colours or first colour
cy_count        EQU     <[bp+10h]>              ; colours in the run
cy_scale        EQU     <[bp+12h]>              ; how fast the cycle moves on across the rectangle
cy_seed         EQU     <[bp+14h]>              ; first byte of random_table read, the low byte
cy_colstep      EQU     <[bp-2]>                ; step of the position a column right, 8.8
cy_rowstep      EQU     <[bp-4]>                ; Fill_Diagonal_Color_Cycle: step of the position a row down, 8.8
cy_colpos       EQU     <[bp-6]>                ; the column's position in the cycle, 8.8
cy_pos          EQU     <[bp-8]>                ; Fill_Diagonal_Color_Cycle: the pixel's position in the cycle, 8.8
cy_rows         EQU     <[bp-0Ah]>              ; rows of the rectangle
cy_cols         EQU     <[bp-0Ch]>              ; columns left to fill
cy_mask         EQU     <[bp-0Eh]>              ; map-mask bit of the column's plane
cy_byte         EQU     <[bp-10h]>              ; the column's byte in a row
cy_rand         EQU     <[bp-12h]>              ; next byte of random_table, 0-255
cy_len_d        EQU     <[bp-14h]>              ; Fill_Diagonal_Color_Cycle: entries in the cycle, 2 * count
cy_len_v        EQU     <[bp-16h]>              ; Fill_Vertical_Color_Bands: entries in the cycle, 2 * count

; void far Fill_Diagonal_Color_Cycle(int x1, int y1, int x2, int y2, int colours, int count, int scale,
;                    int seed)
;
; Fills the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that
; draw_page_seg points at with diagonal bands of a colour cycle, dithered (mode 7 of Draw_Rectangle_Effect).
; Build_Color_Cycle builds the cycle in color_cycle from colours [bp+0Eh] and count [bp+10h]: 2 * count
; entries. A pixel's position in it, in 8.8 fixed point, moves on by count * scale [bp+12h] / 2
; entries across the width and as much down the height, plus twice a byte of the random table
; random_table, read in turn from byte seed [bp+14h] (low byte) on. Its whole part, masked to 0-3Fh
; and then reduced below 2 * count, picks the entry. It fills a column at a time, selecting its
; plane once.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI
; and DI. Leaves the sequencer's index at SC_MAP_MASK. Locals: cy_colstep to cy_len_d above.
_Fill_Diagonal_Color_Cycle PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 14h
        push    es
        push    ds
        push    si
        push    di

        ; Cycle length = 2 * count; the first byte of random_table = seed
        mov     ax, word ptr cy_count
        shl     ax, 1
        mov     word ptr cy_len_d, ax
        mov     ax, word ptr cy_seed
        xor     ah, ah
        mov     word ptr cy_rand, ax

        ; Build the cycle in color_cycle
        mov     bx, word ptr cy_count
        mov     dx, word ptr cy_colours
        call    _Build_Color_Cycle

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Column step = count * 80h * scale / width
        mov     bx, word ptr arg_x2
        sub     bx, word ptr arg_x1
        inc     bx
        mov     cx, FIX_HALF
        mov     ax, word ptr cy_count
        mul     cx
        mov     cx, word ptr cy_scale
        mul     cx
        div     bx
        mov     word ptr cy_colstep, ax

        ; Row step = count * 80h * scale / height
        mov     bx, word ptr arg_y2
        sub     bx, word ptr arg_y1
        inc     bx
        mov     cx, FIX_HALF
        mov     ax, word ptr cy_count
        mul     cx
        mov     cx, word ptr cy_scale
        mul     cx
        div     bx
        mov     word ptr cy_rowstep, ax

        ; Position 0; columns = width, rows = height
        mov     word ptr cy_colpos, 0
        mov     ax, word ptr arg_x2
        sub     ax, word ptr arg_x1
        inc     ax
        mov     word ptr cy_cols, ax
        mov     ax, word ptr arg_y2
        sub     ax, word ptr arg_y1
        inc     ax
        mov     word ptr cy_rows, ax

        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr arg_y1
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; The first column: byte x1 / 4, map-mask bit of plane x1 mod 4
        mov     cx, word ptr arg_x1
        mov     bx, cx
        shr     bx, 1
        shr     bx, 1
        mov     word ptr cy_byte, bx
        mov     al, SC_MAP_PLANE0
        and     cx, VGA_PLANES - 1
        je      L0BE1B
        shl     al, cl
L0BE1B:
        xor     ah, ah
        mov     word ptr cy_mask, ax
        mov     bx, offset DGROUP:_color_cycle
        jmp     short L0BE34
        db      90h
L0BE26:
        ; Next column: the next plane, or plane 0 of the next byte after plane 3
        mov     al, byte ptr cy_mask
        shl     al, 1
        cmp     al, SC_MAP_PLANE3 + 1
        js      L0BE34
        mov     al, SC_MAP_PLANE0
        inc     word ptr cy_byte
L0BE34:
        ; Select the column's plane for writing; DI = its byte in row y1
        mov     byte ptr cy_mask, al
        mov     di, word ptr cy_byte
        mov     dx, SC_DATA
        out     dx, al

        ; Move the column's position on; its pixels' positions start from it
        mov     ax, word ptr cy_colpos
        add     ax, word ptr cy_colstep
        mov     word ptr cy_colpos, ax
        mov     word ptr cy_pos, ax
        mov     cx, word ptr cy_rows
L0BE4D:
        ; Move the position on a row; DX = it plus twice the next byte of random_table
        mov     dx, word ptr cy_pos
        add     dx, word ptr cy_rowstep
        mov     word ptr cy_pos, dx
        mov     si, word ptr cy_rand
        inc     byte ptr cy_rand
        add     si, offset DGROUP:_random_table
        lodsb
        xor     ah, ah
        shl     ax, 1
        add     dx, ax

        ; AX = its whole part, 0-3Fh, reduced below the cycle's length
        mov     al, dh
        and     ax, 3Fh
L0BE6C:
        cmp     ax, word ptr cy_len_d
        js      L0BE76
        sub     ax, word ptr cy_len_d
        jmp     short L0BE6C
L0BE76:
        ; Copy that entry of the cycle to the pixel; a row down
        add     ax, bx
        mov     si, ax
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    L0BE4D
        dec     word ptr cy_cols
        jne     L0BE26
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Fill_Diagonal_Color_Cycle ENDP

; Next_Random_Register (far; argument in AX)
;
; Game logic. A random number generator: runs the 16-bit linear feedback shift register in AX
; eight steps and returns it in AX. Each step shifts it right, with bits 0, 1, 2, 4, 6 and 15
; XORed together as the new bit 15. A state of 0, which would stay 0, is replaced by 35C8h.
;
; Changes only AX; saves BX, CX and DX. The byte after it, CBh (retf), is never reached.
_Next_Random_Register PROC FAR
        push    bx
        push    cx
        push    dx
        cmp     ax, 0
        je      L0BEC0
L0BE95:
        mov     cx, 8
L0BE98:
        mov     dx, ax
        mov     bx, ax
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        xor     al, bh
        shr     ax, 1
        rcr     dx, 1
        mov     ax, dx
        loop    L0BE98
        pop     dx
        pop     cx
        pop     bx
        ret
L0BEC0:
        mov     ax, 35C8h
        jmp     short L0BE95
        db      0CBh
_Next_Random_Register ENDP

rm_base         EQU     <[bp+0Eh]>              ; Greyscale_Rectangle: base_colour, the first of the 16 grey colours
; Stack slots of Remap_Rect_Colors and Greyscale_Rectangle (and arg_x1 to arg_y2)
rm_table        EQU     <[bp+0Eh]>              ; Remap_Rect_Colors: number of the remap table, 0-23

; void far Remap_Rect_Colors(int x1, int y1, int x2, int y2, int table)
;
; Remaps the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that
; draw_page_seg points at through colour-remap table [bp+0Eh] of remap_tables_seg: a pixel of colour c becomes
; byte c of the table (modes 3 and 15 of Draw_Rectangle_Effect). It works a plane at a time, selecting it for
; both reading (the read map) and writing (the map mask), and reads, looks up and writes back each
; of the plane's bytes in the rectangle. It keeps the planes' spans in the CS variables
; L0B9CC-L0B9DE, since DS points at the table.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK and the graphics controller's at
; GC_READ_MAP, both with plane 3 selected.
_Remap_Rect_Colors PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es

        ; Each plane's bytes per row = x2 / 4 - x1 / 4 + 1, trimmed at the edges below
        mov     ax, word ptr arg_x2
        mov     bx, word ptr arg_x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        sub     ax, bx
        inc     ax
        mov     word ptr cs:L0B9D0, ax
        mov     word ptr cs:L0B9D4, ax
        mov     word ptr cs:L0B9D8, ax
        mov     word ptr cs:L0B9DC, ax

        ; Each plane's first byte = x1 / 4
        mov     bx, word ptr arg_x1
        mov     ax, bx
        shr     ax, 1
        shr     ax, 1
        mov     word ptr cs:L0B9CE, ax
        mov     word ptr cs:L0B9D2, ax
        mov     word ptr cs:L0B9D6, ax
        mov     word ptr cs:L0B9DA, ax

        ; Left edge: the planes below x1 mod 4 start a byte later, with a byte fewer (each case
        ; falls through to the lower planes)
        and     bx, VGA_PLANES - 1
        cmp     bx, 0
        je      L0BF37
        cmp     bx, 1
        je      L0BF2D
        cmp     bx, 2
        je      L0BF23
        inc     word ptr cs:L0B9D6
        dec     word ptr cs:L0B9D8
L0BF23:
        inc     word ptr cs:L0B9D2
        dec     word ptr cs:L0B9D4
L0BF2D:
        inc     word ptr cs:L0B9CE
        dec     word ptr cs:L0B9D0
L0BF37:
        ; Right edge: the planes above x2 mod 4 have a byte fewer
        mov     bx, word ptr arg_x2
        and     bx, VGA_PLANES - 1
        cmp     bx, 3
        je      L0BF5B
        cmp     bx, 2
        je      L0BF56
        cmp     bx, 1
        je      L0BF51
        dec     word ptr cs:L0B9D4
L0BF51:
        dec     word ptr cs:L0B9D8
L0BF56:
        dec     word ptr cs:L0B9DC
L0BF5B:
        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS (CX, the rows, goes unused)
        mov     ax, word ptr arg_y1
        mov     dx, ax
        mov     cx, word ptr arg_y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Rows = y2 - y1 + 1
        mov     dx, word ptr arg_y2
        mov     bx, word ptr arg_y1
        sub     dx, bx
        inc     dx
        mov     word ptr cs:L0B9CC, dx

        ; DS = segment of remap table n: remap_tables_seg + n * 16 paragraphs
        mov     ax, word ptr rm_table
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
        mov     di, word ptr cs:L0B9CE
        mov     si, di
        mov     dx, word ptr cs:L0B9D0
        cmp     dx, 0
        jbe     L0BFDB
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0BFC0:
        mov     cx, dx
L0BFC2:
        ; Read a pixel, write back its colour from the table
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0BFC2

        ; On to the row below
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0BFC0
L0BFDB:
        ; Plane 1 (the load into AX goes unused)
        mov     ax, word ptr cs:L0B9D4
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
        mov     di, word ptr cs:L0B9D2
        mov     si, di
        mov     dx, word ptr cs:L0B9D4
        cmp     dx, 0
        jbe     L0C029
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C00E:
        mov     cx, dx
L0C010:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C010
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C00E
L0C029:
        ; Plane 2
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
        mov     di, word ptr cs:L0B9D6
        mov     si, di
        mov     dx, word ptr cs:L0B9D8
        cmp     dx, 0
        jbe     L0C073
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C058:
        mov     cx, dx
L0C05A:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C05A
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C058
L0C073:
        ; Plane 3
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
        mov     di, word ptr cs:L0B9DA
        mov     si, di
        mov     dx, word ptr cs:L0B9DC
        cmp     dx, 0
        jbe     L0C0BD
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C0A2:
        mov     cx, dx
L0C0A4:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C0A4
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C0A2
L0C0BD:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_Remap_Rect_Colors ENDP

; Turns a rectangle of the screen into shades of grey: the 16 colours from base_colour on.
; void far Greyscale_Rectangle(int x1, int y1, int x2, int y2, int base_colour)
;
; Greys the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that
; draw_page_seg points at (mode 16 of Draw_Rectangle_Effect). It first builds in segment grey_remap_seg a remap table that
; sends each colour to base_colour [bp+0Eh] plus its brightness in the shadow palette (palette_seg),
; (red * 1.5 + green * 1.5 + blue) / 16, 0-15; then it remaps the rectangle through the table a
; plane at a time, as Remap_Rect_Colors does.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK and the graphics controller's at
; GC_READ_MAP, both with plane 3 selected.
_Greyscale_Rectangle PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds

        ; DX = base_colour; DS:SI = the shadow palette, ES:DI = the grey table, a byte per colour
        mov     dx, word ptr rm_base
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, DAC_ENTRIES
        xor     ah, ah
L0C0E3:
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
        loop    L0C0E3
        pop     ds

        ; Each plane's bytes per row = x2 / 4 - x1 / 4 + 1, trimmed at the edges below
        mov     ax, word ptr arg_x2
        mov     bx, word ptr arg_x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        sub     ax, bx
        inc     ax
        mov     word ptr cs:L0B9D0, ax
        mov     word ptr cs:L0B9D4, ax
        mov     word ptr cs:L0B9D8, ax
        mov     word ptr cs:L0B9DC, ax

        ; Each plane's first byte = x1 / 4
        mov     bx, word ptr arg_x1
        mov     ax, bx
        shr     ax, 1
        shr     ax, 1
        mov     word ptr cs:L0B9CE, ax
        mov     word ptr cs:L0B9D2, ax
        mov     word ptr cs:L0B9D6, ax
        mov     word ptr cs:L0B9DA, ax

        ; Left edge: the planes below x1 mod 4 start a byte later, with a byte fewer (each case
        ; falls through to the lower planes)
        and     bx, VGA_PLANES - 1
        cmp     bx, 0
        je      L0C170
        cmp     bx, 1
        je      L0C166
        cmp     bx, 2
        je      L0C15C
        inc     word ptr cs:L0B9D6
        dec     word ptr cs:L0B9D8
L0C15C:
        inc     word ptr cs:L0B9D2
        dec     word ptr cs:L0B9D4
L0C166:
        inc     word ptr cs:L0B9CE
        dec     word ptr cs:L0B9D0
L0C170:
        ; Right edge: the planes above x2 mod 4 have a byte fewer
        mov     bx, word ptr arg_x2
        and     bx, VGA_PLANES - 1
        cmp     bx, 3
        je      L0C194
        cmp     bx, 2
        je      L0C18F
        cmp     bx, 1
        je      L0C18A
        dec     word ptr cs:L0B9D4
L0C18A:
        dec     word ptr cs:L0B9D8
L0C18F:
        dec     word ptr cs:L0B9DC
L0C194:
        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS (CX, the rows, goes unused)
        mov     ax, word ptr arg_y1
        mov     dx, ax
        mov     cx, word ptr arg_y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Rows = y2 - y1 + 1
        mov     dx, word ptr arg_y2
        mov     bx, word ptr arg_y1
        sub     dx, bx
        inc     dx
        mov     word ptr cs:L0B9CC, dx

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
        mov     di, word ptr cs:L0B9CE
        mov     si, di
        mov     dx, word ptr cs:L0B9D0
        cmp     dx, 0
        jbe     L0C208
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C1ED:
        mov     cx, dx
L0C1EF:
        ; Read a pixel, write back its colour from the table
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C1EF

        ; On to the row below
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C1ED
L0C208:
        ; Plane 1 (the load into AX goes unused)
        mov     ax, word ptr cs:L0B9D4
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
        mov     di, word ptr cs:L0B9D2
        mov     si, di
        mov     dx, word ptr cs:L0B9D4
        cmp     dx, 0
        jbe     L0C256
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C23B:
        mov     cx, dx
L0C23D:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C23D
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C23B
L0C256:
        ; Plane 2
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
        mov     di, word ptr cs:L0B9D6
        mov     si, di
        mov     dx, word ptr cs:L0B9D8
        cmp     dx, 0
        jbe     L0C2A0
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C285:
        mov     cx, dx
L0C287:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C287
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C285
L0C2A0:
        ; Plane 3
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
        mov     di, word ptr cs:L0B9DA
        mov     si, di
        mov     dx, word ptr cs:L0B9DC
        cmp     dx, 0
        jbe     L0C2EA
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C2CF:
        mov     cx, dx
L0C2D1:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C2D1
        mov     ax, VGA_ROW_BYTES
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C2CF
L0C2EA:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_Greyscale_Rectangle ENDP

; Fills a rectangle with a dithered colour cycle that runs across it in vertical bands.
; void far Fill_Vertical_Color_Bands(int x1, int y1, int x2, int y2, int colours, int count, int scale,
;                    int seed)
;
; Fill_Diagonal_Color_Cycle with vertical bands (mode 5 of Draw_Rectangle_Effect): fills the rectangle from (x1 [bp+6],
; y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that draw_page_seg points at with the colour
; cycle that Build_Color_Cycle builds in color_cycle from colours [bp+0Eh] and count [bp+10h]. A pixel's
; position in it, in 8.8 fixed point, moves on by count * scale [bp+12h] entries across the
; width and not at all down a column, plus twice a byte of the random table random_table, read in turn
; from byte seed [bp+14h] (low byte) on. Its whole part, masked to 0-3Fh and then reduced below
; 2 * count, picks the entry.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI
; and DI. Leaves the sequencer's index at SC_MAP_MASK. Locals: cy_colstep, cy_colpos, cy_rows to
; cy_rand and cy_len_v above; [bp-4], [bp-8] and [bp-14h] are unused.
_Fill_Vertical_Color_Bands PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 16h
        push    es
        push    ds
        push    si
        push    di

        ; Cycle length = 2 * count; the first byte of random_table = seed
        mov     ax, word ptr cy_count
        shl     ax, 1
        mov     word ptr cy_len_v, ax
        mov     ax, word ptr cy_seed
        xor     ah, ah
        mov     word ptr cy_rand, ax

        ; Build the cycle in color_cycle
        mov     bx, word ptr cy_count
        mov     dx, word ptr cy_colours
        call    _Build_Color_Cycle

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; Column step = count * 100h * scale / width
        mov     bx, word ptr arg_x2
        sub     bx, word ptr arg_x1
        inc     bx
        mov     cx, FIX_ONE
        mov     ax, word ptr cy_count
        mul     cx
        mov     cx, word ptr cy_scale
        mul     cx
        div     bx
        mov     word ptr cy_colstep, ax

        ; Position 0; columns = width, rows = height
        mov     word ptr cy_colpos, 0
        mov     ax, word ptr arg_x2
        sub     ax, word ptr arg_x1
        inc     ax
        mov     word ptr cy_cols, ax
        mov     ax, word ptr arg_y2
        sub     ax, word ptr arg_y1
        inc     ax
        mov     word ptr cy_rows, ax

        ; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr arg_y1
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; The first column: byte x1 / 4, map-mask bit of plane x1 mod 4
        mov     cx, word ptr arg_x1
        mov     bx, cx
        shr     bx, 1
        shr     bx, 1
        mov     word ptr cy_byte, bx
        mov     al, SC_MAP_PLANE0
        and     cx, VGA_PLANES - 1
        je      L0C372
        shl     al, cl
L0C372:
        xor     ah, ah
        mov     word ptr cy_mask, ax
        mov     bx, offset DGROUP:_color_cycle
        jmp     short L0C38B
        db      90h
L0C37D:
        ; Next column: the next plane, or plane 0 of the next byte after plane 3
        mov     al, byte ptr cy_mask
        shl     al, 1
        cmp     al, SC_MAP_PLANE3 + 1
        js      L0C38B
        mov     al, SC_MAP_PLANE0
        inc     word ptr cy_byte
L0C38B:
        ; Select the column's plane for writing; DI = its byte in row y1
        mov     byte ptr cy_mask, al
        mov     di, word ptr cy_byte
        mov     dx, SC_DATA
        out     dx, al

        ; Move the column's position on: DX, the same down the column
        mov     ax, word ptr cy_colpos
        add     ax, word ptr cy_colstep
        mov     word ptr cy_colpos, ax
        mov     dx, ax
        mov     cx, word ptr cy_rows
L0C3A3:
        ; AX = the position plus twice the next byte of random_table: its whole part, 0-3Fh
        mov     si, word ptr cy_rand
        inc     byte ptr cy_rand
        add     si, offset DGROUP:_random_table
        lodsb
        xor     ah, ah
        shl     ax, 1
        add     ax, dx
        mov     al, ah
        and     ax, 3Fh
L0C3B9:
        ; Reduced below the cycle's length
        cmp     ax, word ptr cy_len_v
        js      L0C3C3
        sub     ax, word ptr cy_len_v
        jmp     short L0C3B9
L0C3C3:
        ; Copy that entry of the cycle to the pixel; a row down
        add     ax, bx
        mov     si, ax
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    L0C3A3
        dec     word ptr cy_cols
        jne     L0C37D
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Fill_Vertical_Color_Bands ENDP

; Stack slots of Fill_Two_Color_Noise (and arg_x1 to arg_y2)
nz_a            EQU     <[bp+0Eh]>              ; colour_a, the low byte
nz_b            EQU     <[bp+10h]>              ; colour_b, the low byte
nz_seed         EQU     <[bp+14h]>              ; seed of the random generator Next_Random_Register
nz_rows         EQU     <[bp-4]>                ; rows of the rectangle
nz_state        EQU     <[bp-6]>                ; Next_Random_Register's state; its low byte the start in random_table
nz_skip         EQU     <[bp-0Ah]>              ; from past a row's last inner byte to the next row's first
nz_inner        EQU     <[bp-0Ch]>              ; inner bytes of a row

; Fills a rectangle with random noise of two colours, colour_a and colour_b.
; void far Fill_Two_Color_Noise(int x1, int y1, int x2, int y2, int colour_a, int colour_b, int unused,
;                    int seed)
;
; Fills the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that
; draw_page_seg points at with random noise of colour_a [bp+0Eh] and colour_b [bp+10h] (low bytes;
; mode 13 of Draw_Rectangle_Effect). It writes each byte twice: all its pixels in colour_a, then in colour_b
; those whose plane bit is set in a byte of the random table random_table. The table is read in
; turn down the left edge's byte column, down the right edge's, and along each row of the bytes
; between, each from a start that the generator FUN_0BE8D gives, seeded with seed [bp+14h]. A
; rectangle within one byte column is filled with colour_a alone. [bp+12h] is not used.
; that the generator Next_Random_Register gives, seeded with seed [bp+14h]. A rectangle within one byte
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, DI, SI
; and ES. Leaves the sequencer's index at SC_MAP_MASK. Locals: nz_rows to nz_inner above;
; [bp-2] and [bp-8] are unused.
_Fill_Two_Color_Noise PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ch
        push    ds
        push    di
        push    si
        push    es

        ; The generator's first state, from the seed
        mov     ax, word ptr nz_seed
        call    _Next_Random_Register
        mov     word ptr nz_state, ax

        ; Point the sequencer's index at the map mask
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; x1 and x2 in different byte columns: L0C452
        mov     ax, word ptr arg_x2
        mov     bx, word ptr arg_x1
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        cmp     ax, bx
        jne     L0C452

        ; One byte column: select planes x1 mod 4 to 3 that are also planes 0 to x2 mod 4
        mov     di, ax
        mov     si, offset DGROUP:_left_plane_masks
        mov     ax, word ptr arg_x1
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        mov     bl, al
        mov     si, offset DGROUP:_right_plane_masks
        mov     ax, word ptr arg_x2
        and     ax, VGA_PLANES - 1
        add     si, ax
        lodsb
        and     bl, al
        mov     dx, SC_DATA
        mov     al, bl
        out     dx, al

        ; CX = rows; ES = segment of row y1: draw_page_seg + y1 * VGA_ROW_PARAS
        mov     ax, word ptr arg_y1
        mov     dx, ax
        mov     cx, word ptr arg_y2
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Fill the byte down the rows in colour a
        mov     al, byte ptr nz_a
L0C444:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L0C444
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret

L0C452:
        ; Several byte columns: rows = y2 - y1 + 1; ES = segment of row y1
        mov     dx, word ptr arg_y2
        mov     bx, word ptr arg_y1
        sub     dx, bx
        inc     dx
        mov     word ptr nz_rows, dx
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; Left edge, byte x1 / 4: AH = planes x1 mod 4 to 3; BX = the start in random_table
        mov     di, word ptr arg_x1
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_left_plane_masks
        mov     ah, byte ptr [bx]
        mov     bl, byte ptr nz_state
        xor     bh, bh
        mov     cx, word ptr nz_rows
        mov     dx, SC_DATA
L0C489:
        ; Colour a to the edge's planes, then b to those of them in the random byte
        mov     al, ah
        out     dx, al
        mov     al, byte ptr nz_a
        stosb
        dec     di
        mov     al, byte ptr _random_table[bx]
        and     al, ah
        out     dx, al
        mov     al, byte ptr nz_b
        stosb

        ; A row down, the next random byte
        add     di, VGA_ROW_BYTES - 1
        inc     bl
        loop    L0C489

        ; The generator's next state
        mov     ax, word ptr nz_state
        call    _Next_Random_Register
        mov     word ptr nz_state, ax

        ; Right edge, byte x2 / 4: AH = planes 0 to x2 mod 4; BX = the start in random_table
        mov     di, word ptr arg_x2
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, VGA_PLANES - 1
        add     bx, offset DGROUP:_right_plane_masks
        mov     ah, byte ptr [bx]
        mov     bl, byte ptr nz_state
        xor     bh, bh
        mov     cx, word ptr nz_rows
        mov     dx, SC_DATA
L0C4CA:
        ; Colour a to the edge's planes, then b to those of them in the random byte
        mov     al, ah
        out     dx, al
        mov     al, byte ptr nz_a
        stosb
        dec     di
        mov     al, byte ptr _random_table[bx]
        and     al, ah
        out     dx, al
        mov     al, byte ptr nz_b
        stosb

        ; A row down, the next random byte
        add     di, VGA_ROW_BYTES - 1
        inc     bl
        loop    L0C4CA

        ; The generator's next state
        mov     ax, word ptr nz_state
        call    _Next_Random_Register
        mov     word ptr nz_state, ax

        ; BX = bytes between the edges; none: done
        mov     bx, word ptr arg_x2
        shr     bx, 1
        shr     bx, 1
        mov     ax, word ptr arg_x1
        shr     ax, 1
        shr     ax, 1
        sub     bx, ax
        dec     bx
        je      L0C546

        ; DI = the first of them in row y1; their count and the skip to the next row; BX = the
        ; start in random_table; SI = rows
        mov     di, ax
        inc     di
        mov     dx, VGA_ROW_BYTES
        sub     dx, bx
        mov     word ptr nz_skip, dx
        mov     word ptr nz_inner, bx
        mov     bl, byte ptr nz_state
        xor     bh, bh
        mov     si, word ptr nz_rows
        mov     dx, SC_DATA
L0C51A:
        mov     cx, word ptr nz_inner
L0C51D:
        ; Colour a to all four planes, then b to those in the random byte
        mov     al, SC_MAP_ALL
        out     dx, al
        mov     al, byte ptr nz_a
        stosb
        dec     di
        mov     al, byte ptr _random_table[bx]
        and     al, SC_MAP_ALL
        out     dx, al
        mov     al, byte ptr nz_b
        stosb
        inc     bl
        loop    L0C51D

        ; Next row, from a new start in random_table that the generator gives
        add     di, word ptr nz_skip
        mov     ax, word ptr nz_state
        call    _Next_Random_Register
        mov     word ptr nz_state, ax
        mov     bl, al
        dec     si
        jne     L0C51A
L0C546:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_Fill_Two_Color_Noise ENDP

S0B9C0_TEXT ENDS
        END
