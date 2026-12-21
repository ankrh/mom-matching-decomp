; Segment at file offset 0xB9C0, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EC:WORD
        EXTRN   _g_E7E4:WORD
        EXTRN   _g_E7E8:WORD
        EXTRN   _g_E7FA:WORD
        EXTRN   _g_76F0:WORD
        EXTRN   _g_76F4:WORD
        EXTRN   _g_76F8:WORD
        EXTRN   _g_76FC:WORD
        EXTRN   _g_773C:WORD
_DATA   ENDS

S0B9C0_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S0B9C0_TEXT, DS:DGROUP
        PUBLIC  _FUN_0B9E0, _FUN_0BAE4, _FUN_0BB1E, _FUN_0BC27, _FUN_0BD49
        PUBLIC  _FUN_0BD80, _FUN_0BE8D, _FUN_0BEC6, _FUN_0C0C3, _FUN_0C2F0
        PUBLIC  _FUN_0C3DA

L0B9CC LABEL BYTE
        db      0, 0
L0B9CE LABEL BYTE
        db      0, 0
L0B9D0 LABEL BYTE
        db      0, 0
L0B9D2 LABEL BYTE
        db      0, 0
L0B9D4 LABEL BYTE
        db      0, 0
L0B9D6 LABEL BYTE
        db      0, 0
L0B9D8 LABEL BYTE
        db      0, 0
L0B9DA LABEL BYTE
        db      0, 0
L0B9DC LABEL BYTE
        db      0, 0
L0B9DE LABEL BYTE
        db      0, 0
_FUN_0B9E0 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    ds
        push    di
        push    si
        push    es
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     ax, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+6]
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        cmp     ax, bx
        jne     L0BA4E
        mov     di, ax
        mov     si, offset DGROUP:_g_76F0
        mov     ax, word ptr [bp+6]
        and     ax, 3
        add     si, ax
        lodsb
        mov     bl, al
        mov     si, offset DGROUP:_g_76F4
        mov     ax, word ptr [bp+0Ah]
        and     ax, 3
        add     si, ax
        lodsb
        and     bl, al
        mov     dx, 3C5h
        mov     al, bl
        out     dx, al
        mov     ax, word ptr [bp+8]
        mov     dx, ax
        mov     cx, word ptr [bp+0Ch]
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     al, byte ptr [bp+0Eh]
L0BA40:
        stosb
        add     di, 4Fh
        loop    L0BA40
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
L0BA4E:
        mov     dx, word ptr [bp+0Ch]
        mov     bx, word ptr [bp+8]
        sub     dx, bx
        inc     dx
        mov     word ptr [bp-4], dx
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     di, word ptr [bp+6]
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, 3
        add     bx, offset DGROUP:_g_76F0
        mov     al, byte ptr [bx]
        mov     dx, 3C5h
        out     dx, al
        mov     cx, word ptr [bp-4]
        mov     al, byte ptr [bp+0Eh]
L0BA84:
        stosb
        add     di, 4Fh
        loop    L0BA84
        mov     di, word ptr [bp+0Ah]
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, 3
        add     bx, offset DGROUP:_g_76F4
        mov     al, byte ptr [bx]
        mov     dx, 3C5h
        out     dx, al
        mov     cx, word ptr [bp-4]
        mov     al, byte ptr [bp+0Eh]
L0BAA6:
        stosb
        add     di, 4Fh
        loop    L0BAA6
        mov     al, 0Fh
        mov     dx, 3C5h
        out     dx, al
        mov     bx, word ptr [bp+0Ah]
        shr     bx, 1
        shr     bx, 1
        mov     ax, word ptr [bp+6]
        shr     ax, 1
        shr     ax, 1
        sub     bx, ax
        dec     bx
        je      L0BADC
        mov     di, ax
        inc     di
        mov     dx, 50h
        sub     dx, bx
        mov     si, word ptr [bp-4]
        mov     al, byte ptr [bp+0Eh]
L0BAD3:
        mov     cx, bx
        rep stosb
        add     di, dx
        dec     si
        jne     L0BAD3
L0BADC:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_FUN_0B9E0 ENDP

