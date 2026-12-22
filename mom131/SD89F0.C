#include "MOM.H"
int defender_floating_island; /* 1 if the defender has a Floating Island in the combat */
int attacker_floating_island; /* 1 if the attacker has a Floating Island in the combat */
int direction_dx[5] = {0, -1, 0, 1, 0}; /* combat grid x step of direction 0 south, 1 west, 2 north, 3 east */
int direction_dy[5] = {1, 0, -1, 0, 0}; /* combat grid y step of the same directions */

/*
 * Gathers what the city_list, wizard_fortresses, tower_sites, magic_nodes and lair_sites records
 * at map cell (x, y, plane) set, a kind from the Square_Is_Forest..Square_Is_Tundra tests and the
 * bit-8 mask of the 3x3 square_flags cells around it, reseeds from the cell and, unless
 * skip_combat_map_build, calls FUN_D8FC8.
 */
void far FUN_D89F0(int x, int y, int plane)
{
    int k;
    int xx;
    int yy;
    long saved;
    int a;
    int n;
    int b;
    int d;
    int e;
    int g;
    int found;
    int j;
    int flags;
    unsigned char far *src;
    unsigned char far *dst;
    int c[9];
    int f[9];
    register int i;

    wall_spell_animating = 0;
    flags = 0;
    src = (unsigned char far *)combat_map->city_enchantments;
    for (i = 0; i < 30; i++)
        src[i] = 0;
    a = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x != x)
            continue;
        if (city_list[i].y != y)
            continue;
        if (city_list[i].plane != plane)
            continue;
        n = city_list[i].population;
        if (n == 0) {
            a = 1;
        } else {
            a = 2;
            for (k = 0; k < num_players; k++) {
                if (wizard_fortresses[k].active == 1 && wizard_fortresses[k].x == x && wizard_fortresses[k].y == y &&
                    wizard_fortresses[k].plane == plane) {
                    a = 3;
                    found = 1;
                }
            }
            b = race_types[city_list[i].race].house_type;
            if (b == 1)
                b = 2;
            else if (b == 2)
                b = 1;
            if (city_list[i].city_spells[8] != 0)
                g = 1;
            else
                g = 0;
            flags = 0;
            if (city_list[i].city_spells[0] != 0)
                flags = 1;
            if (city_list[i].city_spells[0x17] != 0)
                flags += 2;
            if (city_list[i].buildings[0x23] >= 0)
                j = 1;
            else
                j = 0;
        }
        for (src = city_list[i].city_spells, dst = (unsigned char far *)combat_map->city_enchantments;
             src <= &city_list[i].city_spells[0x19]; src++, dst++)
            *dst = *src;
    }
    combat_map->plane = plane;
    for (i = 0; i < 6; i++)
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            a = 4;
    for (i = 0; i < 30; i++)
        if (magic_nodes[i].x == x && magic_nodes[i].y == y && magic_nodes[i].plane == plane)
            a = 7 - magic_nodes[i].type;
    for (i = 0; i < 102; i++)
        if (lair_sites[i].x == x && lair_sites[i].y == y && lair_sites[i].plane == plane &&
            lair_sites[i].active == 1)
            a = lair_sites[i].type + 4;
    for (i = 0; i < 9; i++)
        c[i] = 0;
    for (i = 0; i < 9; i++)
        f[i] = 0;
    for (yy = y - 1; yy < y + 2; yy++)
        for (xx = x - 1; xx < x + 2; xx++)
            if (yy >= 0 && yy < 40 && xx >= 0 && xx < 60 && (square_flags[plane][yy][xx] & 8))
                c[xx - x + (yy - y + 1) * 3 + 1] = 1;
    if (square_flags[plane][y][x] & 0x10)
        d = 1;
    else
        d = 0;
    e = 0;
    if (Square_Is_Forest(x, y, plane) == 1)
        e = 6;
    else if (Square_Is_Hills(x, y, plane) == 1)
        e = 2;
    else if (Square_Is_Mountain(x, y, plane) == 1) {
        e = 4;
        city_walls_style = 0;
    } else if (Square_Is_Desert(x, y, plane) == 1) {
        e = 3;
        city_walls_style = 0;
    } else if (Square_Is_Swamp(x, y, plane) == 1 || Square_Is_Grasslands(x, y, plane) == 1)
        e = 1;
    else if (Square_Is_River(x, y, plane) == 1)
        e = 1;
    else if (Square_Is_Tundra(x, y, plane) == 1)
        e = 5;
    else
        e = 0;
    if (a == 6)
        e = 6;
    if (plane == 1)
        city_walls_style = 1;
    saved = Get_Random_Seed();
    Set_Random_Seed((long)x * y * (plane + 5) + 10039);
    FUN_F2710(e, plane);
    if (skip_combat_map_build == 0)
        FUN_D8FC8(a, b, c, d, e, f, g, attacker_floating_island, defender_floating_island, j, n, flags);
    num_vortexes = 0;
    Set_Random_Seed(saved);
    Draw_Combat_Background();
}
/*
 * Sets combat_map->f_14F2 from a and, for a of 2 or 3, places up to n f_14F6/f_1516 cells with
 * f_1536 kinds from combat_fortress_picture; then builds the f_39C/f_56A grids (by terrain e) and
 * the tile, cost and decoration grids through the routines below.
 */
