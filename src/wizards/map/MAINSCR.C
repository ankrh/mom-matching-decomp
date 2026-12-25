/*
 * The overland main screen: its loop, controls, buttons and redraw.
 */
#include "GLOBALS.H"
int unused_C03E;
int unused_C040;
int restart_group_move; /* 1: the group's next move clears group_move_started */
int group_move_started; /* always 0 */
int unused_control_1;
int unused_control_2;
int unused_control_3;
int unused_control_4;
int special_action; /* a SPECIAL_ACTION_ constant */
int next_turn_control;
int group_unit_controls[MAX_STACK_UNITS];
int moving_on_go_to; /* 1 while Advance_To_Next_Unit carries a unit on along its go-to order; nothing acts on it */
int num_path_steps; /* squares in path_x/path_y */
int path_shown; /* 1 while the group's go-to path is drawn */
int done_control;
int wait_control;
int patrol_control;
int special_action_control;
int plane_control;
int info_control;
int magic_control;
int cities_control;
int armies_control;
int spells_control;
int game_control;
char unused_C080[2];
int group_grid_top;
int group_grid_left;
int minimap_picture;
int unused_main_screen_changed; /* set to 1 after each change to the main screen; never read */
int debug_strategic_combat = 0; /* debug key K flips it with settings.strategic_combat_only; never read */
int debug_auto_end_turn = 0; /* debug key A: 1 ends each turn by itself after a few idle loops, with no random events */
int starting_city_named = 0; /* 1 once the player has named the starting city */

/*
 * The overland main screen: until the player leaves for another screen or ends the turn, handles
 * the buttons, the map and minimap clicks, the group's units and the movement, advisor and debug keys.
 */
