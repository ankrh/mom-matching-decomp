#include "MOM.H"
int tax_rate_unrest[6] = {0, 10, 20, 30, 45, 60}; /* unrest percent, indexed by tax_rate */

/*
 * Puts a plain road on the square (a new city's, or one Engineers finish): movement cost 1 for all
 * but sailing; on Myrror every road is enchanted, so Enchant_Road_Square enchants it at once.
 */
void far Build_Road(int x, int y, int plane)
{
    Map_EMM_Data();
    square_movement_costs[plane][0][y][x] = 1;
    square_movement_costs[plane][1][y][x] = 1;
    square_movement_costs[plane][2][y][x] = 1;
    square_movement_costs[plane][3][y][x] = 1;
    square_movement_costs[plane][4][y][x] = 1;
    /* written out in full: |= and &= compile differently */
    square_flags[plane][y][x] = square_flags[plane][y][x] | 8;      /* road */
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xEF;   /* not enchanted */
    if (plane == 1) {
        Enchant_Road_Square(x, y, plane);
    }
}
/* Enchant Road on one square: a road there becomes an enchanted road, costing no movement. */
void far Enchant_Road_Square(int x, int y, int plane)
{
    Map_EMM_Data();
    if (square_flags[plane][y][x] & 8) {    /* road */
        /* written out in full: |= compiles differently */
        square_flags[plane][y][x] = square_flags[plane][y][x] | 0x10;  /* enchanted road */
        square_movement_costs[plane][0][y][x] = 0;
        square_movement_costs[plane][1][y][x] = 0;
        square_movement_costs[plane][2][y][x] = 0;
        square_movement_costs[plane][3][y][x] = 0;
        square_movement_costs[plane][4][y][x] = 0;
    }
}
/* Does nothing: an empty stub, called for each square near the human player's
   cities (FUN_BFDD7) and each square Earth Lore explores. */
void far FUN_BFDD2(int x, int y, int plane)
{
}
/* Calls FUN_BFDD2 on each square within 2 of each of the human player's cities. */
void far FUN_BFDD7(void)
{
    int city;
    int wx;
    int x, y, plane;
    int tx, ty;
    int radius;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner != 0) {
            continue;
        }
        x = city_list[city].x;
        y = city_list[city].y;
        plane = city_list[city].plane;
        /* An empty size test, kept: the bytes need it (the radius may once have grown with size). */
        if (city_list[city].population >= 8) {
        } else {
        }
        radius = 2;
        for (ty = y - radius; ty < y + radius + 1; ty++) {
            if (ty >= 0 && ty < 40) {
                for (tx = x - radius; tx < x + radius + 1; tx++) {
                    wx = tx;
                    if (wx < 0) {
                        wx += 60;
                    }
                    if (wx >= 60) {
                        wx -= 60;
                    }
                    FUN_BFDD2(wx, ty, plane);
                }
            }
        }
    }
}
/* Returns the city's population_tens, which the outpost screen draws as full houses. */
int far Outpost_Population(int city)
{
    return city_list[city].population_tens;
}
/*
 * Sums Square_Food_In_Quarters over the List_Uncorrupted_City_Squares tiles around city_list record i, times 3/2
 * if its byte at 0x54 (f_43[0x11]) is positive, and returns a quarter of it.
 */
int far FUN_BFEDE(int i)
{
    int n;
    int p;
    int xs[25];
    int ys[25];
    int k;
    int sum;

    p = city_list[i].plane;
    n = List_Uncorrupted_City_Squares(city_list[i].x, city_list[i].y, p, xs, ys);
    sum = 0;
    for (k = 0; k < n; k++) {
        sum += Square_Food_In_Quarters(xs[k], ys[k], p);
    }
    if ((signed char)city_list[i].city_spells[0x11] > 0) {
        sum = sum * 3 / 2;
    }
    return sum / 4;
}
/* Returns the food the city gets from Wild Game (square_terrain_specials 0x40) on its
   uncorrupted squares: 2 for each, 1 for one shared with another city. */
int far City_Wild_Game_Food(int city)
{
    int num_squares;
    int plane;
    int square;
    int xs[25];
    int ys[25];
    int k;
    int food;

    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
    food = 0;
    for (k = 0; k < num_squares; k++) {
        if (square_terrain_specials[plane][ys[k]][xs[k]] & 0x40) {
            square = ys[k] * 60 + xs[k];
            if (Far_Test_Bit(square, shared_city_area_squares + plane * 2400)) {
                food++;
            } else {
                food += 2;
            }
        }
    }
    return food;
}
/* Stores in xs/ys the squares of the city area around (x, y) on the plane (within 2,
   corners cut) that are not corrupted (square_flags 0x20), and returns their count. */
int far List_Uncorrupted_City_Squares(int x, int y, int plane, int *xs, int *ys)
{
    int count;
    int dx_min;
    int dx_max;
    int dx;
    int ty;
    char far *flags_row;
    int dy;
    int wx;

    count = 0;
    for (dy = -2; dy <= 2; dy++) {
        ty = y + dy;
        if (ty < 0) {
            continue;
        }
        if (ty >= 40) {     /* a test of its own: joined with || the bytes differ */
            continue;
        }
        dx_min = -2;
        dx_max = 2;
        if (dy == -2 || dy == 2) {
            dx_min = -1;
            dx_max = 1;
        }
        flags_row = square_flags[plane][ty];
        for (dx = dx_min; dx <= dx_max; dx++) {
            wx = x + dx;
            if (wx < 0) {
                wx += 60;
            }
            if (wx >= 60) {
                wx -= 60;
            }
            if ((flags_row[wx] & 0x20) == 0) {
                xs[count] = wx;
                ys[count] = ty;
                count++;
            }
        }
    }
    return count;
}
/*
 * Returns 0 if city_list record i has f_14 zero; else caps f_15 at f_14, takes f_15 times 3 (if
 * f_0E is 6 or byte 0x29 is 0 or 1) or times 2, adds 2 if byte 0x3E is 0 or 1, halves it if byte
 * 0x4A is positive, halves any excess over FUN_BFEDE(i), adds 2 if byte 0x3C is 0 or 1 and 3 if
 * byte 0x3D is 0 or 1, and returns that plus City_Wild_Game_Food(i).
 */
int far FUN_C0162(int i)
{
    int food;
    int n;

    if (city_list[i].population == 0) {
        return 0;
    }
    food = FUN_BFEDE(i);
    if (city_list[i].farmers > city_list[i].population) {
        city_list[i].farmers = city_list[i].population;
    }
    n = (city_list[i].race == 6 || city_list[i].buildings[0x0A] == 1 || city_list[i].buildings[0x0A] == 0)
        ? city_list[i].farmers * 3 : city_list[i].farmers * 2;
    if (city_list[i].buildings[0x1F] == 1 || city_list[i].buildings[0x1F] == 0) {
        n += 2;
    }
    if ((signed char)city_list[i].city_spells[0x07] > 0) {
        n /= 2;
    }
    if (n > food) {
        n = food + (n - food) / 2;
    }
    if (city_list[i].buildings[0x1D] == 1 || city_list[i].buildings[0x1D] == 0) {
        n += 2;
    }
    if (city_list[i].buildings[0x1E] == 1 || city_list[i].buildings[0x1E] == 0) {
        n += 3;
    }
    n += City_Wild_Game_Food(i);
    return n;
}
/*
 * Takes FUN_BFEDE(i) for city_list record i, halves it if byte 0x4A is positive, adds 2 if byte
 * 0x3C is 0 or 1 and 3 if byte 0x3D is 0 or 1, and returns that plus City_Wild_Game_Food(i).
 */
int far FUN_C030B(int i)
{
    int n;

    n = FUN_BFEDE(i);
    if ((signed char)city_list[i].city_spells[0x07] > 0) {
        n /= 2;
    }
    if (city_list[i].buildings[0x1D] == 1 || city_list[i].buildings[0x1D] == 0) {
        n += 2;
    }
    if (city_list[i].buildings[0x1E] == 1 || city_list[i].buildings[0x1E] == 0) {
        n += 3;
    }
    n += City_Wild_Game_Food(i);
    return n;
}
/*
 * Returns 0 if city_list record i has f_14 zero; else caps f_15 at f_14, takes (f_15 + (f_14 -
 * f_15 - City_Rebels(i)) times 6 (if f_0E is 4 or 9) or 4, + 1) / 2, scales it by 100 percent plus
 * Square_Production_Bonus over the List_Uncorrupted_City_Squares tiles, +25 each for bytes 0x3E and 0x2E that
 * are 0 or 1, +50 each for bytes 0x41 and 0x40, +100 if byte 0x55 is positive, halves it (rounding
 * up) if byte 0x47 is positive, and returns it.
 */
