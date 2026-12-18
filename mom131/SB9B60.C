/*
 * FUN_B9B60: picks the best spell for a caster (unit, or wizard 20+): lists what it can afford with FUN_BC1C9 and returns the slot FUN_B9C1D scores highest (0 if none scores above 0).
 * FUN_B9C1D: scores casting spell for player at a level index (an AI choice), by a switch over the spell on the g_922A units, the realm totals and per-level tables, plus FUN_98189 / 2 and FUN_0FFA8(20).
 * FUN_BB9DF: sums FUN_800CA and FUN_7FF43 over fields of the g_922A record of a unit, plus FUN_7FFC2 when FUN_9BB03 holds for it.
 * FUN_BBB4E: for both wizards (g_C586, g_C584) sets g_92AE / g_92AC bits (by g_912C f_17) for affordable spells of certain f_15 kinds or slots 0x49/0x5D, then fills g_92A2 / g_9298 with FUN_BBCCC.
 * FUN_BBCCC: fills five shares (percent of a strength total) from the player's active g_922A units, by figure strength and by ability/enchantment flags.
 * FUN_BC1C9: lists in g_C926 entries the g_912C slots a caster (unit, or wizard 20+) can afford within a cost limit, from its realm row, the g_9EF8 known-spell table or the unit type's g_9232 entries.
 *
 * Word alignment (-a): FUN_B9C1D's jump table has a pad byte that only -a gives, with the
 * routine at an odd offset, as it is behind FUN_B9B60 (0xBD bytes).
 */
#pragma option -a
#include "MOM.H"

