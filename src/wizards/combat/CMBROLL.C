/*
 * The dice of combat: hits, blocks and resistance rolls, the damage of an attack, immunities, and an
 * attack from start to end; and the computer's rating of its targets.
 */
#include "GLOBALS.H"

/* Rolls one d10 per point of attack strength and returns the hits: a roll of 8 or more, less the
   To Hit bonus to_hit (each point +10%), hits, and a 10 always does. */
int far Roll_Attack_Hits(int strength, int to_hit)
{
    int i, hits, roll;

    hits = 0;
    for (i = 0; i < strength; i++) {
        roll = Roll_Die(10);
        if (roll >= 8 - to_hit || roll == 10)
            hits++;
    }
    return hits;
}

/* Rolls one d10 per point of defense and returns the hits blocked: a roll of 8 or more, less the
   To Block bonus to_block (each point +10%). */
int far Roll_Defense_Blocks(int defense, int to_block)
{
    int i, blocks;

    blocks = 0;
    for (i = 0; i < defense; i++) {
        if (Roll_Die(10) >= 8 - to_block)
            blocks++;
    }
    return blocks;
}

/*
 * Battle unit battle_unit's Resist roll against an effect of realm realm (-1 none), its resistance
 * changed by modifier: a d10 above the resistance fails, and the return is by how much, else 0.
 */
int far Roll_Resist(struct Battle_Unit battle_unit, int modifier, int realm)
{
    int roll, resistance;

    resistance = Battle_Unit_Resistance(battle_unit, realm) + modifier;
    roll = Roll_Die(10);
    if (roll > resistance)
        return roll - resistance;
    else
        return 0;
}

/* Battle unit battle_unit's resistance against a spell or effect of realm realm (-1 for one of no
   realm, such as poison), with Charmed, Magic Immunity, Righteousness, Elemental Armor or Resist
   Elements, Bless and Resist Magic added. */
int far Battle_Unit_Resistance(struct Battle_Unit battle_unit, int realm)
{
    int resistance, unit;
    long enchantments;

    enchantments = unit_list[battle_unit.unit_idx].enchantments | battle_unit.combat_enchantments |
        battle_unit.item_enchantments;
    resistance = battle_unit.resistance;
    unit = battle_unit.unit_idx;
    if (unit_list[unit].hero_idx > -1 &&
        (hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].abilities & HERO_CHARMED))
        resistance += 30;
    if ((battle_unit.immunities & ABILITY_MAGIC_IMMUNITY) && realm >= 0)
        resistance += 30;
    /* against Chaos and Death */
    if ((enchantments & ENCHANTMENT_RIGHTEOUSNESS) && (realm == REALM_CHAOS || realm == REALM_DEATH))
        resistance += 30;
    if (realm == REALM_CHAOS || realm == REALM_NATURE) {
        if (enchantments & ENCHANTMENT_ELEMENTAL_ARMOR)
            resistance += 10;
        else if (enchantments & ENCHANTMENT_RESIST_ELEMENTS)
            resistance += 3;
    }
    if ((enchantments & ENCHANTMENT_BLESS) && (realm == REALM_CHAOS || realm == REALM_DEATH))
        resistance += 3;
    if ((enchantments & ENCHANTMENT_RESIST_MAGIC) && realm >= 0)
        resistance += 5;
    return resistance;
}

/* The immunities (immunity_table bits) that guard against battle unit unit's attack: a ranged
   attack, Thrown, Breath or Gaze when attack_mode is above 0 (Roll_Attack_Damage's attack_mode),
   else its melee. Illusions Immunity against an illusion, Missiles against a missile, Fire against
   Fire Breath, Magic against a magical attack, Weapon against normal weapons. */
int far Attack_Immunity_Flags(int unit, int attack_mode)
{
    int immunities;

    immunities = 0;
    if ((battle_units[unit].attack_flags & ABILITY_ILLUSION) > 0)
        immunities = immunities | ABILITY_ILLUSIONS_IMMUNITY;
    if (attack_mode > ATTACK_MELEE) {
        if ((battle_units[unit].ranged_attack_flags & ABILITY_ILLUSION) > 0)
            immunities = immunities | ABILITY_ILLUSIONS_IMMUNITY;
        if (battle_units[unit].ranged_attack_type / 10 == RANGED_KIND_MISSILES)  /* a missile */
            immunities = immunities | ABILITY_MISSILES_IMMUNITY;
        /* Fire and Cold Immunity do not guard against magical ranged attacks, as a Magician's or a
           Djinn's; only Magic Immunity does. */
        if (battle_units[unit].ranged_attack_type == RANGED_FIRE_BREATH)
            immunities = immunities | ABILITY_FIRE_IMMUNITY;
        if (battle_units[unit].ranged_attack_type / 10 == RANGED_KIND_MAGIC)  /* a magical attack */
            immunities = immunities | ABILITY_MAGIC_IMMUNITY;
        /* BUG: Weapon Immunity does not guard against a Thrown attack with normal weapons. The test
           "ranged_attack_type / 10 == RANGED_THROWN" never holds for a signed char (RANGED_THROWN itself gives
           10), so no Thrown attack gets ABILITY_WEAPON_IMMUNITY. Fixed in CP 1.60 (W152FIX). */
        if ((battle_units[unit].ranged_attack_type / 10 < RANGED_KIND_MAGIC
            || battle_units[unit].ranged_attack_type / 10 == RANGED_THROWN) &&
            battle_units[unit].weapon_quality == QUALITY_NORMAL)
            immunities = immunities | ABILITY_WEAPON_IMMUNITY;
    } else {
        if (battle_units[unit].weapon_quality == QUALITY_NORMAL)
            immunities = immunities | ABILITY_WEAPON_IMMUNITY;
        if ((battle_units[unit].melee_attack_flags & ABILITY_ILLUSION) > 0)
            immunities = immunities | ABILITY_ILLUSIONS_IMMUNITY;
    }
    return immunities;
}

/*
 * Rolls the damage of battle unit attacker's attack on defender, by kind as Roll_Attack_Damage gives
 * it, into defender_damage[3] and attacker_damage[3] without dealing it: a ranged attack (ranged 1;
 * -5 each when it cannot shoot), or Thrown or Breath, Gaze, First Strike, melee and counter attack,
 * all but Gaze twice under Haste. real_attack 1 lets Life Steal heal, Wall of Fire burn and Fear be rolled.
 * Changed in CP 1.60 (W153FIX): a shot is made whenever the unit has a ranged attack, even at 0
 * Range.
 */
