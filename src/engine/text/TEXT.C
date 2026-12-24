/*
 * Segment at file offset 0xC540: text. Sets the current font's style, colours and spacing, and
 * draws strings, numbers and names with it: plain, right-aligned, centred, justified to a
 * width, clipped to the clip window, into a bitmap, and boxed debug text.
 *
 * Every routine here is game logic. None touches a port, an interrupt or video memory itself:
 * the characters are drawn by FONT.ASM's routines (Draw_Char, Draw_Char_Transparent, Draw_Char_To_Bitmap,
 * Draw_Clipped_Glyph) on the screen page that draw_page_seg points at, and the font is read and written through
 * Far_Peek_Byte, Far_Peek_Word, Far_Poke_Byte and Far_Poke_Word (byte and word at segment:offset). The one
 * piece of inline assembly, in Draw_Clipped_Char, reads the font with DS switched to its segment.
 *
 * The current font lives at segment fonts_seg (FONT.ASM gives the whole layout):
 *   00h-0Fh  current colours (the DAC entry drawn for each of a glyph's 16 colour indices)
 *   10h      height, 12h style (byte), 13h colour block in use (byte)
 *   14h-43h colour blocks 0, 1 and 2, 16 bytes each, which the text's codes TEXT_COLOR_BLOCK_0 to
 *   TEXT_COLOR_BLOCK_1_2 select 44h      line advance, 46h line gap, 48h gap between characters
 *   4Ah-A9h  widths of characters 20h-7Fh, a byte each
 * color_sets_seg is the segment of the palette's 16 colour sets of 16 entries each.
 *
 * The style (12h) draws copies of the text in the shadow colour text_shadow_color before the text:
 *   1 one pixel down-right, 2 one pixel up-left, 3 two pixels down-right, 4 a one-pixel
 *   outline all round, 5 the outline and two pixels down-right; 0 none.
 *
 * TYPES.H lists the text codes (TEXT_COLOR_BLOCK_0 to TEXT_TAB_2).
 *
 * The clip window is clip_left (left), clip_top (top), clip_right (right), clip_bottom (bottom), inclusive.
 * pen_x and pen_y are the pen's x and y while a string is drawn.
 */
#include "GLOBALS.H"
char saved_color_set_backgrounds[16];        /* colour 0 of each of color_sets_seg's 16 colour sets */
char saved_font_backgrounds[4];         /* colour 0 of the current colours and colour blocks 0, 1, 2 */
int font_color_set_2;             /* colour set 0-15 of colour block 2 */
int font_color_set_1;             /* colour set 0-15 of colour block 1 */
int font_color_set_0;             /* colour set 0-15 of the current colours and colour block 0 */
int cur_font;             /* 0-7 */
int pen_y;
int pen_x;
int fonts_seg;             /* FONTS.LBX entry 0: the current font, then fonts 0-7 */
int unused_fonts_entry_1_seg;             /* FONTS.LBX entry 1 */
int cursor_shapes_seg;             /* 16 cursor shapes, 16 paragraphs each */
int palette_table_40_seg;             /* 100h bytes from paragraph 40h of the loaded palette entry, between
                                         the colour sets and the cursor shapes; read only to find
                                         cursor_shapes_seg */
int color_sets_seg;             /* 16 colour sets of 16 DAC entries each */
int draw_page_seg = -0x6000;   /* 0xA000, VGA_SEGMENT: drawing starts on screen page 0 */
int shown_page = 0;         /* the screen page shown, 0 or 1 */
char left_plane_masks[4] = {15, 14, 12, 8};       /* map-mask bits of planes n to 3 */
char right_plane_masks[4] = {1, 3, 7, 15};         /* map-mask bits of planes 0 to n */
char plane_masks[4] = {1, 2, 4, 8};          /* map-mask bit of plane n */
char color_cycle[64] = {0};
char random_table[256] =
    ")$?\005bmW/S\021Jrr<jl3'\\=\010\015?\032%_\016\035\0078H_3\023NID<\014' \004[~\0129& ]UL}\027vF<"
    "\024\016\012\013\035\\/3 \033QoAy7~\023J3w\037~J]-P\025sEAgQlE183<\"#v#\022\036b\014 [1K\032\003"
    ":s\036J,\001\177F\032Vj\0003kJMT@hW?\025W\177.]\017g\004pXJb\177j\020aNR\037\036\035\027ssg\036q"
    "\005PKx\002Xi:-TLJ\023\0374u\037\015uVT U%Z\1776P3#uMPT\021.HT\020vgZ\036+fAx,y\002\010E\016`Q"
    "\001Ub\016?|\006\026\010<4\003 \030q\023[eUO2\006?j\026yGk\005\026t\017Z\0270hiUxKKQXiw";
int text_shadow_color = 0;         /* colour of the style's shadow and outline copies */
int text_background_transparent = 0;         /* nonzero: Draw_Unstyled_String draws with
                                                Draw_Char_Transparent (colour index 0 transparent) */

/*
 * Makes font current with its three colour sets (Set_Font) and gives it style 1, a shadow one
 * pixel down-right. Some callers pass only the first two or three arguments, as they do to
 * Set_Font_Style_Shadow_Up and Set_Font_Style_Outline.
 */
void far Set_Font_Style_Shadow_Down(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, FONT_STYLE, FONT_SHADOW_DOWN);
}

/*
 * Set_Font_Style_Shadow_Down with style 2, a shadow one pixel up-left.
 */
