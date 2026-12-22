/* FUN_98F60: rolls n d10 and counts the rolls that reach 8 - t or come up 10.
   FUN_98F9D: rolls n d10 and counts the rolls that reach 8 - t.
   FUN_98FCB: rolls a d10 against unit u's FUN_9900D value for case b plus a; returns by how much
   the roll exceeds it, else 0.
   FUN_9900D: unit u's base value f_06 plus bonuses from its ability flags and type for case p.
   FUN_99150: the attack flags of unit a's ranged (f > 0) or melee attack, from its abilities and
   ranged attack type.
   FUN_99292: resolves an exchange between battle units a and b (e 1 ranged, else melee with b's
   first strike and counterattack), summing damage dealt to b in c[0..2] and to a in d[0..2].
   FUN_999C9: resolves n attacks of battle unit a on unit b (mode 0 melee, > 0 ranged), rolling
   hits against defense plus the attack's special effects, and adds the damage to out[0..2].
   FUN_9A587: unit a's defense f_05 plus ability bonuses against an attack with flags c of kind e,
   halved when d & 1; 0 when c has 8 and f_18 lacks it, 50 when an ability makes it immune.
   FUN_9A79E: the attack kind of attack type a (-1 for an unknown type); for a 0 it comes from
   unit b's f_0B: -1 below 15, 5 at 15, f_0B - 16 above it.
   FUN_9A8AB: sets the combat_wide_enchantments flags, then fills the per-player tables holy_bonus, resistance_to_all_bonus and leadership_bonus
   from each battle unit's f_15 and f_1A bits and its type's f_0C ability bonuses (a 1 adds 3 to
   combat_defender's units' f_05), and adds holy_bonus into resistance_to_all_bonus.
   FUN_9AD04: battle unit a attacks unit b, or the tile (x, y) when b is 99, and pays the attack's
   cost.
   FUN_9B50C: the distance between battle units a and b, the larger of |dx| and |dy| (f_44, f_46).
   FUN_9B590: scores unit b as a melee (f 0) or ranged (f 1) target for unit a.
   FUN_9BB03: 1 when battle unit a's ranged attack type f_02 is between 1 and 99, else 0.
   FUN_9BB3E: when unit a has the 0x20 f_1A bit or the 8 ability flag and unit b lacks the 0x40
   f_18 bit, calls FUN_98FCB(b, 0, 4) f_0D times and counts the positive results, else 0. */
#include "MOM.H"

int far FUN_98F60(int n, int t)
{
    int i, count, r;

    count = 0;
    for (i = 0; i < n; i++) {
        r = FUN_0FFA8(10);
        if (8 - t <= r || r == 10)
            count++;
    }
    return count;
}
int far FUN_98F9D(int n, int t)
{
    int i, count;

    count = 0;
    for (i = 0; i < n; i++) {
        if (FUN_0FFA8(10) >= 8 - t)
            count++;
    }
    return count;
}
int far FUN_98FCB(struct Battle_Unit u, int a, int b)
{
    int r, v;

    v = FUN_9900D(u, b) + a;
    r = FUN_0FFA8(10);
    if (r > v)
        return r - v;
    else
        return 0;
}

