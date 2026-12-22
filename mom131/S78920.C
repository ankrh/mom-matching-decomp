/* FUN_78920: advances a hero's level and displays the level-up panel.
 * FUN_78C3C: draws a hero's level-up panel and lists the resulting improvements.
 * FUN_78FA1: builds the list of a hero's level, abilities, and casting points.
 */
#include "MOM.H"
int g_C79C;
int hero_portrait_pic;
int level_up_bottom_pic;
int level_up_top_pic;
int level_up_y;
int level_up_x;
int level_up_unit;
int far FUN_78920(int p1)
{
    int done, input, cancel, y, bottom, music;
    register int i, x;
    if (unit_list[p1].level > 7) return 0;
    FUN_24A57(); FUN_4A5D0(); FUN_B16B3(); FUN_127E3(); Save_Back_Page_To_Page_2(); FUN_3A64E();
    level_up_unit = p1; level_up_x = 31; level_up_y = 41;
    Clear_Controls(); Disable_Redraw_Routine(); Set_Redraw_Routine(FUN_78C3C, 1);
    unit_list[level_up_unit].level = unit_list[level_up_unit].level + 1;
    FUN_8EAB9(p1, battle_unit);
    level_up_top_pic = FUN_08266("RELOAD", 23, screen_space);
    level_up_bottom_pic = FUN_08283("RELOAD", 24, screen_space);
    hero_portrait_pic = FUN_08283("PORTRAIT", battle_unit->portrait, screen_space);
    if (event_music == 1) { music = FUN_08266("MUSIC", 115, music_buf); FUN_2467B(music); }
    text_buf = FUN_07AD2(100);
    unit_abilities = FUN_07B09(0x5f0);
    num_abilities = 0;
    FUN_78FA1(p1, unit_abilities, &num_abilities);
    if (num_abilities > 8) num_abilities = 8;
    Clear_Help_Regions(); FUN_7B504();
    done = 0;
    while (!done) {
        Mark_Time(); Clear_Controls();
        x = level_up_x + 13; y = level_up_y + 48;
        for (i = 0; i < num_abilities; i++) {
            ability_picture_controls[i] = FUN_1D6C7(x, y, unit_abilities->pictures[i], "", unit_abilities->help_entries[i]);
            help_regions[i].help_entry = unit_abilities->help_entries[i];
            ability_name_controls[i] = Add_Click_Area(x + 19, y + 5, x + 93, y + 13, "", unit_abilities->help_entries[i]);
            x = level_up_x + 13;
            if (i != 0) { if (i % 2 == 1) y += 17; else x += 115; } else x += 115;
        }
        bottom = level_up_y + ((num_abilities + 1) / 2) * 17 + 49;
        cancel = Add_Click_Area(0, 0, 319, 199, "\033", -1);
        input = FUN_1FC38();
        for (i = 0; i < num_abilities; i++) {
            if (ability_picture_controls[i] == input || ability_name_controls[i] == input) { done = -1; break; }
        }
        if (input == cancel) done = -1;
        if (!done) { Restore_Back_Page_From_Page_2(); FUN_78C3C(); FUN_06DC3(); Wait_Ticks_After_Mark(1); }
    }
    FUN_3A631(); Clear_Help_Regions(); Reset_Window(); Clear_Controls(); Disable_Redraw_Routine(); FUN_4A5D0(); FUN_B16CC(); FUN_45064();
}

void far FUN_78C3C(void)
{
    char colors[6];
    int owner, y;
    char text[6];
    int level, defense, bottom;
    int i, x;
    owner = unit_list[level_up_unit].owner;
    level = unit_list[level_up_unit].level;
    Set_Draw_To_Back_Page();
    bottom = level_up_y + ((num_abilities + 1) / 2) * 17 + 49;
    Set_Window(level_up_x, level_up_y, level_up_x + 250, bottom);
    FUN_13A01(level_up_x, level_up_y, level_up_top_pic);
    FUN_13913(level_up_x, bottom, level_up_bottom_pic);
    FUN_13913(level_up_x + 10, level_up_y + 10, hero_portrait_pic);
    colors[0] = 0xf0; colors[1] = 0xb2; colors[2] = 0xb3; colors[3] = 0xb4; colors[4] = 0xb4;
    FUN_0C6BD(4, colors);
    FUN_0C54E(4, 15, 0, 0);
    FUN_0C62F(0xf0);
    strcpy(text_buf, wizard_records[owner].heroes[unit_list[level_up_unit].hero_idx].name);
    strcat(text_buf, " has made a level.");
    FUN_0CC63(level_up_x + 48, level_up_y + 9, text_buf);
    colors[0] = 0xf0; colors[1] = 0xb2; colors[2] = 0xb2; colors[3] = 0xb2; colors[4] = 0xb2;
    FUN_0C6BD(2, colors);
    FUN_0C54E(2, 15, 0, 0);
    FUN_0C62F(0xf0);
    FUN_13913(level_up_x + 47, level_up_y + 25, row_marker_picture);
    FUN_0CC63(level_up_x + 55, level_up_y + 24, "+1 Hit Points");
    FUN_13913(level_up_x + 47, level_up_y + 35, row_marker_picture);
    FUN_0CC63(level_up_x + 55, level_up_y + 34, "+1 Resistance");
    FUN_13913(level_up_x + 139, level_up_y + 25, row_marker_picture);
    FUN_0CC63(level_up_x + 147, level_up_y + 24, "+1 Attack");
    defense = -1;
    switch (unit_list[level_up_unit].level) {
    case 1: case 3: case 5: case 7: defense = 1; break;
    }
    if (defense != -1) {
        FUN_13913(level_up_x + 139, level_up_y + 35, row_marker_picture);
        itoa(defense, text, 10);
        strcpy(text_buf, "+");
        strcat(text_buf, text);
        strcat(text_buf, " Defense");
        FUN_0CC63(level_up_x + 147, level_up_y + 34, text_buf);
    }
    y = level_up_y + 48;
    x = level_up_x + 13;
    for (i = 0; i < num_abilities; i++) {
        FUN_13913(x, y, unit_abilities->pictures[i]);
        FUN_0CC63(x + 19, y + 5, unit_abilities->names[i]);
        x = level_up_x + 13;
        if (i != 0) {
            if (i % 2 == 1) y += 17;
            else x += 115;
        } else x += 115;
    }
}

