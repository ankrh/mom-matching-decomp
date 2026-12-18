/*
   FUN_7B750: counts the units still in play on the g_C586 and g_C584 sides and returns the side that won, or the side that retreats (it sets the field at 0x54 of each of that side's units and marks them retreating), or -1 if the battle goes on.
   FUN_7B8A0: takes the byte at 0x4B0 of the player's g_9EF8 record (the player number counts from 1) and passes its five g_00AA bytes, one at a time, to FUN_173E7 for entries 0xD6-0xDA of g_998C.
   FUN_7B8ED: if the side it is given is g_C58A, passes 0xC6 to FUN_173E7 for entry 1 of g_998C.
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

void far FUN_7B8A0(int player)
{
    int k;
    int i;

    k = g_9EF8[player - 1].f_4B0;
    for (i = 0; i < 5; i++) {
        FUN_173E7(g_998C, i + 0xD6, g_00AA[k][i]);
    }
}

void far FUN_7B8ED(int side)
{
    if (g_C58A == side) {
        FUN_173E7(g_998C, 1, 0xC6);
    }
}