void far FUN_D8FC8(int a, int b, int *c, int d, int e, int *f, int g, int h, int i, int j, int n,
                   int flags)
{
    int range;
    int count;
    int k;
    int found;
    int rx;
    int ry;
    long saved;
    register int x;
    register int y;

    combat_map->num_houses = 0;
    for (y = 0; y <= 3; y++)
        for (x = 0; x <= 3; x++)
            combat_map->wall_sections[y][x] = 0;
    saved = Get_Random_Seed();
    switch (a) {
    case 0:
        combat_map->structure = 0;
        break;
    case 1:
        combat_map->structure = 1;
        break;
    case 2:
        combat_map->structure = 2;
        if (n >= 12) {
            k = 0;
            for (y = 0; y <= 3; y++) {
                for (x = 0; x <= 3; x++) {
                    if (!(((x == 0 && y == 0) || (x == 3 && y == 0) || (x == 0 && y == 3) ||
                           (x == 3 && y == 3)) && j != 0)) {
                        combat_map->house_x[k] = x + 5;
                        combat_map->house_y[k] = y + 10;
                        combat_map->house_pictures[k] = (&combat_fortress_picture)[b * 5 + Roll_Die(5)];
                        k++;
                    }
                }
            }
            combat_map->num_houses = 12;
        } else {
            for (combat_map->num_houses = 0; combat_map->num_houses < n;) {
                rx = Roll_Die(4) - 1;
                ry = Roll_Die(4) - 1;
                x = rx + 5;
                y = ry + 10;
                found = 0;
                if (j == 1) {
                    if (rx == 0 && ry == 0)
                        found = 1;
                    if (rx == 0 && ry == 3)
                        found = 1;
                    if (rx == 3 && ry == 0)
                        found = 1;
                    if (rx == 3 && ry == 3)
                        found = 1;
                }
                for (k = 0; k < combat_map->num_houses; k++)
                    if (combat_map->house_x[k] == x && combat_map->house_y[k] == y)
                        found = 1;
                if (found == 0) {
                    combat_map->house_x[combat_map->num_houses] = x;
                    combat_map->house_y[combat_map->num_houses] = y;
                    combat_map->house_pictures[combat_map->num_houses] = (&combat_fortress_picture)[b * 5 + Roll_Die(5)];
                    combat_map->num_houses++;
                }
            }
        }
        combat_map->city_walls = j;
        if (j == 1) {
            for (y = 0; y <= 3; y++)
                for (x = 0; x <= 3; x++)
                    combat_map->wall_sections[y][x] = 1;
            combat_map->wall_sections[1][1] = 0;
            combat_map->wall_sections[2][1] = 0;
            combat_map->wall_sections[1][2] = 0;
            combat_map->wall_sections[2][2] = 0;
        }
        break;
    case 3:
        combat_map->structure = 3;
        if (n >= 11) {
            k = 0;
            for (y = 0; y <= 3; y++) {
                for (x = 0; x <= 3; x++) {
                    if (!(((x == 0 && y == 0) || (x == 3 && y == 0) || (x == 0 && y == 3) ||
                           (x == 3 && y == 3)) && j != 0) && !(x == 1 && y == 1)) {
                        combat_map->house_x[k] = x + 5;
                        combat_map->house_y[k] = y + 10;
                        combat_map->house_pictures[k] = (&combat_fortress_picture)[b * 5 + Roll_Die(5)];
                        k++;
                    }
                }
            }
            combat_map->num_houses = 11;
        } else {
            for (combat_map->num_houses = 0; combat_map->num_houses < n;) {
                rx = Roll_Die(4) - 1;
                ry = Roll_Die(4) - 1;
                x = rx + 5;
                y = ry + 10;
                found = 0;
                if (rx == 1 && ry == 1)
                    found = 1;
                if (j == 1) {
                    if (rx == 0 && ry == 0)
                        found = 1;
                    if (rx == 0 && ry == 3)
                        found = 1;
                    if (rx == 3 && ry == 0)
                        found = 1;
                    if (rx == 3 && ry == 3)
                        found = 1;
                }
                for (k = 0; k < combat_map->num_houses; k++)
                    if (combat_map->house_x[k] == x && combat_map->house_y[k] == y)
                        found = 1;
                if (found == 0) {
                    combat_map->house_x[combat_map->num_houses] = x;
                    combat_map->house_y[combat_map->num_houses] = y;
                    combat_map->house_pictures[combat_map->num_houses] = (&combat_fortress_picture)[b * 5 + Roll_Die(5)];
                    combat_map->num_houses++;
                }
            }
        }
        combat_map->city_walls = j;
        if (j == 1) {
            for (y = 0; y <= 3; y++)
                for (x = 0; x <= 3; x++)
                    combat_map->wall_sections[y][x] = 1;
            combat_map->wall_sections[1][1] = 0;
            combat_map->wall_sections[2][1] = 0;
            combat_map->wall_sections[1][2] = 0;
            combat_map->wall_sections[2][2] = 0;
        }
        break;
    case 4:
        combat_map->structure = 5;
        break;
    case 5:
        combat_map->structure = 10;
        break;
    case 6:
        combat_map->structure = 11;
        break;
    case 7:
        combat_map->structure = 9;
        break;
    case 8:
        goto set6;
    case 9:
        goto set4;
    case 10:
        combat_map->structure = 7;
        break;
    case 11:
        combat_map->structure = 8;
        break;
    case 12:
    set6:
        combat_map->structure = 6;
        break;
    case 13:
    set4:
        combat_map->structure = 4;
        break;
    case 14:
        combat_map->structure = 12;
        break;
    }
    Set_Random_Seed(saved);
    for (y = 0; y < 22; y++)
        for (x = 0; x < 21; x++)
            combat_map->mud[y][x] = 0;
    if (flags & 1)
        combat_map->wall_of_fire = 1;
    else
        combat_map->wall_of_fire = 0;
    if (flags & 2)
        combat_map->wall_of_darkness = 1;
    else
        combat_map->wall_of_darkness = 0;
    combat_enchanted_road = d;
    for (y = 0; y < 22; y++)
        for (x = 0; x < 21; x++)
            combat_map->roads[y][x] = 0;
    if (e == 0) {
        for (y = 0; y < 22; y++)
            for (x = 0; x < 21; x++)
                combat_map->terrain[y][x] = 4;
        if (i == 1) {
            combat_map->roads[12][5] = 0x80;
            combat_map->roads[12][6] = 0x80;
            combat_map->roads[12][7] = 0x80;
            combat_map->roads[11][5] = 0x80;
            combat_map->roads[11][6] = 0x80;
            combat_map->roads[11][7] = 0x80;
            combat_map->roads[13][5] = 0x80;
            combat_map->roads[13][6] = 0x80;
            combat_map->roads[13][7] = 0x80;
            combat_map->roads[13][8] = 0x81;
        }
        if (h == 1) {
            if (i == 1) {
                combat_map->roads[12][8] = 0x80;
                combat_map->roads[12][9] = 0x80;
                combat_map->roads[12][10] = 0x80;
                combat_map->roads[12][11] = 0x80;
                combat_map->roads[11][9] = 0x80;
                combat_map->roads[11][10] = 0x80;
                combat_map->roads[11][11] = 0x80;
                combat_map->roads[13][9] = 0x80;
                combat_map->roads[13][10] = 0x80;
                combat_map->roads[13][11] = 0x80;
                combat_map->roads[13][12] = 0x81;
            } else {
                combat_map->roads[11][16] = 0x80;
                combat_map->roads[11][17] = 0x80;
                combat_map->roads[11][18] = 0x80;
                combat_map->roads[10][16] = 0x80;
                combat_map->roads[10][17] = 0x80;
                combat_map->roads[10][18] = 0x80;
                combat_map->roads[12][16] = 0x80;
                combat_map->roads[12][17] = 0x80;
                combat_map->roads[12][18] = 0x80;
                combat_map->roads[12][19] = 0x81;
            }
        }
    } else {
        for (y = 0; y < 22; y++)
            for (x = 0; x < 21; x++)
                combat_map->terrain[y][x] = 0;
        range = 0;
        count = 8;
        if (e == 1)
            range = 5;
        if (e == 2)
            range = 20;
        if (e == 3)
            range = 10;
        if (e == 4)
            range = 30;
        if (e == 5)
            range = 10;
        if (e == 6)
            range = 5;
        Scatter_Combat_Terrain(1, range, 8, 3);
        Scatter_Combat_Terrain(2, count, 4, 0);
        if (e == 1)
            Lay_Combat_River(f);
        FUN_DA0AE(a, c);
        Trim_Combat_Rough_Ground(a);
        Fill_Combat_Terrain_Gaps();
    }
    Set_Combat_Map_Tiles(e);
    Set_Combat_Move_Costs(a, j);
    if (e == 0) {
        combat_map->num_decorations = 0;
        combat_map->num_features = 0;
    } else {
        combat_map->num_decorations = 0;
        combat_map->num_features = 0;
        FUN_D994E(e, a);
        FUN_D9D83(e, a);
    }
}
/*
 * Scatters a random number of decorations (count set by a) in random clusters over free cells of
 * combat_map's grid, recording their screen positions and random kinds in f_E72, f_F3A and f_1002
 * and raising f_738 and f_AD4 of each cell used, up to 4.
 */
