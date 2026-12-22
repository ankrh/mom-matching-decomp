#include "MOM.H"
int shortage_flash; /* 0: negative gold, food and mana cycle red; -1 off (end of turn, hire screens) */
char g_C094[4];
/* Sets minimap_picture to the result of Allocate_First_Space_Block(screen_space, 0x12f). */
void far FUN_4A5D0(void)
{
    minimap_picture = Allocate_First_Space_Block(screen_space, 0x12f);
}

/* Sets minimap_picture to the result of Allocate_First_Space_Block(screen_space, 0x12f). */
void far FUN_4A5E7(void)
{
    minimap_picture = Allocate_First_Space_Block(screen_space, 0x12f);
}

/* Builds minimap_picture, the main screen's 58 by 30 minimap, round the square at the center of
   the 12 by 10 map view. */
void far Build_Main_Screen_Minimap(void)
{
    int origin_x;
    int origin_y;
    int width;
    int height;

    width = 58;
    height = 30;
    Set_Minimap_Size(width, height);
    Get_Minimap_Origin(&origin_x, &origin_y, (map_view_x + 6) % 60, map_view_y + 5, width, height);
    Build_Minimap(origin_x, origin_y, map_plane, minimap_picture, width, height, 0, 0, 0);
}

/* Draws the main screen's income panel when no group is selected: the human player's net Gold,
   Food and Mana a turn, a shortage flashing red, and the lasting conjunction, moon or Mana Short. */
void far Draw_Income_Panel(void)
{
    int gold, food, mana;
    char colors[4];
    int unused[6];  /* filled but never read; kept for the stack frame */
    int event;      /* the event shown: 0 Blue, 1 Red, 2 Green Conjunction, 3 Bad Moon, 4 Good Moon, 5 Mana Short; -1 none */
    int i;

    help_regions[15].help_entry = -1;
    help_regions[16].help_entry = -1;
    help_regions[24].help_entry = -1;
    if (num_cur_group_units >= 1)
        return;
    help_regions[7].help_entry = -1;
    help_regions[8].help_entry = -1;
    help_regions[9].help_entry = -1;
    help_regions[10].help_entry = -1;
    help_regions[15].help_entry = 0xe9;
    help_regions[16].help_entry = 0xea;
    help_regions[24].help_entry = 0xeb;
    Draw_Picture(0xf0, 0x4c, income_panel_picture);
    Wizard_Net_Income(human_player, &gold, &food, &mana);
    colors[0] = 0xc6;  /* the palette color Cycle_Palette_Color flashes below */
    colors[1] = 0xc6;
    colors[2] = 0xc6;
    Set_Font_Colors(0, colors);
    Set_Text_Shadow_Color(0);

    if (gold < 0) {
        if (shortage_flash > -1)
            Set_Font_Style_Outline(0, 15, 0, 0);
        else
            Set_Font_Style_Outline(0, 2, 0, 0);
        Set_Text_Background_Color(0);
    } else {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Text_Background_Color(0xb8);
    }
    Draw_Number_Right(0x111, 0x65, gold);
    Draw_String(0x116, 0x65, "Gold");

    if (food < 0) {
        if (shortage_flash > -1)
            Set_Font_Style_Outline(0, 15, 0, 0);
        else
            Set_Font_Style_Outline(0, 2, 0, 0);
        Set_Text_Background_Color(0);
    } else {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Text_Background_Color(0xb8);
    }
    Draw_Number_Right(0x111, 0x85, food);
    Draw_String(0x116, 0x85, "Food");

    if (mana < 0) {
        if (shortage_flash > -1)
            Set_Font_Style_Outline(0, 15, 0, 0);
        else
            Set_Font_Style_Outline(0, 2, 0, 0);
        Set_Text_Background_Color(0);
    } else {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Text_Background_Color(0xb8);
    }
    Draw_Number_Right(0x111, 0xa5, mana);
    Draw_String(0x116, 0xa5, "Mana");

    Set_Font_Space_Width(1);
    event = 0;
    for (i = 0; i < 6; i++)
        unused[i] = -1;
    help_regions[18].help_entry = -1;
    help_regions[19].help_entry = -1;
    help_regions[20].help_entry = -1;
    help_regions[21].help_entry = -1;
    help_regions[22].help_entry = -1;
    help_regions[23].help_entry = -1;
    event = -1;
    /* a later event is drawn over an earlier one; the Blue Conjunction's row is one pixel higher */
    if (random_events->blue_conjunction_status == 2) {
        colors[0] = 0;
        colors[1] = 0xac;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Draw_String_Centered(0x118, 0x9d, "Conjunction");
        event = 0;
    }
    if (random_events->red_conjunction_status == 2) {
        colors[0] = 0;
        colors[1] = 0xc9;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Draw_String_Centered(0x118, 0x9e, "Conjunction");
        event = 1;
    }
    if (random_events->green_conjunction_status == 2) {
        colors[0] = 0;
        colors[1] = 0xd9;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Draw_String_Centered(0x118, 0x9e, "Conjunction");
        event = 2;
    }
    if (random_events->bad_moon_status == 2) {
        colors[0] = 0;
        colors[1] = 9;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Draw_String_Centered(0x118, 0x9e, "Bad Moon");
        event = 3;
    }
    if (random_events->good_moon_status == 2) {
        colors[0] = 0;
        colors[1] = 15;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Draw_String_Centered(0x118, 0x9e, "Good Moon");
        event = 4;
    }
    if (random_events->mana_short_status == 2) {
        colors[0] = 0;
        colors[1] = 0x7b;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Draw_String_Centered(0x118, 0x9e, "Mana Short");
        event = 5;
    }
    if (event > -1) {
        help_regions[event + 18].help_entry = event + 0x302;
        help_regions[event + 18].x1 = 0x104;
        help_regions[event + 18].y1 = 0x9d;
        help_regions[event + 18].x2 = 0x12c;
        help_regions[event + 18].y2 = 0xa3;
    }
    if (shortage_flash > -1)
        Cycle_Palette_Color(0xc6, 0x28, 0, 0, 0x3f, 0, 0, 3);
}

