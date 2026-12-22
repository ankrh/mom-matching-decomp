/*
 * FUN_51540: collects the units of the cur_group_units entries with f_02 == 1 (all of them if none is set) and passes them to FUN_515F8 to fill p1.
 * FUN_515F8: determines movement capabilities shared or supplied by a group of units.
 * Unit_Is_Flying: whether the unit flies, by its type, Flight, Wind Walking or Chaos Channels wings.
 * Unit_Has_Wind_Walking: whether the unit has Wind Walking, by enchantment or its type's ability.
 * Unit_Can_Cross_Water: whether the unit can cross water: its type sails or swims, or it has Water Walking.
 * Unit_Is_Sailing: whether the unit's type sails.
 * Unit_Can_Swim: whether the unit swims, by its type or Water Walking.
 * Items_Give_Wind_Walking: always 0; Wind Walking from a hero's items, which none gives.
 * FUN_51DB8: returns whether an active unit's computed f_2C has flag 0x100 set.
 * FUN_51E11: returns whether an active unit's computed f_2C has any flag in 0x30000 set.
 * FUN_51E69: returns whether the unit's computed or stored flags have 0x8000 set, or its type has f_1E flag 0x40.
 * Unit_Has_Endurance: whether the unit has Endurance.
 * FUN_51F32: returns whether an active unit's computed f_2C has flag 0x10000000 set.
 * FUN_51F8A: returns whether the unit's type, stored flags or computed flags have the corresponding 0x800 or 0x20 flag set.
 */
#include "MOM.H"
void far FUN_51540(int * p1)
{
    int list[9];
    int n;
    int none;
    register int i;

    none = 1;
    for (i = 0; i < num_cur_group_units && none == 1; i++) {
        if (cur_group_units[i].selected != 0) none = 0;
    }
    if (none == 1) {
        for (i = 0; i < num_cur_group_units; i++) {
            cur_group_units[i].selected = 1;
        }
    }
    n = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        if (cur_group_units[i].selected == 1) {
            list[n] = cur_group_units[i].unit;
            n++;
        }
    }
    FUN_515F8(p1, list, n);
    if (none == 1) {
        for (i = 0; i < num_cur_group_units; i++) {
            cur_group_units[i].selected = 0;
        }
    }
}

void far FUN_515F8(int * p1, int * p2, int p3)
{
    int j, unit, type, count;
    long flags;
    int air, water;
    int masks[6] = {1, 0x20, 0x40, 4, 2, 8};
    register int i;

    air = 0;
    water = 0;
    for (i = 0; i < 6; i++) {
        p1[i] = 0;
        count = 0;
        flags = 0;
        for (j = 0; j < p3; j++) {
            unit = p2[j];
            type = unit_list[unit].unit_type;
            flags = 0;
            if (unit_list[unit].hero_idx != -1) {
                flags = Apply_Hero_Items(unit, battle_unit);
                flags = battle_unit->item_enchantments;
            }
            if (((char)unit_types[type].movement_flags & masks[i]) == 0x20) p1[i] = 1;
            if (((char)unit_types[type].movement_flags & masks[i]) == 0x40) p1[i] = 1;
            if (((char)unit_types[type].movement_flags & masks[i]) == 2) p1[i] = 1;
            if (((char)unit_types[type].movement_flags & masks[i]) == 8 && unit_types[type].transport_capacity > 0) p1[i] = 1;
            if (masks[i] == 0x20 && ((unit_list[unit].enchantments & 0x80L) || (flags & 0x80L))) p1[i] = 1;
            if (masks[i] == 0x40 && ((unit_list[unit].enchantments & 0x80L) || (flags & 0x80L))) p1[i] = 1;
            if (masks[i] == 8 && ((unit_list[unit].enchantments & 0x10000L) || (unit_types[type].abilities & 0x1000))) p1[i] = 1;
            if (masks[i] == 8 && (unit_list[unit].enchantments & 0x30000L) && unit_types[type].transport_capacity > 0) p1[i] = 1;
            if (((char)unit_types[type].movement_flags & masks[i]) == masks[i]) {
                count++;
                if (masks[i] == 4) water++;
                if (masks[i] == 8) air++;
                if ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L) || (flags & 0x20L)) count--;
                if ((masks[i] == 8 && (unit_types[type].abilities & 0x800)) || (unit_list[unit].enchantments & 0x20L) || (flags & 0x20L)) water--;
            }
            if (masks[i] == 4 && ((unit_list[unit].enchantments & 0x100L) || (flags & 0x100L))) { count++; water++; }
            if (masks[i] == 4 && ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L) || (flags & 0x20L))) { count++; water++; }
            if (masks[i] == 8 && ((unit_list[unit].enchantments & 0x30000L) || (flags & 0x30000L) || ((char)unit_list[unit].mutations & 8) == 8)) {
                count++; air++;
                if ((unit_list[unit].enchantments & 0x100L) || (flags & 0x100L) || (unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L) || (flags & 0x20L)) water--;
            }
        }
        if (count >= p3) p1[i] = 1;
    }
    if (air + water >= p3) {
        p1[3] = 1;
        if (air < 1 || water < 1) {
            p1[3] = 1; p1[5] = 1;
            if (air == 0) p1[5] = 0;
            if (water == 0) p1[3] = 0;
        }
    }
    p1[0] = 0;
    count = 0;
    for (j = 0; j < p3; j++) {
        unit = p2[j];
        type = unit_list[unit].unit_type;
        if ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L)) count++;
    }
    if (count == p3) { p1[1] = 1; p1[2] = 1; }
}

