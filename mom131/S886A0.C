/*
 * FUN_886A0: sets the f_54 order of each active g_922A unit of a player from the strength
 *   and count of its own and the opposing units and the player's mode (FUN_9EAAF).
 * FUN_889E4: carries out a unit's f_54 order: moves (FUN_8A6F6) and/or attacks (FUN_9AD04) its
 *   f_43 target while f_07 lasts, retargeting (FUN_89AED) when the target dies, or casts a special.
 * FUN_89448: insertion-sorts a list of g_922A unit indices by their f_07 value, ascending.
 * FUN_89505: picks a unit's move destination: its own square if its f_54 order is 0x65/0x67,
 *   else the furthest step toward its f_43 target along the FUN_DBC80 path that f_07 reaches.
 * FUN_8972C: runs a player's turn: sets g_C8B4 flags, orders units (FUN_886A0), then targets
 *   (FUN_89AED) and acts (FUN_889E4) with each ready unit, then again with its g_9EC2 f_06 units.
 * FUN_89AED: sets a unit's f_54 order and f_43 target via FUN_89ED6, then retargets to a
 *   nearer (FUN_9B50C) enemy of the same kind or to an earlier ally's target of the same kind.
 * FUN_89ED6: picks a unit's action: a special order (0x68-0x6E) from its f_18/f_1A abilities
 *   via FUN_80330, else the opposing unit with the best FUN_9B590 score (ties by f_0D*f_10-f_39).
 * FUN_8A6F6: moves a unit via FUN_8A90D, first (for player g_C586, if the destination is blocked
 *   or there is no target) to the nearest reachable square of x 5-8, y 10-13 by FUN_DBC80 path.
 * FUN_8A90D: moves a unit step by step along the FUN_DBC80 path while its f_07 lasts, animating
 *   each step, attacking (FUN_9AD04) the target if it reaches it; returns 0 if there is no path.
 */
#include "MOM.H"

/* word alignment: the switch table of FUN_886A0 is preceded by a pad byte */
#pragma option -a

int far FUN_886A0(int player)
{
    int own;
    int other;
    int mode;
    int diff;
    int idle_count;
    int own_count;
    int other_count;
    int threshold;
    int i;

    own = 0;
    other = 0;
    own_count = 0;
    other_count = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0) {
            if (g_922A[i].f_35 == player) {
                if (FUN_9BB03(i))
                    g_922A[i].f_54 = 0x65;
                else
                    g_922A[i].f_54 = 0x64;
                own_count += FUN_BB9DF(i);
                own += g_922A[i].f_40 / 4;
            } else {
                other_count += FUN_BB9DF(i);
                other += g_922A[i].f_40 / 4;
            }
        }
    }
    own += FUN_9E4E0(player);
    if (player == g_C586)
        other += FUN_9E4E0(g_C584);
    else
        other += FUN_9E4E0(g_C586);
    if (own_count == 0 || other_count == 0)
        return 0;
    mode = FUN_9EAAF(player);
    diff = own - other;
    idle_count = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player && g_922A[i].f_54 == 0x64)
            idle_count += FUN_BB9DF(i);
    }
    threshold = FUN_0FFA8(3) - 4;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player)
        switch (mode) {
        case 0:
        case 1:
            if (g_922A[i].f_54 == 0x64 && diff > threshold && own > 0)
                g_922A[i].f_54 = 0x67;
            break;
        case 2:
            if (g_922A[i].f_54 == 0x64 && other_count / idle_count > 2 && diff > threshold && own > 0)
                g_922A[i].f_54 = 0x67;
            if (g_922A[i].f_54 == 0x65 && idle_count != 0 && other_count / idle_count <= 2 && diff >= 0
                && (g_C8B4 == 0 || g_922A[i].f_35 == g_C586))
                g_922A[i].f_54 = 0x66;
            break;
        case 3:
            if (g_922A[i].f_54 == 0x64) {
                if (diff > 0)
                    g_922A[i].f_54 = 0x67;
            } else if (diff < 0)
                g_922A[i].f_54 = 0x66;
            break;
        default:
            if (g_922A[i].f_54 == 0x65 && FUN_0FFA8(2) == 1)
                g_922A[i].f_54 = 0x66;
            break;
        }
    }
}

