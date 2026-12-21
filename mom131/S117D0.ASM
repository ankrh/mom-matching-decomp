; Segment at file offset 0x117D0, written in assembly (ASSEMBLY.md: TASM segments).
        .386

        EXTRN   _FUN_07246:FAR
        EXTRN   _FUN_0726C:FAR
        EXTRN   _FUN_127AF:FAR
        EXTRN   _FUN_18240:FAR
        EXTRN   _FUN_1852C:FAR
        EXTRN   _FUN_18544:FAR
        EXTRN   _FUN_187EA:FAR
        EXTRN   _FUN_187F5:FAR
        EXTRN   _FUN_189D9:FAR
        EXTRN   _FUN_18B6E:FAR
        EXTRN   _FUN_18C19:FAR
        EXTRN   _FUN_18D58:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC USE16 'DATA'
        EXTRN   _g_76EE:WORD
        PUBLIC  _g_7898
        db      0, 0, 1, 2, 4, 8
_g_7898 dw      0
        db      1, 2, 4, 8, 0, 0, 1, 2, 4, 8, 1, 2
        db      4, 8, 1, 2, 4, 8, 0, 0, 1, 2, 4, 8
        db      0, 0, 1, 2, 4, 8
        db      4 dup (0)
_DATA   ENDS

S117D0_TEXT SEGMENT BYTE PUBLIC USE16 'CODE'
        ASSUME  CS:S117D0_TEXT, DS:DGROUP
        PUBLIC  _FUN_11964, _FUN_11AEB, _FUN_11C93, _FUN_11D42, _FUN_11DD5
        PUBLIC  _FUN_11E87, _FUN_11F3A, _FUN_12010, _FUN_120EA, _FUN_12291
        PUBLIC  _FUN_1229E, _FUN_122DD, _FUN_1238D, _FUN_12446

        db      0
L117DE LABEL BYTE
        db      2, 2, 2, 1, 1, 3, 0, 3
        db      3, 2, 0, 1, 3, 3, 1, 3
        db      3, 0, 3, 1, 2, 3, 0, 2
        db      1, 1, 2, 2, 1, 1, 3, 3
        db      2, 3, 3, 0, 2, 3, 0, 2
        db      0, 3, 2, 0, 2, 0, 0, 3
        db      1, 0, 1, 1, 1, 3, 3, 1
        db      1, 0, 0, 2, 1, 1, 2, 1
        db      0, 0, 0, 3, 3, 1, 1, 2
        db      2, 1, 2, 2, 0, 2, 3, 1
        db      2, 2, 2, 0, 0, 0, 1, 1
        db      0, 2, 0, 3, 2, 2, 1, 0
        db      3, 1, 2, 3, 0, 0, 1, 0
        db      2, 2, 3, 2, 1, 1, 2, 2
        db      0, 3, 0, 0, 2, 0, 0, 3
        db      3, 1, 2, 1, 0, 0, 1, 3
        db      1, 1, 1, 0, 0, 2, 3, 1
        db      0, 3, 3, 0, 1, 0, 0, 0
        db      1, 3, 1, 3, 3, 2, 2, 3
        db      2, 0, 1, 1, 0, 3, 0, 2
        db      0, 2, 1, 1, 3, 1, 2, 1
        db      3, 1, 0, 1, 3, 3, 1, 1
        db      3, 2, 3, 2, 3, 1, 1, 2
        db      0, 2, 3, 3, 2, 2, 0, 2
        db      3, 3, 3, 2, 2, 0, 2, 0
        db      1, 0, 1, 3, 2, 1, 2, 2
        db      0, 1, 0, 2, 1, 1, 3, 0
        db      3, 3, 3, 0, 3, 0, 2, 1
        db      1, 0, 0, 2, 1, 2, 3, 3
        db      1, 0, 1, 3, 0, 2, 3, 0
        db      2, 1, 2, 3, 0, 2, 2, 0
        db      2, 3, 1, 0, 3, 3, 3, 0
