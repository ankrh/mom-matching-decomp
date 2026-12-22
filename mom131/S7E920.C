#include "MOM.H"
int far *leadership_bonus;    /* per player: best Leadership attack bonus in this combat */
int far *resistance_to_all_bonus;    /* per player: best Resistance To All / Prayermaster bonus, plus holy_bonus */
int far *holy_bonus;    /* per player: best Holy Bonus in this combat */
int far *g_C8A2;

/*
 * Allocates battle_units, combat_wide_enchantments (cleared, 30 bytes), g_C8A2, holy_bonus,
 * resistance_to_all_bonus and leadership_bonus from screen_space.
 */
void far FUN_7E920(void)
{
    int i;

    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 0xF9));
    combat_wide_enchantments = (signed char far *)Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 3));
    for (i = 0; i < 30; i++) {
        combat_wide_enchantments[i] = 0;
    }
    g_C8A2 = Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 4));
    holy_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 3));
    resistance_to_all_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 3));
    leadership_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 3));
}

/*
 * Auto-resolves a battle at x/y/plane: loads both sides' units into battle_units, sums their
 * strength (Defense_Rating, Ranged_Attack_Rating, Melee_Attack_Rating), trades ranged then melee
 * rounds with random damage and mana-funded spell bonuses, marks the losers' units (f_34 = 4),
 * deals hits to the winner's units by weighted pick, reports via FUN_9BCE0 and returns 1 if side
 * combat_attacker won.
 */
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
    Reset_Screen_Space();
    FUN_44927();
    Save_Back_Page_To_Page_2();
    combat_x = x;
    combat_y = y;
    combat_plane = plane;
    other_count = 0;
    num_battle_units = 0;
    FUN_7E920();
    mode = Get_Combat_Terrain(x, y, plane, 1);
    for (i = unit_count - 1; i >= 0; i--) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane
            && unit_list[i].owner != unit_list[units[0]].owner) {
            other_count++;
            combat_defender = unit_list[i].owner;
            Load_Battle_Unit(i, &battle_units[num_battle_units]);
            if (battle_units[num_battle_units].owner == -1) {
                battle_units[num_battle_units].owner = 6;
            }
            num_battle_units++;
        }
    }
    for (i = 0; i < count; i++) {
        unit = units[i];
        combat_attacker = unit_list[unit].owner;
        Load_Battle_Unit(unit, &battle_units[num_battle_units]);
        num_battle_units++;
    }
    Calc_Combat_Bonuses(mode);
    for (i = 0; i < num_battle_units; i++) {
        Apply_Combat_Effects(&battle_units[i]);
    }
    if (mode == 6) {
        count -= Keep_Units_Aboard_Ships(combat_attacker);
        other_count -= Keep_Units_Aboard_Ships(combat_defender);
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
                attack_a += Defense_Rating(tmp, battle_units[i].defense);
                if (Battle_Unit_Has_Ranged_Attack(i)) {
                    ranged_a += Ranged_Attack_Rating(battle_units[i].range, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].ranged_attack_flags);
                }
                if (battle_units[i].ranged_attack_type >= 100) {
                    tmp = battle_units[i].range;
                } else {
                    tmp = 0;
                }
                melee_a += Melee_Attack_Rating(battle_units[i].melee, tmp, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].melee_attack_flags, battle_units[i].ranged_attack_type);
                hp_a += battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
            } else {
                tmp = battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
                attack_b += Defense_Rating(tmp, battle_units[i].defense);
                if (Battle_Unit_Has_Ranged_Attack(i)) {
                    ranged_b += Ranged_Attack_Rating(battle_units[i].range, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].ranged_attack_flags);
                }
                if (battle_units[i].ranged_attack_type >= 100) {
                    tmp = battle_units[i].range;
                } else {
                    tmp = 0;
                }
                melee_b += Melee_Attack_Rating(battle_units[i].melee, tmp, battle_units[i].figures, battle_units[i].attack_flags | battle_units[i].melee_attack_flags, battle_units[i].ranged_attack_type);
                hp_b += battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
            }
        }
    }
    if (combat_attacker < num_players) {
        mana_a = 10L * wizard_records[combat_attacker].mana / Combat_Cost_Multiplier(combat_attacker);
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
        mana_b = 10L * wizard_records[combat_defender].mana / Combat_Cost_Multiplier(combat_defender);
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
            wizard_records[combat_attacker].mana -= Combat_Cost_Multiplier(combat_attacker) * spend_a / 10;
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
            wizard_records[combat_defender].mana -= Combat_Cost_Multiplier(combat_defender) * spend_b / 10;
            mana_b -= spend_b;
            if (spend_b > mana_b) {
                spend_b = mana_b;
            }
        } else {
            bonus_b2 = 0;
            bonus_b1 = 0;
            bonus_b3 = 0;
        }
        damage_b = Roll_Die(10) * (ranged_a + bonus_a1) / 100;
        damage_a = Roll_Die(10) * (ranged_b + bonus_b1) / 100;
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
            wizard_records[combat_attacker].mana -= Combat_Cost_Multiplier(combat_attacker) * spend_a / 10;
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
            wizard_records[combat_defender].mana -= Combat_Cost_Multiplier(combat_defender) * spend_b / 10;
            mana_b -= spend_b / 2;
            if (mana_b / 2 < spend_b) {
                spend_b = mana_b / 2;
            }
        } else {
            bonus_b2 = 0;
            bonus_b1 = 0;
            bonus_b3 = 0;
        }
        damage_b = Roll_Die(10) * (melee_a + bonus_a1) / 100;
        damage_a = Roll_Die(10) * (melee_b + bonus_b1) / 100;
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
            pick = last > -1 ? last : Pick_By_Weight(weights, num_battle_units);
            weights[pick] += 50;
            Apply_Battle_Unit_Damage(pick, args);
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
/*
 * Heals a battle unit by amount (Healing, Mass Healing, Regeneration, Life Steal, Life Drain): it
 * removes normal and undead-raising damage, never irreversible damage, and brings back fallen
 * figures. Unless life_steal, healing stops at full health; with it, the excess over full health,
 * spread over the figures, becomes extra hit points. The unit's moves left are kept.
 */
