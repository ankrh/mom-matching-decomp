/*
 * Apply_Hero_Items: adds a hero's items to its battle unit; returns the enchantments they give.
 * Apply_Item_Enchantments: adds the unit enchantments an item's powers give to a battle unit.
 * Apply_Item_Attack_Powers: adds the attack flags an item's powers give to a battle unit's melee or ranged flags.
 * Unit_Hit_Points: returns a unit's hit points per figure.
 * Battle_Unit_Hit_Points: returns a battle unit's hit points per figure, with its combat and item enchantments.
 * FUN_8EAB9: sets up the battle unit p for unit_list[n]: copies unit_types's base, clears its state,
 *            rebuilds its stats (FUN_8EDFD) and takes f_41 from its wizard_records f_76 slot's item_list f_2C.
 * FUN_8EDFD: rebuilds the battle unit p's stats from unit_types's base for its unit_list entry, applies
 *            level, ability, f_17 and flag bonuses, then sets f_07 and f_10 (via Unit_Hit_Points).
 * Apply_Unit_Enchantments: applies unit enchantments and mutations (undead, Chaos Channels) to a battle unit.
 * Apply_Level_Bonuses: raises a battle unit's stats by its experience level.
 * Apply_Hero_Abilities: applies a hero's hero abilities to its battle unit.
 * Apply_Combat_Effects: applies node aura, Leadership, Holy Bonus, Resistance To All, combat enchantments,
 *            curses and enchantments cast in combat to a battle unit, then its hit points.
 * FUN_90B8E: sets up battle_unit for unit_list[n] (FUN_8EAB9) and returns 1 if its flags (f_18 | f_2C)
 *            share a bit with spell_data[m].f_20, else 0.
 */
