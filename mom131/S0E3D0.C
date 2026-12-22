/*
   FUN_0E3D1: lays out a string with Wrap_Text and draws each line left-aligned (0, Draw_String),
   right-aligned (1, Draw_String_Right), centred (2, Draw_String_Centered) or justified (3, Draw_Justified_String, last line
   left-aligned), then restores the string's spaces (Restore_Wrapped_Spaces) and clears the box count num_wrap_boxes.
   FUN_0E565: like FUN_0E3D1, draws each laid-out line left-aligned (0, FUN_0D400),
   right-aligned (1, Draw_Clipped_String_Right) or centred (2, Draw_Clipped_String_Centered).
   Add_Marked_Text_Areas: wraps a text with Wrap_Text and, placing each line as aligned left, right,
   centred or justified, adds a click area (Add_Set_Value_Area) over each span between 0x04 marks.
   Wrap_Text: wraps a text into lines (left, right, y and start position of each in
   the text_line_lefts/text_line_rights/text_line_tops/text_line_starts tables, count in num_text_lines) around the wrap boxes.
   Get_Wrapped_Text_Height: wraps a text at (0, 0) within a width and returns its height (last
   line's y plus the font height), or 0 if it has no lines, restoring the text's spaces.
   Get_Wrapped_Text_Width: wraps a text at (0, 0) within a width and returns the width its lines span when
   aligned left, right, centred or justified (rightmost end - leftmost start + 1).
   Clear_Wrap_Boxes: removes every box the text wraps around (num_wrap_boxes = 0).
   Add_Wrap_Box: adds a box (left, top, right, bottom) for the text to wrap around to the
   wrap_box_lefts/wrap_box_tops/wrap_box_rights/wrap_box_bottoms tables if fewer than 4 are set,
   and counts it in num_wrap_boxes.
   Add_Picture_Wrap_Box: adds a wrap box, as Add_Wrap_Box does, for a picture drawn at (left, top), sized
   by the picture's width and height.
   Restore_Wrapped_Spaces: turns the 0x15 line-break marks Wrap_Text put in a string back into spaces.
   Get_Font_Height: returns the current font's height (Far_Peek_Word(fonts_seg, 0x10)).
   Get_Font_Max_Char_Width: returns the current font's widest character width (of the 0x60 at offset 0x4A) plus
   its character spacing (offset 0x48).
   FUN_0EF89: like FUN_0E3D1 with a colour argument, draws each line left-aligned (0,
   FUN_0D8F9), right-aligned (1, FUN_0DCCC), centred (2, FUN_0DD03) or justified (3, FUN_0DD40).
   FUN_0F129: sets line_tables_allocated and allocates the four line tables text_line_lefts/text_line_rights/text_line_tops/text_line_starts,
   each Segment_To_Far_Pointer of a block of 8 from FUN_07B8F.
 */
#include "MOM.H"
int far *text_line_starts;   /* offset in the string where each laid-out line starts */
int far *text_line_tops;   /* screen y of each line */
int far *text_line_rights;   /* screen x of each line's right edge */
int far *text_line_lefts;   /* screen x of each line's left edge */
int num_text_lines;
int wrap_box_bottoms[4];     /* bottom y of each box the text wraps around */
int wrap_box_rights[4];     /* right x of each box */
int wrap_box_tops[4];     /* top y of each box */
int wrap_box_lefts[4];     /* left x of each box */
int line_tables_allocated = 0;    /* 1 once FUN_0F129 has allocated the line tables */
int num_wrap_boxes = 0;

