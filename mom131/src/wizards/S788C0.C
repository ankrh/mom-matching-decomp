#include "MOM.H"
/* Readies the overland view for play after a game is loaded: places the main screen's group grid,
   clears the combat square, works out the human player's sight and moves on to their next unit. */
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

