/*
 * FUN_6F78B: draws g_C5D0 and g_C5CA, configures text drawing, draws g_BFBC, and advances g_C5C8.
 * FUN_6F3F4: updates display state, draws the indexed g_511C entry if its index is below 27, and advances g_C5C8 and g_C5BC.
 * FUN_6EDAF: returns 1 if no entries from 1 to g_BD9C-1 have f_03 equal to 1 or occur in g_9CBC's f_12 fields; otherwise returns 0.
 * FUN_6ED67: draws g_C5CE, g_C5D2 unless g_C5C2 is 5, and g_C5D0 at fixed positions.
 * FUN_6ED16: unless g_C5C2 is 5 (then returns 0), draws g_C5D4, calls FUN_15C35, and draws g_C5D2 and g_C5D0.
 * FUN_6E9EA: unless g_C5C2 is 5 (then returns 0), draws g_C5CE, g_C5D2 and g_C5D0 like FUN_6E90E, calls FUN_1291A, then loads the WIZLAB and CONQUEST images for the wizards g_C5C4 and g_C5C2 and, if g_BD9E is 1, the SOUNDFX sound 0x22 or 0x23 picked by g_C5C4's wizard.
 * FUN_6EBC1(mode): unless g_C5C2 is 5 (then returns 0), with mode 1 draws g_C5D4 at (0x45, 0x4B) and g_C5CC at (0xB1, 0x3E); otherwise draws g_C5CC, sets its frame to its FUN_13DA9 count - 1, and draws g_C5CA at (0x42, 0x10) 1 to 4 times by its FUN_13DA9 count (after FUN_13D2C(g_C5CA, 0) for counts 1-3); then draws g_C5D2 and g_C5D0 via FUN_13A01.
 * FUN_6E90E: draws g_C5D4 at (0x45, 0x4B) via FUN_13913, then with FUN_0B250 set to the full screen draws g_C5CE, g_C5D2 (unless g_C5C2 is 5) and g_C5D0 via FUN_13A01 at positions that shift with g_C5C8.
 */
