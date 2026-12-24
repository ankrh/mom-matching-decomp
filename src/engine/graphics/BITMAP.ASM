; Segment at file offset 0x16F90, written in assembly (ASSEMBLY.md: files written in assembly).
; Bitmaps: decoding a picture's frames into a bitmap in memory (Prepare_Frame_Bitmap, Decode_Frame_To_Bitmap, and
; Decode_EMM_Frame_To_Bitmap with Map_Next_EMM_Frame_Pages for a picture in EMS), drawing a bitmap onto the
; off-screen page of the unchained 256-colour screen (Draw_Bitmap_Part, Draw_Remap_Bitmap_Part), and work on
; bitmaps in memory: copy and mask one onto another, mirror, recolour, clear (Far_Zero_Bytes), shrink and
; enlarge (Shrink_Bitmap, Enlarge_Bitmap), dissolve (Dissolve_Bitmap), and grey out or tint by brightness
; (Greyscale_Bitmap, Tint_Bitmap and its unused copy Unused_Tint_Bitmap_Copy); and Random_Number, a random
; number generator.
;
; A bitmap is a header paragraph, then its pixels column by column from offset BMP_PIXELS, each
; column height bytes top to bottom. Colour 0 is transparent. Frames (the format FRAME.ASM
; describes) decode into a bitmap column by column: a gap moves down the column, leaving the
; bitmap's pixels there as they were.

        INCLUDE HARDWARE.INC
        INCLUDE TYPES.INC

; A bitmap's header, its first paragraph
BMP_WIDTH       EQU     00h     ; word: width, the number of columns
BMP_HEIGHT      EQU     02h     ; word: height, the bytes of each column
BMP_MARK        EQU     04h     ; word: BMP_MARK_VALUE, which every routine making a bitmap writes
BMP_FRAME       EQU     06h     ; word: the picture's frame it was decoded from (0 if made blank)
BMP_REMAP_FLAG  EQU     08h     ; byte: nonzero if colours PIC_REMAP and up are remaps
BMP_PIXELS      EQU     10h     ; offset of the first column's top pixel
BMP_MARK_VALUE  EQU     0DE0Ah  ; the word at BMP_MARK

; A picture's header is TYPES.INC's Picture_Header: in conventional memory and, for a picture in
; EMS, at the start of its data there. The frame offsets follow it, from size Picture_Header: a
; dword per frame, its offset from the picture's start; a frame's columns start one byte after it.

; Pixel bytes of a frame or bitmap
PIC_EMPTY_COLUMN EQU    0FFh    ; a column's first byte: the column has no pixels
PIC_RUN_BYTES   EQU     7FFFh   ; else its first two bytes, high byte first: the bytes of its runs,
                                ; with bit 15 set if the runs hold repeat codes
PIC_REPEAT      EQU     0E0h    ; columns with repeat codes: this byte and up is a repeat code
PIC_REPEAT_COUNT EQU    1Fh     ; a repeat code's bits that give the repeats less one
PIC_REMAP       EQU     0E8h    ; this colour and up picks colour-remap table
                                ; (colour - PIC_REMAP) of the 24 at segment remap_tables_seg

; Get_Bitmap_Color_Brightness: a colour's byte in the table while the bitmap does not use it
BRIGHT_UNUSED   EQU     0FFh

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
        PUBLIC  _Prepare_Frame_Bitmap, _Decode_Frame_To_Bitmap, _Decode_EMM_Frame_To_Bitmap
        PUBLIC  _Map_Next_EMM_Frame_Pages, _Draw_Bitmap_Part
        PUBLIC  _Draw_Remap_Bitmap_Part, _Copy_Bitmap_Part, _Flip_Bitmap_Horizontally
        PUBLIC  _Replace_Bitmap_Color, _Get_Bitmap_Color_Brightness
        PUBLIC  _Mask_Bitmap_Columns, _Far_Zero_Bytes, _Shrink_Bitmap, _Enlarge_Bitmap, _Dissolve_Bitmap
        PUBLIC  _Greyscale_Bitmap, _Tint_Bitmap, _Unused_Tint_Bitmap_Copy, _Random_Number

; The variables in the code segment (the words between the routines, each named cs_ and reached
; through CS) hold what the routines need while DS points elsewhere.

; void far Prepare_Frame_Bitmap(unsigned pic, unsigned bitmap, int frame)
;
; Makes a blank bitmap the size of picture pic, ready for its frame to be decoded into it.
;
; Copies the width and height of picture pic (the segment of its header) into the header of
; bitmap (a segment), sets its mark to BMP_MARK_VALUE, its BMP_FRAME word to frame and its
; remap flag to 0, and clears its width * height pixels to 0, rounded up to whole words.
; Draw_Picture_To_Bitmap calls it before decoding the frame into the bitmap.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Prepare_Frame_Bitmap PROC FAR
        ARG     pic:WORD, bitmap:WORD, frame:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS:SI = the picture's header, ES:DI = the bitmap's
        mov     ax, pic
        mov     bx, bitmap
        mov     cx, frame
        mov     ds, ax
        mov     es, bx
        mov     si, Picture_Header_width
        mov     di, BMP_WIDTH

        ; The picture's width and height, then the mark, the frame and no remap flag
        movsw
        movsw
        mov     ax, BMP_MARK_VALUE
        stosw
        mov     ax, cx
        stosw
        mov     ax, 0
        stosw

        ; Clear the width * height pixels, a word at a time
        mov     di, BMP_PIXELS
        mov     si, Picture_Header_width
        lodsw
        mov     bx, ax
        lodsw                                   ; Picture_Header_height
        mul     bx
        mov     cx, ax
        inc     cx                              ; an odd count's last byte too
        shr     cx, 1
        xor     ax, ax
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
cs_frame_columns LABEL WORD
        db      0, 0                            ; Decode_Frame_To_Bitmap: columns left to decode
_Prepare_Frame_Bitmap ENDP

