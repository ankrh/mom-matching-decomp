/* The overland map's active group: choosing the units on a square as the group, giving it orders,
   sending it through Earth Gate and keeping its square in the map view; and opening a unit's
   overland unit view. */
#include "GLOBALS.H"
/* Does nothing and returns 0; callers pass it a player, often just before choosing that player's group. */
int far Empty_Player_Group_Hook(int unused_player)
{
    return 0;
}

/* Selects the player's group on square x, y of the plane, strongest first; for the human player whose
   units all go to, finds the path to show; brings the current unit's square into the map view at
   *view_x, *view_y, updates the special action and enters or leaves a tower. Returns 0 for no units,
   else no value, though declared int. */
int far Select_Group_At_Square(int player, int *view_x, int *view_y, int plane, int x, int y)
{
    int unit;
    int count;
    int selected_units[MAX_STACK_UNITS];
    register int i;
    int going_unit;

    group_newly_selected = 1;
    Build_Group_At_Square(player, plane, x, y);
    if (num_cur_group_units == 0) return 0;
    Sort_Group_Set_Cur_Unit();
    path_shown = 0;
    going_unit = -1;
    if (player == human_player) {
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (unit_list[unit].order == ORDER_GO_TO) going_unit = unit;
            else { going_unit = -1; break; }
        }
    }
    if (going_unit != -1) Find_Go_To_Path(going_unit);
    unit = cur_unit;  /* unused, but the game's bytes have the store */
    x = unit_list[cur_unit].x;
    y = unit_list[cur_unit].y;
    Show_Square_In_Map_View(view_x, view_y, x, y, plane);
    Update_Special_Action();
    List_Selected_Group_Units(&count, selected_units);
    Empty_Selected_Units_Hook(count, selected_units);
    Enter_Or_Leave_Tower(count, selected_units, plane);
    if (num_cur_group_units < 1) path_shown = 0;
}

/* Sorts the group strongest first (Melee plus Range, a transport counting 50 so transports lead)
   and makes its first selected unit, else its first unit, the current unit. */
void far Sort_Group_Set_Cur_Unit(void)
{
    int next_unit;
    int pass;
    int strength;
    int next_strength;
    register int i;
    register int unit;

    for (pass = 0; pass < num_cur_group_units; pass++) {
        for (i = 0; i < num_cur_group_units - 1; i++) {
            unit = cur_group_units[i].unit;
            next_unit = cur_group_units[i + 1].unit;
            strength = unit_types[unit_list[unit].unit_type].melee + unit_types[unit_list[unit].unit_type].range;
            next_strength = unit_types[unit_list[next_unit].unit_type].melee
                + unit_types[unit_list[next_unit].unit_type].range;
            if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) strength = 50;
            if (unit_types[unit_list[next_unit].unit_type].transport_capacity > 0) next_strength = 50;
            if (strength < next_strength)
                Near_Swap(&cur_group_units[i], &cur_group_units[i + 1], 4);
        }
    }
    cur_unit = cur_group_units[0].unit;
    for (i = 0; i < num_cur_group_units; i++) {
        if (cur_group_units[i].selected == 1) {
            cur_unit = cur_group_units[i].unit;
            break;
        }
    }
}

/* Makes cur_group_units the player's units on square x, y of the plane (or in a tower there),
   selecting those with moves left whose turn is not over and waking those of them that Wait;
   units under a Purify order stay unselected. */
void far Build_Group_At_Square(int player, int plane, int x, int y)
{
    register int i;
    int count;
    register int unit;

    count = 0;
    for (i = 0; i < MAX_STACK_UNITS; i++)
        cur_group_units[i].selected = 0;
    for (i = 0; i < unit_count; i++) {
        unit = i;
        if (unit_list[unit].owner == player && unit_list[unit].x == x
            && unit_list[unit].y == y && unit_list[unit].owner != PLAYER_NONE
            && (unit_list[unit].plane == plane || unit_list[unit].in_tower == 1)) {
            cur_group_units[count].unit = unit;
            if (unit_list[unit].moves > 0 && unit_list[unit].finished == 0) {
                cur_group_units[count].selected = 1;
                if (unit_list[unit].order == ORDER_WAIT)
                    unit_list[unit].order = ORDER_NONE;
            }
            if (unit_list[unit].order == ORDER_PURIFY)
                cur_group_units[count].selected = 0;
            count++;
        }
    }
    num_cur_group_units = count;
}

/* Brings square x, y into the map view (top left square *view_x, *view_y, 12 by 10 squares): centers
   the view on it if it is out of view, else scrolls one square if it lies on the edge; redraws the plane's map. */
