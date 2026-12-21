; Segment at file offset 0x18190, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _g_76EE:WORD
        EXTRN   _g_E824:WORD
        PUBLIC  _g_78B8, _g_78BA
        PUBLIC  _g_78BC, _g_78BE, _g_78C0, _g_78C2, _g_78C4
        PUBLIC  _g_78C6, _g_78CA, _g_78CC, _g_78CE, _g_78D0
        PUBLIC  _g_78D2, _g_78D4, _g_78D6, _g_78D8, _g_78DA
        PUBLIC  _g_78C8, _g_78DC, _g_78DE, _g_78E0, _g_7D90
        PUBLIC  _g_8240, _g_8242, _g_8244, _g_8246, _g_8248
_g_78B8 dw      0
_g_78BA dw      0
_g_78BC dw      0
_g_78BE dw      0
_g_78C0 dw      0
_g_78C2 dw      9Eh
_g_78C4 dw      64h
_g_78C6 dw      1
_g_78C8 dw      0
_g_78CA dw      0
_g_78CC dw      0
_g_78CE dw      0
_g_78D0 dw      0
_g_78D2 dw      0
_g_78D4 dw      0
_g_78D6 dw      0
_g_78D8 dw      9Eh
_g_78DA dw      64h
_g_78DC dw      0
_g_78DE dw      0
_g_78E0 dw      600 dup (0)
_g_7D90 dw      600 dup (0)
_g_8240 dw      0
_g_8242 dw      0
_g_8244 dw      0
_g_8246 dw      0
_g_8248 dw      0
_DATA   ENDS

S18190_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S18190_TEXT, DS:DGROUP
        PUBLIC  _FUN_181FC, _FUN_18240, _FUN_1829A, _FUN_182A5, _FUN_182B0
        PUBLIC  _FUN_182D6, _FUN_182F6, _FUN_1838C, _FUN_1839A, _FUN_183E2
        PUBLIC  _FUN_18417, _FUN_1844C, _FUN_1852C, _FUN_18544, _FUN_18556
        PUBLIC  _FUN_1856B, _FUN_1858B, _FUN_187EA, _FUN_187F5, _FUN_18800
        PUBLIC  _FUN_1882B, _FUN_18841, _FUN_1884C, _FUN_18857, _FUN_18862
        PUBLIC  _FUN_18873, _FUN_18884, _FUN_188A2, _FUN_188CC, _FUN_18906
        PUBLIC  _FUN_189D9, _FUN_18AB7, _FUN_18B6E, _FUN_18B89, _FUN_18C19
        PUBLIC  _FUN_18CAD, _FUN_18D32, _FUN_18D58, _FUN_18D7E, _FUN_18E4F
        PUBLIC  _FUN_18F24, _FUN_18F42, _FUN_18F49, _FUN_18F50, _FUN_18F6E
        PUBLIC  _FUN_18FA5, _FUN_18FF3

L18194 LABEL BYTE
        db      0, 1Eh, 0A0h, 0, 0, 30h, 0A1h, 0
        db      0, 2Eh, 0A2h, 0, 0, 20h, 0A3h, 0
        db      0, 12h, 0A4h, 0, 0, 21h, 0A5h, 0
        db      0, 22h, 0A6h, 0, 0, 23h, 0A7h, 0
        db      0, 17h, 0A8h, 0, 0, 24h, 0A9h, 0
        db      0, 25h, 0AAh, 0, 0, 26h, 0ABh, 0
        db      0, 32h, 0ACh, 0, 0, 31h, 0ADh, 0
        db      0, 18h, 0AEh, 0, 0, 19h, 0AFh, 0
        db      0, 10h, 0B0h, 0, 0, 13h, 0B1h, 0
        db      0, 1Fh, 0B2h, 0, 0, 14h, 0B3h, 0
        db      0, 16h, 0B4h, 0, 0, 2Fh, 0B5h, 0
        db      0, 11h, 0B6h, 0, 0, 2Dh, 0B7h, 0
        db      0, 15h, 0B8h, 0
L181F8 LABEL BYTE
        db      0, 2Ch, 0B9h, 0
_FUN_181FC PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     cx, word ptr [bp+6]
        mov     word ptr _g_78C6, cx
        sub     ax, ax
        mov     bx, word ptr [bp+8]
        mov     word ptr _g_78DE, bx
        dec     cx
        je      L18232
        mov     dx, cx
        mov     ax, 0Ch
        mul     dx
        add     bx, ax
L18221:
        sub     ax, ax
        cmp     ax, word ptr [bx+4]
        jne     L1822D
        cmp     ax, word ptr [bx+6]
        je      L18232
L1822D:
        sub     bx, 0Ch
        loop    L18221
L18232:
        mov     ax, word ptr [bx+2]
        mov     word ptr _g_78C8, ax
        mov     ax, word ptr [bx]
        mov     word ptr _g_78B8, ax
        pop     ds
        pop     bp
        ret
_FUN_181FC ENDP

_FUN_18240 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    es
        mov     ax, DGROUP
        mov     ds, ax
        mov     es, ax
        mov     ax, word ptr _g_78B8
        mov     word ptr _g_78BA, ax
        mov     bx, word ptr _g_78DE
        mov     cx, word ptr _g_78C6
        dec     cx
        je      L1828B
        mov     dx, cx
        mov     ax, 0Ch
        mul     dx
        add     bx, ax
