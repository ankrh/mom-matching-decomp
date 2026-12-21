/*
 * Utilities of Simtex's engine library: the beep and the BIOS keyboard read, the random number
 * generator and its seeding from the BIOS timer, case conversion, byte-block copies, fills and
 * compares in near and far memory, bit arrays, a three-button dialog, and a zoom-in animation of
 * a full screen together with the copy of the screen's planes it starts from.
 *
 * FUN_0FEDE(): sounds the BIOS teletype bell on page 0.
 * FUN_0FEEA(): waits for a BIOS keyboard keystroke and returns it.
 * FUN_0FEF3(): calls FUN_07246, then FUN_0726C with 30.
 * FUN_0FF07(): calls FUN_12778 and FUN_1278A, after each filling the full 320x200 screen with FUN_0B9E0(0, 0, 0x13F, 0xC7, 0).
 * FUN_0FF48(seed): sets the random number generator state to seed.
 * FUN_0FF59(): returns the random number generator state.
 * FUN_0FF7D(): seeds g_7846 from the BIOS timer tick count.
 * FUN_0FFA8(faces): nine steps of a 32-bit LFSR, the nine bits taken as a word mod faces, plus 1.
 * FUN_10038(s): upper-cases a string in place, ASCII letters only.
 * FUN_1006E(s): lower-cases a string in place, ASCII letters only.
 * FUN_100A4 to FUN_10336: copy, fill, compare and swap byte blocks, near (DS) and far.
 * FUN_102E1(a, b): swaps the integers pointed to by a and b.
 * FUN_103A4(bit, bits): tests the indexed bit in a far byte array.
 * FUN_103D1(bit, bits): sets the indexed bit in a far byte array.
 * FUN_103FE(bit, bits): clears the indexed bit in a far byte array.
 * FUN_10431(bit, bits): tests the indexed bit in a near byte array.
 * FUN_10468(bit, bits): sets the indexed bit in a near byte array.
 * FUN_10492(bit, bits): toggles the indexed bit in a near byte array.
 * FUN_104BC(a, b, c, d): stores four parameters in g_785A through g_7860.
 * FUN_104D9(title, s1, s2, s3, r0, r1, r2, r3): a dialog of up to three buttons under a title; returns r1..r3 for a button, r0 for a click elsewhere or escape.
 * FUN_10731(x, y, steps, page): animates a screen image expanding from position (x, y).
 * FUN_108B9(dst): copies the planar screen at g_76EC to dst as a picture, column by column.
 */
#include "MOM.H"

/*
 * HARDWARE.INC's numbers that this file's inline assembly uses, under the same names. Borland's
 * built-in assembler cannot INCLUDE a TASM file, but the C preprocessor expands these in asm
 * statements; keep them equal to HARDWARE.INC's.
 */
#define INT_VIDEO               0x10    /* BIOS video services */
#define INT_KEYBOARD            0x16    /* BIOS keyboard services */
#define VIDEO_TELETYPE          0x0E    /* write character AL as a teletype on page BH */
#define KEYBOARD_READ           0x00    /* wait for a keystroke: AH = scan code, AL = ASCII */
#define ASCII_BEL               0x07    /* bell: VIDEO_TELETYPE beeps for it */
#define LOW_MEM_SEGMENT         0x0000  /* segment of the interrupt vectors and BIOS data area */
#define BIOS_TICKS_LO           0x046C  /* timer ticks since midnight, low word, 18.2/s */
#define BIOS_TICKS_HI           0x046E  /* timer ticks since midnight, high word */
#define GC_INDEX                0x3CE   /* graphics controller: register index (data at +1) */
#define GC_READ_MAP             0x04    /* graphics controller: the plane CPU reads come from */
#define VGA_PLANES              4       /* planes of unchained 256-colour mode */
#define VGA_ROW_BYTES           80      /* bytes per screen row in each plane */
#define VGA_SCREEN_ROWS         200     /* pixel rows of the 320x200 screen */

unsigned long g_7846 = 0x35683568;
int g_784A[8] = {1, 2, 4, 8, 16, 32, 64, 128};
int g_785A = 100;
int g_785C = 50;
int g_785E = 0;
int g_7860 = 0;

