#include "GLOBALS.H"
/* Lifts Corruption from a square: clears its SQUARE_CORRUPTION flag. */
void far Remove_Corruption(int x, int y, int plane)
{
    square_flags[plane][y][x] = square_flags[plane][y][x] & ~SQUARE_CORRUPTION;  /* not "&=": that compiles differently */
}

/* Returns 1 if the square is a Sorcery (0xA8), Nature (0xA9) or Chaos (0xAA) node, else 0. */
int far Square_Is_Node(int x, int y, int plane)
{
    int unused = 0;
    register unsigned tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA8 || tile == 0xAA || tile == 0xA9)
        return 1;
    return 0;
}

/* The food a square's terrain gives a city, in quarters: 6 Grasslands, 2 Forest, Hills and shore, 8 rivers (and the
   shore tiles 0xC5-0xE8 among them) and Sorcery nodes, 10 Nature nodes, else 0; half if two cities share the square.
   Changed in CP 1.60 (W607FIX): a Swamp square gives ½ food instead of none. */
int far Square_Food_In_Quarters(int x, int y, int plane)
{
    register int food = 0;  /* in halves until doubled below */
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0) return 0;
    if (tile >= 0x259) return 0;        /* open Ocean, Tundra */
    else if (tile == 1) food = 3;       /* Grasslands */
    else if (tile < 0xA2) food = 1;     /* shore */
    else if (tile > 0x1D8) food = 1;    /* shore */
    else if (tile > 0x1D3) food = 4;    /* river */
    else if (tile > 0x1C3) food = 1;    /* shore */
    else if (tile > 0x123) return 0;    /* Desert */
    else if (tile > 0x112) food = 1;    /* Hills */
    else if (tile > 0x102) return 0;    /* Mountain */
    else if (tile > 0xB8) food = 4;     /* river, and shore 0xC5-0xE8 */
    else switch (tile) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4: food = 3; break;  /* Grasslands */
    case 0xA3: case 0xB7: case 0xB8: food = 1; break;             /* Forest */
    case 0xA4: food = 0; break;                                   /* Mountain */
    case 0xA5: case 0xAE: case 0xAF: case 0xB0: food = 0; break;  /* Desert */
    case 0xA6: case 0xB1: case 0xB2: food = 0; break;             /* Swamp */
    case 0xA7: case 0xB5: case 0xB6: food = 0; break;             /* Tundra */
    case 0xA8: food = 4; break;                                   /* Sorcery node */
    case 0xA9: food = 5; break;                                   /* Nature node */
    case 0xAA: food = 0; break;                                   /* Chaos node */
    case 0xB3: food = 0; break;                                   /* Volcano */
    case 0xAB: food = 1; break;                                   /* Hills */
    }
    food = food + food;  /* not "+=" or "*= 2": they compile differently */
    if (Square_Is_Shared(x, y, plane)) food /= 2;
    return food;
}

/* A square's bonus to a city's production, in percent: 5 Mountain and Chaos nodes, 3 Hills and Desert (but not its
   tile 0xA5), 3 Forest and Nature nodes, or 6 if gaias_blessing is 1, else 0; half if two cities share the square. */
int far Square_Production_Bonus(int x, int y, int plane, int gaias_blessing)
{
    register int tile;
    register int bonus = 0;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile > 0x1C3)
        return 0;
    if (tile > 0x112)           /* Hills, Desert */
        bonus = 3;
    else if (tile > 0x102)      /* Mountain */
        bonus = 5;
    else if (tile == 0xA4 || tile == 0xAA)  /* Mountain, Chaos node */
        bonus = 5;
    else if (tile == 0xA3 || tile == 0xB7 || tile == 0xB8 || tile == 0xA9) {  /* Forest, Nature node */
        if (gaias_blessing == 1)
            bonus = 6;
        else
            bonus = 3;
    } else if (tile == 0xAB || tile == 0xAE || tile == 0xAF || tile == 0xB0)  /* Hills, Desert */
        /* BUG: the Desert tile 0xA5 is left out beside its variants 0xAE-0xB0, so a square of it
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
    register int dy, dx;
    on_river = 0;
    by_water = 0;
    for (dy = -1; dy < 2; dy++) {
        for (dx = -1; dx < 2; dx++) {
            if (dy == 0 && dx == 0) {
                if (Square_Is_River(x, y, plane) == 1)
                    on_river = 1;
            } else if (y + dy >= 0 && y + dy < 40) {
                /* BUG: x + dx is not wrapped, so for a city in the map's first or last column the
                   neighbour across the edge is read as the square at the other end of the row above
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
int far Road_Gold_Bonus(register int city)
{
    int byte_idx, bit, other;
    register int bonus = 0;
    for (byte_idx = 0; byte_idx < 13; byte_idx++) {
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

/* Returns 1 if the square is a river (tiles 0xB9-0xC4, 0xE9-0x102 and 0x1D4-0x1D8), else 0;
   x wraps, and a square off the top or bottom of the map is not. */
