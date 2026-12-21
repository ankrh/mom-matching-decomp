/*
 * FUN_0B091 initializes resources and sound, then starts the selected music and display setup.
 * FUN_0B12E initializes resources and display settings, then starts the selected music.
 * FUN_0B188 loads two resources, allocates graphics buffers, and initializes palette tables.
 * FUN_0B250 clamps and orders the given bounds and stores them.
 * FUN_0B2A7 resets the bounds to (0, 0) through (319, 199).
 * FUN_0B2C4 clips a rectangle to the stored bounds and fills it.
 * FUN_0B340 draws a pixel if its coordinates lie within the stored bounds.
 * FUN_0B37E forwards five arguments to FUN_0B3CF with four zero options.
 * FUN_0B3A6 forwards seven arguments to FUN_0B3CF with options 1 and 0.
 * FUN_0B695 draws a rectangle border with two colors.
 * FUN_0B6F6 draws a rectangle border from a position, size, and color.
 * FUN_0B76E draws a rectangle border from a position, size, and color using FUN_0B37E.
 * FUN_0B7E2 draws two nested rectangle borders with four colors.
 * FUN_0B89D selects a rectangle drawing operation by mode.
 */
#include "MOM.H"
void far FUN_0B091(int p1, int p2, char *p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11)
{
    FUN_0797C();
    FUN_0975B();
    FUN_0B988();
    if (p1 == -1) {
        FUN_0B188("FONTS.LBX");
        ((int (far *)())FUN_23FD3)(0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1);
        FUN_1FB6F(1);
    } else {
        FUN_0B188(p3);
        FUN_23FD3(p4, p2, p5, p6, p7, p8, p9, p10, p11);
        FUN_1FB6F(p1);
    }
    FUN_0FF7D();
    FUN_1278A();
}

void far FUN_0B12E(int p1, int p2, int p3, char *p4)
{
    FUN_0797C();
    FUN_0975B();
    if (p1 == -1) {
        FUN_0B188("FONTS.LBX");
        ((int (far *)(int, int))FUN_23FD3)(2, 2);
        FUN_1FB6F(1);
    } else {
        FUN_0B188(p4);
        ((int (far *)(int, int))FUN_23FD3)(p2, p3);
        FUN_1FB6F(p1);
    }
    FUN_0FF7D();
}

void far FUN_0B188(char *name)
{
    int i;
    FUN_06637(g_E7EA, name);
    g_E820 = ((int (far *)(char *, int))FUN_0824A)(name, 0);
    (&g_E820)[1] = ((int (far *)(char *, int))FUN_0824A)(name, 1);
    g_E7FE = FUN_07B8F(0x15c);
    g_E7E8 = FUN_07B8F(0x40);
    g_E7E0 = g_E7E8 + 0x30;
    g_E7E6 = FUN_07B8F(0x30);
    g_E7E4 = FUN_07B8F(0x180);
    (&g_E7DC)[1] = FUN_07B8F(2);
    g_E7FA = FUN_07B8F(0x60);
    FUN_0F129();
    for (i = 0; i < 0x300; i++)
        FUN_07A68(g_E7E8, i, 0);
    for (i = 0; i < 0x100; i++)
        FUN_07A68(g_E7E0, i, 1);
}

void far FUN_0B250(int a, int b, int c, int d)
{
    register int p1, p2, p3, p4, t;
    p1 = a; p2 = b; p3 = c; p4 = d;
    if (p1 < 0) p1 = 0;
    if (p2 < 0) p2 = 0;
    if (p3 > 319) p3 = 319;
    if (p4 > 199) p4 = 199;
    if (p1 > p3) { t = p3; p3 = p1; p1 = t; }
    if (p2 > p4) { t = p4; p4 = p2; p2 = t; }
    g_76DA = p1;
    g_76DE = p3;
    g_76DC = p2;
    g_76E0 = p4;
}

void far FUN_0B2A7(void)
{
    g_76DA = 0;
    g_76DE = 319;
    g_76DC = 0;
    g_76E0 = 199;
}

