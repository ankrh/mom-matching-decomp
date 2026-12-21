/*
 * FUN_687F0: for each other player i whose f_188[i] is 0 and f_128[i] is 1, the current player (g_BD8C) sets f_188[i] to 1 and clears f_158 both ways.
 * FUN_6885B: unless the current player's f_52 is 214, updates player 0's f_16A mood toward each other active player (from f_158, f_188, f_248, relation score and FUN_0FFA8 rolls, calling FUN_69AFD, FUN_695A0 or FUN_6903C), then calls FUN_68A41(0, i) and FUN_6911D(i, 0) while it stays 0.
 * FUN_68A41: evaluates relations between two players and may trigger diplomatic actions based on their status, relative strength and random rolls.
 * FUN_68EE4: when g_9ECA[a].f_158[b] is 1 or 2 (returns 0 if g_BD96 < 2), on a FUN_0FFA8 roll (or b's f_1A of 4) calls FUN_65F71(-10000, a, b, 30, 0, 0) and FUN_66736(b, a) and caps f_152 both ways at 30; otherwise, if f_4B0[b] < 1, calls FUN_65F71 with 39 (f_152[b] < 0) or 41, then FUN_6652C(b, a).
 * FUN_6903C: may select the last player meeting relationship conditions for player 0's f_22A, then clears f_16A for the given player.
 * FUN_690DF: unless the current player's f_52 is 214, processes and clears player 0's f_16A flags for each other player.
 * FUN_6911D(a, b): unless g_9ECA[b].f_158[a] is 3 (returns 0), finds a unit of a within distance 3 of an eligible city of b; if found, by f_158 1/2 steps f_254[a] 0->1->2->0 with FUN_65F71 calls (73, then 5 plus FUN_66736 both ways), otherwise clears f_254 and on a 5-in-100 roll calls FUN_65F71 with 73 or 0; with no unit clears f_254.
 * FUN_6942A: decrements each player's f_4B0 for every other player, clamping negative values to zero.
 * FUN_6948F: increases each player's f_12E, f_146 and f_13A values for every other player by 10 when below 100.
 */
#include "MOM.H"
void far FUN_687F0(void)
{
    int i;

    for (i = 1; i < g_BD9C; i++) {
        if (g_9ECA[g_BD8C].f_188[i] == 0 && g_9ECA[g_BD8C].f_128[i] == 1) {
            g_9ECA[g_BD8C].f_188[i] = 1;
            g_9ECA[g_BD8C].f_158[i] = 0;
            g_9ECA[i].f_158[g_BD8C] = 0;
        }
    }
}

int far FUN_6885B(void)
{
    int t, v;
    register int i;
    register int chance;

    if (g_9ECA[g_BD8C].f_52 == 214) return 0;
    FUN_65C47();
    for (i = 1; i < g_BD9C; i++) {
        if (g_9CC8[i].f_03 == 0) {
            g_9ECA[0].f_16A[i] = 0;
            continue;
        }
        if (g_9ECA[0].f_158[i] == 4) {
            g_9ECA[0].f_16A[i] = 0;
        } else if (g_9ECA[0].f_188[i] == 1) {
            g_9ECA[0].f_188[i] = 2;
            g_9ECA[0].f_16A[i] = g_9ECA[i].f_18 + 15;
        } else if (g_9ECA[0].f_248[i] != 0) {
            g_9ECA[0].f_16A[i] = 2;
        } else if (g_9ECA[0].f_16A[i] == 39 || g_9ECA[0].f_16A[i] == 30 ||
                   g_9ECA[0].f_16A[i] == 40 || g_9ECA[0].f_16A[i] == 41) {
        } else {
            g_C3FE = i;
            t = FUN_65BFA();
            v = g_9ECA[0].f_1A0[g_C3FE] + g_9ECA[0].f_152[g_C3FE] + t + g_1FC8[g_9ECA[g_C3FE].f_18];
            if (v + g_9ECA[0].f_152[g_C3FE] >= -100) {
                g_9ECA[0].f_16A[i] = 0;
            } else {
                chance = g_9ECA[0].f_15E[i] * 2;
                if (g_9ECA[0].f_15E[i] < 0) {
                    if (g_9ECA[0].f_24E[i] > 0 || FUN_0FFA8(75) < abs(chance)) {
                        FUN_69AFD(i);
                    } else {
                        g_9ECA[0].f_16A[i] = 0;
                    }
                } else if (g_9ECA[0].f_158[i] == 3 && FUN_0FFA8(100) + 30 < g_9ECA[0].f_13A[i]) {
                    FUN_69AFD(i);
                } else {
                    if (g_9ECA[0].f_24E[i] == 0) chance += 3;
                    if (FUN_0FFA8(100) < chance && FUN_0FFA8(4) == 1) {
                        if (g_9ECA[0].f_24E[i] > 0) {
                            g_9ECA[0].f_24E[i] = 0;
                        } else {
                            FUN_695A0(0, i);
                        }
                    } else {
                        FUN_6903C(i);
                    }
                }
            }
        }
        if (g_9ECA[0].f_16A[i] == 0) FUN_68A41(0, i);
        if (g_9ECA[0].f_16A[i] == 0) FUN_6911D(i, 0);
    }
}

