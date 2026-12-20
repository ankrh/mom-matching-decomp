/*
 * FUN_5EF82: draws a unit list and its statistics, and sets up their help regions.
 * FUN_5F637: sets the 9 unit-row click areas g_C2C8[] and g_C00E to -1000; when mode is 1, makes a FUN_1DCC9 area per listed unit row (19 apart) and one for the whole list in g_C00E; always makes a full-screen Esc area in g_C010.
 */
#include "MOM.H"
void far FUN_5EC80(int p1, int p2, int p3, int p4)
{
    "X";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_5EF82(void)
{
    int a, x, y, kind;
    char colors[6];
    int image, px, py, values[5], saved;
    register int i, j;

    if (g_C2C2 == 5)
        g_9ECA[g_C2C2].f_16 = 5;
    colors[0] = g_00AA[6][g_9ECA[g_C2C2].f_16];
    colors[1] = g_00AA[6][g_9ECA[g_C2C2].f_16];
    colors[2] = g_00AA[6][g_9ECA[g_C2C2].f_16];
    colors[3] = g_00AA[6][g_9ECA[g_C2C2].f_16];
    colors[4] = g_00AA[6][g_9ECA[g_C2C2].f_16];
    colors[5] = g_00AA[6][g_9ECA[g_C2C2].f_16];
    FUN_0C6BD(4, colors);
    FUN_0C54E(4, 15, 0, 0);
    FUN_0C62F(0);
    for (i = 0; i < 50; i++)
        g_BB7A[i].f_00 = -1;
    FUN_1278A();
    FUN_D1503();
    FUN_0B250(0, 0, 319, g_C2C0);
    FUN_13A01(g_C2D4, g_C2D2, g_9756);
    FUN_0B2A7();
    FUN_13913(g_C2D4, g_C2C0, g_9754);
    if (g_C2C2 == 5) {
        if (g_019C[g_9EC2[g_C2CA[0]].f_05].f_1E & 1)
            FUN_06637(g_BFBC, "Rampaging Monsters");
        else
            FUN_06637(g_BFBC, "Raiders");
    } else {
        FUN_06637(g_BFBC, g_9ECA[g_C2C2].f_01);
        FUN_065FE(g_BFBC, " Units");
    }
    FUN_0C5D5(4, 15, 0, 0);
    FUN_0C62F(252);
    FUN_0CA11(g_C2D4 + 118, g_C2D2 + 7, g_BFBC);
    x = g_C2D4 + g_C2D0;
    y = g_C2D2 + g_C2CE;
    for (i = 0; i < g_C2C6; i++) {
        kind = g_9EC2[g_C2CA[i]].f_05;
        FUN_498CB(x, y, g_C2CA[i],
                  g_9EC2[g_C2CA[i]].f_03 == g_BD8C ? 1 : 3);
        a = g_9EC2[g_C2CA[i]].f_06;
        if (a != -1)
            FUN_06637(g_BFBC, g_9ECA[(int)g_9EC2[g_C2CA[i]].f_03].f_76[a].f_02);
        else
            FUN_06637(g_BFBC, g_019C[kind].f_00);
        colors[0] = 0xC5;
        colors[1] = -1;
        colors[2] = 0x50;
        colors[3] = -1;
        FUN_0C6BD(2, colors);
        FUN_0C5D5(2, 15, 0, 0);
        FUN_0C62F(251);
        FUN_0CC63(x + 24, y + 5, g_BFBC);
        saved = g_9EC2[g_C2CA[i]].f_05;
        FUN_8EAB9(g_C2CA[i], g_9226);
        g_9EC2[g_C2CA[i]].f_05 = saved;
        colors[0] = 0xFA;
        colors[1] = 0xFC;
        FUN_0C6BD(1, colors);
        FUN_0DE88(1, 15, 0, 0);
        FUN_0C62F(252);
        px = g_C2D4 + 140;
        py = y + 7;
        values[0] = g_9226->f_00;
        if (g_9226->f_02 != -1 && (g_9226->f_02 / 10 == 1 ||
            g_9226->f_02 / 10 == 2 || g_9226->f_02 / 10 == 3))
            values[1] = g_9226->f_01;
        else
            values[1] = 0;
        values[2] = g_9226->f_05;
        values[3] = g_9226->f_10;
        values[4] = g_9226->f_07 / 2;
        for (j = 0; j < 5; j++) {
            if (values[j] > 0) {
                FUN_0CA4C(px, py, values[j]);
                g_BB7A[i * 5 + j].f_02 = px - 9;
                g_BB7A[i * 5 + j].f_04 = py - 2;
                g_BB7A[i * 5 + j].f_06 = px + 9;
                g_BB7A[i * 5 + j].f_08 = py + 5;
                switch (j) {
                case 0:
                    g_BB7A[i * 5 + j].f_00 = 383;
                    FUN_544B9(g_9226->f_27, &a);
                    image = g_97DA[a];
                    break;
                case 1:
                    g_BB7A[i * 5 + j].f_00 = 387;
                    FUN_544FB(g_9226->f_02, &a);
                    image = g_97DA[a];
                    break;
                case 2:
                    g_BB7A[i * 5 + j].f_00 = 393;
                    image = g_97DA[9];
                    break;
                case 3:
                    g_BB7A[i * 5 + j].f_00 = 395;
                    image = g_97DA[10];
                    break;
                case 4:
                    g_BB7A[i * 5 + j].f_00 = 382;
                    FUN_53E02((signed char)g_9226->f_16, &a);
                    image = g_97DA[a];
                    break;
                }
                FUN_13913(px + 1, py - 2, image);
                FUN_0BB1E(px + 1, py - 1, px + 1, py + 5, 197);
                FUN_0BB1E(px + 1, py + 5, px + 9, py + 5, 246);
            }
            px += 20;
        }
        y += 19;
    }
    g_BB7A[g_C2C6 * 5].f_02 = g_C2D4;
    g_BB7A[g_C2C6 * 5].f_04 = g_C2D2;
    g_BB7A[g_C2C6 * 5].f_06 = g_C2D4 + 237;
    g_BB7A[g_C2C6 * 5].f_08 = g_C2C0 + 4;
    g_BB7A[g_C2C6 * 5].f_00 = 503;
    FUN_49897();
}

void far FUN_5F637(int mode)
{
    int x;
    register int i, y;

    for (i = 0; i < 9; i++)
        g_C2C8[i] = -1000;
    g_C00E = -1000;
    if (mode == 1) {
        x = g_C2D4 + g_C2D0;
        y = g_C2D2 + g_C2CE;
        for (i = 0; i < g_C2C6; i++) {
            g_C2C8[i] = FUN_1DCC9(x, y, x + 0xDE, y + 0x12, "X" + 1, -1);
            y += 19;
        }
        g_C00E = FUN_1DCC9(g_C2D4, g_C2D2, g_C2D4 + 0xED, g_C2C0 + 4, "X" + 1, -1);
    }
    g_C010 = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\033", -1);
}

