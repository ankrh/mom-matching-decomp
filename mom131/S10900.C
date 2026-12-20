/*
 * FUN_10902: steps (*px, *py) toward (tx, ty) by speed along the FUN_17BF5 angle (halving deltas over 255), via FUN_17CFB/FUN_17D89, clamped so it never overshoots; returns 0 if speed <= 0 or already there.
 */
#include "MOM.H"
int far FUN_10902(int *px, int *py, int tx, int ty, int speed)
{
    int dx;
    int dy;
    int angle;

    if (speed <= 0 || (*px == tx && *py == ty))
        return 0;
    dx = tx - *px;
    dy = ty - *py;
    if (FUN_02CC8(dx) > 0xFF || FUN_02CC8(dy) > 0xFF)
        angle = FUN_17BF5(dx / 2, dy / 2);
    else
        angle = FUN_17BF5(dx, dy);
    if (*px < tx) {
        *px += FUN_17CFB(angle, speed);
        if (*px > tx)
            *px = tx;
    } else {
        *px += FUN_17CFB(angle, speed);
        if (*px < tx)
            *px = tx;
    }
    if (*py < ty) {
        *py += FUN_17D89(angle, speed);
        if (*py > ty)
            *py = ty;
    } else {
        *py += FUN_17D89(angle, speed);
        if (*py < ty)
            *py = ty;
    }
}

void far FUN_109FD(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

int far FUN_10A48(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_10AA9(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_10C2A(int p1, int p2, int p3, int p4, signed char * p5, signed char * p6, int p7)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

