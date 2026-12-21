/*
   FUN_0E3D1: lays out a string with FUN_0E978 and draws each line left-aligned (0, FUN_0CC63),
   right-aligned (1, FUN_0C9DC), centred (2, FUN_0CA11) or justified (3, FUN_0CC41, last line
   left-aligned), then restores the string's spaces (FUN_0EEF7) and clears the box count g_7842.
   FUN_0E565: like FUN_0E3D1, draws each laid-out line left-aligned (0, FUN_0D400),
   right-aligned (1, FUN_0CB62) or centred (2, FUN_0CB97).
   FUN_0E665: lays out a string with FUN_0E978 and, measuring each line as aligned left, right,
   centred or justified, passes each span between a pair of 0x04 marks to FUN_1E04D.
   FUN_0E978: lays out a text string into lines (left, right, y and start position of each in
   the g_E836/g_E832/g_E82E/g_E82A tables, count in g_E83A) around the g_E83C..g_E854 boxes.
   FUN_0ECA8: lays out a string at (0, 0) in width w and returns the height of the text (last
   line's y plus the font height), or 0 if it has no lines, restoring the string's spaces.
   FUN_0ED06: lays out a string at (0, 0) in width w and returns the width its lines span when
   aligned left, right, centred or justified (rightmost end - leftmost start + 1).
   FUN_0EE34: clears the box count g_7842.
   FUN_0EE3F: adds a box (left, top, right, bottom) to the g_E854/g_E84C/g_E844/g_E83C tables
   if fewer than 4 are set, and counts it in g_7842.
   FUN_0EE83: adds a box at (left, top) sized by the width and height FUN_07A3D gives for a
   picture, the same way as FUN_0EE3F.
   FUN_0EEF7: turns the 0x15 line-break marks FUN_0E978 put in a string back into spaces.
   FUN_0EF1D: returns the current font's height (FUN_07A3D(fonts_seg, 0x10)).
   FUN_0EF3E: returns the current font's widest glyph width (of the 0x60 at offset 0x4A) plus
   its letter gap (offset 0x48).
   FUN_0EF89: like FUN_0E3D1 with a colour argument, draws each line left-aligned (0,
   FUN_0D8F9), right-aligned (1, FUN_0DCCC), centred (2, FUN_0DD03) or justified (3, FUN_0DD40).
   FUN_0F129: sets g_7840 and allocates the four line tables g_E836/g_E832/g_E82E/g_E82A,
   each FUN_07F20 of a block of 8 from FUN_07B8F.
 */
#include "MOM.H"
int far *g_E82A;
int far *g_E82E;
int far *g_E832;
int far *g_E836;
int g_E83A;
int g_E83C[4];
int g_E844[4];
int g_E84C[4];
int g_E854[4];
int g_7840 = 0;
int g_7842 = 0;

