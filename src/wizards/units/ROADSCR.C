/*
 * The Road Building screen, where the human player plots a road for a group's Engineers.
 */
#include "GLOBALS.H"
int road_construction_total;
int unused_road_builder_unit; /* the group's last unit with Construction (else its first); set but never read */
int road_ok_control;
int road_path_color_phase; /* 0..3: first of the 4 cycling colors the path is drawn with */
int map_cancel_control;
int road_path_length; /* squares in path_x/path_y, at most 10 */
int road_turns; /* turns to build the road; -1 blocked by water */
int road_dest_y;
int road_dest_x;
int road_start_y;
int road_start_x;

/* Runs the Road Building screen: sums the group's Construction (+1 for each builder with
   Endurance), lets the player plot a road on the map, on OK orders the group's builders to build it, and
   leaves for the main screen (SCREEN_MAIN) on OK or Cancel. Returns 0 at sea, else no value (unused). */
int far Run_Road_Building_Screen(void)
{
    int done;
    int unused_hovered;
    int i;
    int x;
    int y;
    int builder_count;
    int turns;
    int builders[MAX_STACK_UNITS];
    register int unit;
    register int input;

    road_path_length = 0;
    road_turns = 0;
    road_path_color_phase = 0;
    road_construction_total = 0;
    unit = cur_group_units[0].unit;
    road_start_x = unit_list[unit].x;
    road_start_y = unit_list[unit].y;
    /* LATENT BUG: opening Road Building for a group at sea would hang the game. This return leaves
       cur_screen at SCREEN_ROAD_BUILDING, so Run_Game_Screens calls Run_Road_Building_Screen again without
       end; nothing sets it off, as Check_Build_Road_Action offers Build Road only off sailable squares. */
    if (Square_Is_Sailable(road_start_x, road_start_y, unit_list[unit].plane) == 1)
        return 0;
    unused_road_builder_unit = unit;
    /* BUG: with only some of a stack's Engineers selected, the road is promised, and its first square
       built, in the turns that all of the stack's would take. This adds the Construction of the units
       not selected too, but List_Group_Road_Builders sends only the selected ones. */
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        if (unit_types[unit_list[unit].unit_type].construction > 0) {
            road_construction_total = road_construction_total + unit_types[unit_list[unit].unit_type].construction;
            unused_road_builder_unit = unit;
            if (Unit_Has_Endurance(unit) == 1) {
                road_construction_total++;
                unused_road_builder_unit = unit;
            }
        }
    }
    /* the turns that the square they stand on alone would take */
    turns = Road_Building_Turns(road_start_x, road_start_y, map_plane);
    if (road_construction_total > 0) {
        turns /= road_construction_total;
        if (turns < 1)
            turns = 1;
    }
    road_turns = turns;
    road_dest_x = road_start_x;
    road_dest_y = road_start_y;
    Start_Group_Blink();
    Set_Text_Shadow_Color(0);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Road_Building_Screen, 1);
    minimap_picture = Allocate_First_Space_Block(screen_space, 153);
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Reset_Map_Draw();
    Build_Main_Screen_Minimap();
    Clear_Help_Regions();
    Set_Road_Building_Help();
    Set_Input_Delay(1);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_Road_Building_Controls();
        input = Get_Input();
        unused_hovered = Get_Hovered_Control();
        if (input == map_cancel_control) {
            Play_Click_Sound();
            cur_screen = SCREEN_MAIN;
            done = -1;
        }
        if (input == road_ok_control) {
            Play_Click_Sound();
            if (road_turns > 0) {
                Clear_Controls();
                Disable_Redraw_Routine();
                List_Group_Road_Builders(&builder_count, builders);
                if (builder_count > 0) {
                    Order_Road_Building(builder_count, builders, road_dest_x, road_dest_y);
                    Continue_Group_Move(human_player, builders[0], road_dest_x, road_dest_y, &map_view_x,
                        &map_view_y, map_plane);
                    Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
                }
            }
            cur_screen = SCREEN_MAIN;
            done = -1;
        }
        /* a click on the map plots the road to there */
        if (input == map_grid_control) {
            Play_Click_Sound();
            x = (map_view_x + map_grid_col) % MAP_WIDTH;
            y = map_view_y + map_grid_row;
            Reset_Map_Draw();
            Plot_Road_Path(x, y);
        }
        if (input == minimap_control) {
            Play_Click_Sound();
            Get_Minimap_Origin(&x, &y, (map_view_x + MAP_VIEW_WIDTH / 2) % MAP_WIDTH,
                map_view_y + MAP_VIEW_HEIGHT / 2, MINIMAP_WIDTH, MINIMAP_HEIGHT);
            map_view_target_x = minimap_grid_col + x;
            map_view_target_y = minimap_grid_row + y;
            map_view_x = map_view_target_x;
            map_view_y = map_view_target_y;
            Center_Map_View(&map_view_x, &map_view_y, map_view_target_x, map_view_target_y, map_plane);
            Build_Main_Screen_Minimap();
            Set_Standard_Cursor();
            Reset_Map_Draw();
        }
        /* a right-click moves the map view */
        if (input == -map_grid_control) {
            map_view_target_x += map_grid_col - MAP_VIEW_WIDTH / 2;
            map_view_target_y += map_grid_row - MAP_VIEW_HEIGHT / 2;
            Clamp_Map_View_Target();
        }
        if (done == 0) {
            Draw_Road_Building_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
}

