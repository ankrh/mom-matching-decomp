/* FUN_78C3C: draws a hero's level-up panel and lists the resulting improvements.
 */
#include "MOM.H"
void far FUN_78920(int p1)
{
    "RELOAD";
    "PORTRAIT";
    "MUSIC";
    "\033";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_78C3C(void)
{
    char colors[6];
    int owner, y;
    char text[6];
    int level, defense, bottom;
    int i, x;
    owner = g_9EC2[g_C7A8].f_03;
    level = g_9EC2[g_C7A8].f_0C;
    FUN_1278A();
    bottom = g_C7A4 + ((g_C190 + 1) / 2) * 17 + 49;
    FUN_0B250(g_C7A6, g_C7A4, g_C7A6 + 250, bottom);
    FUN_13A01(g_C7A6, g_C7A4, g_C7A2);
    FUN_13913(g_C7A6, bottom, g_C7A0);
    FUN_13913(g_C7A6 + 10, g_C7A4 + 10, g_C79E);
    colors[0] = 0xf0; colors[1] = 0xb2; colors[2] = 0xb3; colors[3] = 0xb4; colors[4] = 0xb4;
    FUN_0C6BD(4, colors);
    FUN_0C54E(4, 15, 0, 0);
    FUN_0C62F(0xf0);
    FUN_06637(g_BFBC, g_9ECA[owner].f_76[g_9EC2[g_C7A8].f_06].f_02);
    FUN_065FE(g_BFBC, " has made a level.");
    FUN_0CC63(g_C7A6 + 48, g_C7A4 + 9, g_BFBC);
    colors[0] = 0xf0; colors[1] = 0xb2; colors[2] = 0xb2; colors[3] = 0xb2; colors[4] = 0xb2;
    FUN_0C6BD(2, colors);
    FUN_0C54E(2, 15, 0, 0);
    FUN_0C62F(0xf0);
    FUN_13913(g_C7A6 + 47, g_C7A4 + 25, g_976A);
    FUN_0CC63(g_C7A6 + 55, g_C7A4 + 24, "+1 Hit Points");
    FUN_13913(g_C7A6 + 47, g_C7A4 + 35, g_976A);
    FUN_0CC63(g_C7A6 + 55, g_C7A4 + 34, "+1 Resistance");
    FUN_13913(g_C7A6 + 139, g_C7A4 + 25, g_976A);
    FUN_0CC63(g_C7A6 + 147, g_C7A4 + 24, "+1 Attack");
    defense = -1;
    switch (g_9EC2[g_C7A8].f_0C) {
    case 1: case 3: case 5: case 7: defense = 1; break;
    }
    if (defense != -1) {
        FUN_13913(g_C7A6 + 139, g_C7A4 + 35, g_976A);
        FUN_05CD0(defense, text, 10);
        FUN_06637(g_BFBC, "+");
        FUN_065FE(g_BFBC, text);
        FUN_065FE(g_BFBC, " Defense");
        FUN_0CC63(g_C7A6 + 147, g_C7A4 + 34, g_BFBC);
    }
    y = g_C7A4 + 48;
    x = g_C7A6 + 13;
    for (i = 0; i < g_C190; i++) {
        FUN_13913(x, y, ((struct s_5DDD5 *)g_C192)->f_550[i]);
        FUN_0CC63(x + 19, y + 5, ((struct s_5DDD5 *)g_C192)->f_000[i]);
        x = g_C7A6 + 13;
        if (i != 0) {
            if (i % 2 == 1) y += 17;
            else x += 115;
        } else x += 115;
    }
}

void far FUN_78FA1(void)
{
    " To Hit";
    "Leadership";
    "}";
    "Legendary";
    "Blademaster";
    "Armsmaster";
    "Constitution";
    "Might";
    "Arcane Power";
    "Sage";
    " ";
    " rp";
    "Prayermaster";
    "Agility";
    " +";
    "Caster";
    " (";
    ")";
    " mp";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

