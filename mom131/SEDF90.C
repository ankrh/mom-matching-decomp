/*
   FUN_EDF90: sets f_0B of every unit at ai_own_groups[n]'s x, y, plane to 10 (type flag 0x20) or 1, then sets ai_own_groups[n].f_04 to -1.
   FUN_EE083: sets f_0B of every unit at ai_own_groups[n]'s x, y, plane to 8, then sets ai_own_groups[n].f_04 to -1.
   FUN_EE13E: if FUN_F0909 allows it, sets matching units' f_0B to 11 and f_09 to 10, then sets ai_own_groups[n].f_04 to -1 and f_09 to 11.
   FUN_EE236: sets f_0B of every unit at ai_own_groups[n]'s x, y, plane to 9 (type flag 0x400) or 1, then sets ai_own_groups[n].f_04 to -1.
   FUN_EE329: sets f_0B of every unit at ai_own_groups[n]'s x, y, plane to 1.
   FUN_EE3D2: if FUN_785E8 permits, clears f_0B and switches the plane of units at ai_own_groups[n]'s x, y, plane, then sets ai_own_groups[n].f_04 to -1.
   FUN_EE4C8: if FUN_F0909 allows it, gives units with type flag 0x20 at ai_own_groups[n]'s x, y, plane f_0B 3 and f_09/f_0A from a, b, while counts c1 and c2 last (else f_0B 1), then sets ai_own_groups[n].f_04 to -1.
   FUN_EE6C5: if FUN_F0909 allows it, gives units at ai_own_groups[n]'s x, y, plane f_0B 3 and f_09/f_0A from a, b while counts c1 and c2 last (else f_0B 1), then sets ai_own_groups[n].f_04 to -1.
   FUN_EE7ED: if FUN_F0909 allows it, sets matching units' f_0B to 3 and f_09/f_0A to a, b when the record has flag 0x10 or Unit_Is_Flying or Unit_Can_Cross_Water succeeds (else f_0B to 1), then sets ai_own_groups[n].f_04 to -1.
   FUN_EE92F: if FUN_F0909 allows it, gives every unit with type flag 0x20 at ai_own_groups[n]'s x, y, plane f_0B 3 and f_09/f_0A from p2, p3, and likewise up to FUN_F04BA(n) / 3 units whose type has f_14 zero, then sets ai_own_groups[n].f_04 to -1.
   FUN_EEAD2: if FUN_F0909 allows it, gives up to count units at ai_own_groups[n]'s x, y, plane whose type lacks flags 0x20 and 0x400 and has f_16 and f_14 zero f_0B 3 and f_09/f_0A from p2, p3, then sets ai_own_groups[n].f_04 to -1.
   FUN_EEC69: returns 0 if the first unit at (x, y) on ai_own_groups[n]'s plane is owned by another player (not 5) whom player p has f_4B0 set for or f_158 1 or 2, or if FUN_F0909 refuses; else gives every unit without type flag 0x20 at ai_own_groups[n]'s x, y, plane f_0B 3 and f_09/f_0A from x, y, then sets ai_own_groups[n].f_04 to -1.
   FUN_EEE4F: if FUN_F0909 allows it, gives units at ai_own_groups[n]'s x, y, plane whose type has f_16 positive f_0B 3 and f_09/f_0A from a, b, then sets ai_own_groups[n].f_04 to -1.
   FUN_EEF72: gives units at ai_own_groups[n]'s x, y, plane whose type has f_14 zero f_0B 3 and f_09/f_0A from a, b, then sets ai_own_groups[n].f_04 to -1.
   FUN_EF07A: if FUN_F0909 allows it, sends eligible units to a, b up to the remaining capacity of nine after subtracting matching ai_own_groups records' counts, then sets ai_own_groups[n].f_04 to -1.
   FUN_EF1F6: if FUN_F0909 allows it, gives every unit with type flag 0x400 at ai_own_groups[n]'s x, y, plane f_0B 3 and f_09/f_0A from a, b, and also one unit whose type has f_14 zero unless a city_list city is there and ai_own_groups[n].f_07 < 3, then sets ai_own_groups[n].f_04 to -1.
   FUN_EF413: if FUN_F0909 allows it, gives matching units whose type has f_16 positive f_0B 2, f_1D/f_1E from their location and f_09/f_0A from a, b, then sets ai_own_groups[n].f_04 to -1.
   FUN_EF55F: if FUN_F0909 allows it, gives up to count matching units whose type lacks flag 0x20 f_0B 3 and f_09/f_0A from a, b, then sets ai_own_groups[n].f_04 to -1.
   FUN_EF68C: gives matching units whose type has f_14 positive f_0B 3 and f_09/f_0A from a, b, then sets ai_own_groups[n].f_04 to -1.
   FUN_EF794: returns the nearest distance to a unit with f_03 zero on the given plane, capped at 100.
   FUN_EF84A: finds the nearest listed tile in the input's region with a nonzero, unoccupied tile in its 3 by 3 neighborhood, or returns the input coordinates.
   FUN_EF9B6: finds the nearest valid tile in the given region within ten tiles, wrapping x, or returns the input coordinates.
   FUN_EFACC: finds an adjacent valid unoccupied location on the given plane, wrapping x.
   FUN_EFB62: marks regions used by g_8FB4 bits, ai_own_groups/enemy_groups records and the owner's city_list cities on plane p, then finds the free (ai_square_threats 0) tile of an unused region nearest (x0, y0), storing it and returning 1, or storing (x0, y0) and returning 0.
   FUN_EFDBD: sums the strength at x, y, plane: FUN_98918(f_05) / 10 for each unit_list unit there not owned by skip, plus FUN_987FF / 10 times the low-nibble counts of both guard groups of each f_03 == 1 lair_sites site there.
   FUN_EFF3A: returns whether any enemy_groups record has f_03 equal to the argument.
   FUN_EFF69: finds a matching city_list record and checks it with FUN_F0046, returning the selected index on success.
   FUN_F0046: returns 1 if some magic_nodes record on city_list[b]'s plane, not owned by a, on the same terrain, is free of lair_sites and enemy_groups records and of a's units with type flag 0x400 on that terrain.
   FUN_F034B: marks regions used by ai_own_groups records with a positive ai_landmass_surplus count, then finds the first tile around (x, y) on plane p (from the last record's plane) in an unused region, allowed by g_8FB4 when ai_own_groups[n] has flag 0x80, and free in ai_square_threats, storing it in *outx, *outy and returning 1, else returning 0.
   FUN_F04BA: counts units at the x, y and plane of a ai_own_groups record.
   FUN_F055F: counts units on the given plane within one tile of the given x and y.
   FUN_F05E0: finds the first Square_Is_Land-valid tile around (p1, p2) on plane p3 that is not the centre and not within one tile of a unit_list unit, an f_03 == 1 lair_sites site or a city_list city there, storing it in *p4, *p5 and returning 1, else returning 0.
   FUN_F086F: selects up to nine random records matching a type within a budget, returning their indices and count.
   FUN_F0909: returns 1 if no city_list city is at x, y, p; else returns 0 if fewer than 1-3 (by game_difficulty) units there lack type flag 0x20 and f_16/f_14, or the last unit's wizard_fortresses home is that city and game_turn > 120, else 1.
   FUN_F0AB2: counts down player n's ai_landmass_plan_countdown timer and, when it runs out, rebuilds n's ai_landmass_plans per-region status and target x, y on both planes from city_list and unit_list strengths, then picks free target tiles from the landmass_square_heads and coastal_square_heads tile lists.
   FUN_F1A3B: rebuilds the ai_square_threats tile maps of both planes for player p: adds FUN_98918(i) / 10 for each unit_list unit not p's (0x4000 if its owner is flagged as weak by f_158, f_4B0 or f_49E) and the FUN_987FF / 10 guard strength of each lair_sites site, sets 0x8000 on every city_list, occupied lair_sites and magic_nodes tile, adding 1 for city_list records not p's.
   FUN_F1EA4: for each plane, checks player n's ai_target_landmass_arcanus target region against its ai_landmass_plans status and a hostile player, and if it must be replaced, weights every region by enemy city_list presence and Wrapped_Distance distance from n's centre (else by free landmass_square_heads tiles) and picks a new one with FUN_06F96.
   FUN_F2632: clears f_0B for units belonging to the given nonzero owner whose type has f_16 zero.
 */
