/*
 * Segment at file offset 0xC540: text. Sets the current font's style, colours and spacing, and
 * draws strings, numbers and names with it: plain, right-aligned, centred, justified to a
 * width, clipped to the clip window, into a bitmap, and boxed debug text.
 *
 * Every routine here is game logic. None touches a port, an interrupt or video memory itself:
 * the characters are drawn by S0DE20.ASM's routines (Draw_Char, Draw_Char_Transparent, Draw_Char_To_Bitmap,
 * Draw_Clipped_Glyph) on the screen page that draw_page_seg points at, and the font is read and written through
 * Far_Peek_Byte, Far_Peek_Word, Far_Poke_Byte and Far_Poke_Word (byte and word at segment:offset). The one
 * piece of inline assembly, in FUN_0D6D3, reads the font with DS switched to its segment.
 *
 * The current font lives at segment fonts_seg (S0DE20.ASM gives the whole layout):
 *   00h-0Fh  current colours (the DAC entry drawn for each of a glyph's 16 colour indices)
 *   10h      height, 12h style (byte), 13h colour block in use (byte)
 *   14h-43h  colour blocks 0, 1 and 2, 16 bytes each, which the text's codes 1-4 select
 *   44h      line advance, 46h line gap, 48h gap between characters
 *   4Ah-A9h  widths of characters 20h-7Fh, a byte each
 * color_sets_seg is the segment of the palette's 16 colour sets of 16 entries each.
 *
 * The style (12h) draws copies of the text in the shadow colour text_shadow_color before the text:
 *   1 one pixel down-right, 2 one pixel up-left, 3 two pixels down-right, 4 a one-pixel
 *   outline all round, 5 the outline and two pixels down-right; 0 none.
 *
 * Text codes: 1 colour block 0; 2 and 4 toggle block 1; 3 toggles block 2; 0Dh and 14h new
 * line; 19h and 1Dh set x to the line's start plus the next byte; 15h end of the text.
 *
 * The clip window is clip_left (left), clip_top (top), clip_right (right), clip_bottom (bottom), inclusive.
 * pen_x and pen_y are the pen's x and y while a string is drawn.
 */
#include "MOM.H"
char saved_color_set_backgrounds[16];        /* colour 0 of each of color_sets_seg's 16 colour sets */
char saved_font_backgrounds[4];         /* colour 0 of the current colours and colour blocks 0, 1, 2 */
int font_color_set_2;             /* colour set 0-15 of colour block 2 */
int font_color_set_1;             /* colour set 0-15 of colour block 1 */
int font_color_set_0;             /* colour set 0-15 of the current colours and colour block 0 */
int cur_font;             /* 0-7 */
int pen_y;
int pen_x;
int fonts_seg;             /* FONTS.LBX entry 0: the current font, then fonts 0-7 */
char g_E822[2];
int cursor_shapes_seg;             /* 16 cursor shapes, 16 paragraphs each */
int g_E826;
int color_sets_seg;             /* 16 colour sets of 16 DAC entries each */
int draw_page_seg = -0x6000;   /* 0xA000, VGA_SEGMENT: drawing starts on screen page 0 */
int shown_page = 0;         /* the screen page shown, 0 or 1 */
char left_plane_masks[4] = {15, 14, 12, 8};       /* map-mask bits of planes n to 3 */
char right_plane_masks[4] = {1, 3, 7, 15};         /* map-mask bits of planes 0 to n */
char plane_masks[4] = {1, 2, 4, 8};          /* map-mask bit of plane n */
char color_cycle[64] = {0};
char random_table[256] = ")$?\005bmW/S\021Jrr<jl3'\\=\010\015?\032%_\016\035\0078H_3\023NID<\014' \004[~\0129& ]UL}\027vF<\024\016\012\013\035\\/3 \033QoAy7~\023J3w\037~J]-P\025sEAgQlE183<\"#v#\022\036b\014 [1K\032\003:s\036J,\001\177F\032Vj\0003kJMT@hW?\025W\177.]\017g\004pXJb\177j\020aNR\037\036\035\027ssg\036q\005PKx\002Xi:-TLJ\023\0374u\037\015uVT U%Z\1776P3#uMPT\021.HT\020vgZ\036+fAx,y\002\010E\016`Q\001Ub\016?|\006\026\010<4\003 \030q\023[eUO2\006?j\026yGk\005\026t\017Z\0270hiUxKKQXiw";
int text_shadow_color = 0;         /* colour of the style's shadow and outline copies */
int text_background_transparent = 0;         /* nonzero: Draw_Unstyled_String draws with Draw_Char_Transparent (colour index 0 transparent) */

/*
 * Makes font current with its three colour sets (Set_Font) and gives it style 1, a shadow one
 * pixel down-right. Some callers pass only the first two or three arguments.
 */
void far Set_Font_Style_Shadow_Down(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, 0x12, 1);
}

/*
 * Set_Font_Style_Shadow_Down with style 2, a shadow one pixel up-left.
 */
void far Set_Font_Style_Shadow_Up(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, 0x12, 2);
}

/*
 * Set_Font_Style_Shadow_Down with style 3, a shadow two pixels down-right.
 */
void far Set_Font_Style_Shadow_Heavy(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, 0x12, 3);
}

/*
 * Set_Font_Style_Shadow_Down with style 4, a one-pixel outline all round.
 */
void far Set_Font_Style_Outline(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, 0x12, 4);
}

/*
 * Set_Font_Style_Shadow_Down with style 5, the outline and a shadow two pixels down-right.
 */