void far Run_Main_Screen(void)
{
    int done;
    int i;
    int confirm;
    int unit;
    int x;
    int y;
    int x2;
    int y2;
    int group_x; /* the square of the last own unit clicked on the map */
    int group_y;
    int x_key;
    int unused_no_key;
    int unused_exclamation_key;
    int unused_at_sign_key;
    int center_key;
    int deselect_q_key;
    int square_entry;
    int in_view;
    int unit_col;
    int unit_y;
    int moves_left;
    int debug_t_key;
    int save_game_key;
    int strategic_combat_key;
    int number_sign_key;
    int landmasses_key;
    int food;
    int gold;
    int mana;
    int move_up_key;
    int move_up_left_key;
    int move_up_right_key;
    int move_left_key;
    int move_right_key;
    int move_down_left_key;
    int move_down_key;
    int move_down_right_key;
    int auto_end_turn_key;
    int idle_loops;
    int asked; /* 1 once the player refused to let units starve: the turn no longer ends by itself */
    int surveyor_key;
    int cartographer_key;
    int apprentice_key;
    int historian_key;
    int astrologer_key;
    int chancellor_key;
    int tax_collector_key;
    int grand_vizier_key;
    int mirror_key;
    char turns_text[10];
    int deselect_u_key;
    int personality_key;
    register int input;
    int skip_draw; /* 1 when this pass draws no frame of the main screen */

    Reset_Window();
    Clear_Controls();
    unused_main_screen_changed = 1;
    Allocate_Main_Screen_Minimap();
    Start_Group_Blink();
    Set_Text_Shadow_Color(0);
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Redraw_Main_Screen, 1);
    group_grid_left = 247;
    group_grid_top = 79;
    cities_screen_first_row = 0;
    unused_C03E = 0;
    group_move_started = 0;
    restart_group_move = 1;
    Reset_Map_Draw();
    Build_Main_Screen_Minimap();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Set_Standard_Cursor();
    Update_Special_Action();
    if (moving_on_go_to != 1) {
        moving_on_go_to = 0;
    }
    if (unused_C040 != 1) {
        unused_C040 = 0;
    }
    skip_draw = 0;
    asked = 0;
    Set_Input_Delay(1);
    Reset_Color_Cycle();
    Clear_Help_Regions();
    Set_Main_Screen_Help();
    idle_loops = -1;
    Redraw_Main_Screen();
    Show_Back_Page();
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_Main_Screen_Controls();
        /* X and # are tested below but do nothing; ! and @ are never tested */
        x_key = Add_Hotkey("X");
        unused_no_key = NO_CONTROL;
        unused_exclamation_key = Add_Hotkey("!");
        unused_at_sign_key = Add_Hotkey("@");
        number_sign_key = Add_Hotkey("#");
        center_key = Add_Hotkey("C");
        debug_t_key = Add_Key_String("T");
        landmasses_key = Add_Key_String("N");
        personality_key = Add_Key_String("P");
        deselect_q_key = Add_Hotkey("Q");
        deselect_u_key = Add_Hotkey("U");
        move_up_left_key = Add_Hotkey(HOTKEY_KEYPAD_7);
        move_up_key = Add_Hotkey(HOTKEY_UP);
        move_up_right_key = Add_Hotkey(HOTKEY_KEYPAD_9);
        move_left_key = Add_Hotkey(HOTKEY_LEFT);
        move_right_key = Add_Hotkey(HOTKEY_RIGHT);
        move_down_left_key = Add_Hotkey(HOTKEY_KEYPAD_1);
        move_down_key = Add_Hotkey(HOTKEY_DOWN);
        move_down_right_key = Add_Hotkey(HOTKEY_KEYPAD_3);
        save_game_key = Add_Hotkey(HOTKEY_F10);
        surveyor_key = Add_Hotkey(HOTKEY_F1); /* F1 to F9: the advisors */
        cartographer_key = Add_Hotkey(HOTKEY_F2);
        apprentice_key = Add_Hotkey(HOTKEY_F3);
        historian_key = Add_Hotkey(HOTKEY_F4);
        astrologer_key = Add_Hotkey(HOTKEY_F5);
        chancellor_key = Add_Hotkey(HOTKEY_F6);
        tax_collector_key = Add_Hotkey(HOTKEY_F7);
        grand_vizier_key = Add_Hotkey(HOTKEY_F8);
        mirror_key = Add_Hotkey(HOTKEY_F9);
        strategic_combat_key = Add_Key_String("K");
        auto_end_turn_key = Add_Key_String("A");
        input = Get_Input();
        /* the advisors' keys */
        if (input == surveyor_key) {
            Run_Advisor(ADVISOR_SURVEYOR);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == cartographer_key) {
            Run_Advisor(ADVISOR_CARTOGRAPHER);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == apprentice_key) {
            Run_Advisor(ADVISOR_APPRENTICE);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == historian_key) {
            Run_Advisor(ADVISOR_HISTORIAN);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == astrologer_key) {
            Run_Advisor(ADVISOR_ASTROLOGER);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == chancellor_key) {
            Run_Advisor(ADVISOR_CHANCELLOR);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == tax_collector_key) {
            Run_Advisor(ADVISOR_TAX_COLLECTOR);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == grand_vizier_key) {
            Run_Advisor(ADVISOR_GRAND_VIZIER);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == mirror_key) {
            Run_Advisor(ADVISOR_MIRROR);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        /* the debug keys, each a letter typed with Alt */
        if (input == auto_end_turn_key && Is_Debug_Disabled() == 0) {
            debug_auto_end_turn = 1 - debug_auto_end_turn;
        }
        /* BUG: Alt+P on the main screen gives every computer wizard a new random personality, in the
           game as sold: a debug key left working. Unlike the other debug keys it is not checked
           against Is_Debug_Disabled. */
        if (input == personality_key) {
            for (i = 1; i < num_players; i++) {
                wizard_records[i].personality = Roll_Die(NUM_PERSONALITIES) - 1;
            }
        }
        if (input == strategic_combat_key && Is_Debug_Disabled() == 0) {
            settings.strategic_combat_only = 1 - settings.strategic_combat_only;
            debug_strategic_combat = 1 - debug_strategic_combat;
        }
        if (input == number_sign_key && Is_Debug_Disabled() == 0) {
        }
        if (input == debug_t_key && Is_Debug_Disabled() == 0) {
            show_frame_time = 1 - show_frame_time;
        }
        if (input == landmasses_key && Is_Debug_Disabled() == 0) {
            debug_landmasses = 1 - debug_landmasses;
        }
        if (input == save_game_key) {
            Save_Game(AUTOSAVE_SLOT);
        }
        if (input == x_key) {
        }
        /* C centers the map on the group; Q and U let go of it */
        if (input == center_key && num_cur_group_units > 0) {
            unit = cur_group_units[0].unit;
            map_plane = unit_list[unit].plane;
            Center_Map_View(&map_view_x, &map_view_y, unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
            Build_Main_Screen_Minimap();
            Set_Standard_Cursor();
            Reset_Map_Draw();
        }
        if (input == deselect_q_key || input == deselect_u_key) {
            num_cur_group_units = 0;
            Stop_Group_Blink();
            Set_Unit_Draw_Priorities();
            Clear_Group_Draw_Priority();
            Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            Reset_Map_Draw();
            skip_draw = 1;
        }
        /* the buttons along the top */
        if (input == info_control) {
            Play_Click_Sound();
            cur_screen = SCREEN_ADVISOR;
            done = 1;
        }
        if (input == game_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = SCREEN_LOAD_SAVE;
        }
        if (input == cities_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = SCREEN_CITY_LIST;
        }
        if (input == magic_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = SCREEN_MAGIC;
        }
        if (input == armies_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = SCREEN_ARMY_LIST;
        }
        if (input == spells_control) {
            Play_Click_Sound();
            if (wizard_records[human_player].casting_spell == SPELL_SPELL_OF_RETURN) {
                i = wizard_records[human_player].casting_cost_left / wizard_records[human_player].skill;
                itoa(i, turns_text, 10);
                strcpy(message_buffer, "You may not throw any spells while you are banished.  There are at least ");
                strcat(message_buffer, turns_text);
                strcat(message_buffer, " turns remaining until you may return.");
                Show_Warning(message_buffer);
                Set_Redraw_Routine(Redraw_Main_Screen, 1);
            } else {
                Stop_Group_Blink();
                Set_Unit_Draw_Priorities();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                done = 1;
                cur_screen = SCREEN_SPELL_BOOK;
            }
        }
        /* the group's order buttons; each goes on to the next unit that can move */
        if (input == patrol_control) {
            Play_Click_Sound();
            Start_Group_Blink();
            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, ORDER_PATROL, 0, 0);
            Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
            Restore_Main_Screen();
            if (all_units_moved == 1) {
                Set_Unit_Draw_Priorities();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                skip_draw = 1;
            }
        }
        if (input == special_action_control) {
            Play_Click_Sound();
            switch (special_action) {
            case SPECIAL_ACTION_MELD:
                Meld_Selected_Units();
                Empty_Player_Group_Hook(human_player);
                /* BUG: after a Meld, units on Wait on the square of the last own unit right-clicked on
                   the map lose their Wait, when that is not the melding group's square. group_x,
                   group_y are set only by that right-click, so for a group the game chose or one moved
                   since, they hold another square or stack garbage, and Select_Group_At_Square selects
                   that square's units (Build_Group_At_Square wakes those on Wait) instead of the
                   melded group's, before Advance_To_Next_Unit picks the next unit anyway. Fixed in
                   CP 1.60. */
                Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane, group_x, group_y);
                Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
                Restore_Main_Screen();
                break;
            case SPECIAL_ACTION_PURIFY:
                Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, ORDER_PURIFY, 0, 0);
                Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
                Restore_Main_Screen();
                if (all_units_moved == 1) {
                    skip_draw = 1;
                }
                break;
            case SPECIAL_ACTION_BUILD_ROAD:
                done = -1;
                cur_screen = SCREEN_ROAD_BUILDING;
                break;
            case SPECIAL_ACTION_OUTPOST:
                if (Selected_Units_Create_Outpost() == 1) {
                    Empty_Player_Group_Hook(human_player);
                    /* BUG: after an outpost is founded, units on Wait on the square of the last own
                       unit right-clicked on the map lose their Wait, as after a Meld above: group_x,
                       group_y may hold another square or be unset. Fixed in CP 1.60. */
                    Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane, group_x, group_y);
                    Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
                    Restore_Main_Screen();
                    skip_draw = 1;
                }
                Set_Redraw_Routine(Redraw_Main_Screen, 1);
                break;
            }
        }
        if (input == done_control) {
            Play_Click_Sound();
            Start_Group_Blink();
            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, ORDER_DONE, 0, 0);
            Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
            Restore_Main_Screen();
            if (all_units_moved == 1) {
                skip_draw = 1;
                Set_Unit_Draw_Priorities();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            }
        }
        if (input == wait_control) {
            Play_Click_Sound();
            Start_Group_Blink();
            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, ORDER_WAIT, 0, 0);
            Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
            Restore_Main_Screen();
            if (all_units_moved == 1) {
                Set_Unit_Draw_Priorities();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                skip_draw = 1;
            }
        }
        if (input == plane_control) {
            Play_Click_Sound();
            Change_Planes(human_player, &map_view_x, &map_view_y, &map_plane);
            Restore_Main_Screen();
            Reset_Map_Draw();
            Build_Main_Screen_Minimap();
            Disable_Redraw_Routine();
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Set_Standard_Cursor();
        }
        /* a click on a unit of the group takes it out of the group or back in, a right-click shows its view */
        for (i = 0; i < num_cur_group_units; i++) {
            if (group_unit_controls[i] == input) {
                Play_Click_Sound_2();
                Toggle_Group_Unit(i);
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                unused_main_screen_changed = 1;
                break;
            }
        }
        for (i = 0; i < num_cur_group_units; i++) {
            if (-group_unit_controls[i] == input) {
                Stop_Group_Blink();
                Set_Unit_Draw_Priorities();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                Redraw_Main_Screen();
                Show_Back_Page();
                Get_Group_Unit_Box(i, &x, &y, &x2, &y2);
                Show_Overland_Unit_View(cur_group_units[i].unit, x, y, x + 18, y + 18);
                Set_Redraw_Routine(Redraw_Main_Screen, 1);
                Allocate_Main_Screen_Minimap();
                Set_Standard_Cursor();
                Start_Group_Blink();
                Set_Unit_Draw_Priorities();
                Clear_Group_Draw_Priority();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                Reset_Map_Draw();
                Build_Main_Screen_Minimap();
                skip_draw = 1;
                Clear_Help_Regions();
                Set_Main_Screen_Help();
                break;
            }
        }
        /* Next Turn; the turn also ends by itself during another wizard's Time Stop, and, unless the End Of Turn Wait
           setting is on, once every unit has moved */
        if (input == next_turn_control || (time_stop_player > 0 && human_player + 1 != time_stop_player) ||
            (all_units_moved == 1 && asked == 0 && settings.end_of_turn_wait == 0 &&
            Any_Unit_Without_Standing_Order() == 1)) {
            Play_Click_Sound();
            Wizard_Net_Income(human_player, &gold, &food, &mana);
            skip_draw = 1;
            if (food < 0) {
                if (input == next_turn_control || asked == 0) {
                    if (time_stop_player > 0 && human_player + 1 != time_stop_player) {
                        confirm = 1; /* another wizard's Time Stop: the turn ends without asking */
                    } else if (food < 0) {
                        confirm = Show_Confirm_Box("Some units do not have enough food and will die unless you "
                            "allocate more farmers in a city.  Do you wish to allow them to die?");
                    }
                    if (confirm == 1) {
                        done = -1;
                        cur_screen = -1;
                        Redraw_Main_Screen();
                        Clear_Controls();
                        Show_Back_Page();
                        cur_screen = SCREEN_NEXT_TURN;
                        asked = 0;
                    } else {
                        asked = 1;
                    }
                } else {
                    asked = 1;
                }
            } else {
                cur_screen = -1;
                Redraw_Main_Screen();
                Clear_Controls();
                Show_Back_Page();
                cur_screen = SCREEN_NEXT_TURN;
                asked = 0;
                done = -1;
            }
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
        }
        /* the arrow keys move the group one square: directions as on the numeric keypad */
        if (input == move_up_key) {
            Move_Group_One_Square(KEYPAD_NORTH);
            skip_draw = 1;
        }
        if (input == move_up_left_key) {
            Move_Group_One_Square(KEYPAD_NORTHWEST);
            skip_draw = 1;
        }
        if (input == move_up_right_key) {
            Move_Group_One_Square(KEYPAD_NORTHEAST);
            skip_draw = 1;
        }
        if (input == move_left_key) {
            Move_Group_One_Square(KEYPAD_WEST);
            skip_draw = 1;
        }
        if (input == move_right_key) {
            Move_Group_One_Square(KEYPAD_EAST);
            skip_draw = 1;
        }
        if (input == move_down_left_key) {
            Move_Group_One_Square(KEYPAD_SOUTHWEST);
            skip_draw = 1;
        }
        if (input == move_down_key) {
            Move_Group_One_Square(KEYPAD_SOUTH);
            skip_draw = 1;
        }
        if (input == move_down_right_key) {
            Move_Group_One_Square(KEYPAD_SOUTHEAST);
            skip_draw = 1;
        }
        /* A left click on the map sends the group there: with no Moves left it gets a go-to order
           (none if no path); a click on its own square cancels a shown go-to path. */
        if (input == map_grid_control && num_cur_group_units != 0) {
            moves_left = Selected_Units_Moves();
            if (moves_left < 1) {
                Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, ORDER_GO_TO,
                    (map_view_x + map_grid_col) % MAP_WIDTH, (map_view_y + map_grid_row) % MAP_HEIGHT);
                unit = cur_group_units[0].unit;
                Find_Go_To_Path(unit);
                if (num_path_steps < 1) {
                    Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, ORDER_NONE,
                        (map_view_x + map_grid_col) % MAP_WIDTH, (map_view_y + map_grid_row) % MAP_HEIGHT);
                }
                Set_Standard_Cursor();
                Reset_Map_Draw();
                unused_main_screen_changed = 1;
            }
            if (path_shown == 1) {
                unused_main_screen_changed = 1;
                unit = cur_group_units[0].unit;
                if (unit_list[unit].plane == map_plane) {
                    unit_y = unit_list[unit].y;
                    if (unit_y >= map_view_y && map_view_y + MAP_VIEW_HEIGHT > unit_y) {
                        in_view = 0;
                        unit_col = unit_list[unit].x;
                        if (unit_col >= map_view_x) {
                            unit_col -= map_view_x;
                            in_view = 1;
                        } else {
                            unit_col += MAP_WIDTH; /* the map wraps east to west */
                            if (unit_col >= map_view_x && map_view_x + MAP_VIEW_WIDTH > unit_col) {
                                unit_col -= map_view_x;
                                in_view = 1;
                            }
                        }
                        if (in_view == 1 && map_grid_col == unit_col && unit_y - map_view_y == map_grid_row) {
                            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, ORDER_NONE, 0, 0);
                            moving_on_go_to = 0;
                            path_shown = 0;
                        }
                    }
                }
            } else {
                unused_main_screen_changed = 1;
                if (all_units_moved == 0) {
                    x = (map_view_x + map_grid_col) % MAP_WIDTH;
                    y = map_view_y + map_grid_row;
                    if (Move_Group_Through_Earth_Gate(x, y, map_plane) == 0) {
                        /* Both branches are the same; the game's bytes have both. */
                        if (Selected_Units_Can_Change_Planes() == 0) {
                            if (unit_list[cur_group_units[0].unit].plane == map_plane ||
                                unit_list[cur_group_units[0].unit].in_tower == 1) {
                                Move_Group_To_Square(x, y, human_player, &map_view_x, &map_view_y, &map_plane);
                            } else {
                                Show_Warning("The selected units cannot move on this plane.");
                            }
                        } else {
                            if (unit_list[cur_group_units[0].unit].plane == map_plane ||
                                unit_list[cur_group_units[0].unit].in_tower == 1) {
                                Move_Group_To_Square(x, y, human_player, &map_view_x, &map_view_y, &map_plane);
                            } else {
                                Show_Warning("The selected units cannot move on this plane.");
                            }
                        }
                    }
                    Restore_Main_Screen();
                    skip_draw = 1;
                }
            }
        }
        /* A right click on the map selects an own group, lists another's units, opens a city or
           outpost, or on an empty square scrolls the view toward it. */
        if (-map_grid_control == input) {
            square_entry = map_view_squares[map_grid_row][map_grid_col];
            if (square_entry != -1) {
                Play_Click_Sound_2();
                square_entry = abs(square_entry);
                if (square_entry < MAP_VIEW_CITY) {
                    if (unit_list[square_entry].owner == human_player) {
                        cur_unit = square_entry;
                        unit = cur_unit;
                        group_x = unit_list[unit].x;
                        group_y = unit_list[unit].y;
                        map_focus_x = unit_list[unit].x;
                        map_focus_y = unit_list[unit].y;
                        Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane, group_x, group_y);
                        if (all_units_moved == 1) {
                            all_units_moved = 0;
                        }
                        Start_Group_Blink();
                        group_blink_frame = 0;
                        Set_Unit_Draw_Priorities();
                        Clear_Group_Draw_Priority();
                        Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                        Set_Standard_Cursor();
                        Reset_Map_Draw();
                    } else {
                        x = map_grid_col * MAP_SQUARE_WIDTH;
                        y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
                        Clear_Help_Regions();
                        Show_Group_List(square_entry, 0, x, y);
                        Set_Redraw_Routine(Redraw_Main_Screen, 1);
                        Allocate_Main_Screen_Minimap();
                        Set_Standard_Cursor();
                        Reset_Map_Draw();
                        Build_Main_Screen_Minimap();
                        Clear_Help_Regions();
                        Set_Main_Screen_Help();
                    }
                    skip_draw = 1;
                    unused_main_screen_changed = 1;
                } else if (square_entry < MAP_VIEW_NODE) {
                    cur_city = square_entry - MAP_VIEW_CITY;
                    if (city_list[cur_city].owner == human_player) {
                        if (city_list[cur_city].size == CITY_OUTPOST) {
                            screen_transition = TRANSITION_ZOOM;
                            transition_zoom_x = map_grid_col * MAP_SQUARE_WIDTH;
                            transition_zoom_y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
                            transition_zoom_steps = 8;
                            Clear_Help_Regions();
                            x = map_grid_col * MAP_SQUARE_WIDTH;
                            y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
                            Run_Outpost_Screen(0, x, y);
                            Set_Redraw_Routine(Redraw_Main_Screen, 1);
                            Allocate_Main_Screen_Minimap();
                            Set_Standard_Cursor();
                            Reset_Map_Draw();
                            Build_Main_Screen_Minimap();
                            skip_draw = 1;
                            Clear_Help_Regions();
                            Set_Main_Screen_Help();
                            unused_main_screen_changed = 1;
                        } else {
                            screen_transition = TRANSITION_ZOOM;
                            transition_zoom_x = map_grid_col * MAP_SQUARE_WIDTH;
                            transition_zoom_y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
                            transition_zoom_steps = 8;
                            cur_screen = SCREEN_CITY;
                            done = 1;
                        }
                    } else {
                        Clear_Help_Regions();
                        Run_City_View_Screen();
                        Set_Redraw_Routine(Redraw_Main_Screen, 1);
                        Allocate_Main_Screen_Minimap();
                        Set_Standard_Cursor();
                        Reset_Map_Draw();
                        Build_Main_Screen_Minimap();
                        skip_draw = 1;
                        Clear_Help_Regions();
                        Set_Main_Screen_Help();
                        unused_main_screen_changed = 1;
                    }
                } else {
                }
            } else {
                map_view_target_x += map_grid_col - MAP_VIEW_WIDTH / 2;
                map_view_target_y += map_grid_row - MAP_VIEW_HEIGHT / 2;
                Clamp_Map_View_Target();
            }
        }
        if (abs(input) == minimap_control) {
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
            skip_draw = 1;
        }
        if (debug_auto_end_turn == 1 && input == 0) {
            if (idle_loops > 5) {
                done = -1;
                cur_screen = SCREEN_NEXT_TURN;
                idle_loops = -1;
                input = 0;
            } else {
                idle_loops++;
            }
            Draw_Debug_Labeled_Number(25, 0, game_turn, "turn");
        }
        if (done == 0 && skip_draw == 0) {
            Redraw_Main_Screen();
            if (game_turn == 0) {
                if (starting_city_named == 0) {
                    Name_Starting_City(0);
                    Set_Redraw_Routine(Redraw_Main_Screen, 1);
                    starting_city_named = 1;
                }
            } else {
                starting_city_named = 1;
            }
            Empty_Main_Screen_Frame_Hook();
            Empty_Main_Screen_Draw_Hook();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        skip_draw = 0;
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
}

