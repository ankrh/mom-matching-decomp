/*
   How the computer chooses what cities produce: a computer wizard's, a neutral city's, and the
   human player's under the Grand Vizier; and when a computer wizard buys production.
 */
#include "GLOBALS.H"
/* Each turn, for each city of computer `player` (5: the neutral player): chooses what it produces
   when it has nothing set, or now and then when on Trade Goods or Housing; else a wizard may buy it.
   Changed in CP 1.60 (IW148): a computer wizard never buys what a city has put no production into
   yet, when its price is highest. */
void far AI_Manage_City_Production(int player)
{
    int choose_anew;
    register int i;
    int p = player;

    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == p) {
            choose_anew = 0;
            if (city_list[i].producing == PRODUCING_COMPUTER_CHOOSES)  /* the computer chooses */
                choose_anew = 1;
            /* Housing or Trade Goods, one turn in six */
            if ((city_list[i].producing == BUILDING_HOUSING
                || city_list[i].producing == BUILDING_TRADE_GOODS) && Roll_Die(6) == 1)
                choose_anew = 1;
            if (choose_anew == 1) {
                if (p == PLAYER_NEUTRAL)
                    AI_Choose_Neutral_Production(i);
                else
                    AI_Choose_City_Production(p, i);
            } else if (city_list[i].producing != BUILDING_HOUSING
                && city_list[i].producing != BUILDING_TRADE_GOODS && p != PLAYER_NEUTRAL)
                AI_Consider_Buy_Production(p, i);  /* Housing and Trade Goods cannot be bought */
        }
    }
}

/* Chooses what computer wizard `player`'s city `city` produces: off the human player's landmass a
   building it lacks as its garrison grows, else Trade Goods by chance, else a weighted pick.
   Changed in CP 1.60 (IW150): the chance of Trade Goods is (the wizard's cities / 4 - those on
   Trade Goods) * 20 + 5 percent instead of (cities / 8 - those) * 10 + 40.
   Changed in CP 1.60 (IW151): a settler or engineer of the wizard's standing at a tower is not
   counted as settlers on the city's landmass, and engineers there count wherever they are; the
   patch's stated aim, no settlers from a city of population 1, is not what its code does.
   Changed in CP 1.60 (IW152): the city weighs units rather than buildings while its garrison is
   under a roll of 1 to 16 on the human player's landmass and 1 to 14 elsewhere, 3 more for a
   Militarist and 3 fewer for a Perfectionist, instead of 1 to 30 and 1 to 15.
   Changed in CP 1.60 (IW153): off the human player's landmass a growing garrison has the city build
   Smithy, Builders Hall, Granary and Shrine first instead of Barracks, Builders Hall, Shrine,
   Smithy and Granary, a garrison of 3 or fewer makes it build units rather than Trade Goods, and
   settlers need a population above 4 and are favored until turn 60.
   Changed in CP 1.60 (W321AI): on the smallest land size settings the computer weighs a Ship
   Wrights Guild far above any other building.
   Changed in CP 1.60 (W335AI): a city may build a ship while the wizard has no more than (5 - land
   size) * (turn / 32) + 4 of them, at its plain weight, instead of one more each 40 turns up to
   9. */
