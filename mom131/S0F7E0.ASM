; Segment at file offset 0xF7E0, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_000B:BYTE
        EXTRN   _g_000C:WORD
        EXTRN   _g_E7E4:WORD
        EXTRN   _g_E7E8:WORD
_DATA   ENDS

S0F7E0_TEXT SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:S0F7E0_TEXT, DS:DGROUP
        PUBLIC  _FUN_0F818, _FUN_0F878, _FUN_0F95C, _FUN_0FA92, _FUN_0FB64
        PUBLIC  _FUN_0FBF9, _FUN_0FE29

        db      0
L0F7EC LABEL BYTE
        db      0, 0
L0F7EE LABEL BYTE
        db      0, 0
L0F7F0 LABEL BYTE
        db      0, 0
L0F7F2 LABEL BYTE
        db      0, 0
L0F7F4 LABEL BYTE
        db      0, 0
L0F7F6 LABEL BYTE
        db      0, 0
L0F7F8 LABEL BYTE
        db      0, 0
L0F7FA LABEL BYTE
        db      0, 0
L0F7FC LABEL BYTE
        db      0, 0
L0F7FE LABEL BYTE
        db      0, 0
L0F800 LABEL BYTE
        db      0, 0
L0F802 LABEL BYTE
        db      0, 0
L0F804 LABEL BYTE
        db      0, 0
L0F806 LABEL BYTE
        db      0, 0
L0F808 LABEL BYTE
        db      0, 0
L0F80A LABEL BYTE
        db      0, 0
L0F80C LABEL BYTE
        db      0, 0
L0F80E LABEL BYTE
        db      0, 0
L0F810 LABEL BYTE
        db      0, 0
L0F812 LABEL BYTE
        db      0, 0
L0F814 LABEL BYTE
        db      0, 0
L0F816 LABEL BYTE
        db      0, 0
_FUN_0F818 PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     si, 0
        mov     bx, 0
        mov     di, 300h
        mov     cx, 0
L0F82D:
        cmp     cx, 0
        jne     L0F842
        mov     dx, 3DAh
        mov     cx, 80h
L0F838:
        in      al, dx
        and     al, 8
        jne     L0F838
L0F83D:
        in      al, dx
        and     al, 8
        je      L0F83D
L0F842:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0F85D
        mov     dx, 3C8h
        sub     si, 3
        cli
        mov     al, bl
        out     dx, al
        inc     dx
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        dec     cx
        sti
L0F85D:
        inc     di
        inc     bx
        cmp     bh, 0
        je      L0F82D
        mov     ax, ds
        mov     es, ax
        mov     di, 300h
        mov     cx, 80h
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_0F818 ENDP

_FUN_0F878 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 64h
        sub     ax, word ptr [bp+6]
        jbe     L0F900
        cmp     ax, 64h
        jns     L0F8F6
        mov     bx, 100h
        mul     bx
        mov     bx, 64h
        div     bx
        mov     dx, word ptr _g_E7E8
        mov     ds, dx
        mov     si, 0
        mov     bl, al
        mov     bh, 0
        mov     di, 300h
        mov     cx, 0
L0F8A9:
        cmp     cx, 0
        jne     L0F8BE
        mov     dx, 3DAh
        mov     cx, 80h
L0F8B4:
        in      al, dx
        and     al, 8
        jne     L0F8B4
L0F8B9:
        in      al, dx
        and     al, 8
        je      L0F8B9
L0F8BE:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0F8E5
        mov     dx, 3C8h
        sub     si, 3
        cli
        mov     al, bh
        out     dx, al
        inc     dx
        lodsb
        mul     bl
        mov     al, ah
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        out     dx, al
        sti
        dec     cx
L0F8E5:
        inc     di
        inc     bh
        cmp     bh, 0
        jne     L0F8A9
        jmp     short L0F947
        db      90h, 1Fh, 7, 5Fh, 5Eh, 5Dh, 0CBh
L0F8F6:
        call    _FUN_0F818
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L0F900:
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     si, 0
        mov     bx, 0
        mov     di, 300h
        mov     cx, 0
L0F911:
        cmp     cx, 0
        jne     L0F926
        mov     dx, 3DAh
        mov     cx, 80h
L0F91C:
        in      al, dx
        and     al, 8
        jne     L0F91C
L0F921:
        in      al, dx
        and     al, 8
        je      L0F921
L0F926:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0F940
        mov     dx, 3C8h
        sub     si, 3
        cli
        mov     al, bl
        out     dx, al
        inc     dx
        xor     al, al
        out     dx, al
        out     dx, al
        out     dx, al
        sti
        dec     cx
L0F940:
        inc     di
        inc     bx
        cmp     bh, 0
        je      L0F911
