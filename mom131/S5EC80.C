/*
 * FUN_5EC80: shows a list of units at the selected unit's location and returns the chosen unit.
 * FUN_5EF82: draws a unit list and its statistics, and sets up their help regions.
 * Add_Group_List_Controls: adds the group list's controls: a click area per unit row when a unit is to be picked, and Esc.
 */
#include "MOM.H"
int group_list_bottom;   /* screen y of the window's last row */
int group_list_owner;   /* wizard index; 5 for neutral (monsters, raiders) */
char g_C2C4[2];
int group_list_count;   /* at most 9 */
int *group_list_row_controls;
int *group_list_units;  /* unit_list indices */
int group_list_unit;   /* unit_list index */
int group_list_rows_top;   /* pixels below the window's top */
int group_list_rows_left;   /* pixels right of the window's left */
int group_list_top;   /* screen y */
int group_list_left;   /* screen x */
char g_C2D6[2];
int far FUN_5EC80(int p1, int p2, int p3, int p4)
{
    int click, other, flag, result, saved, key;
    register int i, done;
    FUN_3A663();
    FUN_138DC(group_list_top_picture);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    result = -1;
    group_list_unit = p1;
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    text_buf = FUN_07AD2(100);
    text_part_buf = FUN_07B09(100);
    group_list_units = FUN_07B09(18);
    group_list_row_controls = FUN_07B09(18);
    group_list_owner = unit_list[group_list_unit].owner;
    group_list_count = 0;
    for (i = 0; i < unit_count && group_list_count < 9; i++) {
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
    saved = FUN_07D1E(screen_space, 1);
    Set_Draw_To_Back_Page();
    FUN_5EF82();
    FUN_D1167(group_list_left, group_list_top, group_list_left + 238, group_list_bottom + 5, p3, p4, p3 + 19, p4 + 16, 1);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_5EF82, 1);
    Set_Input_Delay(1);
    Clear_Help_Regions();
    Set_Group_List_Help();
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        Add_Group_List_Controls(p2);
        key = Add_Hotkey("X");
        click = FUN_1FC38();
        other = Get_Hovered_Control();
        if (click == group_list_escape_control) done = 1;
        for (i = 0; i < group_list_count; i++) {
            if (group_list_row_controls[i] == click) {
                result = group_list_units[i];
                done = -1;
            }
        }
        if (!done && !flag) {
            Restore_Back_Page_From_Page_2();
            FUN_5EF82();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
        flag = 0;
    }
    screen_transition = 3;
    Disable_Redraw_Routine();
    Reset_Window();
    Clear_Controls();
    Clear_Help_Regions();
    FUN_3A631();
    return result;
}

