/*
 * Strategic combat: battles settled without the combat map, and the worth of a unit's attacks and
 * defense by which they are.
 */
#include "GLOBALS.H"
int far *leadership_bonus;    /* per player: best Leadership attack bonus in this combat */
int far *resistance_to_all_bonus;    /* per player: best Resistance To All / Prayermaster bonus, plus holy_bonus */
int far *holy_bonus;    /* per player: best Holy Bonus in this combat */
int far *unused_C8A2;

/* Sets up strategic combat's tables in screen_space: battle_units, cleared
   combat_wide_enchantments, unused_C8A2 (which nothing reads) and the per-player holy, resistance and
   leadership bonuses. */
void far Allocate_Strategic_Combat_Tables(void)
{
    int i;

    battle_units = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 0xF9));
    combat_wide_enchantments = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 3));
    for (i = 0; i < NUM_COMBAT_WIDE; i++) {
        combat_wide_enchantments[i] = 0;
    }
    unused_C8A2 = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 4));
    holy_bonus = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 3));
    resistance_to_all_bonus = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 3));
    leadership_bonus = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 3));
}

/*
 * Strategic combat: fights the attack of the stack units[num_attackers] on the square x, y, plane
 * without the combat map, by each side's strength ratings and the spells its wizard's mana buys, then
 * kills the loser's units, hurts the winner's and settles the combat; returns 1 if the attacker won.
 * Settle_Combat_Results fills num_items and items with the slain heroes' items.
 * Changed in CP 1.60 (W112FEAT): each hit picks its unit anew, instead of staying on one unit until
 * it dies.
 * Changed in CP 1.60 (W309FEAT): heroes are the least likely units to take the winner's hits.
 * Changed in CP 1.60 (W381FEAT): a winner with Create Undead or Life Steal units raises undead from
 * the slain losers, up to a total cost of those units' costs plus its wizard's skill times its
 * Death books over 5.
 * Changed in CP 1.60 (W539): the strengths count To Hit, To Melee, To Range and To Defend, spell
 * healing no longer halves in each ranged round, and ranged fire lasts up to 10 rounds instead of
 * 3.
 */
