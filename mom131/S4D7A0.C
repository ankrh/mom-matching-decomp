/*
 * FUN_4D970 clamps g_974A, wraps g_974C, and conditionally sets g_BD8A.
 * FUN_4D9C7 copies its argument to a local variable, leaving the value in AX.
 * FUN_4D9D7 sets g_9442 to -1.
 * FUN_4D9E2 sets g_9442 to -2.
 * FUN_4D9ED clears g_9442 when g_9444 is zero and g_999C is positive, then calls FUN_D24E0.
 * FUN_4DA0B: unless g_9442 is -2 or the current unit (g_9EC2[g_999E]) is gone or elsewhere, maps its position with FUN_50C2C, steps the g_9442 counter mod 8, and once it passes 3 (or is -1 over an empty g_964C cell) draws the first g_999E entry with f_02 == 1 by FUN_498CB if visible, then the map view via FUN_D37D3.
 * FUN_4DB8C stores its arguments in g_C11E and g_C11C.
 * FUN_4DB9D draws an image and four corner marks centered within the given dimensions.
 * FUN_4E247 computes a bounded map region and passes it to FUN_D2525.
 * FUN_4E310 sets each g_9EC2 entry's f_12 from its type and ownership status.
 * FUN_4E3F2 clears f_12 of each g_9EC2 entry indexed by the g_999E list.
 * FUN_4E426 finds a matching pair in g_9CC4 unless FUN_4A4FB returns 1.
 */
#include "MOM.H"
void far FUN_4D7A0(int p1, int p2, int p3, int p4, int * p5, int * p6, int p7, int p8, int p9, int p10)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4D970(void)
{
    if (g_974A + 10 >= 40)
        g_974A = 30;
    if (g_974C >= 60)
        g_974C = g_974C - 60;
    if (g_974C < 0)
        g_974C = g_974C + 60;
    if (g_974A < 0)
        g_974A = 0;
    if (g_BD8A == 0 && g_974C > 49)
        g_BD8A = 60;
}

int far FUN_4D9C7(int p1)
{
    int value;
    value = p1;
}

void far FUN_4D9D7(void)
{
    g_9442 = -1;
}

void far FUN_4D9E2(void)
{
    g_9442 = -2;
}

void far FUN_4D9ED(void)
{
    if (g_9444 == 0 && g_999C > 0)
        g_9442 = 0;
    FUN_D24E0();
}

void far FUN_4DA0B(int p1, int p2, int plane)
{
    int x, y;
    int k;
    int r;
    int u;
    int i;

    if (g_9442 == -2)
        return;
    if (g_9EC2[g_999E].f_03 == -1)
        return;
    u = g_999E;
    if (g_9EC2[u].f_02 != plane && g_9EC2[u].f_14 != 1)
        return;
    x = g_9EC2[u].f_00;
    y = g_9EC2[u].f_01;
    r = FUN_50C2C(p1, p2, &x, &y);
    if (g_9442 != -1)
        g_9442 = (g_9442 + 1) % 8;
    if (g_9442 != -1 && g_9442 <= 3)
        return;
    if ((g_9442 != -1 || g_964C[y - p2][x] != -1) && g_9442 == -1)
        return;
    if (r == 1) {
        k = 0;
        for (i = 0; i < g_999C; i++) {
            if (((struct s_999E *)&g_999E)[i].f_02 == 1) {
                k = i;
                break;
            }
        }
        u = ((struct s_999E *)&g_999E)[k].f_00;
        FUN_498CB(x, y, u, 2);
    }
    u = g_999E;
    FUN_D37D3(g_C122, g_C120, plane, g_C086, g_C11E, g_C11C,
              g_9EC2[u].f_00, g_9EC2[u].f_01, 1);
}

void far FUN_4DB8C(int p1, int p2)
{
    g_C11E = p1;
    g_C11C = p2;
}

void far FUN_4DB9D(int p1, int p2, int p3, int p4)
{
    int color;
    int x, y;
    color = 13;
    FUN_0B2A7();
    FUN_152D2(p1, p2, g_C086);
    x = p3 / 2;
    y = p4 / 2;
    x -= 6;
    y -= 5;
    x = p1 + x;
    y = p2 + y;
    FUN_0BB1E(x - 1, y - 1, x + 1, y - 1, color);
    FUN_0BB1E(x - 1, y - 1, x - 1, y + 1, color);
    FUN_0BB1E(x + 10, y - 1, x + 12, y - 1, color);
    FUN_0BB1E(x + 12, y - 1, x + 12, y + 1, color);
    FUN_0BB1E(x - 1, y + 10, x - 1, y + 8, color);
    FUN_0BB1E(x - 1, y + 10, x + 1, y + 10, color);
    FUN_0BB1E(x + 12, y + 10, x + 12, y + 8, color);
    FUN_0BB1E(x + 12, y + 10, x + 10, y + 10, color);
}

void far FUN_4DCE7(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16);
}

void far FUN_4E10C(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_4E247(int p1, int p2, int p3, int p4, int p5)
{
    int x, y, mapx, width;
    register int height, mapy;
    width = 3;
    height = 3;
    x = p1 - 20;
    y = p2 - 18;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    mapx = (p4 + x / 20) % 60;
    mapy = p5 + (y - 20) / 18;
    if (mapy + height >= 39) height--;
    if (mapy - p5 + height > 10) height--;
    if (mapy + height >= 39) mapy = 40 - (height + 1);
    FUN_D24F1();
    FUN_D24E0();
    if (mapy - g_BD88 < 0) {
        mapy++;
        y += 18;
    }
    FUN_D2525(x, y, width, height, mapx, mapy, p3);
    FUN_D250E();
}

void far FUN_4E310(void)
{
    register int i;
    int value;
    for (i = 0; i < g_BD92; i++) {
        value = g_019C[g_9EC2[i].f_05].f_02 + g_019C[g_9EC2[i].f_05].f_03;
        if (value == 0) value = 1;
        if (g_019C[g_9EC2[i].f_05].f_14 > 0) value += 50;
        if (g_9EC2[i].f_03 == -1) value = -1;
        if (g_9EC2[i].f_03 != g_BD8C && FUN_51E69(i) == 1) value = -1;
        g_9EC2[i].f_12 = value;
    }
}

void far FUN_4E3F2(void)
{
    register int i;
    int u;
    for (i = 0; i < g_999C; i++) {
        u = ((struct s_999E *)&g_999E)[i].f_00;
        g_9EC2[u].f_12 = 0;
    }
}

int far FUN_4E426(int p1, int p2, int p3)
{
    register int i, found;
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        if (g_9CC4[i].f_00 == p1 && g_9CC4[i].f_01 == p2)
            found = 1;
    }
    if (found == 1 && FUN_4A4FB() == 1)
        found = 0;
    return found;
}

