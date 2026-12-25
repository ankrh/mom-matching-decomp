/*
 * Moving a group along its path on the overland map, exploring as it goes, and its transports.
 */
#include "GLOBALS.H"
int spell_ward_blocked; /* 1 when a city's Spell Ward barred the stack from entering */
int attack_from_y;
int attack_from_x;
char unused_C5E2[10];
int unused_attack_defender; /* the attacked unit, or the city's owner, or 5 for a lair */
int unused_attack_lead_unit;
signed char path_move_costs[120]; /* per path step: halves of a move, or turns when building a road */
signed char path_y[120];
signed char path_x[186]; /* from BARRING_WARDS on: 1 where each of the five Spell Wards barred entry */

/*
 * Moves a player's group of num_units units toward (dest_x, dest_y) as far as its moves go (path_mode, a
 * PATH_ constant: the cheapest path, or one square along the road its Engineers build), fighting the lair, city
 * or units met at the end, charging the moves and setting go-to orders; *view_x, *view_y: the map
 * view. Returns 0 when the group has no moves left, no path, or is still building its road, else 1
 * (also when it is stopped before its first square).
 * Changed in CP 1.60 (IW047): only units building the road (on a Build Road order, or a Go To with
 * road turns left) add their Construction to it.
 * Changed in CP 1.60 (W511FIX): a unit building a road builds it on its square in the turn its work
 * there is done, without first moving off it or waiting a further turn, and a builder that is done
 * moves on without waiting for others of its stack still building.
 * Changed in CP 1.60 (W575AI): a unit building a road whose group cannot move a single square of
 * its path (as into a city already holding 9 units) stops building it.
 * Changed in CP 1.60 (W589FEAT): a group whose destination holds too many of its own units to join
 * moves to the square before it and stops.
 */
