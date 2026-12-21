; Segment at file offset 0x16440, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EC:WORD
        PUBLIC  _g_78A4
_g_78A4 db      1, 2, 4, 8
        EXTRN   _g_E7E4:WORD
_DATA   ENDS

S16440_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S16440_TEXT, DS:DGROUP
        PUBLIC  _FUN_16452, _FUN_16687

L1644A LABEL BYTE
        db      0, 0, 0, 0
L1644E LABEL BYTE
        db      0, 0
L16450 LABEL BYTE
        db      0, 0
_FUN_16452 PROC FAR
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
        mov     si, offset DGROUP:_g_78A4
        add     si, ax
        lodsb
        mov     ah, al
        mov     bx, word ptr [bp+10h]
        mov     word ptr cs:L1644A, bx
        mov     bx, word ptr [bp+0Ah]
        mov     word ptr cs:L16450, bx
        mov     bx, word ptr [bp+0Ch]
        mov     word ptr cs:L1644E, bx
        mov     cx, word ptr [bp+0Eh]
        mov     dx, word ptr [bp+14h]
        mov     si, word ptr [bp+12h]
        mov     ds, dx
        cmp     cx, 0
        je      L164C6
        mov     dx, ax
L164B0:
        lodsw
        cmp     al, 0FFh
        je      L164C1
        xchg    al, ah
        and     ax, 7FFFh
        add     si, ax
        loop    L164B0
        jmp     short L164C4
        db      90h
L164C1:
        dec     si
        loop    L164B0
L164C4:
        mov     ax, dx
L164C6:
        push    di
        cmp     si, 0FC00h
        jb      L164D9
        mov     ds, cx
        add     cx, 0FC0h
        mov     cx, ds
        sub     si, 0FC00h
L164D9:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        lodsb
        cmp     al, 0FFh
        je      L16550
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L164F1
        jmp     near ptr L16593
L164F1:
        mov     bx, word ptr cs:L1644A
        xor     ch, ch
L164F8:
        cmp     bx, 0
        je      L16517
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        jbe     L16574
        lodsb
        mov     cl, al
        sub     bx, cx
        jb      L1657F
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L164F8
        jmp     short L16550
        db      90h
L16517:
        mov     bx, word ptr cs:L1644E
L1651C:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16521:
        sub     bx, cx
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L16542:
        dec     bx
        js      L1656B
        movsb
        add     di, 4Fh
        loop    L16542
        cmp     dx, 1
        jns     L1651C
L16550:
        pop     di
        dec     word ptr cs:L16450
        je      L16565
        shl     ah, 1
        cmp     ah, 9
        js      L16562
        mov     ah, 1
        inc     di
L16562:
        jmp     near ptr L164C6
L16565:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L1656B:
        add     si, cx
        cmp     dx, 1
        jns     L1651C
        jmp     short L16550
L16574:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L16521
L1657F:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L16542
L16593:
        and     dx, 7FFFh
        mov     bx, word ptr cs:L1644A
        xor     ch, ch
L1659E:
        cmp     bx, 0
        je      L16601
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        js      L165E6
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L165B2:
        lodsb
        cmp     al, 0E0h
        jae     L165CF
        dec     bx
        js      L165C3
        loop    L165B2
        cmp     dx, 1
        jns     L1659E
        jmp     short L16550
L165C3:
        add     cx, bx
        mov     bx, word ptr cs:L1644E
        dec     bx
        inc     cx
        jmp     short L16634
        db      90h
L165CF:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L165F2
        dec     cx
        loop    L165B2
        cmp     dx, 1
        jns     L1659E
        jmp     near ptr L16550
L165E6:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L1660B
        db      90h
L165F2:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L1664D
        db      90h
L16601:
        mov     bx, word ptr cs:L1644E
L16606:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L1660B:
        sub     bx, cx
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L1662C:
        dec     bx
        js      L1667D
        lodsb
        cmp     al, 0E0h
        jae     L16642
L16634:
        stosb
        add     di, 4Fh
        loop    L1662C
        cmp     dx, 1
        jns     L16606
        jmp     near ptr L16550
L16642:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx
L1664D:
        dec     bx
        js      L1667A
        stosb
        add     di, 4Fh
        loop    L1664D
        pop     cx
        dec     cx
        loop    L1662C
        cmp     dx, 1
        jns     L16606
        pop     di
        dec     word ptr cs:L16450
        je      L16674
        shl     ah, 1
        cmp     ah, 9
        js      L16671
        mov     ah, 1
        inc     di
L16671:
        jmp     near ptr L164C6
L16674:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L1667A:
        pop     cx
        dec     cx
        dec     cx
L1667D:
        add     si, cx
        cmp     dx, 1
        jns     L16606
        jmp     near ptr L16550
_FUN_16452 ENDP

