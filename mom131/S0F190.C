/*
 * The palette: the shadow copy of the VGA DAC that the game draws with, its colour-remap tables,
 * and colour cycling.
 *
 * The shadow palette lives in segment g_E7E8: 300h bytes of red, green, blue (0-63 each) for the
 * 256 DAC entries, then one flag byte per entry, 1 where the entry has changed since the DAC was
 * last loaded (g_E7E0 = g_E7E8 + 30h addresses the flags from offset 0). FUN_0F818 (0xF7E0)
 * writes the flagged entries to the DAC during vertical retrace and clears the flags, so most
 * routines here only change the shadow and flag what they changed. g_E7E6 holds a saved copy of
 * the 300h colour bytes.
 *
 * FUN_0F19E: loads palette data, marks changed colors, and updates the selected range.
 * FUN_0F280: calls FUN_0FBF9 with entry 0 and values 0, 0, 0, 0x32.
 * FUN_0F29D: calls FUN_0FBF9(0, 0, 0, 0, 0x32), then for i = 1..23 FUN_0FBF9(i, ...) with the four
 *   words FUN_07A29(g_E7E2, 4*i + 0..3).
 * FUN_0F31B: same as FUN_0F29D for entries first..last only (swapped into order, entry 0 set to 0x32).
 * FUN_0F3BB: calls FUN_07A68(g_E7E0, i, 1) for each index from first through last.
 * FUN_0F3DE: calls FUN_07A68(g_E7E0, i, 0) for each index from first through last.
 * FUN_0F400: zeroes the 3-byte palette entries first..last in segment g_E7E8 with rep stosb.
 * FUN_0F435: copies 0x300 bytes from segment g_E7E8 to segment g_E7E6.
 * FUN_0F454: copies 0x300 bytes from segment g_E7E6 to g_E7E8 and updates all palette entries.
 * FUN_0F480: copies palette entries from a data buffer and marks the copied range for update.
 * FUN_0F4C8: sets g_7844 to -1.
 * FUN_0F4D3: sets DAC color to a point g_E85E along the gradient r1,g1,b1..r2,g2,b2 (int 10h), then steps it.
 * FUN_0F69F: moves g_E85E between two bounds, reversing direction at each bound.
 * FUN_0F733: fills a palette range with a linear RGB gradient and marks it for update.
 */
#include "MOM.H"

/*
 * HARDWARE.INC's numbers that this file's inline assembly uses, under the same names. Borland's
 * built-in assembler cannot INCLUDE a TASM file, but the C preprocessor expands these in asm
 * statements; keep them equal to HARDWARE.INC's.
 */
#define INT_VIDEO               0x10    /* BIOS video services */
#define VIDEO_PALETTE           0x10    /* palette and DAC services: subfunction in AL */
#define VIDEO_SET_DAC_REG       0x10    /* set DAC entry BX to red DH, green CH, blue CL */
#define DAC_BYTES               0x300   /* the whole palette: 256 entries of red, green, blue */

int g_E85C;
int g_E85E;
int g_7844 = -1;

/*
 * FUN_0F19E: palette. Loads palette p, entry p + 2 of the LBX file named in g_E7EA, into the block
 * at segment g_E7FE, and copies its colours first..last (all 256 if first is -1) into the shadow
 * palette, flagging each entry whose red, green or blue changes.
 * The loaded entry (segment g_E7FC) holds the 300h colour bytes, then from paragraph 30h on the
 * tables g_E828, g_E826 and g_E824, and from paragraph 150h the remap specifications g_E7E2.
 * Arguments on the stack: p at [bp+6], first at [bp+8], last at [bp+0Ah]. Locals start and
 * count: the first entry and the number of entries. Returns nothing. Changes AX, BX, CX, DX
 * (C convention); the assembly saves SI, DI, ES and DS.
 */