/*
 * Adds the overland main screen's controls: the group's units (or Next Turn once all units have
 * moved), the map and minimap grids while the view is not scrolling, and the buttons.
 */
void far Add_Main_Screen_Controls(void)
{
    int i;

    unused_control_4 = NO_CONTROL;
    unused_control_3 = NO_CONTROL;
    unused_control_2 = NO_CONTROL;
    unused_control_1 = NO_CONTROL;
    map_grid_control = NO_CONTROL;
    minimap_control = NO_CONTROL;
    next_turn_control = NO_CONTROL;
    special_action_control = NO_CONTROL;
    patrol_control = NO_CONTROL;
    wait_control = NO_CONTROL;
    done_control = NO_CONTROL;
    game_control = NO_CONTROL;
    spells_control = NO_CONTROL;
    armies_control = NO_CONTROL;
    cities_control = NO_CONTROL;
    magic_control = NO_CONTROL;
    info_control = NO_CONTROL;
    plane_control = NO_CONTROL;
    for (i = 0; i < MAX_STACK_UNITS; i++) {
        group_unit_controls[i] = NO_CONTROL;
    }
    if (num_cur_group_units > 0) {
        Add_Group_Unit_Controls();
    } else if (all_units_moved == 1) {
        next_turn_control = Add_Click_Area(248, 175, 313, 199, "N", -1);
    }
    /* the same test twice, not one block: the code tests again */
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y) {
        map_grid_control = Add_Grid_Control(0, MAP_VIEW_TOP, MAP_SQUARE_WIDTH, MAP_SQUARE_HEIGHT,
            MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, &map_grid_col, &map_grid_row, -1);
    }
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y) {
        minimap_control = Add_Grid_Control(MINIMAP_LEFT, MINIMAP_TOP, 1, 1, MINIMAP_WIDTH, MINIMAP_HEIGHT,
            &minimap_grid_col, &minimap_grid_row, -1);
    }
    Add_Menu_Bar_Buttons();
    Add_Group_Order_Buttons();
}