int far FUN_C039E(int i)
{
    int n;
    int k;
    int workers;
    int v;
    int owner;
    int p;
    int flag;
    int mult;
    int xs[25];
    int ys[25];
    int pct;

    if (city_list[i].population == 0) {
        return 0;
    }
    owner = city_list[i].owner;
    p = city_list[i].plane;
    n = List_Uncorrupted_City_Squares(city_list[i].x, city_list[i].y, p, xs, ys);
    if (city_list[i].farmers > city_list[i].population) {
        city_list[i].farmers = city_list[i].population;
    }
    workers = city_list[i].population - city_list[i].farmers - City_Rebels(i);
    if (city_list[i].race == 4 || city_list[i].race == 9) {
        mult = 6;
    } else {
        mult = 4;
    }
    v = (workers * mult + city_list[i].farmers + 1) / 2;
    if ((signed char)city_list[i].city_spells[0x11] > 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    pct = 100;
    for (k = 0; k < n; k++) {
        pct += Square_Production_Bonus(xs[k], ys[k], p, flag);
    }
    if (city_list[i].buildings[0x1F] == 1 || city_list[i].buildings[0x1F] == 0) {
        pct += 25;
    }
    if (city_list[i].buildings[0x0F] == 1 || city_list[i].buildings[0x0F] == 0) {
        pct += 25;
    }
    if (city_list[i].buildings[0x22] == 1 || city_list[i].buildings[0x22] == 0) {
        pct += 50;
    }
    if (city_list[i].buildings[0x21] == 1 || city_list[i].buildings[0x21] == 0) {
        pct += 50;
    }
    if ((signed char)city_list[i].city_spells[0x12] > 0) {
        pct += 100;
    }
    v = (long)v * pct / 100;
    if ((signed char)city_list[i].city_spells[0x04] > 0) {
        v = (v + 1) / 2;
    }
    return v;
}
/*
 * Returns 0 if city_list record i has f_14 zero; else takes a percentage Road_Gold_Bonus(i) +
 * Square_Gold_Bonus(f_0F, f_10, f_11), +50 if f_0E is 11, capped at 3 * f_14, +100 if byte 0x3B is
 * 0 or 1, +50 each for bytes 0x3A and 0x39, +100 if byte 0x56 is positive; takes f_14 -
 * City_Rebels(i) (times the owner's wizard_records f_58 / 2 unless the owner is 5), doubled if
 * f_0E is 4, plus Square_Terrain_Special_Gold over the List_Uncorrupted_City_Squares tiles, scales it by 100 percent
 * plus that percentage, adds half of byte 0x5D if f_1C is 1, caps it at 255 and returns it.
 */
int far FUN_C066D(int i)
{
    int v;
    int n;
    int k;
    int owner;
    int p;
    int f1;
    int f2;
    int pct;
    int xs[25];
    int ys[25];

    if (city_list[i].population == 0) {
        return 0;
    }
    owner = city_list[i].owner;
    p = city_list[i].plane;
    n = List_Uncorrupted_City_Squares(city_list[i].x, city_list[i].y, p, xs, ys);
    pct = Road_Gold_Bonus(i) + Square_Gold_Bonus(city_list[i].x, city_list[i].y, city_list[i].plane);
    if (city_list[i].race == 11) {
        pct += 50;
    }
    if (city_list[i].population * 3 < pct) {
        pct = city_list[i].population * 3;
    }
    if (city_list[i].buildings[0x1C] == 1 || city_list[i].buildings[0x1C] == 0) {
        pct += 100;
    }
    if (city_list[i].buildings[0x22] == 1 || city_list[i].buildings[0x22] == 0) {
        f1 = 1;
    } else {
        f1 = 0;
    }
    if (city_list[i].buildings[0x1B] == 1 || city_list[i].buildings[0x1B] == 0) {
        pct += 50;
    }
    if (city_list[i].buildings[0x1A] == 1 || city_list[i].buildings[0x1A] == 0) {
        pct += 50;
    }
    if ((signed char)city_list[i].city_spells[0x13] > 0) {
        pct += 100;
    }
    if (owner == 5) {
        v = city_list[i].population - City_Rebels(i);
    } else {
        v = (city_list[i].population - City_Rebels(i)) * wizard_records[owner].tax_rate / 2;
    }
    if (city_list[i].race == 4) {
        v += v;
        f2 = 1;
    } else {
        f2 = 0;
    }
    for (k = 0; k < n; k++) {
        v += Square_Terrain_Special_Gold(xs[k], ys[k], p, f1, f2);
    }
    v = v * (pct + 100L) / 100;
    if (city_list[i].producing == 1) {
        v += city_list[i].city_spells[0x1A] / 2;
    }
    if (v > 255) {
        v = 255;
    }
    return v;
}
/* Returns the city's research per turn from its Library, Sages Guild, University and
   Wizards Guild; 0 for an outpost or a neutral city. */
int far City_Research(int city)
{
    int owner;
    int research;

    owner = city_list[city].owner;
    if (city_list[city].population == 0 || owner == 5) {
        return 0;
    }
    research = 0;
    if (city_list[city].buildings[0x10] == 1 || city_list[city].buildings[0x10] == 0) {   /* Library */
        research += 2;
    }
    if (city_list[city].buildings[0x11] == 1 || city_list[city].buildings[0x11] == 0) {   /* Sages Guild */
        research += 3;
    }
    if (city_list[city].buildings[0x14] == 1 || city_list[city].buildings[0x14] == 0) {   /* University */
        research += 5;
    }
    if (city_list[city].buildings[0x15] == 1 || city_list[city].buildings[0x15] == 0) {   /* Wizards Guild */
        research += 8;
    }
    return research;
}
/*
 * Returns 0 if random_events f_60 is 2, or city_list record i has f_14 zero or owner 5; else sums
 * 1, 2, 3, 4 for bytes 0x35..0x38 that are 0 or 1, scaled by 100% (150% if the owner's
 * wizard_records f_69 or f_6A is set, doubled if byte 0x45 is set), adds 3 for byte 0x32,
 * subtracts 3 for byte 0x34, adds f_14 if f_0E is 2 or half of it if f_0E is 7, 1 or 3, adds the
 * owner's wizard_records f_5A[0..4] (plus 5 off plane 0) if the city is at the owner's
 * wizard_fortresses location, adds Square_Terrain_Special_Power over the List_Uncorrupted_City_Squares tiles, adjusts
 * by the scaled sum per random_events f_4C/f_50 and the owner's f_5A[3]/f_5A[4], floors at 0 and
 * returns it.
 */
int far FUN_C0A7B(int i)
{
    int k;
    int owner;
    int pct;
    int base;
    int count;
    int p;
    int f1;
    int f2;
    int sum;
    int xs[25];
    int ys[25];
    int n;

    owner = city_list[i].owner;
    if (random_events->mana_short_status == 2) {
        return 0;
    }
    if (city_list[i].population == 0 || owner == 5) {
        return 0;
    }
    base = 0;
    pct = 100;
    if (wizard_records[owner].divine_power != 0 || wizard_records[owner].infernal_power != 0) {
        pct = 150;
    }
    if (city_list[i].city_spells[0x45 - 0x43] != 0) {
        pct *= 2;
    }
    if (city_list[i].buildings[0x16] == 1 || city_list[i].buildings[0x16] == 0) {
        base++;
    }
    if (city_list[i].buildings[0x17] == 1 || city_list[i].buildings[0x17] == 0) {
        base += 2;
    }
    if (city_list[i].buildings[0x18] == 1 || city_list[i].buildings[0x18] == 0) {
        base += 3;
    }
    if (city_list[i].buildings[0x19] == 1 || city_list[i].buildings[0x19] == 0) {
        base += 4;
    }
    base = base * pct / 100;
    n = base;
    if (city_list[i].buildings[0x13] == 1 || city_list[i].buildings[0x13] == 0) {
        n += 3;
    }
    if (city_list[i].buildings[0x15] == 1 || city_list[i].buildings[0x15] == 0) {
        n -= 3;
    }
    p = city_list[i].plane;
    if (city_list[i].race == 2) {
        n += city_list[i].population;
    }
    if (city_list[i].race == 7 || city_list[i].race == 1 || city_list[i].race == 3) {
        n += city_list[i].population / 2;
    }
    if (wizard_fortresses[owner].x == city_list[i].x && wizard_fortresses[owner].y == city_list[i].y
        && wizard_fortresses[owner].plane == p) {
        sum = wizard_records[owner].spell_books[0] + wizard_records[owner].spell_books[1] + wizard_records[owner].spell_books[2]
            + wizard_records[owner].spell_books[3] + wizard_records[owner].spell_books[4];
        if (p == 0) {
            n += sum;
        } else {
            n += sum + 5;
        }
    }
    if (city_list[i].race == 4) {
        f1 = 1;
    } else {
        f1 = 0;
    }
    if (city_list[i].buildings[0x22] == 1 || city_list[i].buildings[0x22] == 0) {
        f2 = 1;
    } else {
        f2 = 0;
    }
    count = List_Uncorrupted_City_Squares(city_list[i].x, city_list[i].y, p, xs, ys);
    for (k = 0; k < count; k++) {
        n += Square_Terrain_Special_Power(xs[k], ys[k], p, f2, f1);
    }
    if (wizard_records[owner].spell_books[4] != 0 && random_events->good_moon_status == 2) {
        n -= base / 2;
    }
    if (wizard_records[owner].spell_books[3] != 0 && random_events->bad_moon_status == 2) {
        n -= base / 2;
    }
    if (n < 0) {
        n = 0;
    }
    if (wizard_records[owner].spell_books[3] != 0 && random_events->good_moon_status == 2) {
        n += base;
    }
    if (wizard_records[owner].spell_books[4] != 0 && random_events->bad_moon_status == 2) {
        n += base;
    }
    return n;
}
/*
 * Returns 0 if city_list record i has f_14 zero or equal to its FUN_C030B maximum (or f_14 reaches
 * 25), -f_14 if that maximum is 0, (byte 0x64 - f_14) * 5 if byte 0x64 is below f_14; else takes
 * (maximum - f_14 + 1) / 2 plus race_types[f_0E].f_14, +2/+3 for bytes 0x3C/0x3D that are 0 or 1,
 * doubled if byte 0x53 is positive and again if random_events f_44 is set with f_46 = i, scales it
 * by 100 percent (-25 if byte 0x45 is positive; if f_1C is 2, +50 for f_14 1 or else the free
 * share of f_14 after City_Rebels and f_15, +10/+15 for bytes 0x2E/0x3F that are 0 or 1), halves
 * it for owner 5 (0 once f_14 reaches 2 * (game_difficulty + 1)) or scales it by
 * ai_difficulty_percent[game_difficulty][0] percent for owners other than 0, floors it at 0 and
 * returns it.
 */
int far FUN_C0EF0(int i)
{
    int pct;
    int max;
    int n;

    if (city_list[i].population == 0) {
        return 0;
    }
    max = FUN_C030B(i);
    if (city_list[i].population == max) {
        return 0;
    }
    if (max == 0) {
        return -city_list[i].population;
    }
    if (city_list[i].city_spells[0x21] < city_list[i].population) {
        n = (city_list[i].city_spells[0x21] - city_list[i].population) * 5;
        return n;
    }
    n = (max - city_list[i].population + 1) / 2 + race_types[city_list[i].race].population_growth;
    if (city_list[i].buildings[0x1D] == 1 || city_list[i].buildings[0x1D] == 0) {
        n += 2;
    }
    if (city_list[i].buildings[0x1E] == 1 || city_list[i].buildings[0x1E] == 0) {
        n += 3;
    }
    if (city_list[i].population >= 25) {
        return 0;
    }
    if ((signed char)city_list[i].city_spells[0x10] > 0) {
        n *= 2;
    }
    if (random_events->population_boom_status != 0 && random_events->population_boom_city == i) {
        n *= 2;
    }
    pct = 0;
    if ((signed char)city_list[i].city_spells[0x02] > 0) {
        pct -= 25;
    }
    if (city_list[i].producing == 2) {
        if (city_list[i].population == 1) {
            pct += 50;
        } else {
            pct += (city_list[i].population - City_Rebels(i) - city_list[i].farmers) * 100 / city_list[i].population;
        }
        if (city_list[i].buildings[0x0F] == 1 || city_list[i].buildings[0x0F] == 0) {
            pct += 10;
        }
        if (city_list[i].buildings[0x20] == 1 || city_list[i].buildings[0x20] == 0) {
            pct += 15;
        }
        if (city_list[i].population >= 25) {
            return 0;
        }
    }
    n = (long)n * (pct + 100) / 100;
    if (city_list[i].owner == 5) {
        n /= 2;
        if (city_list[i].population >= (game_difficulty + 1) * 2) {
            n = 0;
        }
    } else if (city_list[i].owner != 0) {
        n = (long)n * ai_difficulty_percent[game_difficulty][0] / 100;
    }
    if (n <= 0) {
        n = 0;
    }
    return n;
}
/*
 * After Map_EMM_Data, returns for city_list record i the f_2C of building_data[f_1C] if f_1C <
 * 100, else the f_0A of unit_types[f_1C - 100], cut (unless its f_1E bit 0x4000, f_14 or
 * unit_types f_1C bits 2/4 are set) to the percentage left after subtracting Square_Unit_Cost_Reduction over the
 * List_Uncorrupted_City_Squares tiles, floored at 50%.
 */
int far FUN_C1257(int i)
{
    int v;
    int n;
    int p;
    int ok;
    int f1;
    int k;
    int pct;
    int f2;
    int xs[25];
    int ys[25];
    int t;

    Map_EMM_Data();
    t = city_list[i].producing;
    if (city_list[i].race == 4) {
        f1 = 1;
    } else {
        f1 = 0;
    }
    if (t < 100) {
        v = building_data[t].cost;
    } else {
        v = unit_types[t - 100].cost;
        p = city_list[i].plane;
        n = List_Uncorrupted_City_Squares(city_list[i].x, city_list[i].y, p, xs, ys);
        pct = 100;
        ok = 1;
        if (unit_types[t - 100].abilities & 0x4000) {
            ok = 0;
        }
        if (unit_types[t - 100].transport_capacity != 0) {
            ok = 0;
        }
        if (unit_types[t - 100].spell_abilities & 2) {
            ok = 0;
        }
        if (unit_types[t - 100].spell_abilities & 4) {
            ok = 0;
        }
        if (city_list[i].buildings[0x22] == 1 || city_list[i].buildings[0x22] == 0) {
            f2 = 1;
        } else {
            f2 = 0;
        }
        if (ok == 1) {
            for (k = 0; k < n; k++) {
                pct -= Square_Unit_Cost_Reduction(xs[k], ys[k], p, f2, f1);
            }
            if (pct < 50) {
                pct = 50;
            }
            if (pct != 100) {
                v = (long)v * pct / 100;
            }
        }
    }
    return v;
}
/* Finds where a new unit of unit_type can appear at the player's fortress: returns 1 with
   the fortress city's square if it holds under 9 units, else 0, having stored the last
   square around it with room (and land, unless the type flies, swims or sails), if any.
   The fortress city is found by x and y alone; squares held by other wizards count as full.
   The neighbours' x is not wrapped. No caller in this version. */
int far Find_Fortress_Unit_Square(int player, int unit_type, int *out_x, int *out_y, int *out_plane)
{
    int idx;
    int col;
    int row;
    int city;
    int x;
    int y;
    int plane;
    int dx;
    int dy;
    int any_terrain;
    int units_on[3][3];

    if (wizard_fortresses[player].active == 0) {
        return 0;
    }
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            units_on[row][col] = 0;
        }
    }
    city = -1;
    for (idx = 0; idx < city_count; idx++) {
        if (wizard_fortresses[player].x == city_list[idx].x && wizard_fortresses[player].y == city_list[idx].y) {
            city = idx;
        }
    }
    if (city == -1) {
        return 0;
    }
    x = city_list[city].x;
    y = city_list[city].y;
    plane = city_list[city].plane;
    for (idx = 0; idx < unit_count; idx++) {
        if (unit_list[idx].plane != plane) {
            continue;
        }
        if (unit_list[idx].owner == 5) {
            continue;
        }
        dx = unit_list[idx].x - x;
        dy = unit_list[idx].y - y;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        if (dx > 1) {
            continue;
        }
        if (dy > 1) {
            continue;
        }
        if (unit_list[idx].owner != player) {
            units_on[unit_list[idx].y - y + 1][unit_list[idx].x - x + 1] = 1000;
        } else {
            units_on[unit_list[idx].y - y + 1][unit_list[idx].x - x + 1]++;
        }
    }
    if (units_on[1][1] < 9) {
        *out_x = x;
        *out_y = y;
        *out_plane = plane;
        return 1;
    }
    any_terrain = 0;
    if (unit_types[unit_type].movement_flags == 8 || unit_types[unit_type].movement_flags == 4
        || unit_types[unit_type].movement_flags == 2) {
        any_terrain = 1;
    }
    for (row = -1; row <= 1; row++) {
        for (col = -1; col <= 1; col++) {
            if (units_on[row + 1][col + 1] < 9) {
                if (Square_Is_Sailable(x + col, y + row, plane) == 0 || any_terrain == 1) {
                    *out_x = x + col;
                    *out_y = y + row;
                    *out_plane = plane;
                }
            }
        }
    }
    return 0;
}
/*
 * Notes on which planes the player has units, cities or a tower_sites entry, rolls a tier (1-3)
 * from Wizard_Fame plus d100, then makes up to 20 tries (while game_turn >= 30) to pick a random
 * spell 1..198 that passes the unit_types filters and the plane check (it compares game_turn/2
 * against cost before cost is set); sets cost to f_0A times (tier+3)/2 times a second roll's tier,
 * zeroes the second tier if it reaches the player's wizard_records f_356 or AI_Will_Hire_Mercenary
 * rejects it, halves cost if the player's f_74 is set, and stores the second tier, spell, cost and
 * tier (or 0 in the first if no spell is found).
 */
