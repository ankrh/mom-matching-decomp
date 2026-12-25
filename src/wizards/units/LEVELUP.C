/*
 * A hero of the human player gaining a level, and the panel that shows it.
 */
#include "GLOBALS.H"
int unused_combat_screen_changed;
int hero_portrait_pic;
int level_up_bottom_pic;
int level_up_top_pic;
int level_up_y;
int level_up_x;
int level_up_unit;

/* Raises the human player's hero one level and shows the level-up panel over the main screen, with
 * the level-up music, until a click or Esc. Returns 0 at once for a hero already a Demi-God. */
int far Show_Hero_Level_Up(int unit)
{
    int done, control, screen_control, y, unused_bottom, music;
    int i, x;

    if (unit_list[unit].level > HERO_LEVEL_SUPER_HERO) return 0;
    Fade_Music_And_Stop_Sound();
    Reset_Screen_Space();
    Redraw_And_Show_Main_Screen();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Load_Pictures_For_Unit_View();
    level_up_unit = unit;
    level_up_x = 31;
    level_up_y = 41;
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Hero_Level_Up_Panel, 1);
    unit_list[level_up_unit].level += 1;
    Load_Battle_Unit(unit, battle_unit);
    level_up_top_pic = Load_LBX_Entry_Into_Space("RELOAD", 23, screen_space);
    level_up_bottom_pic = Append_LBX_Entry_To_Space("RELOAD", 24, screen_space);
    hero_portrait_pic = Append_LBX_Entry_To_Space("PORTRAIT", battle_unit->portrait, screen_space);
    if (settings.event_music == 1) {
        music = Load_LBX_Entry_Into_Space("MUSIC", MUSIC_LEVEL_UP, music_buf);
        Play_Music_Or_Sound(music);
    }
    text_buf = Near_Allocate_First(100);
    unit_abilities = Near_Allocate_Next(sizeof(struct Ability_List));
    num_abilities = 0;
    List_Hero_Level_Up_Abilities(unit, unit_abilities, &num_abilities);
    /* the ability controls and help regions hold 8 */
    if (num_abilities > ABILITIES_PER_PAGE) num_abilities = ABILITIES_PER_PAGE;
    Clear_Help_Regions();
    Set_Hero_Level_Up_Help();
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        /* the abilities in two columns, as Draw_Hero_Level_Up_Panel draws them */
        x = level_up_x + 13;
        y = level_up_y + 48;
        for (i = 0; i < num_abilities; i++) {
            ability_picture_controls[i] = Add_Picture_Area(x, y, unit_abilities->pictures[i], "",
                unit_abilities->help_entries[i]);
            help_regions[i].help_entry = unit_abilities->help_entries[i];
            ability_name_controls[i] = Add_Click_Area(x + 19, y + 5, x + 93, y + 13, "",
                unit_abilities->help_entries[i]);
            x = level_up_x + 13;
            if (i != 0) {
                if (i % 2 == 1) y += 17;
                else x += 115;
            } else x += 115;
        }
        unused_bottom = level_up_y + ((num_abilities + 1) / 2) * 17 + 49;
        screen_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        control = Get_Input();
        for (i = 0; i < num_abilities; i++) {
            if (ability_picture_controls[i] == control || ability_name_controls[i] == control) {
                done = -1;
                break;
            }
        }
        if (control == screen_control) done = -1;
        if (!done) {
            Restore_Back_Page_From_Page_2();
            Draw_Hero_Level_Up_Panel();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Load_Pictures_For_Overland();
    Clear_Help_Regions();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Reset_Screen_Space();
    Dissolve_To_Main_Screen();
    Play_Background_Music();
    /* LATENT BUG: a caller asking whether the hero's level-up was shown would get a random answer.
       Show_Hero_Level_Up ends without a return, so after leveling a hero it returns whatever AX
       holds; its one caller, End_Of_Turn_Unit_Effects, ignores the result. */
}

