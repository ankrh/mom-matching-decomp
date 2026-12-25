/*
 * What the computer wizards' units do on the overland map: garrisons, attacks, transports, settlers,
 * engineers, purifying and melding, tower crossings, and the units they disband.
 */
#include "GLOBALS.H"
signed char *ai_landmass_status;   /* this player's ai_landmass_plans status on the current plane, by landmass */
signed char *ai_landmass_target_y; /* as ai_landmass_status, the square its units gather at */
signed char *ai_landmass_target_x; /* as ai_landmass_status, the square its units gather at */
int ai_water_crosser_min_strength; /* the weakest listed */
int ai_strongest_min_strength; /* the weakest listed */
int ai_num_water_crossers;
int ai_num_strongest;
int ai_water_crosser_strengths[MAX_STACK_UNITS];          /* Unit_Rating / 10 */
int ai_strongest_strengths[MAX_STACK_UNITS];          /* Unit_Rating / 10 */
int ai_water_crosser_groups[MAX_STACK_UNITS];          /* ai_group_units group index */
int ai_strongest_groups[MAX_STACK_UNITS];          /* ai_group_units group index */
int ai_water_crosser_slots[MAX_STACK_UNITS];          /* slot within the group */
int ai_strongest_slots[MAX_STACK_UNITS];          /* slot within the group */
int ai_water_crosser_units[MAX_STACK_UNITS];          /* unit_list index */
int ai_strongest_units[MAX_STACK_UNITS];          /* unit_list index */
int ai_units_at_target; /* the player's units on the landmass's target square */
int ai_units_to_target; /* its units under orders to go there */
int ai_target_group_size;             /* game_turn / 30 + 2, at most 9 */
int unused_D490;
char unused_D492[2];
int unused_7114 = 0;
int unused_ai_at_war_with_human = 0;         /* 1: treaty or hostility toward the human player is war and no
                                                peace_turns left */

/*
 * Gives computer wizard `player`'s units their orders for the turn: disbands what it cannot keep,
 * moves groups off its fortress's plane by tower or Astral Gate, sends transports out to sea; then,
 * landmass by landmass on both planes, sends out its settlers, engineers, melders and purifiers,
 * attacks targets, gathers and crosses to each landmass's target and garrisons, and last steers
 * its units and transports at sea on that plane.
 * Changed in CP 1.60 (W242AI): the size of group the computer gathers before attacking is one
 * larger.
 * Changed in CP 1.60 (W360AI): the strongest free units are listed only after settlers, engineers,
 * purifiers, attacks and crossings have been ordered, just before units are sent to the landmass's
 * gathering point.
 * Changed in CP 1.60 (W580FIX): the pickup points are cleared again before each plane's units get
 * their orders.
 */
void far AI_Give_Unit_Orders(int player)
{
    int plane;
    int landmass;

    unused_ai_at_war_with_human = 0;
    if ((wizard_records[player].hostility[PLAYER_HUMAN] >= HOSTILITY_WAR ||
        wizard_records[player].treaty[PLAYER_HUMAN] >= TREATY_WAR) &&
        wizard_records[player].peace_turns[PLAYER_HUMAN] == 0)
        unused_ai_at_war_with_human = 1;
    Map_AI_Tables();
    ai_num_pickup_points = 0;
    ai_target_group_size = game_turn / 30 + 2;
    if (ai_target_group_size > MAX_STACK_UNITS)
        ai_target_group_size = MAX_STACK_UNITS;
    AI_Disband_Unaffordable_Units(player);
    AI_Move_Groups_Off_Home_Plane(player);
    AI_Send_Transports_To_Sea();
    /* BUG: the computer's groups on their way past a weak city of another's are halted for new
       orders only beside cities of one plane, whichever the stack happens to name, or of neither.
       `plane` is not yet set here, so AI_Halt_Near_Weak_Cities gets whatever the stack holds, and
       with neither 0 nor 1 no city matches. Fixed in CP 1.60 (IW156). */
    AI_Halt_Near_Weak_Cities(plane, player);
    for (plane = 0; plane < NUM_PLANES; plane++) {
        ai_landmass_target_x = ai_landmass_plans[plane][player].target_x;
        ai_landmass_target_y = ai_landmass_plans[plane][player].target_y;
        ai_landmass_status = ai_landmass_plans[plane][player].status;
        for (landmass = 1; landmass < NUM_LANDMASSES; landmass++) {
            AI_List_Landmass_Groups(player, landmass, plane);
            AI_Send_Noncombat_Units_Out(plane);
            AI_List_Strongest_Units();
            AI_Send_Melders(player);
            AI_Send_Settlers(player, landmass);
            AI_Send_Purifiers(landmass, plane);
            AI_Send_Engineers(landmass);
            AI_List_Landmass_Targets(player, landmass, plane);
            AI_Send_Groups_To_Targets(landmass, plane, player);
            if (ai_landmass_status[landmass] >= LANDMASS_STAGING ||
                ai_landmass_status[landmass] == LANDMASS_HELD ||
                ai_landmass_status[landmass] == LANDMASS_AVOID ||
                ai_landmass_status[landmass] == LANDMASS_TO_SETTLE)
                AI_Send_Water_Crossers(player, plane);
            if (ai_landmass_status[landmass] >= LANDMASS_STAGING || ai_landmass_status[landmass] == LANDMASS_HELD)
                AI_Gather_Groups_At_Target(landmass, plane, player);
            AI_Send_Strongest_To_Target(landmass, plane, player);
            if (ai_landmass_status[landmass] == LANDMASS_HELD ||
                ai_landmass_status[landmass] == LANDMASS_CONTESTED ||
                ai_landmass_status[landmass] >= LANDMASS_STAGING)
                AI_Send_Garrisons(player, plane, landmass);
        }
        AI_Move_Units_At_Sea(player, plane);
        AI_Move_Transports_At_Sea(player, plane);
    }
    Map_EMM_Data();
}

/*
 * Sends the player's strongest free units on `landmass` to its target square, once they make up
 * a full group there (or the landmass is one to settle, a staging target or without targets);
 * with 9 units at the target, a 1 in 20 chance first replans the landmass
 * (AI_Replan_Landmass). Returns 0, or nothing.
 * Changed in CP 1.60 (W296AI): with 9 units at the landmass's target the chance to replan it is 1
 * in 10, not 1 in 20.
 * Changed in CP 1.60 (W360AI): units already under go-to or move orders are not taken.
 * Changed in CP 1.60 (W494AI): it sends only as many units as bring those at and bound for the
 * target to 9, and keeps filling the target up to 9 even past the ideal group size.
 */
int far AI_Send_Strongest_To_Target(int landmass_arg, int plane, int player)
{
    int max_units, slot, unit, group;
    int i, landmass = landmass_arg;

    if (ai_units_at_target == MAX_STACK_UNITS && Roll_Die(20) == 1)
        AI_Replan_Landmass(player, landmass, plane);
    if (ai_units_at_target + ai_units_to_target >= ai_target_group_size)
        return 0;
    if (ai_landmass_plans[plane][player].status[landmass] < LANDMASS_STAGING &&
        ai_landmass_plans[plane][player].status[landmass] != LANDMASS_TO_SETTLE &&
        ai_units_at_target + ai_units_to_target + ai_num_strongest < ai_target_group_size)
        return 0;
    max_units = MAX_STACK_UNITS - ai_units_to_target;
    for (i = 0; i < max_units && i < ai_num_strongest; i++) {
        group = ai_strongest_groups[i];
        slot = ai_strongest_slots[i];
        unit = ai_strongest_units[i];
        AI_Order_Go_To(unit, ai_landmass_target_x[landmass], ai_landmass_target_y[landmass], group, slot);
    }
    /* no return value here, as in the original */
}

/*
 * Garrisons the player's cities on `landmass` of `plane`, or else its unguarded nodes, with the
 * units of the AI's groups in the open (GROUP_TYPE_IDLE and GROUP_TYPE_IN_THE_FIELD) not at the landmass's
 * target, each to the nearest site still wanting units; units with Construction, Create Outpost or Meld With Node
 * stay.
 * Changed in CP 1.60 (W245AI): a city wants half its population plus 4 defenders (at most 9)
 * whatever the landmass and race, a node with units on it up to 8, and an empty node 4.
 */
void far AI_Send_Garrisons(int player, int plane, int landmass)
{
    int slot, group_size, type, i, city_x, city_y, node_x, node_y;
    char num_cities, num_nodes;
    int best_dist, dist, dest_x, dest_y, group_x, group_y, dest_room, to_node, unit, found, held,
        fortress_city, strong_race;
    /* room: units still wanted */
    char cities[MAX_CITIES], city_room[MAX_CITIES], nodes[NUM_NODES], node_room[NUM_NODES];
    int group, best;

    /* a held or staging landmass keeps fewer in its cities, more on its nodes */
    if (ai_landmass_plans[plane][player].status[landmass] >= LANDMASS_STAGING ||
        ai_landmass_plans[plane][player].status[landmass] == LANDMASS_HELD)
        held = 1;
    else
        held = 0;
    fortress_city = player;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_fortresses[player].x && city_list[i].y == wizard_fortresses[player].y &&
            city_list[i].plane == wizard_fortresses[player].plane)
            fortress_city = i;
    }
    num_cities = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player && city_list[i].plane == plane) {
            city_x = city_list[i].x;
            city_y = city_list[i].y;
            strong_race = 0;   /* Dwarven, Troll, Draconian */
            if (city_list[i].race == RACE_DWARVEN || city_list[i].race == RACE_TROLL ||
                city_list[i].race == RACE_DRACONIAN)
                strong_race = 1;
            if (square_landmass[plane][city_y][city_x] == landmass) {
                found = 0;
                if (i == fortress_city)
                    city_room[num_cities] = MAX_STACK_UNITS;
                else if (held == 0 && strong_race == 0)
                    city_room[num_cities] = city_list[i].population / 3 + 2;
                else
                    city_room[num_cities] = city_list[i].population / 4 + 2;
                if (city_room[num_cities] > MAX_STACK_UNITS)
                    city_room[num_cities] = MAX_STACK_UNITS;
                for (group = 0; group < ai_num_groups && found == 0; group++) {
                    if (ai_group_x[group] == city_x && ai_group_y[group] == city_y) {
                        city_room[num_cities] -= ai_group_sizes[group];
                        cities[num_cities] = i;
                        if (city_room[num_cities] > 0)
                            num_cities += 1;
                        found = 1;
                    }
                }
                if (found == 0) {
                    cities[num_cities] = i;
                    num_cities += 1;
                }
            }
        }
    }
    num_nodes = 0;
    for (i = 0; i < NUM_NODES; i++) {
        if (magic_nodes[i].plane == plane) {
            node_x = magic_nodes[i].x;
            node_y = magic_nodes[i].y;
            /* the site alone, unguarded */
            if (ai_square_threats[plane][node_y * MAP_WIDTH + node_x] == AI_THREAT_SITE) {
                node_x = magic_nodes[i].x;   /* read again: the game's code does */
                node_y = magic_nodes[i].y;
                if (square_landmass[plane][node_y][node_x] == landmass) {
                    found = 0;
                    for (group = 0; group < ai_num_groups && found == 0; group++) {
                        if (ai_group_x[group] == node_x && ai_group_y[group] == node_y) {
                            if (held == 1)
                                node_room[num_nodes] = 8 - ai_group_sizes[group];
                            else
                                node_room[num_nodes] = 4 - ai_group_sizes[group];
                            nodes[num_nodes] = i;
                            if (node_room[num_nodes] > 0)
                                num_nodes += 1;
                            found = 1;
                        }
                    }
                    if (found == 0) {
                        node_room[num_nodes] = 8;
                        nodes[num_nodes] = i;
                        num_nodes += 1;
                    }
                }
            }
        }
    }
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] == GROUP_TYPE_IDLE || ai_group_types[group] == GROUP_TYPE_IN_THE_FIELD) {
            if (ai_group_x[group] == ai_landmass_target_x[landmass] &&
                ai_group_y[group] == ai_landmass_target_y[landmass])
                continue;
            group_size = ai_group_sizes[group];
            group_x = ai_group_x[group];
            group_y = ai_group_y[group];
            group_size = ai_group_sizes[group];   /* read again: the game's code does */
            /* a site's distance counts less by the units it still wants */
            best_dist = NO_DISTANCE;
            for (i = 0; i < num_cities; i++) {
                if (city_room[i] > 0) {
                    dist = Wrapped_Distance(group_x, group_y, city_list[cities[i]].x,
                        city_list[cities[i]].y, MAP_WIDTH) - city_room[i];
                    if (dist < best_dist) {
                        best_dist = dist;
                        dest_x = city_list[cities[i]].x;
                        dest_y = city_list[cities[i]].y;
                        dest_room = city_room[i];
                        to_node = 0;
                        best = i;
                    }
                }
            }
            if (best_dist == NO_DISTANCE) {
                for (i = 0; i < num_nodes; i++) {
                    if (node_room[i] > 0) {
                        dist = Wrapped_Distance(group_x, group_y, magic_nodes[nodes[i]].x,
                            magic_nodes[nodes[i]].y, MAP_WIDTH) - node_room[i];
                        if (dist < best_dist) {
                            best_dist = dist;
                            dest_x = magic_nodes[nodes[i]].x;
                            dest_y = magic_nodes[nodes[i]].y;
                            dest_room = node_room[i];
                            to_node = 1;
                            best = i;
                        }
                    }
                }
            }
            if (best_dist < NO_DISTANCE) {
                for (slot = 0; slot < group_size && slot < dest_room; slot++) {
                    unit = ai_group_units[group][slot];
                    if (unit != -1) {
                        type = unit_list[unit].unit_type;
                        if (unit_types[type].construction == 0 &&
                            (unit_types[type].abilities & (ABILITY_CREATE_OUTPOST | ABILITY_MELD_WITH_NODE)) == 0) {
                            AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
                            if (to_node == 0)
                                city_room[best] -= 1;
                            else
                                node_room[best] = node_room[best] - 1;
                        }
                    }
                }
            }
        }
    }
}

/*
 * If the player has a target landmass on `plane`, sends there the idle units at sea that fly, cross
 * water or are non corporeal (not transports or units with Meld With Node), then removes every
 * group stranded at sea: no unit of it under orders, and none, not even a transport, able to cross.
 * Changed in CP 1.60 (W357AI): the computer's groups at sea go through AI_Send_Water_Crossers'
 * code, in place of the 1.31 steering of units at sea, so units over water that fly or cross water
 * can attack nearby targets instead of first going back to land.
 * Changed in CP 1.60 (W369FIX): a unit counts as crossing water by any means, items and
 * enchantments included, not only its own flight, swimming or non-corporeality.
 */
