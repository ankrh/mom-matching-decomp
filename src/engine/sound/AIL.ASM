; Segment at file offset 0x22610, written in assembly (ASSEMBLY.md: files written in assembly).
;
; The sound drivers' runtime, the Audio Interface Library (AIL 2; its own API version word,
; L229C8, says 2.11):
; - Timer services. Up to 16 timers call a far routine each at their own period: the PIT is set
;   to the shortest period, and the INT_TIMER handler Timer_Interrupt_Handler adds that period to each running
;   timer's count. A 17th timer (16) calls the BIOS's old handler 18.2 times a second, so the
;   BIOS clock keeps its time.
; - Drivers. Up to 16 loaded driver images, each with a table of functions (AIL_* in
;   HARDWARE.INC); the API routines (AIL_Detect_Device and on) put a function number in AX and jump
;   to Call_Driver_Function, which jumps on into the driver's function.
; - A DIGPAK driver (INT_DIGPAK) can be registered as well: L2338C is then its function table,
;   and the routines from Give_Timer_To_DIGPAK on play VOC files and sound buffers through it.
;
; The data lives in the code segment. Routines that change it disable interrupts with
; pushf; cli and end with
;       or      bh, 0           ; 80 CF 00: CF is an iret
;       push    cs
;       call    <that label>+1  ; flags, CS, IP on the stack: the iret returns to the next
;                               ; instruction and pops the flags
; a popf that the 80286's popf bug (an interrupt let in while IF is restored clear) cannot
; reach. The comment "restore the flags" marks each.
;
; "push 0" marks the 8086 form of pushing an immediate: push ax; push bp; mov bp, sp;
; mov word ptr [bp+2], n; pop bp.
        .386

        INCLUDE HARDWARE.INC
        INCLUDE TYPES.INC


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC USE16 'DATA'
_DATA   ENDS

AIL_TEXT SEGMENT WORD PUBLIC USE16 'CODE'
        ASSUME  CS:AIL_TEXT, DS:DGROUP
        PUBLIC  _Find_Driver_Function, _Call_Driver_Function, _Timer_Interrupt_Handler, _Reset_Timer_Tables, _Call_BIOS_Timer_Handler
        PUBLIC  _Install_Timer_Handler, _Remove_Timer_Handler, _Set_PIT_Divisor, _Set_PIT_Period, _Divide_Unsigned_Long
        PUBLIC  _Set_PIT_To_Shortest_Period, _AIL_Startup, _AIL_Shutdown, _AIL_Register_Timer, _AIL_Release_Timer_Handle
        PUBLIC  _AIL_Release_All_Timers, _AIL_Start_Timer, _Unused_Stop_Timer_Flags, _AIL_Set_Timer_Period, _AIL_Set_Timer_Frequency
        PUBLIC  _Unused_Timer_Divisor_Flags, _AIL_Interrupt_Divisor, _AIL_Register_Driver, _Unused_AIL_Release_Driver, _Unused_Release_Driver_Flags, _AIL_Describe_Driver
        PUBLIC  _AIL_Detect_Device, _AIL_Init_Driver, _AIL_Shutdown_Driver, _AIL_Play_VOC_File, _AIL_Format_VOC_File
        PUBLIC  _AIL_Start_Digital_Playback, _AIL_Stop_Digital_Playback, _AIL_State_Table_Size, _AIL_Register_Sequence, _AIL_Release_Sequence
        PUBLIC  _AIL_Timbre_Cache_Size, _AIL_Define_Timbre_Cache, _AIL_Timbre_Request, _AIL_Install_Timbre, _AIL_Start_Sequence
        PUBLIC  _AIL_Stop_Sequence, _AIL_Sequence_Status, _AIL_Relative_Volume, _AIL_Set_Relative_Volume, _Give_Timer_To_DIGPAK
        PUBLIC  _Take_Timer_From_DIGPAK, _Unused_Far_Address_Difference, _Get_VOC_Block_Type, _Get_VOC_Marker_Number, _VOC_Time_Constant_To_Rate
        PUBLIC  _DIGPAK_Massage_Samples, _DIGPAK_Set_Callback, _VOC_Piece_End_Callback, _Sound_Buffer_Piece_End_Callback, _Next_VOC_Block
        PUBLIC  _Find_Waiting_Sound_Buffer, _Play_VOC_Blocks, _Play_Sound_Buffer, _DIGPAK_Play_Samples, _DIGPAK_Play_Next_Piece
        PUBLIC  _DIGPAK_Describe_Driver, _DIGPAK_Detect_Device, _DIGPAK_Init_Driver, _DIGPAK_Shutdown_Driver, _DIGPAK_Index_VOC_Block
        PUBLIC  _DIGPAK_Register_Sound_Buffer, _DIGPAK_Sound_Buffer_Status, _DIGPAK_Play_VOC_File, _DIGPAK_Format_VOC_File, _DIGPAK_Format_Sound_Buffer
        PUBLIC  _DIGPAK_Start_Digital_Playback, _DIGPAK_Stop_Digital_Playback, _DIGPAK_VOC_Playback_Status

; Timer data. A timer handle 0-16 indexes each table; timer 16 chains to the BIOS
L22610 LABEL BYTE                       ; timers registered by AIL_Register_Timer
        db      0, 0
L22612 LABEL BYTE                       ; depth of Timer_Interrupt_Handler, the INT_TIMER handler
        db      0, 0
L22614 LABEL BYTE                       ; each timer's far callback: offset (17 dwords)
        db      0, 0
L22616 LABEL BYTE                       ; ... and segment
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0
L22654 LABEL BYTE                       ; timer 16's callback: offset
        db      0, 0
L22656 LABEL BYTE                       ; ... and segment
        db      0, 0
L22658 LABEL BYTE                       ; each timer's DS for its callback (17 words)
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0
L2267A LABEL BYTE                       ; each timer's state: 0 free, 1 stopped, 2 running
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
L2269A LABEL BYTE                       ; timer 16's state
        db      0, 0
L2269C LABEL BYTE                       ; each timer's microseconds since its last call:
        db      0, 0                    ; low word (17 dwords)
L2269E LABEL BYTE                       ; ... high word
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0
L226E0 LABEL BYTE                       ; each timer's period in microseconds: low word
        db      0, 0                    ; (17 dwords; 0FFFFFFFFh unset)
L226E2 LABEL BYTE                       ; ... high word
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0
L22724 LABEL BYTE                       ; microseconds between IRQ 0s as the PIT is set:
        db      0, 0                    ; low word (0FFFFFFFFh before any)
L22726 LABEL BYTE                       ; ... high word
        db      0, 0
L22728 LABEL BYTE                       ; the INT_TIMER vector before Install_Timer_Handler: offset
        db      0, 0
L2272A LABEL BYTE                       ; ... and segment
        db      0, 0
L2272C LABEL BYTE                       ; timer Timer_Interrupt_Handler is serving; 0FFFFh starts
                                        ; its loop again at timer 0
        db      0, 0
L2272E LABEL BYTE                       ; Set_PIT_To_Shortest_Period: shortest period found, low word
        db      0, 0
L22730 LABEL BYTE                       ; ... high word
        db      0, 0
L22732 LABEL BYTE                       ; the PIT divisor last set (Set_PIT_Divisor)
        db      0, 0
; Driver data. A driver handle 0-15 indexes each table
L22734 LABEL BYTE                       ; each driver's function table: offset (16 dwords;
        db      0, 0                    ; 0:0 for a free handle)
L22736 LABEL BYTE                       ; ... and segment
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0
L22774 LABEL BYTE                       ; each driver's service timer, -1 if none (16 words)
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
L22794 LABEL BYTE                       ; 1 once each driver is initialized (16 words; 4
        db      0, 0, 0, 0, 0, 0, 0, 0  ; bytes spare)
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0
L227B8 LABEL BYTE                       ; driver handle of the loops over all drivers
        db      0, 0, 0, 0, 0, 0
L227BE LABEL BYTE                       ; AIL_Init_Driver: the service timer just registered
        db      0, 0
; Timer_Interrupt_Handler's stack, 200h bytes from L229C4 down. "Test" at its foot shows an overflow
L227C0 LABEL BYTE
        db      54h, 65h                ; "Te"
L227C2 LABEL BYTE
        db      73h, 74h, 0, 0, 0, 0, 0, 0 ; "st", then the stack
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0
L229C4 LABEL BYTE                       ; top of the stack; the interrupted SS
        db      0, 0
L229C6 LABEL BYTE                       ; ... and SP
        db      0, 0
L229C8 LABEL BYTE                       ; this runtime's API version, 211 (2.11): a driver
        db      0D3h, 0                 ; asking a later one is refused
; void far *far Find_Driver_Function(/* AX = function, BX = driver */)
;
; Looks up one of a sound driver's functions: finds function AX (AIL_*) in the function table
; of driver handle BX.
;
; Takes its arguments in registers, not on the stack: AX = the function number, BX = the
; driver handle.
;
; Returns DX:AX = the function's far address (in the table's segment), or 0:0 if BX is not a
; driver handle (16 or more), the handle is free or the table lacks the function. Changes BX,
; CX and ES; saves DS, SI and DI.
_Find_Driver_Function PROC FAR
        ; The driver's table (a far address per handle), if BX is a handle in use
        cmp     bx, 10h
        jae     short find_fn_none
        shl     bx, 1
        shl     bx, 1
        les     bx, dword ptr cs:L22734[bx]
        mov     cx, es
        or      cx, bx                  ; 0:0: a free handle
        je      short find_fn_none

        ; Look along its (number, offset) pairs, up to AIL_FN_END
find_fn_next:
        mov     cx, word ptr es:[bx]
        cmp     cx, ax
        je      short find_fn_found
        add     bx, 4
        cmp     cx, AIL_FN_END
        jne     short find_fn_next

        ; Not in the table: 0:0
        mov     ax, 0
        mov     dx, 0
        ret

        ; Not a handle in use: 0:0
find_fn_none:
        mov     ax, 0
        mov     dx, 0
        ret

        ; Found: the function's offset, in the table's segment
find_fn_found:
        mov     ax, word ptr es:[bx+2]
        mov     dx, es
        ret
_Find_Driver_Function ENDP

; Stack slots of Call_Driver_Function, which has no BP frame and reads them through BX = SP.
; It is entered by a far call or by a jump from such a call's routine (ss:[bx+0] return
; offset, ss:[bx+2] return segment)
calldrv_handle  EQU     <word ptr ss:[bx+4]>    ; the driver handle, first argument

; long far Call_Driver_Function(/* AX = function */ int driver, ...)
;
; Calls one of a sound driver's functions: function AX (AIL_*) of the driver whose handle is
; the first argument (calldrv_handle). The API routines put the number in AX and jump here, so
; the function is entered by a far jump, with the API routine's caller's return address and
; arguments on the stack, and returns straight to that caller.
;
; Takes AX = the function number; driver, at ss:[sp+4], the driver handle, and after it the
; function's own arguments.
;
; Returns what the driver function returns, or DX:AX = 0:0 if the driver lacks it. Changes
; BX, CX and ES besides, and what the function changes.
_Call_Driver_Function PROC FAR
        ; Look the function up in the driver whose handle is the first argument
        mov     bx, sp
        mov     bx, calldrv_handle
        call    _Find_Driver_Function

        ; Found: jump to it with a far return, so that it returns to our caller
        cmp     ax, 0
        jne     short call_fn_jump
        cmp     dx, 0
        je      short call_fn_none
call_fn_jump:
        push    dx
        push    ax
        ret

        ; Lacking: return 0:0
call_fn_none:
        ret
_Call_Driver_Function ENDP

