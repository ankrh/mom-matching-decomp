; Segment at file offset 0x16440, written in assembly (ASSEMBLY.md: files written in assembly).
; Picture drawing: one frame of a picture, already clipped, onto the off-screen page of the
; unchained 256-colour screen (Set_Graphics_Mode's mode), column by column, one plane per column.
; Draw_Clipped_Remap_Frame also draws colours E8h-FFh as remaps of the pixels beneath (shadows, tints).
;
; A frame is a run of columns, left to right. A column is either the one byte FFh (nothing to
; draw), or a big-endian word, bit 15 set if the column uses repeat codes and bits 0-14 the
; number of bytes that follow, then runs to the end of those bytes. A run is a byte count, a
; byte gap and count bytes of pixels: skip gap rows down (left transparent), then draw. In a
; column with repeat codes, a pixel byte E0h-FFh means: draw the byte after it
; (code AND 1Fh) + 1 rows down, and the run's count counts bytes, not rows.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _draw_page_seg:WORD                    ; segment of the page drawn to
        PUBLIC  _picture_plane_masks
_picture_plane_masks db      1, 2, 4, 8                      ; SC_MAP_MASK bit of planes 0 to 3
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
_DATA   ENDS

CLIPFRM_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:CLIPFRM_TEXT, DS:DGROUP
        PUBLIC  _Draw_Clipped_Frame, _Draw_Clipped_Remap_Frame

; Variables in the code segment, which both routines use while DS points at the picture
L1644A LABEL BYTE
        db      0, 0, 0, 0                      ; rows to skip at the top (low word used)
L1644E LABEL BYTE
        db      0, 0                            ; rows to draw
L16450 LABEL BYTE
        db      0, 0                            ; columns left to draw
cs_skip_rows    EQU     <word ptr cs:L1644A>
cs_height       EQU     <word ptr cs:L1644E>
cs_columns_left EQU     <word ptr cs:L16450>

; void far Draw_Clipped_Frame(int pic_x, int pic_y, int pic_width, int pic_height, int skip_columns,
;                    int skip_rows, unsigned frame_off, unsigned frame_seg)
;
; Draws the clipped part of a picture's frame (format above), held in conventional memory and
; without remap colours, onto the page at segment draw_page_seg. Draw_Clipped_Picture clips and
; calls it.
;
; On the stack: pic_x and pic_y, the screen column and row of the first pixel drawn; pic_width
; columns of pic_height rows are drawn, starting skip_columns columns and skip_rows rows into
; the frame, whose first column lies at frame_seg:frame_off.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear. Leaves the sequencer's index at SC_MAP_MASK and the map mask at the
; last column's plane.
_Draw_Clipped_Frame PROC FAR
        ARG     pic_x:WORD, pic_y:WORD, pic_width:WORD, pic_height:WORD, \
                skip_columns:WORD, skip_rows:WORD, frame_off:WORD, frame_seg:WORD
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
        mov     si, offset DGROUP:_picture_plane_masks
        add     si, ax
        lodsb
        mov     ah, al

        ; Keep the clip and size in the code segment, since DS is about to change
        mov     bx, skip_rows
        mov     cs_skip_rows, bx
        mov     bx, pic_width
        mov     cs_columns_left, bx
        mov     bx, pic_height
        mov     cs_height, bx

        ; DS:SI = the frame's first column
        mov     cx, skip_columns
        mov     dx, frame_seg
        mov     si, frame_off
        mov     ds, dx

        ; Step SI over the skip_columns columns clipped off at the left, keeping AX in DX
        cmp     cx, 0
        je      next_column
        mov     dx, ax
L164B0:
        lodsw
        cmp     al, 0FFh
        je      L164C1
        xchg    al, ah                          ; the length word is big-endian
        and     ax, 7FFFh
        add     si, ax
        loop    L164B0
        jmp     short L164C4
        db      90h                             ; TASM's pad after a short forward jump
L164C1:
        dec     si                              ; an empty column is one byte, not two
        loop    L164B0
L164C4:
        mov     ax, dx

        ; Next column: keep its start on the page
next_column:
        push    di

        ; LATENT BUG: a frame drawn clipped would be drawn as garbage from the first column
        ; starting more than 63K into it on. Meant to move DS on by FC0h paragraphs and SI back by
        ; FC00h once SI reaches FC00h, the code has the first and last moves the wrong way round,
        ; so DS gets CX (a count below 100h) and the columns are read from the bottom of memory;
        ; Draw_Clipped_Picture passes a frame_off of 1 to 10h, and no picture of the game's drawn
        ; clipped is known to have a frame that large. Fixed in CP 1.60.
        cmp     si, 0FC00h
        jb      L164D9
        mov     ds, cx
        add     cx, 0FC0h
        mov     cx, ds
        sub     si, 0FC00h

        ; Enable writes to this column's plane only
L164D9:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; FFh: an empty column. Else DX = the bytes of runs that follow; bit 15 marks a
        ; column with repeat codes
        lodsb
        cmp     al, 0FFh
        je      column_done
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L164F1
        jmp     near ptr repeat_column

        ; Plain column. BX = rows still to skip at the top
L164F1:
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over whole runs above the clip; a run the clip top cuts goes on below
L164F8:
        cmp     bx, 0
        je      L16517
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        jbe     L16574                          ; the clip top falls in the gap
        lodsb                                   ; the run's count
        mov     cl, al
        sub     bx, cx
        jb      L1657F                          ; the clip top falls in the pixels
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L164F8
        jmp     short column_done               ; the column ended above the clip
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L16517:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80, as gap * 5 * 16), CX = its count
next_run:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16521:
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
L16542:
        dec     bx
        js      L1656B
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row (movsb moved DI on by one)
        loop    L16542
        cmp     dx, 1
        jns     next_run

        ; Column done: next column, in the next plane; after plane 3, plane 0 of the next byte
