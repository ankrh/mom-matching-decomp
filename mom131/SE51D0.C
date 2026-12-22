/*
 * FUN_E51D0: runs player p's AI turn: sets ai_at_war_with_human if the player has wizard_records f_49E or f_158 3+ and no f_4B0, sets ai_target_group_size to game_turn / 30 + 2 (at most 9), disbands and moves units (FUN_E875E, FUN_E8AAE, FUN_E8CD7, AI_Halt_Near_Weak_Cities), then for each plane points ai_landmass_target_x/ai_landmass_target_y/ai_landmass_status at the player's ai_landmass_plans region data and for each map region 1 to 59 groups stacks, picks targets and sends units by their region status (FUN_E7F76 to FUN_E54D2), ending each plane with FUN_E5C84 and FUN_E60B6.
 * FUN_E6EF1: sends eligible units in type-0 and type-1 stacks outside the player's target region toward its target tile.
 * FUN_E53DD: refreshes the region status on a chance when its target is full, then sends selected units to the region target if the target needs them and the region status permits it.
 * FUN_E54D2: for player a on plane b and map region c, lists the player's city_list sites and the plane's free magic_nodes sites (ai_square_threats tile 0x8000) in the region with their remaining capacity, then sends the units of each ai_group_types type 0 or 1 entry not at ai_landmass_target_x/ai_landmass_target_y[c] to the nearest site with room by AI_Order_Go_To, skipping unit types with unit_types f_16 set or f_1E & 0x420.
 * FUN_E5C84: if player a has a (&ai_target_landmass_arcanus)[b][a] target region on plane b, takes its ai_landmass_plans target x, y (else the status 2 or 3 region nearest the player's wizard_fortresses home by Wrapped_Distance), sends there (status 3) the player's idle (f_0B 0) units on plane b on square_landmass region-0 tiles with unit type f_14 0 and no f_1E 0x400 that Unit_Is_Flying, Unit_Can_Cross_Water or Unit_Is_Non_Corporeal accepts, regroups the stacks with FUN_E7F76 and disbands by Remove_Unit the units of every full stack with none such; returns 0 if there is no target region.
 * FUN_E60B6: for player a on plane b, gives each ai_pickup_plane target 9 room less the units already headed there (status 3), regroups the stacks with FUN_E7F76, then for each stack holding a unit with unit_types f_14 > 0: if it also holds others and none is busy, picks a neighbouring region (own (&ai_target_landmass_arcanus)[b][a], (&ai_new_landmass_arcanus)[b][a] for f_1E 0x20 stacks, or one with no own or allied city_list site) and sends the units there by AI_Order_Go_To (f_14 units by AI_Order_Wait), else heads for the target region's nearest free tile; stacks of only f_14 units go to the nearest ai_pickup_plane target on plane b with room.
 * FUN_E6B00: for each ai_group_types type 1 stack with no empty slot that FUN_E7D99 gives a target, sends its units there by AI_Order_Go_To; if none did and some stack has 8 or more units, finds the free (ai_square_threats 0) region-a tile on plane b nearest the centre of player c's (&ai_target_landmass_arcanus)[b][c] region and sets it as c's ai_landmass_plans region-a target with status 5.
 * FUN_E6E11: finds the capacity at a map location, then processes eligible entries and reduces the remaining capacity.
 * FUN_E7074: registers by AI_Add_Pickup_Point a free (square_landmass region 0) tile around (u, v) on plane `plane`, moves up to `count` units of ai_group_units stack idx (if it is not already at (u, v)) there by AI_Order_Go_To, probes the stack's surroundings with FUN_ED75E, then counts owner's units on free tiles next to the stack (giving unit_types f_14 > 0 units status 3 with their own tile as destination and summing their f_14 as a budget) and sends the stack's units to the last of them by AI_Order_Go_To, or by AI_Order_Wait if there are none, while room (9 less those units) and budget remain.
 * AI_List_Landmass_Targets: lists the player's targets on a landmass of a plane (AI_Add_Target), each with the strength guarding it and a value: fortresses of wizards at war, neutral and warring cities (by population and buildings, tenfold at war), others' units in the open (a third unless the player's fortress is on the landmass), hostile or free nodes, standing lairs, and towers AI_Tower_Worth_Crossing finds worth passing through; with none, the landmass's plan status becomes 6.
 * AI_Add_Target: adds a target (x, y, its guarding strength, its value) to the AI's target list of at most 25.
 * FUN_E7D99: sums FUN_98918(v) / 10 over the ai_group_sizes[idx] entries v of ai_group_units[idx]; among the ai_num_targets targets with ai_target_value > 0 and ai_target_strength * 3 / 4 below that sum, picks the one with the highest ai_target_value / (4 * Wrapped_Distance distance from (a, b)), checking reachability by FUN_CE51E unless the last unit's f_10 is 0; stores its ai_target_x/ai_target_y in *outA/*outB, clears its ai_target_value and returns 1, or returns 0 if none.
 * FUN_E7F76: for player a, map region b and plane c, groups the player's unit_list units in the region into up to 80 stacks by tile (ai_group_x/ai_group_y/ai_group_plane, units in ai_group_units, count in ai_group_sizes, type in ai_group_types: 1 free tile, 3 occupied, 4 the player's wizard_fortresses home), counting units at the region's ai_landmass_target_x/ai_landmass_target_y point in ai_units_at_target and those with status 2, 3 or 8 headed there in ai_units_to_target; then sends each type-1 stack led by a status-0x10 unit to the target FUN_E83F5 gives by AI_Order_Go_To, or clears its units' status, and drops type-1 stacks of fewer than 2 units.
 * FUN_E83F5: finds the nearest tile in a region whose ai_square_threats value has owner bits set and neither 0x4000 nor 0x8000 set, returning its coordinates.
 * AI_Halt_Near_Weak_Cities: halts each of the AI's own groups under a go to order that stands within a square of another's city on the plane holding fewer than 4 units, clearing its units' and the group's orders.
 * FUN_E875E: while the player's Wizard_Net_Income shortfalls stay negative (at most 200 passes each), disbands the player's cheapest-to-lose unit (FUN_98918 / 10, doubled off ai_landmass_surplus terrain) through Remove_Unit, first among units below type 0x9A, then among those of type 0x9A on.
 * FUN_E8AAE: returns 0 if any of the num_players players has f_482[20] set; otherwise, for each ai_own_groups entry not on the plane opposite player's wizard_fortresses home that FUN_785E8 accepts, at a tower_sites location or at one of player's city_list sites with f_43[20] set, moves the entry and the unit_list units at its location to that opposite plane.
 * FUN_E8CD7: for each eligible ai_own_groups entry on a nonzero region, calls AI_Group_Send_Transports with the last neighbouring in-bounds tile accepted by Wrapped_Square_Is_Ocean_Or_Shore, if any.
 * FUN_E8E27: for each ai_group_types type-3-or-higher stack, sends each unit whose type has unit_types f_1E 0x20 or f_16 > 0, or has f_1E 0x400 and stands on no magic_nodes site of plane `plane` (first 30), to the tile Find_Empty_Adjacent_Land_Square gives for the stack's location by AI_Order_Go_To.
 * FUN_E9006: resets four counters and calls FUN_E90C2 for eligible ai_group_units entries according to their type and count.
 * FUN_E90C2: picks a ai_group_units entry's eligible units, sorted by cost/10 and capped at a maximum, and keeps the nine costliest in the ai_strongest_slots lists (and, for those Unit_Is_Flying or Unit_Can_Cross_Water accepts, in the ai_water_crosser_slots lists), each sorted by cost.
 * AI_Send_Melders: for each ai_group_units unit whose type has unit_types f_1E & 0x400, finds the nearest (by Wrapped_Distance) of the first 30 magic_nodes sites on its plane not owned by player a, on a ai_square_threats 0x8000 tile, whose square_landmass region has a's ai_landmass_plans status 1 or 5+ or where a unit_list unit of a stands; at distance 0 calls AI_Order_Meld, else sends the unit there by AI_Order_Go_To.
 * FUN_E9831: returns 0 if any type-3 ai_group_types stack is empty; otherwise, for each ai_group_units unit whose type has unit_types f_1E & 0x20, gives it status 10 by AI_Order_Settle if its tile fails City_Site_Problem and FUN_0FFA8(5) is at most a chance set by the player's f_1A (only when Other_Unit_Nearby finds no other owner's unit within 3, game_turn < 100 or a 1-in-5 roll), else sends it to AI_Find_Crossing_Tower's target, else to the best-scoring free tile (FUN_C2746 values over Approximate_Distance distance) in the landmass_square_heads/landmass_square_next list of region `region`, or hands it to FUN_EA86D if there is none.
 * AI_Send_Purifiers: finds a corrupted square of a landmass free of others' units with an unguarded city, lair or node within 2 squares (returning 0 if none), and sends the AI's units with Purify there, or has them purify the corrupted square they stand on (AI_Order_Purify).
 * AI_Send_Engineers: for each ai_group_units stack's units whose type has unit_types f_16 > 0, finds the nearest city_list site on the unit's plane (in square_landmass region `land` unless the stack's ai_own_groups f_03 has 0x08) by Wrapped_Distance; if it is more than 1 away sends the unit there by AI_Order_Go_To, else sends it by AI_Order_Build_Road to the nearest other site in that site's region that Far_Test_Bit rejects for the site's f_65.
 * AI_Order_Go_To: orders a unit to go to x, y (order 16 onto others' units in the open, else 3) and takes it out of its AI group slot.
 * AI_Order_Settle: orders a unit to settle (order 10) and takes it out of its AI group slot.
 * AI_Order_Build_Road: orders a unit to build a road from where it stands to x, y (order 2) and takes it out of its AI group slot.
 * AI_Order_Wait: orders a unit to wait 10 turns (AI order 11) and takes it out of its AI group slot.
 * AI_Order_Meld: orders a unit to meld with its node (order 9) and takes it out of its AI group slot.
 * AI_Order_Purify: orders a unit to purify its square for up to 20 turns (order 8) and takes it out of its AI group slot.
 * Other_Unit_Nearby: returns 1 if a unit not of the player stands on the plane within a range of x, y.
 * Other_Unit_Nearby_On_Landmass: as Other_Unit_Nearby, counting only units on a given landmass.
 * AI_Find_Crossing_Tower: returns 0 if any of the num_players players has f_482[20] set, if `plane` is the plane opposite player's wizard_fortresses home, or if unit's unit_list tile holds a tower_sites entry; else finds player's tower_sites entry nearest the unit (Wrapped_Distance) in its square_landmass region and, unless player's ai_landmass_plans f_78 status of that tile's region on the opposite plane is 2 or 4, stores its x, y in *outX, *outY and returns 1.
 * FUN_EA86D: returns 0 if player has no (&ai_new_landmass_arcanus)[plane] target; else sends the unit there by AI_Order_Go_To if Unit_Is_Flying or Unit_Can_Cross_Water holds, or, when no tile around x, y passes FUN_ED75E, to the AI_Nearest_Coastal_Square/AI_Free_Land_Square_Near free tile; otherwise to a ai_own_groups entry with f_03 bit 1 on the unit's plane within 1 of x, y, else (fewer than 15 queued) parks it by AI_Order_Wait and queues the last FUN_ED75E tile in ai_pickup_x/ai_pickup_y/ai_pickup_plane.
 * AI_Add_Pickup_Point: adds a square to the AI's transport pickup points, unless it is there already or the list holds 15.
 * AI_Tower_Worth_Crossing: returns 1 if the landmass a tower leads to on the other plane is worth the player's going: it holds a neutral or hostile city (unless the plan's status there is 1 or 4) or more than 10 squares (unless it is 3); else 0.
 * FUN_EAD51: for player n, region j and plane p, rebuilds that one region's ai_landmass_plans status (1 to 4) and target x, y from city_list and unit_list strengths, like FUN_F0AB2 does for every region, then picks a free target tile from the landmass_square_heads or coastal_square_heads tile lists.
 */