; void interrupt far Timer_Interrupt_Handler(void)
;
; Runs the sound drivers' timers: the INT_TIMER (IRQ 0) handler, installed by
; Install_Timer_Handler, which adds the time since the last IRQ 0 (L22724, the PIT's period)
; to the count of each running timer (0-16), and calls the timer's callback, with the timer's
; DS, when its count reaches its period, keeping the rest. Runs the callbacks on its own
; 200h-byte stack below L229C4. A nested IRQ 0, from inside a callback, only acknowledges the
; interrupt. Timer 16 chains to the BIOS's handler (Call_BIOS_Timer_Handler). A callback that
; reprograms the PIT or removes the handler sets L2272C to 0FFFFh, which starts the loop again
; at timer 0.
;
; Entered by the interrupt, with the flags, CS and IP on the stack. Saves every register. If
; the callbacks overran the stack (its "Test" guard changed), halts in a loop of breakpoint
; interrupts (INT_BREAKPOINT) instead of returning.
_Timer_Interrupt_Handler PROC NEAR
        ; Count this entry (1 unless nested) and save the interrupted code's registers
        inc     word ptr cs:L22612
        cld
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        push    bp
        push    es
        push    ds

        ; Nested within a callback: skip the timers
        cmp     word ptr cs:L22612, 1
        je      short timer_isr_own_stack
        jmp     near ptr timer_isr_restore

        ; Switch to the handler's own stack, keeping the interrupted SS:SP at its top
timer_isr_own_stack:
        mov     word ptr cs:L229C4, ss
        mov     word ptr cs:L229C6, sp
        mov     ax, cs
        mov     ss, ax
        mov     sp, offset L229C4

        ; For each timer 0-16 that is running ...
        mov     word ptr cs:L2272C, 0
timer_isr_next:
        mov     si, word ptr cs:L2272C
        shl     si, 1                   ; word tables
        cmp     word ptr cs:L2267A[si], 2
        jne     short timer_isr_step

        ; ... add the PIT's period to its count, under the callback's DS
        mov     ds, word ptr cs:L22658[si]
        shl     si, 1                   ; dword tables
        mov     ax, word ptr cs:L2269C[si]
        mov     dx, word ptr cs:L2269E[si]
        add     ax, word ptr cs:L22724
        adc     dx, word ptr cs:L22726

        ; Still short of its period: keep the count
        cmp     dx, word ptr cs:L226E2[si]
        jb      short timer_isr_keep_count
        ja      short timer_isr_call
        cmp     ax, word ptr cs:L226E0[si]
        jae     short timer_isr_call
timer_isr_keep_count:
        mov     word ptr cs:L2269C[si], ax
        mov     word ptr cs:L2269E[si], dx
        jmp     short timer_isr_step

        ; Period reached: keep the excess and call the timer's callback
timer_isr_call:
        sub     ax, word ptr cs:L226E0[si]
        sbb     dx, word ptr cs:L226E2[si]
        mov     word ptr cs:L2269C[si], ax
        mov     word ptr cs:L2269E[si], dx
        call    dword ptr cs:L22614[si]

        ; Next timer; a callback that set L2272C to 0FFFFh (the PIT reprogrammed or the
        ; handler removed) makes it 0 here, and the loop starts again at timer 0
timer_isr_step:
        inc     word ptr cs:L2272C
        cmp     word ptr cs:L2272C, 10h
        jbe     short timer_isr_next

        ; Back to the interrupted stack
        mov     ss, word ptr cs:L229C4
        mov     sp, word ptr cs:L229C6

        ; Restore the interrupted code's registers but AX
timer_isr_restore:
        pop     ds
        pop     es
        pop     bp
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx

        ; Acknowledge the interrupt at the PIC
        mov     al, PIC_EOI
        out     PIC1_COMMAND, al
        pop     ax

        ; Return if the stack's guard is still "Test"
        cmp     word ptr cs:L227C0, 6554h ; "Te"
        jne     short timer_isr_overrun
        cmp     word ptr cs:L227C2, 7473h ; "st"
        jne     short timer_isr_overrun
        dec     word ptr cs:L22612
        iret

        ; Stack overrun: stop here for a debugger, for good
timer_isr_overrun:
        sti
        int     INT_BREAKPOINT
        jmp     short timer_isr_overrun
_Timer_Interrupt_Handler ENDP

; void far Reset_Timer_Tables(void)
;
; Clears the sound drivers' timers, as the first timer is registered: no PIT period yet
; (L22724 = 0FFFFFFFFh), every timer free, its count and period 0. Leaves the callbacks and
; their DS as they are.
;
; Returns nothing. Changes AX, CX and ES; saves DS, SI, DI and the flags.
_Reset_Timer_Tables PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli
        cld

        ; No PIT period yet
        mov     word ptr cs:L22724, 0FFFFh
        mov     word ptr cs:L22726, 0FFFFh

        ; Every timer 0-16 free (17 words) ...
        push    cs
        pop     es
        mov     di, offset L2267A
        mov     cx, 11h
        mov     ax, 0
        rep stosw

        ; ... its count 0 (17 dwords) ...
        mov     di, offset L2269C
        mov     cx, 22h
        rep stosw

        ; ... and its period 0 (17 dwords)
        mov     di, offset L226E0
        mov     cx, 22h
        rep stosw

        ; Restore the flags
reset_tables_popf:
        or      bh, 0
        push    cs
        call    reset_tables_popf+1
        pop     di
        pop     si
        pop     ds
        ret
_Reset_Timer_Tables ENDP

; void far Call_BIOS_Timer_Handler(void)
;
; Keeps the BIOS's clock running under the sound drivers' timers: timer 16's callback,
; installed by Install_Timer_Handler, which calls the INT_TIMER handler that
; Install_Timer_Handler replaced (the BIOS's) as the interrupt would, so that the BIOS keeps
; its clock and its own work at 18.2 times a second. The BIOS's handler acknowledges the PIC
; itself, so on its ticks Timer_Interrupt_Handler's own PIC_EOI is a second one.
;
; Returns nothing; changes what that handler changes.
_Call_BIOS_Timer_Handler PROC FAR
        ; The flags first, for the handler's iret
        pushf
        call    dword ptr cs:L22728
        ret
_Call_BIOS_Timer_Handler ENDP

; void far Install_Timer_Handler(void)
;
; Starts the sound drivers' timer service: installs Timer_Interrupt_Handler as the INT_TIMER
; handler, writing the vector table directly, and keeps the old vector in L22728 for timer 16
; (Call_BIOS_Timer_Handler) and for Remove_Timer_Handler.
;
; Returns nothing. Changes AX, BX, DX and ES; saves DS, SI, DI and the flags.
_Install_Timer_Handler PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Keep the old INT_TIMER vector
        mov     ax, LOW_MEM_SEGMENT
        mov     es, ax
        mov     bx, word ptr es:[INT_TIMER*4]
        mov     es, word ptr es:[INT_TIMER*4+2]
        mov     word ptr cs:L22728, bx
        mov     word ptr cs:L2272A, es

        ; Timer 16 chains to it
        mov     bx, offset _Call_BIOS_Timer_Handler
        mov     word ptr cs:L22654, bx
        mov     word ptr cs:L22656, cs

        ; Point the vector at Timer_Interrupt_Handler
        mov     ax, cs
        mov     ds, ax
        mov     dx, offset _Timer_Interrupt_Handler
        mov     ax, LOW_MEM_SEGMENT
        mov     es, ax
        mov     word ptr es:[INT_TIMER*4], dx
        mov     word ptr es:[INT_TIMER*4+2], ds

        ; Restore the flags
install_handler_popf:
        or      bh, 0
        push    cs
        call    install_handler_popf+1
        pop     di
        pop     si
        pop     ds
        ret
_Install_Timer_Handler ENDP

; void far Remove_Timer_Handler(void)
;
; Stops the sound drivers' timer service: puts back the INT_TIMER vector that
; Install_Timer_Handler kept. If called from a timer's callback, Timer_Interrupt_Handler then
; starts its loop over the timers again at timer 0. Leaves the PIT at its rate.
;
; Returns nothing. Changes AX, DX and ES; saves DS, SI, DI and the flags.
_Remove_Timer_Handler PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Timer_Interrupt_Handler's loop to start again (its inc makes 0FFFFh 0)
        mov     word ptr cs:L2272C, 0FFFFh

        ; Restore the old vector
        mov     dx, word ptr cs:L22728
        mov     ds, word ptr cs:L2272A
        mov     ax, LOW_MEM_SEGMENT
        mov     es, ax
        mov     word ptr es:[INT_TIMER*4], dx
        mov     word ptr es:[INT_TIMER*4+2], ds

        ; Restore the flags
remove_handler_popf:
        or      bh, 0
        push    cs
        call    remove_handler_popf+1
        pop     di
        pop     si
        pop     ds
        ret
_Remove_Timer_Handler ENDP

; void far Set_PIT_Divisor(unsigned pit_divisor)
;
; Sets the rate of the sound drivers' timer interrupt: the PIT's channel 0, which raises IRQ 0,
; to a square wave of pit_divisor clocks of 1.193182 MHz, and keeps the divisor in L22732.
;
; pit_divisor, at [bp+6]: PIT input clocks per IRQ 0, 0 for 65536.
;
; Returns nothing. Changes AX; saves DS, SI, DI and the flags.
_Set_PIT_Divisor PROC FAR
        ARG     pit_divisor:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Channel 0: square wave, divisor low byte then high
        mov     al, PIT_CH0_MODE3
        out     PIT_COMMAND, al
        mov     ax, pit_divisor
        mov     word ptr cs:L22732, ax

        ; Write the divisor, with a jump between the port writes for the bus to settle
        jmp     short pit_div_low
pit_div_low:
        out     PIT_CHANNEL0, al
        mov     al, ah
        jmp     short pit_div_high
pit_div_high:
        out     PIT_CHANNEL0, al

        ; Restore the flags
pit_div_popf:
        or      bh, 0
        push    cs
        call    pit_div_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Set_PIT_Divisor ENDP

; void far Set_PIT_Period(unsigned pit_period_us)
;
; Sets the period of the sound drivers' timer interrupt: has the PIT raise IRQ 0 every
; pit_period_us microseconds, or at the slowest rate (divisor 0, 18.2 a second) for
; PIT_PERIOD_MAX_US or more.
;
; pit_period_us, at [bp+6]: microseconds between IRQ 0s.
;
; Returns nothing. Changes AX, BX, CX and DX; saves DS, SI and DI.
_Set_PIT_Period PROC FAR
        ARG     pit_period_us:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Divisor 0 (65536) for the longest periods
        mov     ax, 0
        cmp     pit_period_us, PIT_PERIOD_MAX_US
        jae     short pit_period_set

        ; Else microseconds into PIT clocks: * 10000 / 8380
        mov     ax, pit_period_us
        mov     bx, PIT_CLOCK_SCALED
        mov     cx, PIT_US_SCALE
        mul     cx
        div     bx                      ; LATENT BUG: a timer period of 54920 to 54924
                                        ; microseconds would end the game with a divide error.
                                        ; Just under PIT_PERIOD_MAX_US, it gives a divisor over
                                        ; 65535, which the div cannot hold; timer 16 has
                                        ; PIT_PERIOD_MAX_US and the drivers' timers 1000000 / a
                                        ; whole service rate, none of these

        ; Program it
pit_period_set:
        push    ax
        call    _Set_PIT_Divisor
        add     sp, 2
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Set_PIT_Period ENDP

; unsigned long far Divide_Unsigned_Long(unsigned long dividend, unsigned long divisor)
;
; Divides for the sound drivers' timers: the unsigned dword dividend by divisor, with a
; 32-step shift-and-subtract loop, or one div when both fit 16 bits. A divisor of 0 raises the
; divide-error interrupt. AIL_Set_Timer_Frequency turns a rate into a period with it.
;
; dividend, at [bp+6]: the number divided.
; divisor, at [bp+0Ah]: the number it is divided by.
;
; Returns DX:AX = the quotient. Changes AX, BX, CX and DX; saves BP, DS, SI and DI.
_Divide_Unsigned_Long PROC FAR
        ARG     dividend:DWORD, divisor:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     ax, word ptr dividend
        mov     dx, word ptr dividend+2
        mov     bx, word ptr divisor
        mov     cx, word ptr divisor+2

        ; One div when both high words are 0, or when the divisor is 0 (the divide error)
        or      cx, cx
        jne     short divide_long_loop
        or      dx, dx
        je      short divide_long_short
        or      bx, bx
        je      short divide_long_short

        ; Shift the dividend left through the remainder DI:SI, 32 times; each time the
        ; remainder reaches the divisor (BP:BX), subtract it and set the quotient's low bit
divide_long_loop:
        mov     bp, cx
        mov     cx, 20h
        xor     di, di
        xor     si, si
divide_long_step:
        shl     ax, 1
        rcl     dx, 1
        rcl     si, 1
        rcl     di, 1
        cmp     di, bp
        jb      short divide_long_next
        ja      short divide_long_subtract
        cmp     si, bx
        jb      short divide_long_next
divide_long_subtract:
        sub     si, bx
        sbb     di, bp
        inc     ax
divide_long_next:
        loop    short divide_long_step
        jmp     short divide_long_done

        ; Both fit 16 bits: one div, the quotient in AX
divide_long_short:
        div     bx
        xor     dx, dx
divide_long_done:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Divide_Unsigned_Long ENDP

; void far Set_PIT_To_Shortest_Period(void)
;
; Sets the sound drivers' timer interrupt to the shortest period of the timers in use
; (registered, running or not). When that changes, it also restarts every timer's count from
; 0, and has Timer_Interrupt_Handler, if this runs inside one of its callbacks, start its loop
; over the timers again at timer 0, since the time it added is no longer right.
;
; Returns nothing. Changes AX, BX, CX, DX and ES; saves DS, SI, DI and the flags.
_Set_PIT_To_Shortest_Period PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli
        cld

        ; Shortest period of timers 0-16 in use, from 0FFFFFFFFh down
        mov     word ptr cs:L2272E, 0FFFFh
        mov     word ptr cs:L22730, 0FFFFh
        mov     si, 0
shortest_next:
        mov     bx, si
        shl     bx, 1                   ; word table: skip a free timer
        cmp     word ptr cs:L2267A[bx], 0
        je      short shortest_step
        shl     bx, 1                   ; dword table: keep the shorter period
        mov     ax, word ptr cs:L226E0[bx]
        mov     dx, word ptr cs:L226E2[bx]
        cmp     dx, word ptr cs:L22730
        jb      short shortest_keep
        ja      short shortest_step
        cmp     ax, word ptr cs:L2272E
        jae     short shortest_step
shortest_keep:
        mov     word ptr cs:L2272E, ax
        mov     word ptr cs:L22730, dx
shortest_step:
        inc     si
        cmp     si, 10h
        jbe     short shortest_next

        ; Nothing to do if the PIT already runs at it
        mov     ax, word ptr cs:L2272E
        mov     dx, word ptr cs:L22730
        cmp     ax, word ptr cs:L22724
        jne     short shortest_program
        cmp     dx, word ptr cs:L22726
        je      short shortest_popf

        ; Have Timer_Interrupt_Handler's loop start again, and program the PIT for the new
        ; period (its low word only; timer 16, in use whenever another timer is, keeps the
        ; shortest at PIT_PERIOD_MAX_US or under)
shortest_program:
        mov     word ptr cs:L2272C, 0FFFFh
        mov     word ptr cs:L22724, ax
        mov     word ptr cs:L22726, dx
        push    ax
        call    _Set_PIT_Period
        add     sp, 2

        ; Zero every timer's count (17 dwords)
        push    cs
        pop     es
        mov     di, offset L2269C
        mov     cx, 22h
        mov     ax, 0
        rep stosw

        ; Restore the flags
shortest_popf:
        or      bh, 0
        push    cs
        call    shortest_popf+1
        pop     di
        pop     si
        pop     ds
        ret
_Set_PIT_To_Shortest_Period ENDP

; void far AIL_Startup(void)
;
; Starts the sound drivers' runtime: no timers, no drivers (every driver handle free, without
; a service timer and not initialized), no DIGPAK driver.
;
; Returns nothing. Changes AX, CX and ES; saves DS, SI, DI and the flags.
_AIL_Startup PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli

        ; No timers registered, the timer handler not running, no DIGPAK driver
        mov     word ptr cs:L22610, 0
        mov     word ptr cs:L22612, 0
        mov     word ptr cs:L23430, 0

        ; Every driver handle free: its function table 0:0 (16 dwords) ...
        cld
        mov     ax, cs
        mov     es, ax
        mov     di, offset L22734
        mov     cx, 20h
        mov     ax, 0
        rep stosw

        ; ... without a service timer (16 words of -1) ...
        mov     di, offset L22774
        mov     cx, 10h
        mov     ax, 0FFFFh
        rep stosw

        ; ... and not initialized (16 words of 0)
        mov     di, offset L22794
        mov     cx, 10h
        mov     ax, 0
        rep stosw

        ; Restore the flags
startup_popf:
        or      bh, 0
        push    cs
        call    startup_popf+1
        pop     di
        pop     si
        pop     ds
        ret
_AIL_Startup ENDP

; void far AIL_Shutdown(char far *shut_msg)
;
; Shuts the sound drivers' runtime down: for each driver handle in use, releases the driver's
; service timer and shuts the driver down (AIL_Shutdown_Driver) with the sign-off text at
; shut_msg; then releases timers 0-15, which gives the PIT and INT_TIMER back to the BIOS.
;
; shut_msg, at [bp+6]: far address of the sign-off text, or 0.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the drivers change; saves DS, SI,
; DI and the flags.
_AIL_Shutdown PROC FAR
        ARG     shut_msg:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; For each driver 0-15 with a function table ...
        mov     word ptr cs:L227B8, 0
shutdown_next:
        mov     si, word ptr cs:L227B8
        shl     si, 1
        mov     dx, word ptr cs:L22774[si]      ; its service timer
        shl     si, 1
        mov     ax, word ptr cs:L22734[si]
        or      ax, word ptr cs:L22736[si]
        je      short shutdown_step

        ; ... release its service timer, if it has one
        cmp     dx, -1
        je      short shutdown_driver
        push    dx
        push    cs
        call    near ptr _AIL_Release_Timer_Handle
        add     sp, 2

        ; ... and shut it down
shutdown_driver:
        push    word ptr shut_msg+2
        push    word ptr shut_msg
        push    word ptr cs:L227B8
        push    cs
        call    near ptr _AIL_Shutdown_Driver
        add     sp, 6
shutdown_step:
        inc     word ptr cs:L227B8
        cmp     word ptr cs:L227B8, 10h
        jne     short shutdown_next

        ; Release the timers left
        push    cs
        call    near ptr _AIL_Release_All_Timers

        ; Restore the flags
shutdown_popf:
        or      bh, 0
        push    cs
        call    shutdown_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Shutdown ENDP

; int far AIL_Register_Timer(void (far *reg_callback)(void))
;
; Registers a timer for a sound driver, which is to call reg_callback, with the caller's DS,
; once started (AIL_Start_Timer) and given a period (AIL_Set_Timer_Period). The first timer
; also starts the timer service: resets the tables, installs Timer_Interrupt_Handler on
; INT_TIMER and starts timer 16, which calls the BIOS's handler every PIT_PERIOD_MAX_US
; microseconds.
;
; reg_callback, at [bp+6]: far address of the routine the timer is to call.
;
; Returns AX = the timer handle (0-15), stopped and without a period, or -1 if all 16 are in
; use. Changes BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Register_Timer PROC FAR
        ARG     reg_callback:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli
        mov     cx, ds                  ; the caller's DS, for the callback

        ; Find a free timer among 0-15
        mov     bx, 0
reg_timer_find:
        cmp     word ptr cs:L2267A[bx], 0
        je      short reg_timer_take
        add     bx, 2
        cmp     bx, 20h
        jb      short reg_timer_find
        mov     ax, 0FFFFh
        jmp     near ptr reg_timer_popf

        ; Take it: stopped, with the caller's DS and callback and no period yet
reg_timer_take:
        mov     ax, bx
        shr     ax, 1
        mov     word ptr cs:L2267A[bx], 1
        mov     word ptr cs:L22658[bx], cx
        shl     bx, 1
        lds     si, reg_callback
        mov     word ptr cs:L22614[bx], si
        mov     word ptr cs:L22616[bx], ds
        mov     word ptr cs:L226E0[bx], 0FFFFh
        mov     word ptr cs:L226E2[bx], 0FFFFh

        ; The first timer starts the service: clear the tables, timer 16 in use, the handler on
        ; INT_TIMER
        inc     word ptr cs:L22610
        cmp     word ptr cs:L22610, 1
        jne     short reg_timer_popf
        push    ax                      ; the new handle
        call    _Reset_Timer_Tables
        mov     word ptr cs:L2269A, 1
        call    _Install_Timer_Handler

        ; Timer 16 runs at the BIOS's own rate: AIL_Set_Timer_Period(16, PIT_PERIOD_MAX_US)
        push    ax                      ; push 0, the period's high word
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    ax                      ; push PIT_PERIOD_MAX_US
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], PIT_PERIOD_MAX_US
        pop     bp
        push    ax                      ; push 16
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 10h
        pop     bp
        push    cs
        call    near ptr _AIL_Set_Timer_Period
        add     sp, 6

        ; ... and running: AIL_Start_Timer(16)
        push    ax                      ; push 16
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 10h
        pop     bp
        push    cs
        call    near ptr _AIL_Start_Timer
        add     sp, 2

        ; Take the new timer again: Reset_Timer_Tables cleared the tables
        pop     ax
        mov     bx, ax
        shl     bx, 1
        mov     word ptr cs:L2267A[bx], 1
        shl     bx, 1
        mov     word ptr cs:L226E0[bx], 0FFFFh
        mov     word ptr cs:L226E2[bx], 0FFFFh

        ; Restore the flags