int far AI_Move_Units_At_Sea(int player, int plane)
{
    int unit, dest_x, dest_y, dist, best_dist, fortress_x, fortress_y, under_orders, can_cross, group, slot,
        group_size, group_x, group_y;
    int i;

    if (ai_target_landmass[plane][player] == 0)
        return 0;
    dest_x = ai_landmass_plans[plane][player].target_x[ai_target_landmass[plane][player]];
    dest_y = ai_landmass_plans[plane][player].target_y[ai_target_landmass[plane][player]];
    fortress_x = wizard_fortresses[player].x;
    fortress_y = wizard_fortresses[player].y;
    if (dest_x == 0 && dest_y == 0) {
        /* no target square: that of the contested landmass or one to settle
           nearest the fortress */
        best_dist = NO_DISTANCE;
        for (i = 0; i < NUM_LANDMASSES; i++) {
            if (ai_landmass_plans[plane][player].status[i] == LANDMASS_CONTESTED ||
                ai_landmass_plans[plane][player].status[i] == LANDMASS_TO_SETTLE) {
                dist = Wrapped_Distance(fortress_x, fortress_y, ai_landmass_plans[plane][player].target_x[i],
                    ai_landmass_plans[plane][player].target_y[i], MAP_WIDTH);
                if (dist < best_dist) {
                    best_dist = dist;
                    dest_x = ai_landmass_plans[plane][player].target_x[i];
                    dest_y = ai_landmass_plans[plane][player].target_y[i];
                }
            }
        }
    }
    if (dest_x != 0 || dest_y != 0) {
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].owner == player && unit_list[i].plane == plane &&
                square_landmass[plane][unit_list[i].y][unit_list[i].x] == 0 && unit_list[i].order == ORDER_NONE &&
                (unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE) == 0 &&
                unit_types[unit_list[i].unit_type].transport_capacity == 0) {
                if (Unit_Is_Flying(i) || Unit_Can_Cross_Water(i) || Unit_Is_Non_Corporeal(i)) {
                    unit_list[i].order = ORDER_GO_TO;
                    unit_list[i].dest_x = dest_x;
                    unit_list[i].dest_y = dest_y;
                }
            }
        }
    }
    AI_List_Landmass_Groups(player, 0, plane);   /* landmass 0: the groups at sea */
    for (group = 0; group < ai_num_groups; group++) {
        under_orders = 0;
        can_cross = 0;
        group_size = ai_group_sizes[group];
        for (slot = 0; slot < group_size && under_orders == 0; slot++) {
            unit = ai_group_units[group][slot];
            if (unit == -1)
                under_orders = 1;
            else if (Unit_Is_Flying(unit) || Unit_Can_Cross_Water(unit) || Unit_Is_Non_Corporeal(unit))
                can_cross = 1;
        }
        if (under_orders == 0 && can_cross == 0) {
            group_x = ai_group_x[group];
            group_y = ai_group_y[group];
            for (i = 0; i < unit_count; i++) {
                if (unit_list[i].x == group_x && unit_list[i].y == group_y && unit_list[i].plane == plane &&
                    unit_list[i].owner == player)
                    Remove_Unit(i, REMOVE_KILLED);
            }
        }
    }
}

/*
 * Steers the player's transports at sea on `plane`: a loaded one not under way lands its units
 * on a free square beside it (if it carries Settlers, of the new landmass, or of one to settle with
 * no one else's units within 5 squares; else of the target landmass or one with no own or allied
 * city) or sails toward the new or target landmass; an empty one sails to the nearest pickup
 * point with room.
 * Changed in CP 1.60 (W319AI): a transport with settlers lands them also when the wizard has no new
 * landmass to settle.
 * Changed in CP 1.60 (W332AI, W338FIX): a transport without settlers does not land its units on a
 * landmass marked as a staging point or as having no targets (LANDMASS_STAGING or more); one with settlers
 * still does.
 * Changed in CP 1.60 (W392AI): units landing on the target landmass land only on a square free of
 * others' units, cities and sites.
 * Changed in CP 1.60 (W393AI): settlers landing on their new landmass land only on a square free of
 * others' units, cities and sites.
 */
void far AI_Move_Transports_At_Sea(int player, int plane)
{
    int group, best_x, best_y, best_dist, dist, dx, dy, square, group_size, mover, has_transport,
        only_transports, has_settlers, type, found, x, y, dest_x, dest_y, slot, unit, best_point,
        room, landmass, under_way, allied_city, own_city;
    int point_room[MAX_AI_PICKUPS];   /* by pickup point: units it may still take, of 9 */
    int i;

    under_way = 0;
    for (i = 0; i < MAX_AI_PICKUPS; i++)
        point_room[i] = MAX_STACK_UNITS;
    for (mover = 0; mover < unit_count; mover++) {
        if (unit_list[mover].order == ORDER_GO_TO && unit_list[mover].owner == player &&
            unit_list[mover].plane == plane) {
            for (i = 0; i < ai_num_pickup_points; i++) {
                /* BUG: the computer sends more or fewer empty transports to a pickup point than it
                   has units for. The room it has left is cut by the transport capacity of
                   unit_list[i], i being the pickup point's number, not of `mover`, the unit bound
                   there. Fixed in CP 1.60 (W266FIX). */
                if (unit_list[mover].dest_x == ai_pickup_x[i] &&
                    unit_list[mover].dest_y == ai_pickup_y[i] && ai_pickup_plane[i] == plane)
                    point_room[i] -= unit_types[unit_list[i].unit_type].transport_capacity + 1;
            }
        }
    }
    for (i = 0; i < ai_num_pickup_points; i++) {
        if (point_room[i] <= 0)
            ai_pickup_plane[i] = -1;
    }
    AI_List_Landmass_Groups(player, 0, plane);   /* landmass 0: the groups at sea */
    AI_Send_Melders(player);
    for (group = 0; group < ai_num_groups; group++) {
        has_transport = 0;
        only_transports = 1;
        has_settlers = 0;
        under_way = 0;
        group_size = ai_group_sizes[group];
        x = ai_group_x[group];
        y = ai_group_y[group];
        for (unit = 0; unit < unit_count; unit++) {
            if (unit_list[unit].x == x && unit_list[unit].y == y && unit_list[unit].plane == plane) {
                type = unit_list[unit].unit_type;
                if (unit_types[type].transport_capacity > 0) {
                    has_transport = 1;
                } else {
                    only_transports = 0;
                    if (unit_types[type].abilities & ABILITY_CREATE_OUTPOST)
                        has_settlers = 1;
                }
                if (unit_list[unit].order == ORDER_GO_TO)
                    under_way = 1;
            }
        }
        if (has_transport != 1)
            continue;
        if (only_transports == 0) {
            if (under_way == 0) {
                dest_x = 0;
                dest_y = 0;
                found = 0;
                /* LATENT BUG: beside the map's west or east edge a transport would land its units
                   by the land at the far end of the row above or below, or send them off the map.
                   Here and below the squares beside are not wrapped round the world: at column 0 or
                   59, dx + x is -1 or 60, which reads the far end of the row before or after, and
                   dest_x would be set to -1 or 60. Nothing sets it off: no landmass reaches columns
                   0, 1, 58 and 59 (the polar Tundra there is numbered 0, as the sea is), so beside a
                   transport on column 0 or 59 no landing square is found */
                /* BUG: a transport may land its units above or below it among others' units or
                   on a city, lair or node, or pass over a free square there. The threat is read
                   at dy + y * 60 + dx + x, not (dy + y) * 60 + dx + x: for the rows above and below
                   that is a square of the transport's own row, one column off. Fixed in CP 1.60
                   (W330AI). */
                for (dy = -1; dy < 2; dy++) {
                    for (dx = -1; dx < 2; dx++) {
                        if (square_landmass[plane][dy + y][dx + x] != 0 &&
                            ai_square_threats[plane][dy + y * MAP_WIDTH + dx + x] == 0) {
                            landmass = square_landmass[plane][dy + y][dx + x];
                            dest_x = dx + x;
                            dest_y = dy + y;
                            found = 1;
                        }
                    }
                }
                if (found == 1) {
                    if (has_settlers == 1) {
                        for (dy = -1; dy < 2; dy++) {
                            for (dx = -1; dx < 2; dx++) {
                                if (square_landmass[plane][dy + y][dx + x] ==
                                    ai_new_landmass[plane][player] &&
                                    ai_new_landmass[plane][player] != 0) {
                                    landmass = square_landmass[plane][dy + y][dx + x];
                                    dest_x = dx + x;
                                    dest_y = dy + y;
                                }
                            }
                        }
                        if ((Other_Unit_Nearby_On_Landmass(x, y, plane, 5, player, landmass) == 0 &&
                             ai_landmass_plans[plane][player].status[landmass] == LANDMASS_TO_SETTLE) ||
                            ai_new_landmass[plane][player] == landmass)
                            found = 1;
                        else
                            found = 0;
                    } else {
                        found = 0;
                        /* BUG: when the computer has no target landmass, a loaded transport beside
                           land does not land its units there: they are sent to a sea square beside
                           it and the transport waits. With ai_target_landmass 0, a sea square
                           (square_landmass 0) counts as the target landmass's, so found is set
                           and the test for a landmass with no own or allied city is skipped.
                           Fixed in CP 1.60 (W400AI). */
                        for (dy = -1; dy < 2; dy++) {
                            for (dx = -1; dx < 2; dx++) {
                                if (square_landmass[plane][dy + y][dx + x] ==
                                    ai_target_landmass[plane][player]) {
                                    landmass = square_landmass[plane][dy + y][dx + x];
                                    dest_x = dx + x;
                                    dest_y = dy + y;
                                    found = 1;
                                }
                            }
                        }
                        if (found == 0) {
                            own_city = 0;
                            allied_city = 0;
                            for (i = 0; i < city_count; i++) {
                                if (city_list[i].plane == plane &&
                                    square_landmass[plane][city_list[i].y][city_list[i].x] == landmass) {
                                    if (city_list[i].owner == player)
                                        own_city = 1;
                                    else if (wizard_records[player].treaty[city_list[i].owner] == TREATY_ALLIANCE)
                                        allied_city = 1;
                                }
                            }
                            if (own_city == 1 || allied_city == 1)
                                found = 0;
                            else
                                found = 1;
                        }
                    }
                }
                if (found == 1) {
                    /* land the units; the transports wait */
                    for (slot = 0; slot < group_size; slot++) {
                        unit = ai_group_units[group][slot];
                        type = unit_list[unit].unit_type;
                        if (unit_types[type].transport_capacity > 0)
                            AI_Order_Wait(unit, group, slot);
                        else
                            AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
                    }
                } else if (has_settlers == 1 && ai_new_landmass[plane][player] != 0) {
                    /* to the water beside the new landmass's square */
                    dest_x = 0;
                    dest_y = 0;
                    for (dy = -1; dy < 2; dy++) {
                        for (dx = -1; dx < 2; dx++) {
                            if (square_landmass[plane][dy + ai_new_landmass_y[plane][player]]
                                [dx + ai_new_landmass_x[plane][player]] == 0) {
                                dest_x = dx + ai_new_landmass_x[plane][player];
                                dest_y = dy + ai_new_landmass_y[plane][player];
                                found = 1;
                            }
                        }
                    }
                    for (slot = 0; slot < group_size; slot++) {
                        unit = ai_group_units[group][slot];
                        AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
                    }
                } else if (ai_target_landmass[plane][player] != 0) {
                    /* to the water beside the target landmass's nearest free coastal square */
                    dest_x = x;
                    dest_y = y;
                    square = coastal_square_heads[plane][ai_target_landmass[plane][player]];
                    best_dist = NO_DISTANCE;
                    while (square != -1) {
                        dist = Wrapped_Distance(coastal_square_x[plane][square],
                            coastal_square_y[plane][square], dest_x, dest_y, MAP_WIDTH);
                        if (dist < best_dist) {
                            dx = coastal_square_x[plane][square];
                            dy = coastal_square_y[plane][square];
                            if (ai_square_threats[plane][dy * MAP_WIDTH + dx] == 0) {
                                best_dist = dist;
                                best_x = dx;
                                best_y = dy;
                            }
                        }
                        square = coastal_square_next[plane][square];
                    }
                    if (best_dist < NO_DISTANCE) {
                        for (dy = -1; dy < 2; dy++) {
                            for (dx = -1; dx < 2; dx++) {
                                if (square_landmass[plane][best_y + dy][best_x + dx] == 0) {
                                    dest_x = best_x + dx;
                                    dest_y = best_y + dy;
                                }
                            }
                        }
                        for (slot = 0; slot < group_size; slot++) {
                            unit = ai_group_units[group][slot];
                            AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
                        }
                    }
                }
            }
        } else {
            best_dist = 10000;
            for (i = 0; i < ai_num_pickup_points; i++) {
                if (ai_pickup_plane[i] == plane) {
                    dist = Wrapped_Distance(x, y, ai_pickup_x[i], ai_pickup_y[i], MAP_WIDTH);
                    if (dist < best_dist) {
                        best_dist = dist;
                        best_x = ai_pickup_x[i];
                        best_y = ai_pickup_y[i];
                        best_point = i;
                    }
                }
            }
            if (best_dist < 10000) {
                room = point_room[best_point];
                for (slot = 0; slot < group_size && room > 0; slot++) {
                    unit = ai_group_units[group][slot];
                    room -= unit_types[unit_list[unit].unit_type].transport_capacity + 1;
                    AI_Order_Go_To(unit, best_x, best_y, group, slot);
                }
                point_room[best_point] = room;
                if (room <= 0)
                    ai_pickup_plane[best_point] = -1;
            }
        }
    }
}

/*
 * Sends each of the AI's groups in the open on `landmass` with no unit under orders to
 * attack the best target it can take (AI_Pick_Group_Target). If none went and a group of 8 or more stands
 * there, makes the landmass a staging target (LANDMASS_STAGING): its free coastal square nearest the
 * middle of the coast of the player's target landmass on `plane`, to cross from.
 * Changed in CP 1.60 (IW162): a group counts as large enough to make the landmass a staging point
 * with 5 units plus the land size setting (5 to 7), not 8.
 * Changed in CP 1.60 (W331AI): the landmass becomes a staging point also when it is the player's
 * target landmass, so groups stuck there with nothing they can take leave it.
 */
