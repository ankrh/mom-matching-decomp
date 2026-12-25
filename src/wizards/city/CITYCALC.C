/*
 * What a city yields: food, production, gold, research, power, growth, population limit and unrest,
 * and the breakdown of each; the survey of a city site; roads under cities; the Astrologer's ratings
 * of the wizards; and the mercenaries a wizard is offered.
 */
#include "GLOBALS.H"
int tax_rate_unrest[6] = {0, 10, 20, 30, 45, 60}; /* unrest percent, indexed by tax_rate */

/*
 * Puts a plain road on the square (a new city's, or one Engineers finish): movement cost 1 for all
 * but sailing; on Myrror every road is enchanted, so Enchant_Road_Square enchants it at once.
 */
void far Build_Road(int x, int y, int plane)
{
    Map_EMM_Data();
    square_movement_costs[plane][MOVE_COST_CAVALRY][y][x] = 1;
    square_movement_costs[plane][MOVE_COST_WALKING][y][x] = 1;
    square_movement_costs[plane][MOVE_COST_FORESTER][y][x] = 1;
    square_movement_costs[plane][MOVE_COST_MOUNTAINEER][y][x] = 1;
    square_movement_costs[plane][MOVE_COST_SWIMMING][y][x] = 1;
    square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ROAD;
    square_flags[plane][y][x] = square_flags[plane][y][x] & ~SQUARE_ENCHANTED_ROAD;
    if (plane == PLANE_MYRROR) {
        Enchant_Road_Square(x, y, plane);
    }
}

/* Enchant Road on one square: a road there becomes an enchanted road, costing no movement. */
void far Enchant_Road_Square(int x, int y, int plane)
{
    Map_EMM_Data();
    if (square_flags[plane][y][x] & SQUARE_ROAD) {
        square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ENCHANTED_ROAD;
        square_movement_costs[plane][MOVE_COST_CAVALRY][y][x] = 0;
        square_movement_costs[plane][MOVE_COST_WALKING][y][x] = 0;
        square_movement_costs[plane][MOVE_COST_FORESTER][y][x] = 0;
        square_movement_costs[plane][MOVE_COST_MOUNTAINEER][y][x] = 0;
        square_movement_costs[plane][MOVE_COST_SWIMMING][y][x] = 0;
    }
}

/* Does nothing: an empty stub, called for each square near the human player's
   cities (Explore_Hook_Near_Human_Cities) and each square Earth Lore explores. */
void far Empty_Square_Explored_Hook(int unused_x, int unused_y, int unused_plane)
{
}

/* Calls Empty_Square_Explored_Hook on each square within 2 of each of the human player's cities. */
void far Explore_Hook_Near_Human_Cities(void)
{
    int city;
    int wx;
    int x, y, plane;
    int tx, ty;
    int radius;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner != PLAYER_HUMAN) {
            continue;
        }
        x = city_list[city].x;
        y = city_list[city].y;
        plane = city_list[city].plane;
        /* An empty size test: the radius may once have grown with size. */
        if (city_list[city].population >= 8) {
        } else {
        }
        radius = 2;
        for (ty = y - radius; ty < y + radius + 1; ty++) {
            if (ty >= 0 && ty < MAP_HEIGHT) {
                for (tx = x - radius; tx < x + radius + 1; tx++) {
                    wx = tx;
                    if (wx < 0) {
                        wx += MAP_WIDTH;
                    }
                    if (wx >= MAP_WIDTH) {
                        wx -= MAP_WIDTH;
                    }
                    Empty_Square_Explored_Hook(wx, ty, plane);
                }
            }
        }
    }
}

/* Returns an outpost's population_tens: the houses its outpost screen draws full, of the 10 at
   which it grows into a hamlet. */
int far Outpost_Population(int city)
{
    return city_list[city].population_tens;
}

/* Returns the food the terrain of the city's uncorrupted squares gives, half again under
   Gaia's Blessing: the base of its maximum population, beyond which farmers' food is halved. */
int far City_Terrain_Food(int city)
{
    int num_squares;
    int plane;
    int xs[MAX_AREA_SQUARES];
    int ys[MAX_AREA_SQUARES];
    int k;
    int quarters;

    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
    quarters = 0;
    for (k = 0; k < num_squares; k++) {
        quarters += Square_Food_In_Quarters(xs[k], ys[k], plane);
    }
    if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] > 0) {
        quarters = quarters * 3 / 2;
    }
    return quarters / 4;
}

/* Returns the food the city gets from Wild Game on its uncorrupted squares: 2 for each,
   1 for one shared with another city's area. */
int far City_Wild_Game_Food(int city)
{
    int num_squares;
    int plane;
    int square;
    int xs[MAX_AREA_SQUARES];
    int ys[MAX_AREA_SQUARES];
    int k;
    int food;

    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
    food = 0;
    for (k = 0; k < num_squares; k++) {
        if (square_terrain_specials[plane][ys[k]][xs[k]] & SPECIAL_WILD_GAME) {
            square = ys[k] * MAP_WIDTH + xs[k];
            if (Far_Test_Bit(square, shared_city_area_squares + plane * (MAP_WIDTH * MAP_HEIGHT))) {
                food++;
            } else {
                food += 2;
            }
        }
    }
    return food;
}

/* Stores in xs/ys the squares of the city area around (x, y) on the plane (within 2,
   corners cut, so at most 21) that have no Corruption, and returns their count. */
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
        if (ty >= 0 && ty < MAP_HEIGHT) {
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
                    wx += MAP_WIDTH;
                }
                if (wx >= MAP_WIDTH) {
                    wx -= MAP_WIDTH;
                }
                if ((flags_row[wx] & SQUARE_CORRUPTION) == 0) {
                    xs[count] = wx;
                    ys[count] = ty;
                    count++;
                }
            }
        }
    }
    return count;
}

/* Returns the city's food per turn: its farmers' (3 each for Halflings or with an Animists
   Guild, else 2), Foresters Guild, Famine, Granary, Farmers Market and Wild Game; 0 for an outpost. */
int far City_Food(int city)
{
    int terrain_food;
    int food;

    if (city_list[city].population == 0) {
        return 0;
    }
    terrain_food = City_Terrain_Food(city);
    if (city_list[city].farmers > city_list[city].population) {
        city_list[city].farmers = city_list[city].population;
    }
    food = (city_list[city].race == RACE_HALFLING
        || city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == REPLACED)
        ? city_list[city].farmers * 3 : city_list[city].farmers * 2;   /* Halfling, Animists Guild */
    if (city_list[city].buildings[BUILDING_FORESTERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
        food += 2;
    }
    if (city_list[city].city_spells[CITY_SPELL_FAMINE] > 0) {
        food /= 2;
    }
    if (food > terrain_food) {
        food = terrain_food + (food - terrain_food) / 2;
    }
    if (city_list[city].buildings[BUILDING_GRANARY] == BUILT
        || city_list[city].buildings[BUILDING_GRANARY] == REPLACED) {
        food += 2;
    }
    if (city_list[city].buildings[BUILDING_FARMERS_MARKET] == BUILT
        || city_list[city].buildings[BUILDING_FARMERS_MARKET] == REPLACED) {
        food += 3;
    }
    food += City_Wild_Game_Food(city);
    return food;
}

/* Returns the city's maximum population, in thousands: its terrain's food (halved by Famine)
   plus its Granary, Farmers Market and Wild Game. */
int far City_Maximum_Population(int city)
{
    int max_population;

    max_population = City_Terrain_Food(city);
    if (city_list[city].city_spells[CITY_SPELL_FAMINE] > 0) {
        max_population /= 2;
    }
    if (city_list[city].buildings[BUILDING_GRANARY] == BUILT
        || city_list[city].buildings[BUILDING_GRANARY] == REPLACED) {
        max_population += 2;
    }
    if (city_list[city].buildings[BUILDING_FARMERS_MARKET] == BUILT
        || city_list[city].buildings[BUILDING_FARMERS_MARKET] == REPLACED) {
        max_population += 3;
    }
    max_population += City_Wild_Game_Food(city);
    return max_population;
}

/* Returns the city's production per turn: 2 per worker (3 for Dwarven and Klackon) and a half per
   farmer, raised by its squares, buildings and Inspirations, halved by Cursed Lands; 0 for an outpost. */
int far City_Production(int city)
{
    int num_squares;
    int k;
    int workers;
    int production;
    int unused_owner;
    int plane;
    int gaias_blessing;
    int half_points_per_worker;
    int xs[MAX_AREA_SQUARES];
    int ys[MAX_AREA_SQUARES];
    int percent;

    if (city_list[city].population == 0) {
        return 0;
    }
    unused_owner = city_list[city].owner;
    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
    if (city_list[city].farmers > city_list[city].population) {
        city_list[city].farmers = city_list[city].population;
    }
    workers = city_list[city].population - city_list[city].farmers - City_Rebels(city);
    if (city_list[city].race == RACE_DWARVEN || city_list[city].race == RACE_KLACKON) {
        half_points_per_worker = 6;
    } else {
        half_points_per_worker = 4;
    }
    production = (workers * half_points_per_worker + city_list[city].farmers + 1) / 2;
    if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] > 0) {
        gaias_blessing = 1;
    } else {
        gaias_blessing = 0;
    }
    percent = 100;
    for (k = 0; k < num_squares; k++) {
        percent += Square_Production_Bonus(xs[k], ys[k], plane, gaias_blessing);
    }
    if (city_list[city].buildings[BUILDING_FORESTERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
        percent += 25;
    }
    if (city_list[city].buildings[BUILDING_SAWMILL] == BUILT
        || city_list[city].buildings[BUILDING_SAWMILL] == REPLACED) {
        percent += 25;
    }
    if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
        percent += 50;
    }
    if (city_list[city].buildings[BUILDING_MECHANICIANS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MECHANICIANS_GUILD] == REPLACED) {
        percent += 50;
    }
    if (city_list[city].city_spells[CITY_SPELL_INSPIRATIONS] > 0) {
        percent += 100;
    }
    production = (long)production * percent / 100;
    if (city_list[city].city_spells[CITY_SPELL_CURSED_LANDS] > 0) {
        production = (production + 1) / 2;
    }
    return production;
}

