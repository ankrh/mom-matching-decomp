/*
 * DOS file access: opening, reading, writing, seeking and closing one file at a time.
 */
#include "GLOBALS.H"
int dos_byte_count;
int dos_file_handle;
/* Opens the file name by mode ("r"/"rb": 0x3D00 read, "w"/"wb": 0x3C00 create, else, as "r+",
   0x3D02 read/write) and keeps its handle in dos_file_handle, which the other DOS_ file routines
   use; returns the DOS handle, or DOS's error code if it failed, which no caller tells apart. */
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

/* Reads size*count bytes from the file opened last (dos_file_handle) into
   buf_segment:buf_offset (DS when buf_segment is 0), like fread; callers pass a far pointer, an
   offset and segment, or a near pointer and 0 for the two words. handle is not used. */
void far DOS_Read_File(unsigned buf_offset, unsigned buf_segment, int size, int count, int unused_handle)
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

/* Writes size*count bytes from buf_segment:buf_offset (DS when buf_segment is 0) to the file
   opened last (dos_file_handle), like fwrite; returns DOS's AX, the bytes written. handle is
   not used. */
int far DOS_Write_File(unsigned buf_offset, unsigned buf_segment, int size, int count, int unused_handle)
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

/* Moves the position of the file opened last (dos_file_handle) to position from origin (0
   start, 1 current, 2 end), like fseek; returns DOS's AX, the new position's low word. handle
   is not used. */
int far DOS_Seek_File(int unused_handle, long position, int origin)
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

/* Closes the file opened last (dos_file_handle); handle is not used. */
void far DOS_Close_File(int unused_handle)
{
    /* Assembly: a DOS call (ASSEMBLY.md). */
    asm {
        mov ah, 0x3E
        mov bx, dos_file_handle
        int 0x21
    }
}
