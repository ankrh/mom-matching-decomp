/*
 * FUN_7E920: allocates g_922A, g_922E (cleared, 30 bytes), g_C8A2, g_C89E, g_C89A and g_C896 from g_998E.
 * FUN_7E9E9: placeholder for the routine after FUN_7E920 (keeps the odd start parity of the routines after it).
 * FUN_7FCBA: takes amount from unit's f_36[] pools and f_39 (capped unless flag), turns any f_39 deficit into f_0D steps, adds FUN_02CC8(rest) / f_13 to f_32, then recomputes via FUN_8EDFD/FUN_8FF09 keeping f_07.
 * FUN_7FF43: returns value * 3 scaled by level: x1/2, x3/5, x7/10, x4/5 for levels 0-3, x(level-2)^2/2 above 3.
 * FUN_7FFC2: returns 0 for level 0, else value * 40 x1/7, x1/3, x2/3 for levels 1-3 or (level-2) * value * 20 above, then applies flag bits: x2 (0x10) or x5/4 (1), +value*60 each for 4/8/0x20/0x80/0x200, x5 (0x40), x5/4 (0x4000).
 * FUN_800CA: like FUN_7FFC2 for level plus a second level term (value * 60 scaled, or (level2-2) * value * 30), with an extra x5/4 for flag 2, then +300 for kind >= 0x67 and +900 more for kind 0x68.
 */
#pragma option -a
#include "MOM.H"

void far FUN_7E920(void)
{
    int i;

    g_922A = (struct s_922A far *)FUN_07F20(FUN_07D1E(g_998E, 0xF9));
    g_922E = (signed char far *)FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
    for (i = 0; i < 30; i++) {
        g_922E[i] = 0;
    }
    g_C8A2 = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 4));
    g_C89E = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
    g_C89A = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
    g_C896 = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
}

void far FUN_7E9E9(void)
{
}
void far FUN_7FCBA(int unit, int amount, int flag)
{
    int rest;
    int total;
    int saved;
    int vals[3];
    int i;

    total = g_922A[unit].f_36[1] + g_922A[unit].f_36[0];
    rest = 0;
    if (!flag && amount > total) {
        amount = total;
    }
    vals[0] = g_922A[unit].f_36[0];
    vals[1] = g_922A[unit].f_36[1];
    vals[2] = g_922A[unit].f_36[2];
    vals[0] -= amount;
    if (vals[0] < 0) {
        vals[1] += vals[0];
        vals[0] = 0;
        if (vals[1] < 0) {
            vals[1] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        g_922A[unit].f_36[i] = vals[i];
    }
    g_922A[unit].f_39 -= amount;
    if (g_922A[unit].f_39 < 0) {
        rest = g_922A[unit].f_39;
        g_922A[unit].f_39 = 0;
        while (rest < 0 && g_922A[unit].f_13 > g_922A[unit].f_0D) {
            g_922A[unit].f_0D++;
            rest += g_922A[unit].f_10;
        }
        if (rest > 0) {
            g_922A[unit].f_39 = rest;
        }
    }
    if (!flag && rest < 0) {
        rest = 0;
    }
    rest = FUN_02CC8(rest);
    if (g_922A[unit].f_13 <= rest) {
        g_922A[unit].f_32 += rest / g_922A[unit].f_13;
    }
    saved = g_922A[unit].f_07;
    FUN_8EDFD(&g_922A[unit]);
    FUN_8FF09(&g_922A[unit]);
    g_922A[unit].f_07 = saved;
}

int far FUN_7FF43(int value, int level)
{
    int result;

    result = value * 3;
    if (level > 3) {
        result *= (level - 2) * (level - 2) / 2;
    } else {
        switch (level) {
        case 0:
            result = result / 2;
            break;
        case 1:
            result = result * 3 / 5;
            break;
        case 2:
            result = result * 7 / 10;
            break;
        case 3:
            result = result * 4 / 5;
            break;
        }
    }
    return result;
}

int far FUN_7FFC2(int level, int value, int flags)
{
    int result;

    result = 0;
    if (level == 0) {
        return 0;
    }
    if (level > 3) {
        result = (level - 2) * value * 20;
    } else {
        result = value * 40;
        switch (level) {
        case 1:
            result /= 7;
            break;
        case 2:
            result /= 3;
            break;
        case 3:
            result = result * 2 / 3;
            break;
        }
    }
    if (flags > 0) {
        if (flags & 0x10) {
            result = result * 2;
        } else if (flags & 1) {
            result = result * 5 / 4;
        }
        if (flags & 4) {
            result += value * 60;
        }
        if (flags & 8) {
            result += value * 60;
        }
        if (flags & 0x20) {
            result += value * 60;
        }
        if (flags & 0x80) {
            result += value * 60;
        }
        if (flags & 0x200) {
            result += value * 60;
        }
        if (flags & 0x40) {
            result = result * 5;
        }
        if (flags & 0x4000) {
            result = result * 5 / 4;
        }
    }
    return result;
}

int far FUN_800CA(int level, int level2, int value, int flags, int kind)
{
    int result;
    int extra;

    if (level == 0) {
        return 0;
    }
    if (level > 3) {
        result = (level - 2) * value * 20;
    } else {
        result = value * 40;
        switch (level) {
        case 0:
            result = 0;
            break;
        case 1:
            result /= 7;
            break;
        case 2:
            result /= 3;
            break;
        case 3:
            result = result * 2 / 3;
            break;
        }
    }
    extra = 0;
    if (level2 > 0) {
        if (level2 > 3) {
            extra = (level2 - 2) * value * 30;
        } else {
            extra = value * 60;
            switch (level2) {
            case 0:
                extra = 0;
                break;
            case 1:
                extra /= 7;
                break;
            case 2:
                extra /= 3;
                break;
            case 3:
                extra = extra * 2 / 3;
                break;
            }
        }
    }
    result += extra;
    if (flags > 0) {
        if (flags & 0x10) {
            result = result * 2;
        } else if (flags & 1) {
            result = result * 5 / 4;
        }
        if (flags & 4) {
            result += value * 60;
        }
        if (flags & 8) {
            result += value * 60;
        }
        if (flags & 0x20) {
            result += value * 60;
        }
        if (flags & 0x80) {
            result += value * 60;
        }
        if (flags & 0x200) {
            result += value * 60;
        }
        if (flags & 0x40) {
            result = result * 5;
        }
        if (flags & 2) {
            result = result * 5 / 4;
        }
        if (flags & 0x4000) {
            result = result * 5 / 4;
        }
    }
    if (kind >= 0x67) {
        result += 300;
        if (kind == 0x68) {
            result += 900;
        }
    }
    return result;
}