int far FUN_C173B(int player, int a, int b, int c, int *pok, int *pspell, int *pcost, int *ptier)
{
    int i;
    int spell;
    int base;
    int tier;
    int roll;
    int cost;
    int ok;
    int arcanus;
    int myrror;
    int tries;

    myrror = 0;
    arcanus = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player) {
            if (unit_list[i].plane == 0) {
                arcanus = 1;
            } else {
                myrror = 1;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            if (city_list[i].plane == 0) {
                arcanus = 1;
            } else {
                myrror = 1;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (tower_sites[i].owner == player) {
            arcanus = 1;
            myrror = 1;
        }
    }
    base = Wizard_Fame(player);
    roll = Roll_Die(100) + base;
    if (roll > 90) {
        tier = 3;
    } else if (roll > 60) {
        tier = 2;
    } else {
        tier = 1;
    }
    tries = 0;
retry:
    tries++;
    if (tries > 20 || game_turn < 30) {
        *pok = 0;
        return 0;
    }
    spell = Roll_Die(198) - 1;
    if (unit_types[spell].abilities & 1) {
        goto retry;
    }
    if (unit_types[spell].abilities & 0x20) {
        goto retry;
    }
    if (unit_types[spell].movement_flags == 2) {
        goto retry;
    }
    if (spell < 35) {
        goto retry;
    }
    if (spell == 131) {
        goto retry;
    }
    if (unit_types[spell].race == 3 && unit_types[spell].construction > 0) {
        goto retry;
    }
    if (unit_types[spell].race == 1 || unit_types[spell].race == 2 || unit_types[spell].race == 3
        || unit_types[spell].race == 4 || unit_types[spell].race == 13) {
        if (myrror == 0) {
            goto retry;
        }
    } else {
        if (arcanus == 0) {
            goto retry;
        }
    }
    if (game_turn / 2 < cost) {
        goto retry;
    }
    cost = unit_types[spell].cost * (tier + 3) / 2;
    roll = Roll_Die(100) + base;
    if (roll > 90) {
        ok = 3;
    } else if (roll > 60) {
        ok = 2;
    } else {
        ok = 1;
    }
    cost = cost * ok;
    if (wizard_records[player].gold <= cost) {
        ok = 0;
    }
    if (wizard_records[player].charismatic != 0) {
        cost = cost / 2;
    }
    if (player != 0) {
        if (AI_Will_Hire_Mercenary(player, cost) == 0) {
            ok = 0;
        }
    }
    *pok = ok;
    *pspell = spell;
    *pcost = cost;
    *ptier = tier;
}
/* Stores in g_9426/g_9421/g_941C the x, y and plane of the first five squares
   (Arcanus, then Myrror) with square_flags bit 0x40, and their count in g_942C. */
void far FUN_C1A08(void)
{
    int plane;
    int x;
    int y;

    g_942C = 0;
    for (plane = 0; plane < 2 && g_942C < 5; plane++) {
        for (y = 0; y < 40 && g_942C < 5; y++) {
            for (x = 0; x < 60; x++) {
                if ((square_flags[plane][y][x] & 0x40) && g_942C < 5) {
                    g_9426[g_942C] = x;
                    g_9421[g_942C] = y;
                    g_941C[g_942C] = plane;
                    g_942C++;
                }
            }
        }
    }
}
/*
 * After Map_EMM_Data, takes city_list record i's f_14 minus City_Wild_Game_Food(i), less 2 if byte
 * 0x3C is 0 or 1 and 3 if byte 0x3D is, returns 0 if that is not positive; else counts k up from 0
 * (to at most f_14) until FUN_C0162's food formula for k (k times 3 or 2, +2, halved, excess over
 * FUN_BFEDE(i) halved) reaches it, and returns k.
 */
int far FUN_C1A99(int i)
{
    int k;
    int surplus;
    int pop;
    int food;
    int mult;
    int n;

    Map_EMM_Data();
    pop = city_list[i].population;
    surplus = pop - City_Wild_Game_Food(i);
    if (city_list[i].buildings[0x1D] == 1 || city_list[i].buildings[0x1D] == 0) {
        surplus -= 2;
    }
    if (city_list[i].buildings[0x1E] == 1 || city_list[i].buildings[0x1E] == 0) {
        surplus -= 3;
    }
    if (surplus <= 0) {
        return 0;
    }
    food = FUN_BFEDE(i);
    if (city_list[i].buildings[0x0A] == 1 || city_list[i].buildings[0x0A] == 0 || city_list[i].race == 6) {
        mult = 3;
    } else {
        mult = 2;
    }
    for (k = 0, n = 0; n < surplus && k < pop; ) {
        k++;
        n = k * mult;
        if (city_list[i].buildings[0x1F] == 1 || city_list[i].buildings[0x1F] == 0) {
            n += 2;
        }
        if ((signed char)city_list[i].city_spells[0x07] > 0) {
            n /= 2;
        }
        if (n > food) {
            n = food + (n - food) / 2;
        }
    }
    return k;
}
/*
 * After Map_EMM_Data, for each city_list record i with f_14 zero, sums FUN_BFEDE(i),
 * race_types[f_0E].f_12, 20 if byte 0x54 is set, 10 if byte 0x53 is, and per
 * List_Uncorrupted_City_Squares tile 5 or 10 by the low nibble of square_terrain_specials (it
 * reads tile i, not k); scales that by ai_difficulty_percent[game_difficulty][1] percent and adds
 * d3 to f_18 if d100 is at most it, then subtracts d2 if d100 is at most 5 plus 5/10/10/10 for
 * bytes 0x46/0x48/0x4A/0x44.
 */
void far FUN_C1C0B(void)
{
    int chance;
    int n;
    int t;
    int p;
    int k;
    int xs[25];
    int ys[25];
    int i;
    int growth;

    Map_EMM_Data();
    for (i = 0; i < city_count; i++) {
        if (city_list[i].population == 0) {
            growth = FUN_BFEDE(i);
            growth += race_types[city_list[i].race].outpost_growth;
            if (city_list[i].city_spells[0x11] != 0) {
                growth += 20;
            }
            if (city_list[i].city_spells[0x10] != 0) {
                growth += 10;
            }
            p = city_list[i].plane;
            n = List_Uncorrupted_City_Squares(city_list[i].x, city_list[i].y, p, xs, ys);
            for (k = 0; k < n; k++) {
                t = square_terrain_specials[p][ys[i]][xs[i]] & 0x0F;
                if (t != 0) {
                    if (t == 1 || t == 3) {
                        growth += 5;
                    } else {
                        growth += 10;
                    }
                }
            }
            chance = 5;
            if (city_list[i].city_spells[0x03] != 0) {
                chance += 5;
            }
            if (city_list[i].city_spells[0x05] != 0) {
                chance += 10;
            }
            if (city_list[i].city_spells[0x07] != 0) {
                chance += 10;
            }
            if (city_list[i].city_spells[0x01] != 0) {
                chance += 10;
            }
            growth = (long)growth * ai_difficulty_percent[game_difficulty][1] / 100;
            if (Roll_Die(100) <= growth) {
                city_list[i].population_tens += Roll_Die(3);
            }
            if (Roll_Die(100) <= chance) {
                city_list[i].population_tens -= Roll_Die(2);
            }
        }
    }
}
/* At each turn's end, sets every wizard's Astrologer ratings (magic power, army strength and
   spell research scaled to at most 200) and population rating, and records their sum / 7,
   scaled to at most 160, as the turn's score on the Historian graph (scrolling it once full). */
void far Update_Astrologer_And_Historian(void)
{
    int max_magic_power;
    int max_army_strength;
    int max_spell_research;
    int max_population;  /* found but never used */
    int k;
    int scores[6];
    int player;
    int max_score;

    for (player = 0; player < num_players; player++) {
        wizard_records[player].astrologer_magic_power = Magic_Power_Rating(player);
        wizard_records[player].astrologer_army_strength = Army_Strength_Rating(player);
        wizard_records[player].astrologer_spell_research = Spell_Research_Rating(player);
        wizard_records[player].population_rating = Population_Rating(player);
        scores[player] = wizard_records[player].astrologer_magic_power + wizard_records[player].astrologer_army_strength
                       + wizard_records[player].astrologer_spell_research + wizard_records[player].population_rating;
    }
    max_magic_power = 0;
    max_army_strength = 0;
    max_spell_research = 0;
    max_population = 0;
    max_score = 0;
    for (player = 0; player < num_players; player++) {
        if (wizard_records[player].astrologer_magic_power > max_magic_power) {
            max_magic_power = wizard_records[player].astrologer_magic_power;
        }
        if (wizard_records[player].astrologer_army_strength > max_army_strength) {
            max_army_strength = wizard_records[player].astrologer_army_strength;
        }
        if (wizard_records[player].astrologer_spell_research > max_spell_research) {
            max_spell_research = wizard_records[player].astrologer_spell_research;
        }
        if (wizard_records[player].population_rating > max_population) {
            max_population = wizard_records[player].population_rating;
        }
        if (scores[player] > max_score) {
            max_score = scores[player];
        }
    }
    if (max_magic_power > 200) {
        for (player = 0; player < num_players; player++) {
            wizard_records[player].astrologer_magic_power = (long)wizard_records[player].astrologer_magic_power * 200 / max_magic_power;
        }
    }
    if (max_army_strength > 200) {
        for (player = 0; player < num_players; player++) {
            wizard_records[player].astrologer_army_strength = (long)wizard_records[player].astrologer_army_strength * 200 / max_army_strength;
        }
    }
    if (max_spell_research > 200) {
        for (player = 0; player < num_players; player++) {
            wizard_records[player].astrologer_spell_research = (long)wizard_records[player].astrologer_spell_research * 200 / max_spell_research;
        }
    }
    for (player = 0; player < num_players; player++) {
        scores[player] = (long)scores[player] / 7;
    }
    max_score = (long)max_score / 7;
    if (max_score > 160) {
        for (player = 0; player < num_players; player++) {
            scores[player] = (long)scores[player] * 160 / max_score;
        }
    }
    if (game_turn < 0x120) {
        for (player = 0; player < num_players; player++) {
            wizard_records[player].historian[game_turn] = scores[player];
        }
    } else {
        for (player = 0; player < num_players; player++) {
            for (k = 0; k < 0x11F; k++) {
                wizard_records[player].historian[k] = wizard_records[player].historian[k + 1];
            }
            wizard_records[player].historian[0x11F] = scores[player];
        }
    }
}
/* Returns the wizard's Magic Power rating for the Astrologer: power less 10, at least 0. */
int far Magic_Power_Rating(int player)
{
    int rating;

    rating = wizard_records[player].power - 10;
    if (rating < 0) {
        rating = 0;
    }
    return rating;
}
/* Returns the wizard's Army Strength rating for the Astrologer: a fifth of the sum, over
   the wizard's units, of their gold upkeep plus twice their mana upkeep. */
int far Army_Strength_Rating(int player)
{
    long upkeep;
    int unit;

    upkeep = 0;
    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].owner == player) {
            upkeep += Unit_Gold_Upkeep(unit) + Unit_Mana_Upkeep(unit) * 2;
        }
    }
    return upkeep / 5;
}
/* Returns the wizard's Spell Research rating for the Astrologer: an eighth of the sum,
   over the spells known in each realm, of their place in the realm's list (1 to 40). */
