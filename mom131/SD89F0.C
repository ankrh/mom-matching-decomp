/*
 * FUN_D89F0: gathers what the city_list, wizard_fortresses, tower_sites, magic_nodes and lair_sites records at map cell
 *            (x, y, plane) set, a kind from the FUN_ED62B..FUN_ED9BC tests and the bit-8 mask of
 *            the 3x3 square_flags cells around it, reseeds from the cell and, unless skip_combat_map_build, calls FUN_D8FC8.
 * FUN_D8FC8: sets combat_map->f_14F2 from a and, for a of 2 or 3, places up to n f_14F6/f_1516 cells
 *            with f_1536 kinds from combat_fortress_picture; then builds the f_39C/f_56A grids (by terrain e)
 *            and the tile, cost and decoration grids through the routines below.
 * FUN_D994E: scatters a random number of decorations (count set by a) in random clusters over
 *            free cells of combat_map's grid, recording their screen positions and random kinds in
 *            f_E72, f_F3A and f_1002 and raising f_738 and f_AD4 of each cell used, up to 4.
 * FUN_D9D83: places a random number of objects (count set by a) on random free cells of
 *            combat_map's grid, recording their screen positions in f_10CC and f_1194 and a kind
 *            from terrain_feature_pictures in f_125C, and raising f_738 and f_AD4 of each cell used, up to 4.
 * FUN_DA0AE: clears the 22x21 byte grid combat_map->f_56A, walks random paths out from the centre
 *            for the flagged sides, sets connection bits from each marked cell's neighbours and
 *            randomly clears bit 0.
 * FUN_DA7F3: if p[4] is set, walks a random path from the bottom edge of the 22x21 byte grid
 *            combat_map->f_39C towards its right edge, marking each cell it visits with 3.
 * FUN_DA9E1: over 10 passes, sets each empty cell of combat_map->f_39C to 2 when both its horizontal
 *            or both its vertical neighbours are 2.
 * FUN_DAAB6: over 8 passes, clears each cell of combat_map->f_39C that is 1 and has a neighbour of 2
 *            or a set f_56A cell; if a is set, also clears the 1s in rows 10-13, columns 5-8.
 * FUN_DAC50: sets each combat_map->f_0 tile from its combat_map->f_39C cell and that cell's neighbours:
 *            edge tiles next to 2s, joined tiles along 3s, random tiles for 2, 4 and 5, and one
 *            of 16 shapes for 1.
 * FUN_DB3C8: sets the f_738, f_906, f_AD4 and f_CA2 grids of combat_map from each f_39C cell's
 *            type and the set f_56A cells, fills the four corner triangles with 0xFF and, unless
 *            f_14F2 is 0 or 2, also cell (11, 6).
 * FUN_DB7D5: count times, walks a random path of FUN_0FFA8(range) + base steps from a random
 *            cell of combat_map->f_39C, clamped to the grid, setting each cell it visits to value.
 * FUN_DB8CE: converts grid cell (x, y) plus a sub-cell offset to isometric screen coordinates
 *            *sx = (x - y) * 16 + 158 + (sub_x - sub_y) * 2, *sy = (x + y) * 8 - 80 + sub_x + sub_y.
 * FUN_DB912: over the 5x5 cells around (x, y), marks each f_39C cell of 0 or 2 in combat_map->f_1324
 *            and sets its f_738, f_AD4 and f_CA2 cells to 12.
 * FUN_DB9DC: converts screen position (sx, sy) to grid x: ((sx - 158) / 2 + sy + 80) / 16.
 * FUN_DBA05: converts screen position (sx, sy) to grid y: (sy + 80 - (sx - 158) / 2) / 16.
 * FUN_DBA32: splits v = (sx - 158) / 2 + sy + 80 into grid x *x = v / 16 and sub-cell *sub_x = v % 16.
 * FUN_DBA68: splits v = sy + 80 - (sx - 158) / 2 into grid y *y = v / 16 and sub-cell *sub_y = v % 16.
 * FUN_DBAA0: opens a file and writes world_data_space_size paragraphs from segment world_data_space to it, in two parts
 *            (at most 0x7FF paragraphs, then the rest), then closes it.
 * FUN_DBB1E: opens the same file for reading and reads world_data_space_size paragraphs back into segment world_data_space,
 *            in the same two parts, then closes it.
 */
