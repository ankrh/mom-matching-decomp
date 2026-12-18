/*
 * FUN_DA0AE: clears the 22x21 byte grid g_9274->f_56A, walks random paths out from the centre
 *            for the flagged sides, sets connection bits from each marked cell's neighbours and
 *            randomly clears bit 0.
 * FUN_DA7F3: if p[4] is set, walks a random path from the bottom edge of the 22x21 byte grid
 *            g_9274->f_39C towards its right edge, marking each cell it visits with 3.
 * FUN_DA9E1: over 10 passes, sets each empty cell of g_9274->f_39C to 2 when both its horizontal
 *            or both its vertical neighbours are 2.
 * FUN_DAAB6: over 8 passes, clears each cell of g_9274->f_39C that is 1 and has a neighbour of 2
 *            or a set f_56A cell; if a is set, also clears the 1s in rows 10-13, columns 5-8.
 */
#include "MOM.H"

void far FUN_DA0AE(int a, int *p)
{
    int x0;
    int y0;
    int dir;
    int nx;
    int ny;
    int cnt;
    int n0;
    int n1;
    int n2;
    int prev;
    int n3;
    int n4;
    int n5;
    int n6;
    int n7;
    int n8;
    register int x;
    register int y;

    for (y = 0; y < 22; y++)
        for (x = 0; x < 21; x++)
            g_9274->f_56A[y][x] = 0;

    if (p[4] == 1) {
        x0 = 10;
        y0 = 10;
        if (p[5] == 1 || p[2] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 7;
                y = 12;
            }
            g_9274->f_56A[y][x] = 1;
            prev = 3;
            dir = 3;
            cnt = 0;
            while (x < 20) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                east:
                    if (FUN_0FFA8(4) != 1)
                        dir = 3;
                    else
                        dir = FUN_0FFA8(4) - 1;
                    if (dir == 1)
                        goto east;
                    cnt = 1;
                }
                prev = dir;
                nx = x + g_70A2[dir];
                ny = y + g_70AC[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && dir != 1 && ny < 22) {
                    x = nx;
                    y = ny;
                    g_9274->f_56A[y][x] = 1;
                }
            }
        }
        if (p[1] == 1 || p[0] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 7;
                y = 11;
            }
            g_9274->f_56A[y][x] = 1;
            prev = 2;
            cnt = 0;
            dir = 2;
            while (y > 0) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                north:
                    if (FUN_0FFA8(3) != 1)
                        dir = 2;
                    else
                        dir = FUN_0FFA8(4) - 1;
                    if (dir == 0)
                        goto north;
                    if (dir != prev)
                        cnt = 1;
                }
                prev = dir;
                nx = x + g_70A2[dir];
                ny = y + g_70AC[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && ny < 22) {
                    x = nx;
                    y = ny;
                    g_9274->f_56A[y][x] = 1;
                }
            }
        }
        if (p[3] == 1 || p[6] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 6;
                y = 12;
            }
            g_9274->f_56A[y][x] = 1;
            prev = 1;
            dir = 0;
            cnt = 0;
            while (x > 0) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                west:
                    if (FUN_0FFA8(4) != 1)
                        dir = 1;
                    else
                        dir = FUN_0FFA8(4) - 1;
                    if (dir == 3)
                        goto west;
                    cnt = 1;
                }
                prev = dir;
                nx = x + g_70A2[dir];
                ny = y + g_70AC[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && ny < 22) {
                    x = nx;
                    y = ny;
                    g_9274->f_56A[y][x] = 1;
                }
            }
        }
        if (p[7] == 1 || p[8] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 7;
                y = 12;
            }
            g_9274->f_56A[y][x] = 1;
            prev = 0;
            dir = 0;
            cnt = 0;
            while (y < 21) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                south:
                    if (FUN_0FFA8(4) != 1)
                        dir = 0;
                    else
                        dir = FUN_0FFA8(4) - 1;
                    if (dir == 2)
                        goto south;
                    cnt = 1;
                }
                prev = dir;
                nx = x + g_70A2[dir];
                ny = y + g_70AC[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && ny < 22) {
                    x = nx;
                    y = ny;
                    g_9274->f_56A[y][x] = 1;
                }
            }
        }
    }

    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            if (g_9274->f_56A[y][x] != 0) {
                n0 = g_9274->f_56A[y - 1][x - 1];
                n1 = g_9274->f_56A[y - 1][x];
                n2 = g_9274->f_56A[y - 1][x + 1];
                n3 = g_9274->f_56A[y][x - 1];
                n4 = g_9274->f_56A[y][x];
                n5 = g_9274->f_56A[y][x + 1];
                n6 = g_9274->f_56A[y + 1][x - 1];
                n7 = g_9274->f_56A[y + 1][x];
                n8 = g_9274->f_56A[y + 1][x + 1];
                if (y == 0) {
                    n0 = 1;
                    n1 = 1;
                    n2 = 1;
                }
                if (y == 21) {
                    n6 = 1;
                    n7 = 1;
                    n8 = 1;
                }
                if (x == 0) {
                    n0 = 1;
                    n3 = 1;
                    n6 = 1;
                }
                if (x == 20) {
                    n2 = 1;
                    n5 = 1;
                    n8 = 1;
                }
                if (n3 != 0 && n5 != 0)
                    g_9274->f_56A[y][x] = g_9274->f_56A[y][x] + 2;
                if (n1 != 0 && n7 != 0)
                    g_9274->f_56A[y][x] = g_9274->f_56A[y][x] + 4;
                if (n1 != 0 && n3 != 0)
                    g_9274->f_56A[y][x] = g_9274->f_56A[y][x] + 8;
                if (n5 != 0 && n1 != 0)
                    g_9274->f_56A[y][x] = g_9274->f_56A[y][x] + 16;
                if (n7 != 0 && n5 != 0)
                    g_9274->f_56A[y][x] = g_9274->f_56A[y][x] + 32;
                if (n3 != 0 && n7 != 0)
                    g_9274->f_56A[y][x] = g_9274->f_56A[y][x] + 64;
            }
        }
    }

    for (y = 0; y < 22; y++)
        for (x = 0; x < 21; x++)
            if (g_9274->f_56A[y][x] != 0 && FUN_0FFA8(2) == 1)
                g_9274->f_56A[y][x] = g_9274->f_56A[y][x] & 0xFE;
}