L118DE LABEL BYTE
        db      0, 3, 1Eh, 12h, 1Ch, 16h, 1Dh, 0Ch
        db      22h, 2Fh, 1Fh, 20h, 7, 31h, 2Eh, 0Eh
        db      26h, 2Bh, 23h, 28h, 0Bh, 9, 24h, 4
        db      21h, 1Ah, 27h, 0Fh, 5, 15h, 2, 10h
        db      19h, 0Ah, 30h, 0Dh, 18h, 25h, 11h, 13h
        db      2Ch, 6, 8, 14h, 1, 17h, 29h, 1Bh
        db      2Dh, 2Ah
L11910 LABEL BYTE
        db      2, 9, 1Eh, 26h, 0Dh, 1Bh, 1Fh, 1
        db      13h, 8, 18h, 24h, 25h, 1Ah, 0, 0Bh
        db      17h, 20h, 16h, 0Ch, 10h, 14h, 1Dh, 12h
        db      1Ch, 7, 0Ah, 23h, 0Eh, 19h, 5, 21h
        db      0Fh, 15h, 4, 11h, 6, 3, 27h, 22h
        db      0, 0, 0, 0
L1193C LABEL BYTE
        db      0, 0
L1193E LABEL BYTE
        db      0, 0
L11940 LABEL BYTE
        db      0, 0
L11942 LABEL BYTE
        db      0, 0
L11944 LABEL BYTE
        db      0, 0
L11946 LABEL BYTE
        db      0, 0
L11948 LABEL BYTE
        db      0, 0
L1194A LABEL BYTE
        db      0, 0
L1194C LABEL BYTE
        db      0, 0
L1194E LABEL BYTE
        db      0, 0, 0, 0
L11952 LABEL BYTE
        db      0, 0
L11954 LABEL BYTE
        db      0, 0
L11956 LABEL BYTE
        db      0, 0
L11958 LABEL BYTE
        db      0, 0
L1195A LABEL BYTE
        db      0, 0
L1195C LABEL BYTE
        db      0, 0
L1195E LABEL BYTE
        db      0, 0
L11960 LABEL BYTE
        db      0, 0
L11962 LABEL BYTE
        db      0, 0
_FUN_11964 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 12h
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _FUN_12291
        mov     word ptr [bp-0Ch], 0
        mov     word ptr [bp-10h], 13Fh
        mov     word ptr [bp-0Eh], 0
        mov     word ptr [bp-12h], 31h
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     word ptr cs:L1193C, 4
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
L119BA:
        mov     ax, word ptr cs:L1193C
        dec     ax
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        mov     word ptr cs:L11940, ax
        mov     word ptr cs:L1193E, 27h
L119D6:
        mov     word ptr cs:L11942, 31h
L119DD:
        mov     bx, word ptr cs:L11942
        mov     bl, byte ptr cs:L118DE[bx]
        xor     bh, bh
        mov     cx, bx
        mov     dx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, bx
        add     cx, word ptr cs:L1193E
        cmp     cx, 28h
        js      short L11A12
        sub     cx, 28h
        cmp     cx, 28h
        js      short L11A12
        sub     cx, 28h
L11A12:
        mov     bx, cx
        mov     bl, byte ptr cs:L11910[bx]
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        add     ax, bx
        mov     si, ax
        mov     di, ax
        add     cx, dx
        add     cx, word ptr cs:L11940
        xor     ch, ch
        mov     bx, cx
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        mov     cl, ah
        mov     ah, 1
        cmp     cl, 0
        je      short L11A4E
L11A4A:
        shl     ah, 1
        loop    short L11A4A
L11A4E:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        sub     si, 0FA1h
        sub     di, 0FA1h
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        sub     si, 2EE0h
        sub     di, 2EE0h
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        mov     cl, ah
        mov     ah, 1
        cmp     cl, 0
        je      short L11A9A
L11A96:
        shl     ah, 1
        loop    short L11A96
L11A9A:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        sub     si, 0FA1h
        sub     di, 0FA1h
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        dec     word ptr cs:L11942
        js      short L11ACA
        jmp     near ptr L119DD
L11ACA:
        dec     word ptr cs:L1193E
        js      short L11AD4
        jmp     near ptr L119D6
L11AD4:
        dec     word ptr cs:L1193C
        je      short L11ADE
        jmp     near ptr L119BA