void far Set_Font_Style_Shadow_Up(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, FONT_STYLE, FONT_SHADOW_UP);
}

/*
 * Set_Font_Style_Shadow_Down with style 3, a shadow two pixels down-right. Nothing calls it.
 */
void far Unused_Set_Font_Shadow_Heavy(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, FONT_STYLE, FONT_SHADOW_HEAVY);
}

/*
 * Set_Font_Style_Shadow_Down with style 4, a one-pixel outline all round.
 */
void far Set_Font_Style_Outline(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, FONT_STYLE, FONT_OUTLINE);
}

/*
 * Set_Font_Style_Shadow_Down with style 5, the outline and a shadow two pixels down-right.
 */
void far Set_Font_Style_Outline_Heavy(int font, int color_set_0, int color_set_1, int color_set_2)
{
    Set_Font(font, color_set_0, color_set_1, color_set_2);
    Far_Poke_Byte(fonts_seg, FONT_STYLE, FONT_OUTLINE_HEAVY);
}

/*
 * Sets the colour (a DAC entry) of the font style's shadow and outline copies
 * (text_shadow_color).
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
    Far_Poke_Word(fonts_seg, FONT_LINE_ADVANCE, Far_Peek_Word(fonts_seg, FONT_HEIGHT) + gap);
}

/*
 * Sets the width of the space, the first of the widths, in the current font.
 */
void far Set_Font_Space_Width(int width)
{
    Far_Poke_Byte(fonts_seg, FONT_WIDTHS, width);
}

/*
 * Sets the current font's gap between characters (48h).
 */
void far Set_Font_Char_Spacing(int gap)
{
    Far_Poke_Word(fonts_seg, FONT_CHAR_GAP, gap);
}

/*
 * Writes the eight signed bytes of colors into the current colours as words: colour 2i gets
 * colors[i], colour 2i + 1 its sign (0 or FFh). Nothing calls it.
 */
void far Unused_Set_Font_Color_Words(char *colors)
{
    int i;

    for (i = 0; i < 8; i++) {
        /* LATENT BUG: would set only the even current colours, to colors[0]-colors[7], and the
           odd ones to 0 or FFh, instead of copying all 16. It reads colors a byte at a time but
           writes each as a word with Far_Poke_Word; nothing calls it */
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
    int unused_set_offset;
    int i;

    unused_set_offset = 15 * 16;
    for (i = 0; i < 16; i++) {
        Far_Poke_Byte(color_sets_seg, i * 16, color);
    }
    Far_Poke_Byte(fonts_seg, 0, color);
    Far_Poke_Byte(fonts_seg, FONT_COLOR_BLOCKS, color);
    Far_Poke_Byte(fonts_seg, FONT_COLOR_BLOCKS + COLOR_SET_BYTES, color);
    Far_Poke_Byte(fonts_seg, FONT_COLOR_BLOCKS + 2 * COLOR_SET_BYTES, color);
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
    saved_font_backgrounds[1] = Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCKS);
    saved_font_backgrounds[2] = Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCKS + COLOR_SET_BYTES);
    saved_font_backgrounds[3] = Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCKS + 2 * COLOR_SET_BYTES);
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
    Far_Poke_Byte(fonts_seg, FONT_COLOR_BLOCKS, saved_font_backgrounds[1]);
    Far_Poke_Byte(fonts_seg, FONT_COLOR_BLOCKS + COLOR_SET_BYTES, saved_font_backgrounds[2]);
    Far_Poke_Byte(fonts_seg, FONT_COLOR_BLOCKS + 2 * COLOR_SET_BYTES, saved_font_backgrounds[3]);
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
int far Unused_Draw_Far_String_Right(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    /* no return statement (one adds a jump): callers take Draw_String_Right's AX, the end x */
    Draw_String_Right(x, y, near_buffer);
}

/*
 * The clipped Draw_Far_String: draws the far string text at (x, y) inside the clip window
 * (Draw_Clipped_String). Returns the end x.
 */
int far Draw_Far_String_Clipped(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    /* no return statement: callers take Draw_Clipped_String's AX, the end x */
    Draw_Clipped_String(x, y, near_buffer);
}

/*
 * The clipped Draw_Far_String_Centered: draws the far string text centred on x inside the clip window
 * (Draw_Clipped_String_Centered). Nothing calls it.
 */
void far Unused_Draw_Far_Str_Center_Clip(int x, int y, void far *text)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_Clipped_String_Centered(x, y, near_buffer);
}

/*
 * The clipped Unused_Draw_Far_String_Right: draws the far string text ending at x inside the clip window
 * (Draw_Clipped_String_Right). Nothing calls it.
 */
void far Unused_Draw_Far_Str_Right_Clip(int x, int y, void far *text)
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
 * The long Draw_Number: draws a long value in decimal at (x, y); returns the end x. Nothing
 * calls it.
 */
int far Unused_Draw_Long_Number(int x, int y, long value)
{
    char number[10];
    int end_x;

    /* LATENT BUG: a value of 1000000000 or more, or of -100000000 or less, would overrun
       number onto the stack. number holds 9 characters and the NUL, and ltoa writes ten
       characters for such a value; nothing calls it */
    ltoa(value, number, 10);
    end_x = Draw_String(x, y, number);
    return end_x;
}

