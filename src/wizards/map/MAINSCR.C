#include "GLOBALS.H"
int unused_C03E;
int unused_C040;
int restart_group_move; /* 1: the group's next move clears group_move_started */
int group_move_started;
int unused_control_1;
int unused_control_2;
int unused_control_3;
int unused_control_4;
int special_action; /* -1 none, 0 build road, 1 found an outpost, 2 Purify, 9 Meld */
int next_turn_control;
int group_unit_controls[9];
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
int debug_strategic_combat = 0; /* debug key K flips it with strategic_combat_only; never read */
int debug_auto_end_turn = 0; /* debug key A: 1 ends each turn by itself after a few idle loops, with no random events */
int starting_city_named = 0; /* 1 once the player has named the starting city */
char x_hotkey[1] = {88};
char no_label[1] = {0};
char exclamation_hotkey[2] = "!";
char at_sign_hotkey[2] = "@";
char number_sign_hotkey[2] = "#";
char center_hotkey[2] = "C";
char debug_t_hotkey[2] = "T";
char next_turn_hotkey[2] = "N";
char plane_hotkey[2] = "P";
char deselect_q_hotkey[2] = "Q";
char deselect_u_hotkey[2] = "U";
char move_up_left_hotkey[2] = {26, 0};
char move_up_hotkey[2] = {3, 0};
char move_up_right_hotkey[2] = {25, 0};
char move_left_hotkey[2] = {1, 0};
char move_right_hotkey[2] = {2, 0};
char move_down_left_hotkey[2] = {28, 0};
char move_down_hotkey[2] = {4, 0};
char move_down_right_hotkey[2] = {29, 0};
char save_game_hotkey[2] = {23, 0};
char surveyor_hotkey[2] = {14, 0};
char cartographer_hotkey[2] = {15, 0};
char apprentice_hotkey[2] = {16, 0};
char historian_hotkey[2] = {17, 0};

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
    int unused_no_key; /* set and never read */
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
    register int skip_draw; /* 1 when this pass draws no frame of the main screen */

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
    group_grid_left = 0xF7;
    group_grid_top = 0x4F;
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
        x_key = Add_Hotkey(x_hotkey);
        unused_no_key = -1000;
        unused_exclamation_key = Add_Hotkey(exclamation_hotkey);
        unused_at_sign_key = Add_Hotkey(at_sign_hotkey);
        number_sign_key = Add_Hotkey(number_sign_hotkey);
        center_key = Add_Hotkey(center_hotkey);
        debug_t_key = Add_Key_String(debug_t_hotkey);
        landmasses_key = Add_Key_String(next_turn_hotkey);
        personality_key = Add_Key_String(plane_hotkey);
        deselect_q_key = Add_Hotkey(deselect_q_hotkey);
        deselect_u_key = Add_Hotkey(deselect_u_hotkey);
        move_up_left_key = Add_Hotkey(move_up_left_hotkey);
        move_up_key = Add_Hotkey(move_up_hotkey);
        move_up_right_key = Add_Hotkey(move_up_right_hotkey);
        move_left_key = Add_Hotkey(move_left_hotkey);
        move_right_key = Add_Hotkey(move_right_hotkey);
        move_down_left_key = Add_Hotkey(move_down_left_hotkey);
        move_down_key = Add_Hotkey(move_down_hotkey);
        move_down_right_key = Add_Hotkey(move_down_right_hotkey);
        save_game_key = Add_Hotkey(save_game_hotkey);
        surveyor_key = Add_Hotkey(surveyor_hotkey); /* F1 to F9: the advisors */
        cartographer_key = Add_Hotkey(cartographer_hotkey);
        apprentice_key = Add_Hotkey(apprentice_hotkey);
        historian_key = Add_Hotkey(historian_hotkey);
        astrologer_key = Add_Hotkey("\022");
        chancellor_key = Add_Hotkey("\023");
        tax_collector_key = Add_Hotkey("\024");
        grand_vizier_key = Add_Hotkey("\025");
        mirror_key = Add_Hotkey("\026");
        strategic_combat_key = Add_Key_String("K");
        auto_end_turn_key = Add_Key_String("A");
        input = Get_Input();
        if (input == surveyor_key) {
            Run_Advisor(0);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == cartographer_key) {
            Run_Advisor(1);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == apprentice_key) {
            Run_Advisor(2);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == historian_key) {
            Run_Advisor(3);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == astrologer_key) {
            Run_Advisor(4);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == chancellor_key) {
            Run_Advisor(5);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == tax_collector_key) {
            Run_Advisor(6);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == grand_vizier_key) {
            Run_Advisor(7);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == mirror_key) {
            Run_Advisor(8);
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
            Restore_Main_Screen();
        }
        if (input == auto_end_turn_key && Is_Debug_Disabled() == 0) {
            debug_auto_end_turn = 1 - debug_auto_end_turn;
        }
        /* P re-rolls every computer wizard's personality; unlike the other debug keys it is not
           checked against Is_Debug_Disabled. */
        if (input == personality_key) {
            for (i = 1; i < num_players; i++) {
                wizard_records[i].personality = Roll_Die(6) - 1;
            }
        }
        if (input == strategic_combat_key && Is_Debug_Disabled() == 0) {
            strategic_combat_only = 1 - strategic_combat_only;
            debug_strategic_combat = 1 - debug_strategic_combat;
        }
        if (input == number_sign_key && Is_Debug_Disabled() == 0) {
        }
        if (input == debug_t_key && Is_Debug_Disabled() == 0) {
            unused_debug_t_toggle = 1 - unused_debug_t_toggle;
        }
        if (input == landmasses_key && Is_Debug_Disabled() == 0) {
            debug_landmasses = 1 - debug_landmasses;
        }
        if (input == save_game_key) {
            Save_Game(8);
        }
        if (input == x_key) {
        }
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
        if (input == info_control) {
            Play_Click_Sound();
            cur_screen = 0xE;
            done = 1;
        }
        if (input == game_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = 1;
        }
        if (input == cities_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = 3;
        }
        if (input == magic_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = 6;
        }
        if (input == armies_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = 2;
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
                cur_screen = 0xC;
            }
        }
        if (input == patrol_control) {
            Play_Click_Sound();
            Start_Group_Blink();
            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, 1, 0, 0);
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
            case 9:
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
            case 2:
                Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, 8, 0, 0);
                Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
                Restore_Main_Screen();
                if (all_units_moved == 1) {
                    skip_draw = 1;
                }
                break;
            case 0:
                done = -1;
                cur_screen = 7;
                break;
            case 1:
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
            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, 4, 0, 0);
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
            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, 5, 0, 0);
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
        if (input == next_turn_control || (time_stop_player > 0 && human_player + 1 != time_stop_player) ||
            (all_units_moved == 1 && asked == 0 && end_of_turn_wait == 0 && Any_Unit_Without_Standing_Order() == 1)) {
            Play_Click_Sound();
            Wizard_Net_Income(human_player, &gold, &food, &mana);
            skip_draw = 1;
            if (food < 0) {
                if (input == next_turn_control || asked == 0) {
                    if (time_stop_player > 0 && human_player + 1 != time_stop_player) {
                        confirm = 1; /* another wizard's Time Stop: the turn ends without asking */
                    } else if (food < 0) {
                        confirm = Show_Confirm_Box("Some units do not have enough food and will die unless you allocate more farmers in a city.  Do you wish to allow them to die?");
                    }
                    if (confirm == 1) {
                        done = -1;
                        cur_screen = -1;
                        Redraw_Main_Screen();
                        Clear_Controls();
                        Show_Back_Page();
                        cur_screen = 0xA;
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
                cur_screen = 0xA;
                asked = 0;
                done = -1;
            }
            Set_Redraw_Routine(Redraw_Main_Screen, 1);
        }
        if (input == move_up_key) {
            Move_Group_One_Square(8);
            skip_draw = 1;
        }
        if (input == move_up_left_key) {
            Move_Group_One_Square(7);
            skip_draw = 1;
        }
        if (input == move_up_right_key) {
            Move_Group_One_Square(9);
            skip_draw = 1;
        }
        if (input == move_left_key) {
            Move_Group_One_Square(4);
            skip_draw = 1;
        }
        if (input == move_right_key) {
            Move_Group_One_Square(6);
            skip_draw = 1;
        }
        if (input == move_down_left_key) {
            Move_Group_One_Square(1);
            skip_draw = 1;
        }
        if (input == move_down_key) {
            Move_Group_One_Square(2);
            skip_draw = 1;
        }
        if (input == move_down_right_key) {
            Move_Group_One_Square(3);
            skip_draw = 1;
        }
        /* A left click on the map sends the group there: with no Moves left it gets a go-to order
           (none if no path); a click on its own square cancels a shown go-to path. */
        if (input == map_grid_control && num_cur_group_units != 0) {
            moves_left = Selected_Units_Moves();
            if (moves_left < 1) {
                Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, 3, (map_view_x + map_grid_col) % 60,
                    (map_view_y + map_grid_row) % 40);
                unit = cur_group_units[0].unit;
                Find_Go_To_Path(unit);
                if (num_path_steps < 1) {
                    Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, 0, (map_view_x + map_grid_col) % 60,
                        (map_view_y + map_grid_row) % 40);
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
                    if (unit_y >= map_view_y && map_view_y + 10 > unit_y) {
                        in_view = 0;
                        unit_col = unit_list[unit].x;
                        if (unit_col >= map_view_x) {
                            unit_col -= map_view_x;
                            in_view = 1;
                        } else {
                            unit_col += 60; /* the map wraps east to west */
                            if (unit_col >= map_view_x && map_view_x + 12 > unit_col) {
                                unit_col -= map_view_x;
                                in_view = 1;
                            }
                        }
                        if (in_view == 1 && map_grid_col == unit_col && unit_y - map_view_y == map_grid_row) {
                            Set_Group_Order(human_player, &map_view_x, &map_view_y, &map_plane, 0, 0, 0);
                            moving_on_go_to = 0;
                            path_shown = 0;
                        }
                    }
                }
            } else {
                unused_main_screen_changed = 1;
                if (all_units_moved == 0) {
                    x = (map_view_x + map_grid_col) % 60;
                    y = map_view_y + map_grid_row;
                    if (Move_Group_Through_Earth_Gate(x, y, map_plane) == 0) {
                        /* Both branches are the same; the game's bytes have both. */
                        if (Selected_Units_Can_Change_Planes() == 0) {
                            if (unit_list[cur_group_units[0].unit].plane == map_plane || unit_list[cur_group_units[0].unit].in_tower == 1) {
                                Move_Group_To_Square(x, y, human_player, &map_view_x, &map_view_y, &map_plane);
                            } else {
                                Show_Warning("The selected units cannot move on this plane.");
                            }
                        } else {
                            if (unit_list[cur_group_units[0].unit].plane == map_plane || unit_list[cur_group_units[0].unit].in_tower == 1) {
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
                if (square_entry < 1000) {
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
                        x = map_grid_col * 20;
                        y = map_grid_row * 18 + 20;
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
                } else if (square_entry < 1100) {
                    cur_city = square_entry - 1000;
                    if (city_list[cur_city].owner == human_player) {
                        if (city_list[cur_city].size == 0) {
                            screen_transition = 4;
                            transition_zoom_x = map_grid_col * 20;
                            transition_zoom_y = map_grid_row * 18 + 20;
                            transition_zoom_steps = 8;
                            Clear_Help_Regions();
                            x = map_grid_col * 20;
                            y = map_grid_row * 18 + 20;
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
                            screen_transition = 4;
                            transition_zoom_x = map_grid_col * 20;
                            transition_zoom_y = map_grid_row * 18 + 20;
                            transition_zoom_steps = 8;
                            cur_screen = 0;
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
                map_view_target_x += map_grid_col - 6;
                map_view_target_y += map_grid_row - 5;
                Clamp_Map_View_Target();
            }
        }
        if (abs(input) == minimap_control) {
            Play_Click_Sound();
            Get_Minimap_Origin(&x, &y, (map_view_x + 6) % 60, map_view_y + 5, 0x3A, 0x1E);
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
                cur_screen = 0xA;
                idle_loops = -1;
                input = 0;
            } else {
                idle_loops++;
            }
            Draw_Debug_Labeled_Number(0x19, 0, game_turn, "turn");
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

    unused_control_4 = -1000;
    unused_control_3 = -1000;
    unused_control_2 = -1000;
    unused_control_1 = -1000;
    map_grid_control = -1000;
    minimap_control = -1000;
    next_turn_control = -1000;
    special_action_control = -1000;
    patrol_control = -1000;
    wait_control = -1000;
    done_control = -1000;
    game_control = -1000;
    spells_control = -1000;
    armies_control = -1000;
    cities_control = -1000;
    magic_control = -1000;
    info_control = -1000;
    plane_control = -1000;
    for (i = 0; i < 9; i++) {
        group_unit_controls[i] = -1000;
    }
    if (num_cur_group_units > 0) {
        Add_Group_Unit_Controls();
    } else if (all_units_moved == 1) {
        next_turn_control = Add_Click_Area(0xF8, 0xAF, 0x139, 0xC7, next_turn_hotkey, -1);
    }
    /* the same test twice, not one block: the code tests again */
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y) {
        map_grid_control = Add_Grid_Control(0, 0x14, 0x14, 0x12, 0xC, 0xA, &map_grid_col, &map_grid_row, -1);
    }
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y) {
        minimap_control = Add_Grid_Control(0xFB, 0x15, 1, 1, 0x3A, 0x1E, &minimap_grid_col, &minimap_grid_row, -1);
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
        done_control = Add_Button(0xF6, 0xB0, no_label, group_done_button_picture, "D", -1);
        patrol_control = Add_Button(0x118, 0xB0, no_label, group_patrol_button_picture, no_label, -1);
        wait_control = Add_Button(0xF6, 0xBA, no_label, group_wait_button_picture, "W", -1);
        special_action_control = -1000;
        if (special_action != -1) {
            switch (special_action) {
            case 2:
                special_action_control = Add_Button(0x118, 0xBA, no_label, group_purify_button_picture, no_label, -1);
                break;
            case 9:
                special_action_control = Add_Button(0x118, 0xBA, no_label, group_meld_button_picture, no_label, -1);
                break;
            default:
                special_action_control = Add_Button(0x118, 0xBA, no_label, group_build_button_picture, "B", -1);
                break;
            }
        }
    }
    if (num_cur_group_units < 1) {  /* tested again, not an else: the code has the second test */
        done_control = -1000;
        patrol_control = -1000;
        wait_control = -1000;
        special_action_control = -1000;
        if (all_units_moved == 0) {
            wait_control = Add_Button(0xF6, 0xBA, no_label, group_wait_button_picture, "W", -1);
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
        Draw_Picture(0xF6, 0xB0, group_done_button_picture);
        help_regions[7].help_entry = 0xDF;
        Set_Picture_Frame(group_patrol_button_picture, 0);
        Draw_Picture(0x118, 0xB0, group_patrol_button_picture);
        help_regions[8].help_entry = 0xE0;
        Set_Picture_Frame(group_wait_button_picture, 0);
        Draw_Picture(0xF6, 0xBA, group_wait_button_picture);
        help_regions[9].help_entry = 0xE1;
        if (special_action != -1) {
            switch (special_action) {
            case 2:
                Set_Picture_Frame(group_purify_button_picture, 0);
                Draw_Picture(0x118, 0xBA, group_purify_button_picture);
                help_regions[10].help_entry = 0xE3;
                break;
            case 9:
                Set_Picture_Frame(group_meld_button_picture, 0);
                Draw_Picture(0x118, 0xBA, group_meld_button_picture);
                help_regions[10].help_entry = 0xE4;
                break;
            default:
                Set_Picture_Frame(group_build_button_picture, 0);
                Draw_Picture(0x118, 0xBA, group_build_button_picture);
                help_regions[10].help_entry = 0xE2;
                break;
            }
        } else {
            Set_Picture_Frame(no_special_action_picture, 0);
            Draw_Picture(0x118, 0xBA, no_special_action_picture);
            help_regions[10].help_entry = -1;
        }
    } else {
        Set_Picture_Frame(group_done_disabled_picture, 0);
        Draw_Picture(0xF6, 0xB0, group_done_disabled_picture);
        help_regions[7].help_entry = -1;
        Set_Picture_Frame(group_patrol_disabled_picture, 0);
        Draw_Picture(0x118, 0xB0, group_patrol_disabled_picture);
        help_regions[8].help_entry = -1;
        Set_Picture_Frame(no_special_action_picture, 0);
        Draw_Picture(0x118, 0xBA, no_special_action_picture);
        help_regions[10].help_entry = -1;
        Set_Picture_Frame(group_wait_button_picture, 0);
        Draw_Picture(0xF6, 0xBA, group_wait_button_picture);
        help_regions[9].help_entry = -1;
    }
}

/* Adds the overland map's row of buttons along the top: Game, Spells, Armies, Cities, Magic, Info
   and Plane. */
void far Add_Menu_Bar_Buttons(void)
{
    game_control = Add_Button(7, 4, no_label, game_button_picture, "G", -1);
    spells_control = Add_Button(0x2F, 4, no_label, spells_button_picture, "S", -1);
    armies_control = Add_Button(0x59, 4, no_label, armies_button_picture, "A", -1);
    cities_control = Add_Button(0x8C, 4, no_label, cities_button_picture, no_label, -1);
    magic_control = Add_Button(0xB8, 4, no_label, magic_button_picture, "M", -1);
    info_control = Add_Button(0xE2, 4, no_label, info_button_picture, "I", -1);
    plane_control = Add_Button(0x10E, 4, no_label, plane_button_picture, plane_hotkey, -1);
}

/* Draws the overland map's row of buttons along the top: Game, Spells, Armies, Cities, Magic, Info
   and Plane. */
void far Draw_Menu_Bar_Buttons(void)
{
    Set_Picture_Frame(game_button_picture, 0);
    Draw_Picture(7, 4, game_button_picture);
    Set_Picture_Frame(spells_button_picture, 0);
    Draw_Picture(0x2F, 4, spells_button_picture);
    Set_Picture_Frame(armies_button_picture, 0);
    Draw_Picture(0x59, 4, armies_button_picture);
    Set_Picture_Frame(cities_button_picture, 0);
    Draw_Picture(0x8C, 4, cities_button_picture);
    Set_Picture_Frame(magic_button_picture, 0);
    Draw_Picture(0xB8, 4, magic_button_picture);
    Set_Picture_Frame(info_button_picture, 0);
    Draw_Picture(0xE2, 4, info_button_picture);
    Set_Picture_Frame(plane_button_picture, 0);
    Draw_Picture(0x10E, 4, plane_button_picture);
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
        group_unit_controls[i] = Add_Click_Area(left - 1, top - 1, right - 2, bottom - 2, no_label, -1);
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

/* Moves the human player's selected group one square in direction, laid out as the numeric keypad
   (7 8 9 above, 4 6 beside, 1 2 3 below), if it has Moves left; the main screen's movement keys.
   A group that can change planes but stands on the plane not shown, off a Tower, gets a warning instead. */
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
    if (all_units_moved != 0) {  /* a test of its own, not joined with ||: the bytes */
        return;
    }
    /* BUG: in the map's leftmost column, the keys 7, 4 and 1 send the group across the edge one
       row higher than meant: 7 two rows up, 4 up and left, 1 straight left. (x - 1) % 60 is -1,
       not 59, and the path search reads column -1 of a row as column 59 of the row above. */
    /* LATENT BUG: a direction of 5 or outside 1-9 would send the group toward a garbage square:
       no case sets x and y. Run_Main_Screen, the only caller, passes only 1-4 and 6-9. */
    switch (direction) {
    case 1:
        x = (unit_list[cur_group_units[0].unit].x - 1) % 60;
        y = unit_list[cur_group_units[0].unit].y + 1;
        break;
    case 2:
        x = unit_list[cur_group_units[0].unit].x;
        y = unit_list[cur_group_units[0].unit].y + 1;
        break;
    case 3:
        x = (unit_list[cur_group_units[0].unit].x + 1) % 60;
        y = unit_list[cur_group_units[0].unit].y + 1;
        break;
    case 4:
        x = (unit_list[cur_group_units[0].unit].x - 1) % 60;
        y = unit_list[cur_group_units[0].unit].y;
        break;
    case 6:
        x = (unit_list[cur_group_units[0].unit].x + 1) % 60;
        y = unit_list[cur_group_units[0].unit].y;
        break;
    case 7:
        x = (unit_list[cur_group_units[0].unit].x - 1) % 60;
        y = unit_list[cur_group_units[0].unit].y - 1;
        break;
    case 8:
        x = unit_list[cur_group_units[0].unit].x;
        y = unit_list[cur_group_units[0].unit].y - 1;
        break;
    case 9:
        x = (unit_list[cur_group_units[0].unit].x + 1) % 60;
        y = unit_list[cur_group_units[0].unit].y - 1;
        break;
    }
    if (y < 0) {
        y = 0;
    }
    if (y >= 40) {
        y = 39;
    }
    /* BUG: a group that cannot change planes, which the Plane button leaves selected on the plane
       no longer shown, still moves by key, its path found over the shown plane's terrain, where a
       click on the map warns that it cannot move on this plane. The plane is tested only when
       Selected_Units_Can_Change_Planes returns 1; Run_Main_Screen's map click tests it either way.
       Fixed in CP 1.60 (W796FIX). */
    if (Selected_Units_Can_Change_Planes() == 0) {
        Move_Group_To_Square(x, y, human_player, &map_view_x, &map_view_y, &map_plane);
    } else if (unit_list[cur_group_units[0].unit].plane == map_plane || unit_list[cur_group_units[0].unit].in_tower == 1) {
        Move_Group_To_Square(x, y, human_player, &map_view_x, &map_view_y, &map_plane);
    } else {
        Show_Warning("The selected units cannot move on this plane.");
    }
    Restore_Main_Screen();
}



