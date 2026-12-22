#include "MOM.H"
int (*terrain_type_tables)[256];    /* TERRTYPE records: square_terrain value by neighbour mask; 0 desert/tundra, 1 mountain/hills */
int grasslands_terrains[3] = {75, 162, 172};    /* read at 1-2 by a FUN_0FFA8(2) roll */
int forest_terrains[3] = {173, 163, 183};    /* read at 1-3 by a FUN_0FFA8(3) roll; [3] is the next array's 184 */
int desert_terrains[4] = {184, 174, 175, 175};    /* read at 1-3 by a FUN_0FFA8(3) roll */

/*
 * Sets a square's square_terrain tile to 0xB3, ORs player + 1 into its square_flags value, re-
 * picks it and its neighbours with FUN_C4992, clears its square_terrain_specials byte and lets
 * FUN_C5146 roll a new one.
 */
void far FUN_C4570(int x, int y, int plane, int player)
{
    square_terrain[plane][y][x] = 0xB3;
    square_flags[plane][y][x] = square_flags[plane][y][x] | (player + 1);
    FUN_C4992(x, y, plane);
    square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] & 0x2F;
    square_terrain_specials[plane][y][x] = 0;
    FUN_C5146(x, y, plane);
}

/* Recounts each wizard's volcanoes from the owners (player + 1) in square_flags' low three bits. */
void far Count_Volcanoes(void)
{
    int y;
    int owner;
    int volcanoes[10];
    register int player;
    register int plane;
    register int x;

    for (player = 0; player < num_players; player++) {
        volcanoes[player] = 0;
    }
    for (plane = 0; plane < 2; plane++) {
        for (y = 0; y < 40; y++) {
            for (x = 0; x < 60; x++) {
                owner = (unsigned char)square_flags[plane][y][x] & 7;
                if (owner > 0) {
                    volcanoes[owner - 1]++;
                }
            }
        }
    }
    for (player = 0; player < num_players; player++) {
        wizard_records[player].volcanoes = volcanoes[player];
    }
}
/*
 * Sets a square's square_terrain tile to one of grasslands_terrains picked by FUN_0FFA8(2), re-
 * picks it and its neighbours with FUN_C4992, and clears the low three (owner) bits of its
 * square_flags value.
 */