int far Square_Is_River(int map_x, int map_y, int plane)
{
    register int tile;
    register int y;
    register int x;
    x = map_x;
    y = map_y;
    if (x < 0) x += 60;
    if (x >= 60) x -= 60;
    if (y < 0) return 0;
    if (y >= 40) return 0;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile > 0x1D8) return 0;
    if (tile > 0x1D3) return 1;
    if (tile > 0x102) return 0;
    if (tile > 0xE8) return 1;
    if (tile > 0xC4) return 0;
    if (tile > 0xB8) return 1;
    return 0;
}

/* The gold a square's terrain special gives a city each turn: doubled if the city is Dwarven, half more with
   a Miners Guild, halved if two cities share the square. */
int far Square_Terrain_Special_Gold(int x, int y, int plane, int miners_guild, int dwarven)
{
    int gold, special;
    special = square_terrain_specials[plane][y][x] & 0xF;
    gold = 0;
    if (special == 3) gold = 2;  /* Silver Ore */
    if (special == 4) gold = 3;  /* Gold Ore */
    if (special == 5) gold = 5;  /* Gems */
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The gold a square's Silver Ore gives a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none. */
int far Square_Silver_Ore_Gold(register int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    register int gold;
    special = square_terrain_specials[plane][y][x] & 0xF;
    gold = 0;
    if (special == 3) gold = 2;
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The gold a square's Gold Ore gives a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none. */
int far Square_Gold_Ore_Gold(register int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    register int gold;
    special = square_terrain_specials[plane][y][x] & 0xF;
    gold = 0;
    if (special == 4) gold = 3;
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The gold a square's Gems give a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none. */
int far Square_Gems_Gold(register int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    register int gold;
    special = square_terrain_specials[plane][y][x] & 0xF;
    gold = 0;
    if (special == 5) gold = 5;
    if (dwarven) gold *= 2;
    if (miners_guild) gold = gold * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) gold /= 2;
    return gold;
}

/* The magic power a square's terrain special gives a city each turn: doubled if the city is Dwarven, half more
   with a Miners Guild, halved if two cities share the square. */
int far Square_Terrain_Special_Power(int x, int y, int plane, int miners_guild, int dwarven)
{
    register int special;
    register int power;
    special = square_terrain_specials[plane][y][x] & 0xF;
    power = 0;
    if (special == 6) power = 1;  /* Mithril Ore */
    if (special == 7) power = 2;  /* Adamantium Ore */
    if (special == 8) power = 3;  /* Quork Crystals */
    if (special == 9) power = 5;  /* Crysx Crystals */
    if (dwarven) power *= 2;
    if (miners_guild) power = power * 3 / 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Mithril Ore gives a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Mithril_Ore_Power(register int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    register int power;
    special = square_terrain_specials[plane][y][x] & 0xF;
    power = 0;
    if (special == 6) power = 1;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Adamantium Ore gives a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Adamantium_Ore_Power(register int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    register int power;
    special = square_terrain_specials[plane][y][x] & 0xF;
    power = 0;
    if (special == 7) power = 2;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Quork Crystals give a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Quork_Crystals_Power(register int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    register int power;
    special = square_terrain_specials[plane][y][x] & 0xF;
    power = 0;
    if (special == 8) power = 3;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* The magic power a square's Crysx Crystals give a city each turn, 0 if it has none; reckoned as in
   Square_Terrain_Special_Power, but miners_guild is ignored, as written. */
int far Square_Crysx_Crystals_Power(register int x, int y, int plane, int unused_miners_guild, int dwarven)
{
    int special;
    register int power;
    special = square_terrain_specials[plane][y][x] & 0xF;
    power = 0;
    if (special == 9) power = 5;
    if (dwarven) power *= 2;
    if (Square_Is_Shared(x, y, plane)) power /= 2;
    return power;
}

/* Returns 1 if the square's terrain special is Mithril Ore (6), else 0. */
int far Square_Has_Mithril_Ore(int x, int y, int plane)
{
    int special;
    special = square_terrain_specials[plane][y][x] & 0xF;
    if (special == 6)
        return 1;
    return 0;
}

/* Returns 1 if the square's terrain special is Adamantium Ore (7), else 0. */
int far Square_Has_Adamantium_Ore(int x, int y, int plane)
{
    int special;
    special = square_terrain_specials[plane][y][x] & 0xF;
    if (special == 7)
        return 1;
    return 0;
}

/* The percent by which a square's Iron Ore (5%) or Coal (10%) cuts the cost of a city's normal units: doubled with
   a Miners Guild, doubled if the city is Dwarven, halved if two cities share the square.
   Changed in CP 1.60 (W251FIX): a Miners' Guild raises Iron Ore's cut in unit costs to 7% instead
   of 10%, and Coal's to 15% instead of 20%. */
int far Square_Unit_Cost_Reduction(register int x, int y, int plane, int miners_guild, int dwarven)
{
    int special;
    register int percent;
    special = square_terrain_specials[plane][y][x] & 0xF;
    percent = 0;
    if (special == 1) {  /* Iron Ore */
        if (miners_guild == 1) percent = 10;
        else percent = 5;
    }
    if (special == 2) {  /* Coal */
        if (miners_guild == 1) percent = 20;
        else percent = 10;
    }
    if (dwarven == 1) percent = percent * 2;  /* not "*= 2": that compiles differently */
    if (Square_Is_Shared(x, y, plane)) percent /= 2;
    return percent;
}

/* The weapon quality (unit_list mutations) a normal unit built in a city gets: 0 without an Alchemists
   Guild, else 1 Magic Weapon, 2 Mithril with Mithril Ore, 3 Adamantium with Adamantium Ore. */
int far City_Weapon_Quality(int city_arg)
{
    int special, num_squares, plane, quality;
    int square_x[25], square_y[25];
    register int city, i;
    city = city_arg;
    quality = 0;
    if (city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == BUILT || city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == REPLACED) {
        quality = 1;
        plane = city_list[city].plane;
        num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
        for (i = 0; i < num_squares; i++) {
            special = square_terrain_specials[plane][square_y[i]][square_x[i]] & 15;
            if (special == 7) quality = 3;
            if (special == 6 && quality != 3) quality = 2;
        }
    }
    return quality;
}

/* Turns a road on the square takes to build with one point of Construction (the callers divide by
   the group's): 0 where it has one, -1 on ocean or shore, where none can be built; else 2 to 8 by
   its terrain (Grasslands 3, Mountain 8). */
int far Road_Building_Turns(register int x, register int y, int plane)
{
    int tile;
    if (square_flags[plane][y][x] & SQUARE_ROAD) return 0;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x25A) return 6;
    if (tile == 1) return 2;
    if (tile < 0xA2) return -1;
    if (tile > 0x1D8) return -1;
    if (tile > 0x1D3) return 5;
    if (tile > 0x1C3) return -1;
    if (tile > 0x123) return 4;
    if (tile > 0x112) return 6;
    if (tile > 0x102) return 8;
    if (tile > 0xE8) return 5;
    if (tile > 0xC4) return -1;
    if (tile > 0xB8) return 5;
    switch (tile) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4: return 3;
    case 0xA3: case 0xB7: case 0xB8: return 6;
    case 0xA4: return 8;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0: return 4;
    case 0xA6: case 0xB1: case 0xB2: return 8;
    case 0xA7: case 0xB5: case 0xB6: return 6;
    case 0xA8: return 4;
    case 0xA9: return 5;
    case 0xAA: return 8;
    case 0xB3: return 8;
    case 0xAB: return 6;
    default: return -1;
    }
}

/* A value by the square's terrain: 0 for ocean, shore and Grasslands, 2 Desert and rivers, 4 Forest,
   Swamp and Tundra, 6 Hills, 12 Mountain; no routine calls it. */
int far Unused_Square_Terrain_Value(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x25A) return 4;
    if (tile == 1) return 0;
    if (tile < 0xA2) return 0;
    if (tile > 0x1D8) return 0;
    if (tile > 0x1D3) return 2;
    if (tile > 0x1C3) return 0;
    if (tile > 0x123) return 2;
    if (tile > 0x112) return 6;
    if (tile > 0x102) return 12;
    if (tile > 0xB8) return 2;
    switch (tile) {
    case 0xA2: case 0xAC: return 0;
    case 0xAD: case 0xB4: return 0;
    case 0xA3: case 0xB7: case 0xB8: return 4;
    case 0xA4: return 12;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0: return 2;
    case 0xA6: case 0xB1: case 0xB2: return 4;
    case 0xA7: case 0xB5: case 0xB6: return 4;
    case 0xA8: return 0;
    case 0xA9: return 4;
    case 0xAA: return 12;
    case 0xB3: return 12;
    case 0xAB: return 6;
    default: return 0;
    }
}

/* Returns 1 if the square is ocean or shore other than tile 0x12, a lake with land on every side, else 0. */
int far Square_Is_Sea(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x25A) return 0;
    if (tile >= 0x1D9) return 1;
    if (tile >= 0x1D4) return 0;
    if (tile >= 0x1C4) return 1;
    if (tile >= 0xE9) return 0;
    if (tile >= 0xC5) return 1;
    if (tile >= 0xA2) return 0;
    if (tile == 1) return 0;
    if (tile == 0x12) return 0;
    return 1;
}

/* Returns 1 if the human player has explored the square and it is Forest (0xA3, 0xB7, 0xB8) or a
   Nature node (0xA9), else 0. */
int far Square_Is_Forest(register int x, register int y, int plane)
{
    int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (square_explored[plane][y][x] == 0) return 0;
    if (tile == 0xA3 || tile == 0xB7 || tile == 0xB8 || tile == 0xA9) return 1;
    return 0;
}

/* Returns 1 if the square is ocean or shore, water that units cross only by ship or by air, else 0;
   it takes the same tiles as Square_Is_Ocean_Or_Shore. */
int far Square_Is_Sailable(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x25A) return 0;
    if (tile > 0x1D8) return 1;
    if (tile > 0x1D3) return 0;
    if (tile > 0x1C3) return 1;
    if (tile > 0xE8) return 0;
    if (tile > 0xC4) return 1;
    if (tile > 0xA1) return 0;
    if (tile == 1) return 0;
    return 1;
}

/* Returns 1 if the square is open Ocean (tile 0 or 0x259), not shore, else 0. */
int far Square_Is_Ocean(int x, int y, int plane)
{
    register unsigned tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0 || tile == 0x259)
        return 1;
    return 0;
}