void far Show_Square_In_Map_View(int *view_x, int *view_y, int x, int y, int plane)
{
    int col;
    int row;
    int in_view;

    row = y;
    in_view = 0;
    if (*view_y <= row && *view_y + MAP_VIEW_HEIGHT > row) {
        col = x;
        if (*view_x <= col && *view_x + MAP_VIEW_WIDTH > col) {
            col -= *view_x;
            in_view = 1;
        } else {
            col += MAP_WIDTH;  /* the view may wrap past the last column */
            if (*view_x <= col && *view_x + MAP_VIEW_WIDTH > col) {
                col -= *view_x;
                in_view = 1;
            }
        }
    }
    if (!in_view) {
        col = x - 6;
        if (col > 0) *view_x = col;
        else *view_x = (col + MAP_WIDTH) % MAP_WIDTH;
        row = y - 5;
        if (row > 0) *view_y = row;
        else *view_y = 0;
        if (*view_y + MAP_VIEW_HEIGHT >= MAP_HEIGHT) *view_y = MAP_HEIGHT - MAP_VIEW_HEIGHT;
        map_view_target_x = *view_x;
        map_view_target_y = *view_y;
        unused_map_view_pixel_x = map_view_target_x * MAP_SQUARE_WIDTH;
        unused_map_view_pixel_y = map_view_target_y * MAP_SQUARE_HEIGHT;
    } else {
        Scroll_Map_View_At_Edge(view_x, view_y, x, y, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT);
    }
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*view_x, *view_y, plane);
}

/* Scrolls the map view (top left square *view_x, *view_y, width by height squares) one square
   wherever square x, y lies on its edge, the columns wrapping round; returns 1 if it scrolled. */
int far Scroll_Map_View_At_Edge(int *view_x, int *view_y, int x, int y, int width, int height)
{
    int scrolled;

    scrolled = 0;
    if (*view_x == x) {
        --*view_x;
        if (*view_x < 0) *view_x = *view_x + MAP_WIDTH;
        scrolled = 1;
    }
    if ((*view_x + width - 1) % MAP_WIDTH == x) {
        *view_x = (*view_x + 1) % MAP_WIDTH;
        scrolled = 1;
    }
    /* BUG: a unit on the map view's bottom edge in the map's next-to-last row does not scroll the
       view down, so the map's last row stays out of view. The "+ 1" in the test stops this scroll
       with the view's top row at 29, one short of the 30 that Show_Square_In_Map_View's centering
       allows. */
    if (*view_y + height - 1 == y && *view_y + height + 1 < MAP_HEIGHT) {
        *view_y = *view_y + 1;
        scrolled = 1;
    }
    if (*view_y == y && *view_y != 0) {
        *view_y = *view_y - 1;
        scrolled = 1;
    }
    if (scrolled == 1) {
        map_view_target_x = *view_x;
        map_view_target_y = *view_y;
        unused_map_view_pixel_x = map_view_target_x * MAP_SQUARE_WIDTH;
        unused_map_view_pixel_y = map_view_target_y * MAP_SQUARE_HEIGHT;
    }
    return scrolled;
}

/* Does nothing and returns 0; Select_Group_At_Square passes it the count and list of the group's selected units. */
int far Empty_Selected_Units_Hook(int count, int *unused_units)
{
    if (count < 1)
        return 0;
    return 0;
}

/* Gives the group's selected units an order (an ORDER_ constant): ORDER_NONE goes to all its
   units, ORDER_GO_TO to square (dest_x, dest_y) to all with no order, Go To or Done; then redraws the map at *view_x,
   *view_y, *plane. */
