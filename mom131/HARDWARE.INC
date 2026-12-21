; The hardware's and DOS's numbers that the assembly uses: I/O ports, interrupts and their
; function numbers, and the video memory's segment. Each has one name here, which every file that
; needs it includes (INCLUDE HARDWARE.INC).

; DOS IOCTL subfunctions (INT_DOS, AH = DOS_IOCTL, number in AL)
DOS_IOCTL_GET_INFO EQU 00h      ; get device information of handle BX: DX
DOS_IOCTL_OUT_STATUS EQU 07h    ; get output status of handle BX: AL = FFh ready, 0 not ready
DOS_DEVINFO_DEVICE EQU 80h      ; device information: the handle is a device, not a disk file
; BIOS palette subfunctions (INT_VIDEO, AH = VIDEO_PALETTE, number in AL)
VIDEO_SET_DAC_REG EQU 10h       ; set DAC entry BX to red DH, green CH, blue CL (0-63 each)
VIDEO_READ_DAC_BLOCK EQU 17h    ; read CX DAC entries from entry BX on into ES:DX, 3 bytes
; Low memory: interrupt vectors and the BIOS data area
LOW_MEM_SEGMENT EQU 0000h       ; segment of the interrupt vectors and the BIOS data area
BIOS_TICKS_LO   EQU 046Ch       ; (LOW_MEM_SEGMENT) timer ticks since midnight, low word, 18.2/s
BIOS_TICKS_HI   EQU 046Eh       ; (LOW_MEM_SEGMENT) timer ticks since midnight, high word
; Interrupts
INT_VIDEO       EQU 10h         ; BIOS video services
INT_KEYBOARD    EQU 16h         ; BIOS keyboard services
INT_DOS         EQU 21h         ; DOS services
INT_CRITICAL_ERROR EQU 24h      ; DOS's critical-error handler ("Abort, Retry, Fail?"), which
                                ; DOS calls when a disk operation fails, e.g. drive not ready
INT_MOUSE       EQU 33h         ; mouse driver
INT_EMS         EQU 67h         ; expanded memory manager (LIM EMS)

; BIOS video functions (INT_VIDEO, number in AH)
VIDEO_SET_MODE  EQU 00h         ; set video mode: AL = mode
VIDEO_TELETYPE  EQU 0Eh         ; write character AL as a teletype on page BH (colour BL in graphics
                                ; modes); ASCII_BEL beeps the speaker instead
VIDEO_PALETTE   EQU 10h         ; palette and DAC services: subfunction in AL

; BIOS video modes
VIDEO_MODE_TEXT EQU 03h         ; 80x25 colour text, the DOS prompt's mode
VIDEO_MODE_13H  EQU 13h         ; 320x200, 256 colours, chain-4 (linear)

; DOS functions (INT_DOS, number in AH)
DOS_GET_DTA     EQU 2Fh         ; get disk transfer area: returns ES:BX
DOS_GET_VECTOR  EQU 35h         ; get interrupt AL's vector: returns ES:BX
DOS_GET_FREE_SPACE EQU 36h      ; get free disk space: DL = drive (0 = current); returns
                                ; AX = sectors per cluster (DOS_BAD_DRIVE if none),
                                ; BX = free clusters, CX = bytes per sector
DOS_PRINT_STRING EQU 09h        ; write DS:DX to standard output up to DOS_STRING_END
DOS_SELECT_DRIVE EQU 0Eh        ; make drive DL (0 = A) current; AL = number of drive letters
DOS_GET_DRIVE   EQU 19h         ; get current drive: AL = drive (0 = A)
DOS_SET_VECTOR  EQU 25h         ; set interrupt AL's vector to DS:DX
DOS_OPEN_FILE   EQU 3Dh         ; open file DS:DX, AL = access mode; AX = handle, CF on error
DOS_CLOSE_FILE  EQU 3Eh         ; close file handle BX; CF on error
DOS_READ_FILE   EQU 3Fh         ; read CX bytes from handle BX to DS:DX; AX = bytes read, CF on error
DOS_DELETE_FILE EQU 41h         ; delete file DS:DX; CF and AX = error code on failure
DOS_SEEK_FILE   EQU 42h         ; move handle BX's position to CX:DX from origin AL;
DOS_IOCTL       EQU 44h         ; device control of handle BX: subfunction in AL; CF on error
DOS_ALLOCATE    EQU 48h         ; allocate BX paragraphs; on failure BX = largest free block
DOS_FREE        EQU 49h         ; free the block at segment ES; CF and AX = error on failure
DOS_EXIT        EQU 4Ch         ; end the program with return code AL

