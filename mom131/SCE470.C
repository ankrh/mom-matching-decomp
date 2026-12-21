/*
 * FUN_CE470: returns 2.
 * FUN_CE47A: prepares the map, finds a path if the destination is reachable, and copies its tile values to the output array.
 * FUN_CEA78: widens the span between (x1, y1) and (x2, y2) into a box: top/bottom extend the y range by a quarter of its size (top clamped to 0..39); left/right extend the x range by a quarter of its size, or by 5 when it spans over 30, wrapping on a 60-wide world.
 * FUN_CEB6B: fills coordinate and value arrays from a computed path, or calls FUN_10C2A and marks its entries with 2.
 * FUN_CF036: marks the selected g_9C90 record with -1 when its index is between 1 and 139.
 */
#include "MOM.H"
int far FUN_CE470(void)
{
    return 2;
}

int far FUN_CE47A(int a, int b, int x, int y, int mode, signed char *xs, signed char *ys, signed char *out, int p9, int p10, int p11, int p12, int p13, int p14)
{
    int count, i;
    FUN_0AD61();
    FUN_CEC7F(p9, p10, p11, p12, p13, p14, mode);
    if (g_9CA4->f_0[y][x] == -1) return 0;
    count = FUN_10C2A(a, b, x, y, xs, ys, 60);
    for (i = 0; i < count; i++)
        out[i] = g_9CA4->f_0[(unsigned char)ys[i]][(unsigned char)xs[i]];
    return count;
}

int far FUN_CE51E(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11, signed char * p12, signed char * p13, signed char * p14, int p15, int p16, int p17, int p18, int p19)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_CEA78(int x1, int y1, int x2, int y2, int *left, int *top, int *right, int *bottom)
{
    int mx;
    int my;
    int dist;

    my = FUN_02CC8(y1 - y2) / 4;
    if (y1 <= y2) {
        *top = y1 - my;
        *bottom = y2 + my;
    } else {
        *top = y2 - my;
        *bottom = y1 + my;
    }
    if (*top < 0) *top = 0;
    if (*top >= 40) *top = 39;
    dist = FUN_02CC8(x1 - x2);
    if (dist > 30) {
        mx = 5;
        if (x1 <= x2) {
            *left = x2 - mx;
            *right = x1 + mx;
        } else {
            *left = x1 - mx;
            *right = x2 + mx;
        }
    } else {
        mx = dist / 4;
        if (x1 <= x2) {
            *left = x1 - mx;
            *right = x2 + mx;
        } else {
            *left = x2 - mx;
            *right = x1 + mx;
        }
    }
    if (*left < 0) *left += 60;
    if (*right >= 60) *right -= 60;
}

int far FUN_CEB6B(int mode, int a, int b, int x, int y, signed char *xs, signed char *ys, signed char *out)
{
    int pos, count, px, py;
    int i, n;
    FUN_0AD61();
    n = 0;
    if (mode) {
        count = FUN_10C2A(a, b, x, y, xs, ys, 60);
        for (i = 0; i < count; i++) out[i] = 2;
        return count;
    }
    pos = x + y * 60;
    while (g_9CA4->f_12C0[pos] != pos) {
        ((int far *)g_9CA4[1].f_0)[n] = pos;
        pos = g_9CA4->f_12C0[pos];
        n++;
    }
    for (i = 0; i < n; i++) {
        px = ((int far *)g_9CA4[1].f_0)[n - 1 - i] % 60;
        py = ((int far *)g_9CA4[1].f_0)[n - 1 - i] / 60;
        xs[i] = px;
        ys[i] = py;
        out[i] = g_9CA4->f_0[py][px];
    }
    return n;
}

void far FUN_CEC7F(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_CF036(void)
{
    if (g_6EE8[5][2][3] > 0 && g_6EE8[5][2][3] < 140)
        ((struct s_9C90 far *)g_9C90)[g_6EE8[5][2][3]].f_00 = -1;
}

void far FUN_CF05D(int p1, int p2, int p3, int p4, int p5, int p6, signed char * p7, signed char * p8, signed char * p9)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

