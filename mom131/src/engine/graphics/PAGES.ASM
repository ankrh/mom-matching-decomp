; Segment at file offset 0x12770, written in assembly (ASSEMBLY.md: TASM segments).
; Screen pages of the unchained 320x200 mode: which page drawing goes to, the page flip, and
; whole-page copies between pages through the VGA's latches, four pixels per byte moved.
;
; Video memory holds four 16 KB pages per plane (HARDWARE.INC: VGA_PAGE_PARAS). Pages 0 and 1
; are the screens: shown_page is the one shown, the other the back page. Pages 2 (A800h) and 3
; (AC00h) are off-screen stores. draw_page_seg is the segment the drawing routines write to.

        INCLUDE HARDWARE.INC

        EXTRN   _Wait_For_Vertical_Retrace:FAR                  ; wait for the start of vertical retrace
        EXTRN   _Set_Cursor_For_Point:FAR                  ; mouse: pick the cursor shape for (x, y)
        EXTRN   _Get_Cursor_Shape:FAR                  ; mouse: cursor shape, 0 if none is shown
        EXTRN   _Hold_Cursor_Drawing:FAR                  ; mouse: hold off the handler's cursor redraw
        EXTRN   _Resume_Cursor_Drawing:FAR                  ; mouse: restore the handler's cursor redraw
        EXTRN   _Get_Pointer_X:FAR                  ; mouse: pointer x
        EXTRN   _Get_Pointer_Y:FAR                  ; mouse: pointer y
        EXTRN   _Set_Pointer_Position:FAR                  ; mouse: set the pointer's position (x, y)
        EXTRN   _Save_Under_Cursor:FAR                  ; mouse: save the shown page under the cursor at (x, y)
        EXTRN   _Restore_Under_Cursor:FAR                  ; mouse: put the saved background back on the shown page
        EXTRN   _Restore_Back_Page_Under_Cursor:FAR                  ; mouse: put the saved background on the back page
        EXTRN   _Draw_Cursor_Shown_Page:FAR                  ; mouse: draw the cursor on the shown page at (x, y)

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _draw_page_seg:WORD                    ; segment the drawing routines write to
        EXTRN   _shown_page:WORD                    ; screen page shown, 0 or 1
_DATA   ENDS

PAGES_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:PAGES_TEXT, DS:DGROUP
        PUBLIC  _Set_Draw_To_Shown_Page, _Set_Draw_To_Back_Page, _Get_Draw_Page, _Flip_Screen_Pages, _Copy_Shown_Page_To_Back_Page
        PUBLIC  _Copy_Shown_Page_In_Slices, _Copy_Shown_Page_In_One_Move, _Save_Back_Page_To_Page_2, _Restore_Back_Page_From_Page_2, _Save_Back_Page_To_Page_3
        PUBLIC  _Restore_Back_Page_From_Page_3, _Unused_Copy_Planar_To_Draw_Page

; void far Set_Draw_To_Shown_Page(void)
;
; Points drawing at the page being shown: draw_page_seg = segment of page shown_page, so that what is
; drawn appears at once.
;
; Takes no arguments, returns nothing. Changes AX.
_Set_Draw_To_Shown_Page PROC FAR
        ; Segment of the shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr _draw_page_seg, ax
        ret
_Set_Draw_To_Shown_Page ENDP

; void far Set_Draw_To_Back_Page(void)
;
; Points drawing at the back page: draw_page_seg = segment of page 1 - shown_page, the one not shown.
;
; Takes no arguments, returns nothing. Changes AX.
_Set_Draw_To_Back_Page PROC FAR
        ; Segment of the back page: VGA_SEGMENT + (1 - shown_page) * VGA_PAGE_PARAS
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr _draw_page_seg, ax
        ret
_Set_Draw_To_Back_Page ENDP

; int far Get_Draw_Page(void)
;
; Returns in AX the screen page drawing goes to: 0 if draw_page_seg is page 0's segment, else 1.
;
; Takes no arguments. Changes AX.
_Get_Draw_Page PROC FAR
        mov     ax, word ptr _draw_page_seg
        cmp     ax, VGA_SEGMENT
        je      L127AC
        mov     ax, 1
        ret
L127AC:
        sub     ax, ax
        ret
_Get_Draw_Page ENDP

