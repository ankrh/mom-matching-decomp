/*
 * FUN_443D1: sets g_C06A..g_C070 from FUN_1DB79 calls while g_999C > 0 (g_C070's
 *   by g_C04E), else sets them to -1000 and, if g_9444 is 0, sets g_C06C again from FUN_1DB79.
 */
#include "MOM.H"

void far FUN_443D1(void)
{
    if (g_999C > 0) {
        g_C06A = FUN_1DB79(0xF6, 0xB0, g_2E17, g_9964, g_2F75, -1);
        g_C06E = FUN_1DB79(0x118, 0xB0, g_2E17, g_9968, g_2E17, -1);
        g_C06C = FUN_1DB79(0xF6, 0xBA, g_2E17, g_9966, g_2F77, -1);
        g_C070 = -1000;
        if (g_C04E != -1) {
            switch (g_C04E) {
            case 2:
                g_C070 = FUN_1DB79(0x118, 0xBA, g_2E17, g_995E, g_2E17, -1);
                break;
            case 9:
                g_C070 = FUN_1DB79(0x118, 0xBA, g_2E17, g_995C, g_2E17, -1);
                break;
            default:
                g_C070 = FUN_1DB79(0x118, 0xBA, g_2E17, g_9962, g_2F79, -1);
                break;
            }
        }
    }
    if (g_999C < 1) {
        g_C06A = -1000;
        g_C06E = -1000;
        g_C06C = -1000;
        g_C070 = -1000;
        if (g_9444 == 0) {
            g_C06C = FUN_1DB79(0xF6, 0xBA, g_2E17, g_9966, g_2F77, -1);
        }
    }
}
