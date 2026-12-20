/*
   FUN_69AFD evaluates a player's relationship and may trigger an event.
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
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_69FAF(void)
{
    __emit__(0, 0, 0, 0);
}

void far FUN_69FB8(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6A0CA(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

