; Segment at file offset 0x18190, written in assembly (ASSEMBLY.md: TASM segments).
; The mouse and the keyboard: the mouse driver's setup and its event handler, which moves the
; game's own cursor on the unchained 320x200 screen; the cursor's shape by screen region, the
; saving and restoring of the background under it and its drawing; the pointer and click state;
; BIOS keystrokes turned into the game's key codes; and a recorder that stores the pointer's
; positions and clicks in a buffer and plays them back.
;
; The driver does not draw the cursor (none is shown in a mode it knows nothing of); the handler
; Mouse_Event_Handler draws it, a 16x16 shape from cursor_shapes_seg, on the shown page shown_page, while cursor_drawing_on allows.

        INCLUDE HARDWARE.INC

; The game's numbers for its cursor
CURSOR_SIZE     EQU     16      ; cursor shapes are 16x16 pixels, column by column, 256 bytes,
                                ; colour 0 transparent
CURSOR_SAVE_WORDS EQU   3       ; words per plane row saved under the cursor: 24 pixels, enough
                                ; for 16 at any x mod 4

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _shown_page:WORD                    ; screen page shown, 0 or 1
        EXTRN   _cursor_shapes_seg:WORD                    ; segment of the 16 cursor shapes, 16 paragraphs each
        PUBLIC  _cursor_shape, _prev_cursor_shape
        PUBLIC  _cursor_drawing_on, _mouse_installed, _mouse_assumed, _pointer_x, _pointer_y
        PUBLIC  _mouse_region_count, _click_waiting, _last_click_x, _last_click_y, _last_click_buttons
        PUBLIC  _click_point_waiting, _mouse_handler_busy, _background_saved_once, _kept_pointer_x, _kept_pointer_y
        PUBLIC  _region_hotspot, _kept_cursor_drawing_on, _cur_mouse_regions, _cursor_background, _back_page_cursor_background
        PUBLIC  _record_offset, _playback_offset, _recorder_running, _recorder_buffer_seg, _recorder_max_entries
_cursor_shape dw      0               ; cursor shape: its number in cursor_shapes_seg from 1, 0 for none
_prev_cursor_shape dw      0               ; the shape before the last Set_Cursor_For_Point: nonzero if a background is saved
_cursor_drawing_on dw      0               ; nonzero: the mouse handler moves the cursor
_mouse_installed dw      0               ; nonzero: a mouse driver is installed and set up (Init_Mouse)
_mouse_assumed dw      0               ; nonzero: Unused_Mouse_Present reports a mouse although there is none
_pointer_x dw      9Eh             ; pointer x, 0-319 (158 at the start)
_pointer_y dw      64h             ; pointer y, 0-199 (100 at the start)
_mouse_region_count dw      1               ; number of cursor regions at cur_mouse_regions
_region_hotspot dw      0               ; hotspot of the cursor's region, an offset callers add to the point
_click_waiting dw      0               ; nonzero: a click waits (Take_Click takes it)
_last_click_x dw      0               ; x of the last click
_last_click_y dw      0               ; y of the last click
_last_click_buttons dw      0               ; buttons of the last click (MOUSE_BUTTON_*)
_click_point_waiting dw      0               ; nonzero: a click or a set point waits (Take_Click_Point takes it)
_mouse_handler_busy dw      0               ; nonzero: the mouse handler is running, so does not run again
_background_saved_once dw      0               ; nonzero: a background was saved once with no cursor shape
_kept_pointer_x dw      9Eh             ; pointer x kept while the driver is shut down (Shutdown_Mouse)
_kept_pointer_y dw      64h             ; pointer y kept likewise
_kept_cursor_drawing_on dw      0               ; cursor_drawing_on kept while Hold_Cursor_Drawing holds the handler's drawing off
_cur_mouse_regions dw      0               ; near pointer to the cursor regions (Mouse_Region, 12 bytes each)
_cursor_background dw      600 dup (0)     ; background under the cursor on the shown page: offset of its
                                ; top-left byte, words per row, rows; then for each plane 0-3, for
                                ; each word column, its rows' words
_back_page_cursor_background dw      600 dup (0)     ; the same for the back page (Save_Back_Page_Under_Cursor)
_record_offset dw      0               ; recorder: byte offset of the next entry to record (2 x entries)
_playback_offset dw      0               ; recorder: byte offset of the next entry to play back
_recorder_running dw      0               ; nonzero: recording or playing back
_recorder_buffer_seg dw      0               ; recorder: segment of the buffer
_recorder_max_entries dw      0               ; recorder: entries the buffer holds
_DATA   ENDS

MOUSE_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:MOUSE_TEXT, DS:DGROUP
        PUBLIC  _Set_Mouse_Regions, _Set_Cursor_For_Point, _Get_Cursor_Shape, _Get_Cursor_Hotspot, _Mouse_Buttons
        PUBLIC  _Wait_Mouse_Buttons_Up, _Init_Mouse, _Assume_Mouse, _Shutdown_Mouse, _Mouse_Moves_Only
        PUBLIC  _Mouse_Moves_And_Clicks, _Mouse_Event_Handler, _Hold_Cursor_Drawing, _Resume_Cursor_Drawing, _Unused_Mouse_Present
        PUBLIC  _Key_Waiting, _Read_Game_Key, _Get_Pointer_X, _Get_Pointer_Y, _Set_Pointer_Position
        PUBLIC  _Set_Mouse_Driver_Position, _Get_Last_Click_X, _Get_Last_Click_Y, _Get_Last_Click_Buttons, _Take_Click
        PUBLIC  _Take_Click_Point, _Set_Click_Point, _Set_Click, _Set_Click_If_Button_Down, _Save_Under_Cursor
        PUBLIC  _Save_Back_Page_Under_Cursor, _Save_Under_Cursor_Always, _Copy_Back_Page_Under_Cursor, _Restore_Under_Cursor, _Restore_Back_Page_Under_Cursor
        PUBLIC  _Unused_Restore_Cursor_Bg_Page_2, _Draw_Cursor_Shown_Page, _Draw_Cursor_Back_Page, _Draw_Cursor_Shape_Shown_Page, _Draw_Cursor_Shape_Back_Page
        PUBLIC  _Clear_Recorder_Buffer, _Rewind_Playback, _Start_Recorder, _Stop_Recorder, _Find_Recording_End
        PUBLIC  _Unused_Record_Pointer_Entry, _Unused_Play_Back_Mouse_Entry

; Read_Game_Key's table of Alt+letter keystrokes, read through CS: each entry the BIOS keystroke word
; (scan code, ASCII 0) and the game's key code for it, A0h to B9h for Alt+A to Alt+Z
L18194 LABEL BYTE
        db      0, 1Eh, 0A0h, 0, 0, 30h, 0A1h, 0        ; Alt+A, Alt+B
        db      0, 2Eh, 0A2h, 0, 0, 20h, 0A3h, 0        ; Alt+C, Alt+D
        db      0, 12h, 0A4h, 0, 0, 21h, 0A5h, 0        ; Alt+E, Alt+F
        db      0, 22h, 0A6h, 0, 0, 23h, 0A7h, 0        ; Alt+G, Alt+H
        db      0, 17h, 0A8h, 0, 0, 24h, 0A9h, 0        ; Alt+I, Alt+J
        db      0, 25h, 0AAh, 0, 0, 26h, 0ABh, 0        ; Alt+K, Alt+L
        db      0, 32h, 0ACh, 0, 0, 31h, 0ADh, 0        ; Alt+M, Alt+N
        db      0, 18h, 0AEh, 0, 0, 19h, 0AFh, 0        ; Alt+O, Alt+P
        db      0, 10h, 0B0h, 0, 0, 13h, 0B1h, 0        ; Alt+Q, Alt+R
        db      0, 1Fh, 0B2h, 0, 0, 14h, 0B3h, 0        ; Alt+S, Alt+T
        db      0, 16h, 0B4h, 0, 0, 2Fh, 0B5h, 0        ; Alt+U, Alt+V
        db      0, 11h, 0B6h, 0, 0, 2Dh, 0B7h, 0        ; Alt+W, Alt+X
        db      0, 15h, 0B8h, 0                         ; Alt+Y
L181F8 LABEL BYTE                                       ; the last entry
        db      0, 2Ch, 0B9h, 0                         ; Alt+Z

; Parameters of Set_Mouse_Regions, after its push bp; mov bp, sp
smr_count       EQU     <word ptr [bp+6]>       ; number of regions
smr_regions     EQU     <word ptr [bp+8]>       ; near pointer to the first

; void far Set_Mouse_Regions(int count, struct Mouse_Region *regions)
;
; Sets the screen's cursor regions: count records at regions (mouse_region_count, cur_mouse_regions),
; each a shape, a hotspot and a rectangle; region 0 is the default. Starts with the shape and
; hotspot (cursor_shape, region_hotspot) of the last region whose rectangle begins at 0,0, or of
; region 0. Returns the shape in AX. Changes BX, CX, DX and the flags; saves DS.
_Set_Mouse_Regions PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     cx, smr_count
        mov     word ptr _mouse_region_count, cx
        sub     ax, ax
        mov     bx, smr_regions
        mov     word ptr _cur_mouse_regions, bx
        dec     cx
        je      L18232
        mov     dx, cx
        mov     ax, 0Ch
        mul     dx
        add     bx, ax
L18221:
        sub     ax, ax
        cmp     ax, word ptr [bx+4]                     ; x1
        jne     L1822D
        cmp     ax, word ptr [bx+6]                     ; y1
        je      L18232
L1822D:
        sub     bx, 0Ch
        loop    L18221
L18232:
        mov     ax, word ptr [bx+2]
        mov     word ptr _region_hotspot, ax
        mov     ax, word ptr [bx]
        mov     word ptr _cursor_shape, ax
        pop     ds
        pop     bp
        ret
_Set_Mouse_Regions ENDP

; Parameters of Set_Cursor_For_Point, after its push bp; mov bp, sp
scp_x           EQU     <word ptr [bp+6]>       ; the point, in screen pixels
scp_y           EQU     <word ptr [bp+8]>

