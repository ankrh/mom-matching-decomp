/*
   FUN_09418: reads size*count bytes (stored in g_E5E6) from the DOS file handle g_E5E8 into
   buf_seg:buf (DS when buf_seg is 0) with int 21h function 3Fh.
 */
#include "MOM.H"
int far FUN_093A1(char * p1, char * p2)
{
    __emit__(0, 0, 0, 0);
}

void far FUN_093AA(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_09418(int buf, int buf_seg, int size, int count, int p5)
{
    g_E5E6 = size * count;
    if (buf_seg == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov buf_seg, ax
    }
    /* Assembly: DS switched to the buffer's segment for DOS read (ASSEMBLY.md). */
    asm {
        push ds
        mov bx, g_E5E8
        mov cx, g_E5E6
        mov ax, buf_seg
        mov ds, ax
        mov dx, buf
        mov ah, 0x3F
        int 0x21
        pop ds
    }
}

void far FUN_09447(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_09476()
{
    __emit__(PAD16, 0);
}

void far FUN_0948C(int p1)
{
}

void far FUN_09491(void)
{
    __emit__(0, 0, 0);
}

