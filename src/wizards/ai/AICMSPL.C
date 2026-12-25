/*
 * The computer's choice of spells in combat: which spell a wizard or unit casts, scored by the odds
 * and by what it would do to the units in play.
 */
#include "GLOBALS.H"

/*
 * Chooses the combat spell caster (a battle unit, or CASTER_WIZARD + player) casts for a computer player, or the human
 * on auto combat: of the spells it can afford (a wizard's at its Combat_Cost_Multiplier), the one
 * AI_Score_Combat_Spell scores highest at the player's Rate_Combat_Odds; 0, no spell, if none scores above 0.
 */
int far AI_Choose_Combat_Spell(int caster)
{
    int value;      /* the cost multiplier, then each spell's score */
    int best_score;
    int best_spell;
    int i;
    int player;
    int odds;
    int spells[MAX_CASTABLE_SPELLS];

    player = caster > CASTER_WIZARD - 1 ? caster - CASTER_WIZARD : battle_units[caster].owner;
    best_score = 0;
    best_spell = SPELL_NONE;
    if (caster > CASTER_WIZARD - 1) {
        value = Combat_Cost_Multiplier(caster - CASTER_WIZARD);
    } else {
        value = 1;
    }
    List_Castable_Combat_Spells(caster, spells, value);
    odds = Rate_Combat_Odds(player);
    for (i = 0; i < scratch_count; i++) {
        value = AI_Score_Combat_Spell(player, spells[i], odds);
        if (value > best_score) {
            best_score = value;
            best_spell = spells[i];
        }
    }
    return best_spell;
}

/*
 * The computer's score for casting spell in combat for player, by its wizard or one of its units, at odds
 * (Rate_Combat_Odds, 0 hopeless to 5 sure to win): by the spell's kind and the battle units, plus half the
 * wizard's Spell_Cost_Reduction for it and a roll of 1 to 20; -100 with no enemy left, -1 with no target.
 * Changed in CP 1.60 (IW115, W182AI): the score each kind of spell gets by the odds is reworked: in
 * a hopeless battle damage spells get 50 instead of 500 and curses and summonings are no longer
 * ruled out, and protective spells score more, not less, the better the computer's odds.
 * Changed in CP 1.60 (IW116, W183AI): the bonus for the enemy's Wrack or Call Lightning, which CP
 * adds to the score of Disenchant Area and Disenchant True, is 20 instead of 500 and no longer
 * counts Mana Leak.
 * Changed in CP 1.60 (IW118): Wall of Stone and Wall of Fire no longer multiply their odds score by
 * the enemies they keep out: Wall of Stone scores 1 for each, Wall of Fire 1 for each two.
 * Changed in CP 1.60 (IW120): about twenty combat spells score by another kind's odds table, among
 * them Iron Skin, Invulnerability, Black Prayer and Wrack by that of offensive spells, Flame
 * Strike, Holy Word, Death Spell, Banish and Word of Death by that of curses, and Terror, Vertigo,
 * Immolation and Weakness by that of protective spells.
 * Changed in CP 1.60 (IW123): Mana Leak is ruled out after the third combat turn and scores 50 when
 * the battle has walls the computer fights by, else nothing, instead of 10 less twice the combat
 * turn.
 * Changed in CP 1.60 (W181AI): after a spell is scored, a spell of a realm the enemy's Spell Ward
 * blocks scores -100, and Doom Bolt, Mind Storm, Dispel Magic True, Banish, Word of Death, Dispel
 * Evil, Earth and Air Elementals, Phantom Beast and Crack's Call get a bonus of 12 to 30; Word of
 * Recall is scored as Recall Hero is.
 * Changed in CP 1.60 (W184AI): Web scores by the odds of protective spells instead of curses, 15
 * instead of 10 with an enemy flyer, and 20 more from the eleventh combat turn.
 * Changed in CP 1.60 (W185AI): Iron Skin scores 25 instead of 35 above its odds score.
 * Changed in CP 1.60 (W186AI): Dispel Magic True scores by the one unit it would help most, 16 for
 * one of the computer's cursed units or 7 for each enchantment on an enemy unit, instead of 35 when
 * any unit has either.
 * Changed in CP 1.60 (W187AI): Guardian Wind scores -100 instead of only its roll when the enemy
 * has no missile attacks.
 * Changed in CP 1.60 (W188AI): Flight scores 12 instead of 20 more when no enemy flies.
 * Changed in CP 1.60 (W189AI): Mind Storm scores by the odds of offensive spells instead of curses.
 * Changed in CP 1.60 (W190AI): Flame Blade, Eldritch Weapon and Holy Weapon score 9 instead of 25
 * more against an enemy with Invulnerability.
 * Changed in CP 1.60 (W191AI): Fireball gets nothing, not even its odds score, unless an enemy unit
 * has at least four figures, and 4 instead of 5 for each figure past three.
 * Changed in CP 1.60 (W192AI): Magic Vortex scores by the odds of curses instead of damage spells.
 * Changed in CP 1.60 (W193AI): Flame Strike scores 4 instead of 2 for each enemy unit.
 * Changed in CP 1.60 (W194AI): Warp Reality is scored only when the computer has at least three
 * more Chaos units in the battle than the enemy, and 15 instead of 5 for each one past two.
 * Changed in CP 1.60 (W195AI): Healing also gets the odds score of offensive spells.
 * Changed in CP 1.60 (W196AI): Invulnerability scores 20 instead of 30 above its odds score.
 * Changed in CP 1.60 (W197AI): Berserk and Life Drain score 5 instead of 10 above their odds score.
 * Changed in CP 1.60 (W198AI): Death Spell counts the figures of enemy units whose Death
 * resistance, less 2, is under 8 instead of 10.
 * Changed in CP 1.60 (W200AI): Disenchant Area and Disenchant True score 20 instead of 30 for each
 * of the enemy's combat enchantments and nothing for the wizard's casting cost reduction.
 * Changed in CP 1.60 (W201AI): Entangle scores as Black Prayer does, by the odds of offensive
 * spells and 4 for each enemy unit, instead of by its roll alone.
 * Changed in CP 1.60 (W205AI): Dispel Evil scores by the odds of curses instead of damage spells.
 * Changed in CP 1.60 (W206AI): Lionheart scores as Invulnerability does instead of by its roll
 * alone.
 * Changed in CP 1.60 (W256AI): for Dispel Magic an enemy unit that Confusion has turned to the
 * computer's side counts for nothing.
 * Changed in CP 1.60 (W258AI): Black Sleep scores by the odds of protective spells instead of
 * curses, Mass Invisibility 16 less but adds the odds score of offensive spells and 3 for each unit
 * of the computer's, Darkness 5 instead of 3 for each unit it favors, and Lightning Bolt, Warp
 * Lightning, Doom Bolt, Disintegrate, Word of Death, Black Sleep and High Prayer get bigger
 * bonuses.
 * Changed in CP 1.60 (W289AI): Guardian Wind scores a quarter of the enemy's missile strength times
 * figures instead of the sum of its missile strengths, and Warp Wood, scored with it, half that of
 * the strongest enemy missile unit, 7 more when the computer has the better odds.
 * Changed in CP 1.60 (W382AI): Prayer scores 7 instead of 2 for each of the computer's units in the
 * battle.
 * Changed in CP 1.60 (W383AI): High Prayer scores as Prayer does, Prayer is ruled out while the
 * computer's High Prayer is in effect, and Blur scores by the odds of offensive spells and 4 for
 * each of the computer's units.
 * Changed in CP 1.60 (W426AI, W430AI): Web scores by the odds of damage spells instead when the
 * computer knows Crack's Call and Web's target flies, for the two together.
 * Changed in CP 1.60 (W429AI): a spell aimed at a hero scores 7 more, and Crack's Call 25,
 * Disintegrate 100, Doom Bolt, Mind Storm and Word of Death 12 and Raise Dead 30 more on top.
 * Changed in CP 1.60 (W600AI): Phantom Warriors are no longer ruled out in battles on water.
 * Changed in CP 1.60 (W714AI): Earth to Mud is not cast when the square picked for it is mud
 * already.
 */
