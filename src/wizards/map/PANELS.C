/*
 * The panels beside the overland map: income, Next Turn, disabled group buttons and the minimap; and
 * the marks of a group's path on the map.
 */
#include "GLOBALS.H"
int shortage_flash; /* 0: negative gold, food and mana cycle red; -1 off (end of turn, offers, spell book) */
char unused_C094[4];

/* Frees everything in screen_space but the main screen's minimap_picture, allocated first in it
   again (0x12F paragraphs); screens call it before allocating their own buffers and as they close. */
void far Reset_Screen_Space(void)
{
    minimap_picture = Allocate_First_Space_Block(screen_space, 0x12F);
}

/* The same as Reset_Screen_Space: the main screen calls it as it opens and as it comes back from a window or
   a move, to allocate its minimap_picture first in an emptied screen_space. */
void far Allocate_Main_Screen_Minimap(void)
{
    minimap_picture = Allocate_First_Space_Block(screen_space, 0x12F);
}

/* Builds minimap_picture, the main screen's 58 by 30 minimap, round the square at the center of
   the 12 by 10 map view. */
void far Build_Main_Screen_Minimap(void)
{
    int origin_x;
    int origin_y;
    int width;
    int height;

    width = MINIMAP_WIDTH;
    height = MINIMAP_HEIGHT;
    Set_Minimap_Size(width, height);
    Get_Minimap_Origin(&origin_x, &origin_y, (map_view_x + MAP_VIEW_WIDTH / 2) % MAP_WIDTH,
        map_view_y + MAP_VIEW_HEIGHT / 2, width, height);
    Build_Minimap(origin_x, origin_y, map_plane, minimap_picture, width, height, 0, 0, 0);
}

/* Draws the main screen's income panel when no group is selected: the human player's net Gold,
   Food and Mana a turn, a shortage flashing red, and the lasting conjunction, moon or Mana Short. */
