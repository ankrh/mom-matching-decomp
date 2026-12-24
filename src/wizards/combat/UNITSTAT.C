/*
 * Battle unit stats: loading a battle unit from a unit and calculating its stats from its unit
 * type, level, hero abilities and items, weapons, unit enchantments and the combat's effects.
 */
#include "GLOBALS.H"

/* Adds the items of unit_idx's hero (from its wizard's hero slots) to the battle unit: their
   stat bonuses, attack powers and enchantments; returns those enchantments, 0 if not a hero. */
long far Apply_Hero_Items(int unit_idx, struct Battle_Unit far *unit)
{
    long enchantments;
    int owner;
    int hero;
    register int item;
    register int slot;

    unit->item_enchantments = 0;
    unit->melee_attack_flags = 0;
    unit->ranged_attack_flags = 0;
    owner = unit_list[unit_idx].owner;
    hero = unit_list[unit_idx].hero_idx;
    if (hero == -1) return 0;
    enchantments = 0;
    for (slot = 0; slot < 3; slot++) {
        if (wizard_records[owner].heroes[hero].items[slot] == -1) continue;
        item = wizard_records[owner].heroes[hero].items[slot];
        Apply_Item_Enchantments(item, unit);
        /* a shield gives Large Shield */
        if (item_list[item].type == ITEM_SHIELD) unit->abilities = unit->abilities | ABILITY_LARGE_SHIELD;
        if (unit->caster > 0) unit->caster += item_list[item].spell_skill;
        unit->defense += item_list[item].defense;
        unit->defense_bonus += item_list[item].defense;
        unit->moves += item_list[item].movement;
        unit->resistance += item_list[item].resistance;
        unit->resistance_bonus += item_list[item].resistance;
        /* sword, mace, axe or misc: to melee; Flaming +3, Giant Strength +1 */
        if (item_list[item].type <= ITEM_AXE || item_list[item].type == ITEM_MISC) {
            unit->melee += item_list[item].attack;
            unit->melee_bonus += item_list[item].attack;
            unit->melee_to_hit += item_list[item].to_hit;
            if (((long)item_list[item].powers & POWER_FLAMING) > 0) {
                unit->melee = unit->melee + 3;
                unit->melee_bonus = unit->melee_bonus + 3;
            }
            if (((long)item_list[item].powers & POWER_GIANT_STRENGTH) > 0) {
                unit->melee = unit->melee + 1;
                unit->melee_bonus = unit->melee_bonus + 1;
            }
            Apply_Item_Attack_Powers(&unit->melee_attack_flags, item);
        }
        /* to range: a bow for missiles, a staff or wand for magic, an axe when thrown, or misc */
        if ((item_list[item].type == ITEM_BOW && unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES) ||
            (item_list[item].type == ITEM_STAFF && unit->ranged_attack_type / 10 == RANGED_KIND_MAGIC) ||
            (item_list[item].type == ITEM_WAND && unit->ranged_attack_type / 10 == RANGED_KIND_MAGIC) ||
            (item_list[item].type == ITEM_AXE && unit->ranged_attack_type == RANGED_THROWN) ||
            item_list[item].type == ITEM_MISC) {
            unit->range += item_list[item].attack;
            unit->range_bonus += item_list[item].attack;
            unit->ranged_to_hit += item_list[item].to_hit;
            if (((long)item_list[item].powers & POWER_FLAMING) > 0) {
                unit->range = unit->range + 3;
                unit->range_bonus = unit->range_bonus + 3;
            }
            if (((long)item_list[item].powers & POWER_GIANT_STRENGTH) > 0
                && item_list[item].type == ITEM_AXE && unit->ranged_attack_type == RANGED_THROWN) {
                unit->range = unit->range + 1;
                unit->range_bonus = unit->range_bonus + 1;
            }
            Apply_Item_Attack_Powers(&unit->ranged_attack_flags, item);
        }
    }
    enchantments = enchantments | unit->item_enchantments;
    return enchantments;
}
/* Adds the unit enchantments that the item's powers give (Holy Avenger as Bless) to the
   battle unit's item_enchantments. */
void far Apply_Item_Enchantments(int item, struct Battle_Unit far *unit)
{
    long enchantments;

    enchantments = 0;
    if (((long)item_list[item].powers & POWER_CLOAK_OF_FEAR) > 0)
        enchantments = enchantments | ENCHANTMENT_CLOAK_OF_FEAR;
    if (((long)item_list[item].powers & POWER_WRAITH_FORM) > 0) enchantments = enchantments | ENCHANTMENT_WRAITH_FORM;
    if (((long)item_list[item].powers & POWER_REGENERATION) > 0) enchantments = enchantments | ENCHANTMENT_REGENERATION;
    if (((long)item_list[item].powers & POWER_PATH_FINDING) > 0) enchantments = enchantments | ENCHANTMENT_PATH_FINDING;
    if (((long)item_list[item].powers & POWER_WATER_WALKING) > 0)
        enchantments = enchantments | ENCHANTMENT_WATER_WALKING;
    if (((long)item_list[item].powers & POWER_RESIST_ELEMENTS) > 0)
        enchantments = enchantments | ENCHANTMENT_RESIST_ELEMENTS;
    if (((long)item_list[item].powers & POWER_ELEMENTAL_ARMOR) > 0)
        enchantments = enchantments | ENCHANTMENT_ELEMENTAL_ARMOR;
    if (((long)item_list[item].powers & POWER_ENDURANCE) > 0) enchantments = enchantments | ENCHANTMENT_ENDURANCE;
    if (((long)item_list[item].powers & POWER_INVISIBILITY) > 0) enchantments = enchantments | ENCHANTMENT_INVISIBILITY;
    if (((long)item_list[item].powers & POWER_FLIGHT) > 0) enchantments = enchantments | ENCHANTMENT_FLIGHT;
    if (((long)item_list[item].powers & POWER_RESIST_MAGIC) > 0) enchantments = enchantments | ENCHANTMENT_RESIST_MAGIC;
    if (((long)item_list[item].powers & POWER_GUARDIAN_WIND) > 0)
        enchantments = enchantments | ENCHANTMENT_GUARDIAN_WIND;
    if (((long)item_list[item].powers & POWER_MAGIC_IMMUNITY) > 0)
        enchantments = enchantments | ENCHANTMENT_MAGIC_IMMUNITY;
    if (((long)item_list[item].powers & POWER_TRUE_SIGHT) > 0) enchantments = enchantments | ENCHANTMENT_TRUE_SIGHT;
    if (((long)item_list[item].powers & POWER_BLESS) > 0) enchantments = enchantments | ENCHANTMENT_BLESS;
    if (((long)item_list[item].powers & POWER_LIONHEART) > 0) enchantments = enchantments | ENCHANTMENT_LIONHEART;
    if (((long)item_list[item].powers & POWER_PLANAR_TRAVEL) > 0)
        enchantments = enchantments | ENCHANTMENT_PLANAR_TRAVEL;
    if (((long)item_list[item].powers & POWER_RIGHTEOUSNESS) > 0)
        enchantments = enchantments | ENCHANTMENT_RIGHTEOUSNESS;
    if (((long)item_list[item].powers & POWER_INVULNERABILITY) > 0)
        enchantments = enchantments | ENCHANTMENT_INVULNERABILITY;
    if (((long)item_list[item].powers & POWER_HOLY_AVENGER) > 0) enchantments = enchantments | ENCHANTMENT_BLESS;
    unit->item_enchantments = unit->item_enchantments | enchantments;
}

