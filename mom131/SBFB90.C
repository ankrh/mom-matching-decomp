/*
   FUN_BFCC7: after FUN_0AD61, if tile (x, y) of plane p has g_9CB4 bit 0x8, sets its bit 0x10 and clears its five g_9CAC layers.
 */
#include "MOM.H"

void far FUN_BFCC7(int x, int y, int p)
{
    FUN_0AD61();
    if (g_9CB4[p][y][x] & 8) {
        g_9CB4[p][y][x] = g_9CB4[p][y][x] | 0x10;
        g_9CAC[p][0][y][x] = 0;
        g_9CAC[p][1][y][x] = 0;
        g_9CAC[p][2][y][x] = 0;
        g_9CAC[p][3][y][x] = 0;
        g_9CAC[p][4][y][x] = 0;
    }
}