int far AI_Score_Combat_Spell(int player, int spell, int odds)
{
    int i;
    int count;
    int score;
    int count2;                    /* a second count, then the first of the enemy's combat_wide_enchantments */
    int *enemy_realm_strength;
    int enemy_realms;           /* bit 1 << realm per realm of the enemy's affordable damage and curse spells */
    int bonus;
    int enemies;
    int target;
    int unused_enemy_enchantment_score;
    /* the score of each kind of spell by odds */
    int damage_score[6];
    int defense_score[6];
    int offense_score[6];
    int curse_score[6];
    int summoning_score[6];

    Fill_Combat_Grid();
    enemies = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != player && battle_units[i].status == BATTLE_ACTIVE) {
            enemies++;
        }
    }
    if (enemies == 0) {
        return -100;
    }
    damage_score[0] = 500;
    defense_score[0] = -900; offense_score[0] = -900; curse_score[0] = -900; summoning_score[0] = 0;
    damage_score[1] = 0; defense_score[1] = 30; offense_score[1] = 10; curse_score[1] = 30; summoning_score[1] = 10;
    damage_score[2] = 10; defense_score[2] = 20; offense_score[2] = 20; curse_score[2] = 35; summoning_score[2] = 20;
    damage_score[3] = 20; defense_score[3] = 15; offense_score[3] = 20; curse_score[3] = 15; summoning_score[3] = 25;
    damage_score[4] = 30; defense_score[4] = 10; offense_score[4] = 20; curse_score[4] = 0; summoning_score[4] = 10;
    damage_score[5] = 40; defense_score[5] = 0; offense_score[5] = 10; curse_score[5] = 0; summoning_score[5] = -10;
    /* BUG: the damage and curse spells the enemy can cast add nothing to the computer's score of the
       protective spells against them (Resist Elements, Elemental Armor, Resist Magic, Magic Immunity,
       Bless, True Sight, Righteousness), and Counter Magic gets only its 30 for them.
       defender_spell_threat and attacker_spell_threat are set nowhere, so bonus is always 0. Fixed in
       CP 1.60 (W313AI, W202AI). */
    /* unused_enemy_enchantment_score, 500 while the enemy's Wrack, Mana Leak or Call Lightning is in effect, is
       set and never read */
    if (player == combat_attacker) {
        enemy_realms = defender_spell_realms;
        enemy_realm_strength = defender_realm_strength;
        bonus = defender_spell_threat;
        if (combat_wide_enchantments[COMBAT_WIDE_WRACK + 1] > 0
            || combat_wide_enchantments[COMBAT_WIDE_MANA_LEAK + 1] > 0
            || combat_wide_enchantments[COMBAT_WIDE_CALL_LIGHTNING + 1] > 0) {
            unused_enemy_enchantment_score = 500;
        } else {
            unused_enemy_enchantment_score = 0;
        }
    } else {
        enemy_realms = attacker_spell_realms;
        enemy_realm_strength = attacker_realm_strength;
        bonus = attacker_spell_threat;
        if (combat_wide_enchantments[COMBAT_WIDE_WRACK] > 0
            || combat_wide_enchantments[COMBAT_WIDE_MANA_LEAK] > 0
            || combat_wide_enchantments[COMBAT_WIDE_CALL_LIGHTNING] > 0) {
            unused_enemy_enchantment_score = 500;
        } else {
            unused_enemy_enchantment_score = 0;
        }
    }
    /* score takes the summoning's spot here, both x and y, before it is cleared */
    target = Pick_Combat_Spell_Target(spell, player, &score, &score);
    if (target < 0) {
        return -1;
    }
    score = 0;
    switch (spell) {
    case SPELL_RESIST_ELEMENTS:
        score += (enemy_realm_strength[REALM_NATURE] + enemy_realm_strength[REALM_CHAOS]) / 4;
        /* LATENT BUG: Resist Elements and Elemental Armor would score more against an enemy with Sorcery
           spells, not Nature and Chaos ones; Bless and Righteousness against Life and Sorcery, not Death
           and Chaos; True Sight against Nature, not Sorcery. Here and in the like tests below, the masks
           of enemy_realms are not the realms' bits (1 << realm) but mostly their numbers: "& 0" and
           "& 2", not "& 1" and "& 4"; "& 8" and "& 2", not "& 16" and "& 4"; "& 1", not "& 2". They
           only gate adding bonus, which is always 0, so nothing comes of them. Fixed in
           CP 1.60 (IW117). */
        if ((enemy_realms & 0) || (enemy_realms & 2)) {
            score += bonus;
        }
        if (score != 0) {
            score += defense_score[odds];
        } else {
            score -= 100;
        }
        break;
    case SPELL_STONE_SKIN:
        score += defense_score[odds];
        score += 15;
        break;
    case SPELL_ICE_BOLT:
        score += damage_score[odds];
        break;
    case SPELL_PETRIFY:
        score += damage_score[odds];
        break;
    case SPELL_WALL_OF_STONE:   /* Wall of Stone: by the enemies it keeps out */
        count = 0;
        if (player == combat_defender) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                    && (battle_units[i].movement_flags & ABILITY_FLYING) == 0
                    && (battle_units[i].movement_flags & ABILITY_TELEPORTING) == 0
                    && (battle_units[i].movement_flags & ABILITY_MERGING) == 0) {
                    count++;
                }
            }
            score += defense_score[odds] * count;
        } else {
            score = -100;
        }
        break;
    case SPELL_WEB:     /* Web: more with an enemy flyer to ground */
        score += curse_score[odds];
        count = 0;
        for (i = 0; i < num_battle_units && count == 0; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && (battle_units[i].movement_flags & ABILITY_FLYING) != 0) {
                count = 1;
            }
        }
        score += count * 10;
        break;
    case SPELL_EARTH_TO_MUD:    /* Earth to Mud: when player's ranged attacks outweigh the enemy's by half again */
        count = 0;
        count2 = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && Battle_Unit_Has_Ranged_Attack(i)) {
                if (battle_units[i].owner == player) {
                    count += battle_units[i].range * battle_units[i].figures;
                } else {
                    count2 += battle_units[i].range * battle_units[i].figures;
                }
            }
        }
        if (count * 2 > count2 * 3) {
            score += 15;
        } else {
            score -= 100;
        }
        break;
    case SPELL_CALL_LIGHTNING:
        if (odds > 1) {
            score += enemies << 2;
        }
        score += damage_score[odds];
        break;
    case SPELL_CRACKS_CALL:     /* Cracks Call: not on water; more against city walls */
        if (combat_terrain != COMBAT_TERRAIN_WATER) {
            score += damage_score[odds];
            if (player == combat_attacker && combat_map->city_walls > 0) {
                score += 20;
            }
        } else {
            score = -100;
        }
        break;
    case SPELL_ELEMENTAL_ARMOR:
        score += (enemy_realm_strength[REALM_NATURE] + enemy_realm_strength[REALM_CHAOS]) / 2;
        if ((enemy_realms & 0) || (enemy_realms & 2)) {
            score += bonus * 2;
        }
        if (score > 0) {
            score += defense_score[odds];
        } else {
            score -= 100;
        }
        break;
    case SPELL_IRON_SKIN:
        score += defense_score[odds];
        score += 35;
        break;
    case SPELL_EARTH_ELEMENTAL: /* Earth Elemental: not on water */
        if (combat_terrain == COMBAT_TERRAIN_WATER) {
            score -= 100;
        } else {
            score += summoning_score[odds];
        }
        break;
    case SPELL_REGENERATION:
        score += defense_score[odds];
        break;
    case SPELL_RESIST_MAGIC:
        count = 0;
        for (i = 0; i < NUM_BOOK_REALMS; i++) {
            count += enemy_realm_strength[i];
        }
        score += count / 4;
        if (enemy_realms > 0) {
            score += bonus;
        }
        if (score > 0) {
            score += defense_score[odds];
        } else {
            score -= 100;
        }
        break;
    case SPELL_DISPEL_MAGIC_TRUE:   /* Dispel Magic True: player's cursed units and the enemy's enchanted ones */
        /* 0x97FF: every combat spell on a unit but Haste, Creature Binding and Possession */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
                && (battle_units[i].combat_spells & (int)0x97FF) > 0) {
                count++;
            }
            /* BUG: an enemy unit's enchantments, whatever else they hold, count for nothing toward the
               computer's Dispel Magic True, Dispel Magic and Disenchant Area once they include
               Invulnerability, so the computer is less ready to cast these. The "> 0" tests of
               combat_enchantments and unit_list[].enchantments, here and in those two cases, are signed,
               and Invulnerability is their top bit. Fixed in CP 1.60 (W355AI, W207AI). */
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && ((long)battle_units[i].combat_enchantments > 0
                    || (battle_units[i].combat_spells
                        & (COMBAT_SPELL_HASTE | COMBAT_SPELL_CREATURE_BINDING | COMBAT_SPELL_POSSESSION)) > 0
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
    case SPELL_PSIONIC_BLAST:
        score += damage_score[odds];
        break;
    case SPELL_WORD_OF_RECALL:
        /* Word of Recall: not banished, nor for the human; with a unit of player's costing
           200 or more, when losing (odds below 2) or when the unit is near death */
        if (wizard_records[player].casting_spell == SPELL_SPELL_OF_RETURN) {
            score = -100;
        } else if (player == PLAYER_HUMAN) {
            score = -100;
        } else {
            count = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
                    && battle_units[i].cost >= 200
                    && (odds < 2 || battle_units[i].front_figure_damage + 3 >= battle_units[i].hit_points)) {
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
    case SPELL_PHANTOM_WARRIORS:    /* Phantom Warriors: not on water */
        if (combat_terrain == COMBAT_TERRAIN_WATER) {
            score -= 100;
        } else {
            score += summoning_score[odds];
        }
        /* the city's Wall of Fire */
        if (combat_map->city_enchantments[CITY_SPELL_WALL_OF_FIRE] > 0 && player == combat_attacker) {
            score = -100;
        }
        break;
    case SPELL_COUNTER_MAGIC:   /* Counter Magic: only against an enemy with spells to counter */
        if (enemy_realms > 0) {
            score += (bonus << 2) + 30;
            score += defense_score[odds];
        } else {
            score = -100;
        }
        break;
    case SPELL_VERTIGO:
        score += curse_score[odds];
        break;
    case SPELL_GUARDIAN_WIND:   /* Guardian Wind: by the enemy's missile ranged attacks */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].ranged_attack_type / 10 == RANGED_KIND_MISSILES
                && battle_units[i].status == BATTLE_ACTIVE
                && battle_units[i].owner != player) {
                count += battle_units[i].range;
            }
        }
        if (count > 0) {
            score += defense_score[odds];
            score += count;
        }
        break;
    case SPELL_FLIGHT:  /* Flight: more when no enemy flies, else by the enemy flyers */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if ((battle_units[i].movement_flags & ABILITY_FLYING) != 0 && battle_units[i].status == BATTLE_ACTIVE
                && battle_units[i].owner != player) {
                count++;
            }
        }
        score += defense_score[odds];
        if (count == 0) {
            score += 20;
        }
        score += count * 2;
        break;
    case SPELL_BANISH:
        score += damage_score[odds];
        break;
    case SPELL_PHANTOM_BEAST:
        score += summoning_score[odds];
        break;
    case SPELL_CONFUSION:
        score += curse_score[odds];
        break;
    case SPELL_AIR_ELEMENTAL:
        score += summoning_score[odds];
        break;
    case SPELL_MASS_INVISIBILITY:   /* Mass Invisibility: by the enemies without Illusions Immunity, and their Range */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && !(battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY)) {
                count++;
                if (battle_units[i].ranged_attack_type < RANGED_THROWN) {
                    count += battle_units[i].range;
                }
            }
        }
        if (count > 0) {
            score += defense_score[odds];
            score += count;
        } else {
            score -= 100;
        }
        break;
    case SPELL_HASTE:
        score += offense_score[odds];
        break;
    case SPELL_MIND_STORM:
        score += curse_score[odds];
        break;
    case SPELL_MAGIC_IMMUNITY:
        count = 0;
        for (i = 0; i < NUM_BOOK_REALMS; i++) {
            count += enemy_realm_strength[i];
        }
        score += count / 2;
        if (enemy_realms > 0) {
            score += bonus * 3;
        }
        if (score > 0) {
            score += defense_score[odds];
        } else {
            score -= 100;
        }
        break;
    case SPELL_CREATURE_BINDING:    /* Creature Binding: more with several enemy fantastic units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && battle_units[i].race >= RACE_ARCANE) {
                count++;
            }
        }
        if (count == 1) {
            score += damage_score[odds];
        } else {
            score += summoning_score[odds];
            score += damage_score[odds];
            score += 20;
        }
        break;
    case SPELL_INVISIBILITY:    /* Invisibility: as Mass Invisibility */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && !(battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY)) {
                count++;
                if (battle_units[i].ranged_attack_type < RANGED_THROWN) {
                    count += battle_units[i].range;
                }
            }
        }
        if (count > 0) {
            score += defense_score[odds] + 5;
            score += count;
        } else {
            score = -100;
        }
        break;
    case SPELL_FIRE_BOLT:
        score += damage_score[odds];
        break;
    case SPELL_FLAME_BLADE:     /* Flame Blade: more against an enemy with Invulnerability */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && ((battle_units[i].combat_enchantments & ENCHANTMENT_INVULNERABILITY)
                    || (unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_INVULNERABILITY)
                    || (battle_units[i].item_enchantments & ENCHANTMENT_INVULNERABILITY))) {
                count++;
            }
        }
        if (count > 0) {
            score += 25;
        }
        score += offense_score[odds];
        break;
    case SPELL_LIGHTNING_BOLT:
        score += damage_score[odds];
        break;
    case SPELL_DISRUPT:     /* Disrupt: only against city walls */
        if (player == combat_attacker && combat_map->city_walls > 0) {
            score += 20;
        } else {
            score -= 100;
        }
        break;
    case SPELL_SHATTER:
        score += defense_score[odds];
        break;
    case SPELL_FIREBALL:    /* Fireball: more against an enemy of many figures */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && battle_units[i].figures > count) {
                count = battle_units[i].figures;
            }
        }
        score += damage_score[odds];
        if (count > 3) {
            score += (count - 3) * 5;
        }
        break;
    case SPELL_WALL_OF_FIRE:    /* Wall of Fire: as Wall of Stone */
        count = 0;
        if (player == combat_defender) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                    && (battle_units[i].movement_flags & ABILITY_FLYING) == 0
                    && (battle_units[i].movement_flags & ABILITY_TELEPORTING) == 0
                    && (battle_units[i].movement_flags & ABILITY_MERGING) == 0) {
                    count++;
                }
            }
            score += offense_score[odds] * (count + 1) / 2;
        } else {
            score = -100;
        }
        break;
    case SPELL_FIRE_ELEMENTAL:  /* Fire Elemental: not on water */
        if (combat_terrain == COMBAT_TERRAIN_WATER) {
            score -= 100;
        } else {
            score += summoning_score[odds];
        }
        break;
    case SPELL_WARP_CREATURE:
        score += curse_score[odds];
        break;
    case SPELL_ELDRITCH_WEAPON: /* Eldritch Weapon: as Flame Blade */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && ((battle_units[i].combat_enchantments & ENCHANTMENT_INVULNERABILITY)
                    || (unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_INVULNERABILITY)
                    || (battle_units[i].item_enchantments & ENCHANTMENT_INVULNERABILITY))) {
                count++;
            }
        }
        if (count > 0) {
            score += 25;
        }
        score += offense_score[odds];
        break;
    case SPELL_WARP_WOOD:
        score += curse_score[odds];
        break;
    case SPELL_IMMOLATION:
        score += offense_score[odds];
        score += 10;
        break;
    case SPELL_METAL_FIRES:     /* Metal Fires: by player's normal units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
                && battle_units[i].race < RACE_ARCANE) {
                count++;
            }
        }
        if (count > 0) {
            score += offense_score[odds];
            score += count * 5;
        } else {
            score -= 100;
        }
        break;
    case SPELL_MAGIC_VORTEX:
        score += damage_score[odds];
        break;
    case SPELL_WARP_LIGHTNING:
        score += damage_score[odds];
        break;
    case SPELL_DISINTEGRATE:
        score += damage_score[odds];
        score += 25;
        break;
    case SPELL_DOOM_BOLT:
        score += damage_score[odds];
        break;
    case SPELL_FLAME_STRIKE:
        score += damage_score[odds];
        score += enemies * 2;
        break;
    case SPELL_WARP_REALITY:    /* Warp Reality: by player's Chaos units less the enemy's */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].race == RACE_CHAOS) {
                if (battle_units[i].owner == player) {
                    count++;
                } else {
                    count--;
                }
            }
        }
        if (count > 0) {
            score += damage_score[odds];
            score += count * 5;
        } else {
            score -= 100;
        }
        break;
    case SPELL_HOLY_WEAPON:     /* Holy Weapon: as Flame Blade */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && ((battle_units[i].combat_enchantments & ENCHANTMENT_INVULNERABILITY)
                    || (unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_INVULNERABILITY)
                    || (battle_units[i].item_enchantments & ENCHANTMENT_INVULNERABILITY))) {
                count++;
            }
        }
        if (count > 0) {
            score += 25;
        }
        score += offense_score[odds];
        break;
    case SPELL_BLESS:   /* Bless: against Death and Chaos */
        score += (enemy_realm_strength[REALM_DEATH] + enemy_realm_strength[REALM_CHAOS]) / 4;
        if ((enemy_realms & 8) || (enemy_realms & 2)) {
            score += bonus;
        }
        if (score != 0) {
            score += defense_score[odds];
        } else {
            score -= 100;
        }
        break;
    case SPELL_STAR_FIRES:
        score += damage_score[odds];
        break;
    case SPELL_HEALING:     /* Healing: by the rating of the unit it heals */
        score += Battle_Unit_Rating(target) / 4;
        break;
    case SPELL_HOLY_ARMOR:
        score += defense_score[odds];
        break;
    case SPELL_TRUE_LIGHT:  /* True Light: by player's Life units and the enemy's Death units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE
                && ((battle_units[i].owner == player && battle_units[i].race == RACE_LIFE)
                    || (battle_units[i].owner != player && battle_units[i].race == RACE_DEATH))) {
                count++;
            }
        }
        if (count == 0) {
            score = -100;
        } else {
            score += count * 3;
        }
        break;
    case SPELL_HEROISM:
        score += offense_score[odds];
        break;
    case SPELL_TRUE_SIGHT:  /* True Sight: against Sorcery */
        score += enemy_realm_strength[REALM_SORCERY] / 2;
        if (enemy_realms & 1) {
            score += bonus * 2;
        }
        if (score != 0) {
            score += defense_score[odds];
        } else {
            score -= 100;
        }
        break;
    case SPELL_PRAYER:  /* Prayer: by player's units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player) {
                count++;
            }
        }
        score += offense_score[odds];
        score += count * 2;
        break;
    case SPELL_INVULNERABILITY:
        score += defense_score[odds];
        score += 30;
        break;
    case SPELL_MASS_HEALING:    /* Mass Healing: by player's hurt units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            /* BUG: a unit of the computer's that has lost whole figures but whose front figure is unhurt
               does not count as hurt, so Mass Healing scores 10 less for each such unit, and is not cast
               when there is no other. "figures > max_figures" is never true; "<" was meant. */
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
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
    case SPELL_RAISE_DEAD:  /* Raise Dead: with a fallen normal unit of player's to raise */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status > BATTLE_ACTIVE && battle_units[i].owner == player
                && battle_units[i].race < RACE_ARCANE && battle_units[i].status != BATTLE_GONE
                && unit_list[battle_units[i].unit_idx].plane != PLANE_COMBAT_SUMMON) {
                count++;
            }
        }
        if (count > 0) {
            score += summoning_score[odds];
        } else {
            score -= 100;
        }
        break;
    case SPELL_DISPEL_EVIL:
        score += damage_score[odds];
        break;
    case SPELL_HOLY_WORD:   /* Holy Word: by the figures of enemy fantastic units likely to fail to resist */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], REALM_LIFE) - 2 < 10
                && battle_units[i].race >= RACE_ARCANE) {
                count += battle_units[i].figures;
            }
        }
        if (count > 0) {
            score += damage_score[odds];
            score += count * 3;
        } else {
            score -= 100;
        }
        break;
    case SPELL_LIONHEART:
        break;
    case SPELL_HIGH_PRAYER:     /* High Prayer: by player's units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player) {
                count++;
            }
        }
        score += offense_score[odds];
        score += count << 2;
        break;
    case SPELL_RIGHTEOUSNESS:   /* Righteousness: against Death and Chaos */
        score += enemy_realm_strength[REALM_DEATH] + enemy_realm_strength[REALM_CHAOS];
        if ((enemy_realms & 8) || (enemy_realms & 2)) {
            score += bonus * 2;
        }
        if (score > 0) {
            score += defense_score[odds];
        }
        break;
    case SPELL_WEAKNESS:
        score += curse_score[odds];
        break;
    case SPELL_CLOAK_OF_FEAR:
        score += defense_score[odds];
        break;
    case SPELL_BLACK_SLEEP:
        score += curse_score[odds];
        score += damage_score[odds];
        break;
    case SPELL_DARKNESS:    /* Darkness: by player's Death units and the enemy's Life units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE
                && ((battle_units[i].owner == player && battle_units[i].race == RACE_DEATH)
                    || (battle_units[i].owner != player && battle_units[i].race == RACE_LIFE))) {
                count++;
            }
        }
        if (count == 0) {
            score = -100;
        } else {
            score += count * 3;
        }
        break;
    case SPELL_BLACK_PRAYER:    /* Black Prayer: by the enemy's units */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player) {
                count++;
            }
        }
        score += defense_score[odds];
        score += count << 2;
        break;
    case SPELL_BERSERK:
        score += offense_score[odds];
        score += 10;
        break;
    case SPELL_LIFE_DRAIN:
        score += damage_score[odds];
        score += 10;
        break;
    case SPELL_MANA_LEAK:   /* Mana Leak: against enemy casters and magical ranged attacks, less each turn */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && (battle_units[i].mana > 0 || battle_units[i].ranged_attack_type / 10 == RANGED_KIND_MAGIC)) {
                count += battle_units[i].figures;
            }
        }
        if (count > 0) {
            score += 10 - combat_turn * 2;
        } else {
            score = -100;
        }
        break;
    case SPELL_POSSESSION:
        score += damage_score[odds];
        score += summoning_score[odds];
        break;
    case SPELL_TERROR:  /* Terror: by the enemies likely to fail to resist, without Death Immunity */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], REALM_DEATH) + 1 < 10
                && !(battle_units[i].immunities & ABILITY_DEATH_IMMUNITY)) {
                count++;
            }
        }
        if (count > 0) {
            score += curse_score[odds];
            score += count * 3;
        } else {
            score -= 100;
        }
        break;
    case SPELL_WALL_OF_DARKNESS:    /* Wall of Darkness: by the enemy's ranged attacks */
        count = 0;
        if (player == combat_defender) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                    && Battle_Unit_Has_Ranged_Attack(i)) {
                    count += battle_units[i].range;
                }
            }
            score += defense_score[odds] + count * 2;
        } else {
            score = -100;
        }
        break;
    case SPELL_WRAITH_FORM:
        score += defense_score[odds];
        break;
    case SPELL_WRACK:   /* Wrack: as Terror, by figures */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], REALM_DEATH) + 1 < 10
                && !(battle_units[i].immunities & ABILITY_DEATH_IMMUNITY)) {
                count += battle_units[i].figures;
            }
        }
        if (count > 0) {
            score += damage_score[odds];
            score += count * 5;
        } else {
            score -= 100;
        }
        break;
    case SPELL_WORD_OF_DEATH:
        score += damage_score[odds];
        break;
    case SPELL_DEATH_SPELL:     /* Death Spell: as Wrack */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && Battle_Unit_Resistance(battle_units[i], REALM_DEATH) - 2 < 10
                && !(battle_units[i].immunities & ABILITY_DEATH_IMMUNITY)) {
                count += battle_units[i].figures;
            }
        }
        if (count > 0) {
            score += damage_score[odds];
            score += count * 3;
        } else {
            score -= 100;
        }
        break;
    case SPELL_ANIMATE_DEAD:    /* Animate Dead: the fallen units it could raise */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status > BATTLE_ACTIVE && battle_units[i].status != BATTLE_GONE
                && battle_units[i].race != RACE_DEATH
                && unit_list[battle_units[i].unit_idx].hero_idx == -1
                && unit_list[battle_units[i].unit_idx].plane != PLANE_COMBAT_SUMMON) {
                count++;
            }
        }
        /* BUG: the computer weighs Animate Dead by its roll and casting cost reduction alone, whatever
           the odds or the fallen units it could raise, and seldom casts it. count is never added to
           score, which stays 0. Fixed in CP 1.60 (W199AI). */
        break;
    case SPELL_DISPEL_MAGIC:    /* Dispel Magic: as Dispel Magic True */
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
                && (battle_units[i].combat_spells & (int)0x97FF) > 0) {
                count++;
            }
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && ((long)battle_units[i].combat_enchantments > 0
                    || (battle_units[i].combat_spells
                        & (COMBAT_SPELL_HASTE | COMBAT_SPELL_CREATURE_BINDING | COMBAT_SPELL_POSSESSION)) > 0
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
    case SPELL_DISENCHANT_TRUE:
    case SPELL_DISENCHANT_AREA:
        /* Disenchant Area: by player's cursed units, the enemy's enchanted ones (not just Holy Arms'
           Holy Weapon) and the enemy's combat-wide enchantments cast in this combat */
        count = 0;
        score = 0;
        count2 = 0;
        for (i = 0; i < num_battle_units; i++) {
            /* BUG: a computer wizard is far readier to cast Disenchant Area or Disenchant True when its
               own units are all invisible, not when the human player's are, whose Invisibility it could
               dispel. count2 counts the units, live or not, without Invisibility, and with none the score
               gets 150 more, but the test leaves out the human's units, not player's own. */
            if (!(battle_units[i].combat_enchantments & ENCHANTMENT_INVISIBILITY)
                && !(battle_units[i].item_enchantments & ENCHANTMENT_INVISIBILITY)
                && !(battle_units[i].abilities & ABILITY_INVISIBILITY)
                && !(unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_INVISIBILITY)
                && battle_units[i].owner != PLAYER_HUMAN) {
                count2++;
            }
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
                && (battle_units[i].combat_spells & (int)0x97FF) > 0) {
                count++;
            }
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
                && ((long)battle_units[i].combat_enchantments > 0
                    || (battle_units[i].combat_spells
                        & (COMBAT_SPELL_HASTE | COMBAT_SPELL_CREATURE_BINDING | COMBAT_SPELL_POSSESSION)) > 0
                    || unit_list[battle_units[i].unit_idx].enchantments > 0)
                && (wizard_records[battle_units[i].owner].enchantments[GLOBAL_HOLY_ARMS] == 0
                    || battle_units[i].combat_enchantments != ENCHANTMENT_HOLY_WEAPON
                    || (battle_units[i].combat_spells
                        & (COMBAT_SPELL_HASTE | COMBAT_SPELL_CREATURE_BINDING | COMBAT_SPELL_POSSESSION)) > 0
                    || unit_list[battle_units[i].unit_idx].enchantments > 0)) {
                count++;
            }
        }
        score += count * 6;
        if (count2 == 0) {
            score += 150;
        }
        if (player == combat_attacker) {
            count2 = 1;
        } else {
            count2 = 0;
        }
        count = 0;
        for (i = count2; i < NUM_COMBAT_WIDE; i += 2) {
            if (combat_wide_enchantments[i] == 1) {
                count++;
            }
        }
        score += count * 30;
        if (score == 0) {
            score = -100;
        }
        break;
    case SPELL_RECALL_HERO:     /* Recall Hero: as Word of Recall, for a hero */
        /* BUG: a banished computer wizard's hero that is a spellcaster may still cast Recall Hero with its
           own mana, when there is a hero to recall, which scores 0 plus its roll and casting cost
           reduction, not -100; the wizard itself, with no combat skill while banished, casts nothing.
           No "else" follows the Spell of Return test, as it does in Word of Recall, so the hero
           count's +100 undoes its -100. */
        if (wizard_records[player].casting_spell == SPELL_SPELL_OF_RETURN) {
            score = -100;
        }
        if (player == PLAYER_HUMAN) {
            score = -100;
        } else {
            count = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
                    && unit_list[battle_units[i].unit_idx].hero_idx > -1
                    && (odds < 2 || battle_units[i].front_figure_damage + 3 >= battle_units[i].hit_points)) {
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
    score += Roll_Die(20);
    return score;
}