/* Adds the attack flags that the item's powers give (Vampiric, Lightning, Destruction, Chaos,
   Death, Power Drain, Holy Avenger, Phantasmal, Stoning) to *attack_flags. */
void far Apply_Item_Attack_Powers(int far *attack_flags, int item)
{
    int flags;

    flags = *attack_flags;
    if (((long)item_list[item].powers & POWER_VAMPIRIC) > 0) flags = flags | ABILITY_LIFE_STEAL;
    if (((long)item_list[item].powers & POWER_LIGHTNING) > 0) flags = flags | ABILITY_ARMOR_PIERCING;
    if (((long)item_list[item].powers & POWER_DESTRUCTION) > 0) flags = flags | ABILITY_DESTRUCTION;
    if (((long)item_list[item].powers & POWER_CHAOS) > 0) flags = flags | ABILITY_AUTOMATIC_DAMAGE;
    if (((long)item_list[item].powers & POWER_DEATH) > 0) flags = flags | ABILITY_DEATH_TOUCH;
    if (((long)item_list[item].powers & POWER_POWER_DRAIN) > 0) flags = flags | ABILITY_POWER_DRAIN;
    if (((long)item_list[item].powers & POWER_HOLY_AVENGER) > 0) flags = flags | ABILITY_DISPEL_EVIL;
    if (((long)item_list[item].powers & POWER_PHANTASMAL) > 0) flags = flags | ABILITY_ILLUSION;
    if (((long)item_list[item].powers & POWER_STONING) > 0) flags = flags | ABILITY_STONING_TOUCH;
    *attack_flags = flags;
}

/* Returns the hit points per figure of unit_list[unit_idx]: its unit type's, raised by Heroism,
   Black Channels, Lionheart, its level, Constitution and its wizard's Charm of Life (+1/4, at least 1). */
int far Unit_Hit_Points(int unit_idx)
{
    int charm_of_life;
    int level;
    int hit_points;

    level = unit_list[unit_idx].level;
    if ((unit_list[unit_idx].enchantments & ENCHANTMENT_HEROISM) && level < 3) level = 3;
    hit_points = unit_types[unit_list[unit_idx].unit_type].hit_points;
    if (unit_list[unit_idx].enchantments & ENCHANTMENT_BLACK_CHANNELS) hit_points++;
    /* BUG: outside combat a hero whose item has Lion Heart lacks its +3 Hits: the unit view,
       its health bar and its healing count 3 fewer, though in combat it has them. Only
       unit_list[unit_idx].enchantments is tested, not the items' POWER_LIONHEART, which
       Battle_Unit_Hit_Points counts through item_enchantments. Fixed in CP 1.60 (W680FIX). */
    if (unit_list[unit_idx].enchantments & ENCHANTMENT_LIONHEART) hit_points += 3;
    if (unit_list[unit_idx].hero_idx > -1) {
        if (level > 0) hit_points++;
        if (hero_stats[unit_list[unit_idx].owner]
            [unit_list[unit_idx].unit_type].abilities & HERO_CONSTITUTION)
            hit_points += level + 1;
        if (hero_stats[unit_list[unit_idx].owner]
            [unit_list[unit_idx].unit_type].abilities & HERO_SUPER_CONSTITUTION)
            hit_points += (level + 1) * 3 / 2;
        if (level > 1) hit_points++;
        if (level > 3) hit_points++;
    }
    if (level > 2) hit_points++;
    if (level > 4) hit_points++;
    if (level > 5) hit_points++;
    if (level > 6) hit_points++;
    if (level > 7) hit_points++;
    if (wizard_records[unit_list[unit_idx].owner].enchantments[GLOBAL_CHARM_OF_LIFE] > 0) {
        charm_of_life = hit_points / 4;
        if (charm_of_life < 1) charm_of_life = 1;
        hit_points += charm_of_life;
    }
    return hit_points;
}

/* As Unit_Hit_Points for a battle unit, also counting its combat and item enchantments, Crusade
   (+1 level for a normal unit) and its extra hit points; adds those and the enchantments' to hit_points_bonus. */
