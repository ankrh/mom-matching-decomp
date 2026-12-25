/*
 * What a square of the overland map is and gives: tests of its terrain, and the food, production,
 * gold, power and unit cost cuts that it brings a city.
 */
#include "GLOBALS.H"
/* Lifts Corruption from a square: clears its SQUARE_CORRUPTION flag. */
void far Remove_Corruption(int x, int y, int plane)
{
    square_flags[plane][y][x] = square_flags[plane][y][x] & ~SQUARE_CORRUPTION;
}

/* Returns 1 if the square is a Sorcery, Nature or Chaos node, else 0. */
int far Square_Is_Node(int x, int y, int plane)
{
    int unused = 0;
    unsigned tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_SORCERY_NODE || tile == TERRAIN_CHAOS_NODE || tile == TERRAIN_NATURE_NODE)
        return 1;
    return 0;
}

/* The food a square's terrain gives a city, in quarters: 6 Grasslands, 2 Forest, Hills and shore, 8 rivers (and the
   first run of River Mouths among them) and Sorcery nodes, 10 Nature nodes, else 0; half if two cities
   share the square. */
int far Square_Food_In_Quarters(int x, int y, int plane)
{
    register int food = 0;  /* in halves until doubled below */
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_OCEAN) return 0;
    if (tile >= TERRAIN_OCEAN_2) return 0;        /* open Ocean, Tundra */
    else if (tile == TERRAIN_GRASSLANDS_5) food = 3;
    else if (tile < TERRAIN_GRASSLANDS) food = 1;     /* shore */
    else if (tile > TERRAIN_LAST_RIVER_3) food = 1;    /* shore */
    else if (tile > TERRAIN_LAST_RIVER_MOUTH_2) food = 4;
    else if (tile > TERRAIN_LAST_DESERT_EDGE) food = 1;    /* shore */
    else if (tile > TERRAIN_LAST_HILLS_EDGE) return 0;    /* Desert */
    else if (tile > TERRAIN_LAST_MOUNTAIN_EDGE) food = 1;    /* Hills */
    else if (tile > TERRAIN_LAST_RIVER_2) return 0;    /* Mountain */
    else if (tile > TERRAIN_FOREST_3) food = 4;     /* river, and shore 0xC5-0xE8 */
    else switch (tile) {
    case TERRAIN_GRASSLANDS: case TERRAIN_GRASSLANDS_2: case TERRAIN_GRASSLANDS_3:
    case TERRAIN_GRASSLANDS_4: food = 3; break;
    case TERRAIN_FOREST: case TERRAIN_FOREST_2: case TERRAIN_FOREST_3: food = 1; break;
    case TERRAIN_MOUNTAIN: food = 0; break;
    case TERRAIN_DESERT: case TERRAIN_DESERT_2: case TERRAIN_DESERT_3:
    case TERRAIN_DESERT_4: food = 0; break;
    /* BUG: a Swamp square gives a city no food, though the Surveyor says it gives 1/2. Fixed in
       CP 1.60 (W607FIX). */
    case TERRAIN_SWAMP: case TERRAIN_SWAMP_2: case TERRAIN_SWAMP_3: food = 0; break;
    case TERRAIN_TUNDRA: case TERRAIN_TUNDRA_2: case TERRAIN_TUNDRA_3: food = 0; break;
    case TERRAIN_SORCERY_NODE: food = 4; break;
    case TERRAIN_NATURE_NODE: food = 5; break;
    case TERRAIN_CHAOS_NODE: food = 0; break;
    case TERRAIN_VOLCANO: food = 0; break;
    case TERRAIN_HILLS: food = 1; break;
    }
    food = food + food;
    if (Square_Is_Shared(x, y, plane)) food /= 2;
    return food;
}

/* A square's bonus to a city's production, in percent: 5 Mountain and Chaos nodes, 3 Hills and Desert (but not its
   tile TERRAIN_DESERT), 3 Forest and Nature nodes, or 6 if gaias_blessing is 1, else 0; half if two cities
   share the square. */
