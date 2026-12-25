/*
 * Changing the terrain: volcanoes, spells that change a square, and the tiles refitted round it;
 * minerals found and depleted; the roads that join cities; and names for new cities.
 */
#include "GLOBALS.H"
int (*terrain_type_tables)[256];    /* TERRTYPE records: square_terrain value by neighbor mask; 0
                                       desert/tundra, 1 mountain/hills */
/* read at 1-2 by a Roll_Die(2) roll */
int grasslands_terrains[3] = {0x4B, TERRAIN_GRASSLANDS, TERRAIN_GRASSLANDS_2};
/* read at 1-3 by a Roll_Die(3) roll; [3] is the next array's TERRAIN_FOREST_3 */
int forest_terrains[3] = {TERRAIN_GRASSLANDS_3, TERRAIN_FOREST, TERRAIN_FOREST_2};
/* read at 1-3 by a Roll_Die(3) roll */
int desert_terrains[4] = {TERRAIN_FOREST_3, TERRAIN_DESERT_2, TERRAIN_DESERT_3, TERRAIN_DESERT_3};

/*
 * Turns a square into a Volcano (Raise Volcano, Armageddon) owned by `player`, whose number + 1
 * goes in the low three bits of square_flags; clears its terrain special and lets Add_Random_Terrain_Special roll one.
 */
