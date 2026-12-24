; Segment at file offset 0x113F0, written in assembly (ASSEMBLY.md: files written in assembly).
; Draws a frame of the EMM animation (Draw_EMM_Animation, PICTURE.C), a picture whose data is held in
; expanded memory, whole onto the planar (unchained 256-colour) screen page at segment draw_page_seg:
;   Draw_EMM_Animation_Frame  maps the frame into the EMS page frame and draws it column by column, one VGA
;              plane per column
;   Map_Next_EMM_Frame_Page  maps the frame's next 16K page, sliding the window on through the frame
;   Draw_EMM_Animation_Remap_Frame  draws a frame with remap colours, which recolour the screen under them
; FRAME.ASM holds similar decoders.
;
; A frame, as these routines read it: one byte they skip, then for each column of the picture
; either PIC_EMPTY_COLUMN alone, or a big-endian word (bit 15 set if the column is repeat-coded,
; bits 0-14 the number of bytes that follow for the column) and runs of [n] [rows to skip]
; [n bytes of pixels]. In a repeat-coded column a pixel byte of PIC_REPEAT or more stands for
; (byte AND 1Fh) + 1 copies of the byte after it, and the two bytes count in n.

        INCLUDE HARDWARE.INC
        INCLUDE TYPES.INC

; A picture's header is TYPES.INC's Picture_Header, both in conventional memory (Draw_EMM_Animation_Frame's
; pic, which gives the width and where the data starts in EMM: Picture_Header_emm_handle, _emm_page,
; _emm_offset) and at the start of the data, the copy of its LBX entry in EMM (which gives
; Picture_Header_remap_colors). In the EMM copy the frame offsets follow it, from size Picture_Header:
; a dword per frame, its offset from the data's start.

; Pixel bytes of a frame
PIC_EMPTY_COLUMN EQU    0FFh    ; a column's first byte: the column has no pixels
PIC_REPEAT      EQU     0E0h    ; repeat-coded columns: this byte and up is a repeat code
PIC_REMAP       EQU     0E8h    ; Draw_EMM_Animation_Remap_Frame: this colour and up picks colour-remap table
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

EMMANIM_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:EMMANIM_TEXT, DS:DGROUP
        PUBLIC  _Draw_EMM_Animation_Frame, _Map_Next_EMM_Frame_Page, _Draw_EMM_Animation_Remap_Frame

; Scratch words in the code segment, set by Draw_EMM_Animation_Frame for the frame being drawn, since DS points
; at the EMS page frame while it is drawn:
frame_page LABEL BYTE                   ; the logical page in physical page 0 (Map_Next_EMM_Frame_Page advances it)
        db      0, 0
frame_handle LABEL BYTE                 ; the EMS handle of the picture's data
        db      0, 0
frame_columns LABEL BYTE                ; the picture's width, the number of columns to draw
        db      0, 0