void far AI_Send_Groups_To_Targets(int landmass, int plane_arg, int player)
{
    register int plane = plane_arg;
    int x;
    int y;
    int target_x;
    int target_y;
    int slot;
    int unused_cannot_cross;
    int group_size;
    int unit;
    int under_orders;
    int mid_x;
    int mid_y;
    int square;
    int best_x;
    int square_x;
    int square_y;
    int none_sent;
    int best_y;
    int best_dist;
    int n;              /* the coastal squares counted, then a distance */
    int big_group;
    register int group;

    big_group = 0;
    none_sent = 1;
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] == GROUP_TYPE_IN_THE_FIELD) {
            group_size = ai_group_sizes[group];
            x = ai_group_x[group];
            y = ai_group_y[group];
            if (group_size >= 8) big_group = 1;
            unused_cannot_cross = 0;
            under_orders = 0;
            for (slot = 0; slot < group_size; slot++) {
                unit = ai_group_units[group][slot];
                if (unit != -1) {
                    if (Unit_Is_Flying(unit) == 0 && Unit_Can_Cross_Water(unit) == 0) unused_cannot_cross = 1;
                } else {
                    under_orders = 1;
                }
            }
            if (under_orders == 0 && AI_Pick_Group_Target(x, y, &target_x, &target_y, group, slot) == 1) {
                none_sent = 0;
                for (slot = 0; slot < group_size; slot++) {
                    unit = ai_group_units[group][slot];
                    AI_Order_Go_To(unit, target_x, target_y, group, slot);
                }
            }
            unused_D490 = 0;
        }
    }
    if (big_group == 1 && none_sent == 1 && ai_target_landmass[plane][player] != 0 &&
        ai_target_landmass[plane][player] != landmass) {
        mid_x = 0;
        mid_y = 0;
        n = 0;
        for (square = coastal_square_heads[plane][ai_target_landmass[plane][player]];
            square != -1; square = coastal_square_next[plane][square]) {
            mid_x += coastal_square_x[plane][square];
            mid_y += coastal_square_y[plane][square];
            n++;
        }
        mid_x /= n;
        mid_y /= n;
        best_dist = NO_DISTANCE;
        for (square = coastal_square_heads[plane][landmass]; square != -1;
            square = coastal_square_next[plane][square]) {
            square_x = coastal_square_x[plane][square];
            square_y = coastal_square_y[plane][square];
            if (ai_square_threats[plane][square_y * MAP_WIDTH + square_x] == 0) {
                n = Wrapped_Distance(mid_x, mid_y, square_x, square_y, MAP_WIDTH);
                if (n < best_dist) {
                    best_dist = n;
                    best_x = square_x;
                    best_y = square_y;
                }
            }
        }
        if (best_dist != NO_DISTANCE) {
            ai_landmass_plans[plane][player].status[landmass] = LANDMASS_STAGING;
            ai_landmass_plans[plane][player].target_x[landmass] = best_x;
            ai_landmass_plans[plane][player].target_y[landmass] = best_y;
        }
    }
}

/*
 * Gathers the AI's groups in the open on `landmass` at its target square, as many units
 * as the group standing there has room for of 9 (none if no group stands there), and boards the
 * rest onto transports lying beside them.
 */
void far AI_Gather_Groups_At_Target(int landmass, int plane, int player)
{
    int x, y, target_x, target_y;
    int group, room;

    target_x = ai_landmass_plans[plane][player].target_x[landmass];
    target_y = ai_landmass_plans[plane][player].target_y[landmass];
    room = 0;
    for (group = 0; group < ai_num_groups; group++) {
        x = ai_group_x[group];
        y = ai_group_y[group];
        if (x == target_x && y == target_y)
            room = 9 - ai_group_sizes[group];
    }
    /* BUG: fewer units gather at a landmass's target than it has room for: the group already
       standing there counts against the room twice. `room` starts at 9 less its size, and when
       the loop reaches that group, which AI_Group_Gather_And_Embark sends nowhere, its size is
       taken off again, so the groups after it send that many fewer */
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] == GROUP_TYPE_IN_THE_FIELD && ai_group_units[group][0] != -1) {
            AI_Group_Gather_And_Embark(group, landmass, plane, target_x, target_y, room, player);
            room -= ai_group_sizes[group];
        }
    }
}

/*
 * Sends the units of the AI's groups in the open (GROUP_TYPE_IDLE and GROUP_TYPE_IN_THE_FIELD) off the player's target
 * landmass on `plane` that fly or cross water, but those with Meld With Node, to its target.
 * Changed in CP 1.60 (W344AI, W358AI, W478AI): an idle stack off the target landmass that can fly
 * or walk on water first attacks an enemy at sea within 10 squares that is weaker than it, weighing
 * hostility, peace treaties and each side's naval strength, instead of only being sent to the
 * target landmass; a stack with a ship is left to the ships' orders.
 * Changed in CP 1.60 (W368FIX): units with Wraith Form, a flying item or Wind Walking also count as
 * able to cross water.
 * Changed in CP 1.60 (W395AI): a group with a ship in it is passed over.
 * Changed in CP 1.60 (W413AI): such a stack over the sea considers enemy stacks on land too, not
 * only those at sea.
 * Changed in CP 1.60 (W415AI, W417FIX, W509AI): a unit counts as able to fly or cross water by
 * Flight, Water Walking or Wind Walking and by Chaos Channels' wings too, and a Wind Walking unit
 * carries the stack even when it could cross water already.
 * Changed in CP 1.60 (W420AI): a unit with Wraith Form also counts as able to cross water.
 * Changed in CP 1.60 (W446AI, W466FIX): a group with a Wind Walking unit sends all its units over
 * the water, not only those that fly or cross water.
 * Changed in CP 1.60 (W536AI): such a stack also takes enemy cities for targets, empty ones
 * included, not only enemy stacks.
 */
void far AI_Send_Water_Crossers(int player, int plane)
{
    int slot, unit, group_size, x, y;
    int group;

    if (ai_target_landmass[plane][player] == 0)
        return;
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] == GROUP_TYPE_IN_THE_FIELD || ai_group_types[group] == GROUP_TYPE_IDLE) {
            group_size = ai_group_sizes[group];
            x = ai_group_x[group];
            y = ai_group_y[group];
            if (square_landmass[plane][y][x] != ai_target_landmass[plane][player]) {
                for (slot = 0; slot < group_size; slot++) {
                    unit = ai_group_units[group][slot];
                    if ((Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1) &&
                        !(unit_types[unit_list[unit].unit_type].abilities & ABILITY_MELD_WITH_NODE))
                        AI_Order_Go_To(unit, ai_landmass_plans[plane]
                            [player].target_x[ai_target_landmass[plane][player]],
                            ai_landmass_plans[plane][player].target_y[ai_target_landmass[plane][player]], group, slot);
                }
            }
        }
    }
}

/*
 * Sends up to `room` units of AI group `group` to target_x, target_y, unless it stands there,
 * making the water beside the target a pickup point; then, with the player's units on the water
 * beside the group, holds the transports there and boards the group's units onto the last of
 * those squares while the transports have room.
 * Changed in CP 1.60 (W369FIX): a unit that can cross water by any means (flight, water or wind
 * walking, non-corporeality, by ability, enchantment or item) takes no room aboard ship, not only
 * one that flies or swims.
 * Changed in CP 1.60 (W580FIX): a ship is called to an empty water square beside the group, not
 * beside its target, and the group boards only onto a square beside it that holds one of its ships,
 * while that square has room for more than 2 more of its units counting those already on their way.
 */
void far AI_Group_Gather_And_Embark(int group, int landmass, int plane, int target_x, int target_y,
    int room, int player)
{
    int unused_found;
    int any;
    int other;
    int y;
    int col;
    int ship_x;
    int ship_y;
    int unused_landmass;
    int unused_found_x;
    int unused_found_y;
    int transport_room;
    int square_room;
    int group_x;
    int group_y;
    int group_size;
    int unit;
    int pickup_x;
    int pickup_y;
    int left;
    int right;
    int top;
    int bottom;
    int type;
    register int slot;
    register int x;

    unused_landmass = landmass;
    group_x = ai_group_x[group];
    group_y = ai_group_y[group];
    pickup_x = group_x;
    pickup_y = group_y;
    /* LATENT BUG: beside the map's west or east edge the computer would call its ships to a square
       off the map, or judge the water beside a target by the far end of the row above or below.
       The squares beside target_x are not wrapped round the world: at column 0 or 59, x + target_x
       would be -1 or 60, square_landmass would read the far end of the row before or after, and
       pickup_x could be set to -1 or 60. Nothing sets it off: a landmass's target is one of its
       squares, and none reaches columns 0, 1, 58 and 59 (the polar Tundra there belongs to none);
       a landmass without a target square has 0,0, where the last square tested, 1,1, is on no
       landmass and becomes the pickup point */
    for (y = -1; y < 2; y++) {
        for (x = -1; x < 2; x++) {
            if (square_landmass[plane][y + target_y][x + target_x] == 0) {
                pickup_x = x + target_x;
                pickup_y = y + target_y;
            }
        }
    }
    AI_Add_Pickup_Point(pickup_x, pickup_y, plane);
    if (group_x != target_x || group_y != target_y) {
        group_size = ai_group_sizes[group];
        for (slot = 0; slot < group_size && room > 0; slot++) {
            unit = ai_group_units[group][slot];
            AI_Order_Go_To(unit, target_x, target_y, group, slot);
            room--;
        }
    }
    /* looks for water to be picked up from beside the group; what it finds goes unused_landmass */
    for (y = group_y - 1; y < group_y + 2; y++) {
        if (y > 0 && y < MAP_HEIGHT) {
            for (col = group_x - 1; col < group_x + 2; col++) {
                x = col;
                if (x < 0) x += MAP_WIDTH;
                if (x >= MAP_WIDTH) x -= MAP_WIDTH;
                if (Square_Is_Ship_Pickup_Water(x, y, plane)) {
                    unused_found = 1;
                    unused_found_x = col;
                    unused_found_y = y;
                }
            }
        }
    }
    any = 0;
    left = group_x - 1;
    top = group_y - 1;
    right = group_x + 1;
    bottom = group_y + 1;
    transport_room = 0;
    square_room = 9;
    /* BUG: a computer group beside the water may be sent to board at a square with no ship of its
       own, and the player's ships at these squares of the other plane are held there. The units'
       plane is not tested, so the player's units on the other plane count too and its transports
       there get ORDER_GO_TO to stay. ship_x, ship_y are the last unit found's, which need be no
       transport on this plane. The column is not wrapped either, which cannot matter: no
       landmass reaches the two columns at the map's west and east edges */
    for (other = 0; other < unit_count; other++) {
        if (unit_list[other].owner == player) {
            x = unit_list[other].x;
            y = unit_list[other].y;
            if (x >= left && y >= top && x <= right && y <= bottom && square_landmass[plane][y][x] == 0) {
                any = 1;
                ship_x = unit_list[other].x;
                ship_y = unit_list[other].y;
                type = unit_list[other].unit_type;
                if (unit_types[type].transport_capacity > 0) {
                    unit_list[other].dest_x = unit_list[other].x;
                    unit_list[other].dest_y = unit_list[other].y;
                    unit_list[other].order = ORDER_GO_TO;
                    transport_room += unit_types[type].transport_capacity;
                } else if (Unit_Is_Flying(other) == 0 && Unit_Can_Cross_Water(other) == 0) {
                    transport_room--;
                }
                square_room--;
            }
        }
    }
    if (any == 1) {
        for (slot = 0; slot < ai_group_sizes[group] && slot < square_room && transport_room > 0; slot++) {
            unit = ai_group_units[group][slot];
            AI_Order_Go_To(unit, ship_x, ship_y, group, slot);
            if (Unit_Is_Flying(unit) == 0 && Unit_Can_Cross_Water(unit) == 0) transport_room--;
        }
    } else {
        /* never runs: with no units beside the group there is no transport room */
        for (slot = 0; slot < ai_group_sizes[group] && slot < square_room && transport_room > 0; slot++) {
            unit = ai_group_units[group][slot];
            AI_Order_Wait(unit, group, slot);
        }
    }
}

/* Lists the player's targets on `landmass` of `plane` in ai_target_x (AI_Add_Target), each with the
   strength guarding it and a value: fortresses and cities of wizards of HOSTILITY_WAR and up and
   neutral cities, worth ten times as much where the player is at war with their wizard; units in
   the open of wizards not at peace with it; nodes of wizards of HOSTILITY_HOSTILE and up, or unowned and
   guarded; standing lairs; and, when the player's fortress is on the plane, towers worth passing
   through (AI_Tower_Worth_Crossing). With none, the landmass's plan status becomes 6 (no targets).
   Changed in CP 1.60 (W488AI): the player's own towers it may cross by are listed with value 20,
   not 1.
   Changed in CP 1.60 (W491AI): an unowned node guarded by units of a wizard it is not hostile to is
   no target, and other guarded unowned nodes are worth as much as owned ones (power x 10 + 50).
   Changed in CP 1.60 (W504AI): unless at war with its wizard, a fortress is no target when the
   player has any treaty with them or is Lawful or Peaceful.
   Changed in CP 1.60 (W808AI): a tower with no units on it is listed as one of its own whoever last
   held it, and a guarded tower of a wizard of HOSTILITY_HOSTILE or more is worth 50 (was HOSTILITY_WAR and
   10). */
