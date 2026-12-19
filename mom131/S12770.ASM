; Segment at file offset 0x12770, written in assembly (ASSEMBLY.md: TASM segments).

        EXTRN   _FUN_07303:FAR
        EXTRN   _FUN_18240:FAR
        EXTRN   _FUN_1829A:FAR
        EXTRN   _FUN_1852C:FAR
        EXTRN   _FUN_18544:FAR
        EXTRN   _FUN_187EA:FAR
        EXTRN   _FUN_187F5:FAR
        EXTRN   _FUN_18800:FAR
        EXTRN   _FUN_18906:FAR
        EXTRN   _FUN_18B89:FAR
        EXTRN   _FUN_18C19:FAR
        EXTRN   _FUN_18D32:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EC:WORD
        EXTRN   _g_76EE:WORD
_DATA   ENDS

S12770_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S12770_TEXT, DS:DGROUP
        PUBLIC  _FUN_12778, _FUN_1278A, _FUN_127A0, _FUN_127AF, _FUN_127E3
        PUBLIC  _FUN_12805, _FUN_128CB, _FUN_1291A, _FUN_1295D, _FUN_129A0
        PUBLIC  _FUN_129E3, _FUN_12A26

_FUN_12778 PROC FAR
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr _g_76EC, ax
        ret
_FUN_12778 ENDP

_FUN_1278A PROC FAR
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr _g_76EC, ax
        ret
_FUN_1278A ENDP

_FUN_127A0 PROC FAR
        mov     ax, word ptr _g_76EC
        cmp     ax, 0A000h
        je      L127AC
        mov     ax, 1
        ret
L127AC:
        sub     ax, ax
        ret
_FUN_127A0 ENDP

_FUN_127AF PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     word ptr _g_76EE, ax
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        mov     bx, ax
        mov     dx, 3D4h
        mov     al, 0Ch
        out     dx, al
        inc     dx
        mov     al, bl
        out     dx, al
        call    _FUN_07303
        call    _FUN_1278A
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_FUN_127AF ENDP

_FUN_127E3 PROC FAR
        push    ds
        push    es
        push    si
        push    di
        call    _FUN_1829A
        cmp     ax, 0
        je      L127FB
        call    far ptr _FUN_12805
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
L127FB:
        call    far ptr _FUN_128CB
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_FUN_127E3 ENDP

_FUN_12805 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        push    ds
        push    es
        push    si
        push    di
        mov     ax, ds
        mov     word ptr [bp-0Ah], ax
        call    _FUN_1852C
        call    _FUN_187EA
        mov     word ptr [bp-4], ax
        call    _FUN_187F5
        mov     word ptr [bp-6], ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     word ptr [bp-2], ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     es, bx
        sub     si, si
        sub     di, di
L1284B:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 0Fh
        out     dx, al
        mov     ax, 8
        mov     dx, 3CEh
        out     dx, al
        inc     dx
        mov     al, 0
        out     dx, al
        mov     cx, 0FA0h
        rep movsb
        mov     al, 0FFh
        out     dx, al
        mov     ax, word ptr [bp-0Ah]
        mov     ds, ax
        call    _FUN_18C19
        call    _FUN_187F5
        push    ax
        call    _FUN_187EA
        cmp     ax, word ptr [bp-4]
        jne     L12889
        pop     bx
        cmp     bx, word ptr [bp-6]
        je      L128AB
        push    bx
L12889:
        push    ax
        call    _FUN_18240
        call    _FUN_18B89
        call    _FUN_18906
        call    _FUN_18240
        call    _FUN_18D32
        call    _FUN_18800
        add     sp, 4
L128AB:
        mov     ds, word ptr [bp-2]
        cmp     si, 3E80h
        jb      L1284B
        mov     ax, word ptr [bp-0Ah]
        mov     ds, ax
        call    _FUN_18C19
        call    _FUN_18544
        pop     di
        pop     si
        pop     es
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_FUN_12805 ENDP

_FUN_128CB PROC FAR
        push    ds
        push    es
        push    si
        push    di
        call    _FUN_1852C
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     es, bx
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 0Fh
        out     dx, al
        sub     si, si
        sub     di, di
        mov     ax, 8
        mov     dx, 3CEh
        out     dx, al
        inc     dx
        xor     al, al
        out     dx, al
        mov     cx, 3E80h
        rep movsb
        mov     al, 0FFh
        out     dx, al
        call    _FUN_18544
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_FUN_128CB ENDP

_FUN_1291A PROC FAR
        push    ds
        push    es
        push    si
        push    di
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     bx, 0A800h
        mov     es, bx
        sub     si, si
        sub     di, di
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 0Fh
        out     dx, al
        mov     ax, 8
        mov     dx, 3CEh
        out     dx, al
        inc     dx
        xor     al, al
        out     dx, al
        mov     cx, 3E80h
        rep movsb
        mov     al, 0FFh
        out     dx, al
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_FUN_1291A ENDP

_FUN_1295D PROC FAR
        push    ds
        push    es
        push    si
        push    di
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     es, ax
        mov     ax, 0A800h
        mov     ds, ax
        sub     si, si
        sub     di, di
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 0Fh
        out     dx, al
        mov     ax, 8
        mov     dx, 3CEh
        out     dx, al
        inc     dx
        xor     al, al
        out     dx, al
        mov     cx, 3E80h
        rep movsb
        mov     al, 0FFh
        out     dx, al
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_FUN_1295D ENDP

_FUN_129A0 PROC FAR
        push    ds
        push    es
        push    si
        push    di
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     bx, 0AC00h
        mov     es, bx
        sub     si, si
        sub     di, di
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 0Fh
        out     dx, al
        mov     ax, 8
        mov     dx, 3CEh
        out     dx, al
        inc     dx
        xor     al, al
        out     dx, al
        mov     cx, 3E80h
        rep movsb
        mov     al, 0FFh
        out     dx, al
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_FUN_129A0 ENDP

_FUN_129E3 PROC FAR
        push    ds
        push    es
        push    si
        push    di
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     es, ax
        mov     ax, 0AC00h
        mov     ds, ax
        sub     si, si
        sub     di, di
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 0Fh
        out     dx, al
        mov     ax, 8
        mov     dx, 3CEh
        out     dx, al
        inc     dx
        xor     al, al
        out     dx, al
        mov     cx, 3E80h
        rep movsb
        mov     al, 0FFh
        out     dx, al
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_FUN_129E3 ENDP

_FUN_12A26 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    es
        push    si
        push    di
        mov     ax, word ptr _g_76EC
        mov     es, ax
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     dx, 3C5h
        mov     al, 1
        out     dx, al
        sub     si, si
        sub     di, di
        mov     cx, 1F40h
        rep movsw
        mov     al, 2
        out     dx, al
        sub     di, di
        mov     cx, 1F40h
        rep movsw
        mov     al, 4
        out     dx, al
        sub     di, di
        mov     cx, 1F40h
        rep movsw
        mov     al, 8
        out     dx, al
        sub     di, di
        mov     cx, 1F40h
        rep movsw
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     bp
        ret
_FUN_12A26 ENDP

S12770_TEXT ENDS
        END
