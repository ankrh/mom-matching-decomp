/*
 * FUN_7E920: allocates g_922A, g_922E (cleared, 30 bytes), g_C8A2, g_C89E, g_C89A and g_C896 from g_998E.
 */
#include "MOM.H"

void far FUN_7E920(void)
{
    int i;

    g_922A = (struct s_922A far *)FUN_07F20(FUN_07D1E(g_998E, 0xF9));
    g_922E = (signed char far *)FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
    for (i = 0; i < 30; i++) {
        g_922E[i] = 0;
    }
    g_C8A2 = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 4));
    g_C89E = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
    g_C89A = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
    g_C896 = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
}
