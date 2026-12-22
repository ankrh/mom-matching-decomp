/*
 * FUN_8DBD0: applies the three item_list items of unit_list[unit]'s wizard_records f_76 slot to the battle unit p
 *            (stat bonuses, flag bits via FUN_8E039/FUN_8E4C4) and returns p->f_2C, or 0 with no entry.
 * FUN_8E039: collects selected flag bits of item_list[n].f_2E (bit 0x200000 maps to 0x2000000)
 *            and ORs them into p->f_2C.
 * FUN_8E4C4: maps nine flag bits of item_list[n].f_2E to other bits and ORs them into the word *p.
 * FUN_8E668: returns a value for unit_list[n] from unit_types's base, its flag bits, level and
 *            hero_stats ability bits, plus a quarter (at least 1) when wizard_records[owner].f_482[21] > 0.
 * FUN_8E850: like FUN_8E668 for the battle unit p (its unit_list entry p->f_30), also using p's
 *            flags, wizard_records[p->f_35].f_482[17] and p->f_32, and adds its flag bonuses to p->f_68.
 * FUN_8EAB9: sets up the battle unit p for unit_list[n]: copies unit_types's base, clears its state,
 *            rebuilds its stats (FUN_8EDFD) and takes f_41 from its wizard_records f_76 slot's item_list f_2C.
 * FUN_8EDFD: rebuilds the battle unit p's stats from unit_types's base for its unit_list entry, applies
 *            level, ability, f_17 and flag bonuses, then sets f_07 and f_10 (via FUN_8E668).
 * FUN_8F310: applies the long flag bits and the byte flag bits to the battle unit p, setting
 *            its status bits and raising its stats (f_00..f_06 and their copies f_64..f_67).
 * FUN_8F881: raises the battle unit p's stats f_00, f_01 and f_04..f_06 by the level of
 *            unit_list[n] (at least 3 with flag bit 0x1000000), on one table when f_06 > -1, another otherwise.
 * FUN_8FB42: applies the hero_stats[owner][type] ability bits of unit_list[n] to the battle unit p,
 *            raising its stats by the level, clearing f_0A and setting f_3F from hero_stats's f_06.
 * FUN_8FF09: applies modifiers (+2 when combat_node_aura suits p->f_0B, leadership_bonus/resistance_to_all_bonus/holy_bonus by owner,
 *            combat_wide_enchantments effects and p->f_22 flag penalties) to the battle unit p's stats, then FUN_8F310 and f_10.
 * FUN_90B8E: sets up battle_unit for unit_list[n] (FUN_8EAB9) and returns 1 if its flags (f_18 | f_2C)
 *            share a bit with spell_data[m].f_20, else 0.
 */
#include "MOM.H"

