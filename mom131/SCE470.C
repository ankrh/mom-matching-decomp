/*
 * FUN_CEA78: widens the span between (x1, y1) and (x2, y2) into a box: top/bottom extend the y range by a quarter of its size (top clamped to 0..39); left/right extend the x range by a quarter of its size, or by 5 when it spans over 30, wrapping on a 60-wide world.
 */
#include "MOM.H"
void far FUN_CE470(void)
{
    __emit__(0, 0, 0, 0, 0);
}

void far FUN_CE47A(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_CE51E(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11, signed char * p12, signed char * p13, signed char * p14, int p15, int p16, int p17, int p18, int p19)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_CEA78(int x1, int y1, int x2, int y2, int *left, int *top, int *right, int *bottom)
{
    int mx;
    int my;
    int dist;

    my = FUN_02CC8(y1 - y2) / 4;
    if (y1 <= y2) {
        *top = y1 - my;
        *bottom = y2 + my;
    } else {
        *top = y2 - my;
        *bottom = y1 + my;
    }
    if (*top < 0) *top = 0;
    if (*top >= 40) *top = 39;
    dist = FUN_02CC8(x1 - x2);
    if (dist > 30) {
        mx = 5;
        if (x1 <= x2) {
            *left = x2 - mx;
            *right = x1 + mx;
        } else {
            *left = x1 - mx;
            *right = x2 + mx;
        }
    } else {
        mx = dist / 4;
        if (x1 <= x2) {
            *left = x1 - mx;
            *right = x2 + mx;
        } else {
            *left = x2 - mx;
            *right = x1 + mx;
        }
    }
    if (*left < 0) *left += 60;
    if (*right >= 60) *right -= 60;
}

void far FUN_CEB6B(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_CEC7F(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_CF036(void)
{
    __emit__(PAD16, PAD16, 0, 0);
}

void far FUN_CF05D(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

