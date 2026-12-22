/*
   FUN_BFB20: on every fourth tick of game_turn, sets a full-screen (0,0)-(319,199) region via
   Set_Mouse_Regions, calls FUN_37F90(8), restores state 0xEE, and clears g_CA74; otherwise returns 0.
 */
#include "MOM.H"
int g_M34C2 = 0;
int g_CA74;
int far FUN_BFB20(void)
{
    struct Mouse_Region r;

    if (game_turn % 4 != 0)
        return 0;
    r.cursor = 6;
    r.hotspot = 0;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = 319;
    r.y2 = 199;
    Set_Mouse_Regions(1, &r);
    FUN_37F90(8);
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    g_CA74 = 0;
}
