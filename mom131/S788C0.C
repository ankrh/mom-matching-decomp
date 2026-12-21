/* FUN_788C0: sets display and battle coordinates, then updates g_BD8C and its associated values.
 */
#include "MOM.H"
void far FUN_788C0(void)
{
    group_grid_left = 0xF7;
    group_grid_top = 0x4F;
    g_C480 = -1;
    g_C47E = -1;
    FUN_6DA79();
    FUN_485E0(g_BD8C);
    FUN_46F75(g_BD8C, &g_BD8A, &g_BD88, &map_plane);
    FUN_6DA79();
}