int far Battle_Unit_Hit_Points(struct Battle_Unit far *unit)
{
    int unit_idx;
    long enchantments;
    int level;
    int charm_of_life;
    int hit_points;

    unit_idx = unit->unit_idx;
    level = unit_list[unit_idx].level;
    enchantments = unit_list[unit_idx].enchantments | unit->combat_enchantments | unit->item_enchantments;
    if ((enchantments & ENCHANTMENT_HEROISM) && level < 3) level = 3;
    /* BUG: in combat a normal unit of a wizard with Crusade has the hit points of a level above
       the one Crusade gives it. unit_list[unit_idx].level is Calc_Unit_Level's, which already
       adds Crusade's level; this adds it again. Fixed in CP 1.60 (W432FIX). */
    if (wizard_records[unit->owner].enchantments[GLOBAL_CRUSADE] > 0
        && !(unit_types[unit_list[unit_idx].unit_type].abilities & ABILITY_FANTASTIC))
        level++;
    hit_points = unit_types[unit_list[unit_idx].unit_type].hit_points;
    if (enchantments & ENCHANTMENT_BLACK_CHANNELS) {
        hit_points++;
        unit->hit_points_bonus = unit->hit_points_bonus + 1;
    }
    if (enchantments & ENCHANTMENT_LIONHEART) {
        hit_points += 3;
        unit->hit_points_bonus += 3;
    }
    if (unit_list[unit_idx].hero_idx > -1) {
        if (level > 0) hit_points++;
        if (hero_stats[unit_list[unit_idx].owner]
            [unit_list[unit_idx].unit_type].abilities & HERO_CONSTITUTION)
            hit_points += level + 1;
        if (hero_stats[unit_list[unit_idx].owner]
            [unit_list[unit_idx].unit_type].abilities & HERO_SUPER_CONSTITUTION)
            hit_points += (level + 1) * 3 / 2;
        if (level > 1) hit_points++;
        if (level > 3) hit_points++;
    }
    if (level > 2) hit_points++;
    if (level > 4) hit_points++;
    if (level > 5) hit_points++;
    if (level > 6) hit_points++;
    if (level > 7) hit_points++;
    if (wizard_records[unit_list[unit_idx].owner].enchantments[GLOBAL_CHARM_OF_LIFE] > 0) {
        charm_of_life = hit_points / 4;
        if (charm_of_life < 1) charm_of_life = 1;
        hit_points += charm_of_life;
    }
    hit_points += unit->extra_hit_points;
    unit->hit_points_bonus += unit->extra_hit_points;
    return hit_points;
}

/* Loads the battle unit for unit_list[unit_idx]: its unit type's stats, cleared combat state,
   its stats (Calculate_Battle_Unit_Stats), the figures its damage leaves, and the charges of its hero's first item. */
void far Load_Battle_Unit(int unit_idx, struct Battle_Unit far *unit)
{
    int item_charges;
    int i;

    Far_Copy(unit, &unit_types[unit_list[unit_idx].unit_type].melee, 0x24);
    unit->combat_spells = 0;
    unit->melee_to_hit = 0;
    unit->ranged_to_hit = 0;
    unit->to_hit = 0;
    unit->to_block = 0;
    unit->weapon_quality = 0;
    unit->melee_attack_flags = 0;
    unit->ranged_attack_flags = 0;
    unit->item_enchantments = 0;
    unit->extra_hit_points = 0;
    unit->unit_idx = unit_idx;
    unit->web_hit_points = 0;
    unit->melee_bonus = 0;
    unit->range_bonus = 0;
    unit->defense_bonus = 0;
    unit->resistance_bonus = 0;
    unit->hit_points_bonus = 0;
    unit->melee_penalty = 0;
    unit->range_penalty = 0;
    unit->defense_penalty = 0;
    unit->resistance_penalty = 0;
    unit->figure_pictures_idx = -1;
    unit->status = BATTLE_ACTIVE;
    unit->owner = unit_list[unit_idx].owner;
    for (i = 0; i < 3; i++) unit->damage[i] = 0;
    unit->combat_enchantments = 0;
    unit->times_attacked = 0;
    unit->caster = 0;
    unit->charges = 0;
    unit->target_idx = -1;
    unit->poison_strength = 0;
    unit->upkeep = Unit_Gold_Upkeep(unit_idx);
    /* Poison takes the ability strength; a Doom Gaze (ranged_attack_type 104) unit keeps it for its gaze */
    if (unit->attack_flags & ABILITY_POISON) {
        unit->poison_strength = unit->ability_strength;
        if (unit->ranged_attack_type != RANGED_DOOM_GAZE) unit->ability_strength = 0;
    }
    Calculate_Battle_Unit_Stats(unit);
    unit->mana = unit->caster;
    unit->damage[0] = unit_list[unit_idx].damage;
    unit->front_figure_damage = unit_list[unit_idx].damage % unit->hit_points;
    /* BUG: a wounded unit that loses hit points, as when its Lionheart ends, can enter combat with
       no figures, yet not be dead, and never heals but by a Healer. Its damage may then be as great
       as all its hit points, which leaves figures 0 or less; Heal_Unit skips such a unit. Fixed in
       CP 1.60 (W138FIX, W216FIX). */
    unit->figures = unit->max_figures - unit_list[unit_idx].damage / unit->hit_points;
    unit->figures_hit = 0;
    unit->confusion = 0;
    unit->hit_severity = 0;
    /* cleared twice in the original; kept for the bytes */
    unit->unused_5A = 0;
    unit->unused_5A = 0;
    unit->melee_animation = 0;
    unit->enchantment_outline = 0;
    unit->move_step = 0;
    unit->moving = 0;
    unit->action = ACTION_NONE;
    unit->always_animated = 0;
    unit->picture_effect = 0;
    unit->animated_moving = 0;
    if (unit_list[unit_idx].hero_idx > -1) {
        if (wizard_records[unit_list[unit_idx].owner].heroes[unit_list[unit_idx].hero_idx].items[0] > -1) {
            item_charges = item_list[wizard_records[unit_list[unit_idx].owner]
                .heroes[unit_list[unit_idx].hero_idx].items[0]].charges;
        } else {
            item_charges = 0;
        }
        if (item_charges > 0) unit->charges = item_charges;
    }
}
/* Calculates the battle unit's stats afresh from its unit type: Caster, level, Lucky, hero abilities
   and items, weapon quality, Chaos Surge, Holy Arms, unit enchantments, movement and hit points.
   Changed in CP 1.60 (W142FEAT): a unit with a bonus to hit for both melee and ranged attacks has
   the smaller of the two moved into its To Hit. */