void far AI_List_Landmass_Targets(int player, int landmass, int plane)
{
    int x;
    int y;
    int owner;
    int square;
    int threat;
    int square_x;
    int square_y;
    int node_x;
    int node_y;
    int tower_x;
    int tower_y;
    int city_x;
    int city_y;
    int lair_x;
    int lair_y;
    int war_factor;
    int strength;
    int i;

    ai_num_targets = 0;
    /* the fortresses of wizards it is hostile enough to attack */
    for (i = 0; i < num_players; i++) {
        if (wizard_fortresses[i].plane == plane) {
            if (wizard_records[player].treaty[i] == TREATY_WAR)
                war_factor = 10;
            else
                war_factor = 1;
            /* BUG: the computer may march on a wizard's fortress far too strong for it, or pass up
               a weak one. Its strength is read at x, y before they are set to the fortress, so each
               fortress is judged by the guards of the one listed before it on the plane, and the
               first by whatever square x, y held. Fixed in CP 1.60 (W246AI). */
            if (i == 0)
                strength = (ai_square_threats[plane][y * MAP_WIDTH + x] & AI_THREAT_STRENGTH) * 5 / 4;
            else
                strength = ai_square_threats[plane][y * MAP_WIDTH + x] & AI_THREAT_STRENGTH;
            x = wizard_fortresses[i].x;
            y = wizard_fortresses[i].y;
            /* BUG: after a wizard is banished or defeated, a computer wizard hostile enough to have
               attacked them goes on sending groups to where their fortress stood, even to a city that
               is now its own. The fortress's active flag is not tested. Fixed in CP 1.60 (W504AI). */
            if (square_landmass[plane][y][x] == landmass && wizard_records[player].hostility[i] >= HOSTILITY_WAR)
                AI_Add_Target(x, y, strength, war_factor * 500);
        }
    }
    /* cities: neutral ones, and those of wizards it is hostile enough to attack */
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane) {
            owner = city_list[i].owner;
            city_x = city_list[i].x;
            city_y = city_list[i].y;
            if (owner != PLAYER_NEUTRAL && wizard_records[player].treaty[owner] == TREATY_WAR)
                war_factor = 10;
            else
                war_factor = 1;
            /* BUG: the computer weighs the guards of the human player's cities at their plain
               strength, not a quarter more as it does the human's fortress, and counts the extra
               quarter for city 0 alone, whoever holds it. The test is i == 0, the city's index,
               not owner == PLAYER_HUMAN */
            if (i == 0)
                strength = (ai_square_threats[plane][city_y * MAP_WIDTH + city_x] & AI_THREAT_STRENGTH) * 5 / 4;
            else
                strength = ai_square_threats[plane][city_y * MAP_WIDTH + city_x] & AI_THREAT_STRENGTH;
            if (owner == PLAYER_NEUTRAL) {
                if (square_landmass[plane][city_y][city_x] == landmass)
                    AI_Add_Target(city_x, city_y, strength, ((city_list[i].population +
                        city_list[i].num_buildings) * 10 + 100) * war_factor);
            } else if (owner != player && wizard_records[player].hostility[owner] >= HOSTILITY_WAR) {
                city_x = city_list[i].x;
                city_y = city_list[i].y;
                if (square_landmass[plane][city_y][city_x] == landmass) {
                    /* BUG: the computer never attacks the cities of a wizard it is hostile to
                       (HOSTILITY_HOSTILE) but not at war with (HOSTILITY_WAR). The test above already asks
                       hostility[owner] >= HOSTILITY_WAR, so the branch for HOSTILITY_HOSTILE never runs. Fixed in
                       CP 1.60. */
                    if (wizard_records[player].hostility[owner] >= HOSTILITY_WAR)
                        AI_Add_Target(city_x, city_y, strength,
                            ((city_list[i].population + city_list[i].num_buildings) * 10 + 100) *
                            war_factor);
                    else if (wizard_records[player].hostility[owner] >= HOSTILITY_HOSTILE) {
                        if (owner != PLAYER_HUMAN)
                            AI_Add_Target(city_x, city_y, strength,
                                ((city_list[i].population + city_list[i].num_buildings) * 5 + 50) *
                                war_factor);
                        else
                            AI_Add_Target(city_x, city_y, strength,
                                ((city_list[i].population + city_list[i].num_buildings) * 10 + 100) *
                                war_factor);
                    }
                }
            }
        }
    }
    /* enemy stacks in the open, worth three times as much on the landmass of its own fortress */
    for (square = landmass_square_heads[plane][landmass]; square != -1; square = landmass_square_next[plane][square]) {
        square_x = landmass_square_x[plane][square];
        square_y = landmass_square_y[plane][square];
        threat = ai_square_threats[plane][square_y * MAP_WIDTH + square_x];
        if (threat != 0 && !(threat & AI_THREAT_AT_PEACE) && !(threat & AI_THREAT_SITE) &&
            (threat & AI_THREAT_STRENGTH)) {
            if (wizard_fortresses[player].plane == plane &&
                square_landmass[plane][wizard_fortresses[player].y][wizard_fortresses[player].x] == landmass)
                AI_Add_Target(square_x, square_y, threat & AI_THREAT_STRENGTH, threat & AI_THREAT_STRENGTH);
            else
                AI_Add_Target(square_x, square_y, threat & AI_THREAT_STRENGTH, (threat & AI_THREAT_STRENGTH) / 3);
        }
    }
    /* nodes */
    for (i = 0; i < NUM_NODES; i++) {
        if (magic_nodes[i].plane == plane) {
            owner = magic_nodes[i].owner;
            if (owner != player && (wizard_records[player].hostility[owner] >= HOSTILITY_HOSTILE ||
                owner == PLAYER_NONE)) {
                node_x = magic_nodes[i].x;
                node_y = magic_nodes[i].y;
                if (square_landmass[plane][node_y][node_x] == landmass) {
                    if (owner != PLAYER_NONE)
                        AI_Add_Target(node_x, node_y, ai_square_threats[plane][node_y * MAP_WIDTH +
                            node_x] & AI_THREAT_STRENGTH,
                            magic_nodes[i].power * 10 + 50);
                    else if (ai_square_threats[plane][node_y * MAP_WIDTH + node_x] & AI_THREAT_STRENGTH)
                        AI_Add_Target(node_x, node_y, ai_square_threats[plane][node_y * MAP_WIDTH +
                            node_x] & AI_THREAT_STRENGTH,
                            magic_nodes[i].power * 5 + 25);
                }
            }
        }
    }
    /* lairs */
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1) {
            lair_x = lair_sites[i].x;
            lair_y = lair_sites[i].y;
            if (square_landmass[plane][lair_y][lair_x] == landmass)
                AI_Add_Target(lair_x, lair_y, ai_square_threats[plane][lair_y * MAP_WIDTH +
                    lair_x] & AI_THREAT_STRENGTH, 50);
        }
    }
    /* towers, only on the plane of its own fortress */
    if (wizard_fortresses[player].plane == plane) {
        for (i = 0; i < NUM_TOWERS; i++) {
            owner = tower_sites[i].owner;
            tower_x = tower_sites[i].x;
            tower_y = tower_sites[i].y;
            if (square_landmass[plane][tower_y][tower_x] == landmass &&
                AI_Tower_Worth_Crossing(player, tower_x, tower_y, plane)) {
                if (owner != player) {
                    if (wizard_records[player].hostility[owner] >= HOSTILITY_HOSTILE || owner == PLAYER_NONE) {
                        if (owner > PLAYER_NONE && wizard_records[player].hostility[owner] >= HOSTILITY_WAR)
                            AI_Add_Target(tower_x, tower_y,
                                ai_square_threats[plane][tower_y * MAP_WIDTH + tower_x] & AI_THREAT_STRENGTH, 10);
                        else if (owner == PLAYER_NONE)
                            AI_Add_Target(tower_x, tower_y,
                                ai_square_threats[plane][tower_y * MAP_WIDTH + tower_x] & AI_THREAT_STRENGTH, 150);
                    }
                } else if (square_landmass[plane][tower_y][tower_x] == landmass) {
                    AI_Add_Target(tower_x, tower_y, 0, 1);
                }
            }
        }
    }
    if (ai_num_targets == 0)
        ai_landmass_plans[plane][player].status[landmass] = LANDMASS_NO_TARGETS;
}

/* Adds x, y to the AI's target list (ai_target_x), with the strength guarding it and its value,
   while the list holds fewer than 25.
   Changed in CP 1.60 (W783AI): the target list holds up to 200 targets, not 25. */
void far AI_Add_Target(int x, int y, int strength, int value)
{
    if (ai_num_targets < MAX_AI_TARGETS) {
        ai_target_x[ai_num_targets] = x;
        ai_target_y[ai_num_targets] = y;
        ai_target_strength[ai_num_targets] = strength;
        ai_target_value[ai_num_targets] = value;
        ai_num_targets++;
    }
}

/*
 * Picks the target (ai_target_x) best worth AI group `group` at x, y attacking: one guarded by less
 * than 4/3 of its strength (Unit_Rating / 10), of the highest value for its distance, by a path if
 * the group got stuck on its last move. Returns 1 with it in *target_x, *target_y, taking it off
 * the list, else 0. `slot` serves only as a loop counter; the value the caller passes is unused.
 * Changed in CP 1.60 (W316AI): the group's strength is its units' ratings in full instead of in
 * tenths.
 * Changed in CP 1.60 (W783AI): a group may go for a target guarded by up to 4/3 of its strength,
 * worth its value / distance + 1 (was value / (4 x distance)), always checking for a path, and a
 * target already taken keeps value 1, so further groups within 5 squares may attack it too.
 */
int far AI_Pick_Group_Target(int x, int y, int *target_x, int *target_y, int group, int slot)
{
    int group_size;
    int unit;
    int strength;
    int best_worth;
    int best;
    int worth;
    int dist;
    int rating;
    int unit_plane;
    int owner;
    int stuck;      /* of the group's last unit: it could not move on its last go to */
    int i;

    group_size = ai_group_sizes[group];
    strength = 0;
    for (slot = 0; slot < group_size; slot++) {
        unit = ai_group_units[group][slot];
        if (unit != -1) {
            unit_plane = unit_list[unit].plane;
            owner = unit_list[unit].owner;
            stuck = unit_list[unit].move_blocked;
            rating = Unit_Rating(unit) / 10;
            strength += rating;
        }
    }
    best_worth = 0;
    best = -1;
    for (i = 0; i < ai_num_targets; i++) {
        if (ai_target_value[i] > 0 && ai_target_strength[i] * 3 / 4 < strength) {
            dist = Wrapped_Distance(ai_target_x[i], ai_target_y[i], x, y, MAP_WIDTH);
            if (dist < 1) dist = 1;
            worth = ai_target_value[i] / (dist * 4);
            if (worth < 1) worth = 1;
            if (worth > best_worth) {
                if (stuck == 0 || Find_Group_Path(0, 0, 0, 0, 0, 0, x, y, ai_target_x[i], ai_target_y[i], unit_plane,
                        path_x, path_y, path_move_costs, 1, 4, group_size, group_size, owner) > 0) {
                    best_worth = worth;
                    best = i;
                }
                Map_AI_Tables();
            }
        }
    }
    if (best == -1) return 0;
    *target_x = ai_target_x[best];
    *target_y = ai_target_y[best];
    ai_target_value[best] = 0;
    return 1;
}

/*
 * Gathers the player's units on `landmass` (0: at sea) of `plane` into AI groups by square (of
 * GROUP_TYPE_ constants), units under orders
 * leaving an empty slot, and counts those at or bound for the landmass's target; an attacking
 * group (ORDER_MOVE) goes on to the nearest enemy units, or with none left is released.
 * Changed in CP 1.60 (W357AI): a group under an attack order is no longer sent on to the nearest
 * enemy units or released when the landmass is listed again.
 */
void far AI_List_Landmass_Groups(int player, int landmass, int plane)
{
    int x;
    int y;
    int unit_plane;
    int found;
    int enemy_x;
    int enemy_y;
    int unit;
    int i, j;

    ai_num_groups = 0;
    ai_units_to_target = 0;
    ai_units_at_target = 0;
    for (i = 0; i < MAX_AI_GROUPS; i++) {
        ai_group_x[i] = -1;
        ai_group_y[i] = -1;
        ai_group_plane[i] = -1;
        ai_group_sizes[i] = 0;
    }
    for (i = 0; i < unit_count; i++) {
        /* BUG: once the computer has 80 groups on a landmass, its further units are left out even
           where they stand with a group already listed: they get no orders with it, and those at
           the target are not counted. The test of ai_num_groups, which only a new group needs,
           stops every unit after the 80th group. Fixed in CP 1.60 (W549AI). */
        if (ai_num_groups < MAX_AI_GROUPS && unit_list[i].owner == player) {
            unit_plane = unit_list[i].plane;
            if (unit_plane == plane) {
                x = unit_list[i].x;
                y = unit_list[i].y;
                if (ai_landmass_target_x[landmass] == x && ai_landmass_target_y[landmass] == y)
                    ai_units_at_target++;
                if (square_landmass[unit_plane][y][x] == landmass) {
                    found = -1;
                    for (j = 0; j < ai_num_groups; j++) {
                        if (ai_group_x[j] == x && ai_group_y[j] == y && ai_group_plane[j] == unit_plane)
                            found = j;
                    }
                    if (found == -1) {
                        ai_group_x[ai_num_groups] = x;
                        ai_group_y[ai_num_groups] = y;
                        ai_group_plane[ai_num_groups] = unit_plane;
                        ai_group_sizes[ai_num_groups] = 1;
                        /* going to, purifying or building a road */
                        if (unit_list[i].order == ORDER_GO_TO || unit_list[i].order == ORDER_PURIFY ||
                            unit_list[i].order == ORDER_BUILD_ROAD) {
                            ai_group_units[ai_num_groups][0] = -1;
                            if (unit_list[i].dest_x == ai_landmass_target_x[landmass] &&
                                unit_list[i].dest_y == ai_landmass_target_y[landmass])
                                ai_units_to_target++;
                        } else {
                            ai_group_units[ai_num_groups][0] = i;
                        }
                        if (ai_square_threats[unit_plane][y * MAP_WIDTH + x] != 0) {
                            if (wizard_fortresses[player].x == x && wizard_fortresses[player].y == y &&
                                wizard_fortresses[player].plane == unit_plane)
                                ai_group_types[ai_num_groups] = GROUP_TYPE_FORTRESS;
                            else
                                ai_group_types[ai_num_groups] = GROUP_TYPE_GARRISON;
                        } else {
                            ai_group_types[ai_num_groups] = GROUP_TYPE_IN_THE_FIELD;
                        }
                        ai_num_groups++;
                    } else {
                        if (unit_list[i].order == ORDER_GO_TO || unit_list[i].order == ORDER_PURIFY ||
                            unit_list[i].order == ORDER_BUILD_ROAD) {
                            ai_group_units[found][ai_group_sizes[found]] = -1;
                            if (unit_list[i].dest_x == ai_landmass_target_x[landmass] &&
                                unit_list[i].dest_y == ai_landmass_target_y[landmass])
                                ai_units_to_target++;
                        } else {
                            ai_group_units[found][ai_group_sizes[found]] = i;
                        }
                        ai_group_sizes[found] += 1;
                    }
                }
            }
        }
    }
    for (i = 0; i < ai_num_groups; i++) {
        if (ai_group_types[i] == GROUP_TYPE_IN_THE_FIELD) {
            unit = ai_group_units[i][0];
            if (unit != -1 && unit_list[unit].order == ORDER_MOVE) {
                if (AI_Nearest_Enemy_Group_Square(i, landmass, &enemy_x, &enemy_y, plane) == 1) {
                    for (j = 0; j < ai_group_sizes[i]; j++)
                        AI_Order_Go_To(ai_group_units[i][j], enemy_x, enemy_y, i, j);
                } else {
                    for (j = 0; j < ai_group_sizes[i]; j++)
                        unit_list[ai_group_units[i][j]].order = ORDER_NONE;
                    ai_group_types[i] = GROUP_TYPE_IDLE;
                }
            } else if (ai_group_sizes[i] + 1 < 3) {   /* a lone unit */
                ai_group_types[i] = GROUP_TYPE_IDLE;
            }
        }
    }
}