int far Square_Production_Bonus(int x, int y, int plane, int gaias_blessing)
{
    register int tile;
    int bonus = 0;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile > TERRAIN_LAST_DESERT_EDGE)
        return 0;
    if (tile > TERRAIN_LAST_MOUNTAIN_EDGE)           /* Hills, Desert */
        bonus = 3;
    else if (tile > TERRAIN_LAST_RIVER_2)      /* Mountain */
        bonus = 5;
    else if (tile == TERRAIN_MOUNTAIN || tile == TERRAIN_CHAOS_NODE)
        bonus = 5;
    else if (tile == TERRAIN_FOREST || tile == TERRAIN_FOREST_2 || tile == TERRAIN_FOREST_3
        || tile == TERRAIN_NATURE_NODE) {  /* Forest, Nature node */
        if (gaias_blessing == 1)
            bonus = 6;
        else
            bonus = 3;
    } else if (tile == TERRAIN_HILLS || tile == TERRAIN_DESERT_2 || tile == TERRAIN_DESERT_3
        || tile == TERRAIN_DESERT_4)  /* Hills, Desert */
        /* BUG: TERRAIN_DESERT is left out beside its variants, so a square of it
           gives a city no production bonus */
        bonus = 3;
    else
        return 0;
    if (Square_Is_Shared(x, y, plane))
        bonus /= 2;
    return bonus;
}

/* A city's gold bonus in percent from its square: 20 on a river, 10 beside ocean or shore, 30 for both. */
int far Square_Gold_Bonus(int x, int y, int plane)
{
    int bonus, on_river, by_water;
    int dy, dx;

    on_river = 0;
    by_water = 0;
    for (dy = -1; dy < 2; dy++) {
        for (dx = -1; dx < 2; dx++) {
            if (dy == 0 && dx == 0) {
                if (Square_Is_River(x, y, plane) == 1)
                    on_river = 1;
            } else if (y + dy >= 0 && y + dy < MAP_HEIGHT) {
                /* BUG: x + dx is not wrapped, so for a city in the map's first or last column the
                   neighbor across the edge is read as the square at the other end of the row above
                   or below (or a word off the map): the city may gain or miss the 10% for the shore */
                if (Square_Is_Sailable(x + dx, y + dy, plane))
                    by_water = 1;
            }
        }
    }
    bonus = 0;
    if (on_river == 1) {
        if (by_water == 1) bonus = 30;
        else bonus = 20;
    } else if (by_water == 1) bonus = 10;
    return bonus;
}

/* A city's gold bonus in percent from the cities joined to it by road: 1 per thousand people of each,
   half that for one of its own race, at most three times its own population. */
int far Road_Gold_Bonus(int city)
{
    int byte_idx, bit, other;
    int bonus = 0;

    for (byte_idx = 0; byte_idx < ROAD_CONNECTION_BYTES; byte_idx++) {
        if (city_list[city].road_connections[byte_idx]) {
            for (bit = 0; bit < 8; bit++) {
                other = byte_idx * 8 + bit;
                if (other < city_count && other != city && Far_Test_Bit(other, city_list[city].road_connections)) {
                    if (city_list[city].race == city_list[other].race)
                        bonus += city_list[other].population / 2;
                    else
                        bonus += city_list[other].population;
                }
            }
        }
    }
    if (city_list[city].population * 3 < bonus)
        bonus = city_list[city].population * 3;
    return bonus;
}

/* Returns 1 if the square is a river, else 0;
   x wraps, and a square off the top or bottom of the map is not. */
int far Square_Is_River(int map_x, int map_y, int plane)
{
    register int tile;
    int y;
    register int x;

    x = map_x;
    y = map_y;
    if (x < 0) x += MAP_WIDTH;
    if (x >= MAP_WIDTH) x -= MAP_WIDTH;
    if (y < 0) return 0;
    if (y >= MAP_HEIGHT) return 0;
    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile > TERRAIN_LAST_RIVER_3) return 0;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2) return 1;
    if (tile > TERRAIN_LAST_RIVER_2) return 0;
    if (tile > TERRAIN_LAST_RIVER_MOUTH) return 1;
    if (tile > TERRAIN_LAST_RIVER) return 0;
    if (tile > TERRAIN_FOREST_3) return 1;
    return 0;
}

