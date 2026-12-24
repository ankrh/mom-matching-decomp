/*
 * The palette: the shadow copy of the VGA DAC that the game draws with, its colour-remap tables,
 * and colour cycling.
 *
 * The shadow palette lives in segment palette_seg: 300h bytes of red, green, blue (0-63 each) for the
 * 256 DAC entries, then one flag byte per entry, 1 where the entry has changed since the DAC was
 * last loaded (palette_flags_seg = palette_seg + 30h addresses the flags from offset 0). Apply_Palette (0xF7E0)
 * writes the flagged entries to the DAC during vertical retrace and clears the flags, so most
 * routines here only change the shadow and flag what they changed. saved_palette_seg holds a saved copy of
 * the 300h colour bytes.
 */
#include "GLOBALS.H"

#include "HARDWARE.H"

int color_cycle_step; /* colour units (0-63) moved per call */
int color_cycle_pos; /* colour value (0-63) of the component that changes most */
int color_cycle_dir = -1; /* -1 restart at first colour, 0 toward second end, 1 back toward first */

/*
 * Loads palette number palette (entry palette + 2 of FONTS.LBX) and copies its colours first..last
 * (all 256 if first is -1) into the shadow palette, then flags that range for the DAC.
 * The entry (palette_data_seg) holds the 300h colour bytes, from paragraph 30h the tables color_sets_seg,
 * palette_table_40_seg and cursor_shapes_seg, and from paragraph 150h the remap specifications remap_specs_seg.
 * Every caller passes only palette and -1, leaving last unset, so GLOBALS.H declares it without parameters.
 */
void far Load_Palette(int palette, int first, int last)
{
    int count, start;
    /* Load the entry and point the tables that follow its colours. */
    palette_data_seg = Load_LBX_Entry_Into_Space(font_file_name, palette + 2, palette_buffer_seg);
    color_sets_seg = palette_data_seg + 0x30;
    palette_table_40_seg = color_sets_seg + 0x10;
    cursor_shapes_seg = palette_table_40_seg + 0x10;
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
    Set_Font(0, 0);
    if (first == -1) Flag_Palette_Range(0, 255);
    else Flag_Palette_Range(first, last);
}

/*
 * Builds colour-remap table 0 (remap_tables_seg), the shade Draw_Rectangle_Effect's mode 3 darkens
 * with: each colour flagged in the shadow palette maps to the flagged entry nearest that colour
 * shaded 50% toward black, and the table's other bytes stay as they were. Callers flag the colours
 * to shade (most often 0-DFh) just before.
 */
void far Build_Shade_Remap_Table(void)
{
    Build_Remap_Table(0, 0, 0, 0, 50);
}

/*
 * Builds all 24 colour-remap tables for the loaded palette: table 0 the shade (50% black), tables
 * 1-23 tinted by their specification in remap_specs_seg, 4 bytes each: red, green, blue, percent.
 * As in Build_Shade_Remap_Table, a percent of 1-99 remaps only the colours flagged in the shadow
 * palette, onto flagged entries.
 */
void far Build_Remap_Tables(void)
{
    int table;
    int spec;

    Build_Remap_Table(0, 0, 0, 0, 50);
    for (table = 1; table < 24; table++) {
        spec = table * 4;
        Build_Remap_Table(table, Far_Peek_Byte(remap_specs_seg, spec), Far_Peek_Byte(remap_specs_seg, spec + 1),
                  Far_Peek_Byte(remap_specs_seg, spec + 2), Far_Peek_Byte(remap_specs_seg, spec + 3));
    }
}

/* Builds colour-remap tables first..last (either order) as Build_Remap_Tables does. */
void far Build_Remap_Table_Range(int first, int last)
{
    int table;
    int spec;

    if (last < first) {
        Swap_Ints(&first, &last);
    }
    if (first == 0) {
        Build_Remap_Table(0, 0, 0, 0, 50);
        first = 1;
    }
    for (table = first; table <= last; table++) {
        spec = table * 4;
        Build_Remap_Table(table, Far_Peek_Byte(remap_specs_seg, spec), Far_Peek_Byte(remap_specs_seg, spec + 1),
                  Far_Peek_Byte(remap_specs_seg, spec + 2), Far_Peek_Byte(remap_specs_seg, spec + 3));
    }
}

/*
 * Flags shadow palette entries first..last as changed, so that Apply_Palette writes them to the DAC
 * at the next retrace.
 */
void far Flag_Palette_Range(int first, int last)
{
    int entry;
    for (entry = first; entry <= last; entry++)
        Far_Poke_Byte(palette_flags_seg, entry, 1);
}

/*
 * Clears the changed flags of shadow palette entries first..last, so that Apply_Palette leaves those
 * DAC entries as they are.
 */
void far Unflag_Palette_Range(int first, int last)
{
    int entry;
    for (entry = first; entry <= last; entry++)
        Far_Poke_Byte(palette_flags_seg, entry, 0);
}

/* Sets shadow palette entries first..last to black (0, 0, 0) without flagging them for the DAC. */
void far Unused_Blacken_Palette_Range(int first, int last)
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

/* Saves the shadow palette's colours (300h bytes, not the flags) in saved_palette_seg. */
void far Unused_Save_Palette(void)
{
    Far_Copy((void _seg *)saved_palette_seg + (void near *)0,
              (void _seg *)palette_seg + (void near *)0, 0x300);
}

