/*
   FUN_B4B90: builds a list of labels, one per player_heroes entry in list[0..count-1] (its name, then
   g_6B4A and the unit_types name), with g_6B4F after them; shows it with FUN_CF89D (at most 6 rows,
   with a flag set when count is over 6), redraws the screen and returns the list entry picked.
   FUN_B4CDD: calls FUN_4A5D0 and FUN_07CC2(g_998E), sets g_CA36 from FUN_07E1C, loads entries
   5, 3, 4 and 0x2A of file g_6B6B into g_CA26, g_CA42, g_CA40 and g_CA30, then calls FUN_0F4C8.
   FUN_B4D64: draws a panel placed by g_CA50, advances g_CA14 mod 8, sets g_CA12 from g_CA18 and
   spell_data[g_CA16].f_1A, prints it twice with g_6B76, then sets wizard_records[0].f_50 and wizard_records[0].f_4E from it and
   draws the bar and the markers at g_CA14 and g_CA18.
   FUN_B4FCD: sets up the panel of FUN_B4D64 for a spell at slot, with a g_CA18 slider (from 3)
   and a g_6B88 button, then redraws it until the button is picked, leaving g_CA12 and wizard_records[0].f_50/f_4E.
   FUN_B518E: loads the same g_998E/g_6B6B data as FUN_B4CDD (without FUN_4A5D0), sets g_CA34
   from FUN_07E1C, fills g_C8FE[0..5] the same way, each passed to FUN_13BBB with g_9454[i], then
   calls FUN_0F4C8.
   FUN_B525C: draws the FUN_B4D64 panel with FUN_923B5(g_CA28), g_CA12 from g_CA18 and g_CA10,
   and wizard_records[0].f_4E reduced by FUN_98189 only when g_CA28 is over 0x13.
   FUN_B54BD: caps the slider range g_CA10 (by wizard_records[0].f_4C, wizard_records[0].f_25C and FUN_9807C past unit
   0x13, else by battle_units[unit].f_40), runs the FUN_B525C panel until its button is picked, and
   returns g_CA12.
   FUN_B57C8: allocates g_C23C/g_C23A, draws a backdrop sized by num_players, loads g_CA30, g_CA2E,
   g_958E[1..] (from wizard_records[i]), g_95C0/2, g_CA34/6 and g_CB12/4, then counts g_C23A into g_C9FA,
   points g_CA06..g_CA0C at the running sums in g_C23C and clears g_CA1A.
   FUN_B5AE5: draws the FUN_B57C8 screen: the g_CA2E marker at row g_CA2C, a g_958E/g_95C0/
   g_95C2 picture per row 1..num_players-1, up to 3 spell_data names per row from (&g_CA06)[i-1] past
   g_CA1A[i-1], then a g_C7FC caption picked by g_CA4E, g_CA50 and g_CA16 == 0x4C.
   FUN_B5DC0: sets up the FUN_B57C8 screen for spell; with no entries outside g_C9FA[0] shows a
   g_6C2B message, else lets the player pick a name field (scrolling rows with the g_CB14/g_CB12
   buttons via g_CA1A) and runs FUN_B6276 (spell 0x4C) or FUN_B6576 on the pick.
   FUN_B6276: multiplies wizard_records[player].f_50 by 20, rolls it against the spell_data cost of the
   entry at pos of row (via FUN_B207C); on success moves that entry's wizard_records f_482 mark from row
   to player; sets g_CA50 to the result, then animates the FUN_B5AE5 screen for up to 0x36 frames.
   FUN_B6576: like FUN_B6276 (f_50 tripled when other is 0x3D), but on success only clears row's
   f_482 mark; then animates the FUN_B5AE5 screen for up to 0x18 frames, drawing g_CA2E through
   g_CA34 (FUN_17775 by (i - 11) * 10 while under 100) after frame 10, and sets g_CA52.
 */
