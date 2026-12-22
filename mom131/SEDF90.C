/* FUN_EE3D2: if FUN_785E8 permits, clears f_0B and switches the plane of units at ai_own_groups[n]'s x, y, plane, then sets ai_own_groups[n].f_04 to -1.
   FUN_EE7ED: if AI_Group_May_Leave_City allows it, sets matching units' f_0B to 3 and f_09/f_0A to a, b when the record has flag 0x10 or Unit_Is_Flying or Unit_Can_Cross_Water succeeds (else f_0B to 1), then sets ai_own_groups[n].f_04 to -1.
   FUN_EF84A: finds the nearest listed tile in the input's region with a nonzero, unoccupied tile in its 3 by 3 neighborhood, or returns the input coordinates.
   FUN_EF9B6: finds the nearest valid tile in the given region within ten tiles, wrapping x, or returns the input coordinates.
   FUN_EFACC: finds an adjacent valid unoccupied location on the given plane, wrapping x.
   FUN_EFB62: marks regions used by g_8FB4 bits, ai_own_groups/enemy_groups records and the owner's city_list cities on plane p, then finds the free (ai_square_threats 0) tile of an unused region nearest (x0, y0), storing it and returning 1, or storing (x0, y0) and returning 0.
   FUN_EFDBD: sums the strength at x, y, plane: FUN_98918(f_05) / 10 for each unit_list unit there not owned by skip, plus Unit_Type_Rating / 10 times the low-nibble counts of both guard groups of each f_03 == 1 lair_sites site there.
   FUN_F034B: marks regions used by ai_own_groups records with a positive ai_landmass_surplus count, then finds the first tile around (x, y) on plane p (from the last record's plane) in an unused region, allowed by g_8FB4 when ai_own_groups[n] has flag 0x80, and free in ai_square_threats, storing it in *outx, *outy and returning 1, else returning 0.
   FUN_F05E0: finds the first Square_Is_Land-valid tile around (p1, p2) on plane p3 that is not the centre and not within one tile of a unit_list unit, an f_03 == 1 lair_sites site or a city_list city there, storing it in *p4, *p5 and returning 1, else returning 0.
   FUN_F086F: selects up to nine random records matching a type within a budget, returning their indices and count.
   FUN_F0AB2: counts down player n's ai_landmass_plan_countdown timer and, when it runs out, rebuilds n's ai_landmass_plans per-region status and target x, y on both planes from city_list and unit_list strengths, then picks free target tiles from the landmass_square_heads and coastal_square_heads tile lists.
   FUN_F1A3B: rebuilds the ai_square_threats tile maps of both planes for player p: adds FUN_98918(i) / 10 for each unit_list unit not p's (0x4000 if its owner is flagged as weak by f_158, f_4B0 or f_49E) and the Unit_Type_Rating / 10 guard strength of each lair_sites site, sets 0x8000 on every city_list, occupied lair_sites and magic_nodes tile, adding 1 for city_list records not p's.
   FUN_F1EA4: for each plane, checks player n's ai_target_landmass_arcanus target region against its ai_landmass_plans status and a hostile player, and if it must be replaced, weights every region by enemy city_list presence and Wrapped_Distance distance from n's centre (else by free landmass_square_heads tiles) and picks a new one with FUN_06F96.
   AI_Group_Settle: orders the AI group's Create Outpost units to settle and the rest to patrol.
   AI_Group_Purify: orders every unit of the AI group to purify.
   AI_Group_Wait: unless AI_Group_May_Leave_City keeps the group in its city, orders its units to wait 10 turns.
   AI_Group_Meld: orders the AI group's Meld With Node units to meld and the rest to patrol.
   AI_Group_Patrol: orders every unit of the AI group to patrol.
   AI_Group_Send_Settlers: unless AI_Group_May_Leave_City keeps the group in its city, sends its Create Outpost units to x, y while two limits last, each settler spending them twice, and sets the rest to patrol.
   AI_Group_Send_Some_Patrol_Rest: unless AI_Group_May_Leave_City keeps the group in its city, sends its units to x, y while two limits last and sets the rest to patrol.
   AI_Group_Send_Escorted_Settlers: unless AI_Group_May_Leave_City keeps the group in its city, sends its Create Outpost units to x, y with up to a third of its non-transport units as escort.
   AI_Group_Send_Combat_Units: unless AI_Group_May_Leave_City keeps the group in its city, sends up to count of its units that are no settler, engineer, transport or melder to x, y.
   AI_Group_Attack: sends the AI group's units but its Create Outpost ones to attack x, y, unless the first unit there is of a wizard `player` has a treaty or peace with, or AI_Group_May_Leave_City keeps the group in its city.
   AI_Group_Send_Engineers: unless AI_Group_May_Leave_City keeps the group in its city, sends its engineers to x, y.
   AI_Group_Send_Non_Transports: sends the AI group's non-transport units to x, y.
   AI_Group_Send_To_Join: unless AI_Group_May_Leave_City keeps the group in its city, sends its units but its Create Outpost ones to x, y, as many as the square's nine places leave room for.
   AI_Group_Send_Melders: unless AI_Group_May_Leave_City keeps the group in its city, sends its Meld With Node units to x, y, with one non-transport escort unless that would leave a small city garrison.
   AI_Group_Build_Road: unless AI_Group_May_Leave_City keeps the group in its city, orders its engineers to build a road from its square to x, y.
   AI_Group_Send_Non_Settlers: unless AI_Group_May_Leave_City keeps the group in its city, sends up to count of its units but its Create Outpost ones to x, y.
   AI_Group_Send_Transports: sends the AI group's transports to x, y.
   Nearest_Human_Unit_Distance: returns the least distance (the larger of x and y difference, not wrapping) from x, y to a unit of the human player on the plane, at most 100.
   Enemy_Group_On_Landmass: returns 1 if an enemy group stands on the landmass, else 0.
   AI_Find_Free_Node_City: finds a city of the wizard from which AI_Landmass_Has_Node_To_Meld sees a free node on its landmass, the summoning circle's first.
   AI_Landmass_Has_Node_To_Meld: returns 1 if the city's landmass holds a node not the player's, unguarded and free of enemy groups, and the player has no Meld With Node unit there.
   AI_Count_Group_Units: counts the units on the square of one of the AI's own groups.
   Count_Units_Near_Square: counts the units on a square and the eight around it.
   AI_Group_May_Leave_City: returns 1 if units may leave the square: no city there, or the city has 1-3 fighting units there (by game_difficulty) and is not their wizard's fortress after turn 120.
   AI_Clear_Unit_Orders: clears the orders of an AI player's units but its Engineers'. */
