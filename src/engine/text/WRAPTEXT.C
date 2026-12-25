/*
 * Text wrapped to a width: breaking it into lines around boxes left free for pictures, measuring it,
 * and drawing it to the screen or a bitmap.
 */
#include "GLOBALS.H"
int far *text_line_starts;   /* offset in the string where each laid-out line starts */
int far *text_line_tops;   /* screen y of each line */
int far *text_line_rights;   /* screen x of each line's right edge */
int far *text_line_lefts;   /* screen x of each line's left edge */
int num_text_lines;
int wrap_box_bottoms[4];     /* bottom y of each box the text wraps around */
int wrap_box_rights[4];     /* right x of each box */
int wrap_box_tops[4];     /* top y of each box */
int wrap_box_lefts[4];     /* left x of each box */
int unused_line_tables_allocated = 0;    /* 1 once Allocate_Text_Line_Tables has allocated the line tables */
int num_wrap_boxes = 0;

/* Draws text wrapped within width pixels from (x, y) (Wrap_Text), its lines aligned by an ALIGN_ constant
   (justified leaves the last line left), then clears the wrap boxes. */
void far Draw_Wrapped_Text(int x, int y, int width, char *text, int align)
{
    int i;

    Wrap_Text(x, y, width, text);
    for (i = 0; i < num_text_lines; i++) {
        switch (align) {
        case ALIGN_LEFT:
            Draw_String(text_line_lefts[i], text_line_tops[i], text + text_line_starts[i]);
            break;
        case ALIGN_RIGHT:
            Draw_String_Right(text_line_rights[i], text_line_tops[i], text + text_line_starts[i], width);
            break;
        case ALIGN_CENTER:
            Draw_String_Centered((text_line_lefts[i] + text_line_rights[i]) / 2, text_line_tops[i],
                text + text_line_starts[i], width);
            break;
        case ALIGN_JUSTIFY:
            if (i != num_text_lines - 1) {
                Draw_Justified_String(text_line_lefts[i], text_line_tops[i], text + text_line_starts[i],
                    text_line_rights[i] - text_line_lefts[i]);
            } else {
                Draw_String(text_line_lefts[i], text_line_tops[i], text + text_line_starts[i]);
            }
            break;
        }
    }
    Restore_Wrapped_Spaces(text);
    num_wrap_boxes = 0;
}

/* Draws text wrapped as Draw_Wrapped_Text does, clipped to the clip window, its lines aligned left, right
   or centered; it has no justified alignment. No routine calls it. */
void far Unused_Draw_Clipped_Wrapped_Text(int x, int y, int width, char *text, int align)
{
    int i;

    Wrap_Text(x, y, width, text);
    for (i = 0; i < num_text_lines; i++) {
        switch (align) {
        case ALIGN_LEFT:
            Draw_Clipped_String(text_line_lefts[i], text_line_tops[i], text + text_line_starts[i]);
            break;
        case ALIGN_RIGHT:
            Draw_Clipped_String_Right(text_line_rights[i], text_line_tops[i], text + text_line_starts[i], width);
            break;
        case ALIGN_CENTER:
            Draw_Clipped_String_Centered((text_line_lefts[i] + text_line_rights[i]) / 2, text_line_tops[i],
                text + text_line_starts[i], width);
            break;
        }
    }
    Restore_Wrapped_Spaces(text);
    num_wrap_boxes = 0;
}

/* Lays text out as Draw_Wrapped_Text would draw it and adds a click area (Add_Set_Value_Area) over each
   span between a pair of 0x04 marks: picking the nth stores n in the int at address `variable`,
   and each makes Get_Input return the first area's index. No routine calls it. */
