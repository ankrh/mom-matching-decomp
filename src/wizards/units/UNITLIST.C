/*
 * Finding and listing units, and the cities and nodes on a square; stacks reaching a tower or changing
 * planes; disbanding units; and scouting.
 */
#include "GLOBALS.H"
/* The city_list index of the city where wizard player's fortress stands; -1 if it has fallen,
   or for the neutral player. */
int far Find_Fortress_City(int player)
{
    int city;
    int i;

    if (player == PLAYER_NEUTRAL) return -1;
    city = -1;
    for (i = 0; i < city_count && city == -1; i++) {
        if (wizard_fortresses[player].active == 1 &&
            wizard_fortresses[player].plane == city_list[i].plane &&
            wizard_fortresses[player].x == city_list[i].x &&
            wizard_fortresses[player].y == city_list[i].y)
            city = i;
    }
    return city;
}

/* The city_list index of the city where wizard player's summoning circle stands; -1 if none,
   or for the neutral player. */
int far Find_Summoning_Circle_City(int player)
{
    int city;
    int i;

    if (player == PLAYER_NEUTRAL) return -1;
    city = -1;
    for (i = 0; i < city_count && city == -1; i++) {
        if (city_list[i].plane == wizard_records[player].summoning_circle_plane &&
            city_list[i].x == wizard_records[player].summoning_circle_x &&
            city_list[i].y == wizard_records[player].summoning_circle_y)
            city = i;
    }
    return city;
}

/* Lists in units[] the unit_list indices of the garrison of city_list[city], its owner's
   units on its square (at most 9), and stores their number in *count. */
void far List_City_Garrison(int city, int *count, int *units)
{
    register int i;
    int num_units;

    num_units = 0;
    for (i = 0; i < unit_count && num_units < MAX_STACK_UNITS; i++) {
        if (city_list[city].plane == unit_list[i].plane &&
            city_list[city].x == unit_list[i].x &&
            city_list[city].y == unit_list[i].y && unit_list[i].owner == city_list[city].owner) {
            units[num_units] = i;
            num_units++;
        }
    }
    *count = num_units;
}

/* Lists in units[] the unit_list indices of owner's units on square (x, y) of plane, or in a
   tower on that square, and stores their number in *count. */
void far List_Owner_Units_At(int x, int y, int plane, int owner, int *count, int *units)
{
    int num_units;
    register int i;

    num_units = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x && unit_list[i].y == y && unit_list[i].owner == owner) {
            units[num_units] = i;
            num_units++;
        }
    }
    *count = num_units;
}

/* Lists in units[] the unit_list indices of the units of any owner but owner on square (x, y)
   of plane, or in a tower there, skipping removed units (owner -1); *count gets their number. */
void far List_Enemy_Units_At(int x, int y, int plane, int owner, int *count, int *units)
{
    int num_units;
    register int i;

    num_units = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x &&
            unit_list[i].y == y && unit_list[i].owner != owner && unit_list[i].owner != PLAYER_NONE) {
            units[num_units] = i;
            num_units++;
        }
    }
    *count = num_units;
}

/* Lists in units[] the unit_list indices of the first 9 units on square (x, y) of plane, or in
   a tower there, skipping removed units (owner -1), and stores their number in *count. */
void far List_First_9_Units_At(int x, int y, int plane, int *count, int *units)
{
    int num_units;
    register int i;

    num_units = 0;
    for (i = 0; i < unit_count && num_units < MAX_STACK_UNITS; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x && unit_list[i].y == y && unit_list[i].owner != PLAYER_NONE) {
            units[num_units] = i;
            num_units++;
        }
    }
    *count = num_units;
}

/* Lists in units[] the unit_list indices of the units on square (x, y) of plane itself, not
   those in a tower there, skipping removed units (owner -1); *count gets their number. */
void far List_Units_On_Plane_At(int x, int y, int plane, int *count, int *units)
{
    int num_units;
    register int i;

    num_units = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == plane &&
            unit_list[i].x == x && unit_list[i].y == y && unit_list[i].owner != PLAYER_NONE) {
            units[num_units] = i;
            num_units++;
        }
    }
    *count = num_units;
}

/* Lists in units[] the unit_list indices of the units on square (x, y) of plane, or in a tower
   there, skipping removed units (owner -1), and stores their number in *count; as
   List_First_9_Units_At without the limit of 9. Nothing calls it. */