L18266:
        mov     ax, word ptr [bx+4]
        cmp     word ptr [bp+6], ax
        jb      L18286
        mov     ax, word ptr [bx+6]
        cmp     word ptr [bp+8], ax
        jb      L18286
        mov     ax, word ptr [bx+8]
        cmp     ax, word ptr [bp+6]
        jb      L18286
        mov     ax, word ptr [bx+0Ah]
        cmp     ax, word ptr [bp+8]
        jae     L1828B
L18286:
        sub     bx, 0Ch
        loop    L18266
L1828B:
        mov     ax, word ptr [bx+2]
        mov     word ptr _g_78C8, ax
        mov     ax, word ptr [bx]
        mov     word ptr _g_78B8, ax
        pop     es
        pop     ds
        pop     bp
        ret
_FUN_18240 ENDP

_FUN_1829A PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78B8
        pop     ds
        ret
_FUN_1829A ENDP

_FUN_182A5 PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78C8
        pop     ds
        ret
_FUN_182A5 ENDP

_FUN_182B0 PROC FAR
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78BE, 0
        je      L182D3
        mov     ax, 3
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0
        cli
        int     33h
        sti
        and     bx, 3
        mov     ax, bx
L182D3:
        pop     ds
        pop     es
        ret
_FUN_182B0 ENDP

_FUN_182D6 PROC FAR
        push    si
        push    di
        push    es
        push    ds
L182DA:
        mov     ax, 3
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0
        cli
        int     33h
        sti
        and     bx, 3
        jne     L182DA
        mov     ax, bx
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_182D6 ENDP

_FUN_182F6 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    si
        push    di
        push    es
        push    ds
        cli
        mov     ax, 0
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0
        int     33h
        cmp     ax, 0
        jne     L1831D
        sti
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L1831D:
        mov     ax, 3
        int     33h
        mov     word ptr _g_78BE, 1
        mov     word ptr _g_78D4, 0
        mov     dx, word ptr _g_78DA
        mov     cx, word ptr _g_78D8
        mov     word ptr _g_78C2, cx
        mov     word ptr _g_78C4, dx
        mov     ax, 7
        mov     bx, 0
        mov     cx, 0
        mov     dx, 27Eh
        int     33h
        mov     ax, 8
        mov     bx, 0
        mov     cx, 0
        mov     dx, 0C7h
        int     33h
        call    _FUN_182D6
        mov     ax, seg _FUN_1844C
        mov     es, ax
        mov     ax, 0Ch
        mov     cx, 1
        mov     dx, offset _FUN_1844C
        int     33h
        mov     word ptr _g_78BC, 0
        mov     word ptr _g_78CA, 0
        mov     word ptr _g_78D2, 0
        mov     ax, 0FFFFh
        sti
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_182F6 ENDP

_FUN_1838C PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     word ptr _g_78C0, 1
        pop     ds
        ret
_FUN_1838C ENDP

_FUN_1839A PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78BE, 0
        je      L183D7
        call    _FUN_182D6
        mov     word ptr _g_78BC, 0
        mov     word ptr _g_78CA, 0
        mov     word ptr _g_78D2, 0
        call    far ptr _FUN_187EA
        mov     word ptr _g_78D8, ax
        call    far ptr _FUN_187F5
        mov     word ptr _g_78DA, ax
        cli
        mov     ax, 21h
        int     33h
        sti
L183D7:
        mov     word ptr _g_78BE, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_1839A ENDP

_FUN_183E2 PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78BE, 0
        je      L18412
        cli
        mov     ax, seg _FUN_1844C
        mov     es, ax
        mov     ax, 14h
        mov     cx, 1
        mov     dx, offset _FUN_1844C
        int     33h
        mov     ax, 0FFFFh
        mov     word ptr _g_78BC, 1
        mov     ax, 3
        int     33h
        sti
L18412:
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_183E2 ENDP

_FUN_18417 PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78BE, 0
        je      L18447
        cli
        mov     ax, seg _FUN_1844C
        mov     es, ax
        mov     ax, 14h
        mov     cx, 2Bh
        mov     dx, offset _FUN_1844C
        int     33h
        mov     ax, 0FFFFh
        mov     word ptr _g_78BC, 1
        mov     ax, 3
        int     33h
        sti
L18447:
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_18417 ENDP

_FUN_1844C PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        cli
        pushf
        push    ds
        push    ax
        cld
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, cx
        shr     ax, 1
        mov     word ptr _g_78C2, ax
        mov     word ptr _g_78C4, dx
        cmp     word ptr _g_78D4, 0
        je      L18471
        jmp     near ptr L18524
L18471:
        push    si
        push    di
        push    es
        push    bx
        push    cx
        push    dx
        mov     word ptr _g_78D4, 1
        push    bx
        push    dx
        shr     cx, 1
        push    cx
        call    far ptr _FUN_188CC
        add     sp, 6
        cmp     word ptr _g_78BC, 0
        jne     L18494
        jmp     near ptr L18518