reg_timer_popf:
        or      bh, 0
        push    cs
        call    reg_timer_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Register_Timer ENDP

; void far AIL_Release_Timer_Handle(int rel_timer)
;
; Releases a sound driver's timer, rel_timer; nothing for -1 or a free timer. Releasing the
; last one sets the PIT back to the BIOS's rate (divisor 0) and gives INT_TIMER back to the
; BIOS's handler. The PIT keeps its rate otherwise, even when the timer released had the
; shortest period.
;
; rel_timer, at [bp+6]: the timer handle, or -1.
;
; Returns nothing. Changes AX, BX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Release_Timer_Handle PROC FAR
        ARG     rel_timer:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Free the timer, if it is in use
        mov     bx, rel_timer
        cmp     bx, -1
        je      short rel_timer_popf
        shl     bx, 1
        cmp     word ptr cs:L2267A[bx], 0
        je      short rel_timer_popf
        mov     word ptr cs:L2267A[bx], 0

        ; The last one: PIT to divisor 0 (18.2 a second) and the BIOS's handler back
        dec     word ptr cs:L22610
        jne     short rel_timer_popf
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        call    _Set_PIT_Divisor
        add     sp, 2
        call    _Remove_Timer_Handler

        ; Restore the flags
rel_timer_popf:
        or      bh, 0
        push    cs
        call    rel_timer_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Release_Timer_Handle ENDP

; void far AIL_Release_All_Timers(void)
;
; Releases the sound drivers' timers 15 down to 0 (AIL_Release_Timer_Handle), which in the end
; gives the PIT and INT_TIMER back to the BIOS.
;
; Returns nothing. Changes AX, BX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Release_All_Timers PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli

        ; AIL_Release_Timer_Handle(15) down to (0)
        mov     si, 0Fh
rel_all_next:
        push    si
        call    _AIL_Release_Timer_Handle
        add     sp, 2
        dec     si
        jge     short rel_all_next

        ; Restore the flags
rel_all_popf:
        or      bh, 0
        push    cs
        call    rel_all_popf+1
        pop     di
        pop     si
        pop     ds
        ret
_AIL_Release_All_Timers ENDP

; void far AIL_Start_Timer(int start_timer)
;
; Starts a sound driver's timer, start_timer: a stopped timer (state 1) becomes running (2),
; so that Timer_Interrupt_Handler counts its time and calls it; a free or running one is left
; as it is. Its unreferenced neighbours below start all timers, stop one, and stop all.
;
; start_timer, at [bp+6]: the timer handle (0-16).
;
; Returns nothing. Changes BX; saves DS, SI, DI and the flags.
_AIL_Start_Timer PROC FAR
        ARG     start_timer:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Stopped (1) becomes running (2)
        mov     bx, start_timer
        shl     bx, 1
        cmp     word ptr cs:L2267A[bx], 1
        jne     short start_timer_popf
        mov     word ptr cs:L2267A[bx], 2

        ; Restore the flags
start_timer_popf:
        or      bh, 0
        push    cs
        call    start_timer_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
        ; Unreferenced code: at 0x22EE7 a routine that starts timers 15 down to 0, at 0x22F05
        ; one that stops timer [bp+6] (running to stopped), at 0x22F2D one that stops 15 down
        ; to 0
        db      1Eh, 56h, 57h, 9Ch, 0FAh, 0BEh, 0Fh, 0
        db      56h, 0Eh, 0E8h, 0CBh, 0FFh, 83h, 0C4h, 2
        db      4Eh, 7Dh, 0F5h, 80h, 0CFh, 0, 0Eh, 0E8h
        db      0FAh, 0FFh, 5Fh, 5Eh, 1Fh, 0CBh, 55h, 8Bh
        db      0ECh, 1Eh, 56h, 57h, 9Ch, 0FAh, 8Bh, 5Eh
        db      6, 0D1h, 0E3h, 2Eh, 83h, 0BFh
        dw      offset L2267A
        db      2, 75h, 7, 2Eh, 0C7h, 87h
        dw      offset L2267A
        db      1, 0, 80h
_AIL_Start_Timer ENDP

; void near Unused_Stop_Timer_Flags(void)
;
; Restores the flags for an unreferenced routine that stops a sound driver's timer: not a
; routine of its own but the iret of the flag restore (see the top) of the routine at 0x22F05,
; which ends here, followed by the one at 0x22F2D that stops timers 15 down to 0.
;
; Entered by that routine's push cs; call, with its flags pushed by pushf below the return
; address. Returns to the instruction after the call with the flags restored; changes nothing
; else.
_Unused_Stop_Timer_Flags PROC NEAR
        iret
        ; The rest of the routine at 0x22F05 (the or's operand byte, push cs, call back to the
        ; iret, pop di, si, ds, bp, retf), then the routine at 0x22F2D
        db      0, 0Eh, 0E8h, 0FAh, 0FFh, 5Fh, 5Eh, 1Fh
        db      5Dh, 0CBh, 1Eh, 56h, 57h, 9Ch, 0FAh, 0BEh
        db      0Fh, 0, 56h, 0Eh, 0E8h, 0CBh, 0FFh, 83h
        db      0C4h, 2, 4Eh, 7Dh, 0F5h, 80h, 0CFh, 0
        db      0Eh, 0E8h, 0FAh, 0FFh, 5Fh, 5Eh, 1Fh, 0CBh
_Unused_Stop_Timer_Flags ENDP

; void far AIL_Set_Timer_Period(int per_timer, unsigned long per_us)
;
; Sets how often a sound driver's timer is called: gives timer per_timer a period of per_us
; microseconds, its count from 0, and reprograms the PIT if the shortest period changes
; (Set_PIT_To_Shortest_Period). The timer keeps its state.
;
; per_timer, at [bp+6]: the timer handle (0-16).
; per_us, at [bp+8]: the period in microseconds.
;
; Returns nothing. Changes AX, BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Set_Timer_Period PROC FAR
        ARG     per_timer:WORD, per_us:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Keep the timer's state, and count it in use for Set_PIT_To_Shortest_Period
        mov     bx, per_timer
        shl     bx, 1
        mov     ax, word ptr cs:L2267A[bx]
        push    ax
        mov     word ptr cs:L2267A[bx], 1

        ; The new period, counted from 0
        shl     bx, 1
        mov     ax, word ptr per_us
        mov     dx, word ptr per_us+2
        mov     word ptr cs:L226E0[bx], ax
        mov     word ptr cs:L226E2[bx], dx
        mov     word ptr cs:L2269C[bx], 0
        mov     word ptr cs:L2269E[bx], 0

        ; Set the PIT to the shortest period
        call    _Set_PIT_To_Shortest_Period

        ; Put the state back
        pop     ax
        mov     bx, per_timer
        shl     bx, 1
        mov     word ptr cs:L2267A[bx], ax

        ; Restore the flags
per_popf:
        or      bh, 0
        push    cs
        call    per_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Set_Timer_Period ENDP

; void far AIL_Set_Timer_Frequency(int freq_timer, unsigned long freq_hz)
;
; Sets how often a sound driver's timer is called: has timer freq_timer called freq_hz times
; a second, a period of 1000000 / freq_hz microseconds (AIL_Set_Timer_Period). A rate of 0
; raises the divide-error interrupt.
;
; freq_timer, at [bp+6]: the timer handle (0-16).
; freq_hz, at [bp+8]: calls a second.
;
; Returns nothing. Changes AX, BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Set_Timer_Frequency PROC FAR
        ARG     freq_timer:WORD, freq_hz:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Period = 1000000 (000F4240h) / freq_hz
        push    word ptr freq_hz+2
        push    word ptr freq_hz
        push    ax                      ; push 0Fh
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0Fh
        pop     bp
        push    ax                      ; push 4240h
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 4240h
        pop     bp
        call    _Divide_Unsigned_Long
        add     sp, 8

        ; Set it
        push    dx
        push    ax
        push    freq_timer
        call    _AIL_Set_Timer_Period
        add     sp, 6

        ; Restore the flags
freq_popf:
        or      bh, 0
        push    cs
        call    freq_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
        ; Unreferenced code to Unused_Timer_Divisor_Flags's end: a routine that sets timer [bp+6]'s period from
        ; a PIT divisor [bp+8] (microseconds = divisor * 10000 / 11932; 0 gives
        ; PIT_PERIOD_MAX_US)
        db      55h, 8Bh, 0ECh, 1Eh, 56h, 57h, 9Ch, 0FAh
        db      83h, 7Eh, 8, 0, 75h, 8, 0B8h, 8Dh
        db      0D6h, 0BAh, 0, 0, 0EBh, 0Eh, 0B8h, 10h
        db      27h, 0BBh, 9Ch, 2Eh, 0F7h, 66h, 8, 0F7h
        db      0F3h, 0BAh, 0, 0, 52h, 50h, 0FFh, 76h
        db      6, 0Eh, 0E8h, 3Dh, 0FFh, 83h, 0C4h, 6
        db      80h
_AIL_Set_Timer_Frequency ENDP

; void near Unused_Timer_Divisor_Flags(void)
;
; Restores the flags for an unreferenced routine that sets a sound driver's timer's period
; from a PIT divisor: not a routine of its own but the iret of the flag restore (see the top)
; of the routine at 0x22FE1, whose tail follows.
;
; Entered by that routine's push cs; call, with its flags pushed by pushf below the return
; address. Returns to the instruction after the call with the flags restored; changes nothing
; else.
_Unused_Timer_Divisor_Flags PROC NEAR
        iret
        ; The rest of the routine at 0x22FE1: the or's operand byte, push cs, call back to the
        ; iret, pop di, si, ds, bp, retf
        db      0, 0Eh, 0E8h, 0FAh, 0FFh, 5Fh, 5Eh, 1Fh
        db      5Dh, 0CBh
_Unused_Timer_Divisor_Flags ENDP

; unsigned far AIL_Interrupt_Divisor(void)
;
; Tells a sound driver the rate of the timer interrupt: returns the PIT divisor last set
; (L22732). The address of this routine goes to each driver with AIL_DESCRIBE_DRIVER
; (AIL_Describe_Driver).
;
; Returns AX = the divisor, 0 for 65536. Changes AX; saves DS, SI, DI and the flags.
_AIL_Interrupt_Divisor PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli

        ; The divisor Set_PIT_Divisor keeps in L22732, read with interrupts off as the
        ; runtime's other reads of its data are
        mov     ax, word ptr cs:L22732

        ; Restore the flags
int_div_popf:
        or      bh, 0
        push    cs
        call    int_div_popf+1
        pop     di
        pop     si
        pop     ds
        ret
_AIL_Interrupt_Divisor ENDP

; int far AIL_Register_Driver(int far *drv_image)
;
; Registers a sound driver: the driver image loaded at drv_image, under a free driver handle.
; An AIL driver (its "Copyright" at AIL_DRV_COPYRIGHT) gets its own function table, and is
; refused if its description asks a later API version than this runtime's (L229C8), though
; its handle stays taken. A DIGPAK driver ("DIGPAK" at DIGPAK_ID_OFS) gets the adapter's
; table, L2338C; only one may be registered.
;
; drv_image, at [bp+6]: far address of the driver image in memory.
;
; Returns AX = the driver handle (0-15), or -1 if no handle is free or the image is neither or
; is refused. Changes BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Register_Driver PROC FAR
        ARG     drv_image:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Find a free driver handle among 0-15
        mov     word ptr cs:L227B8, 0
reg_drv_find:
        mov     si, word ptr cs:L227B8
        shl     si, 1
        shl     si, 1
        mov     ax, word ptr cs:L22734[si]
        or      ax, word ptr cs:L22736[si]
        je      short reg_drv_check
        inc     word ptr cs:L227B8
        cmp     word ptr cs:L227B8, 10h
        jne     short reg_drv_find
        mov     ax, 0FFFFh
        jmp     short reg_drv_popf

        ; A DIGPAK driver: "DIGPAK" at its DIGPAK_ID_OFS
reg_drv_check:
        les     di, drv_image
        cmp     word ptr es:[di+DIGPAK_ID_OFS], 4944h ; "DI"
        jne     short reg_drv_ail
        cmp     word ptr es:[di+DIGPAK_ID_OFS+2], 5047h ; "GP"
        jne     short reg_drv_ail
        cmp     word ptr es:[di+DIGPAK_ID_OFS+4], 4B41h ; "AK"
        je      short reg_drv_digpak

        ; Else an AIL driver: "Copyright" at AIL_DRV_COPYRIGHT
reg_drv_ail:
        mov     ax, 0FFFFh
        cmp     word ptr es:[di+AIL_DRV_COPYRIGHT], 6F43h ; "Co"
        jne     short reg_drv_popf
        cmp     word ptr es:[di+AIL_DRV_COPYRIGHT+2], 7970h ; "py"
        jne     short reg_drv_popf

        ; Its function table, at the offset its first word gives
        add     di, word ptr es:[di]
        mov     word ptr cs:L22734[si], di
        mov     word ptr cs:L22736[si], es

        ; Refuse it without a description, or if it asks a later API version than this
        ; runtime's. LATENT BUG: a refused driver's handle would stay taken, though the caller
        ; gets -1. The function table just set is not cleared; the game gives up on sound and
        ; quits when a driver is refused
        push    word ptr cs:L227B8
        push    cs
        call    near ptr _AIL_Describe_Driver
        add     sp, 2
        mov     es, dx
        mov     di, ax
        or      dx, ax
        mov     ax, 0FFFFh
        je      short reg_drv_popf
        mov     dx, word ptr es:[di].Driver_Description_api_version
        cmp     dx, word ptr cs:L229C8
        ja      short reg_drv_popf

        ; Registered: return its handle