column_done:
        pop     di
        dec     cs_columns_left
        je      L16565
        shl     ah, 1
        cmp     ah, 9
        js      L16562
        mov     ah, 1
        inc     di
L16562:
        jmp     near ptr next_column
L16565:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L1656B:
        add     si, cx
        cmp     dx, 1
        jns     next_run
        jmp     short column_done

        ; The clip top falls in the gap: move down past the part of the gap below it
L16574:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16521

        ; The clip top falls in the pixels: skip those above it, copy the rest
L1657F:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16542

        ; Column with repeat codes. BX = rows still to skip at the top
repeat_column:
        and     dx, 7FFFh
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over the runs and pixels above the clip
L1659E:
        cmp     bx, 0
        je      L16601
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        js      L165E6                          ; the clip top falls in the gap
        lodsb                                   ; the run's count of bytes
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L165B2:
        lodsb
        cmp     al, 0E0h
        jae     L165CF
        dec     bx
        js      L165C3                          ; this pixel is the first below the clip top
        loop    L165B2
        cmp     dx, 1
        jns     L1659E
        jmp     short column_done

        ; First visible pixel: BX = rows left less this one, then store it
L165C3:
        add     cx, bx
        mov     bx, cs_height
        dec     bx
        inc     cx
        jmp     short L16634
        db      90h                             ; TASM's pad after a short forward jump

        ; A repeat code above the clip: skip its rows and its colour byte
L165CF:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L165F2                          ; the clip top falls in the repeat
        dec     cx
        loop    L165B2
        cmp     dx, 1
        jns     L1659E
        jmp     near ptr column_done

        ; The clip top falls in the gap: move down past the part of the gap below it
L165E6:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L1660B
        db      90h                             ; TASM's pad after a short forward jump

        ; The clip top falls in a repeat: AL = its colour, CX = its rows below the clip
L165F2:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L1664D
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L16601:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80), CX = its count of bytes
next_repeat_run:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L1660B:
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
L1662C:
        dec     bx
        js      L1667D
        lodsb
        cmp     al, 0E0h
        jae     L16642
L16634:
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row (stosb moved DI on by one)
        loop    L1662C
        cmp     dx, 1
        jns     next_repeat_run
        jmp     near ptr column_done

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down
L16642:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx                              ; the loop counts the rows itself
L1664D:
        dec     bx
        js      L1667A
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L1664D
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L1662C
        cmp     dx, 1
        jns     next_repeat_run

        ; Column done: next column, in the next plane (as at column_done)
        pop     di
        dec     cs_columns_left
        je      L16674
        shl     ah, 1
        cmp     ah, 9
        js      L16671
        mov     ah, 1
        inc     di
L16671:
        jmp     near ptr next_column
L16674:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Past the bottom row inside a repeat: its two bytes are used
L1667A:
        pop     cx
        dec     cx
        dec     cx

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L1667D:
        add     si, cx
        cmp     dx, 1
        jns     next_repeat_run
        jmp     near ptr column_done
_Draw_Clipped_Frame ENDP