/*
 * FUN_0FEDE: sound. Beeps the PC speaker by writing the bell character as a BIOS teletype
 * character on page 0. No arguments. Returns nothing. Changes AX and BX.
 */
void far FUN_0FEDE(void)
{
    /* Assembly: BIOS interrupt and inline assembler's xor encoding (ASSEMBLY.md). */
    /* BIOS teletype output of BEL, page BH = 0 (colour BL = 0). */
    asm xor bx, bx
    asm mov ax, VIDEO_TELETYPE * 256 + ASCII_BEL
    asm int INT_VIDEO
}

/*
 * FUN_0FEEA: keyboard. Waits for a keystroke and takes it from the BIOS keyboard buffer.
 * No arguments. Returns AX: the scan code in AH, the ASCII character in AL (0 for an extended
 * key such as a cursor key); the C source has no return statement, the BIOS leaves it in AX.
 * Changes AX.
 */
int far FUN_0FEEA(void)
{
    /* Assembly: BIOS interrupt (ASSEMBLY.md). */
    /* BIOS: wait for a key and read it into AX. */
    asm mov ah, KEYBOARD_READ
    asm int INT_KEYBOARD
}

/*
 * FUN_0FEF3: game logic. Takes the timer mark (FUN_07246) and asks FUN_0726C to wait 30 ticks
 * from it; FUN_0726C gives up 4 ticks after the mark, so the pause is about 0.2 seconds.
 * No arguments. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0FEF3(void)
{
    FUN_07246();
    FUN_0726C(30);
}

/*
 * FUN_0FF07: game logic. Clears both screen pages to colour 0: points drawing at the shown page
 * (FUN_12778) and fills the whole 320x200 screen (FUN_0B9E0), then the same for the back page
 * (FUN_1278A), where drawing is left pointing. No arguments. Returns nothing. Changes AX, BX, CX,
 * DX, ES (C convention).
 */
void far FUN_0FF07(void)
{
    FUN_12778();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
}

/*
 * FUN_0FF48: game logic. Sets the random number generator's 32-bit state g_7846 to p1, so that
 * a sequence of rolls can be repeated. Argument on the stack: p1 at [bp+6] (low word) and
 * [bp+8] (high word). Returns nothing. Changes AX.
 */
void far FUN_0FF48(long p1)
{
    ((unsigned *)&g_7846)[0] = ((unsigned *)&p1)[0];
    ((unsigned *)&g_7846)[1] = ((unsigned *)&p1)[1];
}

/*
 * FUN_0FF59: game logic. Returns the random number generator's 32-bit state g_7846 in DX:AX,
 * to be restored later with FUN_0FF48. No arguments. Local value: the state. Changes AX, BX, CX,
 * DX (C convention).
 */
long far FUN_0FF59(void)
{
    long value;
    value = ((unsigned long)((unsigned *)&g_7846)[1] << 16) + ((unsigned *)&g_7846)[0];
    return value;
}

/*
 * FUN_0FF7D: timer. Seeds the random number generator: g_7846 = the BIOS timer's tick count
 * (ticks since midnight, 18.2 a second), read from the BIOS data area. No arguments. Locals low
 * and high: the count's two words. Returns nothing. Changes AX; the assembly saves ES.
 */
void far FUN_0FF7D(void)
{
    unsigned low, high;
    /* Assembly: ES saved around a far access (ASSEMBLY.md). */
    asm push es
    /* Point ES at the BIOS data area and read the 32-bit tick count. */
    asm mov ax, LOW_MEM_SEGMENT
    asm mov es, ax
    asm mov ax, es:[BIOS_TICKS_LO]
    asm mov low, ax
    asm mov ax, es:[BIOS_TICKS_HI]
    asm mov high, ax
    asm pop es
    /* The count becomes the generator's state. */
    ((unsigned *)&g_7846)[0] = low;
    ((unsigned *)&g_7846)[1] = high;
}

/*
 * FUN_0FFA8: game logic. Rolls a die: returns 1 to faces. Steps the 32-bit linear feedback shift
 * register g_7846 nine times (feedback bit = state bits 0, 1, 2, 4, 6 and 31 xored, shifted in at
 * bit 31 as the state shifts right) and collects the nine feedback bits, first bit highest, into
 * bits; a state that becomes 0 is reset to 30BEh. Stops the game with an error (FUN_07689) if
 * faces is 0. Argument on the stack: faces at [bp+6]. Locals value and bits. Returns AX =
 * bits % faces + 1. Changes AX, BX, CX, DX, ES (C convention); the assembly saves SI and DI.
 */
