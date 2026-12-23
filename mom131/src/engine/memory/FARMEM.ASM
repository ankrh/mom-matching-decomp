; Segment at file offset 0x7980, written in assembly (ASSEMBLY.md: TASM segments).
; Far memory: spaces allocated and freed straight through DOS, a check of the signature the far
; allocator (Allocate_Far_Space and the others in ALLOC_I.C) writes into a space's header, and peeks and
; pokes of bytes, words and doublewords at segment:offset addresses given as two words.
; A block, as the game's memory messages count them, is one 16-byte paragraph.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

FARMEM_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:FARMEM_TEXT, DS:DGROUP
        PUBLIC  _Unused_DOS_Allocate_Space, _Unused_DOS_Alloc_Space_No_Header, _Unused_DOS_Free_Space, _Check_Space_Signature, _Far_Peek_Byte
        PUBLIC  _Far_Peek_Word, _Far_Peek_Dword, _Far_Poke_Byte, _Far_Poke_Word, _Unused_Far_Poke_Dword

; Stack slots of the routines below (far call: [bp+2] return offset, [bp+4] return segment)
space_blocks    EQU     <word ptr [bp+6]>       ; Unused_DOS_Allocate_Space: blocks wanted, header not counted
num_blocks      EQU     <word ptr [bp+6]>       ; Unused_DOS_Alloc_Space_No_Header: blocks wanted
space_seg       EQU     <word ptr [bp+6]>       ; Check_Space_Signature: the space's segment; Unused_DOS_Free_Space: one past
far_seg         EQU     <word ptr [bp+6]>       ; peeks and pokes: segment of the address
far_off         EQU     <word ptr [bp+8]>       ; peeks and pokes: offset of the address
far_value       EQU     <word ptr [bp+0Ah]>     ; pokes: the value (its low word for Unused_Far_Poke_Dword)
far_value_high  EQU     <word ptr [bp+0Ch]>     ; Unused_Far_Poke_Dword: the value's high word

; unsigned far Unused_DOS_Allocate_Space(unsigned space_blocks)
; Allocates space_blocks blocks and one for a header through DOS, writes the header (12FAh,
; 4ECFh, size in blocks, 1) at its offset 0 and returns its segment, or 0 if DOS has none.
_Unused_DOS_Allocate_Space PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Ask DOS for the space, header block included; carry set if it cannot
        mov     bx, space_blocks
        inc     bx
        mov     ah, DOS_ALLOCATE
        int     INT_DOS
        jb      L079BD

        ; Write the header at the space's start: signature, size, 1 (the far allocator's
        ; header, which Check_Space_Signature checks, has the same words at offset 4)
        mov     es, ax
        mov     di, 0
        mov     ax, 12FAh
        stosw
        mov     ax, 4ECFh
        stosw
        mov     ax, space_blocks
        inc     ax
        stosw
        mov     ax, 1
        stosw

        ; Return the space's segment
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
_Unused_DOS_Allocate_Space ENDP

; unsigned far Unused_DOS_Alloc_Space_No_Header(unsigned num_blocks)
; Allocates num_blocks blocks through DOS, with no header; returns their segment, or 0.
_Unused_DOS_Alloc_Space_No_Header PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Ask DOS for the space; on success AX already holds its segment
        mov     bx, num_blocks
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
_Unused_DOS_Alloc_Space_No_Header ENDP

; void far Unused_DOS_Free_Space(unsigned space_seg)
; Gives back to DOS the space that starts one block below space_seg, first zeroing its first
; word so that it no longer carries a header's signature.
_Unused_DOS_Free_Space PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es

        ; Point ES at the space's start and wipe its first word
        mov     bx, space_seg
        dec     bx
        mov     es, bx
        mov     bx, 0
        mov     word ptr es:[bx], 0

        ; Give the space at ES back to DOS (AX is left holding DOS's result)
        mov     ah, DOS_FREE
        int     INT_DOS

        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Unused_DOS_Free_Space ENDP

; int far Check_Space_Signature(unsigned space_seg)
; Returns -1 if the far allocator's header at space_seg carries its signature (12FAh at offset
; 4, 4ECFh at 6), else 0: callers report "Allocation space has been corrupted" on 0.
_Check_Space_Signature PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     ax, space_seg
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
_Check_Space_Signature ENDP

; unsigned far Far_Peek_Byte(unsigned far_seg, unsigned far_off)
; Returns the byte at far_seg:far_off, zero-extended.
_Far_Peek_Byte PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, far_off
        mov     ax, far_seg
        mov     ds, ax
        lodsb
        xor     ah, ah
        pop     si
        pop     ds
        pop     bp
        ret
_Far_Peek_Byte ENDP

; int far Far_Peek_Word(unsigned far_seg, unsigned far_off)
; Returns the word at far_seg:far_off.
_Far_Peek_Word PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, far_off
        mov     ax, far_seg
        mov     ds, ax
        lodsw
        pop     si
        pop     ds
        pop     bp
        ret
_Far_Peek_Word ENDP

; long far Far_Peek_Dword(unsigned far_seg, unsigned far_off)
; Returns in DX:AX the doubleword at far_seg:far_off (low word first in memory).
_Far_Peek_Dword PROC FAR
        push    bp
        mov     bp, sp
        push    ds
        push    si
        mov     si, far_off
        mov     ax, far_seg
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
_Far_Peek_Dword ENDP

; void far Far_Poke_Byte(unsigned far_seg, unsigned far_off, int far_value)
; Writes the low byte of far_value at far_seg:far_off.
_Far_Poke_Byte PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, far_seg
        mov     es, ax
        mov     di, far_off
        mov     ax, far_value
        stosb
        pop     di
        pop     es
        pop     bp
        ret
_Far_Poke_Byte ENDP

; void far Far_Poke_Word(unsigned far_seg, unsigned far_off, int far_value)
; Writes the word far_value at far_seg:far_off.
_Far_Poke_Word PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, far_seg
        mov     es, ax
        mov     di, far_off
        mov     ax, far_value
        stosw
        pop     di
        pop     es
        pop     bp
        ret
_Far_Poke_Word ENDP

; void far Unused_Far_Poke_Dword(unsigned far_seg, unsigned far_off, long far_value)
; Writes the doubleword far_value at far_seg:far_off: its low word first, then far_value_high.
_Unused_Far_Poke_Dword PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        mov     ax, far_seg
        mov     es, ax
        mov     di, far_off
        mov     ax, far_value
        stosw
        mov     ax, far_value_high
        stosw
        pop     di
        pop     es
        pop     bp
        ret
_Unused_Far_Poke_Dword ENDP

FARMEM_TEXT ENDS
        END