/* Returns 1 for the Ocean tile 0 (not its variant 0x259) and some of the shore tiles (0x02-0x31 but
   0x12, 0x62-0xA1, 0xD9-0xE8, 0x1D9-0x1F7), else 0; the computer players look for such a square
   beside their units to pick them up by ship. */
int far Square_Is_Ship_Pickup_Water(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 1) return 0;
    if (tile == 0x12) return 0;
    if (tile < 0x32) return 1;
    if (tile < 0x62) return 0;
    if (tile < 0xA2) return 1;
    if (tile < 0xD9) return 0;
    if (tile < 0xE9) return 1;
    if (tile < 0x1D9) return 0;
    if (tile < 0x1F8) return 1;
    return 0;
}

/* The terrain a building may require (building_1_or_terrain over 100) that the square gives: 101 Forest,
   104 Grasslands or river, 110 ocean or shore, 200 Hills or Mountain; 0 for Desert, Swamp and Tundra. */
int far Square_Building_Terrain(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x25A) return 0;
    if (tile == 1) return 104;
    if (tile < 0xA2) return 110;
    if (tile > 0x1D8) return 110;
    if (tile > 0x1D3) return 104;
    if (tile > 0x1C3) return 110;
    if (tile > 0x123) return 0;
    if (tile > 0x102) return 200;
    if (tile > 0xB8) return 104;
    switch (tile) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4: return 104;
    case 0xA3: case 0xB7: case 0xB8: return 101;
    case 0xA4: return 200;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0: return 0;
    case 0xA6: case 0xB1: case 0xB2: return 0;
    case 0xA7: case 0xB5: case 0xB6: return 0;
    case 0xA8: return 104;
    case 0xA9: return 101;
    case 0xAA: return 200;
    case 0xB3: return 200;
    case 0xAB: return 200;
    }
    return 0;
}

