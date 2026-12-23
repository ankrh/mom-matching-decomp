; Segment at file offset 0x117D0, written in assembly (ASSEMBLY.md: TASM segments).
; Screen transitions of the unchained 320x200 mode: ways of bringing the back page's picture
; onto the shown page a piece at a time (a dissolve, wipes, slides and scrolls), a line copied
; from the back page, and a shifted copy of the screen stored in page 2.
;
; Pages 0 and 1 are the screens (HARDWARE.INC: VGA_PAGE_PARAS): shown_page is the one shown, the
; other the back page; page 2 (A800h) is an off-screen store. The routines copy a plane at a
; time, reading through the graphics controller's read map and writing through the sequencer's
; map mask, so one byte moved is one pixel. Their state lives in words in this code segment.

        .386

        INCLUDE HARDWARE.INC

        EXTRN   _Mark_Time:FAR                  ; timer: take the mark from the BIOS tick count
        EXTRN   _Wait_Ticks_After_Mark:FAR                  ; timer: wait until N ticks after the mark
        EXTRN   _Flip_Screen_Pages:FAR                  ; flip the screen pages, draw to the new back page
        EXTRN   _Set_Cursor_For_Point:FAR                  ; mouse: pick the cursor shape for (x, y)
        EXTRN   _Hold_Cursor_Drawing:FAR                  ; mouse: hold off the handler's cursor redraw
        EXTRN   _Resume_Cursor_Drawing:FAR                  ; mouse: restore the handler's cursor redraw
        EXTRN   _Get_Pointer_X:FAR                  ; mouse: pointer x
        EXTRN   _Get_Pointer_Y:FAR                  ; mouse: pointer y
        EXTRN   _Save_Back_Page_Under_Cursor:FAR                  ; mouse: save the back page under the cursor at (x, y)
        EXTRN   _Copy_Back_Page_Under_Cursor:FAR                  ; mouse: make the back page's saved background the shown page's
        EXTRN   _Restore_Back_Page_Under_Cursor:FAR                  ; mouse: put the saved background on the back page
        EXTRN   _Draw_Cursor_Back_Page:FAR                  ; mouse: draw the cursor on the back page at (x, y)

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC USE16 'DATA'
        EXTRN   _shown_page:WORD                    ; screen page shown, 0 or 1
        PUBLIC  _transition_dgroup, _transition_plane_masks
_transition_dgroup dw      0                               ; DS (DGROUP) saved by Begin_Screen_Transition for End_Screen_Transition
_transition_plane_masks db      1, 2, 4, 8                      ; map mask bit of each plane, SC_MAP_PLANE0 to 3
_DATA   ENDS

TRANSIT_TEXT SEGMENT WORD PUBLIC USE16 'CODE'
        ASSUME  CS:TRANSIT_TEXT, DS:DGROUP
        PUBLIC  _Dissolve_To_Back_Page, _Unused_Dissolve_To_Back_4_Steps, _Left_To_Right_Wipe_To_Back_Page, _VGA_Interlaced_Slide_Shift, _VGA_Interlaced_Slide_Fill
        PUBLIC  _VGA_Banded_Slide_Shift, _VGA_Banded_Slide_Fill, _Unused_Middle_Out_Wipe_To_Back, _VGA_Copy_Back_Page_Line, _Begin_Screen_Transition
        PUBLIC  _End_Screen_Transition, _Scroll_Screen_Left_Step, _Scroll_Screen_Right_Step, _Copy_Stored_Screen_Shifted

; The dissolve's plane table (Dissolve_To_Back_Page, Unused_Dissolve_To_Back_4_Steps): 256 plane numbers, 0 to 3. A spot's entries
; 64 apart are four different planes, so the dissolve's four passes copy all four at each spot.
L117DE LABEL BYTE
        db      2, 2, 2, 1, 1, 3, 0, 3
        db      3, 2, 0, 1, 3, 3, 1, 3
        db      3, 0, 3, 1, 2, 3, 0, 2
        db      1, 1, 2, 2, 1, 1, 3, 3
        db      2, 3, 3, 0, 2, 3, 0, 2
        db      0, 3, 2, 0, 2, 0, 0, 3
        db      1, 0, 1, 1, 1, 3, 3, 1
        db      1, 0, 0, 2, 1, 1, 2, 1
        db      0, 0, 0, 3, 3, 1, 1, 2
        db      2, 1, 2, 2, 0, 2, 3, 1
        db      2, 2, 2, 0, 0, 0, 1, 1
        db      0, 2, 0, 3, 2, 2, 1, 0
        db      3, 1, 2, 3, 0, 0, 1, 0
        db      2, 2, 3, 2, 1, 1, 2, 2
        db      0, 3, 0, 0, 2, 0, 0, 3
        db      3, 1, 2, 1, 0, 0, 1, 3
        db      1, 1, 1, 0, 0, 2, 3, 1
        db      0, 3, 3, 0, 1, 0, 0, 0
        db      1, 3, 1, 3, 3, 2, 2, 3
        db      2, 0, 1, 1, 0, 3, 0, 2
        db      0, 2, 1, 1, 3, 1, 2, 1
        db      3, 1, 0, 1, 3, 3, 1, 1
        db      3, 2, 3, 2, 3, 1, 1, 2
        db      0, 2, 3, 3, 2, 2, 0, 2
        db      3, 3, 3, 2, 2, 0, 2, 0
        db      1, 0, 1, 3, 2, 1, 2, 2
        db      0, 1, 0, 2, 1, 1, 3, 0
        db      3, 3, 3, 0, 3, 0, 2, 1
        db      1, 0, 0, 2, 1, 2, 3, 3
        db      1, 0, 1, 3, 0, 2, 3, 0
        db      2, 1, 2, 3, 0, 2, 2, 0
        db      2, 3, 1, 0, 3, 3, 3, 0
; The dissolve's row order: the rows 0 to 49 of the top quarter, shuffled
L118DE LABEL BYTE
        db      0, 3, 1Eh, 12h, 1Ch, 16h, 1Dh, 0Ch
        db      22h, 2Fh, 1Fh, 20h, 7, 31h, 2Eh, 0Eh
        db      26h, 2Bh, 23h, 28h, 0Bh, 9, 24h, 4
        db      21h, 1Ah, 27h, 0Fh, 5, 15h, 2, 10h
        db      19h, 0Ah, 30h, 0Dh, 18h, 25h, 11h, 13h
        db      2Ch, 6, 8, 14h, 1, 17h, 29h, 1Bh
        db      2Dh, 2Ah
