/*
 * A combat the human player fights on the combat map, from its opening to its last turn.
 */
#include "GLOBALS.H"
int units_immobilized; /* 1 until one of the human's units can move this turn */
int wizard_city_combat; /* 1: over a wizard's city, which the computer never flees */
char combat_city_name[14];
int collateral_damage; /* +1 per turn per attacker unit inside the city, +5 per vortex there; doubled, the %
                          chance each townsfolk dies */
int silent_sound; /* SOUNDFX entry 106, played to stop the sound playing */
int combat_music;
int defender_sees_invisible; /* 1: a unit of its sees invisible ones */
int attacker_sees_invisible; /* 1: a unit of its sees invisible ones */
int combat_cancel_button;
int combat_info_button_disabled;
int combat_flee_button_disabled;
int unused_combat_auto_disabled;
int combat_done_button_disabled;
int combat_wait_button_disabled;
int combat_spell_button_disabled;
int computer_side_moved; /* 1: the computer has taken its half of this turn */
int auto_combat; /* 1: the computer gives the human's orders too */
int computer_side; /* the player number of the side the computer plays */
int human_side; /* the human's player number */
int wizard_can_cast; /* 1: the human wizard has not cast a spell this turn */
int first_defender_enchantment_icon; /* index of the first one shown, as they scroll */
int first_attacker_enchantment_icon; /* index of the first one shown, as they scroll */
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
int combat_enchantment_icons[NUM_COMBAT_WIDE / 2]; /* by COMBAT_WIDE_ constant / 2 */
int combat_turn; /* from 0; past 50 the attacker withdraws */
int no_unit_can_move; /* 1: none of the human's units can move any more this turn */
int combat_terrain; /* COMBAT_TERRAIN_ constants */
struct Mouse_Region *combat_mouse_region;
signed char *combat_grid[22]; /* [y][x]: battle unit on the square, NOT_A_UNIT a wall to attack, or a GRID_ constant */
int figure_pictures[19];
int combat_info_button;
int combat_flee_button;
int combat_auto_button;
int combat_done_button;
int combat_wait_button;
int combat_spell_button;
int active_battle_unit; /* the unit awaiting orders, a battle_units index */
int combat_defender; /* player number */
int combat_attacker; /* player number */
int num_battle_units;
int mouse_battle_unit; /* the unit under the pointer, -1 none */
/* [pair of combat_wide_enchantments entries]: {combat_enchantment_icons index, help entry} */
int combat_enchantment_icon_table[15][2] = {
    {0, 600},
    {1, 601},
    {2, 602},
    {3, 603},
    {4, 604},
    {5, 605},
    {6, 606},
    {7, 607},
    {8, 608},
    {9, 609},
    {10, 610},
    {11, 611},
    {12, 632},
    {13, 767},
    {14, 797}
};

/*
 * Fights a combat the human player is in on the combat map at x, y, plane: attacker's num_attackers
 * units (unit_list indices) against defender's, the human giving orders until a side wins, flees or
 * the turns run out, then settles it with Settle_Combat_Results, which fills num_items and items with slain
 * heroes' items. Returns 1 if the attacker won.
 * Changed in CP 1.60 (W451FIX): the battle turn no longer ends early or at random, nor after Info,
 * Flee or the end of auto combat, the controls no longer freeze and no message shows on the enemy's
 * first turn.
 * Changed in CP 1.60 (W452DIPL): after the computer's first turn, a defending human's active unit
 * is one of theirs with moves left (Activate_Next_Battle_Unit) instead of their first unit.
 * Changed in CP 1.60 (W458FIX): the battle's terrain is found before its units are set up.
 * Changed in CP 1.60 (W601FIX): the screen is redrawn after the computer's turn and the grid filled
 * at each pass, so invisible units that moved next to the player's can be clicked.
 */