/* Returns the city's gold per turn, at most 255: tax on its non-rebels and its terrain specials,
   raised by its site, roads, race, buildings and Prosperity, plus half its production in Trade Goods. */
int far City_Gold(int city)
{
    int gold;
    int num_squares;
    int k;
    int owner;
    int plane;
    int miners_guild;
    int dwarven;
    int percent;
    int xs[MAX_AREA_SQUARES];
    int ys[MAX_AREA_SQUARES];

    if (city_list[city].population == 0) {
        return 0;
    }
    owner = city_list[city].owner;
    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
    percent = Road_Gold_Bonus(city) + Square_Gold_Bonus(city_list[city].x, city_list[city].y, city_list[city].plane);
    if (city_list[city].race == RACE_NOMAD) {
        percent += 50;
    }
    if (city_list[city].population * 3 < percent) {
        percent = city_list[city].population * 3;
    }
    if (city_list[city].buildings[BUILDING_MERCHANTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MERCHANTS_GUILD] == REPLACED) {
        percent += 100;
    }
    if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
        miners_guild = 1;
    } else {
        miners_guild = 0;
    }
    if (city_list[city].buildings[BUILDING_BANK] == BUILT || city_list[city].buildings[BUILDING_BANK] == REPLACED) {
        percent += 50;
    }
    if (city_list[city].buildings[BUILDING_MARKETPLACE] == BUILT
        || city_list[city].buildings[BUILDING_MARKETPLACE] == REPLACED) {
        percent += 50;
    }
    if (city_list[city].city_spells[CITY_SPELL_PROSPERITY] > 0) {
        percent += 100;
    }
    if (owner == PLAYER_NEUTRAL) {
        gold = city_list[city].population - City_Rebels(city);
    } else {
        gold = (city_list[city].population - City_Rebels(city)) * wizard_records[owner].tax_rate / 2;
    }
    if (city_list[city].race == RACE_DWARVEN) {
        gold += gold;
        dwarven = 1;
    } else {
        dwarven = 0;
    }
    for (k = 0; k < num_squares; k++) {
        gold += Square_Terrain_Special_Gold(xs[k], ys[k], plane, miners_guild, dwarven);
    }
    gold = gold * (percent + 100L) / 100;
    if (city_list[city].producing == BUILDING_TRADE_GOODS) {
        gold += city_list[city].production / 2;
    }
    if (gold > 255) {
        gold = 255;
    }
    return gold;
}

/* Returns the city's research per turn from its Library, Sages Guild, University and
   Wizards Guild; 0 for an outpost or a neutral city. */
int far City_Research(int city)
{
    int owner;
    int research;

    owner = city_list[city].owner;
    if (city_list[city].population == 0 || owner == PLAYER_NEUTRAL) {
        return 0;
    }
    research = 0;
    if (city_list[city].buildings[BUILDING_LIBRARY] == BUILT
        || city_list[city].buildings[BUILDING_LIBRARY] == REPLACED) {
        research += 2;
    }
    if (city_list[city].buildings[BUILDING_SAGES_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_SAGES_GUILD] == REPLACED) {
        research += 3;
    }
    if (city_list[city].buildings[BUILDING_UNIVERSITY] == BUILT
        || city_list[city].buildings[BUILDING_UNIVERSITY] == REPLACED) {
        research += 5;
    }
    if (city_list[city].buildings[BUILDING_WIZARDS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_WIZARDS_GUILD] == REPLACED) {
        research += 8;
    }
    return research;
}

/* Returns the city's magic power per turn from its religious buildings, guilds, race, fortress,
   terrain specials and Good or Bad Moon; 0 for an outpost, a neutral city or in a Mana Short. */
int far City_Power(int city)
{
    int k;
    int owner;
    int percent;
    int religious;
    int num_squares;
    int plane;
    int dwarven;
    int miners_guild;
    int num_spell_books;
    int xs[MAX_AREA_SQUARES];
    int ys[MAX_AREA_SQUARES];
    int power;

    owner = city_list[city].owner;
    if (random_events->mana_short_status == EVENT_STATUS_LASTING) {
        return 0;
    }
    if (city_list[city].population == 0 || owner == PLAYER_NEUTRAL) {
        return 0;
    }
    religious = 0;
    percent = 100;
    if (wizard_records[owner].divine_power != 0 || wizard_records[owner].infernal_power != 0) {
        percent = 150;
    }
    if (city_list[city].city_spells[CITY_SPELL_DARK_RITUALS] != 0) {
        percent *= 2;
    }
    if (city_list[city].buildings[BUILDING_SHRINE] == BUILT || city_list[city].buildings[BUILDING_SHRINE] == REPLACED) {
        religious++;
    }
    if (city_list[city].buildings[BUILDING_TEMPLE] == BUILT || city_list[city].buildings[BUILDING_TEMPLE] == REPLACED) {
        religious += 2;
    }
    if (city_list[city].buildings[BUILDING_PARTHENON] == BUILT
        || city_list[city].buildings[BUILDING_PARTHENON] == REPLACED) {
        religious += 3;
    }
    if (city_list[city].buildings[BUILDING_CATHEDRAL] == BUILT
        || city_list[city].buildings[BUILDING_CATHEDRAL] == REPLACED) {
        religious += 4;
    }
    /* BUG: Evil Presence takes none of the city's power from its Shrine, Temple, Parthenon and
       Cathedral, though the spell is meant to unless the owner has Death spell books, as
       City_Rebels takes their calming away and City_Power_Breakdown shows a loss. City_Power never
       looks at city_spells[CITY_SPELL_EVIL_PRESENCE]; percent was meant to be 0 under it for an owner without
       spell_books[REALM_DEATH]. */
    religious = religious * percent / 100;
    power = religious;
    if (city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == REPLACED) {
        power += 3;
    }
    if (city_list[city].buildings[BUILDING_WIZARDS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_WIZARDS_GUILD] == REPLACED) {
        power -= 3;
    }
    plane = city_list[city].plane;
    if (city_list[city].race == RACE_DARK_ELF) {
        power += city_list[city].population;
    }
    if (city_list[city].race == RACE_HIGH_ELF || city_list[city].race == RACE_BEASTMEN
        || city_list[city].race == RACE_DRACONIAN) {
        power += city_list[city].population / 2;
    }
    if (wizard_fortresses[owner].x == city_list[city].x && wizard_fortresses[owner].y == city_list[city].y
        && wizard_fortresses[owner].plane == plane) {
        num_spell_books = wizard_records[owner].spell_books[REALM_NATURE]
            + wizard_records[owner].spell_books[REALM_SORCERY]
            + wizard_records[owner].spell_books[REALM_CHAOS]
            + wizard_records[owner].spell_books[REALM_LIFE] + wizard_records[owner].spell_books[REALM_DEATH];
        if (plane == PLANE_ARCANUS) {
            power += num_spell_books;
        } else {
            power += num_spell_books + 5;
        }
    }
    if (city_list[city].race == RACE_DWARVEN) {
        dwarven = 1;
    } else {
        dwarven = 0;
    }
    if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
        miners_guild = 1;
    } else {
        miners_guild = 0;
    }
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
    for (k = 0; k < num_squares; k++) {
        power += Square_Terrain_Special_Power(xs[k], ys[k], plane, miners_guild, dwarven);
    }
    if (wizard_records[owner].spell_books[REALM_DEATH] != 0
        && random_events->good_moon_status == EVENT_STATUS_LASTING) {
        power -= religious / 2;
    }
    if (wizard_records[owner].spell_books[REALM_LIFE] != 0 && random_events->bad_moon_status == EVENT_STATUS_LASTING) {
        power -= religious / 2;
    }
    if (power < 0) {
        power = 0;
    }
    if (wizard_records[owner].spell_books[REALM_LIFE] != 0 && random_events->good_moon_status == EVENT_STATUS_LASTING) {
        power += religious;
    }
    if (wizard_records[owner].spell_books[REALM_DEATH] != 0 && random_events->bad_moon_status == EVENT_STATUS_LASTING) {
        power += religious;
    }
    return power;
}

/* Returns the city's population growth this turn in tens of people, from its room below its
   maximum population, race, buildings, spells and Housing; negative when it lacks food.
   Changed in CP 1.60 (IW005): a neutral city grows to at most 4 on Easy, 6 on Normal, 8 on Hard, 10
   on Extreme and 12 on Impossible.
   Changed in CP 1.60 (W512FEAT): a city at its maximum population that is building Housing switches
   to Trade Goods. */
