/*
 * Readying the overland view for play after a game is loaded.
 */
#include "GLOBALS.H"
/* Readies the overland view for play after a game is loaded: places the main screen's group grid,
   marks that no combat is under way (combat_x, combat_y -1), works out the human player's sight,
   moves on to their next unit with the map view on it, and works out their sight again, since
   units with a go to order may have moved on the way. */
void far Reset_Overland_View(void)
{
    group_grid_left = 247;
    group_grid_top = 79;
    combat_x = -1;
    combat_y = -1;
    Update_Visible_Squares();
    Empty_Player_Group_Hook(human_player);
    Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
    Update_Visible_Squares();
}

