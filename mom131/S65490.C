/*
 * FUN_65490: sums FUN_65BFA, g_A06A, g_A01C and a g_1FC8 bonus for entry g_C3FE and sets g_C3EC/g_C3EE by how low the total is.
 * FUN_6551B: per turn, randomly calls FUN_65F71 to nudge pairs with g_A022 1 or 2, penalizes entries whose g_9EF8 f_330 is below player 0's, and (on even g_BD90) all g_9FF2 pairs when unowned g_9CBC records exceed (g_BD9A+1)*3; drifts g_A01C of pairs with g_A028 0 toward g_A04C by 0..1 (down only every 10th g_BD90), clamps it to -100..100 and mirrors it, zeroing the diagonal.
 * FUN_6593A: picks the last i (1..g_BD9C-1, not g_C3FE) with g_A022 of g_C3FE/i at 3 or more and g_A022[i] 2 (returns 1 if none), sets g_C3EC to 0x2F, g_A070 of g_C3FE to i and g_C3EA to -1; if FUN_67DB6 succeeds lowers g_A01C of g_C3FE by 6..11, sets it both ways to -100 and returns 0, else calls FUN_66736(0, i) and returns 1.
 * FUN_65A1E: sums g_9FF8/g_A004/g_A010 (by k), g_A06A, g_A01C, g_1FC8, FUN_0FFA8(100) and a FUN_650B2 ratio term, minus p, for entry g_C3FE; lowers the k value, stores the sum in g_C30E and returns 0..3 by how low it is.
 * FUN_65BFA: returns 0 when g_4C44 is 3, else the smallest of g_9FF8, g_A010 and g_A004 for entry g_C3FE.
 * FUN_65C47: clamps g_9FF8 of every record pair i != j below g_BD9C to the range -200..120.
 * FUN_65CBF: calls FUN_BE765(a, b, 0), then FUN_64E3C when a is g_BD8C.
 * FUN_65CE3: for every i (1..g_BD9C-1) and j, k above i where g_A022 of j/k is 3 and of i/j and i/k is 2, calls FUN_66736(i, j) and FUN_66736(i, k).
 * FUN_65D6B: sets g_A022 of pair a/b both ways to v, clears f_470 both ways, and calls FUN_F2632 on both when either is g_BD8C.
 * FUN_65DE2: makes peace between a and b: FUN_65D6B(a, b, 0), raises g_A01C of a/b by 40 (capped at 100, mirrored), sets g_9EF8 f_482 of player 0 toward the other to 7..12, calls FUN_674E3(a, b), clears f_470 both ways, sets f_47C of a and b to 15..24 and calls FUN_F2632 on both when either is g_BD8C.
 * FUN_65F28: lowers g_9FF8, g_A010 and g_A004 of record pair a/b by 10 each.
 * FUN_65F71: unless g_9FF2 of a/b is 0, changes b's g_A01C opinion of a by v (scaled by that opinion, g_9ECA f_18 of b, f_74 of a and g_BD90/g_BD96, clamped to -100..100), adds it to g_9FF8/g_A010 and g_A004 of the pair, maybe calls FUN_6652C(a, b) when e is 10, records the largest change toward player 0 in g_A028/g_A034/g_A03A/g_A046 (v -10000 forces it; with g_4C44 3 only a random record for b 0), caps g_A01C by g_A022, sets g_9EF8 f_470 and g_9ECA f_4AA of b; returns 0 on the early exits.
 * FUN_6652C: sets g_A052 of a/b (b/a) to 1 when a (b) is 0; unless a or b is above 5 or g_A022 of a/b is 3 or more (returns 0), calls FUN_66736(a, b), then both ways lowers g_A04C by 5, sets g_A01C to -75 minus 0..24, g_A022 and g_9EF8 f_470 to 3, g_9FF8 and g_A010 to -200, g_A004 to -130, and g_9ECA f_4AA of b and a to 15..24.
 * FUN_66736: unless a or b is above 5 or g_A022 of b/a is 3 or more (returns 0), lowers g_A06A of a/b by a g_A022-based penalty (doubled when g_9ECA f_18 of a is 4) and of every other i/b by 5, saves g_A022 in g_A058 and clears g_A022 and g_A05E both ways, floors g_A04C/g_A01C at -100, sets g_9FF8, g_A010 and g_A004 of the pair to -200 and g_9ECA f_4AA of a and b to 15..24.
 * FUN_66A49: stores the count FUN_A3252(b, a, c, g_C3B8) gives in g_C3C2 (0 and returns 0 when below 1), then sets each g_C3AE[i] to FUN_A312E(b, g_C3B8[i]).
 * FUN_66AB0: offers entry g_C3FE up to four gold amounts (by g_9EF8 f_328, those above player g_BD8C's greyed out) via FUN_1F4B7; a paid amount comes off g_A220 and raises g_A01C of g_C3FE (capped at 100, mirrored); past the gold rows it lists FUN_66A49's items and a chosen one raises g_A01C, g_A004 and g_A06A and is stored in g_A07C; ends with FUN_6423A.
 * FUN_67051: groups FUN_66A49's items for entry g_C3FE by each of their own FUN_66A49 lists (g_C320/g_C384/g_C38E), lets player g_BD8C pick one of theirs and then one to get back via FUN_1F4B7, swaps them with FUN_65CBF and, when the one given has the lower g_912C f_1C, lowers relations twice and calls FUN_65F71(5, 0, g_C3FE); else FUN_6423A(0x48, 3); always lowers relations three times more and caps g_A010 of g_C3FE at 50.
 * FUN_674E3: for each g_9CBC record (g_BD94 of them) owned (f_12) by a or b, clears the f_43 entries that are 1 + the other one.
 */