_FUN_16687 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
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
        mov     si, offset DGROUP:_g_78A4
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl
        mov     bx, word ptr [bp+10h]
        mov     word ptr cs:L1644A, bx
        mov     bx, word ptr [bp+0Ah]
        mov     word ptr cs:L16450, bx
        mov     bx, word ptr [bp+0Ch]
        mov     word ptr cs:L1644E, bx
        mov     cx, word ptr [bp+0Eh]
        mov     dx, word ptr [bp+14h]
        mov     si, word ptr [bp+12h]
        mov     ds, dx
        cmp     cx, 0
        je      L16701
        mov     dx, ax
L166EB:
        lodsw
        cmp     al, 0FFh
        je      L166FC
        xchg    al, ah
        and     ax, 7FFFh
        add     si, ax
        loop    L166EB
        jmp     short L166FF
        db      90h
L166FC:
        dec     si
        loop    L166EB
L166FF:
        mov     ax, dx
L16701:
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
        cmp     si, 0FC00h
        jb      L16732
        mov     ds, cx
        add     cx, 0FC0h
        mov     cx, ds
        sub     si, 0FC00h
L16732:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        lodsb
        cmp     al, 0FFh
        je      L167BA
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L16756
        jmp     near ptr L1682C
L1674A:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L16786
        db      90h
L16756:
        mov     bx, word ptr cs:L1644A
        xor     ch, ch
L1675D:
        cmp     bx, 0
        je      L1677C
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        jbe     L1674A
        lodsb
        mov     cl, al
        sub     bx, cx
        jb      L167E7
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L1675D
        jmp     short L167BA
        db      90h
L1677C:
        mov     bx, word ptr cs:L1644E
L16781:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16786:
        sub     bx, cx
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L167A7:
        dec     bx
        js      L167DE
        lodsb
        cmp     al, 0E8h
        jae     L16801
        stosb
L167B0:
        add     di, 4Fh
        loop    L167A7
        cmp     dx, 1
        jns     L16781
L167BA:
        pop     di
        dec     word ptr cs:L16450
        je      L167FB
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L167D9
        mov     cl, 0
        mov     ah, 1
        inc     di
L167D9:
        or      ah, cl
        jmp     near ptr L16701
L167DE:
        add     si, cx
        cmp     dx, 1
        jns     L16781
        jmp     short L167BA
L167E7:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L167A7
L167FB:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L16801:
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
        movsb
        pop     ds
        pop     si
        jmp     short L167B0
L1682C:
        and     dx, 7FFFh
        mov     bx, word ptr cs:L1644A
        xor     ch, ch
L16837:
        cmp     bx, 0
        je      L1689B
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        js      L16880
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L1684B:
        lodsb
        cmp     al, 0E0h
        jae     L16869
        dec     bx
        js      L1685D
        loop    L1684B
        cmp     dx, 1
        jns     L16837
        jmp     near ptr L167BA
L1685D:
        add     cx, bx
        mov     bx, word ptr cs:L1644E
        dec     bx
        inc     cx
        jmp     short L168CE
        db      90h
L16869:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L1688C
        dec     cx
        loop    L1684B
        cmp     dx, 1
        jns     L16837
        jmp     near ptr L167BA
L16880:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L168A5
        db      90h
L1688C:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L1644E
        jmp     short L168EB
        db      90h
L1689B:
        mov     bx, word ptr cs:L1644E
L168A0:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L168A5:
        sub     bx, cx
        mov     al, cl
        shl     cx, 1
        shl     cx, 1
        add     cl, al
        adc     ch, 0
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        add     di, cx
        lodsb
        mov     cl, al
        xor     ch, ch
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L168C6:
        dec     bx
        js      L16909
        lodsb
        cmp     al, 0E0h
        jae     L168E0
L168CE:
        cmp     al, 0E8h
        jae     L16913
        stosb
L168D3:
        add     di, 4Fh
        loop    L168C6
        cmp     dx, 1
        jns     L168A0
        jmp     near ptr L167BA
L168E0:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx
L168EB:
        cmp     al, 0E8h
        jae     L1693E
L168EF:
        dec     bx
        js      L16906
        stosb
        add     di, 4Fh
        loop    L168EF
L168F8:
        pop     cx
        dec     cx
        loop    L168C6
        cmp     dx, 1
        jns     L168A0
        jmp     near ptr L167BA
L16904:
        pop     ds
        pop     si
L16906:
        pop     cx
        dec     cx
        dec     cx
L16909:
        add     si, cx
        cmp     dx, 1
        jns     L168A0
        jmp     near ptr L167BA
L16913:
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
        movsb
        pop     ds
        pop     si
        jmp     short L168D3
L1693E:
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
L1695B:
        dec     bx
        js      L16904
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, 4Fh
        loop    L1695B
        pop     ds
        pop     si
        jmp     short L168F8
_FUN_16687 ENDP

S16440_TEXT ENDS
        END
