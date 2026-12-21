; Segment at file offset 0xDE20, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EC:WORD
        EXTRN   _g_E814:WORD
        EXTRN   _g_E816:WORD
        EXTRN   _g_E818:WORD
        EXTRN   _g_E81A:WORD
        EXTRN   _g_E820:WORD
        EXTRN   _g_E828:WORD
_DATA   ENDS

S0DE20_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S0DE20_TEXT, DS:DGROUP
        PUBLIC  _FUN_0DE88, _FUN_0DFCE, _FUN_0E042, _FUN_0E0B6, _FUN_0E165
        PUBLIC  _FUN_0E1E3, _FUN_0E26A, _FUN_0E2BF, _FUN_0E313

L0DE20 LABEL BYTE
        db      0, 0
L0DE22 LABEL BYTE
        db      0, 0
L0DE24 LABEL BYTE
        db      0, 0
L0DE26 LABEL BYTE
        db      0, 0
L0DE28 LABEL BYTE
        db      0, 0
L0DE2A LABEL BYTE
        db      0, 0
L0DE2C LABEL BYTE
        db      0, 0
L0DE2E LABEL BYTE
        db      0, 0
L0DE30 LABEL BYTE
        db      0, 0
L0DE32 LABEL BYTE
        db      0, 0
L0DE34 LABEL BYTE
        db      0, 0
L0DE36 LABEL BYTE
        db      0, 0
L0DE38 LABEL BYTE
        db      0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0
_FUN_0DE88 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+8]
        cmp     ax, 10h
        jb      L0DE9D
        mov     ax, 0
L0DE9D:
        mov     word ptr [bp-6], ax
        mov     ax, word ptr [bp+0Ah]
        cmp     ax, 10h
        jb      L0DEAB
        mov     ax, 0
L0DEAB:
        mov     word ptr [bp-8], ax
        mov     ax, word ptr [bp+0Ch]
        cmp     ax, 10h
        jb      L0DEB9
        mov     ax, 0
L0DEB9:
        mov     word ptr [bp-0Ah], ax
        mov     ax, word ptr [bp-8]
        mov     bx, word ptr [bp-0Ah]
        mov     cx, word ptr [bp+6]
        mov     word ptr cs:L0DE20, ax
        mov     word ptr cs:L0DE22, bx
        mov     word ptr cs:L0DE24, cx
        mov     ax, word ptr [bp+6]
        mov     word ptr _g_E81A, ax
        mov     ax, word ptr [bp-6]
        mov     word ptr _g_E818, ax
        mov     ax, word ptr [bp-8]
        mov     word ptr _g_E816, ax
        mov     ax, word ptr [bp-0Ah]
        mov     word ptr _g_E814, ax
        mov     ax, word ptr _g_E820
        mov     es, ax
        mov     di, 0
        mov     si, word ptr [bp-6]
        mov     ax, word ptr _g_E828
        mov     ds, ax
        and     si, 0Fh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     dx, si
        mov     cx, 8
        rep movsw
        mov     di, 14h
        mov     si, dx
        mov     cx, 8
        rep movsw
        mov     si, word ptr cs:L0DE20
        and     si, 0Fh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     cx, 8
        rep movsw
        mov     si, word ptr cs:L0DE22
        and     si, 0Fh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     cx, 8
        rep movsw
        mov     ax, es
        mov     ds, ax
        mov     di, 10h
        mov     si, word ptr cs:L0DE24
        shl     si, 1
        add     si, 16Ah
        movsw
        mov     di, 46h
        mov     si, word ptr cs:L0DE24
        shl     si, 1
        add     si, 18Ah
        lodsw
        stosw
        mov     di, 44h
        add     ax, word ptr ds:[10h]
        stosw
        mov     di, 48h
        mov     si, word ptr cs:L0DE24
        shl     si, 1
        add     si, 17Ah
        movsw
        mov     di, 12h
        mov     ax, 0
        stosw
        mov     di, 4Ah
        mov     si, word ptr cs:L0DE24
        mov     ax, si
        shl     si, 1
        add     si, ax
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, 19Ah
        mov     cx, 30h
        rep movsw
        mov     di, 0AAh
        mov     si, word ptr cs:L0DE24
        mov     ax, si
        shl     si, 1
        add     si, ax
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, 49Ah
        mov     cx, 60h
        rep movsw
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0DE88 ENDP