; void far Decode_Frame_To_Bitmap(unsigned frame_off, unsigned frame_seg, unsigned bitmap)
;
; Decodes a frame of a picture in conventional memory over the pixels of a bitmap.
;
; Decodes the frame whose first column is at frame_seg:frame_off into bitmap (a segment), whose
; header gives the columns (its width) and their length (its height): each run's pixels are
; copied in, repeat codes expanded, and the gaps leave the bitmap's pixels as they were.
; Draw_Picture_To_Bitmap calls it for the frame, after the frames before it where the picture asks for them.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and cs_frame_columns; saves SI, DI, ES and
; DS. Expects the direction flag clear.
_Decode_Frame_To_Bitmap PROC FAR
        ARG     frame_off:WORD, frame_seg:WORD, bitmap:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; ES:DI = the bitmap's first pixel, DS:SI = the frame's first column; its width is the
        ; columns to decode
        mov     ax, bitmap
        mov     es, ax
        mov     di, BMP_PIXELS
        mov     si, frame_off
        mov     bx, frame_seg
        mov     ds, bx
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     cs:cs_frame_columns, ax

        ; Next column: keep its start in the bitmap. PIC_EMPTY_COLUMN: nothing to decode. Else
        ; DX = the bytes of runs that follow; bit 15 marks a column with repeat codes
frame_next_column:
        push    di
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      frame_column_done
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      frame_repeat_column

        ; Plain column. Next run: move DI down past its gap, CX = its count; take the run's
        ; two bytes and its pixels off DX, and copy the pixels
frame_plain_run:
        mov     cl, byte ptr [si+1]             ; the gap, after the count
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
        jns     frame_plain_run

        ; Column done: DI = the next column's top, a bitmap height further on
frame_column_done:
        pop     di
        add     di, word ptr es:[BMP_HEIGHT]
        dec     cs:cs_frame_columns
        jne     frame_next_column
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Column with repeat codes. Next run: move DI down past its gap, CX = its count of
        ; bytes, taken off DX with the run's two bytes
frame_repeat_column:
        and     dx, PIC_RUN_BYTES
frame_repeat_run:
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
frame_repeat_pixel:
        lodsb
        cmp     al, PIC_REPEAT
        jae     frame_repeat_code
        stosb
        loop    frame_repeat_pixel
        cmp     dx, 1
        jns     frame_repeat_run

        ; Column done (as at frame_column_done)
        pop     di
        add     di, word ptr es:[BMP_HEIGHT]
        dec     cs:cs_frame_columns
        jne     frame_next_column
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Repeat code: store the next byte (code AND 1Fh) + 1 times; the code and colour
        ; bytes both count in the run (CX kept in BX meanwhile)
frame_repeat_code:
        and     al, PIC_REPEAT_COUNT
        inc     al
        mov     bx, cx
        mov     cl, al
        xor     ch, ch
        lodsb
        rep stosb
        mov     cx, bx
        dec     cx
        loop    frame_repeat_pixel
        cmp     dx, 1
        jns     frame_repeat_run
        jmp     short frame_column_done
cs_ems_page LABEL WORD
        db      0, 0                            ; Decode_EMM_Frame_To_Bitmap: logical page in physical page 0
cs_ems_handle LABEL WORD
        db      0, 0                            ; Decode_EMM_Frame_To_Bitmap: the picture's EMS handle
cs_ems_columns LABEL WORD
        db      0, 0                            ; Decode_EMM_Frame_To_Bitmap: columns left to decode
_Decode_Frame_To_Bitmap ENDP

; void far Decode_EMM_Frame_To_Bitmap(unsigned pic, int frame, unsigned bitmap)
;
; Decodes a frame of a picture held in EMM (expanded memory) over the pixels of a bitmap.
;
; Decodes frame frame of a picture held in EMS, whose header in conventional memory is at segment
; pic, into bitmap (a segment), as Decode_Frame_To_Bitmap does for a picture in conventional
; memory. Maps the picture's first four pages into the EMS page frame (EMM_Map_Four_Pages_Multiple)
; to read the frame's offset, then the four pages from the frame's on, and moves the mapping on
; by three pages (Map_Next_EMM_Frame_Pages) whenever a column starts past the third. Draw_Picture_To_Bitmap calls it for
; pictures whose header has an EMS handle.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_ems_page, cs_ems_handle and
; cs_ems_columns; saves SI, DI, ES and DS. Expects the direction flag clear. Leaves the frame's
; pages mapped in the page frame.
_Decode_EMM_Frame_To_Bitmap PROC FAR
        ARG     pic:WORD, frame:WORD, bitmap:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = ES = the header in conventional memory; its width is the columns to decode
        mov     ax, pic
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[Picture_Header_width]
        mov     cs:cs_ems_columns, ax

        ; DX = EMS handle, BX = the picture's first logical page, SI = DI = its offset there
        mov     si, Picture_Header_emm_handle
        lodsb
        xor     ah, ah
        mov     dx, ax
        lodsb                                   ; Picture_Header_emm_page
        xor     ah, ah
        mov     bx, ax
        lodsw                                   ; Picture_Header_emm_offset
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
        mov     ax, frame
        shl     ax, 1
        shl     ax, 1
        add     si, ax
        add     si, size Picture_Header

        ; Read the entry from the page frame: AX:DX = the frame's offset, plus one for the
        ; byte before its columns
        mov     ax, word ptr _emm_page_frame
        mov     ds, ax
        lodsw
        mov     dx, ax
        lodsw
        inc     dx
        adc     ax, 0                           ; LATENT BUG: a picture in EMS with a frame at an offset
                                                ; whose low word is FFFFh would be decoded from the bytes
                                                ; 64K before that frame. inc dx sets no carry, so adc
                                                ; adds that of add si, size Picture_Header, which is
                                                ; clear, not the low word's wrap to 0; no picture of the
                                                ; game's is known to have such a frame.

        ; Split the offset into AX = 16K pages from the picture's start, DX = offset in page
        shl     dx, 1
        rcl     ax, 1
        shl     dx, 1
        rcl     ax, 1
        shr     dx, 1
        shr     dx, 1

        ; AX = the frame's logical page, DX = its offset there, from the picture's start
        add     al, byte ptr es:[Picture_Header_emm_page]
        adc     ah, 0
        add     dx, word ptr es:[Picture_Header_emm_offset]

        ; An offset past the third page: start the mapping three pages later instead (two
        ; offsets within a page never add up to that much, so this is never taken)
        cmp     dx, 3 * EMS_PAGE_SIZE
        jb      emm_page_found
        and     dx, EMS_PAGE_SIZE - 1
        inc     ax
        inc     ax
        inc     ax
