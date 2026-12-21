/*
   FUN_093A1: opens the file name with DOS int 21h by mode ("r"/"rb": 3D00h read, "w"/"wb":
   3C00h create, else 3D02h read/write), stores the handle (or error) in g_E5E8 and returns it.
   FUN_09418: reads size*count bytes (stored in g_E5E6) from the DOS file handle g_E5E8 into
   buf_seg:buf (DS when buf_seg is 0) with int 21h function 3Fh.
   FUN_09447: writes size*count bytes from buf_seg:buf to g_E5E8 using DOS int 21h function 40h.
   FUN_09476: seeks in the DOS file handle g_E5E8 using int 21h function 42h.
 */
#include "MOM.H"
int g_E5E6;
int g_E5E8;
int far FUN_093A1(char * name, char * mode)
{
    if (FUN_06659(mode, "r") == 0 || FUN_06659(mode, "rb") == 0) {
        /* Assembly: a DOS call (ASSEMBLY.md). */
        asm {
            mov ax, 0x3D00
            mov dx, name
            int 0x21
            mov g_E5E8, ax
        }
    } else if (FUN_06659(mode, "w") == 0 || FUN_06659(mode, "wb") == 0) {
        /* Assembly: a DOS call (ASSEMBLY.md). */
        asm {
            mov ax, 0x3C00
            mov cx, 0
            mov dx, name
            int 0x21
            mov g_E5E8, ax
        }
    } else {
        /* Assembly: a DOS call (ASSEMBLY.md). */
        asm {
            mov ax, 0x3D02
            mov dx, name
            int 0x21
            mov g_E5E8, ax
        }
    }
    return g_E5E8;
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

int far FUN_09447(int buf, int buf_seg, int size, int count)
{
    g_E5E6 = size * count;
    if (buf_seg == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov buf_seg, ax
    }
    /* Assembly: DS switched to the buffer's segment for DOS write (ASSEMBLY.md). */
    asm {
        push ds
        mov bx, g_E5E8
        mov cx, g_E5E6
        mov ax, buf_seg
        mov ds, ax
        mov dx, buf
        mov ah, 0x40
        int 0x21
        pop ds
    }
}

int far FUN_09476(int handle, long position, int mode)
{
    /* Assembly: a DOS call (ASSEMBLY.md). */
    asm {
        mov ax, mode
        mov ah, 0x42
        mov bx, g_E5E8
        mov dx, word ptr position
        mov cx, word ptr position+2
        int 0x21
    }
}

void far FUN_0948C(int p1)
{
    /* Assembly: a DOS call (ASSEMBLY.md). */
    asm {
        mov ah, 0x3E
        mov bx, g_E5E8
        int 0x21
    }
}