_FUN_0BAE4 PROC FAR
        push    bp
        mov     bp, sp
        push    di
        push    es
        mov     bx, word ptr [bp+6]
        mov     di, bx
        shr     di, 1
        shr     di, 1
        and     bx, 3
        add     bx, offset DGROUP:_g_76F8
        mov     ah, byte ptr [bx]
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        mov     ax, word ptr [bp+8]
        mov     dx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     al, byte ptr [bp+0Ah]
        stosb
        pop     es
        pop     di
        pop     bp
        ret
_FUN_0BAE4 ENDP

_FUN_0BB1E PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        push    es
        push    ds
        push    si
        push    di
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     ax, word ptr [bp+0Ah]
        cmp     ax, word ptr [bp+6]
        jns     L0BB4D
        mov     si, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr [bp+0Ah], ax
        mov     word ptr [bp+6], si
        mov     si, word ptr [bp+0Ch]
        mov     ax, word ptr [bp+8]
        mov     word ptr [bp+0Ch], ax
        mov     word ptr [bp+8], si
L0BB4D:
        mov     ax, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        mov     cx, word ptr [bp+0Ah]
        mov     dx, word ptr [bp+0Ch]
        sub     cx, ax
        sub     dx, bx
        mov     word ptr [bp-8], 5
        jns     L0BB6B
        neg     dx
        mov     word ptr [bp-8], 0FFFBh
L0BB6B:
        cmp     cx, dx
        jns     L0BB8F
        inc     dx
        mov     word ptr [bp-4], dx
        mov     word ptr [bp-2], 100h
        dec     dx
        je      L0BBA8
        mov     bx, dx
        mov     ah, cl
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr [bp-6], ax
        jmp     short L0BBA8
        db      90h
L0BB8F:
        inc     cx
        mov     word ptr [bp-4], cx
        dec     cx
        je      L0BBA8
        mov     word ptr [bp-6], 100h
        mov     ah, dl
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr [bp-2], ax
L0BBA8:
        mov     bx, word ptr [bp+8]
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     cx, word ptr [bp+6]
        mov     ax, cx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        and     cx, 3
        mov     ax, 1
        shl     ax, cl
        mov     ah, al
        mov     al, byte ptr [bp+0Eh]
        mov     bx, 80h
        mov     cx, 80h
        mov     si, ax
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        mov     ax, si
        jmp     short L0BC17
        db      90h
L0BBE8:
        add     bx, word ptr [bp-6]
        cmp     bh, 0
        je      L0BC06
        xor     bh, bh
        shl     ah, 1
        cmp     ah, 9
        js      L0BBFC
        mov     ah, 1
        inc     di
L0BBFC:
        mov     si, ax
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     ax, si
L0BC06:
        add     cx, word ptr [bp-2]
        cmp     ch, 0
        je      L0BC17
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr [bp-8]
        mov     es, dx
L0BC17:
        mov     byte ptr es:[di], al
        dec     word ptr [bp-4]
        jne     L0BBE8
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0BB1E ENDP

_FUN_0BC27 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ch
        push    es
        push    ds
        push    si
        push    di
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     ax, word ptr [bp+0Ah]
        cmp     ax, word ptr [bp+6]
        jns     L0BC56
        mov     si, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr [bp+0Ah], ax
        mov     word ptr [bp+6], si
        mov     si, word ptr [bp+0Ch]
        mov     ax, word ptr [bp+8]
        mov     word ptr [bp+0Ch], ax
        mov     word ptr [bp+8], si
L0BC56:
        mov     ax, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        mov     cx, word ptr [bp+0Ah]
        mov     dx, word ptr [bp+0Ch]
        sub     cx, ax
        sub     dx, bx
        mov     word ptr [bp-8], 5
        jns     L0BC74
        neg     dx
        mov     word ptr [bp-8], 0FFFBh
L0BC74:
        cmp     cx, dx
        jns     L0BC98
        inc     dx
        mov     word ptr [bp-4], dx
        mov     word ptr [bp-2], 100h
        dec     dx
        je      L0BCB1
        mov     bx, dx
        mov     ah, cl
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr [bp-6], ax
        jmp     short L0BCB1
        db      90h
