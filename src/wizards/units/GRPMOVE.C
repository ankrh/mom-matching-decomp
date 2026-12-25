/* Moving groups on the overland map: selecting a group's units, sending them off or on along
   their orders, picking the next unit to move, the group's special actions (Build Road, Purify,
   Meld) and the Purify orders' progress at a turn's end. */
#include "GLOBALS.H"

/* Selects or deselects group unit index (its button clicked in the group window). A unit Done or
   out of Moves cannot be selected (returns 0, else no value); the first click on a newly selected
   group, unless on a unit with ORDER_CASTING, deselects the others; selecting drops the unit's orders. */
int far Toggle_Group_Unit(int index)
{
    int num_selected;
    int i;
    int can_select;
    int unit;

    unit = cur_group_units[index].unit;
    if (unit_list[unit].order == ORDER_DONE || unit_list[unit].moves < 1)
        return 0;
    if (group_newly_selected == 1 && num_cur_group_units > 1 && unit_list[unit].order != ORDER_CASTING) {
        num_selected = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1)
                num_selected++;
        }
        if (num_selected > 1) {
            for (i = 0; i < num_cur_group_units; i++)
                cur_group_units[i].selected = 0;
        }
    }
    group_newly_selected = 0;
    unit = cur_group_units[index].unit;
    if (cur_group_units[index].selected == 0) {
        if (unit_list[unit].order > ORDER_NONE) {
            if (unit_list[unit].moves > 0) {
                can_select = 1;
                if (can_select == 1) {  /* always 1 */
                    cur_group_units[index].selected = 1;
                    if (unit_list[unit].order == ORDER_GO_TO)
                        path_shown = 0;
                    unit_list[unit].order = ORDER_NONE;
                    unit_list[unit].finished = 0;
                    unit_list[unit].road_turns_left = NOT_BUILDING_ROAD;
                    if (unit_list[unit].moves < 1) {
                        cur_group_units[index].selected = 0;
                        unit_list[unit].finished = 1;
                    } else {
                        all_units_moved = 0;
                        Start_Group_Blink();
                    }
                }
            }
        } else {
            if (unit_list[unit].moves > 0)
                cur_group_units[index].selected = 1;
            else
                cur_group_units[index].selected = 0;
            unit_list[unit].order = ORDER_NONE;
        }
    } else {
        cur_group_units[index].selected = 0;
    }
    if (unit_list[unit].finished == 1)
        cur_group_units[index].selected = 0;
    Selected_Units_Moves();
    Update_Special_Action();
}

/* Moves the player's group toward square dest_x, dest_y (clicked on the map or a step by key), then
   reselects it where it stands and, once it is out of Moves, marks its units without orders Done
   and moves on to the next unit. Nothing moves into the map's top or bottom row; returns 0 then, else no value.
   Changed in CP 1.60 (W043FIX): when the group's moves run out, only its units with no moves left
   are marked Done, not all of them. */
int far Move_Group_To_Square(int dest_x, int dest_y, int player, int *view_x, int *view_y, int *plane)
{
    int unit, path_mode, moves_left, unit_x, unit_y, unused_unit_plane, num_units;
    int units[MAX_STACK_UNITS];
    int i;

    path_mode = PATH_CHEAPEST;
    if (dest_y == 0 || dest_y == MAP_HEIGHT - 1)
        return 0;
    List_Group_Units_To_Move(&num_units, units);
    cur_unit = units[0];
    if (restart_group_move == 1) {
        restart_group_move = 0;
        group_move_started = 0;
    }
    if (group_move_started == 0)
        Empty_Group_Move_Start_Hook();
    Move_Group_Toward(player, dest_x, dest_y, path_mode, view_x, view_y, *plane, num_units, units);
    unit = cur_unit;
    unit_x = unit_list[unit].x;
    unit_y = unit_list[unit].y;
    unused_unit_plane = unit_list[unit].plane;
    Empty_Player_Group_Hook(player);
    moves_left = Update_Group_Moves();
    Empty_Player_Group_Hook(player);
    Select_Group_At_Square(player, view_x, view_y, *plane, unit_x, unit_y);
    moves_left = Update_Group_Moves();
    if (moves_left < 1) {
        for (i = 0; i < num_units; i++) {
            if (unit_list[units[i]].order == ORDER_NONE) {
                unit_list[units[i]].finished = 1;
                unit_list[units[i]].order = ORDER_DONE;
            }
        }
        Advance_To_Next_Unit(player, view_x, view_y, plane);
    }
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*view_x, *view_y, *plane);
    Empty_Overland_Update_Hook();
    Start_Group_Blink();
}