/*
 * Finds the square of `landmass` nearest AI group `group` holding units of a wizard not at peace
 * with the player, off any city, lair or node (ai_square_threats); returns 1 with it in *x_out,
 * *y_out, else 0.
 */
int far AI_Nearest_Enemy_Group_Square(int group, int landmass, int *x_out, int *y_out, int plane_arg)
{
    unsigned threat;
    int dist, best_dist, best_x, best_y, group_x, group_y, x, y;
    int plane = plane_arg, square;

    best_dist = NO_DISTANCE;
    group_x = ai_group_x[group];
    group_y = ai_group_y[group];
    for (square = landmass_square_heads[plane][landmass]; square != -1; square = landmass_square_next[plane][square]) {
        x = landmass_square_x[plane][square];
        y = landmass_square_y[plane][square];
        threat = ai_square_threats[plane][y * MAP_WIDTH + x];
        if ((threat & AI_THREAT_STRENGTH) && !(threat & AI_THREAT_AT_PEACE) && !(threat & AI_THREAT_SITE)) {
            dist = Wrapped_Distance(group_x, group_y, x, y, MAP_WIDTH);
            if (dist < best_dist) {
                best_dist = dist;
                best_x = x;
                best_y = y;
            }
        }
    }
    if (best_dist < NO_DISTANCE) {
        *x_out = best_x;
        *y_out = best_y;
        return 1;
    }
    return 0;
}

/* Halts each of the AI's own groups (ai_own_groups) under a go to order that stands within a
   square of another's city on `plane` holding fewer than 4 units: clears its units' orders and
   the group's, to be given new ones. Its caller passes a plane it has not yet set. */
void far AI_Halt_Near_Weak_Cities(int plane, int player)
{
    int j;
    int x;
    int y;
    int group_plane;
    int found;
    int left;
    int top;
    int right;
    int bottom;
    int city_x;
    int city_y;
    int city_plane;
    int num_units;
    int i;
    int n;

    for (i = 0; i < ai_num_own_groups; i++) {
        if (ai_own_groups[i].group_order != ORDER_GO_TO)
            continue;
        x = ai_own_groups[i].x;
        y = ai_own_groups[i].y;
        group_plane = ai_own_groups[i].plane;
        left = x - 1;
        top = y - 1;
        right = x + 1;
        bottom = y + 1;
        found = 0;
        for (n = 0; n < city_count && found == 0; n++) {
            if (city_list[n].x < left)
                continue;
            if (city_list[n].x > right)
                continue;
            if (city_list[n].y < top)
                continue;
            if (city_list[n].y > bottom)
                continue;
            if (city_list[n].plane != plane)
                continue;
            if (city_list[n].owner == player)
                continue;
            num_units = 0;
            city_x = city_list[n].x;
            city_y = city_list[n].y;
            city_plane = city_list[n].plane;
            for (j = 0; j < unit_count; j++) {
                if (unit_list[j].x == city_x && unit_list[j].y == city_y
                    && unit_list[j].plane == city_plane)
                    num_units++;
            }
            if (num_units < 4)
                found = 1;
        }
        if (found == 1) {
            for (n = 0; n < unit_count; n++) {
                if (unit_list[n].x == x && unit_list[n].y == y
                    && unit_list[n].plane == group_plane)
                    unit_list[n].order = ORDER_NONE;
            }
            ai_own_groups[i].group_order = ORDER_NONE;
        }
    }
}

/* Disbands the computer player's units its income cannot keep: while its food or gold per turn
   (Wizard_Net_Income) falls short, its lowest-rated normal unit or hero on land, rated double on a
   landmass whose ai_landmass_surplus is exactly 0, each counted as 1 food and its gold upkeep;
   then, while its mana falls short, likewise its fantastic units, each counted as its upkeep.
   Changed in CP 1.60 (W248AI): the computer disbands no fantastic unit while it holds Time Stop.
   Changed in CP 1.60 (W435AI): the computer never disbands a hero for lack of food or gold.
   Changed in CP 1.60 (W548AI): a unit's rating counts double on its plane's target landmass, in
   place of on a landmass with no surplus, so units there are disbanded last. */
void far AI_Disband_Unaffordable_Units(int player)
{
    int gold;
    int food;
    int mana;
    int pass;
    int best_rating;
    int rating;
    int best_unit;
    int food_short;
    int gold_short;
    int mana_short;
    int plane;
    int landmass;
    int upkeep;
    int unused;
    int i;

    Wizard_Net_Income(player, &gold, &food, &mana);
    mana_short = 0;
    food_short = 0;
    gold_short = 0;
    unused = 0;
    if (food < 0) food_short += -food;
    if (gold < 0) gold_short += -gold;
    if (mana < 0) mana_short += -mana;
    for (pass = 0; (food_short > 0 || gold_short > 0) && pass < 200; pass++) {
        best_rating = 10000;
        best_unit = -1;
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].unit_type >= UNIT_MAGIC_SPIRIT) continue;   /* the first fantastic unit */
            if (unit_list[i].owner != player) continue;
            plane = unit_list[i].plane;
            landmass = square_landmass[plane][unit_list[i].y][unit_list[i].x];
            if (landmass > 0) {
                rating = Unit_Rating(i) / 10;
                if (ai_landmass_surplus[plane][landmass] == 0) rating = rating * 2;
                if (rating < best_rating) {
                    best_rating = rating;
                    best_unit = i;
                }
            }
        }
        if (best_unit != -1) {
            food_short--;
            upkeep = unit_types[unit_list[best_unit].unit_type].upkeep *
                ai_difficulty_percent[game_difficulty][AI_PERCENT_UPKEEP] / 100;
            if (upkeep == 0) upkeep = 1;
            gold_short -= upkeep;
            Remove_Unit(best_unit, REMOVE_KILLED);
            unit_list[best_unit].plane = PLANE_ARCANUS;
        }
    }
    for (pass = 0; mana_short > 0 && pass < 200; pass++) {
        best_rating = 10000;
        best_unit = -1;
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].unit_type < UNIT_MAGIC_SPIRIT) continue;
            if (unit_list[i].owner != player) continue;
            plane = unit_list[i].plane;
            landmass = square_landmass[plane][unit_list[i].y][unit_list[i].x];
            if (landmass > 0) {
                /* BUG: short of mana, the computer disbands not its weakest fantastic unit but one
                   whose unit type number happens to index a weak or empty unit. Unit_Rating is
                   passed unit_list[i].unit_type, not i. Fixed in CP 1.60 (IW164). */
                rating = Unit_Rating(unit_list[i].unit_type) / 10;
                if (ai_landmass_surplus[plane][landmass] == 0) rating = rating * 2;
                if (rating < best_rating) {
                    best_rating = rating;
                    best_unit = i;
                }
            }
        }
        if (best_unit != -1) {
            upkeep = unit_types[unit_list[best_unit].unit_type].upkeep *
                ai_difficulty_percent[game_difficulty][AI_PERCENT_UPKEEP] / 100;
            if (upkeep <= 0) upkeep = 1;
            mana_short -= upkeep;
            Remove_Unit(best_unit, REMOVE_KILLED);
            unit_list[best_unit].plane = PLANE_ARCANUS;
        }
    }
}

/* Moves each of the computer player's groups (ai_own_groups) on its fortress's plane that stands
   on a tower or in its own city under Astral Gate, and may change planes there, to the other
   plane, with every unit on that square. Returns 0 at once under Planar Seal, else nothing.
   Changed in CP 1.60 (W340AI): units with Planar Travel or Plane Shift also cross to the other
   plane wherever a group may change planes.
   Changed in CP 1.60 (W341AI): through its own city's Astral Gate only the units beyond the first 6
   cross, and only those that can stand on the square beyond: no ships, no Wind Walking units, and
   walkers only onto land.
   Changed in CP 1.60 (W380AI): a group standing at its fortress no longer changes planes. */
int far AI_Move_Groups_Off_Home_Plane(int player)
{
    int i, group;
    int tower;
    int other_plane;
    int x;
    int y;
    int group_plane;
    int city;

    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].enchantments[GLOBAL_PLANAR_SEAL] != 0)
            return 0;
    }
    other_plane = 1 - wizard_fortresses[player].plane;
    for (group = 0; group < ai_num_own_groups; group++) {
        group_plane = ai_own_groups[group].plane;
        if (group_plane == other_plane)
            continue;
        x = ai_own_groups[group].x;
        y = ai_own_groups[group].y;
        if (Group_Can_Change_Planes_At(x, y, group_plane) != 1)
            continue;
        for (tower = 0; tower < NUM_TOWERS; tower++) {
            if (tower_sites[tower].x == x && tower_sites[tower].y == y) {
                for (i = 0; i < unit_count; i++) {
                    if (unit_list[i].x == x && unit_list[i].y == y)
                        unit_list[i].plane = other_plane;
                }
                ai_own_groups[group].plane = other_plane;
            }
        }
        for (city = 0; city < city_count; city++) {
            if (city_list[city].owner != player)
                continue;
            if (city_list[city].city_spells[CITY_SPELL_ASTRAL_GATE] == 0)
                continue;
            if (city_list[city].x == x && city_list[city].y == y) {
                for (i = 0; i < unit_count; i++) {
                    if (unit_list[i].x == x && unit_list[i].y == y)
                        unit_list[i].plane = other_plane;
                }
                ai_own_groups[group].plane = other_plane;
            }
        }
    }
    /* no return value here, as in the original */
}

/*
 * Sends the transports of each of the AI's groups not yet given orders that stands on land, as in
 * a city, out to a square of water beside it.
 */
void far AI_Send_Transports_To_Sea(void)
{
    int x, y, plane, landmass, dy, water_x, water_y, found;
    register int group, dx;

    for (group = 0; group < ai_num_own_groups; group++) {
        if (ai_own_groups[group].strength == -1) continue;
        if ((ai_own_groups[group].flags & AI_GROUP_TRANSPORT) == 0) continue;
        x = ai_own_groups[group].x;
        y = ai_own_groups[group].y;
        plane = ai_own_groups[group].plane;
        landmass = square_landmass[plane][y][x];
        water_x = 0;
        water_y = 0;
        found = 0;
        if (landmass == 0) continue;
        for (dy = -1; dy < 2; dy++) {
            for (dx = -1; dx < 2; dx++) {
                if ((dy != 0 || dx != 0) && dx + x < MAP_WIDTH && dy + y < MAP_HEIGHT && dx + x >= 0 &&
                    dy + y >= 0 && Wrapped_Square_Is_Ocean_Or_Shore(dx + x, dy + y, plane) == 1) {
                    water_x = x + dx;
                    water_y = y + dy;
                    found = 1;
                }
            }
        }
        if (found == 1) AI_Group_Send_Transports(group, water_x, water_y);
    }
}

/*
 * Sends the noncombat units of the AI's groups on a city or other site (GROUP_TYPE_GARRISON and
 * GROUP_TYPE_FORTRESS) out to an empty land square beside it: those with Create Outpost or Construction,
 * and those with Meld With Node unless they stand on a node of `plane`.
 */
void far AI_Send_Noncombat_Units_Out(int plane)
{
    int dest_x, dest_y, group_size, type, unit, x, y, node, on_node;
    register int group, slot;

    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] < GROUP_TYPE_GARRISON)
            continue;
        group_size = ai_group_sizes[group];
        for (slot = 0; slot < group_size; slot++) {
            unit = ai_group_units[group][slot];
            if (unit == -1)
                continue;
            type = unit_list[unit].unit_type;
            if ((unit_types[type].abilities & ABILITY_CREATE_OUTPOST) || unit_types[type].construction > 0) {
                if (Find_Empty_Adjacent_Land_Square(ai_group_x[group], ai_group_y[group],
                    ai_group_plane[group], &dest_x, &dest_y) == 1)
                    AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
            } else if (unit_types[type].abilities & ABILITY_MELD_WITH_NODE) {
                x = unit_list[unit].x;
                y = unit_list[unit].y;
                on_node = 0;
                for (node = 0; node < NUM_NODES && on_node == 0; node++) {
                    if (magic_nodes[node].x == x && magic_nodes[node].y == y && magic_nodes[node].plane == plane)
                        on_node = 1;
                }
                if (on_node == 0 && Find_Empty_Adjacent_Land_Square(ai_group_x[group], ai_group_y[group],
                    ai_group_plane[group], &dest_x, &dest_y) == 1)
                    AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
            }
        }
    }
}

/* Lists the AI's nine strongest units free to send out (ai_strongest_units) and its nine strongest
   that can fly or cross water (ai_water_crosser_units), from the AI groups on the current landmass:
   all of a lone unit or a group in the open (unless its first unit is already on its way), and all
   but five of a group on a city or other site, or at its fortress before turn 100.
   Changed in CP 1.60 (W244AI): before turn 100 a group of 5 or more on a city or other site, or of
   6 or more at its fortress, gives up to 2 units; from turn 100 a group of 7 or more on a city
   gives all but 8, one on a node all but 3, and one at its fortress none.
   Changed in CP 1.60 (W333AI): a group in the open gives all its units only when it has 5 or fewer,
   even with units under orders, and none with 6 or more. */
void far AI_List_Strongest_Units(void)
{
    int group, group_size;

    ai_num_strongest = 0;
    ai_num_water_crossers = 0;
    ai_strongest_min_strength = 10000;
    ai_water_crosser_min_strength = 10000;
    for (group = 0; group < ai_num_groups; group++) {
        group_size = ai_group_sizes[group];
        if (ai_group_types[group] == GROUP_TYPE_FORTRESS) {
            if (game_turn < 100 && group_size > 5)
                AI_Add_Strongest_Of_Group(group, group_size, group_size - 5);
        } else if (ai_group_types[group] == GROUP_TYPE_GARRISON) {
            if (group_size > 5)
                AI_Add_Strongest_Of_Group(group, group_size, group_size - 5);
        } else if (ai_group_types[group] == GROUP_TYPE_IDLE ||
            (ai_group_types[group] == GROUP_TYPE_IN_THE_FIELD && ai_group_units[group][0] != -1)) {
            AI_Add_Strongest_Of_Group(group, group_size, group_size);
        }
    }
}