L18494:
        mov     word ptr _g_78BC, 0
        mov     bx, dx
        mov     dx, 3C4h
        mov     ax, 2
        out     dx, al
        inc     dx
        in      al, dx
        mov     word ptr [bp-4], ax
        mov     dx, 3CEh
        in      al, dx
        mov     word ptr [bp-0Ah], ax
        mov     ax, 4
        out     dx, al
        inc     dx
        in      al, dx
        mov     word ptr [bp-6], ax
        mov     dx, 3CEh
        mov     ax, 8
        out     dx, al
        inc     dx
        in      al, dx
        mov     word ptr [bp-8], ax
        mov     al, 0FFh
        out     dx, al
        push    bx
        push    cx
        mov     ax, word ptr _g_78C6
        cmp     ax, 2
        jb      L184D5
        call    _FUN_18240
L184D5:
        call    far ptr _FUN_18B89
        call    far ptr _FUN_18906
        call    far ptr _FUN_18D32
        add     sp, 4
        mov     dx, 3C4h
        mov     ax, 2
        out     dx, al
        inc     dx
        mov     ax, word ptr [bp-4]
        out     dx, al
        mov     dx, 3CEh
        mov     ax, 4
        out     dx, al
        inc     dx
        mov     ax, word ptr [bp-6]
        out     dx, al
        mov     dx, 3CEh
        mov     ax, 8
        out     dx, al
        inc     dx
        mov     ax, word ptr [bp-8]
        out     dx, al
        mov     dx, 3CEh
        mov     ax, word ptr [bp-0Ah]
        out     dx, al
        mov     word ptr _g_78BC, 1
L18518:
        pop     dx
        pop     cx
        pop     bx
        pop     es
        pop     di
        pop     si
        mov     word ptr _g_78D4, 0
L18524:
        pop     ax
        pop     ds
        popf
        sti
        mov     sp, bp
        pop     bp
        ret
_FUN_1844C ENDP

_FUN_1852C PROC FAR
        push    ds
        push    bx
        mov     bx, DGROUP
        mov     ds, bx
        mov     bx, word ptr _g_78BC
        mov     word ptr _g_78DC, bx
        sub     bx, bx
        mov     word ptr _g_78BC, bx
        pop     bx
        pop     ds
        ret
_FUN_1852C ENDP

_FUN_18544 PROC FAR
        push    ds
        push    bx
        mov     bx, DGROUP
        mov     ds, bx
        mov     bx, word ptr _g_78DC
        mov     word ptr _g_78BC, bx
        pop     bx
        pop     ds
        ret
_FUN_18544 ENDP

_FUN_18556 PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78BE
        cmp     ax, 0
        je      L18566
        pop     ds
        ret
L18566:
        mov     ax, word ptr _g_78C0
        pop     ds
        ret
_FUN_18556 ENDP

_FUN_1856B PROC FAR
        push    ds
        push    es
        call    _FUN_1852C
        mov     ah, 11h
        int     16h
        je      L18581
        mov     ax, 1
        call    _FUN_18544
        pop     es
        pop     ds
        ret
L18581:
        mov     ax, 0
        call    _FUN_18544
        pop     es
        pop     ds
        ret
_FUN_1856B ENDP

_FUN_1858B PROC FAR
        push    es
        push    ds
        mov     ah, 10h
        int     16h
        cmp     ax, 11Bh
        jne     L1859C
        mov     ax, 1Bh
        pop     ds
        pop     es
        ret
L1859C:
        cmp     ax, 4BE0h
        jne     L185A7
        mov     ax, 1
        pop     ds
        pop     es
        ret
L185A7:
        cmp     ax, 4DE0h
        jne     L185B2
        mov     ax, 2
        pop     ds
        pop     es
        ret
L185B2:
        cmp     ax, 48E0h
        jne     L185BD
        mov     ax, 3
        pop     ds
        pop     es
        ret
L185BD:
        cmp     ax, 50E0h
        jne     L185C8
        mov     ax, 4
        pop     ds
        pop     es
        ret
L185C8:
        cmp     ax, 49E0h
        jne     L185D3
        mov     ax, 5
        pop     ds
        pop     es
        ret
L185D3:
        cmp     ax, 51E0h
        jne     L185DE
        mov     ax, 6
        pop     ds
        pop     es
        ret
L185DE:
        cmp     ax, 47E0h
        jne     L185E9
        mov     ax, 7
        pop     ds
        pop     es
        ret
L185E9:
        cmp     ax, 4FE0h
        jne     L185F4
        mov     ax, 8
        pop     ds
        pop     es
        ret
L185F4:
        cmp     ax, 52E0h
        jne     L185FF
        mov     ax, 9
        pop     ds
        pop     es
        ret
L185FF:
        cmp     ax, 53E0h
        jne     L1860A
        mov     ax, 0Ah
        pop     ds
        pop     es
        ret
L1860A:
        cmp     ax, 0E08h
        jne     L18615
        mov     ax, 0Bh
        pop     ds
        pop     es
        ret
L18615:
        cmp     ax, 1C0Dh
        jne     L18620
        mov     ax, 0Ch
        pop     ds
        pop     es
        ret
L18620:
        cmp     ax, 0F09h
        jne     L1862B
        mov     ax, 0Dh
        pop     ds
        pop     es
        ret