void far Set_Font_Style_Outline_Heavy(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, 0x12, 5);
}

/*
 * Set_Text_Shadow_Color: game logic. Sets the colour (a DAC entry) of the font style's shadow and outline
 * copies (text_shadow_color).
 */
void far Set_Text_Shadow_Color(int color)
{
    text_shadow_color = color;
}

/*
 * Sets the current font's line advance (44h) to its height plus gap.
 */
void far Set_Font_Line_Spacing(int gap)
{
    Far_Poke_Word(fonts_seg, 0x44, Far_Peek_Word(fonts_seg, 0x10) + gap);
}

/*
 * Sets the width of the space, character 20h (byte 4Ah), in the current font.
 */
void far Set_Font_Space_Width(int width)
{
    Far_Poke_Byte(fonts_seg, 0x4A, width);
}

/*
 * Sets the current font's gap between characters (48h).
 */
void far Set_Font_Char_Spacing(int gap)
{
    Far_Poke_Word(fonts_seg, 0x48, gap);
}

/*
 * Writes the eight signed bytes of colors into the current colours as words: colour 2i gets
 * colors[i], colour 2i + 1 its sign (0 or FFh). Nothing calls it.
 */
void far Set_Font_Color_Words(char *colors)
{
    int i;

    for (i = 0; i < 8; i++) {
        Far_Poke_Word(fonts_seg, i + i, colors[i]);
    }
}

/*
 * Fills colour set 15 with the sixteen DAC entries of colors and makes font current with
 * colour set 15 (Set_Font; its other two colour sets come from whatever lies beyond the
 * pushed words, 0 when out of range).
 */
void far Set_Font_Colors(int font, char *colors)
{
    int set_offset;
    int i;

    set_offset = 15 * 16;
    for (i = 0; i < 16; i++) {
        Far_Poke_Byte(color_sets_seg, set_offset + i, colors[i]);
    }
    Set_Font(font, 15);
}

/*
 * Sets the text's background colour, colour index 0, to color: in all 16 colour sets, in the
 * current colours and in colour blocks 0, 1 and 2. The local set_offset, set and unused (a
 * leftover of Set_Font_Colors's code), keeps the routine's 2-byte frame.
 */
void far Set_Text_Background_Color(int color)
{
    int set_offset;
    int i;

    set_offset = 15 * 16;
    for (i = 0; i < 16; i++) {
        Far_Poke_Byte(color_sets_seg, i * 16, color);
    }
    Far_Poke_Byte(fonts_seg, 0, color);
    Far_Poke_Byte(fonts_seg, 0x14, color);
    Far_Poke_Byte(fonts_seg, 0x24, color);
    Far_Poke_Byte(fonts_seg, 0x34, color);
}

/*
 * Saves the background colours that Set_Text_Background_Color sets: colour 0 of the 16 colour sets in
 * saved_color_set_backgrounds, of the current colours and blocks 0-2 in saved_font_backgrounds.
 */
void far Save_Text_Background_Colors(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        saved_color_set_backgrounds[i] = Far_Peek_Byte(color_sets_seg, i * 16);
    }
    saved_font_backgrounds[0] = Far_Peek_Byte(fonts_seg, 0);
    saved_font_backgrounds[1] = Far_Peek_Byte(fonts_seg, 0x14);
    saved_font_backgrounds[2] = Far_Peek_Byte(fonts_seg, 0x24);
    saved_font_backgrounds[3] = Far_Peek_Byte(fonts_seg, 0x34);
}

/*
 * Restores the background colours that Save_Text_Background_Colors saved.
 */
void far Restore_Text_Background_Colors(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        Far_Poke_Byte(color_sets_seg, i * 16, saved_color_set_backgrounds[i]);
    }
    Far_Poke_Byte(fonts_seg, 0, saved_font_backgrounds[0]);
    Far_Poke_Byte(fonts_seg, 0x14, saved_font_backgrounds[1]);
    Far_Poke_Byte(fonts_seg, 0x24, saved_font_backgrounds[2]);
    Far_Poke_Byte(fonts_seg, 0x34, saved_font_backgrounds[3]);
}

/*
 * Draws the far string text at (x, y) (Draw_String), copied first into near_buffer; callers pass
 * a record whose name comes first (a spell, building or city). Returns the end x.
 */
int far Draw_Far_String(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    /* no return statement (one adds a jump): callers take Draw_String's AX, the end x */
    Draw_String(x, y, near_buffer);
}

/*
 * The centred Draw_Far_String: draws the far string text centred on x (Draw_String_Centered).
 */
void far Draw_Far_String_Centered(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_String_Centered(x, y, near_buffer);
}

/*
 * The right-aligned Draw_Far_String: draws the far string text so that it ends at x (Draw_String_Right).
 */
int far Draw_Far_String_Right(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    /* no return statement (one adds a jump): callers take Draw_String_Right's AX, the end x */
    Draw_String_Right(x, y, near_buffer);
}

/*
 * The clipped Draw_Far_String: draws the far string text at (x, y) inside the clip window
 * (FUN_0D400).
 */
void far Draw_Far_String_Clipped(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    FUN_0D400(x, y, near_buffer);
}

/*
 * The clipped Draw_Far_String_Centered: draws the far string text centred on x inside the clip window
 * (Draw_Clipped_String_Centered).
 */
void far Draw_Far_String_Centered_Clipped(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_Clipped_String_Centered(x, y, near_buffer);
}

/*
 * The clipped Draw_Far_String_Right: draws the far string text ending at x inside the clip window
 * (Draw_Clipped_String_Right).
 */