void far Calculate_Battle_Unit_Stats(struct Battle_Unit far *unit)
{
    int chaos_surge;
    long enchantments;
    unsigned char mutations;
    int weapon;
    int unit_idx;
    int player;

    unit_idx = unit->unit_idx;
    mutations = unit_list[unit_idx].mutations;
    unit->to_hit = unit_types[unit_list[unit->unit_idx].unit_type].to_hit;
    unit->melee_to_hit = 0;
    unit->ranged_to_hit = 0;
    unit->to_block = 0;
    unit->melee_bonus = 0;
    unit->range_bonus = 0;
    unit->defense_bonus = 0;
    unit->resistance_bonus = 0;
    unit->hit_points_bonus = 0;
    unit->melee_penalty = 0;
    unit->range_penalty = 0;
    unit->defense_penalty = 0;
    unit->resistance_penalty = 0;
    unit->resistance = unit_types[unit_list[unit_idx].unit_type].resistance;
    unit->defense = unit_types[unit_list[unit_idx].unit_type].defense;
    unit->melee = unit_types[unit_list[unit_idx].unit_type].melee;
    unit->range = unit_types[unit_list[unit_idx].unit_type].range;
    if (unit->immunities & ABILITY_CASTER_40) unit->caster = 40;
    if (unit->immunities & ABILITY_CASTER_20) unit->caster = 20;
    Apply_Level_Bonuses(unit_idx, unit);
    if (unit->immunities & ABILITY_LUCKY) {
        unit->to_hit = unit->to_hit + 1;
        unit->to_block = unit->to_block + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
    }
    if (unit_list[unit_idx].hero_idx > -1) {
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
        Apply_Hero_Abilities(unit_idx, unit);
        Apply_Hero_Items(unit_idx, unit);
    }
    enchantments = unit_list[unit_idx].enchantments | unit->item_enchantments;
    /* 1 magic, 2 mithril, 3 adamantium weapons */
    weapon = (char)unit_list[unit_idx].mutations & 3;
    if (weapon > 0) {
        if (unit->melee > 0) {
            unit->melee = weapon + unit->melee - 1;
            unit->melee_bonus = weapon + unit->melee_bonus - 1;
            unit->melee_to_hit = unit->melee_to_hit + 1;
        }
        if (unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES
            || unit->ranged_attack_type / 10 == RANGED_KIND_ROCKS || unit->ranged_attack_type == RANGED_THROWN) {
            unit->range = weapon + unit->range - 1;
            unit->range_bonus = weapon + unit->range_bonus - 1;
            unit->ranged_to_hit = unit->ranged_to_hit + 1;
        }
        unit->defense = weapon + unit->defense - 1;
        unit->defense_bonus = weapon + unit->defense_bonus - 1;
        unit->weapon_quality = weapon + 1;
    }
    /* Chaos Surge: +2 to every Chaos creature.
       BUG: a computer wizard's Chaos Surge raises no Chaos creature; only the human player's
       counts. The loop tests wizard_records[0].enchantments[GLOBAL_CHAOS_SURGE] each time, not
       wizard_records[player]. Fixed in CP 1.60 (W141FIX). */
    chaos_surge = 0;
    for (player = 0; player < num_players; player++) {
        if (wizard_records[0].enchantments[GLOBAL_CHAOS_SURGE] > 0) chaos_surge = 1;
    }
    if (chaos_surge == 1 && unit->race == RACE_CHAOS) {
        if (unit->range > 0) {
            unit->range = unit->range + 2;
            unit->range_bonus = unit->range_bonus + 2;
        }
        if (unit->melee > 0) {
            unit->melee = unit->melee + 2;
            unit->melee_bonus = unit->melee_bonus + 2;
        }
    }
    /* Holy Weapon, its own or from Holy Arms for a living normal unit.
       BUG: a Holy Weapon cast in combat gives neither +1 To Hit nor magic weapons. Casting it
       sets it in combat_enchantments, which this test leaves out, and Apply_Combat_Effects
       passes it to Apply_Unit_Enchantments, which has no Holy Weapon case. */
    if ((wizard_records[unit_list[unit_idx].owner].enchantments[GLOBAL_HOLY_ARMS] > 0
        && !(unit->abilities & ABILITY_FANTASTIC) && (mutations & MUTATION_UNDEAD) == 0)
        || (enchantments & ENCHANTMENT_HOLY_WEAPON)) {
        unit->combat_enchantments = unit->combat_enchantments | ENCHANTMENT_HOLY_WEAPON;
        unit->melee_to_hit = unit->melee_to_hit + 1;
        if (unit->ranged_attack_type == RANGED_THROWN || unit->ranged_attack_type / 10 == RANGED_KIND_ROCKS
            || unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES) unit->ranged_to_hit = unit->ranged_to_hit + 1;
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
    }
    /* a fantastic creature's attacks are magical */
    if (((unit->abilities & ABILITY_FANTASTIC) || unit->race > RACE_TROLL) && unit->weapon_quality == 0)
        unit->weapon_quality = 1;
    /* Non Corporeal walks on water */
    if (unit->abilities & ABILITY_NON_CORPOREAL) unit->movement_flags = unit->movement_flags | ABILITY_SWIMMING;
    Apply_Unit_Enchantments(unit, enchantments, mutations);
    unit->moves = Calculate_Unit_Movement(unit_idx);
    /* Flight: at least 3 moves (6 half moves).
       BUG: in combat a flying ship that other wizards' Wind Mastery halves has 1.5 moves, not
       Flight's 3. moves is in half moves, so moves < 3 holds only under 1.5 moves, which
       Calculate_Unit_Movement's own Flight floor of 6, even halved, never gives. */
    enchantments = unit_list[unit_idx].enchantments | unit->item_enchantments;
    if (unit->moves < 3 && (enchantments & ENCHANTMENT_FLIGHT)) unit->moves = 6;
    unit->hit_points = Unit_Hit_Points(unit_idx);
}

/* Applies unit enchantments (Water Walking, True Sight, Black Channels, Stone and Iron Skin, Flame
   Blade, Berserk, ...) and mutations (undead, the Chaos Channels gifts) to the battle unit's stats.
   Changed in CP 1.60 (W144FIX): a Death creature, undead ones among them, is immune to cold,
   illusions and poison as well as death. */
