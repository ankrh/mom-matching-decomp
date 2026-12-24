; Segment at file offset 0x9490, written in assembly (ASSEMBLY.md: files written in assembly).
; The expanded memory (LIM EMS 4.0) driver calls under the EMM loaders of EMMLOAD.C: detect the
; driver and its page frame, count handles and free pages, allocate, name and free handles, map a
; handle's logical pages into the 64K page frame, and copy bytes between conventional memory and
; a handle's pages through the frame.
;
; Every routine is far and takes its arguments on the stack in C's order. All but EMM_Get_Page_Frame and
; EMM_Map_Four_Pages_Multiple save ES and DS (most also SI and DI) whether or not they change them. EMS reports
; failure in AH rather than the carry flag; the routines that return a value turn it into 0.

        INCLUDE HARDWARE.INC

; emm_page_map, the table for EMS_MAP_MULTIPLE: EMS_FRAME_PAGES pairs of words, each a logical
; page of the handle and the physical page it goes to
MAP_PAIR_LOGICAL EQU    0                       ; word: the logical page
MAP_PAIR_PHYSICAL EQU   2                       ; word: the physical page, 0 to 3
MAP_PAIR_SIZE   EQU     4                       ; bytes of one pair

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _emm_page_frame:WORD
        EXTRN   _emm_device_name:WORD
        EXTRN   _emm_page_map:WORD
_DATA   ENDS

EMS_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:EMS_TEXT, DS:DGROUP
        PUBLIC  _EMM_Detect, _EMM_Get_Handle_Count, _EMM_Get_Free_Pages, _EMM_Get_Handle_Pages
        PUBLIC  _EMM_Allocate_Named_Handle
        PUBLIC  _EMM_Get_Handle_Name, _EMM_Release_Handle, _EMM_Read, _EMM_Write, _EMM_Get_Page_Frame
        PUBLIC  _EMM_Map_Four_Pages, _EMM_Map_Four_Pages_Multiple

; Scratch word in the code segment: the first logical page that EMM_Read and EMM_Write map,
; kept here while BX is reloaded for each of the four mappings.
first_page LABEL BYTE
        db      0, 0

; int far EMM_Detect(void)
;
; Checks for a usable expanded memory driver, the way the LIM specification describes: the
; driver's device "EMMXXXX0" (emm_device_name) must open, be a device rather than a file, and be ready;
; the driver must be version 4.0 or later. Records the page frame's segment in emm_page_frame.
;
; No arguments.
;
; Returns AX = -1 (true) if EMS 4.0 is there, 0 if not. If an IOCTL call fails or the device is
; not ready, the device stays open. Changes BX, DX and the flags; saves SI, DI, ES and DS.
_EMM_Detect PROC FAR
        push    si
        push    di
        push    es
        push    ds

        ; DOS: open the driver's device by name; BX = its handle
        mov     dx, offset DGROUP:_emm_device_name
        mov     ax, DOS_OPEN_FILE SHL 8 OR DOS_OPEN_READ
        int     INT_DOS
        jb      detect_failed
        mov     bx, ax

        ; DOS: a device, not a disk file that happens to have the name?
        ; LATENT BUG: where EMMXXXX0 is a disk file or the driver is not ready, the game would
        ; run with one DOS file handle fewer. These failures, here and at the ready test below,
        ; jump to detect_failed without DOS_CLOSE_FILE; but Init_EMM, the one caller, quits
        ; whenever EMM_Detect fails, and DOS closes the handle as the game exits.
        mov     ax, DOS_IOCTL SHL 8 OR DOS_IOCTL_GET_INFO
        int     INT_DOS
        jb      detect_failed
        and     dx, DOS_DEVINFO_DEVICE
        je      detect_failed

        ; DOS: is the driver ready (output status AL = FFh)?
        mov     ax, DOS_IOCTL SHL 8 OR DOS_IOCTL_OUT_STATUS
        int     INT_DOS
        jb      detect_failed
        or      al, al
        je      detect_failed

        ; DOS: close the device; the driver is called through INT_EMS from here on
        mov     ah, DOS_CLOSE_FILE
        int     INT_DOS
        jb      detect_failed

        ; EMS: version 4.0 or later (AL - 40h not negative, in signed bytes)
        mov     ah, EMS_GET_VERSION
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     detect_failed
        cmp     al, EMS_VERSION_4
        js      detect_failed                   ; LATENT BUG: an EMS driver of version 12.0 or later would
                                                ; count as too old, and the game would quit for want of EMS.
                                                ; js tests AL - EMS_VERSION_4 as a signed byte, negative
                                                ; from 0C0h up; no such driver exists

        ; EMS: record the page frame's segment in emm_page_frame
        mov     ah, EMS_GET_FRAME
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     detect_failed
        mov     word ptr _emm_page_frame, bx

        ; Usable: return true
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        ret

        ; No driver, or too old: return false
