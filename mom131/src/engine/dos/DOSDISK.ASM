; Segment at file offset 0x7310, written in assembly (ASSEMBLY.md: TASM segments).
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
_saved_critical_error_off dw      0                       ; Unused_Check_Floppy_Disk: DOS's critical-error vector, offset
_saved_critical_error_seg dw      0                       ; ... and segment
_DATA   ENDS

DOSDISK_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:DOSDISK_TEXT, DS:DGROUP
        PUBLIC  _Unused_Check_Floppy_Disk, _Unused_Get_Current_Drive, _Unused_Delete_File, _Get_File_Size, _Unused_Get_File_Time_Stamp
        PUBLIC  _Unused_Drive_Exists, _Unused_Get_Current_Directory

; Critical-error handler that Unused_Check_Floppy_Disk installs on INT_CRITICAL_ERROR while it asks DOS about a
; drive: tells DOS to ignore the error, so that a drive with no disk fails the call rather than
; prompting "Abort, Retry, Fail?" over the game's screen. Code: mov al, CRIT_ERR_IGNORE; iret.
L07314 LABEL BYTE
        db      0B0h, CRIT_ERR_IGNORE, 0CFh

; Stack slot of Unused_Check_Floppy_Disk, after its push bp; mov bp, sp
disk_drive      EQU     <word ptr [bp+6]>       ; drive to test: 1 = A, 2 = B

; int far Unused_Check_Floppy_Disk(int drive)
;
; Tests whether a floppy drive holds a disk DOS can read, by asking DOS for its free space with
; the critical-error handler L07314 in place. Has no caller in this version.
;
; drive, at [bp+6]: 1 for A or 2 for B; 0 and any drive past B test A.
;
; Returns AX = -1 (DOS_BAD_DRIVE) if DOS could not read the drive, 0 if it could. Changes BX,
; CX, DX and the flags; saves ES, DS, SI and DI.
;
; It does not restore the old critical-error vector: it reloads it from _saved_critical_error_off and _saved_critical_error_seg
; while DS still holds CS, so it reads the words at those offsets in its own code segment, not
; the copy in DGROUP, and leaves them as the INT_CRITICAL_ERROR vector.
_Unused_Check_Floppy_Disk PROC FAR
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

        ; Point it at L07314, which ignores the error
        mov     ax, cs
        mov     ds, ax
        mov     dx, offset L07314               ; DS:DX = handler
        mov     al, INT_CRITICAL_ERROR
        mov     ah, DOS_SET_VECTOR
        int     INT_DOS

        ; Drive 3 (C) and up, and 0 (current), become 1 (A)
        mov     dx, disk_drive
        cmp     dx, 3
        js      L07347
        mov     dx, 1
        jmp     short L0734F
        db      90h
L07347:
        cmp     dx, 0
        jne     L0734F
        mov     dx, 1

L0734F:
        ; Ask DOS for the drive's free space: AX = DOS_BAD_DRIVE if it could not read it
        mov     ah, DOS_GET_FREE_SPACE
        int     INT_DOS
        push    ax

        ; Put the critical-error vector back (but DS = CS here: see the header)
        mov     dx, word ptr _saved_critical_error_off
        mov     ds, word ptr _saved_critical_error_seg
        mov     al, INT_CRITICAL_ERROR
        mov     ah, DOS_SET_VECTOR
        int     INT_DOS

        ; Return -1 if the drive failed, else 0
        pop     ax
        cmp     ax, DOS_BAD_DRIVE
        je      L0736B
        mov     ax, 0
L0736B:
        pop     ds
        pop     si
        pop     di
        pop     es
        pop     bp
        ret
_Unused_Check_Floppy_Disk ENDP

; int far Unused_Get_Current_Drive(void)
;
; Returns AX = the current drive, 0 for A, from DOS. Changes the flags; saves ES, DS, SI and DI.
; Has no caller in this version.
_Unused_Get_Current_Drive PROC FAR
        push    es
        push    ds
        push    si
        push    di
        mov     ah, DOS_GET_DRIVE
        int     INT_DOS                         ; AL = drive
        xor     ah, ah
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Unused_Get_Current_Drive ENDP

; Stack slot of Unused_Delete_File, after its push bp; mov bp, sp
delete_path     EQU     <word ptr [bp+6]>       ; near pointer (DS) to the NUL-terminated path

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
        push    bp
        mov     bp, sp
        push    es
        push    di
        push    ds
        push    si
        mov     dx, delete_path                 ; DS:DX = path
        mov     ah, DOS_DELETE_FILE
        int     INT_DOS
        xor     ah, ah
        pop     si
        pop     ds
        pop     di
        pop     es
        pop     bp
        ret
