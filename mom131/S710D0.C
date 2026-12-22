#include "MOM.H"
int spell_ward_blocked; /* 1 when a city's Spell Ward barred the stack from entering */
int attack_from_y;
int attack_from_x;
char g_C5E2[10];
int attack_defender; /* the attacked unit, or the city's owner, or 5 for a lair */
int attack_lead_unit;
signed char path_move_costs[120]; /* per path step: halves of a move, or turns when building a road */
signed char path_y[120];
signed char path_x[186]; /* [180..184]: 1 where each of the five Spell Wards barred entry */

/*
 * Plans a path (path_x, path_y) for a player's stack of units to (x, y), moves it with Move_Group_Along_Path,
 * settles any encounter at the destination, charges each unit the path's move costs
 * (path_move_costs) and updates its orders; returns 1 if the stack moved, else 0.
 */
int far FUN_710D0(int player, int x, int y, int mode, int *px, int *py, int plane, int count,
                  int *units)
{
    int lead;
    int n;
    int ux;
    int uy;
    int tx;
    int ty;
    int idx;
    int flag;
    int found;
    int cnt;
    int keep;
    int cost;
    int uplane;
    int forced;
    int nmov;
    int last;
    int div;
    int stats[9];
    int list[9];
    int unit;
    int i;

    unit = units[0];
    ux = unit_list[unit].x;
    uy = unit_list[unit].y;
    uplane = unit_list[unit].plane;
    forced = 0;
    Stop_Group_Blink();
    Reset_Map_Draw();
    cnt = Listed_Units_Moves(units, count);
    if (cnt < 1) {
fail:
        Start_Group_Blink();
        return 0;
    }
    for (i = 0; i < 8; i++)
        stats[i] = 0;
    Get_Group_Move_Types(stats, units, count);
    nmov = List_Units_Needing_Transport(count, units, list);
    switch (mode) {
    case 0:
    case 3:
        n = Find_Group_Path(stats[0], stats[1], stats[2], stats[3], stats[4], stats[5], ux, uy, x, y,
                      plane, path_x, path_y, path_move_costs, 1, cnt, nmov, count, player);
        break;
    case 2:
        tx = unit_list[unit].road_from_x;
        ty = unit_list[unit].road_from_y;
        if (player == human_player)
            n = Get_Wrapped_Line_Path(tx, ty, x, y, path_x, path_y, 60);
        else
            n = Find_Road_Building_Path(tx, ty, x, y, plane, path_x, path_y);
        idx = -1;
        for (i = 0; i < n; i++) {
            if (path_x[i] == ux && path_y[i] == uy) {
                idx = i;
                break;
            }
        }
        if (idx != -1) {
            n = n - idx - 1;
            for (i = 0; i < n; i++) {
                path_x[i] = path_x[idx + i + 1];
                path_y[i] = path_y[idx + i + 1];
            }
        }
        div = 0;
        for (i = 0; i < count; i++) {
            unit = units[i];
            if (unit_types[unit_list[unit].unit_type].construction > 0) {
                div = div + unit_types[unit_list[unit].unit_type].construction;
                last = unit;
                if (Unit_Has_Endurance(unit) == 1) {
                    last = unit;
                    div++;
                }
            }
        }
        for (i = 0; i < n; i++) {
            path_move_costs[i] = Road_Building_Turns(path_x[i], path_y[i], plane);
            if (div > 0)
                path_move_costs[i] = path_move_costs[i] / div;
            if (path_move_costs[i] == 0)
                path_move_costs[i] = 1;
        }
        idx = 1;
        for (i = 0; i < count; i++) {
            if (unit_list[units[i]].road_turns_left > 0) {
                idx = 0;
                unit_list[units[i]].finished = 1;
                unit_list[units[i]].road_turns_left = unit_list[units[i]].road_turns_left - 1;
            } else if (n == 0) {
                idx = 0;
                unit_list[units[i]].road_turns_left = -1;
                unit_list[units[i]].order = 0;
                Build_Road(unit_list[units[i]].x, unit_list[units[i]].y, plane);
                Update_Landmass_Road_Connections(unit_list[units[i]].x, unit_list[units[i]].y, plane);
            } else {
                unit_list[units[i]].road_turns_left = path_move_costs[0];
                idx = 1;
            }
            if (idx == 1)
                n = 1;
            else
                n = 0;
        }
        break;
    }
    if (n < 1)
        goto fail;
    keep = 0;
    flag = 0;
    spell_ward_blocked = 0;
    Cut_Group_Path(player, path_x, path_y, plane, path_move_costs, cnt, &found, &flag, &n, &keep, units,
              count);
    cost = 0;
    for (i = 0; i < n; i++)
        cost = cost + path_move_costs[i];
    attack_from_y = n > 1 ? (attack_from_x = path_x[n - 2], path_y[n - 2]) : (attack_from_x = ux, uy);
    if (n > 0)
        Move_Group_Along_Path(player, plane, n, px, py, units, count);
    else {
        cost = 0;
        keep = 0;
    }
    if (spell_ward_blocked == 1 && player == human_player)
        Show_Spell_Ward_Warning();
    if (flag == 1 || forced == 1) {
        lead = unit;
        g_C044 = 0;
        attack_lead_unit = lead;
        attack_defender = found;
        if (combat_target_type == 5) {
            switch (FUN_62084(combat_target_idx, player)) {
            case 0:
                for (i = 0; i < count; i++) {
                    if (unit_list[units[i]].x == combat_x && unit_list[units[i]].y == combat_y) {
                        unit_list[units[i]].x = attack_from_x;
                        unit_list[units[i]].y = attack_from_y;
                    }
                }
                break;
            case 1:
                List_Owner_Units_At(combat_x, combat_y, combat_plane, player, &count, units);
                break;
            case 99:
                for (i = 0; i < count; i++) {
                    unit_list[units[i]].x = attack_from_x;
                    unit_list[units[i]].y = attack_from_y;
                }
                break;
            }
        } else if (FUN_72D60(player, found, count, units) == 1)
            List_Owner_Units_At(combat_x, combat_y, combat_plane, player, &count, units);
    }
    combat_x = -1;
    combat_y = -1;
    Enter_Or_Leave_Tower(count, units, plane);
    for (i = 0; i < count; i++) {
        unit = units[i];
        if (unit_list[unit].road_turns_left == 99)
            unit_list[unit].road_turns_left = -1;
        if (unit_list[unit].finished != 0)
            continue;
        if (unit_list[unit].order == 1)
            continue;
        unit_list[unit].moves = unit_list[unit].moves - cost;
        if (unit_list[unit].moves < 1) {
            unit_list[unit].finished = 1;
            unit_list[unit].moves = 0;
        }
        if (unit_list[unit].order == 3 && flag == 1 && unit_list[unit].owner == human_player) {
            unit_list[unit].order = 0;
            unit_list[unit].dest_x = 0;
            unit_list[unit].dest_y = 0;
            keep = 0;
        }
        if (keep == 1 && unit_list[unit].order != 0x10) {
            unit_list[unit].order = 3;
            unit_list[unit].dest_x = x;
            unit_list[unit].dest_y = y;
            unit_list[unit].finished = 1;
        }
        if (unit_list[unit].order == 3 && unit_list[unit].x == unit_list[unit].dest_x
            && unit_list[unit].y == unit_list[unit].dest_y) {
            if (unit_list[unit].road_turns_left == -1) {
                unit_list[unit].order = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
                if (unit_list[unit].moves > 0)
                    unit_list[unit].finished = 0;
            }
            keep = 0;
        }
        if (unit_list[unit].order == 3)
            unit_list[unit].finished = 1;
    }
    Patrol_Transported_Units(count, units);
    Start_Group_Blink();
    if (player == human_player)
        Update_Visible_Squares();
    return 1;
}
/*
 * Moves a player's group of num_units units along the first path_length squares of the path
 * (path_x, path_y), sliding its top unit across the map view (top left square *view_x, *view_y)
 * square by square when the human player can see it, exploring and making contacts on the way.
 */
