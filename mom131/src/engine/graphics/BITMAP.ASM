; Segment at file offset 0x16F90, written in assembly (ASSEMBLY.md: TASM segments).
; Bitmaps: decoding a picture's frames into a bitmap in memory (Prepare_Frame_Bitmap, Decode_Frame_To_Bitmap, and
; Decode_EMM_Frame_To_Bitmap with Map_Next_EMM_Frame_Pages for a picture in EMS), drawing a bitmap onto the off-screen page of
; the unchained 256-colour screen (Draw_Bitmap_Part, Draw_Remap_Bitmap_Part), and work on bitmaps in memory: copy
; and mask one onto another, mirror, recolour, clear (Far_Zero_Bytes), shrink and enlarge (Shrink_Bitmap,
; Enlarge_Bitmap), dissolve (Dissolve_Bitmap), and grey out or tint by brightness (Greyscale_Bitmap, Tint_Bitmap and its
; unused copy Unused_Tint_Bitmap_Copy); and Random_Number, a random number generator.
;
; A bitmap is a header paragraph, then its pixels column by column from offset BMP_PIXELS, each
; column height bytes top to bottom. Colour 0 is transparent. Frames (the format FRAME.ASM
; describes) decode into a bitmap column by column: a gap moves down the column, leaving the
; bitmap's pixels there as they were.

        INCLUDE HARDWARE.INC

; A bitmap's header, its first paragraph
BMP_WIDTH       EQU     00h     ; word: width, the number of columns
BMP_HEIGHT      EQU     02h     ; word: height, the bytes of each column
BMP_REMAP_FLAG  EQU     08h     ; byte: nonzero if colours PIC_REMAP and up are remaps
BMP_PIXELS      EQU     10h     ; offset of the first column's top pixel

; A picture's header: the first bytes of the picture, in conventional memory and, for a picture
; in EMS, at the start of its data there
PIC_WIDTH       EQU     00h     ; word: width, the number of columns
PIC_EMM_HANDLE  EQU     0Ah     ; byte (conventional copy): EMS handle holding the picture's data
PIC_EMM_PAGE    EQU     0Bh     ; byte (conventional copy): logical page where the data starts
PIC_EMM_OFFSET  EQU     0Ch     ; word (conventional copy): the data's offset in that page
PIC_FRAME_OFFSETS EQU   12h     ; dwords: each frame's offset from the picture's start; a
                                ; frame's columns start one byte after it

; Pixel bytes of a frame or bitmap
PIC_EMPTY_COLUMN EQU    0FFh    ; a column's first byte: the column has no pixels
PIC_REPEAT      EQU     0E0h    ; columns with repeat codes: this byte and up is a repeat code
PIC_REMAP       EQU     0E8h    ; this colour and up picks colour-remap table
                                ; (colour - PIC_REMAP) of the 24 at segment remap_tables_seg

        EXTRN   _EMM_Map_Four_Pages_Multiple:FAR                  ; map 4 EMS pages of a handle (EMS.ASM)
        EXTRN   _Next_Random_Register:FAR                  ; AX = next value of a 16-bit shift register (VGADRAW.ASM)

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _draw_page_seg:WORD                    ; segment of the page drawn to
        EXTRN   _palette_seg:WORD                    ; segment of the shadow palette (VGAPAL.ASM)
        EXTRN   _grey_remap_seg:WORD                    ; segment of a scratch colour table
        PUBLIC  _bitmap_plane_masks
        db      0, 0                            ; two bytes before the table, unused here
_bitmap_plane_masks db      1, 2, 4, 8                      ; SC_MAP_MASK bit of planes 0 to 3
        EXTRN   _emm_page_frame:WORD                    ; segment of the EMS page frame
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
_DATA   ENDS

BITMAP_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:BITMAP_TEXT, DS:DGROUP
        PUBLIC  _Prepare_Frame_Bitmap, _Decode_Frame_To_Bitmap, _Decode_EMM_Frame_To_Bitmap, _Map_Next_EMM_Frame_Pages, _Draw_Bitmap_Part
        PUBLIC  _Draw_Remap_Bitmap_Part, _Copy_Bitmap_Part, _Flip_Bitmap_Horizontally, _Replace_Bitmap_Color, _Get_Bitmap_Color_Brightness
        PUBLIC  _Mask_Bitmap_Columns, _Far_Zero_Bytes, _Shrink_Bitmap, _Enlarge_Bitmap, _Dissolve_Bitmap
        PUBLIC  _Greyscale_Bitmap, _Tint_Bitmap, _Unused_Tint_Bitmap_Copy, _Random_Number

; Variables in the code segment (the words between the routines), which the routines use while
; DS points elsewhere; the names below are those of the variables the hardware routines use
cs_ems_page     EQU     <word ptr cs:L1707E>    ; Decode_EMM_Frame_To_Bitmap: logical page in physical page 0
cs_ems_handle   EQU     <word ptr cs:L17080>    ; Decode_EMM_Frame_To_Bitmap: the picture's EMS handle
cs_ems_columns  EQU     <word ptr cs:L17082>    ; Decode_EMM_Frame_To_Bitmap: columns left to decode
cs_rows         EQU     <word ptr cs:L171DD>    ; Draw_Bitmap_Part: rows to draw in each column
cs_skip         EQU     <word ptr cs:L171E1>    ; Draw_Bitmap_Part: bitmap bytes skipped between columns