int far FUN_0FFA8(int faces)
{
    int value;
    int bits;
    if (faces == 0)
        FUN_07689("RND no 0's");
    bits = 0;
    /* Assembly: the 32-bit shift register (ASSEMBLY.md). */
    asm push si
    asm push di
    asm mov si, word ptr g_7846
    asm mov di, word ptr g_7846+2
    asm mov cx, 9
next:
    asm mov ax, si
    asm mov bx, si
    asm mov dx, di
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm xor al, dh
    asm mov dx, ax
    asm shr dx, 1
    asm rcl word ptr bits, 1
    asm shr ax, 1
    asm rcr di, 1
    asm rcr si, 1
    asm loop next
    asm cmp si, 0
    asm jne store
    asm cmp di, 0
    asm jne store
    asm mov si, 0x30BE
store:
    asm mov word ptr g_7846, si
    asm mov word ptr g_7846+2, di
    asm pop di
    asm pop si
    value = bits % faces + 1;
    return value;
}

/*
 * FUN_10038: game logic. Upper-cases the string s in place, ASCII letters only. Argument on the
 * stack: s at [bp+6] (near pointer into DS). Returns nothing. Changes AX, BX, CX, DX (C
 * convention).
 */
void far FUN_10038(char *s)
{
    int i;
    for (i = 0; s[i] != 0; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] += 'A' - 'a';
}
/*
 * FUN_1006E: game logic. Lower-cases the string s in place, ASCII letters only. Argument on the
 * stack: s at [bp+6] (near pointer into DS). Returns nothing. Changes AX, BX, CX, DX (C
 * convention).
 */
void far FUN_1006E(char *s)
{
    int i;
    for (i = 0; s[i] != 0; i++)
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 'a' - 'A';
}

/*
 * FUN_100A4: memory. Copies n bytes from src to dst, both near pointers into DS (forward, so
 * an overlapping copy is safe only with dst below src).
 * Arguments on the stack: dst at [bp+6], src at [bp+8], n at [bp+0Ah]. Returns 0 if n is 0,
 * otherwise nothing useful (AX = DS). Changes AX, CX; the assembly saves ES, SI and DI.
 */
int far FUN_100A4(void *dst, void *src, int n)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    /* ES:DI = DS:dst, DS:SI = src, CX = n; copy the bytes. */
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov si, src
    asm mov cx, n
    asm rep movsb
    asm pop di
    asm pop si
    asm pop es
}

/*
 * FUN_100CC: memory. Lowers each of n bytes of dst to the matching byte of src where that is
 * smaller (unsigned): dst[i] = min(dst[i], src[i]). Both are near pointers into DS.
 * Arguments on the stack: dst at [bp+6], src at [bp+8], n at [bp+0Ah]. Returns 0 if n is 0,
 * otherwise nothing useful. Changes AX, CX; the assembly saves ES, SI and DI.
 */
int far FUN_100CC(char *dst, char *src, int n)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    /* ES:DI = DS:dst, DS:SI = src, CX = n. */
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov si, src
    asm mov cx, n
    /* For each byte: store src's byte over dst's unless dst's is already below it. */
next:
    asm lodsb
    asm cmp es:[di], al
    asm jb keep
    asm stosb
    asm dec di
keep:
    asm inc di
    asm loop next
    asm pop di
    asm pop si
    asm pop es
}

/*
 * FUN_100FD: memory. Sets n bytes at dst, a near pointer into DS, to 0.
 * Arguments on the stack: dst at [bp+6], n at [bp+8]. Returns 0 if n is 0, otherwise nothing
 * useful. Changes AX, CX; the assembly saves ES, SI and DI.
 */
int far FUN_100FD(void *dst, int n)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    /* ES:DI = DS:dst, CX = n; fill with 0. */
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov cx, n
    asm mov al, 0
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
}

/*
 * FUN_10124: memory. Sets n bytes at dst, a near pointer into DS, to value's low byte.
 * Arguments on the stack: dst at [bp+6], n at [bp+8], value at [bp+0Ah]. Returns 0 if n is 0,
 * otherwise nothing useful. Changes AX, CX; the assembly saves ES, SI and DI.
 */
