; The hardware's and DOS's numbers that the assembly uses: I/O ports, interrupts and their
; function numbers, and the video memory's segment. Each has one name here, which every file that
; needs it includes (INCLUDE HARDWARE.INC). C files take those their inline assembly uses from
; HARDWARE.H, under the same names.

; BIOS keyboard functions (INT_KEYBOARD, number in AH)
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
TEXT_SEGMENT    EQU 0B800h      ; colour text mode's screen: per cell a character byte, then its
                                ; attribute (background colour * 16 + foreground colour); 160 bytes
                                ; (10 paragraphs) per row of 80 cells
VGA_SEGMENT     EQU 0A000h      ; the VGA's graphics memory
VGA_PLANES      EQU 4           ; planes of unchained 256-colour mode: pixel x is in plane x mod 4
VGA_ROW_BYTES   EQU 80          ; bytes per screen row in each plane, 320 pixels unchained
VGA_ROW_PARAS   EQU VGA_ROW_BYTES / 16 ; paragraphs per screen row (5): row y starts at segment
                                ; page + y * VGA_ROW_PARAS
VGA_SCREEN_ROWS EQU 200         ; pixel rows of the 320x200 screen
VGA_SCREEN_COLUMNS EQU 320      ; pixel columns of the 320x200 screen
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
KEYBOARD_READ_EXT EQU 10h       ; KEYBOARD_READ for the enhanced (101-key) keyboard: also F11, F12
KEYBOARD_PEEK_EXT EQU 11h       ; enhanced keyboard: is a keystroke waiting? ZF clear and AX = the
KEY_GREY_ASCII  EQU 0E0h        ; AL of the grey cursor keys, apart from the keypad's
KEY_ESC         EQU 011Bh       ; Esc
KEY_BACKSPACE   EQU 0E08h       ; Backspace
KEY_TAB         EQU 0F09h       ; Tab
KEY_ENTER       EQU 1C0Dh       ; Enter
KEY_KEYPAD_ENTER EQU 0E00Dh     ; the keypad's Enter
KEY_SHIFT_8     EQU 092Ah       ; '*' on the main keyboard's 8 key
KEY_CTRL_S      EQU 1F13h       ; Ctrl+S
KEY_F1          EQU 3B00h       ; F1; F2 to F10 follow, scan codes 3Ch to 44h
KEY_F2          EQU 3C00h
KEY_F3          EQU 3D00h
KEY_F4          EQU 3E00h
KEY_F5          EQU 3F00h
KEY_F6          EQU 4000h
KEY_F7          EQU 4100h
KEY_F8          EQU 4200h
KEY_F9          EQU 4300h
KEY_F10         EQU 4400h
KEY_F11         EQU 8500h       ; F11 (enhanced keyboard)
KEY_F12         EQU 8600h       ; F12 (enhanced keyboard)
KEY_GREY_HOME   EQU 47E0h       ; the grey keys between the main keys and the keypad
KEY_GREY_UP     EQU 48E0h
KEY_GREY_PGUP   EQU 49E0h
KEY_GREY_LEFT   EQU 4BE0h
KEY_GREY_RIGHT  EQU 4DE0h
KEY_GREY_END    EQU 4FE0h
KEY_GREY_DOWN   EQU 50E0h
KEY_GREY_PGDN   EQU 51E0h
KEY_GREY_INS    EQU 52E0h
KEY_GREY_DEL    EQU 53E0h
KEY_CTRL_LEFT   EQU 7300h       ; Ctrl with a keypad cursor key (Num Lock off)
KEY_CTRL_RIGHT  EQU 7400h
KEY_CTRL_END    EQU 7500h
KEY_CTRL_PGDN   EQU 7600h
KEY_CTRL_HOME   EQU 7700h
KEY_CTRL_PGUP   EQU 8400h
KEY_CTRL_UP     EQU 8D00h
KEY_CTRL_DOWN   EQU 9100h
KEY_CTRL_GREY_LEFT EQU 73E0h    ; Ctrl with a grey arrow key
KEY_CTRL_GREY_RIGHT EQU 74E0h
KEY_CTRL_GREY_UP EQU 8DE0h
KEY_CTRL_GREY_DOWN EQU 91E0h
KEY_ALT_A       EQU 1E00h       ; Alt with a letter: the letter key's scan code, ASCII 0
KEY_ALT_B       EQU 3000h
KEY_ALT_C       EQU 2E00h
KEY_ALT_D       EQU 2000h
KEY_ALT_E       EQU 1200h
KEY_ALT_F       EQU 2100h
KEY_ALT_G       EQU 2200h
KEY_ALT_H       EQU 2300h
KEY_ALT_I       EQU 1700h
KEY_ALT_J       EQU 2400h
KEY_ALT_K       EQU 2500h
KEY_ALT_L       EQU 2600h
KEY_ALT_M       EQU 3200h
KEY_ALT_N       EQU 3100h
KEY_ALT_O       EQU 1800h
KEY_ALT_P       EQU 1900h
KEY_ALT_Q       EQU 1000h
KEY_ALT_R       EQU 1300h
KEY_ALT_S       EQU 1F00h
KEY_ALT_T       EQU 1400h
KEY_ALT_U       EQU 1600h
KEY_ALT_V       EQU 2F00h
KEY_ALT_W       EQU 1100h
KEY_ALT_X       EQU 2D00h
KEY_ALT_Y       EQU 1500h
KEY_ALT_Z       EQU 2C00h
SCAN_HOME       EQU 47h         ; 7, Home
SCAN_UP         EQU 48h         ; 8, Up
SCAN_PGUP       EQU 49h         ; 9, PgUp
SCAN_KEYPAD_MINUS EQU 4Ah       ; -
SCAN_LEFT       EQU 4Bh         ; 4, Left
SCAN_KEYPAD_5   EQU 4Ch         ; 5
SCAN_RIGHT      EQU 4Dh         ; 6, Right
SCAN_KEYPAD_PLUS EQU 4Eh        ; +
SCAN_END        EQU 4Fh         ; 1, End
SCAN_DOWN       EQU 50h         ; 2, Down
SCAN_PGDN       EQU 51h         ; 3, PgDn
MOUSE_RESET     EQU 00h         ; reset the driver: AX = FFFFh if one is installed, else 0
MOUSE_GET_STATE EQU 03h         ; BX = buttons down (MOUSE_BUTTON_*), CX = x, DX = y
MOUSE_SET_POSITION EQU 04h      ; move the pointer to x CX, y DX
MOUSE_SET_X_RANGE EQU 07h       ; keep the pointer's x within CX to DX
MOUSE_SET_Y_RANGE EQU 08h       ; keep the pointer's y within CX to DX
MOUSE_SET_HANDLER EQU 0Ch       ; have the driver far call ES:DX on the events of mask CX
MOUSE_SWAP_HANDLER EQU 14h      ; MOUSE_SET_HANDLER, returning the old handler in ES:DX, its mask in CX
MOUSE_SOFT_RESET EQU 21h        ; reset the driver's state, its handler too, but not the hardware
MOUSE_BUTTON_LEFT EQU 01h       ; buttons (BX): left button down
MOUSE_BUTTON_RIGHT EQU 02h      ; buttons (BX): right button down
MOUSE_EV_MOVE   EQU 01h         ; handler event mask: the pointer moved
MOUSE_EV_LEFT_DOWN EQU 02h      ; handler event mask: left button pressed
MOUSE_EV_RIGHT_DOWN EQU 08h     ; handler event mask: right button pressed
MOUSE_EV_MIDDLE_DOWN EQU 20h    ; handler event mask: middle button pressed
MOUSE_X_SCALE   EQU 2           ; in the 320-pixel modes the driver counts x in half pixels, 0-639