/* Adds the road-building screen's controls: the map and minimap click grids while the view is not
   scrolling, and the Cancel (C) and OK (O) buttons; the other main-screen controls are cleared. */
void far Add_Road_Building_Controls(void)
{
    map_grid_control = NO_CONTROL;
    minimap_control = NO_CONTROL;
    road_ok_control = NO_CONTROL;
    unused_control_4 = NO_CONTROL;
    unused_control_3 = NO_CONTROL;
    unused_control_2 = NO_CONTROL;
    unused_control_1 = NO_CONTROL;
    /* the same view test twice: one if around both calls compiles differently */
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        map_grid_control = Add_Grid_Control(0, MAP_VIEW_TOP, MAP_SQUARE_WIDTH, MAP_SQUARE_HEIGHT,
            MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, &map_grid_col, &map_grid_row, -1);
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        minimap_control = Add_Grid_Control(MINIMAP_LEFT, MINIMAP_TOP, 1, 1, MINIMAP_WIDTH, MINIMAP_HEIGHT,
            &minimap_grid_col, &minimap_grid_row, -1);
    map_cancel_control = Add_Button(280, 181, "", panel_cancel_button_picture, "C", -1);
    road_ok_control = Add_Button(246, 181, "", panel_ok_button_picture, "O", -1);
}

/* Draws a frame of the road-building screen to the back page: the scrolled map view, the main screen's
   frame, minimap, menu bar and gold and mana, the Road Building panel and the planned road. */
void far Draw_Road_Building_Screen(void)
{
    Reset_Window();
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Scroll_And_Draw_Map_View(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, &map_view_x, &map_view_y, map_plane,
        map_view_target_x, map_view_target_y, human_player);
    Draw_Picture(0, 0, main_screen_background_picture);
    Draw_Minimap(MINIMAP_LEFT, MINIMAP_TOP, MINIMAP_WIDTH, MINIMAP_HEIGHT);
    Draw_Menu_Bar_Buttons();
    Draw_Gold_And_Mana();
    Draw_Road_Building_Panel();
    Draw_Road_Path();
}

/* Draws the Road Building panel beside the map: its title, the OK/Cancel backdrop, and the turns the
   road will take to build or, if road_turns is -1, that water blocks it. */
