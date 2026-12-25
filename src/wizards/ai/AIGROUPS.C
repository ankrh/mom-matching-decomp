/*
 * The computer wizards' groups of units: sending them to a square, whether a garrison may leave, where
 * they may land or settle, the threats on each square, and the landmasses a wizard attacks and
 * settles.
 */
#include "GLOBALS.H"
/* Orders the Create Outpost units of AI group `group` to settle (ORDER_SETTLE) and its other units to
   patrol (1), and marks the group as given orders (strength -1). */
void far Unused_AI_Group_Settle(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST) {
                unit_list[i].order = ORDER_SETTLE;
            } else {
                unit_list[i].order = ORDER_PATROL;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Orders every unit of AI group `group` to purify its square (ORDER_PURIFY) and marks the group as
   given orders. */
void far Unused_AI_Group_Purify(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            unit_list[i].order = ORDER_PURIFY;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Orders every unit of AI group `group` to wait for 10 turns (ORDER_AI_WAIT, counted in dest_x), as
   the group's order too. Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Group_Wait(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            unit_list[i].order = ORDER_AI_WAIT;
            unit_list[i].dest_x = 10;
        }
    }
    ai_own_groups[group].strength = -1;
    ai_own_groups[group].group_order = ORDER_AI_WAIT;
}

/* Orders the Meld With Node units of AI group `group` to meld with the node they stand on
   (ORDER_MELD) and its other units to patrol (1), and marks the group as given orders. */
void far Unused_AI_Group_Meld(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE) {
                unit_list[i].order = ORDER_MELD;
            } else {
                unit_list[i].order = ORDER_PATROL;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Orders every unit of AI group `group` to patrol (ORDER_PATROL). Unlike the others here, it does not
   mark the group as given orders. */
void far Unused_AI_Group_Patrol(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            unit_list[i].order = ORDER_PATROL;
        }
    }
}

/* Moves every unit of AI group `group` to the same square of the other plane, clearing its order
   (0), and marks the group as given orders; does nothing if Group_Can_Change_Planes_At forbids it. */
void far Unused_AI_Group_Change_Planes(int group)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (Group_Can_Change_Planes_At(x, y, plane) == 1) {
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
                unit_list[i].order = ORDER_NONE;
                unit_list[i].plane = 1 - unit_list[i].plane;
            }
        }
        ai_own_groups[group].strength = -1;
    }
}

/* Sends the Create Outpost units of AI group `group` to dest_x, dest_y (ORDER_GO_TO), while two
   limits last, and orders those beyond them to patrol. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_Settlers(int group, int dest_x, int dest_y, int limit1, int limit2)
{
    int x;
    int y;
    int plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    /* LATENT BUG: a group would send off only as many of its Settlers as the smaller limit exceeds
       their number, the rest patrolling, and none with as many as that limit or more. Both passes
       test for Create Outpost, so this one sends every settler and spends limit1 and limit2 on
       them, and the second then orders all but that many back to patrol (1). Nothing calls
       Unused_AI_Send_Settlers. */
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            limit1--;
            limit2--;
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)) {
            if (limit1 > 0 && limit2 > 0) {
                unit_list[i].order = ORDER_GO_TO;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
                limit1--;
                limit2--;
            } else {
                unit_list[i].order = ORDER_PATROL;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends units of AI group `group` to dest_x, dest_y (ORDER_GO_TO) while both limits stay positive,
   each unit spending one of each, and orders the rest to patrol. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_Some_Patrol_Rest(int group, int dest_x, int dest_y, int limit1, int limit2)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (limit1 > 0 && limit2 > 0) {
                unit_list[i].order = ORDER_GO_TO;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
                limit1--;
                limit2--;
            } else {
                unit_list[i].order = ORDER_PATROL;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the units of AI group `group` that can cross water (flying or Unit_Can_Cross_Water, or all
   of them when a Wind Walking unit carries the group) to dest_x, dest_y (ORDER_GO_TO) and
   orders the rest to patrol. Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the
   group in its city. */
int far Unused_AI_Send_Water_Crossers(int group, int dest_x, int dest_y)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if ((ai_own_groups[group].flags & AI_GROUP_WIND_WALKING) || Unit_Is_Flying(i) || Unit_Can_Cross_Water(i)) {
                unit_list[i].order = ORDER_GO_TO;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
            } else {
                unit_list[i].order = ORDER_PATROL;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the Create Outpost units of AI group `group` to dest_x, dest_y (ORDER_GO_TO), escorted by up
   to a third of the group's units that are no transport. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_Escorted_Settlers(int group, int dest_x, int dest_y)
{
    int x;
    int y;
    int plane;
    int escorts;
    int max_escorts;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    max_escorts = AI_Count_Group_Units(group) / 3;
    escorts = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST) {
                unit_list[i].order = ORDER_GO_TO;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
            } else if (unit_types[unit_list[i].unit_type].transport_capacity == 0 && escorts < max_escorts) {
                unit_list[i].order = ORDER_GO_TO;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
                escorts++;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends up to `count` units of AI group `group` to dest_x, dest_y (ORDER_GO_TO): those without Create
   Outpost or Meld With Node that are no engineer or transport. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_Combat_Units(int group, int dest_x, int dest_y, int count)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (!AI_Group_May_Leave_City(group, x, y, plane))
        return 0;
    for (i = 0; i < unit_count && count > 0; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST) &&
            unit_types[unit_list[i].unit_type].construction == 0 &&
            unit_types[unit_list[i].unit_type].transport_capacity == 0 &&
            !(unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE)) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            count--;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the units of AI group `group` of `player` (the neutral player, for AI_Send_Neutral_Groups)
   but its Create Outpost ones to attack dest_x, dest_y on its plane (ORDER_GO_TO). Returns 0,
   ordering nothing, if the first unit there belongs to a wizard (not the neutral player) that
   `player` has a wizard pact, alliance or peace with, or if AI_Group_May_Leave_City keeps the group
   in its city. */
int far AI_Group_Attack(int group, int dest_x, int dest_y, int player)
{
    int x;
    int y;
    int plane;
    int found;
    int owner;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    found = 0;
    for (i = 0; i < unit_count && found == 0; i++) {
        if (unit_list[i].x == dest_x && unit_list[i].y == dest_y && unit_list[i].plane == plane) {
            found = 1;
            owner = unit_list[i].owner;
        }
    }
    if (found == 1 && owner != player && owner != PLAYER_NEUTRAL &&
        (wizard_records[player].peace_turns[owner] != 0 || wizard_records[player].treaty[owner] == TREATY_WIZARD_PACT ||
         wizard_records[player].treaty[owner] == TREATY_ALLIANCE)) {
        return 0;
    }
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the engineers (construction > 0) of AI group `group` to dest_x, dest_y (ORDER_GO_TO).
   Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_Engineers(int group, int dest_x, int dest_y)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].construction > 0) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the units of AI group `group` that are no transport to dest_x, dest_y (ORDER_GO_TO), without
   asking AI_Group_May_Leave_City about the city's garrison. */
void far Unused_AI_Send_Non_Transports(int group, int dest_x, int dest_y)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].transport_capacity == 0) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends units of AI group `group` but its Create Outpost ones to dest_x, dest_y (ORDER_GO_TO), as many
   as the 9 places of a square leave after the AI groups already there. Returns 0, ordering
   nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_To_Join(int group, int dest_x, int dest_y)
{
    int x, y, plane, room;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    room = 9;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    /* LATENT BUG: fewer units would be sent than the square has room for, as groups that no longer
       stand there, or are no groups at all, take room at dest_x, dest_y. The groups are counted to
       unit_count, not ai_num_own_groups, so stale records past the last group, and memory past
       ai_own_groups' 80, count too. Nothing calls Unused_AI_Send_To_Join. */
    for (i = 0; i < unit_count; i++) {
        if (ai_own_groups[i].x == dest_x && ai_own_groups[i].y == dest_y)
            room -= ai_own_groups[i].num_units;
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST) && room > 0) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            room--;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the Meld With Node units of AI group `group` to dest_x, dest_y (ORDER_GO_TO) with one unit
   that is no transport as escort, unless the group stands in a city with fewer than 3 units.
   Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_Melders(int group, int dest_x, int dest_y)
{
    int x, y, plane;
    int escort_sent;
    int num_units;
    int in_city;
    int j;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    num_units = ai_own_groups[group].num_units;
    in_city = 0;
    for (j = 0; j < city_count; j++) {
        if (city_list[j].x == x && city_list[j].y == y && city_list[j].plane == plane) {
            in_city = 1;
        }
    }
    escort_sent = 0;
    if (in_city == 1 && num_units < 3) escort_sent = 1;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE) {
                unit_list[i].order = ORDER_GO_TO;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
            } else if (unit_types[unit_list[i].unit_type].transport_capacity == 0 && escort_sent == 0) {
                unit_list[i].order = ORDER_GO_TO;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
                escort_sent = 1;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Orders the engineers (construction > 0) of AI group `group` to build a road from the group's
   square to dest_x, dest_y (ORDER_BUILD_ROAD). Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group
   in its city. */
int far Unused_AI_Group_Build_Road(int group, int dest_x, int dest_y)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].construction > 0) {
            unit_list[i].order = ORDER_BUILD_ROAD;
            unit_list[i].road_from_x = x;
            unit_list[i].road_from_y = y;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends up to `count` units of AI group `group` but its Create Outpost ones to dest_x, dest_y
   (ORDER_GO_TO). Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far Unused_AI_Send_Non_Settlers(int group, int dest_x, int dest_y, int count)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST) && count > 0) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            count--;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the transports (transport_capacity > 0) of AI group `group` to dest_x, dest_y
   (ORDER_GO_TO). */