int far Move_Group_Toward(int player, int dest_x, int dest_y, int path_mode, int *view_x, int *view_y, int plane,
                  int num_units, int *units)
{
    int lead_unit;
    int num_steps;
    int start_x;
    int start_y;
    int road_from_x;
    int road_from_y;
    int step;
    int combat;
    int defender;
    int group_moves;
    int keep_going;
    int total_cost;
    int unused_start_plane;
    int forced_combat;  /* never set but to 0 */
    int num_to_carry;
    int unused_last_builder;
    int total_construction;
    int move_types[9];
    int need_transport[MAX_STACK_UNITS];
    int unit;
    int i;

    unit = units[0];
    start_x = unit_list[unit].x;
    start_y = unit_list[unit].y;
    unused_start_plane = unit_list[unit].plane;
    forced_combat = 0;
    Stop_Group_Blink();
    Reset_Map_Draw();
    group_moves = Listed_Units_Moves(units, num_units);
    if (group_moves < 1) {
        Start_Group_Blink();
        return 0;
    }
    for (i = 0; i < 8; i++)
        move_types[i] = 0;
    Get_Group_Move_Types(move_types, units, num_units);
    num_to_carry = List_Units_Needing_Transport(num_units, units, need_transport);
    /* LATENT BUG: a group sent with any other path_mode would move along a path of no set length.
       Only the PATH_ constants set num_steps; but Move_Group_To_Square passes only PATH_CHEAPEST and
       Continue_Group_Move only that or PATH_ROAD. */
    switch (path_mode) {
    case PATH_CHEAPEST:
    case PATH_CHEAPEST_2:
        num_steps =
            Find_Group_Path(move_types[MOVE_TYPE_CAVALRY], move_types[MOVE_TYPE_FORESTER],
                move_types[MOVE_TYPE_MOUNTAINEER], move_types[MOVE_TYPE_SWIMMING], move_types[MOVE_TYPE_SAILING],
                move_types[MOVE_TYPE_FLYING], start_x, start_y, dest_x, dest_y, plane, path_x, path_y,
                path_move_costs, 1, group_moves, num_to_carry, num_units, player);
        break;
    case PATH_ROAD:
        /* the road's whole path, cut to the squares after the one the group stands on */
        road_from_x = unit_list[unit].road_from_x;
        road_from_y = unit_list[unit].road_from_y;
        if (player == human_player)
            num_steps = Get_Wrapped_Line_Path(road_from_x, road_from_y, dest_x, dest_y, path_x, path_y, MAP_WIDTH);
        else
            num_steps = Find_Road_Building_Path(road_from_x, road_from_y, dest_x, dest_y, plane, path_x,
                                                path_y);
        step = -1;
        for (i = 0; i < num_steps; i++) {
            if (path_x[i] == start_x && path_y[i] == start_y) {
                step = i;
                break;
            }
        }
        if (step != -1) {
            num_steps = num_steps - step - 1;
            for (i = 0; i < num_steps; i++) {
                path_x[i] = path_x[step + i + 1];
                path_y[i] = path_y[step + i + 1];
            }
        }
        /* each square's cost is the turns its road takes, shared among the group's Construction
           (one more for each builder with Endurance), at least 1 */
        total_construction = 0;
        for (i = 0; i < num_units; i++) {
            unit = units[i];
            if (unit_types[unit_list[unit].unit_type].construction > 0) {
                total_construction = total_construction + unit_types[unit_list[unit].unit_type].construction;
                unused_last_builder = unit;
                if (Unit_Has_Endurance(unit) == 1) {
                    unused_last_builder = unit;
                    total_construction++;
                }
            }
        }
        for (i = 0; i < num_steps; i++) {
            path_move_costs[i] = Road_Building_Turns(path_x[i], path_y[i], plane);
            if (total_construction > 0)
                path_move_costs[i] /= total_construction;
            if (path_move_costs[i] == 0)
                path_move_costs[i] = 1;
        }
        /* a unit still building waits a turn; at the road's end the road is finished and the order
           ends; else the unit moves one square and starts on that square's road (step: 1 if it moves). */
        /* LATENT BUG: in a road-building group whose units had different turns left, a unit listed
           after one still building would finish the road on its square and drop its order, though
           the road goes on. num_steps, the path's length, is overwritten with 0 or 1 after each unit,
           so after one that stays the next finds it 0; but PATH_ROAD comes only from
           Continue_Group_Move, whose List_Units_Ordered_To groups only units with lead_unit's
           road_turns_left. */
        step = 1;
        for (i = 0; i < num_units; i++) {
            if (unit_list[units[i]].road_turns_left > 0) {
                step = 0;
                unit_list[units[i]].finished = 1;
                unit_list[units[i]].road_turns_left -= 1;
            } else if (num_steps == 0) {
                step = 0;
                unit_list[units[i]].road_turns_left = NOT_BUILDING_ROAD;
                unit_list[units[i]].order = ORDER_NONE;
                Build_Road(unit_list[units[i]].x, unit_list[units[i]].y, plane);
                Update_Landmass_Road_Connections(unit_list[units[i]].x, unit_list[units[i]].y, plane);
            } else {
                unit_list[units[i]].road_turns_left = path_move_costs[0];
                step = 1;
            }
            if (step == 1)
                num_steps = 1;
            else
                num_steps = 0;
        }
        break;
    }
    if (num_steps < 1) {
        Start_Group_Blink();
        return 0;
    }
    keep_going = 0;
    combat = 0;
    spell_ward_blocked = 0;
    Cut_Group_Path(player, path_x, path_y, plane, path_move_costs, group_moves, &defender, &combat,
                   &num_steps, &keep_going, units, num_units);
    total_cost = 0;
    for (i = 0; i < num_steps; i++)
        total_cost = total_cost + path_move_costs[i];
    /* the square the group attacks from: the one before its last, else the one it started on */
    if (num_steps > 1) {
        attack_from_x = path_x[num_steps - 2];
        attack_from_y = path_y[num_steps - 2];
    } else {
        attack_from_x = start_x;
        attack_from_y = start_y;
    }
    if (num_steps > 0)
        Move_Group_Along_Path(player, plane, num_steps, view_x, view_y, units, num_units);
    else {
        total_cost = 0;
        keep_going = 0;
    }
    if (spell_ward_blocked == 1 && player == human_player)
        Show_Spell_Ward_Warning();
    if (combat == 1 || forced_combat == 1) {
        lead_unit = unit;
        group_move_started = 0;
        unused_attack_lead_unit = lead_unit;
        unused_attack_defender = defender;
        if (combat_target_type == COMBAT_TARGET_LAIR) {
            switch (Enter_Lair(combat_target_idx, player)) {
            case 0: /* beaten: those left on the lair's square go back */
                for (i = 0; i < num_units; i++) {
                    if (unit_list[units[i]].x == combat_x && unit_list[units[i]].y == combat_y) {
                        unit_list[units[i]].x = attack_from_x;
                        unit_list[units[i]].y = attack_from_y;
                    }
                }
                break;
            case 1: /* won: the group is the units left on the lair's square */
                List_Owner_Units_At(combat_x, combat_y, combat_plane, player, &num_units, units);
                break;
            case LAIR_NOT_ENTERED: /* all go back */
                for (i = 0; i < num_units; i++) {
                    unit_list[units[i]].x = attack_from_x;
                    unit_list[units[i]].y = attack_from_y;
                }
                break;
            }
        } else if (Resolve_Group_Attack(player, defender, num_units, units) == 1)
            List_Owner_Units_At(combat_x, combat_y, combat_plane, player, &num_units, units);
    }
    combat_x = -1;
    combat_y = -1;
    Enter_Or_Leave_Tower(num_units, units, plane);
    /* charge the moves; a group stopped by its moves keeps a go-to order to (dest_x, dest_y) */
    for (i = 0; i < num_units; i++) {
        unit = units[i];
        if (unit_list[unit].road_turns_left == ROAD_CANCELLED)
            unit_list[unit].road_turns_left = NOT_BUILDING_ROAD;
        if (unit_list[unit].finished != 0)
            continue;
        if (unit_list[unit].order == ORDER_PATROL)
            continue;
        unit_list[unit].moves -= total_cost;
        if (unit_list[unit].moves < 1) {
            unit_list[unit].finished = 1;
            unit_list[unit].moves = 0;
        }
        if (unit_list[unit].order == ORDER_GO_TO && combat == 1 && unit_list[unit].owner == human_player) {
            unit_list[unit].order = ORDER_NONE;
            unit_list[unit].dest_x = 0;
            unit_list[unit].dest_y = 0;
            keep_going = 0;
        }
        /* BUG: a computer player's stack sent to attack splits up: when the stack's moves run out
           on the way, its faster units go on alone in the same turn. On ORDER_MOVE the test
           that keeps the order from becoming ORDER_GO_TO also skips finished = 1, so units with moves left
           stay unfinished, and Continue_Unit_Move moves them on without those that have none.
           Fixed in CP 1.60 (W424AI). */
        if (keep_going == 1 && unit_list[unit].order != ORDER_MOVE) { /* not on a move order */
            unit_list[unit].order = ORDER_GO_TO;
            unit_list[unit].dest_x = dest_x;
            unit_list[unit].dest_y = dest_y;
            unit_list[unit].finished = 1;
        }
        if (unit_list[unit].order == ORDER_GO_TO && unit_list[unit].x == unit_list[unit].dest_x
            && unit_list[unit].y == unit_list[unit].dest_y) {
            if (unit_list[unit].road_turns_left == NOT_BUILDING_ROAD) {
                unit_list[unit].order = ORDER_NONE;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
                if (unit_list[unit].moves > 0)
                    unit_list[unit].finished = 0;
            }
            keep_going = 0;
        }
        if (unit_list[unit].order == ORDER_GO_TO)
            unit_list[unit].finished = 1;
    }
    Patrol_Transported_Units(num_units, units);
    Start_Group_Blink();
    if (player == human_player)
        Update_Visible_Squares();
    return 1;
}