detect_failed:
        mov     ax, 0
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_EMM_Detect ENDP

; int far EMM_Get_Handle_Count(void)
;
; Gives the number of EMS handles open in the system, its own and other programs', as the upper
; bound for the scan of handle names at startup.
;
; No arguments.
;
; Returns the count in AX, or 0 if the driver failed. Changes BX and the flags; saves SI, DI, ES
; and DS.
_EMM_Get_Handle_Count PROC FAR
        push    es
        push    ds
        push    si
        push    di

        ; EMS: BX = handles open
        mov     ah, EMS_GET_HANDLE_COUNT
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     handle_count_failed

        ; Done: return the count
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; Failed: return 0
handle_count_failed:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_EMM_Get_Handle_Count ENDP

; unsigned far EMM_Get_Free_Pages(void)
;
; Gives the number of EMS pages (16K each) not yet allocated to any handle.
;
; No arguments.
;
; Returns the count in AX, or 0 if the driver failed. Changes BX, DX (all pages, on success)
; and the flags; saves SI, DI, ES and DS.
_EMM_Get_Free_Pages PROC FAR
        push    es
        push    ds
        push    si
        push    di

        ; EMS: BX = unallocated pages, DX = all pages
        mov     ah, EMS_GET_FREE_PAGES
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     free_pages_failed

        ; Done: return the unallocated pages
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; Failed: return 0
free_pages_failed:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_EMM_Get_Free_Pages ENDP

; int far EMM_Get_Handle_Pages(int handle)
;
; Gives the number of EMS pages (16K each) allocated to a handle.
;
; handle, at [bp+6]: the EMS handle.
;
; Returns the count in AX, or 0 if the driver failed. Changes BX, DX and the flags; saves SI,
; DI, ES and DS.
_EMM_Get_Handle_Pages PROC FAR
        ARG     handle:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; EMS: BX = the handle's pages
        mov     ah, EMS_GET_HANDLE_PAGES
        mov     dx, handle
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     handle_pages_failed

        ; Done: return the count
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; Failed: return 0
handle_pages_failed:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Get_Handle_Pages ENDP

; int far EMM_Allocate_Named_Handle(int pages, char *name)
;
; Allocates EMS pages under a new handle and names it, so that a later run of the game (or the
; other executable) finds the data there by name: "YO MOMA", "VGAFILEH", an LBX file's name.
;
; pages, at [bp+6]: the number of 16K pages.
; handle_name, at [bp+8]: name, a near pointer (DS) to the name, read as EMS_NAME_LEN bytes.
; new_handle, at [bp-2]: the handle the allocation gave.
;
; Returns the new handle in AX, or 0 if either call failed. If the naming fails the pages stay
; allocated. Changes BX, DX and the flags; saves SI, DI, ES and DS.
_EMM_Allocate_Named_Handle PROC FAR
        ARG     pages:WORD, handle_name:WORD
        LOCAL   new_handle:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; EMS: allocate the pages; DX = the new handle
        mov     ah, EMS_ALLOCATE
        mov     bx, pages
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     allocate_failed
        mov     new_handle, dx

        ; EMS: name the handle from DS:SI
        mov     ax, EMS_HANDLE_NAME SHL 8 OR EMS_NAME_SET
        mov     si, handle_name
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     allocate_failed                 ; BUG: where EMS refuses the name, as it does one another
                                                ; handle already has (such as a reserved handle a crashed
                                                ; run left), the pages are lost to the game, and to every
                                                ; later run, until the machine restarts. The failure returns
                                                ; 0 without EMS_DEALLOCATE of new_handle, so the caller
                                                ; cannot free it, and Init_EMM's scan skips the unnamed
                                                ; handle

        ; Done: return the handle
        mov     ax, new_handle
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret

        ; Failed: return 0
