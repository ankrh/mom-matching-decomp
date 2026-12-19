/* FUN_19FF0: when g_8294 is set, calls FUN_18F24 and FUN_18F49 and sets g_8290 to 1.
   * FUN_1A00C: if g_8294 is set, calls FUN_18F42 and FUN_18F49 and sets g_8290 to -1.
   * FUN_1A028: clears g_8290, then calls FUN_18F50. */
#include "MOM.H"

void far FUN_19FF0(void)
{
    if (g_8294 != 0) {
        FUN_18F24();
        FUN_18F49();
        g_8290 = 1;
    }
}
void far FUN_1A00C(void)
{
    if (g_8294 != 0) {
        FUN_18F42();
        FUN_18F49();
        g_8290 = -1;
    }
}
void far FUN_1A028(void)
{
    g_8290 = 0;
    FUN_18F50();
}
