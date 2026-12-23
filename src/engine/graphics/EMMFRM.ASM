; Segment at file offset 0x16970, written in assembly (ASSEMBLY.md: files written in assembly).
; Picture drawing from expanded memory: one frame of a picture kept in EMS, already clipped,
; onto the off-screen page of the unchained 256-colour screen, column by column, one plane per
; column. The frame format and the drawing loops are those of CLIPFRM.ASM (Draw_Clipped_Frame and
; Draw_Clipped_Remap_Frame), which draw a picture in conventional memory; these read the frame through the
; EMS page frame (segment emm_page_frame) instead, mapping four 16K pages of the picture at a time.
;
; A picture in EMS has a header in conventional memory whose byte 0Ah is its EMS handle, byte
; 0Bh the logical page it starts in and word 0Ch its offset in that page. In EMS, the picture's
; own header holds at 11h a byte, nonzero if its frames use remap colours, and at 12h a table
; of dword offsets of its frames from the picture's start; a frame's columns start one byte
; after its offset.

        INCLUDE HARDWARE.INC
        INCLUDE TYPES.INC

        EXTRN   _EMM_Map_Four_Pages_Multiple:FAR                  ; map 4 EMS pages of a handle (EMS.ASM)

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _ems_picture_plane_masks
_ems_picture_plane_masks db      1, 2, 4, 8                      ; SC_MAP_MASK bit of planes 0 to 3
        EXTRN   _emm_page_frame:WORD                    ; segment of the EMS page frame
        EXTRN   _draw_page_seg:WORD                    ; segment of the page drawn to
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
_DATA   ENDS

EMMFRM_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:EMMFRM_TEXT, DS:DGROUP
        PUBLIC  _Draw_Clipped_EMM_Frame, _Advance_Clipped_EMM_Pages, _Draw_Clipped_EMM_Remap_Frame

; Variables in the code segment, which the routines use while DS points at the page frame
L16972 LABEL BYTE
        db      0, 0, 0, 0                      ; rows to skip at the top (low word used)
L16976 LABEL BYTE
        db      0, 0                            ; rows to draw
L16978 LABEL BYTE
        db      0, 0                            ; columns left to draw
L1697A LABEL BYTE
        db      0, 0                            ; EMS: logical page in physical page 0
L1697C LABEL BYTE
        db      0, 0                            ; EMS: the picture's handle
L1697E LABEL BYTE
        db      0, 0                            ; the picture's width; stored, never read
cs_skip_rows    EQU     <word ptr cs:L16972>
cs_height       EQU     <word ptr cs:L16976>
cs_columns_left EQU     <word ptr cs:L16978>
cs_ems_page     EQU     <word ptr cs:L1697A>
cs_ems_handle   EQU     <word ptr cs:L1697C>
cs_pic_width    EQU     <word ptr cs:L1697E>

; void far Draw_Clipped_EMM_Frame(int x, int y, int columns, int rows, int skip_columns, int skip_rows,
;                    unsigned header, int frame)
;
; Draws part of a frame of a picture held in EMM (expanded memory), clipped to a window, onto the drawing page.
;
; Draws frame frame of a picture in EMS, whose header (a Picture_Header) in conventional memory is
; at segment header, at screen column x, row y of the page at segment draw_page_seg: columns
; columns of rows rows, starting skip_columns columns and skip_rows rows into the frame (the
; part clipped off at the left and top). Maps the frame's pages into the page frame, then draws
; as Draw_Clipped_Frame does, moving the mapping on by three pages (Advance_Clipped_EMM_Pages)
; whenever a column starts past the third; a picture with remap colours goes to
; Draw_Clipped_EMM_Remap_Frame instead. Draw_Clipped_Picture clips and calls it for pictures whose
; header has an EMS handle.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the code segment's variables; saves SI,
; DI, ES and DS. Expects the direction flag clear. Leaves the frame's pages mapped in the page
; frame, the sequencer's index at SC_MAP_MASK and the map mask at the last column's plane.
_Draw_Clipped_EMM_Frame PROC FAR
        ARG     x:WORD, y:WORD, columns:WORD, rows:WORD, skip_columns:WORD, skip_rows:WORD, \
                header:WORD, frame:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = ES = the header in conventional memory; keep the width
        mov     ax, header
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[Picture_Header_width]
        mov     cs_pic_width, ax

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
                                                ; whose low word is FFFFh would be drawn from the bytes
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

        ; An offset past the third page: start the mapping three pages later instead
        cmp     dx, 3 * EMS_PAGE_SIZE
        jb      L169F5
        and     dx, EMS_PAGE_SIZE - 1
        inc     ax
        inc     ax
        inc     ax
