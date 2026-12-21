; Segment at file offset 0x113F0, written in assembly (ASSEMBLY.md: TASM segments).
; Draws a frame of a picture whose data is held in expanded memory (EMM) onto the planar
; (unchained 256-colour) screen page at segment draw_page_seg: FUN_113FE maps the frame into the EMS page
; frame and decodes it column by column, one VGA plane per column; FUN_115F4 does the same for
; frames with colour-remap pixels, which recolour the screen under them; FUN_115C5 slides the
; mapped window on through the frame. S12A60.ASM holds similar decoders.
;
; A frame, as these routines read it: one byte they skip, then for each column of the picture
; either PIC_EMPTY_COLUMN alone, or a big-endian word (bit 15 set if the column is repeat-coded,
; bits 0-14 the number of bytes that follow for the column) and runs of [n] [rows to skip]
; [n bytes of pixels]. In a repeat-coded column a pixel byte of PIC_REPEAT or more stands for
; (byte AND 1Fh) + 1 copies of the byte after it, and the two bytes count in n.

        INCLUDE HARDWARE.INC

; A picture's header, the first bytes of the picture both in conventional memory (FUN_113FE's
; pic) and in the copy of its LBX entry in EMM
PIC_WIDTH       EQU     00h     ; word: width, the number of columns
PIC_EMM_HANDLE  EQU     0Ah     ; byte (conventional copy): EMS handle holding the picture's data
PIC_EMM_PAGE    EQU     0Bh     ; byte (conventional copy): logical page where the data starts
PIC_EMM_OFFSET  EQU     0Ch     ; word (conventional copy): the data's offset in that page
PIC_REMAP_FLAG  EQU     11h     ; byte (EMM copy): nonzero if the frames hold remap pixels
PIC_FRAME_OFFSETS EQU   12h     ; dwords (EMM copy): each frame's offset from the data's start

; Pixel bytes of a frame
PIC_EMPTY_COLUMN EQU    0FFh    ; a column's first byte: the column has no pixels
PIC_REPEAT      EQU     0E0h    ; repeat-coded columns: this byte and up is a repeat code
PIC_REMAP       EQU     0E8h    ; FUN_115F4: this colour and up picks colour-remap table
                                ; (colour - PIC_REMAP) of the 24 at segment remap_tables_seg

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _emm_pic_plane_masks
        db      0, 0
; Map-mask bit of each VGA plane, indexed by x mod 4
_emm_pic_plane_masks db      1, 2, 4, 8
        EXTRN   _emm_page_frame:WORD
        EXTRN   _draw_page_seg:WORD
        EXTRN   _remap_tables_seg:WORD
_DATA   ENDS

S113F0_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S113F0_TEXT, DS:DGROUP
        PUBLIC  _FUN_113FE, _FUN_115C5, _FUN_115F4

; Scratch words in the code segment, set by FUN_113FE for the frame being drawn, since DS points
; at the EMS page frame while it is drawn:
; L113F8: the logical page mapped into physical page 0 (FUN_115C5 advances it)
L113F8 LABEL BYTE
        db      0, 0
; L113FA: the EMS handle of the picture's data
L113FA LABEL BYTE
        db      0, 0
; L113FC: the picture's width, the number of columns to draw
L113FC LABEL BYTE
        db      0, 0

; Stack slots of FUN_113FE, after its push bp; mov bp, sp
draw_x          EQU     <word ptr [bp+6]>       ; screen column of the left edge
draw_y          EQU     <word ptr [bp+8]>       ; screen row of the top edge
draw_pic        EQU     <word ptr [bp+0Ah]>     ; segment of the picture's header
draw_frame      EQU     <word ptr [bp+0Ch]>     ; frame to draw, from 0