#include "MOM.H"
int defender_floating_island; /* 1 if the defender has a Floating Island in the combat */
int attacker_floating_island; /* 1 if the attacker has a Floating Island in the combat */
int direction_dx[5] = {0, -1, 0, 1, 0}; /* combat grid x step of direction 0 south, 1 west, 2 north, 3 east */
int direction_dy[5] = {1, 0, -1, 0, 0}; /* combat grid y step of the same directions */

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
    if (FUN_ED62B(x, y, plane) == 1)
        e = 6;
    else if (FUN_ED8B7(x, y, plane) == 1)
        e = 2;
    else if (FUN_ED904(x, y, plane) == 1) {
        e = 4;
        city_walls_style = 0;
    } else if (FUN_ED95D(x, y, plane) == 1) {
        e = 3;
        city_walls_style = 0;
    } else if (FUN_EDA0F(x, y, plane) == 1 || FUN_EDA5A(x, y, plane) == 1)
        e = 1;
    else if (FUN_ECC94(x, y, plane) == 1)
        e = 1;
    else if (FUN_ED9BC(x, y, plane) == 1)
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
    FUN_F2840();
}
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
                        combat_map->house_pictures[k] = (&combat_fortress_picture)[b * 5 + FUN_0FFA8(5)];
                        k++;
                    }
                }
            }
            combat_map->num_houses = 12;
        } else {
            for (combat_map->num_houses = 0; combat_map->num_houses < n;) {
                rx = FUN_0FFA8(4) - 1;
                ry = FUN_0FFA8(4) - 1;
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
                    combat_map->house_pictures[combat_map->num_houses] = (&combat_fortress_picture)[b * 5 + FUN_0FFA8(5)];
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
                        combat_map->house_pictures[k] = (&combat_fortress_picture)[b * 5 + FUN_0FFA8(5)];
                        k++;
                    }
                }
            }
            combat_map->num_houses = 11;
        } else {
            for (combat_map->num_houses = 0; combat_map->num_houses < n;) {
                rx = FUN_0FFA8(4) - 1;
                ry = FUN_0FFA8(4) - 1;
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
                    combat_map->house_pictures[combat_map->num_houses] = (&combat_fortress_picture)[b * 5 + FUN_0FFA8(5)];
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
        FUN_DB7D5(1, range, 8, 3);
        FUN_DB7D5(2, count, 4, 0);
        if (e == 1)
            FUN_DA7F3(f);
        FUN_DA0AE(a, c);
        FUN_DAAB6(a);
        FUN_DA9E1();
    }
    FUN_DAC50(e);
    FUN_DB3C8(a, j);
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
        total = FUN_0FFA8(20);
    else if (a == 3)
        total = FUN_0FFA8(10);
    else if (a == 4)
        total = FUN_0FFA8(40);
    else if (a == 5)
        total = FUN_0FFA8(20);
    else
        total = FUN_0FFA8(30) + 30;
    combat_map->num_decorations = 0;
    if (total == 0)
        return 0;
    groups = FUN_0FFA8(4) + total / 10;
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
        cx = FUN_0FFA8(21) - 1;
        cy = FUN_0FFA8(22) - 1;
        if (combat_map->roads[cy][cx] != 0)
            goto retry;
        if (combat_map->terrain[cy][cx] != 0)
            goto retry;
        if (combat_map->tiles[cy][cx] == 0xFF)
            goto retry;
        for (k = 0; k < per; k++) {
            x = FUN_0FFA8(7) + cx - 4;
            y = FUN_0FFA8(7) + cy - 4;
            sub_x = FUN_0FFA8(6);
            sub_y = FUN_0FFA8(6);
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
            FUN_DB8CE(x, y, sub_x, sub_y, &sx, &sy);
            if (bad == 0 && sx > 0 && sx < 320 && sy > 0 && sy < 180) {
                combat_map->decoration_x[combat_map->num_decorations] = sx - 5;
                combat_map->decoration_y[combat_map->num_decorations] = sy;
                if (combat_map->walking_costs[y][x] < 4)
                    combat_map->walking_costs[y][x] = combat_map->walking_costs[y][x] + 1;
                if (combat_map->f_AD4[y][x] < 4)
                    combat_map->f_AD4[y][x] = combat_map->f_AD4[y][x] + 1;
                combat_map->decoration_kinds[combat_map->num_decorations] = FUN_0FFA8(5) - 1;
                combat_map->num_decorations++;
            } else {
                tries++;
                if (tries < 500)
                    k--;
            }
        }
    }
}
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
        total = FUN_0FFA8(5) - 1;
    else if (a == 3)
        total = FUN_0FFA8(8) - 1;
    else if (a == 4)
        total = FUN_0FFA8(12);
    else if (a == 5)
        total = FUN_0FFA8(12) + 4;
    else
        total = FUN_0FFA8(8);
    combat_map->num_features = 0;
    for (k = 0; k < total; k++) {
        x = FUN_0FFA8(21) - 1;
        y = FUN_0FFA8(22) - 1;
        sub_x = FUN_0FFA8(2) + 3;
        sub_y = FUN_0FFA8(2) + 3;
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
        FUN_DB8CE(x, y, sub_x, sub_y, &sx, &sy);
        if (bad == 0 && sx > 0 && sx < 320 && sy > 0 && sy < 180) {
            combat_map->feature_x[combat_map->num_features] = sx - 5;
            combat_map->feature_y[combat_map->num_features] = sy;
            if (combat_map->walking_costs[y][x] < 4)
                combat_map->walking_costs[y][x] = combat_map->walking_costs[y][x] + 1;
            if (combat_map->f_AD4[y][x] < 4)
                combat_map->f_AD4[y][x] = combat_map->f_AD4[y][x] + 1;
            combat_map->feature_pictures[combat_map->num_features] = terrain_feature_pictures[FUN_0FFA8(5) - 1];
            combat_map->num_features++;
        } else
            k--;
    }
}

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
                    if (FUN_0FFA8(4) != 1)
                        dir = 3;
                    else
                        dir = FUN_0FFA8(4) - 1;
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
                    if (FUN_0FFA8(3) != 1)
                        dir = 2;
                    else
                        dir = FUN_0FFA8(4) - 1;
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
                    if (FUN_0FFA8(4) != 1)
                        dir = 1;
                    else
                        dir = FUN_0FFA8(4) - 1;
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
                    if (FUN_0FFA8(4) != 1)
                        dir = 0;
                    else
                        dir = FUN_0FFA8(4) - 1;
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
            if (combat_map->roads[y][x] != 0 && FUN_0FFA8(2) == 1)
                combat_map->roads[y][x] = combat_map->roads[y][x] & 0xFE;
}
void far FUN_DA7F3(int *p)
{
    int x;
    int y;
    int nx;
    int ny;
    int alt;
    int ok;
    int dir;

    alt = 0;
    if (p[4] != 1)
        return;
    if (p[5] == 1 || p[2] == 1 || p[3] == 1 || p[6] == 1) {
        x = 7;
        y = 20;
        while (x < 20 && y > 0) {
            if (FUN_0FFA8(2) != 1) {
                if (alt == 0)
                    dir = 3;
                else
                    dir = 2;
            } else
                dir = FUN_0FFA8(4) - 1;
            alt = 1 - alt;
            nx = x + direction_dx[dir];
            ny = y + direction_dy[dir];
            ok = 1;
            if (dir == 1)
                ok = 0;
            if (dir == 0)
                ok = 0;
            if (nx >= 0 && nx < 21 && ny >= 0 && ok == 1 && ny < 22) {
                x = nx;
                y = ny;
                combat_map->terrain[y][x] = 3;
            }
        }
    } else if (p[0] == 1 || p[1] == 1 || p[7] == 1 || p[8] == 1) {
        x = FUN_0FFA8(8) + 4;
        y = 20;
        while (x < 20 && y < 21) {
            if (FUN_0FFA8(2) != 1) {
                if (alt == 0)
                    dir = 3;
                else
                    dir = 0;
            } else
                dir = FUN_0FFA8(4) - 1;
            alt = 1 - alt;
            nx = x + direction_dx[dir];
            ny = y + direction_dy[dir];
            ok = 1;
            if (dir == 1)
                ok = 0;
            if (dir == 2)
                ok = 0;
            if (nx >= 0 && nx < 21 && ny >= 0 && ok == 1 && ny < 22) {
                x = nx;
                y = ny;
                combat_map->terrain[y][x] = 3;
            }
        }
    }
}

