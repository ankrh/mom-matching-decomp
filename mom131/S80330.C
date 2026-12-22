/*
 * FUN_80330: picks a target for a combat spell by its kind (spell_data f_15): the index of the best
 *   scoring battle_units record (or a spot in *x, *y for summons), 0x63 if no target is needed, else -1.
 * Pick_True_Light_Darkness_Target: True Light or Darkness for the computer: 0x63 (cast, no unit target) if any Life or
 *   Death creature is in the combat, else -1.
 * Pick_Healing_Target: Healing for the computer: the wizard's most wounded unit that is no Death creature,
 *   weighted by its melee and ranged strength, else -1.
 * FUN_814CD: returns the index of the battle_units record with f_35 != arg, f_34 zero, no 0x20 in f_18,
 *   no 0x40000000 in its combined flags, and Battle_Unit_Is_Visible true that scores highest
 *   (f_01 * f_03 * f_0D if f_02 / 10 is 2, else -10), else -1.
 * FUN_8162B: returns the index of the battle_units record with f_35 != arg, f_34 zero, f_0B below 0x0F,
 *   no 0x20 in f_18, no 0x40000000 in its combined flags, no 0x380 in f_22, Battle_Unit_Is_Visible true and
 *   Battle_Unit_Resistance below 10 that scores highest (((f_00 + f_01) * f_0D * (10 - that) + 9) / 10), else -1.
 * FUN_81810: returns the index of the battle_units record with f_35 != arg, f_34 zero, no 0x20 in f_18,
 *   no 0x40000000 in its combined flags, Battle_Unit_Is_Visible true and Battle_Unit_Resistance at most 10 that scores
 *   highest ((f_00 + f_01) * f_0D), else -1.
 * FUN_81987: returns the index of the battle_units record with f_34 zero that scores highest above 0,
 *   else -1: Battle_Unit_Rating plus bonuses for f_22 bits if f_35 == arg, or, if f_35 != arg and
 *   Battle_Unit_Is_Visible is true, for its combined flags and f_22 bits (some weighted by attacker_spell_realms).
 * FUN_81DBE: applies a combat spell to a unit by the spell's kind (spell_data f_15): damage, resisted
 *   curses, unit enchantments, combat-wide effects or summons, then refreshes the affected units.
 * Pick_Holy_Word_Target: Holy Word for the computer: looks for an enemy fantastic unit without the 0x4000
 *   enchantment; computes 0x63 if found but returns nothing (a bug of the original).
 */
#include "MOM.H"

