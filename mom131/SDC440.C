/*
   FUN_DC440: weighs player p's candidate unit types (g_9ECA[p].f_34) by adjusted cost and
   type and picks one by weighted chance into g_9EF8[p].f_234; with none, clears it and returns 0.
   FUN_DDCC8: lists in g_911C the unit types player p has with f_236 == 2, skipping a fixed set of
   f_13 kinds, and marks each listed kind in g_9120 (count in g_911E).
   FUN_DFC46: returns 1 if any of the first g_BD9C players has g_9ECA[i].f_483 set, else 0.
   FUN_DFC6F: returns 1 if any of the first g_BD9C players has g_9ECA[i].f_491 or f_48A set, else 0.
   FUN_DFCAA: returns 1 if any of the first g_BD9C players has g_9ECA[i].f_492 or f_48A set, else 0.
   FUN_DFCE5: returns 1 if any of the first g_BD9C players has g_9ECA[i].f_483 set, else 0 (same as FUN_DFC46).
 */
#include "MOM.H"

int far FUN_DC440(int p)
{
    int *units;
    int *q;
    int sel;
    int base;
    int n;
    int t;
    int j;
    int v10;
    int v12;
    int v14;
    int type;
    long total;
    long best;
    unsigned cost[8];
    long w[8];
    int have[92];
    int i;

    units = g_9ECA[p].f_34;
    q = g_9ECA[p].f_5A;
    n = 0;
    for (i = 0; i < 8; i++)
        if (units[i] != 0)
            n++;
    if (n == 0) {
        g_9EF8[p].f_234 = 0;
        g_9ECA[p].f_2A = 0;
        g_9ECA[p].f_2B = 50;
        g_9ECA[p].f_2C = 50;
        return 0;
    }
    g_9EF8[p].f_234 = 1;
    g_9EF8[p].f_480 = 0;
    FUN_CB353(p);
    FUN_971E3(&v12, &v10, &v14, p);
    for (i = 0; i < n; i++) {
        if (units[i] == 0xD5)
            cost[i] = g_9ECA[p].f_22;
        else
            cost[i] = g_912C[units[i]].f_1C;
        t = FUN_972A8(p, g_912C[units[i]].f_17);
        cost[i] = cost[i] * 100L / (t + 100L);
    }
    for (i = 0; i <= 90; i++)
        have[i] = 0;
    for (i = 0; i < 6; i++)
        for (j = 0; j < 40; j++)
            if (g_9EF8[p].f_236[i][j] == 2)
                have[g_912C[i * 40 + j + 1].f_13] = 1;
    best = 0;
    for (i = 0; i < n; i++) {
        type = g_912C[units[i]].f_13;
        w[i] = cost[i];
        base = w[i];
        if (have[type] == 1) {
            w[i] <<= 2;
        } else {
            if (have[type] == 0 && (type == 0x10 || type == 0x23 || type == 0x3B || type == 0x51))
                w[i] /= 10;
            if (have[type] == 0
                && (type == 0x05 || type == 0x18 || type == 0x2F || type == 0x46
                    || type == 0x11 || type == 0x24 || type == 0x3C || type == 0x52
                    || type == 0x0C || type == 0x1F || type == 0x37 || type == 0x4D
                    || type == 0x10 || type == 0x23 || type == 0x3B || type == 0x51))
                w[i] /= 5;
        }
        if (g_9ECA[p].f_1A == 1 && (type == 0x10 || type == 0x23 || type == 0x3B || type == 0x51))
            w[i] /= 2;
        if (have[type] == 0 && type == 0x10)
            w[i] /= 10;
        if (have[type] == 0 && type == 0x23)
            w[i] /= 7;
        if (have[type] == 0 && type == 0x3B)
            w[i] /= 5;
        if (have[type] == 0 && type == 0x51)
            w[i] /= 3;
        if (((g_A38E == 4 || g_A38E == 2) && units[i] == 0x9B) || units[i] == 0x48)
            w[i] /= 2;
        if (units[i] == 0xCC)
            w[i] /= 2;
        if (units[i] == 0xD2)
            w[i] /= 2;
        if (units[i] == 0x34)
            w[i] /= 5;
        if (units[i] == 0x3D)
            w[i] /= 5;
        if (units[i] == 0xD0)
            w[i] /= 5;
        if (units[i] == 0xCB)
            w[i] <<= 1;
        if (have[g_912C[units[i]].f_13] == 1)
            w[i] *= 3;
        if (cost[i] / 20 > v10)
            w[i] *= 2;
        if (cost[i] / 50 > v10)
            w[i] *= 5;
        if (w[i] < 1 && base > 0)
            w[i] = 1;
        if (g_912C[units[i]].f_13 == 0)
            w[i] = 0;
        if (w[i] > best)
            best = w[i];
    }
    total = 0;
    for (i = 0; i < n; i++) {
        if (w[i] != 0) {
            w[i] = 52 - w[i] * 50 / best;
            if (w[i] < 0)
                w[i] = 1;
        }
        total += w[i];
    }
    sel = FUN_0702B(w, n);
    g_9EF8[p].f_234 = units[sel];
}

void far FUN_DDCC8(int p)
{
    int k;
    int idx;
    int i;
    int j;
    int type;

    g_911E = 0;
    for (k = 0; k <= 90; k++)
        g_9120[k] = 0;
    for (i = 0; i < 6; i++)
        for (j = 0; j < 40; j++) {
            if (g_9EF8[p].f_236[i][j] == 2) {
                idx = i * 40 + j + 1;
                type = g_912C[idx].f_13;
                if (type != 0x05 && type != 0x18 && type != 0x2F && type != 0x46
                    && type != 0x0C && type != 0x1F && type != 0x37 && type != 0x4D
                    && type != 0x10 && type != 0x23 && type != 0x3B && type != 0x51
                    && type != 0x11 && type != 0x24 && type != 0x3C && type != 0x52
                    && type != 0x01 && type != 0x14 && type != 0x2B && type != 0x13
                    && type != 0x00) {
                    g_911C[g_911E] = idx;
                    g_9120[type] = 1;
                    g_911E++;
                }
            }
        }
}

int far FUN_DFC46(void)
{
    int i;

    for (i = 0; i < g_BD9C; i++)
        if (g_9ECA[i].f_483 != 0)
            return 1;
    return 0;
}

int far FUN_DFC6F(void)
{
    int i;

    for (i = 0; i < g_BD9C; i++) {
        if (g_9ECA[i].f_491 != 0)
            return 1;
        if (g_9ECA[i].f_48A != 0)
            return 1;
    }
    return 0;
}

int far FUN_DFCAA(void)
{
    int i;

    for (i = 0; i < g_BD9C; i++) {
        if (g_9ECA[i].f_492 != 0)
            return 1;
        if (g_9ECA[i].f_48A != 0)
            return 1;
    }
    return 0;
}

int far FUN_DFCE5(void)
{
    int i;

    for (i = 0; i < g_BD9C; i++)
        if (g_9ECA[i].f_483 != 0)
            return 1;
    return 0;
}