_FUN_0DFCE PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L0DE26, ax
        mov     bx, word ptr [bp+0Ah]
        xor     bh, bh
        cmp     bx, 20h
        js      L0E036
        cmp     bx, 7Eh
        jns     L0E036
        mov     ax, word ptr [bp+8]
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     ax, word ptr _g_E820
        mov     ds, ax
        sub     bx, 20h
        mov     dl, byte ptr [bx+4Ah]
        xor     dh, dh
        mov     ax, word ptr ds:[48h]
        add     ax, dx
        add     ax, word ptr cs:L0DE26
        mov     word ptr cs:L0DE2A, ax
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]
        mov     bx, word ptr cs:L0DE26
        call    far ptr _FUN_0E165
        mov     ax, word ptr cs:L0DE2A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L0E036:
        mov     ax, word ptr cs:L0DE26
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0DFCE ENDP

_FUN_0E042 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L0DE26, ax
        mov     bx, word ptr [bp+0Ah]
        xor     bh, bh
        cmp     bx, 20h
        js      L0E0AA
        cmp     bx, 7Eh
        jns     L0E0AA
        mov     ax, word ptr [bp+8]
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     ax, word ptr _g_E820
        mov     ds, ax
        sub     bx, 20h
        mov     dl, byte ptr [bx+4Ah]
        xor     dh, dh
        mov     ax, word ptr ds:[48h]
        add     ax, dx
        add     ax, word ptr cs:L0DE26
        mov     word ptr cs:L0DE2A, ax
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]
        mov     bx, word ptr cs:L0DE26
        call    far ptr _FUN_0E1E3
        mov     ax, word ptr cs:L0DE2A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L0E0AA:
        mov     ax, word ptr cs:L0DE26
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0E042 ENDP

_FUN_0E0B6 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L0DE2A, ax
        mov     ax, word ptr [bp+0Ch]
        mov     es, ax
        mov     ax, word ptr es:[2]
        mov     word ptr cs:L0DE28, ax
        mov     bx, word ptr [bp+0Ah]
        xor     bh, bh
        cmp     bx, 20h
        js      L0E159
        cmp     bx, 7Eh
        jns     L0E159
        mov     ax, word ptr [bp+6]
        mov     cx, word ptr cs:L0DE28
        mul     cx
        add     ax, word ptr [bp+8]
        mov     di, ax
        mov     ax, word ptr [bp+0Ch]
        inc     ax
        mov     es, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L0DE26, ax
        mov     ax, word ptr _g_E820
        mov     ds, ax
        sub     bx, 20h
        mov     dl, byte ptr [bx+4Ah]
        xor     dh, dh
        mov     ax, word ptr ds:[48h]
        add     ax, dx
        add     ax, word ptr cs:L0DE26
        mov     word ptr cs:L0DE2A, ax
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]
L0E120:
        mov     word ptr cs:L0DE2C, di
L0E125:
        lodsb
        cmp     al, 0
        jns     L0E135
        cmp     al, 80h
        je      L0E14C
        and     ax, 7Fh
        add     di, ax
        jmp     short L0E125
L0E135:
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        mov     al, byte ptr [bx]
        rep stosb
        jmp     short L0E125
L0E14C:
        mov     di, word ptr cs:L0DE2C
        add     di, word ptr cs:L0DE28
        dec     dx
        jne     L0E120
L0E159:
        mov     ax, word ptr cs:L0DE2A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_0E0B6 ENDP

_FUN_0E165 PROC FAR
        mov     word ptr cs:L0DE2E, dx
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     di, bx
        shr     di, 1
        shr     di, 1
        mov     ah, 1
        and     bx, 3
        je      L0E183
        mov     cx, bx
L0E17F:
        shl     ah, 1
        loop    L0E17F
L0E183:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
L0E18B:
        lodsb
        cmp     al, 0
        js      L0E1AB
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        mov     al, byte ptr [bx]
L0E1A3:
        stosb
        add     di, 4Fh
        loop    L0E1A3
        jmp     short L0E18B
L0E1AB:
        and     al, 7Fh
        je      L0E1C7
        mov     bl, al
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        add     di, bx
        jmp     short L0E18B
L0E1C7:
        mov     di, dx
        shl     ah, 1
        cmp     ah, 9
        js      L0E1D3
        mov     ah, 1
        inc     di
L0E1D3:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
        dec     word ptr cs:L0DE2E
        jne     L0E18B
        ret
_FUN_0E165 ENDP

_FUN_0E1E3 PROC FAR
        mov     word ptr cs:L0DE2E, dx
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     di, bx
        shr     di, 1
        shr     di, 1
        mov     ah, 1
        and     bx, 3
        je      L0E201
        mov     cx, bx
L0E1FD:
        shl     ah, 1
        loop    L0E1FD
L0E201:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
L0E209:
        lodsb
        cmp     al, 0
        js      L0E232
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        je      L0E22B
        mov     al, byte ptr [bx]
