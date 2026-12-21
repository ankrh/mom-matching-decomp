; The hardware's and DOS's numbers that the assembly uses: I/O ports, interrupts and their
; function numbers, and the video memory's segment. Each has one name here, which every file that
; needs it includes (INCLUDE HARDWARE.INC).

; Interrupts
INT_VIDEO       EQU 10h         ; BIOS video services
INT_KEYBOARD    EQU 16h         ; BIOS keyboard services
INT_DOS         EQU 21h         ; DOS services
INT_MOUSE       EQU 33h         ; mouse driver
INT_EMS         EQU 67h         ; expanded memory manager (LIM EMS)

; Video memory
VGA_SEGMENT     EQU 0A000h      ; the VGA's graphics memory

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
