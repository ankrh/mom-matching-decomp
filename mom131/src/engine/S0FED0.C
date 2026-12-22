/*
 * Utilities of Simtex's engine library: the beep and the BIOS keyboard read, the random number
 * generator and its seeding from the BIOS timer, case conversion, byte-block copies, fills and
 * compares in near and far memory, bit arrays, a three-button dialog, and a zoom-in animation of
 * a full screen together with the copy of the screen's planes it starts from.
 *
 * Beep(): beeps the PC speaker through the BIOS teletype bell.
 * Read_Key(): waits for a keystroke and returns it from the BIOS (scan code and character).
 * Short_Pause(): pauses briefly: asks for 30 timer ticks, but the wait gives up after about 4.
 * Clear_Both_Pages(): clears the shown and the back screen page to colour 0, leaving drawing on the back page.
 * Set_Random_Seed(seed): sets the random number generator's state random_seed to seed.
 * Get_Random_Seed(): returns random_seed, to be restored later with Set_Random_Seed.
 * Seed_Random_From_Timer(): seeds random_seed from the BIOS timer tick count.
 * Roll_Die(faces): nine steps of a 32-bit LFSR, the nine bits taken as a word mod faces, plus 1.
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
 * Far_Set_Bit(bit, bits): sets the indexed bit in a far byte array.
 * Far_Clear_Bit(bit, bits): clears the indexed bit in a far byte array.
 * Near_Test_Bit(bit, bits): tests the indexed bit in a near byte array.
 * Near_Set_Bit(bit, bits): sets the indexed bit in a near byte array.
 * Near_Toggle_Bit(bit, bits): toggles the indexed bit in a near byte array.
 * Set_Dialog_Style(box_color, unused_setting, font, color_set): sets the colours and font of Three_Button_Dialog's dialog.
 * Three_Button_Dialog(title, label1, label2, label3, cancel_result, result1, result2, result3): a dialog of up to three buttons under a title; returns result1..result3 for a button, cancel_result for a click elsewhere or escape.
 * Zoom_To_Back_Page(x, y, steps, page): animates a screen image expanding from position (x, y).
 * Copy_Screen_To_Bitmap(dest): copies the planar screen at draw_page_seg to dest as a bitmap's pixels, column by column.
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
 * Pauses briefly: asks for 30 timer ticks from a fresh mark, but Wait_Ticks_After_Mark gives up
 * 4 ticks after the mark, so the pause is about 0.2 seconds.
 */
void far Short_Pause(void)
{
    Mark_Time();
    Wait_Ticks_After_Mark(30);
}