L1862B:
        cmp     ax, 3B00h
        jne     L18636
        mov     ax, 0Eh
        pop     ds
        pop     es
        ret
L18636:
        cmp     ax, 3C00h
        jne     L18641
        mov     ax, 0Fh
        pop     ds
        pop     es
        ret
L18641:
        cmp     ax, 3D00h
        jne     L1864C
        mov     ax, 10h
        pop     ds
        pop     es
        ret
L1864C:
        cmp     ax, 3E00h
        jne     L18657
        mov     ax, 11h
        pop     ds
        pop     es
        ret
L18657:
        cmp     ax, 3F00h
        jne     L18662
        mov     ax, 12h
        pop     ds
        pop     es
        ret
L18662:
        cmp     ax, 4000h
        jne     L1866D
        mov     ax, 13h
        pop     ds
        pop     es
        ret
L1866D:
        cmp     ax, 4100h
        jne     L18678
        mov     ax, 14h
        pop     ds
        pop     es
        ret
L18678:
        cmp     ax, 4200h
        jne     L18683
        mov     ax, 15h
        pop     ds
        pop     es
        ret
L18683:
        cmp     ax, 4300h
        jne     L1868E
        mov     ax, 16h
        pop     ds
        pop     es
        ret
L1868E:
        cmp     ax, 4400h
        jne     L18699
        mov     ax, 17h
        pop     ds
        pop     es
        ret
L18699:
        cmp     ah, 47h
        jne     L186A4
        mov     ax, 1Ah
        pop     ds
        pop     es
        ret
L186A4:
        cmp     ah, 49h
        jne     L186AF
        mov     ax, 19h
        pop     ds
        pop     es
        ret
L186AF:
        cmp     ah, 4Fh
        jne     L186BA
        mov     ax, 1Ch
        pop     ds
        pop     es
        ret
L186BA:
        cmp     ah, 51h
        jne     L186C5
        mov     ax, 1Dh
        pop     ds
        pop     es
        ret
L186C5:
        cmp     ah, 48h
        jne     L186D0
        mov     ax, 3
        pop     ds
        pop     es
        ret
L186D0:
        cmp     ah, 50h
        jne     L186DB
        mov     ax, 4
        pop     ds
        pop     es
        ret
L186DB:
        cmp     ah, 4Bh
        jne     L186E6
        mov     ax, 1
        pop     ds
        pop     es
        ret
L186E6:
        cmp     ah, 4Dh
        jne     L186F1
        mov     ax, 2
        pop     ds
        pop     es
        ret
L186F1:
        cmp     ah, 4Eh
        jne     L186FC
        mov     ax, 2Bh
        pop     ds
        pop     es
        ret
L186FC:
        cmp     ah, 4Ah
        jne     L18707
        mov     ax, 2Dh
        pop     ds
        pop     es
        ret
L18707:
        cmp     ah, 4Ch
        jne     L18712
        mov     ax, 1Eh
        pop     ds
        pop     es
        ret
L18712:
        cmp     ax, 74E0h
        jne     L1871D
        mov     ax, 80h
        pop     ds
        pop     es
        ret
L1871D:
        cmp     ax, 73E0h
        jne     L18728
        mov     ax, 81h
        pop     ds
        pop     es
        ret
L18728:
        cmp     ax, 8DE0h
        jne     L18733
        mov     ax, 82h
        pop     ds
        pop     es
        ret
L18733:
        cmp     ax, 91E0h
        jne     L1873E
        mov     ax, 83h
        pop     ds
        pop     es
        ret
L1873E:
        cmp     ax, 7400h
        jne     L18749
        mov     ax, 80h
        pop     ds
        pop     es
        ret
L18749:
        cmp     ax, 7300h
        jne     L18754
        mov     ax, 81h
        pop     ds
        pop     es
        ret
L18754:
        cmp     ax, 8D00h
        jne     L1875F
        mov     ax, 82h
        pop     ds
        pop     es
        ret
L1875F:
        cmp     ax, 9100h
        jne     L1876A
        mov     ax, 83h
        pop     ds
        pop     es
        ret
L1876A:
        cmp     ax, 7700h
        jne     L18775
        mov     ax, 84h
        pop     ds
        pop     es
        ret
L18775:
        cmp     ax, 8400h
        jne     L18780
        mov     ax, 85h
        pop     ds
        pop     es
        ret
L18780:
        cmp     ax, 7500h
        jne     L1878B
        mov     ax, 86h
        pop     ds
        pop     es
        ret
L1878B:
        cmp     ax, 7600h
        jne     L18796
        mov     ax, 87h
        pop     ds
        pop     es
        ret
L18796:
        cmp     ax, 92Ah
        jne     L187A0
        sub     ax, ax
        pop     ds
        pop     es
        ret
L187A0:
        cmp     ax, 0E00Dh
        jne     L187AB
        mov     ax, 0Ch
        pop     ds
        pop     es
        ret
L187AB:
        cmp     ax, 1F13h
        jne     L187B6
        mov     ax, 90h
        pop     ds
        pop     es
        ret
L187B6:
        cmp     ax, 8500h
        jne     L187C1
        mov     ax, 91h
        pop     ds
        pop     es
        ret
L187C1:
        cmp     ax, 8600h
        jne     L187C9
        mov     ax, 92h
