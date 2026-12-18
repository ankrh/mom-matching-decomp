/*
 * FUN_886A0: sets the f_54 order of each active g_922A unit of a player from the strength
 *   and count of its own and the opposing units and the player's mode (FUN_9EAAF).
 * FUN_89448: insertion-sorts a list of g_922A unit indices by their f_07 value, ascending.
 * FUN_89505: picks a unit's move destination: its own square if its f_54 order is 0x65/0x67,
 *   else the furthest step toward its f_43 target along the FUN_DBC80 path that f_07 reaches.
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
