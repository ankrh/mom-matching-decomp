/*
 * The group list: a window of the units on a square, to look at them or pick one for a spell.
 */
#include "GLOBALS.H"
int group_list_bottom;   /* screen y of the window's last row */
int group_list_owner;   /* wizard index; 5 for neutral (monsters, raiders) */
char unused_C2C4[2];
int group_list_count;   /* at most 9 */
int *group_list_row_controls;
int *group_list_units;  /* unit_list indices */
int group_list_unit;   /* unit_list index */
int group_list_rows_top;   /* pixels below the window's top */
int group_list_rows_left;   /* pixels right of the window's left */
int group_list_top;   /* screen y */
int group_list_left;   /* screen x */
char unused_C2D6[2];

/* Shows the units of unit's owner on its square (at most 9, another player's invisible ones left
   out) in a window zoomed out of that square, which is at screen (square_x, square_y); when pick_unit
   is 1 returns the unit clicked as a spell's target, else, or when Esc or a click outside closes it, -1. */
int far Show_Group_List(int unit, int pick_unit, int square_x, int square_y)
{
    int input, unused_hovered, skip_draw, chosen_unit, unused_block, unused_x_hotkey;
    int i, done;   /* done: 1 on Esc, -1 when a unit is picked */

    Load_Pictures_For_Group_List();
    Load_Picture_Base_Palette(group_list_top_picture);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    chosen_unit = -1;
    group_list_unit = unit;
    Set_Mouse_Regions(1, standard_mouse_regions);
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    group_list_units = Near_Allocate_Next(MAX_STACK_UNITS * sizeof(int));
    group_list_row_controls = Near_Allocate_Next(MAX_STACK_UNITS * sizeof(int));
    group_list_owner = unit_list[group_list_unit].owner;
    group_list_count = 0;
    for (i = 0; i < unit_count && group_list_count < MAX_STACK_UNITS; i++) {
        if (unit_list[i].owner == unit_list[group_list_unit].owner &&
            (unit_list[i].plane == unit_list[group_list_unit].plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == unit_list[group_list_unit].x &&
            unit_list[i].y == unit_list[group_list_unit].y) {
            if (group_list_owner != human_player && Unit_Has_Invisibility(i) == 1)
                continue;
            group_list_units[group_list_count] = i;
            group_list_count++;
        }
    }
    group_list_left = 45;
    group_list_top = 0;
    group_list_rows_left = 8;
    group_list_rows_top = 24;
    group_list_bottom = group_list_rows_top + group_list_count * 19;
    group_list_top = 97 - group_list_bottom / 2;
    group_list_bottom = group_list_top + group_list_bottom;
    unused_block = Allocate_First_Space_Block(screen_space, 1);
    Set_Draw_To_Back_Page();
    Draw_Group_List();
    Zoom_Window(group_list_left, group_list_top, group_list_left + 238, group_list_bottom + 5,
                square_x, square_y, square_x + 19, square_y + 16, 1);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Group_List, 1);
    Set_Input_Delay(1);
    Clear_Help_Regions();
    Set_Group_List_Help();
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        Add_Group_List_Controls(pick_unit);
        unused_x_hotkey = Add_Hotkey("X");
        input = Get_Input();
        unused_hovered = Get_Hovered_Control();
        if (input == group_list_escape_control) done = 1;
        for (i = 0; i < group_list_count; i++) {
            if (group_list_row_controls[i] == input) {
                chosen_unit = group_list_units[i];
                done = -1;
            }
        }
        /* BUG: a key pressed during the group list's zoom (Enter on a unit, say) acts after the
           full window has shown for one tick, not two; else nothing shows, as the next pass draws
           the window microseconds later. skip_draw is first set at the end of the first pass, so
           that pass reads a leftover value (-134 to -192 seen) and skips its drawing.
           Fixed in CP 1.60. */
        if (!done && !skip_draw) {
            Restore_Back_Page_From_Page_2();
            Draw_Group_List();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        skip_draw = 0;
    }
    screen_transition = TRANSITION_DISSOLVE;
    Disable_Redraw_Routine();
    Reset_Window();
    Clear_Controls();
    Clear_Help_Regions();
    Load_Pictures_For_Overland();
    return chosen_unit;
}

