/*
   FUN_7B750: counts the units still in play on the g_C586 and g_C584 sides and returns the side that won, or the side that retreats (it sets the field at 0x54 of each of that side's units and marks them retreating), or -1 if the battle goes on.
 */
#include "MOM.H"

int far FUN_7B750(void)
{
    int i;
    int n1;
    int n2;

    n1 = 0;
    n2 = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0) {
            if (g_922A[i].f_35 == g_C586) {
                if (g_922A[i].f_56 == 2) {
                    n2++;
                } else {
                    n1++;
                }
            } else if (g_922A[i].f_35 == g_C584) {
                if (g_922A[i].f_56 == 2) {
                    n1++;
                } else {
                    n2++;
                }
            }
        }
    }
    if (n1 == 0) {
        return g_C584;
    }
    if (n2 == 0) {
        return g_C586;
    }
    if (g_C51C > 50) {
        return g_C584;
    }
    if (g_C434 != 5 && g_C408 == 0 && g_C51C > 1 && FUN_9F7B8(g_C434) == 1) {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_35 == g_C434) {
                g_922A[i].f_54 = 150;
                if (g_922A[i].f_34 == 0) {
                    g_922A[i].f_34 = 2;
                }
            }
        }
        g_924A = 1;
        return g_C436;
    }
    return -1;
}
