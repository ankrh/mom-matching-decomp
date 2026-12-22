/*
 * FUN_EC810: clears bit 0x20 of tile (x, y) of plane p in square_flags.
 * FUN_EC85C: returns whether the tile's square_terrain value modulo 0x2FA is 0xA8, 0xA9 or 0xAA.
 * FUN_EC8B1: returns a tile-dependent cost, halved when FUN_C2F24 succeeds.
 * FUN_EC9EA: returns a tile-dependent cost, halved when FUN_C2F24 succeeds.
 * FUN_ECABC: returns a score based on the center tile and its neighboring tiles.
 * FUN_ECB6F: sums selected other records' f_14 values, halving those with matching f_0E, capped at three times its own f_14.
 * FUN_ECD1F: returns a modified cost based on the tile's square_terrain_specials low nibble.
 * FUN_ECDAC: returns a modified cost for tiles with square_terrain_specials low nibble 3.
 * FUN_ECE30: returns a modified cost for tiles with square_terrain_specials low nibble 4.
 * FUN_ECEB4: returns a modified cost for tiles with square_terrain_specials low nibble 5.
 * FUN_ECF38: returns a modified cost for tiles with square_terrain_specials low nibble 6 through 9.
 * FUN_ECFCD: returns a modified cost for tiles with square_terrain_specials low nibble 6.
 * FUN_ED03D: returns a modified cost for tiles with square_terrain_specials low nibble 7.
 * FUN_ED0AD: returns a modified cost for tiles with square_terrain_specials low nibble 8.
 * FUN_ED11D: returns a modified cost for tiles with square_terrain_specials low nibble 9.
 * FUN_ECC94: checks whether a wrapped tile's value modulo 0x2FA lies in one of three ranges.
 * FUN_ED18D: returns whether the tile's square_terrain_specials low nibble is 6.
 * FUN_ED1CC: returns whether the tile's square_terrain_specials low nibble is 7.
 * FUN_ED20B: returns a modified cost for tiles with square_terrain_specials low nibble 1 or 2.
 * FUN_ED297: classifies a record by the low nibbles of its surrounding tiles.
 * FUN_ED393: classifies a tile by its square_flags flag and square_terrain value modulo 0x2FA.
 * FUN_ED4C4: returns a value determined by the tile's square_terrain value modulo 0x2FA.
 * FUN_ED5AE: checks the tile's square_terrain value modulo 0x2FA against ranges and exceptions.
 * FUN_ED62B: checks that the tile's square_explored value is nonzero and its square_terrain value matches one of four terrain values.
 * FUN_ED6A5: checks the tile's square_terrain value modulo 0x2FA against ranges and an exception.
 * FUN_ED71B: returns whether the tile's square_terrain value modulo 0x2FA is 0 or 0x259.
 * FUN_ED75E: checks the tile's square_terrain value modulo 0x2FA against ranges and exceptions.
 * FUN_ED7D9: returns a value determined by the tile's square_terrain value modulo 0x2FA.
 * FUN_ED8B7: checks whether the tile's square_terrain value modulo 0x2FA is 0xAB or in 0x113 through 0x123.
 * FUN_ED904: checks whether the tile's square_terrain value modulo 0x2FA is 0xA4, 0xAA, 0xB3 or in 0x103 through 0x112.
 * FUN_ED95D: checks whether the tile's square_terrain value modulo 0x2FA is 0xA5, 0xAE, 0xAF, 0xB0 or in 0x124 through 0x1C3.
 * FUN_ED9BC: checks whether the tile's square_terrain value modulo 0x2FA is 0xA7, 0xB5, 0xB6 or greater than 0x25A.
 * FUN_EDA0F: checks whether the tile's square_terrain value modulo 0x2FA is 0xA6, 0xB1 or 0xB2.
 * FUN_EDA5A: checks whether the tile's square_terrain value modulo 0x2FA is 0xA2, 0xAC, 0xAD, 0xB4 or 0xA8.
 * Square_Is_Volcano: returns whether the square shows a volcano: a Volcano or a Chaos Node (tiles 0xB3, 0xAA).
 * Square_Has_Corruption: returns whether the square has Corruption (square_flags bit 0x20).
 * FUN_EDB27: returns whether bit 0x40 is set for the square in square_flags.
 * FUN_EDB58: for each populated city_list entry, stores in f_5C how many of its List_Uncorrupted_City_Squares tiles have bit 0x80 set in square_terrain_specials.
 * Square_Is_Land: returns whether the square is land, not ocean or shore.
 * Wrapped_Square_Is_Ocean_Or_Shore: returns whether the square, x wrapping and off-map rows giving 0, is ocean or shore (not tile 0x12).
 * FUN_EDE68: returns a tile-dependent cost, halved when FUN_C2F24 succeeds.
 */