void far FUN_0E3D1(int x, int y, int w, char *s, int align)
{
    int i;

    FUN_0E978(x, y, w, s);
    for (i = 0; i < g_E83A; i++) {
        switch (align) {
        case 0:
            FUN_0CC63(g_E836[i], g_E82E[i], s + g_E82A[i]);
            break;
        case 1:
            /* the target pushes w as a fourth argument to FUN_0C9DC and FUN_0CA11, whose
               prototypes (used by other files) take three */
            ((int (far *)(int, int, char *, int))FUN_0C9DC)(g_E832[i], g_E82E[i], s + g_E82A[i], w);
            break;
        case 2:
            ((int (far *)(int, int, char *, int))FUN_0CA11)((g_E836[i] + g_E832[i]) / 2, g_E82E[i], s + g_E82A[i], w);
            break;
        case 3:
            if (g_E83A - 1 != i) {
                FUN_0CC41(g_E836[i], g_E82E[i], s + g_E82A[i], g_E832[i] - g_E836[i]);
            } else {
                FUN_0CC63(g_E836[i], g_E82E[i], s + g_E82A[i]);
            }
            break;
        }
    }
    FUN_0EEF7(s);
    g_7842 = 0;
}
void far FUN_0E565(int x, int y, int w, char *s, int align)
{
    int i;

    FUN_0E978(x, y, w, s);
    for (i = 0; i < g_E83A; i++) {
        switch (align) {
        case 0:
            FUN_0D400(g_E836[i], g_E82E[i], s + g_E82A[i]);
            break;
        case 1:
            /* the target pushes w as a fourth argument to FUN_0CB62 and FUN_0CB97, whose
               prototypes (used by other files) take three */
            ((int (far *)(int, int, char *, int))FUN_0CB62)(g_E832[i], g_E82E[i], s + g_E82A[i], w);
            break;
        case 2:
            ((int (far *)(int, int, char *, int))FUN_0CB97)((g_E836[i] + g_E832[i]) / 2, g_E82E[i], s + g_E82A[i], w);
            break;
        }
    }
    FUN_0EEF7(s);
    g_7842 = 0;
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

    widths = (unsigned char far *)((long)FUN_07F20(fonts_seg) + 0x4A);
    h = FUN_07A29(fonts_seg, 0x10);
    gap = FUN_07A29(fonts_seg, 0x48);
    handle = FUN_1FB65();
    cnt = 1;
    FUN_0E978(x, y, w, s);
    extra = 0;
    for (i = 0; i < g_E83A; i++) {
        textw = FUN_0E26A(s + g_E82A[i]);
        if (g_E83A - 1 == i && align == 3) {
            align = 0;
        }
        switch (align) {
        case 0:
            cx = g_E836[i];
            break;
        case 1:
            cx = g_E832[i] - textw;
            break;
        case 2:
            cx = (g_E836[i] + g_E832[i]) / 2 - textw / 2;
            break;
        case 3:
            cx = g_E836[i];
            extra = g_E832[i] - cx;
            if (extra < 0) {
                extra = 0;
            }
            if (extra != 0) {
                k = 0;
                rem = 0;
                p = g_E82A[i];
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
        pos = g_E82A[i];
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
            FUN_1E04D(handle, arg10, cnt, starts[p] - 1, g_E82E[i] - 1, ends[p], g_E82E[i] + h,
                      arg12, arg14);
            cnt++;
        }
    }
    FUN_0EEF7(s);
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
    g_E83A = 0;
    next = -1;
    widths = (unsigned char far *)((long)FUN_07F20(fonts_seg) + 0x4A);
    h = FUN_07A29(fonts_seg, 0x10);
    gap = FUN_07A29(fonts_seg, 0x48);
    lineh = FUN_07A29(fonts_seg, 0x44);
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
        for (i = 0; i < g_7842 && hit == 0; i++) {
            if ((g_E84C[i] <= cy && g_E83C[i] >= cy) ||
                (g_E84C[i] <= cy + lineh && g_E83C[i] >= cy + h)) {
                if (g_E844[i] > left && g_E854[i] < right) {
                    if (g_E854[i] > left) {
                        right = g_E854[i] - 1;
                    } else {
                        left = g_E844[i] + 1;
                    }
                }
                if (left >= right) {
                    hit = 1;
                }
            }
        }
        if (hit == 0) {
            if (cy + h >= 200) {
                g_E83A = 0;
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
                g_E836[g_E83A] = left;
                g_E832[g_E83A] = right;
                g_E82E[g_E83A] = cy;
                g_E82A[g_E83A] = pos;
                g_E83A++;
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
                g_E836[g_E83A] = left;
                g_E832[g_E83A] = right;
                g_E82E[g_E83A] = cy;
                g_E82A[g_E83A] = pos;
                g_E83A++;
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

    h = FUN_07A29(fonts_seg, 0x10);
    FUN_0E978(0, 0, w, s);
    if (g_E83A < 1) {
        return 0;
    }
    bottom = g_E82E[g_E83A - 1] + h;
    FUN_0EEF7(s);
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
    for (i = 0; i < g_E83A; i++) {
        textw = FUN_0E26A(s + g_E82A[i]) - 1;
        switch (align) {
        case 0:
            left = g_E836[i];
            right = left + textw;
            break;
        case 1:
            right = g_E832[i];
            left = right - textw;
            break;
        case 2:
            mid = (g_E832[i] + g_E836[i]) / 2;
            left = mid - textw / 2;
            right = mid + textw / 2;
            break;
        case 3:
            left = g_E836[i];
            right = g_E832[i];
            break;
        }
        if (left < minleft) {
            minleft = left;
        }
        if (right > maxright) {
            maxright = right;
        }
    }
    FUN_0EEF7(s);
    width = maxright - minleft + 1;
    return width;
}
void far FUN_0EE34(void)
{
    g_7842 = 0;
}

void far FUN_0EE3F(int left, int top, int right, int bottom)
{
    if (g_7842 < 4) {
        g_E854[g_7842] = left;
        g_E84C[g_7842] = top;
        g_E844[g_7842] = right;
        g_E83C[g_7842] = bottom;
        g_7842++;
    }
}

void far FUN_0EE83(int left, int top, int pic)
{
    int w;
    int h;

    w = FUN_07A3D(pic, 0);
    h = FUN_07A3D(pic, 2);
    if (g_7842 < 4) {
        g_E854[g_7842] = left;
        g_E84C[g_7842] = top;
        g_E844[g_7842] = left + w - 1;
        g_E83C[g_7842] = top + h - 1;
        g_7842++;
    }
}

void far FUN_0EEF7(char *s)
{
    int i;

    for (i = 0; s[i] != 0; i++) {
        if (s[i] == 0x15) {
            s[i] = 0x20;
        }
    }
}

int far FUN_0EF1D(void)
{
    int h;

    h = FUN_07A3D(fonts_seg, 0x10);
    return h;
}

int far FUN_0EF3E(void)
{
    int w;
    register int widest;
    register int i;

    widest = 0;
    for (i = 0; i < 0x60; i++) {
        w = FUN_07A29(fonts_seg, i + 0x4A);
        if (w > widest) {
            widest = w;
        }
    }
    widest += FUN_07A29(fonts_seg, 0x48);
    return widest;
}

void far FUN_0EF89(int x, int y, int w, char *s, int align, int color)
{
    int i;

    FUN_0E978(x, y, w, s);
    for (i = 0; i < g_E83A; i++) {
        switch (align) {
        case 0:
            FUN_0D8F9(g_E836[i], g_E82E[i], s + g_E82A[i], color);
            break;
        case 1:
            /* the target pushes w and color as fourth and fifth arguments to FUN_0DCCC and
               FUN_0DD03, whose prototypes (used by other files) take four */
            ((void (far *)(int, int, char *, int, int))FUN_0DCCC)(g_E832[i], g_E82E[i], s + g_E82A[i], w, color);
            break;
        case 2:
            ((void (far *)(int, int, char *, int, int))FUN_0DD03)((g_E836[i] + g_E832[i]) / 2, g_E82E[i], s + g_E82A[i], w, color);
            break;
        case 3:
            if (g_E83A - 1 != i) {
                FUN_0DD40(g_E836[i], g_E82E[i], s + g_E82A[i], g_E832[i] - g_E836[i], color);
            } else {
                FUN_0D8F9(g_E836[i], g_E82E[i], s + g_E82A[i], color);
            }
            break;
        }
    }
    FUN_0EEF7(s);
    g_7842 = 0;
}

void far FUN_0F129(void)
{
    register int seg;

    g_7840 = 1;
    seg = FUN_07B8F(8);
    g_E836 = FUN_07F20(seg);
    seg = FUN_07B8F(8);
    g_E832 = FUN_07F20(seg);
    seg = FUN_07B8F(8);
    g_E82E = FUN_07F20(seg);
    seg = FUN_07B8F(8);
    g_E82A = FUN_07F20(seg);
}