void far Draw_Far_String_Right_Clipped(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_Clipped_String_Right(x, y, near_buffer);
}

/*
 * Draws value in decimal at (x, y); returns the end x.
 */
int far Draw_Number(int x, int y, int value)
{
    char number[10];
    int end_x;

    itoa(value, number, 10);
    end_x = Draw_String(x, y, number);
    return end_x;
}

/*
 * Draw_Long_Number: game logic. The long Draw_Number: draws a long value in decimal at (x, y); returns
 * the end x.
 */
int far Draw_Long_Number(int x, int y, long value)
{
    char number[10];
    int end_x;

    ltoa(value, number, 10);
    end_x = Draw_String(x, y, number);
    return end_x;
}

/*
 * Draw_String_Right: game logic. Draws text (near, DS) so that its last pixel column is x; returns
 */
int far Draw_String_Right(int x, int y, char *text)
{
    int width_less_1;
    int end_x;

    width_less_1 = Get_String_Width(text) - 1;
    end_x = Draw_String(x - width_less_1, y, text);
    return end_x;
}

/*
 * Draw_String_Centered: game logic. Draws text (near, DS) centred on x, starting it at x - width / 2;
 * Returns the end x.
 */
int far Draw_String_Centered(int x, int y, char *text)
{
    int width;
    int end_x;

    width = Get_String_Width(text);
    end_x = Draw_String(x - width / 2, y, text);
    return end_x;
}

/*
 * Draw_Number_Right: game logic. The right-aligned Draw_Number: draws value in decimal ending at x;
 * returns the end x.
 */
int far Draw_Number_Right(int x, int y, int value)
{
    char number[10];
    int end_x;

    itoa(value, number, 10);
    end_x = Draw_String_Right(x, y, number);
    return end_x;
}

/*
 * the end x.
 * Draw_Number_Centered: game logic. The centred Draw_Number: draws value in decimal centred on x; returns
 * the end x.
 */
int far Draw_Number_Centered(int x, int y, int value)
{
    char number[10];
    int end_x;

    itoa(value, number, 10);
    end_x = Draw_String_Centered(x, y, number);
    return end_x;
}

/*
 * Draw_Long_Number_Right: game logic. The right-aligned Draw_Long_Number: draws a long value in decimal ending at
 * x; returns the end x.
 */
int far Draw_Long_Number_Right(int x, int y, long value)
{
    char number[10];
    int end_x;

    ltoa(value, number, 10);
    end_x = Draw_String_Right(x, y, number);
    return end_x;
}

/*
 * Draw_Clipped_Number: game logic. The clipped Draw_Number: draws value in decimal at (x, y) inside the
 * clip window (FUN_0D400); returns the end x.
 */
int far Draw_Clipped_Number(int x, int y, int value)
{
    char number[10];
    int end_x;

    itoa(value, number, 10);
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end_x = ((int (far *)(int, int, char *))FUN_0D400)(x, y, number);
    return end_x;
}

/*
 * Draw_Clipped_Long_Number: game logic. The clipped Draw_Long_Number: draws a long value in decimal at (x, y) inside
 * the clip window; returns the end x.
 */
int far Draw_Clipped_Long_Number(int x, int y, long value)
{
    char number[10];
    int end_x;

    ltoa(value, number, 10);
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end_x = ((int (far *)(int, int, char *))FUN_0D400)(x, y, number);
    return end_x;
}

/*
 * Draw_Clipped_String_Right: game logic. The clipped Draw_String_Right: draws text ending at x inside the clip window;
 * returns the end x.
 */
int far Draw_Clipped_String_Right(int x, int y, char *text)
{
    int width_less_1;
    int end_x;

    width_less_1 = Get_String_Width(text) - 1;
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end_x = ((int (far *)(int, int, char *))FUN_0D400)(x - width_less_1, y, text);
    return end_x;
}

/*
 * Draw_Clipped_String_Centered: game logic. The clipped Draw_String_Centered: draws text centred on x inside the clip window;
 * returns the end x.
 * returns the end x.
 */
int far Draw_Clipped_String_Centered(int x, int y, char *text)
{
    int width;
    int end_x;

    width = Get_String_Width(text);
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end_x = ((int (far *)(int, int, char *))FUN_0D400)(x - width / 2, y, text);
    return end_x;
}

/*
 * Draw_Clipped_Number_Right: game logic. The clipped Draw_Number_Right: draws value in decimal ending at x inside the
 * clip window; returns the end x.
 */
int far Draw_Clipped_Number_Right(int x, int y, int value)
{
    char number[10];
    int end_x;

    itoa(value, number, 10);
    end_x = Draw_Clipped_String_Right(x, y, number);
    return end_x;
}

/*
 * Draw_Clipped_Long_Number_Right: game logic. The clipped Draw_Long_Number_Right: draws a long value in decimal ending at x
 * inside the clip window; returns the end x.
 */
int far Draw_Clipped_Long_Number_Right(int x, int y, long value)
{
    char number[10];
    int end_x;

    ltoa(value, number, 10);
    end_x = Draw_Clipped_String_Right(x, y, number);
    return end_x;
}

/*
 * Draw_Justified_String: game logic. Draws text at (x, y) justified to width pixels (Draw_Styled_String), a
 * negative width taken as 0 (not justified).
 */
void far Draw_Justified_String(int x, int y, char *text, int width)
{
    if (width < 0) {
        width = 0;
    }
    Draw_Styled_String(x, y, text, width);
}