void far FUN_889E4(int unit, int x, int y)
{
    int moves;
    int result;
    int found;

    if (x == 0 && y == 0) {
        x = g_922A[g_922A[unit].f_43].f_44;
        y = g_922A[g_922A[unit].f_43].f_46;
    }
    FUN_6D18C(unit);
    g_C582 = unit;
    switch (g_922A[unit].f_54) {
    case 0x64:
        if (g_922A[unit].f_00 != 0) {
            if ((g_C8B4 & 1) && g_922A[unit].f_43 == -1) {
                found = 0;
                if (g_922A[unit].f_35 == g_C586 && g_922A[unit].f_43 != -1) {
                    for (moves = 0; moves < g_C588; moves++) {
                        if (g_922A[moves].f_44 == 8 && g_922A[moves].f_46 == 12
                            && g_922A[unit].f_35 != g_922A[moves].f_35 && g_922A[moves].f_34 == 0) {
                            g_922A[unit].f_43 = moves;
                            found = 1;
                        }
                    }
                    if (found == 0)
                        FUN_8A6F6(unit, 8, 12, -666, 8, 12);
                } else
                    FUN_8A6F6(unit, 8, 12, -666, 8, 12);
            } else
                found = 1;
            if (found == 1) {
                moves = 220;
                if (g_922A[unit].f_43 == -1 && g_922A[unit].f_35 == 5 && g_922A[unit].f_35 == g_C586
                    && g_9284 == 1)
                    FUN_8A6F6(unit, 0, 0, -1, 0, 0);
                else {
                    while (g_922A[unit].f_07 < moves && g_922A[unit].f_43 > -1 && g_922A[unit].f_07 > 0
                           && g_922A[unit].f_34 == 0) {
                        moves = g_922A[unit].f_07;
                        if (g_922A[unit].f_43 >= 0)
                            FUN_8A6F6(unit, g_922A[g_922A[unit].f_43].f_44, g_922A[g_922A[unit].f_43].f_46,
                                      g_922A[unit].f_43, x, y);
                        if (g_922A[g_922A[unit].f_43].f_34 != 0)
                            FUN_89AED(unit, 0);
                    }
                }
            }
        }
        g_922A[unit].f_54 = 4;
        break;
    case 0x66:
        if (g_922A[unit].f_43 >= 0) {
            if (FUN_9B50C(unit, g_922A[unit].f_43) != 1) {
                moves = g_922A[unit].f_07;
                g_922A[unit].f_07 = 1;
                FUN_8A6F6(unit, g_922A[g_922A[unit].f_43].f_44, g_922A[g_922A[unit].f_43].f_46,
                          g_922A[unit].f_43, x, y);
                g_922A[unit].f_07 = moves + g_922A[unit].f_07 - 1;
            }
            while (g_922A[unit].f_07 > 0 && g_922A[unit].f_43 > -1) {
                FUN_9AD04(unit, g_922A[unit].f_43, 0, 0);
                if (g_922A[g_922A[unit].f_43].f_34 != 0)
                    FUN_89AED(unit, 0);
            }
        }
        g_922A[unit].f_54 = 4;
        break;
    case 0x67:
        if (g_922A[unit].f_43 >= 0) {
            FUN_8A6F6(unit, g_922A[g_922A[unit].f_43].f_44, g_922A[g_922A[unit].f_43].f_46,
                      g_922A[unit].f_43, x, y);
            if (g_922A[g_922A[unit].f_43].f_34 != 0)
                FUN_89AED(unit, 0);
        }
        g_922A[unit].f_54 = 4;
        break;
    case 0x65:
        if (g_922A[unit].f_43 >= 0) {
            moves = 220;
            while (g_922A[unit].f_07 < moves && g_922A[unit].f_43 > -1 && g_922A[unit].f_07 > 0
                   && g_922A[unit].f_34 == 0) {
                moves = g_922A[unit].f_07;
                if (g_922A[unit].f_02 == -1)
                    FUN_8A6F6(unit, g_922A[g_922A[unit].f_43].f_44, g_922A[g_922A[unit].f_43].f_46,
                              g_922A[unit].f_43, x, y);
                else
                    FUN_9AD04(unit, g_922A[unit].f_43, 0, 0);
                if (g_922A[g_922A[unit].f_43].f_34 != 0)
                    FUN_89AED(unit, 0);
            }
        }
        g_922A[unit].f_54 = 4;
        break;
    case 0x68:
        g_922A[unit].f_1A = g_922A[unit].f_1A ^ 4;
        FUN_81DBE(0x68, g_922A[unit].f_43, unit, g_922A[g_922A[unit].f_43].f_44,
                  g_922A[g_922A[unit].f_43].f_46, 0, 1);
        g_922A[unit].f_07 = 0;
        break;
    case 0x69:
        g_922A[unit].f_1A = g_922A[unit].f_1A ^ 2;
        FUN_81DBE(0x60, g_922A[unit].f_43, unit, g_922A[g_922A[unit].f_43].f_44,
                  g_922A[g_922A[unit].f_43].f_46, 0, 1);
        g_922A[unit].f_07 = 0;
        break;
    case 0x6D:
        FUN_87BAA(unit);
        g_922A[unit].f_07 = 0;
        break;
    case 0x6E:
        g_922A[unit].f_1A = g_922A[unit].f_1A ^ 0x10;
        FUN_81DBE(5, g_922A[unit].f_43, unit, g_922A[g_922A[unit].f_43].f_44,
                  g_922A[g_922A[unit].f_43].f_46, 0, 1);
        g_922A[unit].f_07 = 0;
        break;
    case 0x6B:
    case 0x6C:
        result = ((int (far *)(int, int, int, int))FUN_831CB)(unit, g_C480, g_C47E, g_C47C);
        if (result == 1) {
            FUN_89AED(unit, 1);
            if (g_922A[unit].f_43 >= 0) {
                moves = 220;
                while (g_922A[unit].f_07 < moves && g_922A[unit].f_43 > -1 && g_922A[unit].f_07 > 0) {
                    moves = g_922A[unit].f_07;
                    if (g_922A[unit].f_02 == -1)
                        FUN_8A6F6(unit, g_922A[g_922A[unit].f_43].f_44, g_922A[g_922A[unit].f_43].f_46,
                                  g_922A[unit].f_43, x, y);
                    else
                        FUN_9AD04(unit, g_922A[unit].f_43, 0, 0);
                    if (g_922A[g_922A[unit].f_43].f_34 != 0)
                        FUN_89AED(unit, 0);
                }
            }
        } else
            g_922A[unit].f_07 = 0;
        g_922A[unit].f_54 = 4;
        break;
    }
    if (g_922A[unit].f_07 < 0)
        g_922A[unit].f_07 = 0;
}
void far FUN_89448(int *list, int count)
{
    char key;
    int i;
    signed char cur;
    signed char key_val;
    signed char j;

    for (i = 1; i < count; i++) {
        key = list[i];
        j = i - 1;
        cur = g_922A[list[j]].f_07;
        key_val = g_922A[key].f_07;
        while (j > -1 && cur > key_val) {
            list[j + 1] = list[j];
            j--;
            if (j > -1)
                cur = g_922A[list[j]].f_07;
        }
        list[j + 1] = key;
    }
}

