/*
 * How units move: the move types of a group, and whether a unit flies, sails, swims or is invisible,
 * non corporeal or able to change planes, by its type, enchantments and items.
 */
#include "GLOBALS.H"

/* Fills move_types[0..5], as Get_Group_Move_Types does, for the selected units of the map's group, or for
   all of them while none is selected. */
void far Get_Selected_Move_Types(int *move_types)
{
    int units[MAX_STACK_UNITS];
    int num_units;
    int none_selected;
    int i;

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

/* Sets move_types[MOVE_TYPE_FORESTER..MOVE_TYPE_FLYING] to 1 for each move type the num_units units have as
   a group, else 0 ([0] is always cleared). A type counts when every unit has it, or when one unit carries
   or leads the rest: a ship, a flying transport, Path Finding, Wind Walking. A group all non corporeal gets
   forester and mountaineer.
   Changed in CP 1.60 (W398FIX, W418FIX): it works out the group's move types afresh: the group
   flies when every unit flies, a Wind Walker counting for nine, but not when all are non-corporeal;
   else it sails when it holds a ship and not every unit can cross water; one Forester,
   Mountaineer or Path Finding unit gives the whole group that move type. */
void far Get_Group_Move_Types(int *move_types, int *units, int num_units)
{
    int j, unit, type, num_able;
    long item_enchantments;
    int num_flying, num_swimming;
    int move_flags[6] = {ABILITY_CAVALRY, ABILITY_FORESTER, ABILITY_MOUNTAINEER, ABILITY_SWIMMING, ABILITY_SAILING,
        ABILITY_FLYING};
    int i;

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
            if ((unit_types[type].movement_flags & move_flags[i]) == ABILITY_FORESTER) move_types[i] = 1;
            if ((unit_types[type].movement_flags & move_flags[i]) == ABILITY_MOUNTAINEER) move_types[i] = 1;
            if ((unit_types[type].movement_flags & move_flags[i]) == ABILITY_SAILING) move_types[i] = 1;
            if ((unit_types[type].movement_flags & move_flags[i]) == ABILITY_FLYING &&
                unit_types[type].transport_capacity > 0)
                move_types[i] = 1;
            /* Path Finding, by enchantment or item */
            if (move_flags[i] == ABILITY_FORESTER &&
                ((unit_list[unit].enchantments & ENCHANTMENT_PATH_FINDING) ||
                (item_enchantments & ENCHANTMENT_PATH_FINDING)))
                move_types[i] = 1;
            if (move_flags[i] == ABILITY_MOUNTAINEER &&
                ((unit_list[unit].enchantments & ENCHANTMENT_PATH_FINDING) ||
                (item_enchantments & ENCHANTMENT_PATH_FINDING)))
                move_types[i] = 1;
            /* Wind Walking; a transport with Flight or Wind Walking */
            if (move_flags[i] == ABILITY_FLYING &&
                ((unit_list[unit].enchantments & ENCHANTMENT_WIND_WALKING) ||
                (unit_types[type].abilities & ABILITY_WIND_WALKING)))
                move_types[i] = 1;
            if (move_flags[i] == ABILITY_FLYING && (unit_list[unit].enchantments & (ENCHANTMENT_FLIGHT |
                ENCHANTMENT_WIND_WALKING)) && unit_types[type].transport_capacity > 0)
                move_types[i] = 1;
            /* the unit's own move type, unless it is non corporeal (by ability or Wraith Form) */
            if ((unit_types[type].movement_flags & move_flags[i]) == move_flags[i]) {
                num_able++;
                if (move_flags[i] == ABILITY_SWIMMING) num_swimming++;
                if (move_flags[i] == ABILITY_FLYING) num_flying++;
                if ((unit_types[type].abilities & ABILITY_NON_CORPOREAL) ||
                    (unit_list[unit].enchantments & ENCHANTMENT_WRAITH_FORM) ||
                    (item_enchantments & ENCHANTMENT_WRAITH_FORM))
                    num_able--;
                /* BUG: a flying unit and a Forester or Mountaineer in Wraith Form cannot cross
                   water together, though each can alone. The || Wraith Form tests stand outside the
                   test for flying, so such a unit is taken off num_swimming for each move type of
                   its own. Fixed in CP 1.60 (W398FIX). */
                if ((move_flags[i] == ABILITY_FLYING &&
                    (unit_types[type].abilities & ABILITY_NON_CORPOREAL)) ||
                    (unit_list[unit].enchantments & ENCHANTMENT_WRAITH_FORM) ||
                    (item_enchantments & ENCHANTMENT_WRAITH_FORM))
                    num_swimming--;
            }
            /* BUG: a non corporeal unit with Water Walking takes a unit that cannot cross water
               over it. It is counted twice here, once for each. Fixed in CP 1.60 (W398FIX). */
            /* Water Walking or non corporeal: swims */
            if (move_flags[i] == ABILITY_SWIMMING &&
                ((unit_list[unit].enchantments & ENCHANTMENT_WATER_WALKING) ||
                (item_enchantments & ENCHANTMENT_WATER_WALKING))) { num_able++; num_swimming++; }
            if (move_flags[i] == ABILITY_SWIMMING &&
                ((unit_types[type].abilities & ABILITY_NON_CORPOREAL) ||
                (unit_list[unit].enchantments & ENCHANTMENT_WRAITH_FORM) ||
                (item_enchantments & ENCHANTMENT_WRAITH_FORM))) { num_able++; num_swimming++; }
            /* Flight or Wind Walking, or Chaos Channels' Demon Wings: flies, and is not counted as swimming too */
            if (move_flags[i] == ABILITY_FLYING && ((unit_list[unit].enchantments & (ENCHANTMENT_FLIGHT |
                ENCHANTMENT_WIND_WALKING)) ||
                (item_enchantments & (ENCHANTMENT_FLIGHT | ENCHANTMENT_WIND_WALKING)) ||
                (unit_list[unit].mutations & MUTATION_DEMON_WINGS) == MUTATION_DEMON_WINGS)) {
                num_able++; num_flying++;
                if ((unit_list[unit].enchantments & ENCHANTMENT_WATER_WALKING) ||
                    (item_enchantments & ENCHANTMENT_WATER_WALKING) ||
                    (unit_types[type].abilities & ABILITY_NON_CORPOREAL) ||
                    (unit_list[unit].enchantments & ENCHANTMENT_WRAITH_FORM) ||
                    (item_enchantments & ENCHANTMENT_WRAITH_FORM))
                    num_swimming--;
            }
        }
        if (num_able >= num_units) move_types[i] = 1;
    }
    /* a group all of flyers and swimmers swims; all of one kind, it gets that kind and not the other */
    if (num_flying + num_swimming >= num_units) {
        move_types[MOVE_TYPE_SWIMMING] = 1;
        if (num_flying < 1 || num_swimming < 1) {
            move_types[MOVE_TYPE_SWIMMING] = 1; move_types[MOVE_TYPE_FLYING] = 1;
            if (num_flying == 0) move_types[MOVE_TYPE_FLYING] = 0;
            if (num_swimming == 0) move_types[MOVE_TYPE_SWIMMING] = 0;
        }
    }
    move_types[MOVE_TYPE_CAVALRY] = 0;
    num_able = 0;
    for (j = 0; j < num_units; j++) {
        unit = units[j];
        type = unit_list[unit].unit_type;
        if ((unit_types[type].abilities & ABILITY_NON_CORPOREAL) ||
            (unit_list[unit].enchantments & ENCHANTMENT_WRAITH_FORM))
            num_able++;
    }
    if (num_able == num_units) { move_types[MOVE_TYPE_FORESTER] = 1; move_types[MOVE_TYPE_MOUNTAINEER] = 1; }
}

