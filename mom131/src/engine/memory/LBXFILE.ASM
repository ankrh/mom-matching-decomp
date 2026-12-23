; Segment at file offset 0x8130, written in assembly (ASSEMBLY.md: TASM segments).
; DOS file access for the LBX loaders (Load_LBX_Records_By_Mode and its kin): open a file for reading, close it,
; seek, find its length, and read into a whole segment or into a buffer in DS. Last, a string
; copy between far pointers.
;
; Every routine is far, takes its arguments on the stack in C's order and saves SI, DI, ES and
; DS around its body, although only LBX_Read_Segment and Far_String_Copy change any of them.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

LBXFILE_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:LBXFILE_TEXT, DS:DGROUP
        PUBLIC  _LBX_Open, _LBX_Close, _LBX_Seek, _Unused_LBX_Size, _LBX_Read_Segment
        PUBLIC  _LBX_Read_Buffer, _Far_String_Copy

; Stack slot of LBX_Open, after its push bp; mov bp, sp
open_path       EQU     <word ptr [bp+6]>       ; near pointer (DS) to the NUL-terminated path

; int far LBX_Open(char *path)
;
; Opens a file for reading with DOS.
;
; path, at [bp+6]: a near pointer (DS) to the file's NUL-terminated path.
;
; Returns the DOS file handle in AX, or 0 if DOS could not open the file (DOS never gives
; handle 0, standard input, to an open). Changes AX, DX and the flags.
_LBX_Open PROC FAR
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
_LBX_Open ENDP

; Stack slot of LBX_Close, after its push bp; mov bp, sp
close_handle    EQU     <word ptr [bp+6]>       ; DOS file handle

; void far LBX_Close(int handle)
;
; Closes a file that LBX_Open opened.
;
; handle, at [bp+6]: the DOS file handle.
;
; Returns nothing; an error from DOS is ignored. Changes AX, BX and the flags.
_LBX_Close PROC FAR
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
_LBX_Close ENDP

; Stack slots of LBX_Seek, after its push bp; mov bp, sp
seek_pos_lo     EQU     <word ptr [bp+6]>       ; position from the file's start, low word
seek_pos_hi     EQU     <word ptr [bp+8]>       ; position from the file's start, high word
seek_handle     EQU     <word ptr [bp+0Ah]>     ; DOS file handle

; int far LBX_Seek(long position, int handle)
;
; Moves a file's read position to a byte offset from its start: an LBX file's header or one of
; its entries.
;
; position, at [bp+6] (low word) and [bp+8] (high word): the offset from the start of the file.
; handle, at [bp+0Ah]: the DOS file handle.
;
; Returns AX = -1 (true) if DOS moved the position, 0 if it failed. Changes BX, CX, DX (the new
; position's high word on success) and the flags.
_LBX_Seek PROC FAR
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
_LBX_Seek ENDP

; Stack slot of Unused_LBX_Size, after its push bp; mov bp, sp
length_handle   EQU     <word ptr [bp+6]>       ; DOS file handle

; long far Unused_LBX_Size(int handle)
;
; Gives a file's length by moving its position to the end; the position stays there. No routine
; of the game calls it.
;
; handle, at [bp+6]: the DOS file handle.
;
; Returns the length in bytes in DX:AX, or 0 if DOS failed. Changes BX, CX and the flags.
_Unused_LBX_Size PROC FAR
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
_Unused_LBX_Size ENDP

; Stack slots of LBX_Read_Segment, after its push bp; mov bp, sp
readseg_seg     EQU     <word ptr [bp+6]>       ; segment to read into, from its offset 0
readseg_count   EQU     <word ptr [bp+8]>       ; bytes to read
readseg_handle  EQU     <word ptr [bp+0Ah]>     ; DOS file handle

; int far LBX_Read_Segment(unsigned segment, unsigned count, int handle)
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
_LBX_Read_Segment PROC FAR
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
_LBX_Read_Segment ENDP

; Stack slots of LBX_Read_Buffer, after its push bp; mov bp, sp
read_buffer     EQU     <word ptr [bp+6]>       ; near pointer (DS) to the buffer
read_count      EQU     <word ptr [bp+8]>       ; bytes to read
read_handle     EQU     <word ptr [bp+0Ah]>     ; DOS file handle

; int far LBX_Read_Buffer(void *buffer, unsigned count, int handle)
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
_LBX_Read_Buffer PROC FAR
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
_LBX_Read_Buffer ENDP

; Stack slots of Far_String_Copy, after its push bp; mov bp, sp
copy_dst_off    EQU     <word ptr [bp+6]>       ; destination string, offset
copy_dst_seg    EQU     <word ptr [bp+8]>       ; destination string, segment (0: DS)
copy_src_off    EQU     <word ptr [bp+0Ah]>     ; source string, offset
copy_src_seg    EQU     <word ptr [bp+0Ch]>     ; source string, segment (0: DS)

; void far Far_String_Copy(char far *dst, char far *src)
;
; Copies a NUL-terminated string, the NUL included, between two far pointers: mostly a city,
; building, spell, item or hero name between a far table and a buffer in DS.
;
; dst, at [bp+6] (offset) and [bp+8] (segment); src, at [bp+0Ah] (offset) and [bp+0Ch]
; (segment). A segment of 0 stands for DS; the routine writes DS over it in the caller's
; argument. Uses DS:SI to ES:DI with the direction flag clear, as Borland C leaves it.
;
; Returns nothing. Changes AX and the flags; SI, DI, ES and DS are restored.
_Far_String_Copy PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds
        ; A segment of 0 stands for DS
        cmp     copy_dst_seg, 0
        jne     L08223
        mov     ax, ds
        mov     copy_dst_seg, ax
L08223:
        cmp     copy_src_seg, 0
        jne     L0822E
        mov     ax, ds
        mov     copy_src_seg, ax

        ; DS:SI = src, ES:DI = dst; copy bytes up to and including the NUL
L0822E:
        mov     ax, copy_dst_seg
        mov     es, ax
        mov     si, copy_src_off
        mov     di, copy_dst_off
        mov     ax, copy_src_seg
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
_Far_String_Copy ENDP

LBXFILE_TEXT ENDS
        END
