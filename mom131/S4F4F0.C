/*
 * FUN_4F897: resets control IDs, conditionally creates two controls, and creates two labeled controls.
 * FUN_4FA0E: draws road construction controls and displays the time remaining or a blocked message.
 * FUN_4FE69: returns the lowest f_04 among selected units with f_07 zero, or zero if none qualifies.
 * FUN_4FEDE: collects selected units with positive f_08, zero f_07, and a positive type f_16.
 */
#include "MOM.H"
void far FUN_4F4F0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_4F897(void)
{
    g_9740 = -1000;
    g_973E = -1000;
    g_C12C = -1000;
    g_C04C = -1000;
    g_C04A = -1000;
    g_C048 = -1000;
    g_C046 = -1000;
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_9740 = FUN_1E187(0, 20, 20, 18, 12, 10, &g_9750, &g_974E, -1);
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_973E = FUN_1E187(251, 21, 1, 1, 58, 30, &g_9744, &g_9742, -1);
    g_C130 = FUN_1DB79(280, 181, "", g_9526, "C", -1);
    g_C12C = FUN_1DB79(246, 181, "", g_951E, "O", -1);
}

void far FUN_4F98D(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4FA0E(void)
{
    char colors[3];
    FUN_13913(242, 173, g_9522);
    FUN_13913(240, 76, g_951C);
    FUN_13913(240, 173, g_951A);
    FUN_0C54E(1, 0, 0, 0);
    FUN_0C62F(166);
    colors[0] = 8; colors[1] = 0xA1; colors[2] = 0xA1;
    FUN_0C6BD(1, colors);
    FUN_0C54E(4, 0, 0, 0);
    FUN_0C62F(148);
    FUN_0CA11(280, 80, "Road");
    FUN_0CA11(280, 90, "Building");
    colors[0] = 8; colors[1] = 0xA1; colors[2] = 0xA1;
    FUN_0C6BD(1, colors);
    FUN_0C54E(1, 15, 0, 0);
    FUN_0C62F(148);
    FUN_06637(g_BFBC, "");
    if (g_C134 == -1)
        FUN_06637(g_BFBC, "Blocked.  Roads can not be built across large bodies of water.");
    else if (g_C134 > 0) {
        FUN_06637(g_BFBC, "It will take ");
        FUN_05CD0(g_C134, g_BFBA, 10);
        FUN_065FE(g_BFBC, g_BFBA);
        FUN_065FE(g_BFBC, " turn");
        if (g_C134 > 1)
            FUN_065FE(g_BFBC, "s");
        FUN_065FE(g_BFBC, " to complete the construction of this road.");
    }
    FUN_0E3D1(250, 106, 60, g_BFBC, 0);
}

void far FUN_4FBBF(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_4FD24(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16);
}

int far FUN_4FE69(void)
{
    register int unit;
    register int i;
    register int lowest;
    lowest = 1000;
    for (i = 0; i < g_999C; i++) {
        unit = ((struct s_999E *)&g_999E)[i].f_00;
        if (((struct s_999E *)&g_999E)[i].f_02 == 1 &&
            g_9EC2[unit].f_07 == 0 && g_9EC2[unit].f_04 < lowest)
            lowest = g_9EC2[unit].f_04;
    }
    if (lowest == 1000) lowest = 0;
    return lowest;
}

void far FUN_4FEDE(int *count, int *units)
{
    int n;
    register int i, unit;
    n = 0;
    for (i = 0; i < g_999C; i++) {
        unit = ((struct s_999E *)&g_999E)[i].f_00;
        if (((struct s_999E *)&g_999E)[i].f_02 != 0 &&
            g_9EC2[unit].f_08 > 0 && g_9EC2[unit].f_07 == 0 &&
            g_019C[g_9EC2[unit].f_05].f_16 > 0) {
            units[n] = unit;
            n++;
        }
    }
    *count = n;
}

void far FUN_4FF70(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