; The dissolve's column order: the byte pairs 0 to 39 of a row, shuffled (and 4 unused bytes)
L11910 LABEL BYTE
        db      2, 9, 1Eh, 26h, 0Dh, 1Bh, 1Fh, 1
        db      13h, 8, 18h, 24h, 25h, 1Ah, 0, 0Bh
        db      17h, 20h, 16h, 0Ch, 10h, 14h, 1Dh, 12h
        db      1Ch, 7, 0Ah, 23h, 0Eh, 19h, 5, 21h
        db      0Fh, 15h, 4, 11h, 6, 3, 27h, 22h
        db      0, 0, 0, 0

; The routines' state, words in the code segment
L1193C LABEL BYTE                               ; dissolve: pass, 4 down to 1
        db      0, 0
L1193E LABEL BYTE                               ; dissolve: column shift, 39 down to 0
        db      0, 0
L11940 LABEL BYTE                               ; dissolve: 64 * (pass - 1), the pass's part of L117DE
        db      0, 0
L11942 LABEL BYTE                               ; dissolve: index into the row order, 49 down to 0
        db      0, 0
L11944 LABEL BYTE                               ; column wipes: byte column being copied
        db      0, 0
L11946 LABEL BYTE                               ; map mask bit of the plane being copied
        db      0, 0
L11948 LABEL BYTE                               ; number (0-3) of the plane being copied
        db      0, 0
L1194A LABEL BYTE                               ; slides: 2 * step, the incoming edge's byte offset
        db      0, 0
L1194C LABEL BYTE                               ; banded slide: row pairs in the band
        db      0, 0
L1194E LABEL BYTE                               ; banded slide: the band's start offset (and 2 unused bytes)
        db      0, 0, 0, 0
L11952 LABEL BYTE                               ; line: x step per pixel, 8.8 fixed point
        db      0, 0
L11954 LABEL BYTE                               ; line: y step per pixel, 8.8 fixed point
        db      0, 0
L11956 LABEL BYTE                               ; line: segment step to the next row, +5 or -5
        db      0, 0
L11958 LABEL BYTE                               ; line: pixels left to copy
        db      0, 0
L1195A LABEL BYTE                               ; segment of the shown page
        db      0, 0
L1195C LABEL BYTE                               ; segment of the back page
        db      0, 0
L1195E LABEL BYTE                               ; line: number (0-3) of the plane being copied
        db      0, 0
L11960 LABEL BYTE                               ; shifted copy: y * VGA_ROW_BYTES
        db      0, 0
L11962 LABEL BYTE                               ; shifted copy: destination offset for the next plane
        db      0, 0

; Stack slots of Dissolve_To_Back_Page and Unused_Dissolve_To_Back_4_Steps (far call: [bp+2] return offset, [bp+4] return segment).
; Both set them to a 320x50 rectangle and never read them.
dz_x0           EQU     <word ptr [bp-0Ch]>     ; 0
dz_y0           EQU     <word ptr [bp-0Eh]>     ; 0
dz_x1           EQU     <word ptr [bp-10h]>     ; 319
dz_y1           EQU     <word ptr [bp-12h]>     ; 49

; void far Dissolve_To_Back_Page(void)
;
; Dissolves the back page onto the shown page, pixel by pixel in a scattered order. The screen
; is taken as four quarters of 50 rows, one above another; each step copies one pixel, in the
; same plane and byte, to the same spot of all four quarters (rows r, r+100, r+50, r+150).
; There are four passes; in each, for every row r of the quarter and every pair of bytes of the
; row, in the shuffled orders of L118DE and L11910, it copies one plane of each of the pair's
; two bytes, the plane taken from L117DE, which gives each byte a different plane in each pass.
; Holds off the mouse handler's cursor redraw meanwhile, and ends by showing the result with
; the cursor through a page flip (Begin_Screen_Transition, End_Screen_Transition).
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and
; DX, and what End_Screen_Transition's mouse routines change; saves ES, DS, SI and DI. Leaves the map mask
; and read map at one plane.
_Dissolve_To_Back_Page PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 12h
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _Begin_Screen_Transition
        mov     dz_x0, 0
        mov     dz_x1, 13Fh
        mov     dz_y0, 0
        mov     dz_y1, 31h

        ; Shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; Copy from the back page (DS) to the shown page (ES), in four passes
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     word ptr cs:L1193C, 4
        mov     ax, word ptr cs:L1195C
        mov     ds, ax

        ; Each pass starts 64 entries further on in the plane table
L119BA:
        mov     ax, word ptr cs:L1193C
        dec     ax
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        mov     word ptr cs:L11940, ax
        mov     word ptr cs:L1193E, VGA_ROW_BYTES / 2 - 1
L119D6:
        mov     word ptr cs:L11942, VGA_SCREEN_ROWS / 4 - 1

        ; Row r = L118DE[i]; its offset r * VGA_ROW_BYTES, as r * 5 * 16
L119DD:
        mov     bx, word ptr cs:L11942
        mov     bl, byte ptr cs:L118DE[bx]
        xor     bh, bh
        mov     cx, bx
        mov     dx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, bx

        ; Byte pair c = L11910[(r + shift) mod 40]
        add     cx, word ptr cs:L1193E
        cmp     cx, VGA_ROW_BYTES / 2
        js      short L11A12
        sub     cx, VGA_ROW_BYTES / 2
        cmp     cx, VGA_ROW_BYTES / 2
        js      short L11A12
        sub     cx, VGA_ROW_BYTES / 2
L11A12:
        mov     bx, cx
        mov     bl, byte ptr cs:L11910[bx]
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        add     ax, bx
        mov     si, ax
        mov     di, ax

        ; The first byte's plane: L117DE[(c + r + 64 * (pass - 1)) mod 256]
        add     cx, dx
        add     cx, word ptr cs:L11940
        xor     ch, ch
        mov     bx, cx
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl

        ; Read that plane...
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, ah
        out     dx, al

        ; ...and write it: map mask bit 1 shl plane (CH is 0, so LOOP counts CL)
        mov     cl, ah
        mov     ah, SC_MAP_PLANE0
        cmp     cl, 0
        je      short L11A4E