/* Returns a battle unit's combat rating, as the combat AI weighs it: its Melee_Attack_Rating (with any
   Thrown, Breath or Gaze), the Defense_Rating of its hit points left and, with a ranged attack, its
   Ranged_Attack_Rating.
   Changed in CP 1.60 (W208AI, W765AI): the combat AI rates a unit by its attack rating times its
   defense rating, scaled down and capped at 3641, instead of their sum, with no bonus for
   situational abilities. */
int far Battle_Unit_Rating(int unit)
{
    int thrown_range;
    int rating;

    /* arguments are evaluated right to left: the last one sets the range passed second */
    rating = Melee_Attack_Rating(battle_units[unit].melee, thrown_range, battle_units[unit].figures,
                      battle_units[unit].attack_flags | battle_units[unit].melee_attack_flags,
                      battle_units[unit].ranged_attack_type >= RANGED_THROWN
                          ? (thrown_range = battle_units[unit].range, battle_units[unit].ranged_attack_type)
                          : (thrown_range = 0, -1));
    rating +=
        Defense_Rating(battle_units[unit].hit_points * battle_units[unit].figures
                - battle_units[unit].front_figure_damage,
            battle_units[unit].defense);
    if (Battle_Unit_Has_Ranged_Attack(unit)) {
        rating +=
            Ranged_Attack_Rating(battle_units[unit].range, battle_units[unit].figures,
                battle_units[unit].attack_flags | battle_units[unit].ranged_attack_flags);
    }
    return rating;
}