int far FUN_80330(int spell, int arg, int *x, int *y)
{
    int best;
    int score;
    int result;
    int n;
    unsigned long flags;
    int modifier;
    int damage[3];
    register int i;

    best = -1;
    result = -1;
    switch (spell_data[spell].type) {
    case 4:
    case 22:
        for (i = 0; i < num_battle_units; i++) {
            damage[0] = 0;
            damage[1] = 0;
            damage[2] = 0;
            if (battle_units[i].immunities & 0x20) continue;
            if (spell == 0x7A && battle_units[i].race != 0x14 && battle_units[i].race != 0x12) continue;
            if (spell == 0x32 && (battle_units[i].immunities & 8)) continue;
            if (spell == 0xA7 && (battle_units[i].race == 0x14 || (battle_units[i].immunities & 0x40))) continue;
            flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((flags & 0x40000000L) != 0
                && (spell_data[spell].realm == 2 || spell_data[spell].realm == 4)) continue;
            if (battle_units[i].owner == arg) continue;
            if (battle_units[i].status != 0) continue;
            if (!Battle_Unit_Is_Visible(i)) continue;
            if (spell == 0xA7) {
                damage[1] = 13 - Battle_Unit_Resistance(battle_units[i], 4);
                if (damage[1] < 0) {
                    damage[1] = 0;
                }
            } else {
                FUN_87036(spell, i, damage, 0x19);
            }
            score = damage[0] + damage[1] + damage[2];
            if (score > 0) {
                score += 100 - battle_units[i].figures * battle_units[i].hit_points + battle_units[i].front_figure_damage;
            }
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    case 12:
    case 23:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == arg) continue;
            if (battle_units[i].status != 0) continue;
            if (battle_units[i].immunities & 0x20) continue;
            if ((battle_units[i].immunities & 2) && spell == 0x16) continue;
            if (spell == 0x86 && battle_units[i].race != 0x14 && battle_units[i].race != 0x12) continue;
            if (spell == 0x40 && battle_units[i].race < 0x0F) continue;
            flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((flags & 0x40000000L) != 0
                && (spell_data[spell].realm == 2 || spell_data[spell].realm == 4)) continue;
            if (Battle_Unit_Is_Visible(i)) {
                modifier = Spell_Resistance_Modifier(spell);
                n = Battle_Unit_Resistance(battle_units[i], spell_data[spell].realm);
                n += modifier;
                if (n >= 10) continue;
                score = spell == 0x70 ? Battle_Unit_Rating(i) : (Battle_Unit_Rating(i) * (10 - n) + 9) / 10;
                if (score > best) {
                    best = score;
                    result = i;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner != arg) continue;
            if (battle_units[i].status != 0) continue;
            flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((flags & spell_data[spell].f_20.l) != 0) continue;
            if (spell == 7 && (flags & 0x1000L) != 0) continue;
            if (spell == 2 && (flags & 0x400L) != 0) continue;
            if (spell == 0x29 && (flags & 0x20L) != 0) continue;
            if (spell == 0x38 && (battle_units[i].movement_flags & 8)) continue;
            if (spell == 0xB3) {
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
    case 15:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner != arg) continue;
            if (battle_units[i].status != 0) continue;
            if (battle_units[i].race >= 0x0F) continue;
            flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((flags & spell_data[spell].f_20.l) != 0) continue;
            if (spell == 0x82 && unit_list[battle_units[i].unit_idx].level > 2) continue;
            score = battle_units[i].figures * 10 + battle_units[i].melee;
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    case 13:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == arg) continue;
            if (battle_units[i].status != 0) continue;
            if (battle_units[i].combat_spells & spell_data[spell].f_20.w) continue;
            if (battle_units[i].immunities & 0x20) continue;
            if (spell_data[spell].realm == 1 && (battle_units[i].immunities & 8)) continue;
            if (spell_data[spell].realm == 4 && (battle_units[i].immunities & 0x40)) continue;
            flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((flags & 0x40000000L) != 0
                && (spell_data[spell].realm == 2 || spell_data[spell].realm == 4)) continue;
            if (spell == 0x49 && battle_units[i].race < 0x0F) continue;
            if (spell == 0x58 && battle_units[i].melee <= 1 && battle_units[i].range <= 1) continue;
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
    case 16:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].immunities & 0x20) continue;
            if ((battle_units[i].combat_spells & spell_data[spell].f_20.l) != 0) continue;
            if (spell_data[spell].realm == 1 && (battle_units[i].immunities & 8)) continue;
            flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((flags & 0x40000000L) != 0
                && (spell_data[spell].realm == 2 || spell_data[spell].realm == 4)) continue;
            if (battle_units[i].owner == arg) continue;
            if (battle_units[i].status != 0) continue;
            if (battle_units[i].race < 0x0F) {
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
    case 14:
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == arg) continue;
            if (battle_units[i].status != 0) continue;
            if (spell == 5) {
                if (battle_units[i].abilities & 0x800) continue;
                if (battle_units[i].web_hit_points > 0) continue;
            } else {
                if ((battle_units[i].combat_spells & spell_data[spell].f_20.l) != 0) continue;
                if (battle_units[i].immunities & 0x20) continue;
                if (spell_data[spell].realm == 1 && (battle_units[i].immunities & 8)) continue;
            }
            flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
            if ((flags & 0x40000000L) != 0
                && (spell_data[spell].realm == 2 || spell_data[spell].realm == 4)) continue;
            if (!Battle_Unit_Is_Visible(i)) continue;
            score = Battle_Unit_Rating(i);
            if (spell == 5 && (battle_units[i].movement_flags & 8)) {
                score += 2000;
            }
            if (score > best) {
                best = score;
                result = i;
            }
        }
        break;
    case 10:
    case 21:
        if (arg == combat_attacker) {
            n = 0;
        } else {
            n = 1;
        }
        if (combat_wide_enchantments[spell_data[spell].f_20.w + n] > 0) {
            return -1;
        }
        if (spell == 0x80 || spell == 0xA9) {
            result = Pick_True_Light_Darkness_Target(spell);
        } else if (spell == 0x96) {
            result = Pick_Holy_Word_Target(arg);
        } else {
            result = 0x63;
        }
        break;
    case 5:
        if (spell == 0x7D) {
            result = Pick_Healing_Target(arg);
        }
        if (spell == 0x95) {
            result = Pick_Healing_Target(arg);
            if (result > -1) {
                result = 0x63;
            }
        }
        if (spell == 0x51) {
            result = FUN_814CD(arg);
        }
        if (spell == 0x59) {
            result = FUN_8162B(arg);
        }
        if (spell == 1) {
            result = Pick_Earth_To_Mud_Target(arg, x, y);
        }
        if (spell == 0x52) {
            result = Pick_Disrupt_Target(arg, x, y);
        }
        if (spell == 0xCD) {
            result = FUN_85606(arg);
        }
        if (spell == 0x0B) {
            result = FUN_8528D(arg, x, y);
        }
        if (spell == 0x89) {
            result = 0x63;
            *x = 0;
            *y = 0;
        }
        break;
    case 18:
        result = FUN_81987(arg);
        break;
    case 0:
        if (unit_count != 1000) {
            n = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].owner == arg && battle_units[i].status == 0) {
                    n++;
                }
            }
            if (n < 9 && num_battle_units < 36) {
                n = 0;
                do {
                    if (arg == combat_attacker) {
                        *x = 14 - FUN_0FFA8(3);
                    } else {
                        *x = FUN_0FFA8(3) + 7;
                    }
                    *y = FUN_0FFA8(3) + 8;
                    n++;
                } while (combat_grid[*y][*x] >= 0 && n < 200);
                result = 0x63;
            }
        }
        break;
    case 19:
        result = 0x63;
        break;
    default:
        break;
    }
    return result;
}
/* The computer's target for True Light (spell 0x80) or Darkness: 0x63, cast with no unit target,
   if any live battle unit is a Life (race 19) or Death (race 20) creature, else -1. */
