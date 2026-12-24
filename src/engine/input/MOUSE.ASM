; Segment at file offset 0x18190, written in assembly (ASSEMBLY.md: files written in assembly).
; The mouse and the keyboard: the mouse driver's setup and its event handler, which moves the
; game's own cursor on the unchained 320x200 screen; the cursor's shape by screen region, the
; saving and restoring of the background under it and its drawing; the pointer and click state;
; BIOS keystrokes turned into the game's key codes; and a recorder that stores the pointer's
; positions and clicks in a buffer and plays them back.
;
; The driver does not draw the cursor (none is shown in a mode it knows nothing of); the handler
; Mouse_Event_Handler draws it, a 16x16 shape from cursor_shapes_seg, on the shown page shown_page, while
; cursor_drawing_on allows.

        INCLUDE HARDWARE.INC
        INCLUDE TYPES.INC

; The game's numbers for its cursor
CURSOR_SIZE     EQU     16      ; cursor shapes are 16x16 pixels, column by column, 256 bytes,
                                ; colour 0 transparent
CURSOR_SAVE_WORDS EQU   3       ; words per plane row saved under the cursor: 24 pixels, enough
                                ; for 16 at any x mod 4
CURSOR_BACKGROUND_WORDS EQU 600 ; words of a saved background (cursor_background): its 3-word
                                ; header and at most 4 planes x 3 words x 16 rows, with room to spare

; The recorder's end mark
RECORDER_END    EQU     0FFFFh  ; an entry's x word: the recording ends before this entry

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _shown_page:WORD                    ; screen page shown, 0 or 1
        EXTRN   _cursor_shapes_seg:WORD                    ; segment of the 16 cursor shapes, 16 paragraphs each
        PUBLIC  _cursor_shape, _prev_cursor_shape
        PUBLIC  _cursor_drawing_on, _mouse_installed, _mouse_assumed, _pointer_x, _pointer_y
        PUBLIC  _mouse_region_count, _click_waiting, _last_click_x, _last_click_y, _last_click_buttons
        PUBLIC  _click_point_waiting, _mouse_handler_busy, _background_saved_once, _kept_pointer_x, _kept_pointer_y
        PUBLIC  _region_hotspot, _kept_cursor_drawing_on, _cur_mouse_regions, _cursor_background
        PUBLIC  _back_page_cursor_background
        PUBLIC  _record_offset, _playback_offset, _recorder_running, _recorder_buffer_seg, _recorder_max_entries
_cursor_shape dw      0               ; cursor shape: its number in cursor_shapes_seg from 1, 0 for none
_prev_cursor_shape dw      0               ; the shape before the last Set_Cursor_For_Point: nonzero if a
                                           ; background is saved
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
_kept_cursor_drawing_on dw      0               ; cursor_drawing_on kept while Hold_Cursor_Drawing holds the
                                                ; handler's drawing off
_cur_mouse_regions dw      0               ; near pointer to the cursor regions (Mouse_Region, 12 bytes each)
_cursor_background dw      CURSOR_BACKGROUND_WORDS dup (0) ; background under the cursor on the shown page:
                                                           ; offset of its
                                ; top-left byte, words per row, rows; then for each plane 0-3, for
                                ; each word column, its rows' words
                                ; the same for the back page (Save_Back_Page_Under_Cursor)
_back_page_cursor_background dw      CURSOR_BACKGROUND_WORDS dup (0)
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
        PUBLIC  _Mouse_Moves_And_Clicks, _Mouse_Event_Handler, _Hold_Cursor_Drawing, _Resume_Cursor_Drawing
        PUBLIC  _Unused_Mouse_Present
        PUBLIC  _Key_Waiting, _Read_Game_Key, _Get_Pointer_X, _Get_Pointer_Y, _Set_Pointer_Position
        PUBLIC  _Set_Mouse_Driver_Position, _Get_Last_Click_X, _Get_Last_Click_Y, _Get_Last_Click_Buttons, _Take_Click
        PUBLIC  _Take_Click_Point, _Set_Click_Point, _Set_Click, _Set_Click_If_Button_Down, _Save_Under_Cursor
        PUBLIC  _Save_Back_Page_Under_Cursor, _Save_Under_Cursor_Always, _Copy_Back_Page_Under_Cursor
        PUBLIC  _Restore_Under_Cursor, _Restore_Back_Page_Under_Cursor
        PUBLIC  _Unused_Restore_Cursor_Bg_Page_2, _Draw_Cursor_Shown_Page, _Draw_Cursor_Back_Page
        PUBLIC  _Draw_Cursor_Shape_Shown_Page, _Draw_Cursor_Shape_Back_Page
        PUBLIC  _Clear_Recorder_Buffer, _Rewind_Playback, _Start_Recorder, _Stop_Recorder, _Find_Recording_End
        PUBLIC  _Unused_Record_Pointer_Entry, _Unused_Play_Back_Mouse_Entry

; Read_Game_Key's table of Alt+letter keystrokes, read through CS: each entry the BIOS keystroke word
; (scan code, ASCII 0) and the game's key code for it, A0h to B9h for Alt+A to Alt+Z
alt_key_table LABEL WORD
        dw      KEY_ALT_A, 0A0h, KEY_ALT_B, 0A1h
        dw      KEY_ALT_C, 0A2h, KEY_ALT_D, 0A3h
        dw      KEY_ALT_E, 0A4h, KEY_ALT_F, 0A5h
        dw      KEY_ALT_G, 0A6h, KEY_ALT_H, 0A7h
        dw      KEY_ALT_I, 0A8h, KEY_ALT_J, 0A9h
        dw      KEY_ALT_K, 0AAh, KEY_ALT_L, 0ABh
        dw      KEY_ALT_M, 0ACh, KEY_ALT_N, 0ADh
        dw      KEY_ALT_O, 0AEh, KEY_ALT_P, 0AFh
        dw      KEY_ALT_Q, 0B0h, KEY_ALT_R, 0B1h
        dw      KEY_ALT_S, 0B2h, KEY_ALT_T, 0B3h
        dw      KEY_ALT_U, 0B4h, KEY_ALT_V, 0B5h
        dw      KEY_ALT_W, 0B6h, KEY_ALT_X, 0B7h
        dw      KEY_ALT_Y, 0B8h
alt_key_last LABEL WORD                                 ; the last entry
        dw      KEY_ALT_Z, 0B9h

; void far Set_Mouse_Regions(int count, struct Mouse_Region *regions)
;
; Sets the screen's cursor regions, which pick the cursor's shape by where the pointer is.
;
; count records at regions become the cursor regions (mouse_region_count, cur_mouse_regions),
; each a shape, a hotspot and a rectangle; region 0 is the default. Starts with the shape and
; hotspot (cursor_shape, region_hotspot) of the last region whose rectangle begins at 0,0, or of
; region 0. count must be at least 1.
;
; count: the number of regions; regions: near pointer to the first.
;
; Returns the shape in AX. Changes BX, CX, DX and the flags; saves DS.
_Set_Mouse_Regions PROC FAR
        ARG     count:WORD, regions:WORD
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; Keep the count and the table; one region alone: it is the one
        mov     cx, count
        mov     word ptr _mouse_region_count, cx
        sub     ax, ax
        mov     bx, regions
        mov     word ptr _cur_mouse_regions, bx
        dec     cx
        je      smr_found

        ; BX = the last region; CX = the regions above region 0
        mov     dx, cx
        mov     ax, size Mouse_Region
        mul     dx
        add     bx, ax

        ; From the last region down to region 1, stop at one whose rectangle begins at 0,0;
        ; none: region 0
smr_next_region:
        sub     ax, ax
        cmp     ax, word ptr [bx].Mouse_Region_x1
        jne     smr_not_origin
        cmp     ax, word ptr [bx].Mouse_Region_y1
        je      smr_found
smr_not_origin:
        sub     bx, size Mouse_Region
        loop    smr_next_region

        ; Its hotspot and shape are the cursor's
smr_found:
        mov     ax, word ptr [bx].Mouse_Region_hotspot
        mov     word ptr _region_hotspot, ax
        mov     ax, word ptr [bx].Mouse_Region_cursor
        mov     word ptr _cursor_shape, ax
        pop     ds
        pop     bp
        ret
_Set_Mouse_Regions ENDP

; void far Set_Cursor_For_Point(unsigned x, unsigned y)
;
; Picks the cursor's shape for the point (x, y) from the cursor regions.
;
; Keeps the old shape in prev_cursor_shape, then takes the shape and hotspot (cursor_shape,
; region_hotspot) of the last region whose rectangle holds the point (compared unsigned, edges
; included), or of region 0.
;
; x, y: the point, in screen pixels.
;
; Returns the shape in AX. Changes BX, CX, DX and the flags; saves DS and ES.
_Set_Cursor_For_Point PROC FAR
        ARG     x:WORD, y:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    es
        mov     ax, DGROUP
        mov     ds, ax
        mov     es, ax

        ; The shape before, which tells the restore routines whether a background is saved
        mov     ax, word ptr _cursor_shape
        mov     word ptr _prev_cursor_shape, ax

        ; One region alone: it is the one. Else BX = the last region, CX = the regions above 0
        mov     bx, word ptr _cur_mouse_regions
        mov     cx, word ptr _mouse_region_count
        dec     cx
        je      scp_found
        mov     dx, cx
        mov     ax, size Mouse_Region
        mul     dx
        add     bx, ax

        ; From the last region down to region 1, stop at one with x1 <= x <= x2 and
        ; y1 <= y <= y2; none: region 0
