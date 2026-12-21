/*
 * FUN_46070 removes every g_9EC2 record whose f_03 is outside 0..5 (via FUN_101C2), decrementing g_BD92 and each g_9ECA[p].f_76[j].f_00 index above the removed one (except -1).
 * FUN_4614F returns the highest f_16 among matching g_9EC2 records, with a minimum of 1.
 * FUN_46204 does nothing.
 * FUN_46209 refreshes state, then for each pending g_9AF2 entry either reports that a city can no longer produce its item (and resets its production) or runs FUN_3C6F1 for it, then resets the list and ends the turn steps for g_BD8C.
 * FUN_46509 resets movement and status fields for units outside the current player.
 * FUN_4663C resets movement and status fields for all units, then calls FUN_46755.
 * FUN_46755 marks player pairs associated with eligible units, then calls FUN_6DA79.
 */
#include "MOM.H"
int g_C08C;
void far FUN_46070(void)
{
    register int i;
    register int p;
    int j;
    int type;
    i = 0;
    while (i < g_BD92) {
        type = g_9EC2[i].f_05;
        if (g_9EC2[i].f_03 < 0 || g_9EC2[i].f_03 > 5) {
            FUN_101C2(i, g_9EC2, 0x20, g_BD92);
            for (p = 0; p < g_BD9C; p++) {
                for (j = 0; j < 6; j++) {
                    if (g_9ECA[p].f_76[j].f_00 != -1 && g_9ECA[p].f_76[j].f_00 > i)
                        g_9ECA[p].f_76[j].f_00--;
                }
            }
            g_BD92--;
        } else {
            i++;
        }
    }
}

int far FUN_4614F(int p1, int p2, int p3, int p4)
{
    register int i;
    char result = 1;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 == p1 &&
            (g_9EC2[i].f_02 == p4 || g_9EC2[i].f_14 == 1) &&
            g_9EC2[i].f_00 == p2 && g_9EC2[i].f_01 == p3 &&
            g_9EC2[i].f_16 > result)
            result = g_9EC2[i].f_16;
    }
    return result;
}

void far FUN_46204(void)
{
}

void far FUN_46209(void)
{
    register int i;
    register int k;
    char name[20];
    int saved;
    FUN_46070();
    FUN_459C4();
    FUN_4E310();
    FUN_4DCE7(g_BD8A, g_BD88, g_BD86);
    FUN_D24E0();
    FUN_957C0();
    FUN_3A631();
    FUN_46070();
    FUN_459C4();
    if (g_BDAA == 1)
        FUN_A0A45(0);
    if (g_9AF0 > 0) {
        FUN_485E0(g_BD8C);
        for (i = 0; i < g_9AF0; i++) {
            if (g_9AF2[i].f_00 != -1) {
                g_9644 = g_9AF2[i].f_00;
                saved = g_BD86;
                g_BD86 = g_9CBC[g_9644].f_11;
                if (g_9AF2[i].f_02 < 0) {
                    if (g_9CBC[g_9644].f_1C != -4) {
                        FUN_06637(g_C7FC, "The ");
                        FUN_065FE(g_C7FC, g_0156[g_9CBC[g_9644].f_13]);
                        FUN_065FE(g_C7FC, " of ");
                        FUN_08211(g_D49A, 0, &g_9CBC[g_9644]);
                        FUN_065FE(g_C7FC, g_D49A);
                        FUN_065FE(g_C7FC, " can no longer produce ");
                        k = g_9CBC[g_9644].f_1C;
                        if (k >= 100) {
                            k -= 100;
                            FUN_065FE(g_C7FC, g_019C[k].f_00);
                        } else {
                            FUN_08211(name, 0, &g_938C[k]);
                            FUN_065FE(g_C7FC, FUN_62B9B((int)name));
                            FUN_065FE(g_C7FC, " ");
                            FUN_065FE(g_C7FC, name);
                        }
                        FUN_065FE(g_C7FC, ".");
                        FUN_CF636(g_C7FC);
                    }
                    g_9CBC[g_9644].f_1C = 2;
                } else {
                    g_C08C = g_9AF2[i].f_02;
                    FUN_4E4C0(&g_BD8A, &g_BD88, g_9CBC[g_9644].f_0F, g_9CBC[g_9644].f_10, g_BD86);
                    FUN_3C6F1(5, 0x65, g_9644, g_C08C);
                }
                g_9990 = 0;
                FUN_3A900();
                FUN_4D9D7();
                g_BD86 = saved;
                g_9AF2[i].f_00 = -1;
            }
        }
    }
    g_9990 = 5;
    g_9AF0 = 0;
    FUN_4663C();
    FUN_485E0(g_BD8C);
    FUN_45798();
    if (g_9ECA[g_BD8C].f_4E <= 0 && g_9ECA[g_BD8C].f_52 > 0)
        FUN_B29D4(g_BD8C);
    g_9444 = 0;
    FUN_46F75(g_BD8C, &g_BD8A, &g_BD88, &g_BD86);
    FUN_4D9ED();
}

void far FUN_46509(void)
{
    int i;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 != g_BD8C) {
            g_9EC2[i].f_07 = 0;
            if (g_9EC2[i].f_0B == 1 || g_9EC2[i].f_0B == 2 || g_9EC2[i].f_0B == 6)
                g_9EC2[i].f_07 = 1;
            if (g_9EC2[i].f_0B == 5 || g_9EC2[i].f_0B == 4)
                g_9EC2[i].f_0B = 0;
            g_9EC2[i].f_04 = FUN_98494(i);
            g_9EC2[i].f_08 = g_9EC2[i].f_04;
            if (g_9EC2[i].f_17 & 0xC0) {
                g_9EC2[i].f_08 = 0;
                g_9EC2[i].f_07 = 1;
            }
        }
    }
    FUN_46755();
}

void far FUN_4663C(void)
{
    register int i;
    for (i = 0; i < g_BD92; i++) {
        g_9EC2[i].f_07 = 0;
        if (g_9EC2[i].f_0B == 1 || g_9EC2[i].f_0B == 2 || g_9EC2[i].f_0B == 6)
            g_9EC2[i].f_07 = 1;
        if (g_9EC2[i].f_0B == 5 || g_9EC2[i].f_0B == 4)
            g_9EC2[i].f_0B = 0;
        g_9EC2[i].f_04 = FUN_98494(i);
        g_9EC2[i].f_08 = g_9EC2[i].f_04;
        if (g_9EC2[i].f_17 & 0xC0) {
            g_9EC2[i].f_08 = 0;
            g_9EC2[i].f_07 = 1;
        }
    }
    FUN_46755();
}

void far FUN_46755(void)
{
    register int i, j;
    for (i = 0; i < g_BD9C; i++) {
        g_9ECA[i].f_128[i] = 1;
        if (g_9ECA[i].f_482[7] != 0) {
            for (j = 0; j < g_BD92; j++) {
                if (g_9EC2[j].f_03 != -1 && g_9EC2[j].f_03 != i &&
                    g_9EC2[j].f_03 != 5 && !(g_9EC2[j].f_18 & 0x8000L)) {
                    g_9ECA[i].f_128[g_9EC2[j].f_03] = 1;
                    g_9ECA[g_9EC2[j].f_03].f_128[i] = 1;
                }
            }
        }
    }
    FUN_6DA79();
}