void far AI_Group_Send_Transports(int group, int dest_x, int dest_y)
{
    int x, y, plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].transport_capacity > 0) {
            unit_list[i].order = ORDER_GO_TO;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Returns the distance from x, y to the nearest unit of the human player on `plane`,
   the larger of the column and row differences without wrapping, at most 100. */
int far Unused_Nearest_Human_Distance(int x, int y, int plane)
{
    int nearest, distance, dy;
    register int i, dx;

    nearest = 100;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == PLAYER_HUMAN && unit_list[i].plane == plane) {
            dx = x - unit_list[i].x;
            if (dx < 0) dx = -dx;
            dy = y - unit_list[i].y;
            if (dy < 0) dy = -dy;
            if (dx < dy) distance = dy;
            else distance = dx;
            if (distance < nearest) nearest = distance;
        }
    }
    return nearest;
}

/* Finds the coastal square of the landmass of (x, y) nearest to it, by Wrapped_Distance, that has
   a land square free of threats (ai_square_threats 0) among its own and the eight around it, and
   stores it in *out_x, *out_y; with none, stores x, y. The neighbors do not wrap. */
void far AI_Nearest_Coastal_Square(int x, int y, int plane_arg, int *out_x, int *out_y)
{
    int dy, best_x, best_y, coast_x, coast_y, distance, best, entry, landmass, found;
    register int plane = plane_arg, dx;

    landmass = square_landmass[plane][y][x];
    best = 2000;
    for (entry = coastal_square_heads[plane][landmass]; entry != -1; entry = coastal_square_next[plane][entry]) {
        coast_x = coastal_square_x[plane][entry];
        coast_y = coastal_square_y[plane][entry];
        found = 0;
        for (dy = -1; dy < 2 && found == 0; dy++) {
            for (dx = -1; dx < 2 && found == 0; dx++) {
                if (square_landmass[plane][dy + coast_y][dx + coast_x] != 0 &&
                    ai_square_threats[plane][(dy + coast_y) * MAP_WIDTH + dx + coast_x] == 0)
                    found = 1;
            }
        }
        if (found == 1) {
            distance = Wrapped_Distance(coast_x, coast_y, x, y, MAP_WIDTH);
            if (distance < best) {
                best = distance;
                best_x = coast_x;
                best_y = coast_y;
            }
        }
    }
    if (best != 2000) {
        *out_x = best_x;
        *out_y = best_y;
    } else {
        *out_x = x;
        *out_y = y;
    }
}

/* Finds the land square of `landmass` nearest to (x, y) within 10 squares (the larger of the
   column and row differences, x wrapping round the map but the distance not), and stores it in
   *out_x, *out_y and returns 1; with none, stores x, y and returns 0. */
int far Unused_Nearest_Landmass_Square(int x, int y, int plane, int landmass, int *out_x, int *out_y)
{
    int best_x, best_y, distance, best, dx, dy, col;
    int sx, sy;

    best = 2000;
    for (sy = y - 10; sy < y + 11; sy++) {
        if (sy > 0 && sy < MAP_HEIGHT) {
            for (col = x - 10; col < x + 11; col++) {
                sx = col;
                if (sx < 0) sx += MAP_WIDTH;
                if (sx >= MAP_WIDTH) sx -= MAP_WIDTH;
                if (Square_Is_Land(sx, sy, plane) == 1 && square_landmass[plane][sy][sx] == landmass) {
                    dx = abs(sx - x);
                    dy = abs(sy - y);
                    distance = dx > dy ? dx : dy;
                    if (distance < best) {
                        best = distance;
                        best_x = sx;
                        best_y = sy;
                    }
                }
            }
        }
    }
    if (best != 2000) {
        *out_x = best_x;
        *out_y = best_y;
        return 1;
    } else {
        *out_x = x;
        *out_y = y;
        return 0;
    }
}

/* Finds the first land square free of threats (ai_square_threats 0) among (x, y) and the eight
   around it, x wrapping round the map, and stores it in *out_x, *out_y and returns 1, else 0. */