#include "MOM.H"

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
        if (item_list[item].type == 7) unit->abilities = unit->abilities | 2;
        if (unit->caster > 0) unit->caster += item_list[item].spell_skill;
        unit->defense += item_list[item].defense;
        unit->defense_bonus += item_list[item].defense;
        unit->moves += item_list[item].movement;
        unit->resistance += item_list[item].resistance;
        unit->resistance_bonus += item_list[item].resistance;
        /* sword, mace, axe or misc: to melee; Flaming +3, Giant Strength +1 */
        if (item_list[item].type <= 2 || item_list[item].type == 6) {
            unit->melee += item_list[item].attack;
            unit->melee_bonus += item_list[item].attack;
            unit->melee_to_hit += item_list[item].to_hit;
            if (((long)item_list[item].powers & 0x100000L) > 0) {
                unit->melee = unit->melee + 3;
                unit->melee_bonus = unit->melee_bonus + 3;
            }
            if (((long)item_list[item].powers & 0x8000000L) > 0) {
                unit->melee = unit->melee + 1;
                unit->melee_bonus = unit->melee_bonus + 1;
            }
            Apply_Item_Attack_Powers(&unit->melee_attack_flags, item);
        }
        /* to range: a bow for missiles, a staff or wand for magic, an axe when thrown, or misc */
        if ((item_list[item].type == 3 && unit->ranged_attack_type / 10 == 2) ||
            (item_list[item].type == 4 && unit->ranged_attack_type / 10 == 3) ||
            (item_list[item].type == 5 && unit->ranged_attack_type / 10 == 3) ||
            (item_list[item].type == 2 && unit->ranged_attack_type == 100) ||
            item_list[item].type == 6) {
            unit->range += item_list[item].attack;
            unit->range_bonus += item_list[item].attack;
            unit->ranged_to_hit += item_list[item].to_hit;
            if (((long)item_list[item].powers & 0x100000L) > 0) {
                unit->range = unit->range + 3;
                unit->range_bonus = unit->range_bonus + 3;
            }
            if (((long)item_list[item].powers & 0x8000000L) > 0 && item_list[item].type == 2 && unit->ranged_attack_type == 100) {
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
    if (((long)item_list[item].powers & 0x8L) > 0) enchantments = enchantments | 0x8L;
    if (((long)item_list[item].powers & 0x20L) > 0) enchantments = enchantments | 0x20L;
    if (((long)item_list[item].powers & 0x40L) > 0) enchantments = enchantments | 0x40L;
    if (((long)item_list[item].powers & 0x80L) > 0) enchantments = enchantments | 0x80L;
    if (((long)item_list[item].powers & 0x100L) > 0) enchantments = enchantments | 0x100L;
    if (((long)item_list[item].powers & 0x200L) > 0) enchantments = enchantments | 0x200L;
    if (((long)item_list[item].powers & 0x400L) > 0) enchantments = enchantments | 0x400L;
    if (((long)item_list[item].powers & 0x2000L) > 0) enchantments = enchantments | 0x2000L;
    if (((long)item_list[item].powers & 0x8000L) > 0) enchantments = enchantments | 0x8000L;
    if (((long)item_list[item].powers & 0x20000L) > 0) enchantments = enchantments | 0x20000L;
    if (((long)item_list[item].powers & 0x40000L) > 0) enchantments = enchantments | 0x40000L;
    if (((long)item_list[item].powers & 0x2L) > 0) enchantments = enchantments | 0x2L;
    if (((long)item_list[item].powers & 0x80000L) > 0) enchantments = enchantments | 0x80000L;
    if (((long)item_list[item].powers & 0x400000L) > 0) enchantments = enchantments | 0x400000L;
    if (((long)item_list[item].powers & 0x2000000L) > 0) enchantments = enchantments | 0x2000000L;
    if (((long)item_list[item].powers & 0x4000000L) > 0) enchantments = enchantments | 0x4000000L;
    if (((long)item_list[item].powers & 0x10000000L) > 0) enchantments = enchantments | 0x10000000L;
    if (((long)item_list[item].powers & 0x40000000L) > 0) enchantments = enchantments | 0x40000000L;
    if (((long)item_list[item].powers & 0x80000000L) > 0) enchantments = enchantments | 0x80000000L;
    if (((long)item_list[item].powers & 0x200000L) > 0) enchantments = enchantments | 0x2000000L;
    unit->item_enchantments = unit->item_enchantments | enchantments;
}

/* Adds the attack flags that the item's powers give (Vampiric, Lightning, Destruction, Chaos,
   Death, Power Drain, Holy Avenger, Phantasmal, Stoning) to *attack_flags. */
void far Apply_Item_Attack_Powers(int far *attack_flags, int item)
{
    int flags;

    flags = *attack_flags;
    if (((long)item_list[item].powers & 0x1L) > 0) flags = flags | 0x8;
    if (((long)item_list[item].powers & 0x4L) > 0) flags = flags | 0x1;
    if (((long)item_list[item].powers & 0x10L) > 0) flags = flags | 0x20;
    if (((long)item_list[item].powers & 0x800L) > 0) flags = flags | 0x10;
    if (((long)item_list[item].powers & 0x10000L) > 0) flags = flags | 0x200;
    if (((long)item_list[item].powers & 0x1000000L) > 0) flags = flags | 0x400;
    if (((long)item_list[item].powers & 0x200000L) > 0) flags = flags | 0x800;
    if (((long)item_list[item].powers & 0x800000L) > 0) flags = flags | 0x40;
    if (((long)item_list[item].powers & 0x1000L) > 0) flags = flags | 0x80;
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
    if ((unit_list[unit_idx].enchantments & 0x1000000L) && level < 3) level = 3;
    hit_points = unit_types[unit_list[unit_idx].unit_type].hit_points;
    if (unit_list[unit_idx].enchantments & 0x10L) hit_points++;
    if (unit_list[unit_idx].enchantments & 0x4000000L) hit_points += 3;
    if (unit_list[unit_idx].hero_idx > -1) {
        if (level > 0) hit_points++;
        if (hero_stats[unit_list[unit_idx].owner][unit_list[unit_idx].unit_type].abilities & 0x1000L) hit_points += level + 1;
        if (hero_stats[unit_list[unit_idx].owner][unit_list[unit_idx].unit_type].abilities & 0x2000L) hit_points += (level + 1) * 3 / 2;
        if (level > 1) hit_points++;
        if (level > 3) hit_points++;
    }
    if (level > 2) hit_points++;
    if (level > 4) hit_points++;
    if (level > 5) hit_points++;
    if (level > 6) hit_points++;
    if (level > 7) hit_points++;
    if (wizard_records[unit_list[unit_idx].owner].enchantments[21] > 0) {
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
    if ((enchantments & 0x1000000L) && level < 3) level = 3;
    if (wizard_records[unit->owner].enchantments[17] > 0 && !(unit_types[unit_list[unit_idx].unit_type].abilities & 1)) level++;
    hit_points = unit_types[unit_list[unit_idx].unit_type].hit_points;
    if (enchantments & 0x10L) {
        hit_points++;
        unit->hit_points_bonus = unit->hit_points_bonus + 1;
    }
    if (enchantments & 0x4000000L) {
        hit_points += 3;
        unit->hit_points_bonus += 3;
    }
    if (unit_list[unit_idx].hero_idx > -1) {
        if (level > 0) hit_points++;
        if (hero_stats[unit_list[unit_idx].owner][unit_list[unit_idx].unit_type].abilities & 0x1000L) hit_points += level + 1;
        if (hero_stats[unit_list[unit_idx].owner][unit_list[unit_idx].unit_type].abilities & 0x2000L) hit_points += (level + 1) * 3 / 2;
        if (level > 1) hit_points++;
        if (level > 3) hit_points++;
    }
    if (level > 2) hit_points++;
    if (level > 4) hit_points++;
    if (level > 5) hit_points++;
    if (level > 6) hit_points++;
    if (level > 7) hit_points++;
    if (wizard_records[unit_list[unit_idx].owner].enchantments[21] > 0) {
        charm_of_life = hit_points / 4;
        if (charm_of_life < 1) charm_of_life = 1;
        hit_points += charm_of_life;
    }
    hit_points += unit->extra_hit_points;
    unit->hit_points_bonus += unit->extra_hit_points;
    return hit_points;
}

void far FUN_8EAB9(int n, struct Battle_Unit far *p)
{
    int value;
    int i;

    Far_Copy(p, &unit_types[unit_list[n].unit_type].melee, 0x24);
    p->combat_spells = 0;
    p->melee_to_hit = 0;
    p->ranged_to_hit = 0;
    p->to_hit = 0;
    p->to_block = 0;
    p->weapon_quality = 0;
    p->melee_attack_flags = 0;
    p->ranged_attack_flags = 0;
    p->item_enchantments = 0;
    p->extra_hit_points = 0;
    p->unit_idx = n;
    p->web_hit_points = 0;
    p->melee_bonus = 0;
    p->range_bonus = 0;
    p->defense_bonus = 0;
    p->resistance_bonus = 0;
    p->hit_points_bonus = 0;
    p->melee_penalty = 0;
    p->range_penalty = 0;
    p->defense_penalty = 0;
    p->resistance_penalty = 0;
    p->figure_pictures_idx = -1;
    p->status = 0;
    p->owner = unit_list[n].owner;
    for (i = 0; i < 3; i++) p->damage[i] = 0;
    p->combat_enchantments = 0;
    p->times_attacked = 0;
    p->caster = 0;
    p->charges = 0;
    p->target_idx = -1;
    p->poison_strength = 0;
    p->upkeep = Unit_Gold_Upkeep(n);
    if (p->attack_flags & 4) {
        p->poison_strength = p->ability_strength;
        if (p->ranged_attack_type != 0x68) p->ability_strength = 0;
    }
    FUN_8EDFD(p);
    p->mana = p->caster;
    p->damage[0] = unit_list[n].damage;
    p->front_figure_damage = unit_list[n].damage % p->hit_points;
    p->figures = p->max_figures - unit_list[n].damage / p->hit_points;
    p->figures_hit = 0;
    p->confusion = 0;
    p->hit_severity = 0;
    p->f_5A = 0;
    p->f_5A = 0;
    p->melee_animation = 0;
    p->enchantment_outline = 0;
    p->move_step = 0;
    p->moving = 0;
    p->action = 0;
    p->always_animated = 0;
    p->picture_effect = 0;
    p->f_62 = 0;
    if (unit_list[n].hero_idx > -1) {
        if (wizard_records[unit_list[n].owner].heroes[unit_list[n].hero_idx].items[0] > -1) {
            value = item_list[wizard_records[unit_list[n].owner].heroes[unit_list[n].hero_idx].items[0]].charges;
        } else {
            value = 0;
        }
        if (value > 0) p->charges = value;
    }
}
void far FUN_8EDFD(struct Battle_Unit far *p)
{
    int found;
    long flags;
    unsigned char flags2;
    int bonus;
    int n;
    int i;

    n = p->unit_idx;
    flags2 = unit_list[n].mutations;
    p->to_hit = unit_types[unit_list[p->unit_idx].unit_type].to_hit;
    p->melee_to_hit = 0;
    p->ranged_to_hit = 0;
    p->to_block = 0;
    p->melee_bonus = 0;
    p->range_bonus = 0;
    p->defense_bonus = 0;
    p->resistance_bonus = 0;
    p->hit_points_bonus = 0;
    p->melee_penalty = 0;
    p->range_penalty = 0;
    p->defense_penalty = 0;
    p->resistance_penalty = 0;
    p->resistance = unit_types[unit_list[n].unit_type].resistance;
    p->defense = unit_types[unit_list[n].unit_type].defense;
    p->melee = unit_types[unit_list[n].unit_type].melee;
    p->range = unit_types[unit_list[n].unit_type].range;
    if (p->immunities & 0x4000) p->caster = 0x28;
    if (p->immunities & 0x2000) p->caster = 0x14;
    Apply_Level_Bonuses(n, p);
    if (p->immunities & 0x400) {
        p->to_hit = p->to_hit + 1;
        p->to_block = p->to_block + 1;
        p->resistance = p->resistance + 1;
        p->resistance_bonus = p->resistance_bonus + 1;
    }
    if (unit_list[n].hero_idx > -1) {
        if (p->weapon_quality == 0) p->weapon_quality = 1;
        Apply_Hero_Abilities(n, p);
        Apply_Hero_Items(n, p);
    }
    flags = unit_list[n].enchantments | p->item_enchantments;
    bonus = (char)unit_list[n].mutations & 3;
    if (bonus > 0) {
        if (p->melee > 0) {
            p->melee = bonus + p->melee - 1;
            p->melee_bonus = bonus + p->melee_bonus - 1;
            p->melee_to_hit = p->melee_to_hit + 1;
        }
        if (p->ranged_attack_type / 10 == 2 || p->ranged_attack_type / 10 == 1 || p->ranged_attack_type == 100) {
            p->range = bonus + p->range - 1;
            p->range_bonus = bonus + p->range_bonus - 1;
            p->ranged_to_hit = p->ranged_to_hit + 1;
        }
        p->defense = bonus + p->defense - 1;
        p->defense_bonus = bonus + p->defense_bonus - 1;
        p->weapon_quality = bonus + 1;
    }
    found = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[0].enchantments[10] > 0) found = 1;
    }
    if (found == 1 && p->race == 0x12) {
        if (p->range > 0) {
            p->range = p->range + 2;
            p->range_bonus = p->range_bonus + 2;
        }
        if (p->melee > 0) {
            p->melee = p->melee + 2;
            p->melee_bonus = p->melee_bonus + 2;
        }
    }
    if ((wizard_records[unit_list[n].owner].enchantments[19] > 0 && !(p->abilities & 1) && (flags2 & 0x20) == 0) || (flags & 0x800000L)) {
        p->combat_enchantments = p->combat_enchantments | 0x800000L;
        p->melee_to_hit = p->melee_to_hit + 1;
        if (p->ranged_attack_type == 100 || p->ranged_attack_type / 10 == 1 || p->ranged_attack_type / 10 == 2) p->ranged_to_hit = p->ranged_to_hit + 1;
        if (p->weapon_quality == 0) p->weapon_quality = 1;
    }
    if (((p->abilities & 1) || p->race > 0x0D) && p->weapon_quality == 0) p->weapon_quality = 1;
    if (p->abilities & 0x800) p->movement_flags = p->movement_flags | 4;
    Apply_Unit_Enchantments(p, flags, flags2);
    p->moves = Calculate_Unit_Movement(n);
    flags = unit_list[n].enchantments | p->item_enchantments;
    if (p->moves < 3 && (flags & 0x20000L)) p->moves = 6;
    p->hit_points = Unit_Hit_Points(n);
}

