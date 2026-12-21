/*
 * FUN_6FCAF resets two controls, conditionally creates them, and creates a text control.
 * FUN_6FD69 sets up and draws the surveyor screen.
 * FUN_703E4 draws a map square's terrain name and bonuses, then corruption, a g_9CBC record's name (special >= 300) or the special and its bonus.
 * FUN_70DAA finds the first record at the given coordinates and plane, returning its index plus 300.
 * FUN_70E12 sets color values and configures drawing with fixed arguments.
 * FUN_70E6B calls four setup routines with fixed arguments.
 * FUN_70EA3 checks the four neighboring coordinates for a matching tile.
 */
#include "MOM.H"
void far FUN_6FA80(void)
{
    "\033";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6FCAF(void)
{
    g_9740 = -1000;
    g_973E = -1000;
    FUN_446DA();
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_9740 = FUN_1E187(0, 20, 20, 18, 12, 10, &g_9750, &g_974E, -1);
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_973E = FUN_1E187(251, 21, 1, 1, 58, 30, &g_9744, &g_9742, -1);
    "\x1b";
    g_C130 = FUN_1DB79(263, 181, "", g_9526, "C", -1);
}

void far FUN_6FD69(void)
{
    FUN_0B2A7();
    FUN_1278A();
    FUN_4D7A0(0, 20, 12, 10, &g_BD8A, &g_BD88, g_BD86, g_974C, g_974A, g_BD8C);
    FUN_13913(0, 0, g_9922);
    FUN_4DB9D(251, 21, 58, 30);
    FUN_447D4();
    FUN_493B0();
    FUN_13913(242, 173, g_9522);
    FUN_13913(240, 76, g_9518);
    FUN_13913(240, 173, g_9524);
    FUN_6FE21();
    FUN_D24E0();
}

void far FUN_6FE21(void)
{
    "Surveyor";
    "City Resources";
    "Maximum Pop";
    "Prod Bonus";
    "+";
    "%";
    "Gold Bonus";
    "on water.";
    "on lairs.";
    "on towers.";
    "on magic nodes.";
    "less than 3 squares from any other city.";
    "Cities cannot be built ";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_703E4(int terrain, int special)
{
    FUN_70E12();
    FUN_06637(g_BFBC, "");
    FUN_06637(g_BFBA, "");
    switch (terrain) {
    case 12:
        FUN_0CA11(280, 91, "River");
        FUN_06637(g_BFBC, "2 food");
        FUN_06637(g_BFBA, "+20% gold");
        break;
    case 8:
        FUN_0CA11(280, 91, "River Mouth");
        FUN_06637(g_BFBC, "1/2 food");
        FUN_06637(g_BFBA, "+30% gold");
        break;
    case 1:
        FUN_0CA11(280, 91, "Grasslands");
        FUN_06637(g_BFBC, "1   1/2 food");
        break;
    case 2:
        FUN_0CA11(280, 91, "Forest");
        FUN_06637(g_BFBC, "1/2 food");
        FUN_06637(g_BFBA, "+3% production");
        break;
    case 3:
        FUN_0CA11(280, 91, "Mountain");
        FUN_06637(g_BFBC, "+5% production");
        break;
    case 4:
        FUN_0CA11(280, 91, "Desert");
        FUN_06637(g_BFBC, "+3% production");
        break;
    case 5:
        FUN_0CA11(280, 91, "Swamp");
        FUN_06637(g_BFBC, "1/2 food");
        break;
    case 6:
        FUN_0CA11(280, 91, "Tundra");
        FUN_06637(g_BFBC, "");
        break;
    case 10:
        FUN_0CA11(280, 91, "Hills");
        FUN_06637(g_BFBC, "1/2 food");
        FUN_06637(g_BFBA, "+3% production");
        break;
    case 11:
        FUN_0CA11(280, 91, "Plains");
        FUN_06637(g_BFBC, "1 food");
        break;
    case 0:
        FUN_0CA11(280, 91, "Ocean");
        FUN_06637(g_BFBC, "");
        FUN_06637(g_BFBA, "");
        break;
    case 7:
        FUN_0CA11(280, 91, "Shore");
        FUN_06637(g_BFBC, "1/2 food");
        FUN_06637(g_BFBA, "+10% gold");
        break;
    case 13:
        FUN_0CA11(280, 91, "Volcano");
        FUN_06637(g_BFBC, "");
        break;
    }
    FUN_70E6B();
    if (special == 32 || special > 1000) {
        FUN_06637(g_BFBC, "Corruption");
        FUN_06637(g_BFBA, "");
        if (special > 1000)
            special = special - 1032;
    }
    FUN_0CA11(280, 98, g_BFBC);
    FUN_0CA11(280, 105, g_BFBA);
    FUN_70E12();
    if (special >= 300) {
        special -= 300;
        FUN_06637(g_BFBC, g_0156[g_9CBC[special].f_13]);
        FUN_065FE(g_BFBC, " of");
        FUN_0CA11(280, 114, g_BFBC);
        FUN_08211(g_BFBC, 0, &g_9CBC[special]);
        FUN_0CA11(280, 121, g_BFBC);
        return;
    }
    FUN_06637(g_BFBC, "");
    switch (special) {
    case 4:
        FUN_0CA11(280, 114, "Gold Ore");
        FUN_06637(g_BFBC, "+3 gold");
        break;
    case 3:
        FUN_0CA11(280, 114, "Silver Ore");
        FUN_06637(g_BFBC, "+2 gold");
        break;
    case 5:
        FUN_0CA11(280, 114, "Gems");
        FUN_06637(g_BFBC, "+5 gold");
        break;
    case 6:
        FUN_0CA11(280, 114, "Mithril Ore");
        FUN_06637(g_BFBC, "+1 power");
        break;
    case 7:
        FUN_0CA11(280, 114, "Adamantium Ore");
        FUN_06637(g_BFBC, "+2 power");
        break;
    case 8:
        FUN_0CA11(280, 114, "Quork Crystals");
        FUN_06637(g_BFBC, "+3 power");
        break;
    case 9:
        FUN_0CA11(280, 114, "Crysx Crystals");
        FUN_06637(g_BFBC, "+5 power");
        break;
    case 1:
        FUN_0CA11(280, 114, "Iron Ore");
        FUN_06637(g_BFBC, "Reduces normal unit cost by 5%");
        break;
    case 2:
        FUN_0CA11(280, 114, "Coal");
        FUN_06637(g_BFBC, "Reduces normal unit cost by 10%");
        break;
    case 64:
        FUN_0CA11(280, 114, "Wild Game");
        FUN_06637(g_BFBC, "+2 food");
        break;
    case 128:
        FUN_0CA11(280, 114, "Nightshade");
        FUN_06637(g_BFBC, "Protects city from spells");
        break;
    case 100:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
        FUN_0CA11(280, 114, g_C5DA);
        FUN_70E6B();
        FUN_0CA11(280, 121, g_C5D8);
        FUN_0CA11(280, 128, g_C5D6);
        FUN_70E12();
        break;
    }
    if (special >= 200) {
        FUN_0CA11(280, 114, g_C5DA);
        FUN_70E6B();
        FUN_0CA11(280, 121, g_C5D8);
        FUN_0CA11(280, 128, g_C5D6);
    }
    FUN_70E6B();
    FUN_0E3D1(247, 121, 66, g_BFBC, 2);
}

void far FUN_7090B(void)
{
    "Tower";
    "Cave";
    "Dungeon";
    "Temple";
    "Keep";
    "Lair";
    "Ruins";
    "Unexplored";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0);
}

void far FUN_70B11(void)
{
    "Sorcery Node";
    "Nature Node";
    "Chaos Node";
    "Warped";
    "Guardian Spirit";
    "Magic Spirit";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

int far FUN_70DAA(int x, int y, int plane)
{
    int result = 0;
    int i;

    for (i = 0; i < g_BD94 && result == 0; i++)
        if (g_9CBC[i].f_11 == plane && g_9CBC[i].f_0F == x && g_9CBC[i].f_10 == y)
            result = i + 300;
    return result;
}

void far FUN_70E12(void)
{
    char colors[4];

    colors[0] = 8;
    colors[1] = 0xa1;
    colors[2] = 0xa1;
    FUN_0C6BD(1, colors);
    FUN_0C54E(1, 15, 0, 0);
    FUN_0C62F(0x94);
    FUN_0C662(1);
    FUN_0C63A(1);
}

void far FUN_70E6B(void)
{
    FUN_0C54E(1, 0, 0, 0);
    FUN_0C62F(0x94);
    FUN_0C662(1);
    FUN_0C63A(1);
}

int far FUN_70EA3(int x, int y, int plane)
{
    int nx;
    if (y - 1 > 0 && FUN_EDDC7(x, y - 1, plane) == 1)
        return 1;
    if (y + 1 < 40 && FUN_EDDC7(x, y + 1, plane) == 1)
        return 1;
    nx = (x + 1) % 60;
    if (FUN_EDDC7(nx, y, plane) == 1)
        return 1;
    nx = x - 1;
    if (nx < 0)
        nx = 59;
    if (FUN_EDDC7(nx, y, plane) == 1)
        return 1;
    return 0;
}