int far AI_Free_Land_Square_Near(int x, int y, int plane, int *out_x, int *out_y)
{
    int col;
    int sx, sy;

    for (sy = y - 1; sy < y + 2; sy++) {
        if (sy > 0 && sy < MAP_HEIGHT) {
            for (col = x - 1; col < x + 2; col++) {
                sx = col;
                if (sx < 0) sx += MAP_WIDTH;
                if (sx >= MAP_WIDTH) sx -= MAP_WIDTH;
                if (Square_Is_Land(sx, sy, plane) == 1 && ai_square_threats[plane][sy * MAP_WIDTH + sx] == 0) {
                    *out_x = sx;
                    *out_y = sy;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Finds the square free of threats (ai_square_threats 0) nearest to (x, y) on `plane`, away from
   the map's edge, on a landmass that holds no Create Outpost group of the AI, no enemy group and
   no city of `player`, nor is marked in ai_outpost_landmasses (a bit per landmass, which nothing sets); stores it
   in *out_x, *out_y and returns 1, else stores x, y and returns 0. */
int far Unused_AI_New_Landmass_Square(int player, int x, int y, int plane, int *out_x, int *out_y)
{
    int landmass, best, best_x, best_y, distance, dx, dy, sx, sy;
    char claimed[NUM_LANDMASSES];  /* by landmass; landmass 0 is the sea */
    int i;

    for (i = 0; i < NUM_LANDMASSES; i++) {
        /* LATENT BUG: landmasses would be passed over as claimed by unrelated bits. Bit i is
           counted from byte i, not from the plane's first byte, so Near_Test_Bit reads past the
           plane's 8 bytes of ai_outpost_landmasses, as far as unused_8FC4, unused_8FC6,
           ai_target_value and ai_target_strength. Nothing calls Unused_AI_New_Landmass_Square. */
        if (Near_Test_Bit(i, &ai_outpost_landmasses[plane][i]))
            claimed[i] = 1;
        else
            claimed[i] = 0;
    }
    for (i = 0; i < ai_num_own_groups; i++) {
        if ((ai_own_groups[i].flags & AI_GROUP_CREATE_OUTPOST) && (int)ai_own_groups[i].landmass < NUM_LANDMASSES)
            claimed[ai_own_groups[i].landmass] = 1;
    }
    /* LATENT BUG: the landmasses passed over for enemy groups would not be those they stand on.
       Nothing sets enemy_groups' landmass, so each marks whatever its record's byte last held.
       Nothing calls Unused_AI_New_Landmass_Square. */
    for (i = 0; i < ai_num_enemy_groups; i++) {
        if ((int)enemy_groups[i].landmass < NUM_LANDMASSES)
            claimed[enemy_groups[i].landmass] = 1;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player && city_list[i].plane == plane) {
            landmass = square_landmass[plane][city_list[i].y][city_list[i].x];
            if (landmass < NUM_LANDMASSES)
                claimed[landmass] = 1;
        }
    }
    claimed[0] = 1;
    best = NO_DISTANCE;
    for (sy = 2; sy < MAP_HEIGHT - 2; sy++) {
        for (sx = 2; sx < MAP_WIDTH - 2; sx++) {
            landmass = square_landmass[plane][sy][sx];
            if (claimed[landmass] == 0 && ai_square_threats[plane][sy * MAP_WIDTH + sx] == 0) {
                dx = abs(x - sx);
                dy = abs(y - sy);
                distance = (dx > dy) ? dx : dy;
                if (distance < best) {
                    best = distance;
                    best_x = sx;
                    best_y = sy;
                }
            }
        }
    }
    if (best != NO_DISTANCE) {
        *out_x = best_x;
        *out_y = best_y;
        return 1;
    } else {
        *out_x = x;
        *out_y = y;
        return 0;
    }
}

/* Returns the strength that `player` faces on square (x, y) of `plane`, as ai_square_threats
   rates it: a tenth of the rating of each unit there not the player's, and of each guard left in
   a standing lair there.
   Changed in CP 1.60 (W316AI): it adds up the units' ratings in full instead of in tenths. */
int far Unused_AI_Square_Threat(int player, int x, int y, int plane)
{
    int strength;
    int i;

    strength = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != player && unit_list[i].x == x && unit_list[i].y == y
            && unit_list[i].plane == plane) {
            /* LATENT BUG: each unit on the square would count with another unit's rating. Unit_Rating
               is passed unit_type, not the unit i, so it rates the unit whose index in unit_list is
               the type's number. Nothing calls Unused_AI_Square_Threat. */
            strength += Unit_Rating(unit_list[i].unit_type) / 10;
        }
    }
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].x == x && lair_sites[i].y == y
            && lair_sites[i].plane == plane) {
            strength += Unit_Type_Rating(lair_sites[i].guard1_unit_type) / 10 * (lair_sites[i].guard1_count & 15);
            strength += Unit_Type_Rating(lair_sites[i].guard2_unit_type) / 10 * (lair_sites[i].guard2_count & 15);
        }
    }
    return strength;
}

/* Returns 1 if an enemy group stands on `landmass`, a square_landmass land region, else 0. */
int far Unused_Enemy_Group_On_Landmass(int landmass)
{
    int i;

    for (i = 0; i < ai_num_enemy_groups; i++) {
        /* LATENT BUG: an enemy group would be found on a landmass, or not, regardless of where it
           stands. Nothing sets enemy_groups' landmass, so this compares with whatever that byte of
           its record last held. Nothing calls Unused_Enemy_Group_On_Landmass. */
        if (enemy_groups[i].landmass == landmass)
            return 1;
    }
    return 0;
}

/* Looks for a city of `player` on whose landmass AI_Landmass_Has_Node_To_Meld finds a node to
   meld with: the city of the summoning circle first, then the player's others. Returns 1 and the
   city in *city_out, else 0. */
int far Unused_AI_Find_Free_Node_City(int player, int *city_out)
{
    int city, i;

    /* LATENT BUG: a wizard with no city at its Summoning Circle would have the landmass of a city
       perhaps not its own tried first. city starts at `player`, the index of the wizard's
       starting city, which by then need not be the wizard's. Nothing calls
       Unused_AI_Find_Free_Node_City. */
    city = player;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_records[player].summoning_circle_x &&
            city_list[i].y == wizard_records[player].summoning_circle_y &&
            city_list[i].plane == wizard_records[player].summoning_circle_plane)
            city = i;
    }
    if (AI_Landmass_Has_Node_To_Meld(player, city) == 1) {
        *city_out = city;
        return 1;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player && AI_Landmass_Has_Node_To_Meld(player, i) == 1) {
            /* LATENT BUG: the city given back would be the one already turned down, not the one
               found. *city_out is set to city, not i. Nothing calls Unused_AI_Find_Free_Node_City. */
            *city_out = city;
            return 1;
        }
    }
    return 0;
}

/* Returns 1 if the landmass of `city` holds a node not `player`'s, with no standing lair or enemy
   group on it, while the player has no Meld With Node unit on that landmass yet, else 0.
   Changed in CP 1.60 (W344AI): its bytes hold part of AI_Send_Water_Crossers's new code. */
