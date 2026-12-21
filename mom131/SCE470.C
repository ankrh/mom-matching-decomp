/*
 * FUN_CE470: returns 2.
 * FUN_CE47A: prepares the map, finds a path if the destination is reachable, and copies its tile values to the output array.
 * FUN_CE51E: returns a cached g_9C90 path matching (p7, p8)->(p9, p10) on plane p11 when p19 is set; else builds the movement map, marks reachable tiles, and traces the path from FUN_CDC64 into p12/p13/p14, first confined to the FUN_CEA78 box and, if that finds none, again over the whole map; returns its length (0 if the destination is blocked).
 * FUN_CEA78: widens the span between (x1, y1) and (x2, y2) into a box: top/bottom extend the y range by a quarter of its size (top clamped to 0..39); left/right extend the x range by a quarter of its size, or by 5 when it spans over 30, wrapping on a 60-wide world.
 * FUN_CEB6B: fills coordinate and value arrays from a computed path, or calls FUN_10C2A and marks its entries with 2.
 * FUN_CEC7F: after FUN_0AD61, builds the g_9CA4 movement map of plane p7: with p6, fills it with 2 and clears tiles whose g_9CB4 bits 0x18 are both set; with p5, copies g_9CAC layer 5; with p2 and p3, sets each tile to 0/1/-1 from layer 1 (0 stays 0, -1 stays -1, else 1) or all to 1 if p4; else copies layer 0 (p1), 2 (p2), 3 (p3), 4 (p4) or 1, merging in the lower bytes of layers 4, 2 and 3 for the flags set after it via FUN_10223.
 * FUN_CF036: marks the selected g_9C90 record with -1 when its index is between 1 and 139.
 * FUN_CF05D: when p1 is set, finds (p2, p3) and a later (p4, p5) among the first 35 entries of the path p7/p8, picks a free g_9C90 record into g_6F76 and, unless a record already holds that start and end, stores them, plane p6, the length and the path steps after the start (p7, p8, p9) there; returns 0 on failure.
 */
#include "MOM.H"
int g_CA8A;
int g_CA8C;
int g_6F76 = -1;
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
    int x, y, pos, left, top, right, bottom;
    int i, n;

    FUN_0AD61();
    p15 = 1;
    p16 = 8;
    g_6F76 = -1;
    if (p19 == 0) {
        p15 = 0;
    } else {
        for (i = 0; i < 140 && ((struct s_9C90 far *)g_9C90)[i].f_00 != -1; i++) {
            if (((struct s_9C90 far *)g_9C90)[i].f_00 == p7 &&
                ((struct s_9C90 far *)g_9C90)[i].f_02 == p8 &&
                ((struct s_9C90 far *)g_9C90)[i].f_04 == p9 &&
                ((struct s_9C90 far *)g_9C90)[i].f_06 == p10 &&
                ((struct s_9C90 far *)g_9C90)[i].f_08 == p11)
                g_6F76 = i;
        }
        if (g_6F76 != -1) {
            FUN_10336(p12, ((struct s_9C90 far *)g_9C90)[g_6F76].f_0C, ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A);
            FUN_10336(p13, ((struct s_9C90 far *)g_9C90)[g_6F76].f_2F, ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A);
            FUN_10336(p14, ((struct s_9C90 far *)g_9C90)[g_6F76].f_52, ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A);
            g_CA8A++;
            return ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A;
        } else {
            g_CA8C++;
        }
    }