/*
 * Draws text (near, DS) so that its last pixel column is x; returns the end x.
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
 * Draws text (near, DS) centred on x, starting it at x - width / 2; returns the end x.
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
 * The right-aligned Draw_Number: draws value in decimal ending at x; returns the end x.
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
 * The centred Draw_Number: draws value in decimal centred on x; returns the end x.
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
 * The right-aligned Unused_Draw_Long_Number: draws a long value in decimal ending at x; returns the
 * end x. Nothing calls it.
 */
int far Unused_Draw_Long_Number_Right(int x, int y, long value)
{
    char number[10];
    int end_x;

    /* LATENT BUG: a value of ten characters or more would overrun number onto the stack, as in
       Unused_Draw_Long_Number; nothing calls it */
    ltoa(value, number, 10);
    end_x = Draw_String_Right(x, y, number);
    return end_x;
}

/*
 * The clipped Draw_Number: draws value in decimal at (x, y) inside the clip window
 * (Draw_Clipped_String); returns the end x.
 */
int far Draw_Clipped_Number(int x, int y, int value)
{
    char number[10];
    int end_x;

    itoa(value, number, 10);
    end_x = Draw_Clipped_String(x, y, number);
    return end_x;
}

/*
 * The clipped Unused_Draw_Long_Number: draws a long value in decimal at (x, y) inside the clip window;
 * returns the end x. Nothing calls it.
 */
int far Unused_Draw_Clipped_Long_Number(int x, int y, long value)
{
    char number[10];
    int end_x;

    /* LATENT BUG: a value of ten characters or more would overrun number onto the stack, as in
       Unused_Draw_Long_Number; nothing calls it */
    ltoa(value, number, 10);
    end_x = Draw_Clipped_String(x, y, number);
    return end_x;
}

/*
 * The clipped Draw_String_Right: draws text ending at x inside the clip window; returns the
 * end x.
 */
int far Draw_Clipped_String_Right(int x, int y, char *text)
{
    int width_less_1;
    int end_x;

    width_less_1 = Get_String_Width(text) - 1;
    end_x = Draw_Clipped_String(x - width_less_1, y, text);
    return end_x;
}

/*
 * The clipped Draw_String_Centered: draws text centred on x inside the clip window; returns the
 * end x.
 */
int far Draw_Clipped_String_Centered(int x, int y, char *text)
{
    int width;
    int end_x;

    width = Get_String_Width(text);
    end_x = Draw_Clipped_String(x - width / 2, y, text);
    return end_x;
}

/*
 * The clipped Draw_Number_Right: draws value in decimal ending at x inside the clip window;
 * returns the end x. Nothing calls it.
 */
int far Unused_Draw_Clipped_Number_Right(int x, int y, int value)
{
    char number[10];
    int end_x;

    itoa(value, number, 10);
    end_x = Draw_Clipped_String_Right(x, y, number);
    return end_x;
}

/*
 * The clipped Unused_Draw_Long_Number_Right: draws a long value in decimal ending at x inside the clip
 * window; returns the end x. Nothing calls it.
 */
int far Unused_Draw_Clip_Long_Num_Right(int x, int y, long value)
{
    char number[10];
    int end_x;

    /* LATENT BUG: a value of ten characters or more would overrun number onto the stack, as in
       Unused_Draw_Long_Number; nothing calls it */
    ltoa(value, number, 10);
    end_x = Draw_Clipped_String_Right(x, y, number);
    return end_x;
}

/*
 * Draws text at (x, y) justified to width pixels (Draw_Styled_String), a negative width taken
 * as 0 (not justified).
 */
void far Draw_Justified_String(int x, int y, char *text, int width)
{
    if (width < 0) {
        width = 0;
    }
    Draw_Styled_String(x, y, text, width);
}

/*
 * Draws text (near, DS) at (x, y) in the current font and style, not justified (Draw_Styled_String);
 * returns the end x.
 */
int far Draw_String(int x, int y, char *text)
{
    /* no return statement: callers take Draw_Styled_String's AX, the end x */
    Draw_Styled_String(x, y, text, 0);
}

/*
 * Draws text (near, DS) at (x, y) in the current font with its style, justified to width pixels
 * unless width is 0: first, if the font has a style, the style's copies with every current
 * colour set to text_shadow_color and colour index 0 transparent (text_background_transparent = 1),
 * after which it restores the colour block in use; then the text itself, opaque, its colour
 * codes obeyed. Returns the end x, which the last Draw_Unstyled_String leaves in AX (it has no
 * return statement).
 */
int far Draw_Styled_String(int x, int y, char *text, int width)
{
    int style;
    int i;

    style = Far_Peek_Byte(fonts_seg, FONT_STYLE);
    if (style != FONT_PLAIN) {
        for (i = 0; i < 0x10; i++) {
            Far_Poke_Byte(fonts_seg, i, text_shadow_color);
        }
        text_background_transparent = 1;
        if (style != FONT_SHADOW_UP) {
            Draw_Unstyled_String(x + 1, y + 1, text, 0, width);
            Draw_Unstyled_String(x, y + 1, text, 0, width);
            Draw_Unstyled_String(x + 1, y, text, 0, width);
        }
        if (style != FONT_SHADOW_DOWN && style != FONT_SHADOW_HEAVY) {
            Draw_Unstyled_String(x - 1, y, text, 0, width);
            Draw_Unstyled_String(x - 1, y - 1, text, 0, width);
            Draw_Unstyled_String(x, y - 1, text, 0, width);
        }
        if (style == FONT_SHADOW_HEAVY || style == FONT_OUTLINE_HEAVY) {
            Draw_Unstyled_String(x + 2, y + 2, text, 0, width);
            Draw_Unstyled_String(x + 1, y + 2, text, 0, width);
            Draw_Unstyled_String(x + 2, y + 1, text, 0, width);
        }
        if (style > FONT_SHADOW_HEAVY) {
            Draw_Unstyled_String(x + 1, y - 1, text, 0, width);
            Draw_Unstyled_String(x - 1, y + 1, text, 0, width);
        }
        if (style == FONT_OUTLINE_HEAVY) {
            Draw_Unstyled_String(x + 2, y, text, 0, width);
            Draw_Unstyled_String(x, y + 2, text, 0, width);
        }
        Select_Color_Block(Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCK));
    }
    text_background_transparent = 0;
    Draw_Unstyled_String(x, y, text, 1, width);
}