/* Applies unit enchantments (Water Walking, True Sight, Black Channels, Stone and Iron Skin, Flame
   Blade, Berserk, ...) and mutations (undead, the Chaos Channels gifts) to the battle unit's stats. */
void far Apply_Unit_Enchantments(struct Battle_Unit far *unit, long enchantments, char mutations)
{
    if (enchantments & 0x100L) unit->movement_flags = unit->movement_flags | 4;
    if (enchantments & 0x400000L) unit->immunities = unit->immunities | 8;
    if (enchantments & 0x80000000L) unit->immunities = unit->immunities | 0x100;
    if (enchantments & 0x20000L) unit->movement_flags = unit->movement_flags | 8;
    if (enchantments & 0x20L) {
        unit->abilities = unit->abilities | 0x800;
        unit->immunities = unit->immunities | 0x100;
        unit->movement_flags = unit->movement_flags | 4;
    }
    /* undead: a Death creature */
    if (mutations & 0x20) {
        unit->race = 0x14;
        unit->abilities = unit->abilities | 1;
    }
    if (enchantments & 0x10L) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 2;
            unit->melee_bonus = unit->melee_bonus + 2;
        }
        if (unit->ranged_attack_type != -1) {
            unit->range = unit->range + 1;
            unit->range_bonus = unit->range_bonus + 1;
        }
        unit->defense = unit->defense + 1;
        unit->defense_bonus = unit->defense_bonus + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
        unit->race = 0x14;
        unit->abilities = unit->abilities | 1;
        unit->immunities = unit->immunities | 0x98;
    }
    if (enchantments & 0x1000L) {
        unit->defense = unit->defense + 5;
        unit->defense_bonus = unit->defense_bonus + 5;
    } else if (enchantments & 0x800L) {
        unit->defense = unit->defense + 1;
        unit->defense_bonus = unit->defense_bonus + 1;
    }
    if (enchantments & 0x2L) unit->immunities = unit->immunities | 4;
    if (enchantments & 0x80000L) unit->immunities = unit->immunities | 0x20;
    if (enchantments & 0x100000L) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 2;
            unit->melee_bonus = unit->melee_bonus + 2;
        }
        if (unit->ranged_attack_type == 100 || unit->ranged_attack_type / 10 == 2) {
            unit->range = unit->range + 2;
            unit->range_bonus = unit->range_bonus + 2;
        }
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
    }
    if (enchantments & 0x8000000L) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 1;
            unit->melee_bonus = unit->melee_bonus + 1;
        }
        if (unit->ranged_attack_type == 100) {
            unit->range = unit->range + 1;
            unit->range_bonus = unit->range_bonus + 1;
        }
    }
    if (enchantments & 0x1L) unit->spell_abilities = unit->spell_abilities | 8;
    if (enchantments & 0x200000L) {
        unit->melee_attack_flags = unit->melee_attack_flags | 0x4000;
        if (unit->ranged_attack_type / 10 == 2 || unit->ranged_attack_type == 100) unit->ranged_attack_flags = unit->ranged_attack_flags | 0x4000;
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
    }
    /* Chaos Channels: Demon Skin, Demon Wings or Fire Breath, each making a Chaos creature */
    if (mutations & 4) {
        unit->defense = unit->defense + 3;
        unit->defense_bonus = unit->defense_bonus + 3;
        unit->race = 0x12;
    }
    if (mutations & 8) {
        unit->movement_flags = unit->movement_flags | 8;
        unit->race = 0x12;
    }
    if (mutations & 0x10) {
        unit->range = 2;
        unit->ranged_attack_type = 0x65;
        unit->race = 0x12;
    }
    if (enchantments & 0x4000000L) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 3;
            unit->melee_bonus = unit->melee_bonus + 3;
        }
        if (unit->ranged_attack_type / 10 == 2 || unit->ranged_attack_type / 10 == 1 || unit->ranged_attack_type == 100) {
            unit->range = unit->range + 3;
            unit->range_bonus = unit->range_bonus + 3;
        }
        unit->resistance = unit->resistance + 3;
        unit->resistance_bonus = unit->resistance_bonus + 3;
    }
    if (enchantments & 0x20000000L) {
        unit->defense = unit->defense + 2;
        unit->defense_bonus = unit->defense_bonus + 2;
    }
    if (unit->race == 0x14) unit->immunities = unit->immunities | 0x40;
    /* Berserk: double melee, no defense */
    if (enchantments & 0x4L) {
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
    if (((unit_list[unit_idx].enchantments & 0x1000000L) || (unit->combat_enchantments & 0x1000000L)) && level < 3) level = 3;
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
    if ((hero_stats[owner][unit_type].abilities & 0x20000000L) || wizard_records[owner].famous > 0) unit->upkeep = 0;
    if (hero_stats[owner][unit_type].abilities & 0x80000000L) unit->defense += unit_list[unit_idx].level + 1;
    if (hero_stats[owner][unit_type].abilities & 0x4000000L) unit->defense += (unit_list[unit_idx].level + 1) * 3 / 2;
    if (hero_stats[owner][unit_type].abilities & 0x40L) unit->to_hit += (unit_list[unit_idx].level + 1) / 2;
    if (hero_stats[owner][unit_type].abilities & 0x80L) unit->to_hit += (unit_list[unit_idx].level + 1) * 3 / 4;
    if (hero_stats[owner][unit_type].abilities & 0x8000L) unit->melee += unit_list[unit_idx].level + 1;
    if (hero_stats[owner][unit_type].abilities & 0x10000L) unit->melee += (unit_list[unit_idx].level + 1) * 3 / 2;
    if ((hero_stats[owner][unit_type].abilities & 0x40000L) && unit->ranged_attack_type / 10 == 3) unit->range += unit_list[unit_idx].level + 1;
    if ((hero_stats[owner][unit_type].abilities & 0x80000L) && unit->ranged_attack_type / 10 == 3) unit->range += (unit_list[unit_idx].level + 1) * 3 / 2;
    if (hero_stats[owner][unit_type].caster > 0) {
        unit->caster = (hero_stats[owner][unit_type].caster + 1) * (unit_list[unit_idx].level + 1) * 5 / 2;
    } else {
        unit->caster = 0;
    }
    if (hero_stats[owner][unit_type].abilities & 0x8000000L) {
        unit->to_hit = unit->to_hit + 1;
        unit->to_block = unit->to_block + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
    }
}