/*
 * Draw_String: game logic. Draws text (near, DS) at (x, y) in the current font and style, not
 * justified. Returns in AX the end x that Draw_Styled_String leaves there (Draw_Unstyled_String's).
 */
int far Draw_String(int x, int y, char *text)
{
    /* no return statement: callers take Draw_Styled_String's AX (Draw_Unstyled_String's end x) as the result */
    Draw_Styled_String(x, y, text, 0);
}

/*
 * Draw_Styled_String: game logic. Draws text (near, DS) at (x, y) in the current font with its style,
 * justified to width pixels unless width is 0: first, if the font has a style, the style's
 * copies with every current colour set to text_shadow_color and colour index 0 transparent
 * (text_background_transparent = 1), after which it restores the colour block in use; then the
 * text itself, opaque, its colour codes obeyed. Leaves Draw_Unstyled_String's end x in AX.
 */
void far Draw_Styled_String(int x, int y, char *text, int width)
{
    int style;
    int i;

    style = Far_Peek_Byte(fonts_seg, 0x12);
    if (style != 0) {
        for (i = 0; i < 0x10; i++) {
            Far_Poke_Byte(fonts_seg, i, text_shadow_color);
        }
        text_background_transparent = 1;
        if (style != 2) {
            Draw_Unstyled_String(x + 1, y + 1, text, 0, width);
            Draw_Unstyled_String(x, y + 1, text, 0, width);
            Draw_Unstyled_String(x + 1, y, text, 0, width);
        }
        if (style != 1 && style != 3) {
            Draw_Unstyled_String(x - 1, y, text, 0, width);
            Draw_Unstyled_String(x - 1, y - 1, text, 0, width);
            Draw_Unstyled_String(x, y - 1, text, 0, width);
        }
        if (style == 3 || style == 5) {
            Draw_Unstyled_String(x + 2, y + 2, text, 0, width);
            Draw_Unstyled_String(x + 1, y + 2, text, 0, width);
            Draw_Unstyled_String(x + 2, y + 1, text, 0, width);
        }
        if (style > 3) {
            Draw_Unstyled_String(x + 1, y - 1, text, 0, width);
            Draw_Unstyled_String(x - 1, y + 1, text, 0, width);
        }
        if (style == 5) {
            Draw_Unstyled_String(x + 2, y, text, 0, width);
            Draw_Unstyled_String(x, y + 2, text, 0, width);
        }
        Select_Color_Block(Far_Peek_Byte(fonts_seg, 0x13));
    }
    text_background_transparent = 0;
    Draw_Unstyled_String(x, y, text, 1, width);
}

/*
 * Draw_Unstyled_String: game logic. Draws one copy of text (near, DS) at (x, y), without the font's style,
 * a character at a time with Draw_Char, or with Draw_Char_Transparent (colour index 0
 * transparent) while text_background_transparent is set; the glyphs must lie on the screen.
 * Obeys the text codes, the colour codes only when use_color_codes is nonzero. A nonzero width
 * justifies the first line to width pixels, spreading the pixels left over among its spaces.
 * Returns the x after the last character, the pen's x (pen_x).
 */
int far Draw_Unstyled_String(int x, int y, char *text, int use_color_codes, int width)
{
    int pos;
    int ch;
    int space_count;
    int spaces_drawn;
    int leftover;
    int extra_per_space;
    int scan;

    pos = 0;
    pen_x = x;
    pen_y = y;
    if (width != 0) {
        spaces_drawn = 0;
        leftover = 0;
        scan = 0;
        space_count = 0;
        /* count the spaces of the first line */
        for (; text[scan] != 0 && text[scan] != 0x0D && text[scan] != 0x14 && text[scan] != 0x19 &&
               text[scan] != 0x15 && text[scan] != 0x1D; scan++) {
            if (text[scan] == ' ') {
                space_count++;
            }
        }
        if (space_count == 0) {
            width = 0;
        }
        /* the pixels to spread among the spaces */
        width -= Get_String_Width(text);
        if (width <= 0) {
            width = 0;
        } else {
            leftover = width % space_count;
            extra_per_space = width / space_count;
        }
    }
    for (; (ch = text[pos]) != 0; pos++) {
        switch (ch) {
        case 1:
            if (use_color_codes) {
                Select_Color_Block_0();
            }
            break;
        case 2:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case 3:
            if (use_color_codes) {
                Toggle_Color_Block_2();
            }
            break;
        case 4:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case 0x0D:
        case 0x14:
            /* new line */
            pen_y += Far_Peek_Word(fonts_seg, 0x44);
            pen_x = x;
            break;
        case 0x19:
        case 0x1D:
            /* tab: x to the line's start plus the next byte */
            pen_x = x + (unsigned char)text[pos + 1];
            pos++;
            break;
        case 0x15:
            return pen_x;
        default:
            if (text_background_transparent == 0) {
                pen_x = Draw_Char(pen_x, pen_y, ch);
            } else {
                pen_x = Draw_Char_Transparent(pen_x, pen_y, ch);
            }
            /* justified: widen each space, the first leftover ones by a pixel more */
            if (width != 0 && ch == ' ') {
                pen_x += extra_per_space;
                if (spaces_drawn < leftover) {
                    pen_x++;
                }
                spaces_drawn++;
            }
            break;
        }
    }
    return pen_x;
}

/*
 * Set_Text_Background_Transparent: game logic. Sets text_background_transparent, so that Draw_Unstyled_String draws text with
 * colour index 0 transparent (Draw_Char_Transparent). Nothing in the game calls it.
 */