L0BC98:
        inc     cx
        mov     word ptr [bp-4], cx
        dec     cx
        je      L0BCB1
        mov     word ptr [bp-6], 100h
        mov     ah, dl
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr [bp-2], ax
L0BCB1:
        mov     ax, word ptr [bp+0Eh]
        mov     si, ax
        add     si, word ptr [bp+12h]
        add     ax, word ptr [bp+10h]
        mov     word ptr [bp-0Ch], ax
        mov     bx, word ptr [bp+8]
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     cx, word ptr [bp+6]
        mov     ax, cx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        and     cx, 3
        mov     ax, 1
        shl     ax, cl
        mov     ah, al
        mov     bx, 80h
        mov     cx, 80h
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        jmp     short L0BD1F
        db      90h
L0BCF4:
        add     bx, word ptr [bp-6]
        cmp     bh, 0
        je      L0BD0E
        xor     bh, bh
        shl     ah, 1
        cmp     ah, 9
        js      L0BD08
        mov     ah, 1
        inc     di
L0BD08:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
L0BD0E:
        add     cx, word ptr [bp-2]
        cmp     ch, 0
        je      L0BD1F
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr [bp-8]
        mov     es, dx
L0BD1F:
        lodsb
        cmp     al, 0
        je      L0BD27
        mov     byte ptr es:[di], al
L0BD27:
        cmp     si, word ptr [bp-0Ch]
        je      L0BD39
        dec     word ptr [bp-4]
        jne     L0BCF4
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L0BD39:
        mov     si, word ptr [bp+0Eh]
        dec     word ptr [bp-4]
        jne     L0BCF4
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0BC27 ENDP

_FUN_0BD49 PROC FAR
        push    es
        mov     ax, ds
        mov     es, ax
        mov     di, offset DGROUP:_g_76FC
        cmp     dx, 100h
        jb      L0BD68
        mov     si, dx
        mov     cx, bx
        rep movsb
        dec     si
        mov     cx, bx
L0BD60:
        movsb
        sub     si, 2
        loop    L0BD60
        pop     es
        ret
L0BD68:
        mov     al, dl
        mov     cx, bx
L0BD6C:
        stosb
        inc     al
        loop    L0BD6C
        dec     al
        dec     si
        mov     cx, bx
L0BD76:
        stosb
        sub     si, 2
        dec     al
        loop    L0BD76
        pop     es
        ret
_FUN_0BD49 ENDP

_FUN_0BD80 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 14h
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+10h]
        shl     ax, 1
        mov     word ptr [bp-14h], ax
        mov     ax, word ptr [bp+14h]
        xor     ah, ah
        mov     word ptr [bp-12h], ax
        mov     bx, word ptr [bp+10h]
        mov     dx, word ptr [bp+0Eh]
        call    _FUN_0BD49
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     bx, word ptr [bp+0Ah]
        sub     bx, word ptr [bp+6]
        inc     bx
        mov     cx, 80h
        mov     ax, word ptr [bp+10h]
        mul     cx
        mov     cx, word ptr [bp+12h]
        mul     cx
        div     bx
        mov     word ptr [bp-2], ax
        mov     bx, word ptr [bp+0Ch]
        sub     bx, word ptr [bp+8]
        inc     bx
        mov     cx, 80h
        mov     ax, word ptr [bp+10h]
        mul     cx
        mov     cx, word ptr [bp+12h]
        mul     cx
        div     bx
        mov     word ptr [bp-4], ax
        mov     word ptr [bp-6], 0
        mov     ax, word ptr [bp+0Ah]
        sub     ax, word ptr [bp+6]
        inc     ax
        mov     word ptr [bp-0Ch], ax
        mov     ax, word ptr [bp+0Ch]
        sub     ax, word ptr [bp+8]
        inc     ax
        mov     word ptr [bp-0Ah], ax
        mov     ax, word ptr [bp+8]
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     cx, word ptr [bp+6]
        mov     bx, cx
        shr     bx, 1
        shr     bx, 1
        mov     word ptr [bp-10h], bx
        mov     al, 1
        and     cx, 3
        je      L0BE1B
        shl     al, cl
L0BE1B:
        xor     ah, ah
        mov     word ptr [bp-0Eh], ax
        mov     bx, offset DGROUP:_g_76FC
        jmp     short L0BE34
        db      90h