#include "MOM.H"
void far FUN_EDF90(int n)
{
    int i;
    int x, y, p;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x20) {
                unit_list[i].order = 10;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[n].strength = -1;
}

void far FUN_EE083(int n)
{
    int i;
    int x, y, p;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            unit_list[i].order = 8;
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EE13E(register int n)
{
    register int i;
    int x, y, p;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            unit_list[i].order = 11;
            unit_list[i].dest_x = 10;
        }
    }
    ai_own_groups[n].strength = -1;
    ai_own_groups[n].group_order = 11;
}

void far FUN_EE236(int n)
{
    int i;
    int x, y, p;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x400) {
                unit_list[i].order = 9;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[n].strength = -1;
}

void far FUN_EE329(int n)
{
    int i;
    int x, y, p;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            unit_list[i].order = 1;
        }
    }
}

void far FUN_EE3D2(register int n)
{
    int x, y, p;
    register int i;
    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_785E8(x, y, p) == 1) {
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
                unit_list[i].order = 0;
                unit_list[i].plane = 1 - unit_list[i].plane;
            }
        }
        ai_own_groups[n].strength = -1;
    }
}

int far FUN_EE4C8(int n, int a, int b, int c1, int c2)
{
    int x;
    int y;
    int p;
    int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            (unit_types[unit_list[i].unit_type].abilities & 0x20)) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = a;
            unit_list[i].dest_y = b;
            c1--;
            c2--;
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            (unit_types[unit_list[i].unit_type].abilities & 0x20)) {
            if (c1 > 0 && c2 > 0) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = a;
                unit_list[i].dest_y = b;
                c1--;
                c2--;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EE6C5(register int n, int a, int b, int c1, int c2)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            if (c1 > 0 && c2 > 0) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = a;
                unit_list[i].dest_y = b;
                c1--;
                c2--;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EE7ED(register int n, int a, int b)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            if ((ai_own_groups[n].flags & 0x10) || Unit_Is_Flying(i) || Unit_Can_Cross_Water(i)) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = a;
                unit_list[i].dest_y = b;
            } else {
                unit_list[i].order = 1;
            }
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EE92F(int n, int p2, int p3)
{
    int x;
    int y;
    int plane;
    int count;
    int limit;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    plane = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, plane) == 0) return 0;
    limit = FUN_F04BA(n) / 3;
    count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x != x) continue;
        if (unit_list[i].y != y) continue;
        if (unit_list[i].plane != plane) continue;
        if (unit_types[unit_list[i].unit_type].abilities & 0x20) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = p2;
            unit_list[i].dest_y = p3;
        } else if (unit_types[unit_list[i].unit_type].transport_capacity == 0 && count < limit) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = p2;
            unit_list[i].dest_y = p3;
            count++;
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EEAD2(int n, int p2, int p3, int count)
{
    int i;
    int x, y, z;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    z = ai_own_groups[n].plane;
    if (!FUN_F0909(n, x, y, z))
        return 0;
    for (i = 0; i < unit_count && count > 0; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == z &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x20) &&
            unit_types[unit_list[i].unit_type].construction == 0 &&
            unit_types[unit_list[i].unit_type].transport_capacity == 0 &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x400)) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = p2;
            unit_list[i].dest_y = p3;
            count--;
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EEC69(int stack, int x, int y, int player)
{
    int sx;
    int sy;
    int plane;
    int found;
    int owner;
    int i;

    sx = ai_own_groups[stack].x;
    sy = ai_own_groups[stack].y;
    plane = ai_own_groups[stack].plane;
    found = 0;
    for (i = 0; i < unit_count && found == 0; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            found = 1;
            owner = unit_list[i].owner;
        }
    }
    if (found == 1 && owner != player && owner != 5 &&
        (wizard_records[player].peace_turns[owner] != 0 || wizard_records[player].treaty[owner] == 1 ||
         wizard_records[player].treaty[owner] == 2)) {
        return 0;
    }
    if (FUN_F0909(stack, sx, sy, plane) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == sx && unit_list[i].y == sy && unit_list[i].plane == plane &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x20)) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = x;
            unit_list[i].dest_y = y;
        }
    }
    ai_own_groups[stack].strength = -1;
}

