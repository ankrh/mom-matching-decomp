/*
 * FUN_7E920: allocates battle_units, combat_wide_enchantments (cleared, 30 bytes), g_C8A2, holy_bonus, resistance_to_all_bonus and leadership_bonus from screen_space.
 * FUN_7E9E9: auto-resolves a battle at x/y/plane: loads both sides' units into battle_units, sums their strength (FUN_7FF43/7FFC2/800CA), trades ranged then melee rounds with random damage and mana-funded spell bonuses, marks the losers' units (f_34 = 4), deals hits to the winner's units by weighted pick, reports via FUN_9BCE0 and returns 1 if side combat_attacker won.
 * FUN_7FCBA: takes amount from unit's f_36[] pools and f_39 (capped unless flag), turns any f_39 deficit into f_0D steps, adds abs(rest) / f_13 to f_32, then recomputes via FUN_8EDFD/FUN_8FF09 keeping f_07.
 * FUN_7FF43: returns value * 3 scaled by level: x1/2, x3/5, x7/10, x4/5 for levels 0-3, x(level-2)^2/2 above 3.
 * FUN_7FFC2: returns 0 for level 0, else value * 40 x1/7, x1/3, x2/3 for levels 1-3 or (level-2) * value * 20 above, then applies flag bits: x2 (0x10) or x5/4 (1), +value*60 each for 4/8/0x20/0x80/0x200, x5 (0x40), x5/4 (0x4000).
 * FUN_800CA: like FUN_7FFC2 for level plus a second level term (value * 60 scaled, or (level2-2) * value * 30), with an extra x5/4 for flag 2, then +300 for kind >= 0x67 and +900 more for kind 0x68.
 */
#include "MOM.H"
int far *leadership_bonus;    /* per player: best Leadership attack bonus in this combat */
int far *resistance_to_all_bonus;    /* per player: best Resistance To All / Prayermaster bonus, plus holy_bonus */
int far *holy_bonus;    /* per player: best Holy Bonus in this combat */
int far *g_C8A2;

void far FUN_7E920(void)
{
    int i;

    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(FUN_07D1E(screen_space, 0xF9));
    combat_wide_enchantments = (signed char far *)Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 3));
    for (i = 0; i < 30; i++) {
        combat_wide_enchantments[i] = 0;
    }
    g_C8A2 = Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 4));
    holy_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 3));
    resistance_to_all_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 3));
    leadership_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 3));
}