L0BE26:
        mov     al, byte ptr [bp-0Eh]
        shl     al, 1
        cmp     al, 9
        js      L0BE34
        mov     al, 1
        inc     word ptr [bp-10h]
L0BE34:
        mov     byte ptr [bp-0Eh], al
        mov     di, word ptr [bp-10h]
        mov     dx, 3C5h
        out     dx, al
        mov     ax, word ptr [bp-6]
        add     ax, word ptr [bp-2]
        mov     word ptr [bp-6], ax
        mov     word ptr [bp-8], ax
        mov     cx, word ptr [bp-0Ah]
L0BE4D:
        mov     dx, word ptr [bp-8]
        add     dx, word ptr [bp-4]
        mov     word ptr [bp-8], dx
        mov     si, word ptr [bp-12h]
        inc     byte ptr [bp-12h]
        add     si, offset DGROUP:_g_773C
        lodsb
        xor     ah, ah
        shl     ax, 1
        add     dx, ax
        mov     al, dh
        and     ax, 3Fh
L0BE6C:
        cmp     ax, word ptr [bp-14h]
        js      L0BE76
        sub     ax, word ptr [bp-14h]
        jmp     short L0BE6C
L0BE76:
        add     ax, bx
        mov     si, ax
        movsb
        add     di, 4Fh
        loop    L0BE4D
        dec     word ptr [bp-0Ch]
        jne     L0BE26
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0BD80 ENDP

_FUN_0BE8D PROC FAR
        push    bx
        push    cx
        push    dx
        cmp     ax, 0
        je      L0BEC0
L0BE95:
        mov     cx, 8
L0BE98:
        mov     dx, ax
        mov     bx, ax
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        shr     bx, 1
        xor     ax, bx
        shr     bx, 1
        xor     al, bh
        shr     ax, 1
        rcr     dx, 1
        mov     ax, dx
        loop    L0BE98
        pop     dx
        pop     cx
        pop     bx
        ret
L0BEC0:
        mov     ax, 35C8h
        jmp     short L0BE95
        db      0CBh
_FUN_0BE8D ENDP

_FUN_0BEC6 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        mov     ax, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+6]
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        sub     ax, bx
        inc     ax
        mov     word ptr cs:L0B9D0, ax
        mov     word ptr cs:L0B9D4, ax
        mov     word ptr cs:L0B9D8, ax
        mov     word ptr cs:L0B9DC, ax
        mov     bx, word ptr [bp+6]
        mov     ax, bx
        shr     ax, 1
        shr     ax, 1
        mov     word ptr cs:L0B9CE, ax
        mov     word ptr cs:L0B9D2, ax
        mov     word ptr cs:L0B9D6, ax
        mov     word ptr cs:L0B9DA, ax
        and     bx, 3
        cmp     bx, 0
        je      L0BF37
        cmp     bx, 1
        je      L0BF2D
        cmp     bx, 2
        je      L0BF23
        inc     word ptr cs:L0B9D6
        dec     word ptr cs:L0B9D8
L0BF23:
        inc     word ptr cs:L0B9D2
        dec     word ptr cs:L0B9D4
L0BF2D:
        inc     word ptr cs:L0B9CE
        dec     word ptr cs:L0B9D0
L0BF37:
        mov     bx, word ptr [bp+0Ah]
        and     bx, 3
        cmp     bx, 3
        je      L0BF5B
        cmp     bx, 2
        je      L0BF56
        cmp     bx, 1
        je      L0BF51
        dec     word ptr cs:L0B9D4
L0BF51:
        dec     word ptr cs:L0B9D8
L0BF56:
        dec     word ptr cs:L0B9DC
L0BF5B:
        mov     ax, word ptr [bp+8]
        mov     dx, ax
        mov     cx, word ptr [bp+0Ch]
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     dx, word ptr [bp+0Ch]
        mov     bx, word ptr [bp+8]
        sub     dx, bx
        inc     dx
        mov     word ptr cs:L0B9CC, dx
        mov     ax, word ptr [bp+0Eh]
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        add     ax, word ptr _g_E7E4
        mov     ds, ax
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 1
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 0
        out     dx, al
        mov     di, word ptr cs:L0B9CE
        mov     si, di
        mov     dx, word ptr cs:L0B9D0
        cmp     dx, 0
        jbe     L0BFDB
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0BFC0:
        mov     cx, dx
