; Segment at file offset 0x9490, written in assembly (ASSEMBLY.md: TASM segments).
; The expanded memory (LIM EMS 4.0) driver calls under the EMM loaders of S09750.C: detect the
; driver and its page frame, count handles and free pages, allocate, name and free handles, map a
; handle's logical pages into the 64K page frame, and copy bytes between conventional memory and
; a handle's pages through the frame.
;
; Every routine is far and takes its arguments on the stack in C's order. All but EMM_Get_Page_Frame and
; EMM_Map_Four_Pages_Multiple save ES and DS (most also SI and DI) whether or not they change them. EMS reports
; failure in AH rather than the carry flag; the routines that return a value turn it into 0.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _emm_page_frame:WORD
        EXTRN   _emm_device_name:WORD
        EXTRN   _emm_page_map:WORD
_DATA   ENDS

S09490_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S09490_TEXT, DS:DGROUP
        PUBLIC  _EMM_Detect, _EMM_Get_Handle_Count, _EMM_Get_Free_Pages, _EMM_Get_Handle_Pages, _EMM_Allocate_Named_Handle
        PUBLIC  _EMM_Get_Handle_Name, _EMM_Release_Handle, _EMM_Read, _EMM_Write, _EMM_Get_Page_Frame
        PUBLIC  _EMM_Map_Four_Pages, _EMM_Map_Four_Pages_Multiple

; Scratch word in the code segment: the first logical page that EMM_Read and EMM_Write map,
; kept here while BX is reloaded for each of the four mappings.
L0949A LABEL BYTE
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
; not ready, the device stays open. Changes BX, DX and the flags.
_EMM_Detect PROC FAR
        push    si
        push    di
        push    es
        push    ds

        ; DOS: open the driver's device by name; BX = its handle
        mov     dx, offset DGROUP:_emm_device_name
        mov     ax, DOS_OPEN_FILE SHL 8 OR DOS_OPEN_READ
        int     INT_DOS
        jb      L094EC
        mov     bx, ax

        ; DOS: a device, not a disk file that happens to have the name?
        mov     ax, DOS_IOCTL SHL 8 OR DOS_IOCTL_GET_INFO
        int     INT_DOS
        jb      L094EC
        and     dx, DOS_DEVINFO_DEVICE
        je      L094EC

        ; DOS: is the driver ready (output status AL = FFh)?
        mov     ax, DOS_IOCTL SHL 8 OR DOS_IOCTL_OUT_STATUS
        int     INT_DOS
        jb      L094EC
        or      al, al
        je      L094EC

        ; DOS: close the device; the driver is called through INT_EMS from here on
        mov     ah, DOS_CLOSE_FILE
        int     INT_DOS
        jb      L094EC

        ; EMS: version 4.0 or later (AL - 40h not negative, in signed bytes)
        mov     ah, EMS_GET_VERSION
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L094EC
        cmp     al, EMS_VERSION_4
        js      L094EC

        ; EMS: record the page frame's segment in emm_page_frame
        mov     ah, EMS_GET_FRAME
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L094EC
        mov     word ptr _emm_page_frame, bx

        ; Usable: return true
        mov     ax, 0FFFFh
        pop     ds
        pop     es
        pop     di
        pop     si
        ret

        ; No driver, or too old: return false
L094EC:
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
; Returns the count in AX, or 0 if the driver failed. Changes BX and the flags.
_EMM_Get_Handle_Count PROC FAR
        push    es
        push    ds
        push    si
        push    di

        ; EMS: BX = handles open
        mov     ah, EMS_GET_HANDLE_COUNT
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L09508

        ; Done: return the count
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; Failed: return 0
L09508:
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
; and the flags.
_EMM_Get_Free_Pages PROC FAR
        push    es
        push    ds
        push    si
        push    di

        ; EMS: BX = unallocated pages, DX = all pages
        mov     ah, EMS_GET_FREE_PAGES
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L09524

        ; Done: return the unallocated pages
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; Failed: return 0
L09524:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_EMM_Get_Free_Pages ENDP

; Stack slot of EMM_Get_Handle_Pages, after its push bp; mov bp, sp
pages_handle    EQU     <word ptr [bp+6]>       ; EMS handle