void far FUN_0F19E(int p, int first, int last)
{
    int count, start;
    /* Load the entry and point the tables that follow its colours. */
    g_E7FC = FUN_08266(g_E7EA, p + 2, g_E7FE);
    g_E828 = g_E7FC + 0x30;
    g_E826 = g_E828 + 0x10;
    g_E824 = g_E826 + 0x10;
    g_E7E2 = g_E824 + 0x100;
    if (first == -1) { start = 0; count = 0x100; }
    else { start = first; count = last - first + 1; }
    /* Assembly: DS switched, with string moves (ASSEMBLY.md). */
    asm push si
    asm push di
    asm push es
    asm push ds
    /* SI = DI = start * 3, the entry's colours; BX = its changed flag after the colours. */
    asm mov di, start
    asm mov bx, di
    asm add bx, DAC_BYTES
    asm mov ax, di
    asm shl di, 1
    asm add di, ax
    asm mov si, di
    asm mov cx, count
    /* Source DS = the loaded palette, destination ES = the shadow palette; both segments are
       read from DGROUP before DS changes. */
    asm mov ax, g_E7FC
    asm mov dx, g_E7E8
    asm mov ds, ax
    asm mov es, dx
    /* For each entry, copy red, green and blue, flagging the entry if any of them differs. */
copy_loop:
    asm lodsb
    asm cmp al, es:[di]
    asm je same1
    asm mov byte ptr es:[bx], 1
same1:
    asm stosb
    asm lodsb
    asm cmp al, es:[di]
    asm je same2
    asm mov byte ptr es:[bx], 1
same2:
    asm stosb
    asm lodsb
    asm cmp al, es:[di]
    asm je same3
    asm mov byte ptr es:[bx], 1
same3:
    asm stosb
    asm inc bx
    asm loop copy_loop
    asm pop ds
    asm pop es
    asm pop di
    asm pop si
    /* Rebuild the font colours from the new tables, then flag the whole range for the DAC
       anyway. */
    FUN_0DE88(0, 0);
    if (first == -1) FUN_0F3BB(0, 255);
    else FUN_0F3BB(first, last);
}

/*
 * FUN_0F280: game logic. Builds colour-remap table 0 (FUN_0FBF9 at 0xF7E0, tables in segment
 * g_E7E4) as the palette shaded 50% toward black. No arguments. Returns nothing. Changes AX, BX,
 * CX, DX, ES (C convention).
 */
void far FUN_0F280(void)
{
    FUN_0FBF9(0, 0, 0, 0, 0x32);
}

/*
 * FUN_0F29D: game logic. Builds all 24 colour-remap tables: table 0 shaded 50% toward black,
 * tables 1-23 tinted by the four bytes (red, green, blue, percent) of each in the loaded
 * palette's specifications at segment g_E7E2. No arguments. Returns nothing. Changes AX, BX, CX,
 * DX, ES (C convention).
 */
void far FUN_0F29D(void)
{
    int i;
    int j;

    FUN_0FBF9(0, 0, 0, 0, 0x32);
    for (i = 1; i < 24; i++) {
        j = i * 4;
        FUN_0FBF9(i, FUN_07A29(g_E7E2, j), FUN_07A29(g_E7E2, j + 1),
                  FUN_07A29(g_E7E2, j + 2), FUN_07A29(g_E7E2, j + 3));
    }
}

/*
 * FUN_0F31B: game logic. Builds colour-remap tables first..last as FUN_0F29D does, swapping the
 * bounds into order. Arguments on the stack: first at [bp+6], last at [bp+8]. Returns nothing.
 * Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0F31B(int first, int last)
{
    int i;
    int j;

    if (last < first) {
        FUN_102E1(&first, &last);
    }
    if (first == 0) {
        FUN_0FBF9(0, 0, 0, 0, 0x32);
        first = 1;
    }
    for (i = first; i <= last; i++) {
        j = i * 4;
        FUN_0FBF9(i, FUN_07A29(g_E7E2, j), FUN_07A29(g_E7E2, j + 1),
                  FUN_07A29(g_E7E2, j + 2), FUN_07A29(g_E7E2, j + 3));
    }
}

/*
 * FUN_0F3BB: palette. Flags shadow palette entries first..last as changed, so that FUN_0F818
 * writes them to the DAC at the next retrace. Arguments on the stack: first at [bp+6], last at
 * [bp+8]. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0F3BB(int first, int last)
{
    int i;
    for (i = first; i <= last; i++)
        FUN_07A68(g_E7E0, i, 1);
}

/*
 * FUN_0F3DE: palette. Clears the changed flags of shadow palette entries first..last, so that
 * FUN_0F818 leaves those DAC entries as they are. Arguments on the stack: first at [bp+6], last at
 * [bp+8]. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0F3DE(int first, int last)
{
    int i;
    for (i = first; i <= last; i++)
        FUN_07A68(g_E7E0, i, 0);
}

/*
 * FUN_0F400: palette. Sets shadow palette entries first..last to black (0, 0, 0) without flagging
 * them. Arguments on the stack: first at [bp+6], last at [bp+8]. Local count: the number of
 * entries. Returns nothing. Changes AX, CX (C convention); the assembly saves ES and DI.
 */
