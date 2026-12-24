/* Empty per-frame hooks: two that the overland main screen's and the city screen's input loops
   call each frame they draw, and four that nothing calls.
 */
#include "GLOBALS.H"
/* Empty stub; nothing calls it. */
void far Unused_Frame_Hook_1(void)
{
}

/* Empty stub; nothing calls it. */
void far Unused_Frame_Hook_2(void)
{
}

/* Empty stub; nothing calls it. */
void far Unused_Frame_Hook_3(void)
{
}

/* Empty stub: the overland main screen's input loop (Run_Main_Screen) calls it each frame it draws, before
   the page flip. */
void far Empty_Main_Screen_Frame_Hook(void)
{
}

/* Empty stub: the city screen's input loop (Run_City_Screen) calls it each frame it draws, before the page flip. */
void far Empty_City_Screen_Frame_Hook(void)
{
}

/* Empty stub; nothing calls it. */
void far Unused_Frame_Hook_4(void)
{
}