; void far Draw_Clipped_Remap_Frame(int pic_x, int pic_y, int pic_width, int pic_height,
;                    int skip_columns, int skip_rows, unsigned frame_off, unsigned frame_seg)
;
; Draws a clipped frame of a picture with remap colours, as Draw_Clipped_Frame draws one without.
; A pixel of colour E8h-FFh (in a column with repeat codes, only a repeated one) is not drawn
; as itself: it recolours the pixel already on the page through colour-remap table
; (colour - E8h), the 256-byte table at segment remap_tables_seg + 16 * that number. So each
; column also selects its plane for reading, in the graphics controller. Draw_Clipped_Picture
; clips and calls it.
;
; On the stack: the same arguments as Draw_Clipped_Frame's: pic_x and pic_y, the screen column
; and row of the first pixel drawn; pic_width columns of pic_height rows are drawn, starting
; skip_columns columns and skip_rows rows into the frame, whose first column lies at
; frame_seg:frame_off.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Expects the
; direction flag clear. Leaves the sequencer's index at SC_MAP_MASK, the graphics controller's
; at GC_READ_MAP, and both registers at the last column's plane.
_Draw_Clipped_Remap_Frame PROC FAR
        ARG     pic_x:WORD, pic_y:WORD, pic_width:WORD, pic_height:WORD, \
                skip_columns:WORD, skip_rows:WORD, frame_off:WORD, frame_seg:WORD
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
        mov     si, offset DGROUP:_picture_plane_masks
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl

        ; Keep the clip and size in the code segment, since DS is about to change
        mov     bx, skip_rows
        mov     cs_skip_rows, bx
        mov     bx, pic_width
        mov     cs_columns_left, bx
        mov     bx, pic_height
        mov     cs_height, bx

        ; DS:SI = the frame's first column
        mov     cx, skip_columns
        mov     dx, frame_seg
        mov     si, frame_off
        mov     ds, dx

        ; Step SI over the skip_columns columns clipped off at the left, keeping AX in DX
        cmp     cx, 0
        je      L16701
        mov     dx, ax
L166EB:
        lodsw
        cmp     al, 0FFh
        je      L166FC
        xchg    al, ah                          ; the length word is big-endian
        and     ax, 7FFFh
        add     si, ax
        loop    L166EB
        jmp     short L166FF
        db      90h                             ; TASM's pad after a short forward jump
L166FC:
        dec     si                              ; an empty column is one byte, not two
        loop    L166EB
L166FF:
        mov     ax, dx

        ; Next column: keep its start on the page
L16701:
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
        and     al, 0Fh
        out     dx, al

        ; LATENT BUG: a frame drawn clipped would be drawn as garbage from the first column
        ; starting more than 63K into it on. Meant to move DS on by FC0h paragraphs and SI back by
        ; FC00h once SI reaches FC00h, the code has the first and last moves the wrong way round,
        ; so DS gets CX (a count below 100h) and the columns are read from the bottom of memory;
        ; Draw_Clipped_Picture passes a frame_off of 1 to 10h, and no picture of the game's drawn
        ; clipped is known to have a frame that large. Fixed in CP 1.60.
        cmp     si, 0FC00h
        jb      L16732
        mov     ds, cx
        add     cx, 0FC0h
        mov     cx, ds
        sub     si, 0FC00h

        ; The map mask again, from all of AH: the register ignores the plane number in the
        ; high nibble
L16732:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; FFh: an empty column. Else DX = the bytes of runs that follow; bit 15 marks a
        ; column with repeat codes
        lodsb
        cmp     al, 0FFh
        je      L167BA
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L16756
        jmp     near ptr L1682C

        ; The clip top falls in the gap: move down past the part of the gap below it
L1674A:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L16786
        db      90h                             ; TASM's pad after a short forward jump

        ; Plain column. BX = rows still to skip at the top
L16756:
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over whole runs above the clip; a run the clip top cuts goes on below
L1675D:
        cmp     bx, 0
        je      L1677C
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        jbe     L1674A                          ; the clip top falls in the gap
        lodsb                                   ; the run's count
        mov     cl, al
        sub     bx, cx
        jb      L167E7                          ; the clip top falls in the pixels
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L1675D
        jmp     short L167BA                    ; the column ended above the clip
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L1677C:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80, as gap * 5 * 16), CX = its count
L16781:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16786:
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
L167A7:
        dec     bx
        js      L167DE
        lodsb
        cmp     al, 0E8h
        jae     L16801
        stosb
L167B0:
        add     di, VGA_ROW_BYTES - 1           ; down a row (the store moved DI on by one)
        loop    L167A7
        cmp     dx, 1
        jns     L16781

        ; Column done: next column, in the next plane (number + 10h in the high nibble,
        ; mask bit shifted left); after plane 3, plane 0 of the next byte