void far Set_Group_Order(int unused_player, int *view_x, int *view_y, int *plane, int order, int dest_x, int dest_y)
{
    int i;
    register int unit;
    int unused_count;
    int type;

    unused_count = 0;
    restart_group_move = 1;
    group_move_started = 0;
    /* each order but Go To also clears the unit's destination */
    switch (order) {
    case ORDER_PATROL:
    case ORDER_BUILD_ROAD:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (cur_group_units[i].selected != 0 && unit_list[unit].moves > 0
                && unit_list[unit].finished == 0) {
                unit_list[unit].order = order;
                unit_list[unit].finished = 1;
                cur_group_units[i].selected = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
                unused_count++;
            }
        }
        break;
    case ORDER_DONE:
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1
                && unit_list[cur_group_units[i].unit].order != ORDER_GO_TO
                && unit_list[cur_group_units[i].unit].order != ORDER_PURIFY) {
                unit = cur_group_units[i].unit;
                cur_group_units[i].selected = 0;
                unit_list[unit].finished = 1;
                unit_list[unit].order = ORDER_DONE;
                unit_list[unit].road_turns_left = NOT_BUILDING_ROAD;
                unit_list[unit].moves = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
            }
        }
        break;
    case ORDER_WAIT:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (cur_group_units[i].selected != 0 && unit_list[unit].moves > 0
                && unit_list[unit].finished == 0) {
                unit_list[unit].order = ORDER_WAIT;
                cur_group_units[i].selected = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
            }
        }
        break;
    case ORDER_NONE:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            unit_list[unit].order = ORDER_NONE;
            unit_list[unit].road_turns_left = NOT_BUILDING_ROAD;
            if (unit_list[unit].moves > 0) {
                cur_group_units[i].selected = 1;
                unit_list[unit].finished = 0;
            } else {
                unit_list[unit].order = ORDER_DONE;
                unit_list[unit].finished = 1;
            }
            unit_list[unit].dest_x = 0;
            unit_list[unit].dest_y = 0;
        }
        break;
    case ORDER_GO_TO:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (unit_list[unit].order == ORDER_DONE || unit_list[unit].order == ORDER_GO_TO
                || unit_list[unit].order == ORDER_NONE) {
                unit_list[unit].order = ORDER_GO_TO;
                unit_list[unit].dest_x = dest_x;
                unit_list[unit].dest_y = dest_y;
                unit_list[unit].road_turns_left = NOT_BUILDING_ROAD;
            }
        }
        break;
    case ORDER_PURIFY:
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1) {
                unit = cur_group_units[i].unit;
                type = unit_list[unit].unit_type;
                if (unit_types[type].abilities & ABILITY_PURIFY) {
                    cur_group_units[i].selected = 0;
                    unit_list[unit].finished = 1;
                    unit_list[unit].order = ORDER_PURIFY;
                    unit_list[unit].moves = 0;
                    unit_list[unit].dest_x = 0;
                    unit_list[unit].dest_y = 0;
                    unit_list[unit].road_turns_left = NOT_BUILDING_ROAD;
                }
            }
        }
        break;
    }
    Start_Group_Blink();
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*view_x, *view_y, *plane);
}

/* Moves the group's selected units that can still move, at a cost of 1 move each, from their city to
   the city at x, y, plane if both cities share plane and owner, both have the human player's
   Earth Gate, and the 9 units a square holds have room for them. Returns 1 if they went, else 0. */
int far Move_Group_Through_Earth_Gate(int x, int y, int plane)
{
    int from_city;
    int moved;
    int to_city;
    int owner;
    int scouting_range;
    int num_units_there;
    int num_moving;
    int units_there[MAX_STACK_UNITS];
    register int unit;
    int i;

    if (num_cur_group_units < 1)
        return 0;
    to_city = Find_City_At(x, y, plane);
    if (to_city == -1)
        return 0;
    List_Owner_Units_At(x, y, plane, human_player, &num_units_there, units_there);
    if (num_units_there >= MAX_STACK_UNITS)
        return 0;
    num_moving = 0;
    moved = 0;
    unit = cur_group_units[0].unit;
    from_city = Find_City_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    if (from_city != -1 && city_list[from_city].plane == city_list[to_city].plane
        && city_list[from_city].owner == city_list[to_city].owner
        && city_list[from_city].city_spells[CITY_SPELL_EARTH_GATE] == 1    /* Earth Gate cast by the human player */
        && city_list[to_city].city_spells[CITY_SPELL_EARTH_GATE] == 1) {
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (unit_list[unit].finished == 0 && cur_group_units[i].selected == 1
                && unit_list[unit].moves > 0)
                num_moving++;
        }
        if (num_moving + num_units_there <= MAX_STACK_UNITS) {
            for (i = 0; i < num_cur_group_units; i++) {
                unit = cur_group_units[i].unit;
                if (unit_list[unit].finished == 0 && cur_group_units[i].selected == 1
                    && unit_list[unit].moves > 0) {
                    unit_list[unit].x = city_list[to_city].x;
                    unit_list[unit].y = city_list[to_city].y;
                    unit_list[unit].moves -= 2;  /* in half moves */
                    if (unit_list[unit].moves < 1)
                        unit_list[unit].finished = 1;
                }
            }
            owner = city_list[from_city].owner;
            scouting_range = Group_Scouting_Range(owner, x, y, plane);
            Make_Contacts_In_Scouting_Range(owner, x, y, plane, scouting_range);
            Explore_Scouting_Range(x, y, plane, scouting_range);
            map_focus_x = city_list[to_city].x;
            map_focus_y = city_list[to_city].y;
            Advance_To_Next_Unit(owner, &map_view_x, &map_view_y, &plane);
            moved = 1;
            Update_Visible_Squares();
        }
    }
    return moved;
}

/* Opens the overland unit view (Ok and Dismiss) of a unit at screen 31, 6, zooming out from
   the rectangle left, top, right, bottom where the unit was clicked; loads the unit into
   battle_unit first, for the stats the view shows. */
void far Show_Overland_Unit_View(int unit, int left, int top, int right, int bottom)
{
    Set_Mouse_Regions(1, standard_mouse_regions);
    Load_Battle_Unit(unit, battle_unit);
    Run_Overland_Unit_View(31, 6, left, top, right, bottom, UNIT_VIEW_OVERLAND, unit);
}