/* Applies what the combat adds to the battle unit's stats: a node's aura, Leadership, Holy Bonus,
   Resistance To All, combat enchantments, curses and the enchantments cast in combat (Apply_Unit_Enchantments). */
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
    if (combat_node_aura == 0 && unit->race == 0x11) node_aura = 1;
    else if (combat_node_aura == 2 && unit->race == 0x12) node_aura = 1;
    else if (combat_node_aura == 1 && unit->race == 0x10) node_aura = 1;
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
    if (unit->melee > 0 && unit->race < 0x0F) {
        unit->melee = unit->melee + leadership_bonus[unit->owner];
        unit->melee_bonus = unit->melee_bonus + leadership_bonus[unit->owner];
    }
    if (unit->range > 0 && unit->race < 0x0F && unit->ranged_attack_type / 10 != 3) {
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
            if (item > -1 && (item_list[item].powers & 0x4000L)) unit->combat_spells = unit->combat_spells | 0x800;
        }
    }
    mutations = unit_list[unit->unit_idx].mutations;
    /* High Prayer, else Prayer */
    if ((combat_wide_enchantments[0x0E] == 1 && unit->owner == combat_attacker) || (combat_wide_enchantments[0x0F] == 1 && unit->owner == combat_defender)) {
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
    } else if ((combat_wide_enchantments[0x0C] == 1 && unit->owner == combat_attacker) || (combat_wide_enchantments[0x0D] == 1 && unit->owner == combat_defender)) {
        unit->to_hit = unit->to_hit + 1;
        unit->to_block = unit->to_block + 1;
        unit->resistance = unit->resistance + 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
    }
    /* True Light raises Life creatures and lowers Death ones; Darkness the other way round */
    if (unit->race == 0x13) {
        if (combat_wide_enchantments[0] != 0 || combat_wide_enchantments[1] != 0) {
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
        if (combat_wide_enchantments[2] != 0 || combat_wide_enchantments[3] != 0) {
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
    if (unit->race == 0x14) {
        if (combat_wide_enchantments[2] != 0 || combat_wide_enchantments[3] != 0) {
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
        if (combat_wide_enchantments[0] != 0 || combat_wide_enchantments[1] != 0) {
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
    if (((combat_wide_enchantments[0x0A] != 0 && unit->owner == combat_attacker) || (combat_wide_enchantments[0x0B] != 0 && unit->owner != combat_attacker))
        && !(unit->abilities & 1) && !(enchantments & 0x100000L)) {
        if (unit->melee > 0) {
            unit->melee = unit->melee + 1;
            unit->melee_bonus = unit->melee_bonus + 1;
        }
        if (unit->ranged_attack_type / 10 == 2 || unit->ranged_attack_type == 100) {
            unit->range = unit->range + 1;
            unit->range_bonus = unit->range_bonus + 1;
        }
        if (unit->weapon_quality == 0) unit->weapon_quality = 1;
    }
    /* Mass Invisibility */
    if ((combat_wide_enchantments[0x16] != 0 && unit->owner == combat_attacker) || (combat_wide_enchantments[0x17] != 0 && unit->owner != combat_attacker)) {
        unit->combat_enchantments = unit->combat_enchantments | 0x8000L;
    }
    /* Warp Reality spares Chaos creatures */
    if ((combat_wide_enchantments[4] != 0 || combat_wide_enchantments[5] != 0) && unit->race != 0x12) unit->to_hit = unit->to_hit - 2;
    /* Black Prayer, cast by the other side */
    if ((combat_wide_enchantments[6] != 0 && unit->owner != combat_attacker) || (combat_wide_enchantments[7] != 0 && unit->owner == combat_attacker)) {
        unit->melee = unit->melee - 1;
        unit->range = unit->range - 1;
        unit->resistance = unit->resistance - 2;
        unit->melee_penalty = unit->melee_penalty + 1;
        unit->range_penalty = unit->range_penalty + 1;
        unit->resistance_penalty = unit->resistance_penalty + 2;
        unit->defense = unit->defense - 1;
        unit->defense_penalty = unit->defense_penalty + 1;
    }
    /* the original counts this resistance penalty as a bonus */
    if (unit->combat_spells & 0x400) {
        unit->to_hit = unit->to_hit - 1;
        unit->resistance = unit->resistance - 1;
        unit->resistance_bonus = unit->resistance_bonus + 1;
    }
    /* Vertigo */
    if (unit->combat_spells & 1) {
        unit->to_hit = unit->to_hit - 2;
        unit->defense = unit->defense - 1;
        unit->defense_penalty = unit->defense_penalty + 1;
    }
    /* Weakness; "/ 10 == 100" is the original's, so a thrown attack is never weakened */
    if (unit->combat_spells & 0x20) {
        unit->melee = unit->melee - 2;
        unit->melee_penalty = unit->melee_penalty + 2;
        if (unit->ranged_attack_type / 10 == 2 || unit->ranged_attack_type / 10 == 100) {
            unit->range = unit->range - 2;
            unit->range_penalty = unit->range_penalty + 2;
        }
    }
    /* Mind Storm */
    if (unit->combat_spells & 8) {
        unit->melee = unit->melee - 5;
        unit->range = unit->range - 5;
        unit->resistance = unit->resistance - 5;
        unit->defense = unit->defense - 5;
        unit->defense_penalty = unit->defense_penalty + 5;
        unit->melee_penalty = unit->melee_penalty + 5;
        unit->range_penalty = unit->range_penalty + 5;
        unit->resistance_penalty = unit->resistance_penalty + 5;
    }
    /* only the enchantments cast in this combat; FUN_8EDFD applied the unit's own */
    enchantments = unit_list[unit->unit_idx].enchantments;
    enchantments = (enchantments ^ unit->combat_enchantments) & unit->combat_enchantments;
    Apply_Unit_Enchantments(unit, enchantments, mutations);
    /* Warp Creature: halves melee, halves defense or takes all resistance */
    if (unit->combat_spells & 0x80) {
        unit->melee_penalty = unit->melee_penalty + (unit->melee + 1) / 2;
        unit->melee = unit->melee - (unit->melee + 1) / 2;
    }
    if (unit->combat_spells & 0x100) {
        unit->defense_penalty = unit->defense_penalty + (unit->defense + 1) / 2;
        unit->defense = unit->defense - (unit->defense + 1) / 2;
    }
    if (unit->combat_spells & 0x200) {
        unit->resistance_penalty += unit->resistance;
        unit->resistance = 0;
    }
    /* Shatter; the penalty is taken after the attack is set to 1, so it is 0, as the original */
    if (unit->combat_spells & 0x10) {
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
    if ((unit->combat_spells & 0x1000) && (unit->movement_flags & 8)) unit->movement_flags = unit->movement_flags ^ 8;
    unit->hit_points = Battle_Unit_Hit_Points(unit);
}
int far FUN_90B8E(int n, int m)
{
    long flags;
    int result;

    FUN_8EAB9(n, battle_unit);
    flags = unit_list[n].enchantments | battle_unit->item_enchantments;
    if (flags & spell_data[m].f_20.l) result = 1;
    else result = 0;
    return result;
}

