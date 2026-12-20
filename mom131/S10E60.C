/*
 * FUN_1127E: reads 64 VGA DAC registers (block * 64 onward) into a DS buffer via BIOS int 10h AX=1017h.
 * FUN_112A7: copies a VGA scanline's four planes into an interleaved DS buffer.
 */
#include "MOM.H"
void far FUN_10E66(void)
{
    __emit__(PAD16);
}

void far FUN_10E7B(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_1127E(int block, int buffer)
{
    int first;

    first = block << 6;
    /* Assembly: BIOS int 10h that saves ES, which compiled code never does, and loads ES via DX. */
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
    /* DS switched; ES saved around a far access; string and register work in drawing code. */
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
    __emit__(0, 0, 0, 0, 0, 0);
}

int far FUN_1130D(void)
{
    __emit__(0, 0, 0, 0, 0);
}

void far FUN_11317(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_11371(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

