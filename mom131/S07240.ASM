; Segment at file offset 0x7240, written in assembly (ASSEMBLY.md: TASM segments).

        EXTRN   _FUN_182B0:FAR
        EXTRN   _FUN_1856B:FAR
        EXTRN   _FUN_18873:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _g_71E0, _g_71E2, _g_71E4
_g_71E0 dw      0
_g_71E2 dw      0
_g_71E4 dw      1
_DATA   ENDS

S07240_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S07240_TEXT, DS:DGROUP
        PUBLIC  _FUN_07246, _FUN_0725C, _FUN_0726C, _FUN_072A2, _FUN_07303

_FUN_07246 PROC FAR
        push    es
        mov     ax, 0
        mov     es, ax
        mov     ax, word ptr es:[46Ch]
        mov     word ptr _g_71E0, ax
        mov     ax, word ptr es:[46Eh]
        mov     word ptr _g_71E2, ax
        pop     es
        ret
_FUN_07246 ENDP

_FUN_0725C PROC FAR
        push    es
        mov     ax, 0
        mov     es, ax
        mov     ax, word ptr es:[46Ch]
        sub     ax, word ptr _g_71E0
        pop     es
        ret
_FUN_0725C ENDP

_FUN_0726C PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        jmp     short L07281
        db      90h
L07279:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L07281:
        mov     ax, 0
        mov     es, ax
        mov     ax, word ptr es:[46Ch]
        sub     ax, word ptr _g_71E0
        js      L07279
        cmp     ax, 4
        jns     L07279
        sub     ax, word ptr [bp+6]
        js      L07281
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0726C ENDP

_FUN_072A2 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        cmp     word ptr _g_71E4, 0
        jne     L072B0
L072AD:
        pop     es
        pop     bp
        ret
L072B0:
        call    _FUN_1856B
        cmp     ax, 0
        je      L072BD
        pop     es
        pop     bp
        ret
L072BD:
        call    _FUN_182B0
        cmp     ax, 0
        jne     L072D1
        call    _FUN_18873
        cmp     ax, 0
        je      L072D4
L072D1:
        pop     es
        pop     bp
        ret
L072D4:
        mov     ax, 0
        mov     es, bx
        mov     ax, word ptr es:[46Ch]
        mov     dx, word ptr es:[46Eh]
        sub     ax, word ptr _g_71E0
        sbb     dx, word ptr _g_71E2
        js      L072AD
        cmp     dx, 0
        jne     L072AD
        cmp     ax, 0
        js      L072AD
        cmp     ax, 190h
        jns     L072AD
        sub     ax, word ptr [bp+6]
        js      L072B0
        pop     es
        pop     bp
        ret
_FUN_072A2 ENDP

_FUN_07303 PROC FAR
        push    es
        mov     dx, 3DAh
L07307:
        in      al, dx
        and     al, 8
        jne     L07307
L0730C:
        in      al, dx
        and     al, 8
        je      L0730C
        pop     es
        ret
_FUN_07303 ENDP

S07240_TEXT ENDS
        END
