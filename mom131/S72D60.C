/*
 * FUN_734F2 creates units from two unit types, up to a total of nine.
 * FUN_737AA sets a player's entry f_49E[i] to 2, 3 or 0 by f_158[i] and f_4AA to FUN_0FFA8(10) + 15.
 */
#include "MOM.H"
int far FUN_72D60(int p1, int p2, int p3, int * p4)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_734F2(int unit)
{
    int count, limit;
    int i;
    limit = g_9CC0[unit].f_06 & 15;
    count = 0;
    for (i = 0; i < limit && count < 9; i++) {
        if (FUN_97B30(g_9CC0[unit].f_05, 5, g_9CC0[unit].f_00, g_9CC0[unit].f_01, g_9CC0[unit].f_02, 2000) == 1) {
            if (g_9CC0[unit].f_05 < 154)
                g_9EC2[g_BD92 - 1].f_17 = g_9EC2[g_BD92 - 1].f_17 | 0x20;
            count++;
        }
    }
    limit = g_9CC0[unit].f_08 & 15;
    for (i = 0; i < limit && count < 9; i++) {
        if (FUN_97B30(g_9CC0[unit].f_07, 5, g_9CC0[unit].f_00, g_9CC0[unit].f_01, g_9CC0[unit].f_02, 2000) == 1) {
            if (g_9CC0[unit].f_07 < 154)
                g_9EC2[g_BD92 - 1].f_17 = g_9EC2[g_BD92 - 1].f_17 | 0x20;
            count++;
        }
    }
}

void far FUN_736A0(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_73718(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_737AA(int i, int player)
{
    g_9ECA[player].f_49E[i] = 2;
    if (g_9ECA[player].f_158[i] >= 3)
        g_9ECA[player].f_49E[i] = 3;
    if (g_9ECA[player].f_158[i] == 2)
        g_9ECA[player].f_49E[i] = 0;
    g_9ECA[player].f_4AA = FUN_0FFA8(10) + 15;
}

void far FUN_73838(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

