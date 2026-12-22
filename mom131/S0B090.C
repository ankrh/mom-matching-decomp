/*
 * FUN_0B091 initializes resources and sound, then starts the selected music and display setup.
 * FUN_0B12E initializes resources and display settings, then starts the selected music.
 * Load_Font_File loads two resources, allocates graphics buffers, and initializes palette tables.
 * Set_Window sets the clip window, kept on the screen and put in order.
 * Reset_Window resets the clip window to the whole screen, (0, 0) through (319, 199).
 * Fill_Clipped_Rectangle fills a rectangle in one colour, clipped to the clip window.
 * Draw_Clipped_Pixel draws a pixel if it lies in the clip window.
 * Draw_Clipped_Line draws a line in one colour, clipped to the clip window.
 * Draw_Clipped_Pattern_Line draws a line in a repeating pattern of colours, clipped to the clip window.
 * Clip_And_Draw_Line clips a line to the clip window, then draws it in one colour or in a pattern.
 * Draw_Two_Color_Outline draws a rectangle's outline, its top and left edges in one colour, bottom and right in another.
 * Draw_Sized_Outline draws a rectangle's outline in one colour, from its corner and size.
 * Draw_Clipped_Sized_Outline draws a rectangle's outline in one colour, from its corner and size, clipped to the clip window.
 * Draw_Double_Outline draws a two-pixel outline: two nested outlines, each two-coloured as Draw_Two_Color_Outline draws one.
 * Draw_Rectangle_Effect fills, darkens, recolours or greys a rectangle, by mode.
 * DOS_Print_String prints a '$'-terminated message to the DOS console.
 */
#include "MOM.H"
int emm_required_kb;
int emm_animation_seg;
int palette_flags_seg;
int remap_specs_seg;
int remap_tables_seg;
int saved_palette_seg;
int palette_seg;
char font_file_name[16];
int grey_remap_seg;
int palette_data_seg;
int palette_buffer_seg;
int clip_left = 0;
int clip_top = 0;
int clip_right = 0x13F;
int clip_bottom = 199;
void far FUN_0B091(int p1, int p2, char *p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11)
{
    Startup_Hook();
    Init_EMM();
    Set_Graphics_Mode();
    if (p1 == -1) {
        Load_Font_File("FONTS.LBX");
        ((int (far *)())Init_Sound_Drivers)(0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1);
        Init_Input(1);
    } else {
        Load_Font_File(p3);
        Init_Sound_Drivers(p4, p2, p5, p6, p7, p8, p9, p10, p11);
        Init_Input(p1);
    }
    Seed_Random_From_Timer();
    Set_Draw_To_Back_Page();
}

void far FUN_0B12E(int p1, int p2, int p3, char *p4)
{
    Startup_Hook();
    Init_EMM();
    if (p1 == -1) {
        Load_Font_File("FONTS.LBX");
        ((int (far *)(int, int))Init_Sound_Drivers)(2, 2);
        Init_Input(1);
    } else {
        Load_Font_File(p4);
        ((int (far *)(int, int))Init_Sound_Drivers)(p2, p3);
        Init_Input(p1);
    }
    Seed_Random_From_Timer();
}

/* Loads the fonts from font_file (FONTS.LBX), keeping its name for the palettes later loaded from it, allocates the
   palette, remap and text-line tables, and sets the shadow palette all black with every colour flagged as changed. */
void far Load_Font_File(char *font_file)
{
    int i;
    strcpy(font_file_name, font_file);
    fonts_seg = Load_LBX_Entry(font_file, 0);
    (&fonts_seg)[1] = Load_LBX_Entry(font_file, 1);    /* entry 1 into g_E822, the word after fonts_seg */
    /* Sizes in paragraphs of 16 bytes. */
    palette_buffer_seg = Allocate_Far_Space(0x15c);     /* a palette entry: colours, colour sets, cursors, remap specs */
    palette_seg = Allocate_Far_Space(0x40);             /* 300h colour bytes, then 100h flags */
    palette_flags_seg = palette_seg + 0x30;
    saved_palette_seg = Allocate_Far_Space(0x30);
    remap_tables_seg = Allocate_Far_Space(0x180);       /* 24 remap tables of 256 bytes */
    emm_animation_seg = Allocate_Far_Space(2);          /* an EMS animation's header */
    grey_remap_seg = Allocate_Far_Space(0x60);
    Allocate_Text_Line_Tables();
    for (i = 0; i < 0x300; i++)
        Far_Poke_Byte(palette_seg, i, 0);
    for (i = 0; i < 0x100; i++)
        Far_Poke_Byte(palette_flags_seg, i, 1);
}

/* Sets the clip window that the drawing routines keep to: the corners (x1, y1) and (x2, y2), inclusive,
   kept on the 320x200 screen and put in order. */
void far Set_Window(int x1, int y1, int x2, int y2)
{
    int swap;
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 > 319) x2 = 319;
    if (y2 > 199) y2 = 199;
    if (x1 > x2) { swap = x2; x2 = x1; x1 = swap; }
    if (y1 > y2) { swap = y2; y2 = y1; y1 = swap; }
    clip_left = x1;
    clip_right = x2;
    clip_top = y1;
    clip_bottom = y2;
}

