/*
 * The computer's targets for combat spells, and the effect of a combat spell on its target.
 */
#include "GLOBALS.H"

/* The computer's target for a combat spell cast by player's wizard or one of its units (the human's too in
   auto combat), by the spell's type: the best battle unit's index, NOT_A_UNIT for a spell cast with no unit
   target (a summoning's or square spell's spot in *target_x, *target_y), else -1: none worth it.
   AI_Score_Combat_Spell scores no spell that finds no target.
   Changed in CP 1.60 (IW054): a Death curse of normal units and heroes (Possession) is not aimed at
   a hero, and the test keeping a Sorcery one off a unit with Illusions Immunity is gone.
   Changed in CP 1.60 (W116AI): Life Drain is reckoned as 10, not 13, less Death resistance, so a
   unit with resistance 10 or more is passed over.
   Changed in CP 1.60 (W117AI): for Fireball the damage alone counts, without the bonus for a unit
   with little health left.
   Changed in CP 1.60 (W118AI): Haste is not cast on a unit already hasted, nor Invisibility on one
   invisible by nature.
   Changed in CP 1.60 (W119AI): Shatter is aimed only at a unit with melee or ranged strength of 3
   or more, not 2.
   Changed in CP 1.60 (W120AI): a resisted curse is aimed only at a unit whose resistance, after the
   spell's modifier, is below 8, not 10, its chance figured against 8.
   Changed in CP 1.60 (W121FIX): Possession is not aimed at a unit with Death Immunity.
   Changed in CP 1.60 (W327AI): a unit enchantment goes on the unit the new rating in
   Unused_Pick_Disintegrate_Target's bytes likes best: its strength rating, more for a hero and for
   the unit on square (8, 12), more or less by the stat the spell raises, and never one the spell
   cannot help, not on the one with most figures and melee; Heroism goes only on a Recruit or
   Regular.
   Changed in CP 1.60 (W346AI): Banish and Dispel Evil are not aimed at a unit under Spell Lock.
   Changed in CP 1.60 (W473FEAT): a unit can be summoned in combat while there are fewer than 2000
   units instead of 1000.
   Changed in CP 1.60 (W706FIX): Psionic Blast is aimed at a unit with Illusions Immunity too.
   Changed in CP 1.60 (W715FIX): Resist Magic is kept off a unit with Magic Immunity, not off one
   with Wraith Form. */