emm_page_found:
        mov     cs:cs_ems_page, ax

        ; EMS: map the four pages from the frame's page on; DS:SI = the frame's first column
        mov     si, dx
        mov     bx, ax
        mov     dx, word ptr es:[Picture_Header_emm_handle]
        xor     dh, dh
        mov     cs:cs_ems_handle, dx
        push    dx
        push    bx
        call    _EMM_Map_Four_Pages_Multiple
        add     sp, 4

        ; ES:DI = the bitmap's first pixel; DS = the page frame again
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, bitmap
        mov     es, ax
        mov     di, BMP_PIXELS
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx

        ; Next column: keep its start in the bitmap; past the third page, move the mapping on
emm_next_column:
        push    di
        cmp     si, 3 * EMS_PAGE_SIZE
        jb      emm_column_mapped
        call    _Map_Next_EMM_Frame_Pages

        ; PIC_EMPTY_COLUMN: nothing to decode. Else DX = the bytes of runs that follow; bit
        ; 15 marks a column with repeat codes
emm_column_mapped:
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      emm_column_done
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      emm_repeat_column

        ; Plain column. Next run: move DI down past its gap, CX = its count; take the run's
        ; two bytes and its pixels off DX, and copy the pixels
emm_plain_run:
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
        jns     emm_plain_run

        ; Column done: DI = the next column's top, a bitmap height further on
emm_column_done:
        pop     di
        add     di, word ptr es:[BMP_HEIGHT]
        dec     cs:cs_ems_columns
        jne     emm_next_column
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Column with repeat codes. Next run: move DI down past its gap, CX = its count of
        ; bytes, taken off DX with the run's two bytes
emm_repeat_column:
        and     dx, PIC_RUN_BYTES
emm_repeat_run:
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
emm_repeat_pixel:
        lodsb
        cmp     al, PIC_REPEAT
        jae     emm_repeat_code
        stosb
        loop    emm_repeat_pixel
        cmp     dx, 1
        jns     emm_repeat_run

        ; Column done (as at emm_column_done)
        pop     di
        add     di, word ptr es:[BMP_HEIGHT]
        dec     cs:cs_ems_columns
        jne     emm_next_column
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Repeat code: store the next byte (code AND 1Fh) + 1 times; the code and colour
        ; bytes both count in the run (CX kept in BX meanwhile)
emm_repeat_code:
        and     al, PIC_REPEAT_COUNT
        inc     al
        mov     bx, cx
        mov     cl, al
        xor     ch, ch
        lodsb
        rep stosb
        mov     cx, bx
        dec     cx
        loop    emm_repeat_pixel
        cmp     dx, 1
        jns     emm_repeat_run
        jmp     short emm_column_done
_Decode_EMM_Frame_To_Bitmap ENDP

; Map_Next_EMM_Frame_Pages (near, no arguments)
;
; Maps the next EMM pages of the picture Decode_EMM_Frame_To_Bitmap is decoding, once its columns pass the third page.
;
; Moves Decode_EMM_Frame_To_Bitmap's EMS mapping on by three pages, for a column that starts past the third page
; of the page frame: maps logical pages cs_ems_page + 3 to + 6 of handle DX, and moves SI, the
; offset in the page frame (C000h or more), back by three pages.
;
; Returns SI less C000h. Changes SI, cs_ems_page and the flags; saves AX and BX (EMM_Map_Four_Pages_Multiple
; saves the rest).
_Map_Next_EMM_Frame_Pages PROC NEAR
        push    bx
        push    ax

        ; EMS: map the four pages from cs_ems_page + 3 on, of handle DX
        mov     bx, cs:cs_ems_page
        add     bx, 3
        mov     cs:cs_ems_page, bx
        push    dx                              ; BUG: a picture in EMS whose frame runs on past the third
                                                ; 16K page of the page frame comes out garbled in its
                                                ; bitmap from the first column there on. The handle is
                                                ; pushed from DX, not from cs_ems_handle, where
                                                ; Decode_EMM_Frame_To_Bitmap keeps it and nothing reads
                                                ; it; DX holds it only until a column with pixels has
                                                ; been decoded, which leaves DX 0, so handle 0's pages
                                                ; are mapped (or the old mapping kept if the driver
                                                ; refuses) and the later columns are read from the
                                                ; wrong bytes.
        push    bx
        call    _EMM_Map_Four_Pages_Multiple
        add     sp, 4

        ; The same bytes now lie three pages lower in the page frame
        sub     si, 3 * EMS_PAGE_SIZE
        inc     cs:cs_ems_page                  ; LATENT BUG: a frame of a picture in EMS that needed a
                                                ; second move of the mapping would be decoded from a page
                                                ; too far on after it. This inc makes cs_ems_page the old
                                                ; page + 4, not + 3; a second move needs a column more
                                                ; than 64K into the frame, and no frame the game decodes
                                                ; into a bitmap is near that size.
        pop     ax
        pop     bx
        ret
cs_rows LABEL WORD
        db      0, 0                            ; Draw_Bitmap_Part, Copy_Bitmap_Part, Mask_Bitmap_Columns:
                                                ; rows per column
cs_columns LABEL WORD
        db      0, 0                            ; columns left (Copy_Bitmap_Part to Dissolve_Bitmap)
cs_skip LABEL WORD
        db      0, 0                            ; Draw_Bitmap_Part: bitmap bytes skipped between columns
_Map_Next_EMM_Frame_Pages ENDP

