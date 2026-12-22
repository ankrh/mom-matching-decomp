/* * FUN_EC8B1: returns a tile-dependent cost, halved when Square_Is_Shared succeeds.
   * FUN_EC9EA: returns a tile-dependent cost, halved when Square_Is_Shared succeeds.
   * Road_Gold_Bonus: returns a city's gold bonus in percent from the cities joined to it by road.
   * FUN_ECD1F: returns a modified cost based on the tile's square_terrain_specials low nibble.
   * FUN_ECDAC: returns a modified cost for tiles with square_terrain_specials low nibble 3.
   * FUN_ECE30: returns a modified cost for tiles with square_terrain_specials low nibble 4.
   * FUN_ECEB4: returns a modified cost for tiles with square_terrain_specials low nibble 5.
   * FUN_ECF38: returns a modified cost for tiles with square_terrain_specials low nibble 6 through 9.
   * FUN_ECFCD: returns a modified cost for tiles with square_terrain_specials low nibble 6.
   * FUN_ED03D: returns a modified cost for tiles with square_terrain_specials low nibble 7.
   * FUN_ED0AD: returns a modified cost for tiles with square_terrain_specials low nibble 8.
   * FUN_ED11D: returns a modified cost for tiles with square_terrain_specials low nibble 9.
   * FUN_ED20B: returns a modified cost for tiles with square_terrain_specials low nibble 1 or 2.
   * City_Weapon_Quality: returns the weapon quality a normal unit built in a city gets from its Alchemists Guild and ores.
   * Square_Is_Volcano: returns whether the square shows a volcano: a Volcano or a Chaos Node (tiles 0xB3, 0xAA).
   * Square_Has_Corruption: returns whether the square has Corruption (square_flags bit 0x20).
   * FUN_EDB27: returns whether bit 0x40 is set for the square in square_flags.
   * Count_Nightshade_In_Cities: counts the Nightshade around each city into its city_spells[0x19].
   * Square_Is_Land: returns whether the square is land, not ocean or shore.
   * Wrapped_Square_Is_Ocean_Or_Shore: returns whether the square, x wrapping and off-map rows giving 0, is ocean or shore (not tile 0x12).
   * FUN_EDE68: returns a tile-dependent cost, halved when Square_Is_Shared succeeds.
   * Remove_Corruption: lifts Corruption from a square (square_flags bit 0x20).
   * Square_Is_Node: returns whether the square is a Sorcery, Nature or Chaos node.
   * Square_Gold_Bonus: returns a city square's gold bonus in percent: 20 on a river, 10 beside ocean or shore, 30 for both.
   * Square_Is_River: returns whether the square (x wrapping) is a river.
   * Square_Has_Mithril_Ore: returns whether the square's terrain special is Mithril Ore.
   * Square_Has_Adamantium_Ore: returns whether the square's terrain special is Adamantium Ore.
   * Road_Building_Turns: returns the turns a road takes to build on the square: 0 with a road, -1 on ocean or shore.
   * FUN_ED4C4: returns a value by the square's terrain (0 to 12); unused.
   * Square_Is_Sea: returns whether the square is ocean or shore but not a one-square lake.
   * Square_Is_Forest: returns whether the square is explored and Forest or a Nature node.
   * Square_Is_Sailable: returns whether the square is ocean or shore.
   * Square_Is_Ocean: returns whether the square is open Ocean.
   * FUN_ED75E: returns whether the square is ocean or one of some shore tiles, where computer players pick units up.
   * Square_Building_Terrain: returns the building terrain requirement the square meets (101, 104, 110, 200 or 0).
   * Square_Is_Hills: returns whether the square is Hills.
   * Square_Is_Mountain: returns whether the square is Mountain, a Chaos node or a Volcano.
   * Square_Is_Desert: returns whether the square is Desert.
   * Square_Is_Tundra: returns whether the square is Tundra (but tile 0x25A).
   * Square_Is_Swamp: returns whether the square is Swamp.
   * Square_Is_Grasslands: returns whether the square is Grasslands or a Sorcery node. */