int far Resolve_Strategic_Combat(int *units, int num_attackers, int x, int y, int plane, int *num_items, int *items)
{
    register int i;
    int books;
    int winner;
    int unused_num_defenders;
    int unit;
    int last_hit;           /* the unit hit last, while still alive; later the combat report's heading */
    int pick;
    int damage[NUM_DAMAGE_KINDS];
    int terrain;
    /* a side's defense is the sum of its units' Defense_Rating: its staying power, which damage
       wears down; ranged and melee are its Ranged_ and Melee_Attack_Rating */
    long attacker_defense;
    long defender_defense;
    long attacker_melee;
    long attacker_ranged;
    long attacker_start_defense;
    long defender_melee;
    long defender_ranged;
    long defender_start_defense;
    long defender_damage;
    long attacker_damage;
    int attacker_hit_points;
    int defender_hit_points;
    int hit_points_left;
    int hit_points_kept;
    int defense_percent;
    int value;
    /* a side's spells: the mana its wizard can spend at combat cost, at most its casting skill; the
       share spent each round; and, from the spell books, damage, a percent boost to its ranged
       attack's damage, and healing of its defense */
    int attacker_mana;
    int defender_mana;
    int attacker_spell_damage;
    int defender_spell_damage;
    int attacker_spell_boost;
    int defender_spell_boost;
    int attacker_spell_healing;
    int defender_spell_healing;
    int attacker_spend;
    int defender_spend;
    int attacker_boost;
    int defender_boost;
    int attacker_healing;
    int defender_healing;
    int attacker_bonus_damage;
    int defender_bonus_damage;
    int weights[MAX_BATTLE_UNITS];        /* each battle unit's chance to take the winner's hits */

    attacker_boost = 0;
    attacker_bonus_damage = 0;
    attacker_healing = 0;
    defender_boost = 0;
    defender_bonus_damage = 0;
    defender_healing = 0;
    Set_Draw_To_Back_Page();
    Reset_Screen_Space();
    Redraw_Main_Screen();
    Save_Back_Page_To_Page_2();
    combat_x = x;
    combat_y = y;
    combat_plane = plane;
    unused_num_defenders = 0;
    num_battle_units = 0;
    Allocate_Strategic_Combat_Tables();
    terrain = Get_Combat_Terrain(x, y, plane, 1);
    /* BUG: in a strategic combat at a Tower of Wizardry, the defending units that entered it from
       the other plane take no part: they neither fight nor die, and a winning attacker moves in
       beside them. A unit is taken as a defender only if its plane is plane, without testing
       in_tower, though a unit in a Tower stands on both planes. Fixed in CP 1.60 (W469FIX). */
    for (i = unit_count - 1; i >= 0; i--) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane
            && unit_list[i].owner != unit_list[units[0]].owner) {
            unused_num_defenders++;
            combat_defender = unit_list[i].owner;
            Load_Battle_Unit(i, &battle_units[num_battle_units]);
            if (battle_units[num_battle_units].owner == PLAYER_NONE) {
                battle_units[num_battle_units].owner = PLAYER_UNOWNED;
            }
            num_battle_units++;
        }
    }
    for (i = 0; i < num_attackers; i++) {
        unit = units[i];
        combat_attacker = unit_list[unit].owner;
        Load_Battle_Unit(unit, &battle_units[num_battle_units]);
        num_battle_units++;
    }
    Calc_Combat_Bonuses(terrain);
    for (i = 0; i < num_battle_units; i++) {
        Apply_Combat_Effects(&battle_units[i]);
    }
    if (terrain == COMBAT_TERRAIN_WATER) {
        num_attackers -= Keep_Units_Aboard_Ships(combat_attacker);
        unused_num_defenders -= Keep_Units_Aboard_Ships(combat_defender);
    }
    attacker_start_defense = 0;
    defender_start_defense = 0;
    attacker_defense = 0;
    defender_defense = 0;
    attacker_melee = 0;
    defender_melee = 0;
    attacker_ranged = 0;
    defender_ranged = 0;
    attacker_hit_points = 0;
    defender_hit_points = 0;
    if (combat_attacker < 0 || combat_attacker > PLAYER_NEUTRAL) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == combat_attacker) {
                battle_units[i].status = BATTLE_GONE;
            }
        }
    }
    if (combat_defender < 0 || combat_defender > PLAYER_NEUTRAL) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == combat_defender) {
                battle_units[i].status = BATTLE_GONE;
            }
        }
    }
    /* BUG: on water, the winner's units left aboard ship can draw its hits, which are then lost, and
       then the later hits can all fall on the defender's first battle unit, lost as well once it is
       out of play: a winning attacker can come out of the combat unhurt. Only the units in play
       (BATTLE_ACTIVE) get a weight; the others keep stack garbage in weights, which Pick_By_Weight
       may pick, and which is often so large that its halving leaves the weights in play at 0, so
       that it picks battle unit 0; Apply_Battle_Unit_Damage ignores a unit not in play. */
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE) {
            /* BUG: the winner's hero with a defense above 30, as from Agility and good armor, is the
               first to take its side's hits, all of them until it dies, not the last. Its weight is
               below 0, which Pick_By_Weight takes for the largest there is, halving the weights until
               the others' are 0. Fixed in CP 1.60 (W111FIX), which weighs a unit by its cost instead:
               55 less a tenth of it, but at least 5. */
            weights[i] = 30 - battle_units[i].defense;
            if (battle_units[i].owner == combat_attacker) {
                value = battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
                attacker_defense += Defense_Rating(value, battle_units[i].defense);
                if (Battle_Unit_Has_Ranged_Attack(i)) {
                    attacker_ranged += Ranged_Attack_Rating(battle_units[i].range, battle_units[i].figures,
                        battle_units[i].attack_flags | battle_units[i].ranged_attack_flags);
                }
                if (battle_units[i].ranged_attack_type >= RANGED_THROWN) {  /* Thrown, Breath or Gaze */
                    value = battle_units[i].range;
                } else {
                    value = 0;
                }
                attacker_melee += Melee_Attack_Rating(battle_units[i].melee, value, battle_units[i].figures,
                    battle_units[i].attack_flags | battle_units[i].melee_attack_flags,
                    battle_units[i].ranged_attack_type);
                attacker_hit_points += battle_units[i].hit_points * battle_units[i].figures
                    - battle_units[i].front_figure_damage;
            } else {
                value = battle_units[i].hit_points * battle_units[i].figures - battle_units[i].front_figure_damage;
                defender_defense += Defense_Rating(value, battle_units[i].defense);
                if (Battle_Unit_Has_Ranged_Attack(i)) {
                    defender_ranged += Ranged_Attack_Rating(battle_units[i].range, battle_units[i].figures,
                        battle_units[i].attack_flags | battle_units[i].ranged_attack_flags);
                }
                if (battle_units[i].ranged_attack_type >= RANGED_THROWN) {
                    value = battle_units[i].range;
                } else {
                    value = 0;
                }
                defender_melee += Melee_Attack_Rating(battle_units[i].melee, value, battle_units[i].figures,
                    battle_units[i].attack_flags | battle_units[i].melee_attack_flags,
                    battle_units[i].ranged_attack_type);
                defender_hit_points += battle_units[i].hit_points * battle_units[i].figures
                    - battle_units[i].front_figure_damage;
            }
        }
    }
    /* BUG: of each kind of spell, a wizard's damage, boost and healing come from only the last realm
       it has books in: a single Death book takes away all the healing of its Life books. "=" where
       "+=" is meant, for both sides: each realm with books sets attacker_spell_damage, _boost and
       _healing afresh, and one Death book's 15 healing is 0 after the / 20. Fixed in CP 1.60
       (IW052). */
    /* the spell books by realm: Nature, Sorcery, Chaos, Life, Death; of each kind of spell, the last
       realm with books that gives it sets it. A node bars the
       attacker's other realms. */
    if (combat_attacker < num_players) {
        attacker_mana = 10L * wizard_records[combat_attacker].mana / Combat_Cost_Multiplier(combat_attacker);
        if (wizard_records[combat_attacker].skill < attacker_mana) {
            attacker_mana = wizard_records[combat_attacker].skill;
        }
        attacker_spend = wizard_records[combat_attacker].skill / 3;
        if (attacker_spend > attacker_mana) {
            attacker_spend = attacker_mana;
        }
        attacker_spell_damage = 0;
        attacker_spell_boost = 0;
        attacker_spell_healing = 0;
        if (attacker_mana >= 10) {
            books = wizard_records[combat_attacker].spell_books[REALM_NATURE];
            if (terrain == COMBAT_TERRAIN_SORCERY_NODE || terrain == COMBAT_TERRAIN_CHAOS_NODE) {
                books = 0;
            }
            if (books > 0) {
                attacker_spell_damage = books * 50;
                attacker_spell_boost = books * 10;
                attacker_spell_healing = books * 25;
            }
            books = wizard_records[combat_attacker].spell_books[REALM_SORCERY];
            if (terrain == COMBAT_TERRAIN_NATURE_NODE || terrain == COMBAT_TERRAIN_CHAOS_NODE) {
                books = 0;
            }
            if (books > 0) {
                attacker_spell_damage = books * 75;
                attacker_spell_healing = books * 25;
            }
            books = wizard_records[combat_attacker].spell_books[REALM_CHAOS];
            if (terrain == COMBAT_TERRAIN_SORCERY_NODE || terrain == COMBAT_TERRAIN_NATURE_NODE) {
                books = 0;
            }
            if (books > 0) {
                attacker_spell_damage = books * 100;
                attacker_spell_boost = books * 30;
            }
            books = wizard_records[combat_attacker].spell_books[REALM_LIFE];
            if (terrain == COMBAT_TERRAIN_SORCERY_NODE || terrain == COMBAT_TERRAIN_CHAOS_NODE
                || terrain == COMBAT_TERRAIN_NATURE_NODE) {
                books = 0;
            }
            if (books > 0) {
                attacker_spell_boost = books * 15;
                attacker_spell_healing = books * 40;
            }
            books = wizard_records[combat_attacker].spell_books[REALM_DEATH];
            if (terrain == COMBAT_TERRAIN_SORCERY_NODE || terrain == COMBAT_TERRAIN_CHAOS_NODE
                || terrain == COMBAT_TERRAIN_NATURE_NODE) {
                books = 0;
            }
            if (books > 0) {
                attacker_spell_damage = books * 75;
                attacker_spell_healing = books * 15;
            }
            attacker_spell_damage /= 10;
            attacker_spell_boost /= 10;
            attacker_spell_healing /= 20;
        }
    } else {
        attacker_mana = 0;
    }
    /* the defender's spells, by the same sums; no node bars any of its realms */
    if (combat_defender < num_players) {
        defender_mana = 10L * wizard_records[combat_defender].mana / Combat_Cost_Multiplier(combat_defender);
        if (wizard_records[combat_defender].skill < defender_mana) {
            defender_mana = wizard_records[combat_defender].skill;
        }
        defender_spend = wizard_records[combat_defender].skill / 3;
        if (defender_spend > defender_mana) {
            defender_spend = defender_mana;
        }
        defender_spell_damage = 0;
        defender_spell_boost = 0;
        defender_spell_healing = 0;
        if (defender_mana >= 10) {
            books = wizard_records[combat_defender].spell_books[REALM_NATURE];
            if (books > 0) {
                defender_spell_damage = books * 50;
                defender_spell_boost = books * 10;
                defender_spell_healing = books * 25;
            }
            books = wizard_records[combat_defender].spell_books[REALM_SORCERY];
            if (books > 0) {
                defender_spell_damage = books * 75;
                defender_spell_healing = books * 25;
            }
            books = wizard_records[combat_defender].spell_books[REALM_CHAOS];
            if (books > 0) {
                defender_spell_damage = books * 100;
                defender_spell_boost = books * 30;
            }
            books = wizard_records[combat_defender].spell_books[REALM_LIFE];
            if (books > 0) {
                defender_spell_boost = books * 15;
                defender_spell_healing = books * 40;
            }
            books = wizard_records[combat_defender].spell_books[REALM_DEATH];
            if (books > 0) {
                defender_spell_damage = books * 75;
                defender_spell_healing = books * 15;
            }
            defender_spell_damage /= 10;
            defender_spell_boost /= 10;
            defender_spell_healing /= 20;
        }
    } else {
        defender_mana = 0;
    }
    attacker_start_defense = attacker_defense;
    defender_start_defense = defender_defense;
    /* with the human player not in the combat, a computer wizard's side counts half again */
    if (combat_attacker != PLAYER_HUMAN && combat_defender != PLAYER_HUMAN) {
        if (combat_attacker != PLAYER_NEUTRAL) {
            attacker_boost += attacker_boost / 2;
            attacker_bonus_damage += attacker_bonus_damage / 2;
            attacker_healing += attacker_healing / 2;
            attacker_start_defense += attacker_start_defense / 2;
            attacker_defense += attacker_defense / 2;
            attacker_melee += attacker_melee / 2;
            attacker_ranged += attacker_ranged / 2;
            attacker_spell_damage += attacker_spell_damage / 2;
            attacker_spell_boost += attacker_spell_boost / 2;
            attacker_spell_healing += attacker_spell_healing / 2;
        }
        if (combat_defender != PLAYER_NEUTRAL) {
            defender_boost += defender_boost / 2;
            defender_bonus_damage += defender_bonus_damage / 2;
            defender_healing += defender_healing / 2;
            defender_start_defense += defender_start_defense / 2;
            defender_defense += defender_defense / 2;
            defender_melee += defender_melee / 2;
            defender_ranged += defender_ranged / 2;
            defender_spell_damage += defender_spell_damage / 2;
            defender_spell_boost += defender_spell_boost / 2;
            defender_spell_healing += defender_spell_healing / 2;
        }
    }
    /* up to three rounds of ranged fire */
    for (i = 0; i < 3 && (attacker_ranged > 10 || defender_ranged > 10) && attacker_defense > 0
        && defender_defense > 0; i++) {
        if (attacker_mana > 10) {
            /* BUG: a wizard with many spell books and a high casting skill casts spells that do too
               little or, turned negative, work against its own side. Spell damage (and boost and
               healing) times spend is an int product, here and in the melee rounds, and wraps past
               32767. Fixed in CP 1.60 (W654FIX). */
            attacker_bonus_damage = attacker_spell_damage * attacker_spend / 5;
            attacker_boost = attacker_spell_boost * attacker_spend / 5;
            attacker_healing = attacker_spell_healing * attacker_spend / 5;
            attacker_bonus_damage += (int)(attacker_ranged * attacker_boost / 100);
            attacker_spell_healing /= 2;
            wizard_records[combat_attacker].mana -= Combat_Cost_Multiplier(combat_attacker) * attacker_spend / 10;
            attacker_mana -= attacker_spend;
            if (attacker_spend > attacker_mana) {
                attacker_spend = attacker_mana;
            }
        } else {
            attacker_boost = 0;
            attacker_bonus_damage = 0;
            attacker_healing = 0;
        }
        if (defender_mana > 10) {
            defender_bonus_damage = defender_spell_damage * defender_spend / 5;
            defender_boost = defender_spell_boost * defender_spend / 5;
            defender_healing = defender_spell_healing * defender_spend / 5;
            /* BUG: a defending wizard's spells add no damage in the ranged rounds; only their
               percent boost to its side's ranged attack counts. "=" where the attacker's has "+=":
               the boost's damage replaces defender_bonus_damage. Fixed in CP 1.60 (IW051). */
            defender_bonus_damage = defender_ranged * defender_boost / 100;
            defender_spell_healing /= 2;
            wizard_records[combat_defender].mana -= Combat_Cost_Multiplier(combat_defender) * defender_spend / 10;
            defender_mana -= defender_spend;
            if (defender_spend > defender_mana) {
                defender_spend = defender_mana;
            }
        } else {
            defender_boost = 0;
            defender_bonus_damage = 0;
            defender_healing = 0;
        }
        defender_damage = Roll_Die(10) * (attacker_ranged + attacker_bonus_damage) / 100;
        attacker_damage = Roll_Die(10) * (defender_ranged + defender_bonus_damage) / 100;
        attacker_defense += attacker_healing;
        defender_defense += defender_healing;
        attacker_ranged -= attacker_ranged * attacker_damage / attacker_defense;
        defender_ranged -= defender_ranged * defender_damage / defender_defense;
        attacker_melee -= attacker_melee * attacker_damage / attacker_defense;
        defender_melee -= defender_melee * defender_damage / defender_defense;
        attacker_defense -= attacker_damage;
        defender_defense -= defender_damage;
        if (attacker_ranged < 0) {
            attacker_ranged = 0;
        }
        if (defender_ranged < 0) {
            defender_ranged = 0;
        }
    }
    /* melee rounds until one side's melee is spent */
    /* BUG: a hero of very high defense, 38 or more with 17 hit points, may beat any army alone and
       unhurt. Its Defense_Rating is an int, which passes 32767 and turns negative; a side whose
       defense is below 0 gains melee from the damage it takes instead of losing it. */
    while (attacker_melee > 10 && defender_melee > 10) {
        if (attacker_mana > 10) {
            attacker_bonus_damage = attacker_spell_damage * attacker_spend / 5;
            attacker_boost = attacker_spell_boost * attacker_spend / 5;
            /* BUG: in the melee rounds a wizard's spells heal by their boost, not their healing,
               and the boost raises its side's ranged attack, not its melee. The healing comes from
               attacker_spell_boost, not attacker_spell_healing, here and for the defender, and the
               boost below multiplies attacker_ranged. */
            attacker_healing = attacker_spell_boost * attacker_spend / 5;
            attacker_bonus_damage += (int)(attacker_ranged * attacker_boost / 100);
            /* BUG: a long melee can cost a wizard more mana than it could spend, and leave its mana
               below 0. The wizard pays for the whole spend, but only half of it comes off
               attacker_mana, here and for the defender. Fixed in CP 1.60 (IW051). */
            wizard_records[combat_attacker].mana -= Combat_Cost_Multiplier(combat_attacker) * attacker_spend / 10;
            attacker_mana -= attacker_spend / 2;
            if (attacker_mana / 2 < attacker_spend) {
                attacker_spend = attacker_mana / 2;
            }
        } else {
            attacker_boost = 0;
            attacker_bonus_damage = 0;
            attacker_healing = 0;
        }
        if (defender_mana > 10) {
            defender_bonus_damage = defender_spell_damage * defender_spend / 5;
            defender_boost = defender_spell_boost * defender_spend / 5;
            defender_healing = defender_spell_boost * defender_spend / 5;
            /* BUG: a defending wizard's spells add no damage in the melee rounds either. "=" again:
               the boost's damage replaces defender_bonus_damage. Fixed in CP 1.60 (IW051). */
            defender_bonus_damage = defender_ranged * defender_boost / 100;
            wizard_records[combat_defender].mana -= Combat_Cost_Multiplier(combat_defender) * defender_spend / 10;
            defender_mana -= defender_spend / 2;
            if (defender_mana / 2 < defender_spend) {
                defender_spend = defender_mana / 2;
            }
        } else {
            defender_boost = 0;
            defender_bonus_damage = 0;
            defender_healing = 0;
        }
        defender_damage = Roll_Die(10) * (attacker_melee + attacker_bonus_damage) / 100;
        attacker_damage = Roll_Die(10) * (defender_melee + defender_bonus_damage) / 100;
        attacker_defense += attacker_healing;
        defender_defense += defender_healing;
        attacker_melee -= attacker_melee * attacker_damage / attacker_defense;
        defender_melee -= defender_melee * defender_damage / defender_defense;
        attacker_defense -= attacker_damage;
        defender_defense -= defender_damage;
    }
    /* the winner keeps the share of its hit points that its defense kept */
    /* BUG: when both sides' melee is spent in the same round, or neither side had any (Settlers
       attacking Settlers), both sides are destroyed. winner is then never set and keeps stack
       garbage, which is hardly ever either side's number, so every unit counts as the loser's, and
       the fame for a win over four or more units is added at a stray place in memory. */
    if (attacker_melee > 10) {
        winner = combat_attacker;
        defense_percent = attacker_defense * 100 / attacker_start_defense;
        hit_points_kept = (long)attacker_hit_points * defense_percent / 100;
        hit_points_left = attacker_hit_points;
    } else if (defender_melee > 10) {
        winner = combat_defender;
        defense_percent = defender_defense * 100 / defender_start_defense;
        hit_points_kept = (long)defender_hit_points * defense_percent / 100;
        hit_points_left = defender_hit_points;
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != winner) {
            battle_units[i].status = BATTLE_DEAD;
            weights[i] = 0;
        }
    }
    /* 3 normal damage a hit, on a unit picked by weight, again on it while it lives */
    damage[DAMAGE_NORMAL] = 3;
    damage[DAMAGE_RAISES_UNDEAD] = 0;
    damage[DAMAGE_IRREVERSIBLE] = 0;
    if (winner != PLAYER_NONE) {
        for (last_hit = -1; hit_points_left > hit_points_kept; hit_points_left -= 3) {
            pick = last_hit > -1 ? last_hit : Pick_By_Weight(weights, num_battle_units);
            weights[pick] += 50;
            Apply_Battle_Unit_Damage(pick, damage);
            if (battle_units[pick].status > BATTLE_ACTIVE) {
                weights[pick] = 0;
                last_hit = -1;
            } else {
                last_hit = pick;
            }
        }
    }
    if (winner == PLAYER_HUMAN) {
        last_hit = COMBAT_REPORT_WON_2;
    } else {
        last_hit = COMBAT_REPORT_LOST_2;
    }
    Settle_Combat_Results(winner, num_items, items, last_hit);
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
    int damage[NUM_DAMAGE_KINDS];
    int i;

    healable = battle_units[unit].damage[DAMAGE_RAISES_UNDEAD] + battle_units[unit].damage[DAMAGE_NORMAL];
    leftover = 0;
    if (!life_steal && amount > healable) {
        amount = healable;
    }
    damage[DAMAGE_NORMAL] = battle_units[unit].damage[DAMAGE_NORMAL];
    damage[DAMAGE_RAISES_UNDEAD] = battle_units[unit].damage[DAMAGE_RAISES_UNDEAD];
    damage[DAMAGE_IRREVERSIBLE] = battle_units[unit].damage[DAMAGE_IRREVERSIBLE];
    damage[DAMAGE_NORMAL] -= amount;
    if (damage[DAMAGE_NORMAL] < 0) {
        damage[DAMAGE_RAISES_UNDEAD] += damage[DAMAGE_NORMAL];
        damage[DAMAGE_NORMAL] = 0;
        if (damage[DAMAGE_RAISES_UNDEAD] < 0) {
            damage[DAMAGE_RAISES_UNDEAD] = 0;
        }
    }
    for (i = 0; i < NUM_DAMAGE_KINDS; i++) {
        battle_units[unit].damage[i] = damage[i];
    }
    battle_units[unit].front_figure_damage -= amount;
    if (battle_units[unit].front_figure_damage < 0) {
        leftover = battle_units[unit].front_figure_damage;
        battle_units[unit].front_figure_damage = 0;
        /* BUG: Life Steal and Life Drain bring back figures that irreversible damage slew. With
           life_steal the amount is not capped at damage[DAMAGE_NORMAL] + damage[DAMAGE_RAISES_UNDEAD], so
           the figures revived include those damage[DAMAGE_IRREVERSIBLE] still counts. Fixed in CP 1.60 (W700FIX). */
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
    /* BUG: healing that brings back a figure, Life Steal or not, can also give every figure extra
       hit points: the unit heals by more than the amount, and later healing can lift it above its
       full hit points. A revived figure's remaining damage (leftover > 0) is spread over
       max_figures into extra_hit_points as well as kept as front_figure_damage. Fixed in CP 1.60
       (W113FIX). */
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
   scaled by its defense (x1/2 to x4/5 for 0-3, x(defense-2)^2/2 above).
   Changed in CP 1.60 (W114AI): a unit's defense rating is its hit points times 4 times its defense
   plus 4, a negative defense counting as 0, instead of three times its hit points scaled by a table
   of its defense.
   Changed in CP 1.60 (W539): each point of To Defend raises the defense rating by a third. */
int far Defense_Rating(int hit_points, int defense)
{
    int result;

    result = hit_points * 3;
    if (defense > 3) {
        result *= (defense - 2) * (defense - 2) / 2;
    } else {
        switch (defense) {
        case 0:
            result /= 2;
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
   figures, doubled by Automatic Damage, else raised a quarter by Armor Piercing, raised by each
   Touch, Life Steal and Destruction, five times for Illusion, a quarter more for Eldritch Weapon;
   0 with no range.
   Changed in CP 1.60 (W482AI): Life Steal adds 100 a figure, Destruction 240, and Stoning and Death
   Touch 200, instead of 60.
   Changed in CP 1.60 (W539): each point of To Hit raises the worth by a third, before the touch
   attacks and gaze are added.
   Changed in CP 1.60 (W572FIX): Illusion doubles the worth as Automatic Damage does, instead of
   multiplying it by five, these doublings replace Armor Piercing's and Eldritch Weapon's quarter
   more, and they come before the touch attacks are added. */
int far Ranged_Attack_Rating(int range, int figures, int attack_flags)
{
    int result;

    result = 0;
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
        if (attack_flags & ABILITY_AUTOMATIC_DAMAGE) {
            result = result * 2;
        } else if (attack_flags & ABILITY_ARMOR_PIERCING) {
            result = result * 5 / 4;
        }
        if (attack_flags & ABILITY_POISON) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_LIFE_STEAL) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_DESTRUCTION) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_STONING_TOUCH) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_DEATH_TOUCH) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_ILLUSION) {
            result = result * 5;
        }
        if (attack_flags & ABILITY_ELDRITCH_WEAPON) {
            result = result * 5 / 4;
        }
    }
    return result;
}

