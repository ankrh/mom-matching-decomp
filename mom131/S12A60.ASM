; Segment at file offset 0x12A60, written in assembly (ASSEMBLY.md: TASM segments).
; Picture drawing without clipping: one frame of a picture, whole, onto the off-screen page of
; the unchained 256-colour screen, column by column, one VGA plane per column. Draw_Picture
; (S13120.C) calls these to draw an animation's next frame: Draw_Unclipped_Frame and Draw_Unclipped_Remap_Frame for a
; picture in conventional memory, Draw_Unclipped_EMM_Frame (with Draw_Unclipped_EMM_Remap_Frame and Advance_Unclipped_EMM_Pages) for one in expanded
; memory, read through the EMS page frame. Draw_Unclipped_Remap_Frame and Draw_Unclipped_EMM_Remap_Frame also draw colours E8h-FFh as
; remaps of the pixels beneath (shadows, tints). S16440.ASM and S16970.ASM hold the clipping
; versions of the same loops.
;
; A frame is a run of columns, left to right. A column is either the one byte PIC_EMPTY_COLUMN
; (nothing to draw), or a big-endian word, bit 15 set if the column uses repeat codes and bits
; 0-14 the number of bytes that follow, then runs to the end of those bytes. A run is a byte
; count, a byte gap and count bytes of pixels: skip gap rows down (left transparent), then draw.
; In a column with repeat codes, a pixel byte PIC_REPEAT or more means: draw the byte after it
; (code AND 1Fh) + 1 rows down, and the run's count counts bytes, not rows.

        INCLUDE HARDWARE.INC

; A picture's header: the first bytes of the picture, in conventional memory and, for a picture
; in EMS, at the start of its data there
PIC_WIDTH       EQU     00h     ; word: width, the number of columns
PIC_EMM_HANDLE  EQU     0Ah     ; byte (conventional copy): EMS handle holding the picture's data
PIC_EMM_PAGE    EQU     0Bh     ; byte (conventional copy): logical page where the data starts
PIC_EMM_OFFSET  EQU     0Ch     ; word (conventional copy): the data's offset in that page
PIC_REMAP_FLAG  EQU     11h     ; byte: nonzero if the frames hold remap colours
PIC_FRAME_OFFSETS EQU   12h     ; dwords: each frame's offset from the picture's start; a
                                ; frame's columns start one byte after it

; Pixel bytes of a frame
PIC_EMPTY_COLUMN EQU    0FFh    ; a column's first byte: the column has no pixels
PIC_REPEAT      EQU     0E0h    ; columns with repeat codes: this byte and up is a repeat code
PIC_REMAP       EQU     0E8h    ; this colour and up picks colour-remap table
                                ; (colour - PIC_REMAP) of the 24 at segment remap_tables_seg

        EXTRN   _EMM_Map_Four_Pages_Multiple:FAR                  ; map 4 EMS pages of a handle (S09490.ASM)

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _draw_page_seg:WORD                    ; segment of the page drawn to
        PUBLIC  _frame_plane_masks
        db      0, 0                            ; two bytes before the table, unused here
_frame_plane_masks db      1, 2, 4, 8                      ; SC_MAP_MASK bit of planes 0 to 3
        EXTRN   _emm_page_frame:WORD                    ; segment of the EMS page frame
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
_DATA   ENDS

S12A60_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S12A60_TEXT, DS:DGROUP
        PUBLIC  _Draw_Unclipped_Frame, _Draw_Unclipped_Remap_Frame, _Draw_Unclipped_EMM_Frame, _Advance_Unclipped_EMM_Pages, _Draw_Unclipped_EMM_Remap_Frame

; Stack slots of Draw_Unclipped_Frame and Draw_Unclipped_Remap_Frame, after their push bp; mov bp, sp
; (far call: [bp+2] return offset, [bp+4] return segment)
pic_x           EQU     <word ptr [bp+6]>       ; screen column of the frame's first column
pic_y           EQU     <word ptr [bp+8]>       ; screen row of the frame's top row
pic_width       EQU     <word ptr [bp+0Ah]>     ; columns to draw, the picture's width
frame_off       EQU     <word ptr [bp+0Ch]>     ; the frame's first column: offset
frame_seg       EQU     <word ptr [bp+0Eh]>     ; the frame's first column: segment