void far Draw_Income_Panel(void)
{
    int gold, food, mana;
    char colors[4];
    int unused[6];
    /* the event shown: 0 Blue, 1 Red, 2 Green Conjunction, 3 Bad Moon, 4 Good Moon, 5 Mana Short; -1 none
       */
    int event;
    int i;

    help_regions[15].help_entry = HELP_NONE;
    help_regions[16].help_entry = HELP_NONE;
    help_regions[24].help_entry = HELP_NONE;
    if (num_cur_group_units >= 1)
        return;
    help_regions[7].help_entry = HELP_NONE;
    help_regions[8].help_entry = HELP_NONE;
    help_regions[9].help_entry = HELP_NONE;
    help_regions[10].help_entry = HELP_NONE;
    help_regions[15].help_entry = HELP_ON_GOLD_INCOME;
    help_regions[16].help_entry = HELP_ON_FOOD_RESERVE;
    help_regions[24].help_entry = HELP_ON_MANA_INCOME;
    Draw_Picture(240, 76, income_panel_picture);
    Wizard_Net_Income(human_player, &gold, &food, &mana);
    colors[0] = 0xC6;  /* the palette color Cycle_Palette_Color flashes below */
    colors[1] = 0xC6;
    colors[2] = 0xC6;
    Set_Font_Colors(0, colors);
    Set_Text_Shadow_Color(0);

    if (gold < 0) {
        if (shortage_flash > -1)
            Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        else
            Set_Font_Style_Outline(0, 2, 0, 0);
        Set_Text_Background_Color(0);
    } else {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Text_Background_Color(0xB8);
    }
    Draw_Number_Right(273, 101, gold);
    Draw_String(278, 101, "Gold");

    if (food < 0) {
        if (shortage_flash > -1)
            Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        else
            Set_Font_Style_Outline(0, 2, 0, 0);
        Set_Text_Background_Color(0);
    } else {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Text_Background_Color(0xB8);
    }
    Draw_Number_Right(273, 133, food);
    Draw_String(278, 133, "Food");

    if (mana < 0) {
        if (shortage_flash > -1)
            Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        else
            Set_Font_Style_Outline(0, 2, 0, 0);
        Set_Text_Background_Color(0);
    } else {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Text_Background_Color(0xB8);
    }
    Draw_Number_Right(273, 165, mana);
    Draw_String(278, 165, "Mana");

    Set_Font_Space_Width(1);
    event = 0;
    for (i = 0; i < 6; i++)
        unused[i] = -1;
    help_regions[18].help_entry = HELP_NONE;
    help_regions[19].help_entry = HELP_NONE;
    help_regions[20].help_entry = HELP_NONE;
    help_regions[21].help_entry = HELP_NONE;
    help_regions[22].help_entry = HELP_NONE;
    help_regions[23].help_entry = HELP_NONE;
    event = -1;
    /* a later event is drawn over an earlier one; the Blue Conjunction's row is one pixel higher */
    if (random_events->blue_conjunction_status == EVENT_STATUS_LASTING) {
        colors[0] = 0x00;
        colors[1] = 0xAC;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        Draw_String_Centered(280, 157, "Conjunction");
        event = 0;
    }
    if (random_events->red_conjunction_status == EVENT_STATUS_LASTING) {
        colors[0] = 0x00;
        colors[1] = 0xC9;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        Draw_String_Centered(280, 158, "Conjunction");
        event = 1;
    }
    if (random_events->green_conjunction_status == EVENT_STATUS_LASTING) {
        colors[0] = 0x00;
        colors[1] = 0xD9;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        Draw_String_Centered(280, 158, "Conjunction");
        event = 2;
    }
    if (random_events->bad_moon_status == EVENT_STATUS_LASTING) {
        colors[0] = 0x00;
        colors[1] = 0x09;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        Draw_String_Centered(280, 158, "Bad Moon");
        event = 3;
    }
    if (random_events->good_moon_status == EVENT_STATUS_LASTING) {
        colors[0] = 0x00;
        colors[1] = 0x0F;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        Draw_String_Centered(280, 158, "Good Moon");
        event = 4;
    }
    if (random_events->mana_short_status == EVENT_STATUS_LASTING) {
        colors[0] = 0x00;
        colors[1] = 0x7B;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0);
        Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
        Draw_String_Centered(280, 158, "Mana Short");
        event = 5;
    }
    if (event > -1) {
        help_regions[event + 18].help_entry = event + HELP_ON_FIRST_EVENT;
        help_regions[event + 18].x1 = 260;
        help_regions[event + 18].y1 = 157;
        help_regions[event + 18].x2 = 300;
        help_regions[event + 18].y2 = 163;
    }
    if (shortage_flash > -1)
        Cycle_Palette_Color(0xC6, 0x28, 0, 0, 0x3F, 0, 0, 3);
}

/* Draws the main screen's Next Turn panel, with its help, when the human player has no unit left to
   move (all_units_moved), and hides the active group: the button pressed while the turn is ending
   (cur_screen -1), else the enchanted units' glow steps on. */
void far Draw_Next_Turn_Panel(void)
{
    help_regions[11].help_entry = HELP_NONE;
    if (all_units_moved == 1) {
        help_regions[11].help_entry = HELP_ON_NEXT_TURN;
        Draw_Picture(240, 173, next_turn_panel_picture);
        Hide_Active_Group();
        if (cur_screen == -1)
            Draw_Picture(246, 178, next_turn_pressed_picture);
        else
            Step_Unit_Glow();
    }
}