/* Moves the units of lead_unit's group that are ordered (go to or move) to (dest_x, dest_y) on
   along their path, along the road when all build one; units left standing lose the order,
   the path left is cached for a computer wizard. *view_x, *view_y: map view; returns 1 if moved.
   Changed in CP 1.60 (W816OPT): the path left is no longer kept for the computer wizard's next
   turn. */
int far Continue_Group_Move(int player, int lead_unit, int dest_x, int dest_y, int *view_x, int *view_y, int plane)
{
    int unit, path_mode, num_units, moved, start_x, start_y, num_building_road;
    int units[MAX_STACK_UNITS];
    int i;

    List_Units_Ordered_To(&num_units, units, dest_x, dest_y, player, lead_unit);
    if (num_units < 1)
        return 0;
    num_building_road = 0;
    path_mode = PATH_CHEAPEST;
    for (i = 0; i < num_units; i++) {
        unit = units[i];
        if (unit_list[unit].road_turns_left != NOT_BUILDING_ROAD)
            num_building_road++;
    }
    if (num_building_road == num_units)
        path_mode = PATH_ROAD;
    start_x = unit_list[lead_unit].x;
    start_y = unit_list[lead_unit].y;
    moved = Move_Group_Toward(player, dest_x, dest_y, path_mode, view_x, view_y, plane, num_units, units);
    /* units that could not leave their square give up their orders */
    for (i = 0; i < num_units; i++) {
        if (unit_list[units[i]].x == start_x && unit_list[units[i]].y == start_y &&
            unit_list[units[i]].road_turns_left == NOT_BUILDING_ROAD &&
            (unit_list[units[i]].order == ORDER_GO_TO || unit_list[units[i]].order == ORDER_MOVE) &&
            unit_list[units[i]].finished == 0) {
            unit_list[units[i]].move_blocked = 1;
            unit_list[units[i]].order = ORDER_NONE;
            unit_list[units[i]].dest_x = 0;
            unit_list[units[i]].dest_y = 0;
        }
    }
    /* the first unit not building a road: free its cached path once it has arrived, else cache the rest */
    for (i = 0; i < num_units; i++) {
        if (unit_list[units[i]].owner != PLAYER_NONE && unit_list[units[i]].road_turns_left == NOT_BUILDING_ROAD) {
            if (unit_list[units[i]].order == ORDER_NONE) {
                Map_EMM_Data();
                Free_Cached_Path();
                break;
            } else {
                Map_EMM_Data();
                Cache_Group_Path(player, unit_list[units[i]].x, unit_list[units[i]].y, unit_list[units[i]].dest_x,
                    unit_list[units[i]].dest_y, plane, path_x, path_y, path_move_costs);
                break;
            }
        }
    }
    if (player == human_player) {
        Empty_Player_Group_Hook(player);
        Set_Unit_Draw_Priorities();
        Clear_Group_Draw_Priority();
        Fill_Map_View_Squares(*view_x, *view_y, plane);
        Start_Group_Blink();
    }
    return moved;
}

/* Moves on to the player's next unit to move (Select_Next_Unit) and centers the map view
   (*view_x, *view_y, *plane) on its group, first carrying each unit with a go-to order on
   along its path; when none is left, sets all_units_moved and redraws the map. */