int far Pick_Combat_Spell_Target(int spell, int player, int *target_x, int *target_y)
{
    int best;
    int score;
    int result;
    int n;                          /* a resistance, a side, a count of units or of tries */
    unsigned long enchantments;
    int modifier;
    int damage[NUM_DAMAGE_KINDS];
    int i;

    best = -1;
    result = -1;
    switch (spell_data[spell].type) {
    case SPELL_TYPE_DAMAGE:
    /* damage: the visible enemy unit it hurts most, the more so the less health it has left */
    case SPELL_TYPE_VARIABLE_DAMAGE:
        for (i = 0; i < num_battle_units; i++) {
            damage[DAMAGE_NORMAL] = 0;
            damage[DAMAGE_RAISES_UNDEAD] = 0;
            damage[DAMAGE_IRREVERSIBLE] = 0;
            if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
            /* Star Fires: only Chaos and Death creatures */
            if (spell == SPELL_STAR_FIRES && battle_units[i].race != RACE_DEATH
                && battle_units[i].race != RACE_CHAOS)
                continue;
            if (spell == SPELL_PSIONIC_BLAST && (battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY)) continue;
            /* Life Drain: not on Death creatures or Death Immunity */
            if (spell == SPELL_LIFE_DRAIN && (battle_units[i].race == RACE_DEATH
                || (battle_units[i].immunities & ABILITY_DEATH_IMMUNITY)))
                continue;
            enchantments = unit_list[battle_units[i].unit_idx].enchantments
                | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            /* Righteousness against a Chaos or Death spell */
            if ((enchantments & ENCHANTMENT_RIGHTEOUSNESS) != 0
                && (spell_data[spell].realm == REALM_CHAOS || spell_data[spell].realm == REALM_DEATH)) continue;
            if (battle_units[i].owner == player) continue;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            if (!Battle_Unit_Is_Visible(i)) continue;
            if (spell == SPELL_LIFE_DRAIN) {    /* Life Drain: reckoned as 13 less Death resistance */
                damage[DAMAGE_RAISES_UNDEAD] = 13 - Battle_Unit_Resistance(battle_units[i], REALM_DEATH);
                if (damage[DAMAGE_RAISES_UNDEAD] < 0) {
                    damage[DAMAGE_RAISES_UNDEAD] = 0;
                }
            } else {
                Roll_Spell_Damage(spell, i, damage, 25);
            }
            score = damage[DAMAGE_NORMAL] + damage[DAMAGE_RAISES_UNDEAD] + damage[DAMAGE_IRREVERSIBLE];
            if (score > 0) {
                score += 100 - battle_units[i].figures * battle_units[i].hit_points
                    + battle_units[i].front_figure_damage;
            }
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    case SPELL_TYPE_DESTRUCTION:
    case SPELL_TYPE_VARIABLE_DESTRUCTION:
        /* a resisted curse that destroys: the visible enemy unit worth most times its chance to fail */
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player) continue;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
            if ((battle_units[i].immunities & ABILITY_STONING_IMMUNITY) && spell == SPELL_PETRIFY) continue;
            /* Dispel Evil: only Chaos and Death creatures */
            if (spell == SPELL_DISPEL_EVIL && battle_units[i].race != RACE_DEATH
                && battle_units[i].race != RACE_CHAOS)
                continue;
            /* Banish: only fantastic units */
            if (spell == SPELL_BANISH && battle_units[i].race < RACE_ARCANE) continue;
            enchantments = unit_list[battle_units[i].unit_idx].enchantments
                | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((enchantments & ENCHANTMENT_RIGHTEOUSNESS) != 0
                && (spell_data[spell].realm == REALM_CHAOS || spell_data[spell].realm == REALM_DEATH)) continue;
            if (Battle_Unit_Is_Visible(i)) {
                modifier = Spell_Resistance_Modifier(spell);
                n = Battle_Unit_Resistance(battle_units[i], spell_data[spell].realm);
                n += modifier;
                if (n >= 10) continue;
                /* Disintegrate kills outright below resistance 10, so its chance is not weighed */
                score = spell == SPELL_DISINTEGRATE ? Battle_Unit_Rating(i)
                    : (Battle_Unit_Rating(i) * (10 - n) + 9) / 10;
                if (score > best) {
                    best = score;
                    result = i;
                }
            }
        }
        break;
    /* unit enchantment: player's unit without it with the most ten times figures plus melee */
    case SPELL_TYPE_UNIT_ENCHANTMENT:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner != player) continue;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            enchantments = unit_list[battle_units[i].unit_idx].enchantments
                | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((enchantments & spell_data[spell].effect.l) != 0) continue;     /* has it already */
            if (spell == SPELL_STONE_SKIN && (enchantments & ENCHANTMENT_IRON_SKIN) != 0) continue;
            if (spell == SPELL_RESIST_ELEMENTS && (enchantments & ENCHANTMENT_ELEMENTAL_ARMOR) != 0) continue;
            /* Resist Magic: not on a unit with Wraith Form */
            if (spell == SPELL_RESIST_MAGIC && (enchantments & ENCHANTMENT_WRAITH_FORM) != 0) continue;
            /* Flight: flies already */
            if (spell == SPELL_FLIGHT && (battle_units[i].movement_flags & ABILITY_FLYING)) continue;
            if (spell == SPELL_BERSERK) {    /* Berserk: not a hero, and only one that can reach the enemy it targets */
                if (battle_units[i].target_idx == -1 || battle_units[i].target_idx == i
                    || Battle_Unit_Distance(i, battle_units[i].target_idx) > battle_units[i].moves
                    || unit_list[battle_units[i].unit_idx].hero_idx > -1) continue;
            }
            score = battle_units[i].figures * 10 + battle_units[i].melee;
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    /* of normal units and heroes, picked as for SPELL_TYPE_UNIT_ENCHANTMENT */
    case SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner != player) continue;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            if (battle_units[i].race >= RACE_ARCANE) continue;
            enchantments = unit_list[battle_units[i].unit_idx].enchantments
                | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((enchantments & spell_data[spell].effect.l) != 0) continue;
            /* Heroism: below Elite */
            if (spell == SPELL_HEROISM && unit_list[battle_units[i].unit_idx].level > LEVEL_VETERAN) continue;
            score = battle_units[i].figures * 10 + battle_units[i].melee;
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    /* a resisted curse: the visible enemy unit without it worth most times its chance to fail */
    case SPELL_TYPE_CURSE:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player) continue;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            if (battle_units[i].combat_spells & spell_data[spell].effect.w) continue;
            if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
            if (spell_data[spell].realm == REALM_SORCERY
                && (battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY))
                continue;
            if (spell_data[spell].realm == REALM_DEATH
                && (battle_units[i].immunities & ABILITY_DEATH_IMMUNITY))
                continue;
            enchantments = unit_list[battle_units[i].unit_idx].enchantments
                | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((enchantments & ENCHANTMENT_RIGHTEOUSNESS) != 0
                && (spell_data[spell].realm == REALM_CHAOS || spell_data[spell].realm == REALM_DEATH)) continue;
            /* Creature Binding: only fantastic units */
            if (spell == SPELL_CREATURE_BINDING && battle_units[i].race < RACE_ARCANE) continue;
            /* Shatter: not when melee and ranged are already 1 or less */
            if (spell == SPELL_SHATTER && battle_units[i].melee <= 1 && battle_units[i].range <= 1) continue;
            if (!Battle_Unit_Is_Visible(i)) continue;
            modifier = Spell_Resistance_Modifier(spell);
            n = Battle_Unit_Resistance(battle_units[i], spell_data[spell].realm);
            n += modifier;
            if (n >= 10) continue;
            score = (Battle_Unit_Rating(i) * (10 - n) + 9) / 10;
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    case SPELL_TYPE_NORMAL_UNIT_CURSE:
        /* a resisted curse of normal units and heroes, picked as for SPELL_TYPE_CURSE without the spell's modifier */
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
            if ((battle_units[i].combat_spells & spell_data[spell].effect.l) != 0) continue;
            if (spell_data[spell].realm == REALM_SORCERY
                && (battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY))
                continue;
            enchantments = unit_list[battle_units[i].unit_idx].enchantments
                | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((enchantments & ENCHANTMENT_RIGHTEOUSNESS) != 0
                && (spell_data[spell].realm == REALM_CHAOS || spell_data[spell].realm == REALM_DEATH)) continue;
            if (battle_units[i].owner == player) continue;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            if (battle_units[i].race < RACE_ARCANE) {
                if (!Battle_Unit_Is_Visible(i)) continue;
                n = Battle_Unit_Resistance(battle_units[i], spell_data[spell].realm);
                if (n >= 10) continue;
                score = (Battle_Unit_Rating(i) * (10 - n) + 9) / 10;
                if (score > best) {
                    best = score;
                    result = i;
                }
            }
        }
        break;
    case SPELL_TYPE_UNRESISTED_CURSE:    /* an unresisted curse: the visible enemy unit without it worth most */
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player) continue;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            if (spell == SPELL_WEB) {   /* Web: not on a Non-Corporeal unit or one webbed already */
                if (battle_units[i].abilities & ABILITY_NON_CORPOREAL) continue;
                if (battle_units[i].web_hit_points > 0) continue;
            } else {
                if ((battle_units[i].combat_spells & spell_data[spell].effect.l) != 0) continue;
                if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
                if (spell_data[spell].realm == REALM_SORCERY
                    && (battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY))
                    continue;
            }
            enchantments = unit_list[battle_units[i].unit_idx].enchantments
                | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((enchantments & ENCHANTMENT_RIGHTEOUSNESS) != 0
                && (spell_data[spell].realm == REALM_CHAOS || spell_data[spell].realm == REALM_DEATH)) continue;
            if (!Battle_Unit_Is_Visible(i)) continue;
            score = Battle_Unit_Rating(i);
            if (spell == SPELL_WEB && (battle_units[i].movement_flags & ABILITY_FLYING)) {   /* Web grounds a flyer */
                score += 2000;
            }
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    case SPELL_TYPE_COMBAT_ENCHANTMENT:
    case SPELL_TYPE_COUNTER_MAGIC:    /* combat enchantment: not if it is already on player's side (n) */
        if (player == combat_attacker) {
            n = 0;
        } else {
            n = 1;
        }
        /* BUG: the computer does not cast Flame Strike, Holy Word, Death Spell, Call Chaos or Mass
           Healing while whatever its effect value happens to name is set on its side: Mass Healing
           not while its own True Light is in effect. These five are instant and Apply_Combat_Spell
           sets no combat_wide_enchantments entry for them (Cast_Combat_Spell leaves the four out of
           the same test), but here each one's spell_data effect.w is still read as an entry, Mass
           Healing's being True Light's (0). Fixed in CP 1.60 (W122FIX). */
        if (combat_wide_enchantments[spell_data[spell].effect.w + n] > 0) {
            return -1;
        }
        if (spell == SPELL_TRUE_LIGHT || spell == SPELL_DARKNESS) {
            result = Pick_True_Light_Darkness_Target(spell);
        } else if (spell == SPELL_HOLY_WORD) {
            result = Pick_Holy_Word_Target(player);
        } else {
            result = NOT_A_UNIT;
        }
        break;
    case SPELL_TYPE_SPECIAL:     /* special spells, each with its own picker */
        if (spell == SPELL_HEALING) {
            result = Pick_Healing_Target(player);
        }
        if (spell == SPELL_MASS_HEALING) {              /* Mass Healing: if anyone needs healing */
            result = Pick_Healing_Target(player);
            if (result > -1) {
                result = NOT_A_UNIT;
            }
        }
        if (spell == SPELL_WARP_WOOD) {
            result = Pick_Warp_Wood_Target(player);
        }
        if (spell == SPELL_WARP_CREATURE) {
            result = Pick_Warp_Creature_Target(player);
        }
        if (spell == SPELL_EARTH_TO_MUD) {
            result = Pick_Earth_To_Mud_Target(player, target_x, target_y);
        }
        if (spell == SPELL_DISRUPT) {
            result = Pick_Disrupt_Target(player, target_x, target_y);
        }
        if (spell == SPELL_RECALL_HERO) {
            result = Pick_Recall_Hero_Target(player);
        }
        if (spell == SPELL_CRACKS_CALL) {
            result = Pick_Cracks_Call_Target(player, target_x, target_y);
        }
        if (spell == SPELL_RAISE_DEAD) {
            result = NOT_A_UNIT;
            *target_x = 0;
            *target_y = 0;
        }
        break;
    case SPELL_TYPE_DISPEL_MAGIC:    /* Dispel Magic, Dispel Magic True */
        result = Pick_Dispel_Magic_Target(player);
        break;
    case SPELL_TYPE_SUMMONING:
        /* summoning: if the unit table is not full and player has fewer than 9 units in the battle,
           a random free square of the 3 by 3 on player's side, the last one tried after 200 tries */
        if (unit_count != MAX_UNITS) {
            n = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].owner == player && battle_units[i].status == BATTLE_ACTIVE) {
                    n++;
                }
            }
            if (n < MAX_STACK_UNITS && num_battle_units < MAX_BATTLE_UNITS) {
                n = 0;
                do {
                    if (player == combat_attacker) {
                        *target_x = 14 - Roll_Die(3);
                    } else {
                        *target_x = Roll_Die(3) + 7;
                    }
                    *target_y = Roll_Die(3) + 8;
                    n++;
                } while (combat_grid[*target_y][*target_x] >= 0 && n < 200);
                result = NOT_A_UNIT;
            }
        }
        break;
    case SPELL_TYPE_DISENCHANT:    /* needs no target */
        result = NOT_A_UNIT;
        break;
    default:
        break;
    }
    return result;
}

