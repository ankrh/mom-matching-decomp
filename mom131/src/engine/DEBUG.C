#include "GLOBALS.H"

#include "HARDWARE.H"

int debug_disabled = 0;    /* 1: debug keys and debug output off; ITEMMAKE.EXE leaves it 0 */

/*
 * Debug_Quit_With_Memory_Report: debug key (0x91 at the input loops): leaves the game with the memory report
 * (Quit_With_Memory_Report). Does nothing, and returns 0, with debug off.
 */
int far Debug_Quit_With_Memory_Report(void)
{
    if (debug_disabled == 1) return 0;
    Quit_With_Memory_Report();
    /* No return value here: Quit_With_Memory_Report does not return, and the bytes have none. */
}

/*
 * Save_Screen_Dump: debug key (0x92 at the input loops): saves the shown screen and its palette as a
 * one-frame FLI animation in the first free SCRDMP00.FLI, SCRDMP01.FLI, ... Does nothing, and returns
 * 0, with debug off; returns no value otherwise (the callers use none).
 */
int far Save_Screen_Dump(void)
{
    long dword;
    int word;
    unsigned dump_number;
    char buffer[350];
    char file_name[16];
    char digits[16];
    register int file;    /* a FILE *, as GLOBALS.H declares fopen */
    register unsigned i;

    if (debug_disabled == 1) return 0;
    /* Read the page on screen (draw_page_seg) and keep the mouse handler from redrawing the cursor. */
    Set_Draw_To_Shown_Page();
    Hold_Cursor_Drawing();
    /* Find the first SCRDMPnn.FLI that does not exist yet (Find_File: DOS find first). */
    /* BUG: once SCRDMP00.FLI to SCRDMP99.FLI exist, each of the next nine screen dumps first tries
       tens of thousands of names and is saved as SCRDMP-3.FLI, -2, -1, -9, -8 ... -4, and the one
       after hangs the program (ITEMMAKE.EXE, which leaves debug on). From dump_number 100 on the
       name is too long, and DOS cuts it to eight characters (SCRDMP100.FLI is found as
       SCRDMP10.FLI), so every name is found until dump_number reaches 32768, which itoa writes as
       -32768 (SCRDMP-3.FLI); once those nine exist too, the search never ends. */
    dump_number = 0;
    strcpy(file_name, "SCRDMP00.FLI");
    while (Find_File(file_name, buffer)) {
        dump_number++;
        if (dump_number < 10) {
            strcpy(buffer, "0");
            itoa(dump_number, digits, 10);
            strcat(buffer, digits);
        } else {
            itoa(dump_number, buffer, 10);
        }
        strcpy(file_name, "SCRDMP");
        strcat(file_name, buffer);
        strcat(file_name, ".FLI");
    }
    file = fopen(file_name, "wb");
    /* FLI file header, 128 bytes: file size, magic AF11h, 1 frame, 320x200, 8 bits per pixel,
       no flags, 5 ticks per frame, then 110 reserved bytes. */
    dword = 0xfdb0L;
    fwrite(&dword, 4, 1, file);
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
    dword = 0xfd20L; fwrite(&dword, 4, 1, file);
    word = 0xf1fa; fwrite(&word, 2, 1, file);
    word = 2; fwrite(&word, 2, 1, file);
    dword = 0; fwrite(&dword, 4, 1, file);
    fwrite(&dword, 4, 1, file);
    /* FLI_COLOR (11) chunk: one packet, skip 0, count 0 (= all 256), then the DAC's 768 bytes
       of 0-63 levels, read 64 entries (192 bytes) at a time. */
    dword = 0x30aL; fwrite(&dword, 4, 1, file);
    word = 11; fwrite(&word, 2, 1, file);
    word = 1; fwrite(&word, 2, 1, file);
    word = 0; fwrite(&word, 2, 1, file);
    for (i = 0; i < 4; i++) {
        Read_Palette_Quarter(i, buffer);
        fwrite(buffer, 0xc0, 1, file);
    }
    /* FLI_COPY (16) chunk: the 64000 pixels, row by row out of the four planes. */
    dword = 0xfa06L; fwrite(&dword, 4, 1, file);
    word = 16; fwrite(&word, 2, 1, file);
    for (i = 0; i < 200; i++) {
        Read_Screen_Row(i, buffer);
        fwrite(buffer, 320, 1, file);
    }
    /* Ring frame: a 16-byte frame header with no chunks. */
    dword = 16; fwrite(&dword, 4, 1, file);
    word = 0xf1fa; fwrite(&word, 2, 1, file);
    dword = 0;
    word = 0; fwrite(&word, 2, 1, file);
    fwrite(&dword, 4, 1, file);
    fwrite(&dword, 4, 1, file);
    fclose(file);
    /* Let the mouse handler redraw again, and draw to the back page again. */
    Resume_Cursor_Drawing();
    Set_Draw_To_Back_Page();
}

/*
 * Read_Palette_Quarter: reads palette colours quarter * 64 to quarter * 64 + 63 (quarter 0-3) from the VGA
 * DAC through the BIOS into buffer, a DS offset, as 192 bytes of red, green, blue (0-63 each).
 */
void far Read_Palette_Quarter(int quarter, char *buffer)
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
void far Read_Screen_Row(int row, char *buffer)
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
 * Disable_Debug: turns debug mode off, as WIZARDS.EXE and MAGIC.EXE do at startup: no debug keys
 * (memory report, screen dump, control outlines), no debug output, no fixed random seed.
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
 * Copy_Screen_Rectangle_To_Bitmap: copies the rectangle (left, top)-(right, bottom) of the back page into
 * a new bitmap at segment bitmap, its pixels in the paragraph after the bitmap's header. Plane
 * Shift's animation and the warped nodes take a map square off the screen with it.
 */
void far Copy_Screen_Rectangle_To_Bitmap(int left, int top, int right, int bottom, unsigned bitmap)
{
    register int width, height;

    Set_Draw_To_Back_Page();
    width = right - left + 1;
    height = bottom - top + 1;
    /* LATENT BUG: a rectangle given right to left or bottom to top would get a bitmap 2 pixels
       too small that way, and the copy would write over memory far past it. width and height are
       made positive after the + 1, and Read_Screen_Rectangle is passed the corners unswapped,
       taking its negative counts as some 65,000 columns or rows; both callers (the warped nodes
       in MAPDRAW.C, Plane Shift in SUMMONS.C) give the top left corner first. */
    if (width < 0) width = -width;
    if (height < 0) height = -height;
    Create_Blank_Bitmap(width, height, bitmap);
    Read_Screen_Rectangle(bitmap + 1, left, top, right, bottom);
}

/*
 * Read_Screen_Rectangle: copies the rectangle (left, top)-(right, bottom) of the planar screen at
 * draw_page_seg to dest:0 (a segment), column by column, top to bottom: a picture's pixel layout.
 * Needs right >= left and bottom >= top; start is the offset of (left, top) in a plane.
 */
void far Read_Screen_Rectangle(unsigned dest, int left, int top, int right, int bottom)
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

