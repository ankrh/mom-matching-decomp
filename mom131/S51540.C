/*
 * Get_Selected_Move_Types: the move types of the group's selected units (all of them if none is selected), by Get_Group_Move_Types.
 * Get_Group_Move_Types: the move types a list of units has together: those every unit has, or one gives the rest.
 * Unit_Is_Flying: whether the unit flies, by its type, Flight, Wind Walking or Chaos Channels wings.
 * Unit_Has_Wind_Walking: whether the unit has Wind Walking, by enchantment or its type's ability.
 * Unit_Can_Cross_Water: whether the unit can cross water: its type sails or swims, or it has Water Walking.
 * Unit_Is_Sailing: whether the unit's type sails.
 * Unit_Can_Swim: whether the unit swims, by its type or Water Walking.
 * Items_Give_Wind_Walking: always 0; Wind Walking from a hero's items, which none gives.
 * Items_Give_Water_Walking: whether a hero's items give it Water Walking.
 * Items_Give_Flight: whether a hero's items give it Flight or Wind Walking.
 * Unit_Has_Invisibility: whether the unit is invisible, by its type, Invisibility or its items.
 * Unit_Has_Endurance: whether the unit has Endurance.
 * Items_Give_Planar_Travel: whether a hero's items give it Planar Travel.
 * Unit_Is_Non_Corporeal: whether the unit is non corporeal, by its type, Wraith Form or its items.
 */
#include "MOM.H"

/* Fills move_types[0..5], as Get_Group_Move_Types does, for the selected units of the map's group, or for
   all of them while none is selected. */
void far Get_Selected_Move_Types(int *move_types)
{
    int units[9];
    int num_units;
    int none_selected;
    register int i;

    none_selected = 1;
    for (i = 0; i < num_cur_group_units && none_selected == 1; i++) {
        if (cur_group_units[i].selected != 0) none_selected = 0;
    }
    if (none_selected == 1) {
        for (i = 0; i < num_cur_group_units; i++) {
            cur_group_units[i].selected = 1;
        }
    }
    num_units = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        if (cur_group_units[i].selected == 1) {
            units[num_units] = cur_group_units[i].unit;
            num_units++;
        }
    }
    Get_Group_Move_Types(move_types, units, num_units);
    if (none_selected == 1) {
        for (i = 0; i < num_cur_group_units; i++) {
            cur_group_units[i].selected = 0;
        }
    }
}

/* Sets move_types[0..5] to 1 for each move type the num_units units have as a group, else 0:
   1 forester, 2 mountaineer, 3 swimming, 4 sailing, 5 flying ([0] is always cleared). A type
   counts when every unit has it, or when one unit carries or leads the rest: a ship, a flying
   transport, Path Finding, Wind Walking. A group all non corporeal gets forester and mountaineer. */
