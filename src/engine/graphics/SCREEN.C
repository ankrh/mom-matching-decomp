/*
 * The start-up of the screen, fonts, palette tables, sound and input; the clip window and the drawing of pixels,
 * lines, outlines and rectangles clipped to it or not; and printing a message to the DOS console.
 */
#include "GLOBALS.H"
int emm_required_kb;
int emm_animation_seg;
int palette_flags_seg;
int remap_specs_seg;
int remap_tables_seg;
int saved_palette_seg;
int palette_seg;
char font_file_name[16];
int gray_remap_seg;
int palette_data_seg;
int palette_buffer_seg;
int clip_left = 0;
int clip_top = 0;
int clip_right = SCREEN_WIDTH - 1;
int clip_bottom = SCREEN_HEIGHT - 1;

/* At start-up, sets up EMM, the unchained 256-color screen, the fonts from font_file, the sound drivers (as
   Init_Sound_Drivers takes them) and the mouse or keyboard input (Init_Input's input_mode), then seeds the
   random numbers and leaves drawing on the back page; input_mode -1 asks for defaults. */
void far Init_Graphics_Sound_And_Input(int input_mode, int sound_mode, char *font_file, int music_drv,
    int music_io, int music_irq, int music_dma, int digi_drv, int digi_io, int digi_irq, int digi_dma)
{
    Startup_Hook();
    Init_EMM();
    Set_Graphics_Mode();
    if (input_mode == -1) {
        Load_Font_File("FONTS.LBX");
        /* LATENT BUG: the defaults would start the game with no digi driver loaded, yet with its sounds on,
           each handed to a driver that is not there. The call passes digi driver -1, not 0 (none), so
           Init_Sound_Drivers loads none but sets playback_mode 1 (digitized sound only); it also passes eleven
           arguments for Init_Sound_Drivers' nine, the last two unread. Every caller passes input_mode 1. */
        Init_Sound_Drivers(DRIVER_NONE, PLAY_NOTHING, -1, -1, -1, -1, -1, -1, -1, -1, -1);
        Init_Input(INPUT_MOUSE);
    } else {
        Load_Font_File(font_file);
        Init_Sound_Drivers(music_drv, sound_mode, music_io, music_irq, music_dma, digi_drv, digi_io,
            digi_irq, digi_dma);
        Init_Input(input_mode);
    }
    Seed_Random_From_Timer();
    Set_Draw_To_Back_Page();
}

/* Init_Graphics_Sound_And_Input without setting the screen mode: sets up EMM, the fonts from font_file, the
   music driver music_drv in sound_mode and the input, then seeds the random numbers; input_mode -1 asks for
   defaults. Nothing calls it. */
void far Unused_Init_Sound_And_Input(int input_mode, int music_drv, int sound_mode, char *font_file)
{
    Startup_Hook();
    Init_EMM();
    if (input_mode == -1) {
        Load_Font_File("FONTS.LBX");
        /* LATENT BUG: here and below, the sound would start with a stray digi driver and card settings, and
           could load the wrong driver or quit the game with a sound error. The calls pass two arguments for
           Init_Sound_Drivers' nine, so the other seven are whatever lies on the stack. Nothing calls this
           routine. */
        Init_Sound_Drivers(DRIVER_ADLIB, PLAY_MUSIC_AND_SOUNDS);
        Init_Input(INPUT_MOUSE);
    } else {
        Load_Font_File(font_file);
        Init_Sound_Drivers(music_drv, sound_mode);
        Init_Input(input_mode);
    }
    Seed_Random_From_Timer();
}

/* Loads the fonts from font_file (FONTS.LBX), keeping its name for the palettes later loaded from it, allocates the
   palette, remap and text-line tables, and sets the shadow palette all black with every color flagged as changed. */
void far Load_Font_File(char *font_file)
{
    int i;

    strcpy(font_file_name, font_file);
    fonts_seg = Load_LBX_Entry(font_file, 0);
    unused_fonts_entry_1_seg = Load_LBX_Entry(font_file, 1);
    /* Sizes in paragraphs of 16 bytes. */
    /* a palette entry: colors, color sets, cursors, remap specs */
    palette_buffer_seg = Allocate_Far_Space(0x15C);
    palette_seg = Allocate_Far_Space(0x40);             /* 0x300 color bytes, then 0x100 flags */
    palette_flags_seg = palette_seg + 0x30;
    saved_palette_seg = Allocate_Far_Space(0x30);
    remap_tables_seg = Allocate_Far_Space(0x180);       /* 24 remap tables of 256 bytes */
    emm_animation_seg = Allocate_Far_Space(2);          /* an EMS animation's header */
    gray_remap_seg = Allocate_Far_Space(0x60);
    Allocate_Text_Line_Tables();
    for (i = 0; i < NUM_COLORS * 3; i++)
        Far_Poke_Byte(palette_seg, i, 0);
    for (i = 0; i < NUM_COLORS; i++)
        Far_Poke_Byte(palette_flags_seg, i, 1);
}

/* Sets the clip window that the drawing routines keep to: the corners (x1, y1) and (x2, y2), inclusive,
   kept on the 320x200 screen and put in order. */