L11ADE:
        call    far ptr _FUN_1229E
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_11964 ENDP

_FUN_11AEB PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 12h
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _FUN_12291
        mov     word ptr [bp-0Ch], 0
        mov     word ptr [bp-10h], 13Fh
        mov     word ptr [bp-0Eh], 0
        mov     word ptr [bp-12h], 31h
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     word ptr cs:L1193C, 4
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
L11B41:
        mov     ax, word ptr cs:L1193C
        dec     ax
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        mov     word ptr cs:L11940, ax
        mov     word ptr cs:L1193E, 27h
L11B5D:
        mov     word ptr cs:L11942, 31h
L11B64:
        mov     bx, word ptr cs:L11942
        mov     bl, byte ptr cs:L118DE[bx]
        xor     bh, bh
        mov     cx, bx
        mov     dx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, bx
        add     cx, word ptr cs:L1193E
        cmp     cx, 28h
        js      short L11B99
        sub     cx, 28h
        cmp     cx, 28h
        js      short L11B99
        sub     cx, 28h
L11B99:
        mov     bx, cx
        mov     bl, byte ptr cs:L11910[bx]
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        add     ax, bx
        mov     si, ax
        mov     di, ax
        add     cx, dx
        add     cx, word ptr cs:L11940
        xor     ch, ch
        mov     bx, cx
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        mov     cl, ah
        mov     ah, 1
        cmp     cl, 0
        je      short L11BD5
L11BD1:
        shl     ah, 1
        loop    short L11BD1
L11BD5:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        sub     si, 0FA1h
        sub     di, 0FA1h
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        sub     si, 2EE0h
        sub     di, 2EE0h
        mov     ah, byte ptr cs:L117DE[bx]
        inc     bl
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        mov     cl, ah
        mov     ah, 1
        cmp     cl, 0
        je      short L11C21
L11C1D:
        shl     ah, 1
        loop    short L11C1D
L11C21:
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        sub     si, 0FA1h
        sub     di, 0FA1h
        movsb
        add     si, 1F3Fh
        add     di, 1F3Fh
        movsb
        dec     word ptr cs:L11942
        js      short L11C51
        jmp     near ptr L11B64
L11C51:
        dec     word ptr cs:L1193E
        js      short L11C5B
        jmp     near ptr L11B5D
L11C5B:
        dec     word ptr cs:L1193C
        je      short L11C86
        push    ax
        push    bx
        push    cx
        push    dx
        push    ds
        push    es
        push    si
        push    di
        call    _FUN_07246
        mov     ax, 3
        push    ax
        call    _FUN_0726C
        add     sp, 2
        pop     di
        pop     si
        pop     es
        pop     ds
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        jmp     near ptr L11B41
L11C86:
        call    far ptr _FUN_1229E
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_11AEB ENDP

_FUN_11C93 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _FUN_12291
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11944, 0
L11CD5:
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L11CE3:
        mov     ax, word ptr cs:L11944
        mov     si, ax
        mov     di, ax
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     cx, 0C8h
L11D06:
        movsb
        add     si, 4Fh
        add     di, 4Fh
        loop    short L11D06
        mov     cx, 3E8h
L11D12:
        nop
        loop    short L11D12
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11CE3
        inc     word ptr cs:L11944
        mov     ax, word ptr cs:L11944
        cmp     ax, 50h
        jne     short L11CD5
        call    far ptr _FUN_1229E
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_11C93 ENDP

_FUN_11D42 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     es, ax
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L11D6C:
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     dx, 64h
        mov     si, 52h
        mov     di, 50h
L11D8D:
        mov     cx, 27h
        rep movsw
        add     si, 52h
        add     di, 52h
        dec     dx
        jne     short L11D8D
        mov     dx, 64h
        mov     si, 4Ch
        mov     di, 4Eh
L11DA4:
        mov     cx, 27h
L11DA7:
        movsw
        sub     si, 4
        sub     di, 4
        loop    short L11DA7
        add     si, 0EEh
        add     di, 0EEh
        dec     dx
        jne     short L11DA4
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11D6C
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_11D42 ENDP

