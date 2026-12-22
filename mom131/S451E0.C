/* Find_Fortress_City: the city where a wizard's fortress stands, or -1.
   Find_Summoning_Circle_City: the city where a wizard's summoning circle stands, or -1.
   List_City_Garrison: lists a city's garrison, the units of its owner on its square (at most 9).
   List_Owner_Units_At: lists one wizard's units on a square of a plane (or in a tower there).
   List_Enemy_Units_At: lists the units of every other owner on a square of a plane (or in a tower there).
   List_First_9_Units_At: lists the first 9 units on a square of a plane (or in a tower there).
   List_Units_On_Plane_At: lists the units on a square of a plane, not counting those in a tower.
   List_Units_At: lists the units on a square of a plane (or in a tower there).
   FUN_456D0: checks the listed units for a type flag and sets special_action when their location passes City_Site_Problem.
   FUN_45798: returns without doing anything.
   FUN_4579D: returns without doing anything.
   Find_Node_At: the node on a square of a plane, or -1.
   Enter_Or_Leave_Tower: puts a stack that moved onto a tower's square into the tower, or one that left a tower onto a plane.
   Update_Units_In_Towers: sets every unit's in_tower by whether it stands on a tower's square (none under Planar Seal).
   FUN_45A73: removes the specified battle unit via Remove_Unit with mode 1.
   FUN_45A86: fills both maps with 15, initializes player flags, and refreshes the display.
   FUN_45B1A: returns without doing anything.
   Explore_Scouting_Range: explores the squares within a scouting range of a square, wrapping east-west.
   FUN_45BD4: changes planes, handles selected units and planar seal restrictions, and refreshes the map.
   FUN_45E34: checks whether unit p1's stack can travel to plane p2 at its location, returning -1 if it can and -2 if it is blocked (by an enemy city or units there, an own city's rules, or more than 9 units).
 */
#include "MOM.H"
/* The city_list index of the city where wizard player's fortress stands; -1 if it has fallen,
   or for the neutral player (5). */
int far Find_Fortress_City(register int player)
{
    int city;
    register int i;
    if (player == 5) return -1;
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
   or for the neutral player (5). */
int far Find_Summoning_Circle_City(register int player)
{
    int city;
    register int i;
    if (player == 5) return -1;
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
    register int n;
    n = 0;
    for (i = 0; i < unit_count && n < 9; i++) {
        if (city_list[city].plane == unit_list[i].plane &&
            city_list[city].x == unit_list[i].x &&
            city_list[city].y == unit_list[i].y &&
            unit_list[i].owner == city_list[city].owner) {
            units[n] = i;
            n++;
        }
    }
    *count = n;
}

/* Lists in units[] the unit_list indices of owner's units on square (x, y) of plane, or in a
   tower on that square, and stores their number in *count. */
void far List_Owner_Units_At(int x, int y, int plane, int owner, register int *count, int *units)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x &&
            unit_list[i].y == y &&
            unit_list[i].owner == owner) {
            units[n] = i;
            n++;
        }
    }
    *count = n;
}

/* Lists in units[] the unit_list indices of the units of any owner but owner on square (x, y)
   of plane, or in a tower there, skipping removed units (owner -1); *count gets their number. */
void far List_Enemy_Units_At(int x, int y, int plane, int owner, register int *count, int *units)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x &&
            unit_list[i].y == y &&
            unit_list[i].owner != owner &&
            unit_list[i].owner != -1) {
            units[n] = i;
            n++;
        }
    }
    *count = n;
}

/* Lists in units[] the unit_list indices of the first 9 units on square (x, y) of plane, or in
   a tower there, skipping removed units (owner -1), and stores their number in *count. */
void far List_First_9_Units_At(int x, int y, int plane, register int *count, int *units)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count && n < 9; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x &&
            unit_list[i].y == y &&
            unit_list[i].owner != -1) {
            units[n] = i;
            n++;
        }
    }
    *count = n;
}

