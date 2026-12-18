/*
   FUN_BFB90: after FUN_0AD61, sets the five g_9CAC layers of tile (x, y) of plane p to 1, sets its g_9CB4 bit 0x8 and clears bit 0x10, then calls FUN_BFCC7 on plane 1.
   FUN_BFCC7: after FUN_0AD61, if tile (x, y) of plane p has g_9CB4 bit 0x8, sets its bit 0x10 and clears its five g_9CAC layers.
   FUN_BFDD7: for each g_9CBC record (of g_BD94) with f_12 zero, calls FUN_BFDD2 on every tile within 2 of (f_0F, f_10) on plane f_11, x wrapping at 60, y kept in 0..39.
   FUN_BFEC5: returns field f_18 of g_9CBC record i.
   FUN_BFEDE: sums FUN_EC8B1 over the FUN_C008C tiles around g_9CBC record i, times 3/2 if its byte at 0x54 (f_43[0x11]) is positive, and returns a quarter of it.
   FUN_BFF9C: over the FUN_C008C tiles around g_9CBC record i, counts 1 for each with g_9CB8 bit 0x40 that FUN_103A4 finds set in plane p of g_9CA0, 2 for each it finds clear, and returns the count.
   FUN_C008C: stores in xs/ys the tiles of plane p within 2 of (x, y), corners cut, x wrapping at 60, y kept in 0..39, whose g_9CB4 bit 0x20 is clear, and returns their count.
   FUN_C0162: returns 0 if g_9CBC record i has f_14 zero; else caps f_15 at f_14, takes f_15 times 3 (if f_0E is 6 or byte 0x29 is 0 or 1) or times 2, adds 2 if byte 0x3E is 0 or 1, halves it if byte 0x4A is positive, halves any excess over FUN_BFEDE(i), adds 2 if byte 0x3C is 0 or 1 and 3 if byte 0x3D is 0 or 1, and returns that plus FUN_BFF9C(i).
   FUN_C030B: takes FUN_BFEDE(i) for g_9CBC record i, halves it if byte 0x4A is positive, adds 2 if byte 0x3C is 0 or 1 and 3 if byte 0x3D is 0 or 1, and returns that plus FUN_BFF9C(i).
   FUN_C0985: returns 0 if g_9CBC record i has f_14 zero or f_12 (owner) 5; else sums 2 if byte 0x2F is 0 or 1, 3 if byte 0x30 is, 5 if byte 0x33 is and 8 if byte 0x34 is, and returns the sum.
 */
#include "MOM.H"

