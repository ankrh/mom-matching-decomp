/*
 * FUN_C4570: sets a square's square_terrain tile to 0xB3, ORs player + 1 into its square_flags value, re-picks
 *   it and its neighbours with FUN_C4992, clears its square_terrain_specials byte and lets FUN_C5146 roll a new one.
 * Count_Volcanoes: recounts each wizard's volcanoes: the squares of both planes whose square_flags low
 *   three bits name that wizard as owner (player + 1), stored in wizard_records' volcanoes.
 * FUN_C46FA: sets a square's square_terrain tile to one of grasslands_terrains picked by FUN_0FFA8(2), re-picks it and
 *   its neighbours with FUN_C4992, and clears the low three (owner) bits of its square_flags value.
 * FUN_C4786: like FUN_C46FA, but picks the square's tile from forest_terrains by FUN_0FFA8(3).
 * FUN_C4812: like FUN_C46FA, but picks the square's tile from desert_terrains by FUN_0FFA8(3).
 * FUN_C489E: like FUN_C46FA, but sets the square's tile to 0xA4 (terrain class 5).
 * FUN_C4918: like FUN_C46FA, but sets the square's tile to 0xAB (terrain class 4).
 * FUN_C4992: allocates terrain_type_tables and loads five 512-byte records of the "TERRTYPE" file into it, then
 *   re-picks the tiles of a square and its eight neighbours with FUN_C4A65.
 * FUN_C4A65: for a square of terrain class 3, 6, 5 or 4, builds a mask of which of its eight
 *   neighbours share (or, for 3 and 6, differ from) that class and picks its square_terrain tile from terrain_type_tables.
 * Terrain_Class: the terrain class of a square (x wrapping round the 60-wide map; 0 off its top or bottom):
 *   0 node or volcano, 1 ocean or shore, 2 other land (rivers too), 3 desert, 4 hills, 5 mountain, 6 tundra.
 * FUN_C5146: with a 1-in-5 chance (FUN_0FFA8(5) <= 1), rolls FUN_0FFA8(20) into a value 1-7, adds it
 *   to the square's square_terrain_specials byte and keeps only the top three bits (& 0xE0); otherwise returns 0.
 * FUN_C5229: loads record `record` of 20 14-byte names from the "CITYNAME" file, picks one at random
 *   that no city_list record (of city_count) already uses (after 200 tries it loads a random record instead), and copies it to dst.
 * FUN_C5309: looks for a random city_list record of `player` (f_12) and a square within two of it (corners excluded)
 *   whose square_terrain_specials low nibble is 1-7; returns the record and sets x, y, plane, value (its outer loop runs only while found == 0, so as written it returns -1 at once).
 * FUN_C54B8: like FUN_C5309, but wants a square of terrain class 4 or 5 whose square_terrain_specials low nibble is 0, and sets
 *   value to 2 (1 in 4) or FUN_0FFA8(4) + 3; it too returns -1 at once as written.
 * Set_Terrain_Special: puts terrain special `special` (the low nibble of square_terrain_specials) on a square,
 *   as the New Mine event does; the byte's top four bits stay.
 * Remove_Terrain_Special: removes a square's terrain special (the low nibble), as the Depletion event does.
 * FUN_C56FA: clears each city_list record's f_65 bits, then for each record next to a square_flags bit-8 square marks those squares
 *   of its square_landmass type in path_map, runs Find_Cheapest_Paths from it and Far_Set_Bit-links it with each later same-type record it reaches.
 * FUN_C5A51: like FUN_C56FA, but only for the city_list records whose square_landmass type equals that of square (x, y, plane).
 * FUN_C5E36: if squares (x1, y1) and (x2, y2) share a nonzero square_landmass type, marks that type's squares in path_map, runs
 *   Find_Cheapest_Paths from (x1, y1), and writes the path it links back from (x2, y2) to xs/ys; returns its length (0 if none).
 */
