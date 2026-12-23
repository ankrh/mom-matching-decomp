; Segment at file offset 0x74B0, written in assembly (ASSEMBLY.md: files written in assembly).
; DOS file services: searching a directory for files, and the free space on the current drive.

        INCLUDE HARDWARE.INC

        EXTRN   _Hold_Cursor_Drawing:FAR
        EXTRN   _Resume_Cursor_Drawing:FAR

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

DOSFIND_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:DOSFIND_TEXT, DS:DGROUP
        PUBLIC  _Find_File, _Unused_Get_Free_Disk_Space

; int far Find_File(char *pattern, char *found)
;
; Finds a file on disk (the game's test that a file such as CONFIG.MOM, MAGIC.SET, a SAVEn.GAM,
; an LBX file or a SCRDMPnn.FLI exists): the first that matches pattern (wildcards allowed) or, when pattern is "", the next match of the
; last search. Copies the name found, without its path, to found (at least 13 bytes), or stores
; "" there when no (more) file matches. Returns -1 (0FFFFh) if a file was found, 0 if not.
;
; Searches plain files only (no hidden, system or directory entries). Uses DOS's current disk
; transfer area for the search state, so a search must not be interleaved with other DTA users
; (Get_File_Size, Unused_Get_File_Time_Stamp). Arguments on the stack (near pointers into DGROUP):
; pattern at [bp+6], or "" for the next match; found at [bp+8], which receives the name.
; dta_name, at [bp-4]: the far address of the found name in the DTA.
; Changes BX, CX, DX and flags; saves SI, DI, DS and ES.
; The mouse handler's cursor redraw is held off around the DOS calls
; (Hold_Cursor_Drawing/Resume_Cursor_Drawing) and restored to what it was.
_Find_File PROC FAR
        ARG     pattern:WORD, found:WORD
        LOCAL   dta_name:DWORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    di
        push    ds
        push    si
        push    ds                              ; DGROUP, for after the copy loop

        ; Keep the mouse handler from redrawing the cursor while DOS works
        call    _Hold_Cursor_Drawing

        ; Note where DOS will leave the found name: in the current DTA
        mov     ah, DOS_GET_DTA
        int     INT_DOS                         ; ES:BX = DTA
        add     bx, DTA_FIND_NAME
        mov     word ptr dta_name, bx
        mov     bx, es
        mov     word ptr dta_name+2, bx

        ; An empty pattern continues the last search
        mov     si, pattern
        lodsb
        cmp     al, 0
        je      L074E8

        ; Start a search: first plain file matching the pattern
        push    ds
        mov     ah, DOS_FIND_FIRST
        mov     cx, DOS_ATTR_NORMAL
        mov     dx, pattern                     ; DS:DX = pattern
        int     INT_DOS
        pop     ds
        jb      L07516                          ; CF: no file matches
        jmp     short L074EE
        db      90h
L074E8:
        ; Continue the search: the next matching file
        mov     ah, DOS_FIND_NEXT
        int     INT_DOS
        jb      L07516                          ; CF: no more files

L074EE:
        ; Copy the found name, with its terminating 0, from the DTA to found
        mov     ax, ds
        mov     es, ax
        mov     di, found                       ; ES:DI = found, in DGROUP
        mov     si, word ptr dta_name
        mov     ax, word ptr dta_name+2
        mov     ds, ax                          ; DS:SI = name in the DTA
L074FD:
        lodsb
        stosb
        cmp     al, 0
        jne     L074FD

        ; Found: restore DS and the cursor redraw, return -1
        mov     ax, 0FFFFh
        pop     ds
        push    ax
        call    _Resume_Cursor_Drawing
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret

L07516:
        ; Not found: found = "", restore DS and the cursor redraw, return 0
        mov     al, 0
        mov     si, found
        mov     byte ptr [si], al
        mov     ax, 0
        pop     ds
        push    ax
        call    _Resume_Cursor_Drawing
        pop     ax
        pop     si
        pop     ds
        pop     di
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Find_File ENDP

; long far Unused_Get_Free_Disk_Space(void)
;
; Returns in DX:AX the free disk space, in bytes, on the current drive, or -1 (0FFFFFFFFh) if
; DOS reports the drive invalid. Quirk: the cluster size (sectors x bytes per sector) is taken
; to fit in 16 bits. No routine of the three executables calls it.
;
; Changes BX, CX and flags; saves SI, DI, DS and ES.
_Unused_Get_Free_Disk_Space PROC FAR
        push    es
        push    di
        push    ds
        push    si

        ; Ask DOS for the current drive's cluster counts
        mov     dx, 0                           ; DL = 0: current drive
        mov     ah, DOS_GET_FREE_SPACE
        int     INT_DOS
        cmp     ax, DOS_BAD_DRIVE
        je      L07547

        ; Bytes free = sectors per cluster x bytes per sector x free clusters
        mul     cx                              ; AX = bytes per cluster
        mul     bx                              ; DX:AX = bytes free
        jmp     short L0754D
        db      90h
L07547:
        ; Invalid drive: return -1
        mov     dx, 0FFFFh
        mov     ax, 0FFFFh
L0754D:
        pop     si
        pop     ds
        pop     di
        pop     es
        ret
_Unused_Get_Free_Disk_Space ENDP

DOSFIND_TEXT ENDS
        END