L11A4A:
        shl     ah, 1
        loop    short L11A4A
L11A4E:
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, ah
        out     dx, al

        ; Copy the pixel in rows r, r+100, r+50 and r+150
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb
        sub     si, VGA_ROW_BYTES * 50 + 1
        sub     di, VGA_ROW_BYTES * 50 + 1
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb

        ; Back to row r, the pair's second byte, with the next plane table entry
        sub     si, VGA_ROW_BYTES * 150
        sub     di, VGA_ROW_BYTES * 150
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl

        ; Read that plane...
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, ah
        out     dx, al

        ; ...and write it
        mov     cl, ah
        mov     ah, SC_MAP_PLANE0
        cmp     cl, 0
        je      short L11A9A
L11A96:
        shl     ah, 1
        loop    short L11A96
L11A9A:
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, ah
        out     dx, al

        ; Copy the pixel in rows r, r+100, r+50 and r+150
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb
        sub     si, VGA_ROW_BYTES * 50 + 1
        sub     di, VGA_ROW_BYTES * 50 + 1
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb

        ; Next row, next column shift, next pass
        dec     word ptr cs:L11942
        js      short L11ACA
        jmp     near ptr L119DD
L11ACA:
        dec     word ptr cs:L1193E
        js      short L11AD4
        jmp     near ptr L119D6
L11AD4:
        dec     word ptr cs:L1193C
        je      short L11ADE
        jmp     near ptr L119BA

        ; Show the result with the mouse cursor
L11ADE:
        call    far ptr _End_Screen_Transition
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Dissolve_To_Back_Page ENDP

; void far Unused_Dissolve_To_Back_4_Steps(void)
;
; Dissolves the back page onto the shown page in four visible steps: Dissolve_To_Back_Page's dissolve, with a
; pause of about 3 timer ticks (Mark_Time, Wait_Ticks_After_Mark) between its four passes. Has
; no caller. The timer routines run with DS still at the back page, so the mark goes to video
; memory at DS:timer_mark_lo rather than to DGROUP, in the plane last selected for both reading
; and writing; both use the same place, so the pause works.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and
; DX, and what End_Screen_Transition's mouse routines change; saves ES, DS, SI and DI. Leaves the map mask
; and read map at one plane.
_Unused_Dissolve_To_Back_4_Steps PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 12h
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _Begin_Screen_Transition
        mov     dz_x0, 0
        mov     dz_x1, 13Fh
        mov     dz_y0, 0
        mov     dz_y1, 31h

        ; Shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; Copy from the back page (DS) to the shown page (ES), in four passes
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     word ptr cs:L1193C, 4
        mov     ax, word ptr cs:L1195C
        mov     ds, ax

        ; Each pass starts 64 entries further on in the plane table
L11B41:
        mov     ax, word ptr cs:L1193C
        dec     ax
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        mov     word ptr cs:L11940, ax
        mov     word ptr cs:L1193E, VGA_ROW_BYTES / 2 - 1
L11B5D:
        mov     word ptr cs:L11942, VGA_SCREEN_ROWS / 4 - 1

        ; Row r = L118DE[i]; its offset r * VGA_ROW_BYTES, as r * 5 * 16
L11B64:
        mov     bx, word ptr cs:L11942
        mov     bl, byte ptr cs:L118DE[bx]
        xor     bh, bh
        mov     cx, bx
        mov     dx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, bx

        ; Byte pair c = L11910[(r + shift) mod 40]
        add     cx, word ptr cs:L1193E
        cmp     cx, VGA_ROW_BYTES / 2
        js      short L11B99
        sub     cx, VGA_ROW_BYTES / 2
        cmp     cx, VGA_ROW_BYTES / 2
        js      short L11B99
        sub     cx, VGA_ROW_BYTES / 2
L11B99:
        mov     bx, cx
        mov     bl, byte ptr cs:L11910[bx]
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        add     ax, bx
        mov     si, ax
        mov     di, ax

        ; The first byte's plane: L117DE[(c + r + 64 * (pass - 1)) mod 256]
        add     cx, dx
        add     cx, word ptr cs:L11940
        xor     ch, ch
        mov     bx, cx
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl

        ; Read that plane...
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, ah
        out     dx, al

        ; ...and write it: map mask bit 1 shl plane (CH is 0, so LOOP counts CL)
        mov     cl, ah
        mov     ah, SC_MAP_PLANE0
        cmp     cl, 0
        je      short L11BD5
L11BD1:
        shl     ah, 1
        loop    short L11BD1
L11BD5:
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, ah
        out     dx, al

        ; Copy the pixel in rows r, r+100, r+50 and r+150
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb
        sub     si, VGA_ROW_BYTES * 50 + 1
        sub     di, VGA_ROW_BYTES * 50 + 1
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb

        ; Back to row r, the pair's second byte, with the next plane table entry
        sub     si, VGA_ROW_BYTES * 150
        sub     di, VGA_ROW_BYTES * 150
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl

        ; Read that plane...
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, ah
        out     dx, al

        ; ...and write it
        mov     cl, ah
        mov     ah, SC_MAP_PLANE0
        cmp     cl, 0
        je      short L11C21
L11C1D:
        shl     ah, 1
        loop    short L11C1D
L11C21:
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, ah
        out     dx, al

        ; Copy the pixel in rows r, r+100, r+50 and r+150
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb
        sub     si, VGA_ROW_BYTES * 50 + 1
        sub     di, VGA_ROW_BYTES * 50 + 1
        movsb
        add     si, VGA_ROW_BYTES * 100 - 1
        add     di, VGA_ROW_BYTES * 100 - 1
        movsb

        ; Next row, next column shift
        dec     word ptr cs:L11942
        js      short L11C51
        jmp     near ptr L11B64
L11C51:
        dec     word ptr cs:L1193E
        js      short L11C5B
        jmp     near ptr L11B5D

        ; Next pass, after a pause of 3 ticks from now
L11C5B:
        dec     word ptr cs:L1193C
        je      short L11C86
        push    ax
        push    bx
        push    cx
        push    dx
        push    ds
        push    es
        push    si
        push    di
        call    _Mark_Time
        mov     ax, 3                           ; ticks
        push    ax
        call    _Wait_Ticks_After_Mark
        add     sp, 2
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        jmp     near ptr L11B41

        ; Show the result with the mouse cursor
