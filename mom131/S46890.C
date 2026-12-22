/* * FUN_46890 toggles the selection (f_02) of cur_group_units entry `index`: refuses units in state 4 or with f_08 < 1, first clears every selection when group_newly_selected is set and several are selected, readies a newly selected unit (clearing its orders and redrawing via Start_Group_Blink), then refreshes with Selected_Units_Moves and FUN_473EA.
   * FUN_46AAC moves the selected units (FUN_4747F) to (x, y) with FUN_710D0 unless y is 0 or 0x27, recentres the map on the lead unit (FUN_485E9), and if Update_Group_Moves then returns less than 1 marks units without orders as done (f_07 = 1, f_0B = 4) and moves on to the next unit (FUN_46F75), then redraws.
   * FUN_46C43 moves a player's stack from (x, y) with FUN_710D0, clears the orders of units left standing at the start, reports the first unit's arrival or remaining path (Free_Cached_Path/Cache_Group_Path) and redraws the map for human_player.
   * FUN_46F75 repeatedly picks the player's next unit with Select_Next_Unit and centres on it, moving it along its pending path (FUN_46C43) while its order is 3, or clearing the order once it has arrived; when none is left it sets all_units_moved and redraws the map at the given position.
   * FUN_473EA resets special_action and runs four checks on the collected unit list.
   * List_Selected_Group_Units lists the selected units of the group and stores how many it found.
   * FUN_4747F lists the selected cur_group_units units, putting those whose type has unit_types f_14 > 0 first and adding others by List_Units_Needing_Transport's choice, ability checks (Unit_Is_Flying..Items_Give_Flight) or type, and stores the count.
   * FUN_47856 lists the units in a given unit's stack that stand at (x, y), with unit_types f_14 > 0 first when any do (adding others by List_Units_Needing_Transport's choice, ability checks or type), else same-owner ones with f_08 > 0, and stores the count.
   * Check_Purify_Action offers Purify (special_action 2) when a listed unit can purify and the first stands on Corruption.
   * FUN_47FD1 collects that list and passes it and its count to FUN_47FF7.
   * FUN_47FF7 has a listed unit with unit_types f_1E bit 0x400 take the magic_nodes node under the first unit (via Find_Node_At) unless its f_2E bit 0 is set: a node with no owner or the unit's owner is taken; one with a guardian (f_2E bit 1) is taken on a FUN_0FFA8(100) roll of 25 or less, clearing the guardian, else the player is told the spirit died; on taking, it sets owner f_03 and, for the spell_data[129] type, the guardian bit; then Remove_Unit(unit, 1) removes the spirit (0 if nothing qualifies).
   * Any_Unit_Without_Standing_Order checks whether any unit of human_player has an order other than patrol, go to or purify.
   * Select_Next_Unit makes cur_unit the player's next unit to move, the unfinished one nearest map_focus_x/y (waiting ones last), trying the other plane too; returns 1 when none is left.
   * Check_Build_Road_Action offers Build Road (special_action 0) when a listed unit has Construction and the first is not on a sailable square.
   * Check_Meld_Action offers Meld (special_action 9) when a listed unit has Meld With Node and the first stands on a node it can take, or guard with a Guardian Spirit.
   * Advance_Purify_Orders advances the Purify orders at a turn's end: each group's purifiers count a turn more (dest_x), and once their turns sum to 4 the square's Corruption ends (Remove_Corruption) and they are done. */