int far FUN_EEE4F(register int n, int a, int b)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            unit_types[unit_list[i].unit_type].construction > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = a;
            unit_list[i].dest_y = b;
        }
    }
    ai_own_groups[n].strength = -1;
}

void far FUN_EEF72(register int n, int a, int b)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            unit_types[unit_list[i].unit_type].transport_capacity == 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = a;
            unit_list[i].dest_y = b;
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EF07A(register int n, int a, int b)
{
    int x, y, p, count;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    count = 9;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (ai_own_groups[i].x == a && ai_own_groups[i].y == b)
            count -= ai_own_groups[i].num_units;
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x20) && count > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = a;
            unit_list[i].dest_y = b;
            count--;
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EF1F6(int n, int a, int b)
{
    int x, y, p;
    int done;
    int v;
    int found;
    int j;
    int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    v = ai_own_groups[n].num_units;
    found = 0;
    for (j = 0; j < city_count; j++) {
        if (city_list[j].x == x && city_list[j].y == y && city_list[j].plane == p) {
            found = 1;
        }
    }
    done = 0;
    if (found == 1 && v < 3) done = 1;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x400) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = a;
                unit_list[i].dest_y = b;
            } else if (unit_types[unit_list[i].unit_type].transport_capacity == 0 && done == 0) {
                unit_list[i].order = 3;
                unit_list[i].dest_x = a;
                unit_list[i].dest_y = b;
                done = 1;
            }
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EF413(register int n, int a, int b)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            unit_types[unit_list[i].unit_type].construction > 0) {
            unit_list[i].order = 2;
            unit_list[i].road_from_x = x;
            unit_list[i].road_from_y = y;
            unit_list[i].dest_x = a;
            unit_list[i].dest_y = b;
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EF55F(register int n, int a, int b, int count)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    if (FUN_F0909(n, x, y, p) == 0) return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            !(unit_types[unit_list[i].unit_type].abilities & 0x20) && count > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = a;
            unit_list[i].dest_y = b;
            count--;
        }
    }
    ai_own_groups[n].strength = -1;
}

void far FUN_EF68C(register int n, int a, int b)
{
    int x, y, p;
    register int i;

    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p &&
            unit_types[unit_list[i].unit_type].transport_capacity > 0) {
            unit_list[i].order = 3;
            unit_list[i].dest_x = a;
            unit_list[i].dest_y = b;
        }
    }
    ai_own_groups[n].strength = -1;
}

int far FUN_EF794(int x, int y, int p)
{
    int best, distance, dy;
    register int i, dx;
    best = 100;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == 0 && unit_list[i].plane == p) {
            dx = x - unit_list[i].x;
            if (dx < 0) dx = -dx;
            dy = y - unit_list[i].y;
            if (dy < 0) dy = -dy;
            if (dx < dy) distance = dy;
            else distance = dx;
            if (distance < best) best = distance;
        }
    }
    return best;
}

void far FUN_EF84A(int p1, int p2, int p3, int * p4, int * p5)
{
    int dy, bestx, besty, x, y, dist, best, k, region, found;
    register int plane = p3, dx;
    region = square_landmass[plane][p2][p1];
    best = 2000;
    for (k = coastal_square_heads[plane][region]; k != -1; k = coastal_square_next[plane][k]) {
        x = coastal_square_x[plane][k];
        y = coastal_square_y[plane][k];
        found = 0;
        for (dy = -1; dy < 2 && found == 0; dy++) {
            for (dx = -1; dx < 2 && found == 0; dx++) {
                if (square_landmass[plane][dy + y][dx + x] != 0 &&
                    ai_square_threats[plane][(dy + y) * 60 + dx + x] == 0)
                    found = 1;
            }
        }
        if (found == 1) {
            dist = Wrapped_Distance(x, y, p1, p2, 60);
            if (dist < best) {
                best = dist;
                bestx = x;
                besty = y;
            }
        }
    }
    if (best != 2000) {
        *p4 = bestx;
        *p5 = besty;
    } else {
        *p4 = p1;
        *p5 = p2;
    }
}