void far Set_Text_Background_Transparent(void)
{
    text_background_transparent = 1;
}

/*
 * Select_Color_Block_0: game logic. Text code 1: colour block 0.
 */
void far Select_Color_Block_0(void)
{
    Select_Color_Block(0);
}

/*
 * Toggle_Color_Block_1: game logic. Text codes 2 and 4: colour block 1, or back to block 0 if block 1 is
 * in use.
 */
void far Toggle_Color_Block_1(void)
{
    Select_Color_Block(Far_Peek_Byte(fonts_seg, 0x13) == 1 ? 0 : 1);
}

/*
 * Toggle_Color_Block_2: game logic. Text code 3: colour block 2, or back to block 0 if block 2 is in use.
 */
void far Toggle_Color_Block_2(void)
{
    Select_Color_Block(Far_Peek_Byte(fonts_seg, 0x13) == 2 ? 0 : 2);
}

/*
 * Select_Color_Block: game logic. Makes colour block 0-2 the current colours: copies its 16 bytes
 * (14h + 16 * block) to 00h-0Fh as eight words, and records it as the block in use (13h).
 */
void far Select_Color_Block(int block)
{
    int block_offset;
    int i;

    block_offset = block * 16 + 0x14;
    for (i = 0; i < 0x10; i += 2) {
        Far_Poke_Word(fonts_seg, i, Far_Peek_Word(fonts_seg, i + block_offset));
    }
    Far_Poke_Byte(fonts_seg, 0x13, block);
}

/*
 * FUN_0D0F5: game logic, debug output. Unless the debug keys are disabled (Is_Debug_Disabled() == 1,
 * when it returns 0), draws text and then value in decimal in boxes (FUN_0D2B8) at (x, y) in
 * units of 10 pixels, the number just right of the text, in font 0 with colour set 0; then
 * restores the font and first colour set it found (cur_font, font_color_set_0). The text's length it
 * counts goes unused. Returns nothing useful otherwise.
 */
int far FUN_0D0F5(int x, int y, int value, char *text)
{
    char number[16];
    int w;
    int saved_E818;
    int saved_E81A;
    int i;

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    for (i = 0; text[i] != 0; i++) {
    }
    saved_E81A = cur_font;
    saved_E818 = font_color_set_0;
    /* the call pushes two words, MOM.H declares three */
    ((void (far *)(int, int))Set_Font)(0, 0);
    FUN_0D2B8(x, y, text);
    w = (Get_String_Width(text) + 2) / 10;
    itoa(value, number, 10);
    FUN_0D2B8(x + w + 1, y, number);
    ((void (far *)(int, int))Set_Font)(saved_E81A, saved_E818);
}

/*
 * FUN_0D192: game logic, debug output. Unless the debug keys are disabled (then returns 0),
 * draws text in a box at (10x, 10y) (FUN_0D2B8).
 */
int far FUN_0D192(int x, int y, char *text)
{
    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    FUN_0D2B8(x, y, text);
}

/*
 * FUN_0D1B6: game logic, debug output. Unless the debug keys are disabled (then returns 0),
 * copies the far string unit into near_buffer and draws it in a box at (10x, 10y).
 */
int far FUN_0D1B6(int x, int y, void far *unit)
{
    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    Far_String_Copy(near_buffer, 0, unit);
    FUN_0D2B8(x, y, near_buffer);
}

/*
 * FUN_0D1F0: game logic, debug output. Unless the debug keys are disabled (then returns 0),
 * draws value in decimal in a box at (10x, 10y).
 */
int far FUN_0D1F0(int x, int y, int value)
{
    char number[16];

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    itoa(value, number, 10);
    FUN_0D2B8(x, y, number);
}

/*
 * FUN_0D22D: game logic, debug output. The long FUN_0D1F0: draws a long value in decimal in a
 * box at (10x, 10y).
 */
int far FUN_0D22D(int x, int y, long value)
{
    char number[16];

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    ltoa(value, number, 10);
    FUN_0D2B8(x, y, number);
}

/*
 * FUN_0D26D: game logic, debug output. The unsigned FUN_0D1F0: draws an unsigned value in
 * decimal (ultoa) in a box at (10x, 10y).
 */
int far FUN_0D26D(int x, int y, unsigned value)
{
    unsigned long n;
    char number[16];

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    n = value;
    ultoa(n, number, 10);
    FUN_0D2B8(x, y, number);
}

/*
 * FUN_0D2B8: game logic, debug output. Draws text in a box at (10x, 10y) on both screen pages,
 * so that it shows at once and survives the next page flip: a rectangle of colour 0 three
 * pixels larger than the text (Fill_Clipped_Rectangle) and the text one pixel in from (10x, 10y), in font 0
 * with colour set 0, the clip window opened to the whole 320x200 screen. Restores the page
 * drawn to (draw_page_seg), the clip window, the font and its first colour set.
 */
