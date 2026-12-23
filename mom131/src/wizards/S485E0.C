/* Empty_Player_Group_Hook does nothing for a player and returns zero.
   Select_Group_At_Square selects units at a position, centers the map on the lead unit, and updates the selection.
   Sort_Group_Set_Cur_Unit sorts the group strongest first, transports leading, and makes its first selected unit the current unit.
   Build_Group_At_Square makes the group of a player's units on a square, selecting those that can still move.
   Scroll_Map_View_At_Edge scrolls the map view one square where a square lies on its edge.
   Empty_Selected_Units_Hook does nothing with the list of the group's selected units and returns zero.
   Move_Group_Through_Earth_Gate moves the group's selected units through Earth Gate to another of the owner's cities on the same plane.
   Show_Overland_Unit_View resets input, prepares a battle unit and displays its information screen.
 */
#include "MOM.H"
/* Does nothing and returns 0; callers pass it a player, often just before choosing that player's group. */
int far Empty_Player_Group_Hook(int player)
{
    return 0;
}

/* Selects the player's group on square x, y of the plane, strongest first; for the human player whose
   units all go to, finds the path to show; brings the current unit's square into the map view at
   *view_x, *view_y, updates the special action and enters or leaves a tower. Returns 0 for no units,
   else no value, though declared int. */
int far Select_Group_At_Square(int player, int * view_x, int * view_y, int plane, int x, int y)
{
    int unit;
    int count;
    int selected_units[9];
    register int i;
    register int going_unit;
    group_newly_selected = 1;
    Build_Group_At_Square(player, plane, x, y);
    if (num_cur_group_units == 0) return 0;
    Sort_Group_Set_Cur_Unit();
    path_shown = 0;
    going_unit = -1;
    if (player == human_player) {
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (unit_list[unit].order == 3) going_unit = unit;  /* go to */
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
            next_strength = unit_types[unit_list[next_unit].unit_type].melee + unit_types[unit_list[next_unit].unit_type].range;
            if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) strength = 50;
            if (unit_types[unit_list[next_unit].unit_type].transport_capacity > 0) next_strength = 50;
            if (strength < next_strength)
                Near_Swap((char *)&cur_group_units[i], (char *)&cur_group_units[i + 1], 4);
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
   selecting those with moves left whose turn is not over, waking waiting ones; purifiers stay unselected. */
void far Build_Group_At_Square(int player, int plane, int x, int y)
{
    register int i;
    register int count;
    register int unit;
    count = 0;
    for (i = 0; i < 9; i++)
        cur_group_units[i].selected = 0;
    for (i = 0; i < unit_count; i++) {
        unit = i;
        if (unit_list[unit].owner == player && unit_list[unit].x == x
            && unit_list[unit].y == y && unit_list[unit].owner != -1
            && (unit_list[unit].plane == plane || unit_list[unit].in_tower == 1)) {
            cur_group_units[count].unit = unit;
            if (unit_list[unit].moves > 0 && unit_list[unit].finished == 0) {
                cur_group_units[count].selected = 1;
                if (unit_list[unit].order == 5)
                    unit_list[unit].order = 0;
            }
            if (unit_list[unit].order == 8)
                cur_group_units[count].selected = 0;
            count++;
        }
    }
    num_cur_group_units = count;
}

/* Brings square x, y into the map view (top left square *view_x, *view_y, 12 by 10 squares): centres
   the view on it if it is out of view, else scrolls one square if it lies on the edge; redraws the plane's map. */
void far Show_Square_In_Map_View(register int * view_x, register int * view_y, int x, int y, int plane)
{
    int col;
    int row;
    int in_view;
    row = y;
    in_view = 0;
    if (*view_y <= row && *view_y + 10 > row) {
        col = x;
        if (*view_x <= col && *view_x + 12 > col) {
            col -= *view_x;
            in_view = 1;
        } else {
            col += 60;  /* the view may wrap past the last column */
            if (*view_x <= col && *view_x + 12 > col) {
                col -= *view_x;
                in_view = 1;
            }
        }
    }
    if (!in_view) {
        col = x - 6;
        if (col > 0) *view_x = col;
        else *view_x = (col + 60) % 60;
        row = y - 5;
        if (row > 0) *view_y = row;
        else *view_y = 0;
        if (*view_y + 10 >= 40) *view_y = 30;
        map_view_target_x = *view_x;
        map_view_target_y = *view_y;
        map_view_pixel_x = map_view_target_x * 20;
        map_view_pixel_y = map_view_target_y * 18;
    } else {
        Scroll_Map_View_At_Edge(view_x, view_y, x, y, 12, 10);
    }
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*view_x, *view_y, plane);
}

/* Scrolls the map view (top left square *view_x, *view_y, width by height squares) one square
   wherever square x, y lies on its edge, the columns wrapping round; returns 1 if it scrolled. */
int far Scroll_Map_View_At_Edge(register int * view_x, register int * view_y, int x, int y, int width, int height)
{
    register int scrolled;
    /* the "*v = *v + n" and "*v = *v - 1" lines below need that form, not "+=" or "-=", for the game's bytes */
    scrolled = 0;
    if (*view_x == x) {
        --*view_x;
        if (*view_x < 0) *view_x = *view_x + 60;
        scrolled = 1;
    }
    if ((*view_x + width - 1) % 60 == x) {
        *view_x = (*view_x + 1) % 60;
        scrolled = 1;
    }
    if (*view_y + height - 1 == y && *view_y + height + 1 < 40) {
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
        map_view_pixel_x = map_view_target_x * 20;
        map_view_pixel_y = map_view_target_y * 18;
    }
    return scrolled;
}