; void far Set_Cursor_For_Point(unsigned x, unsigned y)
;
; Picks the cursor for the point (x, y): keeps the old shape in prev_cursor_shape, then takes the
; shape and hotspot (cursor_shape, region_hotspot) of the last region whose rectangle holds the
; point (compared unsigned, edges included), or of region 0. Returns the shape in AX.
; Changes BX, CX, DX and the flags; saves DS and ES.
_Set_Cursor_For_Point PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    es
        mov     ax, DGROUP
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr _cursor_shape
        mov     word ptr _prev_cursor_shape, ax
        mov     bx, word ptr _cur_mouse_regions
        mov     cx, word ptr _mouse_region_count
        dec     cx
        je      L1828B
        mov     dx, cx
        mov     ax, 0Ch
        mul     dx
        add     bx, ax
L18266:
        mov     ax, word ptr [bx+4]                     ; x1
        cmp     scp_x, ax
        jb      L18286
        mov     ax, word ptr [bx+6]                     ; y1
        cmp     scp_y, ax
        jb      L18286
        mov     ax, word ptr [bx+8]                     ; x2
        cmp     ax, scp_x
        jb      L18286
        mov     ax, word ptr [bx+0Ah]                   ; y2
        cmp     ax, scp_y
        jae     L1828B
L18286:
        sub     bx, 0Ch
        loop    L18266
L1828B:
        mov     ax, word ptr [bx+2]
        mov     word ptr _region_hotspot, ax
        mov     ax, word ptr [bx]
        mov     word ptr _cursor_shape, ax
        pop     es
        pop     ds
        pop     bp
        ret
_Set_Cursor_For_Point ENDP

; int far Get_Cursor_Shape(void)
;
; Returns the cursor shape (cursor_shape) in AX, 0 for none. Changes AX; saves DS.
_Get_Cursor_Shape PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _cursor_shape
        pop     ds
        ret
_Get_Cursor_Shape ENDP

; int far Get_Cursor_Hotspot(void)
;
; Returns the cursor's hotspot (region_hotspot, its region's hotspot) in AX. Changes AX; saves DS.
_Get_Cursor_Hotspot PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _region_hotspot
        pop     ds
        ret
_Get_Cursor_Hotspot ENDP

; int far Mouse_Buttons(void)
;
; Reads the mouse buttons from the driver.
;
; Takes no arguments. Returns in AX the buttons down, MOUSE_BUTTON_LEFT and MOUSE_BUTTON_RIGHT
; (0 for none, 3 for both). Without a driver (mouse_installed clear) it returns DGROUP's segment, left in
; AX, which is not 0. Changes BX, CX and DX (the pointer's x and y in the driver's units) and the
; flags, and leaves interrupts enabled; saves ES and DS.
_Mouse_Buttons PROC FAR
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No driver: return at once
        cmp     word ptr _mouse_installed, 0
        je      L182D3

        ; Driver: buttons down in BX, with interrupts off so the handler cannot break in
        mov     ax, MOUSE_GET_STATE
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0
        cli
        int     INT_MOUSE
        sti

        ; Return the left and right buttons only
        and     bx, MOUSE_BUTTON_LEFT OR MOUSE_BUTTON_RIGHT
        mov     ax, bx
L182D3:
        pop     ds
        pop     es
        ret
_Mouse_Buttons ENDP