; void far Prepare_Frame_Bitmap(unsigned pic, unsigned bitmap, int frame)
;
; Makes a blank bitmap the size of picture pic, ready for its frame to be decoded into it.
;
; Game logic (no hardware). Copies the width and height of picture pic ([bp+6], the segment of
; its header) into the header of bitmap ([bp+8], a segment), sets word 4 to DE0Ah, word 6 to
; frame ([bp+0Ah]) and word 8 to 0 (so the bitmap has no remap flag), and clears its
; width * height pixels to 0, rounded up to whole words.
; Draw_Picture_To_Bitmap calls it before decoding the frame into the bitmap.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Prepare_Frame_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        mov     cx, word ptr [bp+0Ah]
        mov     ds, ax
        mov     es, bx
        mov     si, 0
        mov     di, 0
        movsw
        movsw
        mov     ax, 0DE0Ah
        stosw
        mov     ax, cx
        stosw
        mov     ax, 0
        stosw
        mov     di, 10h
        mov     si, 0
        lodsw
        mov     bx, ax
        lodsw
        mul     bx
        mov     cx, ax
        inc     cx
        shr     cx, 1
        xor     ax, ax
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L16FD8 LABEL BYTE
        db      0, 0                            ; Decode_Frame_To_Bitmap: columns left to decode
_Prepare_Frame_Bitmap ENDP

; void far Decode_Frame_To_Bitmap(unsigned frame_off, unsigned frame_seg, unsigned bitmap)
;
; Decodes a frame of a picture in conventional memory over the pixels of a bitmap.
;
; Game logic (no hardware). Decodes the frame whose first column is at frame_seg:frame_off
; ([bp+8]:[bp+6]) into bitmap ([bp+0Ah], a segment), whose header gives the columns (its width)
; and their length (its height): each run's pixels are copied in, repeat codes expanded, and
; the gaps leave the bitmap's pixels as they were.
; Draw_Picture_To_Bitmap calls it for the frame, after the frames before it where the picture asks for them.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and L16FD8; saves SI, DI, ES and DS.
; Expects the direction flag clear.
_Decode_Frame_To_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+0Ah]
        mov     es, ax
        mov     di, 10h
        mov     si, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     word ptr cs:L16FD8, ax
L16FF9:
        push    di
        lodsb
        cmp     al, 0FFh
        je      L1701F
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L17032
L17009:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        rep movsb
        cmp     dx, 1
        jns     L17009
L1701F:
        pop     di
        add     di, word ptr es:[2]
        dec     word ptr cs:L16FD8
        jne     L16FF9
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L17032:
        and     dx, 7FFFh
L17036:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L17045:
        lodsb
        cmp     al, 0E0h
        jae     L17065
        stosb
        loop    L17045
        cmp     dx, 1
        jns     L17036
        pop     di
        add     di, word ptr es:[2]
        dec     word ptr cs:L16FD8
        jne     L16FF9
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L17065:
        and     al, 1Fh
        inc     al
        mov     bx, cx
        mov     cl, al
        xor     ch, ch
        lodsb
        rep stosb
        mov     cx, bx
        dec     cx
        loop    L17045
        cmp     dx, 1
        jns     L17036
        jmp     short L1701F
L1707E LABEL BYTE
        db      0, 0                            ; cs_ems_page
L17080 LABEL BYTE
        db      0, 0                            ; cs_ems_handle
L17082 LABEL BYTE
        db      0, 0                            ; cs_ems_columns
_Decode_Frame_To_Bitmap ENDP

; Stack slots of Decode_EMM_Frame_To_Bitmap, after its push bp; mov bp, sp
; (far call: [bp+2] return offset, [bp+4] return segment)
ems_pic         EQU     <word ptr [bp+6]>       ; segment of the picture's header
ems_frame       EQU     <word ptr [bp+8]>       ; number of the frame to decode
ems_bitmap      EQU     <word ptr [bp+0Ah]>     ; segment of the bitmap decoded into

