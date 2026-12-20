/*
 * FUN_600E7 processes pending game events and updates their effects and notifications.
 * FUN_60F20 returns 1 if any of the 6 players has a positive entry in its 24-byte f_482 array, else 0.
 */
#include "MOM.H"
void far FUN_5F7A0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_600E7(void)
{
    register int p, i;
    int n, player;
    unsigned char *entries;
    int count, q1, q2, q3, q4, old_size, before, amount;
    int units[9];
    int other[18];
    g_C2EA = 0;
    if (g_9998->f_02 == 1 || g_9998->f_02 == 2) {
        if (g_9CBC[g_9998->f_06].f_12 == g_9998->f_04) {
            player = g_9998->f_04;
            g_C2E2 = 0;
            g_C2E0 = 0;
            g_C2E6 = 1;
            g_C2E4 = g_9998->f_06;
            g_C2DE = player;
            if (player == g_BD8C) g_C2E8 = 0;
            else g_C2E8 = 4;
            g_9998->f_02 = 0;
            FUN_4533A(g_C2E4, &before, units);
            old_size = g_9CBC[g_C2E4].f_14;
            g_C2DC = FUN_A48A2(g_C2E4);
            g_C2D8 = old_size - g_9CBC[g_C2E4].f_14;
            FUN_4533A(g_C2E4, &count, units);
            g_C2DA = before - count;
            FUN_61010();
        } else g_9998->f_02 = 0;
    }
    if (g_9998->f_08 == 1 || g_9998->f_08 == 2) {
        g_C2E2 = g_9998->f_0C;
        g_C2E0 = 0;
        g_C2E6 = 2;
        g_C2E4 = 0;
        g_C2DE = g_9998->f_0A;
        g_9998->f_08 = 0;
        if (g_9998->f_0A == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_61010();
        if (g_C2E8 == 0) {
            FUN_4A5D0();
            FUN_0F3DE(0, 255);
            FUN_0F3BB(0, 223);
            FUN_0F280();
            FUN_1278A();
            FUN_44927();
            FUN_0B89D(0, 0, 319, 199, 3);
            FUN_06DC3();
            FUN_127E3();
            units[0] = g_9998->f_0C;
            FUN_58D6D(1, units);
        }
    }
    if (g_9998->f_0E == 1 || g_9998->f_0E == 2) {
        g_C2E2 = 0;
        g_C2E0 = 0;
        g_C2E6 = 3;
        g_C2E4 = 0;
        g_C2DE = 99;
        g_C2E8 = 3;
        g_9998->f_0E = 0;
        for (i = 0; i < 6; i++) {
            entries = (unsigned char *)g_9ECA[i].f_482;
            for (n = 0; n < 24; n++)
                if ((int)entries[n] > 0) entries[n] = 0;
        }
        FUN_61010();
    }
    if (g_9998->f_10 == 1 || g_9998->f_10 == 2) {
        player = g_9998->f_12;
        g_C2E4 = g_9998->f_14;
        g_C2E2 = g_9998->f_14;
        g_C2E6 = 4;
        g_C2DE = g_9998->f_12;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        p = g_9998->f_14;
        FUN_45534(g_9CBC[p].f_0F, g_9CBC[p].f_10, g_9CBC[p].f_11, &count, units);
        for (i = 0; i < count; i++) {
            if (g_9EC2[units[i]].f_03 != -1)
                g_9EC2[units[i]].f_03 = player;
        }
        g_9CBC[p].f_12 = player;
        g_9CBC[p].f_1C = 1;
        g_9CBC[p].f_5E = 0;
        g_9CBC[p].f_16 = 0;
        if (player == g_BD8C)
            FUN_45B1F(g_9CBC[p].f_0F, g_9CBC[p].f_10, g_9CBC[p].f_11, 3);
        FUN_BFDD7();
        FUN_95BA0(p);
        FUN_C2D99();
        FUN_C56FA();
        FUN_61010();
        g_9998->f_10 = 0;
    }
    if (g_9998->f_18 == 1 || g_9998->f_18 == 2) {
        player = g_9998->f_1A;
        g_C2E6 = 5;
        g_C2DE = g_9998->f_1A;
        g_C2E2 = 0;
        g_C2E4 = g_9998->f_1C;
        g_9998->f_18 = 0;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_4533A(g_C2E4, &before, units);
        old_size = g_9CBC[g_C2E4].f_14;
        g_C2DC = FUN_A5DDF(g_C2E4, &amount, other);
        g_C2D8 = old_size - g_9CBC[g_C2E4].f_14;
        FUN_4533A(g_C2E4, &count, units);
        g_C2DA = before - count;
        if (g_C2DA == 0 && g_C2D8 == 0 && g_C2DC == 0) {
        } else {
            FUN_61010();
            FUN_7DAF0(g_9CBC[g_C2E4].f_12, amount, other);
        }
    }
    if (g_9998->f_1E == 1 || g_9998->f_1E == 2) {
        player = g_9998->f_20;
        g_C2E6 = 6;
        g_C2DE = g_9998->f_20;
        g_C2E2 = g_9998->f_22;
        g_9998->f_1E = 0;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_61010();
        g_9ECA[player].f_356 = g_9ECA[player].f_356 - g_9998->f_22;
        if (g_9ECA[player].f_356 < 0) g_9ECA[player].f_356 = 0;
    }
    if (g_9998->f_24 == 1 || g_9998->f_24 == 2) {
        player = g_9998->f_26;
        g_C2E6 = 7;
        g_C2E4 = g_9998->f_28;
        g_C2DE = g_9998->f_26;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        if (FUN_0FFA8(10) < g_9CBC[g_9998->f_28].f_14 &&
            g_9CBC[g_9998->f_28].f_14 > 2)
            g_9CBC[g_9998->f_28].f_14 = g_9CBC[g_9998->f_28].f_14 - 1;
        if (g_9998->f_24 == 1) {
            FUN_61010();
            g_9998->f_24 = 2;
            g_9998->f_2A = 0;
        } else {
            if (FUN_0FFA8(20) == 1 && g_9998->f_2A > 3)
                g_9998->f_24 = 0;
            g_9998->f_2A++;
            if (g_9CBC[g_9998->f_28].f_14 < 2) {
                g_9998->f_24 = 0;
                g_9CBC[g_9998->f_28].f_14 = 2;
            }
            if (player == g_BD8C && g_9998->f_24 == 0) {
                g_C2E8 = 1;
                FUN_61010();
            }
        }
    }
    if (g_9998->f_2C == 1 || g_9998->f_2C == 2) {
        player = g_9998->f_2E;
        g_C2E4 = g_9998->f_30;
        g_C2DE = g_9998->f_2E;
        g_C2E6 = 8;
        g_9998->f_2C = 0;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_4533A(g_C2E4, &count, units);
        for (i = 0; i < count; i++) {
            if (g_019C[g_9EC2[units[i]].f_05].f_0D >= 15)
                FUN_45A73(units[i]);
            else g_9EC2[units[i]].f_03 = 5;
        }
        FUN_3E4F9(g_C2E4, 5);
        FUN_61010();
    }
    if (g_9998->f_32 == 1 || g_9998->f_32 == 2) {
        player = g_9998->f_34;
        g_C2E6 = 9;
        g_C2DE = g_9998->f_34;
        g_C2E2 = g_9998->f_36;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        g_9998->f_32 = 0;
        g_9ECA[player].f_356 += g_C2E2;
        FUN_61010();
    }
    if (g_9998->f_38 == 1 || g_9998->f_38 == 2) {
        player = g_9998->f_3A;
        g_C2E6 = 10;
        g_C2DE = g_9998->f_3A;
        i = FUN_C5309(player, &q1, &q2, &q3, &q4);
        g_9998->f_3C = i;
        g_C2E4 = g_9998->f_3C;
        FUN_C56AE(q1, q2, q3);
        g_C2E2 = q4;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        g_9998->f_38 = 0;
        FUN_61010();
    }
    if (g_9998->f_3E == 1 || g_9998->f_3E == 2) {
        player = g_9998->f_42;
        g_C2E6 = 11;
        g_C2DE = g_9998->f_42;
        i = FUN_C54B8(player, &q1, &q2, &q3, &q4);
        g_9998->f_40 = i;
        g_C2E4 = i;
        FUN_C565F(q1, q2, q3, q4);
        g_C2E2 = q4;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        g_9998->f_3E = 0;
        FUN_61010();
    }
    if (g_9998->f_44 == 1 || g_9998->f_44 == 2) {
        player = g_9998->f_48;
        g_C2E6 = 12;
        g_C2DE = g_9998->f_48;
        g_C2E4 = g_9998->f_46;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        if (g_9998->f_44 == 1) {
            FUN_61010();
            g_9998->f_44 = 2;
            g_9998->f_4A = 0;
        } else {
            if (FUN_0FFA8(20) == 1 && g_9998->f_4A > 3) {
                g_9998->f_44 = 0;
                if (player == g_BD8C) {
                    g_C2E8 = 1;
                    FUN_61010();
                }
            }
            g_9998->f_4A++;
        }
    }
    if (g_9998->f_4C == 1 || g_9998->f_4C == 2) {
        g_C2E6 = 13; g_C2DE = 99; g_C2E8 = 3;
        if (g_9998->f_4C == 1) {
            FUN_61010(); g_9998->f_4C = 2; g_9998->f_4E = 0;
        } else {
            if (FUN_0FFA8(20) <= g_9998->f_4E - 2 && g_9998->f_4E > 3) {
                g_9998->f_4C = 0; g_C2E8 = 1; FUN_61010();
            }
            g_9998->f_4E++;
        }
    }
    if (g_9998->f_50 == 1 || g_9998->f_50 == 2) {
        g_C2E6 = 14; g_C2DE = 99; g_C2E8 = 3;
        if (g_9998->f_50 == 1) {
            FUN_61010(); g_9998->f_50 = 2; g_9998->f_52 = 0;
        } else {
            if (FUN_0FFA8(20) <= g_9998->f_52 - 2 && g_9998->f_52 > 3) {
                g_9998->f_50 = 0; g_C2E8 = 1; FUN_61010();
            }
            g_9998->f_52++;
        }
    }
    if (g_9998->f_54 == 1 || g_9998->f_54 == 2) {
        g_C2E6 = 15; g_C2DE = 99; g_C2E8 = 3;
        if (g_9998->f_54 == 1) {
            FUN_61010(); g_9998->f_54 = 2; g_9998->f_56 = 0;
        } else {
            if (FUN_0FFA8(20) <= g_9998->f_56 - 2 && g_9998->f_56 > 3) {
                g_9998->f_54 = 0; g_C2E8 = 1; FUN_61010();
            }
            g_9998->f_56++;
        }
    }
    if (g_9998->f_58 == 1 || g_9998->f_58 == 2) {
        g_C2E6 = 16; g_C2DE = 99; g_C2E8 = 3;
        if (g_9998->f_58 == 1) {
            FUN_61010(); g_9998->f_58 = 2; g_9998->f_5A = 0;
        } else {
            if (FUN_0FFA8(20) <= g_9998->f_5A - 2 && g_9998->f_5A > 3) {
                g_9998->f_58 = 0; g_C2E8 = 1; FUN_61010();
            }
            g_9998->f_5A++;
        }
    }
    if (g_9998->f_5C == 1 || g_9998->f_5C == 2) {
        g_C2E6 = 17; g_C2DE = 99; g_C2E8 = 3;
        if (g_9998->f_5C == 1) {
            FUN_61010(); g_9998->f_5C = 2; g_9998->f_5E = 0;
        } else {
            if (FUN_0FFA8(20) <= g_9998->f_5E - 2 && g_9998->f_5E > 3) {
                g_9998->f_5C = 0; g_C2E8 = 1; FUN_61010();
            }
            g_9998->f_5E++;
        }
    }
    if (g_9998->f_60 == 1 || g_9998->f_60 == 2) {
        g_C2E6 = 18; g_C2DE = 99; g_C2E8 = 3;
        if (g_9998->f_60 == 1) {
            FUN_61010(); g_9998->f_60 = 2; g_9998[1].f_00 = 0;
        } else {
            if (FUN_0FFA8(20) <= g_9998[1].f_00 - 2 && g_9998[1].f_00 > 3) {
                g_9998->f_60 = 0; g_C2E8 = 1; FUN_61010();
            }
            g_9998[1].f_00++;
        }
    }
}

int far FUN_60F20(void)
{
    int n;
    int i;
    unsigned char *entries;
    int found;
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        entries = (unsigned char *)g_9ECA[i].f_482;
        for (n = 0; n < 24 && found == 0; n++)
            if ((int)entries[n] > 0) found = 1;
    }
    return found;
}

