/*
 * FUN_4D970 clamps g_974A, wraps g_974C, and conditionally sets g_BD8A.
 */
#include "MOM.H"
void far FUN_4D7A0(int p1, int p2, int p3, int p4, int * p5, int * p6, int p7, int p8, int p9, int p10)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4D970(void)
{
    if (g_974A + 10 >= 40)
        g_974A = 30;
    if (g_974C >= 60)
        g_974C = g_974C - 60;
    if (g_974C < 0)
        g_974C = g_974C + 60;
    if (g_974A < 0)
        g_974A = 0;
    if (g_BD8A == 0 && g_974C > 49)
        g_BD8A = 60;
}

void far FUN_4D9C7(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4D9D7(void)
{
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_4D9E2(void)
{
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_4D9ED(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4DA0B(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4DB8C(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4DB9D(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_4DCE7(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16);
}

void far FUN_4E10C(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_4E247(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_4E310(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4E3F2(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4E426(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

