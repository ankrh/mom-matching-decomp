; Segment at file offset 0x7900, written in assembly (ASSEMBLY.md: files written in assembly).
; Leaving the game for DOS: back to text mode, a message on the console, the program's end;
; DOS's free memory for the memory report; and two empty start-up and shut-down hooks.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

DOSEXIT_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:DOSEXIT_TEXT, DS:DGROUP
        PUBLIC  _Set_Text_Mode, _Exit_With_Message, _Unused_Print_Message, _Dos_Free_KB, _Startup_Hook
        PUBLIC  _Shutdown_Hook

; void far Set_Text_Mode(void)
;
; Puts the screen back in 80x25 colour text mode for DOS, clearing it, before the game prints
; its last message and exits.
;
; Takes no arguments, returns nothing. Changes AX (and whatever the video BIOS changes).
_Set_Text_Mode PROC FAR
        ; BIOS: set mode 3, the text mode DOS runs in
        mov     ax, VIDEO_SET_MODE SHL 8 OR VIDEO_MODE_TEXT
        int     INT_VIDEO
        ret
_Set_Text_Mode ENDP

; void far Exit_With_Message(char *message)
;
; Prints a message on the DOS console, followed by two blank-line breaks, and ends the program:
; the game's last word, after Set_Text_Mode has restored text mode.
;
; message, at [bp+6]: a near pointer (DS) to NUL-terminated text. The routine writes CR LF CR LF
; and '$' over the NUL and the four bytes after it, so the text must have five bytes of room
; from its NUL on (Unused_Quit_With_Text_Screen passes a string literal and writes past its end
; into the data that follows). Uses DS:SI with the direction flag clear.
;
; Does not return. The program's return code is what DOS leaves in AL after printing, '$'
; (24h). Changes AX, DX and SI on the way.
_Exit_With_Message PROC FAR
        ARG     message:WORD
        push    bp
        mov     bp, sp

        ; Find the NUL ending the text; SI ends one past it
        mov     si, message
exit_find_nul:
        lodsb
        cmp     al, 0
        jne     exit_find_nul

        ; Replace the NUL with CR LF CR LF and DOS's '$' terminator
        dec     si
        mov     byte ptr [si], ASCII_CR
        inc     si
        mov     byte ptr [si], ASCII_LF
        inc     si
        mov     byte ptr [si], ASCII_CR
        inc     si
        mov     byte ptr [si], ASCII_LF
        inc     si
        mov     byte ptr [si], DOS_STRING_END
        inc     si

        ; DOS: print the text up to the '$'
        mov     dx, message
        mov     ah, DOS_PRINT_STRING
        int     INT_DOS

        ; DOS: end the program, AL still holding the '$' the print left there
        mov     ah, DOS_EXIT
        int     INT_DOS

        ; Never reached
        pop     bp
        ret
_Exit_With_Message ENDP

; void far Unused_Print_Message(char *message)
;
; Prints a message on the DOS console followed by CR LF CR LF, as Exit_With_Message does, but
; returns instead of ending the program. No routine of the game calls it.
;
; message, at [bp+6]: a near pointer (DS) to NUL-terminated text, which must have five bytes of
; room from its NUL on: the routine writes CR LF CR LF '$' there and leaves them. Uses DS:SI
; with the direction flag clear.
;
; Returns nothing useful (AL = '$' from DOS). Changes AX, DX and SI; SI is not saved, although
; Borland C expects it kept for a register variable.
_Unused_Print_Message PROC FAR
        ARG     message:WORD
        push    bp
        mov     bp, sp

        ; Find the NUL ending the text; SI ends one past it
        mov     si, message             ; LATENT BUG: a C caller keeping a register variable in SI would
                                        ; find it changed to just past the printed message. SI walks the
                                        ; text and is never saved and restored, as Borland C expects;
                                        ; nothing calls Unused_Print_Message.
print_find_nul:
        lodsb
        cmp     al, 0
        jne     print_find_nul

        ; Replace the NUL with CR LF CR LF and DOS's '$' terminator
        dec     si
        mov     byte ptr [si], ASCII_CR
        inc     si
        mov     byte ptr [si], ASCII_LF
        inc     si
        mov     byte ptr [si], ASCII_CR
        inc     si
        mov     byte ptr [si], ASCII_LF
        inc     si
        mov     byte ptr [si], DOS_STRING_END
        inc     si

        ; DOS: print the text up to the '$'
        mov     dx, message
        mov     ah, DOS_PRINT_STRING
        int     INT_DOS

        pop     bp
        ret
_Unused_Print_Message ENDP

; unsigned far Dos_Free_KB(void)
;
; Returns the size of DOS's largest free memory block in KB: the "Memory Free" of the memory
; report (Quit_With_Memory_Report), and the low-water mark Update_Worst_Free keeps in
; worst_free_kb.
;
; Takes no arguments. Returns the KB in AX. Changes BX and the flags; saves ES, DS, SI and DI,
; which it does not touch.
_Dos_Free_KB PROC FAR
        ; Save the registers C expects kept, as the file's routines all do
        push    es
        push    ds
        push    si
        push    di

        ; DOS: ask for FFFFh paragraphs (1 MB), which always fails and leaves
        ; the largest block DOS could give, in paragraphs, in BX
        mov     ah, DOS_ALLOCATE
        mov     bx, 0FFFFh
        int     INT_DOS

        ; Paragraphs (16 bytes) to KB: divide by 64
        mov     ax, bx
        shr     ax, 1
        shr     ax, 1
        shr     ax, 1
        shr     ax, 1
        shr     ax, 1
        shr     ax, 1

        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Dos_Free_KB ENDP

; void far Startup_Hook(void)
;
; An empty start-up hook, called first when the graphics start up
; (Init_Graphics_Sound_And_Input, Unused_Init_Sound_And_Input), that does nothing.
;
; Takes no arguments, returns nothing, changes no register: it saves ES, DS, SI and DI and
; restores them with nothing between.
_Startup_Hook PROC FAR
        ; Save the registers C expects kept, ready for start-up code that was never written
        push    es
        push    ds
        push    si
        push    di

        ; (no start-up work here)

        ; Restore them and return
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Startup_Hook ENDP

; void far Shutdown_Hook(void)
;
; An empty shut-down hook, called on the way out of the game just before Set_Text_Mode restores
; text mode (Quit_With_Message, Unused_Quit_With_Number, Unused_Quit_With_Text_Screen), that
; does nothing.
;
; Takes no arguments, returns nothing, changes no register: it saves ES, DS, SI and DI and
; restores them with nothing between.
_Shutdown_Hook PROC FAR
        ; Save the registers C expects kept, ready for shut-down code that was never written
        push    es
        push    ds
        push    si
        push    di

        ; (no shut-down work here)

        ; Restore them and return
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Shutdown_Hook ENDP

DOSEXIT_TEXT ENDS
        END
