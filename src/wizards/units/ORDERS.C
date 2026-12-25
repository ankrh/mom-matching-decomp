/*
 * Carrying out units' orders on the overland map: going to a square, building roads and outposts,
 * melding and waiting; and the room left on a square.
 */
#include "GLOBALS.H"
/* In the AI turn, carries out the standing orders of owner's units (a computer player or the
   neutral player): meld, Create Outpost, build road, go to and move, and the AI's wait; the map
   view and plane are kept. Returns 0 if Time Stop leaves owner out, else falls off the end.
   Changed in CP 1.60 (W464FIX): after carrying out the orders it redraws the map view's squares
   where the view is put back. */
int far Carry_Out_Unit_Orders(int owner)
{
    int view_x, view_y, plane;
    int i;

    view_x = map_view_x;
    view_y = map_view_y;
    plane = map_plane;
    if (time_stop_player > 0 && owner + 1 != time_stop_player)
        return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == owner) {
            switch (unit_list[i].order) {
            case ORDER_MELD: Carry_Out_Meld_Order(i); break;
            case ORDER_PURIFY: break;
            case ORDER_SETTLE: Carry_Out_Create_Outpost_Order(i); break;
            case ORDER_BUILD_ROAD: Start_Road_Building(i); Continue_Unit_Move(i); break;
            case ORDER_GO_TO: Continue_Unit_Move(i); break;
            case ORDER_AI_WAIT: Count_Down_AI_Wait(i); break;
            case ORDER_MOVE: Continue_Unit_Move(i); break;
            }
        }
    }
    map_view_x = view_x;
    map_view_y = view_y;
    map_view_target_x = map_view_x;
    map_view_target_y = map_view_y;
    map_plane = plane;
}

/* Order 9, meld: unless the unit's turn is over, has its owner's units on its square meld one
   of them with the node there, and clears their orders. Falls off the end; no caller uses it. */
int far Carry_Out_Meld_Order(int unit)
{
    int count;
    int x;
    int y;
    int plane;
    int owner;
    int units[MAX_STACK_UNITS];
    int i;

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    Meld_Spirit_Of_Group(count, units);
    for (i = 0; i < count; i++)
        unit_list[units[i]].order = ORDER_NONE;
}

/* Order 10, Create Outpost: unless the unit's turn is over, has its owner's units on its square
   found an outpost with their first Settlers (Group_Create_Outpost), and clears their orders, founded or not.
   Falls off the end; no caller uses it. */
int far Carry_Out_Create_Outpost_Order(int unit)
{
    int count;
    int x;
    int y;
    int plane;
    int owner;
    int units[MAX_STACK_UNITS];
    int i;

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    Group_Create_Outpost(count, units);
    for (i = 0; i < count; i++)
        unit_list[units[i]].order = ORDER_NONE;
}

/* The Build button: has the selected units found an outpost with their first Settlers
   (Group_Create_Outpost). Returns 1 if one was founded, else 0. */
int far Selected_Units_Create_Outpost(void)
{
    int count;
    int units[MAX_STACK_UNITS];

    List_Selected_Group_Units(&count, units);
    return Group_Create_Outpost(count, units);
}

/* Has the first of the count units listed in units that can Create Outpost and is not undead
   found an outpost of its race on its square. Returns 1 if one was founded, else 0. */
int far Group_Create_Outpost(int count, int *units)
{
    int type, found, x, y, plane, race, owner;
    int unit, i;

    found = 0;
    for (i = 0; i < count && found == 0; i++) {
        unit = units[i];
        type = unit_list[unit].unit_type;
        if ((unit_types[type].abilities & ABILITY_CREATE_OUTPOST) && (unit_list[unit].mutations & MUTATION_UNDEAD) == 0)
            found = 1;
    }
    if (found == 1) {
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        plane = unit_list[unit].plane;
        owner = unit_list[unit].owner;
        race = unit_types[unit_list[unit].unit_type].race;
        if (Found_Outpost(x, y, plane, race, owner, unit) == 1)
            return 1;
        else
            return 0;
    }
    return 0;
}

/* Orders 3 and 16, go to and move, for a computer player's or the neutral units: unless its turn
   is over, moves the unit and its owner's others ordered with it on toward dest_x, dest_y. */
