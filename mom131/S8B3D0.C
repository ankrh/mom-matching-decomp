/*
 * FUN_8B3D0: allocates this screen's buffers, loads its background into one, and loads the
 *   picture entries of one LBX file into globals (string contents are guesses of the right length).
 * FUN_8B5BD: draws the screen's three columns of entries, each twice (shadow and face) in one of two
 *   color sets, then a total less a percentage, and shows the result (color and string contents
 *   are guesses of the right length; "Total:" is six characters, as the next string's address shows).
 * FUN_8BC18: returns the name of a g_9136 record: for kind 6 one of six by its f_1E value, else one
 *   of ten by its kind (string contents are guesses of the right length).
 * FUN_8BD00: builds a g_9136 record's title in a local buffer: a numbered prefix from a g_C8E8 slot
 *   and its FUN_8BC18 name, then the name of the highest g_C8E8 entry (string contents are guesses
 *   of the right length; ":" is the tail of "Total:", and FUN_8BC18's last name has ten characters,
 *   as this routine's string addresses show).
 * FUN_8C045: returns a g_9136 record's total: a base from a ten-entry table by the bit position of
 *   g_C8F8, plus each used g_C8E8 slot's g_C8CA word (doubled for entries below 0x21 at position 6),
 *   or 20 times its g_912C f_1A by its f_2C for entry 0x41 (table values are guesses).
 * FUN_8C142: clears g_C8C0 and fills it with the g_912C numbers (row * 40 + column + 1) of the
 *   g_A12E cells that hold 2 and whose g_912C f_18 is neither 1 nor 5, counting them in g_C926.
 * FUN_8C1E5: creates the screen's controls: one from g_C8CE, ten picture buttons (g_C8C2's
 *   picture for the bit position of g_C8F8, else g_C8C4's) and three more, then one per used entry
 *   of the three columns into g_C8D4 (-1000 for an empty entry); the string content is a guess of
 *   the right length, and FUN_8BD00's " " separator is four spaces, as its address shows.
 * FUN_8C445: runs the screen that builds g_9136[0x89] (kind buttons, level arrows, up to four
 *   entries of distinct groups, entry 0x41 picking a city with FUN_8D364) until done, confirming
 *   an empty choice; returns its total less a percentage (its level table, ds:0x5BEC, is a guess).
 * FUN_8CB9C: rebuilds g_9136 record n from the screen's choices: clears it (keeping f_2B and f_2C),
 *   sets f_1E, f_22, its kind f_21 (the bit position of g_C8F8) and a class f_20 by that kind, then
 *   each used g_C8E8 slot's level into f_24-f_2A by its range, or ORs its g_C8CA flags into f_2E.
 * FUN_8CF0D: lists into g_C8C8 the g_C8CA entries allowed for g_C8F8 and costing at most the limit,
 *   entries below 0x21 in columns 0-1 (a -1 between groups, a new column past 16 rows) and the rest,
 *   if the player's g_9F24 value reaches their requirement, in column 2; counts per column in g_C8F0.
 * FUN_8D0D2: draws the screen over FUN_8B5BD's: a title, scroll arrows, up to 28 g_912C names from
 *   g_C8C0 (from g_C8CC on) in two columns of 14 with the g_C8DE entry highlighted, and a marker and
 *   label beside that entry (string contents are guesses; the title and the label are seven
 *   characters, and FUN_8C1E5's button string one, as FUN_8D364's string addresses show).
 * FUN_8D364: runs the screen's city list (scroll arrows, 28 entry controls, a done button) until a
 *   city is picked, then four choice buttons beside it into g_9136[0x89].f_2C; returns the
 *   g_912C number picked, or 0 if done (the arrow strings are guesses of one character).
 * FUN_8D69B: unless n is -1, marks g_913A[n], loads record n of an LBX file (0x38 bytes; the name is
 *   a guess), doubles its f_27 and copies it into g_9136[0x88]; then returns FUN_8D70B(0x88).
 * FUN_8D70B: copies g_9136 record n into the first of the 0x84 records whose f_22 is not positive;
 *   returns that record's number, or -1 if there is none.
 * FUN_8D76F: builds a random g_9136[0x88] record: a random kind (g_C8F8) and f_1E from a ten-entry
 *   range table, then random g_C8CA entries of distinct groups into g_C8E8 until the count limit,
 *   the budget (700-1600 if 0) or 50 tries is passed (it reads the kind before setting it; table
 *   values are guesses).
 * FUN_8D987: up to 50 times picks a random LBX record (1-250) not marked in g_913A, within the
 *   five limits, fitting the mode (1: byte 0x37 not positive, 2: nonzero) and the budget (f_22 from
 *   half to all of it, unless 0); if none, builds one with FUN_8D76F; returns FUN_8D69B's result.
 */
#include "MOM.H"