/* For the combat AI, sizes up each side's threat by realm: adds to attacker_spell_realms / defender_spell_realms
   the realms of the damage and curse spells its wizard can afford now, then fills its realm strength from its units. */
void far Calculate_Realm_Threats(void)
{
    int cost_multiplier;
    int spells[MAX_CASTABLE_SPELLS];
    int i;
    int type;

    /* BUG: the computer weighs its combat spells by spell realms a side may not have: it may cast Counter
       Magic against an enemy with no spells to counter, and weighs dispelling enchantments by realms
       of earlier battles. attacker_spell_realms and defender_spell_realms are only ever ORed into,
       never cleared, so each keeps the realms of the attackers (defenders) of all earlier combats too,
       which AI_Score_Combat_Spell and Pick_Dispel_Magic_Target read.
       Fixed in CP 1.60 (W481AI). */
    cost_multiplier = Combat_Cost_Multiplier(combat_attacker);
    List_Castable_Combat_Spells(combat_attacker + CASTER_WIZARD, spells, cost_multiplier);
    for (i = 0; i < scratch_count; i++) {
        type = spell_data[spells[i]].type;
        if (type == SPELL_TYPE_DAMAGE || type == SPELL_TYPE_VARIABLE_DAMAGE
            || type == SPELL_TYPE_DESTRUCTION || type == SPELL_TYPE_CURSE
            || type == SPELL_TYPE_NORMAL_UNIT_CURSE
            || spells[i] == SPELL_CREATURE_BINDING) {
            attacker_spell_realms = attacker_spell_realms | (1 << spell_data[spells[i]].realm);
        }
    }
    cost_multiplier = Combat_Cost_Multiplier(combat_defender);
    List_Castable_Combat_Spells(combat_defender + CASTER_WIZARD, spells, cost_multiplier);
    for (i = 0; i < scratch_count; i++) {
        type = spell_data[spells[i]].type;
        /* the same, in another order, and Chaos Channels too */
        if (type == SPELL_TYPE_DAMAGE || type == SPELL_TYPE_DESTRUCTION
            || type == SPELL_TYPE_VARIABLE_DAMAGE || type == SPELL_TYPE_CURSE
            || type == SPELL_TYPE_NORMAL_UNIT_CURSE
            || spells[i] == SPELL_CREATURE_BINDING || spells[i] == SPELL_CHAOS_CHANNELS) {
            defender_spell_realms = defender_spell_realms | (1 << spell_data[spells[i]].realm);
        }
    }
    Calculate_Realm_Strength(combat_attacker, attacker_realm_strength);
    Calculate_Realm_Strength(combat_defender, defender_realm_strength);
}