void far FUN_0F400(int first, int last)
{
    int count;
    count = last - first + 1;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push di
    /* CX = count * 3 bytes from ES:DI = g_E7E8:first * 3, filled with 0. */
    asm mov cx, count
    asm mov ax, cx
    asm shl cx, 1
    asm add cx, ax
    asm mov di, first
    asm mov ax, di
    asm shl di, 1
    asm add di, ax
    asm mov ax, g_E7E8
    asm mov es, ax
    asm mov al, 0
    asm rep stosb
    asm pop di
    asm pop es
}

/*
 * FUN_0F435: palette. Saves the shadow palette's 300h colour bytes (g_E7E8) in g_E7E6.
 * No arguments. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0F435(void)
{
    FUN_10336((void _seg *)g_E7E6 + (void near *)0,
              (void _seg *)g_E7E8 + (void near *)0, 0x300);
}

/*
 * FUN_0F454: palette. Restores the shadow palette's colours from the copy FUN_0F435 saved in
 * g_E7E6 and flags all 256 entries for the DAC. No arguments. Returns nothing. Changes AX, BX,
 * CX, DX, ES (C convention).
 */
void far FUN_0F454(void)
{
    FUN_10336((void _seg *)g_E7E8 + (void near *)0,
              (void _seg *)g_E7E6 + (void near *)0, 0x300);
    FUN_0F3BB(0, 255);
}

/*
 * FUN_0F480: palette. Copies count entries (3 bytes each: red, green, blue) from source into the
 * shadow palette from entry first on, and flags them for the DAC.
 * Arguments on the stack: first at [bp+6] (kept in SI), count at [bp+8] (kept in DI), source at
 * [bp+0Ah] (near pointer into DS). Local data_seg: DS, for the far source pointer. Returns
 * nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0F480(register int first, register int count, void *source)
{
    int data_seg;
    /* Assembly: DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    FUN_10336((void _seg *)g_E7E8 + (void near *)(first * 3),
              (void _seg *)data_seg + (void near *)source, count * 3);
    FUN_0F3BB(first, first + count - 1);
}

/*
 * FUN_0F4C8: game logic. Restarts colour cycling: the next FUN_0F4D3 starts from the first colour
 * of its gradient (g_7844 = -1). No arguments. Returns nothing. Changes nothing but g_7844.
 */
void far FUN_0F4C8(void)
{
    g_7844 = -1;
}

/*
 * FUN_0F4D3: video, palette. Cycles one DAC entry along a colour gradient: sets DAC entry color,
 * straight through the BIOS rather than the shadow palette, to the colour at position g_E85E on
 * the line from (r1, g1, b1) to (r2, g2, b2), then moves g_E85E on by step (FUN_0F69F), back and
 * forth between the ends. Position is measured along the component that changes most; while
 * g_7844 is -1 it starts at the first colour.
 * Arguments on the stack: color at [bp+6] (DAC entry, 0-255), r1, g1, b1 at [bp+8], [bp+0Ah],
 * [bp+0Ch], r2, g2, b2 at [bp+0Eh], [bp+10h], [bp+12h] (0-63 each), step at [bp+14h]. Locals:
 * dr and dg in SI and DI, db, mode (0, 1, 2: red, green or blue changes most) and red, green,
 * blue, the colour to set. Returns nothing. Changes AX, BX, CX, DX, ES (C convention), g_E85C,
 * g_E85E and g_7844.
 */
