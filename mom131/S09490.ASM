; Segment at file offset 0x9490, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_760C:WORD
        EXTRN   _g_760E:WORD
        EXTRN   _g_7617:WORD
_DATA   ENDS

S09490_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S09490_TEXT, DS:DGROUP
        PUBLIC  _FUN_0949C, _FUN_094F4, _FUN_09510, _FUN_0952C, _FUN_09550
        PUBLIC  _FUN_0958C, _FUN_095C2, _FUN_095DC, _FUN_0965B, _FUN_096DA
        PUBLIC  _FUN_096E5, _FUN_09720

L0949A LABEL BYTE
        db      0, 0
_FUN_0949C PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     dx, offset DGROUP:_g_760E
        mov     ax, 3D00h
        int     21h
        jb      L094EC
        mov     bx, ax
        mov     ax, 4400h
        int     21h
        jb      L094EC
        and     dx, 80h
        je      L094EC
        mov     ax, 4407h
        int     21h
        jb      L094EC
        or      al, al
        je      L094EC
        mov     ah, 3Eh
        int     21h
        jb      L094EC
        mov     ah, 46h
        int     67h
        cmp     ah, 0
        jne     L094EC
        cmp     al, 40h
        js      L094EC
        mov     ah, 41h
        int     67h
        cmp     ah, 0
        jne     L094EC
        mov     word ptr _g_760C, bx
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
L094EC:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_0949C ENDP

_FUN_094F4 PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     ah, 4Bh
        int     67h
        cmp     ah, 0
        jne     L09508
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L09508:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_FUN_094F4 ENDP

_FUN_09510 PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     ah, 42h
        int     67h
        cmp     ah, 0
        jne     L09524
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L09524:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_FUN_09510 ENDP

_FUN_0952C PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     ah, 4Ch
        mov     dx, word ptr [bp+6]
        int     67h
        cmp     ah, 0
        jne     L09547
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L09547:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_0952C ENDP

_FUN_09550 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        mov     ah, 43h
        mov     bx, word ptr [bp+6]
        int     67h
        cmp     ah, 0
        jne     L09581
        mov     word ptr [bp-2], dx
        mov     ax, 5301h
        mov     si, word ptr [bp+8]
        int     67h
        cmp     ah, 0
        jne     L09581
        mov     ax, word ptr [bp-2]
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L09581:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_09550 ENDP

_FUN_0958C PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     ax, 5300h
        mov     dx, word ptr [bp+8]
        mov     di, word ptr [bp+6]
        mov     bx, ds
        mov     es, bx
        int     67h
        cmp     ah, 0
        jne     L095B9
        mov     di, word ptr [bp+6]
        add     di, 8
        mov     al, 0
        stosb
        mov     ax, 0FFFFh
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L095B9:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_0958C ENDP

_FUN_095C2 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        cmp     word ptr [bp+6], 0
        je      L095D6
        mov     ah, 45h
        mov     dx, word ptr [bp+6]
        int     67h
L095D6:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_095C2 ENDP

_FUN_095DC PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        cmp     word ptr [bp+8], 0
        jne     L095F1
        mov     ax, ds
        mov     word ptr [bp+8], ax
L095F1:
        mov     ax, word ptr [bp+0Ah]
        mov     dx, word ptr [bp+0Ch]
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        mov     bx, dx
        mov     word ptr cs:L0949A, bx
        shr     ax, 1
        shr     ax, 1
        mov     si, ax
        mov     ax, 4400h
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, 4401h
        mov     bx, word ptr cs:L0949A
        inc     bx
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, 4402h
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, 4403h
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        inc     bx
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, word ptr [bp+8]
        mov     es, ax
        mov     di, word ptr [bp+6]
        mov     cx, word ptr [bp+0Eh]
        mov     ax, word ptr _g_760C
        mov     ds, ax
        rep movsb
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_095DC ENDP

_FUN_0965B PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        cmp     word ptr [bp+8], 0
        jne     L09670
        mov     ax, ds
        mov     word ptr [bp+8], ax
L09670:
        mov     ax, word ptr [bp+0Ah]
        mov     dx, word ptr [bp+0Ch]
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        mov     bx, dx
        mov     word ptr cs:L0949A, bx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        mov     ax, 4400h
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, 4401h
        mov     bx, word ptr cs:L0949A
        inc     bx
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, 4402h
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, 4403h
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        inc     bx
        mov     dx, word ptr [bp+10h]
        int     67h
        mov     ax, word ptr _g_760C
        mov     es, ax
        mov     cx, word ptr [bp+0Eh]
        mov     si, word ptr [bp+6]
        mov     ax, word ptr [bp+8]
        mov     ds, ax
        rep movsb
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0965B ENDP

_FUN_096DA PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_760C
        pop     ds
        ret
_FUN_096DA ENDP

_FUN_096E5 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        mov     ax, 4400h
        mov     dx, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        int     67h
        mov     ax, 4401h
        mov     bx, word ptr [bp+8]
        inc     bx
        mov     dx, word ptr [bp+6]
        int     67h
        mov     ax, 4402h
        mov     bx, word ptr [bp+8]
        inc     bx
        inc     bx
        mov     dx, word ptr [bp+6]
        int     67h
        mov     ax, 4403h
        mov     bx, word ptr [bp+8]
        inc     bx
        inc     bx
        inc     bx
        mov     dx, word ptr [bp+6]
        int     67h
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_096E5 ENDP

_FUN_09720 PROC FAR
        push    bp
        mov     bp, sp
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    ds
        mov     bx, word ptr [bp+6]
        mov     dx, word ptr [bp+8]
        mov     ax, DGROUP
        mov     ds, ax
        mov     word ptr _g_7617, bx
        inc     bx
        mov     word ptr _g_7617+4, bx
        inc     bx
        mov     word ptr _g_7617+8, bx
        inc     bx
        mov     word ptr _g_7617+12, bx
        inc     bx
        mov     cx, 4
        mov     si, offset DGROUP:_g_7617
        mov     ax, 5000h
        int     67h
        pop     ds
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        pop     bp
        ret
_FUN_09720 ENDP

S09490_TEXT ENDS
        END