/*
 * Adds the group order buttons Done, Patrol, Wait and the special action's (Build, Purify or Meld)
 * while a group is selected; with none, only Wait, until all units have moved.
 */
void far Add_Group_Order_Buttons(void)
{
    if (num_cur_group_units > 0) {
        done_control = Add_Button(246, 176, "", group_done_button_picture, "D", -1);
        patrol_control = Add_Button(280, 176, "", group_patrol_button_picture, "", -1);
        wait_control = Add_Button(246, 186, "", group_wait_button_picture, "W", -1);
        special_action_control = NO_CONTROL;
        if (special_action != SPECIAL_ACTION_NONE) {
            switch (special_action) {
            case SPECIAL_ACTION_PURIFY:
                special_action_control = Add_Button(280, 186, "", group_purify_button_picture, "", -1);
                break;
            case SPECIAL_ACTION_MELD:
                special_action_control = Add_Button(280, 186, "", group_meld_button_picture, "", -1);
                break;
            default:
                special_action_control = Add_Button(280, 186, "", group_build_button_picture, "B", -1);
                break;
            }
        }
    }
    if (num_cur_group_units < 1) {  /* tested again, not an else: the code has the second test */
        done_control = NO_CONTROL;
        patrol_control = NO_CONTROL;
        wait_control = NO_CONTROL;
        special_action_control = NO_CONTROL;
        if (all_units_moved == 0) {
            wait_control = Add_Button(246, 186, "", group_wait_button_picture, "W", -1);
        }
    }
}