int far FUN_D994E(int a, int b)
{
    int total;
    int bad;
    int k;
    int sub_x;
    int sub_y;
    int sx;
    int sy;
    int groups;
    int cx;
    int cy;
    int g;
    int tries;
    int per;
    register int x;
    register int y;

    if (a == 1 || a == 2)
        total = Roll_Die(20);
    else if (a == 3)
        total = Roll_Die(10);
    else if (a == 4)
        total = Roll_Die(40);
    else if (a == 5)
        total = Roll_Die(20);
    else
        total = Roll_Die(30) + 30;
    combat_map->num_decorations = 0;
    if (total == 0)
        return 0;
    groups = Roll_Die(4) + total / 10;
    if (total < groups)
        return 0;
    per = total / groups;
    if (per < 1)
        per = 1;
    tries = 0;
    for (g = 0; g < groups; g++) {
    retry:
        if (tries > 500)
            return;
        cx = Roll_Die(21) - 1;
        cy = Roll_Die(22) - 1;
        if (combat_map->roads[cy][cx] != 0)
            goto retry;
        if (combat_map->terrain[cy][cx] != 0)
            goto retry;
        if (combat_map->tiles[cy][cx] == 0xFF)
            goto retry;
        for (k = 0; k < per; k++) {
            x = Roll_Die(7) + cx - 4;
            y = Roll_Die(7) + cy - 4;
            sub_x = Roll_Die(6);
            sub_y = Roll_Die(6);
            bad = 0;
            if (cx < 0)
                bad = 1;
            if (cy < 0)
                bad = 1;
            if (cx >= 21)
                bad = 1;
            if (cy >= 22)
                bad = 1;
            if (b == 0 || b == 4) {
            } else if (y >= 11 && y <= 13 && x >= 5 && x <= 7)
                bad = 1;
            if (combat_map->roads[y][x] != 0)
                bad = 1;
            if (combat_map->terrain[y][x] != 0)
                bad = 1;
            if (combat_map->tiles[y][x] == 0xFF)
                bad = 1;
            if (combat_map->structure != 0 && combat_map->structure != 11 && x >= 5 && x <= 7 &&
                y >= 10 && y <= 12)
                bad = 1;
            if ((combat_map->structure == 2 || combat_map->structure == 3) &&
                ((x == 8 && y == 10) || (x == 8 && y == 11) || (x == 8 && y == 12) ||
                 (x == 8 && y == 13) || (x == 5 && y == 13) || (x == 6 && y == 13) ||
                 (x == 7 && y == 13) || (x == 8 && y == 13)))
                bad = 1;
            Combat_Square_To_Screen(x, y, sub_x, sub_y, &sx, &sy);
            if (bad == 0 && sx > 0 && sx < 320 && sy > 0 && sy < 180) {
                combat_map->decoration_x[combat_map->num_decorations] = sx - 5;
                combat_map->decoration_y[combat_map->num_decorations] = sy;
                if (combat_map->walking_costs[y][x] < 4)
                    combat_map->walking_costs[y][x] = combat_map->walking_costs[y][x] + 1;
                if (combat_map->f_AD4[y][x] < 4)
                    combat_map->f_AD4[y][x] = combat_map->f_AD4[y][x] + 1;
                combat_map->decoration_kinds[combat_map->num_decorations] = Roll_Die(5) - 1;
                combat_map->num_decorations++;
            } else {
                tries++;
                if (tries < 500)
                    k--;
            }
        }
    }
}
/*
 * Places a random number of objects (count set by a) on random free cells of combat_map's grid,
 * recording their screen positions in f_10CC and f_1194 and a kind from terrain_feature_pictures
 * in f_125C, and raising f_738 and f_AD4 of each cell used, up to 4.
 */