#include "MOM.H"
signed char *ai_landmass_status;   /* this player's ai_landmass_plans status on the current plane, by landmass */
signed char *ai_landmass_target_y;
signed char *ai_landmass_target_x;
int ai_water_crosser_min_strength;
int ai_strongest_min_strength;
int ai_num_water_crossers;
int ai_num_strongest;
int ai_water_crosser_strengths[9];          /* FUN_98918 / 10 */
int ai_strongest_strengths[9];          /* FUN_98918 / 10 */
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
    FUN_E875E(p);
    FUN_E8AAE(p);
    FUN_E8CD7();
    AI_Halt_Near_Weak_Cities(plane, p);
    for (plane = 0; plane < 2; plane++) {
        ai_landmass_target_x = ai_landmass_plans[plane].target_x + p * 180;
        ai_landmass_target_y = ai_landmass_plans[plane].target_y + p * 180;
        ai_landmass_status = ai_landmass_plans[plane].status + p * 180;
        for (i = 1; i < 60; i++) {
            FUN_E7F76(p, i, plane);
            FUN_E8E27(plane);
            FUN_E9006();
            AI_Send_Melders(p);
            FUN_E9831(p, i);
            AI_Send_Purifiers(i, plane);
            AI_Send_Engineers(i);
            AI_List_Landmass_Targets(p, i, plane);
            FUN_E6B00(i, plane, p);
            if (ai_landmass_status[i] >= 5 || ai_landmass_status[i] == 1 || ai_landmass_status[i] == 4 || ai_landmass_status[i] == 3)
                FUN_E6EF1(p, plane);
            if (ai_landmass_status[i] >= 5 || ai_landmass_status[i] == 1)
                FUN_E6E11(i, plane, p);
            FUN_E53DD(i, plane, p);
            if (ai_landmass_status[i] == 1 || ai_landmass_status[i] == 2 || ai_landmass_status[i] >= 5)
                FUN_E54D2(p, plane, i);
        }
        FUN_E5C84(p, plane);
        FUN_E60B6(p, plane);
    }
    Map_EMM_Data();
}

