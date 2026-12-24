; Segment at file offset 0x7240, written in assembly (ASSEMBLY.md: files written in assembly).
; Timing: a mark taken from the BIOS timer tick count, waits measured from it (one of them a
; pause that a key or mouse button cuts short), and a wait for the VGA's vertical retrace.

        INCLUDE HARDWARE.INC

        EXTRN   _Mouse_Buttons:FAR                  ; mouse: buttons held, 0 if none
        EXTRN   _Key_Waiting:FAR                  ; keyboard: nonzero if a key is waiting
        EXTRN   _Take_Click_Point:FAR                  ; mouse: pending click flag, cleared; leaves BX 0

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _timer_mark_lo, _timer_mark_hi, _pauses_enabled
_timer_mark_lo dw      0                               ; tick count at the mark, low word
_timer_mark_hi dw      0                               ; tick count at the mark, high word
_pauses_enabled dw      1                               ; Unused_Pause_Ticks_Or_Input waits only while this is nonzero
_DATA   ENDS

TIMER_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:TIMER_TEXT, DS:DGROUP
        PUBLIC  _Mark_Time, _Ticks_Since_Mark, _Wait_Ticks_After_Mark, _Unused_Pause_Ticks_Or_Input
        PUBLIC  _Wait_For_Vertical_Retrace

; void far Mark_Time(void)
;
; Takes the mark: copies the BIOS timer's tick count (ticks since midnight, 18.2 a second)
; into timer_mark_lo (low word) and timer_mark_hi (high word). The routines below measure from it;
; screens take the mark as a frame begins and wait out the frame's ticks from it with Wait_Ticks_After_Mark.
;
; Takes no arguments, returns nothing. Changes AX; saves ES.
_Mark_Time PROC FAR
        push    es

        ; Point ES at the BIOS data area
        mov     ax, LOW_MEM_SEGMENT
        mov     es, ax

        ; Store the 32-bit tick count as the mark
        mov     ax, word ptr es:[BIOS_TICKS_LO]
        mov     word ptr _timer_mark_lo, ax
        mov     ax, word ptr es:[BIOS_TICKS_HI]
        mov     word ptr _timer_mark_hi, ax

        pop     es
        ret
_Mark_Time ENDP

; int far Ticks_Since_Mark(void)
;
; Returns in AX the timer ticks since the mark (Mark_Time), from the low words only, so modulo
; 65536.
;
; Takes no arguments. Changes AX; saves ES.
_Ticks_Since_Mark PROC FAR
        push    es

        ; Ticks now, from the BIOS data area, less the mark
        mov     ax, LOW_MEM_SEGMENT
        mov     es, ax
        mov     ax, word ptr es:[BIOS_TICKS_LO]
        sub     ax, word ptr _timer_mark_lo

        pop     es
        ret
_Ticks_Since_Mark ENDP

; void far Wait_Ticks_After_Mark(int delay_ticks)
;
; Waits until delay_ticks timer ticks have passed since the mark (Mark_Time), so that
; a frame begun at the mark lasts that long. The wait never runs past 4 ticks after the mark,
; and returns at once if the low word of the tick count has fallen below the mark's (the count
; went back at midnight) or the mark lies 4 or more ticks back.
;
; delay_ticks, at [bp+6]: ticks to wait after the mark.
; unused_word, at [bp-2]: a local word that it reserves and never uses.
;
; Returns AX: the ticks since the mark less delay_ticks once the wait is over, or the ticks
; since the mark when it gave up. Changes AX; saves ES, DS, SI and DI.
_Wait_Ticks_After_Mark PROC FAR
        ARG     delay_ticks:WORD
        LOCAL   unused_word:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di
        jmp     short wait_poll
        db      90h                             ; TASM's pad after a short forward jump

        ; Early return: the mark is behind by 4 ticks or more, or ahead
wait_give_up:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret

        ; Ticks since the mark, from the BIOS data area