#include "MOM.H"
int far FUN_46890(int index)
{
    int count;
    int i;
    int flag;
    register int unit;

    unit = cur_group_units[index].unit;
    if (unit_list[unit].order == 4 || unit_list[unit].moves < 1)
        return 0;
    if (group_newly_selected == 1 && num_cur_group_units > 1 && unit_list[unit].order != 6) {
        count = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1)
                count++;
        }
        if (count > 1) {
            for (i = 0; i < num_cur_group_units; i++)
                cur_group_units[i].selected = 0;
        }
    }
    group_newly_selected = 0;
    unit = cur_group_units[index].unit;
    if (cur_group_units[index].selected == 0) {
        if (unit_list[unit].order > 0) {
            if (unit_list[unit].moves > 0) {
                flag = 1;
                if (flag == 1) {
                    cur_group_units[index].selected = 1;
                    if (unit_list[unit].order == 3)
                        path_shown = 0;
                    unit_list[unit].order = 0;
                    unit_list[unit].finished = 0;
                    unit_list[unit].road_turns_left = -1;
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
            unit_list[unit].order = 0;
        }
    } else {
        cur_group_units[index].selected = 0;
    }
    if (unit_list[unit].finished == 1)
        cur_group_units[index].selected = 0;
    Selected_Units_Moves();
    FUN_473EA();
}

int far FUN_46AAC(int x, int y, int player, int *px, int *py, register int *plane)
{
    int unit, mode, result, sx, sy, sp, count;
    int list[9];
    int i;

    mode = 0;
    if (y == 0 || y == 0x27)
        return 0;
    FUN_4747F(&count, list);
    cur_unit = list[0];
    if (g_C042 == 1) {
        g_C042 = 0;
        g_C044 = 0;
    }
    if (g_C044 == 0)
        FUN_44F2E();
    FUN_710D0(player, x, y, mode, px, py, *plane, count, list);
    unit = cur_unit;
    sx = unit_list[unit].x;
    sy = unit_list[unit].y;
    sp = unit_list[unit].plane;
    FUN_485E0(player);
    result = Update_Group_Moves();
    FUN_485E0(player);
    FUN_485E9(player, px, py, *plane, sx, sy);
    result = Update_Group_Moves();
    if (result < 1) {
        for (i = 0; i < count; i++) {
            if (unit_list[list[i]].order == 0) {
                unit_list[list[i]].finished = 1;
                unit_list[list[i]].order = 4;
            }
        }
        FUN_46F75(player, px, py, plane);
    }
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*px, *py, *plane);
    FUN_45798();
    Start_Group_Blink();
}

int far FUN_46C43(int player, int stack, int x, int y, int *px, int *py, int plane)
{
    int unit, mode, count, result, sx, sy, n;
    int list[9];
    register int i;

    FUN_47856(&count, list, x, y, player, stack);
    if (count < 1)
        return 0;
    n = 0;
    mode = 0;
    for (i = 0; i < count; i++) {
        unit = list[i];
        if (unit_list[unit].road_turns_left != -1)
            n++;
    }
    if (n == count)
        mode = 2;
    sx = unit_list[stack].x;
    sy = unit_list[stack].y;
    result = FUN_710D0(player, x, y, mode, px, py, plane, count, list);
    for (i = 0; i < count; i++) {
        if (unit_list[list[i]].x == sx && unit_list[list[i]].y == sy &&
            unit_list[list[i]].road_turns_left == -1 &&
            (unit_list[list[i]].order == 3 || unit_list[list[i]].order == 0x10) &&
            unit_list[list[i]].finished == 0) {
            unit_list[list[i]].f_10 = 1;
            unit_list[list[i]].order = 0;
            unit_list[list[i]].dest_x = 0;
            unit_list[list[i]].dest_y = 0;
        }
    }
    for (i = 0; i < count; i++) {
        if (unit_list[list[i]].owner != -1 && unit_list[list[i]].road_turns_left == -1) {
            if (unit_list[list[i]].order == 0) {
                Map_EMM_Data();
                Free_Cached_Path();
                break;
            } else {
                Map_EMM_Data();
                Cache_Group_Path(player, unit_list[list[i]].x, unit_list[list[i]].y,
                          unit_list[list[i]].dest_x, unit_list[list[i]].dest_y, plane,
                          path_x, path_y, path_move_costs);
                break;
            }
        }
    }
    if (player == human_player) {
        FUN_485E0(player);
        Set_Unit_Draw_Priorities();
        Clear_Group_Draw_Priority();
        Fill_Map_View_Squares(*px, *py, plane);
        Start_Group_Blink();
    }
    return result;
}

