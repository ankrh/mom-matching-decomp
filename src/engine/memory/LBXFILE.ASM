; Segment at file offset 0x8130, written in assembly (ASSEMBLY.md: files written in assembly).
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

; int far LBX_Open(char *path)
;
; Opens a file for reading with DOS: an LBX file, before its header and entries are read.
;
; path, at [bp+6]: a near pointer (DS) to the file's NUL-terminated path.
;
; Returns the DOS file handle in AX, or 0 if DOS could not open the file (DOS never gives
; handle 0, standard input, to an open). Changes AX, DX and the flags; saves SI, DI, ES and DS.
_LBX_Open PROC FAR
        ARG     path:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: open DS:path read only; AX = handle, carry on error
        mov     ax, DOS_OPEN_FILE SHL 8 OR DOS_OPEN_READ
        mov     dx, path
        int     INT_DOS
        jb      open_failed

        ; Opened: return the handle DOS left in AX
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return 0 rather than DOS's error code
open_failed:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_LBX_Open ENDP

; void far LBX_Close(int handle)
;
; Closes a file that LBX_Open opened: an LBX file once its entry has been loaded.
;
; handle, at [bp+6]: the DOS file handle.
;
; Returns nothing; an error from DOS is ignored. Changes AX, BX and the flags; saves SI, DI, ES
; and DS.
_LBX_Close PROC FAR
        ARG     handle:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: close the handle
        mov     ah, DOS_CLOSE_FILE
        mov     bx, handle
        int     INT_DOS

        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_LBX_Close ENDP

; int far LBX_Seek(long position, int handle)
;
; Moves a file's read position to a byte offset from its start: an LBX file's header or one of
; its entries.
;
; position, at [bp+6]: the offset from the start of the file, a long.
; handle, at [bp+0Ah]: the DOS file handle.
;
; Returns AX = -1 (true) if DOS moved the position, 0 if it failed. Changes BX, CX, DX (the new
; position's high word on success) and the flags; saves SI, DI, ES and DS.
_LBX_Seek PROC FAR
        ARG     position:DWORD, handle:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: seek the handle to CX:DX = position bytes from the start of the file; carry on
        ; error
        mov     ax, DOS_SEEK_FILE SHL 8 OR DOS_SEEK_START
        mov     bx, handle
        mov     cx, word ptr position+2
        mov     dx, word ptr position
        int     INT_DOS
        jb      seek_failed

        ; Moved: return true in place of the new position's low word
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return false
seek_failed:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_LBX_Seek ENDP

; long far Unused_LBX_Size(int handle)
;
; Gives a file's length by moving its position to the end; the position stays there. No routine
; of the game calls it.
;
; handle, at [bp+6]: the DOS file handle.
;
; Returns the length in bytes in DX:AX, or 0 if DOS failed. Changes BX, CX and the flags; saves
; SI, DI, ES and DS.
_Unused_LBX_Size PROC FAR
        ARG     handle:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: seek the handle to 0 bytes from the end; DX:AX = the new position, the length
        mov     ax, DOS_SEEK_FILE SHL 8 OR DOS_SEEK_END
        mov     bx, handle
        mov     cx, 0
        mov     dx, 0
        int     INT_DOS
        jb      size_failed

        ; Moved: return the length DOS left in DX:AX
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return 0 rather than DOS's error code
size_failed:
        mov     ax, 0
        mov     dx, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Unused_LBX_Size ENDP

; int far LBX_Read_Segment(unsigned dst_seg, unsigned count, int handle)
;
; Reads bytes from a file's current position to the start of a segment: an LBX entry into the
; memory allocated for it, up to 8000h bytes at a time, or a file's header into lbx_header_seg.
;
; dst_seg, at [bp+6]: the segment to read into, at offset 0.
; count, at [bp+8]: the number of bytes to read (up to FFFFh).
; handle, at [bp+0Ah]: the DOS file handle.
;
; Returns AX = -1 (true) if DOS read without error, 0 if it failed. A short read at the end of
; the file counts as success: the number of bytes read is not checked. Changes BX, CX, DX and the
; flags; saves SI, DI, ES and DS, which it points at dst_seg for the read.
_LBX_Read_Segment PROC FAR
        ARG     dst_seg:WORD, count:WORD, handle:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: read count bytes from the handle to dst_seg:0, pointing DS at the segment
        mov     ah, DOS_READ_FILE
        mov     bx, handle
        mov     cx, count
        mov     dx, dst_seg
        mov     ds, dx
        mov     dx, 0
        int     INT_DOS
        jb      read_seg_failed

        ; Read: return true in place of the bytes read
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return false
read_seg_failed:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_LBX_Read_Segment ENDP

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
; the file counts as success. Changes BX, CX, DX and the flags; saves SI, DI, ES and DS.
_LBX_Read_Buffer PROC FAR
        ARG     buffer:WORD, count:WORD, handle:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DOS: read count bytes from the handle to DS:buffer
        mov     ah, DOS_READ_FILE
        mov     bx, handle
        mov     cx, count
        mov     dx, buffer
        int     INT_DOS
        jb      read_buf_failed

        ; Read: return true in place of the bytes read
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Failed: return false
read_buf_failed:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_LBX_Read_Buffer ENDP

; void far Far_String_Copy(char far *dst, char far *src)
;
; Copies a NUL-terminated string, the NUL included, between two far pointers: mostly a city,
; building, spell, item or hero name between a far table and a buffer in DS.
;
; dst, at [bp+6]: the far address to copy to. src, at [bp+0Ah]: the far address of the string.
; A segment of 0 stands for DS, so that a caller can pass a near buffer as its offset and 0;
; the routine writes DS over it in the caller's argument. Uses DS:SI to ES:DI with the
; direction flag clear, as Borland C leaves it.
;
; Returns nothing. Changes AX and the flags; saves SI, DI, ES and DS.
_Far_String_Copy PROC FAR
        ARG     dst:DWORD, src:DWORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; A destination segment of 0 stands for DS
        cmp     word ptr dst+2, 0
        jne     copy_src_seg
        mov     ax, ds
        mov     word ptr dst+2, ax

        ; And so does a source segment of 0
copy_src_seg:
        cmp     word ptr src+2, 0
        jne     copy_setup
        mov     ax, ds
        mov     word ptr src+2, ax

        ; ES:DI = dst, DS:SI = src
copy_setup:
        mov     ax, word ptr dst+2
        mov     es, ax
        mov     si, word ptr src
        mov     di, word ptr dst
        mov     ax, word ptr src+2
        mov     ds, ax

        ; Copy bytes up to and including the NUL
copy_byte:
        lodsb
        stosb
        cmp     al, 0
        jne     copy_byte
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Far_String_Copy ENDP

LBXFILE_TEXT ENDS
        END