void far FUN_C46FA(int x, int y, int plane)
{
    square_terrain[plane][y][x] = grasslands_terrains[FUN_0FFA8(2)];
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
/* Like FUN_C46FA, but picks the square's tile from forest_terrains by FUN_0FFA8(3). */
void far FUN_C4786(int x, int y, int plane)
{
    square_terrain[plane][y][x] = forest_terrains[FUN_0FFA8(3)];
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
/* Like FUN_C46FA, but picks the square's tile from desert_terrains by FUN_0FFA8(3). */
void far FUN_C4812(int x, int y, int plane)
{
    square_terrain[plane][y][x] = desert_terrains[FUN_0FFA8(3)];
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
/* Like FUN_C46FA, but sets the square's tile to 0xA4 (terrain class 5). */
void far FUN_C489E(int x, int y, int plane)
{
    square_terrain[plane][y][x] = 0xA4;
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
/* Like FUN_C46FA, but sets the square's tile to 0xAB (terrain class 4). */
void far FUN_C4918(int x, int y, int plane)
{
    square_terrain[plane][y][x] = 0xAB;
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
/*
 * Allocates terrain_type_tables and loads five 512-byte records of the "TERRTYPE" file into it,
 * then re-picks the tiles of a square and its eight neighbours with Fit_Terrain_To_Neighbors.
 */
void far FUN_C4992(int x, int y, int plane)
{
    terrain_type_tables = Near_Allocate_First(0xA00);
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, (char *)terrain_type_tables, 0, 5, 0x200);
    Fit_Terrain_To_Neighbors(x, y, plane);
    Fit_Terrain_To_Neighbors(x - 1, y - 1, plane);
    Fit_Terrain_To_Neighbors(x, y - 1, plane);
    Fit_Terrain_To_Neighbors(x + 1, y - 1, plane);
    Fit_Terrain_To_Neighbors(x - 1, y, plane);
    Fit_Terrain_To_Neighbors(x + 1, y, plane);
    Fit_Terrain_To_Neighbors(x - 1, y + 1, plane);
    Fit_Terrain_To_Neighbors(x, y + 1, plane);
    Fit_Terrain_To_Neighbors(x + 1, y + 1, plane);
}
/*
 * Gives a Desert, Tundra, Mountain or Hills square the tile that joins it to the like squares among
 * its eight neighbours; other terrain stays. The return value means nothing. Only Terrain_Class
 * wraps x, so for an x just past the map's east or west edge the tile is stored one row off.
 */
int far Fit_Terrain_To_Neighbors(int x, int y, int plane)
{
    register int mask;    /* one bit per neighbour, clockwise from the northwest */

    if (y < 0) {    /* two tests, not one with ||, which compiles differently */
        return 0;
    }
    if (y >= 40) {
        return 0;
    }
    if (Terrain_Class(x, y, plane) == 3) {    /* Desert: the mask is of the unlike neighbours */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) != 3) mask += 1;
        if (Terrain_Class(x, y - 1, plane) != 3) mask += 2;
        if (Terrain_Class(x + 1, y - 1, plane) != 3) mask += 4;
        if (Terrain_Class(x + 1, y, plane) != 3) mask += 8;
        if (Terrain_Class(x + 1, y + 1, plane) != 3) mask += 0x10;
        if (Terrain_Class(x, y + 1, plane) != 3) mask += 0x20;
        if (Terrain_Class(x - 1, y + 1, plane) != 3) mask += 0x40;
        if (Terrain_Class(x - 1, y, plane) != 3) mask += 0x80;
        if (mask > 0) {
            square_terrain[plane][y][x] = terrain_type_tables[0][mask] + 0x122;
        } else {
            square_terrain[plane][y][x] = 0xA5;
        }
    }
    if (Terrain_Class(x, y, plane) == 6) {    /* Tundra: likewise */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) != 6) mask += 1;
        if (Terrain_Class(x, y - 1, plane) != 6) mask += 2;
        if (Terrain_Class(x + 1, y - 1, plane) != 6) mask += 4;
        if (Terrain_Class(x + 1, y, plane) != 6) mask += 8;
        if (Terrain_Class(x + 1, y + 1, plane) != 6) mask += 0x10;
        if (Terrain_Class(x, y + 1, plane) != 6) mask += 0x20;
        if (Terrain_Class(x - 1, y + 1, plane) != 6) mask += 0x40;
        if (Terrain_Class(x - 1, y, plane) != 6) mask += 0x80;
        if (mask > 0) {
            square_terrain[plane][y][x] = terrain_type_tables[0][mask] + 0x258;
        } else {
            square_terrain[plane][y][x] = 0xB5;
        }
    }
    if (Terrain_Class(x, y, plane) == 5) {    /* Mountain: the mask is of the like neighbours */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) == 5) mask += 1;
        if (Terrain_Class(x, y - 1, plane) == 5) mask += 2;
        if (Terrain_Class(x + 1, y - 1, plane) == 5) mask += 4;
        if (Terrain_Class(x + 1, y, plane) == 5) mask += 8;
        if (Terrain_Class(x + 1, y + 1, plane) == 5) mask += 0x10;
        if (Terrain_Class(x, y + 1, plane) == 5) mask += 0x20;
        if (Terrain_Class(x - 1, y + 1, plane) == 5) mask += 0x40;
        if (Terrain_Class(x - 1, y, plane) == 5) mask += 0x80;
        if (mask > 0) {
            square_terrain[plane][y][x] = terrain_type_tables[1][mask];
        } else {
            square_terrain[plane][y][x] = 0xA4;
        }
    }
    Map_EMM_Data();
    if (Terrain_Class(x, y, plane) == 4) {    /* Hills: likewise, each tile 0x10 past the Mountain one */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) == 4) mask += 1;
        if (Terrain_Class(x, y - 1, plane) == 4) mask += 2;
        if (Terrain_Class(x + 1, y - 1, plane) == 4) mask += 4;
        if (Terrain_Class(x + 1, y, plane) == 4) mask += 8;
        if (Terrain_Class(x + 1, y + 1, plane) == 4) mask += 0x10;
        if (Terrain_Class(x, y + 1, plane) == 4) mask += 0x20;
        if (Terrain_Class(x - 1, y + 1, plane) == 4) mask += 0x40;
        if (Terrain_Class(x - 1, y, plane) == 4) mask += 0x80;
        if (mask > 0) {
            if (terrain_type_tables[1][mask] >= 0x103) {
                square_terrain[plane][y][x] = terrain_type_tables[1][mask] + 0x10;
            } else {    /* apart from the else below, as written: merged, the code differs */
                square_terrain[plane][y][x] = 0xAB;
            }
        } else {
            square_terrain[plane][y][x] = 0xAB;
        }
    }
}