void far FUN_46F75(int player, int *px, int *py, int *plane)
{
    int unit, done, r, x, y, tx, ty, unused;

    unused = 0;
    r = 0;
    done = 0;
    Reset_Map_Draw();
    FUN_485E0(player);
    while (done == 0) {
        g_C064 = 0;
        r = Select_Next_Unit(player, plane);
        if (r == 1) {
            all_units_moved = 1;
            path_shown = 0;
            done = 1;
        } else {
            unit = cur_unit;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            FUN_485E9(player, px, py, *plane, x, y);
        }
        if (done == 0) {
            done = 1;
            switch (unit_list[cur_unit].order) {
            case 3:
                tx = unit_list[cur_unit].dest_x;
                ty = unit_list[cur_unit].dest_y;
                g_C064 = 1;
                if (unit_list[cur_unit].x == tx && unit_list[cur_unit].y == ty &&
                    unit_list[cur_unit].road_turns_left == -1) {
                    unit_list[cur_unit].order = 0;
                } else {
                    FUN_4A5E7();
                    FUN_46C43(player, cur_unit, tx, ty, px, py, *plane);
                    FUN_4A5E7();
                }
                done = 0;
                break;
            }
        }
    }
    if (all_units_moved == 0) {
        unit = cur_unit;
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        FUN_485E9(player, px, py, *plane, x, y);
    } else {
        num_cur_group_units = 0;
        Stop_Group_Blink();
        Fill_Map_View_Squares(*px, *py, *plane);
    }
    g_C042 = 1;
}

/* Makes cur_unit the player's unfinished unit nearest map_focus_x/y on *plane, skipping those
   purifying (8) or with order 100 and taking a waiting one (5) only when no other is left, which
   wakes them all; then tries the other plane. Sets *plane to the unit's; returns 1 if none is left. */
int far Select_Next_Unit(int player, int *plane_ptr)
{
    int done, none_left, distance, i, wait_distance, wait_unit, best_distance, best_unit, j,
        other_plane_tried, unused;
    register int unit;
    register int plane;
    wait_distance = 1000;
    wait_unit = -1;
    best_distance = 1000;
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
            unit_list[unit].owner != -1 && unit_list[unit].finished == 0) {
            distance = Wrapped_Distance(map_focus_x, map_focus_y, unit_list[unit].x, unit_list[unit].y, 60);
            switch (unit_list[unit].order) {
            case 8: break;   /* a break of its own, not shared with case 100: the bytes need both */
            case 5:
                if (wait_distance > distance) { wait_distance = distance; wait_unit = unit; }
                break;
            case 100: break;
            default:
                if (best_distance > distance) { best_distance = distance; best_unit = unit; }
                break;
            }
        }
        i++;
        if (i == unit_count) {
            if (best_unit == -1) {
                if (wait_unit == -1) {
                    if (other_plane_tried == 1) { done = 1; none_left = 1; }
                    else {
                        other_plane_tried = 1;
                        plane = (plane + 1) % 2;
                        wait_distance = 1000; wait_unit = -1; best_distance = 1000; best_unit = -1;
                        unused = -1; i = 0;
                    }
                } else {
                    if (plane == 2) plane = 0;
                    *plane_ptr = plane;
                    cur_unit = wait_unit;
                    done = 1;
                    map_focus_x = unit_list[cur_unit].x;
                    map_focus_y = unit_list[cur_unit].y;
                    for (j = 0; j < unit_count; j++)
                        if (unit_list[j].owner == player && unit_list[j].order == 5)
                            unit_list[j].order = 0;
                }
            } else {
                done = 1;
                if (plane == 2) plane = 0;
                *plane_ptr = plane;
                cur_unit = best_unit;
                map_focus_x = unit_list[cur_unit].x;
                map_focus_y = unit_list[cur_unit].y;
            }
        }
    }
    return none_left;
}