int far FUN_EF9B6(int x, int y, int p, int region, int *outx, int *outy)
{
    int bestx, besty, distance, best, dx, dy, i;
    register int xx, yy;
    best = 2000;
    for (yy = y - 10; yy < y + 11; yy++) {
        if (yy > 0 && yy < 40) {
            for (i = x - 10; i < x + 11; i++) {
                xx = i;
                if (xx < 0) xx += 60;
                if (xx >= 60) xx -= 60;
                if (Square_Is_Land(xx, yy, p) == 1 && square_landmass[p][yy][xx] == region) {
                    dx = abs(xx - x);
                    dy = abs(yy - y);
                    distance = dx > dy ? dx : dy;
                    if (distance < best) {
                        best = distance;
                        bestx = xx;
                        besty = yy;
                    }
                }
            }
        }
    }
    if (best != 2000) {
        *outx = bestx;
        *outy = besty;
        return 1;
    } else {
        *outx = x;
        *outy = y;
        return 0;
    }
}

int far FUN_EFACC(int x, int y, int p, int *outx, int *outy)
{
    int i;
    register int xx, yy;
    for (yy = y - 1; yy < y + 2; yy++) {
        if (yy > 0 && yy < 40) {
            for (i = x - 1; i < x + 2; i++) {
                xx = i;
                if (xx < 0) xx += 60;
                if (xx >= 60) xx -= 60;
                if (Square_Is_Land(xx, yy, p) == 1 && ai_square_threats[p][yy * 60 + xx] == 0) {
                    *outx = xx;
                    *outy = yy;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int far FUN_EFB62(int owner, int x0, int y0, int p, int *outx, int *outy)
{
    int region, best, bestx, besty, dist, dx, dy, x, y;
    char used[60];
    register int i;

    for (i = 0; i < 60; i++) {
        if (FUN_10431(i, &g_8FB4[p][i]))
            used[i] = 1;
        else
            used[i] = 0;
    }
    for (i = 0; i < ai_num_own_groups; i++) {
        if ((ai_own_groups[i].flags & 0x80) && (int)ai_own_groups[i].landmass < 60)
            used[ai_own_groups[i].landmass] = 1;
    }
    for (i = 0; i < ai_num_enemy_groups; i++) {
        if ((int)enemy_groups[i].f_03 < 60)
            used[enemy_groups[i].f_03] = 1;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == owner && city_list[i].plane == p) {
            region = square_landmass[p][city_list[i].y][city_list[i].x];
            if (region < 60)
                used[region] = 1;
        }
    }
    used[0] = 1;
    best = 1000;
    for (y = 2; y < 38; y++) {
        for (x = 2; x < 58; x++) {
            region = square_landmass[p][y][x];
            if (used[region] == 0 && ai_square_threats[p][y * 60 + x] == 0) {
                dx = abs(x0 - x);
                dy = abs(y0 - y);
                dist = (dx > dy) ? dx : dy;
                if (dist < best) {
                    best = dist;
                    bestx = x;
                    besty = y;
                }
            }
        }
    }
    if (best != 1000) {
        *outx = bestx;
        *outy = besty;
        return 1;
    } else {
        *outx = x0;
        *outy = y0;
        return 0;
    }
}

int far FUN_EFDBD(int skip, int x, int y, int plane)
{
    int total;
    int i;
    total = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != skip && unit_list[i].x == x && unit_list[i].y == y
            && unit_list[i].plane == plane) {
            total += FUN_98918(unit_list[i].unit_type) / 10;
        }
    }
    for (i = 0; i < 0x66; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].x == x && lair_sites[i].y == y
            && lair_sites[i].plane == plane) {
            total += FUN_987FF(lair_sites[i].guard1_unit_type) / 10 * (lair_sites[i].guard1_count & 0xF);
            total += FUN_987FF(lair_sites[i].guard2_unit_type) / 10 * (lair_sites[i].guard2_count & 0xF);
        }
    }
    return total;
}

int far FUN_EFF3A(int value)
{
    int i;
    for (i = 0; i < ai_num_enemy_groups; i++) {
        if (enemy_groups[i].f_03 == value)
            return 1;
    }
    return 0;
}

int far FUN_EFF69(int value, int *result)
{
    int found, i;
    found = value;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_records[value].summoning_circle_x &&
            city_list[i].y == wizard_records[value].summoning_circle_y &&
            city_list[i].plane == wizard_records[value].summoning_circle_plane)
            found = i;
    }
    if (FUN_F0046(value, found) == 1) {
success:
        *result = found;
        return 1;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == value && FUN_F0046(value, i) == 1)
            goto success;
    }
    return 0;
}

