/*
 * FUN_DBC80: finds a path from (x0, y0) to (x1, y1) over the 21-wide g_D148 move-cost map
 *   (0 if the destination is 0xFF): relaxes g_D146 costs/g_D144 links until stable, then
 *   writes the path's x and y to g_D140/g_D13E and its length to g_D142.
 * FUN_DC12F: relaxes g_D146 move costs from (x0, y0) over g_D148 the same way (all 8 directions
 *   at plain cost), then turns g_D144 into a reach map: 1 where cost minus the square's own
 *   cost is below range, else 0.
 */
#include "MOM.H"
int *g_D384;
int g_70C8[8] = {-20, 20, 22, -22, -21, 21, -1, 1};
int g_70D8[8] = {-20, -0x3E8, 22, -0x3E8, -21, 21, -0x3E8, 1};
int g_70E8[8] = {-0x3E8, 20, -0x3E8, -22, -21, 21, -1, -0x3E8};

int far FUN_DBC80(int x0, int y0, int x1, int y1)
{
    int i;
    int changed;
    int old;
    int row;
    int col;
    int cols;
    int nb_cost;
    int rows;
    unsigned char new_cost;
    unsigned char cost;
    register int cell;
    register int nb;
    register int dir;

    g_D142 = 0;
    if (g_D148[y1 * 21 + x1] == 0xFF)
        return 0;
    for (i = 0; i < 462; i++)
        g_D144[i] = i;
    for (i = 0; i < 462; i++)
        g_D146[i] = 0xFF;
    g_D146[x0 + y0 * 21] = 0;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        cols = 19;
        rows = 20;
        cell = 0;
        for (row = 0; row < rows; row++) {
            cost = g_D148[cell];
            if (cost != 0xFF) {
                old = g_D144[cell];
                for (dir = 0; dir < 4; dir++) {
                    nb = cell + g_70D8[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = g_D146[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost + 1;
                            if (g_D146[cell] > new_cost) {
                                g_D144[cell] = nb;
                                g_D146[cell] = new_cost;
                                if (g_D144[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
                for (dir = 4; dir < 8; dir++) {
                    nb = cell + g_70D8[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = g_D146[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (g_D146[cell] > new_cost) {
                                g_D144[cell] = nb;
                                g_D146[cell] = new_cost;
                                if (g_D144[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
            for (col = 0; col < cols; col++) {
                cost = g_D148[cell];
                if (cost != 0xFF) {
                    old = g_D144[cell];
                    for (dir = 0; dir < 4; dir++) {
                        nb = cell + g_70C8[dir];
                        if (nb >= 0 && nb < 462) {
                            nb_cost = g_D146[nb];
                            if (nb_cost != 0xFF) {
                                new_cost = nb_cost + cost + 1;
                                if (g_D146[cell] > new_cost) {
                                    g_D144[cell] = nb;
                                    g_D146[cell] = new_cost;
                                    if (g_D144[cell] != old)
                                        changed = 1;
                                }
                            }
                        }
                    }
                    for (dir = 4; dir < 8; dir++) {
                        nb = cell + g_70C8[dir];
                        if (nb >= 0 && nb < 462) {
                            nb_cost = g_D146[nb];
                            if (nb_cost != 0xFF) {
                                new_cost = nb_cost + cost;
                                if (g_D146[cell] > new_cost) {
                                    g_D144[cell] = nb;
                                    g_D146[cell] = new_cost;
                                    if (g_D144[cell] != old)
                                        changed = 1;
                                }
                            }
                        }
                    }
                }
                cell++;
            }
            cost = g_D148[cell];
            if (cost != 0xFF) {
                old = g_D144[cell];
                for (dir = 0; dir < 4; dir++) {
                    nb = cell + g_70E8[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = g_D146[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost + 1;
                            if (g_D146[cell] > new_cost) {
                                g_D144[cell] = nb;
                                g_D146[cell] = new_cost;
                                if (g_D144[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
                for (dir = 4; dir < 8; dir++) {
                    nb = cell + g_70E8[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = g_D146[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (g_D146[cell] > new_cost) {
                                g_D144[cell] = nb;
                                g_D146[cell] = new_cost;
                                if (g_D144[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
        }
    }
    g_D384 = (int *)g_D148;
    g_D142 = 0;
    cell = x1 + y1 * 21;
    while (g_D144[cell] != cell) {
        g_D384[g_D142] = cell;
        cell = g_D144[cell];
        g_D142++;
    }
    for (i = 0; i < g_D142; i++) {
        g_D140[i] = g_D384[g_D142 - 1 - i] % 21;
        g_D13E[i] = g_D384[g_D142 - 1 - i] / 21;
    }
}

void far FUN_DC12F(int x0, int y0, int range)
{
    int x;
    int y;
    int i;
    int changed;
    int old;
    int row;
    int col;
    int cols;
    int nb_cost;
    int rows;
    int left;
    unsigned char new_cost;
    unsigned char cost;
    register int cell;
    register int nb;
    register int dir;

    g_D142 = 0;
    for (i = 0; i < 462; i++)
        g_D144[i] = i;
    for (i = 0; i < 462; i++)
        g_D146[i] = 0xFF;
    g_D146[x0 + y0 * 21] = 0;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        cols = 19;
        rows = 20;
        cell = 0;
        for (row = 0; row < rows; row++) {
            cost = g_D148[cell];
            if (cost != 0xFF) {
                old = g_D144[cell];
                for (dir = 0; dir < 8; dir++) {
                    nb = cell + g_70D8[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = g_D146[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (g_D146[cell] > new_cost) {
                                g_D144[cell] = nb;
                                g_D146[cell] = new_cost;
                                if (g_D144[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
            for (col = 0; col < cols; col++) {
                cost = g_D148[cell];
                if (cost != 0xFF) {
                    old = g_D144[cell];
                    for (dir = 0; dir < 8; dir++) {
                        nb = cell + g_70C8[dir];
                        if (nb >= 0 && nb < 462) {
                            nb_cost = g_D146[nb];
                            if (nb_cost != 0xFF) {
                                new_cost = nb_cost + cost;
                                if (g_D146[cell] > new_cost) {
                                    g_D144[cell] = nb;
                                    g_D146[cell] = new_cost;
                                    if (g_D144[cell] != old)
                                        changed = 1;
                                }
                            }
                        }
                    }
                }
                cell++;
            }
            cost = g_D148[cell];
            if (cost != 0xFF) {
                old = g_D144[cell];
                for (dir = 0; dir < 8; dir++) {
                    nb = cell + g_70E8[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = g_D146[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (g_D146[cell] > new_cost) {
                                g_D144[cell] = nb;
                                g_D146[cell] = new_cost;
                                if (g_D144[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
        }
    }
    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            cell = y * 21 + x;
            g_D144[cell] = 0;
            if (g_D146[cell] != 0xFF) {
                cost = g_D148[cell];
                left = g_D146[cell] - cost;
                if (range > left)
                    g_D144[cell] = 1;
            }
        }
    }
}
