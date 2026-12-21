/*
 * FUN_5EC80: shows a list of units at the selected unit's location and returns the chosen unit.
 * FUN_5EF82: draws a unit list and its statistics, and sets up their help regions.
 * FUN_5F637: sets the 9 unit-row click areas g_C2C8[] and group_list_control to -1000; when mode is 1, makes a FUN_1DCC9 area per listed unit row (19 apart) and one for the whole list in group_list_control; always makes a full-screen Esc area in group_list_escape_control.
 */
#include "MOM.H"
int g_C2C0;
int g_C2C2;
char g_C2C4[2];
int g_C2C6;
int *g_C2C8;
int *g_C2CA;
int g_C2CC;
int g_C2CE;
int g_C2D0;
int g_C2D2;
int g_C2D4;
char g_C2D6[2];
int far FUN_5EC80(int p1, int p2, int p3, int p4)
{
    int click, other, flag, result, saved, key;
    register int i, done;
    FUN_3A663();
    FUN_138DC(g_9756);
    FUN_0F818();
    FUN_1278A();
    FUN_127E3();
    FUN_1291A();
    result = -1;
    g_C2CC = p1;
    FUN_181FC(1, &standard_mouse_regions[0]);
    text_buf = FUN_07AD2(100);
    text_part_buf = FUN_07B09(100);
    g_C2CA = FUN_07B09(18);
    g_C2C8 = FUN_07B09(18);
    g_C2C2 = unit_list[g_C2CC].owner;
    g_C2C6 = 0;
    for (i = 0; i < g_BD92 && g_C2C6 < 9; i++) {
        if (unit_list[i].owner == unit_list[g_C2CC].owner &&
            (unit_list[i].plane == unit_list[g_C2CC].plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == unit_list[g_C2CC].x &&
            unit_list[i].y == unit_list[g_C2CC].y) {
            if (g_C2C2 != g_BD8C && FUN_51E69(i) == 1)
                continue;
            g_C2CA[g_C2C6] = i;
            g_C2C6++;
        }
    }
    g_C2D4 = 45;
    g_C2D2 = 0;
    g_C2D0 = 8;
    g_C2CE = 24;
    g_C2C0 = g_C2CE + g_C2C6 * 19;
    g_C2D2 = 97 - g_C2C0 / 2;
    g_C2C0 = g_C2D2 + g_C2C0;
    saved = FUN_07D1E(g_998E, 1);
    FUN_1278A();
    FUN_5EF82();
    FUN_D1167(g_C2D4, g_C2D2, g_C2D4 + 238, g_C2C0 + 5, p3, p4, p3 + 19, p4 + 16, 1);
    FUN_22515();
    FUN_224B9(FUN_5EF82, 1);
    FUN_1FC82(1);
    FUN_1A147();
    FUN_7B537();
    done = 0;
    while (!done) {
        FUN_07246();
        FUN_1E9D3();
        FUN_5F637(p2);
        key = FUN_1DF57("X");
        click = FUN_1FC38();
        other = FUN_1BDB9();
        if (click == group_list_escape_control) done = 1;
        for (i = 0; i < g_C2C6; i++) {
            if (g_C2C8[i] == click) {
                result = g_C2CA[i];
                done = -1;
            }
        }
        if (!done && !flag) {
            FUN_1295D();
            FUN_5EF82();
            FUN_06DC3();
            FUN_0726C(1);
        }
        flag = 0;
    }
    g_9C8E = 3;
    FUN_22515();
    FUN_0B2A7();
    FUN_1E9D3();
    FUN_1A147();
    FUN_3A631();
    return result;
}

void far FUN_5EF82(void)
{
    int a, x, y, kind;
    char colors[6];
    int image, px, py, values[5], saved;
    register int i, j;

    if (g_C2C2 == 5)
        wizard_records[g_C2C2].banner = 5;
    colors[0] = banner_colors[6][wizard_records[g_C2C2].banner];
    colors[1] = banner_colors[6][wizard_records[g_C2C2].banner];
    colors[2] = banner_colors[6][wizard_records[g_C2C2].banner];
    colors[3] = banner_colors[6][wizard_records[g_C2C2].banner];
    colors[4] = banner_colors[6][wizard_records[g_C2C2].banner];
    colors[5] = banner_colors[6][wizard_records[g_C2C2].banner];
    FUN_0C6BD(4, colors);
    FUN_0C54E(4, 15, 0, 0);
    FUN_0C62F(0);
    for (i = 0; i < 50; i++)
        help_regions[i].help_entry = -1;
    FUN_1278A();
    FUN_D1503();
    FUN_0B250(0, 0, 319, g_C2C0);
    FUN_13A01(g_C2D4, g_C2D2, g_9756);
    FUN_0B2A7();
    FUN_13913(g_C2D4, g_C2C0, g_9754);
    if (g_C2C2 == 5) {
        if (unit_types[unit_list[g_C2CA[0]].unit_type].abilities & 1)
            strcpy(text_buf, "Rampaging Monsters");
        else
            strcpy(text_buf, "Raiders");
    } else {
        strcpy(text_buf, wizard_records[g_C2C2].name);
        strcat(text_buf, " Units");
    }
    FUN_0C5D5(4, 15, 0, 0);
    FUN_0C62F(252);
    FUN_0CA11(g_C2D4 + 118, g_C2D2 + 7, text_buf);
    x = g_C2D4 + g_C2D0;
    y = g_C2D2 + g_C2CE;
    for (i = 0; i < g_C2C6; i++) {
        kind = unit_list[g_C2CA[i]].unit_type;
        FUN_498CB(x, y, g_C2CA[i],
                  unit_list[g_C2CA[i]].owner == g_BD8C ? 1 : 3);
        a = unit_list[g_C2CA[i]].hero_idx;
        if (a != -1)
            strcpy(text_buf, wizard_records[(int)unit_list[g_C2CA[i]].owner].heroes[a].name);
        else
            strcpy(text_buf, unit_types[kind].name);
        colors[0] = 0xC5;
        colors[1] = -1;
        colors[2] = 0x50;
        colors[3] = -1;
        FUN_0C6BD(2, colors);
        FUN_0C5D5(2, 15, 0, 0);
        FUN_0C62F(251);
        FUN_0CC63(x + 24, y + 5, text_buf);
        saved = unit_list[g_C2CA[i]].unit_type;
        FUN_8EAB9(g_C2CA[i], battle_unit);
        unit_list[g_C2CA[i]].unit_type = saved;
        colors[0] = 0xFA;
        colors[1] = 0xFC;
        FUN_0C6BD(1, colors);
        FUN_0DE88(1, 15, 0, 0);
        FUN_0C62F(252);
        px = g_C2D4 + 140;
        py = y + 7;
        values[0] = battle_unit->melee;
        if (battle_unit->ranged_attack_type != -1 && (battle_unit->ranged_attack_type / 10 == 1 ||
            battle_unit->ranged_attack_type / 10 == 2 || battle_unit->ranged_attack_type / 10 == 3))
            values[1] = battle_unit->range;
        else
            values[1] = 0;
        values[2] = battle_unit->defense;
        values[3] = battle_unit->hit_points;
        values[4] = battle_unit->moves / 2;
        for (j = 0; j < 5; j++) {
            if (values[j] > 0) {
                FUN_0CA4C(px, py, values[j]);
                help_regions[i * 5 + j].x1 = px - 9;
                help_regions[i * 5 + j].y1 = py - 2;
                help_regions[i * 5 + j].x2 = px + 9;
                help_regions[i * 5 + j].y2 = py + 5;
                switch (j) {
                case 0:
                    help_regions[i * 5 + j].help_entry = 383;
                    FUN_544B9(battle_unit->weapon_quality, &a);
                    image = g_97DA[a];
                    break;
                case 1:
                    help_regions[i * 5 + j].help_entry = 387;
                    FUN_544FB(battle_unit->ranged_attack_type, &a);
                    image = g_97DA[a];
                    break;
                case 2:
                    help_regions[i * 5 + j].help_entry = 393;
                    image = g_97DA[9];
                    break;
                case 3:
                    help_regions[i * 5 + j].help_entry = 395;
                    image = g_97DA[10];
                    break;
                case 4:
                    help_regions[i * 5 + j].help_entry = 382;
                    FUN_53E02((signed char)battle_unit->movement_flags, &a);
                    image = g_97DA[a];
                    break;
                }
                FUN_13913(px + 1, py - 2, image);
                FUN_0BB1E(px + 1, py - 1, px + 1, py + 5, 197);
                FUN_0BB1E(px + 1, py + 5, px + 9, py + 5, 246);
            }
            px += 20;
        }
        y += 19;
    }
    help_regions[g_C2C6 * 5].x1 = g_C2D4;
    help_regions[g_C2C6 * 5].y1 = g_C2D2;
    help_regions[g_C2C6 * 5].x2 = g_C2D4 + 237;
    help_regions[g_C2C6 * 5].y2 = g_C2C0 + 4;
    help_regions[g_C2C6 * 5].help_entry = 503;
    FUN_49897();
}

void far FUN_5F637(int mode)
{
    int x;
    register int i, y;

    for (i = 0; i < 9; i++)
        g_C2C8[i] = -1000;
    group_list_control = -1000;
    if (mode == 1) {
        x = g_C2D4 + g_C2D0;
        y = g_C2D2 + g_C2CE;
        for (i = 0; i < g_C2C6; i++) {
            g_C2C8[i] = FUN_1DCC9(x, y, x + 0xDE, y + 0x12, "X" + 1, -1);
            y += 19;
        }
        group_list_control = FUN_1DCC9(g_C2D4, g_C2D2, g_C2D4 + 0xED, g_C2C0 + 4, "X" + 1, -1);
    }
    group_list_escape_control = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\033", -1);
}