; int far Wait_Mouse_Buttons_Up(void)
;
; Waits until neither mouse button is down. A driver must be installed.
;
; Takes no arguments. Returns AX = 0. Changes BX (0), CX and DX (the pointer's x and y in the
; driver's units) and the flags, and leaves interrupts enabled; saves SI, DI, ES and DS.
_Wait_Mouse_Buttons_Up PROC FAR
        push    si
        push    di
        push    es
        push    ds

        ; Ask the driver for the buttons until the left and right are both up
L182DA:
        mov     ax, MOUSE_GET_STATE
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0
        cli
        int     INT_MOUSE
        sti
        and     bx, MOUSE_BUTTON_LEFT OR MOUSE_BUTTON_RIGHT
        jne     L182DA

        mov     ax, bx
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Wait_Mouse_Buttons_Up ENDP

; Stack slot of Init_Mouse, after its push bp; mov bp, sp; sub sp, 2: [bp-2], never used

; int far Init_Mouse(void)
;
; Sets up the mouse: resets the driver and, if there is one, marks it present (mouse_installed), takes the
; pointer's position from where Shutdown_Mouse kept it (kept_pointer_x, kept_pointer_y; the game's copy only, the
; driver's pointer is not moved), keeps the pointer on the 320x200 screen, waits
; for the buttons to be released and installs Mouse_Event_Handler as the handler of pointer moves, with
; the cursor drawing off (cursor_drawing_on) and no click waiting. Expects DS = DGROUP.
;
; Takes no arguments. Returns AX = -1 (FFFFh) if a mouse driver is installed, 0 if not. Changes
; BX, CX, DX and the flags, and leaves interrupts enabled; saves SI, DI, ES and DS.
_Init_Mouse PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    si
        push    di
        push    es
        push    ds

        ; Reset the driver: AX = 0 if none is installed
        cli
        mov     ax, MOUSE_RESET
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0
        int     INT_MOUSE
        cmp     ax, 0
        jne     L1831D

        ; No mouse: return 0
        sti
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret

        ; A mouse: read its state once (unused), mark it present, the handler idle
L1831D:
        mov     ax, MOUSE_GET_STATE
        int     INT_MOUSE
        mov     word ptr _mouse_installed, 1
        mov     word ptr _mouse_handler_busy, 0

        ; The game's pointer is where it was when the driver was last shut down
        mov     dx, word ptr _kept_pointer_y
        mov     cx, word ptr _kept_pointer_x
        mov     word ptr _pointer_x, cx
        mov     word ptr _pointer_y, dx

        ; Keep the pointer on the screen: x 0-638 in the driver's half pixels, y 0-199
        mov     ax, MOUSE_SET_X_RANGE
        mov     bx, 0
        mov     cx, 0
        mov     dx, (VGA_SCREEN_COLUMNS - 1) * MOUSE_X_SCALE
        int     INT_MOUSE
        mov     ax, MOUSE_SET_Y_RANGE
        mov     bx, 0
        mov     cx, 0
        mov     dx, VGA_SCREEN_ROWS - 1
        int     INT_MOUSE

        ; Wait for the buttons to be up, then have the driver call Mouse_Event_Handler on each move
        call    _Wait_Mouse_Buttons_Up
        mov     ax, seg _Mouse_Event_Handler
        mov     es, ax
        mov     ax, MOUSE_SET_HANDLER
        mov     cx, MOUSE_EV_MOVE
        mov     dx, offset _Mouse_Event_Handler
        int     INT_MOUSE

        ; The handler does not draw the cursor yet; no click waits
        mov     word ptr _cursor_drawing_on, 0
        mov     word ptr _click_waiting, 0
        mov     word ptr _click_point_waiting, 0

        ; Return true
        mov     ax, 0FFFFh
        sti
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Init_Mouse ENDP

; void far Assume_Mouse(void)
;
; Sets mouse_assumed, so that Unused_Mouse_Present reports a mouse although none is installed. Changes
; AX; saves DS.
_Assume_Mouse PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     word ptr _mouse_assumed, 1
        pop     ds
        ret
_Assume_Mouse ENDP

; void far Shutdown_Mouse(void)
;
; Shuts the mouse driver down, if Init_Mouse set it up: waits for the buttons to be released,
; drops any waiting click, keeps the pointer's position for the next Init_Mouse (kept_pointer_x, kept_pointer_y)
; and resets the driver's software state, which removes the handler Mouse_Event_Handler. Then marks the
; mouse absent (mouse_installed).
;
; Takes no arguments, returns nothing. Changes AX, BX, CX, DX and the flags, and leaves interrupts
; enabled; saves SI, DI, ES and DS.
_Shutdown_Mouse PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _mouse_installed, 0
        je      L183D7

        ; Buttons up; the handler stops drawing and no click waits
        call    _Wait_Mouse_Buttons_Up
        mov     word ptr _cursor_drawing_on, 0
        mov     word ptr _click_waiting, 0
        mov     word ptr _click_point_waiting, 0

        ; Keep the pointer's position
        call    far ptr _Get_Pointer_X
        mov     word ptr _kept_pointer_x, ax
        call    far ptr _Get_Pointer_Y
        mov     word ptr _kept_pointer_y, ax

        ; Reset the driver's state, its handler with it
        cli
        mov     ax, MOUSE_SOFT_RESET
        int     INT_MOUSE
        sti
L183D7:
        mov     word ptr _mouse_installed, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Shutdown_Mouse ENDP

; void far Mouse_Moves_Only(void)
;
; With a mouse, installs Mouse_Event_Handler as the handler of pointer moves only, so that the cursor
; follows the pointer but the handler records no presses, and lets it draw the cursor (cursor_drawing_on).
;
; Takes no arguments, returns nothing. Changes AX, BX, CX, DX and the flags, and leaves interrupts
; enabled; saves SI, DI, ES and DS.
_Mouse_Moves_Only PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _mouse_installed, 0
        je      L18412

        ; Exchange the handler for Mouse_Event_Handler on moves; the old one, returned, is dropped
        cli
        mov     ax, seg _Mouse_Event_Handler
        mov     es, ax
        mov     ax, MOUSE_SWAP_HANDLER
        mov     cx, MOUSE_EV_MOVE
        mov     dx, offset _Mouse_Event_Handler
        int     INT_MOUSE

        ; The handler draws the cursor from now on
        mov     ax, 0FFFFh
        mov     word ptr _cursor_drawing_on, 1

        ; Read the driver's state (unused)
        mov     ax, MOUSE_GET_STATE
        int     INT_MOUSE
        sti
L18412:
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Mouse_Moves_Only ENDP

; void far Mouse_Moves_And_Clicks(void)
;
; As Mouse_Moves_Only, but the handler Mouse_Event_Handler also runs on presses of the left, right and middle
; buttons, so that it records clicks.
;
; Takes no arguments, returns nothing. Changes AX, BX, CX, DX and the flags, and leaves interrupts
; enabled; saves SI, DI, ES and DS.
_Mouse_Moves_And_Clicks PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _mouse_installed, 0
        je      L18447

        ; Exchange the handler for Mouse_Event_Handler on moves and presses
        cli
        mov     ax, seg _Mouse_Event_Handler
        mov     es, ax
        mov     ax, MOUSE_SWAP_HANDLER
        mov     cx, MOUSE_EV_MOVE OR MOUSE_EV_LEFT_DOWN OR MOUSE_EV_RIGHT_DOWN OR MOUSE_EV_MIDDLE_DOWN
        mov     dx, offset _Mouse_Event_Handler
        int     INT_MOUSE

        ; The handler draws the cursor from now on
        mov     ax, 0FFFFh
        mov     word ptr _cursor_drawing_on, 1

        ; Read the driver's state (unused)
        mov     ax, MOUSE_GET_STATE
        int     INT_MOUSE
        sti
L18447:
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Mouse_Moves_And_Clicks ENDP

; Stack slots of Mouse_Event_Handler, after its push bp; mov bp, sp; sub sp, 0Ah ([bp-2] unused): the VGA
; registers of the code the handler broke into, each in the low byte
mh_map_mask     EQU     <word ptr [bp-4]>       ; sequencer map mask
mh_read_map     EQU     <word ptr [bp-6]>       ; graphics controller read map
mh_bit_mask     EQU     <word ptr [bp-8]>       ; graphics controller bit mask
mh_gc_index     EQU     <word ptr [bp-0Ah]>     ; graphics controller index

; void far Mouse_Event_Handler(void)
;
; The mouse event handler, which the driver far calls (MOUSE_SET_HANDLER, MOUSE_SWAP_HANDLER) with
; AX = the events (MOUSE_EV_*), BX = the buttons down, CX = x in half pixels (0-638) and DX = y.
;
; Stores the pointer's position (pointer_x, pointer_y). Unless it is already running (mouse_handler_busy), it
; records the buttons as a click if any is down (Set_Click_If_Button_Down) and, while cursor_drawing_on allows, moves the
; cursor on the shown page: picks the shape for the new point if there are several regions
; (Set_Cursor_For_Point), puts back the background under the old cursor (Restore_Under_Cursor), saves the background
; under the new one (Save_Under_Cursor) and draws it (Draw_Cursor_Shown_Page). Around the drawing it saves the VGA
; registers that these change, sets the bit mask so that CPU writes go through whole, and
; restores them; it leaves the sequencer's index at SC_MAP_MASK.
;
; Returns nothing. Runs with interrupts off and returns with them enabled; saves every register.
_Mouse_Event_Handler PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        cli
        pushf
        push    ds
        push    ax
        cld
        mov     ax, DGROUP
        mov     ds, ax

        ; The pointer's position, x in pixels
        mov     ax, cx
        shr     ax, 1                                   ; / MOUSE_X_SCALE
        mov     word ptr _pointer_x, ax
        mov     word ptr _pointer_y, dx

        ; Already running: leave at once
        cmp     word ptr _mouse_handler_busy, 0
        je      L18471
        jmp     near ptr L18524
L18471:
        push    si
        push    di
        push    es
        push    bx
        push    cx
        push    dx
        mov     word ptr _mouse_handler_busy, 1

        ; Record a click at (x, y) with the buttons down, if any
        push    bx
        push    dx
        shr     cx, 1                                   ; x / MOUSE_X_SCALE
        push    cx
        call    far ptr _Set_Click_If_Button_Down
        add     sp, 6

        ; Cursor drawing off: done
        cmp     word ptr _cursor_drawing_on, 0
        jne     L18494
        jmp     near ptr L18518

        ; No drawing from within while this one draws
L18494:
        mov     word ptr _cursor_drawing_on, 0
        mov     bx, dx

        ; Save the map mask, the graphics controller's index, its read map and its bit mask
        mov     dx, SC_INDEX
        mov     ax, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
        in      al, dx
        mov     mh_map_mask, ax
        mov     dx, GC_INDEX
        in      al, dx
        mov     mh_gc_index, ax
        mov     ax, GC_READ_MAP
        out     dx, al
        inc     dx                                      ; GC_DATA
        in      al, dx
        mov     mh_read_map, ax
        mov     dx, GC_INDEX
        mov     ax, GC_BIT_MASK
        out     dx, al
        inc     dx                                      ; GC_DATA
        in      al, dx
        mov     mh_bit_mask, ax

        ; Every bit of a CPU write reaches the planes
        mov     al, GC_BM_CPU
        out     dx, al

        ; Move the cursor to (x, y): the shape for the point, if regions differ, the old
        ; background back, the new one saved, the cursor drawn
        push    bx
        push    cx
        mov     ax, word ptr _mouse_region_count
        cmp     ax, 2
        jb      L184D5
        call    _Set_Cursor_For_Point
L184D5:
        call    far ptr _Restore_Under_Cursor
        call    far ptr _Save_Under_Cursor
        call    far ptr _Draw_Cursor_Shown_Page
        add     sp, 4

        ; Restore the map mask, the read map, the bit mask and the graphics controller's index
        mov     dx, SC_INDEX
        mov     ax, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
        mov     ax, mh_map_mask
        out     dx, al
        mov     dx, GC_INDEX
        mov     ax, GC_READ_MAP
        out     dx, al
        inc     dx                                      ; GC_DATA
        mov     ax, mh_read_map
        out     dx, al
        mov     dx, GC_INDEX
        mov     ax, GC_BIT_MASK
        out     dx, al
        inc     dx                                      ; GC_DATA
        mov     ax, mh_bit_mask
        out     dx, al
        mov     dx, GC_INDEX
        mov     ax, mh_gc_index
        out     dx, al

        ; Cursor drawing back on
        mov     word ptr _cursor_drawing_on, 1
L18518:
        pop     dx
        pop     cx
        pop     bx
        pop     es
        pop     di
        pop     si
        mov     word ptr _mouse_handler_busy, 0
L18524:
        pop     ax
        pop     ds
        popf
        sti
        mov     sp, bp
        pop     bp
        ret
_Mouse_Event_Handler ENDP

; void far Hold_Cursor_Drawing(void)
;
; Holds the mouse handler's cursor drawing off: keeps cursor_drawing_on in kept_cursor_drawing_on and clears it,
; until Resume_Cursor_Drawing. Changes only the flags; saves BX and DS.
_Hold_Cursor_Drawing PROC FAR
        push    ds
        push    bx
        mov     bx, DGROUP
        mov     ds, bx
        mov     bx, word ptr _cursor_drawing_on
        mov     word ptr _kept_cursor_drawing_on, bx
        sub     bx, bx
        mov     word ptr _cursor_drawing_on, bx
        pop     bx
        pop     ds
        ret
_Hold_Cursor_Drawing ENDP

; void far Resume_Cursor_Drawing(void)
;
; Gives the mouse handler's cursor drawing back the state Hold_Cursor_Drawing kept (kept_cursor_drawing_on to
; cursor_drawing_on). Changes only the flags; saves BX and DS.
_Resume_Cursor_Drawing PROC FAR
        push    ds
        push    bx
        mov     bx, DGROUP
        mov     ds, bx
        mov     bx, word ptr _kept_cursor_drawing_on
        mov     word ptr _cursor_drawing_on, bx
        pop     bx
        pop     ds
        ret
_Resume_Cursor_Drawing ENDP

; int far Unused_Mouse_Present(void)
;
; Returns in AX whether there is a mouse: mouse_installed if set, else mouse_assumed (Assume_Mouse).
; Changes AX and the flags; saves DS.
_Unused_Mouse_Present PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _mouse_installed
        cmp     ax, 0
        je      L18566
        pop     ds
        ret
L18566:
        mov     ax, word ptr _mouse_assumed
        pop     ds
        ret
_Unused_Mouse_Present ENDP

; int far Key_Waiting(void)
;
; Asks the BIOS whether a keystroke is waiting, leaving it in the buffer. The mouse handler's
; cursor drawing is held off meanwhile (Hold_Cursor_Drawing, Resume_Cursor_Drawing).
;
; Takes no arguments. Returns AX = 1 if a keystroke waits, 0 if not. Changes the flags; saves ES
; and DS.
_Key_Waiting PROC FAR
        push    ds
        push    es
        call    _Hold_Cursor_Drawing

        ; BIOS: ZF set if no keystroke waits
        mov     ah, KEYBOARD_PEEK_EXT
        int     INT_KEYBOARD
        je      L18581

        ; One waits: return 1
        mov     ax, 1
        call    _Resume_Cursor_Drawing
        pop     es
        pop     ds
        ret

        ; None: return 0
L18581:
        mov     ax, 0
        call    _Resume_Cursor_Drawing
        pop     es
        pop     ds
        ret
_Key_Waiting ENDP

; int far Read_Game_Key(void)
;
; Waits for a keystroke (BIOS, enhanced keyboard) and returns in AX the game's code for it:
;   1Bh Esc; 1, 2, 3, 4 Left, Right, Up, Down (grey or keypad); 5, 6, 7, 8, 9, 0Ah grey PgUp, PgDn,
;   Home, End, Ins, Del; 0Bh Backspace; 0Ch Enter (either); 0Dh Tab; 0Eh-17h F1-F10; 91h, 92h
;   F11, F12; 19h, 1Ah, 1Ch, 1Dh, 1Eh keypad 9, 7, 1, 3, 5; 2Bh, 2Dh keypad + and -; 80h-83h
;   Ctrl+Right, Left, Up, Down; 84h-87h Ctrl+Home, PgUp, End, PgDn (keypad); 90h Ctrl+S;
;   A0h-B9h Alt+A to Alt+Z (table L18194); 0 for '*' on the 8 key; any other keystroke as the
;   BIOS gives it, AL its ASCII.
;
; Takes no arguments. Changes AX, and BX, CX and DX for a keystroke not in the list above, and
; the flags; saves ES and DS.
_Read_Game_Key PROC FAR
        push    es
        push    ds

        ; BIOS: wait for a keystroke, AH = scan code, AL = ASCII
        mov     ah, KEYBOARD_READ_EXT
        int     INT_KEYBOARD

        ; Esc
        cmp     ax, KEY_ESC
        jne     L1859C
        mov     ax, 1Bh
        pop     ds
        pop     es
        ret

        ; The grey arrow and editing keys: 1 to 0Ah