; void far Draw_Bitmap_Part(int x, int y, unsigned start, unsigned bitmap, int columns, int rows,
;                    int skip)
;
; Draws part of a bitmap (all of it, or the part a window clips it to) onto the drawing page.
;
; Hardware (VGA sequencer). Draws a bitmap (segment bitmap) at screen column x, row y of the page
; at segment draw_page_seg: columns columns of rows pixels, from offset start in the bitmap,
; skipping skip bitmap bytes (from a column's last row drawn to the next column's first) after
; each column, so that a clipped part of the bitmap can be drawn. Colour 0 is transparent. A
; bitmap with the remap flag goes to Draw_Remap_Bitmap_Part, which also draws colours PIC_REMAP
; and up as remaps. Draw_Bitmap calls it for a whole bitmap, Draw_Bitmap_Clipped clips one and
; calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_rows and cs_skip; saves SI, DI, ES and
; DS. Expects the direction flag clear. Leaves the sequencer's index at SC_MAP_MASK and the map
; mask at the last column's plane.
_Draw_Bitmap_Part PROC FAR
        ARG     x:WORD, y:WORD, start:WORD, bitmap:WORD, columns:WORD, rows:WORD, skip:WORD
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
        mov     ax, y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the byte within the row; AH = plane x mod 4 in the high nibble and its
        ; map mask bit in the low nibble
        mov     ax, x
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
        mov     cx, rows
        mov     cs:cs_rows, cx
        mov     cx, skip
        mov     cs:cs_skip, cx

        ; DS:SI = the first pixel drawn, BX = columns left to draw
        mov     si, start
        mov     bx, columns
        mov     cx, bitmap
        mov     ds, cx

        ; Remap flag: Draw_Remap_Bitmap_Part draws it
        cmp     byte ptr ds:[BMP_REMAP_FLAG], 0
        je      draw_plain
        call    _Draw_Remap_Bitmap_Part
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; AH = the map mask bit alone
draw_plain:
        and     ah, SC_MAP_ALL

        ; Next column: keep its start on the page; enable writes to its plane only
draw_next_column:
        push    di
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; Copy the column's pixels down the page, skipping colour 0
        mov     cx, cs:cs_rows
draw_next_pixel:
        lodsb
        cmp     al, 0
        je      draw_transparent
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    draw_next_pixel

        ; Column done: skip the bitmap's clipped rows; next column, in the next plane; after
        ; plane 3, plane 0 of the next byte
        add     si, cs:cs_skip
        pop     di
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      draw_plane_set
        mov     ah, SC_MAP_PLANE0
        inc     di
draw_plane_set:
        dec     bx
        jne     draw_next_column
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Colour 0: leave the page's pixel, down a row
draw_transparent:
        add     di, VGA_ROW_BYTES
        loop    draw_next_pixel

        ; Column done (as above)
        add     si, cs:cs_skip
        pop     di
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      draw_plane_set2
        mov     ah, SC_MAP_PLANE0
        inc     di
draw_plane_set2:
        dec     bx
        jne     draw_next_column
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
        mov     cx, cs:cs_rows
remap_next_pixel:
        lodsb
        cmp     al, 0
        je      remap_transparent
        cmp     al, PIC_REMAP
        jae     remap_colour
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    remap_next_pixel

        ; Column done: skip the bitmap's clipped rows
        add     si, cs:cs_skip
        pop     di
        dec     bx
        je      remap_done

        ; Next column, in the next plane (number + 10h in the high nibble, mask bit shifted
        ; left); after plane 3, plane 0 of the next byte
remap_next_plane:
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      remap_plane_set
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
remap_plane_set:
        or      ah, cl
        jmp     short _Draw_Remap_Bitmap_Part
remap_done:
        ret

        ; Colour 0: leave the page's pixel, down a row; at the column's end, as above
remap_transparent:
        add     di, VGA_ROW_BYTES
        loop    remap_next_pixel
        add     si, cs:cs_skip
        pop     di
        dec     bx
        jne     remap_next_plane
        ret

        ; Remap colour: DS = table (AL - E8h), at remap_tables_seg + 16 * its number, read from DGROUP;
        ; replace the page's pixel by its entry in the table
remap_colour:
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
        loop    remap_next_pixel

        ; Column done, and the next column's plane, as at remap_next_plane
        add     si, cs:cs_skip
        pop     di
        dec     bx
        je      remap_done
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      remap_plane_set2
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
remap_plane_set2:
        or      ah, cl
        jmp     near ptr _Draw_Remap_Bitmap_Part
_Draw_Remap_Bitmap_Part ENDP

; void far Copy_Bitmap_Part(unsigned dst_off, unsigned dst, unsigned src_off, unsigned src,
;                    int dst_skip, int src_skip, int columns, int rows)
;
; Copies the solid (nonzero) pixels of part of one bitmap onto another.
;
; Copies part of bitmap src (a segment) onto bitmap dst (a segment), colour 0 transparent:
; columns columns of rows pixels, from offset src_off to offset dst_off, then skipping src_skip
; and dst_skip bytes to the next column of each. Draw_Bitmap_To_Bitmap clips and calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_rows and cs_columns; saves SI, DI, ES
; and DS. Expects the direction flag clear.
_Copy_Bitmap_Part PROC FAR
        ARG     dst_off:WORD, dst:WORD, src_off:WORD, src:WORD, dst_skip:WORD, src_skip:WORD, columns:WORD, rows:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; ES:DI = the first pixel of dst, DS:SI = that of src, BX and DX = their skips; the
        ; rows and columns kept in the code segment
        mov     di, dst_off
        mov     si, src_off
        mov     bx, dst_skip
        mov     dx, src_skip
        mov     ax, rows
        mov     cs:cs_rows, ax
        mov     ax, columns
        mov     cs:cs_columns, ax
        mov     ax, dst
        mov     es, ax
        mov     ax, src
        mov     ds, ax

        ; Next column: copy each solid pixel, step past each colour 0 one
copy_next_column:
        mov     cx, cs:cs_rows
copy_next_pixel:
        lodsb
        inc     di                              ; past the pixel, undone below for a solid one
        cmp     al, 0
        je      copy_pixel_done
        dec     di
        stosb