int far FUN_10124(void *dst, int n, int value)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    /* ES:DI = DS:dst, CX = n; fill with AL = value. */
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov cx, n
    asm mov ax, value
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
}

/*
 * FUN_1014C: memory. Deletes row row of a table of rows rows of width bytes at buf (near, in
 * DS): moves the rows after it up by one and clears the last row to 0. When row is the last row
 * it only clears it.
 * Arguments on the stack: row at [bp+6], buf at [bp+8], width at [bp+0Ah], rows at [bp+0Ch].
 * Locals: start, the row's byte offset, and n, the bytes after it. Returns 0 if row lies past
 * the last row, otherwise nothing useful. Changes AX, BX, CX, DX (C convention); the assembly
 * saves ES, SI and DI.
 */
int far FUN_1014C(int row, char *buf, int width, int rows)
{
    int start;
    int n;
    start = width * row;
    n = (rows - row - 1) * width;
    if (n < 0)
        return 0;
    if (n == 0) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push es
        asm push si
        asm push di
        /* ES:DI = DS:buf + (rows - 1) * width, the last row; clear its width bytes. */
        asm mov ax, ds
        asm mov es, ax
        asm mov ax, rows
        asm dec ax
        asm mov bx, width
        asm mul bx
        asm add ax, buf
        asm mov di, ax
        asm mov cx, width
        asm mov al, 0
        asm rep stosb
        asm pop di
        asm pop si
        asm pop es
    } else {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push es
        asm push si
        asm push di
        /* ES:DI = DS:buf + start, the row deleted; SI = the row after it. */
        asm mov ax, ds
        asm mov es, ax
        asm mov di, start
        asm add di, buf
        asm mov si, di
        asm add si, width
        /* Move the n bytes after the row up one row; DI ends at the last row: clear it. */
        asm mov cx, n
        asm rep movsb
        asm mov al, 0
        asm mov cx, width
        asm rep stosb
        asm pop di
        asm pop si
        asm pop es
    }
}

/*
 * FUN_101C2: memory. Deletes row row of a table of rows rows of width bytes at the far pointer
 * buf (segment 0 means DS): moves the rows after it up by one, leaving the last row as it was.
 * Arguments on the stack: row at [bp+6] (kept in BX), buf at [bp+8] (offset) and [bp+0Ah]
 * (segment), width at [bp+0Ch], rows at [bp+0Eh]. Locals: start, the row's byte offset, and n,
 * the bytes after it. Returns 0 if row is the last row or past it, otherwise nothing useful.
 * Changes AX, BX, CX, DX (C convention); the assembly saves DS, ES, SI and DI.
 */
int far FUN_101C2(int row, void far *buf, int width, int rows)
{
    int start;
    int n;
    _BX = row;
    if (((unsigned *)&buf)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        /* A segment of 0 stands for DS. */
        asm mov ax, ds
        asm mov word ptr buf+2, ax
    }
    if (_BX + 1 >= rows)
        return 0;
    start = width * _BX;
    n = (rows - _BX - 1) * width;
    if (n != 0) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push ds
        asm push es
        asm push si
        asm push di
        /* DI = the row deleted, SI = the row after it, CX = n, ES = DS = buf's segment
           (DS last, since the locals are read through SS:BP). */
        asm mov di, start
        asm add di, word ptr buf
        asm mov si, di
        asm add si, width
        asm mov cx, n
        asm mov ax, word ptr buf+2
        asm mov es, ax
        asm mov ds, ax
        /* Move the rows after it up one row. */
        asm rep movsb
        asm pop di
        asm pop si
        asm pop es
        asm pop ds
    }
}

/*
 * FUN_10223: memory. FUN_100CC for far pointers: dst[i] = min(dst[i], src[i]), unsigned, for n
 * bytes; a segment of 0 in either pointer means DS.
 * Arguments on the stack: dst at [bp+6] (offset) and [bp+8] (segment), src at [bp+0Ah] and
 * [bp+0Ch], n at [bp+0Eh]. Returns 0 if n is 0, otherwise nothing useful. Changes AX, BX, CX;
 * the assembly saves DS, ES, SI and DI.
 */