/* The computer's target for True Light or Darkness: NOT_A_UNIT, cast with no unit target,
   if any live battle unit is a Life or Death creature, else -1. */
int far Pick_True_Light_Darkness_Target(int spell)
{
    int unused_is_true_light;
    int i;
    int result;

    result = -1;
    if (spell == SPELL_TRUE_LIGHT) {
        unused_is_true_light = 1;
    } else {
        unused_is_true_light = 0;
    }
    /* BUG: a computer hero uses True Light or Darkness from its item whenever a Life or Death creature
       is in the battle, also one the spell only strengthens on the enemy's side or weakens on the
       hero's. Neither the spell (unused_is_true_light) nor the creatures' owners are looked at;
       AI_Score_Combat_Spell weighs the sides for a spell the caster chooses, but
       AI_Pick_Battle_Unit_Target goes by this alone. */
    for (i = 0; i < num_battle_units; i++) {
        if ((battle_units[i].race == RACE_LIFE || battle_units[i].race == RACE_DEATH)
            && battle_units[i].status == BATTLE_ACTIVE) {
            result = NOT_A_UNIT;
        }
    }
    return result;
}

/* The computer's target for Healing cast by player's wizard or one of its units (and its test for Mass
   Healing): player's live battle unit, not a Death creature, with 3 or more damage, with the most damage
   times its melee plus ranged strength, else -1.
   Changed in CP 1.60 (W782AI): a unit under Black Sleep, Shatter or Confusion is not healed. */
