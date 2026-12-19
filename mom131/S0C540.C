/*
 * FUN_0C54E: passes its four arguments on to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 1).
 */
#include "MOM.H"

void far FUN_0C54E(int a, int b, int c, int d)
{
    /* the call pushes four words, MOM.H declares three */
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 1);
}