int far Continue_Unit_Move(int unit)
{
    int dest_x, dest_y, view_x, view_y, plane, owner, unused_unit_x, unused_unit_y, unused_moved;

    if (unit_list[unit].finished == 1)
        return 0;
    Reset_Screen_Space();
    Build_Main_Screen_Minimap();
    dest_x = unit_list[unit].dest_x;
    dest_y = unit_list[unit].dest_y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    unused_unit_x = unit_list[unit].x;  /* unit_x, unit_y and moved are never read */
    unused_unit_y = unit_list[unit].y;
    view_x = map_view_x;
    view_y = map_view_y;
    map_view_x = view_x;
    map_view_y = view_y;
    unused_moved = Continue_Group_Move(owner, unit, dest_x, dest_y, &view_x, &view_y, plane);
}

/* Searches the 3x3 squares round (x, y) of plane, row by row, for one without a lair or owner's
   city that Land_Square_Room gives owner's land units room on. Returns that room, else 0;
   *found_x, *found_y get the square, or garbage when none is found. */
int far Unused_Find_Land_Square_Near(int x, int y, int plane, int owner, int *found_x, int *found_y)
{
    int top, left, size, square_x, found, room, nearby_x, nearby_y;
    int row, column;

    top = y - 1;
    if (top < 0) top = 0;
    left = x - 1;
    if (left < 0) left = left + MAP_WIDTH;  /* the map wraps east to west */
    size = 3;
    found = 0;
    room = 0;
    for (row = top; row < top + size && found == 0; row++) {
        if (row >= MAP_HEIGHT) continue;
        for (column = left; column < left + size && found == 0; column++) {
            room = 0;
            if (column >= MAP_WIDTH) square_x = column - MAP_WIDTH;
            else square_x = column;
            if (Find_Lair_At(square_x, row, plane) == -1 && Find_Owned_City_At(square_x, row, plane, owner) == -1) {
                room = Land_Square_Room(square_x, row, plane, owner);
                if (room > 0) {
                    found = 1;
                    nearby_x = square_x;
                    nearby_y = row;
                }
            }
        }
    }
    *found_x = nearby_x;
    *found_y = nearby_y;
    return room;
}

/* The room owner's land units have on square (x, y) of plane: 9 less the units there, or 0 if
   they are another wizard's, already 9, or the square is water or a tower's. */
int far Land_Square_Room(int x, int y, int plane, int owner)
{
    int count, room, is_tower, units[MAX_STACK_UNITS];
    int i, allowed;

    List_First_9_Units_At(x, y, plane, &count, units);
    if (count > 0) {
        if (unit_list[units[0]].owner != owner)
            return 0;
        if (count >= MAX_STACK_UNITS)
            return 0;
    }
    allowed = 0;
    room = 0;
    if (Square_Is_Sailable(x, y, plane) == 1)
        allowed = 0;
    else
        allowed = 1;
    is_tower = 0;
    for (i = 0; i < NUM_TOWERS && is_tower == 0; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            is_tower = 1;
    }
    if (is_tower == 1)
        allowed = 0;
    if (allowed == 1)
        room = 9 - count;
    return room;
}

/* Moves a unit its square has no room for (a group grown past 9) to the first square, row by row,
   of the 3x3 around it, not the combat's square (combat_x, combat_y, -1 outside combat), without
   a lair or its owner's city, that has room for it; with no such square the unit is lost
   (Remove_Unit mode 1). */
void far Move_Unit_Nearby_Or_Remove(int unit)
{
    int column, top, left, size, square_x, found, room, x, y, plane, owner, nearby_x, nearby_y;
    int units[2];
    int row;

    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    top = y - 1;
    /* BUG: a unit pushed off a full square on the map's top row can land two squares away. The
       first of the three rows is moved from -1 to 0, but three are still tried, so row 2 is too. */
    if (top < 0)
        top = 0;
    left = x - 1;
    if (left < 0)
        left = left + MAP_WIDTH;  /* the map wraps east to west */
    size = 3;
    found = 0;
    room = 0;
    for (row = top; row < top + size && found == 0; row++) {
        if (row >= MAP_HEIGHT)
            continue;
        for (column = left; column < left + size && found == 0; column++) {
            if (column >= MAP_WIDTH)
                square_x = column - MAP_WIDTH;
            else
                square_x = column;
            if (square_x == combat_x && row == combat_y)
                continue;
            if (Find_Lair_At(square_x, row, plane) == -1 && Find_Owned_City_At(square_x, row, plane, owner) == -1) {
                room = Square_Room_For_Unit(square_x, row, plane, owner, unit);
                if (room > 0) {
                    found = 1;
                    nearby_x = square_x;
                    nearby_y = row;
                }
            }
        }
    }
    if (room > 0) {
        unit_list[unit].x = nearby_x;
        unit_list[unit].y = nearby_y;
        units[0] = unit;
        Enter_Or_Leave_Tower(1, units, unit_list[unit].plane);
    } else {
        Remove_Unit(unit, REMOVE_DISMISSED);
    }
}