int far Pick_Healing_Target(int player)
{
    int i;
    int score;
    int best;
    int result;

    best = 0;
    result = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != player) continue;
        if (battle_units[i].status != BATTLE_ACTIVE) continue;
        if (battle_units[i].race == RACE_DEATH) continue;
        score = (battle_units[i].max_figures - battle_units[i].figures) * battle_units[i].hit_points
            + battle_units[i].front_figure_damage;
        if (score > 2) {
            score *= battle_units[i].melee + battle_units[i].range;
        } else {
            score = 0;
        }
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

/* The computer's target for player's Warp Wood: the visible enemy battle unit, without Magic Immunity
   or Righteousness, with the most missile strength left (range times ammo times figures), else -1. */
int far Pick_Warp_Wood_Target(int player)
{
    int best;
    int result;
    unsigned long enchantments;
    int i;
    int score;

    result = -1;
    best = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
        enchantments = unit_list[battle_units[i].unit_idx].enchantments
            | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (enchantments & ENCHANTMENT_RIGHTEOUSNESS) continue;
        if (battle_units[i].owner == player) continue;
        if (battle_units[i].status == BATTLE_ACTIVE) {
            if (!Battle_Unit_Is_Visible(i)) continue;
            /* BUG: the computer may cast Warp Wood on an enemy unit with arrows or bullets that cannot
               shoot, its ranged strength brought to 0 by Black Prayer, Weakness or Mind Storm, when no
               other enemy has range and ammo left. best starts at -1, so such a unit, scoring 0, is still picked. A
               unit that has used up its ammo is not, its ranged_attack_type being RANGED_NONE by then. */
            if (battle_units[i].ranged_attack_type / 10 == RANGED_KIND_MISSILES) {     /* arrows or bullets */
                score = battle_units[i].range * battle_units[i].ammo * battle_units[i].figures;
            } else {
                score = -10;
            }
            if (score > best) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}

/* The computer's target for player's Warp Creature: the visible enemy normal unit or hero, not warped
   yet, with the most melee plus ranged strength times its chance to fail to resist, else -1.
   Changed in CP 1.60 (W123AI): a unit is considered only below resistance 8, not 10, with its
   chance figured against 8. */
int far Pick_Warp_Creature_Target(int player)
{
    int score;
    int best;
    int result;
    unsigned long enchantments;
    register int i;
    register int resistance;

    result = -1;
    best = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
        enchantments = unit_list[battle_units[i].unit_idx].enchantments
            | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (enchantments & ENCHANTMENT_RIGHTEOUSNESS) continue;
        /* any of Warp Creature's three effects */
        if ((battle_units[i].combat_spells & COMBAT_SPELL_WARP_MELEE)
            || (battle_units[i].combat_spells & COMBAT_SPELL_WARP_DEFENSE)
            || (battle_units[i].combat_spells & COMBAT_SPELL_WARP_RESISTANCE)) continue;
        if (battle_units[i].owner == player) continue;
        if (battle_units[i].status != BATTLE_ACTIVE) continue;
        if (battle_units[i].race >= RACE_ARCANE) continue;         /* a fantastic unit */
        if (!Battle_Unit_Is_Visible(i)) continue;
        resistance = Battle_Unit_Resistance(battle_units[i], spell_data[SPELL_WARP_CREATURE].realm);
        if (resistance >= 10) continue;
        score = ((battle_units[i].melee + battle_units[i].range) * battle_units[i].figures
            * (10 - resistance) + 9) / 10;
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

/* The computer's target for player's Disintegrate: the visible enemy battle unit, of resistance 10 or
   less, with the most melee plus ranged strength, else -1. Nothing calls it: Pick_Combat_Spell_Target picks
   that target itself.
   Changed in CP 1.60 (W327AI): its bytes hold part of Pick_Combat_Spell_Target's new code. */
int far Unused_Pick_Disintegrate_Target(int player)
{
    unsigned long enchantments;
    int resistance;
    int best;
    int result;
    register int i;
    register int score;

    result = -1;
    best = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) continue;
        enchantments = unit_list[battle_units[i].unit_idx].enchantments
            | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (enchantments & ENCHANTMENT_RIGHTEOUSNESS) continue;
        if (battle_units[i].owner == player) continue;
        if (battle_units[i].status != BATTLE_ACTIVE) continue;
        if (!Battle_Unit_Is_Visible(i)) continue;
        resistance = Battle_Unit_Resistance(battle_units[i], spell_data[SPELL_DISINTEGRATE].realm);
        /* LATENT BUG: a unit of resistance 10, which Disintegrate cannot destroy, would be picked too.
           The test is "> 10", not ">= 10"; nothing calls Unused_Pick_Disintegrate_Target. */
        if (resistance > 10) continue;
        score = (battle_units[i].melee + battle_units[i].range) * battle_units[i].figures;
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

/* The computer's target for player's Dispel Magic or Dispel Magic True: of player's cursed units and the visible
   enchanted enemy ones, the one with the best Battle_Unit_Rating adjusted for the spells on it, else -1.
   Changed in CP 1.60 (IW058): Haste alone no longer makes an enemy unit a target, as Creature
   Binding or Possession does.
   Changed in CP 1.60 (W124AI, W353FIX): an enemy unit's worth is a sixteenth of its rating plus 4
   for each enchantment on it, and Shatter on its own unit weighs 20 (not 10), Iron Skin 40 (not
   20), Invisibility 50 (not 10), Magic Immunity 50 (not 25) and Lionheart 40 (not 30). */
int far Pick_Dispel_Magic_Target(int player)
{
    int result;
    int best;
    long enchantments;
    int *unused_enemy_realm_strength;      /* of these five only player_realms is used once set */
    int *unused_player_realm_strength;
    int player_realms;
    int unused_enemy_realms;
    int unused_bonus;
    register int score;
    int i;

    best = 0;
    result = -1;
    /* BUG: a defending computer wizard weighs the enemy's enchantments for Dispel Magic by the
       attacker's spell realms, not its own. Both branches set player_realms from
       attacker_spell_realms, also when player defends. Fixed in CP 1.60 (W640FIX). */
    if (player == combat_attacker) {
        unused_enemy_realms = defender_spell_realms;
        unused_enemy_realm_strength = defender_realm_strength;
        player_realms = attacker_spell_realms;
        unused_player_realm_strength = attacker_realm_strength;
    } else {
        player_realms = attacker_spell_realms;
        unused_player_realm_strength = attacker_realm_strength;
        unused_enemy_realms = defender_spell_realms;
        unused_enemy_realm_strength = defender_realm_strength;
    }
    unused_bonus = defender_spell_threat;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        enchantments = battle_units[i].combat_enchantments | unit_list[battle_units[i].unit_idx].enchantments;
        /* player's own unit under a curse */
        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
            && (battle_units[i].combat_spells & ~(COMBAT_SPELL_HASTE | COMBAT_SPELL_WEB | COMBAT_SPELL_CREATURE_BINDING
                | COMBAT_SPELL_POSSESSION))) {
            score = Battle_Unit_Rating(i);
            if (battle_units[i].combat_spells & COMBAT_SPELL_VERTIGO) score += 20;
            if ((battle_units[i].combat_spells & COMBAT_SPELL_CONFUSION)
                && battle_units[i].confusion != CONFUSED_CHANGES_SIDE)
                score += 30;
            if (battle_units[i].combat_spells & COMBAT_SPELL_MIND_STORM) score += 40;
            if (battle_units[i].combat_spells & COMBAT_SPELL_SHATTER) score += 10;
            if (battle_units[i].combat_spells & COMBAT_SPELL_WEAKNESS) score += 10;
            if (battle_units[i].combat_spells & COMBAT_SPELL_BLACK_SLEEP) score += 40;
            if (battle_units[i].combat_spells & COMBAT_SPELL_WARP_MELEE) score += 15;
            if (battle_units[i].combat_spells & COMBAT_SPELL_WARP_DEFENSE) score += 10;
            if (battle_units[i].combat_spells & COMBAT_SPELL_WARP_RESISTANCE) score += 10;
            if (battle_units[i].combat_spells & COMBAT_SPELL_MIND_TWIST) score += 10;     /* Mind Twist */
        }
        /* an enemy unit with an enchantment, Haste, Creature Binding or Possession, or one that Confusion
           has made change sides. BUG: the computer never aims Dispel Magic at an enemy unit with
           Invulnerability, whatever else is on it, unless it is also hasted, bound, possessed or confused
           into changing sides. "enchantments > 0" is signed, and Invulnerability is its top bit. Fixed in
           CP 1.60 (W328AI). */
        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != player
            && (enchantments > 0
                || (battle_units[i].combat_spells & (COMBAT_SPELL_HASTE | COMBAT_SPELL_CREATURE_BINDING
                | COMBAT_SPELL_POSSESSION))
                || ((battle_units[i].combat_spells & COMBAT_SPELL_CONFUSION)
                && battle_units[i].confusion == CONFUSED_CHANGES_SIDE))) {
            if (!Battle_Unit_Is_Visible(i)) continue;
            score = Battle_Unit_Rating(i);
            /* BUG: the computer weighs dispelling an enemy's Elemental Armor by Sorcery spells, not Chaos
               and Nature ones; True Sight by Nature, not Sorcery; Righteousness by Sorcery and Life, not
               Chaos and Death. Three tests below mask player_realms (bit 1 << realm) with the wrong bits:
               2 and 0 (none), not 4 and 1; 1, not 2; 2 and 8, not 4 and 16. Fixed in CP 1.60 (W640FIX). */
            if (enchantments & ENCHANTMENT_IMMOLATION) score += 20;
            if ((battle_units[i].combat_spells & COMBAT_SPELL_CONFUSION)
                && battle_units[i].confusion != CONFUSED_CHANGES_SIDE)
                score += 30;
            if (enchantments & ENCHANTMENT_GUARDIAN_WIND) score += 10;
            if (enchantments & ENCHANTMENT_CLOAK_OF_FEAR) score += 10;
            if (enchantments & ENCHANTMENT_WRAITH_FORM) score += 10;
            if ((enchantments & ENCHANTMENT_ELEMENTAL_ARMOR)
                && ((player_realms & 2) || (player_realms & 0)))
                score += 20;
            if (enchantments & ENCHANTMENT_STONE_SKIN) score += 10;
            if (enchantments & ENCHANTMENT_IRON_SKIN) score += 20;
            if (enchantments & ENCHANTMENT_SPELL_LOCK) score -= 10;
            if (enchantments & ENCHANTMENT_INVISIBILITY) score += 10;
            if (enchantments & ENCHANTMENT_MAGIC_IMMUNITY) score += 25;
            if ((enchantments & ENCHANTMENT_TRUE_SIGHT) && (player_realms & 1)) score += 30;
            if (enchantments & ENCHANTMENT_LIONHEART) score += 30;
            if ((enchantments & ENCHANTMENT_RIGHTEOUSNESS) && ((player_realms & 2) || (player_realms & 8))) score += 30;
            if (enchantments & ENCHANTMENT_INVULNERABILITY) score += 40;
            if (battle_units[i].combat_spells & COMBAT_SPELL_CREATURE_BINDING) score += 70;
            if (battle_units[i].combat_spells & COMBAT_SPELL_POSSESSION) score += 70;
        }
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

/*
 * Animates a combat spell and puts its effect on battle unit unit or square x, y by the spell's kind:
 * damage, curses resisted figure by figure or whole, unit enchantments, combat enchantments, Dispel
 * Magic and Disenchant Area, walls, other special spells and summonings. caster is a battle unit or
 * CASTER_WIZARD + the wizard; unit is NOT_A_UNIT for a spell with no target; strength is the mana spent, 0 for a unit's
 * own spell ability; animate 0 shows no animation.
 * Changed in CP 1.60 (W567FIX): Haste doubles the moves the unit has left at once, not only from
 * the next turn.
 * Changed in CP 1.60 (W617FIX): when Entangle is cast each enemy unit loses 2 of the moves it has
 * left at once (not below 0), and no unit's full moves are worked out afresh after a combat
 * enchantment.
 */
void far Apply_Combat_Spell(int spell, int unit, int caster, int x, int y,
                   int strength, int animate)
{
    int resisted;   /* also a combat enchantment's index */
    int i;
    int owner;      /* the casting wizard */
    int count;      /* figures; also what Add_Unit returns */
    int modifier;   /* to the target's Resist roll; also Dispel Magic's count of notices */
    long enchantments;
    int damage[NUM_DAMAGE_KINDS];
    int value;      /* a damage spell's strength, or the target's moves */
    int full_moves;

    owner = caster >= CASTER_WIZARD ? caster - CASTER_WIZARD : battle_units[caster].owner;
    /* BUG: Spell Lock or Righteousness cast on a unit in combat, or from its items, need not ward off
       Banish, Dispel Evil or a Chaos or Death curse that takes no Resist roll, while another unit's
       may. The combat and item enchantments are read from battle unit i, which is not yet set, not
       from unit. Fixed in CP 1.60 (W603FIX). */
    enchantments = unit_list[battle_units[unit].unit_idx].enchantments | battle_units[i].combat_enchantments
        | battle_units[i].item_enchantments;
    modifier = Spell_Resistance_Modifier(spell);
    /* BUG: a hero fighting for another side (Possession, Confusion) casts with the Spell Save of the
       items of that wizard's hero in its slot, not of its own. heroes is indexed by owner, the side
       the hero casts for, not by its own wizard. Fixed in CP 1.60 (W722FIX). */
    /* a casting hero's items' Spell Save. The original tests caster < CASTER_WIZARD - 1 here and elsewhere,
       not < CASTER_WIZARD */
    if (caster < CASTER_WIZARD - 1 && unit_list[battle_units[caster].unit_idx].hero_idx > -1) {
        for (i = 0; i < NUM_HERO_ITEMS; i++) {
            if (wizard_records[owner].heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[i] > -1) {
                modifier -= item_list[wizard_records[owner]
                    .heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[i]].spell_save;
            }
        }
    }
    for (i = 0; i < NUM_DAMAGE_KINDS; i++) {
        damage[i] = 0;
    }
    switch (spell_data[spell].type) {
    case SPELL_TYPE_DAMAGE:
        Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        Roll_Spell_Damage(spell, unit, damage, 0);
        Apply_Battle_Unit_Damage(unit, damage);
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
        break;
    case SPELL_TYPE_VARIABLE_DAMAGE:
        /* damage spells whose strength grows with the mana spent */
        Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        if (spell == SPELL_LIFE_DRAIN) {
            Apply_Life_Drain(unit, damage, caster, strength);
        }
        /* Fire Bolt, Ice Bolt, Lightning Bolt: 1 more per extra mana */
        if (spell == SPELL_FIRE_BOLT || spell == SPELL_ICE_BOLT || spell == SPELL_LIGHTNING_BOLT) {
            value = spell_data[spell].effect.b;
            if (strength > 0) {
                value += strength - spell_data[spell].cost;
            }
            Roll_Spell_Damage(spell, unit, damage, value);
        }
        if (spell == SPELL_PSIONIC_BLAST) {    /* Psionic Blast: 1 more per 2 extra mana */
            value = spell_data[spell].effect.b;
            if (strength > 0) {
                value += (strength - spell_data[spell].cost) / 2;
            }
            Roll_Spell_Damage(spell, unit, damage, value);
        }
        if (spell == SPELL_FIREBALL) {    /* Fireball: 1 more per 3 extra mana */
            value = spell_data[spell].effect.b;
            if (strength > 0) {
                value += (strength - spell_data[spell].cost) / 3;
            }
            Roll_Spell_Damage(spell, unit, damage, value);
        }
        Apply_Battle_Unit_Damage(unit, damage);
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
        break;
    case SPELL_TYPE_DESTRUCTION:
    case SPELL_TYPE_VARIABLE_DESTRUCTION:
        /* a curse that destroys figures. Spell Lock wards off Banish and Dispel Evil */
        if (!((spell == SPELL_BANISH || spell == SPELL_DISPEL_EVIL) && (enchantments & ENCHANTMENT_SPELL_LOCK))) {
            Animate_Combat_Spell(x, y, spell, owner, animate, caster);
            if (spell == SPELL_DISINTEGRATE) {    /* Disintegrate: destroys a unit of Chaos resistance below 10 */
                if (Battle_Unit_Resistance(battle_units[unit], REALM_CHAOS) + modifier < 10) {
                    damage[DAMAGE_IRREVERSIBLE] = 200;
                    Apply_Battle_Unit_Damage(unit, damage);
                }
            } else {
                /* Dispel Evil is 5 harder for undead to resist */
                if (spell == SPELL_DISPEL_EVIL
                    && (unit_list[battle_units[unit].unit_idx].mutations & MUTATION_UNDEAD)) {
                    modifier -= 5;
                }
                /* Banish: 1 harder for each 15 mana spent above its cost */
                if (spell == SPELL_BANISH) {
                    modifier -= (strength - spell_data[SPELL_BANISH].cost) / 15;
                }
                /* Petrify cannot touch Stoning Immunity. Else each figure that fails to resist dies */
                if (!(spell == SPELL_PETRIFY && (battle_units[unit].immunities & ABILITY_STONING_IMMUNITY))) {
                    count = battle_units[unit].figures;
                    for (i = 0; i < count; i++) {
                        resisted = Roll_Resist(battle_units[unit], modifier, spell_data[spell].realm);
                        if (resisted > 0) {
                            damage[DAMAGE_IRREVERSIBLE] = battle_units[unit].hit_points;
                            Apply_Battle_Unit_Damage(unit, damage);
                        }
                    }
                }
            }
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Show_Back_Page();
        }
        break;
    case SPELL_TYPE_CURSE:
    case SPELL_TYPE_NORMAL_UNIT_CURSE:
        /* a curse the unit may resist */
        Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        resisted = Roll_Resist(battle_units[unit], modifier, spell_data[spell].realm);
        if (resisted > 0) {
            battle_units[unit].combat_spells = battle_units[unit].combat_spells | spell_data[spell].effect.w;
            /* Possession, Creature Binding: it changes sides */
            if (spell == SPELL_POSSESSION || spell == SPELL_CREATURE_BINDING) {
                if (battle_units[unit].owner == combat_attacker) {
                    battle_units[unit].owner = combat_defender;
                } else {
                    battle_units[unit].owner = combat_attacker;
                }
                if (battle_units[unit].owner == PLAYER_HUMAN) {
                    battle_units[unit].action = ACTION_NONE;
                }
            }
            if (spell == SPELL_BLACK_SLEEP) {
                battle_units[unit].action = ACTION_DONE;
                battle_units[unit].moves = 0;
            }
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Show_Back_Page();
            value = Calculate_Battle_Unit_Movement(unit);
            full_moves = 0;
            if (battle_units[unit].moves == value) {
                full_moves = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (full_moves == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        } else {
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Show_Back_Page();
        }
        break;
    case SPELL_TYPE_UNRESISTED_CURSE:
        /* a curse with no Resist roll, which Magic Immunity (but not against Web), Righteousness against
           Chaos or Death, and Illusions Immunity against Sorcery ward off */
        if ((!(battle_units[unit].immunities & ABILITY_MAGIC_IMMUNITY) || spell == SPELL_WEB)
            && ((spell_data[spell].realm != REALM_CHAOS && spell_data[spell].realm != REALM_DEATH)
            || !(enchantments & ENCHANTMENT_RIGHTEOUSNESS))
            && (spell_data[spell].realm != REALM_SORCERY
            || !(battle_units[unit].immunities & ABILITY_ILLUSIONS_IMMUNITY))) {
            Animate_Combat_Spell(x, y, spell, owner, animate, caster);
            battle_units[unit].combat_spells = battle_units[unit].combat_spells | spell_data[spell].effect.w;
            if (spell == SPELL_WEB) {
                battle_units[unit].web_hit_points = 12;
                battle_units[unit].action = ACTION_DONE;
                battle_units[unit].moves = 0;
            }
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Show_Back_Page();
            value = Calculate_Battle_Unit_Movement(unit);
            full_moves = 0;
            if (battle_units[unit].moves == value) {
                full_moves = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (full_moves == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        } else {
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Show_Back_Page();
        }
        break;
    case SPELL_TYPE_UNIT_ENCHANTMENT:
    case SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT:
        /* a unit enchantment */
        Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        if (spell == SPELL_HASTE) {
            battle_units[unit].combat_spells = battle_units[unit].combat_spells | COMBAT_SPELL_HASTE;
        } else {
            battle_units[unit].combat_enchantments = battle_units[unit].combat_enchantments
                | spell_data[spell].effect.l;
        }
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
        value = Calculate_Battle_Unit_Movement(unit);
        full_moves = 0;
        if (battle_units[unit].moves == value) {
            full_moves = 1;
        } else {
            value = battle_units[unit].moves;
        }
        Calculate_Battle_Unit_Stats(&battle_units[unit]);
        Apply_Combat_Effects(&battle_units[unit]);
        /* cleared again, so a unit enchantment such as Haste never changes the moves the unit has
           left this turn, as the original has it */
        full_moves = 0;
        if (full_moves == 1) {
            battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
        } else {
            battle_units[unit].moves = value;
        }
        break;
    case SPELL_TYPE_COMBAT_ENCHANTMENT:
    case SPELL_TYPE_COUNTER_MAGIC:
        /* a combat enchantment, the defender's in the entry after the attacker's. Flame Strike, Holy
           Word, Death Spell, Call Chaos and Mass Healing take effect in their animation */
        Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        if (spell != SPELL_FLAME_STRIKE && spell != SPELL_HOLY_WORD && spell != SPELL_DEATH_SPELL
            && spell != SPELL_CALL_CHAOS && spell != SPELL_MASS_HEALING) {
            resisted = spell_data[spell].effect.w;
            if (owner != combat_attacker) {
                resisted++;
            }
            if (spell == SPELL_COUNTER_MAGIC) {    /* Counter Magic: the entry holds its strength */
                combat_wide_enchantments[resisted] = strength;
            } else {
                combat_wide_enchantments[resisted] = 1;
            }
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status != BATTLE_ACTIVE) continue;
                full_moves = 0;
                value = Calculate_Battle_Unit_Movement(i);
                if (battle_units[i].moves == value) {
                    full_moves = 1;
                } else {
                    value = battle_units[i].moves;
                }
                Calculate_Battle_Unit_Stats(&battle_units[i]);
                Apply_Combat_Effects(&battle_units[i]);
                if (full_moves == 1) {
                    battle_units[i].moves = Calculate_Battle_Unit_Movement(i);
                } else {
                    battle_units[i].moves = value;
                }
            }
        }
        break;
    case SPELL_TYPE_DISENCHANT:
        /* Disenchant Area or Disenchant True, doubled by Runemaster, tripled if True */
        Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        screen_transition = TRANSITION_DISSOLVE;
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
        screen_transition = TRANSITION_NONE;
        if (caster > CASTER_WIZARD - 1 && wizard_records[caster - CASTER_WIZARD].runemaster > 0) {
            strength *= 2;
        }
        if (spell == SPELL_DISENCHANT_TRUE) {
            strength *= 3;
        }
        Apply_Disenchant_Area(caster, strength);
        for (i = 0; i < num_battle_units; i++) {
            full_moves = 0;
            if (battle_units[i].status != BATTLE_ACTIVE) continue;
            value = Calculate_Battle_Unit_Movement(i);
            if (battle_units[i].moves == value) {
                full_moves = 1;
            } else {
                value = battle_units[i].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[i]);
            Apply_Combat_Effects(&battle_units[i]);
            if (full_moves == 1) {
                battle_units[i].moves = Calculate_Battle_Unit_Movement(i);
            } else {
                battle_units[i].moves = value;
            }
        }
        break;
    case SPELL_TYPE_DISPEL_MAGIC:
        /* Dispel Magic or Dispel Magic True on the square, doubled by Runemaster, tripled if True */
        Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        screen_transition = TRANSITION_DISSOLVE;
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
        screen_transition = TRANSITION_NONE;
        if (caster > CASTER_WIZARD - 1 && wizard_records[caster - CASTER_WIZARD].runemaster > 0) {
            strength *= 2;
        }
        if (spell == SPELL_DISPEL_MAGIC_TRUE) {
            strength *= 3;
        }
        modifier = 0;   /* here the count of spells announced */
        Apply_Dispel_Magic(x, y, caster, strength, &modifier);
        value = Calculate_Battle_Unit_Movement(unit);
        full_moves = 0;
        if (battle_units[unit].moves == value) {
            full_moves = 1;
        } else {
            value = battle_units[unit].moves;
        }
        Calculate_Battle_Unit_Stats(&battle_units[unit]);
        Apply_Combat_Effects(&battle_units[unit]);
        if (full_moves == 1) {
            battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
        } else {
            battle_units[unit].moves = value;
        }
        break;
    case SPELL_TYPE_CITY_ENCHANTMENT:     /* a wall */
        Cast_Wall_Spell(spell, caster);
        break;
    case SPELL_TYPE_SPECIAL:
        if (spell != SPELL_WALL_OF_STONE && spell != SPELL_RAISE_DEAD && spell != SPELL_ANIMATE_DEAD) {
            Animate_Combat_Spell(x, y, spell, owner, animate, caster);
        }
        if (spell == SPELL_WALL_OF_STONE) {
            Cast_Wall_Spell(SPELL_WALL_OF_STONE, caster);
        }
        if (spell == SPELL_WARP_WOOD) {
            battle_units[unit].ammo = 0;
            battle_units[unit].ranged_attack_type = RANGED_NONE;
            value = Calculate_Battle_Unit_Movement(unit);
            full_moves = 0;
            if (battle_units[unit].moves == value) {
                full_moves = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (full_moves == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        }
        if (spell == SPELL_HEALING) {
            Heal_Battle_Unit(unit, 5, 0);
        }
        if (spell == SPELL_CREATURE_BINDING) {
            resisted = Roll_Resist(battle_units[unit], modifier, spell_data[spell].realm);
            if (resisted > 0) {
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | COMBAT_SPELL_CREATURE_BINDING;
                if (battle_units[unit].owner == combat_attacker) {
                    battle_units[unit].owner = combat_defender;
                } else {
                    battle_units[unit].owner = combat_attacker;
                }
            }
        }
        if (spell == SPELL_WARP_CREATURE) {
            resisted = Roll_Resist(battle_units[unit], modifier, spell_data[spell].realm);
            if (resisted > 0) {
                Apply_Warp_Creature(unit);
            }
            value = Calculate_Battle_Unit_Movement(unit);
            full_moves = 0;
            if (battle_units[unit].moves == value) {
                full_moves = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (full_moves == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        }
        /* Recall Hero, Word of Recall: the unit leaves combat */
        if (spell == SPELL_RECALL_HERO || spell == SPELL_WORD_OF_RECALL) {
            battle_units[unit].status = BATTLE_RECALLED;
        }
        if (spell == SPELL_MAGIC_VORTEX) {
            Add_Vortex(owner, x, y);
        }
        if (spell == SPELL_EARTH_TO_MUD) {
            Apply_Earth_To_Mud(x, y);
        }
        if (spell == SPELL_CRACKS_CALL) {
            Apply_Cracks_Call(x, y);
        }
        if (spell == SPELL_DISRUPT) {    /* Disrupt: breaks the wall section */
            combat_map->wall_sections[y - CITY_MIN_Y][x - CITY_MIN_X] = WALL_SECTION_BROKEN;
        }
        if (spell == SPELL_RAISE_DEAD) {
            Apply_Raise_Dead(owner, caster, x, y);
        }
        if (spell == SPELL_ANIMATE_DEAD) {
            Apply_Animate_Dead(owner, caster);
        }
        break;
    case SPELL_TYPE_SUMMONING:     /* a summoning: the unit joins the battle if Add_Unit returns 1 */
        count = Add_Unit(spell_data[spell].effect.w, owner, 0, 0, PLANE_COMBAT_SUMMON, HOME_CITY_NO_LIMIT);
        if (count == 1) {
            Add_Summoned_Battle_Unit(owner, unit_count - 1, x, y);
            Animate_Unit_Appearing(num_battle_units - 1, x, y, spell, caster);
        }
        break;
    }
    Draw_Combat_Screen();
    Show_Back_Page();
}

/* The computer's test for Holy Word, cast by player's side: looks for an enemy fantastic unit
   without Spell Lock, setting found to NOT_A_UNIT if there is one, else 0. */
int far Pick_Holy_Word_Target(int player)
{
    int i;
    int found;  /* NOT_A_UNIT when one is found */

    found = 0;
    for (i = 0; i < num_battle_units && found == 0; i++) {
        /* LATENT BUG: Holy Word would be cast for an enemy fantastic unit that has died or left the
           battle, not for one still in it. status > 0 is tested, not BATTLE_ACTIVE; but found is never
           returned (below), so the test changes nothing. Fixed in CP 1.60 (W643FIX). */
        if (battle_units[i].status > BATTLE_ACTIVE && battle_units[i].owner != player
            && battle_units[i].race >= RACE_ARCANE
            && (battle_units[i].combat_enchantments & ENCHANTMENT_SPELL_LOCK) == 0
            && (unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_SPELL_LOCK) == 0) {
            found = NOT_A_UNIT;
        }
    }
    /* BUG: a computer hero uses Holy Word from its item even with no enemy fantastic unit for it to
       hit. found is not returned, so Pick_Combat_Spell_Target takes whatever a register holds, not
       -1 for none, as Holy Word's target, and the test above stops no cast. Fixed in CP 1.60
       (W643FIX). */
}