copy_pixel_done:
        loop    copy_next_pixel

        ; Column done: on to the next column of both bitmaps
        add     di, bx
        add     si, dx
        dec     cs:cs_columns
        jne     copy_next_column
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
; Swaps the first and last columns of bitmap (a segment), its second and second last, and so on;
; with an odd width the middle column stays. Draw_Alchemy_Panel calls it to turn the alchemy
; picture round for converting mana to gold.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Flip_Bitmap_Horizontally PROC FAR
        ARG     bitmap:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = ES = the bitmap; SI = its last column's top, DI = its first's; BX = the pairs of
        ; columns to swap, DX = the height
        mov     ax, bitmap
        mov     ds, ax
        mov     es, ax
        mov     bx, word ptr ds:[BMP_WIDTH]
        mov     cx, word ptr ds:[BMP_HEIGHT]
        mov     ax, bx
        dec     ax
        mul     cx
        add     ax, BMP_PIXELS
        mov     si, ax
        mov     di, BMP_PIXELS
        shr     bx, 1                           ; LATENT BUG: flipping a bitmap one column wide would run
                                                ; on, swapping bytes far past the bitmap. BX, the pairs
                                                ; of columns, is 0, and dec bx after the first pass takes
                                                ; it to FFFFh rather than ending the loop;
                                                ; Draw_Alchemy_Panel, the only caller, flips the alchemy
                                                ; bar, which is wide.
        mov     dx, cx

        ; Next pair: swap the two columns pixel by pixel, top to bottom
flip_next_pair:
        mov     cx, dx
flip_next_pixel:
        lodsb
        mov     ah, byte ptr es:[di]
        stosb
        dec     si
        mov     byte ptr es:[si], ah
        inc     si
        loop    flip_next_pixel

        ; SI back to the top of the column before; DI is at the next one's
        sub     si, dx
        sub     si, dx
        dec     bx
        jne     flip_next_pair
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
; Bitmap is a segment; from and to are colours, their low bytes taken.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Replace_Bitmap_Color PROC FAR
        ARG     bitmap:WORD, from:WORD, to:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; BL = from, BH = to; DS = ES = the bitmap, CX = its width * height pixels from
        ; BMP_PIXELS
        mov     bl, byte ptr from
        mov     bh, byte ptr to
        mov     ax, bitmap
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[BMP_WIDTH]
        mov     dx, word ptr ds:[BMP_HEIGHT]
        mul     dx
        mov     cx, ax
        mov     si, BMP_PIXELS
        mov     di, BMP_PIXELS

        ; Each pixel: colour from becomes to, any other is stepped over
replace_next_pixel:
        lodsb
        inc     di                              ; past the pixel, undone below for one of colour from
        cmp     al, bl
        jne     replace_pixel_done
        dec     di
        mov     al, bh
        stosb
replace_pixel_done:
        loop    replace_next_pixel
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Replace_Bitmap_Color ENDP

; void far Get_Bitmap_Color_Brightness(unsigned bitmap, unsigned char *brightness)
;
; Gets the brightness of each colour a bitmap uses, into a 256-byte table (FFh: not used).
;
; Fills the 256 bytes at brightness (near, in DGROUP) with the brightness of each colour that
; bitmap (a segment) uses: red + green + blue / 2 of its entry in the shadow palette
; (palette_seg), 0 to 157; BRIGHT_UNUSED (FFh) for colours it does not use, and for colour 0
; always. Recolor_Bitmap_Brightness_Steps calls it.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear and DS = DGROUP.
_Get_Bitmap_Color_Brightness PROC FAR
        ARG     bitmap:WORD, brightness:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; ES:BX = the table, every colour unused to begin with
        mov     ax, ds
        mov     es, ax
        mov     di, brightness
        mov     bx, di
        mov     al, BRIGHT_UNUSED
        mov     cx, DAC_ENTRIES
        rep stosb

        ; DS:SI = the bitmap's pixels, CX = its width * height
        mov     ax, bitmap
        mov     ds, ax
        mov     si, BMP_PIXELS
        mov     ax, word ptr ds:[BMP_WIDTH]
        mov     dx, word ptr ds:[BMP_HEIGHT]
        mul     dx
        mov     cx, ax
        xor     ah, ah

        ; Mark each colour a pixel has, but colour 0, used (0 for now)
mark_next_pixel:
        lodsb
        cmp     al, 0
        je      mark_pixel_done
        mov     di, bx
        add     di, ax
        xor     al, al
        stosb
mark_pixel_done:
        loop    mark_next_pixel

        ; DS:SI = the shadow palette's first entry, ES:DI = the table's
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     si, 0
        mov     cx, DAC_ENTRIES
        mov     di, bx

        ; Each used colour: red + green + blue / 2
brightness_next_colour:
        mov     al, byte ptr es:[di]
        cmp     al, BRIGHT_UNUSED
        je      brightness_unused
        lodsb
        mov     ah, al
        lodsb
        add     ah, al
        lodsb
        shr     al, 1
        add     ah, al
        mov     byte ptr es:[di], ah
        inc     di
        loop    brightness_next_colour
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; An unused colour keeps FFh; step past its palette entry
brightness_unused:
        inc     di
        add     si, DAC_BYTES / DAC_ENTRIES
        loop    brightness_next_colour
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
; Takes the same arguments as Copy_Bitmap_Part: dst and src are segments; columns columns of rows
; pixels, from offset src_off and dst_off, then skipping src_skip and dst_skip bytes to the next
; column of each. Mask_Bitmap clips and calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_rows and cs_columns; saves SI, DI, ES
; and DS. Expects the direction flag clear.
_Mask_Bitmap_Columns PROC FAR
        ARG     dst_off:WORD, dst:WORD, src_off:WORD, src:WORD, dst_skip:WORD, src_skip:WORD, columns:WORD, rows:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; ES:DI = the first pixel of dst, DS:SI = that of src, BX and DX = their skips; the
        ; rows and columns kept in the code segment
        mov     di, dst_off
        mov     si, src_off
        mov     bx, dst_skip
        mov     dx, src_skip
        mov     ax, rows
        mov     cs:cs_rows, ax
        mov     ax, columns
        mov     cs:cs_columns, ax
        mov     ax, dst
        mov     es, ax
        mov     ax, src
        mov     ds, ax

        ; Next column: clear each pixel of dst under a colour 0 one of src