; void far Draw_Unclipped_Frame(int x, int y, int width, unsigned frame_off, unsigned frame_seg)
;
; Draws a frame of a picture in conventional memory, whole and unclipped, with its top left at (x, y)
; on the page at draw_page_seg: width columns, the frame's first column at frame_seg:frame_off.
; Draw_Picture calls it for a picture whose header has no remap flag.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear. Leaves the sequencer's index at SC_MAP_MASK and the map mask at the
; last column's plane.
_Draw_Unclipped_Frame PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Point the sequencer at the map mask; each column writes its plane to SC_DATA
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; ES = the page's row y: draw_page_seg + y * 5 (80 bytes, 5 paragraphs, a row)
        mov     ax, pic_y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the byte within the row; AH = the map mask bit of plane x mod 4
        mov     ax, pic_x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        mov     di, bx
        and     ax, VGA_PLANES - 1
        mov     si, offset DGROUP:_frame_plane_masks
        add     si, ax
        lodsb
        mov     ah, al

        ; DS:SI = the frame's first column, BX = columns left to draw
        mov     si, frame_off
        mov     cx, pic_width
        mov     bx, frame_seg
        mov     ds, bx
        mov     bx, cx

        ; Next column: keep its start on the page; enable writes to its plane only
L12AAB:
        push    di
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; PIC_EMPTY_COLUMN: nothing to draw. Else DX = the bytes of runs that follow; bit 15
        ; marks a column with repeat codes
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      L12AF0
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L12B00

        ; Plain column. Next run: move DI down past its gap (gap * 80, as gap * 5 * 16),
        ; CX = its count; take the run's two bytes and its pixels off DX
L12AC1:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Copy the run's pixels down the column; then the next run, if bytes are left
L12AE5:
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row (movsb moved DI on by one)
        loop    L12AE5
        cmp     dx, 1
        jns     L12AC1

        ; Column done: next column, in the next plane; after plane 3, plane 0 of the next byte
L12AF0:
        pop     di
        dec     bx
        je      L12B64
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L12AFE
        mov     ah, SC_MAP_PLANE0
        inc     di
L12AFE:
        jmp     short L12AAB

        ; Column with repeat codes. Next run: move DI down past its gap (gap * 80), CX = its
        ; count of bytes; take the run's two bytes and its pixel bytes off DX
L12B00:
        and     dx, 7FFFh
L12B04:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Store the run's pixels down the column, expanding repeat codes
L12B28:
        lodsb
        cmp     al, PIC_REPEAT
        jae     L12B3A
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L12B28
        cmp     dx, 1
        jns     L12B04
        jmp     short L12AF0

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down
L12B3A:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
L12B44:
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L12B44
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L12B28
        cmp     dx, 1
        jns     L12B04

        ; Column done: next column, in the next plane (as at L12AF0)
        pop     di
        dec     bx
        je      L12B64
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L12B61
        mov     ah, SC_MAP_PLANE0
        inc     di
L12B61:
        jmp     near ptr L12AAB
L12B64:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_Unclipped_Frame ENDP