/* Draws the level-up panel of the hero Show_Hero_Level_Up leveled up: its portrait, "has made a level", the
 * Hit Points, Resistance, Attack and (at Myrmidon, Commander, Lord, Super Hero) Defense gains, and the
 * listed abilities. */
void far Draw_Hero_Level_Up_Panel(void)
{
    char font_colors[6];
    int owner, y;
    char number[6];
    int unused_level, defense_bonus, bottom;
    int i, x;

    owner = unit_list[level_up_unit].owner;
    unused_level = unit_list[level_up_unit].level;
    Set_Draw_To_Back_Page();
    bottom = level_up_y + ((num_abilities + 1) / 2) * 17 + 49;
    Set_Window(level_up_x, level_up_y, level_up_x + 250, bottom);
    Draw_Clipped_Picture(level_up_x, level_up_y, level_up_top_pic);
    Draw_Picture(level_up_x, bottom, level_up_bottom_pic);
    Draw_Picture(level_up_x + 10, level_up_y + 10, hero_portrait_pic);
    font_colors[0] = 0xF0; font_colors[1] = 0xB2; font_colors[2] = 0xB3; font_colors[3] = 0xB4; font_colors[4] = 0xB4;
    Set_Font_Colors(4, font_colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xF0);
    strcpy(text_buf, wizard_records[owner].heroes[unit_list[level_up_unit].hero_idx].name);
    strcat(text_buf, " has made a level.");
    Draw_String(level_up_x + 48, level_up_y + 9, text_buf);
    font_colors[0] = 0xF0; font_colors[1] = 0xB2; font_colors[2] = 0xB2; font_colors[3] = 0xB2; font_colors[4] = 0xB2;
    Set_Font_Colors(2, font_colors);
    Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xF0);
    Draw_Picture(level_up_x + 47, level_up_y + 25, row_marker_picture);
    Draw_String(level_up_x + 55, level_up_y + 24, "+1 Hit Points");
    Draw_Picture(level_up_x + 47, level_up_y + 35, row_marker_picture);
    Draw_String(level_up_x + 55, level_up_y + 34, "+1 Resistance");
    Draw_Picture(level_up_x + 139, level_up_y + 25, row_marker_picture);
    Draw_String(level_up_x + 147, level_up_y + 24, "+1 Attack");
    defense_bonus = -1;
    switch (unit_list[level_up_unit].level) {
    case HERO_LEVEL_MYRMIDON:
    case HERO_LEVEL_COMMANDER:
    case HERO_LEVEL_LORD:
    case HERO_LEVEL_SUPER_HERO:
        defense_bonus = 1;
        break;
    }
    if (defense_bonus != -1) {
        Draw_Picture(level_up_x + 139, level_up_y + 35, row_marker_picture);
        itoa(defense_bonus, number, 10);
        strcpy(text_buf, "+");
        strcat(text_buf, number);
        strcat(text_buf, " Defense");
        Draw_String(level_up_x + 147, level_up_y + 34, text_buf);
    }
    y = level_up_y + 48;
    x = level_up_x + 13;
    for (i = 0; i < num_abilities; i++) {
        Draw_Picture(x, y, unit_abilities->pictures[i]);
        Draw_String(x + 19, y + 5, unit_abilities->names[i]);
        x = level_up_x + 13;
        if (i != 0) {
            if (i % 2 == 1) y += 17;
            else x += 115;
        } else x += 115;
    }
}

/* Lists what a hero gains at its new level for the level-up panel: the level's name, +1 To Hit at
 * Captain, Lord and Demi-God, each hero ability's bonus where it grows, and the Caster mana; *count
 * gets the entries.
 * Changed in CP 1.60 (IW007): the level-up panel writes "+1 to Hit", not "+1 To Hit". */
