/* FUN_788C0: sets display and battle coordinates, then updates human_player and its associated values.
 */
#include "MOM.H"
void far FUN_788C0(void)
{
    group_grid_left = 0xF7;
    group_grid_top = 0x4F;
    combat_x = -1;
    combat_y = -1;
    FUN_6DA79();
    FUN_485E0(human_player);
    FUN_46F75(human_player, &map_view_x, &map_view_y, &map_plane);
    FUN_6DA79();
}

