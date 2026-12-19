; Segment at file offset 0x7980, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S07980_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S07980_TEXT, DS:DGROUP
        PUBLIC  _FUN_0798E, _FUN_079C6, _FUN_079E5, _FUN_07A02, _FUN_07A29
        PUBLIC  _FUN_07A3D, _FUN_07A4F, _FUN_07A68, _FUN_07A7D, _FUN_07A92

_FUN_0798E PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     bx, word ptr [bp+6]
        inc     bx
        mov     ah, 48h
        int     21h
        jb      L079BD
        mov     es, ax
        mov     di, 0
        mov     ax, 12FAh
        stosw
        mov     ax, 4ECFh
        stosw
        mov     ax, word ptr [bp+6]
        inc     ax
        stosw
        mov     ax, 1
        stosw
        mov     ax, es
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L079BD:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0798E ENDP

_FUN_079C6 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     bx, word ptr [bp+6]
        mov     ah, 48h
        int     21h
        jb      L079DC
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L079DC:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_079C6 ENDP

_FUN_079E5 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        mov     bx, word ptr [bp+6]
        dec     bx
        mov     es, bx
        mov     bx, 0
        mov     word ptr es:[bx], 0
        mov     ah, 49h
        int     21h
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_079E5 ENDP

_FUN_07A02 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     si, 4
        lodsw
        cmp     ax, 12FAh
        jne     L07A22
        lodsw
        cmp     ax, 4ECFh
        jne     L07A22
        mov     ax, 0FFFFh
        pop     si
        pop     ds
        pop     bp
        ret
L07A22:
        mov     ax, 0
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A02 ENDP

_FUN_07A29 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, word ptr [bp+8]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        lodsb
        xor     ah, ah
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A29 ENDP

_FUN_07A3D PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, word ptr [bp+8]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        lodsw
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A3D ENDP

_FUN_07A4F PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, word ptr [bp+8]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        lodsw
        mov     bx, ax
        lodsw
        mov     dx, ax
        mov     ax, bx
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A4F ENDP

_FUN_07A68 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     ax, word ptr [bp+0Ah]
        stosb
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07A68 ENDP

_FUN_07A7D PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     ax, word ptr [bp+0Ah]
        stosw
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07A7D ENDP

_FUN_07A92 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     ax, word ptr [bp+0Ah]
        stosw
        mov     ax, word ptr [bp+0Ch]
        stosw
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07A92 ENDP

S07980_TEXT ENDS
        END