/* The terrain class Fit_Terrain_To_Neighbors matches neighbours by: 0 node or volcano, 1 ocean or shore,
   2 other land (rivers too), 3 desert, 4 hills, 5 mountain, 6 tundra; x wraps, off the top or bottom is 0. */
int far Terrain_Class(int x, int y, int plane)
{
    int terrain;

    if (x >= 60) {
        x -= 60;
    }
    if (x < 0) {
        x += 60;
    }
    if (y < 0) {
        return 0;
    }
    if (y >= 40) {
        return 0;
    }
    terrain = square_terrain[plane][y][x] % 762;
    if (terrain >= 0x25A) return 6;
    if (terrain == 1) return 2;
    if (terrain >= 0x1D9) return 1;
    if (terrain >= 0x1D4) return 2;
    if (terrain >= 0x1C4) return 1;
    if (terrain >= 0x124) return 3;
    if (terrain >= 0x113) return 4;
    if (terrain >= 0x103) return 5;
    if (terrain >= 0xE9) return 2;
    if (terrain >= 0xC5) return 1;
    if (terrain >= 0xB9) return 2;
    if (terrain < 0xA2) return 1;
    switch (terrain) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4:
        return 2;
    case 0xA3: case 0xB7: case 0xB8:
        return 2;
    case 0xA4:
        return 5;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0:
        return 3;
    case 0xA6: case 0xB1: case 0xB2:
        return 2;
    case 0xA7: case 0xB5: case 0xB6:
        return 6;
    case 0xA8:    /* cases of one class return apart, as written: merged, the code differs */
        return 0;
    case 0xA9:
        return 0;
    case 0xAA:
        return 0;
    case 0xB3:
        return 0;
    case 0xAB:
        return 4;
    }
    return 0;
}
/*
 * With a 1-in-5 chance (FUN_0FFA8(5) <= 1), rolls FUN_0FFA8(20) into a value 1-7, adds it to the
 * square's square_terrain_specials byte and keeps only the top three bits (& 0xE0); otherwise
 * returns 0.
 */
int far FUN_C5146(int x, int y, int plane)
{
    int bonus;
    int roll;

    if (FUN_0FFA8(5) > 1) {
        return 0;
    }
    roll = FUN_0FFA8(20);
    bonus = 0;
    switch (roll) {
    case 1: case 2: case 3: case 4: case 5:
        bonus = 1;
        break;
    case 6: case 7: case 8:
        bonus = 2;
        break;
    case 9: case 10: case 11:
        bonus = 3;
        break;
    case 12: case 13: case 14:
        bonus = 4;
        break;
    case 15: case 16:
        bonus = 5;
        break;
    case 17: case 18:
        bonus = 6;
        break;
    case 19: case 20:
        bonus = 7;
        break;
    }
    square_terrain_specials[plane][y][x] = (bonus + square_terrain_specials[plane][y][x]) & 0xE0;
}
/*
 * Loads record `record` of 20 14-byte names from the "CITYNAME" file, picks one at random that no
 * city_list record (of city_count) already uses (after 200 tries it loads a random record
 * instead), and copies it to dst.
 */
