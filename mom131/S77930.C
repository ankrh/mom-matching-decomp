/*
 * FUN_77930: processes units belonging to an owner according to their f_0B, preserving map coordinates and plane.
 * FUN_77EB7: returns the available unit slots at a location if its owner and terrain permit them.
 * FUN_77A15: returns 0 if unit unit_list[p1] has f_07 == 1; otherwise lists via List_Owner_Units_At the units on its square and plane owned by its owner, passes the list to FUN_47FF7 and clears each listed unit's f_0B.
 * FUN_77ADB: lists units on the given unit's square and plane with the same owner, checks them with FUN_77BCA, and clears their f_0B; returns 0 if the given unit's f_07 is 1.
 * FUN_77BA1: lists the selected units and returns the result of checking them with FUN_77BCA.
 * FUN_77BCA: finds the first listed unit with type flag 0x20 and without unit flag 0x20, then checks it with FUN_5B320.
 * FUN_77CDA: skips units with f_07 == 1; otherwise refreshes the map and calls FUN_46C43 with the unit's fields and map position.
 * FUN_77DBA: searches nearby squares for one with available unit slots, returning the slot count and coordinates.
 * FUN_77F8D: searches the 3x3 squares around a unit (wrapping x at 60, skipping y >= 40 and combat_x/combat_y) for a free square accepted by FUN_7813D and moves it there via Enter_Or_Leave_Tower, else calls FUN_96984(unit, 1).
 * FUN_7813D: returns available unit slots at a square if its owner, occupancy and terrain permit the given unit to enter.
 * FUN_783B3: returns 0 if unit's f_07 is 1; otherwise lists the units on its square owned by its owner, totals unit_types[f_05].f_16 (+1 when Unit_Has_Endurance is 1) over those with f_0B == 2, then sets each such unit's f_0B to 3, f_1C to Road_Building_Turns(...) / total and f_1D, f_1E to the square's x, y.
 * FUN_785E8: returns 1 if the units on a square (one owner, under 9) can move to the other plane: the other plane's square must have room, Find_Lair_At and Find_Owned_City_At must return -1 for it, and if Square_Is_Sailable holds some unit must pass Unit_Has_Wind_Walking or every unit one of Unit_Is_Flying/51E11/51D4D/51DB8, else units with type flag f_18 & 2 must pass Unit_Is_Flying.
 * FUN_782C4: decrements a unit's f_09 and clears it and f_0B if it expires or the unit shares its square with another unit.
 */
#include "MOM.H"
int far FUN_77930(int owner)
{
    int x, y, plane;
    int i;

    x = map_view_x;
    y = map_view_y;
    plane = map_plane;
    if (time_stop_player > 0 && owner + 1 != time_stop_player)
        return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == owner) {
            switch (unit_list[i].order) {
            case 9: FUN_77A15(i); break;
            case 8: break;
            case 10: FUN_77ADB(i); break;
            case 2: FUN_783B3(i); goto action;
            case 3: goto action;
            case 11: FUN_782C4(i); break;
            case 16: action: FUN_77CDA(i); break;
            }
        }
    }
    map_view_x = x;
    map_view_y = y;
    map_view_target_x = map_view_x;
    map_view_target_y = map_view_y;
    map_plane = plane;
}

int far FUN_77A15(int unit)
{
    int count;
    int x;
    int y;
    int plane;
    int owner;
    int units[9];
    int i;

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    FUN_47FF7(count, units);
    for (i = 0; i < count; i++)
        unit_list[units[i]].order = 0;
}

int far FUN_77ADB(int unit)
{
    int count;
    int x;
    int y;
    int plane;
    int owner;
    int units[9];
    int i;

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    FUN_77BCA(count, units);
    for (i = 0; i < count; i++)
        unit_list[units[i]].order = 0;
}

int far FUN_77BA1(void)
{
    int count;
    int units[9];

    List_Selected_Group_Units(&count, units);
    return FUN_77BCA(count, units);
}

