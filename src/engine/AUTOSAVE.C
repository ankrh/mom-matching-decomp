/*
 * The autosave: writing the game to SAVE9.GAM, the game Continue resumes, every fourth turn.
 */
#include "GLOBALS.H"
int unused_6E9C = 0;
int unused_CA74;

/* Every fourth turn, autosaves the game to SAVE9.GAM, the game Continue resumes, under the wait
   cursor, and clears unused_CA74. Returns 0 on the other turns; after a save it returns nothing.
   Changed in CP 1.60 (W032FIX): in WIZARDS.EXE it saves every turn, not every fourth.
   Changed in CP 1.60 (W508FEAT): in WIZARDS.EXE the game is autosaved every turn, not every
   fourth, and with CP's numbered-autosave setting on also to a save numbered by the turn. */
int far Autosave_Every_Fourth_Turn(void)
{
    struct Mouse_Region wait_region;

    if (game_turn % 4 != 0)
        return 0;
    wait_region.cursor = CURSOR_WAIT;
    wait_region.hotspot = 0;
    wait_region.x1 = 0;
    wait_region.y1 = 0;
    wait_region.x2 = SCREEN_WIDTH - 1;
    wait_region.y2 = SCREEN_HEIGHT - 1;
    Set_Mouse_Regions(1, &wait_region);
    Save_Game(AUTOSAVE_SLOT);
    Set_Mouse_Regions(1, standard_mouse_regions);
    unused_CA74 = 0;
    /* no return value here: the original falls off the end */
}
