/*
 * FUN_BC4A0: calls FUN_95BA0 for each index from 0 up to g_BD94.
 * FUN_BC4B9: clears ten byte globals (the counts g_9B42, g_9B94, g_9BE6 and seven others).
 */
#include "MOM.H"

void far FUN_BC4A0(void)
{
    int i;

    for (i = 0; i < g_BD94; i++) {
        FUN_95BA0(i);
    }
}

void far FUN_BC4B9(void)
{
    g_9B94 = 0;
    g_9BE6 = 0;
    g_9C62 = 0;
    g_9C77 = 0;
    g_9C8C = 0;
    g_9C38 = 0;
    g_9C4D = 0;
    g_9B42 = 0;
    g_99C2 = 0;
    g_9ADB = 0;
}