scp_next_region:
        mov     ax, word ptr [bx].Mouse_Region_x1
        cmp     x, ax
        jb      scp_outside
        mov     ax, word ptr [bx].Mouse_Region_y1
        cmp     y, ax
        jb      scp_outside
        mov     ax, word ptr [bx].Mouse_Region_x2
        cmp     ax, x
        jb      scp_outside
        mov     ax, word ptr [bx].Mouse_Region_y2
        cmp     ax, y
        jae     scp_found
scp_outside:
        sub     bx, size Mouse_Region
        loop    scp_next_region

        ; Its hotspot and shape are the cursor's
scp_found:
        mov     ax, word ptr [bx].Mouse_Region_hotspot
        mov     word ptr _region_hotspot, ax
        mov     ax, word ptr [bx].Mouse_Region_cursor
        mov     word ptr _cursor_shape, ax
        pop     es
        pop     ds
        pop     bp
        ret
_Set_Cursor_For_Point ENDP

; int far Get_Cursor_Shape()
;
; Returns the cursor's shape (cursor_shape), 0 for none.
;
; Takes no arguments (Get_Keyboard_Input passes two, which it does not read). Returns the shape in
; AX. Changes nothing else; saves DS.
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
; Returns the cursor's hotspot (region_hotspot), the hotspot of the region that gave its shape.
;
; Takes no arguments. Returns the hotspot in AX. Changes nothing else; saves DS.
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
        ; LATENT BUG: without a mouse, a mouse button would always seem held down. AX still
        ; holds DGROUP's segment, not 0; the game calls Mouse_Buttons only with a mouse
        ; (mouse_input set), but for Unused_Pause_Ticks_Or_Input, which nothing calls.
        cmp     word ptr _mouse_installed, 0
        je      mb_done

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
mb_done:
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
wmbu_poll:
        mov     ax, MOUSE_GET_STATE
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0
        cli
        int     INT_MOUSE
        sti
        and     bx, MOUSE_BUTTON_LEFT OR MOUSE_BUTTON_RIGHT
        jne     wmbu_poll

        ; Return 0, the buttons now up
        mov     ax, bx
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Wait_Mouse_Buttons_Up ENDP

; int far Init_Mouse(void)
;
; Sets up the mouse: resets the driver and, if there is one, marks it present (mouse_installed), takes the
; pointer's position from where Shutdown_Mouse kept it (kept_pointer_x, kept_pointer_y; the game's copy only, the
; driver's pointer is not moved), keeps the pointer on the 320x200 screen, waits
; for the buttons to be released and installs Mouse_Event_Handler as the handler of pointer moves, with
; the cursor drawing off (cursor_drawing_on) and no click waiting. Expects DS = DGROUP.
;
; Takes no arguments. unused_slot, at [bp-2]: a word of stack it reserves and never uses.
; Returns AX = -1 (FFFFh) if a mouse driver is installed, 0 if not. Changes
; BX, CX, DX and the flags, and leaves interrupts enabled; saves SI, DI, ES and DS.
_Init_Mouse PROC FAR
        LOCAL   unused_slot:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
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
        jne     im_driver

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
im_driver:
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
; Sets mouse_assumed, so that Unused_Mouse_Present reports a mouse although none is installed.
;
; Takes no arguments, returns nothing. Changes AX; saves DS.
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
        je      sm_absent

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
sm_absent:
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
        je      mmo_done

        ; Exchange the handler for Mouse_Event_Handler on moves; the old one, returned, is dropped
        cli
        mov     ax, seg _Mouse_Event_Handler
        mov     es, ax
        mov     ax, MOUSE_SWAP_HANDLER
        mov     cx, MOUSE_EV_MOVE
        mov     dx, offset _Mouse_Event_Handler
        int     INT_MOUSE

        ; The handler draws the cursor from now on (AX = -1 is overwritten at once)
        mov     ax, 0FFFFh
        mov     word ptr _cursor_drawing_on, 1

        ; Read the driver's state (unused)
        mov     ax, MOUSE_GET_STATE
        int     INT_MOUSE
        sti
mmo_done:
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
        je      mmac_done

        ; Exchange the handler for Mouse_Event_Handler on moves and presses
        cli
        mov     ax, seg _Mouse_Event_Handler
        mov     es, ax
        mov     ax, MOUSE_SWAP_HANDLER
        mov     cx, MOUSE_EV_MOVE OR MOUSE_EV_LEFT_DOWN OR MOUSE_EV_RIGHT_DOWN OR MOUSE_EV_MIDDLE_DOWN
        mov     dx, offset _Mouse_Event_Handler
        int     INT_MOUSE

        ; The handler draws the cursor from now on (AX = -1 is overwritten at once)
        mov     ax, 0FFFFh
        mov     word ptr _cursor_drawing_on, 1

        ; Read the driver's state (unused)
        mov     ax, MOUSE_GET_STATE
        int     INT_MOUSE
        sti
mmac_done:
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Mouse_Moves_And_Clicks ENDP

; void far Mouse_Event_Handler(void)
;
; The mouse event handler, which the driver far calls (MOUSE_SET_HANDLER, MOUSE_SWAP_HANDLER) with
; AX = the events (MOUSE_EV_*), BX = the buttons down, CX = x in half pixels (0-638) and DX = y.
;
; Stores the pointer's position (pointer_x, pointer_y). Unless it is already running (mouse_handler_busy), it
; records the buttons as a click if any is down (Set_Click_If_Button_Down) and, while cursor_drawing_on
; allows, moves the cursor on the shown page: picks the shape for the new point if there are several regions
; (Set_Cursor_For_Point), puts back the background under the old cursor (Restore_Under_Cursor), saves the background
; under the new one (Save_Under_Cursor) and draws it (Draw_Cursor_Shown_Page). Around the drawing it saves the VGA
; registers that these change, sets the bit mask so that CPU writes go through whole, and
; restores them; it leaves the sequencer's index at SC_MAP_MASK.
;
; The VGA registers of the code it broke into, each in the low byte of a local: map_mask (the
; sequencer's map mask), read_map and bit_mask (the graphics controller's) and gc_index (the
; graphics controller's index); unused_slot, at [bp-2], it never uses.
;
; Returns nothing. Runs with interrupts off and returns with them enabled; saves every register.
_Mouse_Event_Handler PROC FAR
        LOCAL   unused_slot:WORD, map_mask:WORD, read_map:WORD, bit_mask:WORD, gc_index:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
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
        je      meh_not_busy
        jmp     near ptr meh_leave
meh_not_busy:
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
        jne     meh_draw
        jmp     near ptr meh_done

        ; No drawing from within while this one draws; BX = y, as DX is wanted for the ports
meh_draw:
        mov     word ptr _cursor_drawing_on, 0
        mov     bx, dx

        ; Save the map mask, the graphics controller's index, its read map and its bit mask
        mov     dx, SC_INDEX
        mov     ax, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
        in      al, dx
        mov     map_mask, ax
        mov     dx, GC_INDEX
        in      al, dx
        mov     gc_index, ax
        mov     ax, GC_READ_MAP
        out     dx, al
        inc     dx                                      ; GC_DATA
        in      al, dx
        mov     read_map, ax
        mov     dx, GC_INDEX
        mov     ax, GC_BIT_MASK
        out     dx, al
        inc     dx                                      ; GC_DATA
        in      al, dx
        mov     bit_mask, ax

        ; Every bit of a CPU write reaches the planes
        mov     al, GC_BM_CPU
        out     dx, al

        ; Move the cursor to (x, y), the arguments of all four calls: the shape for the point, if
        ; regions differ, the old background back, the new one saved, the cursor drawn
        push    bx
        push    cx
        mov     ax, word ptr _mouse_region_count
        cmp     ax, 2
        jb      meh_shape_known
        call    _Set_Cursor_For_Point
meh_shape_known:
        call    far ptr _Restore_Under_Cursor
        call    far ptr _Save_Under_Cursor
        call    far ptr _Draw_Cursor_Shown_Page
        add     sp, 4

        ; Restore the map mask, the read map, the bit mask and the graphics controller's index
        mov     dx, SC_INDEX
        mov     ax, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
        mov     ax, map_mask
        out     dx, al
        mov     dx, GC_INDEX
        mov     ax, GC_READ_MAP
        out     dx, al
        inc     dx                                      ; GC_DATA
        mov     ax, read_map
        out     dx, al
        mov     dx, GC_INDEX
        mov     ax, GC_BIT_MASK
        out     dx, al
        inc     dx                                      ; GC_DATA
        mov     ax, bit_mask
        out     dx, al
        mov     dx, GC_INDEX
        mov     ax, gc_index
        out     dx, al

        ; Cursor drawing back on
        mov     word ptr _cursor_drawing_on, 1

        ; The interrupted code's registers back; the handler free to run again
meh_done:
        pop     dx
        pop     cx
        pop     bx
        pop     es
        pop     di
        pop     si
        mov     word ptr _mouse_handler_busy, 0
meh_leave:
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
; Holds the mouse handler's cursor drawing off until Resume_Cursor_Drawing.
;
; Keeps cursor_drawing_on in kept_cursor_drawing_on and clears it. Holds do not nest: one inside
; another keeps 0, so the outer Resume_Cursor_Drawing leaves the drawing off until
; Mouse_Moves_Only or Mouse_Moves_And_Clicks turns it on again (Key_Waiting holds it while
; Edit_Text_Entry does).
;
; Takes no arguments, returns nothing. Changes only the flags; saves BX and DS.
_Hold_Cursor_Drawing PROC FAR
        push    ds
        push    bx
        mov     bx, DGROUP
        mov     ds, bx

        ; Keep the drawing's state for Resume_Cursor_Drawing, then turn the drawing off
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
; cursor_drawing_on).
;
; Takes no arguments, returns nothing. Changes only the flags; saves BX and DS.
_Resume_Cursor_Drawing PROC FAR
        push    ds
        push    bx
        mov     bx, DGROUP
        mov     ds, bx

        ; The drawing back on, or off, as it was at the hold
        mov     bx, word ptr _kept_cursor_drawing_on
        mov     word ptr _cursor_drawing_on, bx
        pop     bx
        pop     ds
        ret