void far Change_Square_To_Volcano(int x, int y, int plane, int player)
{
    /* BUG: a square that Change Terrain, Raise Volcano, Armageddon, Gaia's Blessing or a cooling
       Volcano changes keeps its old terrain's movement costs. square_movement_costs is filled from
       the terrain only when the world is made (Set_Square_Movement_Costs), and neither this nor the
       other Change_Square_To_ routines update it. Fixed in CP 1.60 (W818FIX). */
    square_terrain[plane][y][x] = TERRAIN_VOLCANO;
    square_flags[plane][y][x] = square_flags[plane][y][x] | (player + 1);
    Fit_Terrain_Around_Square(x, y, plane);
    /* as written: overwritten at once */
    square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] & 0x2F;
    square_terrain_specials[plane][y][x] = 0;
    Add_Random_Terrain_Special(x, y, plane);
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
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (y = 0; y < MAP_HEIGHT; y++) {
            for (x = 0; x < MAP_WIDTH; x++) {
                owner = square_flags[plane][y][x] & 7;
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
 * Turns a square into Grasslands (Change Terrain, Gaia's Blessing), a tile of grasslands_terrains
 * at random, and clears the Volcano owner in the low three bits of its square_flags.
 */
void far Change_Square_To_Grasslands(int x, int y, int plane)
{
    square_terrain[plane][y][x] = grasslands_terrains[Roll_Die(2)];
    Fit_Terrain_Around_Square(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}

/* Turns a square into Forest (Change Terrain), a tile of forest_terrains at random, as
   Change_Square_To_Grasslands does. */
void far Change_Square_To_Forest(int x, int y, int plane)
{
    /* LATENT BUG: on one roll in three, Change Terrain would turn Grasslands into whatever tile
       follows forest_terrains. Roll_Die(3) gives 1 to 3, and forest_terrains[3] is past the array's
       end; nothing shows because the word there, desert_terrains[0], TERRAIN_FOREST_3, is a Forest tile. Fixed
       in CP 1.60 (W818FIX). */
    square_terrain[plane][y][x] = forest_terrains[Roll_Die(3)];
    Fit_Terrain_Around_Square(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}

/* Turns a square into Desert, a tile of desert_terrains at random, as Change_Square_To_Grasslands does. */
void far Unused_Change_Square_To_Desert(int x, int y, int plane)
{
    square_terrain[plane][y][x] = desert_terrains[Roll_Die(3)];
    Fit_Terrain_Around_Square(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}

/* Turns a square into Mountain (Change Terrain on a Volcano, a Volcano dying out), as
   Change_Square_To_Grasslands does. */
void far Change_Square_To_Mountain(int x, int y, int plane)
{
    square_terrain[plane][y][x] = TERRAIN_MOUNTAIN;
    Fit_Terrain_Around_Square(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}

/* Turns a square into Hills (Change Terrain on a Mountain, Gaia's Blessing on a Volcano), as
   Change_Square_To_Grasslands does. */
void far Change_Square_To_Hills(int x, int y, int plane)
{
    square_terrain[plane][y][x] = TERRAIN_HILLS;
    Fit_Terrain_Around_Square(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}

/*
 * Re-fits the tiles of a changed square and its eight neighbors to their neighbors, first loading
 * the "TERRTYPE" tables (terrain_type_tables) that Fit_Terrain_To_Neighbors reads.
 */
void far Fit_Terrain_Around_Square(int x, int y, int plane)
{
    terrain_type_tables = Near_Allocate_First(0xA00);
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, terrain_type_tables, 0, 5, 512);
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
 * its eight neighbors; other terrain stays. The return value means nothing.
 */
int far Fit_Terrain_To_Neighbors(int x, int y, int plane)
{
    int mask;    /* one bit per neighbor, clockwise from the northwest */

    /* BUG: when a square at x 0 or 59 changes, the squares across the map's west or east edge are
       not refitted; instead a square at x 59 up to two rows above the changed one, or at x 0 up to
       two rows below it (below Arcanus's bottom row, Myrror's top row), can turn into Desert,
       Tundra, Mountain or Hills, even an Ocean square. Only Terrain_Class wraps x: for x -1 or 60
       from Fit_Terrain_Around_Square, the tile fitted to the square across the edge is stored one
       row up (x 59) or down (x 0) */
    if (y < 0) {
        return 0;
    }
    if (y >= MAP_HEIGHT) {
        return 0;
    }
    if (Terrain_Class(x, y, plane) == TERRAIN_CLASS_DESERT) {    /* the mask is of the unlike neighbors */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_NW;
        if (Terrain_Class(x, y - 1, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_N;
        if (Terrain_Class(x + 1, y - 1, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_NE;
        if (Terrain_Class(x + 1, y, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_E;
        if (Terrain_Class(x + 1, y + 1, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_SE;
        if (Terrain_Class(x, y + 1, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_S;
        if (Terrain_Class(x - 1, y + 1, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_SW;
        if (Terrain_Class(x - 1, y, plane) != TERRAIN_CLASS_DESERT) mask += NEIGHBOR_W;
        if (mask > 0) {
            square_terrain[plane][y][x] = terrain_type_tables[0][mask] + TERRAIN_FIRST_DESERT_EDGE
                - TERRAIN_FIRST_SHORE;
        } else {
            square_terrain[plane][y][x] = TERRAIN_DESERT;
        }
    }
    if (Terrain_Class(x, y, plane) == TERRAIN_CLASS_TUNDRA) {    /* likewise */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_NW;
        if (Terrain_Class(x, y - 1, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_N;
        if (Terrain_Class(x + 1, y - 1, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_NE;
        if (Terrain_Class(x + 1, y, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_E;
        if (Terrain_Class(x + 1, y + 1, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_SE;
        if (Terrain_Class(x, y + 1, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_S;
        if (Terrain_Class(x - 1, y + 1, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_SW;
        if (Terrain_Class(x - 1, y, plane) != TERRAIN_CLASS_TUNDRA) mask += NEIGHBOR_W;
        if (mask > 0) {
            square_terrain[plane][y][x] = terrain_type_tables[0][mask] + TERRAIN_FIRST_TUNDRA_EDGE
                - TERRAIN_FIRST_SHORE;
        } else {
            square_terrain[plane][y][x] = TERRAIN_TUNDRA_2;
        }
    }
    if (Terrain_Class(x, y, plane) == TERRAIN_CLASS_MOUNTAIN) {    /* the mask is of the like neighbors */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_NW;
        if (Terrain_Class(x, y - 1, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_N;
        if (Terrain_Class(x + 1, y - 1, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_NE;
        if (Terrain_Class(x + 1, y, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_E;
        if (Terrain_Class(x + 1, y + 1, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_SE;
        if (Terrain_Class(x, y + 1, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_S;
        if (Terrain_Class(x - 1, y + 1, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_SW;
        if (Terrain_Class(x - 1, y, plane) == TERRAIN_CLASS_MOUNTAIN) mask += NEIGHBOR_W;
        if (mask > 0) {
            square_terrain[plane][y][x] = terrain_type_tables[1][mask];
        } else {
            square_terrain[plane][y][x] = TERRAIN_MOUNTAIN;
        }
    }
    Map_EMM_Data();
    if (Terrain_Class(x, y, plane) == TERRAIN_CLASS_HILLS) {    /* likewise, by the Mountain tiles of the same mask */
        mask = 0;
        if (Terrain_Class(x - 1, y - 1, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_NW;
        if (Terrain_Class(x, y - 1, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_N;
        if (Terrain_Class(x + 1, y - 1, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_NE;
        if (Terrain_Class(x + 1, y, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_E;
        if (Terrain_Class(x + 1, y + 1, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_SE;
        if (Terrain_Class(x, y + 1, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_S;
        if (Terrain_Class(x - 1, y + 1, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_SW;
        if (Terrain_Class(x - 1, y, plane) == TERRAIN_CLASS_HILLS) mask += NEIGHBOR_W;
        if (mask > 0) {
            if (terrain_type_tables[1][mask] >= TERRAIN_FIRST_MOUNTAIN_EDGE) {
                square_terrain[plane][y][x] = terrain_type_tables[1][mask] + TERRAIN_FIRST_HILLS_EDGE
                    - TERRAIN_FIRST_MOUNTAIN_EDGE;
            } else {    /* apart from the else below, as written: merged, the code differs */
                square_terrain[plane][y][x] = TERRAIN_HILLS;
            }
        } else {
            square_terrain[plane][y][x] = TERRAIN_HILLS;
        }
    }
}

/* The terrain class Fit_Terrain_To_Neighbors matches neighbors by; x wraps, off the top
   or bottom is TERRAIN_CLASS_NONE. */
int far Terrain_Class(int x, int y, int plane)
{
    int terrain;

    if (x >= MAP_WIDTH) {
        x -= MAP_WIDTH;
    }
    if (x < 0) {
        x += MAP_WIDTH;
    }
    if (y < 0) {
        return TERRAIN_CLASS_NONE;
    }
    if (y >= MAP_HEIGHT) {
        return TERRAIN_CLASS_NONE;
    }
    terrain = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (terrain >= TERRAIN_FIRST_TUNDRA_EDGE) return TERRAIN_CLASS_TUNDRA;
    if (terrain == TERRAIN_GRASSLANDS_5) return TERRAIN_CLASS_LAND;
    if (terrain >= TERRAIN_FIRST_RIVER_MOUTH_3) return TERRAIN_CLASS_WATER;
    if (terrain >= TERRAIN_FIRST_RIVER_3) return TERRAIN_CLASS_LAND;
    if (terrain >= TERRAIN_FIRST_RIVER_MOUTH_2) return TERRAIN_CLASS_WATER;
    if (terrain >= TERRAIN_FIRST_DESERT_EDGE) return TERRAIN_CLASS_DESERT;
    if (terrain >= TERRAIN_FIRST_HILLS_EDGE) return TERRAIN_CLASS_HILLS;
    if (terrain >= TERRAIN_FIRST_MOUNTAIN_EDGE) return TERRAIN_CLASS_MOUNTAIN;
    if (terrain >= TERRAIN_FIRST_RIVER_2) return TERRAIN_CLASS_LAND;
    if (terrain >= TERRAIN_FIRST_RIVER_MOUTH) return TERRAIN_CLASS_WATER;
    if (terrain >= TERRAIN_FIRST_RIVER) return TERRAIN_CLASS_LAND;
    if (terrain < TERRAIN_GRASSLANDS) return TERRAIN_CLASS_WATER;
    switch (terrain) {
    case TERRAIN_GRASSLANDS: case TERRAIN_GRASSLANDS_2: case TERRAIN_GRASSLANDS_3: case TERRAIN_GRASSLANDS_4:
        return TERRAIN_CLASS_LAND;
    case TERRAIN_FOREST: case TERRAIN_FOREST_2: case TERRAIN_FOREST_3:
        return TERRAIN_CLASS_LAND;
    case TERRAIN_MOUNTAIN:
        return TERRAIN_CLASS_MOUNTAIN;
    case TERRAIN_DESERT: case TERRAIN_DESERT_2: case TERRAIN_DESERT_3: case TERRAIN_DESERT_4:
        return TERRAIN_CLASS_DESERT;
    case TERRAIN_SWAMP: case TERRAIN_SWAMP_2: case TERRAIN_SWAMP_3:
        return TERRAIN_CLASS_LAND;
    case TERRAIN_TUNDRA: case TERRAIN_TUNDRA_2: case TERRAIN_TUNDRA_3:
        return TERRAIN_CLASS_TUNDRA;
    case TERRAIN_SORCERY_NODE:    /* cases of one class return apart, as written: merged, the code differs */
        return TERRAIN_CLASS_NONE;
    case TERRAIN_NATURE_NODE:
        return TERRAIN_CLASS_NONE;
    case TERRAIN_CHAOS_NODE:
        return TERRAIN_CLASS_NONE;
    case TERRAIN_VOLCANO:
        return TERRAIN_CLASS_NONE;
    case TERRAIN_HILLS:
        return TERRAIN_CLASS_HILLS;
    }
    return TERRAIN_CLASS_NONE;
}

/*
 * Gives a square a 1 in 5 chance of a mineral terrain special, Iron Ore to Adamantium Ore (but
 * see the BUG below). The return value means nothing.
 */
int far Add_Random_Terrain_Special(int x, int y, int plane)
{
    int special;
    int roll;

    if (Roll_Die(5) > 1) {
        return 0;
    }
    roll = Roll_Die(20);
    special = 0;
    switch (roll) {
    case 1: case 2: case 3: case 4: case 5:
        special = SPECIAL_IRON_ORE;
        break;
    case 6: case 7: case 8:
        special = SPECIAL_COAL;
        break;
    case 9: case 10: case 11:
        special = SPECIAL_SILVER_ORE;
        break;
    case 12: case 13: case 14:
        special = SPECIAL_GOLD_ORE;
        break;
    case 15: case 16:
        special = SPECIAL_GEMS;
        break;
    case 17: case 18:
        special = SPECIAL_MITHRIL_ORE;
        break;
    case 19: case 20:
        special = SPECIAL_ADAMANTIUM_ORE;
        break;
    }
    /* BUG: a new Volcano never gets a mineral. & 0xE0 keeps only the top three bits, dropping the
       special just added, and the byte its one caller, Change_Square_To_Volcano, has cleared stays
       0. Fixed in CP 1.60 (W276FIX). */
    square_terrain_specials[plane][y][x] = (special + square_terrain_specials[plane][y][x]) & 0xE0;
}

/*
 * Names a new city: copies to city_name one of the 20 names of the race's "CITYNAME" record, picked
 * at random until no city has it; after 200 tries a random race's record is taken instead.
 */
void far Pick_City_Name(int race, char far *city_name)
{
    int tries;
    int pick;
    char other_name[20];
    register int city;
    char *names;    /* the race's record: NUM_CITY_NAMES names */

    names = Near_Allocate_First(NUM_CITY_NAMES * CITY_NAME_SIZE);
    Load_LBX_Records_To_Buffer("CITYNAME", 0, names, race, 1, NUM_CITY_NAMES * CITY_NAME_SIZE);
    tries = 0;
retry:
    tries++;
    pick = Roll_Die(NUM_CITY_NAMES) - 1;
    for (city = 0; city < city_count; city++) {
        Far_String_Copy(other_name, 0, city_list[city].name);    /* segment 0: DS */
        if (stricmp(other_name, names + pick * CITY_NAME_SIZE) == 0) {
            if (tries < 200) {
                goto retry;
            } else {    /* the cities already passed are not checked again */
                Load_LBX_Records_To_Buffer("CITYNAME", 0, names, Roll_Die(NUM_RACES) - 1, 1,
                    NUM_CITY_NAMES * CITY_NAME_SIZE);
            }
        }
    }
    /* a far pointer of segment 0, which Far_String_Copy takes for DS */
    Far_String_Copy(city_name, names + pick * CITY_NAME_SIZE, 0);
}

/*
 * Finds the square of the Depletion event: a mineral (terrain special 1-7) in the city area of a
 * random city of `player`; returns the city, or -1, and sets x, y, plane and the mineral in special.
 */
int far Find_Depletion_Square(int player, int *x, int *y, int *plane, int *special)
{
    int city_tries;
    int city_found;
    int city;
    int square_tries;

    city_found = -1;
    /* BUG: the Depletion event never strikes. The loop runs while city_found == 0 where -1 is
       meant, so it never runs and -1 is returned at once. Fixed in CP 1.60 (W272FIX). */
    for (city_tries = 0; city_tries < 100 && city_found == 0; city_tries++) {
        city = Roll_Die(city_count) - 1;
        if (city_list[city].owner == player) {
            for (square_tries = 0; square_tries < 50 && city_found == -1; square_tries++) {
                *x = Roll_Die(5) - 3;
                *y = Roll_Die(5) - 3;
                if ((*x == -2 && *y == -2) || (*x == 2 && *y == -2)
                    || (*x == -2 && *y == 2) || (*x == 2 && *y == 2)) {
                    continue;    /* the corners are outside the city area */
                }
                *x += city_list[city].x;
                *y += city_list[city].y;
                if (*x < 0) {
                    *x += MAP_WIDTH;
                }
                if (*x >= MAP_WIDTH) {
                    *x -= MAP_WIDTH;
                }
                if (*y <= 0) {    /* row 0 too, as written; two tests, as || compiles differently */
                    continue;
                }
                if (*y >= MAP_HEIGHT) {
                    continue;
                }
                *plane = city_list[city].plane;
                if ((square_terrain_specials[*plane][*y][*x] & SPECIAL_MINERAL_MASK) != 0
                    && (square_terrain_specials[*plane][*y][*x] & SPECIAL_MINERAL_MASK) < 8) {
                    city_found = city;
                    *special = square_terrain_specials[*plane][*y][*x] & SPECIAL_MINERAL_MASK;
                }
            }
        }
    }
    return city_found;
}

/*
 * Finds the square of the New Mine event as Find_Depletion_Square does: a Hills or Mountain square with no
 * mineral, and rolls the new one into special: 2 Coal (1 in 4), else 4 Gold Ore to 7 Adamantium Ore.
 */
int far Find_New_Mine_Square(int player, int *x, int *y, int *plane, int *special)
{
    int city_tries;
    int city_found;
    int city;
    int square_tries;

    city_found = -1;
    /* BUG: the New Mine event never strikes. As in Find_Depletion_Square, the loop tests
       city_found == 0 where -1 is meant, so it never runs and -1 is returned. Fixed in CP 1.60
       (W272FIX). */
    for (city_tries = 0; city_tries < 100 && city_found == 0; city_tries++) {
        city = Roll_Die(city_count) - 1;
        if (city_list[city].owner == player) {
            for (square_tries = 0; square_tries < 50 && city_found == -1; square_tries++) {
                *x = Roll_Die(5) - 3;
                *y = Roll_Die(5) - 3;
                if ((*x == -2 && *y == -2) || (*x == 2 && *y == -2)
                    || (*x == -2 && *y == 2) || (*x == 2 && *y == 2)) {
                    continue;
                }
                *x += city_list[city].x;
                *y += city_list[city].y;
                if (*x < 0) {
                    *x += MAP_WIDTH;
                }
                if (*x >= MAP_WIDTH) {
                    *x -= MAP_WIDTH;
                }
                if (*y <= 0) {
                    continue;
                }
                if (*y >= MAP_HEIGHT) {
                    continue;
                }
                *plane = city_list[city].plane;
                if ((Terrain_Class(*x, *y, *plane) == TERRAIN_CLASS_HILLS
                    || Terrain_Class(*x, *y, *plane) == TERRAIN_CLASS_MOUNTAIN)
                    && (square_terrain_specials[*plane][*y][*x] & SPECIAL_MINERAL_MASK) == 0) {
                    city_found = city;
                    if (Roll_Die(4) == 1) {
                        *special = SPECIAL_COAL;
                    } else {
                        *special = Roll_Die(4) + 3;
                    }
                }
            }
        }
    }
    return city_found;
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
 * Changed in CP 1.60 (W816OPT): the cities a road joins are found with CP's new path search along
 * the road squares.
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
    int unused_plane_size;
    int num_others;
    int i;
    int square;
    int road_nearby;
    int unused;
    int other_cities[MAX_CITIES];    /* the later cities on the city's landmass */
    int city;

    Map_EMM_Data();
    unused = 0;
    unused_plane_size = MAP_WIDTH * MAP_HEIGHT;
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
        /* BUG: a city at x 0 whose only road nearby lies to its southwest, across the map's west
           edge, or at x 59 with its only road to its northeast, across the east edge, loses its
           road connections to the cities after it in the list, and their gold bonus; a road due
           west or east across the edge is seen. x + city_x is not wrapped, so the squares across
           the edge are read one row up (x 0) or down (x 59), road_nearby stays 0 and the city's
           search for the cities after it is skipped */
        for (y = -1; y < 2; y++) {
            for (x = -1; x < 2; x++) {
                if ((x != 0 || y != 0) && (square_flags[plane][y + city_y][x + city_x] & SQUARE_ROAD)) {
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
                && square_landmass[city_list[other_city].plane][city_list[other_city].y][city_list[other_city].x]
                    == landmass) {
                other_cities[num_others] = other_city;
                num_others++;
            }
        }
        if (num_others <= 0) {
            continue;
        }
        for (y = 0; y < MAP_HEIGHT; y++) {
            for (x = 0; x < MAP_WIDTH; x++) {
                if (square_flags[plane][y][x] & SQUARE_ROAD) {    /* another landmass's keeps its old cost */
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
            square = city_list[other_cities[i]].x + city_list[other_cities[i]].y * MAP_WIDTH;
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
 * Changed in CP 1.60 (W816OPT): the cities a road joins are found with CP's new path search along
 * the road squares.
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
    int unused_plane_size;
    int num_others;
    int i;
    int square;
    int road_nearby;
    int landmass;
    int other_cities[MAX_CITIES];    /* the later cities on the landmass */
    int city;

    Map_EMM_Data();
    unused_plane_size = MAP_WIDTH * MAP_HEIGHT;
    landmass = square_landmass[plane][y][x];
    for (city = 0; city < city_count; city++) {
        city_plane = city_list[city].plane;
        city_x = city_list[city].x;
        city_y = city_list[city].y;
        city_landmass = square_landmass[city_plane][city_y][city_x];
        if (city_landmass == landmass) {
            for (i = 0; i < ROAD_CONNECTION_BYTES; i++) {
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
        /* BUG: as in Update_Road_Connections, a city at x 0 whose only road nearby lies to its
           southwest across the map's west edge, or at x 59 to its northeast across the east edge,
           loses its road connections to the cities after it in the list, and their gold bonus.
           col + city_x is not wrapped */
        for (row = -1; row < 2; row++) {
            for (col = -1; col < 2; col++) {
                if ((col != 0 || row != 0)
                    && (square_flags[city_plane][row + city_y][col + city_x] & SQUARE_ROAD)) {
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
                && square_landmass[city_list[other_city].plane][city_list[other_city].y][city_list[other_city].x]
                    == city_landmass) {
                other_cities[num_others] = other_city;
                num_others++;
            }
        }
        if (num_others <= 0) {
            continue;
        }
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_flags[city_plane][row][col] & SQUARE_ROAD) {    /* as in Update_Road_Connections */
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
            square = city_list[other_cities[i]].x + city_list[other_cities[i]].y * MAP_WIDTH;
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
 * Changed in CP 1.60 (W816OPT): the road's path is found with CP's new path search.
 */
int far Find_Road_Building_Path(int from_x, int from_y, int to_x, int to_y, int plane, signed char *path_xs,
                  signed char *path_ys)
{
    int landmass;
    int x;
    int y;
    int square;
    register int i;
    int path_length;

    Map_EMM_Data();
    landmass = square_landmass[plane][from_y][from_x];
    if (landmass == 0) {
        return 0;
    }
    if (square_landmass[plane][to_y][to_x] != landmass) {
        return 0;
    }
    for (y = 0; y < MAP_HEIGHT; y++) {
        for (x = 0; x < MAP_WIDTH; x++) {
            if (square_landmass[plane][y][x] == landmass) {
                if (square_flags[plane][y][x] & SQUARE_ROAD) {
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
    /* The path is followed back from its end. */
    path_length = 0;
    square = to_x + to_y * MAP_WIDTH;
    while (path_map->prev_square[square] != square) {
        path_map->path_squares[path_length] = square;
        square = path_map->prev_square[square];
        path_length++;
    }
    for (i = 0; i < path_length; i++) {
        x = path_map->path_squares[path_length - 1 - i] % MAP_WIDTH;
        y = path_map->path_squares[path_length - 1 - i] / MAP_WIDTH;
        path_xs[i] = x;
        path_ys[i] = y;
    }
    return path_length;
}