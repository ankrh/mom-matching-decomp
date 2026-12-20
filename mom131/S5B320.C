/*
 * FUN_5BC07: allocates the segment's buffers (g_BFBC, g_BFBA, g_BF9E, g_BF9C, g_BFA0) and calls FUN_07D1E(g_998E, 1).
 * FUN_5BC64: calculates the bounds of a grid cell from its index.
 */
#include "MOM.H"
void far FUN_5B320(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_5B593(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_5B9BC(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_5BC07(void)
{
    int r;

    g_BFBC = FUN_07AD2(100);
    g_BFBA = FUN_07B09(100);
    g_BF9E = FUN_07B09(52);
    g_BF9C = FUN_07B09(52);
    g_BFA0 = FUN_07B09(52);
    r = FUN_07D1E(g_998E, 1);
}

void far FUN_5BC64(int n, int *x1, int *y1, int *x2, int *y2)
{
    int x, y;
    x = 30;
    y = 50;
    *x1 = x + (n % 5) * 20 + 6;
    *y1 = y + (n / 5) * 24 + 53;
    *x2 = *x1 + 17;
    *y2 = *y1 + 15;
}

void far FUN_5BCC9(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_5BE73(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_5BEBE(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_5C048(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