void far Advance_To_Next_Unit(int player, int *view_x, int *view_y, int *plane)
{
    int unit, done, none_left, x, y, dest_x, dest_y, unused;

    unused = 0;
    none_left = 0;
    done = 0;
    Reset_Map_Draw();
    Empty_Player_Group_Hook(player);
    while (done == 0) {
        moving_on_go_to = 0;
        none_left = Select_Next_Unit(player, plane);
        if (none_left == 1) {
            all_units_moved = 1;
            path_shown = 0;
            done = 1;
        } else {
            unit = cur_unit;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            Select_Group_At_Square(player, view_x, view_y, *plane, x, y);
        }
        if (done == 0) {
            done = 1;
            switch (unit_list[cur_unit].order) {
            case ORDER_GO_TO:
                dest_x = unit_list[cur_unit].dest_x;
                dest_y = unit_list[cur_unit].dest_y;
                moving_on_go_to = 1;
                if (unit_list[cur_unit].x == dest_x && unit_list[cur_unit].y == dest_y &&
                    unit_list[cur_unit].road_turns_left == NOT_BUILDING_ROAD) {
                    unit_list[cur_unit].order = ORDER_NONE;  /* arrived */
                } else {
                    Allocate_Main_Screen_Minimap();
                    Continue_Group_Move(player, cur_unit, dest_x, dest_y, view_x, view_y, *plane);
                    Allocate_Main_Screen_Minimap();
                }
                done = 0;  /* look again for the next unit */
                break;
            }
        }
    }
    if (all_units_moved == 0) {
        unit = cur_unit;
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        Select_Group_At_Square(player, view_x, view_y, *plane, x, y);
    } else {
        num_cur_group_units = 0;
        Stop_Group_Blink();
        Fill_Map_View_Squares(*view_x, *view_y, *plane);
    }
    restart_group_move = 1;
}

/* Makes cur_unit the player's unfinished unit nearest map_focus_x/y on *plane_ptr (or in a tower),
   skipping those purifying (ORDER_PURIFY) and taking a waiting one (ORDER_WAIT) only when no other is
   left on that plane, which wakes them all; then tries the other plane. Sets *plane_ptr to the plane
   searched and map_focus_x/y to the unit's square; returns 1 if none is left. */
int far Select_Next_Unit(int player, int *plane_ptr)
{
    int done, none_left, distance, i, wait_distance, wait_unit, best_distance, best_unit, j,
        other_plane_tried, unused;
    register int unit;
    int plane;

    wait_distance = NO_DISTANCE;
    wait_unit = -1;
    best_distance = NO_DISTANCE;
    best_unit = -1;
    other_plane_tried = 0;
    plane = *plane_ptr;
    unused = -1;
    none_left = 0;
    done = 0;
    i = 0;
    while (done == 0) {
        unit = i;
        if (unit_list[unit].owner == player &&
            (unit_list[unit].plane == plane || unit_list[unit].in_tower == 1) &&
            unit_list[unit].owner != PLAYER_NONE && unit_list[unit].finished == 0) {
            distance = Wrapped_Distance(map_focus_x, map_focus_y, unit_list[unit].x, unit_list[unit].y, MAP_WIDTH);
            switch (unit_list[unit].order) {
            case ORDER_PURIFY: break;
            case ORDER_WAIT:
                if (wait_distance > distance) { wait_distance = distance; wait_unit = unit; }
                break;
            case ORDER_UNUSED_100: break;
            default:
                if (best_distance > distance) { best_distance = distance; best_unit = unit; }
                break;
            }
        }
        i++;
        if (i == unit_count) {
            if (best_unit == -1) {
                /* BUG: when the units left to move, other than those told to Wait, are on the
                   other plane, Wait keeps coming back to the waiting units on this one and never
                   moves on to them. With no best_unit on this plane, wait_unit is taken, and every
                   ORDER_WAIT cleared, before the other plane is searched. Fixed in CP 1.60 (W750FIX). */
                if (wait_unit == -1) {
                    if (other_plane_tried == 1) { done = 1; none_left = 1; }
                    else {
                        other_plane_tried = 1;
                        plane = (plane + 1) % 2;
                        wait_distance = NO_DISTANCE; wait_unit = -1; best_distance = NO_DISTANCE; best_unit = -1;
                        unused = -1; i = 0;
                    }
                } else {
                    if (plane == PLANE_BOTH) plane = PLANE_ARCANUS;
                    *plane_ptr = plane;
                    cur_unit = wait_unit;
                    done = 1;
                    map_focus_x = unit_list[cur_unit].x;
                    map_focus_y = unit_list[cur_unit].y;
                    for (j = 0; j < unit_count; j++)
                        if (unit_list[j].owner == player && unit_list[j].order == ORDER_WAIT)
                            unit_list[j].order = ORDER_NONE;
                }
            } else {
                done = 1;
                if (plane == PLANE_BOTH) plane = PLANE_ARCANUS;
                *plane_ptr = plane;
                cur_unit = best_unit;
                map_focus_x = unit_list[cur_unit].x;
                map_focus_y = unit_list[cur_unit].y;
            }
        }
    }
    return none_left;
}