reg_drv_done:
        mov     ax, word ptr cs:L227B8

        ; Restore the flags
reg_drv_popf:
        or      bh, 0
        push    cs
        call    reg_drv_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret

        ; DIGPAK: only one at a time
reg_drv_digpak:
        mov     ax, 0FFFFh
        cmp     word ptr cs:L23430, 0
        jne     short reg_drv_popf
        mov     word ptr cs:L23430, 1
        mov     ax, word ptr cs:L227B8
        mov     word ptr cs:L2342E, ax

        ; Keep its address as a .COM program sees itself, (segment - 10h):(offset + 100h)
        mov     ax, es
        sub     ax, DOS_PSP_PARAS
        add     di, DOS_COM_ORIGIN
        mov     word ptr cs:L23436, ax
        mov     word ptr cs:L23434, di

        ; The adapter's functions serve it; DIGPAK_Describe_Driver installs it on first use
        mov     word ptr cs:L22734[si], offset L2338C
        mov     word ptr cs:L22736[si], cs
        mov     word ptr cs:L23432, 0
        jmp     short reg_drv_done
_AIL_Register_Driver ENDP

; void far Unused_AIL_Release_Driver(int release_driver)
;
; Releases a sound driver's handle, release_driver (nothing for 16 or more): clears its
; function table, and the DIGPAK registration if it was the DIGPAK driver. Does not shut the
; driver down, release its service timer or clear its initialized flag. Unreferenced.
;
; release_driver, at [bp+6]: the driver handle.
;
; Returns nothing. Changes AX and BX; saves DS, SI, DI and the flags.
_Unused_AIL_Release_Driver PROC FAR
        ARG     release_driver:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Free the handle's function table, if it is a handle
        mov     bx, release_driver
        cmp     bx, 10h
        jae     short release_driver_popf
        shl     bx, 1
        shl     bx, 1
        mov     word ptr cs:L22734[bx], 0
        mov     word ptr cs:L22736[bx], 0

        ; The DIGPAK driver's handle: no DIGPAK driver registered now
        cmp     word ptr cs:L23430, 0
        je      short release_driver_popf
        mov     ax, release_driver
        cmp     ax, word ptr cs:L2342E
        jne     short release_driver_popf
        mov     word ptr cs:L23430, 0

        ; Restore the flags, with Unused_Release_Driver_Flags as the iret
release_driver_popf:
        db      80h                     ; or bh, 0, whose operand byte is the iret
; void near Unused_Release_Driver_Flags(void)
;
; Restores the flags for Unused_AIL_Release_Driver: the iret of its flag restore (see the
; top), the operand byte of the or above, which the push cs; call below reaches: a popf
; without the 286's bug.
;
; Entered by that call, with the flags pushed by pushf below the return address. Returns to
; the instruction after the call with the flags restored; changes nothing else.
_Unused_Release_Driver_Flags LABEL NEAR
        iret
        db      0
        push    cs
        call    _Unused_Release_Driver_Flags
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Unused_AIL_Release_Driver ENDP

; struct Driver_Description far *far AIL_Describe_Driver(int desc_driver)
;
; Gets a sound driver's description: asks driver desc_driver for it (AIL_DESCRIBE_DRIVER),
; handing it the address of AIL_Interrupt_Divisor, through which the driver can read the PIT
; divisor.
;
; desc_driver, at [bp+6]: the driver handle.
;
; Returns DX:AX = far address of the description (Driver_Description, AIL_DESC_SERVICE_RATE),
; or 0:0 if the handle is free. Changes BX, CX and ES, and what the driver changes.
_AIL_Describe_Driver PROC FAR
        ARG     desc_driver:WORD
        push    bp
        mov     bp, sp

        ; Call_Driver_Function(desc_driver, AIL_Interrupt_Divisor) for AIL_DESCRIBE_DRIVER
        push    ax                      ; push the segment of AIL_Interrupt_Divisor
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], AIL_TEXT
        pop     bp
        push    ax                      ; push its offset
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], offset _AIL_Interrupt_Divisor
        pop     bp
        push    desc_driver
        mov     ax, AIL_DESCRIBE_DRIVER
        call    _Call_Driver_Function
        add     sp, 6
        pop     bp
        ret
_AIL_Describe_Driver ENDP

; int far AIL_Detect_Device(int driver, int io, int irq, int dma, int drq)
;
; Asks a sound driver whether its card is there (AIL_DETECT_DEVICE): whether the card of
; driver answers at the I/O port io, IRQ irq, DMA channel dma and DRQ drq.
;
; Takes its arguments on the stack as Call_Driver_Function does: driver at [sp+4], then io,
; irq, dma and drq.
;
; Returns AX nonzero if it does, 0 if not or the driver lacks the function. Changes BX, CX
; and ES, and what the driver changes.
_AIL_Detect_Device PROC FAR
        mov     ax, AIL_DETECT_DEVICE
        jmp     near ptr _Call_Driver_Function
_AIL_Detect_Device ENDP

; void far AIL_Init_Driver(int init_driver, int init_io, int init_irq, int init_dma, int init_drq)
;
; Sets a sound driver up for its card: initializes driver init_driver for the card at the
; port, IRQ, DMA channel and DRQ given (AIL_INIT_DRIVER), and marks it initialized. If its
; description asks for a service rate and it has a service routine (AIL_SERVE_DRIVER), first
; registers a timer that calls the routine at that rate, and starts it once the driver is set
; up. Nothing for a handle of 16 or more.
;
; init_driver, at [bp+6]: the driver handle.
; init_io, init_irq, init_dma, init_drq, at [bp+8] to [bp+0Eh]: the card's I/O port, IRQ, DMA
; channel and DRQ.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI,
; DI and the flags.
_AIL_Init_Driver PROC FAR
        ARG     init_driver:WORD, init_io:WORD, init_irq:WORD, init_dma:WORD, init_drq:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Only a handle under 16
        cmp     init_driver, 10h
        jb      short init_drv_rate
        jmp     near ptr init_drv_popf

        ; The service rate its description asks for, -1 for none. LATENT BUG: a free handle
        ; would be marked as an initialized driver, its service rate read from the interrupt
        ; vectors. Its description is 0:0, so the rate is read at 0:14h, and L22794 is set
        ; below; the game passes only handles it registered
init_drv_rate:
        mov     word ptr cs:L227BE, 0FFFFh
        push    init_driver
        call    _AIL_Describe_Driver
        add     sp, 2
        mov     es, dx
        mov     di, ax
        mov     si, word ptr es:[di+AIL_DESC_SERVICE_RATE]
        cmp     si, -1
        je      short init_drv_card

        ; Its service routine
        mov     ax, AIL_SERVE_DRIVER
        mov     bx, init_driver
        call    _Find_Driver_Function
        mov     bx, ax
        or      bx, dx
        je      short init_drv_card

        ; A timer to call it, kept as the driver's
        mov     es, dx
        mov     bx, ax
        push    es
        push    bx
        call    _AIL_Register_Timer
        add     sp, 4
        mov     bx, init_driver
        shl     bx, 1
        mov     word ptr cs:L22774[bx], ax
        mov     word ptr cs:L227BE, ax

        ; ... at the service rate: AIL_Set_Timer_Frequency(timer, rate). LATENT BUG: a driver
        ; set up with all 16 timers taken would stop timer 15 and timer 16, the BIOS's clock.
        ; The timer is then -1, and AIL_Set_Timer_Period writes its period over timer 16's
        ; count and its count over the states of timers 15 and 16, freeing them; the game
        ; registers no more than two timers, for its music and digi drivers
        push    ax                      ; push 0, the rate's high word
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    si
        push    ax
        call    _AIL_Set_Timer_Frequency
        add     sp, 6

        ; Set the card up
init_drv_card:
        push    init_drq
        push    init_dma
        push    init_irq
        push    init_io
        push    init_driver
        mov     ax, AIL_INIT_DRIVER
        call    _Call_Driver_Function
        add     sp, 0Ah

        ; Initialized; start its service timer, if any
        mov     bx, init_driver
        shl     bx, 1
        mov     word ptr cs:L22794[bx], 1
        cmp     word ptr cs:L227BE, -1
        je      short init_drv_popf
        push    word ptr cs:L227BE
        call    _AIL_Start_Timer
        add     sp, 2

        ; Restore the flags
init_drv_popf:
        or      bh, 0
        push    cs
        call    init_drv_popf+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Init_Driver ENDP

; Stack slots of AIL_Shutdown_Driver, which has no BP frame and reads them through BX = SP
; (far call: ss:[bx+0] return offset, ss:[bx+2] return segment)
shut_driver     EQU     <word ptr ss:[bx+4]>    ; driver handle; the sign-off text follows

; void far AIL_Shutdown_Driver(int shut_driver, char far *msg)
;
; Shuts a sound driver down: driver shut_driver, if it was initialized, releases its service
; timer and jumps to its AIL_SHUTDOWN_DRIVER with the far sign-off text that follows on the
; stack. Nothing for a handle of 16 or more or a driver not initialized.
;
; shut_driver, at ss:[sp+4]: the driver handle; msg, at ss:[sp+6]: far address of the
; sign-off text, or 0.
;
; Returns what the driver returns (AX as on entry if it shuts none down). Changes AX, BX, CX,
; DX and ES, and what the driver changes.
_AIL_Shutdown_Driver PROC FAR
        ; The handle, if under 16
        mov     bx, sp
        mov     bx, shut_driver
        cmp     bx, 10h
        jae     short shut_drv_none

        ; Only an initialized driver, which is so no longer
        shl     bx, 1
        mov     dx, 0
        xchg    word ptr cs:L22794[bx], dx
        cmp     dx, 0
        je      short shut_drv_none

        ; Release its service timer. LATENT BUG: a driver shut down, set up again without a
        ; service rate and shut down once more would stop another driver's service timer. The
        ; released handle stays in L22774, which AIL_Init_Driver sets only when it registers a
        ; timer, and may since have gone to another driver; the game sets no driver up after
        ; it shuts one down
        mov     dx, word ptr cs:L22774[bx]
        cmp     dx, -1
        je      short shut_drv_call
        push    dx
        call    _AIL_Release_Timer_Handle
        add     sp, 2

        ; Hand over to the driver, with our caller's arguments still on the stack
shut_drv_call:
        mov     ax, AIL_SHUTDOWN_DRIVER
        jmp     near ptr _Call_Driver_Function

        ; Nothing to shut down
shut_drv_none:
        ret
        ; Unreferenced stubs, each mov ax, n and a jump to Call_Driver_Function: AIL_INDEX_VOC_BLOCK,
        ; AIL_REGISTER_SOUND_BUFFER, AIL_FORMAT_SOUND_BUFFER, AIL_SOUND_BUFFER_STATUS
        db      0B8h, 78h, 0, 0E9h, 90h, 0F7h, 0B8h, 79h
        db      0, 0E9h, 8Ah, 0F7h, 0B8h, 86h, 0, 0E9h
        db      84h, 0F7h, 0B8h, 7Ah, 0, 0E9h, 7Eh, 0F7h
_AIL_Shutdown_Driver ENDP

; The API routines from here to AIL_Set_Relative_Volume call one driver function each, through
; Call_Driver_Function, which they jump to with the function's number in AX: the first
; argument on the stack (at ss:[sp+4]) is the driver handle, the rest go to the function as
; they are. Each returns what the function returns (DX:AX = 0:0 if the driver lacks it), and
; changes BX, CX and ES and what the driver changes.

; void far AIL_Play_VOC_File(int driver, int far *voc, int marker)
;
; Makes a VOC file the digitised sound to play (AIL_PLAY_VOC_FILE): the VOC file at voc, from
; the block after marker (-1: from the start), for digital driver driver.
;
; Returns nothing the game reads.
_AIL_Play_VOC_File PROC FAR
        mov     ax, AIL_PLAY_VOC_FILE
        jmp     near ptr _Call_Driver_Function
_AIL_Play_VOC_File ENDP

; void far AIL_Format_VOC_File(int driver, int far *voc, int marker)
;
; Readies a VOC file's digitised sound for the card (AIL_FORMAT_VOC_FILE): converts the
; samples of the VOC file at voc, from the block after marker (-1: from the start), to the
; card's form, in place.
;
; Returns nothing the game reads.
_AIL_Format_VOC_File PROC FAR
        mov     ax, AIL_FORMAT_VOC_FILE
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stub: AIL_VOC_PLAYBACK_STATUS
        db      0B8h, 7Ch, 0, 0E9h, 6Ch, 0F7h
_AIL_Format_VOC_File ENDP

; void far AIL_Start_Digital_Playback(int driver)
;
; Starts the digitised sound (AIL_START_DIGITAL_PLAYBACK): the VOC file or the queued sound
; buffers of digital driver driver.
;
; Returns nothing the game reads.
_AIL_Start_Digital_Playback PROC FAR
        mov     ax, AIL_START_DIGITAL_PLAYBACK
        jmp     near ptr _Call_Driver_Function
_AIL_Start_Digital_Playback ENDP

; void far AIL_Stop_Digital_Playback(int driver)
;
; Stops the digitised sound playing (AIL_STOP_DIGITAL_PLAYBACK) on digital driver driver.
;
; Returns nothing the game reads.
_AIL_Stop_Digital_Playback PROC FAR
        mov     ax, AIL_STOP_DIGITAL_PLAYBACK
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stubs for driver functions 7Fh to 84h
        db      0B8h, 7Fh, 0, 0E9h, 5Ah, 0F7h, 0B8h, 80h
        db      0, 0E9h, 54h, 0F7h, 0B8h, 81h, 0, 0E9h
        db      4Eh, 0F7h, 0B8h, 82h, 0, 0E9h, 48h, 0F7h
        db      0B8h, 83h, 0, 0E9h, 42h, 0F7h, 0B8h, 84h
        db      0, 0E9h, 3Ch, 0F7h
_AIL_Stop_Digital_Playback ENDP

; unsigned far AIL_State_Table_Size(int driver)
;
; Asks the music driver how much memory a sequence's state needs (AIL_STATE_TABLE_SIZE).
;
; Returns AX = bytes of a sequence's state table (DX the high word, which the game does not
; read).
_AIL_State_Table_Size PROC FAR
        mov     ax, AIL_STATE_TABLE_SIZE
        jmp     near ptr _Call_Driver_Function
_AIL_State_Table_Size ENDP

; int far AIL_Register_Sequence(int driver, int far *xmidi, int sequence, long state,
;                   long controllers)
;
; Readies a piece of music for the music driver (AIL_REGISTER_SEQUENCE): sequence number
; `sequence` of the XMIDI file at xmidi, kept in the state table at the far address state,
; with the controller settings at controllers (0 for none).
;
; Returns AX = the sequence handle, or -1.
_AIL_Register_Sequence PROC FAR
        mov     ax, AIL_REGISTER_SEQUENCE
        jmp     near ptr _Call_Driver_Function
_AIL_Register_Sequence ENDP

; void far AIL_Release_Sequence(int driver, int sequence)
;
; Frees a piece of music's sequence handle (AIL_RELEASE_SEQUENCE).
;
; Returns nothing the game reads.
_AIL_Release_Sequence PROC FAR
        mov     ax, AIL_RELEASE_SEQUENCE
        jmp     near ptr _Call_Driver_Function
_AIL_Release_Sequence ENDP

; unsigned far AIL_Timbre_Cache_Size(int driver)
;
; Asks the music driver how big a timbre cache it wants (AIL_TIMBRE_CACHE_SIZE).
;
; Returns AX = bytes the music driver's timbre cache should have, 0 for none.
_AIL_Timbre_Cache_Size PROC FAR
        mov     ax, AIL_TIMBRE_CACHE_SIZE
        jmp     near ptr _Call_Driver_Function
