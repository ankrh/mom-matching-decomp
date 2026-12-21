; Segment at file offset 0x17A00, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EC:WORD
        PUBLIC  _g_78B4
        db      0, 0
_g_78B4 db      1, 2, 4, 8
        EXTRN   _g_E7E4:WORD
_DATA   ENDS

S17A00_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S17A00_TEXT, DS:DGROUP
        PUBLIC  _FUN_17BF5, _FUN_17C4E, _FUN_17CFB, _FUN_17D89, _FUN_17E33
        PUBLIC  _FUN_17FAF

L17A06 LABEL BYTE
        db      0, 4, 8, 0Dh, 11h, 16h, 1Ah
        db      1Fh, 23h, 28h, 2Dh, 31h, 36h, 3Bh, 3Fh
        db      44h, 49h, 4Eh, 53h, 58h, 5Dh, 62h
L17A1C LABEL BYTE
        db      67h
        db      6Ch, 71h, 77h, 7Ch, 82h, 88h, 8Dh, 93h
        db      99h, 9Fh, 0A6h, 0ACh, 0B3h, 0B9h, 0C0h, 0C8h
        db      0CFh, 0D6h, 0DEh, 0E6h, 0EEh, 0F7h
L17A33 LABEL BYTE
        db      0, 0, 77h, 4, 0EFh, 8, 65h, 0Dh
        db      0DBh, 11h, 4Fh, 16h, 0C2h, 1Ah, 32h, 1Fh
        db      0A0h, 23h, 0Ch, 28h, 74h, 2Ch, 0D8h, 30h
        db      39h, 35h, 96h, 39h, 0EEh, 3Dh, 42h, 42h
        db      90h, 46h, 0D8h, 4Ah, 1Bh, 4Fh, 58h, 53h
        db      8Eh, 57h, 0BEh, 5Bh, 0E6h, 5Fh, 7, 64h
        db      1Fh, 68h, 30h, 6Ch, 39h, 70h, 38h, 74h
        db      2Fh, 78h, 1Ch, 7Ch, 0, 80h, 0D9h, 83h
        db      0A8h, 87h, 6Dh, 8Bh, 27h, 8Fh, 0D5h, 92h
        db      79h, 96h, 10h, 9Ah, 9Ch, 9Dh, 1Bh, 0A1h
        db      8Dh, 0A4h, 0F3h, 0A7h, 4Ch, 0ABh, 97h, 0AEh
        db      0D5h, 0B1h, 5, 0B5h, 26h, 0B8h, 3Ah, 0BBh
        db      3Eh, 0BEh, 34h, 0C1h, 1Bh, 0C4h, 0F3h, 0C6h
        db      0BBh, 0C9h, 73h, 0CCh, 1Bh, 0CFh, 0B4h, 0D1h
        db      3Bh, 0D4h, 0B3h, 0D6h, 19h, 0D9h, 6Fh, 0DBh
        db      0B3h, 0DDh, 0E7h, 0DFh, 8, 0E2h, 19h, 0E4h
        db      17h, 0E6h, 3, 0E8h, 0DEh, 0E9h, 0A6h, 0EBh
        db      5Bh, 0EDh, 0FFh, 0EEh, 8Fh, 0F0h, 0Dh, 0F2h
        db      78h, 0F3h, 0D0h, 0F4h, 15h, 0F6h, 46h, 0F7h
        db      65h, 0F8h, 70h, 0F9h, 67h, 0FAh, 4Bh, 0FBh
        db      1Ch, 0FCh, 0D9h, 0FCh, 82h, 0FDh, 17h, 0FEh
        db      99h, 0FEh, 6, 0FFh, 60h, 0FFh, 0A6h, 0FFh
        db      0D8h, 0FFh, 0F6h, 0FFh
L17AE7 LABEL BYTE
        db      0, 1, 9, 1
        db      12h, 1, 1Ch, 1, 26h, 1, 31h, 1
        db      3Ch, 1, 47h, 1, 53h, 1, 60h, 1
        db      6Dh, 1, 7Bh, 1, 8Ah, 1, 99h, 1
        db      0AAh, 1, 0BBh, 1, 0CDh, 1, 0E1h, 1
        db      0F6h, 1, 0Ch, 2, 24h, 2, 3Eh, 2