void far FUN_0D2B8(int x, int y, char *text)
{
    int saved_E818;
    int saved_E81A;
    int left;
    int top;
    int right;
    int bottom;
    int saved_76EC;

    saved_76EC = draw_page_seg;
    x = x * 10;
    y = y * 10;
    left = clip_left;
    top = clip_top;
    right = clip_right;
    bottom = clip_bottom;
    Set_Window(0, 0, 0x13F, 0xC7);
    saved_E81A = cur_font;
    saved_E818 = font_color_set_0;
    /* the call pushes two words, MOM.H declares three */
    ((void (far *)(int, int))Set_Font)(0, 0);
    /* draw on the page being shown ... */
    Set_Draw_To_Shown_Page();
    Fill_Clipped_Rectangle(x - 3, y - 3, x + Get_String_Width(text) + 4, y + Far_Peek_Byte(fonts_seg, 0x10) + 5, 0);
    FUN_0D400(x + 1, y + 1, text);
    /* ... and on the back page */
    Set_Draw_To_Back_Page();
    Fill_Clipped_Rectangle(x - 3, y - 3, x + Get_String_Width(text) + 4, y + Far_Peek_Byte(fonts_seg, 0x10) + 5, 0);
    FUN_0D400(x + 1, y + 1, text);
    Set_Window(left, top, right, bottom);
    ((void (far *)(int, int))Set_Font)(saved_E81A, saved_E818);
    draw_page_seg = saved_76EC;
}

/*
 * FUN_0D400: game logic. The clipped Draw_Styled_String, not justified: draws the style's copies of
 * text (near, DS) in colour text_shadow_color and then the text at (x, y), each with FUN_0D5BA, inside the
 * clip window. Colour index 0 is drawn in the copies too. Leaves FUN_0D5BA's end x in AX.
 */
void far FUN_0D400(int x, int y, char *text)
{
    int style;
    int i;

    style = Far_Peek_Byte(fonts_seg, 0x12);
    if (style != 0) {
        for (i = 0; i < 0x10; i++) {
            Far_Poke_Byte(fonts_seg, i, text_shadow_color);
        }
        if (style != 2) {
            FUN_0D5BA(x + 1, y + 1, text, 0);
            FUN_0D5BA(x, y + 1, text, 0);
            FUN_0D5BA(x + 1, y, text, 0);
        }
        if (style != 1 && style != 3) {
            FUN_0D5BA(x - 1, y, text, 0);
            FUN_0D5BA(x - 1, y - 1, text, 0);
            FUN_0D5BA(x, y - 1, text, 0);
        }
        if (style == 3 || style == 5) {
            FUN_0D5BA(x + 2, y + 2, text, 0);
            FUN_0D5BA(x + 1, y + 2, text, 0);
            FUN_0D5BA(x + 2, y + 1, text, 0);
        }
        if (style > 3) {
            FUN_0D5BA(x + 1, y - 1, text, 0);
            FUN_0D5BA(x - 1, y + 1, text, 0);
        }
        if (style == 5) {
            FUN_0D5BA(x + 2, y, text, 0);
            FUN_0D5BA(x, y + 2, text, 0);
        }
        Select_Color_Block(Far_Peek_Byte(fonts_seg, 0x13));
    }
    FUN_0D5BA(x, y, text, 1);
}

/*
 * FUN_0D5BA: game logic. The clipped Draw_Unstyled_String, one line only: draws text (near, DS) at
 * (x, y) a character at a time with FUN_0D6D3, which clips each to the window, obeying the
 * colour codes when flag is nonzero and stopping at the end or at any other text code.
 * Returns the x after the last character; for a line wholly outside the window it draws
 * nothing and returns 0 (above or below), x (right of it) or x + the text's width (left of it).
 */
int far FUN_0D5BA(int x, int y, char *text, int flag)
{
    int i;
    int h;
    int w;
    int c;

    i = 0;
    pen_x = x;
    pen_y = y;
    h = Far_Peek_Word(fonts_seg, 0x10);
    if (y > clip_bottom) {
        return 0;
    }
    if (y + h <= clip_top) {
        return 0;
    }
    if (x > clip_right) {
        return x;
    }
    w = Get_String_Width(text);
    if (x + w < clip_left) {
        return x + w;
    }
    for (; (c = text[i]) != 0; i++) {
        switch (c) {
        case 1:
            if (flag) {
                Select_Color_Block_0();
            }
            break;
        case 2:
            if (flag) {
                Toggle_Color_Block_1();
            }
            break;
        case 3:
            if (flag) {
                Toggle_Color_Block_2();
            }
            break;
        case 4:
            if (flag) {
                Toggle_Color_Block_1();
            }
            break;
        case 0x0D:
        case 0x14:
        case 0x19:
        case 0x1D:
        case 0x15:
            goto done;
        default:
            pen_x = FUN_0D6D3(pen_x, pen_y, c);
            break;
        }
    }
done:
    return pen_x;
}

/*
 * FUN_0D6D3: game logic. Draws character c (20h-7Eh) of the current font at (x, y), clipped to
 * the clip window: whole with Draw_Char when it lies inside, else the part inside with
 * Draw_Clipped_Glyph, or nothing when no column of it is inside. Returns the next character's x:
 * x + its width + the font's gap between characters, measured before clipping; x itself for a
 * character outside the font.
 * The routine is an even number of bytes, which keeps FUN_0DB23's word-aligned switch table
 * where the executable has it.
 */