L0F947:
        mov     ax, ds
        mov     es, ax
        mov     di, 300h
        mov     cx, 80h
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0F878 ENDP

_FUN_0F95C PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, 64h
        sub     ax, word ptr [bp+6]
        ja      L0F96E
        jmp     near ptr L0FA2F
L0F96E:
        cmp     ax, 64h
        js      L0F976
        jmp     near ptr L0FA25
L0F976:
        mov     bx, 100h
        mul     bx
        mov     bx, 64h
        div     bx
        mov     word ptr cs:L0F80E, ax
        mov     ax, word ptr [bp+6]
        mov     bx, 100h
        mul     bx
        mov     bx, 64h
        div     bx
        mov     bx, ax
        mov     ax, word ptr [bp+8]
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs:L0F7EC, ax
        mov     ax, word ptr [bp+0Ah]
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs:L0F7F0, ax
        mov     ax, word ptr [bp+0Ch]
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs:L0F7EE, ax
        mov     si, 3
        mov     bx, word ptr cs:L0F80E
        mov     bh, 1
        mov     di, 303h
        mov     cx, 0
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
L0F9CF:
        cmp     cx, 0
        jne     L0F9E4
        mov     dx, 3DAh
        mov     cx, 80h
L0F9DA:
        in      al, dx
        and     al, 8
        jne     L0F9DA
L0F9DF:
        in      al, dx
        and     al, 8
        je      L0F9DF
L0F9E4:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0FA1A
        mov     dx, 3C8h
        sub     si, 3
        cli
        mov     al, bh
        out     dx, al
        inc     dx
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs:L0F7EC
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs:L0F7F0
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs:L0F7EE
        out     dx, al
        sti
        dec     cx
L0FA1A:
        inc     di
        inc     bh
        cmp     bh, 0
        jne     L0F9CF
        jmp     short L0FA7D
        db      90h
L0FA25:
        call    _FUN_0F818
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L0FA2F:
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     bx, 0
        mov     di, 300h
        mov     cx, 0
L0FA3D:
        cmp     cx, 0
        jne     L0FA52
        mov     dx, 3DAh
        mov     cx, 80h
L0FA48:
        in      al, dx
        and     al, 8
        jne     L0FA48
L0FA4D:
        in      al, dx
        and     al, 8
        je      L0FA4D
L0FA52:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0FA76
        mov     dx, 3C8h
        sub     si, 3
        cli
        mov     al, bl
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L0F7EC
        out     dx, al
        mov     al, byte ptr cs:L0F7F0
        out     dx, al
        mov     al, byte ptr cs:L0F7EE
        out     dx, al
        sti
        dec     cx
L0FA76:
        inc     di
        inc     bx
        cmp     bh, 0
        je      L0FA3D
L0FA7D:
        mov     ax, ds
        mov     es, ax
        mov     di, 300h
        mov     cx, 80h
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0F95C ENDP

_FUN_0FA92 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     dx, 0
        mov     ax, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+8]
        div     bx
        mov     word ptr [bp+0Ah], dx
        add     dx, word ptr [bp+6]
        mov     word ptr cs:L0F7F2, dx
        mov     ax, word ptr [bp+8]
        sub     ax, word ptr [bp+0Ah]
        mov     word ptr cs:L0F7F4, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L0F7F6, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L0F7F8, ax
        mov     ax, word ptr [bp+0Ah]
        mov     word ptr cs:L0F7FA, ax
        mov     ax, word ptr [bp+8]
        sub     ax, word ptr [bp+0Ah]
        add     ax, word ptr [bp+6]
        mov     word ptr cs:L0F7FC, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     si, word ptr cs:L0F7F6
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bx, word ptr cs:L0F7F2
        mov     cx, word ptr cs:L0F7F4
        mov     dx, 3DAh
L0FAF8:
        in      al, dx
        and     al, 8
        jne     L0FAF8
L0FAFD:
        in      al, dx
        and     al, 8
        je      L0FAFD
        mov     dx, 3C8h
L0FB05:
        cli
        mov     al, bl
        out     dx, al
        inc     dx
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        sti
        dec     dx
        inc     bx
        loop    L0FB05
        mov     si, word ptr cs:L0F7FC
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bx, word ptr cs:L0F7F8
        mov     cx, word ptr cs:L0F7FA
        cmp     cx, 0
        je      L0FB4F
        mov     dx, 3DAh
L0FB32:
        in      al, dx
        and     al, 8
        jne     L0FB32
L0FB37:
        in      al, dx
        and     al, 8
        je      L0FB37
        mov     dx, 3C8h
L0FB3F:
        cli
        mov     al, bl
        out     dx, al
        inc     dx
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        sti
        dec     dx
        inc     bx
        loop    L0FB3F
