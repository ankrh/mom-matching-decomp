/* FUN_6D960 clears 300 bytes of the selected buffer.
   FUN_6D9A2 tests the selected buffer bit and the map square at a coordinate.
   FUN_6DA0F sets the bit for a coordinate in the selected buffer.
   FUN_6DA44 clears the bit for a coordinate in the selected buffer.
   FUN_6DDF3 sets buffer bits for nonzero map squares within a rectangular radius.
   FUN_6DFB1 tests whether the selected map square has a nonzero g_9CB0 value.
 */
#include "MOM.H"
void far FUN_6D960(int p1)
{
    register int size = 2400;
    register int i;
    size = size / 8;
    if (p1 == 0) {
        for (i = 0; i < size; i++)
            g_9396[i] = 0;
    } else {
        for (i = 0; i < size; i++)
            g_9392[i] = 0;
    }
}

int far FUN_6D9A2(register int p1, register int p2, int p3)
{
    int a, b, index;
    index = p2 * 60 + p1;
    if (p3 == 0)
        a = FUN_103A4(index, g_9396);
    else
        a = FUN_103A4(index, g_9392);
    b = FUN_6DFB1(p1, p2, p3);
    if (a != 0 && b == 1)
        return 1;
    else
        return 0;
}

void far FUN_6DA0F(int p1, int p2, int p3)
{
    register int index = p2 * 60 + p1;
    if (p3 == 0)
        FUN_103D1(index, g_9396);
    else
        FUN_103D1(index, g_9392);
}

void far FUN_6DA44(int p1, int p2, int p3)
{
    register int index = p2 * 60 + p1;
    if (p3 == 0)
        FUN_103FE(index, g_9396);
    else
        FUN_103FE(index, g_9392);
}

void far FUN_6DA79(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

int far FUN_6DDF3(int x, int y, int p, int range)
{
    int i, wrapped, startx, starty;
    register int j, radius;
    radius = range;
    if (radius == 0)
        return 0;
    starty = y - radius;
    if (starty < 0)
        starty = 0;
    startx = x - radius;
    if (startx < 0)
        startx = startx + 60;
    radius = radius * 2 + 1;
    for (j = starty; j < starty + radius; j++) {
        if (j < 40) {
            for (i = startx; i < startx + radius; i++) {
                wrapped = i >= 60 ? i - 60 : i;
                if (FUN_6DFB1(wrapped, j, p) == 1)
                    FUN_6DA0F(wrapped, j, p);
            }
        }
    }
}

void far FUN_6DE9D(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_6DFB1(int x, int y, int p)
{
    if (g_9CB0[p][y][x] != 0)
        return 1;
    else
        return 0;
}