void far FUN_DA9E1(void)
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

void far FUN_DAAB6(int a)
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
    if (a != 0) {
        for (y = 10; y <= 13; y++)
            for (x = 5; x <= 8; x++)
                if (combat_map->terrain[y][x] == 1)
                    combat_map->terrain[y][x] = 0;
    }
}

void far FUN_DAC50(int a)
{
    int n0;
    int n1;
    int n2;
    int n3;
    int n4;
    int n5;
    int n6;
    int n7;
    int n8;
    int shape;
    int base0;
    int base1;
    int base2;
    int base3;
    int base4;
    register int x;
    register int y;

    base0 = 0;
    base1 = 0;
    base2 = 0;
    base3 = 0;
    base4 = 0;
    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            n0 = combat_map->terrain[y - 1][x - 1];
            n1 = combat_map->terrain[y - 1][x];
            n2 = combat_map->terrain[y - 1][x + 1];
            n3 = combat_map->terrain[y][x - 1];
            n4 = combat_map->terrain[y][x];
            n5 = combat_map->terrain[y][x + 1];
            n6 = combat_map->terrain[y + 1][x - 1];
            n7 = combat_map->terrain[y + 1][x];
            n8 = combat_map->terrain[y + 1][x + 1];
            if (y == 0) {
                n0 = 0;
                n1 = 0;
                n2 = 0;
            }
            if (y == 21) {
                n6 = 0;
                n7 = 0;
                n8 = 0;
            }
            if (x == 0) {
                n0 = 0;
                n3 = 0;
                n6 = 0;
            }
            if (x == 20) {
                n2 = 0;
                n5 = 0;
                n8 = 0;
            }
            if (n4 == 0) {
                if (n5 == 2) {
                    if (n1 == 2)
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 27;
                    else if (n7 == 2)
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 11;
                    else
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 29;
                } else if (n1 == 2) {
                    if (n3 == 2)
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 21;
                    else
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 23;
                } else if (n3 == 2) {
                    if (n1 == 2)
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 21;
                    else if (n7 == 2)
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 15;
                    else
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 17;
                } else if (n7 == 2) {
                    if (n5 == 2)
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 11;
                    else if (n3 == 2)
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 15;
                    else
                        combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 9;
                } else if (n8 == 2)
                    combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 7;
                else if (n2 == 2)
                    combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 25;
                else if (n0 == 2)
                    combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 19;
                else if (n6 == 2)
                    combat_map->tiles[y][x] = FUN_0FFA8(2) + base2 + 13;
                else
                    combat_map->tiles[y][x] = FUN_0FFA8(4) + base0 - 1;
            }
            if (combat_map->terrain[y][x] == 3) {
                if (y == 0) {
                    n0 = 3;
                    n1 = 3;
                    n2 = 3;
                }
                if (y == 21) {
                    n6 = 3;
                    n7 = 3;
                    n8 = 3;
                }
                if (x == 0) {
                    n0 = 3;
                    n3 = 3;
                    n6 = 3;
                }
                if (x == 20) {
                    n2 = 3;
                    n5 = 3;
                    n8 = 3;
                }
                if (n3 == 3 && n5 == 3)
                    combat_map->tiles[y][x] = (FUN_0FFA8(2) - 1) * 6 + 56;
                if (n1 == 3 && n7 == 3)
                    combat_map->tiles[y][x] = (FUN_0FFA8(2) - 1) * 6 + 57;
                if (n1 == 3 && n3 == 3)
                    combat_map->tiles[y][x] = (FUN_0FFA8(2) - 1) * 6 + 58;
                if (n5 == 3 && n1 == 3)
                    combat_map->tiles[y][x] = (FUN_0FFA8(2) - 1) * 6 + 59;
                if (n7 == 3 && n5 == 3)
                    combat_map->tiles[y][x] = (FUN_0FFA8(2) - 1) * 6 + 60;
                if (n3 == 3 && n7 == 3)
                    combat_map->tiles[y][x] = (FUN_0FFA8(2) - 1) * 6 + 61;
                if (y == 0) {
                    n0 = 0;
                    n1 = 0;
                    n2 = 0;
                }
                if (y == 21) {
                    n6 = 0;
                    n7 = 0;
                    n8 = 0;
                }
                if (x == 0) {
                    n0 = 0;
                    n3 = 0;
                    n6 = 0;
                }
                if (x == 20) {
                    n2 = 0;
                    n5 = 0;
                    n8 = 0;
                }
            }
            if (n4 == 2)
                combat_map->tiles[y][x] = FUN_0FFA8(4) + base1 + 3;
            if (n4 == 4)
                combat_map->tiles[y][x] = FUN_0FFA8(4) + 47;
            if (n4 == 5)
                combat_map->tiles[y][x] = FUN_0FFA8(4) + 51;
            if (n4 == 1) {
                if (n1 == 1) {
                    if (n5 == 1) {
                        if (n7 == 1) {
                            if (n3 == 1)
                                shape = 4;
                            else
                                shape = 10;
                        } else {
                            if (n3 == 1)
                                shape = 13;
                            else
                                shape = 12;
                        }
                    } else {
                        if (n7 == 1) {
                            if (n3 == 1)
                                shape = 11;
                            else
                                shape = 1;
                        } else {
                            if (n3 == 1)
                                shape = 14;
                            else
                                shape = 5;
                        }
                    }
                } else if (n5 == 1) {
                    if (n7 == 1) {
                        if (n3 == 1)
                            shape = 8;
                        else
                            shape = 7;
                    } else {
                        if (n3 == 1)
                            shape = 3;
                        else
                            shape = 2;
                    }
                } else if (n7 == 1) {
                    if (n3 == 1)
                        shape = 9;
                    else
                        shape = 0;
                } else {
                    if (n3 == 1)
                        shape = 6;
                    else
                        shape = 15;
                }
                combat_map->tiles[y][x] = shape + base4 + 32;
            }
        }
    }
}

