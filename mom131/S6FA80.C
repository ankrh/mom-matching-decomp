/*
 * FUN_6FCAF resets two controls, conditionally creates them, and creates a text control.
 * FUN_6FD69 sets up and draws the surveyor screen.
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

void far FUN_703E4(void)
{
    "River";
    "2 food";
    "+20% gold";
    "River Mouth";
    "1/2 food";
    "+30% gold";
    "Grasslands";
    "1   1/2 food";
    "Forest";
    "+3% production";
    "Mountain";
    "+5% production";
    "Desert";
    "Swamp";
    "Tundra";
    "Hills";
    "Plains";
    "1 food";
    "Ocean";
    "Shore";
    "+10% gold";
    "Volcano";
    "Corruption";
    " of";
    "Gold Ore";
    "+3 gold";
    "Silver Ore";
    "+2 gold";
    "Gems";
    "+5 gold";
    "Mithril Ore";
    "+1 power";
    "Adamantium Ore";
    "+2 power";
    "Quork Crystals";
    "+3 power";
    "Crysx Crystals";
    "+5 power";
    "Iron Ore";
    "Reduces normal unit cost by 5%";
    "Coal";
    "Reduces normal unit cost by 10%";
    "Wild Game";
    "+2 food";
    "Nightshade";
    "Protects city from spells";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0);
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