/*
 * Draws the group order buttons Done, Patrol, Wait and the special action's, and sets their help;
 * with no group selected, draws Done and Patrol disabled and no special action, all without help.
 */
void far Draw_Group_Order_Buttons(void)
{
    if (num_cur_group_units > 0) {
        Set_Picture_Frame(group_done_button_picture, 0);
        Draw_Picture(246, 176, group_done_button_picture);
        help_regions[7].help_entry = HELP_ON_DONE;
        Set_Picture_Frame(group_patrol_button_picture, 0);
        Draw_Picture(280, 176, group_patrol_button_picture);
        help_regions[8].help_entry = HELP_ON_PATROL;
        Set_Picture_Frame(group_wait_button_picture, 0);
        Draw_Picture(246, 186, group_wait_button_picture);
        help_regions[9].help_entry = HELP_ON_WAIT;
        if (special_action != SPECIAL_ACTION_NONE) {
            switch (special_action) {
            case SPECIAL_ACTION_PURIFY:
                Set_Picture_Frame(group_purify_button_picture, 0);
                Draw_Picture(280, 186, group_purify_button_picture);
                help_regions[10].help_entry = HELP_ON_PURIFY;
                break;
            case SPECIAL_ACTION_MELD:
                Set_Picture_Frame(group_meld_button_picture, 0);
                Draw_Picture(280, 186, group_meld_button_picture);
                help_regions[10].help_entry = HELP_ON_MELD;
                break;
            default:
                Set_Picture_Frame(group_build_button_picture, 0);
                Draw_Picture(280, 186, group_build_button_picture);
                help_regions[10].help_entry = HELP_ON_BUILD;
                break;
            }
        } else {
            Set_Picture_Frame(group_build_disabled_picture, 0);
            Draw_Picture(280, 186, group_build_disabled_picture);
            help_regions[10].help_entry = HELP_NONE;
        }
    } else {
        Set_Picture_Frame(group_done_disabled_picture, 0);
        Draw_Picture(246, 176, group_done_disabled_picture);
        help_regions[7].help_entry = HELP_NONE;
        Set_Picture_Frame(group_patrol_disabled_picture, 0);
        Draw_Picture(280, 176, group_patrol_disabled_picture);
        help_regions[8].help_entry = HELP_NONE;
        Set_Picture_Frame(group_build_disabled_picture, 0);
        Draw_Picture(280, 186, group_build_disabled_picture);
        help_regions[10].help_entry = HELP_NONE;
        Set_Picture_Frame(group_wait_button_picture, 0);
        Draw_Picture(246, 186, group_wait_button_picture);
        help_regions[9].help_entry = HELP_NONE;
    }
}

