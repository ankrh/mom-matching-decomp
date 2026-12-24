; Segment at file offset 0x7980, written in assembly (ASSEMBLY.md: files written in assembly).
; Far memory: spaces allocated and freed straight through DOS, a check of the signature the far
; allocator (Allocate_Far_Space and the others in ALLOC_I.C) writes into a space's header, and peeks and
; pokes of bytes, words and doublewords at segment:offset addresses given as two words.
; A block, as the game's memory messages count them, is one 16-byte paragraph.

        INCLUDE HARDWARE.INC

; The signature that marks a space's header: two words, the first at the lower address
SPACE_SIGNATURE_1 EQU   12FAh
SPACE_SIGNATURE_2 EQU   4ECFh

; A space's header as the far allocator (ALLOC_I.C) writes it, at offset 0 of the space's segment
SPACE_HDR_SIGNATURE_1 EQU 4             ; SPACE_SIGNATURE_1
SPACE_HDR_SIGNATURE_2 EQU 6             ; SPACE_SIGNATURE_2
SPACE_HDR_SIZE  EQU     8               ; the space's size in blocks
SPACE_HDR_USED  EQU     10              ; blocks used, the header's own block included
SPACE_HDR_MARK  EQU     14              ; blocks used when Mark_Space last marked it

; The header that Unused_DOS_Allocate_Space writes instead, at offset 0 of the DOS block: the
; same words, 4 bytes lower
DOS_SPACE_HDR   EQU     0               ; its first word, SPACE_SIGNATURE_1

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

FARMEM_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:FARMEM_TEXT, DS:DGROUP
        PUBLIC  _Unused_DOS_Allocate_Space, _Unused_DOS_Alloc_Space_No_Header, _Unused_DOS_Free_Space
        PUBLIC  _Check_Space_Signature, _Far_Peek_Byte
        PUBLIC  _Far_Peek_Word, _Far_Peek_Dword, _Far_Poke_Byte, _Far_Poke_Word, _Unused_Far_Poke_Dword

; unsigned far Unused_DOS_Allocate_Space(unsigned space_blocks)
;
; Allocates a space of space_blocks blocks and one more for its header straight from DOS, and
; writes the header (SPACE_SIGNATURE_1, SPACE_SIGNATURE_2, the size in blocks with the header's,
; 1 block used) at its offset 0. Has no caller in this version.
;
; space_blocks, at [bp+6]: the blocks wanted, the header's not counted.
;
; Returns AX = the segment of the DOS block, header included, or 0 if DOS has not that much
; free memory. Changes BX and the flags; saves ES, DS, SI and DI.
;
; Its header lies 4 bytes lower than the far allocator's (SPACE_HDR_SIGNATURE_1 is 4), so
; Check_Space_Signature fails on the segment it returns, and Far_Peek_Word(seg, SPACE_HDR_SIZE)
; reads the word after the header, not the size.
_Unused_DOS_Allocate_Space PROC FAR
        ARG     space_blocks:WORD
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
        int     INT_DOS                         ; AX = segment
        jb      alloc_space_failed

        ; Write the header at the space's start: signature, size, 1 block used
        mov     es, ax
        mov     di, DOS_SPACE_HDR
        mov     ax, SPACE_SIGNATURE_1
        stosw
        mov     ax, SPACE_SIGNATURE_2
        stosw
        mov     ax, space_blocks
        inc     ax                              ; the size counts the header's block
        stosw
        mov     ax, 1                           ; only the header's block is used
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
alloc_space_failed:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Unused_DOS_Allocate_Space ENDP

; unsigned far Unused_DOS_Alloc_Space_No_Header(unsigned num_blocks)
;
; Allocates a space of num_blocks blocks straight from DOS, with no header. Has no caller in
; this version.
;
; num_blocks, at [bp+6]: the blocks wanted.
;
; Returns AX = the space's segment, or 0 if DOS has not that much free memory. Changes BX and
; the flags; saves ES, DS, SI and DI.
_Unused_DOS_Alloc_Space_No_Header PROC FAR
        ARG     num_blocks:WORD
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
        jb      alloc_no_header_failed
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Out of memory: return 0
alloc_no_header_failed:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Unused_DOS_Alloc_Space_No_Header ENDP