int far FUN_E53DD(int region, int plane, int player)
{
    int count, x, unit, stack;
    register int i, r = region;

    if (ai_units_at_target == 9 && FUN_0FFA8(20) == 1)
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

void far FUN_E54D2(int a, int b, int c)
{
    int n, count, t, i, x, y, x2, y2;
    char n1, n2;
    int best, d, tx, ty, sx, sy, bestVal, kind, v, found, flag, own, flag2;
    char list1[100], val1[100], list2[30], val2[30];
    register int j, bestIdx;

    if ((ai_landmass_plans[b].target_y + a * 180)[c + 60] >= 5 || (ai_landmass_plans[b].target_y + a * 180)[c + 60] == 1)
        flag = 1;
    else
        flag = 0;
    own = a;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_fortresses[a].x && city_list[i].y == wizard_fortresses[a].y &&
            city_list[i].plane == wizard_fortresses[a].plane)
            own = i;
    }
    n1 = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == a && city_list[i].plane == b) {
            x = city_list[i].x;
            y = city_list[i].y;
            flag2 = 0;
            if (city_list[i].race == 4 || city_list[i].race == 13 || city_list[i].race == 3)
                flag2 = 1;
            if (square_landmass[b][y][x] == c) {
                found = 0;
                if (i == own)
                    val1[n1] = 9;
                else if (flag == 0 && flag2 == 0)
                    val1[n1] = city_list[i].population / 3 + 2;
                else
                    val1[n1] = city_list[i].population / 4 + 2;
                if (val1[n1] > 9)
                    val1[n1] = 9;
                for (j = 0; j < ai_num_groups && found == 0; j++) {
                    if (ai_group_x[j] == x && ai_group_y[j] == y) {
                        val1[n1] -= ai_group_sizes[j];
                        list1[n1] = i;
                        if (val1[n1] > 0)
                            n1 = n1 + 1;
                        found = 1;
                    }
                }
                if (found == 0) {
                    list1[n1] = i;
                    n1 = n1 + 1;
                }
            }
        }
    }
    n2 = 0;
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].plane == b) {
            x2 = magic_nodes[i].x;
            y2 = magic_nodes[i].y;
            if (ai_square_threats[b][y2 * 60 + x2] == 0x8000) {
                x2 = magic_nodes[i].x;
                y2 = magic_nodes[i].y;
                if (square_landmass[b][y2][x2] == c) {
                    found = 0;
                    for (j = 0; j < ai_num_groups && found == 0; j++) {
                        if (ai_group_x[j] == x2 && ai_group_y[j] == y2) {
                            if (flag == 1)
                                val2[n2] = 8 - ai_group_sizes[j];
                            else
                                val2[n2] = 4 - ai_group_sizes[j];
                            list2[n2] = i;
                            if (val2[n2] > 0)
                                n2 = n2 + 1;
                            found = 1;
                        }
                    }
                    if (found == 0) {
                        val2[n2] = 8;
                        list2[n2] = i;
                        n2 = n2 + 1;
                    }
                }
            }
        }
    }
    for (j = 0; j < ai_num_groups; j++) {
        if (ai_group_types[j] == 0 || ai_group_types[j] == 1) {
            if (ai_group_x[j] == ai_landmass_target_x[c] && ai_group_y[j] == ai_landmass_target_y[c])
                continue;
            count = ai_group_sizes[j];
            sx = ai_group_x[j];
            sy = ai_group_y[j];
            count = ai_group_sizes[j];
            best = 1000;
            for (i = 0; i < n1; i++) {
                if (val1[i] > 0) {
                    d = Wrapped_Distance(sx, sy, city_list[list1[i]].x, city_list[list1[i]].y, 60) - val1[i];
                    if (d < best) {
                        best = d;
                        tx = city_list[list1[i]].x;
                        ty = city_list[list1[i]].y;
                        bestVal = val1[i];
                        kind = 0;
                        bestIdx = i;
                    }
                }
            }
            if (best == 1000) {
                for (i = 0; i < n2; i++) {
                    if (val2[i] > 0) {
                        d = Wrapped_Distance(sx, sy, magic_nodes[list2[i]].x, magic_nodes[list2[i]].y, 60) - val2[i];
                        if (d < best) {
                            best = d;
                            tx = magic_nodes[list2[i]].x;
                            ty = magic_nodes[list2[i]].y;
                            bestVal = val2[i];
                            kind = 1;
                            bestIdx = i;
                        }
                    }
                }
            }
            if (best < 1000) {
                for (n = 0; n < count && n < bestVal; n++) {
                    v = ai_group_units[j][n];
                    if (v != -1) {
                        t = unit_list[v].unit_type;
                        if (unit_types[t].construction == 0 && (unit_types[t].abilities & 0x420) == 0) {
                            AI_Order_Go_To(v, tx, ty, j, n);
                            if (kind == 0)
                                val1[bestIdx] = val1[bestIdx] - 1;
                            else
                                val2[bestIdx] = val2[bestIdx] - 1;
                        }
                    }
                }
            }
        }
    }
}

