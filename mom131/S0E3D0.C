/*
   FUN_0E3D1: lays out a string with FUN_0E978 and draws each line left-aligned (0, Draw_String),
   right-aligned (1, Draw_String_Right), centred (2, Draw_String_Centered) or justified (3, Draw_Justified_String, last line
   left-aligned), then restores the string's spaces (Restore_Wrapped_Spaces) and clears the box count num_wrap_boxes.
   FUN_0E565: like FUN_0E3D1, draws each laid-out line left-aligned (0, FUN_0D400),
   right-aligned (1, Draw_Clipped_String_Right) or centred (2, Draw_Clipped_String_Centered).
   FUN_0E665: lays out a string with FUN_0E978 and, measuring each line as aligned left, right,
   centred or justified, passes each span between a pair of 0x04 marks to Add_Set_Value_Area.
   FUN_0E978: lays out a text string into lines (left, right, y and start position of each in
   the text_line_lefts/text_line_rights/text_line_tops/text_line_starts tables, count in num_text_lines) around the wrap_box_bottoms..wrap_box_lefts boxes.
   FUN_0ECA8: lays out a string at (0, 0) in width w and returns the height of the text (last
   line's y plus the font height), or 0 if it has no lines, restoring the string's spaces.
   FUN_0ED06: lays out a string at (0, 0) in width w and returns the width its lines span when
   aligned left, right, centred or justified (rightmost end - leftmost start + 1).
   Clear_Wrap_Boxes: removes every box the text wraps around (num_wrap_boxes = 0).
   Add_Wrap_Box: adds a box (left, top, right, bottom) for the text to wrap around to the
   wrap_box_lefts/wrap_box_tops/wrap_box_rights/wrap_box_bottoms tables if fewer than 4 are set,
   and counts it in num_wrap_boxes.
   FUN_0EE83: adds a box at (left, top) sized by the width and height Far_Peek_Word gives for a
   picture, the same way as Add_Wrap_Box.
   Restore_Wrapped_Spaces: turns the 0x15 line-break marks FUN_0E978 put in a string back into spaces.
   FUN_0EF1D: returns the current font's height (Far_Peek_Word(fonts_seg, 0x10)).
   FUN_0EF3E: returns the current font's widest glyph width (of the 0x60 at offset 0x4A) plus
   its letter gap (offset 0x48).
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

    FUN_0E978(x, y, w, s);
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

    FUN_0E978(x, y, w, s);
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

void far FUN_0E665(int x, int y, int w, char *s, int align, int arg10, char *arg12, int arg14)
{
    int h;
    int gap;
    int cx;
    int pos;
    int extra;
    int c;
    int handle;
    int cnt;
    int n;
    int toggle;
    int k;
    int rem;
    int spaces;
    int per;
    int textw;
    unsigned char far *widths;
    int starts[10];
    int ends[10];
    register int p;
    register int i;

    widths = (unsigned char far *)((long)Segment_To_Far_Pointer(fonts_seg) + 0x4A);
    h = Far_Peek_Byte(fonts_seg, 0x10);
    gap = Far_Peek_Byte(fonts_seg, 0x48);
    handle = Get_Control_Count();
    cnt = 1;
    FUN_0E978(x, y, w, s);
    extra = 0;
    for (i = 0; i < num_text_lines; i++) {
        textw = Get_String_Width(s + text_line_starts[i]);
        if (num_text_lines - 1 == i && align == 3) {
            align = 0;
        }
        switch (align) {
        case 0:
            cx = text_line_lefts[i];
            break;
        case 1:
            cx = text_line_rights[i] - textw;
            break;
        case 2:
            cx = (text_line_lefts[i] + text_line_rights[i]) / 2 - textw / 2;
            break;
        case 3:
            cx = text_line_lefts[i];
            extra = text_line_rights[i] - cx;
            if (extra < 0) {
                extra = 0;
            }
            if (extra != 0) {
                k = 0;
                rem = 0;
                p = text_line_starts[i];
                spaces = 0;
                while (s[p] != 0 && s[p] != 0x0D && s[p] != 0x14 && s[p] != 0x19 &&
                       s[p] != 0x15 && p != 0x1D) {
                    if (s[p] == ' ') {
                        spaces++;
                    }
                    p++;
                }
                if (spaces == 0) {
                    extra = 0;
                }
                extra -= textw;
                if (extra <= 0) {
                    extra = 0;
                } else {
                    rem = extra % spaces;
                    per = extra / spaces;
                }
            }
            break;
        }
        pos = text_line_starts[i];
        n = 0;
        toggle = 0;
        /* the target stores c and then compares it in memory; written as a for condition,
           (c = s[pos]) != 0 compiles to or ax, ax instead */
        goto test;
        do {
            if (c == 4) {
                if (toggle == 0) {
                    toggle = 1;
                    starts[n] = cx;
                } else {
                    toggle = 0;
                    ends[n] = cx;
                    n++;
                }
            }
            if (c >= 0x20) {
                cx += widths[c - 0x20] + gap;
                if (extra != 0 && c == 0x20) {
                    cx += per;
                    if (k < rem) {
                        cx++;
                    }
                    k++;
                }
            }
            pos++;
        test:
            c = s[pos];
        } while (c != 0 && c != 0x15 && c != 0x0D && c != 0x14 && c != 0x19 && c != 0x1D);
        for (p = 0; p < n; p++) {
            Add_Set_Value_Area(handle, arg10, cnt, starts[p] - 1, text_line_tops[i] - 1, ends[p], text_line_tops[i] + h,
                      arg12, arg14);
            cnt++;
        }
    }
    Restore_Wrapped_Spaces(s);
}
int far FUN_0E978(int x, int y, int w, char *s)
{
    int pos;
    int h;
    int gap;
    int lineh;
    int brk;
    int left;
    int cy;
    int right;
    int hit;
    int sp;
    int c;
    int n;
    int room;
    int next;
    unsigned char far *widths;
    register int p;
    register int i;

    pos = 0;
    num_text_lines = 0;
    next = -1;
    widths = (unsigned char far *)((long)Segment_To_Far_Pointer(fonts_seg) + 0x4A);
    h = Far_Peek_Byte(fonts_seg, 0x10);
    gap = Far_Peek_Byte(fonts_seg, 0x48);
    lineh = Far_Peek_Byte(fonts_seg, 0x44);
    cy = y;
    while (s[pos] != 0) {
        hit = 0;
        if (next == -1) {
            left = x;
            right = x + w - 1;
        } else {
            left = next;
            right = x + w - 1;
            next = -1;
        }
        for (i = 0; i < num_wrap_boxes && hit == 0; i++) {
            if ((wrap_box_tops[i] <= cy && wrap_box_bottoms[i] >= cy) ||
                (wrap_box_tops[i] <= cy + lineh && wrap_box_bottoms[i] >= cy + h)) {
                if (wrap_box_rights[i] > left && wrap_box_lefts[i] < right) {
                    if (wrap_box_lefts[i] > left) {
                        right = wrap_box_lefts[i] - 1;
                    } else {
                        left = wrap_box_rights[i] + 1;
                    }
                }
                if (left >= right) {
                    hit = 1;
                }
            }
        }
        if (hit == 0) {
            if (cy + h >= 200) {
                num_text_lines = 0;
                return 0;
            }
            room = right - left + 1;
            sp = -1;
            brk = -1;
            for (p = pos; -gap <= room; p++) {
                c = s[p];
                if (c >= 0x20) {
                    room -= widths[c - 0x20] + gap;
                    if (c == 0x20) {
                        sp = p;
                    }
                } else if (c == 0x14 || c == 0x0D || c == 0 || c == 0x19 || c == 0x1D) {
                    room = -gap - 1;
                    brk = c;
                }
            }
            if (brk == 0) {
                p--;
            }
            if (brk != -1) {
                text_line_lefts[num_text_lines] = left;
                text_line_rights[num_text_lines] = right;
                text_line_tops[num_text_lines] = cy;
                text_line_starts[num_text_lines] = pos;
                num_text_lines++;
                if (brk == 0x19) {
                    n = (s[p] - '0') * 10;
                    n += s[p] - '0';
                    cy = n - lineh;
                    p += 2;
                }
                if (brk == 0x1D) {
                    n = (s[p] - '0') * 10;
                    n += s[p] - '0';
                    cy -= lineh;
                    next = n;
                    p += 2;
                }
                pos = p;
            } else {
                text_line_lefts[num_text_lines] = left;
                text_line_rights[num_text_lines] = right;
                text_line_tops[num_text_lines] = cy;
                text_line_starts[num_text_lines] = pos;
                num_text_lines++;
                if (sp != -1) {
                    s[sp] = 0x15;
                    pos = sp + 1;
                }
            }
        }
        if (x + w - 1 > right) {
            next = right + 1;
        } else {
            cy += lineh;
        }
    }
}
int far FUN_0ECA8(int w, char *s, int unused)
{
    int h;
    int bottom;

    h = Far_Peek_Byte(fonts_seg, 0x10);
    FUN_0E978(0, 0, w, s);
    if (num_text_lines < 1) {
        return 0;
    }
    bottom = text_line_tops[num_text_lines - 1] + h;
    Restore_Wrapped_Spaces(s);
    return bottom;
}
int far FUN_0ED06(int w, char *s, int align)
{
    int width;
    int right;
    int mid;
    int textw;
    int minleft;
    int maxright;
    register int i;
    register int left;

    FUN_0E978(0, 0, w, s);
    minleft = 1000;
    maxright = 0;
    for (i = 0; i < num_text_lines; i++) {
        textw = Get_String_Width(s + text_line_starts[i]) - 1;
        switch (align) {
        case 0:
            left = text_line_lefts[i];
            right = left + textw;
            break;
        case 1:
            right = text_line_rights[i];
            left = right - textw;
            break;
        case 2:
            mid = (text_line_rights[i] + text_line_lefts[i]) / 2;
            left = mid - textw / 2;
            right = mid + textw / 2;
            break;
        case 3:
            left = text_line_lefts[i];
            right = text_line_rights[i];
            break;
        }
        if (left < minleft) {
            minleft = left;
        }
        if (right > maxright) {
            maxright = right;
        }
    }
    Restore_Wrapped_Spaces(s);
    width = maxright - minleft + 1;
    return width;
}
/* Removes every box that FUN_0E978 lays text out around. */
void far Clear_Wrap_Boxes(void)
{
    num_wrap_boxes = 0;
}