/* Returns 1 if the square is Hills (0xAB, 0x113-0x123), else 0. */
int far Square_Is_Hills(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xAB) return 1;
    if (tile > 0x112 && tile < 0x124) return 1;
    return 0;
}

/* Returns 1 if the square is Mountain (0xA4, 0x103-0x112), a Chaos node (0xAA) or a Volcano (0xB3), else 0. */
int far Square_Is_Mountain(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA4 || tile == 0xAA || tile == 0xB3) return 1;
    if (tile > 0x102 && tile < 0x113) return 1;
    return 0;
}

/* Returns 1 if the square is Desert (0xA5, 0xAE-0xB0, 0x124-0x1C3), else 0. */
int far Square_Is_Desert(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile > 0x123 && tile < 0x1C4) return 1;
    if (tile == 0xA5 || tile == 0xAE || tile == 0xAF || tile == 0xB0) return 1;
    return 0;
}

/* Returns 1 if the square is Tundra (0xA7, 0xB5, 0xB6, 0x25B-0x2F9), else 0. */
int far Square_Is_Tundra(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA7 || tile == 0xB5 || tile == 0xB6) return 1;
    /* BUG: "> 0x25A" misses the first tile of the Tundra run 0x25A-0x2F9, so a square of it is no
       Tundra: the Surveyor names no terrain for it, and a battle there is not fought on Tundra */
    if (tile > 0x25A) return 1;
    return 0;
}