_AIL_Timbre_Cache_Size ENDP

; void far AIL_Define_Timbre_Cache(int driver, int far *cache, unsigned bytes)
;
; Gives the music driver its timbre cache (AIL_DEFINE_TIMBRE_CACHE): bytes bytes at cache.
;
; Returns nothing the game reads.
_AIL_Define_Timbre_Cache PROC FAR
        mov     ax, AIL_DEFINE_TIMBRE_CACHE
        jmp     near ptr _Call_Driver_Function
_AIL_Define_Timbre_Cache ENDP

; unsigned far AIL_Timbre_Request(int driver, int sequence)
;
; Asks which instrument a piece of music still needs loaded (AIL_TIMBRE_REQUEST).
;
; Returns AX = bank * 256 + patch of a timbre the sequence still needs, 0FFFFh when it has
; them all.
_AIL_Timbre_Request PROC FAR
        mov     ax, AIL_TIMBRE_REQUEST
        jmp     near ptr _Call_Driver_Function
_AIL_Timbre_Request ENDP

; void far AIL_Install_Timbre(int driver, int bank, int patch, int far *timbre)
;
; Loads an instrument for the music (AIL_INSTALL_TIMBRE): the timbre data at timbre, as bank
; and patch, into the music driver's cache.
;
; Returns nothing the game reads.
_AIL_Install_Timbre PROC FAR
        mov     ax, AIL_INSTALL_TIMBRE
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stubs for driver functions 9Dh to 9Fh
        db      0B8h, 9Dh, 0, 0E9h, 0Ch, 0F7h, 0B8h, 9Eh
        db      0, 0E9h, 6, 0F7h, 0B8h, 9Fh, 0, 0E9h
        db      0, 0F7h
_AIL_Install_Timbre ENDP

; void far AIL_Start_Sequence(int driver, int sequence)
;
; Starts a piece of music playing (AIL_START_SEQUENCE).
;
; Returns nothing the game reads.
_AIL_Start_Sequence PROC FAR
        mov     ax, AIL_START_SEQUENCE
        jmp     near ptr _Call_Driver_Function
_AIL_Start_Sequence ENDP

; void far AIL_Stop_Sequence(int driver, int sequence)
;
; Stops a piece of music playing (AIL_STOP_SEQUENCE).
;
; Returns nothing the game reads.
_AIL_Stop_Sequence PROC FAR
        mov     ax, AIL_STOP_SEQUENCE
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stub for driver function 0ADh
        db      0B8h, 0ADh, 0, 0E9h, 0EEh, 0F6h
_AIL_Stop_Sequence ENDP

; int far AIL_Sequence_Status(int driver, int sequence)
;
; Asks whether a piece of music is still playing (AIL_SEQUENCE_STATUS).
;
; Returns AX = 1 while the sequence plays, 2 once done.
_AIL_Sequence_Status PROC FAR
        mov     ax, AIL_SEQUENCE_STATUS
        jmp     near ptr _Call_Driver_Function
_AIL_Sequence_Status ENDP

; int far AIL_Relative_Volume(int driver, int sequence)
;
; Asks a piece of music's volume (AIL_RELATIVE_VOLUME).
;
; Returns AX = the sequence's volume, percent.
_AIL_Relative_Volume PROC FAR
        mov     ax, AIL_RELATIVE_VOLUME
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stub for driver function 0B0h
        db      0B8h, 0B0h, 0, 0E9h, 0DCh, 0F6h
_AIL_Relative_Volume ENDP

; int far AIL_Set_Relative_Volume(int driver, int sequence, int percent, int milliseconds)
;
; Sets a piece of music's volume (AIL_SET_RELATIVE_VOLUME): brings the sequence's volume to
; percent over milliseconds. After it lie the DIGPAK adapter's function table, description
; and data.
;
; Returns what the driver returns, which the game does not read.
_AIL_Set_Relative_Volume PROC FAR
        mov     ax, AIL_SET_RELATIVE_VOLUME
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stubs for driver functions 0B2h to 0B7h and 0B9h to 0C2h
        db      0B8h, 0B2h, 0, 0E9h, 0D0h, 0F6h, 0B8h, 0B3h
        db      0, 0E9h, 0CAh, 0F6h, 0B8h, 0B4h, 0, 0E9h
        db      0C4h, 0F6h, 0B8h, 0B5h, 0, 0E9h, 0BEh, 0F6h
        db      0B8h, 0B6h, 0, 0E9h, 0B8h, 0F6h, 0B8h, 0B7h
        db      0, 0E9h, 0B2h, 0F6h, 0B8h, 0B9h, 0, 0E9h
        db      0ACh, 0F6h, 0B8h, 0BAh, 0, 0E9h, 0A6h, 0F6h
        db      0B8h, 0BBh, 0, 0E9h, 0A0h, 0F6h, 0B8h, 0BCh
        db      0, 0E9h, 9Ah, 0F6h, 0B8h, 0BDh, 0, 0E9h
        db      94h, 0F6h, 0B8h, 0BEh, 0, 0E9h, 8Eh, 0F6h
        db      0B8h, 0BFh, 0, 0E9h, 88h, 0F6h, 0B8h, 0C0h
        db      0, 0E9h, 82h, 0F6h, 0B8h, 0C1h, 0, 0E9h
        db      7Ch, 0F6h, 0B8h, 0C2h, 0, 0E9h, 76h, 0F6h
; The DIGPAK adapter: the function table and description that make a DIGPAK driver an AIL
; digitised-sound driver, and its data
L2338C LABEL BYTE                       ; function table of the DIGPAK driver's handle
        dw      AIL_DESCRIBE_DRIVER, offset _DIGPAK_Describe_Driver, AIL_DETECT_DEVICE, offset _DIGPAK_Detect_Device
        dw      AIL_INIT_DRIVER, offset _DIGPAK_Init_Driver, AIL_SHUTDOWN_DRIVER, offset _DIGPAK_Shutdown_Driver
        dw      AIL_PLAY_VOC_FILE, offset _DIGPAK_Play_VOC_File, AIL_START_DIGITAL_PLAYBACK, offset _DIGPAK_Start_Digital_Playback
        dw      AIL_STOP_DIGITAL_PLAYBACK, offset _DIGPAK_Stop_Digital_Playback, AIL_VOC_PLAYBACK_STATUS, offset _DIGPAK_VOC_Playback_Status
        dw      AIL_INDEX_VOC_BLOCK, offset _DIGPAK_Index_VOC_Block, AIL_REGISTER_SOUND_BUFFER, offset _DIGPAK_Register_Sound_Buffer
        dw      AIL_SOUND_BUFFER_STATUS, offset _DIGPAK_Sound_Buffer_Status, AIL_FORMAT_VOC_FILE, offset _DIGPAK_Format_VOC_File
        dw      AIL_FORMAT_SOUND_BUFFER, offset _DIGPAK_Format_Sound_Buffer, AIL_FN_END
L233C2 LABEL BYTE                       ; its description (AIL_DESCRIBE_DRIVER):
        dw      0D2h                    ; API version it needs, 210 (2.10)
        dw      AIL_DRVR_DSP            ; driver type
        db      'VOC', 0                ; suffix of its data files
        dw      offset L233DA           ; far address of its device names: offset
L233CC LABEL BYTE                       ; ... and segment (set by DIGPAK_Describe_Driver)
        db      0, 0, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh ; default I/O port, IRQ, DMA, DRQ:
        db      0FFh, 0FFh                               ; -1 each, none
L233D6 LABEL BYTE                       ; AIL_DESC_SERVICE_RATE: -1, or 0 for a driver that
        db      0, 0, 0, 0              ; uses the timer; then a word 0
L233DA LABEL BYTE                       ; device names: the driver's name, then an empty one
        db      0
L233DB LABEL BYTE
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0
L2342A LABEL BYTE                       ; far address of the DIGPAK entry being called:
        db      0, 0                    ; offset
L2342C LABEL BYTE                       ; ... and segment
        db      0, 0
L2342E LABEL BYTE                       ; driver handle of the DIGPAK driver
        db      0, 0
L23430 LABEL BYTE                       ; 1 while a DIGPAK driver is registered
        db      0, 0
L23432 LABEL BYTE                       ; 1 once DIGPAK_Describe_Driver has installed it
        db      0, 0
L23434 LABEL BYTE                       ; the DIGPAK image, as its .COM address
        db      0, 0                    ; (segment - 10h):(offset + 100h): offset
L23436 LABEL BYTE                       ; ... and segment
        db      0, 0
L23438 LABEL BYTE                       ; its capabilities, DIGPAK_CAP_*
        db      0, 0
; The DIGPAK sound being played (DIGPAK_Play_Next_Piece)
L2343A LABEL BYTE                       ; far address of the samples: offset
        db      0, 0
L2343C LABEL BYTE                       ; ... and segment
        db      0, 0
L2343E LABEL BYTE                       ; their length
        db      0, 0
L23440 LABEL BYTE                       ; far address of the status word, L23484: offset
        db      0, 0
L23442 LABEL BYTE                       ; ... and segment
        db      0, 0
L23444 LABEL BYTE                       ; frequency, Hz
        db      0, 0
; The DIGPAK sound being converted (DIGPAK_Massage_Samples)
L23446 LABEL BYTE                       ; far address of the samples: offset
        db      0, 0
L23448 LABEL BYTE                       ; ... and segment
        db      0, 0
L2344A LABEL BYTE                       ; their length
        db      0, 0
L2344C LABEL BYTE                       ; far address of the status word, L23484: offset
        db      0, 0
L2344E LABEL BYTE                       ; ... and segment
        db      0, 0
L23450 LABEL BYTE                       ; frequency, Hz
        db      0, 0
; The two sound buffers (AIL_REGISTER_SOUND_BUFFER), a word each per table
L23452 LABEL BYTE                       ; far address of the samples: offset
        db      0, 0, 0, 0
L23456 LABEL BYTE                       ; ... and segment
        db      0, 0, 0, 0
L2345A LABEL BYTE                       ; bytes of samples: low word
        db      0, 0, 0, 0
L2345E LABEL BYTE                       ; ... high word
        db      0, 0, 0, 0
L23462 LABEL BYTE                       ; VOC time constant
        db      0, 0, 0, 0
L23466 LABEL BYTE                       ; status (AIL_DAC_*): buffer 0
        db      0, 0
L23468 LABEL BYTE                       ; ... buffer 1
        db      0, 0
L2346A LABEL BYTE                       ; 1: playing the buffers, 0: playing a VOC file
        db      0, 0
L2346C LABEL BYTE                       ; the VOC file's status, AIL_DAC_*
        db      0, 0
L2346E LABEL BYTE                       ; the buffer playing, times 2
        db      0, 0
L23470 LABEL BYTE                       ; far address of the VOC block next to play: offset
        db      0, 0
L23472 LABEL BYTE                       ; ... and segment
        db      0, 0
L23474 LABEL BYTE                       ; far address of the block after VOC_REPEAT: offset
        db      0, 0
L23476 LABEL BYTE                       ; ... and segment
        db      0, 0
L23478 LABEL BYTE                       ; repeats left, VOC_REPEAT_FOREVER for no end
        db      0, 0
L2347A LABEL BYTE                       ; far address of the samples left to play: offset
        db      0, 0
L2347C LABEL BYTE                       ; ... and segment
        db      0, 0
L2347E LABEL BYTE                       ; bytes left to play: low word
        db      0, 0
L23480 LABEL BYTE                       ; ... high word (2 bytes spare)
        db      0, 0, 0, 0
L23484 LABEL BYTE                       ; the status word DIGPAK keeps for the sound
        db      0, 0
L23486 LABEL BYTE                       ; the timer the adapter registers (DIGPAK_Init_Driver)
        db      0, 0
L23488 LABEL BYTE                       ; 1 while Timer_Interrupt_Handler has INT_TIMER, 0 while DIGPAK
        db      0, 0                    ; has it
_AIL_Set_Relative_Volume ENDP

; void far Give_Timer_To_DIGPAK(void)
;
; Lets a DIGPAK sound have the timer interrupt: before the sound starts, a DIGPAK driver that
; uses the timer takes IRQ 0 while it plays, so while timers are registered this gives
; INT_TIMER back to the handler before Install_Timer_Handler (Remove_Timer_Handler). The
; runtime's timers stop until Take_Timer_From_DIGPAK.
;
; Returns nothing. Changes AX, DX and ES; saves DS, SI and DI.
_Give_Timer_To_DIGPAK PROC FAR
        push    ds
        push    si
        push    di

        ; Only for a driver that uses the timer, while Timer_Interrupt_Handler has INT_TIMER
        test    word ptr cs:L23438, DIGPAK_CAP_USES_TIMER
        je      short give_timer_done
        cmp     word ptr cs:L22610, 0
        je      short give_timer_done
        cmp     word ptr cs:L23488, 0
        je      short give_timer_done

        ; Hand the interrupt over
        call    _Remove_Timer_Handler
        mov     word ptr cs:L23488, 0
        jmp     short give_timer_done

        ; Unreached: tell the driver the PIT divisor the runtime uses
        mov     ax, DIGPAK_SET_TIMER_RATE
        mov     dx, word ptr cs:L22732
        int     INT_DIGPAK
give_timer_done:
        pop     di
        pop     si
        pop     ds
        ret
_Give_Timer_To_DIGPAK ENDP

; void far Take_Timer_From_DIGPAK(void)
;
; Takes the timer interrupt back for the sound drivers' timers after a DIGPAK sound, undoing
; Give_Timer_To_DIGPAK: if it handed INT_TIMER over while timers are registered, sets the PIT
; back to the runtime's divisor and installs Timer_Interrupt_Handler again.
;
; Returns nothing. Changes AX, BX, DX and ES; saves DS, SI and DI.
_Take_Timer_From_DIGPAK PROC FAR
        push    ds
        push    si
        push    di

        ; Only for a driver that uses the timer, while DIGPAK has INT_TIMER
        test    word ptr cs:L23438, DIGPAK_CAP_USES_TIMER
        je      short take_timer_done
        cmp     word ptr cs:L22610, 0
        je      short take_timer_done
        cmp     word ptr cs:L23488, 0
        jne     short take_timer_done

        ; The runtime's PIT divisor (the driver may have changed it), and its handler
        call    _AIL_Interrupt_Divisor
        push    ax
        call    _Set_PIT_Divisor
        add     sp, 2
        call    _Install_Timer_Handler
        mov     word ptr cs:L23488, 1
take_timer_done:
        pop     di
        pop     si
        pop     ds
        ret
_Take_Timer_From_DIGPAK ENDP

; long far Unused_Far_Address_Difference(unsigned off1, unsigned seg1, unsigned off2, unsigned seg2)
;
; Measures the bytes between two far addresses, such as two places in a sound's samples: from
; seg1:off1 to seg2:off2, from their linear (20-bit) addresses. Unreferenced.
;
; off1, seg1, at [bp+6] and [bp+8]: the first far address.
; off2, seg2, at [bp+0Ah] and [bp+0Ch]: the second.
;
; Returns DX:AX = seg2:off2 less seg1:off1, in bytes. Changes BX and CX; saves DS, SI and DI.
_Unused_Far_Address_Difference PROC FAR
        ARG     off1:WORD, seg1:WORD, off2:WORD, seg2:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; DX:AX = seg2 * 16 + off2, the second linear address
        mov     ax, seg2
        mov     dx, 0
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        add     ax, off2
        adc     dx, 0

        ; CX:BX = seg1 * 16 + off1, the first
        mov     bx, seg1
        mov     cx, 0
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, off1
        adc     cx, 0

        ; The difference
        sub     ax, bx
        sbb     dx, cx
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Unused_Far_Address_Difference ENDP

