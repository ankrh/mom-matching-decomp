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
    if (unit_list[p1].level > 7) return 0;
    FUN_24A57(); FUN_4A5D0(); FUN_B16B3(); FUN_127E3(); FUN_1291A(); FUN_3A64E();
    g_C7A8 = p1; g_C7A6 = 31; g_C7A4 = 41;
    FUN_1E9D3(); FUN_22515(); FUN_224B9(FUN_78C3C, 1);
    unit_list[g_C7A8].level = unit_list[g_C7A8].level + 1;
    FUN_8EAB9(p1, battle_unit);
    g_C7A2 = FUN_08266("RELOAD", 23, g_998E);
    g_C7A0 = FUN_08283("RELOAD", 24, g_998E);
    g_C79E = FUN_08283("PORTRAIT", battle_unit->portrait, g_998E);
    if (g_BDA2 == 1) { music = FUN_08266("MUSIC", 115, g_9390); FUN_2467B(music); }
    g_BFBC = FUN_07AD2(100);
    g_C192 = FUN_07B09(0x5f0);
    g_C190 = 0;
    FUN_78FA1(p1, g_C192, &g_C190);
    if (g_C190 > 8) g_C190 = 8;
    FUN_1A147(); FUN_7B504();
    done = 0;
    while (!done) {
        FUN_07246(); FUN_1E9D3();
        x = g_C7A6 + 13; y = g_C7A4 + 48;
        for (i = 0; i < g_C190; i++) {
            g_C1D0[i] = FUN_1D6C7(x, y, g_C192->f_550[i], "", g_C192->f_5A0[i]);
            help_regions[i].help_entry = g_C192->f_5A0[i];
            g_C1C0[i] = FUN_1DCC9(x + 19, y + 5, x + 93, y + 13, "", g_C192->f_5A0[i]);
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
    owner = unit_list[g_C7A8].owner;
    level = unit_list[g_C7A8].level;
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
    strcpy(g_BFBC, wizard_records[owner].heroes[unit_list[g_C7A8].hero_idx].f_02);
    strcat(g_BFBC, " has made a level.");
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
    switch (unit_list[g_C7A8].level) {
    case 1: case 3: case 5: case 7: defense = 1; break;
    }
    if (defense != -1) {
        FUN_13913(g_C7A6 + 139, g_C7A4 + 35, g_976A);
        itoa(defense, text, 10);
        strcpy(g_BFBC, "+");
        strcat(g_BFBC, text);
        strcat(g_BFBC, " Defense");
        FUN_0CC63(g_C7A6 + 147, g_C7A4 + 34, g_BFBC);
    }
    y = g_C7A4 + 48;
    x = g_C7A6 + 13;
    for (i = 0; i < g_C190; i++) {
        FUN_13913(x, y, g_C192->f_550[i]);
        FUN_0CC63(x + 19, y + 5, g_C192->f_000[i]);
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
    hero = unit_list[unit].unit_type;
    owner = unit_list[unit].owner;
    strcpy(list->f_000[n], g_3F52[unit_list[unit].level]);
    list->f_4B0[n] = -1L;
    list->f_550[n] = g_97F8[102 + unit_list[unit].level];
    list->f_5A0[n] = 0x215 + unit_list[unit].level;
    n++;
    if (unit_list[unit].level == 2 || unit_list[unit].level == 5 || unit_list[unit].level == 8) {
        strcpy(list->f_000[n], "+");
        value = 1;
        itoa(value, text, 10);
        strcat(list->f_000[n], text);
        strcat(list->f_000[n], " To Hit");
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[125];
        list->f_5A0[n] = 0x21f;
        n++;
    }
    for (i = 0; i < 23; i++) {
        value = -1;
        show = 1;
        flags = hero_stats[owner][hero].abilities & g_3A50[i].f_00;
        if (flags) {
            switch (flags) {
            case 1L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->f_000[n], "Leadership");
                    value = (unit_list[unit].level + 1) / 3;
                }
                break;
            case 2L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->f_000[n], "Leadership");
                    strcat(list->f_000[n], "}");
                    value = (unit_list[unit].level + 1) / 2;
                }
                break;
            case 8L:
                strcpy(list->f_000[n], "Legendary");
                value = (unit_list[unit].level + 1) * 3;
                break;
            case 16L:
                strcpy(list->f_000[n], "Legendary");
                strcat(list->f_000[n], "}");
                value = (unit_list[unit].level + 1) * 9 / 2;
                break;
            case 0x40L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->f_000[n], "Blademaster");
                    value = (unit_list[unit].level + 1) / 2;
                }
                break;
            case 0x80L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->f_000[n], "Blademaster");
                    strcat(list->f_000[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 4;
                }
                break;
            case 0x200L:
                strcpy(list->f_000[n], "Armsmaster");
                value = (unit_list[unit].level + 1) * 2;
                break;
            case 0x400L:
                strcpy(list->f_000[n], "Armsmaster");
                strcat(list->f_000[n], "}");
                value = (unit_list[unit].level + 1) * 3;
                break;
            case 0x1000L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->f_000[n], "Constitution");
                    value = unit_list[unit].level + 1;
                }
                break;
            case 0x2000L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->f_000[n], "Constitution");
                    strcat(list->f_000[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 2;
                }
                break;
            case 0x8000L:
                strcpy(list->f_000[n], "Might");
                value = unit_list[unit].level + 1;
                break;
            case 0x10000L:
                strcpy(list->f_000[n], "Might");
                strcat(list->f_000[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x40000L:
                strcpy(list->f_000[n], "Arcane Power");
                value = unit_list[unit].level + 1;
                break;
            case 0x80000L:
                strcpy(list->f_000[n], "Arcane Power");
                strcat(list->f_000[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x200000L:
                strcpy(list->f_000[n], "Sage");
                strcat(list->f_000[n], " ");
                value = (unit_list[unit].level + 1) * 3;
                itoa(value, text, 10);
                strcat(list->f_000[n], text);
                strcat(list->f_000[n], " rp");
                show = 0;
                break;
            case 0x400000L:
                strcpy(list->f_000[n], "Sage");
                strcat(list->f_000[n], "}");
                strcat(list->f_000[n], " ");
                value = (unit_list[unit].level + 1) * 9 / 2;
                itoa(value, text, 10);
                strcat(list->f_000[n], text);
                strcat(list->f_000[n], " rp");
                show = 0;
                break;
            case 0x1000000L:
                strcpy(list->f_000[n], "Prayermaster");
                value = unit_list[unit].level + 1;
                break;
            case 0x2000000L:
                strcpy(list->f_000[n], "Prayermaster");
                strcat(list->f_000[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x80000000UL:
                strcpy(list->f_000[n], "Agility");
                value = unit_list[unit].level + 1;
                break;
            case 0x04000000L:
                strcpy(list->f_000[n], "Agility");
                strcat(list->f_000[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            }
            if (value > 0) {
                if (show == 1) {
                    itoa(value, text, 10);
                    strcat(list->f_000[n], " +");
                    strcat(list->f_000[n], text);
                }
                list->f_4B0[n] = -1L;
                list->f_550[n] = g_97F8[g_3A50[i].f_04];
                list->f_5A0[n] = g_3A50[i].f_06;
                n++;
            }
        }
    }
    if (hero_stats[owner][hero].caster > 0) {
        strcpy(list->f_000[n], "Caster");
        strcat(list->f_000[n], " ");
        if (battle_unit->caster > battle_unit->mana) {
            value = battle_unit->mana;
            itoa(value, text, 10);
            strcat(list->f_000[n], text);
            strcat(list->f_000[n], " (");
            value = battle_unit->caster;
            itoa(value, text, 10);
            strcat(list->f_000[n], text);
            strcat(list->f_000[n], ")");
        } else {
            value = battle_unit->caster;
            itoa(value, text, 10);
            strcat(list->f_000[n], text);
        }
        strcat(list->f_000[n], " mp");
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[55];
        list->f_5A0[n] = 0x22b;
        n++;
    }
    *count = n;
}

