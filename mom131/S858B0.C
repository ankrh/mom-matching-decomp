/*
   FUN_858B0: picks the mouse cursor for the combat grid square under the pointer (by unit, action mode and target validity) and sets it full-screen.
 */
#include "MOM.H"

void far FUN_858B0(void)
{
    int x;
    int i;
    int unit;
    int mx;
    int my;
    int y;
    int margin;

    *g_C522 = 1;
    g_C58A = -1;
    margin = 4;
    mx = FUN_187EA() + margin;
    my = FUN_187F5() + margin;
    g_9282 = 0;
    if (margin + 0xA8 > my) {
        x = FUN_DB9DC(mx, my);
        y = FUN_DBA05(mx, my);
        switch (g_C524[y][x]) {
        case -2:
            if (g_C8A6 < 10)
                *g_C522 = 2;
            else
                *g_C522 = 3;
            break;
        case -1:
            if (g_C8A6 < 10)
                *g_C522 = 2;
            else
                *g_C522 = 3;
            break;
        default:
            g_9282 = 1;
            g_9280 = x;
            g_927E = y;
            g_7080 = (g_7080 + 1) % 3;
            unit = g_C524[y][x];
            g_C58A = unit;
            if (g_922A[unit].f_35 != 0) {
                if (g_C8A6 == 10 || g_C8A6 == 2 || g_C8A6 == 30
                    || (g_C8A6 == 11 && g_922A[unit].f_0B < 15))
                    *g_C522 = 2;
                else
                    *g_C522 = 3;
            } else {
                if (g_C8A6 == 20 || g_C8A6 == 2 || g_C8A6 == 30
                    || (g_C8A6 == 21 && g_922A[unit].f_0B < 15)
                    || (g_C8A6 == 23 && g_9EC2[g_922A[unit].f_30].f_06 > -1))
                    *g_C522 = 2;
                else
                    *g_C522 = 3;
            }
            break;
        }
    }
    if (g_C8A6 == 4 && x < 11)
        *g_C522 = 3;
    if (g_C8A6 == 5 && x > 10)
        *g_C522 = 3;
    if (g_C8A6 == 3) {
        *g_C522 = 3;
        if (FUN_9F046(x, y) != 0)
            *g_C522 = 2;
    }
    if (g_C8A6 == 30) {
        for (i = 0; i < g_D152; i++) {
            if (g_D14E[i].f_00 == x && g_D14E[i].f_02 == y)
                *g_C522 = 2;
        }
    }
    if (*g_C522 == 2)
        *g_C522 = g_C8FC + 9;
    g_C8FC = (g_C8FC + 1) % 5;
    g_C522[1] = 2;
    g_C522[2] = 0;
    g_C522[3] = 0;
    g_C522[4] = 319;
    g_C522[5] = 199;
    FUN_181FC(1, (int)g_C522);
}