; void far Decode_EMM_Frame_To_Bitmap(unsigned pic, int frame, unsigned bitmap)
;
; Decodes a frame of a picture held in EMM (expanded memory) over the pixels of a bitmap.
;
; Decodes frame frame ([bp+8]) of a picture held in EMS, whose header in conventional memory is
; at segment pic ([bp+6]), into bitmap ([bp+0Ah], a segment), as Decode_Frame_To_Bitmap does for a picture in
; conventional memory. Maps the picture's first four pages into the EMS page frame (EMM_Map_Four_Pages_Multiple)
; to read the frame's offset, then the four pages from the frame's on, and moves the mapping on
; by three pages (Map_Next_EMM_Frame_Pages) whenever a column starts past the third. Draw_Picture_To_Bitmap calls it for
; pictures whose header has an EMS handle.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_ems_page, cs_ems_handle and
; cs_ems_columns; saves SI, DI, ES and DS. Expects the direction flag clear. Leaves the frame's
; pages mapped in the page frame.
_Decode_EMM_Frame_To_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = ES = the header in conventional memory; its width is the columns to decode
        mov     ax, ems_pic
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[PIC_WIDTH]
        mov     cs_ems_columns, ax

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
        ; byte before its columns (inc leaves CF alone, so the adc adds add si's carry instead)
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
        jb      L170F9
        and     dx, EMS_PAGE_SIZE - 1
        inc     ax
        inc     ax
        inc     ax
L170F9:
        mov     cs_ems_page, ax

        ; EMS: map the four pages from the frame's page on; DS:SI = the frame's first column
        mov     si, dx
        mov     bx, ax
        mov     dx, word ptr es:[PIC_EMM_HANDLE]
        xor     dh, dh
        mov     cs_ems_handle, dx
        push    dx
        push    bx
        call    _EMM_Map_Four_Pages_Multiple
        add     sp, 4

        ; ES:DI = the bitmap's first pixel; DS = the page frame again
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, ems_bitmap
        mov     es, ax
        mov     di, BMP_PIXELS
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx

        ; Next column: keep its start in the bitmap; past the third page, move the mapping on
L1712A:
        push    di
        cmp     si, 3 * EMS_PAGE_SIZE
        jb      L17134
        call    _Map_Next_EMM_Frame_Pages

        ; PIC_EMPTY_COLUMN: nothing to decode. Else DX = the bytes of runs that follow; bit
        ; 15 marks a column with repeat codes
L17134:
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      L17159
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L1716C

        ; Plain column. Next run: move DI down past its gap, CX = its count; take the run's
        ; two bytes and its pixels off DX, and copy the pixels
L17143:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        rep movsb
        cmp     dx, 1
        jns     L17143

        ; Column done: DI = the next column's top, a bitmap height further on
L17159:
        pop     di
        add     di, word ptr es:[BMP_HEIGHT]
        dec     cs_ems_columns
        jne     L1712A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Column with repeat codes. Next run: move DI down past its gap, CX = its count of
        ; bytes, taken off DX with the run's two bytes
L1716C:
        and     dx, 7FFFh
L17170:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Copy the run's pixels, expanding repeat codes
L1717F:
        lodsb
        cmp     al, PIC_REPEAT
        jae     L1719F
        stosb
        loop    L1717F
        cmp     dx, 1
        jns     L17170

        ; Column done (as at L17159)
        pop     di
        add     di, word ptr es:[BMP_HEIGHT]
        dec     cs_ems_columns
        jne     L1712A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Repeat code: store the next byte (code AND 1Fh) + 1 times; the code and colour
        ; bytes both count in the run (CX kept in BX meanwhile)
L1719F:
        and     al, 1Fh
        inc     al
        mov     bx, cx
        mov     cl, al
        xor     ch, ch
        lodsb
        rep stosb
        mov     cx, bx
        dec     cx
        loop    L1717F
        cmp     dx, 1
        jns     L17170
        jmp     short L17159
_Decode_EMM_Frame_To_Bitmap ENDP

; Map_Next_EMM_Frame_Pages (near, no arguments)
;
; Maps the next EMM pages of the picture Decode_EMM_Frame_To_Bitmap is decoding, once its columns pass the third page.
;
; Moves Decode_EMM_Frame_To_Bitmap's EMS mapping on by three pages, for a column that starts past the third page
; of the page frame: maps logical pages cs_ems_page + 3 to + 6 of handle DX, and moves SI, the
; offset in the page frame (C000h or more), back by three pages. It then adds one more to
; cs_ems_page, which holds the old page + 4, so a second move in one frame would map a page too
; far. It takes the handle from DX, not cs_ems_handle: DX holds the handle only until Decode_EMM_Frame_To_Bitmap
; has decoded a column with pixels, which leaves DX 0.
;
; Returns SI less C000h. Changes SI, cs_ems_page and the flags; saves AX and BX (EMM_Map_Four_Pages_Multiple
; saves the rest).
_Map_Next_EMM_Frame_Pages PROC NEAR
        push    bx
        push    ax

        ; EMS: map the four pages from cs_ems_page + 3 on, of handle DX
        mov     bx, cs_ems_page
        add     bx, 3
        mov     cs_ems_page, bx
        push    dx
        push    bx
        call    _EMM_Map_Four_Pages_Multiple
        add     sp, 4

        ; The same bytes now lie three pages lower in the page frame
        sub     si, 3 * EMS_PAGE_SIZE
        inc     cs_ems_page
        pop     ax
        pop     bx
        ret
L171DD LABEL BYTE
        db      0, 0                            ; cs_rows; Copy_Bitmap_Part, Mask_Bitmap_Columns: rows per column
L171DF LABEL BYTE
        db      0, 0                            ; columns left (Copy_Bitmap_Part to Dissolve_Bitmap)
L171E1 LABEL BYTE
        db      0, 0                            ; cs_skip
_Map_Next_EMM_Frame_Pages ENDP

; Stack slots of Draw_Bitmap_Part, after its push bp; mov bp, sp
; (far call: [bp+2] return offset, [bp+4] return segment)
bmp_x           EQU     <word ptr [bp+6]>       ; screen column of the first column drawn
bmp_y           EQU     <word ptr [bp+8]>       ; screen row of the first row drawn
bmp_start       EQU     <word ptr [bp+0Ah]>     ; offset in the bitmap of the first pixel drawn
bmp_seg         EQU     <word ptr [bp+0Ch]>     ; segment of the bitmap
bmp_columns     EQU     <word ptr [bp+0Eh]>     ; columns to draw
bmp_rows        EQU     <word ptr [bp+10h]>     ; rows to draw
bmp_skip        EQU     <word ptr [bp+12h]>     ; bitmap bytes from a column's last row drawn
                                                ; to the next column's first

; void far Draw_Bitmap_Part(int x, int y, unsigned start, unsigned bitmap, int columns, int rows,
;                    int skip)
;
; Draws part of a bitmap (all of it, or the part a window clips it to) onto the drawing page.
;
; Hardware (VGA sequencer). Draws a bitmap (segment bitmap, [bp+0Ch]) at screen column x
; ([bp+6]), row y ([bp+8]) of the page at segment draw_page_seg: columns ([bp+0Eh]) columns of
; rows ([bp+10h]) pixels, from offset start ([bp+0Ah]) in the bitmap, skipping skip ([bp+12h])
; bitmap bytes after each column, so that a clipped part of the bitmap can be drawn. Colour 0
; is transparent. A bitmap with the remap flag goes to Draw_Remap_Bitmap_Part, which also draws colours
; PIC_REMAP and up as remaps. Draw_Bitmap calls it for a whole bitmap, Draw_Bitmap_Clipped clips one and
; calls it.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear. Leaves the sequencer's index at SC_MAP_MASK and the map mask at the
; last column's plane.
_Draw_Bitmap_Part PROC FAR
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
        mov     ax, bmp_y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the byte within the row; AH = plane x mod 4 in the high nibble and its
        ; map mask bit in the low nibble
        mov     ax, bmp_x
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
        mov     si, offset DGROUP:_bitmap_plane_masks
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl

        ; Keep the rows and the skip in the code segment, since DS is about to change
        mov     cx, bmp_rows
        mov     cs_rows, cx
        mov     cx, bmp_skip
        mov     cs_skip, cx

        ; DS:SI = the first pixel drawn, BX = columns left to draw
        mov     si, bmp_start
        mov     bx, bmp_columns
        mov     cx, bmp_seg
        mov     ds, cx

        ; Remap flag: Draw_Remap_Bitmap_Part draws it
        cmp     byte ptr ds:[BMP_REMAP_FLAG], 0
        je      L1724E
        call    _Draw_Remap_Bitmap_Part
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; AH = the map mask bit alone
L1724E:
        and     ah, SC_MAP_ALL

        ; Next column: keep its start on the page; enable writes to its plane only
L17251:
        push    di
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; Copy the column's pixels down the page, skipping colour 0
        mov     cx, cs_rows
L1725D:
        lodsb
        cmp     al, 0
        je      L17281
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L1725D

        ; Column done: skip the bitmap's clipped rows; next column, in the next plane; after
        ; plane 3, plane 0 of the next byte
        add     si, cs_skip
        pop     di
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L17278
        mov     ah, SC_MAP_PLANE0
        inc     di
L17278:
        dec     bx
        jne     L17251
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Colour 0: leave the page's pixel, down a row
L17281:
        add     di, VGA_ROW_BYTES
        loop    L1725D

        ; Column done (as above)
        add     si, cs_skip
        pop     di
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L17296
        mov     ah, SC_MAP_PLANE0
        inc     di
L17296:
        dec     bx
        jne     L17251
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_Bitmap_Part ENDP

; Draw_Remap_Bitmap_Part (near; registers set by Draw_Bitmap_Part)
;
; Draws part of a bitmap whose colours E8h and up recolour, through a remap table, what is
; already on the page; Draw_Bitmap_Part's path for a bitmap with the remap flag.
;
; Hardware (VGA sequencer and graphics controller). Draws from DS:SI onto the page at ES:DI, BX
; columns of cs_rows pixels, skipping cs_skip bitmap bytes after each column, AH holding the
; first column's plane in its high nibble and that plane's map mask bit in its low nibble. As
; Draw_Bitmap_Part does, except that a pixel of colour PIC_REMAP (E8h) or more recolours the pixel
; already on the page through colour-remap table (colour - E8h), at segment remap_tables_seg +
; 16 * that number; to read that pixel it sets the graphics controller's read map to each
; column's plane.
; It starts each column from its own top, jumping back to itself.
;
; Returns nothing. Changes AX, BX (to 0), CX, DX, SI, DI and the flags. Leaves the sequencer's
; index at SC_MAP_MASK, the graphics controller's at GC_READ_MAP, and both registers at the last
; column's plane.
_Draw_Remap_Bitmap_Part PROC NEAR
        ; Next column: keep its start on the page; read from its plane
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

        ; Copy the column's pixels down the page, skipping colour 0 and remapping E8h-FFh
        mov     cx, cs_rows
L172C3:
        lodsb
        cmp     al, 0
        je      L172F7
        cmp     al, PIC_REMAP
        jae     L17306
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L172C3

        ; Column done: skip the bitmap's clipped rows
        add     si, cs_skip
        pop     di
        dec     bx
        je      L172F6

        ; Next column, in the next plane (number + 10h in the high nibble, mask bit shifted
        ; left); after plane 3, plane 0 of the next byte
L172DB:
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L172F2
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
L172F2:
        or      ah, cl
        jmp     short _Draw_Remap_Bitmap_Part
L172F6:
        ret

        ; Colour 0: leave the page's pixel, down a row; at the column's end, as above
L172F7:
        add     di, VGA_ROW_BYTES
        loop    L172C3
        add     si, cs_skip
        pop     di
        dec     bx
        jne     L172DB
        ret

        ; Remap colour: DS = table (AL - E8h), at remap_tables_seg + 16 * its number, read from DGROUP;
        ; replace the page's pixel by its entry in the table
L17306:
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
        loop    L172C3

        ; Column done, and the next column's plane, as at L172DB
        add     si, cs_skip
        pop     di
        dec     bx
        je      L172F6
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L17355
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
L17355:
        or      ah, cl
        jmp     near ptr _Draw_Remap_Bitmap_Part
_Draw_Remap_Bitmap_Part ENDP

; void far Copy_Bitmap_Part(unsigned dst_off, unsigned dst, unsigned src_off, unsigned src,
;                    int dst_skip, int src_skip, int columns, int rows)
;
; Copies the solid (nonzero) pixels of part of one bitmap onto another.
;
; Game logic (no hardware). Copies part of bitmap src ([bp+0Ch], a segment) onto bitmap dst
; ([bp+8]), colour 0 transparent: columns ([bp+12h]) columns of rows ([bp+14h]) pixels, from
; offset src_off ([bp+0Ah]) to offset dst_off ([bp+6]), then skipping src_skip ([bp+10h]) and
; dst_skip ([bp+0Eh]) bytes to the next column of each. Draw_Bitmap_To_Bitmap clips and calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, L171DD and L171DF; saves SI, DI, ES and
; DS. Expects the direction flag clear.
_Copy_Bitmap_Part PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     di, word ptr [bp+6]
        mov     si, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+0Eh]
        mov     dx, word ptr [bp+10h]
        mov     ax, word ptr [bp+14h]
        mov     word ptr cs:L171DD, ax
        mov     ax, word ptr [bp+12h]
        mov     word ptr cs:L171DF, ax
        mov     ax, word ptr [bp+8]
        mov     es, ax
        mov     ax, word ptr [bp+0Ch]
        mov     ds, ax
