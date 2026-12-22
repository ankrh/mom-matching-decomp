#include "MOM.H"
signed char *ai_landmass_status;   /* this player's ai_landmass_plans status on the current plane, by landmass */
signed char *ai_landmass_target_y;
signed char *ai_landmass_target_x;
int ai_water_crosser_min_strength;
int ai_strongest_min_strength;
int ai_num_water_crossers;
int ai_num_strongest;
int ai_water_crosser_strengths[9];          /* Unit_Rating / 10 */
int ai_strongest_strengths[9];          /* Unit_Rating / 10 */
int ai_water_crosser_groups[9];          /* ai_group_units group index */
int ai_strongest_groups[9];          /* ai_group_units group index */
int ai_water_crosser_slots[9];          /* slot within the group */
int ai_strongest_slots[9];          /* slot within the group */
int ai_water_crosser_units[9];          /* unit_list index */
int ai_strongest_units[9];          /* unit_list index */
int ai_units_at_target;
int ai_units_to_target;
int ai_target_group_size;             /* game_turn / 30 + 2, at most 9 */
int g_D490;
char g_D492[2];
char g_7114[2] = {0, 0};
int ai_at_war_with_human = 0;         /* 1: treaty or hostility toward player 0 is war and no peace_turns left */
void far FUN_E51D0(int p)
{
    int plane;
    register int i;

    ai_at_war_with_human = 0;
    if ((wizard_records[p].hostility[0] >= 3 || wizard_records[p].treaty[0] >= 3) && wizard_records[p].peace_turns[0] == 0)
        ai_at_war_with_human = 1;
    Map_AI_Tables();
    ai_num_pickup_points = 0;
    ai_target_group_size = game_turn / 30 + 2;
    if (ai_target_group_size > 9)
        ai_target_group_size = 9;
    AI_Disband_Unaffordable_Units(p);
    AI_Move_Groups_Off_Home_Plane(p);
    AI_Send_Transports_To_Sea();
    AI_Halt_Near_Weak_Cities(plane, p);
    for (plane = 0; plane < 2; plane++) {
        ai_landmass_target_x = ai_landmass_plans[plane].target_x + p * 180;
        ai_landmass_target_y = ai_landmass_plans[plane].target_y + p * 180;
        ai_landmass_status = ai_landmass_plans[plane].status + p * 180;
        for (i = 1; i < 60; i++) {
            AI_List_Landmass_Groups(p, i, plane);
            AI_Send_Noncombat_Units_Out(plane);
            AI_List_Strongest_Units();
            AI_Send_Melders(p);
            FUN_E9831(p, i);
            AI_Send_Purifiers(i, plane);
            AI_Send_Engineers(i);
            AI_List_Landmass_Targets(p, i, plane);
            FUN_E6B00(i, plane, p);
            if (ai_landmass_status[i] >= 5 || ai_landmass_status[i] == 1 || ai_landmass_status[i] == 4 || ai_landmass_status[i] == 3)
                AI_Send_Water_Crossers(p, plane);
            if (ai_landmass_status[i] >= 5 || ai_landmass_status[i] == 1)
                AI_Gather_Groups_At_Target(i, plane, p);
            FUN_E53DD(i, plane, p);
            if (ai_landmass_status[i] == 1 || ai_landmass_status[i] == 2 || ai_landmass_status[i] >= 5)
                AI_Send_Garrisons(p, plane, i);
        }
        AI_Move_Units_At_Sea(p, plane);
        AI_Move_Transports_At_Sea(p, plane);
    }
    Map_EMM_Data();
}

/*
 * Refreshes the region status on a chance when its target is full, then sends selected units to
 * the region target if the target needs them and the region status permits it.
 */
int far FUN_E53DD(int region, int plane, int player)
{
    int count, x, unit, stack;
    register int i, r = region;

    if (ai_units_at_target == 9 && Roll_Die(20) == 1)
        FUN_EAD51(player, r, plane);
    if (ai_units_at_target + ai_units_to_target >= ai_target_group_size)
        return 0;
    if ((ai_landmass_plans[plane].target_y + player * 180)[r + 60] < 5 &&
        (ai_landmass_plans[plane].target_y + player * 180)[r + 60] != 3 &&
        ai_units_at_target + ai_units_to_target + ai_num_strongest < ai_target_group_size)
        return 0;
    count = 9 - ai_units_to_target;
    for (i = 0; i < count && i < ai_num_strongest; i++) {
        stack = ai_strongest_groups[i];
        x = ai_strongest_slots[i];
        unit = ai_strongest_units[i];
        AI_Order_Go_To(unit, ai_landmass_target_x[r], ai_landmass_target_y[r], stack, x);
    }
}

/*
 * Garrisons the player's cities on `landmass` of `plane`, or else its unguarded nodes, with the
 * units of the AI's groups in the open (types 0 and 1) not at the landmass's target, each to the
 * nearest site still wanting units; units with Construction, Create Outpost or Meld With Node
 * stay.
 */