void far Apply_Unit_Enchantments(struct Battle_Unit far *unit, long enchantments, char mutations)
{
    if (enchantments & ENCHANTMENT_WATER_WALKING) unit->movement_flags = unit->movement_flags | ABILITY_SWIMMING;
    if (enchantments & ENCHANTMENT_TRUE_SIGHT) unit->immunities = unit->immunities | ABILITY_ILLUSIONS_IMMUNITY;
    if (enchantments & ENCHANTMENT_INVULNERABILITY) unit->immunities = unit->immunities | ABILITY_WEAPON_IMMUNITY;
    if (enchantments & ENCHANTMENT_FLIGHT) unit->movement_flags = unit->movement_flags | ABILITY_FLYING;
    if (enchantments & ENCHANTMENT_WRAITH_FORM) {
        unit->abilities = unit->abilities | ABILITY_NON_CORPOREAL;
        unit->immunities = unit->immunities | ABILITY_WEAPON_IMMUNITY;
        unit->movement_flags = unit->movement_flags | ABILITY_SWIMMING;
    }
    /* undead: a Death creature */
    if (mutations & MUTATION_UNDEAD) {
        unit->race = RACE_DEATH;
        unit->abilities = unit->abilities | ABILITY_FANTASTIC;
    }
    if (enchantments & ENCHANTMENT_BLACK_CHANNELS) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 2;
            unit->melee_bonus = unit->melee_bonus + 2;
        }
        if (unit->ranged_attack_type != RANGED_NONE) {
            unit->range = unit->range + 1;
            unit->range_bonus = unit->range_bonus + 1;
        }
        unit->defense = unit->defense + 1;
        unit->defense_bonus = unit->defense_bonus + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
        unit->race = RACE_DEATH;
        unit->abilities = unit->abilities | ABILITY_FANTASTIC;
        unit->immunities = unit->immunities | (ABILITY_POISON_IMMUNITY | ABILITY_COLD_IMMUNITY
            | ABILITY_ILLUSIONS_IMMUNITY);
    }
    if (enchantments & ENCHANTMENT_IRON_SKIN) {
        unit->defense = unit->defense + 5;
        unit->defense_bonus = unit->defense_bonus + 5;
    } else if (enchantments & ENCHANTMENT_STONE_SKIN) {
        unit->defense = unit->defense + 1;
        unit->defense_bonus = unit->defense_bonus + 1;
    }
    if (enchantments & ENCHANTMENT_GUARDIAN_WIND) unit->immunities = unit->immunities | ABILITY_MISSILES_IMMUNITY;
    if (enchantments & ENCHANTMENT_MAGIC_IMMUNITY) unit->immunities = unit->immunities | ABILITY_MAGIC_IMMUNITY;
    if (enchantments & ENCHANTMENT_FLAME_BLADE) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 2;
            unit->melee_bonus = unit->melee_bonus + 2;
        }
        if (unit->ranged_attack_type == RANGED_THROWN || unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES) {
            unit->range = unit->range + 2;
            unit->range_bonus = unit->range_bonus + 2;
        }
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
    }
    if (enchantments & ENCHANTMENT_GIANT_STRENGTH) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 1;
            unit->melee_bonus = unit->melee_bonus + 1;
        }
        if (unit->ranged_attack_type == RANGED_THROWN) {
            unit->range = unit->range + 1;
            unit->range_bonus = unit->range_bonus + 1;
        }
    }
    if (enchantments & ENCHANTMENT_IMMOLATION) unit->spell_abilities = unit->spell_abilities | ABILITY_IMMOLATION;
    if (enchantments & ENCHANTMENT_ELDRITCH_WEAPON) {
        unit->melee_attack_flags = unit->melee_attack_flags | ABILITY_ELDRITCH_WEAPON;
        if (unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES
            || unit->ranged_attack_type
            == RANGED_THROWN) unit->ranged_attack_flags = unit->ranged_attack_flags
            | ABILITY_ELDRITCH_WEAPON;
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
    }
    /* Chaos Channels: Demon Skin, Demon Wings or Fire Breath, each making a Chaos creature */
    if (mutations & MUTATION_DEMON_SKIN) {
        unit->defense = unit->defense + 3;
        unit->defense_bonus = unit->defense_bonus + 3;
        unit->race = RACE_CHAOS;
    }
    if (mutations & MUTATION_DEMON_WINGS) {
        unit->movement_flags = unit->movement_flags | ABILITY_FLYING;
        unit->race = RACE_CHAOS;
    }
    if (mutations & MUTATION_FIRE_BREATH) {
        unit->range = 2;
        unit->ranged_attack_type = RANGED_FIRE_BREATH;
        unit->race = RACE_CHAOS;
    }
    if (enchantments & ENCHANTMENT_LIONHEART) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 3;
            unit->melee_bonus = unit->melee_bonus + 3;
        }
        if (unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES
            || unit->ranged_attack_type / 10 == RANGED_KIND_ROCKS || unit->ranged_attack_type == RANGED_THROWN) {
            unit->range = unit->range + 3;
            unit->range_bonus = unit->range_bonus + 3;
        }
        unit->resistance = unit->resistance + 3;
        unit->resistance_bonus = unit->resistance_bonus + 3;
    }
    if (enchantments & ENCHANTMENT_HOLY_ARMOR) {
        unit->defense = unit->defense + 2;
        unit->defense_bonus = unit->defense_bonus + 2;
    }
    if (unit->race == RACE_DEATH) unit->immunities = unit->immunities | ABILITY_DEATH_IMMUNITY;
    /* Berserk: double melee, no defense */
    if (enchantments & ENCHANTMENT_BERSERK) {
        if (unit->melee > 0) {
            unit->melee_bonus += unit->melee;
            unit->melee = unit->melee * 2;
        }
        unit->defense_penalty = unit->defense;
        unit->defense = -20;
    }
}
/* Raises the battle unit's stats by the experience level of unit_list[unit_idx] (at least Elite
   under Heroism), on the heroes' table or the normal units'. */