L187C9:
        mov     bx, offset L18194
        mov     dx, offset L181F8
        add     dx, 4
L187D2:
        mov     cx, word ptr cs:[bx]
        cmp     ax, cx
        je      L187E2
        add     bx, 4
        cmp     bx, dx
        je      L187E7
        jmp     short L187D2
L187E2:
        inc     bx
        inc     bx
        mov     ax, word ptr cs:[bx]
L187E7:
        pop     ds
        pop     es
        ret
_FUN_1858B ENDP

_FUN_187EA PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78C2
        pop     ds
        ret
_FUN_187EA ENDP

_FUN_187F5 PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78C4
        pop     ds
        ret
_FUN_187F5 ENDP

_FUN_18800 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr _g_78C2, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr _g_78C4, ax
        cmp     word ptr _g_78BE, 0
        je      L18828
        push    ax
        push    word ptr [bp+6]
        call    far ptr _FUN_1882B
        add     sp, 4
L18828:
        pop     ds
        pop     bp
        ret
_FUN_18800 ENDP

_FUN_1882B PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     cx, word ptr [bp+6]
        shl     cx, 1
        mov     dx, word ptr [bp+8]
        mov     ax, 4
        cli
        int     33h
        sti
        pop     ds
        pop     bp
        ret
_FUN_1882B ENDP

_FUN_18841 PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78CC
        pop     ds
        ret
_FUN_18841 ENDP

_FUN_1884C PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78CE
        pop     ds
        ret
_FUN_1884C ENDP

_FUN_18857 PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78D0
        pop     ds
        ret
_FUN_18857 ENDP

_FUN_18862 PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78CA
        sub     bx, bx
        mov     word ptr _g_78CA, bx
        pop     ds
        ret
_FUN_18862 ENDP

_FUN_18873 PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _g_78D2
        sub     bx, bx
        mov     word ptr _g_78D2, bx
        pop     ds
        ret
_FUN_18873 ENDP

_FUN_18884 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     word ptr _g_78D2, 1
        mov     ax, word ptr [bp+6]
        mov     word ptr _g_78CC, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr _g_78CE, ax
        pop     ds
        pop     bp
        ret
_FUN_18884 ENDP

_FUN_188A2 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     word ptr _g_78D2, 1
        mov     word ptr _g_78CA, 1
        mov     ax, word ptr [bp+6]
        mov     word ptr _g_78CC, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr _g_78CE, ax
        mov     ax, word ptr [bp+0Ah]
        mov     word ptr _g_78D0, ax
        pop     ds
        pop     bp
        ret
_FUN_188A2 ENDP

_FUN_188CC PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr [bp+0Ah]
        and     ax, 3
        cmp     ax, 0
        jne     L188E5
        pop     ds
        pop     ds
        pop     bp
        ret
L188E5:
        mov     word ptr _g_78D0, ax
        mov     word ptr _g_78CA, 1
        mov     word ptr _g_78D2, 1
        mov     ax, word ptr [bp+6]
        mov     word ptr _g_78CC, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr _g_78CE, ax
        sub     ax, ax
        pop     ds
        pop     ds
        pop     bp
        ret
_FUN_188CC ENDP

_FUN_18906 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78B8, 0
        jne     L18931
        cmp     word ptr _g_78D6, 0
        je      L1892B
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L1892B:
        mov     word ptr _g_78D6, 1
L18931:
        mov     ax, ds
        mov     es, ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        sub     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     si, word ptr [bp+6]
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, 3
        add     ax, bx
        sub     ax, 50h
        js      L1895A
        sub     bx, ax
L1895A:
        mov     ax, word ptr [bp+8]
        mov     cx, 50h
        mul     cx
        add     si, ax
        sub     di, di
        mov     word ptr es:_g_78E0[di], si
        add     di, 2
        mov     word ptr es:_g_78E0[di], bx
        add     di, 2
        mov     byte ptr [bp-6], bl
        mov     ax, word ptr [bp+8]
        mov     bx, 10h
        add     ax, bx
        sub     ax, 0C8h
        js      L18988
        sub     bx, ax
L18988:
        mov     word ptr es:_g_78E0[di], bx
        add     di, 2
        mov     word ptr [bp-4], bx
        mov     word ptr [bp-2], si
        sub     bl, bl
        mov     al, 4
        mov     dx, 3CEh
        out     dx, al
        inc     dx
L1899F:
        mov     al, bl
        out     dx, al
        sub     bh, bh
L189A4:
        mov     cx, word ptr [bp-4]
L189A7:
        lodsw
        mov     word ptr es:_g_78E0[di], ax
        add     di, 2
        add     si, 4Eh
        loop    L189A7
        mov     si, word ptr [bp-2]
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, byte ptr [bp-6]
        jne     L189A4
        inc     bl
        mov     si, word ptr [bp-2]
        cmp     bl, 4
        jne     L1899F
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_18906 ENDP

_FUN_189D9 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78B8, 0
        jne     L18A0B
        cmp     word ptr _g_78BA, 0
        jne     L18A0B
        cmp     word ptr _g_78D6, 0
        je      L18A05
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L18A05:
        mov     word ptr _g_78D6, 1
