/*
 * Utilities of Simtex's engine library: the beep and the BIOS keyboard read, the random number
 * generator and its seeding from the BIOS timer, case conversion, byte-block copies, fills and
 * compares in near and far memory, bit arrays, a three-button dialog, and a zoom-in animation of
 * a full screen together with the copy of the screen's planes it starts from.
 *
 * Beep(): beeps the PC speaker through the BIOS teletype bell.
 * Read_Key(): waits for a keystroke and returns it from the BIOS (scan code and character).
 * FUN_0FEF3(): calls Mark_Time, then Wait_Ticks_After_Mark with 30.
 * FUN_0FF07(): calls Set_Draw_To_Shown_Page and Set_Draw_To_Back_Page, after each filling the full 320x200 screen with VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0).
 * Set_Random_Seed(seed): sets the random number generator's state random_seed to seed.
 * Get_Random_Seed(): returns random_seed, to be restored later with Set_Random_Seed.
 * Seed_Random_From_Timer(): seeds random_seed from the BIOS timer tick count.
 * FUN_0FFA8(faces): nine steps of a 32-bit LFSR, the nine bits taken as a word mod faces, plus 1.
 * String_To_Upper(str): upper-cases a string in place, ASCII letters only.
 * String_To_Lower(str): lower-cases a string in place, ASCII letters only.
 * Near_Copy(dst, src, n): copies n bytes in DS.
 * Near_Min_Bytes(dst, src, n): lowers each of n bytes of dst to src's where that is smaller, in DS.
 * Near_Clear(dst, n): clears n bytes in DS.
 * Near_Fill(dst, n, value): fills n bytes in DS with value.
 * Near_Delete_Record(idx, table, record_size, count): deletes record idx of a table in DS, clearing the last.
 * Far_Delete_Record(idx, table, record_size, count): deletes record idx of a far table.
 * Far_Min_Bytes(dst, src, n): Near_Min_Bytes for far pointers.
 * Far_Clear(dst, n): clears n far bytes.
 * Far_Fill(dst, n, value): fills n far bytes with value.
 * Swap_Ints(a, b): swaps the integers pointed to by a and b.
 * Near_Swap(a, b, n): swaps n bytes between a and b in DS.
 * Far_Copy(dst, src, n): copies n far bytes, by words when n is even.
 * Far_Test_Bit(bit, bits): tests the indexed bit in a far byte array.
 * FUN_103D1(bit, bits): sets the indexed bit in a far byte array.
 * FUN_103FE(bit, bits): clears the indexed bit in a far byte array.
 * FUN_10431(bit, bits): tests the indexed bit in a near byte array.
 * FUN_10468(bit, bits): sets the indexed bit in a near byte array.
 * FUN_10492(bit, bits): toggles the indexed bit in a near byte array.
 * FUN_104BC(a, b, c, d): stores four parameters in dialog_box_color through dialog_font.
 * FUN_104D9(title, s1, s2, s3, r0, r1, r2, r3): a dialog of up to three buttons under a title; returns r1..r3 for a button, r0 for a click elsewhere or escape.
 * FUN_10731(x, y, steps, page): animates a screen image expanding from position (x, y).
 * FUN_108B9(dst): copies the planar screen at draw_page_seg to dst as a picture, column by column.
 */
#include "MOM.H"

#include "HARDWARE.H"

unsigned long random_seed = 0x35683568;
int bit_masks[8] = {1, 2, 4, 8, 16, 32, 64, 128};
int dialog_box_color = 100;
int g_785C = 50;
int dialog_color_set = 0;
int dialog_font = 0;

/* Beeps the PC speaker by writing the bell character through the BIOS teletype, on page 0. */
void far Beep(void)
{
    /* Assembly: BIOS interrupt and inline assembler's xor encoding (ASSEMBLY.md). */
    /* BIOS teletype output of BEL, page BH = 0 (colour BL = 0). */
    asm xor bx, bx
    asm mov ax, VIDEO_TELETYPE * 256 + ASCII_BEL
    asm int INT_VIDEO
}

/*
 * Waits for a keystroke and returns it from the BIOS: the scan code in the high byte, the
 * character in the low (0 for a key such as a cursor key). No return statement: the BIOS
 * leaves it in AX.
 */
int far Read_Key(void)
{
    /* Assembly: BIOS interrupt (ASSEMBLY.md). */
    /* BIOS: wait for a key and read it into AX. */
    asm mov ah, KEYBOARD_READ
    asm int INT_KEYBOARD
}

