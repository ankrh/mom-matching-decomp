; Segment at file offset 0x16970, written in assembly (ASSEMBLY.md: TASM segments).

        EXTRN   _FUN_09720:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _g_78A8
_g_78A8 db      1, 2, 4, 8
        EXTRN   _g_760C:WORD
        EXTRN   _g_76EC:WORD
        EXTRN   _g_E7E4:WORD
_DATA   ENDS

S16970_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S16970_TEXT, DS:DGROUP
        PUBLIC  _FUN_16980, _FUN_16C78, _FUN_16CA4

L16972 LABEL BYTE
        db      0, 0, 0, 0
L16976 LABEL BYTE
        db      0, 0
L16978 LABEL BYTE
        db      0, 0
L1697A LABEL BYTE
        db      0, 0
L1697C LABEL BYTE
        db      0, 0
L1697E LABEL BYTE
        db      0, 0
_FUN_16980 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+12h]
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[0]
        mov     word ptr cs:L1697E, ax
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
        mov     ax, word ptr [bp+14h]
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
        jb      L169F5
        and     dx, 3FFFh
        inc     ax
        inc     ax
        inc     ax
L169F5:
        mov     word ptr cs:L1697A, ax
        mov     bx, 11h
        add     bx, di
        mov     bl, byte ptr [bx]
        xor     bh, bh
        mov     di, bx
        mov     si, dx
        mov     bx, ax
        mov     dx, word ptr es:[0Ah]
        xor     dh, dh
        mov     word ptr cs:L1697C, dx
        push    dx
        push    bx
        call    _FUN_09720
        add     sp, 4
        cmp     di, 0
        je      L16A43
        push    word ptr [bp+10h]
        push    word ptr [bp+0Eh]
        push    word ptr [bp+0Ch]
        push    word ptr [bp+0Ah]
        push    word ptr [bp+8]
        push    word ptr [bp+6]
        call    far ptr _FUN_16CA4
        add     sp, 0Ch
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L16A43:
        mov     ax, DGROUP
        mov     ds, ax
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
        mov     bx, offset DGROUP:_g_78A8
        add     bx, ax
        mov     ah, byte ptr [bx]
        mov     bx, word ptr [bp+10h]
        mov     word ptr cs:L16972, bx
        mov     bx, word ptr [bp+0Ah]
        mov     word ptr cs:L16978, bx
        mov     bx, word ptr [bp+0Ch]
        mov     word ptr cs:L16976, bx
        mov     cx, word ptr [bp+0Eh]
        mov     bx, word ptr _g_760C
        mov     ds, bx
        cmp     cx, 0
        je      L16AC0
        mov     dx, ax
L16A9C:
        lodsw
        cmp     al, 0FFh
        je      L16ABB
        xchg    al, ah
        and     ax, 7FFFh
        add     si, ax
L16AA8:
        cmp     si, 0C000h
        jae     L16AB3
        loop    L16A9C
        jmp     short L16ABE
        db      90h
L16AB3:
        call    _FUN_16C78
        loop    L16A9C
        jmp     short L16ABE
        db      90h
L16ABB:
        dec     si
        jmp     short L16AA8
L16ABE:
        mov     ax, dx
L16AC0:
        push    di
        cmp     si, 0C000h
        jb      L16ACA
        call    _FUN_16C78
L16ACA:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        lodsb
        cmp     al, 0FFh
        je      L16B41
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L16AE2
        jmp     near ptr L16B84
L16AE2:
        mov     bx, word ptr cs:L16972
        xor     ch, ch
L16AE9:
        cmp     bx, 0
        je      L16B08
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        jbe     L16B65
        lodsb
        mov     cl, al
        sub     bx, cx
        jb      L16B70
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L16AE9
        jmp     short L16B41
        db      90h
L16B08:
        mov     bx, word ptr cs:L16976
L16B0D:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16B12:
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
L16B33:
        dec     bx
        js      L16B5C
        movsb
        add     di, 4Fh
        loop    L16B33
        cmp     dx, 1
        jns     L16B0D