_Resume_Cursor_Drawing ENDP

; int far Unused_Mouse_Present(void)
;
; Returns whether there is a mouse: mouse_installed if set, else mouse_assumed (Assume_Mouse).
; Nothing in the three executables calls it.
;
; Takes no arguments. Returns the flag in AX, nonzero for a mouse. Changes the flags; saves DS.
_Unused_Mouse_Present PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; A driver: mouse_installed's nonzero value
        mov     ax, word ptr _mouse_installed
        cmp     ax, 0
        je      ump_none
        pop     ds
        ret

        ; None: whether one is assumed
ump_none:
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
        je      kw_none

        ; One waits: return 1
        mov     ax, 1
        call    _Resume_Cursor_Drawing
        pop     es
        pop     ds
        ret

        ; None: return 0
kw_none:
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
;   A0h-B9h Alt+A to Alt+Z (table alt_key_table); 0 for '*' on the 8 key; any other keystroke as the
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

        ; Each case below compares the whole keystroke word, or the scan code (AH) alone for
        ; the keypad, and returns the game's code for a match; else it falls to the next case

        ; Esc: 1Bh, its ASCII
        cmp     ax, KEY_ESC
        jne     rgk_grey_left
        mov     ax, 1Bh
        pop     ds
        pop     es
        ret

        ; The grey arrow and editing keys: 1 to 0Ah
rgk_grey_left:
        cmp     ax, KEY_GREY_LEFT                       ; grey Left: 1
        jne     rgk_grey_right
        mov     ax, 1
        pop     ds
        pop     es
        ret
rgk_grey_right:
        cmp     ax, KEY_GREY_RIGHT                      ; grey Right: 2
        jne     rgk_grey_up
        mov     ax, 2
        pop     ds
        pop     es
        ret
rgk_grey_up:
        cmp     ax, KEY_GREY_UP                         ; grey Up: 3
        jne     rgk_grey_down
        mov     ax, 3
        pop     ds
        pop     es
        ret
rgk_grey_down:
        cmp     ax, KEY_GREY_DOWN                       ; grey Down: 4
        jne     rgk_grey_pgup
        mov     ax, 4
        pop     ds
        pop     es
        ret
rgk_grey_pgup:
        cmp     ax, KEY_GREY_PGUP                       ; grey PgUp: 5
        jne     rgk_grey_pgdn
        mov     ax, 5
        pop     ds
        pop     es
        ret
rgk_grey_pgdn:
        cmp     ax, KEY_GREY_PGDN                       ; grey PgDn: 6
        jne     rgk_grey_home
        mov     ax, 6
        pop     ds
        pop     es
        ret
rgk_grey_home:
        cmp     ax, KEY_GREY_HOME                       ; grey Home: 7
        jne     rgk_grey_end
        mov     ax, 7
        pop     ds
        pop     es
        ret
rgk_grey_end:
        cmp     ax, KEY_GREY_END                        ; grey End: 8
        jne     rgk_grey_ins
        mov     ax, 8
        pop     ds
        pop     es
        ret
rgk_grey_ins:
        cmp     ax, KEY_GREY_INS                        ; grey Ins: 9
        jne     rgk_grey_del
        mov     ax, 9
        pop     ds
        pop     es
        ret
rgk_grey_del:
        cmp     ax, KEY_GREY_DEL                        ; grey Del: 0Ah
        jne     rgk_backspace
        mov     ax, 0Ah
        pop     ds
        pop     es
        ret

        ; Backspace, Enter and Tab: 0Bh to 0Dh
rgk_backspace:
        cmp     ax, KEY_BACKSPACE                       ; Backspace: 0Bh
        jne     rgk_enter
        mov     ax, 0Bh
        pop     ds
        pop     es
        ret
rgk_enter:
        cmp     ax, KEY_ENTER                           ; the main Enter: 0Ch
        jne     rgk_tab
        mov     ax, 0Ch
        pop     ds
        pop     es
        ret
rgk_tab:
        cmp     ax, KEY_TAB                             ; Tab: 0Dh
        jne     rgk_f1
        mov     ax, 0Dh
        pop     ds
        pop     es
        ret

        ; F1 to F10: 0Eh to 17h
rgk_f1:
        cmp     ax, KEY_F1                              ; F1: 0Eh
        jne     rgk_f2
        mov     ax, 0Eh
        pop     ds
        pop     es
        ret
rgk_f2:
        cmp     ax, KEY_F2                              ; F2: 0Fh
        jne     rgk_f3
        mov     ax, 0Fh
        pop     ds
        pop     es
        ret
rgk_f3:
        cmp     ax, KEY_F3                              ; F3: 10h
        jne     rgk_f4
        mov     ax, 10h
        pop     ds
        pop     es
        ret
rgk_f4:
        cmp     ax, KEY_F4                              ; F4: 11h
        jne     rgk_f5
        mov     ax, 11h
        pop     ds
        pop     es
        ret
rgk_f5:
        cmp     ax, KEY_F5                              ; F5: 12h
        jne     rgk_f6
        mov     ax, 12h
        pop     ds
        pop     es
        ret
rgk_f6:
        cmp     ax, KEY_F6                              ; F6: 13h
        jne     rgk_f7
        mov     ax, 13h
        pop     ds
        pop     es
        ret
rgk_f7:
        cmp     ax, KEY_F7                              ; F7: 14h
        jne     rgk_f8
        mov     ax, 14h
        pop     ds
        pop     es
        ret
rgk_f8:
        cmp     ax, KEY_F8                              ; F8: 15h
        jne     rgk_f9
        mov     ax, 15h
        pop     ds
        pop     es
        ret
rgk_f9:
        cmp     ax, KEY_F9                              ; F9: 16h
        jne     rgk_f10
        mov     ax, 16h
        pop     ds
        pop     es
        ret
rgk_f10:
        cmp     ax, KEY_F10                             ; F10: 17h
        jne     rgk_keypad_7
        mov     ax, 17h
        pop     ds
        pop     es
        ret

        ; The keypad by scan code alone, whether Num Lock is on or off (the grey keys, with the
        ; same scan codes, were taken above): the diagonals 7, 9, 1, 3
rgk_keypad_7:
        cmp     ah, SCAN_HOME                           ; keypad 7 or Home: 1Ah
        jne     rgk_keypad_9
        mov     ax, 1Ah
        pop     ds
        pop     es
        ret
rgk_keypad_9:
        cmp     ah, SCAN_PGUP                           ; keypad 9 or PgUp: 19h
        jne     rgk_keypad_1
        mov     ax, 19h
        pop     ds
        pop     es
        ret
rgk_keypad_1:
        cmp     ah, SCAN_END                            ; keypad 1 or End: 1Ch
        jne     rgk_keypad_3
        mov     ax, 1Ch
        pop     ds
        pop     es
        ret
rgk_keypad_3:
        cmp     ah, SCAN_PGDN                           ; keypad 3 or PgDn: 1Dh
        jne     rgk_keypad_8
        mov     ax, 1Dh
        pop     ds
        pop     es
        ret

        ; ... the keypad's arrows 8, 2, 4, 6, as the grey arrows
rgk_keypad_8:
        cmp     ah, SCAN_UP                             ; keypad 8 or Up: 3
        jne     rgk_keypad_2
        mov     ax, 3
        pop     ds
        pop     es
        ret
rgk_keypad_2:
        cmp     ah, SCAN_DOWN                           ; keypad 2 or Down: 4
        jne     rgk_keypad_4
        mov     ax, 4
        pop     ds
        pop     es
        ret