; void far Flip_Screen_Pages(void)
;
; Flips the screen pages: shows the back page (shown_page = 1 - shown_page), waits for the vertical
; retrace, at whose start the CRT controller takes up the new start address, and then points
; drawing at the page now hidden (Set_Draw_To_Back_Page). Writes only the start address's high byte, so
; the low byte must be 0.
;
; Takes no arguments, returns nothing. Changes AX, BX and DX; saves ES, DS, SI and DI.
_Flip_Screen_Pages PROC FAR
        push    es
        push    ds
        push    si
        push    di

        ; The back page becomes the shown page
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     word ptr _shown_page, ax

        ; Its start address, high byte: page * 4000h, the page's offset in each plane
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        mov     bx, ax

        ; Display from there
        mov     dx, CRTC_INDEX
        mov     al, CRTC_START_HIGH
        out     dx, al
        inc     dx                              ; CRTC_DATA
        mov     al, bl
        out     dx, al

        ; Wait until the new page is on screen, then draw to the old one
        call    _Wait_For_Vertical_Retrace
        call    _Set_Draw_To_Back_Page

        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Flip_Screen_Pages ENDP

; void far Copy_Shown_Page_To_Back_Page(void)
;
; Copies the shown page to the back page: while a mouse cursor is shown, a slice at a time
; that keeps the cursor moving and out of the copy (Copy_Shown_Page_In_Slices), else in one move (Copy_Shown_Page_In_One_Move).
;
; Takes no arguments, returns nothing. Changes AX, BX, CX and DX; saves DS, ES, SI and DI.
_Copy_Shown_Page_To_Back_Page PROC FAR
        push    ds
        push    es
        push    si
        push    di
        call    _Get_Cursor_Shape
        cmp     ax, 0
        je      L127FB
        call    far ptr _Copy_Shown_Page_In_Slices
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
L127FB:
        call    far ptr _Copy_Shown_Page_In_One_Move
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_Copy_Shown_Page_To_Back_Page ENDP

; Stack slots of Copy_Shown_Page_In_Slices (far call: [bp+2] return offset, [bp+4] return segment)
cc_shown_seg    EQU     <word ptr [bp-2]>       ; segment of the shown page, the copy's source
cc_start_x      EQU     <word ptr [bp-4]>       ; pointer x when the copy began
cc_start_y      EQU     <word ptr [bp-6]>       ; pointer y when the copy began
cc_dgroup       EQU     <word ptr [bp-0Ah]>     ; DGROUP, for the mouse routines

; void far Copy_Shown_Page_In_Slices(void)
;
; Copies the shown page to the back page through the latches, in four slices of 50 rows, while
; a mouse cursor is shown. The copy carries the cursor drawn on the shown page along, so after
; each slice the background saved under it is put back on the back page (Restore_Back_Page_Under_Cursor). Between
; slices, if the pointer has left where it was when the copy began, the cursor is redrawn on
; the shown page at its new place. That start position is never updated, so once the pointer
; has moved the cursor is redrawn after every slice. The mouse handler's own cursor redraw is
; held off meanwhile, since it would change the VGA's registers in mid-copy.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX
; and DX; saves DS, ES, SI and DI. Leaves the graphics controller's bit mask at GC_BM_CPU.
; The word at [bp-8] is reserved but never used.
_Copy_Shown_Page_In_Slices PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        push    ds
        push    es
        push    si
        push    di
        mov     ax, ds
        mov     cc_dgroup, ax

        ; Hold off the handler's cursor redraw; note where the pointer is
        call    _Hold_Cursor_Drawing
        call    _Get_Pointer_X
        mov     cc_start_x, ax
        call    _Get_Pointer_Y
        mov     cc_start_y, ax

        ; DS = shown page, the source
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax
        mov     cc_shown_seg, ax

        ; ES = the other screen page, the back page
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     es, bx
        sub     si, si
        sub     di, di

        ; The cursor routines between slices change the map mask and the graphics
        ; controller's index, so set up the latch copy again for each slice:
        ; write all four planes...
L1284B:
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, SC_MAP_ALL
        out     dx, al

        ; ...with every bit from the latches the read of each byte fills
        mov     ax, GC_BIT_MASK
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, GC_BM_LATCHES
        out     dx, al

        ; Copy 50 rows, a quarter of the screen, then let the CPU's bits through again
        mov     cx, VGA_ROW_BYTES * 50
        rep movsb
        mov     al, GC_BM_CPU
        out     dx, al

        ; Rub out the cursor the slice brought along to the back page
        mov     ax, cc_dgroup
        mov     ds, ax
        call    _Restore_Back_Page_Under_Cursor

        ; Pointer still where it was when the copy began: nothing to redraw
        call    _Get_Pointer_Y
        push    ax                              ; y
        call    _Get_Pointer_X
        cmp     ax, cc_start_x
        jne     L12889
        pop     bx
        cmp     bx, cc_start_y
        je      L128AB
        push    bx

        ; It moved: take the cursor off the shown page, save the background at the
        ; new place, draw the cursor there and record the position
