#include "GLOBALS.H"
int unused_M34C2 = 0;
int unused_CA74;
/* Every fourth turn, autosaves the game to SAVE9.GAM, the game Continue resumes, under the wait
   cursor, and clears unused_CA74. Returns 0 on the other turns; after a save it returns nothing. */
int far Autosave_Every_Fourth_Turn(void)
{
    struct Mouse_Region wait_region;

    if (game_turn % 4 != 0)
        return 0;
    wait_region.cursor = 6;
    wait_region.hotspot = 0;
    wait_region.x1 = 0;
    wait_region.y1 = 0;
    wait_region.x2 = 319;
    wait_region.y2 = 199;
    Set_Mouse_Regions(1, &wait_region);
    Save_Game(8);
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    unused_CA74 = 0;
    /* no return value here: the original falls off the end */
}
