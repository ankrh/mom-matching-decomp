/*
 * FUN_6E90E: draws g_C5D4 at (0x45, 0x4B) via FUN_13913, then with FUN_0B250 set to the full screen draws g_C5CE, g_C5D2 (unless g_C5C2 is 5) and g_C5D0 via FUN_13A01 at positions that shift with g_C5C8.
 */
#include "MOM.H"
void far FUN_6E000(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6E3DC(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6E80F(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6E90E(void)
{
    int x;
    int y;

    FUN_13913(0x45, 0x4B, g_C5D4);
    FUN_0B250(0, 0, 0x13F, 0xC7);
    x = 0x42 - (g_C5C8 - 1) * 11;
    y = -(g_C5C8 + 5);
    FUN_13A01(x + 0xFC, y + 0x58, g_C5CE);
    if (g_C5C2 != 5) {
        x = 0x5A - (g_C5C8 - 1) * 15;
        y = 0x4E - (g_C5C8 - 1) * 13;
        FUN_13A01(x + 0xD0, y + 0x3C, g_C5D2);
    }
    x = 0x1E - (g_C5C8 - 1) * 5;
    y = 0x3C - (g_C5C8 - 1) * 10;
    FUN_13A01(x + 0x64, y + 0x78, g_C5D0);
}

void far FUN_6E9EA(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_6EBC1(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_6ED16(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6ED67(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_6EDAF(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6EE2F(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_6F0F9(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F208(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F3F4(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_6F48A(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F66A(void)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F78B(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