int far Pick_True_Light_Darkness_Target(int spell)
{
    int is_true_light;  /* set but never used, in the original too */
    int i;
    int result;

    result = -1;
    if (spell == 0x80) {
        is_true_light = 1;
    } else {
        is_true_light = 0;
    }
    for (i = 0; i < num_battle_units; i++) {
        if ((battle_units[i].race == 0x13 || battle_units[i].race == 0x14) && battle_units[i].status == 0) {
            result = 0x63;
        }
    }
    return result;
}

/* The computer's target for Healing (and test for Mass Healing): the battle unit of wizard owner,
   not a Death creature, with the most damage times its melee plus ranged strength, else -1. */
int far Pick_Healing_Target(int owner)
{
    int i;
    int score;
    int best;
    int result;

    best = 0;
    result = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != owner) continue;
        if (battle_units[i].status != 0) continue;
        if (battle_units[i].race == 0x14) continue;
        score = (battle_units[i].max_figures - battle_units[i].figures) * battle_units[i].hit_points + battle_units[i].front_figure_damage;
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

int far FUN_814CD(int arg)
{
    int best;
    int result;
    unsigned long flags;
    int i;
    int score;

    result = -1;
    best = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].immunities & 0x20) continue;
        flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if ((flags & 0x40000000L) != 0) continue;
        if (battle_units[i].owner == arg) continue;
        if (battle_units[i].status == 0) {
            if (!Battle_Unit_Is_Visible(i)) continue;
            if (battle_units[i].ranged_attack_type / 10 == 2) {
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

int far FUN_8162B(int arg)
{
    int score;
    int best;
    int result;
    unsigned long flags;
    register int i;
    register int penalty;

    result = -1;
    best = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].immunities & 0x20) continue;
        flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if ((flags & 0x40000000L) != 0) continue;
        if ((battle_units[i].combat_spells & 0x80) || (battle_units[i].combat_spells & 0x100) || (battle_units[i].combat_spells & 0x200)) continue;
        if (battle_units[i].owner == arg) continue;
        if (battle_units[i].status != 0) continue;
        if (battle_units[i].race >= 0x0F) continue;
        if (!Battle_Unit_Is_Visible(i)) continue;
        penalty = Battle_Unit_Resistance(battle_units[i], spell_data[89].realm);
        if (penalty >= 10) continue;
        score = ((battle_units[i].melee + battle_units[i].range) * battle_units[i].figures * (10 - penalty) + 9) / 10;
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

int far FUN_81810(int arg)
{
    unsigned long flags;
    int penalty;
    int best;
    int result;
    register int i;
    register int score;

    result = -1;
    best = -1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].immunities & 0x20) continue;
        flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if ((flags & 0x40000000L) != 0) continue;
        if (battle_units[i].owner == arg) continue;
        if (battle_units[i].status != 0) continue;
        if (!Battle_Unit_Is_Visible(i)) continue;
        penalty = Battle_Unit_Resistance(battle_units[i], spell_data[112].realm);
        if (penalty > 10) continue;
        score = (battle_units[i].melee + battle_units[i].range) * battle_units[i].figures;
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