void far Set_Window(int x1, int y1, int x2, int y2)
{
    int swap;

    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 > SCREEN_WIDTH - 1) x2 = SCREEN_WIDTH - 1;
    if (y2 > SCREEN_HEIGHT - 1) y2 = SCREEN_HEIGHT - 1;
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
    clip_right = SCREEN_WIDTH - 1;
    clip_top = 0;
    clip_bottom = SCREEN_HEIGHT - 1;
}

/* Fills the rectangle from (x1, y1) to (x2, y2), inclusive, in color, clipped to the clip window.
   Returns 0 when it lies wholly outside the window, else nothing in particular. */
int far Fill_Clipped_Rectangle(int x1, int y1, int x2, int y2, int color)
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
int far Unused_Draw_Clipped_Pixel(int x, int y, int color)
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

/* Draws the line from (x1, y1) to (x2, y2) in the len colors at pattern, from color phase on,
   clipped to the clip window. */
void far Draw_Clipped_Pattern_Line(int x1, int y1, int x2, int y2, char *pattern, int len, int phase)
{
    Clip_And_Draw_Line(x1, y1, x2, y2, 1, 0, pattern, len, phase);
}

/* Clips the line from (x1, y1) to (x2, y2) to the clip window and draws what is left: mode 0 in color,
   mode 1 in the len colors at pattern from color phase on, moved on by the columns clipped off its left end. */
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
   bottom and right in bottom_right_color. Unclipped. Nothing calls it. */
void far Unused_Draw_Two_Color_Outline(int x1, int y1, int x2, int y2, int top_left_color,
    int bottom_right_color)
{
    VGA_Draw_Line(x1, y1, x2, y1, top_left_color);
    VGA_Draw_Line(x1, y1, x1, y2, top_left_color);
    VGA_Draw_Line(x1 + 1, y2, x2, y2, bottom_right_color);
    VGA_Draw_Line(x2, y1 + 1, x2, y2, bottom_right_color);
}

/* Draws in color the outline of the rectangle width by height pixels with its top left corner at (x, y). Unclipped.
   Nothing calls it. */
void far Unused_Draw_Sized_Outline(int x, int y, int width, int height, int color)
{
    int right = x + width - 1;
    int bottom = y + height - 1;

    VGA_Draw_Line(x, y, right, y, color);
    VGA_Draw_Line(x, y, x, bottom, color);
    VGA_Draw_Line(x + 1, bottom, right, bottom, color);
    VGA_Draw_Line(right, y + 1, right, bottom, color);
}

/* Unused_Draw_Sized_Outline clipped to the clip window: draws in color the outline of the rectangle width by height
   pixels with its top left corner at (x, y). Nothing calls it. */
void far Unused_Draw_Clip_Sized_Outline(int x, int y, int width, int height, int color)
{
    int right = x + width - 1;
    int bottom = y + height - 1;

    Draw_Clipped_Line(x, y, right, y, color);
    Draw_Clipped_Line(x, y, x, bottom, color);
    Draw_Clipped_Line(x + 1, bottom, right, bottom, color);
    Draw_Clipped_Line(right, y + 1, right, bottom, color);
}

/* Draws a two-pixel outline of the rectangle from (x1, y1) to (x2, y2), as Unused_Three_Button_Dialog's
   frame, title and buttons have: Unused_Draw_Two_Color_Outline's outline in the outer colors and, one
   pixel in, another in the inner colors. Unclipped. */
void far Draw_Double_Outline(int x1, int y1, int x2, int y2, int outer_top_left_color,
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

/* Treats the rectangle from (x1, y1) to (x2, y2) by mode, a RECTANGLE_ constant: arg1 is the fill color, the
   remap table or the first gray; the bands, cycle and noise take all four as the routines called do.
   Callers pass only the args their mode uses, so it has no full prototype. */
void far Draw_Rectangle_Effect(int x1, int y1, int x2, int y2, int mode, int arg1,
int arg2, int arg3, int arg4)
{
    switch (mode) {
    case RECTANGLE_UNCHANGED: break;
    case RECTANGLE_FILL: VGA_Fill_Rectangle(x1, y1, x2, y2, arg1); break;
    case RECTANGLE_DARKEN: Remap_Rect_Colors(x1, y1, x2, y2, 0); break;
    case RECTANGLE_REMAP: Remap_Rect_Colors(x1, y1, x2, y2, arg1); break;
    case RECTANGLE_VERTICAL_BANDS: Fill_Vertical_Color_Bands(x1, y1, x2, y2, arg1, arg2, arg3, arg4); break;
    case RECTANGLE_DIAGONAL_CYCLE: Fill_Diagonal_Color_Cycle(x1, y1, x2, y2, arg1, arg2, arg3, arg4); break;
    case RECTANGLE_TWO_COLOR_NOISE: Fill_Two_Color_Noise(x1, y1, x2, y2, arg1, arg2, arg3, arg4); break;
    case RECTANGLE_GRAYSCALE: Grayscale_Rectangle(x1, y1, x2, y2, arg1); break;
    }
}

/* Prints a '$'-terminated message to the DOS console (INT 0x21, function 9). */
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
