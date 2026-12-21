; Segment at file offset 0x16F90, written in assembly (ASSEMBLY.md: TASM segments).

        EXTRN   _FUN_09720:FAR
        EXTRN   _FUN_0BE8D:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EC:WORD
        EXTRN   _g_E7E8:WORD
        EXTRN   _g_E7FA:WORD
        PUBLIC  _g_78AE
        db      0, 0
_g_78AE db      1, 2, 4, 8
        EXTRN   _g_760C:WORD
        EXTRN   _g_E7E4:WORD
_DATA   ENDS

S16F90_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S16F90_TEXT, DS:DGROUP
        PUBLIC  _FUN_16F96, _FUN_16FDA, _FUN_17084, _FUN_171B8, _FUN_171E3
        PUBLIC  _FUN_1729F, _FUN_1735A, _FUN_173A5, _FUN_173E7, _FUN_1741E
        PUBLIC  _FUN_17494, _FUN_174DF, _FUN_17501, _FUN_175AB, _FUN_17775
        PUBLIC  _FUN_177E5, _FUN_17867, _FUN_178ED, _FUN_17977

_FUN_16F96 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        mov     cx, word ptr [bp+0Ah]
        mov     ds, ax
        mov     es, bx
        mov     si, 0
        mov     di, 0
        movsw
        movsw
        mov     ax, 0DE0Ah
        stosw
        mov     ax, cx
        stosw
        mov     ax, 0
        stosw
        mov     di, 10h
        mov     si, 0
        lodsw
        mov     bx, ax
        lodsw
        mul     bx
        mov     cx, ax
        inc     cx
        shr     cx, 1
        xor     ax, ax
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L16FD8 LABEL BYTE
        db      0, 0
_FUN_16F96 ENDP

_FUN_16FDA PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+0Ah]
        mov     es, ax
        mov     di, 10h
        mov     si, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     word ptr cs:L16FD8, ax
L16FF9:
        push    di
        lodsb
        cmp     al, 0FFh
        je      L1701F
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L17032
L17009:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        rep movsb
        cmp     dx, 1
        jns     L17009
L1701F:
        pop     di
        add     di, word ptr es:[2]
        dec     word ptr cs:L16FD8
        jne     L16FF9
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L17032:
        and     dx, 7FFFh
L17036:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L17045:
        lodsb
        cmp     al, 0E0h
        jae     L17065
        stosb
        loop    L17045
        cmp     dx, 1
        jns     L17036
        pop     di
        add     di, word ptr es:[2]
        dec     word ptr cs:L16FD8
        jne     L16FF9
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L17065:
        and     al, 1Fh
        inc     al
        mov     bx, cx
        mov     cl, al
        xor     ch, ch
        lodsb
        rep stosb
        mov     cx, bx
        dec     cx
        loop    L17045
        cmp     dx, 1
        jns     L17036
        jmp     short L1701F
L1707E LABEL BYTE
        db      0, 0
L17080 LABEL BYTE
        db      0, 0
L17082 LABEL BYTE
        db      0, 0
_FUN_16FDA ENDP

_FUN_17084 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[0]
        mov     word ptr cs:L17082, ax
        mov     si, 0Ah
        lodsb
        xor     ah, ah
        mov     dx, ax
        lodsb
        xor     ah, ah
        mov     bx, ax
        lodsw
        mov     si, ax
        mov     di, si
        push    dx
        push    bx
        call    _FUN_09720
        add     sp, 4
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr [bp+8]
        shl     ax, 1
        shl     ax, 1
        add     si, ax
        add     si, 12h
        mov     ax, word ptr _g_760C
        mov     ds, ax
        lodsw
        mov     dx, ax
        lodsw
        inc     dx
        adc     ax, 0
        shl     dx, 1
        rcl     ax, 1
        shl     dx, 1
        rcl     ax, 1
        shr     dx, 1
        shr     dx, 1
        add     al, byte ptr es:[0Bh]
        adc     ah, 0
        add     dx, word ptr es:[0Ch]
        cmp     dx, 0C000h
        jb      L170F9
        and     dx, 3FFFh
        inc     ax
        inc     ax
        inc     ax