retry:
    FUN_CEC7F(p1, p2, p3, p4, p5, p6, p11);
    if (p19 == 0 && p16 == 1) {
        for (y = 0; y < 40; y++)
            for (x = 0; x < 60; x++)
                if (g_9CA4->f_0[y][x] != -1 && (unsigned char)g_9CA4->f_0[y][x] > 2)
                    g_9CA4->f_0[y][x] = 2;
    }
    FUN_723F5(g_9CA4->f_0, p17, p18, p11, p19, p9, p10, p7, p8);
    if (g_9CA4->f_0[p10][p9] == -1) return 0;
    if (p15 == 1) {
        FUN_CEA78(p7, p8, p9, p10, &left, &top, &right, &bottom);
        for (y = 0; y < top; y++)
            for (x = 0; x < 60; x++)
                g_9CA4->f_0[y][x] = -1;
        for (y = bottom + 1; y < 40; y++)
            for (x = 0; x < 60; x++)
                g_9CA4->f_0[y][x] = -1;
        if (left < right) {
            for (y = top; y <= bottom; y++) {
                for (x = 0; x < left; x++)
                    g_9CA4->f_0[y][x] = -1;
                for (x = right + 1; x < 60; x++)
                    g_9CA4->f_0[y][x] = -1;
            }
        } else {
            for (y = top; y <= bottom; y++)
                for (x = right + 1; x < left; x++)
                    g_9CA4->f_0[y][x] = -1;
        }
        FUN_CDC64(p7, p8, g_9CA4);
        n = 0;
        pos = p9 + p10 * 60;
        while (g_9CA4->f_12C0[pos] != pos) {
            ((int far *)g_9CA4[1].f_0)[n] = pos;
            pos = g_9CA4->f_12C0[pos];
            n++;
        }
        for (i = 0; i < n; i++) {
            x = ((int far *)g_9CA4[1].f_0)[n - 1 - i] % 60;
            y = ((int far *)g_9CA4[1].f_0)[n - 1 - i] / 60;
            p12[i] = x;
            p13[i] = y;
            p14[i] = g_9CA4->f_0[y][x];
        }
        if (n == 0) {
            p15 = 0;
            goto retry;
        }
    }
    if (p15 == 0) {
        FUN_CDC64(p7, p8, g_9CA4);
        n = 0;
        pos = p9 + p10 * 60;
        while (g_9CA4->f_12C0[pos] != pos) {
            ((int far *)g_9CA4[1].f_0)[n] = pos;
            pos = g_9CA4->f_12C0[pos];
            n++;
        }
        for (i = 0; i < n; i++) {
            x = ((int far *)g_9CA4[1].f_0)[n - 1 - i] % 60;
            y = ((int far *)g_9CA4[1].f_0)[n - 1 - i] / 60;
            p12[i] = x;
            p13[i] = y;
            p14[i] = g_9CA4->f_0[y][x];
        }
    }
    return n;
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
    int x;
    int y;
    int i;
    unsigned char mask;
    int n;
    char far *src;
    char far *dst;

    FUN_0AD61();
    if (p6 == 1) {
        FUN_102A9(g_9CA4, 0x2760, 2);
        src = (char far *)g_9CB4[p7];
        dst = (char far *)g_9CA4;
        n = 0x960;
        mask = 0x18;
        for (i = 0; i < n; i++) {
            if ((src[i] & mask) == mask)
                dst[i] = 0;
        }
    } else if (p5 == 1) {
        FUN_10336(g_9CA4, g_9CAC[p7][5], 0x960);
    } else if (p2 == 1 && p3 == 1) {
        if (p4 == 0) {
            for (y = 0; y < 40; y++) {
                for (x = 0; x < 60; x++) {
                    if (g_9CAC[p7][1][y][x] == 0)
                        g_9CA4->f_0[y][x] = 0;
                    else if (g_9CAC[p7][1][y][x] != -1)
                        g_9CA4->f_0[y][x] = 1;
                    else
                        g_9CA4->f_0[y][x] = -1;
                }
            }
        } else {
            for (y = 0; y < 40; y++)
                for (x = 0; x < 60; x++)
                    g_9CA4->f_0[y][x] = 1;
        }
    } else if (p1 == 1) {
        FUN_10336(g_9CA4, g_9CAC[p7][0], 0x960);
        if (p4 == 1) FUN_10223(g_9CA4, g_9CAC[p7][4], 0x960);
        if (p2 == 1) FUN_10223(g_9CA4, g_9CAC[p7][2], 0x960);
        if (p3 == 1) FUN_10223(g_9CA4, g_9CAC[p7][3], 0x960);
    } else if (p2 == 1) {
        FUN_10336(g_9CA4, g_9CAC[p7][2], 0x960);
        if (p4 == 1) FUN_10223(g_9CA4, g_9CAC[p7][4], 0x960);
        if (p3 == 1) FUN_10223(g_9CA4, g_9CAC[p7][3], 0x960);
    } else if (p3 == 1) {
        FUN_10336(g_9CA4, g_9CAC[p7][3], 0x960);
        if (p4 == 1) FUN_10223(g_9CA4, g_9CAC[p7][4], 0x960);
    } else if (p4 == 1) {
        FUN_10336(g_9CA4, g_9CAC[p7][4], 0x960);
    } else {
        FUN_10336(g_9CA4, g_9CAC[p7][1], 0x960);
    }
}

void far FUN_CF036(void)
{
    if (g_6EE8[5][2][3] > 0 && g_6EE8[5][2][3] < 140)
        ((struct s_9C90 far *)g_9C90)[g_6EE8[5][2][3]].f_00 = -1;
}

int far FUN_CF05D(int p1, int p2, int p3, int p4, int p5, int p6, signed char * p7, signed char * p8, signed char * p9)
{
    int last, found, i, first;
    if (p1 == 0)
        return 0;
    first = -1;
    last = -1;
    for (i = 0; i < 35 && (first == -1 || last == -1); i++) {
        if (p7[i] == p2 && p8[i] == p3)
            first = i;
        if (p7[i] == p4 && p8[i] == p5)
            last = i;
    }
    if (first == -1 || last == -1 || last <= first)
        return 0;
    for (i = 0; i < 140 && g_6F76 == -1; i++) {
        if (((struct s_9C90 far *)g_9C90)[i].f_00 == -1)
            g_6F76 = i;
    }
    if (g_6F76 == -1)
        return 0;
    found = 0;
    for (i = 0; i < 140 && found == 0; i++) {
        if (((struct s_9C90 far *)g_9C90)[i].f_00 == p2 &&
            ((struct s_9C90 far *)g_9C90)[i].f_02 == p3 &&
            ((struct s_9C90 far *)g_9C90)[i].f_04 == p4 &&
            ((struct s_9C90 far *)g_9C90)[i].f_06 == p5)
            found = 1;
    }
    if (found == 1)
        return 0;
    ((struct s_9C90 far *)g_9C90)[g_6F76].f_00 = p2;
    ((struct s_9C90 far *)g_9C90)[g_6F76].f_02 = p3;
    ((struct s_9C90 far *)g_9C90)[g_6F76].f_04 = p4;
    ((struct s_9C90 far *)g_9C90)[g_6F76].f_06 = p5;
    ((struct s_9C90 far *)g_9C90)[g_6F76].f_08 = p6;
    ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A = last - first;
    FUN_10336(((struct s_9C90 far *)g_9C90)[g_6F76].f_0C, &p7[first + 1], ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A);
    FUN_10336(((struct s_9C90 far *)g_9C90)[g_6F76].f_2F, &p8[first + 1], ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A);
    FUN_10336(((struct s_9C90 far *)g_9C90)[g_6F76].f_52, &p9[first + 1], ((struct s_9C90 far *)g_9C90)[g_6F76].f_0A);
}

