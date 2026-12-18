/*
 * FUN_65490: sums FUN_65BFA, g_A06A, g_A01C and a g_1FC8 bonus for entry g_C3FE and sets g_C3EC/g_C3EE by how low the total is.
 * FUN_65A1E: sums g_9FF8/g_A004/g_A010 (by k), g_A06A, g_A01C, g_1FC8, FUN_0FFA8(100) and a FUN_650B2 ratio term, minus p, for entry g_C3FE; lowers the k value, stores the sum in g_C30E and returns 0..3 by how low it is.
 * FUN_65BFA: returns 0 when g_4C44 is 3, else the smallest of g_9FF8, g_A010 and g_A004 for entry g_C3FE.
 * FUN_65C47: clamps g_9FF8 of every record pair i != j below g_BD9C to the range -200..120.
 * FUN_65CBF: calls FUN_BE765(a, b, 0), then FUN_64E3C when a is g_BD8C.
 * FUN_65D6B: sets g_A022 of pair a/b both ways to v, clears f_470 both ways, and calls FUN_F2632 on both when either is g_BD8C.
 * FUN_65F28: lowers g_9FF8, g_A010 and g_A004 of record pair a/b by 10 each.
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
void far FUN_65F28(int a, int b)
{
    /* g_9FF8, g_A010 and g_A004 are int[]s in each 0x4C8-byte g_9EF8 record */
    ((int (*)[0x264])g_9FF8)[a][b] -= 10;
    ((int (*)[0x264])g_A010)[a][b] -= 10;
    ((int (*)[0x264])g_A004)[a][b] -= 10;
}

