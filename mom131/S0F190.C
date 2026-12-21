/*
 * The palette: the shadow copy of the VGA DAC that the game draws with, its colour-remap tables,
 * and colour cycling.
 *
 * The shadow palette lives in segment palette_seg: 300h bytes of red, green, blue (0-63 each) for the
 * 256 DAC entries, then one flag byte per entry, 1 where the entry has changed since the DAC was
 * last loaded (palette_flags_seg = palette_seg + 30h addresses the flags from offset 0). FUN_0F818 (0xF7E0)
 * writes the flagged entries to the DAC during vertical retrace and clears the flags, so most
 * routines here only change the shadow and flag what they changed. saved_palette_seg holds a saved copy of
 * the 300h colour bytes.
 *
 * FUN_0F19E: loads palette data, marks changed colors, and updates the selected range.
 * FUN_0F280: calls FUN_0FBF9 with entry 0 and values 0, 0, 0, 0x32.
 * FUN_0F29D: calls FUN_0FBF9(0, 0, 0, 0, 0x32), then for i = 1..23 FUN_0FBF9(i, ...) with the four
 *   words FUN_07A29(remap_specs_seg, 4*i + 0..3).
 * FUN_0F31B: same as FUN_0F29D for entries first..last only (swapped into order, entry 0 set to 0x32).
 * FUN_0F3BB: calls FUN_07A68(palette_flags_seg, i, 1) for each index from first through last.
 * FUN_0F3DE: calls FUN_07A68(palette_flags_seg, i, 0) for each index from first through last.
 * FUN_0F400: zeroes the 3-byte palette entries first..last in segment palette_seg with rep stosb.
 * FUN_0F435: copies 0x300 bytes from segment palette_seg to segment saved_palette_seg.
 * FUN_0F454: copies 0x300 bytes from segment saved_palette_seg to palette_seg and updates all palette entries.
 * FUN_0F480: copies palette entries from a data buffer and marks the copied range for update.
 * FUN_0F4C8: sets color_cycle_dir to -1.
 * FUN_0F4D3: sets DAC color to a point color_cycle_pos along the gradient r1,g1,b1..r2,g2,b2 (int 10h), then steps it.
 * FUN_0F69F: moves color_cycle_pos between two bounds, reversing direction at each bound.
 * FUN_0F733: fills a palette range with a linear RGB gradient and marks it for update.
 */
#include "MOM.H"

#include "HARDWARE.H"

int color_cycle_step; /* colour units (0-63) moved per call */
int color_cycle_pos; /* colour value (0-63) of the component that changes most */
int color_cycle_dir = -1; /* -1 restart at first colour, 0 toward second end, 1 back toward first */

/*
 * FUN_0F19E: palette. Loads palette p, entry p + 2 of the LBX file named in font_file_name, into the block
 * at segment palette_buffer_seg, and copies its colours first..last (all 256 if first is -1) into the shadow
 * palette, flagging each entry whose red, green or blue changes.
 * The loaded entry (segment palette_data_seg) holds the 300h colour bytes, then from paragraph 30h on the
 * tables color_sets_seg, g_E826 and cursor_shapes_seg, and from paragraph 150h the remap specifications remap_specs_seg.
 * Arguments on the stack: p at [bp+6], first at [bp+8], last at [bp+0Ah]. Locals start and
 * count: the first entry and the number of entries. Returns nothing. Changes AX, BX, CX, DX
 * (C convention); the assembly saves SI, DI, ES and DS.
 */
void far FUN_0F19E(int p, int first, int last)
{
    int count, start;
    /* Load the entry and point the tables that follow its colours. */
    palette_data_seg = FUN_08266(font_file_name, p + 2, palette_buffer_seg);
    color_sets_seg = palette_data_seg + 0x30;
    g_E826 = color_sets_seg + 0x10;
    cursor_shapes_seg = g_E826 + 0x10;
    remap_specs_seg = cursor_shapes_seg + 0x100;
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
    asm mov ax, palette_data_seg
    asm mov dx, palette_seg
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
 * remap_tables_seg) as the palette shaded 50% toward black. No arguments. Returns nothing. Changes AX, BX,
 * CX, DX, ES (C convention).
 */
void far FUN_0F280(void)
{
    FUN_0FBF9(0, 0, 0, 0, 0x32);
}

/*
 * FUN_0F29D: game logic. Builds all 24 colour-remap tables: table 0 shaded 50% toward black,
 * tables 1-23 tinted by the four bytes (red, green, blue, percent) of each in the loaded
 * palette's specifications at segment remap_specs_seg. No arguments. Returns nothing. Changes AX, BX, CX,
 * DX, ES (C convention).
 */
