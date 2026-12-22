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
 * Plans a path (path_x, path_y) for a player's stack of units to (x, y), moves it with FUN_719EF,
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
    nmov = FUN_72A63(count, units, list);
    switch (mode) {
    case 0:
    case 3:
        n = FUN_CE51E(stats[0], stats[1], stats[2], stats[3], stats[4], stats[5], ux, uy, x, y,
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
                FUN_BFB90(unit_list[units[i]].x, unit_list[units[i]].y, plane);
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
        FUN_719EF(player, plane, n, px, py, units, count);
    else {
        cost = 0;
        keep = 0;
    }
    if (spell_ward_blocked == 1 && player == human_player)
        FUN_7433F();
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
 * Moves a player's stack of units along a path (path_x, path_y), animating each step on the map
 * when it can be seen and calling Make_Contacts_In_Scouting_Range for contacts at each square.
 */
void far FUN_719EF(int player, int plane, int n, int *px, int *py, int *units, int count)
{
    int unit;
    int dx;
    int dy;
    int k;
    int ny;
    int j;
    int cx;
    int cy;
    int sx;
    int sy;
    int tx;
    int ty;
    int fixed;
    int moves;
    int ox;
    int oy;
    int qx;
    int qy;
    int steps;
    int lx;
    int ly;
    int best;
    int visible;
    int i;

    unit = units[0];
    visible = 0;
    if (player == human_player)
        visible = 1;
    if (player != human_player && enemy_moves == 1) {
        for (i = 0; i < n && visible == 0; i++) {
            if (Square_Is_Visible(path_x[i], path_y[i], plane) == 1)
                visible = 1;
        }
        if (visible == 1) {
            k = 0;
            for (i = 0; i < count; i++) {
                if (Unit_Has_Invisibility(units[i]) == 1)
                    k++;
            }
            if (k == count)
                visible = 0;
        }
    }
    if (visible == 1) {
        FUN_489B8(px, py, unit_list[unit].x, unit_list[unit].y, plane);
        map_view_x = *px;
        map_view_y = *py;
        Set_Unit_Draw_Priorities();
        Fill_Map_View_Squares(*px, *py, plane);
        Reset_Map_Draw();
        FUN_4A5FE();
        FUN_4948F(px, py, plane, *px, *py, player);
        FUN_06DC3();
        Copy_Shown_Page_To_Back_Page();
        Reset_Map_Draw();
    }
    moves = 1;
    for (i = 0; i < count; i++) {
        if (unit_list[units[i]].scouting > moves)
            moves = unit_list[units[i]].scouting;
    }
    if (moves < 2) {
        for (i = 0; i < count; i++) {
            if (Unit_Is_Flying(units[i]) == 1 || Unit_Has_Wind_Walking(units[i]) == 1
                || Items_Give_Wind_Walking(units[i]) == 1 || Items_Give_Flight(units[i]) == 1) {
                moves = 2;
                break;
            }
        }
    }
    best = unit_list[units[0]].draw_priority;
    j = 0;
    unit_list[units[0]].draw_priority = 0;
    for (i = 1; i < count; i++) {
        if (unit_list[units[i]].draw_priority > best) {
            best = unit_list[units[i]].draw_priority;
            j = i;
        }
        unit_list[units[i]].draw_priority = 0;
    }
    unit = units[j];
    cx = unit_list[unit].x;
    cy = unit_list[unit].y;
    k = path_x[n - 1];
    ny = path_y[n - 1];
    for (i = 0; i < count; i++) {
        unit_list[units[i]].x = k;
        unit_list[units[i]].y = ny;
    }
    fixed = 0;
    if (unit_list[unit].road_turns_left != -1) {
        if (unit_list[unit].road_turns_left == 99)
            unit_list[unit].road_turns_left = -1;
        fixed = 1;
    }
    Reset_Window();
    Set_Draw_To_Back_Page();
    if (visible == 1) {
        Hide_Active_Group();
        Fill_Map_View_Squares(*px, *py, plane);
    }
    lx = cx;
    ly = cy;
    if (fixed == 1) {
        FUN_BFB90(cx, cy, plane);
        Update_Landmass_Road_Connections(cx, cy, plane);
    }
    for (i = 0; i < n; i++) {
        tx = path_x[i];
        ty = path_y[i];
        dx = 0;
        if (tx > cx) {
            if (cx == 0 && tx == 59) {
                dx = -4;
                cx--;
                if (cx < 0)
                    cx = 59;
            } else {
                dx = 4;
                cx = cx + 1;
                if (cx >= 60)
                    cx = 0;
            }
        } else if (tx < cx) {
            if (cx == 59 && tx == 0) {
                dx = 4;
                cx = cx + 1;
                if (cx >= 60)
                    cx = 0;
            } else {
                dx = -4;
                cx--;
                if (cx < 0)
                    cx = 59;
            }
        }
        dy = 0;
        if (ty > cy) {
            dy = 3;
            cy++;
        } else if (ty < cy) {
            dy = -3;
            cy--;
        }
        steps = 0;
        if (dx == 0)
            steps = 6;
        if (dy == 0)
            steps = 5;
        if (steps == 0) {
            if (dy > 0)
                dy = 9;
            else
                dy = -9;
            if (dx > 0)
                dx = 10;
            else
                dx = -10;
            steps = 2;
        }
        if (visible == 1) {
            if (Scroll_Map_View_At_Edge(px, py, cx, cy, 12, 10) == 1) {
                Reset_Map_Draw();
                if (player != human_player) {
                    map_view_x = *px;
                    map_view_y = *py;
                }
                Fill_Map_View_Squares(*px, *py, plane);
                sx = lx;
                sy = ly;
                Square_To_Map_View_Position(*px, *py, &sx, &sy);
                if (player == human_player)
                    Explore_Scouting_Range(cx, cy, plane, moves);
            } else {
                sx = lx;
                sy = ly;
                Square_To_Map_View_Position(*px, *py, &sx, &sy);
            }
            ox = lx;
            oy = ly;
            Square_To_Map_View_Position(*px, *py, &ox, &oy);
            qx = tx;
            qy = ty;
            Square_To_Map_View_Position(*px, *py, &qx, &qy);
            Set_Window(0, 20, 239, 199);
            for (j = 0; j < steps; j++) {
                Set_Draw_To_Back_Page();
                sx = sx + dx;
                sy = sy + dy;
                if (j == 1 && player == human_player) {
                    Reset_Map_Draw();
                    Explore_Scouting_Range(cx, cy, plane, moves);
                    FUN_4A5FE();
                }
                Set_Window(0, 20, 239, 199);
                FUN_4D7A0(0, 20, 12, 10, px, py, plane, *px, *py, player);
                Set_Window(0, 20, 239, 199);
                FUN_4E247(ox, oy, plane, *px, *py);
                FUN_4E247(qx, qy, plane, *px, *py);
                FUN_4E759(0, 20, 12, 10, *px, *py, plane);
                Set_Window(0, 20, 239, 199);
                FUN_498CB(sx, sy, unit, 2);
                Set_Window(0, 20, 239, 199);
                FUN_4E66F(0, 20, 12, 10, *px, *py, plane);
                FUN_06DC3();
            }
        }
        Make_Contacts_In_Scouting_Range(player, cx, cy, plane, moves);
        lx = path_x[i];
        ly = path_y[i];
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
 * Marks squares of a 60-wide plane map as blocked (-1) where other players' units, too-large own
 * stacks, lair_sites sites or other players' cities stand, and as 2 where an own stack may join.
 */
void far FUN_723F5(char (far *map)[60], int unused, int size, int plane, int player, int x,
                   int y, int x2, int y2)
{
    int j;
    int sum;
    int ux;
    int uy;
    int n2;
    int n1;
    int cnt;
    int list2[9];
    int list1[9];
    int i;

    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane != plane)
            continue;
        if (unit_list[i].owner == -1)
            continue;
        ux = unit_list[i].x;
        uy = unit_list[i].y;
        if (unit_list[i].owner == 5) {
            if (player == 5) {
                if (unit_list[i].x == x2 && unit_list[i].y == y2)
                    ;
                else
                    map[uy][ux] = -1;
            } else {
                if (ux == x && uy == y)
                    ;
                else
                    map[uy][ux] = -1;
            }
        } else if (unit_list[i].owner == player) {
            if (unit_list[i].x == x2 && unit_list[i].y == y2 && square_landmass[plane][y][x] == 0) {
                sum = 0;
                List_Owner_Units_At(x, y, plane, player, &n1, list1);
                for (j = 0; j < n1; j++)
                    sum += unit_types[unit_list[list1[j]].unit_type].transport_capacity;
                if (sum > 0) {
                    List_Owner_Units_At(ux, uy, plane, player, &n2, list2);
                    cnt = n2;
                    for (j = 0; j < n2; j++) {
                        if (unit_list[list2[j]].unit_type <= 0x22 || Items_Give_Flight(list2[j]) == 1
                            || Items_Give_Water_Walking(list2[j]) == 1 || Unit_Can_Swim(list2[j]) == 1
                            || Unit_Has_Wind_Walking(list2[j]) == 1 || Unit_Is_Flying(list2[j]) == 1)
                            cnt--;
                    }
                    if (cnt - 1 <= sum && cnt <= 9)
                        map[uy][ux] = 2;
                }
            } else {
                if (ux == x2 && uy == y2)
                    n2 = 0;
                else
                    List_Owner_Units_At(ux, uy, plane, player, &n2, list2);
                if (n2 + size > 9)
                    map[uy][ux] = -1;
                else if (square_landmass[plane][y][x] == 0) {
                    sum = 0;
                    List_Owner_Units_At(x, y, plane, player, &n1, list1);
                    for (j = 0; j < n1; j++)
                        sum += unit_types[unit_list[list1[j]].unit_type].transport_capacity;
                    if (sum > 0) {
                        cnt = n2;
                        for (j = 0; j < n2; j++) {
                            if (unit_list[list2[j]].unit_type <= 0x22 || Items_Give_Flight(list2[j]) == 1
                                || Items_Give_Water_Walking(list2[j]) == 1 || Unit_Can_Swim(list2[j]) == 1
                                || Unit_Has_Wind_Walking(list2[j]) == 1 || Unit_Is_Flying(list2[j]) == 1)
                                cnt--;
                        }
                        if (cnt - 1 <= sum && cnt <= 9)
                            map[uy][ux] = 2;
                    }
                }
            }
        } else {
            if (ux == x && uy == y)
                ;
            else if (map[uy][ux] == -1)
                ;
            else {
                j = (wizard_records[unit_list[i].owner].relations[player] + 100) / 20;
                if (j > 2)
                    map[uy][ux] = -1;
                else {
                    List_Owner_Units_At(ux, uy, plane, unit_list[i].owner, &n2, list2);
                    if (n2 > size)
                        map[uy][ux] = -1;
                }
            }
        }
    }
    for (i = 0; i < 0x66; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1) {
            if (lair_sites[i].y == y && lair_sites[i].x == x)
                ;
            else
                map[lair_sites[i].y][lair_sites[i].x] = -1;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane && city_list[i].owner != player) {
            if (city_list[i].y == y && city_list[i].x == x)
                ;
            else
                map[city_list[i].y][city_list[i].x] = -1;
        }
    }
}
/*
 * Copies the units of a list for which none of Unit_Is_Flying, Unit_Can_Cross_Water,
 * Items_Give_Flight and Items_Give_Water_Walking is 1 into out and returns their count, or 0 at
 * once if Unit_Has_Wind_Walking or Items_Give_Wind_Walking is 1.
 */
int far FUN_72A63(int count, int *units, int *out)
{
    int k;
    int i;

    k = 0;
    for (i = 0; i < count; i++) {
        if (Unit_Has_Wind_Walking(units[i]) == 1 || Items_Give_Wind_Walking(units[i]) == 1)
            return 0;
        if (Unit_Is_Flying(units[i]) == 1 || Unit_Can_Cross_Water(units[i]) == 1
            || Items_Give_Flight(units[i]) == 1 || Items_Give_Water_Walking(units[i]) == 1)
            ;
        else {
            out[k] = units[i];
            k++;
        }
    }
    return k;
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