rgk_keypad_4:
        cmp     ah, SCAN_LEFT                           ; keypad 4 or Left: 1
        jne     rgk_keypad_6
        mov     ax, 1
        pop     ds
        pop     es
        ret
rgk_keypad_6:
        cmp     ah, SCAN_RIGHT                          ; keypad 6 or Right: 2
        jne     rgk_keypad_plus
        mov     ax, 2
        pop     ds
        pop     es
        ret

        ; ... the keypad's + and - as their ASCII, and its 5
rgk_keypad_plus:
        cmp     ah, SCAN_KEYPAD_PLUS                    ; keypad +: '+' (2Bh)
        jne     rgk_keypad_minus
        mov     ax, 2Bh
        pop     ds
        pop     es
        ret
rgk_keypad_minus:
        cmp     ah, SCAN_KEYPAD_MINUS                   ; keypad -: '-' (2Dh)
        jne     rgk_keypad_5
        mov     ax, 2Dh
        pop     ds
        pop     es
        ret
rgk_keypad_5:
        cmp     ah, SCAN_KEYPAD_5                       ; keypad 5: 1Eh
        jne     rgk_ctrl_grey_right
        mov     ax, 1Eh
        pop     ds
        pop     es
        ret

        ; Ctrl with an arrow, grey or keypad: 80h to 83h
rgk_ctrl_grey_right:
        cmp     ax, KEY_CTRL_GREY_RIGHT                 ; Ctrl+grey Right: 80h
        jne     rgk_ctrl_grey_left
        mov     ax, 80h
        pop     ds
        pop     es
        ret
rgk_ctrl_grey_left:
        cmp     ax, KEY_CTRL_GREY_LEFT                  ; Ctrl+grey Left: 81h
        jne     rgk_ctrl_grey_up
        mov     ax, 81h
        pop     ds
        pop     es
        ret
rgk_ctrl_grey_up:
        cmp     ax, KEY_CTRL_GREY_UP                    ; Ctrl+grey Up: 82h
        jne     rgk_ctrl_grey_down
        mov     ax, 82h
        pop     ds
        pop     es
        ret
rgk_ctrl_grey_down:
        cmp     ax, KEY_CTRL_GREY_DOWN                  ; Ctrl+grey Down: 83h
        jne     rgk_ctrl_right
        mov     ax, 83h
        pop     ds
        pop     es
        ret
rgk_ctrl_right:
        cmp     ax, KEY_CTRL_RIGHT                      ; Ctrl+keypad Right: 80h
        jne     rgk_ctrl_left
        mov     ax, 80h
        pop     ds
        pop     es
        ret
rgk_ctrl_left:
        cmp     ax, KEY_CTRL_LEFT                       ; Ctrl+keypad Left: 81h
        jne     rgk_ctrl_up
        mov     ax, 81h
        pop     ds
        pop     es
        ret
rgk_ctrl_up:
        cmp     ax, KEY_CTRL_UP                         ; Ctrl+keypad Up: 82h
        jne     rgk_ctrl_down
        mov     ax, 82h
        pop     ds
        pop     es
        ret
rgk_ctrl_down:
        cmp     ax, KEY_CTRL_DOWN                       ; Ctrl+keypad Down: 83h
        jne     rgk_ctrl_home
        mov     ax, 83h
        pop     ds
        pop     es
        ret

        ; Ctrl with Home, PgUp, End, PgDn on the keypad: 84h to 87h
rgk_ctrl_home:
        cmp     ax, KEY_CTRL_HOME                       ; Ctrl+keypad Home: 84h
        jne     rgk_ctrl_pgup
        mov     ax, 84h
        pop     ds
        pop     es
        ret
rgk_ctrl_pgup:
        cmp     ax, KEY_CTRL_PGUP                       ; Ctrl+keypad PgUp: 85h
        jne     rgk_ctrl_end
        mov     ax, 85h
        pop     ds
        pop     es
        ret
rgk_ctrl_end:
        cmp     ax, KEY_CTRL_END                        ; Ctrl+keypad End: 86h
        jne     rgk_ctrl_pgdn
        mov     ax, 86h
        pop     ds
        pop     es
        ret
rgk_ctrl_pgdn:
        cmp     ax, KEY_CTRL_PGDN                       ; Ctrl+keypad PgDn: 87h
        jne     rgk_shift_8
        mov     ax, 87h
        pop     ds
        pop     es
        ret

        ; '*' on the main keyboard's 8 is no key: 0 (the keypad's '*' passes as ASCII)
rgk_shift_8:
        cmp     ax, KEY_SHIFT_8
        jne     rgk_keypad_enter
        sub     ax, ax
        pop     ds
        pop     es
        ret

        ; The keypad's Enter as Enter: 0Ch
rgk_keypad_enter:
        cmp     ax, KEY_KEYPAD_ENTER
        jne     rgk_ctrl_s
        mov     ax, 0Ch
        pop     ds
        pop     es
        ret

        ; Ctrl+S: 90h
rgk_ctrl_s:
        cmp     ax, KEY_CTRL_S
        jne     rgk_f11
        mov     ax, 90h
        pop     ds
        pop     es
        ret

        ; F11: 91h
rgk_f11:
        cmp     ax, KEY_F11
        jne     rgk_f12
        mov     ax, 91h
        pop     ds
        pop     es
        ret

        ; F12: 92h, which then goes through the table below and, matching no entry, comes out
        ; as it is
rgk_f12:
        cmp     ax, KEY_F12
        jne     rgk_alt_lookup
        mov     ax, 92h

        ; Look the keystroke up among the Alt+letters: BX = an entry, DX = just past the last
rgk_alt_lookup:
        mov     bx, offset alt_key_table
        mov     dx, offset alt_key_last
        add     dx, 4

        ; Compare the keystroke with each entry's keystroke word; past the last: return the
        ; keystroke itself
rgk_next_entry:
        mov     cx, word ptr cs:[bx]
        cmp     ax, cx
        je      rgk_alt_found
        add     bx, 4
        cmp     bx, dx
        je      rgk_done
        jmp     short rgk_next_entry

        ; Found: return the game's code, the entry's second word
rgk_alt_found:
        inc     bx
        inc     bx
        mov     ax, word ptr cs:[bx]
rgk_done:
        pop     ds
        pop     es
        ret
_Read_Game_Key ENDP

; int far Get_Pointer_X(void)
;
; Returns the pointer's x (pointer_x), 0-319.
;
; Takes no arguments. Returns x in AX. Changes nothing else; saves DS.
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
; Returns the pointer's y (pointer_y), 0-199.
;
; Takes no arguments. Returns y in AX. Changes nothing else; saves DS.
_Get_Pointer_Y PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _pointer_y
        pop     ds
        ret
_Get_Pointer_Y ENDP

; void far Set_Pointer_Position(int x, int y)
;
; Moves the pointer: stores its position (pointer_x, pointer_y) and, with a mouse, moves the driver's
; pointer there too (Set_Mouse_Driver_Position). Does not redraw the cursor.
;
; x, y: the new position in pixels.
;
; Returns nothing. Changes AX, and CX and DX with a mouse, and the flags, and then leaves
; interrupts enabled; saves DS.
_Set_Pointer_Position PROC FAR
        ARG     x:WORD, y:WORD
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; The game's position
        mov     ax, x
        mov     word ptr _pointer_x, ax
        mov     ax, y
        mov     word ptr _pointer_y, ax

        ; The driver's, if there is one
        cmp     word ptr _mouse_installed, 0
        je      spp_done
        push    ax
        push    x
        call    far ptr _Set_Mouse_Driver_Position
        add     sp, 4
spp_done:
        pop     ds
        pop     bp
        ret
_Set_Pointer_Position ENDP

; void far Set_Mouse_Driver_Position(int x, int y)
;
; Moves the mouse driver's pointer to a point of the screen. A driver must be installed.
;
; x, y: the point in pixels.
;
; Returns nothing. Changes AX, CX, DX and the flags, and leaves interrupts enabled; saves DS.
_Set_Mouse_Driver_Position PROC FAR
        ARG     x:WORD, y:WORD
        push    bp
        mov     bp, sp
        push    ds

        ; Driver: set the position, x in its half pixels
        mov     cx, x
        shl     cx, 1                                   ; * MOUSE_X_SCALE
        mov     dx, y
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
; Returns the last click's x (last_click_x).
;
; Takes no arguments. Returns x in AX. Changes nothing else; saves DS.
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
; Returns the last click's y (last_click_y).
;
; Takes no arguments. Returns y in AX. Changes nothing else; saves DS.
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
; Returns the last click's buttons (last_click_buttons: 1 left, 2 right, 3 both).
;
; Takes no arguments. Returns the buttons in AX. Changes nothing else; saves DS.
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
; Takes the waiting click: returns whether one waited (click_waiting) and clears it.
;
; Takes no arguments. Returns click_waiting in AX, nonzero if a click waited. Changes BX (0);
; saves DS.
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
; Takes the waiting click point: returns whether a click or a point set by Set_Click_Point waited
; (click_point_waiting) and clears it.
;
; Takes no arguments. Returns click_point_waiting in AX, nonzero if one waited. Changes BX (0);
; saves DS.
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
; Stores (x, y) as the last click's point (last_click_x, last_click_y) and flags it waiting
; (click_point_waiting), without a click (click_waiting).
;
; x, y: the point in pixels.
;
; Returns nothing. Changes AX; saves DS.
_Set_Click_Point PROC FAR
        ARG     x:WORD, y:WORD
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; A point waits at (x, y); click_waiting and the buttons are left as they are
        mov     word ptr _click_point_waiting, 1
        mov     ax, x
        mov     word ptr _last_click_x, ax
        mov     ax, y
        mov     word ptr _last_click_y, ax
        pop     ds
        pop     bp
        ret
