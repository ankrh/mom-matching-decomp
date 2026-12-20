/*
 * FUN_D4040: finds the cheapest path from (x1, y1) to (x2, y2) on a w x h grid of step costs
 *   (0xFF impassable) by relaxing every cell against its neighbours until nothing changes, writes
 *   the path's cells to outx/outy from the start, and returns its length (0 if unreachable).
 * FUN_D4A96: paths from (x1, y1) to (x2, y2) on the 60 x 40 map through a 15 x 15 window around the start (wrapping east-west, rows off the poles 0xFF) with FUN_D4040, and returns the path's length.
 */
#include "MOM.H"
/* relaxes cell against its cnt neighbours at the offsets dirs, then moves to the next cell */
#define RELAX(dirs, cnt) \
    cc = cost[cell]; \
    if (cc != 0xFF) { \
        prev = g_CDD8[cell]; \
        for (k = 0; k < cnt; k++) { \
            cand = cell + dirs[k]; \
            nc = g_CCF6[cand]; \
            if (nc != 0xFF) { \
                sum = nc + cc; \
                if (g_CCF6[cell] > sum) { \
                    g_CDD8[cell] = cand; \
                    g_CCF6[cell] = sum; \
                    if (g_CDD8[cell] != prev) changed = 1; \
                } \
            } \
        } \
    } \
    cell++;

int far FUN_D4040(int x1, int y1, int x2, int y2, int w, int h,
                  unsigned char *cost, char *outx, char *outy)
{
    int i;
    int changed;
    int cand;
    int prev;
    int row;
    int col;
    int wm2;
    int nc;
    int hm2;
    int cc;
    int total;
    unsigned char sum;
    int n;
    int all[8];
    int lft[8];
    int rgt[8];
    int tl[8];
    int tr[8];
    int bl[8];
    int br[8];
    int top[8];
    int bot[8];
    register int cell;
    int k;

    all[0] = -w - 1;
    all[1] = -w;
    all[2] = -w + 1;
    all[3] = -1;
    all[4] = 1;
    all[5] = w - 1;
    all[6] = w;
    all[7] = w + 1;
    lft[0] = -w;
    lft[1] = -w + 1;
    lft[2] = 1;
    lft[3] = w;
    lft[4] = w + 1;
    rgt[0] = -w - 1;
    rgt[1] = -w;
    rgt[2] = -1;
    rgt[3] = w;
    rgt[4] = w - 1;
    tl[0] = 1;
    tl[1] = w;
    tl[2] = w + 1;
    tr[0] = -1;
    tr[1] = w;
    tr[2] = w - 1;
    bl[0] = 1;
    bl[1] = -w;
    bl[2] = -w + 1;
    br[0] = -1;
    br[1] = -w;
    br[2] = -w - 1;
    top[0] = -1;
    top[1] = 1;
    top[2] = w;
    top[3] = w - 1;
    top[4] = w + 1;
    bot[0] = -1;
    bot[1] = 1;
    bot[2] = -w;
    bot[3] = -w - 1;
    bot[4] = -w + 1;
    n = 0;
    if (cost[y2 * w + x2] == 0xFF) return 0;
    if (cost[y1 * w + x1] == 0xFF) return 0;
    total = w * h;
    for (i = 0; i < total; i++) g_CDD8[i] = i;
    for (i = 0; i < total; i++) g_CCF6[i] = 0xFF;
    g_CCF6[x1 + y1 * w] = 0;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        wm2 = w - 2;
        hm2 = h - 2;
        cell = 0;
        RELAX(tl, 3)
        for (col = 0; col < wm2; col++) {
            RELAX(top, 5)
        }
        RELAX(tr, 3)
        for (row = 0; row < hm2; row++) {
            RELAX(lft, 5)
            for (col = 0; col < wm2; col++) {
                RELAX(all, 8)
            }
            RELAX(rgt, 5)
        }
        RELAX(bl, 3)
        for (col = 0; col < wm2; col++) {
            RELAX(bot, 5)
        }
        RELAX(br, 3)
    }
    n = 0;
    cell = x2 + y2 * w;
    while (g_CDD8[cell] != cell) {
        g_CC2E[n] = cell;
        cell = g_CDD8[cell];
        n++;
    }
    if (x1 + y1 * w != cell) return 0;
    for (i = 0; i < n; i++) {
        outx[i] = g_CC2E[n - 1 - i] % w;
        outy[i] = g_CC2E[n - 1 - i] / w;
    }
    return n;
}

void far FUN_D4766(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_D4A96(int x1, int y1, int x2, int y2, char *outx, char *outy,
                  unsigned char far *map)
{
    int size;
    int cx;
    int cy;
    int ox;
    int oy;
    int len;
    int i;
    int lx1;
    int lx2;
    int ly1;
    int ly2;
    unsigned char grid[225];
    register int col;
    register int row;

    cx = x1 / 5;
    cy = y1 / 5;
    ox = (cx - 1) * 5;
    oy = (cy - 1) * 5;
    lx1 = x1 - ox;
    ly1 = y1 - oy;
    lx2 = x2 - ox;
    ly2 = y2 - oy;
    if (lx1 > 15) lx1 = x1 - 60 - ox;
    if (lx2 > 15) lx2 = x2 - 60 - ox;
    if (lx1 < 0) lx1 = x1 + 60 - ox;
    if (lx2 < 0) lx2 = x2 + 60 - ox;
    size = 15;
    for (row = 0; row < size; row++) {
        for (col = 0; col < size; col++) {
            grid[row * 15 + col] = *(map + (row + oy) * 60 + col + ox);
        }
    }
    if (cx == 0) {
        for (row = 0; row < size; row++) {
            for (col = 0; col < 5; col++) {
                grid[row * 15 + col] = *(map + (row + oy) * 60 + col + 55);
            }
        }
    }
    if (cx == 11) {
        for (row = 0; row < size; row++) {
            for (col = 0; col < 5; col++) {
                grid[row * 15 + col + 10] = *(map + (row + oy) * 60 + col);
            }
        }
    }
    if (cy == 0) {
        for (row = 0; row < 5; row++) {
            for (col = 0; col < size; col++) {
                grid[row * 15 + col] = 0xFF;
            }
        }
    }
    if (cy == 7) {
        for (row = 0; row < 5; row++) {
            for (col = 0; col < size; col++) {
                grid[(row + 10) * 15 + col] = 0xFF;
            }
        }
    }
    len = FUN_D4040(lx1, ly1, lx2, ly2, size, size, grid, outx, outy);
    for (i = 0; i < len; i++) {
        outx[i] += ox;
        if (outx[i] < 0) outx[i] += 60;
        if (outx[i] >= 60) outx[i] -= 60;
        outy[i] += oy;
        if (outy[i] < 0) outy[i] += 40;
        if (outy[i] >= 40) outy[i] -= 40;
    }
    return len;
}

void far FUN_D4D44(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_D538F(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

