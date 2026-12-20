/*
 * FUN_46070 removes every g_9EC2 record whose f_03 is outside 0..5 (via FUN_101C2), decrementing g_BD92 and each g_9ECA[p].f_76[j].f_00 index above the removed one (except -1).
 * FUN_4614F returns the highest f_16 among matching g_9EC2 records, with a minimum of 1.
 * FUN_46204 does nothing.
 * FUN_46509 resets movement and status fields for units outside the current player.
 * FUN_46755 marks player pairs associated with eligible units, then calls FUN_6DA79.
 */
#include "MOM.H"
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
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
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
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0);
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