L17385:
        mov     cx, word ptr cs:L171DD
L1738A:
        lodsb
        inc     di
        cmp     al, 0
        je      L17392
        dec     di
        stosb
L17392:
        loop    L1738A
        add     di, bx
        add     si, dx
        dec     word ptr cs:L171DF
        jne     L17385
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Copy_Bitmap_Part ENDP

; void far Flip_Bitmap_Horizontally(unsigned bitmap)
;
; Flips a bitmap left to right in place.
;
; Game logic (no hardware). Swaps the first and last columns of bitmap ([bp+6], a segment), its
; second and second last, and so on; with an odd width the middle column stays. Draw_Alchemy_Panel
; calls it to turn the alchemy picture round for converting mana to gold.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Flip_Bitmap_Horizontally PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     es, ax
        mov     bx, word ptr ds:[0]
        mov     cx, word ptr ds:[2]
        mov     ax, bx
        dec     ax
        mul     cx
        add     ax, 10h
        mov     si, ax
        mov     di, 10h
        shr     bx, 1
        mov     dx, cx
L173CC:
        mov     cx, dx
L173CE:
        lodsb
        mov     ah, byte ptr es:[di]
        stosb
        dec     si
        mov     byte ptr es:[si], ah
        inc     si
        loop    L173CE
        sub     si, dx
        sub     si, dx
        dec     bx
        jne     L173CC
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Flip_Bitmap_Horizontally ENDP

