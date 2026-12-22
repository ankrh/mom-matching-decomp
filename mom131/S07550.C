#include "MOM.H"

#include "HARDWARE.H"

int worst_free_kb = 64000; /* lowest DOS largest free block seen, in KB */

/*
 * Quit_With_Memory_Report: Leaves the game with the memory report, "Data Free: n bytes   Memory Free: nk
 * Worst Free: nk   EMM: n blocks": the near heap's free bytes (coreleft), DOS's largest free
 * block now and at its lowest (worst_free_kb), and reserved_emm_left. Does not return.
 */
void far Quit_With_Memory_Report(void)
{
    int memory_free_kb;
    int worst_free;
    unsigned data_free;
    char message[120];
    char number[20];

    memory_free_kb = Dos_Free_KB();
    worst_free = worst_free_kb;
    data_free = coreleft();
    strcpy(message, "Data");
    strcat(message, " Free: ");
    ltoa((long)data_free, number, 10);
    strcat(message, number);
    strcat(message, " bytes   Memory");
    strcat(message, " Free: ");
    itoa(memory_free_kb, number, 10);
    strcat(message, number);
    strcat(message, "k   Worst");
    strcat(message, " Free: ");
    itoa(worst_free, number, 10);
    strcat(message, number);
    strcat(message, "k   EMM: ");
    itoa(reserved_emm_left, number, 10);
    strcat(message, number);
    strcat(message, " blocks");
    Quit_With_Message(message);
}

/*
 * Quit_With_Message: Leaves the game with a message: stops the music, shuts the mouse and sound drivers
 * down, frees the EMM handles, goes back to text mode and prints message (which needs five bytes
 * of room after its NUL, see Exit_With_Message). Does not return.
 */
void far Quit_With_Message(char *message)
{
    Stop_Music();
    Shutdown_Mouse();
    Shutdown_Sound_Drivers();
    Release_EMM_Handles();
    Shutdown_Hook();
    Set_Text_Mode();
    Exit_With_Message(message);
}

/*
 * Quit_With_Number: Leaves the game as Quit_With_Message does, with value in decimal as its message. Does not
 * return.
 */
void far Quit_With_Number(int value)
{
    char number[10];

    itoa(value, number, 10);
    Stop_Music();
    Shutdown_Mouse();
    Shutdown_Sound_Drivers();
    Release_EMM_Handles();
    Shutdown_Hook();
    Set_Text_Mode();
    Exit_With_Message(number);
}

/*
 * FUN_076FA: DOS. Runs another of the game's programs in this one's place: name, with up to three
 * arguments (arg1 to arg3, 0 ending the list). Shuts the game down first so that the program
 * starts with the machine to itself, then calls the C library's execl, which returns only if DOS
 * cannot run it; then the game ends with "Error- game file <name> could not be found".
 * Arguments on the stack: name at [bp+6], arg1 at [bp+8], arg2 at [bp+10], arg3 at [bp+12], each
 * a near pointer (DS) to NUL-terminated text. Local: i, the DOS file handle being closed. Does not
 * return. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_076FA(char *name, char *arg1, char *arg2, char *arg3)
{
    int i;
    char msg[80];

    /* Stop the sound; while drawing goes to page 0 (Get_Draw_Page), copy the shown page to the
       back page (Copy_Shown_Page_To_Back_Page) and call Draw_Controls_And_Flip. Then shut the mouse driver and the sound
       drivers down. */
    Stop_Music();
    if (!Get_Draw_Page()) {
        Copy_Shown_Page_To_Back_Page();
        Draw_Controls_And_Flip();
    }
    Shutdown_Mouse();
    Shutdown_Sound_Drivers();
    /* Close every file: the C library's streams, then any DOS handle above the five standard
       ones (0-4: input, output, error, auxiliary, printer) left open, since the program run
       inherits them. */
    fcloseall();
    for (i = 5; i < 30; i++) {
        /* Assembly: DOS call (ASSEMBLY.md). DOS: close handle i; an error for a handle not
           open is ignored. */
        asm mov ah, DOS_CLOSE_FILE
        asm mov bx, i
        asm int INT_DOS
    }
    /* Free the EMS handles of the emm_handles records whose f_09 is 1 (Release_Reserved_EMM); Quit_With_Message's
       Release_EMM_Handles frees them all. */
    Release_Reserved_EMM();
    execl(name, name, arg1, arg2, arg3, 0);
    strcpy(msg, "Error- game file ");
    strcat(msg, name);
    strcat(msg, " could not be found");
    Quit_With_Message(msg);
}

