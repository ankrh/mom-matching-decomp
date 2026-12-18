/*
   FUN_9D535: scans the unit table for a player's flagged units and returns the f_05 value of
   the best one's type (10 by default, or if a linked g_9136 record has bit 0 of f_2E set).
 */
#include "MOM.H"

int far FUN_9D535(int player)
{
    int i;
    int j;
    int result;
    int best;
    int value;
    int unit;

    best = -1;
    result = 10;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 == player &&
            ((g_922A[i].f_1E & 8) || (g_922A[i].f_1C & 0x80))) {
            value = g_922A[i].f_0A + 100;
            if (value > best && g_9EC2[g_922A[i].f_30].f_05 > 0x22) {
                best = value;
                result = g_9EC2[g_922A[i].f_30].f_05;
            }
        } else if (best < 10 && player < 6 && g_9EC2[g_922A[i].f_30].f_06 > -1) {
            for (j = 0; j < 3; j++) {
                unit = (&g_9EF8[player].f_58[g_9EC2[g_922A[i].f_30].f_06].f_00)[j];
                if (unit > -1 && (g_9136[unit].f_2E & 1)) {
                    best = 10;
                    result = 10;
                }
            }
        }
    }
    return result;
}