int far Run_Combat(int attacker, int defender, int *attacker_units, int num_attackers, int x, int y,
    int plane, int *num_items, int *items)
{
    int input;
    int done;
    int redraw;
    int unused_panel_area;     /* the panel below the map, or Esc: nothing done with it */
    int mouse_x;
    int mouse_y;
    int map_grid;       /* the map's squares: a left click moves or attacks, a right click shows a unit */
    int square_x;
    int square_y;
    int spell_control;
    int wait_control;
    int done_control;
    int auto_control;
    int flee_control;
    int info_control;
    int space_hotkey;
    int unit_panel_area;    /* the active unit's figure in the panel: a right click shows the unit */
    long saved_enchantments;
    int saved_moves;
    int cast_result;
    int stop_auto_area;
    int winner;
    int fled;
    int num_defenders;
    int outcome;        /* COMBAT_REPORT_ constants */
    int i;
    int clicked_unit;

    ai_idle_turns = 0;
    wizard_city_combat = 0;
    if (combat_target_type == COMBAT_TARGET_CITY && defender != PLAYER_NEUTRAL) wizard_city_combat = 1;
    opponent_fled = 0;
    fled = 0;
    Disable_Redraw_Routine();
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    screen_transition = TRANSITION_NONE;
    if (combat_target_type == COMBAT_TARGET_CITY) {
        Far_String_Copy(combat_city_name, 0, city_list[combat_target_idx].name);
    }
    Allocate_Combat_Buffers();
    Allocate_Combat_Tables_And_Icons();
    combat_x = x;
    combat_y = y;
    combat_plane = plane;
    combat_attacker = attacker;
    combat_defender = defender;
    Load_Pictures_For_Combat();
    Set_Up_Combat_Map(x, y, plane);
    num_defenders = Set_Up_Battle_Units(num_attackers, attacker_units);
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Combat_Screen, 1);
    first_attacker_enchantment_icon = 0;
    first_defender_enchantment_icon = 0;
    combat_terrain = Get_Combat_Terrain(x, y, plane, 0);
    List_Combat_Enchantment_Icons();
    Find_Combat_Node_Aura();
    no_unit_can_move = 0;
    combat_turn = 0;
    wizard_can_cast = 1;
    num_combat_effects = Count_Combat_Effects();
    Calc_Combat_Bonuses(combat_terrain);
    Save_World_Data_Space();
    silent_sound = Load_LBX_Entry_Into_Space("SOUNDFX", SOUND_SILENCE, world_data_space);
    if (combat_opponent != PLAYER_NEUTRAL) {
        combat_music = Append_LBX_Entry_To_Space("MUSIC",
            wizard_records[combat_opponent].portrait * 2 + Roll_Die(2) + (MUSIC_WIZARD_COMBAT - 1),
            world_data_space);
    } else {
        i = Roll_Die(2) + (MUSIC_COMBAT - 1);
        combat_music = Append_LBX_Entry_To_Space("MUSIC", i, world_data_space);
    }
    if (settings.background_music == 1) Play_Music_Or_Sound(combat_music);
    units_immobilized = 0;
    ai_defend_walls = 1;
    mouse_battle_unit = -1;
    Reset_Color_Cycle();
    Load_Picture_Base_Palette(combat_panel_picture);
    Apply_Palette();
    Cycle_Palette_Color(0xC6, 0, 0, 0, 0x37, 0, 0, 8);
    Flag_Palette_Range(0, 0xF3);
    Build_Remap_Tables();
    Set_Active_Battle_Unit(combat_attacker == human_player ? 0 : num_battle_units - num_defenders);
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    unused_combat_screen_changed = 1;
    Draw_Combat_Screen();
    Show_Back_Page();
    collateral_damage = 0;
    done = 0;
    combat_turn_started = 1;
    auto_combat = 0;
    Start_Combat_Turn();
    units_immobilized = 0;
    Set_Active_Battle_Unit(combat_attacker == human_player ? 0 : num_battle_units - num_defenders);
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    unused_combat_screen_changed = 1;
    Draw_Combat_Screen();
    Show_Back_Page();
    computer_side_moved = 0;
    if (combat_defender == computer_side) {
        AI_Cast_Then_Take_Combat_Turn(combat_defender);
        Start_Combat_Turn();
        computer_side_moved = 1;
    }
    winner = Check_Combat_End();
    if (winner != PLAYER_NONE) done = -1;
    no_unit_can_move = 0;
    if (combat_attacker == human_player) {
        Activate_Next_Battle_Unit(human_player);
    } else {
        Set_Active_Battle_Unit(num_battle_units - num_defenders);
    }
    Draw_Combat_Screen();
    Show_Back_Page();
    Fill_Combat_Grid();
    Set_Input_Delay(3);
    List_Combat_Enchantment_Icons();
    Clear_Help_Regions();
    Set_Combat_Help();
    unused_combat_screen_changed = 1;
    while (done == 0) {
        Set_Redraw_Routine(Draw_Combat_Screen, 1);
        Mark_Time();
        Clear_Controls();
        if (auto_combat == 1) {
            stop_auto_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
            input = Get_Input();
            if (input == stop_auto_area) {
                Play_Click_Sound();
                auto_combat = 0;
                computer_side_moved = 0;
                unused_combat_screen_changed = 1;
                End_Combat_Turn();
                End_Auto_Combat();
                unused_combat_screen_changed = 1;
                units_immobilized = 0;
            } else {
                End_Combat_Turn();
            }
            winner = Check_Combat_End();
            if (winner != PLAYER_NONE) {
                done = -1;
                input = -1;
            }
        } else {
            if ((battle_units[active_battle_unit].moves > 0 && (battle_units[active_battle_unit].mana >= 3
                    || Battle_Unit_Can_Cast_Spells(active_battle_unit) == 1
                    || battle_units[active_battle_unit].charges > 0)) || wizard_can_cast == 1) {
                spell_control = Add_Button(144, 168, "", combat_spell_button, "S", -1);
            } else {
                spell_control = NO_CONTROL;
            }
            wait_control = Add_Button(170, 168, "", combat_wait_button, "W", -1);
            done_control = Add_Button(170, 188, "", combat_done_button, "D", -1);
            if (num_combat_effects > 0) {
                info_control = Add_Button(144, 178, "", combat_info_button, "U", -1);
            } else {
                info_control = NO_CONTROL;
            }
            auto_control = Add_Button(170, 178, "", combat_auto_button, "A", -1);
            flee_control = Add_Button(144, 188, "", combat_flee_button, "F", -1);
            unit_panel_area = Add_Click_Area(83, 173, 116, 198, "", -1);
            Add_Combat_Enchantment_Controls();
            unused_panel_area = Add_Click_Area(0, 164, 319, 199, HOTKEY_ESC, -1);
            map_grid = Add_Grid_Control(0, 0, 1, 1, 319, 164, &mouse_x, &mouse_y, -1);
            space_hotkey = Add_Hotkey(" ");
            input = Get_Input();
            if (input == auto_control) {
                Play_Click_Sound();
                Set_Mouse_Regions(1, standard_mouse_regions);
                active_tile_shown = 0;
                mouse_tile_shown = 0;
                auto_combat = 1 - auto_combat;
                no_unit_can_move = 0;
                Clear_Controls();
                input = 0;
                AI_Cast_Then_Take_Combat_Turn(human_side);
                winner = Check_Combat_End();
                if (winner != PLAYER_NONE) {
                    done = -1;
                    input = 0;
                }
            }
            if ((battle_units[active_battle_unit].moves < 1
                    && battle_units[active_battle_unit].action != ACTION_DONE)
                || battle_units[active_battle_unit].status > BATTLE_ACTIVE) {
                battle_units[active_battle_unit].moving = 0;
                battle_units[active_battle_unit].moves = 0;
                battle_units[active_battle_unit].action = ACTION_DONE;
                /* a unit Confusion turned to this side for the turn goes back when it is done */
                /* BUG: the human wins at once when the enemy's last unit in play, turned by Confusion to the
                   human's side for the turn, has used up its moves. It gets its owner back, but its confusion
                   stays CONFUSED_CHANGES_SIDE, so Check_Combat_End counts it for the human and finds the
                   enemy with no units; Settle_Combat_Results then slays it. */
                if ((battle_units[active_battle_unit].combat_spells & COMBAT_SPELL_CONFUSION)
                    && battle_units[active_battle_unit].confusion == CONFUSED_CHANGES_SIDE) {
                    if (battle_units[active_battle_unit].owner == combat_attacker) {
                        battle_units[active_battle_unit].owner = combat_defender;
                    } else {
                        battle_units[active_battle_unit].owner = combat_attacker;
                    }
                }
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                input = -1;
                redraw = 1;
                unused_combat_screen_changed = 1;
                winner = Check_Combat_End();
                if (winner != PLAYER_NONE) {
                    done = -1;
                    input = 0;
                }
            }
            if (battle_units[active_battle_unit].confusion == CONFUSED_MOVES_AT_RANDOM
                && battle_units[active_battle_unit].moves > 0) {
                Move_Confused_Unit_Randomly(active_battle_unit);
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                input = -1;
                redraw = 1;
                unused_combat_screen_changed = 1;
                winner = Check_Combat_End();
                if (winner != PLAYER_NONE) {
                    done = -1;
                    input = 0;
                }
            }
            /* a click on a side's combat enchantment icons, when it has more than 4, shows the next 4. */
            /* BUG: on a later page of a side's combat enchantment icons that shows fewer than 4, a
               click on another control (the other side's icons, the panel, the map) can turn that
               page too. The loops test i against num_attacker_enchantment_icons (or defender), not
               i + first_attacker_enchantment_icon, so they also compare input with
               the attacker_enchantment_controls entries Add_Combat_Enchantment_Controls
               did not set this pass, left from an earlier one, which may now be other controls'. */
            /* BUG: a side with more than 12 combat enchantments (of the 15 there are) never shows
               those past the 12th. first_attacker_enchantment_icon goes 0, 4, 8 and back
               to 0 whatever the count. */
            for (i = 0; i < num_attacker_enchantment_icons && i < 4 && num_attacker_enchantment_icons > 4; i++) {
                if (attacker_enchantment_controls[i] == input) {
                    Play_Click_Sound();
                    first_attacker_enchantment_icon += 4;
                    if (first_attacker_enchantment_icon > 8) first_attacker_enchantment_icon = 0;
                    unused_combat_screen_changed = 1;
                    break;
                }
            }
            for (i = 0; i < num_defender_enchantment_icons && i < 4 && num_defender_enchantment_icons > 4; i++) {
                if (defender_enchantment_controls[i] == input) {
                    Play_Click_Sound();
                    first_defender_enchantment_icon += 4;
                    if (first_defender_enchantment_icon > 8) first_defender_enchantment_icon = 0;
                    unused_combat_screen_changed = 1;
                    break;
                }
            }
            if (input == flee_control) {
                units_immobilized = 0;
                Play_Click_Sound();
                Set_Mouse_Regions(1, standard_mouse_regions);
                if (Show_Confirm_Box("Do you wish to flee?") == 1) {
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].owner == human_side) {
                            battle_units[i].action = ACTION_FLEE;
                            if (battle_units[i].status == BATTLE_ACTIVE
                                || battle_units[i].status == BATTLE_SITTING_OUT) {
                                battle_units[i].status = BATTLE_FLED;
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
            if (input == map_grid) {
                units_immobilized = 0;
                mouse_tile_x = Screen_To_Combat_Square_X(mouse_x + 4, mouse_y + 4);
                mouse_tile_y = Screen_To_Combat_Square_Y(mouse_x + 4, mouse_y + 4);
                Battle_Unit_Move_Or_Attack(active_battle_unit, mouse_tile_x, mouse_tile_y);
                for (i = 0; i < num_battle_units; i++) Set_Invisibility_Effect(i);
                Fill_Combat_Grid();
                unused_combat_screen_changed = 1;
                winner = Check_Combat_End();
                if (winner != PLAYER_NONE) {
                    done = -1;
                    input = 0;
                }
            }
            if (input == -map_grid) {   /* a right click: the unit on the square */
                square_x = Screen_To_Combat_Square_X(mouse_x + 4, mouse_y + 4);
                square_y = Screen_To_Combat_Square_Y(mouse_x + 4, mouse_y + 4);
                clicked_unit = combat_grid[square_y][square_x];
                /* LATENT BUG: while the attacker's active unit has Wall Crusher, right-clicking a square of
                   standing City Walls with no unit on it would open the unit view on a stray unit or
                   make that "unit" the active one, were battle unit NOT_A_UNIT's status BATTLE_ACTIVE.
                   Fill_Combat_Grid puts NOT_A_UNIT in combat_grid on those squares, which passes
                   clicked_unit >= 0, so battle unit NOT_A_UNIT is read, far past the 36 there are; but its
                   status is a byte of the Wrack icon's picture that Allocate_Combat_Tables_And_Icons
                   loads there, 11, which nothing in a battle makes BATTLE_ACTIVE, so the click does nothing. */
                if (clicked_unit >= 0 && battle_units[clicked_unit].status == BATTLE_ACTIVE) {
                    if (battle_units[clicked_unit].owner == human_player) {
                        if (active_battle_unit == clicked_unit) {
                            /* the unit view shows its full movement and its combat enchantments too */
                            Play_Click_Sound();
                            Clear_Help_Regions();
                            Set_Mouse_Regions(1, standard_mouse_regions);
                            saved_moves = battle_units[clicked_unit].moves;
                            battle_units[clicked_unit].moves = Calculate_Battle_Unit_Movement(clicked_unit);
                            saved_enchantments = unit_list[battle_units[clicked_unit].unit_idx].enchantments;
                            unit_list[battle_units[clicked_unit].unit_idx].enchantments =
                                battle_units[clicked_unit].combat_enchantments
                                | unit_list[battle_units[clicked_unit].unit_idx].enchantments;
                            Far_Copy(battle_unit, &battle_units[clicked_unit], sizeof(struct Battle_Unit));
                            Run_Combat_Unit_View(61, 6, 89, 174, 117, 194, UNIT_VIEW_COMBAT,
                                battle_units[clicked_unit].unit_idx);
                            battle_units[clicked_unit].moves = saved_moves;
                            unit_list[battle_units[clicked_unit].unit_idx].enchantments = saved_enchantments;
                            Allocate_Combat_Near_Buffers();
                            Fill_Combat_Grid();
                            Set_Redraw_Routine(Draw_Combat_Screen, 1);
                            List_Combat_Enchantment_Icons();
                            Draw_Combat_Background();
                            Clear_Help_Regions();
                            Set_Combat_Help();
                            unused_combat_screen_changed = 1;
                        } else {
                            Set_Active_Battle_Unit(clicked_unit);
                            Fill_Combat_Grid();
                            unused_combat_screen_changed = 1;
                        }
                    } else {
                        Play_Click_Sound();
                        Clear_Help_Regions();
                        Set_Mouse_Regions(1, standard_mouse_regions);
                        saved_moves = battle_units[clicked_unit].moves;
                        battle_units[clicked_unit].moves = Calculate_Battle_Unit_Movement(clicked_unit);
                        saved_enchantments = unit_list[battle_units[clicked_unit].unit_idx].enchantments;
                        unit_list[battle_units[clicked_unit].unit_idx].enchantments =
                            battle_units[clicked_unit].combat_enchantments
                            | unit_list[battle_units[clicked_unit].unit_idx].enchantments;
                        Far_Copy(battle_unit, &battle_units[clicked_unit], sizeof(struct Battle_Unit));
                        Run_Combat_Unit_View(61, 6, 89, 174, 117, 194, UNIT_VIEW_COMBAT,
                            battle_units[clicked_unit].unit_idx);
                        battle_units[clicked_unit].moves = saved_moves;
                        unit_list[battle_units[clicked_unit].unit_idx].enchantments = saved_enchantments;
                        Allocate_Combat_Near_Buffers();
                        Fill_Combat_Grid();
                        Set_Redraw_Routine(Draw_Combat_Screen, 1);
                        List_Combat_Enchantment_Icons();
                        Draw_Combat_Background();
                        Clear_Help_Regions();
                        Set_Combat_Help();
                        unused_combat_screen_changed = 1;
                    }
                }
            }
            /* the Spell button: the active unit's own spells while it has moves and any to cast, else the wizard's,
               once a turn */
            if (input == spell_control) {
                Play_Click_Sound();
                redraw = 1;
                Clear_Help_Regions();
                if (battle_units[active_battle_unit].moves > 0 && (battle_units[active_battle_unit].mana >= 3
                        || Battle_Unit_Can_Cast_Spells(active_battle_unit) == 1
                        || battle_units[active_battle_unit].charges > 0)) {
                    Cast_Spell_As_Wizard_Or_Unit(active_battle_unit);
                } else if (wizard_can_cast == 1) {
                    cast_result = Cast_Combat_Spell(human_player + CASTER_WIZARD, combat_x,
                        combat_y, combat_plane);
                    switch (cast_result) {
                    case CAST_IMPOSSIBLE:
                        Show_Combat_Cast_Warning(CAST_WARNING_NO_SPELL);
                        break;
                    case CAST_NOTHING:
                        break;
                    case CAST_DONE:
                        wizard_can_cast = 0;
                        units_immobilized = 0;
                        break;
                    }
                } else {
                    Show_Combat_Cast_Warning(CAST_WARNING_ONCE_PER_TURN);
                }
                redraw = 1;
                Set_Redraw_Routine(Draw_Combat_Screen, 1);
                Fill_Combat_Grid();
                List_Combat_Enchantment_Icons();
                Draw_Combat_Background();
                Clear_Help_Regions();
                Set_Combat_Help();
                unused_combat_screen_changed = 1;
                winner = Check_Combat_End();
                if (winner != PLAYER_NONE) {
                    done = -1;
                    input = 0;
                }
            }
            /* Wait: the next unit moves first */
            if (input == wait_control) {
                units_immobilized = 0;
                Play_Click_Sound();
                battle_units[active_battle_unit].action = ACTION_WAIT;
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                unused_combat_screen_changed = 1;
            }
            /* Info: the list of enchantments in the battle */
            if (input == info_control) {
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
                unused_combat_screen_changed = 1;
            }
            /* Done: the unit's turn is over */
            if (input == done_control || input == space_hotkey) {
                units_immobilized = 0;
                Play_Click_Sound();
                battle_units[active_battle_unit].action = ACTION_DONE;
                battle_units[active_battle_unit].moves = 0;
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                if (no_unit_can_move == 1) redraw = 1;
                unused_combat_screen_changed = 1;
                winner = Check_Combat_End();
                if (winner != PLAYER_NONE) {
                    done = -1;
                    input = 0;
                }
            }
            /* a right click on the active unit's panel: its unit view, as for a right click on the unit */
            if (input == -unit_panel_area) {
                Play_Click_Sound();
                Clear_Help_Regions();
                saved_moves = battle_units[active_battle_unit].moves;
                battle_units[active_battle_unit].moves = Calculate_Battle_Unit_Movement(active_battle_unit);
                saved_enchantments = unit_list[battle_units[active_battle_unit].unit_idx].enchantments;
                unit_list[battle_units[active_battle_unit].unit_idx].enchantments =
                    battle_units[active_battle_unit].combat_enchantments
                    | unit_list[battle_units[active_battle_unit].unit_idx].enchantments;
                Far_Copy(battle_unit, &battle_units[active_battle_unit], sizeof(struct Battle_Unit));
                Run_Combat_Unit_View(61, 6, 89, 174, 117, 194, UNIT_VIEW_COMBAT,
                    battle_units[active_battle_unit].unit_idx);
                battle_units[active_battle_unit].moves = saved_moves;
                unit_list[battle_units[active_battle_unit].unit_idx].enchantments = saved_enchantments;
                Allocate_Combat_Near_Buffers();
                Fill_Combat_Grid();
                Set_Redraw_Routine(Draw_Combat_Screen, 1);
                Draw_Combat_Background();
                List_Combat_Enchantment_Icons();
                Clear_Help_Regions();
                Set_Combat_Help();
                unused_combat_screen_changed = 1;
            }
            if (battle_units[active_battle_unit].owner != human_side) {
                no_unit_can_move = 1;
                units_immobilized = 0;
            }
            /* no unit of the player's can move any more: the turn ends */
            if (done == 0 && no_unit_can_move == 1 && units_immobilized == 0) {
                no_unit_can_move = 0;
                End_Combat_Turn();
                Activate_Next_Battle_Unit(human_player);
                Fill_Combat_Grid();
                input = -1;
                redraw = 1;
                unused_combat_screen_changed = 1;
                winner = Check_Combat_End();
                if (winner != PLAYER_NONE) {
                    done = -1;
                    input = 0;
                }
            }
            /* BUG: when the player's orders begin, the move cursor may come a pass late: for the first
               pass, under a tick, the combat screen drawn just before the loop shows without it.
               redraw is not set before the loop, so on the first pass, if nothing
               above set it, a stale nonzero value skips Draw_Combat_Screen and
               Set_Combat_Move_Cursor. */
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
    Set_Mouse_Regions(1, standard_mouse_regions);
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_3();
    if (opponent_fled == 1) {
        outcome = COMBAT_REPORT_ENEMY_FLED;
    } else if (winner == human_player) {
        outcome = COMBAT_REPORT_WON;
    } else if (fled == 1) {
        outcome = COMBAT_REPORT_FLED;
    } else if (combat_turn > 50) {
        outcome = COMBAT_REPORT_OUT_OF_TURNS;
    } else {
        outcome = COMBAT_REPORT_LOST;
    }
    Restore_Back_Page_From_Page_3();
    Save_Back_Page_To_Page_2();
    Fade_Music_And_Stop_Sound();
    Load_World_Data_Space();
    Load_Pictures_For_Overland();
    Mark_Time();
    Wait_Ticks_After_Mark(1);
    Play_Background_Music();
    Settle_Combat_Results(winner, num_items, items, outcome);
    if (winner == combat_attacker) {
        return 1;
    } else {
        return 0;
    }
}