void far FUN_D9D83(int a, int b)
{
    int total;
    int bad;
    int k;
    int sub_x;
    int sub_y;
    int sx;
    int sy;
    register int x;
    register int y;

    if (a == 1 || a == 2)
        total = Roll_Die(5) - 1;
    else if (a == 3)
        total = Roll_Die(8) - 1;
    else if (a == 4)
        total = Roll_Die(12);
    else if (a == 5)
        total = Roll_Die(12) + 4;
    else
        total = Roll_Die(8);
    combat_map->num_features = 0;
    for (k = 0; k < total; k++) {
        x = Roll_Die(21) - 1;
        y = Roll_Die(22) - 1;
        sub_x = Roll_Die(2) + 3;
        sub_y = Roll_Die(2) + 3;
        bad = 0;
        if (b == 0 || b == 4) {
        } else if (y >= 11 && y <= 13 && x >= 5 && x <= 7)
            bad = 1;
        if (combat_map->roads[y][x] != 0)
            bad = 1;
        if (combat_map->terrain[y][x] != 0)
            bad = 1;
        if (combat_map->tiles[y][x] == 0xFF)
            bad = 1;
        if (combat_map->structure != 0 && combat_map->structure != 11 && x >= 5 && x <= 7 &&
            y >= 10 && y <= 12)
            bad = 1;
        if (((combat_map->structure == 2 || combat_map->structure == 3) && x == 8 && y == 10) ||
            (x == 8 && y == 11) || (x == 8 && y == 12) || (x == 8 && y == 13) ||
            (x == 5 && y == 13) || (x == 6 && y == 13) || (x == 7 && y == 13) ||
            (x == 8 && y == 13))
            bad = 1;
        Combat_Square_To_Screen(x, y, sub_x, sub_y, &sx, &sy);
        if (bad == 0 && sx > 0 && sx < 320 && sy > 0 && sy < 180) {
            combat_map->feature_x[combat_map->num_features] = sx - 5;
            combat_map->feature_y[combat_map->num_features] = sy;
            if (combat_map->walking_costs[y][x] < 4)
                combat_map->walking_costs[y][x] = combat_map->walking_costs[y][x] + 1;
            if (combat_map->f_AD4[y][x] < 4)
                combat_map->f_AD4[y][x] = combat_map->f_AD4[y][x] + 1;
            combat_map->feature_pictures[combat_map->num_features] = terrain_feature_pictures[Roll_Die(5) - 1];
            combat_map->num_features++;
        } else
            k--;
    }
}

/*
 * Clears the 22x21 byte grid combat_map->f_56A, walks random paths out from the centre for the
 * flagged sides, sets connection bits from each marked cell's neighbours and randomly clears bit
 * 0.
 */