; void far Replace_Bitmap_Color(unsigned bitmap, int from, int to)
;
; Recolours a bitmap: every pixel of colour from becomes colour to, as for a wizard's banner.
;
; Game logic (no hardware). Bitmap ([bp+6], a segment), from (low byte of [bp+8]), to (low
; byte of [bp+0Ah]).
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Replace_Bitmap_Color PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     bl, byte ptr [bp+8]
        mov     bh, byte ptr [bp+0Ah]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[0]
        mov     dx, word ptr ds:[2]
        mul     dx
        mov     cx, ax
        mov     si, 10h
        mov     di, 10h
L1740C:
        lodsb
        inc     di
        cmp     al, bl
        jne     L17416
        dec     di
        mov     al, bh
        stosb
L17416:
        loop    L1740C
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Replace_Bitmap_Color ENDP

; void far Get_Bitmap_Color_Brightness(unsigned bitmap, unsigned char *table)
;
; Gets the brightness of each colour a bitmap uses, into a 256-byte table (FFh: not used).
;
; Game logic (no hardware). Fills the 256 bytes at table ([bp+8], near, in DGROUP) with the
; brightness of each colour that bitmap ([bp+6], a segment) uses: red + green + blue / 2 of its
; entry in the shadow palette (palette_seg), 0 to 157; FFh for colours it does not use, and for
; colour 0 always. Recolor_Bitmap_Brightness_Steps calls it.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear and DS = DGROUP.
_Get_Bitmap_Color_Brightness PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, ds
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     bx, di
        mov     al, 0FFh
        mov     cx, 100h
        rep stosb
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     si, 10h
        mov     ax, word ptr ds:[0]
        mov     dx, word ptr ds:[2]
        mul     dx
        mov     cx, ax
        xor     ah, ah
L1744A:
        lodsb
        cmp     al, 0
        je      L17456
        mov     di, bx
        add     di, ax
        xor     al, al
        stosb
L17456:
        loop    L1744A
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     si, 0
        mov     cx, 100h
        mov     di, bx
L1746A:
        mov     al, byte ptr es:[di]
        cmp     al, 0FFh
        je      L17488
        lodsb
        mov     ah, al
        lodsb
        add     ah, al
        lodsb
        shr     al, 1
        add     ah, al
        mov     byte ptr es:[di], ah
        inc     di
        loop    L1746A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L17488:
        inc     di
        add     si, 3
        loop    L1746A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Get_Bitmap_Color_Brightness ENDP

; void far Mask_Bitmap_Columns(unsigned dst_off, unsigned dst, unsigned src_off, unsigned src,
;                    int dst_skip, int src_skip, int columns, int rows)
;
; Masks part of bitmap dst by bitmap src: makes transparent each pixel of dst under a
; transparent pixel of src.
;
; Game logic (no hardware). Takes the same arguments as Copy_Bitmap_Part: dst ([bp+8]) and src
; ([bp+0Ch]) are segments; columns ([bp+12h]) columns of rows ([bp+14h]) pixels, from offset
; src_off ([bp+0Ah]) and dst_off ([bp+6]), then skipping src_skip ([bp+10h]) and dst_skip
; ([bp+0Eh]) bytes to the next column of each. Mask_Bitmap clips and calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, L171DD and L171DF; saves SI, DI, ES and
; DS. Expects the direction flag clear.
_Mask_Bitmap_Columns PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     di, word ptr [bp+6]
        mov     si, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+0Eh]
        mov     dx, word ptr [bp+10h]
        mov     ax, word ptr [bp+14h]
        mov     word ptr cs:L171DD, ax
        mov     ax, word ptr [bp+12h]
        mov     word ptr cs:L171DF, ax
        mov     ax, word ptr [bp+8]
        mov     es, ax
        mov     ax, word ptr [bp+0Ch]
        mov     ds, ax