void far Draw_Road_Building_Panel(void)
{
    char colors[3];

    Draw_Picture(242, 173, bottom_panel_backdrop_picture);
    Draw_Picture(240, 76, road_building_panel_picture);
    Draw_Picture(240, 173, ok_cancel_panel_picture);
    Set_Font_Style_Shadow_Down(1, 0, 0, 0);
    Set_Text_Shadow_Color(0xA6);
    colors[0] = 8; colors[1] = 0xA1; colors[2] = 0xA1;
    Set_Font_Colors(1, colors);
    Set_Font_Style_Shadow_Down(4, 0, 0, 0);
    Set_Text_Shadow_Color(0x94);
    Draw_String_Centered(280, 80, "Road");
    Draw_String_Centered(280, 90, "Building");
    colors[0] = 8; colors[1] = 0xA1; colors[2] = 0xA1;
    Set_Font_Colors(1, colors);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0x94);
    strcpy(text_buf, "");
    if (road_turns == -1)
        strcpy(text_buf, "Blocked.  Roads can not be built across large bodies of water.");
    else if (road_turns > 0) {
        strcpy(text_buf, "It will take ");
        itoa(road_turns, text_part_buf, 10);
        strcat(text_buf, text_part_buf);
        strcat(text_buf, " turn");
        if (road_turns > 1)
            strcat(text_buf, "s");
        strcat(text_buf, " to complete the construction of this road.");
    }
    Draw_Wrapped_Text(250, 106, 60, text_buf, ALIGN_LEFT);
}

/* Draws the planned road on the map, square center to square center, in 4 colors that cycle each frame
   (another 4 if road_turns is -1, blocked by water); a step to view column 29 is left undrawn. */
void far Draw_Road_Path(void)
{
    int i, to_y, from_x, from_y, row, start_col, start_row;
    char colors[8];
    int num_colors, first_color, center_x, center_y, skip;
    register int col, to_x;

    Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
    if (road_turns == -1)
        first_color = 0xC8;
    else
        first_color = 0x6C;
    num_colors = 4;
    for (i = 0; i < num_colors; i++)
        colors[i] = first_color + i;
    center_x = 10; /* half a 20 x 18 map square */
    center_y = 9;
    start_col = road_start_x - map_view_x;
    /* BUG: a planned road is drawn with a stray line across the whole map view, even with none of the
       road in view, when it crosses between columns 59 and 0, either way, with the view's left edge in
       columns 0 to 29 (as when it centers on a group in columns 6 to 9, or the player scrolls it there),
       and when it goes east into the column 30 east of the view's left edge, with that edge in columns
       30 to 59. A view column (road_start_x or path_x minus map_view_x) is wrapped only when below -30,
       so with the left edge at 0 to 29 the road's squares west of column 0 are placed 60 columns too far
       east; and of the steps between view columns 29 and -30 only the westward one is left undrawn. */
    if (start_col < -30) /* wrap around the world */
        start_col = start_col + MAP_WIDTH;
    start_row = road_start_y - map_view_y;
    from_x = start_col * MAP_SQUARE_WIDTH; /* the screen point of the start square's center */
    from_y = start_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
    from_x += center_x;
    from_y += center_y;
    for (i = 0; i < road_path_length; i++) {
        col = path_x[i];
        row = path_y[i];
        col -= map_view_x;
        if (col < -30)
            col = col + MAP_WIDTH;
        skip = 0;
        if (col == 29)
            skip = 1;
        row -= map_view_y;
        to_x = col * MAP_SQUARE_WIDTH;
        to_y = row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
        to_x += center_x;
        to_y += center_y;
        if (skip == 0)
            Draw_Clipped_Pattern_Line(from_x, from_y, to_x, to_y, colors, num_colors, road_path_color_phase);
        from_x = to_x;
        from_y = to_y;
    }
    road_path_color_phase--;
    if (road_path_color_phase < 0)
        road_path_color_phase = num_colors - 1;
    Reset_Window();
}

/* Plots the road from the start square toward the clicked square (x, y), at most 10 squares, and sets
   road_turns to the turns to build it: cut short at 120 turns, -1 at large water. Unexplored squares are ignored. */
