/* FUN_98F60: rolls n d10 and counts the rolls that reach 8 - t or come up 10.
   FUN_98F9D: rolls n d10 and counts the rolls that reach 8 - t.
   FUN_98FCB: rolls a d10 against unit u's Battle_Unit_Resistance value for case b plus a; returns by how much
   the roll exceeds it, else 0.
   Battle_Unit_Resistance: battle unit u's resistance against a spell or effect of a realm, with its bonuses.
   Attack_Immunity_Flags: the immunities that a battle unit's ranged or melee attack is subject to.
   FUN_99292: resolves an exchange between battle units a and b (e 1 ranged, else melee with b's
   first strike and counterattack), summing damage dealt to b in c[0..2] and to a in d[0..2].
   FUN_999C9: resolves n attacks of battle unit a on unit b (mode 0 melee, > 0 ranged), rolling
   hits against defense plus the attack's special effects, and adds the damage to out[0..2].
   Battle_Unit_Defense: a battle unit's defense against an attack, with its bonuses; 0 against an illusion,
   at least 10 with Weapon Immunity, 50 when immune.
   Attack_Realm: the realm of an attack of a ranged attack type, or of a melee attack (0) by a unit's
   race; -1 for none.
   Calc_Combat_Bonuses: sets the combat's Darkness and True Light, and each player's Holy Bonus, Resistance
   To All and Leadership bonus; in a strategic city combat the defender's units get +3 defense.
   FUN_9AD04: battle unit a attacks unit b, or the tile (x, y) when b is 99, and pays the attack's
   cost.
   Battle_Unit_Distance: the distance in squares between two battle units.
   FUN_9B590: scores unit b as a melee (f 0) or ranged (f 1) target for unit a.
   Battle_Unit_Has_Ranged_Attack: 1 when a battle unit has a missile or magical ranged attack, else 0.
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

    v = Battle_Unit_Resistance(u, b) + a;
    r = FUN_0FFA8(10);
    if (r > v)
        return r - v;
    else
        return 0;
}

/* Battle unit u's resistance against a spell or effect of realm realm (-1 for one of no realm,
   such as poison), with Charmed, Magic Immunity, Righteousness, Elemental Armor or Resist
   Elements, Bless and Resist Magic added. */
int far Battle_Unit_Resistance(struct Battle_Unit u, int realm)
{
    int resistance, unit;
    long enchantments;

    enchantments = unit_list[u.unit_idx].enchantments | u.combat_enchantments | u.item_enchantments;
    resistance = u.resistance;
    unit = u.unit_idx;
    if (unit_list[unit].hero_idx > -1 &&
        (hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].abilities & 0x10000000L))  /* Charmed */
        resistance += 30;
    if ((u.immunities & 0x20) && realm >= 0)  /* Magic Immunity */
        resistance += 30;
    if ((enchantments & 0x40000000L) && (realm == 2 || realm == 4))  /* Righteousness, against Chaos and Death */
        resistance += 30;
    if (realm == 2 || realm == 0) {  /* Chaos and Nature */
        if (enchantments & 0x400)  /* Elemental Armor */
            resistance += 10;
        else if (enchantments & 0x200)  /* Resist Elements */
            resistance += 3;
    }
    if ((enchantments & 0x02000000L) && (realm == 2 || realm == 4))  /* Bless */
        resistance += 3;
    if ((enchantments & 0x40000L) && realm >= 0)  /* Resist Magic */
        resistance += 5;
    return resistance;
}
/* The immunities (immunity_table bits) that battle unit unit's ranged (ranged > 0) or melee
   attack is subject to: 8 Illusions, 4 Missiles, 1 Fire, 0x20 Magic, 0x100 Weapon. */
