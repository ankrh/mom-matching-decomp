/* Unused_Frame_Hook_1 is an empty stub; nothing calls it.
   Unused_Frame_Hook_2 is an empty stub; nothing calls it.
   Unused_Frame_Hook_3 is an empty stub; nothing calls it.
   Empty_Main_Screen_Frame_Hook is an empty stub, called each time the overland map's input loop draws a frame.
   Empty_City_Screen_Frame_Hook is an empty stub, called each time the city screen's input loop draws a frame.
   Unused_Frame_Hook_4 is an empty stub; nothing calls it.
 */
#include "MOM.H"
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

/* Empty stub: the overland map's input loop (Run_Main_Screen) calls it each frame it draws, before the page flip. */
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

