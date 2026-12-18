/*
 * FUN_D24E0: sets g_6FFE and g_7000 to -1.
 * FUN_D24F1: saves g_6FFE, g_7000 and g_7002 into g_CB58, g_CB56 and g_CB5A, then sets g_6FFE to -1.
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
