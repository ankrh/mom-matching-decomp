/*
 * FUN_10E66: invokes the memory report unless g_7876 is 1.
 * FUN_10E7B: saves the VGA screen and palette as a numbered FLI file.
 * FUN_1127E: reads 64 VGA DAC registers (block * 64 onward) into a DS buffer via BIOS int 10h AX=1017h.
 * FUN_112A7: copies a VGA scanline's four planes into an interleaved DS buffer.
 * FUN_11302: sets g_7876 to 1, disabling the memory report and screen capture.
 * FUN_1130D: returns the memory report and screen capture disable flag.
 * FUN_11317: computes absolute inclusive dimensions, sets them up, and passes the rectangle on.
 * FUN_11371: copies a rectangular region from planar video memory into a buffer.
 */
#include "MOM.H"

/*
 * HARDWARE.INC's numbers that this file's inline assembly uses, under the same names. Borland's
 * built-in assembler cannot INCLUDE a TASM file, but the C preprocessor expands these in asm
 * statements; keep them equal to HARDWARE.INC's.
 */
#define INT_VIDEO               0x10    /* BIOS video services */
#define VIDEO_PALETTE           0x10    /* palette and DAC services: subfunction in AL */
#define VIDEO_READ_DAC_BLOCK    0x17    /* read CX DAC entries from BX on into ES:DX */
#define GC_INDEX                0x3CE   /* graphics controller: register index (data at +1) */
#define GC_READ_MAP             0x04    /* graphics controller: the plane CPU reads come from */
#define VGA_PLANES              4       /* planes of unchained 256-colour mode */
#define VGA_ROW_BYTES           80      /* bytes per screen row in each plane */

int g_7876 = 0;

/*
 * FUN_10E66: game logic. Shows the memory report (FUN_07552) unless the debug keys are
 * disabled (g_7876 == 1), when it returns 0.
 */
int far FUN_10E66(void)
{
    if (g_7876 == 1) return 0;
    FUN_07552();
}

/*
 * FUN_10E7B: screen capture. Writes the displayed screen and the VGA palette to the first free
 * file of SCRDMP00.FLI, SCRDMP01.FLI, ...: an Autodesk FLI animation of one 320x200 frame
 * (a FLI_COLOR chunk of 256 colours and a FLI_COPY chunk of the raw pixels) and the ring frame
 * that loops back to it. Does nothing, and returns 0, while the debug keys are disabled
 * (g_7876 == 1).
 * No arguments. Returns nothing useful otherwise. Changes AX, BX, CX, DX, ES (C convention).
 * Reads video memory through FUN_112A7 and the DAC through FUN_1127E; writes the file with the
 * C library's stdio.
 */
