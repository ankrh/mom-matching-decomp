/*
 * FUN_4A5FE: at screen position (58, 30) calls FUN_4DB8C, gets a map position from FUN_4E61C
 *   for (g_BD8A + 6) % 60, g_BD88 + 5, and draws it with FUN_D37D3 on plane g_BD86 with g_C086.
 */
#include "MOM.H"
void far FUN_4A5D0(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_4A5E7(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_4A5FE(void)
{
    int a;
    int b;
    int x;
    int y;

    x = 58;
    y = 30;
    FUN_4DB8C(x, y);
    FUN_4E61C(&a, &b, (g_BD8A + 6) % 60, g_BD88 + 5, x, y);
    FUN_D37D3(a, b, g_BD86, g_C086, x, y, 0, 0, 0);
}

void far FUN_4A662(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4AB36(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4AB89(void)
{
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_4AB94(void)
{
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_4AB9F(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_4AC47(int p1, int * p2, int * p3, int * p4, int * p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4AC99(int p1)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4AEA5(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