_FUN_11DD5 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds
        shl     word ptr [bp+6], 1
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L1194A, ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L11E23:
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     di, 0
        mov     si, 4Eh
        sub     si, word ptr cs:L1194A
        mov     cx, 64h
L11E49:
        movsw
        add     si, 9Eh
        add     di, 9Eh
        loop    short L11E49
        mov     di, 9Eh
        mov     si, 50h
        add     si, word ptr cs:L1194A
        mov     cx, 64h
L11E62:
        movsw
        add     si, 9Eh
        add     di, 9Eh
        loop    short L11E62
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11E23
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_11DD5 ENDP

_FUN_11E87 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 8
        push    es
        push    di
        push    si
        push    ds
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L1194E, ax
        mov     ax, word ptr [bp+8]
        mov     word ptr cs:L1194C, ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     ds, ax
        mov     es, ax
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L11EBF:
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     dx, word ptr cs:L1194C
        mov     si, word ptr cs:L1194E
        mov     di, si
        add     si, 52h
        add     di, 50h
L11EE9:
        mov     cx, 27h
        rep movsw
        add     si, 52h
        add     di, 52h
        dec     dx
        jne     short L11EE9
        mov     dx, word ptr cs:L1194C
        mov     si, word ptr cs:L1194E
        mov     di, si
        add     si, 4Ch
        add     di, 4Eh
L11F09:
        mov     cx, 27h
L11F0C:
        movsw
        sub     si, 4
        sub     di, 4
        loop    short L11F0C
        add     si, 0EEh
        add     di, 0EEh
        dec     dx
        jne     short L11F09
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11EBF
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_11E87 ENDP

_FUN_11F3A PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds
        shl     word ptr [bp+6], 1
        mov     ax, word ptr [bp+8]
        mov     word ptr cs:L1194E, ax
        mov     ax, word ptr [bp+0Ah]
        mov     word ptr cs:L1194C, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L1194A, ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L11F96:
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     di, word ptr cs:L1194E
        mov     si, di
        add     si, 4Eh
        sub     si, word ptr cs:L1194A
        mov     cx, word ptr cs:L1194C
L11FC2:
        movsw
        add     si, 9Eh
        add     di, 9Eh
        add     si, 2
        loop    short L11FC2
        mov     di, word ptr cs:L1194E
        mov     si, di
        add     di, 9Eh
        add     si, 50h
        add     si, word ptr cs:L1194A
        mov     cx, word ptr cs:L1194C
L11FE8:
        movsw
        add     si, 9Eh
        add     di, 9Eh
        sub     si, 2
        loop    short L11FE8
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L11F96
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_11F3A ENDP

_FUN_12010 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    di
        push    si
        push    ds
        call    far ptr _FUN_12291
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     ax, word ptr cs:L1195A
        mov     es, ax
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     word ptr cs:L11944, 28h
L12052:
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L12060:
        mov     ax, word ptr cs:L11944
        mov     si, ax
        mov     di, ax
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        push    si
        push    di
        mov     cx, 0C8h
L12085:
        movsb
        add     si, 4Fh
        add     di, 4Fh
        loop    short L12085
        pop     si
        pop     di
        mov     bx, si
        sub     bx, 28h
        mov     ax, 27h
        sub     ax, bx
        mov     si, ax
        mov     bx, di
        sub     bx, 28h
        mov     ax, 27h
        sub     ax, bx
        mov     di, ax
        mov     cx, 0C8h
L120AB:
        movsb
        add     si, 4Fh
        add     di, 4Fh
        loop    short L120AB
        mov     cx, 7D0h
L120B7:
        nop
        loop    short L120B7
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L12060
        inc     word ptr cs:L11944
        mov     ax, word ptr cs:L11944
        cmp     ax, 50h
        je      short L120DD
        jmp     near ptr L12052
L120DD:
        call    far ptr _FUN_1229E
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_12010 ENDP

_FUN_120EA PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     ax, word ptr [bp+0Ah]
        cmp     ax, word ptr [bp+6]
        jns     short L12133
        mov     si, ax
        mov     ax, word ptr [bp+6]
        mov     word ptr [bp+0Ah], ax
        mov     word ptr [bp+6], si
        mov     si, word ptr [bp+0Ch]
        mov     ax, word ptr [bp+8]
        mov     word ptr [bp+0Ch], ax
        mov     word ptr [bp+8], si