int far FUN_F0046(int a, int b)
{
    int unused;
    int found;
    int j;
    int plane;
    int terrain;
    int k;
    int m;
    int i;

    plane = city_list[b].plane;
    terrain = square_landmass[plane][city_list[b].y][city_list[b].x];
    unused = 0;
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].plane != plane) continue;
        if (magic_nodes[i].owner == a) continue;
        if (square_landmass[plane][magic_nodes[i].y][magic_nodes[i].x] != terrain) continue;
        found = 0;
        for (k = 0; k < 102; k++) {
            if (lair_sites[k].x == magic_nodes[i].x &&
                lair_sites[k].y == magic_nodes[i].y &&
                lair_sites[k].plane == magic_nodes[i].plane &&
                lair_sites[k].active == 1)
                found = 1;
        }
        for (j = 0; j < ai_num_enemy_groups && found == 0; j++) {
            if (enemy_groups[j].x == magic_nodes[i].x &&
                enemy_groups[j].y == magic_nodes[i].y &&
                enemy_groups[j].plane == magic_nodes[i].plane)
                found = 1;
        }
        if (found != 0) continue;
        for (m = 0; m < unit_count; m++) {
            if (unit_list[m].owner == a && unit_list[m].plane == plane &&
                (unit_types[unit_list[m].unit_type].abilities & 0x400) &&
                square_landmass[plane][unit_list[m].y][unit_list[m].x] == terrain)
                found = 1;
        }
        if (found == 0) return 1;
    }
    return 0;
}

int far FUN_F034B(int n, int unused, int x, int y, int p, int *outx, int *outy)
{
    int dy, flag, t, type;
    char seen[60];
    register int i;
    register int dx;

    if (ai_own_groups[n].flags & 0x80)
        flag = 1;
    else
        flag = 0;
    for (i = 0; i < 60; i++)
        seen[i] = 0;
    for (i = 0; i < ai_num_own_groups; i++) {
        p = ai_own_groups[i].plane;
        t = ai_own_groups[i].landmass;
        if (t < 60 && ai_landmass_surplus[p][t] > 0)
            seen[t] = 1;
    }
    seen[0] = 1;
    for (dy = y - 1; dy < y + 2; dy++) {
        if (dy >= 0 && dy < 40) {
            for (dx = x - 1; dx < x + 2; dx++) {
                if (dx >= 0 && dx < 60) {
                    type = square_landmass[p][dy][dx];
                    if (seen[type] == 0 && (flag == 0 || FUN_10431(type, g_8FB4[p]) != 0) &&
                        ai_square_threats[p][dy * 60 + dx] == 0) {
                        *outx = dx;
                        *outy = dy;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

int far FUN_F04BA(register int n)
{
    int x, y, p, count;
    register int i;
    x = ai_own_groups[n].x;
    y = ai_own_groups[n].y;
    p = ai_own_groups[n].plane;
    count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == p && unit_list[i].x == x && unit_list[i].y == y)
            count++;
    }
    return count;
}

int far FUN_F055F(int x, int y, int p)
{
    int count;
    register int dx, dy, i;
    count = 0;
    for (i = 0; i < unit_count; i++) {
        for (dx = -1; dx < 2; dx++) {
            for (dy = -1; dy < 2; dy++) {
                if (unit_list[i].plane == p && unit_list[i].x + dx == x &&
                    unit_list[i].y + dy == y)
                    count++;
            }
        }
    }
    return count;
}

int far FUN_F05E0(int p1, int p2, int p3, int * p4, int * p5)
{
    int x, y;
    int grid[3][3];
    register int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (Square_Is_Land(p1 + j - 1, p2 + i - 1, p3) == 0) {
                grid[i][j] = 0;
            } else {
                grid[i][j] = 1;
            }
        }
    }
    grid[1][1] = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane == p3) {
            x = unit_list[i].x;
            y = unit_list[i].y;
            if (abs(x - p1) < 2 && abs(y - p2) < 2) {
                grid[y - p2 + 1][x - p1 + 1] = 0;
            }
        }
    }
    for (i = 0; i < 0x66; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].plane == p3) {
            x = lair_sites[i].x;
            y = lair_sites[i].y;
            if (abs(x - p1) < 2 && abs(y - p2) < 2) {
                grid[y - p2 + 1][x - p1 + 1] = 0;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == p3) {
            x = city_list[i].x;
            y = city_list[i].y;
            if (abs(x - p1) < 2 && abs(y - p2) < 2) {
                grid[y - p2 + 1][x - p1 + 1] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grid[i][j] == 1) {
                *p4 = p1 + j - 1;
                *p5 = p2 + i - 1;
                return 1;
            }
        }
    }
    return 0;
}

int far FUN_F086F(int p1, int p2, int * p3)
{
    int i, n;
    register int budget, count;
    budget = p1;
    if (budget < 0) budget = 0;
    count = 0;
    for (i = 0; budget >= 25 && i < 2000; i++) {
        n = FUN_0FFA8(47) + 150;
        if (unit_types[n].race == p2 && unit_types[n].cost <= budget &&
            unit_types[n].transport_capacity == 0 && count < 9) {
            budget -= unit_types[n].cost;
            p3[count++] = n;
        }
    }
    return count;
}

int far FUN_F0909(int n, int x, int y, int p)
{
    int found;
    int type;
    int t;
    int i;
    int need;

    found = 0;
    for (i = 0; i < city_count && !found; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == p) {
            found = 1;
        }
    }
    if (!found) {
        return 1;
    }
    if (game_difficulty < 2) {
        need = 1;
    } else if (game_difficulty == 2) {
        need = 2;
    } else {
        need = 3;
    }
    for (i = 0; i < unit_count && need > 0; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == p) {
            t = unit_list[i].owner;
            type = unit_list[i].unit_type;
            if (!(unit_types[type].abilities & 0x20) && unit_types[type].construction == 0 && unit_types[type].transport_capacity == 0) {
                need--;
            }
        }
    }
    if (t != 5 && wizard_fortresses[t].plane == p && wizard_fortresses[t].x == x && wizard_fortresses[t].y == y && game_turn > 120) {
        return 0;
    }
    if (need > 0) {
        return 0;
    }
    return 1;
}

