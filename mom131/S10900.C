/*
 * FUN_10902: steps (*px, *py) toward (tx, ty) by speed along the Vector_Angle angle (halving deltas over 255), via Scale_By_Cosine/Scale_By_Sine, clamped so it never overshoots; returns 0 if speed <= 0 or already there.
 * Approximate_Distance: approximate distance between (x1, y1) and (x2, y2): the longer axis distance plus half the shorter.
 * Wrapped_Distance: distance in squares, the longer axis distance, going the shorter way round a map that wraps east-west every width squares.
 * Get_Line_Path: writes into path_xs/path_ys the squares of a straight line from (x1, y1) to (x2, y2), without wrap, and returns their count.
 * Get_Wrapped_Line_Path: as Get_Line_Path, but going the shorter way round a map that wraps east-west every width squares, with the x values brought back into 0..width-1.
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
    if (abs(dx) > 0xFF || abs(dy) > 0xFF)
        angle = Vector_Angle(dx / 2, dy / 2);
    else
        angle = Vector_Angle(dx, dy);
    if (*px < tx) {
        *px += Scale_By_Cosine(angle, speed);
        if (*px > tx)
            *px = tx;
    } else {
        *px += Scale_By_Cosine(angle, speed);
        if (*px < tx)
            *px = tx;
    }
    if (*py < ty) {
        *py += Scale_By_Sine(angle, speed);
        if (*py > ty)
            *py = ty;
    } else {
        *py += Scale_By_Sine(angle, speed);
        if (*py < ty)
            *py = ty;
    }
}

/* Approximate distance from (x1, y1) to (x2, y2), without wrap: the longer of the two
   axis distances plus half the shorter. */
int far Approximate_Distance(int x1, int y1, int x2, int y2)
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

/* Distance in squares from (x1, y1) to (x2, y2), the longer axis distance, going the shorter
   way round a map that wraps east-west every width squares (60 overland). */
int far Wrapped_Distance(int x1, int y1, int x2, int y2, int width)
{
    int dx, dy, wrapped_dx;

    dx = x2 - x1;
    dy = y2 - y1;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    if (x2 < x1)
        wrapped_dx = x2 + width - x1;
    else
        wrapped_dx = x2 - width - x1;
    if (wrapped_dx < 0)
        wrapped_dx = -wrapped_dx;
    if (dx > wrapped_dx)
        dx = wrapped_dx;
    if (dx > dy)
        return dx;
    return dy;
}

/* Writes into path_xs/path_ys the squares of a straight line from (x1, y1) to (x2, y2), not
   counting the start, without wrap, and returns their count. */
int far Get_Line_Path(int x1, int y1, int x2, int y2, signed char *path_xs, signed char *path_ys)
{
    int num_steps;
    int delta_x;
    int delta_y;
    int x_dir;
    int y_dir;
    int x;
    int y;
    int slope;
    int fraction;

    delta_x = x2 - x1;
    delta_y = y2 - y1;
    if (delta_x < 0) {
        delta_x = -delta_x;
        x_dir = -1;
    } else
        x_dir = 1;
    if (delta_y < 0) {
        delta_y = -delta_y;
        y_dir = -1;
    } else
        y_dir = 1;
    num_steps = 0;
    x = x1;
    y = y1;
    if (delta_x < delta_y) {
        /* mostly vertical: x moves on each carry out of fraction */
        fraction = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, delta_x
        asm mov ax, 0
        asm mov bx, delta_y
        asm div bx
        slope = _AX;
        if (x_dir == 1) {
            for (; num_steps < delta_y; num_steps++) {
                y += y_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l1
                x++;
            l1:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        } else {
            for (; num_steps < delta_y; num_steps++) {
                y += y_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l2
                x--;
            l2:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        }
    } else if (delta_y < delta_x) {
        /* mostly horizontal: y moves on each carry out of fraction */
        fraction = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, delta_y
        asm mov ax, 0
        asm mov bx, delta_x
        asm div bx
        slope = _AX;
        if (y_dir == 1) {
            for (; num_steps < delta_x; num_steps++) {
                x += x_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l3
                y++;
            l3:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        } else {
            for (; num_steps < delta_x; num_steps++) {
                x += x_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l4
                y--;
            l4:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        }
    } else {
        /* diagonal */
        for (; num_steps < delta_y; num_steps++) {
            y += y_dir;
            x += x_dir;
            path_xs[num_steps] = x;
            path_ys[num_steps] = y;
        }
    }
    return num_steps;
}

/* As Get_Line_Path, but going the shorter way round a map that wraps east-west every width
   squares (60 overland), with the x values brought back into 0..width-1. */
int far Get_Wrapped_Line_Path(int x1, int y1, int x2, int y2, signed char *path_xs, signed char *path_ys, int width)
{
    int num_steps;
    int i;
    int delta_x;
    int delta_y;
    int x_dir;
    int y_dir;
    int x;
    int y;
    int slope;
    int fraction;

    /* aim at the copy of (x2, y2) beyond the wrap if that one is nearer;
       x2 = x2 - width here and path_xs[i] = path_xs[i] + width below, not -= or +=, for the bytes */
    if (abs(width - x2 + x1) < abs(x2 - x1))
        x2 = x2 - width;
    if (abs(width - x1 + x2) < abs(x2 - x1))
        x2 = x2 + width;
    delta_x = x2 - x1;
    delta_y = y2 - y1;
    if (delta_x < 0) {
        delta_x = -delta_x;
        x_dir = -1;
    } else
        x_dir = 1;
    if (delta_y < 0) {
        delta_y = -delta_y;
        y_dir = -1;
    } else
        y_dir = 1;
    num_steps = 0;
    x = x1;
    y = y1;
    if (delta_x < delta_y) {
        /* mostly vertical: x moves on each carry out of fraction */
        fraction = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, delta_x
        asm mov ax, 0
        asm mov bx, delta_y
        asm div bx
        slope = _AX;
        if (x_dir == 1) {
            for (; num_steps < delta_y; num_steps++) {
                y += y_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l1
                x++;
            l1:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        } else {
            for (; num_steps < delta_y; num_steps++) {
                y += y_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l2
                x--;
            l2:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        }
    } else if (delta_y < delta_x) {
        /* mostly horizontal: y moves on each carry out of fraction */
        fraction = 0x8000;
        /* Assembly: a fixed-point step, its 32-by-16 divide (ASSEMBLY.md). */
        asm mov dx, delta_y
        asm mov ax, 0
        asm mov bx, delta_x
        asm div bx
        slope = _AX;
        if (y_dir == 1) {
            for (; num_steps < delta_x; num_steps++) {
                x += x_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l3
                y++;
            l3:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        } else {
            for (; num_steps < delta_x; num_steps++) {
                x += x_dir;
                /* Assembly: a fixed-point step, its carry (ASSEMBLY.md). */
                asm mov ax, fraction
                asm add ax, slope
                asm jae l4
                y--;
            l4:
                fraction = _AX;
                path_xs[num_steps] = x;
                path_ys[num_steps] = y;
            }
        }
    } else {
        /* diagonal */
        for (; num_steps < delta_y; num_steps++) {
            y += y_dir;
            x += x_dir;
            path_xs[num_steps] = x;
            path_ys[num_steps] = y;
        }
    }
    for (i = 0; i < num_steps; i++) {
        if (path_xs[i] < 0)
            path_xs[i] = path_xs[i] + width;
    }
    for (i = 0; i < num_steps; i++) {
        if (path_xs[i] >= width)
            path_xs[i] = path_xs[i] - width;
    }
    return num_steps;
}

