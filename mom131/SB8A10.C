/*
   FUN_B8A10: loads "spellose" entries 0x1C and 0x1D and entries p1, p1 + 0xE and g_9ECA[0].f_4C4 + 0x1E,
   draws the first, puts the casting wizard g_CA56's name + " has cast the" into g_C7FC and sets g_CA34 = FUN_07E1C(g_998E, 900).
   FUN_B90A3: calls FUN_15F2C(0) and FUN_1278A, runs FUN_15C35 FUN_15F16() + 1 times, then draws g_C7FC
   (passing an extra argument, 2) and "Spell of Mastery" centred at x 0xA0 (FUN_0CA11) and increments g_C480.
 */
#include "MOM.H"
void far FUN_B8A10(int p1)
{
    g_CA26 = FUN_08266("spellose", 0x1C, g_998E);
    g_C96A = FUN_08283("spellose", g_9ECA[0].f_4C4 + 0x1E, g_998E);
    FUN_138DC(g_CA26);
    FUN_0F818();
    FUN_1278A();
    FUN_13913(0, 0, g_CA26);
    FUN_1291A();
    FUN_06637(g_C7FC, g_9ECA[g_CA56].f_01);
    FUN_065FE(g_C7FC, " has cast the");
    g_CA5A = FUN_08266("spellose", 0x1D, g_998E);
    g_CA58 = FUN_08283("spellose", p1, g_998E);
    g_C968 = FUN_08283("spellose", p1 + 0xE, g_998E);
    g_CA34 = FUN_07E1C(g_998E, 0x384);
}

void far FUN_B8AF2(void)
{
    "Spell of Mastery";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_B8F98(void)
{
    "music";
    "MAGIC.EXE";
    "JENNY";
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_B90A3(void)
{
    int i;
    int n;

    n = FUN_15F16();
    n = n + 1;
    FUN_15F2C(0);
    FUN_1278A();
    for (i = 0; i < n; i++)
        FUN_15C35();
    FUN_0C62F(0);
    FUN_0C5D5(5, 5, 0, 0);
    ((int (far *)(int, int, char *, int))FUN_0CA11)(0xA0, 0xA0, g_C7FC, 2);
    FUN_0CA11(0xA0, 0xB4, "Spell of Mastery");
    g_C480++;
}

void far FUN_B9123(int p1)
{
    " has started casting the";
    "spellscr";
    "\033";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_B931A(void)
{
    "wizlab";
    "splmastr";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_B93AB(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_B94AC(int p1)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_B970E(void)
{
    "cmbtfx";
    "Monster";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_B97C9(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_B990D(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