/* A unit's melee attack worth for Strategic Combat and the AI's ratings: from its melee, figures and
   Thrown, Breath or Gaze range (0 if none), raised by its attack_flags bits as Ranged_Attack_Rating's
   and by First Strike, and by a Stoning, Doom or Death Gaze.
   Changed in CP 1.60 (W115AI): Life Steal adds 100 a figure instead of 60, and Stoning and Death
   Touch 200 instead of 60.
   Changed in CP 1.60 (W539): each point of To Hit raises the worth by a third, before the touch
   attacks and gaze are added.
   Changed in CP 1.60 (W572FIX): Illusion doubles the worth as Automatic Damage does, instead of
   multiplying it by five, these doublings replace Armor Piercing's and Eldritch Weapon's quarter
   more, and they come before the touch attacks are added. */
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
        if (attack_flags & ABILITY_AUTOMATIC_DAMAGE) {
            result = result * 2;
        } else if (attack_flags & ABILITY_ARMOR_PIERCING) {
            result = result * 5 / 4;
        }
        if (attack_flags & ABILITY_POISON) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_LIFE_STEAL) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_DESTRUCTION) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_STONING_TOUCH) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_DEATH_TOUCH) {
            result += figures * 60;
        }
        if (attack_flags & ABILITY_ILLUSION) {
            result = result * 5;
        }
        if (attack_flags & ABILITY_FIRST_STRIKE) {
            result = result * 5 / 4;
        }
        if (attack_flags & ABILITY_ELDRITCH_WEAPON) {
            result = result * 5 / 4;
        }
    }
    if (ranged_attack_type >= RANGED_STONING_GAZE) {  /* Stoning, Doom or Death Gaze */
        result += 300;
        if (ranged_attack_type == RANGED_DOOM_GAZE) {
            result += 900;
        }
    }
    return result;
}