L170F9:
        mov     word ptr cs:L1707E, ax
        mov     si, dx
        mov     bx, ax
        mov     dx, word ptr es:[0Ah]
        xor     dh, dh
        mov     word ptr cs:L17080, dx
        push    dx
        push    bx
        call    _FUN_09720
        add     sp, 4
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr [bp+0Ah]
        mov     es, ax
        mov     di, 10h
        mov     bx, word ptr _g_760C
        mov     ds, bx
L1712A:
        push    di
        cmp     si, 0C000h
        jb      L17134
        call    _FUN_171B8
L17134:
        lodsb
        cmp     al, 0FFh
        je      L17159
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L1716C
L17143:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        rep movsb
        cmp     dx, 1
        jns     L17143
L17159:
        pop     di
        add     di, word ptr es:[2]
        dec     word ptr cs:L17082
        jne     L1712A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L1716C:
        and     dx, 7FFFh
L17170:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
        add     di, cx
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L1717F:
        lodsb
        cmp     al, 0E0h
        jae     L1719F
        stosb
        loop    L1717F
        cmp     dx, 1
        jns     L17170
        pop     di
        add     di, word ptr es:[2]
        dec     word ptr cs:L17082
        jne     L1712A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L1719F:
        and     al, 1Fh
        inc     al
        mov     bx, cx
        mov     cl, al
        xor     ch, ch
        lodsb
        rep stosb
        mov     cx, bx
        dec     cx
        loop    L1717F
        cmp     dx, 1
        jns     L17170
        jmp     short L17159
_FUN_17084 ENDP

_FUN_171B8 PROC NEAR
        push    bx
        push    ax
        mov     bx, word ptr cs:L1707E
        add     bx, 3
        mov     word ptr cs:L1707E, bx
        push    dx
        push    bx
        call    _FUN_09720
        add     sp, 4
        sub     si, 0C000h
        inc     word ptr cs:L1707E
        pop     ax
        pop     bx
        ret
L171DD LABEL BYTE
        db      0, 0
L171DF LABEL BYTE
        db      0, 0
L171E1 LABEL BYTE
        db      0, 0
_FUN_171B8 ENDP

_FUN_171E3 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     ax, word ptr [bp+8]
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     ax, word ptr [bp+6]
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        mov     di, bx
        and     ax, 3
        mov     bl, al
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        mov     si, offset DGROUP:_g_78AE
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl
        mov     cx, word ptr [bp+10h]
        mov     word ptr cs:L171DD, cx
        mov     cx, word ptr [bp+12h]
        mov     word ptr cs:L171E1, cx
        mov     si, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+0Eh]
        mov     cx, word ptr [bp+0Ch]
        mov     ds, cx
        cmp     byte ptr ds:[8], 0
        je      L1724E
        call    _FUN_1729F
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L1724E:
        and     ah, 0Fh
L17251:
        push    di
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     cx, word ptr cs:L171DD
L1725D:
        lodsb
        cmp     al, 0
        je      L17281
        stosb
        add     di, 4Fh
        loop    L1725D
        add     si, word ptr cs:L171E1
        pop     di
        shl     ah, 1
        cmp     ah, 9
        js      L17278
        mov     ah, 1
        inc     di
L17278:
        dec     bx
        jne     L17251
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L17281:
        add     di, 50h
        loop    L1725D
        add     si, word ptr cs:L171E1
        pop     di
        shl     ah, 1
        cmp     ah, 9
        js      L17296
        mov     ah, 1
        inc     di
L17296:
        dec     bx
        jne     L17251
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_171E3 ENDP

_FUN_1729F PROC NEAR
        push    di
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, ah
        shr     al, 1
        shr     al, 1
        shr     al, 1
        shr     al, 1
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, ah
        and     al, 0Fh
        out     dx, al
        mov     cx, word ptr cs:L171DD
L172C3:
        lodsb
        cmp     al, 0
        je      L172F7
        cmp     al, 0E8h
        jae     L17306
        stosb
        add     di, 4Fh
        loop    L172C3
        add     si, word ptr cs:L171E1
        pop     di
        dec     bx
        je      L172F6
