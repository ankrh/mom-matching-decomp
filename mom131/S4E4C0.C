/*
 * FUN_4E4C0: wraps x to 0..59, sets *px/*py to the view origin around (x, y) (x - 6 wrapped, y - 5 clamped to 0..30), copies it to g_974C/g_974A (and *20/*18 to g_9748/g_9746), then redraws via FUN_4E310, FUN_4E3F2 and FUN_4DCE7.
 * FUN_4E57D: like FUN_4E4C0 without the x wrap, for a smaller view: origin at x - 2 (wrapped) and y - 2 (clamped to 0..35), copied to g_974C/g_974A and g_9748/g_9746, then the same redraw.
 * FUN_4E61C: sets the origin around (x, y) using half the supplied width and height, wrapping nonpositive x origins.
 * FUN_4E66F: draws the map cells in a rectangle, wrapping x and filling cells with no tile.
 * FUN_4F428: advances an eight-step animation flag, computes a view origin, draws the view and updates the display.
 */
#include "MOM.H"
void far FUN_4E4C0(int *px, int *py, int x, int y, int plane)
{
    int tx;
    int ty;

    if (x >= 60)
        x = x - 60;
    if (x < 0)
        x = x + 60;
    ty = y;
    tx = x - 6;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - 5;
    if (ty > 0)
        *py = ty;
    else
        *py = 0;
    if (*py + 10 >= 40)
        *py = 30;
    g_974C = *px;
    g_974A = *py;
    g_9748 = g_974C * 20;
    g_9746 = g_974A * 18;
    FUN_4E310();
    FUN_4E3F2();
    FUN_4DCE7(*px, *py, plane);
}

void far FUN_4E57D(int *px, int *py, int x, int y, int plane)
{
    int tx;
    int ty;

    ty = y;
    tx = x - 2;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - 2;
    if (ty > 0)
        *py = ty;
    else
        *py = 0;
    if (*py + 5 >= 40)
        *py = 35;
    g_974C = *px;
    g_974A = *py;
    g_9748 = g_974C * 20;
    g_9746 = g_974A * 18;
    FUN_4E310();
    FUN_4E3F2();
    FUN_4DCE7(*px, *py, plane);
}

void far FUN_4E61C(int *px, int *py, int x, int y, int width, int height)
{
    int tx;
    int ty;

    ty = y;
    tx = x - width / 2;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - height / 2;
    *py = ty;
}

void far FUN_4E66F(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int tile, wrapped, terrain, screen_y, screen_x;
    register int x, y;

    screen_y = p2;
    for (y = p6; y < p6 + p4; y++) {
        screen_x = p1;
        for (x = p5; x < p5 + p3; x++) {
            if (x >= 60)
                wrapped = x - 60;
            else
                wrapped = x;
            terrain = g_9CDC[p7][y][wrapped];
            tile = (unsigned char)g_9CB0[p7][y][wrapped];
            if (tile != 0 && tile != 15)
                FUN_13913(screen_x, screen_y, g_CC02[tile]);
            if (tile == 0)
                FUN_0B2C4(screen_x, screen_y, screen_x + 19, screen_y + 17, 0);
            screen_x += 20;
        }
        screen_y += 18;
    }
}

void far FUN_4E759(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_4E9B0(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4EC8E(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4EE31(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_4F428(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int x, y, flag;
    register int width, height;

    width = p3;
    height = p4;
    g_C126 = (g_C126 + 1) % 8;
    flag = 0;
    if (g_C126 < 4)
        flag = 1;
    FUN_4E61C(&x, &y, p6, p7, width, height);
    FUN_D37D3(x, y, p5, g_C086, width, height, p6, p7, flag);
    FUN_0B2A7();
    FUN_152D2(p1, p2, g_C086);
}