; void far Draw_Unclipped_Remap_Frame(int x, int y, int width, unsigned frame_off, unsigned frame_seg)
;
; Draws a frame with remap colours as Draw_Unclipped_Frame draws one without, with the same arguments: a
; pixel of colour PIC_REMAP (E8h) or more recolours the pixel beneath through remap table
; (colour - E8h), at segment remap_tables_seg + 16 * that number. Quirk: in a column with repeat
; codes only repeated colours are remapped; a single remap pixel fails the repeat test first.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear. Leaves the sequencer's index at SC_MAP_MASK, the graphics controller's
; at GC_READ_MAP, and both registers at the last column's plane.
_Draw_Unclipped_Remap_Frame PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; ES = the page's row y: draw_page_seg + y * 5 (80 bytes, 5 paragraphs, a row)
        mov     ax, pic_y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the byte within the row; AH = plane x mod 4 in the high nibble and its
        ; map mask bit in the low nibble
        mov     ax, pic_x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        mov     di, bx
        and     ax, VGA_PLANES - 1
        mov     bl, al
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        mov     si, offset DGROUP:_frame_plane_masks
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl

        ; DS:SI = the frame's first column, BX = columns left to draw
        mov     si, frame_off
        mov     cx, pic_width
        mov     bx, frame_seg
        mov     ds, bx
        mov     bx, cx

        ; Next column: keep its start on the page; read from its plane, for the remap colours
L12BB1:
        push    di
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, ah
        shr     al, 1
        shr     al, 1
        shr     al, 1
        shr     al, 1
        out     dx, al

        ; Write to its plane only
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, ah
        and     al, SC_MAP_ALL
        out     dx, al

        ; PIC_EMPTY_COLUMN: nothing to draw. Else DX = the bytes of runs that follow; bit 15
        ; marks a column with repeat codes
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      L12C16
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L12BE2
        jmp     near ptr L12C73

        ; Plain column. Next run: move DI down past its gap (gap * 80, as gap * 5 * 16),
        ; CX = its count; take the run's two bytes and its pixels off DX
L12BE2:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Store the run's pixels down the column; remap colours go to L12C3C
L12C06:
        lodsb
        cmp     al, PIC_REMAP
        jae     L12C3C
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L12C06
        cmp     dx, 1
        jns     L12BE2

        ; Column done: next column, in the next plane (number + 10h in the high nibble,
        ; mask bit shifted left); after plane 3, plane 0 of the next byte
L12C16:
        pop     di
        dec     bx
        je      L12C36
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L12C31
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
L12C31:
        or      ah, cl
        jmp     near ptr L12BB1
L12C36:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Remap colour: DS = table (AL - E8h), at remap_tables_seg + 16 * its number, read from DGROUP;
        ; replace the page's pixel by its entry in the table
L12C3C:
        sub     al, PIC_REMAP
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _remap_tables_seg
        mov     ds, si
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L12C06
        cmp     dx, 1
        js      L12C16
        jmp     near ptr L12BE2

        ; Column with repeat codes. Next run: move DI down past its gap (gap * 80), CX = its
        ; count of bytes; take the run's two bytes and its pixel bytes off DX
L12C73:
        and     dx, 7FFFh
L12C77:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Store the run's pixels down the column, expanding repeat codes. A byte below
        ; PIC_REPEAT is below PIC_REMAP too, so the remap test never succeeds
L12C9B:
        lodsb
        cmp     al, PIC_REPEAT
        jae     L12CEF
        cmp     al, PIC_REMAP
        jae     L12CB8
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L12C9B
        cmp     dx, 1
        jns     L12C77
        jmp     near ptr L12C16
        db      1Fh, 7, 5Fh, 5Eh, 5Dh, 0CBh     ; unreachable: pop ds, es, di, si, bp; retf

        ; Remap colour, as at L12C3C; never reached (see L12C9B)
L12CB8:
        sub     al, PIC_REMAP
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _remap_tables_seg
        mov     ds, si
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L12C9B
        cmp     dx, 1
        jns     L12C73
        jmp     near ptr L12C16

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down; a remap colour
        ; goes to L12D12
L12CEF:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        cmp     al, PIC_REMAP
        jae     L12D12
L12CFD:
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L12CFD
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L12C9B
        cmp     dx, 1
        jns     L12D0F
        jmp     near ptr L12C16
L12D0F:
        jmp     near ptr L12C77

        ; Repeated remap colour: DS = its table, as at L12C3C, then remap each pixel beneath
        ; down the repeat
L12D12:
        sub     al, PIC_REMAP
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _remap_tables_seg
        mov     ds, si