void far FUN_BFB90(int x, int y, int p)
{
    FUN_0AD61();
    g_9CAC[p][0][y][x] = 1;
    g_9CAC[p][1][y][x] = 1;
    g_9CAC[p][2][y][x] = 1;
    g_9CAC[p][3][y][x] = 1;
    g_9CAC[p][4][y][x] = 1;
    g_9CB4[p][y][x] = g_9CB4[p][y][x] | 8;
    g_9CB4[p][y][x] = g_9CB4[p][y][x] & 0xEF;
    if (p == 1) {
        FUN_BFCC7(x, y, p);
    }
}
void far FUN_BFCC7(int x, int y, int p)
{
    FUN_0AD61();
    if (g_9CB4[p][y][x] & 8) {
        g_9CB4[p][y][x] = g_9CB4[p][y][x] | 0x10;
        g_9CAC[p][0][y][x] = 0;
        g_9CAC[p][1][y][x] = 0;
        g_9CAC[p][2][y][x] = 0;
        g_9CAC[p][3][y][x] = 0;
        g_9CAC[p][4][y][x] = 0;
    }
}
void far FUN_BFDD2(int x, int y, int p)
{
}
void far FUN_BFDD7(void)
{
    int i;
    int wx;
    int x, y, p;
    int tx, ty;
    int r;

    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 != 0) {
            continue;
        }
        x = g_9CBC[i].f_0F;
        y = g_9CBC[i].f_10;
        p = g_9CBC[i].f_11;
        if (g_9CBC[i].f_14 >= 8) {
        } else {
        }
        r = 2;
        for (ty = y - r; ty < y + r + 1; ty++) {
            if (ty >= 0 && ty < 40) {
                for (tx = x - r; tx < x + r + 1; tx++) {
                    wx = tx;
                    if (wx < 0) {
                        wx += 60;
                    }
                    if (wx >= 60) {
                        wx -= 60;
                    }
                    FUN_BFDD2(wx, ty, p);
                }
            }
        }
    }
}
int far FUN_BFEC5(int i)
{
    return g_9CBC[i].f_18;
}
int far FUN_BFEDE(int i)
{
    int n;
    int p;
    int xs[25];
    int ys[25];
    int k;
    int sum;

    p = g_9CBC[i].f_11;
    n = FUN_C008C(g_9CBC[i].f_0F, g_9CBC[i].f_10, p, xs, ys);
    sum = 0;
    for (k = 0; k < n; k++) {
        sum += FUN_EC8B1(xs[k], ys[k], p);
    }
    if ((signed char)g_9CBC[i].f_43[0x11] > 0) {
        sum = sum * 3 / 2;
    }
    return sum / 4;
}
int far FUN_BFF9C(int i)
{
    int n;
    int p;
    int t;
    int xs[25];
    int ys[25];
    int k;
    int count;

    p = g_9CBC[i].f_11;
    n = FUN_C008C(g_9CBC[i].f_0F, g_9CBC[i].f_10, p, xs, ys);
    count = 0;
    for (k = 0; k < n; k++) {
        if (g_9CB8[p][ys[k]][xs[k]] & 0x40) {
            t = ys[k] * 60 + xs[k];
            if (FUN_103A4(t, g_9CA0 + p * 2400)) {
                count++;
            } else {
                count += 2;
            }
        }
    }
    return count;
}
int far FUN_C008C(int x, int y, int p, int *xs, int *ys)
{
    int n;
    int lo;
    int hi;
    int dx;
    int ty;
    char far *row;
    int dy;
    int wx;

    n = 0;
    for (dy = -2; dy <= 2; dy++) {
        ty = y + dy;
        if (ty < 0) {
            continue;
        }
        if (ty >= 40) {
            continue;
        }
        lo = -2;
        hi = 2;
        if (dy == -2 || dy == 2) {
            lo = -1;
            hi = 1;
        }
        row = g_9CB4[p][ty];
        for (dx = lo; dx <= hi; dx++) {
            wx = x + dx;
            if (wx < 0) {
                wx += 60;
            }
            if (wx >= 60) {
                wx -= 60;
            }
            if ((row[wx] & 0x20) == 0) {
                xs[n] = wx;
                ys[n] = ty;
                n++;
            }
        }
    }
    return n;
}
int far FUN_C0162(int i)
{
    int food;
    int n;

    if (g_9CBC[i].f_14 == 0) {
        return 0;
    }
    food = FUN_BFEDE(i);
    if (g_9CBC[i].f_15 > g_9CBC[i].f_14) {
        g_9CBC[i].f_15 = g_9CBC[i].f_14;
    }
    n = (g_9CBC[i].f_0E == 6 || g_9CBC[i].f_1F[0x0A] == 1 || g_9CBC[i].f_1F[0x0A] == 0)
        ? g_9CBC[i].f_15 * 3 : g_9CBC[i].f_15 * 2;
    if (g_9CBC[i].f_1F[0x1F] == 1 || g_9CBC[i].f_1F[0x1F] == 0) {
        n += 2;
    }
    if ((signed char)g_9CBC[i].f_43[0x07] > 0) {
        n /= 2;
    }
    if (n > food) {
        n = food + (n - food) / 2;
    }
    if (g_9CBC[i].f_1F[0x1D] == 1 || g_9CBC[i].f_1F[0x1D] == 0) {
        n += 2;
    }
    if (g_9CBC[i].f_1F[0x1E] == 1 || g_9CBC[i].f_1F[0x1E] == 0) {
        n += 3;
    }
    n += FUN_BFF9C(i);
    return n;
}
int far FUN_C030B(int i)
{
    int n;

    n = FUN_BFEDE(i);
    if ((signed char)g_9CBC[i].f_43[0x07] > 0) {
        n /= 2;
    }
    if (g_9CBC[i].f_1F[0x1D] == 1 || g_9CBC[i].f_1F[0x1D] == 0) {
        n += 2;
    }
    if (g_9CBC[i].f_1F[0x1E] == 1 || g_9CBC[i].f_1F[0x1E] == 0) {
        n += 3;
    }
    n += FUN_BFF9C(i);
    return n;
}
int far FUN_C0985(int i)
{
    int owner;
    int n;

    owner = g_9CBC[i].f_12;
    if (g_9CBC[i].f_14 == 0 || owner == 5) {
        return 0;
    }
    n = 0;
    if (g_9CBC[i].f_1F[0x10] == 1 || g_9CBC[i].f_1F[0x10] == 0) {
        n += 2;
    }
    if (g_9CBC[i].f_1F[0x11] == 1 || g_9CBC[i].f_1F[0x11] == 0) {
        n += 3;
    }
    if (g_9CBC[i].f_1F[0x14] == 1 || g_9CBC[i].f_1F[0x14] == 0) {
        n += 5;
    }
    if (g_9CBC[i].f_1F[0x15] == 1 || g_9CBC[i].f_1F[0x15] == 0) {
        n += 8;
    }
    return n;
}