L0BFC2:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0BFC2
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0BFC0
L0BFDB:
        mov     ax, word ptr cs:L0B9D4
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 2
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 1
        out     dx, al
        mov     di, word ptr cs:L0B9D2
        mov     si, di
        mov     dx, word ptr cs:L0B9D4
        cmp     dx, 0
        jbe     L0C029
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C00E:
        mov     cx, dx
L0C010:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C010
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C00E
L0C029:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 4
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 2
        out     dx, al
        mov     di, word ptr cs:L0B9D6
        mov     si, di
        mov     dx, word ptr cs:L0B9D8
        cmp     dx, 0
        jbe     L0C073
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C058:
        mov     cx, dx
L0C05A:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C05A
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C058
L0C073:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 8
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 3
        out     dx, al
        mov     di, word ptr cs:L0B9DA
        mov     si, di
        mov     dx, word ptr cs:L0B9DC
        cmp     dx, 0
        jbe     L0C0BD
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C0A2:
        mov     cx, dx
L0C0A4:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C0A4
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C0A2
L0C0BD:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_FUN_0BEC6 ENDP

_FUN_0C0C3 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    di
        push    si
        push    es
        push    ds
        mov     dx, word ptr [bp+0Eh]
        mov     si, 0
        mov     ax, word ptr _g_E7FA
        mov     es, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     di, 0
        mov     cx, 100h
        xor     ah, ah
L0C0E3:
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
        loop    L0C0E3
        pop     ds
        mov     ax, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+6]
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        sub     ax, bx
        inc     ax
        mov     word ptr cs:L0B9D0, ax
        mov     word ptr cs:L0B9D4, ax
        mov     word ptr cs:L0B9D8, ax
        mov     word ptr cs:L0B9DC, ax
        mov     bx, word ptr [bp+6]
        mov     ax, bx
        shr     ax, 1
        shr     ax, 1
        mov     word ptr cs:L0B9CE, ax
        mov     word ptr cs:L0B9D2, ax
        mov     word ptr cs:L0B9D6, ax
        mov     word ptr cs:L0B9DA, ax
        and     bx, 3
        cmp     bx, 0
        je      L0C170
        cmp     bx, 1
        je      L0C166
        cmp     bx, 2
        je      L0C15C
        inc     word ptr cs:L0B9D6
        dec     word ptr cs:L0B9D8
L0C15C:
        inc     word ptr cs:L0B9D2
        dec     word ptr cs:L0B9D4
L0C166:
        inc     word ptr cs:L0B9CE
        dec     word ptr cs:L0B9D0
L0C170:
        mov     bx, word ptr [bp+0Ah]
        and     bx, 3
        cmp     bx, 3
        je      L0C194
        cmp     bx, 2
        je      L0C18F
        cmp     bx, 1
        je      L0C18A
        dec     word ptr cs:L0B9D4
L0C18A:
        dec     word ptr cs:L0B9D8
L0C18F:
        dec     word ptr cs:L0B9DC
L0C194:
        mov     ax, word ptr [bp+8]
        mov     dx, ax
        mov     cx, word ptr [bp+0Ch]
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     dx, word ptr [bp+0Ch]
        mov     bx, word ptr [bp+8]
        sub     dx, bx
        inc     dx
        mov     word ptr cs:L0B9CC, dx
        mov     ax, word ptr _g_E7FA
        mov     ds, ax
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 1
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 0
        out     dx, al
        mov     di, word ptr cs:L0B9CE
        mov     si, di
        mov     dx, word ptr cs:L0B9D0
        cmp     dx, 0
        jbe     L0C208
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C1ED:
        mov     cx, dx
L0C1EF:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C1EF
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C1ED
L0C208:
        mov     ax, word ptr cs:L0B9D4
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 2
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 1
        out     dx, al
        mov     di, word ptr cs:L0B9D2
        mov     si, di
        mov     dx, word ptr cs:L0B9D4
        cmp     dx, 0
        jbe     L0C256
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C23B:
        mov     cx, dx