void far Roll_Attack_Exchange_Damage(int attacker, int defender, int *defender_damage, int *attacker_damage,
    int ranged, int real_attack)
{
    int i;
    int new_damage[NUM_DAMAGE_KINDS];
    int damage, figures, hidden, lost_figures, gaze_damage, second_shot;

    lost_figures = 0;
    for (i = 0; i < NUM_DAMAGE_KINDS; i++) {
        defender_damage[i] = 0;
        attacker_damage[i] = 0;
    }
    gaze_damage = 0;
    hidden = Target_Hidden_From_Attacker(attacker, defender);
    if (ranged == 1) {
        if (battle_units[attacker].range > 0 && hidden == HIDDEN_NOT) {
            Roll_Attack_Damage(attacker, battle_units[attacker].figures, defender, ATTACK_RANGED,
                new_damage, 0, real_attack);
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                defender_damage[i] += new_damage[i];
            if (battle_units[attacker].combat_spells & COMBAT_SPELL_HASTE) {  /* a second shot, paid for here */
                second_shot = 0;
                /* BUG: a Hasted unit's second shot costs mana or ammo by battle unit 3's ranged
                   attack, not by its own, so it may cost the wrong one or not be made. The test
                   reads battle_units[i], and i is 3 after the loop above, not attacker. Fixed in
                   CP 1.60 (W744FIX). */
                if (battle_units[i].ranged_attack_type / 10 == RANGED_KIND_MAGIC
                    || (battle_units[attacker].immunities & (ABILITY_CASTER_20 | ABILITY_CASTER_40))) {
                    /* a magical attack */
                    if (battle_units[attacker].mana > 6) {
                        battle_units[attacker].mana -= 3;
                        second_shot = 1;
                    }
                } else if (battle_units[attacker].ammo > 1) {
                    second_shot = 1;
                    battle_units[attacker].ammo -= 1;
                }
                if (second_shot == 1) {
                    Roll_Attack_Damage(attacker, battle_units[attacker].figures, defender, ATTACK_RANGED, new_damage, 0,
                        real_attack);
                    for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                        defender_damage[i] += new_damage[i];
                }
            }
        } else {
            /* no shot: Apply_Battle_Unit_Damage ignores a total below 1 */
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                defender_damage[i] += -5;
        }
    } else {
        if (battle_units[attacker].ranged_attack_type >= RANGED_THROWN) {  /* Thrown, Breath or Gaze */
            Roll_Attack_Damage(attacker, battle_units[attacker].figures, defender, ATTACK_THROWN_OR_BREATH,
                new_damage, 0, real_attack);
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                defender_damage[i] += new_damage[i];
            /* Haste repeats Thrown and Breath, not Gaze (103 and up) */
            if ((battle_units[attacker].combat_spells & COMBAT_SPELL_HASTE) &&
                battle_units[attacker].ranged_attack_type < RANGED_STONING_GAZE) {
                Roll_Attack_Damage(attacker, battle_units[attacker].figures, defender,
                    ATTACK_THROWN_OR_BREATH, new_damage, 0, real_attack);
                for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                    defender_damage[i] += new_damage[i];
            }
        }
        /* the defender's Gaze, unless it is in Black Sleep, from the figures still standing */
        if (!(battle_units[defender].combat_spells & COMBAT_SPELL_BLACK_SLEEP) &&
            battle_units[defender].ranged_attack_type >= RANGED_STONING_GAZE) {
            damage = 0;
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                damage += defender_damage[i];
            damage += battle_units[defender].front_figure_damage;
            if (damage > 0)
                figures = battle_units[defender].figures - damage / battle_units[defender].hit_points;
            else
                figures = battle_units[defender].figures;
            Roll_Attack_Damage(defender, figures, attacker, ATTACK_THROWN_OR_BREATH, new_damage, 1, real_attack);
            for (i = 0; i < NUM_DAMAGE_KINDS; i++) {
                attacker_damage[i] += new_damage[i];
                gaze_damage += new_damage[i];
            }
        }
        if (real_attack)
            Apply_Wall_Of_Fire_Damage(attacker);
        if (battle_units[attacker].status != BATTLE_ACTIVE)
            return;
        /* First Strike, unless the defender has Negate First Strike: the attacker's melee before
           the counter attack */
        if ((battle_units[attacker].attack_flags & ABILITY_FIRST_STRIKE) &&
            !(battle_units[defender].abilities & ABILITY_NEGATE_FIRST_STRIKE)) {
            /* BUG: an attacker with Fear holds back one of its own figures for each defending
               figure that fails to resist it, and a defender's Fear never stops the attacker's
               figures. Count_Feared_Figures(attacker, defender) counts the defender's figures that
               the attacker's Fear stops, yet they come off the attacker's figures. Fixed in
               CP 1.60 (IW079). */
            if (real_attack == 1)
                lost_figures = Count_Feared_Figures(attacker, defender);
            /* BUG: with First Strike, figures that the defender's Gaze has just killed may still
               strike. The dead are counted as attacker_damage[i] / hit_points for each kind apart,
               leaving out front_figure_damage, the front figure's earlier wounds. Fixed in CP 1.60
               (W746FIX). */
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                lost_figures += attacker_damage[i] / battle_units[attacker].hit_points;
            Roll_Attack_Damage(attacker, battle_units[attacker].figures - lost_figures, defender, ATTACK_MELEE,
                new_damage, 0, real_attack);
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                defender_damage[i] += new_damage[i];
        }
        /* the counter attack, unless the defender is in Black Sleep, by its figures still standing
           and not stopped by the attacker's Fear */
        if (!(battle_units[defender].combat_spells & COMBAT_SPELL_BLACK_SLEEP)) {
            damage = 0;
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                damage += defender_damage[i];
            damage += battle_units[defender].front_figure_damage;
            if (damage > 0)
                figures = battle_units[defender].figures - damage / battle_units[defender].hit_points;
            else
                figures = battle_units[defender].figures;
            if (real_attack == 1)
                figures -= Count_Feared_Figures(attacker, defender);
            if (figures > 0) {
                Roll_Attack_Damage(defender, figures, attacker, ATTACK_MELEE, new_damage, 1, real_attack);
                for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                    attacker_damage[i] += new_damage[i];
                if (battle_units[defender].combat_spells & COMBAT_SPELL_HASTE) {
                    Roll_Attack_Damage(defender, figures, attacker, ATTACK_MELEE, new_damage, 1, real_attack);
                    for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                        attacker_damage[i] += new_damage[i];
                }
            }
        }
        /* the attacker's melee, at once with the counter attack, by the figures the Gaze left */
        if (!(battle_units[attacker].attack_flags & ABILITY_FIRST_STRIKE) ||
            (battle_units[defender].abilities & ABILITY_NEGATE_FIRST_STRIKE)) {
            if (real_attack == 1)
                /* BUG: as with First Strike, an attacker with Fear holds back its own figures, and a defender's
                   Fear stops none. The arguments are the wrong way round. Fixed in CP 1.60 (IW079). */
                lost_figures = Count_Feared_Figures(attacker, defender);
            gaze_damage += battle_units[attacker].front_figure_damage;
            lost_figures += gaze_damage / battle_units[attacker].hit_points;
            Roll_Attack_Damage(attacker, battle_units[attacker].figures - lost_figures, defender, ATTACK_MELEE,
                new_damage, 0, real_attack);
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                defender_damage[i] += new_damage[i];
        }
        if (battle_units[attacker].combat_spells & COMBAT_SPELL_HASTE) {  /* a second melee */
            Roll_Attack_Damage(attacker, battle_units[attacker].figures - lost_figures, defender, ATTACK_MELEE,
                new_damage, 0, real_attack);
            for (i = 0; i < NUM_DAMAGE_KINDS; i++)
                defender_damage[i] += new_damage[i];
        }
    }
}