/* Adds the overland map's row of buttons along the top: Game, Spells, Armies, Cities, Magic, Info
   and Plane. */
void far Add_Menu_Bar_Buttons(void)
{
    game_control = Add_Button(7, 4, "", game_button_picture, "G", -1);
    spells_control = Add_Button(47, 4, "", spells_button_picture, "S", -1);
    armies_control = Add_Button(89, 4, "", armies_button_picture, "A", -1);
    cities_control = Add_Button(140, 4, "", cities_button_picture, "", -1);
    magic_control = Add_Button(184, 4, "", magic_button_picture, "M", -1);
    info_control = Add_Button(226, 4, "", info_button_picture, "I", -1);
    plane_control = Add_Button(270, 4, "", plane_button_picture, "P", -1);
}

/* Draws the overland map's row of buttons along the top: Game, Spells, Armies, Cities, Magic, Info
   and Plane. */
void far Draw_Menu_Bar_Buttons(void)
{
    Set_Picture_Frame(game_button_picture, 0);
    Draw_Picture(7, 4, game_button_picture);
    Set_Picture_Frame(spells_button_picture, 0);
    Draw_Picture(47, 4, spells_button_picture);
    Set_Picture_Frame(armies_button_picture, 0);
    Draw_Picture(89, 4, armies_button_picture);
    Set_Picture_Frame(cities_button_picture, 0);
    Draw_Picture(140, 4, cities_button_picture);
    Set_Picture_Frame(magic_button_picture, 0);
    Draw_Picture(184, 4, magic_button_picture);
    Set_Picture_Frame(info_button_picture, 0);
    Draw_Picture(226, 4, info_button_picture);
    Set_Picture_Frame(plane_button_picture, 0);
    Draw_Picture(270, 4, plane_button_picture);
}