L11C86:
        call    far ptr _End_Screen_Transition
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Unused_Dissolve_To_Back_4_Steps ENDP

; void far Left_To_Right_Wipe_To_Back_Page(void)
;
; Wipes the back page onto the shown page from left to right, one pixel column at a time: for
; each byte column 0 to 79, each of its four planes (pixels 4c to 4c+3) down all 200 rows, with
; a busy wait of 1000 LOOPs after each pixel column, so the speed depends on the CPU. Holds off
; the mouse handler's cursor redraw meanwhile, and ends by showing the result with the cursor
; through a page flip (Begin_Screen_Transition, End_Screen_Transition).
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and
; DX, and what End_Screen_Transition's mouse routines change; saves ES, DS, SI and DI. Leaves the map mask
; and read map at plane 3. The word at [bp-2] is reserved but never used.
_Left_To_Right_Wipe_To_Back_Page PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _Begin_Screen_Transition

        ; Shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; Copy from the back page (DS) to the shown page (ES), from byte column 0
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11944, 0

        ; Each byte column from plane 0
L11CD5:
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0
L11CE3:
        mov     ax, word ptr cs:L11944
        mov     si, ax
        mov     di, ax

        ; Read the plane...
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Copy the pixel column down the screen
        mov     cx, VGA_SCREEN_ROWS
L11D06:
        movsb
        add     si, VGA_ROW_BYTES - 1
        add     di, VGA_ROW_BYTES - 1
        loop    short L11D06

        ; Busy wait
        mov     cx, 1000
L11D12:
        nop
        loop    short L11D12

        ; Next plane, until the mask bit passes plane 3; then the next byte column
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11CE3
        inc     word ptr cs:L11944
        mov     ax, word ptr cs:L11944
        cmp     ax, VGA_ROW_BYTES
        jne     short L11CD5

        ; Show the result with the mouse cursor
        call    far ptr _End_Screen_Transition
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Left_To_Right_Wipe_To_Back_Page ENDP

; void far VGA_Interlaced_Slide_Shift(void)
;
; One step of the interlaced slide (Unused_Interlaced_Slide_To_Back): on the shown page, moves the odd rows 8 pixels
; (2 bytes per plane) left and the even rows 8 pixels right, in place. The two bytes each row
; leaves at its trailing edge stay as they were, for VGA_Interlaced_Slide_Fill to fill. Does not hold off the
; mouse handler's cursor redraw.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, CX and DX;
; saves ES, DS, SI and DI. Leaves the map mask and read map at plane 3. The words at [bp-2] and
; [bp-4] are reserved but never used.
_VGA_Interlaced_Slide_Shift PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds

        ; DS = ES = shown page
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax
        mov     es, ax

        ; From plane 0
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0

        ; Read the plane...
L11D6C:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Odd rows: bytes 2 to 79 to bytes 0 to 77, from row 1 on, every other row
        mov     dx, VGA_SCREEN_ROWS / 2
        mov     si, VGA_ROW_BYTES + 2
        mov     di, VGA_ROW_BYTES
L11D8D:
        mov     cx, VGA_ROW_BYTES / 2 - 1       ; words
        rep movsw
        add     si, VGA_ROW_BYTES + 2
        add     di, VGA_ROW_BYTES + 2
        dec     dx
        jne     short L11D8D

        ; Even rows: bytes 0 to 77 to bytes 2 to 79, a word at a time from the right end
        ; so as not to overwrite what is still to move
        mov     dx, VGA_SCREEN_ROWS / 2
        mov     si, VGA_ROW_BYTES - 4
        mov     di, VGA_ROW_BYTES - 2
L11DA4:
        mov     cx, VGA_ROW_BYTES / 2 - 1       ; words
L11DA7:
        movsw
        sub     si, 4
        sub     di, 4
        loop    short L11DA7
        add     si, 3 * VGA_ROW_BYTES - 2
        add     di, 3 * VGA_ROW_BYTES - 2
        dec     dx
        jne     short L11DA4

        ; Next plane, until the mask bit passes plane 3
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11D6C
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Interlaced_Slide_Shift ENDP

; Stack slots of VGA_Interlaced_Slide_Fill (far call: [bp+2] return offset, [bp+4] return segment)
ie_step         EQU     <word ptr [bp+6]>       ; step of the slide, 0 to 39; doubled in place

; void far VGA_Interlaced_Slide_Fill(int step)
;
; Fills the edges VGA_Interlaced_Slide_Shift left behind at step ([bp+6]) of the interlaced slide, so that the
; back page slides onto the shown page: the even rows' left 2 bytes (per plane) from the back
; page's bytes 78 - 2*step and on, the odd rows' right 2 bytes from its bytes 2*step and on, of
; the same row. After steps 0 to 39 the shown page holds the whole back page. Does not hold
; off the mouse handler's cursor redraw.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS,
; SI and DI. Leaves the map mask and read map at plane 3. The words at [bp-2] and [bp-4] are
; reserved but never used.
_VGA_Interlaced_Slide_Fill PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds

        ; Step in bytes: 2 per step
        shl     ie_step, 1
        mov     ax, ie_step
        mov     word ptr cs:L1194A, ax

        ; Shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; Copy from the back page (DS) to the shown page (ES), from plane 0
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0

        ; Read the plane...
L11E23:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Even rows: bytes 0-1 from the back page's bytes 78 - 2*step
        mov     di, 0
        mov     si, VGA_ROW_BYTES - 2
        sub     si, word ptr cs:L1194A
        mov     cx, VGA_SCREEN_ROWS / 2
L11E49:
        movsw
        add     si, 2 * VGA_ROW_BYTES - 2
        add     di, 2 * VGA_ROW_BYTES - 2
        loop    short L11E49

        ; Odd rows: bytes 78-79 from the back page's bytes 2*step
        mov     di, 2 * VGA_ROW_BYTES - 2       ; row 1, byte 78
        mov     si, VGA_ROW_BYTES               ; row 1, byte 0
        add     si, word ptr cs:L1194A
        mov     cx, VGA_SCREEN_ROWS / 2
L11E62:
        movsw
        add     si, 2 * VGA_ROW_BYTES - 2
        add     di, 2 * VGA_ROW_BYTES - 2
        loop    short L11E62

        ; Next plane, until the mask bit passes plane 3
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11E23
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Interlaced_Slide_Fill ENDP