/* Adds the up to `max_units` strongest combat units of AI group `group` (none with Construction,
   Create Outpost, Meld With Node or a transport's room; rated Unit_Rating / 10) to the AI's nine
   strongest units, and those that can fly or cross water to its nine strongest water crossers,
   each list kept sorted strongest first. `group_size` is the group's ai_group_sizes.
   Changed in CP 1.60 (W316AI): the group's units are rated in full instead of in tenths.
   Changed in CP 1.60 (W369FIX): a unit counts as crossing water by any means (flight, water or wind
   walking, non-corporeality, by ability, enchantment or item), not only its own flight or
   swimming. */
void far AI_Add_Strongest_Of_Group(int group, int group_size, int max_units)
{
    int unit, group_slot, type, crosses_water, entry, pick, strength, count;
    int slots[10], strengths[10], units[10];
    int i, j;

    count = 0;
    for (group_slot = 0; group_slot < group_size; group_slot++) {
        unit = ai_group_units[group][group_slot];
        if (unit == -1)
            continue;
        type = unit_list[unit].unit_type;
        if (unit_types[type].construction == 0 && !(unit_types[type].abilities & ABILITY_CREATE_OUTPOST) &&
            !(unit_types[type].abilities & ABILITY_MELD_WITH_NODE) &&
            unit_types[type].transport_capacity == 0) {
            slots[count] = group_slot;
            units[count] = unit;
            /* BUG: the units the computer sends out as its strongest are not. Unit_Rating is passed
               the unit type, not the unit, so each is rated as the unit whose index is its unit
               type number. Fixed in CP 1.60 (W249FIX). */
            strengths[count] = Unit_Rating(type) / 10;
            count++;
        }
    }
    for (j = 0; j < count - 1; j++) {
        for (i = 0; i < count - 1; i++) {
            if (strengths[i] < strengths[i + 1]) {
                Swap_Ints(&strengths[i], &strengths[i + 1]);
                Swap_Ints(&slots[i], &slots[i + 1]);
                Swap_Ints(&units[i], &units[i + 1]);
            }
        }
    }
    if (max_units < count)
        count = max_units;
    for (pick = 0; pick < count; pick++) {
        group_slot = slots[pick];
        unit = units[pick];
        strength = strengths[pick];
        if (Unit_Is_Flying(unit) || Unit_Can_Cross_Water(unit))
            crosses_water = 1;
        else
            crosses_water = 0;
        if (ai_num_strongest < MAX_STACK_UNITS) {
            ai_strongest_slots[ai_num_strongest] = group_slot;
            ai_strongest_groups[ai_num_strongest] = group;
            ai_strongest_strengths[ai_num_strongest] = strength;
            ai_strongest_units[ai_num_strongest] = unit;
            ai_num_strongest++;
            if (strength < ai_strongest_min_strength)
                ai_strongest_min_strength = strength;
        } else if (strength > ai_strongest_min_strength) {
            /* replaces the weakest */
            entry = 0;
            for (j = 0; j < MAX_STACK_UNITS; j++)
                if (ai_strongest_strengths[j] == ai_strongest_min_strength)
                    entry = j;
            ai_strongest_slots[entry] = group_slot;
            ai_strongest_groups[entry] = group;
            ai_strongest_strengths[entry] = strength;
            ai_strongest_units[entry] = unit;
            ai_strongest_min_strength = 10000;
            for (j = 0; j < MAX_STACK_UNITS; j++)
                if (ai_strongest_strengths[j] < ai_strongest_min_strength)
                    ai_strongest_min_strength = ai_strongest_strengths[j];
        }
        if (crosses_water == 1) {
            if (ai_num_water_crossers < MAX_STACK_UNITS) {
                ai_water_crosser_slots[ai_num_water_crossers] = group_slot;
                ai_water_crosser_groups[ai_num_water_crossers] = group;
                ai_water_crosser_strengths[ai_num_water_crossers] = strength;
                ai_water_crosser_units[ai_num_water_crossers] = unit;
                ai_num_water_crossers++;
                /* BUG: once nine water crossers are listed, a stronger one may replace the first
                   of them, often the strongest, in place of the weakest. The least is set from
                   Unit_Rating(unit) / 10, not the strength listed (rated by unit type above), so
                   it may match no entry, and the search for the weakest falls to entry 0. Fixed in
                   CP 1.60 (W581AI). */
                if (strength < ai_water_crosser_min_strength)
                    ai_water_crosser_min_strength = Unit_Rating(unit) / 10;
            } else if (strength > ai_water_crosser_min_strength) {
                entry = 0;
                for (j = 0; j < MAX_STACK_UNITS; j++)
                    if (ai_water_crosser_strengths[j] == ai_water_crosser_min_strength)
                        entry = j;
                ai_water_crosser_slots[entry] = group_slot;
                ai_water_crosser_groups[entry] = group;
                ai_water_crosser_strengths[entry] = strength;
                ai_water_crosser_units[entry] = unit;
                ai_water_crosser_min_strength = 10000;
                for (j = 0; j < MAX_STACK_UNITS; j++)
                    if (ai_water_crosser_strengths[j] < ai_water_crosser_min_strength)
                        ai_water_crosser_min_strength = ai_water_crosser_strengths[j];
            }
        }
    }
    for (j = 0; j < ai_num_strongest - 1; j++) {
        for (i = 0; i < ai_num_strongest - 1; i++) {
            if (ai_strongest_strengths[i] < ai_strongest_strengths[i + 1]) {
                Swap_Ints(&ai_strongest_slots[i], &ai_strongest_slots[i + 1]);
                Swap_Ints(&ai_strongest_groups[i], &ai_strongest_groups[i + 1]);
                Swap_Ints(&ai_strongest_strengths[i], &ai_strongest_strengths[i + 1]);
                Swap_Ints(&ai_strongest_units[i], &ai_strongest_units[i + 1]);
            }
        }
    }
    for (j = 0; j < ai_num_water_crossers - 1; j++) {
        for (i = 0; i < ai_num_water_crossers - 1; i++) {
            if (ai_water_crosser_strengths[i] < ai_water_crosser_strengths[i + 1]) {
                Swap_Ints(&ai_water_crosser_slots[i], &ai_water_crosser_slots[i + 1]);
                Swap_Ints(&ai_water_crosser_groups[i], &ai_water_crosser_groups[i + 1]);
                Swap_Ints(&ai_water_crosser_strengths[i], &ai_water_crosser_strengths[i + 1]);
                Swap_Ints(&ai_water_crosser_units[i], &ai_water_crosser_units[i + 1]);
            }
        }
    }
}

/* Sends each of the AI's units with Meld With Node to the nearest node on its plane not
   `player`'s, unguarded (ai_square_threats exactly AI_THREAT_SITE), on a landmass of plan status
   1 (held) or 5 and up, or with one of player's units on it; a unit standing on it melds
   (AI_Order_Meld). */
void far AI_Send_Melders(int player)
{
    int best_node;
    int best_dist;
    int j;
    int count;
    int unit;
    int other;
    int x;
    int y;
    int node_x;
    int node_y;
    int dist;
    int own_unit_there;
    int plane;
    int landmass;
    register int node;
    register int i;

    for (i = 0; i < ai_num_groups; i++) {
        count = ai_group_sizes[i];
        for (j = 0; j < count; j++) {
            unit = ai_group_units[i][j];
            /* the original tests the ability before the empty slot (-1), harmlessly: either way
               the slot is passed over */
            if (!(unit_types[unit_list[unit].unit_type].abilities & ABILITY_MELD_WITH_NODE))
                continue;
            if (unit == -1)
                continue;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            plane = unit_list[unit].plane;
            best_node = -1;
            best_dist = NO_DISTANCE;
            for (node = 0; node < NUM_NODES; node++) {
                if (magic_nodes[node].plane != plane)
                    continue;
                if (magic_nodes[node].owner == player)
                    continue;
                node_x = magic_nodes[node].x;
                node_y = magic_nodes[node].y;
                if (ai_square_threats[plane][node_y * MAP_WIDTH + node_x] != AI_THREAT_SITE)
                    continue;
                landmass = square_landmass[plane][node_y][node_x];
                own_unit_there = 0;
                for (other = 0; other < unit_count; other++) {
                    if (unit_list[other].owner == player && unit_list[other].x == node_x &&
                        unit_list[other].y == node_y && unit_list[other].plane == plane)
                        own_unit_there = 1;
                }
                if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_HELD ||
                    ai_landmass_plans[plane][player].status[landmass] >= LANDMASS_STAGING ||
                    own_unit_there == 1) {
                    dist = Wrapped_Distance(node_x, node_y, x, y, MAP_WIDTH);
                    if (dist < best_dist) {
                        best_dist = dist;
                        best_node = node;
                    }
                }
            }
            if (best_node != -1) {
                if (best_dist == 0) {
                    AI_Order_Meld(unit, i, j);
                } else {
                    node_x = magic_nodes[best_node].x;
                    node_y = magic_nodes[best_node].y;
                    AI_Order_Go_To(unit, node_x, node_y, i, j);
                }
            }
        }
    }
}

/*
 * Sends out the units with Create Outpost in the player's AI groups on `landmass`: each settles
 * where it stands at a chance in 5 its wizard's objective sets (Expansionist most), if the site
 * is good and, from turn 100, no other's units are within 3 squares (or 1 in 5); else crosses at
 * a tower (AI_Find_Crossing_Tower), goes to the landmass's best city site for its distance, or
 * heads for a new landmass (AI_Send_Settlers_To_New_Landmass). Returns 0, or nothing.
 * Changed in CP 1.60 (IW158): from turn 42 a settler has a 1 in 10 chance of heading straight for a
 * new landmass, Militarists, Perfectionists and Theurgists get chances of 6, 4 and 5 in place of 2,
 * 1 and 3, and a site's score counts special gold x4, power x6 and nightshade x5 (was x3, x5, x10).
 */
int far AI_Send_Settlers(int player, int landmass)
{
    int survey_plane;
    int tower_x, tower_y;
    int slot;
    int group_size;
    int x;
    int y;
    int dist;
    int sailable_nearby, unexplored;
    int settle_chance;
    int empty_site_group;
    int best_score;
    int square_y;
    int square_x;
    int max_population, production_bonus, gold_bonus, unit_cost_reduction, terrain_special_gold,
        terrain_special_power, nightshade;
    int score;
    int mithril_ore, adamantium_ore;
    int best_x, best_y;
    int plane;
    int square;
    register int group;
    register int unit;

    settle_chance = 1;   /* in 5 */
    if (wizard_records[player].objective == OBJECTIVE_EXPANSIONIST)
        settle_chance = 4;
    else if (wizard_records[player].objective == OBJECTIVE_MILITARIST)
        settle_chance = 2;
    else if (wizard_records[player].objective == OBJECTIVE_PRAGMATIST)
        settle_chance = 2;
    else if (wizard_records[player].objective == OBJECTIVE_PERFECTIONIST)
        settle_chance = 1;
    else if (wizard_records[player].objective == OBJECTIVE_THEURGIST)
        settle_chance = 3;
    empty_site_group = 0;
    for (group = 0; group < ai_num_groups; group++) {
        /* LATENT BUG: the landmass's settlers would all be held back for the turn while a city or
           other site held an empty group of the player's, which cannot be. AI_List_Landmass_Groups
           starts every group with the unit that made it (ai_group_sizes 1), so
           ai_group_sizes[group] < 1 is never true */
        if (ai_group_types[group] == GROUP_TYPE_GARRISON && ai_group_sizes[group] < 1)
            empty_site_group = 1;
    }
    if (empty_site_group == 1)
        return 0;
    for (group = 0; group < ai_num_groups; group++) {
        group_size = ai_group_sizes[group];
        for (slot = 0; slot < group_size; slot++) {
            unit = ai_group_units[group][slot];
            if (unit == -1)
                continue;
            if (!(unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST))
                continue;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            plane = unit_list[unit].plane;
            if ((Other_Unit_Nearby(x, y, plane, 3, player) == 0 || game_turn < 100 || Roll_Die(5) == 1) &&
                City_Site_Problem(x, y, plane) == SITE_PROBLEM_NONE && Roll_Die(5) <= settle_chance) {
                AI_Order_Settle(unit, group, slot);
                continue;
            }
            if (AI_Find_Crossing_Tower(player, unit, &tower_x, &tower_y, plane) == 1) {
                AI_Order_Go_To(unit, tower_x, tower_y, group, slot);
                continue;
            }
            best_score = -1;
            for (square = landmass_square_heads[plane][landmass]; square != -1;
                square = landmass_square_next[plane][square]) {
                square_x = landmass_square_x[plane][square];
                square_y = landmass_square_y[plane][square];
                if (City_Site_Problem(square_x, square_y, plane) != SITE_PROBLEM_NONE)
                    continue;
                if (ai_square_threats[plane][square_y * MAP_WIDTH + square_x] & AI_THREAT_STRENGTH)
                    continue;
                dist = Approximate_Distance(x, y, square_x, square_y);
                if (dist == 0)
                    continue;
                /* BUG: the computer's settlers may choose their city site by the land of the other
                   plane, or of memory off both maps. survey_plane is never set, so
                   Survey_City_Site gets whatever the stack holds, not `plane`. Fixed in CP 1.60
                   (W448AI). */
                Survey_City_Site(square_x, square_y, survey_plane, &max_population, &production_bonus, &gold_bonus,
                    &unit_cost_reduction, &terrain_special_gold, &terrain_special_power, &nightshade, &mithril_ore,
                    &adamantium_ore, &sailable_nearby, &unexplored);
                score = (max_population * 10 + production_bonus + gold_bonus + unit_cost_reduction +
                         terrain_special_gold * 3 + terrain_special_power * 5 + nightshade * 10 +
                         mithril_ore * 20 + adamantium_ore * 50 + sailable_nearby * 50) / dist;
                Map_AI_Tables();
                if (score > best_score) {
                    best_score = score;
                    best_x = square_x;
                    best_y = square_y;
                }
            }
            if (best_score == -1)
                AI_Send_Settlers_To_New_Landmass(unit, x, y, plane, player, group, slot);
            else
                AI_Order_Go_To(unit, best_x, best_y, group, slot);
        }
    }
    /* no return value here, as in the original */
}

/* Finds the first corrupted square of `landmass` on `plane` free of others' units that has
   within 2 squares an unguarded site (ai_square_threats exactly AI_THREAT_SITE: one of the
   player's cities, or a node or lair, with no other's units or guards); returns 0 if there is
   none. Else each unit with Purify in the AI's groups of GROUP_TYPE_IDLE (mostly lone units in the open)
   purifies the corrupted square it stands on (AI_Order_Purify) or goes to the one found. Returns
   nothing then. */