void far FUN_DA0AE(int a, int *p)
{
    int x0;
    int y0;
    int dir;
    int nx;
    int ny;
    int cnt;
    int n0;
    int n1;
    int n2;
    int prev;
    int n3;
    int n4;
    int n5;
    int n6;
    int n7;
    int n8;
    register int x;
    register int y;

    for (y = 0; y < 22; y++)
        for (x = 0; x < 21; x++)
            combat_map->roads[y][x] = 0;

    if (p[4] == 1) {
        x0 = 10;
        y0 = 10;
        if (p[5] == 1 || p[2] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 7;
                y = 12;
            }
            combat_map->roads[y][x] = 1;
            prev = 3;
            dir = 3;
            cnt = 0;
            while (x < 20) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                east:
                    if (Roll_Die(4) != 1)
                        dir = 3;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == 1)
                        goto east;
                    cnt = 1;
                }
                prev = dir;
                nx = x + direction_dx[dir];
                ny = y + direction_dy[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && dir != 1 && ny < 22) {
                    x = nx;
                    y = ny;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
        if (p[1] == 1 || p[0] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 7;
                y = 11;
            }
            combat_map->roads[y][x] = 1;
            prev = 2;
            cnt = 0;
            dir = 2;
            while (y > 0) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                north:
                    if (Roll_Die(3) != 1)
                        dir = 2;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == 0)
                        goto north;
                    if (dir != prev)
                        cnt = 1;
                }
                prev = dir;
                nx = x + direction_dx[dir];
                ny = y + direction_dy[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && ny < 22) {
                    x = nx;
                    y = ny;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
        if (p[3] == 1 || p[6] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 6;
                y = 12;
            }
            combat_map->roads[y][x] = 1;
            prev = 1;
            dir = 0;
            cnt = 0;
            while (x > 0) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                west:
                    if (Roll_Die(4) != 1)
                        dir = 1;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == 3)
                        goto west;
                    cnt = 1;
                }
                prev = dir;
                nx = x + direction_dx[dir];
                ny = y + direction_dy[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && ny < 22) {
                    x = nx;
                    y = ny;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
        if (p[7] == 1 || p[8] == 1) {
            x = x0;
            y = y0;
            if (a == 2 || a == 3) {
                x = 7;
                y = 12;
            }
            combat_map->roads[y][x] = 1;
            prev = 0;
            dir = 0;
            cnt = 0;
            while (y < 21) {
                if (cnt < 2) {
                    dir = prev;
                    cnt++;
                } else {
                south:
                    if (Roll_Die(4) != 1)
                        dir = 0;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == 2)
                        goto south;
                    cnt = 1;
                }
                prev = dir;
                nx = x + direction_dx[dir];
                ny = y + direction_dy[dir];
                if (nx >= 0 && nx < 21 && ny >= 0 && ny < 22) {
                    x = nx;
                    y = ny;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
    }

    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            if (combat_map->roads[y][x] != 0) {
                n0 = combat_map->roads[y - 1][x - 1];
                n1 = combat_map->roads[y - 1][x];
                n2 = combat_map->roads[y - 1][x + 1];
                n3 = combat_map->roads[y][x - 1];
                n4 = combat_map->roads[y][x];
                n5 = combat_map->roads[y][x + 1];
                n6 = combat_map->roads[y + 1][x - 1];
                n7 = combat_map->roads[y + 1][x];
                n8 = combat_map->roads[y + 1][x + 1];
                if (y == 0) {
                    n0 = 1;
                    n1 = 1;
                    n2 = 1;
                }
                if (y == 21) {
                    n6 = 1;
                    n7 = 1;
                    n8 = 1;
                }
                if (x == 0) {
                    n0 = 1;
                    n3 = 1;
                    n6 = 1;
                }
                if (x == 20) {
                    n2 = 1;
                    n5 = 1;
                    n8 = 1;
                }
                if (n3 != 0 && n5 != 0)
                    combat_map->roads[y][x] = combat_map->roads[y][x] + 2;
                if (n1 != 0 && n7 != 0)
                    combat_map->roads[y][x] = combat_map->roads[y][x] + 4;
                if (n1 != 0 && n3 != 0)
                    combat_map->roads[y][x] = combat_map->roads[y][x] + 8;
                if (n5 != 0 && n1 != 0)
                    combat_map->roads[y][x] = combat_map->roads[y][x] + 16;
                if (n7 != 0 && n5 != 0)
                    combat_map->roads[y][x] = combat_map->roads[y][x] + 32;
                if (n3 != 0 && n7 != 0)
                    combat_map->roads[y][x] = combat_map->roads[y][x] + 64;
            }
        }
    }

    for (y = 0; y < 22; y++)
        for (x = 0; x < 21; x++)
            if (combat_map->roads[y][x] != 0 && Roll_Die(2) == 1)
                combat_map->roads[y][x] = combat_map->roads[y][x] & 0xFE;
}
/* Lays a river (terrain 3) across the combat map when river_flags, the 3x3 overland squares around
   the battle's ([4] its own, [1] north, [5] east), marks its own: a random walk east and north if
   it marks E, NE, W or SW, else east and south if NW, N, S or SE. FUN_D89F0 passes an array it
   only zeroes, so no river is ever laid. */
void far Lay_Combat_River(int *river_flags)
{
    int x;
    int y;
    int next_x;
    int next_y;
    int alternate;
    int allowed;
    int dir;

    alternate = 0;
    if (river_flags[4] != 1)
        return;
    if (river_flags[5] == 1 || river_flags[2] == 1 || river_flags[3] == 1 || river_flags[6] == 1) {
        x = 7;
        y = 20;
        while (x < 20 && y > 0) {
            if (Roll_Die(2) != 1) {
                if (alternate == 0)
                    dir = 3;
                else
                    dir = 2;
            } else
                dir = Roll_Die(4) - 1;
            alternate = 1 - alternate;
            next_x = x + direction_dx[dir];
            next_y = y + direction_dy[dir];
            allowed = 1;
            if (dir == 1)
                allowed = 0;
            if (dir == 0)
                allowed = 0;
            if (next_x >= 0 && next_x < 21 && next_y >= 0 && allowed == 1 && next_y < 22) {
                x = next_x;
                y = next_y;
                combat_map->terrain[y][x] = 3;
            }
        }
    } else if (river_flags[0] == 1 || river_flags[1] == 1 || river_flags[7] == 1 || river_flags[8] == 1) {
        x = Roll_Die(8) + 4;
        /* LATENT BUG: starts on row 20, the bottom edge, so the walk south ends at its first step
           south: the river is a few squares, most off the battlefield's diamond, not one across
           it. Only a river flag, which FUN_D89F0 never sets, would set it off. */
        y = 20;
        while (x < 20 && y < 21) {
            if (Roll_Die(2) != 1) {
                if (alternate == 0)
                    dir = 3;
                else
                    dir = 0;
            } else
                dir = Roll_Die(4) - 1;
            alternate = 1 - alternate;
            next_x = x + direction_dx[dir];
            next_y = y + direction_dy[dir];
            allowed = 1;
            if (dir == 1)
                allowed = 0;
            if (dir == 2)
                allowed = 0;
            if (next_x >= 0 && next_x < 21 && next_y >= 0 && allowed == 1 && next_y < 22) {
                x = next_x;
                y = next_y;
                combat_map->terrain[y][x] = 3;
            }
        }
    }
}

/* Fills the one-square gaps in the combat map's patches of terrain 2: over 10 passes, an open
   square between two terrain-2 squares, left and right or above and below, becomes terrain 2. */
