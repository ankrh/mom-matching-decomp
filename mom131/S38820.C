/*
 * FUN_38820 initializes state, updates entries, and prepares the current position.
 * FUN_389F2 initializes state and processes the entries counted by city_count and num_players.
 */
#include "MOM.H"
void far FUN_38820(void)
{
    register int i;
    FUN_389F2();
    for (i = 0; i < city_count; i++)
        city_list[i].buildings[0] = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == 2) unit_list[i].plane = 0;
        if (Unsealed_Tower_At_Square(unit_list[i].x, unit_list[i].y, unit_list[i].plane) == 1)
            unit_list[i].in_tower = 1;
        else unit_list[i].in_tower = 0;
    }
    skill_locked = 0; mana_locked = 0; research_locked = 0;
    wizard_records[0].skill = Calculate_Wizard_Skill(0);
    map_view_pixel_x = 0; map_view_pixel_y = 0; map_view_target_x = 0; map_view_target_y = 0;
    map_view_x = 0; map_view_y = 0;
    FUN_485E0(human_player);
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
    FUN_7DAD5(); Update_All_City_Economies();
    if (!Is_Debug_Disabled()) Set_Random_Seed(10039L);
}

void far FUN_389F2(void)
{
    long value;
    register int i, j;

    Seed_Random_From_Timer();
    value = 1000L;
    if (!Is_Debug_Disabled())
        Set_Random_Seed(value);
    all_units_moved = 0;
    group_newly_selected = 1;
    Start_Group_Blink();
    map_plane = 0;
    for (i = 0; i < city_count; i++)
        Update_City_Economy(i);
    Compute_Wizards_Power();
    casting_spell_book_page = 0;
    combat_spell_book_page = 0;
    research_spell_book_page = 0;
    for (j = 0; j < num_players; j++)
        Update_Research_Spells(j);
}