#include "MOM.H"

void far FUN_65490(void)
{
    int m;
    int v;

    m = FUN_65BFA();
    v = g_A06A[g_C3FE] + g_A01C[g_C3FE] + m + g_1FC8[g_9EF8[g_C3FE - 1].f_4B2];
    if (v - g_A01C[g_C3FE] <= -100) {
        if (g_A022[g_C3FE] >= 3) {
        } else {
        }
        g_C3EC = 0x2C;
        g_C3EE = 1;
    } else {
        if (v > -50) {
            g_C3EC = 0x2A;
        } else {
            g_C3EC = 0x2B;
        }
        g_C3EE = 0;
    }
}
void far FUN_6551B(void)
{
    int v;
    int cap;
    int cnt;
    int d;
    int n0;
    int chance;
    int i;
    int j;

    for (i = 0; i < g_BD9C; i++) {
        for (j = i + 1; j < g_BD9C; j++) {
            if (FUN_0FFA8(2) == 1) {
                if (((signed char (*)[0x4C8])g_A022)[i][j] == 1) FUN_65F71(FUN_0FFA8(3), i, j, 0, 0, 0);
                if (((signed char (*)[0x4C8])g_A022)[i][j] == 2) FUN_65F71(FUN_0FFA8(6), i, j, 0, 0, 0);
            }
        }
    }
    n0 = g_9EF8[0].f_330;
    if (n0 > 0) {
        for (i = 0; i < g_BD9C; i++) {
            if (g_9EF8[i].f_330 < n0 && g_9EF8[i].f_330 > 0) {
                chance = (long)n0 * 50 / g_9EF8[i].f_330;
                if (FUN_0FFA8(100) >= chance && FUN_0FFA8(20) == 1) FUN_65F71(-10, 0, i, 7, 0, 0);
            }
        }
    }
    if (g_BD90 % 2 == 0) {
        for (i = 0; i < g_BD9C; i++) {
            cnt = 0;
            for (j = 0; j < g_BD94; j++) {
                if (g_9CBC[j].f_12 == 0) cnt++;
            }
            if ((g_BD9A + 1) * 3 < cnt && FUN_0FFA8(4) == 1) {
                v = FUN_0FFA8(4) * (-(cnt - (g_BD9A + 1) * 3) / (g_BD9A + 6 - g_BD96)) / 3;
                v = v * 4;
                if (i != 0) v = v / 2;
                if (v < -15) v = -15;
                for (j = 1; j < g_BD9C; j++) {
                    if (((char (*)[0x4C8])g_9FF2)[i][j] == 1 && ((signed char (*)[0x4C8])g_A022)[i][j] != 2)
                        FUN_65F71(v, i, j, 14, 0, 0);
                }
            }
        }
    }
    for (i = 1; i < g_BD9C; i++) {
        for (j = 0; j < g_BD9C; j++) {
            if (FUN_0FFA8(105) > FUN_02CC8(((signed char (*)[0x4C8])g_A01C)[i][j])) {
                d = FUN_0FFA8(2);
            } else {
                d = 0;
            }
            if (j != i && ((int (*)[0x264])g_A028)[i][j] == 0) {
                cap = ((signed char (*)[0x4C8])g_A04C)[i][j];
                if (((signed char (*)[0x4C8])g_A01C)[i][j] < cap) {
                    ((signed char (*)[0x4C8])g_A01C)[i][j] = ((signed char (*)[0x4C8])g_A01C)[i][j] + d;
                    if (((signed char (*)[0x4C8])g_A01C)[i][j] > cap) ((signed char (*)[0x4C8])g_A01C)[i][j] = cap;
                } else if (g_BD90 % 10 == 0) {
                    ((signed char (*)[0x4C8])g_A01C)[i][j] = ((signed char (*)[0x4C8])g_A01C)[i][j] - d;
                    if (((signed char (*)[0x4C8])g_A01C)[i][j] < cap) ((signed char (*)[0x4C8])g_A01C)[i][j] = cap;
                }
                if (((signed char (*)[0x4C8])g_A01C)[i][j] < -100) ((signed char (*)[0x4C8])g_A01C)[i][j] = -100;
                if (((signed char (*)[0x4C8])g_A01C)[i][j] > 100) ((signed char (*)[0x4C8])g_A01C)[i][j] = 100;
            }
        }
    }
    for (i = 0; i < g_BD9C; i++) {
        for (j = 0; j < g_BD9C; j++) {
            if (i == j) {
                ((signed char (*)[0x4C8])g_A01C)[i][j] = 0;
            } else {
                ((signed char (*)[0x4C8])g_A01C)[i][j] = ((signed char (*)[0x4C8])g_A01C)[j][i];
            }
        }
    }
}
int far FUN_6593A(void)
{
    int i;
    int t;
    int r;
    int best;

    best = 0;
    for (i = 1; i < g_BD9C; i++) {
        if (i != g_C3FE && ((signed char (*)[0x4C8])g_A022)[g_C3FE][i] >= 3 && g_A022[i] == 2) best = i;
    }
    t = best;
    if (t == 0) return 1;
    g_C3EC = 0x2F;
    g_A070[g_C3FE] = t;
    g_C3EA = -1;
    r = FUN_67DB6();
    if (r != 0) {
        i = FUN_0FFA8(6) + 6;
        g_A01C[g_C3FE] -= i;
        if (g_A01C[g_C3FE] < -100) g_A01C[g_C3FE] = -100;
        ((signed char (*)[0x4C8])g_A01C)[g_C3FE][0] = g_A01C[g_C3FE] = -100;
        return 0;
    } else {
        FUN_66736(0, t);
    }
    return 1;
}
int far FUN_65A1E(int p, int k)
{
    int unused;
    int sum;
    int sel;
    long a;
    long c;
    int mod;
    int v;

    unused = 0;
    switch (k) {
    case 0:
        sel = g_9FF8[g_C3FE];
        break;
    case 2:
        sel = g_A004[g_C3FE];
        break;
    case 3:
        sel = g_A010[g_C3FE];
        break;
    }
    sum = g_A06A[g_C3FE] + g_A01C[g_C3FE] + g_1FC8[g_9EF8[g_C3FE - 1].f_4B2] + sel;
    a = 0;
    c = 0;
    FUN_650B2(g_BD8C, g_C3FE, &a, &c);
    if (c > a) {
        if (a > 0) {
            mod = -(c * 100 / a) - 50;
        } else {
            mod = -50;
        }
    } else {
        if (c > 0) {
            mod = a * 100 / c - 50;
        } else {
            mod = 50;
        }
    }
    v = FUN_0FFA8(100) + sum - p + mod;
    if (g_A022[g_C3FE] == 2) v += 40;
    FUN_65F28(0, g_C3FE);
    if (k == 0) g_9FF8[g_C3FE] -= FUN_0FFA8(30) + 20;
    if (k == 2) g_A004[g_C3FE] -= FUN_0FFA8(50) + 50;
    if (k == 3) g_A010[g_C3FE] -= FUN_0FFA8(50) + 20;
    g_C30E = v;
    if (v < -75) return 0;
    if (v < -50) return 1;
    if (v < 0) return 2;
    return 3;
}
int far FUN_65BFA(void)
{
    int m;

    if (g_4C44 == 3) {
        m = -1000;
        return 0;
    }
    m = g_9FF8[g_C3FE];
    if (g_A010[g_C3FE] < m) m = g_A010[g_C3FE];
    if (g_A004[g_C3FE] < m) m = g_A004[g_C3FE];
    return m;
}
void far FUN_65C47(void)
{
    int i;
    int j;

    /* g_9FF8 is an int[] at offset 0x100 of each 0x4C8-byte g_9EF8 record */
    for (i = 0; i < g_BD9C; i++) {
        for (j = 0; j < g_BD9C; j++) {
            if (i != j) {
                if (((int (*)[0x264])g_9FF8)[i][j] > 120) ((int (*)[0x264])g_9FF8)[i][j] = 120;
                if (((int (*)[0x264])g_9FF8)[i][j] < -200) ((int (*)[0x264])g_9FF8)[i][j] = -200;
            }
        }
    }
}
void far FUN_65CBF(int a, int b)
{
    FUN_BE765(a, b, 0);
    if (a == g_BD8C) FUN_64E3C();
}
void far FUN_65CE3(void)
{
    int i;
    int j;
    int k;

    for (i = 1; i < g_BD9C; i++) {
        for (j = i + 1; j < g_BD9C; j++) {
            for (k = i + 1; k < g_BD9C; k++) {
                if (((signed char (*)[0x4C8])g_A022)[j][k] == 3
                    && ((signed char (*)[0x4C8])g_A022)[i][j] == 2
                    && ((signed char (*)[0x4C8])g_A022)[i][k] == 2) {
                    FUN_66736(i, j);
                    FUN_66736(i, k);
                }
            }
        }
    }
}
void far FUN_65D6B(int a, int b, int v)
{
    /* g_A022 is a signed char[] at offset 0x12A of each 0x4C8-byte g_9EF8 record */
    ((signed char (*)[0x4C8])g_A022)[a][b] = v;
    ((signed char (*)[0x4C8])g_A022)[b][a] = v;
    g_9EF8[a].f_470[b] = 0;
    g_9EF8[b].f_470[a] = 0;
    if (a == g_BD8C || b == g_BD8C) {
        FUN_F2632(a);
        FUN_F2632(b);
    }
}
void far FUN_65DE2(int a, int b)
{
    FUN_65D6B(a, b, 0);
    ((signed char (*)[0x4C8])g_A01C)[a][b] = ((signed char (*)[0x4C8])g_A01C)[a][b] + 40;
    if (((signed char (*)[0x4C8])g_A01C)[a][b] > 100) ((signed char (*)[0x4C8])g_A01C)[a][b] = 100;
    ((signed char (*)[0x4C8])g_A01C)[b][a] = ((signed char (*)[0x4C8])g_A01C)[a][b];
    if (a == 0) g_9EF8[a].f_482[b] = FUN_0FFA8(6) + 7;
    if (b == 0) g_9EF8[b].f_482[a] = FUN_0FFA8(6) + 7;
    FUN_674E3(a, b);
    g_9EF8[a].f_470[b] = 0;
    g_9EF8[b].f_470[a] = 0;
    g_9EF8[a].f_47C = FUN_0FFA8(10) + 15;
    g_9EF8[b].f_47C = FUN_0FFA8(10) + 15;
    if (a == g_BD8C || b == g_BD8C) {
        FUN_F2632(a);
        FUN_F2632(b);
    }
}
void far FUN_65F28(int a, int b)
{
    /* g_9FF8, g_A010 and g_A004 are int[]s in each 0x4C8-byte g_9EF8 record */
    ((int (*)[0x264])g_9FF8)[a][b] -= 10;
    ((int (*)[0x264])g_A010)[a][b] -= 10;
    ((int (*)[0x264])g_A004)[a][b] -= 10;
}
int far FUN_65F71(int v, int a, int b, int c, int d, int e)
{
    int orig;
    int div;

    /* g_9FF2 is a char[], g_A01C and g_A022 signed char[]s, g_9FF8, g_A010 and g_A004 int[]s,
       in each 0x4C8-byte g_9EF8 record */
    if (((char (*)[0x4C8])g_9FF2)[a][b] == 0) return 0;
    if (g_4C44 == 3) {
        if (a != 0 && v < 0 && b == 0 && FUN_0FFA8(100) <= FUN_02CC8(v) / 10) {
            g_A028[0] = 100;
            g_A034[0] = 0x27;
            g_A03A[0] = e;
            g_A046[0] = d;
        }
        return 0;
    }
    if (a >= 6 || b >= 6) return 0;
    if (a == b || v == 0 || b == 0 || ((signed char (*)[0x4C8])g_A022)[a][b] == 4
        || b > g_BD9C || a > g_BD9C) return 0;
    if (v == -10000) {
        if (a == 0 && c != 0) {
            g_A028[b] = 10000;
            g_A034[b] = c;
            g_A03A[b] = e;
            g_A046[b] = d;
        }
        return 0;
    }
    if (v > 0) {
        if (((signed char (*)[0x4C8])g_A01C)[b][a] < 0) {
            v = v * 2;
            if (((signed char (*)[0x4C8])g_A01C)[b][a] + v > 10) v = 10 - ((signed char (*)[0x4C8])g_A01C)[b][a];
        } else {
            div = ((signed char (*)[0x4C8])g_A01C)[b][a] / 25 + 1;
            if (div == 0) div = 1;
            v = v / div;
        }
    } else {
        if (((signed char (*)[0x4C8])g_A01C)[b][a] > 0) {
            v = v * 2;
        } else {
            div = ((signed char (*)[0x4C8])g_A01C)[b][a] / -25 + 1;
            if (div == 0) div = 1;
            v = v / div;
        }
    }
    if (g_9ECA[b].f_18 == 4 && v < 0) v = v * 2;
    if (g_9ECA[b].f_18 == 0 && v < 0) v = v * 3 / 2;
    if (g_9ECA[b].f_18 == 0 && v > 0) v = v * 3 / 4;
    orig = v;
    if (g_9ECA[a].f_74 == 1 && v > 0) v = v * 2;
    if (g_9ECA[a].f_74 == 1 && v < 0) v = v / 2;
    if (((signed char (*)[0x4C8])g_A022)[b][a] == 3 && c <= 14 && v < 0) {
        if (((signed char (*)[0x4C8])g_A022)[b][a] == 3 && a == 0) {
            ((int (*)[0x264])g_A004)[b][a] += v / 4;
            ((int (*)[0x264])g_A004)[a][b] -= v / 4;
        }
        v = 0;
    }
    if (a != 0 && b != 0 && v > 0 && g_BD90 > 200) v = v * 2;
    if (a != 0 && b != 0 && v < 0 && g_BD90 > 200) v = v / (g_BD96 / 2 + 1);
    if (v != 0) {
        ((signed char (*)[0x4C8])g_A01C)[b][a] = ((signed char (*)[0x4C8])g_A01C)[b][a] + v;
        if (((signed char (*)[0x4C8])g_A01C)[b][a] < -100) ((signed char (*)[0x4C8])g_A01C)[b][a] = -100;
        if (((signed char (*)[0x4C8])g_A01C)[b][a] > 100) ((signed char (*)[0x4C8])g_A01C)[b][a] = 100;
        ((int (*)[0x264])g_9FF8)[b][a] += v;
        ((int (*)[0x264])g_A010)[b][a] += v;
        ((int (*)[0x264])g_9FF8)[a][b] = ((int (*)[0x264])g_9FF8)[b][a];
        ((int (*)[0x264])g_A010)[a][b] = ((int (*)[0x264])g_A010)[b][a];
        if (orig < 0) {
            ((int (*)[0x264])g_A004)[a][b] -= orig / 4;
            ((int (*)[0x264])g_A004)[b][a] += orig / 4;
        } else {
            ((int (*)[0x264])g_A004)[b][a] += orig;
        }
        if (e == 10 && FUN_0FFA8(100) < 11) FUN_6652C(a, b);
        if (a == 0 && c != 0 && FUN_02CC8(v) > FUN_02CC8(g_A028[b])) {
            g_A028[b] = v;
            g_A034[b] = c;
            g_A03A[b] = e;
            g_A046[b] = d;
        }
    }
    if (((signed char (*)[0x4C8])g_A022)[b][a] >= 3 && ((signed char (*)[0x4C8])g_A01C)[b][a] > -25)
        ((signed char (*)[0x4C8])g_A01C)[b][a] = -25;
    if (((signed char (*)[0x4C8])g_A022)[b][a] != 2 && ((signed char (*)[0x4C8])g_A01C)[b][a] > 65)
        ((signed char (*)[0x4C8])g_A01C)[b][a] = 65;
    ((signed char (*)[0x4C8])g_A01C)[a][b] = ((signed char (*)[0x4C8])g_A01C)[b][a];
    if (((signed char (*)[0x4C8])g_A022)[b][a] >= 3) g_9EF8[b].f_470[a] = 3;
    if (((signed char (*)[0x4C8])g_A022)[b][a] == 2) g_9EF8[b].f_470[a] = 0;
    g_9ECA[b].f_4AA = FUN_0FFA8(10) + 15;
}
int far FUN_6652C(int a, int b)
{
    /* g_A052, g_A04C, g_A01C and g_A022 are signed char[]s, g_9FF8, g_A010 and g_A004
       int[]s, in each 0x4C8-byte g_9EF8 record */
    if (a == 0 && ((signed char (*)[0x4C8])g_A052)[a][b] == 0) ((signed char (*)[0x4C8])g_A052)[a][b] = 1;
    if (b == 0 && ((signed char (*)[0x4C8])g_A052)[b][a] == 0) ((signed char (*)[0x4C8])g_A052)[b][a] = 1;
    if (a > 5 || b > 5) return 0;
    if (((signed char (*)[0x4C8])g_A022)[a][b] >= 3) return 0;
    FUN_66736(a, b);
    ((signed char (*)[0x4C8])g_A04C)[a][b] -= 5;
    ((signed char (*)[0x4C8])g_A04C)[b][a] -= 5;
    ((signed char (*)[0x4C8])g_A01C)[a][b] = -75 - FUN_0FFA8(25);
    ((signed char (*)[0x4C8])g_A01C)[b][a] = ((signed char (*)[0x4C8])g_A01C)[a][b];
    ((signed char (*)[0x4C8])g_A022)[a][b] = 3;
    ((signed char (*)[0x4C8])g_A022)[b][a] = 3;
    ((int (*)[0x264])g_9FF8)[a][b] = -200;
    ((int (*)[0x264])g_9FF8)[b][a] = -200;
    ((int (*)[0x264])g_A010)[a][b] = -200;
    ((int (*)[0x264])g_A010)[b][a] = -200;
    ((int (*)[0x264])g_A004)[a][b] = -130;
    ((int (*)[0x264])g_A004)[b][a] = -130;
    g_9EF8[b].f_470[a] = 3;
    g_9EF8[a].f_470[b] = 3;
    g_9ECA[b].f_4AA = FUN_0FFA8(10) + 15;
    g_9ECA[a].f_4AA = FUN_0FFA8(10) + 15;
}
int far FUN_66736(int a, int b)
{
    int pen;
    int i;

    /* g_A022, g_A06A, g_A04C, g_A058 and g_A01C are signed char[]s, g_A05E, g_9FF8, g_A010
       and g_A004 int[]s, in each 0x4C8-byte g_9EF8 record */
    if (b > 5 || a > 5) return 0;
    if (((signed char (*)[0x4C8])g_A022)[b][a] >= 3) return 0;
    pen = 0;
    if (((signed char (*)[0x4C8])g_A022)[a][b] == 1) pen = -10;
    if (((signed char (*)[0x4C8])g_A022)[a][b] == 2) pen = -20;
    if (g_9ECA[a].f_18 == 4) pen = pen * 2;
    ((signed char (*)[0x4C8])g_A06A)[a][b] -= pen;
    for (i = 0; i < g_BD9C; i++) {
        if (i != a && i != b) ((signed char (*)[0x4C8])g_A06A)[i][b] -= 5;
    }
    if (((signed char (*)[0x4C8])g_A022)[a][b] == 2) {
        ((signed char (*)[0x4C8])g_A04C)[a][b] -= pen;
        if (((signed char (*)[0x4C8])g_A04C)[a][b] < -100) ((signed char (*)[0x4C8])g_A04C)[a][b] = -100;
        ((signed char (*)[0x4C8])g_A04C)[b][a] = ((signed char (*)[0x4C8])g_A04C)[a][b];
    }
    if (pen != 0) {
        ((signed char (*)[0x4C8])g_A058)[a][b] = ((signed char (*)[0x4C8])g_A022)[a][b];
        ((signed char (*)[0x4C8])g_A058)[b][a] = ((signed char (*)[0x4C8])g_A022)[a][b];
        ((signed char (*)[0x4C8])g_A01C)[a][b] -= FUN_0FFA8(20);
    }
    ((signed char (*)[0x4C8])g_A022)[a][b] = 0;
    ((signed char (*)[0x4C8])g_A022)[b][a] = 0;
    ((int (*)[0x264])g_A05E)[a][b] = 0;
    ((int (*)[0x264])g_A05E)[b][a] = 0;
    if (((signed char (*)[0x4C8])g_A01C)[a][b] < -100) ((signed char (*)[0x4C8])g_A01C)[a][b] = -100;
    ((signed char (*)[0x4C8])g_A01C)[b][a] = ((signed char (*)[0x4C8])g_A01C)[a][b];
    ((int (*)[0x264])g_9FF8)[a][b] = -200;
    ((int (*)[0x264])g_A010)[a][b] = -200;
    ((int (*)[0x264])g_A004)[a][b] = -200;
    ((int (*)[0x264])g_9FF8)[b][a] = -200;
    ((int (*)[0x264])g_A010)[b][a] = -200;
    ((int (*)[0x264])g_A004)[b][a] = -200;
    g_9ECA[a].f_4AA = FUN_0FFA8(10) + 15;
    g_9ECA[b].f_4AA = FUN_0FFA8(10) + 15;
}
int far FUN_66A49(int a, int b, int c)
{
    int n;
    int i;

    g_C3C2 = 0;
    n = 0;
    n = FUN_A3252(b, a, c, g_C3B8);
    if (n < 1) {
        g_C3C2 = 0;
        return 0;
    }
    g_C3C2 = n;
    for (i = 0; i < g_C3C2; i++) g_C3AE[i] = FUN_A312E(b, g_C3B8[i]);
}
void far FUN_66AB0(void)
{
    int choice;
    int count;
    int mult;
    int v;
    long gold;
    int avail[10];
    int amounts[10];
    char buf[30];
    int i;
    int amt;

    for (i = 0; i < 10; i++) avail[i] = 1;
    gold = g_9EF8[g_C3FE].f_328;
    if (gold > 32000) gold = 32000;
    amt = (int)gold / 25 * 25;
    if (amt < 100) {
        count = amt / 25;
        amounts[0] = 25;
        amounts[1] = 50;
        amounts[2] = 75;
        amounts[3] = 100;
    } else {
        count = 4;
        amounts[0] = amt / 4 / 25 * 25;
        amounts[1] = amt / 2 / 25 * 25;
        amounts[2] = (int)((long)amt * 3 / 4) / 25 * 25;
        amounts[3] = amt / 25 * 25;
    }
    choice = 0;
    FUN_06637(g_C3E4, g_4EBA);
    for (i = 0; i < count; i++) {
        FUN_05CD0(amounts[i], buf, 10);
        FUN_06637(g_C3F0[i], g_4F1C);
        FUN_065FE(g_C3F0[i], buf);
        FUN_065FE(g_C3F0[i], g_4F1F);
        if (amounts[i] > g_9EF8[g_BD8C].f_328) avail[i] = 0;
    }
    FUN_06637(g_C3F0[i], g_4F25);
    FUN_06637(g_C3F0[i + 1], g_4F2E);
    *g_C3F0[i + 2] = 0;
    FUN_0DE88(1, 4, 3);
    FUN_0C701(0xBB);
    FUN_0C63A(2);
    choice = FUN_1F4B7(0x26, 0x8E, 0xF5, g_4EDD, g_C3F0[0], 100, &choice, avail, 15, 11, 0, 0, 0, -1);
    if (choice == -1) return;
    if (count + 1 == choice) return;
    if (choice < count) {
        if (g_9EF8[g_C3FE].f_330 != 0) {
            mult = (choice + 1) << 2;
        } else {
            mult = 8;
        }
        i = FUN_0FFA8(3);
        v = (long)(choice + 1) * i * mult / 10;
        g_A220 -= amounts[choice];
        FUN_40478(g_C3FE, amounts[choice]);
        if (v > 100) v = 100;
        if (g_A01C[g_C3FE] + v > 100) {
            g_A01C[g_C3FE] = 100;
        } else {
            g_A01C[g_C3FE] += v;
        }
        if (g_A01C[g_C3FE] > 100) g_A01C[g_C3FE] = 100;
        ((signed char (*)[0x4C8])g_A01C)[g_C3FE][0] = g_A01C[g_C3FE];
        FUN_6423A(1, 3);
        return;
    }
    FUN_66A49(0, g_C3FE, g_C399[i]);
    if (g_C3C2 > 0) {
        choice = 0;
        for (i = 0; i < g_C3C2 && i < 4; i++) {
            FUN_06637(g_C3F0[i], g_4F1C);
            FUN_08211(buf, 0, g_912C + g_C3B8[i]);
            FUN_065FE(g_C3F0[i], buf);
        }
        FUN_06637(g_C3F0[i], g_4F2E);
        *g_C3F0[i + 1] = 0;
        FUN_06637(g_C3E4, g_4EBA);
        FUN_0DE88(1, 4, 3);
        FUN_0C701(0xBB);
        choice = FUN_1F4B7(0x26, 0x8E, 0xF5, g_4EDD, g_C3F0[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
        if (choice != -1 && g_C3C2 > choice && choice < 4) {
            FUN_65CBF(g_C3FE, g_C3B8[choice]);
            if (g_A01C[g_C3FE] < 0) {
                mult = 20;
            } else {
                mult = (100 - g_A01C[g_C3FE]) / 10;
            }
            v = (FUN_0FFA8(8) + FUN_0FFA8(8)) * mult / 10;
            g_A01C[g_C3FE] += v;
            if (g_A01C[g_C3FE] > 100) g_A01C[g_C3FE] = 100;
            ((signed char (*)[0x4C8])g_A01C)[g_C3FE][0] = g_A01C[g_C3FE];
            g_A004[g_C3FE] += v;
            if (g_A004[g_C3FE] > 200) g_A004[g_C3FE] = 200;
            g_A06A[g_C3FE] += FUN_0FFA8(8) + 2;
            if (g_A06A[g_C3FE] > 30) g_A06A[g_C3FE] = 30;
            g_A07C[g_C3FE] = g_C3B8[choice];
            FUN_6423A(1, 3);
        }
    } else {
        FUN_6423A(0x47, 3);
    }
}
void far FUN_67051(void)
{
    int choice;
    int j;
    int last;
    int theirs;
    int mine;
    int count;
    int sel;
    int bonus;
    int v;
    int t;
    char buf[30];
    int i;
    int d;

    bonus = 0;
    d = g_A010[g_C3FE];
    if (d > 0) d = d / 5;
    if (d > 30) d = 30;
    if (g_A022[g_C3FE] == 2) d += 25;
    v = g_A06A[g_C3FE] + g_A01C[g_C3FE] / 2 + bonus + g_1FC8[g_9EF8[g_C3FE - 1].f_4B2] * 2 + d - 125;
    t = FUN_0FFA8(100) + v;
    FUN_66A49(g_C3FE, 0, 0);
    if (g_C3C2 > 0) {
        g_C3AD = g_C3C2;
        for (i = 0; i < g_C3C2; i++) {
            g_C3A3[i] = g_C3B8[i];
            g_C399[i] = g_C3AE[i];
        }
        g_C398 = 0;
        for (i = 0; i < g_C3AD; i++) {
            FUN_66A49(0, g_C3FE, g_C399[i]);
            if (g_C3C2 > 0) {
                g_C384[g_C398] = g_C3C2;
                for (j = 0; j < g_C3C2; j++) g_C320[g_C398][j] = g_C3B8[j];
                g_C38E[g_C398] = g_C3A3[i];
                g_C398 = g_C398 + 1;
            }
        }
        FUN_224B9(0x2F, 0x2A0, 3);
        if (g_C398 > 0) {
            FUN_65F28(0, g_C3FE);
            g_A010[g_C3FE] -= FUN_0FFA8(50) + 20;
            choice = 0;
            for (i = 0; i < g_C398 && i < 5; i++) {
                FUN_06637(g_C3F0[i], g_4F1C);
                FUN_08211(buf, 0, g_912C + g_C38E[i]);
                FUN_065FE(g_C3F0[i], buf);
            }
            *g_C3F0[i] = 0;
            FUN_06637(g_C3E4, g_4EBC);
            FUN_0DE88(1, 4, 3);
            FUN_0C701(0xBB);
            choice = FUN_1F4B7(0x26, 0x8E, 0xF5, g_4EDD, g_C3F0[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
            if (choice != -1) {
                theirs = g_C38E[choice];
                count = g_C384[choice];
                sel = choice;
                for (i = 0; i < count && i < 4; i++) {
                    FUN_06637(g_C3F0[i], g_4F1C);
                    FUN_08211(buf, 0, g_912C + g_C320[sel][i]);
                    FUN_065FE(g_C3F0[i], buf);
                }
                FUN_06637(g_C3F0[i], g_4F2E);
                last = i;
                *g_C3F0[last + 1] = 0;
                choice = 0;
                FUN_06637(g_C3E4, g_4EBE);
                FUN_0DE88(1, 4, 3);
                FUN_0C701(0xBB);
                choice = FUN_1F4B7(0x26, 0x8E, 0xF5, g_4EDD, g_C3F0[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
                if (choice != -1 && choice != last) {
                    mine = g_C320[sel][choice];
                    FUN_65CBF(g_BD8C, theirs);
                    FUN_65CBF(g_C3FE, mine);
                    if (g_912C[theirs].f_1C < g_912C[mine].f_1C) {
                        FUN_65F28(0, g_C3FE);
                        FUN_65F28(0, g_C3FE);
                        FUN_65F71(5, 0, g_C3FE, 0, 0, 0);
                    }
                }
            }
        } else {
            FUN_6423A(0x48, 3);
        }
    } else {
        FUN_6423A(0x48, 3);
    }
    FUN_65F28(0, g_C3FE);
    FUN_65F28(0, g_C3FE);
    FUN_65F28(0, g_C3FE);
    if (g_A010[g_C3FE] > 50) g_A010[g_C3FE] = 50;
}
void far FUN_674E3(int a, int b)
{
    char far *p;
    int i;
    int j;

    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == a || g_9CBC[i].f_12 == b) {
            p = (char far *)g_9CBC[i].f_43;
            for (j = 0; j < 26; j++) {
                if (p[j] > 0) {
                    if (g_9CBC[i].f_12 == a) {
                        if (p[j] - 1 == b) p[j] = 0;
                    } else {
                        if (p[j] - 1 == a) p[j] = 0;
                    }
                }
            }
        }
    }
}