void far AI_Send_Garrisons(int player, int plane, int landmass)
{
    int slot, group_size, type, i, city_x, city_y, node_x, node_y;
    char num_cities, num_nodes;
    int best_dist, dist, dest_x, dest_y, group_x, group_y, dest_room, to_node, unit, found, held,
        fortress_city, strong_race;
    char cities[100], city_room[100], nodes[30], node_room[30];   /* room: units still wanted */
    register int group, best;

    /* a held or staging landmass (status 1, 5 and up) keeps fewer in its cities, more on its nodes */
    if (ai_landmass_plans[plane].status[player * 180 + landmass] >= 5 || ai_landmass_plans[plane].status[player * 180 + landmass] == 1)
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
            if (city_list[i].race == 4 || city_list[i].race == 13 || city_list[i].race == 3)
                strong_race = 1;
            if (square_landmass[plane][city_y][city_x] == landmass) {
                found = 0;
                if (i == fortress_city)
                    city_room[num_cities] = 9;
                else if (held == 0 && strong_race == 0)
                    city_room[num_cities] = city_list[i].population / 3 + 2;
                else
                    city_room[num_cities] = city_list[i].population / 4 + 2;
                if (city_room[num_cities] > 9)
                    city_room[num_cities] = 9;
                for (group = 0; group < ai_num_groups && found == 0; group++) {
                    if (ai_group_x[group] == city_x && ai_group_y[group] == city_y) {
                        city_room[num_cities] -= ai_group_sizes[group];
                        cities[num_cities] = i;
                        if (city_room[num_cities] > 0)
                            num_cities = num_cities + 1;
                        found = 1;
                    }
                }
                if (found == 0) {
                    cities[num_cities] = i;
                    num_cities = num_cities + 1;
                }
            }
        }
    }
    num_nodes = 0;
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].plane == plane) {
            node_x = magic_nodes[i].x;
            node_y = magic_nodes[i].y;
            if (ai_square_threats[plane][node_y * 60 + node_x] == 0x8000) {   /* the site alone, unguarded */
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
                                num_nodes = num_nodes + 1;
                            found = 1;
                        }
                    }
                    if (found == 0) {
                        node_room[num_nodes] = 8;
                        nodes[num_nodes] = i;
                        num_nodes = num_nodes + 1;
                    }
                }
            }
        }
    }
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] == 0 || ai_group_types[group] == 1) {
            if (ai_group_x[group] == ai_landmass_target_x[landmass] && ai_group_y[group] == ai_landmass_target_y[landmass])
                continue;
            group_size = ai_group_sizes[group];
            group_x = ai_group_x[group];
            group_y = ai_group_y[group];
            group_size = ai_group_sizes[group];   /* read again: the game's code does */
            /* a site's distance counts less by the units it still wants */
            best_dist = 1000;
            for (i = 0; i < num_cities; i++) {
                if (city_room[i] > 0) {
                    dist = Wrapped_Distance(group_x, group_y, city_list[cities[i]].x, city_list[cities[i]].y, 60) - city_room[i];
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
            if (best_dist == 1000) {
                for (i = 0; i < num_nodes; i++) {
                    if (node_room[i] > 0) {
                        dist = Wrapped_Distance(group_x, group_y, magic_nodes[nodes[i]].x, magic_nodes[nodes[i]].y, 60) - node_room[i];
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
            if (best_dist < 1000) {
                for (slot = 0; slot < group_size && slot < dest_room; slot++) {
                    unit = ai_group_units[group][slot];
                    if (unit != -1) {
                        type = unit_list[unit].unit_type;
                        if (unit_types[type].construction == 0 && (unit_types[type].abilities & 0x420) == 0) {
                            AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
                            if (to_node == 0)
                                city_room[best] = city_room[best] - 1;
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
 */
int far AI_Move_Units_At_Sea(int player, int plane)
{
    int unit, dest_x, dest_y, dist, best_dist, fortress_x, fortress_y, under_orders, can_cross, group, slot,
        group_size, group_x, group_y;
    register int i;

    if ((&ai_target_landmass_arcanus)[plane][player] == 0)
        return 0;
    dest_x = ai_landmass_plans[plane].target_x[player * 180 + (&ai_target_landmass_arcanus)[plane][player]];
    dest_y = ai_landmass_plans[plane].target_y[player * 180 + (&ai_target_landmass_arcanus)[plane][player]];
    fortress_x = wizard_fortresses[player].x;
    fortress_y = wizard_fortresses[player].y;
    if (dest_x == 0 && dest_y == 0) {
        /* no target square: that of the contested or free landmass nearest the fortress */
        best_dist = 1000;
        for (i = 0; i < 60; i++) {
            if (ai_landmass_plans[plane].status[player * 180 + i] == 2 || ai_landmass_plans[plane].status[player * 180 + i] == 3) {
                dist = Wrapped_Distance(fortress_x, fortress_y, ai_landmass_plans[plane].target_x[player * 180 + i],
                    ai_landmass_plans[plane].target_y[player * 180 + i], 60);
                if (dist < best_dist) {
                    best_dist = dist;
                    dest_x = ai_landmass_plans[plane].target_x[player * 180 + i];
                    dest_y = ai_landmass_plans[plane].target_y[player * 180 + i];
                }
            }
        }
    }
    if (dest_x != 0 || dest_y != 0) {
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].owner == player && unit_list[i].plane == plane &&
                square_landmass[plane][unit_list[i].y][unit_list[i].x] == 0 && unit_list[i].order == 0 &&
                (unit_types[unit_list[i].unit_type].abilities & 0x400) == 0 && unit_types[unit_list[i].unit_type].transport_capacity == 0) {
                if (Unit_Is_Flying(i) || Unit_Can_Cross_Water(i) || Unit_Is_Non_Corporeal(i)) {
                    unit_list[i].order = 3;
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
                    Remove_Unit(i, 0);
            }
        }
    }
}

/*
 * Steers the player's transports at sea on `plane`: a loaded one not under way lands its units
 * on a free square beside it (of the new landmass to settle, if it carries Settlers, else of the
 * target landmass or one with no own or allied city) or sails toward the new or target landmass;
 * an empty one sails to the nearest pickup point with room.
 */
void far AI_Move_Transports_At_Sea(int player, int plane)
{
    int group, best_x, best_y, best_dist, dist, dx, dy, square, group_size, mover, has_transport,
        only_transports, has_settlers, type, found, x, y, dest_x, dest_y, slot, unit, best_point,
        room, landmass, under_way, allied_city, own_city;
    int point_room[15];   /* by pickup point: units it may still take, of 9 */
    register int i;

    under_way = 0;
    for (i = 0; i < 15; i++)
        point_room[i] = 9;
    for (mover = 0; mover < unit_count; mover++) {
        if (unit_list[mover].order == 3 && unit_list[mover].owner == player && unit_list[mover].plane == plane) {
            for (i = 0; i < ai_num_pickup_points; i++) {
                /* the transport capacity is read for unit i, not the one going there */
                if (unit_list[mover].dest_x == ai_pickup_x[i] && unit_list[mover].dest_y == ai_pickup_y[i] && ai_pickup_plane[i] == plane)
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
                    if (unit_types[type].abilities & 0x20)
                        has_settlers = 1;
                }
                if (unit_list[unit].order == 3)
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
                /* the threat's row is read as dy + y * 60, not (dy + y) * 60 */
                for (dy = -1; dy < 2; dy++) {
                    for (dx = -1; dx < 2; dx++) {
                        if (square_landmass[plane][dy + y][dx + x] != 0 &&
                            ai_square_threats[plane][dy + y * 60 + dx + x] == 0) {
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
                                if (square_landmass[plane][dy + y][dx + x] == (&ai_new_landmass_arcanus)[plane][player] &&
                                    (&ai_new_landmass_arcanus)[plane][player] != 0) {
                                    landmass = square_landmass[plane][dy + y][dx + x];
                                    dest_x = dx + x;
                                    dest_y = dy + y;
                                }
                            }
                        }
                        if ((Other_Unit_Nearby_On_Landmass(x, y, plane, 5, player, landmass) == 0 &&
                             ai_landmass_plans[plane].status[player * 180 + landmass] == 3) ||
                            (&ai_new_landmass_arcanus)[plane][player] == landmass)
                            found = 1;
                        else
                            found = 0;
                    } else {
                        found = 0;
                        for (dy = -1; dy < 2; dy++) {
                            for (dx = -1; dx < 2; dx++) {
                                if (square_landmass[plane][dy + y][dx + x] == (&ai_target_landmass_arcanus)[plane][player]) {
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
                                    else if (wizard_records[player].treaty[city_list[i].owner] == 2)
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
                } else if (has_settlers == 1 && (&ai_new_landmass_arcanus)[plane][player] != 0) {
                    /* to the water beside the new landmass's square */
                    dest_x = 0;
                    dest_y = 0;
                    for (dy = -1; dy < 2; dy++) {
                        for (dx = -1; dx < 2; dx++) {
                            if (square_landmass[plane][dy + (&ai_new_landmass_y_arcanus)[plane][player]][dx + (&ai_new_landmass_x_arcanus)[plane][player]] == 0) {
                                dest_x = dx + (&ai_new_landmass_x_arcanus)[plane][player];
                                dest_y = dy + (&ai_new_landmass_y_arcanus)[plane][player];
                                found = 1;
                            }
                        }
                    }
                    for (slot = 0; slot < group_size; slot++) {
                        unit = ai_group_units[group][slot];
                        AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
                    }
                } else if ((&ai_target_landmass_arcanus)[plane][player] != 0) {
                    /* to the water beside the target landmass's nearest free coastal square */
                    dest_x = x;
                    dest_y = y;
                    square = coastal_square_heads[plane][(&ai_target_landmass_arcanus)[plane][player]];
                    best_dist = 1000;
                    while (square != -1) {
                        dist = Wrapped_Distance(coastal_square_x[plane][square], coastal_square_y[plane][square], dest_x, dest_y, 60);
                        if (dist < best_dist) {
                            dx = coastal_square_x[plane][square];
                            dy = coastal_square_y[plane][square];
                            if (ai_square_threats[plane][dy * 60 + dx] == 0) {
                                best_dist = dist;
                                best_x = dx;
                                best_y = dy;
                            }
                        }
                        square = coastal_square_next[plane][square];
                    }
                    if (best_dist < 1000) {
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
                    dist = Wrapped_Distance(x, y, ai_pickup_x[i], ai_pickup_y[i], 60);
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
 * For each ai_group_types type 1 stack with no empty slot that FUN_E7D99 gives a target, sends its
 * units there by AI_Order_Go_To; if none did and some stack has 8 or more units, finds the free
 * (ai_square_threats 0) region-a tile on plane b nearest the centre of player c's
 * (&ai_target_landmass_arcanus)[b][c] region and sets it as c's ai_landmass_plans region-a target
 * with status 5.
 */
void far FUN_E6B00(int a, int plane, int c)
{
    register int b = plane;
    int x;
    int y;
    int outA;
    int outB;
    int j;
    int blocked;
    int count;
    int v;
    int empty;
    int sx;
    int sy;
    int k;
    int bestX;
    int tx;
    int ty;
    int ok;
    int bestY;
    int best;
    int n;
    int big;
    register int i;

    big = 0;
    ok = 1;
    for (i = 0; i < ai_num_groups; i++) {
        if (ai_group_types[i] == 1) {
            count = ai_group_sizes[i];
            x = ai_group_x[i];
            y = ai_group_y[i];
            if (count >= 8) big = 1;
            blocked = 0;
            empty = 0;
            for (j = 0; j < count; j++) {
                v = ai_group_units[i][j];
                if (v != -1) {
                    if (Unit_Is_Flying(v) == 0 && Unit_Can_Cross_Water(v) == 0) blocked = 1;
                } else {
                    empty = 1;
                }
            }
            if (empty == 0 && FUN_E7D99(x, y, &outA, &outB, i, j) == 1) {
                ok = 0;
                for (j = 0; j < count; j++) {
                    v = ai_group_units[i][j];
                    AI_Order_Go_To(v, outA, outB, i, j);
                }
            }
            g_D490 = 0;
        }
    }
    if (big == 1 && ok == 1 && (&ai_target_landmass_arcanus)[b][c] != 0 && (&ai_target_landmass_arcanus)[b][c] != a) {
        sx = 0;
        sy = 0;
        n = 0;
        for (k = coastal_square_heads[b][(&ai_target_landmass_arcanus)[b][c]]; k != -1; k = coastal_square_next[b][k]) {
            sx += coastal_square_x[b][k];
            sy += coastal_square_y[b][k];
            n++;
        }
        sx /= n;
        sy /= n;
        best = 1000;
        for (k = coastal_square_heads[b][a]; k != -1; k = coastal_square_next[b][k]) {
            tx = coastal_square_x[b][k];
            ty = coastal_square_y[b][k];
            if (ai_square_threats[b][ty * 60 + tx] == 0) {
                n = Wrapped_Distance(sx, sy, tx, ty, 60);
                if (n < best) {
                    best = n;
                    bestX = tx;
                    bestY = ty;
                }
            }
        }
        if (best != 1000) {
            ai_landmass_plans[b].status[c * 180 + a] = 5;
            ai_landmass_plans[b].target_x[c * 180 + a] = bestX;
            ai_landmass_plans[b].target_y[c * 180 + a] = bestY;
        }
    }
}

/*
 * Gathers the AI's groups in the open (type 1) on `landmass` at its target square, as many units
 * as the group standing there has room for of 9 (none if no group stands there), and boards the
 * rest onto transports lying beside them.
 */
void far AI_Gather_Groups_At_Target(int landmass, int plane, int player)
{
    int x, y, target_x, target_y;
    register int group, room;
    target_x = ai_landmass_plans[plane].target_x[player * 180 + landmass];
    target_y = ai_landmass_plans[plane].target_y[player * 180 + landmass];
    room = 0;
    for (group = 0; group < ai_num_groups; group++) {
        x = ai_group_x[group];
        y = ai_group_y[group];
        if (x == target_x && y == target_y)
            room = 9 - ai_group_sizes[group];
    }
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] == 1 && ai_group_units[group][0] != -1) {
            AI_Group_Gather_And_Embark(group, landmass, plane, target_x, target_y, room, player);
            room -= ai_group_sizes[group];
        }
    }
}

/*
 * Sends the units of the AI's groups in the open (types 0 and 1) off the player's target
 * landmass on `plane` that fly or cross water, but those with Meld With Node, to its target.
 */
void far AI_Send_Water_Crossers(int player, int plane)
{
    int slot, unit, group_size, x, y;
    int group;
    if ((&ai_target_landmass_arcanus)[plane][player] == 0)
        return;
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] == 1 || ai_group_types[group] == 0) {
            group_size = ai_group_sizes[group];
            x = ai_group_x[group];
            y = ai_group_y[group];
            if (square_landmass[plane][y][x] != (&ai_target_landmass_arcanus)[plane][player]) {
                for (slot = 0; slot < group_size; slot++) {
                    unit = ai_group_units[group][slot];
                    if ((Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1) &&
                        !(unit_types[unit_list[unit].unit_type].abilities & 0x400))
                        AI_Order_Go_To(unit, ai_landmass_plans[plane].target_x[player * 180 + (&ai_target_landmass_arcanus)[plane][player]],
                            ai_landmass_plans[plane].target_y[player * 180 + (&ai_target_landmass_arcanus)[plane][player]], group, slot);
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
 */
void far AI_Group_Gather_And_Embark(int group, int landmass, int plane, int target_x, int target_y, int room, int player)
{
    int found;
    int any;
    int other;
    int y;
    int col;
    int ship_x;
    int ship_y;
    int unused;
    int found_x;
    int found_y;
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

    unused = landmass;
    group_x = ai_group_x[group];
    group_y = ai_group_y[group];
    pickup_x = group_x;
    pickup_y = group_y;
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
    /* looks for water to be picked up from beside the group; what it finds goes unused */
    for (y = group_y - 1; y < group_y + 2; y++) {
        if (y > 0 && y < 40) {
            for (col = group_x - 1; col < group_x + 2; col++) {
                x = col;
                if (x < 0) x += 60;
                if (x >= 60) x -= 60;
                if (FUN_ED75E(x, y, plane)) {
                    found = 1;
                    found_x = col;
                    found_y = y;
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
                    unit_list[other].order = 3;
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
   strength guarding it and a value: fortresses of wizards at war, neutral and warring cities,
   others' units in the open, nodes and standing lairs, and, when the player's fortress is on the
   plane, towers worth passing through (AI_Tower_Worth_Crossing). With none, the landmass's plan status becomes
   6 (no targets). */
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
    register int i;

    ai_num_targets = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_fortresses[i].plane == plane) {
            if (wizard_records[player].treaty[i] == 3)
                war_factor = 10;
            else
                war_factor = 1;
            /* the strength is read at x, y before they are set: the previous fortress's square */
            if (i == 0)
                strength = (ai_square_threats[plane][y * 60 + x] & 0x3fff) * 5 / 4;
            else
                strength = ai_square_threats[plane][y * 60 + x] & 0x3fff;
            x = wizard_fortresses[i].x;
            y = wizard_fortresses[i].y;
            if (square_landmass[plane][y][x] == landmass && wizard_records[player].hostility[i] >= 3)
                AI_Add_Target(x, y, strength, war_factor * 500);
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane) {
            owner = city_list[i].owner;
            city_x = city_list[i].x;
            city_y = city_list[i].y;
            if (owner != 5 && wizard_records[player].treaty[owner] == 3)
                war_factor = 10;
            else
                war_factor = 1;
            /* tests the city index, not its owner, for the human player 0 */
            if (i == 0)
                strength = (ai_square_threats[plane][city_y * 60 + city_x] & 0x3fff) * 5 / 4;
            else
                strength = ai_square_threats[plane][city_y * 60 + city_x] & 0x3fff;
            if (owner == 5) {
                if (square_landmass[plane][city_y][city_x] == landmass)
                    AI_Add_Target(city_x, city_y, strength, ((city_list[i].population + city_list[i].num_buildings) * 10 + 100) * war_factor);
            } else if (owner != player && wizard_records[player].hostility[owner] >= 3) {
                city_x = city_list[i].x;
                city_y = city_list[i].y;
                if (square_landmass[plane][city_y][city_x] == landmass) {
                    if (wizard_records[player].hostility[owner] >= 3)
                        AI_Add_Target(city_x, city_y, strength, ((city_list[i].population + city_list[i].num_buildings) * 10 + 100) * war_factor);
                    else if (wizard_records[player].hostility[owner] >= 2) {
                        if (owner != 0)
                            AI_Add_Target(city_x, city_y, strength, ((city_list[i].population + city_list[i].num_buildings) * 5 + 50) * war_factor);
                        else
                            AI_Add_Target(city_x, city_y, strength, ((city_list[i].population + city_list[i].num_buildings) * 10 + 100) * war_factor);
                    }
                }
            }
        }
    }
    for (square = landmass_square_heads[plane][landmass]; square != -1; square = landmass_square_next[plane][square]) {
        square_x = landmass_square_x[plane][square];
        square_y = landmass_square_y[plane][square];
        threat = ai_square_threats[plane][square_y * 60 + square_x];
        if (threat != 0 && !(threat & 0x4000) && !(threat & 0x8000) && (threat & 0x3fff)) {
            if (wizard_fortresses[player].plane == plane &&
                square_landmass[plane][wizard_fortresses[player].y][wizard_fortresses[player].x] == landmass)
                AI_Add_Target(square_x, square_y, threat & 0x3fff, threat & 0x3fff);
            else
                AI_Add_Target(square_x, square_y, threat & 0x3fff, (threat & 0x3fff) / 3);
        }
    }
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].plane == plane) {
            owner = magic_nodes[i].owner;
            if (owner != player && (wizard_records[player].hostility[owner] >= 2 || owner == -1)) {
                node_x = magic_nodes[i].x;
                node_y = magic_nodes[i].y;
                if (square_landmass[plane][node_y][node_x] == landmass) {
                    if (owner != -1)
                        AI_Add_Target(node_x, node_y, ai_square_threats[plane][node_y * 60 + node_x] & 0x3fff,
                                  magic_nodes[i].power * 10 + 50);
                    else if (ai_square_threats[plane][node_y * 60 + node_x] & 0x3fff)
                        AI_Add_Target(node_x, node_y, ai_square_threats[plane][node_y * 60 + node_x] & 0x3fff,
                                  magic_nodes[i].power * 5 + 25);
                }
            }
        }
    }
    for (i = 0; i < 0x66; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1) {
            lair_x = lair_sites[i].x;
            lair_y = lair_sites[i].y;
            if (square_landmass[plane][lair_y][lair_x] == landmass)
                AI_Add_Target(lair_x, lair_y, ai_square_threats[plane][lair_y * 60 + lair_x] & 0x3fff, 50);
        }
    }
    if (wizard_fortresses[player].plane == plane) {
        for (i = 0; i < 6; i++) {
            owner = tower_sites[i].owner;
            tower_x = tower_sites[i].x;
            tower_y = tower_sites[i].y;
            if (square_landmass[plane][tower_y][tower_x] == landmass && AI_Tower_Worth_Crossing(player, tower_x, tower_y, plane)) {
                if (owner != player) {
                    if (wizard_records[player].hostility[owner] >= 2 || owner == -1) {
                        if (owner > -1 && wizard_records[player].hostility[owner] >= 3)
                            AI_Add_Target(tower_x, tower_y, ai_square_threats[plane][tower_y * 60 + tower_x] & 0x3fff, 10);
                        else if (owner == -1)
                            AI_Add_Target(tower_x, tower_y, ai_square_threats[plane][tower_y * 60 + tower_x] & 0x3fff, 150);
                    }
                } else if (square_landmass[plane][tower_y][tower_x] == landmass) {
                    AI_Add_Target(tower_x, tower_y, 0, 1);
                }
            }
        }
    }
    if (ai_num_targets == 0)
        ai_landmass_plans[plane].status[player * 180 + landmass] = 6;
}

/* Adds x, y to the AI's target list (ai_target_x), with the strength guarding it and its value,
   while the list holds fewer than 25. */
void far AI_Add_Target(int x, int y, int strength, int value)
{
    if (ai_num_targets < 25) {
        ai_target_x[ai_num_targets] = x;
        ai_target_y[ai_num_targets] = y;
        ai_target_strength[ai_num_targets] = strength;
        ai_target_value[ai_num_targets] = value;
        ai_num_targets++;
    }
}

/*
 * Sums Unit_Rating(v) / 10 over the ai_group_sizes[idx] entries v of ai_group_units[idx]; among the
 * ai_num_targets targets with ai_target_value > 0 and ai_target_strength * 3 / 4 below that sum,
 * picks the one with the highest ai_target_value / (4 * Wrapped_Distance distance from (a, b)),
 * checking reachability by Find_Group_Path unless the last unit's f_10 is 0; stores its
 * ai_target_x/ai_target_y in *outA/*outB, clears its ai_target_value and returns 1, or returns 0
 * if none.
 */
int far FUN_E7D99(int a, int b, int *outA, int *outB, int idx, int n)
{
    int count;
    int v;
    int sum;
    int best;
    int bestIdx;
    int ratio;
    int dist;
    int tmp;
    int f2;
    int f3;
    int f10;
    int i;

    count = ai_group_sizes[idx];
    sum = 0;
    for (n = 0; n < count; n++) {
        v = ai_group_units[idx][n];
        if (v != -1) {
            f2 = unit_list[v].plane;
            f3 = unit_list[v].owner;
            f10 = (unsigned char)unit_list[v].f_10;
            tmp = Unit_Rating(v) / 10;
            sum += tmp;
        }
    }
    best = 0;
    bestIdx = -1;
    for (i = 0; i < ai_num_targets; i++) {
        if (ai_target_value[i] > 0 && ai_target_strength[i] * 3 / 4 < sum) {
            dist = Wrapped_Distance(ai_target_x[i], ai_target_y[i], a, b, 60);
            if (dist < 1) dist = 1;
            ratio = ai_target_value[i] / (dist * 4);
            if (ratio < 1) ratio = 1;
            if (ratio > best) {
                if (f10 == 0 || Find_Group_Path(0, 0, 0, 0, 0, 0, a, b, ai_target_x[i], ai_target_y[i], f2,
                        path_x, path_y, path_move_costs, 1, 4, count, count, f3) > 0) {
                    best = ratio;
                    bestIdx = i;
                }
                Map_AI_Tables();
            }
        }
    }
    if (bestIdx == -1) return 0;
    *outA = ai_target_x[bestIdx];
    *outB = ai_target_y[bestIdx];
    ai_target_value[bestIdx] = 0;
    return 1;
}

/*
 * Gathers the player's units on `landmass` of `plane` into AI groups by square (types: 1 in the
 * open, 3 on a city or other site, 4 the fortress; 0 a lone unit), units under orders leaving an
 * empty slot, and counts those at or bound for the landmass's target; an attacking group (order
 * 16) goes on to the nearest enemy units, or with none left is released.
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
    register int i, j;

    ai_num_groups = 0;
    ai_units_to_target = 0;
    ai_units_at_target = 0;
    for (i = 0; i < 80; i++) {
        ai_group_x[i] = -1;
        ai_group_y[i] = -1;
        ai_group_plane[i] = -1;
        ai_group_sizes[i] = 0;
    }
    for (i = 0; i < unit_count; i++) {
        if (ai_num_groups < 80 && unit_list[i].owner == player) {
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
                        if (unit_list[i].order == 3 || unit_list[i].order == 8 || unit_list[i].order == 2) {
                            ai_group_units[ai_num_groups][0] = -1;
                            if (unit_list[i].dest_x == ai_landmass_target_x[landmass] && unit_list[i].dest_y == ai_landmass_target_y[landmass])
                                ai_units_to_target++;
                        } else {
                            ai_group_units[ai_num_groups][0] = i;
                        }
                        if (ai_square_threats[unit_plane][y * 60 + x] != 0) {
                            if (wizard_fortresses[player].x == x && wizard_fortresses[player].y == y && wizard_fortresses[player].plane == unit_plane)
                                ai_group_types[ai_num_groups] = 4;
                            else
                                ai_group_types[ai_num_groups] = 3;
                        } else {
                            ai_group_types[ai_num_groups] = 1;
                        }
                        ai_num_groups++;
                    } else {
                        if (unit_list[i].order == 3 || unit_list[i].order == 8 || unit_list[i].order == 2) {
                            ai_group_units[found][ai_group_sizes[found]] = -1;
                            if (unit_list[i].dest_x == ai_landmass_target_x[landmass] && unit_list[i].dest_y == ai_landmass_target_y[landmass])
                                ai_units_to_target++;
                        } else {
                            ai_group_units[found][ai_group_sizes[found]] = i;
                        }
                        ai_group_sizes[found] = ai_group_sizes[found] + 1;
                    }
                }
            }
        }
    }
    for (i = 0; i < ai_num_groups; i++) {
        if (ai_group_types[i] == 1) {
            unit = ai_group_units[i][0];
            if (unit != -1 && unit_list[unit].order == 0x10) {
                if (AI_Nearest_Enemy_Group_Square(i, landmass, &enemy_x, &enemy_y, plane) == 1) {
                    for (j = 0; j < ai_group_sizes[i]; j++)
                        AI_Order_Go_To(ai_group_units[i][j], enemy_x, enemy_y, i, j);
                } else {
                    for (j = 0; j < ai_group_sizes[i]; j++)
                        unit_list[ai_group_units[i][j]].order = 0;
                    ai_group_types[i] = 0;
                }
            } else {
                if (ai_group_sizes[i] + 1 < 3)   /* a lone unit */
                    ai_group_types[i] = 0;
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
    register int plane = plane_arg, square;

    best_dist = 1000;
    group_x = ai_group_x[group];
    group_y = ai_group_y[group];
    for (square = landmass_square_heads[plane][landmass]; square != -1; square = landmass_square_next[plane][square]) {
        x = landmass_square_x[plane][square];
        y = landmass_square_y[plane][square];
        threat = ai_square_threats[plane][y * 60 + x];
        if ((threat & 0x3fff) && !(threat & 0x4000) && !(threat & 0x8000)) {
            dist = Wrapped_Distance(group_x, group_y, x, y, 60);
            if (dist < best_dist) {
                best_dist = dist;
                best_x = x;
                best_y = y;
            }
        }
    }
    if (best_dist < 1000) {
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
        if (ai_own_groups[i].group_order != 3)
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
                    unit_list[n].order = 0;
            }
            ai_own_groups[i].group_order = 0;
        }
    }
}

/* Disbands the computer player's units its income cannot keep: while its food or gold per turn
   (Wizard_Net_Income) falls short, its lowest-rated normal unit or hero on land, rated double on a
   landmass without ai_landmass_surplus; then, while its mana falls short, likewise its fantastic units. */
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
    int unused;  /* set to 0 and never read, but its slot is in the bytes */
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
            if (unit_list[i].unit_type >= 0x9A) continue;   /* 0x9A Magic Spirit, the first fantastic unit */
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
            upkeep = unit_types[unit_list[best_unit].unit_type].upkeep * ai_difficulty_percent[game_difficulty][7] / 100;
            if (upkeep == 0) upkeep = 1;
            gold_short -= upkeep;
            Remove_Unit(best_unit, 0);
            unit_list[best_unit].plane = 0;
        }
    }
    for (pass = 0; mana_short > 0 && pass < 200; pass++) {
        best_rating = 10000;
        best_unit = -1;
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].unit_type < 0x9A) continue;
            if (unit_list[i].owner != player) continue;
            plane = unit_list[i].plane;
            landmass = square_landmass[plane][unit_list[i].y][unit_list[i].x];
            if (landmass > 0) {
                /* the unit type, not the unit, as in the original */
                rating = Unit_Rating(unit_list[i].unit_type) / 10;
                if (ai_landmass_surplus[plane][landmass] == 0) rating = rating * 2;
                if (rating < best_rating) {
                    best_rating = rating;
                    best_unit = i;
                }
            }
        }
        if (best_unit != -1) {
            upkeep = unit_types[unit_list[best_unit].unit_type].upkeep * ai_difficulty_percent[game_difficulty][7] / 100;
            if (upkeep <= 0) upkeep = 1;
            mana_short -= upkeep;
            Remove_Unit(best_unit, 0);
            unit_list[best_unit].plane = 0;
        }
    }
}

/* Moves each of the computer player's groups (ai_own_groups) on its fortress's plane that stands
   on a tower or in its own city under Astral Gate, and may change planes there, to the other
   plane, with every unit on that square. Returns 0 at once under Planar Seal, else nothing. */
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
        if (wizard_records[i].enchantments[20] != 0)   /* Planar Seal */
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
        for (tower = 0; tower < 6; tower++) {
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
            if (city_list[city].city_spells[0x57 - 0x43] == 0)   /* Astral Gate */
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
        if ((ai_own_groups[group].flags & 1u) == 0) continue;   /* has a transport */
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
                if ((dy != 0 || dx != 0) && dx + x < 60 && dy + y < 40 && dx + x >= 0 && dy + y >= 0 && Wrapped_Square_Is_Ocean_Or_Shore(dx + x, dy + y, plane) == 1) {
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
 * Sends the noncombat units of the AI's groups on a city or other site (types 3 and 4) out to an
 * empty land square beside it: those with Create Outpost or Construction, and those with Meld With
 * Node unless they stand on a node of `plane`.
 */
void far AI_Send_Noncombat_Units_Out(int plane)
{
    int dest_x, dest_y, group_size, type, unit, x, y, node, on_node;
    register int group, slot;
    for (group = 0; group < ai_num_groups; group++) {
        if (ai_group_types[group] < 3)
            continue;
        group_size = ai_group_sizes[group];
        for (slot = 0; slot < group_size; slot++) {
            unit = ai_group_units[group][slot];
            if (unit == -1)
                continue;
            type = unit_list[unit].unit_type;
            if ((unit_types[type].abilities & 0x20) || unit_types[type].construction > 0) {
                if (Find_Empty_Adjacent_Land_Square(ai_group_x[group], ai_group_y[group], ai_group_plane[group], &dest_x, &dest_y) == 1)
                    AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
            } else if (unit_types[type].abilities & 0x400) {
                x = unit_list[unit].x;
                y = unit_list[unit].y;
                on_node = 0;
                for (node = 0; node < 30 && on_node == 0; node++) {
                    if (magic_nodes[node].x == x && magic_nodes[node].y == y && magic_nodes[node].plane == plane)
                        on_node = 1;
                }
                if (on_node == 0) {
                    if (Find_Empty_Adjacent_Land_Square(ai_group_x[group], ai_group_y[group], ai_group_plane[group], &dest_x, &dest_y) == 1)
                        AI_Order_Go_To(unit, dest_x, dest_y, group, slot);
                }
            }
        }
    }
}

/* Lists the AI's nine strongest units free to send out (ai_strongest_units) and its nine strongest
   that can fly or cross water (ai_water_crosser_units), from the AI groups on the current landmass:
   all of a lone unit or a group in the open (unless its first unit is already on its way), and all
   but five of a group on a city or other site, or at its fortress before turn 100. */
void far AI_List_Strongest_Units(void)
{
    int group, group_size;
    ai_num_strongest = 0;
    ai_num_water_crossers = 0;
    ai_strongest_min_strength = 10000;
    ai_water_crosser_min_strength = 10000;
    for (group = 0; group < ai_num_groups; group++) {
        group_size = ai_group_sizes[group];
        if (ai_group_types[group] == 4) {
            if (game_turn < 100 && group_size > 5)
                AI_Add_Strongest_Of_Group(group, group_size, group_size - 5);
        } else if (ai_group_types[group] == 3) {
            if (group_size > 5)
                AI_Add_Strongest_Of_Group(group, group_size, group_size - 5);
        } else if (ai_group_types[group] == 0 || (ai_group_types[group] == 1 && ai_group_units[group][0] != -1)) {
            AI_Add_Strongest_Of_Group(group, group_size, group_size);
        }
    }
}

/* Adds the up to `max_units` strongest combat units of AI group `group` (none with Construction,
   Create Outpost, Meld With Node or a transport's room; rated Unit_Rating / 10) to the AI's nine
   strongest units, and those that can fly or cross water to its nine strongest water crossers,
   each list kept sorted strongest first. `group_size` is the group's ai_group_sizes. */
void far AI_Add_Strongest_Of_Group(int group, int group_size, int max_units)
{
    int unit, group_slot, type, crosses_water, entry, pick, strength, count;
    int slots[10], strengths[10], units[10];
    register int i, j;
    count = 0;
    for (group_slot = 0; group_slot < group_size; group_slot++) {
        unit = ai_group_units[group][group_slot];
        if (unit == -1)
            continue;
        type = unit_list[unit].unit_type;
        if (unit_types[type].construction == 0 && !(unit_types[type].abilities & 0x20) && !(unit_types[type].abilities & 0x400) &&
            unit_types[type].transport_capacity == 0) {
            slots[count] = group_slot;
            units[count] = unit;
            strengths[count] = Unit_Rating(type) / 10;   /* the unit type, not the unit, as in the original */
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
        if (ai_num_strongest < 9) {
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
            for (j = 0; j < 9; j++)
                if (ai_strongest_strengths[j] == ai_strongest_min_strength)
                    entry = j;
            ai_strongest_slots[entry] = group_slot;
            ai_strongest_groups[entry] = group;
            ai_strongest_strengths[entry] = strength;
            ai_strongest_units[entry] = unit;
            ai_strongest_min_strength = 10000;
            for (j = 0; j < 9; j++)
                if (ai_strongest_strengths[j] < ai_strongest_min_strength)
                    ai_strongest_min_strength = ai_strongest_strengths[j];
        }
        if (crosses_water == 1) {
            if (ai_num_water_crossers < 9) {
                ai_water_crosser_slots[ai_num_water_crossers] = group_slot;
                ai_water_crosser_groups[ai_num_water_crossers] = group;
                ai_water_crosser_strengths[ai_num_water_crossers] = strength;
                ai_water_crosser_units[ai_num_water_crossers] = unit;
                ai_num_water_crossers++;
                if (strength < ai_water_crosser_min_strength)
                    ai_water_crosser_min_strength = Unit_Rating(unit) / 10;   /* the unit's own rating here, as in the original */
            } else if (strength > ai_water_crosser_min_strength) {
                entry = 0;
                for (j = 0; j < 9; j++)
                    if (ai_water_crosser_strengths[j] == ai_water_crosser_min_strength)
                        entry = j;
                ai_water_crosser_slots[entry] = group_slot;
                ai_water_crosser_groups[entry] = group;
                ai_water_crosser_strengths[entry] = strength;
                ai_water_crosser_units[entry] = unit;
                ai_water_crosser_min_strength = 10000;
                for (j = 0; j < 9; j++)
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

/* Sends each of the AI's units with Meld With Node (0x400) to the nearest node on its plane not
   `player`'s, unguarded (ai_square_threats exactly 0x8000), on a landmass of plan status 1 (held)
   or 5 and up, or with one of player's units on it; a unit standing on it melds (AI_Order_Meld). */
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
            /* the original tests the ability before the empty slot (-1) */
            if (!(unit_types[unit_list[unit].unit_type].abilities & 0x400))
                continue;
            if (unit == -1)
                continue;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            plane = unit_list[unit].plane;
            best_node = -1;
            best_dist = 1000;
            for (node = 0; node < 30; node++) {
                if (magic_nodes[node].plane != plane)
                    continue;
                if (magic_nodes[node].owner == player)
                    continue;
                node_x = magic_nodes[node].x;
                node_y = magic_nodes[node].y;
                if (ai_square_threats[plane][node_y * 60 + node_x] != 0x8000)
                    continue;
                landmass = square_landmass[plane][node_y][node_x];
                own_unit_there = 0;
                for (other = 0; other < unit_count; other++) {
                    if (unit_list[other].owner == player && unit_list[other].x == node_x &&
                        unit_list[other].y == node_y && unit_list[other].plane == plane)
                        own_unit_there = 1;
                }
                if (ai_landmass_plans[plane].status[player * 180 + landmass] == 1 ||
                    ai_landmass_plans[plane].status[player * 180 + landmass] >= 5 || own_unit_there == 1) {
                    dist = Wrapped_Distance(node_x, node_y, x, y, 60);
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
 * Returns 0 if any type-3 ai_group_types stack is empty; otherwise, for each ai_group_units unit
 * whose type has unit_types f_1E & 0x20, gives it status 10 by AI_Order_Settle if its tile fails
 * City_Site_Problem and Roll_Die(5) is at most a chance set by the player's f_1A (only when
 * Other_Unit_Nearby finds no other owner's unit within 3, game_turn < 100 or a 1-in-5 roll), else
 * sends it to AI_Find_Crossing_Tower's target, else to the best-scoring free tile (Survey_City_Site
 * values over Approximate_Distance distance) in the landmass_square_heads/landmass_square_next
 * list of region `region`, or hands it to AI_Send_Settlers_To_New_Landmass if there is none.
 */
int far FUN_E9831(int player, int region)
{
    int extra;
    int outX, outY;
    int j;
    int count;
    int x;
    int y;
    int dist;
    int n12, n14;
    int chance;
    int flag;
    int best;
    int ty;
    int tx;
    int n20, n22, n24, n26, n28, n2A, n2C;
    int score;
    int n30, n32;
    int bestX, bestY;
    int plane;
    int k;
    register int i;
    register int unit;

    chance = 1;
    if (wizard_records[player].objective == 4)
        chance = 4;
    else if (wizard_records[player].objective == 1)
        chance = 2;
    else if (wizard_records[player].objective == 0)
        chance = 2;
    else if (wizard_records[player].objective == 3)
        chance = 1;
    else if (wizard_records[player].objective == 2)
        chance = 3;
    flag = 0;
    for (i = 0; i < ai_num_groups; i++) {
        if (ai_group_types[i] == 3 && ai_group_sizes[i] < 1)
            flag = 1;
    }
    if (flag == 1)
        return 0;
    for (i = 0; i < ai_num_groups; i++) {
        count = ai_group_sizes[i];
        for (j = 0; j < count; j++) {
            unit = ai_group_units[i][j];
            if (unit == -1)
                continue;
            if (!(unit_types[unit_list[unit].unit_type].abilities & 0x20))
                continue;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            plane = unit_list[unit].plane;
            if ((Other_Unit_Nearby(x, y, plane, 3, player) == 0 || game_turn < 100 || Roll_Die(5) == 1) &&
                City_Site_Problem(x, y, plane) == 0 && Roll_Die(5) <= chance) {
                AI_Order_Settle(unit, i, j);
                continue;
            }
            if (AI_Find_Crossing_Tower(player, unit, &outX, &outY, plane) == 1) {
                AI_Order_Go_To(unit, outX, outY, i, j);
                continue;
            }
            best = -1;
            for (k = landmass_square_heads[plane][region]; k != -1; k = landmass_square_next[plane][k]) {
                tx = landmass_square_x[plane][k];
                ty = landmass_square_y[plane][k];
                if (City_Site_Problem(tx, ty, plane) != 0)
                    continue;
                if (ai_square_threats[plane][ty * 60 + tx] & 0x3fff)
                    continue;
                dist = Approximate_Distance(x, y, tx, ty);
                if (dist == 0)
                    continue;
                Survey_City_Site(tx, ty, extra, &n20, &n22, &n24, &n26, &n28, &n2A, &n2C, &n30, &n32,
                          &n12, &n14);
                score = (n20 * 10 + n22 + n24 + n26 + n28 * 3 + n2A * 5 + n2C * 10 + n30 * 20 +
                         n32 * 50 + n12 * 50) / dist;
                Map_AI_Tables();
                if (score > best) {
                    best = score;
                    bestX = tx;
                    bestY = ty;
                }
            }
            if (best == -1)
                AI_Send_Settlers_To_New_Landmass(unit, x, y, plane, player, i, j);
            else
                AI_Order_Go_To(unit, bestX, bestY, i, j);
        }
    }
}

/* Finds the first corrupted square of `landmass` on `plane` free of others' units with an
   unguarded city, lair or node (ai_square_threats exactly 0x8000) within 2 squares; returns 0 if
   there is none. Else each unit with Purify (0x4000) in the AI's groups of type 0 purifies the
   corrupted square it stands on (AI_Order_Purify) or goes to the one found. */
int far AI_Send_Purifiers(int landmass, register int plane)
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
    for (square = landmass_square_heads[plane][landmass]; square != -1 && found == 0; square = landmass_square_next[plane][square]) {
        square_x = landmass_square_x[plane][square];
        square_y = landmass_square_y[plane][square];
        if ((square_flags[plane][square_y][square_x] & 0x20) && !(ai_square_threats[plane][square_y * 60 + square_x] & 0x3fff)) {
            for (dy = -2; dy < 3; dy++) {
                for (dx = -2; dx < 3; dx++) {
                    if (ai_square_threats[plane][(dy + square_y) * 60 + dx + square_x] == 0x8000) {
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
        if (ai_group_types[i] != 0)
            continue;
        count = ai_group_sizes[i];
        for (j = 0; j < count; j++) {
            unit = ai_group_units[i][j];
            if (unit == -1)
                continue;
            if (unit_types[unit_list[unit].unit_type].abilities & 0x4000) {
                x = unit_list[unit].x;
                y = unit_list[unit].y;
                if (square_flags[plane][y][x] & 0x20)
                    AI_Order_Purify(unit, i, j);
                else
                    AI_Order_Go_To(unit, target_x, target_y, i, j);
            }
        }
    }
}

/* Sends each of the AI's units with Construction to the nearest city on its plane (on `landmass`
   unless its ai_own_groups entry has flag 8); within a square of it, has the unit build a road
   (AI_Order_Build_Road) to the nearest city of the same landmass not yet joined to it by road. */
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
    int unused_1;   /* set and never read */
    int unused_2;
    register int other;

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
            best_dist = 1000;
            for (other = 0; other < city_count; other++) {
                if (city_list[other].plane != plane)
                    continue;
                if ((ai_own_groups[i].flags & 8)
                    || square_landmass[plane][city_list[other].y][city_list[other].x] == want_landmass) {
                    dist = Wrapped_Distance(x, y, city_list[other].x, city_list[other].y, 60);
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
            best_dist = 1000;
            city_landmass = square_landmass[plane][city_list[city].y][city_list[city].x];
            for (other = 0; other < city_count; other++) {
                if (other == city)
                    continue;
                if (city_list[other].plane != plane)
                    continue;
                if (Far_Test_Bit(other, city_list[city].road_connections))
                    continue;
                if (square_landmass[plane][city_list[other].y][city_list[other].x] == city_landmass) {
                    dist = Wrapped_Distance(city_list[city].x, city_list[city].y,
                                     city_list[other].x, city_list[other].y, 60);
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
   `slot`): order 16 (move) onto others' units in the open, else 3 (go to). The test lets unit
   1000 through, where the other order routines stop at 999. */
int far AI_Order_Go_To(int unit, int x, int y, int group, int slot)
{
    int plane;
    unsigned threat;
    if (unit < 0 || unit > 1000) return 0;
    plane = unit_list[unit].plane;
    threat = ai_square_threats[plane][y * 60 + x];
    if (!(threat & 0x8000) && (threat & 0x3fff))
        unit_list[unit].order = 16;
    else
        unit_list[unit].order = 3;
    unit_list[unit].dest_x = x;
    unit_list[unit].dest_y = y;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to settle (order 10) and takes it out of its AI group slot. */
int far AI_Order_Settle(int unit, int group, int slot)
{
    if (unit < 0 || unit >= 1000)
        return 0;
    unit_list[unit].order = 10;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to build a road from where it stands to x, y (order 2) and takes it out of its
   AI group slot. */
int far AI_Order_Build_Road(int unit, int x, int y, int group, int slot)
{
    if (unit < 0 || unit >= 1000)
        return 0;
    unit_list[unit].road_from_x = unit_list[unit].x;
    unit_list[unit].road_from_y = unit_list[unit].y;
    unit_list[unit].order = 2;
    unit_list[unit].dest_x = x;
    unit_list[unit].dest_y = y;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to wait for 10 turns (AI order 11, counted in dest_x) and takes it out of its
   AI group slot. */
int far AI_Order_Wait(int unit, int group, int slot)
{
    if (unit < 0 || unit >= 1000)
        return 0;
    unit_list[unit].order = 11;
    unit_list[unit].dest_x = 10;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to meld with the node it stands on (order 9) and takes it out of its AI group
   slot. */
int far AI_Order_Meld(int unit, int group, int slot)
{
    if (unit < 0 || unit >= 1000)
        return 0;
    unit_list[unit].order = 9;
    ai_group_units[group][slot] = -1;
}

/* Orders the unit to purify its square for up to 20 turns (order 8, counted in dest_x) and takes
   it out of its AI group slot. */
int far AI_Order_Purify(int unit, int group, int slot)
{
    if (unit < 0 || unit >= 1000)
        return 0;
    unit_list[unit].order = 8;
    unit_list[unit].dest_x = 20;
    ai_group_units[group][slot] = -1;
}

/* Returns 1 if a unit not of `player` stands on `plane` within `range` squares of x, y (the
   column not wrapping), else 0. */
int far Other_Unit_Nearby(int x, int y, int plane, int range, int player)
{
    int left, right, top, bottom;
    int i;
    left = x - range;
    top = y - range;
    right = x + range;
    bottom = y + range;
    for (i = 0; i < unit_count; i++) {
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
    register int i;
    left = x - range;
    top = y - range;
    right = x + range;
    bottom = y + range;
    for (i = 0; i < unit_count; i++) {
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
   off the home plane, with the unit on a tower, or where the landmass beyond has plan status 2
   (contested) or 4 (avoid). */
int far AI_Find_Crossing_Tower(int player, int unit, int *tower_x, int *tower_y, int plane)
{
    int x, y, unit_plane, dest_x, dest_y, best_x, best_y, best_dist, other_plane, on_tower, landmass, dist;
    int unused, landmass_beyond;
    register int i;

    for (i = 0; i < num_players; i++)
        if (wizard_records[i].enchantments[20] != 0)   /* Planar Seal */
            return 0;
    other_plane = 1 - wizard_fortresses[player].plane;
    if (plane == other_plane)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    unit_plane = unit_list[unit].plane;
    on_tower = 0;
    for (i = 0; i < 6; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            on_tower = 1;
    }
    if (on_tower == 1)
        return 0;
    landmass = square_landmass[unit_plane][y][x];
    best_dist = 1000;
    for (i = 0; i < 6; i++) {
        if (tower_sites[i].owner != player)
            continue;
        if (square_landmass[unit_plane][tower_sites[i].y][tower_sites[i].x] == landmass) {
            dist = Wrapped_Distance(x, y, tower_sites[i].x, tower_sites[i].y, 60);
            if (dist < best_dist) {
                best_dist = dist;
                best_x = tower_sites[i].x;
                best_y = tower_sites[i].y;
            }
        }
    }
    if (best_dist == 1000)
        return 0;
    dest_x = best_x;
    dest_y = best_y;
    landmass_beyond = square_landmass[other_plane][dest_y][dest_x];
    unused = 0;
    if (ai_landmass_plans[other_plane].status[player * 180 + landmass_beyond] == 2 ||
        ai_landmass_plans[other_plane].status[player * 180 + landmass_beyond] == 4)
        return 0;
    *tower_x = dest_x;
    *tower_y = dest_y;
    return 1;
}

/*
 * Sends a Settlers unit at x, y toward the player's new landmass to settle, if there is one:
 * straight there if it flies or crosses water; else to the coast, or from beside water onto a
 * transport next to it, or with none there has it wait and makes the water a pickup point.
 * `group` and `slot` are its AI group and slot.
 */
int far AI_Send_Settlers_To_New_Landmass(int unit, int x, int y, int plane, int player, int group, int slot)
{
    int found_water;
    int found_transport;
    int i;
    int col;
    int ship_x;
    int ship_y;
    int landmass;         /* set and never read */
    int dest_x;
    int dest_y;
    int transport_room;   /* set and never read */
    int square_room;      /* set and never read */
    int can_cross;
    int new_x;
    int new_y;
    register int square_x;
    register int square_y;

    landmass = square_landmass[plane][y][x];
    square_x = unit_list[unit].x;   /* neither value is used; the original reads x twice */
    square_y = unit_list[unit].x;
    plane = unit_list[unit].plane;
    can_cross = 0;
    if (Unit_Is_Flying(unit) != 0 || Unit_Can_Cross_Water(unit) != 0)
        can_cross = 1;
    if ((&ai_new_landmass_arcanus)[plane][player] == 0)
        return 0;
    new_x = (&ai_new_landmass_x_arcanus)[plane][player];
    new_y = (&ai_new_landmass_y_arcanus)[plane][player];
    if (can_cross == 1) {
        AI_Order_Go_To(unit, new_x, new_y, group, slot);
    } else {
        found_water = 0;
        for (square_y = y - 1; square_y < y + 2; square_y++) {
            if (square_y > 0 && square_y < 40) {
                for (col = x - 1; col < x + 2; col++) {
                    square_x = col;
                    if (square_x < 0)
                        square_x += 60;
                    if (square_x >= 60)
                        square_x -= 60;
                    if (FUN_ED75E(square_x, square_y, plane) != 0) {
                        found_water = 1;
                        dest_x = col;   /* the column before wrapping */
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
                if (ai_own_groups[i].plane == plane && (ai_own_groups[i].flags & 1)) {   /* has a transport */
                    square_x = ai_own_groups[i].x;
                    square_y = ai_own_groups[i].y;
                    if (abs(x - square_x) < 2 && abs(y - square_y) < 2) {
                        found_transport = 1;
                        ship_x = square_x;
                        ship_y = square_y;
                        transport_room = ai_own_groups[i].transport_room;
                        square_room = 9 - ai_own_groups[i].num_units;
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
   plan holds it or avoids it, status 1 or 4) or more than 10 squares (unless the plan is to
   settle it, status 3), else 0. A city counts by its square's landmass on its own plane. */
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
    if (ai_landmass_plans[other_plane].status[player * 180 + landmass] != 1 &&
        ai_landmass_plans[other_plane].status[player * 180 + landmass] != 4) {
        for (i = 0; i < city_count && found == 0; i++) {
            if (square_landmass[city_list[i].plane][city_list[i].y][city_list[i].x] == landmass) {
                owner = city_list[i].owner;
                if (owner == 5 || wizard_records[player].hostility[owner] >= 2)
                    found = 1;
            }
        }
    }
    if (ai_landmass_plans[other_plane].status[player * 180 + landmass] != 3) {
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
 * For player n, region j and plane p, rebuilds that one region's ai_landmass_plans status (1 to 4)
 * and target x, y from city_list and unit_list strengths, like FUN_F0AB2 does for every region,
 * then picks a free target tile from the landmass_square_heads or coastal_square_heads tile lists.
 */
void far FUN_EAD51(int n, int j, register int p)
{
    int i;
    int count;
    int x;
    int y;
    int k;
    int best;
    int cx;
    int cy;
    int found;
    int sx;
    int sy;
    int bx;
    int by;
    unsigned a;
    unsigned c;
    int type;
    int d;

    Map_AI_Tables();
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == n && unit_types[unit_list[i].unit_type].construction == 0 &&
            square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == j)
            unit_list[i].order = 0;
    }
    ai_landmass_plans[p].status[n * 180 + j] = 0;
    a = 0;
    c = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == n) {
            p = city_list[i].plane;
            if (square_landmass[p][city_list[i].y][city_list[i].x] == j) {
                a += city_list[i].x;
                c += city_list[i].y;
                ai_landmass_plans[p].status[n * 180 + j] = ai_landmass_plans[p].status[n * 180 + j] + 1;
            }
        }
    }
    count = ai_landmass_plans[p].status[n * 180 + j];
    if (count > 0) {
        ai_landmass_plans[p].target_x[n * 180 + j] = a / count;
        ai_landmass_plans[p].target_y[n * 180 + j] = c / count;
    }
    for (i = 0; i < unit_count; i++) {
        type = unit_list[i].unit_type;
        if (!(unit_types[type].abilities & 0x20)) {
            p = unit_list[i].plane;
            if (square_landmass[p][unit_list[i].y][unit_list[i].x] == j) {
                if (unit_list[i].owner == n)
                    a += unit_types[type].cost;
                else
                    c += unit_types[type].cost;
            }
        }
    }
    if (ai_landmass_plans[p].status[n * 180 + j] > 0) {
        if (a > c * 10)
            ai_landmass_plans[p].status[n * 180 + j] = 1;
        else
            ai_landmass_plans[p].status[n * 180 + j] = 2;
    } else {
        ai_landmass_plans[p].status[n * 180 + j] = 3;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != n && city_list[i].owner != 5 &&
            square_landmass[p][city_list[i].y][city_list[i].x] == j &&
            wizard_records[n].treaty[city_list[i].owner] == 2 &&
            ai_landmass_plans[p].status[n * 180 + j] == 3)
            ai_landmass_plans[p].status[n * 180 + j] = 4;
    }
    ai_landmass_plans[0].status[n * 180] = 4;
    ai_landmass_plans[1].status[n * 180] = 4;
    if (ai_landmass_plans[p].status[n * 180 + j] == 2 || ai_landmass_plans[p].status[n * 180 + j] == 1 ||
        ai_landmass_plans[p].status[n * 180 + j] == 4) {
        x = ai_landmass_plans[p].target_x[n * 180 + j];
        y = ai_landmass_plans[p].target_y[n * 180 + j];
        best = 1000;
        for (k = landmass_square_heads[p][j]; k != -1; k = landmass_square_next[p][k]) {
            d = Wrapped_Distance(landmass_square_x[p][k], landmass_square_y[p][k], x, y, 60) + Roll_Die(5);
            if (d < best) {
                sx = landmass_square_x[p][k];
                sy = landmass_square_y[p][k];
                found = ai_square_threats[p][sy * 60 + sx];
                if (found == 0) {
                    best = d;
                    bx = landmass_square_x[p][k];
                    by = landmass_square_y[p][k];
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
    if (ai_landmass_plans[p].status[n * 180 + j] == 3) {
        x = ai_landmass_plans[p].target_x[n * 180 + j];
        y = ai_landmass_plans[p].target_y[n * 180 + j];
        best = 1000;
        for (k = coastal_square_heads[p][j]; k != -1; k = coastal_square_next[p][k]) {
            sx = coastal_square_x[p][k];
            sy = coastal_square_y[p][k];
            if (ai_square_threats[p][sy * 60 + sx] == 0) {
                d = Wrapped_Distance(sx, sy, x, y, 60) + Roll_Die(20);
                if (d < best) {
                    best = d;
                    bx = coastal_square_x[p][k];
                    by = coastal_square_y[p][k];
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
    if (ai_landmass_plans[p].status[n * 180 + j] == 1) {
        cx = 0;
        cy = 0;
        sx = 0;
        for (k = coastal_square_heads[p][(&ai_target_landmass_arcanus)[p][n]]; k != -1; k = coastal_square_next[p][k]) {
            cx += coastal_square_x[p][k];
            cy += coastal_square_y[p][k];
            sx++;
        }
        cx /= sx;
        cy /= sx;
        best = 1000;
        for (k = coastal_square_heads[p][j]; k != -1; k = coastal_square_next[p][k]) {
            d = Wrapped_Distance(coastal_square_x[p][k], coastal_square_y[p][k], cx, cy, 60) + Roll_Die(5);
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