void far Move_Group_Along_Path(int player, int plane, int path_length, int *view_x, int *view_y, int *units,
                   int num_units)
{
    int unit;
    int step_x;
    int step_y;
    int dest_x;
    int dest_y;
    int j;
    int cur_x;
    int cur_y;
    int screen_x;
    int screen_y;
    int next_x;
    int next_y;
    int builds_road;
    int scouting_range;
    int from_screen_x;
    int from_screen_y;
    int to_screen_x;
    int to_screen_y;
    int num_frames;
    int last_x;
    int last_y;
    int top_priority;
    int visible;
    int i;

    unit = units[0];
    visible = 0;
    if (player == human_player)
        visible = 1;
    /* a computer player's group is shown only with Enemy Moves on, when the human player sees a
       square of its path and not all its units are invisible */
    if (player != human_player && enemy_moves == 1) {
        for (i = 0; i < path_length && visible == 0; i++) {
            if (Square_Is_Visible(path_x[i], path_y[i], plane) == 1)
                visible = 1;
        }
        if (visible == 1) {
            dest_x = 0; /* reused, as the bytes need, to count invisible units */
            for (i = 0; i < num_units; i++) {
                if (Unit_Has_Invisibility(units[i]) == 1)
                    dest_x++;
            }
            if (dest_x == num_units)
                visible = 0;
        }
    }
    if (visible == 1) {
        Show_Square_In_Map_View(view_x, view_y, unit_list[unit].x, unit_list[unit].y, plane);
        map_view_x = *view_x;
        map_view_y = *view_y;
        Set_Unit_Draw_Priorities();
        Fill_Map_View_Squares(*view_x, *view_y, plane);
        Reset_Map_Draw();
        Build_Main_Screen_Minimap();
        Draw_Main_Screen(view_x, view_y, plane, *view_x, *view_y, player);
        Show_Back_Page();
        Copy_Shown_Page_To_Back_Page();
        Reset_Map_Draw();
    }
    /* the group's longest scouting range, at least 2 if a unit flies */
    scouting_range = 1;
    for (i = 0; i < num_units; i++) {
        if (unit_list[units[i]].scouting > scouting_range)
            scouting_range = unit_list[units[i]].scouting;
    }
    if (scouting_range < 2) {
        for (i = 0; i < num_units; i++) {
            if (Unit_Is_Flying(units[i]) == 1 || Unit_Has_Wind_Walking(units[i]) == 1
                || Items_Give_Wind_Walking(units[i]) == 1 || Items_Give_Flight(units[i]) == 1) {
                scouting_range = 2;
                break;
            }
        }
    }
    /* the unit drawn moving is the one with the highest draw priority; all are cleared */
    top_priority = unit_list[units[0]].draw_priority;
    j = 0;
    unit_list[units[0]].draw_priority = 0;
    for (i = 1; i < num_units; i++) {
        if (unit_list[units[i]].draw_priority > top_priority) {
            top_priority = unit_list[units[i]].draw_priority;
            j = i;
        }
        unit_list[units[i]].draw_priority = 0;
    }
    unit = units[j];
    cur_x = unit_list[unit].x;
    cur_y = unit_list[unit].y;
    dest_x = path_x[path_length - 1];
    dest_y = path_y[path_length - 1];
    for (i = 0; i < num_units; i++) {
        unit_list[units[i]].x = dest_x;
        unit_list[units[i]].y = dest_y;
    }
    builds_road = 0;
    if (unit_list[unit].road_turns_left != -1) {
        if (unit_list[unit].road_turns_left == 99)
            unit_list[unit].road_turns_left = -1;
        builds_road = 1;
    }
    Reset_Window();
    Set_Draw_To_Back_Page();
    if (visible == 1) {
        Hide_Active_Group();
        Fill_Map_View_Squares(*view_x, *view_y, plane);
    }
    last_x = cur_x;
    last_y = cur_y;
    if (builds_road == 1) {
        Build_Road(cur_x, cur_y, plane);
        Update_Landmass_Road_Connections(cur_x, cur_y, plane);
    }
    for (i = 0; i < path_length; i++) {
        next_x = path_x[i];
        next_y = path_y[i];
        /* step one square toward the next, east-west across the map's wrap where that is shorter;
           a frame moves the unit 4 pixels across or 3 down, a square being 20 by 18 */
        step_x = 0;
        if (next_x > cur_x) {
            if (cur_x == 0 && next_x == 59) {
                step_x = -4;
                cur_x--;
                if (cur_x < 0)
                    cur_x = 59;
            } else {
                step_x = 4;
                cur_x = cur_x + 1;
                if (cur_x >= 60)
                    cur_x = 0;
            }
        } else if (next_x < cur_x) {
            if (cur_x == 59 && next_x == 0) {
                step_x = 4;
                cur_x = cur_x + 1;
                if (cur_x >= 60)
                    cur_x = 0;
            } else {
                step_x = -4;
                cur_x--;
                if (cur_x < 0)
                    cur_x = 59;
            }
        }
        step_y = 0;
        if (next_y > cur_y) {
            step_y = 3;
            cur_y++;
        } else if (next_y < cur_y) {
            step_y = -3;
            cur_y--;
        }
        num_frames = 0;
        if (step_x == 0)
            num_frames = 6;
        if (step_y == 0)
            num_frames = 5;
        if (num_frames == 0) { /* a diagonal step takes two frames */
            if (step_y > 0)
                step_y = 9;
            else
                step_y = -9;
            if (step_x > 0)
                step_x = 10;
            else
                step_x = -10;
            num_frames = 2;
        }
        if (visible == 1) {
            if (Scroll_Map_View_At_Edge(view_x, view_y, cur_x, cur_y, 12, 10) == 1) {
                Reset_Map_Draw();
                if (player != human_player) {
                    map_view_x = *view_x;
                    map_view_y = *view_y;
                }
                Fill_Map_View_Squares(*view_x, *view_y, plane);
                screen_x = last_x;
                screen_y = last_y;
                Square_To_Map_View_Position(*view_x, *view_y, &screen_x, &screen_y);
                if (player == human_player)
                    Explore_Scouting_Range(cur_x, cur_y, plane, scouting_range);
            } else {
                screen_x = last_x;
                screen_y = last_y;
                Square_To_Map_View_Position(*view_x, *view_y, &screen_x, &screen_y);
            }
            from_screen_x = last_x;
            from_screen_y = last_y;
            Square_To_Map_View_Position(*view_x, *view_y, &from_screen_x, &from_screen_y);
            to_screen_x = next_x;
            to_screen_y = next_y;
            Square_To_Map_View_Position(*view_x, *view_y, &to_screen_x, &to_screen_y);
            Set_Window(0, 20, 239, 199);
            for (j = 0; j < num_frames; j++) {
                Set_Draw_To_Back_Page();
                screen_x = screen_x + step_x;
                screen_y = screen_y + step_y;
                if (j == 1 && player == human_player) {
                    Reset_Map_Draw();
                    Explore_Scouting_Range(cur_x, cur_y, plane, scouting_range);
                    Build_Main_Screen_Minimap();
                }
                Set_Window(0, 20, 239, 199);
                Scroll_And_Draw_Map_View(0, 20, 12, 10, view_x, view_y, plane, *view_x, *view_y, player);
                Set_Window(0, 20, 239, 199);
                Redraw_Map_Around_Square(from_screen_x, from_screen_y, plane, *view_x, *view_y);
                Redraw_Map_Around_Square(to_screen_x, to_screen_y, plane, *view_x, *view_y);
                Draw_Map_View_Cities(0, 20, 12, 10, *view_x, *view_y, plane);
                Set_Window(0, 20, 239, 199);
                Draw_Unit_With_Banner(screen_x, screen_y, unit, 2);
                Set_Window(0, 20, 239, 199);
                Draw_Unexplored_Squares(0, 20, 12, 10, *view_x, *view_y, plane);
                Show_Back_Page();
            }
        }
        Make_Contacts_In_Scouting_Range(player, cur_x, cur_y, plane, scouting_range);
        last_x = path_x[i];
        last_y = path_y[i];
    }
    Reset_Window();
    Reset_Map_Draw();
}
/* A player's units at (x, y, plane) see within scouting_range squares: each other wizard's unit
   or city seen makes the two computer wizards contacted, and each city seen (or within 3 squares)
   becomes known to the player. Returns the last other wizard's unit seen, or -1
   (0 if scouting_range is 0). */