int far City_Population_Growth(int city)
{
    int percent;
    int max_population;
    int growth;

    if (city_list[city].population == 0) {
        return 0;
    }
    max_population = City_Maximum_Population(city);
    /* BUG: a city at its maximum population never shrinks for lack of food, as a smaller city
       would. City_Population_Growth returns 0 when population equals max_population, before
       city_list[city].food is looked at. Fixed in CP 1.60 (W220FIX). */
    if (city_list[city].population == max_population) {
        return 0;
    }
    if (max_population == 0) {
        return -city_list[city].population;
    }
    if (city_list[city].food < city_list[city].population) {
        growth = (city_list[city].food - city_list[city].population) * 5;
        return growth;
    }
    growth = (max_population - city_list[city].population + 1) / 2 + race_types[city_list[city].race].population_growth;
    if (city_list[city].buildings[BUILDING_GRANARY] == BUILT
        || city_list[city].buildings[BUILDING_GRANARY] == REPLACED) {
        growth += 2;
    }
    if (city_list[city].buildings[BUILDING_FARMERS_MARKET] == BUILT
        || city_list[city].buildings[BUILDING_FARMERS_MARKET] == REPLACED) {
        growth += 3;
    }
    if (city_list[city].population >= MAX_CITY_POPULATION) {
        return 0;
    }
    if (city_list[city].city_spells[CITY_SPELL_STREAM_OF_LIFE] > 0) {
        growth *= 2;
    }
    if (random_events->population_boom_status != EVENT_STATUS_NONE && random_events->population_boom_city == city) {
        growth *= 2;
    }
    percent = 0;
    if (city_list[city].city_spells[CITY_SPELL_DARK_RITUALS] > 0) {
        percent -= 25;
    }
    /* Housing: the workers' share, more with Sawmill and Builders Hall */
    if (city_list[city].producing == BUILDING_HOUSING) {
        if (city_list[city].population == 1) {
            percent += 50;
        } else {
            percent += (city_list[city].population - City_Rebels(city) - city_list[city].farmers) * 100
                / city_list[city].population;
        }
        if (city_list[city].buildings[BUILDING_SAWMILL] == BUILT
            || city_list[city].buildings[BUILDING_SAWMILL] == REPLACED) {
            percent += 10;
        }
        if (city_list[city].buildings[BUILDING_BUILDERS_HALL] == BUILT
            || city_list[city].buildings[BUILDING_BUILDERS_HALL] == REPLACED) {
            percent += 15;
        }
        if (city_list[city].population >= MAX_CITY_POPULATION) {
            return 0;
        }
    }
    growth = (long)growth * (percent + 100) / 100;
    if (city_list[city].owner == PLAYER_NEUTRAL) {
        /* a neutral city grows at half speed, and not beyond 2 per difficulty level */
        growth /= 2;
        if (city_list[city].population >= (game_difficulty + 1) * 2) {
            growth = 0;
        }
    } else if (city_list[city].owner != PLAYER_HUMAN) {
        growth = (long)growth * ai_difficulty_percent[game_difficulty][AI_PERCENT_POPULATION_GROWTH] / 100;
    }
    if (growth <= 0) {
        growth = 0;
    }
    return growth;
}

/* Returns the production cost of what the city is producing; a unit's is cut by the city's Iron Ore
   and Coal to no less than half, except for transports and units with Purify, Fire Ball or Doombolt Spell. */
int far City_Production_Cost(int city)
{
    int cost;
    int num_squares;
    int plane;
    int reducible;
    int dwarven;
    int k;
    int percent;
    int miners_guild;
    int xs[MAX_AREA_SQUARES];
    int ys[MAX_AREA_SQUARES];
    int producing;

    Map_EMM_Data();
    producing = city_list[city].producing;
    if (city_list[city].race == RACE_DWARVEN) {
        dwarven = 1;
    } else {
        dwarven = 0;
    }
    if (producing < PRODUCING_UNIT) {
        cost = building_data[producing].cost;
    } else {
        cost = unit_types[producing - PRODUCING_UNIT].cost;
        plane = city_list[city].plane;
        num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
        percent = 100;
        reducible = 1;
        if (unit_types[producing - PRODUCING_UNIT].abilities & ABILITY_PURIFY) {
            reducible = 0;
        }
        if (unit_types[producing - PRODUCING_UNIT].transport_capacity != 0) {
            reducible = 0;
        }
        if (unit_types[producing - PRODUCING_UNIT].spell_abilities & ABILITY_FIREBALL_SPELL) {
            reducible = 0;
        }
        if (unit_types[producing - PRODUCING_UNIT].spell_abilities & ABILITY_DOOM_BOLT_SPELL) {
            reducible = 0;
        }
        if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
            || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
            miners_guild = 1;
        } else {
            miners_guild = 0;
        }
        if (reducible == 1) {
            for (k = 0; k < num_squares; k++) {
                percent -= Square_Unit_Cost_Reduction(xs[k], ys[k], plane, miners_guild, dwarven);
            }
            if (percent < 50) {
                percent = 50;
            }
            if (percent != 100) {
                cost = (long)cost * percent / 100;
            }
        }
    }
    return cost;
}

/* Finds where a new unit of unit_type can appear at the player's fortress: returns 1 with
   the fortress city's square if it holds under 9 units, else 0, having stored the last
   square around it with room (and land, unless the type flies, swims or sails), if any.
   Squares held by other wizards' units count as full. No caller in this version. */
int far Unused_Find_Fortress_Unit_Square(int player, int unit_type, int *out_x, int *out_y, int *out_plane)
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
        /* LATENT BUG: a city on the same square of the other plane could be taken for the fortress
           city. Only x and y of wizard_fortresses[player] are compared, not the plane; nothing
           calls the routine in this version. */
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
        if (unit_list[idx].owner == PLAYER_NEUTRAL) {
            continue;
        }
        /* LATENT BUG: beside an edge of the map, units across it would be missed and a square off
           the map could be stored. Here and below, x is not wrapped round the world nor y kept
           within 0 to 39; nothing calls the routine in this version. */
        dx = unit_list[idx].x - x;
        dy = unit_list[idx].y - y;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        if (dx <= 1 && dy <= 1) {
            if (unit_list[idx].owner != player) {
                units_on[unit_list[idx].y - y + 1][unit_list[idx].x - x + 1] = 1000;
            } else {
                units_on[unit_list[idx].y - y + 1][unit_list[idx].x - x + 1]++;
            }
        }
    }
    if (units_on[1][1] < MAX_STACK_UNITS) {
        *out_x = x;
        *out_y = y;
        *out_plane = plane;
        return 1;
    }
    any_terrain = 0;
    if (unit_types[unit_type].movement_flags == ABILITY_FLYING
        || unit_types[unit_type].movement_flags == ABILITY_SWIMMING
        || unit_types[unit_type].movement_flags == ABILITY_SAILING) {
        any_terrain = 1;
    }
    for (row = -1; row <= 1; row++) {
        for (col = -1; col <= 1; col++) {
            if (units_on[row + 1][col + 1] < MAX_STACK_UNITS
                && (Square_Is_Sailable(x + col, y + row, plane) == 0 || any_terrain == 1)) {
                *out_x = x + col;
                *out_y = y + row;
                *out_plane = plane;
            }
        }
    }
    return 0;   /* LATENT BUG: a caller would be told no square was found even when one beside the
                   fortress was stored. The routine returns 0 after setting *out_x, *out_y and
                   *out_plane; nothing calls it in this version. */
}

/* Picks the mercenaries offered to a wizard: 1-3 of a random normal unit type of a race from a
   plane where the wizard has units, cities or a tower, at a level rolled from Fame, and their cost.
   The count is 0 before turn 30, if 20 tries find none, if the wizard's gold is no more than the
   cost (before Charismatic halves it), or if a computer player will not hire. Returns 0 when it finds none, and no
   value otherwise, which the caller does not read. */
int far Pick_Mercenary_Offer(int player, int *unused_x, int *unused_y, int *unused_plane, int *out_count,
                  int *out_unit_type, int *out_cost, int *out_level)
{
    int i;
    int unit_type;
    int fame;
    int level;
    int roll;
    int cost;
    int count;
    int arcanus;
    int myrror;
    int tries;

    myrror = 0;
    arcanus = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player) {
            if (unit_list[i].plane == PLANE_ARCANUS) {
                arcanus = 1;
            } else {
                myrror = 1;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            if (city_list[i].plane == PLANE_ARCANUS) {
                arcanus = 1;
            } else {
                myrror = 1;
            }
        }
    }
    for (i = 0; i < NUM_TOWERS; i++) {
        if (tower_sites[i].owner == player) {
            arcanus = 1;
            myrror = 1;
        }
    }
    fame = Wizard_Fame(player);
    roll = Roll_Die(100) + fame;
    if (roll > 90) {
        level = LEVEL_ELITE;
    } else if (roll > 60) {
        level = LEVEL_VETERAN;
    } else {
        level = LEVEL_REGULAR;
    }
    tries = 0;