void far FUN_0E3D1(int x, int y, int w, char *s, int align)
{
    int i;

    Wrap_Text(x, y, w, s);
    for (i = 0; i < num_text_lines; i++) {
        switch (align) {
        case 0:
            Draw_String(text_line_lefts[i], text_line_tops[i], s + text_line_starts[i]);
            break;
        case 1:
            /* the target pushes w as a fourth argument to Draw_String_Right and Draw_String_Centered, whose
               prototypes (used by other files) take three */
            ((int (far *)(int, int, char *, int))Draw_String_Right)(text_line_rights[i], text_line_tops[i], s + text_line_starts[i], w);
            break;
        case 2:
            ((int (far *)(int, int, char *, int))Draw_String_Centered)((text_line_lefts[i] + text_line_rights[i]) / 2, text_line_tops[i], s + text_line_starts[i], w);
            break;
        case 3:
            if (num_text_lines - 1 != i) {
                Draw_Justified_String(text_line_lefts[i], text_line_tops[i], s + text_line_starts[i], text_line_rights[i] - text_line_lefts[i]);
            } else {
                Draw_String(text_line_lefts[i], text_line_tops[i], s + text_line_starts[i]);
            }
            break;
        }
    }
    Restore_Wrapped_Spaces(s);
    num_wrap_boxes = 0;
}
void far FUN_0E565(int x, int y, int w, char *s, int align)
{
    int i;

    Wrap_Text(x, y, w, s);
    for (i = 0; i < num_text_lines; i++) {
        switch (align) {
        case 0:
            FUN_0D400(text_line_lefts[i], text_line_tops[i], s + text_line_starts[i]);
            break;
        case 1:
            /* the target pushes w as a fourth argument to Draw_Clipped_String_Right and Draw_Clipped_String_Centered, whose
               prototypes (used by other files) take three */
            ((int (far *)(int, int, char *, int))Draw_Clipped_String_Right)(text_line_rights[i], text_line_tops[i], s + text_line_starts[i], w);
            break;
        case 2:
            ((int (far *)(int, int, char *, int))Draw_Clipped_String_Centered)((text_line_lefts[i] + text_line_rights[i]) / 2, text_line_tops[i], s + text_line_starts[i], w);
            break;
        }
    }
    Restore_Wrapped_Spaces(s);
    num_wrap_boxes = 0;
}

/* Lays text out as FUN_0E3D1 would draw it and adds a click area (Add_Set_Value_Area) over each
   span between a pair of 0x04 marks: picking the nth stores n in the int at address `variable`. */
