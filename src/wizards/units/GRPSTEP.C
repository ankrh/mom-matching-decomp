/* Overland movement: how far along its path a group of units gets before its moves run out or a
   lair, a city, its Spell Wards, enemy units, a full square or a ship stops it, and drawing Moves. */
#include "GLOBALS.H"
/* Walks player's group of units along its path of *num_steps squares and cuts the path where the
   group must stop: its moves run out, a Spell Ward, a lair, an enemy city or enemy units (the last
   three giving combat), a square where it would make more than 9 units, or boarding a ship.
   Sets *defender (an enemy unit, the city's owner, 5 for a lair, else -1), *combat, *num_steps
   and *keep_going (1 when the moves ran out, so a go-to order carries on next turn). */
void far Cut_Group_Path(int player, signed char *step_x, signed char *step_y, int plane,
                   signed char *step_costs, int moves, int *defender, int *combat, int *num_steps,
                   int *keep_going, int *units, int num_units)
{
    int target, fights, steps, stopped, unit, num_found, city, unused_at_units, unused_at_city, unused_at_lair, lair,
        cost, keep, attack_cancelled, path_len, ward_bars, capacity, found_passengers,
        passengers, found_units[9];
    int j, i;

    /* the original sets these twice, and repeats stores below (and keeps unused flags); the
       compiler emits every store, so they stay */
    target = -1;
    fights = *combat;
    steps = *num_steps;
    keep = *keep_going;
    path_len = *num_steps;
    target = -1;
    fights = *combat;
    keep = *keep_going;
    steps = path_len;
    cost = 0;
    stopped = 0;
    /* follows the path until the group's moves run out, or it meets a lair, a ward, an enemy city or units, or its
       own units that leave no room */
    for (i = 0; i < steps && stopped == 0; i++) {
        cost += step_costs[i];
        if (cost >= moves) {
            steps = i + 1;
            keep = 1;
            fights = 0;
            stopped = 1;
        }
        lair = Find_Lair_At(step_x[i], step_y[i], plane);
        if (lair != -1) {
            stopped = 1;
            unused_at_lair = 1;
            keep = 0;
            steps = i;
            steps = i + 1;
            fights = 1;
            combat_target_type = COMBAT_TARGET_LAIR;
            combat_target_idx = lair;
            target = PLAYER_NEUTRAL;
            keep = 0;
        } else {
            city = Find_City_On_Square(step_x[i], step_y[i], plane);
            if (city != -1) {
                ward_bars = Spell_Ward_Bars_Group(city, &num_units, units);
                if (ward_bars == 1) {
                    stopped = 1;
                    steps = i;
                    unused_at_city = 1;
                    keep = 0;
                } else if (city_list[city].owner != player) {
                    stopped = 1;
                    steps = i;
                    unused_at_city = 1;
                    keep = 0;
                    steps = i + 1;
                    fights = 1;
                    target = city_list[city].owner;
                    combat_target_idx = city;
                    combat_target_type = COMBAT_TARGET_CITY;
                    keep = 0;
                } else {
                    List_Owner_Units_At(step_x[i], step_y[i], plane, player, &num_found,
                                        found_units);
                    if (num_units + num_found > MAX_STACK_UNITS) {
                        stopped = 1;
                        steps = i;
                        keep = 0;
                    }
                }
            } else {
                List_Enemy_Units_At(step_x[i], step_y[i], plane, player, &num_found, found_units);
                if (num_found > 0) {
                    stopped = 1;
                    unused_at_units = 1;
                    keep = 0;
                    steps = i;
                    steps = i + 1;
                    keep = 0;
                    fights = 1;
                    target = found_units[0];
                    combat_target_type = COMBAT_TARGET_UNITS;
                } else {
                    List_Owner_Units_At(step_x[i], step_y[i], plane, player, &num_found,
                                        found_units);
                    if (num_units + num_found > MAX_STACK_UNITS) {
                        stopped = 1;
                        steps = i;
                        keep = 0;
                    } else if (num_found > 0) {
                        /* a ship among the units met or the group's own: board and stop there */
                        capacity = 0;
                        for (j = 0; j < num_found; j++) {
                            if (unit_types[unit_list[found_units[j]].unit_type].transport_capacity > 0) {
                                capacity += unit_types[unit_list[found_units[j]].unit_type].transport_capacity;
                                stopped = 1;
                                steps = i + 1;
                                keep = 0;
                            }
                        }
                        for (j = 0; j < num_units; j++) {
                            if (unit_types[unit_list[units[j]].unit_type].transport_capacity > 0) {
                                capacity += unit_types[unit_list[units[j]].unit_type].transport_capacity;
                                stopped = 1;
                                steps = i + 1;
                                keep = 0;
                            }
                        }
                        if (stopped == 1 && capacity > 0) {
                            /* units that must be carried: not heroes (unit types up to UNIT_HERO_CHOSEN),
                               fliers, swimmers or water walkers */
                            found_passengers = num_found;
                            for (j = 0; j < num_found; j++) {
                                if (unit_list[found_units[j]].unit_type <= UNIT_HERO_CHOSEN ||
                                    Items_Give_Flight(found_units[j]) == 1 ||
                                    Items_Give_Water_Walking(found_units[j]) == 1 ||
                                    Unit_Can_Swim(found_units[j]) == 1 ||
                                    Unit_Has_Wind_Walking(found_units[j]) == 1 ||
                                    Unit_Is_Flying(found_units[j]) == 1)
                                    found_passengers--;
                            }
                            passengers = num_units;
                            for (j = 0; j < num_units; j++) {
                                if (unit_list[units[j]].unit_type <= UNIT_HERO_CHOSEN ||
                                    Items_Give_Flight(units[j]) == 1 ||
                                    Items_Give_Water_Walking(units[j]) == 1 ||
                                    Unit_Can_Swim(units[j]) == 1 ||
                                    Unit_Has_Wind_Walking(units[j]) == 1 || Unit_Is_Flying(units[j]) == 1)
                                    passengers--;
                            }
                            /* BUG: with two or more ships on a square, fewer units can board them than they
                               have room for, one fewer for each ship past the first: two Triremes, with room
                               for 4, take 3. A ship counts as a passenger, and only one is taken off here. */
                            if (found_passengers + passengers - 1 <= capacity) {
                                /* an empty loop */
                                for (j = 0; j < num_units; j++) {
                                    if (unit_types[unit_list[units[j]].unit_type].transport_capacity < 1) {
                                    }
                                }
                            } else {
                                steps = i;      /* too few places aboard: stop short */
                            }
                        }
                    }
                }
            }
        }
    }
    /* a human player's go-to order ends where the path is cut; one that would attack stops a square short */
    if (keep == 0 && stopped == 1) {
        attack_cancelled = 0;
        for (j = 0; j < num_units; j++) {
            unit = units[j];
            if (unit_list[unit].order == ORDER_GO_TO && player == human_player) {
                if (fights == 1) {
                    fights = 0;
                    attack_cancelled = 1;
                }
                unit_list[unit].order = ORDER_NONE;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
            }
        }
        if (attack_cancelled == 1)
            steps--;
    }
    *defender = target;
    *combat = fights;
    *num_steps = steps;
    *keep_going = keep;
}

