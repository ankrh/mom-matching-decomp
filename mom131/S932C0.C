/*
 * FUN_939B3: calls FUN_1295D, then draws g_C96E at (0x95, 0x85), g_C968 at (0x45, 0x4B) after FUN_13D92 on it, g_C96A at (0xBE, 0xA0) via FUN_13913, and g_C96C at (0x84, -3) via FUN_13A01.
 * FUN_93A17: fills the 320x200 screen with color 0.
 * FUN_93A35: loads Wizlab graphics, displays an initial image, and prepares graphics handles.
 * FUN_944E5: clears and fills sixteen description buffers for two pairs of spell rows.
 * FUN_94AA1: draws spell page n's spells: each name (highlighted if it is the one being researched), its casting cost and turns (n < g_9448) or research cost and turns, and its g_C928 description, then the page title centred at 0x42 (mode 1) or 0x3A.
 * FUN_9545B: updates the selected spell's cost and optionally refreshes the display when its status is 2.
 */
#include "MOM.H"
void far FUN_932C0(void)
{
    "book";
    "scroll";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_93854(void)
{
    "Choose a new spell to research";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_939B3(void)
{
    FUN_1295D();
    FUN_13913(0x95, 0x85, g_C96E);
    FUN_13D92(g_C968);
    FUN_13913(0x45, 0x4B, g_C968);
    FUN_13913(0xBE, 0xA0, g_C96A);
    FUN_13A01(0x84, -3, g_C96C);
}

void far FUN_93A17(void)
{
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
}

void far FUN_93A35(void)
{
    signed char value;
    value = g_9ECA[0].f_4C4;
    g_C968 = FUN_08266("Wizlab", g_9ECA[0].f_00, g_998E);
    FUN_138DC(g_C968);
    g_C96E = FUN_08266("Wizlab", 19, g_998E);
    FUN_1278A();
    FUN_13913(0, 0, g_C96E);
    FUN_1291A();
    FUN_12778();
    g_C96E = FUN_08266("Wizlab", 20, g_998E);
    g_C96A = FUN_08283("Wizlab", value + 14, g_998E);
    g_C96C = FUN_08283("Wizlab", 21, g_998E);
    g_C968 = FUN_08283("Wizlab", g_9ECA[0].f_00, g_998E);
}

void far FUN_93B00(int p1, int p2)
{
    "music";
    "Scroll";
    "SPECFX";
    "SP Cost :";
    "Spellscr";
    "You have mastered the spell of ";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_94275(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_944E5(int start)
{
    register int i, j;
    char buf[110];
    for (i = 0; i < 16; i++)
        FUN_08211(g_C928[i], "", 0);
    for (i = g_C924; i <= g_C924 + 1; i++) {
        if (i >= 0 && i < g_C914) {
            for (j = 0; j < 4; j++) {
                if (j < g_C8FA[i].f_1C) {
                    FUN_08C3F("Desc", 0, buf, FUN_02CC8(g_C8FA[i].f_10[j]), 1, 110);
                    FUN_08211(g_C928[(i - g_C924) * 4 + j], buf, 0);
                } else
                    FUN_08211(g_C928[(i - g_C924) * 4 + j], "", 0);
            }
        } else {
            for (j = 0; j < 4; j++)
                FUN_08211(g_C928[(i - g_C924) * 4 + j], "", 0);
        }
    }
    for (i = start; i <= start + 1; i++) {
        if (i >= 0 && i < g_C914) {
            for (j = 0; j < 4; j++) {
                if (j < g_C8FA[i].f_1C) {
                    FUN_08C3F("Desc", 0, buf, FUN_02CC8(g_C8FA[i].f_10[j]), 1, 110);
                    FUN_08211(g_C928[(i - start + 2) * 4 + j], buf, 0);
                } else
                    FUN_08211(g_C928[(i - start + 2) * 4 + j], "", 0);
            }
        } else {
            for (j = 0; j < 4; j++)
                FUN_08211(g_C928[(i - start + 2) * 4 + j], "", 0);
        }
    }
}

void far FUN_946DC(void)
{
    "hlpentry";
    "\033";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_94AA1(int n, int color, int mode)
{
    register int i;
    int j;
    int cost;
    int turns;
    long research;
    int row;
    char colors[16];
    char text[110];
    char num[20];

    row = n - g_C924;
    if (row < 0)
        row = FUN_02CC8(row) + (row + 2) * 2;
    if (row > 2)
        row = row % 2 + 2;
    colors[0] = 0xB8;
    for (i = 1; i < 16; i++)
        colors[i] = 0xBA;
    FUN_13176(0x81, 0xC8, color);
    for (i = 0; i < g_C8FA[n].f_1C; i++) {
        if (g_C8FA[n].f_10[i] == g_9ECA[0].f_262) {
            for (j = 0; j < 16; j++)
                colors[j] = 0xC6;
            FUN_0C6BD(4, colors);
        } else {
            for (j = 0; j < 16; j++)
                colors[j] = 0xBA;
            if (g_C8FA[n].f_10[i] < 0)
                FUN_0C6BD(7, colors);
            else
                FUN_0C6BD(4, colors);
        }
        FUN_08211(num, 0, &g_912C[FUN_02CC8(g_C8FA[n].f_10[i])]);
        FUN_0D8F9(0, i * 37 + 48, num, color);
        if (g_C8FA[n].f_10[i] == g_9ECA[0].f_262) {
            for (j = 0; j < 16; j++)
                colors[j] = 0xC6;
            FUN_0C6BD(0, colors);
        } else {
            colors[0] = 0xB8;
            colors[1] = 0xB9;
            if (g_C8FA[n].f_10[i] < 0)
                FUN_0C6BD(6, colors);
            else
                FUN_0C6BD(0, colors);
        }
        if (n < g_9448) {
            cost = FUN_9807C(0, FUN_02CC8(g_C8FA[n].f_10[i]), 0);
            if (g_C90A == 0)
                turns = 999;
            else
                turns = (cost + g_C90A - 1) / g_C90A;
            FUN_06637(text, "Casting Cost:");
            FUN_05CD0(cost, num, 10);
            FUN_065FE(text, num);
            FUN_065FE(text, " (");
            FUN_05CD0(turns, num, 10);
            FUN_065FE(text, num);
            if (turns == 1)
                FUN_065FE(text, " turn)");
            else
                FUN_065FE(text, " turns)");
        } else {
            if (g_C8FA[n].f_10[i] == g_9ECA[0].f_262)
                research = g_9ECA[0].f_25A;
            else if (FUN_02CC8(g_C8FA[n].f_10[i]) == 0xD5)
                research = (unsigned)g_9ECA[0].f_22;
            else
                research = g_912C[FUN_02CC8(g_C8FA[n].f_10[i])].f_1C;
            if (g_C90C[g_912C[FUN_02CC8(g_C8FA[n].f_10[i])].f_17] == 0)
                turns = 999;
            else
                turns = (research + g_C90C[g_912C[FUN_02CC8(g_C8FA[n].f_10[i])].f_17] - 1)
                    / g_C90C[g_912C[FUN_02CC8(g_C8FA[n].f_10[i])].f_17];
            FUN_06637(text, "Research Cost:");
            FUN_05D12(research, num, 10);
            FUN_065FE(text, num);
            FUN_065FE(text, " (");
            FUN_05CD0(turns, num, 10);
            FUN_065FE(text, num);
            FUN_065FE(text, turns == 1 ? " turn)" : " turns)");
        }
        FUN_0D8F9(0, i * 37 + 59, text, color);
        if (FUN_02CC8(g_C8FA[n].f_10[i]) > 0) {
            FUN_0C63A(0);
            FUN_0C67A(1);
            FUN_08211(text, 0, g_C928[row * 4 + i]);
            FUN_0EF89(0, i * 37 + 65, 0x80, text, 0, color);
        }
    }
    if (g_C8FA[n].f_1C > 0 || n >= g_9448) {
        colors[0] = 0xB8;
        colors[8] = 0x2E;
        colors[1] = 0x37;
        colors[9] = 0x2E;
        colors[2] = 0x2F;
        colors[10] = 0x2E;
        colors[3] = 0x27;
        colors[11] = 0x2E;
        colors[4] = 0x2E;
        colors[12] = 0x2E;
        colors[5] = 0x2E;
        colors[13] = 0x2E;
        colors[6] = 0x2E;
        colors[14] = 0x2E;
        colors[7] = 0x2E;
        colors[15] = 0x2E;
        FUN_0C6BD(5, colors);
        if (FUN_02CC8(g_C924 - n) == 2 || n == g_C924
            || g_912C[FUN_02CC8(g_C8FA[n].f_10[0])].f_16 != g_912C[FUN_02CC8(g_C8FA[n - 1].f_10[0])].f_16
            || n >= g_9448) {
            if (mode == 1)
                FUN_0DD03(0x42, 0x1E, g_C8FA[n].f_00, color);
            else
                FUN_0DD03(0x3A, 0x1E, g_C8FA[n].f_00, color);
        }
    }
}

void far FUN_95103(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_9545B(int mode)
{
    register int m = mode, spell;
    spell = FUN_02CC8(g_9ECA[0].f_262);
    if (g_9ECA[0].f_264[(spell - 1) / 40][(spell - 1) % 40] == 2) {
        if (m == 1) {
            FUN_1278A();
            FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
            FUN_225C1();
            FUN_127E3();
            FUN_06E70();
        }
        FUN_95103();
        g_9ECA[0].f_25A = g_9ECA[0].f_262 == 0xD5 ? g_9ECA[0].f_22 : g_912C[g_9ECA[0].f_262].f_1C;
        if (m == 1) {
            FUN_06E38();
            FUN_1278A();
            FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
            FUN_225C1();
            FUN_127E3();
            FUN_0F19E(0, -1);
        }
    }
}

