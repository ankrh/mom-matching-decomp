/*
 * FUN_0B2A7 resets the bounds to (0, 0) through (319, 199).
 * FUN_0B37E forwards five arguments to FUN_0B3CF with four zero options.
 * FUN_0B3A6 forwards seven arguments to FUN_0B3CF with options 1 and 0.
 */
#include "MOM.H"
void far FUN_0B091(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0B12E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_0B188(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_0B250(int p1, int p2, int p3, int p4)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_0B2A7(void)
{
    g_76DA = 0;
    g_76DE = 319;
    g_76DC = 0;
    g_76E0 = 199;
}

void far FUN_0B2C4(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0B340(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0B37E(int p1, int p2, int p3, int p4, int p5)
{
    FUN_0B3CF(p1, p2, p3, p4, 0, p5, 0, 0, 0);
}

void far FUN_0B3A6(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    FUN_0B3CF(p1, p2, p3, p4, 1, 0, p5, p6, p7);
}

void far FUN_0B3CF(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_0B695(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0B6F6(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_0B76E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0B7E2(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_0B89D(int p1, int p2, int p3, int p4, int p5, ...)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_0B977(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

