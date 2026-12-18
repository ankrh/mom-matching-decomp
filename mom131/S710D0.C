/*
   FUN_7216E: for a player at (x, y, plane), finds the other players' units (g_9EC2) and
   cities (g_9CBC) within range, marks each pair of players as having met (g_9FF2), calls
   FUN_103D1 on each city in range, and returns the index of the last unit found, or -1.
 */
#include "MOM.H"

int far FUN_7216E(int a, int x, int y, int plane, int range)
{
    int lim;
    int found;
    int dist;
    int i;

    lim = range;
    if (lim == 0)
        return 0;
    found = -1;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 == a)
            continue;
        if (g_9EC2[i].f_03 == -1)
            continue;
        if (g_9EC2[i].f_03 == 5)
            continue;
        if (g_9EC2[i].f_02 != plane && g_9EC2[i].f_14 != 1)
            continue;
        dist = FUN_10A48(x, y, g_9EC2[i].f_00, g_9EC2[i].f_01, 60);
        if (dist <= lim) {
            if (a != g_BD8C && g_9EC2[i].f_03 != g_BD8C) {
                g_9FF2[a * 0x4C8 + g_9EC2[i].f_03] = 1;
                g_9FF2[g_9EC2[i].f_03 * 0x4C8 + a] = 1;
            }
            found = i;
        }
    }
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == a)
            continue;
        if (g_9CBC[i].f_12 == 5)
            continue;
        if (g_9CBC[i].f_11 != plane && g_9CBC[i].f_11 != 2)
            continue;
        dist = FUN_10A48(x, y, g_9CBC[i].f_0F, g_9CBC[i].f_10, 60);
        if (dist > lim && dist > 3)
            continue;
        FUN_103D1(a, &g_9CBC[i].f_1A);
        if (a != g_BD8C && g_9CBC[i].f_12 != g_BD8C) {
            g_9FF2[a * 0x4C8 + g_9CBC[i].f_12] = 1;
            g_9FF2[g_9CBC[i].f_12 * 0x4C8 + a] = 1;
        }
    }
    return found;
}
