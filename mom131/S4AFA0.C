/*
 * FUN_4B4E3: calls FUN_4F428(0x2A, 0xA2, 0x31, 0x21, f_11, f_0F, f_10) with bytes f_0F/f_10/f_11 of city g_9CBC[g_C0B8[g_C098]].
 * FUN_4B56E: allocates buffers and loads RELOAD and ARMYLIST resources.
 * FUN_4BDE0: collects indices of cities belonging to g_BD8C and initializes their f_1C when zero.
 * FUN_4BE46: updates the count and copies entries from g_C0B6 into g_C0B8 starting at g_C0C8.
 * FUN_4BE79: creates a click area for each displayed city row and stores its handle in g_C0A0.
 * FUN_4BEE6: sets g_C0C6 to g_C0C8 plus 9, capped at 9 and g_C09C.
 */
#include "MOM.H"
void far FUN_4AFA0(void)
{
    "";
    "O";
    "\033";
    "U";
    "D";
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
    g_C0B6 = FUN_07AD2(200);
    g_C0B8 = FUN_07B09(18);
    g_BFBC = FUN_07B09(80);
    g_BF9E = FUN_07B09(52);
    g_BF9C = FUN_07B09(52);
    g_C086 = FUN_07D1E(g_998E, 0x99);
    g_9514 = FUN_08283("RELOAD", 0x15, g_998E);
    g_950E = FUN_08283("RELOAD", 0x16, g_998E);
    g_9512 = FUN_08283("ARMYLIST", 1, g_998E);
    g_9510 = FUN_08283("ARMYLIST", 2, g_998E);
}

void far FUN_4B622(void)
{
    "The Cities Of ";
    "Name";
    "Race";
    "Pop";
    "Gold";
    "Prd";
    "Producing";
    "Time";
    "GP";
    "MP";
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
    int i;

    g_C09C = 0;
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == g_BD8C) {
            g_C0B6[g_C09C] = i;
            g_C09C++;
            if (g_9CBC[i].f_1C == 0)
                g_9CBC[i].f_1C = 2;
        }
    }
}

void far FUN_4BE46(void)
{
    int i;

    FUN_4BEE6();
    for (i = 0; i < g_C0C6; i++)
        g_C0B8[i] = g_C0B6[i + g_C0C8];
}

void far FUN_4BE79(void)
{
    int i, x;
    int y, x2, y2;

    g_C09E = 0;
    FUN_4BEE6();
    for (i = 0; i < g_C0C6; i++) {
        x = 30;
        y = i * 14 + 26;
        x2 = x + 0x103;
        y2 = y + 8;
        g_C0A0[g_C09E] = FUN_1DCC9(x, y, x2, y2, "", -1);
        g_C09E++;
    }
}

void far FUN_4BEE6(void)
{
    g_C0C6 = g_C0C8 + 9;
    if (g_C0C6 > 9)
        g_C0C6 = 9;
    if (g_C0C6 > g_C09C)
        g_C0C6 = g_C09C;
}

