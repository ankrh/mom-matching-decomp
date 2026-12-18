/*
 * FUN_D24E0: sets g_6FFE and g_7000 to -1.
 * FUN_D24F1: saves g_6FFE, g_7000 and g_7002 into g_CB58, g_CB56 and g_CB5A, then sets g_6FFE to -1.
 * FUN_D250E: restores g_6FFE, g_7000 and g_7002 from g_CB58, g_CB56 and g_CB5A.
 * FUN_D2837: toggles g_6FFC; every second call advances the counters g_6FF4 (mod 4), g_6FF8 (mod 30000) and g_6FF6 (mod 6).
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