int far AI_Landmass_Has_Node_To_Meld(int player, int city)
{
    int unused;
    int blocked;
    int group;
    int plane;
    int landmass;
    int lair;
    int unit;
    int node;

    plane = city_list[city].plane;
    landmass = square_landmass[plane][city_list[city].y][city_list[city].x];
    unused = 0;
    for (node = 0; node < NUM_NODES; node++) {
        if (magic_nodes[node].plane != plane) continue;
        if (magic_nodes[node].owner == player) continue;
        if (square_landmass[plane][magic_nodes[node].y][magic_nodes[node].x] != landmass) continue;
        blocked = 0;
        for (lair = 0; lair < NUM_LAIR_SITES; lair++) {
            if (lair_sites[lair].x == magic_nodes[node].x &&
                lair_sites[lair].y == magic_nodes[node].y &&
                lair_sites[lair].plane == magic_nodes[node].plane &&
                lair_sites[lair].active == 1)
                blocked = 1;
        }
        for (group = 0; group < ai_num_enemy_groups && blocked == 0; group++) {
            if (enemy_groups[group].x == magic_nodes[node].x &&
                enemy_groups[group].y == magic_nodes[node].y &&
                enemy_groups[group].plane == magic_nodes[node].plane)
                blocked = 1;
        }
        if (blocked != 0) continue;
        for (unit = 0; unit < unit_count; unit++) {
            if (unit_list[unit].owner == player && unit_list[unit].plane == plane &&
                (unit_types[unit_list[unit].unit_type].abilities & ABILITY_MELD_WITH_NODE) &&
                square_landmass[plane][unit_list[unit].y][unit_list[unit].x] == landmass)
                blocked = 1;
        }
        if (blocked == 0) return 1;
    }
    return 0;
}

/* Finds the first square free of threats (ai_square_threats 0) among (x, y) and the eight around
   it, not wrapping, on a landmass where no AI group stands with a positive ai_landmass_surplus
   and, when AI group `group` can Create Outpost, one marked in ai_outpost_landmasses (which nothing sets);
   stores it in *out_x, *out_y and returns 1, else 0.
   Changed in CP 1.60 (W536AI): its bytes hold part of AI_Send_Water_Crossers's new code. */
int far Unused_AI_Weak_Landmass_Square(int group, int unused, int x, int y, int plane, int *out_x, int *out_y)
{
    int sy, has_settlers, group_landmass, landmass;
    char held[NUM_LANDMASSES];  /* by landmass; landmass 0 is the sea */
    register int i;
    register int sx;

    if (ai_own_groups[group].flags & AI_GROUP_CREATE_OUTPOST)
        has_settlers = 1;
    else
        has_settlers = 0;
    for (i = 0; i < NUM_LANDMASSES; i++)
        held[i] = 0;
    /* LATENT BUG: the square would be looked for on the plane of the AI's last group, not the one
       asked. The loop sets the parameter plane to each group's. Nothing calls
       Unused_AI_Weak_Landmass_Square. */
    for (i = 0; i < ai_num_own_groups; i++) {
        plane = ai_own_groups[i].plane;
        group_landmass = ai_own_groups[i].landmass;
        if (group_landmass < NUM_LANDMASSES && ai_landmass_surplus[plane][group_landmass] > 0)
            held[group_landmass] = 1;
    }
    held[0] = 1;
    for (sy = y - 1; sy < y + 2; sy++) {
        if (sy >= 0 && sy < MAP_HEIGHT) {
            for (sx = x - 1; sx < x + 2; sx++) {
                if (sx >= 0 && sx < MAP_WIDTH) {
                    landmass = square_landmass[plane][sy][sx];
                    if (held[landmass] == 0 &&
                        (has_settlers == 0 || Near_Test_Bit(landmass, ai_outpost_landmasses[plane]) != 0) &&
                        ai_square_threats[plane][sy * MAP_WIDTH + sx] == 0) {
                        *out_x = sx;
                        *out_y = sy;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* Returns the number of units on the square of AI group `group`. */
int far AI_Count_Group_Units(int group)
{
    int x, y, plane, count;
    int unit;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    count = 0;
    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].plane == plane && unit_list[unit].x == x && unit_list[unit].y == y)
            count++;
    }
    return count;
}

/* Returns the number of units on (x, y) and the eight squares around it on the plane
   (no wrapping at the map's edge). */
int far Unused_Count_Units_Near_Square(int x, int y, int plane)
{
    int count;
    int dx, dy, unit;

    count = 0;
    for (unit = 0; unit < unit_count; unit++) {
        for (dx = -1; dx < 2; dx++) {
            for (dy = -1; dy < 2; dy++) {
                if (unit_list[unit].plane == plane && unit_list[unit].x + dx == x &&
                    unit_list[unit].y + dy == y)
                    count++;
            }
        }
    }
    return count;
}

/* Finds the first of the eight land squares around (x, y), not wrapping, with no unit, active
   lair or city on it, and stores it in *out_x, *out_y and returns 1, else 0. */
int far Find_Empty_Adjacent_Land_Square(int x, int y, int plane, int *out_x, int *out_y)
{
    int sx, sy;
    int empty[3][3];  /* [row i][column j] around (x, y) */
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            /* BUG: raiders out of a neutral city, and rampaging monsters out of a lair, in the map's
               first or last column may be put off the map, and are gone at the next computer turn.
               x + j - 1 is not wrapped round the world: there it may be -1 or 60, which reads the
               far end of the row before or after, and is returned in *out_x. Only the polar Tundra
               has land in those columns, and the world is made with no lair and no neutral city
               there, so the city was a wizard's and the lair the ruins of a city monsters razed.
               Raiders come only with a wizard's city on the polar Tundra too (landmass 0), monsters
               with one on that plane's. A computer wizard's settlers and engineers there never
               come here: on landmass 0 their group counts as at sea. */
            if (Square_Is_Land(x + j - 1, y + i - 1, plane) == 0) {
                empty[i][j] = 0;
            } else {
                empty[i][j] = 1;
            }
        }
    }
    empty[1][1] = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == plane) {
            sx = unit_list[i].x;
            sy = unit_list[i].y;
            if (abs(sx - x) < 2 && abs(sy - y) < 2) {
                empty[sy - y + 1][sx - x + 1] = 0;
            }
        }
    }
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].plane == plane) {
            sx = lair_sites[i].x;
            sy = lair_sites[i].y;
            if (abs(sx - x) < 2 && abs(sy - y) < 2) {
                empty[sy - y + 1][sx - x + 1] = 0;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane) {
            sx = city_list[i].x;
            sy = city_list[i].y;
            if (abs(sx - x) < 2 && abs(sy - y) < 2) {
                empty[sy - y + 1][sx - x + 1] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (empty[i][j] == 1) {
                *out_x = x + j - 1;
                *out_y = y + i - 1;
                return 1;
            }
        }
    }
    return 0;
}

/* Picks up to nine random monsters (unit types 151-197, no transports) of race `race` whose costs
   fit in `strength`, stores their unit types in unit_types_out and returns how many. */
int far Pick_Random_Monsters(int strength, int race, int *unit_types_out)
{
    int tries, unit_type;
    register int budget, count;

    budget = strength;
    if (budget < 0) budget = 0;
    count = 0;
    for (tries = 0; budget >= 25 && tries < 2000; tries++) {
        unit_type = Roll_Die(47) + 150;
        if (unit_types[unit_type].race == race && unit_types[unit_type].cost <= budget &&
            unit_types[unit_type].transport_capacity == 0 && count < MAX_STACK_UNITS) {
            budget -= unit_types[unit_type].cost;
            unit_types_out[count++] = unit_type;
        }
    }
    return count;
}