/* Adds a click area over each unit of the selected group, into group_unit_controls; Run_Main_Screen handles
   a left click (the control) and a right click (its negative) on them. */
void far Add_Group_Unit_Controls(void)
{
    int left;
    int top;
    int right;
    int bottom;
    int i;

    for (i = 0; i < num_cur_group_units; i++) {
        Get_Group_Unit_Box(i, &left, &top, &right, &bottom);
        group_unit_controls[i] = Add_Click_Area(left - 1, top - 1, right - 2, bottom - 2, "", -1);
    }
}

/* Redraws the human player's overland main screen, at the current map view and plane, into the
   back page: the main screen's redraw routine, and the backdrop of the windows and screens over the map. */
void far Redraw_Main_Screen(void)
{
    Reset_Window();
    Set_Draw_To_Back_Page();
    Draw_Main_Screen(&map_view_x, &map_view_y, map_plane, map_view_target_x, map_view_target_y, human_player);
}

/*
 * Sets the overland main screen up again after an advisor, a plane change or a group's orders or
 * move: its minimap, controls, the group's blinking, the map view, the redraw routine and the help.
 */
void far Restore_Main_Screen(void)
{
    Allocate_Main_Screen_Minimap();
    Disable_Redraw_Routine();
    Clear_Controls();
    Start_Group_Blink();
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Set_Standard_Cursor();
    Build_Main_Screen_Minimap();
    Set_Redraw_Routine(Redraw_Main_Screen, 1);
    Reset_Map_Draw();
    Clear_Help_Regions();
    Set_Main_Screen_Help();
    unused_main_screen_changed = 1;
}

