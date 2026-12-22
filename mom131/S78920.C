/* FUN_78920: advances a hero's level and displays the level-up panel.
 * FUN_78C3C: draws a hero's level-up panel and lists the resulting improvements.
 * List_Hero_Level_Up_Abilities: lists what a hero gains at its new level: level, To Hit, hero abilities, Caster mana.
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
    Fade_Music_And_Stop_Sound(); FUN_4A5D0(); FUN_B16B3(); Copy_Shown_Page_To_Back_Page(); Save_Back_Page_To_Page_2(); FUN_3A64E();
    level_up_unit = p1; level_up_x = 31; level_up_y = 41;
    Clear_Controls(); Disable_Redraw_Routine(); Set_Redraw_Routine(FUN_78C3C, 1);
    unit_list[level_up_unit].level = unit_list[level_up_unit].level + 1;
    Load_Battle_Unit(p1, battle_unit);
    level_up_top_pic = FUN_08266("RELOAD", 23, screen_space);
    level_up_bottom_pic = FUN_08283("RELOAD", 24, screen_space);
    hero_portrait_pic = FUN_08283("PORTRAIT", battle_unit->portrait, screen_space);
    if (event_music == 1) { music = FUN_08266("MUSIC", 115, music_buf); FUN_2467B(music); }
    text_buf = FUN_07AD2(100);
    unit_abilities = FUN_07B09(0x5f0);
    num_abilities = 0;
    List_Hero_Level_Up_Abilities(p1, unit_abilities, &num_abilities);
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
    Set_Font_Colors(4, colors);
    Set_Font_Style_Shadow_Down(4, 15, 0, 0);
    Set_Text_Shadow_Color(0xf0);
    strcpy(text_buf, wizard_records[owner].heroes[unit_list[level_up_unit].hero_idx].name);
    strcat(text_buf, " has made a level.");
    Draw_String(level_up_x + 48, level_up_y + 9, text_buf);
    colors[0] = 0xf0; colors[1] = 0xb2; colors[2] = 0xb2; colors[3] = 0xb2; colors[4] = 0xb2;
    Set_Font_Colors(2, colors);
    Set_Font_Style_Shadow_Down(2, 15, 0, 0);
    Set_Text_Shadow_Color(0xf0);
    FUN_13913(level_up_x + 47, level_up_y + 25, row_marker_picture);
    Draw_String(level_up_x + 55, level_up_y + 24, "+1 Hit Points");
    FUN_13913(level_up_x + 47, level_up_y + 35, row_marker_picture);
    Draw_String(level_up_x + 55, level_up_y + 34, "+1 Resistance");
    FUN_13913(level_up_x + 139, level_up_y + 25, row_marker_picture);
    Draw_String(level_up_x + 147, level_up_y + 24, "+1 Attack");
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
        Draw_String(level_up_x + 147, level_up_y + 34, text_buf);
    }
    y = level_up_y + 48;
    x = level_up_x + 13;
    for (i = 0; i < num_abilities; i++) {
        FUN_13913(x, y, unit_abilities->pictures[i]);
        Draw_String(x + 19, y + 5, unit_abilities->names[i]);
        x = level_up_x + 13;
        if (i != 0) {
            if (i % 2 == 1) y += 17;
            else x += 115;
        } else x += 115;
    }
}

/* Lists what a hero gains at its new level for the level-up panel: the level, +1 To Hit at levels
 * 2, 5 and 8, each hero ability's bonus where it grows, and the Caster mana; *count gets the entries. */
