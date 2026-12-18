/*
 * FUN_C4655: counts, for each of the g_BD9C players, the squares of both planes' 60x40 g_9CB4
 *   map whose low three bits name that player (as player + 1), and stores each count in g_9EF8.
 * FUN_C5019: wraps x around the 60-wide map, returns 0 off its top or bottom, and otherwise
 *   classifies the plane's g_9CDC terrain value (mod 762) into a terrain class from 0 to 6.
 */
#include "MOM.H"

/* Word alignment: the target pads FUN_C5019's switch jump table to an even offset. */
#pragma option -a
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

int far FUN_C5019(int x, int y, int plane)
{
    int terrain;

    if (x >= 60) {
        x -= 60;
    }
    if (x < 0) {
        x += 60;
    }
    if (y < 0) {
        return 0;
    }
    if (y >= 40) {
        return 0;
    }
    terrain = g_9CDC[plane][y][x] % 762;
    if (terrain >= 0x25A) return 6;
    if (terrain == 1) return 2;
    if (terrain >= 0x1D9) return 1;
    if (terrain >= 0x1D4) return 2;
    if (terrain >= 0x1C4) return 1;
    if (terrain >= 0x124) return 3;
    if (terrain >= 0x113) return 4;
    if (terrain >= 0x103) return 5;
    if (terrain >= 0xE9) return 2;
    if (terrain >= 0xC5) return 1;
    if (terrain >= 0xB9) return 2;
    if (terrain < 0xA2) return 1;
    switch (terrain) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4:
        return 2;
    case 0xA3: case 0xB7: case 0xB8:
        return 2;
    case 0xA4:
        return 5;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0:
        return 3;
    case 0xA6: case 0xB1: case 0xB2:
        return 2;
    case 0xA7: case 0xB5: case 0xB6:
        return 6;
    case 0xA8:
        return 0;
    case 0xA9:
        return 0;
    case 0xAA:
        return 0;
    case 0xB3:
        return 0;
    case 0xAB:
        return 4;
    }
    return 0;
}

