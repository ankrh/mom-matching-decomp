; Segment at file offset 0x7900, written in assembly (ASSEMBLY.md: TASM segments).
; Leaving the game for DOS: back to text mode, a message on the console, the program's end;
; DOS's free memory for the memory report; and two empty start-up and shut-down hooks.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S07900_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S07900_TEXT, DS:DGROUP
        PUBLIC  _FUN_07902, _FUN_07908, _FUN_07935, _FUN_0795E, _FUN_0797C
        PUBLIC  _FUN_07985

; Stack slot of FUN_07908 and FUN_07935, after their push bp; mov bp, sp
message EQU     <word ptr [bp+6]>       ; near pointer (DS) to the NUL-terminated text

; void far FUN_07902(void)
;
; Puts the screen back in 80x25 colour text mode for DOS, clearing it, before the game prints
; its last message and exits.
;
; Takes no arguments, returns nothing. Changes AX (and whatever the video BIOS changes).
_FUN_07902 PROC FAR
        ; BIOS: set mode 3, the text mode DOS runs in
        mov     ax, VIDEO_SET_MODE SHL 8 OR VIDEO_MODE_TEXT
        int     INT_VIDEO
        ret
_FUN_07902 ENDP

; void far FUN_07908(char *message)
;
; Prints a message on the DOS console, followed by two blank-line breaks, and ends the program:
; the game's last word, after FUN_07902 has restored text mode.
;
; message, at [bp+6]: a near pointer (DS) to NUL-terminated text. The routine writes CR LF CR LF
; and '$' over the NUL and the four bytes after it, so the text must have five bytes of room
; from its NUL on (FUN_077AD passes a string literal and writes past its end into the data that
; follows). Uses DS:SI with the direction flag clear.
;
; Does not return. The program's return code is what DOS leaves in AL after printing, '$'
; (24h). Changes AX, DX and SI on the way.
_FUN_07908 PROC FAR
        push    bp
        mov     bp, sp

        ; Find the NUL ending the text; SI ends one past it
        mov     si, message
L0790E:
        lodsb
        cmp     al, 0
        jne     L0790E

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
_FUN_07908 ENDP

; void far FUN_07935(char *message)
;
; Prints a message on the DOS console followed by CR LF CR LF, as FUN_07908 does, but returns
; instead of ending the program. No routine of the game calls it.
;
; message, at [bp+6]: a near pointer (DS) to NUL-terminated text, which must have five bytes of
; room from its NUL on: the routine writes CR LF CR LF '$' there and leaves them. Uses DS:SI
; with the direction flag clear.
;
; Returns nothing useful (AL = '$' from DOS). Changes AX, DX and SI; SI is not saved, although
; Borland C expects it kept for a register variable.
_FUN_07935 PROC FAR
        push    bp
        mov     bp, sp

        ; Find the NUL ending the text; SI ends one past it
        mov     si, message
L0793B:
        lodsb
        cmp     al, 0
        jne     L0793B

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
_FUN_07935 ENDP

; unsigned far FUN_0795E(void)
;
; Returns the size of DOS's largest free memory block in KB: the "Memory Free" of the memory
; report (FUN_07552), and the low-water mark FUN_07795 keeps in worst_free_kb.
;
; Takes no arguments. Returns the KB in AX. Changes BX and the flags; saves ES, DS, SI and DI,
; which it does not touch.
_FUN_0795E PROC FAR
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
_FUN_0795E ENDP

; void far FUN_0797C(void)
;
; An empty hook, called first when the graphics start up (FUN_0B091, FUN_0B12E): it saves and
; restores ES, DS, SI and DI and does nothing between. Not hardware or DOS code as it stands.
;
; Takes no arguments, returns nothing, changes no register.
_FUN_0797C PROC FAR
        push    es
        push    ds
        push    si
        push    di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_FUN_0797C ENDP

; void far FUN_07985(void)
;
; An empty hook, called on the way out of the game just before FUN_07902 restores text mode
; (FUN_07689, FUN_076B5, FUN_077AD): it saves and restores ES, DS, SI and DI and does nothing
; between. Not hardware or DOS code as it stands.
;
; Takes no arguments, returns nothing, changes no register.
_FUN_07985 PROC FAR
        push    es
        push    ds
        push    si
        push    di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_FUN_07985 ENDP

S07900_TEXT ENDS
        END