; Stack slots of VGA_Banded_Slide_Shift (far call: [bp+2] return offset, [bp+4] return segment)
ib_start        EQU     <word ptr [bp+6]>       ; offset of the band's first (even) row
ib_pairs        EQU     <word ptr [bp+8]>       ; row pairs in the band

; void far VGA_Banded_Slide_Shift(int start, int pairs)
;
; VGA_Interlaced_Slide_Shift for a band of the shown page: moves the odd rows 8 pixels left and the even rows 8
; pixels right, in place, for pairs ([bp+8]) row pairs from the even row at offset start
; ([bp+6], a multiple of 2 * VGA_ROW_BYTES). One step of the banded slide (Unused_Banded_Slide_To_Back_Page), with
; VGA_Banded_Slide_Fill. Does not hold off the mouse handler's cursor redraw.
;
; Returns nothing. Assumes the direction flag clear and pairs at least 1. Changes AX, CX and
; DX; saves ES, DS, SI and DI. Leaves the map mask and read map at plane 3. The words from
; [bp-2] to [bp-8] are reserved but never used.
_VGA_Banded_Slide_Shift PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 8
        push    es
        push    di
        push    si
        push    ds
        mov     ax, ib_start
        mov     word ptr cs:L1194E, ax
        mov     ax, ib_pairs
        mov     word ptr cs:L1194C, ax

        ; DS = ES = shown page
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax
        mov     es, ax

        ; From plane 0
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0

        ; Read the plane...
L11EBF:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Odd rows of the band: bytes 2 to 79 to bytes 0 to 77
        mov     dx, word ptr cs:L1194C
        mov     si, word ptr cs:L1194E
        mov     di, si
        add     si, VGA_ROW_BYTES + 2
        add     di, VGA_ROW_BYTES
L11EE9:
        mov     cx, VGA_ROW_BYTES / 2 - 1       ; words
        rep movsw
        add     si, VGA_ROW_BYTES + 2
        add     di, VGA_ROW_BYTES + 2
        dec     dx
        jne     short L11EE9

        ; Even rows of the band: bytes 0 to 77 to bytes 2 to 79, from the right end
        mov     dx, word ptr cs:L1194C
        mov     si, word ptr cs:L1194E
        mov     di, si
        add     si, VGA_ROW_BYTES - 4
        add     di, VGA_ROW_BYTES - 2
L11F09:
        mov     cx, VGA_ROW_BYTES / 2 - 1       ; words
L11F0C:
        movsw
        sub     si, 4
        sub     di, 4
        loop    short L11F0C
        add     si, 3 * VGA_ROW_BYTES - 2
        add     di, 3 * VGA_ROW_BYTES - 2
        dec     dx
        jne     short L11F09

        ; Next plane, until the mask bit passes plane 3
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11EBF
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Banded_Slide_Shift ENDP

; Stack slots of VGA_Banded_Slide_Fill (far call: [bp+2] return offset, [bp+4] return segment)
be_step         EQU     <word ptr [bp+6]>       ; step of the band's first row pair; doubled in place
be_start        EQU     <word ptr [bp+8]>       ; offset of the band's first (even) row
be_pairs        EQU     <word ptr [bp+0Ah]>     ; row pairs in the band

; void far VGA_Banded_Slide_Fill(int step, int start, int pairs)
;
; VGA_Interlaced_Slide_Fill for VGA_Banded_Slide_Shift's band of pairs ([bp+0Ah]) row pairs from offset start ([bp+8]):
; fills the edges from the back page, with the band's first row pair at step ([bp+6]) and each
; later pair one step behind the one above it, so the slide's front is slanted. Row pair k's
; even row takes its left 2 bytes from the back page's bytes 78 - 2*(step - k), its odd row
; its right 2 bytes from bytes 2*(step - k). Does not hold off the mouse handler's cursor
; redraw.
;
; Returns nothing. Assumes the direction flag clear and pairs at least 1. Changes AX, BX, CX
; and DX; saves ES, DS, SI and DI. Leaves the map mask and read map at plane 3. The words at
; [bp-2] and [bp-4] are reserved but never used.
_VGA_Banded_Slide_Fill PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds

        ; The band, and the step in bytes: 2 per step
        shl     be_step, 1
        mov     ax, be_start
        mov     word ptr cs:L1194E, ax
        mov     ax, be_pairs
        mov     word ptr cs:L1194C, ax
        mov     ax, be_step
        mov     word ptr cs:L1194A, ax

        ; Shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; Copy from the back page (DS) to the shown page (ES), from plane 0
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0

        ; Read the plane...
L11F96:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Even rows: bytes 0-1 from bytes 78 - 2*step, 2 further right each pair down
        mov     di, word ptr cs:L1194E
        mov     si, di
        add     si, VGA_ROW_BYTES - 2
        sub     si, word ptr cs:L1194A
        mov     cx, word ptr cs:L1194C
L11FC2:
        movsw
        add     si, 2 * VGA_ROW_BYTES - 2
        add     di, 2 * VGA_ROW_BYTES - 2
        add     si, 2
        loop    short L11FC2

        ; Odd rows: bytes 78-79 from bytes 2*step, 2 further left each pair down
        mov     di, word ptr cs:L1194E
        mov     si, di
        add     di, 2 * VGA_ROW_BYTES - 2       ; odd row, byte 78
        add     si, VGA_ROW_BYTES               ; odd row, byte 0
        add     si, word ptr cs:L1194A
        mov     cx, word ptr cs:L1194C
L11FE8:
        movsw
        add     si, 2 * VGA_ROW_BYTES - 2
        add     di, 2 * VGA_ROW_BYTES - 2
        sub     si, 2
        loop    short L11FE8

        ; Next plane, until the mask bit passes plane 3
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11F96
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Banded_Slide_Fill ENDP

