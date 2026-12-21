; Segment at file offset 0x12A60, written in assembly (ASSEMBLY.md: TASM segments).

        EXTRN   _FUN_09720:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EC:WORD
        PUBLIC  _g_78A0
        db      0, 0
_g_78A0 db      1, 2, 4, 8
        EXTRN   _g_760C:WORD
        EXTRN   _g_E7E4:WORD
_DATA   ENDS

S12A60_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S12A60_TEXT, DS:DGROUP
        PUBLIC  _FUN_12A6A, _FUN_12B6A, _FUN_12D5C, _FUN_12F1F, _FUN_12F46

_FUN_12A6A PROC FAR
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
        mov     si, offset DGROUP:_g_78A0
        add     si, ax
        lodsb
        mov     ah, al
        mov     si, word ptr [bp+0Ch]
        mov     cx, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+0Eh]
        mov     ds, bx
        mov     bx, cx
L12AAB:
        push    di
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        lodsb
        cmp     al, 0FFh
        je      L12AF0
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L12B00
L12AC1:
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
L12AE5:
        movsb
        add     di, 4Fh
        loop    L12AE5
        cmp     dx, 1
        jns     L12AC1
L12AF0:
        pop     di
        dec     bx
        je      L12B64
        shl     ah, 1
        cmp     ah, 9
        js      L12AFE
        mov     ah, 1
        inc     di
L12AFE:
        jmp     short L12AAB
L12B00:
        and     dx, 7FFFh
L12B04:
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
L12B28:
        lodsb
        cmp     al, 0E0h
        jae     L12B3A
        stosb
        add     di, 4Fh
        loop    L12B28
        cmp     dx, 1
        jns     L12B04
        jmp     short L12AF0
L12B3A:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
L12B44:
        stosb
        add     di, 4Fh
        loop    L12B44
        pop     cx
        dec     cx
        loop    L12B28
        cmp     dx, 1
        jns     L12B04
        pop     di
        dec     bx
        je      L12B64
        shl     ah, 1
        cmp     ah, 9
        js      L12B61
        mov     ah, 1
        inc     di
L12B61:
        jmp     near ptr L12AAB
L12B64:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_12A6A ENDP

_FUN_12B6A PROC FAR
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
        mov     si, offset DGROUP:_g_78A0
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl
        mov     si, word ptr [bp+0Ch]
        mov     cx, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+0Eh]
        mov     ds, bx
        mov     bx, cx
L12BB1:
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
        lodsb
        cmp     al, 0FFh
        je      L12C16
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L12BE2
        jmp     near ptr L12C73
L12BE2:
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
L12C06:
        lodsb
        cmp     al, 0E8h
        jae     L12C3C
        stosb
        add     di, 4Fh
        loop    L12C06
        cmp     dx, 1
        jns     L12BE2
L12C16:
        pop     di
        dec     bx
        je      L12C36
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L12C31
        mov     cl, 0
        mov     ah, 1
        inc     di
L12C31:
        or      ah, cl
        jmp     near ptr L12BB1
L12C36:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L12C3C:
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
        loop    L12C06
        cmp     dx, 1
        js      L12C16
        jmp     near ptr L12BE2
L12C73:
        and     dx, 7FFFh
L12C77:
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
L12C9B:
        lodsb
        cmp     al, 0E0h
        jae     L12CEF
        cmp     al, 0E8h
        jae     L12CB8
        stosb
        add     di, 4Fh
        loop    L12C9B
        cmp     dx, 1
        jns     L12C77
        jmp     near ptr L12C16
        db      1Fh, 7, 5Fh, 5Eh, 5Dh, 0CBh
L12CB8:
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
        loop    L12C9B
        cmp     dx, 1
        jns     L12C73
        jmp     near ptr L12C16
L12CEF:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        cmp     al, 0E8h
        jae     L12D12
L12CFD:
        stosb
        add     di, 4Fh
        loop    L12CFD
        pop     cx
        dec     cx
        loop    L12C9B
        cmp     dx, 1
        jns     L12D0F
        jmp     near ptr L12C16
L12D0F:
        jmp     near ptr L12C77
L12D12:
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
L12D2F:
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, 4Fh
        loop    L12D2F
        pop     ds
        pop     si
        pop     cx
        dec     cx
        dec     cx
        je      L12D48
        jmp     near ptr L12C9B
L12D48:
        cmp     dx, 1
        jns     L12D0F
        jmp     near ptr L12C16
        db      1Fh, 7, 5Fh, 5Eh, 5Dh, 0CBh
L12D56 LABEL BYTE
        db      0, 0
L12D58 LABEL BYTE
        db      0, 0
L12D5A LABEL BYTE
        db      0, 0
_FUN_12B6A ENDP

_FUN_12D5C PROC FAR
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
        mov     word ptr cs:L12D5A, ax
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
        cmp     dx, 0C000h
        jb      L12DD1
        sub     dx, 0C000h
        inc     ax
        inc     ax
        inc     ax