/* Sets special_action to the one the group's selected units can take (Build Road, Create Outpost,
   Purify or Meld, the last offered winning), -1 for none. */
void far Update_Special_Action(void)
{
    int num_units;
    int units[MAX_STACK_UNITS];

    special_action = SPECIAL_ACTION_NONE;
    List_Selected_Group_Units(&num_units, units);
    Check_Build_Road_Action(num_units, units);
    Check_Create_Outpost_Action(num_units, units);
    Check_Purify_Action(num_units, units);
    Check_Meld_Action(num_units, units);
}

/* Lists the unit_list index of each selected unit of the group in units[] and stores how many in *count. */
void far List_Selected_Group_Units(int *count, int *units)
{
    int num_units;
    int i;

    num_units = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        if (cur_group_units[i].selected == 1) {
            units[num_units] = cur_group_units[i].unit;
            num_units++;
        }
    }
    *count = num_units;
}

/* Lists in units[] the group's units that move when it is sent off, and stores how many in
   *num_units: the selected ones not under a go to order; but if any of them is a transport, those
   transports, and, off a city, the units they carry (heroes ride free) and those that fly or swim
   along, or, when none needs carrying, every non-transport without a go to order, selected or not.
   Changed in CP 1.60 (W479FIX): a transport's group outside a city takes along all its other units,
   as if the transport's capacity had no limit, instead of only those it can carry and those that
   cross water themselves. */