int far Spell_Research_Rating(int player)
{
    int spell;
    int realm;
    int sum;

    sum = 0;
    for (realm = 0; realm < 6; realm++) {
        for (spell = 0; spell < 40; spell++) {
            if (wizard_records[player].spell_status[realm][spell] == 2) {
                sum += spell + 1;
            }
        }
    }
    return sum / 8;
}
/* Returns the wizard's population rating: a tenth of the population of the wizard's cities. */
int far Population_Rating(int player)
{
    int city;
    int population;

    population = 0;
    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == player) {
            population += city_list[city].population;
        }
    }
    return population / 10;
}
/* Returns the city's rebels: its population times its unrest percent, less those its
   buildings, spells and garrison calm; also cuts its farmers to fit beside them. */
int far City_Rebels(int city)
{
    int rebels;
    int owner;
    int k;
    int calmed;
    int x;
    int y;
    int unrest;
    int religious;
    int plane;
    int garrison;

    owner = city_list[city].owner;
    x = city_list[city].x;
    y = city_list[city].y;
    plane = city_list[city].plane;
    unrest = tax_rate_unrest[wizard_records[owner].tax_rate]
        + racial_unrest[wizard_records[owner].capital_race][city_list[city].race] * 10;
    if (city_list[city].city_spells[0x07] != 0) {
        unrest += 25;
    }
    rebels = (long)city_list[city].population * unrest / 100;
    calmed = 0;
    if (city_list[city].city_spells[0x03] == 0 || wizard_records[owner].spell_books[4] != 0) {
        /* Shrine, Temple, Parthenon and Cathedral, half again with Infernal or Divine Power */
        religious = 0;
        if (city_list[city].buildings[0x16] == 1 || city_list[city].buildings[0x16] == 0) {
            religious++;
        }
        if (city_list[city].buildings[0x17] == 1 || city_list[city].buildings[0x17] == 0) {
            religious++;
        }
        if (city_list[city].buildings[0x18] == 1 || city_list[city].buildings[0x18] == 0) {
            religious++;
        }
        if (city_list[city].buildings[0x19] == 1 || city_list[city].buildings[0x19] == 0) {
            religious++;
        }
        if (wizard_records[owner].infernal_power != 0 || wizard_records[owner].divine_power != 0) {
            religious += religious / 2;
        }
        calmed += religious;
    }
    if (city_list[city].buildings[0x12] == 1) {     /* Oracle */
        calmed += 2;
    }
    if (city_list[city].buildings[0x0A] == 1) {     /* Animists Guild */
        calmed++;
    }
    /* another wizard's enchantments: a quirk of the original, these set calmed instead of subtracting */
    for (k = 0; k < num_players; k++) {
        if (k != owner && wizard_records[k].enchantments[12] != 0) {
            calmed = -1;
        }
    }
    for (k = 0; k < num_players; k++) {
        if (k != owner && wizard_records[k].enchantments[14] != 0) {
            calmed = -2;
        }
    }
    if (city_list[city].city_spells[0x02] != 0) {
        calmed--;
    }
    if (city_list[city].city_spells[0x05] != 0) {
        calmed -= 2;
    }
    if (city_list[city].city_spells[0x04] != 0) {
        calmed--;
    }
    if (wizard_records[owner].enchantments[18] != 0) {
        calmed++;
    }
    if (city_list[city].city_spells[0x11] != 0) {
        calmed += 2;
    }
    if (calmed < rebels) {
        /* each two of the owner's normal units and heroes (unit types below 0x9A) in the city calm one */
        garrison = 0;
        for (k = 0; k < unit_count; k++) {
            if (unit_list[k].owner == owner && unit_list[k].x == x && unit_list[k].y == y
                && unit_list[k].plane == plane && unit_list[k].unit_type < 0x9A) {
                garrison++;
            }
        }
        calmed += garrison / 2;
    }
    rebels -= calmed;
    if (rebels < 0) {
        rebels = 0;
    }
    if (city_list[city].city_spells[0x10] != 0) {
        rebels = 0;
    }
    if (city_list[city].population < rebels) {
        rebels = city_list[city].population;
    }
    if (city_list[city].farmers + rebels > city_list[city].population) {
        city_list[city].farmers = city_list[city].population - rebels;
    }
    if (city_list[city].farmers < 0) {
        city_list[city].farmers = 0;
    }
    return rebels;
}
/*
 * After Map_EMM_Data, finds the city_list city at (x, y, p), zeroes eleven outputs, sets gold to
 * Square_Gold_Bonus(x, y, p), and over the 5x5 tiles (corners cut, x wrapping at 60, y in 1..39)
 * with square_explored set sums Square_Food_In_Quarters (+2 for square_terrain_specials bit 0x40), Square_Production_Bonus,
 * Square_Unit_Cost_Reduction (capped at 50), Square_Terrain_Special_Gold and Square_Terrain_Special_Power (halved, food with carry, if no city and
 * Far_Test_Bit finds the tile set in plane p of city_area_squares), flags square_terrain_specials
 * bit 0x80, Square_Has_Mithril_Ore and Square_Has_Adamantium_Ore (the latter clearing the former),
 * and flags tiles with square_explored clear; quarters food, or for a city takes FUN_C030B and its
 * building bonuses to production and gold (gold capped at 3 * f_14 before the later bonuses); caps
 * food at 25 and flags any 3x3 tile with square_explored set for which Square_Is_Sailable is
 * nonzero.
 */