/* Moves the human player's selected group one square in direction (a KEYPAD_ constant), if it has Moves
   left; the main screen's movement keys. A group that can change planes but stands on the plane not shown,
   off a Tower, gets a warning instead. */
/* Without word alignment: at its address, -a puts a pad byte before the switch table, which the
   executable does not have. */
#pragma option -a-
void far Move_Group_One_Square(int direction)
{
    int moves;
    int y;
    int x;

    if (num_cur_group_units == 0) {
        return;
    }
    moves = Selected_Units_Moves();
    if (moves <= 0) {
        return;
    }
    if (all_units_moved != 0) {
        return;
    }
    /* BUG: in the map's leftmost column, the keys 7, 4 and 1 send the group across the edge one
       row higher than meant: 7 two rows up, 4 up and left, 1 straight left. (x - 1) % 60 is -1,
       not 59, and the path search reads column -1 of a row as column 59 of the row above. */
    /* LATENT BUG: a direction of 5 or outside 1-9 would send the group toward a garbage square:
       no case sets x and y. Run_Main_Screen, the only caller, passes only 1-4 and 6-9. */
    switch (direction) {
    case KEYPAD_SOUTHWEST:
        x = (unit_list[cur_group_units[0].unit].x - 1) % MAP_WIDTH;
        y = unit_list[cur_group_units[0].unit].y + 1;
        break;
    case KEYPAD_SOUTH:
        x = unit_list[cur_group_units[0].unit].x;
        y = unit_list[cur_group_units[0].unit].y + 1;
        break;
    case KEYPAD_SOUTHEAST:
        x = (unit_list[cur_group_units[0].unit].x + 1) % MAP_WIDTH;
        y = unit_list[cur_group_units[0].unit].y + 1;
        break;
    case KEYPAD_WEST:
        x = (unit_list[cur_group_units[0].unit].x - 1) % MAP_WIDTH;
        y = unit_list[cur_group_units[0].unit].y;
        break;
    case KEYPAD_EAST:
        x = (unit_list[cur_group_units[0].unit].x + 1) % MAP_WIDTH;
        y = unit_list[cur_group_units[0].unit].y;
        break;
    case KEYPAD_NORTHWEST:
        x = (unit_list[cur_group_units[0].unit].x - 1) % MAP_WIDTH;
        y = unit_list[cur_group_units[0].unit].y - 1;
        break;
    case KEYPAD_NORTH:
        x = unit_list[cur_group_units[0].unit].x;
        y = unit_list[cur_group_units[0].unit].y - 1;
        break;
    case KEYPAD_NORTHEAST:
        x = (unit_list[cur_group_units[0].unit].x + 1) % MAP_WIDTH;
        y = unit_list[cur_group_units[0].unit].y - 1;
        break;
    }
    if (y < 0) {
        y = 0;
    }
    if (y >= MAP_HEIGHT) {
        y = MAP_HEIGHT - 1;
    }
    /* BUG: a group that cannot change planes, which the Plane button leaves selected on the plane
       no longer shown, still moves by key, its path found over the shown plane's terrain, where a
       click on the map warns that it cannot move on this plane. The plane is tested only when
       Selected_Units_Can_Change_Planes returns 1; Run_Main_Screen's map click tests it either way.
       Fixed in CP 1.60 (W796FIX). */
    if (Selected_Units_Can_Change_Planes() == 0) {
        Move_Group_To_Square(x, y, human_player, &map_view_x, &map_view_y, &map_plane);
    } else if (unit_list[cur_group_units[0].unit].plane == map_plane ||
        unit_list[cur_group_units[0].unit].in_tower == 1) {
        Move_Group_To_Square(x, y, human_player, &map_view_x, &map_view_y, &map_plane);
    } else {
        Show_Warning("The selected units cannot move on this plane.");
    }
    Restore_Main_Screen();
}
