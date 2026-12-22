/*
 * FUN_B9B60: picks the best spell for a caster (unit, or wizard 20+): lists what it can afford with List_Castable_Combat_Spells and returns the slot FUN_B9C1D scores highest (0 if none scores above 0).
 * FUN_B9C1D: scores casting spell for player at a level index (an AI choice), by a switch over the spell on the battle_units units, the realm totals and per-level tables, plus Spell_Cost_Reduction / 2 and FUN_0FFA8(20).
 * Calculate_Realm_Strength: fills a player's realm strengths: per realm, the percent of its combat units' strength that the realm's breaths, gazes, touches and spells give.
 */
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

    player = unit > 19 ? unit - 20 : battle_units[unit].owner;
    best = 0;
    best_slot = 0;
    if (unit > 19) {
        percent = Combat_Cost_Multiplier(unit - 20);
    } else {
        percent = 1;
    }
    List_Castable_Combat_Spells(unit, list, percent);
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

    Fill_Combat_Grid();
    enemies = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != player && battle_units[i].status == 0) {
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
    if (player == combat_attacker) {
        flags = defender_spell_realms;
        realms = defender_realm_strength;
        bonus = g_9294;
        if (combat_wide_enchantments[9] > 0 || combat_wide_enchantments[0x1B] > 0 || combat_wide_enchantments[0x13] > 0) {
            v10 = 500;
        } else {
            v10 = 0;
        }
    } else {
        flags = attacker_spell_realms;
        realms = attacker_realm_strength;
        bonus = g_9296;
        if (combat_wide_enchantments[8] > 0 || combat_wide_enchantments[0x1A] > 0 || combat_wide_enchantments[0x12] > 0) {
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
        if (player == combat_defender) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner != player
                    && (battle_units[i].movement_flags & 8) == 0 && (battle_units[i].movement_flags & 0x10) == 0
                    && (battle_units[i].movement_flags & 0x80) == 0) {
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
        for (i = 0; i < num_battle_units && count == 0; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && (battle_units[i].movement_flags & 8) != 0) {
                count = 1;
            }
        }
        score += count * 10;
        break;
    case 1:
        count = 0;
        tmp = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && Battle_Unit_Has_Ranged_Attack(i)) {
                if (battle_units[i].owner == player) {
                    count += battle_units[i].range * battle_units[i].figures;
                } else {
                    tmp += battle_units[i].range * battle_units[i].figures;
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
        if (combat_terrain != 6) {
            score += a1C[level];
            if (player == combat_attacker && combat_map->city_walls > 0) {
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
        if (combat_terrain == 6) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == player
                && (battle_units[i].combat_spells & (int)0x97FF) > 0) {
                count++;
            }
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && ((long)battle_units[i].combat_enchantments > 0 || (battle_units[i].combat_spells & 0x6800) > 0
                    || unit_list[battle_units[i].unit_idx].enchantments > 0)) {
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
        if (wizard_records[player].casting_spell == 0xD6) {
            score = -100;
        } else if (player == 0) {
            score = -100;
        } else {
            count = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner == player
                    && battle_units[i].cost >= 200
                    && (level < 2 || battle_units[i].front_figure_damage + 3 >= battle_units[i].hit_points)) {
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
        if (combat_terrain == 6) {
            score -= 100;
        } else {
            score += a4C[level];
        }
        if (((signed char far *)combat_map)[0x157E] > 0 && player == combat_attacker) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].ranged_attack_type / 10 == 2 && battle_units[i].status == 0
                && battle_units[i].owner != player) {
                count += battle_units[i].range;
            }
        }
        if (count > 0) {
            score += a28[level];
            score += count;
        }
        break;
    case 56:
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if ((battle_units[i].movement_flags & 8) != 0 && battle_units[i].status == 0
                && battle_units[i].owner != player) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && !(battle_units[i].immunities & 8)) {
                count++;
                if (battle_units[i].ranged_attack_type < 100) {
                    count += battle_units[i].range;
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && battle_units[i].race >= 15) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && !(battle_units[i].immunities & 8)) {
                count++;
                if (battle_units[i].ranged_attack_type < 100) {
                    count += battle_units[i].range;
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && ((battle_units[i].combat_enchantments & 0x80000000L)
                    || (unit_list[battle_units[i].unit_idx].enchantments & 0x80000000L)
                    || (battle_units[i].item_enchantments & 0x80000000L))) {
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
        if (player == combat_attacker && combat_map->city_walls > 0) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && battle_units[i].figures > count) {
                count = battle_units[i].figures;
            }
        }
        score += a1C[level];
        if (count > 3) {
            score += (count - 3) * 5;
        }
        break;
    case 87:
        count = 0;
        if (player == combat_defender) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner != player
                    && (battle_units[i].movement_flags & 8) == 0 && (battle_units[i].movement_flags & 0x10) == 0
                    && (battle_units[i].movement_flags & 0x80) == 0) {
                    count++;
                }
            }
            score += a34[level] * (count + 1) / 2;
        } else {
            score = -100;
        }
        break;
    case 90:
        if (combat_terrain == 6) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && ((battle_units[i].combat_enchantments & 0x80000000L)
                    || (unit_list[battle_units[i].unit_idx].enchantments & 0x80000000L)
                    || (battle_units[i].item_enchantments & 0x80000000L))) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == player
                && battle_units[i].race < 15) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].race == 0x12) {
                if (battle_units[i].owner == player) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && ((battle_units[i].combat_enchantments & 0x80000000L)
                    || (unit_list[battle_units[i].unit_idx].enchantments & 0x80000000L)
                    || (battle_units[i].item_enchantments & 0x80000000L))) {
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
        score += Battle_Unit_Rating(ret) / 4;
        break;
    case 126:
        score += a28[level];
        break;
    case 128:
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0
                && ((battle_units[i].owner == player && battle_units[i].race == 0x13)
                    || (battle_units[i].owner != player && battle_units[i].race == 0x14))) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == player) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == player
                && (battle_units[i].figures > battle_units[i].max_figures || battle_units[i].front_figure_damage > 0)) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status > 0 && battle_units[i].owner == player
                && battle_units[i].race < 15 && battle_units[i].status != 6
                && unit_list[battle_units[i].unit_idx].plane != 9) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], 3) - 2 < 10
                && battle_units[i].race >= 15) {
                count += battle_units[i].figures;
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == player) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0
                && ((battle_units[i].owner == player && battle_units[i].race == 0x14)
                    || (battle_units[i].owner != player && battle_units[i].race == 0x13))) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && (battle_units[i].mana > 0 || battle_units[i].ranged_attack_type / 10 == 3)) {
                count += battle_units[i].figures;
            }
        }
        if (count > 0) {
            score += 10 - combat_turn * 2;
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], 4) + 1 < 10
                && !(battle_units[i].immunities & 0x40)) {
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
        if (player == combat_defender) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner != player
                    && Battle_Unit_Has_Ranged_Attack(i)) {
                    count += battle_units[i].range;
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], 4) + 1 < 10
                && !(battle_units[i].immunities & 0x40)) {
                count += battle_units[i].figures;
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], 4) - 2 < 10
                && !(battle_units[i].immunities & 0x40)) {
                count += battle_units[i].figures;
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
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status > 0 && battle_units[i].status != 6
                && battle_units[i].race != 0x14
                && unit_list[battle_units[i].unit_idx].hero_idx == -1
                && unit_list[battle_units[i].unit_idx].plane != 9) {
                count++;
            }
        }
        break;
    case 202:
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == player
                && (battle_units[i].combat_spells & (int)0x97FF) > 0) {
                count++;
            }
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && ((long)battle_units[i].combat_enchantments > 0 || (battle_units[i].combat_spells & 0x6800) > 0
                    || unit_list[battle_units[i].unit_idx].enchantments > 0)) {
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
        for (i = 0; i < num_battle_units; i++) {
            if (!(battle_units[i].combat_enchantments & 0x8000L) && !(battle_units[i].item_enchantments & 0x8000L)
                && !(battle_units[i].abilities & 0x40)
                && !(unit_list[battle_units[i].unit_idx].enchantments & 0x8000L)
                && battle_units[i].owner != 0) {
                tmp++;
            }
            if (battle_units[i].status == 0 && battle_units[i].owner == player
                && (battle_units[i].combat_spells & (int)0x97FF) > 0) {
                count++;
            }
            if (battle_units[i].status == 0 && battle_units[i].owner != player
                && ((long)battle_units[i].combat_enchantments > 0 || (battle_units[i].combat_spells & 0x6800) > 0
                    || unit_list[battle_units[i].unit_idx].enchantments > 0)
                && (wizard_records[battle_units[i].owner].enchantments[19] == 0
                    || battle_units[i].combat_enchantments != 0x800000L
                    || (battle_units[i].combat_spells & 0x6800) > 0
                    || unit_list[battle_units[i].unit_idx].enchantments > 0)) {
                count++;
            }
        }
        score += count * 6;
        if (tmp == 0) {
            score += 150;
        }
        if (player == combat_attacker) {
            tmp = 1;
        } else {
            tmp = 0;
        }
        count = 0;
        for (i = tmp; i < 30; i += 2) {
            if (combat_wide_enchantments[i] == 1) {
                count++;
            }
        }
        score += count * 30;
        if (score == 0) {
            score = -100;
        }
        break;
    case 205:
        if (wizard_records[player].casting_spell == 0xD6) {
            score = -100;
        }
        if (player == 0) {
            score = -100;
        } else {
            count = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner == player
                    && unit_list[battle_units[i].unit_idx].hero_idx > -1
                    && (level < 2 || battle_units[i].front_figure_damage + 3 >= battle_units[i].hit_points)) {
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
    score += Spell_Cost_Reduction(player, spell) / 2;
    score += FUN_0FFA8(20);
    return score;
}


/* Returns a battle unit's combat rating, as the combat AI weighs it: its Melee_Attack_Rating (with any
   Thrown, Breath or Gaze), the Defense_Rating of its hit points left and, with a ranged attack, its Ranged_Attack_Rating. */
int far Battle_Unit_Rating(int unit)
{
    int thrown_range;
    int rating;

    /* arguments are evaluated right to left: the last one sets the range passed second */
    rating = Melee_Attack_Rating(battle_units[unit].melee, thrown_range, battle_units[unit].figures,
                      battle_units[unit].attack_flags | battle_units[unit].melee_attack_flags,
                      battle_units[unit].ranged_attack_type >= 100
                          ? (thrown_range = battle_units[unit].range, battle_units[unit].ranged_attack_type)
                          : (thrown_range = 0, -1));
    rating += Defense_Rating(battle_units[unit].hit_points * battle_units[unit].figures - battle_units[unit].front_figure_damage,
                       battle_units[unit].defense);
    if (Battle_Unit_Has_Ranged_Attack(unit)) {
        rating += Ranged_Attack_Rating(battle_units[unit].range, battle_units[unit].figures,
                           battle_units[unit].attack_flags | battle_units[unit].ranged_attack_flags);
    }
    return rating;
}

/* For the combat AI, sizes up each side's threat by realm: adds to attacker_spell_realms / defender_spell_realms
   the realms of the damage and curse spells its wizard can afford now, then fills its realm strength from its units. */
void far Calculate_Realm_Threats(void)
{
    int cost_multiplier;
    int spells[92];
    int i;
    int type;

    cost_multiplier = Combat_Cost_Multiplier(combat_attacker);
    List_Castable_Combat_Spells(combat_attacker + 20, spells, cost_multiplier);
    for (i = 0; i < g_C926; i++) {
        type = spell_data[spells[i]].type;
        /* spell types 4, 22 damage, 12 destroy, 13 and 16 curse; 73 Creature Binding.
           "x = x | ..." below, not "|=": the bytes need it */
        if (type == 4 || type == 22 || type == 12 || type == 13 || type == 16
            || spells[i] == 73) {
            attacker_spell_realms = attacker_spell_realms | (1 << spell_data[spells[i]].realm);
        }
    }
    cost_multiplier = Combat_Cost_Multiplier(combat_defender);
    List_Castable_Combat_Spells(combat_defender + 20, spells, cost_multiplier);
    for (i = 0; i < g_C926; i++) {
        type = spell_data[spells[i]].type;
        /* the same, in another order, and 93 Chaos Channels too */
        if (type == 4 || type == 12 || type == 22 || type == 13 || type == 16
            || spells[i] == 73 || spells[i] == 93) {
            defender_spell_realms = defender_spell_realms | (1 << spell_data[spells[i]].realm);
        }
    }
    Calculate_Realm_Strength(combat_attacker, attacker_realm_strength);
    Calculate_Realm_Strength(combat_defender, defender_realm_strength);
}
/* Fills realm_strength[realm] (0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death) with the percent of the
   player's combat units' strength (melee, range, abilities) that its realm's breaths, gazes, touches and spells give. */
void far Calculate_Realm_Strength(int player, int *realm_strength)
{
    int i;
    int total;
    long enchantments;

    total = 0;
    for (i = 0; i < 5; i++) {
        realm_strength[i] = 0;
    }
    for (i = 0; i < num_battle_units; i++) {
        /* two tests, not one ||: the bytes need them apart */
        if (battle_units[i].owner != player) {
            continue;
        }
        if (battle_units[i].status != 0) {
            continue;
        }
        enchantments = battle_units[i].combat_enchantments | battle_units[i].item_enchantments | unit_list[battle_units[i].unit_idx].enchantments;
        total += battle_units[i].melee * battle_units[i].figures;
        total += battle_units[i].range * battle_units[i].figures;
        /* Fire Breath or Lightning Breath: Chaos */
        if (battle_units[i].ranged_attack_type == 101 || battle_units[i].ranged_attack_type == 102) {
            realm_strength[2] += battle_units[i].range * battle_units[i].figures;
        }
        /* Stoning Gaze: Nature */
        if (battle_units[i].ranged_attack_type == 103) {
            realm_strength[0] += battle_units[i].range * battle_units[i].figures;
        }
        /* Fire Ball Spell or Doombolt Spell: Chaos */
        if ((battle_units[i].spell_abilities & 2) || (battle_units[i].spell_abilities & 4)) {
            total += 10;
            realm_strength[2] += 10;
        }
        /* Immolation, the ability or the enchantment: Chaos */
        if ((battle_units[i].spell_abilities & 8) || (enchantments & 1)) {
            total += 20;
            realm_strength[2] += 20;
        }
        /* Life Steal: Death */
        if ((battle_units[i].attack_flags & 8) || (battle_units[i].melee_attack_flags & 8) || (battle_units[i].ranged_attack_flags & 8)) {
            total += (battle_units[i].ability_strength + 3) * battle_units[i].figures;
            realm_strength[4] += (battle_units[i].ability_strength + 3) * battle_units[i].figures;
        }
        /* Destruction: Chaos */
        if ((battle_units[i].attack_flags & 0x20) || (battle_units[i].melee_attack_flags & 0x20) || (battle_units[i].ranged_attack_flags & 0x20)) {
            total += battle_units[i].figures * 5;
            realm_strength[2] += battle_units[i].figures * 5;
        }
        /* Stoning Touch: Nature */
        if ((battle_units[i].attack_flags & 0x80) || (battle_units[i].melee_attack_flags & 0x80) || (battle_units[i].ranged_attack_flags & 0x80)) {
            total += battle_units[i].figures * 5;
            realm_strength[0] += battle_units[i].figures * 5;
        }
        /* Cause Fear Spell or Cloak of Fear: Death */
        if ((battle_units[i].spell_abilities & 0x20) || (enchantments & 8)) {
            total += battle_units[i].figures;
            realm_strength[4] += battle_units[i].figures;
        }
        /* Death Touch: Death */
        if ((battle_units[i].attack_flags & 0x200) || (battle_units[i].melee_attack_flags & 0x200) || (battle_units[i].ranged_attack_flags & 0x200)) {
            total += battle_units[i].figures * 5;
            realm_strength[4] += battle_units[i].figures * 5;
        }
        /* Dispel Evil: Life */
        if ((battle_units[i].attack_flags & 0x800) || (battle_units[i].melee_attack_flags & 0x800) || (battle_units[i].ranged_attack_flags & 0x800)) {
            total += battle_units[i].figures * 5;
            realm_strength[3] += battle_units[i].figures * 5;
        }
    }
    if (total != 0) {
        for (i = 0; i < 5; i++) {
            realm_strength[i] = (long)realm_strength[i] * 100 / total;
        }
    }
}

/* Lists in spells, counting them in g_C926, the combat spells a caster (battle unit, or player + 20) can afford:
   a wizard within its combat skill left and its mana at cost_multiplier tenths, a unit within its own mana.
   A Caster creature gets its realm's spells; other units and wizards the wizard's known spells, a hero also its own. */
void far List_Castable_Combat_Spells(int caster, int *spells, int cost_multiplier)
{
    int spell;
    int player;
    int realm;
    int i;
    int cost;
    int k;
    int max_cost;

    g_C926 = 0;
    if (caster > 19) {
        player = caster - 20;
        max_cost = wizard_records[player].combat_skill_left;
        if ((int)(wizard_records[player].mana * 10L / cost_multiplier) < max_cost) {
            max_cost = (int)(wizard_records[player].mana * 10L / cost_multiplier);
        }
    } else {
        player = battle_units[caster].owner;
        max_cost = battle_units[caster].mana;
    }
    if (caster < 20 && (battle_units[caster].immunities & 0x6000)) {
        /* Caster: every spell of its race's realm (races 16 Nature to 20 Death) */
        for (i = 0; i < 40; i++) {
            spell = (battle_units[caster].race - 16) * 40 + i + 1;
            if (spell_data[spell].eligibility != 1) {
                cost = spell_data[spell].cost;
                if (cost <= max_cost) {
                    spells[g_C926++] = spell;
                }
            }
        }
    } else {
        for (realm = 0; realm < 6; realm++) {
            for (i = 0; i < 40; i++) {
                spell = realm * 40 + i + 1;
                if (wizard_records[player].spell_status[realm][i] == 2 && spell_data[spell].eligibility != 1) {
                    cost = caster > 19 ? Calculate_Spell_Cost(player, spell, 1) : spell_data[spell].cost;
                    if (cost <= max_cost) {
                        spells[g_C926++] = spell;
                    }
                }
            }
        }
        /* a hero's own spells; 19, not 20, as the original has it */
        if (caster < 19) {
            for (k = 0; k < 4; k++) {
                spell = hero_stats[player][unit_list[battle_units[caster].unit_idx].unit_type].spells[k];
                if (spell > 0 && spell_data[spell].eligibility != 1 && spell_data[spell].cost <= max_cost) {
                    spells[g_C926++] = spell;
                }
            }
        }
    }
}