/*
 * Draws one copy of text (near, DS) at (x, y), without the font's style, a character at a time
 * with Draw_Char, or with Draw_Char_Transparent (colour index 0 transparent) while
 * text_background_transparent is set; the glyphs must lie on the screen. Obeys the text codes,
 * the colour codes only when use_color_codes is nonzero. A nonzero width justifies the first
 * line to width pixels, spreading the pixels it lacks among its spaces (Draw_Wrapped_Text
 * passes one line at a time). Returns the x after the last character, the pen's x (pen_x).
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
        for (; text[scan] != 0 && text[scan] != TEXT_NEW_LINE && text[scan] != TEXT_NEW_LINE_2 &&
            text[scan] != TEXT_TAB && text[scan] != TEXT_END && text[scan] != TEXT_TAB_2; scan++) {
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
        case TEXT_COLOR_BLOCK_0:
            if (use_color_codes) {
                Select_Color_Block_0();
            }
            break;
        case TEXT_COLOR_BLOCK_1:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case TEXT_COLOR_BLOCK_2:
            if (use_color_codes) {
                Toggle_Color_Block_2();
            }
            break;
        case TEXT_COLOR_BLOCK_1_2:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case TEXT_NEW_LINE:
        case TEXT_NEW_LINE_2:
            /* new line */
            pen_y += Far_Peek_Word(fonts_seg, FONT_LINE_ADVANCE);
            pen_x = x;
            break;
        case TEXT_TAB:
        case TEXT_TAB_2:
            /* tab: x to the line's start plus the next byte */
            pen_x = x + (unsigned char)text[pos + 1];
            pos++;
            break;
        case TEXT_END:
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
 * Sets text_background_transparent, so that Draw_Unstyled_String draws text with colour index 0
 * transparent (Draw_Char_Transparent), until the next Draw_Styled_String clears it. Nothing
 * calls it.
 */
void far Unused_Set_Text_Bg_Transparent(void)
{
    text_background_transparent = 1;
}

/*
 * TEXT_COLOR_BLOCK_0: makes colour block 0 the current colours (Select_Color_Block).
 */
void far Select_Color_Block_0(void)
{
    Select_Color_Block(0);
}

/*
 * TEXT_COLOR_BLOCK_1 and TEXT_COLOR_BLOCK_1_2: makes colour block 1 the current colours, or block 0 again if block 1 is
 * in use.
 */
void far Toggle_Color_Block_1(void)
{
    Select_Color_Block(Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCK) == 1 ? 0 : 1);
}

/*
 * TEXT_COLOR_BLOCK_2: makes colour block 2 the current colours, or block 0 again if block 2 is in use.
 */
void far Toggle_Color_Block_2(void)
{
    Select_Color_Block(Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCK) == 2 ? 0 : 2);
}

/*
 * Makes colour block 0-2 the current colours: copies its 16 bytes (14h + 16 * block) to
 * 00h-0Fh as eight words, and records it as the block in use (13h).
 */
void far Select_Color_Block(int block)
{
    int block_offset;
    int i;

    block_offset = block * 16 + 0x14;
    for (i = 0; i < 0x10; i += 2) {
        Far_Poke_Word(fonts_seg, i, Far_Peek_Word(fonts_seg, i + block_offset));
    }
    Far_Poke_Byte(fonts_seg, FONT_COLOR_BLOCK, block);
}

/*
 * In debug mode, draws label and then value in decimal in boxes at (10x, 10y), the number just
 * right of the label. Returns 0 when debug mode is off. The label's length it counts goes unused.
 */
int far Draw_Debug_Labeled_Number(int x, int y, int value, char *label)
{
    char number[16];
    int label_cells;
    int saved_color_set;
    int saved_font;
    int label_length;

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    for (label_length = 0; label[label_length] != 0; label_length++) {
    }
    saved_font = cur_font;
    saved_color_set = font_color_set_0;
    Set_Font(0, 0);
    Draw_Debug_String_Box(x, y, label);
    /* the label's width in 10-pixel cells */
    label_cells = (Get_String_Width(label) + 2) / 10;
    itoa(value, number, 10);
    Draw_Debug_String_Box(x + label_cells + 1, y, number);
    /* LATENT BUG: the caller's text after it would lose its shadow or outline and its
       highlight colours. Only the font and its colour set 0 are restored, and Set_Font clears
       the style and takes colour blocks 1 and 2 from the stack; the game never draws debug
       output (WIZARDS.EXE and MAGIC.EXE call Disable_Debug, and nothing sets ITEMMAKE.EXE's
       show_frame_time) */
    Set_Font(saved_font, saved_color_set);
}