L169F5:
        mov     cs_ems_page, ax

        ; DI = the remap flag of the picture's header in EMS
        mov     bx, Picture_Header_remap_colors
        add     bx, di
        mov     bl, byte ptr [bx]
        xor     bh, bh
        mov     di, bx

        ; EMS: map the four pages from the frame's page on; DS:SI = the frame's first column
        mov     si, dx
        mov     bx, ax
        mov     dx, word ptr es:[Picture_Header_emm_handle]
        xor     dh, dh
        mov     cs_ems_handle, dx
        push    dx
        push    bx
        call    _EMM_Map_Four_Pages_Multiple
        add     sp, 4

        ; Remap colours: Draw_Clipped_EMM_Remap_Frame draws it, from DS:SI, with the first six arguments
        cmp     di, 0
        je      L16A43
        push    skip_rows
        push    skip_columns
        push    rows
        push    columns
        push    y
        push    x
        call    far ptr _Draw_Clipped_EMM_Remap_Frame
        add     sp, 0Ch
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Point the sequencer at the map mask; each column writes its plane to SC_DATA
L16A43:
        mov     ax, DGROUP
        mov     ds, ax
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

        ; DI = x / 4, the byte within the row; AH = the map mask bit of plane x mod 4
        mov     ax, x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        mov     di, bx
        and     ax, VGA_PLANES - 1
        mov     bx, offset DGROUP:_ems_picture_plane_masks
        add     bx, ax
        mov     ah, byte ptr [bx]

        ; Keep the clip and size in the code segment, since DS is about to change
        mov     bx, skip_rows
        mov     cs_skip_rows, bx
        mov     bx, columns
        mov     cs_columns_left, bx
        mov     bx, rows
        mov     cs_height, bx

        ; DS = the page frame again (SI is still the frame's first column)
        mov     cx, skip_columns
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx

        ; Step SI over the skip_columns columns clipped off at the left, keeping AX in DX,
        ; moving the EMS mapping on whenever SI passes the third page
        cmp     cx, 0
        je      L16AC0
        mov     dx, ax
L16A9C:
        lodsw
        cmp     al, 0FFh
        je      L16ABB
        xchg    al, ah                          ; the length word is big-endian
        and     ax, 7FFFh
        add     si, ax
L16AA8:
        cmp     si, 3 * EMS_PAGE_SIZE
        jae     L16AB3
        loop    L16A9C
        jmp     short L16ABE
        db      90h                             ; TASM's pad after a short forward jump
L16AB3:
        call    _Advance_Clipped_EMM_Pages
        loop    L16A9C
        jmp     short L16ABE
        db      90h                             ; TASM's pad after a short forward jump
L16ABB:
        dec     si                              ; an empty column is one byte, not two
        jmp     short L16AA8
L16ABE:
        mov     ax, dx

        ; Next column: keep its start on the page; past the third page, move the mapping on
L16AC0:
        push    di
        cmp     si, 3 * EMS_PAGE_SIZE
        jb      L16ACA
        call    _Advance_Clipped_EMM_Pages

        ; Enable writes to this column's plane only
L16ACA:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; FFh: an empty column. Else DX = the bytes of runs that follow; bit 15 marks a
        ; column with repeat codes
        lodsb
        cmp     al, 0FFh
        je      L16B41
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L16AE2
        jmp     near ptr L16B84

        ; Plain column. BX = rows still to skip at the top
L16AE2:
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over whole runs above the clip; a run the clip top cuts goes on below
L16AE9:
        cmp     bx, 0
        je      L16B08
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        jbe     L16B65                          ; the clip top falls in the gap
        lodsb                                   ; the run's count
        mov     cl, al
        sub     bx, cx
        jb      L16B70                          ; the clip top falls in the pixels
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L16AE9
        jmp     short L16B41                    ; the column ended above the clip
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L16B08:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80, as gap * 5 * 16), CX = its count
L16B0D:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16B12:
        sub     bx, cx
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

        ; Copy the run's pixels down the column until the rows run out
L16B33:
        dec     bx
        js      L16B5C
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row (movsb moved DI on by one)
        loop    L16B33
        cmp     dx, 1
        jns     L16B0D

        ; Column done: next column, in the next plane; after plane 3, plane 0 of the next byte
L16B41:
        pop     di
        dec     cs_columns_left
        je      L16B56
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L16B53
        mov     ah, SC_MAP_PLANE0
        inc     di