int far FUN_10223(void far *dst, void far *src, int n)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        /* A segment of 0 stands for DS. */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    if (((unsigned *)&src)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr src+2, ax
    }
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* ES:DI = dst, DS:SI = src, CX = n; DS is loaded last, after the arguments are read. */
    asm mov di, word ptr dst
    asm mov si, word ptr src
    asm mov cx, n
    asm mov bx, word ptr src+2
    asm mov ax, word ptr dst+2
    asm mov es, ax
    asm mov ds, bx
    /* For each byte: store src's byte over dst's unless dst's is already below it. */
next:
    asm lodsb
    asm cmp es:[di], al
    asm jb keep
    asm stosb
    asm dec di
keep:
    asm inc di
    asm loop next
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

/*
 * FUN_10272: memory. Sets n bytes at the far pointer dst (segment 0 means DS) to 0.
 * Arguments on the stack: dst at [bp+6] (offset) and [bp+8] (segment), n at [bp+0Ah]. Returns 0
 * if n is 0, otherwise nothing useful. Changes AX, CX; the assembly saves DS, ES, SI and DI.
 */
int far FUN_10272(void far *dst, int n)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        /* A segment of 0 stands for DS. */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* ES:DI = dst, CX = n; fill with 0. */
    asm mov di, word ptr dst
    asm mov cx, n
    asm mov ax, word ptr dst+2
    asm mov es, ax
    asm mov ds, ax
    asm mov al, 0
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

/*
 * FUN_102A9: memory. Sets n bytes at the far pointer dst (segment 0 means DS) to value's low
 * byte. Arguments on the stack: dst at [bp+6] (offset) and [bp+8] (segment), n at [bp+0Ah],
 * value at [bp+0Ch]. Returns 0 if n is 0, otherwise nothing useful. Changes AX, BX, CX; the
 * assembly saves DS, ES, SI and DI.
 */
int far FUN_102A9(void far *dst, int n, int value)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        /* A segment of 0 stands for DS. */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* ES:DI = dst, CX = n; fill with AL = value. */
    asm mov di, word ptr dst
    asm mov cx, n
    asm mov ax, value
    asm mov bx, word ptr dst+2
    asm mov es, bx
    asm mov ds, bx
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

/*
 * FUN_102E1: game logic. Swaps the integers *p1 and *p2. Arguments on the stack: p1 at [bp+6]
 * (kept in SI), p2 at [bp+8] (kept in DI), near pointers into DS. Local temp. Returns nothing.
 * Changes AX (C convention).
 */
void far FUN_102E1(int * p1, int * p2)
{
    register int *a = p1;
    register int *b = p2;
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

/*
 * FUN_10303: memory. Swaps n bytes between a and b, both near pointers into DS.
 * Arguments on the stack: a at [bp+6], b at [bp+8], n at [bp+0Ah] (at least 1). Returns 0 if a
 * and b are the same, otherwise nothing useful. Changes AX, BX, CX; the assembly saves ES, SI
 * and DI.
 */
int far FUN_10303(char *a, char *b, int n)
{
    if (a == b)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    /* DS:SI = a, ES:DI = DS:b, CX = n. */
    asm mov ax, ds
    asm mov es, ax
    asm mov si, a
    asm mov di, b
    asm mov cx, n
    /* For each byte: keep b's in BL, copy a's to b, then BL to a. */
next:
    asm mov bl, es:[di]
    asm movsb
    asm dec si
    asm mov es:[si], bl
    asm inc si
    asm loop next
    asm pop di
    asm pop si
    asm pop es
}

/*
 * FUN_10336: memory. Copies n bytes from the far pointer src to the far pointer dst (segment 0
 * in either means DS), by words when n is even.
 * Arguments on the stack: dst at [bp+6] (offset) and [bp+8] (segment), src at [bp+0Ah] and
 * [bp+0Ch], n at [bp+0Eh]. Returns 0 if n is 0, otherwise nothing useful. Changes AX, BX, CX;
 * the assembly saves DS, ES, SI and DI.
 */
int far FUN_10336(void far *dst, void far *src, unsigned n)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        /* A segment of 0 stands for DS. */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    if (((unsigned *)&src)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr src+2, ax
    }
    if (n & 1) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push ds
        asm push es
        asm push si
        asm push di
        /* Odd count: ES:DI = dst, DS:SI = src, copy n bytes. */
        asm mov ax, word ptr dst+2
        asm mov es, ax
        asm mov di, word ptr dst
        asm mov bx, word ptr src+2
        asm mov si, word ptr src
        asm mov cx, n
        asm mov ds, bx
        asm rep movsb
        asm pop di
        asm pop si
        asm pop es
        asm pop ds
    } else {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push ds
        asm push es
        asm push si
        asm push di
        /* Even count: ES:DI = dst, DS:SI = src, copy n / 2 words. */
        asm mov ax, word ptr dst+2
        asm mov es, ax
        asm mov di, word ptr dst
        asm mov bx, word ptr src+2
        asm mov si, word ptr src
        asm mov cx, n
        asm shr cx, 1
        asm mov ds, bx
        asm rep movsw
        asm pop di
        asm pop si
        asm pop es
        asm pop ds
    }
}