void far Get_Group_Move_Types(int *move_types, int *units, int num_units)
{
    int j, unit, type, num_able;
    long item_enchantments;
    int num_flying, num_swimming;
    int move_flags[6] = {1, 0x20, 0x40, 4, 2, 8};  /* unused, Forester, Mountaineer, Swimming, Sailing, Flying */
    register int i;

    num_flying = 0;
    num_swimming = 0;
    for (i = 0; i < 6; i++) {
        move_types[i] = 0;
        num_able = 0;
        item_enchantments = 0;
        for (j = 0; j < num_units; j++) {
            unit = units[j];
            type = unit_list[unit].unit_type;
            item_enchantments = 0;
            if (unit_list[unit].hero_idx != -1) {
                item_enchantments = Apply_Hero_Items(unit, battle_unit);
                item_enchantments = battle_unit->item_enchantments;
            }
            /* one Forester, Mountaineer, ship or flying transport takes the whole group */
            if (((char)unit_types[type].movement_flags & move_flags[i]) == 0x20) move_types[i] = 1;
            if (((char)unit_types[type].movement_flags & move_flags[i]) == 0x40) move_types[i] = 1;
            if (((char)unit_types[type].movement_flags & move_flags[i]) == 2) move_types[i] = 1;
            if (((char)unit_types[type].movement_flags & move_flags[i]) == 8 && unit_types[type].transport_capacity > 0) move_types[i] = 1;
            /* Path Finding (0x80), by enchantment or item */
            if (move_flags[i] == 0x20 && ((unit_list[unit].enchantments & 0x80L) || (item_enchantments & 0x80L))) move_types[i] = 1;
            if (move_flags[i] == 0x40 && ((unit_list[unit].enchantments & 0x80L) || (item_enchantments & 0x80L))) move_types[i] = 1;
            /* Wind Walking (0x10000, ability 0x1000); a transport with Flight or Wind Walking */
            if (move_flags[i] == 8 && ((unit_list[unit].enchantments & 0x10000L) || (unit_types[type].abilities & 0x1000))) move_types[i] = 1;
            if (move_flags[i] == 8 && (unit_list[unit].enchantments & 0x30000L) && unit_types[type].transport_capacity > 0) move_types[i] = 1;
            /* the unit's own move type, unless it is non corporeal (ability 0x800, Wraith Form 0x20) */
            if (((char)unit_types[type].movement_flags & move_flags[i]) == move_flags[i]) {
                num_able++;
                if (move_flags[i] == 4) num_swimming++;
                if (move_flags[i] == 8) num_flying++;
                if ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L) || (item_enchantments & 0x20L)) num_able--;
                if ((move_flags[i] == 8 && (unit_types[type].abilities & 0x800)) || (unit_list[unit].enchantments & 0x20L) || (item_enchantments & 0x20L)) num_swimming--;
            }
            /* Water Walking (0x100) or non corporeal: swims */
            if (move_flags[i] == 4 && ((unit_list[unit].enchantments & 0x100L) || (item_enchantments & 0x100L))) { num_able++; num_swimming++; }
            if (move_flags[i] == 4 && ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L) || (item_enchantments & 0x20L))) { num_able++; num_swimming++; }
            /* Flight or Wind Walking, or Chaos Channels wings (mutation 8): flies, and is not counted as swimming too */
            if (move_flags[i] == 8 && ((unit_list[unit].enchantments & 0x30000L) || (item_enchantments & 0x30000L) || ((char)unit_list[unit].mutations & 8) == 8)) {
                num_able++; num_flying++;
                if ((unit_list[unit].enchantments & 0x100L) || (item_enchantments & 0x100L) || (unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L) || (item_enchantments & 0x20L)) num_swimming--;
            }
        }
        if (num_able >= num_units) move_types[i] = 1;
    }
    /* a group all of flyers and swimmers swims; all of one kind, it gets that kind and not the other */
    if (num_flying + num_swimming >= num_units) {
        move_types[3] = 1;
        if (num_flying < 1 || num_swimming < 1) {
            move_types[3] = 1; move_types[5] = 1;
            if (num_flying == 0) move_types[5] = 0;
            if (num_swimming == 0) move_types[3] = 0;
        }
    }
    move_types[0] = 0;
    num_able = 0;
    for (j = 0; j < num_units; j++) {
        unit = units[j];
        type = unit_list[unit].unit_type;
        if ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L)) num_able++;
    }
    if (num_able == num_units) { move_types[1] = 1; move_types[2] = 1; }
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

/* Always 0: the hero-item check paired with Unit_Has_Wind_Walking, as Items_Give_Water_Walking is with Unit_Can_Cross_Water and
   Items_Give_Flight with Unit_Is_Flying; no item power gives Wind Walking. */
int far Items_Give_Wind_Walking(int unit)
{
    return 0;
}

/* 1 if the unit is a hero whose items give it Water Walking (0x100); else 0. */
int far Items_Give_Water_Walking(register int unit)
{
    long flags;  /* stored and never read, as the bytes show */

    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x100L) return 1;
    }
    return 0;
}

/* 1 if the unit is a hero whose items give it Flight or Wind Walking (0x20000, 0x10000); else 0. */
int far Items_Give_Flight(register int unit)
{
    long flags;  /* stored and never read, as the bytes show */

    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x30000L) return 1;
    }
    return 0;
}

/* 1 if the unit is invisible: its items or its enchantment give Invisibility (0x8000), or its
   type has the ability (0x40); else 0. */
int far Unit_Has_Invisibility(register int unit)
{
    long flags;  /* stored and never read, as the bytes show */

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

/* 1 if the unit is a hero whose items give it Planar Travel (0x10000000); else 0. */
int far Items_Give_Planar_Travel(register int unit)
{
    long flags;  /* stored and never read, as the bytes show */

    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x10000000L) return 1;
    }
    return 0;
}

/* 1 if the unit is non corporeal: its type has the ability (0x800), or its enchantment or items
   give Wraith Form (0x20); else 0. */
int far Unit_Is_Non_Corporeal(register int unit)
{
    int type;
    long flags;  /* stored and never read, as the bytes show */

    type = unit_list[unit].unit_type;
    if ((unit_types[type].abilities & 0x800) || (unit_list[unit].enchantments & 0x20L)) return 1;
    if (unit_list[unit].hero_idx != -1) {
        flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & 0x20L) return 1;
    }
    return 0;
}