void far Fill_Combat_Terrain_Gaps(void)
{
    register int pass;
    register int x;
    register int y;

    for (pass = 0; pass < 10; pass++) {
        for (y = 0; y < 22; y++) {
            for (x = 0; x < 21; x++) {
                if (combat_map->terrain[y][x] != 0)
                    continue;
                if (combat_map->terrain[y][x + 1] == 2 && combat_map->terrain[y][x - 1] == 2)
                    combat_map->terrain[y][x] = 2;
                if (combat_map->terrain[y - 1][x] == 2 && combat_map->terrain[y + 1][x] == 2)
                    combat_map->terrain[y][x] = 2;
            }
        }
    }
}

/* Trims the combat map's rough ground (terrain 1): over 8 passes, a rough square next to a
   terrain-2 square or on a road becomes open; at any site but open land (site_kind != 0) so do
   the rough squares of the middle block, rows 10-13, columns 5-8, where its buildings stand. */
void far Trim_Combat_Rough_Ground(int site_kind)
{
    register int pass;
    register int x;
    register int y;

    for (pass = 0; pass < 8; pass++) {
        for (y = 0; y < 22; y++) {
            for (x = 0; x < 21; x++) {
                if (combat_map->terrain[y][x] != 1)
                    continue;
                if (combat_map->terrain[y - 1][x - 1] == 2 || combat_map->terrain[y - 1][x] == 2 ||
                    combat_map->terrain[y - 1][x + 1] == 2 || combat_map->terrain[y][x - 1] == 2 ||
                    combat_map->terrain[y][x + 1] == 2 || combat_map->terrain[y + 1][x - 1] == 2 ||
                    combat_map->terrain[y + 1][x] == 2 || combat_map->terrain[y + 1][x + 1] == 2)
                    combat_map->terrain[y][x] = 0;
                if (combat_map->roads[y][x] != 0)
                    combat_map->terrain[y][x] = 0;
            }
        }
    }
    if (site_kind != 0) {
        for (y = 10; y <= 13; y++)
            for (x = 5; x <= 8; x++)
                if (combat_map->terrain[y][x] == 1)
                    combat_map->terrain[y][x] = 0;
    }
}

/* Picks each combat square's tile picture from its terrain and its neighbours': plain ground, its
   edges next to terrain 2, terrain 2, rough ground in 16 shapes by which sides adjoin more, the
   river's joined pieces, ocean (4) and terrain 5. terrain_kind (FUN_D89F0's) goes unused. */