/* The gold a square's terrain special gives a city each turn: doubled if the city is Dwarven, half more with
   a Miners Guild, halved if two cities share the square. */
int far Square_Terrain_Special_Gold(int x, int y, int plane, int miners_guild, int dwarven)
{
    int gold, special;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    gold = 0;
    if (special == SPECIAL_SILVER_ORE) gold = 2;
    if (special == SPECIAL_GOLD_ORE) gold = 3;
    if (special == SPECIAL_GEMS) gold = 5;
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The gold a square's Silver Ore gives a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if
   it has none. */
int far Square_Silver_Ore_Gold(int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    int gold;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    gold = 0;
    if (special == SPECIAL_SILVER_ORE) gold = 2;
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The gold a square's Gold Ore gives a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none. */
int far Square_Gold_Ore_Gold(int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    int gold;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    gold = 0;
    if (special == SPECIAL_GOLD_ORE) gold = 3;
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The gold a square's Gems give a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none. */
int far Square_Gems_Gold(int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    int gold;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    gold = 0;
    if (special == SPECIAL_GEMS) gold = 5;
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The magic power a square's terrain special gives a city each turn: doubled if the city is Dwarven, half more
   with a Miners Guild, halved if two cities share the square. */
int far Square_Terrain_Special_Power(int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    register int power;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    power = 0;
    if (special == SPECIAL_MITHRIL_ORE) power = 1;
    if (special == SPECIAL_ADAMANTIUM_ORE) power = 2;
    if (special == SPECIAL_QUORK_CRYSTALS) power = 3;
    if (special == SPECIAL_CRYSX_CRYSTALS) power = 5;
    if (dwarven) power *= 2;
    if (miners_guild) power = power * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Mithril Ore gives a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Mithril_Ore_Power(int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    int power;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    power = 0;
    if (special == SPECIAL_MITHRIL_ORE) power = 1;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Adamantium Ore gives a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Adamantium_Ore_Power(int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    int power;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    power = 0;
    if (special == SPECIAL_ADAMANTIUM_ORE) power = 2;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Quork Crystals give a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Quork_Crystals_Power(int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    int power;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    power = 0;
    if (special == SPECIAL_QUORK_CRYSTALS) power = 3;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Crysx Crystals give a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Crysx_Crystals_Power(int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    int power;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    power = 0;
    if (special == SPECIAL_CRYSX_CRYSTALS) power = 5;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* Returns 1 if the square's terrain special is Mithril Ore (6), else 0. */
int far Square_Has_Mithril_Ore(int x, int y, int plane)
{
    int special;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    if (special == SPECIAL_MITHRIL_ORE)
        return 1;
    return 0;
}

/* Returns 1 if the square's terrain special is Adamantium Ore (7), else 0. */
int far Square_Has_Adamantium_Ore(int x, int y, int plane)
{
    int special;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    if (special == SPECIAL_ADAMANTIUM_ORE)
        return 1;
    return 0;
}

/* The percent by which a square's Iron Ore (5%) or Coal (10%) cuts the cost of a city's normal units: doubled with
   a Miners Guild, doubled if the city is Dwarven, halved if two cities share the square.
   Changed in CP 1.60 (W251FIX): a Miners' Guild raises Iron Ore's cut in unit costs to 7% instead
   of 10%, and Coal's to 15% instead of 20%. */
int far Square_Unit_Cost_Reduction(int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    int percent;

    special = square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK;
    percent = 0;
    if (special == SPECIAL_IRON_ORE) {
        if (miners_guild == 1) percent = 10;
        else percent = 5;
    }
    if (special == SPECIAL_COAL) {
        if (miners_guild == 1) percent = 20;
        else percent = 10;
    }
    if (dwarven == 1) percent = percent * 2;
    if (Square_Is_Shared(x, y, plane)) percent /= 2;
    return percent;
}

/* The weapon quality (unit_list mutations) a normal unit built in a city gets, a WEAPON_ constant: normal
   without an Alchemists Guild, else magic, mithril with Mithril Ore or adamantium with Adamantium Ore. */
int far City_Weapon_Quality(int city_arg)
{
    int special, num_squares, plane, quality;
    int square_x[MAX_AREA_SQUARES], square_y[MAX_AREA_SQUARES];
    register int city, i;

    city = city_arg;
    quality = WEAPON_NORMAL;
    if (city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == REPLACED) {
        quality = WEAPON_MAGIC;
        plane = city_list[city].plane;
        num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
        for (i = 0; i < num_squares; i++) {
            special = square_terrain_specials[plane][square_y[i]][square_x[i]] & SPECIAL_MINERAL_MASK;
            if (special == SPECIAL_ADAMANTIUM_ORE) quality = WEAPON_ADAMANTIUM;
            if (special == SPECIAL_MITHRIL_ORE && quality != WEAPON_ADAMANTIUM) quality = WEAPON_MITHRIL;
        }
    }
    return quality;
}

/* Turns a road on the square takes to build with one point of Construction (the callers divide by
   the group's): 0 where it has one, -1 on ocean or shore, where none can be built; else 2 to 8 by
   its terrain (Grasslands 3, Mountain 8). */
int far Road_Building_Turns(int x, int y, int plane)
{
    int tile;

    if (square_flags[plane][y][x] & SQUARE_ROAD) return 0;
    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) return 6;
    if (tile == TERRAIN_GRASSLANDS_5) return 2;
    if (tile < TERRAIN_GRASSLANDS) return -1;
    if (tile > TERRAIN_LAST_RIVER_3) return -1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2) return 5;
    if (tile > TERRAIN_LAST_DESERT_EDGE) return -1;
    if (tile > TERRAIN_LAST_HILLS_EDGE) return 4;
    if (tile > TERRAIN_LAST_MOUNTAIN_EDGE) return 6;
    if (tile > TERRAIN_LAST_RIVER_2) return 8;
    if (tile > TERRAIN_LAST_RIVER_MOUTH) return 5;
    if (tile > TERRAIN_LAST_RIVER) return -1;
    if (tile > TERRAIN_FOREST_3) return 5;
    switch (tile) {
    case TERRAIN_GRASSLANDS: case TERRAIN_GRASSLANDS_2: case TERRAIN_GRASSLANDS_3:
    case TERRAIN_GRASSLANDS_4: return 3;
    case TERRAIN_FOREST: case TERRAIN_FOREST_2: case TERRAIN_FOREST_3: return 6;
    case TERRAIN_MOUNTAIN: return 8;
    case TERRAIN_DESERT: case TERRAIN_DESERT_2: case TERRAIN_DESERT_3: case TERRAIN_DESERT_4: return 4;
    case TERRAIN_SWAMP: case TERRAIN_SWAMP_2: case TERRAIN_SWAMP_3: return 8;
    case TERRAIN_TUNDRA: case TERRAIN_TUNDRA_2: case TERRAIN_TUNDRA_3: return 6;
    case TERRAIN_SORCERY_NODE: return 4;
    case TERRAIN_NATURE_NODE: return 5;
    case TERRAIN_CHAOS_NODE: return 8;
    case TERRAIN_VOLCANO: return 8;
    case TERRAIN_HILLS: return 6;
    default: return -1;
    }
}

/* A value by the square's terrain: 0 for ocean, shore and Grasslands, 2 Desert and rivers, 4 Forest,
   Swamp and Tundra, 6 Hills, 12 Mountain; no routine calls it. */
int far Unused_Square_Terrain_Value(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) return 4;
    if (tile == TERRAIN_GRASSLANDS_5) return 0;
    if (tile < TERRAIN_GRASSLANDS) return 0;
    if (tile > TERRAIN_LAST_RIVER_3) return 0;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2) return 2;
    if (tile > TERRAIN_LAST_DESERT_EDGE) return 0;
    if (tile > TERRAIN_LAST_HILLS_EDGE) return 2;
    if (tile > TERRAIN_LAST_MOUNTAIN_EDGE) return 6;
    if (tile > TERRAIN_LAST_RIVER_2) return 12;
    if (tile > TERRAIN_FOREST_3) return 2;
    switch (tile) {
    case TERRAIN_GRASSLANDS: case TERRAIN_GRASSLANDS_2: return 0;
    case TERRAIN_GRASSLANDS_3: case TERRAIN_GRASSLANDS_4: return 0;
    case TERRAIN_FOREST: case TERRAIN_FOREST_2: case TERRAIN_FOREST_3: return 4;
    case TERRAIN_MOUNTAIN: return 12;
    case TERRAIN_DESERT: case TERRAIN_DESERT_2: case TERRAIN_DESERT_3: case TERRAIN_DESERT_4: return 2;
    case TERRAIN_SWAMP: case TERRAIN_SWAMP_2: case TERRAIN_SWAMP_3: return 4;
    case TERRAIN_TUNDRA: case TERRAIN_TUNDRA_2: case TERRAIN_TUNDRA_3: return 4;
    case TERRAIN_SORCERY_NODE: return 0;
    case TERRAIN_NATURE_NODE: return 4;
    case TERRAIN_CHAOS_NODE: return 12;
    case TERRAIN_VOLCANO: return 12;
    case TERRAIN_HILLS: return 6;
    default: return 0;
    }
}

/* Returns 1 if the square is ocean or shore other than TERRAIN_LAKE, a lake with land on every side, else 0. */
int far Square_Is_Sea(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) return 0;
    if (tile >= TERRAIN_FIRST_RIVER_MOUTH_3) return 1;
    if (tile >= TERRAIN_FIRST_RIVER_3) return 0;
    if (tile >= TERRAIN_FIRST_RIVER_MOUTH_2) return 1;
    if (tile >= TERRAIN_FIRST_RIVER_2) return 0;
    if (tile >= TERRAIN_FIRST_RIVER_MOUTH) return 1;
    if (tile >= TERRAIN_GRASSLANDS) return 0;
    if (tile == TERRAIN_GRASSLANDS_5) return 0;
    if (tile == TERRAIN_LAKE) return 0;
    return 1;
}

/* Returns 1 if the human player has explored the square and it is Forest or a
   Nature node, else 0. */
int far Square_Is_Forest(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (square_explored[plane][y][x] == 0) return 0;
    if (tile == TERRAIN_FOREST || tile == TERRAIN_FOREST_2 || tile == TERRAIN_FOREST_3
        || tile == TERRAIN_NATURE_NODE) return 1;
    return 0;
}

/* Returns 1 if the square is ocean or shore, water that units cross only by ship or by air, else 0;
   it takes the same tiles as Square_Is_Ocean_Or_Shore. */
int far Square_Is_Sailable(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) return 0;
    if (tile > TERRAIN_LAST_RIVER_3) return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2) return 0;
    if (tile > TERRAIN_LAST_DESERT_EDGE) return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH) return 0;
    if (tile > TERRAIN_LAST_RIVER) return 1;
    if (tile > TERRAIN_LAST_SHORE) return 0;
    if (tile == TERRAIN_GRASSLANDS_5) return 0;
    return 1;
}

/* Returns 1 if the square is open Ocean (tile 0 or 0x259), not shore, else 0. */
int far Square_Is_Ocean(int x, int y, int plane)
{
    unsigned tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_OCEAN || tile == TERRAIN_OCEAN_2)
        return 1;
    return 0;
}