wait_poll:
        mov     ax, LOW_MEM_SEGMENT
        mov     es, ax
        mov     ax, word ptr es:[BIOS_TICKS_LO]
        sub     ax, word ptr _timer_mark_lo

        ; Give up if the count is below the mark or 4 or more ticks past it
        js      wait_give_up
        cmp     ax, 4
        jns     wait_give_up

        ; Keep polling until delay_ticks have passed
        sub     ax, delay_ticks
        js      wait_poll

        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Wait_Ticks_After_Mark ENDP

; int far Unused_Pause_Ticks_Or_Input(int pause_ticks)
;
; Pauses until pause_ticks timer ticks have passed since the mark (Mark_Time), or
; until the player presses a key, holds a mouse button or clicks. Does nothing while pauses_enabled is
; 0. Uses the 32-bit tick count, and gives up if it has fallen below the mark (midnight) or the
; mark lies 400 ticks (about 22 seconds) or more back.
;
; pause_ticks, at [bp+6]: ticks to wait after the mark.
;
; Returns AX: the nonzero result of the input routine that ended the pause; else the ticks since
; the mark less pause_ticks once they have passed, or the ticks since the mark when it gave up;
; AX as on entry when pauses_enabled is 0. Changes AX, BX, CX and DX, and what the input routines
; change; saves ES.
_Unused_Pause_Ticks_Or_Input PROC FAR
        ARG     pause_ticks:WORD
        push    bp
        mov     bp, sp
        push    es

        ; Pauses switched off: return at once
        cmp     word ptr _pauses_enabled, 0
        jne     pause_check_key
pause_return:
        pop     es
        pop     bp
        ret

        ; A key waiting ends the pause
pause_check_key:
        call    _Key_Waiting
        cmp     ax, 0
        je      pause_check_mouse
        pop     es
        pop     bp
        ret

        ; So does a mouse button held, or a click since the last check
pause_check_mouse:
        call    _Mouse_Buttons
        cmp     ax, 0
        jne     pause_input_return
        call    _Take_Click_Point
        cmp     ax, 0
        je      pause_count_ticks
pause_input_return:
        pop     es
        pop     bp
        ret

        ; Ticks since the mark, 32 bits, from the BIOS data area
        ; LATENT BUG: the pause would be timed from the wrong memory, not the BIOS tick count,
        ; and end at once or last until the player pressed something. ES is loaded from BX, not
        ; from the AX just set to LOW_MEM_SEGMENT; it gets segment 0 only because Take_Click_Point
        ; always leaves BX 0, and nothing calls Unused_Pause_Ticks_Or_Input.
pause_count_ticks:
        mov     ax, LOW_MEM_SEGMENT
        mov     es, bx
        mov     ax, word ptr es:[BIOS_TICKS_LO]
        mov     dx, word ptr es:[BIOS_TICKS_HI]
        sub     ax, word ptr _timer_mark_lo
        sbb     dx, word ptr _timer_mark_hi

        ; Give up if the count is below the mark or 400 (190h) or more ticks past it
        js      pause_return
        cmp     dx, 0
        jne     pause_return
        cmp     ax, 0
        js      pause_return
        cmp     ax, 190h
        jns     pause_return

        ; Keep checking for input until pause_ticks have passed
        sub     ax, pause_ticks
        js      pause_check_key
        pop     es
        pop     bp
        ret
_Unused_Pause_Ticks_Or_Input ENDP

; void far Wait_For_Vertical_Retrace(void)
;
; Waits for the start of the VGA's vertical retrace: first for any retrace under way to end,
; then for the next to begin, so that the caller has the whole retrace to change the palette
; or the displayed page without tearing.
;
; Takes no arguments, returns nothing. Changes AX and DX; saves ES, which it does not use.
_Wait_For_Vertical_Retrace PROC FAR
        push    es
        mov     dx, INPUT_STATUS_1

        ; Wait while a retrace is under way
retrace_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     retrace_wait_end

        ; Wait for the next retrace to begin
retrace_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      retrace_wait_start

        pop     es
        ret
_Wait_For_Vertical_Retrace ENDP

TIMER_TEXT ENDS
        END