; int far EMM_Get_Handle_Pages(int handle)
;
; Gives the number of EMS pages (16K each) allocated to a handle.
;
; handle, at [bp+6]: the EMS handle.
;
; Returns the count in AX, or 0 if the driver failed. Changes BX, DX and the flags.
_EMM_Get_Handle_Pages PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; EMS: BX = the handle's pages
        mov     ah, EMS_GET_HANDLE_PAGES
        mov     dx, pages_handle
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L09547

        ; Done: return the count
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; Failed: return 0
L09547:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Get_Handle_Pages ENDP

; Stack slots of EMM_Allocate_Named_Handle, after its push bp; mov bp, sp
alloc_pages     EQU     <word ptr [bp+6]>       ; pages (16K each) to allocate
alloc_name      EQU     <word ptr [bp+8]>       ; near pointer (DS) to the handle's name
alloc_handle    EQU     <word ptr [bp-2]>       ; local: the new handle

; int far EMM_Allocate_Named_Handle(int pages, char *name)
;
; Allocates EMS pages under a new handle and names it, so that a later run of the game (or the
; other executable) finds the data there by name: "YO MOMA", "VGAFILEH", an LBX file's name.
;
; pages, at [bp+6]: the number of 16K pages.
; name, at [bp+8]: a near pointer (DS) to the name, read as EMS_NAME_LEN bytes.
;
; Returns the new handle in AX, or 0 if either call failed. If the naming fails the pages stay
; allocated. Changes BX, DX and the flags; SI is restored.
_EMM_Allocate_Named_Handle PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di

        ; EMS: allocate the pages; DX = the new handle
        mov     ah, EMS_ALLOCATE
        mov     bx, alloc_pages
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L09581
        mov     alloc_handle, dx

        ; EMS: name the handle from DS:SI
        mov     ax, EMS_HANDLE_NAME SHL 8 OR EMS_NAME_SET
        mov     si, alloc_name
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L09581

        ; Done: return the handle
        mov     ax, alloc_handle
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret

        ; Failed: return 0
L09581:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_EMM_Allocate_Named_Handle ENDP

; Stack slots of EMM_Get_Handle_Name, after its push bp; mov bp, sp
name_buffer     EQU     <word ptr [bp+6]>       ; near pointer (DS) to a buffer of 9 bytes
name_handle     EQU     <word ptr [bp+8]>       ; EMS handle

; int far EMM_Get_Handle_Name(char *buffer, int handle)
;
; Reads an EMS handle's name, to find the game's own handles left by an earlier run.
;
; buffer, at [bp+6]: a near pointer (DS) to at least EMS_NAME_LEN + 1 bytes.
; handle, at [bp+8]: the EMS handle.
;
; Returns AX = -1 (true) with the name in the buffer, NUL-terminated, or 0 if the driver failed
; (a handle that is not open). Changes BX, DX and the flags; DI and ES are restored.
_EMM_Get_Handle_Name PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; EMS: copy the handle's name to ES:DI = DS:buffer
        mov     ax, EMS_HANDLE_NAME SHL 8 OR EMS_NAME_GET
        mov     dx, name_handle
        mov     di, name_buffer
        mov     bx, ds
        mov     es, bx
        int     INT_EMS
        cmp     ah, EMS_OK
        jne     L095B9

        ; Terminate the name, which EMS gives without a NUL when it is 8 characters long
        mov     di, name_buffer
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
L095B9:
        mov     ax, 0
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Get_Handle_Name ENDP

; Stack slot of EMM_Release_Handle, after its push bp; mov bp, sp
free_handle     EQU     <word ptr [bp+6]>       ; EMS handle, or 0 for none

