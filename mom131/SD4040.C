/*
 * FUN_D4040: finds the cheapest path from (x1, y1) to (x2, y2) on a w x h grid of step costs
 *   (0xFF impassable) by relaxing every cell against its neighbours until nothing changes, writes
 *   the path's cells to outx/outy from the start, and returns its length (0 if unreachable).
 * FUN_D4766: paths from (x1, y1) to (x2, y2) on the 60 x 40 map, directly with FUN_D4A96 inside one 5 x 5 block, else block by block along a 12 x 8 block route (Get_Wrapped_Line_Path if mode is 1, else FUN_D4D44 on grid), writing each step's cost from map to costs until moves + 6 run out, and returns the steps written (0 if unreachable).
 * FUN_D4A96: paths from (x1, y1) to (x2, y2) on the 60 x 40 map through a 15 x 15 window around the start (wrapping east-west, rows off the poles 0xFF) with FUN_D4040, and returns the path's length.
 * FUN_D4D44: paths from (x1, y1) to (x2, y2) on a 12 x 8 grid whose cells' bits 1/4/8/2 open the moves north/south/west/east (west and east wrapping within the row), opening the goal's moves from its bits 0x10-0x80 for the search, writes the path to outx/outy from the start and returns its length (1 if already there, 0 if unreachable).
 * FUN_D538F: lists in xs/ys the passable map cells (not 0xFF) on the edge of 5 x 5 block (bx, by) facing the next block (nx, ny) (west/east by nx, west across the wrap from block 0 to 11, else south or north), in the order edge_square_order gives, and returns how many.
 */