_Set_Click_Point ENDP

; void far Set_Click(int x, int y, int buttons)
;
; Stores a click at (x, y) with buttons (last_click_x, last_click_y, last_click_buttons) and flags
; it waiting (click_waiting, click_point_waiting).
;
; x, y: the point in pixels; buttons: the buttons down (MOUSE_BUTTON_*).
;
; Returns nothing. Changes AX; saves DS.
_Set_Click PROC FAR
        ARG     x:WORD, y:WORD, buttons:WORD
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; A click and its point wait, at (x, y) with the buttons
        mov     word ptr _click_point_waiting, 1
        mov     word ptr _click_waiting, 1
        mov     ax, x
        mov     word ptr _last_click_x, ax
        mov     ax, y
        mov     word ptr _last_click_y, ax
        mov     ax, buttons
        mov     word ptr _last_click_buttons, ax
        pop     ds
        pop     bp
        ret
_Set_Click ENDP

; int far Set_Click_If_Button_Down(int x, int y, int buttons)
;
; For the mouse handler, stores a click at (x, y) as Set_Click does if the left or right button
; is down.
;
; x, y: the pointer in pixels; buttons: the driver's buttons down, of which only
; MOUSE_BUTTON_LEFT and MOUSE_BUTTON_RIGHT are kept.
;
; Returns AX = 0. Changes the flags; saves DS (pushed twice, for no reason the code shows).
_Set_Click_If_Button_Down PROC FAR
        ARG     x:WORD, y:WORD, buttons:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; Neither button down: no click, return 0
        mov     ax, buttons
        and     ax, MOUSE_BUTTON_LEFT OR MOUSE_BUTTON_RIGHT
        cmp     ax, 0
        jne     scibd_click
        pop     ds
        pop     ds
        pop     bp
        ret

        ; A click and its point wait, with the buttons kept and at (x, y)
scibd_click:
        mov     word ptr _last_click_buttons, ax
        mov     word ptr _click_waiting, 1
        mov     word ptr _click_point_waiting, 1
        mov     ax, x
        mov     word ptr _last_click_x, ax
        mov     ax, y
        mov     word ptr _last_click_y, ax

        ; Return 0, as for no click
        sub     ax, ax
        pop     ds
        pop     ds
        pop     bp
        ret
_Set_Click_If_Button_Down ENDP

; void far Save_Under_Cursor(int x, int y)
;
; Saves the background of the shown page under a cursor at (x, y), so that Restore_Under_Cursor can put it back.
;
; Saves into cursor_background CURSOR_SAVE_WORDS words of each plane in each of CURSOR_SIZE rows,
; fewer at the right and bottom edges, after a header of the top-left byte's offset, the words
; per row and the rows (layout at cursor_background). With no cursor shape (cursor_shape) it
; saves only the first time (background_saved_once).
;
; x, y: the cursor's top-left pixel; y must be below 200.
; origin: offset of the top-left byte in each plane; rows: rows saved; cols, a byte: words saved
; per row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the graphics controller's
; index at GC_READ_MAP and the read map at plane 3; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Save_Under_Cursor PROC FAR
        ARG     x:WORD, y:WORD
        LOCAL   origin:WORD, rows:WORD, cols:BYTE = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor shape: save only once
        cmp     word ptr _cursor_shape, 0
        jne     savs_save
        cmp     word ptr _background_saved_once, 0
        je      savs_first
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
savs_first:
        mov     word ptr _background_saved_once, 1

        ; ES = DGROUP for the buffer; DS = the shown page:
        ; VGA_SEGMENT + shown_page * VGA_PAGE_PARAS
savs_save:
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
        ; BUG: with the cursor at x 300 or more, putting its background back also puts back up
        ; to 12 pixels at the screen's left edge, a row below each of the cursor's, undoing
        ; anything drawn there on the page since the save. The test counts x's byte plus
        ; CURSOR_SAVE_WORDS words against VGA_ROW_BYTES bytes, so the save runs up to 3 bytes
        ; past the row's end into the next row's start.
        mov     si, x
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, CURSOR_SAVE_WORDS
        add     ax, bx
        sub     ax, VGA_ROW_BYTES
        js      savs_cols_known
        sub     bx, ax

        ; SI = the top-left byte: + y * VGA_ROW_BYTES
savs_cols_known:
        mov     ax, y
        mov     cx, VGA_ROW_BYTES
        mul     cx
        add     si, ax

        ; Header: the offset and the words per row
        sub     di, di
        mov     word ptr es:_cursor_background[di], si
        add     di, 2
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     cols, bl

        ; ... and the rows: CURSOR_SIZE, or those left above the screen's bottom if fewer
        mov     ax, y
        mov     bx, CURSOR_SIZE
        add     ax, bx
        sub     ax, VGA_SCREEN_ROWS
        js      savs_rows_known
        sub     bx, ax
savs_rows_known:
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     rows, bx
        mov     origin, si

        ; For planes 0 to 3 (BL), select it for reading
        sub     bl, bl
        mov     al, GC_READ_MAP
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                                      ; GC_DATA
savs_next_plane:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), copy its rows' words, top to bottom
        sub     bh, bh
savs_next_column:
        mov     cx, rows
savs_next_row:
        lodsw
        mov     word ptr es:_cursor_background[di], ax
        add     di, 2
        add     si, VGA_ROW_BYTES - 2
        loop    savs_next_row

        ; Next word column: SI = its top, origin + 2 * BH
        mov     si, origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, cols
        jne     savs_next_column

        ; Next plane, from the top-left byte again
        inc     bl
        mov     si, origin
        cmp     bl, VGA_PLANES
        jne     savs_next_plane

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Save_Under_Cursor ENDP

; void far Save_Back_Page_Under_Cursor(int x, int y)
;
; As Save_Under_Cursor, but saves the back page's background under a cursor at (x, y), into back_page_cursor_background.
;
; It saves from the back page (1 - shown_page), and with no cursor shape it saves only the first
; time if neither the shape (cursor_shape) nor the one before (prev_cursor_shape) is set.
;
; x, y: the cursor's top-left pixel; y must be below 200.
; origin: offset of the top-left byte in each plane; rows: rows saved; cols, a byte: words saved
; per row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the graphics controller's
; index at GC_READ_MAP and the read map at plane 3; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Save_Back_Page_Under_Cursor PROC FAR
        ARG     x:WORD, y:WORD
        LOCAL   origin:WORD, rows:WORD, cols:BYTE = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor shape, now or before: save only once
        cmp     word ptr _cursor_shape, 0
        jne     savb_save
        cmp     word ptr _prev_cursor_shape, 0
        jne     savb_save
        cmp     word ptr _background_saved_once, 0
        je      savb_first
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
savb_first:
        mov     word ptr _background_saved_once, 1

        ; ES = DGROUP for the buffer; DS = the back page:
        ; VGA_SEGMENT + (1 - shown_page) * VGA_PAGE_PARAS
savb_save:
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
        ; BUG: as in Save_Under_Cursor, with the cursor at x 300 or more, putting its background
        ; back also puts back up to 12 pixels at the screen's left edge, a row below each of the
        ; cursor's. Words are counted against bytes as there, so the save runs up to 3 bytes
        ; into the next row's start.
        mov     si, x
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, CURSOR_SAVE_WORDS
        add     ax, bx
        sub     ax, VGA_ROW_BYTES
        js      savb_cols_known
        sub     bx, ax

        ; SI = the top-left byte: + y * VGA_ROW_BYTES
savb_cols_known:
        mov     ax, y
        mov     cx, VGA_ROW_BYTES
        mul     cx
        add     si, ax

        ; Header: the offset and the words per row
        sub     di, di
        mov     word ptr es:_back_page_cursor_background[di], si
        add     di, 2
        mov     word ptr es:_back_page_cursor_background[di], bx
        add     di, 2
        mov     cols, bl

        ; ... and the rows: CURSOR_SIZE, or those left above the screen's bottom if fewer
        mov     ax, y
        mov     bx, CURSOR_SIZE
        add     ax, bx
        sub     ax, VGA_SCREEN_ROWS
        js      savb_rows_known
        sub     bx, ax