; DOS text
DOS_STRING_END  EQU '$'         ; ends the string DOS_PRINT_STRING writes
ASCII_CR        EQU 0Dh         ; carriage return
ASCII_LF        EQU 0Ah         ; line feed
ASCII_BEL       EQU 07h         ; bell: VIDEO_TELETYPE sounds a beep for it
DOS_DRIVE_A     EQU 'A'         ; letter of drive 0 (0 = A numbering); drive n is DOS_DRIVE_A + n
DOS_DRIVE_SEP   EQU ':'         ; follows the drive letter in a path
DOS_PATH_SEP    EQU '\'         ; separates directories in a path

; Video memory
VGA_SEGMENT     EQU 0A000h      ; the VGA's graphics memory
VGA_PLANES      EQU 4           ; planes of unchained 256-colour mode: pixel x is in plane x mod 4
VGA_ROW_BYTES   EQU 80          ; bytes per screen row in each plane, 320 pixels unchained
VGA_ROW_PARAS   EQU VGA_ROW_BYTES / 16 ; paragraphs per screen row (5): row y starts at segment
                                ; page + y * VGA_ROW_PARAS
VGA_SCREEN_ROWS EQU 200         ; pixel rows of the 320x200 screen
VGA_PAGE_BYTES  EQU VGA_ROW_BYTES * 200 ; bytes of a 320x200 screen in each plane (16000)
VGA_PAGE_PARAS  EQU 0400h       ; paragraphs (16 KB) per screen page in each plane: page n starts
                                ; at VGA_SEGMENT + n * VGA_PAGE_PARAS, at CRTC address n * 4000h
DAC_BYTES       EQU 300h        ; the whole palette: 256 DAC entries of red, green, blue
DAC_ENTRIES     EQU 100h        ; entries (colours) of the DAC

; VGA ports
SC_INDEX        EQU 3C4h        ; sequencer: register index
SC_DATA         EQU 3C5h        ; sequencer: data
DAC_READ_INDEX  EQU 3C7h        ; palette: entry to read
DAC_WRITE_INDEX EQU 3C8h        ; palette: entry to write
DAC_DATA        EQU 3C9h        ; palette: red, green, blue in turn
GC_INDEX        EQU 3CEh        ; graphics controller: register index
GC_DATA         EQU 3CFh        ; graphics controller: data
CRTC_INDEX      EQU 3D4h        ; CRT controller: register index
CRTC_DATA       EQU 3D5h        ; CRT controller: data
INPUT_STATUS_1  EQU 3DAh        ; bit 3: vertical retrace, bit 0: display disabled