void far Apply_Level_Bonuses(int unit_idx, struct Battle_Unit far *unit)
{
    int level;

    level = unit_list[unit_idx].level;
    if (((unit_list[unit_idx].enchantments & ENCHANTMENT_HEROISM)
        || (unit->combat_enchantments & ENCHANTMENT_HEROISM)) && level < 3)
        level = 3;
    if (unit_list[unit_idx].hero_idx > -1) {
        if (level > 0) {
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
            unit->defense++;
        }
        if (level > 1) {
            unit->to_hit++;
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
        }
        if (level > 2) {
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
            unit->defense++;
        }
        if (level > 3) {
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
        }
        if (level > 4) {
            unit->to_hit++;
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
            unit->defense++;
        }
        if (level > 5) {
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
        }
        if (level > 6) {
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
            unit->defense++;
        }
        if (level > 7) {
            unit->to_hit++;
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
        }
    } else {
        if (level > 0) {
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
        }
        if (level > 1) {
            unit->resistance++;
            unit->defense++;
        }
        if (level > 2) {
            unit->to_hit++;
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
        }
        if (level > 3) {
            unit->to_hit++;
            unit->resistance++;
            unit->defense++;
        }
        if (level > 4) {
            unit->to_hit++;
            unit->resistance++;
            if (unit->range > 0) unit->range++;
            if (unit->melee > 0) unit->melee++;
        }
    }
}


/* Applies the hero abilities of unit_list[unit_idx] to the battle unit: Noble (or a Famous
   wizard) clears its upkeep; Agility, Blademaster, Might, Arcane Power and Caster by level; Lucky. */
void far Apply_Hero_Abilities(int unit_idx, struct Battle_Unit far *unit)
{
    int owner;
    int unit_type;

    owner = unit_list[unit_idx].owner;
    unit_type = unit_list[unit_idx].unit_type;
    if ((hero_stats[owner][unit_type].abilities & HERO_NOBLE) || wizard_records[owner].famous > 0) unit->upkeep = 0;
    if (hero_stats[owner][unit_type].abilities & HERO_AGILITY) unit->defense += unit_list[unit_idx].level + 1;
    if (hero_stats[owner][unit_type].abilities & HERO_SUPER_AGILITY)
        unit->defense += (unit_list[unit_idx].level + 1) * 3 / 2;
    if (hero_stats[owner][unit_type].abilities & HERO_BLADEMASTER) unit->to_hit += (unit_list[unit_idx].level + 1) / 2;
    if (hero_stats[owner][unit_type].abilities & HERO_SUPER_BLADEMASTER)
        unit->to_hit += (unit_list[unit_idx].level + 1) * 3 / 4;
    if (hero_stats[owner][unit_type].abilities & HERO_MIGHT) unit->melee += unit_list[unit_idx].level + 1;
    if (hero_stats[owner][unit_type].abilities & HERO_SUPER_MIGHT)
        unit->melee += (unit_list[unit_idx].level + 1) * 3 / 2;
    if ((hero_stats[owner][unit_type].abilities & HERO_ARCANE_POWER)
        && unit->ranged_attack_type / 10 == RANGED_KIND_MAGIC) unit->range += unit_list[unit_idx].level + 1;
    if ((hero_stats[owner][unit_type].abilities & HERO_SUPER_ARCANE_POWER)
        && unit->ranged_attack_type / 10 == RANGED_KIND_MAGIC) unit->range += (unit_list[unit_idx].level + 1) * 3 / 2;
    if (hero_stats[owner][unit_type].caster > 0) {
        unit->caster = (hero_stats[owner][unit_type].caster + 1) * (unit_list[unit_idx].level + 1) * 5 / 2;
    } else {
        unit->caster = 0;
    }
    if (hero_stats[owner][unit_type].abilities & HERO_LUCKY) {
        unit->to_hit = unit->to_hit + 1;
        unit->to_block = unit->to_block + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
    }
}

/* Applies what the combat adds to the battle unit's stats: a node's aura, Leadership, Holy Bonus,
   Resistance To All, combat enchantments, curses and the enchantments cast in combat (Apply_Unit_Enchantments).
   Changed in CP 1.60 (W146FIX): a unit under Black Sleep loses flight and its other movement
   types. */
