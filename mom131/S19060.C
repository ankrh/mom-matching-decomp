/*
   FUN_19FF0: when g_8294 is set, calls FUN_18F24 and FUN_18F49 and sets g_8290 to 1.
 */
#include "MOM.H"

void far FUN_19FF0(void)
{
    if (g_8294 != 0) {
        FUN_18F24();
        FUN_18F49();
        g_8290 = 1;
    }
}