L12D2F:
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row (movsb moved DI on by one)
        loop    L12D2F
        pop     ds
        pop     si
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        dec     cx
        je      L12D48
        jmp     near ptr L12C9B
L12D48:
        cmp     dx, 1
        jns     L12D0F
        jmp     near ptr L12C16
        db      1Fh, 7, 5Fh, 5Eh, 5Dh, 0CBh     ; unreachable: pop ds, es, di, si, bp; retf

; Variables in the code segment, which Draw_Unclipped_EMM_Frame, Advance_Unclipped_EMM_Pages and Draw_Unclipped_EMM_Remap_Frame use while DS points
; at the EMS page frame
L12D56 LABEL BYTE
        db      0, 0                            ; EMS: logical page in physical page 0
L12D58 LABEL BYTE
        db      0, 0                            ; EMS: the picture's handle
L12D5A LABEL BYTE
        db      0, 0                            ; the picture's width, columns to draw
_Draw_Unclipped_Remap_Frame ENDP

cs_ems_page     EQU     <word ptr cs:L12D56>
cs_ems_handle   EQU     <word ptr cs:L12D58>
cs_pic_width    EQU     <word ptr cs:L12D5A>

; Stack slots of Draw_Unclipped_EMM_Frame and Draw_Unclipped_EMM_Remap_Frame, after their push bp; mov bp, sp
; (pic_x at [bp+6] and pic_y at [bp+8] as above)
ems_header      EQU     <word ptr [bp+0Ah]>     ; segment of the picture's header in conventional
                                                ; memory (Draw_Unclipped_EMM_Remap_Frame: passed, never read)
ems_frame       EQU     <word ptr [bp+0Ch]>     ; Draw_Unclipped_EMM_Frame only: number of the frame to draw

; void far Draw_Unclipped_EMM_Frame(int x, int y, unsigned header, int frame)
;
; Draws frame frame ([bp+0Ch]) of a picture in EMS, whose header in conventional memory is at
; segment header ([bp+0Ah]), whole, at screen column x ([bp+6]), row y ([bp+8]) of the page at
; segment draw_page_seg. Maps the picture's first pages to read its frame table, then maps the frame's
; first two pages into physical pages 0 and 1 and draws as Draw_Unclipped_Frame does, moving the mapping on
; by three pages (Advance_Unclipped_EMM_Pages) whenever a column starts past the third; a picture with remap
; colours goes to Draw_Unclipped_EMM_Remap_Frame instead. Physical pages 2 and 3 keep the picture's pages 2 and 3
; from the first mapping, which are the frame's own only when it starts in the picture's first
; page. Draw_Picture calls it for pictures whose header has an EMS handle.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear. Leaves the frame's pages mapped in the page frame, the sequencer's
; index at SC_MAP_MASK and the map mask at the last column's plane.
_Draw_Unclipped_EMM_Frame PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = ES = the header in conventional memory; keep the width
        mov     ax, ems_header
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[PIC_WIDTH]
        mov     cs_pic_width, ax

        ; DX = EMS handle, BX = the picture's first logical page, SI = DI = its offset there
        mov     si, PIC_EMM_HANDLE
        lodsb
        xor     ah, ah
        mov     dx, ax
        lodsb
        xor     ah, ah
        mov     bx, ax
        lodsw
        mov     si, ax
        mov     di, si

        ; EMS: map the picture's first four pages, to read its header
        push    dx
        push    bx
        call    _EMM_Map_Four_Pages_Multiple
        add     sp, 4

        ; SI = the frame's entry in the header's frame table, at 12h + 4 * frame
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, ems_frame
        shl     ax, 1
        shl     ax, 1
        add     si, ax
        add     si, PIC_FRAME_OFFSETS

        ; Read the entry from the page frame: AX:DX = the frame's offset, plus one for the
        ; byte before its columns
        mov     ax, word ptr _emm_page_frame
        mov     ds, ax
        lodsw
        mov     dx, ax
        lodsw
        inc     dx
        adc     ax, 0

        ; Split the offset into AX = 16K pages from the picture's start, DX = offset in page
        shl     dx, 1
        rcl     ax, 1
        shl     dx, 1
        rcl     ax, 1
        shr     dx, 1
        shr     dx, 1

        ; AX = the frame's logical page, DX = its offset there, from the picture's start
        add     al, byte ptr es:[PIC_EMM_PAGE]
        adc     ah, 0
        add     dx, word ptr es:[PIC_EMM_OFFSET]

        ; An offset past the third page: start the mapping three pages later instead
        cmp     dx, 3 * EMS_PAGE_SIZE
        jb      L12DD1
        sub     dx, 3 * EMS_PAGE_SIZE
        inc     ax
        inc     ax
        inc     ax