; int far Get_VOC_Block_Type(void)
;
; Reads what kind of block the VOC file being played has reached: the type byte (VOC_*) of
; the block at L23470.
;
; Returns AX = the block's type, VOC_END for the file's end. Changes AX; saves DS, SI and DI.
_Get_VOC_Block_Type PROC FAR
        push    ds
        push    si
        push    di

        ; The type is the block's first byte
        lds     si, dword ptr cs:L23470
        lodsb
        mov     ah, 0
        pop     di
        pop     si
        pop     ds
        ret
_Get_VOC_Block_Type ENDP

; int far Get_VOC_Marker_Number(void)
;
; Reads which marker the VOC file being played has reached: the number of the block at
; L23470 if it is a marker (VOC_MARKER).
;
; Returns AX = the marker's number, or -1 if the block is not a marker. Changes AX; saves DS,
; SI and DI.
_Get_VOC_Marker_Number PROC FAR
        push    ds
        push    si
        push    di

        ; -1 unless the block is a marker (the mov keeps the compare's flags) ...
        lds     si, dword ptr cs:L23470
        cmp     byte ptr [si], VOC_MARKER
        mov     ax, 0FFFFh
        jne     short marker_number_done

        ; ... whose body is its number, a word
        mov     ax, word ptr [si+VOC_BLOCK_BODY]
marker_number_done:
        pop     di
        pop     si
        pop     ds
        ret
_Get_VOC_Marker_Number ENDP

; unsigned long far VOC_Time_Constant_To_Rate(int time_constant)
;
; Turns a VOC time constant into the sample rate a digitised sound plays at: 1000000 / (256 -
; time_constant) Hz (Divide_Unsigned_Long).
;
; time_constant, at [bp+6]: the time constant, in its low byte; the high byte, a sound
; block's packing when the word is read from one, is ignored.
;
; Returns DX:AX = the sample rate, Hz. Changes AX, BX, CX and DX; saves DS, SI and DI.
_VOC_Time_Constant_To_Rate PROC FAR
        ARG     time_constant:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The divisor: 256 less the constant's low byte, so 1 to 256
        mov     bx, time_constant
        mov     bh, 0
        mov     ax, 100h
        sub     ax, bx

        ; Divide_Unsigned_Long(1000000, 256 - time_constant)
        push    ax                      ; push 0, the divisor's high word
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    ax                      ; its low word
        push    ax                      ; push 0Fh, 1000000's high word
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0Fh
        pop     bp
        push    ax                      ; push 4240h, its low word
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 4240h
        pop     bp
        call    _Divide_Unsigned_Long
        add     sp, 8
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_VOC_Time_Constant_To_Rate ENDP

; void far DIGPAK_Massage_Samples(int sample_rate, void far *samples, unsigned long sample_len)
;
; Readies a digitised sound's samples for the card: converts them in place to the DIGPAK
; driver's own form (DIGPAK_MASSAGE), 32 KB at a time. Nothing for a driver that plays
; samples as they are (no DIGPAK_CAP_MASSAGE).
;
; sample_rate, at [bp+6]: the rate they play at, Hz.
; samples, at [bp+8]: far address of the samples.
; sample_len, at [bp+0Ch]: bytes of samples; counted down to the last piece's.
;
; Returns nothing. Changes AX and CX, and what the driver changes; saves DS, SI and DI.
_DIGPAK_Massage_Samples PROC FAR
        ARG     sample_rate:WORD, samples:DWORD, sample_len:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Only for a driver that needs it
        test    word ptr cs:L23438, DIGPAK_CAP_MASSAGE
        jne     short massage_start
        jmp     near ptr massage_done

        ; The sound structure L23446 for DIGPAK: the status word and the rate
massage_start:
        mov     word ptr cs:L2344C, offset L23484
        mov     word ptr cs:L2344E, cs
        mov     ax, sample_rate
        mov     word ptr cs:L23450, ax
        lds     si, samples

        ; Each piece: its samples start at DS:SI
massage_piece:
        mov     word ptr cs:L23446, si
        mov     word ptr cs:L23448, ds

        ; More than 32 KB left: convert 32 KB of them
        cmp     word ptr sample_len+2, 0
        ja      short massage_32k
        cmp     word ptr sample_len, 8000h
        jbe     short massage_rest
massage_32k:
        mov     word ptr cs:L2344A, 8000h
        push    ds
        push    si
        push    cs
        pop     ds
        mov     si, offset L23446
        mov     ax, DIGPAK_MASSAGE
        int     INT_DIGPAK
        pop     si
        pop     ds

        ; Step DS:SI 32 KB on: CX:BX = its linear address, DS * 16 + SI, plus 8000h ...
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, 8000h
        adc     cx, 0

        ; ... back to segment and offset, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx

        ; 32 KB fewer left
        sub     word ptr sample_len, 8000h
        sbb     word ptr sample_len+2, 0
        jmp     short massage_piece

        ; Convert the rest, 32 KB or less, if any
massage_rest:
        mov     cx, word ptr sample_len
        jcxz    short massage_done
        mov     word ptr cs:L2344A, cx
        push    cs
        pop     ds
        mov     si, offset L23446
        mov     ax, DIGPAK_MASSAGE
        int     INT_DIGPAK
massage_done:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Massage_Samples ENDP

; void far DIGPAK_Set_Callback(void (far *callback)(void))
;
; Sets what happens when the digitised sound playing ends: has the DIGPAK driver call
; callback then, with DS set to this segment (DIGPAK_SET_CALLBACK), or nothing for 0:0.
;
; callback, at [bp+6]: far address of the routine, or 0:0.
;
; Returns nothing. Changes AX, BX and DX, and what the driver changes; saves DS, SI and DI.
_DIGPAK_Set_Callback PROC FAR
        ARG     callback:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The callback's DS: this segment, which holds the data it works on
        mov     ax, cs
        mov     ds, ax

        ; BX = its offset, DX = its segment
        mov     bx, word ptr callback
        mov     dx, word ptr callback+2
        mov     ax, DIGPAK_SET_CALLBACK
        int     INT_DIGPAK
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Set_Callback ENDP

; void far VOC_Piece_End_Callback(void)
;
; Plays a VOC file's digitised sound on when a piece of it ends: the DIGPAK driver's callback
; (DIGPAK_Set_Callback), which plays the next piece, up to 32 KB, of the block, or else goes on
; to the blocks after it (Play_VOC_Blocks).
;
; Called by the driver from its interrupt, with DS = this segment. First takes INT_TIMER back
; for the runtime's timers (Take_Timer_From_DIGPAK); playing the next piece hands it over again.
;
; Returns nothing. Changes AX, BX, CX, DX, ES and the direction flag (cleared), and what the
; driver changes; saves DS, SI and DI.
_VOC_Piece_End_Callback PROC FAR
        ; String steps forward, whatever the interrupted code had, and the timer back
        cld
        call    _Take_Timer_From_DIGPAK

        ; More of this block: play it
        mov     ax, word ptr cs:L2347E
        or      ax, word ptr cs:L23480
        je      short voc_end_next_block
        push    cs
        call    near ptr _DIGPAK_Play_Next_Piece
        jmp     short voc_end_done

        ; Else on from the next block
voc_end_next_block:
        push    cs
        call    near ptr _Next_VOC_Block
        push    cs
        call    near ptr _Play_VOC_Blocks
voc_end_done:
        ret
_VOC_Piece_End_Callback ENDP

; void far Sound_Buffer_Piece_End_Callback(void)
;
; Plays the sound buffers on when a piece of one ends: the DIGPAK driver's callback
; (DIGPAK_Set_Callback), which plays the next piece, up to 32 KB, of the buffer, or else marks
; the buffer done and starts the other one if it waits to play (Find_Waiting_Sound_Buffer).
;
; Called by the driver from its interrupt, with DS = this segment. First takes INT_TIMER back
; for the runtime's timers (Take_Timer_From_DIGPAK); playing the next piece hands it over again.
;
; Returns nothing. Changes AX, BX, CX, DX, ES and the direction flag (cleared), and what the
; driver changes; saves DS, SI and DI.
_Sound_Buffer_Piece_End_Callback PROC FAR
        ; String steps forward, whatever the interrupted code had, and the timer back
        cld
        call    _Take_Timer_From_DIGPAK

        ; More of this buffer: play it
        mov     ax, word ptr cs:L2347E
        or      ax, word ptr cs:L23480
        je      short buf_end_next_buffer
        push    cs
        call    near ptr _DIGPAK_Play_Next_Piece
        jmp     short buf_end_done

        ; Else it is done; play the buffer that waits, if one does
buf_end_next_buffer:
        mov     bx, word ptr cs:L2346E
        mov     word ptr cs:L23466[bx], AIL_DAC_DONE
        push    cs
        call    near ptr _Find_Waiting_Sound_Buffer
        cmp     ax, 0FFFFh
        je      short buf_end_done
        push    ax
        push    cs
        call    near ptr _Play_Sound_Buffer
        add     sp, 2
buf_end_done:
        ret
_Sound_Buffer_Piece_End_Callback ENDP

; void far Next_VOC_Block(void)
;
; Steps the VOC file being played on to its next block: L23470 past the block's type byte,
; 24-bit length and body, normalized (offset under 16).
;
; Returns nothing. Changes AX and DX; saves DS, SI and DI. Expects the direction flag clear.
_Next_VOC_Block PROC FAR
        push    ds
        push    si
        push    di

        ; DX:AX = the body's length, after the type byte; SI to the body
        lds     si, dword ptr cs:L23470
        inc     si
        lodsw
        mov     dl, byte ptr [si]
        mov     dh, 0
        inc     si

        ; CX:BX = the body's linear address, DS * 16 + SI, plus its length: the next block ...
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, ax
        adc     cx, dx

        ; ... back to segment and offset, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx

        ; The block to play next
        mov     word ptr cs:L23470, si
        mov     word ptr cs:L23472, ds
        pop     di
        pop     si
        pop     ds
        ret
_Next_VOC_Block ENDP

; int far Find_Waiting_Sound_Buffer(void)
;
; Picks the sound buffer to play next: buffer 0 if it waits to play (AIL_DAC_STOPPED), else
; buffer 1 if it does; with neither, the digitised sound is done (L2346C = AIL_DAC_DONE).
;
; Returns AX = the buffer, 0 or 1, or -1 if neither waits. Changes AX; saves DS, SI and DI.
_Find_Waiting_Sound_Buffer PROC FAR
        push    ds
        push    si
        push    di

        ; Buffer 0, if it waits ...
        mov     ax, 0
        cmp     word ptr cs:L23466, AIL_DAC_STOPPED
        je      short waiting_found

        ; ... else buffer 1 ...
        mov     ax, 1
        cmp     word ptr cs:L23468, AIL_DAC_STOPPED
        je      short waiting_found

        ; ... else none: nothing left to play
        mov     word ptr cs:L2346C, AIL_DAC_DONE
        mov     ax, 0FFFFh
waiting_found:
        pop     di
        pop     si
        pop     ds
        ret
_Find_Waiting_Sound_Buffer ENDP

; void far Play_VOC_Blocks(void)
;
; Plays the VOC file's digitised sound on from its block at L23470: follows repeats
; (VOC_REPEAT, VOC_REPEAT_END) and skips other blocks up to the next block of samples, which it
; starts playing through DIGPAK with VOC_Piece_End_Callback to be called at the end of each
; piece (and so on through the file). At the file's end or a marker (VOC_MARKER), marks the
; sound done (L2346C = AIL_DAC_DONE) instead.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI. Expects the direction flag clear.
_Play_VOC_Blocks PROC FAR
        push    ds
        push    si
        push    di

        ; By the type of the block
voc_blocks_next:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short voc_blocks_end
        cmp     ax, VOC_SOUND
        jne     short voc_blocks_other
        jmp     near ptr voc_blocks_sound
voc_blocks_other:
        cmp     ax, VOC_CONTINUE
        je      short voc_blocks_continue
        cmp     ax, VOC_MARKER
        je      short voc_blocks_end
        cmp     ax, VOC_REPEAT
        je      short voc_blocks_repeat
        cmp     ax, VOC_REPEAT_END
        je      short voc_blocks_repeat_end
        jmp     short voc_blocks_skip

        ; End of the file, or a marker: done
voc_blocks_end:
        mov     word ptr cs:L2346C, AIL_DAC_DONE
        jmp     near ptr voc_blocks_done

        ; Any other block: skip it
voc_blocks_skip:
        call    _Next_VOC_Block
        jmp     short voc_blocks_next

        ; Repeat: keep its count, and the block after it to come back to
voc_blocks_repeat:
        lds     si, dword ptr cs:L23470
        mov     ax, word ptr [si+VOC_BLOCK_BODY]
        mov     word ptr cs:L23478, ax
        call    _Next_VOC_Block
        lds     si, dword ptr cs:L23470
        mov     word ptr cs:L23474, si
        mov     word ptr cs:L23476, ds
        jmp     short voc_blocks_next

        ; End of the repeat: no repeats left, go on past it; else back to its start,
        ; counting one off unless it repeats forever (so the blocks play count + 1 times)
voc_blocks_repeat_end:
        cmp     word ptr cs:L23478, 0
        je      short voc_blocks_skip
        lds     si, dword ptr cs:L23474
        mov     word ptr cs:L23470, si
        mov     word ptr cs:L23472, ds
        cmp     word ptr cs:L23478, VOC_REPEAT_FOREVER
        je      short voc_blocks_next
        dec     word ptr cs:L23478
        jmp     short voc_blocks_next

        ; More samples at the last sound block's rate: have VOC_Piece_End_Callback called at
        ; the end of each piece ...
voc_blocks_continue:
        lds     si, dword ptr cs:L23470
        mov     ax, offset _VOC_Piece_End_Callback
        push    cs
        push    ax
        call    _DIGPAK_Set_Callback
        add     sp, 4

        ; ... and play the whole body: DX:AX = its length ...
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dl, byte ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0

        ; ... from CX:BX = its linear address, DS * 16 + SI + VOC_BLOCK_BODY ...
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, VOC_BLOCK_BODY
        adc     cx, 0

        ; ... as DS:SI, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx

        ; DIGPAK_Play_Samples(DS:SI, DX:AX)
        push    dx
        push    ax
        push    ds
        push    si
        push    cs
        call    near ptr _DIGPAK_Play_Samples
        add     sp, 8
        jmp     short voc_blocks_done

        ; Samples with their rate: the rate for DIGPAK (L23444), from the time constant and
        ; packing word that start the body, and VOC_Piece_End_Callback called at the end of
        ; each piece ...
voc_blocks_sound:
        lds     si, dword ptr cs:L23470
        push    word ptr [si+VOC_BLOCK_BODY]
        call    _VOC_Time_Constant_To_Rate
        add     sp, 2
        mov     word ptr cs:L23444, ax
        mov     ax, offset _VOC_Piece_End_Callback
        push    cs
        push    ax
        call    _DIGPAK_Set_Callback
        add     sp, 4

        ; ... and play the samples after them: DX:AX = the body's length less those 2 bytes ...
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dl, byte ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0
        sub     ax, 2
        sbb     dx, 0

        ; ... from CX:BX = their linear address, DS * 16 + SI + VOC_SOUND_DATA ...
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, VOC_SOUND_DATA
        adc     cx, 0

        ; ... as DS:SI, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx

        ; DIGPAK_Play_Samples(DS:SI, DX:AX)
        push    dx
        push    ax
        push    ds
        push    si
        push    cs
        call    near ptr _DIGPAK_Play_Samples
        add     sp, 8
voc_blocks_done:
        pop     di
        pop     si
        pop     ds
        ret
_Play_VOC_Blocks ENDP

; void far Play_Sound_Buffer(int buffer)
;
; Starts playing a sound buffer's digitised sound: that of sound buffer `buffer`, through
; DIGPAK at its own rate, with Sound_Buffer_Piece_End_Callback to be called at the end of each
; piece.
;
; buffer, at [bp+6]: the sound buffer, 0 or 1.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_Play_Sound_Buffer PROC FAR
        ARG     buffer:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The buffer plays, and is the one playing (as a word index)
        mov     si, buffer
        shl     si, 1
        mov     word ptr cs:L23466[si], AIL_DAC_PLAYING
        mov     word ptr cs:L2346E, si

        ; Its rate for DIGPAK (L23444), from its time constant, and
        ; Sound_Buffer_Piece_End_Callback called at the end of each piece
        push    word ptr cs:L23462[si]
        call    _VOC_Time_Constant_To_Rate
        add     sp, 2
        mov     word ptr cs:L23444, ax
        mov     ax, offset _Sound_Buffer_Piece_End_Callback
        push    cs
        push    ax
        call    _DIGPAK_Set_Callback
        add     sp, 4

        ; Play its samples: DIGPAK_Play_Samples(samples, length)
        push    word ptr cs:L2345E[si]
        push    word ptr cs:L2345A[si]
        push    word ptr cs:L23456[si]
        push    word ptr cs:L23452[si]
        push    cs
        call    near ptr _DIGPAK_Play_Samples
        add     sp, 8
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Play_Sound_Buffer ENDP

; void far DIGPAK_Play_Samples(void far *samples, unsigned long sample_len)
;
; Starts playing a digitised sound's samples through DIGPAK, at the rate in L23444: keeps them
; as the samples left to play (L2347A, L2347E) and plays the first piece, up to 32 KB
; (DIGPAK_Play_Next_Piece). The callback set before plays the rest.
;
; samples, at [bp+6]: far address of the samples.
; sample_len, at [bp+0Ah]: bytes of samples.
;
; Returns nothing. Changes AX, BX, DX and ES, and what the driver changes; saves DS, SI and
; DI.
_DIGPAK_Play_Samples PROC FAR
        ARG     samples:DWORD, sample_len:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; They are the samples left to play ...
        lds     si, samples
        mov     ax, word ptr sample_len
        mov     dx, word ptr sample_len+2
        mov     word ptr cs:L2347A, si
        mov     word ptr cs:L2347C, ds
        mov     word ptr cs:L2347E, ax
        mov     word ptr cs:L23480, dx

        ; ... and play the first piece
        push    cs
        call    near ptr _DIGPAK_Play_Next_Piece
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Play_Samples ENDP

; void far DIGPAK_Play_Next_Piece(void)
;
; Plays the next piece of a digitised sound: up to 32 KB of the samples left (L2347A, L2347E)
; through DIGPAK at the rate in L23444, and takes it off them. A driver that uses the timer
; gets INT_TIMER first (Give_Timer_To_DIGPAK); converted samples (DIGPAK_CAP_MASSAGE) play
; with DIGPAK_PLAY_MASSAGED.
;
; piece_len, at [bp-2]: bytes played this time.
;
; Returns nothing. Changes AX, BX, DX and ES, and what the driver changes; saves DS, SI and
; DI.
_DIGPAK_Play_Next_Piece PROC FAR
        LOCAL   piece_len:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    ds
        push    si
        push    di

        ; 32 KB, or what is left if less
        mov     ax, 8000h
        cmp     word ptr cs:L23480, 0
        ja      short piece_len_set
        cmp     word ptr cs:L2347E, ax
        ja      short piece_len_set
        mov     ax, word ptr cs:L2347E
piece_len_set:
        mov     piece_len, ax

        ; The sound structure L2343A for DIGPAK: length, status word ...
        mov     word ptr cs:L2343E, ax
        mov     word ptr cs:L23440, offset L23484
        mov     word ptr cs:L23442, cs

        ; ... and the samples' address, normalized (offset under 16), so that the piece lies
        ; within one segment: DS += SI / 16, SI mod 16
        lds     si, dword ptr cs:L2347A
        push    ax
        push    bx
        mov     ax, ds
        mov     bx, si
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        add     ax, bx
        mov     ds, ax
        and     si, 0Fh
        pop     bx
        pop     ax
        mov     word ptr cs:L2343A, si
        mov     word ptr cs:L2343C, ds

        ; Step the samples left past this piece: CX:BX = the linear address, DS * 16 + SI,
        ; plus piece_len ...
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, piece_len
        adc     cx, 0

        ; ... back to segment and offset, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx
        mov     word ptr cs:L2347A, si
        mov     word ptr cs:L2347C, ds

        ; ... and take its length off the bytes left
        mov     ax, word ptr cs:L2347E
        mov     dx, word ptr cs:L23480
        sub     ax, piece_len
        sbb     dx, 0
        mov     word ptr cs:L23480, dx
        mov     word ptr cs:L2347E, ax

        ; Give the driver the timer, if it uses it
        call    _Give_Timer_To_DIGPAK

        ; Play L2343A, converted or as it is
        mov     ax, cs
        mov     ds, ax
        mov     si, offset L2343A
        mov     ax, DIGPAK_PLAY
        test    word ptr cs:L23438, DIGPAK_CAP_MASSAGE
        je      short piece_play
        mov     ax, DIGPAK_PLAY_MASSAGED
piece_play:
        int     INT_DIGPAK
        pop     di
        pop     si
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_DIGPAK_Play_Next_Piece ENDP

; struct Driver_Description far *far DIGPAK_Describe_Driver(int unused_driver,
;                   unsigned (far *unused_divisor_fn)(void))
;
; Describes the DIGPAK driver as an AIL digitised-sound driver (its AIL_DESCRIBE_DRIVER): the
; first time, installs the driver (its far entry at DIGPAK_INIT_OFS) and reads its
; capabilities, from which a driver that uses the timer asks a service rate of 0 and any other
; none (-1); each time, copies the card's name from the image (at DIGPAK_NAME_OFS, up to 78
; characters, to the first control code) as the description's one device name.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; unused_divisor_fn, at [bp+8]: far address of AIL_Interrupt_Divisor; not read.
;
; Returns DX:AX = far address of the description, L233C2. Changes CX and ES, and what the
; driver changes; saves DS, SI and DI.
_DIGPAK_Describe_Driver PROC FAR
        ARG     unused_driver:WORD, unused_divisor_fn:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Once: call the driver's install entry, a far call into the image
        cmp     word ptr cs:L23432, 0
        jne     short describe_name
        les     di, dword ptr cs:L23434
        mov     word ptr cs:L2342C, es
        add     di, DIGPAK_INIT_OFS
        mov     word ptr cs:L2342A, di
        call    dword ptr cs:L2342A

        ; Its capabilities, and the service rate they ask: 0 for a driver that uses the timer,
        ; which then needs Timer_Interrupt_Handler on INT_TIMER to hand over, else -1
        mov     ax, DIGPAK_CAPABILITIES
        int     INT_DIGPAK
        mov     word ptr cs:L23438, ax
        mov     ax, 0FFFFh
        test    word ptr cs:L23438, DIGPAK_CAP_USES_TIMER
        je      short describe_rate
        mov     ax, 0
