/*
 * FUN_D24E0: sets g_6FFE and g_7000 to -1.
 * FUN_D24F1: saves g_6FFE, g_7000 and g_7002 into g_CB58, g_CB56 and g_CB5A, then sets g_6FFE to -1.
 * FUN_D250E: restores g_6FFE, g_7000 and g_7002 from g_CB58, g_CB56 and g_CB5A.
 * FUN_D2837: toggles g_6FFC; every second call advances the counters g_6FF4 (mod 4), g_6FF8 (mod 30000) and g_6FF6 (mod 6).
 * FUN_D2877: for each map square of a w x h window on a plane (x wrapping at 60), draws the overlay picture g_CC02[g_9CB0 value] at 20 x 18 pixel steps, unless the value is 0 or 15 or g_CB5C is not 1 and the square's g_CC22 entry (by g_9CDC tile) lacks bit 0x80.
 */
#include "MOM.H"

void far FUN_D24E0(void)
{
    g_6FFE = -1;
    g_7000 = -1;
}

void far FUN_D24F1(void)
{
    g_CB58 = g_6FFE;
    g_CB56 = g_7000;
    g_CB5A = g_7002;
    g_6FFE = -1;
}

void far FUN_D250E(void)
{
    g_6FFE = g_CB58;
    g_7000 = g_CB56;
    g_7002 = g_CB5A;
}

void far FUN_D2837(void)
{
    g_6FFC = 1 - g_6FFC;
    if (g_6FFC == 0) {
        g_6FF4 = (g_6FF4 + 1) % 4;
        g_6FF8 = (g_6FF8 + 1) % 30000;
        g_6FF6 = (g_6FF6 + 1) % 6;
    }
}

void far FUN_D2877(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int t;
    int wx;
    int tile;
    int sy;
    int sx;
    int x;
    int y;

    sy = scr_y;
    for (y = y0; y < y0 + h; y++) {
        sx = scr_x;
        for (x = x0; x < x0 + w; x++) {
            if (x >= 60)
                wx = x - 60;
            else
                wx = x;
            tile = g_9CDC[plane][y][wx];
            if (g_CB5C == 1 || (g_CC22[tile][0] & 0x80)) {
                t = (unsigned char)g_9CB0[plane][y][wx];
                if (t != 0 && t != 15)
                    FUN_13913(sx, sy, g_CC02[t]);
            }
            sx += 20;
        }
        sy += 18;
    }
}