/*
 * Rolls the damage that figures figures of battle unit attacker deal battle unit defender in one
 * attack, with its touch, gaze and Immolation effects, into new_damage[3] by kind (DAMAGE_ constants).
 * attack_mode is an ATTACK_ constant; counter_attack is 1 for the
 * defender's counter attack; heal_attacker lets Life Steal heal.
 * Changed in CP 1.60 (IW080): the attacker's ranged To Hit counts for Thrown, Breath and Gaze
 * attacks too, not only for a shot.
 * Changed in CP 1.60 (IW081): the defender's To Block no longer lowers the attacker's melee To Hit
 * as well.
 * Changed in CP 1.60 (IW082): a defender on the four middle squares (6-7, 11-12) of a walled city
 * gets a standing wall's +3 defense, not +1.
 * Changed in CP 1.60 (W153FIX): an attack of 0 strength is still made, so its touch and other
 * special effects still strike.
 * Changed in CP 1.60 (W154FIX): Immolation burns only in melee, not with Thrown, Breath, Gaze or a
 * shot.
 * Changed in CP 1.60 (W496FIX): Death Immunity, like Magic Immunity, keeps a unit from taking
 * Create Undead's damage.
 */
int far Roll_Attack_Damage(int attacker, int figures, int defender, int attack_mode, int *new_damage,
    int counter_attack, int heal_attacker)
{
    int i, j, k, damage, distance_penalty, defense, attack_type, realm, strength, attack_flags,
        item_attack_flags, immunities, to_hit, unused;
    int to_block, pending_damage, front_damage;
    int effect_damage[NUM_DAMAGE_KINDS];
    long enchantments;
    int modifier;

    front_damage = battle_units[defender].front_figure_damage;
    enchantments = unit_list[battle_units[defender].unit_idx].enchantments |
        battle_units[defender].combat_enchantments | battle_units[defender].item_enchantments;
    unused = 0;
    strength = 0;
    damage = 0;
    to_hit = battle_units[attacker].to_hit;
    for (i = 0; i < NUM_DAMAGE_KINDS; i++)
        new_damage[i] = 0;
    if (figures <= 0)
        return 0;
    attack_flags = battle_units[attacker].attack_flags;
    to_block = battle_units[defender].to_block;
    immunities = Attack_Immunity_Flags(attacker, attack_mode);
    if (attack_mode > ATTACK_MELEE) {
        attack_flags = attack_flags | battle_units[attacker].ranged_attack_flags;
        item_attack_flags = battle_units[attacker].ranged_attack_flags;
        strength = battle_units[attacker].range;
        realm = Attack_Realm(battle_units[attacker].ranged_attack_type, attacker);
        attack_type = battle_units[attacker].ranged_attack_type;
        if (attack_type == RANGED_LIGHTNING_BREATH)
            attack_flags = attack_flags | ABILITY_ARMOR_PIERCING;
        if (attack_type == RANGED_DOOM_GAZE)
            attack_flags = attack_flags | ABILITY_AUTOMATIC_DAMAGE;
        if (attack_mode == ATTACK_RANGED) {
            if (Battle_Unit_Has_Ranged_Attack(attacker)) {
                to_hit += battle_units[attacker].ranged_to_hit;
                if (battle_units[attacker].ranged_attack_type / 10 != RANGED_KIND_MAGIC) {  /* not a magical attack */
                    distance_penalty = Battle_Unit_Distance(attacker, defender) / 3;
                    if ((battle_units[attacker].abilities & ABILITY_LONG_RANGE) && distance_penalty > 0)
                        distance_penalty = 1;
                    to_hit -= distance_penalty;
                }
            } else
                strength = 0;
        }
    } else {
        attack_flags = attack_flags | battle_units[attacker].melee_attack_flags;
        item_attack_flags = battle_units[attacker].melee_attack_flags;
        to_hit = to_hit + (battle_units[attacker].melee_to_hit - battle_units[defender].to_block);
        strength = battle_units[attacker].melee;
        realm = Attack_Realm(MELEE_ATTACK, attacker);
        attack_type = 0;
    }
    for (i = 0; i < NUM_DAMAGE_KINDS; i++)
        effect_damage[i] = 0;
    /* Invisibility, unless the attacker has Illusions Immunity */
    if (((enchantments & ENCHANTMENT_INVISIBILITY) ||
        (battle_units[defender].abilities & ABILITY_INVISIBILITY)) &&
        !(battle_units[attacker].immunities & ABILITY_ILLUSIONS_IMMUNITY))
        to_hit--;
    if (counter_attack == 1)  /* -1 To Hit for every two attacks the unit has taken this turn */
        to_hit -= battle_units[attacker].times_attacked / 2;
    /* only a flier, a counter attack or a unit with Thrown, Breath or Gaze reaches a Flying
       defender in melee */
    if ((battle_units[defender].movement_flags & ABILITY_FLYING) && attack_mode == ATTACK_MELEE &&
        (battle_units[attacker].movement_flags & ABILITY_FLYING) == 0 && counter_attack != 1 &&
        battle_units[attacker].ranged_attack_type < RANGED_THROWN)
        return;
    if (!(battle_units[defender].immunities & ABILITY_MAGIC_IMMUNITY)) {
        if (battle_units[attacker].spell_abilities & ABILITY_IMMOLATION)  /* a strength 4 Fireball */
            Roll_Spell_Damage(SPELL_FIREBALL, defender, effect_damage, 4);
        /* Stoning Gaze (103); Doom Gaze (104, the Chaos Spawn's) also stones, and kills as Death
           Gaze (105) does */
        if ((attack_type == RANGED_STONING_GAZE || attack_type == RANGED_DOOM_GAZE)
            && !(battle_units[defender].immunities & ABILITY_STONING_IMMUNITY)) {
            for (i = 0; i < battle_units[defender].figures; i++) {
                if (Roll_Resist(battle_units[defender], -abs(battle_units[attacker].ability_strength),
                    REALM_NATURE) > 0)
                    effect_damage[DAMAGE_IRREVERSIBLE] += battle_units[defender].hit_points;
            }
        }
        if ((attack_type == RANGED_DOOM_GAZE || attack_type == RANGED_DEATH_GAZE)
            && !(battle_units[defender].immunities & ABILITY_DEATH_IMMUNITY)) {
            for (i = 0; i < battle_units[defender].figures; i++) {
                if (Roll_Resist(battle_units[defender], -abs(battle_units[attacker].ability_strength), REALM_DEATH) > 0)
                    effect_damage[DAMAGE_NORMAL] += battle_units[defender].hit_points;
            }
        }
    }
    if (battle_units[defender].combat_spells & COMBAT_SPELL_BLACK_SLEEP)  /* every point hits, unblocked */
        attack_flags = attack_flags | ABILITY_AUTOMATIC_DAMAGE;
    if (strength <= 0)
        return;
    defense = Battle_Unit_Defense(defender, attack_type, immunities, attack_flags, realm);
    if (attack_flags & ABILITY_ELDRITCH_WEAPON)
        to_block--;
    if (Battle_Unit_Within_City_Walls(defender) == 1 && Battle_Unit_Within_City_Walls(attacker) == 0 &&
        combat_map->city_walls != 0) {
        if (Square_Has_Standing_City_Wall(battle_units[defender].x, battle_units[defender].y))
            defense += 3;
        else
            defense++;
    }
    for (i = 0; i < figures; i++) {
        if (!(battle_units[defender].immunities & ABILITY_MAGIC_IMMUNITY)) {
            /* Dispel Evil, on Chaos and Death units, the more so on undead */
            if ((attack_flags & ABILITY_DISPEL_EVIL) && (battle_units[defender].race == RACE_CHAOS ||
                battle_units[defender].race == RACE_DEATH)) {
                modifier = -4;
                if (unit_list[battle_units[defender].unit_idx].mutations & MUTATION_UNDEAD)
                    modifier -= 5;
                if (Roll_Resist(battle_units[defender], modifier, REALM_LIFE) > 0)
                    effect_damage[DAMAGE_IRREVERSIBLE] += battle_units[defender].hit_points;
            }
            /* Stoning Touch, a point harder to resist from a Stoning item */
            if ((attack_flags & ABILITY_STONING_TOUCH) &&
                !(battle_units[defender].immunities & ABILITY_STONING_IMMUNITY)) {
                modifier = -abs(battle_units[attacker].ability_strength);
                if (item_attack_flags & ABILITY_STONING_TOUCH)
                    modifier--;
                if (Roll_Resist(battle_units[defender], modifier, REALM_NATURE) > 0)
                    effect_damage[DAMAGE_IRREVERSIBLE] += battle_units[defender].hit_points;
            }
            /* Death Touch, 3 points harder to resist from a Death item */
            if ((attack_flags & ABILITY_DEATH_TOUCH) && !(battle_units[defender].immunities & ABILITY_DEATH_IMMUNITY)) {
                modifier = -abs(battle_units[attacker].ability_strength);
                if (item_attack_flags & ABILITY_DEATH_TOUCH)
                    modifier -= 3;
                if (Roll_Resist(battle_units[defender], modifier, REALM_DEATH) > 0)
                    effect_damage[DAMAGE_NORMAL] += battle_units[defender].hit_points;
            }
            if ((attack_flags & ABILITY_LIFE_STEAL) && !(battle_units[defender].immunities & ABILITY_DEATH_IMMUNITY)) {
                modifier = -abs(battle_units[attacker].ability_strength);
                j = Roll_Resist(battle_units[defender], modifier, REALM_DEATH);
                effect_damage[DAMAGE_RAISES_UNDEAD] += j;
                if (heal_attacker)
                    Heal_Battle_Unit(attacker, j, 1);
            }
            if ((attack_flags & ABILITY_DESTRUCTION) && Roll_Resist(battle_units[defender], 0, REALM_CHAOS) > 0)
                effect_damage[DAMAGE_IRREVERSIBLE] += battle_units[defender].hit_points;
        }
        if (attack_flags & ABILITY_AUTOMATIC_DAMAGE) {  /* a Chaos item's is half the strength */
            damage = (item_attack_flags & ABILITY_AUTOMATIC_DAMAGE) ? strength / 2 : strength;
        } else {
            damage += Roll_Attack_Hits(strength, to_hit);
            /* Blur, cast by the defender's side, stops each hit on a roll of 10. */
            /* BUG: Blur does not guard a unit that has Illusions Immunity, yet works against an
               attacker that has it. The test reads battle_units[defender].immunities, not
               battle_units[attacker].immunities. Fixed in CP 1.60 (W156FIX). */
            if ((battle_units[defender].owner == combat_attacker &&
                combat_wide_enchantments[COMBAT_WIDE_BLUR] > 0 &&
                !(battle_units[defender].immunities & ABILITY_ILLUSIONS_IMMUNITY)) ||
                (battle_units[defender].owner == combat_defender &&
                combat_wide_enchantments[COMBAT_WIDE_BLUR + 1] > 0 &&
                !(battle_units[defender].immunities & ABILITY_ILLUSIONS_IMMUNITY))) {
                /* BUG: Blur stops fewer hits than its one in ten. Each hit it stops lowers damage,
                   the loop's bound, so the last hits go unrolled. Fixed in CP 1.60 (W156FIX). */
                for (k = 0; k < damage; k++) {
                    if (Roll_Die(10) == 10)
                        damage--;
                }
            }
            damage -= Roll_Defense_Blocks(defense, to_block);
            if (enchantments & ENCHANTMENT_INVULNERABILITY)
                damage -= 2;
            if (damage < 0)
                damage = 0;
        }
        /* Poison: a point of damage for each point of poison strength not resisted */
        if ((battle_units[attacker].attack_flags & ABILITY_POISON) &&
            !(battle_units[defender].immunities & ABILITY_POISON_IMMUNITY)) {
            for (j = 0; j < battle_units[attacker].poison_strength; j++) {
                if (Roll_Resist(battle_units[defender], 0, REALM_NONE) > 0) {
                    if ((battle_units[attacker].abilities & ABILITY_CREATE_UNDEAD) &&
                        !(battle_units[defender].immunities & ABILITY_MAGIC_IMMUNITY))
                        effect_damage[DAMAGE_RAISES_UNDEAD]++;
                    else
                        effect_damage[DAMAGE_NORMAL]++;
                }
            }
        }
        /* the damage of the effects and on the wounded front figure counts toward killing it;
           what kills a figure carries on to the next, which blocks afresh */
        pending_damage = 0;
        for (j = 0; j < NUM_DAMAGE_KINDS; j++)
            pending_damage += effect_damage[j];
        pending_damage += front_damage;
        while (battle_units[defender].hit_points <= damage + pending_damage) {
            damage -= battle_units[defender].hit_points;
            if (damage < 0) {
                if ((battle_units[attacker].abilities & ABILITY_CREATE_UNDEAD) &&
                    !(battle_units[defender].immunities & ABILITY_MAGIC_IMMUNITY))
                    new_damage[DAMAGE_RAISES_UNDEAD] += battle_units[defender].hit_points + damage;
                else
                    new_damage[DAMAGE_NORMAL] += battle_units[defender].hit_points + damage;
                pending_damage += damage;
                damage = 0;
            } else {
                if ((battle_units[attacker].abilities & ABILITY_CREATE_UNDEAD) &&
                    !(battle_units[defender].immunities & ABILITY_MAGIC_IMMUNITY))
                    new_damage[DAMAGE_RAISES_UNDEAD] += battle_units[defender].hit_points;
                else
                    new_damage[DAMAGE_NORMAL] += battle_units[defender].hit_points;
                if (!(attack_flags & ABILITY_AUTOMATIC_DAMAGE)) {
                    damage -= Roll_Defense_Blocks(defense, to_block);
                    if (enchantments & ENCHANTMENT_INVULNERABILITY)
                        damage -= 2;
                }
                if (damage < 0)
                    damage = 0;
            }
        }
        if ((battle_units[attacker].abilities & ABILITY_CREATE_UNDEAD) &&
            !(battle_units[defender].immunities & ABILITY_MAGIC_IMMUNITY))
            new_damage[DAMAGE_RAISES_UNDEAD] += damage;
        else
            new_damage[DAMAGE_NORMAL] += damage;
        front_damage = pending_damage + damage;
        damage = 0;
        unused = 0;
        for (j = 0; j < NUM_DAMAGE_KINDS; j++) {
            new_damage[j] += effect_damage[j];
            effect_damage[j] = 0;
        }
    }
    /* LATENT BUG: a caller that read the result would get whatever the last calculation left.
       Only the return for figures <= 0 gives a value; the two bare returns above and this end
       give none. No caller of Roll_Attack_Damage reads it. */
}