void far FUN_DA7F3(int *p)
{
    int x;
    int y;
    int nx;
    int ny;
    int alt;
    int ok;
    int dir;

    alt = 0;
    if (p[4] != 1)
        return;
    if (p[5] == 1 || p[2] == 1 || p[3] == 1 || p[6] == 1) {
        x = 7;
        y = 20;
        while (x < 20 && y > 0) {
            if (FUN_0FFA8(2) != 1) {
                if (alt == 0)
                    dir = 3;
                else
                    dir = 2;
            } else
                dir = FUN_0FFA8(4) - 1;
            alt = 1 - alt;
            nx = x + g_70A2[dir];
            ny = y + g_70AC[dir];
            ok = 1;
            if (dir == 1)
                ok = 0;
            if (dir == 0)
                ok = 0;
            if (nx >= 0 && nx < 21 && ny >= 0 && ok == 1 && ny < 22) {
                x = nx;
                y = ny;
                g_9274->f_39C[y][x] = 3;
            }
        }
    } else if (p[0] == 1 || p[1] == 1 || p[7] == 1 || p[8] == 1) {
        x = FUN_0FFA8(8) + 4;
        y = 20;
        while (x < 20 && y < 21) {
            if (FUN_0FFA8(2) != 1) {
                if (alt == 0)
                    dir = 3;
                else
                    dir = 0;
            } else
                dir = FUN_0FFA8(4) - 1;
            alt = 1 - alt;
            nx = x + g_70A2[dir];
            ny = y + g_70AC[dir];
            ok = 1;
            if (dir == 1)
                ok = 0;
            if (dir == 2)
                ok = 0;
            if (nx >= 0 && nx < 21 && ny >= 0 && ok == 1 && ny < 22) {
                x = nx;
                y = ny;
                g_9274->f_39C[y][x] = 3;
            }
        }
    }
}

void far FUN_DA9E1(void)
{
    register int pass;
    register int x;
    register int y;

    for (pass = 0; pass < 10; pass++) {
        for (y = 0; y < 22; y++) {
            for (x = 0; x < 21; x++) {
                if (g_9274->f_39C[y][x] != 0)
                    continue;
                if (g_9274->f_39C[y][x + 1] == 2 && g_9274->f_39C[y][x - 1] == 2)
                    g_9274->f_39C[y][x] = 2;
                if (g_9274->f_39C[y - 1][x] == 2 && g_9274->f_39C[y + 1][x] == 2)
                    g_9274->f_39C[y][x] = 2;
            }
        }
    }
}

void far FUN_DAAB6(int a)
{
    register int pass;
    register int x;
    register int y;

    for (pass = 0; pass < 8; pass++) {
        for (y = 0; y < 22; y++) {
            for (x = 0; x < 21; x++) {
                if (g_9274->f_39C[y][x] != 1)
                    continue;
                if (g_9274->f_39C[y - 1][x - 1] == 2 || g_9274->f_39C[y - 1][x] == 2 ||
                    g_9274->f_39C[y - 1][x + 1] == 2 || g_9274->f_39C[y][x - 1] == 2 ||
                    g_9274->f_39C[y][x + 1] == 2 || g_9274->f_39C[y + 1][x - 1] == 2 ||
                    g_9274->f_39C[y + 1][x] == 2 || g_9274->f_39C[y + 1][x + 1] == 2)
                    g_9274->f_39C[y][x] = 0;
                if (g_9274->f_56A[y][x] != 0)
                    g_9274->f_39C[y][x] = 0;
            }
        }
    }
    if (a != 0) {
        for (y = 10; y <= 13; y++)
            for (x = 5; x <= 8; x++)
                if (g_9274->f_39C[y][x] == 1)
                    g_9274->f_39C[y][x] = 0;
    }
}