/*
 * FUN_0FEF3: game logic. Takes the timer mark (Mark_Time) and asks Wait_Ticks_After_Mark to wait 30 ticks
 * from it; Wait_Ticks_After_Mark gives up 4 ticks after the mark, so the pause is about 0.2 seconds.
 * No arguments. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0FEF3(void)
{
    Mark_Time();
    Wait_Ticks_After_Mark(30);
}

/*
 * FUN_0FF07: game logic. Clears both screen pages to colour 0: points drawing at the shown page
 * (Set_Draw_To_Shown_Page) and fills the whole 320x200 screen (VGA_Fill_Rectangle), then the same for the back page
 * (Set_Draw_To_Back_Page), where drawing is left pointing. No arguments. Returns nothing. Changes AX, BX, CX,
 * DX, ES (C convention).
 */
void far FUN_0FF07(void)
{
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
}

/* Sets the random number generator's state random_seed to seed, so that a run of rolls can be repeated. */
void far Set_Random_Seed(long seed)
{
    /* Word by word: the compiler's long assignment stores the words in another order. */
    ((unsigned *)&random_seed)[0] = ((unsigned *)&seed)[0];
    ((unsigned *)&random_seed)[1] = ((unsigned *)&seed)[1];
}

/* Returns the random number generator's state random_seed, to be restored later with Set_Random_Seed. */
long far Get_Random_Seed(void)
{
    long seed;
    /* Built from its two words: the compiler's long load gives other code. */
    seed = ((unsigned long)((unsigned *)&random_seed)[1] << 16) + ((unsigned *)&random_seed)[0];
    return seed;
}

/*
 * Seeds the random number generator: random_seed = the BIOS timer's tick count (ticks since
 * midnight, 18.2 a second), read from the BIOS data area.
 */
void far Seed_Random_From_Timer(void)
{
    unsigned ticks_low, ticks_high;
    /* Assembly: ES saved around a far access (ASSEMBLY.md). */
    asm push es
    /* Point ES at the BIOS data area and read the 32-bit tick count. */
    asm mov ax, LOW_MEM_SEGMENT
    asm mov es, ax
    asm mov ax, es:[BIOS_TICKS_LO]
    asm mov ticks_low, ax
    asm mov ax, es:[BIOS_TICKS_HI]
    asm mov ticks_high, ax
    asm pop es
    /* The count becomes the generator's state. */
    ((unsigned *)&random_seed)[0] = ticks_low;
    ((unsigned *)&random_seed)[1] = ticks_high;
}

/*
 * FUN_0FFA8: game logic. Rolls a die: returns 1 to faces. Steps the 32-bit linear feedback shift
 * register random_seed nine times (feedback bit = state bits 0, 1, 2, 4, 6 and 31 xored, shifted in at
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
    asm mov si, word ptr random_seed
    asm mov di, word ptr random_seed+2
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
    asm mov word ptr random_seed, si
    asm mov word ptr random_seed+2, di
    asm pop di
    asm pop si
    value = bits % faces + 1;
    return value;
}

/* Upper-cases the string str in place, ASCII letters only. */
void far String_To_Upper(char *str)
{
    int i;
    for (i = 0; str[i] != 0; i++)
        if (str[i] >= 'a' && str[i] <= 'z')
            str[i] += 'A' - 'a';
}
/* Lower-cases the string str in place, ASCII letters only. */
void far String_To_Lower(char *str)
{
    int i;
    for (i = 0; str[i] != 0; i++)
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] += 'a' - 'A';
}

/*
 * Copies n bytes from src to dst in DS, forward, so an overlapping copy is safe only with dst
 * below src. Returns 0 if n is 0, otherwise nothing useful (no return statement).
 */
int far Near_Copy(void *dst, void *src, int n)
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
 * dst[i] = min(dst[i], src[i]), unsigned, for n bytes in DS. Returns 0 if n is 0, otherwise
 * nothing useful (no return statement).
 */
int far Near_Min_Bytes(unsigned char *dst, unsigned char *src, int n)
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

/* Clears n bytes at dst in DS. Returns 0 if n is 0, otherwise nothing useful. */
int far Near_Clear(void *dst, int n)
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

/* Fills n bytes at dst in DS with value's low byte. Returns 0 if n is 0, otherwise nothing useful. */
int far Near_Fill(void *dst, int n, int value)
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
 * Deletes record idx of the count records of record_size bytes in table (in DS): moves the
 * records after it up one and clears the last. Returns 0 if idx lies past the last record.
 */