L172DB:
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L172F2
        mov     cl, 0
        mov     ah, 1
        inc     di
L172F2:
        or      ah, cl
        jmp     short _FUN_1729F
L172F6:
        ret
L172F7:
        add     di, 50h
        loop    L172C3
        add     si, word ptr cs:L171E1
        pop     di
        dec     bx
        jne     L172DB
        ret
L17306:
        sub     al, 0E8h
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _g_E7E4
        mov     ds, si
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        add     di, 4Fh
        loop    L172C3
        add     si, word ptr cs:L171E1
        pop     di
        dec     bx
        je      L172F6
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L17355
        mov     cl, 0
        mov     ah, 1
        inc     di
L17355:
        or      ah, cl
        jmp     near ptr _FUN_1729F
_FUN_1729F ENDP

_FUN_1735A PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     di, word ptr [bp+6]
        mov     si, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+0Eh]
        mov     dx, word ptr [bp+10h]
        mov     ax, word ptr [bp+14h]
        mov     word ptr cs:L171DD, ax
        mov     ax, word ptr [bp+12h]
        mov     word ptr cs:L171DF, ax
        mov     ax, word ptr [bp+8]
        mov     es, ax
        mov     ax, word ptr [bp+0Ch]
        mov     ds, ax
L17385:
        mov     cx, word ptr cs:L171DD
L1738A:
        lodsb
        inc     di
        cmp     al, 0
        je      L17392
        dec     di
        stosb
L17392:
        loop    L1738A
        add     di, bx
        add     si, dx
        dec     word ptr cs:L171DF
        jne     L17385
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_1735A ENDP

_FUN_173A5 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     es, ax
        mov     bx, word ptr ds:[0]
        mov     cx, word ptr ds:[2]
        mov     ax, bx
        dec     ax
        mul     cx
        add     ax, 10h
        mov     si, ax
        mov     di, 10h
        shr     bx, 1
        mov     dx, cx
L173CC:
        mov     cx, dx
L173CE:
        lodsb
        mov     ah, byte ptr es:[di]
        stosb
        dec     si
        mov     byte ptr es:[si], ah
        inc     si
        loop    L173CE
        sub     si, dx
        sub     si, dx
        dec     bx
        jne     L173CC
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_173A5 ENDP

_FUN_173E7 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     bl, byte ptr [bp+8]
        mov     bh, byte ptr [bp+0Ah]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[0]
        mov     dx, word ptr ds:[2]
        mul     dx
        mov     cx, ax
        mov     si, 10h
        mov     di, 10h
L1740C:
        lodsb
        inc     di
        cmp     al, bl
        jne     L17416
        dec     di
        mov     al, bh
        stosb
L17416:
        loop    L1740C
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_173E7 ENDP

_FUN_1741E PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, ds
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     bx, di
        mov     al, 0FFh
        mov     cx, 100h
        rep stosb
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     si, 10h
        mov     ax, word ptr ds:[0]
        mov     dx, word ptr ds:[2]
        mul     dx
        mov     cx, ax
        xor     ah, ah
L1744A:
        lodsb
        cmp     al, 0
        je      L17456
        mov     di, bx
        add     di, ax
        xor     al, al
        stosb
L17456:
        loop    L1744A
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     si, 0
        mov     cx, 100h
        mov     di, bx
L1746A:
        mov     al, byte ptr es:[di]
        cmp     al, 0FFh
        je      L17488
        lodsb
        mov     ah, al
        lodsb
        add     ah, al
        lodsb
        shr     al, 1
        add     ah, al
        mov     byte ptr es:[di], ah
        inc     di
        loop    L1746A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L17488:
        inc     di
        add     si, 3
        loop    L1746A
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_1741E ENDP