/* Returns the index in city_list of the city at x, y on plane that player does not own, or -1. */
int far Unused_Find_Enemy_City_At(int x, int y, int plane, int player)
{
    int city = -1;
    int i;

    for (i = 0; i < city_count && city == -1; i++) {
        if (city_list[i].owner != player && city_list[i].plane == plane &&
            city_list[i].x == x && city_list[i].y == y)
            city = i;
    }
    return city;
}

/* Returns the index in city_list of the city at x, y on plane, or -1 if there is none
   (the movement code's own copy of Find_City_At). */
int far Find_City_On_Square(int x, int y, int plane)
{
    int city = -1;
    int i;

    for (i = 0; i < city_count && city == -1; i++) {
        if (city_list[i].plane == plane && city_list[i].x == x &&
            city_list[i].y == y)
            city = i;
    }
    return city;
}

/* Sets group_moves to, and returns, the Moves (in half moves) the num_units units have left, as
   Selected_Units_Moves does: the lowest of theirs, or the first transport ship's or Wind Walking unit's; 0 if none. */
int far Listed_Units_Moves(int *units, int num_units)
{
    register int moves = NO_MOVES_FOUND;
    int i;
    int unit;

    for (i = 0; i < num_units; i++) {
        unit = units[i];
        if (unit_list[unit].moves < moves)
            moves = unit_list[unit].moves;
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
            moves = unit_list[unit].moves;
            break;
        }
        if (Unit_Has_Wind_Walking(unit) == 1) {
            moves = unit_list[unit].moves;
            break;
        }
    }
    if (moves == NO_MOVES_FOUND)
        moves = 0;
    group_moves = moves;
    return group_moves;
}

/* Returns 1, and sets spell_ward_blocked, if a Spell Ward of city bars any of the *num_units
   units from entering it, else 0. Through Find_Barring_Spell_Wards, a Chaos or Death Ward also
   writes -1 in units over each creature of its realm. */
int far Spell_Ward_Bars_Group(int city, int *num_units, int *units)
{
    int unused_owner, count, unused, barred, ward_bars, unused_list[MAX_STACK_UNITS];

    barred = 0;
    unused_owner = unit_list[*units].owner;
    count = *num_units;
    ward_bars = Find_Barring_Spell_Wards(city, &count, units, &unused, unused_list);
    if (ward_bars == 1) {
        spell_ward_blocked = 1;
        barred = 1;
    }
    return barred;
}

