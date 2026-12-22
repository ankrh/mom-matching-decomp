#include "MOM.H"
int units_immobilized;
int wizard_city_combat;
char combat_city_name[14];
int collateral_damage; /* +1 per turn per attacker unit inside the city, +5 per vortex there; doubled, the % chance each townsfolk dies */
int silent_sound; /* SOUNDFX entry 0x6A, played to stop the sound playing */
int combat_music;
int defender_sees_invisible;
int attacker_sees_invisible;
int combat_cancel_button;
int combat_info_button_disabled;
int combat_flee_button_disabled;
int g_C428;
int combat_done_button_disabled;
int combat_wait_button_disabled;
int combat_spell_button_disabled;
int computer_side_moved;
int auto_combat;
int computer_side;
int human_side;
int wizard_can_cast;
int first_defender_enchantment_icon;
int first_attacker_enchantment_icon;
int combat_opponent; /* the side not human_player's; 5 neutral (Monsters or Raiders), 6 none */
int defender_enchantment_controls[15];
int attacker_enchantment_controls[15];
int combat_plane;
int combat_y;
int combat_x;
int num_attacker_enchantment_icons;
int num_defender_enchantment_icons;
int defender_enchantment_icons[15][2]; /* {picture, help entry} */
int attacker_enchantment_icons[15][2]; /* {picture, help entry} */
int combat_enchantment_icons[15];
int combat_turn;
int no_unit_can_move;
int combat_terrain; /* 6 ocean, 2-4 terrain 0xA8-0xAA, else 0 */
struct Mouse_Region *combat_mouse_region;
signed char *combat_grid[22]; /* [y][x]: battle unit on the square, -1 reachable, -2 not, 99 wall to attack */
int figure_pictures[19];
int combat_info_button;
int combat_flee_button;
int combat_auto_button;
int combat_done_button;
int combat_wait_button;
int combat_spell_button;
int active_battle_unit;
int combat_defender;
int combat_attacker;
int num_battle_units;
int mouse_battle_unit;
/* [pair of combat_wide_enchantments entries]: {combat_enchantment_icons index, help entry} */
int combat_enchantment_icon_table[15][2] = {{0, 0x258}, {1, 0x259}, {2, 0x25A}, {3, 0x25B}, {4, 0x25C}, {5, 0x25D}, {6, 0x25E}, {7, 0x25F}, {8, 0x260}, {9, 0x261}, {10, 0x262}, {11, 0x263}, {12, 0x278}, {13, 0x2FF}, {14, 0x31D}};

/*
 * Runs a battle: sets up the combat screen, loops on the player's input (map clicks, buttons, unit
 * info) until a side wins or flees, then reports the outcome; returns 1 if the side in
 * combat_attacker won.
 */