/*
 * Moves a player's group of num_units units along the first path_length squares of the path
 * (path_x, path_y), sliding its top unit across the map view (top left square *view_x, *view_y)
 * square by square when the human player can see it, exploring and making contacts on the way.
 * Changed in CP 1.60 (W511FIX): a group building a road no longer builds it on the square it leaves
 * as it moves.
 * Changed in CP 1.60 (W616FIX): while the group moves it sets skip_combat_map_build, so that
 * Scroll_And_Draw_Map_View does not redraw the map's units over the moving group.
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
    if (player != human_player && settings.enemy_moves == 1) {
        for (i = 0; i < path_length && visible == 0; i++) {
            if (Square_Is_Visible(path_x[i], path_y[i], plane) == 1)
                visible = 1;
        }
        if (visible == 1) {
            dest_x = 0; /* reused to count invisible units */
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
    if (unit_list[unit].road_turns_left != NOT_BUILDING_ROAD) {
        if (unit_list[unit].road_turns_left == ROAD_CANCELLED)
            unit_list[unit].road_turns_left = NOT_BUILDING_ROAD;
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
            if (cur_x == 0 && next_x == MAP_WIDTH - 1) {
                step_x = -4;
                cur_x--;
                if (cur_x < 0)
                    cur_x = MAP_WIDTH - 1;
            } else {
                step_x = 4;
                cur_x = cur_x + 1;
                if (cur_x >= MAP_WIDTH)
                    cur_x = 0;
            }
        } else if (next_x < cur_x) {
            if (cur_x == MAP_WIDTH - 1 && next_x == 0) {
                step_x = 4;
                cur_x = cur_x + 1;
                if (cur_x >= MAP_WIDTH)
                    cur_x = 0;
            } else {
                step_x = -4;
                cur_x--;
                if (cur_x < 0)
                    cur_x = MAP_WIDTH - 1;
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
            if (Scroll_Map_View_At_Edge(view_x, view_y, cur_x, cur_y, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT) == 1) {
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
            Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
            for (j = 0; j < num_frames; j++) {
                Set_Draw_To_Back_Page();
                screen_x = screen_x + step_x;
                screen_y = screen_y + step_y;
                if (j == 1 && player == human_player) {
                    Reset_Map_Draw();
                    Explore_Scouting_Range(cur_x, cur_y, plane, scouting_range);
                    Build_Main_Screen_Minimap();
                }
                Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
                Scroll_And_Draw_Map_View(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, view_x, view_y, plane,
                    *view_x, *view_y, player);
                Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
                Redraw_Map_Around_Square(from_screen_x, from_screen_y, plane, *view_x, *view_y);
                Redraw_Map_Around_Square(to_screen_x, to_screen_y, plane, *view_x, *view_y);
                Draw_Map_View_Cities(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, *view_x, *view_y, plane);
                Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
                Draw_Unit_With_Banner(screen_x, screen_y, unit, DRAW_UNIT_ON_MAP);
                Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
                Draw_Unexplored_Squares(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, *view_x, *view_y, plane);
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

/* A player's units at (x, y, plane) see within scouting_range squares: a computer wizard that sees
   another computer wizard's unit or city makes contact with it, both ways, and each other
   wizard's city seen (or within 3 squares) becomes known to the player. Returns the last other
   wizard's unit seen, or -1 (0 if scouting_range is 0). */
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
        if (unit_list[i].owner == PLAYER_NONE)
            continue;
        if (unit_list[i].owner == PLAYER_NEUTRAL)
            continue;
        if (unit_list[i].plane != plane && unit_list[i].in_tower != 1)
            continue;
        dist = Wrapped_Distance(x, y, unit_list[i].x, unit_list[i].y, MAP_WIDTH);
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
        if (city_list[i].owner == PLAYER_NEUTRAL)
            continue;
        if (city_list[i].plane != plane && city_list[i].plane != PLANE_BOTH)
            continue;
        dist = Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, MAP_WIDTH);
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
 * larger than 9, standing lairs and other wizards' cities, all but the destination. An own group's
 * square costs 2 when own transports at a sea destination have room for its units (heroes and units
 * that fly or swim need none). num_to_carry, from List_Units_Needing_Transport, is unused.
 * Changed in CP 1.60 (W308AI, W365AI): a wizard's group, the human player's too, never plans its
 * path through another wizard's units short of its destination; only the neutral player's units may
 * be pathed through.
 * Changed in CP 1.60 (W589FEAT): a stack of the player's own that the group would take past nine
 * units no longer bars the path when it stands on the destination.
 * Changed in CP 1.60 (W598FIX): an own group's square on the way lets the group through when that
 * square is sea with own transports there that have room, not when the destination's transports
 * have room.
 */
void far Block_Path_Map_Squares(char (far *move_cost)[MAP_WIDTH], int unused_num_to_carry, int group_size, int plane,
                   int player, int dest_x, int dest_y, int from_x, int from_y)
{
    int j;
    int transport_room;
    int ux;
    int uy;
    int num_group;
    int num_at_dest;
    int num_carried;
    int group[MAX_STACK_UNITS];
    int at_dest[MAX_STACK_UNITS];
    int i;

    for (i = 0; i < unit_count; i++) {
        /* BUG: a group's path is planned across a Tower held by units that came from the other
           plane as though the square were empty, so the group runs into them there and attacks,
           or a human player's Go To ends beside it. A unit whose plane is not plane is skipped
           without testing in_tower, though a unit in a Tower stands on both planes and
           Cut_Group_Path's List_Enemy_Units_At finds it. Fixed in CP 1.60 (W407FIX). */
        if (unit_list[i].plane != plane)
            continue;
        if (unit_list[i].owner == PLAYER_NONE)
            continue;
        ux = unit_list[i].x;
        uy = unit_list[i].y;
        if (unit_list[i].owner == PLAYER_NEUTRAL) {
            if (player == PLAYER_NEUTRAL) {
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
                        if (unit_list[group[j]].unit_type <= UNIT_HERO_CHOSEN /* a hero */
                            || Items_Give_Flight(group[j]) == 1
                            || Items_Give_Water_Walking(group[j]) == 1 || Unit_Can_Swim(group[j]) == 1
                            || Unit_Has_Wind_Walking(group[j]) == 1 || Unit_Is_Flying(group[j]) == 1)
                            num_carried--;
                    }
                    if (num_carried - 1 <= transport_room && num_carried <= MAX_STACK_UNITS)
                        move_cost[uy][ux] = 2;
                }
            } else {
                if (ux == from_x && uy == from_y)
                    num_group = 0;
                else
                    List_Owner_Units_At(ux, uy, plane, player, &num_group, group);
                if (num_group + group_size > MAX_STACK_UNITS)
                    move_cost[uy][ux] = -1;
                else if (square_landmass[plane][dest_y][dest_x] == 0) {
                    transport_room = 0;
                    List_Owner_Units_At(dest_x, dest_y, plane, player, &num_at_dest, at_dest);
                    for (j = 0; j < num_at_dest; j++)
                        transport_room += unit_types[unit_list[at_dest[j]].unit_type].transport_capacity;
                    if (transport_room > 0) {
                        num_carried = num_group;
                        for (j = 0; j < num_group; j++) {
                            if (unit_list[group[j]].unit_type <= UNIT_HERO_CHOSEN /* a hero */
                                || Items_Give_Flight(group[j]) == 1
                                || Items_Give_Water_Walking(group[j]) == 1 || Unit_Can_Swim(group[j]) == 1
                                || Unit_Has_Wind_Walking(group[j]) == 1 || Unit_Is_Flying(group[j]) == 1)
                                num_carried--;
                        }
                        if (num_carried - 1 <= transport_room && num_carried <= MAX_STACK_UNITS)
                            move_cost[uy][ux] = 2;
                    }
                }
            }
        } else {
            if ((ux != dest_x || uy != dest_y) && move_cost[uy][ux] != -1) {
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
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1) {
            if (lair_sites[i].y == dest_y && lair_sites[i].x == dest_x)
                continue;
            move_cost[lair_sites[i].y][lair_sites[i].x] = -1;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane && city_list[i].owner != player) {
            if (city_list[i].y == dest_y && city_list[i].x == dest_x)
                continue;
            move_cost[city_list[i].y][city_list[i].x] = -1;
        }
    }
}

/*
 * Lists into need_transport the units of a group that cannot fly or cross water on their own and
 * returns their count; 0 if any unit has Wind Walking, which carries the whole group.
 * Changed in CP 1.60 (W479FIX): a non-corporeal unit counts as crossing water on its own, needing
 * no transport.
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
            continue;
        need_transport[num_need] = units[i];
        num_need++;
    }
    return num_need;
}

/* After a stack moves: if a transport with moves left stands with it, every unit of the stack
   that is no transport goes on patrol, its turn over. Returns 0 if no unit has an owner, else
   nothing defined.
   Changed in CP 1.60 (W345FEAT): units that join a transport are no longer put on patrol. */
int far Patrol_Transported_Units(int num_units, int *units)
{
    int has_transport;
    int num_stack;
    int x;
    int y;
    int plane;
    int player;
    int stack[MAX_STACK_UNITS];
    int i;

    x = unit_list[units[0]].x;
    y = unit_list[units[0]].y;
    plane = unit_list[units[0]].plane;
    player = PLAYER_NONE;
    /* BUG: when every unit of a group dies attacking out of a Tower, and the stale entry after the
       group's list is a unit of the same wizard, that wizard's units left in the Tower are put on
       Patrol, their turn over, if a transport with moves left stands among them: a ship that flew
       in by Flight or Wind Walking. With every listed unit's owner -1, the test i > num_units, not
       >=, reads units[num_units] and takes its owner as player; List_Owner_Units_At, though the
       dead units' plane is -1, still finds the units in_tower on the square they attacked from (a
       group dying against a Tower lies beside it, not in it). The break, not a second loop
       condition, gives the original's bytes */
    for (i = 0; player == PLAYER_NONE; i++) {
        if (i > num_units)
            break;
        player = unit_list[units[i]].owner;
    }
    if (player == PLAYER_NONE)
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
                unit_list[stack[i]].order = ORDER_PATROL;
                unit_list[stack[i]].finished = 1;
            }
        }
    } else {
        /* a loop that does nothing, as the original's code does */
        for (i = 0; i < num_stack; i++) {
            if (unit_list[stack[i]].order == ORDER_PATROL)
                ;
        }
    }
}