/* Returns 1 if units may leave the AI group's square (x, y, plane): it holds no city, or the
   city has 1-3 fighting units there (by game_difficulty, the group's own counted) and is not
   their wizard's fortress after turn 120. Else 0, and the group stays to guard the city.
   The group is not used.
   Changed in CP 1.60 (IW005): with CP's difficulty levels a city keeps 1 unit on Easy, 2 on Normal
   and 3 from Hard up. */
int far AI_Group_May_Leave_City(int unused_group, int x, int y, int plane)
{
    int is_city;
    int unit_type;
    int owner;  /* of the last unit counted; never set if none is there */
    int i;
    int needed;

    is_city = 0;
    for (i = 0; i < city_count && !is_city; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            is_city = 1;
        }
    }
    if (!is_city) {
        return 1;
    }
    if (game_difficulty < DIFFICULTY_NORMAL) {
        needed = 1;
    } else if (game_difficulty == DIFFICULTY_NORMAL) {
        needed = 2;
    } else {
        needed = 3;
    }
    /* fighting units: none with Create Outpost (Settlers) or Construction (Engineers), no transports */
    for (i = 0; i < unit_count && needed > 0; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            owner = unit_list[i].owner;
            unit_type = unit_list[i].unit_type;
            if (!(unit_types[unit_type].abilities & ABILITY_CREATE_OUTPOST) &&
                unit_types[unit_type].construction == 0 && unit_types[unit_type].transport_capacity == 0) {
                needed--;
            }
        }
    }
    if (owner != PLAYER_NEUTRAL && wizard_fortresses[owner].plane == plane &&
        wizard_fortresses[owner].x == x && wizard_fortresses[owner].y == y && game_turn > 120) {
        return 0;
    }
    if (needed > 0) {
        return 0;
    }
    return 1;
}

/* Every 27-45 turns, or at once when a landmass it means to settle is threatened, rebuilds AI
   wizard `player`'s landmass plans on both planes: each landmass's status and target square, and
   the free landmass to settle. Returns 0 when it is not yet time; else nothing meaningful.
   Changed in CP 1.60 (W322AI): the computer rebuilds its landmass plans every 17 to 35 turns
   instead of 27 to 45. */
