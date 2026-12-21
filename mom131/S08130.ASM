; Segment at file offset 0x8130, written in assembly (ASSEMBLY.md: TASM segments).
; DOS file access for the LBX loaders (FUN_08777 and its kin): open a file for reading, close it,
; seek, find its length, and read into a whole segment or into a buffer in DS. Last, a string
; copy between far pointers.
;
; Every routine is far, takes its arguments on the stack in C's order and saves SI, DI, ES and
; DS around its body, although only FUN_081BC and FUN_08211 change any of them.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

S08130_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S08130_TEXT, DS:DGROUP
        PUBLIC  _FUN_08136, _FUN_08156, _FUN_0816A, _FUN_08193, _FUN_081BC
        PUBLIC  _FUN_081E9, _FUN_08211

; Stack slot of FUN_08136, after its push bp; mov bp, sp
open_path       EQU     <word ptr [bp+6]>       ; near pointer (DS) to the NUL-terminated path

; int far FUN_08136(char *path)
;
; Opens a file for reading with DOS.
;
; path, at [bp+6]: a near pointer (DS) to the file's NUL-terminated path.
;
; Returns the DOS file handle in AX, or 0 if DOS could not open the file (DOS never gives
; handle 0, standard input, to an open). Changes AX, DX and the flags.
_FUN_08136 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: open DS:path read only; AX = handle, carry on error
        mov     ax, DOS_OPEN_FILE SHL 8 OR DOS_OPEN_READ
        mov     dx, open_path
        int     INT_DOS
        jb      L0814D

        ; Opened: return the handle DOS left in AX
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return 0 rather than DOS's error code
L0814D:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08136 ENDP

; Stack slot of FUN_08156, after its push bp; mov bp, sp
close_handle    EQU     <word ptr [bp+6]>       ; DOS file handle

; void far FUN_08156(int handle)
;
; Closes a file that FUN_08136 opened.
;
; handle, at [bp+6]: the DOS file handle.
;
; Returns nothing; an error from DOS is ignored. Changes AX, BX and the flags.
_FUN_08156 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: close the handle
        mov     ah, DOS_CLOSE_FILE
        mov     bx, close_handle
        int     INT_DOS

        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08156 ENDP

; Stack slots of FUN_0816A, after its push bp; mov bp, sp
seek_pos_lo     EQU     <word ptr [bp+6]>       ; position from the file's start, low word
seek_pos_hi     EQU     <word ptr [bp+8]>       ; position from the file's start, high word
seek_handle     EQU     <word ptr [bp+0Ah]>     ; DOS file handle