/* The room for owner's unit on square (x, y) of plane: 9 less the units there, or 0 if they are
   another wizard's, already 9, or it may not stand there. A tower's square is barred; water needs
   Wind Walking in the unit or a unit there, flight or crossing water; a ship needs flight on land. */
int far Square_Room_For_Unit(int x, int y, int plane, int owner, int unit)
{
    int count, room, found, other, units[MAX_STACK_UNITS];
    int i, allowed;

    List_First_9_Units_At(x, y, plane, &count, units);
    if (count > 0) {
        if (unit_list[units[0]].owner != owner) return 0;
        if (count >= MAX_STACK_UNITS) return 0;
    }
    found = 0;  /* stays 0: the loop leaves by return */
    for (i = 0; i < NUM_TOWERS && found == 0; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y) return 0;
    }
    allowed = 0;
    room = 0;
    if (Square_Is_Sailable(x, y, plane) == 1) {
        found = 0;
        if (Unit_Has_Wind_Walking(unit) == 1) {
            allowed = 1;
            found = 1;
        }
        if (!found) {
            found = 0;
            for (i = 0; i < count && found == 0; i++) {
                other = units[i];
                if (other != -1 && Unit_Has_Wind_Walking(other) == 1) {
                    allowed = 1;
                    found = 1;
                }
            }
        }
        if (!allowed) {
            /* BUG: a non-corporeal unit, such as one under Wraith Form, pushed out of a full stack
               is never put on water nearby, and is lost when only water has room for it, though it
               walks on water. Neither Unit_Is_Flying nor Unit_Can_Cross_Water counts
               Unit_Is_Non_Corporeal. Fixed in CP 1.60 (W433FIX). */
            if (Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1)
                allowed = 1;
        }
    } else {
        if (unit_types[unit_list[unit].unit_type].movement_flags & ABILITY_SAILING) {
            if (Unit_Is_Flying(unit) == 1) allowed = 1;
            else allowed = 0;
        } else allowed = 1;
    }
    if (allowed == 1) room = 9 - count;
    return room;
}

/* Order 11, the AI's wait: counts down the turns left in dest_x (AI_Order_Wait sets 10) and ends
   the order when they run out or another of its owner's units joins it on its square. */
int far Count_Down_AI_Wait(int unit)
{
    int count, x, y, plane, owner, units[MAX_STACK_UNITS];

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    unit_list[unit].dest_x -= 1;
    if (unit_list[unit].dest_x < 1 || count > 1) {
        unit_list[unit].order = ORDER_NONE;
        unit_list[unit].dest_x = 0;
    }
}

/* Order 2, build road (set by AI_Order_Build_Road): unless its turn is over, sets the unit and its
   owner's others on its square with that order building a road to dest_x, dest_y (order 3), the
   first path square's turns divided by their total Construction (Endurance adds 1). */