L0E223:
        stosb
        add     di, 4Fh
        loop    L0E223
        jmp     short L0E209
L0E22B:
        add     di, 50h
        loop    L0E223
        jmp     short L0E209
L0E232:
        and     al, 7Fh
        je      L0E24E
        mov     bl, al
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        add     di, bx
        jmp     short L0E209
L0E24E:
        mov     di, dx
        shl     ah, 1
        cmp     ah, 9
        js      L0E25A
        mov     ah, 1
        inc     di
L0E25A:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
        dec     word ptr cs:L0DE2E
        jne     L0E209
        ret
_FUN_0E1E3 ENDP

_FUN_0E26A PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     si, word ptr [bp+6]
        mov     ax, word ptr _g_E820
        mov     es, ax
        mov     bx, 48h
        mov     cx, word ptr es:[bx]
        mov     dx, 0
        mov     bh, 0
        mov     ah, 0
L0E286:
        lodsb
        sub     al, 20h
        js      L0E29B
        cmp     al, 5Eh
        jns     L0E286
        mov     bl, al
        mov     al, byte ptr es:[bx+4Ah]
        add     dx, ax
        add     dx, cx
        jmp     short L0E286
L0E29B:
        add     al, 20h
        je      L0E2B5
        cmp     al, 0Dh
        je      L0E2B5
        cmp     al, 14h
        je      L0E2B5
        cmp     al, 15h
        je      L0E2B5
        cmp     al, 19h
        je      L0E2B5
        cmp     al, 1Dh
        je      L0E2B5
        jmp     short L0E286
L0E2B5:
        mov     ax, dx
        sub     ax, cx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_0E26A ENDP

_FUN_0E2BF PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        push    ds
        mov     ax, word ptr [bp+8]
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _g_76EC
        mov     es, ax
        mov     bx, word ptr [bp+0Ah]
        mov     cx, word ptr [bp+0Ch]
        mov     ax, word ptr _g_E820
        mov     ds, ax
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]
        cmp     cx, 0
        je      L0E2F5
L0E2EE:
        lodsb
        cmp     al, 80h
        jne     L0E2EE
        loop    L0E2EE
L0E2F5:
        pop     ds
        mov     dx, word ptr [bp+0Eh]
        mov     bx, word ptr [bp+6]
        mov     ax, word ptr [bp+10h]
        mov     cx, word ptr [bp+12h]
        mov     di, word ptr _g_E820
        mov     ds, di
        call    far ptr _FUN_0E313
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_0E2BF ENDP

_FUN_0E313 PROC FAR
        mov     word ptr cs:L0DE30, ax
        mov     word ptr cs:L0DE32, cx
        sub     cx, ax
        mov     word ptr cs:L0DE34, cx
        mov     word ptr cs:L0DE2E, dx
        mov     ax, es
        mov     word ptr cs:L0DE36, ax
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     di, bx
        shr     di, 1
        shr     di, 1
        mov     ah, 1
        and     bx, 3
        je      L0E347
        mov     cx, bx
L0E343:
        shl     ah, 1
        loop    L0E343
L0E347:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
L0E34F:
        mov     bx, cs
        mov     es, bx
        mov     di, offset L0DE38
        mov     cx, word ptr cs:L0DE32
        mov     al, 0FFh
        rep stosb
        mov     di, offset L0DE38
L0E362:
        lodsb
        cmp     al, 0
        js      L0E3C5
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        mov     al, byte ptr [bx]
        rep stosb
        jmp     short L0E362
L0E37E:
        push    ds
        push    si
        mov     bx, word ptr cs:L0DE36
        mov     es, bx
        mov     di, dx
        mov     bx, cs
        mov     ds, bx
        mov     si, offset L0DE38
        add     si, word ptr cs:L0DE30
        mov     cx, word ptr cs:L0DE34
L0E39A:
        lodsb
        inc     di
        cmp     al, 0FFh
        je      L0E3A2
        dec     di
        stosb
L0E3A2:
        add     di, 4Fh
        loop    L0E39A
        mov     di, dx
        shl     ah, 1
        cmp     ah, 9
        js      L0E3B3
        mov     ah, 1
        inc     di
L0E3B3:
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
        pop     si
        pop     ds
        dec     word ptr cs:L0DE2E
        jne     L0E34F
        ret
L0E3C5:
        and     al, 7Fh
        je      L0E37E
        mov     cx, ax
        xor     ch, ch
        add     di, cx
        jmp     short L0E362
_FUN_0E313 ENDP

S0DE20_TEXT ENDS
        END