allocate_failed:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_EMM_Allocate_Named_Handle ENDP

; int far EMM_Get_Handle_Name(char *buffer, int handle)
;
; Reads an EMS handle's name, to find the game's own handles left by an earlier run.
;
; buffer, at [bp+6]: a near pointer (DS) to at least EMS_NAME_LEN + 1 bytes.
; handle, at [bp+8]: the EMS handle.
;
; Returns AX = -1 (true) with the name in the buffer, NUL-terminated, or 0 if the driver failed
; (a handle that is not open). Changes BX, DX and the flags; saves SI, DI, ES and DS.
_EMM_Get_Handle_Name PROC FAR
        ARG     buffer:WORD, handle:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; EMS: copy the handle's name to ES:DI = DS:buffer
        mov     ax, EMS_HANDLE_NAME SHL 8 OR EMS_NAME_GET
        mov     dx, handle
        mov     di, buffer
        mov     bx, ds
        mov     es, bx
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     handle_name_failed

        ; Terminate the name, which EMS gives without a NUL when it is 8 characters long
        mov     di, buffer
        add     di, EMS_NAME_LEN
        mov     al, 0
        stosb

        ; Done: return true
        mov     ax, 0FFFFh
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; Failed: return false
handle_name_failed:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Get_Handle_Name ENDP