long far FUN_8DBD0(int unit, struct Battle_Unit far *p)
{
    long flags;
    int owner;
    int slot;
    register int n;
    register int i;

    p->item_enchantments = 0;
    p->melee_attack_flags = 0;
    p->ranged_attack_flags = 0;
    owner = unit_list[unit].owner;
    slot = unit_list[unit].hero_idx;
    if (slot == -1) return 0;
    flags = 0;
    for (i = 0; i < 3; i++) {
        if (wizard_records[owner].heroes[slot].items[i] == -1) continue;
        n = wizard_records[owner].heroes[slot].items[i];
        FUN_8E039(n, p);
        if (item_list[n].type == 7) p->abilities = p->abilities | 2;
        if (p->caster > 0) p->caster += item_list[n].spell_skill;
        p->defense += item_list[n].defense;
        p->defense_bonus += item_list[n].defense;
        p->moves += item_list[n].movement;
        p->resistance += item_list[n].resistance;
        p->resistance_bonus += item_list[n].resistance;
        if (item_list[n].type <= 2 || item_list[n].type == 6) {
            p->melee += item_list[n].attack;
            p->melee_bonus += item_list[n].attack;
            p->melee_to_hit += item_list[n].to_hit;
            if (((long)item_list[n].powers & 0x100000L) > 0) {
                p->melee = p->melee + 3;
                p->melee_bonus = p->melee_bonus + 3;
            }
            if (((long)item_list[n].powers & 0x8000000L) > 0) {
                p->melee = p->melee + 1;
                p->melee_bonus = p->melee_bonus + 1;
            }
            FUN_8E4C4(&p->melee_attack_flags, n);
        }
        if ((item_list[n].type == 3 && p->ranged_attack_type / 10 == 2) ||
            (item_list[n].type == 4 && p->ranged_attack_type / 10 == 3) ||
            (item_list[n].type == 5 && p->ranged_attack_type / 10 == 3) ||
            (item_list[n].type == 2 && p->ranged_attack_type == 100) ||
            item_list[n].type == 6) {
            p->range += item_list[n].attack;
            p->range_bonus += item_list[n].attack;
            p->ranged_to_hit += item_list[n].to_hit;
            if (((long)item_list[n].powers & 0x100000L) > 0) {
                p->range = p->range + 3;
                p->range_bonus = p->range_bonus + 3;
            }
            if (((long)item_list[n].powers & 0x8000000L) > 0 && item_list[n].type == 2 && p->ranged_attack_type == 100) {
                p->range = p->range + 1;
                p->range_bonus = p->range_bonus + 1;
            }
            FUN_8E4C4(&p->ranged_attack_flags, n);
        }
    }
    flags = flags | p->item_enchantments;
    return flags;
}
void far FUN_8E039(int n, struct Battle_Unit far *p)
{
    long flags;

    flags = 0;
    if (((long)item_list[n].powers & 0x8L) > 0) flags = flags | 0x8L;
    if (((long)item_list[n].powers & 0x20L) > 0) flags = flags | 0x20L;
    if (((long)item_list[n].powers & 0x40L) > 0) flags = flags | 0x40L;
    if (((long)item_list[n].powers & 0x80L) > 0) flags = flags | 0x80L;
    if (((long)item_list[n].powers & 0x100L) > 0) flags = flags | 0x100L;
    if (((long)item_list[n].powers & 0x200L) > 0) flags = flags | 0x200L;
    if (((long)item_list[n].powers & 0x400L) > 0) flags = flags | 0x400L;
    if (((long)item_list[n].powers & 0x2000L) > 0) flags = flags | 0x2000L;
    if (((long)item_list[n].powers & 0x8000L) > 0) flags = flags | 0x8000L;
    if (((long)item_list[n].powers & 0x20000L) > 0) flags = flags | 0x20000L;
    if (((long)item_list[n].powers & 0x40000L) > 0) flags = flags | 0x40000L;
    if (((long)item_list[n].powers & 0x2L) > 0) flags = flags | 0x2L;
    if (((long)item_list[n].powers & 0x80000L) > 0) flags = flags | 0x80000L;
    if (((long)item_list[n].powers & 0x400000L) > 0) flags = flags | 0x400000L;
    if (((long)item_list[n].powers & 0x2000000L) > 0) flags = flags | 0x2000000L;
    if (((long)item_list[n].powers & 0x4000000L) > 0) flags = flags | 0x4000000L;
    if (((long)item_list[n].powers & 0x10000000L) > 0) flags = flags | 0x10000000L;
    if (((long)item_list[n].powers & 0x40000000L) > 0) flags = flags | 0x40000000L;
    if (((long)item_list[n].powers & 0x80000000L) > 0) flags = flags | 0x80000000L;
    if (((long)item_list[n].powers & 0x200000L) > 0) flags = flags | 0x2000000L;
    p->item_enchantments = p->item_enchantments | flags;
}

void far FUN_8E4C4(int far *p, int n)
{
    int flags;

    flags = *p;
    if (((long)item_list[n].powers & 0x1L) > 0) flags = flags | 0x8;
    if (((long)item_list[n].powers & 0x4L) > 0) flags = flags | 0x1;
    if (((long)item_list[n].powers & 0x10L) > 0) flags = flags | 0x20;
    if (((long)item_list[n].powers & 0x800L) > 0) flags = flags | 0x10;
    if (((long)item_list[n].powers & 0x10000L) > 0) flags = flags | 0x200;
    if (((long)item_list[n].powers & 0x1000000L) > 0) flags = flags | 0x400;
    if (((long)item_list[n].powers & 0x200000L) > 0) flags = flags | 0x800;
    if (((long)item_list[n].powers & 0x800000L) > 0) flags = flags | 0x40;
    if (((long)item_list[n].powers & 0x1000L) > 0) flags = flags | 0x80;
    *p = flags;
}