savb_rows_known:
        mov     word ptr es:_back_page_cursor_background[di], bx
        add     di, 2
        mov     rows, bx
        mov     origin, si

        ; For planes 0 to 3 (BL), select it for reading
        sub     bl, bl
        mov     al, GC_READ_MAP
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                                      ; GC_DATA
savb_next_plane:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), copy its rows' words, top to bottom
        sub     bh, bh
savb_next_column:
        mov     cx, rows
savb_next_row:
        lodsw
        mov     word ptr es:_back_page_cursor_background[di], ax
        add     di, 2
        add     si, VGA_ROW_BYTES - 2
        loop    savb_next_row

        ; Next word column: SI = its top, origin + 2 * BH
        mov     si, origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, cols
        jne     savb_next_column

        ; Next plane, from the top-left byte again
        inc     bl
        mov     si, origin
        cmp     bl, VGA_PLANES
        jne     savb_next_plane

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Save_Back_Page_Under_Cursor ENDP

; void far Save_Under_Cursor_Always(int x, int y)
;
; As Save_Under_Cursor, saves the shown page's background under a cursor at (x, y) into cursor_background, but always.
;
; It saves whatever the cursor shape: the first save, before the handler draws anything.
;
; x, y: the cursor's top-left pixel; y must be below 200.
; origin: offset of the top-left byte in each plane; rows: rows saved; cols, a byte: words saved
; per row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the graphics controller's
; index at GC_READ_MAP and the read map at plane 3; saves SI, DI, ES and DS. Expects the
; direction flag clear.
_Save_Under_Cursor_Always PROC FAR
        ARG     x:WORD, y:WORD
        LOCAL   origin:WORD, rows:WORD, cols:BYTE = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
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
        ; LATENT BUG: as in Save_Under_Cursor, with the cursor at x 300 or more, putting its
        ; background back would also put back up to 12 pixels at the screen's left edge, a row
        ; below each of the cursor's. Words are counted against bytes as there, so the save
        ; would run up to 3 bytes into the next row's start; its only caller, Init_Input, passes
        ; x 158.
        mov     si, x
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, CURSOR_SAVE_WORDS
        add     ax, bx
        sub     ax, VGA_ROW_BYTES
        js      sava_cols_known
        sub     bx, ax

        ; SI = the top-left byte: + y * VGA_ROW_BYTES
sava_cols_known:
        mov     ax, y
        mov     cx, VGA_ROW_BYTES
        mul     cx
        add     si, ax

        ; Header: the offset and the words per row
        sub     di, di
        mov     word ptr es:_cursor_background[di], si
        add     di, 2
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     cols, bl

        ; ... and the rows: CURSOR_SIZE, or those left above the screen's bottom if fewer
        mov     ax, y
        mov     bx, CURSOR_SIZE
        add     ax, bx
        sub     ax, VGA_SCREEN_ROWS
        js      sava_rows_known
        sub     bx, ax
sava_rows_known:
        mov     word ptr es:_cursor_background[di], bx
        add     di, 2
        mov     rows, bx
        mov     origin, si

        ; For planes 0 to 3 (BL), select it for reading
        sub     bl, bl
        mov     al, GC_READ_MAP
        mov     dx, GC_INDEX
        out     dx, al
        inc     dx                                      ; GC_DATA
sava_next_plane:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), copy its rows' words, top to bottom
        sub     bh, bh
sava_next_column:
        mov     cx, rows
sava_next_row:
        lodsw
        mov     word ptr es:_cursor_background[di], ax
        add     di, 2
        add     si, VGA_ROW_BYTES - 2
        loop    sava_next_row

        ; Next word column: SI = its top, origin + 2 * BH
        mov     si, origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, cols
        jne     sava_next_column

        ; Next plane, from the top-left byte again
        inc     bl
        mov     si, origin
        cmp     bl, VGA_PLANES
        jne     sava_next_plane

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
; Expects the direction flag clear.
_Copy_Back_Page_Under_Cursor PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     es, ax

        ; Copy the back page's save over the shown page's, both in DGROUP
        mov     di, offset DGROUP:_cursor_background
        mov     si, offset DGROUP:_back_page_cursor_background
        mov     cx, CURSOR_BACKGROUND_WORDS             ; the whole save, header and all
        rep movsw
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Copy_Back_Page_Under_Cursor ENDP

; void far Restore_Under_Cursor(void)
;
; Puts the background saved in cursor_background back on the shown page, removing the cursor drawn over it.
;
; It does so only if there was a cursor shape before the last Set_Cursor_For_Point
; (prev_cursor_shape). The graphics controller's bit mask must let CPU writes through (GC_BM_CPU).
;
; Takes no arguments. origin: offset of the top-left byte in each plane; rows: rows saved; cols,
; a byte: words saved per row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the
; sequencer's index at SC_MAP_MASK and the map mask at plane 3; saves SI, DI, ES and DS.
; Expects the direction flag clear.
_Restore_Under_Cursor PROC FAR
        LOCAL   origin:WORD, rows:WORD, cols:BYTE = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor was shown: nothing to put back
        cmp     word ptr _prev_cursor_shape, 0
        jne     rsts_restore
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret

        ; The header: offset of the top-left byte, words per row, rows
rsts_restore:
        sub     si, si
        mov     di, word ptr _cursor_background[si]
        add     si, 2
        mov     origin, di
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     cols, al
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rows, ax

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
rsts_next_plane:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), write its rows' words, top to bottom
        sub     bh, bh
rsts_next_column:
        mov     cx, rows
rsts_next_row:
        mov     ax, word ptr _cursor_background[si]
        stosw
        add     si, 2
        add     di, VGA_ROW_BYTES - 2
        loop    rsts_next_row

        ; Next word column: DI = its top, origin + 2 * BH
        mov     di, origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, cols
        jne     rsts_next_column

        ; Next plane, from the top-left byte again; done after plane 3
        shl     bl, 1
        mov     di, origin
        cmp     bl, SC_MAP_PLANE3 SHL 1
        jne     rsts_next_plane

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Restore_Under_Cursor ENDP

; void far Restore_Back_Page_Under_Cursor(void)
;
; As Restore_Under_Cursor, but puts the background saved in cursor_background back on the back page (1 - shown_page).
;
; That is the page that was shown when it was saved, after a page flip.
;
; Takes no arguments. origin: offset of the top-left byte in each plane; rows: rows saved; cols,
; a byte: words saved per row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the
; sequencer's index at SC_MAP_MASK and the map mask at plane 3; saves SI, DI, ES and DS.
; Expects the direction flag clear.
_Restore_Back_Page_Under_Cursor PROC FAR
        LOCAL   origin:WORD, rows:WORD, cols:BYTE = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor was shown: nothing to put back
        cmp     word ptr _prev_cursor_shape, 0
        jne     rstb_restore
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret

        ; ES = the back page: VGA_SEGMENT + (1 - shown_page) * VGA_PAGE_PARAS
rstb_restore:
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
        mov     origin, di
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     cols, al
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rows, ax

        ; For planes 0 to 3, select it alone for writing (BL its map mask bit)
        mov     bl, SC_MAP_PLANE0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
rstb_next_plane:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), write its rows' words, top to bottom
        sub     bh, bh
rstb_next_column:
        mov     cx, rows
rstb_next_row:
        mov     ax, word ptr _cursor_background[si]
        stosw
        add     si, 2
        add     di, VGA_ROW_BYTES - 2
        loop    rstb_next_row

        ; Next word column: DI = its top, origin + 2 * BH
        mov     di, origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, cols
        jne     rstb_next_column

        ; Next plane, from the top-left byte again; done after plane 3
        shl     bl, 1
        mov     di, origin
        cmp     bl, SC_MAP_PLANE3 SHL 1
        jne     rstb_next_plane

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Restore_Back_Page_Under_Cursor ENDP

; void far Unused_Restore_Cursor_Bg_Page_2(void)
;
; As Restore_Under_Cursor, but puts the background saved in cursor_background back on page 2 (segment A800h).
;
; Page 2 is the off-screen store, where a copy of the shown page has taken the cursor with it.
; Nothing in the three executables calls it.
;
; Takes no arguments. origin: offset of the top-left byte in each plane; rows: rows saved; cols,
; a byte: words saved per row.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the
; sequencer's index at SC_MAP_MASK and the map mask at plane 3; saves SI, DI, ES and DS.
; Expects the direction flag clear.
_Unused_Restore_Cursor_Bg_Page_2 PROC FAR
        LOCAL   origin:WORD, rows:WORD, cols:BYTE = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor was shown: nothing to put back
        cmp     word ptr _prev_cursor_shape, 0
        jne     rst2_restore
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret

        ; The header: offset of the top-left byte, words per row, rows
rst2_restore:
        sub     si, si
        mov     di, word ptr _cursor_background[si]
        add     si, 2
        mov     origin, di
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     cols, al
        mov     ax, word ptr _cursor_background[si]
        add     si, 2
        mov     rows, ax

        ; ES = page 2
        mov     ax, VGA_SEGMENT + 2 * VGA_PAGE_PARAS
        mov     es, ax

        ; For planes 0 to 3, select it alone for writing (BL its map mask bit)
        mov     bl, SC_MAP_PLANE0
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                                      ; SC_DATA
rst2_next_plane:
        mov     al, bl
        out     dx, al

        ; For each word column (BH), write its rows' words, top to bottom
        sub     bh, bh