#include "MOM.H"
/* Orders the Create Outpost units of AI group `group` to settle (order 10) and its other units to
   patrol (1), and marks the group as given orders (strength -1). */
void far AI_Group_Settle(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x20) {  /* Create Outpost */
                unit_list[i].order = 10;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Orders every unit of AI group `group` to purify its square (order 8) and marks the group as
   given orders. */
void far AI_Group_Purify(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            unit_list[i].order = 8;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Orders every unit of AI group `group` to wait for 10 turns (AI order 11, counted in dest_x), as
   the group's order too. Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Wait(register int group)
{
    register int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            unit_list[i].order = 11;
            unit_list[i].dest_x = 10;
        }
    }
    ai_own_groups[group].strength = -1;
    ai_own_groups[group].group_order = 11;
}

/* Orders the Meld With Node units of AI group `group` to meld with the node they stand on
   (order 9) and its other units to patrol (1), and marks the group as given orders. */
void far AI_Group_Meld(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x400) {  /* Meld With Node */
                unit_list[i].order = 9;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Orders every unit of AI group `group` to patrol (order 1). Unlike the others here, it does not
   mark the group as given orders. */
void far AI_Group_Patrol(int group)
{
    int i;
    int x, y, plane;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            unit_list[i].order = 1;
        }
    }
}

void far FUN_EE3D2(register int n)
{
    int x, y, p;
    register int i;
    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_785E8(x, y, p) == 1) {
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
                unit_list[i].order = 0;
                unit_list[i].plane = 1 - unit_list[i].plane;
            }
        }
        ai_own_groups[n].strength = -1;
    }
}