L16B41:
        pop     di
        dec     word ptr cs:L16978
        je      L16B56
        shl     ah, 1
        cmp     ah, 9
        js      L16B53
        mov     ah, 1
        inc     di
L16B53:
        jmp     near ptr L16AC0
L16B56:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L16B5C:
        add     si, cx
        cmp     dx, 1
        jns     L16B0D
        jmp     short L16B41
L16B65:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16B12
L16B70:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16B33
L16B84:
        and     dx, 7FFFh
        mov     bx, word ptr cs:L16972
        xor     ch, ch
L16B8F:
        cmp     bx, 0
        je      L16BF2
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        js      L16BD7
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L16BA3:
        lodsb
        cmp     al, 0E0h
        jae     L16BC0
        dec     bx
        js      L16BB4
        loop    L16BA3
        cmp     dx, 1
        jns     L16B8F
        jmp     short L16B41
L16BB4:
        add     cx, bx
        mov     bx, word ptr cs:L16976
        dec     bx
        inc     cx
        jmp     short L16C25
        db      90h
L16BC0:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L16BE3
        dec     cx
        loop    L16BA3
        cmp     dx, 1
        jns     L16B8F
        jmp     near ptr L16B41
L16BD7:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16BFC
        db      90h
L16BE3:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16C3E
        db      90h
L16BF2:
        mov     bx, word ptr cs:L16976
L16BF7:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16BFC:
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
L16C1D:
        dec     bx
        js      L16C6E
        lodsb
        cmp     al, 0E0h
        jae     L16C33
L16C25:
        stosb
        add     di, 4Fh
        loop    L16C1D
        cmp     dx, 1
        jns     L16BF7
        jmp     near ptr L16B41
L16C33:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx
L16C3E:
        dec     bx
        js      L16C6B
        stosb
        add     di, 4Fh
        loop    L16C3E
        pop     cx
        dec     cx
        loop    L16C1D
        cmp     dx, 1
        jns     L16BF7
        pop     di
        dec     word ptr cs:L16978
        je      L16C65
        shl     ah, 1
        cmp     ah, 9
        js      L16C62
        mov     ah, 1
        inc     di
L16C62:
        jmp     near ptr L16AC0
L16C65:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L16C6B:
        pop     cx
        dec     cx
        dec     cx
L16C6E:
        add     si, cx
        cmp     dx, 1
        jns     L16BF7
        jmp     near ptr L16B41
_FUN_16980 ENDP

_FUN_16C78 PROC NEAR
        push    bx
        push    ax
        push    dx
        mov     bx, word ptr cs:L1697A
        inc     bx
        inc     bx
        inc     bx
        mov     word ptr cs:L1697A, bx
        mov     dx, word ptr cs:L1697C
        push    dx
        push    bx
        call    _FUN_09720
        add     sp, 4
        sub     si, 0C000h
        inc     word ptr cs:L1697A
        pop     dx
        pop     ax
        pop     bx
        ret
_FUN_16C78 ENDP

_FUN_16CA4 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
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
        mov     cx, si
        mov     si, offset DGROUP:_g_78A8
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl
        mov     si, cx
        mov     bx, word ptr [bp+10h]
        mov     word ptr cs:L16972, bx
        mov     bx, word ptr [bp+0Ah]
        mov     word ptr cs:L16978, bx
        mov     bx, word ptr [bp+0Ch]
        mov     word ptr cs:L16976, bx
        mov     cx, word ptr [bp+0Eh]
        mov     bx, word ptr _g_760C
        mov     ds, bx
        cmp     cx, 0
        je      L16D25
        mov     dx, ax
L16D0F:
        lodsw
        cmp     al, 0FFh
        je      L16D20
        xchg    al, ah
        and     ax, 7FFFh
        add     si, ax
        loop    L16D0F
        jmp     short L16D23
        db      90h
L16D20:
        dec     si
        loop    L16D0F
L16D23:
        mov     ax, dx
L16D25:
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
        jb      L16D56
        mov     ds, cx
        add     cx, 0FC0h
        mov     cx, ds
        sub     si, 0FC00h
L16D56:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        lodsb
        cmp     al, 0FFh
        je      L16DDE
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L16D7A
        jmp     near ptr L16E50
