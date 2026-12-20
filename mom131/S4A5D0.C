/*
 * FUN_4A5D0: sets g_C086 to the result of FUN_07D1E(g_998E, 0x12f).
 * FUN_4A5E7: sets g_C086 to the result of FUN_07D1E(g_998E, 0x12f).
 * FUN_4A5FE: at screen position (58, 30) calls FUN_4DB8C, gets a map position from FUN_4E61C
 *   for (g_BD8A + 6) % 60, g_BD88 + 5, and draws it with FUN_D37D3 on plane g_BD86 with g_C086.
 * FUN_4A662: draws gold, food, mana and active global effects, and sets their help regions.
 * FUN_4AB36: sets a help region and draws graphics when g_9444 is 1.
 * FUN_4AB89: sets g_C092 to -1.
 * FUN_4AB94: sets g_C092 to 0.
 * FUN_4AB9F: resets and draws four graphics, choosing the last by g_C04E.
 * FUN_4AC47: calculates the bounds of a grid cell from its index and the grid origin.
 * FUN_4AEA5: transforms coordinate pairs and draws g_95F2 at each accepted position.
 */
#include "MOM.H"
void far FUN_4A5D0(void)
{
    g_C086 = FUN_07D1E(g_998E, 0x12f);
}

void far FUN_4A5E7(void)
{
    g_C086 = FUN_07D1E(g_998E, 0x12f);
}

void far FUN_4A5FE(void)
{
    int a;
    int b;
    int x;
    int y;

    x = 58;
    y = 30;
    FUN_4DB8C(x, y);
    FUN_4E61C(&a, &b, (g_BD8A + 6) % 60, g_BD88 + 5, x, y);
    FUN_D37D3(a, b, g_BD86, g_C086, x, y, 0, 0, 0);
}

void far FUN_4A662(void)
{
    int gold, food, mana;
    char colors[4];
    int list[6];
    int selected, i;
    g_BB7A[15].f_00 = -1;
    g_BB7A[16].f_00 = -1;
    g_BB7A[24].f_00 = -1;
    if (g_999C >= 1) return;
    g_BB7A[7].f_00 = -1;
    g_BB7A[8].f_00 = -1;
    g_BB7A[9].f_00 = -1;
    g_BB7A[10].f_00 = -1;
    g_BB7A[15].f_00 = 0xe9;
    g_BB7A[16].f_00 = 0xea;
    g_BB7A[24].f_00 = 0xeb;
    FUN_13913(0xf0, 0x4c, g_952E);
    FUN_96496(g_BD8C, &gold, &food, &mana);
    colors[0] = 0xc6;
    colors[1] = 0xc6;
    colors[2] = 0xc6;
    FUN_0C6BD(0, colors);
    FUN_0C62F(0);
    if (gold < 0) {
        if (g_C092 > -1) FUN_0C5D5(0,15,0,0); else FUN_0C5D5(0,2,0,0);
        FUN_0C701(0);
    } else { FUN_0C5D5(0,4,0,0); FUN_0C701(0xb8); }
    FUN_0CA4C(0x111,0x65,gold); FUN_0CC63(0x116,0x65,"Gold");
    if (food < 0) {
        if (g_C092 > -1) FUN_0C5D5(0,15,0,0); else FUN_0C5D5(0,2,0,0);
        FUN_0C701(0);
    } else { FUN_0C5D5(0,4,0,0); FUN_0C701(0xb8); }
    FUN_0CA4C(0x111,0x85,food); FUN_0CC63(0x116,0x85,"Food");
    if (mana < 0) {
        if (g_C092 > -1) FUN_0C5D5(0,15,0,0); else FUN_0C5D5(0,2,0,0);
        FUN_0C701(0);
    } else { FUN_0C5D5(0,4,0,0); FUN_0C701(0xb8); }
    FUN_0CA4C(0x111,0xa5,mana); FUN_0CC63(0x116,0xa5,"Mana");
    FUN_0C662(1);
    selected = 0;
    for (i = 0; i < 6; i++) list[i] = -1;
    g_BB7A[18].f_00 = -1; g_BB7A[19].f_00 = -1;
    g_BB7A[20].f_00 = -1; g_BB7A[21].f_00 = -1;
    g_BB7A[22].f_00 = -1; g_BB7A[23].f_00 = -1;
    selected = -1;
    if (g_9998->f_5C == 2) { colors[0]=0; colors[1]=0xac; FUN_0C6BD(0,colors); FUN_0C62F(0); FUN_0C5D5(0,15,0,0); FUN_0CA11(0x118,0x9d,"Conjunction"); selected=0; }
    if (g_9998->f_54 == 2) { colors[0]=0; colors[1]=0xc9; FUN_0C6BD(0,colors); FUN_0C62F(0); FUN_0C5D5(0,15,0,0); FUN_0CA11(0x118,0x9e,"Conjunction"); selected=1; }
    if (g_9998->f_58 == 2) { colors[0]=0; colors[1]=0xd9; FUN_0C6BD(0,colors); FUN_0C62F(0); FUN_0C5D5(0,15,0,0); FUN_0CA11(0x118,0x9e,"Conjunction"); selected=2; }
    if (g_9998->f_50 == 2) { colors[0]=0; colors[1]=9; FUN_0C6BD(0,colors); FUN_0C62F(0); FUN_0C5D5(0,15,0,0); FUN_0CA11(0x118,0x9e,"Bad Moon"); selected=3; }
    if (g_9998->f_4C == 2) { colors[0]=0; colors[1]=15; FUN_0C6BD(0,colors); FUN_0C62F(0); FUN_0C5D5(0,15,0,0); FUN_0CA11(0x118,0x9e,"Good Moon"); selected=4; }
    if (g_9998->f_60 == 2) { colors[0]=0; colors[1]=0x7b; FUN_0C6BD(0,colors); FUN_0C62F(0); FUN_0C5D5(0,15,0,0); FUN_0CA11(0x118,0x9e,"Mana Short"); selected=5; }
    if (selected > -1) {
        g_BB7A[selected+18].f_00 = selected + 0x302;
        g_BB7A[selected+18].f_02 = 0x104;
        g_BB7A[selected+18].f_04 = 0x9d;
        g_BB7A[selected+18].f_06 = 0x12c;
        g_BB7A[selected+18].f_08 = 0xa3;
    }
    if (g_C092 > -1) FUN_0F4D3(0xc6,0x28,0,0,0x3f,0,0,3);
}