; void far EMM_Release_Handle(int handle)
;
; Frees an EMS handle and its pages.
;
; handle, at [bp+6]: the EMS handle; 0 (no handle, or the system's own) is skipped.
;
; Returns nothing; the driver's status is ignored. Changes AX, DX and the flags; saves SI, DI,
; ES and DS.
_EMM_Release_Handle PROC FAR
        ARG     handle:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; EMS: free the handle, unless it is 0
        cmp     handle, 0
        je      release_done
        mov     ah, EMS_DEALLOCATE
        mov     dx, handle
        int     INT_EMS

release_done:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Release_Handle ENDP

; void far EMM_Read(unsigned dst_off, unsigned dst_seg, long position, unsigned count,
;                    int handle)
;
; Copies bytes out of an EMS handle into conventional memory: LBX headers and entries cached in
; EMM, and the screen saved there. Maps the four logical pages from the one holding position
; on into the page frame and copies from there, so position's offset in its page plus count must
; not pass 64K.
;
; dst_off, at [bp+6], and dst_seg, at [bp+8]: the destination; a segment of 0 stands for DS,
; and the routine writes DS over it in the caller's argument.
; position, at [bp+0Ah]: the byte position in the handle.
; count, at [bp+0Eh]: the number of bytes. handle, at [bp+10h]: the EMS handle.
; unused_word, at [bp-2]: a word the routine reserves and never uses.
;
; Returns nothing; the mapping status is ignored, and the four pages stay mapped. Changes AX,
; BX, CX, DX, the flags and first_page; saves SI, DI, ES and DS. Copies upwards: the direction
; flag must be clear, as Borland C leaves it.
_EMM_Read PROC FAR
        ARG     dst_off:WORD, dst_seg:WORD, position:DWORD, count:WORD, handle:WORD
        LOCAL   unused_word:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; A destination segment of 0 means DS
        cmp     dst_seg, 0
        jne     read_split_position
        mov     ax, ds
        mov     dst_seg, ax

        ; Split the position: first logical page = position / 16K into first_page,
        ; SI = position mod 16K, the offset in that page
read_split_position:
        mov     ax, word ptr position
        mov     dx, word ptr position+2
        shl     ax, 1                           ; DX:AX shifted left 2: DX = the 16K page
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        mov     bx, dx
        mov     word ptr cs:first_page, bx
        shr     ax, 1                           ; back again, without the page's two bits
        shr     ax, 1
        mov     si, ax

        ; EMS: map the first page into physical page 0
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     dx, handle
        int     INT_EMS

        ; EMS: map the next page into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, word ptr cs:first_page
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; EMS: map the page after into physical page 2
        mov     ax, EMS_MAP_PAGE SHL 8 OR 2
        mov     bx, word ptr cs:first_page
        inc     bx
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; EMS: map the fourth page into physical page 3
        mov     ax, EMS_MAP_PAGE SHL 8 OR 3
        mov     bx, word ptr cs:first_page
        inc     bx
        inc     bx
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; Copy count bytes from the page frame (DS:SI) to the destination (ES:DI); emm_page_frame is
        ; read while DS is still DGROUP
        mov     ax, dst_seg
        mov     es, ax
        mov     di, dst_off
        mov     cx, count
        mov     ax, word ptr _emm_page_frame
        mov     ds, ax
        rep movsb

        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_EMM_Read ENDP

; void far EMM_Write(unsigned src_off, unsigned src_seg, long position, unsigned count,
;                    int handle)
;
; Copies bytes from conventional memory into an EMS handle: the reverse of EMM_Read, used to
; save the screen and cached data in EMM. Maps the four logical pages from the one holding
; position on into the page frame and copies there, so position's offset in its page plus count
; must not pass 64K.
;
; src_off, at [bp+6], and src_seg, at [bp+8]: the source; a segment of 0 stands for DS, and the
; routine writes DS over it in the caller's argument.
; position, at [bp+0Ah]: the byte position in the handle.
; count, at [bp+0Eh]: the number of bytes. handle, at [bp+10h]: the EMS handle.
; unused_word, at [bp-2]: a word the routine reserves and never uses.
;
; Returns nothing; the mapping status is ignored, and the four pages stay mapped. Changes AX,
; BX, CX, DX, the flags and first_page; saves SI, DI, ES and DS. Copies upwards: the direction
; flag must be clear.
_EMM_Write PROC FAR
        ARG     src_off:WORD, src_seg:WORD, position:DWORD, count:WORD, handle:WORD
        LOCAL   unused_word:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; A source segment of 0 means DS
        cmp     src_seg, 0
        jne     write_split_position
        mov     ax, ds
        mov     src_seg, ax

        ; Split the position: first logical page = position / 16K into first_page,
        ; DI = position mod 16K, the offset in that page
write_split_position:
        mov     ax, word ptr position
        mov     dx, word ptr position+2
        shl     ax, 1                           ; DX:AX shifted left 2: DX = the 16K page
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        mov     bx, dx
        mov     word ptr cs:first_page, bx
        shr     ax, 1                           ; back again, without the page's two bits
        shr     ax, 1
        mov     di, ax

        ; EMS: map the first page into physical page 0
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     dx, handle
        int     INT_EMS

        ; EMS: map the next page into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, word ptr cs:first_page
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; EMS: map the page after into physical page 2
        mov     ax, EMS_MAP_PAGE SHL 8 OR 2
        mov     bx, word ptr cs:first_page
        inc     bx
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; EMS: map the fourth page into physical page 3
        mov     ax, EMS_MAP_PAGE SHL 8 OR 3
        mov     bx, word ptr cs:first_page
        inc     bx
        inc     bx
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; Copy count bytes from the source (DS:SI) to the page frame (ES:DI); emm_page_frame is read
        ; before DS changes
        mov     ax, word ptr _emm_page_frame
        mov     es, ax
        mov     cx, count
        mov     si, src_off
        mov     ax, src_seg
        mov     ds, ax
        rep movsb

        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_EMM_Write ENDP

; unsigned far EMM_Get_Page_Frame(void)
;
; Gives the EMS page frame's segment, emm_page_frame, which EMM_Detect recorded. Loads DS with
; DGROUP itself, so a caller may have DS elsewhere.
;
; No arguments.
;
; Returns the segment in AX. Changes nothing else; saves DS.
_EMM_Get_Page_Frame PROC FAR
        ; Read emm_page_frame through DGROUP, whatever DS the caller has
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _emm_page_frame
        pop     ds
        ret
_EMM_Get_Page_Frame ENDP

; void far EMM_Map_Four_Pages(int handle, int first)
;
; Maps four logical pages of an EMS handle, first to first + 3, into the four physical pages of
; the page frame, with one call each: 64K of the handle at emm_page_frame:0, for the loaders that read a
; file into the frame page by page.
;
; handle, at [bp+6]: the EMS handle. first, at [bp+8]: the first logical page.
;
; Returns nothing; the status is ignored. Changes AX, BX, DX and the flags; saves ES and DS.
_EMM_Map_Four_Pages PROC FAR
        ARG     handle:WORD, first:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds

        ; EMS: map page first into physical page 0
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     dx, handle
        mov     bx, first
        int     INT_EMS

        ; EMS: map page first + 1 into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, first
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; EMS: map page first + 2 into physical page 2
        mov     ax, EMS_MAP_PAGE SHL 8 OR 2
        mov     bx, first
        inc     bx
        inc     bx
        mov     dx, handle
        int     INT_EMS

        ; EMS: map page first + 3 into physical page 3
        mov     ax, EMS_MAP_PAGE SHL 8 OR 3
        mov     bx, first
        inc     bx
        inc     bx
        inc     bx
        mov     dx, handle
        int     INT_EMS

        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Map_Four_Pages ENDP

; void far EMM_Map_Four_Pages_Multiple(int first, int handle)
;
; Maps logical pages first to first + 3 of an EMS handle into physical pages 0 to 3 in one EMS
; 4.0 call, through emm_page_map: four (logical, physical) word pairs whose physical pages stay 0 to
; 3. Its arguments come in the reverse order of EMM_Map_Four_Pages's. The assembly drawing code (S12A60,
; S16970, S16F90) calls it, so it loads DS with DGROUP itself and saves every register it uses.
;
; first, at [bp+6]: the first logical page. handle, at [bp+8]: the EMS handle.
;
; Returns nothing; the status is ignored. Changes only the flags; saves AX, BX, CX, DX, SI and
; DS.
_EMM_Map_Four_Pages_Multiple PROC FAR
        ARG     first:WORD, handle:WORD
        push    bp
        mov     bp, sp
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    ds

        ; BX = the first page, DX = the handle; DS = DGROUP, whatever the caller had
        mov     bx, first
        mov     dx, handle
        mov     ax, DGROUP
        mov     ds, ax

        ; Write first .. first + 3 into the logical page words of emm_page_map's four pairs
        mov     word ptr _emm_page_map+MAP_PAIR_LOGICAL, bx
        inc     bx
        mov     word ptr _emm_page_map+MAP_PAIR_SIZE+MAP_PAIR_LOGICAL, bx
        inc     bx
        mov     word ptr _emm_page_map+2*MAP_PAIR_SIZE+MAP_PAIR_LOGICAL, bx
        inc     bx
        mov     word ptr _emm_page_map+3*MAP_PAIR_SIZE+MAP_PAIR_LOGICAL, bx
        inc     bx                              ; first + 4, which nothing uses

        ; EMS: map the four pairs at DS:SI for handle DX, physical pages by number
        mov     cx, EMS_FRAME_PAGES
        mov     si, offset DGROUP:_emm_page_map
        mov     ax, EMS_MAP_MULTIPLE SHL 8 OR EMS_MAP_BY_NUMBER
        int     INT_EMS

        pop     ds
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        pop     bp
        ret
_EMM_Map_Four_Pages_Multiple ENDP

EMS_TEXT ENDS
        END