int far FUN_9900D(struct Battle_Unit u, int p)
{
    int r, t;
    long flags;

    flags = unit_list[u.unit_idx].enchantments | u.combat_enchantments | u.item_enchantments;
    r = u.resistance;
    t = u.unit_idx;
    if (unit_list[t].hero_idx > -1 &&
        (hero_stats[unit_list[t].owner][unit_list[t].unit_type].abilities & 0x10000000L))
        r += 30;
    if ((u.immunities & 0x20) && p >= 0)
        r += 30;
    if ((flags & 0x40000000L) && (p == 2 || p == 4))
        r += 30;
    if (p == 2 || p == 0) {
        if (flags & 0x400)
            r += 10;
        else if (flags & 0x200)
            r += 3;
    }
    if ((flags & 0x02000000L) && (p == 2 || p == 4))
        r += 3;
    if ((flags & 0x40000L) && p >= 0)
        r += 5;
    return r;
}
int far FUN_99150(int a, int f)
{
    int flags;

    flags = 0;
    if ((battle_units[a].attack_flags & 0x40) > 0)
        flags = flags | 8;
    if (f > 0) {
        if ((battle_units[a].ranged_attack_flags & 0x40) > 0)
            flags = flags | 8;
        if (battle_units[a].ranged_attack_type / 10 == 2)
            flags = flags | 4;
        if (battle_units[a].ranged_attack_type == 101)
            flags = flags | 1;
        if (battle_units[a].ranged_attack_type / 10 == 3)
            flags = flags | 0x20;
        if ((battle_units[a].ranged_attack_type / 10 < 3 || battle_units[a].ranged_attack_type / 10 == 100) && battle_units[a].weapon_quality == 0)
            flags = flags | 0x100;
    } else {
        if (battle_units[a].weapon_quality == 0)
            flags = flags | 0x100;
        if ((battle_units[a].melee_attack_flags & 0x40) > 0)
            flags = flags | 8;
    }
    return flags;
}
void far FUN_99292(int a, int b, int *c, int *d, int e, int f)
{
    int i;
    int arr[3];
    int total, n, r1, v, sum, flag;

    v = 0;
    for (i = 0; i < 3; i++) {
        c[i] = 0;
        d[i] = 0;
    }
    sum = 0;
    r1 = FUN_876C0(a, b);
    if (e == 1) {
        if (battle_units[a].range > 0 && r1 == 0) {
            FUN_999C9(a, battle_units[a].figures, b, 2, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
            if (battle_units[a].combat_spells & 0x800) {
                flag = 0;
                if (battle_units[i].ranged_attack_type / 10 == 3 || (battle_units[a].immunities & 0x6000)) {
                    if (battle_units[a].mana > 6) {
                        battle_units[a].mana = battle_units[a].mana - 3;
                        flag = 1;
                    }
                } else if (battle_units[a].ammo > 1) {
                    flag = 1;
                    battle_units[a].ammo = battle_units[a].ammo - 1;
                }
                if (flag == 1) {
                    FUN_999C9(a, battle_units[a].figures, b, 2, arr, 0, f);
                    for (i = 0; i < 3; i++)
                        c[i] += arr[i];
                }
            }
        } else {
            for (i = 0; i < 3; i++)
                c[i] += -5;
        }
    } else {
        if (battle_units[a].ranged_attack_type >= 100) {
            FUN_999C9(a, battle_units[a].figures, b, 1, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
            if ((battle_units[a].combat_spells & 0x800) && battle_units[a].ranged_attack_type < 0x67) {
                FUN_999C9(a, battle_units[a].figures, b, 1, arr, 0, f);
                for (i = 0; i < 3; i++)
                    c[i] += arr[i];
            }
        }
        if (!(battle_units[b].combat_spells & 0x40) && battle_units[b].ranged_attack_type >= 0x67) {
            total = 0;
            for (i = 0; i < 3; i++)
                total += c[i];
            total += battle_units[b].front_figure_damage;
            if (total > 0)
                n = battle_units[b].figures - total / battle_units[b].hit_points;
            else
                n = battle_units[b].figures;
            FUN_999C9(b, n, a, 1, arr, 1, f);
            for (i = 0; i < 3; i++) {
                d[i] += arr[i];
                sum += arr[i];
            }
        }
        if (f)
            FUN_9EDAA(a);
        if (battle_units[a].status != 0)
            return;
        if ((battle_units[a].attack_flags & 2) && !(battle_units[b].abilities & 0x8000)) {
            if (f == 1)
                v = FUN_9BB3E(a, b);
            for (i = 0; i < 3; i++)
                v += d[i] / battle_units[a].hit_points;
            FUN_999C9(a, battle_units[a].figures - v, b, 0, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
        }
        if (!(battle_units[b].combat_spells & 0x40)) {
            total = 0;
            for (i = 0; i < 3; i++)
                total += c[i];
            total += battle_units[b].front_figure_damage;
            if (total > 0)
                n = battle_units[b].figures - total / battle_units[b].hit_points;
            else
                n = battle_units[b].figures;
            if (f == 1)
                n -= FUN_9BB3E(a, b);
            if (n > 0) {
                FUN_999C9(b, n, a, 0, arr, 1, f);
                for (i = 0; i < 3; i++)
                    d[i] += arr[i];
                if (battle_units[b].combat_spells & 0x800) {
                    FUN_999C9(b, n, a, 0, arr, 1, f);
                    for (i = 0; i < 3; i++)
                        d[i] += arr[i];
                }
            }
        }
        if (!(battle_units[a].attack_flags & 2) || (battle_units[b].abilities & 0x8000)) {
            if (f == 1)
                v = FUN_9BB3E(a, b);
            sum += battle_units[a].front_figure_damage;
            v += sum / battle_units[a].hit_points;
            FUN_999C9(a, battle_units[a].figures - v, b, 0, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
        }
        if (battle_units[a].combat_spells & 0x800) {
            FUN_999C9(a, battle_units[a].figures - v, b, 0, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
        }
    }
}

int far FUN_999C9(int a, int n, int b, int mode, int *out, int f, int g)
{
    int i, j, k, dmg, va, def, atype, kind, str, aflags, aflags2, aflags3, tohit, v1c;
    int tohitdef, total, carry;
    int arr[3];
    long flags;
    int t;

    carry = battle_units[b].front_figure_damage;
    flags = unit_list[battle_units[b].unit_idx].enchantments | battle_units[b].combat_enchantments | battle_units[b].item_enchantments;
    v1c = 0;
    str = 0;
    dmg = 0;
    tohit = battle_units[a].to_hit;
    for (i = 0; i < 3; i++)
        out[i] = 0;
    if (n <= 0)
        return 0;
    aflags = battle_units[a].attack_flags;
    tohitdef = battle_units[b].to_block;
    aflags3 = FUN_99150(a, mode);
    if (mode > 0) {
        aflags = aflags | battle_units[a].ranged_attack_flags;
        aflags2 = battle_units[a].ranged_attack_flags;
        str = battle_units[a].range;
        kind = FUN_9A79E(battle_units[a].ranged_attack_type, a);
        atype = battle_units[a].ranged_attack_type;
        if (atype == 0x66)
            aflags = aflags | 1;
        if (atype == 0x68)
            aflags = aflags | 0x10;
        if (mode == 2) {
            if (FUN_9BB03(a)) {
                tohit += battle_units[a].ranged_to_hit;
                if (battle_units[a].ranged_attack_type / 10 != 3) {
                    va = FUN_9B50C(a, b) / 3;
                    if ((battle_units[a].abilities & 0x100) && va > 0)
                        va = 1;
                    tohit -= va;
                }
            } else
                str = 0;
        }
    } else {
        aflags = aflags | battle_units[a].melee_attack_flags;
        aflags2 = battle_units[a].melee_attack_flags;
        tohit = tohit + (battle_units[a].melee_to_hit - battle_units[b].to_block);
        str = battle_units[a].melee;
        kind = FUN_9A79E(0, a);
        atype = 0;
    }
    for (i = 0; i < 3; i++)
        arr[i] = 0;
    if (((flags & 0x8000L) || (battle_units[b].abilities & 0x40)) && !(battle_units[a].immunities & 8))
        tohit--;
    if (f == 1)
        tohit -= battle_units[a].times_attacked / 2;
    if ((battle_units[b].movement_flags & 8) && mode == 0 && (battle_units[a].movement_flags & 8) == 0 && f != 1 &&
        battle_units[a].ranged_attack_type < 100)
        return;
    if (!(battle_units[b].immunities & 0x20)) {
        if (battle_units[a].spell_abilities & 8)
            FUN_87036(0x60, b, arr, 4);
        if ((atype == 0x67 || atype == 0x68) && !(battle_units[b].immunities & 2)) {
            for (i = 0; i < battle_units[b].figures; i++) {
                if (FUN_98FCB(battle_units[b], -abs(battle_units[a].ability_strength), 0) > 0)
                    arr[2] += battle_units[b].hit_points;
            }
        }
        if ((atype == 0x68 || atype == 0x69) && !(battle_units[b].immunities & 0x40)) {
            for (i = 0; i < battle_units[b].figures; i++) {
                if (FUN_98FCB(battle_units[b], -abs(battle_units[a].ability_strength), 4) > 0)
                    arr[0] += battle_units[b].hit_points;
            }
        }
    }
    if (battle_units[b].combat_spells & 0x40)
        aflags = aflags | 0x10;
    if (str <= 0)
        return;
    def = FUN_9A587(b, atype, aflags3, aflags, kind);
    if (aflags & 0x4000)
        tohitdef--;
    if (FUN_9EFE3(b) == 1 && FUN_9EFE3(a) == 0 && combat_map->city_walls != 0) {
        if (FUN_9F046(battle_units[b].x, battle_units[b].y))
            def += 3;
        else
            def++;
    }
    for (i = 0; i < n; i++) {
        if (!(battle_units[b].immunities & 0x20)) {
            if ((aflags & 0x800) && (battle_units[b].race == 0x12 || battle_units[b].race == 0x14)) {
                t = -4;
                if (unit_list[battle_units[b].unit_idx].mutations & 0x20)
                    t -= 5;
                if (FUN_98FCB(battle_units[b], t, 3) > 0)
                    arr[2] += battle_units[b].hit_points;
            }
            if ((aflags & 0x80) && !(battle_units[b].immunities & 2)) {
                t = -abs(battle_units[a].ability_strength);
                if (aflags2 & 0x80)
                    t--;
                if (FUN_98FCB(battle_units[b], t, 0) > 0)
                    arr[2] += battle_units[b].hit_points;
            }
            if ((aflags & 0x200) && !(battle_units[b].immunities & 0x40)) {
                t = -abs(battle_units[a].ability_strength);
                if (aflags2 & 0x200)
                    t -= 3;
                if (FUN_98FCB(battle_units[b], t, 4) > 0)
                    arr[0] += battle_units[b].hit_points;
            }
            if ((aflags & 8) && !(battle_units[b].immunities & 0x40)) {
                t = -abs(battle_units[a].ability_strength);
                j = FUN_98FCB(battle_units[b], t, 4);
                arr[1] += j;
                if (g)
                    FUN_7FCBA(a, j, 1);
            }
            if (aflags & 0x20) {
                if (FUN_98FCB(battle_units[b], 0, 2) > 0)
                    arr[2] += battle_units[b].hit_points;
            }
        }
        if (aflags & 0x10) {
            dmg = (aflags2 & 0x10) ? str / 2 : str;
        } else {
            dmg += FUN_98F60(str, tohit);
            if ((battle_units[b].owner == combat_attacker && combat_wide_enchantments[0x1C] > 0 && !(battle_units[b].immunities & 8)) ||
                (battle_units[b].owner == combat_defender && combat_wide_enchantments[0x1D] > 0 && !(battle_units[b].immunities & 8))) {
                for (k = 0; k < dmg; k++) {
                    if (FUN_0FFA8(10) == 10)
                        dmg--;
                }
            }
            dmg -= FUN_98F9D(def, tohitdef);
            if (flags & 0x80000000L)
                dmg -= 2;
            if (dmg < 0)
                dmg = 0;
        }
        if ((battle_units[a].attack_flags & 4) && !(battle_units[b].immunities & 0x80)) {
            for (j = 0; j < battle_units[a].poison_strength; j++) {
                if (FUN_98FCB(battle_units[b], 0, -1) > 0) {
                    if ((battle_units[a].abilities & 0x80) && !(battle_units[b].immunities & 0x20))
                        arr[1]++;
                    else
                        arr[0]++;
                }
            }
        }
        total = 0;
        for (j = 0; j < 3; j++)
            total += arr[j];
        total += carry;
        while (battle_units[b].hit_points <= dmg + total) {
            dmg -= battle_units[b].hit_points;
            if (dmg < 0) {
                if ((battle_units[a].abilities & 0x80) && !(battle_units[b].immunities & 0x20))
                    out[1] += battle_units[b].hit_points + dmg;
                else
                    out[0] += battle_units[b].hit_points + dmg;
                total += dmg;
                dmg = 0;
            } else {
                if ((battle_units[a].abilities & 0x80) && !(battle_units[b].immunities & 0x20))
                    out[1] += battle_units[b].hit_points;
                else
                    out[0] += battle_units[b].hit_points;
                if (!(aflags & 0x10)) {
                    dmg -= FUN_98F9D(def, tohitdef);
                    if (flags & 0x80000000L)
                        dmg -= 2;
                }
                if (dmg < 0)
                    dmg = 0;
            }
        }
        if ((battle_units[a].abilities & 0x80) && !(battle_units[b].immunities & 0x20))
            out[1] += dmg;
        else
            out[0] += dmg;
        carry = total + dmg;
        dmg = 0;
        v1c = 0;
        for (j = 0; j < 3; j++) {
            out[j] += arr[j];
            arr[j] = 0;
        }
    }
}
int far FUN_9A587(int a, int b, int c, int d, int e)
{
    long flags;
    int r, v;

    v = 0;
    flags = unit_list[battle_units[a].unit_idx].enchantments | battle_units[a].combat_enchantments | battle_units[a].item_enchantments;
    r = battle_units[a].defense;
    if ((c & battle_units[a].immunities) & 8)
        c = c ^ 8;
    if (c & 8)
        return 0;
    if ((battle_units[a].abilities & 2) > 0 && b)
        r += 2;
    if ((battle_units[a].immunities & c) && b)
        v = 2;
    if ((c & battle_units[a].immunities) & 0x100)
        v = 1;
    if ((battle_units[a].immunities & 0x20) && e > -1 && b)
        v = 2;
    if (e == 2 || e == 4) {
        if (flags & 0x02000000L)
            r += 3;
        if (((unit_list[battle_units[a].unit_idx].enchantments & 0x40000000L) ||
             (battle_units[a].combat_enchantments & 0x40000000L)) && b)
            v = 2;
    }
    if ((e == 2 || e == 0) && b) {
        if (flags & 0x400)
            r += 10;
        else if (flags & 0x200)
            r += 3;
    }
    if (d & 1)
        r = r / 2;
    if (v == 1 && r < 10)
        r = 10;
    if (v == 2)
        return 50;
    return r;
}
int far FUN_9A79E(int a, int b)
{
    int r;

    r = -1;
    switch (a) {
    case 0:
        if (battle_units[b].race < 15)
            r = -1;
        else if (battle_units[b].race == 15)
            r = 5;
        else
            r = battle_units[b].race - 16;
        break;
    case 10:
    none:
        r = -1;
        break;
    case 11: goto none;
    case 20: goto none;
    case 21: goto none;
    case 22: goto none;
    case 30: goto two;
    case 31: goto two;
    case 32:
        r = 1;
        break;
    case 33: goto two;
    case 34: goto zero;
    case 35: goto zero;
    case 36: goto two;
    case 37: goto zero;
    case 38: goto zero;
    case 100: goto none;
    case 101: goto two;
    case 102: goto two;
    case 103:
    zero:
        r = 0;
        break;
    case 104:
    two:
        r = 2;
        break;
    case 105:
        r = 4;
        break;
    }
    return r;
}

void far FUN_9A8AB(int a)
{
    int i, p;
    int v2, v4;

    if (((signed char far *)combat_map)[0x1584] > 0)
        combat_wide_enchantments[3] = 2;
    if (((signed char far *)combat_map)[0x1593] > 0)
        combat_wide_enchantments[1] = 2;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].enchantments[0] > 0 && combat_wide_enchantments[1] != 2) {
            if (i == combat_attacker)
                combat_wide_enchantments[2] = 3;
            else if (i == combat_defender)
                combat_wide_enchantments[3] = 3;
            else {
                combat_wide_enchantments[3] = 3;
                combat_wide_enchantments[2] = 3;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        holy_bonus[i] = 0;
        resistance_to_all_bonus[i] = 0;
        leadership_bonus[i] = 0;
    }
    for (i = 0; i < num_battle_units; i++) {
        v4 = 0;
        if (battle_units[i].status != 0)
            continue;
        if (a == 1 && battle_units[i].owner == combat_defender)
            battle_units[i].defense = battle_units[i].defense + 3;
        p = battle_units[i].owner;
        if ((battle_units[i].spell_abilities & 0x80) && battle_units[i].ability_strength > holy_bonus[p])
            holy_bonus[p] = battle_units[i].ability_strength;
        if ((battle_units[i].spell_abilities & 0x40) && battle_units[i].ability_strength > resistance_to_all_bonus[p])
            resistance_to_all_bonus[p] = battle_units[i].ability_strength;
        if (unit_list[battle_units[i].unit_idx].hero_idx < 0)
            continue;
        if (hero_stats[p][unit_list[battle_units[i].unit_idx].unit_type].abilities & 0x01000000L) {
            v2 = unit_list[battle_units[i].unit_idx].level + 1;
            if (resistance_to_all_bonus[p] < v2)
                resistance_to_all_bonus[p] = v2;
        }
        if (hero_stats[p][unit_list[battle_units[i].unit_idx].unit_type].abilities & 0x02000000L) {
            v2 = (unit_list[battle_units[i].unit_idx].level + 1) * 3 / 2;
            if (resistance_to_all_bonus[p] < v2)
                resistance_to_all_bonus[p] = v2;
        }
        if (hero_stats[p][unit_list[battle_units[i].unit_idx].unit_type].abilities & 1L)
            v4 = (unit_list[battle_units[i].unit_idx].level + 1) / 3;
        if (hero_stats[p][unit_list[battle_units[i].unit_idx].unit_type].abilities & 2L)
            v4 = (unit_list[battle_units[i].unit_idx].level + 1) / 2;
        if (leadership_bonus[p] < v4)
            leadership_bonus[p] = v4;
    }
    for (i = 0; i < num_players; i++)
        resistance_to_all_bonus[i] += holy_bonus[i];
}
int far FUN_9AD04(int a, int b, int x, int y)
{
    int i, sA, sB;
    int arrB[3], arrA[3];
    int r2, r1, flag;

    if (battle_units[a].owner)
        ai_idle_turns = -1;
    if (b != 99) {
        x = battle_units[b].x;
        y = battle_units[b].y;
        r1 = FUN_876C0(a, b);
        r2 = FUN_9B50C(a, b);
        if (r2 > 1) {
            if (r1 != 0) {
                if (r1 == 1) {
                    if (battle_units[a].owner == 0 && auto_combat == 0) {
                        FUN_08C3F("message", 0, message_buffer, 3, 1, 0x96);
                        FUN_CF622(message_buffer);
                    }
                    return 0;
                }
                if (r1 == 2) {
                    if (battle_units[a].owner == 0 && auto_combat == 0) {
                        FUN_08C3F("message", 0, message_buffer, 4, 1, 0x96);
                        FUN_CF622(message_buffer);
                    }
                    return 0;
                }
            } else
                r2 = 1;
        } else {
            if (battle_units[a].range > battle_units[a].melee / 2 && FUN_9BB03(a)) {
                if ((battle_units[a].ranged_attack_type / 10 == 2 && (battle_units[b].immunities & 4)) ||
                    (battle_units[a].ranged_attack_type / 10 == 3 && (battle_units[b].immunities & 0x20)))
                    r2 = 0;
                else
                    r2 = 1;
            } else
                r2 = 0;
        }
        if (r1 > 0)
            r2 = 0;
        battle_units[a].facing_x = battle_units[b].x;
        battle_units[a].facing_y = battle_units[b].y;
        FUN_99292(a, b, arrB, arrA, r2, 1);
        battle_units[b].times_attacked = battle_units[b].times_attacked + 1;
        sA = 0;
        sB = 0;
        for (i = 0; i < 3; i++) {
            sA += arrA[i];
            sB += arrB[i];
        }
        if (r2 == 1) {
            FUN_86989(a, b, sB, x, y);
            battle_units[a].moves = battle_units[a].moves - 20;
            if (battle_units[a].moves < 0)
                battle_units[a].moves = 0;
            if ((unit_list[battle_units[a].unit_idx].hero_idx > -1 || (battle_units[a].immunities & 0x6000)) &&
                battle_units[a].ranged_attack_type / 10 == 3) {
                if (battle_units[a].mana > 3)
                    battle_units[a].mana = battle_units[a].mana - 3;
                else
                    battle_units[a].mana = 0;
                if (battle_units[a].mana < 3) {
                    battle_units[a].ranged_attack_type = -1;
                    battle_units[a].range = 0;
                }
            } else {
                battle_units[a].ammo = battle_units[a].ammo - 1;
                if (battle_units[a].ammo <= 0) {
                    battle_units[a].ranged_attack_type = -1;
                    battle_units[a].range = 0;
                }
            }
        } else {
            FUN_86E69(a, b, sA, sB, battle_units[b].x, battle_units[b].y);
            battle_units[a].moves = battle_units[a].moves - (FUN_9F12D(a) + 1) / 2;
            if (battle_units[a].moves < 0)
                battle_units[a].moves = 0;
        }
        FUN_87389(b, arrB);
        FUN_87389(a, arrA);
    }
    flag = 0;
    if ((battle_units[a].abilities & 8) && battle_units[a].owner != combat_defender && FUN_9F046(x, y)) {
        if (b == 99) {
            if (abs(battle_units[a].x - x) > 1 || abs(battle_units[a].y - y) > 1) {
                if (FUN_0FFA8(100) <= 25)
                    flag = 1;
                FUN_86989(a, b, sB, x, y);
                battle_units[a].moves = battle_units[a].moves - 20;
                if (unit_list[battle_units[a].unit_idx].hero_idx > -1 && battle_units[a].ranged_attack_type / 10 == 3) {
                    if (battle_units[a].mana > 3)
                        battle_units[a].mana = battle_units[a].mana - 3;
                    else
                        battle_units[a].mana = 0;
                    if (battle_units[a].mana < 5) {
                        battle_units[a].ranged_attack_type = -1;
                        battle_units[a].range = 0;
                    }
                } else {
                    battle_units[a].ammo = battle_units[a].ammo - 1;
                    if (battle_units[a].ammo <= 0) {
                        battle_units[a].ranged_attack_type = -1;
                        battle_units[a].range = 0;
                    }
                }
            } else {
                if (FUN_0FFA8(100) <= 50)
                    flag = 1;
                FUN_86E69(a, b, sA, sB, x, y);
                battle_units[a].moves = battle_units[a].moves - (FUN_9F12D(a) + 1) / 2;
            }
        } else {
            if (abs(battle_units[a].x - x) > 1 || abs(battle_units[a].y - y) > 1) {
                if (FUN_0FFA8(100) <= 25)
                    flag = 1;
            } else {
                if (FUN_0FFA8(100) <= 50)
                    flag = 1;
            }
        }
        if (flag)
            combat_map->wall_sections[y - 10][x - 5] = 2;
    }
    Set_Draw_To_Back_Page();
    FUN_767A0();
    FUN_06DC3();
}

int far FUN_9B50C(int a, int b)
{
    int dx, dy;

    dx = abs(battle_units[a].x - battle_units[b].x);
    dy = abs(battle_units[a].y - battle_units[b].y);
    if (dx > dy)
        return dx;
    else
        return dy;
}
/* Placeholder. */

int far FUN_9B590(int a, int b, int f)
{
  int v2, v4, r = -100, v8, v10, vc, ve, w28, v12, v14, v16;
  int loc[3];

  if ((battle_units[b].movement_flags & 8) && (battle_units[a].movement_flags & 8) == 0 && battle_units[a].ranged_attack_type == -1)
    return -200;

  v8 = battle_units[b].range > battle_units[b].melee ? battle_units[b].range : battle_units[b].melee;
  v12 = battle_units[a].attack_flags;
  v16 = battle_units[a].to_hit;

  if (f) {
    v14 = FUN_99150(a, f);
    v12 = v12 | battle_units[a].ranged_attack_flags;
    v2 = battle_units[a].range;
    ve = FUN_9A79E(battle_units[a].ranged_attack_type, a);
    vc = battle_units[a].ranged_attack_type;
    v16 += battle_units[a].ranged_to_hit;
    if (battle_units[a].ranged_attack_type / 10 != 3) {
      v10 = FUN_9B50C(a, b) / 3;
      if ((battle_units[a].abilities & 0x100) && v10 > 0) v10 = 1;
      v16 -= v10;
    }
  } else {
    v14 = FUN_99150(a, f);
    v12 = v12 | battle_units[a].melee_attack_flags;
    w28 = battle_units[a].melee_attack_flags;
    v16 += battle_units[a].melee_to_hit - battle_units[b].to_block;
    v2 = battle_units[a].melee;
    ve = FUN_9A79E(0, a);
    vc = 0;
  }

  v4 = FUN_9A587(b, vc, v14, v12, ve);
  r = v2 - v4;

  if (FUN_9BB03(b))
    r += battle_units[b].range / 3 + 2;

  if ((battle_units[b].combat_spells & 2) > 0)
    r -= 10;

  if (combat_map->structure >= 9 && r > 0 && a < 40 && battle_units[a].owner == combat_defender && (battle_units[b].abilities & 0x400))
    r += 3;
  else if (r > 0 && a < 40 && battle_units[a].defense / 2 > v8)
    r -= 10;

  if (battle_units[a].target_idx == b)
    r += 10;

  if ((ai_wall_flags & 1) && f == 0 && battle_units[a].owner == combat_attacker && (battle_units[a].movement_flags & 8) == 0
      && (battle_units[a].abilities & 0x800) == 0 && (battle_units[a].movement_flags & 0x10) == 0 && (battle_units[a].movement_flags & 0x80) == 0) {
    if (FUN_9F046(battle_units[b].x, battle_units[b].y) > 0) {
      if (battle_units[b].x != 8 || battle_units[b].y != 12)
        r = -20;
      else
        r += 5;
    }
    if (battle_units[b].x == 6 || battle_units[b].x == 7) {
      if (battle_units[b].y == 11 || battle_units[b].y == 12)
        r = -20;
    }
  }

  if ((ai_wall_flags & 2) && f == 0 && battle_units[a].owner == combat_attacker && (battle_units[a].movement_flags & 8) == 0
      && (battle_units[a].movement_flags & 0x10) == 0 && (battle_units[a].movement_flags & 0x80) == 0
      && FUN_9EFE3(b) == 1 && FUN_9EFE3(a) == 0) {
    FUN_87036(0x60, a, loc, 0);
    if (loc[0] > 1)
      r = -20;
  }

  if (f == 1 && (battle_units[b].combat_spells & 0x40))
    r += 20;

  if (f == 0 && FUN_9B50C(a, b) * 2 <= battle_units[a].moves) {
    if (battle_units[b].combat_spells & 0x40)
      r += 20;
    r += 25;
  }

  return r;
}

int far FUN_9BB03(int a)
{
    int r;

    r = 0;
    if (battle_units[a].ranged_attack_type > 0 && battle_units[a].ranged_attack_type < 100)
        r = 1;
    return r;
}

int far FUN_9BB3E(int a, int b)
{
    int r, i;

    r = 0;
    if (((battle_units[a].spell_abilities & 0x20) || (battle_units[a].combat_enchantments & 8) || (battle_units[a].item_enchantments & 8) ||
         (unit_list[battle_units[a].unit_idx].enchantments & 8)) && !(battle_units[b].immunities & 0x40)) {
        for (i = 0; i < battle_units[b].figures; i++) {
            if (FUN_98FCB(battle_units[b], 0, 4) > 0)
                r++;
        }
    }
    return r;
}