L0FB4F:
        mov     ax, ds
        mov     es, ax
        mov     di, 300h
        mov     cx, 80h
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0FA92 ENDP

_FUN_0FB64 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     dx, 0
        mov     ax, word ptr [bp+0Ah]
        mov     bx, word ptr [bp+8]
        shl     bx, 1
        div     bx
        mov     word ptr [bp+0Ah], dx
        mov     word ptr cs:L0F802, dx
        mov     bx, word ptr [bp+6]
        mov     word ptr cs:L0F7FE, bx
        mov     cx, word ptr [bp+8]
        mov     word ptr cs:L0F800, cx
        mov     di, 0
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     dx, 3DAh
L0FB9B:
        in      al, dx
        and     al, 8
        jne     L0FB9B
L0FBA0:
        in      al, dx
        and     al, 8
        je      L0FBA0
        mov     dx, 3C8h
L0FBA8:
        mov     si, word ptr cs:L0F800
        mov     ax, di
        add     ax, word ptr cs:L0F802
        cmp     ax, si
        js      L0FBC8
        sub     ax, si
        cmp     ax, si
        js      L0FBC3
        sub     ax, si
        jmp     short L0FBC8
        db      90h
L0FBC3:
        sub     si, ax
        dec     si
        mov     ax, si
L0FBC8:
        add     ax, word ptr cs:L0F7FE
        mov     si, ax
        shl     si, 1
        add     si, ax
        cli
        mov     al, bl
        out     dx, al
        inc     dx
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        sti
        dec     dx
        inc     di
        inc     bx
        loop    L0FBA8
        mov     ax, ds
        mov     es, ax
        mov     di, 300h
        mov     cx, 80h
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0FB64 ENDP

_FUN_0FBF9 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, word ptr [bp+8]
        mov     bx, word ptr [bp+0Ah]
        mov     cx, word ptr [bp+0Ch]
        mov     word ptr cs:L0F7EC, ax
        mov     word ptr cs:L0F7F0, bx
        mov     word ptr cs:L0F7EE, cx
        mov     ax, 64h
        sub     ax, word ptr [bp+0Eh]
        ja      L0FC22
        jmp     near ptr L0FD8F
L0FC22:
        cmp     ax, 64h
        js      L0FC2A
        jmp     near ptr L0FD6B
L0FC2A:
        mov     bx, 100h
        mul     bx
        mov     bx, 64h
        div     bx
        mov     word ptr cs:L0F80E, ax
        mov     ax, word ptr [bp+0Eh]
        mov     bx, 100h
        mul     bx
        mov     bx, 64h
        div     bx
        mov     bx, ax
        mov     al, byte ptr [bp+8]
        mul     bl
        mov     byte ptr cs:L0F812, ah
        mov     al, byte ptr [bp+0Ah]
        mul     bl
        mov     byte ptr cs:L0F814, ah
        mov     al, byte ptr [bp+0Ch]
        mul     bl
        mov     byte ptr cs:L0F816, ah
        mov     bx, word ptr [bp+6]
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, word ptr _g_E7E4
        add     ax, bx
        mov     es, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     word ptr cs:L0F810, 0
L0FC83:
        mov     si, word ptr cs:L0F810
        add     si, 300h
        lodsb
        or      al, al
        jne     L0FC94
        jmp     near ptr L0FD54
L0FC94:
        mov     si, word ptr cs:L0F810
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bl, byte ptr cs:L0F80E
        lodsb
        mul     bl
        add     ah, byte ptr cs:L0F812
        mov     byte ptr cs:L0F808, ah
        lodsb
        mul     bl
        add     ah, byte ptr cs:L0F814
        mov     byte ptr cs:L0F80A, ah
        lodsb
        mul     bl
        add     ah, byte ptr cs:L0F816
        mov     byte ptr cs:L0F80C, ah
        mov     word ptr cs:L0F804, 0
        mov     word ptr cs:L0F806, 2710h
        mov     cx, 100h
        mov     si, 0
        mov     di, 0
L0FCE2:
        mov     al, byte ptr [di+300h]
        add     si, 3
        or      al, al
        je      L0FD47
        sub     si, 3
        lodsb
        sub     al, byte ptr cs:L0F808
        jns     L0FCFA
        neg     al
L0FCFA:
        add     si, 2
        cmp     al, 15h
        jns     L0FD47
        sub     si, 2
        mov     bl, al
        lodsb
        sub     al, byte ptr cs:L0F80A
        jns     L0FD10
        neg     al
L0FD10:
        inc     si
        cmp     al, 15h
        jns     L0FD47
        dec     si
        mov     bh, al
        lodsb
        sub     al, byte ptr cs:L0F80C
        jns     L0FD22
        neg     al