int far Make_Contacts_In_Scouting_Range(int player, int x, int y, int plane, int scouting_range)
{
    int max_dist;
    int unit_seen;
    int dist;
    int i;

    max_dist = scouting_range; /* the copy gives the original's bytes */
    if (max_dist == 0)
        return 0;
    unit_seen = -1;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player)
            continue;
        if (unit_list[i].owner == -1)
            continue;
        if (unit_list[i].owner == 5) /* the neutral player */
            continue;
        if (unit_list[i].plane != plane && unit_list[i].in_tower != 1)
            continue;
        dist = Wrapped_Distance(x, y, unit_list[i].x, unit_list[i].y, 60);
        if (dist <= max_dist) {
            if (player != human_player && unit_list[i].owner != human_player) {
                wizard_records[player].contacted[unit_list[i].owner] = 1;
                wizard_records[unit_list[i].owner].contacted[player] = 1;
            }
            unit_seen = i;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player)
            continue;
        if (city_list[i].owner == 5)
            continue;
        if (city_list[i].plane != plane && city_list[i].plane != 2)
            continue;
        dist = Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, 60);
        if (dist > max_dist && dist > 3)
            continue;
        Far_Set_Bit(player, &city_list[i].known_to_wizards);
        if (player != human_player && city_list[i].owner != human_player) {
            wizard_records[player].contacted[city_list[i].owner] = 1;
            wizard_records[city_list[i].owner].contacted[player] = 1;
        }
    }
    return unit_seen;
}
/*
 * Marks on a path map's move costs the squares a player's group of group_size units moving from
 * (from_x, from_y) to (dest_x, dest_y) cannot enter (-1): the neutral player's units, those of a
 * wizard whose relations toward it are -40 or more or that outnumber it, own groups it would make
 * larger than 9, standing
 * lairs and other wizards' cities, all but the destination. An own group's square costs 2 when
 * own transports at a sea destination have room for its units (heroes and units that fly or swim
 * need none). num_to_carry, from List_Units_Needing_Transport, is unused.
 */