void far Heal_Battle_Unit(int unit, int amount, int life_steal)
{
    int leftover;
    int healable;
    int moves_left;
    int damage[3];
    int i;

    healable = battle_units[unit].damage[1] + battle_units[unit].damage[0];
    leftover = 0;
    if (!life_steal && amount > healable) {
        amount = healable;
    }
    damage[0] = battle_units[unit].damage[0];
    damage[1] = battle_units[unit].damage[1];
    damage[2] = battle_units[unit].damage[2];
    damage[0] -= amount;
    if (damage[0] < 0) {
        damage[1] += damage[0];
        damage[0] = 0;
        if (damage[1] < 0) {
            damage[1] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        battle_units[unit].damage[i] = damage[i];
    }
    battle_units[unit].front_figure_damage -= amount;
    if (battle_units[unit].front_figure_damage < 0) {
        leftover = battle_units[unit].front_figure_damage;
        battle_units[unit].front_figure_damage = 0;
        while (leftover < 0 && battle_units[unit].max_figures > battle_units[unit].figures) {
            battle_units[unit].figures++;
            leftover += battle_units[unit].hit_points;
        }
        if (leftover > 0) {
            battle_units[unit].front_figure_damage = leftover;
        }
    }
    if (!life_steal && leftover < 0) {
        leftover = 0;
    }
    /* quirk of the original: a revived figure's remaining damage also becomes extra hit points */
    leftover = abs(leftover);
    if (battle_units[unit].max_figures <= leftover) {
        battle_units[unit].extra_hit_points += leftover / battle_units[unit].max_figures;
    }
    moves_left = battle_units[unit].moves;
    Calculate_Battle_Unit_Stats(&battle_units[unit]);
    Apply_Combat_Effects(&battle_units[unit]);
    battle_units[unit].moves = moves_left;
}

/* A unit's defensive worth for Strategic Combat and the AI's ratings: its hit points * 3,
   scaled by its defense (x1/2 to x4/5 for 0-3, x(defense-2)^2/2 above). */
int far Defense_Rating(int hit_points, int defense)
{
    int result;

    result = hit_points * 3;
    if (defense > 3) {
        result *= (defense - 2) * (defense - 2) / 2;
    } else {
        switch (defense) {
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

/* A unit's ranged attack worth for Strategic Combat and the AI's ratings: from its range and
   figures, raised by its attack_flags bits; 0 with no range. */
int far Ranged_Attack_Rating(int range, int figures, int attack_flags)
{
    int result;

    result = 0;  /* needed for the bytes, though the return below makes it moot */
    if (range == 0) {
        return 0;
    }
    if (range > 3) {
        result = (range - 2) * figures * 20;
    } else {
        result = figures * 40;
        switch (range) {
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
    if (attack_flags > 0) {
        if (attack_flags & 0x10) {
            result = result * 2;
        } else if (attack_flags & 1) {
            result = result * 5 / 4;
        }
        if (attack_flags & 4) {
            result += figures * 60;
        }
        if (attack_flags & 8) {
            result += figures * 60;
        }
        if (attack_flags & 0x20) {
            result += figures * 60;
        }
        if (attack_flags & 0x80) {
            result += figures * 60;
        }
        if (attack_flags & 0x200) {
            result += figures * 60;
        }
        if (attack_flags & 0x40) {
            result = result * 5;
        }
        if (attack_flags & 0x4000) {
            result = result * 5 / 4;
        }
    }
    return result;
}

/* A unit's melee attack worth for Strategic Combat and the AI's ratings: from its melee, figures and
   Thrown, Breath or Gaze range (0 if none), raised by its attack_flags bits and Gazes. */
int far Melee_Attack_Rating(int melee, int thrown_range, int figures, int attack_flags, int ranged_attack_type)
{
    int result;
    int thrown;

    if (melee == 0) {
        return 0;
    }
    if (melee > 3) {
        result = (melee - 2) * figures * 20;
    } else {
        result = figures * 40;
        switch (melee) {
        case 0:  /* never reached, but its case is in the switch's table */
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
    thrown = 0;
    if (thrown_range > 0) {
        if (thrown_range > 3) {
            thrown = (thrown_range - 2) * figures * 30;
        } else {
            thrown = figures * 60;
            switch (thrown_range) {
            case 0:  /* never reached, but its case is in the switch's table */
                thrown = 0;
                break;
            case 1:
                thrown /= 7;
                break;
            case 2:
                thrown /= 3;
                break;
            case 3:
                thrown = thrown * 2 / 3;
                break;
            }
        }
    }
    result += thrown;
    if (attack_flags > 0) {
        if (attack_flags & 0x10) {
            result = result * 2;
        } else if (attack_flags & 1) {
            result = result * 5 / 4;
        }
        if (attack_flags & 4) {
            result += figures * 60;
        }
        if (attack_flags & 8) {
            result += figures * 60;
        }
        if (attack_flags & 0x20) {
            result += figures * 60;
        }
        if (attack_flags & 0x80) {
            result += figures * 60;
        }
        if (attack_flags & 0x200) {
            result += figures * 60;
        }
        if (attack_flags & 0x40) {
            result = result * 5;
        }
        if (attack_flags & 2) {
            result = result * 5 / 4;
        }
        if (attack_flags & 0x4000) {
            result = result * 5 / 4;
        }
    }
    if (ranged_attack_type >= 103) {  /* Stoning, Doom or Death Gaze */
        result += 300;
        if (ranged_attack_type == 104) {  /* Doom Gaze */
            result += 900;
        }
    }
    return result;
}