int far FUN_6B110(int p06, int p08, int *p0A, int p0C, int p0E, int p10, int p12, int p14,
    int p16)
{
    int key;
    int done;
    int redraw;
    int h08;
    int x;
    int y;
    int hMap;
    int col;
    int row;
    int h14;
    int h16;
    int h18;
    int h1A;
    int h1C;
    int h1E;
    int h20;
    int h22;
    long savedL;
    int saved;
    int sel;
    int h2C;
    int winner;
    int fled;
    int n32;
    int outcome;
    int i;
    int unit;

    ai_idle_turns = 0;
    wizard_city_combat = 0;
    if (combat_target_type == 1 && p08 != 5) wizard_city_combat = 1;
    opponent_fled = 0;
    fled = 0;
    Disable_Redraw_Routine();
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Draw_Controls_And_Flip();
    screen_transition = 0;
    if (combat_target_type == 1) {
        Far_String_Copy(combat_city_name, 0, &city_list[combat_target_idx]);
    }
    Allocate_Combat_Buffers();
    Allocate_Combat_Tables_And_Icons();
    combat_x = p0E;
    combat_y = p10;
    combat_plane = p12;
    combat_attacker = p06;
    combat_defender = p08;
    Load_Pictures_For_Combat();
    Set_Up_Combat_Map(p0E, p10, p12);
    n32 = Set_Up_Battle_Units(p0C, p0A);
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Combat_Screen, 1);
    first_attacker_enchantment_icon = 0;
    first_defender_enchantment_icon = 0;
    combat_terrain = Get_Combat_Terrain(p0E, p10, p12, 0);
    List_Combat_Enchantment_Icons();
    Find_Combat_Node_Aura();
    no_unit_can_move = 0;
    combat_turn = 0;
    wizard_can_cast = 1;
    num_combat_effects = Count_Combat_Effects();
    Calc_Combat_Bonuses(combat_terrain);
    Save_World_Data_Space();
    silent_sound = Load_LBX_Entry_Into_Space("SOUNDFX", 0x6A, world_data_space);
    if (combat_opponent != 5) {
        combat_music = Append_LBX_Entry_To_Space("MUSIC", wizard_records[combat_opponent].portrait * 2 + Roll_Die(2) + 70, world_data_space);
    } else {
        i = Roll_Die(2) + 101;
        combat_music = Append_LBX_Entry_To_Space("MUSIC", i, world_data_space);
    }
    if (background_music == 1) Play_Music_Or_Sound(combat_music);
    units_immobilized = 0;
    ai_defend_walls = 1;
    mouse_battle_unit = -1;
    Reset_Color_Cycle();
    Load_Picture_Base_Palette(combat_panel_picture);
    Apply_Palette();
    Cycle_Palette_Color(0xC6, 0, 0, 0, 0x37, 0, 0, 8);
    Flag_Palette_Range(0, 0xF3);
    Build_Remap_Tables();
    Set_Active_Battle_Unit(combat_attacker == human_player ? 0 : num_battle_units - n32);
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    g_C79C = 1;
    Draw_Combat_Screen();
    Show_Back_Page();
    collateral_damage = 0;
    done = 0;
    combat_turn_started = 1;
    auto_combat = 0;
    Start_Combat_Turn();
    units_immobilized = 0;
    Set_Active_Battle_Unit(combat_attacker == human_player ? 0 : num_battle_units - n32);
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    g_C79C = 1;
    Draw_Combat_Screen();
    Show_Back_Page();
    computer_side_moved = 0;
    if (combat_defender == computer_side) {
        AI_Cast_Then_Take_Combat_Turn(combat_defender);
        Start_Combat_Turn();
        computer_side_moved = 1;
    }
    winner = Check_Combat_End();
    if (winner != -1) done = -1;
    no_unit_can_move = 0;
    if (combat_attacker == human_player) {
        Activate_Next_Battle_Unit(human_player);
    } else {
        Set_Active_Battle_Unit(num_battle_units - n32);
    }
    Draw_Combat_Screen();
    Show_Back_Page();
    Fill_Combat_Grid();
    Set_Input_Delay(3);
    List_Combat_Enchantment_Icons();
    Clear_Help_Regions();
    Set_Combat_Help();
    g_C79C = 1;
    while (done == 0) {
        Set_Redraw_Routine(Draw_Combat_Screen, 1);
        Mark_Time();
        Clear_Controls();
        if (auto_combat == 1) {
            h2C = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
            key = Get_Input();
            if (key == h2C) {
                Play_Click_Sound();
                auto_combat = 0;
                computer_side_moved = 0;
                g_C79C = 1;
                End_Combat_Turn();
                End_Auto_Combat();
                g_C79C = 1;
                units_immobilized = 0;
            } else {
                End_Combat_Turn();
            }
            winner = Check_Combat_End();
            if (winner != -1) {
                done = -1;
                key = -1;
            }
        } else {
            if ((battle_units[active_battle_unit].moves > 0 && (battle_units[active_battle_unit].mana >= 3
                    || Battle_Unit_Can_Cast_Spells(active_battle_unit) == 1 || battle_units[active_battle_unit].charges > 0)) || wizard_can_cast == 1) {
                h14 = Add_Button(0x90, 0xA8, "", combat_spell_button, "S", -1);
            } else {
                h14 = -1000;
            }
            h16 = Add_Button(0xAA, 0xA8, "", combat_wait_button, "W", -1);
            h18 = Add_Button(0xAA, 0xBC, "", combat_done_button, "D", -1);
            if (num_combat_effects > 0) {
                h1E = Add_Button(0x90, 0xB2, "", combat_info_button, "U", -1);
            } else {
                h1E = -1000;
            }
            h1A = Add_Button(0xAA, 0xB2, "", combat_auto_button, "A", -1);
            h1C = Add_Button(0x90, 0xBC, "", combat_flee_button, "F", -1);
            h22 = Add_Click_Area(0x53, 0xAD, 0x74, 0xC6, "", -1);
            Add_Combat_Enchantment_Controls();
            h08 = Add_Click_Area(0, 0xA4, 0x13F, 0xC7, "\033", -1);
            hMap = Add_Grid_Control(0, 0, 1, 1, 0x13F, 0xA4, &x, &y, -1);
            h20 = Add_Hotkey(" ");
            key = Get_Input();
            if (key == h1A) {
                Play_Click_Sound();
                Set_Mouse_Regions(1, &standard_mouse_regions[0]);
                active_tile_shown = 0;
                mouse_tile_shown = 0;
                auto_combat = 1 - auto_combat;
                no_unit_can_move = 0;
                Clear_Controls();
                key = 0;
                AI_Cast_Then_Take_Combat_Turn(human_side);
                winner = Check_Combat_End();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if ((battle_units[active_battle_unit].moves < 1 && battle_units[active_battle_unit].action != 4)
                    || battle_units[active_battle_unit].status > 0) {
                battle_units[active_battle_unit].moving = 0;
                battle_units[active_battle_unit].moves = 0;
                battle_units[active_battle_unit].action = 4;
                if ((battle_units[active_battle_unit].combat_spells & 2) && battle_units[active_battle_unit].confusion == 2) {
                    if (battle_units[active_battle_unit].owner == combat_attacker) {
                        battle_units[active_battle_unit].owner = combat_defender;
                    } else {
                        battle_units[active_battle_unit].owner = combat_attacker;
                    }
                }
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                key = -1;
                redraw = 1;
                g_C79C = 1;
                winner = Check_Combat_End();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (battle_units[active_battle_unit].confusion == 1 && battle_units[active_battle_unit].moves > 0) {
                Move_Confused_Unit_Randomly(active_battle_unit);
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                key = -1;
                redraw = 1;
                g_C79C = 1;
                winner = Check_Combat_End();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            for (i = 0; i < num_attacker_enchantment_icons && i < 4 && num_attacker_enchantment_icons > 4; i++) {
                if (attacker_enchantment_controls[i] == key) {
                    Play_Click_Sound();
                    first_attacker_enchantment_icon += 4;
                    if (first_attacker_enchantment_icon > 8) first_attacker_enchantment_icon = 0;
                    g_C79C = 1;
                    break;
                }
            }
            for (i = 0; i < num_defender_enchantment_icons && i < 4 && num_defender_enchantment_icons > 4; i++) {
                if (defender_enchantment_controls[i] == key) {
                    Play_Click_Sound();
                    first_defender_enchantment_icon += 4;
                    if (first_defender_enchantment_icon > 8) first_defender_enchantment_icon = 0;
                    g_C79C = 1;
                    break;
                }
            }
            if (key == h1C) {
                units_immobilized = 0;
                Play_Click_Sound();
                Set_Mouse_Regions(1, &standard_mouse_regions[0]);
                if (Show_Confirm_Box("Do you wish to flee?") == 1) {
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].owner == human_side) {
                            battle_units[i].action = 150;
                            if (battle_units[i].status == 0 || battle_units[i].status == 3) {
                                battle_units[i].status = 2;
                            }
                        }
                    }
                    winner = computer_side;
                    fled = 1;
                    done = -1;
                }
                Fill_Combat_Grid();
                redraw = 1;
            }
            if (key == hMap) {
                units_immobilized = 0;
                mouse_tile_x = Screen_To_Combat_Square_X(x + 4, y + 4);
                mouse_tile_y = Screen_To_Combat_Square_Y(x + 4, y + 4);
                Battle_Unit_Move_Or_Attack(active_battle_unit, mouse_tile_x, mouse_tile_y);
                for (i = 0; i < num_battle_units; i++) Set_Invisibility_Effect(i);
                Fill_Combat_Grid();
                g_C79C = 1;
                winner = Check_Combat_End();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (key == -hMap) {
                col = Screen_To_Combat_Square_X(x + 4, y + 4);
                row = Screen_To_Combat_Square_Y(x + 4, y + 4);
                unit = combat_grid[row][col];
                if (unit >= 0 && battle_units[unit].status == 0) {
                    if (battle_units[unit].owner == human_player) {
                        if (active_battle_unit == unit) {
                            Play_Click_Sound();
                            Clear_Help_Regions();
                            Set_Mouse_Regions(1, &standard_mouse_regions[0]);
                            saved = battle_units[unit].moves;
                            battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
                            savedL = unit_list[battle_units[unit].unit_idx].enchantments;
                            unit_list[battle_units[unit].unit_idx].enchantments =
                                battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
                            Far_Copy(battle_unit, &battle_units[unit], 0x6E);
                            Run_Combat_Unit_View(0x3D, 6, 0x59, 0xAE, 0x75, 0xC2, 2, battle_units[unit].unit_idx);
                            battle_units[unit].moves = saved;
                            unit_list[battle_units[unit].unit_idx].enchantments = savedL;
                            Allocate_Combat_Near_Buffers();
                            Fill_Combat_Grid();
                            Set_Redraw_Routine(Draw_Combat_Screen, 1);
                            List_Combat_Enchantment_Icons();
                            Draw_Combat_Background();
                            Clear_Help_Regions();
                            Set_Combat_Help();
                            g_C79C = 1;
                        } else {
                            Set_Active_Battle_Unit(unit);
                            Fill_Combat_Grid();
                            g_C79C = 1;
                        }
                    } else {
                        Play_Click_Sound();
                        Clear_Help_Regions();
                        Set_Mouse_Regions(1, &standard_mouse_regions[0]);
                        saved = battle_units[unit].moves;
                        battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
                        savedL = unit_list[battle_units[unit].unit_idx].enchantments;
                        unit_list[battle_units[unit].unit_idx].enchantments =
                            battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
                        Far_Copy(battle_unit, &battle_units[unit], 0x6E);
                        Run_Combat_Unit_View(0x3D, 6, 0x59, 0xAE, 0x75, 0xC2, 2, battle_units[unit].unit_idx);
                        battle_units[unit].moves = saved;
                        unit_list[battle_units[unit].unit_idx].enchantments = savedL;
                        Allocate_Combat_Near_Buffers();
                        Fill_Combat_Grid();
                        Set_Redraw_Routine(Draw_Combat_Screen, 1);
                        List_Combat_Enchantment_Icons();
                        Draw_Combat_Background();
                        Clear_Help_Regions();
                        Set_Combat_Help();
                        g_C79C = 1;
                    }
                }
            }
            if (key == h14) {
                Play_Click_Sound();
                redraw = 1;
                Clear_Help_Regions();
                if (battle_units[active_battle_unit].moves > 0 && (battle_units[active_battle_unit].mana >= 3
                        || Battle_Unit_Can_Cast_Spells(active_battle_unit) == 1 || battle_units[active_battle_unit].charges > 0)) {
                    Cast_Spell_As_Wizard_Or_Unit(active_battle_unit);
                } else if (wizard_can_cast == 1) {
                    sel = ((int (far *)(int, int, int, int))Cast_Combat_Spell)(human_player + 20, combat_x,
                        combat_y, combat_plane);
                    switch (sel) {
                    case 0:
                        Show_Combat_Cast_Warning(2);
                        break;
                    case 1:
                        break;
                    case 2:
                        wizard_can_cast = 0;
                        units_immobilized = 0;
                        break;
                    }
                } else {
                    Show_Combat_Cast_Warning(1);
                }
                redraw = 1;
                Set_Redraw_Routine(Draw_Combat_Screen, 1);
                Fill_Combat_Grid();
                List_Combat_Enchantment_Icons();
                Draw_Combat_Background();
                Clear_Help_Regions();
                Set_Combat_Help();
                g_C79C = 1;
                winner = Check_Combat_End();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (key == h16) {
                units_immobilized = 0;
                Play_Click_Sound();
                battle_units[active_battle_unit].action = 5;
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                g_C79C = 1;
            }
            if (key == h1E) {
                units_immobilized = 0;
                Play_Click_Sound();
                Clear_Help_Regions();
                Show_Combat_Info_Panel();
                Allocate_Combat_Near_Buffers();
                Set_Redraw_Routine(Draw_Combat_Screen, 1);
                Fill_Combat_Grid();
                List_Combat_Enchantment_Icons();
                Draw_Combat_Background();
                Clear_Help_Regions();
                Set_Combat_Help();
                g_C79C = 1;
            }
            if (key == h18 || key == h20) {
                units_immobilized = 0;
                Play_Click_Sound();
                battle_units[active_battle_unit].action = 4;
                battle_units[active_battle_unit].moves = 0;
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                if (no_unit_can_move == 1) redraw = 1;
                g_C79C = 1;
                winner = Check_Combat_End();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (key == -h22) {
                Play_Click_Sound();
                Clear_Help_Regions();
                saved = battle_units[active_battle_unit].moves;
                battle_units[active_battle_unit].moves = Calculate_Battle_Unit_Movement(active_battle_unit);
                savedL = unit_list[battle_units[active_battle_unit].unit_idx].enchantments;
                unit_list[battle_units[active_battle_unit].unit_idx].enchantments =
                    battle_units[active_battle_unit].combat_enchantments | unit_list[battle_units[active_battle_unit].unit_idx].enchantments;
                Far_Copy(battle_unit, &battle_units[active_battle_unit], 0x6E);
                Run_Combat_Unit_View(0x3D, 6, 0x59, 0xAE, 0x75, 0xC2, 2, battle_units[active_battle_unit].unit_idx);
                battle_units[active_battle_unit].moves = saved;
                unit_list[battle_units[active_battle_unit].unit_idx].enchantments = savedL;
                Allocate_Combat_Near_Buffers();
                Fill_Combat_Grid();
                Set_Redraw_Routine(Draw_Combat_Screen, 1);
                Draw_Combat_Background();
                List_Combat_Enchantment_Icons();
                Clear_Help_Regions();
                Set_Combat_Help();
                g_C79C = 1;
            }
            if (battle_units[active_battle_unit].owner != human_side) {
                no_unit_can_move = 1;
                units_immobilized = 0;
            }
            if (done == 0 && no_unit_can_move == 1 && units_immobilized == 0) {
                no_unit_can_move = 0;
                End_Combat_Turn();
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                key = -1;
                redraw = 1;
                g_C79C = 1;
                winner = Check_Combat_End();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (done == 0 && redraw == 0) {
                Draw_Combat_Screen();
                Set_Combat_Move_Cursor();
                Show_Back_Page();
                Wait_Ticks_After_Mark(1);
            }
            redraw = 0;
        }
    }
    Clear_Help_Regions();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Remap_Tables();
    Reset_Color_Cycle();
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_3();
    if (opponent_fled == 1) {
        outcome = 5;
    } else if (winner == human_player) {
        outcome = 1;
    } else if (fled == 1) {
        outcome = 3;
    } else if (combat_turn > 50) {
        outcome = 4;
    } else {
        outcome = 2;
    }
    Restore_Back_Page_From_Page_3();
    Save_Back_Page_To_Page_2();
    Fade_Music_And_Stop_Sound();
    Load_World_Data_Space();
    Load_Pictures_For_Overland();
    Mark_Time();
    Wait_Ticks_After_Mark(1);
    Play_Background_Music();
    Settle_Combat_Results(winner, p14, p16, outcome);
    if (winner == combat_attacker) {
        return 1;
    } else {
        return 0;
    }
}