int far AI_Update_Landmass_Plans(int player)
{
    int landmass;
    int i;
    int sx;
    int sy;
    int num_cities;
    int square;
    int center_x;
    int center_y;
    int unit_type;
    int best_distance;
    int x;
    int best_x;
    int best_y;
    int distance;
    int best_landmass;
    int y;
    int threatened;
    int square_index;
    /* by plane and landmass: first the sum of the player's cities' x, then the player's unit cost */
    unsigned own_total[2][NUM_LANDMASSES];
    /* first the sum of the player's cities' y, then the other wizards' and neutrals' unit cost */
    unsigned enemy_total[2][NUM_LANDMASSES];
    int plane;

    Map_AI_Tables();
    threatened = 0;
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (landmass = 0; landmass < NUM_LANDMASSES && threatened == 0; landmass++) {
            if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_TO_SETTLE &&
                ai_square_threats[plane][ai_landmass_plans[plane][player].target_y[landmass] * MAP_WIDTH +
                ai_landmass_plans[plane][player].target_x[landmass]] != 0)
                threatened = 1;
        }
    }
    if (threatened == 1)
        ai_landmass_plan_countdown[player] = 0;
    ai_landmass_plan_countdown[player]--;
    if (ai_landmass_plan_countdown[player] > 0)
        return 0;
    ai_landmass_plan_countdown[player] = Roll_Die(10) + Roll_Die(10) + 25;
    /* the player's units but Engineers forget their orders unless they are headed for a threatened square */
    for (i = 0; i < unit_count; i++) {
        /* BUG: which of a computer wizard's units keep their orders when it rebuilds its landmass
           plans depends on unrelated bytes, not on the threat at their destination: most lose
           them, those bound for threatened squares too, while those bound for some squares, most
           of them in rows 21-22 and 34-35, keep them. plane is 2 here, left over from the loop above, so
           ai_square_threats[plane] is the next global, city_area_squares; with the AI's tables
           mapped in its address holds the end of Myrror's coastal_square_next, mostly 0, then
           both planes' coastal_square_heads, nearly all nonzero, and they are read instead. */
        if (unit_list[i].owner == player && unit_types[unit_list[i].unit_type].construction == 0 &&
            ai_square_threats[plane][unit_list[i].dest_y * MAP_WIDTH + unit_list[i].dest_x] == 0)
            unit_list[i].order = ORDER_NONE;
    }
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (landmass = 0; landmass < NUM_LANDMASSES; landmass++) {
            ai_landmass_plans[plane][player].status[landmass] = 0;
            own_total[plane][landmass] = 0;
            enemy_total[plane][landmass] = 0;
        }
    }
    /* status counts the player's cities on each landmass for now; target is their middle */
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            plane = city_list[i].plane;
            landmass = square_landmass[plane][city_list[i].y][city_list[i].x];
            if (landmass < NUM_LANDMASSES) {
                own_total[plane][landmass] += city_list[i].x;
                enemy_total[plane][landmass] += city_list[i].y;
                ai_landmass_plans[plane][player].status[landmass] =
                    ai_landmass_plans[plane][player].status[landmass] + 1;
            }
        }
    }
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (landmass = 0; landmass < NUM_LANDMASSES; landmass++) {
            num_cities = ai_landmass_plans[plane][player].status[landmass];
            if (num_cities > 0) {
                ai_landmass_plans[plane][player].target_x[landmass] = own_total[plane][landmass] / num_cities;
                ai_landmass_plans[plane][player].target_y[landmass] = enemy_total[plane][landmass] / num_cities;
            }
        }
    }
    for (i = 0; i < NUM_LANDMASSES; i++) {
        own_total[0][i] = 0;
        own_total[1][i] = 0;
        enemy_total[0][i] = 0;
        enemy_total[1][i] = 0;
    }
    /* the cost of the units on each landmass, those with Create Outpost (Settlers) left out */
    for (i = 0; i < unit_count; i++) {
        unit_type = unit_list[i].unit_type;
        if (!(unit_types[unit_type].abilities & ABILITY_CREATE_OUTPOST)) {
            plane = unit_list[i].plane;
            landmass = square_landmass[plane][unit_list[i].y][unit_list[i].x];
            if (landmass < NUM_LANDMASSES) {
                if (unit_list[i].owner == player)
                    own_total[plane][landmass] += unit_types[unit_type].cost;
                else
                    enemy_total[plane][landmass] += unit_types[unit_type].cost;
            }
        }
    }
    /* with cities: held if the player's units cost over ten times the others', else contested;
       without: to settle */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (i = 0; i < NUM_LANDMASSES; i++) {
            /* BUG: a landmass with exactly six of a computer wizard's cities and no other wizard's
               or neutral units is marked as having no targets instead of rated held or contested.
               status was cleared above and now counts the player's cities, so this test for 6 (no
               targets) meets that count. Fixed in CP 1.60 (W301AI). */
            if (ai_landmass_plans[plane][player].status[i] == LANDMASS_NO_TARGETS && enemy_total[plane][i] == 0)
                continue;
            if (ai_landmass_plans[plane][player].status[i] > 0) {
                /* BUG: a computer wizard may take a landmass full of its rivals' and neutral armies
                   for one it holds: it keeps fewer units in its cities there and gathers its army at
                   the coast. The others' cost times 10 is an unsigned int, which wraps round past
                   65535, at a cost of 6554 in all: 6600 counts as 464. */
                if (own_total[plane][i] > enemy_total[plane][i] * 10)
                    ai_landmass_plans[plane][player].status[i] = LANDMASS_HELD;
                else
                    ai_landmass_plans[plane][player].status[i] = LANDMASS_CONTESTED;
            } else {
                ai_landmass_plans[plane][player].status[i] = LANDMASS_TO_SETTLE;
            }
        }
    }
    /* a landmass to settle with an ally's city on it is avoided */
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != player && city_list[i].owner != PLAYER_NEUTRAL &&
            wizard_records[player].treaty[city_list[i].owner] == TREATY_ALLIANCE) {
            plane = city_list[i].plane;
            landmass = square_landmass[plane][city_list[i].y][city_list[i].x];
            if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_TO_SETTLE)
                ai_landmass_plans[plane][player].status[landmass] = LANDMASS_AVOID;
        }
    }
    ai_landmass_plans[PLANE_ARCANUS][player].status[0] = LANDMASS_AVOID;  /* landmass 0: none (water) */
    ai_landmass_plans[PLANE_MYRROR][player].status[0] = LANDMASS_AVOID;
    /* the new landmass to settle, with no other units on it: its unthreatened square nearest
       (center_x, center_y), give or take a random margin */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        best_distance = NO_DISTANCE;
        for (landmass = 1; landmass < NUM_LANDMASSES; landmass++) {
            if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_TO_SETTLE &&
                enemy_total[plane][landmass] == 0) {
                /* BUG: when a threat to a landmass it means to settle makes a computer wizard
                   rebuild its plans early, it is left with no new landmass to settle. threatened
                   is still 1 from that test, and this loop runs only while it is 0, so no square
                   is looked at. Fixed in CP 1.60 (W462FIX). */
                for (square = landmass_square_heads[plane][landmass]; square != -1 && threatened == 0;
                    square = landmass_square_next[plane][square]) {
                    sx = landmass_square_x[plane][square];
                    sy = landmass_square_y[plane][square];
                    square_index = sy * MAP_WIDTH + sx;
                    if (ai_square_threats[plane][square_index] == 0) {
                        /* BUG: a computer wizard's new landmass to settle is the one nearest no
                           square in particular. center_x, center_y are not set yet and hold
                           whatever the stack held. Fixed in CP 1.60 (W320AI). */
                        distance = Wrapped_Distance(sx, sy, center_x, center_y, MAP_WIDTH) + Roll_Die(20);
                        if (distance < best_distance) {
                            best_distance = distance;
                            best_x = landmass_square_x[plane][square];
                            best_y = landmass_square_y[plane][square];
                            best_landmass = landmass;
                        }
                    }
                }
            }
        }
        if (best_distance < NO_DISTANCE) {
            ai_new_landmass[plane][player] = best_landmass;
            ai_new_landmass_x[plane][player] = best_x;
            ai_new_landmass_y[plane][player] = best_y;
        } else {
            ai_new_landmass[plane][player] = 0;
        }
    }
    /* a landmass held, contested or avoided whose target is threatened or off it gets the
       unthreatened square nearest the old target, or is avoided */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (landmass = 1; landmass < NUM_LANDMASSES; landmass++) {
            if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_CONTESTED ||
                ai_landmass_plans[plane][player].status[landmass] == LANDMASS_HELD ||
                ai_landmass_plans[plane][player].status[landmass] == LANDMASS_AVOID) {
                x = ai_landmass_plans[plane][player].target_x[landmass];
                y = ai_landmass_plans[plane][player].target_y[landmass];
                if (ai_square_threats[plane][y * MAP_WIDTH + x] == 0 && square_landmass[plane][y][x] == landmass)
                    continue;
                best_distance = NO_DISTANCE;
                for (square = landmass_square_heads[plane][landmass]; square != -1;
                    square = landmass_square_next[plane][square]) {
                    distance = Wrapped_Distance(landmass_square_x[plane][square],
                        landmass_square_y[plane][square], x, y, MAP_WIDTH);
                    if (distance < best_distance) {
                        sx = landmass_square_x[plane][square];
                        sy = landmass_square_y[plane][square];
                        threatened = ai_square_threats[plane][sy * MAP_WIDTH + sx];
                        if (threatened == 0) {
                            best_distance = distance;
                            best_x = landmass_square_x[plane][square];
                            best_y = landmass_square_y[plane][square];
                            best_landmass = landmass;
                        }
                    }
                }
                if (best_distance < NO_DISTANCE) {
                    ai_landmass_plans[plane][player].target_x[landmass] = best_x;
                    ai_landmass_plans[plane][player].target_y[landmass] = best_y;
                } else {
                    ai_landmass_plans[plane][player].target_x[landmass] = 0;
                    ai_landmass_plans[plane][player].target_y[landmass] = 0;
                    ai_landmass_plans[plane][player].status[landmass] = LANDMASS_AVOID;
                }
            }
        }
    }
    /* a landmass to settle gets an unthreatened coastal square, by a random margin nearest its
       old target, or is avoided */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (landmass = 1; landmass < NUM_LANDMASSES; landmass++) {
            if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_TO_SETTLE) {
                x = ai_landmass_plans[plane][player].target_x[landmass];
                y = ai_landmass_plans[plane][player].target_y[landmass];
                best_distance = NO_DISTANCE;
                for (square = coastal_square_heads[plane][landmass]; square != -1;
                    square = coastal_square_next[plane][square]) {
                    sx = coastal_square_x[plane][square];
                    sy = coastal_square_y[plane][square];
                    if (ai_square_threats[plane][sy * MAP_WIDTH + sx] == 0) {
                        distance = Wrapped_Distance(sx, sy, x, y, MAP_WIDTH) + Roll_Die(20);
                        if (distance < best_distance) {
                            best_distance = distance;
                            best_x = coastal_square_x[plane][square];
                            best_y = coastal_square_y[plane][square];
                            best_landmass = landmass;
                        }
                    }
                }
                if (best_distance < NO_DISTANCE) {
                    ai_landmass_plans[plane][player].target_x[landmass] = best_x;
                    ai_landmass_plans[plane][player].target_y[landmass] = best_y;
                } else {
                    ai_landmass_plans[plane][player].target_x[landmass] = 0;
                    ai_landmass_plans[plane][player].target_y[landmass] = 0;
                    ai_landmass_plans[plane][player].status[landmass] = LANDMASS_AVOID;
                }
            }
        }
    }
    /* with a landmass to attack, a held landmass's target is its unthreatened coastal square
       nearest the middle of the attacked landmass's coast */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        if (ai_target_landmass[plane][player] == 0)
            continue;
        for (landmass = 1; landmass < NUM_LANDMASSES; landmass++) {
            if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_HELD) {
                center_x = 0;
                center_y = 0;
                square_index = 0;  /* here the count of coastal squares */
                for (square = coastal_square_heads[plane][ai_target_landmass[plane][player]];
                    square != -1; square = coastal_square_next[plane][square]) {
                    center_x += coastal_square_x[plane][square];
                    center_y += coastal_square_y[plane][square];
                    square_index++;
                }
                center_x /= square_index;
                center_y /= square_index;
                best_distance = NO_DISTANCE;
                for (square = coastal_square_heads[plane][landmass]; square != -1;
                    square = coastal_square_next[plane][square]) {
                    distance = Wrapped_Distance(coastal_square_x[plane][square],
                        coastal_square_y[plane][square], center_x, center_y, MAP_WIDTH);
                    if (distance < best_distance) {
                        sx = coastal_square_x[plane][square];
                        sy = coastal_square_y[plane][square];
                        if (ai_square_threats[plane][sy * MAP_WIDTH + sx] == 0) {
                            best_distance = distance;
                            best_x = sx;
                            best_y = sy;
                        }
                    }
                }
                if (best_distance < NO_DISTANCE) {
                    ai_landmass_plans[plane][player].target_x[landmass] = best_x;
                    ai_landmass_plans[plane][player].target_y[landmass] = best_y;
                }
            }
        }
    }
    Map_EMM_Data();
}