int far Near_Delete_Record(int idx, char *table, int record_size, int count)
{
    int record_offset;
    int bytes_after;
    record_offset = record_size * idx;
    bytes_after = (count - idx - 1) * record_size;
    if (bytes_after < 0)
        return 0;
    if (bytes_after == 0) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push es
        asm push si
        asm push di
        /* ES:DI = DS:table + (count - 1) * record_size, the last record; clear it. */
        asm mov ax, ds
        asm mov es, ax
        asm mov ax, count
        asm dec ax
        asm mov bx, record_size
        asm mul bx
        asm add ax, table
        asm mov di, ax
        asm mov cx, record_size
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
        /* ES:DI = DS:table + record_offset, the record deleted; SI = the record after it. */
        asm mov ax, ds
        asm mov es, ax
        asm mov di, record_offset
        asm add di, table
        asm mov si, di
        asm add si, record_size
        /* Move the records after it up one; DI ends at the last record: clear it. */
        asm mov cx, bytes_after
        asm rep movsb
        asm mov al, 0
        asm mov cx, record_size
        asm rep stosb
        asm pop di
        asm pop si
        asm pop es
    }
}

/*
 * Deletes record idx of the count records of record_size bytes in the far table (segment 0
 * means DS), moving the records after it up one; the last stays as it was. Returns 0 if idx is
 * the last record or past it.
 */
int far Far_Delete_Record(int idx, void far *table, int record_size, int count)
{
    int record_offset;
    int bytes_after;
    _BX = idx;  /* idx is kept in BX in the original */
    if (((unsigned *)&table)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        /* A segment of 0 stands for DS. */
        asm mov ax, ds
        asm mov word ptr table+2, ax
    }
    if (_BX + 1 >= count)
        return 0;
    record_offset = record_size * _BX;
    bytes_after = (count - _BX - 1) * record_size;
    if (bytes_after != 0) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push ds
        asm push es
        asm push si
        asm push di
        /* DI = the record deleted, SI = the record after it, ES = DS = table's segment
           (DS last, since the locals are read through SS:BP). */
        asm mov di, record_offset
        asm add di, word ptr table
        asm mov si, di
        asm add si, record_size
        asm mov cx, bytes_after
        asm mov ax, word ptr table+2
        asm mov es, ax
        asm mov ds, ax
        /* Move the records after it up one. */
        asm rep movsb
        asm pop di
        asm pop si
        asm pop es
        asm pop ds
    }
}

/*
 * Near_Min_Bytes for far pointers: dst[i] = min(dst[i], src[i]), unsigned, for n bytes; a segment of
 * 0 in either pointer means DS. Merges a layer of movement costs into path_map. Returns 0 if n
 * is 0.
 */
int far Far_Min_Bytes(void far *dst, void far *src, int n)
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

/* Clears n bytes at the far pointer dst (segment 0 means DS). Returns 0 if n is 0. */
int far Far_Clear(void far *dst, int n)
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
 * Fills n bytes at the far pointer dst (segment 0 means DS) with value's low byte. Returns 0 if
 * n is 0.
 */
int far Far_Fill(void far *dst, int n, int value)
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