/*
 * In debug mode, draws text in a box at (10x, 10y) (Draw_Debug_String_Box). Returns 0 when debug
 * mode is off.
 */
int far Draw_Debug_String(int x, int y, char *text)
{
    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    Draw_Debug_String_Box(x, y, text);
}

/*
 * The far Draw_Debug_String: in debug mode, draws the far string text, copied into near_buffer,
 * in a box at (10x, 10y). Returns 0 when debug mode is off. Nothing calls it.
 */
int far Unused_Draw_Debug_Far_String(int x, int y, void far *text)
{
    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    Far_String_Copy(near_buffer, 0, text);
    Draw_Debug_String_Box(x, y, near_buffer);
}

/*
 * In debug mode, draws value in decimal in a box at (10x, 10y). Returns 0 when debug mode is
 * off.
 */
int far Draw_Debug_Number(int x, int y, int value)
{
    char number[16];

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    itoa(value, number, 10);
    Draw_Debug_String_Box(x, y, number);
}

/*
 * The long Draw_Debug_Number: in debug mode, draws a long value in decimal in a box at (10x, 10y).
 * Returns 0 when debug mode is off. Nothing calls it.
 */
int far Unused_Draw_Debug_Long_Number(int x, int y, long value)
{
    char number[16];

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    ltoa(value, number, 10);
    Draw_Debug_String_Box(x, y, number);
}

/*
 * The unsigned Draw_Debug_Number: in debug mode, draws an unsigned value in decimal in a box at
 * (10x, 10y). Returns 0 when debug mode is off. Nothing calls it.
 */
int far Unused_Draw_Debug_Unsigned_Num(int x, int y, unsigned value)
{
    unsigned long long_value;
    char number[16];

    if (Is_Debug_Disabled() == 1) {
        return 0;
    }
    long_value = value;
    ultoa(long_value, number, 10);
    Draw_Debug_String_Box(x, y, number);
}

/*
 * Draws text in font 0 on a box of colour 0 at (10x, 10y) on both screen pages, so that it shows
 * at once and survives the next page flip, whatever the clip window.
 */
void far Draw_Debug_String_Box(int x, int y, char *text)
{
    int saved_color_set;
    int saved_font;
    int saved_clip_left;
    int saved_clip_top;
    int saved_clip_right;
    int saved_clip_bottom;
    int saved_draw_page_seg;

    saved_draw_page_seg = draw_page_seg;
    x = x * 10;
    y = y * 10;
    saved_clip_left = clip_left;
    saved_clip_top = clip_top;
    saved_clip_right = clip_right;
    saved_clip_bottom = clip_bottom;
    Set_Window(0, 0, 319, 199);
    saved_font = cur_font;
    saved_color_set = font_color_set_0;
    Set_Font(0, 0);
    /* draw on the page being shown ... */
    Set_Draw_To_Shown_Page();
    Fill_Clipped_Rectangle(x - 3, y - 3, x + Get_String_Width(text) + 4,
        y + Far_Peek_Byte(fonts_seg, FONT_HEIGHT) + 5, 0);
    Draw_Clipped_String(x + 1, y + 1, text);
    /* ... and on the back page */
    Set_Draw_To_Back_Page();
    Fill_Clipped_Rectangle(x - 3, y - 3, x + Get_String_Width(text) + 4,
        y + Far_Peek_Byte(fonts_seg, FONT_HEIGHT) + 5, 0);
    Draw_Clipped_String(x + 1, y + 1, text);
    Set_Window(saved_clip_left, saved_clip_top, saved_clip_right, saved_clip_bottom);
    /* LATENT BUG: the caller's text after it would lose its shadow or outline and its
       highlight colours. As in Draw_Debug_Labeled_Number, only the font and its colour set 0
       are restored; only the debug routines call it, and the game never draws debug output */
    Set_Font(saved_font, saved_color_set);
    draw_page_seg = saved_draw_page_seg;
}

/*
 * The clipped Draw_String: draws text (near, DS) at (x, y) in the current font with its style,
 * inside the clip window: the style's copies in text_shadow_color, then the text, each with
 * Draw_Clipped_Unstyled_String. Colour index 0 is drawn in the copies too. Returns the end x,
 * which the last Draw_Clipped_Unstyled_String leaves in AX (it has no return statement).
 */
int far Draw_Clipped_String(int x, int y, char *text)
{
    int style;
    int i;

    style = Far_Peek_Byte(fonts_seg, FONT_STYLE);
    if (style != FONT_PLAIN) {
        for (i = 0; i < 0x10; i++) {
            Far_Poke_Byte(fonts_seg, i, text_shadow_color);
        }
        if (style != FONT_SHADOW_UP) {
            Draw_Clipped_Unstyled_String(x + 1, y + 1, text, 0);
            Draw_Clipped_Unstyled_String(x, y + 1, text, 0);
            Draw_Clipped_Unstyled_String(x + 1, y, text, 0);
        }
        if (style != FONT_SHADOW_DOWN && style != FONT_SHADOW_HEAVY) {
            Draw_Clipped_Unstyled_String(x - 1, y, text, 0);
            Draw_Clipped_Unstyled_String(x - 1, y - 1, text, 0);
            Draw_Clipped_Unstyled_String(x, y - 1, text, 0);
        }
        if (style == FONT_SHADOW_HEAVY || style == FONT_OUTLINE_HEAVY) {
            Draw_Clipped_Unstyled_String(x + 2, y + 2, text, 0);
            Draw_Clipped_Unstyled_String(x + 1, y + 2, text, 0);
            Draw_Clipped_Unstyled_String(x + 2, y + 1, text, 0);
        }
        if (style > FONT_SHADOW_HEAVY) {
            Draw_Clipped_Unstyled_String(x + 1, y - 1, text, 0);
            Draw_Clipped_Unstyled_String(x - 1, y + 1, text, 0);
        }
        if (style == FONT_OUTLINE_HEAVY) {
            Draw_Clipped_Unstyled_String(x + 2, y, text, 0);
            Draw_Clipped_Unstyled_String(x, y + 2, text, 0);
        }
        Select_Color_Block(Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCK));
    }
    Draw_Clipped_Unstyled_String(x, y, text, 1);
}