int far FUN_89505(int unit, int *x, int *y)
{
    int i;

    if (g_922A[unit].f_54 == 0x67 || g_922A[unit].f_54 == 0x65) {
        *x = g_922A[unit].f_44;
        *y = g_922A[unit].f_46;
        return 0;
    }
    FUN_6CB64(unit);
    for (i = 0; i < g_C588; i++) {
        if (g_922A[unit].f_43 == i)
            g_D148[g_922A[i].f_46 * 21 + g_922A[i].f_44] = 2;
        else if (g_922A[i].f_34 == 0)
            g_D148[g_922A[i].f_46 * 21 + g_922A[i].f_44] = 0xFF;
    }
    for (i = 0; i < g_D152; i++)
        g_D148[g_D14E[i].f_02 * 21 + g_D14E[i].f_00] = 0xFF;
    FUN_DBC80(g_922A[unit].f_44, g_922A[unit].f_46,
              g_922A[g_922A[unit].f_43].f_44, g_922A[g_922A[unit].f_43].f_46);
    for (i = 0; i < g_D142 && (i == 0 || g_922A[unit].f_07 - g_D146[g_D13E[i - 1] * 21 + g_D140[i - 1]] > 0); i++)
        ;
    *x = g_D140[i - 1];
    *y = g_D13E[i - 1];
}