L16B53:
        jmp     near ptr L16AC0
L16B56:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L16B5C:
        add     si, cx
        cmp     dx, 1
        jns     L16B0D
        jmp     short L16B41

        ; The clip top falls in the gap: move down past the part of the gap below it
L16B65:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16B12

        ; The clip top falls in the pixels: skip those above it, copy the rest
L16B70:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16B33

        ; Column with repeat codes. BX = rows still to skip at the top
L16B84:
        and     dx, 7FFFh
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over the runs and pixels above the clip
L16B8F:
        cmp     bx, 0
        je      L16BF2
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        js      L16BD7                          ; the clip top falls in the gap
        lodsb                                   ; the run's count of bytes
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L16BA3:
        lodsb
        cmp     al, 0E0h
        jae     L16BC0
        dec     bx
        js      L16BB4                          ; this pixel is the first below the clip top
        loop    L16BA3
        cmp     dx, 1
        jns     L16B8F
        jmp     short L16B41

        ; First visible pixel: BX = rows left less this one, then store it
L16BB4:
        add     cx, bx
        mov     bx, cs_height
        dec     bx
        inc     cx
        jmp     short L16C25
        db      90h                             ; TASM's pad after a short forward jump

        ; A repeat code above the clip: skip its rows and its colour byte
L16BC0:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L16BE3                          ; the clip top falls in the repeat
        dec     cx
        loop    L16BA3
        cmp     dx, 1
        jns     L16B8F
        jmp     near ptr L16B41

        ; The clip top falls in the gap: move down past the part of the gap below it
L16BD7:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16BFC
        db      90h                             ; TASM's pad after a short forward jump

        ; The clip top falls in a repeat: AL = its colour, CX = its rows below the clip
L16BE3:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16C3E
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L16BF2:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80), CX = its count of bytes
L16BF7:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16BFC:
        sub     bx, cx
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
L16C1D:
        dec     bx
        js      L16C6E
        lodsb
        cmp     al, 0E0h
        jae     L16C33
L16C25:
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L16C1D
        cmp     dx, 1
        jns     L16BF7
        jmp     near ptr L16B41

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down
L16C33:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx                              ; the loop counts the rows itself
L16C3E:
        dec     bx
        js      L16C6B
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L16C3E
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L16C1D
        cmp     dx, 1
        jns     L16BF7

        ; Column done: next column, in the next plane (as at L16B41)
        pop     di
        dec     cs_columns_left
        je      L16C65
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L16C62
        mov     ah, SC_MAP_PLANE0
        inc     di
L16C62:
        jmp     near ptr L16AC0
L16C65:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Past the bottom row inside a repeat: its two bytes are used
L16C6B:
        pop     cx
        dec     cx
        dec     cx

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L16C6E:
        add     si, cx
        cmp     dx, 1
        jns     L16BF7
        jmp     near ptr L16B41
_Draw_Clipped_EMM_Frame ENDP

; Advance_Clipped_EMM_Pages (near, no arguments)
;
; Maps the next EMM pages of the picture Draw_Clipped_EMM_Frame is drawing, once its columns pass the third page.
;
; Moves Draw_Clipped_EMM_Frame's EMS mapping on by three pages, for a column that starts past the third
; page of the page frame: maps logical pages cs_ems_page + 3 to + 6 of handle cs_ems_handle,
; and moves SI, the offset in the page frame (C000h or more), back by three pages.
;
; Returns SI less C000h. Changes SI, cs_ems_page and the flags; saves AX, BX and DX
; (EMM_Map_Four_Pages_Multiple saves the rest).
_Advance_Clipped_EMM_Pages PROC NEAR
        push    bx
        push    ax
        push    dx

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
        ; LATENT BUG: a frame of a picture in EMS that needed a second move of the mapping would be
        ; drawn from a page too far on after it. This inc makes cs_ems_page the old page + 4, not
        ; + 3; a second move needs a column more than 64K into the frame (it starts below 8000h in
        ; the page frame), and no frame of the game's pictures is known to be that large. Fixed in
        ; CP 1.60.
        inc     cs_ems_page
        pop     dx
        pop     ax
        pop     bx
        ret
_Advance_Clipped_EMM_Pages ENDP