int far FUN_10E7B(void)
{
    long length;
    int word;
    unsigned number;
    char buffer[350];
    char name[16];
    char digits[16];
    register int file;
    register unsigned i;

    if (g_7876 == 1) return 0;
    /* Read the page on screen (g_76EC) and keep the mouse handler from redrawing the cursor. */
    FUN_12778();
    FUN_1852C();
    /* Find the first SCRDMPnn.FLI that does not exist yet (FUN_074B0: DOS find first). */
    number = 0;
    strcpy(name, "SCRDMP00.FLI");
    while (FUN_074B0(name, buffer)) {
        number++;
        if (number < 10) {
            strcpy(buffer, "0");
            itoa(number, digits, 10);
            strcat(buffer, digits);
        } else {
            itoa(number, buffer, 10);
        }
        strcpy(name, "SCRDMP");
        strcat(name, buffer);
        strcat(name, ".FLI");
    }
    file = fopen(name, "wb");
    /* FLI file header, 128 bytes: file size, magic AF11h, 1 frame, 320x200, 8 bits per pixel,
       no flags, 5 ticks per frame, then 110 reserved bytes. */
    length = 0xfdb0L;
    fwrite(&length, 4, 1, file);
    word = 0xaf11; fwrite(&word, 2, 1, file);
    word = 1; fwrite(&word, 2, 1, file);
    word = 320; fwrite(&word, 2, 1, file);
    word = 200; fwrite(&word, 2, 1, file);
    word = 8; fwrite(&word, 2, 1, file);
    word = 0; fwrite(&word, 2, 1, file);
    word = 5; fwrite(&word, 2, 1, file);
    word = 0;
    for (i = 0; i < 55; i++) fwrite(&word, 2, 1, file);
    /* Frame header: frame size, magic F1FAh, 2 chunks, 8 reserved bytes. */
    length = 0xfd20L; fwrite(&length, 4, 1, file);
    word = 0xf1fa; fwrite(&word, 2, 1, file);
    word = 2; fwrite(&word, 2, 1, file);
    length = 0; fwrite(&length, 4, 1, file);
    fwrite(&length, 4, 1, file);
    /* FLI_COLOR (11) chunk: one packet, skip 0, count 0 (= all 256), then the DAC's 768 bytes
       of 0-63 levels, read 64 entries (192 bytes) at a time. */
    length = 0x30aL; fwrite(&length, 4, 1, file);
    word = 11; fwrite(&word, 2, 1, file);
    word = 1; fwrite(&word, 2, 1, file);
    word = 0; fwrite(&word, 2, 1, file);
    for (i = 0; i < 4; i++) {
        FUN_1127E(i, (int)buffer);
        fwrite(buffer, 0xc0, 1, file);
    }
    /* FLI_COPY (16) chunk: the 64000 pixels, row by row out of the four planes. */
    length = 0xfa06L; fwrite(&length, 4, 1, file);
    word = 16; fwrite(&word, 2, 1, file);
    for (i = 0; i < 200; i++) {
        FUN_112A7(i, (int)buffer);
        fwrite(buffer, 320, 1, file);
    }
    /* Ring frame: a 16-byte frame header with no chunks. */
    length = 16; fwrite(&length, 4, 1, file);
    word = 0xf1fa; fwrite(&word, 2, 1, file);
    length = 0;
    word = 0; fwrite(&word, 2, 1, file);
    fwrite(&length, 4, 1, file);
    fwrite(&length, 4, 1, file);
    fclose(file);
    /* Let the mouse handler redraw again, and draw to the back page again. */
    FUN_18544();
    FUN_1278A();
}

/*
 * FUN_1127E: reads 64 entries of the VGA palette (DAC), entries block * 64 to block * 64 + 63,
 * through the BIOS, as 192 bytes of red, green, blue (0-63 each) into buffer.
 * Arguments on the stack: block at [bp+6] (0-3), buffer at [bp+8] (near pointer into DS,
 * at least 192 bytes). Local: first, the first entry. Returns nothing. Changes AX, BX, CX, DX;
 * saves ES.
 */
void far FUN_1127E(int block, int buffer)
{
    int first;

    first = block << 6;
    /* Assembly: ES saved around a far access, here a BIOS int 10h call (ASSEMBLY.md). */
    asm push es
    /* BIOS: read CX DAC entries from entry BX on into ES:DX = DS:buffer. */
    asm mov ah, VIDEO_PALETTE
    asm mov al, VIDEO_READ_DAC_BLOCK
    asm mov bx, first
    asm mov cx, 0x40
    asm mov dx, ds
    asm mov es, dx
    asm mov dx, buffer
    asm int INT_VIDEO
    asm pop es
}

/*
 * FUN_112A7: reads one 320-pixel row of the planar (unchained) screen at segment g_76EC into
 * buffer as 320 linear bytes: for each of the row's 80 byte addresses, the bytes at that address
 * in planes 0, 1, 2 and 3, which are four neighbouring pixels.
 * Arguments on the stack: row at [bp+6] (0-199), buffer at [bp+8] (near pointer into DS, at
 * least 320 bytes). Returns nothing. Changes AX, CX, DX and the graphics controller's read map
 * (left at plane 3); saves SI, DI, DS and ES.
 */
