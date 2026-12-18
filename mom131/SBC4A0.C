/*
 * FUN_BC4A0: calls FUN_95BA0 for each index from 0 up to g_BD94.
 * FUN_BC4B9: clears ten byte globals (the counts g_9B42, g_9B94, g_9BE6 and seven others).
 * FUN_BC4F0: adds a g_9CBC record's f_5D to its progress f_5E and, once that reaches the
 *            FUN_C1257 threshold, completes its task f_1C (below 100) or item f_1C - 100.
 */
#include "MOM.H"

void far FUN_BC4A0(void)
{
    int i;

    for (i = 0; i < g_BD94; i++) {
        FUN_95BA0(i);
    }
}

void far FUN_BC4B9(void)
{
    g_9B94 = 0;
    g_9BE6 = 0;
    g_9C62 = 0;
    g_9C77 = 0;
    g_9C8C = 0;
    g_9C38 = 0;
    g_9C4D = 0;
    g_9B42 = 0;
    g_99C2 = 0;
    g_9ADB = 0;
}

void far FUN_BC4F0(int unit)
{
    int a[9];
    char name[20];
    int b;
    int limit;

    limit = FUN_C1257(unit);
    if (g_9CBC[unit].f_14 > 0) {
        if (g_9CBC[unit].f_1C < 100) {
            if (g_9CBC[unit].f_1C < 3) {
                if (g_9CBC[unit].f_12 != 0) {
                    g_9CBC[unit].f_1C = -4;
                }
            } else {
                g_9CBC[unit].f_5E = g_9CBC[unit].f_5E + (g_9CBC[unit].f_12 == 5 ?
                    g_9CBC[unit].f_5D / 2 : g_9CBC[unit].f_5D);
                if (g_9CBC[unit].f_5E >= limit) {
                    if (g_9CBC[unit].f_1F[g_9CBC[unit].f_1C] < 0) {
                        g_9CBC[unit].f_1F[g_9CBC[unit].f_1C] = 1;
                        if (g_938C[g_9CBC[unit].f_1C].f_18 != -1) {
                            g_9CBC[unit].f_1F[g_938C[g_9CBC[unit].f_1C].f_18] = 0;
                        }
                    } else {
                        g_9CBC[unit].f_1F[g_9CBC[unit].f_1C] =
                            g_9CBC[unit].f_1F[g_9CBC[unit].f_1C] + 1;
                    }
                    if (g_9CBC[unit].f_1C == 18 && g_9CBC[unit].f_12 == 0) {
                        FUN_45B1F(g_9CBC[unit].f_0F, g_9CBC[unit].f_10,
                                  g_9CBC[unit].f_11, 6);
                    }
                    g_9CBC[unit].f_1E++;
                    g_9CBC[unit].f_5E = 0;
                    if (g_9CBC[unit].f_12 == 0) {
                        if (g_9AF0 < 20) {
                            g_9AF2[g_9AF0].f_00 = unit;
                            g_9AF2[g_9AF0].f_02 = g_9CBC[unit].f_1C;
                            g_9AF0++;
                        }
                        if (g_9D22 == 1) {
                            g_9CBC[unit].f_1C = -4;
                        } else {
                            g_9CBC[unit].f_1C = 2;
                        }
                    } else {
                        g_9CBC[unit].f_1C = -4;
                    }
                }
            }
        } else {
            g_9CBC[unit].f_5E = g_9CBC[unit].f_5E + g_9CBC[unit].f_5D;
            if (g_9CBC[unit].f_5E >= limit) {
                if (g_BD92 + 1 < 1000) {
                    FUN_97B30(g_9CBC[unit].f_1C - 100, g_9CBC[unit].f_12,
                              g_9CBC[unit].f_0F, g_9CBC[unit].f_10,
                              g_9CBC[unit].f_11, unit);
                    FUN_979A2(g_BD92 - 1);
                    FUN_4533A(unit, &b, a);
                    if (g_9CBC[unit].f_12 != 0 || g_9D22 == 1) {
                        g_9CBC[unit].f_1C = -4;
                    }
                } else if (g_9CBC[unit].f_12 == 0) {
                    FUN_08C3F(g_6E4C, 0, g_C7FC, 0x42, 1, 0x96);
                    FUN_08211(name, 0, (struct s_912C far *)&g_9CBC[unit]);
                    FUN_065FE(g_C7FC, name);
                    FUN_065FE(g_C7FC, g_6E54);
                    FUN_CF636(g_C7FC);
                    if (g_9CBC[unit].f_12 == 0 && g_9D22 == 0) {
                        g_9CBC[unit].f_1C = 1;
                    } else {
                        g_9CBC[unit].f_1C = -4;
                    }
                } else {
                    g_9CBC[unit].f_1C = -4;
                }
                g_9CBC[unit].f_5E = 0;
            }
        }
        if (g_9CBC[unit].f_12 == 0 && g_9D22 == 1 && g_9CBC[unit].f_1C == -4) {
            FUN_E4ACD(unit);
        }
    }
}
