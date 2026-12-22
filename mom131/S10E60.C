/*
 * FUN_10E66: invokes the memory report unless debug_disabled is 1.
 * FUN_10E7B: saves the VGA screen and palette as a numbered FLI file.
 * Read_Palette_Quarter: reads a quarter of the VGA palette, 64 colours, through the BIOS.
 * Read_Screen_Row: reads one row of the screen's pixels out of the four planes.
 * Disable_Debug: turns debug mode (debug keys, debug output, fixed random seed) off.
 * Is_Debug_Disabled: returns 1 while debug mode is off.
 * FUN_11317: computes absolute inclusive dimensions, sets them up, and passes the rectangle on.
 * Read_Screen_Rectangle: reads a rectangle of the screen's pixels, column by column, into a picture's pixels.
 */
#include "MOM.H"

#include "HARDWARE.H"

int debug_disabled = 0;    /* 1: debug keys and debug output off */

/*
 * FUN_10E66: game logic. Shows the memory report (FUN_07552) unless the debug keys are
 * disabled (debug_disabled == 1), when it returns 0.
 */
int far FUN_10E66(void)
{
    if (debug_disabled == 1) return 0;
    FUN_07552();
}

/*
 * FUN_10E7B: screen capture. Writes the displayed screen and the VGA palette to the first free
 * file of SCRDMP00.FLI, SCRDMP01.FLI, ...: an Autodesk FLI animation of one 320x200 frame
 * (a FLI_COLOR chunk of 256 colours and a FLI_COPY chunk of the raw pixels) and the ring frame
 * that loops back to it. Does nothing, and returns 0, while the debug keys are disabled
 * (debug_disabled == 1).
 * No arguments. Returns nothing useful otherwise. Changes AX, BX, CX, DX, ES (C convention).
 * Reads video memory through Read_Screen_Row and the DAC through Read_Palette_Quarter; writes the file with the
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

    if (debug_disabled == 1) return 0;
    /* Read the page on screen (draw_page_seg) and keep the mouse handler from redrawing the cursor. */
    Set_Draw_To_Shown_Page();
    Hold_Cursor_Drawing();
    /* Find the first SCRDMPnn.FLI that does not exist yet (Find_File: DOS find first). */
    number = 0;
    strcpy(name, "SCRDMP00.FLI");
    while (Find_File(name, buffer)) {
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
        Read_Palette_Quarter(i, (int)buffer);
        fwrite(buffer, 0xc0, 1, file);
    }
    /* FLI_COPY (16) chunk: the 64000 pixels, row by row out of the four planes. */
    length = 0xfa06L; fwrite(&length, 4, 1, file);
    word = 16; fwrite(&word, 2, 1, file);
    for (i = 0; i < 200; i++) {
        Read_Screen_Row(i, (int)buffer);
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
    Resume_Cursor_Drawing();
    Set_Draw_To_Back_Page();
}

/*
 * Read_Palette_Quarter: reads palette colours quarter * 64 to quarter * 64 + 63 (quarter 0-3) from the VGA
 * DAC through the BIOS into buffer, a DS offset, as 192 bytes of red, green, blue (0-63 each).
 */
void far Read_Palette_Quarter(int quarter, int buffer)
{
    int first_color;

    first_color = quarter * 64;
    /* Assembly: ES saved around a far access, here a BIOS int 10h call (ASSEMBLY.md). */
    asm push es
    /* BIOS: read CX DAC entries from entry BX on into ES:DX = DS:buffer. */
    asm mov ah, VIDEO_PALETTE
    asm mov al, VIDEO_READ_DAC_BLOCK
    asm mov bx, first_color
    asm mov cx, 0x40
    asm mov dx, ds
    asm mov es, dx
    asm mov dx, buffer
    asm int INT_VIDEO
    asm pop es
}

/*
 * Read_Screen_Row: reads pixel row (0-199) of the planar (unchained) screen at draw_page_seg into
 * buffer, a DS offset, as 320 bytes left to right. Leaves the VGA read map at plane 3.
 */
void far Read_Screen_Row(int row, int buffer)
{
    /* Assembly: DS switched, ES saved around a far access, register work in drawing code (ASSEMBLY.md). */
    asm push si
    asm push di
    asm push ds
    asm push es
    /* Destination ES:DI = DS:buffer; source DS:SI = draw_page_seg:row * 80. */
    asm mov di, buffer
    asm mov ax, row
    asm mov dx, VGA_ROW_BYTES
    asm mul dx
    asm mov si, ax
    asm mov ax, ds
    asm mov es, ax
    asm mov ax, draw_page_seg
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
 * Disable_Debug: turns debug mode off, as the game does at startup: no debug keys (memory report,
 * screen capture), no debug output, no fixed random seed.
 */
void far Disable_Debug(void)
{
    debug_disabled = 1;
}

/*
 * Is_Debug_Disabled: returns 1 while debug mode is off (Disable_Debug), else 0.
 */
int far Is_Debug_Disabled(void)
{
    return debug_disabled;
}

/*
 * FUN_11317: game logic. Grabs the rectangle (p1, p2)-(p3, p4) of the back page into a picture
 * at segment p5: draws to the back page (Set_Draw_To_Back_Page), writes the picture's header for the
 * rectangle's width and height (FUN_13176), and copies the pixels into the paragraph after the
 * header (Read_Screen_Rectangle).
 */
void far FUN_11317(int p1, int p2, int p3, int p4, int p5)
{
    register int width, height;

    Set_Draw_To_Back_Page();
    width = p3 - p1 + 1;
    height = p4 - p2 + 1;
    if (width < 0) width = -width;
    if (height < 0) height = -height;
    FUN_13176(width, height, p5);
    Read_Screen_Rectangle(p5 + 1, p1, p2, p3, p4);
}

/*
 * Read_Screen_Rectangle: copies the rectangle (left, top)-(right, bottom) of the planar screen at
 * draw_page_seg to dest:0 (a segment), column by column, top to bottom: a picture's pixel layout.
 * Needs right >= left and bottom >= top; start is the offset of (left, top) in a plane.
 */
void far Read_Screen_Rectangle(int dest, int left, int top, int right, int bottom)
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
    asm mov dx, draw_page_seg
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