; void far FUN_113FE(int x, int y, unsigned pic, int frame)
;
; Draws a frame of a picture held in EMM, such as an animation loaded by FUN_15C35, onto the
; screen page at draw_page_seg with its top left corner at (x, y), without clipping. The header at pic:0
; gives the width and where the picture's data starts in EMM; the data's own header gives the
; frame's offset and whether the picture uses remap pixels. Maps the two logical pages from the
; one holding the frame into physical pages 0 and 1 of the page frame (emm_page_frame) and decodes the
; frame from there; FUN_115C5 slides the window on as the decoding nears its end. A picture with
; remap pixels is drawn by FUN_115F4 instead.
;
; x at [bp+6], y at [bp+8], pic at [bp+0Ah], frame at [bp+0Ch].
;
; Returns nothing; EMS errors are ignored, and the window stays mapped. Changes AX, BX, CX, DX,
; the flags, the VGA's sequencer index and map mask (and with FUN_115F4 the graphics controller's
; index and read map) and the words at L113F8 to L113FC; SI, DI, ES and DS are restored. Draws
; upwards: the direction flag must be clear, as Borland C leaves it.
_FUN_113FE PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = ES = the picture's header; keep its width as the column count
        mov     ax, draw_pic
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[PIC_WIDTH]
        mov     word ptr cs:L113FC, ax

        ; DX = the data's EMS handle, BX = its first logical page, SI = DI = its offset there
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

        ; EMS: map the data's first page into physical page 0 and the next into page 1
        push    bx
        push    dx
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        int     INT_EMS
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        pop     dx
        pop     bx
        inc     bx
        int     INT_EMS

        ; SI = the frame's entry in the data's table of frame offsets
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, draw_frame
        shl     ax, 1
        shl     ax, 1
        add     si, ax
        add     si, PIC_FRAME_OFFSETS

        ; AX:DX = the frame's offset in the data, past its first byte, read from the page frame
        mov     ax, word ptr _emm_page_frame
        mov     ds, ax
        lodsw
        mov     dx, ax
        lodsw
        inc     dx
        adc     ax, 0

        ; Split it: AX = whole 16K pages, DX = the offset in the last one
        shl     dx, 1
        rcl     ax, 1
        shl     dx, 1
        rcl     ax, 1
        shr     dx, 1
        shr     dx, 1

        ; Add where the data starts: AX = the frame's logical page, DX = its offset in it
        add     al, byte ptr es:[PIC_EMM_PAGE]
        adc     ah, 0
        add     dx, word ptr es:[PIC_EMM_OFFSET]
        cmp     dx, EMS_PAGE_SIZE
        jb      L11476
        and     dx, EMS_PAGE_SIZE - 1
        inc     ax

        ; Keep the page; DI = the picture's remap flag, read while the data's start is mapped;
        ; SI = the frame's offset, BX = its page
L11476:
        mov     word ptr cs:L113F8, ax
        mov     bx, PIC_REMAP_FLAG
        add     bx, di
        mov     bl, byte ptr [bx]
        xor     bh, bh
        mov     di, bx
        mov     si, dx
        mov     bx, ax

        ; Keep the handle (DX) for FUN_115C5
        mov     dl, byte ptr es:[PIC_EMM_HANDLE]
        xor     dh, dh
        mov     word ptr cs:L113FA, dx

        ; EMS: map the frame's page into physical page 0 and the next into page 1
        push    bx
        push    dx
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        int     INT_EMS
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        pop     dx
        pop     bx
        inc     bx
        int     INT_EMS

        ; Remap pixels: FUN_115F4 draws the frame from SI and the window mapped here
        cmp     di, 0
        je      L114C1
        push    draw_pic
        nop
        push    draw_y
        push    draw_x
        call    far ptr _FUN_115F4
        add     sp, 6
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Sequencer: select the map mask, which each column sets to its plane
L114C1:
        mov     ax, DGROUP
        mov     ds, ax
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; ES = the screen page from row y (VGA_ROW_BYTES, 5 paragraphs, a row)
        mov     ax, draw_y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the column's byte in its plane; AH = the map-mask bit of plane x mod 4
        mov     ax, draw_x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        mov     di, bx
        and     ax, VGA_PLANES - 1
        mov     bx, offset DGROUP:_emm_pic_plane_masks
        add     bx, ax
        mov     ah, byte ptr [bx]

        ; DS = the page frame, BX = columns left
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx
        mov     bx, word ptr cs:L113FC

        ; Each column: keep its top; slide the window on 16K once SI is within 1K of its end,
        ; so that a column never runs past it
L114FD:
        push    di
        cmp     si, 2 * EMS_PAGE_SIZE - 400h
        jb      L11507
        call    _FUN_115C5

        ; Sequencer: write only to the column's plane
L11507:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; An empty column, or DX = its byte count, bit 15 set if it is repeat-coded
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      L1154B
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L1155B

        ; Plain column, each run: move DI down the rows to skip (the run's second byte, times
        ; VGA_ROW_BYTES as 5 * 16)