#include "MOM.H"
/* Lifts Corruption from a square: clears its square_flags bit 0x20. */
void far Remove_Corruption(int x, int y, int plane)
{
    square_flags[plane][y][x] = square_flags[plane][y][x] & ~0x20;  /* not "&=": that compiles differently */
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

int far FUN_EC8B1(int p1, int p2, int p3)
{
    register int cost = 0;
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (tile == 0) return 0;
    if (tile >= 0x259) return 0;
    else if (tile == 1) cost = 3;
    else if (tile < 0xA2) cost = 1;
    else if (tile > 0x1D8) cost = 1;
    else if (tile > 0x1D3) cost = 4;
    else if (tile > 0x1C3) cost = 1;
    else if (tile > 0x123) return 0;
    else if (tile > 0x112) cost = 1;
    else if (tile > 0x102) return 0;
    else if (tile > 0xB8) cost = 4;
    else switch (tile) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4: cost = 3; break;
    case 0xA3: case 0xB7: case 0xB8: cost = 1; break;
    case 0xA4: cost = 0; break;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0: cost = 0; break;
    case 0xA6: case 0xB1: case 0xB2: cost = 0; break;
    case 0xA7: case 0xB5: case 0xB6: cost = 0; break;
    case 0xA8: cost = 4; break;
    case 0xA9: cost = 5; break;
    case 0xAA: cost = 0; break;
    case 0xB3: cost = 0; break;
    case 0xAB: cost = 1; break;
    }
    cost = cost + cost;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_EC9EA(int p1, int p2, int p3, int p4)
{
    register int tile;
    register int cost = 0;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (tile > 0x1C3)
        return 0;
    if (tile > 0x112)
        cost = 3;
    else if (tile > 0x102)
        cost = 5;
    else if (tile == 0xA4 || tile == 0xAA)
        cost = 5;
    else if (tile == 0xA3 || tile == 0xB7 || tile == 0xB8 || tile == 0xA9) {
        if (p4 == 1)
            cost = 6;
        else
            cost = 3;
    } else if (tile == 0xAB || tile == 0xAE || tile == 0xAF || tile == 0xB0)
        cost = 3;
    else
        return 0;
    if (Square_Is_Shared(p1, p2, p3))
        cost /= 2;
    return cost;
}

/* A city's gold bonus in percent from its square: 20 on a river, 10 beside ocean or shore, 30 for both.
   The neighbours' x is not wrapped. */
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

int far FUN_ECD1F(int p1, int p2, int p3, int p4, int p5)
{
    int cost, value;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 3) cost = 2;
    if (value == 4) cost = 3;
    if (value == 5) cost = 5;
    if (p5) cost *= 2;
    if (p4) cost = cost * 3 / 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ECDAC(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 3) cost = 2;
    if (p5) cost *= 2;
    if (p4) cost = cost * 3 / 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ECE30(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 4) cost = 3;
    if (p5) cost *= 2;
    if (p4) cost = cost * 3 / 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ECEB4(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 5) cost = 5;
    if (p5) cost *= 2;
    if (p4) cost = cost * 3 / 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ECF38(int p1, int p2, int p3, int p4, int p5)
{
    register int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 6) cost = 1;
    if (value == 7) cost = 2;
    if (value == 8) cost = 3;
    if (value == 9) cost = 5;
    if (p5) cost *= 2;
    if (p4) cost = cost * 3 / 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ECFCD(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 6) cost = 1;
    if (p5) cost *= 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ED03D(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 7) cost = 2;
    if (p5) cost *= 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ED0AD(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 8) cost = 3;
    if (p5) cost *= 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ED11D(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 9) cost = 5;
    if (p5) cost *= 2;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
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

int far FUN_ED20B(register int p1, int p2, int p3, int p4, int p5)
{
    int value;
    register int cost;
    value = square_terrain_specials[p3][p2][p1] & 15;
    cost = 0;
    if (value == 1) {
        if (p4 == 1) cost = 10;
        else cost = 5;
    }
    if (value == 2) {
        if (p4 == 1) cost = 20;
        else cost = 10;
    }
    if (p5 == 1) cost = cost << 1;
    if (Square_Is_Shared(p1, p2, p3)) cost /= 2;
    return cost;
}

/* The weapon quality (unit_list mutations) a normal unit built in a city gets: 0 without an Alchemists
   Guild (building 0x13), else 1 Magic Weapon, 2 Mithril with Mithril Ore, 3 Adamantium with Adamantium Ore. */
int far City_Weapon_Quality(int city_arg)
{
    int special, num_squares, plane, quality;
    int square_x[25], square_y[25];
    register int city, i;
    city = city_arg;
    quality = 0;
    if (city_list[city].buildings[0x13] == 1 || city_list[city].buildings[0x13] == 0) {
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

/* Turns Engineers take to build a road on the square: 0 where it has one (square_flags bit 8),
   -1 on ocean or shore, where none can be built; else 2 to 8 by its terrain (Grasslands 3, Mountain 8). */
int far Road_Building_Turns(register int x, register int y, int plane)
{
    int tile;
    if (square_flags[plane][y][x] & 8) return 0;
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
int far FUN_ED4C4(int x, int y, int plane)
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

/* Returns 1 if the square is explored and Forest (0xA3, 0xB7, 0xB8) or a Nature node (0xA9), else 0. */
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

/* Returns 1 for ocean and some of the shore tiles (0x02-0x31 but 0x12, 0x62-0xA1, 0xD9-0xE8, 0x1D9-0x1F7),
   else 0; the computer players look for such a square to pick units up by ship. */
int far FUN_ED75E(int x, int y, int plane)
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

/* Returns 1 if the square is Tundra (0xA7, 0xB5, 0xB6, 0x25B-0x2F9), else 0; the first Tundra tile of the
   0x25A-0x2F9 run, 0x25A, is missed, as written. */
int far Square_Is_Tundra(int x, int y, int plane)
{
    register int tile;
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA7 || tile == 0xB5 || tile == 0xB6) return 1;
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

/* Returns 1 if square (x, y) of a plane has Corruption (square_flags bit 0x20), else 0. */
int far Square_Has_Corruption(int x, int y, int plane)
{
    if (square_flags[plane][y][x] & 0x20)  /* not "return ... != 0": that compiles differently */
        return 1;
    else
        return 0;
}

/* Returns 1 if square (x, y) of a plane has square_flags bit 0x40 set, else 0. */
int far FUN_EDB27(int x, int y, int plane)
{
    if (square_flags[plane][y][x] & 0x40)  /* not "return ... != 0": that compiles differently */
        return 1;
    else
        return 0;
}

/* Stores in each city's city_spells[0x19] the Nightshade (square_terrain_specials bit 0x80) in its
   uncorrupted squares, which help dispel curses on it; skips (leaving its count as it was) an outpost
   or a city with none of the Animists, Sages, Alchemists and Wizards Guilds, Oracle, Shrine, Temple,
   Parthenon and Cathedral. */
void far Count_Nightshade_In_Cities(void)
{
    int x;           /* x, y, plane and two: set but unused, as written */
    int y;
    int nightshade;
    int two;
    int population;
    int plane;
    int num_squares;
    int city_plane;
    int square_x[25];
    int square_y[25];
    register int city;
    register int i;

    for (city = 0; city < city_count; city++) {
        x = city_list[city].x;
        y = city_list[city].y;
        plane = city_list[city].plane;
        population = city_list[city].population;
        two = 2;
        nightshade = 0;
        if (population == 0)
            continue;
        /* the Shrine (0x16) is tested twice, as written */
        if (city_list[city].buildings[0x16] == -1 && city_list[city].buildings[0x16] == -1 &&
            city_list[city].buildings[0x17] == -1 && city_list[city].buildings[0x18] == -1 &&
            city_list[city].buildings[0x19] == -1 && city_list[city].buildings[0x11] == -1 &&
            city_list[city].buildings[0x12] == -1 && city_list[city].buildings[0x13] == -1 &&
            city_list[city].buildings[0x15] == -1 && city_list[city].buildings[0x0A] == -1)
            continue;
        city_plane = city_list[city].plane;
        num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, city_plane, square_x, square_y);
        for (i = 0; i < num_squares; i++) {
            if (square_terrain_specials[city_plane][square_y[i]][square_x[i]] & 0x80)
                nightshade++;
        }
        city_list[city].city_spells[0x19] = nightshade;
    }
}

/* Returns 1 if square (x, y) of a plane is land: any tile but ocean and shore (tile 1 counts as land). */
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

int far FUN_EDE68(int x, int y, int p)
{
    register int cost = 0;
    register int tile;
    tile = square_terrain[p][y][x] % 0x2FA;
    if (tile >= 0x25A) cost = 0;
    if (tile == 1) cost = 0;
    if (tile < 0xA2) cost = 10;
    if (tile > 0x1D8) cost = 10;
    if (tile > 0x1D3) cost = 25;
    if (tile > 0x1C3) cost = 10;
    if (tile > 0x123) cost = 0;
    if (tile > 0x112) cost = 0;
    if (tile > 0x102) cost = 0;
    if (tile > 0xB8) cost = 25;
    switch (tile) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4: cost = 0; break;
    case 0xA3: case 0xB7: case 0xB8: cost = 0; break;
    case 0xA4: cost = 0; break;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0: cost = 0; break;
    case 0xA6: case 0xB1: case 0xB2: cost = 0; break;
    case 0xA7: case 0xB5: case 0xB6: cost = 0; break;
    case 0xA8: cost = 0; break;
    case 0xA9: cost = 0; break;
    case 0xAA: cost = 0; break;
    case 0xB3: cost = 0; break;
    case 0xAB: cost = 0; break;
    }
    if (Square_Is_Shared(x, y, p)) cost /= 2;
    return cost;
}