void far FUN_473EA(void)
{
    int count;
    int list[9];

    special_action = -1;
    List_Selected_Group_Units(&count, list);
    Check_Build_Road_Action(count, list);
    Check_Create_Outpost_Action(count, list);
    Check_Purify_Action(count, list);
    Check_Meld_Action(count, list);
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

void far FUN_4747F(int *count, int *list)
{
    int n, m, found, r, total, k, c;
    int out[9];
    int all[9];
    register int i;

    found = 0;
    total = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        if (cur_group_units[i].selected == 1 &&
            unit_list[cur_group_units[i].unit].order != 3 &&
            unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity > 0) {
            found = 1;
            total += unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity;
        }
    }
    if (found == 1) {
        n = 0;
        m = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1 &&
                unit_list[cur_group_units[i].unit].order != 3 &&
                unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity > 0) {
                list[m] = cur_group_units[i].unit;
                m++;
            }
            all[n] = cur_group_units[i].unit;
            n++;
        }
        n = m;
        if (Find_City_On_Square(unit_list[cur_group_units[0].unit].x, unit_list[cur_group_units[0].unit].y, unit_list[cur_group_units[0].unit].plane) == -1) {
            for (i = 0; i < 9; i++)
                out[i] = -1;
            r = List_Units_Needing_Transport(num_cur_group_units, all, out);
            if (r > 0) {
                n = m;
                k = 0;
                c = 0;
                for (i = 0; i < num_cur_group_units; i++) {
                    if (out[k] == cur_group_units[i].unit) {
                        if (c < total || unit_list[cur_group_units[i].unit].unit_type <= 0x22) {
                            list[n] = cur_group_units[i].unit;
                            n++;
                            k++;
                            if (unit_list[cur_group_units[i].unit].unit_type > 0x22)
                                c++;
                        }
                    }
                }
                for (i = 0; i < num_cur_group_units; i++) {
                    if ((Items_Give_Flight(cur_group_units[i].unit) == 1 ||
                         Items_Give_Water_Walking(cur_group_units[i].unit) == 1 ||
                         Unit_Can_Swim(cur_group_units[i].unit) == 1 ||
                         Unit_Has_Wind_Walking(cur_group_units[i].unit) == 1 ||
                         Unit_Is_Flying(cur_group_units[i].unit) == 1) &&
                        unit_list[cur_group_units[i].unit].order != 3) {
                        list[n] = cur_group_units[i].unit;
                        n++;
                    }
                }
            } else if (n < num_cur_group_units) {
                for (i = 0; i < num_cur_group_units; i++) {
                    if (unit_list[cur_group_units[i].unit].order != 3 &&
                        unit_types[unit_list[cur_group_units[i].unit].unit_type].transport_capacity < 1) {
                        list[n] = cur_group_units[i].unit;
                        n++;
                    }
                }
            }
        }
    } else {
        n = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1 &&
                unit_list[cur_group_units[i].unit].order != 3) {
                list[n] = cur_group_units[i].unit;
                n++;
            }
        }
    }
    *count = n;
}

