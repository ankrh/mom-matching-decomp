/*
 * FUN_939B3: calls FUN_1295D, then draws g_C96E at (0x95, 0x85), g_C968 at (0x45, 0x4B) after FUN_13D92 on it, g_C96A at (0xBE, 0xA0) via FUN_13913, and g_C96C at (0x84, -3) via FUN_13A01.
 * FUN_93A17: fills the 320x200 screen with color 0.
 * FUN_93A35: loads Wizlab graphics, displays an initial image, and prepares graphics handles.
 * FUN_944E5: clears and fills sixteen description buffers for two pairs of spell rows.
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

void far FUN_94AA1(void)
{
    "Casting Cost:";
    " (";
    " turn)";
    " turns)";
    "Research Cost:";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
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

