/*
   FUN_41D4C allocates six buffers and stores their addresses in globals.
   FUN_41D9F allocates g_C002 from g_998E (30) and, if g_BFF8's entry g_C02C is at least 100, calls FUN_6A2D5(entry - 100, 1).
 */
#include "MOM.H"
void far FUN_418B0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_41D4C(void)
{
    g_BFBC = FUN_07AD2(0x50);
    g_BFF6 = FUN_07B09(0x5F0);
    g_BFF4 = FUN_07B09(0x6E);
    g_BFF8 = FUN_07B09(0x28);
    g_C012 = FUN_07B09(0x32);
    g_BFF2 = FUN_07B09(0xC8);
}

void far FUN_41D9F(void)
{
    int n;

    g_C002 = FUN_07D1E(g_998E, 30);
    if (((int *)g_BFF8)[g_C02C] >= 100) {
        n = ((int *)g_BFF8)[g_C02C] - 100;
        FUN_6A2D5(n, 1);
    }
}

void far FUN_41DEC(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_41F9F(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_41FAE(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_422A0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_424B4(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_42A30(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_42BB1(int p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_42C28(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_42CB8(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