/* Fills realm_strength[realm] with the percent of the
   player's combat units' strength (melee, range, abilities) that its realm's breaths, gazes, touches and spells give.
   Changed in CP 1.60 (W312AI): the routine is rewritten: as well as 1.31's breaths, gazes, touches
   and spells, a unit's magical ranged attack counts for its realm by its strength, and a unit with
   Illusion counts as Sorcery by its whole attack strength. */
void far Calculate_Realm_Strength(int player, int *realm_strength)
{
    int i;
    int total;
    long enchantments;

    total = 0;
    for (i = 0; i < NUM_BOOK_REALMS; i++) {
        realm_strength[i] = 0;
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != player) {
            continue;
        }
        if (battle_units[i].status != BATTLE_ACTIVE) {
            continue;
        }
        enchantments = battle_units[i].combat_enchantments | battle_units[i].item_enchantments
            | unit_list[battle_units[i].unit_idx].enchantments;
        total += battle_units[i].melee * battle_units[i].figures;
        total += battle_units[i].range * battle_units[i].figures;
        /* Fire Breath or Lightning Breath: Chaos */
        if (battle_units[i].ranged_attack_type == RANGED_FIRE_BREATH
            || battle_units[i].ranged_attack_type == RANGED_LIGHTNING_BREATH) {
            realm_strength[REALM_CHAOS] += battle_units[i].range * battle_units[i].figures;
        }
        /* Stoning Gaze: Nature */
        if (battle_units[i].ranged_attack_type == RANGED_STONING_GAZE) {
            realm_strength[REALM_NATURE] += battle_units[i].range * battle_units[i].figures;
        }
        /* Fire Ball Spell or Doombolt Spell: Chaos */
        if ((battle_units[i].spell_abilities & ABILITY_FIREBALL_SPELL)
            || (battle_units[i].spell_abilities & ABILITY_DOOM_BOLT_SPELL)) {
            total += 10;
            realm_strength[REALM_CHAOS] += 10;
        }
        /* Immolation, the ability or the enchantment: Chaos */
        if ((battle_units[i].spell_abilities & ABILITY_IMMOLATION) || (enchantments & ENCHANTMENT_IMMOLATION)) {
            total += 20;
            realm_strength[REALM_CHAOS] += 20;
        }
        /* Life Steal: Death */
        if ((battle_units[i].attack_flags & ABILITY_LIFE_STEAL)
            || (battle_units[i].melee_attack_flags & ABILITY_LIFE_STEAL)
            || (battle_units[i].ranged_attack_flags & ABILITY_LIFE_STEAL)) {
            total += (battle_units[i].ability_strength + 3) * battle_units[i].figures;
            realm_strength[REALM_DEATH] += (battle_units[i].ability_strength + 3) * battle_units[i].figures;
        }
        /* Destruction: Chaos */
        if ((battle_units[i].attack_flags & ABILITY_DESTRUCTION)
            || (battle_units[i].melee_attack_flags & ABILITY_DESTRUCTION)
            || (battle_units[i].ranged_attack_flags & ABILITY_DESTRUCTION)) {
            total += battle_units[i].figures * 5;
            realm_strength[REALM_CHAOS] += battle_units[i].figures * 5;
        }
        /* Stoning Touch: Nature */
        if ((battle_units[i].attack_flags & ABILITY_STONING_TOUCH)
            || (battle_units[i].melee_attack_flags & ABILITY_STONING_TOUCH)
            || (battle_units[i].ranged_attack_flags & ABILITY_STONING_TOUCH)) {
            total += battle_units[i].figures * 5;
            realm_strength[REALM_NATURE] += battle_units[i].figures * 5;
        }
        /* Cause Fear Spell or Cloak of Fear: Death */
        if ((battle_units[i].spell_abilities & ABILITY_CAUSE_FEAR_SPELL)
            || (enchantments & ENCHANTMENT_CLOAK_OF_FEAR)) {
            total += battle_units[i].figures;
            realm_strength[REALM_DEATH] += battle_units[i].figures;
        }
        /* Death Touch: Death */
        if ((battle_units[i].attack_flags & ABILITY_DEATH_TOUCH)
            || (battle_units[i].melee_attack_flags & ABILITY_DEATH_TOUCH)
            || (battle_units[i].ranged_attack_flags & ABILITY_DEATH_TOUCH)) {
            total += battle_units[i].figures * 5;
            realm_strength[REALM_DEATH] += battle_units[i].figures * 5;
        }
        /* Dispel Evil: Life */
        if ((battle_units[i].attack_flags & ABILITY_DISPEL_EVIL)
            || (battle_units[i].melee_attack_flags & ABILITY_DISPEL_EVIL)
            || (battle_units[i].ranged_attack_flags & ABILITY_DISPEL_EVIL)) {
            total += battle_units[i].figures * 5;
            realm_strength[REALM_LIFE] += battle_units[i].figures * 5;
        }
    }
    if (total != 0) {
        for (i = 0; i < NUM_BOOK_REALMS; i++) {
            realm_strength[i] = (long)realm_strength[i] * 100 / total;
        }
    }
}

