/*
   DOS_Open_File: opens a file with DOS by its fopen-style mode ("r"/"rb" read, "w"/"wb" create,
   else read/write) and returns the DOS handle (or error code), kept in dos_file_handle.
   DOS_Read_File: reads size*count bytes from the open file into a far buffer.
   DOS_Write_File: writes size*count bytes from a far buffer to the open file.
   DOS_Seek_File: moves the open file's position.
   DOS_Close_File: closes the open file.
   All but DOS_Open_File work on dos_file_handle, the last file opened; the handle they are passed
   is not used.
 */
#include "MOM.H"
int dos_byte_count;
int dos_file_handle;
/* Opens the file name by mode ("r"/"rb": 3D00h read, "w"/"wb": 3C00h create, else 3D02h
   read/write); returns the DOS handle, or the error code if DOS failed. */
int far DOS_Open_File(char * name, char * mode)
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

/* Reads size*count bytes from the open file into buf_segment:buf_offset (DS when buf_segment
   is 0), like fread; callers pass a far pointer as the two words. handle is not used. */
void far DOS_Read_File(unsigned buf_offset, unsigned buf_segment, int size, int count, int handle)
{
    dos_byte_count = size * count;
    if (buf_segment == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov buf_segment, ax
    }
    /* Assembly: DS switched to the buffer's segment for DOS read (ASSEMBLY.md). */
    asm {
        push ds
        mov bx, dos_file_handle
        mov cx, dos_byte_count
        mov ax, buf_segment
        mov ds, ax
        mov dx, buf_offset
        mov ah, 0x3F
        int 0x21
        pop ds
    }
}

/* Writes size*count bytes from buf_segment:buf_offset (DS when buf_segment is 0) to the open
   file, like fwrite; returns DOS's AX, the bytes written. Callers pass the handle, not used. */
int far DOS_Write_File(unsigned buf_offset, unsigned buf_segment, int size, int count)
{
    dos_byte_count = size * count;
    if (buf_segment == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov buf_segment, ax
    }
    /* Assembly: DS switched to the buffer's segment for DOS write (ASSEMBLY.md). */
    asm {
        push ds
        mov bx, dos_file_handle
        mov cx, dos_byte_count
        mov ax, buf_segment
        mov ds, ax
        mov dx, buf_offset
        mov ah, 0x40
        int 0x21
        pop ds
    }
}

/* Moves the open file's position to position from origin (0 start, 1 current, 2 end), like
   fseek; returns DOS's AX, the new position's low word. handle is not used. */
int far DOS_Seek_File(int handle, long position, int origin)
{
    /* Assembly: a DOS call (ASSEMBLY.md). */
    asm {
        mov ax, origin
        mov ah, 0x42
        mov bx, dos_file_handle
        mov dx, word ptr position
        mov cx, word ptr position+2
        int 0x21
    }
}

/* Closes the open file (dos_file_handle); handle is not used. */
void far DOS_Close_File(int handle)
{
    /* Assembly: a DOS call (ASSEMBLY.md). */
    asm {
        mov ah, 0x3E
        mov bx, dos_file_handle
        int 0x21
    }
}
