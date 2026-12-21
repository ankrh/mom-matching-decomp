/* FUN_451E0: finds the first record matching an active entry's coordinates and plane.
   FUN_452A0: finds the first record matching a player's coordinates and plane.
   FUN_4533A: lists in p3 (up to 9) the unit_list records at city city_list[p1]'s coordinates and plane owned by its owner f_12, storing the count in *p2.
   FUN_453FB: lists in p6 the unit_list records at (p1, p2) owned by p4 on plane p3 (or with f_14 == 1), storing the count in *p5.
   FUN_4548C: lists in p6 the unit_list records at (p1, p2) on plane p3 (or with f_14 == 1), excluding owner p4 and unowned records, storing the count in *p5.
   FUN_45534: lists up to 9 owned unit_list records at (p1, p2) on plane p3 (or with f_14 == 1) in p5, storing the count in *p4.
   FUN_455C7: lists owned unit_list records at (p1, p2) on plane p3 in p5, storing the count in *p4.
   FUN_45642: lists owned unit_list records at (p1, p2) on plane p3 (or with f_14 == 1) in p5, storing the count in *p4.
   FUN_456D0: checks the listed units for a type flag and sets special_action when their location passes FUN_5BEBE.
   FUN_45798: returns without doing anything.
   FUN_4579D: returns without doing anything.
   FUN_457A2: finds the first magic_nodes record matching coordinates and plane.
   FUN_45805: if the first of p1 units in p2 stands on one of the six tower_sites records (and FUN_4A4FB() != 1), flags the units (f_14 = 1) and gives the record the unit's owner, revealing it via FUN_4E9B0 for human_player; otherwise moves flagged units to plane p3 and clears their flag.
   FUN_459C4: updates unit plane flags for coordinates matching the six tower_sites records.
   FUN_45A73: removes the specified battle unit via FUN_96984 with mode 1.
   FUN_45A86: fills both maps with 15, initializes player flags, and refreshes the display.
   FUN_45B1A: returns without doing anything.
   FUN_45B1F: calls FUN_4E9B0 for a square around the given coordinates, wrapping horizontally and clipping vertically.
   FUN_45BD4: changes planes, handles selected units and planar seal restrictions, and refreshes the map.
   FUN_45E34: checks whether unit p1's stack can travel to plane p2 at its location, returning -1 if it can and -2 if it is blocked (by an enemy city or units there, an own city's rules, or more than 9 units).
 */
#include "MOM.H"
int far FUN_451E0(register int p1)
{
    int found;
    register int i;
    if (p1 == 5) return -1;
    found = -1;
    for (i = 0; i < city_count && found == -1; i++) {
        if (wizard_fortresses[p1].active == 1 &&
            wizard_fortresses[p1].plane == city_list[i].plane &&
            wizard_fortresses[p1].x == city_list[i].x &&
            wizard_fortresses[p1].y == city_list[i].y)
            found = i;
    }
    return found;
}

int far FUN_452A0(register int p1)
{
    int found;
    register int i;
    if (p1 == 5) return -1;
    found = -1;
    for (i = 0; i < city_count && found == -1; i++) {
        if (city_list[i].plane == wizard_records[p1].summoning_circle_plane &&
            city_list[i].x == wizard_records[p1].summoning_circle_x &&
            city_list[i].y == wizard_records[p1].summoning_circle_y)
            found = i;
    }
    return found;
}

void far FUN_4533A(int p1, int * p2, int * p3)
{
    register int i;
    register int n;
    n = 0;
    for (i = 0; i < unit_count && n < 9; i++) {
        if (city_list[p1].plane == unit_list[i].plane &&
            city_list[p1].x == unit_list[i].x &&
            city_list[p1].y == unit_list[i].y &&
            unit_list[i].owner == city_list[p1].owner) {
            p3[n] = i;
            n++;
        }
    }
    *p2 = n;
}

void far FUN_453FB(int p1, int p2, int p3, int p4, register int * p5, int * p6)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == p3 || unit_list[i].in_tower == 1) &&
            unit_list[i].x == p1 &&
            unit_list[i].y == p2 &&
            unit_list[i].owner == p4) {
            p6[n] = i;
            n++;
        }
    }
    *p5 = n;
}

void far FUN_4548C(int p1, int p2, int p3, int p4, register int *p5, int *p6)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == p3 || unit_list[i].in_tower == 1) &&
            unit_list[i].x == p1 &&
            unit_list[i].y == p2 &&
            unit_list[i].owner != p4 &&
            unit_list[i].owner != -1) {
            p6[n] = i;
            n++;
        }
    }
    *p5 = n;
}

void far FUN_45534(int p1, int p2, int p3, register int * p4, int * p5)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count && n < 9; i++) {
        if ((unit_list[i].plane == p3 || unit_list[i].in_tower == 1) &&
            unit_list[i].x == p1 &&
            unit_list[i].y == p2 &&
            unit_list[i].owner != -1) {
            p5[n] = i;
            n++;
        }
    }
    *p4 = n;
}

void far FUN_455C7(int p1, int p2, int p3, register int *p4, int *p5)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == p3 &&
            unit_list[i].x == p1 &&
            unit_list[i].y == p2 &&
            unit_list[i].owner != -1) {
            p5[n] = i;
            n++;
        }
    }
    *p4 = n;
}