/* Restores the shadow palette's colours from the copy Unused_Save_Palette saved and flags all 256 entries. */
void far Unused_Restore_Palette(void)
{
    Far_Copy((void _seg *)palette_seg + (void near *)0,
              (void _seg *)saved_palette_seg + (void near *)0, 0x300);
    Flag_Palette_Range(0, 255);
}

/*
 * Copies count colours (3 bytes each: red, green, blue, 0-63) from colors into the shadow palette
 * from entry first on, and flags those entries for the DAC.
 */
void far Unused_Set_Palette_Colors(register int first, register int count, unsigned char *colors)
{
    int data_seg;
    /* Assembly: DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    Far_Copy((void _seg *)palette_seg + (void near *)(first * 3),
              (void _seg *)data_seg + (void near *)colors, count * 3);
    Flag_Palette_Range(first, first + count - 1);
}

/* Restarts colour cycling: the next Cycle_Palette_Color starts from the first colour of its gradient. */
void far Reset_Color_Cycle(void)
{
    color_cycle_dir = -1;
}

/*
 * Sets DAC entry dac_entry, through the BIOS rather than the shadow palette, to the next colour of the
 * gradient (r1, g1, b1)..(r2, g2, b2) (0-63 each), cycling back and forth step units per call.
 */
void far Cycle_Palette_Color(int dac_entry, int r1, int g1, int b1, int r2, int g2, int b2, int step)
{
    int db;
    int main_component; /* 0, 1, 2: red, green or blue changes most; the position runs along it */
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
    main_component = 2;
    if (dr >= dg && dr >= db) main_component = 0;
    else if (dg >= dr && dg >= db) main_component = 1;
    if (color_cycle_dir == -1) {
        color_cycle_dir = 0;
        switch (main_component) {
        case 0: color_cycle_pos = r1; break;
        case 1: color_cycle_pos = g1; break;
        case 2: color_cycle_pos = b1; break;
        }
    }
    /* LATENT BUG: a gradient whose two ends are the same colour would stop the game with a
       divide error. dr, dg and db are then all 0, main_component is 0 and r2 - r1 is the
       divisor; every caller passes two different colours. */
    switch (main_component) {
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
    switch (main_component) {
    case 0: Step_Color_Cycle(&r1, &r2); break;
    case 1: Step_Color_Cycle(&g1, &g2); break;
    case 2: Step_Color_Cycle(&b1, &b2); break;
    }
    /* Assembly: BIOS call, int 10h set-DAC with mov dh, dl in the inline assembler's 88 encoding. */
    /* BIOS: set DAC entry BX = dac_entry to red DH, green CH, blue CL. */
    asm mov dx, red
    asm mov dh, dl
    asm mov ax, green
    asm mov ch, al
    asm mov ax, blue
    asm mov cl, al
    asm mov bx, dac_entry
    asm mov ax, VIDEO_PALETTE * 256 + VIDEO_SET_DAC_REG
    asm int INT_VIDEO
}

/*
 * Moves color_cycle_pos by color_cycle_step toward the gradient's second end while color_cycle_dir is 0,
 * back toward the first while it is 1, turning round just inside either end (one component's ends).
 */
void far Step_Color_Cycle(register int *first_end, register int *second_end)
{
    /* LATENT BUG: a color cycling toward a darker one would jump between two values past the
       gradient's ends. Where second_end is below first_end, each turning test compares with the
       wrong end. Nothing sets it off: every call of Cycle_Palette_Color goes from the darker color
       to the lighter. */
    if (color_cycle_dir == 0) {
        if (*second_end > *first_end) {
            color_cycle_pos += color_cycle_step;
            if (*second_end < color_cycle_pos) {
                color_cycle_pos = *second_end - 1;
                color_cycle_dir = 1;
            }
        } else {
            color_cycle_pos -= color_cycle_step;
            if (*first_end > color_cycle_pos) {
                color_cycle_pos = *first_end + 1;
                color_cycle_dir = 1;
            }
        }
    } else {
        if (*second_end > *first_end) {
            color_cycle_pos -= color_cycle_step;
            if (*first_end > color_cycle_pos) {
                color_cycle_pos = *first_end + 1;
                color_cycle_dir = 0;
            }
        } else {
            color_cycle_pos += color_cycle_step;
            if (*second_end < color_cycle_pos) {
                color_cycle_pos = *second_end - 1;
                color_cycle_dir = 0;
            }
        }
    }
}

/*
 * Fills count shadow palette entries from first on with the even gradient from (r1, g1, b1) to
 * (r2, g2, b2) (0-63 each), both ends included, and flags them for the DAC.
 */
void far Unused_Fill_Palette_Gradient(int first, register int count, int r1, int g1, int b1, int r2, int g2, int b2)
{
    int data_seg; /* DS, stored but not used */
    int red, green, blue;
    int offset; /* the entry's first colour byte */
    register int i;
    /* Assembly: DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    for (i = 0; i < count; i++) {
        /* LATENT BUG: a gradient of one entry would stop the game with a divide error. Each
           colour is divided by count - 1, which is 0 for a count of 1; nothing calls
           Unused_Fill_Palette_Gradient. */
        red = (r2 - r1) * i / (count - 1) + r1;
        green = (g2 - g1) * i / (count - 1) + g1;
        blue = (b2 - b1) * i / (count - 1) + b1;
        offset = (first + i) * 3;
        Far_Poke_Byte(palette_seg, offset, red);
        Far_Poke_Byte(palette_seg, offset + 1, green);
        Far_Poke_Byte(palette_seg, offset + 2, blue);
    }
    Flag_Palette_Range(first, first + count - 1);
}