int far FUN_B9B60(int unit)
{
    int percent;
    int best;
    int best_slot;
    int i;
    int player;
    int level;
    int list[92];

    player = unit > 19 ? unit - 20 : g_922A[unit].f_35;
    best = 0;
    best_slot = 0;
    if (unit > 19) {
        percent = FUN_84EAD(unit - 20);
    } else {
        percent = 1;
    }
    FUN_BC1C9(unit, list, percent);
    level = FUN_9EAAF(player);
    for (i = 0; i < g_C926; i++) {
        percent = FUN_B9C1D(player, list[i], level);
        if (percent > best) {
            best = percent;
            best_slot = list[i];
        }
    }
    return best_slot;
}
int far FUN_B9C1D(int player, int spell, int level)
{
    int i;
    int count;
    int score;
    int tmp;
    int *realms;
    int flags;
    int bonus;
    int enemies;
    int ret;
    int v10;
    int a1C[6];
    int a28[6];
    int a34[6];
    int a40[6];
    int a4C[6];

    FUN_6D3EE();
    enemies = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 != player && g_922A[i].f_34 == 0) {
            enemies++;
        }
    }
    if (enemies == 0) {
        return -100;
    }
    a1C[0] = 500; a28[0] = -900; a34[0] = -900; a40[0] = -900; a4C[0] = 0;
    a1C[1] = 0; a28[1] = 30; a34[1] = 10; a40[1] = 30; a4C[1] = 10;
    a1C[2] = 10; a28[2] = 20; a34[2] = 20; a40[2] = 35; a4C[2] = 20;
    a1C[3] = 20; a28[3] = 15; a34[3] = 20; a40[3] = 15; a4C[3] = 25;
    a1C[4] = 30; a28[4] = 10; a34[4] = 20; a40[4] = 0; a4C[4] = 10;
    a1C[5] = 40; a28[5] = 0; a34[5] = 10; a40[5] = 0; a4C[5] = -10;
    if (player == g_C586) {
        flags = g_92AC;
        realms = g_9298;
        bonus = g_9294;
        if (g_922E[9] > 0 || g_922E[0x1B] > 0 || g_922E[0x13] > 0) {
            v10 = 500;
        } else {
            v10 = 0;
        }
    } else {
        flags = g_92AE;
        realms = g_92A2;
        bonus = g_9296;
        if (g_922E[8] > 0 || g_922E[0x1A] > 0 || g_922E[0x12] > 0) {
            v10 = 500;
        } else {
            v10 = 0;
        }
    }
    ret = FUN_80330(spell, player, &score, &score);
    if (ret < 0) {
        return -1;
    }
    score = 0;
    switch (spell) {
    case 2:
        score += (realms[0] + realms[2]) / 4;
        if ((flags & 0) || (flags & 2)) {
            score += bonus;
        }
        if (score != 0) {
            score += a28[level];
        } else {
            score -= 100;
        }
        break;
    case 7:
        score += a28[level];
        score += 15;
        break;
    case 13:
        score += a1C[level];
        break;
    case 22:
        score += a1C[level];
        break;
    case 3:
        count = 0;
        if (player == g_C584) {
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                    && (g_922A[i].f_16 & 8) == 0 && (g_922A[i].f_16 & 0x10) == 0
                    && (g_922A[i].f_16 & 0x80) == 0) {
                    count++;
                }
            }
            score += a28[level] * count;
        } else {
            score = -100;
        }
        break;
    case 5:
        score += a40[level];
        count = 0;
        for (i = 0; i < g_C588 && count == 0; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && (g_922A[i].f_16 & 8) != 0) {
                count = 1;
            }
        }
        score += count * 10;
        break;
    case 1:
        count = 0;
        tmp = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && FUN_9BB03(i)) {
                if (g_922A[i].f_35 == player) {
                    count += g_922A[i].f_01 * g_922A[i].f_0D;
                } else {
                    tmp += g_922A[i].f_01 * g_922A[i].f_0D;
                }
            }
        }
        if (count * 2 > tmp * 3) {
            score += 15;
        } else {
            score -= 100;
        }
        break;
    case 35:
        if (level > 1) {
            score += enemies << 2;
        }
        score += a1C[level];
        break;
    case 11:
        if (g_C520 != 6) {
            score += a1C[level];
            if (player == g_C586 && g_9274->f_1556 > 0) {
                score += 20;
            }
        } else {
            score = -100;
        }
        break;
    case 21:
        score += (realms[0] + realms[2]) / 2;
        if ((flags & 0) || (flags & 2)) {
            score += bonus * 2;
        }
        if (score > 0) {
            score += a28[level];
        } else {
            score -= 100;
        }
        break;
    case 24:
        score += a28[level];
        score += 35;
        break;
    case 30:
        if (g_C520 == 6) {
            score -= 100;
        } else {
            score += a4C[level];
        }
        break;
    case 31:
        score += a28[level];
        break;
    case 41:
        count = 0;
        for (i = 0; i < 5; i++) {
            count += realms[i];
        }
        score += count / 4;
        if (flags > 0) {
            score += bonus;
        }
        if (score > 0) {
            score += a28[level];
        } else {
            score -= 100;
        }
        break;
    case 42:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player
                && (g_922A[i].f_22 & (int)0x97FF) > 0) {
                count++;
            }
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && ((long)g_922A[i].f_3A > 0 || (g_922A[i].f_22 & 0x6800) > 0
                    || g_9EC2[g_922A[i].f_30].f_18 > 0)) {
                count++;
            }
        }
        if (count > 0) {
            score += 35;
        } else {
            score -= 100;
        }
        break;
    case 50:
        score += a1C[level];
        break;
    case 47:
        if (g_9EF8[player].f_24 == 0xD6) {
            score = -100;
        } else if (player == 0) {
            score = -100;
        } else {
            count = 0;
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player
                    && g_922A[i].f_08 >= 200
                    && (level < 2 || g_922A[i].f_39 + 3 >= g_922A[i].f_10)) {
                    count++;
                }
            }
            if (count == 0) {
                score -= 100;
            } else {
                score += 100;
            }
        }
        break;
    case 45:
        if (g_C520 == 6) {
            score -= 100;
        } else {
            score += a4C[level];
        }
        if (((signed char far *)g_9274)[0x157E] > 0 && player == g_C586) {
            score = -100;
        }
        break;
    case 48:
        if (flags > 0) {
            score += (bonus << 2) + 30;
            score += a28[level];
        } else {
            score = -100;
        }
        break;
    case 53:
        score += a40[level];
        break;
    case 44:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_02 / 10 == 2 && g_922A[i].f_34 == 0
                && g_922A[i].f_35 != player) {
                count += g_922A[i].f_01;
            }
        }
        if (count > 0) {
            score += a28[level];
            score += count;
        }
        break;
    case 56:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if ((g_922A[i].f_16 & 8) != 0 && g_922A[i].f_34 == 0
                && g_922A[i].f_35 != player) {
                count++;
            }
        }
        score += a28[level];
        if (count == 0) {
            score += 20;
        }
        score += count * 2;
        break;
    case 64:
        score += a1C[level];
        break;
    case 60:
        score += a4C[level];
        break;
    case 46:
        score += a40[level];
        break;
    case 66:
        score += a4C[level];
        break;
    case 74:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && !(g_922A[i].f_18 & 8)) {
                count++;
                if (g_922A[i].f_02 < 100) {
                    count += g_922A[i].f_01;
                }
            }
        }
        if (count > 0) {
            score += a28[level];
            score += count;
        } else {
            score -= 100;
        }
        break;
    case 70:
        score += a34[level];
        break;
    case 67:
        score += a40[level];
        break;
    case 69:
        count = 0;
        for (i = 0; i < 5; i++) {
            count += realms[i];
        }
        score += count / 2;
        if (flags > 0) {
            score += bonus * 3;
        }
        if (score > 0) {
            score += a28[level];
        } else {
            score -= 100;
        }
        break;
    case 73:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && g_922A[i].f_0B >= 15) {
                count++;
            }
        }
        if (count == 1) {
            score += a1C[level];
        } else {
            score += a4C[level];
            score += a1C[level];
            score += 20;
        }
        break;
    case 62:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && !(g_922A[i].f_18 & 8)) {
                count++;
                if (g_922A[i].f_02 < 100) {
                    count += g_922A[i].f_01;
                }
            }
        }
        if (count > 0) {
            score += a28[level] + 5;
            score += count;
        } else {
            score = -100;
        }
        break;
    case 83:
        score += a1C[level];
        break;
    case 94:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && ((g_922A[i].f_3A & 0x80000000L)
                    || (g_9EC2[g_922A[i].f_30].f_18 & 0x80000000L)
                    || (g_922A[i].f_2C & 0x80000000L))) {
                count++;
            }
        }
        if (count > 0) {
            score += 25;
        }
        score += a34[level];
        break;
    case 91:
        score += a1C[level];
        break;
    case 82:
        if (player == g_C586 && g_9274->f_1556 > 0) {
            score += 20;
        } else {
            score -= 100;
        }
        break;
    case 88:
        score += a28[level];
        break;
    case 96:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && g_922A[i].f_0D > count) {
                count = g_922A[i].f_0D;
            }
        }
        score += a1C[level];
        if (count > 3) {
            score += (count - 3) * 5;
        }
        break;
    case 87:
        count = 0;
        if (player == g_C584) {
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                    && (g_922A[i].f_16 & 8) == 0 && (g_922A[i].f_16 & 0x10) == 0
                    && (g_922A[i].f_16 & 0x80) == 0) {
                    count++;
                }
            }
            score += a34[level] * (count + 1) / 2;
        } else {
            score = -100;
        }
        break;
    case 90:
        if (g_C520 == 6) {
            score -= 100;
        } else {
            score += a4C[level];
        }
        break;
    case 89:
        score += a40[level];
        break;
    case 86:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && ((g_922A[i].f_3A & 0x80000000L)
                    || (g_9EC2[g_922A[i].f_30].f_18 & 0x80000000L)
                    || (g_922A[i].f_2C & 0x80000000L))) {
                count++;
            }
        }
        if (count > 0) {
            score += 25;
        }
        score += a34[level];
        break;
    case 81:
        score += a40[level];
        break;
    case 99:
        score += a34[level];
        score += 10;
        break;
    case 102:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player
                && g_922A[i].f_0B < 15) {
                count++;
            }
        }
        if (count > 0) {
            score += a34[level];
            score += count * 5;
        } else {
            score -= 100;
        }
        break;
    case 105:
        score += a1C[level];
        break;
    case 101:
        score += a1C[level];
        break;
    case 112:
        score += a1C[level];
        score += 25;
        break;
    case 104:
        score += a1C[level];
        break;
    case 109:
        score += a1C[level];
        score += enemies * 2;
        break;
    case 108:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_0B == 0x12) {
                if (g_922A[i].f_35 == player) {
                    count++;
                } else {
                    count--;
                }
            }
        }
        if (count > 0) {
            score += a1C[level];
            score += count * 5;
        } else {
            score -= 100;
        }
        break;
    case 124:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && ((g_922A[i].f_3A & 0x80000000L)
                    || (g_9EC2[g_922A[i].f_30].f_18 & 0x80000000L)
                    || (g_922A[i].f_2C & 0x80000000L))) {
                count++;
            }
        }
        if (count > 0) {
            score += 25;
        }
        score += a34[level];
        break;
    case 121:
        score += (realms[4] + realms[2]) / 4;
        if ((flags & 8) || (flags & 2)) {
            score += bonus;
        }
        if (score != 0) {
            score += a28[level];
        } else {
            score -= 100;
        }
        break;
    case 122:
        score += a1C[level];
        break;
    case 125:
        score += FUN_BB9DF(ret) / 4;
        break;
    case 126:
        score += a28[level];
        break;
    case 128:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0
                && ((g_922A[i].f_35 == player && g_922A[i].f_0B == 0x13)
                    || (g_922A[i].f_35 != player && g_922A[i].f_0B == 0x14))) {
                count++;
            }
        }
        if (count == 0) {
            score = -100;
        } else {
            score += count * 3;
        }
        break;
    case 130:
        score += a34[level];
        break;
    case 131:
        score += realms[1] / 2;
        if (flags & 1) {
            score += bonus * 2;
        }
        if (score != 0) {
            score += a28[level];
        } else {
            score -= 100;
        }
        break;
    case 140:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player) {
                count++;
            }
        }
        score += a34[level];
        score += count * 2;
        break;
    case 143:
        score += a28[level];
        score += 30;
        break;
    case 149:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player
                && (g_922A[i].f_0D > g_922A[i].f_13 || g_922A[i].f_39 > 0)) {
                count++;
            }
        }
        if (count > 0) {
            score += (count - 1) * 10 + 5;
        } else {
            score = -1000;
        }
        break;
    case 137:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 > 0 && g_922A[i].f_35 == player
                && g_922A[i].f_0B < 15 && g_922A[i].f_34 != 6
                && g_9EC2[g_922A[i].f_30].f_02 != 9) {
                count++;
            }
        }
        if (count > 0) {
            score += a4C[level];
        } else {
            score -= 100;
        }
        break;
    case 134:
        score += a1C[level];
        break;
    case 150:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && FUN_9900D(g_922A[i], 3) - 2 < 10
                && g_922A[i].f_0B >= 15) {
                count += g_922A[i].f_0D;
            }
        }
        if (count > 0) {
            score += a1C[level];
            score += count * 3;
        } else {
            score -= 100;
        }
        break;
    case 141:
        break;
    case 151:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player) {
                count++;
            }
        }
        score += a34[level];
        score += count << 2;
        break;
    case 144:
        score += realms[4] + realms[2];
        if ((flags & 8) || (flags & 2)) {
            score += bonus * 2;
        }
        if (score > 0) {
            score += a28[level];
        }
        break;
    case 162:
        score += a40[level];
        break;
    case 164:
        score += a28[level];
        break;
    case 165:
        score += a40[level];
        score += a1C[level];
        break;
    case 169:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0
                && ((g_922A[i].f_35 == player && g_922A[i].f_0B == 0x14)
                    || (g_922A[i].f_35 != player && g_922A[i].f_0B == 0x13))) {
                count++;
            }
        }
        if (count == 0) {
            score = -100;
        } else {
            score += count * 3;
        }
        break;
    case 174:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player) {
                count++;
            }
        }
        score += a28[level];
        score += count << 2;
        break;
    case 179:
        score += a34[level];
        score += 10;
        break;
    case 167:
        score += a1C[level];
        score += 10;
        break;
    case 170:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && (g_922A[i].f_40 > 0 || g_922A[i].f_02 / 10 == 3)) {
                count += g_922A[i].f_0D;
            }
        }
        if (count > 0) {
            score += 10 - g_C51C * 2;
        } else {
            score = -100;
        }
        break;
    case 172:
        score += a1C[level];
        score += a4C[level];
        break;
    case 168:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && FUN_9900D(g_922A[i], 4) + 1 < 10
                && !(g_922A[i].f_18 & 0x40)) {
                count++;
            }
        }
        if (count > 0) {
            score += a40[level];
            score += count * 3;
        } else {
            score -= 100;
        }
        break;
    case 178:
        count = 0;
        if (player == g_C584) {
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                    && FUN_9BB03(i)) {
                    count += g_922A[i].f_01;
                }
            }
            score += a28[level] + count * 2;
        } else {
            score = -100;
        }
        break;
    case 181:
        score += a28[level];
        break;
    case 182:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && FUN_9900D(g_922A[i], 4) + 1 < 10
                && !(g_922A[i].f_18 & 0x40)) {
                count += g_922A[i].f_0D;
            }
        }
        if (count > 0) {
            score += a1C[level];
            score += count * 5;
        } else {
            score -= 100;
        }
        break;
    case 192:
        score += a1C[level];
        break;
    case 194:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && FUN_9900D(g_922A[i], 4) - 2 < 10
                && !(g_922A[i].f_18 & 0x40)) {
                count += g_922A[i].f_0D;
            }
        }
        if (count > 0) {
            score += a1C[level];
            score += count * 3;
        } else {
            score -= 100;
        }
        break;
    case 195:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 > 0 && g_922A[i].f_34 != 6
                && g_922A[i].f_0B != 0x14
                && g_9EC2[g_922A[i].f_30].f_06 == -1
                && g_9EC2[g_922A[i].f_30].f_02 != 9) {
                count++;
            }
        }
        break;
    case 202:
        count = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player
                && (g_922A[i].f_22 & (int)0x97FF) > 0) {
                count++;
            }
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && ((long)g_922A[i].f_3A > 0 || (g_922A[i].f_22 & 0x6800) > 0
                    || g_9EC2[g_922A[i].f_30].f_18 > 0)) {
                count++;
            }
        }
        if (count > 0) {
            score += 25;
        } else {
            score -= 100;
        }
        break;
    case 52:
    case 204:
        count = 0;
        score = 0;
        tmp = 0;
        for (i = 0; i < g_C588; i++) {
            if (!(g_922A[i].f_3A & 0x8000L) && !(g_922A[i].f_2C & 0x8000L)
                && !(g_922A[i].f_1C & 0x40)
                && !(g_9EC2[g_922A[i].f_30].f_18 & 0x8000L)
                && g_922A[i].f_35 != 0) {
                tmp++;
            }
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player
                && (g_922A[i].f_22 & (int)0x97FF) > 0) {
                count++;
            }
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != player
                && ((long)g_922A[i].f_3A > 0 || (g_922A[i].f_22 & 0x6800) > 0
                    || g_9EC2[g_922A[i].f_30].f_18 > 0)
                && (g_9EF8[g_922A[i].f_35].f_467 == 0
                    || g_922A[i].f_3A != 0x800000L
                    || (g_922A[i].f_22 & 0x6800) > 0
                    || g_9EC2[g_922A[i].f_30].f_18 > 0)) {
                count++;
            }
        }
        score += count * 6;
        if (tmp == 0) {
            score += 150;
        }
        if (player == g_C586) {
            tmp = 1;
        } else {
            tmp = 0;
        }
        count = 0;
        for (i = tmp; i < 30; i += 2) {
            if (g_922E[i] == 1) {
                count++;
            }
        }
        score += count * 30;
        if (score == 0) {
            score = -100;
        }
        break;
    case 205:
        if (g_9EF8[player].f_24 == 0xD6) {
            score = -100;
        }
        if (player == 0) {
            score = -100;
        } else {
            count = 0;
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == player
                    && g_9EC2[g_922A[i].f_30].f_06 > -1
                    && (level < 2 || g_922A[i].f_39 + 3 >= g_922A[i].f_10)) {
                    count++;
                }
            }
            if (count == 0) {
                score = -100;
            } else {
                score += 100;
            }
        }
        break;
    }
    score += FUN_98189(player, spell) / 2;
    score += FUN_0FFA8(20);
    return score;
}