mask_next_column:
        mov     cx, cs:cs_rows
mask_next_pixel:
        lodsb
        inc     di                              ; past the pixel, undone below to clear it
        cmp     al, 0
        jne     mask_pixel_done
        dec     di
        stosb                                   ; AL is 0
mask_pixel_done:
        loop    mask_next_pixel

        ; Column done: on to the next column of both bitmaps
        add     di, bx
        add     si, dx
        dec     cs:cs_columns
        jne     mask_next_column
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Mask_Bitmap_Columns ENDP

; void far Far_Zero_Bytes(unsigned dst_off, unsigned dst_seg, unsigned count)
;
; Sets count bytes at dst_seg:dst_off to 0 (transparent, in a bitmap).
;
; Unused_Clear_Bitmap_Outside_Rect and Clear_Bitmap_Rectangle clear parts of a bitmap with it.
;
; Returns nothing. Changes AX, CX and the flags; saves SI, DI, ES and DS. Expects the direction
; flag clear.
_Far_Zero_Bytes PROC FAR
        ARG     dst_off:WORD, dst_seg:WORD, count:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; ES:DI = the bytes, CX = their count; fill them with 0
        mov     cx, count
        mov     di, dst_off
        mov     ax, dst_seg
        mov     es, ax
        xor     al, al
        rep stosb
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
cs_scale_fraction LABEL WORD
        db      0, 0                            ; Shrink_Bitmap, Enlarge_Bitmap: column step's fraction
cs_scale_step LABEL WORD
        db      0, 0                            ; Shrink_Bitmap, Enlarge_Bitmap: column step, 1/256ths
cs_scale_old_height LABEL WORD
        db      0, 0                            ; Shrink_Bitmap, Enlarge_Bitmap: the old height
_Far_Zero_Bytes ENDP

; void far Shrink_Bitmap(unsigned bitmap, int x_percent, int y_percent)
;
; Shrinks a bitmap in place to x_percent of its width and y_percent of its height (1 to 100).
;
; Bitmap is a segment; writes the new size to its header. Each new column and row takes the old
; one at its place, stepping through the old in 1/256ths (25600 / percent): the columns'
; fraction in cs_scale_fraction, the rows' in BL. Scale_Bitmap calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_columns and cs_scale_fraction to
; cs_scale_old_height; saves SI, DI, ES and DS. Expects the direction flag clear.
_Shrink_Bitmap PROC FAR
        ARG     bitmap:WORD, x_percent:WORD, y_percent:WORD
        LOCAL   row_step:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    si
        push    di
        push    es
        push    ds

        ; The new width, width * x_percent / 100; the column step, 25600 / x_percent
        mov     ax, bitmap
        mov     es, ax
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     bx, x_percent
        mul     bx
        mov     cx, 100
        div     cx
        mov     word ptr es:[BMP_WIDTH], ax
        mov     ax, 100 * 256
        xor     dx, dx
        div     bx
        mov     cs:cs_scale_step, ax

        ; The new height, height * y_percent / 100, keeping the old; the row step,
        ; 25600 / y_percent
        mov     ax, word ptr es:[BMP_HEIGHT]
        mov     cs:cs_scale_old_height, ax
        mov     bx, y_percent
        mul     bx
        mov     cx, 100
        div     cx
        mov     word ptr es:[BMP_HEIGHT], ax
        mov     ax, 100 * 256
        mov     dx, 0
        div     bx
        mov     row_step, ax

        ; DS:SI = the old first pixel, ES:DI = the new; the new width the columns to make;
        ; DX = the row step
        mov     si, BMP_PIXELS
        mov     di, BMP_PIXELS
        mov     bx, word ptr es:[BMP_WIDTH]
        mov     cs:cs_columns, bx
        mov     cs:cs_scale_fraction, 0
        mov     dx, row_step
        mov     ax, es
        mov     ds, ax

        ; Next new column: its new height pixels, each the old one at its row's place
shrink_next_column:
        push    si
        mov     cx, word ptr ds:[BMP_HEIGHT]
        mov     bx, 0
shrink_next_row:
        movsb
        dec     si
        add     bx, dx                          ; on by the row step: BH whole rows, BL the fraction
        mov     al, bh
        xor     bh, bh
        xor     ah, ah
        add     si, ax
        loop    shrink_next_row

        ; Back to the old column's top, then on by the column step's whole columns
        pop     si
        mov     cx, cs:cs_scale_fraction
        add     cx, cs:cs_scale_step
        mov     ax, cs:cs_scale_old_height
        mul     ch                              ; LATENT BUG: shrinking a bitmap 256 or more pixels tall
                                                ; would take its new columns from the wrong old ones.
                                                ; mul ch multiplies the whole columns stepped by AL,
                                                ; only the low byte of cs_scale_old_height; the game's
                                                ; bitmaps are at most 200 tall, the screen's height.
        add     si, ax
        xor     ch, ch
        mov     cs:cs_scale_fraction, cx
        dec     cs:cs_columns
        jne     shrink_next_column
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
; Bitmap is a segment; writes the new size to its header. As Shrink_Bitmap does, but from the
; last pixel back to the first, so that no old pixel is overwritten before it is read; a step of
; at most one whole column or row (percent 100 or more) is assumed. The bitmap's segment must
; have room for the new size. Scale_Bitmap calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_columns and cs_scale_fraction to
; cs_scale_old_height; saves SI, DI, ES and DS. Expects the direction flag clear.
_Enlarge_Bitmap PROC FAR
        ARG     bitmap:WORD, x_percent:WORD, y_percent:WORD
        LOCAL   row_step:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    si
        push    di
        push    es
        push    ds

        ; SI = the old last pixel, at width * height + 0Fh
        mov     ax, bitmap
        mov     es, ax
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     bx, word ptr es:[BMP_HEIGHT]
        mul     bx
        add     ax, BMP_PIXELS - 1
        mov     si, ax

        ; The new width, width * x_percent / 100; the column step, 25600 / x_percent
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     bx, x_percent
        mul     bx
        mov     cx, 100
        div     cx
        mov     word ptr es:[BMP_WIDTH], ax
        mov     ax, 100 * 256
        xor     dx, dx
        div     bx
        mov     cs:cs_scale_step, ax

        ; The new height, height * y_percent / 100, keeping the old; the row step,
        ; 25600 / y_percent
        mov     ax, word ptr es:[BMP_HEIGHT]
        mov     cs:cs_scale_old_height, ax
        mov     bx, y_percent
        mul     bx
        mov     cx, 100
        div     cx
        mov     word ptr es:[BMP_HEIGHT], ax
        mov     ax, 100 * 256
        mov     dx, 0
        div     bx
        mov     row_step, ax

        ; DI = the new last pixel; the new width the columns to make; DX = the row step;
        ; DS = ES = the bitmap
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     bx, word ptr es:[BMP_HEIGHT]
        mul     bx
        add     ax, BMP_PIXELS - 1
        mov     di, ax
        mov     bx, word ptr es:[BMP_WIDTH]
        mov     cs:cs_columns, bx
        mov     cs:cs_scale_fraction, 0
        mov     dx, row_step
        mov     ax, es
        mov     ds, ax

        ; Next new column, from the last: its new height pixels bottom to top, each the old
        ; one at its row's place
