/*
 * FUN_44E70: draws the listed units and advances a cyclic counter when the display is active.
 */
#include "MOM.H"
int far FUN_44E70(void)
{
    int x, y, a, b;
    int i, unit;
    if (g_BD8E == -1 || g_999C == 0)
        return 0;
    for (i = 0; i < g_999C; i++) {
        unit = ((struct s_999E *)&g_999E)[i].f_00;
        FUN_4AC47(i, &x, &y, &a, &b);
        FUN_13913(x - 1, y - 1, g_9924[i]);
        FUN_498CB(x, y, unit, ((struct s_999E *)&g_999E)[i].f_02);
        FUN_49C64(x, y, unit);
    }
    FUN_49897();
    g_305C = g_305C + 1;
    if (g_305C > 3)
        g_305C = 0;
}

void far FUN_44F1A(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_44F2E(void)
{
}

void far FUN_44F33(void)
{
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_44F3E(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_44F71(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_45064(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_450AA(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_45130(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

