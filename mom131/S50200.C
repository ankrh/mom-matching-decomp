/* FUN_50AB2 resets interface handles and creates controls for the current view.
 */
#include "MOM.H"
int far FUN_50200(int p1, int * p2, int * p3, int * p4, int * p5, int * p6, char * p7)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_50AB2(void)
{
    g_9740 = -1000;
    g_973E = -1000;
    g_C04C = -1000;
    g_C04A = -1000;
    g_C048 = -1000;
    g_C046 = -1000;
    FUN_446DA();
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_9740 = FUN_1E187(0, 20, 20, 18, 12, 10, &g_9750, &g_974E, -1);
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_973E = FUN_1E187(251, 21, 1, 1, 58, 30, &g_9744, &g_9742, -1);
    g_C174 = FUN_1DB79(263, 181, "", g_9526, "C", -1);
}

void far FUN_50B84(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

int far FUN_50C2C(int p1, int p2, int * p3, int * p4)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_50CC9(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_50CFA(void)
{
    "Select a";
    " friendly unit ";
    " friendly group ";
    "n enemy unit ";
    "n enemy group ";
    " space ";
    " friendly city ";
    "n enemy city ";
    " magic node ";
    "as the target for ";
    " \002";
    "\001 spell.";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_50DB3(void)
{
    __emit__(PAD16, PAD16, PAD16);
}

void far FUN_50DE8(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_50DFF(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_50E16(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_50E2D(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_50E44(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_50E5B(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_50F0A(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_512D5(void)
{
    "Casting";
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