void far FUN_C5229(int record, char *dst, int dst_seg)
{
    int tries;
    int pick;
    char name[20];
    register int i;
    register char *names;

    names = Near_Allocate_First(0x118);
    Load_LBX_Records_To_Buffer("CITYNAME", 0, names, record, 1, 0x118);
    tries = 0;
retry:
    tries++;
    pick = FUN_0FFA8(20) - 1;
    for (i = 0; i < city_count; i++) {
        Far_String_Copy(name, 0, &city_list[i]);
        if (stricmp(name, names + pick * 14) == 0) {
            if (tries < 200) {
                goto retry;
            } else {
                Load_LBX_Records_To_Buffer("CITYNAME", 0, names, FUN_0FFA8(14) - 1, 1, 0x118);
            }
        }
    }
    Far_String_Copy(dst, dst_seg, (struct Spell_Data _seg *)0 + (struct Spell_Data near *)(names + pick * 14));
}
/*
 * Looks for a random city_list record of `player` (f_12) and a square within two of it (corners
 * excluded) whose square_terrain_specials low nibble is 1-7; returns the record and sets x, y,
 * plane, value (its outer loop runs only while found == 0, so as written it returns -1 at once).
 */
int far FUN_C5309(int player, register int *x, register int *y, int *plane, int *value)
{
    int tries;
    int found;
    int idx;
    int i;

    found = -1;
    for (tries = 0; tries < 100 && found == 0; tries++) {
        idx = FUN_0FFA8(city_count) - 1;
        if (city_list[idx].owner == player) {
            for (i = 0; i < 50 && found == -1; i++) {
                *x = FUN_0FFA8(5) - 3;
                *y = FUN_0FFA8(5) - 3;
                if ((*x == -2 && *y == -2) || (*x == 2 && *y == -2)
                    || (*x == -2 && *y == 2) || (*x == 2 && *y == 2)) {
                    continue;
                }
                *x += city_list[idx].x;
                *y += city_list[idx].y;
                if (*x < 0) {
                    *x += 60;
                }
                if (*x >= 60) {
                    *x -= 60;
                }
                if (*y <= 0) {
                    continue;
                }
                if (*y >= 40) {
                    continue;
                }
                *plane = city_list[idx].plane;
                if ((square_terrain_specials[*plane][*y][*x] & 0xF) != 0) {
                    if ((square_terrain_specials[*plane][*y][*x] & 0xF) < 8) {
                        found = idx;
                        *value = square_terrain_specials[*plane][*y][*x] & 0xF;
                    }
                }
            }
        }
    }
    return found;
}
/*
 * Like FUN_C5309, but wants a square of terrain class 4 or 5 whose square_terrain_specials low
 * nibble is 0, and sets value to 2 (1 in 4) or FUN_0FFA8(4) + 3; it too returns -1 at once as
 * written.
 */
int far FUN_C54B8(int player, register int *x, register int *y, int *plane, int *value)
{
    int tries;
    int found;
    int idx;
    int i;

    found = -1;
    for (tries = 0; tries < 100 && found == 0; tries++) {
        idx = FUN_0FFA8(city_count) - 1;
        if (city_list[idx].owner == player) {
            for (i = 0; i < 50 && found == -1; i++) {
                *x = FUN_0FFA8(5) - 3;
                *y = FUN_0FFA8(5) - 3;
                if ((*x == -2 && *y == -2) || (*x == 2 && *y == -2)
                    || (*x == -2 && *y == 2) || (*x == 2 && *y == 2)) {
                    continue;
                }
                *x += city_list[idx].x;
                *y += city_list[idx].y;
                if (*x < 0) {
                    *x += 60;
                }
                if (*x >= 60) {
                    *x -= 60;
                }
                if (*y <= 0) {
                    continue;
                }
                if (*y >= 40) {
                    continue;
                }
                *plane = city_list[idx].plane;
                if (Terrain_Class(*x, *y, *plane) == 4 || Terrain_Class(*x, *y, *plane) == 5) {
                    if ((square_terrain_specials[*plane][*y][*x] & 0xF) == 0) {
                        found = idx;
                        if (FUN_0FFA8(4) == 1) {
                            *value = 2;
                        } else {
                            *value = FUN_0FFA8(4) + 3;
                        }
                    }
                }
            }
        }
    }
    return found;
}
/* Puts terrain special `special` on a square (New Mine), keeping the top four bits of its byte. */
void far Set_Terrain_Special(int x, int y, int plane, int special)
{
    square_terrain_specials[plane][y][x] = (square_terrain_specials[plane][y][x] & 0xF0) | special;
}
/* Removes a square's terrain special (Depletion), keeping the top four bits of its byte. */
void far Remove_Terrain_Special(int x, int y, int plane)
{
    square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] & 0xF0;
}
/*
 * Works out anew which cities are joined by road (road_connections): those on one landmass that a
 * line of road squares links.
 */
