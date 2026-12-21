; Segment at file offset 0x113F0, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _g_7894
        db      0, 0
_g_7894 db      1, 2, 4, 8
        EXTRN   _g_760C:WORD
        EXTRN   _g_76EC:WORD
        EXTRN   _g_E7E4:WORD
_DATA   ENDS

S113F0_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S113F0_TEXT, DS:DGROUP
        PUBLIC  _FUN_113FE, _FUN_115C5, _FUN_115F4

L113F8 LABEL BYTE
        db      0, 0
L113FA LABEL BYTE
        db      0, 0
L113FC LABEL BYTE
        db      0, 0
_FUN_113FE PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+0Ah]
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr ds:[0]
        mov     word ptr cs:L113FC, ax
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
        push    bx
        push    dx
        mov     ax, 4400h
        int     67h
        mov     ax, 4401h
        pop     dx
        pop     bx
        inc     bx
        int     67h
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr [bp+0Ch]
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
        cmp     dx, 4000h
        jb      L11476
        and     dx, 3FFFh
        inc     ax
L11476:
        mov     word ptr cs:L113F8, ax
        mov     bx, 11h
        add     bx, di
        mov     bl, byte ptr [bx]
        xor     bh, bh
        mov     di, bx
        mov     si, dx
        mov     bx, ax
        mov     dl, byte ptr es:[0Ah]
        xor     dh, dh
        mov     word ptr cs:L113FA, dx
        push    bx
        push    dx
        mov     ax, 4400h
        int     67h
        mov     ax, 4401h
        pop     dx
        pop     bx
        inc     bx
        int     67h
        cmp     di, 0
        je      L114C1
        push    word ptr [bp+0Ah]
        nop
        push    word ptr [bp+8]
        push    word ptr [bp+6]
        call    far ptr _FUN_115F4
        add     sp, 6
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L114C1:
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
        mov     bx, offset DGROUP:_g_7894
        add     bx, ax
        mov     ah, byte ptr [bx]
        mov     bx, word ptr _g_760C
        mov     ds, bx
        mov     bx, word ptr cs:L113FC
L114FD:
        push    di
        cmp     si, 7C00h
        jb      L11507
        call    _FUN_115C5
L11507:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        lodsb
        cmp     al, 0FFh
        je      L1154B
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L1155B
L1151C:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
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
L11540:
        movsb
        add     di, 4Fh
        loop    L11540
        cmp     dx, 1
        jns     L1151C
L1154B:
        pop     di
        dec     bx
        je      L115BF
        shl     ah, 1
        cmp     ah, 9
        js      L11559
        mov     ah, 1
        inc     di
L11559:
        jmp     short L114FD
L1155B:
        and     dx, 7FFFh
L1155F:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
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
L11583:
        lodsb
        cmp     al, 0E0h
        jae     L11595
        stosb
        add     di, 4Fh
        loop    L11583
        cmp     dx, 1
        jns     L1155F
        jmp     short L1154B
L11595:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
L1159F:
        stosb
        add     di, 4Fh
        loop    L1159F
        pop     cx
        dec     cx
        loop    L11583
        cmp     dx, 1
        jns     L1155F
        pop     di
        dec     bx
        je      L115BF
        shl     ah, 1
        cmp     ah, 9
        js      L115BC
        mov     ah, 1
        inc     di
L115BC:
        jmp     near ptr L114FD
L115BF:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_113FE ENDP

_FUN_115C5 PROC NEAR
        push    bx
        mov     cx, ax
        inc     word ptr cs:L113F8
        mov     ax, 4400h
        mov     bx, word ptr cs:L113F8
        mov     dx, word ptr cs:L113FA
        int     67h
        mov     ax, 4401h
        mov     bx, word ptr cs:L113F8
        inc     bx
        mov     dx, word ptr cs:L113FA
        int     67h
        sub     si, 4000h
        mov     ax, cx
        pop     bx
        ret
_FUN_115C5 ENDP

_FUN_115F4 PROC FAR
        push    bp
        mov     bp, sp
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
        mov     cl, al
        shl     cl, 1
        shl     cl, 1
        shl     cl, 1
        shl     cl, 1
        mov     bx, offset DGROUP:_g_7894
        add     bx, ax
        mov     al, byte ptr [bx]
        mov     ah, al
        or      ah, cl
        mov     bx, word ptr _g_760C
        mov     ds, bx
        mov     bx, word ptr cs:L113FC
L1163B:
        push    di
        cmp     si, 7C00h
        jb      L11645
        call    _FUN_115C5
L11645:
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
        lodsb
        cmp     al, 0FFh
        je      L116A9
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L11675
        jmp     near ptr L11702
L11675:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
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
L11699:
        lodsb
        cmp     al, 0E8h
        jae     L116CB
        stosb
        add     di, 4Fh
        loop    L11699
        cmp     dx, 1
        jns     L11675
L116A9:
        pop     di
        dec     bx
        je      L116C9
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L116C4
        mov     cl, 0
        mov     ah, 1
        inc     di
L116C4:
        or      ah, cl
        jmp     near ptr L1163B
L116C9:
        pop     bp
        ret
L116CB:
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
        loop    L11699
        cmp     dx, 1
        js      L116A9
        jmp     near ptr L11675
L11702:
        and     dx, 7FFFh
L11706:
        mov     cl, byte ptr [si+1]
        xor     ch, ch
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
L1172A:
        lodsb
        cmp     al, 0E0h
        jae     L1177A
        cmp     al, 0E8h
        jae     L11743
        stosb
        add     di, 4Fh
        loop    L1172A
        cmp     dx, 1
        jns     L11706
        jmp     near ptr L116A9
        db      5Dh, 0CBh
L11743:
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
        loop    L1172A
        cmp     dx, 1
        jns     L11702
        jmp     near ptr L116A9
L1177A:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        cmp     al, 0E8h
        jae     L1179D
L11788:
        stosb
        add     di, 4Fh
        loop    L11788
        pop     cx
        dec     cx
        loop    L1172A
        cmp     dx, 1
        jns     L1179A
        jmp     near ptr L116A9
L1179A:
        jmp     near ptr L11706
L1179D:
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
L117BA:
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, 4Fh
        loop    L117BA
        pop     ds
        pop     si
        pop     cx
        dec     cx
        dec     cx
        je      L117D3
        jmp     near ptr L1172A
L117D3:
        cmp     dx, 1
        jns     L1179A
        jmp     near ptr L116A9
        db      5Dh, 0CBh
_FUN_115F4 ENDP

S113F0_TEXT ENDS
        END