/* Returns 1 if the square is Swamp (0xA6, 0xB1, 0xB2), else 0. */
int far Square_Is_Swamp(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA6 || tile == 0xB1 || tile == 0xB2) return 1;
    return 0;
}

/* Returns 1 if the square is Grasslands (0xA2, 0xAC, 0xAD, 0xB4) or a Sorcery node (0xA8), else 0. */
int far Square_Is_Grasslands(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA2 || tile == 0xAC || tile == 0xAD || tile == 0xB4 || tile == 0xA8) return 1;
    return 0;
}

/* Returns 1 if square (x, y) of a plane shows a volcano: a Volcano (tile 0xB3) or a Chaos Node (0xAA),
   which the Surveyor also calls "Volcano". */
int far Square_Is_Volcano(int x, int y, int plane)
{
    register unsigned tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xAA || tile == 0xB3) return 1;
    return 0;
}

/* Returns 1 if square (x, y) of a plane has Corruption (SQUARE_CORRUPTION), else 0. */
int far Square_Has_Corruption(int x, int y, int plane)
{
    if (square_flags[plane][y][x] & SQUARE_CORRUPTION)  /* not "return ... != 0": that compiles differently */
        return 1;
    else
        return 0;
}

/* Returns 1 if square (x, y) of a plane has square_flags bit 0x40 set, else 0. */
int far Unused_Square_Has_Flag_40(int x, int y, int plane)
{
    if (square_flags[plane][y][x] & 0x40)  /* not "return ... != 0": that compiles differently */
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
    int unused_x;           /* x, y, plane and two: set but unused, as written */
    int unused_y;
    int nightshade;
    int unused_two;
    int population;
    int unused_plane;
    int num_squares;
    int city_plane;
    int square_x[25];
    int square_y[25];
    register int city;
    register int i;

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
        /* BUG: a city skipped here keeps the count it last had, so one that loses all these
           buildings goes on dispelling curses with its Nightshade as before */
        if (city_list[city].buildings[BUILDING_SHRINE] == NOT_BUILT && city_list[city].buildings[BUILDING_SHRINE] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_TEMPLE] == NOT_BUILT && city_list[city].buildings[BUILDING_PARTHENON] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_CATHEDRAL] == NOT_BUILT && city_list[city].buildings[BUILDING_SAGES_GUILD] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_ORACLE] == NOT_BUILT && city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == NOT_BUILT &&
            city_list[city].buildings[BUILDING_WIZARDS_GUILD] == NOT_BUILT && city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == NOT_BUILT)
            continue;
        city_plane = city_list[city].plane;
        num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, city_plane, square_x, square_y);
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
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x25A) return 1;
    if (tile == 1) return 1;
    if (tile >= 0xE9 && tile <= 0x1C3) return 1;
    if (tile >= 0x1D4 && tile <= 0x1D8) return 1;
    if (tile >= 0xA2 && tile <= 0xC4) return 1;
    return 0;
}