_FUN_17494 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     di, word ptr [bp+6]
        mov     si, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+0Eh]
        mov     dx, word ptr [bp+10h]
        mov     ax, word ptr [bp+14h]
        mov     word ptr cs:L171DD, ax
        mov     ax, word ptr [bp+12h]
        mov     word ptr cs:L171DF, ax
        mov     ax, word ptr [bp+8]
        mov     es, ax
        mov     ax, word ptr [bp+0Ch]
        mov     ds, ax
L174BF:
        mov     cx, word ptr cs:L171DD
L174C4:
        lodsb
        inc     di
        cmp     al, 0
        jne     L174CC
        dec     di
        stosb
L174CC:
        loop    L174C4
        add     di, bx
        add     si, dx
        dec     word ptr cs:L171DF
        jne     L174BF
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_17494 ENDP

_FUN_174DF PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     cx, word ptr [bp+0Ah]
        mov     di, word ptr [bp+6]
        mov     ax, word ptr [bp+8]
        mov     es, ax
        xor     al, al
        rep stosb
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L174FB LABEL BYTE
        db      0, 0
L174FD LABEL BYTE
        db      0, 0
L174FF LABEL BYTE
        db      0, 0
_FUN_174DF ENDP

_FUN_17501 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr [bp+8]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[0], ax
        mov     ax, 6400h
        xor     dx, dx
        div     bx
        mov     word ptr cs:L174FD, ax
        mov     ax, word ptr es:[2]
        mov     word ptr cs:L174FF, ax
        mov     bx, word ptr [bp+0Ah]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[2], ax
        mov     ax, 6400h
        mov     dx, 0
        div     bx
        mov     word ptr [bp-2], ax
        mov     si, 10h
        mov     di, 10h
        mov     bx, word ptr es:[0]
        mov     word ptr cs:L171DF, bx
        mov     word ptr cs:L174FB, 0
        mov     dx, word ptr [bp-2]
        mov     ax, es
        mov     ds, ax
L1756C:
        push    si
        mov     cx, word ptr ds:[2]
        mov     bx, 0
L17574:
        movsb
        dec     si
        add     bx, dx
        mov     al, bh
        xor     bh, bh
        xor     ah, ah
        add     si, ax
        loop    L17574
        pop     si
        mov     cx, word ptr cs:L174FB
        add     cx, word ptr cs:L174FD
        mov     ax, word ptr cs:L174FF
        mul     ch
        add     si, ax
        xor     ch, ch
        mov     word ptr cs:L174FB, cx
        dec     word ptr cs:L171DF
        jne     L1756C
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_17501 ENDP

_FUN_175AB PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        add     ax, 0Fh
        mov     si, ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr [bp+8]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[0], ax
        mov     ax, 6400h
        xor     dx, dx
        div     bx
        mov     word ptr cs:L174FD, ax
        mov     ax, word ptr es:[2]
        mov     word ptr cs:L174FF, ax
        mov     bx, word ptr [bp+0Ah]
        mul     bx
        mov     cx, 64h
        div     cx
        mov     word ptr es:[2], ax
        mov     ax, 6400h
        mov     dx, 0
        div     bx
        mov     word ptr [bp-2], ax
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        add     ax, 0Fh
        mov     di, ax
        mov     bx, word ptr es:[0]
        mov     word ptr cs:L171DF, bx
        mov     word ptr cs:L174FB, 0
        mov     dx, word ptr [bp-2]
        mov     ax, es
        mov     ds, ax
L17630:
        push    si
        mov     cx, word ptr ds:[2]
        mov     bx, 0
L17638:
        movsb
        dec     di
        dec     di
        dec     si
        add     bx, dx
        mov     al, bh
        xor     bh, bh
        xor     ah, ah
        sub     si, ax
        loop    L17638
        pop     si
        mov     cx, word ptr cs:L174FB
        add     cx, word ptr cs:L174FD
        cmp     ch, 0
        je      L1765F
        sub     si, word ptr cs:L174FF
        xor     ch, ch
L1765F:
        mov     word ptr cs:L174FB, cx
        dec     word ptr cs:L171DF
        jne     L17630
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L17673 LABEL BYTE
        db      0, 0
