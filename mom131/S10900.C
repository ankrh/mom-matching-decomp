/*
 * FUN_10902: steps (*px, *py) toward (tx, ty) by speed along the FUN_17BF5 angle (halving deltas over 255), via FUN_17CFB/FUN_17D89, clamped so it never overshoots; returns 0 if speed <= 0 or already there.
 * FUN_109FD: approximate distance between (x1, y1) and (x2, y2): the larger of |dx|, |dy| plus half the smaller.
 * FUN_10A48: returns the larger of the vertical distance and the shortest horizontal distance with wrapping at width.
 * FUN_10AA9: writes into xs/ys the steps of a straight line from (x1, y1) to (x2, y2) (16.16 fixed-point DDA, no wrap) and returns the step count.
 * FUN_10C2A: writes into xs/ys the steps of a straight line from (x1, y1) to (x2, y2) (16.16 fixed-point DDA, taking the shorter way across the horizontal wrap at width), wraps the x values back into 0..width-1 and returns the step count.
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

int far FUN_10AA9(int x1, int y1, int x2, int y2, signed char * xs, signed char * ys)
{
    int count;
    int adx;
    int ady;
    int sx;
    int sy;
    int x;
    int y;
    int step;
    int frac;

    adx = x2 - x1;
    ady = y2 - y1;
    if (adx < 0) {
        adx = -adx;
        sx = -1;
    } else
        sx = 1;
    if (ady < 0) {
        ady = -ady;
        sy = -1;
    } else
        sy = 1;
    count = 0;
    x = x1;
    y = y1;
    if (adx < ady) {
        frac = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, adx
        asm mov ax, 0
        asm mov bx, ady
        asm div bx
        step = _AX;
        if (sx == 1) {
            for (; count < ady; count++) {
                y += sy;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l1
                x++;
            l1:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        } else {
            for (; count < ady; count++) {
                y += sy;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l2
                x--;
            l2:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        }
    } else if (ady < adx) {
        frac = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, ady
        asm mov ax, 0
        asm mov bx, adx
        asm div bx
        step = _AX;
        if (sy == 1) {
            for (; count < adx; count++) {
                x += sx;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l3
                y++;
            l3:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        } else {
            for (; count < adx; count++) {
                x += sx;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l4
                y--;
            l4:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        }
    } else {
        for (; count < ady; count++) {
            y += sy;
            x += sx;
            xs[count] = x;
            ys[count] = y;
        }
    }
    return count;
}

int far FUN_10C2A(int x1, int y1, int x2, int y2, signed char * xs, signed char * ys, int width)
{
    int count;
    int i;
    int adx;
    int ady;
    int sx;
    int sy;
    int x;
    int y;
    int step;
    int frac;

    if (FUN_02CC8(width - x2 + x1) < FUN_02CC8(x2 - x1))
        x2 = x2 - width;
    if (FUN_02CC8(width - x1 + x2) < FUN_02CC8(x2 - x1))
        x2 = x2 + width;
    adx = x2 - x1;
    ady = y2 - y1;
    if (adx < 0) {
        adx = -adx;
        sx = -1;
    } else
        sx = 1;
    if (ady < 0) {
        ady = -ady;
        sy = -1;
    } else
        sy = 1;
    count = 0;
    x = x1;
    y = y1;
    if (adx < ady) {
        frac = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, adx
        asm mov ax, 0
        asm mov bx, ady
        asm div bx
        step = _AX;
        if (sx == 1) {
            for (; count < ady; count++) {
                y += sy;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l1
                x++;
            l1:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        } else {
            for (; count < ady; count++) {
                y += sy;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l2
                x--;
            l2:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        }
    } else if (ady < adx) {
        frac = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, ady
        asm mov ax, 0
        asm mov bx, adx
        asm div bx
        step = _AX;
        if (sy == 1) {
            for (; count < adx; count++) {
                x += sx;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l3
                y++;
            l3:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        } else {
            for (; count < adx; count++) {
                x += sx;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, frac
                asm add ax, step
                asm jae l4
                y--;
            l4:
                frac = _AX;
                xs[count] = x;
                ys[count] = y;
            }
        }
    } else {
        for (; count < ady; count++) {
            y += sy;
            x += sx;
            xs[count] = x;
            ys[count] = y;
        }
    }
    for (i = 0; i < count; i++) {
        if (xs[i] < 0)
            xs[i] = xs[i] + width;
    }
    for (i = 0; i < count; i++) {
        if (xs[i] >= width)
            xs[i] = xs[i] - width;
    }
    return count;
}