void far FUN_C2746(int x, int y, int p, int *food, int *prod, int *gold, int *power, int *r4,
    int *r5, int *r6, int *r7, int *r8, int *r9, int *r10)
{
    int tx;
    int t;
    int rem;
    int v;
    int found;
    int i;
    int city;
    int wx;
    int ty;

    Map_EMM_Data();
    found = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == p) {
            found = 1;
            city = i;
        }
    }
    *food = 0;
    *prod = 0;
    *gold = 0;
    *power = 0;
    *r4 = 0;
    *r5 = 0;
    *r6 = 0;
    *r7 = 0;
    *r8 = 0;
    *r9 = 0;
    *r10 = 0;
    rem = 0;
    *gold = Square_Gold_Bonus(x, y, p);
    for (ty = y - 2; ty < y + 3; ty++) {
        if (ty > 0 && ty < 40) {
            for (tx = x - 2; tx < x + 3; tx++) {
                if ((y - 2 == ty && (x - 2 == tx || x + 2 == tx))
                    || (y + 2 == ty && (x - 2 == tx || x + 2 == tx))) {
                    continue;
                }
                wx = tx;
                if (wx < 0) {
                    wx += 60;
                }
                if (wx >= 60) {
                    wx -= 60;
                }
                if (square_explored[p][ty][wx] != 0) {
                    t = ty * 60 + wx;
                    if (found == 0 && Far_Test_Bit(t, city_area_squares + p * 2400)) {
                        v = Square_Food_In_Quarters(wx, ty, p);
                        if (square_terrain_specials[p][ty][wx] & 0x40) {
                            v += 2;
                        }
                        *food += (v + rem) / 2;
                        rem = (v + rem) % 2;
                        *prod += Square_Production_Bonus(wx, ty, p, 0) / 2;
                        *power += Square_Unit_Cost_Reduction(wx, ty, p, 0, 0) / 2;
                        if (*power > 50) {
                            *power = 50;
                        }
                        *r4 += Square_Terrain_Special_Gold(wx, ty, p, 0, 0) / 2;
                        *r5 += Square_Terrain_Special_Power(wx, ty, p, 0, 0) / 2;
                    } else {
                        *food += Square_Food_In_Quarters(wx, ty, p);
                        if (square_terrain_specials[p][ty][wx] & 0x40) {
                            *food += 2;
                        }
                        *prod += Square_Production_Bonus(wx, ty, p, 0);
                        *power += Square_Unit_Cost_Reduction(wx, ty, p, 0, 0);
                        if (*power > 50) {
                            *power = 50;
                        }
                        *r4 += Square_Terrain_Special_Gold(wx, ty, p, 0, 0);
                        *r5 += Square_Terrain_Special_Power(wx, ty, p, 0, 0);
                    }
                    if (square_terrain_specials[p][ty][wx] & 0x80) {
                        *r6 = 1;
                    }
                    if (Square_Has_Mithril_Ore(wx, ty, p) == 1) {
                        *r7 = 1;
                    }
                    if (Square_Has_Adamantium_Ore(wx, ty, p) == 1) {
                        *r8 = 1;
                        *r7 = 0;
                    }
                } else {
                    *r10 = 1;
                }
            }
        }
    }
    *food = *food / 4;
    if (found == 1) {
        *food = FUN_C030B(city);
        if (city_list[city].buildings[0x1F] == 1 || city_list[city].buildings[0x1F] == 0) {
            *prod += 25;
        }
        if (city_list[city].buildings[0x0F] == 1 || city_list[city].buildings[0x0F] == 0) {
            *prod += 25;
        }
        if (city_list[city].buildings[0x22] == 1 || city_list[city].buildings[0x22] == 0) {
            *prod += 50;
        }
        if (city_list[city].buildings[0x21] == 1 || city_list[city].buildings[0x21] == 0) {
            *prod += 50;
        }
        if ((signed char)city_list[city].city_spells[0x12] > 0) {
            *prod += 100;
        }
        if (city_list[city].race == 11) {
            *gold += 50;
        }
        *gold += Road_Gold_Bonus(city);
        if (city_list[city].population * 3 < *gold) {
            *gold = city_list[city].population * 3;
        }
        if (city_list[city].buildings[0x1C] == 1 || city_list[city].buildings[0x1C] == 0) {
            *gold += 100;
        }
        if (city_list[city].buildings[0x1B] == 1 || city_list[city].buildings[0x1B] == 0) {
            *gold += 50;
        }
        if (city_list[city].buildings[0x1A] == 1 || city_list[city].buildings[0x1A] == 0) {
            *gold += 50;
        }
        if ((signed char)city_list[city].city_spells[0x13] > 0) {
            *gold += 100;
        }
    }
    if (*food > 25) {
        *food = 25;
    }
    for (ty = y - 1; ty < y + 2; ty++) {
        if (ty > 0 && ty < 40) {
            for (tx = x - 1; tx < x + 2; tx++) {
                wx = tx;
                if (wx < 0) {
                    wx += 60;
                }
                if (wx >= 60) {
                    wx -= 60;
                }
                if (square_explored[p][ty][wx] != 0 && Square_Is_Sailable(wx, ty, p) != 0) {
                    *r9 = 1;
                }
            }
        }
    }
}
/*
 * Remakes the bit maps of the squares in some city's area (5 by 5 without the corners, not
 * wrapping east-west) and of those in more than one city's area, which Square_Is_Shared reads.
 */