; void far Unused_Middle_Out_Wipe_To_Back(void)
;
; Wipes the back page onto the shown page from the middle outward, one pixel column at a time
; on each side: byte columns 40 to 79 on the right and, with each, its mirror 39 to 0 on the
; left, each plane (pixel) of the pair in turn down all 200 rows, with a busy wait of 2000
; LOOPs after each, so the speed depends on the CPU. Holds off the mouse handler's cursor
; redraw meanwhile, and ends by showing the result with the cursor through a page flip
; (Begin_Screen_Transition, End_Screen_Transition). Has no caller.
;
; Takes no arguments, returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and
; DX, and what End_Screen_Transition's mouse routines change; saves ES, DS, SI and DI. Leaves the map mask
; and read map at plane 3. The word at [bp-2] is reserved but never used.
_Unused_Middle_Out_Wipe_To_Back PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _Begin_Screen_Transition

        ; Shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; Copy from the back page (DS) to the shown page (ES), from the middle byte column
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11944, VGA_ROW_BYTES / 2

        ; Each byte column from plane 0
L12052:
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0
L12060:
        mov     ax, word ptr cs:L11944
        mov     si, ax
        mov     di, ax

        ; Read the plane...
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Copy the right half's pixel column down the screen
        push    si
        push    di
        mov     cx, VGA_SCREEN_ROWS
L12085:
        movsb
        add     si, VGA_ROW_BYTES - 1
        add     di, VGA_ROW_BYTES - 1
        loop    short L12085

        ; The mirror byte column, 79 - column (popped crosswise, but SI and DI were equal)
        pop     si
        pop     di
        mov     bx, si
        sub     bx, VGA_ROW_BYTES / 2
        mov     ax, VGA_ROW_BYTES / 2 - 1
        sub     ax, bx
        mov     si, ax
        mov     bx, di
        sub     bx, VGA_ROW_BYTES / 2
        mov     ax, VGA_ROW_BYTES / 2 - 1
        sub     ax, bx
        mov     di, ax

        ; Copy the left half's pixel column down the screen
        mov     cx, VGA_SCREEN_ROWS
L120AB:
        movsb
        add     si, VGA_ROW_BYTES - 1
        add     di, VGA_ROW_BYTES - 1
        loop    short L120AB

        ; Busy wait
        mov     cx, 2000
L120B7:
        nop
        loop    short L120B7

        ; Next plane, until the mask bit passes plane 3; then the next byte column
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L12060
        inc     word ptr cs:L11944
        mov     ax, word ptr cs:L11944
        cmp     ax, VGA_ROW_BYTES
        je      short L120DD
        jmp     near ptr L12052

        ; Show the result with the mouse cursor
L120DD:
        call    far ptr _End_Screen_Transition
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Unused_Middle_Out_Wipe_To_Back ENDP

; Stack slots of VGA_Copy_Back_Page_Line (far call: [bp+2] return offset, [bp+4] return segment)
ln_x1           EQU     <word ptr [bp+6]>       ; one end: x
ln_y1           EQU     <word ptr [bp+8]>       ; one end: y
ln_x2           EQU     <word ptr [bp+0Ah]>     ; the other end: x
ln_y2           EQU     <word ptr [bp+0Ch]>     ; the other end: y
ln_dense        EQU     <word ptr [bp+0Eh]>     ; nonzero: half steps, twice the pixels

; void far VGA_Copy_Back_Page_Line(int x1, int y1, int x2, int y2, int dense)
;
; Copies the pixels of the line from (x1, y1) to (x2, y2) ([bp+6] to [bp+0Ch]) from the back
; page to the shown page; the wipes of Unused_Blinds_Wipe_To_Back_Page and Unused_Squares_Wipe_To_Back_Page are made of such lines. Swaps
; the ends (in the argument slots) so that x grows, then steps along the longer axis one pixel
; at a time and along the other by a fraction, both in 8.8 fixed point starting at one half.
; With dense ([bp+0Eh]) nonzero it takes twice as many half steps, so no pixel is skipped by
; rounding. Copies a pixel by moving its byte through its plane, one row being 5 paragraphs
; of segment. Does not hold off the mouse handler's cursor redraw.
;
; Returns nothing. Changes AX, BX, CX and DX; saves ES, DS, SI and DI. Leaves the map mask and
; read map at the last pixel's plane. The word at [bp-2] is reserved but never used.
_VGA_Copy_Back_Page_Line PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di

        ; Shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; Swap the ends if x2 < x1
        mov     ax, ln_x2
        cmp     ax, ln_x1
        jns     short L12133
        mov     si, ax
        mov     ax, ln_x1
        mov     ln_x2, ax
        mov     ln_x1, si
        mov     si, ln_y2
        mov     ax, ln_y1
        mov     ln_y2, ax
        mov     ln_y1, si

        ; CX = dx = x2 - x1, DX = |dy|; a y step moves a row down, or up if dy < 0
L12133:
        mov     ax, ln_x1
        mov     bx, ln_y1
        mov     cx, ln_x2
        mov     dx, ln_y2
        sub     cx, ax
        sub     dx, bx
        mov     word ptr cs:L11956, VGA_ROW_BYTES / 16
        jns     short L12155
        neg     dx
        mov     word ptr cs:L11956, -(VGA_ROW_BYTES / 16)

        ; Steep (dx < |dy|): |dy| + 1 pixels, a row each, x step dx * 256 / |dy|
L12155:
        cmp     cx, dx
        jns     short L1217E
        inc     dx
        mov     word ptr cs:L11958, dx
        mov     word ptr cs:L11954, 100h
        dec     dx
        je      short L1219C
        mov     bx, dx
        mov     ah, cl
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr cs:L11952, ax
        jmp     short L1219C
        db      90h                             ; TASM's pad after a short forward jump

        ; Shallow: dx + 1 pixels, a column each, y step |dy| * 256 / dx (none if a point)
L1217E:
        inc     cx
        mov     word ptr cs:L11958, cx
        dec     cx
        je      short L1219C
        mov     word ptr cs:L11952, 100h
        mov     ah, dl
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr cs:L11954, ax

        ; Dense: twice the pixels at half the steps
L1219C:
        cmp     ln_dense, 0
        je      short L121C0
        mov     ax, word ptr cs:L11958
        shl     ax, 1
        mov     word ptr cs:L11958, ax
        mov     ax, word ptr cs:L11952
        shr     ax, 1
        mov     word ptr cs:L11952, ax
        mov     ax, word ptr cs:L11954
        shr     ax, 1
        mov     word ptr cs:L11954, ax

        ; ES and DS at row y1 of the shown and back pages: y1 * 5 paragraphs on