/*
 * The clipped Draw_Unstyled_String, one line only: draws text (near, DS) at (x, y) a character
 * at a time with Draw_Clipped_Char, obeying the colour codes when use_color_codes is nonzero and stopping
 * at the end or at any other text code. Returns the x after the last character; for a line wholly
 * outside the window it draws nothing and returns 0 (above or below), x (right of it) or x + the
 * text's width (left of it).
 */
int far Draw_Clipped_Unstyled_String(int x, int y, char *text, int use_color_codes)
{
    int pos;
    int height;
    int width;
    int ch;

    pos = 0;
    pen_x = x;
    pen_y = y;
    height = Far_Peek_Word(fonts_seg, FONT_HEIGHT);
    if (y > clip_bottom) {
        return 0;
    }
    if (y + height <= clip_top) {
        return 0;
    }
    if (x > clip_right) {
        return x;
    }
    width = Get_String_Width(text);
    if (x + width < clip_left) {
        return x + width;
    }
    for (; (ch = text[pos]) != 0; pos++) {
        switch (ch) {
        case TEXT_COLOR_BLOCK_0:
            if (use_color_codes) {
                Select_Color_Block_0();
            }
            break;
        case TEXT_COLOR_BLOCK_1:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case TEXT_COLOR_BLOCK_2:
            if (use_color_codes) {
                Toggle_Color_Block_2();
            }
            break;
        case TEXT_COLOR_BLOCK_1_2:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case TEXT_NEW_LINE:
        case TEXT_NEW_LINE_2:
        case TEXT_TAB:
        case TEXT_TAB_2:
        case TEXT_END:
            /* new line, tab or end: the line ends here */
            return pen_x;
        default:
            pen_x = Draw_Clipped_Char(pen_x, pen_y, ch);
            break;
        }
    }
    return pen_x;
}

/*
 * Draws character ch (20h-7Eh) of the current font at (x, y), clipped to the clip window: whole
 * with Draw_Char when it lies inside, else the part inside with Draw_Clipped_Glyph, or nothing
 * when no column of it is inside. Returns the next character's x: x + its width + the font's gap
 * between characters, measured before clipping; x itself for a character outside the font.
 * The routine is an even number of bytes, which keeps Draw_Unstyled_String_To_Bitmap's word-aligned switch table
 * where the executable has it.
 */
int far Draw_Clipped_Char(int x, int y, int ch)
{
    int next_x;
    int skip_cols;
    int height;
    int cols;
    int char_gap;
    int glyph;
    int first_row;
    int end_row;

    glyph = ch - FONT_FIRST_CHAR;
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
        mov height, ax
        mov ax, ds:[0x48]
        mov char_gap, ax
        /* the glyph's width, a byte from the table at 4Ah */
        mov bx, glyph
        mov al, [bx+0x4A]
        xor ah, ah
        mov cols, ax
        /* back to the data segment */
        pop ds
    }
    /* wholly inside the clip window: draw it whole */
    if (x >= clip_left && x + cols <= clip_right && y >= clip_top && y + height <= clip_bottom) {
        next_x = Draw_Char(x, y, ch);
    } else {
        next_x = x + cols + char_gap;
        /* cut the columns left of the window */
        if (x < clip_left) {
            skip_cols = clip_left - x;
            if (skip_cols >= cols) {
                return next_x;
            }
            x = clip_left;
            cols -= skip_cols;
        } else {
            skip_cols = 0;
        }
        /* and right of it */
        if (x + cols > clip_right) {
            cols = clip_right + 1 - x;
            if (cols < 1) {
                return next_x;
            }
        }
        /* the rows above it, and below it */
        if (y < clip_top) {
            first_row = clip_top - y;
            y = clip_top;
        } else {
            first_row = 0;
        }
        /* LATENT BUG: a character cut at the top of a clip window no taller than the font would
           lose up to first_row of its rows inside the window. end_row is reckoned from y after
           y has been moved down to clip_top; the game draws clipped text only in taller windows */
        end_row = (y + height > clip_bottom) ? clip_bottom + 1 - y : height;
        Draw_Clipped_Glyph(x, y, glyph, skip_cols, cols, first_row, end_row);
    }
    return next_x;
}

/*
 * Returns the current font, 0-7, as Set_Font recorded it (cur_font), for a control that draws
 * its text in the font current when it was added, or to set the font again with other colours.
 */
int far Get_Current_Font(void)
{
    int font;

    /* through a local: a plain return of cur_font compiles to fewer bytes */
    font = cur_font;
    return font;
}

/*
 * Returns the colour set (0-15) of the current font's current colours and colour block 0
 * (font_color_set_0), as Set_Font recorded it.
 */