L1151C:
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

        ; CX = the run's pixels (its first byte); take them and the two header bytes off DX
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Copy the pixels down the column, a row apart
L11540:
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    L11540
        cmp     dx, 1
        jns     L1151C

        ; Column done: back to its top; stop after the last
L1154B:
        pop     di
        dec     bx
        je      L115BF

        ; Next column's plane; after plane 3, plane 0 of the next byte
        shl     ah, 1
        cmp     ah, 9
        js      L11559
        mov     ah, 1
        inc     di
L11559:
        jmp     short L114FD

        ; Repeat-coded column: drop the flag from the byte count
L1155B:
        and     dx, 7FFFh

        ; Each run: move DI down the rows to skip, as at L1151C
L1155F:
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

        ; CX = the run's bytes; take them and the two header bytes off DX
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Each byte: a pixel to write, or a repeat code
L11583:
        lodsb
        cmp     al, PIC_REPEAT
        jae     L11595
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L11583
        cmp     dx, 1
        jns     L1155F
        jmp     short L1154B

        ; Repeat code: write the next byte (code AND 1Fh) + 1 times down the column
L11595:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
L1159F:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L1159F

        ; The code and its byte were two of the run's bytes
        pop     cx
        dec     cx
        loop    L11583
        cmp     dx, 1
        jns     L1155F

        ; Column done, as at L1154B
        pop     di
        dec     bx
        je      L115BF
        shl     ah, 1
        cmp     ah, 9
        js      L115BC
        mov     ah, 1
        inc     di
L115BC:
        jmp     near ptr L114FD

L115BF:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_113FE ENDP

; FUN_115C5 (near, registers only)
;
; Slides the EMS window of the frame being drawn on by one 16K page: maps the next logical page
; of handle L113FA into physical page 0 and the one after into physical page 1, and moves SI back
; by 16K so that it points at the same byte. Called by the decoders of FUN_113FE and FUN_115F4.
;
; SI: the offset in the page frame of the next byte to decode. L113F8: the logical page in
; physical page 0, which it advances; L113FA: the EMS handle.
;
; Returns SI - EMS_PAGE_SIZE. Keeps AX (the plane mask in AH) and BX (the column count); changes
; CX (to AX), DX, the flags and L113F8. EMS errors are ignored.
_FUN_115C5 PROC NEAR
        push    bx
        mov     cx, ax

        ; EMS: map the next logical page into physical page 0
        inc     word ptr cs:L113F8
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     bx, word ptr cs:L113F8
        mov     dx, word ptr cs:L113FA
        int     INT_EMS

        ; EMS: map the one after it into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, word ptr cs:L113F8
        inc     bx
        mov     dx, word ptr cs:L113FA
        int     INT_EMS

        ; The same byte, now 16K lower in the page frame
        sub     si, EMS_PAGE_SIZE
        mov     ax, cx
        pop     bx
        ret
_FUN_115C5 ENDP

; Stack slots of FUN_115F4, after its push bp; mov bp, sp
remap_x         EQU     <word ptr [bp+6]>       ; screen column of the left edge
remap_y         EQU     <word ptr [bp+8]>       ; screen row of the top edge

; void far FUN_115F4(int x, int y, unsigned pic)
;
; FUN_113FE's decoder for pictures with remap pixels, called by it once the frame is mapped:
; draws the frame at (x, y) on the screen page at draw_page_seg as FUN_113FE does, except that a pixel
; of PIC_REMAP or more is not a colour but a shade: it picks one of the 24 colour-remap tables of
; 256 bytes at segment remap_tables_seg (16 paragraphs each), and the screen pixel under it becomes that
; pixel's entry in the table. To read the screen it sets the graphics controller's read map to
; the plane each column writes. In a repeat-coded column only repeated pixels can be shades: a
; single byte of PIC_REPEAT or more is always a repeat code, so the test for PIC_REMAP after it
; never succeeds.
;
; x at [bp+6], y at [bp+8]; pic, at [bp+0Ah], is not used. SI: the frame's offset in the page
; frame, past its first byte; L113F8 to L113FC as FUN_113FE sets them.
;
; Returns nothing. Changes AX, BX, CX, DX, SI, DI, ES, DS (to the page frame), the flags, the
; VGA's sequencer and graphics controller indexes, map mask and read map, and L113F8; unlike the
; segment's other far routine it saves none of them, leaving that to FUN_113FE.
_FUN_115F4 PROC FAR
        push    bp
        mov     bp, sp

        ; ES = the screen page from row y (VGA_ROW_BYTES, 5 paragraphs, a row)
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, remap_y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the column's byte in its plane; AH = the map-mask bit of plane x mod 4 in
        ; its low nibble and the plane's number in its high nibble
        mov     ax, remap_x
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
        mov     bx, offset DGROUP:_emm_pic_plane_masks
        add     bx, ax
        mov     al, byte ptr [bx]
        mov     ah, al
        or      ah, cl

        ; DS = the page frame, BX = columns left
        mov     bx, word ptr _emm_page_frame
        mov     ds, bx
        mov     bx, word ptr cs:L113FC

        ; Each column: keep its top; slide the window on 16K once SI is within 1K of its end