void far Unused_Add_Marked_Text_Areas(int x, int y, int width, char *text, int align, int *variable,
char *key, int help_entry)
{
    int font_height;
    int char_spacing;
    int pen_x;
    int pos;
    int slack;
    int c;
    int first_area;
    int value;
    int num_spans;
    int in_span;
    int spaces_done;
    int spare_pixels;
    int num_spaces;
    int space_extra;
    int text_width;
    unsigned char far *char_widths;
    int span_lefts[10];
    int span_rights[10];
    register int p;
    int i;

    char_widths = (unsigned char far *)((long)Segment_To_Far_Pointer(fonts_seg) + 0x4A);
    font_height = Far_Peek_Byte(fonts_seg, FONT_HEIGHT);
    char_spacing = Far_Peek_Byte(fonts_seg, FONT_CHAR_GAP);
    first_area = Get_Control_Count();
    value = 1;
    Wrap_Text(x, y, width, text);
    slack = 0;
    for (i = 0; i < num_text_lines; i++) {
        text_width = Get_String_Width(text + text_line_starts[i]);
        /* LATENT BUG: on the last line of justified text, which is drawn left aligned, the
           areas would fall to the right of their words. slack keeps the line before's value
           here, so each space is still widened by space_extra; no routine calls
           Unused_Add_Marked_Text_Areas. */
        if (num_text_lines - 1 == i && align == ALIGN_JUSTIFY) {
            align = ALIGN_LEFT;
        }
        switch (align) {
        case ALIGN_LEFT:
            pen_x = text_line_lefts[i];
            break;
        case ALIGN_RIGHT:
            pen_x = text_line_rights[i] - text_width;
            break;
        case ALIGN_CENTER:
            pen_x = (text_line_lefts[i] + text_line_rights[i]) / 2 - text_width / 2;
            break;
        case ALIGN_JUSTIFY:
            /* justified: spread the line's slack over its spaces */
            pen_x = text_line_lefts[i];
            slack = text_line_rights[i] - pen_x;
            if (slack < 0) {
                slack = 0;
            }
            if (slack != 0) {
                spaces_done = 0;
                spare_pixels = 0;
                p = text_line_starts[i];
                num_spaces = 0;
                /* LATENT BUG: on a justified line that holds a TEXT_TAB_2 code or the text's 30th
                   character, the areas would fall off their words. p, not text[p], is tested
                   against TEXT_TAB_2, so the count of the line's spaces runs on past a TEXT_TAB_2 code, or
                   stops at the 30th character; no routine calls Unused_Add_Marked_Text_Areas. */
                while (text[p] != 0 && text[p] != TEXT_NEW_LINE && text[p] != TEXT_NEW_LINE_2 && text[p] != TEXT_TAB &&
                       text[p] != TEXT_END && p != TEXT_TAB_2) {
                    if (text[p] == ' ') {
                        num_spaces++;
                    }
                    p++;
                }
                if (num_spaces == 0) {
                    slack = 0;
                }
                slack -= text_width;
                if (slack <= 0) {
                    slack = 0;
                } else {
                    spare_pixels = slack % num_spaces;
                    space_extra = slack / num_spaces;
                }
            }
            break;
        }
        pos = text_line_starts[i];
        num_spans = 0;
        in_span = 0;
        /* the target stores c and then compares it in memory; (c = text[pos]) != 0 compiles
           to or ax, ax instead */
        while ((c = text[pos], c) != 0 && c != TEXT_END && c != TEXT_NEW_LINE && c != TEXT_NEW_LINE_2 &&
            c != TEXT_TAB && c != TEXT_TAB_2) {
            if (c == TEXT_COLOR_BLOCK_1_2) {
                if (in_span == 0) {
                    in_span = 1;
                    span_lefts[num_spans] = pen_x;
                } else {
                    in_span = 0;
                    span_rights[num_spans] = pen_x;
                    num_spans++;
                }
            }
            if (c >= FONT_FIRST_CHAR) {
                pen_x += char_widths[c - FONT_FIRST_CHAR] + char_spacing;
                if (slack != 0 && c == ' ') {
                    pen_x += space_extra;
                    if (spaces_done < spare_pixels) {
                        pen_x++;
                    }
                    spaces_done++;
                }
            }
            pos++;
        }
        for (p = 0; p < num_spans; p++) {
            Add_Set_Value_Area(first_area, variable, value, span_lefts[p] - 1, text_line_tops[i] - 1, span_rights[p],
                text_line_tops[i] + font_height, key, help_entry);
            value++;
        }
    }
    Restore_Wrapped_Spaces(text);
}

