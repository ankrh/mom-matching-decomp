/* FUN_07552: builds a "Data Free / Memory Free / Worst Free / EMM" memory report (coreleft,
   Dos_Free_KB, worst_free_kb, reserved_emm_left) and exits with it through FUN_07689.
   FUN_07689: calls cleanup routines, switches to text mode, prints a message and exits.
   FUN_076B5: converts an integer to decimal, cleans up, and exits with the resulting text.
   FUN_076FA: cleans up, attempts to run a game program, and reports a missing file on failure.
   Update_Worst_Free: lowers worst_free_kb, the report's "Worst Free", to DOS's largest free block now.
   FUN_077AD: reads text records from a file and displays them with their attributes.
   Text_Mode_Print: prints text in a colour straight into text-mode screen memory. */
#include "MOM.H"

#include "HARDWARE.H"

int worst_free_kb = 64000; /* lowest DOS largest free block seen, in KB */

/*
 * FUN_07552: game logic. The memory report, the game's debug exit: builds "Data Free: n bytes
 * Memory Free: nk Worst Free: nk EMM: n blocks" from the near heap's free bytes (coreleft), DOS's
 * largest free block now (Dos_Free_KB) and at its lowest (worst_free_kb, kept by Update_Worst_Free), and reserved_emm_left,
 * and leaves the game with it through FUN_07689. Does not return.
 */
void far FUN_07552(void)
{
    int dos_free;
    int worst;
    unsigned free;
    char msg[120];
    char num[20];

    dos_free = Dos_Free_KB();
    worst = worst_free_kb;
    free = coreleft();
    strcpy(msg, "Data");
    strcat(msg, " Free: ");
    ltoa((long)free, num, 10);
    strcat(msg, num);
    strcat(msg, " bytes   Memory");
    strcat(msg, " Free: ");
    itoa(dos_free, num, 10);
    strcat(msg, num);
    strcat(msg, "k   Worst");
    strcat(msg, " Free: ");
    itoa(worst, num, 10);
    strcat(msg, num);
    strcat(msg, "k   EMM: ");
    itoa(reserved_emm_left, num, 10);
    strcat(msg, num);
    strcat(msg, " blocks");
    FUN_07689(msg);
}

/*
 * FUN_07689: game logic. Leaves the game with a message (p1, near pointer, with five bytes of
 * room after its NUL for Exit_With_Message): stops the sound (Stop_Music, Shutdown_Sound_Drivers), shuts the mouse
 * driver down (Shutdown_Mouse), releases the EMS handles (Release_EMM_Handles), puts the screen back in text
 * mode (Shutdown_Hook, Set_Text_Mode), prints the message and ends the program (Exit_With_Message). Does not
 * return.
 */
void far FUN_07689(char * p1)
{
    Stop_Music();
    Shutdown_Mouse();
    Shutdown_Sound_Drivers();
    Release_EMM_Handles();
    Shutdown_Hook();
    Set_Text_Mode();
    Exit_With_Message(p1);
}

/*
 * FUN_076B5: game logic. Leaves the game as FUN_07689 does, with value in decimal as its
 * message. Does not return.
 */
void far FUN_076B5(int value)
{
    char num[10];

    itoa(value, num, 10);
    Stop_Music();
    Shutdown_Mouse();
    Shutdown_Sound_Drivers();
    Release_EMM_Handles();
    Shutdown_Hook();
    Set_Text_Mode();
    Exit_With_Message(num);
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
       back page (Copy_Shown_Page_To_Back_Page) and call FUN_225C1. Then shut the mouse driver and the sound
       drivers down. */
    Stop_Music();
    if (!Get_Draw_Page()) {
        Copy_Shown_Page_To_Back_Page();
        FUN_225C1();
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
    /* Free the EMS handles of the emm_handles records whose f_09 is 1 (Release_Reserved_EMM); FUN_07689's
       Release_EMM_Handles frees them all. */
    Release_Reserved_EMM();
    execl(name, name, arg1, arg2, arg3, 0);
    strcpy(msg, "Error- game file ");
    strcat(msg, name);
    strcat(msg, " could not be found");
    FUN_07689(msg);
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
 * FUN_077AD: game logic. Leaves the game, as FUN_07689 does, with a text screen read from file
 * name: shows the file's 82-byte records on the 80x25 text screen through Text_Mode_Print, then moves
 * the DOS cursor below them with 20 line breaks (Exit_With_Message, which also writes its CR LF CR LF '$'
 * past the end of that string literal) and ends the program. Each record is a word, the column,
 * and 80 bytes of text: a first byte below 16 sets the foreground colour to it and the background
 * colour to the second byte; 16 goes back to the top row; 17 is a blank row; any other is text
 * for the next row. Does not return.
 */
void far FUN_077AD(char *name)
{
    long length;
    int count, x, color, background, file;
    char text[100];
    register int line, i;

    Stop_Music();
    Shutdown_Mouse();
    Shutdown_Sound_Drivers();
    Release_EMM_Handles();
    Shutdown_Hook();
    Set_Text_Mode();
    length = Get_File_Size(name);
    count = length / 82L;
    file = fopen(name, "rb");
    line = 0;
    color = 15;
    background = 0;
    for (i = 0; i < count; i++) {
        fread(&x, 2, 1, file);
        fread(text, 80, 1, file);
        if (text[0] < 16) {
            color = text[0];
            background = text[1];
            line--;
            goto next;
        }
        if (text[0] == 16) {
            line = -1;
            goto next;
        }
        if (text[0] == 17)
            goto next;
        Text_Mode_Print(x, line, color, background, text, 0);
    next:
        line++;
    }
    fclose(file);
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