/*
 * FUN_103A4: game logic. Tests bit p1 of the far bit array p2 (bit p1 & 7 of byte p1 >> 3,
 * masks from g_784A). Arguments on the stack: p1 at [bp+6], p2 at [bp+8] (offset) and [bp+0Ah]
 * (segment). Returns AX = 1 if the bit is set, else 0. Changes AX, BX, CX, DX, ES (C
 * convention).
 */
int far FUN_103A4(int p1, char far * p2)
{
    if (p2[p1 >> 3] & g_784A[p1 & 7])
        return 1;
    return 0;
}

/*
 * FUN_103D1: game logic. Sets bit p1 of the far bit array p2. Arguments on the stack: p1 at
 * [bp+6], p2 at [bp+8] (offset) and [bp+0Ah] (segment). Local index: the byte. Returns nothing.
 * Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_103D1(int p1, char far * p2)
{
    int index = p1 >> 3;
    p2[index] = p2[index] | g_784A[p1 & 7];
}

/*
 * FUN_103FE: game logic. Clears bit p1 of the far bit array p2. Arguments on the stack: p1 at
 * [bp+6] (kept in SI as bit), p2 at [bp+8] (offset) and [bp+0Ah] (segment). Local index in DI:
 * the byte. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_103FE(int p1, char far *p2)
{
    register int bit = p1;
    register int index = bit >> 3;
    p2[index] = p2[index] & (255 - g_784A[bit & 7]);
}

/*
 * FUN_10431: game logic. Tests bit bit (bit bit & 7 of byte bit >> 3) of the near bit array
 * bits, in DS. Arguments on the stack: bit at [bp+6], bits at [bp+8]. Local value: the result.
 * Returns AX = 1 if the bit is set, else 0. Changes AX, CX; the assembly saves SI.
 */
int far FUN_10431(int bit, char *bits)
{
    int value;
    /* Assembly: a string move, here a bit read with lodsb (ASSEMBLY.md). */
    asm push si
    asm mov si, bits
    asm mov ax, bit
    asm mov cx, ax
    asm shr ax, 1
    asm shr ax, 1
    asm shr ax, 1
    asm add si, ax
    asm and cx, 7
    asm lodsb
    asm cmp cx, 0
    asm je done
shift:
    asm shr al, 1
    asm loop shift
done:
    asm and ax, 1
    asm mov value, ax
    asm pop si
    return value;
}

/*
 * FUN_10468: game logic. Sets bit bit (bit bit & 7 of byte bit >> 3) of the near bit array
 * bits, in DS. Arguments on the stack: bit at [bp+6], bits at [bp+8]. Returns nothing. Changes
 * AX, BX, CX.
 */
void far FUN_10468(unsigned bit, char *bits)
{
    /* Assembly: a string move, here setting a bit with loop (ASSEMBLY.md). */
    asm mov bx, bits
    asm mov ax, bit
    asm mov cx, ax
    asm shr ax, 1
    asm shr ax, 1
    asm shr ax, 1
    asm add bx, ax
    asm and cx, 7
    asm mov al, 1
    asm cmp cx, 0
    asm je done
shift:
    asm shl al, 1
    asm loop shift
done:
    asm mov cl, [bx]
    asm or al, cl
    asm mov [bx], al
}

