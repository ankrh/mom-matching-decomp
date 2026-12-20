/*
 * FUN_10902: steps (*px, *py) toward (tx, ty) by speed along the FUN_17BF5 angle (halving deltas over 255), via FUN_17CFB/FUN_17D89, clamped so it never overshoots; returns 0 if speed <= 0 or already there.
 * FUN_109FD: approximate distance between (x1, y1) and (x2, y2): the larger of |dx|, |dy| plus half the smaller.
 * FUN_10A48: returns the larger of the vertical distance and the shortest horizontal distance with wrapping at width.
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

int far FUN_109FD(int x1, int y1, int x2, int y2)
{
    int dist;
    int dx;
    int dy;

    dx = x2 - x1;
    dy = y2 - y1;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    if (dx > dy)
        dist = dx + dy / 2;
    else
        dist = dy + dx / 2;
    return dist;
}

int far FUN_10A48(int x1, int y1, int x2, int y2, int width)
{
    int dx, dy, wrapped;

    dx = x2 - x1;
    dy = y2 - y1;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    if (x2 < x1)
        wrapped = x2 + width - x1;
    else
        wrapped = x2 - width - x1;
    if (wrapped < 0) wrapped = -wrapped;
    if (dx > wrapped) dx = wrapped;
    if (dx > dy) return dx;
    return dy;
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