/* Stops negative gold, food and mana flashing red in the main screen's panel (the end of a turn, the
   merchant's, hero and mercenary offers, the overland spell book). */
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
    Draw_Picture(246, 176, group_done_disabled_picture);
    Set_Picture_Frame(group_patrol_disabled_picture, 0);
    Draw_Picture(280, 176, group_patrol_disabled_picture);
    Set_Picture_Frame(group_wait_disabled_picture, 0);
    Draw_Picture(246, 186, group_wait_disabled_picture);
    if (special_action != SPECIAL_ACTION_NONE) {
        Set_Picture_Frame(group_purify_disabled_picture, 0);
        Draw_Picture(280, 186, group_purify_disabled_picture);
    } else {
        Set_Picture_Frame(group_build_disabled_picture, 0);
        Draw_Picture(280, 186, group_build_disabled_picture);
    }
}

/* Gives the box of the slot-th unit of cur_group_units in the main screen's group window, three to a row. */
void far Get_Group_Unit_Box(int slot, int *left, int *top, int *right, int *bottom)
{
    *left = group_grid_left + (slot % 3) * 23;
    *top = group_grid_top + (slot / 3) * 29;
    *right = *left + 22;
    *bottom = *top + 28;
}

/* Finds the path the selected group under a go to order takes from unit's square to its destination,
   into path_x, path_y and num_path_steps, for the map view to show (path_shown); building a road, it
   is the rest of the straight line from the road's start. Returns 0, leaving the path as it was, if
   no unit has a go to order; else no value, though declared int. Callers ignore it. */
int far Find_Go_To_Path(int unit)
{
    int num_going;
    int x, y, dest_x, dest_y;
    int num_to_carry, num_units, owner, road_x, road_y, unit_step;
    int move_types[NUM_GROUP_MOVE_TYPES];
    int units[MAX_STACK_UNITS];
    int need_transport[MAX_STACK_UNITS];
    int i;

    x = unit_list[unit].x;
    y = unit_list[unit].y;
    dest_x = unit_list[unit].dest_x;
    dest_y = unit_list[unit].dest_y;
    owner = unit_list[unit].owner;
    num_units = num_cur_group_units;
    num_going = 0;
    for (i = 0; i < num_units; i++) {
        units[i] = cur_group_units[i].unit;
        if (unit_list[units[i]].order == ORDER_GO_TO)
            num_going++;
    }
    if (num_going < 1)
        return 0;
    Get_Group_Move_Types(move_types, units, num_units);
    num_to_carry = List_Units_Needing_Transport(num_units, units, need_transport);
    if (unit_list[unit].road_turns_left == NOT_BUILDING_ROAD) {
        num_path_steps = Find_Group_Path(move_types[MOVE_TYPE_CAVALRY], move_types[MOVE_TYPE_FORESTER],
            move_types[MOVE_TYPE_MOUNTAINEER], move_types[MOVE_TYPE_SWIMMING],
            move_types[MOVE_TYPE_SAILING], move_types[MOVE_TYPE_FLYING], x, y, dest_x, dest_y, map_plane,
            path_x, path_y, path_move_costs, 1, 30, num_to_carry, num_units, owner);
    } else {
        /* the road's line, less the squares up to and including the unit's own */
        road_x = unit_list[unit].road_from_x;
        road_y = unit_list[unit].road_from_y;
        num_path_steps = Get_Wrapped_Line_Path(road_x, road_y, dest_x, dest_y, path_x, path_y, MAP_WIDTH);
        unit_step = -1;
        for (i = 0; i < num_path_steps; i++) {
            if (path_x[i] == x && path_y[i] == y) {
                unit_step = i;
                break;
            }
        }
        if (unit_step != -1) {
            num_path_steps = num_path_steps - unit_step - 1;
            for (i = 0; i < num_path_steps; i++) {
                path_x[i] = path_x[unit_step + i + 1];
                path_y[i] = path_y[unit_step + i + 1];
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
    int i;

    for (i = 0; i < num_steps; i++) {
        x = steps_x[i];
        y = steps_y[i];
        if (Square_To_Map_View_Position(map_view_x, map_view_y, &x, &y) == 1)
            Draw_Picture(x + 8, y + 6, path_marker_picture);
    }
}