void far FUN_8B3D0(void)
{
    int i;
    int entry;

    g_C8CA = FUN_07AD2(0x7DA);
    g_C8C8 = FUN_07B09(0x6C);
    g_C8C6 = FUN_07B09(0x6C);
    g_C8C4 = FUN_07B09(0x14);
    g_C8DA = FUN_07B09(0x14);
    g_C8CE = FUN_07B09(0x10);
    g_C8D4 = FUN_07B09(0x6C);
    g_C8C2 = FUN_07B09(0x14);
    g_C8C0 = FUN_07B09(0x78);
    FUN_08C3F("MAPBACK", 0, g_C8CA, 0, 0x43, 0x1E);
    entry = FUN_08266("BACKGRND", 0xD, g_998E);
    FUN_1278A();
    FUN_13913(0, 0, entry);
    FUN_1291A();
    FUN_12778();
    g_C8E4 = FUN_08266("BACKGRND", 0x18, g_998E);
    for (i = 0; i < 0x10; i++) {
        g_C8CE[i] = i % 4 + 0xB1;
    }
    for (i = 0; i < 10; i++) {
        g_C8C4[i] = FUN_08283("BACKGRND", i + 0xE, g_998E);
    }
    for (i = 0; i < 10; i++) {
        g_C8C2[i] = FUN_08283("BACKGRND", i + 0x19, g_998E);
    }
    g_CA42 = FUN_08283("BACKGRND", 0x23, g_998E);
    g_CA40 = FUN_08283("BACKGRND", 0x24, g_998E);
    g_C8BE = FUN_08283("BACKGRND", 0x25, g_998E);
    for (i = 0; i < 4; i++) {
        g_C8B6[i] = FUN_08283("BACKGRND", i + 0x26, g_998E);
    }
    g_C8DC = FUN_07E1C(g_998E, 0x1E);
    g_C8E0 = 0;
    g_C8F8 = 1;
}