; void far Unused_DOS_Free_Space(unsigned space_seg)
;
; Gives back to DOS the space whose DOS block starts one block below space_seg, first zeroing
; its first word so that it no longer carries a header's signature. Has no caller in this
; version.
;
; space_seg, at [bp+6]: the segment one block past the DOS block's start, the first after a
; header such as Unused_DOS_Allocate_Space writes (which returns the block's own segment).
;
; Returns nothing; AX is left as DOS leaves it, its error code if the free failed. Changes BX
; and the flags; saves ES, SI and DI.
_Unused_DOS_Free_Space PROC FAR
        ARG     space_seg:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es

        ; Point ES at the space's start and wipe its first word, the header's signature
        mov     bx, space_seg
        dec     bx
        mov     es, bx
        mov     bx, DOS_SPACE_HDR
        mov     word ptr es:[bx], 0

        ; Give the block at ES back to DOS
        mov     ah, DOS_FREE
        int     INT_DOS

        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Unused_DOS_Free_Space ENDP

; int far Check_Space_Signature(unsigned space_seg)
;
; Tests whether a space's header still carries the far allocator's signature: the space
; allocators ("Allocation space has been corrupted") and the LBX loaders quit if it does not.
;
; space_seg, at [bp+6]: the space's segment, its header at offset 0.
;
; Returns AX = -1 if the words at SPACE_HDR_SIGNATURE_1 and SPACE_HDR_SIGNATURE_2 are
; SPACE_SIGNATURE_1 and SPACE_SIGNATURE_2, else 0. Changes the flags; saves DS and SI. Expects
; the direction flag clear, as C code keeps it.
_Check_Space_Signature PROC FAR
        ARG     space_seg:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si

        ; Read the header from its first signature word on
        mov     ax, space_seg
        mov     ds, ax
        mov     si, SPACE_HDR_SIGNATURE_1

        ; Both words must match
        lodsw
        cmp     ax, SPACE_SIGNATURE_1
        jne     signature_broken
        lodsw
        cmp     ax, SPACE_SIGNATURE_2
        jne     signature_broken

        ; Signature intact: return -1
        mov     ax, 0FFFFh
        pop     si
        pop     ds
        pop     bp
        ret

        ; Corrupted: return 0
signature_broken:
        mov     ax, 0
        pop     si
        pop     ds
        pop     bp
        ret
_Check_Space_Signature ENDP

; int far Far_Peek_Byte(unsigned far_seg, unsigned far_off)
;
; Reads one byte of far memory, such as a byte of a remap table's specification in
; Build_Remap_Tables.
;
; far_seg, far_off, at [bp+6] and [bp+8]: the byte's segment and offset.
;
; Returns AX = the byte, zero-extended. Changes the flags; saves DS and SI.
_Far_Peek_Byte PROC FAR
        ARG     far_seg:WORD, far_off:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si

        ; Read the byte at far_seg:far_off as an unsigned word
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
;
; Reads one word of far memory, such as a word of a space's header for the far allocator.
;
; far_seg, far_off, at [bp+6] and [bp+8]: the word's segment and offset.
;
; Returns AX = the word. Changes nothing else, not even the flags; saves DS and SI.
_Far_Peek_Word PROC FAR
        ARG     far_seg:WORD, far_off:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si

        ; Read the word at far_seg:far_off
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
;
; Reads one doubleword of far memory, such as an entry's start or end offset in an LBX file's
; header.
;
; far_seg, far_off, at [bp+6] and [bp+8]: the doubleword's segment and offset; its low word
; comes first in memory.
;
; Returns DX:AX = the doubleword. Changes BX; saves DS and SI. Expects the direction flag
; clear, as C code keeps it.
_Far_Peek_Dword PROC FAR
        ARG     far_seg:WORD, far_off:WORD
        push    bp
        mov     bp, sp
        push    ds
        push    si

        ; Read the low word, then the high word, at far_seg:far_off
        mov     si, far_off
        mov     ax, far_seg
        mov     ds, ax
        lodsw
        mov     bx, ax                          ; low word
        lodsw
        mov     dx, ax                          ; high word
        mov     ax, bx

        pop     si
        pop     ds
        pop     bp
        ret
_Far_Peek_Dword ENDP

; void far Far_Poke_Byte(unsigned far_seg, unsigned far_off, int far_value)
;
; Writes one byte of far memory, such as the EMM handle or page that a picture's header gives
; for where its data lies in EMM.
;
; far_seg, far_off, at [bp+6] and [bp+8]: the byte's segment and offset.
; far_value, at [bp+0Ah]: the value; only its low byte is written.
;
; Returns nothing. Changes AX; saves ES and DI.
_Far_Poke_Byte PROC FAR
        ARG     far_seg:WORD, far_off:WORD, far_value:WORD
        push    bp
        mov     bp, sp
        push    es
        push    di

        ; Write far_value's low byte at far_seg:far_off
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
;
; Writes one word of far memory, such as a word of a space's header for the far allocator.
;
; far_seg, far_off, at [bp+6] and [bp+8]: the word's segment and offset.
; far_value, at [bp+0Ah]: the word.
;
; Returns nothing. Changes AX; saves ES and DI.
_Far_Poke_Word PROC FAR
        ARG     far_seg:WORD, far_off:WORD, far_value:WORD
        push    bp
        mov     bp, sp
        push    es
        push    di

        ; Write far_value at far_seg:far_off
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

; void far Unused_Far_Poke_Dword(unsigned far_seg, unsigned far_off, long far_dword)
;
; Writes one doubleword of far memory. Has no caller in this version.
;
; far_seg, far_off, at [bp+6] and [bp+8]: the doubleword's segment and offset.
; far_dword, at [bp+0Ah]: the doubleword, written low word first.
;
; Returns nothing. Changes AX; saves ES and DI. Expects the direction flag clear, as C code
; keeps it.
_Unused_Far_Poke_Dword PROC FAR
        ARG     far_seg:WORD, far_off:WORD, far_dword:DWORD
        push    bp
        mov     bp, sp
        push    es
        push    di

        ; Write far_dword's low word, then its high word, at far_seg:far_off
        mov     ax, far_seg
        mov     es, ax
        mov     di, far_off
        mov     ax, word ptr far_dword
        stosw
        mov     ax, word ptr far_dword+2
        stosw

        pop     di
        pop     es
        pop     bp
        ret
_Unused_Far_Poke_Dword ENDP

FARMEM_TEXT ENDS
        END