void far Apply_Combat_Effects(struct Battle_Unit far *unit)
{
    int unit_idx;
    long enchantments;
    char mutations;
    int item;
    int slot;
    int node_aura;

    unit_idx = unit->unit_idx;
    /* +2 to a creature of the realm of the node fought at */
    node_aura = 0;
    if (combat_node_aura == NODE_SORCERY && unit->race == RACE_SORCERY) node_aura = 1;
    else if (combat_node_aura == NODE_CHAOS && unit->race == RACE_CHAOS) node_aura = 1;
    else if (combat_node_aura == NODE_NATURE && unit->race == RACE_NATURE) node_aura = 1;
    if (node_aura) {
        unit->melee = unit->melee + 2;
        unit->melee_bonus = unit->melee_bonus + 2;
        if (unit->range > 0) {
            unit->range = unit->range + 2;
            unit->range_bonus = unit->range_bonus + 2;
        }
        unit->resistance = unit->resistance + 2;
        unit->resistance_bonus = unit->resistance_bonus + 2;
        unit->defense = unit->defense + 2;
        unit->defense_bonus = unit->defense_bonus + 2;
    }
    if (unit->melee > 0 && unit->race < RACE_ARCANE) {
        unit->melee = unit->melee + leadership_bonus[unit->owner];
        unit->melee_bonus = unit->melee_bonus + leadership_bonus[unit->owner];
    }
    if (unit->range > 0 && unit->race < RACE_ARCANE && unit->ranged_attack_type / 10 != RANGED_KIND_MAGIC) {
        unit->range = unit->range + leadership_bonus[unit->owner] / 2;
        unit->range_bonus = unit->range_bonus + leadership_bonus[unit->owner] / 2;
    }
    if (unit->melee > 0) {
        unit->melee = unit->melee + holy_bonus[unit->owner];
        unit->melee_bonus = unit->melee_bonus + holy_bonus[unit->owner];
    }
    unit->resistance = unit->resistance + resistance_to_all_bonus[unit->owner];
    unit->resistance_bonus = unit->resistance_bonus + resistance_to_all_bonus[unit->owner];
    unit->defense = unit->defense + holy_bonus[unit->owner];
    unit->defense_bonus = unit->defense_bonus + holy_bonus[unit->owner];
    /* an item with Haste hastes its hero */
    if (unit_list[unit_idx].hero_idx > -1) {
        for (slot = 0; slot < 3; slot++) {
            item = wizard_records[unit_list[unit_idx].owner].heroes[unit_list[unit_idx].hero_idx].items[slot];
            if (item > -1 && (item_list[item].powers & POWER_HASTE))
                unit->combat_spells = unit->combat_spells | COMBAT_SPELL_HASTE;
        }
    }
    mutations = unit_list[unit->unit_idx].mutations;
    /* High Prayer, else Prayer */
    if ((combat_wide_enchantments[COMBAT_WIDE_HIGH_PRAYER] == 1 && unit->owner == combat_attacker)
        || (combat_wide_enchantments[COMBAT_WIDE_HIGH_PRAYER + 1] == 1 && unit->owner == combat_defender)) {
        unit->to_hit = unit->to_hit + 1;
        unit->to_block = unit->to_block + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
        if (unit->melee > 0) {
            unit->melee = unit->melee + 2;
            unit->melee_bonus = unit->melee_bonus + 2;
        }
        unit->resistance = unit->resistance + 2;
        unit->resistance_bonus = unit->resistance_bonus + 2;
        unit->defense = unit->defense + 2;
        unit->defense_bonus = unit->defense_bonus + 2;
    } else if ((combat_wide_enchantments[COMBAT_WIDE_PRAYER] == 1 && unit->owner == combat_attacker)
        || (combat_wide_enchantments[COMBAT_WIDE_PRAYER + 1] == 1 && unit->owner == combat_defender)) {
        unit->to_hit = unit->to_hit + 1;
        unit->to_block = unit->to_block + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
    }
    /* True Light raises Life creatures and lowers Death ones; Darkness the other way round */
    if (unit->race == RACE_LIFE) {
        if (combat_wide_enchantments[COMBAT_WIDE_TRUE_LIGHT] != 0
            || combat_wide_enchantments[COMBAT_WIDE_TRUE_LIGHT + 1] != 0) {
            if (unit->melee > 0) {
                unit->melee = unit->melee + 1;
                unit->melee_bonus = unit->melee_bonus + 1;
            }
            if (unit->range > 0) {
                unit->range = unit->range + 1;
                unit->range_bonus = unit->range_bonus + 1;
            }
            unit->resistance = unit->resistance + 1;
            unit->resistance_bonus = unit->resistance_bonus + 1;
            unit->defense = unit->defense + 1;
            unit->defense_bonus = unit->defense_bonus + 1;
        }
        if (combat_wide_enchantments[COMBAT_WIDE_DARKNESS] != 0
            || combat_wide_enchantments[COMBAT_WIDE_DARKNESS + 1] != 0) {
            unit->melee = unit->melee - 1;
            unit->melee_penalty = unit->melee_penalty + 1;
            unit->range = unit->range - 1;
            unit->range_penalty = unit->range_penalty + 1;
            unit->resistance = unit->resistance - 1;
            unit->resistance_penalty = unit->resistance_penalty + 1;
            unit->defense = unit->defense - 1;
            unit->defense_penalty = unit->defense_penalty + 1;
        }
    }
    if (unit->race == RACE_DEATH) {
        if (combat_wide_enchantments[COMBAT_WIDE_DARKNESS] != 0
            || combat_wide_enchantments[COMBAT_WIDE_DARKNESS + 1] != 0) {
            if (unit->melee > 0) {
                unit->melee = unit->melee + 1;
                unit->melee_bonus = unit->melee_bonus + 1;
            }
            if (unit->range > 0) {
                unit->range = unit->range + 1;
                unit->range_bonus = unit->range_bonus + 1;
            }
            unit->resistance = unit->resistance + 1;
            unit->resistance_bonus = unit->resistance_bonus + 1;
            unit->defense = unit->defense + 1;
            unit->defense_bonus = unit->defense_bonus + 1;
        }
        if (combat_wide_enchantments[COMBAT_WIDE_TRUE_LIGHT] != 0
            || combat_wide_enchantments[COMBAT_WIDE_TRUE_LIGHT + 1] != 0) {
            unit->melee = unit->melee - 1;
            unit->melee_penalty = unit->melee_penalty + 1;
            unit->range = unit->range - 1;
            unit->range_penalty = unit->range_penalty + 1;
            unit->resistance = unit->resistance - 1;
            unit->resistance_penalty = unit->resistance_penalty + 1;
            unit->defense = unit->defense - 1;
            unit->defense_penalty = unit->defense_penalty + 1;
        }
    }
    /* Metal Fires, for a normal unit without Flame Blade */
    enchantments = unit_list[unit->unit_idx].enchantments | unit->combat_enchantments;
    if (((combat_wide_enchantments[COMBAT_WIDE_METAL_FIRES] != 0 && unit->owner == combat_attacker)
        || (combat_wide_enchantments[COMBAT_WIDE_METAL_FIRES + 1] != 0 && unit->owner != combat_attacker))
        && !(unit->abilities & ABILITY_FANTASTIC) && !(enchantments & ENCHANTMENT_FLAME_BLADE)) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 1;
            unit->melee_bonus = unit->melee_bonus + 1;
        }
        if (unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES || unit->ranged_attack_type == RANGED_THROWN) {
            unit->range = unit->range + 1;
            unit->range_bonus = unit->range_bonus + 1;
        }
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
    }
    /* Mass Invisibility */
    if ((combat_wide_enchantments[COMBAT_WIDE_MASS_INVISIBILITY] != 0 && unit->owner == combat_attacker)
        || (combat_wide_enchantments[COMBAT_WIDE_MASS_INVISIBILITY + 1] != 0
        && unit->owner != combat_attacker)) {
        unit->combat_enchantments = unit->combat_enchantments | ENCHANTMENT_INVISIBILITY;
    }
    /* Warp Reality spares Chaos creatures */
    if ((combat_wide_enchantments[COMBAT_WIDE_WARP_REALITY] != 0
        || combat_wide_enchantments[COMBAT_WIDE_WARP_REALITY + 1] != 0) && unit->race != RACE_CHAOS)
        unit->to_hit = unit->to_hit - 2;
    /* Black Prayer, cast by the other side */
    if ((combat_wide_enchantments[COMBAT_WIDE_BLACK_PRAYER] != 0 && unit->owner != combat_attacker)
        || (combat_wide_enchantments[COMBAT_WIDE_BLACK_PRAYER + 1] != 0
        && unit->owner == combat_attacker)) {
        unit->melee = unit->melee - 1;
        unit->range = unit->range - 1;
        unit->resistance = unit->resistance - 2;
        unit->melee_penalty = unit->melee_penalty + 1;
        unit->range_penalty = unit->range_penalty + 1;
        unit->resistance_penalty = unit->resistance_penalty + 2;
        unit->defense = unit->defense - 1;
        unit->defense_penalty = unit->defense_penalty + 1;
    }
    /* Mind Twist.
       LATENT BUG: the unit view would show a Mind Twisted unit's lost point of Resist as a gold
       bonus icon. It is added to resistance_bonus, not resistance_penalty; no spell's effect
       sets COMBAT_SPELL_MIND_TWIST. */
    if (unit->combat_spells & COMBAT_SPELL_MIND_TWIST) {
        unit->to_hit = unit->to_hit - 1;
        unit->resistance = unit->resistance - 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
    }
    if (unit->combat_spells & COMBAT_SPELL_VERTIGO) {
        unit->to_hit = unit->to_hit - 2;
        unit->defense = unit->defense - 1;
        unit->defense_penalty = unit->defense_penalty + 1;
    }
    /* Weakness: -2 melee, and -2 to a missile or thrown attack.
       BUG: Weakness leaves a thrown attack at full strength. The test
       ranged_attack_type / 10 == 100 can never hold; Thrown is ranged_attack_type 100 itself.
       Fixed in CP 1.60 (W638FIX). */
    if (unit->combat_spells & COMBAT_SPELL_WEAKNESS) {
        unit->melee = unit->melee - 2;
        unit->melee_penalty = unit->melee_penalty + 2;
        if (unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES || unit->ranged_attack_type / 10 == 100) {
            unit->range = unit->range - 2;
            unit->range_penalty = unit->range_penalty + 2;
        }
    }
    if (unit->combat_spells & COMBAT_SPELL_MIND_STORM) {
        unit->melee = unit->melee - 5;
        unit->range = unit->range - 5;
        unit->resistance = unit->resistance - 5;
        unit->defense = unit->defense - 5;
        unit->defense_penalty = unit->defense_penalty + 5;
        unit->melee_penalty = unit->melee_penalty + 5;
        unit->range_penalty = unit->range_penalty + 5;
        unit->resistance_penalty = unit->resistance_penalty + 5;
    }
    /* only the enchantments cast in this combat; Calculate_Battle_Unit_Stats applied the unit's own */
    enchantments = unit_list[unit->unit_idx].enchantments;
    /* BUG: in combat Chaos Channels' Demon Skin gives +6 defense, not +3, and its Fire Breath
       is set back to 2, undoing a Chaos node's bonus and Black Prayer's and Mind Storm's
       penalties to it. mutations are passed in full to Apply_Unit_Enchantments, though
       Calculate_Battle_Unit_Stats has already applied them. Fixed in CP 1.60 (IW073). */
    enchantments = (enchantments ^ unit->combat_enchantments) & unit->combat_enchantments;
    Apply_Unit_Enchantments(unit, enchantments, mutations);
    /* Warp Creature: halves melee, halves defense or takes all resistance */
    if (unit->combat_spells & COMBAT_SPELL_WARP_MELEE) {
        unit->melee_penalty = unit->melee_penalty + (unit->melee + 1) / 2;
        unit->melee = unit->melee - (unit->melee + 1) / 2;
    }
    if (unit->combat_spells & COMBAT_SPELL_WARP_DEFENSE) {
        unit->defense_penalty = unit->defense_penalty + (unit->defense + 1) / 2;
        unit->defense = unit->defense - (unit->defense + 1) / 2;
    }
    if (unit->combat_spells & COMBAT_SPELL_WARP_RESISTANCE) {
        unit->resistance_penalty += unit->resistance;
        unit->resistance = 0;
    }
    /* Shatter: melee and ranged attack down to 1.
       BUG: the unit view shows a Shattered unit's Melee and Range without the darkened icons
       of the strength they lost. melee_penalty and range_penalty are set to melee - 1 and
       range - 1 after the attack is set to 1, so to 0. Fixed in CP 1.60 (W639FIX). */
    if (unit->combat_spells & COMBAT_SPELL_SHATTER) {
        if (unit->melee > 1) {
            unit->melee = 1;
            unit->melee_penalty = unit->melee - 1;
        }
        if (unit->range > 1) {
            unit->range = 1;
            unit->range_penalty = unit->range - 1;
        }
    }
    if (unit->melee < 0) unit->melee = 0;
    if (unit->range < 0) unit->range = 0;
    if (unit->defense < 0) unit->defense = 0;
    /* Web grounds a flyer */
    if ((unit->combat_spells & COMBAT_SPELL_WEB) && (unit->movement_flags & ABILITY_FLYING))
        unit->movement_flags = unit->movement_flags ^ ABILITY_FLYING;
    unit->hit_points = Battle_Unit_Hit_Points(unit);
}
/* Returns 1 if unit_list[unit_idx], with its hero items (loaded into battle_unit by Load_Battle_Unit),
   already has the unit enchantment that spell_data[spell] gives, else 0. */
int far Unused_Unit_Enchanted_By_Spell(int unit_idx, int spell)
{
    long enchantments;
    int has_enchantment;

    Load_Battle_Unit(unit_idx, battle_unit);
    enchantments = unit_list[unit_idx].enchantments | battle_unit->item_enchantments;
    if (enchantments & spell_data[spell].effect.l) has_enchantment = 1;
    else has_enchantment = 0;
    return has_enchantment;
}