L18A0B:
        mov     ax, ds
        mov     es, ax
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     si, word ptr [bp+6]
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, 3
        add     ax, bx
        sub     ax, 50h
        js      L18A38
        sub     bx, ax
L18A38:
        mov     ax, word ptr [bp+8]
        mov     cx, 50h
        mul     cx
        add     si, ax
        sub     di, di
        mov     word ptr es:_g_7D90[di], si
        add     di, 2
        mov     word ptr es:_g_7D90[di], bx
        add     di, 2
        mov     byte ptr [bp-6], bl
        mov     ax, word ptr [bp+8]
        mov     bx, 10h
        add     ax, bx
        sub     ax, 0C8h
        js      L18A66
        sub     bx, ax
L18A66:
        mov     word ptr es:_g_7D90[di], bx
        add     di, 2
        mov     word ptr [bp-4], bx
        mov     word ptr [bp-2], si
        sub     bl, bl
        mov     al, 4
        mov     dx, 3CEh
        out     dx, al
        inc     dx
L18A7D:
        mov     al, bl
        out     dx, al
        sub     bh, bh
L18A82:
        mov     cx, word ptr [bp-4]
L18A85:
        lodsw
        mov     word ptr es:_g_7D90[di], ax
        add     di, 2
        add     si, 4Eh
        loop    L18A85
        mov     si, word ptr [bp-2]
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, byte ptr [bp-6]
        jne     L18A82
        inc     bl
        mov     si, word ptr [bp-2]
        cmp     bl, 4
        jne     L18A7D
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_189D9 ENDP

_FUN_18AB7 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, ds
        mov     es, ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        sub     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     si, word ptr [bp+6]
        shr     si, 1
        shr     si, 1
        mov     ax, si
        mov     bx, 3
        add     ax, bx
        sub     ax, 50h
        js      L18AEF
        sub     bx, ax
L18AEF:
        mov     ax, word ptr [bp+8]
        mov     cx, 50h
        mul     cx
        add     si, ax
        sub     di, di
        mov     word ptr es:_g_78E0[di], si
        add     di, 2
        mov     word ptr es:_g_78E0[di], bx
        add     di, 2
        mov     byte ptr [bp-6], bl
        mov     ax, word ptr [bp+8]
        mov     bx, 10h
        add     ax, bx
        sub     ax, 0C8h
        js      L18B1D
        sub     bx, ax
L18B1D:
        mov     word ptr es:_g_78E0[di], bx
        add     di, 2
        mov     word ptr [bp-4], bx
        mov     word ptr [bp-2], si
        sub     bl, bl
        mov     al, 4
        mov     dx, 3CEh
        out     dx, al
        inc     dx
L18B34:
        mov     al, bl
        out     dx, al
        sub     bh, bh
L18B39:
        mov     cx, word ptr [bp-4]
L18B3C:
        lodsw
        mov     word ptr es:_g_78E0[di], ax
        add     di, 2
        add     si, 4Eh
        loop    L18B3C
        mov     si, word ptr [bp-2]
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     si, ax
        cmp     bh, byte ptr [bp-6]
        jne     L18B39
        inc     bl
        mov     si, word ptr [bp-2]
        cmp     bl, 4
        jne     L18B34
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_18AB7 ENDP

_FUN_18B6E PROC FAR
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     es, ax
        mov     di, offset DGROUP:_g_78E0
        mov     si, offset DGROUP:_g_7D90
        mov     cx, 258h
        rep movsw
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_FUN_18B6E ENDP

_FUN_18B89 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78BA, 0
        jne     L18BA7
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L18BA7:
        sub     si, si
        mov     di, word ptr _g_78E0[si]
        add     si, 2
        mov     word ptr [bp-2], di
        mov     ax, word ptr _g_78E0[si]
        add     si, 2
        mov     byte ptr [bp-6], al
        mov     ax, word ptr _g_78E0[si]
        add     si, 2
        mov     word ptr [bp-4], ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        sub     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     es, ax
        mov     bl, 1
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
L18BE0:
        mov     al, bl
        out     dx, al
        sub     bh, bh
L18BE5:
        mov     cx, word ptr [bp-4]
L18BE8:
        mov     ax, word ptr _g_78E0[si]
        stosw
        add     si, 2
        add     di, 4Eh
        loop    L18BE8
        mov     di, word ptr [bp-2]
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, byte ptr [bp-6]
        jne     L18BE5
        shl     bl, 1
        mov     di, word ptr [bp-2]
        cmp     bl, 10h
        jne     L18BE0
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_18B89 ENDP

_FUN_18C19 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78BA, 0
        jne     L18C37
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L18C37:
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     es, ax
        sub     si, si
        mov     di, word ptr _g_78E0[si]
        add     si, 2
        mov     word ptr [bp-2], di
        mov     ax, word ptr _g_78E0[si]
        add     si, 2
        mov     byte ptr [bp-6], al
        mov     ax, word ptr _g_78E0[si]
        add     si, 2
        mov     word ptr [bp-4], ax
        mov     bl, 1
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
L18C74:
        mov     al, bl
        out     dx, al
        sub     bh, bh
L18C79:
        mov     cx, word ptr [bp-4]