/* Clears the whole 320x200 screen to colour 0 on the shown page and on the back page, where drawing is left. */
void far Clear_Both_Pages(void)
{
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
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
 * Rolls a die of faces sides: returns a random number from 1 to faces, and stops the game with
 * "RND no 0's" if faces is 0.
 */
int far Roll_Die(int faces)
{
    int value;
    int bits;
    if (faces == 0)
        Quit_With_Message("RND no 0's");
    bits = 0;
    /* Assembly: the 32-bit shift register (ASSEMBLY.md). Nine steps of the linear feedback shift
       register random_seed (feedback = state bits 0, 1, 2, 4, 6 and 31 xored, shifted in at bit 31),
       the nine feedback bits collected into bits, first highest; a state of 0 is reset to 30BEh. */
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
    /* Through a local, not returned directly: the game's code stores it first. */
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
 * Sets bit number bit of the far bit array bits (mask bit_masks[bit & 7] of byte bit >> 3):
 * a city known to a wizard, a road connection, a lair flag, a visible square.
 */
void far Far_Set_Bit(int bit, char far *bits)
{
    int index = bit >> 3;
    /* Written out, not |=: the compiler then reads the byte back for the bytes the game has. */
    bits[index] = bits[index] | bit_masks[bit & 7];
}

/* Clears bit number bit of the far bit array bits: a square no longer visible. */
void far Far_Clear_Bit(int bit_number, char far *bits)
{
    /* A register copy, not a register parameter: the game has bit in SI and index in DI. */
    register int bit = bit_number;
    register int index = bit >> 3;
    bits[index] = bits[index] & (255 - bit_masks[bit & 7]);
}

/*
 * Returns 1 if bit number bit of the near bit array bits is set (bit bit & 7 of byte bit >> 3),
 * else 0.
 */
int far Near_Test_Bit(unsigned bit, char *bits)
{
    int is_set;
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
    asm mov is_set, ax
    asm pop si
    return is_set;
}

/* Sets bit number bit of the near bit array bits (bit bit & 7 of byte bit >> 3). */
void far Near_Set_Bit(unsigned bit, char *bits)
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

/* Toggles bit number bit of the near bit array bits (bit bit & 7 of byte bit >> 3). */
void far Near_Toggle_Bit(unsigned bit, unsigned char *bits)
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
 * Sets the look of Three_Button_Dialog's dialog: the boxes' colour, its font and the colour set given to
 * Set_Font. unused_setting goes to g_785C, which nothing reads.
 */
void far Set_Dialog_Style(int box_color, int unused_setting, int font, int color_set)
{
    dialog_font = font;
    dialog_box_color = box_color;
    g_785C = unused_setting;
    dialog_color_set = color_set;
}

/*
 * Shows a dialog of up to three buttons, labelled label1 to label3 (an empty label leaves its
 * button out), under a boxed title on a cleared screen; nothing in the game calls it. Returns
 * result1 to result3 for a button, cancel_result for a click elsewhere or escape.
 */
int far Three_Button_Dialog(char *title, char *label1, char *label2, char *label3, int cancel_result, int result1,
                  int result2, int result3)
{
    int done;
    int button1;
    int button2;
    int button3;
    int screen_area;
    int input;

    done = 0;
    screen_area = -1000;
    button1 = -1000;
    button2 = -1000;
    button3 = -1000;
    Disable_Redraw_Routine();
    /* done is never set: the loop ends only by a return. */
    while (done == 0) {
        input = Get_Input();
        if (input == screen_area || input == -1) {
            return cancel_result;
        }
        if (input == button1) {
            return result1;
        }
        if (input == button2) {
            return result2;
        }
        if (input == button3) {
            return result3;
        }
        Set_Draw_To_Back_Page();
        VGA_Fill_Rectangle(0, 0, 319, 199, 0);
        Draw_Double_Outline(5, 5, 315, 199, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
        Draw_Double_Outline(100, 90, 220, 110, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
        Set_Font(dialog_font, dialog_color_set);
        Draw_String_Centered(160, 98, title);
        Clear_Controls();
        /* Each button's help entry is the address of the string "NO_HELP" rather than -1 (none);
           nothing reads a control's help entry, so it makes no difference. */
        if (*label1 != 0) {
            Draw_Double_Outline(120, 130, 200, 145, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
            Draw_String_Centered(160, 136, label1);
            button1 = Add_Click_Area(120, 130, 200, 145, "", (int)"NO_HELP");
        }
        if (*label2 != 0) {
            Draw_Double_Outline(120, 150, 200, 165, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
            Draw_String_Centered(160, 156, label2);
            button2 = Add_Click_Area(120, 150, 200, 165, "", (int)"NO_HELP");
        }
        if (*label3 != 0) {
            Draw_Double_Outline(120, 170, 200, 185, dialog_box_color, dialog_box_color, dialog_box_color, dialog_box_color);
            Draw_String_Centered(160, 176, label3);
            button3 = Add_Click_Area(120, 170, 200, 185, "", (int)"NO_HELP");
        }
        screen_area = Add_Click_Area(0, 0, 319, 199, "", -1);
        Draw_Controls_And_Flip();
    }
}

/*
 * Shows the screen drawn on the back page by zooming it in from (x, y) to full size over steps
 * frames of one tick each; the picture is built in free memory one paragraph after work_seg.
 */
void far Zoom_To_Back_Page(int x, int y, int steps, unsigned work_seg)
{
    int left, top, right, bottom, percent;
    register unsigned picture_seg;
    register int frame;
    Clear_Controls();
    picture_seg = work_seg + 1;
    Create_Blank_Bitmap(320, 200, picture_seg);
    Set_Draw_To_Back_Page();
    Copy_Screen_To_Bitmap(picture_seg + 1);
    Copy_Shown_Page_To_Back_Page();
    /* Saves the full-size picture in two 32000-byte halves, since each frame scales it down in place. */
    EMM_Write(0, picture_seg, 0L, 32000, vga_file_handle);
    EMM_Write(0, picture_seg + 2000, 32000L, 32000, vga_file_handle);
    for (frame = 0; frame < steps; frame++) {
        Mark_Time();
        EMM_Read(0, picture_seg, 0L, 32000, vga_file_handle);
        EMM_Read(0, picture_seg + 2000, 32000L, 32000, vga_file_handle);
        /* The top left moves from (x, y) to (0, 0) as the picture grows to 100 percent. */
        left = x - (frame + 1) * x / steps;
        top = y - (frame + 1) * y / steps;
        percent = (frame + 1) * 100 / steps;
        right = percent * 32 / 10 + left;
        bottom = percent * 2 + top;
        if (right > 320) left = 320 - percent * 32 / 10;
        if (bottom > 200) top = 200 - percent * 2;
        Scale_Bitmap(picture_seg, percent, percent);
        Replace_Bitmap_Color(picture_seg, 0, 1);
        Set_Draw_To_Back_Page();
        Draw_Bitmap(left, top, picture_seg);
        Draw_Controls_And_Flip();
        Wait_Ticks_After_Mark(1);
    }
}

/*
 * Copies the whole planar (unchained) 320x200 screen being drawn, at draw_page_seg, to the
 * segment dest as a bitmap's 64000 pixels, column by column: each column's 200 pixels from top
 * to bottom, then the next column to the right. Column x is in plane x mod 4 at byte x / 4 of
 * each row. Leaves the graphics controller's read map at plane 3.
 */
void far Copy_Screen_To_Bitmap(unsigned dest)
{
    /* Assembly: a string move through the VGA read planes (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* ES:DI = dest:0; DS:SI = the screen at offset 0; BX = 320 columns; AH = plane 0. */
    asm mov ax, dest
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