L16D6E:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16DAA
        db      90h
L16D7A:
        mov     bx, word ptr cs:L16972
        xor     ch, ch
L16D81:
        cmp     bx, 0
        je      L16DA0
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        jbe     L16D6E
        lodsb
        mov     cl, al
        sub     bx, cx
        jb      L16E0B
        inc     si
        add     si, cx
        dec     dx
        dec     dx
        sub     dx, cx
        jne     L16D81
        jmp     short L16DDE
        db      90h
L16DA0:
        mov     bx, word ptr cs:L16976
L16DA5:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16DAA:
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
L16DCB:
        dec     bx
        js      L16E02
        lodsb
        cmp     al, 0E8h
        jae     L16E25
        stosb
L16DD4:
        add     di, 4Fh
        loop    L16DCB
        cmp     dx, 1
        jns     L16DA5
L16DDE:
        pop     di
        dec     word ptr cs:L16978
        je      L16E1F
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L16DFD
        mov     cl, 0
        mov     ah, 1
        inc     di
L16DFD:
        or      ah, cl
        jmp     near ptr L16D25
L16E02:
        add     si, cx
        cmp     dx, 1
        jns     L16DA5
        jmp     short L16DDE
L16E0B:
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
        add     si, bx
        add     si, cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16DCB
L16E1F:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L16E25:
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
        jmp     short L16DD4
L16E50:
        and     dx, 7FFFh
        mov     bx, word ptr cs:L16972
        xor     ch, ch
L16E5B:
        cmp     bx, 0
        je      L16EBF
        mov     cl, byte ptr [si+1]
        sub     bx, cx
        js      L16EA4
        lodsb
        mov     cl, al
        inc     si
        dec     dx
        dec     dx
        sub     dx, cx
L16E6F:
        lodsb
        cmp     al, 0E0h
        jae     L16E8D
        dec     bx
        js      L16E81
        loop    L16E6F
        cmp     dx, 1
        jns     L16E5B
        jmp     near ptr L16DDE
L16E81:
        add     cx, bx
        mov     bx, word ptr cs:L16976
        dec     bx
        inc     cx
        jmp     short L16EF2
        db      90h
L16E8D:
        and     al, 1Fh
        inc     al
        inc     si
        sub     bl, al
        sbb     bh, 0
        js      L16EB0
        dec     cx
        loop    L16E6F
        cmp     dx, 1
        jns     L16E5B
        jmp     near ptr L16DDE
L16EA4:
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16EC9
        db      90h
L16EB0:
        dec     si
        lodsb
        push    cx
        neg     bx
        mov     cx, bx
        mov     bx, word ptr cs:L16976
        jmp     short L16F0F
        db      90h
L16EBF:
        mov     bx, word ptr cs:L16976
L16EC4:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
L16EC9:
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
L16EEA:
        dec     bx
        js      L16F2D
        lodsb
        cmp     al, 0E0h
        jae     L16F04
L16EF2:
        cmp     al, 0E8h
        jae     L16F37
        stosb
L16EF7:
        add     di, 4Fh
        loop    L16EEA
        cmp     dx, 1
        jns     L16EC4
        jmp     near ptr L16DDE
L16F04:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        inc     bx
L16F0F:
        cmp     al, 0E8h
        jae     L16F62
L16F13:
        dec     bx
        js      L16F2A
        stosb
        add     di, 4Fh
        loop    L16F13
L16F1C:
        pop     cx
        dec     cx
        loop    L16EEA
        cmp     dx, 1
        jns     L16EC4
        jmp     near ptr L16DDE
L16F28:
        pop     ds
        pop     si
L16F2A:
        pop     cx
        dec     cx
        dec     cx
L16F2D:
        add     si, cx
        cmp     dx, 1
        jns     L16EC4
        jmp     near ptr L16DDE
L16F37:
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
        jmp     short L16EF7
L16F62:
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
L16F7F:
        dec     bx
        js      L16F28
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, 4Fh
        loop    L16F7F
        pop     ds
        pop     si
        jmp     short L16F1C
_FUN_16CA4 ENDP

S16970_TEXT ENDS
        END