void far List_Hero_Level_Up_Abilities(int unit, struct Ability_List *list, int *count)
{
    long ability;
    int hero_type, i, owner, amount, show_bonus;
    char number[20];
    register int num_listed;

    *count = 0;
    num_listed = 0;
    hero_type = unit_list[unit].unit_type;
    owner = unit_list[unit].owner;
    strcpy(list->names[num_listed], hero_level_names[unit_list[unit].level]);
    list->enchantments[num_listed] = LISTED_ABILITY;
    list->pictures[num_listed] = ability_icon_pictures[ICON_FIRST_LEVEL + unit_list[unit].level];
    list->help_entries[num_listed] = HELP_ON_FIRST_HERO_LEVEL + unit_list[unit].level;
    num_listed++;
    /* Captain, Lord and Demi-God get +1 To Hit */
    if (unit_list[unit].level == HERO_LEVEL_CAPTAIN || unit_list[unit].level == HERO_LEVEL_LORD
        || unit_list[unit].level == HERO_LEVEL_DEMI_GOD) {
        strcpy(list->names[num_listed], "+");
        amount = 1;
        itoa(amount, number, 10);
        strcat(list->names[num_listed], number);
        strcat(list->names[num_listed], " To Hit");
        list->enchantments[num_listed] = LISTED_ABILITY;
        list->pictures[num_listed] = ability_icon_pictures[ICON_TO_HIT_BONUS];
        list->help_entries[num_listed] = HELP_ON_TO_HIT_BONUS;
        num_listed++;
    }
    /* "}" after a name marks the hero ability's super form (as in the unit
       view); amount stays -1 for an ability not to be listed */
    /* BUG: the level-up panel lists Leadership, Blademaster and Constitution at the wrong levels: Blademaster
       at Captain, Champion, Grand Lord and Demi-God, where its bonus is the same as before, and not at
       Myrmidon, Commander, Lord and Super Hero, where it grows. level is even at the levels tested for,
       but these bonuses go by level + 1: Blademaster's halves grow at odd levels, Leadership's thirds at
       every third level and Constitution at every one. */
    for (i = 0; i < NUM_HERO_ABILITIES; i++) {
        amount = -1;
        show_bonus = 1;
        ability = hero_stats[owner][hero_type].abilities & hero_abilities[i].flag;
        if (ability) {
            switch (ability) {
            case HERO_LEADERSHIP:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num_listed], "Leadership");
                    amount = (unit_list[unit].level + 1) / 3;
                }
                break;
            case HERO_SUPER_LEADERSHIP:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num_listed], "Leadership");
                    strcat(list->names[num_listed], "}");
                    amount = (unit_list[unit].level + 1) / 2;
                }
                break;
            case HERO_LEGENDARY:
                strcpy(list->names[num_listed], "Legendary");
                amount = (unit_list[unit].level + 1) * 3;
                break;
            case HERO_SUPER_LEGENDARY:
                strcpy(list->names[num_listed], "Legendary");
                strcat(list->names[num_listed], "}");
                amount = (unit_list[unit].level + 1) * 9 / 2;
                break;
            case HERO_BLADEMASTER:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num_listed], "Blademaster");
                    amount = (unit_list[unit].level + 1) / 2;
                }
                break;
            case HERO_SUPER_BLADEMASTER:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num_listed], "Blademaster");
                    strcat(list->names[num_listed], "}");
                    amount = (unit_list[unit].level + 1) * 3 / 4;
                }
                break;
            case HERO_ARMSMASTER:
                strcpy(list->names[num_listed], "Armsmaster");
                amount = (unit_list[unit].level + 1) * 2;
                break;
            case HERO_SUPER_ARMSMASTER:
                strcpy(list->names[num_listed], "Armsmaster");
                strcat(list->names[num_listed], "}");
                amount = (unit_list[unit].level + 1) * 3;
                break;
            case HERO_CONSTITUTION:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num_listed], "Constitution");
                    amount = unit_list[unit].level + 1;
                }
                break;
            case HERO_SUPER_CONSTITUTION:
                if (unit_list[unit].level % 2 == 0) {
                    strcpy(list->names[num_listed], "Constitution");
                    strcat(list->names[num_listed], "}");
                    amount = (unit_list[unit].level + 1) * 3 / 2;
                }
                break;
            case HERO_MIGHT:
                strcpy(list->names[num_listed], "Might");
                amount = unit_list[unit].level + 1;
                break;
            case HERO_SUPER_MIGHT:
                strcpy(list->names[num_listed], "Might");
                strcat(list->names[num_listed], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case HERO_ARCANE_POWER:
                strcpy(list->names[num_listed], "Arcane Power");
                amount = unit_list[unit].level + 1;
                break;
            case HERO_SUPER_ARCANE_POWER:
                strcpy(list->names[num_listed], "Arcane Power");
                strcat(list->names[num_listed], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case HERO_SAGE:
                strcpy(list->names[num_listed], "Sage");
                strcat(list->names[num_listed], " ");
                amount = (unit_list[unit].level + 1) * 3;
                itoa(amount, number, 10);
                strcat(list->names[num_listed], number);
                strcat(list->names[num_listed], " rp");
                show_bonus = 0;
                break;
            case HERO_SUPER_SAGE:
                strcpy(list->names[num_listed], "Sage");
                strcat(list->names[num_listed], "}");
                strcat(list->names[num_listed], " ");
                amount = (unit_list[unit].level + 1) * 9 / 2;
                itoa(amount, number, 10);
                strcat(list->names[num_listed], number);
                strcat(list->names[num_listed], " rp");
                show_bonus = 0;
                break;
            case HERO_PRAYERMASTER:
                strcpy(list->names[num_listed], "Prayermaster");
                amount = unit_list[unit].level + 1;
                break;
            case HERO_SUPER_PRAYERMASTER:
                strcpy(list->names[num_listed], "Prayermaster");
                strcat(list->names[num_listed], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            case HERO_AGILITY:
                strcpy(list->names[num_listed], "Agility");
                amount = unit_list[unit].level + 1;
                break;
            case HERO_SUPER_AGILITY:
                strcpy(list->names[num_listed], "Agility");
                strcat(list->names[num_listed], "}");
                amount = (unit_list[unit].level + 1) * 3 / 2;
                break;
            }
            if (amount > 0) {
                if (show_bonus == 1) {
                    itoa(amount, number, 10);
                    strcat(list->names[num_listed], " +");
                    strcat(list->names[num_listed], number);
                }
                list->enchantments[num_listed] = LISTED_ABILITY;
                list->pictures[num_listed] = ability_icon_pictures[hero_abilities[i].picture];
                list->help_entries[num_listed] = hero_abilities[i].help_entry;
                num_listed++;
            }
        }
    }
    /* Caster: the hero's mana (Show_Hero_Level_Up loaded the hero into battle_unit), then its full Caster
       mana in brackets when the mana is less */
    if (hero_stats[owner][hero_type].caster > 0) {
        strcpy(list->names[num_listed], "Caster");
        strcat(list->names[num_listed], " ");
        if (battle_unit->caster > battle_unit->mana) {
            amount = battle_unit->mana;
            itoa(amount, number, 10);
            strcat(list->names[num_listed], number);
            strcat(list->names[num_listed], " (");
            amount = battle_unit->caster;
            itoa(amount, number, 10);
            strcat(list->names[num_listed], number);
            strcat(list->names[num_listed], ")");
        } else {
            amount = battle_unit->caster;
            itoa(amount, number, 10);
            strcat(list->names[num_listed], number);
        }
        strcat(list->names[num_listed], " mp");
        list->enchantments[num_listed] = LISTED_ABILITY;
        list->pictures[num_listed] = ability_icon_pictures[ICON_CASTER];
        list->help_entries[num_listed] = HELP_ON_CASTER;
        num_listed++;
    }
    *count = num_listed;
}