void far Set_Combat_Map_Tiles(int terrain_kind)
{
    int north_west;
    int north;
    int north_east;
    int west;
    int square;
    int east;
    int south_west;
    int south;
    int south_east;
    int shape;
    int ground_base;   /* the five tile bases are all 0 */
    int terrain_2_base;
    int edge_base;
    int unused_base;
    int rough_base;
    register int x;
    register int y;

    ground_base = 0;
    terrain_2_base = 0;
    edge_base = 0;
    unused_base = 0;
    rough_base = 0;
    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            north_west = combat_map->terrain[y - 1][x - 1];
            north = combat_map->terrain[y - 1][x];
            north_east = combat_map->terrain[y - 1][x + 1];
            west = combat_map->terrain[y][x - 1];
            square = combat_map->terrain[y][x];
            east = combat_map->terrain[y][x + 1];
            south_west = combat_map->terrain[y + 1][x - 1];
            south = combat_map->terrain[y + 1][x];
            south_east = combat_map->terrain[y + 1][x + 1];
            /* off the grid counts as open ground */
            if (y == 0) {
                north_west = 0;
                north = 0;
                north_east = 0;
            }
            if (y == 21) {
                south_west = 0;
                south = 0;
                south_east = 0;
            }
            if (x == 0) {
                north_west = 0;
                west = 0;
                south_west = 0;
            }
            if (x == 20) {
                north_east = 0;
                east = 0;
                south_east = 0;
            }
            if (square == 0) {
                if (east == 2) {
                    if (north == 2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 27;
                    else if (south == 2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 11;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 29;
                } else if (north == 2) {
                    if (west == 2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 21;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 23;
                } else if (west == 2) {
                    /* the north test here and the east and west tests below are never true:
                       those cases were taken above */
                    if (north == 2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 21;
                    else if (south == 2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 15;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 17;
                } else if (south == 2) {
                    if (east == 2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 11;
                    else if (west == 2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 15;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 9;
                } else if (south_east == 2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 7;
                else if (north_east == 2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 25;
                else if (north_west == 2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 19;
                else if (south_west == 2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 13;
                else
                    combat_map->tiles[y][x] = Roll_Die(4) + ground_base - 1;
            }
            if (combat_map->terrain[y][x] == 3) {
                /* the river runs on off the grid */
                if (y == 0) {
                    north_west = 3;
                    north = 3;
                    north_east = 3;
                }
                if (y == 21) {
                    south_west = 3;
                    south = 3;
                    south_east = 3;
                }
                if (x == 0) {
                    north_west = 3;
                    west = 3;
                    south_west = 3;
                }
                if (x == 20) {
                    north_east = 3;
                    east = 3;
                    south_east = 3;
                }
                /* LATENT BUG: a river square with river on one side only, such as the first one
                   Lay_Combat_River lays, gets no tile and shows whatever the last battle left there. */
                if (west == 3 && east == 3)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + 56;
                if (north == 3 && south == 3)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + 57;
                if (north == 3 && west == 3)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + 58;
                if (east == 3 && north == 3)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + 59;
                if (south == 3 && east == 3)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + 60;
                if (west == 3 && south == 3)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + 61;
                if (y == 0) {
                    north_west = 0;
                    north = 0;
                    north_east = 0;
                }
                if (y == 21) {
                    south_west = 0;
                    south = 0;
                    south_east = 0;
                }
                if (x == 0) {
                    north_west = 0;
                    west = 0;
                    south_west = 0;
                }
                if (x == 20) {
                    north_east = 0;
                    east = 0;
                    south_east = 0;
                }
            }
            if (square == 2)
                combat_map->tiles[y][x] = Roll_Die(4) + terrain_2_base + 3;
            if (square == 4)
                combat_map->tiles[y][x] = Roll_Die(4) + 47;
            if (square == 5)
                combat_map->tiles[y][x] = Roll_Die(4) + 51;
            if (square == 1) {
                if (north == 1) {
                    if (east == 1) {
                        if (south == 1) {
                            if (west == 1)
                                shape = 4;
                            else
                                shape = 10;
                        } else {
                            if (west == 1)
                                shape = 13;
                            else
                                shape = 12;
                        }
                    } else {
                        if (south == 1) {
                            if (west == 1)
                                shape = 11;
                            else
                                shape = 1;
                        } else {
                            if (west == 1)
                                shape = 14;
                            else
                                shape = 5;
                        }
                    }
                } else if (east == 1) {
                    if (south == 1) {
                        if (west == 1)
                            shape = 8;
                        else
                            shape = 7;
                    } else {
                        if (west == 1)
                            shape = 3;
                        else
                            shape = 2;
                    }
                } else if (south == 1) {
                    if (west == 1)
                        shape = 9;
                    else
                        shape = 0;
                } else {
                    if (west == 1)
                        shape = 6;
                    else
                        shape = 15;
                }
                combat_map->tiles[y][x] = shape + rough_base + 32;
            }
        }
    }
}

/* Sets the combat map's four move cost grids from each square's terrain and roads, makes the
   corners off the diamond-shaped battlefield impassable and, except on open land or at a city
   (structure 0 or 2), the middle square (6, 11) too. site_kind and city_walls go unused. */
void far Set_Combat_Move_Costs(int site_kind, int city_walls)
{
    register int y;
    register int x;
    register int square;

    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            square = combat_map->terrain[y][x];
            switch (square) {
            case 0:
                combat_map->walking_costs[y][x] = 2;
                combat_map->flying_costs[y][x] = 2;
                combat_map->f_AD4[y][x] = 2;
                combat_map->sailing_costs[y][x] = 0xFF;
                break;
            case 1:
                combat_map->walking_costs[y][x] = 4;
                combat_map->flying_costs[y][x] = 2;
                combat_map->f_AD4[y][x] = 4;
                combat_map->sailing_costs[y][x] = 0xFF;
                break;
            case 2:
                combat_map->walking_costs[y][x] = 2;
                combat_map->flying_costs[y][x] = 2;
                combat_map->f_AD4[y][x] = 2;
                combat_map->sailing_costs[y][x] = 0xFF;
                break;
            case 3:
                combat_map->walking_costs[y][x] = 4;
                combat_map->flying_costs[y][x] = 2;
                combat_map->f_AD4[y][x] = 4;
                combat_map->sailing_costs[y][x] = 2;
                break;
            case 4:
                combat_map->walking_costs[y][x] = 0xFF;
                combat_map->flying_costs[y][x] = 2;
                combat_map->f_AD4[y][x] = 0xFF;
                combat_map->sailing_costs[y][x] = 2;
                break;
            }
        }
    }

    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            square = combat_map->roads[y][x];
            if (square != 0 && square != 0x81) {
                combat_map->walking_costs[y][x] = 1;
                combat_map->flying_costs[y][x] = 2;
                combat_map->f_AD4[y][x] = 1;
                combat_map->sailing_costs[y][x] = 0xFF;
            }
        }
    }

    for (y = 0; y < 11; y++) {
        for (x = 0; x < 11 - y; x++) {
            combat_map->walking_costs[y][x] = 0xFF;
            combat_map->flying_costs[y][x] = 0xFF;
            combat_map->f_AD4[y][x] = 0xFF;
            combat_map->sailing_costs[y][x] = 0xFF;
        }
    }
    for (y = 10; y < 22; y++) {
        for (x = 0; x < y - 9; x++) {
            combat_map->walking_costs[y][x] = 0xFF;
            combat_map->flying_costs[y][x] = 0xFF;
            combat_map->f_AD4[y][x] = 0xFF;
            combat_map->sailing_costs[y][x] = 0xFF;
        }
    }
    for (y = 0; y < 12; y++) {
        for (x = y + 10; x < 21; x++) {
            combat_map->walking_costs[y][x] = 0xFF;
            combat_map->flying_costs[y][x] = 0xFF;
            combat_map->f_AD4[y][x] = 0xFF;
            combat_map->sailing_costs[y][x] = 0xFF;
        }
    }
    for (y = 10; y < 22; y++) {
        for (x = 32 - y; x < 21; x++) {
            combat_map->walking_costs[y][x] = 0xFF;
            combat_map->flying_costs[y][x] = 0xFF;
            combat_map->f_AD4[y][x] = 0xFF;
            combat_map->sailing_costs[y][x] = 0xFF;
        }
    }

    if (combat_map->structure != 0 && combat_map->structure != 2) {
        combat_map->walking_costs[11][6] = 0xFF;
        combat_map->flying_costs[11][6] = 0xFF;
        combat_map->f_AD4[11][6] = 0xFF;
        combat_map->sailing_costs[11][6] = 0xFF;
    }
}

/* Scatters num_patches patches of the given terrain over the combat map: each a random walk of
   base_steps + 1 to base_steps + step_range steps from a random square, kept on the grid. */
void far Scatter_Combat_Terrain(int terrain, int num_patches, int step_range, int base_steps)
{
    int patch;
    int start_x;
    int start_y;
    int walk_x;
    int walk_y;
    int dir;
    int unused;
    int num_steps;
    int step;
    register int x;
    register int y;

    for (patch = 0; patch < num_patches; patch++) {
        start_x = Roll_Die(21) - 1;
        start_y = Roll_Die(22) - 1;
        walk_x = direction_dx[Roll_Die(4) - 1] + start_x;
        walk_y = direction_dy[Roll_Die(4) - 1] + start_y;
        unused = -1;
        num_steps = Roll_Die(step_range) + base_steps;
        for (step = 0; step < num_steps; step++) {
            dir = Roll_Die(4) - 1;
            x = walk_x + direction_dx[dir];
            y = walk_y + direction_dy[dir];
            if (x >= 21)
                x = 20;
            if (y >= 22)
                y = 21;
            if (x < 0)
                x = 0;
            if (y < 0)
                y = 0;
            walk_x = x;
            walk_y = y;
            combat_map->terrain[y][x] = terrain;
        }
    }
}


/* Gives the screen position of combat square (x, y), offset by (sub_x, sub_y) eighths of a
   square along its sides: the squares are 32x16-pixel diamonds, (0, 0) at the top. */
void far Combat_Square_To_Screen(int x, int y, int sub_x, int sub_y, int *screen_x, int *screen_y)
{
    register int sx;
    register int sy;

    sx = (x - y) * 16 + 158;
    sy = (x + y) * 8 - 80;
    sx += (sub_x - sub_y) * 2;
    sy += sub_x + sub_y;
    *screen_x = sx;
    *screen_y = sy;
}

/* Earth to Mud: turns the squares of terrain 0 or 2 in the 5x5 around combat square (x, y)
   to mud, which costs 12 to cross except in flight. */
void far Apply_Earth_To_Mud(int x, int y)
{
    register int dx;
    register int dy;
    register int center_x;

    center_x = x;  /* the original's register copy of x */
    for (dy = -2; dy < 3; dy++) {
        for (dx = -2; dx < 3; dx++) {
            if (combat_map->terrain[y + dy][center_x + dx] == 0 ||
                combat_map->terrain[y + dy][center_x + dx] == 2) {
                combat_map->mud[y + dy][center_x + dx] = 1;
                combat_map->walking_costs[y + dy][center_x + dx] = 12;
                combat_map->f_AD4[y + dy][center_x + dx] = 12;
                combat_map->sailing_costs[y + dy][center_x + dx] = 12;
            }
        }
    }
}

/* Gives the x of the combat square at screen position (screen_x, screen_y). */
int far Screen_To_Combat_Square_X(int screen_x, int screen_y)
{
    int x;

    x = ((screen_x - 158) / 2 + screen_y + 80) / 16;
    return x;
}

/* Gives the y of the combat square at screen position (screen_x, screen_y). */
int far Screen_To_Combat_Square_Y(int screen_x, int screen_y)
{
    int y;

    y = (screen_y + 80 - (screen_x - 158) / 2) / 16;
    return y;
}

/* Gives the x of the combat square at screen position (screen_x, screen_y) and, in *sub_x,
   how many sixteenths of the square along x the position lies into it. */
void far Screen_To_Combat_X_And_Offset(int screen_x, int screen_y, int *x, int *sub_x)
{
    int sixteenths;

    sixteenths = (screen_x - 158) / 2 + screen_y + 80;
    *x = sixteenths / 16;
    *sub_x = sixteenths % 16;
}

/* Gives the y of the combat square at screen position (screen_x, screen_y) and, in *sub_y,
   how many sixteenths of the square along y the position lies into it. */
void far Screen_To_Combat_Y_And_Offset(int screen_x, int screen_y, int *y, int *sub_y)
{
    int sixteenths;

    sixteenths = screen_y + 80 - (screen_x - 158) / 2;
    *y = sixteenths / 16;
    *sub_y = sixteenths % 16;
}

/* Loads the world data space (cities, map squares) back from COMBAT.TMP, where Save_World_Data_Space
   saved it before a screen that loaded its pictures there. */
void far Load_World_Data_Space(void)
{
    int rest_paragraphs;
    register int first_paragraphs;
    register int handle;

    /* In two parts, as a byte count must fit a signed int: at most 0x7FF paragraphs, then the rest */
    first_paragraphs = world_data_space_size;
    if (first_paragraphs > 0x800) {
        first_paragraphs = 0x7FF;
        rest_paragraphs = world_data_space_size - 0x7FF;
    } else
        rest_paragraphs = 0;
    handle = DOS_Open_File("COMBAT.TMP", "rb");
    DOS_Read_File(0, world_data_space, first_paragraphs << 4, 1, handle);
    DOS_Read_File(first_paragraphs << 4, world_data_space, rest_paragraphs << 4, 1, handle);
    DOS_Close_File(handle);
}

/* Saves the world data space (cities, map squares) to COMBAT.TMP, so that diplomacy, combat
   or the victory scene can load pictures there; Load_World_Data_Space loads it back. */
void far Save_World_Data_Space(void)
{
    int rest_paragraphs;
    register int first_paragraphs;
    register int handle;

    /* In two parts, as a byte count must fit a signed int: at most 0x7FF paragraphs, then the rest */
    first_paragraphs = world_data_space_size;
    if (first_paragraphs > 0x800) {
        first_paragraphs = 0x7FF;
        rest_paragraphs = world_data_space_size - 0x7FF;
    } else
        rest_paragraphs = 0;
    handle = DOS_Open_File("COMBAT.TMP", "wb");
    DOS_Write_File(0, world_data_space, first_paragraphs << 4, 1, handle);
    DOS_Write_File(first_paragraphs << 4, world_data_space, rest_paragraphs << 4, 1, handle);
    DOS_Close_File(handle);
}



