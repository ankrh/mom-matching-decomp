/*
 * FUN_F2EF0: for each g_9CBC record i with f_12 == 5, counts the g_9EC2 entries at its (f_0F, f_10, f_11) and, if the count exceeds f_14 (plus 2 for each of f_1F[0x1D], f_1F[0x1E] that is 0 or 1), calls FUN_96984(j, 0) on the entry j there with the lowest g_019C[f_05].f_0A.
 */
#include "MOM.H"
void far FUN_F2EF0(void)
{
    int count;
    int best;
    int bestIdx;
    int x;
    int y;
    int plane;
    int limit;
    register int i;
    register int j;

    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 != 5) continue;
        x = g_9CBC[i].f_0F;
        y = g_9CBC[i].f_10;
        plane = g_9CBC[i].f_11;
        best = 1000;
        bestIdx = -1;
        count = 0;
        for (j = 0; j < g_BD92; j++) {
            if (g_9EC2[j].f_02 == plane && g_9EC2[j].f_00 == x && g_9EC2[j].f_01 == y) {
                count++;
                if (g_019C[g_9EC2[j].f_05].f_0A < best) {
                    best = g_019C[g_9EC2[j].f_05].f_0A;
                    bestIdx = j;
                }
            }
        }
        limit = g_9CBC[i].f_14;
        if (g_9CBC[i].f_1F[0x1D] == 1 || g_9CBC[i].f_1F[0x1D] == 0) limit += 2;
        if (g_9CBC[i].f_1F[0x1E] == 1 || g_9CBC[i].f_1F[0x1E] == 0) limit += 2;
        if (count > limit && bestIdx != -1) {
            FUN_96984(bestIdx, 0);
        }
    }
}

void far FUN_F3092(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_F34EA(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_F3877(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_F3E70(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_F3F51(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_F419C(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_F4477(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