int far FUN_8E668(int n)
{
    int extra;
    int level;
    int value;

    level = unit_list[n].level;
    if ((unit_list[n].enchantments & 0x1000000L) && level < 3) level = 3;
    value = unit_types[unit_list[n].unit_type].hit_points;
    if (unit_list[n].enchantments & 0x10L) value++;
    if (unit_list[n].enchantments & 0x4000000L) value += 3;
    if (unit_list[n].hero_idx > -1) {
        if (level > 0) value++;
        if (hero_stats[unit_list[n].owner][unit_list[n].unit_type].abilities & 0x1000L) value += level + 1;
        if (hero_stats[unit_list[n].owner][unit_list[n].unit_type].abilities & 0x2000L) value += (level + 1) * 3 / 2;
        if (level > 1) value++;
        if (level > 3) value++;
    }
    if (level > 2) value++;
    if (level > 4) value++;
    if (level > 5) value++;
    if (level > 6) value++;
    if (level > 7) value++;
    if (wizard_records[unit_list[n].owner].enchantments[21] > 0) {
        extra = value / 4;
        if (extra < 1) extra = 1;
        value += extra;
    }
    return value;
}

int far FUN_8E850(struct Battle_Unit far *p)
{
    int n;
    long flags;
    int level;
    int extra;
    int value;

    n = p->unit_idx;
    level = unit_list[n].level;
    flags = unit_list[n].enchantments | p->combat_enchantments | p->item_enchantments;
    if ((flags & 0x1000000L) && level < 3) level = 3;
    if (wizard_records[p->owner].enchantments[17] > 0 && !(unit_types[unit_list[n].unit_type].abilities & 1)) level++;
    value = unit_types[unit_list[n].unit_type].hit_points;
    if (flags & 0x10L) {
        value++;
        p->hit_points_bonus = p->hit_points_bonus + 1;
    }
    if (flags & 0x4000000L) {
        value += 3;
        p->hit_points_bonus += 3;
    }
    if (unit_list[n].hero_idx > -1) {
        if (level > 0) value++;
        if (hero_stats[unit_list[n].owner][unit_list[n].unit_type].abilities & 0x1000L) value += level + 1;
        if (hero_stats[unit_list[n].owner][unit_list[n].unit_type].abilities & 0x2000L) value += (level + 1) * 3 / 2;
        if (level > 1) value++;
        if (level > 3) value++;
    }
    if (level > 2) value++;
    if (level > 4) value++;
    if (level > 5) value++;
    if (level > 6) value++;
    if (level > 7) value++;
    if (wizard_records[unit_list[n].owner].enchantments[21] > 0) {
        extra = value / 4;
        if (extra < 1) extra = 1;
        value += extra;
    }
    value += p->extra_hit_points;
    p->hit_points_bonus += p->extra_hit_points;
    return value;
}

