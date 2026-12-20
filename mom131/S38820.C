/*
 * FUN_389F2 initializes state and processes the entries counted by g_BD94 and g_BD9C.
 */
#include "MOM.H"
void far FUN_38820(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_389F2(void)
{
    long value;
    register int i, j;

    FUN_0FF7D();
    value = 1000L;
    if (!FUN_1130D())
        FUN_0FF48(value);
    g_9444 = 0;
    g_9446 = 1;
    FUN_4D9ED();
    g_BD86 = 0;
    for (i = 0; i < g_BD94; i++)
        FUN_95BA0(i);
    FUN_95E3B();
    g_944A = 0;
    g_944C = 0;
    g_9448 = 0;
    for (j = 0; j < g_BD9C; j++)
        FUN_A2C70(j);
}

