/*
 * FUN_F2710: picks a file name by kind (1-6) and alt flag, then loads its entries 0-47 into
 *            g_939A, 48-52 into g_CFE4 and 53-57 into g_CFDA (kind 0 does nothing, returns 0).
 * FUN_F2840: draws the 22x11 diamond grid of g_9274->f_0 tiles with g_939A, steps the animation
 *            counters g_7070-g_709A, draws the f_14F2 == 10 overlay and the bottom bar, then flips.
 */
#include "MOM.H"

int far FUN_F2710(int kind, int alt)
{
    int handle;
    char name[30];
    int i;

    FUN_D858D();
    if (kind == 0)
        return 0;
    if (kind == 1 || kind == 2 || kind == 6)
        FUN_06637(name, alt == 0 ? "STR_7188" : "STR_7191");
    else if (kind == 3)
        FUN_06637(name, alt == 0 ? "STR_719A" : "STR_71A3");
    else if (kind == 4)
        FUN_06637(name, alt == 0 ? "STR_71AC" : "STR_71B5");
    else if (kind == 5)
        FUN_06637(name, alt == 0 ? "STR_71BE" : "STR_71C7");
    handle = FUN_07D1E(g_760C, 1);
    for (i = 0; i < 0x30; i++)
        g_939A[i] = FUN_08283(name, i, g_760C);
    for (i = 0; i < 5; i++)
        g_CFE4[i] = FUN_08283(name, i + 0x30, g_760C);
    for (i = 0; i < 5; i++)
        g_CFDA[i] = FUN_08283(name, i + 0x35, g_760C);
}

void far FUN_F2840(void)
{
    int half;
    int half2;
    int x;
    int y;
    int col;
    int row;
    int tile;
    int i;
    int j;

    FUN_1278A();
    FUN_0B2A7();
    FUN_D858D();
    for (i = 0; i < 0x16; i++) {
        half = i / 2;
        half2 = (i + 1) / 2 + 9;
        for (j = 0; j < 0xB; j++) {
            col = half + j;
            row = half2 - j;
            x = j * 32 - (i & 1) * 16;
            y = i * 8 - 8;
            tile = g_9274->f_0[row][col];
            if (tile >= 0x38)
                tile = (col + row) & 3;
            if (tile < 0x30)
                FUN_13A01(x, y, g_939A[tile]);
        }
    }
    g_7076 = (g_7076 + 1) % 5;
    g_7078 = (g_7078 + 1) % 5;
    g_707E = (g_707E + 1) % 8;
    if (g_7070 == 0)
        g_7074 = (g_7074 + 1) % 4;
    g_7070 = 1 - g_7070;
    g_7090++;
    if (g_7090 > 30000)
        g_7090 = 0;
    if (g_9274->f_14F2 == 10) {
        FUN_DB8CE(6, 11, 0, 0, &x, &y);
        x -= 0x2E;
        y -= 0xD;
        FUN_13913(x, y, g_D086);
    }
    if (g_7092 == 0) {
        g_7094++;
        if (g_7094 == 3) {
            g_7092 = 1;
            g_7094 = 1;
        }
    } else {
        g_7094--;
        if (g_7094 == -1) {
            g_7092 = 0;
            g_7094 = 1;
        }
    }
    g_7096 = (g_7096 + 1) % 3;
    if (g_7098 == 1)
        g_7098 = 3;
    else
        g_7098 = 1;
    if (g_709A == 1)
        g_709A = 3;
    else
        g_709A = 1;
    FUN_13913(0, 0xA4, g_973C);
    FUN_1291A();
}
