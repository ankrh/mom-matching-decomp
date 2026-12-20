/*
   FUN_69AFD evaluates a player's relationship and may trigger an event.
   FUN_69CE8 adjusts relationship values and clears per-player temporary state.
   FUN_69FAF returns zero.
   FUN_6A0CA returns a randomized signed percentage difference between two players' values.
 */
#include "MOM.H"
void far FUN_695A0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_69AFD(int player)
{
    int score;
    int bonus = 0;
    int roll;

    if (g_9ECA[g_BD8C].f_128[player] != 1 || g_9ECA[0].f_15E[player] == 0) {
        g_9ECA[0].f_16A[player] = 0;
        return 0;
    }
    score = g_9ECA[0].f_1A0[player] + g_9ECA[0].f_152[player] + bonus +
        g_1FC8[g_9ECA[player].f_18];
    if (g_9ECA[0].f_158[player] < 3) {
        if (g_9ECA[0].f_152[player] <= -75) {
            FUN_6652C(player, 0);
            g_9ECA[0].f_16A[player] = 39;
        } else {
            roll = score - FUN_0FFA8(100) + g_9ECA[0].f_12E[player];
            if (roll <= -100) {
                if (g_9ECA[0].f_24E[player] > 0) {
                    g_9ECA[0].f_24E[player] = g_9ECA[0].f_24E[player] + 1;
                    if (g_9ECA[0].f_24E[player] > 2 || g_9ECA[0].f_158[player] == 0) {
                        if (FUN_0FFA8(100) < -(g_9ECA[0].f_15E[player] + g_1FC8[g_9ECA[player].f_18] / 2)) {
                            FUN_6652C(player, 0);
                            g_9ECA[0].f_16A[player] = 39;
                            g_9ECA[0].f_24E[player] = 1;
                        }
                    } else {
                        FUN_66736(player, 0);
                    }
                } else {
                    g_9ECA[0].f_24E[player] = 1;
                }
            }
        }
    } else {
        roll = score + FUN_0FFA8(100) + g_9ECA[0].f_13A[player];
        if (roll >= 50 && FUN_0FFA8(8) == 1) {
            g_9ECA[0].f_16A[player] = 49;
            if (FUN_0FFA8(100) <= g_9ECA[player].f_360 * 30 / g_9ECA[0].f_360) {
                if (FUN_0FFA8(4) > 1)
                    g_9ECA[0].f_21E[player] = ((g_9ECA[player].f_360 / (FUN_0FFA8(3) + 1) + g_BD90) / 25) * 25;
                else {
                    FUN_66A49(player, 0, 0);
                    if (g_C3C2 > 0)
                        g_9ECA[0].f_1BE[player] = g_C3B8[0];
                }
            }
        }
    }
}

void far FUN_69CE8(void)
{
    int value;
    int k;
    register int j, i;

    for (i = 0; i < g_BD9C; i++) {
        for (j = 1; j < g_BD9C; j++) {
            if (j == i) continue;
            value = g_9ECA[i].f_16A[j];
            if (g_9ECA[i].f_158[j] == 4) continue;
            if (g_9ECA[i].f_12E[j] < 0) g_9ECA[i].f_12E[j] += FUN_0FFA8(5);
            if (g_9ECA[i].f_12E[j] < 50) g_9ECA[i].f_12E[j] += FUN_0FFA8(5);
            if (g_9ECA[i].f_146[j] < 0) g_9ECA[i].f_146[j] += FUN_0FFA8(5);
            if (g_9ECA[i].f_146[j] < 50) g_9ECA[i].f_146[j] += FUN_0FFA8(5);
            if (g_9ECA[i].f_13A[j] < 0) g_9ECA[i].f_13A[j] += FUN_0FFA8(5);
            if (g_9ECA[i].f_13A[j] < 50) g_9ECA[i].f_13A[j] += FUN_0FFA8(5);
            if (g_9ECA[i].f_13A[j] < -200) g_9ECA[i].f_13A[j] = -200;
            if (g_9ECA[i].f_13A[j] > 200) g_9ECA[i].f_13A[j] = 200;
        }
    }
    for (k = 0; k < g_BD9C; k++) {
        for (j = 0; j < g_BD9C; j++) {
            g_9ECA[j].f_15E[k] = 0;
            g_9ECA[j].f_16A[k] = 0;
            if (g_9ECA[j].f_248[k] != 0) {
                g_9ECA[j].f_194[k] = 0;
                g_9ECA[j].f_248[k] = 0;
            }
            g_9ECA[j].f_218[k] = 0;
            g_9ECA[j].f_1BE[k] = 0;
            g_9ECA[j].f_1C4[k] = 0;
            g_9ECA[j].f_21E[k] = 0;
        }
    }
}

int far FUN_69FAF(void)
{
    return 0;
}

void far FUN_69FB8(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_6A0CA(int a, int b)
{
    long x, y, difference;
    register int value;

    x = g_9ECA[a].f_360;
    y = g_9ECA[b].f_360;
    if (y > 3250000L) y = 3250000L;
    if (y == 0) y = 1;
    difference = 100L * (x - y) / y;
    if (difference > 300) difference = 300;
    if (difference < -300) difference = -300;
    value = difference;
    if (value == 0) return 0;
    else if (value < 0) return -FUN_0FFA8(-value);
    else return FUN_0FFA8(value);
}