/* Sends the Create Outpost units of AI group `group` to dest_x, dest_y (order 3). Both passes
   test for Create Outpost, as in the original, so the first spends one of each limit per settler
   and the second sends a settler on only while what is left lasts, ordering the rest to patrol.
   Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_Settlers(int group, int dest_x, int dest_y, int limit1, int limit2)
{
    int x;
    int y;
    int plane;
    int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            (unit_types[unit_list[i].unit_type].abilities & 0x20)) {  /* Create Outpost */
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            limit1--;
            limit2--;
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            (unit_types[unit_list[i].unit_type].abilities & 0x20)) {
            if (limit1 > 0 && limit2 > 0) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
                limit1--;
                limit2--;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends units of AI group `group` to dest_x, dest_y (order 3) while both limits stay positive,
   each unit spending one of each, and orders the rest to patrol. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_Some_Patrol_Rest(register int group, int dest_x, int dest_y, int limit1, int limit2)
{
    int x, y, plane;
    register int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (limit1 > 0 && limit2 > 0) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
                limit1--;
                limit2--;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

int far FUN_EE7ED(register int n, int a, int b)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (AI_Group_May_Leave_City(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            if ((ai_own_groups[n].flags & 0x10) || Unit_Is_Flying(i) || Unit_Can_Cross_Water(i)) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = a;
                unit_list[i].dest_y = b;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[n].strength = -1;
}

/* Sends the Create Outpost units of AI group `group` to dest_x, dest_y (order 3), escorted by up
   to a third of the group's units that are no transport. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_Escorted_Settlers(int group, int dest_x, int dest_y)
{
    int x;
    int y;
    int plane;
    int escorts;
    int max_escorts;
    register int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    max_escorts = AI_Count_Group_Units(group) / 3;
    escorts = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x != x) continue;
        if (unit_list[i].y != y) continue;
        if (unit_list[i].plane != plane) continue;
        if (unit_types[unit_list[i].unit_type].abilities & 0x20) {  /* Create Outpost */
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        } else if (unit_types[unit_list[i].unit_type].transport_capacity == 0 && escorts < max_escorts) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            escorts++;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends up to `count` units of AI group `group` to dest_x, dest_y (order 3): those without Create
   Outpost or Meld With Node that are no engineer or transport. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_Combat_Units(int group, int dest_x, int dest_y, int count)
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
            !(unit_types[unit_list[i].unit_type].abilities & 0x20) &&
            unit_types[unit_list[i].unit_type].construction == 0 &&
            unit_types[unit_list[i].unit_type].transport_capacity == 0 &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x400)) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            count--;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the units of AI group `group` but its Create Outpost ones to attack dest_x, dest_y on its
   plane (order 3). Returns 0, ordering nothing, if the first unit there belongs to a wizard (not
   the neutral player 5) that `player` has a wizard pact, alliance or peace with, or if AI_Group_May_Leave_City
   keeps the group in its city. */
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
    if (found == 1 && owner != player && owner != 5 &&
        (wizard_records[player].peace_turns[owner] != 0 || wizard_records[player].treaty[owner] == 1 ||
         wizard_records[player].treaty[owner] == 2)) {
        return 0;
    }
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x20)) {  /* Create Outpost */
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the engineers (construction > 0) of AI group `group` to dest_x, dest_y (order 3).
   Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_Engineers(register int group, int dest_x, int dest_y)
{
    int x, y, plane;
    register int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].construction > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the units of AI group `group` that are no transport to dest_x, dest_y (order 3), without
   asking AI_Group_May_Leave_City about the city's garrison. */
void far AI_Group_Send_Non_Transports(register int group, int dest_x, int dest_y)
{
    int x, y, plane;
    register int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].transport_capacity == 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends units of AI group `group` but its Create Outpost ones to dest_x, dest_y (order 3), as many
   as the 9 places of a square leave after the AI groups already there. The count of those groups
   runs to unit_count, not ai_num_own_groups, as in the original. Returns 0, ordering nothing, if
   AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_To_Join(register int group, int dest_x, int dest_y)
{
    int x, y, plane, room;
    register int i;

/* Returns 1 if city's landmass holds a node not player's, unguarded and with no enemy group
   on it, and player has no Meld With Node unit (ability 0x400) on that landmass yet. */
    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    room = 9;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (ai_own_groups[i].x == dest_x && ai_own_groups[i].y == dest_y)
            room -= ai_own_groups[i].num_units;
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x20) && room > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            room--;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the Meld With Node units of AI group `group` to dest_x, dest_y (order 3) with one unit
   that is no transport as escort, unless the group stands in a city with fewer than 3 units.
   Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_Melders(int group, int dest_x, int dest_y)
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
            if (unit_types[unit_list[i].unit_type].abilities & 0x400) {  /* Meld With Node */
                unit_list[i].order = 3;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
            } else if (unit_types[unit_list[i].unit_type].transport_capacity == 0 && escort_sent == 0) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = dest_x;
                unit_list[i].dest_y = dest_y;
                escort_sent = 1;
            }
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Returns the number of units on (x, y) and the eight squares around it on the plane
   (no wrapping at the map's edge). */
/* Orders the engineers (construction > 0) of AI group `group` to build a road from the group's
   square to dest_x, dest_y (order 2). Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group
   in its city. */
int far AI_Group_Build_Road(register int group, int dest_x, int dest_y)
{
    int x, y, plane;
    register int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].construction > 0) {
            unit_list[i].order = 2;
            unit_list[i].road_from_x = x;
            unit_list[i].road_from_y = y;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends up to `count` units of AI group `group` but its Create Outpost ones to dest_x, dest_y
   (order 3). Returns 0, ordering nothing, if AI_Group_May_Leave_City keeps the group in its city. */
int far AI_Group_Send_Non_Settlers(register int group, int dest_x, int dest_y, int count)
{
    int x, y, plane;
    register int i;

/* Returns 1 if units may leave the AI group's square (x, y, plane): it holds no city, or the
   city has 1-3 fighting units there (by game_difficulty, the group's own counted) and is
   not their wizard's fortress after turn 120. The group is not used. */
    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    if (AI_Group_May_Leave_City(group, x, y, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x20) && count > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
            count--;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Sends the transports (transport_capacity > 0) of AI group `group` to dest_x, dest_y
   (order 3). */
void far AI_Group_Send_Transports(register int group, int dest_x, int dest_y)
{
    int x, y, plane;
    register int i;

    x = ai_own_groups[group].x;
    y = ai_own_groups[group].y;
    plane = ai_own_groups[group].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
            unit_types[unit_list[i].unit_type].transport_capacity > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = dest_x;
            unit_list[i].dest_y = dest_y;
        }
    }
    ai_own_groups[group].strength = -1;
}

/* Returns the distance from x, y to the nearest unit of the human player (wizard 0) on `plane`,
   the larger of the column and row differences without wrapping, at most 100. */
int far Nearest_Human_Unit_Distance(int x, int y, int plane)
{
    int nearest, distance, dy;
    register int i, dx;
    nearest = 100;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == 0 && unit_list[i].plane == plane) {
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

/* Clears the orders of every unit of the AI player but its Engineers', so that they are given
   new ones after a treaty with the human player changes; does nothing for the human player.
   Declared int with only the early return 0, as the bytes need. */
void far FUN_EF84A(int p1, int p2, int p3, int * p4, int * p5)
{
    int dy, bestx, besty, x, y, dist, best, k, region, found;
    register int plane = p3, dx;
    region = square_landmass[plane][p2][p1];
    best = 2000;
    for (k = coastal_square_heads[plane][region]; k != -1; k = coastal_square_next[plane][k]) {
        x = coastal_square_x[plane][k];
        y = coastal_square_y[plane][k];
        found = 0;
        for (dy = -1; dy < 2 && found == 0; dy++) {
            for (dx = -1; dx < 2 && found == 0; dx++) {
                if (square_landmass[plane][dy + y][dx + x] != 0 &&
                    ai_square_threats[plane][(dy + y) * 60 + dx + x] == 0)
                    found = 1;
            }
        }
        if (found == 1) {
            dist = Wrapped_Distance(x, y, p1, p2, 60);
            if (dist < best) {
                best = dist;
                bestx = x;
                besty = y;
            }
        }
    }
    if (best != 2000) {
        *p4 = bestx;
        *p5 = besty;
    } else {
        *p4 = p1;
        *p5 = p2;
    }
}

int far FUN_EF9B6(int x, int y, int p, int region, int *outx, int *outy)
{
    int bestx, besty, distance, best, dx, dy, i;
    register int xx, yy;
    best = 2000;
    for (yy = y - 10; yy < y + 11; yy++) {
        if (yy > 0 && yy < 40) {
            for (i = x - 10; i < x + 11; i++) {
                xx = i;
                if (xx < 0) xx += 60;
                if (xx >= 60) xx -= 60;
                if (Square_Is_Land(xx, yy, p) == 1 && square_landmass[p][yy][xx] == region) {
                    dx = abs(xx - x);
                    dy = abs(yy - y);
                    distance = dx > dy ? dx : dy;
                    if (distance < best) {
                        best = distance;
                        bestx = xx;
                        besty = yy;
                    }
                }
            }
        }
    }
    if (best != 2000) {
        *outx = bestx;
        *outy = besty;
        return 1;
    } else {
        *outx = x;
        *outy = y;
        return 0;
    }
}

int far FUN_EFACC(int x, int y, int p, int *outx, int *outy)
{
    int i;
    register int xx, yy;
    for (yy = y - 1; yy < y + 2; yy++) {
        if (yy > 0 && yy < 40) {
            for (i = x - 1; i < x + 2; i++) {
                xx = i;
                if (xx < 0) xx += 60;
                if (xx >= 60) xx -= 60;
                if (Square_Is_Land(xx, yy, p) == 1 && ai_square_threats[p][yy * 60 + xx] == 0) {
                    *outx = xx;
                    *outy = yy;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int far FUN_EFB62(int owner, int x0, int y0, int p, int *outx, int *outy)
{
    int region, best, bestx, besty, dist, dx, dy, x, y;
    char used[60];
    register int i;

    for (i = 0; i < 60; i++) {
        if (Near_Test_Bit(i, &g_8FB4[p][i]))
            used[i] = 1;
        else
            used[i] = 0;
    }
    for (i = 0; i < ai_num_own_groups; i++) {
        if ((ai_own_groups[i].flags & 0x80) && (int)ai_own_groups[i].landmass < 60)
            used[ai_own_groups[i].landmass] = 1;
    }
    for (i = 0; i < ai_num_enemy_groups; i++) {
        if ((int)enemy_groups[i].f_03 < 60)
            used[enemy_groups[i].f_03] = 1;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == owner && city_list[i].plane == p) {
            region = square_landmass[p][city_list[i].y][city_list[i].x];
            if (region < 60)
                used[region] = 1;
        }
    }
    used[0] = 1;
    best = 1000;
    for (y = 2; y < 38; y++) {
        for (x = 2; x < 58; x++) {
            region = square_landmass[p][y][x];
            if (used[region] == 0 && ai_square_threats[p][y * 60 + x] == 0) {
                dx = abs(x0 - x);
                dy = abs(y0 - y);
                dist = (dx > dy) ? dx : dy;
                if (dist < best) {
                    best = dist;
                    bestx = x;
                    besty = y;
                }
            }
        }
    }
    if (best != 1000) {
        *outx = bestx;
        *outy = besty;
        return 1;
    } else {
        *outx = x0;
        *outy = y0;
        return 0;
    }
}

int far FUN_EFDBD(int skip, int x, int y, int plane)
{
    int total;
    int i;
    total = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != skip && unit_list[i].x == x && unit_list[i].y == y
            && unit_list[i].plane == plane) {
            total += FUN_98918(unit_list[i].unit_type) / 10;
        }
    }
    for (i = 0; i < 0x66; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].x == x && lair_sites[i].y == y
            && lair_sites[i].plane == plane) {
            total += Unit_Type_Rating(lair_sites[i].guard1_unit_type) / 10 * (lair_sites[i].guard1_count & 0xF);
            total += Unit_Type_Rating(lair_sites[i].guard2_unit_type) / 10 * (lair_sites[i].guard2_count & 0xF);
        }
    }
    return total;
}

/* Returns 1 if an enemy group stands on the landmass (enemy_groups f_03, a square_landmass
   region), else 0. */
int far Enemy_Group_On_Landmass(int landmass)
{
    int i;
    for (i = 0; i < ai_num_enemy_groups; i++) {
        if (enemy_groups[i].f_03 == landmass)
            return 1;
    }
    return 0;
}

/* Looks for a city of `player` from which AI_Landmass_Has_Node_To_Meld finds a free node on its landmass: the city of
   the summoning circle first, then the player's others. Returns 1 and the city in *city_out, else
   0. As in the original, it stores the summoning circle's city (or, with none, the player number)
   even when another city passes. */
int far AI_Find_Free_Node_City(int player, int *city_out)
{
    int city, i;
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
            *city_out = city;
            return 1;
        }
    }
    return 0;
}

