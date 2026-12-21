/*
 * FUN_6FA80 runs the surveyor screen: allocates its buffers, then loops on input (exit/Esc, plane switch, minimap click, map scroll) redrawing until done, and restores the plane.
 * FUN_6FCAF resets two controls, conditionally creates them, and creates a text control.
 * FUN_6FD69 sets up and draws the surveyor screen.
 * FUN_6FE21 draws the surveyor panel for the map square under the mouse: city resources or why a city cannot be built there, then its terrain and special.
 * FUN_703E4 draws a map square's terrain name and bonuses, then corruption, a g_9CBC record's name (special >= 300) or the special and its bonus.
 * FUN_7090B finds a g_9CC0 site with f_03 == 1 and type 0 or > 3 at x, y, plane, copies its site name and its g_019C unit names (or "Unexplored") into g_C5DA/g_C5D8/g_C5D6, and returns its type + 100, or 0.
 * FUN_70B11 finds a g_9CCC magic node at x, y, plane, copies its realm name and its warped/guardian state, or its g_9CC0 site's unit names (or "Unexplored"), into g_C5DA/g_C5D8/g_C5D6, and returns its index + 200, or 0.
 * FUN_70DAA finds the first record at the given coordinates and plane, returning its index plus 300.
 * FUN_70E12 sets color values and configures drawing with fixed arguments.
 * FUN_70E6B calls four setup routines with fixed arguments.
 * FUN_70EA3 checks the four neighboring coordinates for a matching tile.
 */