L18C7C:
        mov     ax, word ptr _g_78E0[si]
        stosw
        add     si, 2
        add     di, 4Eh
        loop    L18C7C
        mov     di, word ptr [bp-2]
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, byte ptr [bp-6]
        jne     L18C79
        shl     bl, 1
        mov     di, word ptr [bp-2]
        cmp     bl, 10h
        jne     L18C74
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_18C19 ENDP

_FUN_18CAD PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        cmp     word ptr _g_78BA, 0
        jne     L18CCB
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
L18CCB:
        sub     si, si
        mov     di, word ptr _g_78E0[si]
        add     si, 2
        mov     word ptr [bp-2], di
        mov     ax, word ptr _g_78E0[si]
        add     si, 2
        mov     byte ptr [bp-6], al
        mov     ax, word ptr _g_78E0[si]
        add     si, 2
        mov     word ptr [bp-4], ax
        mov     ax, 0A800h
        mov     es, ax
        mov     bl, 1
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
L18CF9:
        mov     al, bl
        out     dx, al
        sub     bh, bh
L18CFE:
        mov     cx, word ptr [bp-4]
L18D01:
        mov     ax, word ptr _g_78E0[si]
        stosw
        add     si, 2
        add     di, 4Eh
        loop    L18D01
        mov     di, word ptr [bp-2]
        inc     bh
        sub     ah, ah
        mov     al, bh
        shl     ax, 1
        add     di, ax
        cmp     bh, byte ptr [bp-6]
        jne     L18CFE
        shl     bl, 1
        mov     di, word ptr [bp-2]
        cmp     bl, 10h
        jne     L18CF9
        pop     ds
        pop     es
        pop     di
        pop     si
        mov     sp, bp
        pop     bp
        ret
_FUN_18CAD ENDP

_FUN_18D32 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     dx, word ptr _g_78B8
        cmp     dx, 0
        je      L18D52
        mov     bx, word ptr [bp+6]
        mov     cx, word ptr [bp+8]
        call    far ptr _FUN_18D7E
L18D52:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_18D32 ENDP

_FUN_18D58 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     dx, word ptr _g_78B8
        cmp     dx, 0
        je      L18D78
        mov     bx, word ptr [bp+6]
        mov     cx, word ptr [bp+8]
        call    far ptr _FUN_18E4F
L18D78:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_18D58 ENDP

_FUN_18D7E PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    ds
        push    si
        push    di
        mov     ax, DGROUP
        mov     ds, ax
        cmp     dx, 0
        jne     L18D9A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L18D9A:
        dec     dx
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        add     dx, word ptr _g_E824
        mov     word ptr [bp-2], dx
        mov     dx, cx
        shl     dx, 1
        shl     dx, 1
        add     dx, cx
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, dx
        add     ax, 0A000h
        mov     es, ax
        mov     ax, 0C8h
        sub     ax, cx
        jbe     L18E47
        cmp     ax, 11h
        js      L18DD3
        mov     ax, 10h
L18DD3:
        mov     word ptr [bp-4], ax
        mov     ax, bx
        mov     ah, 1
        and     al, 3
        je      L18DE6
        mov     cl, al
        xor     ch, ch
L18DE2:
        shl     ah, 1
        loop    L18DE2
L18DE6:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     dx, bx
        shr     dx, 1
        shr     dx, 1
        mov     cx, 140h
        sub     cx, bx
        jbe     L18E47
        cmp     cx, 11h
        js      L18E01
        mov     cx, 10h
L18E01:
        mov     bl, cl
        mov     bh, byte ptr [bp-4]
        mov     si, 0
        mov     cx, word ptr [bp-2]
        mov     ds, cx
L18E0E:
        mov     di, dx
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
        mov     cl, bh
        xor     ch, ch
L18E1C:
        lodsb
        cmp     al, 0
        jne     L18E29
        add     di, 50h
        loop    L18E1C
        jmp     short L18E2F
        db      90h
L18E29:
        stosb
        add     di, 4Fh
        loop    L18E1C
L18E2F:
        mov     cl, 10h
        sub     cl, bh
        xor     ch, ch
        add     si, cx
        dec     bl
        je      L18E47
        shl     ah, 1
        cmp     ah, 9
        js      L18E45
        inc     dx
        mov     ah, 1
L18E45:
        jmp     short L18E0E
L18E47:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_18D7E ENDP

_FUN_18E4F PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    ds
        push    si
        push    di
        mov     ax, DGROUP
        mov     ds, ax
        cmp     dx, 0
        jne     L18E6B
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L18E6B:
        dec     dx
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        shl     dx, 1
        add     dx, word ptr _g_E824
        mov     word ptr [bp-2], dx
        mov     dx, cx
        shl     dx, 1
        shl     dx, 1
        add     dx, cx
        mov     ax, 1
        sub     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        add     ax, dx
        mov     es, ax
        mov     ax, 0C8h
        sub     ax, cx
        jbe     L18F1C
        cmp     ax, 11h
        js      L18EA8
        mov     ax, 10h
L18EA8:
        mov     word ptr [bp-4], ax
        mov     ax, bx
        mov     ah, 1
        and     al, 3
        je      L18EBB
        mov     cl, al
        xor     ch, ch
L18EB7:
        shl     ah, 1
        loop    L18EB7