/* Swaps the integers *a and *b, as when ordering two corners of a rectangle. */
void far Swap_Ints(int *a, int *b)
{
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

/*
 * Swaps n bytes (at least 1) between a and b in DS, as two neighbouring records of a list.
 * Returns 0 if a and b are the same, otherwise nothing useful.
 */
int far Near_Swap(char *a, char *b, int n)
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
 * Copies n bytes from the far pointer src to the far pointer dst (segment 0 in either means DS),
 * by words when n is even. Returns 0 if n is 0, otherwise nothing useful.
 */
int far Far_Copy(void far *dst, void far *src, unsigned n)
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
 * Returns 1 if bit number bit of the far bit array bits is set (mask bit_masks[bit & 7] of byte
 * bit >> 3), else 0: a city known to a wizard, a road connection, a lair flag, a visible square.
 */
int far Far_Test_Bit(int bit, char far *bits)
{
    if (bits[bit >> 3] & bit_masks[bit & 7])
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
    p2[index] = p2[index] | bit_masks[p1 & 7];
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
    p2[index] = p2[index] & (255 - bit_masks[bit & 7]);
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
 * FUN_104BC: game logic. Sets the look of FUN_104D9's dialog: dialog_box_color = a (the boxes' colour),
 * g_785C = b, dialog_font = c and dialog_color_set = d (the text colours given to Set_Font). Arguments on the
 * stack: a at [bp+6], b at [bp+8], c at [bp+0Ah], d at [bp+0Ch]. Returns nothing. Changes AX.
 */
void far FUN_104BC(int a, int b, int c, int d)
{
    dialog_font = c;
    dialog_box_color = a;
    g_785C = b;
    dialog_color_set = d;
}

/*
 * FUN_104D9: game logic. Shows a dialog on a cleared screen: the title in a box, with up to three
 * buttons under it labelled s1, s2 and s3 (an empty string leaves its button out), and waits for
 * a choice through the control table (Add_Click_Area, FUN_1FC38), redrawing each frame.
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
    Disable_Redraw_Routine();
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
        Set_Draw_To_Back_Page();
        VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
        Draw_Double_Outline(5, 5, 0x13B, 0xC7, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
        Draw_Double_Outline(0x64, 0x5A, 0xDC, 0x6E, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
        Set_Font(dialog_font, dialog_color_set);
        Draw_String_Centered(0xA0, 0x62, title);
        Clear_Controls();
        if (*s1 != 0) {
            Draw_Double_Outline(0x78, 0x82, 0xC8, 0x91, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
            Draw_String_Centered(0xA0, 0x88, s1);
            h1 = Add_Click_Area(0x78, 0x82, 0xC8, 0x91, "", (int)"NO_HELP");
        }
        if (*s2 != 0) {
            Draw_Double_Outline(0x78, 0x96, 0xC8, 0xA5, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
            Draw_String_Centered(0xA0, 0x9C, s2);
            h2 = Add_Click_Area(0x78, 0x96, 0xC8, 0xA5, "", (int)"NO_HELP");
        }
        if (*s3 != 0) {
            Draw_Double_Outline(0x78, 0xAA, 0xC8, 0xB9, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
            Draw_String_Centered(0xA0, 0xB0, s3);
            h3 = Add_Click_Area(0x78, 0xAA, 0xC8, 0xB9, "", (int)"NO_HELP");
        }
        h0 = Add_Click_Area(0, 0, 0x13F, 0xC7, "", -1);
        FUN_225C1();
    }
}

/*
 * FUN_10731: game logic. Zooms the screen drawn on the back page in from (x, y): copies the back
 * page into a 320x200 picture (header FUN_13176 at segment page + 1, pixels by FUN_108B9 from
 * page + 2), puts the shown page back on the back page (FUN_127E3) and saves the picture in two
 * 32000-byte halves through vga_file_handle (EMM_Write). Then for each of steps frames it restores the
 * picture (EMM_Read), scales it to (i + 1) * 100 / steps percent (FUN_15AE7), draws it on the
 * back page with its top left moved from (x, y) toward (0, 0) and kept on the screen, shows the
 * frame (FUN_225C1) and paces it to one timer tick (Mark_Time, Wait_Ticks_After_Mark).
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
    Clear_Controls();
    seg = page + 1;
    FUN_13176(320, 200, seg);
    Set_Draw_To_Back_Page();
    FUN_108B9(seg + 1);
    FUN_127E3();
    EMM_Write(0, seg, 0L, 32000, vga_file_handle);
    EMM_Write(0, seg + 2000, 32000L, 32000, vga_file_handle);
    for (i = 0; i < steps; i++) {
        Mark_Time();
        EMM_Read(0, seg, 0L, 32000, vga_file_handle);
        EMM_Read(0, seg + 2000, 32000L, 32000, vga_file_handle);
        a = x - (i + 1) * x / steps;
        b = y - (i + 1) * y / steps;
        scale = (i + 1) * 100 / steps;
        c = scale * 32 / 10 + a;
        d = scale * 2 + b;
        if (c > 320) a = 320 - scale * 32 / 10;
        if (d > 200) b = 200 - scale * 2;
        FUN_15AE7(seg, scale, scale);
        Replace_Bitmap_Color(seg, 0, 1);
        Set_Draw_To_Back_Page();
        FUN_152D2(a, b, seg);
        FUN_225C1();
        Wait_Ticks_After_Mark(1);
    }
}

/*
 * FUN_108B9: video. Copies the whole planar (unchained) 320x200 screen at segment draw_page_seg to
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
    asm mov ax, word ptr draw_page_seg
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