void far FUN_112A7(int row, int buffer)
{
    /* Assembly: DS switched, ES saved around a far access, register work in drawing code (ASSEMBLY.md). */
    asm push si
    asm push di
    asm push ds
    asm push es
    /* Destination ES:DI = DS:buffer; source DS:SI = g_76EC:row * 80. */
    asm mov di, buffer
    asm mov ax, row
    asm mov dx, VGA_ROW_BYTES
    asm mul dx
    asm mov si, ax
    asm mov ax, ds
    asm mov es, ax
    asm mov ax, g_76EC
    asm mov ds, ax
    /* One pass per byte address of the row: four pixels, one in each plane. */
    asm mov cx, VGA_ROW_BYTES
copy_planes:
    /* Select plane 0 for reading and copy its pixel; step SI back to the same address. */
    asm mov al, GC_READ_MAP
    asm mov dx, GC_INDEX
    asm out dx, al
    asm inc dx
    asm mov al, 0
    asm out dx, al
    asm movsb
    asm dec si
    /* Plane 1. */
    asm mov al, GC_READ_MAP
    asm mov dx, GC_INDEX
    asm out dx, al
    asm inc dx
    asm mov al, 1
    asm out dx, al
    asm movsb
    asm dec si
    /* Plane 2. */
    asm mov al, GC_READ_MAP
    asm mov dx, GC_INDEX
    asm out dx, al
    asm inc dx
    asm mov al, 2
    asm out dx, al
    asm movsb
    asm dec si
    /* Plane 3, and on to the next address. */
    asm mov al, GC_READ_MAP
    asm mov dx, GC_INDEX
    asm out dx, al
    asm inc dx
    asm mov al, 3
    asm out dx, al
    asm movsb
    asm loop copy_planes
    asm pop es
    asm pop ds
    asm pop di
    asm pop si
}

/*
 * FUN_11302: game logic. Disables the debug keys (memory report, screen capture): g_7876 = 1.
 */
void far FUN_11302(void)
{
    g_7876 = 1;
}

/*
 * FUN_1130D: game logic. Returns g_7876, 1 while the debug keys are disabled.
 */
int far FUN_1130D(void)
{
    return g_7876;
}

/*
 * FUN_11317: game logic. Grabs the rectangle (p1, p2)-(p3, p4) of the back page into a picture
 * at segment p5: draws to the back page (FUN_1278A), writes the picture's header for the
 * rectangle's width and height (FUN_13176), and copies the pixels into the paragraph after the
 * header (FUN_11371).
 */
void far FUN_11317(int p1, int p2, int p3, int p4, int p5)
{
    register int width, height;

    FUN_1278A();
    width = p3 - p1 + 1;
    height = p4 - p2 + 1;
    if (width < 0) width = -width;
    if (height < 0) height = -height;
    FUN_13176(width, height, p5);
    FUN_11371(p5 + 1, p1, p2, p3, p4);
}

/*
 * FUN_11371: copies the rectangle (left, top)-(right, bottom) of the planar (unchained) screen
 * at segment g_76EC to dest:0, column by column: each column's pixels from top to bottom, then
 * the next column to the right (the layout of the game's pictures).
 * Arguments on the stack: dest at [bp+6] (segment), left at [bp+8], top at [bp+10], right at
 * [bp+12], bottom at [bp+14]; right >= left and bottom >= top. Locals: width and height in
 * pixels, start, the offset of (left, top) in a plane. Returns nothing. Changes AX, BX, CX, DX
 * and the graphics controller's read map; saves SI, DI, DS and ES.
 */
void far FUN_11371(int dest, int left, int top, int right, int bottom)
{
    int width, height, start;

    width = right - left + 1;
    height = bottom - top + 1;
    start = top * 80 + left / 4;
    /* Assembly: DS switched, ES saved around a far access, string moves (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* ES = dest, BX = columns to go, SI = start, AH = plane of the left column (left mod 4). */
    asm mov ax, dest
    asm mov es, ax
    asm mov bx, width
    asm mov si, start
    asm mov ax, left
    asm and al, VGA_PLANES - 1
    asm mov ah, al
    /* DX = height; DS = the screen; DI = 0, the start of dest. */
    asm mov di, height
    asm mov dx, g_76EC
    asm mov ds, dx
    asm mov dx, di
    asm mov di, 0
copy_column:
    /* Select the column's plane, AH, for reading. */
    asm push si
    asm push dx
    asm mov al, GC_READ_MAP
    asm mov dx, GC_INDEX
    asm out dx, al
    asm inc dx
    asm mov al, ah
    asm out dx, al
    asm pop dx
    /* Copy the column down the screen, one row (80 bytes) per pixel. */
    asm mov cx, dx
copy_row:
    asm lodsb
    asm stosb
    asm add si, VGA_ROW_BYTES - 1
    asm loop copy_row
    /* Next column: the next plane at the same address, or after plane 3 plane 0 one byte on. */
    asm pop si
    asm inc ah
    asm cmp ah, VGA_PLANES
    asm js next_column
    asm mov ah, 0
    asm inc si
next_column:
    asm dec bx
    asm jne copy_column
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