/* Rebuilds ai_square_threats on both planes for wizard `player`: a tenth of the rating of each
   unit not the player's (AI_THREAT_AT_PEACE where its owner is not hostile to the player) and of
   each standing lair's guards, AI_THREAT_SITE on each city, lair and node, 1 more for a city not
   the player's.
   Changed in CP 1.60 (W316AI): each square's threat adds up its units' and lair guards' ratings in
   full instead of in tenths. */
void far AI_Build_Square_Threats(int player)
{
    int num_squares;
    int owner;
    int square;
    int at_peace[NUM_PLAYERS];  /* by wizard: wizard pact, alliance, peace treaty or hostility below 2 */
    register int i;
    int plane;

    Map_AI_Tables();
    for (i = 0; i < NUM_PLAYERS; i++) {
        if (wizard_records[player].treaty[i] == TREATY_WIZARD_PACT ||
            wizard_records[player].treaty[i] == TREATY_ALLIANCE ||
            wizard_records[player].peace_turns[i] > 0 || wizard_records[player].hostility[i] < HOSTILITY_HOSTILE)
            at_peace[i] = 1;
        else
            at_peace[i] = 0;
    }
    num_squares = MAP_WIDTH * MAP_HEIGHT;
    for (plane = 0; plane < NUM_PLANES; plane++)
        for (i = 0; i < num_squares; i++)
            ai_square_threats[plane][i] = 0;
    for (i = 0; i < unit_count; i++) {
        /* BUG: the units disbanded as too cheap at the end of a turn, from turn 100, still count as
           threats in the computer players' turn, on the Arcanus square at their place, whichever
           plane they were on. A dead unit's owner is -1 until Delete_Dead_Units deletes it, which
           is not tested here, AI_Take_Overland_Turn has put these on plane 0, and at_peace[-1]
           below lies outside the table. A unit killed during the computer players' turn, by an
           overland spell say, keeps plane -1, so its threat goes not on its square but where
           ai_square_threats[-1], path_cache, points. */
        owner = unit_list[i].owner;
        if (owner == player)
            continue;
        if (unit_list[i].owner == player)  /* tested twice, as in the original */
            continue;
        plane = unit_list[i].plane;
        square = unit_list[i].y * MAP_WIDTH + unit_list[i].x;
        ai_square_threats[plane][square] += Unit_Rating(i) / 10;
        if (at_peace[owner] == 1)
            ai_square_threats[plane][square] = ai_square_threats[plane][square] | AI_THREAT_AT_PEACE;
    }
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].guard1_count > 0) {
            plane = lair_sites[i].plane;
            square = lair_sites[i].y * MAP_WIDTH + lair_sites[i].x;
            ai_square_threats[plane][square] += Unit_Type_Rating(lair_sites[i].guard1_unit_type) / 10 *
                (lair_sites[i].guard1_count & 15);
            ai_square_threats[plane][square] += Unit_Type_Rating(lair_sites[i].guard2_unit_type) / 10 *
                (lair_sites[i].guard2_count & 15);
        }
    }
    for (i = 0; i < city_count; i++) {
        plane = city_list[i].plane;
        square = city_list[i].y * MAP_WIDTH + city_list[i].x;
        ai_square_threats[plane][square] = ai_square_threats[plane][square] | AI_THREAT_SITE;
        if (city_list[i].owner != player)
            ai_square_threats[plane][square]++;
    }
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].active != 0) {
            plane = lair_sites[i].plane;
            square = lair_sites[i].y * MAP_WIDTH + lair_sites[i].x;
            ai_square_threats[plane][square] = ai_square_threats[plane][square] | AI_THREAT_SITE;
        }
    }
    for (i = 0; i < NUM_NODES; i++) {
        plane = magic_nodes[i].plane;
        square = magic_nodes[i].y * MAP_WIDTH + magic_nodes[i].x;
        ai_square_threats[plane][square] = ai_square_threats[plane][square] | AI_THREAT_SITE;
    }
}

/* Chooses, on each plane, the landmass AI wizard `player` attacks (ai_target_landmass) when it has none or
   the old one no longer serves: at random, weighted toward near ones with cities of its war enemy (else
   neutral cities), failing that toward large landmasses.
   Changed in CP 1.60 (W297AI): the landmass of the fortress of a wizard the computer is at its
   fiercest hostility with gets 5000 instead of 1000 added to its weight.
   Changed in CP 1.60 (W361AI): a target landmass where the computer's stack finds nothing weak
   enough to attack is chosen anew at once, as one with nothing left to take is, and neither can be
   chosen as the new target.
   Changed in CP 1.60 (W414AI): a landmass holding the enemy's cities weighs (5000 + 500 for each
   enemy city and 50 for each neutral one) / distance instead of (2000 - 100 for each enemy city and
   10 for each neutral one) / distance. */