L12DD1:
        mov     cs_ems_page, ax

        ; DI = the remap flag, from the picture's header in EMS
        mov     bx, PIC_REMAP_FLAG
        add     bx, di
        mov     bl, byte ptr [bx]
        xor     bh, bh
        mov     di, bx

        ; SI = the frame's offset in the page frame; keep the handle
        mov     si, dx
        mov     bx, ax
        mov     dl, byte ptr es:[PIC_EMM_HANDLE]
        xor     dh, dh
        mov     cs_ems_handle, dx

        ; EMS: map the frame's page into physical page 0 and the next into physical page 1
        push    bx
        push    dx
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        int     INT_EMS
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        pop     dx
        pop     bx
        inc     bx
        int     INT_EMS

        ; Remap colours: Draw_Unclipped_EMM_Remap_Frame draws it, from DS:SI, with x, y and header
        cmp     di, 0
        je      L12E1B
        push    ems_header
        push    pic_y
        push    pic_x
        call    far ptr _Draw_Unclipped_EMM_Remap_Frame
        add     sp, 6
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Point the sequencer at the map mask; each column writes its plane to SC_DATA
L12E1B:
        mov     ax, DGROUP
        mov     ds, ax
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; ES = the page's row y: draw_page_seg + y * 5 (80 bytes, 5 paragraphs, a row)
        mov     ax, pic_y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the byte within the row; AH = the map mask bit of plane x mod 4
        mov     ax, pic_x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        mov     di, bx
        and     ax, VGA_PLANES - 1
        mov     bx, offset DGROUP:_frame_plane_masks
        add     bx, ax
        mov     ah, byte ptr [bx]

        ; DS = the page frame again (SI is still the frame's first column); BX = columns left
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx
        mov     bx, cs_pic_width

        ; Next column: keep its start on the page; past the third page, move the mapping on
L12E57:
        push    di
        cmp     si, 3 * EMS_PAGE_SIZE
        jb      L12E61
        call    _Advance_Unclipped_EMM_Pages

        ; Enable writes to this column's plane only
L12E61:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; PIC_EMPTY_COLUMN: nothing to draw. Else DX = the bytes of runs that follow; bit 15
        ; marks a column with repeat codes
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      L12EA5
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L12EB5

        ; Plain column. Next run: move DI down past its gap (gap * 80, as gap * 5 * 16),
        ; CX = its count; take the run's two bytes and its pixels off DX
L12E76:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Copy the run's pixels down the column; then the next run, if bytes are left
L12E9A:
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row (movsb moved DI on by one)
        loop    L12E9A
        cmp     dx, 1
        jns     L12E76

        ; Column done: next column, in the next plane; after plane 3, plane 0 of the next byte
L12EA5:
        pop     di
        dec     bx
        je      L12F19
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L12EB3
        mov     ah, SC_MAP_PLANE0
        inc     di
L12EB3:
        jmp     short L12E57

        ; Column with repeat codes. Next run: move DI down past its gap (gap * 80), CX = its
        ; count of bytes; take the run's two bytes and its pixel bytes off DX
L12EB5:
        and     dx, 7FFFh
L12EB9:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Store the run's pixels down the column, expanding repeat codes
L12EDD:
        lodsb
        cmp     al, PIC_REPEAT
        jae     L12EEF
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L12EDD
        cmp     dx, 1
        jns     L12EB9
        jmp     short L12EA5

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down
L12EEF:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
L12EF9:
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L12EF9
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L12EDD
        cmp     dx, 1
        jns     L12EB9

        ; Column done: next column, in the next plane (as at L12EA5)
        pop     di
        dec     bx
        je      L12F19
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L12F16
        mov     ah, SC_MAP_PLANE0
        inc     di
L12F16:
        jmp     near ptr L12E57
L12F19:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_Unclipped_EMM_Frame ENDP

; void near Advance_Unclipped_EMM_Pages(void), with SI the offset in the page frame
;
; Moves the EMS mapping of Draw_Unclipped_EMM_Frame and Draw_Unclipped_EMM_Remap_Frame on by three pages, for a column that starts
; past the third page of the page frame: maps logical pages cs_ems_page + 3 to + 6 of handle
; cs_ems_handle into physical pages 0 to 3, records the new first page in cs_ems_page, and moves
; SI, the offset in the page frame (C000h or more), back by three pages.
;
; Returns SI less C000h. Changes CX, DX, SI, cs_ems_page and the flags; keeps AX (the plane in
; AH, through CX) and BX (the columns left); EMM_Map_Four_Pages_Multiple saves the rest.
_Advance_Unclipped_EMM_Pages PROC NEAR
        push    bx
        mov     cx, ax

        ; EMS: map the four pages from cs_ems_page + 3 on
        mov     bx, cs_ems_page
        inc     bx
        inc     bx
        inc     bx
        mov     cs_ems_page, bx
        mov     dx, cs_ems_handle
        push    dx
        push    bx
        call    _EMM_Map_Four_Pages_Multiple
        add     sp, 4

        ; The same bytes now lie three pages lower in the page frame
        sub     si, 3 * EMS_PAGE_SIZE
        mov     ax, cx
        pop     bx
        ret
_Advance_Unclipped_EMM_Pages ENDP

; void far Draw_Unclipped_EMM_Remap_Frame(int x, int y, unsigned header)
;
; Draws a whole frame whose first column is at DS:SI, which Draw_Unclipped_EMM_Frame has mapped into the EMS
; page frame, as Draw_Unclipped_Remap_Frame does: at screen column x ([bp+6]), row y ([bp+8]) of the page at
; segment draw_page_seg, cs_pic_width columns, a colour PIC_REMAP (E8h) or more recolouring the pixel
; already on the page through colour-remap table (colour - E8h) at segment remap_tables_seg + 16 * that
; number. Moves the mapping on by three pages (Advance_Unclipped_EMM_Pages) whenever a column starts past the
; third. header ([bp+0Ah]) is not read. Draw_Unclipped_EMM_Frame calls it for pictures with remap colours.
;
; Returns nothing. Changes AX, BX, CX, DX, SI, DI, ES, DS and the flags; its caller Draw_Unclipped_EMM_Frame
; saves and restores SI, DI, ES and DS. Expects the direction flag clear. Leaves the
; sequencer's index at SC_MAP_MASK, the graphics controller's at GC_READ_MAP, and both
; registers at the last column's plane.
_Draw_Unclipped_EMM_Remap_Frame PROC FAR
        push    bp
        mov     bp, sp

        ; ES = the page's row y: draw_page_seg + y * 5 (80 bytes, 5 paragraphs, a row)
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, pic_y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the byte within the row; AH = plane x mod 4 in the high nibble and its
        ; map mask bit in the low nibble
        mov     ax, pic_x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        mov     di, bx
        and     ax, VGA_PLANES - 1
        mov     cl, al
        shl     cl, 1
        shl     cl, 1
        shl     cl, 1
        shl     cl, 1
        mov     bx, offset DGROUP:_frame_plane_masks
        add     bx, ax
        mov     al, byte ptr [bx]
        mov     ah, al
        or      ah, cl

        ; DS = the page frame again (SI is still the frame's first column); BX = columns left
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx
        mov     bx, cs_pic_width

        ; Next column: keep its start on the page; past the third page, move the mapping on
L12F8D:
        push    di
        cmp     si, 3 * EMS_PAGE_SIZE
        jb      L12F97
        call    _Advance_Unclipped_EMM_Pages

        ; Read from this column's plane, for the remap colours
L12F97:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, ah
        shr     al, 1
        shr     al, 1
        shr     al, 1
        shr     al, 1
        out     dx, al

        ; Write to this column's plane only
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, ah
        and     al, SC_MAP_ALL
        out     dx, al

        ; PIC_EMPTY_COLUMN: nothing to draw. Else DX = the bytes of runs that follow; bit 15
        ; marks a column with repeat codes
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      L12FFB
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L12FC7
        jmp     near ptr L13054

        ; Plain column. Next run: move DI down past its gap (gap * 80, as gap * 5 * 16),
        ; CX = its count; take the run's two bytes and its pixels off DX
L12FC7:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Store the run's pixels down the column; remap colours go to L1301D
L12FEB:
        lodsb
        cmp     al, PIC_REMAP
        jae     L1301D
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L12FEB
        cmp     dx, 1
        jns     L12FC7

        ; Column done: next column, in the next plane (number + 10h in the high nibble,
        ; mask bit shifted left); after plane 3, plane 0 of the next byte
L12FFB:
        pop     di
        dec     bx
        je      L1301B
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L13016
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
L13016:
        or      ah, cl
        jmp     near ptr L12F8D
L1301B:
        pop     bp
        ret

        ; Remap colour: DS = table (AL - E8h), at remap_tables_seg + 16 * its number, read from DGROUP;
        ; replace the page's pixel by its entry in the table
L1301D:
        sub     al, PIC_REMAP
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _remap_tables_seg
        mov     ds, si
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L12FEB
        cmp     dx, 1
        js      L12FFB
        jmp     near ptr L12FC7

        ; Column with repeat codes. Next run: move DI down past its gap (gap * 80), CX = its
        ; count of bytes; take the run's two bytes and its pixel bytes off DX
L13054:
        and     dx, 7FFFh
L13058:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Store the run's pixels down the column, expanding repeat codes. A byte below
        ; PIC_REPEAT is below PIC_REMAP too, so the remap test never succeeds
L1307C:
        lodsb
        cmp     al, PIC_REPEAT
        jae     L130CC
        cmp     al, PIC_REMAP
        jae     L13095
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L1307C
        cmp     dx, 1
        jns     L13058
        jmp     near ptr L12FFB
        db      5Dh, 0CBh                       ; unreachable: pop bp; retf

        ; Remap colour, as at L1301D; never reached (see L1307C)
L13095:
        sub     al, PIC_REMAP
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _remap_tables_seg
        mov     ds, si
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L1307C
        cmp     dx, 1
        jns     L13054
        jmp     near ptr L12FFB

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down; a remap colour
        ; goes to L130EF
L130CC:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        cmp     al, PIC_REMAP
        jae     L130EF
L130DA:
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L130DA
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L1307C
        cmp     dx, 1
        jns     L130EC
        jmp     near ptr L12FFB
L130EC:
        jmp     near ptr L13058

        ; Repeated remap colour: DS = its table, as at L1301D, then remap each pixel beneath
        ; down the repeat
L130EF:
        sub     al, PIC_REMAP
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _remap_tables_seg
        mov     ds, si
L1310C:
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row (movsb moved DI on by one)
        loop    L1310C
        pop     ds
        pop     si
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        dec     cx
        je      L13125
        jmp     near ptr L1307C
L13125:
        cmp     dx, 1
        jns     L130EC
        jmp     near ptr L12FFB
        db      5Dh, 0CBh                       ; unreachable: pop bp; retf
_Draw_Unclipped_EMM_Remap_Frame ENDP

S12A60_TEXT ENDS
        END