int far Plot_Road_Path(int x, int y)
{
    int unused_blocked, lowest_movement, unused_movement;
    int turns, i;

    if (square_explored[map_plane][y][x] == 0) return 0;
    road_path_length = Get_Wrapped_Line_Path(road_start_x, road_start_y, x, y, path_x, path_y, MAP_WIDTH);
    if (road_path_length > 10) road_path_length = 10;
    if (road_path_length > 0) {
        road_dest_x = path_x[road_path_length - 1];
        road_dest_y = path_y[road_path_length - 1];
    } else {
        road_dest_x = road_start_x;
        road_dest_y = road_start_y;
    }
    lowest_movement = Lowest_Group_Movement();
    unused_movement = lowest_movement;
    unused_blocked = 0;
    road_turns = 0;
    turns = Road_Building_Turns(road_start_x, road_start_y, map_plane);
    if (road_construction_total > 0) {
        turns /= road_construction_total;
        if (turns < 1) turns = 1;
    }
    road_turns = turns;
    for (i = 0; i < road_path_length; i++) {
        turns = Road_Building_Turns(path_x[i], path_y[i], map_plane);
        if (turns < 0) {
            road_path_length = i + 1;
            unused_blocked = -1;
            road_turns = -1;
            break;
        }
        if (road_construction_total > 0) {
            turns /= road_construction_total;
            if (turns < 1) turns = 1;
        }
        /* LATENT BUG: a road plotted past 120 turns would be shown, and its turns counted, only as
           far as those turns reach, but the units ordered to build it would go on to the end of the
           uncut path, up to 10 squares. The cut shortens road_path_length alone; road_dest_x and
           road_dest_y, set above, go to Order_Road_Building. Nothing sets it off: a square's road
           takes at most 8 turns, so the start square and 10 more come to at most 88. */
        if (road_turns + turns > 120) {
            road_path_length = i;
            break;
        } else
            road_turns += turns;
    }
}

/* Returns the lowest Movement (in half moves) among the group's selected units whose turn is not finished,
   or 0 if none. */
int far Lowest_Group_Movement(void)
{
    int unit;
    register int i;
    register int lowest;

    lowest = NO_MOVES_FOUND;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        if (cur_group_units[i].selected == 1 &&
            unit_list[unit].finished == 0 && unit_list[unit].movement < lowest)
            lowest = unit_list[unit].movement;
    }
    if (lowest == NO_MOVES_FOUND) lowest = 0;
    return lowest;
}

/* Lists the unit_list index of each selected unit of the group that can build a road now (Construction,
   moves left, turn not finished) in units[] and stores how many in *count. */
void far List_Group_Road_Builders(int *count, int *units)
{
    int num_units;
    register int i, unit;

    num_units = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        if (cur_group_units[i].selected != 0 &&
            unit_list[unit].moves > 0 && unit_list[unit].finished == 0 &&
            unit_types[unit_list[unit].unit_type].construction > 0) {
            units[num_units] = unit;
            num_units++;
        }
    }
    *count = num_units;
}

/* Orders the count units in units[] (unit_list indices) to build a road to (x, y): each goes there and,
   having Construction, starts with its own square's turns divided by road_construction_total. Does nothing
   from water. */
int far Order_Road_Building(int count, int *units, int x, int y)
{
    int i;
    int unused_path_length;
    int start_x;
    int start_y;
    int unit;

    start_x = unit_list[units[0]].x;
    start_y = unit_list[units[0]].y;
    unused_path_length = Get_Wrapped_Line_Path(start_x, start_y, x, y, path_x, path_y, MAP_WIDTH);
    if (Square_Is_Sailable(start_x, start_y, map_plane) == 1)
        return 0;
    for (i = 0; i < count; i++) {
        unit = units[i];
        unit_list[unit].order = ORDER_GO_TO; /* go to; with road_turns_left set, building a road */
        unit_list[unit].dest_x = x;
        unit_list[unit].dest_y = y;
        if (unit_types[unit_list[unit].unit_type].construction > 0) {
            unit_list[unit].road_turns_left = Road_Building_Turns(unit_list[unit].x, unit_list[unit].y, map_plane);
            if (road_construction_total > 0)
                unit_list[unit].road_turns_left /= road_construction_total;
            if (unit_list[unit].road_turns_left < 1)
                unit_list[unit].road_turns_left = 1;
            unit_list[unit].road_from_x = unit_list[unit].x;
            unit_list[unit].road_from_y = unit_list[unit].y;
            unit_list[unit].plane = map_plane;
        }
    }
}
