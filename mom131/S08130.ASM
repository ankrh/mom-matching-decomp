; Segment at file offset 0x8130, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S08130_TEXT SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:S08130_TEXT, DS:DGROUP
        PUBLIC  _FUN_08136, _FUN_08156, _FUN_0816A, _FUN_08193, _FUN_081BC
        PUBLIC  _FUN_081E9, _FUN_08211

        db      0
_FUN_08136 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 3D00h
        mov     dx, word ptr [bp+6]
        int     21h
        jb      L0814D
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L0814D:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08136 ENDP

_FUN_08156 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ah, 3Eh
        mov     bx, word ptr [bp+6]
        int     21h
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08156 ENDP

_FUN_0816A PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 4200h
        mov     bx, word ptr [bp+0Ah]
        mov     cx, word ptr [bp+8]
        mov     dx, word ptr [bp+6]
        int     21h
        jb      L0818A
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L0818A:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0816A ENDP

_FUN_08193 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 4202h
        mov     bx, word ptr [bp+6]
        mov     cx, 0
        mov     dx, 0
        int     21h
        jb      L081B0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L081B0:
        mov     ax, 0
        mov     dx, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08193 ENDP

_FUN_081BC PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ah, 3Fh
        mov     bx, word ptr [bp+0Ah]
        mov     cx, word ptr [bp+8]
        mov     dx, word ptr [bp+6]
        mov     ds, dx
        mov     dx, 0
        int     21h
        jb      L081E0
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L081E0:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_081BC ENDP

_FUN_081E9 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ah, 3Fh
        mov     bx, word ptr [bp+0Ah]
        mov     cx, word ptr [bp+8]
        mov     dx, word ptr [bp+6]
        int     21h
        jb      L08208
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L08208:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_081E9 ENDP

_FUN_08211 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        cmp     word ptr [bp+8], 0
        jne     L08223
        mov     ax, ds
        mov     word ptr [bp+8], ax
L08223:
        cmp     word ptr [bp+0Ch], 0
        jne     L0822E
        mov     ax, ds
        mov     word ptr [bp+0Ch], ax
L0822E:
        mov     ax, word ptr [bp+8]
        mov     es, ax
        mov     si, word ptr [bp+0Ah]
        mov     di, word ptr [bp+6]
        mov     ax, word ptr [bp+0Ch]
        mov     ds, ax
L0823E:
        lodsb
        stosb
        cmp     al, 0
        jne     L0823E
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08211 ENDP

S08130_TEXT ENDS
        END