L17675 LABEL BYTE
        db      2Ah, 44h, 23h, 1, 46h, 19h
        db      4Fh, 3Bh, 3Fh, 41h, 6, 2Eh, 52h, 1Ch
        db      3Eh, 5Ch, 60h, 2Bh, 1Ch, 25h, 5Ch, 5
        db      3, 36h, 5Dh, 53h, 16h, 11h, 13h, 60h
        db      30h, 1Bh, 48h, 27h, 46h, 0Dh, 44h, 64h
        db      24h, 5Fh, 4, 0Ch, 17h, 22h, 4Ah, 41h
        db      2Ah, 0Ch, 36h, 45h, 30h, 2Dh, 3Fh, 3Ah
        db      26h, 3Ch, 18h, 2Ah, 1Eh, 4Fh, 11h, 24h
        db      5Bh, 2Bh, 59h, 7, 29h, 2Bh, 41h, 31h
        db      2Fh, 6, 5Bh, 1Eh, 47h, 33h, 7, 2
        db      5Eh, 31h, 1Eh, 18h, 55h, 37h, 39h, 29h
        db      43h, 4Dh, 20h, 9, 2Dh, 28h, 1Bh, 18h
        db      26h, 27h, 13h, 53h, 1Eh, 2Ah, 22h, 10h
        db      28h, 3Bh, 5, 1Fh, 4Eh, 7, 4Ah, 57h
        db      16h, 2Eh, 19h, 49h, 47h, 1Eh, 4Eh, 4Ah
        db      62h, 0Dh, 57h, 5Bh, 3Eh, 25h, 38h, 44h
        db      38h, 4Bh, 20h, 35h, 33h, 33h, 2Ah, 19h
        db      43h, 1Fh, 8, 5Ch, 8, 26h, 3Ah, 58h
        db      36h, 54h, 2Eh, 0Ah, 0Ah, 3Bh, 16h, 59h
        db      17h, 2Fh, 7, 1Fh, 0Eh, 45h, 1, 5Ch
        db      3Fh, 38h, 0Bh, 3Ch, 19h, 26h, 31h, 54h
        db      60h, 2Ah, 3, 33h, 5Ch, 25h, 4Bh, 15h
        db      61h, 16h, 31h, 64h, 45h, 55h, 52h, 23h
        db      36h, 64h, 13h, 27h, 1, 59h, 1Ch, 44h
        db      1Dh, 5Eh, 31h, 54h, 8, 16h, 0Bh, 12h
        db      0Eh, 0Fh, 0Ah, 11h, 24h, 34h, 1, 32h
        db      14h, 39h, 63h, 4, 19h, 9, 2Dh, 0Ah
        db      5Ah, 3, 60h, 56h, 5Eh, 2Ch, 18h, 58h
        db      0Fh, 4, 31h, 1, 3Bh, 13h, 51h, 61h
        db      63h, 52h, 5Ah, 63h, 0Ah, 3Ah, 49h, 17h
        db      27h, 5Dh, 27h, 50h, 5Bh, 3Ah, 3Bh, 5Ch
        db      10h, 59h, 39h, 0Ch, 3, 23h, 49h, 38h
        db      1Dh, 2Fh
_FUN_175AB ENDP

_FUN_17775 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 3E8h
        push    ax
        call    far ptr _FUN_17977
        add     sp, 2
        mov     word ptr cs:L17673, ax
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, 10h
        mov     ax, word ptr es:[0]
        mov     word ptr cs:L171DF, ax
        mov     dx, word ptr [bp+8]
        mov     ax, cs
        mov     ds, ax
L177A3:
        mov     ax, word ptr cs:L17673
        call    _FUN_0BE8D
        mov     word ptr cs:L17673, ax
        mov     al, ah
        xor     ah, ah
        mov     bx, ax
        mov     si, bx
        add     si, offset L17675
        mov     cx, word ptr es:[2]
L177C1:
        lodsb
        inc     di
        cmp     al, dl
        je      L177CD
        jb      L177CD
        xor     al, al
        dec     di
        stosb
L177CD:
        inc     bx
        xor     bh, bh
        mov     si, bx
        add     si, offset L17675
        loop    L177C1
        dec     word ptr cs:L171DF
        jne     L177A3
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_17775 ENDP