; void far EMM_Release_Handle(int handle)
;
; Frees an EMS handle and its pages.
;
; handle, at [bp+6]: the EMS handle; 0 (no handle, or the system's own) is skipped.
;
; Returns nothing; the driver's status is ignored. Changes AX, DX and the flags.
_EMM_Release_Handle PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; EMS: free the handle, unless it is 0
        cmp     free_handle, 0
        je      L095D6
        mov     ah, EMS_DEALLOCATE
        mov     dx, free_handle
        int     INT_EMS

L095D6:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Release_Handle ENDP

; Stack slots of EMM_Read, after its push bp; mov bp, sp
get_dst_off     EQU     <word ptr [bp+6]>       ; destination: offset
get_dst_seg     EQU     <word ptr [bp+8]>       ; destination: segment, 0 for DS
get_pos_lo      EQU     <word ptr [bp+0Ah]>     ; byte position in the handle, low word
get_pos_hi      EQU     <word ptr [bp+0Ch]>     ; byte position in the handle, high word
get_count       EQU     <word ptr [bp+0Eh]>     ; bytes to copy
get_handle      EQU     <word ptr [bp+10h]>     ; EMS handle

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
; position, at [bp+0Ah] (low word) and [bp+0Ch] (high word): the byte position in the handle.
; count, at [bp+0Eh]: the number of bytes. handle, at [bp+10h]: the EMS handle.
;
; Returns nothing; the mapping status is ignored, and the four pages stay mapped. Changes AX,
; BX, CX, DX, the flags and the word at L0949A; SI, DI, ES and DS are restored. Reserves a word
; at [bp-2] that it never uses. Copies upwards: the direction flag must be clear, as Borland C
; leaves it.
_EMM_Read PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di

        ; A destination segment of 0 means DS
        cmp     get_dst_seg, 0
        jne     L095F1
        mov     ax, ds
        mov     get_dst_seg, ax

        ; Split the position: first logical page = position / 16K into L0949A,
        ; SI = position mod 16K, the offset in that page
L095F1:
        mov     ax, get_pos_lo
        mov     dx, get_pos_hi
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        mov     bx, dx
        mov     word ptr cs:L0949A, bx
        shr     ax, 1
        shr     ax, 1
        mov     si, ax

        ; EMS: map the first page into physical page 0
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     dx, get_handle
        int     INT_EMS

        ; EMS: map the next page into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, word ptr cs:L0949A
        inc     bx
        mov     dx, get_handle
        int     INT_EMS

        ; EMS: map the page after into physical page 2
        mov     ax, EMS_MAP_PAGE SHL 8 OR 2
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        mov     dx, get_handle
        int     INT_EMS

        ; EMS: map the fourth page into physical page 3
        mov     ax, EMS_MAP_PAGE SHL 8 OR 3
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        inc     bx
        mov     dx, get_handle
        int     INT_EMS

        ; Copy count bytes from the page frame (DS:SI) to the destination (ES:DI); emm_page_frame is
        ; read while DS is still DGROUP
        mov     ax, get_dst_seg
        mov     es, ax
        mov     di, get_dst_off
        mov     cx, get_count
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

; Stack slots of EMM_Write, after its push bp; mov bp, sp
put_src_off     EQU     <word ptr [bp+6]>       ; source: offset
put_src_seg     EQU     <word ptr [bp+8]>       ; source: segment, 0 for DS
put_pos_lo      EQU     <word ptr [bp+0Ah]>     ; byte position in the handle, low word
put_pos_hi      EQU     <word ptr [bp+0Ch]>     ; byte position in the handle, high word
put_count       EQU     <word ptr [bp+0Eh]>     ; bytes to copy
put_handle      EQU     <word ptr [bp+10h]>     ; EMS handle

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
; position, at [bp+0Ah] (low word) and [bp+0Ch] (high word): the byte position in the handle.
; count, at [bp+0Eh]: the number of bytes. handle, at [bp+10h]: the EMS handle.
;
; Returns nothing; the mapping status is ignored, and the four pages stay mapped. Changes AX,
; BX, CX, DX, the flags and the word at L0949A; SI, DI, ES and DS are restored. Reserves a word
; at [bp-2] that it never uses. Copies upwards: the direction flag must be clear.
_EMM_Write PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di

        ; A source segment of 0 means DS
        cmp     put_src_seg, 0
        jne     L09670
        mov     ax, ds
        mov     put_src_seg, ax

        ; Split the position: first logical page = position / 16K into L0949A,
        ; DI = position mod 16K, the offset in that page
L09670:
        mov     ax, put_pos_lo
        mov     dx, put_pos_hi
        shl     ax, 1
        rcl     dx, 1
        shl     ax, 1
        rcl     dx, 1
        mov     bx, dx
        mov     word ptr cs:L0949A, bx
        shr     ax, 1
        shr     ax, 1
        mov     di, ax

        ; EMS: map the first page into physical page 0
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     dx, put_handle
        int     INT_EMS

        ; EMS: map the next page into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, word ptr cs:L0949A
        inc     bx
        mov     dx, put_handle
        int     INT_EMS

        ; EMS: map the page after into physical page 2
        mov     ax, EMS_MAP_PAGE SHL 8 OR 2
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        mov     dx, put_handle
        int     INT_EMS

        ; EMS: map the fourth page into physical page 3
        mov     ax, EMS_MAP_PAGE SHL 8 OR 3
        mov     bx, word ptr cs:L0949A
        inc     bx
        inc     bx
        inc     bx
        mov     dx, put_handle
        int     INT_EMS

        ; Copy count bytes from the source (DS:SI) to the page frame (ES:DI); emm_page_frame is read
        ; before DS changes
        mov     ax, word ptr _emm_page_frame
        mov     es, ax
        mov     cx, put_count
        mov     si, put_src_off
        mov     ax, put_src_seg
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
; Returns the segment in AX. Changes nothing else; DS is restored.
_EMM_Get_Page_Frame PROC FAR
        push    ds
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _emm_page_frame
        pop     ds
        ret
_EMM_Get_Page_Frame ENDP

; Stack slots of EMM_Map_Four_Pages, after its push bp; mov bp, sp
map_handle      EQU     <word ptr [bp+6]>       ; EMS handle
map_first       EQU     <word ptr [bp+8]>       ; first logical page to map

; void far EMM_Map_Four_Pages(int handle, int first)
;
; Maps four logical pages of an EMS handle, first to first + 3, into the four physical pages of
; the page frame, with one call each: 64K of the handle at emm_page_frame:0, for the loaders that read a
; file into the frame page by page.
;
; handle, at [bp+6]: the EMS handle. first, at [bp+8]: the first logical page.
;
; Returns nothing; the status is ignored. Changes AX, BX, DX and the flags.
_EMM_Map_Four_Pages PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds

        ; EMS: map page first into physical page 0
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     dx, map_handle
        mov     bx, map_first
        int     INT_EMS

        ; EMS: map page first + 1 into physical page 1
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        mov     bx, map_first
        inc     bx
        mov     dx, map_handle
        int     INT_EMS

        ; EMS: map page first + 2 into physical page 2
        mov     ax, EMS_MAP_PAGE SHL 8 OR 2
        mov     bx, map_first
        inc     bx
        inc     bx
        mov     dx, map_handle
        int     INT_EMS

        ; EMS: map page first + 3 into physical page 3
        mov     ax, EMS_MAP_PAGE SHL 8 OR 3
        mov     bx, map_first
        inc     bx
        inc     bx
        inc     bx
        mov     dx, map_handle
        int     INT_EMS

        pop     ds
        pop     es
        pop     bp
        ret
_EMM_Map_Four_Pages ENDP

; Stack slots of EMM_Map_Four_Pages_Multiple, after its push bp; mov bp, sp
mapm_first      EQU     <word ptr [bp+6]>       ; first logical page to map
mapm_handle     EQU     <word ptr [bp+8]>       ; EMS handle

; void far EMM_Map_Four_Pages_Multiple(int first, int handle)
;
; Maps logical pages first to first + 3 of an EMS handle into physical pages 0 to 3 in one EMS
; 4.0 call, through emm_page_map: four (logical, physical) word pairs whose physical pages stay 0 to
; 3. Its arguments come in the reverse order of EMM_Map_Four_Pages's. The assembly drawing code (S12A60,
; S16970, S16F90) calls it, so it loads DS with DGROUP itself and saves every register it uses.
;
; first, at [bp+6]: the first logical page. handle, at [bp+8]: the EMS handle.
;
; Returns nothing; the status is ignored. Changes only the flags.
_EMM_Map_Four_Pages_Multiple PROC FAR
        push    bp
        mov     bp, sp
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    ds
        mov     bx, mapm_first
        mov     dx, mapm_handle
        mov     ax, DGROUP
        mov     ds, ax

        ; Write first .. first + 3 into the logical page words of emm_page_map's four pairs
        mov     word ptr _emm_page_map, bx
        inc     bx
        mov     word ptr _emm_page_map+4, bx
        inc     bx
        mov     word ptr _emm_page_map+8, bx
        inc     bx
        mov     word ptr _emm_page_map+12, bx
        inc     bx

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

S09490_TEXT ENDS
        END