void far List_Group_Units_To_Move(int *num_units, int *units)
{
    int count, num_transports, has_transport, num_need, capacity, need_idx, num_carried;
    int need_transport[MAX_STACK_UNITS];
    int group_units[MAX_STACK_UNITS];
    int i;

    has_transport = 0;
    capacity = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        if (cur_group_units[i].selected == 1 &&
            unit_list[cur_group_units[i].unit].order != ORDER_GO_TO &&
            unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity > 0) {
            has_transport = 1;
            capacity += unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity;
        }
    }
    if (has_transport == 1) {
        count = 0;
        num_transports = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1 &&
                unit_list[cur_group_units[i].unit].order != ORDER_GO_TO &&
                unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity > 0) {
                units[num_transports] = cur_group_units[i].unit;
                num_transports++;
            }
            group_units[count] = cur_group_units[i].unit;
            count++;
        }
        count = num_transports;
        if (Find_City_On_Square(unit_list[cur_group_units[0].unit].x, unit_list[cur_group_units[0].unit].y,
            unit_list[cur_group_units[0].unit].plane) == -1) {
            for (i = 0; i < MAX_STACK_UNITS; i++)
                need_transport[i] = -1;
            num_need = List_Units_Needing_Transport(num_cur_group_units, group_units, need_transport);
            if (num_need > 0) {
                count = num_transports;
                need_idx = 0;
                num_carried = 0;
                for (i = 0; i < num_cur_group_units; i++) {
                    if (need_transport[need_idx] == cur_group_units[i].unit &&
                        (num_carried < capacity || unit_list[cur_group_units[i].unit].unit_type <= UNIT_HERO_CHOSEN)) {
                        units[count] = cur_group_units[i].unit;
                        count++;
                        need_idx++;
                        if (unit_list[cur_group_units[i].unit].unit_type > UNIT_HERO_CHOSEN)  /* no hero */
                            num_carried++;
                    }
                }
                for (i = 0; i < num_cur_group_units; i++) {
                    if ((Items_Give_Flight(cur_group_units[i].unit) == 1 ||
                         Items_Give_Water_Walking(cur_group_units[i].unit) == 1 ||
                         Unit_Can_Swim(cur_group_units[i].unit) == 1 ||
                         Unit_Has_Wind_Walking(cur_group_units[i].unit) == 1 ||
                         Unit_Is_Flying(cur_group_units[i].unit) == 1) &&
                        unit_list[cur_group_units[i].unit].order != ORDER_GO_TO) {
                        units[count] = cur_group_units[i].unit;
                        count++;
                    }
                }
            } else if (count < num_cur_group_units) {
                for (i = 0; i < num_cur_group_units; i++) {
                    /* BUG: a ship can sail off and leave land units standing on the sea: those
                       under a go to order, when a Wind Walking unit aboard means that none needs
                       carrying. Fixed in CP 1.60 (W545FIX). */
                    if (unit_list[cur_group_units[i].unit].order != ORDER_GO_TO &&
                        unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity < 1) {
                        units[count] = cur_group_units[i].unit;
                        count++;
                    }
                }
            }
        }
    } else {
        count = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1 &&
                unit_list[cur_group_units[i].unit].order != ORDER_GO_TO) {
                units[count] = cur_group_units[i].unit;
                count++;
            }
        }
    }
    *num_units = count;
}

/* Lists in units[] the units of player's group with lead_unit that move on an order (go to or move)
   to (dest_x, dest_y), and stores how many in *num_units: those with Moves left and the same
   road_turns_left as lead_unit; but if a transport is so ordered, the ordered transports, and, off
   a city, the units they carry and those that fly or swim along, or, when none needs carrying,
   every non-transport of the group.
   Changed in CP 1.60 (W479FIX): a transport on a go-to or move order takes along every other unit
   of its stack, whatever its capacity.
   Changed in CP 1.60 (W565FEAT): a computer player's settlers and engineers on a go-to order whose
   destination another wizard's unit holds stop where they are. */