/* Battle unit unit's defense against an attack of ranged attack type attack_type (0 melee; a
   damage spell passes RANGED_NATURE, a magical attack's), with the immunities that guard against it
   (Attack_Immunity_Flags's, or a spell's own), attack flags attack_flags and of realm realm:
   0 against an illusion, at least 10 with Weapon Immunity, 50 when immune. */
int far Battle_Unit_Defense(int unit, int attack_type, int immunities, int attack_flags, int realm)
{
    long enchantments;
    int defense, immune;

    immune = IMMUNE_NO;
    enchantments = unit_list[battle_units[unit].unit_idx].enchantments |
        battle_units[unit].combat_enchantments | battle_units[unit].item_enchantments;
    defense = battle_units[unit].defense;
    if ((immunities & battle_units[unit].immunities) & ABILITY_ILLUSIONS_IMMUNITY)
        immunities = immunities ^ ABILITY_ILLUSIONS_IMMUNITY;
    if (immunities & ABILITY_ILLUSIONS_IMMUNITY)  /* an illusion, which it cannot see through */
        return 0;
    if ((battle_units[unit].abilities & ABILITY_LARGE_SHIELD) > 0 && attack_type)
        defense += 2;
    if ((battle_units[unit].immunities & immunities) && attack_type)
        immune = IMMUNE_YES;
    /* BUG: a unit with both Missiles and Weapon Immunity defends at only 10 against a missile
       attack with normal weapons, not 50. For Weapon
       Immunity immune is set to IMMUNE_NORMAL_WEAPONS, over the IMMUNE_YES that Missiles Immunity set just
       above. Fixed in CP 1.60 (IW083). */
    if ((immunities & battle_units[unit].immunities) & ABILITY_WEAPON_IMMUNITY)
        immune = IMMUNE_NORMAL_WEAPONS;
    if ((battle_units[unit].immunities & ABILITY_MAGIC_IMMUNITY) && realm > REALM_NONE && attack_type)
        immune = IMMUNE_YES;
    if (realm == REALM_CHAOS || realm == REALM_DEATH) {
        if (enchantments & ENCHANTMENT_BLESS)
            defense += 3;
        /* BUG: a hero's Righteousness item, unlike the spell, does not make it immune to Chaos and
           Death ranged attacks, breath and gaze, which strike its own defense rather than 50. Damage
           spells and a Death Gaze's kill roll it does guard against, as Roll_Spell_Damage and
           Battle_Unit_Resistance test item_enchantments. The test here reads only unit_list's
           enchantments and combat_enchantments, leaving out item_enchantments. Fixed in CP 1.60
           (W694FIX). */
        if (((unit_list[battle_units[unit].unit_idx].enchantments & ENCHANTMENT_RIGHTEOUSNESS) ||
             (battle_units[unit].combat_enchantments & ENCHANTMENT_RIGHTEOUSNESS)) && attack_type)
            immune = IMMUNE_YES;
    }
    if ((realm == REALM_CHAOS || realm == REALM_NATURE) && attack_type) {
        if (enchantments & ENCHANTMENT_ELEMENTAL_ARMOR)
            defense += 10;
        else if (enchantments & ENCHANTMENT_RESIST_ELEMENTS)
            defense += 3;
    }
    if (attack_flags & ABILITY_ARMOR_PIERCING)
        defense /= 2;
    if (immune == IMMUNE_NORMAL_WEAPONS && defense < 10)
        defense = 10;
    if (immune == IMMUNE_YES)
        return 50;
    return defense;
}