/* Lists in units[] the unit_list indices of the units on square (x, y) of plane itself, not
   those in a tower there, skipping removed units (owner -1); *count gets their number. */
void far List_Units_On_Plane_At(int x, int y, int plane, register int *count, int *units)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == plane &&
            unit_list[i].x == x &&
            unit_list[i].y == y &&
            unit_list[i].owner != -1) {
            units[n] = i;
            n++;
        }
    }
    *count = n;
}

/* Lists in units[] the unit_list indices of the units on square (x, y) of plane, or in a tower
   there, skipping removed units (owner -1), and stores their number in *count. */
void far List_Units_At(int x, int y, int plane, register int *count, int *units)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x &&
            unit_list[i].y == y &&
            unit_list[i].owner != -1) {
            units[n] = i;
            n++;
        }
    }
    *count = n;
}

int far FUN_456D0(int count, int *units)
{
    int found, type;
    register int unit, i;
    found = 0;
    for (i = 0; i < count && found == 0; i++) {
        unit = units[i];
        type = unit_list[unit].unit_type;
        if ((unit_types[type].abilities & 0x20) && (unit_list[unit].mutations & 0x20) == 0)
            found = 1;
    }
    unit = units[0];
    if (found == 1 && City_Site_Problem(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane) == 0) {
        special_action = 1;
        return 1;
    }
    return 0;
}

/* Empty; the overland turn code calls it in two places (S46070.C, S46890.C). */
void far FUN_45798(void)
{
}

/* Empty, and never called. */
void far FUN_4579D(void)
{
}

