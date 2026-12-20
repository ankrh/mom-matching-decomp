/*
   FUN_A09B0: calls FUN_127E3, then draws g_C9CE at (0x9C, 0x0D) when g_C9DC is negative and
   g_C9CC at (0x9C, 0xAC) when g_C9DC exceeds 0x7F - g_C9DA (FUN_13913).
 */
#include "MOM.H"
void far FUN_A09B0(void)
{
    FUN_127E3();
    if (g_C9DC < 0) FUN_13913(0x9C, 0x0D, g_C9CE);
    if (-g_C9DA + 0x7F < g_C9DC) FUN_13913(0x9C, 0xAC, g_C9CC);
}

void far FUN_A09F7(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A0A45(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A1129(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