void far FUN_0F29D(void)
{
    int i;
    int j;

    FUN_0FBF9(0, 0, 0, 0, 0x32);
    for (i = 1; i < 24; i++) {
        j = i * 4;
        FUN_0FBF9(i, FUN_07A29(remap_specs_seg, j), FUN_07A29(remap_specs_seg, j + 1),
                  FUN_07A29(remap_specs_seg, j + 2), FUN_07A29(remap_specs_seg, j + 3));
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
        FUN_0FBF9(i, FUN_07A29(remap_specs_seg, j), FUN_07A29(remap_specs_seg, j + 1),
                  FUN_07A29(remap_specs_seg, j + 2), FUN_07A29(remap_specs_seg, j + 3));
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
        FUN_07A68(palette_flags_seg, i, 1);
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
        FUN_07A68(palette_flags_seg, i, 0);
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
    /* CX = count * 3 bytes from ES:DI = palette_seg:first * 3, filled with 0. */
    asm mov cx, count
    asm mov ax, cx
    asm shl cx, 1
    asm add cx, ax
    asm mov di, first
    asm mov ax, di
    asm shl di, 1
    asm add di, ax
    asm mov ax, palette_seg
    asm mov es, ax
    asm mov al, 0
    asm rep stosb
    asm pop di
    asm pop es
}

/*
 * FUN_0F435: palette. Saves the shadow palette's 300h colour bytes (palette_seg) in saved_palette_seg.
 * No arguments. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_0F435(void)
{
    FUN_10336((void _seg *)saved_palette_seg + (void near *)0,
              (void _seg *)palette_seg + (void near *)0, 0x300);
}

/*
 * FUN_0F454: palette. Restores the shadow palette's colours from the copy FUN_0F435 saved in
 * saved_palette_seg and flags all 256 entries for the DAC. No arguments. Returns nothing. Changes AX, BX,
 * CX, DX, ES (C convention).
 */
void far FUN_0F454(void)
{
    FUN_10336((void _seg *)palette_seg + (void near *)0,
              (void _seg *)saved_palette_seg + (void near *)0, 0x300);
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
    FUN_10336((void _seg *)palette_seg + (void near *)(first * 3),
              (void _seg *)data_seg + (void near *)source, count * 3);
    FUN_0F3BB(first, first + count - 1);
}

/*
 * FUN_0F4C8: game logic. Restarts colour cycling: the next FUN_0F4D3 starts from the first colour
 * of its gradient (color_cycle_dir = -1). No arguments. Returns nothing. Changes nothing but color_cycle_dir.
 */
void far FUN_0F4C8(void)
{
    color_cycle_dir = -1;
}

/*
 * FUN_0F4D3: video, palette. Cycles one DAC entry along a colour gradient: sets DAC entry color,
 * straight through the BIOS rather than the shadow palette, to the colour at position color_cycle_pos on
 * the line from (r1, g1, b1) to (r2, g2, b2), then moves color_cycle_pos on by step (FUN_0F69F), back and
 * forth between the ends. Position is measured along the component that changes most; while
 * color_cycle_dir is -1 it starts at the first colour.
 * Arguments on the stack: color at [bp+6] (DAC entry, 0-255), r1, g1, b1 at [bp+8], [bp+0Ah],
 * [bp+0Ch], r2, g2, b2 at [bp+0Eh], [bp+10h], [bp+12h] (0-63 each), step at [bp+14h]. Locals:
 * dr and dg in SI and DI, db, mode (0, 1, 2: red, green or blue changes most) and red, green,
 * blue, the colour to set. Returns nothing. Changes AX, BX, CX, DX, ES (C convention), color_cycle_step,
 * color_cycle_pos and color_cycle_dir.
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
    color_cycle_step = step;
    mode = 2;
    if (dr >= dg && dr >= db) mode = 0;
    else if (dg >= dr && dg >= db) mode = 1;
    if (color_cycle_dir == -1) {
        color_cycle_dir = 0;
        switch (mode) {
        case 0: color_cycle_pos = r1; break;
        case 1: color_cycle_pos = g1; break;
        case 2: color_cycle_pos = b1; break;
        }
    }
    switch (mode) {
    case 0:
        red = color_cycle_pos;
        green = (g2 - g1) * (color_cycle_pos - r1) / (r2 - r1) + g1;
        blue = (b2 - b1) * (color_cycle_pos - r1) / (r2 - r1) + b1;
        break;
    case 1:
        green = color_cycle_pos;
        red = (r2 - r1) * (color_cycle_pos - g1) / (g2 - g1) + r1;
        blue = (b2 - b1) * (color_cycle_pos - g1) / (g2 - g1) + b1;
        break;
    case 2:
        blue = color_cycle_pos;
        green = (g2 - g1) * (color_cycle_pos - b1) / (b2 - b1) + g1;
        red = (r2 - r1) * (color_cycle_pos - b1) / (b2 - b1) + r1;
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
 * FUN_0F69F: game logic. Moves the cycling position color_cycle_pos by color_cycle_step from bound *a toward bound
 * *b while color_cycle_dir is 0, and back toward *a while it is 1, turning round just inside either bound.
 * Arguments on the stack: a at [bp+6] (kept in SI), b at [bp+8] (kept in DI), near pointers to
 * the gradient's two ends of one component. Returns nothing. Changes AX, BX, CX, DX, ES
 * (C convention), color_cycle_pos and color_cycle_dir.
 */
void far FUN_0F69F(register int *a, register int *b)
{
    if (color_cycle_dir == 0) {
        if (*b > *a) {
            color_cycle_pos += color_cycle_step;
            if (*b < color_cycle_pos) {
                color_cycle_pos = *b - 1;
                color_cycle_dir = 1;
            }
        } else {
            color_cycle_pos -= color_cycle_step;
            if (*a > color_cycle_pos) {
                color_cycle_pos = *a + 1;
                color_cycle_dir = 1;
            }
        }
    } else {
        if (*b > *a) {
            color_cycle_pos -= color_cycle_step;
            if (*a > color_cycle_pos) {
                color_cycle_pos = *a + 1;
                color_cycle_dir = 0;
            }
        } else {
            color_cycle_pos += color_cycle_step;
            if (*b < color_cycle_pos) {
                color_cycle_pos = *b - 1;
                color_cycle_dir = 0;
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
        FUN_07A68(palette_seg, pos, red);
        FUN_07A68(palette_seg, pos + 1, green);
        FUN_07A68(palette_seg, pos + 2, blue);
    }
    FUN_0F3BB(first, first + count - 1);
}