int far FUN_BB9DF(int unit)
{
    int extra;
    int total;

    total = FUN_800CA(g_922A[unit].f_00, extra, g_922A[unit].f_0D,
                      g_922A[unit].f_1E | g_922A[unit].f_28,
                      g_922A[unit].f_02 >= 100
                          ? (extra = g_922A[unit].f_01, g_922A[unit].f_02)
                          : (extra = 0, -1));
    total += FUN_7FF43(g_922A[unit].f_10 * g_922A[unit].f_0D - g_922A[unit].f_39,
                       g_922A[unit].f_05);
    if (FUN_9BB03(unit)) {
        total += FUN_7FFC2(g_922A[unit].f_01, g_922A[unit].f_0D,
                           g_922A[unit].f_1E | g_922A[unit].f_2A);
    }
    return total;
}

void far FUN_BBB4E(void)
{
    int percent;
    int list[92];
    int i;
    int type;

    percent = FUN_84EAD(g_C586);
    FUN_BC1C9(g_C586 + 20, list, percent);
    for (i = 0; i < g_C926; i++) {
        type = g_912C[list[i]].f_15;
        if (type == 4 || type == 0x16 || type == 0xC || type == 0xD || type == 0x10
            || list[i] == 0x49) {
            g_92AE = g_92AE | (1 << g_912C[list[i]].f_17);
        }
    }
    percent = FUN_84EAD(g_C584);
    FUN_BC1C9(g_C584 + 20, list, percent);
    for (i = 0; i < g_C926; i++) {
        type = g_912C[list[i]].f_15;
        if (type == 4 || type == 0xC || type == 0x16 || type == 0xD || type == 0x10
            || list[i] == 0x49 || list[i] == 0x5D) {
            g_92AC = g_92AC | (1 << g_912C[list[i]].f_17);
        }
    }
    FUN_BBCCC(g_C586, g_92A2);
    FUN_BBCCC(g_C584, g_9298);
}
void far FUN_BBCCC(int player, int *shares)
{
    int i;
    int total;
    long flags;

    total = 0;
    for (i = 0; i < 5; i++) {
        shares[i] = 0;
    }
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 != player) {
            continue;
        }
        if (g_922A[i].f_34 != 0) {
            continue;
        }
        flags = g_922A[i].f_3A | g_922A[i].f_2C | g_9EC2[g_922A[i].f_30].f_18;
        total += g_922A[i].f_00 * g_922A[i].f_0D;
        total += g_922A[i].f_01 * g_922A[i].f_0D;
        if (g_922A[i].f_02 == 0x65 || g_922A[i].f_02 == 0x66) {
            shares[2] += g_922A[i].f_01 * g_922A[i].f_0D;
        }
        if (g_922A[i].f_02 == 0x67) {
            shares[0] += g_922A[i].f_01 * g_922A[i].f_0D;
        }
        if ((g_922A[i].f_1A & 2) || (g_922A[i].f_1A & 4)) {
            total += 10;
            shares[2] += 10;
        }
        if ((g_922A[i].f_1A & 8) || (flags & 1)) {
            total += 20;
            shares[2] += 20;
        }
        if ((g_922A[i].f_1E & 8) || (g_922A[i].f_28 & 8) || (g_922A[i].f_2A & 8)) {
            total += (g_922A[i].f_15 + 3) * g_922A[i].f_0D;
            shares[4] += (g_922A[i].f_15 + 3) * g_922A[i].f_0D;
        }
        if ((g_922A[i].f_1E & 0x20) || (g_922A[i].f_28 & 0x20) || (g_922A[i].f_2A & 0x20)) {
            total += g_922A[i].f_0D * 5;
            shares[2] += g_922A[i].f_0D * 5;
        }
        if ((g_922A[i].f_1E & 0x80) || (g_922A[i].f_28 & 0x80) || (g_922A[i].f_2A & 0x80)) {
            total += g_922A[i].f_0D * 5;
            shares[0] += g_922A[i].f_0D * 5;
        }
        if ((g_922A[i].f_1A & 0x20) || (flags & 8)) {
            total += g_922A[i].f_0D;
            shares[4] += g_922A[i].f_0D;
        }
        if ((g_922A[i].f_1E & 0x200) || (g_922A[i].f_28 & 0x200) || (g_922A[i].f_2A & 0x200)) {
            total += g_922A[i].f_0D * 5;
            shares[4] += g_922A[i].f_0D * 5;
        }
        if ((g_922A[i].f_1E & 0x800) || (g_922A[i].f_28 & 0x800) || (g_922A[i].f_2A & 0x800)) {
            total += g_922A[i].f_0D * 5;
            shares[3] += g_922A[i].f_0D * 5;
        }
    }
    if (total != 0) {
        for (i = 0; i < 5; i++) {
            shares[i] = (long)shares[i] * 100 / total;
        }
    }
}