void far FUN_8972C(int player)
{
    int count;
    int x;
    int y;
    int own;
    int other;
    int blockers;
    int list[36];
    int i;

    if (player == 5 && player == g_C586 && g_C8B0 > 3) {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == 5)
                g_922A[i].f_34 = 4;
        }
    }
    own += FUN_9E4E0(player);
    if (player == g_C586)
        other += FUN_9E4E0(g_C584);
    else
        other += FUN_9E4E0(g_C586);
    g_C8B4 = 0;
    if (g_9274->f_1556 == 1)
        g_C8B4 = g_C8B4 | 1;
    if (g_9274->f_1558[4][1] == 1)
        g_C8B4 = g_C8B4 | 4;
    if (g_9274->f_1558[4][0] == 1)
        g_C8B4 = g_C8B4 | 2;
    if (player == g_C584) {
        if (g_C8B2 == 1) {
            blockers = 0;
            if (g_D152 > 0) {
                for (i = 0; i < g_D152; i++) {
                    if (g_D14E[i].f_0A == g_C586)
                        blockers++;
                }
            }
            if (other > 30 && own == 0) {
                g_C8B4 = 0;
                g_C8B2 = 0;
            }
            if (blockers > 0 || g_922E[8] > 0 || g_922E[0x12] > 0
                || (g_922E[0x1A] > 0 && player < g_BD9C)) {
                g_C8B4 = 0;
                g_C8B2 = 0;
            }
        } else
            g_C8B4 = 0;
    }
    g_C972 = -1;
    FUN_886A0(player);
    if (own >= other) {
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_35 == player && g_922A[i].f_34 == 0
                && (g_922A[i].f_54 == 0x64 || g_922A[i].f_54 == 0x67)) {
                list[count] = i;
                count++;
            }
        }
        FUN_89448(list, count);
        FUN_89505(list[(count - 1) / 2], &x, &y);
    } else {
        x = 0;
        y = 0;
    }
    g_C8AE = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 == player && g_922A[i].f_34 == 0 && g_922A[i].f_07 > 0
            && !(g_922A[i].f_22 & 0x40)) {
            FUN_6D18C(i);
            FUN_6D3EE();
            FUN_89AED(i, 0);
            if (g_922A[i].f_35 == g_C584 && g_C8B4 > 0 && FUN_9EFE3(i) == 0)
                FUN_889E4(i, 0, 0);
            else
                FUN_889E4(i, x, y);
        }
        if (g_C972 != -1)
            break;
    }
    if (g_C8B0 != -1)
        g_C8AE = 1;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 == player && g_922A[i].f_34 == 0 && g_922A[i].f_07 > 0
            && g_9EC2[g_922A[i].f_30].f_06 > -1 && !(g_922A[i].f_22 & 0x40)) {
            FUN_6D18C(i);
            FUN_6D3EE();
            FUN_89AED(i, 0);
            FUN_889E4(i, x, y);
        }
        if (g_C972 != -1)
            break;
    }
}
int far FUN_89AED(int unit, int mode)
{
    int target;
    int order;
    int fresh;
    int player;
    int i;

    if (g_922A[unit].f_34 != 0)
        return -1;
    if (mode == 1)
        order = 0x14D;
    else
        order = 0;
    player = g_922A[unit].f_35;
    target = -1;
    fresh = FUN_9BB03(unit);
    target = FUN_89ED6(unit, &order, fresh);
    if (target > -1 && fresh == 1 && g_922A[unit].f_02 / 10 == 2 && (g_922A[target].f_18 & 4)
        && g_922A[unit].f_00 * 3 >= g_922A[unit].f_01 * 2)
        target = -1;
    if (fresh == 1 && target == -1
        && (order == 0 || order == 0x14D || order == 0x65 || order == 0x66)) {
        fresh = 0;
        target = FUN_89ED6(unit, &order, fresh);
        if (order == 0x65 || order == 0x66)
            order = 0x64;
    }
    if (order == 0 || order == 0x14D) {
        if (fresh == 1)
            g_922A[unit].f_54 = 0x65;
        else
            g_922A[unit].f_54 = 0x64;
    } else
        g_922A[unit].f_54 = order;
    if ((g_922A[unit].f_54 == 0x65 || g_922A[unit].f_54 == 0x64)
        && (g_922A[unit].f_35 == g_C584 || g_C8B4 == 0)) {
        if (target > -1 && target < 36) {
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 != 0)
                    continue;
                if (g_922A[i].f_35 == g_922A[unit].f_35)
                    continue;
                if (g_9EC2[g_922A[target].f_30].f_05 == g_9EC2[g_922A[i].f_30].f_05
                    && g_922A[target].f_05 == g_922A[i].f_05
                    && FUN_9B50C(unit, i) < FUN_9B50C(unit, target))
                    target = i;
            }
        }
        if (fresh == 0) {
            for (i = 0; i < unit; i++) {
                if (g_922A[i].f_34 != 0)
                    continue;
                if (g_922A[i].f_35 != g_922A[unit].f_35)
                    continue;
                if (g_9EC2[g_922A[g_922A[i].f_43].f_30].f_05 == g_9EC2[g_922A[target].f_30].f_05
                    && g_922A[g_922A[i].f_43].f_34 == 0
                    && g_922A[g_922A[i].f_43].f_05 == g_922A[target].f_05)
                    target = g_922A[i].f_43;
            }
        }
    }
    g_922A[unit].f_43 = target;
}
int far FUN_89ED6(int unit, int *order, int mode)
{
    int own_val;
    int other_val;
    int best;
    int target;
    int val;
    int done;
    int kind;
    int x;
    int y;
    int i;

    best = -100;
    target = -1;
    done = 0;
    if (g_C972 != -1)
        return -1;
    if ((g_922A[unit].f_18 & 0x1800) && g_C588 < 36 && g_BD92 < 1000) {
        val = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_35 == g_922A[unit].f_35 && g_922A[i].f_34 == 0)
                val++;
        }
        if (val < 9) {
            *order = 0x6D;
            done = 1;
            target = 99;
        }
    }
    if ((g_922A[unit].f_1A & 4) && !done) {
        kind = 0x68;
        target = FUN_80330(kind, g_922A[unit].f_35, &x, &y);
        if (target > -1) {
            best = 30;
            *order = 0x68;
        }
    }
    if ((g_922A[unit].f_1A & 2) && !done) {
        kind = 0x60;
        target = FUN_80330(kind, g_922A[unit].f_35, &x, &y);
        if (target > -1) {
            best = 16 - FUN_9A587(target, 31, 33, 0, 2);
            *order = 0x69;
        }
    }
    if ((g_922A[unit].f_1A & 1) && !done) {
        kind = 0x7D;
        target = FUN_80330(kind, g_922A[unit].f_35, &x, &y);
        if (target > -1) {
            done = 1;
            g_922A[unit].f_1A = g_922A[unit].f_1A ^ 1;
            *order = 0x6A;
        }
    }
    if ((g_922A[unit].f_1A & 0x10) && !done) {
        kind = 5;
        target = FUN_80330(kind, g_922A[unit].f_35, &x, &y);
        if (target > -1) {
            done = 1;
            *order = 0x6E;
        }
    }
    if (g_9EC2[g_922A[unit].f_30].f_06 > -1 && !done) {
        own_val = g_9EC2[g_922A[unit].f_30].f_06;
        val = g_9136[g_9EF8[g_922A[unit].f_35].f_58[own_val].f_00].f_2B;
        if (val > 0 && g_922A[unit].f_41 > 0) {
            kind = val;
            target = FUN_80330(kind, g_922A[unit].f_35, &x, &y);
            if (target > -1) {
                done = 1;
                *order = 0x6B;
            }
        }
    }
    if (g_922A[unit].f_40 > 2 && !done && *order != 0x14D && g_922A[unit].f_01 - 5 <= FUN_0FFA8(15)) {
        *order = 0x6C;
        done = 1;
    }
    if (!done) {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[unit].f_35 == g_922A[i].f_35)
                continue;
            if (g_922A[i].f_34 != 0)
                continue;
            if (mode == 1 && ((g_922A[i].f_3A & 0x8000) || (g_922A[i].f_2C & 0x8000)
                || (g_9EC2[g_922A[i].f_30].f_18 & 0x8000) || (g_922A[i].f_1C & 0x40)))
                continue;
            if (mode == 1 && ((signed char far *)g_9274)[0x1595] > 0 && !(g_922A[unit].f_18 & 8)
                && FUN_9EFE3(unit) == 0 && FUN_9EFE3(i) == 1)
                continue;
            if (FUN_6D74C(i) == 0 && !(g_922A[i].f_44 == 8 && g_922A[i].f_46 == 12))
                continue;
            if (g_9EC2[g_922A[unit].f_30].f_06 > -1 && mode == 0 && g_C8AE != 1) {
                if (g_922A[unit].f_00 < g_922A[i].f_05
                    || g_922A[unit].f_05 < g_922A[i].f_00 * 2 / 3
                    || (g_922A[i].f_02 >= 100 && g_922A[unit].f_05 < g_922A[i].f_01 * 2 / 3))
                    continue;
            }
            if (g_C8B4 > 0 && mode == 0 && FUN_9B50C(unit, i) != 1 && g_922A[unit].f_35 == g_C584
                && FUN_9EFE3(unit) == 1
                && ((g_922A[unit].f_44 == 8 && g_922A[unit].f_46 == 12 && (g_C8B4 & 1))
                    || FUN_9EFE3(i) == 0))
                continue;
            val = FUN_9B590(unit, i, mode);
            if (mode == 1) {
                if (best - 3 <= val && val - 3 <= best && target > -1) {
                    own_val = g_922A[i].f_0D * g_922A[i].f_10 - g_922A[i].f_39;
                    other_val = g_922A[target].f_0D * g_922A[target].f_10 - g_922A[target].f_39;
                    if (own_val < other_val) {
                        if (best < val)
                            best = val;
                        target = i;
                        *order = 0;
                    }
                } else if (best < val) {
                    best = val;
                    target = i;
                    *order = 0;
                }
            } else if (val >= best) {
                if (val == best) {
                    own_val = g_922A[i].f_0D * g_922A[i].f_10 - g_922A[i].f_39;
                    other_val = g_922A[target].f_0D * g_922A[target].f_10 - g_922A[target].f_39;
                    if (own_val > other_val) {
                        best = val;
                        target = i;
                        *order = 0;
                    }
                } else {
                    best = val;
                    target = i;
                    *order = 0;
                }
            }
        }
    }
    return target;
}