/* 1 if the unit flies: its type flies, it has Flight or Wind Walking or Chaos Channels gave it
   Demon Wings; else 0. Its hero items are not counted (Items_Give_Flight). */
int far Unit_Is_Flying(int unit)
{
    int type;
    int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if ((unit_types[type].movement_flags & ABILITY_FLYING) == ABILITY_FLYING) result = 1;
    if ((unit_list[unit].enchantments & (ENCHANTMENT_FLIGHT | ENCHANTMENT_WIND_WALKING)) != 0 ||
        (unit_list[unit].mutations & MUTATION_DEMON_WINGS) == MUTATION_DEMON_WINGS)
        result = 1;
    return result;
}

/* 1 if the unit has Wind Walking, as an enchantment or its type's ability; else 0. */
int far Unit_Has_Wind_Walking(int unit)
{
    int type;
    int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if ((unit_list[unit].enchantments & ENCHANTMENT_WIND_WALKING) ||
        (unit_types[type].abilities & ABILITY_WIND_WALKING))
        result = 1;
    return result;
}

/* 1 if the unit can cross water: its type sails or swims or it has Water Walking; else 0.
   Its hero items are not counted (Items_Give_Water_Walking). */
int far Unit_Can_Cross_Water(int unit)
{
    int type;
    int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if (unit_types[type].movement_flags & ABILITY_SAILING) result = 1;
    if (unit_types[type].movement_flags & ABILITY_SWIMMING) result = 1;
    if (unit_list[unit].enchantments & ENCHANTMENT_WATER_WALKING) result = 1;
    return result;
}