void far FUN_8EAB9(int n, struct Battle_Unit far *p)
{
    int value;
    int i;

    FUN_10336(p, &unit_types[unit_list[n].unit_type].melee, 0x24);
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
    p->upkeep = FUN_961F3(n);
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
    FUN_8F881(n, p);
    if (p->immunities & 0x400) {
        p->to_hit = p->to_hit + 1;
        p->to_block = p->to_block + 1;
        p->resistance = p->resistance + 1;
        p->resistance_bonus = p->resistance_bonus + 1;
    }
    if (unit_list[n].hero_idx > -1) {
        if (p->weapon_quality == 0) p->weapon_quality = 1;
        FUN_8FB42(n, p);
        FUN_8DBD0(n, p);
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
    FUN_8F310(p, flags, flags2);
    p->moves = FUN_98494(n);
    flags = unit_list[n].enchantments | p->item_enchantments;
    if (p->moves < 3 && (flags & 0x20000L)) p->moves = 6;
    p->hit_points = FUN_8E668(n);
}

void far FUN_8F310(struct Battle_Unit far *p, long flags, char flags2)
{
    if (flags & 0x100L) p->movement_flags = p->movement_flags | 4;
    if (flags & 0x400000L) p->immunities = p->immunities | 8;
    if (flags & 0x80000000L) p->immunities = p->immunities | 0x100;
    if (flags & 0x20000L) p->movement_flags = p->movement_flags | 8;
    if (flags & 0x20L) {
        p->abilities = p->abilities | 0x800;
        p->immunities = p->immunities | 0x100;
        p->movement_flags = p->movement_flags | 4;
    }
    if (flags2 & 0x20) {
        p->race = 0x14;
        p->abilities = p->abilities | 1;
    }
    if (flags & 0x10L) {
        if (p->melee > 0) {
            p->melee = p->melee + 2;
            p->melee_bonus = p->melee_bonus + 2;
        }
        if (p->ranged_attack_type != -1) {
            p->range = p->range + 1;
            p->range_bonus = p->range_bonus + 1;
        }
        p->defense = p->defense + 1;
        p->defense_bonus = p->defense_bonus + 1;
        p->resistance = p->resistance + 1;
        p->resistance_bonus = p->resistance_bonus + 1;
        p->race = 0x14;
        p->abilities = p->abilities | 1;
        p->immunities = p->immunities | 0x98;
    }
    if (flags & 0x1000L) {
        p->defense = p->defense + 5;
        p->defense_bonus = p->defense_bonus + 5;
    } else if (flags & 0x800L) {
        p->defense = p->defense + 1;
        p->defense_bonus = p->defense_bonus + 1;
    }
    if (flags & 0x2L) p->immunities = p->immunities | 4;
    if (flags & 0x80000L) p->immunities = p->immunities | 0x20;
    if (flags & 0x100000L) {
        if (p->melee > 0) {
            p->melee = p->melee + 2;
            p->melee_bonus = p->melee_bonus + 2;
        }
        if (p->ranged_attack_type == 100 || p->ranged_attack_type / 10 == 2) {
            p->range = p->range + 2;
            p->range_bonus = p->range_bonus + 2;
        }
        if (p->weapon_quality == 0) p->weapon_quality = 1;
    }
    if (flags & 0x8000000L) {
        if (p->melee > 0) {
            p->melee = p->melee + 1;
            p->melee_bonus = p->melee_bonus + 1;
        }
        if (p->ranged_attack_type == 100) {
            p->range = p->range + 1;
            p->range_bonus = p->range_bonus + 1;
        }
    }
    if (flags & 0x1L) p->spell_abilities = p->spell_abilities | 8;
    if (flags & 0x200000L) {
        p->melee_attack_flags = p->melee_attack_flags | 0x4000;
        if (p->ranged_attack_type / 10 == 2 || p->ranged_attack_type == 100) p->ranged_attack_flags = p->ranged_attack_flags | 0x4000;
        if (p->weapon_quality == 0) p->weapon_quality = 1;
    }
    if (flags2 & 4) {
        p->defense = p->defense + 3;
        p->defense_bonus = p->defense_bonus + 3;
        p->race = 0x12;
    }
    if (flags2 & 8) {
        p->movement_flags = p->movement_flags | 8;
        p->race = 0x12;
    }
    if (flags2 & 0x10) {
        p->range = 2;
        p->ranged_attack_type = 0x65;
        p->race = 0x12;
    }
    if (flags & 0x4000000L) {
        if (p->melee > 0) {
            p->melee = p->melee + 3;
            p->melee_bonus = p->melee_bonus + 3;
        }
        if (p->ranged_attack_type / 10 == 2 || p->ranged_attack_type / 10 == 1 || p->ranged_attack_type == 100) {
            p->range = p->range + 3;
            p->range_bonus = p->range_bonus + 3;
        }
        p->resistance = p->resistance + 3;
        p->resistance_bonus = p->resistance_bonus + 3;
    }
    if (flags & 0x20000000L) {
        p->defense = p->defense + 2;
        p->defense_bonus = p->defense_bonus + 2;
    }
    if (p->race == 0x14) p->immunities = p->immunities | 0x40;
    if (flags & 0x4L) {
        if (p->melee > 0) {
            p->melee_bonus += p->melee;
            p->melee = p->melee * 2;
        }
        p->defense_penalty = p->defense;
        p->defense = -20;
    }
}
void far FUN_8F881(int n, struct Battle_Unit far *p)
{
    int level;

    level = unit_list[n].level;
    if (((unit_list[n].enchantments & 0x1000000L) || (p->combat_enchantments & 0x1000000L)) && level < 3) level = 3;
    if (unit_list[n].hero_idx > -1) {
        if (level > 0) {
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
            p->defense++;
        }
        if (level > 1) {
            p->to_hit++;
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
        }
        if (level > 2) {
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
            p->defense++;
        }
        if (level > 3) {
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
        }
        if (level > 4) {
            p->to_hit++;
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
            p->defense++;
        }
        if (level > 5) {
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
        }
        if (level > 6) {
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
            p->defense++;
        }
        if (level > 7) {
            p->to_hit++;
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
        }
    } else {
        if (level > 0) {
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
        }
        if (level > 1) {
            p->resistance++;
            p->defense++;
        }
        if (level > 2) {
            p->to_hit++;
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
        }
        if (level > 3) {
            p->to_hit++;
            p->resistance++;
            p->defense++;
        }
        if (level > 4) {
            p->to_hit++;
            p->resistance++;
            if (p->range > 0) p->range++;
            if (p->melee > 0) p->melee++;
        }
    }
}


void far FUN_8FB42(int n, struct Battle_Unit far *p)
{
    int owner;
    int type;

    owner = unit_list[n].owner;
    type = unit_list[n].unit_type;
    if ((hero_stats[owner][type].abilities & 0x20000000L) || wizard_records[owner].famous > 0) p->upkeep = 0;
    if (hero_stats[owner][type].abilities & 0x80000000L) p->defense += unit_list[n].level + 1;
    if (hero_stats[owner][type].abilities & 0x4000000L) p->defense += (unit_list[n].level + 1) * 3 / 2;
    if (hero_stats[owner][type].abilities & 0x40L) p->to_hit += (unit_list[n].level + 1) / 2;
    if (hero_stats[owner][type].abilities & 0x80L) p->to_hit += (unit_list[n].level + 1) * 3 / 4;
    if (hero_stats[owner][type].abilities & 0x8000L) p->melee += unit_list[n].level + 1;
    if (hero_stats[owner][type].abilities & 0x10000L) p->melee += (unit_list[n].level + 1) * 3 / 2;
    if ((hero_stats[owner][type].abilities & 0x40000L) && p->ranged_attack_type / 10 == 3) p->range += unit_list[n].level + 1;
    if ((hero_stats[owner][type].abilities & 0x80000L) && p->ranged_attack_type / 10 == 3) p->range += (unit_list[n].level + 1) * 3 / 2;
    if (hero_stats[owner][type].caster > 0) {
        p->caster = (hero_stats[owner][type].caster + 1) * (unit_list[n].level + 1) * 5 / 2;
    } else {
        p->caster = 0;
    }
    if (hero_stats[owner][type].abilities & 0x8000000L) {
        p->to_hit = p->to_hit + 1;
        p->to_block = p->to_block + 1;
        p->resistance = p->resistance + 1;
        p->resistance_bonus = p->resistance_bonus + 1;
    }
}

void far FUN_8FF09(struct Battle_Unit far *p)
{
    int n;
    long flags;
    char flags2;
    int item;
    int i;
    int found;

    n = p->unit_idx;
    found = 0;
    if (combat_node_aura == 0 && p->race == 0x11) found = 1;
    else if (combat_node_aura == 2 && p->race == 0x12) found = 1;
    else if (combat_node_aura == 1 && p->race == 0x10) found = 1;
    if (found) {
        p->melee = p->melee + 2;
        p->melee_bonus = p->melee_bonus + 2;
        if (p->range > 0) {
            p->range = p->range + 2;
            p->range_bonus = p->range_bonus + 2;
        }
        p->resistance = p->resistance + 2;
        p->resistance_bonus = p->resistance_bonus + 2;
        p->defense = p->defense + 2;
        p->defense_bonus = p->defense_bonus + 2;
    }
    if (p->melee > 0 && p->race < 0x0F) {
        p->melee = p->melee + leadership_bonus[p->owner];
        p->melee_bonus = p->melee_bonus + leadership_bonus[p->owner];
    }
    if (p->range > 0 && p->race < 0x0F && p->ranged_attack_type / 10 != 3) {
        p->range = p->range + leadership_bonus[p->owner] / 2;
        p->range_bonus = p->range_bonus + leadership_bonus[p->owner] / 2;
    }
    if (p->melee > 0) {
        p->melee = p->melee + holy_bonus[p->owner];
        p->melee_bonus = p->melee_bonus + holy_bonus[p->owner];
    }
    p->resistance = p->resistance + resistance_to_all_bonus[p->owner];
    p->resistance_bonus = p->resistance_bonus + resistance_to_all_bonus[p->owner];
    p->defense = p->defense + holy_bonus[p->owner];
    p->defense_bonus = p->defense_bonus + holy_bonus[p->owner];
    if (unit_list[n].hero_idx > -1) {
        for (i = 0; i < 3; i++) {
            item = wizard_records[unit_list[n].owner].heroes[unit_list[n].hero_idx].items[i];
            if (item > -1 && (item_list[item].powers & 0x4000L)) p->combat_spells = p->combat_spells | 0x800;
        }
    }
    flags2 = unit_list[p->unit_idx].mutations;
    if ((combat_wide_enchantments[0x0E] == 1 && p->owner == combat_attacker) || (combat_wide_enchantments[0x0F] == 1 && p->owner == combat_defender)) {
        p->to_hit = p->to_hit + 1;
        p->to_block = p->to_block + 1;
        p->resistance = p->resistance + 1;
        p->resistance_bonus = p->resistance_bonus + 1;
        if (p->melee > 0) {
            p->melee = p->melee + 2;
            p->melee_bonus = p->melee_bonus + 2;
        }
        p->resistance = p->resistance + 2;
        p->resistance_bonus = p->resistance_bonus + 2;
        p->defense = p->defense + 2;
        p->defense_bonus = p->defense_bonus + 2;
    } else if ((combat_wide_enchantments[0x0C] == 1 && p->owner == combat_attacker) || (combat_wide_enchantments[0x0D] == 1 && p->owner == combat_defender)) {
        p->to_hit = p->to_hit + 1;
        p->to_block = p->to_block + 1;
        p->resistance = p->resistance + 1;
        p->resistance_bonus = p->resistance_bonus + 1;
    }
    if (p->race == 0x13) {
        if (combat_wide_enchantments[0] != 0 || combat_wide_enchantments[1] != 0) {
            if (p->melee > 0) {
                p->melee = p->melee + 1;
                p->melee_bonus = p->melee_bonus + 1;
            }
            if (p->range > 0) {
                p->range = p->range + 1;
                p->range_bonus = p->range_bonus + 1;
            }
            p->resistance = p->resistance + 1;
            p->resistance_bonus = p->resistance_bonus + 1;
            p->defense = p->defense + 1;
            p->defense_bonus = p->defense_bonus + 1;
        }
        if (combat_wide_enchantments[2] != 0 || combat_wide_enchantments[3] != 0) {
            p->melee = p->melee - 1;
            p->melee_penalty = p->melee_penalty + 1;
            p->range = p->range - 1;
            p->range_penalty = p->range_penalty + 1;
            p->resistance = p->resistance - 1;
            p->resistance_penalty = p->resistance_penalty + 1;
            p->defense = p->defense - 1;
            p->defense_penalty = p->defense_penalty + 1;
        }
    }
    if (p->race == 0x14) {
        if (combat_wide_enchantments[2] != 0 || combat_wide_enchantments[3] != 0) {
            if (p->melee > 0) {
                p->melee = p->melee + 1;
                p->melee_bonus = p->melee_bonus + 1;
            }
            if (p->range > 0) {
                p->range = p->range + 1;
                p->range_bonus = p->range_bonus + 1;
            }
            p->resistance = p->resistance + 1;
            p->resistance_bonus = p->resistance_bonus + 1;
            p->defense = p->defense + 1;
            p->defense_bonus = p->defense_bonus + 1;
        }
        if (combat_wide_enchantments[0] != 0 || combat_wide_enchantments[1] != 0) {
            p->melee = p->melee - 1;
            p->melee_penalty = p->melee_penalty + 1;
            p->range = p->range - 1;
            p->range_penalty = p->range_penalty + 1;
            p->resistance = p->resistance - 1;
            p->resistance_penalty = p->resistance_penalty + 1;
            p->defense = p->defense - 1;
            p->defense_penalty = p->defense_penalty + 1;
        }
    }
    flags = unit_list[p->unit_idx].enchantments | p->combat_enchantments;
    if (((combat_wide_enchantments[0x0A] != 0 && p->owner == combat_attacker) || (combat_wide_enchantments[0x0B] != 0 && p->owner != combat_attacker))
        && !(p->abilities & 1) && !(flags & 0x100000L)) {
        if (p->melee > 0) {
            p->melee = p->melee + 1;
            p->melee_bonus = p->melee_bonus + 1;
        }
        if (p->ranged_attack_type / 10 == 2 || p->ranged_attack_type == 100) {
            p->range = p->range + 1;
            p->range_bonus = p->range_bonus + 1;
        }
        if (p->weapon_quality == 0) p->weapon_quality = 1;
    }
    if ((combat_wide_enchantments[0x16] != 0 && p->owner == combat_attacker) || (combat_wide_enchantments[0x17] != 0 && p->owner != combat_attacker)) {
        p->combat_enchantments = p->combat_enchantments | 0x8000L;
    }
    if ((combat_wide_enchantments[4] != 0 || combat_wide_enchantments[5] != 0) && p->race != 0x12) p->to_hit = p->to_hit - 2;
    if ((combat_wide_enchantments[6] != 0 && p->owner != combat_attacker) || (combat_wide_enchantments[7] != 0 && p->owner == combat_attacker)) {
        p->melee = p->melee - 1;
        p->range = p->range - 1;
        p->resistance = p->resistance - 2;
        p->melee_penalty = p->melee_penalty + 1;
        p->range_penalty = p->range_penalty + 1;
        p->resistance_penalty = p->resistance_penalty + 2;
        p->defense = p->defense - 1;
        p->defense_penalty = p->defense_penalty + 1;
    }
    if (p->combat_spells & 0x400) {
        p->to_hit = p->to_hit - 1;
        p->resistance = p->resistance - 1;
        p->resistance_bonus = p->resistance_bonus + 1;
    }
    if (p->combat_spells & 1) {
        p->to_hit = p->to_hit - 2;
        p->defense = p->defense - 1;
        p->defense_penalty = p->defense_penalty + 1;
    }
    if (p->combat_spells & 0x20) {
        p->melee = p->melee - 2;
        p->melee_penalty = p->melee_penalty + 2;
        if (p->ranged_attack_type / 10 == 2 || p->ranged_attack_type / 10 == 100) {
            p->range = p->range - 2;
            p->range_penalty = p->range_penalty + 2;
        }
    }
    if (p->combat_spells & 8) {
        p->melee = p->melee - 5;
        p->range = p->range - 5;
        p->resistance = p->resistance - 5;
        p->defense = p->defense - 5;
        p->defense_penalty = p->defense_penalty + 5;
        p->melee_penalty = p->melee_penalty + 5;
        p->range_penalty = p->range_penalty + 5;
        p->resistance_penalty = p->resistance_penalty + 5;
    }
    flags = unit_list[p->unit_idx].enchantments;
    flags = (flags ^ p->combat_enchantments) & p->combat_enchantments;
    FUN_8F310(p, flags, flags2);
    if (p->combat_spells & 0x80) {
        p->melee_penalty = p->melee_penalty + (p->melee + 1) / 2;
        p->melee = p->melee - (p->melee + 1) / 2;
    }
    if (p->combat_spells & 0x100) {
        p->defense_penalty = p->defense_penalty + (p->defense + 1) / 2;
        p->defense = p->defense - (p->defense + 1) / 2;
    }
    if (p->combat_spells & 0x200) {
        p->resistance_penalty += p->resistance;
        p->resistance = 0;
    }
    if (p->combat_spells & 0x10) {
        if (p->melee > 1) {
            p->melee = 1;
            p->melee_penalty = p->melee - 1;
        }
        if (p->range > 1) {
            p->range = 1;
            p->range_penalty = p->range - 1;
        }
    }
    if (p->melee < 0) p->melee = 0;
    if (p->range < 0) p->range = 0;
    if (p->defense < 0) p->defense = 0;
    if ((p->combat_spells & 0x1000) && (p->movement_flags & 8)) p->movement_flags = p->movement_flags ^ 8;
    p->hit_points = FUN_8E850(p);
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