L1859C:
        cmp     ax, KEY_GREY_LEFT
        jne     L185A7
        mov     ax, 1
        pop     ds
        pop     es
        ret
L185A7:
        cmp     ax, KEY_GREY_RIGHT
        jne     L185B2
        mov     ax, 2
        pop     ds
        pop     es
        ret
L185B2:
        cmp     ax, KEY_GREY_UP
        jne     L185BD
        mov     ax, 3
        pop     ds
        pop     es
        ret
L185BD:
        cmp     ax, KEY_GREY_DOWN
        jne     L185C8
        mov     ax, 4
        pop     ds
        pop     es
        ret
L185C8:
        cmp     ax, KEY_GREY_PGUP
        jne     L185D3
        mov     ax, 5
        pop     ds
        pop     es
        ret
L185D3:
        cmp     ax, KEY_GREY_PGDN
        jne     L185DE
        mov     ax, 6
        pop     ds
        pop     es
        ret
L185DE:
        cmp     ax, KEY_GREY_HOME
        jne     L185E9
        mov     ax, 7
        pop     ds
        pop     es
        ret
L185E9:
        cmp     ax, KEY_GREY_END
        jne     L185F4
        mov     ax, 8
        pop     ds
        pop     es
        ret
L185F4:
        cmp     ax, KEY_GREY_INS
        jne     L185FF
        mov     ax, 9
        pop     ds
        pop     es
        ret
L185FF:
        cmp     ax, KEY_GREY_DEL
        jne     L1860A
        mov     ax, 0Ah
        pop     ds
        pop     es
        ret

        ; Backspace, Enter and Tab: 0Bh to 0Dh
L1860A:
        cmp     ax, KEY_BACKSPACE
        jne     L18615
        mov     ax, 0Bh
        pop     ds
        pop     es
        ret
L18615:
        cmp     ax, KEY_ENTER
        jne     L18620
        mov     ax, 0Ch
        pop     ds
        pop     es
        ret
L18620:
        cmp     ax, KEY_TAB
        jne     L1862B
        mov     ax, 0Dh
        pop     ds
        pop     es
        ret

        ; F1 to F10: 0Eh to 17h
L1862B:
        cmp     ax, KEY_F1
        jne     L18636
        mov     ax, 0Eh
        pop     ds
        pop     es
        ret
L18636:
        cmp     ax, KEY_F2
        jne     L18641
        mov     ax, 0Fh
        pop     ds
        pop     es
        ret
L18641:
        cmp     ax, KEY_F3
        jne     L1864C
        mov     ax, 10h
        pop     ds
        pop     es
        ret
L1864C:
        cmp     ax, KEY_F4
        jne     L18657
        mov     ax, 11h
        pop     ds
        pop     es
        ret
L18657:
        cmp     ax, KEY_F5
        jne     L18662
        mov     ax, 12h
        pop     ds
        pop     es
        ret
L18662:
        cmp     ax, KEY_F6
        jne     L1866D
        mov     ax, 13h
        pop     ds
        pop     es
        ret
L1866D:
        cmp     ax, KEY_F7
        jne     L18678
        mov     ax, 14h
        pop     ds
        pop     es
        ret
L18678:
        cmp     ax, KEY_F8
        jne     L18683
        mov     ax, 15h
        pop     ds
        pop     es
        ret
L18683:
        cmp     ax, KEY_F9
        jne     L1868E
        mov     ax, 16h
        pop     ds
        pop     es
        ret
L1868E:
        cmp     ax, KEY_F10
        jne     L18699
        mov     ax, 17h
        pop     ds
        pop     es
        ret

        ; The keypad by scan code alone, whether Num Lock is on or off: the diagonals 7, 9, 1, 3
L18699:
        cmp     ah, SCAN_HOME
        jne     L186A4
        mov     ax, 1Ah
        pop     ds
        pop     es
        ret
L186A4:
        cmp     ah, SCAN_PGUP
        jne     L186AF
        mov     ax, 19h
        pop     ds
        pop     es
        ret
L186AF:
        cmp     ah, SCAN_END
        jne     L186BA
        mov     ax, 1Ch
        pop     ds
        pop     es
        ret
L186BA:
        cmp     ah, SCAN_PGDN
        jne     L186C5
        mov     ax, 1Dh
        pop     ds
        pop     es
        ret

        ; ... the keypad's arrows 8, 2, 4, 6, as the grey arrows
L186C5:
        cmp     ah, SCAN_UP
        jne     L186D0
        mov     ax, 3
        pop     ds
        pop     es
        ret
L186D0:
        cmp     ah, SCAN_DOWN
        jne     L186DB
        mov     ax, 4
        pop     ds
        pop     es
        ret
L186DB:
        cmp     ah, SCAN_LEFT
        jne     L186E6
        mov     ax, 1
        pop     ds
        pop     es
        ret
L186E6:
        cmp     ah, SCAN_RIGHT
        jne     L186F1
        mov     ax, 2
        pop     ds
        pop     es
        ret

        ; ... the keypad's + and - as their ASCII, and its 5
L186F1:
        cmp     ah, SCAN_KEYPAD_PLUS
        jne     L186FC
        mov     ax, 2Bh
        pop     ds
        pop     es
        ret
L186FC:
        cmp     ah, SCAN_KEYPAD_MINUS
        jne     L18707
        mov     ax, 2Dh
        pop     ds
        pop     es
        ret
L18707:
        cmp     ah, SCAN_KEYPAD_5
        jne     L18712
        mov     ax, 1Eh
        pop     ds
        pop     es
        ret

        ; Ctrl with an arrow, grey or keypad: 80h to 83h
L18712:
        cmp     ax, KEY_CTRL_GREY_RIGHT
        jne     L1871D
        mov     ax, 80h
        pop     ds
        pop     es
        ret
L1871D:
        cmp     ax, KEY_CTRL_GREY_LEFT
        jne     L18728
        mov     ax, 81h
        pop     ds
        pop     es
        ret
L18728:
        cmp     ax, KEY_CTRL_GREY_UP
        jne     L18733
        mov     ax, 82h
        pop     ds
        pop     es
        ret
L18733:
        cmp     ax, KEY_CTRL_GREY_DOWN
        jne     L1873E
        mov     ax, 83h
        pop     ds
        pop     es
        ret
L1873E:
        cmp     ax, KEY_CTRL_RIGHT
        jne     L18749
        mov     ax, 80h
        pop     ds
        pop     es
        ret
L18749:
        cmp     ax, KEY_CTRL_LEFT
        jne     L18754
        mov     ax, 81h
        pop     ds
        pop     es
        ret
L18754:
        cmp     ax, KEY_CTRL_UP
        jne     L1875F
        mov     ax, 82h
        pop     ds
        pop     es
        ret
L1875F:
        cmp     ax, KEY_CTRL_DOWN
        jne     L1876A
        mov     ax, 83h
        pop     ds
        pop     es
        ret

        ; Ctrl with Home, PgUp, End, PgDn on the keypad: 84h to 87h
L1876A:
        cmp     ax, KEY_CTRL_HOME
        jne     L18775
        mov     ax, 84h
        pop     ds
        pop     es
        ret
L18775:
        cmp     ax, KEY_CTRL_PGUP
        jne     L18780
        mov     ax, 85h
        pop     ds
        pop     es
        ret
L18780:
        cmp     ax, KEY_CTRL_END
        jne     L1878B
        mov     ax, 86h
        pop     ds
        pop     es
        ret
L1878B:
        cmp     ax, KEY_CTRL_PGDN
        jne     L18796
        mov     ax, 87h
        pop     ds
        pop     es
        ret

        ; '*' on the main keyboard's 8 is no key (the keypad's '*' passes as ASCII)
L18796:
        cmp     ax, KEY_SHIFT_8
        jne     L187A0
        sub     ax, ax
        pop     ds
        pop     es
        ret

        ; The keypad's Enter as Enter
L187A0:
        cmp     ax, KEY_KEYPAD_ENTER
        jne     L187AB
        mov     ax, 0Ch
        pop     ds
        pop     es
        ret

        ; Ctrl+S: 90h
L187AB:
        cmp     ax, KEY_CTRL_S
        jne     L187B6
        mov     ax, 90h
        pop     ds
        pop     es
        ret

        ; F11: 91h
L187B6:
        cmp     ax, KEY_F11
        jne     L187C1
        mov     ax, 91h
        pop     ds
        pop     es
        ret

        ; F12: 92h, which the table below leaves as it is
L187C1:
        cmp     ax, KEY_F12
        jne     L187C9
        mov     ax, 92h

        ; Look the keystroke up among the Alt+letters; return its code, or the keystroke itself
L187C9:
        mov     bx, offset L18194
        mov     dx, offset L181F8
        add     dx, 4
L187D2:
        mov     cx, word ptr cs:[bx]
        cmp     ax, cx
        je      L187E2
        add     bx, 4
        cmp     bx, dx
        je      L187E7
        jmp     short L187D2
L187E2:
        inc     bx
        inc     bx
        mov     ax, word ptr cs:[bx]
L187E7:
        pop     ds
        pop     es
        ret
_Read_Game_Key ENDP

; int far Get_Pointer_X(void)
;
; Game logic: returns the pointer's x (pointer_x), 0-319, in AX. Changes AX; saves DS.
_Get_Pointer_X PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _pointer_x
        pop     ds
        ret