L18EBB:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        mov     dx, bx
        shr     dx, 1
        shr     dx, 1
        mov     cx, 140h
        sub     cx, bx
        jbe     L18F1C
        cmp     cx, 11h
        js      L18ED6
        mov     cx, 10h
L18ED6:
        mov     bl, cl
        mov     bh, byte ptr [bp-4]
        mov     si, 0
        mov     cx, word ptr [bp-2]
        mov     ds, cx
L18EE3:
        mov     di, dx
        mov     dx, 3C5h
        mov     al, ah
        out     dx, al
        mov     dx, di
        mov     cl, bh
        xor     ch, ch
L18EF1:
        lodsb
        cmp     al, 0
        jne     L18EFE
        add     di, 50h
        loop    L18EF1
        jmp     short L18F04
        db      90h
L18EFE:
        stosb
        add     di, 4Fh
        loop    L18EF1
L18F04:
        mov     cl, 10h
        sub     cl, bh
        xor     ch, ch
        add     si, cx
        dec     bl
        je      L18F1C
        shl     ah, 1
        cmp     ah, 9
        js      L18F1A
        inc     dx
        mov     ah, 1
L18F1A:
        jmp     short L18EE3
L18F1C:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_18E4F ENDP

_FUN_18F24 PROC FAR
        mov     ax, word ptr _g_8246
        mov     es, ax
        mov     ax, 0FFFFh
        mov     di, 0
        mov     cx, word ptr _g_8248
        shl     cx, 1
L18F35:
        stosw
        loop    L18F35
        mov     ax, 0
        mov     word ptr _g_8240, ax
        mov     word ptr _g_8242, ax
        ret
_FUN_18F24 ENDP

_FUN_18F42 PROC FAR
        mov     word ptr _g_8242, 0
        ret
_FUN_18F42 ENDP

_FUN_18F49 PROC FAR
        mov     word ptr _g_8244, 1
        ret
_FUN_18F49 ENDP

_FUN_18F50 PROC FAR
        mov     ax, word ptr _g_8246
        mov     es, ax
        mov     ax, 0FFFFh
        mov     di, word ptr _g_8240
        shr     di, 1
        mov     bx, word ptr _g_8248
        cmp     di, bx
        je      L18F67
        stosw
L18F67:
        mov     word ptr _g_8244, 0
        ret
_FUN_18F50 ENDP

_FUN_18F6E PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     word ptr _g_8240, 0
        mov     ax, word ptr _g_8246
        mov     es, ax
        mov     ax, 0FFFFh
        xor     di, di
        mov     bx, word ptr _g_8248
        shl     bx, 1
        jmp     short L18F8D
        db      90h
L18F8B:
        inc     di
        inc     di
L18F8D:
        cmp     word ptr es:[di], ax
        je      L18F96
        cmp     di, bx
        jne     L18F8B
L18F96:
        mov     word ptr _g_8240, di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
        mov     ax, word ptr _g_8244
        retf
_FUN_18F6E ENDP

_FUN_18FA5 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    es
        push    si
        push    di
        mov     ax, word ptr _g_8246
        mov     es, ax
        mov     si, word ptr _g_8240
        mov     cx, word ptr _g_8248
        shl     cx, 1
        cmp     si, cx
        jne     L18FC9
        call    _FUN_18F50
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     bp
        ret
L18FC9:
        mov     di, si
        shr     di, 1
        add     di, cx
        mov     ax, word ptr [bp+6]
        mov     word ptr es:[si], ax
        mov     ax, word ptr [bp+8]
        xor     ah, ah
        mov     byte ptr es:[di], al
        mov     ax, word ptr [bp+0Ah]
        add     di, word ptr _g_8248
        mov     byte ptr es:[di], al
        inc     si
        inc     si
        mov     word ptr _g_8240, si
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     bp
        ret
_FUN_18FA5 ENDP

_FUN_18FF3 PROC FAR
        push    ds
        push    es
        push    si
        push    di
        mov     ax, word ptr _g_8246
        mov     es, ax
        mov     si, word ptr _g_8242
        mov     ax, word ptr _g_8240
        cmp     ax, si
        jne     L19010
L19007:
        call    _FUN_18F50
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
L19010:
        mov     cx, word ptr _g_8248
        shl     cx, 1
        mov     di, si
        shr     di, 1
        add     di, cx
        xor     bx, bx
        mov     ax, word ptr es:[si]
        cmp     ax, 0FFFFh
        je      L19007
        mov     bl, byte ptr es:[di]
        xor     cx, cx
        add     di, word ptr _g_8248
        mov     cl, byte ptr es:[di]
        push    cx
        push    bx
        push    ax
        call    _FUN_188A2
        cmp     cl, 0
        jne     L19042
        call    _FUN_18862
L19042:
        call    _FUN_18800
        mov     ax, word ptr _g_78C6
        cmp     ax, 2
        jb      L19052
        call    _FUN_18240
L19052:
        call    _FUN_18B89
        call    _FUN_18906
        call    _FUN_18D32
        add     sp, 6
        inc     si
        inc     si
        mov     word ptr _g_8242, si
        pop     di
        pop     si
        pop     es
        pop     ds
        ret
_FUN_18FF3 ENDP

S18190_TEXT ENDS
        END