retry:
    tries++;
    if (tries > 20 || game_turn < 30) {
        *out_count = 0;
        return 0;
    }
    unit_type = Roll_Die(NUM_UNIT_TYPES) - 1;
    if (unit_types[unit_type].abilities & ABILITY_FANTASTIC) {
        goto retry;
    }
    if (unit_types[unit_type].abilities & ABILITY_CREATE_OUTPOST) {
        goto retry;
    }
    if (unit_types[unit_type].movement_flags == ABILITY_SAILING) {
        goto retry;
    }
    if (unit_type < NUM_HERO_TYPES) {   /* heroes */
        goto retry;
    }
    if (unit_type == UNIT_NOMAD_MAGICIANS) {
        goto retry;
    }
    /* Draconian Engineers */
    if (unit_types[unit_type].race == RACE_DRACONIAN && unit_types[unit_type].construction > 0) {
        goto retry;
    }
    /* Beastmen, Dark Elves, Draconians, Dwarves and Trolls are Myrror's races */
    if (unit_types[unit_type].race == RACE_BEASTMEN || unit_types[unit_type].race == RACE_DARK_ELF
        || unit_types[unit_type].race == RACE_DRACONIAN
        || unit_types[unit_type].race == RACE_DWARVEN || unit_types[unit_type].race == RACE_TROLL) {
        if (myrror == 0) {
            goto retry;
        }
    } else if (arcanus == 0) {
        goto retry;
    }
    /* BUG: the mercenaries offered are not held to the cost the turn allows: by what was left on
       the stack, units of any cost are offered, or none at all that turn. cost is set only after
       the test game_turn / 2 < cost, so on every try half the turn is compared with a leftover
       value, and one too large fails all 20 tries. */
    if (game_turn / 2 < cost) {
        goto retry;
    }
    cost = unit_types[unit_type].cost * (level + 3) / 2;
    roll = Roll_Die(100) + fame;
    if (roll > 90) {
        count = 3;
    } else if (roll > 60) {
        count = 2;
    } else {
        count = 1;
    }
    cost *= count;
    /* BUG: a Charismatic wizard is offered no mercenaries it could afford only at the halved
       price. The gold is compared with the cost before Charismatic halves it. Fixed in CP 1.60
       (IW098). */
    if (wizard_records[player].gold <= cost) {
        count = 0;
    }
    if (wizard_records[player].charismatic != 0) {
        cost /= 2;
    }
    if (player != PLAYER_HUMAN && AI_Will_Hire_Mercenary(player, cost) == 0) {
        count = 0;
    }
    *out_count = count;
    *out_unit_type = unit_type;
    *out_cost = cost;
    *out_level = level;
}

/* Stores in unused_flag_40_square_x/unused_flag_40_square_y/unused_flag_40_square_plane the x, y and plane
   of the first five squares (Arcanus, then Myrror) with square_flags bit 0x40, and their count in
   num_flag_40_squares; called when a saved game is resumed or loaded, though nothing in this version sets the bit or
   reads the list. */
void far List_Squares_With_Flag_40(void)
{
    int plane;
    int x;
    int y;

    num_flag_40_squares = 0;
    for (plane = 0; plane < NUM_PLANES && num_flag_40_squares < 5; plane++) {
        for (y = 0; y < MAP_HEIGHT && num_flag_40_squares < 5; y++) {
            for (x = 0; x < MAP_WIDTH; x++) {
                if ((square_flags[plane][y][x] & 0x40) && num_flag_40_squares < 5) {
                    unused_flag_40_square_x[num_flag_40_squares] = x;
                    unused_flag_40_square_y[num_flag_40_squares] = y;
                    unused_flag_40_square_plane[num_flag_40_squares] = plane;
                    num_flag_40_squares++;
                }
            }
        }
    }
}

/* Returns the fewest farmers whose food, with the Granary, Farmers Market and Wild Game, feeds
   the city's population (at most all of it), as City_Food reckons food. */
int far City_Minimum_Farmers(int city)
{
    int farmers;
    int food_needed;
    int population;
    int terrain_food;
    int food_per_farmer;
    int food;

    Map_EMM_Data();
    population = city_list[city].population;
    food_needed = population - City_Wild_Game_Food(city);
    if (city_list[city].buildings[BUILDING_GRANARY] == BUILT
        || city_list[city].buildings[BUILDING_GRANARY] == REPLACED) {
        food_needed -= 2;
    }
    if (city_list[city].buildings[BUILDING_FARMERS_MARKET] == BUILT
        || city_list[city].buildings[BUILDING_FARMERS_MARKET] == REPLACED) {
        food_needed -= 3;
    }
    if (food_needed <= 0) {
        return 0;
    }
    terrain_food = City_Terrain_Food(city);
    if (city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == REPLACED
        || city_list[city].race == RACE_HALFLING) {
        food_per_farmer = 3;
    } else {
        food_per_farmer = 2;
    }
    farmers = 0;
    food = 0;
    while (food < food_needed && farmers < population) {
        farmers++;
        food = farmers * food_per_farmer;
        if (city_list[city].buildings[BUILDING_FORESTERS_GUILD] == BUILT
            || city_list[city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
            food += 2;
        }
        if (city_list[city].city_spells[CITY_SPELL_FAMINE] > 0) {
            food /= 2;
        }
        if (food > terrain_food) {
            food = terrain_food + (food - terrain_food) / 2;
        }
    }
    return farmers;
}

/* At each turn's end, lets every outpost grow by d3 houses (population_tens) with a percent
   chance from its terrain's food, its race, Gaia's Blessing, Stream of Life and minerals (scaled
   by the difficulty), and shrink by d2 with 5 percent plus more for each curse on it.
   Changed in CP 1.60 (W513AI): dead units are first cleared from the unit list. */
void far Update_Outpost_Growth(void)
{
    int shrink_chance;
    int num_squares;
    int mineral;
    int plane;
    int k;
    int xs[MAX_AREA_SQUARES];
    int ys[MAX_AREA_SQUARES];
    int city;
    int grow_chance;

    Map_EMM_Data();
    for (city = 0; city < city_count; city++) {
        if (city_list[city].population == 0) {   /* an outpost */
            grow_chance = City_Terrain_Food(city);
            grow_chance += race_types[city_list[city].race].outpost_growth;
            if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] != 0) {
                grow_chance += 20;
            }
            if (city_list[city].city_spells[CITY_SPELL_STREAM_OF_LIFE] != 0) {
                grow_chance += 10;
            }
            plane = city_list[city].plane;
            num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, xs, ys);
            for (k = 0; k < num_squares; k++) {
                /* BUG: an outpost's growth chance goes by the minerals of one wrong square,
                   counted once for each square of its area, not by the minerals it has. The
                   loop reads xs[city] and ys[city], not xs[k] and ys[k]: the entry at the
                   outpost's city number, or past the list's end whatever the stack holds. */
                mineral = square_terrain_specials[plane][ys[city]][xs[city]] & SPECIAL_MINERAL_MASK;
                if (mineral != 0) {
                    if (mineral == SPECIAL_IRON_ORE || mineral == SPECIAL_SILVER_ORE) {
                        grow_chance += 5;
                    } else {
                        grow_chance += 10;
                    }
                }
            }
            shrink_chance = 5;
            if (city_list[city].city_spells[CITY_SPELL_EVIL_PRESENCE] != 0) {
                shrink_chance += 5;
            }
            if (city_list[city].city_spells[CITY_SPELL_PESTILENCE] != 0) {
                shrink_chance += 10;
            }
            if (city_list[city].city_spells[CITY_SPELL_FAMINE] != 0) {
                shrink_chance += 10;
            }
            if (city_list[city].city_spells[CITY_SPELL_CHAOS_RIFT] != 0) {
                shrink_chance += 10;
            }
            /* BUG: on Normal and above, the human player's and the neutral outposts grow faster too
               (their chance half again on Normal, doubled on Hard, four times on Impossible), not only
               the computer players'. The computer players' growth chance percent,
               ai_difficulty_percent[game_difficulty][AI_PERCENT_OUTPOST_GROWTH], is applied to every outpost, whatever
               its owner. */
            grow_chance = (long)grow_chance * ai_difficulty_percent[game_difficulty][AI_PERCENT_OUTPOST_GROWTH] / 100;
            if (Roll_Die(100) <= grow_chance) {
                city_list[city].population_tens += Roll_Die(3);
            }
            if (Roll_Die(100) <= shrink_chance) {
                city_list[city].population_tens -= Roll_Die(2);
            }
        }
    }
}

/* At each turn's end, sets every wizard's Astrologer ratings (magic power, army strength and
   spell research scaled to at most 200) and population rating, and records their sum / 7,
   scaled to at most 160, as the turn's score on the Historian graph (scrolling it once full).
   Changed in CP 1.60 (W422FIX): each wizard's army strength gets 1 added after scaling, so it is
   never 0.
   Changed in CP 1.60 (W428FEAT): the Historian's score no longer counts the spell rating, only
   magic power, army strength and population.
   Changed in CP 1.60 (W613FIX): no Historian entry is made while Time Stop is in effect, and the
   scores are no longer scaled down to at most 160. */