L17B13 LABEL BYTE
        db      5Bh, 2, 79h, 2, 9Ah, 2, 0BFh, 2
        db      0E7h, 2, 13h, 3, 45h, 3, 7Ch, 3
        db      0BBh, 3, 2, 4, 54h, 4, 0B4h, 4
        db      25h, 5, 0ABh, 5, 50h, 6, 1Dh, 7
        db      25h, 8, 83h, 9, 6Eh, 0Bh, 4Dh, 0Eh
        db      15h, 13h, 0A3h, 1Ch, 4Dh, 39h
L17B41 LABEL BYTE
        db      0F6h, 0FFh
        db      0D8h, 0FFh, 0A6h, 0FFh, 60h, 0FFh, 6, 0FFh
        db      98h, 0FEh, 17h, 0FEh, 82h, 0FDh, 0D9h, 0FCh
        db      1Ch, 0FCh, 4Bh, 0FBh, 67h, 0FAh, 70h, 0F9h
        db      65h, 0F8h, 46h, 0F7h, 15h, 0F6h, 0D0h, 0F4h
        db      78h, 0F3h, 0Dh, 0F2h, 8Fh, 0F0h, 0FFh, 0EEh
        db      5Bh, 0EDh, 0A6h, 0EBh, 0DEh, 0E9h, 3, 0E8h
        db      17h, 0E6h, 18h, 0E4h, 8, 0E2h, 0E7h, 0DFh
        db      0B3h, 0DDh, 6Fh, 0DBh, 19h, 0D9h, 0B3h, 0D6h
        db      3Bh, 0D4h, 0B3h, 0D1h, 1Bh, 0CFh, 73h, 0CCh
        db      0BBh, 0C9h, 0F2h, 0C6h, 1Bh, 0C4h, 34h, 0C1h
        db      3Eh, 0BEh, 39h, 0BBh, 26h, 0B8h, 4, 0B5h
        db      0D5h, 0B1h, 97h, 0AEh, 4Ch, 0ABh, 0F3h, 0A7h
        db      8Dh, 0A4h, 1Bh, 0A1h, 9Bh, 9Dh, 10h, 9Ah
        db      78h, 96h, 0D5h, 92h, 27h, 8Fh, 6Dh, 8Bh
        db      0A8h, 87h, 0D9h, 83h, 0FFh, 7Fh, 1Ch, 7Ch
        db      2Fh, 78h, 38h, 74h, 38h, 70h, 30h, 6Ch
        db      1Fh, 68h, 6, 64h, 0E6h, 5Fh, 0BDh, 5Bh
        db      8Eh, 57h, 58h, 53h, 1Bh, 4Fh, 0D8h, 4Ah
        db      8Fh, 46h, 41h, 42h, 0EEh, 3Dh, 96h, 39h
        db      39h, 35h, 0D8h, 30h, 73h, 2Ch, 0Bh, 28h
        db      0A0h, 23h, 32h, 1Fh, 0C2h, 1Ah, 4Fh, 16h
        db      0DBh, 11h, 65h, 0Dh, 0EEh, 8, 77h, 4
        db      0, 0
_FUN_17BF5 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     bx, word ptr [bp+6]
        mov     ax, word ptr [bp+8]
        cmp     bx, 0
        js      L17C27
        cmp     ax, 0
        jns     L17C1E
        neg     ax
        call    _FUN_17C4E
        mov     bx, 168h
        sub     bx, ax
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17C1E:
        call    _FUN_17C4E
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17C27:
        cmp     ax, 0
        jns     L17C3C
        neg     ax
        neg     bx
        call    _FUN_17C4E
        add     ax, 0B4h
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17C3C:
        neg     bx
        call    _FUN_17C4E
        mov     bx, 0B4h
        sub     bx, ax
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_17BF5 ENDP

_FUN_17C4E PROC NEAR
        push    es
        push    ds
        push    si
        push    di
        xor     dh, dh
        mov     dl, ah
        mov     ah, al
        xor     al, al
        cmp     bx, 0
        je      L17CC4
        div     bx
        mov     bx, ax
        mov     ax, ds
        mov     es, ax
        mov     ax, cs
        mov     ds, ax
        cmp     bh, 0
        jne     L17CAD
        cmp     bl, 67h
        jb      L17C91
        mov     si, offset L17A1C
        mov     cx, 17h
        mov     di, 16h
L17C7E:
        lodsb
        cmp     bl, al
        jb      L17C89
        inc     di
        loop    L17C7E
        mov     di, 2Ch