/* Resets the clip window to the whole 320x200 screen. */
void far Reset_Window(void)
{
    clip_left = 0;
    clip_right = 319;
    clip_top = 0;
    clip_bottom = 199;
}

/* Fills the rectangle from (x1, y1) to (x2, y2), inclusive, in color, clipped to the clip window.
   Returns 0 when it lies wholly outside the window, else nothing in particular. */
int far Fill_Clipped_Rectangle(register int x1, register int y1, int x2, int y2, int color)
{
    if (x2 < clip_left) return 0;
    if (x1 > clip_right) return 0;
    if (y2 < clip_top) return 0;
    if (y1 > clip_bottom) return 0;
    if (x1 < clip_left) x1 = clip_left;
    if (y1 < clip_top) y1 = clip_top;
    if (x2 > clip_right) x2 = clip_right;
    if (y2 > clip_bottom) y2 = clip_bottom;
    VGA_Fill_Rectangle(x1, y1, x2, y2, color);
}

/* Draws the pixel (x, y) in color if it lies in the clip window. Returns 0 when it does not,
   else nothing in particular. */
int far Draw_Clipped_Pixel(register int x, register int y, int color)
{
    if (x < clip_left) return 0;
    if (x > clip_right) return 0;
    if (y < clip_top) return 0;
    if (y > clip_bottom) return 0;
    VGA_Draw_Pixel(x, y, color);
}

/* Draws the line from (x1, y1) to (x2, y2) in color, clipped to the clip window. */
void far Draw_Clipped_Line(int x1, int y1, int x2, int y2, int color)
{
    Clip_And_Draw_Line(x1, y1, x2, y2, 0, color, 0, 0, 0);
}

/* Draws the line from (x1, y1) to (x2, y2) in the len colours at pattern, from colour phase on,
   clipped to the clip window. pattern is the colours' near address as an int, as the road path drawing passes it. */
void far Draw_Clipped_Pattern_Line(int x1, int y1, int x2, int y2, int pattern, int len, int phase)
{
    Clip_And_Draw_Line(x1, y1, x2, y2, 1, 0, (char *)pattern, len, phase);
}

/* Clips the line from (x1, y1) to (x2, y2) to the clip window and draws what is left: mode 0 in color,
   mode 1 in the len colours at pattern from colour phase on, moved on past the pixels clipped off its start. */
void far Clip_And_Draw_Line(int x1, int y1, int x2, int y2, int mode, int color, char *pattern, int len, int phase)
{
    int outside;
    int tx, ty;
    int skipped;
    long dx, dy;

    outside = 0;
    skipped = 0;
    if (x1 == x2) {
        if (x1 < clip_left || x2 > clip_right) {
            outside = 1;
        } else {
            if (y2 < y1) {
                ty = y2; y2 = y1; y1 = ty;
                phase = len - 1 - phase;
            }
            if (y2 < clip_top || y1 > clip_bottom) {
                outside = 1;
            } else {
                if (y1 < clip_top) y1 = clip_top;
                if (y2 > clip_bottom) y2 = clip_bottom;
            }
        }
    } else {
        if (x2 < x1) {
            tx = x2; x2 = x1; x1 = tx;
            ty = y2; y2 = y1; y1 = ty;
            phase = len - 1 - phase;
        }
        dy = (long)y2 - (long)y1;
        dx = (long)x2 - (long)x1;
        if (x1 < clip_left) {
            skipped = clip_left - x1;
            y1 = dy * (long)(clip_left - x1) / dx + y1;
            x1 = clip_left;
        }
        if (x1 > x2) {
            outside = 1;
        } else {
            if (x2 > clip_right) {
                y2 = dy * (long)(clip_right - x1) / dx + y1;
                x2 = clip_right;
            }
            if (x2 < x1) outside = 1;
        }
    }
    if (y1 == y2) {
        if (y1 < clip_top || y2 > clip_bottom) {
            outside = 1;
        } else {
            if (x2 < x1) {
                tx = x2; x2 = x1; x1 = tx;
            }
            if (x2 < clip_left || x1 > clip_right) {
                outside = 1;
            } else {
                if (x1 < clip_left) {
                    skipped = clip_left - x1;
                    x1 = clip_left;
                }
                if (x2 > clip_right) x2 = clip_right;
            }
        }
    } else {
        if (y2 < y1) {
            ty = y2; y2 = y1; y1 = ty;
            tx = x2; x2 = x1; x1 = tx;
        }
        dx = (long)x2 - (long)x1;
        dy = (long)y2 - (long)y1;
        if (y1 < clip_top) {
            x1 = dx * (long)(clip_top - y1) / dy + x1;
            y1 = clip_top;
        }
        if (y1 > y2) {
            outside = 1;
        } else {
            if (y2 > clip_bottom) {
                x2 = dx * (long)(clip_bottom - y1) / dy + x1;
                y2 = clip_bottom;
            }
            if (y2 < y1) outside = 1;
        }
    }
    if (!outside) {
        if (mode == 0)
            VGA_Draw_Line(x1, y1, x2, y2, color);
        else
            VGA_Draw_Pattern_Line(x1, y1, x2, y2, pattern, len, (phase + skipped) % len);
    }
}

