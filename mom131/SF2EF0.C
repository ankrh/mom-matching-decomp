/*
 * FUN_F2EF0: for each g_9CBC record i with f_12 == 5, counts the g_9EC2 entries at its (f_0F, f_10, f_11) and, if the count exceeds f_14 (plus 2 for each of f_1F[0x1D], f_1F[0x1E] that is 0 or 1), calls FUN_96984(j, 0) on the entry j there with the lowest g_019C[f_05].f_0A.
 * FUN_F3092: selects an eligible g_9CC0 location near a non-5 g_9CBC record and creates a randomly sized group there when its timing and other conditions permit.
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

int far FUN_F3092(void)
{
    int strength, count, chosen, x, y, plane, region, tx, ty;
    int attempts, candidate, kind, n, nearby;
    int units[10];
    register int i;
    count = 0;
    for (i = 0; i < 102; i++)
        if (g_9CC0[i].f_03 == 1 && g_9CC0[i].f_05 != 0 && g_019C[g_9CC0[i].f_05].f_0D != 19) count++;
    if (count == 0) return 0;
    g_B6FA += FUN_0FFA8(g_BD96 + 1);
    if (50 - g_BD96 * 5 > g_B6FA) return 0;
    g_B6FA = 0;
    if (g_BD90 < 50) return 0;
    attempts = 0;
    chosen = -1;
    do {
        while (chosen == -1 && attempts < 1000) {
            candidate = FUN_0FFA8(102) - 1;
            if (g_9CC0[candidate].f_03 == 1 && g_9CC0[candidate].f_05 != 0 && g_019C[g_9CC0[candidate].f_05].f_0D != 19) {
                for (i = 0; i < g_BD94 && chosen == -1; i++) {
                    if (g_9CBC[i].f_12 != 5 && g_9CBC[i].f_11 == g_9CC0[candidate].f_02 &&
                        g_9CD0[g_9CBC[i].f_11][g_9CBC[i].f_10][g_9CBC[i].f_0F] == g_9CD0[g_9CC0[candidate].f_02][g_9CC0[candidate].f_01][g_9CC0[candidate].f_00]) chosen = candidate;
                }
            }
            attempts++;
        }
    } while (FUN_0FFA8(3) > 1 && g_9CC8[0].f_02 != g_9CC0[chosen].f_02);
    if (attempts >= 1000) return 0;
    x = g_9CC0[chosen].f_00;
    y = g_9CC0[chosen].f_01;
    plane = g_9CC0[chosen].f_02;
    region = g_9CD0[plane][y][x];
    nearby = 0;
    if (g_9CD0[g_9CC8[0].f_02][g_9CC8[0].f_01][g_9CC8[0].f_00] != region)
        for (i = 1; i < g_BD9C; i++)
            if (g_9CD0[g_9CC8[i].f_02][g_9CC8[i].f_01][g_9CC8[i].f_00] == region) nearby = 1;
    kind = -1;
    if (g_9CC0[chosen].f_06 > 0) {
        kind = g_019C[g_9CC0[chosen].f_05].f_0D;
        if (kind < 15) kind = 20;
    }
    if (kind == -1) return 0;
    if (!FUN_F05E0(x, y, plane, &tx, &ty)) return 0;
    strength = (FUN_0FFA8(g_BD96 + 1) + FUN_0FFA8(g_BD96 + 1)) * g_BD90 / 5;
    if (nearby == 1) strength /= 2;
    n = FUN_F086F(strength, kind, units);
    for (i = 0; i < n; i++) FUN_97B30(units[i], 5, tx, ty, plane, -1);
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