void far FUN_47856(int *countOut, int *list, int x, int y, int plane, int stack)
{
    int n, m, cnt, wx, wy, wp, flag, r, total, k, j, unused, owner;
    int units[9];
    int order[9];
    int all[9];
    register int i;
    register int unit;

    wx = unit_list[stack].x;
    wy = unit_list[stack].y;
    wp = unit_list[stack].plane;
    owner = unit_list[stack].road_turns_left;
    cnt = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == wp && unit_list[i].x == wx && unit_list[i].y == wy &&
            unit_list[i].owner == plane) {
            units[cnt] = i;
            cnt++;
        }
    }
    n = 0;
    flag = 0;
    total = 0;
    for (i = 0; i < cnt; i++) {
        unit = units[i];
        if ((unit_list[unit].order == 3 || unit_list[unit].order == 0x10) &&
            unit_list[unit].dest_x == x && unit_list[unit].dest_y == y &&
            unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
            flag = 1;
            total += unit_types[unit_list[unit].unit_type].transport_capacity;
        }
    }
    if (flag == 1) {
        n = 0;
        m = 0;
        for (i = 0; i < cnt; i++) {
            unit = units[i];
            if ((unit_list[unit].order == 3 || unit_list[unit].order == 0x10) &&
                unit_list[unit].dest_x == x && unit_list[unit].dest_y == y &&
                unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                list[m] = unit;
                m++;
            }
            all[n] = unit;
            n++;
        }
        n = m;
        if (Find_City_On_Square(wx, wy, wp) == -1) {
            for (i = 0; i < 9; i++) {
                order[i] = -1;
            }
            r = List_Units_Needing_Transport(cnt, all, order);
            unused = 0;
            if (r > 0) {
                n = m;
                k = 0;
                j = 0;
                for (i = 0; i < cnt; i++) {
                    unit = units[i];
                    if (order[k] == unit && j <= total) {
                        list[n] = unit;
                        n++;
                        k++;
                        if (unit_list[unit].unit_type > 0x22) {
                            j++;
                        }
                    }
                }
                for (i = 0; i < cnt; i++) {
                    if (Items_Give_Flight(units[i]) == 1 || Items_Give_Water_Walking(units[i]) == 1 ||
                        Unit_Can_Swim(units[i]) == 1 || Unit_Has_Wind_Walking(units[i]) == 1 ||
                        Unit_Is_Flying(units[i]) == 1) {
                        list[n] = units[i];
                        n++;
                    }
                }
            } else if (n < cnt) {
                for (i = 0; i < cnt; i++) {
                    if (unit_types[unit_list[units[i]].unit_type].transport_capacity < 1) {
                        list[n] = units[i];
                        n++;
                    }
                }
            }
        }
    } else {
        n = 0;
        for (i = 0; i < cnt; i++) {
            unit = units[i];
            if ((unit_list[unit].order == 3 || unit_list[unit].order == 0x10) &&
                unit_list[unit].dest_x == x && unit_list[unit].dest_y == y &&
                unit_list[unit].moves > 0 && unit_list[unit].road_turns_left == owner) {
                list[n] = unit;
                n++;
            }
        }
    }
    *countOut = n;
}

/* Offers Build Road (special_action 0) when one of the count units has Construction and the first
   does not stand on a sailable square; returns 1 if so. */
int far Check_Build_Road_Action(int count, int *group_units)
{
    int unit, type, has_construction;
    register int *units = group_units;
    register int i;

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
        special_action = 0;
        return 1;
    }
    return 0;
}

/* Offers Purify (special_action 2) when one of the count units has the Purify ability (0x4000)
   and the first stands on Corruption (square flag 0x20) on the plane shown; returns 1 if so. */
int far Check_Purify_Action(int count, int *group_units)
{
    int unit, type, has_purify, x, y;
    register int *units = group_units;
    register int i;

    has_purify = 0;
    for (i = 0; i < count && has_purify == 0; i++) {
        unit = units[i];
        type = unit_list[unit].unit_type;
        if (unit_types[type].abilities & 0x4000)
            has_purify = 1;
    }
    if (has_purify == 1) {
        x = unit_list[units[0]].x;
        y = unit_list[units[0]].y;
        if (((unsigned char)square_flags[map_plane][y][x] & 0x20) == 0x20) {
            special_action = 2;
            return 1;
        }
    }
    return 0;
}

/* Offers Meld (special_action 9) when one of the count units has Meld With Node (0x400) and the
   first stands on a node: one not its wizard's unless its f_2E bit 0 is set, its wizard's own only for
   a Guardian Spirit (spell_data[129]'s unit) and while it has none (f_2E bit 1); returns 1 if so. */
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
            if (unit_types[type].abilities & 0x400) {
                if (unit_list[unit].unit_type == spell_data[129].f_20.w) {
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
                if (magic_nodes[node].f_2E & 1)
                    return 0;
                else    /* the else, needless after a return, is needed for the bytes */
                    special_action = 9;
                return 1;
            } else {
                if (magic_nodes[node].f_2E & 2)
                    return 0;
                else if (has_guardian_spirit == 1) {
                    special_action = 9;
                    return 1;
                } else
                    return 0;
            }
        }
    }
    return 0;
}