describe_rate:
        mov     word ptr cs:L233D6, ax
        mov     word ptr cs:L23432, 1

        ; Copy its name, up to a control code (below 20h) or 78 characters, which leaves room
        ; in L233DA for the two zeros below
describe_name:
        les     di, dword ptr cs:L23434
        mov     si, 0
        mov     cx, 4Eh
describe_name_char:
        mov     al, byte ptr es:[di+DIGPAK_NAME_OFS]
        cmp     al, 20h
        jb      short describe_name_end
        mov     byte ptr cs:L233DA[si], al
        inc     si
        inc     di
        loop    short describe_name_char

        ; End it, and the list of names after it with an empty one
describe_name_end:
        mov     byte ptr cs:L233DA[si], 0
        mov     byte ptr cs:L233DB[si], 0

        ; Return the description, its name list in this segment
        mov     dx, cs
        mov     word ptr cs:L233CC, dx
        mov     ax, offset L233C2
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Describe_Driver ENDP

; int far DIGPAK_Detect_Device(int unused_driver, int unused_io, int unused_irq,
;                   int unused_dma, int unused_drq)
;
; Answers for the DIGPAK driver whether its card is there (its AIL_DETECT_DEVICE): always yes,
; since the driver found its card when it was loaded.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; unused_io, unused_irq, unused_dma, unused_drq, at [bp+8] to [bp+0Eh]: the card's I/O port,
; IRQ, DMA channel and DRQ; not read.
;
; Returns AX = 1. Changes AX; saves DS, SI and DI.
_DIGPAK_Detect_Device PROC FAR
        ARG     unused_driver:WORD, unused_io:WORD, unused_irq:WORD, unused_dma:WORD, unused_drq:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Found, whatever the settings: the driver found its card when it was loaded
        mov     ax, 1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Detect_Device ENDP

; void far DIGPAK_Init_Driver(int unused_driver, int unused_io, int unused_irq,
;                   int unused_dma, int unused_drq)
;
; Sets the DIGPAK driver up for playing digitised sound (its AIL_INIT_DRIVER): registers the
; adapter's timer, installs the driver if DIGPAK_Describe_Driver has not, and starts with
; nothing to play, in buffer mode.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; unused_io, unused_irq, unused_dma, unused_drq, at [bp+8] to [bp+0Eh]: the card's I/O port,
; IRQ, DMA channel and DRQ; not read.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Init_Driver PROC FAR
        ARG     unused_driver:WORD, unused_io:WORD, unused_irq:WORD, unused_dma:WORD, unused_drq:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Register a timer with no callback, never started: it keeps the timer service, and
        ; Timer_Interrupt_Handler on INT_TIMER, for Give_Timer_To_DIGPAK and
        ; Take_Timer_From_DIGPAK to hand over
        push    ax                      ; push 0, the callback's segment
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    ax                      ; push 0, its offset
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        call    _AIL_Register_Timer
        add     sp, 4
        mov     word ptr cs:L23486, ax
        mov     word ptr cs:L23488, 1

        ; Install the driver, if not yet: DIGPAK_Describe_Driver(0)
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        call    _DIGPAK_Describe_Driver
        add     sp, 2

        ; Nothing playing: no repeats left, no buffer playing (AIL_DAC_STOPPED), buffer mode,
        ; both buffers done
        mov     word ptr cs:L23478, 0
        mov     word ptr cs:L2346C, AIL_DAC_STOPPED
        mov     word ptr cs:L2346A, 1
        mov     word ptr cs:L23466, AIL_DAC_DONE
        mov     word ptr cs:L23468, AIL_DAC_DONE
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Init_Driver ENDP

; void far DIGPAK_Shutdown_Driver(int unused_driver, char far *unused_msg)
;
; Shuts the DIGPAK driver down (its AIL_SHUTDOWN_DRIVER): stops the digitised sound, removes
; the driver (its far entry at DIGPAK_DEINIT_OFS) and releases the adapter's timer.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; unused_msg, at [bp+8]: far address of the sign-off text; not read.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Shutdown_Driver PROC FAR
        ARG     unused_driver:WORD, unused_msg:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Stop playing (its driver argument, not pushed, is not read)
        push    cs
        call    near ptr _DIGPAK_Stop_Digital_Playback

        ; Call the driver's remove entry, a far call into the image
        les     di, dword ptr cs:L23434
        mov     word ptr cs:L2342C, es
        add     di, DIGPAK_DEINIT_OFS
        mov     word ptr cs:L2342A, di
        call    dword ptr cs:L2342A

        ; Release the timer
        push    word ptr cs:L23486
        call    _AIL_Release_Timer_Handle
        add     sp, 2
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Shutdown_Driver ENDP

; int far DIGPAK_Index_VOC_Block(int unused_driver, int far *voc_file, int marker,
;                   void far *sound_buffer)
;
; Finds a digitised sound in a VOC file for a sound buffer (the DIGPAK driver's
; AIL_INDEX_VOC_BLOCK): the first sound block (VOC_SOUND) of the VOC file at voc_file after
; marker marker (-1: from the start), whose packing, time constant, samples' far address
; (normalized) and length it puts in the sound buffer at sound_buffer.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; voc_file, at [bp+8]: far address of the VOC file.
; marker, at [bp+0Ch]: the number of the marker to start after, or -1 for the file's start.
; sound_buffer, at [bp+0Eh]: far address of the sound buffer to fill (AIL_SB_*).
;
; Returns AX = 1 if found, 0 if the file ends first. Changes BX, DX and ES; saves DS, SI and
; DI. Expects the direction flag clear.
_DIGPAK_Index_VOC_Block PROC FAR
        ARG     unused_driver:WORD, voc_file:DWORD, marker:WORD, sound_buffer:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The first block, at the offset the header gives: CX:BX = its linear address, the
        ; file's DS * 16 + SI plus the offset ...
        lds     si, voc_file
        mov     ax, word ptr [si+VOC_DATA_START]
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, ax
        adc     cx, 0

        ; ... as DS:SI, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx

        ; BX: the marker still to pass, -1 once passed
        mov     bx, marker

        ; By the type of the block: the file's end returns AX = VOC_END, 0
index_block:
        mov     al, byte ptr [si]
        mov     ah, 0
        cmp     ax, VOC_END
        jne     short index_sound
        jmp     near ptr index_done

        ; A sound block past the marker is the one
index_sound:
        cmp     ax, VOC_SOUND
        jne     short index_marker
        cmp     bx, -1
        je      short index_fill
        jmp     short index_next

        ; The marker: passed
index_marker:
        cmp     ax, VOC_MARKER
        jne     short index_next
        cmp     bx, word ptr [si+VOC_BLOCK_BODY]
        jne     short index_next
        mov     bx, 0FFFFh

        ; On to the next block, as Next_VOC_Block does: DX:AX = the body's length, SI to the
        ; body ...
index_next:
        inc     si
        lodsw
        mov     dl, byte ptr [si]
        mov     dh, 0
        inc     si

        ; ... CX:BX = the body's linear address plus its length ...
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, ax
        adc     cx, dx

        ; ... as DS:SI, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx
        jmp     short index_block

        ; Fill the buffer: time constant, packing, and bytes of samples, the body's length
        ; less those 2 bytes ...
index_fill:
        les     di, sound_buffer
        mov     al, byte ptr [si+VOC_BLOCK_BODY]
        mov     ah, 0
        mov     word ptr es:[di+AIL_SB_RATE], ax
        mov     al, byte ptr [si+VOC_SOUND_PACK]
        mov     ah, 0
        mov     word ptr es:[di+AIL_SB_PACK], ax
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dl, byte ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0
        sub     ax, 2
        sbb     dx, 0
        mov     word ptr es:[di+AIL_SB_LEN], ax
        mov     word ptr es:[di+AIL_SB_LEN+2], dx

        ; ... and the samples' address: CX:BX = DS * 16 + SI + VOC_SOUND_DATA ...
        mov     dx, ds
        mov     ax, si
        push    bx
        push    cx
        mov     bx, dx
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, ax
        adc     cx, 0
        add     bx, VOC_SOUND_DATA
        adc     cx, 0

        ; ... as DX:AX, the offset under 16
        mov     ax, bx
        and     ax, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     dx, bx
        pop     cx
        pop     bx
        mov     word ptr es:[di+AIL_SB_DATA], ax
        mov     word ptr es:[di+AIL_SB_DATA+2], dx
        mov     ax, 1                   ; found
index_done:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Index_VOC_Block ENDP

