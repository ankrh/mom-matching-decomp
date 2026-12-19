/*
   FUN_0E978: lays out a text string into lines (left, right, y and start position of each in
   the g_E836/g_E832/g_E82E/g_E82A tables, count in g_E83A) around the g_E83C..g_E854 boxes.
   FUN_0EE34: clears the box count g_7842.
   FUN_0EE3F: adds a box (left, top, right, bottom) to the g_E854/g_E84C/g_E844/g_E83C tables
   if fewer than 4 are set, and counts it in g_7842.
   FUN_0EE83: adds a box at (left, top) sized by the width and height FUN_07A3D gives for a
   picture, the same way as FUN_0EE3F.
   FUN_0EEF7: turns the 0x15 line-break marks FUN_0E978 put in a string back into spaces.
 */
#include "MOM.H"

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
    widths = (unsigned char far *)((long)FUN_07F20(g_E820) + 0x4A);
    h = FUN_07A29(g_E820, 0x10);
    gap = FUN_07A29(g_E820, 0x48);
    lineh = FUN_07A29(g_E820, 0x44);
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