int far AI_Landmass_Has_Node_To_Meld(int player, int city)
{
    int unused;  /* set and never read, but the original's code stores to it */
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
    for (node = 0; node < 30; node++) {
        if (magic_nodes[node].plane != plane) continue;
        if (magic_nodes[node].owner == player) continue;
        if (square_landmass[plane][magic_nodes[node].y][magic_nodes[node].x] != landmass) continue;
        blocked = 0;
        for (lair = 0; lair < 102; lair++) {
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
                (unit_types[unit_list[unit].unit_type].abilities & 0x400) &&
                square_landmass[plane][unit_list[unit].y][unit_list[unit].x] == landmass)
                blocked = 1;
        }
        if (blocked == 0) return 1;
    }
    return 0;
}

int far FUN_F034B(int n, int unused, int x, int y, int p, int *outx, int *outy)
{
    int dy, flag, t, type;
    char seen[60];
    register int i;
    register int dx;

    if (ai_own_groups[n].flags & 0x80)
        flag = 1;
    else
        flag = 0;
    for (i = 0; i < 60; i++)
        seen[i] = 0;
    for (i = 0; i < ai_num_own_groups; i++) {
        p = ai_own_groups[i].plane;
        t = ai_own_groups[i].landmass;
        if (t < 60 && ai_landmass_surplus[p][t] > 0)
            seen[t] = 1;
    }
    seen[0] = 1;
    for (dy = y - 1; dy < y + 2; dy++) {
        if (dy >= 0 && dy < 40) {
            for (dx = x - 1; dx < x + 2; dx++) {
                if (dx >= 0 && dx < 60) {
                    type = square_landmass[p][dy][dx];
                    if (seen[type] == 0 && (flag == 0 || Near_Test_Bit(type, g_8FB4[p]) != 0) &&
                        ai_square_threats[p][dy * 60 + dx] == 0) {
                        *outx = dx;
                        *outy = dy;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* Returns the number of units on the square of the AI's own group. */
int far AI_Count_Group_Units(register int group)
{
    int x, y, plane, count;
    register int unit;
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

int far Count_Units_Near_Square(int x, int y, int plane)
{
    int count;
    register int dx, dy, unit;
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

int far FUN_F05E0(int p1, int p2, int p3, int * p4, int * p5)
{
    int x, y;
    int grid[3][3];
    register int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (Square_Is_Land(p1 + j - 1, p2 + i - 1, p3) == 0) {
                grid[i][j] = 0;
            } else {
                grid[i][j] = 1;
            }
        }
    }
    grid[1][1] = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == p3) {
            x = unit_list[i].x;
            y = unit_list[i].y;
            if (abs(x - p1) < 2 && abs(y - p2) < 2) {
                grid[y - p2 + 1][x - p1 + 1] = 0;
            }
        }
    }
    for (i = 0; i < 0x66; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].plane == p3) {
            x = lair_sites[i].x;
            y = lair_sites[i].y;
            if (abs(x - p1) < 2 && abs(y - p2) < 2) {
                grid[y - p2 + 1][x - p1 + 1] = 0;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == p3) {
            x = city_list[i].x;
            y = city_list[i].y;
            if (abs(x - p1) < 2 && abs(y - p2) < 2) {
                grid[y - p2 + 1][x - p1 + 1] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grid[i][j] == 1) {
                *p4 = p1 + j - 1;
                *p5 = p2 + i - 1;
                return 1;
            }
        }
    }
    return 0;
}

int far FUN_F086F(int p1, int p2, int * p3)
{
    int i, n;
    register int budget, count;
    budget = p1;
    if (budget < 0) budget = 0;
    count = 0;
    for (i = 0; budget >= 25 && i < 2000; i++) {
        n = FUN_0FFA8(47) + 150;
        if (unit_types[n].race == p2 && unit_types[n].cost <= budget &&
            unit_types[n].transport_capacity == 0 && count < 9) {
            budget -= unit_types[n].cost;
            p3[count++] = n;
        }
    }
    return count;
}

int far AI_Group_May_Leave_City(int group, int x, int y, int plane)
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
    if (game_difficulty < 2) {
        needed = 1;
    } else if (game_difficulty == 2) {
        needed = 2;
    } else {
        needed = 3;
    }
    /* fighting units: not Settlers (ability 0x20), Engineers or transports */
    for (i = 0; i < unit_count && needed > 0; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            owner = unit_list[i].owner;
            unit_type = unit_list[i].unit_type;
            if (!(unit_types[unit_type].abilities & 0x20) && unit_types[unit_type].construction == 0 && unit_types[unit_type].transport_capacity == 0) {
                needed--;
            }
        }
    }
    if (owner != 5 && wizard_fortresses[owner].plane == plane && wizard_fortresses[owner].x == x && wizard_fortresses[owner].y == y && game_turn > 120) {
        return 0;
    }
    if (needed > 0) {
        return 0;
    }
    return 1;
}

int far FUN_F0AB2(int n)
{
    int j;
    int i;
    int sx;
    int sy;
    int count;
    int k;
    int cx;
    int cy;
    int type;
    int best;
    int x;
    int bx;
    int by;
    int d;
    int bj;
    int y;
    int found;
    int idx;
    unsigned a[2][60];
    unsigned c[2][60];
    register int p;

    Map_AI_Tables();
    found = 0;
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 60 && found == 0; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 3 &&
                ai_square_threats[p][ai_landmass_plans[p].target_y[n * 180 + j] * 60 + ai_landmass_plans[p].target_x[n * 180 + j]] != 0)
                found = 1;
        }
    }
    if (found == 1)
        ai_landmass_plan_countdown[n] = 0;
    ai_landmass_plan_countdown[n]--;
    if (ai_landmass_plan_countdown[n] > 0)
        return 0;
    ai_landmass_plan_countdown[n] = FUN_0FFA8(10) + FUN_0FFA8(10) + 25;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == n && unit_types[unit_list[i].unit_type].construction == 0 &&
            ai_square_threats[p][unit_list[i].dest_y * 60 + unit_list[i].dest_x] == 0)
            unit_list[i].order = 0;
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 60; j++) {
            ai_landmass_plans[p].status[n * 180 + j] = 0;
            a[p][j] = 0;
            c[p][j] = 0;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == n) {
            p = city_list[i].plane;
            j = square_landmass[p][city_list[i].y][city_list[i].x];
            if (j < 60) {
                a[p][j] += city_list[i].x;
                c[p][j] += city_list[i].y;
                ai_landmass_plans[p].status[n * 180 + j] = ai_landmass_plans[p].status[n * 180 + j] + 1;
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 60; j++) {
            count = ai_landmass_plans[p].status[n * 180 + j];
            if (count > 0) {
                ai_landmass_plans[p].target_x[n * 180 + j] = a[p][j] / count;
                ai_landmass_plans[p].target_y[n * 180 + j] = c[p][j] / count;
            }
        }
    }
    for (i = 0; i < 60; i++) {
        a[0][i] = 0;
        a[1][i] = 0;
        c[0][i] = 0;
        c[1][i] = 0;
    }
    for (i = 0; i < unit_count; i++) {
        type = unit_list[i].unit_type;
        if (!(unit_types[type].abilities & 0x20)) {
            p = unit_list[i].plane;
            j = square_landmass[p][unit_list[i].y][unit_list[i].x];
            if (j < 60) {
                if (unit_list[i].owner == n)
                    a[p][j] += unit_types[type].cost;
                else
                    c[p][j] += unit_types[type].cost;
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (i = 0; i < 60; i++) {
            if (ai_landmass_plans[p].status[n * 180 + i] == 6 && c[p][i] == 0)
                continue;
            if (ai_landmass_plans[p].status[n * 180 + i] > 0) {
                if (a[p][i] > c[p][i] * 10)
                    ai_landmass_plans[p].status[n * 180 + i] = 1;
                else
                    ai_landmass_plans[p].status[n * 180 + i] = 2;
            } else {
                ai_landmass_plans[p].status[n * 180 + i] = 3;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != n && city_list[i].owner != 5 &&
            wizard_records[n].treaty[city_list[i].owner] == 2) {
            p = city_list[i].plane;
            j = square_landmass[p][city_list[i].y][city_list[i].x];
            if (ai_landmass_plans[p].status[n * 180 + j] == 3)
                ai_landmass_plans[p].status[n * 180 + j] = 4;
        }
    }
    ai_landmass_plans[0].status[n * 180] = 4;
    ai_landmass_plans[1].status[n * 180] = 4;
    for (p = 0; p < 2; p++) {
        best = 1000;
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 3 && c[p][j] == 0) {
                for (k = landmass_square_heads[p][j]; k != -1 && found == 0; k = landmass_square_next[p][k]) {
                    sx = landmass_square_x[p][k];
                    sy = landmass_square_y[p][k];
                    idx = sy * 60 + sx;
                    if (ai_square_threats[p][idx] == 0) {
                        d = Wrapped_Distance(sx, sy, cx, cy, 60) + FUN_0FFA8(20);
                        if (d < best) {
                            best = d;
                            bx = landmass_square_x[p][k];
                            by = landmass_square_y[p][k];
                            bj = j;
                        }
                    }
                }
            }
        }
        if (best < 1000) {
            (&ai_new_landmass_arcanus)[p][n] = bj;
            (&ai_new_landmass_x_arcanus)[p][n] = bx;
            (&ai_new_landmass_y_arcanus)[p][n] = by;
        } else {
            (&ai_new_landmass_arcanus)[p][n] = 0;
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 2 || ai_landmass_plans[p].status[n * 180 + j] == 1 ||
                ai_landmass_plans[p].status[n * 180 + j] == 4) {
                x = ai_landmass_plans[p].target_x[n * 180 + j];
                y = ai_landmass_plans[p].target_y[n * 180 + j];
                if (ai_square_threats[p][y * 60 + x] == 0 && square_landmass[p][y][x] == j)
                    continue;
                best = 1000;
                for (k = landmass_square_heads[p][j]; k != -1; k = landmass_square_next[p][k]) {
                    d = Wrapped_Distance(landmass_square_x[p][k], landmass_square_y[p][k], x, y, 60);
                    if (d < best) {
                        sx = landmass_square_x[p][k];
                        sy = landmass_square_y[p][k];
                        found = ai_square_threats[p][sy * 60 + sx];
                        if (found == 0) {
                            best = d;
                            bx = landmass_square_x[p][k];
                            by = landmass_square_y[p][k];
                            bj = j;
                        }
                    }
                }
                if (best < 1000) {
                    ai_landmass_plans[p].target_x[n * 180 + j] = bx;
                    ai_landmass_plans[p].target_y[n * 180 + j] = by;
                } else {
                    ai_landmass_plans[p].target_x[n * 180 + j] = 0;
                    ai_landmass_plans[p].target_y[n * 180 + j] = 0;
                    ai_landmass_plans[p].status[n * 180 + j] = 4;
                }
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 3) {
                x = ai_landmass_plans[p].target_x[n * 180 + j];
                y = ai_landmass_plans[p].target_y[n * 180 + j];
                best = 1000;
                for (k = coastal_square_heads[p][j]; k != -1; k = coastal_square_next[p][k]) {
                    sx = coastal_square_x[p][k];
                    sy = coastal_square_y[p][k];
                    if (ai_square_threats[p][sy * 60 + sx] == 0) {
                        d = Wrapped_Distance(sx, sy, x, y, 60) + FUN_0FFA8(20);
                        if (d < best) {
                            best = d;
                            bx = coastal_square_x[p][k];
                            by = coastal_square_y[p][k];
                            bj = j;
                        }
                    }
                }
                if (best < 1000) {
                    ai_landmass_plans[p].target_x[n * 180 + j] = bx;
                    ai_landmass_plans[p].target_y[n * 180 + j] = by;
                } else {
                    ai_landmass_plans[p].target_x[n * 180 + j] = 0;
                    ai_landmass_plans[p].target_y[n * 180 + j] = 0;
                    ai_landmass_plans[p].status[n * 180 + j] = 4;
                }
            }
        }
    }
    for (p = 0; p < 2; p++) {
        if ((&ai_target_landmass_arcanus)[p][n] == 0)
            continue;
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 1) {
                cx = 0;
                cy = 0;
                idx = 0;
                for (k = coastal_square_heads[p][(&ai_target_landmass_arcanus)[p][n]]; k != -1; k = coastal_square_next[p][k]) {
                    cx += coastal_square_x[p][k];
                    cy += coastal_square_y[p][k];
                    idx++;
                }
                cx /= idx;
                cy /= idx;
                best = 1000;
                for (k = coastal_square_heads[p][j]; k != -1; k = coastal_square_next[p][k]) {
                    d = Wrapped_Distance(coastal_square_x[p][k], coastal_square_y[p][k], cx, cy, 60);
                    if (d < best) {
                        sx = coastal_square_x[p][k];
                        sy = coastal_square_y[p][k];
                        if (ai_square_threats[p][sy * 60 + sx] == 0) {
                            best = d;
                            bx = sx;
                            by = sy;
                        }
                    }
                }
                if (best < 1000) {
                    ai_landmass_plans[p].target_x[n * 180 + j] = bx;
                    ai_landmass_plans[p].target_y[n * 180 + j] = by;
                }
            }
        }
    }
    Map_EMM_Data();
}

