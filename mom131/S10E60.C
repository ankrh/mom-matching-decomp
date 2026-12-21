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
int g_7876 = 0;
int far FUN_10E66(void)
{
    if (g_7876 == 1) return 0;
    FUN_07552();
}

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
    FUN_12778();
    FUN_1852C();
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
    length = 0xfd20L; fwrite(&length, 4, 1, file);
    word = 0xf1fa; fwrite(&word, 2, 1, file);
    word = 2; fwrite(&word, 2, 1, file);
    length = 0; fwrite(&length, 4, 1, file);
    fwrite(&length, 4, 1, file);
    length = 0x30aL; fwrite(&length, 4, 1, file);
    word = 11; fwrite(&word, 2, 1, file);
    word = 1; fwrite(&word, 2, 1, file);
    word = 0; fwrite(&word, 2, 1, file);
    for (i = 0; i < 4; i++) {
        FUN_1127E(i, (int)buffer);
        fwrite(buffer, 0xc0, 1, file);
    }
    length = 0xfa06L; fwrite(&length, 4, 1, file);
    word = 16; fwrite(&word, 2, 1, file);
    for (i = 0; i < 200; i++) {
        FUN_112A7(i, (int)buffer);
        fwrite(buffer, 320, 1, file);
    }
    length = 16; fwrite(&length, 4, 1, file);
    word = 0xf1fa; fwrite(&word, 2, 1, file);
    length = 0;
    word = 0; fwrite(&word, 2, 1, file);
    fwrite(&length, 4, 1, file);
    fwrite(&length, 4, 1, file);
    fclose(file);
    FUN_18544();
    FUN_1278A();
}

void far FUN_1127E(int block, int buffer)
{
    int first;

    first = block << 6;
    /* Assembly: ES saved around a far access, here a BIOS int 10h call (ASSEMBLY.md). */
    asm push es
    asm mov ah, 0x10
    asm mov al, 0x17
    asm mov bx, first
    asm mov cx, 0x40
    asm mov dx, ds
    asm mov es, dx
    asm mov dx, buffer
    asm int 0x10
    asm pop es
}

void far FUN_112A7(int row, int buffer)
{
    /* Assembly: DS switched, ES saved around a far access, register work in drawing code (ASSEMBLY.md). */
    asm push si
    asm push di
    asm push ds
    asm push es
    asm mov di, buffer
    asm mov ax, row
    asm mov dx, 0x50
    asm mul dx
    asm mov si, ax
    asm mov ax, ds
    asm mov es, ax
    asm mov ax, g_76EC
    asm mov ds, ax
    asm mov cx, 0x50
copy_planes:
    asm mov al, 4
    asm mov dx, 0x3ce
    asm out dx, al
    asm inc dx
    asm mov al, 0
    asm out dx, al
    asm movsb
    asm dec si
    asm mov al, 4
    asm mov dx, 0x3ce
    asm out dx, al
    asm inc dx
    asm mov al, 1
    asm out dx, al
    asm movsb
    asm dec si
    asm mov al, 4
    asm mov dx, 0x3ce
    asm out dx, al
    asm inc dx
    asm mov al, 2
    asm out dx, al
    asm movsb
    asm dec si
    asm mov al, 4
    asm mov dx, 0x3ce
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

void far FUN_11302(void)
{
    g_7876 = 1;
}

int far FUN_1130D(void)
{
    return g_7876;
}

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

void far FUN_11371(int p1, int p2, int p3, int p4, int p5)
{
    int width, height, start;

    width = p4 - p2 + 1;
    height = p5 - p3 + 1;
    start = p3 * 80 + p2 / 4;
    /* Assembly: DS switched, ES saved around a far access, string moves (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    asm mov ax, p1
    asm mov es, ax
    asm mov bx, width
    asm mov si, start
    asm mov ax, p2
    asm and al, 3
    asm mov ah, al
    asm mov di, height
    asm mov dx, g_76EC
    asm mov ds, dx
    asm mov dx, di
    asm mov di, 0
copy_column:
    asm push si
    asm push dx
    asm mov al, 4
    asm mov dx, 0x3ce
    asm out dx, al
    asm inc dx
    asm mov al, ah
    asm out dx, al
    asm pop dx
    asm mov cx, dx
copy_row:
    asm lodsb
    asm stosb
    asm add si, 0x4f
    asm loop copy_row
    asm pop si
    asm inc ah
    asm cmp ah, 4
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