/* Returns 1 if square (x, y) of a plane is ocean or shore, x wrapping round the 60-square map and
   rows off the map giving 0; unlike Square_Is_Ocean_Or_Shore, tile 0x12 does not count. */
int far Wrapped_Square_Is_Ocean_Or_Shore(int map_x, int map_y, int plane)
{
    register int tile;
    register int y;
    register int x;
    x = map_x;
    y = map_y;
    if (x < 0) x += 60;
    if (x >= 60) x -= 60;
    if (y < 0) return 0;
    if (y >= 40) return 0;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x25A) return 0;
    if (tile > 0x1D8) return 1;
    if (tile > 0x1D3) return 0;
    if (tile > 0x1C3) return 1;
    if (tile > 0xE8) return 0;
    if (tile > 0xC4) return 1;
    if (tile > 0xA1) return 0;
    if (tile == 1) return 0;
    if (tile == 0x12) return 0;
    return 1;
}

/* A value by the square's terrain, halved if two cities share the square, meant as 10 for ocean and shore, 25 for
   rivers and 0 for other land (but see the LATENT BUG below); no routine calls it. */
int far Unused_Square_Water_Value(int x, int y, int plane)
{
    register int value = 0;
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    /* LATENT BUG: with no "else" between these the last test that holds decides, so every tile over
       0xB8 gets 25 and Grasslands (tile 1) 10; nothing calls this routine */
    if (tile >= 0x25A) value = 0;   /* Tundra */
    if (tile == 1) value = 0;       /* Grasslands */
    if (tile < 0xA2) value = 10;    /* ocean, shore */
    if (tile > 0x1D8) value = 10;   /* shore */
    if (tile > 0x1D3) value = 25;   /* river */
    if (tile > 0x1C3) value = 10;   /* shore */
    if (tile > 0x123) value = 0;    /* Desert */
    if (tile > 0x112) value = 0;    /* Hills */
    if (tile > 0x102) value = 0;    /* Mountain */
    if (tile > 0xB8) value = 25;    /* river */
    switch (tile) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4: value = 0; break;  /* Grasslands */
    case 0xA3: case 0xB7: case 0xB8: value = 0; break;             /* Forest */
    case 0xA4: value = 0; break;                                   /* Mountain */
    case 0xA5: case 0xAE: case 0xAF: case 0xB0: value = 0; break;  /* Desert */
    case 0xA6: case 0xB1: case 0xB2: value = 0; break;             /* Swamp */
    case 0xA7: case 0xB5: case 0xB6: value = 0; break;             /* Tundra */
    case 0xA8: value = 0; break;                                   /* Sorcery node */
    case 0xA9: value = 0; break;                                   /* Nature node */
    case 0xAA: value = 0; break;                                   /* Chaos node */
    case 0xB3: value = 0; break;                                   /* Volcano */
    case 0xAB: value = 0; break;                                   /* Hills */
    }
    if (Square_Is_Shared(x, y, plane)) value /= 2;
    return value;
}