int far FUN_0D6D3(int x, int y, int c)
{
    int adv;
    int skipx;
    int h;
    int w;
    int spacing;
    int glyph;
    int skipy;
    int rows;

    glyph = c - 0x20;
    if (glyph < 0 || glyph > 0x5E) {
        return x;
    }
    /* Assembly: DS switched to the font segment fonts_seg (ASSEMBLY.md). */
    asm {
        /* DS = the font's segment; the locals stay reachable through SS:BP */
        push ds
        mov ax, fonts_seg
        mov ds, ax
        /* the font's height and its gap between characters */
        mov ax, ds:[0x10]
        mov h, ax
        mov ax, ds:[0x48]
        mov spacing, ax
        /* the glyph's width, a byte from the table at 4Ah */
        mov bx, glyph
        mov al, [bx+0x4A]
        xor ah, ah
        mov w, ax
        /* back to the data segment */
        pop ds
    }
    /* wholly inside the clip window: draw it whole */
    if (x >= clip_left && x + w <= clip_right && y >= clip_top && y + h <= clip_bottom) {
        adv = Draw_Char(x, y, c);
    } else {
        adv = x + w + spacing;
        /* cut the columns left of the window */
        if (x < clip_left) {
            skipx = clip_left - x;
            if (skipx >= w) {
                goto done;
            }
            x = clip_left;
            w -= skipx;
        } else {
            skipx = 0;
        }
        /* and right of it */
        if (x + w > clip_right) {
            w = clip_right + 1 - x;
            if (w < 1) {
                goto done;
            }
        }
        /* the rows above it, and below it */
        if (y < clip_top) {
            skipy = clip_top - y;
            y = clip_top;
        } else {
            skipy = 0;
        }
        rows = (y + h > clip_bottom) ? clip_bottom + 1 - y : h;
        Draw_Clipped_Glyph(x, y, glyph, skipx, w, skipy, rows);
    }
done:
    return adv;
}

/*
 * Get_Current_Font: game logic. Returns the current font, 0-7, as Set_Font recorded it (cur_font).
 */
int far Get_Current_Font(void)
{
    int font;

    /* through a local: a plain return of cur_font compiles to fewer bytes */
    font = cur_font;
    return font;
}

/*
 * Get_Font_Color_Set_0: game logic. Returns the colour set (0-15) of the current font's current colours and
 * colour block 0 (font_color_set_0).
 */
int far Get_Font_Color_Set_0(void)
{
    int color_set;

    /* through a local, as Get_Current_Font */
    color_set = font_color_set_0;
    return color_set;
}

/*
 * Get_Font_Color_Set_1: game logic. Returns the colour set (0-15) of the current font's colour block 1
 * (font_color_set_1).
 */
int far Get_Font_Color_Set_1(void)
{
    int color_set;

    /* through a local, as Get_Current_Font */
    color_set = font_color_set_1;
    return color_set;
}

/*
 * Get_Font_Color_Set_2: game logic. Returns the colour set (0-15) of the current font's colour block 2
 * (font_color_set_2).
 */
int far Get_Font_Color_Set_2(void)
{
    int color_set;

    /* through a local, as Get_Current_Font */
    color_set = font_color_set_2;
    return color_set;
}

/*
 * FUN_0D849: game logic. Copies the far string unit into near_buffer at offset.
 */
void far FUN_0D849(int offset, struct Spell_Data far *unit)
{
    Far_String_Copy(near_buffer + offset, 0, unit);
}

/*
 * FUN_0D866: game logic. Returns the current font's line gap in effect: its line advance less
 * its height.
 */
int far FUN_0D866(void)
{
    int value;

    value = Far_Peek_Byte(fonts_seg, 0x44) - Far_Peek_Word(fonts_seg, 0x10);
    return value;
}

/*
 * Trim_String: game logic. Trims the string str (near, DS) in place: moves it left past its
 * leading spaces and cuts off its trailing space (the last character, if a space). Used on a
 * typed-in wizard's or city's name.
 */
void far Trim_String(char *str)
{
    int leading;
    int trailing_space;
    int i;

    for (leading = 0; str[leading] == ' '; leading++)
        ;
    strcpy(str, str + leading);
    for (i = 0, trailing_space = -1; str[i] != 0; i++) {
        if (str[i] == ' ')
            trailing_space = i;
        else
            trailing_space = -1;
    }
    if (trailing_space != -1)
        str[trailing_space] = 0;
}

/*
 * FUN_0D8F9: game logic. Draws text at (x, y) into the bitmap at segment colour, not justified
 * (FUN_0D915). The argument named colour is the bitmap's segment, which Draw_Char_To_Bitmap draws into.
 */
void far FUN_0D8F9(int x, int y, char *text, int colour)
{
    FUN_0D915(x, y, text, 0, colour);
}

/*
 * FUN_0D915: game logic. Draw_Styled_String into a bitmap: draws the style's copies of text in colour
 * text_shadow_color and then the text at (x, y), justified to width unless 0, with FUN_0DB23 into the
 * bitmap at segment colour.
 */
void far FUN_0D915(int x, int y, char *text, int width, int colour)
{
    int style;
    int i;

    style = Far_Peek_Byte(fonts_seg, 0x12);
    if (style != 0) {
        for (i = 0; i < 0x10; i++) {
            Far_Poke_Byte(fonts_seg, i, text_shadow_color);
        }
        if (style != 2) {
            FUN_0DB23(x + 1, y + 1, text, 0, width, colour);
            FUN_0DB23(x, y + 1, text, 0, width, colour);
            FUN_0DB23(x + 1, y, text, 0, width, colour);
        }
        if (style != 1 && style != 3) {
            FUN_0DB23(x - 1, y, text, 0, width, colour);
            FUN_0DB23(x - 1, y - 1, text, 0, width, colour);
            FUN_0DB23(x, y - 1, text, 0, width, colour);
        }
        if (style == 3 || style == 5) {
            FUN_0DB23(x + 2, y + 2, text, 0, width, colour);
            FUN_0DB23(x + 1, y + 2, text, 0, width, colour);
            FUN_0DB23(x + 2, y + 1, text, 0, width, colour);
        }
        if (style > 3) {
            FUN_0DB23(x + 1, y - 1, text, 0, width, colour);
            FUN_0DB23(x - 1, y + 1, text, 0, width, colour);
        }
        if (style == 5) {
            FUN_0DB23(x + 2, y, text, 0, width, colour);
            FUN_0DB23(x, y + 2, text, 0, width, colour);
        }
        Select_Color_Block(Far_Peek_Byte(fonts_seg, 0x13));
    }
    FUN_0DB23(x, y, text, 1, width, colour);
}