int far FUN_81987(int arg)
{
    int result;
    int best;
    long flags;
    int *own_list;
    int *foe_list;
    int foe;
    int own;
    int count;
    register int score;
    register int i;

    best = 0;
    result = -1;
    if (arg == combat_attacker) {
        own = defender_spell_realms;
        own_list = defender_realm_strength;
        foe = attacker_spell_realms;
        foe_list = attacker_realm_strength;
    } else {
        foe = attacker_spell_realms;
        foe_list = attacker_realm_strength;
        own = defender_spell_realms;
        own_list = defender_realm_strength;
    }
    count = g_9294;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        flags = battle_units[i].combat_enchantments | unit_list[battle_units[i].unit_idx].enchantments;
        if (battle_units[i].status == 0 && battle_units[i].owner == arg && (battle_units[i].combat_spells & 0x87FF)) {
            score = Battle_Unit_Rating(i);
            if (battle_units[i].combat_spells & 0x1) score += 20;
            if ((battle_units[i].combat_spells & 0x2) && battle_units[i].confusion != 2) score += 30;
            if (battle_units[i].combat_spells & 0x8) score += 40;
            if (battle_units[i].combat_spells & 0x10) score += 10;
            if (battle_units[i].combat_spells & 0x20) score += 10;
            if (battle_units[i].combat_spells & 0x40) score += 40;
            if (battle_units[i].combat_spells & 0x80) score += 15;
            if (battle_units[i].combat_spells & 0x100) score += 10;
            if (battle_units[i].combat_spells & 0x200) score += 10;
            if (battle_units[i].combat_spells & 0x400) score += 10;
        }
        if (battle_units[i].status == 0 && battle_units[i].owner != arg) {
            if (flags > 0 || (battle_units[i].combat_spells & 0x6800)
                || ((battle_units[i].combat_spells & 0x2) && battle_units[i].confusion == 2)) {
                if (!Battle_Unit_Is_Visible(i)) continue;
                score = Battle_Unit_Rating(i);
                if (flags & 0x1L) score += 20;
                if ((battle_units[i].combat_spells & 0x2) && battle_units[i].confusion != 2) score += 30;
                if (flags & 0x2L) score += 10;
                if (flags & 0x8L) score += 10;
                if (flags & 0x20L) score += 10;
                if ((flags & 0x400L) && ((foe & 2) || (foe & 0))) score += 20;
                if (flags & 0x800L) score += 10;
                if (flags & 0x1000L) score += 20;
                if (flags & 0x4000L) score -= 10;
                if (flags & 0x8000L) score += 10;
                if (flags & 0x80000L) score += 25;
                if ((flags & 0x400000L) && (foe & 1)) score += 30;
                if (flags & 0x4000000L) score += 30;
                if ((flags & 0x40000000L) && ((foe & 2) || (foe & 8))) score += 30;
                if (flags & 0x80000000L) score += 40;
                if (battle_units[i].combat_spells & 0x2000) score += 70;
                if (battle_units[i].combat_spells & 0x4000) score += 70;
            }
        }
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

void far FUN_81DBE(register int spell, register int unit, int caster, int x, int y,
                   int strength, int arg_12)
{
    int resisted;
    int i;
    int owner;
    int count;
    int modifier;
    long flags;
    int damage[3];
    int value;
    int same;

    owner = caster >= 20 ? caster - 20 : battle_units[caster].owner;
    flags = unit_list[battle_units[unit].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
    modifier = Spell_Resistance_Modifier(spell);
    if (caster < 19 && unit_list[battle_units[caster].unit_idx].hero_idx > -1) {
        for (i = 0; i < 3; i++) {
            if (wizard_records[owner].heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[i] > -1) {
                modifier -= item_list[wizard_records[owner].heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[i]].spell_save;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        damage[i] = 0;
    }
    switch (spell_data[spell].type) {
    case 4:
        FUN_AAE11(x, y, spell, owner, arg_12, caster);
        FUN_87036(spell, unit, damage, 0);
apply:
        Apply_Battle_Unit_Damage(unit, damage);
        Set_Draw_To_Back_Page();
        FUN_767A0();
        FUN_06DC3();
        break;
    case 22:
        FUN_AAE11(x, y, spell, owner, arg_12, caster);
        if (spell == 0xA7) {
            FUN_AE597(unit, damage, caster, strength);
        }
        if (spell == 0x53 || spell == 0x0D || spell == 0x5B) {
            value = spell_data[spell].f_20.b;
            if (strength > 0) {
                value += strength - spell_data[spell].cost;
            }
            FUN_87036(spell, unit, damage, value);
        }
        if (spell == 0x32) {
            value = spell_data[spell].f_20.b;
            if (strength > 0) {
                value += (strength - spell_data[spell].cost) / 2;
            }
            FUN_87036(spell, unit, damage, value);
        }
        if (spell == 0x60) {
            value = spell_data[spell].f_20.b;
            if (strength > 0) {
                value += (strength - spell_data[spell].cost) / 3;
            }
            FUN_87036(spell, unit, damage, value);
        }
        goto apply;
    case 12:
    case 23:
        if ((spell == 0x40 || spell == 0x86) && (flags & 0x4000L)) {
        } else {
            FUN_AAE11(x, y, spell, owner, arg_12, caster);
            if (spell == 0x70) {
                if (Battle_Unit_Resistance(battle_units[unit], 2) + modifier < 10) {
                    damage[2] = 200;
                    Apply_Battle_Unit_Damage(unit, damage);
                }
            } else {
                if (spell == 0x86 && (unit_list[battle_units[unit].unit_idx].mutations & 0x20)) {
                    modifier -= 5;
                }
                if (spell == 0x40) {
                    modifier -= (strength - spell_data[0x40].cost) / 15;
                }
                if (spell == 0x16 && (battle_units[unit].immunities & 2)) {
                } else {
                    count = battle_units[unit].figures;
                    for (i = 0; i < count; i++) {
                        resisted = FUN_98FCB(battle_units[unit], modifier, spell_data[spell].realm);
                        if (resisted > 0) {
                            damage[2] = battle_units[unit].hit_points;
                            Apply_Battle_Unit_Damage(unit, damage);
                        }
                    }
                }
            }
            Set_Draw_To_Back_Page();
            FUN_767A0();
            FUN_06DC3();
        }
        break;
    case 13:
    case 16:
        FUN_AAE11(x, y, spell, owner, arg_12, caster);
        resisted = FUN_98FCB(battle_units[unit], modifier, spell_data[spell].realm);
        if (resisted > 0) {
            battle_units[unit].combat_spells = battle_units[unit].combat_spells | spell_data[spell].f_20.w;
            if (spell == 0xAC || spell == 0x49) {
                if (battle_units[unit].owner == combat_attacker) {
                    battle_units[unit].owner = combat_defender;
                } else {
                    battle_units[unit].owner = combat_attacker;
                }
                if (battle_units[unit].owner == 0) {
                    battle_units[unit].action = 0;
                }
            }
            if (spell == 0xA5) {
                battle_units[unit].action = 4;
                battle_units[unit].moves = 0;
            }
            Set_Draw_To_Back_Page();
            FUN_767A0();
            FUN_06DC3();
            value = Calculate_Battle_Unit_Movement(unit);
            same = 0;
            if (battle_units[unit].moves == value) {
                same = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (same == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        } else {
            Set_Draw_To_Back_Page();
            FUN_767A0();
            FUN_06DC3();
        }
        break;
    case 14:
        if ((!(battle_units[unit].immunities & 0x20) || spell == 5)
            && ((spell_data[spell].realm != 2 && spell_data[spell].realm != 4) || !(flags & 0x40000000L))
            && (spell_data[spell].realm != 1 || !(battle_units[unit].immunities & 8))) {
            FUN_AAE11(x, y, spell, owner, arg_12, caster);
            battle_units[unit].combat_spells = battle_units[unit].combat_spells | spell_data[spell].f_20.w;
            if (spell == 5) {
                battle_units[unit].web_hit_points = 12;
                battle_units[unit].action = 4;
                battle_units[unit].moves = 0;
            }
            Set_Draw_To_Back_Page();
            FUN_767A0();
            FUN_06DC3();
            value = Calculate_Battle_Unit_Movement(unit);
            same = 0;
            if (battle_units[unit].moves == value) {
                same = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (same == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        } else {
            Set_Draw_To_Back_Page();
            FUN_767A0();
            FUN_06DC3();
        }
        break;
    case 1:
    case 15:
        FUN_AAE11(x, y, spell, owner, arg_12, caster);
        if (spell == 0x46) {
            battle_units[unit].combat_spells = battle_units[unit].combat_spells | 0x800;
        } else {
            battle_units[unit].combat_enchantments = battle_units[unit].combat_enchantments | spell_data[spell].f_20.l;
        }
        Set_Draw_To_Back_Page();
        FUN_767A0();
        FUN_06DC3();
        value = Calculate_Battle_Unit_Movement(unit);
        same = 0;
        if (battle_units[unit].moves == value) {
            same = 1;
        } else {
            value = battle_units[unit].moves;
        }
        Calculate_Battle_Unit_Stats(&battle_units[unit]);
        Apply_Combat_Effects(&battle_units[unit]);
        same = 0;
        if (same == 1) {
            battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
        } else {
            battle_units[unit].moves = value;
        }
        break;
    case 10:
    case 21:
        FUN_AAE11(x, y, spell, owner, arg_12, caster);
        if (spell != 0x6D && spell != 0x96 && spell != 0xC2 && spell != 0x73 && spell != 0x95) {
            resisted = spell_data[spell].f_20.w;
            if (owner != combat_attacker) {
                resisted++;
            }
            if (spell == 0x30) {
                combat_wide_enchantments[resisted] = strength;
            } else {
                combat_wide_enchantments[resisted] = 1;
            }
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status != 0) continue;
                same = 0;
                value = Calculate_Battle_Unit_Movement(i);
                if (battle_units[i].moves == value) {
                    same = 1;
                } else {
                    value = battle_units[i].moves;
                }
                Calculate_Battle_Unit_Stats(&battle_units[i]);
                Apply_Combat_Effects(&battle_units[i]);
                if (same == 1) {
                    battle_units[i].moves = Calculate_Battle_Unit_Movement(i);
                } else {
                    battle_units[i].moves = value;
                }
            }
        }
        break;
    case 19:
        FUN_AAE11(x, y, spell, owner, arg_12, caster);
        screen_transition = 3;
        Set_Draw_To_Back_Page();
        FUN_767A0();
        FUN_06DC3();
        screen_transition = 0;
        if (caster > 19 && wizard_records[caster - 20].runemaster > 0) {
            strength *= 2;
        }
        if (spell == 0x34) {
            strength *= 3;
        }
        FUN_A90F0(caster, strength);
        for (i = 0; i < num_battle_units; i++) {
            same = 0;
            if (battle_units[i].status != 0) continue;
            value = Calculate_Battle_Unit_Movement(i);
            if (battle_units[i].moves == value) {
                same = 1;
            } else {
                value = battle_units[i].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[i]);
            Apply_Combat_Effects(&battle_units[i]);
            if (same == 1) {
                battle_units[i].moves = Calculate_Battle_Unit_Movement(i);
            } else {
                battle_units[i].moves = value;
            }
        }
        break;
    case 18:
        FUN_AAE11(x, y, spell, owner, arg_12, caster);
        screen_transition = 3;
        Set_Draw_To_Back_Page();
        FUN_767A0();
        FUN_06DC3();
        screen_transition = 0;
        if (caster > 19 && wizard_records[caster - 20].runemaster > 0) {
            strength *= 2;
        }
        if (spell == 0x2A) {
            strength *= 3;
        }
        modifier = 0;
        FUN_A9746(x, y, caster, strength, &modifier);
        value = Calculate_Battle_Unit_Movement(unit);
        same = 0;
        if (battle_units[unit].moves == value) {
            same = 1;
        } else {
            value = battle_units[unit].moves;
        }
        Calculate_Battle_Unit_Stats(&battle_units[unit]);
        Apply_Combat_Effects(&battle_units[unit]);
        if (same == 1) {
            battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
        } else {
            battle_units[unit].moves = value;
        }
        break;
    case 2:
        FUN_AE656(spell, caster);
        break;
    case 5:
        if (spell != 3 && spell != 0x89 && spell != 0xC3) {
            FUN_AAE11(x, y, spell, owner, arg_12, caster);
        }
        if (spell == 3) {
            FUN_AE656(3, caster);
        }
        if (spell == 0x51) {
            battle_units[unit].ammo = 0;
            battle_units[unit].ranged_attack_type = -1;
            value = Calculate_Battle_Unit_Movement(unit);
            same = 0;
            if (battle_units[unit].moves == value) {
                same = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (same == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        }
        if (spell == 0x7D) {
            FUN_7FCBA(unit, 5, 0);
        }
        if (spell == 0x49) {
            resisted = FUN_98FCB(battle_units[unit], modifier, spell_data[spell].realm);
            if (resisted > 0) {
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | 0x2000;
                if (battle_units[unit].owner == combat_attacker) {
                    battle_units[unit].owner = combat_defender;
                } else {
                    battle_units[unit].owner = combat_attacker;
                }
            }
        }
        if (spell == 0x59) {
            resisted = FUN_98FCB(battle_units[unit], modifier, spell_data[spell].realm);
            if (resisted > 0) {
                FUN_AE020(unit);
            }
            value = Calculate_Battle_Unit_Movement(unit);
            same = 0;
            if (battle_units[unit].moves == value) {
                same = 1;
            } else {
                value = battle_units[unit].moves;
            }
            Calculate_Battle_Unit_Stats(&battle_units[unit]);
            Apply_Combat_Effects(&battle_units[unit]);
            if (same == 1) {
                battle_units[unit].moves = Calculate_Battle_Unit_Movement(unit);
            } else {
                battle_units[unit].moves = value;
            }
        }
        if (spell == 0xCD || spell == 0x2F) {
            battle_units[unit].status = 1;
        }
        if (spell == 0x69) {
            Add_Vortex(owner, x, y);
        }
        if (spell == 1) {
            Apply_Earth_To_Mud(x, y);
        }
        if (spell == 0x0B) {
            FUN_AA5F3(x, y);
        }
        if (spell == 0x52) {
            combat_map->wall_sections[y - 10][x - 5] = 2;
        }
        if (spell == 0x89) {
            FUN_AB04D(owner, caster, x, y);
        }
        if (spell == 0xC3) {
            FUN_AB474(owner, caster);
        }
        break;
    case 0:
        count = ((int (far *)(int, int, int, int, int, int))FUN_97B30)(
            spell_data[spell].f_20.w, owner, 0, 0, 9, 2000);
        if (count == 1) {
            FUN_75BE4(owner, unit_count - 1, x, y);
            FUN_AF380(num_battle_units - 1, x, y, spell, caster);
        }
        break;
    }
    FUN_767A0();
    FUN_06DC3();
}

/* The computer's test for Holy Word: looks for a fantastic unit not of wizard owner and without
   the 0x4000 enchantment. It tests status > 0, not == 0, and returns nothing, both as in the original. */
int far Pick_Holy_Word_Target(int owner)
{
    int i;
    int found;  /* 0x63 when one is found, but never returned */

    found = 0;
    for (i = 0; i < num_battle_units && found == 0; i++) {
        if (battle_units[i].status > 0 && battle_units[i].owner != owner && battle_units[i].race >= 0x0F
            && (battle_units[i].combat_enchantments & 0x4000L) == 0
            && (unit_list[battle_units[i].unit_idx].enchantments & 0x4000L) == 0) {
            found = 0x63;
        }
    }
}