void far List_Units_Ordered_To(int *num_units, int *units, int dest_x, int dest_y, int player, int lead_unit)
{
    int count, num_transports, num_stack, x, y, plane, has_transport, num_need, capacity, need_idx,
        num_carried, unused, road_turns_left;
    int stack_units[MAX_STACK_UNITS];
    int need_transport[MAX_STACK_UNITS];
    int group_units[MAX_STACK_UNITS];
    register int i;
    int unit;

    x = unit_list[lead_unit].x;
    y = unit_list[lead_unit].y;
    plane = unit_list[lead_unit].plane;
    road_turns_left = unit_list[lead_unit].road_turns_left;
    num_stack = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == plane && unit_list[i].x == x && unit_list[i].y == y &&
            unit_list[i].owner == player) {
            stack_units[num_stack] = i;
            num_stack++;
        }
    }
    count = 0;
    has_transport = 0;
    capacity = 0;
    for (i = 0; i < num_stack; i++) {
        unit = stack_units[i];
        if ((unit_list[unit].order == ORDER_GO_TO || unit_list[unit].order == ORDER_MOVE) &&
            unit_list[unit].dest_x == dest_x && unit_list[unit].dest_y == dest_y &&
            unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
            has_transport = 1;
            capacity += unit_types[unit_list[unit].unit_type].transport_capacity;
        }
    }
    if (has_transport == 1) {
        count = 0;
        num_transports = 0;
        for (i = 0; i < num_stack; i++) {
            unit = stack_units[i];
            if ((unit_list[unit].order == ORDER_GO_TO || unit_list[unit].order == ORDER_MOVE) &&
                unit_list[unit].dest_x == dest_x && unit_list[unit].dest_y == dest_y &&
                unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                units[num_transports] = unit;
                num_transports++;
            }
            group_units[count] = unit;
            count++;
        }
        count = num_transports;
        if (Find_City_On_Square(x, y, plane) == -1) {
            for (i = 0; i < MAX_STACK_UNITS; i++) {
                need_transport[i] = -1;
            }
            num_need = List_Units_Needing_Transport(num_stack, group_units, need_transport);
            unused = 0;
            if (num_need > 0) {
                count = num_transports;
                need_idx = 0;
                num_carried = 0;
                for (i = 0; i < num_stack; i++) {
                    unit = stack_units[i];
                    /* BUG: ships under a go to order carry one unit more than they have room for, a
                       Trireme 3 instead of 2. The test is num_carried <= capacity, where
                       List_Group_Units_To_Move has <. Unlike there, heroes too stop at a full
                       load. */
                    if (need_transport[need_idx] == unit && num_carried <= capacity) {
                        units[count] = unit;
                        count++;
                        need_idx++;
                        if (unit_list[unit].unit_type > UNIT_HERO_CHOSEN) {  /* no hero */
                            num_carried++;
                        }
                    }
                }
                for (i = 0; i < num_stack; i++) {
                    if (Items_Give_Flight(stack_units[i]) == 1 || Items_Give_Water_Walking(stack_units[i]) == 1 ||
                        Unit_Can_Swim(stack_units[i]) == 1 || Unit_Has_Wind_Walking(stack_units[i]) == 1 ||
                        Unit_Is_Flying(stack_units[i]) == 1) {
                        units[count] = stack_units[i];
                        count++;
                    }
                }
            } else if (count < num_stack) {
                for (i = 0; i < num_stack; i++) {
                    if (unit_types[unit_list[stack_units[i]].unit_type].transport_capacity < 1) {
                        units[count] = stack_units[i];
                        count++;
                    }
                }
            }
        }
    } else {
        count = 0;
        for (i = 0; i < num_stack; i++) {
            unit = stack_units[i];
            if ((unit_list[unit].order == ORDER_GO_TO || unit_list[unit].order == ORDER_MOVE) &&
                unit_list[unit].dest_x == dest_x && unit_list[unit].dest_y == dest_y &&
                unit_list[unit].moves > 0 && unit_list[unit].road_turns_left == road_turns_left) {
                units[count] = unit;
                count++;
            }
        }
    }
    *num_units = count;
}

/* Offers Build Road when one of the count units has Construction and the first
   does not stand on a sailable square; returns 1 if so. */
int far Check_Build_Road_Action(int count, int *group_units)
{
    int unit, type, has_construction;
    register int *units = group_units;
    int i;

    if (Square_Is_Sailable(unit_list[units[0]].x, unit_list[units[0]].y, unit_list[units[0]].plane) == 1)
        return 0;
    has_construction = 0;
    for (i = 0; i < count && has_construction == 0; i++) {
        unit = units[i];
        type = unit_list[unit].unit_type;
        if (unit_types[type].construction > 0)
            has_construction = 1;
    }
    if (has_construction == 1) {
        special_action = SPECIAL_ACTION_BUILD_ROAD;
        return 1;
    }
    return 0;
}

/* Offers Purify when one of the count units has Purify and the first stands
   on Corruption on the plane shown; returns 1 if so. */