int far AI_Send_Purifiers(int landmass, int plane)
{
    int x;
    int y;
    int found;
    int square;
    int target_x;
    int target_y;
    int dx;
    int dy;
    int square_x;
    int square_y;
    int count;
    int j;
    int unit;
    int i;

    found = 0;
    for (square = landmass_square_heads[plane][landmass]; square != -1 && found == 0;
        square = landmass_square_next[plane][square]) {
        square_x = landmass_square_x[plane][square];
        square_y = landmass_square_y[plane][square];
        if ((square_flags[plane][square_y][square_x] & SQUARE_CORRUPTION) &&
            !(ai_square_threats[plane][square_y * MAP_WIDTH + square_x] & AI_THREAT_STRENGTH)) {
            /* LATENT BUG: near the map's edges the computer would send its purifiers to a corrupted
               square with no unguarded site within 2 squares, or pass over one that has. The
               squares round it, (dy + square_y) * 60 + dx + square_x, are not wrapped: beside the
               west or east edge the row would run on into the next one, so a site a row out of
               place would count and one just across the edge be missed, and beside the top or
               bottom edge memory off the map is read. Nothing sets it off: landmasses lie
               only in columns 2-57, so the squares within 2 stay in their own rows; a square
               of row 1 or 38 (a one-square lake made Desert, on the landmass beside it) reads rows
               -2, -1 or 40, 41, which hold the AI groups' sizes or zeros, never AI_THREAT_SITE */
            for (dy = -2; dy < 3; dy++) {
                for (dx = -2; dx < 3; dx++) {
                    if (ai_square_threats[plane][(dy + square_y) * MAP_WIDTH + dx + square_x] == AI_THREAT_SITE) {
                        found = 1;
                        target_x = square_x;
                        target_y = square_y;
                    }
                }
            }
        }
    }
    if (found == 0)
        return 0;
    for (i = 0; i < ai_num_groups; i++) {
        if (ai_group_types[i] != GROUP_TYPE_IDLE)
            continue;
        count = ai_group_sizes[i];
        for (j = 0; j < count; j++) {
            unit = ai_group_units[i][j];
            if (unit == -1)
                continue;
            if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_PURIFY) {
                x = unit_list[unit].x;
                y = unit_list[unit].y;
                if (square_flags[plane][y][x] & SQUARE_CORRUPTION)
                    AI_Order_Purify(unit, i, j);
                else
                    AI_Order_Go_To(unit, target_x, target_y, i, j);
            }
        }
    }
}

/* Sends each unit with Construction in the AI's groups to the nearest city on its plane, of any
   owner (on `landmass` unless its group crosses water); within a square
   of it, has the unit build a road (AI_Order_Build_Road) to the nearest city of that city's
   landmass not yet joined to it by road. */
void far AI_Send_Engineers(int landmass)
{
    int i;
    int x;
    int y;
    int want_landmass;
    int best_dist;
    int city_landmass;
    int dist;
    int city;
    int road_city;
    int count;
    int j;
    int unit;
    int plane;
    int unused_1;
    int unused_2;
    int other;

    unused_1 = 0xD4EA;
    unused_2 = 0xD526;
    for (i = 0; i < ai_num_groups; i++) {
        count = ai_group_sizes[i];
        for (j = 0; j < count; j++) {
            unit = ai_group_units[i][j];
            if (unit == -1)
                continue;
            if (unit_types[unit_list[unit].unit_type].construction <= 0)
                continue;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            plane = unit_list[unit].plane;
            want_landmass = landmass;
            city = -1;
            best_dist = NO_DISTANCE;
            for (other = 0; other < city_count; other++) {
                if (city_list[other].plane != plane)
                    continue;
                /* BUG: the computer's engineers that cannot cross water may be sent to a city on
                   another landmass, and ones that can be kept to their own. i numbers the
                   landmass's AI groups (ai_group_units), not ai_own_groups, so this reads an
                   unrelated group's AI_GROUP_CROSSES_WATER */
                if ((ai_own_groups[i].flags & AI_GROUP_CROSSES_WATER)
                    || square_landmass[plane][city_list[other].y][city_list[other].x] == want_landmass) {
                    dist = Wrapped_Distance(x, y, city_list[other].x, city_list[other].y, MAP_WIDTH);
                    if (dist < best_dist) {
                        best_dist = dist;
                        city = other;
                    }
                }
            }
            if (city == -1)
                continue;
            if (best_dist > 1) {
                AI_Order_Go_To(unit, city_list[city].x, city_list[city].y, i, j);
                continue;
            }
            road_city = -1;
            best_dist = NO_DISTANCE;
            city_landmass = square_landmass[plane][city_list[city].y][city_list[city].x];
            for (other = 0; other < city_count; other++) {
                if (other == city)
                    continue;
                if (city_list[other].plane != plane)
                    continue;
                if (Far_Test_Bit(other, city_list[city].road_connections))
                    continue;
                if (square_landmass[plane][city_list[other].y][city_list[other].x] == city_landmass) {
                    dist =
                        Wrapped_Distance(city_list[city].x, city_list[city].y, city_list[other].x,
                            city_list[other].y, MAP_WIDTH);
                    if (dist < best_dist) {
                        best_dist = dist;
                        road_city = other;
                    }
                }
            }
            if (road_city != -1)
                AI_Order_Build_Road(unit, city_list[road_city].x, city_list[road_city].y, i, j);
        }
    }
}

/* Orders the unit to go to x, y and takes it out of AI group `group` (its ai_group_units slot
   `slot`): ORDER_MOVE, to attack, onto others' units away from any city, lair or node, else ORDER_GO_TO. An
   empty slot (-1) is passed over. The test lets unit 1000 through, where the other order routines stop at 999.
   Changed in CP 1.60 (W473FEAT): it accepts a unit index up to 2000 instead of 1000. */
