/* Unused_Game_Hook is an empty stub; nothing calls it.
   Empty_Loaded_Game_Hook is an empty stub, called near the end of Init_Loaded_Game's game set-up.
   Empty_Main_Screen_Idle_Hook is an empty stub, called on each pass of the overland map's input loop that does not redraw.
 */
#include "MOM.H"
/* Empty stub; nothing calls it. */
void far Unused_Game_Hook(void)
{
}

/* Empty stub: Init_Loaded_Game calls it near the end of setting up the game. */
void far Empty_Loaded_Game_Hook(void)
{
}

/* Empty stub: the overland map's input loop (Run_Main_Screen) calls it on each pass that does not redraw. */
void far Empty_Main_Screen_Idle_Hook(void)
{
}