void far FUN_47FD1(void)
{
    int count;
    int list[9];

    List_Selected_Group_Units(&count, list);
    FUN_47FF7(count, list);
}

int far FUN_47FF7(int count, int *list)
{
    int i;
    int chosen;
    int found;
    int owner;
    int tileOwner;
    int ok;
    int roll;
    register int unit;
    register int node;

    if (count < 1)
        return 0;
    unit = list[0];
    node = Find_Node_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    if (magic_nodes[node].f_2E & 1)
        return 0;
    owner = unit_list[unit].owner;
    tileOwner = magic_nodes[node].owner;
    found = 0;
    chosen = -1;
    for (i = 0; i < count; i++) {
        unit = list[i];
        if (unit_types[unit_list[unit].unit_type].abilities & 0x400) {
            if (unit_list[unit].unit_type == spell_data[129].f_20.w) {
                chosen = unit;
                found = 1;
                break;
            } else
                chosen = unit;
        }
    }
    if (chosen == -1)
        return 0;
    ok = 0;
    if (tileOwner == -1 || tileOwner == owner)
        ok = 1;
    else if (magic_nodes[node].f_2E & 2) {
        roll = FUN_0FFA8(100);
        if (roll <= 25) {
            ok = 1;
            magic_nodes[node].f_2E = magic_nodes[node].f_2E ^ 2;
        } else if (owner == human_player)
            FUN_CF636("The Guardian Spirit occupying this node kills your spirit.");
    } else
        ok = 1;
    if (ok == 1) {
        magic_nodes[node].owner = owner;
        if (found == 1)
            magic_nodes[node].f_2E = magic_nodes[node].f_2E | 2;
    }
    Remove_Unit(chosen, 1);
}

/* At a turn's end advances the Purify orders (8): a unit without Purify (0x4000) loses its order;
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
    int units[9];
    register int i;
    register int j;

    /* mark this turn's purifiers 0x6F, so that each group is counted once */
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == -1)
            continue;
        j = 0;  /* here 1 when Time Stop holds the unit's wizard */
        if (time_stop_player > 0 && unit_list[i].owner + 1 != time_stop_player)
            j = 1;
        if (j == 0 && unit_list[i].order == 8) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x4000)
                unit_list[i].order = 0x6F;
            else
                unit_list[i].order = 0;
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == -1)
            continue;
        if (unit_list[i].order != 0x6F)
            continue;
        x = unit_list[i].x;
        y = unit_list[i].y;
        plane = unit_list[i].plane;
        owner = unit_list[i].owner;
        List_Owner_Units_At(x, y, plane, owner, &num_units, units);
        purify_turns = 0;
        for (j = 0; j < num_units; j++) {
            if (unit_list[units[j]].order == 0x6F) {
                purify_turns += unit_list[units[j]].dest_x;
                unit_list[units[j]].dest_x = unit_list[units[j]].dest_x + 1;  /* not ++: the bytes */
                unit_list[units[j]].order = 8;
            }
        }
        if (purify_turns < 4)
            continue;
        Remove_Corruption(unit_list[units[0]].x, unit_list[units[0]].y, unit_list[units[0]].plane);
        for (j = 0; j < num_units; j++) {
            if (unit_list[units[j]].order == 8) {
                unit_list[units[j]].dest_x = 0;
                unit_list[units[j]].order = 0;
                unit_list[units[j]].finished = 1;
            }
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != -1 && unit_list[i].order == 0x6F)
            unit_list[i].order = 8;
    }
}

/* Returns 1 if human_player has a unit without a standing order (patrol 1, go to 3 or purify 8),
   0 if all of them have one; the turn then ends by itself only in the first case. */
int far Any_Unit_Without_Standing_Order(void)
{
    register int i;
    register int count;

    count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == human_player && unit_list[i].order != 1 &&
            unit_list[i].order != 3 && unit_list[i].order != 8)
            count++;
    }
    if (count > 0)  /* not "return count > 0", nor without the else: the bytes need both returns */
        return 1;
    else
        return 0;
}