int far Check_Purify_Action(int count, int *group_units)
{
    int unit, type, has_purify, x, y;
    register int *units = group_units;
    int i;

    has_purify = 0;
    for (i = 0; i < count && has_purify == 0; i++) {
        unit = units[i];
        type = unit_list[unit].unit_type;
        if (unit_types[type].abilities & ABILITY_PURIFY)
            has_purify = 1;
    }
    if (has_purify == 1) {
        x = unit_list[units[0]].x;
        y = unit_list[units[0]].y;
        if ((square_flags[map_plane][y][x] & SQUARE_CORRUPTION) == SQUARE_CORRUPTION) {
            special_action = SPECIAL_ACTION_PURIFY;
            return 1;
        }
    }
    return 0;
}

/* Offers Meld when one of the count units has Meld With Node and the first
   stands on a node: one not its wizard's unless it is Warped, its wizard's own only for a Guardian
   Spirit and while no Guardian Spirit holds it; returns 1 if so. */
int far Check_Meld_Action(int count, int *group_units)
{
    int unit, type, owner, has_meld, node, has_guardian_spirit;
    register int *units;
    register int i;

    units = group_units;
    node = Find_Node_At(unit_list[units[0]].x, unit_list[units[0]].y, unit_list[units[0]].plane);
    owner = unit_list[units[0]].owner;
    has_meld = 0;
    has_guardian_spirit = 0;
    if (node != -1) {
        for (i = 0; i < count; i++) {
            unit = units[i];
            type = unit_list[unit].unit_type;
            if (unit_types[type].abilities & ABILITY_MELD_WITH_NODE) {
                if (unit_list[unit].unit_type == spell_data[SPELL_GUARDIAN_SPIRIT].effect.w) {
                    has_guardian_spirit = 1;
                    has_meld = 1;
                    break;
                } else {
                    has_meld = 1;
                }
            }
        }
        if (has_meld == 1) {
            if (magic_nodes[node].owner != owner) {
                if (magic_nodes[node].flags & NODE_WARPED)
                    return 0;
                else
                    special_action = SPECIAL_ACTION_MELD;
                return 1;
            } else {
                /* LATENT BUG: a Guardian Spirit on its own wizard's Warped node would be offered
                   Meld, but the button would do nothing. Only another owner's node is tested for
                   NODE_WARPED above, and Meld_Spirit_Of_Group melds no unit with a Warped node. But
                   the human's own node is never Warped: their Warp Node refuses their own nodes, the
                   computer's takes only nodes already Warped, and a Warped node melds to no one. */
                if (magic_nodes[node].flags & NODE_GUARDIAN_SPIRIT)
                    return 0;
                else if (has_guardian_spirit == 1) {
                    special_action = SPECIAL_ACTION_MELD;
                    return 1;
                } else
                    return 0;
            }
        }
    }
    return 0;
}

/* The Meld button: one of the selected units of the group melds with the node they stand on. */
void far Meld_Selected_Units(void)
{
    int num_units;
    int units[MAX_STACK_UNITS];

    List_Selected_Group_Units(&num_units, units);
    Meld_Spirit_Of_Group(num_units, units);
}

/* Melds one of the count group_units (a Guardian Spirit first, else the last with Meld With Node)
   with the node under the first, unless the node is Warped: an enemy node's Guardian Spirit is
   beaten on 25 in 100, else the spirit dies; a Guardian Spirit stays to hold the node as one.
   Returns 0 when no unit melds; otherwise falls off the end, and no caller uses the result. */