void far FUN_F1A3B(int p)
{
    int n;
    int owner;
    int idx;
    int flag[6];
    register int i;
    register int plane;

    Map_AI_Tables();
    for (i = 0; i < 6; i++) {
        if (wizard_records[p].treaty[i] == 1 || wizard_records[p].treaty[i] == 2 ||
            wizard_records[p].peace_turns[i] > 0 || wizard_records[p].hostility[i] < 2)
            flag[i] = 1;
        else
            flag[i] = 0;
    }
    n = 2400;
    for (plane = 0; plane < 2; plane++)
        for (i = 0; i < n; i++)
            ai_square_threats[plane][i] = 0;
    for (i = 0; i < unit_count; i++) {
        owner = unit_list[i].owner;
        if (owner == p)
            continue;
        if (unit_list[i].owner == p)
            continue;
        plane = unit_list[i].plane;
        idx = unit_list[i].y * 60 + unit_list[i].x;
        ai_square_threats[plane][idx] += FUN_98918(i) / 10;
        if (flag[owner] == 1)
            ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x4000;
    }
    for (i = 0; i < 102; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].guard1_count > 0) {
            plane = lair_sites[i].plane;
            idx = lair_sites[i].y * 60 + lair_sites[i].x;
            ai_square_threats[plane][idx] += Unit_Type_Rating(lair_sites[i].guard1_unit_type) / 10 * (lair_sites[i].guard1_count & 15);
            ai_square_threats[plane][idx] += Unit_Type_Rating(lair_sites[i].guard2_unit_type) / 10 * (lair_sites[i].guard2_count & 15);
        }
    }
    for (i = 0; i < city_count; i++) {
        plane = city_list[i].plane;
        idx = city_list[i].y * 60 + city_list[i].x;
        ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x8000;
        if (city_list[i].owner != p)
            ai_square_threats[plane][idx]++;
    }
    for (i = 0; i < 102; i++) {
        if (lair_sites[i].active != 0) {
            plane = lair_sites[i].plane;
            idx = lair_sites[i].y * 60 + lair_sites[i].x;
            ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x8000;
        }
    }
    for (i = 0; i < 30; i++) {
        plane = magic_nodes[i].plane;
        idx = magic_nodes[i].y * 60 + magic_nodes[i].x;
        ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x8000;
    }
}