#include "MOM.H"
int g_C9F4;
int g_C9F6;
char g_C9F8[2];
int g_C9FA[6];
int *g_CA06;
int *g_CA08;
int *g_CA0A;
int *g_CA0C;
char g_CA0E[2];
int g_CA10;
int g_CA12;
int g_CA14;
int g_CA16;
int g_CA18;
int g_CA1A[5];
int g_CA24;
int g_CA26;
int g_CA28;
int g_CA2A;
int g_CA2C;
int g_CA2E;
int g_CA30;
char g_6B4A[5] = " the ";
char g_6B4F[1] = {0};
char g_6B50[27] = "Select a hero to Ressurect";
char g_6B6B[9] = "SPELLSCR";
char g_6B74[2] = "+";
char g_6B76[18] = "Additional Power:";
char g_6B88[2] = "O";
char g_6B8A[7] = "Lilwiz";
char g_6B91[6] = "MAGIC";
char g_6B97[9] = "RESOURCE";
char g_6BA0[19] = "Select a spell to ";
char g_6BB3[10] = "disjunct.";
char g_6BBD[6] = "bind.";
char g_6BC3[29] = "Spell succesfully dispelled.";
char g_6BE0[25] = "Spell succesfully bound.";
char g_6BF9[24] = "Disjunction unsuccesful";
char g_6C11[26] = "Spell Binding unsuccesful";
char g_6C2B[31] = "There are no global spells to ";

int far FUN_B4B90(int count, int *list)
{
    int pick;
    int n;
    int more;
    char *labels[31];
    char (*buf)[40];
    int i;

    buf = FUN_07AD2(0x4D8);
    for (i = 0; i < count; i++) {
        FUN_08211(buf[i], 0, &player_heroes[list[i]]);
        strcat(buf[i], g_6B4A);
        strcat(buf[i], unit_types[list[i]].name);
        labels[i] = buf[i];
    }
    strcpy(buf[i], g_6B4F);
    labels[i] = buf[i];
    if (count > 6) {
        n = 6;
        more = 1;
    } else {
        n = count;
        more = 0;
    }
    pick = FUN_CF89D(n, labels, more, g_6B50);
    FUN_1E9D3();
    FUN_4A5D0();
    FUN_1278A();
    FUN_44927();
    FUN_06DC3();
    FUN_224B9(FUN_44927, 2);
    return list[pick];
}

void far FUN_B4CDD(void)
{
    FUN_4A5D0();
    FUN_07CC2(g_998E);
    g_CA36 = FUN_07E1C(g_998E, 0x28);
    g_CA26 = FUN_08283(g_6B6B, 5, g_998E);
    g_CA42 = FUN_08283(g_6B6B, 3, g_998E);
    g_CA40 = FUN_08283(g_6B6B, 4, g_998E);
    g_CA30 = FUN_08283(g_6B6B, 0x2A, g_998E);
    FUN_0F4C8();
}