#include "MOM.H"
int reverse_path_cells[100]; /* the path's cells from the goal back toward the start */
unsigned char path_cell_costs[226]; /* per cell: cheapest cost from the start, 0xFF unreached */
int path_prev_cells[225]; /* per cell: the cell it is reached from, itself if none */
int edge_square_order[5] = {2, 1, 3, 0, 4}; /* squares along a 5-square block edge, middle first */
/* relaxes cell against its cnt neighbours at the offsets dirs, then moves to the next cell */
#define RELAX(dirs, cnt) \
    cc = cost[cell]; \
    if (cc != 0xFF) { \
        prev = path_prev_cells[cell]; \
        for (k = 0; k < cnt; k++) { \
            cand = cell + dirs[k]; \
            nc = path_cell_costs[cand]; \
            if (nc != 0xFF) { \
                sum = nc + cc; \
                if (path_cell_costs[cell] > sum) { \
                    path_prev_cells[cell] = cand; \
                    path_cell_costs[cell] = sum; \
                    if (path_prev_cells[cell] != prev) changed = 1; \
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
    for (i = 0; i < total; i++) path_prev_cells[i] = i;
    for (i = 0; i < total; i++) path_cell_costs[i] = 0xFF;
    path_cell_costs[x1 + y1 * w] = 0;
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
    while (path_prev_cells[cell] != cell) {
        reverse_path_cells[n] = cell;
        cell = path_prev_cells[cell];
        n++;
    }
    if (x1 + y1 * w != cell) return 0;
    for (i = 0; i < n; i++) {
        outx[i] = reverse_path_cells[n - 1 - i] % w;
        outy[i] = reverse_path_cells[n - 1 - i] / w;
    }
    return n;
}

int far FUN_D4766(int x1, int y1, int x2, int y2, unsigned char far *map,
                  unsigned char far *grid, char *outx, char *outy, char *costs,
                  int moves, int mode)
{
    int len;
    int cx1;
    int cy1;
    int cx2;
    int cy2;
    int curx;
    int cury;
    int pos;
    int n;
    int i;
    int xs[5];
    int ys[5];
    int cnt;
    unsigned char px[36];
    unsigned char py[36];
    register int j;

    moves += 6;
    if (*(map + y2 * 60 + x2) == 0xFF) return 0;
    cx1 = x1 / 5;
    cy1 = y1 / 5;
    cx2 = x2 / 5;
    cy2 = y2 / 5;
    if (cx1 == cx2 && cy1 == cy2) {
        n = FUN_D4A96(x1, y1, x2, y2, outx, outy, map);
        if (n != 0) {
            for (j = 0; j < n; j++) {
                costs[j] = *(map + outy[j] * 60 + outx[j]);
                moves -= costs[j];
            }
            return n;
        }
    }
    if (mode == 1)
        len = Get_Wrapped_Line_Path(cx1, cy1, cx2, cy2, px, py, 12);
    else
        len = FUN_D4D44(cx1, cy1, cx2, cy2, px, py, grid);
    if (len == 0) return 0;
    curx = x1;
    cury = y1;
    pos = 0;
    for (i = 0; moves > 0 && i <= len && (curx != x2 || cury != y2); i++) {
        if (len - 2 <= i) {
            xs[0] = x2;
            ys[0] = y2;
            cnt = 1;
        } else {
            cnt = FUN_D538F(px[i + 1], py[i + 1], px[i + 2], py[i + 2], xs, ys, map);
        }
        if (cnt == 0) return 0;
        n = 0;
        for (j = 0; j < cnt && n == 0; j++)
            n = FUN_D4A96(curx, cury, xs[j], ys[j], outx + pos, outy + pos, map);
        if (n == 0) return 0;
        for (j = 0; j < n; j++) {
            costs[pos + j] = *(map + outy[pos + j] * 60 + outx[pos + j]);
            moves -= costs[pos + j];
        }
        if (len - 2 <= i) {
            curx = outx[pos + n - 1];
            cury = outy[pos + n - 1];
            pos += n;
        } else {
            curx = outx[pos];
            cury = outy[pos];
            pos++;
            for (j = 0; j < n && (px[i + 1] != curx / 5 || py[i + 1] != cury / 5); j++) {
                curx = outx[pos];
                cury = outy[pos];
                pos++;
            }
        }
    }
    return pos;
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

/* moves to the neighbour at cell + off if the flag bit is set and it is cheaper */
#define STEP(bit, off) \
    if (flags & bit) { \
        cand = cell + off; \
        nc = costp[cand] + 1; \
        if (costp[cell] > nc) { \
            prev = prevp[cell]; \
            prevp[cell] = cand; \
            costp[cell] = nc; \
            if (prevp[cell] != prev) changed = 1; \
        } \
    }
#define LOAD \
    flags = map[cell];

int far FUN_D4D44(int x1, int y1, int x2, int y2, char *outx, char *outy,
                  unsigned char far *map)
{
    int n;
    int nc;
    int dst;
    int cand;
    int b1;
    int b4;
    int b2;
    int b8;
    int flags;
    int i;
    int col;
    int wm2;
    int rows;
    int row;
    int changed;
    int prev;
    int f;
    int *path;
    register int *prevp;
    register unsigned char *costp;
    register int cell;

    n = 0;
    prevp = path_prev_cells;
    costp = path_cell_costs;
    path = reverse_path_cells;
    if (x1 == x2 && y1 == y2) {
        *outx = x1;
        *outy = y1;
        return 1;
    }
    for (i = 0; i < 96; i++) prevp[i] = i;
    for (i = 0; i < 96; i++) costp[i] = 0xFF;
    costp[x1 + y1 * 12] = 0;
    dst = y2 * 12 + x2;
    f = map[dst];
    b1 = f & 1;
    b4 = f & 4;
    b2 = f & 2;
    b8 = f & 8;
    if (f & 0x10) f = f | 1;
    if (f & 0x40) f = f | 4;
    if (f & 0x80) f = f | 8;
    if (f & 0x20) f = f | 2;
    map[dst] = f;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        wm2 = 10;
        rows = 8;
        cell = 0;
        for (row = 0; row < rows; row++) {
            LOAD
            STEP(1, -12)
            STEP(4, 12)
            STEP(8, 11)
            STEP(2, 1)
            cell++;
            for (col = 0; col < wm2; col++) {
                LOAD
                STEP(1, -12)
                STEP(4, 12)
                STEP(8, -1)
                STEP(2, 1)
                cell++;
            }
            LOAD
            STEP(1, -12)
            STEP(4, 12)
            STEP(8, -1)
            STEP(2, -11)
            cell++;
        }
    }
    map[dst] = (map[dst] & 0xFE) + b1;
    map[dst] = (map[dst] & 0xFB) + b4;
    map[dst] = (map[dst] & 0xFD) + b2;
    map[dst] = (map[dst] & 0xF7) + b8;
    n = 0;
    cell = x2 + y2 * 12;
    while (prevp[cell] != cell) {
        path[n] = cell;
        cell = prevp[cell];
        n++;
    }
    if (n == 0) return 0;
    *outx = x1;
    *outy = y1;
    for (i = 0; i < n; i++) {
        outx[i + 1] = path[n - 1 - i] % 12;
        if (outx[i + 1] < 0) outx[i + 1] += 12;
        outy[i + 1] = path[n - 1 - i] / 12;
    }
    return n + 1;
}

int far FUN_D538F(int bx, int by, int nx, int ny, int *xs, int *ys,
                  unsigned char far *map)
{
    int x;
    int y;
    int n;
    int j;
    int i;

    x = bx * 5;
    y = by * 5;
    n = 0;
    if (ny == by) {
        if (nx < bx || (bx == 0 && nx == 11)) {
            for (i = 0; i < 5; i++) {
                if (*(map + (edge_square_order[i] + y) * 60 + x) != 0xFF) {
                    xs[n] = x;
                    ys[n] = y + edge_square_order[i];
                    n++;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (*(map + (edge_square_order[i] + y) * 60 + x + 4) != 0xFF) {
                    xs[n] = x + 4;
                    ys[n] = edge_square_order[i] + y;
                    n++;
                }
            }
        }
    } else if (ny > by) {
        for (j = 0; j < 5; j++) {
            if (*(map + (y + 4) * 60 + edge_square_order[j] + x) != 0xFF) {
                xs[n] = edge_square_order[j] + x;
                ys[n] = y + 4;
                n++;
            }
        }
    } else {
        for (j = 0; j < 5; j++) {
            if (*(map + y * 60 + edge_square_order[j] + x) != 0xFF) {
                xs[n] = edge_square_order[j] + x;
                ys[n] = y;
                n++;
            }
        }
    }
    return n;
}