; VGA registers (written to the port's *_INDEX, then read or written at its *_DATA)
SC_MAP_MASK     EQU 02h         ; sequencer: planes that CPU writes reach, bit per plane
SC_MEMORY_MODE  EQU 04h         ; sequencer: how CPU addresses map to planes
GC_READ_MAP     EQU 04h         ; graphics controller: the plane (0-3) that CPU reads come from
GC_BIT_MASK     EQU 08h         ; graphics controller: bits written from the CPU (1) or latches (0)
CRTC_START_HIGH EQU 0Ch         ; CRT controller: start address of the displayed screen, high byte
CRTC_UNDERLINE  EQU 14h         ; CRT controller: underline location
CRTC_MODE_CTRL  EQU 17h         ; CRT controller: mode control

; VGA register bits
SC_MM_NO_ODD_EVEN EQU 04h       ; memory mode: odd/even addressing off
SC_MM_CHAIN4    EQU 08h         ; memory mode: chain 4, low address bits pick the plane
CRTC_UL_DWORD   EQU 40h         ; underline location: doubleword addressing for scan-out
CRTC_MC_BYTE    EQU 40h         ; mode control: byte (rather than word) addressing for scan-out
IS1_VRETRACE    EQU 08h         ; input status 1: vertical retrace in progress
SC_MAP_PLANE0   EQU 01h         ; map mask: plane 0
SC_MAP_PLANE1   EQU 02h         ; map mask: plane 1
SC_MAP_PLANE2   EQU 04h         ; map mask: plane 2
SC_MAP_PLANE3   EQU 08h         ; map mask: plane 3
SC_MAP_ALL      EQU 0Fh         ; map mask: all four planes
GC_BM_LATCHES   EQU 00h         ; bit mask: every bit from the latches, so a write stores the four

DOS_FIND_FIRST  EQU 4Eh         ; find first file: DS:DX = pattern, CX = attributes; CF on error
DOS_FIND_NEXT   EQU 4Fh         ; find next file of the last find first; CF on error
DOS_BAD_DRIVE   EQU 0FFFFh      ; get free disk space: AX for an invalid drive
DOS_ATTR_NORMAL EQU 00h         ; find first: attributes for plain files only
DTA_FIND_NAME   EQU 1Eh         ; find first/next: offset in the DTA of the found
DOS_OPEN_READ   EQU 00h         ; open file: access mode read only
DOS_SEEK_START  EQU 00h         ; seek: origin the start of the file
DOS_SEEK_END    EQU 02h         ; seek: origin the end of the file
CRIT_ERR_IGNORE EQU 00h         ; critical-error handler's AL on return: ignore the error (DOS 3.1+
DOS_GET_CUR_DIR EQU 47h         ; current directory of drive DL (0 = current) to DS:SI (64 bytes),
DTA_FIND_TIME   EQU 16h         ; time last written, DOS packed (date follows at 18h)
DTA_FIND_SIZE   EQU 1Ah         ; size in bytes, a dword
EMS_OK          EQU 00h         ; status: success
EMS_GET_FRAME   EQU 41h         ; get the page frame's segment: BX
EMS_GET_FREE_PAGES EQU 42h      ; get page counts: BX = unallocated pages, DX = all pages
EMS_ALLOCATE    EQU 43h         ; allocate BX logical pages: DX = the new handle
EMS_MAP_PAGE    EQU 44h         ; map logical page BX of handle DX into physical page AL
EMS_DEALLOCATE  EQU 45h         ; free handle DX and its pages
EMS_GET_VERSION EQU 46h         ; get the driver's version: AL, BCD, major in the high nibble
EMS_GET_HANDLE_COUNT EQU 4Bh    ; get the number of open handles: BX
EMS_GET_HANDLE_PAGES EQU 4Ch    ; get the number of pages of handle DX: BX
EMS_MAP_MULTIPLE EQU 50h        ; (4.0) map CX (logical, physical) word pairs at DS:SI of handle DX
EMS_HANDLE_NAME EQU 53h         ; (4.0) get or set handle DX's name: subfunction in AL
EMS_MAP_BY_NUMBER EQU 00h       ; map multiple: physical pages given by number, not segment
EMS_NAME_GET    EQU 00h         ; handle name: copy the name to ES:DI
EMS_NAME_SET    EQU 01h         ; handle name: set the name from DS:SI
EMS_NAME_LEN    EQU 8           ; bytes of a handle name, zero-padded, with no terminator
EMS_VERSION_4   EQU 40h         ; version 4.0 in EMS_GET_VERSION's BCD
EMS_FRAME_PAGES EQU 4           ; 16K physical pages in the page frame, numbered 0 to 3
EMS_PAGE_SIZE   EQU 4000h       ; bytes of a logical or physical page (16K)
GC_BM_CPU       EQU 0FFh        ; bit mask: every bit from the CPU, the BIOS default
KEYBOARD_READ   EQU 00h         ; wait for a keystroke and take it from the buffer: AH = scan code,