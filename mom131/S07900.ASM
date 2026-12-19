; Segment at file offset 0x7900, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S07900_TEXT SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:S07900_TEXT, DS:DGROUP
        PUBLIC  _FUN_07902, _FUN_07908, _FUN_07935, _FUN_0795E, _FUN_0797C
        PUBLIC  _FUN_07985

        db      0
_FUN_07902 PROC FAR
        mov     ax, 3
        int     10h
        ret
_FUN_07902 ENDP

_FUN_07908 PROC FAR
        push    bp
        mov     bp, sp
        mov     si, word ptr [bp+6]
L0790E:
        lodsb
        cmp     al, 0
        jne     L0790E
        dec     si
        mov     byte ptr [si], 0Dh
        inc     si
        mov     byte ptr [si], 0Ah
        inc     si
        mov     byte ptr [si], 0Dh
        inc     si
        mov     byte ptr [si], 0Ah
        inc     si
        mov     byte ptr [si], 24h
        inc     si
        mov     dx, word ptr [bp+6]
        mov     ah, 9
        int     21h
        mov     ah, 4Ch
        int     21h
        pop     bp
        ret
_FUN_07908 ENDP

_FUN_07935 PROC FAR
        push    bp
        mov     bp, sp
        mov     si, word ptr [bp+6]
L0793B:
        lodsb
        cmp     al, 0
        jne     L0793B
        dec     si
        mov     byte ptr [si], 0Dh
        inc     si
        mov     byte ptr [si], 0Ah
        inc     si
        mov     byte ptr [si], 0Dh
        inc     si
        mov     byte ptr [si], 0Ah
        inc     si
        mov     byte ptr [si], 24h
        inc     si
        mov     dx, word ptr [bp+6]
        mov     ah, 9
        int     21h
        pop     bp
        ret
_FUN_07935 ENDP

_FUN_0795E PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     ah, 48h
        mov     bx, 0FFFFh
        int     21h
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