/*
 * FUN_0DB23: game logic. Draw_Unstyled_String into a bitmap: draws each character with
 * Draw_Char_To_Bitmap(x, y, c, colour), colour being the bitmap's segment. Obeys the same codes except
 * 19h, which it draws as a character. Returns the x after the last character.
 */
int far FUN_0DB23(int x, int y, char *text, int flag, int width, int colour)
{
    int i;
    int c;
    int spaces;
    int k;
    int rem;
    int extra;
    int j;

    i = 0;
    pen_x = x;
    pen_y = y;
    if (width != 0) {
        k = 0;
        rem = 0;
        j = 0;
        spaces = 0;
        for (; text[j] != 0 && text[j] != 0x0D && text[j] != 0x14 && text[j] != 0x19 &&
               text[j] != 0x15 && text[j] != 0x1D; j++) {
            if (text[j] == ' ') {
                spaces++;
            }
        }
        if (spaces == 0) {
            width = 0;
        }
        width -= Get_String_Width(text);
        if (width <= 0) {
            width = 0;
        } else {
            rem = width % spaces;
            extra = width / spaces;
        }
    }
    for (; (c = text[i]) != 0; i++) {
        switch (c) {
        case 1:
            if (flag) {
                Select_Color_Block_0();
            }
            break;
        case 2:
            if (flag) {
                Toggle_Color_Block_1();
            }
            break;
        case 3:
            if (flag) {
                Toggle_Color_Block_2();
            }
            break;
        case 4:
            if (flag) {
                Toggle_Color_Block_1();
            }
            break;
        case 0x0D:
        case 0x14:
            pen_y += Far_Peek_Word(fonts_seg, 0x44);
            pen_x = x;
            break;
        case 0x1D:
            pen_x = x + (unsigned char)text[i + 1];
            i++;
            break;
        case 0x15:
            return pen_x;
        default:
            pen_x = Draw_Char_To_Bitmap(pen_x, pen_y, c, colour);
            if (width != 0 && c == ' ') {
                pen_x += extra;
                if (k < rem) {
                    pen_x++;
                }
                k++;
            }
            break;
        }
    }
    return pen_x;
}

/*
 * FUN_0DCCC: game logic. The right-aligned FUN_0D8F9: draws text into the bitmap colour so
 * that it ends at x. Returns the AX that FUN_0D8F9 leaves.
 */
int far FUN_0DCCC(int x, int y, char *text, int colour)
{
    int w;
    int end;

    w = Get_String_Width(text) - 1;
    /* FUN_0D8F9 is defined void, but this routine returns the AX it leaves */
    end = ((int (far *)(int, int, char *, int))FUN_0D8F9)(x - w, y, text, colour);
    return end;
}

/*
 * FUN_0DD03: game logic. The centred FUN_0D8F9: draws text into the bitmap colour centred on
 * x. Returns the AX that FUN_0D8F9 leaves.
 */
int far FUN_0DD03(int x, int y, char *text, int colour)
{
    int w;
    int end;

    w = Get_String_Width(text);
    /* FUN_0D8F9 is defined void, but this routine returns the AX it leaves */
    end = ((int (far *)(int, int, char *, int))FUN_0D8F9)(x - w / 2, y, text, colour);
    return end;
}

/*
 * FUN_0DD40: game logic. Draws text into the bitmap colour justified to width pixels
 * (FUN_0D915), a negative width taken as 0.
 */
void far FUN_0DD40(int x, int y, char *text, int width, int colour)
{
    if (width < 0) {
        width = 0;
    }
    FUN_0D915(x, y, text, width, colour);
}

/*
 * FUN_0DD64: game logic. Draw_Far_String into a bitmap: copies the far string unit into near_buffer and
 * draws it at (x, y) into the bitmap colour (FUN_0D8F9).
 */
void far FUN_0DD64(int x, int y, void far *unit, int colour)
{
    Far_String_Copy(near_buffer, 0, unit);
    FUN_0D8F9(x, y, near_buffer, colour);
}

/*
 * FUN_0DD92: game logic. The right-aligned FUN_0DD64: draws the far string into the bitmap
 * colour ending at x (FUN_0DCCC).
 */
void far FUN_0DD92(int x, int y, void far *unit, int colour)
{
    Far_String_Copy(near_buffer, 0, unit);
    FUN_0DCCC(x, y, near_buffer, colour);
}

/*
 * FUN_0DDC0: game logic. The centred FUN_0DD64: draws the far string into the bitmap colour
 * centred on x (FUN_0DD03).
 */
void far FUN_0DDC0(int x, int y, void far *unit, int colour)
{
    Far_String_Copy(near_buffer, 0, unit);
    FUN_0DD03(x, y, near_buffer, colour);
}

/*
 * FUN_0DDEE: game logic. The justified FUN_0DD64: draws the far string into the bitmap colour
 * justified to width pixels (FUN_0DD40).
 */
void far FUN_0DDEE(int x, int y, struct Spell_Data far *unit, int width, int colour)
{
    Far_String_Copy(near_buffer, 0, unit);
    FUN_0DD40(x, y, near_buffer, width, colour);
}