void far Update_City_Areas(void)
{
    int i;  /* a byte of the bit maps, then a city */
    int dx;
    int plane;
    int dy;
    int city_plane;
    int city_x;
    int city_y;
    int x;
    int y;
    int square;

    Map_EMM_Data();
    /* a plane's 2400 squares take 300 bytes of bits, yet the planes' maps lie 2400 bytes apart */
    for (plane = 0; plane < 2; plane++) {
        for (i = 0; i < 300; i++) {
            (city_area_squares + plane * 2400)[i] = 0;
            (shared_city_area_squares + plane * 2400)[i] = 0;
        }
    }
    for (i = 0; i < city_count; i++) {
        city_x = city_list[i].x;
        city_y = city_list[i].y;
        city_plane = city_list[i].plane;
        for (dy = -2; dy < 3; dy++) {
            y = city_y + dy;
            /* two tests, not one ||: the bytes need them */
            if (y < 0) {
                continue;
            }
            if (y >= 40) {
                continue;
            }
            for (dx = -2; dx < 3; dx++) {
                x = city_x + dx;
                if (x < 0) {
                    continue;
                }
                if (x >= 60) {
                    continue;
                }
                /* not one of the four corners */
                if ((dy != -2 || (dx != -2 && dx != 2))
                    && (dy != 2 || (dx != -2 && dx != 2))) {
                    square = y * 60 + x;
                    if (Far_Test_Bit(square, city_area_squares + city_plane * 2400)) {
                        Far_Set_Bit(square, shared_city_area_squares + city_plane * 2400);
                    }
                    Far_Set_Bit(square, city_area_squares + city_plane * 2400);
                }
            }
        }
    }
}
/* Returns 1 if the square lies in more than one city's area (shared_city_area_squares),
   so that the cities share its food and production; else 0. */
int far Square_Is_Shared(int x, int y, int plane)
{
    int square;

    square = y * 60 + x;
    if (Far_Test_Bit(square, shared_city_area_squares + plane * 2400)) {
        return 1;
    }
    return 0;
}
/*
 * Takes the road off the square of a city that is gone: no road or enchanted road, and movement
 * cost 2 for all but sailing.
 */
void far Remove_Road(int x, int y, int plane)
{
    Map_EMM_Data();
    square_movement_costs[plane][0][y][x] = 2;
    square_movement_costs[plane][1][y][x] = 2;
    square_movement_costs[plane][2][y][x] = 2;
    square_movement_costs[plane][3][y][x] = 2;
    square_movement_costs[plane][4][y][x] = 2;
    /* written out in full: &= compiles differently */
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xF7;   /* no road */
    square_flags[plane][y][x] = square_flags[plane][y][x] & 0xEF;   /* not enchanted */
}
/*
 * After Map_EMM_Data, zeroes 15 ints of out and returns 0 if city_list record i has f_14 zero;
 * else caps f_15 at f_14 and breaks down FUN_C0162's food: out[0] the f_15 farmers' part (times 3
 * if f_0E is 6, else 2, excess over FUN_BFEDE(i) halved), out[1] the extra from byte 0x29 against
 * 2/3 of FUN_BFEDE(i) if byte 0x54 is set, out[4] 1 or 2 if byte 0x3E is 0 or 1, out[6] the byte
 * 0x54 share, out[7] half if byte 0x4A is positive, out[2] 2 and out[3] 3 for bytes 0x3C/0x3D that
 * are 0 or 1, and out[5] City_Wild_Game_Food(i).
 */