/*
 * FUN_10492: game logic. Toggles bit bit (bit bit & 7 of byte bit >> 3) of the near bit array
 * bits, in DS. Arguments on the stack: bit at [bp+6], bits at [bp+8]. Returns nothing. Changes
 * AX, BX, CX.
 */
void far FUN_10492(unsigned bit, unsigned char *bits)
{
    /* Assembly: a string move, here toggling a bit with loop (ASSEMBLY.md). */
    asm mov bx, bits
    asm mov ax, bit
    asm mov cx, ax
    asm shr ax, 1
    asm shr ax, 1
    asm shr ax, 1
    asm add bx, ax
    asm and cx, 7
    asm mov al, 1
    asm cmp cx, 0
    asm je done
shift_bit:
    asm shl al, 1
    asm loop shift_bit
done:
    asm mov cl, byte ptr [bx]
    asm xor al, cl
    asm mov byte ptr [bx], al
}

/*
 * FUN_104BC: game logic. Sets the look of FUN_104D9's dialog: g_785A = a (the boxes' colour),
 * g_785C = b, g_7860 = c and g_785E = d (the text colours given to FUN_0DE88). Arguments on the
 * stack: a at [bp+6], b at [bp+8], c at [bp+0Ah], d at [bp+0Ch]. Returns nothing. Changes AX.
 */
void far FUN_104BC(int a, int b, int c, int d)
{
    g_7860 = c;
    g_785A = a;
    g_785C = b;
    g_785E = d;
}

/*
 * FUN_104D9: game logic. Shows a dialog on a cleared screen: the title in a box, with up to three
 * buttons under it labelled s1, s2 and s3 (an empty string leaves its button out), and waits for
 * a choice through the control table (FUN_1DCC9, FUN_1FC38), redrawing each frame.
 * Arguments on the stack: title at [bp+6], s1, s2, s3 at [bp+8], [bp+0Ah], [bp+0Ch] (near
 * strings in DS), r0 to r3 at [bp+0Eh] to [bp+14h]. Locals: done (never set), h0 to h3, the
 * controls of the whole screen and of the buttons, and key, the control chosen. Returns AX = r1,
 * r2 or r3 for a button, r0 for a click elsewhere or escape (-1). Changes AX, BX, CX, DX, ES (C
 * convention).
 */
int far FUN_104D9(char *title, char *s1, char *s2, char *s3, int r0, int r1, int r2, int r3)
{
    int done;
    int h1;
    int h2;
    int h3;
    int h0;
    int key;

    done = 0;
    h0 = -1000;
    h1 = -1000;
    h2 = -1000;
    h3 = -1000;
    FUN_22515();
    while (done == 0) {
        key = FUN_1FC38();
        if (key == h0 || key == -1) {
            return r0;
        }
        if (key == h1) {
            return r1;
        }
        if (key == h2) {
            return r2;
        }
        if (key == h3) {
            return r3;
        }
        FUN_1278A();
        FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
        FUN_0B7E2(5, 5, 0x13B, 0xC7, g_785A, g_785A, g_785A, g_785A);
        FUN_0B7E2(0x64, 0x5A, 0xDC, 0x6E, g_785A, g_785A, g_785A, g_785A);
        FUN_0DE88(g_7860, g_785E);
        FUN_0CA11(0xA0, 0x62, title);
        FUN_1E9D3();
        if (*s1 != 0) {
            FUN_0B7E2(0x78, 0x82, 0xC8, 0x91, g_785A, g_785A, g_785A, g_785A);
            FUN_0CA11(0xA0, 0x88, s1);
            h1 = FUN_1DCC9(0x78, 0x82, 0xC8, 0x91, "", (int)"NO_HELP");
        }
        if (*s2 != 0) {
            FUN_0B7E2(0x78, 0x96, 0xC8, 0xA5, g_785A, g_785A, g_785A, g_785A);
            FUN_0CA11(0xA0, 0x9C, s2);
            h2 = FUN_1DCC9(0x78, 0x96, 0xC8, 0xA5, "", (int)"NO_HELP");
        }
        if (*s3 != 0) {
            FUN_0B7E2(0x78, 0xAA, 0xC8, 0xB9, g_785A, g_785A, g_785A, g_785A);
            FUN_0CA11(0xA0, 0xB0, s3);
            h3 = FUN_1DCC9(0x78, 0xAA, 0xC8, 0xB9, "", (int)"NO_HELP");
        }
        h0 = FUN_1DCC9(0, 0, 0x13F, 0xC7, "", -1);
        FUN_225C1();
    }
}