void far Update_Astrologer_And_Historian(void)
{
    int max_magic_power;
    int max_army_strength;
    int max_spell_research;
    int max_population;  /* found but never used */
    int k;
    int scores[NUM_PLAYERS];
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
            wizard_records[player].astrologer_magic_power =
                (long)wizard_records[player].astrologer_magic_power * 200 / max_magic_power;
        }
    }
    if (max_army_strength > 200) {
        for (player = 0; player < num_players; player++) {
            wizard_records[player].astrologer_army_strength =
                (long)wizard_records[player].astrologer_army_strength * 200 / max_army_strength;
        }
    }
    if (max_spell_research > 200) {
        for (player = 0; player < num_players; player++) {
            wizard_records[player].astrologer_spell_research =
                (long)wizard_records[player].astrologer_spell_research * 200 / max_spell_research;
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
    if (game_turn < HISTORIAN_TURNS) {
        for (player = 0; player < num_players; player++) {
            wizard_records[player].historian[game_turn] = scores[player];
        }
    } else {
        for (player = 0; player < num_players; player++) {
            for (k = 0; k < HISTORIAN_TURNS - 1; k++) {
                wizard_records[player].historian[k] = wizard_records[player].historian[k + 1];
            }
            wizard_records[player].historian[HISTORIAN_TURNS - 1] = scores[player];
        }
    }
}

/* Returns the wizard's Magic Power rating for the Astrologer: power less 10, at least 0.
   Changed in CP 1.60 (W221FEAT, W428FEAT): the Astrologer's magic power is the wizard's power
   income / 8, in place of power - 10. */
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
   the wizard's units, of their gold upkeep plus twice their mana upkeep.
   Changed in CP 1.60 (W222FEAT): the Astrologer's army strength is a thirtieth of the sum of its
   units' ratings plus 1, in place of a fifth of their gold upkeep plus twice their mana upkeep. */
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
   over the spells known in each realm, of their place in the realm's list (1 to 40).
   Changed in CP 1.60 (W428FEAT): the Astrologer's spell rating, shown as Spell Power, is half of
   its casting skill plus a fifth of the sum over its known spells of 5 plus the spell's place in
   its realm, in place of an eighth of the sum of the places. */
int far Spell_Research_Rating(int player)
{
    int spell;
    int realm;
    int sum;

    sum = 0;
    for (realm = 0; realm < NUM_REALMS; realm++) {
        for (spell = 0; spell < SPELLS_PER_REALM; spell++) {
            if (wizard_records[player].spell_status[realm][spell] == SPELL_STATUS_KNOWN) {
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

/* Returns the city's rebels: its population times its unrest percent (from the tax rate, its
   race against the owner's capital's, and Famine), less those its buildings, spells and garrison
   calm; also cuts its farmers to fit beside them. */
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
    if (city_list[city].city_spells[CITY_SPELL_FAMINE] != 0) {
        unrest += 25;
    }
    rebels = (long)city_list[city].population * unrest / 100;
    calmed = 0;
    if (city_list[city].city_spells[CITY_SPELL_EVIL_PRESENCE] == 0
        || wizard_records[owner].spell_books[REALM_DEATH] != 0) {
        /* Shrine, Temple, Parthenon and Cathedral, half again with Infernal or Divine Power;
           none under Evil Presence unless the owner has Death spell books */
        religious = 0;
        if (city_list[city].buildings[BUILDING_SHRINE] == BUILT
            || city_list[city].buildings[BUILDING_SHRINE] == REPLACED) {
            religious++;
        }
        if (city_list[city].buildings[BUILDING_TEMPLE] == BUILT
            || city_list[city].buildings[BUILDING_TEMPLE] == REPLACED) {
            religious++;
        }
        if (city_list[city].buildings[BUILDING_PARTHENON] == BUILT
            || city_list[city].buildings[BUILDING_PARTHENON] == REPLACED) {
            religious++;
        }
        if (city_list[city].buildings[BUILDING_CATHEDRAL] == BUILT
            || city_list[city].buildings[BUILDING_CATHEDRAL] == REPLACED) {
            religious++;
        }
        if (wizard_records[owner].infernal_power != 0 || wizard_records[owner].divine_power != 0) {
            religious += religious / 2;
        }
        calmed += religious;
    }
    if (city_list[city].buildings[BUILDING_ORACLE] == BUILT) {
        calmed += 2;
    }
    if (city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == BUILT) {
        calmed++;
    }
    /* BUG: under Great Wasting or Armageddon, every city but the caster's also loses the calming
       of its religious buildings, Oracle and Animists Guild. Another wizard's enchantments[GLOBAL_GREAT_WASTING]
       or [14] sets calmed to -1 or -2 instead of taking 1 or 2 off it. Fixed in CP 1.60 (IW128,
       W770REV). */
    for (k = 0; k < num_players; k++) {
        if (k != owner && wizard_records[k].enchantments[GLOBAL_GREAT_WASTING] != 0) {
            calmed = -1;
        }
    }
    for (k = 0; k < num_players; k++) {
        if (k != owner && wizard_records[k].enchantments[GLOBAL_ARMAGEDDON] != 0) {
            calmed = -2;
        }
    }
    if (city_list[city].city_spells[CITY_SPELL_DARK_RITUALS] != 0) {
        calmed--;
    }
    if (city_list[city].city_spells[CITY_SPELL_PESTILENCE] != 0) {
        calmed -= 2;
    }
    if (city_list[city].city_spells[CITY_SPELL_CURSED_LANDS] != 0) {
        calmed--;
    }
    if (wizard_records[owner].enchantments[GLOBAL_JUST_CAUSE] != 0) {
        calmed++;
    }
    if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] != 0) {
        calmed += 2;
    }
    if (calmed < rebels) {
        /* each two of the owner's normal units and heroes (unit types below UNIT_MAGIC_SPIRIT) in the city calm one */
        garrison = 0;
        for (k = 0; k < unit_count; k++) {
            if (unit_list[k].owner == owner && unit_list[k].x == x && unit_list[k].y == y
                && unit_list[k].plane == plane && unit_list[k].unit_type < UNIT_MAGIC_SPIRIT) {
                garrison++;
            }
        }
        calmed += garrison / 2;
    }
    rebels -= calmed;
    if (rebels < 0) {
        rebels = 0;
    }
    if (city_list[city].city_spells[CITY_SPELL_STREAM_OF_LIFE] != 0) {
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

/* Surveys the explored squares of a city site's area, for the Surveyor and the computer players'
   settlers: maximum population, production and gold bonus, unit cost reduction, terrain special
   gold and power, and whether Nightshade, Mithril or Adamantium Ore, sailable water beside the
   site or unexplored squares are there. Squares in another city's area count half; a city
   standing there gives its own maximum population and its buildings' and spells' bonuses. */
void far Survey_City_Site(int x, int y, int plane, int *max_population, int *production_bonus, int *gold_bonus,
    int *unit_cost_reduction, int *terrain_special_gold, int *terrain_special_power, int *nightshade,
    int *mithril_ore, int *adamantium_ore, int *sailable_nearby, int *unexplored)
{
    int square_x;
    int square;
    int odd_quarter;   /* the half quarter of food left over from shared squares */
    int quarters;
    int city_found;
    int i;
    int city;
    int wx;
    int square_y;

    Map_EMM_Data();
    city_found = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            city_found = 1;
            city = i;
        }
    }
    *max_population = 0;
    *production_bonus = 0;
    *gold_bonus = 0;
    *unit_cost_reduction = 0;
    *terrain_special_gold = 0;
    *terrain_special_power = 0;
    *nightshade = 0;
    *mithril_ore = 0;
    *adamantium_ore = 0;
    *sailable_nearby = 0;
    *unexplored = 0;
    odd_quarter = 0;
    *gold_bonus = Square_Gold_Bonus(x, y, plane);
    /* the city area: 5 by 5 without the corners; *max_population sums food in quarters */
    /* BUG: a site within 2 squares of the map's top row is surveyed without the squares on that
       row. Here and below, the test is square_y > 0, where List_Uncorrupted_City_Squares takes
       ty >= 0. */
    for (square_y = y - 2; square_y < y + 3; square_y++) {
        if (square_y > 0 && square_y < MAP_HEIGHT) {
            for (square_x = x - 2; square_x < x + 3; square_x++) {
                if ((y - 2 == square_y && (x - 2 == square_x || x + 2 == square_x))
                    || (y + 2 == square_y && (x - 2 == square_x || x + 2 == square_x))) {
                    continue;
                }
                wx = square_x;
                if (wx < 0) {
                    wx += MAP_WIDTH;
                }
                if (wx >= MAP_WIDTH) {
                    wx -= MAP_WIDTH;
                }
                if (square_explored[plane][square_y][wx] != 0) {
                    square = square_y * MAP_WIDTH + wx;
                    if (city_found == 0 && Far_Test_Bit(square, city_area_squares + plane * (MAP_WIDTH * MAP_HEIGHT))) {
                        /* in another city's area: half of everything */
                        quarters = Square_Food_In_Quarters(wx, square_y, plane);
                        if (square_terrain_specials[plane][square_y][wx] & SPECIAL_WILD_GAME) {
                            /* BUG: the Surveyor shows a site with Wild Game a lower maximum
                               population than the city would have. Here and below, Wild Game adds
                               2 quarters, half a food, not the 2 food City_Wild_Game_Food gives.
                               Fixed in CP 1.60 (W528FIX). */
                            quarters += 2;
                        }
                        *max_population += (quarters + odd_quarter) / 2;
                        odd_quarter = (quarters + odd_quarter) % 2;
                        *production_bonus += Square_Production_Bonus(wx, square_y, plane, 0) / 2;
                        *unit_cost_reduction += Square_Unit_Cost_Reduction(wx, square_y, plane, 0, 0) / 2;
                        if (*unit_cost_reduction > 50) {
                            *unit_cost_reduction = 50;
                        }
                        *terrain_special_gold += Square_Terrain_Special_Gold(wx, square_y, plane, 0, 0) / 2;
                        *terrain_special_power += Square_Terrain_Special_Power(wx, square_y, plane, 0, 0) / 2;
                    } else {
                        *max_population += Square_Food_In_Quarters(wx, square_y, plane);
                        if (square_terrain_specials[plane][square_y][wx] & SPECIAL_WILD_GAME) {
                            *max_population += 2;
                        }
                        *production_bonus += Square_Production_Bonus(wx, square_y, plane, 0);
                        *unit_cost_reduction += Square_Unit_Cost_Reduction(wx, square_y, plane, 0, 0);
                        if (*unit_cost_reduction > 50) {
                            *unit_cost_reduction = 50;
                        }
                        *terrain_special_gold += Square_Terrain_Special_Gold(wx, square_y, plane, 0, 0);
                        *terrain_special_power += Square_Terrain_Special_Power(wx, square_y, plane, 0, 0);
                    }
                    if (square_terrain_specials[plane][square_y][wx] & SPECIAL_NIGHTSHADE) {
                        *nightshade = 1;
                    }
                    if (Square_Has_Mithril_Ore(wx, square_y, plane) == 1) {
                        *mithril_ore = 1;
                    }
                    if (Square_Has_Adamantium_Ore(wx, square_y, plane) == 1) {
                        *adamantium_ore = 1;
                        *mithril_ore = 0;
                    }
                } else {
                    *unexplored = 1;
                }
            }
        }
    }
    *max_population /= 4;
    /* a city stands on the square: its buildings, spells, race and roads count too */
    if (city_found == 1) {
        *max_population = City_Maximum_Population(city);
        if (city_list[city].buildings[BUILDING_FORESTERS_GUILD] == BUILT
            || city_list[city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
            *production_bonus += 25;
        }
        if (city_list[city].buildings[BUILDING_SAWMILL] == BUILT
            || city_list[city].buildings[BUILDING_SAWMILL] == REPLACED) {
            *production_bonus += 25;
        }
        if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
            || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
            *production_bonus += 50;
        }
        if (city_list[city].buildings[BUILDING_MECHANICIANS_GUILD] == BUILT
            || city_list[city].buildings[BUILDING_MECHANICIANS_GUILD] == REPLACED) {
            *production_bonus += 50;
        }
        if (city_list[city].city_spells[CITY_SPELL_INSPIRATIONS] > 0) {
            *production_bonus += 100;
        }
        if (city_list[city].race == RACE_NOMAD) {
            *gold_bonus += 50;
        }
        *gold_bonus += Road_Gold_Bonus(city);
        if (city_list[city].population * 3 < *gold_bonus) {
            *gold_bonus = city_list[city].population * 3;
        }
        if (city_list[city].buildings[BUILDING_MERCHANTS_GUILD] == BUILT
            || city_list[city].buildings[BUILDING_MERCHANTS_GUILD] == REPLACED) {
            *gold_bonus += 100;
        }
        if (city_list[city].buildings[BUILDING_BANK] == BUILT || city_list[city].buildings[BUILDING_BANK] == REPLACED) {
            *gold_bonus += 50;
        }
        if (city_list[city].buildings[BUILDING_MARKETPLACE] == BUILT
            || city_list[city].buildings[BUILDING_MARKETPLACE] == REPLACED) {
            *gold_bonus += 50;
        }
        if (city_list[city].city_spells[CITY_SPELL_PROSPERITY] > 0) {
            *gold_bonus += 100;
        }
    }
    if (*max_population > MAX_CITY_POPULATION) {
        *max_population = MAX_CITY_POPULATION;
    }
    /* whether ships could be built: water next to the site */
    for (square_y = y - 1; square_y < y + 2; square_y++) {
        if (square_y > 0 && square_y < MAP_HEIGHT) {
            for (square_x = x - 1; square_x < x + 2; square_x++) {
                wx = square_x;
                if (wx < 0) {
                    wx += MAP_WIDTH;
                }
                if (wx >= MAP_WIDTH) {
                    wx -= MAP_WIDTH;
                }
                if (square_explored[plane][square_y][wx] != 0 && Square_Is_Sailable(wx, square_y, plane) != 0) {
                    *sailable_nearby = 1;
                }
            }
        }
    }
}

/*
 * Remakes the bit maps of the squares in some city's area (5 by 5 without the corners) and of
 * those in more than one city's area, which Square_Is_Shared reads.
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
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (i = 0; i < 300; i++) {
            (city_area_squares + plane * (MAP_WIDTH * MAP_HEIGHT))[i] = 0;
            (shared_city_area_squares + plane * (MAP_WIDTH * MAP_HEIGHT))[i] = 0;
        }
    }
    for (i = 0; i < city_count; i++) {
        city_x = city_list[i].x;
        city_y = city_list[i].y;
        city_plane = city_list[i].plane;
        for (dy = -2; dy < 3; dy++) {
            y = city_y + dy;
            if (y >= 0 && y < MAP_HEIGHT) {
                for (dx = -2; dx < 3; dx++) {
                    x = city_x + dx;
                    /* BUG: two cities sharing squares across the map's east-west edge each get
                       them in full, not halved. x is cut off at 0 and 59, not wrapped as
                       List_Uncorrupted_City_Squares wraps the cities' squares, so a city never
                       marks the squares it reaches only round the edge: they are set in
                       city_area_squares only by a city that reaches them directly, if any, and
                       never in shared_city_area_squares. */
                    /* on the map and not one of the four corners */
                    if (x >= 0 && x < MAP_WIDTH
                        && (dy != -2 || (dx != -2 && dx != 2))
                        && (dy != 2 || (dx != -2 && dx != 2))) {
                        square = y * MAP_WIDTH + x;
                        if (Far_Test_Bit(square, city_area_squares + city_plane * (MAP_WIDTH * MAP_HEIGHT))) {
                            Far_Set_Bit(square, shared_city_area_squares + city_plane * (MAP_WIDTH * MAP_HEIGHT));
                        }
                        Far_Set_Bit(square, city_area_squares + city_plane * (MAP_WIDTH * MAP_HEIGHT));
                    }
                }
            }
        }
    }
}