int far Get_Font_Color_Set_0(void)
{
    int color_set;

    /* through a local, as Get_Current_Font */
    color_set = font_color_set_0;
    return color_set;
}

/*
 * Returns the colour set (0-15) of the current font's colour block 1 (font_color_set_1), as
 * Set_Font recorded it.
 */
int far Get_Font_Color_Set_1(void)
{
    int color_set;

    /* through a local, as Get_Current_Font */
    color_set = font_color_set_1;
    return color_set;
}

/*
 * Returns the colour set (0-15) of the current font's colour block 2 (font_color_set_2), as
 * Set_Font recorded it.
 */
int far Get_Font_Color_Set_2(void)
{
    int color_set;

    /* through a local, as Get_Current_Font */
    color_set = font_color_set_2;
    return color_set;
}

/*
 * Copies the far string text into near_buffer at offset, as Draw_Far_String does before drawing.
 * Nothing calls it.
 */
void far Unused_Copy_Far_Str_To_Near_Buf(int offset, void far *text)
{
    Far_String_Copy(near_buffer + offset, 0, text);
}

/*
 * Returns the gap between lines that Set_Font_Line_Spacing sets: the current font's line advance
 * (44h) less its height (10h). It reads only the advance's low byte.
 */
int far Get_Font_Line_Spacing(void)
{
    int gap;

    gap = Far_Peek_Byte(fonts_seg, FONT_LINE_ADVANCE) - Far_Peek_Word(fonts_seg, FONT_HEIGHT);
    return gap;
}

/*
 * Trims the string str (near, DS) in place: moves it left past its leading spaces and cuts off
 * its last character if that is a space. Used on the name the player types for the wizard, a
 * starting city or a new outpost.
 */