int far AI_Choose_City_Production(int player, int city)
{
    int num_supported;
    int num_units;
    int num_choices;
    int pick;
    int build_units;  /* 1: weigh only units, 0: only buildings (and settlers, engineers, ships) */
    int need_settlers;
    int landmass;
    int garrison;
    int unit_type;
    int need_engineers;
    int producing;
    int trade_goods_chance;
    int plane;
    int x;
    int y;
    int num_cities;
    int num_trade_goods;
    int human_landmass;
    int choices[50];
    int weights[50];
    int i;

    num_trade_goods = 0;
    num_cities = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            /* BUG: a computer wizard's city chooses Trade Goods at a chance that ignores how many
               of the wizard's cities make them: 40 percent or more if it is not on Trade Goods,
               30 percent or less (none once the wizard has 4 cities) if it is. The loop tests
               `city_list[city].producing`, not city `i`'s, so `num_trade_goods` is `num_cities`
               or 0. Fixed in CP 1.60 (IW149). */
            if (city_list[city].producing == BUILDING_TRADE_GOODS)
                num_trade_goods++;
            num_cities++;
        }
    }
    trade_goods_chance = (num_cities / 8 - num_trade_goods) * 10 + 40;
    if (player == PLAYER_HUMAN)
        trade_goods_chance = 0;
    /* the human player's fortress is the first */
    if (game_turn > 200)
        human_landmass = -1;
    else
        human_landmass = square_landmass[wizard_fortresses->plane][wizard_fortresses->y][wizard_fortresses->x];
    plane = city_list[city].plane;
    x = city_list[city].x;
    y = city_list[city].y;
    List_Build_Choices(city, &num_choices, &num_supported, &num_units, choices);
    landmass = square_landmass[plane][y][x];
    /* settlers or engineers only where the wizard has none on the landmass nor under way */
    need_settlers = 1;
    need_engineers = 1;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && unit_list[i].plane == plane
            && square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == landmass) {
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)
                need_settlers = 0;
            if (unit_types[unit_list[i].unit_type].construction > 0)
                need_engineers = 0;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player && i != city) {
            producing = city_list[i].producing;
            if (producing >= PRODUCING_UNIT) {
                producing = producing - PRODUCING_UNIT;
                if (unit_types[producing].abilities & ABILITY_CREATE_OUTPOST)
                    need_settlers = 0;
                if (unit_types[producing].construction > 0)
                    need_engineers = 0;
            }
        }
    }
    garrison = Count_Units_At(x, y, plane);
    if (landmass == human_landmass) {
        if (Roll_Die(30) > garrison)
            build_units = 1;
        else
            build_units = 0;
    } else {
        if (Roll_Die(15) > garrison)
            build_units = 1;
        else
            build_units = 0;
        if (garrison > 0 && city_list[city].buildings[BUILDING_BARRACKS] == NOT_BUILT) {
            city_list[city].producing = BUILDING_BARRACKS;
            return 0;
        }
        if (garrison > 1 && city_list[city].buildings[BUILDING_BUILDERS_HALL] == NOT_BUILT) {
            city_list[city].producing = BUILDING_BUILDERS_HALL;
            return 0;
        }
        if (garrison > 2 && city_list[city].buildings[BUILDING_SHRINE] == NOT_BUILT) {
            city_list[city].producing = BUILDING_SHRINE;
            return 0;
        }
        if (garrison > 3 && city_list[city].buildings[BUILDING_SMITHY] == NOT_BUILT) {
            city_list[city].producing = BUILDING_SMITHY;
            return 0;
        }
        if (garrison > 4 && city_list[city].buildings[BUILDING_GRANARY] == NOT_BUILT) {
            city_list[city].producing = BUILDING_GRANARY;
            return 0;
        }
    }
    if (Roll_Die(100) <= trade_goods_chance) {
        city_list[city].producing = BUILDING_TRADE_GOODS;
        return 0;
    }
    for (i = 0; i < num_choices; i++) {
        if (choices[i] >= PRODUCING_UNIT) {
            weights[i] = unit_types[choices[i] - PRODUCING_UNIT].cost / 10;
            weights[i] *= weights[i];
        } else {
            weights[i] = ai_building_category_weight[building_data[choices[i]].category]
                + ai_building_objective_bonus[building_data[choices[i]].category][wizard_records[player].objective];
        }
    }
    /* BUG: whether Housing is weighed double depends not on this city's population being under
       5 but on that of the city whose index is the number of its build choices. After the loop
       above `i` is `num_choices`, so `city_list[i]` is read, not `city_list[city]`. */
    if (city_list[i].population < 5) {
        for (i = 0; i < num_choices; i++) {
            if (choices[i] == BUILDING_HOUSING)
                weights[i] *= 2;
        }
    }
    for (i = 0; i < num_choices; i++) {
        if (choices[i] >= PRODUCING_UNIT) {
            unit_type = choices[i] - PRODUCING_UNIT;
            if (unit_types[unit_type].abilities & ABILITY_CREATE_OUTPOST) {
                if (need_settlers == 1 && city_list[city].population > 2) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[BUILD_CATEGORY_EXPANSION]
                        [wizard_records[player].objective] + 10)
                        * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[unit_type].construction > 0) {
                if (need_engineers == 1) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[BUILD_CATEGORY_EXPANSION]
                        [wizard_records[player].objective] + 10)
                        * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[unit_type].transport_capacity > 0) {
                /* one ship more allowed each 40 turns, at most 9 */
                if (game_turn / 40 >= ai_num_transports && ai_num_transports <= 8)
                    weights[i] = weights[i] * (game_turn / 40 - ai_num_transports);
                else
                    weights[i] = 0;
            } else if (build_units == 0) {
                weights[i] = 0;
            } else {
                weights[i] = (ai_building_objective_bonus[BUILD_CATEGORY_UNITS]
                    [wizard_records[player].objective] + 10) * weights[i] / 10;
            }
        } else if (build_units == 1) {
            weights[i] = 0;
        }
    }
    pick = Pick_By_Weight(weights, num_choices);
    city_list[city].producing = choices[pick];
}