#include "MOM.H"
void far FUN_EC810(int x, int y, int p)
{
    square_flags[p][y][x] = square_flags[p][y][x] & 0xDF;
}

int far FUN_EC85C(int x, int y, int plane)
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3))
        cost /= 2;
    return cost;
}

int far FUN_ECABC(int p1, int p2, int p3)
{
    int result, center, adjacent;
    register int y, x;
    center = 0;
    adjacent = 0;
    for (y = -1; y < 2; y++) {
        for (x = -1; x < 2; x++) {
            if (y == 0 && x == 0) {
                if (FUN_ECC94(p1, p2, p3) == 1)
                    center = 1;
            } else if (p2 + y >= 0 && p2 + y < 40) {
                if (FUN_ED6A5(p1 + x, p2 + y, p3))
                    adjacent = 1;
            }
        }
    }
    result = 0;
    if (center == 1) {
        if (adjacent == 1) result = 30;
        else result = 20;
    } else if (adjacent == 1) result = 10;
    return result;
}

int far FUN_ECB6F(register int p1)
{
    int i, j, n;
    register int total = 0;
    for (i = 0; i < 13; i++) {
        if (city_list[p1].road_connections[i]) {
            for (j = 0; j < 8; j++) {
                n = i * 8 + j;
                if (n < city_count && n != p1 && Far_Test_Bit(n, city_list[p1].road_connections)) {
                    if (city_list[p1].race == city_list[n].race)
                        total += city_list[n].population / 2;
                    else
                        total += city_list[n].population;
                }
            }
        }
    }
    if (city_list[p1].population * 3 < total)
        total = city_list[p1].population * 3;
    return total;
}