int far FUN_77BCA(int count, int *units)
{
    int far FUN_5B320();
    int type, found, x, y, plane, value, owner;
    int unit, i;

    found = 0;
    for (i = 0; i < count && found == 0; i++) {
        unit = units[i];
        type = unit_list[unit].unit_type;
        if ((unit_types[type].abilities & 0x20) && (unit_list[unit].mutations & 0x20U) == 0)
            found = 1;
    }
    if (found == 1) {
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        plane = unit_list[unit].plane;
        owner = unit_list[unit].owner;
        value = unit_types[unit_list[unit].unit_type].race;
        if (FUN_5B320(x, y, plane, value, owner, unit) == 1) {
            return 1;
        } else {
            goto done;
        }
    }
done:
    return 0;
}

int far FUN_77CDA(int unit)
{
    int a, b, x, y, plane, owner, ux, uy, result;

    if (unit_list[unit].finished == 1)
        return 0;
    FUN_4A5D0();
    FUN_4A5FE();
    a = unit_list[unit].dest_x;
    b = unit_list[unit].dest_y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    ux = unit_list[unit].x;
    uy = unit_list[unit].y;
    x = map_view_x;
    y = map_view_y;
    map_view_x = x;
    map_view_y = y;
    result = FUN_46C43(owner, unit, a, b, &x, &y, plane);
}

int far FUN_77DBA(int x, int y, int plane, int owner, int *out_x, int *out_y)
{
    int y0, x0, range, wx, found, result, nx, ny;
    register int j, i;

    y0 = y - 1;
    if (y0 < 0) y0 = 0;
    x0 = x - 1;
    if (x0 < 0) x0 = x0 + 60;
    range = 3;
    found = 0;
    result = 0;
    for (j = y0; j < y0 + range && found == 0; j++) {
        if (j >= 40) continue;
        for (i = x0; i < x0 + range && found == 0; i++) {
            result = 0;
            if (i >= 60) wx = i - 60;
            else wx = i;
            if (Find_Lair_At(wx, j, plane) == -1 && Find_Owned_City_At(wx, j, plane, owner) == -1) {
                result = FUN_77EB7(wx, j, plane, owner);
                if (result > 0) {
                    found = 1;
                    nx = wx;
                    ny = j;
                }
            }
        }
    }
    *out_x = nx;
    *out_y = ny;
    return result;
}

int far FUN_77EB7(int x, int y, int plane, int owner)
{
    int count, result, found, units[9];
    int i, allowed;

    List_First_9_Units_At(x, y, plane, &count, units);
    if (count > 0) {
        if (unit_list[units[0]].owner != owner)
            return 0;
        if (count >= 9)
            return 0;
    }
    allowed = 0;
    result = 0;
    if (Square_Is_Sailable(x, y, plane) == 1)
        allowed = 0;
    else
        allowed = 1;
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            found = 1;
    }
    if (found == 1)
        allowed = 0;
    if (allowed == 1)
        result = 9 - count;
    return result;
}

void far FUN_77F8D(int unit)
{
    int i, y0, x0, range, wx, found, result, x, y, plane, owner, nx, ny;
    int units[2];
    int j;

    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    y0 = y - 1;
    if (y0 < 0)
        y0 = 0;
    x0 = x - 1;
    if (x0 < 0)
        x0 = x0 + 60;
    range = 3;
    found = 0;
    result = 0;
    for (j = y0; j < y0 + range && found == 0; j++) {
        if (j >= 40)
            continue;
        for (i = x0; i < x0 + range && found == 0; i++) {
            if (i >= 60)
                wx = i - 60;
            else
                wx = i;
            if (wx == combat_x && j == combat_y)
                continue;
            if (Find_Lair_At(wx, j, plane) == -1 && Find_Owned_City_At(wx, j, plane, owner) == -1) {
                result = FUN_7813D(wx, j, plane, owner, unit);
                if (result > 0) {
                    found = 1;
                    nx = wx;
                    ny = j;
                }
            }
        }
    }
    if (result > 0) {
        unit_list[unit].x = nx;
        unit_list[unit].y = ny;
        units[0] = unit;
        Enter_Or_Leave_Tower(1, units, unit_list[unit].plane);
    } else {
        FUN_96984(unit, 1);
    }
}

