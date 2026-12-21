; Segment at file offset 0x7980, written in assembly (ASSEMBLY.md: TASM segments).
; Far memory: blocks allocated and freed through DOS, a check of the signature the far
; allocator (FUN_07B8F and the others in I0CF70.C) writes into a block's header, and reads and
; writes of bytes, words and doublewords at segment:offset addresses given as two ints.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S07980_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S07980_TEXT, DS:DGROUP
        PUBLIC  _FUN_0798E, _FUN_079C6, _FUN_079E5, _FUN_07A02, _FUN_07A29
        PUBLIC  _FUN_07A3D, _FUN_07A4F, _FUN_07A68, _FUN_07A7D, _FUN_07A92

; Stack slots of FUN_0798E (far call: [bp+2] return offset, [bp+4] return segment)
alloc_paras     EQU     <word ptr [bp+6]>       ; paragraphs wanted, not counting the header

; unsigned far FUN_0798E(unsigned alloc_paras)
;
; Allocates alloc_paras ([bp+6]) paragraphs and one more for a header through DOS, and writes
; the header at offset 0 of the block: the signature 12FAh, 4ECFh, the block's size in
; paragraphs (alloc_paras + 1) and 1. (The far allocator's header, which FUN_07A02 checks, has
; the same words at offset 4.)
;
; Returns AX: the block's segment, or 0 if DOS has no block that large. Changes AX and BX;
; saves SI, DI, ES and DS.
_FUN_0798E PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Ask DOS for the block, header paragraph included; carry set if it cannot
        mov     bx, alloc_paras
        inc     bx
        mov     ah, DOS_ALLOCATE
        int     INT_DOS
        jb      L079BD

        ; Write the header at the block's start: signature, size, 1
        mov     es, ax
        mov     di, 0
        mov     ax, 12FAh
        stosw
        mov     ax, 4ECFh
        stosw
        mov     ax, alloc_paras
        inc     ax
        stosw
        mov     ax, 1
        stosw

        ; Return the block's segment
        mov     ax, es
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Out of memory: return 0
L079BD:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0798E ENDP

; Stack slots of FUN_079C6 (far call: [bp+2] return offset, [bp+4] return segment)
raw_paras       EQU     <word ptr [bp+6]>       ; paragraphs wanted

; unsigned far FUN_079C6(unsigned raw_paras)
;
; Allocates raw_paras ([bp+6]) paragraphs through DOS, with no header.
;
; Returns AX: the block's segment, or 0 if DOS has no block that large. Changes AX and BX;
; saves SI, DI, ES and DS.
_FUN_079C6 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Ask DOS for the block; on success AX already holds its segment
        mov     bx, raw_paras
        mov     ah, DOS_ALLOCATE
        int     INT_DOS
        jb      L079DC
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Out of memory: return 0
L079DC:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_079C6 ENDP

; Stack slots of FUN_079E5 (far call: [bp+2] return offset, [bp+4] return segment)
free_seg        EQU     <word ptr [bp+6]>       ; segment one paragraph past the block's start

; void far FUN_079E5(unsigned free_seg)
;
; Frees through DOS the block that starts one paragraph below free_seg ([bp+6]), first zeroing
; its first word so that the freed block no longer carries a header's signature.
;
; Returns nothing (AX holds DOS's result). Changes AX and BX; saves SI, DI and ES.
_FUN_079E5 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es

        ; Point ES at the block's start and wipe its first word
        mov     bx, free_seg
        dec     bx
        mov     es, bx
        mov     bx, 0
        mov     word ptr es:[bx], 0

        ; Give the block at ES back to DOS
        mov     ah, DOS_FREE
        int     INT_DOS

        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_079E5 ENDP

; int far FUN_07A02(unsigned seg)
;
; Checks that the far allocator's header at segment seg ([bp+6]) carries its signature:
; the words 12FAh at offset 4 and 4ECFh at offset 6.
;
; Returns AX: 0FFFFh if both match, else 0. Changes AX; saves DS and SI.
_FUN_07A02 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        mov     si, 4
        lodsw
        cmp     ax, 12FAh
        jne     L07A22
        lodsw
        cmp     ax, 4ECFh
        jne     L07A22
        mov     ax, 0FFFFh
        pop     si
        pop     ds
        pop     bp
        ret
L07A22:
        mov     ax, 0
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A02 ENDP

; unsigned far FUN_07A29(unsigned seg, unsigned off)
;
; Reads the byte at seg:off (seg at [bp+6], off at [bp+8]).
;
; Returns AX: the byte, zero-extended. Changes AX; saves DS and SI.
_FUN_07A29 PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, word ptr [bp+8]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        lodsb
        xor     ah, ah
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A29 ENDP

; int far FUN_07A3D(unsigned seg, unsigned off)
;
; Reads the word at seg:off (seg at [bp+6], off at [bp+8]).
;
; Returns AX: the word. Changes AX; saves DS and SI.
_FUN_07A3D PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, word ptr [bp+8]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        lodsw
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A3D ENDP

; long far FUN_07A4F(unsigned seg, unsigned off)
;
; Reads the doubleword at seg:off (seg at [bp+6], off at [bp+8]).
;
; Returns DX:AX: the doubleword (low word first in memory). Changes AX, BX and DX; saves DS
; and SI.
_FUN_07A4F PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, word ptr [bp+8]
        mov     ax, word ptr [bp+6]
        mov     ds, ax
        lodsw
        mov     bx, ax
        lodsw
        mov     dx, ax
        mov     ax, bx
        pop     si
        pop     ds
        pop     bp
        ret
_FUN_07A4F ENDP

; void far FUN_07A68(unsigned seg, unsigned off, int value)
;
; Writes the low byte of value ([bp+0Ah]) at seg:off (seg at [bp+6], off at [bp+8]).
;
; Returns nothing. Changes AX; saves ES and DI.
_FUN_07A68 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     ax, word ptr [bp+0Ah]
        stosb
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07A68 ENDP

; void far FUN_07A7D(unsigned seg, unsigned off, int value)
;
; Writes the word value ([bp+0Ah]) at seg:off (seg at [bp+6], off at [bp+8]).
;
; Returns nothing. Changes AX; saves ES and DI.
_FUN_07A7D PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     ax, word ptr [bp+0Ah]
        stosw
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07A7D ENDP

; void far FUN_07A92(unsigned seg, unsigned off, long value)
;
; Writes the doubleword value at seg:off (seg at [bp+6], off at [bp+8]): its low word from
; [bp+0Ah] first, then its high word from [bp+0Ch].
;
; Returns nothing. Changes AX; saves ES and DI.
_FUN_07A92 PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, word ptr [bp+6]
        mov     es, ax
        mov     di, word ptr [bp+8]
        mov     ax, word ptr [bp+0Ah]
        stosw
        mov     ax, word ptr [bp+0Ch]
        stosw
        pop     di
        pop     es
        pop     bp
        ret
_FUN_07A92 ENDP

S07980_TEXT ENDS
        END