int far FUN_C308C(int i, int *out)
{
    int n;
    int k;
    int food;
    int total;

    Map_EMM_Data();
    for (k = 0; k < 15; k++) {
        out[k] = 0;
    }
    if (city_list[i].population == 0) {
        return 0;
    }
    food = FUN_BFEDE(i);
    if (city_list[i].farmers > city_list[i].population) {
        city_list[i].farmers = city_list[i].population;
    }
    n = (city_list[i].race == 6 || city_list[i].buildings[0x0A] == 1 || city_list[i].buildings[0x0A] == 0)
        ? city_list[i].farmers * 3 : city_list[i].farmers * 2;
    if (city_list[i].city_spells[0x11] != 0) {
        food = food * 2 / 3;
    }
    if (n > food) {
        n = food + (n - food) / 2;
    }
    total = n;
    n = (city_list[i].race == 6) ? city_list[i].farmers * 3 : city_list[i].farmers * 2;
    if (n > food) {
        n = food + (n - food) / 2;
    }
    out[0] = n;
    out[1] = total - n;
    if (city_list[i].buildings[0x1F] == 1 || city_list[i].buildings[0x1F] == 0) {
        if (n > food) {
            out[4] = 1;
        } else {
            out[4] = 2;
        }
        n += 2;
    }
    if (city_list[i].city_spells[0x11] != 0) {
        food = FUN_BFEDE(i);
        if (city_list[i].race == 6 || city_list[i].buildings[0x0A] == 1 || city_list[i].buildings[0x0A] == 0) {
            n += city_list[i].farmers * 3;
        } else {
            n = city_list[i].farmers * 2;
        }
        if (n > food) {
            n = food + (n - food) / 2;
        }
        out[6] = n - out[0] - out[1];
    }
    if ((signed char)city_list[i].city_spells[0x07] > 0) {
        out[7] = n / 2;
    }
    if (city_list[i].buildings[0x1D] == 1 || city_list[i].buildings[0x1D] == 0) {
        out[2] = 2;
    }
    if (city_list[i].buildings[0x1E] == 1 || city_list[i].buildings[0x1E] == 0) {
        out[3] = 3;
    }
    out[5] = City_Wild_Game_Food(i);
}
/*
 * Fills the city's gold breakdown rows (15, as the city screen lists them): 0 taxes (doubled for
 * Dwarven), 1 Trade Goods, 2-4 Silver Ore, Gold Ore and Gems, 5 Miners Guild, 6 roads, river and
 * shore (+50% Nomad), 7 Marketplace, 8 Bank, 9 Merchants Guild, 10 Prosperity. Returns 0 for an
 * outpost, else no value.
 */