/* Draws the outline of the rectangle from (x1, y1) to (x2, y2): top and left edges in top_left_color,
   bottom and right in bottom_right_color. Unclipped. */
void far Draw_Two_Color_Outline(register int x1, register int y1, int x2, int y2, int top_left_color, int bottom_right_color)
{
    VGA_Draw_Line(x1, y1, x2, y1, top_left_color);
    VGA_Draw_Line(x1, y1, x1, y2, top_left_color);
    VGA_Draw_Line(x1 + 1, y2, x2, y2, bottom_right_color);
    VGA_Draw_Line(x2, y1 + 1, x2, y2, bottom_right_color);
}

/* Draws in color the outline of the rectangle width by height pixels with its top left corner at (x, y). Unclipped. */
void far Draw_Sized_Outline(register int x, register int y, int width, int height, int color)
{
    int right = x + width - 1;
    int bottom = y + height - 1;
    VGA_Draw_Line(x, y, right, y, color);
    VGA_Draw_Line(x, y, x, bottom, color);
    VGA_Draw_Line(x + 1, bottom, right, bottom, color);
    VGA_Draw_Line(right, y + 1, right, bottom, color);
}

/* Draw_Sized_Outline clipped to the clip window: draws in color the outline of the rectangle width by height
   pixels with its top left corner at (x, y). */
void far Draw_Clipped_Sized_Outline(register int x, register int y, int width, int height, int color)
{
    int right = x + width - 1;
    int bottom = y + height - 1;
    Draw_Clipped_Line(x, y, right, y, color);
    Draw_Clipped_Line(x, y, x, bottom, color);
    Draw_Clipped_Line(x + 1, bottom, right, bottom, color);
    Draw_Clipped_Line(right, y + 1, right, bottom, color);
}

/* Draws a two-pixel outline of the rectangle from (x1, y1) to (x2, y2), as the text dialog's boxes have:
   Draw_Two_Color_Outline's outline in the outer colours and, one pixel in, another in the inner colours. Unclipped. */
void far Draw_Double_Outline(register int x1, register int y1, int x2, int y2, int outer_top_left_color,
    int inner_top_left_color, int outer_bottom_right_color, int inner_bottom_right_color)
{
    VGA_Draw_Line(x1, y1, x2, y1, outer_top_left_color);
    VGA_Draw_Line(x1, y1, x1, y2, outer_top_left_color);
    VGA_Draw_Line(x1 + 1, y2, x2, y2, outer_bottom_right_color);
    VGA_Draw_Line(x2, y1 + 1, x2, y2, outer_bottom_right_color);
    x1++;
    y1++;
    x2--;
    y2--;
    VGA_Draw_Line(x1, y1, x2, y1, inner_top_left_color);
    VGA_Draw_Line(x1, y1, x1, y2, inner_top_left_color);
    VGA_Draw_Line(x1 + 1, y2, x2, y2, inner_bottom_right_color);
    VGA_Draw_Line(x2, y1 + 1, x2, y2, inner_bottom_right_color);
}

/* Treats the rectangle from (x1, y1) to (x2, y2) by mode: 0 nothing, 1 fill in colour arg1, 3 darken (remap
   table 0), 15 remap through table arg1, 5, 7 and 13 the colour fills of the routines called (arg1-arg4 theirs),
   16 grey from colour arg1 on. Callers pass only the args their mode uses, so it has no full prototype. */
void far Draw_Rectangle_Effect(register int x1, register int y1, int x2, int y2, int mode, int arg1, int arg2, int arg3, int arg4)
{
    switch (mode) {
    case 0: break;
    case 1: VGA_Fill_Rectangle(x1, y1, x2, y2, arg1); break;
    case 3: Remap_Rect_Colors(x1, y1, x2, y2, 0); break;
    case 15: Remap_Rect_Colors(x1, y1, x2, y2, arg1); break;
    case 5: Fill_Vertical_Color_Bands(x1, y1, x2, y2, arg1, arg2, arg3, arg4); break;
    case 7: Fill_Diagonal_Color_Cycle(x1, y1, x2, y2, arg1, arg2, arg3, arg4); break;
    case 13: Fill_Two_Color_Noise(x1, y1, x2, y2, arg1, arg2, arg3, arg4); break;
    case 16: Greyscale_Rectangle(x1, y1, x2, y2, arg1); break;
    }
}

/* Prints a '$'-terminated message to the DOS console (INT 21h, function 9). */
void far DOS_Print_String(char *message)
{
    /* Assembly: a DOS call, which also loads SI (ASSEMBLY.md). */
    asm {
        mov si, message
        mov dx, message
        mov ah, 9
        int 0x21
    }
}