L17C89:
        dec     di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17C91:
        mov     si, offset L17A06
        mov     cx, 16h
        mov     di, 0
L17C9A:
        lodsb
        cmp     bl, al
        jb      L17CA5
        inc     di
        loop    L17C9A
        mov     di, 16h
L17CA5:
        dec     di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CAD:
        cmp     bx, 25Bh
        jb      L17CD7
        mov     si, offset L17B13
        mov     cx, 17h
        mov     di, 0
L17CBC:
        lodsw
        cmp     bx, ax
        jb      L17CCC
        inc     di
        loop    L17CBC
L17CC4:
        mov     ax, 5Ah
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CCC:
        dec     di
        mov     ax, di
        add     ax, 43h
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CD7:
        mov     si, offset L17AE7
        mov     cx, 16h
        mov     di, 0
L17CE0:
        lodsw
        cmp     bx, ax
        jb      L17CF0
        inc     di
        loop    L17CE0
        mov     ax, 42h
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CF0:
        dec     di
        mov     ax, di
        add     ax, 2Dh
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_FUN_17C4E ENDP

_FUN_17CFB PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     bx, word ptr [bp+8]
        mov     dx, 0
        mov     ax, word ptr [bp+6]
        cmp     ax, 5Bh
        js      L17D3A
        cmp     ax, 0B5h
        js      L17D2D
        cmp     ax, 10Fh
        js      L17D24
        mov     cx, 168h
        sub     cx, ax
        mov     ax, cx
        jmp     short L17D3A
        db      90h
L17D24:
        sub     ax, 0B4h
        mov     dx, 1
        jmp     short L17D3A
        db      90h
L17D2D:
        mov     cx, 0B4h
        sub     cx, ax
        mov     ax, cx
        mov     dx, 1
        jmp     short L17D3A
        db      90h
L17D3A:
        mov     cx, dx
        mov     si, ax
        cmp     si, 0
        je      L17D7A
        dec     si
        shl     si, 1
        mov     ax, cs
        mov     ds, ax
        add     si, offset L17B41
        lodsw
        cmp     bx, 0
        js      L17D65
        mul     bx
        mov     ax, dx
        cmp     cx, 0
        je      L17D5F
        neg     ax
L17D5F:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17D65:
        neg     bx
        mul     bx
        mov     ax, dx
        neg     ax
        cmp     cx, 0
        je      L17D5F
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17D7A:
        mov     ax, bx
        cmp     cx, 0
        je      L17D5F
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_17CFB ENDP

_FUN_17D89 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     bx, word ptr [bp+8]
        mov     dx, 0
        mov     ax, word ptr [bp+6]
        cmp     ax, 5Bh
        js      L17DC8
        cmp     ax, 0B5h
        js      L17DBE
        cmp     ax, 10Fh
        js      L17DB5
        mov     cx, 168h
        sub     cx, ax
        mov     ax, cx
        mov     dx, 1
        jmp     short L17DC8
        db      90h
L17DB5:
        sub     ax, 0B4h
        mov     dx, 1
        jmp     short L17DC8
        db      90h
L17DBE:
        mov     cx, 0B4h
        sub     cx, ax
        mov     ax, cx
        jmp     short L17DC8
        db      90h
L17DC8:
        mov     cx, dx
        mov     si, ax
        cmp     si, 5Ah
        je      L17E07
        shl     si, 1
        mov     ax, cs
        mov     ds, ax
        add     si, offset L17A33
        lodsw
        cmp     bx, 0
        js      L17DF2
        mul     bx
        mov     ax, dx
        cmp     cx, 0
        je      L17DEC
        neg     ax
L17DEC:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17DF2:
        neg     bx
        mul     bx
        mov     ax, dx
        neg     ax
        cmp     cx, 0
        je      L17DEC
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17E07:
        mov     ax, word ptr [bp+8]
        cmp     cx, 0
        je      L17DEC
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17E17 LABEL BYTE
        db      0, 0
L17E19 LABEL BYTE
        db      0, 0
L17E1B LABEL BYTE
        db      0, 0
L17E1D LABEL BYTE
        db      0, 0, 0, 0, 0, 0
L17E23 LABEL BYTE
        db      0, 0
L17E25 LABEL BYTE
        db      0, 0
L17E27 LABEL BYTE
        db      0, 0
L17E29 LABEL BYTE
        db      0, 0