int far City_Gold_Breakdown(int city, int *gold)
{
    int idx;            /* a row, then one of the squares */
    int num_squares;
    int total;
    int owner;
    int plane;
    int miners_guild;
    int dwarven;
    int bonus_percent;
    int sum;
    int square_x[25];
    int square_y[25];

    Map_EMM_Data();
    for (idx = 0; idx < 15; idx++) {
        gold[idx] = 0;
    }
    if (city_list[city].population == 0) {
        return 0;
    }
    owner = city_list[city].owner;
    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
    /* a neutral city pays 1 gold per townsfolk that is not a rebel, else the owner's tax rate */
    if (owner == 5) {
        total = city_list[city].population - City_Rebels(city);
    } else {
        total = (city_list[city].population - City_Rebels(city)) * wizard_records[owner].tax_rate / 2;
    }
    gold[0] = total;
    if (city_list[city].race == 4) {    /* Dwarven */
        dwarven = 1;
    } else {
        dwarven = 0;
    }
    sum = 0;
    for (idx = 0; idx < num_squares; idx++) {
        sum += Square_Silver_Ore_Gold(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    gold[2] = sum;
    sum = 0;
    for (idx = 0; idx < num_squares; idx++) {
        sum += Square_Gold_Ore_Gold(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    gold[3] = sum;
    sum = 0;
    for (idx = 0; idx < num_squares; idx++) {
        sum += Square_Gems_Gold(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    gold[4] = sum;
    /* a building counts if built (1) or replaced by a better one (0) */
    if (city_list[city].buildings[0x22] == 1 || city_list[city].buildings[0x22] == 0) {
        miners_guild = 1;
    } else {
        miners_guild = 0;
    }
    if (miners_guild == 1) {
        gold[5] = (gold[2] + gold[3] + gold[4]) / 2;
    }
    for (idx = 0; idx < num_squares; idx++) {
        total += Square_Silver_Ore_Gold(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
        total += Square_Gold_Ore_Gold(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
        total += Square_Gems_Gold(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
    }
    if (city_list[city].race == 4) {
        gold[0] += gold[0];
    }
    bonus_percent = Road_Gold_Bonus(city) + Square_Gold_Bonus(city_list[city].x, city_list[city].y, city_list[city].plane);
    if (city_list[city].race == 11) {   /* Nomad */
        bonus_percent += 50;
    }
    if (city_list[city].population * 3 < bonus_percent) {
        bonus_percent = city_list[city].population * 3;
    }
    gold[6] = (long)total * bonus_percent / 100;
    bonus_percent = 0;
    if (city_list[city].buildings[0x1A] == 1 || city_list[city].buildings[0x1A] == 0) {
        gold[7] = (long)total * 50 / 100;   /* Marketplace */
    }
    if (city_list[city].buildings[0x1B] == 1 || city_list[city].buildings[0x1B] == 0) {
        gold[8] = (long)total * 50 / 100;   /* Bank */
    }
    if (city_list[city].buildings[0x1C] == 1 || city_list[city].buildings[0x1C] == 0) {
        gold[9] = gold[0];                  /* Merchants Guild */
    }
    if ((signed char)city_list[city].city_spells[0x13] > 0) {   /* Prosperity */
        gold[10] = gold[0] + gold[2] + gold[3] + gold[4] + gold[5];
        if (city_list[city].race == 4) {
            gold[10] += gold[0];
        }
    }
    if (city_list[city].producing == 1) {   /* Trade Goods: half the production */
        total += city_list[city].production / 2;
        gold[1] = city_list[city].production / 2;
    }
}
/*
 * Fills the city's production breakdown rows (15, as the city screen lists them): 0 workers (3 each
 * for Dwarven and Klackon, else 2), 1 farmers (half each), 2 terrain, 3 Sawmill, 4 Foresters Guild,
 * 5 Miners Guild, 6 Mechanicians Guild, 7 Gaia's Blessing, 8 Inspirations, 9 Cursed Lands (a
 * loss). Returns the terrain and Inspirations bonus to the townsfolk's production (which no caller
 * uses), 0 for an outpost.
 */
int far City_Production_Breakdown(int city, int *production)
{
    int num_squares;
    int bonus_percent;
    int idx;            /* a row, then one of the squares */
    int workers;
    int total;
    int owner;
    int plane;
    int gaias_blessing;
    int per_two_workers;
    int blessed_percent;
    int square_x[25];
    int square_y[25];

    Map_EMM_Data();
    for (idx = 0; idx < 15; idx++) {
        production[idx] = 0;
    }
    if (city_list[city].population == 0) {
        return 0;
    }
    owner = city_list[city].owner;
    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
    if (city_list[city].farmers > city_list[city].population) {
        city_list[city].farmers = city_list[city].population;
    }
    workers = city_list[city].population - city_list[city].farmers - City_Rebels(city);
    if (city_list[city].race == 4 || city_list[city].race == 9) {   /* Dwarven, Klackon */
        per_two_workers = 6;
    } else {
        per_two_workers = 4;
    }
    total = (workers * per_two_workers + city_list[city].farmers + 1) / 2;
    production[0] = workers * per_two_workers / 2;
    production[1] = total - production[0];
    gaias_blessing = 0;
    bonus_percent = 0;
    for (idx = 0; idx < num_squares; idx++) {
        bonus_percent += Square_Production_Bonus(square_x[idx], square_y[idx], plane, gaias_blessing);
    }
    production[2] = (long)total * bonus_percent / 100;
    if ((signed char)city_list[city].city_spells[0x11] > 0) {   /* Gaia's Blessing */
        gaias_blessing = 1;
    } else {
        gaias_blessing = 0;
    }
    blessed_percent = 0;
    for (idx = 0; idx < num_squares; idx++) {
        blessed_percent += Square_Production_Bonus(square_x[idx], square_y[idx], plane, gaias_blessing);
    }
    production[7] = (long)total * blessed_percent / 100 - production[2];
    /* a building counts if built (1) or replaced by a better one (0) */
    if (city_list[city].buildings[0x1F] == 1 || city_list[city].buildings[0x1F] == 0) {
        production[4] = (long)total * 25 / 100;     /* Foresters Guild */
    }
    if (city_list[city].buildings[0x0F] == 1 || city_list[city].buildings[0x0F] == 0) {
        production[3] = (long)total * 25 / 100;     /* Sawmill */
    }
    if (city_list[city].buildings[0x22] == 1 || city_list[city].buildings[0x22] == 0) {
        production[5] = (long)total * 50 / 100;     /* Miners Guild */
    }
    if (city_list[city].buildings[0x21] == 1 || city_list[city].buildings[0x21] == 0) {
        production[6] = (long)total * 50 / 100;     /* Mechanicians Guild */
    }
    if ((signed char)city_list[city].city_spells[0x12] > 0) {   /* Inspirations */
        bonus_percent += 100;
        production[8] = production[0] + production[1];
    }
    total = (long)total * bonus_percent / 100;
    if ((signed char)city_list[city].city_spells[0x04] > 0) {   /* Cursed Lands */
        production[9] = (production[0] + production[1] + production[2] + production[3] + production[4]
                         + production[5] + production[6] + production[7] + production[8]) / 2;
    }
    return total;
}
/*
 * Fills the city's research breakdown rows (15, as the city screen lists them): 2 for a Library,
 * 3 a Sages Guild, 5 a University, 8 a Wizards Guild. Returns 0 for an outpost or a neutral city,
 * else no value.
 */
int far City_Research_Breakdown(int city, int *research)
{
    int row;
    int owner;

    Map_EMM_Data();
    for (row = 0; row < 15; row++) {
        research[row] = 0;
    }
    owner = city_list[city].owner;
    if (city_list[city].population == 0 || owner == 5) {
        return 0;
    }
    /* a building counts if built (1) or replaced by a better one (0) */
    if (city_list[city].buildings[0x10] == 1 || city_list[city].buildings[0x10] == 0) {
        research[0] = 2;    /* Library */
    }
    if (city_list[city].buildings[0x11] == 1 || city_list[city].buildings[0x11] == 0) {
        research[1] = 3;    /* Sages Guild */
    }
    if (city_list[city].buildings[0x14] == 1 || city_list[city].buildings[0x14] == 0) {
        research[2] = 5;    /* University */
    }
    if (city_list[city].buildings[0x15] == 1 || city_list[city].buildings[0x15] == 0) {
        research[3] = 8;    /* Wizards Guild */
    }
}
/*
 * Fills the city's power breakdown rows (15, as the city screen lists them): 0 the fortress (its
 * spell books, +5 on Myrror), 1 race, 2-5 Shrine, Temple, Parthenon and Cathedral (+50% for Divine
 * or Infernal Power), 6 Alchemists Guild, 7 Wizards Guild, 8-11 Mithril Ore, Adamantium Ore, Quork
 * and Crysx Crystals, 12 Miners Guild, 13 Dark Rituals, 14 Evil Presence (a loss); the religious
 * rows are halved or doubled under a Good or Bad Moon. Returns 0 under Mana Short, for an outpost
 * or a neutral city, else no value.
 */
int far City_Power_Breakdown(int city, int *power)
{
    int idx;            /* a row, then one of the squares */
    int owner;
    int amount;         /* the race's power, then the terrain specials' with a Miners Guild */
    int religious_percent;  /* 100, or 150 with Divine or Infernal Power */
    int religious;
    int num_squares;
    int plane;
    int dwarven;
    int miners_guild;
    int without_guild;
    int spell_books;
    int square_x[25];
    int square_y[25];

    Map_EMM_Data();
    for (idx = 0; idx < 15; idx++) {
        power[idx] = 0;
    }
    owner = city_list[city].owner;
    if (random_events->mana_short_status == 2) {
        return 0;
    }
    if (city_list[city].population == 0 || owner == 5) {
        return 0;
    }
    religious = 0;
    religious_percent = 100;
    if (wizard_records[owner].divine_power != 0 || wizard_records[owner].infernal_power != 0) {
        religious_percent = 150;
    }
    /* a building counts if built (1) or replaced by a better one (0) */
    if (city_list[city].buildings[0x16] == 1 || city_list[city].buildings[0x16] == 0) {
        power[2] = 1;       /* Shrine */
        religious++;
    }
    if (city_list[city].buildings[0x17] == 1 || city_list[city].buildings[0x17] == 0) {
        power[3] = religious_percent * 2 / 100;     /* Temple */
        religious += 2;
    }
    if (city_list[city].buildings[0x18] == 1 || city_list[city].buildings[0x18] == 0) {
        power[4] = religious_percent * 3 / 100;     /* Parthenon */
        religious += 3;
    }
    if (city_list[city].buildings[0x19] == 1 || city_list[city].buildings[0x19] == 0) {
        power[5] = religious_percent * 4 / 100;     /* Cathedral */
        religious += 4;
    }
    religious = religious * religious_percent / 100;
    if (city_list[city].city_spells[2] != 0) {  /* Dark Rituals */
        power[13] = religious;
        religious *= 2;
    }
    /* spell books 3 and 4 are Life and Death */
    if ((wizard_records[owner].spell_books[4] != 0 && random_events->good_moon_status == 2)
        || (wizard_records[owner].spell_books[3] != 0 && random_events->bad_moon_status == 2)) {
        power[2] = (power[2] + 1) / 2;
        power[3] = (power[3] + 1) / 2;
        power[4] = (power[4] + 1) / 2;
        power[5] = (power[5] + 1) / 2;
        power[13] = (power[13] + 1) / 2;
    }
    if ((wizard_records[owner].spell_books[3] != 0 && random_events->good_moon_status == 2)
        || (wizard_records[owner].spell_books[4] != 0 && random_events->bad_moon_status == 2)) {
        power[2] += power[2];
        power[3] += power[3];
        power[4] += power[4];
        power[5] += power[5];
        power[13] += power[13];
    }
    /* Evil Presence takes the religious power of a wizard with Death books */
    if (city_list[city].city_spells[3] != 0 && wizard_records[owner].spell_books[4] != 0) {
        power[14] = power[2] + power[3] + power[4] + power[5] + power[13];
    }
    if (city_list[city].buildings[0x13] == 1 || city_list[city].buildings[0x13] == 0) {
        power[6] = 3;       /* Alchemists Guild */
    }
    if (city_list[city].buildings[0x15] == 1 || city_list[city].buildings[0x15] == 0) {
        power[7] = 3;       /* Wizards Guild */
    }
    plane = city_list[city].plane;
    amount = 0;
    if (city_list[city].race == 2) {    /* Dark Elf */
        amount += city_list[city].population;
    }
    if (city_list[city].race == 7 || city_list[city].race == 1 || city_list[city].race == 3) {
        amount += city_list[city].population / 2;   /* High Elf, Beastmen, Draconian */
    }
    power[1] = amount;
    if (wizard_fortresses[owner].x == city_list[city].x && wizard_fortresses[owner].y == city_list[city].y
        && wizard_fortresses[owner].plane == plane) {
        spell_books = wizard_records[owner].spell_books[0] + wizard_records[owner].spell_books[1]
            + wizard_records[owner].spell_books[2] + wizard_records[owner].spell_books[3]
            + wizard_records[owner].spell_books[4];
        power[0] = (plane == 0) ? spell_books : spell_books + 5;
    }
    if (city_list[city].race == 4) {    /* Dwarven */
        dwarven = 1;
    } else {
        dwarven = 0;
    }
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
    for (idx = 0; idx < num_squares; idx++) {
        power[8] += Square_Mithril_Ore_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
        power[9] += Square_Adamantium_Ore_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
        power[10] += Square_Quork_Crystals_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
        power[11] += Square_Crysx_Crystals_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    without_guild = 0;
    for (idx = 0; idx < num_squares; idx++) {
        without_guild += Square_Terrain_Special_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    if (city_list[city].buildings[0x22] == 1 || city_list[city].buildings[0x22] == 0) {
        miners_guild = 1;
    } else {
        miners_guild = 0;
    }
    amount = 0;
    for (idx = 0; idx < num_squares; idx++) {
        amount += Square_Terrain_Special_Power(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
    }
    power[12] = amount - without_guild;
}