enlarge_next_column:
        push    si
        mov     cx, word ptr ds:[BMP_HEIGHT]
        mov     bx, 0
enlarge_next_row:
        movsb
        dec     di                              ; up a row of the new (movsb moved DI on by one)
        dec     di
        dec     si
        add     bx, dx                          ; on by the row step: BH whole rows, BL the fraction
        mov     al, bh
        xor     bh, bh
        xor     ah, ah
        sub     si, ax
        loop    enlarge_next_row

        ; Back to the old column's bottom; a whole column's step on: the old column before
        pop     si
        mov     cx, cs:cs_scale_fraction
        add     cx, cs:cs_scale_step
        cmp     ch, 0
        je      enlarge_same_column
        sub     si, cs:cs_scale_old_height
        xor     ch, ch
enlarge_same_column:
        mov     cs:cs_scale_fraction, cx
        dec     cs:cs_columns
        jne     enlarge_next_column
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
cs_dissolve_register LABEL WORD
        db      0, 0                            ; Dissolve_Bitmap: its shift register's value
dissolve_thresholds LABEL BYTE                  ; Dissolve_Bitmap: 256 thresholds, 1 to 100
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
; Dissolves bitmap (a segment): sets to 0 each pixel whose threshold, from dissolve_thresholds,
; is above percent (its low byte), keeping about percent of every 100. Each column reads the
; table from a random place, the high byte of the next value of Next_Random_Register's shift
; register (seeded from Random_Number(1000) at each call), and on through it, wrapping at its
; end.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_dissolve_register, cs_columns and
; Random_Number's state; saves SI, DI, ES and DS. Expects the direction flag clear.
_Dissolve_Bitmap PROC FAR
        ARG     bitmap:WORD, percent:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Seed the shift register: Random_Number(1000)
        mov     ax, 1000
        push    ax
        call    far ptr _Random_Number
        add     sp, 2
        mov     cs:cs_dissolve_register, ax

        ; ES:DI = the bitmap's first pixel; its width the columns to do; DL = percent;
        ; DS = the code segment, for the table
        mov     ax, bitmap
        mov     es, ax
        mov     di, BMP_PIXELS
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     cs:cs_columns, ax
        mov     dx, percent
        mov     ax, cs
        mov     ds, ax

        ; Next column: BX = a random place in the table, the register's next value's high
        ; byte; DS:SI = its threshold there
dissolve_next_column:
        mov     ax, cs:cs_dissolve_register
        call    _Next_Random_Register
        mov     cs:cs_dissolve_register, ax
        mov     al, ah
        xor     ah, ah
        mov     bx, ax
        mov     si, bx
        add     si, offset dissolve_thresholds
        mov     cx, word ptr es:[BMP_HEIGHT]

        ; Each pixel down the column: keep it if its threshold is percent or less, else clear it
dissolve_next_pixel:
        lodsb
        inc     di                              ; past the pixel, undone below to clear it
        cmp     al, dl
        je      dissolve_pixel_done
        jb      dissolve_pixel_done
        xor     al, al
        dec     di
        stosb

        ; The table's next threshold, wrapping after its 256th
dissolve_pixel_done:
        inc     bx
        xor     bh, bh
        mov     si, bx
        add     si, offset dissolve_thresholds
        loop    dissolve_next_pixel
        dec     cs:cs_columns
        jne     dissolve_next_column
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
; Bitmap is a segment. Builds in the first 256 bytes at segment grey_remap_seg, for each colour,
; base plus its brightness (1.5 * red + 1.5 * green + blue of its shadow palette (palette_seg)
; entry) / 16, 0 to 15; then replaces each pixel but colour 0 by its byte there.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the table at grey_remap_seg; saves SI, DI, ES
; and DS. Expects the direction flag clear and DS = DGROUP.
_Greyscale_Bitmap PROC FAR
        ARG     bitmap:WORD, base:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds                              ; DGROUP again, for after the table

        ; DX = base; DS:SI = the shadow palette, ES:DI = the table
        mov     dx, base
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, DAC_ENTRIES
        xor     ah, ah

        ; Each colour: base + (red + red / 2 + green + green / 2 + blue) / 16
grey_next_colour:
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
        loop    grey_next_colour

        ; DS = the table, ES = the bitmap, CX = its width * height; nothing to do for none
        pop     ds
        mov     ax, bitmap
        mov     es, ax
        mov     bx, word ptr _grey_remap_seg
        mov     ds, bx
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     bx, word ptr es:[BMP_HEIGHT]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      grey_done
        xor     bh, bh
        mov     di, BMP_PIXELS
        mov     si, di

        ; Each pixel but colour 0 becomes its colour's byte in the table