int far FUN_E5C84(int a, int b)
{
    int v, x, y, d, best, hx, hy, done, hit, n, k, count, sx, sy;
    register int i;

    if ((&ai_target_landmass_arcanus)[b][a] == 0)
        return 0;
    x = ai_landmass_plans[b].target_x[a * 180 + (&ai_target_landmass_arcanus)[b][a]];
    y = ai_landmass_plans[b].target_y[a * 180 + (&ai_target_landmass_arcanus)[b][a]];
    hx = wizard_fortresses[a].x;
    hy = wizard_fortresses[a].y;
    if (x == 0 && y == 0) {
        best = 1000;
        for (i = 0; i < 60; i++) {
            if (ai_landmass_plans[b].status[a * 180 + i] == 2 || ai_landmass_plans[b].status[a * 180 + i] == 3) {
                d = Wrapped_Distance(hx, hy, ai_landmass_plans[b].target_x[a * 180 + i], ai_landmass_plans[b].target_y[a * 180 + i], 60);
                if (d < best) {
                    best = d;
                    x = ai_landmass_plans[b].target_x[a * 180 + i];
                    y = ai_landmass_plans[b].target_y[a * 180 + i];
                }
            }
        }
    }
    if (x != 0 || y != 0) {
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].owner == a && unit_list[i].plane == b &&
                square_landmass[b][unit_list[i].y][unit_list[i].x] == 0 && unit_list[i].order == 0 &&
                (unit_types[unit_list[i].unit_type].abilities & 0x400) == 0 && unit_types[unit_list[i].unit_type].transport_capacity == 0) {
                if (Unit_Is_Flying(i) || Unit_Can_Cross_Water(i) || Unit_Is_Non_Corporeal(i)) {
                    unit_list[i].order = 3;
                    unit_list[i].dest_x = x;
                    unit_list[i].dest_y = y;
                }
            }
        }
    }
    FUN_E7F76(a, 0, b);
    for (n = 0; n < ai_num_groups; n++) {
        done = 0;
        hit = 0;
        count = ai_group_sizes[n];
        for (k = 0; k < count && done == 0; k++) {
            v = ai_group_units[n][k];
            if (v == -1)
                done = 1;
            else if (Unit_Is_Flying(v) || Unit_Can_Cross_Water(v) || Unit_Is_Non_Corporeal(v))
                hit = 1;
        }
        if (done == 0 && hit == 0) {
            sx = ai_group_x[n];
            sy = ai_group_y[n];
            for (i = 0; i < unit_count; i++) {
                if (unit_list[i].x == sx && unit_list[i].y == sy && unit_list[i].plane == b &&
                    unit_list[i].owner == a)
                    Remove_Unit(i, 0);
            }
        }
    }
}

void far FUN_E60B6(int a, int b)
{
    int n, bx_, by_, best, d, dx, dy, node, count, k, has, allZero, flag20, t, found, x, y, tx, ty,
        j, u, bestIdx, remain, val, busy, other, own;
    int cap[15];
    register int i;

    busy = 0;
    for (i = 0; i < 15; i++)
        cap[i] = 9;
    for (k = 0; k < unit_count; k++) {
        if (unit_list[k].order == 3 && unit_list[k].owner == a && unit_list[k].plane == b) {
            for (i = 0; i < ai_num_pickup_points; i++) {
                if (unit_list[k].dest_x == ai_pickup_x[i] && unit_list[k].dest_y == ai_pickup_y[i] && ai_pickup_plane[i] == b)
                    cap[i] -= unit_types[unit_list[i].unit_type].transport_capacity + 1;
            }
        }
    }
    for (i = 0; i < ai_num_pickup_points; i++) {
        if (cap[i] <= 0)
            ai_pickup_plane[i] = -1;
    }
    FUN_E7F76(a, 0, b);
    AI_Send_Melders(a);
    for (n = 0; n < ai_num_groups; n++) {
        has = 0;
        allZero = 1;
        flag20 = 0;
        busy = 0;
        count = ai_group_sizes[n];
        x = ai_group_x[n];
        y = ai_group_y[n];
        for (u = 0; u < unit_count; u++) {
            if (unit_list[u].x == x && unit_list[u].y == y && unit_list[u].plane == b) {
                t = unit_list[u].unit_type;
                if (unit_types[t].transport_capacity > 0) {
                    has = 1;
                } else {
                    allZero = 0;
                    if (unit_types[t].abilities & 0x20)
                        flag20 = 1;
                }
                if (unit_list[u].order == 3)
                    busy = 1;
            }
        }
        if (has == 1) {
            if (allZero == 0) {
                if (busy == 0) {
                    tx = 0;
                    ty = 0;
                    found = 0;
                    for (dy = -1; dy < 2; dy++) {
                        for (dx = -1; dx < 2; dx++) {
                            if (square_landmass[b][dy + y][dx + x] != 0 &&
                                ai_square_threats[b][dy + y * 60 + dx + x] == 0) {
                                val = square_landmass[b][dy + y][dx + x];
                                tx = dx + x;
                                ty = dy + y;
                                found = 1;
                            }
                        }
                    }
                    if (found == 1) {
                        if (flag20 == 1) {
                            for (dy = -1; dy < 2; dy++) {
                                for (dx = -1; dx < 2; dx++) {
                                    if (square_landmass[b][dy + y][dx + x] == (&ai_new_landmass_arcanus)[b][a] &&
                                        (&ai_new_landmass_arcanus)[b][a] != 0) {
                                        val = square_landmass[b][dy + y][dx + x];
                                        tx = dx + x;
                                        ty = dy + y;
                                    }
                                }
                            }
                            if ((Other_Unit_Nearby_On_Landmass(x, y, b, 5, a, val) == 0 &&
                                 ai_landmass_plans[b].status[a * 180 + val] == 3) ||
                                (&ai_new_landmass_arcanus)[b][a] == val)
                                found = 1;
                            else
                                found = 0;
                        } else {
                            found = 0;
                            for (dy = -1; dy < 2; dy++) {
                                for (dx = -1; dx < 2; dx++) {
                                    if (square_landmass[b][dy + y][dx + x] == (&ai_target_landmass_arcanus)[b][a]) {
                                        val = square_landmass[b][dy + y][dx + x];
                                        tx = dx + x;
                                        ty = dy + y;
                                        found = 1;
                                    }
                                }
                            }
                            if (found == 0) {
                                own = 0;
                                other = 0;
                                for (i = 0; i < city_count; i++) {
                                    if (city_list[i].plane == b &&
                                        square_landmass[b][city_list[i].y][city_list[i].x] == val) {
                                        if (city_list[i].owner == a)
                                            own = 1;
                                        else if (wizard_records[a].treaty[city_list[i].owner] == 2)
                                            other = 1;
                                    }
                                }
                                if (own == 1 || other == 1)
                                    found = 0;
                                else
                                    found = 1;
                            }
                        }
                    }
                    if (found == 1) {
                        for (j = 0; j < count; j++) {
                            u = ai_group_units[n][j];
                            t = unit_list[u].unit_type;
                            if (unit_types[t].transport_capacity > 0)
                                AI_Order_Wait(u, n, j);
                            else
                                AI_Order_Go_To(u, tx, ty, n, j);
                        }
                    } else if (flag20 == 1 && (&ai_new_landmass_arcanus)[b][a] != 0) {
                        tx = 0;
                        ty = 0;
                        for (dy = -1; dy < 2; dy++) {
                            for (dx = -1; dx < 2; dx++) {
                                if (square_landmass[b][dy + (&ai_new_landmass_y_arcanus)[b][a]][dx + (&ai_new_landmass_x_arcanus)[b][a]] == 0) {
                                    tx = dx + (&ai_new_landmass_x_arcanus)[b][a];
                                    ty = dy + (&ai_new_landmass_y_arcanus)[b][a];
                                    found = 1;
                                }
                            }
                        }
                        for (j = 0; j < count; j++) {
                            u = ai_group_units[n][j];
                            AI_Order_Go_To(u, tx, ty, n, j);
                        }
                    } else if ((&ai_target_landmass_arcanus)[b][a] != 0) {
                        tx = x;
                        ty = y;
                        node = coastal_square_heads[b][(&ai_target_landmass_arcanus)[b][a]];
                        best = 1000;
                        while (node != -1) {
                            d = Wrapped_Distance(coastal_square_x[b][node], coastal_square_y[b][node], tx, ty, 60);
                            if (d < best) {
                                dx = coastal_square_x[b][node];
                                dy = coastal_square_y[b][node];
                                if (ai_square_threats[b][dy * 60 + dx] == 0) {
                                    best = d;
                                    bx_ = dx;
                                    by_ = dy;
                                }
                            }
                            node = coastal_square_next[b][node];
                        }
                        if (best < 1000) {
                            for (dy = -1; dy < 2; dy++) {
                                for (dx = -1; dx < 2; dx++) {
                                    if (square_landmass[b][by_ + dy][bx_ + dx] == 0) {
                                        tx = bx_ + dx;
                                        ty = by_ + dy;
                                    }
                                }
                            }
                            for (j = 0; j < count; j++) {
                                u = ai_group_units[n][j];
                                AI_Order_Go_To(u, tx, ty, n, j);
                            }
                        }
                    }
                }
            } else {
                best = 10000;
                for (i = 0; i < ai_num_pickup_points; i++) {
                    if (ai_pickup_plane[i] == b) {
                        d = Wrapped_Distance(x, y, ai_pickup_x[i], ai_pickup_y[i], 60);
                        if (d < best) {
                            best = d;
                            bx_ = ai_pickup_x[i];
                            by_ = ai_pickup_y[i];
                            bestIdx = i;
                        }
                    }
                }
                if (best < 10000) {
                    remain = cap[bestIdx];
                    for (j = 0; j < count && remain > 0; j++) {
                        u = ai_group_units[n][j];
                        remain -= unit_types[unit_list[u].unit_type].transport_capacity + 1;
                        AI_Order_Go_To(u, bx_, by_, n, j);
                    }
                    cap[bestIdx] = remain;
                    if (remain <= 0)
                        ai_pickup_plane[bestIdx] = -1;
                }
            }
        }
    }
}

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