L17E2B LABEL BYTE
        db      0, 0
L17E2D LABEL BYTE
        db      0, 0
L17E2F LABEL BYTE
        db      0, 0
L17E31 LABEL BYTE
        db      0, 0
_FUN_17D89 ENDP

_FUN_17E33 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+2Eh]
        mov     word ptr cs:L17E2D, ax
        mov     ax, word ptr [bp+30h]
        mov     word ptr cs:L17E2F, ax
        mov     ax, word ptr [bp+32h]
        mov     word ptr cs:L17E31, ax
        mov     ax, word ptr [bp+26h]
        mov     word ptr cs:L17E23, ax
        mov     ax, word ptr [bp+28h]
        mov     word ptr cs:L17E25, ax
        mov     ax, word ptr [bp+2Ah]
        mov     word ptr cs:L17E27, ax
        mov     ax, word ptr [bp+2Ch]
        mov     word ptr cs:L17E29, ax
        mov     ax, word ptr [bp+24h]
        mov     word ptr cs:L17E2B, ax
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     ax, word ptr _g_76EC
        mov     es, ax
        mov     cx, word ptr [bp+8]
        mov     ax, cx
        shl     cx, 1
        shl     cx, 1
        add     cx, ax
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        mov     ax, word ptr [bp+6]
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        add     bx, cx
        mov     di, bx
        and     ax, 3
        mov     si, offset DGROUP:_g_78B4
        add     si, ax
        lodsb
        mov     ah, al
        mov     si, word ptr [bp+16h]
        mov     word ptr cs:L17E17, 80h
        mov     word ptr cs:L17E1B, 80h
        mov     word ptr cs:L17E1D, 80h
        mov     cx, word ptr [bp+0Ch]
        mov     ch, cl
        xor     cl, cl
        mov     word ptr cs:L17E19, cx
L17ECC:
        push    di
        push    si
        cmp     word ptr cs:L17E2D, 0
        jns     L17F33
        mov     cx, word ptr cs:L17E19
        mov     cl, ch
        xor     ch, ch
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, word ptr [bp+18h]
        mov     ds, dx
        mov     dx, 0
        mov     bx, 0
L17EF0:
        lodsb
        dec     si
        inc     di
        cmp     al, 0
        je      L17F07
        cmp     di, word ptr cs:L17E2F
        jb      L17F07
        cmp     di, word ptr cs:L17E31
        jae     L17F07
        dec     di
        stosb
L17F07:
        add     di, 4Fh
        add     si, word ptr cs:L17E2B
        add     dx, word ptr cs:L17E27
        cmp     dh, 0
        je      L17F20
        xor     dh, dh
        add     si, word ptr cs:L17E29
L17F20:
        add     bx, word ptr cs:L17E23
        cmp     bh, 0
        je      L17F31
        xor     bh, bh
        add     si, word ptr cs:L17E25
L17F31:
        loop    L17EF0
L17F33:
        dec     word ptr cs:L17E2D
        pop     si
        pop     di
        mov     cx, DGROUP
        mov     ds, cx
        dec     word ptr [bp+0Ah]
        je      L17FA9
        add     di, word ptr [bp+10h]
        mov     cx, word ptr cs:L17E17
        add     cx, word ptr [bp+12h]
        cmp     ch, 0
        je      L17F59
        xor     ch, ch
        add     di, word ptr [bp+14h]
L17F59:
        mov     word ptr cs:L17E17, cx
        mov     cx, word ptr cs:L17E19
        add     cx, word ptr [bp+0Eh]
        mov     word ptr cs:L17E19, cx
        add     si, word ptr [bp+1Ah]
        mov     cx, word ptr cs:L17E1B
        add     cx, word ptr [bp+20h]
        cmp     ch, 0
        je      L17F80
        xor     ch, ch
        add     si, word ptr [bp+22h]
L17F80:
        mov     word ptr cs:L17E1B, cx
        mov     cx, word ptr cs:L17E1D
        add     cx, word ptr [bp+1Ch]
        cmp     ch, 0
        je      L17F97
        xor     ch, ch
        add     si, word ptr [bp+1Eh]
L17F97:
        mov     word ptr cs:L17E1D, cx
        shl     ah, 1
        cmp     ah, 9
        js      L17FA6
        mov     ah, 1
        inc     di
L17FA6:
        jmp     near ptr L17ECC
L17FA9:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_17E33 ENDP