#include "MOM.H"
int (*terrain_type_tables)[256];    /* TERRTYPE records: square_terrain value by neighbour mask; 0 desert/tundra, 1 mountain/hills */
int grasslands_terrains[3] = {75, 162, 172};    /* read at 1-2 by a FUN_0FFA8(2) roll */
int forest_terrains[3] = {173, 163, 183};    /* read at 1-3 by a FUN_0FFA8(3) roll; [3] is the next array's 184 */
int desert_terrains[4] = {184, 174, 175, 175};    /* read at 1-3 by a FUN_0FFA8(3) roll */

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
void far FUN_C46FA(int x, int y, int plane)
{
    square_terrain[plane][y][x] = grasslands_terrains[FUN_0FFA8(2)];
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
void far FUN_C4786(int x, int y, int plane)
{
    square_terrain[plane][y][x] = forest_terrains[FUN_0FFA8(3)];
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
void far FUN_C4812(int x, int y, int plane)
{
    square_terrain[plane][y][x] = desert_terrains[FUN_0FFA8(3)];
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
void far FUN_C489E(int x, int y, int plane)
{
    square_terrain[plane][y][x] = 0xA4;
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
void far FUN_C4918(int x, int y, int plane)
{
    square_terrain[plane][y][x] = 0xAB;
    FUN_C4992(x, y, plane);
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF8;
}
void far FUN_C4992(int x, int y, int plane)
{
    terrain_type_tables = FUN_07AD2(0xA00);
    FUN_08C3F("TERRTYPE", 0, (char *)terrain_type_tables, 0, 5, 0x200);
    FUN_C4A65(x, y, plane);
    FUN_C4A65(x - 1, y - 1, plane);
    FUN_C4A65(x, y - 1, plane);
    FUN_C4A65(x + 1, y - 1, plane);
    FUN_C4A65(x - 1, y, plane);
    FUN_C4A65(x + 1, y, plane);
    FUN_C4A65(x - 1, y + 1, plane);
    FUN_C4A65(x, y + 1, plane);
    FUN_C4A65(x + 1, y + 1, plane);
}
int far FUN_C4A65(int x, int y, int plane)
{
    register int mask;

    if (y < 0) {
        return 0;
    }
    if (y >= 40) {
        return 0;
    }
    if (Terrain_Class(x, y, plane) == 3) {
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
            square_terrain[plane][y][x] = terrain_type_tables[0][mask] +0x122;
        } else {
            square_terrain[plane][y][x] = 0xA5;
        }
    }
    if (Terrain_Class(x, y, plane) == 6) {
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
            square_terrain[plane][y][x] = terrain_type_tables[0][mask] +0x258;
        } else {
            square_terrain[plane][y][x] = 0xB5;
        }
    }
    if (Terrain_Class(x, y, plane) == 5) {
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
    if (Terrain_Class(x, y, plane) == 4) {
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
            } else {
                square_terrain[plane][y][x] = 0xAB;
            }
        } else {
            square_terrain[plane][y][x] = 0xAB;
        }
    }
}





/* The terrain class FUN_C4A65 matches neighbours by: 0 node or volcano, 1 ocean or shore,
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
void far FUN_C5229(int record, char *dst, int dst_seg)
{
    int tries;
    int pick;
    char name[20];
    register int i;
    register char *names;

    names = FUN_07AD2(0x118);
    FUN_08C3F("CITYNAME", 0, names, record, 1, 0x118);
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
                FUN_08C3F("CITYNAME", 0, names, FUN_0FFA8(14) - 1, 1, 0x118);
            }
        }
    }
    Far_String_Copy(dst, dst_seg, (struct Spell_Data _seg *)0 + (struct Spell_Data near *)(names + pick * 14));
}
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
void far FUN_C56FA(void)
{
    int j;
    int type;
    int plane;
    int x;
    int y;
    int dx;
    int dy;
    int stride;
    int count;
    int i;
    int k;
    int flag;
    int unused;
    int list[100];
    register int n;

    Map_EMM_Data();
    unused = 0;
    stride = 0x960;
    for (n = 0; n < city_count; n++) {
        for (i = 0; i < city_count / 8 + 1; i++) {
            city_list[n].road_connections[i] = 0;
        }
    }
    for (n = 0; n < city_count; n++) {
        plane = city_list[n].plane;
        x = city_list[n].x;
        y = city_list[n].y;
        type = square_landmass[plane][y][x];
        flag = 0;
        for (dy = -1; dy < 2; dy++) {
            for (dx = -1; dx < 2; dx++) {
                if (dx != 0 || dy != 0) {
                    if (square_flags[plane][dy + y][dx + x] & 8) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag == 1) {
            count = 0;
            for (j = n + 1; j < city_count; j++) {
                if (city_list[n].plane == city_list[j].plane) {
                    if (square_landmass[city_list[j].plane][city_list[j].y][city_list[j].x] == type) {
                        list[count] = j;
                        count++;
                    }
                }
            }
            if (count > 0) {
                for (dy = 0; dy < 40; dy++) {
                    for (dx = 0; dx < 60; dx++) {
                        if (square_flags[plane][dy][dx] & 8) {
                            if (square_landmass[plane][dy][dx] == type) {
                                path_map->move_cost[dy][dx] = 1;
                            }
                        } else {
                            path_map->move_cost[dy][dx] = -1;
                        }
                    }
                }
                Find_Cheapest_Paths(x, y, path_map);
                for (i = 0; i < count; i++) {
                    k = city_list[list[i]].x + city_list[list[i]].y * 60;
                    if (path_map->prev_square[k] != k) {
                        Far_Set_Bit(list[i], city_list[n].road_connections);
                        Far_Set_Bit(n, city_list[list[i]].road_connections);
                    }
                }
            }
        }
    }
}
void far FUN_C5A51(int x, int y, int plane)
{
    int j;
    int type;
    int uplane;
    int ux;
    int uy;
    int dx;
    int dy;
    int stride;
    int count;
    int i;
    int k;
    int flag;
    int want;
    int list[100];
    register int n;

    Map_EMM_Data();
    stride = 0x960;
    want = square_landmass[plane][y][x];
    for (n = 0; n < city_count; n++) {
        uplane = city_list[n].plane;
        ux = city_list[n].x;
        uy = city_list[n].y;
        type = square_landmass[uplane][uy][ux];
        if (type == want) {
            for (i = 0; i < 13; i++) {
                city_list[n].road_connections[i] = 0;
            }
        }
    }
    for (n = 0; n < city_count; n++) {
        uplane = city_list[n].plane;
        ux = city_list[n].x;
        uy = city_list[n].y;
        type = square_landmass[uplane][uy][ux];
        if (type == want) {
            flag = 0;
            for (dy = -1; dy < 2; dy++) {
                for (dx = -1; dx < 2; dx++) {
                    if (dx != 0 || dy != 0) {
                        if (square_flags[uplane][dy + uy][dx + ux] & 8) {
                            flag = 1;
                        }
                    }
                }
            }
            if (flag == 1) {
                count = 0;
                for (j = n + 1; j < city_count; j++) {
                    if (city_list[n].plane == city_list[j].plane) {
                        if (square_landmass[city_list[j].plane][city_list[j].y][city_list[j].x] == type) {
                            list[count] = j;
                            count++;
                        }
                    }
                }
                if (count > 0) {
                    for (dy = 0; dy < 40; dy++) {
                        for (dx = 0; dx < 60; dx++) {
                            if (square_flags[uplane][dy][dx] & 8) {
                                if (square_landmass[uplane][dy][dx] == type) {
                                    path_map->move_cost[dy][dx] = 1;
                                }
                            } else {
                                path_map->move_cost[dy][dx] = -1;
                            }
                        }
                    }
                    Find_Cheapest_Paths(ux, uy, path_map);
                    for (i = 0; i < count; i++) {
                        k = city_list[list[i]].x + city_list[list[i]].y * 60;
                        if (path_map->prev_square[k] != k) {
                            Far_Set_Bit(list[i], city_list[n].road_connections);
                            Far_Set_Bit(n, city_list[list[i]].road_connections);
                        }
                    }
                }
            }
        }
    }
}
int far FUN_C5E36(int x1, int y1, int x2, int y2, int plane, signed char *xs, signed char *ys)
{
    int type;
    int x;
    int y;
    int cur;
    register int i;
    register int n;

    Map_EMM_Data();
    type = square_landmass[plane][y1][x1];
    if (type == 0) {
        return 0;
    }
    if (square_landmass[plane][y2][x2] != type) {
        return 0;
    }
    for (y = 0; y < 40; y++) {
        for (x = 0; x < 60; x++) {
            if (square_landmass[plane][y][x] == type) {
                if (square_flags[plane][y][x] & 8) {
                    path_map->move_cost[y][x] = 1;
                } else {
                    path_map->move_cost[y][x] = 2;
                }
            } else {
                path_map->move_cost[y][x] = -1;
            }
        }
    }
    if (path_map->move_cost[y2][x2] == -1) {
        return 0;
    }
    Find_Cheapest_Paths(x1, y1, path_map);
    n = 0;
    cur = x2 + y2 * 60;
    while (path_map->prev_square[cur] != cur) {
        ((int far *)path_map[1].move_cost)[n] = cur;
        cur = path_map->prev_square[cur];
        n++;
    }
    for (i = 0; i < n; i++) {
        x = ((int far *)path_map[1].move_cost)[n - 1 - i] % 60;
        y = ((int far *)path_map[1].move_cost)[n - 1 - i] / 60;
        xs[i] = x;
        ys[i] = y;
    }
    return n;
}