void far FUN_0F4D3(int color, int r1, int g1, int b1, int r2, int g2, int b2, int step)
{
    int db;
    int mode;
    int red;
    int blue;
    int green;
    register int dr;
    register int dg;

    dr = r2 - r1;
    dg = g2 - g1;
    db = b2 - b1;
    if (dr < 0) dr = -dr;
    if (dg < 0) dg = -dg;
    if (db < 0) db = -db;
    g_E85C = step;
    mode = 2;
    if (dr >= dg && dr >= db) mode = 0;
    else if (dg >= dr && dg >= db) mode = 1;
    if (g_7844 == -1) {
        g_7844 = 0;
        switch (mode) {
        case 0: g_E85E = r1; break;
        case 1: g_E85E = g1; break;
        case 2: g_E85E = b1; break;
        }
    }
    switch (mode) {
    case 0:
        red = g_E85E;
        green = (g2 - g1) * (g_E85E - r1) / (r2 - r1) + g1;
        blue = (b2 - b1) * (g_E85E - r1) / (r2 - r1) + b1;
        break;
    case 1:
        green = g_E85E;
        red = (r2 - r1) * (g_E85E - g1) / (g2 - g1) + r1;
        blue = (b2 - b1) * (g_E85E - g1) / (g2 - g1) + b1;
        break;
    case 2:
        blue = g_E85E;
        green = (g2 - g1) * (g_E85E - b1) / (b2 - b1) + g1;
        red = (r2 - r1) * (g_E85E - b1) / (b2 - b1) + r1;
        break;
    }
    switch (mode) {
    case 0: FUN_0F69F(&r1, &r2); break;
    case 1: FUN_0F69F(&g1, &g2); break;
    case 2: FUN_0F69F(&b1, &b2); break;
    }
    /* Assembly: BIOS call, int 10h set-DAC with mov dh, dl in the inline assembler's 88 encoding. */
    /* BIOS: set DAC entry BX = color to red DH, green CH, blue CL. */
    asm mov dx, red
    asm mov dh, dl
    asm mov ax, green
    asm mov ch, al
    asm mov ax, blue
    asm mov cl, al
    asm mov bx, color
    asm mov ax, VIDEO_PALETTE * 256 + VIDEO_SET_DAC_REG
    asm int INT_VIDEO
}

/*
 * FUN_0F69F: game logic. Moves the cycling position g_E85E by g_E85C from bound *a toward bound
 * *b while g_7844 is 0, and back toward *a while it is 1, turning round just inside either bound.
 * Arguments on the stack: a at [bp+6] (kept in SI), b at [bp+8] (kept in DI), near pointers to
 * the gradient's two ends of one component. Returns nothing. Changes AX, BX, CX, DX, ES
 * (C convention), g_E85E and g_7844.
 */
void far FUN_0F69F(register int *a, register int *b)
{
    if (g_7844 == 0) {
        if (*b > *a) {
            g_E85E += g_E85C;
            if (*b < g_E85E) {
                g_E85E = *b - 1;
                g_7844 = 1;
            }
        } else {
            g_E85E -= g_E85C;
            if (*a > g_E85E) {
                g_E85E = *a + 1;
                g_7844 = 1;
            }
        }
    } else {
        if (*b > *a) {
            g_E85E -= g_E85C;
            if (*a > g_E85E) {
                g_E85E = *a + 1;
                g_7844 = 0;
            }
        } else {
            g_E85E += g_E85C;
            if (*b < g_E85E) {
                g_E85E = *b - 1;
                g_7844 = 0;
            }
        }
    }
}

/*
 * FUN_0F733: palette. Fills count shadow palette entries from first on with the even gradient
 * from (r1, g1, b1) to (r2, g2, b2), both ends included, and flags them for the DAC.
 * Arguments on the stack: first at [bp+6], count at [bp+8] (kept in SI), r1, g1, b1 at [bp+0Ah],
 * [bp+0Ch], [bp+0Eh], r2, g2, b2 at [bp+10h], [bp+12h], [bp+14h] (0-63 each). Locals: i in DI,
 * data_seg (DS, stored but not used), red, green, blue and pos, the entry's byte offset.
 * Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0F733(int first, register int count, int r1, int g1, int b1, int r2, int g2, int b2)
{
    int data_seg, red, green, blue, pos;
    register int i;
    /* Assembly: DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    for (i = 0; i < count; i++) {
        red = (r2 - r1) * i / (count - 1) + r1;
        green = (g2 - g1) * i / (count - 1) + g1;
        blue = (b2 - b1) * i / (count - 1) + b1;
        pos = (first + i) * 3;
        FUN_07A68(g_E7E8, pos, red);
        FUN_07A68(g_E7E8, pos + 1, green);
        FUN_07A68(g_E7E8, pos + 2, blue);
    }
    FUN_0F3BB(first, first + count - 1);
}