void far Block_Path_Map_Squares(char (far *move_cost)[60], int num_to_carry, int group_size, int plane,
                   int player, int dest_x, int dest_y, int from_x, int from_y)
{
    int j;
    int transport_room;
    int ux;
    int uy;
    int num_group;
    int num_at_dest;
    int num_carried;
    int group[9];
    int at_dest[9];
    int i;

    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane != plane)
            continue;
        if (unit_list[i].owner == -1)
            continue;
        ux = unit_list[i].x;
        uy = unit_list[i].y;
        if (unit_list[i].owner == 5) { /* the neutral player */
            /* here and below, the empty branches, not a negated test, give the original's bytes */
            if (player == 5) {
                if (unit_list[i].x == from_x && unit_list[i].y == from_y)
                    ;
                else
                    move_cost[uy][ux] = -1;
            } else {
                if (ux == dest_x && uy == dest_y)
                    ;
                else
                    move_cost[uy][ux] = -1;
            }
        } else if (unit_list[i].owner == player) {
            if (unit_list[i].x == from_x && unit_list[i].y == from_y
                && square_landmass[plane][dest_y][dest_x] == 0) {
                transport_room = 0;
                List_Owner_Units_At(dest_x, dest_y, plane, player, &num_at_dest, at_dest);
                for (j = 0; j < num_at_dest; j++)
                    transport_room += unit_types[unit_list[at_dest[j]].unit_type].transport_capacity;
                if (transport_room > 0) {
                    List_Owner_Units_At(ux, uy, plane, player, &num_group, group);
                    num_carried = num_group;
                    for (j = 0; j < num_group; j++) {
                        if (unit_list[group[j]].unit_type <= 0x22 /* a hero */
                            || Items_Give_Flight(group[j]) == 1
                            || Items_Give_Water_Walking(group[j]) == 1 || Unit_Can_Swim(group[j]) == 1
                            || Unit_Has_Wind_Walking(group[j]) == 1 || Unit_Is_Flying(group[j]) == 1)
                            num_carried--;
                    }
                    if (num_carried - 1 <= transport_room && num_carried <= 9)
                        move_cost[uy][ux] = 2;
                }
            } else {
                if (ux == from_x && uy == from_y)
                    num_group = 0;
                else
                    List_Owner_Units_At(ux, uy, plane, player, &num_group, group);
                if (num_group + group_size > 9)
                    move_cost[uy][ux] = -1;
                else if (square_landmass[plane][dest_y][dest_x] == 0) {
                    transport_room = 0;
                    List_Owner_Units_At(dest_x, dest_y, plane, player, &num_at_dest, at_dest);
                    for (j = 0; j < num_at_dest; j++)
                        transport_room += unit_types[unit_list[at_dest[j]].unit_type].transport_capacity;
                    if (transport_room > 0) {
                        num_carried = num_group;
                        for (j = 0; j < num_group; j++) {
                            if (unit_list[group[j]].unit_type <= 0x22 /* a hero */
                                || Items_Give_Flight(group[j]) == 1
                                || Items_Give_Water_Walking(group[j]) == 1 || Unit_Can_Swim(group[j]) == 1
                                || Unit_Has_Wind_Walking(group[j]) == 1 || Unit_Is_Flying(group[j]) == 1)
                                num_carried--;
                        }
                        if (num_carried - 1 <= transport_room && num_carried <= 9)
                            move_cost[uy][ux] = 2;
                    }
                }
            }
        } else {
            if (ux == dest_x && uy == dest_y)
                ;
            else if (move_cost[uy][ux] == -1)
                ;
            else {
                /* j > 2: the owner's relations toward the player are -40 or more */
                j = (wizard_records[unit_list[i].owner].relations[player] + 100) / 20;
                if (j > 2)
                    move_cost[uy][ux] = -1;
                else {
                    List_Owner_Units_At(ux, uy, plane, unit_list[i].owner, &num_group, group);
                    if (num_group > group_size)
                        move_cost[uy][ux] = -1;
                }
            }
        }
    }
    for (i = 0; i < 102; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1) {
            if (lair_sites[i].y == dest_y && lair_sites[i].x == dest_x)
                ;
            else
                move_cost[lair_sites[i].y][lair_sites[i].x] = -1;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane && city_list[i].owner != player) {
            if (city_list[i].y == dest_y && city_list[i].x == dest_x)
                ;
            else
                move_cost[city_list[i].y][city_list[i].x] = -1;
        }
    }
}
/*
 * Lists into need_transport the units of a group that cannot fly or cross water on their own and
 * returns their count; 0 if any unit has Wind Walking, which carries the whole group.
 */