/* 1 if the unit flies: its type flies (movement flag 8), it has Flight or Wind Walking
   (enchantments 0x20000, 0x10000) or Chaos Channels gave it wings (mutation 8); else 0. */
int far Unit_Is_Flying(int unit)
{
    int type;
    int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if (((char)unit_types[type].movement_flags & 8) == 8) result = 1;
    if ((unit_list[unit].enchantments & 0x30000L) != 0 || ((char)unit_list[unit].mutations & 8) == 8) result = 1;
    return result;
}

/* 1 if the unit has Wind Walking, as an enchantment (0x10000) or its type's ability (0x1000); else 0. */
int far Unit_Has_Wind_Walking(int unit_idx)
{
    int type;
    register int unit;
    register int result;

    unit = unit_idx;  /* copied, not a register parameter: that puts the registers the other way round */
    result = 0;
    type = unit_list[unit].unit_type;
    if ((unit_list[unit].enchantments & 0x10000L) || (unit_types[type].abilities & 0x1000)) result = 1;
    return result;
}

/* 1 if the unit can cross water: its type sails or swims (movement flags 2, 4) or it has
   Water Walking (enchantment 0x100); else 0. */
int far Unit_Can_Cross_Water(register int unit)
{
    int type;
    register int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if (unit_types[type].movement_flags & 2) result = 1;
    if (unit_types[type].movement_flags & 4) result = 1;
    if (unit_list[unit].enchantments & 0x100L) result = 1;
    return result;
}

/* 1 if the unit's type sails (movement flag 2), as ships do; else 0. */
int far Unit_Is_Sailing(int unit)
{
    int type;
    register int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if (unit_types[type].movement_flags & 2) result = 1;
    return result;
}

/* 1 if the unit swims: its type swims (movement flag 4) or it has Water Walking
   (enchantment 0x100); else 0. */
int far Unit_Can_Swim(register int unit)
{
    int type;
    register int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if (unit_types[type].movement_flags & 4) result = 1;
    if (unit_list[unit].enchantments & 0x100L) result = 1;
    return result;
}

/* Always 0: the hero-item check paired with Unit_Has_Wind_Walking, as FUN_51DB8 is with Unit_Can_Cross_Water and
   FUN_51E11 with Unit_Is_Flying; no item power gives Wind Walking. */
int far Items_Give_Wind_Walking(int unit)
{
    return 0;
}

int far FUN_51DB8(int p1)
{
    long flags;
    register int unit;

    unit = p1;
    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x100L) return 1;
    }
    return 0;
}

int far FUN_51E11(int p1)
{
    long flags;
    register int unit;

    unit = p1;
    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x30000L) return 1;
    }
    return 0;
}

int far FUN_51E69(int p1)
{
    long flags;
    register int unit;

    unit = p1;
    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x8000L) return 1;
    }
    if ((unit_list[unit].enchantments & 0x8000L) || (unit_types[unit_list[unit].unit_type].abilities & 0x40)) return 1;
    return 0;
}

/* 1 if the unit has Endurance (enchantment 0x2000); else 0. */
int far Unit_Has_Endurance(int unit)
{
    if (unit_list[unit].enchantments & 0x2000L) return 1;
    return 0;
}

int far FUN_51F32(int p1)
{
    long flags;
    register int unit;

    unit = p1;
    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x10000000L) return 1;
    }
    return 0;
}

int far FUN_51F8A(int p1)
{
    int type;
    long flags;
    register int unit;

    unit = p1;
    type = unit_list[unit].unit_type;
    if ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L)) return 1;
    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x20L) return 1;
    }
    return 0;
}