_FUN_17FAF PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr [bp+2Eh]
        mov     word ptr cs:L17E2D, ax
        mov     ax, word ptr [bp+30h]
        mov     word ptr cs:L17E2F, ax
        mov     ax, word ptr [bp+32h]
        mov     word ptr cs:L17E31, ax
        mov     ax, word ptr [bp+26h]
        mov     word ptr cs:L17E23, ax
        mov     ax, word ptr [bp+28h]
        mov     word ptr cs:L17E25, ax
        mov     ax, word ptr [bp+2Ah]
        mov     word ptr cs:L17E27, ax
        mov     ax, word ptr [bp+2Ch]
        mov     word ptr cs:L17E29, ax
        mov     ax, word ptr [bp+24h]
        mov     word ptr cs:L17E2B, ax
        mov     ax, word ptr _g_76EC
        mov     es, ax
        mov     cx, word ptr [bp+8]
        mov     ax, cx
        shl     cx, 1
        shl     cx, 1
        add     cx, ax
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        mov     ax, word ptr [bp+6]
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        add     bx, cx
        mov     di, bx
        and     ax, 3
        mov     bl, al
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        mov     si, offset DGROUP:_g_78B4
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl
        mov     si, word ptr [bp+16h]
        mov     word ptr cs:L17E17, 80h
        mov     word ptr cs:L17E1B, 80h
        mov     word ptr cs:L17E1D, 80h
        mov     cx, word ptr [bp+0Ch]
        mov     ch, cl
        xor     cl, cl
        mov     word ptr cs:L17E19, cx
L1804E:
        push    di
        push    si
        cmp     word ptr cs:L17E2D, 0
        js      L1805B
        jmp     near ptr L18109
L1805B:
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
        mov     cx, word ptr cs:L17E19
        mov     cl, ch
        xor     ch, ch
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, word ptr [bp+18h]
        mov     ds, dx
        mov     dx, 0
        mov     bx, 0
L18093:
        lodsb
        dec     si
        inc     di
        cmp     al, 0
        je      L180AE
        cmp     di, word ptr cs:L17E2F
        jb      L180AE
        cmp     di, word ptr cs:L17E31
        jae     L180AE
        dec     di
        cmp     al, 0E8h
        jae     L180DD
        stosb
L180AE:
        add     di, 4Fh
        add     si, word ptr cs:L17E2B
        add     dx, word ptr cs:L17E27
        cmp     dh, 0
        je      L180C7
        xor     dh, dh
        add     si, word ptr cs:L17E29
L180C7:
        add     bx, word ptr cs:L17E23
        cmp     bh, 0
        je      L180D8
        xor     bh, bh
        add     si, word ptr cs:L17E25
L180D8:
        loop    L18093
        jmp     short L18109
        db      90h
L180DD:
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
        jmp     short L180AE
L18109:
        dec     word ptr cs:L17E2D
        pop     si
        pop     di
        mov     cx, DGROUP
        mov     ds, cx
        dec     word ptr [bp+0Ah]
        je      L1818E
        add     di, word ptr [bp+10h]
        mov     cx, word ptr cs:L17E17
        add     cx, word ptr [bp+12h]
        cmp     ch, 0
        je      L1812F
        xor     ch, ch
        add     di, word ptr [bp+14h]
L1812F:
        mov     word ptr cs:L17E17, cx
        mov     cx, word ptr cs:L17E19
        add     cx, word ptr [bp+0Eh]
        mov     word ptr cs:L17E19, cx
        add     si, word ptr [bp+1Ah]
        mov     cx, word ptr cs:L17E1B
        add     cx, word ptr [bp+20h]
        cmp     ch, 0
        je      L18156
        xor     ch, ch
        add     si, word ptr [bp+22h]
L18156:
        mov     word ptr cs:L17E1B, cx
        mov     cx, word ptr cs:L17E1D
        add     cx, word ptr [bp+1Ch]
        cmp     ch, 0
        je      L1816D
        xor     ch, ch
        add     si, word ptr [bp+1Eh]
L1816D:
        mov     word ptr cs:L17E1D, cx
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, 0Fh
        shl     ah, 1
        cmp     ah, 9
        js      L18189
        mov     cl, 0
        mov     ah, 1
        inc     di
L18189:
        or      ah, cl
        jmp     near ptr L1804E
L1818E:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_FUN_17FAF ENDP

S17A00_TEXT ENDS
        END