/* The realm (a REALM_ constant) of an attack of
   ranged attack type attack_type by battle unit unit; a melee attack has its race's realm. */
int far Attack_Realm(int attack_type, int unit)
{
    int realm;

    realm = REALM_NONE;
    switch (attack_type) {
    case MELEE_ATTACK:
        if (battle_units[unit].race < RACE_ARCANE)  /* a normal race */
            realm = REALM_NONE;
        else if (battle_units[unit].race == RACE_ARCANE)
            realm = REALM_ARCANE;
        else
            realm = battle_units[unit].race - RACE_NATURE;
        break;
    case RANGED_ROCK: realm = REALM_NONE; break;
    case RANGED_CANNON: realm = REALM_NONE; break;
    case RANGED_BOW: realm = REALM_NONE; break;
    case RANGED_SLING: realm = REALM_NONE; break;
    case RANGED_MISSILE_22: realm = REALM_NONE; break;
    case RANGED_LIGHTNING: realm = REALM_CHAOS; break;
    case RANGED_FIREBALL: realm = REALM_CHAOS; break;
    case RANGED_ILLUSION: realm = REALM_SORCERY; break;
    case RANGED_DEATH_BOLT: realm = REALM_CHAOS; break;
    case RANGED_ICE_BOLT: realm = REALM_NATURE; break;
    case RANGED_HOLY: realm = REALM_NATURE; break;
    case RANGED_DARK_ELF: realm = REALM_CHAOS; break;
    case RANGED_SPRITE: realm = REALM_NATURE; break;
    case RANGED_NATURE: realm = REALM_NATURE; break;
    case RANGED_THROWN: realm = REALM_NONE; break;
    case RANGED_FIRE_BREATH: realm = REALM_CHAOS; break;
    case RANGED_LIGHTNING_BREATH: realm = REALM_CHAOS; break;
    case RANGED_STONING_GAZE: realm = REALM_NATURE; break;
    case RANGED_DOOM_GAZE: realm = REALM_CHAOS; break;
    case RANGED_DEATH_GAZE: realm = REALM_DEATH; break;
    }
    return realm;
}

/* Sets the combat's Darkness and True Light (combat_wide_enchantments 1-3) from Cloud of Shadow,
   Heavenly Light and Eternal Night, and each player's best Holy Bonus, Resistance To All (with
   Prayermaster, then plus Holy Bonus) and Leadership bonus among its battle units. terrain is
   Get_Combat_Terrain's code: at 1, a city in strategic combat, the defender's units get +3 defense.
   Changed in CP 1.60 (IW084): in strategic combat at a city the defender's units get +2 defense,
   and only where City Walls (or a Wall of Fire) stand, not +3 always.
   Changed in CP 1.60 (W755FEAT): it also records, for the combat info panel, which side has a unit
   or hero aura in effect. */