L174BF:
        mov     cx, word ptr cs:L171DD
L174C4:
        lodsb
        inc     di
        cmp     al, 0
        jne     L174CC
        dec     di
        stosb
L174CC:
        loop    L174C4
        add     di, bx
        add     si, dx
        dec     word ptr cs:L171DF
        jne     L174BF
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Mask_Bitmap_Columns ENDP

; void far Far_Zero_Bytes(unsigned off, unsigned seg, unsigned count)
;
; Sets count bytes at seg:off to 0 (transparent, in a bitmap).
;
; Game logic (no hardware). count is [bp+0Ah], seg:off [bp+8]:[bp+6].
; Unused_Clear_Bitmap_Outside_Rect and Clear_Bitmap_Rectangle clear parts of a bitmap with it.
;
; Returns nothing. Changes AX, CX and the flags; saves SI, DI, ES and DS. Expects the direction
; flag clear.
_Far_Zero_Bytes PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     cx, word ptr [bp+0Ah]
        mov     di, word ptr [bp+6]
        mov     ax, word ptr [bp+8]
        mov     es, ax
        xor     al, al
        rep stosb
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
cs_scale_fraction LABEL BYTE
        db      0, 0                            ; Shrink_Bitmap, Enlarge_Bitmap: column step's fraction
cs_scale_step LABEL BYTE
        db      0, 0                            ; Shrink_Bitmap, Enlarge_Bitmap: column step, 1/256ths
cs_scale_old_height LABEL BYTE
        db      0, 0                            ; Shrink_Bitmap, Enlarge_Bitmap: the old height
_Far_Zero_Bytes ENDP

; void far Shrink_Bitmap(unsigned bitmap, int x_percent, int y_percent)
;
; Shrinks a bitmap in place to x_percent of its width and y_percent of its height (1 to 100).
;
; Game logic (no hardware). bitmap ([bp+6]) is a segment, x_percent [bp+8], y_percent [bp+0Ah];
; writes the new size to its header: each new column and row takes the old one at its place,
; stepping through the old in 1/256ths (25600 / percent), the row step kept at [bp-2]. The step
; between old columns multiplies only the old height's low byte (mul ch), a quirk of the
; original. Scale_Bitmap calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, L171DF and cs_scale_fraction to
; cs_scale_old_height; saves SI, DI, ES and DS. Expects the direction flag clear.
_Shrink_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr [bp+8]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[0], ax
        mov     ax, 6400h
        xor     dx, dx
        div     bx
        mov     word ptr cs:cs_scale_step, ax
        mov     ax, word ptr es:[2]
        mov     word ptr cs:cs_scale_old_height, ax
        mov     bx, word ptr [bp+0Ah]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[2], ax
        mov     ax, 6400h
        mov     dx, 0
        div     bx
        mov     word ptr [bp-2], ax
        mov     si, 10h
        mov     di, 10h
        mov     bx, word ptr es:[0]
        mov     word ptr cs:L171DF, bx
        mov     word ptr cs:cs_scale_fraction, 0
        mov     dx, word ptr [bp-2]
        mov     ax, es
        mov     ds, ax
L1756C:
        push    si
        mov     cx, word ptr ds:[2]
        mov     bx, 0
L17574:
        movsb
        dec     si
        add     bx, dx
        mov     al, bh
        xor     bh, bh
        xor     ah, ah
        add     si, ax
        loop    L17574
        pop     si
        mov     cx, word ptr cs:cs_scale_fraction
        add     cx, word ptr cs:cs_scale_step
        mov     ax, word ptr cs:cs_scale_old_height
        mul     ch
        add     si, ax
        xor     ch, ch
        mov     word ptr cs:cs_scale_fraction, cx
        dec     word ptr cs:L171DF
        jne     L1756C
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Shrink_Bitmap ENDP

; void far Enlarge_Bitmap(unsigned bitmap, int x_percent, int y_percent)
;
; Enlarges a bitmap in place to x_percent of its width and y_percent of its height (100 or more).
;
; Game logic (no hardware). bitmap ([bp+6]) is a segment, x_percent [bp+8], y_percent [bp+0Ah];
; writes the new size to its header; as Shrink_Bitmap does, but from the last pixel back to the
; first, so that no old pixel is overwritten before it is read. The bitmap's segment must have
; room for the new size. Scale_Bitmap calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, L171DF and cs_scale_fraction to
; cs_scale_old_height; saves SI, DI, ES and DS. Expects the direction flag clear.
_Enlarge_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        add     ax, 0Fh
        mov     si, ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr [bp+8]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[0], ax
        mov     ax, 6400h
        xor     dx, dx
        div     bx
        mov     word ptr cs:cs_scale_step, ax
        mov     ax, word ptr es:[2]
        mov     word ptr cs:cs_scale_old_height, ax
        mov     bx, word ptr [bp+0Ah]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[2], ax
        mov     ax, 6400h
        mov     dx, 0
        div     bx
        mov     word ptr [bp-2], ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        add     ax, 0Fh
        mov     di, ax
        mov     bx, word ptr es:[0]
        mov     word ptr cs:L171DF, bx
        mov     word ptr cs:cs_scale_fraction, 0
        mov     dx, word ptr [bp-2]
        mov     ax, es
        mov     ds, ax
L17630:
        push    si
        mov     cx, word ptr ds:[2]
        mov     bx, 0