void far FUN_8A6F6(int unit, int x, int y, int target, int max_x, int max_y)
{
    int try_x;
    int try_y;
    int best;
    int best_x;
    int best_y;
    int i;

    FUN_6CB64(unit);
    for (i = 0; i < g_C588; i++) {
        if (i != target && g_922A[i].f_34 == 0)
            g_D148[g_922A[i].f_46 * 21 + g_922A[i].f_44] = 0xFF;
    }
    FUN_9E544(unit);
    if (g_922A[unit].f_35 == g_C584 && g_C8B2 == 1
        && (g_9274->f_1558[4][0] > 0 || g_9274->f_1558[4][1] > 0)
        && FUN_9EFE3(unit) == 1)
        FUN_9E81B();
    for (i = 0; i < g_D152; i++)
        g_D148[g_D14E[i].f_02 * 21 + g_D14E[i].f_00] = 0xFF;
    FUN_DBC80(g_922A[unit].f_44, g_922A[unit].f_46, x, y);
    if (((target > -1 && g_D148[y * 21 + x] == 0xFF) || target == -1)
        && g_922A[unit].f_35 == g_C586) {
        best = 999;
        for (try_x = 5; try_x < 9; try_x++) {
            for (try_y = 10; try_y < 14; try_y++) {
                FUN_DBC80(g_922A[unit].f_44, g_922A[unit].f_46, try_x, try_y);
                if (g_D142 > 0 && g_D142 < best) {
                    best_x = try_x;
                    best_y = try_y;
                    best = g_D142;
                }
            }
        }
        if (best < 999)
            FUN_8A90D(unit, best_x, best_y, -1, best_x, best_y);
    }
    FUN_8A90D(unit, x, y, target, max_x, max_y);
}
int far FUN_8A90D(int unit, int x, int y, int target, int max_x, int max_y)
{
    int i;
    int dx;
    int dy;
    int prev_x;
    int prev_y;
    int last_x;
    int last_y;
    int reached;
    int first;
    int ux;
    int uy;
    int min_x;
    int min_y;
    int adx;
    int ady;
    int animate;
    int saved;
    int start;
    int step;
    int n;

    if (g_C432 == 1)
        step = 2;
    else
        step = 1;
    FUN_6CB64(unit);
    for (i = 0; i < g_C588; i++) {
        if (i != target && g_922A[i].f_34 == 0)
            g_D148[g_922A[i].f_46 * 21 + g_922A[i].f_44] = 0xFF;
    }
    FUN_9E544(unit);
    if (g_922A[unit].f_35 == g_C584 && g_C8B2 == 1
        && (g_9274->f_1558[4][0] > 0 || g_9274->f_1558[4][1] > 0)
        && FUN_9EFE3(unit) == 1)
        FUN_9E81B();
    for (i = 0; i < g_D152; i++)
        g_D148[g_D14E[i].f_02 * 21 + g_D14E[i].f_00] = 0xFF;
    FUN_DBC80(g_922A[unit].f_44, g_922A[unit].f_46, x, y);
    if (g_D142 == 0)
        return 0;
    if (g_922A[unit].f_35 != 0)
        g_C8B0 = -1;
    prev_x = g_922A[unit].f_44;
    prev_y = g_922A[unit].f_46;
    g_922A[unit].f_48 = x;
    g_922A[unit].f_4A = y;
    g_7082 = 0;
    g_922A[unit].f_52 = 1;
    ux = g_922A[unit].f_44;
    uy = g_922A[unit].f_46;
    if (target > -1) {
        x = g_922A[target].f_44;
        y = g_922A[target].f_46;
    }
    if (max_x == x && max_y == y) {
        min_x = 0;
        max_x = 21;
        min_y = 0;
        max_y = 22;
    } else {
        adx = FUN_02CC8(ux - x);
        ady = FUN_02CC8(uy - y);
        if (adx < ady) {
            min_x = 0;
            max_x = 21;
            if (uy < y)
                min_y = 0;
            else {
                min_y = max_y;
                max_y = 22;
            }
        }
        if (adx > ady) {
            min_y = 0;
            max_y = 22;
            if (ux < x)
                min_x = 0;
            else {
                min_x = max_x;
                max_x = 21;
            }
        }
        if (adx == ady) {
            if (ux < x)
                min_x = 0;
            else {
                min_x = max_x;
                max_x = 21;
            }
            if (uy < y)
                min_y = 0;
            else {
                min_y = max_y;
                max_y = 22;
            }
        }
    }
    first = 1;
    if (((g_922A[unit].f_3A & 0x8000) || (g_922A[unit].f_2C & 0x8000) || (g_922A[unit].f_1C & 0x40)
            || (g_9EC2[g_922A[unit].f_30].f_18 & 0x8000))
        && g_922A[unit].f_35 != 0) {
        if ((g_922A[unit].f_35 == g_C586 || g_C420 == 1)
            && (g_922A[unit].f_35 == g_C584 || g_C41E == 1))
            animate = 1;
        else
            animate = 0;
    } else
        animate = 1;
    start = 0;
    if ((g_922A[unit].f_16 & 0x10) || (g_922A[unit].f_16 & 0x80)) {
        if (target > -1 && g_D140[g_D142 - 1] == g_922A[target].f_44
            && g_D13E[g_D142 - 1] == g_922A[target].f_46) {
            if (g_D142 > 1)
                start = g_D142 - 2;
        } else
            start = g_D142 - 1;
    }
    for (n = start; n < g_D142
         && (first == 1 || g_922A[unit].f_07 - g_D146[g_D13E[n - 1] * 21 + g_D140[n - 1]] > 0); n++) {
        if ((g_D140[n] > max_x || g_D140[n] < min_x || g_D13E[n] > max_y || g_D13E[n] < min_y)
            && (g_D140[n] != x || g_D13E[n] != y))
            break;
        first = 0;
        g_922A[unit].f_48 = g_D140[n];
        g_922A[unit].f_4A = g_D13E[n];
        reached = 0;
        if (g_922A[unit].f_48 == g_922A[target].f_44 && g_922A[unit].f_4A == g_922A[target].f_46
            && g_922A[target].f_34 == 0)
            reached = 1;
        if (reached == 1) {
            if (g_922A[unit].f_0D <= 0)
                g_922A[unit].f_07 = -2;
            else
                FUN_9AD04(unit, target, 0, 0);
            n--;
            continue;
        }
        if (g_922A[unit].f_35 == g_C584 && g_C8B4 == 1
            && (g_D140[n] < 5 || g_D140[n] > 8 || g_D13E[n] < 10 || g_D13E[n] > 13)
            && FUN_9EFE3(unit) == 1)
            break;
        if (animate == 1) {
            if (!((g_922A[unit].f_16 & 0x10) || (g_922A[unit].f_16 & 0x80))) {
                if (g_BD9E == 1) {
                    FUN_2467B(g_C41A);
                    FUN_07CC2(g_9D20);
                    saved = FUN_9EC30(unit);
                    FUN_07CF0(g_9D20);
                } else
                    saved = -1;
                g_922A[unit].f_4C = 1;
                if (saved != -1)
                    FUN_2467B(saved);
                if (g_BE7E == 1) {
                    for (i = 0; i < 8; i += step) {
                        g_922A[unit].f_4C = g_922A[unit].f_4C + step;
                        FUN_767A0();
                        FUN_06DC3();
                    }
                } else {
                    g_922A[unit].f_4C = 7;
                    FUN_767A0();
                    FUN_06DC3();
                }
                if (g_BD9E == 1)
                    FUN_2467B(g_C41A);
            } else if (g_922A[unit].f_16 & 0x10)
                FUN_AEDF4(unit, g_D140[n], g_D13E[n]);
            else
                FUN_AF07F(unit, g_D140[n], g_D13E[n]);
        }
        g_922A[unit].f_4C = 0;
        g_922A[unit].f_44 = g_D140[n];
        g_922A[unit].f_46 = g_D13E[n];
    }
    g_922A[unit].f_4C = 0;
    g_922A[unit].f_52 = 0;
    if (n > 1) {
        prev_x = g_D140[n - 2];
        prev_y = g_D13E[n - 2];
        last_x = g_D140[n - 1];
        last_y = g_D13E[n - 1];
    } else {
        last_x = x;
        last_y = y;
    }
    dx = last_x - prev_x;
    dy = last_y - prev_y;
    if (n != 0) {
        g_922A[unit].f_44 = g_D140[n - 1];
        g_922A[unit].f_46 = g_D13E[n - 1];
        g_922A[unit].f_48 = last_x + dx;
        g_922A[unit].f_4A = last_y + dy;
    }
    g_922A[unit].f_07 = !((g_922A[unit].f_16 & 0x10) || (g_922A[unit].f_16 & 0x80))
        ? g_922A[unit].f_07 - g_D146[g_922A[unit].f_46 * 21 + g_922A[unit].f_44]
        : g_922A[unit].f_07 - 2;
    return 1;
}




