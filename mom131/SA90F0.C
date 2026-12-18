/*
   FUN_A9746: dispels at map square (x, y): rolls to remove the square's g_D14E entries, the
   enchantments on enemy units (and on own units of the side given), announcing up to five.
 */
#include "MOM.H"

void far FUN_A9746(int x, int y, int c, int d, int *count)
{
    int side;
    int i;
    int j;
    long mask;
    int bit;
    int chance;
    int other;
    int pic;
    int u;

    FUN_07AAB();
    g_C8AA = FUN_07B09(0x40);
    g_C8A8 = FUN_07B09(0x1E);
    g_C8AA[0] = 0x63;
    g_C8A8[0] = 0x35;
    g_C8AA[1] = 0x2C;
    g_C8A8[1] = 0x2E;
    g_C8AA[2] = 0xB3;
    g_C8A8[2] = 0;
    g_C8AA[3] = 0xA4;
    g_C8A8[3] = 0x43;
    g_C8AA[4] = 0xAF;
    g_C8A8[4] = 0x58;
    g_C8AA[5] = 0xB5;
    g_C8A8[5] = 0xA2;
    g_C8AA[6] = 0x1F;
    g_C8A8[6] = 0xA5;
    g_C8AA[7] = 0x10;
    g_C8A8[7] = 0x59;
    g_C8AA[8] = 8;
    g_C8A8[8] = 0x59;
    g_C8AA[9] = 2;
    g_C8A8[9] = 0x59;
    g_C8AA[10] = 0x15;
    g_C8A8[10] = 0;
    g_C8AA[11] = 7;
    g_C8A8[11] = 0x46;
    g_C8AA[12] = 0x18;
    g_C8A8[12] = 5;
    g_C8AA[13] = 0x7B;
    g_C8A8[13] = 0x49;
    g_C8AA[14] = 0x36;
    g_C8AA[15] = 0x3E;
    g_C8AA[16] = 0x3F;
    g_C8AA[17] = 0x38;
    g_C8AA[18] = 0x29;
    g_C8AA[19] = 0x45;
    g_C8AA[20] = 0x5E;
    g_C8AA[21] = 0x56;
    g_C8AA[22] = 0x83;
    g_C8AA[23] = 0x7C;
    g_C8AA[24] = 0x82;
    g_C8AA[25] = 0x79;
    g_C8AA[26] = 0x8D;
    g_C8AA[27] = 4;
    g_C8AA[28] = 0x8A;
    g_C8AA[29] = 0x7E;
    g_C8AA[30] = 0x90;
    g_C8AA[31] = 0x8F;
    FUN_127E3();

    side = c > 19 ? c - 20 : g_922A[u].f_35;
    other = side == g_C586 ? g_C584 : g_C586;

    for (i = 0; i < g_D152; i++) {
        if (g_D14E[i].f_00 != x) continue;
        if (g_D14E[i].f_02 != y) continue;
        chance = FUN_B207C(g_912C[105].f_1A, g_D14E[i].f_0A, g_912C[105].f_17) + d;
        chance = 250L * d / chance;
        if (FUN_0FFA8(250) <= chance) {
            FUN_101C2(i, g_D14E, 12, g_D152);
            i--;
            g_D152--;
        }
    }

    for (u = 0; u < g_C588; u++) {
        if (g_922A[u].f_44 != x) continue;
        if (g_922A[u].f_46 != y) continue;
        if (g_922A[u].f_35 != side) {
            if (g_9EC2[g_922A[u].f_30].f_18 & 0x4000L) {
                chance = FUN_B207C(150, g_922A[u].f_35, g_912C[54].f_17) + d;
                chance = 250L * d / chance;
                if (FUN_0FFA8(250) <= chance) {
                    g_9EC2[g_922A[u].f_30].f_18 = g_9EC2[g_922A[u].f_30].f_18 ^ 0x4000L;
                }
            } else {
                for (j = 0; j < 31; j++) {
                    mask = 1L << j;
                    if ((g_9EC2[g_922A[u].f_30].f_18 & mask) > 0) {
                        chance = FUN_B207C(g_912C[g_C8AA[j]].f_1A * 5, g_922A[u].f_35,
                                           g_912C[g_C8AA[j]].f_17) + d;
                        chance = 250L * d / chance;
                        if (FUN_0FFA8(250) <= chance) {
                            g_9EC2[g_922A[u].f_30].f_18 = g_9EC2[g_922A[u].f_30].f_18 ^ mask;
                            if (j == 24) {
                                g_9EC2[g_922A[u].f_30].f_0C = FUN_9761F(g_922A[u].f_30);
                            }
                            if (j == 17) {
                                g_922A[u].f_16 = g_922A[u].f_16 ^ 8;
                            }
                            if (*count < 5) {
                                FUN_07CC2(g_998E);
                                pic = FUN_08283(g_6868, 0x33, g_998E);
                                if (*count < 4) {
                                    FUN_08211(g_C7FC, 0, &g_912C[g_C8AA[j]]);
                                    FUN_065FE(g_C7FC, g_684B);
                                } else {
                                    FUN_08C3F(g_6860, 0, g_C7FC, 0x13, 1, 150);
                                }
                                FUN_D0CC4(*count * 10 + 160, *count * 25 + 20, 3, g_C7FC, 0,
                                          pic, 0, 8, 0, 0, 0, 1, 0);
                                *count = *count + 1;
                                FUN_07CF0(g_998E);
                            }
                        }
                    }
                }
                for (j = 0; j < 31; j++) {
                    mask = 1L << j;
                    if (other == g_C586) {
                        if (g_922E[0x16] > 0 && mask == 0x8000L) continue;
                    } else {
                        if (g_922E[0x17] > 0 && mask == 0x8000L) continue;
                    }
                    if (mask == 0x800000L && g_9EF8[side].f_467 > 0) continue;
                    if ((long)(g_922A[u].f_3A & mask) > 0) {
                        chance = FUN_B207C(g_912C[g_C8AA[j]].f_1A, g_922A[u].f_35,
                                           g_912C[g_C8AA[j]].f_17) + d;
                        chance = 250L * d / chance;
                        if (FUN_0FFA8(250) <= chance) {
                            FUN_07CC2(g_998E);
                            pic = FUN_08283(g_6868, 0x33, g_998E);
                            g_922A[u].f_3A = g_922A[u].f_3A ^ mask;
                            if (j == 24) {
                                g_9EC2[g_922A[u].f_30].f_0C = FUN_9761F(g_922A[u].f_30);
                            }
                            if (j == 17) {
                                g_922A[u].f_16 = g_922A[u].f_16 ^ 8;
                            }
                            if (*count < 5) {
                                if (*count < 4) {
                                    FUN_08211(g_C7FC, 0, &g_912C[g_C8AA[j]]);
                                    FUN_065FE(g_C7FC, g_684B);
                                } else {
                                    FUN_08C3F(g_6860, 0, g_C7FC, 0x13, 1, 150);
                                }
                                FUN_D0CC4(*count * 10 + 160, *count * 25 + 20, 3, g_C7FC, 0,
                                          pic, 0, 8, 0, 0, 0, 1, 0);
                                *count = *count + 1;
                            }
                            FUN_07CF0(g_998E);
                        }
                    }
                }
            }
            if (g_922A[u].f_22 & 0x800) {
                chance = FUN_B207C(g_912C[70].f_1A, g_922A[u].f_35, g_912C[70].f_17) + d;
                chance = 250L * d / chance;
                if (FUN_0FFA8(250) <= chance) {
                    FUN_07CC2(g_998E);
                    pic = FUN_08283(g_6868, 0x33, g_998E);
                    g_922A[u].f_22 = g_922A[u].f_22 ^ 0x800;
                    if (*count < 5) {
                        if (*count < 4) {
                            FUN_08211(g_C7FC, 0, &g_912C[70]);
                            FUN_065FE(g_C7FC, g_684B);
                        } else {
                            FUN_08C3F(g_6860, 0, g_C7FC, 0x13, 1, 150);
                        }
                        FUN_D0CC4(*count * 10 + 160, *count * 25 + 20, 3, g_C7FC, 0, pic, 0,
                                  8, 0, 0, 0, 1, 0);
                        *count = *count + 1;
                    }
                    FUN_07CF0(g_998E);
                }
            }
            if ((g_922A[u].f_22 & 2) && g_922A[u].f_56 == 2) {
                chance = FUN_B207C(g_912C[46].f_1A, g_922A[u].f_35, g_912C[46].f_17) + d;
                chance = 250L * d / chance;
                if (FUN_0FFA8(250) <= chance) {
                    FUN_07CC2(g_998E);
                    if (g_922A[u].f_35 == g_C586) {
                        g_922A[u].f_35 = g_C584;
                    } else {
                        g_922A[u].f_35 = g_C586;
                    }
                    pic = FUN_08283(g_6868, 0x33, g_998E);
                    g_922A[u].f_22 = g_922A[u].f_22 ^ 2;
                    if (*count < 5) {
                        if (*count < 4) {
                            FUN_08211(g_C7FC, 0, &g_912C[46]);
                            FUN_065FE(g_C7FC, g_684B);
                        } else {
                            FUN_08C3F(g_6860, 0, g_C7FC, 0x13, 1, 150);
                        }
                        FUN_D0CC4(*count * 10 + 160, *count * 25 + 20, 3, g_C7FC, 0, pic, 0,
                                  8, 0, 0, 0, 1, 0);
                        *count = *count + 1;
                    }
                    FUN_07CF0(g_998E);
                }
            }
        } else {
            for (j = 0; j < 14; j++) {
                bit = 1 << j;
                if ((g_922A[u].f_22 & bit) > 0 && bit != 0x800 &&
                    (bit != 2 || g_922A[u].f_56 != 2)) {
                    chance = FUN_B207C(g_912C[g_C8A8[j]].f_1A, other,
                                       g_912C[g_C8A8[j]].f_17) + d;
                    chance = 250L * d / chance;
                    if (FUN_0FFA8(250) <= chance + 500) {
                        if (bit == 0x1000) {
                            g_922A[u].f_33 = 0;
                        }
                        FUN_07CC2(g_998E);
                        pic = FUN_08283(g_6868, 0x33, g_998E);
                        g_922A[u].f_22 = g_922A[u].f_22 ^ bit;
                        if (*count < 5) {
                            if (*count < 4) {
                                FUN_08211(g_C7FC, 0, &g_912C[g_C8A8[j]]);
                                FUN_065FE(g_C7FC, g_684B);
                            } else {
                                FUN_08C3F(g_6860, 0, g_C7FC, 0x13, 1, 150);
                            }
                            chance = *count * 10 + 160;
                            FUN_D0CC4(chance, *count * 25 + 20, 3, g_C7FC, 0, pic, 0, 8, 0, 0,
                                      0, 1, 0);
                            *count = *count + 1;
                        }
                        FUN_07CF0(g_998E);
                    }
                }
            }
        }
    }
    FUN_07AB6();
    FUN_F2840();
}
