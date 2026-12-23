; Segment at file offset 0x22610, written in assembly (ASSEMBLY.md: TASM segments).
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
L2272C LABEL BYTE                       ; timer Timer_Interrupt_Handler is serving; 0FFFFh ends its loop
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
; Find_Driver_Function (register arguments)
;
; Finds function AX (AIL_*) in the function table of driver BX.
;
; Returns DX:AX: the function's far address (the table's segment), or 0:0 if BX is not a
; driver handle (16 or more), the handle is free or the table lacks the function. Changes AX,
; BX, CX, DX and ES.
_Find_Driver_Function PROC FAR
        ; The driver's table, if BX is a handle in use
        cmp     bx, 10h
        jae     short L229F4
        shl     bx, 1
        shl     bx, 1
        les     bx, dword ptr cs:L22734[bx]
        mov     cx, es
        or      cx, bx
        je      short L229F4

        ; Look along the (number, offset) pairs, up to AIL_FN_END
L229DE:
        mov     cx, word ptr es:[bx]
        cmp     cx, ax
        je      short L229FB
        add     bx, 4
        cmp     cx, AIL_FN_END
        jne     short L229DE
        mov     ax, 0
        mov     dx, 0
        ret
L229F4:
        mov     ax, 0
        mov     dx, 0
        ret

        ; Found: the function's offset, in the table's segment
L229FB:
        mov     ax, word ptr es:[bx+2]
        mov     dx, es
        ret
_Find_Driver_Function ENDP

; Stack slots of Call_Driver_Function, entered by a far call or by a jump from such a call's routine
; (ss:[bx+0] return offset, ss:[bx+2] return segment)
calldrv_handle  EQU     <word ptr ss:[bx+4]>    ; the driver handle, first argument

