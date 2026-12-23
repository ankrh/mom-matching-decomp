/* Empty hooks of the overland game: one left uncalled, one for setting up a loaded game and one for
   drawing the overland map's frames.
 */
#include "GLOBALS.H"
/* Does nothing; nothing calls it. */
void far Unused_Game_Hook(void)
{
}

/* Does nothing; Init_Loaded_Game calls it near the end of setting up a loaded game, after choosing
   the first unit to move. */
void far Empty_Loaded_Game_Hook(void)
{
}

/* Does nothing; the overland map's input loop (Run_Main_Screen) calls it each time it draws a frame,
   just after Empty_Main_Screen_Frame_Hook and before the page flip. */
void far Empty_Main_Screen_Draw_Hook(void)
{
}

