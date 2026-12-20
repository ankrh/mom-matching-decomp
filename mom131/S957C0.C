/*
 * FUN_95A5C updates all records, raising f_15 to the calculated value when needed.
 * FUN_95AB6 updates matching records, raising f_15 to the calculated value when needed.
 */
#include "MOM.H"
void far FUN_957C0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_95A5C(void)
{
    int value;
    int i;
    for (i = 0; i < g_BD94; i++) {
        FUN_95BA0(i);
        value = FUN_C1A99(i);
        if (g_9CBC[i].f_15 < value)
            g_9CBC[i].f_15 = value;
        FUN_C22BC(i);
    }
}

void far FUN_95AB6(int player)
{
    int value;
    int i;
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == player) {
            FUN_95BA0(i);
            value = FUN_C1A99(i);
            if (g_9CBC[i].f_15 < value)
                g_9CBC[i].f_15 = value;
            FUN_C22BC(i);
        }
    }
}

