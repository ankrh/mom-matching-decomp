/*
   FUN_7CA92: draws the Hall of Fame screen: title, then each ranked wizard's name, race, score and percentage.
 */
#include "MOM.H"
void far FUN_7C8F0(void)
{
    "HALOFAM";
    "\033";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_7CA92(void)
{
    int x;
    char space[2];
    int pct;
    char colors[16];
    int i;
    int y;

    FUN_06637(space, " ");
    colors[0] = 0xF6;
    colors[1] = 0x31;
    colors[2] = 0xB0;
    colors[3] = 0xA2;
    colors[4] = 0xB2;
    colors[5] = 0xB3;
    colors[6] = 0x33;
    colors[7] = 0xB4;
    colors[8] = 0xB8;
    colors[9] = 0xB9;
    colors[10] = 0xD5;
    colors[11] = 0xBA;
    colors[12] = 0xF6;
    colors[13] = 0xF6;
    colors[14] = 0xF6;
    colors[15] = 0xF6;
    FUN_1278A();
    FUN_0B2A7();
    FUN_1295D();
    FUN_0C6BD(2, colors);
    FUN_0C54E(5, 15, 0, 0);
    FUN_0C62F(250);
    FUN_06637(g_BFBC, "Hall");
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Of");
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Fame");
    FUN_0CA11(160, 7, g_BFBC);
    for (i = 0; i < 16; i++)
        colors[i] = 0xB3;
    colors[0] = 0xF6;
    FUN_0C6BD(2, colors);
    FUN_0C54E(2, 15, 0, 0);
    FUN_0C62F(250);
    x = 72;
    y = 42;
    for (i = 0; i < 10; i++) {
        if (g_BF48[i] > 0) {
            if (i == 0) {
                FUN_0C9DC(x, y, "Master");
            } else {
                FUN_05CD0(i + 1, g_BFBA, 10);
                FUN_06637(g_BFBC, g_BFBA);
                FUN_065FE(g_BFBC, ")");
                FUN_0C9DC(x, y, g_BFBC);
            }
            FUN_06637(g_BFBC, g_BE80[i]);
            FUN_065FE(g_BFBC, " of the ");
            FUN_065FE(g_BFBC, g_59B4[g_BF5C[i]]);
            FUN_0CC63(x + 9, y, g_BFBC);
            FUN_0CA4C(x + 170, y, g_BF48[i]);
            pct = (long)g_BF48[i] * 100 / 8000;
            FUN_05CD0(pct, g_BFBA, 10);
            FUN_06637(g_BFBC, "(");
            FUN_065FE(g_BFBC, g_BFBA);
            FUN_065FE(g_BFBC, "%)");
            FUN_0C9DC(x + 198, y, g_BFBC);
            y += 13;
        }
    }
}

