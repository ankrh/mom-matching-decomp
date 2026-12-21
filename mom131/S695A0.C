/*
   FUN_695A0 rolls a player's diplomatic offer to another (pact, alliance or a spell trade priced by relations), sets its reply code and may add a gold or spell tribute.
   FUN_69AFD evaluates a player's relationship and may trigger an event.
   FUN_69CE8 adjusts relationship values and clears per-player temporary state.
   FUN_69FAF returns zero.
   FUN_69FB8 returns a randomized signed percentage difference between two players' army strengths.
   FUN_6A0CA returns a randomized signed percentage difference between two players' values.
 */
#include "MOM.H"
int far FUN_695A0(int a, int player)
{
    int result, score, roll, other, amount, factor, found, threshold, bonus, adjustment;
    register int i, p = player;

    if ((g_9ECA[g_BD8C].f_128[p] == 0 || g_9ECA[p].f_128[g_BD8C] == 0) &&
        (g_9ECA[0].f_15E[0] == 0 || g_9ECA[0].f_158[p] >= 3 || FUN_69FAF(p) == 1)) {
        g_9ECA[0].f_16A[p] = 0;
        return 0;
    }
    if (g_9ECA[a].f_16A[p] != 0 && FUN_0FFA8(2) == 1) return 0;
    result = 0;
    bonus = 0;
    score = g_9ECA[a].f_1A0[p] + g_9ECA[a].f_152[p] + bonus + g_1FC8[g_9ECA[p].f_18];
    if (g_9ECA[a].f_158[p] == 0 && g_9ECA[a].f_152[p] > 15) {
        roll = score + FUN_0FFA8(100) + g_9ECA[a].f_12E[p];
        if (roll >= 50) result = 1;
    }
    if ((g_9ECA[a].f_158[p] == 1 || result == 1) && g_9ECA[a].f_152[p] > 50) {
        roll = score + FUN_0FFA8(100) + g_9ECA[a].f_12E[p];
        if (roll >= 100) result = 2;
    }
    if (result == 0) {
        other = 0;
        for (i = 1; i < g_BD9C; i++)
            if (i != p && g_9ECA[p].f_158[i] >= 3 && g_9ECA[g_BD8C].f_128[i] != 1) other = i;
        if (other != 0 && FUN_0FFA8(10) == 1 && g_9ECA[a].f_194[p] == 0) {
            FUN_66A49(p, 0, 0);
            amount = 0;
            if (g_C3C2 == 0) amount = (FUN_0FFA8(3) + 1) * g_BD90 / 50 * 50;
        }
    }
    if (result == 0) {
        roll = score + FUN_0FFA8(100);
        if (roll >= 25) {
            bonus = 0;
            adjustment = g_9ECA[a].f_146[p];
            if (adjustment > 0) adjustment = adjustment / 5;
            if (adjustment > 30) adjustment = 30;
            if (g_9ECA[p].f_158[a] == 2) adjustment += 25;
            score = g_9ECA[a].f_1A0[p] + g_9ECA[a].f_152[p] / 2 + bonus + g_1FC8[g_9ECA[p].f_18] + adjustment - 125;
            roll = score + FUN_0FFA8(100) + adjustment - 125;
            factor = roll < 0 ? FUN_02CC8(roll) + 100 : 20000 / (roll + 200);
            if (factor < 50) factor = 50;
            FUN_66A49(0, p, 0);
            if (g_C3C2 > 0) {
                g_C3A3[0] = g_C3B8[0];
                g_C399[0] = (long)g_C3AE[0] * 100 / factor;
                threshold = g_C399[0];
                FUN_66A49(p, 0, threshold);
                found = 0;
                for (i = 0; i < g_C3C2; i++) if (g_C3AE[i] <= g_C399[0]) found = 1;
                if (found != 0) result = 5;
            }
        }
    }
    if (result == 0 && g_9ECA[0].f_152[p] > 0 && g_9ECA[p].f_360 < g_9ECA[0].f_360 && g_9ECA[0].f_158[p] == 0) result = 1;
    switch (result) {
    case 1: g_9ECA[0].f_16A[p] = 45; break;
    case 2: g_9ECA[0].f_16A[p] = 46; break;
    case 5:
        if (g_C3C2 > 0) {
            g_9ECA[0].f_218[p] = 0;
            for (i = 0; i < g_C3C2 && i < 6; i++) {
                if (g_C3AE[i] <= g_C399[0]) {
                    g_9ECA[0].f_1D0[p][g_9ECA[0].f_218[p]] = g_C3B8[i];
                    g_9ECA[0].f_218[p] = g_9ECA[0].f_218[p] + 1;
                }
            }
            if (g_9ECA[0].f_218[p] > 0) {
                g_9ECA[0].f_16A[p] = 48;
                g_9ECA[0].f_1C4[p] = g_C3A3[0];
            }
            g_9ECA[p].f_146[0] = 0;
            g_9ECA[0].f_146[p] = 0;
        }
        break;
    }
    if (g_9ECA[p].f_360 != 0 && (result == 1 || result == 2) && g_9ECA[p].f_18 > 1 &&
        FUN_0FFA8(100) <= g_9ECA[0].f_360 * 30 / g_9ECA[p].f_360 && FUN_0FFA8(8) == 1) {
        if (FUN_0FFA8(4) > 1)
            g_9ECA[0].f_21E[p] = ((g_9ECA[p].f_360 / (FUN_0FFA8(3) + 1) + g_BD90) / 25) * 25;
        else {
            FUN_66A49(p, 0, 0);
            if (g_C3C2 > 0) g_9ECA[0].f_1BE[p] = g_C3B8[0];
        }
    }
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

int far FUN_69FB8(int a, int b)
{
    long x, y, difference;
    register int value;

    x = g_9ECA[a].f_35E;
    y = g_9ECA[b].f_35E;
    if (x > 3250000L) x = 3250000L;
    if (x == 0) x = 1;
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