/* Returns 1 for TERRAIN_OCEAN (not TERRAIN_OCEAN_2) and some of the shore tiles (0x02-0x31 but
   0x12, 0x62-0xA1, 0xD9-0xE8, 0x1D9-0x1F7), else 0; the computer players look for such a square
   beside their units to pick them up by ship. */
int far Square_Is_Ship_Pickup_Water(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_GRASSLANDS_5) return 0;
    if (tile == TERRAIN_LAKE) return 0;
    if (tile < 0x32) return 1;
    if (tile < 0x62) return 0;
    if (tile < TERRAIN_GRASSLANDS) return 1;
    if (tile < 0xD9) return 0;
    if (tile < TERRAIN_FIRST_RIVER_2) return 1;
    if (tile < TERRAIN_FIRST_RIVER_MOUTH_3) return 0;
    if (tile < 0x1F8) return 1;
    return 0;
}

/* The terrain a building may require that the square gives, a BUILDING_TERRAIN_ constant; 0 for Desert,
   Swamp and Tundra. */
int far Square_Building_Terrain(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) return 0;
    if (tile == TERRAIN_GRASSLANDS_5) return BUILDING_TERRAIN_GRASSLANDS;
    if (tile < TERRAIN_GRASSLANDS) return BUILDING_TERRAIN_WATER;
    if (tile > TERRAIN_LAST_RIVER_3) return BUILDING_TERRAIN_WATER;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2) return BUILDING_TERRAIN_GRASSLANDS;
    if (tile > TERRAIN_LAST_DESERT_EDGE) return BUILDING_TERRAIN_WATER;
    if (tile > TERRAIN_LAST_HILLS_EDGE) return 0;
    if (tile > TERRAIN_LAST_RIVER_2) return BUILDING_TERRAIN_HILLS;
    if (tile > TERRAIN_FOREST_3) return BUILDING_TERRAIN_GRASSLANDS;
    switch (tile) {
    case TERRAIN_GRASSLANDS: case TERRAIN_GRASSLANDS_2: case TERRAIN_GRASSLANDS_3:
    case TERRAIN_GRASSLANDS_4: return BUILDING_TERRAIN_GRASSLANDS;
    case TERRAIN_FOREST: case TERRAIN_FOREST_2: case TERRAIN_FOREST_3: return BUILDING_TERRAIN_FOREST;
    case TERRAIN_MOUNTAIN: return BUILDING_TERRAIN_HILLS;
    case TERRAIN_DESERT: case TERRAIN_DESERT_2: case TERRAIN_DESERT_3: case TERRAIN_DESERT_4: return 0;
    case TERRAIN_SWAMP: case TERRAIN_SWAMP_2: case TERRAIN_SWAMP_3: return 0;
    case TERRAIN_TUNDRA: case TERRAIN_TUNDRA_2: case TERRAIN_TUNDRA_3: return 0;
    case TERRAIN_SORCERY_NODE: return BUILDING_TERRAIN_GRASSLANDS;
    case TERRAIN_NATURE_NODE: return BUILDING_TERRAIN_FOREST;
    case TERRAIN_CHAOS_NODE: return BUILDING_TERRAIN_HILLS;
    case TERRAIN_VOLCANO: return BUILDING_TERRAIN_HILLS;
    case TERRAIN_HILLS: return BUILDING_TERRAIN_HILLS;
    }
    return 0;
}