int far FUN_7813D(int x, int y, int plane, int owner, int unit)
{
    int count, result, found, other, units[9];
    register int i, allowed;

    List_First_9_Units_At(x, y, plane, &count, units);
    if (count > 0) {
        if (unit_list[units[0]].owner != owner) return 0;
        if (count >= 9) return 0;
    }
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y) return 0;
    }
    allowed = 0;
    result = 0;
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
            if (Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1)
                allowed = 1;
        }
    } else {
        if (unit_types[unit_list[unit].unit_type].movement_flags & 2) {
            if (Unit_Is_Flying(unit) == 1) allowed = 1;
            else allowed = 0;
        } else allowed = 1;
    }
    if (allowed == 1) result = 9 - count;
    return result;
}

int far FUN_782C4(int unit)
{
    int count, x, y, plane, owner, units[9];

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    unit_list[unit].dest_x = unit_list[unit].dest_x - 1;
    if (unit_list[unit].dest_x < 1 || count > 1) {
        unit_list[unit].order = 0;
        unit_list[unit].dest_x = 0;
    }
}

int far FUN_783B3(int unit)
{
    int result, f9, fA, x, y, plane, owner, count, total, units[9];
    register int i;

    if (unit_list[unit].finished == 1)
        return 0;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    f9 = unit_list[unit].dest_x;
    fA = unit_list[unit].dest_y;
    owner = unit_list[unit].owner;
    List_Owner_Units_At(x, y, plane, owner, &count, units);
    result = FUN_C5E36(x, y, f9, fA, plane, path_x, path_y);
    total = 0;
    for (i = 0; i < count; i++) {
        if (unit_list[units[i]].order == 2) {
            total = total + unit_types[unit_list[units[i]].unit_type].construction;
            if (Unit_Has_Endurance(units[i]) == 1)
                total++;
        }
    }
    for (i = 0; i < count; i++) {
        if (unit_list[units[i]].order == 2) {
            unit_list[units[i]].order = 3;
            unit_list[units[i]].road_turns_left = Road_Building_Turns(path_x[0], path_y[0], plane);
            unit_list[units[i]].road_turns_left = unit_list[units[i]].road_turns_left / total;
            unit_list[units[i]].road_from_x = x;
            unit_list[units[i]].road_from_y = y;
        }
    }
}

int far FUN_785E8(int x, int y, int plane)
{
    int count;
    int other_count;
    int unused;
    int found;
    int unit;
    int owner;
    int other_plane;
    int units[9];
    int other_units[9];
    int result;
    int i;

    if (Planar_Seal_In_Effect() == 1)
        return 0;
    List_Units_On_Plane_At(x, y, plane, &count, units);
    if (count < 1)
        return 0;
    owner = unit_list[units[0]].owner;
    if (count > 0) {
        if (unit_list[units[0]].owner != owner)
            return 0;
        if (count >= 9)
            return 0;
    }
    other_plane = 1 - plane;
    List_Units_On_Plane_At(x, y, other_plane, &other_count, other_units);
    if (other_count > 0) {
        if (unit_list[other_units[0]].owner != owner)
            return 0;
        if (other_count > 9)
            return 0;
        if (other_count + count > 9)
            return 0;
    }
    if (Find_Lair_At(x, y, other_plane) != -1)
        return 0;
    if (Find_Owned_City_At(x, y, other_plane, owner) != -1)
        return 0;
    result = 0;
    unused = 0;
    if (Square_Is_Sailable(x, y, other_plane) == 1) {
        found = 0;
        for (i = 0; i < count; i++) {
            if (Unit_Has_Wind_Walking(units[i]) == 1) {
                result = 1;
                found = 1;
            }
        }
        if (!found) {
            found = 0;
            for (i = 0; i < other_count && found == 0; i++) {
                unit = other_units[i];
                if (unit != -1 && Unit_Has_Wind_Walking(unit) == 1) {
                    result = 1;
                    found = 1;
                }
            }
            if (!found) {
                for (i = 0; i < count; i++) {
                    if (Unit_Is_Flying(units[i]) == 1 || Items_Give_Flight(units[i]) == 1
                        || Unit_Can_Swim(units[i]) == 1 || Items_Give_Water_Walking(units[i]) == 1)
                        result = 1;
                    else
                        return 0;
                }
            }
        }
    } else {
        result = 1;
        for (i = 0; i < count && result == 1; i++) {
            if (unit_types[unit_list[units[i]].unit_type].movement_flags & 2) {
                if (Unit_Is_Flying(units[i]) == 1)
                    result = 1;
                else
                    result = 0;
            } else
                result = 1;
        }
    }
    return result;
}