L12889:
        push    ax                              ; x
        call    _Set_Cursor_For_Point
        call    _Restore_Under_Cursor
        call    _Save_Under_Cursor
        call    _Set_Cursor_For_Point
        call    _Draw_Cursor_Shown_Page
        call    _Set_Pointer_Position
        add     sp, 4

        ; Next slice, until the whole screen is copied
L128AB:
        mov     ds, cc_shown_seg
        cmp     si, VGA_PAGE_BYTES
        jb      L1284B

        ; Rub out the cursor on the back page once more; restore the handler's redraw
        mov     ax, cc_dgroup
        mov     ds, ax
        call    _Restore_Back_Page_Under_Cursor
        call    _Resume_Cursor_Drawing

        pop     di
        pop     si
        pop     es
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_Copy_Shown_Page_In_Slices ENDP

; void far Copy_Shown_Page_In_One_Move(void)
;
; Copies the shown page to the back page in one move through the latches, four pixels per
; byte, with the mouse handler's cursor redraw held off, since it would change the VGA's
; registers in mid-copy.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX
; and DX; saves DS, ES, SI and DI. Leaves the map mask at all planes and the graphics
; controller's bit mask at GC_BM_CPU.
_Copy_Shown_Page_In_One_Move PROC FAR
        push    ds
        push    es
        push    si
        push    di
        call    _Hold_Cursor_Drawing

        ; DS = shown page, the source
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax

        ; ES = the other screen page, the back page
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     es, bx

        ; Write all four planes
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, SC_MAP_ALL
        out     dx, al
        sub     si, si
        sub     di, di

        ; ...with every bit from the latches the read of each byte fills
        mov     ax, GC_BIT_MASK
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                              ; GC_DATA
        xor     al, al                          ; GC_BM_LATCHES
        out     dx, al

        ; Copy the whole screen, then let the CPU's bits through again
        mov     cx, VGA_PAGE_BYTES
        rep movsb
        mov     al, GC_BM_CPU
        out     dx, al

        call    _Resume_Cursor_Drawing
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_Copy_Shown_Page_In_One_Move ENDP

; void far Save_Back_Page_To_Page_2(void)
;
; Stores the back page in page 2 (A800h), off screen: a whole-screen copy through the
; latches, four pixels per byte. Does not hold off the mouse handler's cursor redraw.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX
; and DX; saves DS, ES, SI and DI. Leaves the map mask at all planes and the graphics
; controller's bit mask at GC_BM_CPU.
_Save_Back_Page_To_Page_2 PROC FAR
        push    ds
        push    es
        push    si
        push    di

        ; DS = back page, the source
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax

        ; ES = page 2
        mov     bx, VGA_SEGMENT + 2 * VGA_PAGE_PARAS
        mov     es, bx
        sub     si, si
        sub     di, di

        ; Write all four planes...
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, SC_MAP_ALL
        out     dx, al

        ; ...with every bit from the latches the read of each byte fills
        mov     ax, GC_BIT_MASK
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                              ; GC_DATA
        xor     al, al                          ; GC_BM_LATCHES
        out     dx, al

        ; Copy the whole screen, then let the CPU's bits through again
        mov     cx, VGA_PAGE_BYTES
        rep movsb
        mov     al, GC_BM_CPU
        out     dx, al

        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_Save_Back_Page_To_Page_2 ENDP

; void far Restore_Back_Page_From_Page_2(void)
;
; Restores the back page from page 2 (A800h), where Save_Back_Page_To_Page_2 stored it: a whole-screen copy
; through the latches, four pixels per byte. Does not hold off the mouse handler's cursor
; redraw.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, CX and
; DX; saves DS, ES, SI and DI. Leaves the map mask at all planes and the graphics
; controller's bit mask at GC_BM_CPU.
_Restore_Back_Page_From_Page_2 PROC FAR
        push    ds
        push    es
        push    si
        push    di

        ; ES = back page, the destination
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     es, ax

        ; DS = page 2
        mov     ax, VGA_SEGMENT + 2 * VGA_PAGE_PARAS
        mov     ds, ax
        sub     si, si
        sub     di, di

        ; Write all four planes...
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, SC_MAP_ALL
        out     dx, al

        ; ...with every bit from the latches the read of each byte fills
        mov     ax, GC_BIT_MASK
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                              ; GC_DATA
        xor     al, al                          ; GC_BM_LATCHES
        out     dx, al

        ; Copy the whole screen, then let the CPU's bits through again
        mov     cx, VGA_PAGE_BYTES
        rep movsb
        mov     al, GC_BM_CPU
        out     dx, al

        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_Restore_Back_Page_From_Page_2 ENDP

