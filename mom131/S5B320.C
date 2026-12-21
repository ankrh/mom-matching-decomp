/*
 * FUN_5B9BC: draws the new outpost screen, including its units, population and name.
 * FUN_5BC07: allocates the segment's buffers (g_BFBC, g_BFBA, g_BF9E, g_BF9C, g_BFA0) and calls FUN_07D1E(g_998E, 1).
 * FUN_5BC64: calculates the bounds of a grid cell from its index.
 * FUN_5BE73: draws the New Outpost label over its background.
 * FUN_5C048: updates each record's visibility for the given player.
 */
#include "MOM.H"
void far FUN_5B320(void)
{
    "MUSIC";
    "No more outposts may be built.";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_5B593(int p1, int p2, int p3)
{
    "\033";
    "Do you wish to turn off the \002";
    "\001 spell?";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_5B9BC(void)
{
    int x, y, x1, y1, x2, y2, count, race;
    char colors[6];
    int i;

    x = 30;
    y = 50;
    FUN_0B2A7();
    g_BB7A[0].f_00 = g_1D9C[g_9CBC[g_9644].f_0E].f_00 + 0x1f8;
    FUN_1278A();
    FUN_13913(x, y, g_953E);
    FUN_CA3D8(g_9644, x + 185, y + 30);
    FUN_0B2A7();
    if (g_C2AA > 0) g_BB7A[1].f_00 = -1;
    else g_BB7A[1].f_00 = 0x1f6;
    for (i = 0; i < g_C2AA; i++) {
        FUN_5BC64(i, &x1, &y1, &x2, &y2);
        FUN_49959(x1, y1, g_C2AC[i], 1);
    }
    race = g_1D9C[g_9CBC[g_9644].f_0E].f_00;
    count = FUN_BFEC5(g_9644);
    for (i = 0; i < 10; i++) {
        x1 = x + i * 14 + 8;
        y1 = y + 31;
        if (i < count) FUN_13913(x1, y1, g_9536[race]);
        else FUN_13913(x1, y1, g_9530[race]);
    }
    FUN_0C54E(5, 5, 0, 0);
    FUN_0C701(26);
    FUN_0C62F(1);
    if (g_C2A8 == 1) FUN_0CA11(x + 124, y + 6, "New Outpost Founded");
    else {
        FUN_06637(g_BFBC, "Outpost Of ");
        FUN_08211(g_BFBA, 0, (struct s_912C far *)&g_9CBC[g_9644]);
        FUN_065FE(g_BFBC, g_BFBA);
        FUN_0CA11(x + 124, y + 6, g_BFBC);
    }
    FUN_3FDDD(x + 114, y + 54);
    colors[0] = 0xbe;
    colors[1] = 0xb3;
    FUN_0C6BD(0, colors);
    FUN_0C62F(19);
    FUN_0C54E(1, 15, 0, 0);
    FUN_0CC63(x + 6, y + 23, g_1D9C[g_9CBC[g_9644].f_0E - 1].f_02);
}

void far FUN_5BC07(void)
{
    int r;

    g_BFBC = FUN_07AD2(100);
    g_BFBA = FUN_07B09(100);
    g_BF9E = FUN_07B09(52);
    g_BF9C = FUN_07B09(52);
    g_BFA0 = FUN_07B09(52);
    r = FUN_07D1E(g_998E, 1);
}

void far FUN_5BC64(int n, int *x1, int *y1, int *x2, int *y2)
{
    int x, y;
    x = 30;
    y = 50;
    *x1 = x + (n % 5) * 20 + 6;
    *y1 = y + (n / 5) * 24 + 53;
    *x2 = *x1 + 17;
    *y2 = *y1 + 15;
}

void far FUN_5BCC9(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_5BE73(void)
{
    int x, y;
    x = 85;
    y = 100;
    FUN_13913(x, y, g_953C);
    FUN_0DE88(4, 4, 0, 0);
    FUN_0CC63(x + 10, y + 6, "New Outpost");
}

int far FUN_5BEBE(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_5C048(int p1)
{
    int i;
    for (i = 0; i < g_BD94; i++) {
        if (p1 == g_BD8C)
            FUN_45B1F(g_9CBC[i].f_0F, g_9CBC[i].f_10, g_9CBC[i].f_11, 1);
        else
            FUN_103D1(p1, &g_9CBC[i].f_1A);
    }
}