void far FUN_B4D64(void)
{
    char text[10];
    char num[10];
    int x;
    int y;

    if (g_CA50 > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = g_CA50 % 6 * 0x16 + 0x15;
    g_CA14 = (g_CA14 + 1) % 8;
    FUN_1295D();
    FUN_921A7(0x10, 0xA);
    FUN_13913(x - 4, y + 1, g_CA26);
    g_CA12 = (g_CA18 - 3L) * ((long)spell_data[g_CA16].cost << 2) / 100;
    strcpy(text, g_6B74);
    itoa(g_CA12, num, 10);
    strcat(text, num);
    FUN_0C62F(0xF6);
    FUN_0C57B(4, 4, 4, 4);
    FUN_0C701(6);
    FUN_0CC63(x + 4, y + 8, g_6B76);
    FUN_0C9DC(x + 0x90, y + 8, text);
    FUN_0C62F(0xFB);
    FUN_0C54E(4, 4, 4, 4);
    FUN_0C701(6);
    FUN_0CC63(x + 4, y + 8, g_6B76);
    FUN_0C9DC(x + 0x90, y + 8, text);
    g_CA12 += spell_data[g_CA16].cost;
    wizard_records[0].casting_cost = g_CA12;
    wizard_records[0].casting_cost_left = g_CA12 - (long)g_CA12 * FUN_98189(0, g_CA16) / 100;
    FUN_13BBB(g_CA40, g_CA36);
    FUN_0B250(x + 8, 0, x + g_CA18 + 8, 0xC7);
    FUN_1530B(x + g_CA14 + 8, y + 0x17, g_CA36);
    FUN_1530B(x + g_CA14 - 0x28, y + 0x17, g_CA36);
    FUN_13913(x + g_CA18 + 5, y + 0x16, g_CA42);
    FUN_0B2A7();
}

void far FUN_B4FCD(int spell, int slot)
{
    int key;
    int done_key;
    int y;
    int x;

    g_CA50 = slot;
    if (slot > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = slot % 6 * 0x16 + 0x15;
    FUN_B4CDD();
    g_CA14 = 0;
    g_CA12 = spell_data[spell].cost;
    g_CA18 = 3;
    g_CA16 = spell;
    FUN_1E9D3();
    FUN_1E2E5(x + 0xC, y + 0x16, 0, 0x6A, 3, 0x67, 0x6A, 7, &g_CA18, g_6B4F, -1);
    done_key = FUN_1DB79(x + 0x7B, y + 0x12, g_6B4F, g_CA30, g_6B88, -1);
    FUN_224B9(FUN_B4D64, 2);
    g_CA4C = 0;
    g_CA12 = (g_CA18 - 3L) * ((long)spell_data[g_CA16].cost << 2) / 100;
    g_CA12 += spell_data[g_CA16].cost;
    wizard_records[0].casting_cost = g_CA12;
    wizard_records[0].casting_cost_left = g_CA12 - (long)g_CA12 * FUN_98189(0, g_CA16) / 100;
    while (g_CA4C == 0) {
        FUN_07246();
        key = FUN_1FC38();
        if (key == done_key) {
            g_CA4C = 1;
        }
        if (g_CA4C == 0) {
            FUN_1278A();
            FUN_B4D64();
            FUN_06DC3();
        }
        FUN_0726C(2);
    }
    FUN_1E9D3();
    FUN_22515();
    ((void (far *)(void))FUN_07CF0)();
}

void far FUN_B518E(void)
{
    int i;

    FUN_07CC2(g_998E);
    g_CA36 = FUN_07E1C(g_998E, 0x28);
    g_CA26 = FUN_08283(g_6B6B, 5, g_998E);
    g_CA42 = FUN_08283(g_6B6B, 3, g_998E);
    g_CA40 = FUN_08283(g_6B6B, 4, g_998E);
    g_CA30 = FUN_08283(g_6B6B, 0x2A, g_998E);
    g_CA34 = FUN_07E1C(g_998E, 0x442);
    for (i = 0; i < 6; i++) {
        g_C8FE[i] = FUN_07E1C(g_998E, 4);
        FUN_13BBB(g_9454[i], g_C8FE[i]);
    }
    FUN_0F4C8();
}

void far FUN_B525C(void)
{
    char text[10];
    char num[10];
    int x;
    int y;

    if (g_CA50 > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = g_CA50 % 6 * 0x16 + 0x15;
    g_CA14 = (g_CA14 + 1) % 8;
    FUN_1295D();
    FUN_923B5(0x10, 0xA, g_CA28);
    FUN_13913(x - 4, y + 1, g_CA26);
    g_CA12 = (g_CA18 - 3L) * g_CA10 / 100;
    strcpy(text, g_6B74);
    itoa(g_CA12, num, 10);
    strcat(text, num);
    FUN_0C62F(0xF6);
    FUN_0C57B(4, 4, 4, 4);
    FUN_0C701(6);
    FUN_0CC63(x + 4, y + 8, g_6B76);
    FUN_0C9DC(x + 0x90, y + 8, text);
    FUN_0C62F(0xFB);
    FUN_0C54E(4, 4, 4, 4);
    FUN_0C701(6);
    FUN_0CC63(x + 4, y + 8, g_6B76);
    FUN_0C9DC(x + 0x90, y + 8, text);
    g_CA12 += spell_data[g_CA16].cost;
    if (g_CA28 > 0x13) {
        wizard_records[0].casting_cost_left = g_CA12 - (long)g_CA12 * FUN_98189(0, g_CA16) / 100;
    } else {
        wizard_records[0].casting_cost_left = g_CA12;
    }
    FUN_13BBB(g_CA40, g_CA36);
    FUN_0B250(x + 8, 0, x + g_CA18 + 8, 0xC7);
    FUN_1530B(x + g_CA14 + 8, y + 0x17, g_CA36);
    FUN_1530B(x + g_CA14 - 0x28, y + 0x17, g_CA36);
    FUN_13913(x + g_CA18 + 5, y + 0x16, g_CA42);
    FUN_0B2A7();
}

int far FUN_B54BD(int spell, int slot, int unit)
{
    int key;
    int done_key;
    int y;
    int x;

    g_CA50 = slot;
    g_CA28 = unit;
    g_CA16 = spell;
    FUN_127E3();
    FUN_1291A();
    if (unit > 0x13) {
        x = FUN_98189(0, g_CA16);
        g_CA10 = spell_data[g_CA16].cost << 2;
        if ((int)(wizard_records[0].combat_skill_left * (x + 100L) / 100) < g_CA10) {
            g_CA10 = wizard_records[0].combat_skill_left * (x + 100L) / 100;
        }
        while (g_CA10 + spell_data[spell].cost
               - (int)((g_CA10 + (long)spell_data[spell].cost) * x / 100) > wizard_records[0].combat_skill_left) {
            g_CA10--;
        }
        x = FUN_84EAD(0);
        if ((int)(wizard_records[0].mana * 10L / x) - FUN_9807C(0, spell, 1) < g_CA10) {
            g_CA10 = (int)(wizard_records[0].mana * 10L / x) - FUN_9807C(0, spell, 1);
        }
    } else {
        g_CA10 = battle_units[unit].mana - spell_data[g_CA16].cost;
        if (spell_data[g_CA16].cost << 2 < g_CA10) {
            g_CA10 = spell_data[g_CA16].cost << 2;
        }
    }
    if (slot > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = slot % 6 * 0x16 + 0x15;
    FUN_B518E();
    g_CA14 = 0;
    g_CA12 = spell_data[spell].cost;
    g_CA18 = 3;
    FUN_1E9D3();
    FUN_1E2E5(x + 0xC, y + 0x16, 0, 0x6A, 3, 0x67, 0x6A, 7, &g_CA18, g_6B4F, -1);
    done_key = FUN_1DB79(x + 0x7B, y + 0x12, g_6B4F, g_CA30, g_6B88, -1);
    FUN_224B9(FUN_B525C, 2);
    g_CA4C = 0;
    while (g_CA4C == 0) {
        FUN_07246();
        key = FUN_1FC38();
        if (key == done_key) {
            g_CA4C = 1;
        }
        if (g_CA4C == 0) {
            FUN_1278A();
            FUN_B525C();
            FUN_06DC3();
        }
        FUN_0726C(2);
    }
    FUN_1E9D3();
    FUN_22515();
    FUN_07CF0(g_998E);
    FUN_F2840();
    return g_CA12;
}

void far FUN_B57C8(int arg)
{
    int i;
    int x;
    int y;
    int j;

    FUN_07AC1();
    FUN_4A5D0();
    FUN_07AAB();
    g_C23C = FUN_07B09(0x120);
    g_C23A = FUN_07B09(0x90);
    FUN_07CC2(g_998E);
    g_CA30 = FUN_08283(g_6B6B, 1, g_998E);
    x = 0x32;
    y = (5 - num_players) * 0x17;
    FUN_1278A();
    FUN_44927();
    FUN_0B250(0, 0, 0x13F, y + (num_players - 2) * 0x2E + 0x38);
    FUN_13A01(x, y, g_CA30);
    FUN_0B250(0, y + (num_players - 2) * 0x2E + 0x38, 0x13F, 0xC7);
    FUN_13A01(x, y + (num_players - 2) * 0x2E - 0x8A, g_CA30);
    if (y > 0) {
        FUN_0BB1E(x, y - 1, x + 0xD0, y - 1, 1);
        FUN_0BB1E(x, y + (num_players - 2) * 0x2E + 0x3E, x + 0xD0,
                  y + (num_players - 2) * 0x2E + 0x3E, 1);
    }
    FUN_1291A();
    FUN_12778();
    FUN_07CF0(g_998E);
    FUN_07CC2(g_998E);
    g_CA2E = FUN_08283(g_6B6B, 7, g_998E);
    FUN_B1A03(arg);
    for (i = 1; i < num_players; i++) {
        g_958E[i] = FUN_08283(g_6B8A, wizard_records[i].portrait * 5 + wizard_records[i].banner, g_998E);
    }
    g_95C0 = FUN_08283(g_6B91, 6, g_998E);
    g_95C2 = FUN_08283(g_6B91, 0x33, g_998E);
    g_CA34 = FUN_07E1C(g_998E, 0x64);
    g_CA36 = FUN_07E1C(g_998E, 0x64);
    g_CB14 = FUN_08283(g_6B97, 0x20, g_998E);
    g_CB12 = FUN_08283(g_6B97, 0x21, g_998E);
    for (j = 0; j < num_players; j++) {
        g_C9FA[j] = 0;
    }
    for (j = 0; j < 0x90; j++) {
        g_C23C[j] = -1;
    }
    FUN_56155();
    for (j = 0; j < g_C238; j++) {
        g_C9FA[g_C23A[j]]++;
    }
    g_CA06 = g_C23C + g_C9FA[0];
    g_CA08 = g_C23C + (g_C9FA[0] + g_C9FA[1]);
    g_CA0A = g_C23C + (g_C9FA[0] + g_C9FA[1] + g_C9FA[2]);
    g_CA0C = g_C23C + (g_C9FA[0] + g_C9FA[1] + g_C9FA[2] + g_C9FA[3]);
    for (j = 0; j < num_players - 1; j++) {
        g_CA1A[j] = 0;
    }
}

void far FUN_B5AE5(void)
{
    int x;
    int y;
    int j;
    int x2;
    int y2;
    char colors[6];
    char name[20];
    int i;

    x = 0x32;
    y = (5 - num_players) * 0x17;
    colors[0] = 0xF6;
    for (j = 1; j < 6; j++) {
        colors[j] = j + 0xB1;
    }
    FUN_1295D();
    if (g_CA2C > 0 && (num_players - 1) * 3 >= g_CA2C) {
        FUN_13913(x + 0x49, y + (g_CA2C - 1) * 0xD + (g_CA2C - 1) / 3 * 7 + 0x10, g_CA2E);
    }
    for (i = 1; i < num_players; i++) {
        x2 = x + 8;
        y2 = y + (i - 1) * 0x2E + 0xE;
        if ((wizard_records[0].contacted[i] == 1 && wizard_fortresses[i].active == 1) || g_C9FA[i] > 0) {
            FUN_13913(x2, y2, g_958E[i]);
        } else if (wizard_fortresses[i].active == 1) {
            FUN_13913(x2, y2, g_95C0);
        } else {
            FUN_13913(x2 - 1, y2 - 1, g_95C2);
        }
        if (g_C9FA[i] != 0) {
            x2 = x + 0x4C;
            y2 = y + (i - 1) * 0x2E + 0x12;
            for (j = 0; j < 3; j++) {
                if (g_C9FA[i] <= j + g_CA1A[i - 1]) {
                    break;
                }
                ((void (far *)(int, int, int, int))FUN_0DE88)(2, 1, 0, 0);
                FUN_0C701(0xBA);
                FUN_08211(name, 0, &spell_data[(&g_CA06)[i - 1][j + g_CA1A[i - 1]]]);
                FUN_0CC63(x2, y2 + j * 0xD, name);
            }
        }
    }
    FUN_0C6BD(4, colors);
    if (g_CA4E == 1) {
        strcpy(g_C7FC, g_6BA0);
        strcat(g_C7FC, g_CA16 != 0x4C ? g_6BB3 : g_6BBD);
    } else if (g_CA50 == 1) {
        strcpy(g_C7FC, g_CA16 != 0x4C ? g_6BC3 : g_6BE0);
        if (g_CA52 == 1) {
            FUN_13913(x + 0x49, y + (g_CA2C - 1) * 0xD + (g_CA2C - 1) / 3 * 7 + 0x10, g_CA2E);
        }
    } else {
        strcpy(g_C7FC, g_CA16 != 0x4C ? g_6BF9 : g_6C11);
    }
    FUN_0CA11(x + 0x69, y + 3, g_C7FC);
}

int far FUN_B5DC0(int spell, int player)
{
    int key;
    int pos;
    int x;
    int y;
    int picked;
    int row;
    int x2;
    int y2;
    int down[4];
    int up[4];
    int fields[12];
    int i;

    x = 0x32;
    y = (5 - num_players) * 0x17;
    g_CA4E = 1;
    g_CA52 = 0;
    g_CA16 = spell;
    FUN_B57C8(spell);
    if (g_C238 - g_C9FA[0] <= 0) {
        strcpy(g_C7FC, g_6C2B);
        strcat(g_C7FC, spell != 0x4C ? g_6BB3 : g_6BBD);
        FUN_CF636(g_C7FC);
        picked = -1;
        row = -1;
    } else {
        FUN_224B9(FUN_B5AE5, 2);
        FUN_1E9D3();
        for (i = 0; i < (num_players - 1) * 3; i++) {
            x2 = x + 0x4A;
            y2 = y + i % 3 * 0xD + i / 3 * 0x2E + 0x10;
            fields[i] = FUN_1DCC9(x2, y2, x2 + 0x78, y2 + 0xD, g_6B4F, -1);
        }
        for (i = 0; i < num_players - 1; i++) {
            if (g_CA1A[i] > 0) {
                down[i] = FUN_1DB79(x + 0x3D, y + i * 0x2E + 0x13, g_6B4F, g_CB14, g_6B4F, -1);
            } else {
                down[i] = -1000;
            }
            if (g_CA1A[i] + 3 < g_C9FA[i + 1]) {
                up[i] = FUN_1DB79(x + 0x3D, y + i * 0x2E + 0x2B, g_6B4F, g_CB12, g_6B4F, -1);
            } else {
                up[i] = -1000;
            }
        }
        g_CA4C = 0;
        while (g_CA4C == 0) {
            key = FUN_1FC38();
            g_CA2C = FUN_1BDB9();
            if ((g_CA2C - 1) % 3 >= g_C9FA[(g_CA2C - 1) / 3 + 1]) {
                g_CA2C = 0;
            }
            for (i = 0; i < (num_players - 1) * 3; i++) {
                if (fields[i] == key && g_CA2C != 0) {
                    FUN_071FF();
                    picked = (&g_CA06)[i / 3][i % 3 + g_CA1A[i / 3]];
                    row = i / 3 + 1;
                    pos = i;
                    g_CA4C = 1;
                }
            }
            for (i = 0; i < num_players - 1; i++) {
                if (down[i] == key && g_CA1A[i] > 0) {
                    FUN_0722B();
                    g_CA1A[i]--;
                }
                if (up[i] == key && g_CA1A[i] + 3 < g_C9FA[i + 1]) {
                    FUN_0722B();
                    g_CA1A[i]++;
                }
            }
            FUN_1E9D3();
            for (i = 0; i < (num_players - 1) * 3; i++) {
                x2 = x + 0x4A;
                y2 = y + i % 3 * 0xD + i / 3 * 0x2E + 0x10;
                fields[i] = FUN_1DCC9(x2, y2, x2 + 0x78, y2 + 0xD, g_6B4F, -1);
            }
            for (i = 0; i < num_players - 1; i++) {
                if (g_CA1A[i] > 0) {
                    down[i] = FUN_1DB79(x + 0x3D, y + i * 0x2E + 0x13, g_6B4F, g_CB14, g_6B4F, -1);
                } else {
                    down[i] = -1000;
                }
                if (g_CA1A[i] + 3 < g_C9FA[i + 1]) {
                    up[i] = FUN_1DB79(x + 0x3D, y + i * 0x2E + 0x2B, g_6B4F, g_CB12, g_6B4F, -1);
                } else {
                    up[i] = -1000;
                }
            }
            if (g_CA4C == 0) {
                FUN_1278A();
                FUN_B5AE5();
                FUN_06DC3();
            }
        }
    }
    FUN_1E9D3();
    fields[0] = FUN_1DCC9(0, 0, 0x13F, 0xC7, g_6B4F, -1);
    if (picked > -1) {
        if (spell != 0x4C) {
            FUN_B6576(pos, player, spell, row);
        } else {
            FUN_B6276(pos, player, spell, row);
        }
    }
    FUN_B16CC();
    FUN_07CF0(g_998E);
    FUN_07AB6();
}
void far FUN_B6276(int pos, int player, int other, int row)
{
    int flag;
    signed char *p;
    int x;
    int x2;
    int y;
    int y2;
    int x3;
    int key;
    int spell;
    char name[20];
    int i;
    int n;

    x = 0x32;
    y = (5 - num_players) * 0x17;
    FUN_0F31B(9, 10);
    spell = (&g_CA06)[row - 1][pos % 3 + g_CA1A[row - 1]];
    wizard_records[player].casting_cost *= 0x14;
    flag = 0;
    n = spell_data[spell].cost + wizard_records[player].casting_cost;
    n = wizard_records[player].casting_cost * 250L / n;
    n = FUN_B207C(n, row, spell_data[other].realm);
    if (FUN_0FFA8(0xFA) <= n) {
        flag = 1;
        p = wizard_records[row].enchantments;
        p[spell_data[spell].f_20.w] = 0;
        p = wizard_records[player].enchantments;
        p[spell_data[spell].f_20.w] = player + 1;
    }
    g_CA50 = flag;
    x2 = x + 0x49;
    y2 = y + pos * 0xD + pos / 3 * 7 + 0x10;
    FUN_08211(name, 0, &spell_data[spell]);
    n = strlen(name);
    n = n * 5 / 2;
    x3 = x2 + n - 0x12;
    key = 0;
    for (i = 0; i < 0x36 && key == 0; i++) {
        key = FUN_1FC38();
        FUN_07246();
        FUN_1278A();
        FUN_B5AE5();
        if (i > 0x17) {
            g_CA4E = 0;
        }
        if (flag == 1) {
            FUN_13176(0x7E, 0xC, g_CA36);
            if (i > 0x17 && i < 0x24) {
                g_CA52 = 1;
                ((void (far *)(int, int, int, int))FUN_0DE88)(2, 1, 0, 0);
                FUN_0D8F9(3, 2, name, g_CA36);
                FUN_15AE7(g_CA36, 100 - (i - 0x17) * 8, 100);
                FUN_152D2(x2 + (i - 0x17) * n * 8 / 100, y2, g_CA36);
            }
        }
        FUN_0B2A7();
        if (i < 0x24) {
            FUN_13913(x3, y2 - 1, g_9130);
        } else {
            FUN_13A01(x3 - x3 / 12 * (i - 0x23), y2, g_9130);
        }
        FUN_06DC3();
        FUN_0726C(2);
    }
    if (flag == 1) {
        g_CA52 = 1;
    }
    FUN_1BF7E();
}

void far FUN_B6576(int pos, int player, int other, int row)
{
    int flag;
    signed char *p;
    int x;
    int x2;
    int y;
    int y2;
    int key;
    int spell;
    int i;
    int n;

    x = 0x32;
    y = (5 - num_players) * 0x17;
    spell = (&g_CA06)[row - 1][pos % 3 + g_CA1A[row - 1]];
    if (other == 0x3D) {
        wizard_records[player].casting_cost *= 3;
    }
    flag = 0;
    n = spell_data[spell].cost + wizard_records[player].casting_cost;
    n = wizard_records[player].casting_cost * 250L / n;
    n = FUN_B207C(n, row, spell_data[other].realm);
    if (FUN_0FFA8(0xFA) <= n) {
        flag = 1;
        p = wizard_records[row].enchantments;
        p[spell_data[spell].f_20.w] = 0;
    }
    g_CA50 = flag;
    x2 = x + 0x49;
    y2 = y + pos * 0xD + pos / 3 * 7 + 0x10;
    key = 0;
    for (i = 0; i < 0x18 && key == 0; i++) {
        key = FUN_1FC38();
        FUN_07246();
        FUN_1278A();
        FUN_B5AE5();
        if (i > 10) {
            g_CA4E = 0;
        }
        if (flag == 1 && i > 10) {
            FUN_13BBB(g_CA2E, g_CA34);
            if ((i - 11) * 10 < 100) {
                FUN_17775(g_CA34, (i - 11) * 10);
            }
            FUN_152D2(x2, y2, g_CA34);
        }
        FUN_13913(x2 - 4, y2 - 0xC, g_9130);
        FUN_06DC3();
        FUN_0726C(2);
    }
    g_CA52 = 1;
    FUN_1BF7E();
}