int far AI_Order_Go_To(int unit, int x, int y, int group, int slot)
{
    int plane;
    unsigned threat;

    if (unit < 0 || unit > MAX_UNITS) return 0;
    plane = unit_list[unit].plane;
    threat = ai_square_threats[plane][y * MAP_WIDTH + x];
    if (!(threat & AI_THREAT_SITE) && (threat & AI_THREAT_STRENGTH))
        unit_list[unit].order = ORDER_MOVE;
    else
        unit_list[unit].order = ORDER_GO_TO;
    unit_list[unit].dest_x = x;
    unit_list[unit].dest_y = y;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to settle (ORDER_SETTLE) and takes it out of its AI group slot.
   Changed in CP 1.60 (W473FEAT): it accepts a unit index up to 2000 instead of 1000. */
int far AI_Order_Settle(int unit, int group, int slot)
{
    if (unit < 0 || unit >= MAX_UNITS)
        return 0;
    unit_list[unit].order = ORDER_SETTLE;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to build a road from where it stands to x, y (ORDER_BUILD_ROAD) and takes it out of its
   AI group slot.
   Changed in CP 1.60 (W473FEAT): it accepts a unit index up to 2000 instead of 1000. */
int far AI_Order_Build_Road(int unit, int x, int y, int group, int slot)
{
    if (unit < 0 || unit >= MAX_UNITS)
        return 0;
    unit_list[unit].road_from_x = unit_list[unit].x;
    unit_list[unit].road_from_y = unit_list[unit].y;
    unit_list[unit].order = ORDER_BUILD_ROAD;
    unit_list[unit].dest_x = x;
    unit_list[unit].dest_y = y;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to wait for 10 turns (ORDER_AI_WAIT, counted in dest_x) and takes it out of its
   AI group slot.
   Changed in CP 1.60 (W473FEAT): it accepts a unit index up to 2000 instead of 1000. */
int far AI_Order_Wait(int unit, int group, int slot)
{
    if (unit < 0 || unit >= MAX_UNITS)
        return 0;
    unit_list[unit].order = ORDER_AI_WAIT;
    unit_list[unit].dest_x = 10;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to meld with the node it stands on (ORDER_MELD) and takes it out of its AI group
   slot.
   Changed in CP 1.60 (W473FEAT): it accepts a unit index up to 2000 instead of 1000. */
int far AI_Order_Meld(int unit, int group, int slot)
{
    if (unit < 0 || unit >= MAX_UNITS)
        return 0;
    unit_list[unit].order = ORDER_MELD;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to purify its square (ORDER_PURIFY, its turns counted in dest_x) and takes it out of
   its AI group slot.
   Changed in CP 1.60 (W473FEAT): it accepts a unit index up to 2000 instead of 1000. */
int far AI_Order_Purify(int unit, int group, int slot)
{
    if (unit < 0 || unit >= MAX_UNITS)
        return 0;
    unit_list[unit].order = ORDER_PURIFY;
    /* BUG: a computer wizard's unit ends a square's Corruption in the turn it begins to purify it,
       where a human's takes five. dest_x is set as if it counted down from 20 turns, but
       Advance_Purify_Orders counts it up and is done at 4. */
    unit_list[unit].dest_x = 20;
    ai_group_units[group][slot] = -1;
}

/* Returns 1 if a unit not of `player` stands on `plane` within `range` squares of x, y, else 0. */
int far Other_Unit_Nearby(int x, int y, int plane, int range, int player)
{
    int left, right, top, bottom;
    int i;

    left = x - range;
    top = y - range;
    right = x + range;
    bottom = y + range;
    for (i = 0; i < unit_count; i++) {
        /* BUG: from turn 100 the computer's settlers may found a city within 3 squares of others'
           units just across the map's west or east edge. The column is compared with left and
           right unwrapped, so those units are missed. Fixed in CP 1.60 (W250AI). */
        if (unit_list[i].x >= left && unit_list[i].x <= right &&
            unit_list[i].y >= top && unit_list[i].y <= bottom &&
            unit_list[i].plane == plane && unit_list[i].owner != player)
            return 1;
    }
    return 0;
}

/* As Other_Unit_Nearby, counting only units on a square of `landmass`. */
int far Other_Unit_Nearby_On_Landmass(int x, int y, int plane, int range, int player, int landmass)
{
    int left, right, top, bottom;
    int i;

    left = x - range;
    top = y - range;
    right = x + range;
    bottom = y + range;
    for (i = 0; i < unit_count; i++) {
        /* BUG: a computer's transport may land settlers on a landmass to settle within 5 squares of
           others' units just across the map's west or east edge. As in Other_Unit_Nearby, the
           column is compared with left and right unwrapped, so those units are missed. Fixed in
           CP 1.60 (W590AI). */
        if (unit_list[i].x >= left && unit_list[i].x <= right &&
            unit_list[i].y >= top && unit_list[i].y <= bottom &&
            unit_list[i].plane == plane && unit_list[i].owner != player &&
            square_landmass[plane][unit_list[i].y][unit_list[i].x] == landmass)
            return 1;
    }
    return 0;
}

/* Finds the nearest of `player`'s towers on the unit's landmass for it to cross to the other plane
   from the home plane; returns 1 with its square in *tower_x, *tower_y, or 0 under Planar Seal,
   off the home plane, with the unit on a tower, or where the landmass beyond is contested or
   to be avoided.
   Changed in CP 1.60 (IW158): settlers are not sent to a tower where a group of the computer's own
   with settlers already stands. */
int far AI_Find_Crossing_Tower(int player, int unit, int *tower_x, int *tower_y, int plane)
{
    int x, y, unit_plane, dest_x, dest_y, best_x, best_y, best_dist, other_plane, on_tower, landmass, dist;
    int unused, landmass_beyond;
    int i;

    for (i = 0; i < num_players; i++)
        if (wizard_records[i].enchantments[GLOBAL_PLANAR_SEAL] != 0)
            return 0;
    other_plane = 1 - wizard_fortresses[player].plane;
    if (plane == other_plane)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    unit_plane = unit_list[unit].plane;
    on_tower = 0;
    for (i = 0; i < NUM_TOWERS; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            on_tower = 1;
    }
    if (on_tower == 1)
        return 0;
    landmass = square_landmass[unit_plane][y][x];
    best_dist = NO_DISTANCE;
    for (i = 0; i < NUM_TOWERS; i++) {
        if (tower_sites[i].owner != player)
            continue;
        if (square_landmass[unit_plane][tower_sites[i].y][tower_sites[i].x] == landmass) {
            dist = Wrapped_Distance(x, y, tower_sites[i].x, tower_sites[i].y, MAP_WIDTH);
            if (dist < best_dist) {
                best_dist = dist;
                best_x = tower_sites[i].x;
                best_y = tower_sites[i].y;
            }
        }
    }
    if (best_dist == NO_DISTANCE)
        return 0;
    dest_x = best_x;
    dest_y = best_y;
    landmass_beyond = square_landmass[other_plane][dest_y][dest_x];
    unused = 0;
    if (ai_landmass_plans[other_plane][player].status[landmass_beyond] == LANDMASS_CONTESTED ||
        ai_landmass_plans[other_plane][player].status[landmass_beyond] == LANDMASS_AVOID)
        return 0;
    *tower_x = dest_x;
    *tower_y = dest_y;
    return 1;
}

/*
 * Sends a unit with Create Outpost at x, y toward the player's new landmass to settle on its
 * plane (ai_new_landmass), if there is one: straight there if it flies or crosses water;
 * else to a free land square by the nearest coast, or from beside water onto a transport next
 * to it, or with none there has it wait and makes the water a pickup point. `group` and `slot`
 * are its AI group and slot. Returns 0, or nothing.
 * Changed in CP 1.60 (W369FIX): a settler counts as crossing water by any means (flight, water or
 * wind walking, non-corporeality, by ability, enchantment or item), not only its own flight or
 * swimming.
 */
int far AI_Send_Settlers_To_New_Landmass(int unit, int x, int y, int plane, int player, int group, int slot)
{
    int found_water;
    int found_transport;
    int i;
    int col;
    int ship_x;
    int ship_y;
    int unused_landmass;
    int dest_x;
    int dest_y;
    int unused_transport_room;
    int unused_square_room;
    int can_cross;
    int new_x;
    int new_y;
    register int square_x;
    int square_y;

    unused_landmass = square_landmass[plane][y][x];
    square_x = unit_list[unit].x;   /* neither value is used; the original reads x twice */
    square_y = unit_list[unit].x;
    plane = unit_list[unit].plane;
    can_cross = 0;
    if (Unit_Is_Flying(unit) != 0 || Unit_Can_Cross_Water(unit) != 0)
        can_cross = 1;
    if (ai_new_landmass[plane][player] == 0)
        return 0;
    new_x = ai_new_landmass_x[plane][player];
    new_y = ai_new_landmass_y[plane][player];
    if (can_cross == 1) {
        AI_Order_Go_To(unit, new_x, new_y, group, slot);
    } else {
        found_water = 0;
        for (square_y = y - 1; square_y < y + 2; square_y++) {
            if (square_y > 0 && square_y < MAP_HEIGHT) {
                for (col = x - 1; col < x + 2; col++) {
                    square_x = col;
                    if (square_x < 0)
                        square_x += MAP_WIDTH;
                    if (square_x >= MAP_WIDTH)
                        square_x -= MAP_WIDTH;
                    /* BUG: the computer's settlers do not board a ship from beside some shore
                       squares, taking them for land. Square_Is_Ship_Pickup_Water knows only some of
                       the shore tiles, and not TERRAIN_OCEAN_2. Fixed in CP 1.60 (W614FIX). */
                    if (Square_Is_Ship_Pickup_Water(square_x, square_y, plane) != 0) {
                        found_water = 1;
                        /* LATENT BUG: the computer's settlers waiting beside the map's west or
                           east edge would call a ship to a square off the map, not to the water
                           beside them. dest_x is set to col, the column before wrapping, which
                           would make the pickup point column -1 or 60. Nothing sets it off: the
                           settlers stand on a landmass, and those lie only in columns 2-57, so
                           col is always on the map */
                        dest_x = col;
                        dest_y = square_y;
                    }
                }
            }
        }
        if (found_water == 0) {
            AI_Nearest_Coastal_Square(x, y, plane, &dest_x, &dest_y);
            if (AI_Free_Land_Square_Near(dest_x, dest_y, plane, &dest_x, &dest_y) == 1)
                AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
        } else {
            found_transport = 0;
            for (i = 0; i < ai_num_own_groups && found_transport == 0; i++) {
                if (ai_own_groups[i].plane == plane && (ai_own_groups[i].flags & AI_GROUP_TRANSPORT)) {
                    square_x = ai_own_groups[i].x;
                    square_y = ai_own_groups[i].y;
                    /* LATENT BUG: the computer's settlers would not board a ship that lies beside
                       them across the map's west or east edge, but wait. x - square_x is not
                       wrapped, so columns 0 and 59 are 59 apart. Nothing sets it off: the settlers
                       stand on a landmass, and those lie only in columns 2-57, so no ship beside
                       them lies across the edge. */
                    if (abs(x - square_x) < 2 && abs(y - square_y) < 2) {
                        found_transport = 1;
                        ship_x = square_x;
                        ship_y = square_y;
                        unused_transport_room = ai_own_groups[i].transport_room;
                        unused_square_room = 9 - ai_own_groups[i].num_units;
                    }
                }
            }
            if (found_transport == 1) {
                AI_Order_Go_To(unit, ship_x, ship_y, group, slot);
            } else if (ai_num_pickup_points < 15) {
                AI_Order_Wait(unit, group, slot);
                ai_pickup_x[ai_num_pickup_points] = dest_x;
                ai_pickup_y[ai_num_pickup_points] = dest_y;
                ai_pickup_plane[ai_num_pickup_points] = plane;
                ai_num_pickup_points++;
            }
        }
    }
}

/* Adds x, y on `plane` to the AI's transport pickup points (ai_pickup_x), unless it is there
   already or the list holds 15. */
int far AI_Add_Pickup_Point(int x, int y, int plane)
{
    int i;

    for (i = 0; i < ai_num_pickup_points; i++) {
        if (ai_pickup_x[i] == x && ai_pickup_y[i] == y && ai_pickup_plane[i] == plane)
            return 0;
    }
    if (ai_num_pickup_points >= 15)
        return 0;
    ai_pickup_x[ai_num_pickup_points] = x;
    ai_pickup_y[ai_num_pickup_points] = y;
    ai_pickup_plane[ai_num_pickup_points] = plane;
    ai_num_pickup_points++;
}

/* Whether the player's units should pass through the tower at x, y on `plane`: returns 1 if the
   landmass it leads to on the other plane holds a neutral or hostile city (unless the player's
   plan holds it or avoids it) or more than 10 squares (unless the plan is to
   settle it), else 0. */
int far AI_Tower_Worth_Crossing(int player, int x, int y, int plane)
{
    int i;
    int found;
    int landmass;
    int other_plane;
    int owner;
    int square;

    found = 0;
    other_plane = 1 - plane;
    landmass = square_landmass[other_plane][y][x];
    if (ai_landmass_plans[other_plane][player].status[landmass] != LANDMASS_HELD &&
        ai_landmass_plans[other_plane][player].status[landmass] != LANDMASS_AVOID) {
        /* BUG: the computer may send its units through a tower for a neutral or hostile city on the
           tower's own plane. Each city's landmass is read on the city's own plane, not kept to
           other_plane, so a city on a landmass of the same number on this plane counts. Fixed in
           CP 1.60. */
        for (i = 0; i < city_count && found == 0; i++) {
            if (square_landmass[city_list[i].plane][city_list[i].y][city_list[i].x] == landmass) {
                owner = city_list[i].owner;
                if (owner == PLAYER_NEUTRAL || wizard_records[player].hostility[owner] >= HOSTILITY_HOSTILE)
                    found = 1;
            }
        }
    }
    if (ai_landmass_plans[other_plane][player].status[landmass] != LANDMASS_TO_SETTLE) {
        i = 0;
        square = landmass_square_heads[other_plane][landmass];
        while (square != -1 && found == 0) {
            i++;
            square = landmass_square_next[other_plane][square];
            if (i > 10)
                found = 1;
        }
    }
    return found;
}

/*
 * Replans the player's landmass `landmass` of `plane` at once, as AI_Update_Landmass_Plans replans them all:
 * clears the orders of its units without Construction, rates it held, contested, to settle or
 * to avoid by the cities and the cost of the units on it, and picks a free
 * target square for it anew.
 */
void far AI_Replan_Landmass(int player, int landmass, int plane)
{
    int i;
    int num_cities;
    int x;
    int y;
    int square;
    int best_dist;
    int mid_x;
    int mid_y;
    int threat;
    int square_x;   /* also a count of coastal squares */
    int square_y;
    int best_x;
    int best_y;
    unsigned own_strength;     /* first the sum of the cities' x */
    unsigned enemy_strength;   /* first the sum of the cities' y */
    int type;
    int dist;

    Map_AI_Tables();
    /* BUG: when the computer replans a landmass, its units on the other plane's landmass of the
       same number lose their orders too. The landmass is matched on each unit's own plane, not
       `plane`. Fixed in CP 1.60 (W571FIX). */
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && unit_types[unit_list[i].unit_type].construction == 0 &&
            square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == landmass)
            unit_list[i].order = ORDER_NONE;
    }
    ai_landmass_plans[plane][player].status[landmass] = 0;
    own_strength = 0;
    enemy_strength = 0;
    /* BUG: the computer may rate and retarget the landmass of this number on the other plane in
       place of the one it replans, counting the cities and units of both. `plane` is overwritten
       with each city's plane here and each unit's plane below, so the rest works on the plane of
       the last unit in unit_list without Create Outpost. Fixed in CP 1.60 (W571FIX). */
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            plane = city_list[i].plane;
            if (square_landmass[plane][city_list[i].y][city_list[i].x] == landmass) {
                own_strength += city_list[i].x;
                enemy_strength += city_list[i].y;
                ai_landmass_plans[plane][player].status[landmass] =
                    ai_landmass_plans[plane][player].status[landmass] + 1;
            }
        }
    }
    num_cities = ai_landmass_plans[plane][player].status[landmass];
    if (num_cities > 0) {
        ai_landmass_plans[plane][player].target_x[landmass] = own_strength / num_cities;
        ai_landmass_plans[plane][player].target_y[landmass] = enemy_strength / num_cities;
    }
    /* BUG: the computer misjudges whether it holds a replanned landmass: each of its cities there
       adds its column to its own strength and its row to the enemy's. own_strength and
       enemy_strength, the sums of the cities' x and y, are not cleared before the units' costs
       are added (AI_Update_Landmass_Plans clears them) */
    for (i = 0; i < unit_count; i++) {
        type = unit_list[i].unit_type;
        if (!(unit_types[type].abilities & ABILITY_CREATE_OUTPOST)) {
            plane = unit_list[i].plane;
            if (square_landmass[plane][unit_list[i].y][unit_list[i].x] == landmass) {
                if (unit_list[i].owner == player)
                    own_strength += unit_types[type].cost;
                else
                    enemy_strength += unit_types[type].cost;
            }
        }
    }
    if (ai_landmass_plans[plane][player].status[landmass] > 0) {
        /* BUG: as in AI_Update_Landmass_Plans, rivals' and neutral units that cost 6554 or more in all
           can pass for almost none, and the landmass for one the computer holds: enemy_strength * 10
           wraps round past 65535. Here enemy_strength starts at the sum of its cities' rows (above),
           so units costing that much less are enough. */
        if (own_strength > enemy_strength * 10)
            ai_landmass_plans[plane][player].status[landmass] = LANDMASS_HELD;
        else
            ai_landmass_plans[plane][player].status[landmass] = LANDMASS_CONTESTED;
    } else {
        ai_landmass_plans[plane][player].status[landmass] = LANDMASS_TO_SETTLE;
    }
    /* an allied city keeps the player from settling there */
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != player && city_list[i].owner != PLAYER_NEUTRAL &&
            square_landmass[plane][city_list[i].y][city_list[i].x] == landmass &&
            wizard_records[player].treaty[city_list[i].owner] == TREATY_ALLIANCE &&
            ai_landmass_plans[plane][player].status[landmass] == LANDMASS_TO_SETTLE)
            ai_landmass_plans[plane][player].status[landmass] = LANDMASS_AVOID;
    }
    ai_landmass_plans[PLANE_ARCANUS][player].status[0] = LANDMASS_AVOID;   /* the sea */
    ai_landmass_plans[PLANE_MYRROR][player].status[0] = LANDMASS_AVOID;
    if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_CONTESTED ||
        ai_landmass_plans[plane][player].status[landmass] == LANDMASS_HELD ||
        ai_landmass_plans[plane][player].status[landmass] == LANDMASS_AVOID) {
        /* a free square near the middle of its cities */
        x = ai_landmass_plans[plane][player].target_x[landmass];
        y = ai_landmass_plans[plane][player].target_y[landmass];
        best_dist = NO_DISTANCE;
        for (square = landmass_square_heads[plane][landmass]; square != -1;
            square = landmass_square_next[plane][square]) {
            dist = Wrapped_Distance(landmass_square_x[plane][square], landmass_square_y[plane][square], x,
                y, MAP_WIDTH) + Roll_Die(5);
            if (dist < best_dist) {
                square_x = landmass_square_x[plane][square];
                square_y = landmass_square_y[plane][square];
                threat = ai_square_threats[plane][square_y * MAP_WIDTH + square_x];
                if (threat == 0) {
                    best_dist = dist;
                    best_x = landmass_square_x[plane][square];
                    best_y = landmass_square_y[plane][square];
                }
            }
        }
        if (best_dist < NO_DISTANCE) {
            ai_landmass_plans[plane][player].target_x[landmass] = best_x;
            ai_landmass_plans[plane][player].target_y[landmass] = best_y;
        } else {
            ai_landmass_plans[plane][player].target_x[landmass] = 0;
            ai_landmass_plans[plane][player].target_y[landmass] = 0;
            ai_landmass_plans[plane][player].status[landmass] = LANDMASS_AVOID;
        }
    }
    if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_TO_SETTLE) {
        /* a free coastal square near the old target, to land on */
        x = ai_landmass_plans[plane][player].target_x[landmass];
        y = ai_landmass_plans[plane][player].target_y[landmass];
        best_dist = NO_DISTANCE;
        for (square = coastal_square_heads[plane][landmass]; square != -1;
            square = coastal_square_next[plane][square]) {
            square_x = coastal_square_x[plane][square];
            square_y = coastal_square_y[plane][square];
            if (ai_square_threats[plane][square_y * MAP_WIDTH + square_x] == 0) {
                dist = Wrapped_Distance(square_x, square_y, x, y, MAP_WIDTH) + Roll_Die(20);
                if (dist < best_dist) {
                    best_dist = dist;
                    best_x = coastal_square_x[plane][square];
                    best_y = coastal_square_y[plane][square];
                }
            }
        }
        if (best_dist < NO_DISTANCE) {
            ai_landmass_plans[plane][player].target_x[landmass] = best_x;
            ai_landmass_plans[plane][player].target_y[landmass] = best_y;
        } else {
            ai_landmass_plans[plane][player].target_x[landmass] = 0;
            ai_landmass_plans[plane][player].target_y[landmass] = 0;
            ai_landmass_plans[plane][player].status[landmass] = LANDMASS_AVOID;
        }
    }
    if (ai_landmass_plans[plane][player].status[landmass] == LANDMASS_HELD) {
        /* a held landmass: its free coastal square nearest the middle of the target landmass's coast */
        mid_x = 0;
        mid_y = 0;
        square_x = 0;
        for (square = coastal_square_heads[plane][ai_target_landmass[plane][player]];
            square != -1; square = coastal_square_next[plane][square]) {
            mid_x += coastal_square_x[plane][square];
            mid_y += coastal_square_y[plane][square];
            square_x++;
        }
        /* BUG: the game ends with a divide error when the computer replans a landmass it holds
           while it has no target landmass on the plane. ai_target_landmass is then 0, the
           sea, which has no coastal squares, so the count square_x is 0 and this divides by zero
           (AI_Update_Landmass_Plans skips such a plane). Fixed in CP 1.60 (W571FIX). */
        mid_x /= square_x;
        mid_y /= square_x;
        best_dist = NO_DISTANCE;
        for (square = coastal_square_heads[plane][landmass]; square != -1;
            square = coastal_square_next[plane][square]) {
            dist = Wrapped_Distance(coastal_square_x[plane][square], coastal_square_y[plane][square], mid_x,
                mid_y, MAP_WIDTH) + Roll_Die(5);
            if (dist < best_dist) {
                square_x = coastal_square_x[plane][square];
                square_y = coastal_square_y[plane][square];
                if (ai_square_threats[plane][square_y * MAP_WIDTH + square_x] == 0) {
                    best_dist = dist;
                    best_x = square_x;
                    best_y = square_y;
                }
            }
        }
        if (best_dist < NO_DISTANCE) {
            ai_landmass_plans[plane][player].target_x[landmass] = best_x;
            ai_landmass_plans[plane][player].target_y[landmass] = best_y;
        }
    }
}
