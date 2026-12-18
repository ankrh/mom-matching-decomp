/*
 * FUN_BC4A0: calls FUN_95BA0 for each index from 0 up to g_BD94.
 */
#include "MOM.H"

void far FUN_BC4A0(void)
{
    int i;

    for (i = 0; i < g_BD94; i++) {
        FUN_95BA0(i);
    }
}
