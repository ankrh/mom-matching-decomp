/*
 * FUN_4B4E3: calls FUN_4F428(0x2A, 0xA2, 0x31, 0x21, f_11, f_0F, f_10) with bytes f_0F/f_10/f_11 of city g_9CBC[g_C0B8[g_C098]].
 */
#include "MOM.H"
void far FUN_4AFA0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4B4E3(void)
{
    int a;
    int b;
    int c;

    a = g_9CBC[g_C0B8[g_C098]].f_0F;
    b = g_9CBC[g_C0B8[g_C098]].f_10;
    c = g_9CBC[g_C0B8[g_C098]].f_11;
    FUN_4F428(0x2A, 0xA2, 0x31, 0x21, c, a, b);
}

void far FUN_4B56E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4B622(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4BDE0(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_4BE46(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4BE79(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4BEE6(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0);
}