int far FUN_F0AB2(int n)
{
    int j;
    int i;
    int sx;
    int sy;
    int count;
    int k;
    int cx;
    int cy;
    int type;
    int best;
    int x;
    int bx;
    int by;
    int d;
    int bj;
    int y;
    int found;
    int idx;
    unsigned a[2][60];
    unsigned c[2][60];
    register int p;

    FUN_CD58D();
    found = 0;
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 60 && found == 0; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 3 &&
                ai_square_threats[p][ai_landmass_plans[p].target_y[n * 180 + j] * 60 + ai_landmass_plans[p].target_x[n * 180 + j]] != 0)
                found = 1;
        }
    }
    if (found == 1)
        ai_landmass_plan_countdown[n] = 0;
    ai_landmass_plan_countdown[n]--;
    if (ai_landmass_plan_countdown[n] > 0)
        return 0;
    ai_landmass_plan_countdown[n] = FUN_0FFA8(10) + FUN_0FFA8(10) + 25;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == n && unit_types[unit_list[i].unit_type].construction == 0 &&
            ai_square_threats[p][unit_list[i].dest_y * 60 + unit_list[i].dest_x] == 0)
            unit_list[i].order = 0;
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 60; j++) {
            ai_landmass_plans[p].status[n * 180 + j] = 0;
            a[p][j] = 0;
            c[p][j] = 0;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == n) {
            p = city_list[i].plane;
            j = square_landmass[p][city_list[i].y][city_list[i].x];
            if (j < 60) {
                a[p][j] += city_list[i].x;
                c[p][j] += city_list[i].y;
                ai_landmass_plans[p].status[n * 180 + j] = ai_landmass_plans[p].status[n * 180 + j] + 1;
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 60; j++) {
            count = ai_landmass_plans[p].status[n * 180 + j];
            if (count > 0) {
                ai_landmass_plans[p].target_x[n * 180 + j] = a[p][j] / count;
                ai_landmass_plans[p].target_y[n * 180 + j] = c[p][j] / count;
            }
        }
    }
    for (i = 0; i < 60; i++) {
        a[0][i] = 0;
        a[1][i] = 0;
        c[0][i] = 0;
        c[1][i] = 0;
    }
    for (i = 0; i < unit_count; i++) {
        type = unit_list[i].unit_type;
        if (!(unit_types[type].abilities & 0x20)) {
            p = unit_list[i].plane;
            j = square_landmass[p][unit_list[i].y][unit_list[i].x];
            if (j < 60) {
                if (unit_list[i].owner == n)
                    a[p][j] += unit_types[type].cost;
                else
                    c[p][j] += unit_types[type].cost;
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (i = 0; i < 60; i++) {
            if (ai_landmass_plans[p].status[n * 180 + i] == 6 && c[p][i] == 0)
                continue;
            if (ai_landmass_plans[p].status[n * 180 + i] > 0) {
                if (a[p][i] > c[p][i] * 10)
                    ai_landmass_plans[p].status[n * 180 + i] = 1;
                else
                    ai_landmass_plans[p].status[n * 180 + i] = 2;
            } else {
                ai_landmass_plans[p].status[n * 180 + i] = 3;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != n && city_list[i].owner != 5 &&
            wizard_records[n].treaty[city_list[i].owner] == 2) {
            p = city_list[i].plane;
            j = square_landmass[p][city_list[i].y][city_list[i].x];
            if (ai_landmass_plans[p].status[n * 180 + j] == 3)
                ai_landmass_plans[p].status[n * 180 + j] = 4;
        }
    }
    ai_landmass_plans[0].status[n * 180] = 4;
    ai_landmass_plans[1].status[n * 180] = 4;
    for (p = 0; p < 2; p++) {
        best = 1000;
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 3 && c[p][j] == 0) {
                for (k = landmass_square_heads[p][j]; k != -1 && found == 0; k = landmass_square_next[p][k]) {
                    sx = landmass_square_x[p][k];
                    sy = landmass_square_y[p][k];
                    idx = sy * 60 + sx;
                    if (ai_square_threats[p][idx] == 0) {
                        d = Wrapped_Distance(sx, sy, cx, cy, 60) + FUN_0FFA8(20);
                        if (d < best) {
                            best = d;
                            bx = landmass_square_x[p][k];
                            by = landmass_square_y[p][k];
                            bj = j;
                        }
                    }
                }
            }
        }
        if (best < 1000) {
            (&ai_new_landmass_arcanus)[p][n] = bj;
            (&ai_new_landmass_x_arcanus)[p][n] = bx;
            (&ai_new_landmass_y_arcanus)[p][n] = by;
        } else {
            (&ai_new_landmass_arcanus)[p][n] = 0;
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 2 || ai_landmass_plans[p].status[n * 180 + j] == 1 ||
                ai_landmass_plans[p].status[n * 180 + j] == 4) {
                x = ai_landmass_plans[p].target_x[n * 180 + j];
                y = ai_landmass_plans[p].target_y[n * 180 + j];
                if (ai_square_threats[p][y * 60 + x] == 0 && square_landmass[p][y][x] == j)
                    continue;
                best = 1000;
                for (k = landmass_square_heads[p][j]; k != -1; k = landmass_square_next[p][k]) {
                    d = Wrapped_Distance(landmass_square_x[p][k], landmass_square_y[p][k], x, y, 60);
                    if (d < best) {
                        sx = landmass_square_x[p][k];
                        sy = landmass_square_y[p][k];
                        found = ai_square_threats[p][sy * 60 + sx];
                        if (found == 0) {
                            best = d;
                            bx = landmass_square_x[p][k];
                            by = landmass_square_y[p][k];
                            bj = j;
                        }
                    }
                }
                if (best < 1000) {
                    ai_landmass_plans[p].target_x[n * 180 + j] = bx;
                    ai_landmass_plans[p].target_y[n * 180 + j] = by;
                } else {
                    ai_landmass_plans[p].target_x[n * 180 + j] = 0;
                    ai_landmass_plans[p].target_y[n * 180 + j] = 0;
                    ai_landmass_plans[p].status[n * 180 + j] = 4;
                }
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 3) {
                x = ai_landmass_plans[p].target_x[n * 180 + j];
                y = ai_landmass_plans[p].target_y[n * 180 + j];
                best = 1000;
                for (k = coastal_square_heads[p][j]; k != -1; k = coastal_square_next[p][k]) {
                    sx = coastal_square_x[p][k];
                    sy = coastal_square_y[p][k];
                    if (ai_square_threats[p][sy * 60 + sx] == 0) {
                        d = Wrapped_Distance(sx, sy, x, y, 60) + FUN_0FFA8(20);
                        if (d < best) {
                            best = d;
                            bx = coastal_square_x[p][k];
                            by = coastal_square_y[p][k];
                            bj = j;
                        }
                    }
                }
                if (best < 1000) {
                    ai_landmass_plans[p].target_x[n * 180 + j] = bx;
                    ai_landmass_plans[p].target_y[n * 180 + j] = by;
                } else {
                    ai_landmass_plans[p].target_x[n * 180 + j] = 0;
                    ai_landmass_plans[p].target_y[n * 180 + j] = 0;
                    ai_landmass_plans[p].status[n * 180 + j] = 4;
                }
            }
        }
    }
    for (p = 0; p < 2; p++) {
        if ((&ai_target_landmass_arcanus)[p][n] == 0)
            continue;
        for (j = 1; j < 60; j++) {
            if (ai_landmass_plans[p].status[n * 180 + j] == 1) {
                cx = 0;
                cy = 0;
                idx = 0;
                for (k = coastal_square_heads[p][(&ai_target_landmass_arcanus)[p][n]]; k != -1; k = coastal_square_next[p][k]) {
                    cx += coastal_square_x[p][k];
                    cy += coastal_square_y[p][k];
                    idx++;
                }
                cx /= idx;
                cy /= idx;
                best = 1000;
                for (k = coastal_square_heads[p][j]; k != -1; k = coastal_square_next[p][k]) {
                    d = Wrapped_Distance(coastal_square_x[p][k], coastal_square_y[p][k], cx, cy, 60);
                    if (d < best) {
                        sx = coastal_square_x[p][k];
                        sy = coastal_square_y[p][k];
                        if (ai_square_threats[p][sy * 60 + sx] == 0) {
                            best = d;
                            bx = sx;
                            by = sy;
                        }
                    }
                }
                if (best < 1000) {
                    ai_landmass_plans[p].target_x[n * 180 + j] = bx;
                    ai_landmass_plans[p].target_y[n * 180 + j] = by;
                }
            }
        }
    }
    FUN_0AD61();
}