void far FUN_78FA1(int unit, struct Ability_List *list, int *count)
{
    long flags;
    int hero, i, owner, value, show;
    char text[20];
    register int n;
    *count = 0;
    n = 0;
    hero = unit_list[unit].unit_type;
    owner = unit_list[unit].owner;
    strcpy(list->names[n], hero_level_names[unit_list[unit].level]);
    list->enchantments[n] = -1L;
    list->pictures[n] = ability_icon_pictures[102 + unit_list[unit].level];
    list->help_entries[n] = 0x215 + unit_list[unit].level;
    n++;
    if (unit_list[unit].level == 2 || unit_list[unit].level == 5 || unit_list[unit].level == 8) {
        strcpy(list->names[n], "+");
        value = 1;
        itoa(value, text, 10);
        strcat(list->names[n], text);
        strcat(list->names[n], " To Hit");
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[125];
        list->help_entries[n] = 0x21f;
        n++;
    }
    for (i = 0; i < 23; i++) {
        value = -1;
        show = 1;
        flags = hero_stats[owner][hero].abilities & hero_abilities[i].flag;
        if (flags) {
            switch (flags) {
            case 1L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[n], "Leadership");
                    value = (unit_list[unit].level + 1) / 3;
                }
                break;
            case 2L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[n], "Leadership");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) / 2;
                }
                break;
            case 8L:
                strcpy(list->names[n], "Legendary");
                value = (unit_list[unit].level + 1) * 3;
                break;
            case 16L:
                strcpy(list->names[n], "Legendary");
                strcat(list->names[n], "}");
                value = (unit_list[unit].level + 1) * 9 / 2;
                break;
            case 0x40L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[n], "Blademaster");
                    value = (unit_list[unit].level + 1) / 2;
                }
                break;
            case 0x80L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[n], "Blademaster");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 4;
                }
                break;
            case 0x200L:
                strcpy(list->names[n], "Armsmaster");
                value = (unit_list[unit].level + 1) * 2;
                break;
            case 0x400L:
                strcpy(list->names[n], "Armsmaster");
                strcat(list->names[n], "}");
                value = (unit_list[unit].level + 1) * 3;
                break;
            case 0x1000L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[n], "Constitution");
                    value = unit_list[unit].level + 1;
                }
                break;
            case 0x2000L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[n], "Constitution");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 2;
                }
                break;
            case 0x8000L:
                strcpy(list->names[n], "Might");
                value = unit_list[unit].level + 1;
                break;
            case 0x10000L:
                strcpy(list->names[n], "Might");
                strcat(list->names[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x40000L:
                strcpy(list->names[n], "Arcane Power");
                value = unit_list[unit].level + 1;
                break;
            case 0x80000L:
                strcpy(list->names[n], "Arcane Power");
                strcat(list->names[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x200000L:
                strcpy(list->names[n], "Sage");
                strcat(list->names[n], " ");
                value = (unit_list[unit].level + 1) * 3;
                itoa(value, text, 10);
                strcat(list->names[n], text);
                strcat(list->names[n], " rp");
                show = 0;
                break;
            case 0x400000L:
                strcpy(list->names[n], "Sage");
                strcat(list->names[n], "}");
                strcat(list->names[n], " ");
                value = (unit_list[unit].level + 1) * 9 / 2;
                itoa(value, text, 10);
                strcat(list->names[n], text);
                strcat(list->names[n], " rp");
                show = 0;
                break;
            case 0x1000000L:
                strcpy(list->names[n], "Prayermaster");
                value = unit_list[unit].level + 1;
                break;
            case 0x2000000L:
                strcpy(list->names[n], "Prayermaster");
                strcat(list->names[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x80000000UL:
                strcpy(list->names[n], "Agility");
                value = unit_list[unit].level + 1;
                break;
            case 0x04000000L:
                strcpy(list->names[n], "Agility");
                strcat(list->names[n], "}");
                value = (unit_list[unit].level + 1) * 3 / 2;
                break;
            }
            if (value > 0) {
                if (show == 1) {
                    itoa(value, text, 10);
                    strcat(list->names[n], " +");
                    strcat(list->names[n], text);
                }
                list->enchantments[n] = -1L;
                list->pictures[n] = ability_icon_pictures[hero_abilities[i].picture];
                list->help_entries[n] = hero_abilities[i].help_entry;
                n++;
            }
        }
    }
    if (hero_stats[owner][hero].caster > 0) {
        strcpy(list->names[n], "Caster");
        strcat(list->names[n], " ");
        if (battle_unit->caster > battle_unit->mana) {
            value = battle_unit->mana;
            itoa(value, text, 10);
            strcat(list->names[n], text);
            strcat(list->names[n], " (");
            value = battle_unit->caster;
            itoa(value, text, 10);
            strcat(list->names[n], text);
            strcat(list->names[n], ")");
        } else {
            value = battle_unit->caster;
            itoa(value, text, 10);
            strcat(list->names[n], text);
        }
        strcat(list->names[n], " mp");
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[55];
        list->help_entries[n] = 0x22b;
        n++;
    }
    *count = n;
}