#include "MOM.H"
char *g_C5D6;
char *g_C5D8;
char *g_C5DA;
void far FUN_6FA80(void)
{
    int ctl2;
    int dx;
    int dy;
    int saved_plane;
    int cancel;
    register int ctl;
    register int done;

    FUN_4D9D7();
    FUN_0C62F(0);
    FUN_22515();
    FUN_224B9(0x2f, 0x2f0, 1);
    saved_plane = g_BD86;
    g_C086 = FUN_07D1E(g_998E, 0x99);
    g_BFBC = FUN_07AD2(100);
    g_BFBA = FUN_07B09(100);
    g_C5DA = FUN_07B09(100);
    g_C5D8 = FUN_07B09(50);
    g_C5D6 = FUN_07B09(50);
    FUN_4E310();
    FUN_4DCE7(g_BD8A, g_BD88, g_BD86);
    FUN_D24E0();
    FUN_4A5FE();
    FUN_1FC82(1);
    FUN_1A147();
    FUN_7B5E4();
    done = 0;
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        FUN_6FCAF();
        cancel = FUN_1DF57("\033");
        ctl = FUN_1FC38();
        ctl2 = FUN_1BDB9();
        if (ctl == g_C130 || ctl == cancel) {
            FUN_071FF();
            g_9990 = 5;
            done = -1;
        }
        if (ctl == g_C072) {
            FUN_071FF();
            FUN_45BD4(g_BD8C, &g_BD8A, &g_BD88, &g_BD86);
            FUN_D24E0();
            FUN_4A5FE();
            FUN_22515();
            FUN_224B9(0x2f, 0x2f0, 1);
        }
        if (ctl == g_973E) {
            FUN_071FF();
            FUN_4E61C(&dx, &dy, (g_BD8A + 6) % 60, g_BD88 + 5, 0x3a, 0x1e);
            g_974C = g_9744 + dx;
            g_974A = g_9742 + dy;
            g_BD8A = g_974C;
            g_BD88 = g_974A;
            FUN_4E4C0(&g_BD8A, &g_BD88, g_974C, g_974A, g_BD86);
            FUN_4A5FE();
            FUN_44F1A();
            FUN_D24E0();
        }
        if (-g_9740 == ctl) {
            g_974C += g_9750 - 6;
            g_974A += g_974E - 5;
            FUN_4D970();
        }
        if (done == 0) {
            FUN_6FD69();
            FUN_06DC3();
            FUN_0726C(1);
        }
    }
    FUN_1E9D3();
    FUN_22515();
    FUN_1A147();
    FUN_0B2A7();
    g_BD86 = saved_plane;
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
    int y;
    int kind;
    int pop;
    int prod;
    int gold;
    int v4, v5, v6, v7, v8, v9, v10, v11;
    register int x;
    register int special;

    x = FUN_187EA();
    y = FUN_187F5();
    FUN_0C54E(4, 0, 0, 0);
    FUN_0C62F(0x94);
    FUN_0CA11(280, 80, "Surveyor");
    if (x < 240 && y > 20) {
        x = (x / 20 + g_BD8A) % 60;
        y = y / 18 + g_BD88 - 1;
        pop = 0;
        prod = 0;
        gold = 0;
        if (g_9CB0[g_BD86][y][x] != 0) {
            FUN_70E12();
            kind = FUN_5BEBE(x, y, g_BD86);
            if (kind == 5) {
                special = FUN_70DAA(x, y, g_BD86);
                if (special > 0)
                    kind = 0;
            }
            switch (kind) {
            case 0:
                FUN_C2746(x, y, g_BD86, &pop, &prod, &gold, &v4, &v5, &v6, &v7, &v8, &v9, &v10, &v11);
                FUN_70E12();
                FUN_0CA11(280, 143, "City Resources");
                FUN_70E6B();
                FUN_0CC63(245, 151, "Maximum Pop");
                FUN_0CA4C(306, 151, pop);
                FUN_0CC63(245, 158, "Prod Bonus");
                FUN_05CD0(prod, g_BFBC, 10);
                FUN_06637(g_BFBA, "+");
                FUN_065FE(g_BFBA, g_BFBC);
                FUN_065FE(g_BFBA, "%");
                FUN_0C9DC(312, 158, g_BFBA);
                FUN_0CC63(245, 165, "Gold Bonus");
                FUN_05CD0(gold, g_BFBC, 10);
                FUN_06637(g_BFBA, "+");
                FUN_065FE(g_BFBA, g_BFBC);
                FUN_065FE(g_BFBA, "%");
                FUN_0C9DC(312, 165, g_BFBA);
                break;
            case 1:
                FUN_06637(g_BFBC, "on water.");
                break;
            case 2:
                FUN_06637(g_BFBC, "on lairs.");
                break;
            case 3:
                FUN_06637(g_BFBC, "on towers.");
                break;
            case 4:
                FUN_06637(g_BFBC, "on magic nodes.");
                break;
            case 5:
                FUN_06637(g_BFBC, "less than 3 squares from any other city.");
                break;
            }
            if (kind > 0) {
                FUN_06637(g_BFBA, "Cities cannot be built ");
                FUN_065FE(g_BFBA, g_BFBC);
                FUN_0E3D1(246, 143, 67, g_BFBA, 0);
            }
        }
        if (g_9CB0[g_BD86][y][x] != 0) {
            special = FUN_70DAA(x, y, g_BD86);
            if (special == 0)
                special = (unsigned char)g_9CB4[g_BD86][y][x] & 0x20;
            else if (g_9CB4[g_BD86][y][x] & 0x20)
                special = special + ((unsigned char)g_9CB4[g_BD86][y][x] & 0x20) + 1000;
            if (special == 0)
                special = g_9CB8[g_BD86][y][x] & 0x0F;
            if (special == 0)
                special = g_9CB8[g_BD86][y][x] & 0x40;
            if (special == 0)
                special = g_9CB8[g_BD86][y][x] & 0x80;
            if (special == 0)
                special = FUN_7090B(x, y, g_BD86);
            if (special == 0)
                special = FUN_70B11(x, y, g_BD86);
            if (FUN_ED62B(x, y, g_BD86) == 1)
                FUN_703E4(2, special);
            else if (FUN_EDAB1(x, y, g_BD86) == 1)
                FUN_703E4(13, special);
            else if (FUN_ED904(x, y, g_BD86) == 1)
                FUN_703E4(3, special);
            else if (FUN_ED8B7(x, y, g_BD86) == 1)
                FUN_703E4(10, special);
            else if (FUN_ED95D(x, y, g_BD86) == 1)
                FUN_703E4(4, special);
            else if (FUN_EDA0F(x, y, g_BD86) == 1)
                FUN_703E4(5, special);
            else if (FUN_EDA5A(x, y, g_BD86) == 1)
                FUN_703E4(1, special);
            else if (FUN_ED9BC(x, y, g_BD86) == 1)
                FUN_703E4(6, special);
            else if (FUN_ECC94(x, y, g_BD86) == 1) {
                if (FUN_70EA3(x, y, g_BD86) == 1)
                    FUN_703E4(8, special);
                else
                    FUN_703E4(12, special);
            } else if (FUN_ED6A5(x, y, g_BD86) == 1) {
                if (FUN_ED71B(x, y, g_BD86) == 1)
                    FUN_703E4(0, special);
                else
                    FUN_703E4(7, special);
            } else if (special == 201)
                FUN_703E4(2, special);
        }
    }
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