/* Returns 1 if the square lies in more than one city's area (shared_city_area_squares), so
   that each of those cities gets half its food, production, gold, power and unit cost
   reduction; else 0. */
int far Square_Is_Shared(int x, int y, int plane)
{
    int square;

    square = y * MAP_WIDTH + x;
    if (Far_Test_Bit(square, shared_city_area_squares + plane * (MAP_WIDTH * MAP_HEIGHT))) {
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
    /* BUG: the square of a razed city costs every kind of movement what grassland does, even on
       forest, hills, mountains or swamp. square_movement_costs is set to 2 whatever the terrain.
       Fixed in CP 1.60 (W818FIX). */
    square_movement_costs[plane][MOVE_COST_CAVALRY][y][x] = 2;
    square_movement_costs[plane][MOVE_COST_WALKING][y][x] = 2;
    square_movement_costs[plane][MOVE_COST_FORESTER][y][x] = 2;
    square_movement_costs[plane][MOVE_COST_MOUNTAINEER][y][x] = 2;
    square_movement_costs[plane][MOVE_COST_SWIMMING][y][x] = 2;
    square_flags[plane][y][x] = square_flags[plane][y][x] & ~SQUARE_ROAD;
    square_flags[plane][y][x] = square_flags[plane][y][x] & ~SQUARE_ENCHANTED_ROAD;
}

/*
 * Fills the city's food breakdown rows (FOOD_ROW_, as the city screen lists them); also cuts its
 * farmers to its population. Returns 0 for an outpost, else no value.
 */
int far City_Food_Breakdown(int city, int *breakdown)
{
    int food;
    int k;
    int terrain_food;
    int total;

    Map_EMM_Data();
    for (k = 0; k < NUM_BREAKDOWN_ROWS; k++) {
        breakdown[k] = 0;
    }
    if (city_list[city].population == 0) {
        return 0;
    }
    terrain_food = City_Terrain_Food(city);
    if (city_list[city].farmers > city_list[city].population) {
        city_list[city].farmers = city_list[city].population;
    }
    food = (city_list[city].race == RACE_HALFLING
        || city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == REPLACED)
        ? city_list[city].farmers * 3 : city_list[city].farmers * 2;   /* Halfling, Animists Guild */
    /* the terrain's food without Gaia's Blessing */
    if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] != 0) {
        terrain_food = terrain_food * 2 / 3;
    }
    if (food > terrain_food) {
        food = terrain_food + (food - terrain_food) / 2;
    }
    total = food;
    food = (city_list[city].race == RACE_HALFLING) ? city_list[city].farmers * 3 : city_list[city].farmers * 2;
    if (food > terrain_food) {
        food = terrain_food + (food - terrain_food) / 2;
    }
    breakdown[FOOD_ROW_FARMERS] = food;
    breakdown[FOOD_ROW_ANIMISTS_GUILD] = total - food;
    if (city_list[city].buildings[BUILDING_FORESTERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
        /* BUG: when the farmers' food is within 1 of the terrain's food, the Foresters Guild row
           shows 2 though the Guild adds only 1. food is compared with terrain_food without the
           Guild's 2. Fixed in CP 1.60 (W669FIX). */
        if (food > terrain_food) {
            breakdown[FOOD_ROW_FORESTERS_GUILD] = 1;
        } else {
            breakdown[FOOD_ROW_FORESTERS_GUILD] = 2;
        }
        food += 2;
    }
    if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] != 0) {
        terrain_food = City_Terrain_Food(city);
        /* BUG: in a Halfling city or one with an Animists Guild, the Gaia's Blessing row shows far
           more food than the spell gives. With them the farmers' food is added (+=) to the
           farmers' food already in food; without them it replaces it (=). Fixed in CP 1.60
           (W670FIX). */
        if (city_list[city].race == RACE_HALFLING || city_list[city].buildings[BUILDING_ANIMISTS_GUILD]
            == BUILT || city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == REPLACED) {
            food += city_list[city].farmers * 3;
        } else {
            food = city_list[city].farmers * 2;
        }
        if (food > terrain_food) {
            food = terrain_food + (food - terrain_food) / 2;
        }
        breakdown[FOOD_ROW_GAIAS_BLESSING] = food - breakdown[FOOD_ROW_FARMERS] - breakdown[FOOD_ROW_ANIMISTS_GUILD];
    }
    if (city_list[city].city_spells[CITY_SPELL_FAMINE] > 0) {
        /* BUG: when the farmers make more than the terrain's food, the Famine row shows a larger
           loss than the city suffers. The row halves the food after it is cut above the
           terrain's food, though City_Food halves it before the cut. Fixed in CP 1.60 (W669FIX). */
        breakdown[FOOD_ROW_FAMINE] = food / 2;
    }
    if (city_list[city].buildings[BUILDING_GRANARY] == BUILT
        || city_list[city].buildings[BUILDING_GRANARY] == REPLACED) {
        breakdown[FOOD_ROW_GRANARY] = 2;
    }
    if (city_list[city].buildings[BUILDING_FARMERS_MARKET] == BUILT
        || city_list[city].buildings[BUILDING_FARMERS_MARKET] == REPLACED) {
        breakdown[FOOD_ROW_FARMERS_MARKET] = 3;
    }
    breakdown[FOOD_ROW_WILD_GAME] = City_Wild_Game_Food(city);
}