/* Draws the group list window: the owner's title in its banner color, then per unit its picture,
   name and statistics with their icons, filling help_regions for each statistic and the window. */
void far Draw_Group_List(void)
{
    int index;   /* the unit's hero slot, then a statistic's icon */
    int row_x, row_y, unit_type;
    char font_colors[6];
    int icon_picture, stat_x, stat_y, stats[5], saved_unit_type;
    int i, stat;

    /* already so since the game's start */
    if (group_list_owner == PLAYER_NEUTRAL)
        wizard_records[group_list_owner].banner = BANNER_NEUTRAL;
    font_colors[0] = banner_colors[6][wizard_records[group_list_owner].banner];
    font_colors[1] = banner_colors[6][wizard_records[group_list_owner].banner];
    font_colors[2] = banner_colors[6][wizard_records[group_list_owner].banner];
    font_colors[3] = banner_colors[6][wizard_records[group_list_owner].banner];
    font_colors[4] = banner_colors[6][wizard_records[group_list_owner].banner];
    font_colors[5] = banner_colors[6][wizard_records[group_list_owner].banner];
    Set_Font_Colors(4, font_colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0);
    for (i = 0; i < 50; i++)
        help_regions[i].help_entry = HELP_NONE;
    Set_Draw_To_Back_Page();
    Redraw_Zoom_Beam();
    Set_Window(0, 0, SCREEN_WIDTH - 1, group_list_bottom);
    Draw_Clipped_Picture(group_list_left, group_list_top, group_list_top_picture);
    Reset_Window();
    Draw_Picture(group_list_left, group_list_bottom, group_list_bottom_picture);
    if (group_list_owner == PLAYER_NEUTRAL) {
        if (unit_types[unit_list[group_list_units[0]].unit_type].abilities & ABILITY_FANTASTIC)
            strcpy(text_buf, "Rampaging Monsters");
        else
            strcpy(text_buf, "Raiders");
    } else {
        strcpy(text_buf, wizard_records[group_list_owner].name);
        strcat(text_buf, " Units");
    }
    Set_Font_Style_Outline(4, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xFC);
    Draw_String_Centered(group_list_left + 118, group_list_top + 7, text_buf);
    row_x = group_list_left + group_list_rows_left;
    row_y = group_list_top + group_list_rows_top;
    /* a row per unit: its picture and name, then melee, ranged attack, armor, hits and moves */
    for (i = 0; i < group_list_count; i++) {
        unit_type = unit_list[group_list_units[i]].unit_type;
        Draw_Unit_With_Banner(row_x, row_y, group_list_units[i],
                  unit_list[group_list_units[i]].owner == human_player ? DRAW_UNIT_SELECTED : DRAW_UNIT_OF_OTHER);
        index = unit_list[group_list_units[i]].hero_idx;
        if (index != -1)
            strcpy(text_buf, wizard_records[unit_list[group_list_units[i]].owner].heroes[index].name);
        else
            strcpy(text_buf, unit_types[unit_type].name);
        font_colors[0] = 0xC5;
        font_colors[1] = -1;
        font_colors[2] = 0x50;
        font_colors[3] = -1;
        Set_Font_Colors(2, font_colors);
        Set_Font_Style_Outline(2, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        Draw_String(row_x + 24, row_y + 5, text_buf);
        /* the unit's statistics as in battle */
        saved_unit_type = unit_list[group_list_units[i]].unit_type;
        Load_Battle_Unit(group_list_units[i], battle_unit);
        unit_list[group_list_units[i]].unit_type = saved_unit_type;
        font_colors[0] = 0xFA;
        font_colors[1] = 0xFC;
        Set_Font_Colors(1, font_colors);
        Set_Font(1, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFC);
        stat_x = group_list_left + 140;
        stat_y = row_y + 7;
        stats[0] = battle_unit->melee;
        if (battle_unit->ranged_attack_type != RANGED_NONE
            && (battle_unit->ranged_attack_type / 10 == RANGED_KIND_ROCKS
                || battle_unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES
                || battle_unit->ranged_attack_type / 10 == RANGED_KIND_MAGIC))
            stats[1] = battle_unit->range;
        else
            stats[1] = 0;
        stats[2] = battle_unit->defense;
        stats[3] = battle_unit->hit_points;
        stats[4] = battle_unit->moves / 2;
        for (stat = 0; stat < 5; stat++) {
            if (stats[stat] > 0) {
                Draw_Number_Right(stat_x, stat_y, stats[stat]);
                help_regions[i * 5 + stat].x1 = stat_x - 9;
                help_regions[i * 5 + stat].y1 = stat_y - 2;
                help_regions[i * 5 + stat].x2 = stat_x + 9;
                help_regions[i * 5 + stat].y2 = stat_y + 5;
                switch (stat) {
                case 0:
                    help_regions[i * 5 + stat].help_entry = HELP_ON_UNIT_MELEE;
                    Get_Melee_Icon(battle_unit->weapon_quality, &index);
                    icon_picture = stat_icon_pictures[index];
                    break;
                case 1:
                    help_regions[i * 5 + stat].help_entry = HELP_ON_UNIT_RANGE;
                    Get_Range_Icon(battle_unit->ranged_attack_type, &index);
                    icon_picture = stat_icon_pictures[index];
                    break;
                case 2:
                    help_regions[i * 5 + stat].help_entry = HELP_ON_UNIT_ARMOR;
                    icon_picture = stat_icon_pictures[STAT_ICON_DEFENSE];
                    break;
                case 3:
                    help_regions[i * 5 + stat].help_entry = HELP_ON_UNIT_HITS;
                    icon_picture = stat_icon_pictures[STAT_ICON_HITS];
                    break;
                case 4:
                    help_regions[i * 5 + stat].help_entry = HELP_ON_UNIT_MOVES;
                    Get_Movement_Icon(battle_unit->movement_flags, &index);
                    icon_picture = stat_icon_pictures[index];
                    break;
                }
                Draw_Picture(stat_x + 1, stat_y - 2, icon_picture);
                VGA_Draw_Line(stat_x + 1, stat_y - 1, stat_x + 1, stat_y + 5, 0xC5);
                VGA_Draw_Line(stat_x + 1, stat_y + 5, stat_x + 9, stat_y + 5, 0xF6);
            }
            stat_x += 20;
        }
        row_y += 19;
    }
    /* the last help region is the whole window */
    help_regions[group_list_count * 5].x1 = group_list_left;
    help_regions[group_list_count * 5].y1 = group_list_top;
    help_regions[group_list_count * 5].x2 = group_list_left + 237;
    help_regions[group_list_count * 5].y2 = group_list_bottom + 4;
    help_regions[group_list_count * 5].help_entry = HELP_ON_UNIT_LIST;
    Step_Unit_Glow();
}

/* Adds the group list's controls: when pick_unit is 1 (a spell's target), a click area per unit
   row and one over the whole window; always a full-screen Esc area that closes the list. */
void far Add_Group_List_Controls(int pick_unit)
{
    int row_x;
    int i, row_y;

    for (i = 0; i < MAX_STACK_UNITS; i++)
        group_list_row_controls[i] = NO_CONTROL;
    unused_group_list_control = NO_CONTROL;
    if (pick_unit == 1) {
        row_x = group_list_left + group_list_rows_left;
        row_y = group_list_top + group_list_rows_top;
        for (i = 0; i < group_list_count; i++) {
            group_list_row_controls[i] = Add_Click_Area(row_x, row_y, row_x + 222, row_y + 18, "", -1);
            row_y += 19;
        }
        unused_group_list_control = Add_Click_Area(group_list_left, group_list_top, group_list_left + 237,
            group_list_bottom + 4, "", -1);
    }
    group_list_escape_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
}