int far FUN_0B2C4(int a, int b, int p3, int p4, int p5)
{
    register int p1 = a, p2 = b;
    if (p3 < g_76DA) return 0;
    if (p1 > g_76DE) return 0;
    if (p4 < g_76DC) return 0;
    if (p2 > g_76E0) return 0;
    if (p1 < g_76DA) p1 = g_76DA;
    if (p2 < g_76DC) p2 = g_76DC;
    if (p3 > g_76DE) p3 = g_76DE;
    if (p4 > g_76E0) p4 = g_76E0;
    FUN_0B9E0(p1, p2, p3, p4, p5);
}

int far FUN_0B340(int a, int b, int color)
{
    register int x = a, y = b;
    if (x < g_76DA) return 0;
    if (x > g_76DE) return 0;
    if (y < g_76DC) return 0;
    if (y > g_76E0) return 0;
    FUN_0BAE4(x, y, color);
}

void far FUN_0B37E(int p1, int p2, int p3, int p4, int p5)
{
    FUN_0B3CF(p1, p2, p3, p4, 0, p5, 0, 0, 0);
}

void far FUN_0B3A6(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    FUN_0B3CF(p1, p2, p3, p4, 1, 0, p5, p6, p7);
}

void far FUN_0B3CF(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_0B695(int a, int b, int c, int d, int e, int f)
{
    register int x = a, y = b;
    FUN_0BB1E(x, y, c, y, e);
    FUN_0BB1E(x, y, x, d, e);
    FUN_0BB1E(x + 1, d, c, d, f);
    FUN_0BB1E(c, y + 1, c, d, f);
}

void far FUN_0B6F6(int a, int b, int width, int height, int color)
{
    register int x = a, y = b;
    int right = x + width - 1;
    int bottom = y + height - 1;
    FUN_0BB1E(x, y, right, y, color);
    FUN_0BB1E(x, y, x, bottom, color);
    FUN_0BB1E(x + 1, bottom, right, bottom, color);
    FUN_0BB1E(right, y + 1, right, bottom, color);
}

void far FUN_0B76E(int a, int b, int width, int height, int color)
{
    register int x = a, y = b;
    int right = x + width - 1;
    int bottom = y + height - 1;
    FUN_0B37E(x, y, right, y, color);
    FUN_0B37E(x, y, x, bottom, color);
    FUN_0B37E(x + 1, bottom, right, bottom, color);
    FUN_0B37E(right, y + 1, right, bottom, color);
}

void far FUN_0B7E2(int a, int b, int c, int d, int e, int f, int g, int h)
{
    register int x = a, y = b;
    FUN_0BB1E(x, y, c, y, e);
    FUN_0BB1E(x, y, x, d, e);
    FUN_0BB1E(x + 1, d, c, d, g);
    FUN_0BB1E(c, y + 1, c, d, g);
    x++;
    y++;
    c--;
    d--;
    FUN_0BB1E(x, y, c, y, f);
    FUN_0BB1E(x, y, x, d, f);
    FUN_0BB1E(x + 1, d, c, d, h);
    FUN_0BB1E(c, y + 1, c, d, h);
}

void far FUN_0B89D(int a, int b, int c, int d, int mode, int e, int f, int g, int h)
{
    register int x = a, y = b;
    switch (mode) {
    case 0: break;
    case 1: FUN_0B9E0(x,y,c,d,e); break;
    case 3: FUN_0BEC6(x,y,c,d,0); break;
    case 15: FUN_0BEC6(x,y,c,d,e); break;
    case 5: FUN_0C2F0(x,y,c,d,e,f,g,h); break;
    case 7: FUN_0BD80(x,y,c,d,e,f,g,h); break;
    case 13: FUN_0C3DA(x,y,c,d,e,f,g,h); break;
    case 16: FUN_0C0C3(x,y,c,d,e); break;
    }
}

void far FUN_0B977(char * p1)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