L12133:
        mov     ax, word ptr [bp+6]
        mov     bx, word ptr [bp+8]
        mov     cx, word ptr [bp+0Ah]
        mov     dx, word ptr [bp+0Ch]
        sub     cx, ax
        sub     dx, bx
        mov     word ptr cs:L11956, 5
        jns     short L12155
        neg     dx
        mov     word ptr cs:L11956, 0FFFBh
L12155:
        cmp     cx, dx
        jns     short L1217E
        inc     dx
        mov     word ptr cs:L11958, dx
        mov     word ptr cs:L11954, 100h
        dec     dx
        je      short L1219C
        mov     bx, dx
        mov     ah, cl
        xor     al, al
        mov     dl, ch
        xor     dh, dh
        mov     cx, bx
        div     cx
        mov     word ptr cs:L11952, ax
        jmp     short L1219C
        db      90h
L1217E:
        inc     cx
        mov     word ptr cs:L11958, cx
        dec     cx
        je      short L1219C
        mov     word ptr cs:L11952, 100h
        mov     ah, dl
        xor     al, al
        mov     dl, dh
        xor     dh, dh
        div     cx
        mov     word ptr cs:L11954, ax
L1219C:
        cmp     word ptr [bp+0Eh], 0
        je      short L121C0
        mov     ax, word ptr cs:L11958
        shl     ax, 1
        mov     word ptr cs:L11958, ax
        mov     ax, word ptr cs:L11952
        shr     ax, 1
        mov     word ptr cs:L11952, ax
        mov     ax, word ptr cs:L11954
        shr     ax, 1
        mov     word ptr cs:L11954, ax
L121C0:
        mov     bx, word ptr [bp+8]
        mov     ax, bx
        shl     ax, 1
        shl     ax, 1
        add     ax, bx
        mov     bx, ax
        mov     cx, word ptr [bp+6]
        add     ax, word ptr cs:L1195A
        mov     es, ax
        add     bx, word ptr cs:L1195C
        mov     ds, bx
        mov     ax, cx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax
        mov     ax, 1
        and     cx, 3
        mov     word ptr cs:L1195E, cx
        je      short L121F5
        shl     ax, cl
L121F5:
        xor     ah, ah
        mov     word ptr cs:L11946, ax
        mov     bx, 80h
        mov     cx, 80h
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L1195E
        out     dx, al
        mov     si, di
        jmp     short L1227D
        db      90h
L1221E:
        add     bx, word ptr cs:L11952
        cmp     bh, 0
        je      short L1225F
        xor     bh, bh
        inc     byte ptr cs:L1195E
        mov     al, byte ptr cs:L11946
        shl     al, 1
        cmp     al, 9
        js      short L12243
        mov     byte ptr cs:L1195E, 0
        mov     al, 1
        inc     di
        inc     si
L12243:
        mov     byte ptr cs:L11946, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L1195E
        out     dx, al
L1225F:
        add     cx, word ptr cs:L11954
        cmp     ch, 0
        je      short L1227D
        xor     ch, ch
        mov     dx, es
        add     dx, word ptr cs:L11956
        mov     es, dx
        mov     dx, ds
        add     dx, word ptr cs:L11956
        mov     ds, dx
L1227D:
        movsb
        dec     si
        dec     di
        dec     word ptr cs:L11958
        je      short L12289
        jmp     short L1221E
L12289:
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_120EA ENDP

_FUN_12291 PROC FAR
        push    ds
        mov     ax, ds
        mov     word ptr _g_7898, ax
        call    _FUN_1852C
        pop     ds
        ret
_FUN_12291 ENDP

_FUN_1229E PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr ds:[7898h]
        mov     ds, ax
        call    _FUN_187F5
        push    ax
        call    _FUN_187EA
        push    ax
        call    _FUN_18240
        call    _FUN_189D9
        call    _FUN_18D58
        add     sp, 4
        call    _FUN_127AF
        call    _FUN_18C19
        call    _FUN_18B6E
        call    _FUN_18544
        pop     ds
        ret