; int far FUN_0816A(long position, int handle)
;
; Moves a file's read position to a byte offset from its start: an LBX file's header or one of
; its entries.
;
; position, at [bp+6] (low word) and [bp+8] (high word): the offset from the start of the file.
; handle, at [bp+0Ah]: the DOS file handle.
;
; Returns AX = -1 (true) if DOS moved the position, 0 if it failed. Changes BX, CX, DX (the new
; position's high word on success) and the flags.
_FUN_0816A PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: seek the handle to CX:DX bytes from the start of the file; carry on error
        mov     ax, DOS_SEEK_FILE SHL 8 OR DOS_SEEK_START
        mov     bx, seek_handle
        mov     cx, seek_pos_hi
        mov     dx, seek_pos_lo
        int     INT_DOS
        jb      L0818A

        ; Moved: return true in place of the new position's low word
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return false
L0818A:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_0816A ENDP

; Stack slot of FUN_08193, after its push bp; mov bp, sp
length_handle   EQU     <word ptr [bp+6]>       ; DOS file handle

; long far FUN_08193(int handle)
;
; Gives a file's length by moving its position to the end; the position stays there. No routine
; of the game calls it.
;
; handle, at [bp+6]: the DOS file handle.
;
; Returns the length in bytes in DX:AX, or 0 if DOS failed. Changes BX, CX and the flags.
_FUN_08193 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: seek the handle to 0 bytes from the end; DX:AX = the new position, the length
        mov     ax, DOS_SEEK_FILE SHL 8 OR DOS_SEEK_END
        mov     bx, length_handle
        mov     cx, 0
        mov     dx, 0
        int     INT_DOS
        jb      L081B0

        ; Moved: return the length DOS left in DX:AX
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return 0 rather than DOS's error code
L081B0:
        mov     ax, 0
        mov     dx, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08193 ENDP

; Stack slots of FUN_081BC, after its push bp; mov bp, sp
readseg_seg     EQU     <word ptr [bp+6]>       ; segment to read into, from its offset 0
readseg_count   EQU     <word ptr [bp+8]>       ; bytes to read
readseg_handle  EQU     <word ptr [bp+0Ah]>     ; DOS file handle

; int far FUN_081BC(unsigned segment, unsigned count, int handle)
;
; Reads bytes from a file's current position to the start of a segment: an LBX entry into the
; memory allocated for it, up to 8000h bytes at a time, or a file's header into lbx_header_seg.
;
; segment, at [bp+6]: the segment to read into, at offset 0.
; count, at [bp+8]: the number of bytes to read (up to FFFFh).
; handle, at [bp+0Ah]: the DOS file handle.
;
; Returns AX = -1 (true) if DOS read without error, 0 if it failed. A short read at the end of
; the file counts as success: the number of bytes read is not checked. Changes BX, CX, DX and the
; flags; DS is restored.
_FUN_081BC PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: read count bytes from the handle to segment:0, pointing DS at the segment
        mov     ah, DOS_READ_FILE
        mov     bx, readseg_handle
        mov     cx, readseg_count
        mov     dx, readseg_seg
        mov     ds, dx
        mov     dx, 0
        int     INT_DOS
        jb      L081E0

        ; Read: return true in place of the bytes read
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return false
L081E0:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_081BC ENDP

; Stack slots of FUN_081E9, after its push bp; mov bp, sp
read_buffer     EQU     <word ptr [bp+6]>       ; near pointer (DS) to the buffer
read_count      EQU     <word ptr [bp+8]>       ; bytes to read
read_handle     EQU     <word ptr [bp+0Ah]>     ; DOS file handle

; int far FUN_081E9(void *buffer, unsigned count, int handle)
;
; Reads bytes from a file's current position into a buffer in the data segment: an LBX entry's
; record count and record size, or a run of its records.
;
; buffer, at [bp+6]: a near pointer (DS) to the buffer.
; count, at [bp+8]: the number of bytes to read.
; handle, at [bp+0Ah]: the DOS file handle.
;
; Returns AX = -1 (true) if DOS read without error, 0 if it failed. A short read at the end of
; the file counts as success. Changes BX, CX, DX and the flags.
_FUN_081E9 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: read count bytes from the handle to DS:buffer
        mov     ah, DOS_READ_FILE
        mov     bx, read_handle
        mov     cx, read_count
        mov     dx, read_buffer
        int     INT_DOS
        jb      L08208

        ; Read: return true in place of the bytes read
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return false
L08208:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_081E9 ENDP

; void far FUN_08211(char far *dst, char far *src)
;
; Copies a NUL-terminated string, the NUL included, between two far pointers: a city or item
; name between DS and a far table. Game logic (a string move), not hardware or DOS.
;
; dst, at [bp+6] (offset) and [bp+8] (segment); src, at [bp+0Ah] (offset) and [bp+0Ch]
; (segment). A segment of 0 stands for DS; the routine writes DS over it in the caller's
; argument. Uses DS:SI to ES:DI with the direction flag clear, as Borland C leaves it.
;
; Returns nothing. Changes AX and the flags; SI, DI, ES and DS are restored.
_FUN_08211 PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        cmp     word ptr [bp+8], 0
        jne     L08223
        mov     ax, ds
        mov     word ptr [bp+8], ax
L08223:
        cmp     word ptr [bp+0Ch], 0
        jne     L0822E
        mov     ax, ds
        mov     word ptr [bp+0Ch], ax
L0822E:
        mov     ax, word ptr [bp+8]
        mov     es, ax
        mov     si, word ptr [bp+0Ah]
        mov     di, word ptr [bp+6]
        mov     ax, word ptr [bp+0Ch]
        mov     ds, ax
L0823E:
        lodsb
        stosb
        cmp     al, 0
        jne     L0823E
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_FUN_08211 ENDP

S08130_TEXT ENDS
        END