/* The magic_nodes index of the node on square (x, y) of plane, or -1 if there is none. */
int far Find_Node_At(int x, int y, int plane)
{
    register int node, i;
    node = -1;
    for (i = 0; i < 30 && node == -1; i++) {
        if (magic_nodes[i].plane == plane &&
            magic_nodes[i].x == x &&
            magic_nodes[i].y == y)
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
    register int i;

    if (count < 1) return 0;
    x = unit_list[units[0]].x;
    y = unit_list[units[0]].y;
    on_tower = 0;
    for (i = 0; i < 6 && on_tower == 0; i++) {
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
            Explore_Square(tower_sites[tower].x, tower_sites[tower].y, 0);
            Explore_Square(tower_sites[tower].x, tower_sites[tower].y, 1);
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
    register int unit, tower;
    sealed = Planar_Seal_In_Effect();
    for (unit = 0; unit < unit_count; unit++) {
        unit_list[unit].in_tower = 0;
        for (tower = 0; tower < 6; tower++) {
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

void far FUN_45A73(int p1)
{
    Remove_Unit(p1, 1);
}

void far FUN_45A86(void)
{
    register int i, j;
    for (j = 0; j < 40; j++)
        for (i = 0; i < 60; i++) {
            square_explored[0][j][i] = 15;
            square_explored[1][j][i] = 15;
        }
    for (i = 0; i < num_players; i++)
        for (j = 0; j < num_players; j++) {
            wizard_records[j].contacted[i] = 1;
            wizard_records[i].contacted[j] = 1;
        }
    wizard_records[human_player].enchantments[7] = 1;
    FUN_6DA79();
    Reset_Map_Draw();
}

/* Empty, and never called. */
void far FUN_45B1A(void)
{
}

/* Explores for the human player the squares of plane within scouting range of square (x, y):
   range 1 the square alone, range r the (2r-1)-square block around it, wrapping east-west (at the
   north edge the block moves south rather than shrinking). Returns no value, though declared int. */
int far Explore_Scouting_Range(int x, int y, int plane, int range)
{
    int row, column, left, top;
    register int size, i;    /* size: range, then range - 1, then the block's side */
    size = range;
    if (size == 0) return 0;
    if (size == 1) {
        Explore_Square(x, y, plane);
        return 0;
    }
    size = size - 1;
    top = y - size;
    if (top < 0) top = 0;
    left = x - size;
    if (left < 0) left = left + 60;
    size = size * 2 + 1;
    for (row = top; row < top + size; row++) {
        if (row < 40) {
            for (i = left; i < left + size; i++) {
                if (i >= 60) column = i - 60;
                else column = i;
                Explore_Square(column, row, plane);
            }
        }
    }
}

void far FUN_45BD4(int p1, int * p2, int * p3, int * p4)
{
    int old, i, unit, status, x, y, result, choice, found;
    path_shown = 0;
    old = *p4;
    *p4 = (*p4 + 1) % 2;
    status = 0;
    if (all_units_moved == 0 && num_cur_group_units > 0) {
        status = FUN_4A0CE();
        if (status == 1 && Planar_Seal_In_Effect() == 1) {
            FUN_CF636("Planar Seal prevents your units from changing planes.");
            *p4 = old;
            status = 99;
        }
    }
    if (status == 1) {
        choice = FUN_45E34(cur_group_units[0].unit, *p4);
        switch (choice) {
        case -2:
            *p4 = old;
            FUN_CF636("The selected units cannot Planar Travel at this location.");
            Reset_Map_Draw();
            break;
        case -1:
            for (i = 0; i < num_cur_group_units; i++) {
                if (cur_group_units[i].selected == 1) {
                    unit = cur_group_units[i].unit;
                    unit_list[unit].plane = *p4;
                }
            }
            unit = cur_group_units[0].unit;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            FUN_485E9(p1, p2, p3, *p4, x, y);
            result = Group_Scouting_Range(p1, x, y, *p4);
            Explore_Scouting_Range(x, y, *p4, result);
            Make_Contacts_In_Scouting_Range(p1, x, y, *p4, result);
            FUN_6DA79();
            Reset_Map_Draw();
            break;
        }
    } else if (status != 99) {
        if (*p4 == old) {
            *p4 = (*p4 + 1) % 2;
            num_cur_group_units = 0;
        }
        if (num_cur_group_units > 0 && Planar_Seal_In_Effect() == 1) {
            found = 0;
            unit = cur_group_units[0].unit;
            x = unit_list[unit].x;
            y = unit_list[unit].y;
            for (i = 0; i < 6 && found == 0; i++) {
                if (tower_sites[i].x == x && tower_sites[i].y == y)
                    found = 1;
            }
            if (found == 1) {
                *p4 = old;
                FUN_CF636("Planar Seal prevents your units from changing planes.");
            }
        }
    }
    FUN_4E310();
    Clear_Group_Draw_Priority();
    FUN_4DCE7(*p2, *p3, *p4);
}

int far FUN_45E34(int p1, int plane)
{
    int count, x, y, idx, res;
    int list[9];
    int buf[6];
    register int unit;
    register int result;

    unit = p1;
    result = -1;
    Get_Selected_Move_Types(buf);
    if (Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, plane) == 1) {
        result = -2;
        if (buf[3] > 0 || buf[4] > 0 || buf[5] > 0)
            result = -1;
    }
    if (result == -1) {
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        idx = Find_Lair_At(x, y, plane);
        if (idx != -1) {
            result = -2;
        } else {
            idx = Find_City_On_Square(x, y, plane);
            if (idx != -1) {
                res = Spell_Ward_Bars_Group(idx, &count, list);
                if (res == 1) {
                    result = -2;
                } else if (city_list[idx].owner != unit_list[unit].owner) {
                    result = -2;
                } else {
                    List_Owner_Units_At(x, y, plane, unit_list[unit].owner, &count, list);
                    if (num_cur_group_units + count > 9)
                        result = -2;
                }
            } else {
                count = 0;
                List_Enemy_Units_At(x, y, plane, unit_list[unit].owner, &count, list);
                if (count > 0) {
                    result = -2;
                } else {
                    count = 0;
                    List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, plane, unit_list[unit].owner, &count, list);
                    if (num_cur_group_units + count > 9)
                        result = -2;
                }
            }
        }
    }
    return result;
}

