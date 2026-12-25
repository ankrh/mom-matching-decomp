/*
 * Setting up the overland game once a saved game is loaded: the per-game values it does not save,
 * the map view on the human wizard's fortress and the first unit to move.
 */
#include "GLOBALS.H"
/* Sets up the overland game after a saved game is loaded: recomputes what the save does not keep,
   marks every city's building 0 (the "no building" entry) as replaced, puts any unit on plane 2
   back on Arcanus and sets each unit's in-tower flag anew, centers the map on the human wizard's
   fortress and moves on to the human player's first unit to move.
   Changed in CP 1.60 (W610DIPL): loading a game rolls a Chaotic wizard's personality modifier
   again, to 1-50. */
void far Init_Loaded_Game(void)
{
    int i;

    Recompute_Loaded_Game_Values();
    for (i = 0; i < city_count; i++)
        city_list[i].buildings[BUILDING_NONE] = REPLACED;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == PLANE_BOTH) unit_list[i].plane = PLANE_ARCANUS;
        if (Unsealed_Tower_At_Square(unit_list[i].x, unit_list[i].y, unit_list[i].plane) == 1)
            unit_list[i].in_tower = 1;
        else unit_list[i].in_tower = 0;
    }
    skill_locked = 0; mana_locked = 0; research_locked = 0;
    wizard_records[PLAYER_HUMAN].skill = Calculate_Wizard_Skill(PLAYER_HUMAN);
    unused_map_view_pixel_x = 0; unused_map_view_pixel_y = 0; map_view_target_x = 0; map_view_target_y = 0;
    map_view_x = 0; map_view_y = 0;
    Empty_Player_Group_Hook(human_player);
    cur_unit = 0;
    map_focus_x = wizard_fortresses->x; map_focus_y = wizard_fortresses->y;
    group_grid_left = 247; group_grid_top = 79;
    map_plane = wizard_fortresses->plane;
    Update_Wizard_Contacts(); Reset_Screen_Space();
    Center_Map_View(&map_view_x, &map_view_y, wizard_fortresses->x, wizard_fortresses->y, map_plane);
    Set_Unit_Draw_Priorities(); Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Load_Pictures_For_Overland();
    Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
    Empty_Loaded_Game_Hook(); Update_All_City_Economies();
    if (!Is_Debug_Disabled()) Set_Random_Seed(10039L);
}

/* Recomputes the loaded game's unsaved values: the random seed, every city's economy, the wizards'
   power and researchable spells; turns the spell books back to their first page.
   Changed in CP 1.60 (W739FIX): a loaded game's random numbers are no longer seeded from the
   timer. */
void far Recompute_Loaded_Game_Values(void)
{
    long debug_seed;
    int city, player;

    Seed_Random_From_Timer();
    debug_seed = 1000L;
    if (!Is_Debug_Disabled())
        Set_Random_Seed(debug_seed);
    all_units_moved = 0;
    group_newly_selected = 1;
    Start_Group_Blink();
    map_plane = PLANE_ARCANUS;
    for (city = 0; city < city_count; city++)
        Update_City_Economy(city);
    Compute_Wizards_Power();
    casting_spell_book_page = 0;
    combat_spell_book_page = 0;
    research_spell_book_page = 0;
    for (player = 0; player < num_players; player++)
        Update_Research_Spells(player);
}