/* Chooses what neutral city `city` produces: Barracks until it has them, else a weighted pick of
   its build choices, fighting units while its garrison is under a random 6 to 20, else buildings.
   Changed in CP 1.60 (IW154): a neutral city builds units while its garrison is under a roll of 3
   to 27 instead of 6 to 20, and once it has Barracks and is not building units it builds Builders
   Hall and then Granary first. */
void far AI_Choose_Neutral_Production(int city)
{
    int num_supported, num_units, num_choices, pick, build_units, unused_landmass;
    int choices[50];
    int weights[50];
    int i;

    List_Build_Choices(city, &num_choices, &num_supported, &num_units, choices);
    unused_landmass = square_landmass[city_list[city].plane][city_list[city].y][city_list[city].x];
    if (Count_Units_At(city_list[city].x, city_list[city].y, city_list[city].plane) < Roll_Die(15) + 5)
        build_units = 1;
    else
        build_units = 0;
    for (i = 0; i < num_choices; i++) {
        if (choices[i] >= PRODUCING_UNIT) {
            weights[i] = unit_types[choices[i] - PRODUCING_UNIT].cost / 10;
            weights[i] *= weights[i];
        } else {
            weights[i] = ai_building_category_weight[building_data[choices[i]].category];
        }
    }
    /* no settlers (Create Outpost), ships or engineers */
    for (i = 0; i < num_choices; i++) {
        if (choices[i] >= PRODUCING_UNIT) {
            if ((unit_types[choices[i] - PRODUCING_UNIT].abilities & ABILITY_CREATE_OUTPOST)
                || unit_types[choices[i] - PRODUCING_UNIT].transport_capacity != 0
                || unit_types[choices[i] - PRODUCING_UNIT].construction != 0)
                weights[i] = 0;
            else if (build_units == 0)
                weights[i] = 0;
        } else if (build_units == 1)
            weights[i] = 0;
    }
    for (i = 0; i < num_choices; i++) {
        if (choices[i] == BUILDING_SHIP_WRIGHTS_GUILD) weights[i] = 0;
        if (choices[i] == BUILDING_MARITIME_GUILD) weights[i] = 0;
    }
    if (city_list[city].buildings[BUILDING_BARRACKS] == NOT_BUILT)
        city_list[city].producing = BUILDING_BARRACKS;
    else {
        pick = Pick_By_Weight(weights, num_choices);
        city_list[city].producing = choices[pick];
    }
}

/* Computer wizard `player` buys what its city `city` is producing if its gold exceeds the Buy
   price times a random 1 to 4 for settlers (Create Outpost), 4 to 8 for other units, 2 to 5 for a building.
   Changed in CP 1.60 (IW155): the gold a computer wizard keeps before buying grows with the city's
   size: (1 to 4 + size) times the price for a building and (4 to 8 + 4 * size) for a unit other
   than settlers, instead of 2 to 5 and 4 to 8 times. */
void far AI_Consider_Buy_Production(int player, int city)
{
    register int c = city;
    int threshold;

    if (city_list[c].producing >= PRODUCING_UNIT) {
        if (unit_types[city_list[c].producing - PRODUCING_UNIT].abilities & ABILITY_CREATE_OUTPOST)
            threshold = Roll_Die(4) * Get_Buy_Price(c);
        else
            threshold = (Roll_Die(5) + 3) * Get_Buy_Price(c);
    } else
        threshold = (Roll_Die(4) + 1) * Get_Buy_Price(c);
    if (wizard_records[player].gold > threshold)
        Buy_Production(player, c);
}

/* Grand Vizier: chooses what the human player's city `city` produces, as AI_Choose_City_Production does for a
   computer wizard's, but never Trade Goods; an outpost is left as it is.
   Changed in CP 1.60 (W212FEAT): the Grand Vizier leaves a city building a unit alone, never
   chooses units, has no buildings it builds first, and never chooses Housing in a city of
   population 5 or more. */
