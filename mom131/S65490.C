/*
 * FUN_65BFA: returns 0 when g_4C44 is 3, else the smallest of g_9FF8, g_A010 and g_A004 for entry g_C3FE.
 */
#include "MOM.H"

int far FUN_65BFA(void)
{
    int m;

    if (g_4C44 == 3) {
        m = -1000;
        return 0;
    }
    m = g_9FF8[g_C3FE];
    if (g_A010[g_C3FE] < m) m = g_A010[g_C3FE];
    if (g_A004[g_C3FE] < m) m = g_A004[g_C3FE];
    return m;
}