/* Returns 1 if the square is Hills, else 0. */
int far Square_Is_Hills(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_HILLS) return 1;
    if (tile > TERRAIN_LAST_MOUNTAIN_EDGE && tile < TERRAIN_FIRST_DESERT_EDGE) return 1;
    return 0;
}

/* Returns 1 if the square is Mountain, a Chaos node or a Volcano, else 0. */
int far Square_Is_Mountain(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_MOUNTAIN || tile == TERRAIN_CHAOS_NODE || tile == TERRAIN_VOLCANO) return 1;
    if (tile > TERRAIN_LAST_RIVER_2 && tile < TERRAIN_FIRST_HILLS_EDGE) return 1;
    return 0;
}

/* Returns 1 if the square is Desert, else 0. */
int far Square_Is_Desert(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile > TERRAIN_LAST_HILLS_EDGE && tile < TERRAIN_FIRST_RIVER_MOUTH_2) return 1;
    if (tile == TERRAIN_DESERT || tile == TERRAIN_DESERT_2 || tile == TERRAIN_DESERT_3
        || tile == TERRAIN_DESERT_4) return 1;
    return 0;
}

/* Returns 1 if the square is Tundra, else 0. */
int far Square_Is_Tundra(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_TUNDRA || tile == TERRAIN_TUNDRA_2 || tile == TERRAIN_TUNDRA_3) return 1;
    /* BUG: "> 0x25A" misses the first tile of the Tundra run 0x25A-0x2F9, so a square of it is no
       Tundra: the Surveyor names no terrain for it, and a battle there is not fought on Tundra */
    if (tile > TERRAIN_FIRST_TUNDRA_EDGE) return 1;
    return 0;
}