L121C0:
        mov     bx, ln_y1
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        mov     bx, ax
        mov     cx, ln_x1
        add     ax, word ptr cs:L1195A
        mov     es, ax
        add     bx, word ptr cs:L1195C
        mov     ds, bx

        ; Byte x1 / 4, plane x1 mod 4 and its map mask bit
        mov     ax, cx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        mov     ax, 1
        and     cx, 3
        mov     word ptr cs:L1195E, cx
        je      short L121F5
        shl     ax, cl
L121F5:
        xor     ah, ah
        mov     word ptr cs:L11946, ax

        ; Both fractions start at one half
        mov     bx, 80h                         ; x fraction
        mov     cx, 80h                         ; y fraction

        ; Write the plane...
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; ...and read it
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L1195E
        out     dx, al
        mov     si, di
        jmp     short L1227D
        db      90h                             ; TASM's pad after a short forward jump

        ; x step: on a whole pixel, the next plane, or plane 0 of the next byte
L1221E:
        add     bx, word ptr cs:L11952
        cmp     bh, 0
        je      short L1225F
        xor     bh, bh
        inc     byte ptr cs:L1195E
        mov     al, byte ptr cs:L11946
        shl     al, 1
        cmp     al, 9                           ; past plane 3's bit?
        js      short L12243
        mov     byte ptr cs:L1195E, 0
        mov     al, SC_MAP_PLANE0
        inc     di
        inc     si
L12243:
        mov     byte ptr cs:L11946, al

        ; Write the plane...
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; ...and read it
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L1195E
        out     dx, al

        ; y step: on a whole pixel, both segments a row on
L1225F:
        add     cx, word ptr cs:L11954
        cmp     ch, 0
        je      short L1227D
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr cs:L11956
        mov     es, dx
        mov     dx, ds
        add     dx, word ptr cs:L11956
        mov     ds, dx

        ; Copy the pixel, until the count runs out
L1227D:
        movsb
        dec     si
        dec     di
        dec     word ptr cs:L11958
        je      short L12289
        jmp     short L1221E
L12289:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_VGA_Copy_Back_Page_Line ENDP

; void far Begin_Screen_Transition(void)
;
; Begins a transition: saves DS (DGROUP) in transition_dgroup for End_Screen_Transition, which may be called with DS
; elsewhere, and holds off the mouse handler's cursor redraw (Hold_Cursor_Drawing), which would change the
; VGA's registers in mid-copy.
;
; Takes no arguments, returns nothing. Must be called with DS = DGROUP. Changes AX; saves DS.
_Begin_Screen_Transition PROC FAR
        push    ds
        mov     ax, ds
        mov     word ptr _transition_dgroup, ax
        call    _Hold_Cursor_Drawing
        pop     ds
        ret
_Begin_Screen_Transition ENDP

; void far End_Screen_Transition(void)
;
; Ends a transition begun with Begin_Screen_Transition, once the shown page holds the back page's picture:
; draws the mouse cursor on the back page at the pointer, flips the pages so that it is shown
; (Flip_Screen_Pages), rubs the old cursor off the page now at the back, makes the background saved
; under the new cursor the shown page's, and restores the handler's cursor redraw.
;
; Takes no arguments, returns nothing. DS may be anything on entry. Changes AX, BX, CX and DX,
; and what the mouse routines change; saves DS.
_End_Screen_Transition PROC FAR
        push    ds

        ; DS = the DGROUP that Begin_Screen_Transition saved
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _transition_dgroup
        mov     ds, ax

        ; At the pointer (x, y): pick the cursor shape, save the back page under it, draw it there
        call    _Get_Pointer_Y
        push    ax                              ; y
        call    _Get_Pointer_X
        push    ax                              ; x
        call    _Set_Cursor_For_Point
        call    _Save_Back_Page_Under_Cursor
        call    _Draw_Cursor_Back_Page
        add     sp, 4

        ; Show the back page; rub the old cursor off the page now at the back
        call    _Flip_Screen_Pages
        call    _Restore_Back_Page_Under_Cursor

        ; The new cursor's saved background now belongs to the shown page
        call    _Copy_Back_Page_Under_Cursor
        call    _Resume_Cursor_Drawing
        pop     ds
        ret
_End_Screen_Transition ENDP

; Stack slots of Scroll_Screen_Left_Step (far call: [bp+2] return offset, [bp+4] return segment)
sl_step         EQU     <word ptr [bp+6]>       ; step of the scroll, 0 to 39; doubled in place

; void far Scroll_Screen_Left_Step(int step)
;
; One step of the scroll to the left (Unused_Scroll_Left_To_Back_Page): moves the shown page 8 pixels (2 bytes per
; plane) left, in place, and puts the back page's bytes 2*step and 2*step+1 (per plane) of each
; row at its right edge, so that after steps 0 to 39 the back page has scrolled in from the
; right. It starts one row down: row 0 is never touched, and the last row moved is row 200,
; in the page's unused bytes past VGA_PAGE_BYTES. Does not hold off the mouse handler's cursor
; redraw.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS,
; SI and DI. Leaves the map mask and read map at plane 3. The words at [bp-2] and [bp-4] are
; reserved but never used.
_Scroll_Screen_Left_Step PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds

        ; Step in bytes: 2 per step
        shl     sl_step, 1
        mov     ax, sl_step
        mov     word ptr cs:L1194A, ax

        ; ES = shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax
        mov     es, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; From plane 0
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0

        ; Read the plane...
L12321:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Shown page, rows 1 to 200: bytes 2 to 79 to bytes 0 to 77
        mov     ax, word ptr cs:L1195A
        mov     ds, ax
        mov     dx, VGA_SCREEN_ROWS
        mov     si, VGA_ROW_BYTES + 2           ; row 1, byte 2
        mov     di, VGA_ROW_BYTES               ; row 1, byte 0
L12348:
        mov     cx, VGA_ROW_BYTES / 2 - 1       ; words
        rep movsw
        add     si, 2
        add     di, 2
        dec     dx
        jne     short L12348

        ; Rows 1 to 200: bytes 78-79 from the back page's bytes 2*step
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     di, 2 * VGA_ROW_BYTES - 2       ; row 1, byte 78
        mov     si, VGA_ROW_BYTES               ; row 1, byte 0
        add     si, word ptr cs:L1194A
        mov     cx, VGA_SCREEN_ROWS