L0C23D:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C23D
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C23B
L0C256:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 4
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 2
        out     dx, al
        mov     di, word ptr cs:L0B9D6
        mov     si, di
        mov     dx, word ptr cs:L0B9D8
        cmp     dx, 0
        jbe     L0C2A0
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C285:
        mov     cx, dx
L0C287:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C287
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C285
L0C2A0:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, 8
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, 3
        out     dx, al
        mov     di, word ptr cs:L0B9DA
        mov     si, di
        mov     dx, word ptr cs:L0B9DC
        cmp     dx, 0
        jbe     L0C2EA
        xor     bh, bh
        mov     ax, word ptr cs:L0B9CC
        mov     word ptr cs:L0B9DE, ax
L0C2CF:
        mov     cx, dx
L0C2D1:
        mov     bl, byte ptr es:[si]
        mov     al, byte ptr [bx]
        stosb
        inc     si
        loop    L0C2D1
        mov     ax, 50h
        sub     ax, dx
        add     si, ax
        add     di, ax
        dec     word ptr cs:L0B9DE
        jne     L0C2CF
L0C2EA:
        pop     es
        pop     si
        pop     di
        pop     ds
        pop     bp
        ret
_FUN_0C0C3 ENDP

_FUN_0C2F0 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 16h
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+10h]
        shl     ax, 1
        mov     word ptr [bp-16h], ax
        mov     ax, word ptr [bp+14h]
        xor     ah, ah
        mov     word ptr [bp-12h], ax
        mov     bx, word ptr [bp+10h]
        mov     dx, word ptr [bp+0Eh]
        call    _FUN_0BD49
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     bx, word ptr [bp+0Ah]
        sub     bx, word ptr [bp+6]
        inc     bx
        mov     cx, 100h
        mov     ax, word ptr [bp+10h]
        mul     cx
        mov     cx, word ptr [bp+12h]
        mul     cx
        div     bx
        mov     word ptr [bp-2], ax
        mov     word ptr [bp-6], 0
        mov     ax, word ptr [bp+0Ah]
        sub     ax, word ptr [bp+6]
        inc     ax
        mov     word ptr [bp-0Ch], ax
        mov     ax, word ptr [bp+0Ch]
        sub     ax, word ptr [bp+8]
        inc     ax
        mov     word ptr [bp-0Ah], ax
        mov     ax, word ptr [bp+8]
        mov     bx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     cx, word ptr [bp+6]
        mov     bx, cx
        shr     bx, 1
        shr     bx, 1
        mov     word ptr [bp-10h], bx
        mov     al, 1
        and     cx, 3
        je      L0C372
        shl     al, cl
L0C372:
        xor     ah, ah
        mov     word ptr [bp-0Eh], ax
        mov     bx, offset DGROUP:_g_76FC
        jmp     short L0C38B
        db      90h
L0C37D:
        mov     al, byte ptr [bp-0Eh]
        shl     al, 1
        cmp     al, 9
        js      L0C38B
        mov     al, 1
        inc     word ptr [bp-10h]
L0C38B:
        mov     byte ptr [bp-0Eh], al
        mov     di, word ptr [bp-10h]
        mov     dx, 3C5h
        out     dx, al
        mov     ax, word ptr [bp-6]
        add     ax, word ptr [bp-2]
        mov     word ptr [bp-6], ax
        mov     dx, ax
        mov     cx, word ptr [bp-0Ah]
L0C3A3:
        mov     si, word ptr [bp-12h]
        inc     byte ptr [bp-12h]
        add     si, offset DGROUP:_g_773C
        lodsb
        xor     ah, ah
        shl     ax, 1
        add     ax, dx
        mov     al, ah
        and     ax, 3Fh
L0C3B9:
        cmp     ax, word ptr [bp-16h]
        js      L0C3C3
        sub     ax, word ptr [bp-16h]
        jmp     short L0C3B9
L0C3C3:
        add     ax, bx
        mov     si, ax
        movsb
        add     di, 4Fh
        loop    L0C3A3
        dec     word ptr [bp-0Ch]
        jne     L0C37D
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0C2F0 ENDP