_Get_Pointer_X ENDP

; int far Get_Pointer_Y(void)
;
; Game logic: returns the pointer's y (pointer_y), 0-199, in AX. Changes AX; saves DS.
_Get_Pointer_Y PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _pointer_y
        pop     ds
        ret
_Get_Pointer_Y ENDP

; Stack slots of Set_Pointer_Position, after its push bp; mov bp, sp
setpos_x        EQU     <word ptr [bp+6]>       ; x, 0-319
setpos_y        EQU     <word ptr [bp+8]>       ; y, 0-199

; void far Set_Pointer_Position(int x, int y)
;
; Moves the pointer: stores its position (pointer_x, pointer_y) and, with a mouse, moves the driver's
; pointer there too (Set_Mouse_Driver_Position). Does not redraw the cursor.
;
; x, at [bp+6], and y, at [bp+8]: the new position in pixels.
;
; Returns nothing. Changes AX, and CX and DX with a mouse, and the flags, and then leaves
; interrupts enabled; saves DS.
_Set_Pointer_Position PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; The game's position
        mov     ax, setpos_x
        mov     word ptr _pointer_x, ax
        mov     ax, setpos_y
        mov     word ptr _pointer_y, ax

        ; The driver's, if there is one
        cmp     word ptr _mouse_installed, 0
        je      L18828
        push    ax
        push    setpos_x
        call    far ptr _Set_Mouse_Driver_Position
        add     sp, 4
L18828:
        pop     ds
        pop     bp
        ret
_Set_Pointer_Position ENDP

; Stack slots of Set_Mouse_Driver_Position, after its push bp; mov bp, sp
drvpos_x        EQU     <word ptr [bp+6]>       ; x in pixels, 0-319
drvpos_y        EQU     <word ptr [bp+8]>       ; y, 0-199

; void far Set_Mouse_Driver_Position(int x, int y)
;
; Moves the mouse driver's pointer to a point of the screen. A driver must be installed.
;
; x, at [bp+6], and y, at [bp+8]: the point in pixels.
;
; Returns nothing. Changes AX, CX, DX and the flags, and leaves interrupts enabled; saves DS.
_Set_Mouse_Driver_Position PROC FAR
        push    bp
        mov     bp, sp
        push    ds

        ; Driver: set the position, x in its half pixels
        mov     cx, drvpos_x
        shl     cx, 1                                   ; * MOUSE_X_SCALE
        mov     dx, drvpos_y
        mov     ax, MOUSE_SET_POSITION
        cli
        int     INT_MOUSE
        sti

        pop     ds
        pop     bp
        ret
_Set_Mouse_Driver_Position ENDP

; int far Get_Last_Click_X(void)
;
; Game logic: returns the last click's x (last_click_x) in AX. Changes AX; saves DS.
_Get_Last_Click_X PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _last_click_x
        pop     ds
        ret
_Get_Last_Click_X ENDP

; int far Get_Last_Click_Y(void)
;
; Game logic: returns the last click's y (last_click_y) in AX. Changes AX; saves DS.
_Get_Last_Click_Y PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _last_click_y
        pop     ds
        ret
_Get_Last_Click_Y ENDP

; int far Get_Last_Click_Buttons(void)
;
; Game logic: returns the last click's buttons (last_click_buttons: 1 left, 2 right, 3 both) in AX. Changes
; AX; saves DS.
_Get_Last_Click_Buttons PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _last_click_buttons
        pop     ds
        ret
_Get_Last_Click_Buttons ENDP

; int far Take_Click(void)
;
; Game logic: takes the waiting click: returns click_waiting in AX (nonzero if a click waited) and
; clears it. Changes AX, BX (0); saves DS.
_Take_Click PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _click_waiting
        sub     bx, bx
        mov     word ptr _click_waiting, bx
        pop     ds
        ret
_Take_Click ENDP

; int far Take_Click_Point(void)
;
; Game logic: returns click_point_waiting in AX (nonzero if a click or a point set by Set_Click_Point waited) and
; clears it. Changes AX, BX (0); saves DS.
_Take_Click_Point PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _click_point_waiting
        sub     bx, bx
        mov     word ptr _click_point_waiting, bx
        pop     ds
        ret
_Take_Click_Point ENDP

; void far Set_Click_Point(int x, int y)
;
; Game logic: stores (x [bp+6], y [bp+8]) as the last click's point (last_click_x, last_click_y) and flags it
; waiting (click_point_waiting), without a click (click_waiting). Changes AX; saves DS.
_Set_Click_Point PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     word ptr _click_point_waiting, 1
        mov     ax, word ptr [bp+6]
        mov     word ptr _last_click_x, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr _last_click_y, ax
        pop     ds
        pop     bp
        ret
_Set_Click_Point ENDP

; void far Set_Click(int x, int y, int buttons)
;
; Game logic: stores a click at (x [bp+6], y [bp+8]) with buttons [bp+0Ah] (last_click_x, last_click_y,
; last_click_buttons) and flags it waiting (click_waiting, click_point_waiting). Changes AX; saves DS.
_Set_Click PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     word ptr _click_point_waiting, 1
        mov     word ptr _click_waiting, 1
        mov     ax, word ptr [bp+6]
        mov     word ptr _last_click_x, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr _last_click_y, ax
        mov     ax, word ptr [bp+0Ah]
        mov     word ptr _last_click_buttons, ax
        pop     ds
        pop     bp
        ret
_Set_Click ENDP

; int far Set_Click_If_Button_Down(int x, int y, int buttons)
;
; Game logic: for the mouse handler, stores a click at (x [bp+6], y [bp+8]) as Set_Click does if
; the left or right button is down in buttons [bp+0Ah] (its other bits are dropped). Returns
; AX = 0. Changes the flags; saves DS.
_Set_Click_If_Button_Down PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr [bp+0Ah]
        and     ax, 3
        cmp     ax, 0
        jne     L188E5
        pop     ds
        pop     ds
        pop     bp
        ret
L188E5:
        mov     word ptr _last_click_buttons, ax
        mov     word ptr _click_waiting, 1
        mov     word ptr _click_point_waiting, 1
        mov     ax, word ptr [bp+6]
        mov     word ptr _last_click_x, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr _last_click_y, ax
        sub     ax, ax
        pop     ds
        pop     ds
        pop     bp
        ret
_Set_Click_If_Button_Down ENDP

; Stack slots of Save_Under_Cursor, after its push bp; mov bp, sp; sub sp, 6
savs_x          EQU     <word ptr [bp+6]>       ; x of the cursor's left edge
savs_y          EQU     <word ptr [bp+8]>       ; y of its top row
savs_origin     EQU     <word ptr [bp-2]>       ; local: offset of the top-left byte in each plane
savs_rows       EQU     <word ptr [bp-4]>       ; local: rows saved
savs_cols       EQU     <byte ptr [bp-6]>       ; local: words saved per row

; void far Save_Under_Cursor(int x, int y)
;
; Saves the background of the shown page under a cursor at (x, y) into cursor_background: CURSOR_SAVE_WORDS
; words of each plane in each of CURSOR_SIZE rows, fewer at the right and bottom edges, after a
; header of the top-left byte's offset, the words per row and the rows (layout at cursor_background). With
; no cursor shape (cursor_shape) it saves only the first time (background_saved_once). At the right edge the words per
; row are the bytes left in the row, so the save runs on into the next row, harmlessly.
;
; x, at [bp+6], and y, at [bp+8]: the cursor's top-left pixel; y must be below 200.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the graphics controller's
; index at GC_READ_MAP and the read map at plane 3; saves SI, DI, ES and DS.
_Save_Under_Cursor PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor shape: save only once
        cmp     word ptr _cursor_shape, 0
        jne     L18931
        cmp     word ptr _background_saved_once, 0
        je      L1892B
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L1892B:
        mov     word ptr _background_saved_once, 1

        ; ES = DGROUP for the buffer; DS = the shown page:
        ; VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
L18931:
        mov     ax, ds
        mov     es, ax
        mov     ax, word ptr _shown_page
        mov     ah, al
        sub     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax

        ; x's byte in each plane, and the words per row: CURSOR_SAVE_WORDS, or the bytes left
        ; in the row if fewer
        mov     si, savs_x
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, CURSOR_SAVE_WORDS
        add     ax, bx
        sub     ax, VGA_ROW_BYTES
        js      L1895A
        sub     bx, ax

        ; SI = the top-left byte: + y * VGA_ROW_BYTES
L1895A:
        mov     ax, savs_y
        mov     cx, VGA_ROW_BYTES
        mul     cx
        add     si, ax

        ; Header: the offset and the words per row
        sub     di, di
        mov     word ptr es:_cursor_background[di], si
        add     di, 2
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     savs_cols, bl

        ; ... and the rows: CURSOR_SIZE, or those left above the screen's bottom if fewer
        mov     ax, savs_y
        mov     bx, CURSOR_SIZE
        add     ax, bx
        sub     ax, VGA_SCREEN_ROWS
        js      L18988
        sub     bx, ax
L18988:
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     savs_rows, bx
        mov     savs_origin, si

        ; For planes 0 to 3 (BL), select it for reading
        sub     bl, bl
        mov     al, GC_READ_MAP
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                                      ; GC_DATA
L1899F:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), copy its rows' words, top to bottom
        sub     bh, bh
L189A4:
        mov     cx, savs_rows
L189A7:
        lodsw
        mov     word ptr es:_cursor_background[di], ax
        add     di, 2
        add     si, VGA_ROW_BYTES - 2
        loop    L189A7

        ; Next word column
        mov     si, savs_origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, savs_cols
        jne     L189A4

        ; Next plane
        inc     bl
        mov     si, savs_origin
        cmp     bl, VGA_PLANES
        jne     L1899F

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Save_Under_Cursor ENDP