_FUN_1229E ENDP

_FUN_122DD PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds
        shl     word ptr [bp+6], 1
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L1194A, ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     es, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L12321:
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     ax, word ptr cs:L1195A
        mov     ds, ax
        mov     dx, 0C8h
        mov     si, 52h
        mov     di, 50h
L12348:
        mov     cx, 27h
        rep movsw
        add     si, 2
        add     di, 2
        dec     dx
        jne     short L12348
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     di, 9Eh
        mov     si, 50h
        add     si, word ptr cs:L1194A
        mov     cx, 0C8h
L1236A:
        movsw
        add     si, 4Eh
        add     di, 4Eh
        loop    short L1236A
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L12321
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_122DD ENDP

_FUN_1238D PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    si
        push    ds
        shl     word ptr [bp+6], 1
        mov     ax, word ptr [bp+6]
        mov     word ptr cs:L1194A, ax
        mov     ax, word ptr _g_76EE
        mov     ah, al
        xor     al, al
        shl     ax, 1
        shl     ax, 1
        add     ax, 0A000h
        mov     word ptr cs:L1195A, ax
        mov     es, ax
        mov     bx, 0A400h
        sub     bx, ax
        add     bx, 0A000h
        mov     word ptr cs:L1195C, bx
        mov     word ptr cs:L11946, 1
        mov     word ptr cs:L11948, 0
L123D1:
        mov     dx, 3CEh
        mov     al, 4
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11948
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, byte ptr cs:L11946
        out     dx, al
        mov     ax, word ptr cs:L1195A
        mov     ds, ax
        mov     dx, 0C8h
        mov     si, 4Ch
        mov     di, 4Eh
L123F8:
        mov     cx, 27h
L123FB:
        movsw
        sub     si, 4
        sub     di, 4
        loop    short L123FB
        add     si, 9Eh
        add     di, 9Eh
        dec     dx
        jne     short L123F8
        mov     ax, word ptr cs:L1195C
        mov     ds, ax
        mov     di, 0
        mov     si, 4Eh
        sub     si, word ptr cs:L1194A
        mov     cx, 0C8h
L12423:
        movsw
        add     si, 4Eh
        add     di, 4Eh
        loop    short L12423
        inc     word ptr cs:L11948
        shl     word ptr cs:L11946, 1
        cmp     word ptr cs:L11946, 10h
        jne     short L123D1
        pop     ds
        pop     si
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_1238D ENDP

_FUN_12446 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    ds
        push    es
        push    si
        push    di
        mov     bx, 1
        sub     bx, word ptr _g_76EE
        mov     bh, bl
        xor     bl, bl
        shl     bx, 1
        shl     bx, 1
        add     bx, 0A000h
        mov     es, bx
        mov     ax, word ptr [bp+8]
        mov     cx, 50h
        mul     cx
        mov     word ptr cs:L11960, ax
        mov     di, ax
        mov     ax, word ptr [bp+6]
        shr     ax, 1
        shr     ax, 1
        add     di, ax
        mov     word ptr cs:L11962, di
        mov     bx, word ptr [bp+6]
        and     bx, 3
        add     bx, 789Ah
        mov     bh, byte ptr [bx]
        xor     bl, bl
        mov     ax, 0A800h
        mov     ds, ax
L12494:
        mov     al, 4
        mov     dx, 3CEh
        out     dx, al
        inc     dx
        mov     al, bl
        out     dx, al
        mov     dx, 3C4h
        mov     al, 2
        out     dx, al
        inc     dx
        mov     al, bh
        out     dx, al
        xor     si, si
        mov     cx, 1F40h
        mov     ax, word ptr cs:L11960
        shr     ax, 1
        sub     cx, ax
        rep movsw
        inc     bl
        shl     bh, 1
        cmp     bh, 9
        js      short L124C7
        mov     bh, 1
        inc     word ptr cs:L11962
L124C7:
        mov     di, word ptr cs:L11962
        cmp     bl, 4
        jne     short L12494
        pop     di
        pop     si
        pop     es
        pop     ds
        mov     sp, bp
        pop     bp
        ret
_FUN_12446 ENDP

S117D0_TEXT ENDS
        END
