/* FUN_78920: advances a hero's level and displays the level-up panel.
 * FUN_78C3C: draws a hero's level-up panel and lists the resulting improvements.
 * FUN_78FA1: builds the list of a hero's level, abilities, and casting points.
 */
#include "MOM.H"
int g_C79C;
int g_C79E;
int g_C7A0;
int g_C7A2;
int g_C7A4;
int g_C7A6;
int g_C7A8;
int far FUN_78920(int p1)
{
    int done, input, cancel, y, bottom, music;
    register int i, x;
    if (g_9EC2[p1].f_0C > 7) return 0;
    FUN_24A57(); FUN_4A5D0(); FUN_B16B3(); FUN_127E3(); FUN_1291A(); FUN_3A64E();
    g_C7A8 = p1; g_C7A6 = 31; g_C7A4 = 41;
    FUN_1E9D3(); FUN_22515(); FUN_224B9(37, 816, 1);
    g_9EC2[g_C7A8].f_0C = g_9EC2[g_C7A8].f_0C + 1;
    FUN_8EAB9(p1, g_9226);
    g_C7A2 = FUN_08266("RELOAD", 23, g_998E);
    g_C7A0 = FUN_08283("RELOAD", 24, g_998E);
    g_C79E = FUN_08283("PORTRAIT", g_9226->f_0C, g_998E);
    if (g_BDA2 == 1) { music = FUN_08266("MUSIC", 115, g_9390); FUN_2467B(music); }
    g_BFBC = FUN_07AD2(100);
    g_C192 = (int)FUN_07B09(0x5f0);
    g_C190 = 0;
    FUN_78FA1(p1, (struct s_5DDD5 *)g_C192, &g_C190);
    if (g_C190 > 8) g_C190 = 8;
    FUN_1A147(); FUN_7B504();
    done = 0;
    while (!done) {
        FUN_07246(); FUN_1E9D3();
        x = g_C7A6 + 13; y = g_C7A4 + 48;
        for (i = 0; i < g_C190; i++) {
            g_C1D0[i] = FUN_1D6C7(x, y, ((struct s_5DDD5 *)g_C192)->f_550[i], "", ((struct s_5DDD5 *)g_C192)->f_5A0[i]);
            g_BB7A[i].f_00 = ((struct s_5DDD5 *)g_C192)->f_5A0[i];
            g_C1C0[i] = FUN_1DCC9(x + 19, y + 5, x + 93, y + 13, "", ((struct s_5DDD5 *)g_C192)->f_5A0[i]);
            x = g_C7A6 + 13;
            if (i != 0) { if (i % 2 == 1) y += 17; else x += 115; } else x += 115;
        }
        bottom = g_C7A4 + ((g_C190 + 1) / 2) * 17 + 49;
        cancel = FUN_1DCC9(0, 0, 319, 199, "\033", -1);
        input = FUN_1FC38();
        for (i = 0; i < g_C190; i++) {
            if (g_C1D0[i] == input || g_C1C0[i] == input) { done = -1; break; }
        }
        if (input == cancel) done = -1;
        if (!done) { FUN_1295D(); FUN_78C3C(); FUN_06DC3(); FUN_0726C(1); }
    }
    FUN_3A631(); FUN_1A147(); FUN_0B2A7(); FUN_1E9D3(); FUN_22515(); FUN_4A5D0(); FUN_B16CC(); FUN_45064();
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

void far FUN_78FA1(int unit, struct s_5DDD5 *list, int *count)
{
    long flags;
    int hero, i, owner, value, show;
    char text[20];
    register int n;
    *count = 0;
    n = 0;
    hero = g_9EC2[unit].f_05;
    owner = g_9EC2[unit].f_03;
    FUN_06637(list->f_000[n], g_3F52[g_9EC2[unit].f_0C]);
    list->f_4B0[n] = -1L;
    list->f_550[n] = g_97F8[102 + g_9EC2[unit].f_0C];
    list->f_5A0[n] = 0x215 + g_9EC2[unit].f_0C;
    n++;
    if (g_9EC2[unit].f_0C == 2 || g_9EC2[unit].f_0C == 5 || g_9EC2[unit].f_0C == 8) {
        FUN_06637(list->f_000[n], "+");
        value = 1;
        FUN_05CD0(value, text, 10);
        FUN_065FE(list->f_000[n], text);
        FUN_065FE(list->f_000[n], " To Hit");
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[125];
        list->f_5A0[n] = 0x21f;
        n++;
    }
    for (i = 0; i < 23; i++) {
        value = -1;
        show = 1;
        flags = g_9232[owner][hero].f_02 & g_3A50[i].f_00;
        if (flags) {
            switch (flags) {
            case 1L:
                if (g_9EC2[unit].f_0C % 2 == 0) {
                    FUN_06637(list->f_000[n], "Leadership");
                    value = (g_9EC2[unit].f_0C + 1) / 3;
                }
                break;
            case 2L:
                if (g_9EC2[unit].f_0C % 2 == 0) {
                    FUN_06637(list->f_000[n], "Leadership");
                    FUN_065FE(list->f_000[n], "}");
                    value = (g_9EC2[unit].f_0C + 1) / 2;
                }
                break;
            case 8L:
                FUN_06637(list->f_000[n], "Legendary");
                value = (g_9EC2[unit].f_0C + 1) * 3;
                break;
            case 16L:
                FUN_06637(list->f_000[n], "Legendary");
                FUN_065FE(list->f_000[n], "}");
                value = (g_9EC2[unit].f_0C + 1) * 9 / 2;
                break;
            case 0x40L:
                if (g_9EC2[unit].f_0C % 2 == 0) {
                    FUN_06637(list->f_000[n], "Blademaster");
                    value = (g_9EC2[unit].f_0C + 1) / 2;
                }
                break;
            case 0x80L:
                if (g_9EC2[unit].f_0C % 2 == 0) {
                    FUN_06637(list->f_000[n], "Blademaster");
                    FUN_065FE(list->f_000[n], "}");
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 4;
                }
                break;
            case 0x200L:
                FUN_06637(list->f_000[n], "Armsmaster");
                value = (g_9EC2[unit].f_0C + 1) * 2;
                break;
            case 0x400L:
                FUN_06637(list->f_000[n], "Armsmaster");
                FUN_065FE(list->f_000[n], "}");
                value = (g_9EC2[unit].f_0C + 1) * 3;
                break;
            case 0x1000L:
                if (g_9EC2[unit].f_0C % 2 == 0) {
                    FUN_06637(list->f_000[n], "Constitution");
                    value = g_9EC2[unit].f_0C + 1;
                }
                break;
            case 0x2000L:
                if (g_9EC2[unit].f_0C % 2 == 0) {
                    FUN_06637(list->f_000[n], "Constitution");
                    FUN_065FE(list->f_000[n], "}");
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                }
                break;
            case 0x8000L:
                FUN_06637(list->f_000[n], "Might");
                value = g_9EC2[unit].f_0C + 1;
                break;
            case 0x10000L:
                FUN_06637(list->f_000[n], "Might");
                FUN_065FE(list->f_000[n], "}");
                value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                break;
            case 0x40000L:
                FUN_06637(list->f_000[n], "Arcane Power");
                value = g_9EC2[unit].f_0C + 1;
                break;
            case 0x80000L:
                FUN_06637(list->f_000[n], "Arcane Power");
                FUN_065FE(list->f_000[n], "}");
                value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                break;
            case 0x200000L:
                FUN_06637(list->f_000[n], "Sage");
                FUN_065FE(list->f_000[n], " ");
                value = (g_9EC2[unit].f_0C + 1) * 3;
                FUN_05CD0(value, text, 10);
                FUN_065FE(list->f_000[n], text);
                FUN_065FE(list->f_000[n], " rp");
                show = 0;
                break;
            case 0x400000L:
                FUN_06637(list->f_000[n], "Sage");
                FUN_065FE(list->f_000[n], "}");
                FUN_065FE(list->f_000[n], " ");
                value = (g_9EC2[unit].f_0C + 1) * 9 / 2;
                FUN_05CD0(value, text, 10);
                FUN_065FE(list->f_000[n], text);
                FUN_065FE(list->f_000[n], " rp");
                show = 0;
                break;
            case 0x1000000L:
                FUN_06637(list->f_000[n], "Prayermaster");
                value = g_9EC2[unit].f_0C + 1;
                break;
            case 0x2000000L:
                FUN_06637(list->f_000[n], "Prayermaster");
                FUN_065FE(list->f_000[n], "}");
                value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                break;
            case 0x80000000UL:
                FUN_06637(list->f_000[n], "Agility");
                value = g_9EC2[unit].f_0C + 1;
                break;
            case 0x04000000L:
                FUN_06637(list->f_000[n], "Agility");
                FUN_065FE(list->f_000[n], "}");
                value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                break;
            }
            if (value > 0) {
                if (show == 1) {
                    FUN_05CD0(value, text, 10);
                    FUN_065FE(list->f_000[n], " +");
                    FUN_065FE(list->f_000[n], text);
                }
                list->f_4B0[n] = -1L;
                list->f_550[n] = g_97F8[g_3A50[i].f_04];
                list->f_5A0[n] = g_3A50[i].f_06;
                n++;
            }
        }
    }
    if (g_9232[owner][hero].f_06 > 0) {
        FUN_06637(list->f_000[n], "Caster");
        FUN_065FE(list->f_000[n], " ");
        if (g_9226->f_3F > g_9226->f_40) {
            value = g_9226->f_40;
            FUN_05CD0(value, text, 10);
            FUN_065FE(list->f_000[n], text);
            FUN_065FE(list->f_000[n], " (");
            value = g_9226->f_3F;
            FUN_05CD0(value, text, 10);
            FUN_065FE(list->f_000[n], text);
            FUN_065FE(list->f_000[n], ")");
        } else {
            value = g_9226->f_3F;
            FUN_05CD0(value, text, 10);
            FUN_065FE(list->f_000[n], text);
        }
        FUN_065FE(list->f_000[n], " mp");
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[55];
        list->f_5A0[n] = 0x22b;
        n++;
    }
    *count = n;
}