int far Start_Road_Building(int unit)
{
    int unused_path_length, dest_x, dest_y, x, y, plane, owner, count, construction_total, units[MAX_STACK_UNITS];
    int i;

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    dest_x = unit_list[unit].dest_x;
    dest_y = unit_list[unit].dest_y;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    unused_path_length = Find_Road_Building_Path(x, y, dest_x, dest_y, plane, path_x, path_y);  /* never read */
    construction_total = 0;
    for (i = 0; i < count; i++) {
        if (unit_list[units[i]].order == ORDER_BUILD_ROAD) {
            construction_total = construction_total + unit_types[unit_list[units[i]].unit_type].construction;
            if (Unit_Has_Endurance(units[i]) == 1)
                construction_total++;
        }
    }
    for (i = 0; i < count; i++) {
        if (unit_list[units[i]].order == ORDER_BUILD_ROAD) {
            unit_list[units[i]].order = ORDER_GO_TO;
            /* BUG: a computer player's units take the wrong time over their road's first square:
               from Grasslands toward Mountains, the Mountains' turns. path_x[0], path_y[0] is the
               square after the one they stand on and build first. Fixed in CP 1.60 (W588FIX). */
            unit_list[units[i]].road_turns_left = Road_Building_Turns(path_x[0], path_y[0], plane);
            unit_list[units[i]].road_turns_left /= construction_total;
            unit_list[units[i]].road_from_x = x;
            unit_list[units[i]].road_from_y = y;
        }
    }
}

/* Returns 1 if the group on square (x, y) of plane may stand on the same square of the other
   plane, as through a tower or Astral Gate, else 0: not under Planar Seal, with room for it there
   among its own units, no lair or its owner's city, and on water Wind Walking in the group or a
   unit there, or every unit able to fly or cross water; on land a ship must fly. */
int far Group_Can_Change_Planes_At(int x, int y, int plane)
{
    int count;
    int other_count;
    int unused;  /* set to 0 and never read */
    int found;
    int unit;
    int owner;
    int other_plane;
    int units[MAX_STACK_UNITS];
    int other_units[MAX_STACK_UNITS];
    int allowed;
    int i;

    if (Planar_Seal_In_Effect() == 1)
        return 0;
    List_Units_On_Plane_At(x, y, plane, &count, units);
    if (count < 1)
        return 0;
    owner = unit_list[units[0]].owner;
    if (count > 0) {  /* always so, and the owner always matches */
        if (unit_list[units[0]].owner != owner)
            return 0;
        /* BUG: a computer player's stack of nine units never crosses to the other plane, through
           a tower or its city's Astral Gate. count >= 9 returns 0 where > 9 was meant, as the
           tests of the other plane below show. Fixed in CP 1.60 (W593FIX). */
        if (count >= MAX_STACK_UNITS)
            return 0;
    }
    other_plane = 1 - plane;
    List_Units_On_Plane_At(x, y, other_plane, &other_count, other_units);
    if (other_count > 0) {
        if (unit_list[other_units[0]].owner != owner)
            return 0;
        if (other_count > MAX_STACK_UNITS)
            return 0;
        if (other_count + count > MAX_STACK_UNITS)
            return 0;
    }
    if (Find_Lair_At(x, y, other_plane) != -1)
        return 0;
    /* BUG: a computer player's group never crosses to the other plane onto a city of its own
       there, but crosses onto another wizard's unguarded city, standing in it without taking it.
       Find_Owned_City_At with owner finds only the group's own cities, where another wizard's
       was meant. Fixed in CP 1.60 (W341AI). */
    if (Find_Owned_City_At(x, y, other_plane, owner) != -1)
        return 0;
    allowed = 0;
    unused = 0;
    if (Square_Is_Sailable(x, y, other_plane) == 1) {
        found = 0;
        for (i = 0; i < count; i++) {
            if (Unit_Has_Wind_Walking(units[i]) == 1) {
                allowed = 1;
                found = 1;
            }
        }
        if (!found) {
            found = 0;
            for (i = 0; i < other_count && found == 0; i++) {
                unit = other_units[i];
                if (unit != -1 && Unit_Has_Wind_Walking(unit) == 1) {
                    allowed = 1;
                    found = 1;
                }
            }
            if (!found) {
                for (i = 0; i < count; i++) {
                    if (Unit_Is_Flying(units[i]) == 1 || Items_Give_Flight(units[i]) == 1
                        || Unit_Can_Swim(units[i]) == 1 || Items_Give_Water_Walking(units[i]) == 1)
                        allowed = 1;
                    else
                        return 0;
                }
            }
        }
    } else {
        allowed = 1;
        for (i = 0; i < count && allowed == 1; i++) {
            if (unit_types[unit_list[units[i]].unit_type].movement_flags & ABILITY_SAILING) {
                if (Unit_Is_Flying(units[i]) == 1)
                    allowed = 1;
                else
                    allowed = 0;
            } else
                allowed = 1;
        }
    }
    return allowed;
}