; void far Draw_Clipped_EMM_Remap_Frame(int x, int y, int columns, int rows, int skip_columns, int skip_rows)
;
; Draws part of a frame with remap colours of a picture held in EMM, clipped to a window, onto the drawing page.
;
; Draws as Draw_Clipped_Remap_Frame does the frame whose first column is at DS:SI, which
; Draw_Clipped_EMM_Frame has mapped into the EMS page frame: at screen column x, row y of the
; page at segment draw_page_seg, columns columns of rows rows, starting skip_columns columns and
; skip_rows rows into the frame; a pixel of colour E8h-FFh recolours the pixel already on the page
; through colour-remap table (colour - E8h), at segment remap_tables_seg + 16 * that number. It
; never moves the EMS mapping, so the frame must lie in the four pages Draw_Clipped_EMM_Frame
; mapped. Draw_Clipped_EMM_Frame calls it for pictures with remap colours.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the code segment's variables; saves SI,
; DI, ES and DS. Expects the direction flag clear. Leaves the sequencer's index at SC_MAP_MASK,
; the graphics controller's at GC_READ_MAP, and both registers at the last column's plane.
_Draw_Clipped_EMM_Remap_Frame PROC FAR
        ARG     x:WORD, y:WORD, columns:WORD, rows:WORD, skip_columns:WORD, skip_rows:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; ES = the page's row y: draw_page_seg + y * 5 (80 bytes, 5 paragraphs, a row)
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the byte within the row; AH = plane x mod 4 in the high nibble and its
        ; map mask bit in the low nibble (SI kept in CX meanwhile)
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
        mov     cx, si
        mov     si, offset DGROUP:_ems_picture_plane_masks
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl
        mov     si, cx

        ; Keep the clip and size in the code segment, since DS is about to change
        mov     bx, skip_rows
        mov     cs_skip_rows, bx
        mov     bx, columns
        mov     cs_columns_left, bx
        mov     bx, rows
        mov     cs_height, bx

        ; DS = the page frame again
        mov     cx, skip_columns
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx

        ; Step SI over the skip_columns columns clipped off at the left, keeping AX in DX
        cmp     cx, 0
        je      L16D25
        mov     dx, ax
L16D0F:
        lodsw
        cmp     al, 0FFh
        je      L16D20
        xchg    al, ah                          ; the length word is big-endian
        and     ax, 7FFFh
        add     si, ax
        loop    L16D0F
        jmp     short L16D23
        db      90h                             ; TASM's pad after a short forward jump
L16D20:
        dec     si                              ; an empty column is one byte, not two
        loop    L16D0F
L16D23:
        mov     ax, dx

        ; Next column: keep its start on the page
L16D25:
        push    di

        ; Read from this column's plane, for the remap colours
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

        ; LATENT BUG: a frame with remap colours of a picture in EMS would be drawn as garbage from
        ; the first column starting past offset FC00h of the page frame on. Meant to move DS on by
        ; FC0h paragraphs and SI back by FC00h, the code, as in Draw_Clipped_Remap_Frame, has the
        ; first and last moves the wrong way round, so DS gets CX (0 to 30h here) and the columns are
        ; read from the bottom of memory; such a column starts more than 31K into the frame, and no
        ; remap picture of the game's is known to be that large. Fixed in CP 1.60.
        cmp     si, 0FC00h
        jb      L16D56
        mov     ds, cx
        add     cx, 0FC0h
        mov     cx, ds
        sub     si, 0FC00h

        ; The map mask again, from all of AH: the register ignores the plane number in the
        ; high nibble
L16D56:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; FFh: an empty column. Else DX = the bytes of runs that follow; bit 15 marks a
        ; column with repeat codes
        lodsb
        cmp     al, 0FFh
        je      L16DDE
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L16D7A
        jmp     near ptr L16E50

        ; The clip top falls in the gap: move down past the part of the gap below it
L16D6E:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16DAA
        db      90h                             ; TASM's pad after a short forward jump

        ; Plain column. BX = rows still to skip at the top
L16D7A:
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over whole runs above the clip; a run the clip top cuts goes on below
L16D81:
        cmp     bx, 0
        je      L16DA0
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        jbe     L16D6E                          ; the clip top falls in the gap
        lodsb                                   ; the run's count
        mov     cl, al
        sub     bx, cx
        jb      L16E0B                          ; the clip top falls in the pixels
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L16D81
        jmp     short L16DDE                    ; the column ended above the clip
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L16DA0:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80, as gap * 5 * 16), CX = its count
L16DA5:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16DAA:
        sub     bx, cx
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

        ; Store the run's pixels down the column until the rows run out; E8h-FFh remap
L16DCB:
        dec     bx
        js      L16E02
        lodsb
        cmp     al, 0E8h
        jae     L16E25
        stosb