/* Wraps text into lines of the current font within width pixels from (x, y), around the wrap
   boxes, marking each wrap with TEXT_END; returns 0 with no lines if it runs past the screen's bottom. */
int far Wrap_Text(int x, int y, int width, char *text)
{
    int line_start;
    int font_height;
    int char_spacing;
    int line_height;
    int end_char;
    int left;
    int line_y;
    int right;
    int blocked;
    int last_space;
    int c;
    int number;
    int room;
    int next_left;
    unsigned char far *char_widths;
    register int pos;
    register int i;

    line_start = 0;
    num_text_lines = 0;
    next_left = -1;
    char_widths = (unsigned char far *)((long)Segment_To_Far_Pointer(fonts_seg) + 0x4A);
    font_height = Far_Peek_Byte(fonts_seg, FONT_HEIGHT);
    char_spacing = Far_Peek_Byte(fonts_seg, FONT_CHAR_GAP);
    line_height = Far_Peek_Byte(fonts_seg, FONT_LINE_ADVANCE);
    line_y = y;
    while (text[line_start] != 0) {
        blocked = 0;
        if (next_left == -1) {
            left = x;
            right = x + width - 1;
        } else {
            left = next_left;
            right = x + width - 1;
            next_left = -1;
        }
        /* narrow the line to stop before, or start after, each box at its height */
        for (i = 0; i < num_wrap_boxes && blocked == 0; i++) {
            if ((wrap_box_tops[i] <= line_y && wrap_box_bottoms[i] >= line_y) ||
                (wrap_box_tops[i] <= line_y + line_height && wrap_box_bottoms[i] >= line_y + font_height)) {
                if (wrap_box_rights[i] > left && wrap_box_lefts[i] < right) {
                    if (wrap_box_lefts[i] > left) {
                        right = wrap_box_lefts[i] - 1;
                    } else {
                        left = wrap_box_rights[i] + 1;
                    }
                }
                if (left >= right) {
                    blocked = 1;
                }
            }
        }
        if (blocked == 0) {
            if (line_y + font_height >= SCREEN_HEIGHT) {
                num_text_lines = 0;
                return 0;
            }
            /* take characters until the line is full or a line end:
               TEXT_NEW_LINE or TEXT_NEW_LINE_2 new line, TEXT_TAB new line at y = the next two digits,
               TEXT_TAB_2 go on at x = the next two digits */
            room = right - left + 1;
            last_space = -1;
            end_char = -1;
            for (pos = line_start; -char_spacing <= room; pos++) {
                c = text[pos];
                if (c >= FONT_FIRST_CHAR) {
                    room -= char_widths[c - FONT_FIRST_CHAR] + char_spacing;
                    if (c == ' ') {
                        last_space = pos;
                    }
                } else if (c == TEXT_NEW_LINE_2 || c == TEXT_NEW_LINE || c == 0 || c == TEXT_TAB || c == TEXT_TAB_2) {
                    room = -char_spacing - 1;
                    end_char = c;
                }
            }
            if (end_char == 0) {
                pos--;
            }
            if (end_char != -1) {
                text_line_lefts[num_text_lines] = left;
                text_line_rights[num_text_lines] = right;
                text_line_tops[num_text_lines] = line_y;
                text_line_starts[num_text_lines] = line_start;
                num_text_lines++;
                /* LATENT BUG: a TEXT_TAB or TEXT_TAB_2 code would move the line to 11 times its first
                   digit, not to its two-digit number ("12" gives 11, not 12). number adds
                   text[pos], the first digit, twice and never reads text[pos + 1]; no text the
                   game wraps uses these codes. */
                if (end_char == TEXT_TAB) {
                    number = (text[pos] - '0') * 10;
                    number += text[pos] - '0';
                    line_y = number - line_height;
                    pos += 2;
                }
                if (end_char == TEXT_TAB_2) {
                    number = (text[pos] - '0') * 10;
                    number += text[pos] - '0';
                    line_y -= line_height;
                    next_left = number;
                    pos += 2;
                }
                line_start = pos;
            } else {
                /* the line is full: break it at its last space */
                text_line_lefts[num_text_lines] = left;
                text_line_rights[num_text_lines] = right;
                text_line_tops[num_text_lines] = line_y;
                text_line_starts[num_text_lines] = line_start;
                num_text_lines++;
                if (last_space != -1) {
                    text[last_space] = TEXT_END;
                    line_start = last_space + 1;
                }
            }
        }
        /* a box cut the line short: go on right of it at the same y */
        if (x + width - 1 > right) {
            next_left = right + 1;
        } else {
            line_y += line_height;
        }
    }
}