int far FUN_ECC94(int p1, int p2, int p3)
{
    register int tile;
    register int y;
    register int x;
    x = p1;
    y = p2;
    if (x < 0) x += 60;
    if (x >= 60) x -= 60;
    if (y < 0) return 0;
    if (y >= 40) return 0;
    tile = square_terrain[p3][y][x] % 0x2FA;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ED18D(int x, int y, int p)
{
    int value;
    value = square_terrain_specials[p][y][x] & 0xF;
    if (value == 6)
        return 1;
    return 0;
}

int far FUN_ED1CC(int x, int y, int p)
{
    int value;
    value = square_terrain_specials[p][y][x] & 0xF;
    if (value == 7)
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
    if (FUN_C2F24(p1, p2, p3)) cost /= 2;
    return cost;
}

int far FUN_ED297(int arg)
{
    int value, n, p, result;
    int xs[25], ys[25];
    register int p1, i;
    p1 = arg;
    result = 0;
    if (city_list[p1].buildings[0x13] == 1 || city_list[p1].buildings[0x13] == 0) {
        result = 1;
        p = city_list[p1].plane;
        n = List_Uncorrupted_City_Squares(city_list[p1].x, city_list[p1].y, p, xs, ys);
        for (i = 0; i < n; i++) {
            value = square_terrain_specials[p][ys[i]][xs[i]] & 15;
            if (value == 7) result = 3;
            if (value == 6 && result != 3) result = 2;
        }
    }
    return result;
}

int far FUN_ED393(register int x, register int y, int p)
{
    int tile;
    if (square_flags[p][y][x] & 8) return 0;
    tile = square_terrain[p][y][x] % 0x2FA;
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

int far FUN_ED4C4(int x, int y, int p)
{
    register int tile;
    tile = square_terrain[p][y][x] % 0x2FA;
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

int far FUN_ED5AE(int x, int y, int p)
{
    register int tile;
    tile = square_terrain[p][y][x] % 0x2FA;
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

int far FUN_ED62B(register int p1, register int p2, int p3)
{
    int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (square_explored[p3][p2][p1] == 0) return 0;
    if (tile == 0xA3 || tile == 0xB7 || tile == 0xB8 || tile == 0xA9) return 1;
    return 0;
}

int far FUN_ED6A5(int p1, int p2, int p3)
{
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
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

int far FUN_ED71B(int x, int y, int p)
{
    register unsigned tile;
    tile = square_terrain[p][y][x] % 0x2FA;
    if (tile == 0 || tile == 0x259)
        return 1;
    return 0;
}

int far FUN_ED75E(int x, int y, int p)
{
    register int tile;
    tile = square_terrain[p][y][x] % 0x2FA;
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

int far FUN_ED7D9(int x, int y, int p)
{
    register int tile;
    tile = square_terrain[p][y][x] % 0x2FA;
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

int far FUN_ED8B7(int p1, int p2, int p3)
{
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (tile == 0xAB) return 1;
    if (tile > 0x112 && tile < 0x124) return 1;
    return 0;
}

int far FUN_ED904(int p1, int p2, int p3)
{
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (tile == 0xA4 || tile == 0xAA || tile == 0xB3) return 1;
    if (tile > 0x102 && tile < 0x113) return 1;
    return 0;
}

int far FUN_ED95D(int p1, int p2, int p3)
{
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (tile > 0x123 && tile < 0x1C4) return 1;
    if (tile == 0xA5 || tile == 0xAE || tile == 0xAF || tile == 0xB0) return 1;
    return 0;
}

int far FUN_ED9BC(int p1, int p2, int p3)
{
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (tile == 0xA7 || tile == 0xB5 || tile == 0xB6) return 1;
    if (tile > 0x25A) return 1;
    return 0;
}

int far FUN_EDA0F(int p1, int p2, int p3)
{
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
    if (tile == 0xA6 || tile == 0xB1 || tile == 0xB2) return 1;
    return 0;
}

int far FUN_EDA5A(int p1, int p2, int p3)
{
    register int tile;
    tile = square_terrain[p3][p2][p1] % 0x2FA;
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

void far FUN_EDB58(void)
{
    int x;
    int y;
    int count;
    int two;
    int pop;
    int plane;
    int n;
    int p;
    int xs[25];
    int ys[25];
    register int i;
    register int j;

    for (i = 0; i < city_count; i++) {
        x = city_list[i].x;
        y = city_list[i].y;
        plane = city_list[i].plane;
        pop = city_list[i].population;
        two = 2;
        count = 0;
        if (pop == 0)
            continue;
        if (city_list[i].buildings[0x16] == -1 && city_list[i].buildings[0x16] == -1 &&
            city_list[i].buildings[0x17] == -1 && city_list[i].buildings[0x18] == -1 &&
            city_list[i].buildings[0x19] == -1 && city_list[i].buildings[0x11] == -1 &&
            city_list[i].buildings[0x12] == -1 && city_list[i].buildings[0x13] == -1 &&
            city_list[i].buildings[0x15] == -1 && city_list[i].buildings[0x0A] == -1)
            continue;
        p = city_list[i].plane;
        n = List_Uncorrupted_City_Squares(city_list[i].x, city_list[i].y, p, xs, ys);
        for (j = 0; j < n; j++) {
            if (square_terrain_specials[p][ys[j]][xs[j]] & 0x80)
                count++;
        }
        city_list[i].city_spells[0x19] = count;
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
    if (FUN_C2F24(x, y, p)) cost /= 2;
    return cost;
}