void far Update_Road_Connections(void)
{
    int other_city;
    int landmass;
    int plane;
    int city_x;
    int city_y;
    int x;    /* of a map square, or relative to the city's */
    int y;
    int plane_size;    /* set, never used */
    int num_others;
    int i;
    int square;
    int road_nearby;
    int unused;
    int other_cities[100];    /* the later cities on the city's landmass */
    register int city;

    Map_EMM_Data();
    unused = 0;
    plane_size = 60 * 40;
    for (city = 0; city < city_count; city++) {
        for (i = 0; i < city_count / 8 + 1; i++) {
            city_list[city].road_connections[i] = 0;
        }
    }
    for (city = 0; city < city_count; city++) {
        plane = city_list[city].plane;
        city_x = city_list[city].x;
        city_y = city_list[city].y;
        landmass = square_landmass[plane][city_y][city_x];
        road_nearby = 0;
        for (y = -1; y < 2; y++) {
            for (x = -1; x < 2; x++) {
                if ((x != 0 || y != 0) && (square_flags[plane][y + city_y][x + city_x] & 8)) {
                    road_nearby = 1;
                }
            }
        }
        if (road_nearby != 1) {
            continue;
        }
        num_others = 0;
        for (other_city = city + 1; other_city < city_count; other_city++) {
            if (city_list[city].plane == city_list[other_city].plane
                && square_landmass[city_list[other_city].plane][city_list[other_city].y]
                                  [city_list[other_city].x] == landmass) {
                other_cities[num_others] = other_city;
                num_others++;
            }
        }
        if (num_others <= 0) {
            continue;
        }
        for (y = 0; y < 40; y++) {
            for (x = 0; x < 60; x++) {
                if (square_flags[plane][y][x] & 8) {    /* a road; another landmass's keeps its old cost */
                    if (square_landmass[plane][y][x] == landmass) {
                        path_map->move_cost[y][x] = 1;
                    }
                } else {
                    path_map->move_cost[y][x] = -1;
                }
            }
        }
        Find_Cheapest_Paths(city_x, city_y, path_map);
        for (i = 0; i < num_others; i++) {
            square = city_list[other_cities[i]].x + city_list[other_cities[i]].y * 60;
            if (path_map->prev_square[square] != square) {    /* a path reaches it */
                Far_Set_Bit(other_cities[i], city_list[city].road_connections);
                Far_Set_Bit(city, city_list[other_cities[i]].road_connections);
            }
        }
    }
}
/*
 * As Update_Road_Connections, but only for the cities on the landmass of square (x, y), where a road has just been
 * built, and, as planes are not compared, on the other plane's landmass of the same number.
 */