/*
 * Update_Worst_Free: keeps the memory report's "Worst Free", the low-water mark of DOS's largest free
 * block: lowers worst_free_kb (KB) to Dos_Free_KB's value when that is smaller.
 */
void far Update_Worst_Free(void)
{
    unsigned free_kb = Dos_Free_KB();

    if (free_kb < (unsigned)worst_free_kb)
        worst_free_kb = free_kb;
}

/*
 * Quit_With_Text_Screen: Leaves the game as Quit_With_Message does, showing the text screen in file name first. The
 * file is 82-byte records, each a column word and 80 bytes of text: a first byte below 16 sets
 * the foreground colour to it and the background to the second byte; 16 goes back to the top
 * row; 17 is a blank row; any other is text for the next row. Does not return.
 */
void far Quit_With_Text_Screen(char *name)
{
    long file_size;
    int record_count, column, color, background, file;
    char text[100];
    register int row, record;

    Stop_Music();
    Shutdown_Mouse();
    Shutdown_Sound_Drivers();
    Release_EMM_Handles();
    Shutdown_Hook();
    Set_Text_Mode();
    file_size = Get_File_Size(name);
    record_count = file_size / 82L;
    file = fopen(name, "rb");
    row = 0;
    color = 15;
    background = 0;
    for (record = 0; record < record_count; record++) {
        fread(&column, 2, 1, file);
        fread(text, 80, 1, file);
        if (text[0] < 16) {
            color = text[0];
            background = text[1];
            row--;
        } else if (text[0] == 16) {
            row = -1;
        } else if (text[0] == 17) {
            /* a blank row (an empty branch, not != 17, for the bytes) */
        } else {
            Text_Mode_Print(column, row, color, background, text, 0);
        }
        row++;
    }
    fclose(file);
    /* 20 line breaks put the DOS cursor below the screen; Exit_With_Message writes its CR LF
       CR LF '$' past the end of this literal, into the data after it. */
    Exit_With_Message("\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012");
}

/*
 * Text_Mode_Print: Prints text at (column 0-79, row 0-24) straight into text-mode screen memory
 * (TEXT_SEGMENT) in foreground color 0-15 on background 0-7 (8-15 blinks); text_seg is the
 * text's segment, 0 for DS. Neither moves the cursor nor wraps: past column 79 it runs on into
 * the next row. row is volatile for the bytes: the code reads it from the stack each time.
 */
void far Text_Mode_Print(int column, volatile int row, int color, int background, char *text, unsigned text_seg)
{
    int attribute;
    if (!text_seg) {
        /* Assembly: DS copy (ASSEMBLY.md). A text_seg of 0 means the text is in DS. */
        asm mov ax, ds
        asm mov text_seg, ax
    }
    /* The attribute: background colour in the high nibble, foreground in the low. The shifts
       are written one at a time for the bytes (background * 16 compiles differently). */
    attribute = ((((background << 1) << 1) << 1) << 1) + color;
    /* Segment of the row's first cell: TEXT_SEGMENT + row * 10, as a row of 80 two-byte cells
       is 10 paragraphs; spelled out as shifts and an add, as the bytes have it. */
    _AX = (((row << 1 << 1) + row) << 1) + TEXT_SEGMENT;
    /* Assembly: ES saved around a far access; DS switched for a string loop (ASSEMBLY.md). */
    /* Destination ES:DI = the cell at column (2 bytes a cell); source DS:SI = text_seg:text;
       BL = the attribute. */
    asm mov es, ax
    asm mov di, column
    asm shl di, 1
    asm push ds
    asm mov si, text
    asm mov bx, attribute
    asm mov ax, text_seg
    asm mov ds, ax
    /* Copy each character up to the NUL into its cell, followed by the attribute. */
next_char:
    asm lodsb
    asm cmp al, 0
    asm je end_of_text
    asm stosb
    asm mov al, bl
    asm stosb
    asm jmp next_char
end_of_text:
    asm pop ds
}