int far Attack_Immunity_Flags(int unit, int ranged)
{
    int immunities;

    immunities = 0;
    if ((battle_units[unit].attack_flags & 0x40) > 0)  /* an illusion */
        immunities = immunities | 8;
    if (ranged > 0) {
        if ((battle_units[unit].ranged_attack_flags & 0x40) > 0)
            immunities = immunities | 8;
        if (battle_units[unit].ranged_attack_type / 10 == 2)  /* a missile */
            immunities = immunities | 4;
        if (battle_units[unit].ranged_attack_type == 101)  /* Fire Breath */
            immunities = immunities | 1;
        if (battle_units[unit].ranged_attack_type / 10 == 3)  /* a magical attack */
            immunities = immunities | 0x20;
        /* "/ 10 == 100" never holds for a signed char; Thrown, type 100, was likely meant */
        if ((battle_units[unit].ranged_attack_type / 10 < 3 || battle_units[unit].ranged_attack_type / 10 == 100) && battle_units[unit].weapon_quality == 0)
            immunities = immunities | 0x100;
    } else {
        if (battle_units[unit].weapon_quality == 0)  /* normal weapons */
            immunities = immunities | 0x100;
        if ((battle_units[unit].melee_attack_flags & 0x40) > 0)
            immunities = immunities | 8;
    }
    return immunities;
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
    r1 = Target_Hidden_From_Attacker(a, b);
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
    aflags3 = Attack_Immunity_Flags(a, mode);
    if (mode > 0) {
        aflags = aflags | battle_units[a].ranged_attack_flags;
        aflags2 = battle_units[a].ranged_attack_flags;
        str = battle_units[a].range;
        kind = Attack_Realm(battle_units[a].ranged_attack_type, a);
        atype = battle_units[a].ranged_attack_type;
        if (atype == 0x66)
            aflags = aflags | 1;
        if (atype == 0x68)
            aflags = aflags | 0x10;
        if (mode == 2) {
            if (Battle_Unit_Has_Ranged_Attack(a)) {
                tohit += battle_units[a].ranged_to_hit;
                if (battle_units[a].ranged_attack_type / 10 != 3) {
                    va = Battle_Unit_Distance(a, b) / 3;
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
        kind = Attack_Realm(0, a);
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
    def = Battle_Unit_Defense(b, atype, aflags3, aflags, kind);
    if (aflags & 0x4000)
        tohitdef--;
    if (Battle_Unit_Within_City_Walls(b) == 1 && Battle_Unit_Within_City_Walls(a) == 0 && combat_map->city_walls != 0) {
        if (Square_Has_Standing_City_Wall(battle_units[b].x, battle_units[b].y))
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
/* Battle unit unit's defense against an attack of ranged attack type attack_type (0 melee),
   subject to Attack_Immunity_Flags's immunities, with attack flags attack_flags and of realm realm:
   0 against an illusion, at least 10 with Weapon Immunity, 50 when immune. */
int far Battle_Unit_Defense(int unit, int attack_type, int immunities, int attack_flags, int realm)
{
    long enchantments;
    int defense, immune;

    immune = 0;  /* 1 Weapon Immunity, 2 immune */
    enchantments = unit_list[battle_units[unit].unit_idx].enchantments | battle_units[unit].combat_enchantments | battle_units[unit].item_enchantments;
    defense = battle_units[unit].defense;
    if ((immunities & battle_units[unit].immunities) & 8)  /* Illusions Immunity */
        immunities = immunities ^ 8;
    if (immunities & 8)
        return 0;
    if ((battle_units[unit].abilities & 2) > 0 && attack_type)  /* Large Shield */
        defense += 2;
    if ((battle_units[unit].immunities & immunities) && attack_type)
        immune = 2;
    if ((immunities & battle_units[unit].immunities) & 0x100)
        immune = 1;
    if ((battle_units[unit].immunities & 0x20) && realm > -1 && attack_type)  /* Magic Immunity */
        immune = 2;
    if (realm == 2 || realm == 4) {  /* Chaos and Death */
        if (enchantments & 0x02000000L)  /* Bless */
            defense += 3;
        if (((unit_list[battle_units[unit].unit_idx].enchantments & 0x40000000L) ||
             (battle_units[unit].combat_enchantments & 0x40000000L)) && attack_type)  /* Righteousness */
            immune = 2;
    }
    if ((realm == 2 || realm == 0) && attack_type) {  /* Chaos and Nature */
        if (enchantments & 0x400)  /* Elemental Armor */
            defense += 10;
        else if (enchantments & 0x200)  /* Resist Elements */
            defense += 3;
    }
    if (attack_flags & 1)  /* Armor Piercing */
        defense = defense / 2;
    if (immune == 1 && defense < 10)
        defense = 10;
    if (immune == 2)
        return 50;
    return defense;
}
/* The realm (0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death, 5 Arcane, -1 none) of an attack of
   ranged attack type attack_type by battle unit unit; a melee attack (0) has its race's realm. */
int far Attack_Realm(int attack_type, int unit)
{
    int realm;

    realm = -1;
    switch (attack_type) {
    case 0:
        if (battle_units[unit].race < 15)  /* a normal race */
            realm = -1;
        else if (battle_units[unit].race == 15)
            realm = 5;
        else
            realm = battle_units[unit].race - 16;
        break;
    /* one body to each case, as the bytes need: grouped labels compile shorter */
    case 10: realm = -1; break;
    case 11: realm = -1; break;
    case 20: realm = -1; break;
    case 21: realm = -1; break;
    case 22: realm = -1; break;
    case 30: realm = 2; break;
    case 31: realm = 2; break;
    case 32: realm = 1; break;
    case 33: realm = 2; break;
    case 34: realm = 0; break;
    case 35: realm = 0; break;
    case 36: realm = 2; break;
    case 37: realm = 0; break;
    case 38: realm = 0; break;
    case 100: realm = -1; break;
    case 101: realm = 2; break;
    case 102: realm = 2; break;
    case 103: realm = 0; break;
    case 104: realm = 2; break;
    case 105: realm = 4; break;
    }
    return realm;
}

/* Sets the combat's Darkness and True Light (combat_wide_enchantments 0-3) from Cloud of Shadow,
   Heavenly Light and Eternal Night, and each player's best Holy Bonus, Resistance To All (with
   Prayermaster, then plus Holy Bonus) and Leadership bonus among its battle units. terrain is
   Get_Combat_Terrain's code: at 1, a city in strategic combat, the defender's units get +3 defense. */
void far Calc_Combat_Bonuses(int terrain)
{
    int i, owner;
    int resistance, leadership;

    if (combat_map->city_enchantments[6] > 0)  /* Cloud of Shadow: the defender's Darkness */
        combat_wide_enchantments[3] = 2;
    if (combat_map->city_enchantments[0x15] > 0)  /* Heavenly Light: the defender's True Light */
        combat_wide_enchantments[1] = 2;
    for (i = 0; i < num_players; i++) {
        /* Eternal Night, unless Heavenly Light shines */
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
        leadership = 0;
        if (battle_units[i].status != 0)
            continue;
        if (terrain == 1 && battle_units[i].owner == combat_defender)
            battle_units[i].defense = battle_units[i].defense + 3;
        owner = battle_units[i].owner;
        if ((battle_units[i].spell_abilities & 0x80) && battle_units[i].ability_strength > holy_bonus[owner])
            holy_bonus[owner] = battle_units[i].ability_strength;
        if ((battle_units[i].spell_abilities & 0x40) && battle_units[i].ability_strength > resistance_to_all_bonus[owner])
            resistance_to_all_bonus[owner] = battle_units[i].ability_strength;
        if (unit_list[battle_units[i].unit_idx].hero_idx < 0)
            continue;
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & 0x01000000L) {  /* Prayermaster */
            resistance = unit_list[battle_units[i].unit_idx].level + 1;
            if (resistance_to_all_bonus[owner] < resistance)
                resistance_to_all_bonus[owner] = resistance;
        }
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & 0x02000000L) {  /* Prayermaster* */
            resistance = (unit_list[battle_units[i].unit_idx].level + 1) * 3 / 2;
            if (resistance_to_all_bonus[owner] < resistance)
                resistance_to_all_bonus[owner] = resistance;
        }
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & 1L)  /* Leadership */
            leadership = (unit_list[battle_units[i].unit_idx].level + 1) / 3;
        if (hero_stats[owner][unit_list[battle_units[i].unit_idx].unit_type].abilities & 2L)  /* Leadership* */
            leadership = (unit_list[battle_units[i].unit_idx].level + 1) / 2;
        if (leadership_bonus[owner] < leadership)
            leadership_bonus[owner] = leadership;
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
        r1 = Target_Hidden_From_Attacker(a, b);
        r2 = Battle_Unit_Distance(a, b);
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
            if (battle_units[a].range > battle_units[a].melee / 2 && Battle_Unit_Has_Ranged_Attack(a)) {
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
            battle_units[a].moves = battle_units[a].moves - (Calculate_Battle_Unit_Movement(a) + 1) / 2;
            if (battle_units[a].moves < 0)
                battle_units[a].moves = 0;
        }
        Apply_Battle_Unit_Damage(b, arrB);
        Apply_Battle_Unit_Damage(a, arrA);
    }
    flag = 0;
    if ((battle_units[a].abilities & 8) && battle_units[a].owner != combat_defender && Square_Has_Standing_City_Wall(x, y)) {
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
                battle_units[a].moves = battle_units[a].moves - (Calculate_Battle_Unit_Movement(a) + 1) / 2;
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
    v14 = Attack_Immunity_Flags(a, f);
    v12 = v12 | battle_units[a].ranged_attack_flags;
    v2 = battle_units[a].range;
    ve = Attack_Realm(battle_units[a].ranged_attack_type, a);
    vc = battle_units[a].ranged_attack_type;
    v16 += battle_units[a].ranged_to_hit;
    if (battle_units[a].ranged_attack_type / 10 != 3) {
      v10 = Battle_Unit_Distance(a, b) / 3;
      if ((battle_units[a].abilities & 0x100) && v10 > 0) v10 = 1;
      v16 -= v10;
    }
  } else {
    v14 = Attack_Immunity_Flags(a, f);
    v12 = v12 | battle_units[a].melee_attack_flags;
    w28 = battle_units[a].melee_attack_flags;
    v16 += battle_units[a].melee_to_hit - battle_units[b].to_block;
    v2 = battle_units[a].melee;
    ve = Attack_Realm(0, a);
    vc = 0;
  }

  v4 = Battle_Unit_Defense(b, vc, v14, v12, ve);
  r = v2 - v4;

  if (Battle_Unit_Has_Ranged_Attack(b))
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
    if (Square_Has_Standing_City_Wall(battle_units[b].x, battle_units[b].y) > 0) {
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
      && Battle_Unit_Within_City_Walls(b) == 1 && Battle_Unit_Within_City_Walls(a) == 0) {
    FUN_87036(0x60, a, loc, 0);
    if (loc[0] > 1)
      r = -20;
  }

  if (f == 1 && (battle_units[b].combat_spells & 0x40))
    r += 20;

  if (f == 0 && Battle_Unit_Distance(a, b) * 2 <= battle_units[a].moves) {
    if (battle_units[b].combat_spells & 0x40)
      r += 20;
    r += 25;
  }

  return r;
}

/* 1 when battle unit unit has a missile or magical ranged attack (type 1 to 99; Thrown, breath
   and gaze are 100 and up), else 0. */
int far Battle_Unit_Has_Ranged_Attack(int unit)
{
    int result;

    result = 0;
    if (battle_units[unit].ranged_attack_type > 0 && battle_units[unit].ranged_attack_type < 100)
        result = 1;
    return result;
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