L1163B:
        push    di
        cmp     si, 2 * EMS_PAGE_SIZE - 400h
        jb      L11645
        call    _FUN_115C5

        ; Graphics controller: read from the column's plane
L11645:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx
        mov     al, ah
        shr     al, 1
        shr     al, 1
        shr     al, 1
        shr     al, 1
        out     dx, al

        ; Sequencer: write only to the column's plane
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx
        mov     al, ah
        and     al, 0Fh
        out     dx, al

        ; An empty column, or DX = its byte count, bit 15 set if it is repeat-coded
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      L116A9
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L11675
        jmp     near ptr L11702

        ; Plain column, each run: move DI down the rows to skip (the run's second byte, times
        ; VGA_ROW_BYTES as 5 * 16)
L11675:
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

        ; CX = the run's pixels (its first byte); take them and the two header bytes off DX
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Each pixel: a colour to write down the column, or a shade
L11699:
        lodsb
        cmp     al, PIC_REMAP
        jae     L116CB
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L11699
        cmp     dx, 1
        jns     L11675

        ; Column done: back to its top; stop after the last
L116A9:
        pop     di
        dec     bx
        je      L116C9

        ; Next column's plane, in both nibbles of AH; after plane 3, plane 0 of the next byte
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L116C4
        mov     cl, 0
        mov     ah, 1
        inc     di
L116C4:
        or      ah, cl
        jmp     near ptr L1163B

L116C9:
        pop     bp
        ret

        ; Shade: DS = its remap table; replace the screen pixel by its entry there
L116CB:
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
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L11699
        cmp     dx, 1
        js      L116A9
        jmp     near ptr L11675

        ; Repeat-coded column: drop the flag from the byte count
L11702:
        and     dx, 7FFFh

        ; Each run: move DI down the rows to skip, as at L11675
L11706:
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

        ; CX = the run's bytes; take them and the two header bytes off DX
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx

        ; Each byte: a repeat code, or a colour to write (the shade test cannot succeed here)
L1172A:
        lodsb
        cmp     al, PIC_REPEAT
        jae     L1177A
        cmp     al, PIC_REMAP
        jae     L11743
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L1172A
        cmp     dx, 1
        jns     L11706
        jmp     near ptr L116A9
        ; Unreachable: pop bp; ret
        db      5Dh, 0CBh

        ; Single shade, as at L116CB (unreachable)
L11743:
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
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L1172A
        cmp     dx, 1
        jns     L11702
        jmp     near ptr L116A9

        ; Repeat code: CX = (code AND 1Fh) + 1, AL = the byte to repeat, a colour or a shade
L1177A:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        cmp     al, PIC_REMAP
        jae     L1179D

        ; Colour: write it CX times down the column
L11788:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L11788

        ; The code and its byte were two of the run's bytes
        pop     cx
        dec     cx
        loop    L1172A
        cmp     dx, 1
        jns     L1179A
        jmp     near ptr L116A9
L1179A:
        jmp     near ptr L11706

        ; Shade: DS = its remap table; replace CX screen pixels down the column by their entries
L1179D:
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
L117BA:
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    L117BA

        ; The code and its byte were two of the run's bytes
        pop     ds
        pop     si
        pop     cx
        dec     cx
        dec     cx
        je      L117D3
        jmp     near ptr L1172A
L117D3:
        cmp     dx, 1
        jns     L1179A
        jmp     near ptr L116A9
        ; Unreachable: pop bp; ret
        db      5Dh, 0CBh
_FUN_115F4 ENDP

S113F0_TEXT ENDS
        END