void far FUN_E6E11(int a, int b, int c)
{
    int x, y, u, v;
    register int i, count;
    u = ai_landmass_plans[b].target_x[c * 180 + a];
    v = ai_landmass_plans[b].target_y[c * 180 + a];
    count = 0;
    for (i = 0; i < ai_num_groups; i++) {
        x = ai_group_x[i];
        y = ai_group_y[i];
        if (x == u && y == v)
            count = 9 - ai_group_sizes[i];
    }
    for (i = 0; i < ai_num_groups; i++) {
        if (ai_group_types[i] == 1 && ai_group_units[i][0] != -1) {
            FUN_E7074(i, a, b, u, v, count, c);
            count -= ai_group_sizes[i];
        }
    }
}

void far FUN_E6EF1(int p, int plane)
{
    int j, unit, count, x, y;
    int i;
    if ((&ai_target_landmass_arcanus)[plane][p] != 0) {
        for (i = 0; i < ai_num_groups; i++) {
            if (ai_group_types[i] == 1 || ai_group_types[i] == 0) {
                count = ai_group_sizes[i];
                x = ai_group_x[i];
                y = ai_group_y[i];
                if (square_landmass[plane][y][x] != (&ai_target_landmass_arcanus)[plane][p]) {
                    for (j = 0; j < count; j++) {
                        unit = ai_group_units[i][j];
                        if ((Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1) &&
                            !(unit_types[unit_list[unit].unit_type].abilities & 0x400))
                            AI_Order_Go_To(unit, ai_landmass_plans[plane].target_x[p * 180 + (&ai_target_landmass_arcanus)[plane][p]],
                                ai_landmass_plans[plane].target_y[p * 180 + (&ai_target_landmass_arcanus)[plane][p]], i, j);
                    }
                }
            }
        }
    }
}