void far FUN_F1A3B(int p)
{
    int n;
    int owner;
    int idx;
    int flag[6];
    register int i;
    register int plane;

    FUN_CD58D();
    for (i = 0; i < 6; i++) {
        if (wizard_records[p].treaty[i] == 1 || wizard_records[p].treaty[i] == 2 ||
            wizard_records[p].peace_turns[i] > 0 || wizard_records[p].hostility[i] < 2)
            flag[i] = 1;
        else
            flag[i] = 0;
    }
    n = 2400;
    for (plane = 0; plane < 2; plane++)
        for (i = 0; i < n; i++)
            ai_square_threats[plane][i] = 0;
    for (i = 0; i < unit_count; i++) {
        owner = unit_list[i].owner;
        if (owner == p)
            continue;
        if (unit_list[i].owner == p)
            continue;
        plane = unit_list[i].plane;
        idx = unit_list[i].y * 60 + unit_list[i].x;
        ai_square_threats[plane][idx] += FUN_98918(i) / 10;
        if (flag[owner] == 1)
            ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x4000;
    }
    for (i = 0; i < 102; i++) {
        if (lair_sites[i].active == 1 && lair_sites[i].guard1_count > 0) {
            plane = lair_sites[i].plane;
            idx = lair_sites[i].y * 60 + lair_sites[i].x;
            ai_square_threats[plane][idx] += FUN_987FF(lair_sites[i].guard1_unit_type) / 10 * (lair_sites[i].guard1_count & 15);
            ai_square_threats[plane][idx] += FUN_987FF(lair_sites[i].guard2_unit_type) / 10 * (lair_sites[i].guard2_count & 15);
        }
    }
    for (i = 0; i < city_count; i++) {
        plane = city_list[i].plane;
        idx = city_list[i].y * 60 + city_list[i].x;
        ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x8000;
        if (city_list[i].owner != p)
            ai_square_threats[plane][idx]++;
    }
    for (i = 0; i < 102; i++) {
        if (lair_sites[i].active != 0) {
            plane = lair_sites[i].plane;
            idx = lair_sites[i].y * 60 + lair_sites[i].x;
            ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x8000;
        }
    }
    for (i = 0; i < 30; i++) {
        plane = magic_nodes[i].plane;
        idx = magic_nodes[i].y * 60 + magic_nodes[i].x;
        ai_square_threats[plane][idx] = ai_square_threats[plane][idx] | 0x8000;
    }
}