/*
 * Fills the city's gold breakdown rows (GOLD_ROW_, as the city screen lists them). Returns 0 for an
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
    int square_x[MAX_AREA_SQUARES];
    int square_y[MAX_AREA_SQUARES];

    Map_EMM_Data();
    for (idx = 0; idx < NUM_BREAKDOWN_ROWS; idx++) {
        gold[idx] = 0;
    }
    if (city_list[city].population == 0) {
        return 0;
    }
    owner = city_list[city].owner;
    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
    /* a neutral city pays 1 gold per townsfolk that is not a rebel, else the owner's tax rate */
    if (owner == PLAYER_NEUTRAL) {
        total = city_list[city].population - City_Rebels(city);
    } else {
        total = (city_list[city].population - City_Rebels(city)) * wizard_records[owner].tax_rate / 2;
    }
    gold[GOLD_ROW_TAXES] = total;
    if (city_list[city].race == RACE_DWARVEN) {
        dwarven = 1;
    } else {
        dwarven = 0;
    }
    sum = 0;
    for (idx = 0; idx < num_squares; idx++) {
        sum += Square_Silver_Ore_Gold(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    gold[GOLD_ROW_SILVER_ORE] = sum;
    sum = 0;
    for (idx = 0; idx < num_squares; idx++) {
        sum += Square_Gold_Ore_Gold(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    gold[GOLD_ROW_GOLD_ORE] = sum;
    sum = 0;
    for (idx = 0; idx < num_squares; idx++) {
        sum += Square_Gems_Gold(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    gold[GOLD_ROW_GEMS] = sum;
    /* a building counts if built or replaced by a better one */
    if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
        miners_guild = 1;
    } else {
        miners_guild = 0;
    }
    if (miners_guild == 1) {
        gold[GOLD_ROW_MINERS_GUILD] = (gold[GOLD_ROW_SILVER_ORE] + gold[GOLD_ROW_GOLD_ORE] + gold[GOLD_ROW_GEMS]) / 2;
    }
    for (idx = 0; idx < num_squares; idx++) {
        total += Square_Silver_Ore_Gold(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
        total += Square_Gold_Ore_Gold(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
        total += Square_Gems_Gold(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
    }
    /* BUG: a Dwarven city's roads, Marketplace and Bank rows show less gold than City_Gold gives.
       total took the taxes before they are doubled here. Fixed in CP 1.60 (W666FIX). */
    if (city_list[city].race == RACE_DWARVEN) {
        gold[GOLD_ROW_TAXES] += gold[GOLD_ROW_TAXES];
    }
    bonus_percent = Road_Gold_Bonus(city) + Square_Gold_Bonus(city_list[city].x, city_list[city].y,
        city_list[city].plane);
    if (city_list[city].race == RACE_NOMAD) {
        bonus_percent += 50;
    }
    if (city_list[city].population * 3 < bonus_percent) {
        bonus_percent = city_list[city].population * 3;
    }
    gold[GOLD_ROW_ROADS_AND_SHORE] = (long)total * bonus_percent / 100;
    bonus_percent = 0;
    if (city_list[city].buildings[BUILDING_MARKETPLACE] == BUILT
        || city_list[city].buildings[BUILDING_MARKETPLACE] == REPLACED) {
        gold[GOLD_ROW_MARKETPLACE] = (long)total * 50 / 100;
    }
    if (city_list[city].buildings[BUILDING_BANK] == BUILT || city_list[city].buildings[BUILDING_BANK] == REPLACED) {
        gold[GOLD_ROW_BANK] = (long)total * 50 / 100;
    }
    if (city_list[city].buildings[BUILDING_MERCHANTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MERCHANTS_GUILD] == REPLACED) {
        /* BUG: in a city with Silver Ore, Gold Ore or Gems, the Merchants Guild row shows less gold
           than the guild gives. The row is the taxes alone, though the guild doubles the terrain
           specials' gold too. Fixed in CP 1.60 (W666FIX). */
        gold[GOLD_ROW_MERCHANTS_GUILD] = gold[GOLD_ROW_TAXES];
    }
    if (city_list[city].city_spells[CITY_SPELL_PROSPERITY] > 0) {
        gold[GOLD_ROW_PROSPERITY] = gold[GOLD_ROW_TAXES] + gold[GOLD_ROW_SILVER_ORE]
            + gold[GOLD_ROW_GOLD_ORE] + gold[GOLD_ROW_GEMS] + gold[GOLD_ROW_MINERS_GUILD];
        /* BUG: in a Dwarven city the Prosperity row shows more gold than the spell gives. The taxes row
           is already doubled for Dwarven, so adding it again counts their taxes twice over.
           Fixed in CP 1.60 (W666FIX). */
        if (city_list[city].race == RACE_DWARVEN) {
            gold[GOLD_ROW_PROSPERITY] += gold[GOLD_ROW_TAXES];
        }
    }
    if (city_list[city].producing == BUILDING_TRADE_GOODS) {   /* Trade Goods: half the production */
        total += city_list[city].production / 2;
        gold[GOLD_ROW_TRADE_GOODS] = city_list[city].production / 2;
    }
}

/*
 * Fills the city's production breakdown rows (PRODUCTION_ROW_, as the city screen lists them); also
 * cuts its farmers to its population. Returns the terrain and Inspirations bonus to
 * the townsfolk's production (which no caller uses), 0 for an outpost.
 * Changed in CP 1.60 (W667FIX): the production rows share out the points that each row's rounding
 * drops, so they add up to the city's production.
 */
int far City_Production_Breakdown(int city, int *production)
{
    int num_squares;
    int bonus_percent;
    int idx;            /* a row, then one of the squares */
    int workers;
    int total;
    int unused_owner;
    int plane;
    int gaias_blessing;
    int half_points_per_worker;
    int blessed_percent;
    int square_x[MAX_AREA_SQUARES];
    int square_y[MAX_AREA_SQUARES];

    Map_EMM_Data();
    for (idx = 0; idx < NUM_BREAKDOWN_ROWS; idx++) {
        production[idx] = 0;
    }
    if (city_list[city].population == 0) {
        return 0;
    }
    unused_owner = city_list[city].owner;
    plane = city_list[city].plane;
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
    if (city_list[city].farmers > city_list[city].population) {
        city_list[city].farmers = city_list[city].population;
    }
    workers = city_list[city].population - city_list[city].farmers - City_Rebels(city);
    if (city_list[city].race == RACE_DWARVEN || city_list[city].race == RACE_KLACKON) {
        half_points_per_worker = 6;
    } else {
        half_points_per_worker = 4;
    }
    total = (workers * half_points_per_worker + city_list[city].farmers + 1) / 2;
    production[PRODUCTION_ROW_WORKERS] = workers * half_points_per_worker / 2;
    production[PRODUCTION_ROW_FARMERS] = total - production[PRODUCTION_ROW_WORKERS];
    gaias_blessing = 0;
    bonus_percent = 0;
    for (idx = 0; idx < num_squares; idx++) {
        bonus_percent += Square_Production_Bonus(square_x[idx], square_y[idx], plane, gaias_blessing);
    }
    production[PRODUCTION_ROW_TERRAIN] = (long)total * bonus_percent / 100;
    if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] > 0) {
        gaias_blessing = 1;
    } else {
        gaias_blessing = 0;
    }
    blessed_percent = 0;
    for (idx = 0; idx < num_squares; idx++) {
        blessed_percent += Square_Production_Bonus(square_x[idx], square_y[idx], plane, gaias_blessing);
    }
    production[PRODUCTION_ROW_GAIAS_BLESSING] = (long)total * blessed_percent / 100
        - production[PRODUCTION_ROW_TERRAIN];
    /* a building counts if built or replaced by a better one */
    if (city_list[city].buildings[BUILDING_FORESTERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
        production[PRODUCTION_ROW_FORESTERS_GUILD] = (long)total * 25 / 100;
    }
    if (city_list[city].buildings[BUILDING_SAWMILL] == BUILT
        || city_list[city].buildings[BUILDING_SAWMILL] == REPLACED) {
        production[PRODUCTION_ROW_SAWMILL] = (long)total * 25 / 100;
    }
    if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
        production[PRODUCTION_ROW_MINERS_GUILD] = (long)total * 50 / 100;
    }
    if (city_list[city].buildings[BUILDING_MECHANICIANS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MECHANICIANS_GUILD] == REPLACED) {
        production[PRODUCTION_ROW_MECHANICIANS_GUILD] = (long)total * 50 / 100;
    }
    if (city_list[city].city_spells[CITY_SPELL_INSPIRATIONS] > 0) {
        bonus_percent += 100;
        production[PRODUCTION_ROW_INSPIRATIONS] = production[PRODUCTION_ROW_WORKERS]
            + production[PRODUCTION_ROW_FARMERS];
    }
    total = (long)total * bonus_percent / 100;
    if (city_list[city].city_spells[CITY_SPELL_CURSED_LANDS] > 0) {
        production[PRODUCTION_ROW_CURSED_LANDS] =
            (production[PRODUCTION_ROW_WORKERS] + production[PRODUCTION_ROW_FARMERS]
                + production[PRODUCTION_ROW_TERRAIN] + production[PRODUCTION_ROW_SAWMILL]
                + production[PRODUCTION_ROW_FORESTERS_GUILD] + production[PRODUCTION_ROW_MINERS_GUILD]
                + production[PRODUCTION_ROW_MECHANICIANS_GUILD] + production[PRODUCTION_ROW_GAIAS_BLESSING]
                + production[PRODUCTION_ROW_INSPIRATIONS])
                / 2;
    }
    return total;
}

/*
 * Fills the city's research breakdown rows (RESEARCH_ROW_, as the city screen lists them).
 * Returns 0 for an outpost or a neutral city, else no value.
 */
int far City_Research_Breakdown(int city, int *research)
{
    int row;
    int owner;

    Map_EMM_Data();
    for (row = 0; row < NUM_BREAKDOWN_ROWS; row++) {
        research[row] = 0;
    }
    owner = city_list[city].owner;
    if (city_list[city].population == 0 || owner == PLAYER_NEUTRAL) {
        return 0;
    }
    /* a building counts if built or replaced by a better one */
    if (city_list[city].buildings[BUILDING_LIBRARY] == BUILT
        || city_list[city].buildings[BUILDING_LIBRARY] == REPLACED) {
        research[RESEARCH_ROW_LIBRARY] = 2;
    }
    if (city_list[city].buildings[BUILDING_SAGES_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_SAGES_GUILD] == REPLACED) {
        research[RESEARCH_ROW_SAGES_GUILD] = 3;
    }
    if (city_list[city].buildings[BUILDING_UNIVERSITY] == BUILT
        || city_list[city].buildings[BUILDING_UNIVERSITY] == REPLACED) {
        research[RESEARCH_ROW_UNIVERSITY] = 5;
    }
    if (city_list[city].buildings[BUILDING_WIZARDS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_WIZARDS_GUILD] == REPLACED) {
        research[RESEARCH_ROW_WIZARDS_GUILD] = 8;
    }
}

/*
 * Fills the city's power breakdown rows (POWER_ROW_, as the city screen lists them). The
 * religious buildings' rows get +50% for Divine or Infernal Power; they and Dark Rituals are
 * doubled for a Life wizard under a Good Moon or a Death wizard under a Bad Moon, and halved the
 * other way round. Returns 0 under Mana Short, for an outpost or a neutral city, else no value.
 * Changed in CP 1.60 (W668FIX): the religious rows keep their half points and round as City_Power
 * does, so the rows add up to the city's power.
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
    int square_x[MAX_AREA_SQUARES];
    int square_y[MAX_AREA_SQUARES];

    Map_EMM_Data();
    for (idx = 0; idx < NUM_BREAKDOWN_ROWS; idx++) {
        power[idx] = 0;
    }
    owner = city_list[city].owner;
    if (random_events->mana_short_status == EVENT_STATUS_LASTING) {
        return 0;
    }
    if (city_list[city].population == 0 || owner == PLAYER_NEUTRAL) {
        return 0;
    }
    religious = 0;
    religious_percent = 100;
    if (wizard_records[owner].divine_power != 0 || wizard_records[owner].infernal_power != 0) {
        religious_percent = 150;
    }
    /* a building counts if built or replaced by a better one */
    if (city_list[city].buildings[BUILDING_SHRINE] == BUILT || city_list[city].buildings[BUILDING_SHRINE] == REPLACED) {
        power[POWER_ROW_SHRINE] = 1;
        religious++;
    }
    if (city_list[city].buildings[BUILDING_TEMPLE] == BUILT || city_list[city].buildings[BUILDING_TEMPLE] == REPLACED) {
        power[POWER_ROW_TEMPLE] = religious_percent * 2 / 100;
        religious += 2;
    }
    if (city_list[city].buildings[BUILDING_PARTHENON] == BUILT
        || city_list[city].buildings[BUILDING_PARTHENON] == REPLACED) {
        power[POWER_ROW_PARTHENON] = religious_percent * 3 / 100;
        religious += 3;
    }
    if (city_list[city].buildings[BUILDING_CATHEDRAL] == BUILT
        || city_list[city].buildings[BUILDING_CATHEDRAL] == REPLACED) {
        power[POWER_ROW_CATHEDRAL] = religious_percent * 4 / 100;
        religious += 4;
    }
    religious = religious * religious_percent / 100;
    if (city_list[city].city_spells[CITY_SPELL_DARK_RITUALS] != 0) {
        power[POWER_ROW_DARK_RITUALS] = religious;
        religious *= 2;
    }
    /* spell books 3 and 4 are Life and Death */
    if ((wizard_records[owner].spell_books[REALM_DEATH] != 0 && random_events->good_moon_status == EVENT_STATUS_LASTING)
        || (wizard_records[owner].spell_books[REALM_LIFE] != 0
        && random_events->bad_moon_status == EVENT_STATUS_LASTING)) {
        power[POWER_ROW_SHRINE] = (power[POWER_ROW_SHRINE] + 1) / 2;
        power[POWER_ROW_TEMPLE] = (power[POWER_ROW_TEMPLE] + 1) / 2;
        power[POWER_ROW_PARTHENON] = (power[POWER_ROW_PARTHENON] + 1) / 2;
        power[POWER_ROW_CATHEDRAL] = (power[POWER_ROW_CATHEDRAL] + 1) / 2;
        power[POWER_ROW_DARK_RITUALS] = (power[POWER_ROW_DARK_RITUALS] + 1) / 2;
    }
    if ((wizard_records[owner].spell_books[REALM_LIFE] != 0 && random_events->good_moon_status == EVENT_STATUS_LASTING)
        || (wizard_records[owner].spell_books[REALM_DEATH] != 0
        && random_events->bad_moon_status == EVENT_STATUS_LASTING)) {
        power[POWER_ROW_SHRINE] += power[POWER_ROW_SHRINE];
        power[POWER_ROW_TEMPLE] += power[POWER_ROW_TEMPLE];
        power[POWER_ROW_PARTHENON] += power[POWER_ROW_PARTHENON];
        power[POWER_ROW_CATHEDRAL] += power[POWER_ROW_CATHEDRAL];
        power[POWER_ROW_DARK_RITUALS] += power[POWER_ROW_DARK_RITUALS];
    }
    /* BUG: the Evil Presence row shows the religious buildings' power lost only in a city whose
       owner has Death spell books, the owner the spell is meant to spare, though City_Power
       takes nothing for it either way. The test of spell_books[REALM_DEATH] is the wrong way round
       (City_Rebels and the human player's casting spare an owner with Death spell books). */
    if (city_list[city].city_spells[CITY_SPELL_EVIL_PRESENCE] != 0
        && wizard_records[owner].spell_books[REALM_DEATH] != 0) {
        power[POWER_ROW_EVIL_PRESENCE] = power[POWER_ROW_SHRINE] + power[POWER_ROW_TEMPLE]
            + power[POWER_ROW_PARTHENON] + power[POWER_ROW_CATHEDRAL] + power[POWER_ROW_DARK_RITUALS];
    }
    if (city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_ALCHEMISTS_GUILD] == REPLACED) {
        power[POWER_ROW_ALCHEMISTS_GUILD] = 3;
    }
    if (city_list[city].buildings[BUILDING_WIZARDS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_WIZARDS_GUILD] == REPLACED) {
        power[POWER_ROW_WIZARDS_GUILD] = 3;
    }
    plane = city_list[city].plane;
    amount = 0;
    if (city_list[city].race == RACE_DARK_ELF) {
        amount += city_list[city].population;
    }
    if (city_list[city].race == RACE_HIGH_ELF || city_list[city].race == RACE_BEASTMEN
        || city_list[city].race == RACE_DRACONIAN) {
        amount += city_list[city].population / 2;   /* High Elf, Beastmen, Draconian */
    }
    power[POWER_ROW_RACE] = amount;
    if (wizard_fortresses[owner].x == city_list[city].x && wizard_fortresses[owner].y == city_list[city].y
        && wizard_fortresses[owner].plane == plane) {
        spell_books = wizard_records[owner].spell_books[REALM_NATURE] + wizard_records[owner].spell_books[REALM_SORCERY]
            + wizard_records[owner].spell_books[REALM_CHAOS] + wizard_records[owner].spell_books[REALM_LIFE]
            + wizard_records[owner].spell_books[REALM_DEATH];
        power[POWER_ROW_FORTRESS] = (plane == PLANE_ARCANUS) ? spell_books : spell_books + 5;
    }
    if (city_list[city].race == RACE_DWARVEN) {
        dwarven = 1;
    } else {
        dwarven = 0;
    }
    num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y, plane, square_x, square_y);
    for (idx = 0; idx < num_squares; idx++) {
        power[POWER_ROW_MITHRIL_ORE] += Square_Mithril_Ore_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
        power[POWER_ROW_ADAMANTIUM_ORE] += Square_Adamantium_Ore_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
        power[POWER_ROW_QUORK_CRYSTALS] += Square_Quork_Crystals_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
        power[POWER_ROW_CRYSX_CRYSTALS] += Square_Crysx_Crystals_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    without_guild = 0;
    for (idx = 0; idx < num_squares; idx++) {
        without_guild += Square_Terrain_Special_Power(square_x[idx], square_y[idx], plane, 0, dwarven);
    }
    if (city_list[city].buildings[BUILDING_MINERS_GUILD] == BUILT
        || city_list[city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
        miners_guild = 1;
    } else {
        miners_guild = 0;
    }
    amount = 0;
    for (idx = 0; idx < num_squares; idx++) {
        amount += Square_Terrain_Special_Power(square_x[idx], square_y[idx], plane, miners_guild, dwarven);
    }
    power[POWER_ROW_MINERS_GUILD] = amount - without_guild;
}