/* Returns the height in pixels of text wrapped within width (0 if it has no lines). Some callers
   pass an alignment as a third argument, which the routine ignores, and others pass none; the
   prototype leaves its parameters open for that. */
int far Get_Wrapped_Text_Height(int width, char *text, int unused)
{
    int font_height;
    int height;

    font_height = Far_Peek_Byte(fonts_seg, FONT_HEIGHT);
    Wrap_Text(0, 0, width, text);
    /* LATENT BUG: a text taller than the screen would be left with TEXT_END marks in place of the
       spaces where it wraps, so drawn later each line would end at the first old mark in it,
       losing the words after. When Wrap_Text finds no lines, the routine returns 0 without
       calling Restore_Wrapped_Spaces; no text the game measures is that tall. */
    if (num_text_lines < 1) {
        return 0;
    }
    height = text_line_tops[num_text_lines - 1] + font_height;
    Restore_Wrapped_Spaces(text);
    return height;
}

/* Returns the width in pixels that text wrapped within width spans when its lines are aligned by an ALIGN_ constant. */
int far Get_Wrapped_Text_Width(int width, char *text, int align)
{
    int span_width;
    int right;
    int center;
    int text_width;
    int min_left;
    int max_right;
    register int i;
    register int left;

    Wrap_Text(0, 0, width, text);
    min_left = 1000;
    max_right = 0;
    for (i = 0; i < num_text_lines; i++) {
        text_width = Get_String_Width(text + text_line_starts[i]) - 1;
        switch (align) {
        case ALIGN_LEFT:
            left = text_line_lefts[i];
            right = left + text_width;
            break;
        case ALIGN_RIGHT:
            right = text_line_rights[i];
            left = right - text_width;
            break;
        case ALIGN_CENTER:
            center = (text_line_rights[i] + text_line_lefts[i]) / 2;
            left = center - text_width / 2;
            right = center + text_width / 2;
            break;
        case ALIGN_JUSTIFY:
            left = text_line_lefts[i];
            right = text_line_rights[i];
            break;
        }
        if (left < min_left) {
            min_left = left;
        }
        if (right > max_right) {
            max_right = right;
        }
    }
    Restore_Wrapped_Spaces(text);
    span_width = max_right - min_left + 1;
    return span_width;
}

/* Removes every box that Wrap_Text lays text out around. */
void far Clear_Wrap_Boxes(void)
{
    num_wrap_boxes = 0;
}

/* Adds a box (screen corners left, top, right, bottom) for Wrap_Text to lay text out around;
   up to 4 are kept and more are ignored. */
void far Add_Wrap_Box(int left, int top, int right, int bottom)
{
    if (num_wrap_boxes < 4) {
        wrap_box_lefts[num_wrap_boxes] = left;
        wrap_box_tops[num_wrap_boxes] = top;
        wrap_box_rights[num_wrap_boxes] = right;
        wrap_box_bottoms[num_wrap_boxes] = bottom;
        num_wrap_boxes++;
    }
}

/* Adds, as Add_Wrap_Box does, a box for a picture drawn at (left, top), sized by the width and
   height at the start of the picture's segment. No routine calls it. */
void far Unused_Add_Picture_Wrap_Box(int left, int top, int picture)
{
    int width;
    int height;

    width = Far_Peek_Word(picture, BMP_WIDTH);
    height = Far_Peek_Word(picture, BMP_HEIGHT);
    if (num_wrap_boxes < 4) {
        wrap_box_lefts[num_wrap_boxes] = left;
        wrap_box_tops[num_wrap_boxes] = top;
        wrap_box_rights[num_wrap_boxes] = left + width - 1;
        wrap_box_bottoms[num_wrap_boxes] = top + height - 1;
        num_wrap_boxes++;
    }
}