/* Lists in spells, counting them in scratch_count, the combat spells a caster (battle unit, or
   CASTER_WIZARD + player) can afford: a wizard within its combat skill left and its mana at cost_multiplier
   tenths, a unit within its own mana. A Caster creature gets its realm's spells; other units and wizards
   the wizard's known spells, a hero also its own. */
void far List_Castable_Combat_Spells(int caster, int *spells, int cost_multiplier)
{
    int spell;
    int player;
    int realm;
    int i;
    int cost;
    int k;
    int max_cost;

    scratch_count = 0;
    if (caster > CASTER_WIZARD - 1) {
        player = caster - CASTER_WIZARD;
        max_cost = wizard_records[player].combat_skill_left;
        /* BUG: a wizard with 16384 mana or more casts no combat spell, by the computer's choice or on
           auto combat, in a battle at their own fortress. There cost_multiplier is 5, so
           (int)(mana * 10L / cost_multiplier) passes 32767 and wraps negative, and max_cost is below
           every spell's cost. Fixed in CP 1.60. */
        if ((int)(wizard_records[player].mana * 10L / cost_multiplier) < max_cost) {
            max_cost = (int)(wizard_records[player].mana * 10L / cost_multiplier);
        }
    } else {
        player = battle_units[caster].owner;
        max_cost = battle_units[caster].mana;
    }
    if (caster < CASTER_WIZARD && (battle_units[caster].immunities & (ABILITY_CASTER_20 | ABILITY_CASTER_40))) {
        /* Caster: every spell of its race's realm (RACE_NATURE to RACE_DEATH) */
        for (i = 0; i < SPELLS_PER_REALM; i++) {
            spell = (battle_units[caster].race - RACE_NATURE) * SPELLS_PER_REALM + i + 1;
            if (spell_data[spell].eligibility != ELIGIBILITY_OVERLAND_ONLY) {
                cost = spell_data[spell].cost;
                if (cost <= max_cost) {
                    spells[scratch_count++] = spell;
                }
            }
        }
    } else {
        for (realm = 0; realm < NUM_REALMS; realm++) {
            for (i = 0; i < SPELLS_PER_REALM; i++) {
                spell = realm * SPELLS_PER_REALM + i + 1;
                if (wizard_records[player].spell_status[realm][i] == SPELL_STATUS_KNOWN
                    && spell_data[spell].eligibility != ELIGIBILITY_OVERLAND_ONLY) {
                    cost = caster > CASTER_WIZARD - 1 ? Calculate_Spell_Cost(player, spell, 1) : spell_data[spell].cost;
                    if (cost <= max_cost) {
                        spells[scratch_count++] = spell;
                    }
                }
            }
        }
        /* a hero's own spells. LATENT BUG: a hero that was battle unit 19 would not be offered its own
           spells. The test is "< 19", not "< 20" as Build_Combat_Spell_Book has it, but heroes enter
           combat only in the two armies of at most 9 units each, battle units 0 to 17, and units added
           later are summoned, never heroes. Fixed in CP 1.60 (W720FIX). */
        if (caster < CASTER_WIZARD - 1) {
            for (k = 0; k < 4; k++) {
                /* BUG: a hero's own Life spells from True Light on and its Death spells (Prayer, Holy
                   Word, Black Sleep, Wrack and the like) are never offered to it, by the computer's
                   choice or on auto combat, unless its wizard knows them. hero_stats[].spells[] is
                   a signed char, so a spell number of 128 or more reads negative and fails
                   "spell > SPELL_NONE". Fixed in CP 1.60 (IW074). */
                spell = hero_stats[player][unit_list[battle_units[caster].unit_idx].unit_type].spells[k];
                if (spell > SPELL_NONE && spell_data[spell].eligibility != ELIGIBILITY_OVERLAND_ONLY
                    && spell_data[spell].cost <= max_cost) {
                    spells[scratch_count++] = spell;
                }
            }
        }
    }
}