/*
 * FUN_10731: game logic. Zooms the screen drawn on the back page in from (x, y): copies the back
 * page into a 320x200 picture (header FUN_13176 at segment page + 1, pixels by FUN_108B9 from
 * page + 2), puts the shown page back on the back page (FUN_127E3) and saves the picture in two
 * 32000-byte halves through g_E5F4 (FUN_0965B). Then for each of steps frames it restores the
 * picture (FUN_095DC), scales it to (i + 1) * 100 / steps percent (FUN_15AE7), draws it on the
 * back page with its top left moved from (x, y) toward (0, 0) and kept on the screen, shows the
 * frame (FUN_225C1) and paces it to one timer tick (FUN_07246, FUN_0726C).
 * Arguments on the stack: x at [bp+6], y at [bp+8], steps at [bp+0Ah], page at [bp+0Ch] (the
 * segment before the picture's). Locals: a, b, the picture's top left; c, d, its bottom right;
 * scale, the percent; seg (SI), the picture's segment; i (DI), the frame. Returns nothing.
 * Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_10731(int x, int y, int steps, int page)
{
    int a, b, c, d, scale;
    register int seg;
    register int i;
    FUN_1E9D3();
    seg = page + 1;
    FUN_13176(320, 200, seg);
    FUN_1278A();
    FUN_108B9(seg + 1);
    FUN_127E3();
    FUN_0965B(0, seg, 0L, 32000, g_E5F4);
    FUN_0965B(0, seg + 2000, 32000L, 32000, g_E5F4);
    for (i = 0; i < steps; i++) {
        FUN_07246();
        FUN_095DC(0, seg, 0L, 32000, g_E5F4);
        FUN_095DC(0, seg + 2000, 32000L, 32000, g_E5F4);
        a = x - (i + 1) * x / steps;
        b = y - (i + 1) * y / steps;
        scale = (i + 1) * 100 / steps;
        c = scale * 32 / 10 + a;
        d = scale * 2 + b;
        if (c > 320) a = 320 - scale * 32 / 10;
        if (d > 200) b = 200 - scale * 2;
        FUN_15AE7(seg, scale, scale);
        FUN_173E7(seg, 0, 1);
        FUN_1278A();
        FUN_152D2(a, b, seg);
        FUN_225C1();
        FUN_0726C(1);
    }
}

/*
 * FUN_108B9: video. Copies the whole planar (unchained) 320x200 screen at segment g_76EC to
 * dst:0 as a picture's pixels, column by column: each column's 200 pixels from top to bottom,
 * then the next column to the right. Column x is in plane x mod 4 at byte x / 4 of each row.
 * Argument on the stack: dst at [bp+6] (segment, 64000 bytes). Returns nothing. Changes AX, BX,
 * CX, DX and the graphics controller's read map (left at plane 3); the assembly saves DS, ES, SI
 * and DI.
 */
void far FUN_108B9(unsigned dst)
{
    /* Assembly: a string move through the VGA read planes (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* ES:DI = dst:0; DS:SI = the screen at offset 0; BX = 320 columns; AH = plane 0. */
    asm mov ax, dst
    asm mov es, ax
    asm mov ax, word ptr g_76EC
    asm mov ds, ax
    asm mov bx, VGA_ROW_BYTES * VGA_PLANES
    asm mov ah, 0
    asm mov si, 0
    asm mov di, 0
column:
    /* Select the column's plane, AH, for reading. */
    asm push si
    asm mov al, GC_READ_MAP
    asm mov dx, GC_INDEX
    asm out dx, al
    asm inc dx
    asm mov al, ah
    asm out dx, al
    /* Copy the column down the screen, one row (80 bytes) per pixel. */
    asm mov cx, VGA_SCREEN_ROWS
row:
    asm lodsb
    asm stosb
    asm add si, VGA_ROW_BYTES - 1
    asm loop row
    /* Next column: the next plane at the same address, or after plane 3 plane 0 one byte on. */
    asm pop si
    asm inc ah
    asm cmp ah, VGA_PLANES
    asm js same
    asm mov ah, 0
    asm inc si
same:
    asm dec bx
    asm jne column
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