void far FUN_DB3C8(int a, int b)
{
    register int y;
    register int x;
    register int cell;

    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            cell = combat_map->terrain[y][x];
            switch (cell) {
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
            cell = combat_map->roads[y][x];
            if (cell != 0 && cell != 0x81) {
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

void far FUN_DB7D5(int value, int count, int range, int base)
{
    int i;
    int rx;
    int ry;
    int x0;
    int y0;
    int dir;
    int unused;
    int len;
    int j;
    register int x;
    register int y;

    for (i = 0; i < count; i++) {
        rx = FUN_0FFA8(21) - 1;
        ry = FUN_0FFA8(22) - 1;
        x0 = direction_dx[FUN_0FFA8(4) - 1] + rx;
        y0 = direction_dy[FUN_0FFA8(4) - 1] + ry;
        unused = -1;
        len = FUN_0FFA8(range) + base;
        for (j = 0; j < len; j++) {
            dir = FUN_0FFA8(4) - 1;
            x = x0 + direction_dx[dir];
            y = y0 + direction_dy[dir];
            if (x >= 21)
                x = 20;
            if (y >= 22)
                y = 21;
            if (x < 0)
                x = 0;
            if (y < 0)
                y = 0;
            x0 = x;
            y0 = y;
            combat_map->terrain[y][x] = value;
        }
    }
}


void far FUN_DB8CE(int x, int y, int sub_x, int sub_y, int *sx, int *sy)
{
    register int px;
    register int py;

    px = (x - y) * 16 + 158;
    py = (x + y) * 8 - 80;
    px += (sub_x - sub_y) * 2;
    py += sub_x + sub_y;
    *sx = px;
    *sy = py;
}

void far FUN_DB912(int x, int y)
{
    register int j;
    register int i;
    register int k;

    k = x;
    for (i = -2; i < 3; i++) {
        for (j = -2; j < 3; j++) {
            if (combat_map->terrain[y + i][k + j] == 0 || combat_map->terrain[y + i][k + j] == 2) {
                combat_map->mud[y + i][k + j] = 1;
                combat_map->walking_costs[y + i][k + j] = 12;
                combat_map->f_AD4[y + i][k + j] = 12;
                combat_map->sailing_costs[y + i][k + j] = 12;
            }
        }
    }
}

int far FUN_DB9DC(int sx, int sy)
{
    int x;

    x = ((sx - 158) / 2 + sy + 80) / 16;
    return x;
}

int far FUN_DBA05(int sx, int sy)
{
    int y;

    y = (sy + 80 - (sx - 158) / 2) / 16;
    return y;
}

void far FUN_DBA32(int sx, int sy, int *x, int *sub_x)
{
    int v;

    v = (sx - 158) / 2 + sy + 80;
    *x = v / 16;
    *sub_x = v % 16;
}

void far FUN_DBA68(int sx, int sy, int *y, int *sub_y)
{
    int v;

    v = sy + 80 - (sx - 158) / 2;
    *y = v / 16;
    *sub_y = v % 16;
}

void far FUN_DBAA0(void)
{
    int rest;
    register int n;
    register int fp;

    n = world_data_space_size;
    if (n > 0x800) {
        n = 0x7FF;
        rest = world_data_space_size - 0x7FF;
    } else
        rest = 0;
    fp = DOS_Open_File("COMBAT.TMP", "rb");
    DOS_Read_File(0, world_data_space, n << 4, 1, fp);
    DOS_Read_File(n << 4, world_data_space, rest << 4, 1, fp);
    DOS_Close_File(fp);
}

void far FUN_DBB1E(void)
{
    int rest;
    register int n;
    register int fp;

    n = world_data_space_size;
    if (n > 0x800) {
        n = 0x7FF;
        rest = world_data_space_size - 0x7FF;
    } else
        rest = 0;
    fp = DOS_Open_File("COMBAT.TMP", "wb");
    DOS_Write_File(0, world_data_space, n << 4, 1, fp);
    DOS_Write_File(n << 4, world_data_space, rest << 4, 1, fp);
    DOS_Close_File(fp);
}



