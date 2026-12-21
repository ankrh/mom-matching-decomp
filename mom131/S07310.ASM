; Segment at file offset 0x7310, written in assembly (ASSEMBLY.md: TASM segments).

        EXTRN   _FUN_1852C:FAR
        EXTRN   _FUN_18544:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _g_71E6, _g_71E8
_g_71E6 dw      0
_g_71E8 dw      0
_DATA   ENDS

S07310_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S07310_TEXT, DS:DGROUP
        PUBLIC  _FUN_07317, _FUN_07371, _FUN_07380, _FUN_07396, _FUN_073FE
        PUBLIC  _FUN_0744C, _FUN_07483

L07314 LABEL BYTE
        db      0B0h, 0, 0CFh
_FUN_07317 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        push    si
        push    ds
        mov     al, 24h
        mov     ah, 35h
        int     21h
        mov     word ptr _g_71E6, bx
        mov     word ptr _g_71E8, es
        mov     ax, cs
        mov     ds, ax
        mov     dx, offset L07314
        mov     al, 24h
        mov     ah, 25h
        int     21h
        mov     dx, word ptr [bp+6]
        cmp     dx, 3
        js      L07347
        mov     dx, 1
        jmp     short L0734F
        db      90h
L07347:
        cmp     dx, 0
        jne     L0734F
        mov     dx, 1
L0734F:
        mov     ah, 36h
        int     21h
        push    ax
        mov     dx, word ptr _g_71E6
        mov     ds, word ptr _g_71E8
        mov     al, 24h
        mov     ah, 25h
        int     21h
        pop     ax
        cmp     ax, 0FFFFh
        je      L0736B
        mov     ax, 0
L0736B:
        pop     ds
        pop     si
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07317 ENDP

_FUN_07371 PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     ah, 19h
        int     21h
        xor     ah, ah
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_FUN_07371 ENDP

_FUN_07380 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        push    ds
        push    si
        mov     dx, word ptr [bp+6]
        mov     ah, 41h
        int     21h
        xor     ah, ah
        pop     si
        pop     ds
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07380 ENDP

_FUN_07396 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    ds
        push    si
        push    ds
        call    _FUN_1852C
        mov     ah, 2Fh
        int     21h
        add     bx, 1Ah
        mov     word ptr [bp-4], bx
        mov     bx, es
        mov     word ptr [bp-2], bx
        push    ds
        mov     ah, 4Eh
        mov     cx, 0
        mov     dx, word ptr [bp+6]
        int     21h
        pop     ds
        jb      L073E6
        mov     ax, word ptr [bp-2]
        mov     es, ax
        mov     di, word ptr [bp-4]
        mov     ax, word ptr es:[di]
        add     di, 2
        mov     dx, word ptr es:[di]
        pop     ds
        push    ax
        push    dx
        call    _FUN_18544
        pop     dx
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
L073E6:
        mov     ax, 0
        mov     dx, 0
        pop     ds
        push    ax
        push    dx
        call    _FUN_18544
        pop     dx
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_07396 ENDP

_FUN_073FE PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    ds
        push    si
        push    ds
        call    _FUN_1852C
        mov     ah, 2Fh
        int     21h
        add     bx, 16h
        mov     word ptr [bp-4], bx
        mov     bx, es
        mov     word ptr [bp-2], bx
        push    ds
        mov     ah, 4Eh
        mov     cx, 0
        mov     dx, word ptr [bp+6]
        int     21h
        pop     ds
        mov     ax, word ptr [bp-2]
        mov     es, ax
        mov     di, word ptr [bp-4]
        mov     ax, word ptr es:[di]
        add     di, 2
        mov     dx, word ptr es:[di]
        pop     ds
        push    ax
        push    dx
        call    _FUN_18544
        pop     dx
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_073FE ENDP

_FUN_0744C PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+6]
        push    ax
        mov     ah, 19h
        int     21h
        pop     dx
        push    ax
        push    dx
        mov     al, dl
        mov     ah, 0Eh
        int     21h
        mov     ah, 19h
        int     21h
        pop     bx
        pop     dx
        cmp     al, bl
        jne     L07474
        mov     bx, 0FFFFh
        jmp     short L07477
        db      90h
L07474:
        mov     bx, 0
L07477:
        push    bx
        mov     ah, 0Eh
        int     21h
        pop     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_0744C ENDP

_FUN_07483 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ah, 19h
        int     21h
        mov     si, word ptr [bp+6]
        add     al, 41h
        mov     ah, 3Ah
        mov     word ptr [si], ax
        add     si, 2
        mov     al, 5Ch
        mov     byte ptr [si], al
        add     si, 1
        mov     dx, 0
        mov     ah, 47h
        int     21h
        xor     ah, ah
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_07483 ENDP

S07310_TEXT ENDS
        END