grey_next_pixel:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      grey_transparent
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    grey_next_pixel
        jmp     short grey_done
        db      90h                             ; nop: TASM's one pass sized the jump near first
grey_transparent:
        inc     si
        inc     di
        loop    grey_next_pixel
grey_done:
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
; As Greyscale_Bitmap (bitmap a segment), but each colour's byte is base less its brightness / 32
; (0 to 7).
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the table at grey_remap_seg; saves SI, DI, ES
; and DS. Expects the direction flag clear and DS = DGROUP.
_Tint_Bitmap PROC FAR
        ARG     bitmap:WORD, base:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds                              ; DGROUP again, for after the table

        ; DL = base; DS:SI = the shadow palette, ES:DI = the table
        mov     dx, base
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, DAC_ENTRIES
        xor     ah, ah

        ; Each colour: base - (red + red / 2 + green + green / 2 + blue) / 32
tint_next_colour:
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
        loop    tint_next_colour

        ; DS = the table, ES = the bitmap, CX = its width * height; nothing to do for none
        pop     ds
        mov     ax, bitmap
        mov     es, ax
        mov     bx, word ptr _grey_remap_seg
        mov     ds, bx
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     bx, word ptr es:[BMP_HEIGHT]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      tint_done
        xor     bh, bh
        mov     di, BMP_PIXELS
        mov     si, di

        ; Each pixel but colour 0 becomes its colour's byte in the table
tint_next_pixel:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      tint_transparent
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    tint_next_pixel
        jmp     short tint_done
        db      90h                             ; nop: TASM's one pass sized the jump near first
tint_transparent:
        inc     di
        inc     si
        loop    tint_next_pixel
tint_done:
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
; Bitmap is a segment; base the brightest pixels' colour, as for Tint_Bitmap.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the table at grey_remap_seg; saves SI, DI, ES
; and DS. Expects the direction flag clear and DS = DGROUP.
_Unused_Tint_Bitmap_Copy PROC FAR
        ARG     bitmap:WORD, base:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds                              ; DGROUP again, for after the table

        ; DL = base; DS:SI = the shadow palette, ES:DI = the table
        mov     dx, base
        mov     si, 0
        mov     ax, word ptr _grey_remap_seg
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     di, 0
        mov     cx, DAC_ENTRIES
        xor     ah, ah

        ; Each colour: base - (red + red / 2 + green + green / 2 + blue) / 32
tint2_next_colour:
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
        loop    tint2_next_colour

        ; DS = the table, ES = the bitmap, CX = its width * height; nothing to do for none
        pop     ds
        mov     ax, bitmap
        mov     es, ax
        mov     bx, word ptr _grey_remap_seg
        mov     ds, bx
        mov     ax, word ptr es:[BMP_WIDTH]
        mov     bx, word ptr es:[BMP_HEIGHT]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      tint2_done
        xor     bh, bh
        mov     di, BMP_PIXELS
        mov     si, di

        ; Each pixel but colour 0 becomes its colour's byte in the table
tint2_next_pixel:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      tint2_transparent
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    tint2_next_pixel
        jmp     short tint2_done
        db      90h                             ; nop: TASM's one pass sized the jump near first
tint2_transparent:
        inc     di
        inc     si
        loop    tint2_next_pixel
tint2_done:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
cs_random_low LABEL WORD
        db      93h, 28h                        ; Random_Number: state, low word
cs_random_high LABEL WORD
        db      0Ah, 0                          ; Random_Number: state, high word
_Unused_Tint_Bitmap_Copy ENDP

; int far Random_Number(int n)
;
; Returns a random number from 0 to n - 1 (an n of 0 taken as 1); Dissolve_Bitmap seeds its
; dissolve with it.
;
; Steps a 32-bit linear feedback shift register (cs_random_high:cs_random_low; new bit 31 =
; bits 0, 1, 2, 4, 6 and 31 XORed) nine times, restarts it at 30BEh if it reaches 0, and gives
; its low 10 bits modulo n, so never more than 1023. The local unused_bits gathers the new bits
; but is never read.
;
; Returns the number in AX. Changes BX, CX, DX, the flags, cs_random_low and cs_random_high;
; saves SI, DI, ES and DS.
_Random_Number PROC FAR
        ARG     n:WORD
        LOCAL   unused_bits:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    ds
        push    di
        push    si
        push    es

        ; n 0 counts as 1
        cmp     n, 0
        jne     random_n_set
        mov     n, 1

        ; DI:SI = the register
random_n_set:
        mov     unused_bits, 0
        mov     si, cs:cs_random_low
        mov     di, cs:cs_random_high
        mov     cx, 9

        ; Next step: AL bit 0 = bits 0, 1, 2, 4 and 6 of the register XORed (DX:BX shifted
        ; right by one bit at a time), then bit 31 (DI's bit 15, DH's bit 0 after seven shifts)
random_step:
        mov     ax, si
        mov     bx, si
        mov     dx, di
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx                          ; bit 1
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx                          ; bit 2
        shr     dx, 1
        rcr     bx, 1
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx                          ; bit 4
        shr     dx, 1
        rcr     bx, 1
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx                          ; bit 6
        shr     dx, 1
        xor     al, dh                          ; bit 31

        ; Shift the new bit in at bit 31 (and into unused_bits)
        mov     dx, ax
        shr     dx, 1
        rcl     unused_bits, 1
        shr     ax, 1
        rcr     di, 1
        rcr     si, 1
        loop    random_step

        ; A register of 0 would stay 0: restart it
        cmp     si, 0
        jne     random_nonzero
        cmp     di, 0
        jne     random_nonzero
        mov     si, 30BEh
random_nonzero:
        mov     cs:cs_random_low, si
        mov     cs:cs_random_high, di

        ; AX = its low 10 bits, modulo n by subtraction
        mov     ax, si
        and     ax, 3FFh
random_reduce:
        cmp     ax, n
        jb      random_done
        sub     ax, n
        jmp     short random_reduce
random_done:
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