int far Grand_Vizier_Choose_Production(int city)
{
    int num_supported;
    int num_units;
    int num_choices;
    int pick;
    int build_units;  /* 1: weigh only units, 0: only buildings (and settlers, engineers, ships) */
    int need_settlers;
    int landmass;
    int garrison;
    int unit_type;
    int need_engineers;
    int producing;
    int plane;
    int x;
    int y;
    int player;
    int choices[50];
    int weights[50];
    int i;

    if (city_list[city].population == 0)
        return 0;
    player = 0;
    plane = city_list[city].plane;
    x = city_list[city].x;
    y = city_list[city].y;
    List_Build_Choices(city, &num_choices, &num_supported, &num_units, choices);
    landmass = square_landmass[plane][y][x];
    /* settlers or engineers only where the player has none on the landmass nor under way; ships
       are counted on the landmass alone */
    need_settlers = 1;
    need_engineers = 1;
    ai_num_transports = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && unit_list[i].plane == plane
            && square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == landmass) {
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)
                need_settlers = 0;
            if (unit_types[unit_list[i].unit_type].construction > 0)
                need_engineers = 0;
            if (unit_types[unit_list[i].unit_type].transport_capacity > 0)
                ai_num_transports++;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player && i != city) {
            producing = city_list[i].producing;
            if (producing >= PRODUCING_UNIT) {
                producing = producing - PRODUCING_UNIT;
                if (unit_types[producing].abilities & ABILITY_CREATE_OUTPOST)
                    need_settlers = 0;
                if (unit_types[producing].construction > 0)
                    need_engineers = 0;
            }
        }
    }
    garrison = Count_Units_At(x, y, plane);
    if (Roll_Die(15) > garrison)
        build_units = 1;
    else
        build_units = 0;
    if (game_turn < 20 && garrison > 1)
        build_units = 0;
    if (garrison > 0 && city_list[city].buildings[BUILDING_BARRACKS] == NOT_BUILT) {
        city_list[city].producing = BUILDING_BARRACKS;
        return 0;
    }
    if (garrison > 1 && city_list[city].buildings[BUILDING_BUILDERS_HALL] == NOT_BUILT) {
        city_list[city].producing = BUILDING_BUILDERS_HALL;
        return 0;
    }
    if (garrison > 2 && city_list[city].buildings[BUILDING_SHRINE] == NOT_BUILT) {
        city_list[city].producing = BUILDING_SHRINE;
        return 0;
    }
    if (garrison > 3 && city_list[city].buildings[BUILDING_SMITHY] == NOT_BUILT) {
        city_list[city].producing = BUILDING_SMITHY;
        return 0;
    }
    if (garrison > 4 && city_list[city].buildings[BUILDING_GRANARY] == NOT_BUILT) {
        city_list[city].producing = BUILDING_GRANARY;
        return 0;
    }
    for (i = 0; i < num_choices; i++) {
        if (choices[i] >= PRODUCING_UNIT) {
            weights[i] = unit_types[choices[i] - PRODUCING_UNIT].cost / 10;
            weights[i] *= weights[i];
        } else {
            weights[i] = ai_building_category_weight[building_data[choices[i]].category]
                + ai_building_objective_bonus[building_data[choices[i]].category][wizard_records[player].objective];
        }
    }
    /* BUG: whether Housing is weighed double depends not on this city's population being under
       5 but on that of the city whose index is the number of its build choices. After the loop
       above `i` is `num_choices`, so `city_list[i]` is read, not `city_list[city]`. */
    if (city_list[i].population < 5) {
        for (i = 0; i < num_choices; i++) {
            if (choices[i] == BUILDING_HOUSING)
                weights[i] *= 2;
        }
    }
    for (i = 0; i < num_choices; i++) {
        if (choices[i] >= PRODUCING_UNIT) {
            unit_type = choices[i] - PRODUCING_UNIT;
            if (unit_types[unit_type].abilities & ABILITY_CREATE_OUTPOST) {
                if (need_settlers == 1 && city_list[city].population > 2) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[BUILD_CATEGORY_EXPANSION]
                        [wizard_records[player].objective] + 10)
                        * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[unit_type].construction > 0) {
                if (need_engineers == 1) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[BUILD_CATEGORY_EXPANSION]
                        [wizard_records[player].objective] + 10)
                        * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[unit_type].transport_capacity > 0) {
                /* one ship more allowed each 30 turns, at most 11 */
                if (game_turn / 30 >= ai_num_transports && ai_num_transports <= 10)
                    weights[i] = weights[i] * (game_turn / 30 - ai_num_transports);
                else
                    weights[i] = 0;
            } else if (build_units == 0) {
                weights[i] = 0;
            } else {
                weights[i] = (ai_building_objective_bonus[BUILD_CATEGORY_UNITS]
                    [wizard_records[player].objective] + 10) * weights[i] / 10;
            }
        } else if (build_units == 1) {
            weights[i] = 0;
        }
    }
    pick = Pick_By_Weight(weights, num_choices);
    city_list[city].producing = choices[pick];
}