L167BA:
        pop     di
        dec     cs_columns_left
        je      L167FB
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L167D9
        mov     cl, 0
        mov     ah, 1
        inc     di
L167D9:
        or      ah, cl
        jmp     near ptr L16701

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L167DE:
        add     si, cx
        cmp     dx, 1
        jns     L16781
        jmp     short L167BA

        ; The clip top falls in the pixels: skip those above it, store the rest
L167E7:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L167A7
L167FB:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Remap colour: DS = table (AL - E8h), at remap_tables_seg + 16 * its number, read from DGROUP;
        ; replace the page's pixel by its entry in the table
L16801:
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
        jmp     short L167B0

        ; Column with repeat codes. BX = rows still to skip at the top
L1682C:
        and     dx, 7FFFh
        mov     bx, cs_skip_rows
        xor     ch, ch

        ; Step over the runs and pixels above the clip
L16837:
        cmp     bx, 0
        je      L1689B
        mov     cl, byte ptr [si+1]             ; the run's gap
        sub     bx, cx
        js      L16880                          ; the clip top falls in the gap
        lodsb                                   ; the run's count of bytes
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L1684B:
        lodsb
        cmp     al, 0E0h
        jae     L16869
        dec     bx
        js      L1685D                          ; this pixel is the first below the clip top
        loop    L1684B
        cmp     dx, 1
        jns     L16837
        jmp     near ptr L167BA

        ; First visible pixel: BX = rows left less this one, then store it
L1685D:
        add     cx, bx
        mov     bx, cs_height
        dec     bx
        inc     cx
        jmp     short L168CE
        db      90h                             ; TASM's pad after a short forward jump

        ; A repeat code above the clip: skip its rows and its colour byte
L16869:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L1688C                          ; the clip top falls in the repeat
        dec     cx
        loop    L1684B
        cmp     dx, 1
        jns     L16837
        jmp     near ptr L167BA

        ; The clip top falls in the gap: move down past the part of the gap below it
L16880:
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L168A5
        db      90h                             ; TASM's pad after a short forward jump

        ; The clip top falls in a repeat: AL = its colour, CX = its rows below the clip
L1688C:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, cs_height
        jmp     short L168EB
        db      90h                             ; TASM's pad after a short forward jump

        ; BX = rows left to draw
L1689B:
        mov     bx, cs_height

        ; Next run: move DI down past its gap (gap * 80), CX = its count of bytes
L168A0:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L168A5:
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
        ; below E0h on every path to L168CE, so its remap test never succeeds
L168C6:
        dec     bx
        js      L16909
        lodsb
        cmp     al, 0E0h
        jae     L168E0
L168CE:
        cmp     al, 0E8h
        jae     L16913
        stosb
L168D3:
        add     di, VGA_ROW_BYTES - 1           ; down a row (the store moved DI on by one)
        loop    L168C6
        cmp     dx, 1
        jns     L168A0
        jmp     near ptr L167BA

        ; Repeat code: store the next byte (code AND 1Fh) + 1 rows down
L168E0:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx                              ; the loop counts the rows itself
L168EB:
        cmp     al, 0E8h
        jae     L1693E
L168EF:
        dec     bx
        js      L16906
        stosb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L168EF
L168F8:
        pop     cx
        dec     cx                              ; the code and colour bytes are used
        loop    L168C6
        cmp     dx, 1
        jns     L168A0
        jmp     near ptr L167BA

        ; Past the bottom row inside a remapped repeat: restore SI and DS first
L16904:
        pop     ds
        pop     si

        ; Past the bottom row inside a repeat: its two bytes are used
L16906:
        pop     cx
        dec     cx
        dec     cx

        ; Past the bottom row: step SI over the rest of the run, and over every later run
L16909:
        add     si, cx
        cmp     dx, 1
        jns     L168A0
        jmp     near ptr L167BA

        ; Remap colour, as at L16801; never reached (see L168C6)
L16913:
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
        jmp     short L168D3

        ; Repeated remap colour: DS = its table, as at L16801, then remap each pixel beneath
        ; down the repeat
L1693E:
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
L1695B:
        dec     bx
        js      L16904
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, VGA_ROW_BYTES - 1           ; down a row
        loop    L1695B
        pop     ds
        pop     si
        jmp     short L168F8
_Draw_Clipped_Remap_Frame ENDP

CLIPFRM_TEXT ENDS
        END