rst2_next_column:
        mov     cx, rows
rst2_next_row:
        mov     ax, word ptr _cursor_background[si]
        stosw
        add     si, 2
        add     di, VGA_ROW_BYTES - 2
        loop    rst2_next_row

        ; Next word column: DI = its top, origin + 2 * BH
        mov     di, origin
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, cols
        jne     rst2_next_column

        ; Next plane, from the top-left byte again; done after plane 3
        shl     bl, 1
        mov     di, origin
        cmp     bl, SC_MAP_PLANE3 SHL 1
        jne     rst2_next_plane

        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_Unused_Restore_Cursor_Bg_Page_2 ENDP

; void far Draw_Cursor_Shown_Page(int x, int y)
;
; Draws the cursor shape (cursor_shape), if there is one, on the shown page at (x, y) (Draw_Cursor_Shape_Shown_Page).
;
; x, y: the cursor's top-left pixel.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK; saves SI, DI, ES and DS. Expects the direction flag clear.
_Draw_Cursor_Shown_Page PROC FAR
        ARG     x:WORD, y:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor shape: nothing to draw
        mov     dx, word ptr _cursor_shape
        cmp     dx, 0
        je      dcsp_done

        ; Draw shape DX with its top-left at (BX, CX) = (x, y), the registers
        ; Draw_Cursor_Shape_Shown_Page takes, with DS = DGROUP as it expects
        mov     bx, x
        mov     cx, y
        call    far ptr _Draw_Cursor_Shape_Shown_Page
dcsp_done:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_Cursor_Shown_Page ENDP

; void far Draw_Cursor_Back_Page(int x, int y)
;
; Draws the cursor shape (cursor_shape), if there is one, on the back page at (x, y) (Draw_Cursor_Shape_Back_Page).
;
; x, y: the cursor's top-left pixel.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK; saves SI, DI, ES and DS. Expects the direction flag clear.
_Draw_Cursor_Back_Page PROC FAR
        ARG     x:WORD, y:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax

        ; No cursor shape: nothing to draw
        mov     dx, word ptr _cursor_shape
        cmp     dx, 0
        je      dcbp_done

        ; Draw shape DX with its top-left at (BX, CX) = (x, y), the registers
        ; Draw_Cursor_Shape_Back_Page takes, with DS = DGROUP as it expects
        mov     bx, x
        mov     cx, y
        call    far ptr _Draw_Cursor_Shape_Back_Page
dcbp_done:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Draw_Cursor_Back_Page ENDP

; void far Draw_Cursor_Shape_Shown_Page(void), with its arguments in registers
;
; Draws a cursor shape on the shown page, skipping its pixels of colour 0, clipped at the right
; and bottom edges of the screen. The shape is CURSOR_SIZE pixels square, column by column, at
; cursor_shapes_seg + (shape - 1) * 16 paragraphs. Expects DS = DGROUP on entry.
;
; DX: the shape, from 1; 0 draws nothing.
; BX: x of the cursor's left edge.
; CX: y of its top row.
; image: segment of the shape's image; rows: rows drawn (a word, read as a byte).
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK and the map mask at the last plane drawn; saves ES, DS, SI and DI. Expects the
; direction flag clear.
_Draw_Cursor_Shape_Shown_Page PROC FAR
        LOCAL   image:WORD, rows:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di
        mov     ax, DGROUP
        mov     ds, ax

        ; Shape 0: nothing to draw
        cmp     dx, 0
        jne     dcss_draw
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret

        ; The shape's image: 256 bytes, 16 paragraphs, per shape from cursor_shapes_seg
dcss_draw:
        dec     dx
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        add     dx, word ptr _cursor_shapes_seg
        mov     image, dx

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
        jbe     dcss_done
        cmp     ax, CURSOR_SIZE + 1
        js      dcss_rows_known
        mov     ax, CURSOR_SIZE
dcss_rows_known:
        mov     rows, ax

        ; AH = x's plane as a map mask bit: SC_MAP_PLANE0 shifted left x mod 4 times
        mov     ax, bx
        mov     ah, SC_MAP_PLANE0
        and     al, VGA_PLANES - 1
        je      dcss_plane_known
        mov     cl, al
        xor     ch, ch
dcss_shift_plane:
        shl     ah, 1
        loop    dcss_shift_plane

        ; Select the map mask register, for the planes' writes below
dcss_plane_known:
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
        jbe     dcss_done
        cmp     cx, CURSOR_SIZE + 1
        js      dcss_cols_known
        mov     cx, CURSOR_SIZE

        ; BL = columns left, BH = rows; DS:SI = the image
dcss_cols_known:
        mov     bl, cl
        mov     bh, byte ptr rows
        mov     si, 0
        mov     cx, image
        mov     ds, cx

        ; Each column: write only to its plane (AH), DX kept in DI meanwhile
dcss_next_column:
        mov     di, dx
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Its pixels from the top, skipping colour 0
        mov     cl, bh
        xor     ch, ch
dcss_next_pixel:
        lodsb
        cmp     al, 0
        jne     dcss_opaque
        add     di, VGA_ROW_BYTES
        loop    dcss_next_pixel
        jmp     short dcss_column_done
        db      90h                                     ; nop: TASM's room for a near jump
dcss_opaque:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    dcss_next_pixel

        ; Skip the image's rows below the screen; stop after the last column
dcss_column_done:
        mov     cl, CURSOR_SIZE
        sub     cl, bh
        xor     ch, ch
        add     si, cx
        dec     bl
        je      dcss_done

        ; Next column: the next plane, past plane 3 plane 0 of the next byte
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      dcss_same_byte
        inc     dx
        mov     ah, SC_MAP_PLANE0
dcss_same_byte:
        jmp     short dcss_next_column
dcss_done:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Cursor_Shape_Shown_Page ENDP

; void far Draw_Cursor_Shape_Back_Page(void), with its arguments in registers
;
; As Draw_Cursor_Shape_Shown_Page, but draws on the back page (1 - shown_page).
;
; DX: the shape, from 1; 0 draws nothing.
; BX: x of the cursor's left edge.
; CX: y of its top row.
; image: segment of the shape's image; rows: rows drawn (a word, read as a byte).
;
; Returns nothing. Changes AX, BX, CX, DX and the flags, and leaves the sequencer's index at
; SC_MAP_MASK and the map mask at the last plane drawn; saves ES, DS, SI and DI. Expects the
; direction flag clear.
_Draw_Cursor_Shape_Back_Page PROC FAR
        LOCAL   image:WORD, rows:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di
        mov     ax, DGROUP
        mov     ds, ax

        ; Shape 0: nothing to draw
        cmp     dx, 0
        jne     dcsb_draw
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret

        ; The shape's image: 256 bytes, 16 paragraphs, per shape from cursor_shapes_seg
dcsb_draw:
        dec     dx
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        add     dx, word ptr _cursor_shapes_seg
        mov     image, dx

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
        jbe     dcsb_done
        cmp     ax, CURSOR_SIZE + 1
        js      dcsb_rows_known
        mov     ax, CURSOR_SIZE
dcsb_rows_known:
        mov     rows, ax

        ; AH = x's plane as a map mask bit: SC_MAP_PLANE0 shifted left x mod 4 times
        mov     ax, bx
        mov     ah, SC_MAP_PLANE0
        and     al, VGA_PLANES - 1
        je      dcsb_plane_known
        mov     cl, al
        xor     ch, ch
dcsb_shift_plane:
        shl     ah, 1
        loop    dcsb_shift_plane

        ; Select the map mask register, for the planes' writes below
dcsb_plane_known:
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
        jbe     dcsb_done
        cmp     cx, CURSOR_SIZE + 1
        js      dcsb_cols_known
        mov     cx, CURSOR_SIZE

        ; BL = columns left, BH = rows; DS:SI = the image
dcsb_cols_known:
        mov     bl, cl
        mov     bh, byte ptr rows
        mov     si, 0
        mov     cx, image
        mov     ds, cx

        ; Each column: write only to its plane (AH), DX kept in DI meanwhile
dcsb_next_column:
        mov     di, dx
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Its pixels from the top, skipping colour 0
        mov     cl, bh
        xor     ch, ch
dcsb_next_pixel:
        lodsb
        cmp     al, 0
        jne     dcsb_opaque
        add     di, VGA_ROW_BYTES
        loop    dcsb_next_pixel
        jmp     short dcsb_column_done
        db      90h                                     ; nop: TASM's room for a near jump
dcsb_opaque:
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    dcsb_next_pixel

        ; Skip the image's rows below the screen; stop after the last column
dcsb_column_done:
        mov     cl, CURSOR_SIZE
        sub     cl, bh
        xor     ch, ch
        add     si, cx
        dec     bl
        je      dcsb_done

        ; Next column: the next plane, past plane 3 plane 0 of the next byte
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      dcsb_same_byte
        inc     dx
        mov     ah, SC_MAP_PLANE0