void far FUN_F1EA4(int n)
{
    int sx;
    int sy;
    int p;
    int best;
    int r;
    int k;
    int x;
    int y;
    int d;
    int region;
    int flag;
    int target;
    int t;
    int cnt[60];
    int w[60];
    register int i;

    target = -1;
    FUN_CD58D();
    for (i = 0; i < num_players && target == -1; i++) {
        if (wizard_records[n].treaty[i] >= 3 || wizard_records[i].casting_spell == 90)
            target = i;
    }
    for (p = 0; p < 2; p++) {
        flag = 0;
        region = (&ai_target_landmass_arcanus)[p][n];
        if (region == 0) {
            flag = 1;
        } else {
            switch (ai_landmass_plans[p].status[n * 180 + region]) {
            case 2:
            case 3:
                flag = 0;
                break;
            case 6:
                flag = 1;
                break;
            case 1:
            case 4:
            case 5:
                for (i = 0; i < 6; i++)
                    cnt[i] = 0;
                for (i = 0; i < city_count; i++) {
                    if (square_landmass[p][city_list[i].y][city_list[i].x] == region &&
                        city_list[i].owner != n) {
                        t = city_list[i].owner;
                        cnt[t]++;
                    }
                }
                if (target > -1) {
                    if (cnt[target] == 0)
                        flag = 1;
                    else
                        flag = 0;
                } else {
                    flag = 1;
                    if (cnt[5] > 0) {
                        flag = 0;
                    } else {
                        for (i = 0; i < num_players && flag == 1; i++) {
                            if (wizard_records[n].hostility[i] >= 2 && cnt[i] > 0)
                                flag = 0;
                        }
                    }
                }
                break;
            }
        }
        if (flag == 1) {
            for (i = 0; i < 60; i++) {
                w[i] = 0;
                cnt[i] = 0;
            }
            sx = 0;
            sy = 0;
            d = 0;
            for (i = 0; i < city_count; i++) {
                if (city_list[i].plane == p) {
                    t = city_list[i].owner;
                    if (t == n) {
                        sx += city_list[i].x;
                        sy += city_list[i].y;
                        d++;
                    } else if (target > -1) {
                        if (t == target)
                            cnt[square_landmass[p][city_list[i].y][city_list[i].x]] += 10;
                        else if (t == 5)
                            cnt[square_landmass[p][city_list[i].y][city_list[i].x]]++;
                    } else if (t == 5) {
                        cnt[square_landmass[p][city_list[i].y][city_list[i].x]]++;
                    }
                }
            }
            if (d == 0) {
                sx = wizard_fortresses[n].x;
                sy = wizard_fortresses[n].y;
            } else {
                sx /= d;
                sy /= d;
            }
            for (r = 1; r < 60; r++) {
                k = coastal_square_heads[p][r];
                best = 1000;
                while (k != -1) {
                    x = coastal_square_x[p][k];
                    y = coastal_square_y[p][k];
                    if (ai_square_threats[p][y * 60 + x] == 0)
                        d = Wrapped_Distance(x, y, sx, sy, 60);
                    if (d < best)
                        best = d;
                    k = coastal_square_next[p][k];
                }
                if (best == 0)
                    best = 1;
                if (target > -1) {
                    if (cnt[r] > 0) {
                        w[r] = (2000 - cnt[r] * 10) / best;
                        if (w[r] < 10)
                            w[r] = 10;
                    }
                    if (wizard_records[n].hostility[target] == 4 && wizard_fortresses[target].plane == p &&
                        square_landmass[p][wizard_fortresses[target].y][wizard_fortresses[target].x] == r)
                        w[r] += 1000;
                } else {
                    w[r] = cnt[r] * 1000 / best;
                    if (cnt[r] > 0 && w[r] < 10)
                        w[r] = 10;
                }
            }
            k = 0;
            for (i = 0; i < 60; i++)
                k += w[i];
            if (k == 0) {
                for (i = 0; i < 60; i++) {
                    if (ai_landmass_plans[p].status[n * 180 + i] != 1 &&
                        ai_landmass_plans[p].status[n * 180 + i] != 6 &&
                        (wizard_fortresses[n].active == 0 ||
                         square_landmass[p][wizard_fortresses[n].y][wizard_fortresses[n].x] != i)) {
                        for (k = landmass_square_heads[p][i]; k != -1; k = landmass_square_next[p][k])
                            w[i]++;
                        if (w[i] < 10)
                            w[i] = 0;
                    }
                }
            }
            k = 0;
            for (i = 0; i < 60; i++)
                k += w[i];
            if (k == 0)
                (&ai_target_landmass_arcanus)[p][n] = 0;
            else
                (&ai_target_landmass_arcanus)[p][n] = FUN_06F96(w, 60);
        }
    }
}

int far FUN_F2632(register int p1)
{
    register int i;
    if (p1 == 0)
        return 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == p1 && unit_types[unit_list[i].unit_type].construction == 0)
            unit_list[i].order = 0;
    }
}