void far FUN_45642(int p1, int p2, int p3, register int *p4, int *p5)
{
    register int n;
    register int i;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == p3 || unit_list[i].in_tower == 1) &&
            unit_list[i].x == p1 &&
            unit_list[i].y == p2 &&
            unit_list[i].owner != -1) {
            p5[n] = i;
            n++;
        }
    }
    *p4 = n;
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
    if (found == 1 && FUN_5BEBE(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane) == 0) {
        special_action = 1;
        return 1;
    }
    return 0;
}

void far FUN_45798(void)
{
}

void far FUN_4579D(void)
{
}

int far FUN_457A2(int p1, int p2, int p3)
{
    register int found, i;
    found = -1;
    for (i = 0; i < 30 && found == -1; i++) {
        if (magic_nodes[i].plane == p3 &&
            magic_nodes[i].x == p1 &&
            magic_nodes[i].y == p2)
            found = i;
    }
    return found;
}

int far FUN_45805(int count, int *units, int plane)
{
    int unit, found, idx, x, y;
    register int i;

    if (count < 1) return 0;
    x = unit_list[units[0]].x;
    y = unit_list[units[0]].y;
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y) {
            found = 1;
            idx = i;
        }
    }
    if (found == 1 && FUN_4A4FB() == 1) found = 0;
    if (found == 1) {
        for (i = 0; i < count; i++) {
            unit = units[i];
            unit_list[unit].in_tower = 1;
        }
        unit = units[0];
        tower_sites[idx].owner = unit_list[unit].owner;
        if (unit_list[unit].owner == human_player) {
            FUN_4E9B0(tower_sites[idx].x, tower_sites[idx].y, 0);
            FUN_4E9B0(tower_sites[idx].x, tower_sites[idx].y, 1);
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

void far FUN_459C4(void)
{
    int status;
    register int i, j;
    status = FUN_4A4FB();
    for (i = 0; i < unit_count; i++) {
        unit_list[i].in_tower = 0;
        for (j = 0; j < 6; j++) {
            if (unit_list[i].x == tower_sites[j].x &&
                unit_list[i].y == tower_sites[j].y) {
                if (status == 1)
                    unit_list[i].in_tower = 0;
                else
                    unit_list[i].in_tower = 1;
            }
        }
    }
}

void far FUN_45A73(int p1)
{
    FUN_96984(p1, 1);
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
    FUN_D24E0();
}

void far FUN_45B1A(void)
{
}

int far FUN_45B1F(int p1, int p2, int p3, int p4)
{
    int y, x, startx, starty;
    register int radius, i;
    radius = p4;
    if (radius == 0) return 0;
    if (radius == 1) {
        FUN_4E9B0(p1, p2, p3);
        return 0;
    }
    radius = radius - 1;
    starty = p2 - radius;
    if (starty < 0) starty = 0;
    startx = p1 - radius;
    if (startx < 0) startx = startx + 60;
    radius = radius * 2 + 1;
    for (y = starty; y < starty + radius; y++) {
        if (y < 40) {
            for (i = startx; i < startx + radius; i++) {
                if (i >= 60) x = i - 60;
                else x = i;
                FUN_4E9B0(x, y, p3);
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
        if (status == 1 && FUN_4A4FB() == 1) {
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
            FUN_D24E0();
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
            result = FUN_4614F(p1, x, y, *p4);
            FUN_45B1F(x, y, *p4, result);
            FUN_7216E(p1, x, y, *p4, result);
            FUN_6DA79();
            FUN_D24E0();
            break;
        }
    } else if (status != 99) {
        if (*p4 == old) {
            *p4 = (*p4 + 1) % 2;
            num_cur_group_units = 0;
        }
        if (num_cur_group_units > 0 && FUN_4A4FB() == 1) {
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
    FUN_4E3F2();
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
    FUN_51540(buf);
    if (FUN_ED6A5(unit_list[unit].x, unit_list[unit].y, plane) == 1) {
        result = -2;
        if (buf[3] > 0 || buf[4] > 0 || buf[5] > 0)
            result = -1;
    }
    if (result == -1) {
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        idx = FUN_61F20(x, y, plane);
        if (idx != -1) {
            result = -2;
        } else {
            idx = FUN_73F83(x, y, plane);
            if (idx != -1) {
                res = FUN_74096(idx, &count, list);
                if (res == 1) {
                    result = -2;
                } else if (city_list[idx].owner != unit_list[unit].owner) {
                    result = -2;
                } else {
                    FUN_453FB(x, y, plane, unit_list[unit].owner, &count, list);
                    if (num_cur_group_units + count > 9)
                        result = -2;
                }
            } else {
                count = 0;
                FUN_4548C(x, y, plane, unit_list[unit].owner, &count, list);
                if (count > 0) {
                    result = -2;
                } else {
                    count = 0;
                    FUN_453FB(unit_list[unit].x, unit_list[unit].y, plane, unit_list[unit].owner, &count, list);
                    if (num_cur_group_units + count > 9)
                        result = -2;
                }
            }
        }
    }
    return result;
}

