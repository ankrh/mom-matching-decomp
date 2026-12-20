/*
 * FUN_1127E: reads 64 VGA DAC registers (block * 64 onward) into a DS buffer via BIOS int 10h AX=1017h.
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

void far FUN_112A7(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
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

