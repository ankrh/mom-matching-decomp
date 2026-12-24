; Segment at file offset 0x7310, written in assembly (ASSEMBLY.md: files written in assembly).
; DOS drive and file services: whether a floppy drive holds a readable disk, the current drive
; and directory, whether a drive exists, deleting a file, and a file's size and time stamp.
;
; Every routine is far, takes its arguments on the stack in C's order (near pointers into
; DGROUP) and saves ES, DS, SI and DI around its body, though only Unused_Check_Floppy_Disk (DS) and
; Get_File_Size and Unused_Get_File_Time_Stamp (ES, DI) change any of them.

        INCLUDE HARDWARE.INC

        EXTRN   _Hold_Cursor_Drawing:FAR
        EXTRN   _Resume_Cursor_Drawing:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        PUBLIC  _saved_critical_error_off, _saved_critical_error_seg
_saved_critical_error_off dw      0                       ; Unused_Check_Floppy_Disk: DOS's critical-error
                                                          ; vector, offset
_saved_critical_error_seg dw      0                       ; ... and segment
_DATA   ENDS

DOSDISK_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:DOSDISK_TEXT, DS:DGROUP
        PUBLIC  _Unused_Check_Floppy_Disk, _Unused_Get_Current_Drive, _Unused_Delete_File, _Get_File_Size
        PUBLIC  _Unused_Get_File_Time_Stamp
        PUBLIC  _Unused_Drive_Exists, _Unused_Get_Current_Directory

; Critical-error handler that Unused_Check_Floppy_Disk installs on INT_CRITICAL_ERROR while it asks DOS about a
; drive: tells DOS to ignore the error, so that a drive with no disk fails the call rather than
; prompting "Abort, Retry, Fail?" over the game's screen. Code: mov al, CRIT_ERR_IGNORE; iret.
ignore_critical_error LABEL BYTE
        db      0B0h, CRIT_ERR_IGNORE, 0CFh

; int far Unused_Check_Floppy_Disk(int drive)
;
; Tests whether a floppy drive holds a disk DOS can read, by asking DOS for its free space with
; the critical-error handler ignore_critical_error in place. Has no caller in this version.
;
; drive, at [bp+6]: 1 for A or 2 for B; 0 and any drive past B test A.
;
; Returns AX = -1 (DOS_BAD_DRIVE) if DOS could not read the drive, 0 if it could. Changes BX,
; CX, DX and the flags; saves ES, DS, SI and DI.
;
; It does not restore the old critical-error vector: it reloads it from _saved_critical_error_off and
; _saved_critical_error_seg while DS still holds CS, so it reads the words at those offsets in its own code segment, not
; the copy in DGROUP, and leaves them as the INT_CRITICAL_ERROR vector.
_Unused_Check_Floppy_Disk PROC FAR
        ARG     drive:WORD
        push    bp
        mov     bp, sp
        push    es
        push    di
        push    si
        push    ds

        ; Save DOS's critical-error vector
        mov     al, INT_CRITICAL_ERROR
        mov     ah, DOS_GET_VECTOR
        int     INT_DOS                         ; ES:BX = vector
        mov     word ptr _saved_critical_error_off, bx
        mov     word ptr _saved_critical_error_seg, es

        ; Point it at ignore_critical_error, which ignores the error
        mov     ax, cs
        mov     ds, ax
        mov     dx, offset ignore_critical_error ; DS:DX = handler
        mov     al, INT_CRITICAL_ERROR
        mov     ah, DOS_SET_VECTOR
        int     INT_DOS

        ; Drive 3 (C) and up, and 0 (current), become 1 (A)
        mov     dx, drive
        cmp     dx, 3
        js      floppy_below_c
        mov     dx, 1
        jmp     short floppy_drive_set
        db      90h
floppy_below_c:
        cmp     dx, 0
        jne     floppy_drive_set
        mov     dx, 1

floppy_drive_set:
        ; Ask DOS for the drive's free space: AX = DOS_BAD_DRIVE if it could not read it
        mov     ah, DOS_GET_FREE_SPACE
        int     INT_DOS
        push    ax

        ; Put the critical-error vector back (but DS = CS here: see the header)
        ; LATENT BUG: after a floppy check, a disk error (an empty drive, a write-protected disk)
        ; would jump to a garbage address and hang or crash the game. DS still holds CS, so these
        ; read the words at _saved_critical_error_off's and _saved_critical_error_seg's offsets
        ; from CS, not the vector saved in DGROUP, and make them the INT_CRITICAL_ERROR handler.
        ; Unused_Check_Floppy_Disk has no caller.
        mov     dx, word ptr _saved_critical_error_off
        mov     ds, word ptr _saved_critical_error_seg
        mov     al, INT_CRITICAL_ERROR
        mov     ah, DOS_SET_VECTOR
        int     INT_DOS

        ; Return -1 if the drive failed, else 0
        pop     ax
        cmp     ax, DOS_BAD_DRIVE
        je      floppy_result_set
        mov     ax, 0