void far Calc_Combat_Bonuses(int terrain)
{
    int i, owner;
    int resistance, leadership;

    if (combat_map->city_enchantments[CITY_SPELL_CLOUD_OF_SHADOW] > 0)  /* Cloud of Shadow: the defender's Darkness */
        combat_wide_enchantments[COMBAT_WIDE_DARKNESS + 1] = 2;
    if (combat_map->city_enchantments[CITY_SPELL_HEAVENLY_LIGHT] > 0)  /* Heavenly Light: the defender's True Light */
        combat_wide_enchantments[COMBAT_WIDE_TRUE_LIGHT + 1] = 2;
    for (i = 0; i < num_players; i++) {
        /* Eternal Night, unless Heavenly Light shines */
        if (wizard_records[i].enchantments[GLOBAL_ETERNAL_NIGHT] > 0 &&
            combat_wide_enchantments[COMBAT_WIDE_TRUE_LIGHT + 1] != 2) {
            if (i == combat_attacker)
                combat_wide_enchantments[COMBAT_WIDE_DARKNESS] = 3;
            else if (i == combat_defender)
                combat_wide_enchantments[COMBAT_WIDE_DARKNESS + 1] = 3;
            else {
                combat_wide_enchantments[COMBAT_WIDE_DARKNESS + 1] = 3;
                combat_wide_enchantments[COMBAT_WIDE_DARKNESS] = 3;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        holy_bonus[i] = 0;
        resistance_to_all_bonus[i] = 0;
        leadership_bonus[i] = 0;
    }
    for (i = 0; i < num_battle_units; i++) {
        leadership = 0;
        if (battle_units[i].status != BATTLE_ACTIVE)
            continue;
        if (terrain == COMBAT_TERRAIN_CITY && battle_units[i].owner == combat_defender)
            battle_units[i].defense += 3;
        owner = battle_units[i].owner;
        if ((battle_units[i].spell_abilities & ABILITY_HOLY_BONUS) &&
            battle_units[i].ability_strength > holy_bonus[owner])
            holy_bonus[owner] = battle_units[i].ability_strength;
        if ((battle_units[i].spell_abilities & ABILITY_RESISTANCE_TO_ALL) &&
            battle_units[i].ability_strength > resistance_to_all_bonus[owner])
            resistance_to_all_bonus[owner] = battle_units[i].ability_strength;
        if (unit_list[battle_units[i].unit_idx].hero_idx < 0)
            continue;
        /* BUG: a hero fighting for another side (Possession, Confusion) gets the Prayermaster and
           Leadership of that side's hero of its type, not its own. hero_stats is indexed by
           battle_units[i].owner, not by the hero's unit_list owner. Fixed in CP 1.60 (W725FIX). */
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & HERO_PRAYERMASTER) {
            resistance = unit_list[battle_units[i].unit_idx].level + 1;
            if (resistance_to_all_bonus[owner] < resistance)
                resistance_to_all_bonus[owner] = resistance;
        }
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & HERO_SUPER_PRAYERMASTER) {
            resistance = (unit_list[battle_units[i].unit_idx].level + 1) * 3 / 2;
            if (resistance_to_all_bonus[owner] < resistance)
                resistance_to_all_bonus[owner] = resistance;
        }
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & HERO_LEADERSHIP)
            leadership = (unit_list[battle_units[i].unit_idx].level + 1) / 3;
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & HERO_SUPER_LEADERSHIP)
            leadership = (unit_list[battle_units[i].unit_idx].level + 1) / 2;
        if (leadership_bonus[owner] < leadership)
            leadership_bonus[owner] = leadership;
    }
    /* BUG: the Holy Bonus of neutral units raises their melee and defense but not their
       resistance. This loop runs to num_players, and the neutral player is past it. Fixed in
       CP 1.60 (W425FIX). */
    for (i = 0; i < num_players; i++)
        resistance_to_all_bonus[i] += holy_bonus[i];
}

/*
 * Battle unit attacker attacks battle unit target, or the city wall on square (x, y) when target
 * is NOT_A_UNIT: shows it, deals the damage, pays the moves, mana or ammo, and lets a Wall Crusher break
 * the wall it strikes. Returns 0 when the target is hidden from a shot (no attack is made).
 * Changed in CP 1.60 (W747FIX): a shot, at a unit or a wall, uses up all the attacker's moves left,
 * not 10 of them.
 */
