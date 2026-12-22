/*
 * FUN_0B091 initializes resources and sound, then starts the selected music and display setup.
 * FUN_0B12E initializes resources and display settings, then starts the selected music.
 * FUN_0B188 loads two resources, allocates graphics buffers, and initializes palette tables.
 * Set_Window sets the clip window, kept on the screen and put in order.
 * Reset_Window resets the clip window to the whole screen, (0, 0) through (319, 199).
 * FUN_0B2C4 clips a rectangle to the stored bounds and fills it.
 * FUN_0B340 draws a pixel if its coordinates lie within the stored bounds.
 * FUN_0B37E forwards five arguments to FUN_0B3CF with four zero options.
 * FUN_0B3A6 forwards seven arguments to FUN_0B3CF with options 1 and 0.
 * FUN_0B3CF clips a line to the stored bounds, then draws it solid or with a repeating pattern.
 * FUN_0B695 draws a rectangle border with two colors.
 * FUN_0B6F6 draws a rectangle border from a position, size, and color.
 * FUN_0B76E draws a rectangle border from a position, size, and color using FUN_0B37E.
 * FUN_0B7E2 draws two nested rectangle borders with four colors.
 * FUN_0B89D selects a rectangle drawing operation by mode.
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
    FUN_0975B();
    Set_Graphics_Mode();
    if (p1 == -1) {
        FUN_0B188("FONTS.LBX");
        ((int (far *)())FUN_23FD3)(0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1);
        FUN_1FB6F(1);
    } else {
        FUN_0B188(p3);
        FUN_23FD3(p4, p2, p5, p6, p7, p8, p9, p10, p11);
        FUN_1FB6F(p1);
    }
    Seed_Random_From_Timer();
    Set_Draw_To_Back_Page();
}

void far FUN_0B12E(int p1, int p2, int p3, char *p4)
{
    Startup_Hook();
    FUN_0975B();
    if (p1 == -1) {
        FUN_0B188("FONTS.LBX");
        ((int (far *)(int, int))FUN_23FD3)(2, 2);
        FUN_1FB6F(1);
    } else {
        FUN_0B188(p4);
        ((int (far *)(int, int))FUN_23FD3)(p2, p3);
        FUN_1FB6F(p1);
    }
    Seed_Random_From_Timer();
}

void far FUN_0B188(char *name)
{
    int i;
    strcpy(font_file_name, name);
    fonts_seg = ((int (far *)(char *, int))FUN_0824A)(name, 0);
    (&fonts_seg)[1] = ((int (far *)(char *, int))FUN_0824A)(name, 1);
    palette_buffer_seg = FUN_07B8F(0x15c);
    palette_seg = FUN_07B8F(0x40);
    palette_flags_seg = palette_seg + 0x30;
    saved_palette_seg = FUN_07B8F(0x30);
    remap_tables_seg = FUN_07B8F(0x180);
    (&emm_required_kb)[1] = FUN_07B8F(2);
    grey_remap_seg = FUN_07B8F(0x60);
    FUN_0F129();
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

int far FUN_0B2C4(int a, int b, int p3, int p4, int p5)
{
    register int p1 = a, p2 = b;
    if (p3 < clip_left) return 0;
    if (p1 > clip_right) return 0;
    if (p4 < clip_top) return 0;
    if (p2 > clip_bottom) return 0;
    if (p1 < clip_left) p1 = clip_left;
    if (p2 < clip_top) p2 = clip_top;
    if (p3 > clip_right) p3 = clip_right;
    if (p4 > clip_bottom) p4 = clip_bottom;
    VGA_Fill_Rectangle(p1, p2, p3, p4, p5);
}

int far FUN_0B340(int a, int b, int color)
{
    register int x = a, y = b;
    if (x < clip_left) return 0;
    if (x > clip_right) return 0;
    if (y < clip_top) return 0;
    if (y > clip_bottom) return 0;
    VGA_Draw_Pixel(x, y, color);
}

void far FUN_0B37E(int p1, int p2, int p3, int p4, int p5)
{
    FUN_0B3CF(p1, p2, p3, p4, 0, p5, 0, 0, 0);
}

void far FUN_0B3A6(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    FUN_0B3CF(p1, p2, p3, p4, 1, 0, p5, p6, p7);
}

void far FUN_0B3CF(int x1, int y1, int x2, int y2, int mode, int color, int pattern, int len, int phase)
{
    int clipped;
    int tx, ty;
    int skip;
    long dx, dy;

    clipped = 0;
    skip = 0;
    if (x1 == x2) {
        if (x1 < clip_left || x2 > clip_right) {
            clipped = 1;
        } else {
            if (y2 < y1) {
                ty = y2; y2 = y1; y1 = ty;
                phase = len - 1 - phase;
            }
            if (y2 < clip_top || y1 > clip_bottom) {
                clipped = 1;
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
            skip = clip_left - x1;
            y1 = dy * (long)(clip_left - x1) / dx + y1;
            x1 = clip_left;
        }
        if (x1 > x2) {
            clipped = 1;
        } else {
            if (x2 > clip_right) {
                y2 = dy * (long)(clip_right - x1) / dx + y1;
                x2 = clip_right;
            }
            if (x2 < x1) clipped = 1;
        }
    }
    if (y1 == y2) {
        if (y1 < clip_top || y2 > clip_bottom) {
            clipped = 1;
        } else {
            if (x2 < x1) {
                tx = x2; x2 = x1; x1 = tx;
            }
            if (x2 < clip_left || x1 > clip_right) {
                clipped = 1;
            } else {
                if (x1 < clip_left) {
                    skip = clip_left - x1;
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
            clipped = 1;
        } else {
            if (y2 > clip_bottom) {
                x2 = dx * (long)(clip_bottom - y1) / dy + x1;
                y2 = clip_bottom;
            }
            if (y2 < y1) clipped = 1;
        }
    }
    if (!clipped) {
        if (mode == 0)
            VGA_Draw_Line(x1, y1, x2, y2, color);
        else
            VGA_Draw_Pattern_Line(x1, y1, x2, y2, (char *)pattern, len, (phase + skip) % len);
    }
}

void far FUN_0B695(int a, int b, int c, int d, int e, int f)
{
    register int x = a, y = b;
    VGA_Draw_Line(x, y, c, y, e);
    VGA_Draw_Line(x, y, x, d, e);
    VGA_Draw_Line(x + 1, d, c, d, f);
    VGA_Draw_Line(c, y + 1, c, d, f);
}

void far FUN_0B6F6(int a, int b, int width, int height, int color)
{
    register int x = a, y = b;
    int right = x + width - 1;
    int bottom = y + height - 1;
    VGA_Draw_Line(x, y, right, y, color);
    VGA_Draw_Line(x, y, x, bottom, color);
    VGA_Draw_Line(x + 1, bottom, right, bottom, color);
    VGA_Draw_Line(right, y + 1, right, bottom, color);
}

void far FUN_0B76E(int a, int b, int width, int height, int color)
{
    register int x = a, y = b;
    int right = x + width - 1;
    int bottom = y + height - 1;
    FUN_0B37E(x, y, right, y, color);
    FUN_0B37E(x, y, x, bottom, color);
    FUN_0B37E(x + 1, bottom, right, bottom, color);
    FUN_0B37E(right, y + 1, right, bottom, color);
}

void far FUN_0B7E2(int a, int b, int c, int d, int e, int f, int g, int h)
{
    register int x = a, y = b;
    VGA_Draw_Line(x, y, c, y, e);
    VGA_Draw_Line(x, y, x, d, e);
    VGA_Draw_Line(x + 1, d, c, d, g);
    VGA_Draw_Line(c, y + 1, c, d, g);
    x++;
    y++;
    c--;
    d--;
    VGA_Draw_Line(x, y, c, y, f);
    VGA_Draw_Line(x, y, x, d, f);
    VGA_Draw_Line(x + 1, d, c, d, h);
    VGA_Draw_Line(c, y + 1, c, d, h);
}

void far FUN_0B89D(int a, int b, int c, int d, int mode, int e, int f, int g, int h)
{
    register int x = a, y = b;
    switch (mode) {
    case 0: break;
    case 1: VGA_Fill_Rectangle(x,y,c,d,e); break;
    case 3: Remap_Rect_Colors(x,y,c,d,0); break;
    case 15: Remap_Rect_Colors(x,y,c,d,e); break;
    case 5: Fill_Vertical_Color_Bands(x,y,c,d,e,f,g,h); break;
    case 7: Fill_Diagonal_Color_Cycle(x,y,c,d,e,f,g,h); break;
    case 13: Fill_Two_Color_Noise(x,y,c,d,e,f,g,h); break;
    case 16: Greyscale_Rectangle(x,y,c,d,e); break;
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