int far List_Units_Needing_Transport(int num_units, int *units, int *need_transport)
{
    int num_need;
    int i;

    num_need = 0;
    for (i = 0; i < num_units; i++) {
        if (Unit_Has_Wind_Walking(units[i]) == 1 || Items_Give_Wind_Walking(units[i]) == 1)
            return 0;
        if (Unit_Is_Flying(units[i]) == 1 || Unit_Can_Cross_Water(units[i]) == 1
            || Items_Give_Flight(units[i]) == 1 || Items_Give_Water_Walking(units[i]) == 1)
            ;
        else {
            need_transport[num_need] = units[i];
            num_need++;
        }
    }
    return num_need;
}
/* After a stack moves: if a transport with moves left stands with it, every unit of the stack
   that is no transport goes on patrol, its turn over. Returns 0 if no unit has an owner, else
   nothing defined. */
int far Patrol_Transported_Units(int num_units, int *units)
{
    int has_transport;
    int num_stack;
    int x;
    int y;
    int plane;
    int player;
    int stack[9];
    int i;

    x = unit_list[units[0]].x;
    y = unit_list[units[0]].y;
    plane = unit_list[units[0]].plane;
    player = -1;
    /* reads one unit past the list, as the original does; the break, not a second loop
       condition, gives the original's bytes */
    for (i = 0; player == -1; i++) {
        if (i > num_units)
            break;
        player = unit_list[units[i]].owner;
    }
    if (player == -1)
        return 0;
    List_Owner_Units_At(x, y, plane, player, &num_stack, stack);
    has_transport = 0;
    for (i = 0; i < num_stack; i++) {
        if (unit_types[unit_list[stack[i]].unit_type].transport_capacity > 0
            && unit_list[stack[i]].moves > 0)
            has_transport = 1;
    }
    if (has_transport == 1) {
        for (i = 0; i < num_stack; i++) {
            if (unit_types[unit_list[stack[i]].unit_type].transport_capacity < 1) {
                unit_list[stack[i]].order = 1; /* patrol */
                unit_list[stack[i]].finished = 1;
            }
        }
    } else {
        /* a loop that does nothing, as the original's code does */
        for (i = 0; i < num_stack; i++) {
            if (unit_list[stack[i]].order == 1)
                ;
        }
    }
}

