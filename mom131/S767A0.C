/*
   FUN_77093: draws six pictures at fixed screen spots, picked by g_C432, the state of unit g_C582
              and g_C7C6, and calls FUN_13D2C(picture, 0) on some of them first.
 */
#include "MOM.H"

void far FUN_77093(void)
{
    if (g_C432 == 1) {
        FUN_13D2C(g_C57A, 0);
        FUN_13913(0xAA, 0xB2, g_C57A);
        FUN_13913(0x90, 0xA8, g_C42E);
        FUN_13913(0xAA, 0xA8, g_C42C);
        FUN_13913(0xAA, 0xBC, g_C42A);
        FUN_13913(0x90, 0xB2, g_C424);
        FUN_13913(0x90, 0xBC, g_C426);
    } else {
        if ((g_922A[g_C582].f_07 > 0
             && (g_922A[g_C582].f_40 >= 3 || FUN_7458C(g_C582) == 1
                 || g_922A[g_C582].f_41 > 0))
            || g_C438 == 1) {
            FUN_13D2C(g_C580, 0);
            FUN_13913(0x90, 0xA8, g_C580);
        } else {
            FUN_13913(0x90, 0xA8, g_C42E);
        }
        FUN_13D2C(g_C57E, 0);
        FUN_13913(0xAA, 0xA8, g_C57E);
        FUN_13D2C(g_C57C, 0);
        FUN_13913(0xAA, 0xBC, g_C57C);
        if (g_C7C6 > 0) {
            FUN_13D2C(g_C576, 0);
            FUN_13913(0x90, 0xB2, g_C576);
        } else {
            FUN_13913(0x90, 0xB2, g_C424);
        }
        FUN_13D2C(g_C57A, 0);
        FUN_13913(0xAA, 0xB2, g_C57A);
        FUN_13D2C(g_C578, 0);
        FUN_13913(0x90, 0xBC, g_C578);
    }
}
