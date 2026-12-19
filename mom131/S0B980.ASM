; Segment at file offset 0xB980, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S0B980_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S0B980_TEXT, DS:DGROUP
        PUBLIC  _FUN_0B988

_FUN_0B988 PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 13h
        int     10h
        mov     dx, 3C4h
        mov     al, 4
        out     dx, al
        inc     dx
        in      al, dx
        and     al, 0F7h
        or      al, 4
        out     dx, al
        mov     ax, 0A000h
        mov     es, ax
        sub     di, di
        mov     ax, di
        mov     cx, 8000h
        cld
        rep stosw
        mov     dx, 3D4h
        mov     al, 14h
        out     dx, al
        inc     dx
        in      al, dx
        and     al, 0BFh
        out     dx, al
        dec     dx
        mov     al, 17h
        out     dx, al
        inc     dx
        in      al, dx
        or      al, 40h
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_0B988 ENDP

S0B980_TEXT ENDS
        END