char g_5BCC[4] = { 0xB1, 0xB2, 0xB3, 0xB4 };
void far FUN_8B5BD(void)
{
    int row;
    int k;
    int y;
    int x;
    char colors_on[4] = { 0xB5, 0xB6, 0xB7, 0xB8 };
    char colors_off[4] = { 0xB9, 0xBA, 0xBB, 0xBC };
    int percent;
    int total;
    register int j;
    register int base;

    FUN_1295D();
    for (row = 0; row < 3; row++) {
        base = 0;
        for (k = 0; k < row; k++) {
            base += g_C8F0[k];
        }
        if (g_C8C8[base] == -1 && row != 2) {
            y = 0x24;
        } else {
            y = 0x29;
        }
        x = row * 0x55 + 10;
        if (row == 2) {
            x += 0x11;
        }
        for (j = 0; j < g_C8F0[row]; j++) {
            if (g_C8C8[j + base] == -1) {
                y += 3;
                continue;
            }
            if (g_C8C6[j + base] == 1) {
                FUN_0C62F(0x12);
                FUN_0C6BD(3, colors_on);
                FUN_0C57B(3, 0xF, 0, 0);
                if (g_C8C8[j + base] == 0x41) {
                    k = FUN_0C863(x, y, (struct s_938C far *)&g_912C[g_9136[0x89].f_2B]);
                    k = FUN_0CC63(k, y, " +");
                    FUN_0C96B(k, y, g_9136[0x89].f_2C);
                } else if (row != 2) {
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = 0;
                    FUN_0C9DC(x + 10, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                    FUN_0CC63(x + 0xE, y, g_C8CA + g_C8C8[j + base] * 0x1E + 4);
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = ' ';
                } else {
                    FUN_0CC63(x, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                }
                FUN_0C62F(0x10);
                FUN_0C6BD(3, colors_on);
                FUN_0C54E(3, 0xF, 0, 0);
                if (g_C8C8[j + base] == 0x41) {
                    k = FUN_0C863(x, y, (struct s_938C far *)&g_912C[g_9136[0x89].f_2B]);
                    k = FUN_0CC63(k, y, " +");
                    FUN_0C96B(k, y, g_9136[0x89].f_2C);
                } else if (row != 2) {
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = 0;
                    FUN_0C9DC(x + 10, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                    FUN_0CC63(x + 0xE, y, g_C8CA + g_C8C8[j + base] * 0x1E + 4);
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = ' ';
                } else {
                    FUN_0CC63(x, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                }
            } else {
                FUN_0C62F(0x12);
                FUN_0C6BD(3, colors_off);
                FUN_0C57B(3, 0xF, 0, 0);
                if (row != 2) {
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = 0;
                    FUN_0C9DC(x + 10, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                    FUN_0CC63(x + 0xE, y, g_C8CA + g_C8C8[j + base] * 0x1E + 4);
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = ' ';
                } else {
                    FUN_0CC63(x, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                }
                FUN_0C62F(0x10);
                FUN_0C6BD(3, colors_off);
                FUN_0C54E(3, 0xF, 0, 0);
                if (row != 2) {
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = 0;
                    FUN_0C9DC(x + 10, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                    FUN_0CC63(x + 0xE, y, g_C8CA + g_C8C8[j + base] * 0x1E + 4);
                    (g_C8CA + g_C8C8[j + base] * 0x1E)[3] = ' ';
                } else {
                    FUN_0CC63(x, y, g_C8CA + g_C8C8[j + base] * 0x1E);
                }
            }
            y += 0xB;
        }
    }
    FUN_0C6BD(3, g_5BCC);
    FUN_0C54E(3, 0xF, 4, 4);
    FUN_0C62F(0x11);
    x = FUN_0CC63(0xC6, 0xB9, "Total:");
    percent = FUN_98189(0, 0xCF);
    total = g_C8F6;
    total -= (long)total * percent / 100;
    x = FUN_0C96B(x - 1, 0xB9, total);
    FUN_61AD4(0x89, g_C8DC);
    FUN_152D2(5, 4, g_C8DC);
    FUN_61E5C();
}

char *far FUN_8BC18(int n)
{
    char *kinds[10];
    char *levels[6];
    int i;
    int value;

    levels[0] = "Level1";
    levels[1] = "Lev2";
    levels[2] = "Level";
    levels[3] = "Level 04";
    levels[4] = "Lev5";
    levels[5] = "Le6";
    kinds[0] = "Kind0";
    kinds[1] = "Kin1";
    kinds[2] = "Ki2";
    kinds[3] = "Ki3";
    kinds[4] = "Kind4";
    kinds[5] = "Kin5";
    kinds[6] = "Kin6";
    kinds[7] = "Kind07";
    kinds[8] = "Kind 8 nam";
    kinds[9] = "Kind 9 nam";
    value = g_9136[n].f_1E;
    if (g_9136[n].f_21 == 6) {
        if (value <= 0x4D) {
            i = 0;
        } else if (value <= 0x53) {
            i = 1;
        } else if (value <= 0x59) {
            i = 2;
        } else if (value <= 0x5D) {
            i = 3;
        } else if (value <= 0x64) {
            i = 4;
        } else {
            i = 5;
        }
        return levels[i];
    } else {
        return kinds[g_9136[n].f_21];
    }
}

char *far FUN_8BD00(int n)
{
    int count;
    int best;
    int slots[4];
    int found;
    char number[10];
    char text[30];
    char *names[7];
    char name[20];
    register int i;

    names[0] = "Name 0 a";
    names[1] = "Name 1 b";
    names[2] = "Name 2c";
    names[3] = "Name 3 d";
    names[4] = "Name4";
    names[5] = "Name5";
    names[6] = "Name 6 abc";
    i = g_C8F8;
    count = 0;
    while (i > 1) {
        count++;
        i = i >> 1;
    }
    for (i = 0; i < 4; i++) {
        slots[i] = g_C8E8[i];
    }
    found = 0;
    for (i = 0; i < 4; i++) {
        if (slots[i] > -1 && slots[i] < 6 && count < 6) {
            FUN_06637(text, "L");
            FUN_05CD0(slots[i] + 1, number, 10);
            FUN_065FE(text, number);
            FUN_065FE(text, ":");
            FUN_065FE(text, FUN_8BC18(n));
            slots[i] = -2;
            found = 1;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (slots[i] > 5 && slots[i] < 12 && count > 6) {
            FUN_06637(text, "L");
            FUN_05CD0(slots[i] - 5, number, 10);
            FUN_065FE(text, number);
            FUN_065FE(text, ":");
            FUN_065FE(text, FUN_8BC18(n));
            slots[i] = -2;
            found = 1;
            break;
        }
    }
    if (found != 1) {
        if (count == 6) {
        } else {
        }
        FUN_06637(text, FUN_8BC18(n));
    }
    best = -1;
    for (i = 0; i < 4; i++) {
        if (slots[i] > best) {
            best = slots[i];
        }
    }
    if (best > -1) {
        FUN_065FE(text, "    ");
        if (best >= 0x21) {
            if (best == 0x41) {
                FUN_08211(name, 0, &g_912C[g_9136[n].f_2B]);
                FUN_065FE(text, name);
                if (FUN_06699(text) < 0x1A) {
                    FUN_065FE(text, " +");
                    FUN_05CD0(g_9136[n].f_2C, number, 10);
                    FUN_065FE(text, number);
                }
            } else {
                FUN_065FE(text, g_C8CA + best * 0x1E);
            }
        } else {
            FUN_065FE(text, names[(g_C8CA + best * 0x1E)[0x16]]);
        }
    }
    if (found == 1 && FUN_06699(text) > 0x1A) {
        for (i = 0; i < 3; i++) {
            FUN_1014C(0, (int *)text, 1, 0x1E);
        }
    }
    return text;
}
int far FUN_8C045(int n)
{
    int level;
    int count;
    int base[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    register int i;
    register int total;

    level = g_C8F8;
    count = 0;
    while (level > 1) {
        count++;
        level = level >> 1;
    }
    total = base[count];
    for (i = 0; i < 4; i++) {
        if (g_C8E8[i] > -1) {
            if (g_C8E8[i] == 0x41) {
                total += g_912C[g_9136[n].f_2B].f_1A * g_9136[n].f_2C * 20;
            } else if (count == 6 && g_C8E8[i] < 0x21) {
                total += *(int *)(g_C8CA + g_C8E8[i] * 0x1E + 0x14) * 2;
            } else {
                total += *(int *)(g_C8CA + g_C8E8[i] * 0x1E + 0x14);
            }
        }
    }
    return total;
}

void far FUN_8C142(void)
{
    int col;
    int unused;
    unsigned char entry;
    register int i;

    g_C926 = 0;
    for (i = 0; i < 0x5C; i++) {
        g_C8C0[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        for (col = 0; col < 40; col++) {
            unused = 0;
            entry = i * 40 + col + 1;
            if (g_A12E[i][col] == 2 && g_912C[entry].f_18 != 1 && g_912C[entry].f_18 != 5) {
                g_C8C0[g_C926] = entry;
                g_C926++;
            }
        }
    }
}


void far FUN_8C1E5(void)
{
    int i;
    int k;
    int base;
    int x;
    register int row;
    register int y;

    FUN_1E9D3();
    FUN_0C6BD(1, g_5BCC);
    /* called with four arguments; MOM.H's prototype, which another file uses, has three */
    ((void (far *)(int, int, int, int))FUN_0DE88)(1, 0xF, 4, 4);
    FUN_0C701(0x11);
    g_C8D2 = FUN_1D008(0x1E, 0xD, 0x76, g_C7FC, 0x1A, 0, 0, 0, g_C8CE, "", -1);
    for (i = 0; i < 10; i++) {
        if ((1 << i) == g_C8F8) {
            g_C8DA[i] = FUN_1DB79(i % 5 * 0x21 + 0x9C, i / 5 * 0xF + 3, "", g_C8C2[i], "", -1);
        } else {
            g_C8DA[i] = FUN_1DB79(i % 5 * 0x21 + 0x9C, i / 5 * 0xF + 3, "", g_C8C4[i], "", -1);
        }
    }
    g_C8D8 = FUN_1DB79(0x119, 0xB4, "", g_C8E4, "\x1B", -1);
    g_C8D0 = FUN_1DB79(4, 0x18, "", g_CA42, "", -1);
    g_C8D6 = FUN_1DB79(0x11, 0x18, "", g_CA40, "", -1);
    for (row = 0; row < 3; row++) {
        base = 0;
        for (k = 0; k < row; k++) {
            base += g_C8F0[k];
        }
        if (g_C8C8[base] == -1 && row != 2) {
            y = 0x24;
        } else {
            y = 0x29;
        }
        x = row * 0x55 + 10;
        if (row == 2) {
            x += 0x11;
        }
        for (i = 0; i < g_C8F0[row]; i++) {
            if (g_C8C8[i + base] == -1) {
                g_C8D4[i + base] = -1000;
                y += 3;
                continue;
            }
            if (row != 2) {
                g_C8D4[i + base] = FUN_1DCC9(x, y - 2, x + 0x4E, y + 7, "", -1);
            } else {
                g_C8D4[i + base] = FUN_1DCC9(x, y - 2, x + 0x62, y + 7, "", -1);
            }
            y += 0xB;
        }
    }
}

int far FUN_8C445(int player, int full)
{
    int limit;
    int i;
    int group;
    int input;
    int done;
    int named;
    int toggled;
    int percent;
    int j;
    int count;
    char text[150];
    int levels[10][2] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
                          { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    register int k;

    FUN_10272(&g_9136[0x89], 0x32);
    if (full != 0) {
        limit = 10000;
    } else {
        limit = 200;
    }
    g_C8E2 = 0;
    count = 0;
    g_C8F8 = 1;
    named = 0;
    FUN_8B3D0();
    FUN_8CF0D(player, limit);
    FUN_224B9(0x25, 0x398, 2);
    g_C8E6 = 0;
    for (k = 0; k < 4; k++) {
        g_C8E8[k] = -2;
    }
    g_9C8E = 3;
    done = 0;
    for (j = 0; j < 0x36; j++) {
        g_C8C6[j] = 0;
    }
    g_C8F6 = FUN_8C045(0x89);
    /* called with three arguments; MOM.H's prototype, which FUN_8BD00 uses, has two */
    ((void (far *)(char *, char *, int))FUN_06637)(g_C7FC, FUN_8BD00(0x89), 0);
    FUN_8CB9C(0x89);
    FUN_8C1E5();
again:
    while (done == 0) {
        input = FUN_1FC38();
        if (input == g_C8D8) {
            done = 1;
        }
        for (i = 0; i < g_C8F0[0] + g_C8F0[1] + g_C8F0[2]; i++) {
            if (g_C8D4[i] != input) {
                continue;
            }
            if ((g_C8CA + g_C8C8[i] * 0x1E)[0x16] != 9) {
                group = (g_C8CA + g_C8C8[i] * 0x1E)[0x16];
                for (j = 0; (g_C8CA + g_C8C8[j] * 0x1E)[0x16] != group; j++) {
                }
                for (; (g_C8CA + g_C8C8[j] * 0x1E)[0x16] == group; j++) {
                    if (i == j) {
                        continue;
                    }
                    if (g_C8C6[j] > 0) {
                        g_C8E6--;
                        for (k = 0; k < 4; k++) {
                            if (g_C8E8[k] == g_C8C8[j]) {
                                g_9136[0x89].f_2E = g_9136[0x89].f_2E
                                    ^ *(long *)(g_C8CA + g_C8C8[j] * 0x1E + 0x1A);
                                FUN_1014C(k, g_C8E8, 2, 4);
                                g_C8E8[3] = -2;
                            }
                        }
                    }
                    g_C8C6[j] = 0;
                }
            }
            for (k = 0; k < 4; k++) {
                if (g_C8E8[k] == g_C8C8[i]) {
                    g_9136[0x89].f_2E = g_9136[0x89].f_2E
                        ^ *(long *)(g_C8CA + g_C8C8[i] * 0x1E + 0x1A);
                    FUN_1014C(k, g_C8E8, 2, 4);
                    g_C8E8[3] = -2;
                    g_C8E6--;
                    g_C8C6[i] = 1 - g_C8C6[i];
                    toggled = 1;
                }
            }
            if (g_C8E6 == 4) {
                FUN_1E9D3();
                FUN_08C3F("Cities:", 0, text, 0, 1, 0x96);
                FUN_CF636(text);
            } else if (toggled == 1) {
            } else if (g_C8C8[i] == 0x41) {
                FUN_8C142();
                j = (unsigned char)FUN_8D364();
                if (j > 0) {
                    g_9136[0x89].f_2B = j;
                    g_C8E0 = 1;
                    g_C8E8[g_C8E6] = g_C8C8[i];
                    g_C8E6++;
                    g_C8C6[i] = 1 - g_C8C6[i];
                } else {
                    g_9136[0x89].f_2C = 0;
                    g_9136[0x89].f_2B = 0;
                    g_C8E0 = 0;
                }
                FUN_224B9(0x25, 0x398, 2);
            } else {
                g_C8E8[g_C8E6] = g_C8C8[i];
                g_C8E6++;
                g_C8C6[i] = 1 - g_C8C6[i];
            }
            toggled = 0;
            g_C8F6 = FUN_8C045(0x89);
        }
        for (i = 0; i < 10; i++) {
            if (g_C8DA[i] != input) {
                continue;
            }
            g_C8F8 = 1 << i;
            j = g_C8F8;
            count = 0;
            while (j > 1) {
                count++;
                j = j >> 1;
            }
            g_C8E2 = levels[count][0];
            g_9136[0x89].f_1E = g_C8E2;
            FUN_8CF0D(player, limit);
            for (j = 0; j < g_C8F0[0] + g_C8F0[1] + g_C8F0[2]; j++) {
                g_C8C6[j] = 0;
                for (k = 0; k < 4; k++) {
                    if (g_C8C8[j] == g_C8E8[k]) {
                        g_C8E8[k] += 100;
                        g_C8C6[j] = 1;
                    }
                }
            }
            for (k = 0; k < 4; k++) {
                if (g_C8E8[k] < 100) {
                    if (g_C8E8[k] > -1) {
                        if (g_C8E8[k] == 0x41) {
                            g_9136[0x89].f_2C = 0;
                            g_9136[0x89].f_2B = 0;
                        }
                        g_9136[0x89].f_2E = g_9136[0x89].f_2E
                            ^ *(long *)(g_C8CA + g_C8E8[k] * 0x1E + 0x1A);
                        FUN_1014C(k, g_C8E8, 2, 4);
                        k--;
                        g_C8E8[3] = -2;
                        g_C8E6--;
                    }
                } else {
                    g_C8E8[k] -= 100;
                }
            }
            g_C8F6 = FUN_8C045(0x89);
            break;
        }
        if (input == g_C8D2) {
            named = 1;
        }
        if (input == g_C8D0) {
            g_C8E2--;
            if (levels[count][0] > g_C8E2) {
                g_C8E2 = g_C8E2 + levels[count][1];
            }
        }
        if (input == g_C8D6) {
            g_C8E2++;
            if (levels[count][0] + levels[count][1] == g_C8E2) {
                g_C8E2 = levels[count][0];
            }
        }
        FUN_8C1E5();
        FUN_8CB9C(0x89);
        if (named == 0) {
            ((void (far *)(char *, char *, int))FUN_06637)(g_C7FC, FUN_8BD00(0x89), 0);
        }
        if (done == 0) {
            FUN_1278A();
            FUN_8B5BD();
            FUN_1FCFF();
            FUN_06DC3();
            g_9C8E = 0;
        }
    }
    percent = FUN_98189(0, 0xCF);
    g_C8F6 -= (long)g_C8F6 * percent / 100;
    if (g_C8E6 == 0) {
        FUN_08C3F("Cities:", 0, text, 1, 1, 0x96);
        done = FUN_CF300(text);
        g_C8F6 = 0;
        if (done == 0) {
            goto again;
        }
    }
    FUN_1E9D3();
    return g_C8F6;
}
void far FUN_8CB9C(register int n)
{
    int count;
    int f2B;
    int f2C;
    int i;

    f2B = g_9136[n].f_2B;
    f2C = g_9136[n].f_2C;
    FUN_10272(&g_9136[n], 0x32);
    /* called with the record first; MOM.H's prototype, which FUN_8BD00 uses, takes it last */
    ((void (far *)(struct s_9136 far *, char *, int))FUN_08211)(&g_9136[n], g_C7FC, 0);
    g_9136[n].f_2B = f2B;
    g_9136[n].f_2C = f2C;
    i = g_C8F8;
    count = 0;
    while (i > 1) {
        count++;
        i = i >> 1;
    }
    g_9136[n].f_1E = g_C8E2;
    g_9136[n].f_21 = count;
    g_9136[n].f_22 = g_C8F6;
    switch (count) {
    case 0:
    case 1:
    case 2:
        g_9136[n].f_20 = 1;
        break;
    case 3:
        g_9136[n].f_20 = 2;
        break;
    case 4:
    case 5:
        g_9136[n].f_20 = 4;
        break;
    case 6:
        g_9136[n].f_20 = 6;
        break;
    case 7:
    case 8:
    case 9:
        g_9136[n].f_20 = 5;
        break;
    }
    for (i = 0; i < 4; i++) {
        if (g_C8E8[i] > -1) {
            if (g_C8E8[i] < 6) {
                g_9136[n].f_24 = g_C8E8[i] + 1;
            } else if (g_C8E8[i] < 0xC) {
                g_9136[n].f_26 = g_C8E8[i] - 5;
            } else if (g_C8E8[i] < 0xF) {
                g_9136[n].f_25 = g_C8E8[i] - 0xB;
            } else if (g_C8E8[i] < 0x13) {
                g_9136[n].f_27 = (g_C8E8[i] - 0xE) * 2;
            } else if (g_C8E8[i] < 0x19) {
                g_9136[n].f_28 = g_C8E8[i] - 0x12;
            } else if (g_C8E8[i] < 0x1D) {
                g_9136[n].f_29 = (g_C8E8[i] - 0x18) * 5;
            } else if (g_C8E8[i] < 0x21) {
                g_9136[n].f_2A = g_C8E8[i] - 0x1C;
            } else {
                g_9136[n].f_2E = g_9136[n].f_2E | *(long *)(g_C8CA + g_C8E8[i] * 0x1E + 0x1A);
            }
        }
    }
    if (count == 8) {
        g_9136[n].f_26 += 1;
    }
    if (count == 9) {
        g_9136[n].f_26 += 2;
    }
}

int far FUN_8CF0D(int player, int limit)
{
    int group;
    int mark;
    register int col;
    register int count;
    register int i;

    count = 0;
    mark = 0;
    col = 0;
    for (i = 0; i < 3; i++) {
        g_C8F0[i] = 0;
    }
    for (i = 0; i < 0x21; i++) {
        if ((*(int *)(g_C8CA + i * 0x1E + 0x12) & g_C8F8) > 0
            && *(int *)(g_C8CA + i * 0x1E + 0x14) <= limit) {
            if (count != 0 && (g_C8CA + i * 0x1E)[0x16] != group) {
                g_C8C8[count] = -1;
                mark = count;
                g_C8F0[col] = g_C8F0[col] + 1;
                count++;
            }
            group = (g_C8CA + i * 0x1E)[0x16];
            g_C8F0[col] = g_C8F0[col] + 1;
            if (g_C8F0[col] > 0x11 && g_C8C8[count - 1] == -1) {
                count--;
                g_C8F0[col] = g_C8F0[col] - 1;
            }
            if (g_C8F0[col] > 0x10) {
                g_C8F0[col + 1] = g_C8F0[col] - mark;
                g_C8F0[col] = mark;
                col++;
            }
            g_C8C8[count] = i;
            count++;
        }
    }
    col = 2;
    for (i = 0x21; i < 0x42; i++) {
        if ((*(int *)(g_C8CA + i * 0x1E + 0x12) & g_C8F8) > 0
            && ((int *)((char *)g_9F24 + player * 0x4C8))[(g_C8CA + i * 0x1E)[0x17]]
                >= (g_C8CA + i * 0x1E)[0x18]
            && *(int *)(g_C8CA + i * 0x1E + 0x14) <= limit) {
            g_C8C8[count] = i;
            g_C8F0[col] = g_C8F0[col] + 1;
            count++;
        }
    }
    return count;
}

void far FUN_8D0D2(void)
{
    int top;
    int col;
    int row;
    char colors[5];
    char colors_sel[5];
    register int i;
    register int left;

    left = 0x1C;
    top = 0xC;
    FUN_8B5BD();
    FUN_13D92(g_C8E4);
    FUN_13913(0x119, 0xB4, g_C8E4);
    FUN_13913(left, top, g_946E);
    colors[0] = 0x13;
    colors[1] = 0xB1;
    colors[2] = 0xB2;
    colors[3] = 0xB3;
    colors[4] = 0xB3;
    FUN_0C62F(0);
    FUN_0C701(0x13);
    FUN_0C6BD(4, colors);
    /* called with two arguments; MOM.H's prototype, which another file uses, has four */
    ((void (far *)(int, int))FUN_0C5D5)(4, 0xF);
    FUN_08C3F("Cities:", 0, g_C7FC, 2, 1, 0x96);
    FUN_0CA11(0xA0, 2, g_C7FC);
    for (i = 1; i < 5; i++) {
        colors[i] = 0x27;
    }
    for (i = 1; i < 5; i++) {
        colors_sel[i] = 0xA6;
    }
    if (g_C8CC > 0) {
        FUN_13913(left + 0xD, top + 4, g_946A);
    }
    if (g_C8CC + 0x1C < g_C926) {
        FUN_13913(left + 0x102, top + 4, g_9468);
    }
    for (i = 0; i < 0x1C && i + g_C8CC < g_C926; i++) {
        if (g_C8DE == i) {
            FUN_0C62F(0xBA);
            FUN_0C6BD(3, colors_sel);
        } else {
            FUN_0C62F(0xC0);
            FUN_0C6BD(3, colors);
        }
        /* called with two arguments; MOM.H's prototype, which FUN_8B5BD uses, has four */
        ((void (far *)(int, int))FUN_0C54E)(3, 0xF);
        FUN_0C863(left + i / 14 * 0x82 + 0x1E, top + i % 14 * 10 + 7,
                  (struct s_938C far *)&g_912C[(unsigned char)g_C8C0[i + g_C8CC]]);
    }
    if (g_C8DE < 0) {
        return;
    }
    if (g_C8DE > 0xD) {
        row = g_C8DE - 0xD;
        col = 1;
    } else {
        row = g_C8DE;
        col = 0;
    }
    if (row > 0xB) {
        row = 0xB;
    }
    if (g_C8DE == 0) {
        row = 1;
    }
    FUN_13913(left + 0x9B - col * 0x8C, top + row * 10 - 4, g_C8BE);
    FUN_0C62F(0xC0);
    FUN_0C6BD(3, colors);
    ((void (far *)(int, int))FUN_0C54E)(3, 0xF);
    FUN_0CA11(left + 0xCC - col * 0x8C, top + row * 10 + 1, "Select:");
}

char far FUN_8D364(void)
{
    int result;
    int input;
    int ok;
    int k;
    int left;
    int top;
    int up;
    int down;
    int ctrls[0x1C];
    char saved[30];
    register int i;
    register int done;

    FUN_06637(saved, g_C7FC);
    left = 0x1C;
    top = 0xC;
    FUN_138DC(g_946E);
    FUN_0F280();
    g_C8DE = -1;
    FUN_1E9D3();
    g_C8CC = 0;
    FUN_224B9(0x52, 0x398, 2);
    ok = FUN_1DCC9(0xBB, 0xA8, 0xCD, 0xC7, (char *)-1, -1);
    up = FUN_1DCC9(left + 0x103, top + 2, left + 0x110, top + 0xF, "\x18", -1);
    down = FUN_1DCC9(left + 0xD, top + 2, left + 0x1A, top + 0xE, "\x19", -1);
    ((void (far *)(int, int))FUN_0C54E)(3, 0xF);
    for (i = 0; i < 0x1C; i++) {
        ctrls[i] = FUN_1DCC9(left + i / 14 * 0x82 + 0x1C, top + i % 14 * 10 + 7,
                             left + i / 14 * 0x82 + 0x85, top + i % 14 * 10 + 0x10, "", -1);
    }
    done = 0;
    while (done == 0) {
        input = FUN_1FC38();
        if (input == ok) {
            result = 0;
            done = 1;
        }
        if (input == up && g_C8CC + 0x1C < g_C926) {
            g_C8CC += 0x1C;
        }
        if (input == down && g_C8CC > 0) {
            g_C8CC -= 0x1C;
        }
        for (i = 0; i < 0x1C; i++) {
            if (ctrls[i] == input && (unsigned char)g_C8C0[i + g_C8CC] > 0) {
                result = (unsigned char)g_C8C0[i + g_C8CC];
                g_C8DE = i;
                g_9136[0x89].f_2C = 0;
                FUN_1E9D3();
                if (i > 0xD) {
                    done = 1;
                    i = i - 0xE;
                    if (i > 10) {
                        i = 10;
                    }
                } else {
                    done = 0;
                    if (i > 0xB) {
                        i = 0xB;
                    }
                }
                for (k = 0; k < 4; k++) {
                    ctrls[k] = FUN_1DB79(left + 0x9E - done * 0x8C + k * 0x17,
                                         top + done * 10 + i * 10 + 0xB, "", g_C8B6[k], "", -1);
                }
                i = g_C926;
                while (g_9136[0x89].f_2C == 0) {
                    input = FUN_1FC38();
                    for (k = 0; k < 4; k++) {
                        if (ctrls[k] == input) {
                            g_9136[0x89].f_2C = k + 1;
                        }
                    }
                    if (g_9136[0x89].f_2C == 0) {
                        FUN_1278A();
                        FUN_8D0D2();
                        FUN_06DC3();
                    }
                }
                done = 1;
                break;
            }
        }
        if (done == 0) {
            FUN_1278A();
            FUN_8D0D2();
            FUN_06DC3();
        }
    }
    FUN_06637(g_C7FC, saved);
    return result;
}

int far FUN_8D69B(int n)
{
    char record[0x38];
    int result;

    if (n != -1) {
        g_913A[n] = 1;
        FUN_08C3F("BUILDDAT", 0, record, n, 1, 0x38);
        ((struct s_9136 *)record)->f_27 *= 2;
        FUN_10336(&g_9136[0x88], (void far *)record, 0x32);
    }
    result = FUN_8D70B(0x88);
    return result;
}
int far FUN_8D70B(int n)
{
    register int i;
    register int result;

    result = -1;
    for (i = 0; i < 0x84; i++) {
        if (g_9136[i].f_22 <= 0) {
            FUN_10336(&g_9136[i], &g_9136[n], 0x32);
            result = i;
            break;
        }
    }
    return result;
}

void far FUN_8D76F(int mode, int budget)
{
    int kind;
    int maxcost;
    int pick;
    int more;
    int maxcount;
    int tries;
    int ranges[10][2] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
                          { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    register int i;
    register int count;

    count = 0;
    g_C8F6 = 0;
    for (i = 0; i < 4; i++) {
        g_C8E8[i] = -2;
    }
    if (budget == 0) {
        budget = FUN_0FFA8(10) * 100 + 700;
    }
    if (mode == 1) {
        maxcost = 200;
        maxcount = 2;
    } else {
        maxcost = 20000;
        if (kind < 2 || kind == 4 || kind == 5) {
            maxcount = 4;
        } else {
            maxcount = 3;
        }
    }
    kind = FUN_0FFA8(10) - 1;
    g_C8F8 = 1 << kind;
    g_C8E2 = ranges[kind][0] + FUN_0FFA8(ranges[kind][1]) - 1;
    g_9136[0x88].f_2B = 0;
    g_9136[0x88].f_2C = 0;
    g_9136[0x88].f_21 = kind;
    g_9136[0x88].f_1E = g_C8E2;
    g_C8CA = FUN_07AD2(0x7DA);
    FUN_08C3F("MAPBACK", 0, g_C8CA, 0, 0x43, 0x1E);
    more = 1;
    tries = 0;
    while (more) {
        tries++;
        pick = FUN_0FFA8(0x21) - 1;
        if ((*(int *)(g_C8CA + pick * 0x1E + 0x12) & g_C8F8) > 0
            && *(int *)(g_C8CA + pick * 0x1E + 0x14) <= maxcost) {
            for (i = 0; i < count; i++) {
                if ((g_C8CA + pick * 0x1E)[0x16] == (g_C8CA + g_C8E8[i] * 0x1E)[0x16]) {
                    pick = -1;
                    break;
                }
            }
            if (pick >= 0) {
                g_C8E8[count] = pick;
                g_C8F6 = FUN_8C045(0x88);
                FUN_06637(g_C7FC, FUN_8BD00(0x88));
                FUN_8CB9C(0x88);
                count++;
            }
        }
        if (count > 0) {
            if (count == maxcount) {
                more = 0;
            }
            if (g_C8F6 > budget) {
                more = 0;
            }
            if (tries > 50) {
                more = 0;
            }
        }
    }
}

int far FUN_8D987(int mode, int *limits, int budget)
{
    char record[0x38];
    int tries;
    register int pick;
    register int i;

    pick = -1;
    tries = 0;
    while (pick == -1 && tries < 50) {
        tries++;
        pick = FUN_0FFA8(0xFA) - 1;
        FUN_08C3F("BUILDDAT", 0, record, pick, 1, 0x38);
        if (g_913A[pick] == 1) {
            pick = -1;
        }
        for (i = 0; i < 5; i++) {
            if (record[0x32 + i] > limits[i]) {
                pick = -1;
            }
        }
        if (mode == 1 && record[0x37] > 0) {
            pick = -1;
        }
        if (mode == 2 && record[0x37] == 0) {
            pick = -1;
        }
        if ((((struct s_9136 *)record)->f_22 > budget || budget / 2 > ((struct s_9136 *)record)->f_22)
            && budget != 0) {
            pick = -1;
        }
    }
    if (pick == -1) {
        FUN_8D76F(mode, budget);
    }
    pick = FUN_8D69B(pick);
    return pick;
}