floppy_result_set:
        pop     ds
        pop     si
        pop     di
        pop     es
        pop     bp
        ret
_Unused_Check_Floppy_Disk ENDP

; int far Unused_Get_Current_Drive(void)
;
; Returns AX = the current drive, 0 for A, from DOS. Has no caller in this version.
;
; Takes no arguments and has no stack frame. Changes the flags; saves ES, DS, SI and DI.
_Unused_Get_Current_Drive PROC FAR
        push    es
        push    ds
        push    si
        push    di

        ; Ask DOS, and widen its byte answer to the int returned
        mov     ah, DOS_GET_DRIVE
        int     INT_DOS                         ; AL = drive
        xor     ah, ah
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Unused_Get_Current_Drive ENDP

; int far Unused_Delete_File(char *path)
;
; Deletes a file with DOS. Has no caller in this version.
;
; path, at [bp+6]: a near pointer (DS) to the file's NUL-terminated path; no wildcards.
;
; Returns AX = AL as DOS left it: the error code (2 file not found, 3 path not found, 5 access
; denied) if the delete failed, and whatever DOS leaves there if it succeeded, so the result does
; not tell the two apart. Changes DX and the flags; saves ES, DS, SI and DI.
_Unused_Delete_File PROC FAR
        ARG     path:WORD
        push    bp
        mov     bp, sp
        push    es
        push    di
        push    ds
        push    si

        ; Have DOS delete the file
        mov     dx, path                        ; DS:DX = path
        mov     ah, DOS_DELETE_FILE
        int     INT_DOS
        xor     ah, ah                          ; LATENT BUG: a file that was deleted could be reported
                                                ; as one that was not, or the reverse. AX returns AL as
                                                ; DOS left it and CF, DOS's failure flag, is not read, so
                                                ; a success can return the same value as a failure.
                                                ; Unused_Delete_File has no caller.
        pop     si
        pop     ds
        pop     di
        pop     es
        pop     bp
        ret
_Unused_Delete_File ENDP

; long far Get_File_Size(char *path)
;
; Returns the size in bytes of a file, found with DOS's find first: the game checks LBX
; files', MAGIC.SET's and the SAVEn.GAM saves' sizes with it.
;
; path, at [bp+6]: a near pointer (DS) to the NUL-terminated path; with wildcards, the first
; plain file that matches it.
; found_size, at [bp-4]: far address of the found file's size in the DTA.
;
; Returns DX:AX = the size, or 0 if no plain file matches (a hidden, system or directory entry
; is not found). Changes BX, CX and the flags; saves ES, DS, SI and DI. Uses DOS's current
; disk transfer area, so it ends any search of Find_File's in progress. The mouse handler's
; cursor redraw is held off around the DOS calls (Hold_Cursor_Drawing/Resume_Cursor_Drawing) and restored to
; what it was.
_Get_File_Size PROC FAR
        ARG     path:WORD
        LOCAL   found_size:DWORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    di
        push    ds
        push    si
        push    ds                              ; DGROUP, popped before the return

        ; Keep the mouse handler from redrawing the cursor while DOS works
        call    _Hold_Cursor_Drawing

        ; Note where DOS will leave the found file's size: in the current DTA
        mov     ah, DOS_GET_DTA
        int     INT_DOS                         ; ES:BX = DTA
        add     bx, DTA_FIND_SIZE
        mov     word ptr found_size, bx
        mov     bx, es
        mov     word ptr found_size+2, bx

        ; Find the first plain file matching path
        push    ds
        mov     ah, DOS_FIND_FIRST
        mov     cx, DOS_ATTR_NORMAL
        mov     dx, path                        ; DS:DX = path
        int     INT_DOS
        pop     ds
        jb      size_not_found                  ; CF: no file matches

        ; Found: read the size's two words from the DTA
        mov     ax, word ptr found_size+2
        mov     es, ax
        mov     di, word ptr found_size
        mov     ax, word ptr es:[di]            ; low word
        add     di, 2
        mov     dx, word ptr es:[di]            ; high word

        ; Restore DS and the cursor redraw, return DX:AX
        pop     ds
        push    ax
        push    dx
        call    _Resume_Cursor_Drawing
        pop     dx
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret

size_not_found:
        ; Not found: restore DS and the cursor redraw, return 0
        mov     ax, 0
        mov     dx, 0
        pop     ds
        push    ax
        push    dx
        call    _Resume_Cursor_Drawing
        pop     dx
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Get_File_Size ENDP