; Call_Driver_Function (AX = function number; the caller's arguments on the stack)
;
; Calls driver function AX (AIL_*) of the driver whose handle is the first argument
; (calldrv_handle). The API routines put the number in AX and jump here, so the function is
; entered by a far jump, with the API routine's caller's return address and arguments on the
; stack, and returns straight to that caller.
;
; Returns what the driver function returns, or DX:AX = 0:0 if the driver lacks it. Changes
; BX, CX and ES besides, and what the function changes.
_Call_Driver_Function PROC FAR
        ; Look the function up
        mov     bx, sp
        mov     bx, calldrv_handle
        call    _Find_Driver_Function

        ; Found: jump to it with a far return
        cmp     ax, 0
        jne     short L22A16
        cmp     dx, 0
        je      short L22A19
L22A16:
        push    dx
        push    ax
        ret
L22A19:
        ret
_Call_Driver_Function ENDP

; Timer_Interrupt_Handler: the INT_TIMER (IRQ 0) handler, installed by Install_Timer_Handler
;
; Adds the time since the last IRQ 0 (L22724, the PIT's period) to the count of each running
; timer (0-16), and calls the timer's callback, with the timer's DS, when its count reaches its
; period, keeping the rest. Runs the callbacks on its own 200h-byte stack below L229C4. A nested
; IRQ 0, from inside a callback, only acknowledges the interrupt. Timer 16 chains to the BIOS's
; handler (Call_BIOS_Timer_Handler).
;
; Saves every register. If the callbacks overran the stack (its "Test" guard changed), halts
; in a loop of breakpoint interrupts (INT_BREAKPOINT) instead of returning.
_Timer_Interrupt_Handler PROC NEAR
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
        je      short L22A34
        jmp     near ptr L22AC2

        ; Switch to the handler's own stack
L22A34:
        mov     word ptr cs:L229C4, ss
        mov     word ptr cs:L229C6, sp
        mov     ax, cs
        mov     ss, ax
        mov     sp, offset L229C4

        ; For each timer 0-16 that is running ...
        mov     word ptr cs:L2272C, 0
L22A4C:
        mov     si, word ptr cs:L2272C
        shl     si, 1
        cmp     word ptr cs:L2267A[si], 2
        jne     short L22AAB

        ; ... add the PIT's period to its count, under the callback's DS
        mov     ds, word ptr cs:L22658[si]
        shl     si, 1
        mov     ax, word ptr cs:L2269C[si]
        mov     dx, word ptr cs:L2269E[si]
        add     ax, word ptr cs:L22724
        adc     dx, word ptr cs:L22726

        ; Still short of its period: keep the count
        cmp     dx, word ptr cs:L226E2[si]
        jb      short L22A86
        ja      short L22A92
        cmp     ax, word ptr cs:L226E0[si]
        jae     short L22A92
L22A86:
        mov     word ptr cs:L2269C[si], ax
        mov     word ptr cs:L2269E[si], dx
        jmp     short L22AAB

        ; Period reached: keep the excess and call the timer's callback
L22A92:
        sub     ax, word ptr cs:L226E0[si]
        sbb     dx, word ptr cs:L226E2[si]
        mov     word ptr cs:L2269C[si], ax
        mov     word ptr cs:L2269E[si], dx
        call    dword ptr cs:L22614[si]

        ; Next timer, unless a callback changed the PIT's rate (L2272C = 0FFFFh)
L22AAB:
        inc     word ptr cs:L2272C
        cmp     word ptr cs:L2272C, 10h
        jbe     short L22A4C

        ; Back to the interrupted stack
        mov     ss, word ptr cs:L229C4
        mov     sp, word ptr cs:L229C6
L22AC2:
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
        cmp     word ptr cs:L227C0, 6554h
        jne     short L22AE7
        cmp     word ptr cs:L227C2, 7473h
        jne     short L22AE7
        dec     word ptr cs:L22612
        iret

        ; Stack overrun: stop here for a debugger, for good
L22AE7:
        sti
        int     INT_BREAKPOINT
        jmp     short L22AE7
_Timer_Interrupt_Handler ENDP

; Reset_Timer_Tables (no arguments)
;
; Resets the timer tables, as the first timer is registered: no PIT period yet (L22724 =
; 0FFFFFFFFh), every timer free, its count and period 0.
;
; Returns nothing. Changes AX, CX and ES; saves DS, SI, DI and the flags.
_Reset_Timer_Tables PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli
        cld
        mov     word ptr cs:L22724, 0FFFFh
        mov     word ptr cs:L22726, 0FFFFh
        push    cs
        pop     es
        mov     di, offset L2267A
        mov     cx, 11h
        mov     ax, 0
        rep stosw
        mov     di, offset L2269C
        mov     cx, 22h
        rep stosw
        mov     di, offset L226E0
        mov     cx, 22h
        rep stosw
L22B1C:
        or      bh, 0
        push    cs
        call    L22B1C+1
        pop     di
        pop     si
        pop     ds
        ret
_Reset_Timer_Tables ENDP

; Call_BIOS_Timer_Handler: timer 16's callback, installed by Install_Timer_Handler
;
; Calls the INT_TIMER handler Install_Timer_Handler replaced (the BIOS's), as the interrupt would, so that
; the BIOS keeps its clock and its own work at 18.2 times a second.
;
; Returns nothing; changes what that handler changes.
_Call_BIOS_Timer_Handler PROC FAR
        pushf
        call    dword ptr cs:L22728
        ret
_Call_BIOS_Timer_Handler ENDP

; Install_Timer_Handler (no arguments)
;
; Installs Timer_Interrupt_Handler as the INT_TIMER handler, writing the vector table directly, and keeps
; the old vector in L22728 for timer 16 (Call_BIOS_Timer_Handler) and for Remove_Timer_Handler.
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
L22B6F:
        or      bh, 0
        push    cs
        call    L22B6F+1
        pop     di
        pop     si
        pop     ds
        ret
_Install_Timer_Handler ENDP

; Remove_Timer_Handler (no arguments)
;
; Puts back the INT_TIMER vector Install_Timer_Handler kept, and ends the loop of Timer_Interrupt_Handler if it is
; running (this may be called from a timer's callback).
;
; Returns nothing. Changes AX, DX and ES; saves DS, SI, DI and the flags.
_Remove_Timer_Handler PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Make Timer_Interrupt_Handler call no more timers this interrupt
        mov     word ptr cs:L2272C, 0FFFFh

        ; Restore the old vector
        mov     dx, word ptr cs:L22728
        mov     ds, word ptr cs:L2272A
        mov     ax, LOW_MEM_SEGMENT
        mov     es, ax
        mov     word ptr es:[INT_TIMER*4], dx
        mov     word ptr es:[INT_TIMER*4+2], ds

        ; Restore the flags
L22B9F:
        or      bh, 0
        push    cs
        call    L22B9F+1
        pop     di
        pop     si
        pop     ds
        ret
_Remove_Timer_Handler ENDP

; Stack slots of Set_PIT_Divisor (far call: [bp+2] return offset, [bp+4] return segment)
pit_divisor     EQU     <word ptr [bp+6]>       ; PIT input clocks per IRQ 0, 0 = 65536

; void far Set_PIT_Divisor(unsigned pit_divisor)
;
; Sets the PIT's channel 0, which raises IRQ 0, to a square wave of pit_divisor ([bp+6])
; clocks of 1.193182 MHz, and keeps the divisor in L22732.
;
; Returns nothing. Changes AX; saves DS, SI, DI and the flags.
_Set_PIT_Divisor PROC FAR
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
        jmp     short L22BBF
L22BBF:
        out     PIT_CHANNEL0, al
        mov     al, ah
        jmp     short L22BC5
L22BC5:
        out     PIT_CHANNEL0, al

        ; Restore the flags
L22BC7:
        or      bh, 0
        push    cs
        call    L22BC7+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Set_PIT_Divisor ENDP

; Stack slots of Set_PIT_Period (far call: [bp+2] return offset, [bp+4] return segment)
pit_period_us   EQU     <word ptr [bp+6]>       ; microseconds between IRQ 0s

; void far Set_PIT_Period(unsigned pit_period_us)
;
; Sets the PIT to raise IRQ 0 every pit_period_us ([bp+6]) microseconds, or at the slowest
; rate (divisor 0, 18.2 a second) for PIT_PERIOD_MAX_US or more.
;
; Returns nothing. Changes AX, BX, CX and DX; saves DS, SI and DI.
_Set_PIT_Period PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Divisor 0 (65536) for the longest periods
        mov     ax, 0
        cmp     pit_period_us, PIT_PERIOD_MAX_US
        jae     short L22BF0

        ; Else microseconds into PIT clocks: * 10000 / 8380
        mov     ax, pit_period_us
        mov     bx, PIT_CLOCK_SCALED
        mov     cx, PIT_US_SCALE
        mul     cx
        div     bx

        ; Program it
L22BF0:
        push    ax
        call    _Set_PIT_Divisor
        add     sp, 2
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Set_PIT_Period ENDP

; Stack slots of Divide_Unsigned_Long (far call: [bp+2] return offset, [bp+4] return segment)
dividend_lo     EQU     <word ptr [bp+6]>       ; the number divided, low word
dividend_hi     EQU     <word ptr [bp+8]>       ; ... high word
divisor_lo      EQU     <word ptr [bp+0Ah]>     ; the number it is divided by, low word
divisor_hi      EQU     <word ptr [bp+0Ch]>     ; ... high word

; unsigned long far Divide_Unsigned_Long(unsigned long dividend, unsigned long divisor)
;
; Divides the unsigned dword dividend ([bp+6]) by divisor ([bp+0Ah]), with a 32-step
; shift-and-subtract loop, or one div when both fit 16 bits. A divisor of 0 raises the
; divide-error interrupt. AIL_Set_Timer_Frequency turns a rate into a period with it.
;
; Returns DX:AX = the quotient. Changes AX, BX, CX and DX; saves BP, DS, SI and DI.
_Divide_Unsigned_Long PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     ax, dividend_lo
        mov     dx, dividend_hi
        mov     bx, divisor_lo
        mov     cx, divisor_hi

        ; One div when both high words are 0, or when the divisor is 0 (the divide error)
        or      cx, cx
        jne     short L22C1B
        or      dx, dx
        je      short L22C3F
        or      bx, bx
        je      short L22C3F

        ; Shift the dividend left through the remainder DI:SI, 32 times; each time the
        ; remainder reaches the divisor (BP:BX), subtract it and set the quotient's low bit
L22C1B:
        mov     bp, cx
        mov     cx, 20h
        xor     di, di
        xor     si, si
L22C24:
        shl     ax, 1
        rcl     dx, 1
        rcl     si, 1
        rcl     di, 1
        cmp     di, bp
        jb      short L22C3B
        ja      short L22C36
        cmp     si, bx
        jb      short L22C3B
L22C36:
        sub     si, bx
        sbb     di, bp
        inc     ax
L22C3B:
        loop    short L22C24
        jmp     short L22C43
L22C3F:
        div     bx
        xor     dx, dx
L22C43:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_Divide_Unsigned_Long ENDP

; Set_PIT_To_Shortest_Period (no arguments)
;
; Sets the PIT to the shortest period of the timers in use (registered, running or not). When
; that changes, it also restarts every timer's count from 0, and ends the loop of Timer_Interrupt_Handler if
; it is running, since the elapsed time it adds is no longer right.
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
L22C5F:
        mov     bx, si
        shl     bx, 1
        cmp     word ptr cs:L2267A[bx], 0
        je      short L22C90
        shl     bx, 1
        mov     ax, word ptr cs:L226E0[bx]
        mov     dx, word ptr cs:L226E2[bx]
        cmp     dx, word ptr cs:L22730
        jb      short L22C87
        ja      short L22C90
        cmp     ax, word ptr cs:L2272E
        jae     short L22C90
L22C87:
        mov     word ptr cs:L2272E, ax
        mov     word ptr cs:L22730, dx
L22C90:
        inc     si
        cmp     si, 10h
        jbe     short L22C5F

        ; Nothing to do if the PIT already runs at it
        mov     ax, word ptr cs:L2272E
        mov     dx, word ptr cs:L22730
        cmp     ax, word ptr cs:L22724
        jne     short L22CAD
        cmp     dx, word ptr cs:L22726
        je      short L22CD2

        ; Stop Timer_Interrupt_Handler's loop, and program the PIT for the new period (its low word only, so
        ; a period of 65536 microseconds or more is taken modulo 65536)
L22CAD:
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
L22CD2:
        or      bh, 0
        push    cs
        call    L22CD2+1
        pop     di
        pop     si
        pop     ds
        ret
_Set_PIT_To_Shortest_Period ENDP

; void far AIL_Startup(void)
;
; Starts the runtime: no timers, no drivers (every driver handle free, without a service timer
; and not initialized), no DIGPAK driver.
;
; Returns nothing. Changes AX, CX and ES; saves DS, SI, DI and the flags.
_AIL_Startup PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli
        mov     word ptr cs:L22610, 0
        mov     word ptr cs:L22612, 0
        mov     word ptr cs:L23430, 0
        cld
        mov     ax, cs
        mov     es, ax
        mov     di, offset L22734
        mov     cx, 20h
        mov     ax, 0
        rep stosw
        mov     di, offset L22774
        mov     cx, 10h
        mov     ax, 0FFFFh
        rep stosw
        mov     di, offset L22794
        mov     cx, 10h
        mov     ax, 0
        rep stosw
L22D1D:
        or      bh, 0
        push    cs
        call    L22D1D+1
        pop     di
        pop     si
        pop     ds
        ret
_AIL_Startup ENDP

; Stack slots of AIL_Shutdown (far call: [bp+2] return offset, [bp+4] return segment)
shut_msg_off    EQU     <word ptr [bp+6]>       ; far address of the sign-off text, or 0:
shut_msg_seg    EQU     <word ptr [bp+8]>       ; ... its segment

; void far AIL_Shutdown(char far *shut_msg)
;
; Shuts the runtime down: for each driver handle in use, releases the driver's service timer
; and shuts the driver down (AIL_Shutdown_Driver) with the sign-off text at shut_msg ([bp+6]); then
; releases timers 0-15, which gives the PIT and INT_TIMER back to the BIOS.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the drivers change; saves DS, SI,
; DI and the flags.
_AIL_Shutdown PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; For each driver 0-15 with a function table ...
        mov     word ptr cs:L227B8, 0
L22D37:
        mov     si, word ptr cs:L227B8
        shl     si, 1
        mov     dx, word ptr cs:L22774[si]
        shl     si, 1
        mov     ax, word ptr cs:L22734[si]
        or      ax, word ptr cs:L22736[si]
        je      short L22D70

        ; ... release its service timer, if it has one
        cmp     dx, -1
        je      short L22D5E
        push    dx
        push    cs
        call    near ptr _AIL_Release_Timer_Handle
        add     sp, 2

        ; ... and shut it down
L22D5E:
        push    shut_msg_seg
        push    shut_msg_off
        push    word ptr cs:L227B8
        push    cs
        call    near ptr _AIL_Shutdown_Driver
        add     sp, 6
L22D70:
        inc     word ptr cs:L227B8
        cmp     word ptr cs:L227B8, 10h
        jne     short L22D37

        ; Release the timers left
        push    cs
        call    near ptr _AIL_Release_All_Timers

        ; Restore the flags
L22D81:
        or      bh, 0
        push    cs
        call    L22D81+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Shutdown ENDP

; Stack slots of AIL_Register_Timer (far call: [bp+2] return offset, [bp+4] return segment)
reg_callback    EQU     <dword ptr [bp+6]>      ; far routine the timer is to call

; int far AIL_Register_Timer(void (far *reg_callback)(void))
;
; Registers a timer that is to call reg_callback ([bp+6]), with the caller's DS, once started
; (AIL_Start_Timer) and given a period (AIL_Set_Timer_Period). The first timer also starts the timer service:
; resets the tables, installs Timer_Interrupt_Handler on INT_TIMER and starts timer 16, which calls the
; BIOS's handler every PIT_PERIOD_MAX_US microseconds.
;
; Returns AX = the timer handle (0-15), stopped and without a period, or -1 if all 16 are in
; use. Changes BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Register_Timer PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli
        mov     cx, ds

        ; Find a free timer among 0-15
        mov     bx, 0
L22D9A:
        cmp     word ptr cs:L2267A[bx], 0
        je      short L22DB0
        add     bx, 2
        cmp     bx, 20h
        jb      short L22D9A
        mov     ax, 0FFFFh
        jmp     near ptr L22E4C

        ; Take it: stopped, with the caller's DS and callback and no period yet
L22DB0:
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

        ; The first timer starts the service
        inc     word ptr cs:L22610
        cmp     word ptr cs:L22610, 1
        jne     short L22E4C
        push    ax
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
L22E4C:
        or      bh, 0
        push    cs
        call    L22E4C+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Register_Timer ENDP

; Stack slots of AIL_Release_Timer_Handle (far call: [bp+2] return offset, [bp+4] return segment)
rel_timer       EQU     <word ptr [bp+6]>       ; timer handle, or -1

; void far AIL_Release_Timer_Handle(int rel_timer)
;
; Releases timer rel_timer ([bp+6]); nothing for -1 or a free timer. Releasing the last one
; sets the PIT back to the BIOS's rate (divisor 0) and gives INT_TIMER back to the BIOS's
; handler. The PIT keeps its rate otherwise, even when the timer released had the shortest
; period.
;
; Returns nothing. Changes AX, BX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Release_Timer_Handle PROC FAR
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
        je      short L22E95
        shl     bx, 1
        cmp     word ptr cs:L2267A[bx], 0
        je      short L22E95
        mov     word ptr cs:L2267A[bx], 0

        ; The last one: PIT to divisor 0 (18.2 a second) and the BIOS's handler back
        dec     word ptr cs:L22610
        jne     short L22E95
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        call    _Set_PIT_Divisor
        add     sp, 2
        call    _Remove_Timer_Handler

        ; Restore the flags
L22E95:
        or      bh, 0
        push    cs
        call    L22E95+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Release_Timer_Handle ENDP

; AIL_Release_All_Timers (no arguments)
;
; Releases timers 15 down to 0 (AIL_Release_Timer_Handle), which in the end gives the PIT and INT_TIMER back
; to the BIOS.
;
; Returns nothing. Changes AX, BX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Release_All_Timers PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli
        mov     si, 0Fh
L22EA9:
        push    si
        call    _AIL_Release_Timer_Handle
        add     sp, 2
        dec     si
        jge     short L22EA9

        ; Restore the flags
L22EB4:
        or      bh, 0
        push    cs
        call    L22EB4+1
        pop     di
        pop     si
        pop     ds
        ret
_AIL_Release_All_Timers ENDP

; Stack slots of AIL_Start_Timer (far call: [bp+2] return offset, [bp+4] return segment)
start_timer     EQU     <word ptr [bp+6]>       ; timer handle (0-16)

; void far AIL_Start_Timer(int start_timer)
;
; Starts timer start_timer ([bp+6]): a stopped timer (state 1) becomes running (2), so that
; Timer_Interrupt_Handler counts its time and calls it; a free or running one is left as it
; is. Its unreferenced neighbours below start all timers, stop one, and stop all.
;
; Returns nothing. Changes BX; saves DS, SI, DI and the flags.
_AIL_Start_Timer PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli
        mov     bx, start_timer
        shl     bx, 1
        cmp     word ptr cs:L2267A[bx], 1
        jne     short L22EDB
        mov     word ptr cs:L2267A[bx], 2
L22EDB:
        or      bh, 0
        push    cs
        call    L22EDB+1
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

; Unused_Stop_Timer_Flags: not a routine of its own but the iret of the flag restore (see the top) of the
; unreferenced routine at 0x22F05, which ends here, followed by the one at 0x22F2D.
_Unused_Stop_Timer_Flags PROC NEAR
        iret
        db      0, 0Eh, 0E8h, 0FAh, 0FFh, 5Fh, 5Eh, 1Fh
        db      5Dh, 0CBh, 1Eh, 56h, 57h, 9Ch, 0FAh, 0BEh
        db      0Fh, 0, 56h, 0Eh, 0E8h, 0CBh, 0FFh, 83h
        db      0C4h, 2, 4Eh, 7Dh, 0F5h, 80h, 0CFh, 0
        db      0Eh, 0E8h, 0FAh, 0FFh, 5Fh, 5Eh, 1Fh, 0CBh
_Unused_Stop_Timer_Flags ENDP

; Stack slots of AIL_Set_Timer_Period (far call: [bp+2] return offset, [bp+4] return segment)
per_timer       EQU     <word ptr [bp+6]>       ; timer handle (0-16)
per_us_lo       EQU     <word ptr [bp+8]>       ; period in microseconds, low word
per_us_hi       EQU     <word ptr [bp+0Ah]>     ; ... high word

; void far AIL_Set_Timer_Period(int per_timer, unsigned long per_us)
;
; Gives timer per_timer ([bp+6]) a period of per_us ([bp+8]) microseconds, its count from 0,
; and reprograms the PIT if the shortest period changes (Set_PIT_To_Shortest_Period). The timer keeps its state.
;
; Returns nothing. Changes AX, BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Set_Timer_Period PROC FAR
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
        mov     ax, per_us_lo
        mov     dx, per_us_hi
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
L22F94:
        or      bh, 0
        push    cs
        call    L22F94+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Set_Timer_Period ENDP

; Stack slots of AIL_Set_Timer_Frequency (far call: [bp+2] return offset, [bp+4] return segment)
freq_timer      EQU     <word ptr [bp+6]>       ; timer handle (0-16)
freq_hz_lo      EQU     <word ptr [bp+8]>       ; calls a second, low word
freq_hz_hi      EQU     <word ptr [bp+0Ah]>     ; ... high word

; void far AIL_Set_Timer_Frequency(int freq_timer, unsigned long freq_hz)
;
; Has timer freq_timer ([bp+6]) called freq_hz ([bp+8]) times a second: a period of
; 1000000 / freq_hz microseconds (AIL_Set_Timer_Period).
;
; Returns nothing. Changes AX, BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Set_Timer_Frequency PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Period = 1000000 (000F4240h) / freq_hz
        push    freq_hz_hi
        push    freq_hz_lo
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
L22FD5:
        or      bh, 0
        push    cs
        call    L22FD5+1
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

; Unused_Timer_Divisor_Flags: not a routine of its own but the iret of the flag restore (see the top) of the
; unreferenced routine at 0x22FE1, whose tail follows.
_Unused_Timer_Divisor_Flags PROC NEAR
        iret
        db      0, 0Eh, 0E8h, 0FAh, 0FFh, 5Fh, 5Eh, 1Fh
        db      5Dh, 0CBh
_Unused_Timer_Divisor_Flags ENDP

; unsigned far AIL_Interrupt_Divisor(void)
;
; Returns AX = the PIT divisor last set (L22732). The address of this routine goes to each
; driver with AIL_DESCRIBE_DRIVER (AIL_Describe_Driver).
;
; Changes AX; saves DS, SI, DI and the flags.
_AIL_Interrupt_Divisor PROC FAR
        push    ds
        push    si
        push    di
        pushf
        cli
        mov     ax, word ptr cs:L22732
L23026:
        or      bh, 0
        push    cs
        call    L23026+1
        pop     di
        pop     si
        pop     ds
        ret
_AIL_Interrupt_Divisor ENDP

; Stack slots of AIL_Register_Driver (far call: [bp+2] return offset, [bp+4] return segment)
drv_image       EQU     <dword ptr [bp+6]>      ; far address of the driver image in memory

; int far AIL_Register_Driver(void far *drv_image)
;
; Registers the driver image loaded at drv_image ([bp+6]) under a free driver handle. An AIL
; driver (its "Copyright" at AIL_DRV_COPYRIGHT) gets its own function table, and is refused if
; its description asks a later API version than this runtime's (L229C8), though its handle
; stays taken. A DIGPAK driver ("DIGPAK" at DIGPAK_ID_OFS) gets the adapter's table, L2338C;
; only one may be registered.
;
; Returns AX = the driver handle (0-15), or -1 if no handle is free or the image is neither or
; is refused. Changes BX, CX, DX and ES; saves DS, SI, DI and the flags.
_AIL_Register_Driver PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli

        ; Find a free driver handle among 0-15
        mov     word ptr cs:L227B8, 0
L23040:
        mov     si, word ptr cs:L227B8
        shl     si, 1
        shl     si, 1
        mov     ax, word ptr cs:L22734[si]
        or      ax, word ptr cs:L22736[si]
        je      short L23067
        inc     word ptr cs:L227B8
        cmp     word ptr cs:L227B8, 10h
        jne     short L23040
        mov     ax, 0FFFFh
        jmp     short L230C7

        ; A DIGPAK driver: "DIGPAK" at its DIGPAK_ID_OFS
L23067:
        les     di, drv_image
        cmp     word ptr es:[di+DIGPAK_ID_OFS], 4944h ; "DI"
        jne     short L23082
        cmp     word ptr es:[di+DIGPAK_ID_OFS+2], 5047h ; "GP"
        jne     short L23082
        cmp     word ptr es:[di+DIGPAK_ID_OFS+4], 4B41h ; "AK"
        je      short L230D3

        ; Else an AIL driver: "Copyright" at AIL_DRV_COPYRIGHT
L23082:
        mov     ax, 0FFFFh
        cmp     word ptr es:[di+AIL_DRV_COPYRIGHT], 6F43h ; "Co"
        jne     short L230C7
        cmp     word ptr es:[di+AIL_DRV_COPYRIGHT+2], 7970h ; "py"
        jne     short L230C7

        ; Its function table, at the offset its first word gives
        add     di, word ptr es:[di]
        mov     word ptr cs:L22734[si], di
        mov     word ptr cs:L22736[si], es

        ; Refuse it without a description, or if it asks a later API version (the
        ; description's first word) than this runtime's
        push    word ptr cs:L227B8
        push    cs
        call    near ptr _AIL_Describe_Driver
        add     sp, 2
        mov     es, dx
        mov     di, ax
        or      dx, ax
        mov     ax, 0FFFFh
        je      short L230C7
        mov     dx, word ptr es:[di]
        cmp     dx, word ptr cs:L229C8
        ja      short L230C7

        ; Registered: return its handle
L230C3:
        mov     ax, word ptr cs:L227B8

        ; Restore the flags
L230C7:
        or      bh, 0
        push    cs
        call    L230C7+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret

        ; DIGPAK: only one at a time
L230D3:
        mov     ax, 0FFFFh
        cmp     word ptr cs:L23430, 0
        jne     short L230C7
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
        jmp     short L230C3
_AIL_Register_Driver ENDP

; void far Unused_AIL_Release_Driver(int driver)
;
; Releases driver handle [bp+6] (nothing for 16 or more): clears its function table, and the
; DIGPAK registration if it was the DIGPAK driver. Does not shut the driver down.
;
; Returns nothing. Changes AX and BX; saves DS, SI, DI and the flags.
_Unused_AIL_Release_Driver PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli
        mov     bx, word ptr [bp+6]
        cmp     bx, 10h
        jae     short L2314F
        shl     bx, 1
        shl     bx, 1
        mov     word ptr cs:L22734[bx], 0
        mov     word ptr cs:L22736[bx], 0
        cmp     word ptr cs:L23430, 0
        je      short L2314F
        mov     ax, word ptr [bp+6]
        cmp     ax, word ptr cs:L2342E
        jne     short L2314F
        mov     word ptr cs:L23430, 0
L2314F:
        db      80h                     ; or bh, 0, whose operand byte is the iret the call
_Unused_Release_Driver_Flags LABEL NEAR                   ; below reaches: popf without the 286's bug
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

; Stack slots of AIL_Describe_Driver (far call: [bp+2] return offset, [bp+4] return segment)
desc_driver     EQU     <word ptr [bp+6]>       ; driver handle

; struct Driver_Description far *far AIL_Describe_Driver(int desc_driver)
;
; Asks driver desc_driver ([bp+6]) for its description (AIL_DESCRIBE_DRIVER), handing it the
; address of AIL_Interrupt_Divisor, through which the driver can read the PIT divisor.
;
; Returns DX:AX = far address of the description (AIL_DESC_*, AIL_DRVR_DSP), or 0:0 if the
; handle is free. Changes BX, CX and ES, and what the driver changes.
_AIL_Describe_Driver PROC FAR
        push    bp
        mov     bp, sp

        ; AIL_DESCRIBE_DRIVER(desc_driver, AIL_Interrupt_Divisor)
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
; AIL_DETECT_DEVICE: asks driver [sp+4] whether its card answers at the I/O port, IRQ, DMA
; channel and DRQ given, all on the stack.
;
; Returns AX nonzero if it does, 0 if not or the driver lacks the function. Changes BX, CX
; and ES, and what the driver changes.
_AIL_Detect_Device PROC FAR
        mov     ax, AIL_DETECT_DEVICE
        jmp     near ptr _Call_Driver_Function
_AIL_Detect_Device ENDP

; Stack slots of AIL_Init_Driver (far call: [bp+2] return offset, [bp+4] return segment)
init_driver     EQU     <word ptr [bp+6]>       ; driver handle
init_io         EQU     <word ptr [bp+8]>       ; the card's I/O port
init_irq        EQU     <word ptr [bp+0Ah]>     ; its IRQ
init_dma        EQU     <word ptr [bp+0Ch]>     ; its DMA channel
init_drq        EQU     <word ptr [bp+0Eh]>     ; its DRQ

; void far AIL_Init_Driver(int init_driver, int init_io, int init_irq, int init_dma, int init_drq)
;
; Initializes driver init_driver ([bp+6]) for the card at the port, IRQ, DMA channel and DRQ
; given (AIL_INIT_DRIVER), and marks it initialized. If its description asks for a service
; rate and it has a service routine (AIL_SERVE_DRIVER), first registers a timer that calls the
; routine at that rate, and starts it once the driver is set up. Nothing for a handle of 16
; or more.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI,
; DI and the flags.
_AIL_Init_Driver PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        pushf
        cli
        cmp     init_driver, 10h
        jb      short L23198
        jmp     near ptr L2322D

        ; The service rate its description asks for, -1 for none
L23198:
        mov     word ptr cs:L227BE, 0FFFFh
        push    init_driver
        call    _AIL_Describe_Driver
        add     sp, 2
        mov     es, dx
        mov     di, ax
        mov     si, word ptr es:[di+AIL_DESC_SERVICE_RATE]
        cmp     si, -1
        je      short L231F4

        ; Its service routine
        mov     ax, AIL_SERVE_DRIVER
        mov     bx, init_driver
        call    _Find_Driver_Function
        mov     bx, ax
        or      bx, dx
        je      short L231F4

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

        ; ... at the service rate: AIL_Set_Timer_Frequency(timer, rate)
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
L231F4:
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
        je      short L2322D
        push    word ptr cs:L227BE
        call    _AIL_Start_Timer
        add     sp, 2

        ; Restore the flags
L2322D:
        or      bh, 0
        push    cs
        call    L2322D+1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_AIL_Init_Driver ENDP

; Stack slots of AIL_Shutdown_Driver (far call: ss:[bx+0] return offset, ss:[bx+2] return segment)
shut_driver     EQU     <word ptr ss:[bx+4]>    ; driver handle; the sign-off text follows

; void far AIL_Shutdown_Driver(int shut_driver, char far *msg)
;
; Shuts driver shut_driver (first argument) down, if it was initialized: releases its service
; timer and jumps to its AIL_SHUTDOWN_DRIVER with the far sign-off text that follows on the
; stack. Nothing for a handle of 16 or more or a driver not initialized.
;
; Returns what the driver returns (AX as on entry if it shuts none down). Changes AX, BX, CX,
; DX and ES, and what the driver changes.
_AIL_Shutdown_Driver PROC FAR
        ; The handle, if under 16
        mov     bx, sp
        mov     bx, shut_driver
        cmp     bx, 10h
        jae     short L2326B

        ; Only an initialized driver, which is so no longer
        shl     bx, 1
        mov     dx, 0
        xchg    word ptr cs:L22794[bx], dx
        cmp     dx, 0
        je      short L2326B

        ; Release its service timer
        mov     dx, word ptr cs:L22774[bx]
        cmp     dx, -1
        je      short L23265
        push    dx
        call    _AIL_Release_Timer_Handle
        add     sp, 2

        ; Hand over to the driver
L23265:
        mov     ax, AIL_SHUTDOWN_DRIVER
        jmp     near ptr _Call_Driver_Function
L2326B:
        ret
        ; Unreferenced stubs, each mov ax, n and a jump to Call_Driver_Function: AIL_INDEX_VOC_BLOCK,
        ; AIL_REGISTER_SOUND_BUFFER, AIL_FORMAT_SOUND_BUFFER, AIL_SOUND_BUFFER_STATUS
        db      0B8h, 78h, 0, 0E9h, 90h, 0F7h, 0B8h, 79h
        db      0, 0E9h, 8Ah, 0F7h, 0B8h, 86h, 0, 0E9h
        db      84h, 0F7h, 0B8h, 7Ah, 0, 0E9h, 7Eh, 0F7h
_AIL_Shutdown_Driver ENDP

; The API routines from here to AIL_Set_Relative_Volume call one driver function each, through Call_Driver_Function:
; the first argument on the stack is the driver handle, the rest go to the function as they
; are. Each returns what the function returns (DX:AX = 0:0 if the driver lacks it), and
; changes BX, CX and ES and what the driver changes.

; void far AIL_Play_VOC_File(int driver, void far *voc, int marker)
;
; AIL_PLAY_VOC_FILE: makes the VOC file at voc, from the block after marker (-1: from the
; start), the digital driver's sound to play.
_AIL_Play_VOC_File PROC FAR
        mov     ax, AIL_PLAY_VOC_FILE
        jmp     near ptr _Call_Driver_Function
_AIL_Play_VOC_File ENDP

; void far AIL_Format_VOC_File(int driver, void far *voc, int marker)
;
; AIL_FORMAT_VOC_FILE: converts the samples of the VOC file at voc, from the block after
; marker (-1: from the start), to the card's form, in place.
_AIL_Format_VOC_File PROC FAR
        mov     ax, AIL_FORMAT_VOC_FILE
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stub: AIL_VOC_PLAYBACK_STATUS
        db      0B8h, 7Ch, 0, 0E9h, 6Ch, 0F7h
_AIL_Format_VOC_File ENDP

; void far AIL_Start_Digital_Playback(int driver)
;
; AIL_START_DIGITAL_PLAYBACK: starts playing the VOC file or the queued sound buffers.
_AIL_Start_Digital_Playback PROC FAR
        mov     ax, AIL_START_DIGITAL_PLAYBACK
        jmp     near ptr _Call_Driver_Function
_AIL_Start_Digital_Playback ENDP

; void far AIL_Stop_Digital_Playback(int driver)
;
; AIL_STOP_DIGITAL_PLAYBACK: stops the digitised sound playing.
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

; unsigned long far AIL_State_Table_Size(int driver)
;
; AIL_STATE_TABLE_SIZE: DX:AX = bytes the music driver needs for each sequence's state.
_AIL_State_Table_Size PROC FAR
        mov     ax, AIL_STATE_TABLE_SIZE
        jmp     near ptr _Call_Driver_Function
_AIL_State_Table_Size ENDP

; int far AIL_Register_Sequence(int driver, void far *xmidi, int sequence, void far *state,
;                   void far *controllers)
;
; AIL_REGISTER_SEQUENCE: AX = a handle for sequence number `sequence` of the XMIDI file at
; xmidi, kept in the state table at state, or -1.
_AIL_Register_Sequence PROC FAR
        mov     ax, AIL_REGISTER_SEQUENCE
        jmp     near ptr _Call_Driver_Function
_AIL_Register_Sequence ENDP

; void far AIL_Release_Sequence(int driver, int sequence)
;
; AIL_RELEASE_SEQUENCE: frees a sequence handle.
_AIL_Release_Sequence PROC FAR
        mov     ax, AIL_RELEASE_SEQUENCE
        jmp     near ptr _Call_Driver_Function
_AIL_Release_Sequence ENDP

; unsigned far AIL_Timbre_Cache_Size(int driver)
;
; AIL_TIMBRE_CACHE_SIZE: AX = bytes the music driver's timbre cache should have.
_AIL_Timbre_Cache_Size PROC FAR
        mov     ax, AIL_TIMBRE_CACHE_SIZE
        jmp     near ptr _Call_Driver_Function
_AIL_Timbre_Cache_Size ENDP

; void far AIL_Define_Timbre_Cache(int driver, void far *cache, unsigned bytes)
;
; AIL_DEFINE_TIMBRE_CACHE: gives the music driver its timbre cache.
_AIL_Define_Timbre_Cache PROC FAR
        mov     ax, AIL_DEFINE_TIMBRE_CACHE
        jmp     near ptr _Call_Driver_Function
_AIL_Define_Timbre_Cache ENDP

; unsigned far AIL_Timbre_Request(int driver, int sequence)
;
; AIL_TIMBRE_REQUEST: AX = bank * 256 + patch of a timbre the sequence still needs, 0FFFFh
; when it has them all.
_AIL_Timbre_Request PROC FAR
        mov     ax, AIL_TIMBRE_REQUEST
        jmp     near ptr _Call_Driver_Function
_AIL_Timbre_Request ENDP

; void far AIL_Install_Timbre(int driver, int bank, int patch, void far *timbre)
;
; AIL_INSTALL_TIMBRE: loads a timbre into the music driver's cache.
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
; AIL_START_SEQUENCE: plays a sequence.
_AIL_Start_Sequence PROC FAR
        mov     ax, AIL_START_SEQUENCE
        jmp     near ptr _Call_Driver_Function
_AIL_Start_Sequence ENDP

; void far AIL_Stop_Sequence(int driver, int sequence)
;
; AIL_STOP_SEQUENCE: stops a sequence.
_AIL_Stop_Sequence PROC FAR
        mov     ax, AIL_STOP_SEQUENCE
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stub for driver function 0ADh
        db      0B8h, 0ADh, 0, 0E9h, 0EEh, 0F6h
_AIL_Stop_Sequence ENDP

; int far AIL_Sequence_Status(int driver, int sequence)
;
; AIL_SEQUENCE_STATUS: AX = 1 while the sequence plays, 2 once done.
_AIL_Sequence_Status PROC FAR
        mov     ax, AIL_SEQUENCE_STATUS
        jmp     near ptr _Call_Driver_Function
_AIL_Sequence_Status ENDP

; int far AIL_Relative_Volume(int driver, int sequence)
;
; AIL_RELATIVE_VOLUME: AX = the sequence's volume, percent.
_AIL_Relative_Volume PROC FAR
        mov     ax, AIL_RELATIVE_VOLUME
        jmp     near ptr _Call_Driver_Function
        ; Unreferenced stub for driver function 0B0h
        db      0B8h, 0B0h, 0, 0E9h, 0DCh, 0F6h
_AIL_Relative_Volume ENDP

; void far AIL_Set_Relative_Volume(int driver, int sequence, int percent, int milliseconds)
;
; AIL_SET_RELATIVE_VOLUME: brings the sequence's volume to percent over milliseconds.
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

; Give_Timer_To_DIGPAK (no arguments)
;
; Before a DIGPAK sound starts: a DIGPAK driver that uses the timer takes IRQ 0 while it
; plays, so while timers are registered this gives INT_TIMER back to the handler before
; Install_Timer_Handler (Remove_Timer_Handler). The runtime's timers stop until Take_Timer_From_DIGPAK.
;
; Returns nothing. Changes AX, DX and ES; saves DS, SI and DI.
_Give_Timer_To_DIGPAK PROC FAR
        push    ds
        push    si
        push    di

        ; Only for a driver that uses the timer, while Timer_Interrupt_Handler has INT_TIMER
        test    word ptr cs:L23438, DIGPAK_CAP_USES_TIMER
        je      short L234BD
        cmp     word ptr cs:L22610, 0
        je      short L234BD
        cmp     word ptr cs:L23488, 0
        je      short L234BD

        ; Hand the interrupt over
        call    _Remove_Timer_Handler
        mov     word ptr cs:L23488, 0
        jmp     short L234BD

        ; Unreached: tell the driver the PIT divisor the runtime uses
        mov     ax, DIGPAK_SET_TIMER_RATE
        mov     dx, word ptr cs:L22732
        int     INT_DIGPAK
L234BD:
        pop     di
        pop     si
        pop     ds
        ret
_Give_Timer_To_DIGPAK ENDP

; Take_Timer_From_DIGPAK (no arguments)
;
; After a DIGPAK sound, undoes Give_Timer_To_DIGPAK: if it handed INT_TIMER over while timers are
; registered, sets the PIT back to the runtime's divisor and installs Timer_Interrupt_Handler again.
;
; Returns nothing. Changes AX, BX, DX and ES; saves DS, SI and DI.
_Take_Timer_From_DIGPAK PROC FAR
        push    ds
        push    si
        push    di

        ; Only for a driver that uses the timer, while DIGPAK has INT_TIMER
        test    word ptr cs:L23438, DIGPAK_CAP_USES_TIMER
        je      short L234F4
        cmp     word ptr cs:L22610, 0
        je      short L234F4
        cmp     word ptr cs:L23488, 0
        jne     short L234F4

        ; The runtime's PIT divisor (the driver may have changed it), and its handler
        call    _AIL_Interrupt_Divisor
        push    ax
        call    _Set_PIT_Divisor
        add     sp, 2
        call    _Install_Timer_Handler
        mov     word ptr cs:L23488, 1
L234F4:
        pop     di
        pop     si
        pop     ds
        ret
_Take_Timer_From_DIGPAK ENDP

; long far Unused_Far_Address_Difference(unsigned off1, unsigned seg1, unsigned off2, unsigned seg2)
;
; Returns DX:AX = the bytes from far address seg1:off1 ([bp+6], [bp+8]) to seg2:off2 ([bp+0Ah],
; [bp+0Ch]), from their linear (20-bit) addresses. Unreferenced.
;
; Changes AX, BX, CX and DX; saves DS, SI and DI.
_Unused_Far_Address_Difference PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+0Ch]
        mov     dx, 0
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        add     ax, word ptr [bp+0Ah]
        adc     dx, 0
        mov     bx, word ptr [bp+8]
        mov     cx, 0
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        shl     bx, 1
        rcl     cx, 1
        add     bx, word ptr [bp+6]
        adc     cx, 0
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
; Returns AX = the type (VOC_*) of the VOC block at L23470.
;
; Changes AX; saves DS, SI and DI.
_Get_VOC_Block_Type PROC FAR
        push    ds
        push    si
        push    di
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
; Returns AX = the number of the VOC block at L23470 if it is a marker (VOC_MARKER), else -1.
;
; Changes AX; saves DS, SI and DI.
_Get_VOC_Marker_Number PROC FAR
        push    ds
        push    si
        push    di
        lds     si, dword ptr cs:L23470
        cmp     byte ptr [si], 4
        mov     ax, 0FFFFh
        jne     short L23561
        mov     ax, word ptr [si+4]
L23561:
        pop     di
        pop     si
        pop     ds
        ret
_Get_VOC_Marker_Number ENDP

; unsigned long far VOC_Time_Constant_To_Rate(int time_constant)
;
; Returns DX:AX = the sample rate in Hz of a VOC time constant, the low byte of [bp+6]:
; 1000000 / (256 - time_constant).
;
; Changes AX, BX, CX and DX; saves DS, SI and DI.
_VOC_Time_Constant_To_Rate PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     bx, word ptr [bp+6]
        mov     bh, 0
        mov     ax, 100h
        sub     ax, bx
        push    ax
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    ax
        push    ax
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0Fh
        pop     bp
        push    ax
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

; Stack slots of DIGPAK_Massage_Samples (far call: [bp+2] return offset, [bp+4] return segment)
fmt_rate        EQU     <word ptr [bp+6]>       ; sample rate, Hz
fmt_data        EQU     <dword ptr [bp+8]>      ; far address of the samples
fmt_len_lo      EQU     <word ptr [bp+0Ch]>     ; bytes of samples, low word
fmt_len_hi      EQU     <word ptr [bp+0Eh]>     ; ... high word

; void far DIGPAK_Massage_Samples(int fmt_rate, void far *fmt_data, unsigned long fmt_len)
;
; Converts fmt_len ([bp+0Ch]) bytes of samples at fmt_data ([bp+8]), played at fmt_rate
; ([bp+6]) Hz, to the DIGPAK driver's own form in place (DIGPAK_MASSAGE), 32 KB at a time.
; Nothing for a driver that plays samples as they are (no DIGPAK_CAP_MASSAGE).
;
; Returns nothing. Changes AX and CX, and what the driver changes; saves DS, SI and DI.
_DIGPAK_Massage_Samples PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Only for a driver that needs it
        test    word ptr cs:L23438, DIGPAK_CAP_MASSAGE
        jne     short L235B2
        jmp     near ptr L2364E

        ; The sound structure L23446: status word, rate, the samples
L235B2:
        mov     word ptr cs:L2344C, offset L23484
        mov     word ptr cs:L2344E, cs
        mov     ax, fmt_rate
        mov     word ptr cs:L23450, ax
        lds     si, fmt_data
L235C8:
        mov     word ptr cs:L23446, si
        mov     word ptr cs:L23448, ds

        ; More than 32 KB left: convert 32 KB
        cmp     fmt_len_hi, 0
        ja      short L235DF
        cmp     fmt_len_lo, 8000h
        jbe     short L2363A
L235DF:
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

        ; Step DS:SI 32 KB on, through the linear address, normalized (SI under 16)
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
        sub     fmt_len_lo, 8000h
        sbb     fmt_len_hi, 0
        jmp     short L235C8

        ; Convert the rest, if any
L2363A:
        mov     cx, fmt_len_lo
        jcxz    short L2364E
        mov     word ptr cs:L2344A, cx
        push    cs
        pop     ds
        mov     si, offset L23446
        mov     ax, DIGPAK_MASSAGE
        int     INT_DIGPAK
L2364E:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Massage_Samples ENDP

; Stack slots of DIGPAK_Set_Callback (far call: [bp+2] return offset, [bp+4] return segment)
cb_off          EQU     <word ptr [bp+6]>       ; far routine to call: offset
cb_seg          EQU     <word ptr [bp+8]>       ; ... and segment; 0:0 for none

; void far DIGPAK_Set_Callback(void (far *cb)(void))
;
; Has the DIGPAK driver call cb ([bp+6]) when the sound playing ends, with DS set to this
; segment (DIGPAK_SET_CALLBACK); 0:0 for no call.
;
; Returns nothing. Changes AX, BX and DX, and what the driver changes; saves DS, SI and DI.
_DIGPAK_Set_Callback PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     ax, cs
        mov     ds, ax
        mov     bx, cb_off
        mov     dx, cb_seg
        mov     ax, DIGPAK_SET_CALLBACK
        int     INT_DIGPAK
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Set_Callback ENDP

; VOC_Piece_End_Callback: the DIGPAK driver's callback (DIGPAK_Set_Callback) at the end of a piece of a VOC file
;
; Called by the driver from its interrupt, with DS = this segment. Takes INT_TIMER back for
; the runtime (Take_Timer_From_DIGPAK), then plays the next 32 KB of the block, or else goes on to the
; blocks after it (Play_VOC_Blocks).
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes.
_VOC_Piece_End_Callback PROC FAR
        cld
        call    _Take_Timer_From_DIGPAK

        ; More of this block: play it
        mov     ax, word ptr cs:L2347E
        or      ax, word ptr cs:L23480
        je      short L23683
        push    cs
        call    near ptr _DIGPAK_Play_Next_Piece
        jmp     short L2368B

        ; Else the next block
L23683:
        push    cs
        call    near ptr _Next_VOC_Block
        push    cs
        call    near ptr _Play_VOC_Blocks
L2368B:
        ret
_VOC_Piece_End_Callback ENDP

; Sound_Buffer_Piece_End_Callback: the DIGPAK driver's callback (DIGPAK_Set_Callback) at the end of a piece of a sound buffer
;
; Called by the driver from its interrupt, with DS = this segment. Takes INT_TIMER back for
; the runtime (Take_Timer_From_DIGPAK), then plays the next 32 KB of the buffer; or else marks the buffer
; done and starts the other one if it waits (Find_Waiting_Sound_Buffer).
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes.
_Sound_Buffer_Piece_End_Callback PROC FAR
        cld
        call    _Take_Timer_From_DIGPAK

        ; More of this buffer: play it
        mov     ax, word ptr cs:L2347E
        or      ax, word ptr cs:L23480
        je      short L236A2
        push    cs
        call    near ptr _DIGPAK_Play_Next_Piece
        jmp     short L236BF

        ; Else it is done; play the buffer that waits, if one does
L236A2:
        mov     bx, word ptr cs:L2346E
        mov     word ptr cs:L23466[bx], AIL_DAC_DONE
        push    cs
        call    near ptr _Find_Waiting_Sound_Buffer
        cmp     ax, 0FFFFh
        je      short L236BF
        push    ax
        push    cs
        call    near ptr _Play_Sound_Buffer
        add     sp, 2
L236BF:
        ret
_Sound_Buffer_Piece_End_Callback ENDP

; Next_VOC_Block (no arguments)
;
; Steps L23470 on to the next VOC block: past the type byte, the 24-bit length and the body,
; normalized (offset under 16).
;
; Returns nothing. Changes AX and DX; saves DS, SI and DI.
_Next_VOC_Block PROC FAR
        push    ds
        push    si
        push    di
        lds     si, dword ptr cs:L23470
        inc     si
        lodsw
        mov     dl, byte ptr [si]
        mov     dh, 0
        inc     si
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
        pop     di
        pop     si
        pop     ds
        ret
_Next_VOC_Block ENDP

; int far Find_Waiting_Sound_Buffer(void)
;
; Picks the sound buffer to play next: AX = 0 if buffer 0 waits (AIL_DAC_STOPPED), else 1 if
; buffer 1 does, else -1, setting the playback status L2346C to AIL_DAC_DONE.
;
; Changes AX; saves DS, SI and DI.
_Find_Waiting_Sound_Buffer PROC FAR
        push    ds
        push    si
        push    di
        mov     ax, 0
        cmp     word ptr cs:L23466, 0
        je      short L23738
        mov     ax, 1
        cmp     word ptr cs:L23468, 0
        je      short L23738
        mov     word ptr cs:L2346C, 3
        mov     ax, 0FFFFh
L23738:
        pop     di
        pop     si
        pop     ds
        ret
_Find_Waiting_Sound_Buffer ENDP

; Play_VOC_Blocks (no arguments)
;
; Plays the VOC file on from its block at L23470: follows repeats (VOC_REPEAT, VOC_REPEAT_END)
; and skips other blocks up to the next block of samples, which it starts playing through
; DIGPAK with VOC_Piece_End_Callback to be called at its end (and so on through the file). At the file's
; end or a marker (VOC_MARKER), sets the playback status L2346C to AIL_DAC_DONE instead.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_Play_VOC_Blocks PROC FAR
        push    ds
        push    si
        push    di

        ; By the type of the block
L2373F:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short L23766
        cmp     ax, VOC_SOUND
        jne     short L23750
        jmp     near ptr L2381D
L23750:
        cmp     ax, VOC_CONTINUE
        je      short L237BD
        cmp     ax, VOC_MARKER
        je      short L23766
        cmp     ax, VOC_REPEAT
        je      short L23776
        cmp     ax, VOC_REPEAT_END
        je      short L23797
        jmp     short L23770

        ; End of the file, or a marker: done
L23766:
        mov     word ptr cs:L2346C, AIL_DAC_DONE
        jmp     near ptr L2388F

        ; Any other block: skip it
L23770:
        call    _Next_VOC_Block
        jmp     short L2373F

        ; Repeat: keep its count, and the block after it to come back to
L23776:
        lds     si, dword ptr cs:L23470
        mov     ax, word ptr [si+VOC_BLOCK_BODY]
        mov     word ptr cs:L23478, ax
        call    _Next_VOC_Block
        lds     si, dword ptr cs:L23470
        mov     word ptr cs:L23474, si
        mov     word ptr cs:L23476, ds
        jmp     short L2373F

        ; End of the repeat: no repeats left, go on past it; else back to its start,
        ; counting one off unless it repeats forever
L23797:
        cmp     word ptr cs:L23478, 0
        je      short L23770
        lds     si, dword ptr cs:L23474
        mov     word ptr cs:L23470, si
        mov     word ptr cs:L23472, ds
        cmp     word ptr cs:L23478, VOC_REPEAT_FOREVER
        je      short L2373F
        dec     word ptr cs:L23478
        jmp     short L2373F

        ; More samples at the last rate: have VOC_Piece_End_Callback called at their end ...
L237BD:
        lds     si, dword ptr cs:L23470
        mov     ax, offset _VOC_Piece_End_Callback
        push    cs
        push    ax
        call    _DIGPAK_Set_Callback
        add     sp, 4

        ; ... and play the body, from its address made linear and normalized
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dl, byte ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0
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
        push    dx
        push    ax
        push    ds
        push    si
        push    cs
        call    near ptr _DIGPAK_Play_Samples
        add     sp, 8
        jmp     short L2388F

        ; Samples with their rate: the rate for DIGPAK, VOC_Piece_End_Callback called at their end ...
L2381D:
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

        ; ... and play the samples after the rate and packing bytes
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dl, byte ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0
        sub     ax, 2
        sbb     dx, 0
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
        push    dx
        push    ax
        push    ds
        push    si
        push    cs
        call    near ptr _DIGPAK_Play_Samples
        add     sp, 8
L2388F:
        pop     di
        pop     si
        pop     ds
        ret
_Play_VOC_Blocks ENDP

; Stack slots of Play_Sound_Buffer (far call: [bp+2] return offset, [bp+4] return segment)
play_buffer     EQU     <word ptr [bp+6]>       ; sound buffer, 0 or 1

; void far Play_Sound_Buffer(int play_buffer)
;
; Starts playing sound buffer play_buffer ([bp+6]) through DIGPAK, at its own rate, with
; Sound_Buffer_Piece_End_Callback to be called at its end.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_Play_Sound_Buffer PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The buffer plays
        mov     si, play_buffer
        shl     si, 1
        mov     word ptr cs:L23466[si], AIL_DAC_PLAYING
        mov     word ptr cs:L2346E, si

        ; Its rate for DIGPAK, and Sound_Buffer_Piece_End_Callback called at its end
        push    word ptr cs:L23462[si]
        call    _VOC_Time_Constant_To_Rate
        add     sp, 2
        mov     word ptr cs:L23444, ax
        mov     ax, offset _Sound_Buffer_Piece_End_Callback
        push    cs
        push    ax
        call    _DIGPAK_Set_Callback
        add     sp, 4

        ; Play its samples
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

; Stack slots of DIGPAK_Play_Samples (far call: [bp+2] return offset, [bp+4] return segment)
play_data       EQU     <dword ptr [bp+6]>      ; far address of the samples
play_len_lo     EQU     <word ptr [bp+0Ah]>     ; bytes of samples, low word
play_len_hi     EQU     <word ptr [bp+0Ch]>     ; ... high word

; void far DIGPAK_Play_Samples(void far *play_data, unsigned long play_len)
;
; Starts playing play_len ([bp+0Ah]) bytes of samples at play_data ([bp+6]) through DIGPAK,
; at the rate in L23444: keeps them as the samples left and plays the first 32 KB (DIGPAK_Play_Next_Piece).
; The callback set before plays the rest.
;
; Returns nothing. Changes AX, BX, DX and ES, and what the driver changes; saves DS, SI and
; DI.
_DIGPAK_Play_Samples PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        lds     si, play_data
        mov     ax, play_len_lo
        mov     dx, play_len_hi
        mov     word ptr cs:L2347A, si
        mov     word ptr cs:L2347C, ds
        mov     word ptr cs:L2347E, ax
        mov     word ptr cs:L23480, dx
        push    cs
        call    near ptr _DIGPAK_Play_Next_Piece
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Play_Samples ENDP

; Stack slots of DIGPAK_Play_Next_Piece (far call: [bp+2] return offset, [bp+4] return segment)
chunk_len       EQU     <word ptr [bp-2]>       ; bytes played this time

; DIGPAK_Play_Next_Piece (no arguments)
;
; Plays the next piece, up to 32 KB, of the samples left (L2347A, L2347E) through DIGPAK at
; the rate in L23444, and takes it off them. A driver that uses the timer gets INT_TIMER first
; (Give_Timer_To_DIGPAK); converted samples (DIGPAK_CAP_MASSAGE) play with DIGPAK_PLAY_MASSAGED.
;
; Returns nothing. Changes AX, BX, DX and ES, and what the driver changes; saves DS, SI and
; DI.
_DIGPAK_Play_Next_Piece PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    ds
        push    si
        push    di

        ; 32 KB, or what is left if less
        mov     ax, 8000h
        cmp     word ptr cs:L23480, 0
        ja      short L23930
        cmp     word ptr cs:L2347E, ax
        ja      short L23930
        mov     ax, word ptr cs:L2347E
L23930:
        mov     chunk_len, ax

        ; The sound structure L2343A: length, status word ...
        mov     word ptr cs:L2343E, ax
        mov     word ptr cs:L23440, offset L23484
        mov     word ptr cs:L23442, cs

        ; ... and the samples' address, normalized (offset under 16)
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

        ; Step the samples left past this piece, normalized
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
        add     bx, chunk_len
        adc     cx, 0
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
        sub     ax, chunk_len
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
        je      short L239DF
        mov     ax, DIGPAK_PLAY_MASSAGED
L239DF:
        int     INT_DIGPAK
        pop     di
        pop     si
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_DIGPAK_Play_Next_Piece ENDP

; void far *far DIGPAK_Describe_Driver(int driver, void far *intdiv)
;
; AIL_DESCRIBE_DRIVER for the DIGPAK driver. The first time, installs the driver (its far
; entry at DIGPAK_INIT_OFS), and reads its capabilities: a driver that uses the timer asks a
; service rate of 0, any other none (-1). Each time, copies the card's name from the image
; (at DIGPAK_NAME_OFS, up to 78 characters, to the first control code) as the description's
; one device name. The arguments are not used.
;
; Returns DX:AX = far address of the description, L233C2. Changes CX and ES, and what the
; driver changes; saves DS, SI and DI.
_DIGPAK_Describe_Driver PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Once: call the driver's install entry
        cmp     word ptr cs:L23432, 0
        jne     short L23A31
        les     di, dword ptr cs:L23434
        mov     word ptr cs:L2342C, es
        add     di, DIGPAK_INIT_OFS
        mov     word ptr cs:L2342A, di
        call    dword ptr cs:L2342A

        ; Its capabilities, and the service rate they give
        mov     ax, DIGPAK_CAPABILITIES
        int     INT_DIGPAK
        mov     word ptr cs:L23438, ax
        mov     ax, 0FFFFh
        test    word ptr cs:L23438, DIGPAK_CAP_USES_TIMER
        je      short L23A26
        mov     ax, 0
L23A26:
        mov     word ptr cs:L233D6, ax
        mov     word ptr cs:L23432, 1

        ; Copy its name, up to a control code (below 20h) or 78 characters
L23A31:
        les     di, dword ptr cs:L23434
        mov     si, 0
        mov     cx, 4Eh
L23A3C:
        mov     al, byte ptr es:[di+DIGPAK_NAME_OFS]
        cmp     al, 20h
        jb      short L23A4D
        mov     byte ptr cs:L233DA[si], al
        inc     si
        inc     di
        loop    short L23A3C

        ; End it, and the list of names after it
L23A4D:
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

; int far DIGPAK_Detect_Device(int driver, int io, int irq, int dma, int drq)
;
; AIL_DETECT_DEVICE for the DIGPAK driver: the driver found its card when it was loaded, so
; this always answers yes.
;
; Returns AX = 1. Saves DS, SI and DI.
_DIGPAK_Detect_Device PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     ax, 1
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Detect_Device ENDP

; void far DIGPAK_Init_Driver(int driver, int io, int irq, int dma, int drq)
;
; AIL_INIT_DRIVER for the DIGPAK driver: registers the adapter's timer, installs the driver if
; DIGPAK_Describe_Driver has not, and starts with nothing to play. The arguments are not used.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Init_Driver PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Register a timer with no callback, never started: it keeps the timer service, and
        ; Timer_Interrupt_Handler on INT_TIMER, for Give_Timer_To_DIGPAK and Take_Timer_From_DIGPAK to hand over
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

        ; Nothing playing: buffer mode, both buffers done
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

; void far DIGPAK_Shutdown_Driver(int driver, char far *msg)
;
; AIL_SHUTDOWN_DRIVER for the DIGPAK driver: stops the sound, removes the driver (its far
; entry at DIGPAK_DEINIT_OFS) and releases the adapter's timer. The arguments are not used.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Shutdown_Driver PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Stop playing
        push    cs
        call    near ptr _DIGPAK_Stop_Digital_Playback

        ; Call the driver's remove entry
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

; Stack slots of DIGPAK_Index_VOC_Block (far call: [bp+2] return offset, [bp+4] return segment; the
; driver handle at [bp+6] is not used)
ivoc_file       EQU     <dword ptr [bp+8]>      ; far address of the VOC file
ivoc_marker     EQU     <word ptr [bp+0Ch]>     ; marker to start after, -1 for the start
ivoc_buffer     EQU     <dword ptr [bp+0Eh]>    ; far address of the sound buffer to fill (AIL_SB_*)

; int far DIGPAK_Index_VOC_Block(int driver, void far *ivoc_file, int ivoc_marker, void far *ivoc_buffer)
;
; AIL_INDEX_VOC_BLOCK for the DIGPAK driver: finds in the VOC file at ivoc_file ([bp+8]) the
; first sound block (VOC_SOUND) after the marker ivoc_marker ([bp+0Ch]; -1: from the start),
; and fills the sound buffer at ivoc_buffer ([bp+0Eh]) with it: packing, time constant, the
; samples' far address (normalized) and length.
;
; Returns AX = 1 if found, 0 if the file ends first. Changes BX, DX and ES; saves DS, SI and
; DI.
_DIGPAK_Index_VOC_Block PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; The first block, at the offset the header gives, normalized
        lds     si, ivoc_file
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
        mov     bx, ivoc_marker

        ; By the type of the block: the file's end returns AX = 0
L23B56:
        mov     al, byte ptr [si]
        mov     ah, 0
        cmp     ax, VOC_END
        jne     short L23B62
        jmp     near ptr L23C2F

        ; A sound block past the marker is the one
L23B62:
        cmp     ax, VOC_SOUND
        jne     short L23B6E
        cmp     bx, -1
        je      short L23BBC
        jmp     short L23B7B

        ; The marker: passed
L23B6E:
        cmp     ax, VOC_MARKER
        jne     short L23B7B
        cmp     bx, word ptr [si+VOC_BLOCK_BODY]
        jne     short L23B7B
        mov     bx, 0FFFFh

        ; On to the next block (as Next_VOC_Block)
L23B7B:
        inc     si
        lodsw
        mov     dl, byte ptr [si]
        mov     dh, 0
        inc     si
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
        jmp     short L23B56

        ; Fill the buffer: time constant, packing (word 0), bytes of samples ...
L23BBC:
        les     di, ivoc_buffer
        mov     al, byte ptr [si+VOC_BLOCK_BODY]
        mov     ah, 0
        mov     word ptr es:[di+AIL_SB_RATE], ax
        mov     al, byte ptr [si+VOC_SOUND_PACK]
        mov     ah, 0
        mov     word ptr es:[di], ax
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dl, byte ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0
        sub     ax, 2
        sbb     dx, 0
        mov     word ptr es:[di+AIL_SB_LEN], ax
        mov     word ptr es:[di+AIL_SB_LEN+2], dx

        ; ... and the samples' address, normalized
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
        mov     ax, 1
L23C2F:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Index_VOC_Block ENDP

; Stack slots of DIGPAK_Register_Sound_Buffer (far call: [bp+2] return offset, [bp+4] return segment; the
; driver handle at [bp+6] is not used)
regbuf_index    EQU     <word ptr [bp+8]>       ; sound buffer, 0 or 1
regbuf_buffer   EQU     <dword ptr [bp+0Ah]>    ; far address of the sound buffer (AIL_SB_*)

; void far DIGPAK_Register_Sound_Buffer(int driver, int regbuf_index, void far *regbuf_buffer)
;
; AIL_REGISTER_SOUND_BUFFER for the DIGPAK driver: queues the sound buffer at regbuf_buffer
; ([bp+0Ah]) as buffer regbuf_index ([bp+8]), waiting to play. If a VOC file was playing, stops
; it first and turns to buffer mode.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Register_Sound_Buffer PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; In VOC file mode: stop the sound (DIGPAK_Stop_Digital_Playback(0)) and turn to buffer mode
        cmp     word ptr cs:L2346A, 0
        jne     short L23C5A
        push    ax                      ; push 0
        push    bp
        mov     bp, sp
        mov     word ptr [bp+2], 0
        pop     bp
        push    cs
        call    near ptr _DIGPAK_Stop_Digital_Playback
        add     sp, 2
        mov     word ptr cs:L2346A, 1

        ; Copy the buffer's rate, samples and length, and set it waiting
L23C5A:
        mov     di, regbuf_index
        shl     di, 1
        lds     si, regbuf_buffer
        mov     ax, word ptr [si+AIL_SB_RATE]
        mov     word ptr cs:L23462[di], ax
        les     bx, dword ptr [si+AIL_SB_DATA]
        mov     word ptr cs:L23452[di], bx
        mov     word ptr cs:L23456[di], es
        mov     ax, word ptr [si+AIL_SB_LEN]
        mov     word ptr cs:L2345A[di], ax
        mov     ax, word ptr [si+AIL_SB_LEN+2]
        mov     word ptr cs:L2345E[di], ax
        mov     word ptr cs:L23466[di], AIL_DAC_STOPPED
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Register_Sound_Buffer ENDP

; Stack slots of DIGPAK_Sound_Buffer_Status (far call: [bp+2] return offset, [bp+4] return segment; the
; driver handle at [bp+6] is not used)
status_buffer   EQU     <word ptr [bp+8]>       ; sound buffer, 0 or 1

; int far DIGPAK_Sound_Buffer_Status(int driver, int status_buffer)
;
; AIL_SOUND_BUFFER_STATUS for the DIGPAK driver: AX = the status (AIL_DAC_*) of sound buffer
; status_buffer ([bp+8]).
;
; Changes AX and BX; saves DS, SI and DI.
_DIGPAK_Sound_Buffer_Status PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     bx, status_buffer
        shl     bx, 1
        mov     ax, word ptr cs:L23466[bx]
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Sound_Buffer_Status ENDP

; Stack slots of DIGPAK_Play_VOC_File (far call: [bp+2] return offset, [bp+4] return segment; the
; driver handle at [bp+6] is not used)
pvoc_file       EQU     <dword ptr [bp+8]>      ; far address of the VOC file
pvoc_marker     EQU     <word ptr [bp+0Ch]>     ; marker to start after, -1 for the start
pvoc_ptr        EQU     <dword ptr [bp-4]>      ; copy of pvoc_file
pvoc_ptr_off    EQU     <word ptr [bp-4]>       ; ... its offset
pvoc_ptr_seg    EQU     <word ptr [bp-2]>       ; ... and segment

; void far DIGPAK_Play_VOC_File(int driver, void far *pvoc_file, int pvoc_marker)
;
; AIL_PLAY_VOC_FILE for the DIGPAK driver: stops the sound and makes the VOC file at pvoc_file
; ([bp+8]) the one to play (DIGPAK_Start_Digital_Playback starts it), from its first block or, for a marker
; ([bp+0Ch]) other than -1, from the block after that marker.
;
; Returns nothing; the playback status L2346C is AIL_DAC_STOPPED, ready, or AIL_DAC_DONE if
; the file has no such marker. Changes AX, BX, CX, DX and ES, and what the driver changes;
; saves DS, SI and DI.
_DIGPAK_Play_VOC_File PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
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
        les     di, pvoc_file
        mov     pvoc_ptr_off, di
        mov     pvoc_ptr_seg, es
        mov     word ptr cs:L2346C, AIL_DAC_DONE

        ; The first block, at the offset the header gives, normalized
        lds     si, pvoc_ptr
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
        cmp     pvoc_marker, -1
        je      short L23D40
L23D28:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short L23D47
        call    _Get_VOC_Marker_Number
        mov     si, ax
        call    _Next_VOC_Block
        cmp     si, pvoc_marker
        jne     short L23D28

        ; Ready to play
L23D40:
        mov     word ptr cs:L2346C, AIL_DAC_STOPPED
L23D47:
        pop     di
        pop     si
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_DIGPAK_Play_VOC_File ENDP

; Stack slots of DIGPAK_Format_VOC_File (far call: [bp+2] return offset, [bp+4] return segment; the
; driver handle at [bp+6] is not used)
fvoc_file       EQU     <dword ptr [bp+8]>      ; far address of the VOC file
fvoc_marker     EQU     <word ptr [bp+0Ch]>     ; marker to start after, -1 for the start
fvoc_ptr        EQU     <dword ptr [bp-4]>      ; copy of fvoc_file
fvoc_ptr_off    EQU     <word ptr [bp-4]>       ; ... its offset
fvoc_ptr_seg    EQU     <word ptr [bp-2]>       ; ... and segment
fvoc_pack       EQU     <byte ptr [bp-6]>       ; packing of the last sound block, 0FFh before one
fvoc_rate       EQU     <word ptr [bp-8]>       ; its sample rate, Hz

; void far DIGPAK_Format_VOC_File(int driver, void far *fvoc_file, int fvoc_marker)
;
; AIL_FORMAT_VOC_FILE for the DIGPAK driver: converts in place (DIGPAK_Massage_Samples) the
; samples of every sound and continuation block of the VOC file at fvoc_file ([bp+8]), from
; its start or, for a marker ([bp+0Ch]) other than -1, from the block after that marker, to
; the file's end. Only 8-bit samples (packing 0) are converted; continuation blocks take the
; packing and rate of the sound block before them.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Format_VOC_File PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 8
        push    ds
        push    si
        push    di
        mov     fvoc_pack, 0FFh

        ; The first block, at the offset the header gives, normalized
        les     di, fvoc_file
        mov     fvoc_ptr_off, di
        mov     fvoc_ptr_seg, es
        lds     si, fvoc_ptr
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
        cmp     fvoc_marker, -1
        je      short L23DCB
L23DB3:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short L23E35
        call    _Get_VOC_Marker_Number
        mov     si, ax
        call    _Next_VOC_Block
        cmp     si, fvoc_marker
        jne     short L23DB3

        ; Each block to the end of the file
L23DCB:
        call    _Get_VOC_Block_Type
        cmp     ax, VOC_END
        je      short L23E35
        cmp     ax, VOC_SOUND
        jne     short L23E06

        ; Sound: its rate and packing, and its samples after them
        lds     si, dword ptr cs:L23470
        push    word ptr [si+VOC_BLOCK_BODY]
        call    _VOC_Time_Constant_To_Rate
        add     sp, 2
        mov     fvoc_rate, ax
        mov     al, byte ptr [si+VOC_SOUND_PACK]
        and     al, 0Fh
        mov     fvoc_pack, al
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dx, word ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0
        sub     ax, 2
        sbb     dx, 0
        add     si, VOC_SOUND_DATA
        jmp     short L23E1B

        ; Continuation: its body is all samples
L23E06:
        cmp     ax, VOC_CONTINUE
        jne     short L23E2F
        lds     si, dword ptr cs:L23470
        mov     ax, word ptr [si+VOC_BLOCK_LEN]
        mov     dx, word ptr [si+VOC_BLOCK_LEN+2]
        mov     dh, 0
        add     si, VOC_BLOCK_BODY

        ; Convert 8-bit samples
L23E1B:
        cmp     fvoc_pack, 0
        jne     short L23E2F
        push    dx
        push    ax
        push    ds
        push    si
        push    fvoc_rate
        call    _DIGPAK_Massage_Samples
        add     sp, 0Ah

        ; Next block
L23E2F:
        call    _Next_VOC_Block
        jmp     short L23DCB
L23E35:
        pop     di
        pop     si
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_DIGPAK_Format_VOC_File ENDP

; Stack slots of DIGPAK_Format_Sound_Buffer (far call: [bp+2] return offset, [bp+4] return segment; the
; driver handle at [bp+6] is not used)
fsb_buffer      EQU     <dword ptr [bp+8]>      ; far address of the sound buffer (AIL_SB_*)
fsb_len_lo      EQU     <word ptr [bp-4]>       ; its length, low word
fsb_len_hi      EQU     <word ptr [bp-2]>       ; ... high word

; void far DIGPAK_Format_Sound_Buffer(int driver, void far *fsb_buffer)
;
; AIL_FORMAT_SOUND_BUFFER for the DIGPAK driver: converts the samples of the sound buffer at
; fsb_buffer ([bp+8]) in place, at its rate (DIGPAK_Massage_Samples).
;
; LATENT BUG: it takes 4 bytes off the stack after VOC_Time_Constant_To_Rate for the 2 it pushed,
; so the DIGPAK_Massage_Samples call's arguments overwrite the saved DI, and it returns with DI =
; the caller's SI, SI = the caller's DS, and DS = the length's low word; the game never calls it.
;
; Returns nothing. Changes AX, BX, CX, DX, SI, DI and DS, and what the driver changes.
_DIGPAK_Format_Sound_Buffer PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    ds
        push    si
        push    di

        ; The buffer's length, and its rate in Hz
        lds     si, fsb_buffer
        mov     ax, word ptr [si+AIL_SB_LEN]
        mov     dx, word ptr [si+AIL_SB_LEN+2]
        mov     fsb_len_lo, ax
        mov     fsb_len_hi, dx
        push    word ptr [si+AIL_SB_RATE]
        call    _VOC_Time_Constant_To_Rate
        add     sp, 4                   ; 4 for the 2 pushed: the bug in the header

        ; Convert its samples
        push    fsb_len_hi
        push    fsb_len_lo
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

; void far DIGPAK_Start_Digital_Playback(int driver)
;
; AIL_START_DIGITAL_PLAYBACK for the DIGPAK driver. In buffer mode, unless a buffer is
; playing, starts the buffer that waits (Find_Waiting_Sound_Buffer, Play_Sound_Buffer), if
; any; in VOC file mode, if the file is ready (AIL_DAC_STOPPED), starts playing it
; (Play_VOC_Blocks). The argument is not used.
;
; Returns nothing. Changes AX, BX, CX, DX and ES, and what the driver changes; saves DS, SI
; and DI.
_DIGPAK_Start_Digital_Playback PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di

        ; Buffer mode: if none plays, play the one that waits
        cmp     word ptr cs:L2346A, 0
        je      short L23EA9
        cmp     word ptr cs:L2346C, AIL_DAC_PLAYING
        je      short L23EBC
        call    _Find_Waiting_Sound_Buffer
        cmp     ax, 0FFFFh
        je      short L23EBC
        mov     word ptr cs:L2346C, AIL_DAC_PLAYING
        push    ax
        call    _Play_Sound_Buffer
        add     sp, 2
        jmp     short L23EBC

        ; VOC file mode: play the file if it is ready
L23EA9:
        cmp     word ptr cs:L2346C, AIL_DAC_STOPPED
        jne     short L23EBC
        mov     word ptr cs:L2346C, AIL_DAC_PLAYING
        call    _Play_VOC_Blocks
L23EBC:
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_Start_Digital_Playback ENDP

; void far DIGPAK_Stop_Digital_Playback(int driver)
;
; AIL_STOP_DIGITAL_PLAYBACK for the DIGPAK driver: stops the sound playing with no callback
; at its end, marks both sound buffers done and gives INT_TIMER back to the runtime
; (Take_Timer_From_DIGPAK). The argument is not used.
;
; Returns nothing. Changes AX, BX, DX and ES, and what the driver changes; saves DS, SI and
; DI.
_DIGPAK_Stop_Digital_Playback PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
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

; int far DIGPAK_VOC_Playback_Status(int driver)
;
; AIL_VOC_PLAYBACK_STATUS for the DIGPAK driver: AX = the VOC file's playback status L2346C
; (AIL_DAC_*). The argument is not used.
;
; Changes AX; saves DS, SI and DI.
_DIGPAK_VOC_Playback_Status PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        push    di
        mov     ax, word ptr cs:L2346C
        pop     di
        pop     si
        pop     ds
        pop     bp
        ret
_DIGPAK_VOC_Playback_Status ENDP

AIL_TEXT ENDS
        END