; void far Save_Back_Page_To_Page_3(void)
;
; Stores the back page in page 3 (AC00h), off screen: a whole-screen copy through the
; latches, four pixels per byte. Does not hold off the mouse handler's cursor redraw.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX
; and DX; saves DS, ES, SI and DI. Leaves the map mask at all planes and the graphics
; controller's bit mask at GC_BM_CPU.
_Save_Back_Page_To_Page_3 PROC FAR
        push    ds
        push    es
        push    si
        push    di

        ; DS = back page, the source
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax

        ; ES = page 3
        mov     bx, VGA_SEGMENT + 3 * VGA_PAGE_PARAS
        mov     es, bx
        sub     si, si
        sub     di, di

        ; Write all four planes...
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, SC_MAP_ALL
        out     dx, al

        ; ...with every bit from the latches the read of each byte fills
        mov     ax, GC_BIT_MASK
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                              ; GC_DATA
        xor     al, al                          ; GC_BM_LATCHES
        out     dx, al

        ; Copy the whole screen, then let the CPU's bits through again
        mov     cx, VGA_PAGE_BYTES
        rep movsb
        mov     al, GC_BM_CPU
        out     dx, al

        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_Save_Back_Page_To_Page_3 ENDP

; void far Restore_Back_Page_From_Page_3(void)
;
; Restores the back page from page 3 (AC00h), where Save_Back_Page_To_Page_3 stored it: a whole-screen copy
; through the latches, four pixels per byte. Does not hold off the mouse handler's cursor
; redraw.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, CX and
; DX; saves DS, ES, SI and DI. Leaves the map mask at all planes and the graphics
; controller's bit mask at GC_BM_CPU.
_Restore_Back_Page_From_Page_3 PROC FAR
        push    ds
        push    es
        push    si
        push    di

        ; ES = back page, the destination
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     es, ax

        ; DS = page 3
        mov     ax, VGA_SEGMENT + 3 * VGA_PAGE_PARAS
        mov     ds, ax
        sub     si, si
        sub     di, di

        ; Write all four planes...
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, SC_MAP_ALL
        out     dx, al

        ; ...with every bit from the latches the read of each byte fills
        mov     ax, GC_BIT_MASK
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                              ; GC_DATA
        xor     al, al                          ; GC_BM_LATCHES
        out     dx, al

        ; Copy the whole screen, then let the CPU's bits through again
        mov     cx, VGA_PAGE_BYTES
        rep movsb
        mov     al, GC_BM_CPU
        out     dx, al

        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_Restore_Back_Page_From_Page_3 ENDP

; Stack slots of Unused_Copy_Planar_To_Draw_Page (far call: [bp+2] return offset, [bp+4] return segment)
pl_src_seg      EQU     <word ptr [bp+6]>       ; segment of the planar image, at offset 0

; void far Unused_Copy_Planar_To_Draw_Page(unsigned src_seg)
;
; Copies a full-screen image held plane by plane in ordinary memory, at src_seg:0 ([bp+6]),
; to the page draw_page_seg: 16000 bytes for plane 0, then plane 1, 2 and 3, 64000 bytes in all.
; Writes only the sequencer's data port, so the sequencer's index must already be at its map
; mask (Set_Graphics_Mode leaves it there).
;
; Returns nothing. Assumes the direction flag clear. Changes AX, CX and DX; saves DS, ES, SI
; and DI. Leaves the map mask at plane 3 only.
_Unused_Copy_Planar_To_Draw_Page PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    es
        push    si
        push    di

        ; ES = drawing page, DS = the image
        mov     ax, word ptr _draw_page_seg
        mov     es, ax
        mov     ax, pl_src_seg
        mov     ds, ax

        ; Plane 0: the image's first 16000 bytes
        mov     dx, SC_DATA
        mov     al, SC_MAP_PLANE0
        out     dx, al
        sub     si, si
        sub     di, di
        mov     cx, VGA_PAGE_BYTES / 2          ; words
        rep movsw

        ; Plane 1: the next 16000; SI runs on through the image
        mov     al, SC_MAP_PLANE1
        out     dx, al
        sub     di, di
        mov     cx, VGA_PAGE_BYTES / 2
        rep movsw

        ; Plane 2
        mov     al, SC_MAP_PLANE2
        out     dx, al
        sub     di, di
        mov     cx, VGA_PAGE_BYTES / 2
        rep movsw

        ; Plane 3
        mov     al, SC_MAP_PLANE3
        out     dx, al
        sub     di, di
        mov     cx, VGA_PAGE_BYTES / 2
        rep movsw

        pop     di
        pop     si
        pop     es
        pop     ds
        pop     bp
        ret
_Unused_Copy_Planar_To_Draw_Page ENDP

PAGES_TEXT ENDS
        END