; Stack slots of Save_Back_Page_Under_Cursor, after its push bp; mov bp, sp; sub sp, 6
savb_x          EQU     <word ptr [bp+6]>       ; x of the cursor's left edge
savb_y          EQU     <word ptr [bp+8]>       ; y of its top row
savb_origin     EQU     <word ptr [bp-2]>       ; local: offset of the top-left byte in each plane
savb_rows       EQU     <word ptr [bp-4]>       ; local: rows saved
savb_cols       EQU     <byte ptr [bp-6]>       ; local: words saved per row

; void far Save_Back_Page_Under_Cursor(int x, int y)
;
; As Save_Under_Cursor, but from the back page (1 - shown_page) into back_page_cursor_background, and with no cursor shape it
; saves only the first time if neither the shape (cursor_shape) nor the one before (prev_cursor_shape) is set.
;
; x, at [bp+6], and y, at [bp+8]: the cursor's top-left pixel; y must be below 200.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the graphics controller's
; index at GC_READ_MAP and the read map at plane 3; saves SI, DI, ES and DS.
_Save_Back_Page_Under_Cursor PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor shape, now or before: save only once
        cmp     word ptr _cursor_shape, 0
        jne     L18A0B
        cmp     word ptr _prev_cursor_shape, 0
        jne     L18A0B
        cmp     word ptr _background_saved_once, 0
        je      L18A05
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L18A05:
        mov     word ptr _background_saved_once, 1

        ; ES = DGROUP for the buffer; DS = the back page:
        ; VGA_SEGMENT + (1 - shown_page) * VGA_PAGE_PARAS
L18A0B:
        mov     ax, ds
        mov     es, ax
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax

        ; x's byte in each plane, and the words per row: CURSOR_SAVE_WORDS, or the bytes left
        ; in the row if fewer
        mov     si, savb_x
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, CURSOR_SAVE_WORDS
        add     ax, bx
        sub     ax, VGA_ROW_BYTES
        js      L18A38
        sub     bx, ax

        ; SI = the top-left byte: + y * VGA_ROW_BYTES
L18A38:
        mov     ax, savb_y
        mov     cx, VGA_ROW_BYTES
        mul     cx
        add     si, ax

        ; Header: the offset and the words per row
        sub     di, di
        mov     word ptr es:_back_page_cursor_background[di], si
        add     di, 2
        mov     word ptr es:_back_page_cursor_background[di], bx
        add     di, 2
        mov     savb_cols, bl

        ; ... and the rows: CURSOR_SIZE, or those left above the screen's bottom if fewer
        mov     ax, savb_y
        mov     bx, CURSOR_SIZE
        add     ax, bx
        sub     ax, VGA_SCREEN_ROWS
        js      L18A66
        sub     bx, ax
L18A66:
        mov     word ptr es:_back_page_cursor_background[di], bx
        add     di, 2
        mov     savb_rows, bx
        mov     savb_origin, si

        ; For planes 0 to 3 (BL), select it for reading
        sub     bl, bl
        mov     al, GC_READ_MAP
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                                      ; GC_DATA
L18A7D:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), copy its rows' words, top to bottom
        sub     bh, bh
L18A82:
        mov     cx, savb_rows
L18A85:
        lodsw
        mov     word ptr es:_back_page_cursor_background[di], ax
        add     di, 2
        add     si, VGA_ROW_BYTES - 2
        loop    L18A85

        ; Next word column
        mov     si, savb_origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, savb_cols
        jne     L18A82

        ; Next plane
        inc     bl
        mov     si, savb_origin
        cmp     bl, VGA_PLANES
        jne     L18A7D

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Save_Back_Page_Under_Cursor ENDP

; Stack slots of Save_Under_Cursor_Always, after its push bp; mov bp, sp; sub sp, 6
sava_x          EQU     <word ptr [bp+6]>       ; x of the cursor's left edge
sava_y          EQU     <word ptr [bp+8]>       ; y of its top row
sava_origin     EQU     <word ptr [bp-2]>       ; local: offset of the top-left byte in each plane
sava_rows       EQU     <word ptr [bp-4]>       ; local: rows saved
sava_cols       EQU     <byte ptr [bp-6]>       ; local: words saved per row

; void far Save_Under_Cursor_Always(int x, int y)
;
; As Save_Under_Cursor, saving the shown page under a cursor at (x, y) into cursor_background, but always, whatever
; the cursor shape: the first save, before the handler draws anything.
;
; x, at [bp+6], and y, at [bp+8]: the cursor's top-left pixel; y must be below 200.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the graphics controller's
; index at GC_READ_MAP and the read map at plane 3; saves SI, DI, ES and DS.
_Save_Under_Cursor_Always PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds

        ; ES = DGROUP for the buffer; DS = the shown page:
        ; VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, ds
        mov     es, ax
        mov     ax, word ptr _shown_page
        mov     ah, al
        sub     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     ds, ax

        ; x's byte in each plane, and the words per row: CURSOR_SAVE_WORDS, or the bytes left
        ; in the row if fewer
        mov     si, sava_x
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, CURSOR_SAVE_WORDS
        add     ax, bx
        sub     ax, VGA_ROW_BYTES
        js      L18AEF
        sub     bx, ax

        ; SI = the top-left byte: + y * VGA_ROW_BYTES
L18AEF:
        mov     ax, sava_y
        mov     cx, VGA_ROW_BYTES
        mul     cx
        add     si, ax

        ; Header: the offset and the words per row
        sub     di, di
        mov     word ptr es:_cursor_background[di], si
        add     di, 2
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     sava_cols, bl

        ; ... and the rows: CURSOR_SIZE, or those left above the screen's bottom if fewer
        mov     ax, sava_y
        mov     bx, CURSOR_SIZE
        add     ax, bx
        sub     ax, VGA_SCREEN_ROWS
        js      L18B1D
        sub     bx, ax
L18B1D:
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     sava_rows, bx
        mov     sava_origin, si

        ; For planes 0 to 3 (BL), select it for reading
        sub     bl, bl
        mov     al, GC_READ_MAP
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                                      ; GC_DATA
L18B34:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), copy its rows' words, top to bottom
        sub     bh, bh
L18B39:
        mov     cx, sava_rows
L18B3C:
        lodsw
        mov     word ptr es:_cursor_background[di], ax
        add     di, 2
        add     si, VGA_ROW_BYTES - 2
        loop    L18B3C

        ; Next word column
        mov     si, sava_origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, sava_cols
        jne     L18B39

        ; Next plane
        inc     bl
        mov     si, sava_origin
        cmp     bl, VGA_PLANES
        jne     L18B34

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Save_Under_Cursor_Always ENDP

; void far Copy_Back_Page_Under_Cursor(void)
;
; Copies the back page's saved background (back_page_cursor_background, from Save_Back_Page_Under_Cursor) over the shown
; page's (cursor_background), after a page flip has made the back page the shown one.
;
; Takes no arguments, returns nothing. Changes AX, CX and the flags; saves SI, DI, ES and DS.
_Copy_Back_Page_Under_Cursor PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     es, ax
        mov     di, offset DGROUP:_cursor_background
        mov     si, offset DGROUP:_back_page_cursor_background
        mov     cx, 258h                                ; 600 words: the whole save, header and all
        rep movsw
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Copy_Back_Page_Under_Cursor ENDP

; Stack slots of Restore_Under_Cursor, after its push bp; mov bp, sp; sub sp, 6
rsts_origin     EQU     <word ptr [bp-2]>       ; local: offset of the top-left byte in each plane
rsts_rows       EQU     <word ptr [bp-4]>       ; local: rows saved
rsts_cols       EQU     <byte ptr [bp-6]>       ; local: words saved per row

; void far Restore_Under_Cursor(void)
;
; Puts the background saved in cursor_background back on the shown page, removing the cursor drawn over it,
; if there was a cursor shape before the last Set_Cursor_For_Point (prev_cursor_shape). The graphics controller's bit
; mask must let CPU writes through (GC_BM_CPU).
;
; Takes no arguments, returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the
; sequencer's index at SC_MAP_MASK and the map mask at plane 3; saves SI, DI, ES and DS.
_Restore_Under_Cursor PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor was shown: nothing to put back
        cmp     word ptr _prev_cursor_shape, 0
        jne     L18BA7
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret

        ; The header: offset of the top-left byte, words per row, rows
L18BA7:
        sub     si, si
        mov     di, word ptr _cursor_background[si]
        add     si, 2
        mov     rsts_origin, di
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rsts_cols, al
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rsts_rows, ax

        ; ES = the shown page: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
        mov     ax, word ptr _shown_page
        mov     ah, al
        sub     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     es, ax

        ; For planes 0 to 3, select it alone for writing (BL its map mask bit)
        mov     bl, SC_MAP_PLANE0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
L18BE0:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), write its rows' words, top to bottom
        sub     bh, bh
L18BE5:
        mov     cx, rsts_rows
L18BE8:
        mov     ax, word ptr _cursor_background[si]
        stosw
        add     si, 2
        add     di, VGA_ROW_BYTES - 2
        loop    L18BE8

        ; Next word column
        mov     di, rsts_origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, rsts_cols
        jne     L18BE5

        ; Next plane
        shl     bl, 1
        mov     di, rsts_origin
        cmp     bl, SC_MAP_PLANE3 SHL 1
        jne     L18BE0

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Restore_Under_Cursor ENDP

; Stack slots of Restore_Back_Page_Under_Cursor, after its push bp; mov bp, sp; sub sp, 6
rstb_origin     EQU     <word ptr [bp-2]>       ; local: offset of the top-left byte in each plane
rstb_rows       EQU     <word ptr [bp-4]>       ; local: rows saved
rstb_cols       EQU     <byte ptr [bp-6]>       ; local: words saved per row

; void far Restore_Back_Page_Under_Cursor(void)
;
; As Restore_Under_Cursor, but puts the background saved in cursor_background back on the back page (1 - shown_page): the
; page that was shown when it was saved, after a page flip.
;
; Takes no arguments, returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the
; sequencer's index at SC_MAP_MASK and the map mask at plane 3; saves SI, DI, ES and DS.
_Restore_Back_Page_Under_Cursor PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor was shown: nothing to put back
        cmp     word ptr _prev_cursor_shape, 0
        jne     L18C37
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret

        ; ES = the back page: VGA_SEGMENT + (1 - shown_page) * VGA_PAGE_PARAS