; long far Unused_Get_File_Time_Stamp(char *path)
;
; Returns the time a file was last written, found with DOS's find first. Has no caller in this
; version.
;
; path, at [bp+6]: a near pointer (DS) to the NUL-terminated path; with wildcards, the first
; plain file that matches it.
; found_time, at [bp-4]: far address of the found file's time stamp in the DTA.
;
; Returns DOS's packed date in DX and packed time in AX. Does not check whether a file was
; found: if none matches, it returns what the DTA held before. Changes BX, CX and the flags;
; saves ES, DS, SI and DI. Uses DOS's current disk transfer area, so it ends any search of
; Find_File's in progress. The mouse handler's cursor redraw is held off around the DOS calls
; (Hold_Cursor_Drawing/Resume_Cursor_Drawing) and restored to what it was.
_Unused_Get_File_Time_Stamp PROC FAR
        ARG     path:WORD
        LOCAL   found_time:DWORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    di
        push    ds
        push    si
        push    ds                              ; DGROUP, popped before the return

        ; Keep the mouse handler from redrawing the cursor while DOS works
        call    _Hold_Cursor_Drawing

        ; Note where DOS will leave the found file's time stamp: in the current DTA
        mov     ah, DOS_GET_DTA
        int     INT_DOS                         ; ES:BX = DTA
        add     bx, DTA_FIND_TIME
        mov     word ptr found_time, bx
        mov     bx, es
        mov     word ptr found_time+2, bx

        ; Find the first plain file matching path (the result is not checked)
        push    ds
        mov     ah, DOS_FIND_FIRST
        mov     cx, DOS_ATTR_NORMAL
        mov     dx, path                        ; DS:DX = path
        int     INT_DOS
        pop     ds                              ; LATENT BUG: a missing file would return a stale time
                                                ; stamp, such as that of the last file DOS found. CF from
                                                ; DOS_FIND_FIRST is not checked, so the stamp is read from
                                                ; the DTA even when nothing matched.
                                                ; Unused_Get_File_Time_Stamp has no caller.

        ; Read the time and the date that follows it from the DTA
        mov     ax, word ptr found_time+2
        mov     es, ax
        mov     di, word ptr found_time
        mov     ax, word ptr es:[di]            ; time
        add     di, 2
        mov     dx, word ptr es:[di]            ; date

        ; Restore DS and the cursor redraw, return DX:AX
        pop     ds
        push    ax
        push    dx
        call    _Resume_Cursor_Drawing
        pop     dx
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Unused_Get_File_Time_Stamp ENDP

; int far Unused_Drive_Exists(int drive)
;
; Tests whether a drive letter exists, by making it the current drive and seeing whether DOS
; took it. Puts the current drive back afterwards. Does not touch the disk, so an empty floppy
; drive counts as present. Has no caller in this version.
;
; drive, at [bp+6]: the drive, 0 for A.
;
; Returns AX = -1 if the drive exists, 0 if not. Changes BX, DX and the flags; saves ES, DS, SI
; and DI.
_Unused_Drive_Exists PROC FAR
        ARG     drive:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; Keep the current drive, then try to select the one to test
        mov     ax, drive
        push    ax
        mov     ah, DOS_GET_DRIVE
        int     INT_DOS                         ; AL = current drive
        pop     dx                              ; DL = drive to test
        push    ax
        push    dx
        mov     al, dl
        mov     ah, DOS_SELECT_DRIVE
        int     INT_DOS

        ; It exists if it is now the current drive
        mov     ah, DOS_GET_DRIVE
        int     INT_DOS
        pop     bx                              ; BL = drive to test
        pop     dx                              ; DL = drive that was current
        cmp     al, bl
        jne     drive_missing
        mov     bx, 0FFFFh                      ; -1: it exists
        jmp     short drive_result_set
        db      90h
drive_missing:
        mov     bx, 0

drive_result_set:
        ; Select the drive that was current again, return the result
        push    bx
        mov     ah, DOS_SELECT_DRIVE
        int     INT_DOS
        pop     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Unused_Drive_Exists ENDP

; int far Unused_Get_Current_Directory(char *buffer)
;
; Writes the current drive and directory, as "C:\DIR\SUB" (just "C:\" at the root), to buffer.
; Has no caller in this version.
;
; buffer, at [bp+6]: a near pointer (DS) to at least 67 bytes: the drive's 3 and DOS's 64.
;
; Returns AX = AL as DOS left it from the directory call: 0 on success, an error code (15,
; invalid drive) on failure. Changes DX and the flags; saves ES, DS, SI and DI.
_Unused_Get_Current_Directory PROC FAR
        ARG     buffer:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Write the current drive as "X:\"
        mov     ah, DOS_GET_DRIVE
        int     INT_DOS                         ; AL = drive, 0 = A
        mov     si, buffer
        add     al, DOS_DRIVE_A
        mov     ah, DOS_DRIVE_SEP
        mov     word ptr [si], ax               ; letter, then ':'
        add     si, 2
        mov     al, DOS_PATH_SEP
        mov     byte ptr [si], al
        add     si, 1

        ; DOS writes the current directory after it, without the leading '\'
        mov     dx, 0                           ; DL = 0: current drive
        mov     ah, DOS_GET_CUR_DIR
        int     INT_DOS                         ; to DS:SI
        xor     ah, ah
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Unused_Get_Current_Directory ENDP

DOSDISK_TEXT ENDS
        END