L16DD4:
        add     di, VGA_ROW_BYTES - 1           ; down a row (the store moved DI on by one)
        loop    L16DCB
        cmp     dx, 1
        jns     L16DA5

        ; Column done: next column, in the next plane (number + 10h in the high nibble,
        ; mask bit shifted left); after plane 3, plane 0 of the next byte
L16DDE:
        pop     di
        dec     cs_columns_left
        je      L16E1F
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L16DFD
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
L16DFD:
        or      ah, cl
        jmp     near ptr L16D25

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L16E02:
        add     si, cx
        cmp     dx, 1
        jns     L16DA5
        jmp     short L16DDE

        ; The clip top falls in the pixels: skip those above it, store the rest
L16E0B:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16DCB
L16E1F:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Remap colour: DS = table (AL - E8h), at remap_tables_seg + 16 * its number, read from DGROUP;
        ; replace the page's pixel by its entry in the table
L16E25:
        sub     al, 0E8h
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
        movsb
        pop     ds
        pop     si
        jmp     short L16DD4

        ; Column with repeat codes. BX = rows still to skip at the top
L16E50:
        and     dx, 7FFFh
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over the runs and pixels above the clip
L16E5B:
        cmp     bx, 0
        je      L16EBF
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        js      L16EA4                          ; the clip top falls in the gap
        lodsb                                   ; the run's count of bytes
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L16E6F:
        lodsb
        cmp     al, 0E0h
        jae     L16E8D
        dec     bx
        js      L16E81                          ; this pixel is the first below the clip top
        loop    L16E6F
        cmp     dx, 1
        jns     L16E5B
        jmp     near ptr L16DDE

        ; First visible pixel: BX = rows left less this one, then store it
L16E81:
        add     cx, bx
        mov     bx, cs_height
        dec     bx
        inc     cx
        jmp     short L16EF2
        db      90h                             ; TASM's pad after a short forward jump

        ; A repeat code above the clip: skip its rows and its colour byte
L16E8D:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L16EB0                          ; the clip top falls in the repeat
        dec     cx
        loop    L16E6F
        cmp     dx, 1
        jns     L16E5B
        jmp     near ptr L16DDE

        ; The clip top falls in the gap: move down past the part of the gap below it
L16EA4:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16EC9
        db      90h                             ; TASM's pad after a short forward jump

        ; The clip top falls in a repeat: AL = its colour, CX = its rows below the clip
L16EB0:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16F0F
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L16EBF:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80), CX = its count of bytes
L16EC4:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16EC9:
        sub     bx, cx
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

        ; Store the run's pixels down the column, expanding repeat codes. A single pixel is
        ; below E0h on every path to L16EF2, so its remap test never succeeds
L16EEA:
        dec     bx
        js      L16F2D
        lodsb
        cmp     al, 0E0h
        jae     L16F04
L16EF2:
        cmp     al, 0E8h
        jae     L16F37
        stosb
L16EF7:
        add     di, VGA_ROW_BYTES - 1           ; down a row (the store moved DI on by one)
        loop    L16EEA
        cmp     dx, 1
        jns     L16EC4
        jmp     near ptr L16DDE

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down
L16F04:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx                              ; the loop counts the rows itself
L16F0F:
        cmp     al, 0E8h
        jae     L16F62
L16F13:
        dec     bx
        js      L16F2A
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L16F13
L16F1C:
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L16EEA
        cmp     dx, 1
        jns     L16EC4
        jmp     near ptr L16DDE

        ; Past the bottom row inside a remapped repeat: restore SI and DS first
L16F28:
        pop     ds
        pop     si

        ; Past the bottom row inside a repeat: its two bytes are used
L16F2A:
        pop     cx
        dec     cx
        dec     cx

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L16F2D:
        add     si, cx
        cmp     dx, 1
        jns     L16EC4
        jmp     near ptr L16DDE

        ; Remap colour, as at L16E25; never reached (see L16EEA)
L16F37:
        sub     al, 0E8h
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
        movsb
        pop     ds
        pop     si
        jmp     short L16EF7

        ; Repeated remap colour: DS = its table, as at L16E25, then remap each pixel beneath
        ; down the repeat
L16F62:
        sub     al, 0E8h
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
L16F7F:
        dec     bx
        js      L16F28
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L16F7F
        pop     ds
        pop     si
        jmp     short L16F1C
_Draw_Clipped_EMM_Remap_Frame ENDP

EMMFRM_TEXT ENDS
        END
