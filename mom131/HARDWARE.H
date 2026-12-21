/* The numbers of HARDWARE.INC that inline assembly in C uses, under the same names and values:
   Borland C++'s inline assembler cannot read a TASM include, so C files take them from here. */

#define VIDEO_SET_DAC_REG       0x10    /* set DAC entry BX to red DH, green CH, blue CL */
#define VIDEO_READ_DAC_BLOCK    0x17    /* read CX DAC entries from BX on into ES:DX */
#define LOW_MEM_SEGMENT         0x0000  /* segment of the interrupt vectors and BIOS data area */
#define BIOS_TICKS_LO           0x046C  /* timer ticks since midnight, low word, 18.2/s */
#define BIOS_TICKS_HI           0x046E  /* timer ticks since midnight, high word */
#define INT_VIDEO               0x10    /* BIOS video services */
#define INT_KEYBOARD            0x16    /* BIOS keyboard services */
#define INT_EMS                 0x67    /* expanded memory manager (LIM EMS) */
#define VIDEO_TELETYPE          0x0E    /* write character AL as a teletype on page BH */
#define VIDEO_PALETTE           0x10    /* palette and DAC services: subfunction in AL */
#define ASCII_BEL               0x07    /* bell: VIDEO_TELETYPE beeps for it */
#define VGA_PLANES              4       /* planes of unchained 256-colour mode */
#define VGA_ROW_BYTES           80      /* bytes per screen row in each plane */
#define VGA_SCREEN_ROWS         200     /* pixel rows of the 320x200 screen */
#define DAC_BYTES               0x300   /* the whole palette: 256 entries of red, green, blue */
#define GC_INDEX                0x3CE   /* graphics controller: register index (data at +1) */
#define GC_READ_MAP             0x04    /* graphics controller: the plane CPU reads come from */
#define EMS_MAP_PAGE            0x44    /* map logical page BX of handle DX into physical page AL */
#define KEYBOARD_READ           0x00    /* wait for a keystroke: AH = scan code, AL = ASCII */
#define INT_DOS                 0x21    /* DOS services */
#define DOS_CLOSE_FILE          0x3E    /* close file handle BX; CF on error */
#define TEXT_SEGMENT            0xB800  /* colour text mode's screen: character, attribute per cell */