/* 1 if the unit's type sails, as ships do; else 0. */
int far Unit_Is_Sailing(int unit)
{
    int type;
    int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if (unit_types[type].movement_flags & ABILITY_SAILING) result = 1;
    return result;
}

/* 1 if the unit swims: its type swims or it has Water Walking; else 0. */
int far Unit_Can_Swim(int unit)
{
    int type;
    int result;

    result = 0;
    type = unit_list[unit].unit_type;
    if (unit_types[type].movement_flags & ABILITY_SWIMMING) result = 1;
    if (unit_list[unit].enchantments & ENCHANTMENT_WATER_WALKING) result = 1;
    return result;
}

/* Always 0: the hero-item check paired with Unit_Has_Wind_Walking, as Items_Give_Water_Walking is with
   Unit_Can_Cross_Water and Items_Give_Flight with Unit_Is_Flying; no item power gives Wind Walking. */
int far Items_Give_Wind_Walking(int unused_unit)
{
    return 0;
}

/* 1 if the unit is a hero whose items give it Water Walking; else 0. */
int far Items_Give_Water_Walking(int unit)
{
    long unused_flags;  /* stored and never read */

    if (unit_list[unit].hero_idx != -1) {
        unused_flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & ENCHANTMENT_WATER_WALKING) return 1;
    }
    return 0;
}

/* 1 if the unit is a hero whose items give it Flight or Wind Walking; else 0. */
int far Items_Give_Flight(int unit)
{
    long unused_flags;  /* stored and never read */

    if (unit_list[unit].hero_idx != -1) {
        unused_flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & (ENCHANTMENT_FLIGHT | ENCHANTMENT_WIND_WALKING)) return 1;
    }
    return 0;
}

/* 1 if the unit is invisible: its hero items or its enchantment give Invisibility, or its type
   has the ability; else 0. */
int far Unit_Has_Invisibility(int unit)
{
    long unused_flags;  /* stored and never read */

    if (unit_list[unit].hero_idx != -1) {
        unused_flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & ENCHANTMENT_INVISIBILITY) return 1;
    }
    if ((unit_list[unit].enchantments & ENCHANTMENT_INVISIBILITY) ||
        (unit_types[unit_list[unit].unit_type].abilities & ABILITY_INVISIBILITY))
        return 1;
    return 0;
}

/* 1 if the unit has Endurance as an enchantment; else 0 (its hero items are not counted). */
int far Unit_Has_Endurance(int unit)
{
    if (unit_list[unit].enchantments & ENCHANTMENT_ENDURANCE) return 1;
    return 0;
}

/* 1 if the unit is a hero whose items give it Planar Travel; else 0. */
int far Items_Give_Planar_Travel(int unit)
{
    long unused_flags;  /* stored and never read */

    if (unit_list[unit].hero_idx != -1) {
        unused_flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & ENCHANTMENT_PLANAR_TRAVEL) return 1;
    }
    return 0;
}

/* 1 if the unit is non corporeal: its type has the ability, or its enchantment or hero items
   give Wraith Form; else 0. */
int far Unit_Is_Non_Corporeal(int unit)
{
    int type;
    long unused_flags;  /* stored and never read */

    type = unit_list[unit].unit_type;
    if ((unit_types[type].abilities & ABILITY_NON_CORPOREAL) ||
        (unit_list[unit].enchantments & ENCHANTMENT_WRAITH_FORM))
        return 1;
    if (unit_list[unit].hero_idx != -1) {
        unused_flags = Apply_Hero_Items(unit, battle_unit);
        if (battle_unit->item_enchantments & ENCHANTMENT_WRAITH_FORM) return 1;
    }
    return 0;
}