void far Trim_String(char *str)
{
    int leading;
    int trailing_space;
    int i;

    for (leading = 0; str[leading] == ' '; leading++)
        ;
    strcpy(str, str + leading);
    /* BUG: a wizard, starting city or outpost name typed with two or more spaces after it
       keeps all of them but one. trailing_space moves on to each space of a run of them, so
       only the last space is cut */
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
 * Draw_String into a bitmap: draws text (near, DS) at (x, y) in the current font with its style,
 * not justified (Draw_Styled_String_To_Bitmap), into the bitmap at segment bitmap_seg: a spell's
 * name and cost in the spell book, an item's name and powers in its popup, the credits' lines.
 * Returns the end x.
 */
int far Draw_String_To_Bitmap(int x, int y, char *text, unsigned bitmap_seg)
{
    /* no return statement: callers take Draw_Styled_String_To_Bitmap's AX, the end x */
    Draw_Styled_String_To_Bitmap(x, y, text, 0, bitmap_seg);
}

/*
 * Draw_Styled_String into the bitmap at segment bitmap_seg: draws the style's copies of text in
 * text_shadow_color, then restores the colour block in use, and draws the text at (x, y), its
 * colour codes obeyed, justified to width pixels unless width is 0, each with
 * Draw_Unstyled_String_To_Bitmap. Colour index 0 is drawn in the copies too. Returns the end x,
 * which the last Draw_Unstyled_String_To_Bitmap leaves in AX (it has no return statement).
 */
int far Draw_Styled_String_To_Bitmap(int x, int y, char *text, int width, unsigned bitmap_seg)
{
    int style;
    int i;

    style = Far_Peek_Byte(fonts_seg, FONT_STYLE);
    if (style != FONT_PLAIN) {
        for (i = 0; i < 0x10; i++) {
            Far_Poke_Byte(fonts_seg, i, text_shadow_color);
        }
        if (style != FONT_SHADOW_UP) {
            Draw_Unstyled_String_To_Bitmap(x + 1, y + 1, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x, y + 1, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x + 1, y, text, 0, width, bitmap_seg);
        }
        if (style != FONT_SHADOW_DOWN && style != FONT_SHADOW_HEAVY) {
            Draw_Unstyled_String_To_Bitmap(x - 1, y, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x - 1, y - 1, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x, y - 1, text, 0, width, bitmap_seg);
        }
        if (style == FONT_SHADOW_HEAVY || style == FONT_OUTLINE_HEAVY) {
            Draw_Unstyled_String_To_Bitmap(x + 2, y + 2, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x + 1, y + 2, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x + 2, y + 1, text, 0, width, bitmap_seg);
        }
        if (style > FONT_SHADOW_HEAVY) {
            Draw_Unstyled_String_To_Bitmap(x + 1, y - 1, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x - 1, y + 1, text, 0, width, bitmap_seg);
        }
        if (style == FONT_OUTLINE_HEAVY) {
            Draw_Unstyled_String_To_Bitmap(x + 2, y, text, 0, width, bitmap_seg);
            Draw_Unstyled_String_To_Bitmap(x, y + 2, text, 0, width, bitmap_seg);
        }
        Select_Color_Block(Far_Peek_Byte(fonts_seg, FONT_COLOR_BLOCK));
    }
    Draw_Unstyled_String_To_Bitmap(x, y, text, 1, width, bitmap_seg);
}

/*
 * Draw_Unstyled_String into the bitmap at segment bitmap_seg: draws one copy of text (near, DS)
 * at (x, y), without the font's style, a character at a time with Draw_Char_To_Bitmap (colour
 * index 0 drawn). Obeys the same text codes but TEXT_TAB, the colour codes only when use_color_codes
 * is nonzero, and justifies the first line to width pixels unless width is 0. Returns the x
 * after the last character, the pen's x (pen_x).
 */
int far Draw_Unstyled_String_To_Bitmap(int x, int y, char *text, int use_color_codes, int width, unsigned bitmap_seg)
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
        /* count the spaces of the first line */
        for (scan = 0, space_count = 0; text[scan] != 0 && text[scan] != TEXT_NEW_LINE &&
            text[scan] != TEXT_NEW_LINE_2 &&
               text[scan] != TEXT_TAB && text[scan] != TEXT_END && text[scan] != TEXT_TAB_2; scan++) {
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
        case TEXT_COLOR_BLOCK_0:
            if (use_color_codes) {
                Select_Color_Block_0();
            }
            break;
        case TEXT_COLOR_BLOCK_1:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case TEXT_COLOR_BLOCK_2:
            if (use_color_codes) {
                Toggle_Color_Block_2();
            }
            break;
        case TEXT_COLOR_BLOCK_1_2:
            if (use_color_codes) {
                Toggle_Color_Block_1();
            }
            break;
        case TEXT_NEW_LINE:
        case TEXT_NEW_LINE_2:
            /* new line */
            pen_y += Far_Peek_Word(fonts_seg, FONT_LINE_ADVANCE);
            pen_x = x;
            break;
        /* LATENT BUG: a 19h tab in text drawn into a bitmap would not move x, and the tab's x
           byte after it would be drawn as a character. 19h, a tab to Draw_Unstyled_String and
           to the space count above, has no case here, and Draw_Char_To_Bitmap draws nothing for
           it; no text the game draws into a bitmap holds 19h */
        case TEXT_TAB_2:
            /* tab: x to the line's start plus the next byte */
            pen_x = x + (unsigned char)text[pos + 1];
            pos++;
            break;
        case TEXT_END:
            return pen_x;
        default:
            pen_x = Draw_Char_To_Bitmap(pen_x, pen_y, ch, bitmap_seg);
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
 * Draw_String_Right into a bitmap: draws text into the bitmap at segment bitmap_seg so that its
 * last pixel column is x (Draw_String_To_Bitmap), as a spell's cost in the spell book. Returns
 * the end x.
 */
int far Draw_String_Right_To_Bitmap(int x, int y, char *text, unsigned bitmap_seg)
{
    int width_less_1;
    int end_x;

    width_less_1 = Get_String_Width(text) - 1;
    end_x = Draw_String_To_Bitmap(x - width_less_1, y, text, bitmap_seg);
    return end_x;
}

/*
 * Draw_String_Centered into a bitmap: draws text into the bitmap at segment bitmap_seg centred on
 * x (Draw_String_To_Bitmap), as a spell book page's title. Returns the end x.
 */
int far Draw_String_Centered_To_Bitmap(int x, int y, char *text, unsigned bitmap_seg)
{
    int width;
    int end_x;

    width = Get_String_Width(text);
    end_x = Draw_String_To_Bitmap(x - width / 2, y, text, bitmap_seg);
    return end_x;
}

/*
 * Draw_Justified_String into a bitmap: draws text into the bitmap at segment bitmap_seg justified
 * to width pixels (Draw_Styled_String_To_Bitmap), a negative width taken as 0 (not justified).
 * Draw_Wrapped_Text_To_Bitmap draws each line but the last of justified text with it.
 */
void far Draw_Justified_String_To_Bitmap(int x, int y, char *text, int width, unsigned bitmap_seg)
{
    if (width < 0) {
        width = 0;
    }
    Draw_Styled_String_To_Bitmap(x, y, text, width, bitmap_seg);
}

/*
 * Draw_Far_String into a bitmap: copies the far string text into near_buffer and draws it at
 * (x, y) into the bitmap at segment bitmap_seg (Draw_String_To_Bitmap); its caller passes a
 * record whose name comes first (an item, in its popup).
 */
void far Draw_Far_String_To_Bitmap(int x, int y, void far *text, unsigned bitmap_seg)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_String_To_Bitmap(x, y, near_buffer, bitmap_seg);
}

/*
 * The right-aligned Draw_Far_String_To_Bitmap: draws the far string text into the bitmap at segment bitmap_seg
 * ending at x (Draw_String_Right_To_Bitmap). Nothing calls it.
 */
void far Unused_Draw_Far_Str_Right_Bmp(int x, int y, void far *text, unsigned bitmap_seg)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_String_Right_To_Bitmap(x, y, near_buffer, bitmap_seg);
}

/*
 * The centred Draw_Far_String_To_Bitmap: draws the far string text into the bitmap at segment bitmap_seg centred
 * on x (Draw_String_Centered_To_Bitmap). Nothing calls it.
 */
void far Unused_Draw_Far_Str_Center_Bmp(int x, int y, void far *text, unsigned bitmap_seg)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_String_Centered_To_Bitmap(x, y, near_buffer, bitmap_seg);
}

/*
 * The justified Draw_Far_String_To_Bitmap: draws the far string text into the bitmap at segment bitmap_seg
 * justified to width pixels (Draw_Justified_String_To_Bitmap). Nothing calls it.
 */
void far Unused_Draw_Far_Str_Justify_Bmp(int x, int y, void far *text, int width, unsigned bitmap_seg)
{
    Far_String_Copy(near_buffer, 0, text);
    Draw_Justified_String_To_Bitmap(x, y, near_buffer, width, bitmap_seg);
}