/* Marks, in path_x[BARRING_WARDS] on (which Show_Spell_Ward_Warning lists), each of city's Nature, Sorcery, Chaos,
   Life and Death Wards that bars one of the *num_units units: a fantastic unit of its realm, and
   for the Chaos and Death Wards also a Chaos Channels or undead unit, those two setting the realm's
   fantastic units to -1 in units. Returns 1 if any ward bars a unit, else 0. The last two
   parameters go unused. */
int far Find_Barring_Spell_Wards(int city, int *num_units, int *units, int *unused, int *unused_list)
{
    int count, barred, mutations;
    int i;

    for (i = 0; i < NUM_BOOK_REALMS; i++)
        path_x[BARRING_WARDS + i] = 0;
    count = *num_units;
    barred = 0;
    /* city spells 9..13 are the Nature, Sorcery, Chaos, Life and Death Wards; races 16..20 the
       fantastic units of those realms */
    if (city_list[city].city_spells[CITY_SPELL_NATURE_WARD] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1 && unit_types[unit_list[units[i]].unit_type].race == RACE_NATURE) {
                path_x[BARRING_WARDS + REALM_NATURE] = 1;
                barred = 1;
            }
        }
    }
    if (city_list[city].city_spells[CITY_SPELL_SORCERY_WARD] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1 && unit_types[unit_list[units[i]].unit_type].race == RACE_SORCERY) {
                path_x[BARRING_WARDS + REALM_SORCERY] = 1;
                barred = 1;
            }
        }
    }
    if (city_list[city].city_spells[CITY_SPELL_CHAOS_WARD] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == RACE_CHAOS) {
                    /* BUG: a Chaos fantastic unit that a Chaos Ward bars (and a Death one a Death
                       Ward, below) is left behind with its Moves unspent while the rest of its
                       group moves on up to the city. This writes -1 over it in Move_Group_Toward's
                       list of the group, so Move_Group_Along_Path moves, and Move_Group_Toward
                       charges, a unit -1 in its place. The far index wraps within unit_list's
                       segment, so that record lies 0xFFE0 bytes past unit_list's start, far
                       beyond its end, and its position, Moves and finished flag are written
                       there. */
                    units[i] = -1;
                    path_x[BARRING_WARDS + REALM_CHAOS] = 1;
                    barred = 1;
                } else {
                    mutations = unit_list[units[i]].mutations;
                    if (mutations & (MUTATION_DEMON_SKIN | MUTATION_DEMON_WINGS | MUTATION_FIRE_BREATH)) {
                        path_x[BARRING_WARDS + REALM_CHAOS] = 1;
                        barred = 1;
                    }
                }
            }
        }
    }
    if (city_list[city].city_spells[CITY_SPELL_LIFE_WARD] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1 && unit_types[unit_list[units[i]].unit_type].race == RACE_LIFE) {
                path_x[BARRING_WARDS + REALM_LIFE] = 1;
                barred = 1;
            }
        }
    }
    if (city_list[city].city_spells[CITY_SPELL_DEATH_WARD] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == RACE_DEATH) {
                    units[i] = -1;
                    path_x[BARRING_WARDS + REALM_DEATH] = 1;
                    barred = 1;
                } else {
                    mutations = unit_list[units[i]].mutations;
                    if (mutations & MUTATION_UNDEAD) {
                        path_x[BARRING_WARDS + REALM_DEATH] = 1;
                        barred = 1;
                    }
                }
            }
        }
    }
    return barred;
}

/* Warns that the Spell Wards Find_Barring_Spell_Wards marked in path_x[BARRING_WARDS] on keep the
   player's troops out of the city: "A Chaos Ward and Death Ward prevents your troops ...". */
void far Show_Spell_Ward_Warning(void)
{
    int i, num_wards;
    int listed;

    num_wards = 0;
    for (i = 0; i < NUM_BOOK_REALMS; i++)
        if (path_x[BARRING_WARDS + i])
            num_wards++;
    strcpy(message_buffer, "A ");
    listed = 0;
    for (i = 0; i < NUM_BOOK_REALMS; i++) {
        if (path_x[BARRING_WARDS + i]) {
            Add_List_Separator(&listed, num_wards, message_buffer);
            strcat(message_buffer, city_spell_names[CITY_SPELL_NATURE_WARD + i]);
        }
    }
    strcat(message_buffer, " prevents your troops from entering the city.");
    Show_Warning(message_buffer);
}

/* Draws Moves given in half moves at x, y as "3", "3.5" or ".5" (nothing for 0); align 0 draws
   from x, 1 ends at x. */
void far Draw_Half_Moves(int x, int y, int half_moves, int align)
{
    char text[8], number[8];
    int moves = half_moves, whole;

    if (moves >= 0)
        whole = moves / 2;
    else
        whole = 0;
    strcpy(text, "");
    if (whole > 0) {
        itoa(whole, number, 10);
        strcat(text, number);
    }
    if (moves % 2)
        strcat(text, ".5");
    switch (align) {
    case ALIGN_LEFT: Draw_String(x, y, text); break;
    case ALIGN_RIGHT: Draw_String_Right(x, y, text); break;
    }
}