_FUN_177E5 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds
        mov     dx, word ptr [bp+8]
        mov     si, 0
        mov     ax, word ptr _g_E7FA
        mov     es, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     di, 0
        mov     cx, 100h
        xor     ah, ah
L17805:
        xor     bx, bx
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        add     bx, dx
        mov     al, bl
        stosb
        loop    L17805
        pop     ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     bx, word ptr _g_E7FA
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      L17861
        xor     bh, bh
        mov     di, 10h
        mov     si, di
L1784C:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      L1785D
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L1784C
        jmp     short L17861
        db      90h
L1785D:
        inc     si
        inc     di
        loop    L1784C
L17861:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_FUN_177E5 ENDP

_FUN_17867 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds
        mov     dx, word ptr [bp+8]
        mov     si, 0
        mov     ax, word ptr _g_E7FA
        mov     es, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     di, 0
        mov     cx, 100h
        xor     ah, ah
L17887:
        xor     bx, bx
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        mov     dh, dl
        sub     dh, bl
        mov     al, dh
        stosb
        loop    L17887
        pop     ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     bx, word ptr _g_E7FA
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      L178E7
        xor     bh, bh
        mov     di, 10h
        mov     si, di
L178D2:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      L178E3
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L178D2
        jmp     short L178E7
        db      90h
L178E3:
        inc     di
        inc     si
        loop    L178D2
L178E7:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_FUN_17867 ENDP

_FUN_178ED PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds
        mov     dx, word ptr [bp+8]
        mov     si, 0
        mov     ax, word ptr _g_E7FA
        mov     es, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     di, 0
        mov     cx, 100h
        xor     ah, ah
L1790D:
        xor     bx, bx
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax
        shr     al, 1
        add     bx, ax
        lodsb
        add     bx, ax
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        shr     bx, 1
        mov     dh, dl
        sub     dh, bl
        mov     al, dh
        stosb
        loop    L1790D
        pop     ds
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     bx, word ptr _g_E7FA
        mov     ds, bx
        mov     ax, word ptr es:[0]
        mov     bx, word ptr es:[2]
        mul     bx
        mov     cx, ax
        cmp     cx, 0
        je      L1796D
        xor     bh, bh
        mov     di, 10h
        mov     si, di
L17958:
        mov     bl, byte ptr es:[si]
        cmp     bl, 0
        je      L17969
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L17958
        jmp     short L1796D
        db      90h
L17969:
        inc     di
        inc     si
        loop    L17958
L1796D:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
L17973 LABEL BYTE
        db      93h, 28h
L17975 LABEL BYTE
        db      0Ah, 0
_FUN_178ED ENDP

_FUN_17977 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    ds
        push    di
        push    si
        push    es
        cmp     word ptr [bp+6], 0
        jne     L1798C
        mov     word ptr [bp+6], 1
L1798C:
        mov     word ptr [bp-2], 0
        mov     si, word ptr cs:L17973
        mov     di, word ptr cs:L17975
        mov     cx, 9
L1799E:
        mov     ax, si
        mov     bx, si
        mov     dx, di
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        rcr     bx, 1
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        rcr     bx, 1
        shr     dx, 1
        rcr     bx, 1
        xor     ax, bx
        shr     dx, 1
        xor     al, dh
        mov     dx, ax
        shr     dx, 1
        rcl     word ptr [bp-2], 1
        shr     ax, 1
        rcr     di, 1
        rcr     si, 1
        loop    L1799E
        cmp     si, 0
        jne     L179E4
        cmp     di, 0
        jne     L179E4
        mov     si, 30BEh
L179E4:
        mov     word ptr cs:L17973, si
        mov     word ptr cs:L17975, di
        mov     ax, si
        and     ax, 3FFh
L179F3:
        cmp     ax, word ptr [bp+6]
        jb      L179FD
        sub     ax, word ptr [bp+6]
        jmp     short L179F3
L179FD:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_FUN_17977 ENDP

S16F90_TEXT ENDS
        END