_FUN_0C3DA PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ch
        push    ds
        push    di
        push    si
        push    es
        mov     ax, word ptr [bp+14h]
        call    _FUN_0BE8D
        mov     word ptr [bp-6], ax
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     ax, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+6]
        shr     ax, 1
        shr     ax, 1
        shr     bx, 1
        shr     bx, 1
        cmp     ax, bx
        jne     L0C452
        mov     di, ax
        mov     si, offset DGROUP:_g_76F0
        mov     ax, word ptr [bp+6]
        and     ax, 3
        add     si, ax
        lodsb
        mov     bl, al
        mov     si, offset DGROUP:_g_76F4
        mov     ax, word ptr [bp+0Ah]
        and     ax, 3
        add     si, ax
        lodsb
        and     bl, al
        mov     dx, 3C5h
        mov     al, bl
        out     dx, al
        mov     ax, word ptr [bp+8]
        mov     dx, ax
        mov     cx, word ptr [bp+0Ch]
        inc     cx
        sub     cx, ax
        shl     dx, 1
        shl     dx, 1
        add     ax, dx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     al, byte ptr [bp+0Eh]
L0C444:
        stosb
        add     di, 4Fh
        loop    L0C444
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
L0C452:
        mov     dx, word ptr [bp+0Ch]
        mov     bx, word ptr [bp+8]
        sub     dx, bx
        inc     dx
        mov     word ptr [bp-4], dx
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     di, word ptr [bp+6]
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, 3
        add     bx, offset DGROUP:_g_76F0
        mov     ah, byte ptr [bx]
        mov     bl, byte ptr [bp-6]
        xor     bh, bh
        mov     cx, word ptr [bp-4]
        mov     dx, 3C5h
L0C489:
        mov     al, ah
        out     dx, al
        mov     al, byte ptr [bp+0Eh]
        stosb
        dec     di
        mov     al, byte ptr _g_773C[bx]
        and     al, ah
        out     dx, al
        mov     al, byte ptr [bp+10h]
        stosb
        add     di, 4Fh
        inc     bl
        loop    L0C489
        mov     ax, word ptr [bp-6]
        call    _FUN_0BE8D
        mov     word ptr [bp-6], ax
        mov     di, word ptr [bp+0Ah]
        mov     bx, di
        shr     di, 1
        shr     di, 1
        and     bx, 3
        add     bx, offset DGROUP:_g_76F4
        mov     ah, byte ptr [bx]
        mov     bl, byte ptr [bp-6]
        xor     bh, bh
        mov     cx, word ptr [bp-4]
        mov     dx, 3C5h
L0C4CA:
        mov     al, ah
        out     dx, al
        mov     al, byte ptr [bp+0Eh]
        stosb
        dec     di
        mov     al, byte ptr _g_773C[bx]
        and     al, ah
        out     dx, al
        mov     al, byte ptr [bp+10h]
        stosb
        add     di, 4Fh
        inc     bl
        loop    L0C4CA
        mov     ax, word ptr [bp-6]
        call    _FUN_0BE8D
        mov     word ptr [bp-6], ax
        mov     bx, word ptr [bp+0Ah]
        shr     bx, 1
        shr     bx, 1
        mov     ax, word ptr [bp+6]
        shr     ax, 1
        shr     ax, 1
        sub     bx, ax
        dec     bx
        je      L0C546
        mov     di, ax
        inc     di
        mov     dx, 50h
        sub     dx, bx
        mov     word ptr [bp-0Ah], dx
        mov     word ptr [bp-0Ch], bx
        mov     bl, byte ptr [bp-6]
        xor     bh, bh
        mov     si, word ptr [bp-4]
        mov     dx, 3C5h
L0C51A:
        mov     cx, word ptr [bp-0Ch]
L0C51D:
        mov     al, 0Fh
        out     dx, al
        mov     al, byte ptr [bp+0Eh]
        stosb
        dec     di
        mov     al, byte ptr _g_773C[bx]
        and     al, 0Fh
        out     dx, al
        mov     al, byte ptr [bp+10h]
        stosb
        inc     bl
        loop    L0C51D
        add     di, word ptr [bp-0Ah]
        mov     ax, word ptr [bp-6]
        call    _FUN_0BE8D
        mov     word ptr [bp-6], ax
        mov     bl, al
        dec     si
        jne     L0C51A
L0C546:
        pop     es
        pop     si
        pop     di
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_FUN_0C3DA ENDP

S0B9C0_TEXT ENDS
        END