L1236A:
        movsw
        add     si, VGA_ROW_BYTES - 2
        add     di, VGA_ROW_BYTES - 2
        loop    short L1236A

        ; Next plane, until the mask bit passes plane 3
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L12321
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Scroll_Screen_Left_Step ENDP

; Stack slots of Scroll_Screen_Right_Step (far call: [bp+2] return offset, [bp+4] return segment)
sr_step         EQU     <word ptr [bp+6]>       ; step of the scroll, 0 to 39; doubled in place

; void far Scroll_Screen_Right_Step(int step)
;
; One step of the scroll to the right (Unused_Scroll_Right_To_Back_Page): moves the shown page 8 pixels (2 bytes per
; plane) right, in place, and puts the back page's bytes 78 - 2*step and 79 - 2*step (per
; plane) of each row at its left edge, so that after steps 0 to 39 the back page has scrolled
; in from the left. Does not hold off the mouse handler's cursor redraw.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS,
; SI and DI. Leaves the map mask and read map at plane 3. The words at [bp-2] and [bp-4] are
; reserved but never used.
_Scroll_Screen_Right_Step PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds

        ; Step in bytes: 2 per step
        shl     sr_step, 1
        mov     ax, sr_step
        mov     word ptr cs:L1194A, ax

        ; ES = shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     word ptr cs:L1195A, ax
        mov     es, ax

        ; Back page: the other of pages 0 and 1
        mov     bx, VGA_SEGMENT + VGA_PAGE_PARAS
        sub     bx, ax
        add     bx, VGA_SEGMENT
        mov     word ptr cs:L1195C, bx

        ; From plane 0
        mov     word ptr cs:L11946, SC_MAP_PLANE0
        mov     word ptr cs:L11948, 0

        ; Read the plane...
L123D1:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, byte ptr cs:L11948
        out     dx, al

        ; ...and write it
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, byte ptr cs:L11946
        out     dx, al

        ; Shown page, every row: bytes 0 to 77 to bytes 2 to 79, a word at a time from the
        ; right end so as not to overwrite what is still to move
        mov     ax, word ptr cs:L1195A
        mov     ds, ax
        mov     dx, VGA_SCREEN_ROWS
        mov     si, VGA_ROW_BYTES - 4
        mov     di, VGA_ROW_BYTES - 2
L123F8:
        mov     cx, VGA_ROW_BYTES / 2 - 1       ; words
L123FB:
        movsw
        sub     si, 4
        sub     di, 4
        loop    short L123FB
        add     si, 2 * VGA_ROW_BYTES - 2
        add     di, 2 * VGA_ROW_BYTES - 2
        dec     dx
        jne     short L123F8

        ; Every row: bytes 0-1 from the back page's bytes 78 - 2*step
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     di, 0
        mov     si, VGA_ROW_BYTES - 2
        sub     si, word ptr cs:L1194A
        mov     cx, VGA_SCREEN_ROWS
L12423:
        movsw
        add     si, VGA_ROW_BYTES - 2
        add     di, VGA_ROW_BYTES - 2
        loop    short L12423

        ; Next plane, until the mask bit passes plane 3
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L123D1
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Scroll_Screen_Right_Step ENDP

; Stack slots of Copy_Stored_Screen_Shifted (far call: [bp+2] return offset, [bp+4] return segment)
sh_x            EQU     <word ptr [bp+6]>       ; pixels to the right, 0 to 319
sh_y            EQU     <word ptr [bp+8]>       ; pixels down, 0 to 199

; void far Copy_Stored_Screen_Shifted(int x, int y)
;
; Copies the screen stored in page 2 (A800h) to the back page moved x ([bp+6]) pixels right and
; y ([bp+8]) pixels down. Copies plane by plane, each source plane into the plane x places on,
; the byte offset rising by one where the plane number wraps past 3. Only the rows that fit
; below y are copied; pixels moved past the right edge land at the left of the next row, in
; the x columns Draw_Screen_Shake_Frame then fills. Does not hold off the mouse handler's cursor redraw.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves DS, ES,
; SI and DI. Leaves the map mask at one plane and the read map at plane 3. The words at [bp-2]
; and [bp-4] are reserved but never used.
_Copy_Stored_Screen_Shifted PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    ds
        push    es
        push    si
        push    di

        ; ES = back page: VGA_SEGMENT + (1 - shown_page) * VGA_PAGE_PARAS
        mov     bx, 1
        sub     bx, word ptr _shown_page
        mov     bh, bl
        xor     bl, bl
        shl     bx, 1
        shl     bx, 1
        add     bx, VGA_SEGMENT
        mov     es, bx

        ; Destination of plane 0: y * VGA_ROW_BYTES + x / 4
        mov     ax, sh_y
        mov     cx, VGA_ROW_BYTES
        mul     cx
        mov     word ptr cs:L11960, ax
        mov     di, ax
        mov     ax, sh_x
        shr     ax, 1
        shr     ax, 1
        add     di, ax
        mov     word ptr cs:L11962, di

        ; BH = map mask bit of plane x mod 4 (transition_plane_masks), BL = source plane 0; DS = page 2
        mov     bx, sh_x
        and     bx, 3
        add     bx, offset DGROUP:_transition_plane_masks
        mov     bh, byte ptr [bx]
        xor     bl, bl
        mov     ax, VGA_SEGMENT + 2 * VGA_PAGE_PARAS
        mov     ds, ax

        ; Read source plane BL...
L12494:
        mov     al, GC_READ_MAP
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, bl
        out     dx, al

        ; ...and write plane BH
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, bh
        out     dx, al

        ; Copy the plane from the store's start: the 200 - y rows that fit
        xor     si, si
        mov     cx, VGA_PAGE_BYTES / 2          ; words
        mov     ax, word ptr cs:L11960
        shr     ax, 1
        sub     cx, ax
        rep movsw

        ; Next source plane; past plane 3, the destination wraps to plane 0 a byte on
        inc     bl
        shl     bh, 1
        cmp     bh, 9                           ; past plane 3's bit?
        js      short L124C7
        mov     bh, SC_MAP_PLANE0
        inc     word ptr cs:L11962
L124C7:
        mov     di, word ptr cs:L11962
        cmp     bl, VGA_PLANES
        jne     short L12494
        pop     di
        pop     si
        pop     es
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_Copy_Stored_Screen_Shifted ENDP

TRANSIT_TEXT ENDS
        END