void far FUN_F1EA4(int n)
{
    int sx;
    int sy;
    int p;
    int best;
    int r;
    int k;
    int x;
    int y;
    int d;
    int region;
    int flag;
    int target;
    int t;
    int cnt[60];
    int w[60];
    register int i;

    target = -1;
    Map_AI_Tables();
    for (i = 0; i < num_players && target == -1; i++) {
        if (wizard_records[n].treaty[i] >= 3 || wizard_records[i].casting_spell == 90)
            target = i;
    }
    for (p = 0; p < 2; p++) {
        flag = 0;
        region = (&ai_target_landmass_arcanus)[p][n];
        if (region == 0) {
            flag = 1;
        } else {
            switch (ai_landmass_plans[p].status[n * 180 + region]) {
            case 2:
            case 3:
                flag = 0;
                break;
            case 6:
                flag = 1;
                break;
            case 1:
            case 4:
            case 5:
                for (i = 0; i < 6; i++)
                    cnt[i] = 0;
                for (i = 0; i < city_count; i++) {
                    if (square_landmass[p][city_list[i].y][city_list[i].x] == region &&
                        city_list[i].owner != n) {
                        t = city_list[i].owner;
                        cnt[t]++;
                    }
                }
                if (target > -1) {
                    if (cnt[target] == 0)
                        flag = 1;
                    else
                        flag = 0;
                } else {
                    flag = 1;
                    if (cnt[5] > 0) {
                        flag = 0;
                    } else {
                        for (i = 0; i < num_players && flag == 1; i++) {
                            if (wizard_records[n].hostility[i] >= 2 && cnt[i] > 0)
                                flag = 0;
                        }
                    }
                }
                break;
            }
        }
        if (flag == 1) {
            for (i = 0; i < 60; i++) {
                w[i] = 0;
                cnt[i] = 0;
            }
            sx = 0;
            sy = 0;
            d = 0;
            for (i = 0; i < city_count; i++) {
                if (city_list[i].plane == p) {
                    t = city_list[i].owner;
                    if (t == n) {
                        sx += city_list[i].x;
                        sy += city_list[i].y;
                        d++;
                    } else if (target > -1) {
                        if (t == target)
                            cnt[square_landmass[p][city_list[i].y][city_list[i].x]] += 10;
                        else if (t == 5)
                            cnt[square_landmass[p][city_list[i].y][city_list[i].x]]++;
                    } else if (t == 5) {
                        cnt[square_landmass[p][city_list[i].y][city_list[i].x]]++;
                    }
                }
            }
            if (d == 0) {
                sx = wizard_fortresses[n].x;
                sy = wizard_fortresses[n].y;
            } else {
                sx /= d;
                sy /= d;
            }
            for (r = 1; r < 60; r++) {
                k = coastal_square_heads[p][r];
                best = 1000;
                while (k != -1) {
                    x = coastal_square_x[p][k];
                    y = coastal_square_y[p][k];
                    if (ai_square_threats[p][y * 60 + x] == 0)
                        d = Wrapped_Distance(x, y, sx, sy, 60);
                    if (d < best)
                        best = d;
                    k = coastal_square_next[p][k];
                }
                if (best == 0)
                    best = 1;
                if (target > -1) {
                    if (cnt[r] > 0) {
                        w[r] = (2000 - cnt[r] * 10) / best;
                        if (w[r] < 10)
                            w[r] = 10;
                    }
                    if (wizard_records[n].hostility[target] == 4 && wizard_fortresses[target].plane == p &&
                        square_landmass[p][wizard_fortresses[target].y][wizard_fortresses[target].x] == r)
                        w[r] += 1000;
                } else {
                    w[r] = cnt[r] * 1000 / best;
                    if (cnt[r] > 0 && w[r] < 10)
                        w[r] = 10;
                }
            }
            k = 0;
            for (i = 0; i < 60; i++)
                k += w[i];
            if (k == 0) {
                for (i = 0; i < 60; i++) {
                    if (ai_landmass_plans[p].status[n * 180 + i] != 1 &&
                        ai_landmass_plans[p].status[n * 180 + i] != 6 &&
                        (wizard_fortresses[n].active == 0 ||
                         square_landmass[p][wizard_fortresses[n].y][wizard_fortresses[n].x] != i)) {
                        for (k = landmass_square_heads[p][i]; k != -1; k = landmass_square_next[p][k])
                            w[i]++;
                        if (w[i] < 10)
                            w[i] = 0;
                    }
                }
            }
            k = 0;
            for (i = 0; i < 60; i++)
                k += w[i];
            if (k == 0)
                (&ai_target_landmass_arcanus)[p][n] = 0;
            else
                (&ai_target_landmass_arcanus)[p][n] = FUN_06F96(w, 60);
        }
    }
}

int far AI_Clear_Unit_Orders(register int player)
{
    register int i;
    if (player == 0)
        return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && unit_types[unit_list[i].unit_type].construction == 0)
            unit_list[i].order = 0;
    }
}