int far Battle_Unit_Attack(int attacker, int target, int x, int y)
{
    int i, attacker_total, target_total;
    int target_damage[NUM_DAMAGE_KINDS], attacker_damage[NUM_DAMAGE_KINDS];
    int ranged, hidden, wall_broken;  /* ranged first holds the distance to the target */

    if (battle_units[attacker].owner)  /* a computer player's unit acts this turn */
        ai_idle_turns = -1;
    if (target != NOT_A_UNIT) {
        x = battle_units[target].x;
        y = battle_units[target].y;
        hidden = Target_Hidden_From_Attacker(attacker, target);
        ranged = Battle_Unit_Distance(attacker, target);
        if (ranged > 1) {  /* from afar: a shot, unless the target cannot be seen */
            if (hidden != HIDDEN_NOT) {
                if (hidden == HIDDEN_INVISIBLE) {
                    if (battle_units[attacker].owner == PLAYER_HUMAN && auto_combat == 0) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_INVISIBLE_AT_RANGE, 1,
                            MESSAGE_RECORD_SIZE);
                        Show_Alt_Warning(message_buffer);
                    }
                    return 0;
                }
                if (hidden == HIDDEN_WALL_OF_DARKNESS) {
                    if (battle_units[attacker].owner == PLAYER_HUMAN && auto_combat == 0) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                            TEXT_WALL_OF_DARKNESS_BLOCKS, 1, MESSAGE_RECORD_SIZE);
                        Show_Alt_Warning(message_buffer);
                    }
                    return 0;
                }
            } else
                ranged = 1;
        } else {
            /* adjacent: a unit stronger at range than half its melee shoots, unless the target is
               immune to its missiles or magic */
            if (battle_units[attacker].range > battle_units[attacker].melee / 2 &&
                Battle_Unit_Has_Ranged_Attack(attacker)) {
                if ((battle_units[attacker].ranged_attack_type / 10 == RANGED_KIND_MISSILES
                        && (battle_units[target].immunities & ABILITY_MISSILES_IMMUNITY))
                    || (battle_units[attacker].ranged_attack_type / 10 == RANGED_KIND_MAGIC
                        && (battle_units[target].immunities & ABILITY_MAGIC_IMMUNITY)))
                    ranged = 0;
                else
                    ranged = 1;
            } else
                ranged = 0;
        }
        if (hidden > 0)  /* a hidden target next to it is fought in melee */
            ranged = 0;
        battle_units[attacker].facing_x = battle_units[target].x;
        battle_units[attacker].facing_y = battle_units[target].y;
        Roll_Attack_Exchange_Damage(attacker, target, target_damage, attacker_damage, ranged, 1);
        battle_units[target].times_attacked += 1;
        attacker_total = 0;
        target_total = 0;
        for (i = 0; i < NUM_DAMAGE_KINDS; i++) {
            attacker_total += attacker_damage[i];
            target_total += target_damage[i];
        }
        if (ranged == 1) {
            Animate_Ranged_Attack(attacker, target, target_total, x, y);
            battle_units[attacker].moves -= 20;
            if (battle_units[attacker].moves < 0)
                battle_units[attacker].moves = 0;
            /* a hero's or Caster's magical attack costs 3 mana, any other shot 1 ammo */
            if ((unit_list[battle_units[attacker].unit_idx].hero_idx > -1 ||
                (battle_units[attacker].immunities & (ABILITY_CASTER_20 | ABILITY_CASTER_40))) &&
                battle_units[attacker].ranged_attack_type / 10 == RANGED_KIND_MAGIC) {
                if (battle_units[attacker].mana > 3)
                    battle_units[attacker].mana -= 3;
                else
                    battle_units[attacker].mana = 0;
                if (battle_units[attacker].mana < 3) {
                    battle_units[attacker].ranged_attack_type = RANGED_NONE;
                    battle_units[attacker].range = 0;
                }
            } else {
                battle_units[attacker].ammo -= 1;
                if (battle_units[attacker].ammo <= 0) {
                    battle_units[attacker].ranged_attack_type = RANGED_NONE;
                    battle_units[attacker].range = 0;
                }
            }
        } else {
            Animate_Melee_Attack(attacker, target, attacker_total, target_total, battle_units[target].x,
                battle_units[target].y);
            battle_units[attacker].moves -= (Calculate_Battle_Unit_Movement(attacker) + 1) / 2;
            if (battle_units[attacker].moves < 0)
                battle_units[attacker].moves = 0;
        }
        Apply_Battle_Unit_Damage(target, target_damage);
        Apply_Battle_Unit_Damage(attacker, attacker_damage);
    }
    /* a Wall Crusher of the attacking side breaks a standing city wall it strikes, 25% of the
       time from afar and 50% in melee, whether it aims at the wall or at a unit on it */
    wall_broken = 0;
    if ((battle_units[attacker].abilities & ABILITY_WALL_CRUSHER) &&
        battle_units[attacker].owner != combat_defender && Square_Has_Standing_City_Wall(x, y)) {
        if (target == NOT_A_UNIT) {
            if (abs(battle_units[attacker].x - x) > 1 || abs(battle_units[attacker].y - y) > 1) {
                if (Roll_Die(100) <= 25)
                    wall_broken = 1;
                /* target_total unset, but unused for NOT_A_UNIT */
                Animate_Ranged_Attack(attacker, target, target_total, x, y);
                battle_units[attacker].moves -= 20;
                /* LATENT BUG: a Caster's magical shot at a wall would cost ammo, not mana, and a
                   hero would lose its magical attack below 5 mana, not below 3. Unlike the shot at
                   a unit above, the test leaves out ABILITY_CASTER_20 and ABILITY_CASTER_40 and the
                   mana is compared with 5; no hero or Caster is a Wall Crusher. */
                if (unit_list[battle_units[attacker].unit_idx].hero_idx > -1
                    && battle_units[attacker].ranged_attack_type / 10 == RANGED_KIND_MAGIC) {
                    if (battle_units[attacker].mana > 3)
                        battle_units[attacker].mana -= 3;
                    else
                        battle_units[attacker].mana = 0;
                    if (battle_units[attacker].mana < 5) {
                        battle_units[attacker].ranged_attack_type = RANGED_NONE;
                        battle_units[attacker].range = 0;
                    }
                } else {
                    battle_units[attacker].ammo -= 1;
                    if (battle_units[attacker].ammo <= 0) {
                        battle_units[attacker].ranged_attack_type = RANGED_NONE;
                        battle_units[attacker].range = 0;
                    }
                }
            } else {
                if (Roll_Die(100) <= 50)
                    wall_broken = 1;
                /* BUG: a Wall Crusher striking a city wall in melee is shown hit, though it takes
                   no damage. attacker_total is set only when target is not NOT_A_UNIT, so
                   Animate_Melee_Attack gets whatever the stack held. Fixed in CP 1.60 (W477FIX). */
                Animate_Melee_Attack(attacker, target, attacker_total, target_total, x, y);
                battle_units[attacker].moves -= (Calculate_Battle_Unit_Movement(attacker) + 1) / 2;
            }
        } else {
            if (abs(battle_units[attacker].x - x) > 1 || abs(battle_units[attacker].y - y) > 1) {
                if (Roll_Die(100) <= 25)
                    wall_broken = 1;
            } else {
                if (Roll_Die(100) <= 50)
                    wall_broken = 1;
            }
        }
        if (wall_broken)
            combat_map->wall_sections[y - CITY_MIN_Y][x - CITY_MIN_X] = WALL_SECTION_BROKEN;
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    /* LATENT BUG: a caller that read the result of an attack made would get whatever the last
       call left. Only the returns for a hidden target give a value (0); this end gives none. No
       caller of Battle_Unit_Attack reads it. */
}

/* The distance in squares between battle units unit and other: the larger of |dx| and |dy|. */
int far Battle_Unit_Distance(int unit, int other)
{
    int dx, dy;

    dx = abs(battle_units[unit].x - battle_units[other].x);
    dy = abs(battle_units[unit].y - battle_units[other].y);
    if (dx > dy)
        return dx;
    else
        return dy;
}

/*
 * The computer's rating of battle unit target as the target of a melee (ranged 0) or ranged
 * (ranged 1) attack by battle unit unit: its strength less the target's defense, adjusted by the
 * target's threat and state and by the walls; -200 for a flier it cannot reach, -20 to avoid.
 * Changed in CP 1.60 (IW087): a target it can reach this turn rates 5 higher when already damaged.
 * Changed in CP 1.60 (W158AI): a target with a ranged attack rates +3 plus a quarter of its Range
 * (not +2 plus a third), one that can Meld With Node at a node +20 (not +3), its current target +2
 * (not +10), one under Black Sleep +12 for any attack (not +20 for a shot), and one it can reach
 * this turn +6 (not +25), +12 more if the unit has Thrown, Breath or Gaze.
 * Changed in CP 1.60 (W463AI): a Wall Crusher goes for a target on a standing wall as for one in
 * the gate (+5), and other attackers shun such targets, and those at (6-7, 11-12), at -100, not
 * -20.
 */