/* Returns 1 if the square is Swamp, else 0. */
int far Square_Is_Swamp(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_SWAMP || tile == TERRAIN_SWAMP_2 || tile == TERRAIN_SWAMP_3) return 1;
    return 0;
}

/* Returns 1 if the square is Grasslands or a Sorcery node, else 0. */
int far Square_Is_Grasslands(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_GRASSLANDS || tile == TERRAIN_GRASSLANDS_2 || tile == TERRAIN_GRASSLANDS_3
        || tile == TERRAIN_GRASSLANDS_4 || tile == TERRAIN_SORCERY_NODE) return 1;
    return 0;
}

/* Returns 1 if square (x, y) of a plane shows a volcano: a Volcano or a Chaos Node,
   which the Surveyor also calls "Volcano". */
int far Square_Is_Volcano(int x, int y, int plane)
{
    unsigned tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_CHAOS_NODE || tile == TERRAIN_VOLCANO) return 1;
    return 0;
}

/* Returns 1 if square (x, y) of a plane has Corruption (SQUARE_CORRUPTION), else 0. */
int far Square_Has_Corruption(int x, int y, int plane)
{
    if (square_flags[plane][y][x] & SQUARE_CORRUPTION)
        return 1;
    else
        return 0;
}

/* Returns 1 if square (x, y) of a plane has square_flags bit 0x40 set, else 0. */
int far Unused_Square_Has_Flag_40(int x, int y, int plane)
{
    if (square_flags[plane][y][x] & 0x40)
        return 1;
    else
        return 0;
}