_Unused_Delete_File ENDP

; Stack slots of Get_File_Size, after its push bp; mov bp, sp; sub sp, 4
size_name       EQU     <word ptr [bp+6]>       ; near pointer (DS) to the path or pattern
size_dta_off    EQU     <word ptr [bp-4]>       ; far address of the size in the DTA: offset
size_dta_seg    EQU     <word ptr [bp-2]>       ; ... and segment

; long far Get_File_Size(char *path)
;
; Returns the size in bytes of a file, found with DOS's find first: the game checks LBX
; files', MAGIC.SET's and the SAVEn.GAM saves' sizes with it.
;
; path, at [bp+6]: a near pointer (DS) to the NUL-terminated path; with wildcards, the first
; plain file that matches it.
;
; Returns DX:AX = the size, or 0 if no plain file matches (a hidden, system or directory entry
; is not found). Changes BX, CX and the flags; saves ES, DS, SI and DI. Uses DOS's current
; disk transfer area, so it ends any search of Find_File's in progress. The mouse handler's
; cursor redraw is held off around the DOS calls (Hold_Cursor_Drawing/Resume_Cursor_Drawing) and restored to what it was.
_Get_File_Size PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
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
        mov     size_dta_off, bx
        mov     bx, es
        mov     size_dta_seg, bx

        ; Find the first plain file matching path
        push    ds
        mov     ah, DOS_FIND_FIRST
        mov     cx, DOS_ATTR_NORMAL
        mov     dx, size_name                   ; DS:DX = path
        int     INT_DOS
        pop     ds
        jb      L073E6                          ; CF: no file matches

        ; Found: read the size's two words from the DTA
        mov     ax, size_dta_seg
        mov     es, ax
        mov     di, size_dta_off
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

L073E6:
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

; Stack slots of Unused_Get_File_Time_Stamp, after its push bp; mov bp, sp; sub sp, 4
stamp_name      EQU     <word ptr [bp+6]>       ; near pointer (DS) to the path or pattern
stamp_dta_off   EQU     <word ptr [bp-4]>       ; far address of the time stamp in the DTA: offset
stamp_dta_seg   EQU     <word ptr [bp-2]>       ; ... and segment

; long far Unused_Get_File_Time_Stamp(char *path)
;
; Returns the time a file was last written, found with DOS's find first. Has no caller in this
; version.
;
; path, at [bp+6]: a near pointer (DS) to the NUL-terminated path; with wildcards, the first
; plain file that matches it.
;
; Returns DOS's packed date in DX and packed time in AX. Does not check whether a file was
; found: if none matches, it returns what the DTA held before. Changes BX, CX and the flags;
; saves ES, DS, SI and DI. Uses DOS's current disk transfer area, so it ends any search of
; Find_File's in progress. The mouse handler's cursor redraw is held off around the DOS calls
; (Hold_Cursor_Drawing/Resume_Cursor_Drawing) and restored to what it was.
_Unused_Get_File_Time_Stamp PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 4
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
        mov     stamp_dta_off, bx
        mov     bx, es
        mov     stamp_dta_seg, bx

        ; Find the first plain file matching path (the result is not checked)
        push    ds
        mov     ah, DOS_FIND_FIRST
        mov     cx, DOS_ATTR_NORMAL
        mov     dx, stamp_name                  ; DS:DX = path
        int     INT_DOS
        pop     ds

        ; Read the time and the date that follows it from the DTA
        mov     ax, stamp_dta_seg
        mov     es, ax
        mov     di, stamp_dta_off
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

; Stack slot of Unused_Drive_Exists, after its push bp; mov bp, sp
test_drive      EQU     <word ptr [bp+6]>       ; drive to test, 0 = A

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
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; Keep the current drive, then try to select the one to test
        mov     ax, test_drive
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
        jne     L07474
        mov     bx, 0FFFFh
        jmp     short L07477
        db      90h
L07474:
        mov     bx, 0

L07477:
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

; Stack slot of Unused_Get_Current_Directory, after its push bp; mov bp, sp
cwd_buffer      EQU     <word ptr [bp+6]>       ; near pointer (DS) to at least 67 bytes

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
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Write the current drive as "X:\"
        mov     ah, DOS_GET_DRIVE
        int     INT_DOS                         ; AL = drive, 0 = A
        mov     si, cwd_buffer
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