int far Meld_Spirit_Of_Group(int count, int *group_units)
{
    int i;
    int melder;
    int is_guardian_spirit;
    int owner;
    int node_owner;
    int melded;
    int roll;
    register int unit;
    int node;

    if (count < 1)
        return 0;
    unit = group_units[0];
    node = Find_Node_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    if (magic_nodes[node].flags & NODE_WARPED)
        return 0;
    owner = unit_list[unit].owner;
    node_owner = magic_nodes[node].owner;
    is_guardian_spirit = 0;
    melder = -1;
    for (i = 0; i < count; i++) {
        unit = group_units[i];
        if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_MELD_WITH_NODE) {
            if (unit_list[unit].unit_type == spell_data[SPELL_GUARDIAN_SPIRIT].effect.w) {
                melder = unit;
                is_guardian_spirit = 1;
                break;
            } else
                melder = unit;
        }
    }
    if (melder == -1)
        return 0;
    melded = 0;
    if (node_owner == PLAYER_NONE || node_owner == owner)
        melded = 1;
    else if (magic_nodes[node].flags & NODE_GUARDIAN_SPIRIT) {
        roll = Roll_Die(100);
        if (roll <= 25) {
            melded = 1;
            magic_nodes[node].flags = magic_nodes[node].flags ^ NODE_GUARDIAN_SPIRIT;
        } else if (owner == human_player)
            Show_Warning("The Guardian Spirit occupying this node kills your spirit.");
    } else
        melded = 1;
    if (melded == 1) {
        magic_nodes[node].owner = owner;
        if (is_guardian_spirit == 1)
            magic_nodes[node].flags = magic_nodes[node].flags | NODE_GUARDIAN_SPIRIT;
    }
    Remove_Unit(melder, REMOVE_DISMISSED);
}

/* At a turn's end advances the Purify orders: a unit without Purify loses its order;
   each group's purifiers add up their turns so far (dest_x) and count one more, and when the sum
   reaches 4 the square's Corruption ends and they are done. Under Time Stop only its caster's. */
void far Advance_Purify_Orders(void)
{
    int x;
    int y;
    int plane;
    int num_units;
    int purify_turns;
    int owner;
    int units[MAX_STACK_UNITS];
    register int i;
    int j;

    /* mark this turn's purifiers ORDER_PURIFIED, so that each group is counted once */
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == PLAYER_NONE)
            continue;
        j = 0;  /* here 1 when Time Stop holds the unit's wizard */
        if (time_stop_player > 0 && unit_list[i].owner + 1 != time_stop_player)
            j = 1;
        if (j == 0 && unit_list[i].order == ORDER_PURIFY) {
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_PURIFY)
                unit_list[i].order = ORDER_PURIFIED;
            else
                unit_list[i].order = ORDER_NONE;
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == PLAYER_NONE)
            continue;
        if (unit_list[i].order != ORDER_PURIFIED)
            continue;
        x = unit_list[i].x;
        y = unit_list[i].y;
        plane = unit_list[i].plane;
        owner = unit_list[i].owner;
        List_Owner_Units_At(x, y, plane, owner, &num_units, units);
        purify_turns = 0;
        for (j = 0; j < num_units; j++) {
            if (unit_list[units[j]].order == ORDER_PURIFIED) {
                purify_turns += unit_list[units[j]].dest_x;
                unit_list[units[j]].dest_x += 1;
                unit_list[units[j]].order = ORDER_PURIFY;
            }
        }
        if (purify_turns < 4)
            continue;
        Remove_Corruption(unit_list[units[0]].x, unit_list[units[0]].y, unit_list[units[0]].plane);
        for (j = 0; j < num_units; j++) {
            if (unit_list[units[j]].order == ORDER_PURIFY) {
                unit_list[units[j]].dest_x = 0;
                unit_list[units[j]].order = ORDER_NONE;
                unit_list[units[j]].finished = 1;
            }
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != PLAYER_NONE && unit_list[i].order == ORDER_PURIFIED)
            unit_list[i].order = ORDER_PURIFY;
    }
}

/* Returns 1 if human_player has a unit without a standing order (Patrol, Go To or Purify),
   0 if all of them have one; the turn then ends by itself only in the first case. */
int far Any_Unit_Without_Standing_Order(void)
{
    register int i;
    int count;

    count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == human_player && unit_list[i].order != ORDER_PATROL &&
            unit_list[i].order != ORDER_GO_TO && unit_list[i].order != ORDER_PURIFY)
            count++;
    }
    if (count > 0)
        return 1;
    else
        return 0;
}