/* Stores in each city's city_spells[CITY_SPELL_NIGHTSHADE] the Nightshade (SPECIAL_NIGHTSHADE) in its uncorrupted
   squares, which help dispel curses on it; skips (leaving its count as it was) an outpost or a city
   with none of the Animists, Sages, Alchemists and Wizards Guilds, Oracle, Shrine, Temple, Parthenon
   and Cathedral. */
void far Count_Nightshade_In_Cities(void)
{
    int unused_x;
    int unused_y;
    int nightshade;
    int unused_two;
    int population;
    int unused_plane;
    int num_squares;
    int city_plane;
    int square_x[MAX_AREA_SQUARES];
    int square_y[MAX_AREA_SQUARES];
    register int city;
    int i;

    for (city = 0; city < city_count; city++) {
        unused_x = city_list[city].x;
        unused_y = city_list[city].y;
        unused_plane = city_list[city].plane;
        population = city_list[city].population;
        unused_two = 2;
        nightshade = 0;
        if (population == 0)
            continue;
        /* the Shrine is tested twice, as written */
        /* BUG: a city that loses all these buildings goes on dispelling curses with its Nightshade
           as before if it has as many as its owner's number + 1 (one, for the human player); with
           any other number it loses its Nightshade at the next turn's end. A city skipped here keeps
           the count it last had, which Nightshade_Dispel_City_Spells clears unless it is owner + 1 */
        if (city_list[city].buildings[BUILDING_SHRINE] == NOT_BUILT
            && city_list[city].buildings[BUILDING_SHRINE] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_TEMPLE] == NOT_BUILT
            && city_list[city].buildings[BUILDING_PARTHENON] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_CATHEDRAL] == NOT_BUILT
            && city_list[city].buildings[BUILDING_SAGES_GUILD] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_ORACLE] == NOT_BUILT
            && city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_WIZARDS_GUILD] == NOT_BUILT
            && city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == NOT_BUILT)
            continue;
        city_plane = city_list[city].plane;
        num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, city_plane,
            square_x, square_y);
        for (i = 0; i < num_squares; i++) {
            if (square_terrain_specials[city_plane][square_y[i]][square_x[i]] & SPECIAL_NIGHTSHADE)
                nightshade++;
        }
        city_list[city].city_spells[CITY_SPELL_NIGHTSHADE] = nightshade;
    }
}

