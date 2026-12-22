/* FUN_07552: builds a "Data Free / Memory Free / Worst Free / EMM" memory report (coreleft,
   Dos_Free_KB, worst_free_kb, reserved_emm_left) and exits with it through FUN_07689.
   FUN_07689: calls cleanup routines, switches to text mode, prints a message and exits.
   FUN_076B5: converts an integer to decimal, cleans up, and exits with the resulting text.
   FUN_076FA: cleans up, attempts to run a game program, and reports a missing file on failure.
   FUN_07795: updates the lowest recorded free memory value.
   FUN_077AD: reads text records from a file and displays them with their attributes.
   FUN_078A9: writes a string and its attribute to text-mode video memory.
 */
#include "MOM.H"

#include "HARDWARE.H"

int worst_free_kb = 64000; /* lowest DOS largest free block seen, in KB */

/*
 * FUN_07552: game logic. The memory report, the game's debug exit: builds "Data Free: n bytes
 * Memory Free: nk Worst Free: nk EMM: n blocks" from the near heap's free bytes (coreleft), DOS's
 * largest free block now (Dos_Free_KB) and at its lowest (worst_free_kb, kept by FUN_07795), and reserved_emm_left,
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
 * room after its NUL for Exit_With_Message): stops the sound (FUN_24AEF, FUN_24B6C), shuts the mouse
 * driver down (FUN_1839A), releases the EMS handles (FUN_0A92A), puts the screen back in text
 * mode (Shutdown_Hook, Set_Text_Mode), prints the message and ends the program (Exit_With_Message). Does not
 * return.
 */
void far FUN_07689(char * p1)
{
    FUN_24AEF();
    FUN_1839A();
    FUN_24B6C();
    FUN_0A92A();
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
    FUN_24AEF();
    FUN_1839A();
    FUN_24B6C();
    FUN_0A92A();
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

    /* Stop the sound; while drawing goes to page 0 (FUN_127A0), copy the shown page to the
       back page (FUN_127E3) and call FUN_225C1. Then shut the mouse driver and the sound
       drivers down. */
    FUN_24AEF();
    if (!FUN_127A0()) {
        FUN_127E3();
        FUN_225C1();
    }
    FUN_1839A();
    FUN_24B6C();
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
    /* Free the EMS handles of the emm_handles records whose f_09 is 1 (FUN_0A960); FUN_07689's
       FUN_0A92A frees them all. */
    FUN_0A960();
    execl(name, name, arg1, arg2, arg3, 0);
    strcpy(msg, "Error- game file ");
    strcat(msg, name);
    strcat(msg, " could not be found");
    FUN_07689(msg);
}

/*
 * FUN_07795: game logic. Keeps the low-water mark of DOS's largest free block: worst_free_kb, in KB, is
 * lowered to Dos_Free_KB's value when that is smaller.
 */
void far FUN_07795(void)
{
    unsigned free = Dos_Free_KB();

    if (free < (unsigned)worst_free_kb)
        worst_free_kb = free;
}

/*
 * FUN_077AD: game logic. Leaves the game, as FUN_07689 does, with a text screen read from file
 * name: shows the file's 82-byte records on the 80x25 text screen through FUN_078A9, then moves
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

    FUN_24AEF();
    FUN_1839A();
    FUN_24B6C();
    FUN_0A92A();
    Shutdown_Hook();
    Set_Text_Mode();
    length = FUN_07396(name);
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
        FUN_078A9(x, line, color, background, text, 0);
    next:
        line++;
    }
    fclose(file);
    Exit_With_Message("\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012");
}

/*
 * FUN_078A9: video. Writes NUL-terminated text straight into the colour text screen's memory
 * (TEXT_SEGMENT), from cell (column, row) rightwards, every character with the attribute
 * background * 16 + color. Does not move the cursor or wrap: text past column 79 runs on into
 * the next row.
 * Arguments on the stack: column at [bp+6] (0-79), row at [bp+8] (0-24), color at [bp+10]
 * (foreground, 0-15), background at [bp+12] (0-7, or 8-15 for blinking text), text at [bp+14] (an
 * offset), text_seg at [bp+16] (text's segment, 0 for DS). Local: attr at [bp-2], the attribute
 * byte. Returns nothing. Changes AX, BX, DI, SI, ES and the flags (the prologue saves SI and DI);
 * DS is saved around the loop. Uses ES:DI and DS:SI with the direction flag clear.
 */
void far FUN_078A9(int column, volatile int row, int color, int background, char *text, unsigned text_seg)
{
    int attr;
    if (!text_seg) {
        /* Assembly: DS copy (ASSEMBLY.md). A text_seg of 0 means the text is in DS. */
        asm mov ax, ds
        asm mov text_seg, ax
    }
    /* The attribute: background colour in the high nibble, foreground in the low. */
    attr = ((((background << 1) << 1) << 1) << 1) + color;
    /* Segment of the row's first cell: TEXT_SEGMENT + row * 10, as a row of 80 two-byte cells
       is 10 paragraphs. */
    _AX = (((row << 1 << 1) + row) << 1) + TEXT_SEGMENT;
    /* Assembly: ES saved around a far access; DS switched for a string loop (ASSEMBLY.md). */
    /* Destination ES:DI = the cell at column (2 bytes a cell); source DS:SI = text_seg:text;
       BL = the attribute. */
    asm mov es, ax
    asm mov di, column
    asm shl di, 1
    asm push ds
    asm mov si, text
    asm mov bx, attr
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