void far Unused_List_Units_At(int x, int y, int plane, int *count, int *units)
{
    int num_units;
    register int i;

    num_units = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x && unit_list[i].y == y && unit_list[i].owner != PLAYER_NONE) {
            units[num_units] = i;
            num_units++;
        }
    }
    *count = num_units;
}

/* Offers Create Outpost when one of the count units has Create Outpost
   and is not undead, and a city may be built where the first stands; returns 1 if so. */
int far Check_Create_Outpost_Action(int count, int *units)
{
    int can_settle, type;
    int unit, i;

    can_settle = 0;
    for (i = 0; i < count && can_settle == 0; i++) {
        unit = units[i];
        type = unit_list[unit].unit_type;
        if ((unit_types[type].abilities & ABILITY_CREATE_OUTPOST) && (unit_list[unit].mutations & MUTATION_UNDEAD) == 0)
            can_settle = 1;
    }
    unit = units[0];
    if (can_settle == 1 && City_Site_Problem(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane) ==
        SITE_PROBLEM_NONE) {
        special_action = SPECIAL_ACTION_OUTPOST;
        return 1;
    }
    return 0;
}

/* Empty; called near the end of the start of the human player's turn (Run_Next_Turn) and of
   a group's move (Move_Group_To_Square). */
void far Empty_Overland_Update_Hook(void)
{
}

/* Empty, and never called. */
void far Unused_Overland_Stub(void)
{
}

/* The magic_nodes index of the node on square (x, y) of plane, or -1 if there is none. */
int far Find_Node_At(int x, int y, int plane)
{
    int node, i;

    node = -1;
    for (i = 0; i < NUM_NODES && node == -1; i++) {
        if (magic_nodes[i].plane == plane &&
            magic_nodes[i].x == x && magic_nodes[i].y == y)
            node = i;
    }
    return node;
}

/* After a stack of count units (unit_list indices in units[]) moves to a square of plane: on a
   tower's square, unless Planar Seal is in effect, they enter the tower, its owner becomes theirs
   and the human player explores it on both planes; elsewhere those that were in a tower leave it
   for plane. Returns 0 for no units, else no value, though declared int. */
int far Enter_Or_Leave_Tower(int count, int *units, int plane)
{
    int unit, on_tower, tower, x, y;
    int i;

    if (count < 1) return 0;
    x = unit_list[units[0]].x;
    y = unit_list[units[0]].y;
    on_tower = 0;
    for (i = 0; i < NUM_TOWERS && on_tower == 0; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y) {
            on_tower = 1;
            tower = i;
        }
    }
    if (on_tower == 1 && Planar_Seal_In_Effect() == 1) on_tower = 0;
    if (on_tower == 1) {
        for (i = 0; i < count; i++) {
            unit = units[i];
            unit_list[unit].in_tower = 1;
        }
        unit = units[0];
        tower_sites[tower].owner = unit_list[unit].owner;
        if (unit_list[unit].owner == human_player) {
            Explore_Square(tower_sites[tower].x, tower_sites[tower].y, PLANE_ARCANUS);
            Explore_Square(tower_sites[tower].x, tower_sites[tower].y, PLANE_MYRROR);
        }
    } else {
        for (i = 0; i < count; i++) {
            unit = units[i];
            if (unit_list[unit].in_tower == 1) {
                unit_list[unit].plane = plane;
                unit_list[unit].in_tower = 0;
            }
        }
    }
}

/* Sets in_tower for every unit: 1 on a tower's square (on either plane), 0 elsewhere, and 0
   everywhere while Planar Seal is in effect. */
void far Update_Units_In_Towers(void)
{
    int sealed;
    int unit, tower;

    sealed = Planar_Seal_In_Effect();
    for (unit = 0; unit < unit_count; unit++) {
        unit_list[unit].in_tower = 0;
        for (tower = 0; tower < NUM_TOWERS; tower++) {
            if (unit_list[unit].x == tower_sites[tower].x &&
                unit_list[unit].y == tower_sites[tower].y) {
                if (sealed == 1)
                    unit_list[unit].in_tower = 0;
                else
                    unit_list[unit].in_tower = 1;
            }
        }
    }
}

/* Disbands a unit, or dismisses a hero (REMOVE_DISMISSED: its items are lost and it can be
   hired again): the unit view's Dismiss button, the fantastic units of a city that rebels, and
   units left at sea when the spell that carried them is turned off. */