L17638:
        movsb
        dec     di
        dec     di
        dec     si
        add     bx, dx
        mov     al, bh
        xor     bh, bh
        xor     ah, ah
        sub     si, ax
        loop    L17638
        pop     si
        mov     cx, word ptr cs:cs_scale_fraction
        add     cx, word ptr cs:cs_scale_step
        cmp     ch, 0
        je      L1765F
        sub     si, word ptr cs:cs_scale_old_height
        xor     ch, ch
L1765F:
        mov     word ptr cs:cs_scale_fraction, cx
        dec     word ptr cs:L171DF
        jne     L17630
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L17673 LABEL BYTE
        db      0, 0                            ; Dissolve_Bitmap: its shift register's value
L17675 LABEL BYTE                               ; Dissolve_Bitmap: 256 thresholds, 1 to 100
        db      2Ah, 44h, 23h, 1, 46h, 19h
        db      4Fh, 3Bh, 3Fh, 41h, 6, 2Eh, 52h, 1Ch
        db      3Eh, 5Ch, 60h, 2Bh, 1Ch, 25h, 5Ch, 5
        db      3, 36h, 5Dh, 53h, 16h, 11h, 13h, 60h
        db      30h, 1Bh, 48h, 27h, 46h, 0Dh, 44h, 64h
        db      24h, 5Fh, 4, 0Ch, 17h, 22h, 4Ah, 41h
        db      2Ah, 0Ch, 36h, 45h, 30h, 2Dh, 3Fh, 3Ah
        db      26h, 3Ch, 18h, 2Ah, 1Eh, 4Fh, 11h, 24h
        db      5Bh, 2Bh, 59h, 7, 29h, 2Bh, 41h, 31h
        db      2Fh, 6, 5Bh, 1Eh, 47h, 33h, 7, 2
        db      5Eh, 31h, 1Eh, 18h, 55h, 37h, 39h, 29h
        db      43h, 4Dh, 20h, 9, 2Dh, 28h, 1Bh, 18h
        db      26h, 27h, 13h, 53h, 1Eh, 2Ah, 22h, 10h
        db      28h, 3Bh, 5, 1Fh, 4Eh, 7, 4Ah, 57h
        db      16h, 2Eh, 19h, 49h, 47h, 1Eh, 4Eh, 4Ah
        db      62h, 0Dh, 57h, 5Bh, 3Eh, 25h, 38h, 44h
        db      38h, 4Bh, 20h, 35h, 33h, 33h, 2Ah, 19h
        db      43h, 1Fh, 8, 5Ch, 8, 26h, 3Ah, 58h
        db      36h, 54h, 2Eh, 0Ah, 0Ah, 3Bh, 16h, 59h
        db      17h, 2Fh, 7, 1Fh, 0Eh, 45h, 1, 5Ch
        db      3Fh, 38h, 0Bh, 3Ch, 19h, 26h, 31h, 54h
        db      60h, 2Ah, 3, 33h, 5Ch, 25h, 4Bh, 15h
        db      61h, 16h, 31h, 64h, 45h, 55h, 52h, 23h
        db      36h, 64h, 13h, 27h, 1, 59h, 1Ch, 44h
        db      1Dh, 5Eh, 31h, 54h, 8, 16h, 0Bh, 12h
        db      0Eh, 0Fh, 0Ah, 11h, 24h, 34h, 1, 32h
        db      14h, 39h, 63h, 4, 19h, 9, 2Dh, 0Ah
        db      5Ah, 3, 60h, 56h, 5Eh, 2Ch, 18h, 58h
        db      0Fh, 4, 31h, 1, 3Bh, 13h, 51h, 61h
        db      63h, 52h, 5Ah, 63h, 0Ah, 3Ah, 49h, 17h
        db      27h, 5Dh, 27h, 50h, 5Bh, 3Ah, 3Bh, 5Ch
        db      10h, 59h, 39h, 0Ch, 3, 23h, 49h, 38h
        db      1Dh, 2Fh
_Enlarge_Bitmap ENDP

; void far Dissolve_Bitmap(unsigned bitmap, int percent)
;
; Dissolves a bitmap, keeping about percent of its pixels in a random pattern and clearing the rest:
; the callers fade a picture in or out by it, such as a new building in the city view.
;
; Game logic (no hardware). Dissolves bitmap ([bp+6], a segment): sets to 0 each pixel whose
; threshold, from the table at L17675, is above percent (low byte of [bp+8]), keeping about
; percent of every 100. Each column reads the table from a random place, the high byte of the
; next value of Next_Random_Register's shift register (seeded from Random_Number(1000) at each call), and on
; through it, wrapping at its end.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, L17673, L171DF and Random_Number's state;
; saves SI, DI, ES and DS. Expects the direction flag clear.
_Dissolve_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 3E8h
        push    ax
        call    far ptr _Random_Number
        add     sp, 2
        mov     word ptr cs:L17673, ax
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, 10h
        mov     ax, word ptr es:[0]
        mov     word ptr cs:L171DF, ax
        mov     dx, word ptr [bp+8]
        mov     ax, cs
        mov     ds, ax
L177A3:
        mov     ax, word ptr cs:L17673
        call    _Next_Random_Register
        mov     word ptr cs:L17673, ax
        mov     al, ah
        xor     ah, ah
        mov     bx, ax
        mov     si, bx
        add     si, offset L17675
        mov     cx, word ptr es:[2]
L177C1:
        lodsb
        inc     di
        cmp     al, dl
        je      L177CD
        jb      L177CD
        xor     al, al
        dec     di
        stosb
L177CD:
        inc     bx
        xor     bh, bh
        mov     si, bx
        add     si, offset L17675
        loop    L177C1
        dec     word ptr cs:L171DF
        jne     L177A3
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Dissolve_Bitmap ENDP