void far Add_Marked_Text_Areas(int x, int y, int width, char *text, int align, int variable, char *key, int help_entry)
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
    register int i;

    char_widths = (unsigned char far *)((long)Segment_To_Far_Pointer(fonts_seg) + 0x4A);
    font_height = Far_Peek_Byte(fonts_seg, 0x10);
    char_spacing = Far_Peek_Byte(fonts_seg, 0x48);
    first_area = Get_Control_Count();
    value = 1;
    Wrap_Text(x, y, width, text);
    slack = 0;
    for (i = 0; i < num_text_lines; i++) {
        text_width = Get_String_Width(text + text_line_starts[i]);
        if (num_text_lines - 1 == i && align == 3) {
            align = 0;
        }
        switch (align) {
        case 0:
            pen_x = text_line_lefts[i];
            break;
        case 1:
            pen_x = text_line_rights[i] - text_width;
            break;
        case 2:
            pen_x = (text_line_lefts[i] + text_line_rights[i]) / 2 - text_width / 2;
            break;
        case 3:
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
                /* the original tests p, not text[p], against 0x1D */
                while (text[p] != 0 && text[p] != 0x0D && text[p] != 0x14 && text[p] != 0x19 &&
                       text[p] != 0x15 && p != 0x1D) {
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
        /* the target stores c and then compares it in memory; written as a for condition,
           (c = text[pos]) != 0 compiles to or ax, ax instead */
        goto test;
        do {
            if (c == 4) {
                if (in_span == 0) {
                    in_span = 1;
                    span_lefts[num_spans] = pen_x;
                } else {
                    in_span = 0;
                    span_rights[num_spans] = pen_x;
                    num_spans++;
                }
            }
            if (c >= 0x20) {
                pen_x += char_widths[c - 0x20] + char_spacing;
                if (slack != 0 && c == 0x20) {
                    pen_x += space_extra;
                    if (spaces_done < spare_pixels) {
                        pen_x++;
                    }
                    spaces_done++;
                }
            }
            pos++;
        test:
            c = text[pos];
        } while (c != 0 && c != 0x15 && c != 0x0D && c != 0x14 && c != 0x19 && c != 0x1D);
        for (p = 0; p < num_spans; p++) {
            Add_Set_Value_Area(first_area, variable, value, span_lefts[p] - 1, text_line_tops[i] - 1, span_rights[p],
                      text_line_tops[i] + font_height, key, help_entry);
            value++;
        }
    }
    Restore_Wrapped_Spaces(text);
}
/* Wraps text into lines of the current font within width pixels from (x, y), around the wrap
   boxes, marking each wrap with 0x15; returns 0 with no lines if it runs past the screen's bottom. */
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
    register int p;
    register int i;

    line_start = 0;
    num_text_lines = 0;
    next_left = -1;
    char_widths = (unsigned char far *)((long)Segment_To_Far_Pointer(fonts_seg) + 0x4A);
    font_height = Far_Peek_Byte(fonts_seg, 0x10);
    char_spacing = Far_Peek_Byte(fonts_seg, 0x48);
    line_height = Far_Peek_Byte(fonts_seg, 0x44);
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
            if (line_y + font_height >= 200) {
                num_text_lines = 0;
                return 0;
            }
            /* take characters until the line is full or a line end:
               0x14 or 0x0D new line, 0x19 new line at y = the next two digits,
               0x1D go on at x = the next two digits */
            room = right - left + 1;
            last_space = -1;
            end_char = -1;
            for (p = line_start; -char_spacing <= room; p++) {
                c = text[p];
                if (c >= 0x20) {
                    room -= char_widths[c - 0x20] + char_spacing;
                    if (c == 0x20) {
                        last_space = p;
                    }
                } else if (c == 0x14 || c == 0x0D || c == 0 || c == 0x19 || c == 0x1D) {
                    room = -char_spacing - 1;
                    end_char = c;
                }
            }
            if (end_char == 0) {
                p--;
            }
            if (end_char != -1) {
                text_line_lefts[num_text_lines] = left;
                text_line_rights[num_text_lines] = right;
                text_line_tops[num_text_lines] = line_y;
                text_line_starts[num_text_lines] = line_start;
                num_text_lines++;
                /* the original reads the first digit twice */
                if (end_char == 0x19) {
                    number = (text[p] - '0') * 10;
                    number += text[p] - '0';
                    line_y = number - line_height;
                    p += 2;
                }
                if (end_char == 0x1D) {
                    number = (text[p] - '0') * 10;
                    number += text[p] - '0';
                    line_y -= line_height;
                    next_left = number;
                    p += 2;
                }
                line_start = p;
            } else {
                /* the line is full: break it at its last space */
                text_line_lefts[num_text_lines] = left;
                text_line_rights[num_text_lines] = right;
                text_line_tops[num_text_lines] = line_y;
                text_line_starts[num_text_lines] = line_start;
                num_text_lines++;
                if (last_space != -1) {
                    text[last_space] = 0x15;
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
/* Returns the height in pixels of text wrapped within width (0 if it has no lines). Callers pass
   an alignment as a third argument, which the routine ignores; the prototype leaves its
   parameters open for that. */
int far Get_Wrapped_Text_Height(int width, char *text, int unused)
{
    int font_height;
    int height;

    font_height = Far_Peek_Byte(fonts_seg, 0x10);
    Wrap_Text(0, 0, width, text);
    if (num_text_lines < 1) {
        return 0;
    }
    height = text_line_tops[num_text_lines - 1] + font_height;
    Restore_Wrapped_Spaces(text);
    return height;
}
/* Returns the width in pixels that text wrapped within width spans when its lines are aligned
   left (0), right (1), centred (2) or justified (3). */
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
        case 0:
            left = text_line_lefts[i];
            right = left + text_width;
            break;
        case 1:
            right = text_line_rights[i];
            left = right - text_width;
            break;
        case 2:
            center = (text_line_rights[i] + text_line_lefts[i]) / 2;
            left = center - text_width / 2;
            right = center + text_width / 2;
            break;
        case 3:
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
   height at the start of the picture's segment. */
void far Add_Picture_Wrap_Box(int left, int top, int picture)
{
    int width;
    int height;

    width = Far_Peek_Word(picture, 0);
    height = Far_Peek_Word(picture, 2);
    if (num_wrap_boxes < 4) {
        wrap_box_lefts[num_wrap_boxes] = left;
        wrap_box_tops[num_wrap_boxes] = top;
        wrap_box_rights[num_wrap_boxes] = left + width - 1;
        wrap_box_bottoms[num_wrap_boxes] = top + height - 1;
        num_wrap_boxes++;
    }
}

/* Turns the 0x15 line-break marks that Wrap_Text puts in place of the spaces where it wraps
   a text back into spaces. */
void far Restore_Wrapped_Spaces(char *text)
{
    int i;

    for (i = 0; text[i] != 0; i++) {
        if (text[i] == 0x15) {
            text[i] = ' ';
        }
    }
}

/* Returns the current font's height in pixels. */
int far Get_Font_Height(void)
{
    int height;

    height = Far_Peek_Word(fonts_seg, 0x10);
    return height;
}

/* Returns the width of the current font's widest character (of its 0x60 characters from ' ' on)
   plus its character spacing. */
int far Get_Font_Max_Char_Width(void)
{
    int char_width;
    register int widest;
    register int i;

    widest = 0;
    for (i = 0; i < 0x60; i++) {
        char_width = Far_Peek_Byte(fonts_seg, i + 0x4A);
        if (char_width > widest) {
            widest = char_width;
        }
    }
    widest += Far_Peek_Byte(fonts_seg, 0x48);
    return widest;
}

void far FUN_0EF89(int x, int y, int w, char *s, int align, int color)
{
    int i;

    Wrap_Text(x, y, w, s);
    for (i = 0; i < num_text_lines; i++) {
        switch (align) {
        case 0:
            FUN_0D8F9(text_line_lefts[i], text_line_tops[i], s + text_line_starts[i], color);
            break;
        case 1:
            /* the target pushes w and color as fourth and fifth arguments to FUN_0DCCC and
               FUN_0DD03, whose prototypes (used by other files) take four */
            ((void (far *)(int, int, char *, int, int))FUN_0DCCC)(text_line_rights[i], text_line_tops[i], s + text_line_starts[i], w, color);
            break;
        case 2:
            ((void (far *)(int, int, char *, int, int))FUN_0DD03)((text_line_lefts[i] + text_line_rights[i]) / 2, text_line_tops[i], s + text_line_starts[i], w, color);
            break;
        case 3:
            if (num_text_lines - 1 != i) {
                FUN_0DD40(text_line_lefts[i], text_line_tops[i], s + text_line_starts[i], text_line_rights[i] - text_line_lefts[i], color);
            } else {
                FUN_0D8F9(text_line_lefts[i], text_line_tops[i], s + text_line_starts[i], color);
            }
            break;
        }
    }
    Restore_Wrapped_Spaces(s);
    num_wrap_boxes = 0;
}

void far FUN_0F129(void)
{
    register int seg;

    line_tables_allocated = 1;
    seg = FUN_07B8F(8);
    text_line_lefts = Segment_To_Far_Pointer(seg);
    seg = FUN_07B8F(8);
    text_line_rights = Segment_To_Far_Pointer(seg);
    seg = FUN_07B8F(8);
    text_line_tops = Segment_To_Far_Pointer(seg);
    seg = FUN_07B8F(8);
    text_line_starts = Segment_To_Far_Pointer(seg);
}


