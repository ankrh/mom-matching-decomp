/* * FUN_07215 does nothing.
   FUN_M064BA: clears the screen and redraws a menu: background g_M52E8 (all its frames) and g_M52F4, then up to five buttons at (0x7B, 0x8D + 12 * n), each reset to frame 0 when FUN_1BDB9's hit is its control, else frame 1; then steps g_M206C modulo 20. */
#include "MOM.H"
void far FUN_M05A09(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_07215(void)
{
}

void far FUN_M05E3F(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_M05F2A(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M05FEA(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M064BA(void)
{
    register int x = 0x7B;
    register int y = 0x8D;
    int hit;
    int row;
    int i;
    int n;

    hit = FUN_1BDB9();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    n = FUN_13DA9(g_M52E8);
    FUN_13D2C(g_M52E8, 0);
    for (i = 0; i <= n; i++)
        FUN_13913(0, 0, g_M52E8);
    FUN_13913(0, 0x29, g_M52F4);
    if (g_M64AE == 0)
        FUN_M499B0();
    row = 0;
    if (g_M52E4 != 0) {
        if (hit == g_M52B6)
            FUN_13D92(g_M52C2);
        else
            FUN_13D2C(g_M52C2, 1);
        FUN_13913(x, y + 12, g_M52C2);
    } else {
        row = 1;
    }
    if (g_M52F2 != 0) {
        if (hit == g_M52EE)
            FUN_13D92(g_M52F0);
        else
            FUN_13D2C(g_M52F0, 1);
        FUN_13913(x, y + row * 12, g_M52F0);
    }
    if (hit == g_M52EA)
        FUN_13D92(g_M52EC);
    else
        FUN_13D2C(g_M52EC, 1);
    FUN_13913(x, y + 24, g_M52EC);
    if (hit == g_M52BC)
        FUN_13D92(g_M52BE);
    else
        FUN_13D2C(g_M52BE, 1);
    FUN_13913(x, y + 36, g_M52BE);
    if (hit == g_M52C0)
        FUN_13D92(g_M52BA);
    else
        FUN_13D2C(g_M52BA, 1);
    FUN_13913(x, y + 48, g_M52BA);
    g_M206C = (g_M206C + 1) % 20;
}

void far FUN_M06694(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_395EF(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M066EE(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

