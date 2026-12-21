/*
   FUN_093A1: opens the file name with DOS int 21h by mode ("r"/"rb": 3D00h read, "w"/"wb":
   3C00h create, else 3D02h read/write), stores the handle (or error) in dos_file_handle and returns it.
   FUN_09418: reads size*count bytes (stored in dos_byte_count) from the DOS file handle dos_file_handle into
   buf_seg:buf (DS when buf_seg is 0) with int 21h function 3Fh.
   FUN_09447: writes size*count bytes from buf_seg:buf to dos_file_handle using DOS int 21h function 40h.
   FUN_09476: seeks in the DOS file handle dos_file_handle using int 21h function 42h.
 */
#include "MOM.H"
int dos_byte_count;
int dos_file_handle;
int far FUN_093A1(char * name, char * mode)
{
    if (stricmp(mode, "r") == 0 || stricmp(mode, "rb") == 0) {
        /* Assembly: a DOS call (ASSEMBLY.md). */
        asm {
            mov ax, 0x3D00
            mov dx, name
            int 0x21
            mov dos_file_handle, ax
        }
    } else if (stricmp(mode, "w") == 0 || stricmp(mode, "wb") == 0) {
        /* Assembly: a DOS call (ASSEMBLY.md). */
        asm {
            mov ax, 0x3C00
            mov cx, 0
            mov dx, name
            int 0x21
            mov dos_file_handle, ax
        }
    } else {
        /* Assembly: a DOS call (ASSEMBLY.md). */
        asm {
            mov ax, 0x3D02
            mov dx, name
            int 0x21
            mov dos_file_handle, ax
        }
    }
    return dos_file_handle;
}

void far FUN_09418(int buf, int buf_seg, int size, int count, int p5)
{
    dos_byte_count = size * count;
    if (buf_seg == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov buf_seg, ax
    }
    /* Assembly: DS switched to the buffer's segment for DOS read (ASSEMBLY.md). */
    asm {
        push ds
        mov bx, dos_file_handle
        mov cx, dos_byte_count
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
    dos_byte_count = size * count;
    if (buf_seg == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov buf_seg, ax
    }
    /* Assembly: DS switched to the buffer's segment for DOS write (ASSEMBLY.md). */
    asm {
        push ds
        mov bx, dos_file_handle
        mov cx, dos_byte_count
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
        mov bx, dos_file_handle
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
        mov bx, dos_file_handle
        int 0x21
    }
}