void far FUN_BC1C9(int unit, int *list, int percent)
{
    int slot;
    int player;
    int row;
    int col;
    int cost;
    int k;
    int limit;

    g_C926 = 0;
    if (unit > 19) {
        player = unit - 20;
        limit = g_9EF8[player].f_1E;
        if ((int)((long)g_9EF8[player].f_22E * 10 / percent) < limit) {
            limit = (int)((long)g_9EF8[player].f_22E * 10 / percent);
        }
    } else {
        player = g_922A[unit].f_35;
        limit = g_922A[unit].f_40;
    }
    if (unit < 20 && (g_922A[unit].f_18 & 0x6000)) {
        for (col = 0; col < 40; col++) {
            slot = (g_922A[unit].f_0B - 16) * 40 + col + 1;
            if (g_912C[slot].f_18 != 1) {
                cost = g_912C[slot].f_1A;
                if (cost <= limit) {
                    list[g_C926] = slot;
                    g_C926++;
                }
            }
        }
    } else {
        for (row = 0; row < 6; row++) {
            for (col = 0; col < 40; col++) {
                slot = row * 40 + col + 1;
                if (g_9EF8[player].f_236[row][col] == 2 && g_912C[slot].f_18 != 1) {
                    cost = unit > 19 ? FUN_9807C(player, slot, 1) : g_912C[slot].f_1A;
                    if (cost <= limit) {
                        list[g_C926] = slot;
                        g_C926++;
                    }
                }
            }
        }
        if (unit < 19) {
            for (k = 0; k < 4; k++) {
                slot = g_9232[player][g_9EC2[g_922A[unit].f_30].f_05].f_07[k];
                if (slot > 0 && g_912C[slot].f_18 != 1 && g_912C[slot].f_1A <= limit) {
                    list[g_C926] = slot;
                    g_C926++;
                }
            }
        }
    }
}