void far FUN_4AB36(void)
{
    g_BB7A[11].f_00 = -1;
    if (g_9444 == 1) {
        g_BB7A[11].f_00 = 0xe5;
        FUN_13913(0xf0, 0xad, g_952C);
        FUN_4D9E2();
        if (g_9990 == -1)
            FUN_13913(0xf6, 0xb2, g_9516);
        else
            FUN_49897();
    }
}

void far FUN_4AB89(void)
{
    g_C092 = -1;
}

void far FUN_4AB94(void)
{
    g_C092 = 0;
}

void far FUN_4AB9F(void)
{
    FUN_13D2C(g_995A, 0);
    FUN_13913(0xf6, 0xb0, g_995A);
    FUN_13D2C(g_9958, 0);
    FUN_13913(0x118, 0xb0, g_9958);
    FUN_13D2C(g_9956, 0);
    FUN_13913(0xf6, 0xba, g_9956);
    if (g_C04E != -1) {
        FUN_13D2C(g_9952, 0);
        FUN_13913(0x118, 0xba, g_9952);
    } else {
        FUN_13D2C(g_9954, 0);
        FUN_13913(0x118, 0xba, g_9954);
    }
}

void far FUN_4AC47(register int p1, register int * p2, register int * p3, int * p4, int * p5)
{
    *p2 = g_C084 + (p1 % 3) * 23;
    *p3 = g_C082 + (p1 / 3) * 29;
    *p4 = *p2 + 22;
    *p5 = *p3 + 28;
}

void far FUN_4AC99(int p1)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4AEA5(int count, signed char *xs, signed char *ys)
{
    int x, y;
    register int i;
    for (i = 0; i < count; i++) {
        x = xs[i];
        y = ys[i];
        if (FUN_50C2C(g_BD8A, g_BD88, &x, &y) == 1)
            FUN_13913(x + 8, y + 6, g_95F2);
    }
}