L12DD1:
        mov     word ptr cs:L12D56, ax
        mov     bx, 11h
        add     bx, di
        mov     bl, byte ptr [bx]
        xor     bh, bh
        mov     di, bx
        mov     si, dx
        mov     bx, ax
        mov     dl, byte ptr es:[0Ah]
        xor     dh, dh
        mov     word ptr cs:L12D58, dx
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
        je      L12E1B
        push    word ptr [bp+0Ah]
        push    word ptr [bp+8]
        push    word ptr [bp+6]
        call    far ptr _FUN_12F46
        add     sp, 6
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L12E1B:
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
        mov     bx, offset DGROUP:_g_78A0
        add     bx, ax
        mov     ah, byte ptr [bx]
        mov     bx, word ptr _g_760C
        mov     ds, bx
        mov     bx, word ptr cs:L12D5A
L12E57:
        push    di
        cmp     si, 0C000h
        jb      L12E61
        call    _FUN_12F1F
L12E61:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        lodsb
        cmp     al, 0FFh
        je      L12EA5
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        js      L12EB5
L12E76:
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
L12E9A:
        movsb
        add     di, 4Fh
        loop    L12E9A
        cmp     dx, 1
        jns     L12E76
L12EA5:
        pop     di
        dec     bx
        je      L12F19
        shl     ah, 1
        cmp     ah, 9
        js      L12EB3
        mov     ah, 1
        inc     di
L12EB3:
        jmp     short L12E57
L12EB5:
        and     dx, 7FFFh
L12EB9:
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
L12EDD:
        lodsb
        cmp     al, 0E0h
        jae     L12EEF
        stosb
        add     di, 4Fh
        loop    L12EDD
        cmp     dx, 1
        jns     L12EB9
        jmp     short L12EA5
L12EEF:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
L12EF9:
        stosb
        add     di, 4Fh
        loop    L12EF9
        pop     cx
        dec     cx
        loop    L12EDD
        cmp     dx, 1
        jns     L12EB9
        pop     di
        dec     bx
        je      L12F19
        shl     ah, 1
        cmp     ah, 9
        js      L12F16
        mov     ah, 1
        inc     di
L12F16:
        jmp     near ptr L12E57
L12F19:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_12D5C ENDP

_FUN_12F1F PROC NEAR
        push    bx
        mov     cx, ax
        mov     bx, word ptr cs:L12D56
        inc     bx
        inc     bx
        inc     bx
        mov     word ptr cs:L12D56, bx
        mov     dx, word ptr cs:L12D58
        push    dx
        push    bx
        call    _FUN_09720
        add     sp, 4
        sub     si, 0C000h
        mov     ax, cx
        pop     bx
        ret
_FUN_12F1F ENDP

_FUN_12F46 PROC FAR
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
        mov     bx, offset DGROUP:_g_78A0
        add     bx, ax
        mov     al, byte ptr [bx]
        mov     ah, al
        or      ah, cl
        mov     bx, word ptr _g_760C
        mov     ds, bx
        mov     bx, word ptr cs:L12D5A
L12F8D:
        push    di
        cmp     si, 0C000h
        jb      L12F97
        call    _FUN_12F1F
L12F97:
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
        je      L12FFB
        mov     dh, al
        lodsb
        mov     dl, al
        cmp     dh, 0
        jns     L12FC7
        jmp     near ptr L13054
L12FC7:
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
L12FEB:
        lodsb
        cmp     al, 0E8h
        jae     L1301D
        stosb
        add     di, 4Fh
        loop    L12FEB
        cmp     dx, 1
        jns     L12FC7
L12FFB:
        pop     di
        dec     bx
        je      L1301B
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L13016
        mov     cl, 0
        mov     ah, 1
        inc     di
L13016:
        or      ah, cl
        jmp     near ptr L12F8D
L1301B:
        pop     bp
        ret
L1301D:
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
        loop    L12FEB
        cmp     dx, 1
        js      L12FFB
        jmp     near ptr L12FC7
L13054:
        and     dx, 7FFFh
L13058:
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
L1307C:
        lodsb
        cmp     al, 0E0h
        jae     L130CC
        cmp     al, 0E8h
        jae     L13095
        stosb
        add     di, 4Fh
        loop    L1307C
        cmp     dx, 1
        jns     L13058
        jmp     near ptr L12FFB
        db      5Dh, 0CBh
L13095:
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
        loop    L1307C
        cmp     dx, 1
        jns     L13054
        jmp     near ptr L12FFB
L130CC:
        and     al, 1Fh
        inc     al
        push    cx
        mov     cl, al
        xor     ch, ch
        lodsb
        cmp     al, 0E8h
        jae     L130EF
L130DA:
        stosb
        add     di, 4Fh
        loop    L130DA
        pop     cx
        dec     cx
        loop    L1307C
        cmp     dx, 1
        jns     L130EC
        jmp     near ptr L12FFB
L130EC:
        jmp     near ptr L13058
L130EF:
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
L1310C:
        mov     al, byte ptr es:[di]
        mov     si, ax
        and     si, 0FFh
        movsb
        add     di, 4Fh
        loop    L1310C
        pop     ds
        pop     si
        pop     cx
        dec     cx
        dec     cx
        je      L13125
        jmp     near ptr L1307C
L13125:
        cmp     dx, 1
        jns     L130EC
        jmp     near ptr L12FFB
        db      5Dh, 0CBh
_FUN_12F46 ENDP

S12A60_TEXT ENDS
        END