int far FUN_68A41(int a, int b)
{
    int score, count, i, j, modifier;
    long x, y;
    if (g_4C44) {
        for (i = 1; i < g_BD9C; i++)
            for (j = 1; j < g_BD9C; j++)
                if (i != j) g_9ECA[i].f_158[j] = 2;
        return 0;
    }
    if (a == g_BD8C && g_BD90 < 100) return 0;
    if (g_9ECA[a].f_158[b] >= 3) return 0;
    if (!(g_9ECA[a].f_158[b] < 3 && g_9ECA[a].f_128[b] == 1 && g_9CC8[a].f_03 != 0)) return 0;
    if (g_9ECA[b].f_18 == 3 && FUN_0FFA8(300) <= g_BD96 && (a != 0 || g_9ECA[a].f_4B0[b] < 1)) {
        g_9ECA[a].f_16A[b] = 40;
        g_9ECA[a].f_15E[b] = 2000;
        FUN_6652C(b, a);
    } else {
        if (FUN_0FFA8(20) == 1 && (g_9ECA[b].f_1A == 1 || g_9ECA[b].f_1A == 4) && g_9ECA[b].f_18 != 4 && (a != 0 || g_9ECA[a].f_4B0[b] < 1)) {
            x = 0; x = 0;
            FUN_650B2(a, b, &x, &y);
            if (y > x) {
                if (x > 0) modifier = -(int)(100L * y / x) - 50;
                else modifier = -100;
            } else {
                if (y > 0) modifier = (int)(100L * x / y) - 50;
                else modifier = 100;
            }
            score = g_9ECA[a].f_152[b] + modifier + g_1FC8[g_9ECA[b].f_18] + g_9ECA[a].f_1A0[b];
            if (score <= -150) FUN_68EE4(a, b);
        }
        if (FUN_0FFA8(20) == 1 && (a != 0 || g_9ECA[a].f_4B0[b] < 1)) {
            x = 0; x = 0;
            FUN_650B2(a, b, &x, &y);
            if (y > x) {
                if (x > 0) modifier = -(int)(100L * y / x) - 50;
                else modifier = -100;
            } else {
                if (y > 0) modifier = (int)(100L * x / y) - 50;
                else modifier = 100;
            }
            score = g_9ECA[a].f_152[b] + modifier + g_1FC8[g_9ECA[b].f_18] + g_9ECA[a].f_1A0[b];
            if (score <= -150) FUN_68EE4(a, b);
        }
    }
    for (i = 1; i < g_BD9C; i++) {
        if (g_9ECA[0].f_158[i] == 3 && g_9ECA[b].f_158[i] == 2 && g_9ECA[a].f_4B0[b] < 1 && FUN_0FFA8(10) == 1 && g_9ECA[b].f_158[a] != 2) FUN_68EE4(a, b);
    }
    if (g_BD96 < 2) return 0;
    count = 0;
    for (i = 1; i < g_BD9C; i++) if (g_9ECA[0].f_158[i] >= 3) count++;
    if (count >= g_BD96) return 0;
    if (g_9ECA[a].f_152[b] < -30 && g_9ECA[a].f_4B0[b] < 1) {
        score = -g_9ECA[a].f_152[b] / 10;
        if (FUN_0FFA8(15) <= score) FUN_68EE4(a, b);
    }
}

int far FUN_68EE4(int a, int b)
{
    if (g_9ECA[a].f_158[b] == 2 || g_9ECA[a].f_158[b] == 1) {
        if (g_BD96 < 2) return 0;
        if ((g_9ECA[a].f_158[b] == 2 &&
             (FUN_0FFA8(4) == 1 || (FUN_0FFA8(2) == 1 && g_9ECA[b].f_1A == 4))) ||
            (g_9ECA[a].f_158[b] == 1 &&
             (FUN_0FFA8(2) == 1 || g_9ECA[b].f_1A == 4))) {
            FUN_65F71(-10000, a, b, 30, 0, 0);
            FUN_66736(b, a);
            if (g_9ECA[a].f_152[b] > 30) {
                g_9ECA[a].f_152[b] = 30;
                g_9ECA[b].f_152[a] = 30;
            }
        }
    } else if (g_9ECA[a].f_4B0[b] < 1) {
        if (g_9ECA[a].f_152[b] < 0) {
            FUN_65F71(-10000, a, b, 39, 0, 0);
        } else {
            FUN_65F71(-10000, a, b, 41, 0, 0);
        }
        FUN_6652C(b, a);
    }
}