void far FUN_E7074(int idx, int a, int plane, int u, int v, int count, int owner)
{
    int found;
    int any;
    int k;
    int y;
    int xx;
    int ux;
    int uy;
    int player;
    int fx;
    int fy;
    int budget;
    int room;
    int x0;
    int y0;
    int n;
    int unit;
    int tx;
    int ty;
    int xlo;
    int xhi;
    int ylo;
    int yhi;
    int t;
    register int i;
    register int x;

    player = a;
    x0 = ai_group_x[idx];
    y0 = ai_group_y[idx];
    tx = x0;
    ty = y0;
    for (y = -1; y < 2; y++) {
        for (x = -1; x < 2; x++) {
            if (square_landmass[plane][y + v][x + u] == 0) {
                tx = x + u;
                ty = y + v;
            }
        }
    }
    AI_Add_Pickup_Point(tx, ty, plane);
    if (x0 != u || y0 != v) {
        n = ai_group_sizes[idx];
        for (i = 0; i < n && count > 0; i++) {
            unit = ai_group_units[idx][i];
            AI_Order_Go_To(unit, u, v, idx, i);
            count--;
        }
    }
    for (y = y0 - 1; y < y0 + 2; y++) {
        if (y > 0 && y < 40) {
            for (xx = x0 - 1; xx < x0 + 2; xx++) {
                x = xx;
                if (x < 0) x += 60;
                if (x >= 60) x -= 60;
                if (FUN_ED75E(x, y, plane)) {
                    found = 1;
                    fx = xx;
                    fy = y;
                }
            }
        }
    }
    any = 0;
    xlo = x0 - 1;
    ylo = y0 - 1;
    xhi = x0 + 1;
    yhi = y0 + 1;
    budget = 0;
    room = 9;
    for (k = 0; k < unit_count; k++) {
        if (unit_list[k].owner == owner) {
            x = unit_list[k].x;
            y = unit_list[k].y;
            if (x >= xlo && y >= ylo && x <= xhi && y <= yhi && square_landmass[plane][y][x] == 0) {
                any = 1;
                ux = unit_list[k].x;
                uy = unit_list[k].y;
                t = unit_list[k].unit_type;
                if (unit_types[t].transport_capacity > 0) {
                    unit_list[k].dest_x = unit_list[k].x;
                    unit_list[k].dest_y = unit_list[k].y;
                    unit_list[k].order = 3;
                    budget += unit_types[t].transport_capacity;
                } else if (Unit_Is_Flying(k) == 0 && Unit_Can_Cross_Water(k) == 0) {
                    budget--;
                }
                room--;
            }
        }
    }
    if (any == 1) {
        for (i = 0; i < ai_group_sizes[idx] && i < room && budget > 0; i++) {
            unit = ai_group_units[idx][i];
            AI_Order_Go_To(unit, ux, uy, idx, i);
            if (Unit_Is_Flying(unit) == 0 && Unit_Can_Cross_Water(unit) == 0) budget--;
        }
    } else {
        for (i = 0; i < ai_group_sizes[idx] && i < room && budget > 0; i++) {
            unit = ai_group_units[idx][i];
            AI_Order_Wait(unit, idx, i);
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
            tmp = FUN_98918(v) / 10;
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
                if (f10 == 0 || FUN_CE51E(0, 0, 0, 0, 0, 0, a, b, ai_target_x[i], ai_target_y[i], f2,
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

void far FUN_E7F76(int a, int b, int c)
{
    int x;
    int y;
    int p;
    int found;
    int outA;
    int outB;
    int v;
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
        if (ai_num_groups < 80 && unit_list[i].owner == a) {
            p = unit_list[i].plane;
            if (p == c) {
                x = unit_list[i].x;
                y = unit_list[i].y;
                if (ai_landmass_target_x[b] == x && ai_landmass_target_y[b] == y)
                    ai_units_at_target++;
                if (square_landmass[p][y][x] == b) {
                    found = -1;
                    for (j = 0; j < ai_num_groups; j++) {
                        if (ai_group_x[j] == x && ai_group_y[j] == y && ai_group_plane[j] == p)
                            found = j;
                    }
                    if (found == -1) {
                        ai_group_x[ai_num_groups] = x;
                        ai_group_y[ai_num_groups] = y;
                        ai_group_plane[ai_num_groups] = p;
                        ai_group_sizes[ai_num_groups] = 1;
                        if (unit_list[i].order == 3 || unit_list[i].order == 8 || unit_list[i].order == 2) {
                            ai_group_units[ai_num_groups][0] = -1;
                            if (unit_list[i].dest_x == ai_landmass_target_x[b] && unit_list[i].dest_y == ai_landmass_target_y[b])
                                ai_units_to_target++;
                        } else {
                            ai_group_units[ai_num_groups][0] = i;
                        }
                        if (ai_square_threats[p][y * 60 + x] != 0) {
                            if (wizard_fortresses[a].x == x && wizard_fortresses[a].y == y && wizard_fortresses[a].plane == p)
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
                            if (unit_list[i].dest_x == ai_landmass_target_x[b] && unit_list[i].dest_y == ai_landmass_target_y[b])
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
            v = ai_group_units[i][0];
            if (v != -1 && unit_list[v].order == 0x10) {
                if (FUN_E83F5(i, b, &outA, &outB, c) == 1) {
                    for (j = 0; j < ai_group_sizes[i]; j++)
                        AI_Order_Go_To(ai_group_units[i][j], outA, outB, i, j);
                } else {
                    for (j = 0; j < ai_group_sizes[i]; j++)
                        unit_list[ai_group_units[i][j]].order = 0;
                    ai_group_types[i] = 0;
                }
            } else {
                if (ai_group_sizes[i] + 1 < 3)
                    ai_group_types[i] = 0;
            }
        }
    }
}

int far FUN_E83F5(int a, int b, int *c, int *d, int e)
{
    unsigned tile;
    int dist, best, bx, by, sx, sy, x, y;
    register int plane = e, node;

    best = 1000;
    sx = ai_group_x[a];
    sy = ai_group_y[a];
    for (node = landmass_square_heads[plane][b]; node != -1; node = landmass_square_next[plane][node]) {
        x = landmass_square_x[plane][node];
        y = landmass_square_y[plane][node];
        tile = ai_square_threats[plane][y * 60 + x];
        if ((tile & 0x3fff) && !(tile & 0x4000) && !(tile & 0x8000)) {
            dist = Wrapped_Distance(sx, sy, x, y, 60);
            if (dist < best) {
                best = dist;
                bx = x;
                by = y;
            }
        }
    }
    if (best < 1000) {
        *c = bx;
        *d = by;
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

void far FUN_E875E(int player)
{
    int a;
    int b;
    int c;
    int count;
    int best;
    int cost;
    int bestIdx;
    int needB;
    int needA;
    int needC;
    int plane;
    int terrain;
    int upkeep;
    int unused;
    int i;

    Wizard_Net_Income(player, &a, &b, &c);
    needC = 0;
    needB = 0;
    needA = 0;
    unused = 0;
    if (b < 0) needB += -b;
    if (a < 0) needA += -a;
    if (c < 0) needC += -c;
    for (count = 0; (needB > 0 || needA > 0) && count < 200; count++) {
        best = 10000;
        bestIdx = -1;
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].unit_type >= 0x9A) continue;
            if (unit_list[i].owner != player) continue;
            plane = unit_list[i].plane;
            terrain = square_landmass[plane][unit_list[i].y][unit_list[i].x];
            if (terrain > 0) {
                cost = FUN_98918(i) / 10;
                if (ai_landmass_surplus[plane][terrain] == 0) cost = cost * 2;
                if (cost < best) {
                    best = cost;
                    bestIdx = i;
                }
            }
        }
        if (bestIdx != -1) {
            needB--;
            upkeep = unit_types[unit_list[bestIdx].unit_type].upkeep * ai_difficulty_percent[game_difficulty][7] / 100;
            if (upkeep == 0) upkeep = 1;
            needA -= upkeep;
            Remove_Unit(bestIdx, 0);
            unit_list[bestIdx].plane = 0;
        }
    }
    for (count = 0; needC > 0 && count < 200; count++) {
        best = 10000;
        bestIdx = -1;
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].unit_type < 0x9A) continue;
            if (unit_list[i].owner != player) continue;
            plane = unit_list[i].plane;
            terrain = square_landmass[plane][unit_list[i].y][unit_list[i].x];
            if (terrain > 0) {
                cost = FUN_98918(unit_list[i].unit_type) / 10;
                if (ai_landmass_surplus[plane][terrain] == 0) cost = cost * 2;
                if (cost < best) {
                    best = cost;
                    bestIdx = i;
                }
            }
        }
        if (bestIdx != -1) {
            upkeep = unit_types[unit_list[bestIdx].unit_type].upkeep * ai_difficulty_percent[game_difficulty][7] / 100;
            if (upkeep <= 0) upkeep = 1;
            needC -= upkeep;
            Remove_Unit(bestIdx, 0);
            unit_list[bestIdx].plane = 0;
        }
    }
}

int far FUN_E8AAE(int player)
{
    int i, j;
    int k;
    int plane;
    int x;
    int y;
    int curPlane;
    int c;

    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].enchantments[20] != 0)
            return 0;
    }
    plane = 1 - wizard_fortresses[player].plane;
    for (j = 0; j < ai_num_own_groups; j++) {
        curPlane = ai_own_groups[j].plane;
        if (curPlane == plane)
            continue;
        x = ai_own_groups[j].x;
        y = ai_own_groups[j].y;
        if (FUN_785E8(x, y, curPlane) != 1)
            continue;
        for (k = 0; k < 6; k++) {
            if (tower_sites[k].x == x && tower_sites[k].y == y) {
                for (i = 0; i < unit_count; i++) {
                    if (unit_list[i].x == x && unit_list[i].y == y)
                        unit_list[i].plane = plane;
                }
                ai_own_groups[j].plane = plane;
            }
        }
        for (c = 0; c < city_count; c++) {
            if (city_list[c].owner != player)
                continue;
            if (city_list[c].city_spells[20] == 0)
                continue;
            if (city_list[c].x == x && city_list[c].y == y) {
                for (i = 0; i < unit_count; i++) {
                    if (unit_list[i].x == x && unit_list[i].y == y)
                        unit_list[i].plane = plane;
                }
                ai_own_groups[j].plane = plane;
            }
        }
    }
}

void far FUN_E8CD7(void)
{
    int x, y, plane, region, dy, tx, ty, found;
    register int i, dx;
    for (i = 0; i < ai_num_own_groups; i++) {
        if (ai_own_groups[i].strength == -1) continue;
        if ((ai_own_groups[i].flags & 1u) == 0) continue;
        x = ai_own_groups[i].x;
        y = ai_own_groups[i].y;
        plane = ai_own_groups[i].plane;
        region = square_landmass[plane][y][x];
        tx = 0;
        ty = 0;
        found = 0;
        if (region == 0) continue;
        for (dy = -1; dy < 2; dy++) {
            for (dx = -1; dx < 2; dx++) {
                if ((dy != 0 || dx != 0) && dx + x < 60 && dy + y < 40 && dx + x >= 0 && dy + y >= 0 && Wrapped_Square_Is_Ocean_Or_Shore(dx + x, dy + y, plane) == 1) {
                    tx = x + dx;
                    ty = y + dy;
                    found = 1;
                }
            }
        }
        if (found == 1) AI_Group_Send_Transports(i, tx, ty);
    }
}

void far FUN_E8E27(int plane)
{
    int x, y, count, type, unit, ux, uy, j, found;
    register int i, k;
    for (i = 0; i < ai_num_groups; i++) {
        if (ai_group_types[i] < 3)
            continue;
        count = ai_group_sizes[i];
        for (k = 0; k < count; k++) {
            unit = ai_group_units[i][k];
            if (unit == -1)
                continue;
            type = unit_list[unit].unit_type;
            if ((unit_types[type].abilities & 0x20) || unit_types[type].construction > 0) {
                if (Find_Empty_Adjacent_Land_Square(ai_group_x[i], ai_group_y[i], ai_group_plane[i], &x, &y) == 1)
                    AI_Order_Go_To(unit, x, y, i, k);
            } else if (unit_types[type].abilities & 0x400) {
                ux = unit_list[unit].x;
                uy = unit_list[unit].y;
                found = 0;
                for (j = 0; j < 30 && found == 0; j++) {
                    if (magic_nodes[j].x == ux && magic_nodes[j].y == uy && magic_nodes[j].plane == plane)
                        found = 1;
                }
                if (!found) {
                    if (Find_Empty_Adjacent_Land_Square(ai_group_x[i], ai_group_y[i], ai_group_plane[i], &x, &y) == 1)
                        AI_Order_Go_To(unit, x, y, i, k);
                }
            }
        }
    }
}

void far FUN_E9006(void)
{
    int i, count;
    ai_num_strongest = 0;
    ai_num_water_crossers = 0;
    ai_strongest_min_strength = 10000;
    ai_water_crosser_min_strength = 10000;
    for (i = 0; i < ai_num_groups; i++) {
        count = ai_group_sizes[i];
        if (ai_group_types[i] == 4) {
            if (game_turn < 100 && count > 5)
                FUN_E90C2(i, count, count - 5);
        } else if (ai_group_types[i] == 3) {
            if (count > 5)
                FUN_E90C2(i, count, count - 5);
        } else if (ai_group_types[i] == 0 || (ai_group_types[i] == 1 && ai_group_units[i][0] != -1)) {
            FUN_E90C2(i, count, count);
        }
    }
}

void far FUN_E90C2(int a, int b, int max)
{
    int v, j, t, flag, slot, k, c, n;
    int idx[10], cost[10], val[10];
    register int si, di;
    n = 0;
    for (j = 0; j < b; j++) {
        v = ai_group_units[a][j];
        if (v == -1)
            continue;
        t = unit_list[v].unit_type;
        if (unit_types[t].construction == 0 && !(unit_types[t].abilities & 0x20) && !(unit_types[t].abilities & 0x400) &&
            unit_types[t].transport_capacity == 0) {
            idx[n] = j;
            val[n] = v;
            cost[n] = FUN_98918(t) / 10;
            n++;
        }
    }
    for (di = 0; di < n - 1; di++) {
        for (si = 0; si < n - 1; si++) {
            if (cost[si] < cost[si + 1]) {
                Swap_Ints(&cost[si], &cost[si + 1]);
                Swap_Ints(&idx[si], &idx[si + 1]);
                Swap_Ints(&val[si], &val[si + 1]);
            }
        }
    }
    if (max < n)
        n = max;
    for (k = 0; k < n; k++) {
        j = idx[k];
        v = val[k];
        c = cost[k];
        if (Unit_Is_Flying(v) || Unit_Can_Cross_Water(v))
            flag = 1;
        else
            flag = 0;
        if (ai_num_strongest < 9) {
            ai_strongest_slots[ai_num_strongest] = j;
            ai_strongest_groups[ai_num_strongest] = a;
            ai_strongest_strengths[ai_num_strongest] = c;
            ai_strongest_units[ai_num_strongest] = v;
            ai_num_strongest++;
            if (c < ai_strongest_min_strength)
                ai_strongest_min_strength = c;
        } else if (c > ai_strongest_min_strength) {
            slot = 0;
            for (di = 0; di < 9; di++)
                if (ai_strongest_strengths[di] == ai_strongest_min_strength)
                    slot = di;
            ai_strongest_slots[slot] = j;
            ai_strongest_groups[slot] = a;
            ai_strongest_strengths[slot] = c;
            ai_strongest_units[slot] = v;
            ai_strongest_min_strength = 10000;
            for (di = 0; di < 9; di++)
                if (ai_strongest_strengths[di] < ai_strongest_min_strength)
                    ai_strongest_min_strength = ai_strongest_strengths[di];
        }
        if (flag == 1) {
            if (ai_num_water_crossers < 9) {
                ai_water_crosser_slots[ai_num_water_crossers] = j;
                ai_water_crosser_groups[ai_num_water_crossers] = a;
                ai_water_crosser_strengths[ai_num_water_crossers] = c;
                ai_water_crosser_units[ai_num_water_crossers] = v;
                ai_num_water_crossers++;
                if (c < ai_water_crosser_min_strength)
                    ai_water_crosser_min_strength = FUN_98918(v) / 10;
            } else if (c > ai_water_crosser_min_strength) {
                slot = 0;
                for (di = 0; di < 9; di++)
                    if (ai_water_crosser_strengths[di] == ai_water_crosser_min_strength)
                        slot = di;
                ai_water_crosser_slots[slot] = j;
                ai_water_crosser_groups[slot] = a;
                ai_water_crosser_strengths[slot] = c;
                ai_water_crosser_units[slot] = v;
                ai_water_crosser_min_strength = 10000;
                for (di = 0; di < 9; di++)
                    if (ai_water_crosser_strengths[di] < ai_water_crosser_min_strength)
                        ai_water_crosser_min_strength = ai_water_crosser_strengths[di];
            }
        }
    }
    for (di = 0; di < ai_num_strongest - 1; di++) {
        for (si = 0; si < ai_num_strongest - 1; si++) {
            if (ai_strongest_strengths[si] < ai_strongest_strengths[si + 1]) {
                Swap_Ints(&ai_strongest_slots[si], &ai_strongest_slots[si + 1]);
                Swap_Ints(&ai_strongest_groups[si], &ai_strongest_groups[si + 1]);
                Swap_Ints(&ai_strongest_strengths[si], &ai_strongest_strengths[si + 1]);
                Swap_Ints(&ai_strongest_units[si], &ai_strongest_units[si + 1]);
            }
        }
    }
    for (di = 0; di < ai_num_water_crossers - 1; di++) {
        for (si = 0; si < ai_num_water_crossers - 1; si++) {
            if (ai_water_crosser_strengths[si] < ai_water_crosser_strengths[si + 1]) {
                Swap_Ints(&ai_water_crosser_slots[si], &ai_water_crosser_slots[si + 1]);
                Swap_Ints(&ai_water_crosser_groups[si], &ai_water_crosser_groups[si + 1]);
                Swap_Ints(&ai_water_crosser_strengths[si], &ai_water_crosser_strengths[si + 1]);
                Swap_Ints(&ai_water_crosser_units[si], &ai_water_crosser_units[si + 1]);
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
            if ((Other_Unit_Nearby(x, y, plane, 3, player) == 0 || game_turn < 100 || FUN_0FFA8(5) == 1) &&
                City_Site_Problem(x, y, plane) == 0 && FUN_0FFA8(5) <= chance) {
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
                FUN_C2746(tx, ty, extra, &n20, &n22, &n24, &n26, &n28, &n2A, &n2C, &n30, &n32,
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
                FUN_EA86D(unit, x, y, plane, player, i, j);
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

int far FUN_EA86D(int unit, int x, int y, int plane, int player, int i2, int j2)
{
    int found;
    int found2;
    int i;
    int xx;
    int fx;
    int fy;
    int land;
    int tx;
    int ty;
    int a;
    int b;
    int busy;
    int rx;
    int ry;
    register int ux;
    register int uy;

    land = square_landmass[plane][y][x];
    ux = unit_list[unit].x;
    uy = unit_list[unit].x;
    plane = unit_list[unit].plane;
    busy = 0;
    if (Unit_Is_Flying(unit) != 0 || Unit_Can_Cross_Water(unit) != 0)
        busy = 1;
    if ((&ai_new_landmass_arcanus)[plane][player] == 0)
        return 0;
    rx = (&ai_new_landmass_x_arcanus)[plane][player];
    ry = (&ai_new_landmass_y_arcanus)[plane][player];
    if (busy == 1) {
        AI_Order_Go_To(unit, rx, ry, i2, j2);
    } else {
        found = 0;
        for (uy = y - 1; uy < y + 2; uy++) {
            if (uy > 0 && uy < 40) {
                for (xx = x - 1; xx < x + 2; xx++) {
                    ux = xx;
                    if (ux < 0)
                        ux += 60;
                    if (ux >= 60)
                        ux -= 60;
                    if (FUN_ED75E(ux, uy, plane) != 0) {
                        found = 1;
                        tx = xx;
                        ty = uy;
                    }
                }
            }
        }
        if (found == 0) {
            AI_Nearest_Coastal_Square(x, y, plane, &tx, &ty);
            if (AI_Free_Land_Square_Near(tx, ty, plane, &tx, &ty) == 1)
                AI_Order_Go_To(unit, tx, ty, i2, j2);
        } else {
            found2 = 0;
            for (i = 0; i < ai_num_own_groups && found2 == 0; i++) {
                if (ai_own_groups[i].plane == plane) {
                    if (ai_own_groups[i].flags & 1) {
                        ux = ai_own_groups[i].x;
                        uy = ai_own_groups[i].y;
                        if (abs(x - ux) < 2 && abs(y - uy) < 2) {
                            found2 = 1;
                            fx = ux;
                            fy = uy;
                            a = ai_own_groups[i].transport_room;
                            b = 9 - ai_own_groups[i].num_units;
                        }
                    }
                }
            }
            if (found2 == 1) {
                AI_Order_Go_To(unit, fx, fy, i2, j2);
            } else if (ai_num_pickup_points < 15) {
                AI_Order_Wait(unit, i2, j2);
                ai_pickup_x[ai_num_pickup_points] = tx;
                ai_pickup_y[ai_num_pickup_points] = ty;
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
            d = Wrapped_Distance(landmass_square_x[p][k], landmass_square_y[p][k], x, y, 60) + FUN_0FFA8(5);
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
                d = Wrapped_Distance(sx, sy, x, y, 60) + FUN_0FFA8(20);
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
            d = Wrapped_Distance(coastal_square_x[p][k], coastal_square_y[p][k], cx, cy, 60) + FUN_0FFA8(5);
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