; void far Greyscale_Bitmap(unsigned bitmap, int base)
;
; Greys out a bitmap: recolours each pixel to one of the 16 colours from base up, by its
; colour's brightness. Draw_Unit_Picture greys a unit's figure with it, Apply_Picture_Effect a picture; both with
; base 1.
;
; Game logic (no hardware). bitmap ([bp+6]) is a segment, base [bp+8]. Builds in the first 256
; bytes at segment grey_remap_seg, for each colour, base plus its brightness (1.5 * red + 1.5 *
; green + blue of its shadow palette (palette_seg) entry) / 16, 0 to 15; then replaces each
; pixel but colour 0 by its byte there.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the table at grey_remap_seg; saves SI, DI, ES
; and DS. Expects the direction flag clear and DS = DGROUP.
_Greyscale_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds
        mov     dx, word ptr [bp+8]
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, 100h
        xor     ah, ah
L17805:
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
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        add     bx, dx
        mov     al, bl
        stosb
        loop    L17805
        pop     ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     bx, word ptr _grey_remap_seg
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      L17861
        xor     bh, bh
        mov     di, 10h
        mov     si, di
L1784C:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      L1785D
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L1784C
        jmp     short L17861
        db      90h
L1785D:
        inc     si
        inc     di
        loop    L1784C
L17861:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_Greyscale_Bitmap ENDP

; void far Tint_Bitmap(unsigned bitmap, int base)
;
; Tints a bitmap: recolours each pixel to one of the 8 colours from base - 7 to base, by its
; colour's brightness, the brighter the lower. Apply_Picture_Effect calls it with base 68h and 28h.
;
; Game logic (no hardware). As Greyscale_Bitmap (bitmap [bp+6], base [bp+8]), but each colour's byte
; is base less its brightness / 32 (0 to 7).
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the table at grey_remap_seg; saves SI, DI, ES
; and DS. Expects the direction flag clear and DS = DGROUP.
_Tint_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds
        mov     dx, word ptr [bp+8]
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, 100h
        xor     ah, ah
L17887:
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
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        mov     dh, dl
        sub     dh, bl
        mov     al, dh
        stosb
        loop    L17887
        pop     ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     bx, word ptr _grey_remap_seg
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      L178E7
        xor     bh, bh
        mov     di, 10h
        mov     si, di
L178D2:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      L178E3
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L178D2
        jmp     short L178E7
        db      90h
L178E3:
        inc     di
        inc     si
        loop    L178D2
L178E7:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_Tint_Bitmap ENDP

; void far Unused_Tint_Bitmap_Copy(unsigned bitmap, int base)
;
; Tints a bitmap: a copy of Tint_Bitmap, the same instruction for instruction. No routine in the
; source calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the table at grey_remap_seg; saves SI, DI, ES
; and DS. Expects the direction flag clear and DS = DGROUP.
_Unused_Tint_Bitmap_Copy PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds
        mov     dx, word ptr [bp+8]
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, 100h
        xor     ah, ah
L1790D:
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
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        mov     dh, dl
        sub     dh, bl
        mov     al, dh
        stosb
        loop    L1790D
        pop     ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     bx, word ptr _grey_remap_seg
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      L1796D
        xor     bh, bh
        mov     di, 10h
        mov     si, di
L17958:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      L17969
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L17958
        jmp     short L1796D
        db      90h
L17969:
        inc     di
        inc     si
        loop    L17958
L1796D:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
cs_random_low LABEL BYTE
        db      93h, 28h                        ; Random_Number: state, low word
cs_random_high LABEL BYTE
        db      0Ah, 0                          ; Random_Number: state, high word
_Unused_Tint_Bitmap_Copy ENDP

; int far Random_Number(int n)
;
; Returns a random number from 0 to n - 1 (n, [bp+6], 0 taken as 1); Dissolve_Bitmap seeds its
; dissolve with it.
;
; Game logic (no hardware). Steps a 32-bit linear feedback shift register
; (cs_random_high:cs_random_low; new bit 31 = bits 0, 1, 2, 4, 6 and 31 XORed) nine times,
; restarts it at 30BEh if it reaches 0, and gives its low 10 bits modulo n, so never more than
; 1023. The word at [bp-2] gathers the new bits but is never read.
;
; Returns the number in AX. Changes BX, CX, DX, the flags, cs_random_low and cs_random_high;
; saves SI, DI, ES and DS.
_Random_Number PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    ds
        push    di
        push    si
        push    es
        cmp     word ptr [bp+6], 0
        jne     L1798C
        mov     word ptr [bp+6], 1
L1798C:
        mov     word ptr [bp-2], 0
        mov     si, word ptr cs:cs_random_low
        mov     di, word ptr cs:cs_random_high
        mov     cx, 9
L1799E:
        mov     ax, si
        mov     bx, si
        mov     dx, di
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        rcr     bx, 1
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        rcr     bx, 1
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        xor     al, dh
        mov     dx, ax
        shr     dx, 1
        rcl     word ptr [bp-2], 1
        shr     ax, 1
        rcr     di, 1
        rcr     si, 1
        loop    L1799E
        cmp     si, 0
        jne     L179E4
        cmp     di, 0
        jne     L179E4
        mov     si, 30BEh
L179E4:
        mov     word ptr cs:cs_random_low, si
        mov     word ptr cs:cs_random_high, di
        mov     ax, si
        and     ax, 3FFh
L179F3:
        cmp     ax, word ptr [bp+6]
        jb      L179FD
        sub     ax, word ptr [bp+6]
        jmp     short L179F3
L179FD:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_Random_Number ENDP

BITMAP_TEXT ENDS
        END