void far FUN_5EF82(void)
{
    int a, x, y, kind;
    char colors[6];
    int image, px, py, values[5], saved;
    register int i, j;

    if (group_list_owner == 5)
        wizard_records[group_list_owner].banner = 5;
    colors[0] = banner_colors[6][wizard_records[group_list_owner].banner];
    colors[1] = banner_colors[6][wizard_records[group_list_owner].banner];
    colors[2] = banner_colors[6][wizard_records[group_list_owner].banner];
    colors[3] = banner_colors[6][wizard_records[group_list_owner].banner];
    colors[4] = banner_colors[6][wizard_records[group_list_owner].banner];
    colors[5] = banner_colors[6][wizard_records[group_list_owner].banner];
    Set_Font_Colors(4, colors);
    Set_Font_Style_Shadow_Down(4, 15, 0, 0);
    Set_Text_Shadow_Color(0);
    for (i = 0; i < 50; i++)
        help_regions[i].help_entry = -1;
    Set_Draw_To_Back_Page();
    FUN_D1503();
    Set_Window(0, 0, 319, group_list_bottom);
    FUN_13A01(group_list_left, group_list_top, group_list_top_picture);
    Reset_Window();
    FUN_13913(group_list_left, group_list_bottom, group_list_bottom_picture);
    if (group_list_owner == 5) {
        if (unit_types[unit_list[group_list_units[0]].unit_type].abilities & 1)
            strcpy(text_buf, "Rampaging Monsters");
        else
            strcpy(text_buf, "Raiders");
    } else {
        strcpy(text_buf, wizard_records[group_list_owner].name);
        strcat(text_buf, " Units");
    }
    Set_Font_Style_Outline(4, 15, 0, 0);
    Set_Text_Shadow_Color(252);
    Draw_String_Centered(group_list_left + 118, group_list_top + 7, text_buf);
    x = group_list_left + group_list_rows_left;
    y = group_list_top + group_list_rows_top;
    for (i = 0; i < group_list_count; i++) {
        kind = unit_list[group_list_units[i]].unit_type;
        FUN_498CB(x, y, group_list_units[i],
                  unit_list[group_list_units[i]].owner == human_player ? 1 : 3);
        a = unit_list[group_list_units[i]].hero_idx;
        if (a != -1)
            strcpy(text_buf, wizard_records[(int)unit_list[group_list_units[i]].owner].heroes[a].name);
        else
            strcpy(text_buf, unit_types[kind].name);
        colors[0] = 0xC5;
        colors[1] = -1;
        colors[2] = 0x50;
        colors[3] = -1;
        Set_Font_Colors(2, colors);
        Set_Font_Style_Outline(2, 15, 0, 0);
        Set_Text_Shadow_Color(251);
        Draw_String(x + 24, y + 5, text_buf);
        saved = unit_list[group_list_units[i]].unit_type;
        Load_Battle_Unit(group_list_units[i], battle_unit);
        unit_list[group_list_units[i]].unit_type = saved;
        colors[0] = 0xFA;
        colors[1] = 0xFC;
        Set_Font_Colors(1, colors);
        Set_Font(1, 15, 0, 0);
        Set_Text_Shadow_Color(252);
        px = group_list_left + 140;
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
                Draw_Number_Right(px, py, values[j]);
                help_regions[i * 5 + j].x1 = px - 9;
                help_regions[i * 5 + j].y1 = py - 2;
                help_regions[i * 5 + j].x2 = px + 9;
                help_regions[i * 5 + j].y2 = py + 5;
                switch (j) {
                case 0:
                    help_regions[i * 5 + j].help_entry = 383;
                    Get_Melee_Icon(battle_unit->weapon_quality, &a);
                    image = stat_icon_pictures[a];
                    break;
                case 1:
                    help_regions[i * 5 + j].help_entry = 387;
                    Get_Range_Icon(battle_unit->ranged_attack_type, &a);
                    image = stat_icon_pictures[a];
                    break;
                case 2:
                    help_regions[i * 5 + j].help_entry = 393;
                    image = stat_icon_pictures[9];
                    break;
                case 3:
                    help_regions[i * 5 + j].help_entry = 395;
                    image = stat_icon_pictures[10];
                    break;
                case 4:
                    help_regions[i * 5 + j].help_entry = 382;
                    Get_Movement_Icon((signed char)battle_unit->movement_flags, &a);
                    image = stat_icon_pictures[a];
                    break;
                }
                FUN_13913(px + 1, py - 2, image);
                VGA_Draw_Line(px + 1, py - 1, px + 1, py + 5, 197);
                VGA_Draw_Line(px + 1, py + 5, px + 9, py + 5, 246);
            }
            px += 20;
        }
        y += 19;
    }
    help_regions[group_list_count * 5].x1 = group_list_left;
    help_regions[group_list_count * 5].y1 = group_list_top;
    help_regions[group_list_count * 5].x2 = group_list_left + 237;
    help_regions[group_list_count * 5].y2 = group_list_bottom + 4;
    help_regions[group_list_count * 5].help_entry = 503;
    Step_Unit_Glow();
}

/* Adds the group list's controls: when pick_unit is 1 (a spell's target), a click area per unit
   row and one over the whole window; always a full-screen Esc area that closes the list. */
void far Add_Group_List_Controls(int pick_unit)
{
    int row_x;
    register int i, row_y;

    for (i = 0; i < 9; i++)
        group_list_row_controls[i] = -1000;
    group_list_control = -1000;
    if (pick_unit == 1) {
        row_x = group_list_left + group_list_rows_left;
        row_y = group_list_top + group_list_rows_top;
        for (i = 0; i < group_list_count; i++) {
            /* "X" + 1 is "X"'s terminator, an empty hotkey sharing the caller's string */
            group_list_row_controls[i] = Add_Click_Area(row_x, row_y, row_x + 222, row_y + 18, "X" + 1, -1);
            row_y += 19;
        }
        group_list_control = Add_Click_Area(group_list_left, group_list_top, group_list_left + 237, group_list_bottom + 4, "X" + 1, -1);
    }
    group_list_escape_control = Add_Click_Area(0, 0, 319, 199, "\033", -1);
}