L18C37:
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        mov     es, ax

        ; The header: offset of the top-left byte, words per row, rows
        sub     si, si
        mov     di, word ptr _cursor_background[si]
        add     si, 2
        mov     rstb_origin, di
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rstb_cols, al
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rstb_rows, ax

        ; For planes 0 to 3, select it alone for writing (BL its map mask bit)
        mov     bl, SC_MAP_PLANE0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
L18C74:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), write its rows' words, top to bottom
        sub     bh, bh
L18C79:
        mov     cx, rstb_rows
L18C7C:
        mov     ax, word ptr _cursor_background[si]
        stosw
        add     si, 2
        add     di, VGA_ROW_BYTES - 2
        loop    L18C7C

        ; Next word column
        mov     di, rstb_origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, rstb_cols
        jne     L18C79

        ; Next plane
        shl     bl, 1
        mov     di, rstb_origin
        cmp     bl, SC_MAP_PLANE3 SHL 1
        jne     L18C74

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Restore_Back_Page_Under_Cursor ENDP

; Stack slots of Unused_Restore_Cursor_Bg_Page_2, after its push bp; mov bp, sp; sub sp, 6
rst2_origin     EQU     <word ptr [bp-2]>       ; local: offset of the top-left byte in each plane
rst2_rows       EQU     <word ptr [bp-4]>       ; local: rows saved
rst2_cols       EQU     <byte ptr [bp-6]>       ; local: words saved per row

; void far Unused_Restore_Cursor_Bg_Page_2(void)
;
; off-screen store, where a copy of the shown page has taken the cursor with it. Nothing in the
; three executables calls it.
; As Restore_Under_Cursor, but puts the background saved in cursor_background back on page 2 (segment A800h), the
;
; Takes no arguments, returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the
; sequencer's index at SC_MAP_MASK and the map mask at plane 3; saves SI, DI, ES and DS.
_Unused_Restore_Cursor_Bg_Page_2 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor was shown: nothing to put back
        cmp     word ptr _prev_cursor_shape, 0
        jne     L18CCB
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret

        ; The header: offset of the top-left byte, words per row, rows
L18CCB:
        sub     si, si
        mov     di, word ptr _cursor_background[si]
        add     si, 2
        mov     rst2_origin, di
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rst2_cols, al
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rst2_rows, ax

        ; ES = page 2
        mov     ax, VGA_SEGMENT + 2 * VGA_PAGE_PARAS
        mov     es, ax

        ; For planes 0 to 3, select it alone for writing (BL its map mask bit)
        mov     bl, SC_MAP_PLANE0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
L18CF9:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), write its rows' words, top to bottom
        sub     bh, bh
L18CFE:
        mov     cx, rst2_rows
L18D01:
        mov     ax, word ptr _cursor_background[si]
        stosw
        add     si, 2
        add     di, VGA_ROW_BYTES - 2
        loop    L18D01

        ; Next word column
        mov     di, rst2_origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, rst2_cols
        jne     L18CFE

        ; Next plane
        shl     bl, 1
        mov     di, rst2_origin
        cmp     bl, SC_MAP_PLANE3 SHL 1
        jne     L18CF9

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Unused_Restore_Cursor_Bg_Page_2 ENDP

; Stack slots of Draw_Cursor_Shown_Page, after its push bp; mov bp, sp
drws_x          EQU     <word ptr [bp+6]>       ; x of the cursor's left edge
drws_y          EQU     <word ptr [bp+8]>       ; y of its top row

; void far Draw_Cursor_Shown_Page(int x, int y)
;
; Draws the cursor shape (cursor_shape), if there is one, on the shown page at (x, y) (Draw_Cursor_Shape_Shown_Page).
;
; x, at [bp+6], and y, at [bp+8]: the cursor's top-left pixel.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK; saves SI, DI, ES and DS.
_Draw_Cursor_Shown_Page PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; Draw shape DX at (BX, CX), unless there is none
        mov     dx, word ptr _cursor_shape
        cmp     dx, 0
        je      L18D52
        mov     bx, drws_x
        mov     cx, drws_y
        call    far ptr _Draw_Cursor_Shape_Shown_Page
L18D52:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_Cursor_Shown_Page ENDP

; Stack slots of Draw_Cursor_Back_Page, after its push bp; mov bp, sp
drwb_x          EQU     <word ptr [bp+6]>       ; x of the cursor's left edge
drwb_y          EQU     <word ptr [bp+8]>       ; y of its top row

; void far Draw_Cursor_Back_Page(int x, int y)
;
; Draws the cursor shape (cursor_shape), if there is one, on the back page at (x, y) (Draw_Cursor_Shape_Back_Page).
;
; x, at [bp+6], and y, at [bp+8]: the cursor's top-left pixel.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK; saves SI, DI, ES and DS.
_Draw_Cursor_Back_Page PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; Draw shape DX at (BX, CX), unless there is none
        mov     dx, word ptr _cursor_shape
        cmp     dx, 0
        je      L18D78
        mov     bx, drwb_x
        mov     cx, drwb_y
        call    far ptr _Draw_Cursor_Shape_Back_Page
L18D78:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_Cursor_Back_Page ENDP

; Stack slots of Draw_Cursor_Shape_Shown_Page, after its push bp; mov bp, sp; sub sp, 4
dcs_image       EQU     <[bp-2]>                ; local: segment of the shape's image (word)
dcs_rows        EQU     <[bp-4]>                ; local: rows drawn (word, read as a byte)

; void far Draw_Cursor_Shape_Shown_Page(void), with its arguments in registers
;
; Draws a cursor shape on the shown page, skipping its pixels of colour 0, clipped at the right
; and bottom edges of the screen. The shape is CURSOR_SIZE pixels square, column by column, at
; cursor_shapes_seg + (shape - 1) * 16 paragraphs. Expects DS = DGROUP on entry.
;
; DX: the shape, from 1; 0 draws nothing.
; BX: x of the cursor's left edge.
; CX: y of its top row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK and the map mask at the last plane drawn; saves ES, DS, SI and DI.
_Draw_Cursor_Shape_Shown_Page PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    ds
        push    si
        push    di
        mov     ax, DGROUP
        mov     ds, ax

        ; Shape 0: nothing to draw
        cmp     dx, 0
        jne     L18D9A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret

        ; The shape's image: 256 bytes, 16 paragraphs, per shape from cursor_shapes_seg
L18D9A:
        dec     dx
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        add     dx, word ptr _cursor_shapes_seg
        mov     word ptr dcs_image, dx

        ; ES = the shown page from row y on: VGA_SEGMENT + shown_page * VGA_PAGE_PARAS + y * 5
        ; paragraphs (VGA_ROW_BYTES bytes a row)
        mov     dx, cx
        shl     dx, 1
        shl     dx, 1
        add     dx, cx
        mov     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, dx
        add     ax, VGA_SEGMENT
        mov     es, ax

        ; Rows: CURSOR_SIZE, or those left above the screen's bottom; none if y is off it
        mov     ax, VGA_SCREEN_ROWS
        sub     ax, cx
        jbe     L18E47
        cmp     ax, CURSOR_SIZE + 1
        js      L18DD3
        mov     ax, CURSOR_SIZE
L18DD3:
        mov     word ptr dcs_rows, ax

        ; AH = x's plane as a map mask bit: SC_MAP_PLANE0 shifted left x mod 4 times
        mov     ax, bx
        mov     ah, SC_MAP_PLANE0
        and     al, VGA_PLANES - 1
        je      L18DE6
        mov     cl, al
        xor     ch, ch
L18DE2:
        shl     ah, 1
        loop    L18DE2

        ; Select the map mask register, for the planes' writes below
L18DE6:
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; DX = x's byte in each plane
        mov     dx, bx
        shr     dx, 1
        shr     dx, 1

        ; Columns: CURSOR_SIZE, or those left before the screen's right edge; none if x is off it
        mov     cx, VGA_SCREEN_COLUMNS
        sub     cx, bx
        jbe     L18E47
        cmp     cx, CURSOR_SIZE + 1
        js      L18E01
        mov     cx, CURSOR_SIZE

        ; BL = columns left, BH = rows; DS:SI = the image
L18E01:
        mov     bl, cl
        mov     bh, byte ptr dcs_rows
        mov     si, 0
        mov     cx, word ptr dcs_image
        mov     ds, cx

        ; Each column: write only to its plane (AH), DX kept in DI meanwhile
L18E0E:
        mov     di, dx
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Its pixels from the top, skipping colour 0
        mov     cl, bh
        xor     ch, ch
L18E1C:
        lodsb
        cmp     al, 0
        jne     L18E29
        add     di, VGA_ROW_BYTES
        loop    L18E1C
        jmp     short L18E2F
        db      90h                                     ; nop: TASM's room for a near jump
L18E29:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L18E1C

        ; Skip the image's rows below the screen; stop after the last column
L18E2F:
        mov     cl, CURSOR_SIZE
        sub     cl, bh
        xor     ch, ch
        add     si, cx
        dec     bl
        je      L18E47

        ; Next column: the next plane, past plane 3 plane 0 of the next byte
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L18E45
        inc     dx
        mov     ah, SC_MAP_PLANE0
L18E45:
        jmp     short L18E0E
L18E47:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Cursor_Shape_Shown_Page ENDP

; Stack slots of Draw_Cursor_Shape_Back_Page, after its push bp; mov bp, sp; sub sp, 4
dcb_image       EQU     <[bp-2]>                ; local: segment of the shape's image (word)
dcb_rows        EQU     <[bp-4]>                ; local: rows drawn (word, read as a byte)

