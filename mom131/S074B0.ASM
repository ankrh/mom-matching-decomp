; Segment at file offset 0x74B0, written in assembly (ASSEMBLY.md: TASM segments).

        EXTRN   _FUN_1852C:FAR
        EXTRN   _FUN_18544:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S074B0_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S074B0_TEXT, DS:DGROUP
        PUBLIC  _FUN_074B0, _FUN_07530

_FUN_074B0 PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
        push    es
        push    di
        push    ds
        push    si
        push    ds
        call    _FUN_1852C
        mov     ah, 2Fh
        int     21h
        add     bx, 1Eh
        mov     word ptr [bp-4], bx
        mov     bx, es
        mov     word ptr [bp-2], bx
        mov     si, word ptr [bp+6]
        lodsb
        cmp     al, 0
        je      L074E8
        push    ds
        mov     ah, 4Eh
        mov     cx, 0
        mov     dx, word ptr [bp+6]
        int     21h
        pop     ds
        jb      L07516
        jmp     short L074EE
        db      90h
L074E8:
        mov     ah, 4Fh
        int     21h
        jb      L07516
L074EE:
        mov     ax, ds
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     si, word ptr [bp-4]
        mov     ax, word ptr [bp-2]
        mov     ds, ax
L074FD:
        lodsb
        stosb
        cmp     al, 0
        jne     L074FD
        mov     ax, 0FFFFh
        pop     ds
        push    ax
        call    _FUN_18544
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
L07516:
        mov     al, 0
        mov     si, word ptr [bp+8]
        mov     byte ptr [si], al
        mov     ax, 0
        pop     ds
        push    ax
        call    _FUN_18544
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_FUN_074B0 ENDP

_FUN_07530 PROC FAR
        push    es
        push    di
        push    ds
        push    si
        mov     dx, 0
        mov     ah, 36h
        int     21h
        cmp     ax, 0FFFFh
        je      L07547
        mul     cx
        mul     bx
        jmp     short L0754D
        db      90h
L07547:
        mov     dx, 0FFFFh
        mov     ax, 0FFFFh
L0754D:
        pop     si
        pop     ds
        pop     di
        pop     es
        ret
_FUN_07530 ENDP

S074B0_TEXT ENDS
        END