int far FUN_7E9E9(int *units, int count, int x, int y, int plane, int arg5, int arg6)
{
    register int i;
    register int level;
    int winner;
    int other_count;
    int unit;
    int last;
    int pick;
    int args[3];
    int mode;
    long attack_a;
    long attack_b;
    long melee_a;
    long ranged_a;
    long attack_a0;
    long melee_b;
    long ranged_b;
    long attack_b0;
    long damage_b;
    long damage_a;
    int hp_a;
    int hp_b;
    int budget;
    int limit;
    int percent;
    int tmp;
    int mana_a;
    int mana_b;
    int spell_a1;
    int spell_b1;
    int spell_a2;
    int spell_b2;
    int spell_a3;
    int spell_b3;
    int spend_a;
    int spend_b;
    int bonus_a2;
    int bonus_b2;
    int bonus_a3;
    int bonus_b3;
    int bonus_a1;
    int bonus_b1;
    int weights[36];

    bonus_a2 = 0;
    bonus_a1 = 0;
    bonus_a3 = 0;
    bonus_b2 = 0;
    bonus_b1 = 0;
    bonus_b3 = 0;
    Set_Draw_To_Back_Page();
    FUN_4A5D0();
    FUN_44927();
    Save_Back_Page_To_Page_2();
    combat_x = x;
    combat_y = y;
    combat_plane = plane;
    other_count = 0;
    num_battle_units = 0;
    FUN_7E920();
    mode = FUN_9E8C0(x, y, plane, 1);
    for (i = unit_count - 1; i >= 0; i--) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane
            && unit_list[i].owner != unit_list[units[0]].owner) {
            other_count++;
            combat_defender = unit_list[i].owner;
            FUN_8EAB9(i, &battle_units[num_battle_units]);
            if (battle_units[num_battle_units].owner == -1) {
                battle_units[num_battle_units].owner = 6;
            }
            num_battle_units++;
        }
    }
    for (i = 0; i < count; i++) {
        unit = units[i];
        combat_attacker = unit_list[unit].owner;
        FUN_8EAB9(unit, &battle_units[num_battle_units]);
        num_battle_units++;
    }
    FUN_9A8AB(mode);
    for (i = 0; i < num_battle_units; i++) {
        FUN_8FF09(&battle_units[i]);
    }
    if (mode == 6) {
        count -= FUN_9E979(combat_attacker);
        other_count -= FUN_9E979(combat_defender);
    }
    attack_a0 = 0;
    attack_b0 = 0;
    attack_a = 0;
    attack_b = 0;
    melee_a = 0;
    melee_b = 0;
    ranged_a = 0;
    ranged_b = 0;
    hp_a = 0;
    hp_b = 0;
    if (combat_attacker < 0 || combat_attacker > 5) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == combat_attacker) {
                battle_units[i].status = 6;
            }
        }
    }
    if (combat_defender < 0 || combat_defender > 5) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == combat_defender) {
                battle_units[i].status = 6;
            }
        }
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0) {
            weights[i] = 30 - battle_units[i].defense;
            if (battle_units[i].owner == combat_attacker) {
                tmp = battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
                attack_a += FUN_7FF43(tmp, battle_units[i].defense);
                if (FUN_9BB03(i)) {
                    ranged_a += FUN_7FFC2(battle_units[i].range, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].ranged_attack_flags);
                }
                if (battle_units[i].ranged_attack_type >= 100) {
                    tmp = battle_units[i].range;
                } else {
                    tmp = 0;
                }
                melee_a += FUN_800CA(battle_units[i].melee, tmp, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].melee_attack_flags, battle_units[i].ranged_attack_type);
                hp_a += battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
            } else {
                tmp = battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
                attack_b += FUN_7FF43(tmp, battle_units[i].defense);
                if (FUN_9BB03(i)) {
                    ranged_b += FUN_7FFC2(battle_units[i].range, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].ranged_attack_flags);
                }
                if (battle_units[i].ranged_attack_type >= 100) {
                    tmp = battle_units[i].range;
                } else {
                    tmp = 0;
                }
                melee_b += FUN_800CA(battle_units[i].melee, tmp, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].melee_attack_flags, battle_units[i].ranged_attack_type);
                hp_b += battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
            }
        }
    }
    if (combat_attacker < num_players) {
        mana_a = 10L * wizard_records[combat_attacker].mana / FUN_84EAD(combat_attacker);
        if (wizard_records[combat_attacker].skill < mana_a) {
            mana_a = wizard_records[combat_attacker].skill;
        }
        spend_a = wizard_records[combat_attacker].skill / 3;
        if (spend_a > mana_a) {
            spend_a = mana_a;
        }
        spell_a1 = 0;
        spell_a2 = 0;
        spell_a3 = 0;
        if (mana_a >= 10) {
            level = wizard_records[combat_attacker].spell_books[0];
            if (mode == 2 || mode == 4) {
                level = 0;
            }
            if (level > 0) {
                spell_a1 = level * 50;
                spell_a2 = level * 10;
                spell_a3 = level * 25;
            }
            level = wizard_records[combat_attacker].spell_books[1];
            if (mode == 3 || mode == 4) {
                level = 0;
            }
            if (level > 0) {
                spell_a1 = level * 75;
                spell_a3 = level * 25;
            }
            level = wizard_records[combat_attacker].spell_books[2];
            if (mode == 2 || mode == 3) {
                level = 0;
            }
            if (level > 0) {
                spell_a1 = level * 100;
                spell_a2 = level * 30;
            }
            level = wizard_records[combat_attacker].spell_books[3];
            if (mode == 2 || mode == 4 || mode == 3) {
                level = 0;
            }
            if (level > 0) {
                spell_a2 = level * 15;
                spell_a3 = level * 40;
            }
            level = wizard_records[combat_attacker].spell_books[4];
            if (mode == 2 || mode == 4 || mode == 3) {
                level = 0;
            }
            if (level > 0) {
                spell_a1 = level * 75;
                spell_a3 = level * 15;
            }
            spell_a1 /= 10;
            spell_a2 /= 10;
            spell_a3 /= 20;
        }
    } else {
        mana_a = 0;
    }
    if (combat_defender < num_players) {
        mana_b = 10L * wizard_records[combat_defender].mana / FUN_84EAD(combat_defender);
        if (wizard_records[combat_defender].skill < mana_b) {
            mana_b = wizard_records[combat_defender].skill;
        }
        spend_b = wizard_records[combat_defender].skill / 3;
        if (spend_b > mana_b) {
            spend_b = mana_b;
        }
        spell_b1 = 0;
        spell_b2 = 0;
        spell_b3 = 0;
        if (mana_b >= 10) {
            level = wizard_records[combat_defender].spell_books[0];
            if (level > 0) {
                spell_b1 = level * 50;
                spell_b2 = level * 10;
                spell_b3 = level * 25;
            }
            level = wizard_records[combat_defender].spell_books[1];
            if (level > 0) {
                spell_b1 = level * 75;
                spell_b3 = level * 25;
            }
            level = wizard_records[combat_defender].spell_books[2];
            if (level > 0) {
                spell_b1 = level * 100;
                spell_b2 = level * 30;
            }
            level = wizard_records[combat_defender].spell_books[3];
            if (level > 0) {
                spell_b2 = level * 15;
                spell_b3 = level * 40;
            }
            level = wizard_records[combat_defender].spell_books[4];
            if (level > 0) {
                spell_b1 = level * 75;
                spell_b3 = level * 15;
            }
            spell_b1 /= 10;
            spell_b2 /= 10;
            spell_b3 /= 20;
        }
    } else {
        mana_b = 0;
    }
    attack_a0 = attack_a;
    attack_b0 = attack_b;
    if (combat_attacker != 0 && combat_defender != 0) {
        if (combat_attacker != 5) {
            bonus_a2 += bonus_a2 / 2;
            bonus_a1 += bonus_a1 / 2;
            bonus_a3 += bonus_a3 / 2;
            attack_a0 += attack_a0 / 2;
            attack_a += attack_a / 2;
            melee_a += melee_a / 2;
            ranged_a += ranged_a / 2;
            spell_a1 += spell_a1 / 2;
            spell_a2 += spell_a2 / 2;
            spell_a3 += spell_a3 / 2;
        }
        if (combat_defender != 5) {
            bonus_b2 += bonus_b2 / 2;
            bonus_b1 += bonus_b1 / 2;
            bonus_b3 += bonus_b3 / 2;
            attack_b0 += attack_b0 / 2;
            attack_b += attack_b / 2;
            melee_b += melee_b / 2;
            ranged_b += ranged_b / 2;
            spell_b1 += spell_b1 / 2;
            spell_b2 += spell_b2 / 2;
            spell_b3 += spell_b3 / 2;
        }
    }
    for (i = 0; i < 3 && (ranged_a > 10 || ranged_b > 10) && attack_a > 0 && attack_b > 0; i++) {
        if (mana_a > 10) {
            bonus_a1 = spell_a1 * spend_a / 5;
            bonus_a2 = spell_a2 * spend_a / 5;
            bonus_a3 = spell_a3 * spend_a / 5;
            bonus_a1 += (int)(ranged_a * bonus_a2 / 100);
            spell_a3 = spell_a3 / 2;
            wizard_records[combat_attacker].mana -= FUN_84EAD(combat_attacker) * spend_a / 10;
            mana_a -= spend_a;
            if (spend_a > mana_a) {
                spend_a = mana_a;
            }
        } else {
            bonus_a2 = 0;
            bonus_a1 = 0;
            bonus_a3 = 0;
        }
        if (mana_b > 10) {
            bonus_b1 = spell_b1 * spend_b / 5;
            bonus_b2 = spell_b2 * spend_b / 5;
            bonus_b3 = spell_b3 * spend_b / 5;
            bonus_b1 = ranged_b * bonus_b2 / 100;
            spell_b3 = spell_b3 / 2;
            wizard_records[combat_defender].mana -= FUN_84EAD(combat_defender) * spend_b / 10;
            mana_b -= spend_b;
            if (spend_b > mana_b) {
                spend_b = mana_b;
            }
        } else {
            bonus_b2 = 0;
            bonus_b1 = 0;
            bonus_b3 = 0;
        }
        damage_b = FUN_0FFA8(10) * (ranged_a + bonus_a1) / 100;
        damage_a = FUN_0FFA8(10) * (ranged_b + bonus_b1) / 100;
        attack_a += bonus_a3;
        attack_b += bonus_b3;
        ranged_a -= ranged_a * damage_a / attack_a;
        ranged_b -= ranged_b * damage_b / attack_b;
        melee_a -= melee_a * damage_a / attack_a;
        melee_b -= melee_b * damage_b / attack_b;
        attack_a -= damage_a;
        attack_b -= damage_b;
        if (ranged_a < 0) {
            ranged_a = 0;
        }
        if (ranged_b < 0) {
            ranged_b = 0;
        }
    }
    while (melee_a > 10 && melee_b > 10) {
        if (mana_a > 10) {
            bonus_a1 = spell_a1 * spend_a / 5;
            bonus_a2 = spell_a2 * spend_a / 5;
            bonus_a3 = spell_a2 * spend_a / 5;
            bonus_a1 += (int)(ranged_a * bonus_a2 / 100);
            wizard_records[combat_attacker].mana -= FUN_84EAD(combat_attacker) * spend_a / 10;
            mana_a -= spend_a / 2;
            if (mana_a / 2 < spend_a) {
                spend_a = mana_a / 2;
            }
        } else {
            bonus_a2 = 0;
            bonus_a1 = 0;
            bonus_a3 = 0;
        }
        if (mana_b > 10) {
            bonus_b1 = spell_b1 * spend_b / 5;
            bonus_b2 = spell_b2 * spend_b / 5;
            bonus_b3 = spell_b2 * spend_b / 5;
            bonus_b1 = ranged_b * bonus_b2 / 100;
            wizard_records[combat_defender].mana -= FUN_84EAD(combat_defender) * spend_b / 10;
            mana_b -= spend_b / 2;
            if (mana_b / 2 < spend_b) {
                spend_b = mana_b / 2;
            }
        } else {
            bonus_b2 = 0;
            bonus_b1 = 0;
            bonus_b3 = 0;
        }
        damage_b = FUN_0FFA8(10) * (melee_a + bonus_a1) / 100;
        damage_a = FUN_0FFA8(10) * (melee_b + bonus_b1) / 100;
        attack_a += bonus_a3;
        attack_b += bonus_b3;
        melee_a -= melee_a * damage_a / attack_a;
        melee_b -= melee_b * damage_b / attack_b;
        attack_a -= damage_a;
        attack_b -= damage_b;
    }
    if (melee_a > 10) {
        winner = combat_attacker;
        percent = attack_a * 100 / attack_a0;
        limit = (long)hp_a * percent / 100;
        budget = hp_a;
    } else if (melee_b > 10) {
        winner = combat_defender;
        percent = attack_b * 100 / attack_b0;
        limit = (long)hp_b * percent / 100;
        budget = hp_b;
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != winner) {
            battle_units[i].status = 4;
            weights[i] = 0;
        }
    }
    args[0] = 3;
    args[1] = 0;
    args[2] = 0;
    if (winner != -1) {
        for (last = -1; budget > limit; budget -= 3) {
            pick = last > -1 ? last : FUN_06F96(weights, num_battle_units);
            weights[pick] += 50;
            FUN_87389(pick, args);
            if (battle_units[pick].status > 0) {
                weights[pick] = 0;
                last = -1;
            } else {
                last = pick;
            }
        }
    }
    if (winner == 0) {
        last = 6;
    } else {
        last = 7;
    }
    FUN_9BCE0(winner, arg5, arg6, last);
    if (winner == combat_attacker) {
        return 1;
    } else {
        return 0;
    }
}
void far FUN_7FCBA(int unit, int amount, int flag)
{
    int rest;
    int total;
    int saved;
    int vals[3];
    int i;

    total = battle_units[unit].damage[1] + battle_units[unit].damage[0];
    rest = 0;
    if (!flag && amount > total) {
        amount = total;
    }
    vals[0] = battle_units[unit].damage[0];
    vals[1] = battle_units[unit].damage[1];
    vals[2] = battle_units[unit].damage[2];
    vals[0] -= amount;
    if (vals[0] < 0) {
        vals[1] += vals[0];
        vals[0] = 0;
        if (vals[1] < 0) {
            vals[1] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        battle_units[unit].damage[i] = vals[i];
    }
    battle_units[unit].front_figure_damage -= amount;
    if (battle_units[unit].front_figure_damage < 0) {
        rest = battle_units[unit].front_figure_damage;
        battle_units[unit].front_figure_damage = 0;
        while (rest < 0 && battle_units[unit].max_figures > battle_units[unit].figures) {
            battle_units[unit].figures++;
            rest += battle_units[unit].hit_points;
        }
        if (rest > 0) {
            battle_units[unit].front_figure_damage = rest;
        }
    }
    if (!flag && rest < 0) {
        rest = 0;
    }
    rest = abs(rest);
    if (battle_units[unit].max_figures <= rest) {
        battle_units[unit].extra_hit_points += rest / battle_units[unit].max_figures;
    }
    saved = battle_units[unit].moves;
    FUN_8EDFD(&battle_units[unit]);
    FUN_8FF09(&battle_units[unit]);
    battle_units[unit].moves = saved;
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