/* Draws the main screen's Next Turn panel, with its help, once all the human player's units have
   moved: the button pressed while the turn is ending (cur_screen -1), else the units' glow steps on. */
void far Draw_Next_Turn_Panel(void)
{
    help_regions[11].help_entry = -1;
    if (all_units_moved == 1) {
        help_regions[11].help_entry = 0xe5;
        Draw_Picture(0xf0, 0xad, next_turn_panel_picture);
        Hide_Active_Group();
        if (cur_screen == -1)
            Draw_Picture(0xf6, 0xb2, next_turn_pressed_picture);
        else
            Step_Unit_Glow();
    }
}

/* Stops negative gold, food and mana flashing red in the main screen's panel (end of turn, hire screens, spell book). */
void far Stop_Shortage_Flash(void)
{
    shortage_flash = -1;
}

/* Lets negative gold, food and mana flash red in the main screen's panel again. */
void far Start_Shortage_Flash(void)
{
    shortage_flash = 0;
}

/* Draws the main screen's group order buttons disabled, when no group is selected or a spell's
   target is being chosen: Done, Patrol, Wait and the special action, blank when there is none. */
void far Draw_Disabled_Order_Buttons(void)
{
    Set_Picture_Frame(group_done_disabled_picture, 0);
    Draw_Picture(0xf6, 0xb0, group_done_disabled_picture);
    Set_Picture_Frame(group_patrol_disabled_picture, 0);
    Draw_Picture(0x118, 0xb0, group_patrol_disabled_picture);
    Set_Picture_Frame(group_wait_disabled_picture, 0);
    Draw_Picture(0xf6, 0xba, group_wait_disabled_picture);
    if (special_action != -1) {
        Set_Picture_Frame(special_action_disabled_picture, 0);
        Draw_Picture(0x118, 0xba, special_action_disabled_picture);
    } else {
        Set_Picture_Frame(no_special_action_picture, 0);
        Draw_Picture(0x118, 0xba, no_special_action_picture);
    }
}

/* Gives the box of the idx-th unit in the main screen's group window, three to a row. */
void far Get_Group_Unit_Box(register int idx, register int *x1, register int *y1, int *x2, int *y2)
{
    *x1 = group_grid_left + (idx % 3) * 23;
    *y1 = group_grid_top + (idx / 3) * 29;
    *x2 = *x1 + 22;
    *y2 = *y1 + 28;
}

/*
 * If any of the num_cur_group_units units in cur_group_units has f_0B 3, builds a path for unit's
 * stack into path_x/path_y (Find_Group_Path, or Get_Wrapped_Line_Path toward f_1D, f_1E), drops the
 * steps up to the unit's own position, and sets path_shown when steps remain; returns 0 when there
 * is none.
 */
int far FUN_4AC99(int unit)
{
    int count;
    int x, y, f09, f0A;
    int result, n, f03, f1D, f1E, found;
    int path[6];
    int units[9];
    int buf[9];
    register int i;

    x = unit_list[unit].x;
    y = unit_list[unit].y;
    f09 = unit_list[unit].dest_x;
    f0A = unit_list[unit].dest_y;
    f03 = unit_list[unit].owner;
    n = num_cur_group_units;
    count = 0;
    for (i = 0; i < n; i++) {
        units[i] = cur_group_units[i].unit;
        if (unit_list[units[i]].order == 3)
            count++;
    }
    if (count < 1)
        return 0;
    Get_Group_Move_Types(path, units, n);
    result = List_Units_Needing_Transport(n, units, buf);
    if (unit_list[unit].road_turns_left == -1) {
        num_path_steps = Find_Group_Path(path[0], path[1], path[2], path[3], path[4], path[5],
            x, y, f09, f0A, map_plane, path_x, path_y, path_move_costs, 1, 0x1e, result, n, f03);
    } else {
        f1D = unit_list[unit].road_from_x;
        f1E = unit_list[unit].road_from_y;
        num_path_steps = Get_Wrapped_Line_Path(f1D, f1E, f09, f0A, path_x, path_y, 0x3c);
        found = -1;
        for (i = 0; i < num_path_steps; i++) {
            if (path_x[i] == x && path_y[i] == y) {
                found = i;
                break;
            }
        }
        if (found != -1) {
            num_path_steps = num_path_steps - found - 1;
            for (i = 0; i < num_path_steps; i++) {
                path_x[i] = path_x[found + i + 1];
                path_y[i] = path_y[found + i + 1];
            }
        }
    }
    if (num_path_steps > 0)
        path_shown = 1;
}

/* Marks the group's path on the map view: a path marker on each of its num_steps squares that is
   in view. */
void far Draw_Path_Markers(int num_steps, signed char *steps_x, signed char *steps_y)
{
    int x, y;
    register int i;

    for (i = 0; i < num_steps; i++) {
        x = steps_x[i];
        y = steps_y[i];
        if (Square_To_Map_View_Position(map_view_x, map_view_y, &x, &y) == 1)
            Draw_Picture(x + 8, y + 6, path_marker_picture);
    }
}