/* Adds a box (screen corners left, top, right, bottom) for FUN_0E978 to lay text out around;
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

void far FUN_0EE83(int left, int top, int pic)
{
    int w;
    int h;

    w = Far_Peek_Word(pic, 0);
    h = Far_Peek_Word(pic, 2);
    if (num_wrap_boxes < 4) {
        wrap_box_lefts[num_wrap_boxes] = left;
        wrap_box_tops[num_wrap_boxes] = top;
        wrap_box_rights[num_wrap_boxes] = left + w - 1;
        wrap_box_bottoms[num_wrap_boxes] = top + h - 1;
        num_wrap_boxes++;
    }
}

/* Turns the 0x15 line-break marks that FUN_0E978 puts in place of the spaces where it wraps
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

int far FUN_0EF1D(void)
{
    int h;

    h = Far_Peek_Word(fonts_seg, 0x10);
    return h;
}

int far FUN_0EF3E(void)
{
    int w;
    register int widest;
    register int i;

    widest = 0;
    for (i = 0; i < 0x60; i++) {
        w = Far_Peek_Byte(fonts_seg, i + 0x4A);
        if (w > widest) {
            widest = w;
        }
    }
    widest += Far_Peek_Byte(fonts_seg, 0x48);
    return widest;
}

void far FUN_0EF89(int x, int y, int w, char *s, int align, int color)
{
    int i;

    FUN_0E978(x, y, w, s);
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