L0FD22:
        cmp     al, 15h
        jns     L0FD47
        mul     al
        mov     dx, ax
        mov     al, bl
        mul     al
        add     dx, ax
        mov     al, bh
        mul     al
        add     dx, ax
        cmp     dx, word ptr cs:L0F806
        jae     L0FD47
        mov     word ptr cs:L0F806, dx
        mov     word ptr cs:L0F804, di
L0FD47:
        inc     di
        loop    L0FCE2
        mov     di, word ptr cs:L0F810
        mov     al, byte ptr cs:L0F804
        stosb
L0FD54:
        mov     ax, word ptr cs:L0F810
        inc     ax
        mov     word ptr cs:L0F810, ax
        cmp     ah, 0
        jne     L0FD65
        jmp     near ptr L0FC83
L0FD65:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L0FD6B:
        mov     ax, word ptr [bp+6]
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        add     ax, word ptr _g_E7E4
        mov     es, ax
        mov     di, 0
        mov     al, 0
        mov     cx, 100h
L0FD84:
        stosb
        inc     al
        loop    L0FD84
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L0FD8F:
        mov     bx, word ptr [bp+6]
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, word ptr _g_E7E4
        add     ax, bx
        mov     es, ax
        mov     ax, word ptr _g_E7E8
        mov     ds, ax
        mov     word ptr cs:L0F804, 0
        mov     word ptr cs:L0F806, 2710h
        mov     cx, 100h
        mov     si, 0
        mov     di, 0
L0FDBD:
        lodsb
        sub     al, byte ptr cs:L0F7EC
        jns     L0FDC7
        neg     al
L0FDC7:
        add     si, 2
        cmp     al, 15h
        jns     L0FE14
        sub     si, 2
        mov     bl, al
        lodsb
        sub     al, byte ptr cs:L0F7F0
        jns     L0FDDD
        neg     al
L0FDDD:
        inc     si
        cmp     al, 15h
        jns     L0FE14
        dec     si
        mov     bh, al
        lodsb
        sub     al, byte ptr cs:L0F7EE
        jns     L0FDEF
        neg     al
L0FDEF:
        cmp     al, 15h
        jns     L0FE14
        mul     al
        mov     dx, ax
        mov     al, bl
        mul     al
        add     dx, ax
        mov     al, bh
        mul     al
        add     dx, ax
        cmp     dx, word ptr cs:L0F806
        jns     L0FE14
        mov     word ptr cs:L0F806, dx
        mov     word ptr cs:L0F804, di
L0FE14:
        inc     di
        loop    L0FDBD
        mov     di, 0
        mov     al, byte ptr cs:L0F804
        mov     cx, 100h
        rep stosb
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0FBF9 ENDP

_FUN_0FE29 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     cx, word ptr [bp+8]
        mov     ax, word ptr [bp+6]
        mov     dx, word ptr _g_E7E8
        mov     ds, ax
        mov     es, dx
        mov     bl, byte ptr ds:[0Ah]
        cmp     bl, 0
        jne     L0FE99
        mov     di, 0
L0FE4A:
        mov     si, 0Eh
        add     si, di
        lodsw
        add     ax, di
        mov     si, ax
        mov     bx, ax
        cmp     cx, 0
        je      L0FE89
        cmp     byte ptr [bx+6], 0
        je      L0FE89
        dec     cx
        shl     cx, 1
        shl     cx, 1
        add     si, cx
        add     si, 8
        lodsw
        mov     dx, ax
        add     dx, di
        lodsw
        cmp     ah, 0
        je      L0FE83
        mov     cl, ah
        xor     ch, ch
        xor     ah, ah
        mov     di, ax
        mov     si, dx
        jmp     short L0FEC5
        db      90h
L0FE83:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
L0FE89:
        lodsw
        mov     dx, ax
        add     dx, di
        lodsw
        mov     di, ax
        lodsw
        mov     cx, ax
        mov     si, dx
        jmp     short L0FEC5
        db      90h
L0FE99:
        mov     di, word ptr _g_000C
        xor     bh, bh
        mov     dx, bx
        push    dx
        mov     ax, 4400h
        mov     bl, byte ptr _g_000B
        xor     bh, bh
        int     67h
        pop     dx
        mov     bl, byte ptr _g_000B
        xor     bh, bh
        mov     ax, 4401h
        int     67h
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr ds:[760Ch]
        mov     ds, ax
        jmp     short L0FE4A
L0FEC5:
        mov     bx, di
        shl     di, 1
        add     di, bx
        add     bx, 300h
L0FECF:
        movsw
        movsb
        mov     byte ptr es:[bx], 1
        inc     bx
        loop    L0FECF
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0FE29 ENDP

S0F7E0_TEXT ENDS
        END