; void far Draw_EMM_Animation_Frame(int x, int y, unsigned pic, int frame)
;
; Draws frame `frame` (from 0) of the EMM picture whose header is at segment pic, whole and unclipped,
; with its top left at (x, y) on the page at draw_page_seg; Draw_EMM_Animation draws the EMM animation with it.
;
; The header at pic:0 gives the width and where the data starts in EMM; the data's own header
; gives the frame's offset and the remap flag (a picture with remap colours goes to Draw_EMM_Animation_Remap_Frame).
; The frame is read through physical pages 0 and 1 of the page frame (emm_page_frame), which
; Map_Next_EMM_Frame_Page slides on as the decoding nears their end. EMS errors are ignored, and the window
; stays mapped. Takes x, y (the screen column and row of its top left), pic (the segment of the
; picture's header) and frame on the stack. Returns nothing. Saves SI, DI, ES and DS; changes AX,
; BX, CX, DX, the flags, the VGA's indexes, map mask and read map, and frame_page to frame_columns.
; Expects the direction flag clear, as Borland C leaves it.
_Draw_EMM_Animation_Frame PROC FAR
        ARG     x:WORD, y:WORD, pic:WORD, frame:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = ES = the picture's header; keep its width as the column count
        mov     ax, pic
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[Picture_Header_width]
        mov     word ptr cs:frame_columns, ax

        ; DX = the data's EMS handle, BX = its first logical page, SI = DI = its offset there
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
        mov     ax, frame
        shl     ax, 1
        shl     ax, 1
        add     si, ax
        add     si, size Picture_Header

        ; AX:DX = the frame's offset in the data, past its first byte, read from the page frame
        mov     ax, word ptr _emm_page_frame
        mov     ds, ax
        lodsw
        mov     dx, ax
        lodsw
        inc     dx
        adc     ax, 0                           ; LATENT BUG: a frame at an offset whose low word is
                                                ; FFFFh would be drawn from data 64K too early. inc
                                                ; sets no carry, so adc adds the clear carry of add si,
                                                ; size Picture_Header instead; Draw_EMM_Animation, the
                                                ; only caller, always sets the frame's offset to 4000h

        ; Split it: AX = whole 16K pages, DX = the offset in the last one
        shl     dx, 1
        rcl     ax, 1
        shl     dx, 1
        rcl     ax, 1
        shr     dx, 1
        shr     dx, 1

        ; Add where the data starts: AX = the frame's logical page, DX = its offset in it
        add     al, byte ptr es:[Picture_Header_emm_page]
        adc     ah, 0
        add     dx, word ptr es:[Picture_Header_emm_offset]
        cmp     dx, EMS_PAGE_SIZE
        jb      draw_keep_page
        and     dx, EMS_PAGE_SIZE - 1
        inc     ax

        ; Keep the page; DI = the picture's remap flag, read from the EMM copy of its header while
        ; the data's start is mapped; SI = the frame's offset, BX = its page
draw_keep_page:
        mov     word ptr cs:frame_page, ax
        mov     bx, Picture_Header_remap_colors
        add     bx, di
        mov     bl, byte ptr [bx]
        xor     bh, bh
        mov     di, bx
        mov     si, dx
        mov     bx, ax

        ; Keep the handle (DX) for Map_Next_EMM_Frame_Page
        mov     dl, byte ptr es:[Picture_Header_emm_handle]
        xor     dh, dh
        mov     word ptr cs:frame_handle, dx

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

        ; Remap pixels: Draw_EMM_Animation_Remap_Frame draws the frame from SI and the window mapped here
        cmp     di, 0
        je      draw_columns
        push    pic
        nop
        push    y
        push    x
        call    far ptr _Draw_EMM_Animation_Remap_Frame
        add     sp, 6
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Sequencer: select the map mask, which each column sets to its plane
draw_columns:
        mov     ax, DGROUP
        mov     ds, ax
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; ES = the screen page from row y (VGA_ROW_BYTES, 5 paragraphs, a row)
        mov     ax, y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the column's byte in its plane; AH = the map-mask bit of plane x mod 4
        mov     ax, x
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
        mov     bx, word ptr cs:frame_columns

        ; Each column: keep its top; slide the window on 16K once SI is within 1K of its end,
        ; so that a column never runs past it
draw_next_column:
        push    di
        cmp     si, 2 * EMS_PAGE_SIZE - 400h
        jb      draw_column
        call    _Map_Next_EMM_Frame_Page

        ; Sequencer: write only to the column's plane
draw_column:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; An empty column, or DX = its byte count, bit 15 set if it is repeat-coded
        lodsb
        cmp     al, PIC_EMPTY_COLUMN
        je      draw_column_done
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      draw_repeat_column

        ; Plain column, each run: move DI down the rows to skip (the run's second byte, times
        ; VGA_ROW_BYTES as 5 * 16)
draw_run:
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
draw_pixel:
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    draw_pixel
        cmp     dx, 1
        jns     draw_run

        ; Column done: back to its top; stop after the last
draw_column_done:
        pop     di
        dec     bx
        je      draw_done

        ; Next column's plane; after plane 3, plane 0 of the next byte
        shl     ah, 1
        cmp     ah, 9
        js      draw_same_byte
        mov     ah, 1
        inc     di
draw_same_byte:
        jmp     short draw_next_column

        ; Repeat-coded column: drop the flag from the byte count
draw_repeat_column:
        and     dx, 7FFFh

        ; Each run: move DI down the rows to skip, as at draw_run
draw_repeat_run:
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
draw_repeat_byte:
        lodsb
        cmp     al, PIC_REPEAT
        jae     draw_repeat_code
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    draw_repeat_byte
        cmp     dx, 1
        jns     draw_repeat_run
        jmp     short draw_column_done

        ; Repeat code: write the next byte (code AND 1Fh) + 1 times down the column
draw_repeat_code:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
draw_repeat_pixel:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    draw_repeat_pixel

        ; The code and its byte were two of the run's bytes
        pop     cx
        dec     cx
        loop    draw_repeat_byte
        cmp     dx, 1
        jns     draw_repeat_run

        ; Column done, as at draw_column_done
        pop     di
        dec     bx
        je      draw_done
        shl     ah, 1
        cmp     ah, 9
        js      draw_repeat_same_byte
        mov     ah, 1
        inc     di
draw_repeat_same_byte:
        jmp     near ptr draw_next_column

draw_done:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_EMM_Animation_Frame ENDP

; void near Map_Next_EMM_Frame_Page(void)
;
; Maps the frame's next 16K page: logical pages frame_page + 1 and + 2 of frame_handle into physical
; pages 0 and 1, and moves SI, the next byte to decode, 16K back so that it points at the same byte.
;
; Called by the decoders of Draw_EMM_Animation_Frame and Draw_EMM_Animation_Remap_Frame, which pass
; SI, the next byte's offset in the page frame (2 * EMS_PAGE_SIZE - 400h or more); C does not call
; it, and it takes nothing on the stack. Returns SI less EMS_PAGE_SIZE. Advances frame_page. Keeps
; AX (the plane mask in AH) and BX (the column count); changes CX (to AX), DX and the flags. EMS
; errors are ignored.
_Map_Next_EMM_Frame_Page PROC NEAR
        push    bx
        mov     cx, ax

        ; EMS: map the next logical page into physical page 0
        inc     word ptr cs:frame_page
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     bx, word ptr cs:frame_page
        mov     dx, word ptr cs:frame_handle
        int     INT_EMS

        ; EMS: map the one after it into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, word ptr cs:frame_page
        inc     bx
        mov     dx, word ptr cs:frame_handle
        int     INT_EMS

        ; The same byte, now 16K lower in the page frame
        sub     si, EMS_PAGE_SIZE
        mov     ax, cx
        pop     bx
        ret
_Map_Next_EMM_Frame_Page ENDP

; void far Draw_EMM_Animation_Remap_Frame(int x, int y, unsigned unused_pic)
;
; Draws the frame Draw_EMM_Animation_Frame has mapped (SI: its offset in the page frame) at (x, y) as
; Draw_EMM_Animation_Frame does, except that a colour of PIC_REMAP or more is a shade, which recolours the
; pixel under it.
;
; A shade picks one of the 24 colour-remap tables of 256 bytes at segment remap_tables_seg (16
; paragraphs each), and the screen pixel under it becomes its entry there; to read the screen
; the graphics controller's read map follows each column's plane. unused_pic, the segment of the
; picture's header that Draw_EMM_Animation_Frame passes, is not read.
; Quirk: in a repeat-coded column only repeated pixels can be shades, since a single byte of
; PIC_REPEAT or more is always a repeat code, so the test for PIC_REMAP after it never succeeds.
; Takes x and y on the stack, SI and the mapped window, frame_page, frame_handle and frame_columns
; from Draw_EMM_Animation_Frame. Returns nothing. Changes AX, BX, CX, DX, SI, DI, ES, DS, the flags
; and the VGA's indexes, map mask and read map; unlike Draw_EMM_Animation_Frame it saves no
; registers but BP, leaving that to Draw_EMM_Animation_Frame, its only caller.
_Draw_EMM_Animation_Remap_Frame PROC FAR
        ARG     x:WORD, y:WORD, unused_pic:WORD
        push    bp
        mov     bp, sp

        ; ES = the screen page from row y (VGA_ROW_BYTES, 5 paragraphs, a row)
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, y
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DI = x / 4, the column's byte in its plane; AH = the map-mask bit of plane x mod 4 in
        ; its low nibble and the plane's number in its high nibble
        mov     ax, x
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
        mov     bx, word ptr cs:frame_columns

        ; Each column: keep its top; slide the window on 16K once SI is within 1K of its end
remap_next_column:
        push    di
        cmp     si, 2 * EMS_PAGE_SIZE - 400h
        jb      remap_column
        call    _Map_Next_EMM_Frame_Page

        ; Graphics controller: read from the column's plane
remap_column:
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
        je      remap_column_done
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     remap_run
        jmp     near ptr remap_repeat_column

        ; Plain column, each run: move DI down the rows to skip (the run's second byte, times
        ; VGA_ROW_BYTES as 5 * 16)
remap_run:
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
remap_pixel:
        lodsb
        cmp     al, PIC_REMAP
        jae     remap_shade
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    remap_pixel
        cmp     dx, 1
        jns     remap_run

        ; Column done: back to its top; stop after the last
remap_column_done:
        pop     di
        dec     bx
        je      remap_done

        ; Next column's plane, in both nibbles of AH; after plane 3, plane 0 of the next byte
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      remap_same_byte
        mov     cl, 0
        mov     ah, 1
        inc     di
remap_same_byte:
        or      ah, cl
        jmp     near ptr remap_next_column

remap_done:
        pop     bp
        ret

        ; Shade: DS = its remap table; replace the screen pixel by its entry there
remap_shade:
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
        loop    remap_pixel
        cmp     dx, 1
        js      remap_column_done
        jmp     near ptr remap_run

        ; Repeat-coded column: drop the flag from the byte count
remap_repeat_column:
        and     dx, 7FFFh

        ; Each run: move DI down the rows to skip, as at remap_run
remap_repeat_run:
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
remap_repeat_byte:
        lodsb
        cmp     al, PIC_REPEAT
        jae     remap_repeat_code
        cmp     al, PIC_REMAP
        jae     remap_single_shade
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    remap_repeat_byte
        cmp     dx, 1
        jns     remap_repeat_run
        jmp     near ptr remap_column_done
        ; Unreachable: pop bp; ret
        db      5Dh, 0CBh

        ; Single shade, as at remap_shade (unreachable)
remap_single_shade:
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
        loop    remap_repeat_byte
        cmp     dx, 1
        jns     remap_repeat_column
        jmp     near ptr remap_column_done

        ; Repeat code: CX = (code AND 1Fh) + 1, AL = the byte to repeat, a colour or a shade
remap_repeat_code:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        cmp     al, PIC_REMAP
        jae     remap_repeat_shade

        ; Colour: write it CX times down the column
remap_repeat_colour:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    remap_repeat_colour

        ; The code and its byte were two of the run's bytes
        pop     cx
        dec     cx
        loop    remap_repeat_byte
        cmp     dx, 1
        jns     remap_to_repeat_run
        jmp     near ptr remap_column_done
remap_to_repeat_run:
        jmp     near ptr remap_repeat_run

        ; Shade: DS = its remap table; replace CX screen pixels down the column by their entries
remap_repeat_shade:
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
remap_shade_pixel:
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, VGA_ROW_BYTES - 1
        loop    remap_shade_pixel

        ; The code and its byte were two of the run's bytes
        pop     ds
        pop     si
        pop     cx
        dec     cx
        dec     cx
        je      remap_shade_run_end
        jmp     near ptr remap_repeat_byte
remap_shade_run_end:
        cmp     dx, 1
        jns     remap_to_repeat_run
        jmp     near ptr remap_column_done
        ; Unreachable: pop bp; ret
        db      5Dh, 0CBh
_Draw_EMM_Animation_Remap_Frame ENDP

EMMANIM_TEXT ENDS
        END