; void far DIGPAK_Register_Sound_Buffer(int unused_driver, int buffer, void far *sound_buffer)
;
; Queues a digitised sound for the DIGPAK driver to play (its AIL_REGISTER_SOUND_BUFFER): the
; sound buffer at sound_buffer, as buffer `buffer`, waiting to play; its packing is not kept.
; If a VOC file was the sound, stops it first and turns to buffer mode.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; buffer, at [bp+8]: the buffer it becomes, 0 or 1.
; sound_buffer, at [bp+0Ah]: far address of the sound buffer (AIL_SB_*).
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Register_Sound_Buffer PROC FAR
        ARG     unused_driver:WORD, buffer:WORD, sound_buffer:DWORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Already in buffer mode (L2346A 1): straight to the copy
        cmp     word ptr cs:L2346A, 0
        jne     short regbuf_copy

        ; In VOC file mode: stop the file's sound (DIGPAK_Stop_Digital_Playback(0)) ...
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    cs
        call    near ptr _DIGPAK_Stop_Digital_Playback
        add     sp, 2

        ; ... and turn to buffer mode
        mov     word ptr cs:L2346A, 1

        ; DI: the buffer's index into the adapter's tables of words, buffer * 2; DS:SI: the
        ; caller's sound buffer
regbuf_copy:
        mov     di, buffer
        shl     di, 1
        lds     si, sound_buffer

        ; Keep its VOC time constant (L23462), for Play_Sound_Buffer to turn into a rate
        mov     ax, word ptr [si+AIL_SB_RATE]
        mov     word ptr cs:L23462[di], ax

        ; ... the far address of its samples (L23452, L23456) ...
        les     bx, dword ptr [si+AIL_SB_DATA]
        mov     word ptr cs:L23452[di], bx
        mov     word ptr cs:L23456[di], es

        ; ... and their length in bytes, a dword (L2345A, L2345E)
        mov     ax, word ptr [si+AIL_SB_LEN]
        mov     word ptr cs:L2345A[di], ax
        mov     ax, word ptr [si+AIL_SB_LEN+2]
        mov     word ptr cs:L2345E[di], ax

        ; Set it waiting to play (L23466), for Find_Waiting_Sound_Buffer to pick
        mov     word ptr cs:L23466[di], AIL_DAC_STOPPED
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Register_Sound_Buffer ENDP

; int far DIGPAK_Sound_Buffer_Status(int unused_driver, int buffer)
;
; Tells how a queued digitised sound stands for the DIGPAK driver (its
; AIL_SOUND_BUFFER_STATUS): the status of sound buffer `buffer`.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; buffer, at [bp+8]: the sound buffer, 0 or 1.
;
; Returns AX = its status, AIL_DAC_*. Changes AX and BX; saves DS, SI and DI.
_DIGPAK_Sound_Buffer_Status PROC FAR
        ARG     unused_driver:WORD, buffer:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The buffer's status word in L23466, a word per buffer
        mov     bx, buffer
        shl     bx, 1
        mov     ax, word ptr cs:L23466[bx]
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Sound_Buffer_Status ENDP

; void far DIGPAK_Play_VOC_File(int unused_driver, int far *voc_file, int marker)
;
; Makes a VOC file the digitised sound for the DIGPAK driver to play (its AIL_PLAY_VOC_FILE):
; stops the sound and turns to VOC file mode, with the VOC file at voc_file to be played
; (DIGPAK_Start_Digital_Playback starts it) from its first block or, for a marker other than
; -1, from the block after that marker.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; voc_file, at [bp+8]: far address of the VOC file.
; marker, at [bp+0Ch]: the number of the marker to start after, or -1 for the file's start.
; voc_ptr, at [bp-4]: a copy of voc_file.
;
; Returns nothing; the playback status L2346C is AIL_DAC_STOPPED, ready, or AIL_DAC_DONE if
; the file has no such marker. Changes AX, BX, CX, DX and ES, and what the driver changes;
; saves DS, SI and DI. Expects the direction flag clear.
_DIGPAK_Play_VOC_File PROC FAR
        ARG     unused_driver:WORD, voc_file:DWORD, marker:WORD
        LOCAL   voc_ptr:DWORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    ds
        push    si
        push    di

        ; Stop the sound (DIGPAK_Stop_Digital_Playback(0)) and turn to VOC file mode
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    cs
        call    near ptr _DIGPAK_Stop_Digital_Playback
        add     sp, 2
        mov     word ptr cs:L2346A, 0

        ; Nothing to play until the start is found
        les     di, voc_file
        mov     word ptr voc_ptr, di
        mov     word ptr voc_ptr+2, es
        mov     word ptr cs:L2346C, AIL_DAC_DONE

        ; The first block, at the offset the header gives: CX:BX = its linear address, the
        ; file's DS * 16 + SI plus the offset ...
        lds     si, voc_ptr
        mov     ax, word ptr [si+VOC_DATA_START]
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, ax
        adc     cx, 0

        ; ... as DS:SI, the offset under 16: the block to play first
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx
        mov     word ptr cs:L23470, si
        mov     word ptr cs:L23472, ds

        ; With a marker, step past blocks up to and including it, unless the file ends
        cmp     marker, -1
        je      short play_voc_ready
play_voc_find:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short play_voc_done
        call    _Get_VOC_Marker_Number
        mov     si, ax
        call    _Next_VOC_Block
        cmp     si, marker
        jne     short play_voc_find

        ; Ready to play
play_voc_ready:
        mov     word ptr cs:L2346C, AIL_DAC_STOPPED
play_voc_done:
        pop     di
        pop     si
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_DIGPAK_Play_VOC_File ENDP

; void far DIGPAK_Format_VOC_File(int unused_driver, int far *voc_file, int marker)
;
; Readies a VOC file's digitised sound for the DIGPAK driver's card (its AIL_FORMAT_VOC_FILE):
; converts in place (DIGPAK_Massage_Samples) the samples of every sound and continuation block
; of the VOC file at voc_file, from its start or, for a marker other than -1, from the block
; after that marker, to the file's end. Only 8-bit samples (packing 0) are converted;
; continuation blocks take the packing and rate of the sound block before them.
;
; unused_driver, at [bp+6]: the driver handle; not read.
; voc_file, at [bp+8]: far address of the VOC file.
; marker, at [bp+0Ch]: the number of the marker to start after, or -1 for the file's start.
; voc_ptr, at [bp-4]: a copy of voc_file.
; sound_pack, the byte at [bp-6]: the packing of the last sound block, 0FFh before one.
; sound_rate, at [bp-8]: its sample rate, Hz.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI. Expects the direction flag clear.
_DIGPAK_Format_VOC_File PROC FAR
        ARG     unused_driver:WORD, voc_file:DWORD, marker:WORD
        LOCAL   voc_ptr:DWORD, sound_pack:BYTE, sound_rate:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    ds
        push    si
        push    di
        mov     sound_pack, 0FFh        ; no sound block yet

        ; The first block, at the offset the header gives: CX:BX = its linear address, the
        ; file's DS * 16 + SI plus the offset ...
        les     di, voc_file
        mov     word ptr voc_ptr, di
        mov     word ptr voc_ptr+2, es
        lds     si, voc_ptr
        mov     ax, word ptr [si+VOC_DATA_START]
        push    bx
        push    cx
        mov     bx, ds
        xor     cx, cx
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, si
        adc     cx, 0
        add     bx, ax
        adc     cx, 0

        ; ... as DS:SI, the offset under 16
        mov     si, bx
        and     si, 0Fh
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        shr     cx, 1
        rcr     bx, 1
        mov     ds, bx
        pop     cx
        pop     bx
        mov     word ptr cs:L23470, si
        mov     word ptr cs:L23472, ds

        ; With a marker, step past blocks up to and including it, unless the file ends
        cmp     marker, -1
        je      short format_voc_block
format_voc_find:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short format_voc_done
        call    _Get_VOC_Marker_Number
        mov     si, ax
        call    _Next_VOC_Block
        cmp     si, marker
        jne     short format_voc_find

        ; Each block to the end of the file
format_voc_block:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short format_voc_done
        cmp     ax, VOC_SOUND
        jne     short format_voc_continue

        ; Sound: its rate and packing, and DX:AX = the bytes of samples after them, at DS:SI
        lds     si, dword ptr cs:L23470
        push    word ptr [si+VOC_BLOCK_BODY]
        call    _VOC_Time_Constant_To_Rate
        add     sp, 2
        mov     sound_rate, ax
        mov     al, byte ptr [si+VOC_SOUND_PACK]
        and     al, 0Fh
        mov     sound_pack, al
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dx, word ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0                   ; the length's 24 bits only
        sub     ax, 2
        sbb     dx, 0
        add     si, VOC_SOUND_DATA
        jmp     short format_voc_convert

        ; Continuation: its body is all samples
format_voc_continue:
        cmp     ax, VOC_CONTINUE
        jne     short format_voc_next
        lds     si, dword ptr cs:L23470
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dx, word ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0                   ; the length's 24 bits only
        add     si, VOC_BLOCK_BODY

        ; Convert 8-bit samples: DIGPAK_Massage_Samples(sound_rate, DS:SI, DX:AX)
format_voc_convert:
        cmp     sound_pack, 0
        jne     short format_voc_next
        push    dx
        push    ax
        push    ds
        push    si
        push    sound_rate
        call    _DIGPAK_Massage_Samples
        add     sp, 0Ah

        ; Next block
format_voc_next:
        call    _Next_VOC_Block
        jmp     short format_voc_block
format_voc_done:
        pop     di
        pop     si
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_DIGPAK_Format_VOC_File ENDP

; void far DIGPAK_Format_Sound_Buffer(int unused_driver, void far *sound_buffer)
;
; Readies a sound buffer's digitised sound for the DIGPAK driver's card (its
; AIL_FORMAT_SOUND_BUFFER): converts the samples of the sound buffer at sound_buffer in place,
; at its rate (DIGPAK_Massage_Samples). Unreferenced by the game, and broken (the latent bug
; below).
;
; unused_driver, at [bp+6]: the driver handle; not read.
; sound_buffer, at [bp+8]: far address of the sound buffer (AIL_SB_*).
; sound_len, at [bp-4]: its bytes of samples.
;
; Returns nothing, with DI = the caller's SI, SI = the caller's DS and DS = the low word of
; sound_len. Changes AX, BX, CX, DX, SI, DI and DS, and what the driver changes.
_DIGPAK_Format_Sound_Buffer PROC FAR
        ARG     unused_driver:WORD, sound_buffer:DWORD
        LOCAL   sound_len:DWORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    ds
        push    si
        push    di

        ; The buffer's length, and its rate in Hz from its time constant
        lds     si, sound_buffer
        mov     ax, word ptr [si+AIL_SB_LEN]
        mov     dx, word ptr [si+AIL_SB_LEN+2]
        mov     word ptr sound_len, ax
        mov     word ptr sound_len+2, dx
        push    word ptr [si+AIL_SB_RATE]
        call    _VOC_Time_Constant_To_Rate
        add     sp, 4                   ; LATENT BUG: formatting a sound buffer for the DIGPAK
                                        ; driver would wreck its caller's registers. The add
                                        ; takes 4 bytes off for the 2 pushed, so the saved DI
                                        ; goes too and the pushes below overwrite it; the
                                        ; routine returns with DI = the caller's SI, SI = the
                                        ; caller's DS and DS = the length's low word. The game
                                        ; never formats a sound buffer

        ; Convert its samples: DIGPAK_Massage_Samples(rate, samples, sound_len)
        push    word ptr sound_len+2
        push    word ptr sound_len
        push    word ptr [si+AIL_SB_DATA+2]
        push    word ptr [si+AIL_SB_DATA]
        push    ax
        call    _DIGPAK_Massage_Samples
        add     sp, 0Ah
        pop     di
        pop     si
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_DIGPAK_Format_Sound_Buffer ENDP

; void far DIGPAK_Start_Digital_Playback(int unused_driver)
;
; Starts the digitised sound on the DIGPAK driver (its AIL_START_DIGITAL_PLAYBACK): in buffer
; mode, unless a buffer is playing, starts the buffer that waits (Find_Waiting_Sound_Buffer,
; Play_Sound_Buffer), if any; in VOC file mode, if the file is ready (AIL_DAC_STOPPED), starts
; playing it (Play_VOC_Blocks).
;
; unused_driver, at [bp+6]: the driver handle; not read.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI. Expects the direction flag clear.
_DIGPAK_Start_Digital_Playback PROC FAR
        ARG     unused_driver:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; By the mode, L2346A: 0 for a VOC file
        cmp     word ptr cs:L2346A, 0
        je      short start_voc

        ; Buffer mode: nothing to do while a buffer plays (L2346C), since its end starts the
        ; next (Sound_Buffer_Piece_End_Callback)
        cmp     word ptr cs:L2346C, AIL_DAC_PLAYING
        je      short start_done

        ; Else the buffer that waits to play, if any
        call    _Find_Waiting_Sound_Buffer
        cmp     ax, 0FFFFh
        je      short start_done

        ; Mark the sound playing and start that buffer: Play_Sound_Buffer(buffer)
        mov     word ptr cs:L2346C, AIL_DAC_PLAYING
        push    ax
        call    _Play_Sound_Buffer
        add     sp, 2
        jmp     short start_done

        ; VOC file mode: only a file DIGPAK_Play_VOC_File made ready (AIL_DAC_STOPPED), not one
        ; playing or done
start_voc:
        cmp     word ptr cs:L2346C, AIL_DAC_STOPPED
        jne     short start_done

        ; Mark it playing and start its blocks from L23470
        mov     word ptr cs:L2346C, AIL_DAC_PLAYING
        call    _Play_VOC_Blocks
start_done:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Start_Digital_Playback ENDP

; void far DIGPAK_Stop_Digital_Playback(int unused_driver)
;
; Stops the digitised sound on the DIGPAK driver (its AIL_STOP_DIGITAL_PLAYBACK): stops the
; sound playing with no callback at its end, marks both sound buffers done and gives
; INT_TIMER back to the runtime's timers (Take_Timer_From_DIGPAK).
;
; unused_driver, at [bp+6]: the driver handle; not read (DIGPAK_Shutdown_Driver does not push
; it).
;
; Returns nothing; the playback status L2346C is AIL_DAC_STOPPED. Changes AX, BX, DX and ES,
; and what the driver changes; saves DS, SI and DI.
_DIGPAK_Stop_Digital_Playback PROC FAR
        ARG     unused_driver:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Not playing
        mov     word ptr cs:L2346C, AIL_DAC_STOPPED

        ; No callback: DIGPAK_Set_Callback(0:0)
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        call    _DIGPAK_Set_Callback
        add     sp, 4

        ; Stop the sound
        mov     ax, DIGPAK_STOP
        int     INT_DIGPAK
        mov     word ptr cs:L23466, AIL_DAC_DONE
        mov     word ptr cs:L23468, AIL_DAC_DONE

        ; The timer back to the runtime
        call    _Take_Timer_From_DIGPAK
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Stop_Digital_Playback ENDP

; int far DIGPAK_VOC_Playback_Status(int unused_driver)
;
; Tells how the digitised sound stands on the DIGPAK driver (its AIL_VOC_PLAYBACK_STATUS): the
; playback status L2346C.
;
; unused_driver, at [bp+6]: the driver handle; not read.
;
; Returns AX = the status, AIL_DAC_*. Changes AX; saves DS, SI and DI.
_DIGPAK_VOC_Playback_Status PROC FAR
        ARG     unused_driver:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The playback status L2346C, AIL_DAC_DONE once the sound has run out
        ; (Find_Waiting_Sound_Buffer, Play_VOC_Blocks)
        mov     ax, word ptr cs:L2346C
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_VOC_Playback_Status ENDP

AIL_TEXT ENDS
        END
