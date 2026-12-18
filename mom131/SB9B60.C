/*
 * FUN_BB9DF: sums FUN_800CA and FUN_7FF43 over fields of the g_922A record of a unit, plus FUN_7FFC2 when FUN_9BB03 holds for it.
 */
#include "MOM.H"

int far FUN_BB9DF(int unit)
{
    int extra;
    int total;

    total = FUN_800CA(g_922A[unit].f_00, extra, g_922A[unit].f_0D,
                      g_922A[unit].f_1E | g_922A[unit].f_28,
                      g_922A[unit].f_02 >= 100
                          ? (extra = g_922A[unit].f_01, g_922A[unit].f_02)
                          : (extra = 0, -1));
    total += FUN_7FF43(g_922A[unit].f_10 * g_922A[unit].f_0D - g_922A[unit].f_39,
                       g_922A[unit].f_05);
    if (FUN_9BB03(unit)) {
        total += FUN_7FFC2(g_922A[unit].f_01, g_922A[unit].f_0D,
                           g_922A[unit].f_1E | g_922A[unit].f_2A);
    }
    return total;
}
