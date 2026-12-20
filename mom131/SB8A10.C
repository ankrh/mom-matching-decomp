/*
   FUN_B90A3: calls FUN_15F2C(0) and FUN_1278A, runs FUN_15C35 FUN_15F16() + 1 times, then draws g_C7FC
   (passing an extra argument, 2) and "Spell of Mastery" centred at x 0xA0 (FUN_0CA11) and increments g_C480.
 */
#include "MOM.H"
void far FUN_B8A10(void)
{
    "spellose";
    " has cast the";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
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