void far Update_Landmass_Road_Connections(int x, int y, int plane)
{
    int other_city;
    int city_landmass;
    int city_plane;
    int city_x;
    int city_y;
    int col;    /* of a map square, or relative to the city's */
    int row;
    int plane_size;    /* set, never used */
    int num_others;
    int i;
    int square;
    int road_nearby;
    int landmass;
    int other_cities[100];    /* the later cities on the landmass */
    register int city;

    Map_EMM_Data();
    plane_size = 60 * 40;
    landmass = square_landmass[plane][y][x];
    for (city = 0; city < city_count; city++) {
        city_plane = city_list[city].plane;
        city_x = city_list[city].x;
        city_y = city_list[city].y;
        city_landmass = square_landmass[city_plane][city_y][city_x];
        if (city_landmass == landmass) {
            for (i = 0; i < 13; i++) {
                city_list[city].road_connections[i] = 0;
            }
        }
    }
    for (city = 0; city < city_count; city++) {
        city_plane = city_list[city].plane;
        city_x = city_list[city].x;
        city_y = city_list[city].y;
        city_landmass = square_landmass[city_plane][city_y][city_x];
        if (city_landmass != landmass) {
            continue;
        }
        road_nearby = 0;
        for (row = -1; row < 2; row++) {
            for (col = -1; col < 2; col++) {
                if ((col != 0 || row != 0)
                    && (square_flags[city_plane][row + city_y][col + city_x] & 8)) {
                    road_nearby = 1;
                }
            }
        }
        if (road_nearby != 1) {
            continue;
        }
        num_others = 0;
        for (other_city = city + 1; other_city < city_count; other_city++) {
            if (city_list[city].plane == city_list[other_city].plane
                && square_landmass[city_list[other_city].plane][city_list[other_city].y]
                                  [city_list[other_city].x] == city_landmass) {
                other_cities[num_others] = other_city;
                num_others++;
            }
        }
        if (num_others <= 0) {
            continue;
        }
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_flags[city_plane][row][col] & 8) {    /* a road, as in Update_Road_Connections */
                    if (square_landmass[city_plane][row][col] == city_landmass) {
                        path_map->move_cost[row][col] = 1;
                    }
                } else {
                    path_map->move_cost[row][col] = -1;
                }
            }
        }
        Find_Cheapest_Paths(city_x, city_y, path_map);
        for (i = 0; i < num_others; i++) {
            square = city_list[other_cities[i]].x + city_list[other_cities[i]].y * 60;
            if (path_map->prev_square[square] != square) {    /* a path reaches it */
                Far_Set_Bit(other_cities[i], city_list[city].road_connections);
                Far_Set_Bit(city, city_list[other_cities[i]].road_connections);
            }
        }
    }
}
/*
 * Finds the path along which a computer player's units build a road from one square to another of the
 * same landmass, a square with a road costing half as much as one without. Puts the squares after
 * the first in path_xs, path_ys and returns their number, 0 if there is no path.
 */
int far Find_Road_Building_Path(int from_x, int from_y, int to_x, int to_y, int plane, signed char *path_xs,
                  signed char *path_ys)
{
    int landmass;
    int x;
    int y;
    int square;
    register int i;
    register int path_length;

    Map_EMM_Data();
    landmass = square_landmass[plane][from_y][from_x];
    if (landmass == 0) {
        return 0;
    }
    if (square_landmass[plane][to_y][to_x] != landmass) {
        return 0;
    }
    for (y = 0; y < 40; y++) {
        for (x = 0; x < 60; x++) {
            if (square_landmass[plane][y][x] == landmass) {
                if (square_flags[plane][y][x] & 8) {    /* a road */
                    path_map->move_cost[y][x] = 1;
                } else {
                    path_map->move_cost[y][x] = 2;
                }
            } else {
                path_map->move_cost[y][x] = -1;
            }
        }
    }
    if (path_map->move_cost[to_y][to_x] == -1) {
        return 0;
    }
    Find_Cheapest_Paths(from_x, from_y, path_map);
    /* The path is followed back from its end, its squares listed in the space after path_map. */
    path_length = 0;
    square = to_x + to_y * 60;
    while (path_map->prev_square[square] != square) {
        ((int far *)(path_map + 1))[path_length] = square;
        square = path_map->prev_square[square];
        path_length++;
    }
    for (i = 0; i < path_length; i++) {
        x = ((int far *)(path_map + 1))[path_length - 1 - i] % 60;
        y = ((int far *)(path_map + 1))[path_length - 1 - i] / 60;
        path_xs[i] = x;
        path_ys[i] = y;
    }
    return path_length;
}