int far AI_Rate_Attack_Target(int unit, int target, int ranged)
{
    int strength, defense, score = -100, target_strength, distance_penalty, attack_type, realm,
        unused_item_attack_flags, attack_flags, immunities, to_hit;
    int wall_damage[3];

    /* a Flying target, out of reach of a unit that neither flies nor shoots */
    /* BUG: the computer may send a unit with a missile or magical attack, that neither flies nor
       has Thrown, Breath or Gaze, to melee a flier it cannot hit. The -200 test ignores ranged and
       asks only for ranged_attack_type -1, so rating a melee attack (ranged 0) such a unit escapes
       it. Fixed in CP 1.60 (W471FIX). */
    if ((battle_units[target].movement_flags & ABILITY_FLYING) &&
        (battle_units[unit].movement_flags & ABILITY_FLYING) == 0 &&
        battle_units[unit].ranged_attack_type == RANGED_NONE)
        return -200;

    target_strength = battle_units[target].range > battle_units[target].melee ? battle_units[target].range :
        battle_units[target].melee;
    attack_flags = battle_units[unit].attack_flags;
    /* to_hit, and the melee item_attack_flags, are worked out as for an attack but never used */
    to_hit = battle_units[unit].to_hit;

    if (ranged) {
        immunities = Attack_Immunity_Flags(unit, ranged);
        attack_flags = attack_flags | battle_units[unit].ranged_attack_flags;
        strength = battle_units[unit].range;
        realm = Attack_Realm(battle_units[unit].ranged_attack_type, unit);
        attack_type = battle_units[unit].ranged_attack_type;
        to_hit += battle_units[unit].ranged_to_hit;
        if (battle_units[unit].ranged_attack_type / 10 != RANGED_KIND_MAGIC) {  /* not a magical attack */
            distance_penalty = Battle_Unit_Distance(unit, target) / 3;
            if ((battle_units[unit].abilities & ABILITY_LONG_RANGE) && distance_penalty > 0)
                distance_penalty = 1;
            to_hit -= distance_penalty;
        }
    } else {
        immunities = Attack_Immunity_Flags(unit, ranged);
        attack_flags = attack_flags | battle_units[unit].melee_attack_flags;
        unused_item_attack_flags = battle_units[unit].melee_attack_flags;
        to_hit += battle_units[unit].melee_to_hit - battle_units[target].to_block;
        strength = battle_units[unit].melee;
        realm = Attack_Realm(MELEE_ATTACK, unit);
        attack_type = 0;
    }

    defense = Battle_Unit_Defense(target, attack_type, immunities, attack_flags, realm);
    score = strength - defense;

    if (Battle_Unit_Has_Ranged_Attack(target))
        score += battle_units[target].range / 3 + 2;

    if ((battle_units[target].combat_spells & COMBAT_SPELL_CONFUSION) > 0)
        score -= 10;

    /* at a node (or fallen temple), a defender goes for units that can Meld With Node; else a unit
       shuns targets too weak to hurt it. unit < 40 always holds: there are at most 36 battle units */
    if (combat_map->structure >= STRUCTURE_SORCERY_NODE && score > 0 && unit < 40 &&
        battle_units[unit].owner == combat_defender &&
        (battle_units[target].abilities & ABILITY_MELD_WITH_NODE))
        score += 3;
    else if (score > 0 && unit < 40 && battle_units[unit].defense / 2 > target_strength)
        score -= 10;

    if (battle_units[unit].target_idx == target)  /* keeps to its target */
        score += 10;

    /* City Walls: in melee, an attacker that cannot fly or pass them shuns targets on a standing
       wall, save one in the gate (8, 12) which it favors, and those at (6-7, 11-12) */
    if ((ai_wall_flags & AI_WALLS_CITY_WALLS) && ranged == 0 &&
        battle_units[unit].owner == combat_attacker &&
        (battle_units[unit].movement_flags & ABILITY_FLYING) == 0
        && (battle_units[unit].abilities & ABILITY_NON_CORPOREAL) == 0 &&
        (battle_units[unit].movement_flags & ABILITY_TELEPORTING) == 0 &&
        (battle_units[unit].movement_flags & ABILITY_MERGING) == 0) {
        if (Square_Has_Standing_City_Wall(battle_units[target].x, battle_units[target].y) > 0) {
            if (battle_units[target].x != CITY_GATE_X || battle_units[target].y != CITY_GATE_Y)
                score = -20;
            else
                score += 5;
        }
        if ((battle_units[target].x == CITY_MIN_X + 1 || battle_units[target].x == CITY_MAX_X - 1) &&
            (battle_units[target].y == CITY_MIN_Y + 1 || battle_units[target].y == CITY_MAX_Y - 1))
            score = -20;
    }

    /* Wall of Fire: in melee, an attacker shuns a target inside it when a roll of the wall's fire
       on itself does more than 1 damage */
    if ((ai_wall_flags & AI_WALLS_WALL_OF_FIRE) && ranged == 0 &&
        battle_units[unit].owner == combat_attacker &&
        (battle_units[unit].movement_flags & ABILITY_FLYING) == 0
        && (battle_units[unit].movement_flags & ABILITY_TELEPORTING) == 0 &&
        (battle_units[unit].movement_flags & ABILITY_MERGING) == 0
        && Battle_Unit_Within_City_Walls(target) == 1 && Battle_Unit_Within_City_Walls(unit) == 0) {
        Roll_Spell_Damage(SPELL_FIREBALL, unit, wall_damage, 0);
        if (wall_damage[0] > 1)
            score = -20;
    }

    if (ranged == 1 && (battle_units[target].combat_spells & COMBAT_SPELL_BLACK_SLEEP))
        score += 20;

    /* a target it can reach this turn, the more so asleep */
    if (ranged == 0 && Battle_Unit_Distance(unit, target) * 2 <= battle_units[unit].moves) {
        if (battle_units[target].combat_spells & COMBAT_SPELL_BLACK_SLEEP)
            score += 20;
        score += 25;
    }

    return score;
}

/* 1 when battle unit unit has a missile or magical ranged attack (type 1 to 99; Thrown, breath
   and gaze are 100 and up), else 0. */
int far Battle_Unit_Has_Ranged_Attack(int unit)
{
    int result;

    result = 0;
    if (battle_units[unit].ranged_attack_type > 0 && battle_units[unit].ranged_attack_type < RANGED_THROWN)
        result = 1;
    return result;
}

/*
 * The figures of battle unit target that battle unit unit's Fear stops from attacking in melee:
 * when unit causes fear (Cause Fear Spell or Cloak of Fear) and target lacks Death Immunity, each
 * of target's figures that fails a Resist roll against Death.
 */
int far Count_Feared_Figures(int unit, int target)
{
    int feared, i;

    feared = 0;
    if (((battle_units[unit].spell_abilities & ABILITY_CAUSE_FEAR_SPELL) ||
         (battle_units[unit].combat_enchantments & ENCHANTMENT_CLOAK_OF_FEAR) ||
         (battle_units[unit].item_enchantments & ENCHANTMENT_CLOAK_OF_FEAR) ||
         (unit_list[battle_units[unit].unit_idx].enchantments & ENCHANTMENT_CLOAK_OF_FEAR)) &&
        !(battle_units[target].immunities & ABILITY_DEATH_IMMUNITY)) {
        for (i = 0; i < battle_units[target].figures; i++) {
            if (Roll_Resist(battle_units[target], 0, REALM_DEATH) > 0)
                feared++;
        }
    }
    return feared;
}
