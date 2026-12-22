#include "MOM.H"
/* Sets display and battle coordinates, then updates human_player and its associated values. */
void far FUN_788C0(void)
{
    group_grid_left = 0xF7;
    group_grid_top = 0x4F;
    combat_x = -1;
    combat_y = -1;
    Update_Visible_Squares();
    FUN_485E0(human_player);
    Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
    Update_Visible_Squares();
}