void far List_Hero_Level_Up_Abilities(int unit, struct Ability_List *list, int *count)
{
    long ability;
    int hero_type, i, owner, amount, show_bonus;
    char number[20];
    register int num;
    *count = 0;
    num = 0;
    hero_type = unit_list[unit].unit_type;
    owner = unit_list[unit].owner;
    strcpy(list->names[num], hero_level_names[unit_list[unit].level]);
    list->enchantments[num] = -1L;
    list->pictures[num] = ability_icon_pictures[102 + unit_list[unit].level];
    list->help_entries[num] = 0x215 + unit_list[unit].level;
    num++;
    if (unit_list[unit].level == 2 || unit_list[unit].level == 5 || unit_list[unit].level == 8) {
        strcpy(list->names[num], "+");
        amount = 1;
        itoa(amount, number, 10);
        strcat(list->names[num], number);
        strcat(list->names[num], " To Hit");
        list->enchantments[num] = -1L;
        list->pictures[num] = ability_icon_pictures[125];
        list->help_entries[num] = 0x21f;
        num++;
    }
    /* "}" after a name marks the hero ability's super form; amount stays -1 at a level where
       the ability does not grow */
    for (i = 0; i < 23; i++) {
        amount = -1;
        show_bonus = 1;
        ability = hero_stats[owner][hero_type].abilities & hero_abilities[i].flag;
        if (ability) {
            switch (ability) {
            case 1L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num], "Leadership");
                    amount = (unit_list[unit].level + 1) / 3;
                }
                break;
            case 2L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num], "Leadership");
                    strcat(list->names[num], "}");
                    amount = (unit_list[unit].level + 1) / 2;
                }
                break;
            case 8L:
                strcpy(list->names[num], "Legendary");
                amount = (unit_list[unit].level + 1) * 3;
                break;
            case 16L:
                strcpy(list->names[num], "Legendary");
                strcat(list->names[num], "}");
                amount = (unit_list[unit].level + 1) * 9 / 2;
                break;
            case 0x40L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num], "Blademaster");
                    amount = (unit_list[unit].level + 1) / 2;
                }
                break;
            case 0x80L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num], "Blademaster");
                    strcat(list->names[num], "}");
                    amount = (unit_list[unit].level + 1) * 3 / 4;
                }
                break;
            case 0x200L:
                strcpy(list->names[num], "Armsmaster");
                amount = (unit_list[unit].level + 1) * 2;
                break;
            case 0x400L:
                strcpy(list->names[num], "Armsmaster");
                strcat(list->names[num], "}");
                amount = (unit_list[unit].level + 1) * 3;
                break;
            case 0x1000L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num], "Constitution");
                    amount = unit_list[unit].level + 1;
                }
                break;
            case 0x2000L:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num], "Constitution");
                    strcat(list->names[num], "}");
                    amount = (unit_list[unit].level + 1) * 3 / 2;
                }
                break;
            case 0x8000L:
                strcpy(list->names[num], "Might");
                amount = unit_list[unit].level + 1;
                break;
            case 0x10000L:
                strcpy(list->names[num], "Might");
                strcat(list->names[num], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x40000L:
                strcpy(list->names[num], "Arcane Power");
                amount = unit_list[unit].level + 1;
                break;
            case 0x80000L:
                strcpy(list->names[num], "Arcane Power");
                strcat(list->names[num], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x200000L:
                strcpy(list->names[num], "Sage");
                strcat(list->names[num], " ");
                amount = (unit_list[unit].level + 1) * 3;
                itoa(amount, number, 10);
                strcat(list->names[num], number);
                strcat(list->names[num], " rp");
                show_bonus = 0;
                break;
            case 0x400000L:
                strcpy(list->names[num], "Sage");
                strcat(list->names[num], "}");
                strcat(list->names[num], " ");
                amount = (unit_list[unit].level + 1) * 9 / 2;
                itoa(amount, number, 10);
                strcat(list->names[num], number);
                strcat(list->names[num], " rp");
                show_bonus = 0;
                break;
            case 0x1000000L:
                strcpy(list->names[num], "Prayermaster");
                amount = unit_list[unit].level + 1;
                break;
            case 0x2000000L:
                strcpy(list->names[num], "Prayermaster");
                strcat(list->names[num], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case 0x80000000UL:
                strcpy(list->names[num], "Agility");
                amount = unit_list[unit].level + 1;
                break;
            case 0x04000000L:
                strcpy(list->names[num], "Agility");
                strcat(list->names[num], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            }
            if (amount > 0) {
                if (show_bonus == 1) {
                    itoa(amount, number, 10);
                    strcat(list->names[num], " +");
                    strcat(list->names[num], number);
                }
                list->enchantments[num] = -1L;
                list->pictures[num] = ability_icon_pictures[hero_abilities[i].picture];
                list->help_entries[num] = hero_abilities[i].help_entry;
                num++;
            }
        }
    }
    /* Caster: the hero's mana (FUN_78920 loaded the hero into battle_unit), then its full Caster
       mana in brackets when the mana is less */
    if (hero_stats[owner][hero_type].caster > 0) {
        strcpy(list->names[num], "Caster");
        strcat(list->names[num], " ");
        if (battle_unit->caster > battle_unit->mana) {
            amount = battle_unit->mana;
            itoa(amount, number, 10);
            strcat(list->names[num], number);
            strcat(list->names[num], " (");
            amount = battle_unit->caster;
            itoa(amount, number, 10);
            strcat(list->names[num], number);
            strcat(list->names[num], ")");
        } else {
            amount = battle_unit->caster;
            itoa(amount, number, 10);
            strcat(list->names[num], number);
        }
        strcat(list->names[num], " mp");
        list->enchantments[num] = -1L;
        list->pictures[num] = ability_icon_pictures[55];
        list->help_entries[num] = 0x22b;
        num++;
    }
    *count = num;
}