void far AI_Choose_Target_Landmass(int player)
{
    int center_x;
    int center_y;
    int plane;
    int nearest;
    int landmass;
    int square;          /* also the weights' total */
    int x;
    int y;
    int distance;        /* first the count of the player's cities on the plane */
    int target_landmass;
    int rechoose;
    /* the first wizard the player is at war with or that casts Fire Elemental (90), perhaps the player
       itself; -1 none */
    int enemy;
    int owner;
    /* by owner the cities on target_landmass; then by landmass, 10 for each of enemy's cities, 1 for each
       neutral one */
    int cities[NUM_LANDMASSES];
    int weights[NUM_LANDMASSES];     /* by landmass */
    int i;

    enemy = -1;
    Map_AI_Tables();
    for (i = 0; i < num_players && enemy == -1; i++) {
        /* BUG: a computer wizard does not aim its attacks at a wizard casting Spell of Mastery
           unless it is at war with it. The test is for casting_spell SPELL_FIRE_ELEMENTAL (90), a
           combat spell no wizard casts overland, where SPELL_SPELL_OF_MASTERY was meant.
           Fixed in CP 1.60 (W295AI). */
        if (wizard_records[player].treaty[i] >= TREATY_WAR || wizard_records[i].casting_spell == SPELL_FIRE_ELEMENTAL)
            enemy = i;
    }
    for (plane = 0; plane < NUM_PLANES; plane++) {
        rechoose = 0;
        target_landmass = ai_target_landmass[plane][player];
        if (target_landmass == 0) {
            rechoose = 1;
        } else {
            switch (ai_landmass_plans[plane][player].status[target_landmass]) {
            case LANDMASS_CONTESTED:
            case LANDMASS_TO_SETTLE:
                rechoose = 0;
                break;
            case LANDMASS_NO_TARGETS:
                rechoose = 1;
                break;
            case LANDMASS_HELD:
            case LANDMASS_AVOID:
            case LANDMASS_STAGING:
                /* kept while it holds a city of the enemy, else of the neutrals or a hostile wizard */
                for (i = 0; i < NUM_PLAYERS; i++)
                    cities[i] = 0;
                for (i = 0; i < city_count; i++) {
                    /* BUG: a computer wizard can keep attacking a landmass for a city on the other
                       plane at the same place. The city's plane is not tested, so a city under a
                       square of target_landmass on either plane counts as on it. Fixed in CP 1.60. */
                    if (square_landmass[plane][city_list[i].y][city_list[i].x] == target_landmass &&
                        city_list[i].owner != player) {
                        owner = city_list[i].owner;
                        cities[owner]++;
                    }
                }
                if (enemy > -1) {
                    if (cities[enemy] == 0)
                        rechoose = 1;
                    else
                        rechoose = 0;
                } else {
                    rechoose = 1;
                    if (cities[PLAYER_NEUTRAL] > 0) {
                        rechoose = 0;
                    } else {
                        for (i = 0; i < num_players && rechoose == 1; i++) {
                            if (wizard_records[player].hostility[i] >= HOSTILITY_HOSTILE && cities[i] > 0)
                                rechoose = 0;
                        }
                    }
                }
                break;
            }
        }
        if (rechoose == 1) {
            for (i = 0; i < NUM_LANDMASSES; i++) {
                weights[i] = 0;
                cities[i] = 0;
            }
            /* the middle of the player's cities on the plane, else its fortress */
            center_x = 0;
            center_y = 0;
            distance = 0;
            for (i = 0; i < city_count; i++) {
                if (city_list[i].plane == plane) {
                    owner = city_list[i].owner;
                    /* BUG: an enemy or neutral city on a landmass numbered 60 or more (numbers are
                       not reused when landmasses merge) overwrites what a computer wizard is working
                       out when it chooses a landmass to attack. Unlike elsewhere in the AI, the
                       landmass is not checked to be below 60, so the count goes past the end of
                       cities[], into this routine's other locals. */
                    if (owner == player) {
                        center_x += city_list[i].x;
                        center_y += city_list[i].y;
                        distance++;
                    } else if (enemy > -1) {
                        if (owner == enemy)
                            cities[square_landmass[plane][city_list[i].y][city_list[i].x]] += 10;
                        else if (owner == PLAYER_NEUTRAL)
                            cities[square_landmass[plane][city_list[i].y][city_list[i].x]]++;
                    } else if (owner == PLAYER_NEUTRAL) {
                        cities[square_landmass[plane][city_list[i].y][city_list[i].x]]++;
                    }
                }
            }
            if (distance == 0) {
                center_x = wizard_fortresses[player].x;
                center_y = wizard_fortresses[player].y;
            } else {
                center_x /= distance;
                center_y /= distance;
            }
            for (landmass = 1; landmass < NUM_LANDMASSES; landmass++) {
                square = coastal_square_heads[plane][landmass];
                nearest = NO_DISTANCE;
                while (square != -1) {
                    x = coastal_square_x[plane][square];
                    y = coastal_square_y[plane][square];
                    /* BUG: a computer wizard can rate a landmass with a guarded coast as next door
                       when it chooses one to attack. Only an unthreatened square's distance is
                       measured, but the test below is made for every square, so a threatened one
                       counts at the last distance measured (at first the player's city count). */
                    if (ai_square_threats[plane][y * MAP_WIDTH + x] == 0)
                        distance = Wrapped_Distance(x, y, center_x, center_y, MAP_WIDTH);
                    if (distance < nearest)
                        nearest = distance;
                    square = coastal_square_next[plane][square];
                }
                if (nearest == 0)
                    nearest = 1;
                if (enemy > -1) {
                    if (cities[landmass] > 0) {
                        weights[landmass] = (2000 - cities[landmass] * 10) / nearest;
                        if (weights[landmass] < 10)
                            weights[landmass] = 10;
                    }
                    if (wizard_records[player].hostility[enemy] == HOSTILITY_ALL_OUT_WAR &&
                        wizard_fortresses[enemy].plane == plane &&
                        square_landmass[plane][wizard_fortresses[enemy].y][wizard_fortresses[enemy].x] == landmass)
                        weights[landmass] += 1000;
                } else {
                    weights[landmass] = cities[landmass] * 1000 / nearest;
                    if (cities[landmass] > 0 && weights[landmass] < 10)
                        weights[landmass] = 10;
                }
            }
            square = 0;
            for (i = 0; i < NUM_LANDMASSES; i++)
                square += weights[i];
            if (square == 0) {
                /* no city to attack: any landmass of 10 squares or more not held, without targets
                   or the player's fortress, by its size */
                for (i = 0; i < NUM_LANDMASSES; i++) {
                    /* BUG: with no city to attack, a computer wizard never chooses the landmass under
                       its fortress's square on the plane without its fortress. The fortress's
                       plane is not tested. Fixed in CP 1.60. */
                    if (ai_landmass_plans[plane][player].status[i] != LANDMASS_HELD &&
                        ai_landmass_plans[plane][player].status[i] != LANDMASS_NO_TARGETS &&
                        (wizard_fortresses[player].active == 0 ||
                         square_landmass[plane][wizard_fortresses[player].y][wizard_fortresses[player].x] != i)) {
                        for (square = landmass_square_heads[plane][i]; square != -1;
                            square = landmass_square_next[plane][square])
                            weights[i]++;
                        if (weights[i] < 10)
                            weights[i] = 0;
                    }
                }
            }
            square = 0;
            for (i = 0; i < NUM_LANDMASSES; i++)
                square += weights[i];
            if (square == 0)
                ai_target_landmass[plane][player] = 0;
            else
                ai_target_landmass[plane][player] = Pick_By_Weight(weights, NUM_LANDMASSES);
        }
    }
}

/* Clears the orders of every unit of computer wizard `player` but those with Construction
   (Engineers), so that it gives them new ones after a treaty or peace treaty with the human player
   (Set_Treaty, Make_Peace_Treaty); does nothing for the human player. */
int far AI_Clear_Unit_Orders(int player)
{
    int i;

    if (player == PLAYER_HUMAN)
        return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && unit_types[unit_list[i].unit_type].construction == 0)
            unit_list[i].order = ORDER_NONE;
    }
}