/* Returns 1 if square (x, y) of a plane is land: any tile but ocean and shore (tile 1 is Grasslands). */
int far Square_Is_Land(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) return 1;
    if (tile == TERRAIN_GRASSLANDS_5) return 1;
    if (tile >= TERRAIN_FIRST_RIVER_2 && tile <= TERRAIN_LAST_DESERT_EDGE) return 1;
    if (tile >= TERRAIN_FIRST_RIVER_3 && tile <= TERRAIN_LAST_RIVER_3) return 1;
    if (tile >= TERRAIN_GRASSLANDS && tile <= TERRAIN_LAST_RIVER) return 1;
    return 0;
}

/* Returns 1 if square (x, y) of a plane is ocean or shore, x wrapping round the 60-square map and
   rows off the map giving 0; unlike Square_Is_Ocean_Or_Shore, TERRAIN_LAKE does not count. */
int far Wrapped_Square_Is_Ocean_Or_Shore(int map_x, int map_y, int plane)
{
    register int tile;
    int y;
    register int x;

    x = map_x;
    y = map_y;
    if (x < 0) x += MAP_WIDTH;
    if (x >= MAP_WIDTH) x -= MAP_WIDTH;
    if (y < 0) return 0;
    if (y >= MAP_HEIGHT) return 0;
    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) return 0;
    if (tile > TERRAIN_LAST_RIVER_3) return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2) return 0;
    if (tile > TERRAIN_LAST_DESERT_EDGE) return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH) return 0;
    if (tile > TERRAIN_LAST_RIVER) return 1;
    if (tile > TERRAIN_LAST_SHORE) return 0;
    if (tile == TERRAIN_GRASSLANDS_5) return 0;
    if (tile == TERRAIN_LAKE) return 0;
    return 1;
}

/* A value by the square's terrain, halved if two cities share the square, meant as 10 for ocean and shore, 25 for
   rivers and 0 for other land (but see the LATENT BUG below); no routine calls it. */
int far Unused_Square_Water_Value(int x, int y, int plane)
{
    register int value = 0;
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    /* LATENT BUG: with no "else" between these the last test that holds decides, so every tile over
       0xB8 gets 25 and Grasslands (tile 1) 10; nothing calls this routine */
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE) value = 0;
    if (tile == TERRAIN_GRASSLANDS_5) value = 0;
    if (tile < TERRAIN_GRASSLANDS) value = 10;    /* ocean, shore */
    if (tile > TERRAIN_LAST_RIVER_3) value = 10;   /* shore */
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2) value = 25;
    if (tile > TERRAIN_LAST_DESERT_EDGE) value = 10;   /* shore */
    if (tile > TERRAIN_LAST_HILLS_EDGE) value = 0;    /* Desert */
    if (tile > TERRAIN_LAST_MOUNTAIN_EDGE) value = 0;    /* Hills */
    if (tile > TERRAIN_LAST_RIVER_2) value = 0;    /* Mountain */
    if (tile > TERRAIN_FOREST_3) value = 25;    /* river */
    switch (tile) {
    case TERRAIN_GRASSLANDS: case TERRAIN_GRASSLANDS_2: case TERRAIN_GRASSLANDS_3:
    case TERRAIN_GRASSLANDS_4: value = 0; break;
    case TERRAIN_FOREST: case TERRAIN_FOREST_2: case TERRAIN_FOREST_3: value = 0; break;
    case TERRAIN_MOUNTAIN: value = 0; break;
    case TERRAIN_DESERT: case TERRAIN_DESERT_2: case TERRAIN_DESERT_3:
    case TERRAIN_DESERT_4: value = 0; break;
    case TERRAIN_SWAMP: case TERRAIN_SWAMP_2: case TERRAIN_SWAMP_3: value = 0; break;
    case TERRAIN_TUNDRA: case TERRAIN_TUNDRA_2: case TERRAIN_TUNDRA_3: value = 0; break;
    case TERRAIN_SORCERY_NODE: value = 0; break;
    case TERRAIN_NATURE_NODE: value = 0; break;
    case TERRAIN_CHAOS_NODE: value = 0; break;
    case TERRAIN_VOLCANO: value = 0; break;
    case TERRAIN_HILLS: value = 0; break;
    }
    if (Square_Is_Shared(x, y, plane)) value /= 2;
    return value;
}