#include "MOM.H"
void far FUN_6E000(int p1, int p2, int p3)
{
    "MAGIC.EXE";
    "JENNY";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6E3DC(void)
{
    " ";
    "WIZLAB";
    "banishes";
    "defeats";
    "Raiders";
    "destroy";
    "fortress";
    ".";
    "CONQUEST";
    "MUSIC";
    "\033";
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

int far FUN_6E9EA(void)
{
    int x;
    int y;
    int sound;

    if (g_C5C2 == 5) {
        return 0;
    }
    FUN_0B250(0, 0, 0x13F, 0xC7);
    x = 0x42 - (g_C5C8 - 1) * 11;
    y = -(g_C5C8 + 5);
    FUN_13A01(x + 0xFC, y + 0x58, g_C5CE);
    x = 0x5A - (g_C5C8 - 1) * 15;
    y = 0x4E - (g_C5C8 - 1) * 13;
    FUN_13A01(x + 0xD0, y + 0x3C, g_C5D2);
    x = 0x1E - (g_C5C8 - 1) * 5;
    y = 0x3C - (g_C5C8 - 1) * 10;
    FUN_13A01(x + 0x64, y + 0x78, g_C5D0);
    FUN_1291A();
    g_C5D4 = FUN_08266("WIZLAB", g_9ECA[g_C5C4].f_00, g_998E);
    g_C5D2 = FUN_08283("CONQUEST", g_9ECA[g_C5C2].f_00 + 0x21, g_998E);
    g_C5CA = FUN_08283("CONQUEST", g_9ECA[g_C5C4].f_00 + 0x12, g_998E);
    g_C5CC = FUN_08283("CONQUEST", 0x10, g_998E);
    g_C5D0 = FUN_08283("CONQUEST", 0x20, g_998E);
    if (g_BD9E == 1) {
        switch (g_9ECA[g_C5C4].f_00) {
        case 2:
        case 9:
        case 11:
        case 13:
            sound = 0x22;
            break;
        default:
            sound = 0x23;
            break;
        }
        g_C5C6 = FUN_08283("SOUNDFX", sound, g_998E);
    }
}

int far FUN_6EBC1(int mode)
{
    int frames;
    int n;

    if (g_C5C2 == 5) {
        return 0;
    }
    frames = FUN_13DBE(g_C5CC);
    n = FUN_13DA9(g_C5CC);
    if (mode == 1) {
        FUN_13913(0x45, 0x4B, g_C5D4);
        FUN_13913(0xB1, 0x3E, g_C5CC);
    } else {
        FUN_13913(0xB1, 0x3E, g_C5CC);
        FUN_13D2C(g_C5CC, n - 1);
        n = FUN_13DA9(g_C5CA);
        switch (n) {
        case 0:
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        case 1:
            FUN_13D2C(g_C5CA, 0);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        case 2:
            FUN_13D2C(g_C5CA, 0);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        case 3:
            FUN_13D2C(g_C5CA, 0);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        }
    }
    FUN_13A01(0xD0, 0x3C, g_C5D2);
    FUN_13A01(0x64, 0x78, g_C5D0);
}

int far FUN_6ED16(void)
{
    if (g_C5C2 == 5) {
        return 0;
    }
    FUN_13913(0x45, 0x4B, g_C5D4);
    FUN_15C35();
    FUN_13A01(0xD0, 0x3C, g_C5D2);
    FUN_13A01(0x64, 0x78, g_C5D0);
}

void far FUN_6ED67(void)
{
    FUN_13A01(0xFC, 0x58, g_C5CE);
    if (g_C5C2 != 5) {
        FUN_13A01(0xD0, 0x3C, g_C5D2);
    }
    FUN_13A01(0x64, 0x78, g_C5D0);
}

int far FUN_6EDAF(void)
{
    int j;
    int n;
    register int i;
    register int count;

    count = 0;
    for (i = 1; i < g_BD9C; i++) {
        if (g_9CC8[i].f_03 == 1) {
            count++;
        } else {
            n = 0;
            for (j = 0; j < g_BD94 && n < 2; j++) {
                if (g_9CBC[j].f_12 == i) {
                    n++;
                }
            }
            if (n > 0) {
                count++;
            }
        }
    }
    if (count == 0) {
        return 1;
    } else {
        return 0;
    }
}

void far FUN_6EE2F(void)
{
    "WIN";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_6F0F9(void)
{
    "Having conquered both the";
    "world of Arcanus and Myrror,";
    "I and only I, remain the one";
    "and true Master of Magic.";
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F208(void)
{
    "LOSE";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F3F4(void)
{
    int x;
    int y;

    FUN_1278A();
    FUN_15C35();
    if (g_C5BC < 27) {
        x = g_511C[g_C5BC].f_00;
        y = g_511C[g_C5BC].f_02;
        FUN_13BBB(g_C5BE, g_C5BA);
        FUN_15AE7(g_C5BA, g_511C[g_C5BC].f_06, g_511C[g_C5BC].f_06);
        FUN_13DFC(x, y, g_511C[g_C5BC].f_04, g_C5BA);
    }
    g_C5C8++;
    g_C5BC++;
}

void far FUN_6F48A(void)
{
    "There are at least ";
    " turns remaining until you may return. Do you wish to resign?";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F66A(void)
{
    " begins casting the Spell Of Return.";
    "VORTEX";
    "CMBTFX";
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6F78B(void)
{
    register int x = 0x33;
    register int y = 0x1c;

    FUN_1278A();
    FUN_1295D();
    FUN_13913(x, y, g_C5D0);
    FUN_13913(x + 8, y + 8, g_C5CA);
    FUN_0C62F(0x10);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C701(0xbe);
    FUN_0E3D1(x + 7, y + 0x72, 0xa5, g_BFBC, 2);
    g_C5C8++;
}