void far FUN_6903C(register int player)
{
    volatile int a;
    volatile int b;
    int found;
    register int i;
    a = 0;
    b = player;
    if (g_9ECA[a].f_158[b] == 2 && FUN_0FFA8(10) == 1) {
        found = -1;
        for (i = 0; i < g_BD9C; i++) {
            if (i != a && i != b && g_9ECA[i].f_158[b] == 3 &&
                g_9ECA[a].f_128[i] == 1 && g_9ECA[a].f_158[i] != 3)
                found = i;
        }
        g_9ECA[0].f_22A[b] = found;
    } else {
    }
    g_9ECA[0].f_16A[player] = 0;
}

int far FUN_690DF(void)
{
    int i;
    if (g_9ECA[g_BD8C].f_52 == 214) return 0;
    for (i = 1; i < g_BD9C; i++) {
        if (g_9ECA[0].f_16A[i]) {
            g_C3FE = i;
            FUN_67690();
        }
        g_9ECA[0].f_16A[i] = 0;
    }
}

int far FUN_6911D(int a, int b)
{
    int i, k, dist, found, unit, roll;
    if (g_9ECA[b].f_158[a] == 3) return 0;
    unit = -1;
    found = 0;
    for (i = 0; i < g_BD92 && !found; i++) {
        if (unit_list[i].owner != b) continue;
        if (unit_list[i].owner == -1) continue;
        if (unit_list[i].owner == 5) continue;
        if (unit_types[unit_list[i].unit_type].abilities & 0x20) continue;
        if (unit_types[unit_list[i].unit_type].construction >= 1) continue;
        for (k = 0; k < g_BD94 && !found; k++) {
            if (g_9CBC[k].f_12 != a) continue;
            if (unit_list[i].plane == g_9CBC[k].f_11 || unit_list[i].in_tower == 1) {
                dist = FUN_10A48(unit_list[i].x, unit_list[i].y, g_9CBC[k].f_0F, g_9CBC[k].f_10, 60);
                if (dist < 3) {
                    unit = k;
                    found = 1;
                }
            }
        }
    }
    if (unit != -1) {
        if (g_9ECA[b].f_158[a] == 2 || g_9ECA[b].f_158[a] == 1) {
            if (g_9ECA[b].f_254[a] == 0) {
                roll = FUN_0FFA8(5);
                FUN_65F71(-roll, b, a, 0x49, unit, 0);
                g_9ECA[b].f_254[a] = 1;
            } else if (g_9ECA[b].f_254[a] == 1) {
                g_9ECA[b].f_254[a] = 2;
            } else {
                g_9ECA[b].f_254[a] = 0;
                FUN_65F71(-5, b, a, 5, unit, 0);
                FUN_66736(a, b);
                FUN_66736(b, a);
            }
        } else {
            g_9ECA[b].f_254[a] = 0;
            if (FUN_0FFA8(100) < 6) {
                roll = FUN_0FFA8(5);
                if (FUN_0FFA8(5) == 1)
                    FUN_65F71(-roll, b, a, 0x49, unit, 0);
                else
                    FUN_65F71(-roll, b, a, 0, unit, 0);
            }
        }
    } else {
        g_9ECA[b].f_254[a] = 0;
    }
}

void far FUN_6942A(void)
{
    register int i, j;
    for (i = 0; i < g_BD9C; i++) {
        for (j = 0; j < g_BD9C; j++) {
            if (i != j) {
                g_9ECA[i].f_4B0[j] = g_9ECA[i].f_4B0[j] - 1;
                if (g_9ECA[i].f_4B0[j] < 0)
                    g_9ECA[i].f_4B0[j] = 0;
            }
        }
    }
}

void far FUN_6948F(void)
{
    register int i, j;
    for (i = 0; i < g_BD9C; i++) {
        for (j = 0; j < g_BD9C; j++) {
            if (i != j) {
                if (g_9ECA[i].f_12E[j] < 100)
                    g_9ECA[i].f_12E[j] += 10;
                if (g_9ECA[i].f_146[j] < 100)
                    g_9ECA[i].f_146[j] += 10;
                if (g_9ECA[i].f_13A[j] < 100)
                    g_9ECA[i].f_13A[j] += 10;
            }
        }
    }
}

