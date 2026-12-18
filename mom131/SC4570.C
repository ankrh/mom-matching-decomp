/*
 * FUN_C4655: counts, for each of the g_BD9C players, the squares of both planes' 60x40 g_9CB4
 *   map whose low three bits name that player (as player + 1), and stores each count in g_9EF8.
 */
#include "MOM.H"

void far FUN_C4655(void)
{
    int y;
    int owner;
    int counts[10];
    register int i;
    register int plane;
    register int x;

    for (i = 0; i < g_BD9C; i++) {
        counts[i] = 0;
    }
    for (plane = 0; plane < 2; plane++) {
        for (y = 0; y < 40; y++) {
            for (x = 0; x < 60; x++) {
                owner = (unsigned char)g_9CB4[plane][y][x] & 7;
                if (owner > 0) {
                    counts[owner - 1]++;
                }
            }
        }
    }
    for (i = 0; i < g_BD9C; i++) {
        g_9EF8[i - 1].f_4C2 = counts[i];
    }
}