; void far Draw_Cursor_Shape_Back_Page(void), with its arguments in registers
;
; As Draw_Cursor_Shape_Shown_Page, but draws on the back page (1 - shown_page).
;
; DX: the shape, from 1; 0 draws nothing.
; BX: x of the cursor's left edge.
; CX: y of its top row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK and the map mask at the last plane drawn; saves ES, DS, SI and DI.
_Draw_Cursor_Shape_Back_Page PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    ds
        push    si
        push    di
        mov     ax, DGROUP
        mov     ds, ax

        ; Shape 0: nothing to draw
        cmp     dx, 0
        jne     L18E6B
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret

        ; The shape's image: 256 bytes, 16 paragraphs, per shape from cursor_shapes_seg
L18E6B:
        dec     dx
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        add     dx, word ptr _cursor_shapes_seg
        mov     word ptr dcb_image, dx

        ; ES = the back page from row y on: VGA_SEGMENT + (1 - shown_page) * VGA_PAGE_PARAS
        ; + y * 5 paragraphs (VGA_ROW_BYTES bytes a row)
        mov     dx, cx
        shl     dx, 1
        shl     dx, 1
        add     dx, cx
        mov     ax, 1
        sub     ax, word ptr _shown_page
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, VGA_SEGMENT
        add     ax, dx
        mov     es, ax

        ; Rows: CURSOR_SIZE, or those left above the screen's bottom; none if y is off it
        mov     ax, VGA_SCREEN_ROWS
        sub     ax, cx
        jbe     L18F1C
        cmp     ax, CURSOR_SIZE + 1
        js      L18EA8
        mov     ax, CURSOR_SIZE
L18EA8:
        mov     word ptr dcb_rows, ax

        ; AH = x's plane as a map mask bit: SC_MAP_PLANE0 shifted left x mod 4 times
        mov     ax, bx
        mov     ah, SC_MAP_PLANE0
        and     al, VGA_PLANES - 1
        je      L18EBB
        mov     cl, al
        xor     ch, ch
L18EB7:
        shl     ah, 1
        loop    L18EB7

        ; Select the map mask register, for the planes' writes below
L18EBB:
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; DX = x's byte in each plane
        mov     dx, bx
        shr     dx, 1
        shr     dx, 1

        ; Columns: CURSOR_SIZE, or those left before the screen's right edge; none if x is off it
        mov     cx, VGA_SCREEN_COLUMNS
        sub     cx, bx
        jbe     L18F1C
        cmp     cx, CURSOR_SIZE + 1
        js      L18ED6
        mov     cx, CURSOR_SIZE

        ; BL = columns left, BH = rows; DS:SI = the image
L18ED6:
        mov     bl, cl
        mov     bh, byte ptr dcb_rows
        mov     si, 0
        mov     cx, word ptr dcb_image
        mov     ds, cx

        ; Each column: write only to its plane (AH), DX kept in DI meanwhile
L18EE3:
        mov     di, dx
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Its pixels from the top, skipping colour 0
        mov     cl, bh
        xor     ch, ch
L18EF1:
        lodsb
        cmp     al, 0
        jne     L18EFE
        add     di, VGA_ROW_BYTES
        loop    L18EF1
        jmp     short L18F04
        db      90h                                     ; nop: TASM's room for a near jump
L18EFE:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L18EF1

        ; Skip the image's rows below the screen; stop after the last column
L18F04:
        mov     cl, CURSOR_SIZE
        sub     cl, bh
        xor     ch, ch
        add     si, cx
        dec     bl
        je      L18F1C

        ; Next column: the next plane, past plane 3 plane 0 of the next byte
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L18F1A
        inc     dx
        mov     ah, SC_MAP_PLANE0
L18F1A:
        jmp     short L18EE3
L18F1C:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Cursor_Shape_Back_Page ENDP

; The recorder. Its buffer, at segment recorder_buffer_seg, holds recorder_max_entries entries (n): the x words of all at
; offset 0, their y bytes at 2n and their button bytes at 3n; an x of FFFFh ends the recording.
; record_offset and playback_offset count in bytes of the x words (2 per entry). These routines expect
; DS = DGROUP.

; void far Clear_Recorder_Buffer(void)
;
; Empties the recorder's buffer, filling its 4n bytes with FFFFh, and sets the record and play
; positions (record_offset, playback_offset) to the start. Changes AX, CX, DI and ES, which it does not
; save although C keeps a register variable in DI, and the flags.
_Clear_Recorder_Buffer PROC FAR
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     ax, 0FFFFh
        mov     di, 0
        mov     cx, word ptr _recorder_max_entries
        shl     cx, 1
L18F35:
        stosw
        loop    L18F35
        mov     ax, 0
        mov     word ptr _record_offset, ax
        mov     word ptr _playback_offset, ax
        ret
_Clear_Recorder_Buffer ENDP

; void far Rewind_Playback(void)
;
; Rewinds playback to the recording's start (playback_offset = 0). Changes nothing else.
_Rewind_Playback PROC FAR
        mov     word ptr _playback_offset, 0
        ret
_Rewind_Playback ENDP

; void far Start_Recorder(void)
;
; Starts the recorder, recording or playing back (recorder_running = 1). Changes nothing else.
_Start_Recorder PROC FAR
        mov     word ptr _recorder_running, 1
        ret
_Start_Recorder ENDP

; void far Stop_Recorder(void)
;
; Stops the recorder (recorder_running = 0), first writing the end mark FFFFh unless the
; buffer is full. It writes it at byte record_offset / 2, the entry count, rather than at record_offset, so the
; mark lands after the last entry only when none was recorded. Changes AX, BX, DI and ES, which
; it does not save, and the flags.
_Stop_Recorder PROC FAR
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     ax, 0FFFFh
        mov     di, word ptr _record_offset
        shr     di, 1
        mov     bx, word ptr _recorder_max_entries
        cmp     di, bx
        je      L18F67
        stosw
L18F67:
        mov     word ptr _recorder_running, 0
        ret
_Stop_Recorder ENDP

; int far Find_Recording_End(void)
;
; After a recording is loaded, finds its end: sets record_offset to the byte offset of the
; first x of FFFFh, or 2n if there is none, and returns it in AX. Changes BX and the flags; saves
; ES, DS, SI and DI. After its ret lie two instructions that nothing reaches, which would return
; recorder_running (the recorder running).
_Find_Recording_End PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     word ptr _record_offset, 0
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     ax, 0FFFFh
        xor     di, di
        mov     bx, word ptr _recorder_max_entries
        shl     bx, 1
        jmp     short L18F8D
        db      90h
L18F8B:
        inc     di
        inc     di
L18F8D:
        cmp     word ptr es:[di], ax
        je      L18F96
        cmp     di, bx
        jne     L18F8B
L18F96:
        mov     word ptr _record_offset, di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
        mov     ax, word ptr _recorder_running
        retf
_Find_Recording_End ENDP

; void far Unused_Record_Pointer_Entry(int x, int y, int buttons)
;
; Records the pointer's point and buttons as an entry, x [bp+6], y [bp+8] and buttons [bp+0Ah]
; (low bytes of the last two), at record_offset and advances it; with the buffer full it stops the
; recorder instead (Stop_Recorder). Nothing in the three executables calls it. Changes AX, CX, and BX
; when full, and the flags; saves DS, ES, SI and DI.
_Unused_Record_Pointer_Entry PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    es
        push    si
        push    di
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     si, word ptr _record_offset
        mov     cx, word ptr _recorder_max_entries
        shl     cx, 1
        cmp     si, cx
        jne     L18FC9
        call    _Stop_Recorder
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     bp
        ret
L18FC9:
        mov     di, si
        shr     di, 1
        add     di, cx
        mov     ax, word ptr [bp+6]
        mov     word ptr es:[si], ax
        mov     ax, word ptr [bp+8]
        xor     ah, ah
        mov     byte ptr es:[di], al
        mov     ax, word ptr [bp+0Ah]
        add     di, word ptr _recorder_max_entries
        mov     byte ptr es:[di], al
        inc     si
        inc     si
        mov     word ptr _record_offset, si
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     bp
        ret
_Unused_Record_Pointer_Entry ENDP

; void far Unused_Play_Back_Mouse_Entry(void)
;
; Game logic: plays back the entry at playback_offset and advances it: records its click (Set_Click, the
; click dropped again with no buttons, Take_Click), moves the pointer there (Set_Pointer_Position) and
; redraws the cursor on the shown page (Set_Cursor_For_Point, Restore_Under_Cursor, Save_Under_Cursor, Draw_Cursor_Shown_Page). At the end
; of the recording (playback_offset reaching record_offset, or an x of FFFFh) it stops the recorder instead
; (Stop_Recorder). Changes AX, BX, CX, DX and the flags; saves DS, ES, SI and DI.
_Unused_Play_Back_Mouse_Entry PROC FAR
        push    ds
        push    es
        push    si
        push    di
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     si, word ptr _playback_offset
        mov     ax, word ptr _record_offset
        cmp     ax, si
        jne     L19010
L19007:
        call    _Stop_Recorder
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
L19010:
        mov     cx, word ptr _recorder_max_entries
        shl     cx, 1
        mov     di, si
        shr     di, 1
        add     di, cx
        xor     bx, bx
        mov     ax, word ptr es:[si]
        cmp     ax, 0FFFFh
        je      L19007
        mov     bl, byte ptr es:[di]
        xor     cx, cx
        add     di, word ptr _recorder_max_entries
        mov     cl, byte ptr es:[di]
        push    cx                      ; buttons
        push    bx                      ; y
        push    ax                      ; x
        call    _Set_Click
        cmp     cl, 0
        jne     L19042
        call    _Take_Click
L19042:
        call    _Set_Pointer_Position
        mov     ax, word ptr _mouse_region_count
        cmp     ax, 2
        jb      L19052
        call    _Set_Cursor_For_Point
L19052:
        call    _Restore_Under_Cursor
        call    _Save_Under_Cursor
        call    _Draw_Cursor_Shown_Page
        add     sp, 6
        inc     si
        inc     si
        mov     word ptr _playback_offset, si
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_Unused_Play_Back_Mouse_Entry ENDP

MOUSE_TEXT ENDS
        END