void far Disband_Unit(int unit)
{
    Remove_Unit(unit, REMOVE_DISMISSED);
}

/* Gives the human wizard Nature Awareness, when cast or by the magic screen's RVL cheat: explores
   every square of both planes, has every wizard meet every other, puts the enchantment in
   effect, works out the human player's sight anew and redraws the map.
   Changed in CP 1.60 (W041FIX): the human player meets every wizard, but the other wizards no
   longer meet each other. */
void far Apply_Nature_Awareness(void)
{
    int i, j;

    for (j = 0; j < MAP_HEIGHT; j++)
        for (i = 0; i < MAP_WIDTH; i++) {
            square_explored[0][j][i] = 15;
            square_explored[1][j][i] = 15;
        }
    for (i = 0; i < num_players; i++)
        for (j = 0; j < num_players; j++) {
            wizard_records[j].contacted[i] = 1;
            wizard_records[i].contacted[j] = 1;
        }
    wizard_records[human_player].enchantments[GLOBAL_NATURE_AWARENESS] = 1;
    Update_Visible_Squares();
    Reset_Map_Draw();
}

/* Empty, and never called. */
void far Unused_Scouting_Stub(void)
{
}

/* Explores for the human player the squares of plane within scouting range of square (x, y):
   range 1 the square alone, range r the (2r-1)-square block around it, wrapping east-west.
   Returns 0 for range 0 or 1, else no value, though declared int. */
int far Explore_Scouting_Range(int x, int y, int plane, int range)
{
    int row, column, left, top;
    int size, i;    /* size: range, then range - 1, then the block's side */

    size = range;
    if (size == 0) return 0;
    if (size == 1) {
        Explore_Square(x, y, plane);
        return 0;
    }
    size = size - 1;
    top = y - size;
    /* BUG: near the north edge, up to range - 1 rows to the south beyond the scouting range are
       explored too. When top is cut to 0, the rows still run the block's full side, size, from
       it. */
    if (top < 0) top = 0;
    left = x - size;
    if (left < 0) left = left + MAP_WIDTH;
    size = size * 2 + 1;
    for (row = top; row < top + size; row++) {
        if (row < MAP_HEIGHT) {
            for (i = left; i < left + size; i++) {
                if (i >= MAP_WIDTH) column = i - MAP_WIDTH;
                else column = i;
                Explore_Square(column, row, plane);
            }
        }
    }
}

/* The Plane button: turns the map view to the other plane, *plane, taking player's selected units
   along if they can change planes; the view stays if they cannot cross at their square, or if
   Planar Seal is in effect and they could cross or stand on a Tower. */
void far Change_Planes(int player, int *view_x, int *view_y, int *plane)
{
    int old_plane, i, unit, can_change, x, y, range, travel, on_tower;

    path_shown = 0;
    old_plane = *plane;
    *plane = (*plane + 1) % 2;
    can_change = 0;    /* 1 if the selected units can change planes, PLANAR_TRAVEL_SEALED if Planar Seal stops them */
    if (all_units_moved == 0 && num_cur_group_units > 0) {
        can_change = Selected_Units_Can_Change_Planes();
        if (can_change == 1 && Planar_Seal_In_Effect() == 1) {
            Show_Warning("Planar Seal prevents your units from changing planes.");
            *plane = old_plane;
            can_change = PLANAR_TRAVEL_SEALED;
        }
    }
    if (can_change == 1) {
        travel = Check_Planar_Travel(cur_group_units[0].unit, *plane);
        switch (travel) {
        case PLANAR_TRAVEL_BARRED:
            *plane = old_plane;
            Show_Warning("The selected units cannot Planar Travel at this location.");
            Reset_Map_Draw();
            break;
        case PLANAR_TRAVEL_ALLOWED:
            for (i = 0; i < num_cur_group_units; i++) {
                if (cur_group_units[i].selected == 1) {
                    unit = cur_group_units[i].unit;
                    unit_list[unit].plane = *plane;
                }
            }
            unit = cur_group_units[0].unit;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            Select_Group_At_Square(player, view_x, view_y, *plane, x, y);
            range = Group_Scouting_Range(player, x, y, *plane);
            Explore_Scouting_Range(x, y, *plane, range);
            Make_Contacts_In_Scouting_Range(player, x, y, *plane, range);
            Update_Visible_Squares();
            Reset_Map_Draw();
            break;
        }
    } else if (can_change != PLANAR_TRAVEL_SEALED) {
        /* *plane was turned above and nothing since has turned it back, so this is never true:
           a group that cannot change planes stays selected on the plane no longer shown, as the
           Planar Seal test below and the main screen's "cannot move on this plane" warning
           expect. */
        if (*plane == old_plane) {
            *plane = (*plane + 1) % 2;
            num_cur_group_units = 0;
        }
        if (num_cur_group_units > 0 && Planar_Seal_In_Effect() == 1) {
            on_tower = 0;
            unit = cur_group_units[0].unit;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            for (i = 0; i < NUM_TOWERS && on_tower == 0; i++) {
                if (tower_sites[i].x == x && tower_sites[i].y == y)
                    on_tower = 1;
            }
            if (on_tower == 1) {
                *plane = old_plane;
                Show_Warning("Planar Seal prevents your units from changing planes.");
            }
        }
    }
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*view_x, *view_y, *plane);
}