/* Does nothing and returns 0; Select_Group_At_Square passes it the count and list of the group's selected units. */
int far Empty_Selected_Units_Hook(int count, int * list)
{
    if (count < 1)
        return 0;
    return 0;
}

/* Gives the group's selected units an order: 0 none (all units), 1 Patrol, 2 build road, 3 go to square
   dest_x, dest_y (all units ordered 0, 3 or 4), 4 Done, 5 Wait, 8 Purify; then redraws the map at *view_x, *view_y, *plane. */
void far Set_Group_Order(int player, int * view_x, int * view_y, int * plane, int order, int dest_x, int dest_y)
{
    register int i;
    register int unit;
    int count;
    int type;

    count = 0;
    restart_group_move = 1;
    group_move_started = 0;
    switch (order) {
    case 1:
    case 2:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (cur_group_units[i].selected != 0 && unit_list[unit].moves > 0
                && unit_list[unit].finished == 0) {
                unit_list[unit].order = order;
                unit_list[unit].finished = 1;
                cur_group_units[i].selected = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
                count++;
            }
        }
        break;
    case 4:
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1
                && unit_list[cur_group_units[i].unit].order != 3
                && unit_list[cur_group_units[i].unit].order != 8) {
                unit = cur_group_units[i].unit;
                cur_group_units[i].selected = 0;
                unit_list[unit].finished = 1;
                unit_list[unit].order = 4;
                unit_list[unit].road_turns_left = -1;
                unit_list[unit].moves = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
            }
        }
        break;
    case 5:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (cur_group_units[i].selected != 0 && unit_list[unit].moves > 0
                && unit_list[unit].finished == 0) {
                unit_list[unit].order = 5;
                cur_group_units[i].selected = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
            }
        }
        break;
    case 0:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            unit_list[unit].order = 0;
            unit_list[unit].road_turns_left = -1;
            if (unit_list[unit].moves > 0) {
                cur_group_units[i].selected = 1;
                unit_list[unit].finished = 0;
            } else {
                unit_list[unit].order = 4;
                unit_list[unit].finished = 1;
            }
            unit_list[unit].dest_x = 0;
            unit_list[unit].dest_y = 0;
        }
        break;
    case 3:
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (unit_list[unit].order == 4 || unit_list[unit].order == 3 || unit_list[unit].order == 0) {
                unit_list[unit].order = 3;
                unit_list[unit].dest_x = dest_x;
                unit_list[unit].dest_y = dest_y;
                unit_list[unit].road_turns_left = -1;
            }
        }
        break;
    case 8:
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1) {
                unit = cur_group_units[i].unit;
                type = unit_list[unit].unit_type;
                if (unit_types[type].abilities & 0x4000) {  /* can Purify */
                    cur_group_units[i].selected = 0;
                    unit_list[unit].finished = 1;
                    unit_list[unit].order = 8;
                    unit_list[unit].moves = 0;
                    unit_list[unit].dest_x = 0;
                    unit_list[unit].dest_y = 0;
                    unit_list[unit].road_turns_left = -1;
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
   the city at x, y, plane if both cities share plane and owner, both have the human player's (wizard 0's)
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
    int units_there[9];
    register int unit;
    register int i;

    if (num_cur_group_units < 1)
        return 0;
    to_city = Find_City_At(x, y, plane);
    if (to_city == -1)
        return 0;
    List_Owner_Units_At(x, y, plane, human_player, &num_units_there, units_there);
    if (num_units_there >= 9)
        return 0;
    num_moving = 0;
    moved = 0;
    unit = cur_group_units[0].unit;
    from_city = Find_City_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    if (from_city != -1 && city_list[from_city].plane == city_list[to_city].plane
        && city_list[from_city].owner == city_list[to_city].owner
        && city_list[from_city].city_spells[0x52 - 0x43] == 1    /* Earth Gate cast by wizard 0 */
        && city_list[to_city].city_spells[0x52 - 0x43] == 1) {
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (unit_list[unit].finished == 0 && cur_group_units[i].selected == 1
                && unit_list[unit].moves > 0)
                num_moving++;
        }
        if (num_moving + num_units_there <= 9) {
            for (i = 0; i < num_cur_group_units; i++) {
                unit = cur_group_units[i].unit;
                if (unit_list[unit].finished == 0 && cur_group_units[i].selected == 1
                    && unit_list[unit].moves > 0) {
                    unit_list[unit].x = city_list[to_city].x;
                    unit_list[unit].y = city_list[to_city].y;
                    unit_list[unit].moves = unit_list[unit].moves - 2;  /* in half moves */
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
   the rectangle left, top, right, bottom where the unit was clicked. */
void far Show_Overland_Unit_View(register int unit, int left, int top, int right, int bottom)
{
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Load_Battle_Unit(unit, battle_unit);
    Run_Overland_Unit_View(31, 6, left, top, right, bottom, 1, unit);
}