dcsb_same_byte:
        jmp     short dcsb_next_column
dcsb_done:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Cursor_Shape_Back_Page ENDP

; The recorder. Its buffer, at segment recorder_buffer_seg, holds recorder_max_entries entries (n): the x
; words of all at offset 0, their y bytes at 2n and their button bytes at 3n; an x of RECORDER_END ends the recording.
; record_offset and playback_offset count in bytes of the x words (2 per entry). These routines expect
; DS = DGROUP. Nothing in the three executables records or plays back: the C routines that start
; them, and the two below that record and play an entry, are never called.

; void far Clear_Recorder_Buffer(void)
;
; Empties the recorder's buffer, filling its 4n bytes with RECORDER_END, and sets the record and
; play positions (record_offset, playback_offset) to the start.
;
; Takes no arguments, returns nothing. Changes AX, CX, DI and ES, and the flags. Expects DS =
; DGROUP and the direction flag clear.
_Clear_Recorder_Buffer PROC FAR
        ; Fill the n x words, the n y bytes and the n button bytes: 2n words
        ; LATENT BUG: a C caller's register variable in DI would come back changed. DI is not
        ; saved, although Borland's C keeps register variables in it; its only caller,
        ; Unused_Start_Recording, keeps none there and is never called.
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     ax, RECORDER_END
        mov     di, 0
        mov     cx, word ptr _recorder_max_entries
        shl     cx, 1
crb_fill:
        stosw
        loop    crb_fill

        ; Record and play back from the first entry
        mov     ax, 0
        mov     word ptr _record_offset, ax
        mov     word ptr _playback_offset, ax
        ret
_Clear_Recorder_Buffer ENDP

; void far Rewind_Playback(void)
;
; Rewinds playback to the recording's start (playback_offset = 0).
;
; Takes no arguments, returns nothing. Changes nothing else. Expects DS = DGROUP.
_Rewind_Playback PROC FAR
        mov     word ptr _playback_offset, 0
        ret
_Rewind_Playback ENDP

; void far Start_Recorder(void)
;
; Starts the recorder, recording or playing back (recorder_running = 1).
;
; Takes no arguments, returns nothing. Changes nothing else. Expects DS = DGROUP.
_Start_Recorder PROC FAR
        mov     word ptr _recorder_running, 1
        ret
_Start_Recorder ENDP

; void far Stop_Recorder(void)
;
; Stops the recorder (recorder_running = 0), first writing the end mark RECORDER_END unless the
; buffer is full.
;
; Takes no arguments, returns nothing. Changes AX, BX, DI and ES, and the flags. Expects DS =
; DGROUP and the direction flag clear.
_Stop_Recorder PROC FAR
        ; The end mark, unless all n entries are recorded
        ; LATENT BUG: stopping after k entries would cut the recording to k / 2 entries, or for
        ; an odd k spoil the pointer's x in two of them. The end mark is written at byte
        ; record_offset / 2, the entry count, rather than at record_offset; nothing records
        ; (Unused_Record_Pointer_Entry is never called).
        ; LATENT BUG: a C caller's register variable in DI would come back changed. DI is not
        ; saved, although Borland's C keeps register variables in it; its C caller,
        ; Unused_Stop_Record_Or_Playback, keeps none there and is never called.
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     ax, RECORDER_END
        mov     di, word ptr _record_offset
        shr     di, 1
        mov     bx, word ptr _recorder_max_entries
        cmp     di, bx
        je      sr_stop
        stosw
sr_stop:
        mov     word ptr _recorder_running, 0
        ret
_Stop_Recorder ENDP

; int far Find_Recording_End(void)
;
; After a recording is loaded, finds its end: sets record_offset to the byte offset of the first
; x of RECORDER_END, or 2n if there is none.
;
; Takes no arguments. Returns the offset in AX. Changes BX and the flags; saves ES, DS, SI and
; DI. Expects DS = DGROUP. After its ret lie two instructions that nothing reaches, which would
; return recorder_running (the recorder running).
_Find_Recording_End PROC FAR
        push    es
        push    ds
        push    si
        push    di

        ; ES:DI = the first x word, BX = 2n, the offset just past the last
        mov     word ptr _record_offset, 0
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     ax, RECORDER_END
        xor     di, di
        mov     bx, word ptr _recorder_max_entries
        shl     bx, 1
        jmp     short fre_test
        db      90h                                     ; nop: TASM's room for a near jump

        ; Step through the x words to the end mark, or to 2n (where the word read is the first
        ; y bytes, which only ends the search early at 2n anyway)
fre_next:
        inc     di
        inc     di
fre_test:
        cmp     word ptr es:[di], ax
        je      fre_found
        cmp     di, bx
        jne     fre_next

        ; The end: record from there
fre_found:
        mov     word ptr _record_offset, di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; Unreachable: return recorder_running
        mov     ax, word ptr _recorder_running
        retf
_Find_Recording_End ENDP

; void far Unused_Record_Pointer_Entry(int x, int y, int buttons)
;
; Records the pointer's point and buttons as the entry at record_offset and advances it; with the
; buffer full it stops the recorder instead (Stop_Recorder). Nothing in the three executables
; calls it.
;
; x, y: the point in pixels; buttons: the buttons down (MOUSE_BUTTON_*). The low bytes of y and
; buttons are recorded.
;
; Returns nothing. Changes AX, CX, and BX when full, and the flags; saves DS, ES, SI and DI.
; Expects DS = DGROUP.
_Unused_Record_Pointer_Entry PROC FAR
        ARG     x:WORD, y:WORD, buttons:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    es
        push    si
        push    di

        ; ES:SI = the entry's x word; CX = 2n, the offset of the y bytes
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     si, word ptr _record_offset
        mov     cx, word ptr _recorder_max_entries
        shl     cx, 1
        cmp     si, cx
        jne     urpe_record

        ; Full: stop
        call    _Stop_Recorder
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     bp
        ret

        ; DI = the entry's y byte, at 2n + entry
urpe_record:
        mov     di, si
        shr     di, 1
        add     di, cx

        ; The x word, the y byte, and the button byte, n further on
        mov     ax, x
        mov     word ptr es:[si], ax
        mov     ax, y
        xor     ah, ah
        mov     byte ptr es:[di], al
        mov     ax, buttons
        add     di, word ptr _recorder_max_entries
        mov     byte ptr es:[di], al

        ; Next entry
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
; Plays back the recorder's entry at playback_offset and advances it, as if the mouse had moved there.
;
; Records its click (Set_Click, the click dropped again with no buttons, Take_Click), moves the
; pointer there (Set_Pointer_Position) and redraws the cursor on the shown page
; (Set_Cursor_For_Point, Restore_Under_Cursor, Save_Under_Cursor, Draw_Cursor_Shown_Page). At the
; end of the recording (playback_offset reaching record_offset, or an x of RECORDER_END) it stops
; the recorder instead (Stop_Recorder). Nothing in the three executables calls it.
;
; Takes no arguments, returns nothing. Changes AX, BX, CX, DX and the flags; saves DS, ES, SI and
; DI. Expects DS = DGROUP.
_Unused_Play_Back_Mouse_Entry PROC FAR
        push    ds
        push    es
        push    si
        push    di

        ; ES:SI = the entry's x word; played back to where recording stopped: stop
        mov     ax, word ptr _recorder_buffer_seg
        mov     es, ax
        mov     si, word ptr _playback_offset
        mov     ax, word ptr _record_offset
        cmp     ax, si
        jne     upbme_play
upbme_stop:
        call    _Stop_Recorder
        pop     di
        pop     si
        pop     es
        pop     ds
        ret

        ; DI = the entry's y byte, at 2n + entry; AX = x, the end mark: stop
upbme_play:
        mov     cx, word ptr _recorder_max_entries
        shl     cx, 1
        mov     di, si
        shr     di, 1
        add     di, cx
        xor     bx, bx
        mov     ax, word ptr es:[si]
        cmp     ax, RECORDER_END
        je      upbme_stop

        ; BX = y, CX = the buttons, n further on
        mov     bl, byte ptr es:[di]
        xor     cx, cx
        add     di, word ptr _recorder_max_entries
        mov     cl, byte ptr es:[di]

        ; The click, taken again if no button is down; the arguments stay for the calls below,
        ; x and y first
        push    cx                      ; buttons
        push    bx                      ; y
        push    ax                      ; x
        call    _Set_Click
        cmp     cl, 0
        jne     upbme_move
        call    _Take_Click

        ; Move the pointer and the cursor to (x, y): the shape for the point, if regions differ,
        ; the old background back, the new one saved, the cursor drawn
upbme_move:
        call    _Set_Pointer_Position
        mov     ax, word ptr _mouse_region_count
        cmp     ax, 2
        jb      upbme_shape_known
        call    _Set_Cursor_For_Point
upbme_shape_known:
        call    _Restore_Under_Cursor
        call    _Save_Under_Cursor
        call    _Draw_Cursor_Shown_Page
        add     sp, 6

        ; Next entry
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