/* Whether the selected units of lead_unit's group may Planar Travel to its square on plane:
   PLANAR_TRAVEL_BARRED if water there they cannot cross, a lair, a city not theirs or Spell Warded, enemy units,
   or more than 9 units together bar the way. */
int far Check_Planar_Travel(int lead_unit, int plane)
{
    int count, x, y, site, warded;
    int units[MAX_STACK_UNITS];
    int move_types[NUM_GROUP_MOVE_TYPES];
    register int unit;
    int result;

    unit = lead_unit;
    result = PLANAR_TRAVEL_ALLOWED;
    Get_Selected_Move_Types(move_types);
    if (Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, plane) == 1) {
        result = PLANAR_TRAVEL_BARRED;
        /* swimming, sailing or flying */
        if (move_types[MOVE_TYPE_SWIMMING] > 0 || move_types[MOVE_TYPE_SAILING] > 0 || move_types[MOVE_TYPE_FLYING] > 0)
            result = PLANAR_TRAVEL_ALLOWED;
    }
    /* BUG: a ship can go through its city's Astral Gate, or by Planar Travel, onto dry land on the
       other plane. Only a square of water is tested against the group's move types, where
       Group_Can_Change_Planes_At, for the computer players, also bars ships that do not fly from
       land. */
    if (result == PLANAR_TRAVEL_ALLOWED) {
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        site = Find_Lair_At(x, y, plane);
        if (site != -1) {
            result = PLANAR_TRAVEL_BARRED;
        } else {
            site = Find_City_On_Square(x, y, plane);
            if (site != -1) {
                /* BUG: a Spell Ward of their own city does not bar units changing planes into it
                   (Shadow Demons Plane Shift into a Death Warded one), but through the human
                   player's Astral Gate it bars them, spearmen too, or not by whatever unit holds a
                   slot of unit_list that has nothing to do with them. count and units are not yet
                   filled when Spell_Ward_Bars_Group is given them, so the wards are tested against
                   what Selected_Units_Can_Change_Planes, called just before, left on the stack: a
                   count of 0, or at an Astral Gate 1, with units[0] a code segment word, which
                   unit_list reads as slot (word mod 2048), differing with the build. */
                warded = Spell_Ward_Bars_Group(site, &count, units);
                if (warded == 1) {
                    result = PLANAR_TRAVEL_BARRED;
                } else if (city_list[site].owner != unit_list[unit].owner) {
                    result = PLANAR_TRAVEL_BARRED;
                } else {
                    List_Owner_Units_At(x, y, plane, unit_list[unit].owner, &count, units);
                    /* BUG: selected units are refused Planar Travel to a square that has room for
                       them but not for the rest of their stack, which stays behind. The test adds
                       num_cur_group_units, the whole group, though only its selected units travel (here and
                       below). Fixed in CP 1.60 (W599FIX). */
                    if (num_cur_group_units + count > MAX_STACK_UNITS)
                        result = PLANAR_TRAVEL_BARRED;
                }
            } else {
                count = 0;
                List_Enemy_Units_At(x, y, plane, unit_list[unit].owner, &count, units);
                if (count > 0) {
                    result = PLANAR_TRAVEL_BARRED;
                } else {
                    count = 0;
                    List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, plane, unit_list[unit].owner,
                        &count, units);
                    if (num_cur_group_units + count > MAX_STACK_UNITS)
                        result = PLANAR_TRAVEL_BARRED;
                }
            }
        }
    }
    return result;
}