int far FUN_7090B(int x, int y, int plane)
{
    register int i;
    register int result;

    result = 0;
    for (i = 0; i < 0x66 && result == 0; i++) {
        if (g_9CC0[i].f_02 == plane && g_9CC0[i].f_03 == 1 &&
            (g_9CC0[i].f_04 == 0 || g_9CC0[i].f_04 > 3) &&
            g_9CC0[i].f_00 == x && g_9CC0[i].f_01 == y) {
            switch (g_9CC0[i].f_04) {
            case 0:
                FUN_06637(g_C5DA, "Tower");
                break;
            case 4:
                FUN_06637(g_C5DA, "Cave");
                break;
            case 5:
                FUN_06637(g_C5DA, "Dungeon");
                break;
            case 6:
                FUN_06637(g_C5DA, "Temple");
                break;
            case 7:
                FUN_06637(g_C5DA, "Keep");
                break;
            case 8:
                FUN_06637(g_C5DA, "Lair");
                break;
            case 9:
                FUN_06637(g_C5DA, "Ruins");
                break;
            case 10:
                FUN_06637(g_C5DA, "Temple");
                break;
            }
            FUN_06637(g_C5D6, "");
            if (FUN_103A4(1, &g_9CC0[i].f_0F)) {
                FUN_06637(g_C5D8, g_019C[g_9CC0[i].f_05].f_00);
                if (FUN_103A4(2, &g_9CC0[i].f_0F) && (g_9CC0[i].f_08 & 0xF) > 0)
                    FUN_06637(g_C5D6, g_019C[g_9CC0[i].f_07].f_00);
            } else {
                FUN_06637(g_C5D8, "Unexplored");
            }
            result = g_9CC0[i].f_04 + 100;
        }
    }
    return result;
}

int far FUN_70B11(int x, int y, int plane)
{
    int result;
    int found;
    register int j;
    register int i;

    result = 0;
    for (i = 0; i < 30 && result == 0; i++) {
        if (g_9CCC[i].f_02 == plane && g_9CCC[i].f_00 == x && g_9CCC[i].f_01 == y) {
            switch (g_9CCC[i].f_2D) {
            case 0:
                FUN_06637(g_C5DA, "Sorcery Node");
                break;
            case 1:
                FUN_06637(g_C5DA, "Nature Node");
                break;
            case 2:
                FUN_06637(g_C5DA, "Chaos Node");
                break;
            }
            FUN_06637(g_C5D8, "");
            FUN_06637(g_C5D6, "");
            if (g_9CCC[i].f_03 != -1) {
                if (g_9CCC[i].f_2E & 1)
                    FUN_06637(g_C5D8, "Warped");
                else if (g_9CCC[i].f_2E & 2)
                    FUN_06637(g_C5D8, "Guardian Spirit");
                else
                    FUN_06637(g_C5D8, "Magic Spirit");
            } else {
                found = 0;
                for (j = 0; j < 0x66 && found == 0; j++) {
                    if (g_9CC0[j].f_02 == plane && g_9CC0[j].f_03 == 1 &&
                        g_9CC0[j].f_00 == x && g_9CC0[j].f_01 == y) {
                        found = 1;
                        FUN_06637(g_C5D6, "");
                        if (FUN_103A4(1, &g_9CC0[j].f_0F)) {
                            FUN_06637(g_C5D8, g_019C[g_9CC0[j].f_05].f_00);
                            if (FUN_103A4(2, &g_9CC0[j].f_0F) && (g_9CC0[j].f_08 & 0xF) > 0)
                                FUN_06637(g_C5D6, g_019C[g_9CC0[j].f_07].f_00);
                        } else {
                            FUN_06637(g_C5D8, "Unexplored");
                        }
                    }
                }
            }
            result = i + 200;
        }
    }
    return result;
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