/* Turns the TEXT_END line-break marks that Wrap_Text puts in place of the spaces where it wraps
   a text back into spaces. */
void far Restore_Wrapped_Spaces(char *text)
{
    int i;

    for (i = 0; text[i] != 0; i++) {
        if (text[i] == TEXT_END) {
            text[i] = ' ';
        }
    }
}

/* Returns the current font's height in pixels. */
int far Get_Font_Height(void)
{
    int height;

    height = Far_Peek_Word(fonts_seg, FONT_HEIGHT);
    return height;
}

/* Returns the width of the current font's widest character (of its 0x60 characters from ' ' on)
   plus its character spacing. No routine calls it. */
int far Unused_Get_Font_Max_Char_Width(void)
{
    int char_width;
    register int widest;
    int i;

    widest = 0;
    for (i = 0; i < FONT_CHARS; i++) {
        char_width = Far_Peek_Byte(fonts_seg, i + 0x4A);
        if (char_width > widest) {
            widest = char_width;
        }
    }
    widest += Far_Peek_Byte(fonts_seg, FONT_CHAR_GAP);
    return widest;
}

/* Draws text wrapped as Draw_Wrapped_Text does into the bitmap at segment bitmap_seg, its lines aligned by
   an ALIGN_ constant (justified leaves the last line left). */
void far Draw_Wrapped_Text_To_Bitmap(int x, int y, int width, char *text, int align, unsigned bitmap_seg)
{
    int i;

    Wrap_Text(x, y, width, text);
    for (i = 0; i < num_text_lines; i++) {
        switch (align) {
        case ALIGN_LEFT:
            Draw_String_To_Bitmap(text_line_lefts[i], text_line_tops[i], text + text_line_starts[i], bitmap_seg);
            break;
        case ALIGN_RIGHT:
            /* LATENT BUG: right-aligned or centered text would be drawn into the memory at
               segment width, not into the bitmap. Draw_String_Right_To_Bitmap and
               Draw_String_Centered_To_Bitmap are passed width where they take the bitmap's
               segment; every caller aligns its text left. */
            Draw_String_Right_To_Bitmap(text_line_rights[i], text_line_tops[i], text + text_line_starts[i],
                width, bitmap_seg);
            break;
        case ALIGN_CENTER:
            Draw_String_Centered_To_Bitmap((text_line_lefts[i] + text_line_rights[i]) / 2,
                text_line_tops[i], text + text_line_starts[i], width, bitmap_seg);
            break;
        case ALIGN_JUSTIFY:
            if (i != num_text_lines - 1) {
                Draw_Justified_String_To_Bitmap(text_line_lefts[i], text_line_tops[i],
                    text + text_line_starts[i], text_line_rights[i] - text_line_lefts[i], bitmap_seg);
            } else {
                Draw_String_To_Bitmap(text_line_lefts[i], text_line_tops[i], text + text_line_starts[i], bitmap_seg);
            }
            break;
        }
    }
    Restore_Wrapped_Spaces(text);
    num_wrap_boxes = 0;
}

/* Allocates the four tables in which Wrap_Text lays out a text's lines (left, right, top and start
   of each line), each 8 paragraphs (64 lines) of far space, and sets unused_line_tables_allocated. */
void far Allocate_Text_Line_Tables(void)
{
    int table_seg;

    unused_line_tables_allocated = 1;
    table_seg = Allocate_Far_Space(8);
    text_line_lefts = Segment_To_Far_Pointer(table_seg);
    table_seg = Allocate_Far_Space(8);
    text_line_rights = Segment_To_Far_Pointer(table_seg);
    table_seg = Allocate_Far_Space(8);
    text_line_tops = Segment_To_Far_Pointer(table_seg);
    table_seg = Allocate_Far_Space(8);
    text_line_starts = Segment_To_Far_Pointer(table_seg);
}
