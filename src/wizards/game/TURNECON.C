/*
 * The economy of a turn: production, income and upkeep, with the units and spells lost for want of
 * gold or mana; cities' growth, casting skill, research, healing, and what the Enchantments do.
 */
#include "GLOBALS.H"
char far *unit_heal_divisors; /* per unit_list record: heals 1/n of its hits (20 in the field, 10 in a city,
                                 6 with an Animists' Guild); 66 once a Healer healed it */
char unused_CA6A[10];

/* Recomputes the economy of every city (Update_City_Economy): when a game is loaded, when the human
   chooses a tax rate, and at the start and end of each turn. */
void far Update_All_City_Economies(void)
{
    int city;

    for (city = 0; city < city_count; city++) {
        Update_City_Economy(city);
    }
}

/* Empties the End of Turn Summary's logs, ready for the events of a new game or a new turn. */
void far Clear_End_Of_Turn_Summary(void)
{
    num_disbanded_units = 0;
    num_killed_units = 0;
    num_unit_spells_dissipated = 0;
    num_city_spells_dissipated = 0;
    global_spells_dissipated = 0;
    num_grown_cities = 0;
    num_city_deaths = 0;
    destroyed_buildings_count = 0;
    num_deserted_outposts = 0;
    num_grown_outposts = 0;
}

/*
 * Adds a city's production for the turn to what it is producing and, once that reaches its cost,
 * finishes the building or unit and sets the next (-4: the computer or Grand Vizier chooses).
 * Changed in CP 1.60 (W212FEAT): under the Grand Vizier a human player's city that finishes a unit
 * goes on building that unit instead of choosing anew.
 * Changed in CP 1.60 (W473FEAT): a city builds a unit while there are fewer than 1980 units instead
 * of 1000.
 */
void far Advance_City_Production(int city)
{
    int garrison[MAX_STACK_UNITS];
    char city_name[20];
    int garrison_count;
    int cost;

    cost = City_Production_Cost(city);
    if (city_list[city].population <= 0) {
        return;
    }
    if (city_list[city].producing < PRODUCING_UNIT) {
        if (city_list[city].producing < BUILDING_BARRACKS) {
            /* Trade Goods and Housing (or nothing) never finish; a computer wizard chooses again */
            if (city_list[city].owner != PLAYER_HUMAN) {
                city_list[city].producing = PRODUCING_COMPUTER_CHOOSES;
            }
        } else {
            /* the neutral player builds buildings at half speed */
            city_list[city].production_accumulated = city_list[city].production_accumulated +
                (city_list[city].owner == PLAYER_NEUTRAL ? city_list[city].production / 2 : city_list[city].production);
            if (city_list[city].production_accumulated >= cost) {
                /* BUG: a building sold or destroyed and finished again in the same turn becomes a
                   ghost: it shows in the city, but most of its effects and its maintenance do not
                   apply, and it is not offered to build again. Its state is still 2 here, since
                   Clear_Sold_Buildings runs after Advance_Cities, so += 1 makes it 3, which the tests
                   for a built building (1 or 0) miss and Clear_Sold_Buildings does not clear.
                   Fixed in CP 1.60 (W210FIX). */
                if (city_list[city].buildings[city_list[city].producing] < REPLACED) {
                    city_list[city].buildings[city_list[city].producing] = BUILT;
                    if (building_data[city_list[city].producing].replaces != -1) {
                        city_list[city].buildings[building_data[city_list[city].producing].replaces] = REPLACED;
                    }
                } else {
                    city_list[city].buildings[city_list[city].producing] += 1;
                }
                if (city_list[city].producing == BUILDING_ORACLE && city_list[city].owner == PLAYER_HUMAN) {
                    Explore_Scouting_Range(city_list[city].x, city_list[city].y, city_list[city].plane, 6);
                }
                city_list[city].num_buildings++;
                city_list[city].production_accumulated = 0;
                if (city_list[city].owner == PLAYER_HUMAN) {
                    if (num_production_reports < MAX_REPORT_ITEMS) {
                        production_reports[num_production_reports].city = city;
                        production_reports[num_production_reports].producing = city_list[city].producing;
                        num_production_reports++;
                    }
                    if (grand_vizier == 1) {
                        city_list[city].producing = PRODUCING_COMPUTER_CHOOSES;
                    } else {
                        city_list[city].producing = BUILDING_HOUSING;
                    }
                } else {
                    city_list[city].producing = PRODUCING_COMPUTER_CHOOSES;
                }
            }
        }
    } else {
        city_list[city].production_accumulated = city_list[city].production_accumulated + city_list[city].production;
        if (city_list[city].production_accumulated >= cost) {
            if (unit_count + 1 < MAX_UNITS) {
                /* BUG: a city that finishes a unit while there are more than 950 units (a computer
                   wizard's city) or 980 (anyone's) loses the unit and its production, without the
                   warning below. Add_Unit refuses the unit and returns 0, which is not tested, and
                   Make_Room_In_Group then works on the last unit already there. */
                /* BUG: when Settlers take the last thousand people of a city, the next city in city_list
                   loses the production it had saved up and skips the turn's growth and production.
                   Add_Unit has removed the city, moving the next into its place, which the rest of this
                   routine then works on. */
                Add_Unit(city_list[city].producing - PRODUCING_UNIT, city_list[city].owner,
                         city_list[city].x, city_list[city].y, city_list[city].plane, city);
                Make_Room_In_Group(unit_count - 1);
                List_City_Garrison(city, &garrison_count, garrison);
                if (city_list[city].owner != PLAYER_HUMAN || grand_vizier == 1) {
                    city_list[city].producing = PRODUCING_COMPUTER_CHOOSES;
                }
            } else if (city_list[city].owner == PLAYER_HUMAN) {
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_PRODUCTION_TOO_MANY_UNITS, 1,
                    MESSAGE_RECORD_SIZE);
                Far_String_Copy(city_name, 0, city_list[city].name);
                strcat(message_buffer, city_name);
                strcat(message_buffer, ". You must disband some units if you wish to build or summon any more.");
                Show_Warning(message_buffer);
                if (city_list[city].owner == PLAYER_HUMAN && grand_vizier == 0) {
                    city_list[city].producing = BUILDING_TRADE_GOODS;
                } else {
                    city_list[city].producing = PRODUCING_COMPUTER_CHOOSES;
                }
            } else {
                city_list[city].producing = PRODUCING_COMPUTER_CHOOSES;
            }
            city_list[city].production_accumulated = 0;
        }
    }
    if (city_list[city].owner == PLAYER_HUMAN && grand_vizier == 1 &&
        city_list[city].producing == PRODUCING_COMPUTER_CHOOSES) {
        Grand_Vizier_Choose_Production(city);
    }
}

/* Adds each wizard's gold income for the turn to its gold (0 to 32000): 10 per Noble hero, its
   cities' gold less maintenance, and half the surplus food its units do not eat. */
void far Collect_Gold_Income(void)
{
    int surplus;
    int gold[NUM_PLAYERS];
    int food[NUM_PLAYERS];
    int food_upkeep[NUM_PLAYERS];
    int i;
    int j;

    for (i = 0; i < num_players; i++) {
        gold[i] = 0;
        food[i] = 0;
        for (j = 0; j < MAX_HIRED_HEROES; j++) {
            if (wizard_records[i].heroes[j].unit_idx > -1 &&
                (hero_stats[i][unit_list[wizard_records[i].heroes[j].unit_idx].unit_type].abilities &
                 HERO_NOBLE) > 0) {
                gold[i] += 10;
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner > PLAYER_NONE) {
            gold[city_list[i].owner] = gold[city_list[i].owner] + city_list[i].gold -
                city_list[i].maintenance;
            surplus = city_list[i].food - city_list[i].population;
            if (surplus < 0) {
                surplus = 0;
            }
            food[city_list[i].owner] = food[city_list[i].owner] + surplus;
        }
    }
    All_Armies_Food_Upkeep(food_upkeep);
    for (i = 0; i < num_players; i++) {
        food[i] = (food[i] - food_upkeep[i]) / 2;
        if (food[i] < 0) {
            food[i] = 0;
        }
        if (gold[i] + food[i] > TREASURY_LIMIT - wizard_records[i].gold) {
            wizard_records[i].gold = TREASURY_LIMIT;
        } else {
            wizard_records[i].gold += gold[i] + food[i];
        }
        if (wizard_records[i].gold < 0) {
            wizard_records[i].gold = 0;
        }
    }
}

/* Gives each wizard not banished (casting Spell of Return) its turn's power income:
   research toward its spell, mana (up to 32000) and casting skill points, half again for Archmage. */
void far Collect_Mana_Research_Skill(void)
{
    int skill;
    int mana;
    int research;
    int i;

    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].casting_spell == SPELL_SPELL_OF_RETURN) {
            continue;
        }
        Mana_Research_Skill_Income(&mana, &research, &skill, i);
        if (wizard_records[i].research_left > research) {
            wizard_records[i].research_left = wizard_records[i].research_left - research;
        } else {
            wizard_records[i].research_left = 0;
        }
        if (TREASURY_LIMIT - wizard_records[i].mana < mana) {
            wizard_records[i].mana = TREASURY_LIMIT;
        } else {
            wizard_records[i].mana += mana;
        }
        wizard_records[i].skill_points = wizard_records[i].skill_points +
            (wizard_records[i].archmage > 0 ? (long)skill * 3 / 2 : (long)skill);
    }
}

/* Pays each wizard's gold and mana upkeep for the turn (down to 0); the human wizard first disbands
   the units it cannot feed or pay, and dissipates the spells and fantastic units it cannot sustain.
   Changed in CP 1.60 (W530AI): computer wizards pay their gold and mana upkeep at their
   difficulty's upkeep percent. */
void far Pay_Upkeep(void)
{
    int food_upkeep;
    int gold_upkeep[NUM_PLAYERS];
    int mana_upkeep[NUM_PLAYERS];
    int food_surplus[NUM_PLAYERS];
    int i;

    for (i = 0; i < NUM_PLAYERS; i++) {
        food_surplus[i] = 0;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner > PLAYER_NONE && city_list[i].food > city_list[i].population) {
            food_surplus[city_list[i].owner] += city_list[i].food - city_list[i].population;
        }
    }
    for (i = 0; i < num_players; i++) {
        food_upkeep = Army_Food_Upkeep(i);
        if (food_surplus[i] < food_upkeep && i == PLAYER_HUMAN) {
            Disband_Units_For_Food(i, food_surplus[i], food_upkeep);
        }
        gold_upkeep[i] = Army_Gold_Upkeep(i);
        if (gold_upkeep[i] > wizard_records[i].gold && i == PLAYER_HUMAN) {
            gold_upkeep[i] = Disband_Units_For_Gold(i, gold_upkeep[i]);
        }
        wizard_records[i].gold = wizard_records[i].gold - gold_upkeep[i];
        if (wizard_records[i].gold < 0) {
            wizard_records[i].gold = 0;
        }
        mana_upkeep[i] = Total_Mana_Upkeep(i);
        if (mana_upkeep[i] > wizard_records[i].mana && i == PLAYER_HUMAN) {
            mana_upkeep[i] = Dissipate_For_Mana_Upkeep(i, mana_upkeep[i]);
        }
        wizard_records[i].mana = wizard_records[i].mana - mana_upkeep[i];
        if (wizard_records[i].mana < 0) {
            wizard_records[i].mana = 0;
        }
    }
}

/* Disbands a wizard's normal units (not fantastic, heroes or ships), newest first, until its
   cities' food surplus feeds the rest; a Wind Walking unit's passengers drown with it. */
void far Disband_Units_For_Food(int player, int food_surplus, int food_upkeep)
{
    int passengers[MAX_STACK_UNITS];
    int passenger_count;
    int j;
    int i;

    for (i = unit_count - 1; i > -1 && food_upkeep > food_surplus; i--) {
        if (unit_list[i].owner != player) {
            continue;
        }
        /* BUG: an undead unit, which eats no food, can be disbanded for lack of food, and is
           counted as one food saved. Army_Food_Upkeep leaves out units with MUTATION_UNDEAD, but
           this loop does not pass over them. */
        if (unit_types[unit_list[i].unit_type].abilities & ABILITY_FANTASTIC) {
            continue;
        }
        if (unit_list[i].unit_type <= UNIT_HERO_CHOSEN) {  /* a hero */
            continue;
        }
        if (unit_types[unit_list[i].unit_type].transport_capacity != 0) {
            continue;
        }
        food_upkeep--;
        List_Wind_Walking_Passengers(i, &passenger_count, passengers);
        if (passenger_count > 0) {
            for (j = 0; j < passenger_count; j++) {
                /* BUG: each unit that drowns with a disbanded Wind Walking unit counts as one food
                   saved, whether it eats food or not, and the End of Turn Summary lists the disbanded
                   unit's type as drowned in its place. The test and the log read unit i, not
                   passengers[j]. Fixed in CP 1.60 (W363FIX). */
                if (!(unit_types[unit_list[i].unit_type].abilities & ABILITY_FANTASTIC) &&
                    unit_list[i].unit_type > UNIT_HERO_CHOSEN) {
                    food_upkeep--;
                }
                if (num_disbanded_units < MAX_REPORT_ITEMS && player == PLAYER_HUMAN) {
                    disbanded_units[num_disbanded_units].unit_type = unit_list[i].unit_type;
                    disbanded_units[num_disbanded_units].reason = DISBANDED_DROWNED;
                    num_disbanded_units++;
                }
                Remove_Unit(passengers[j], REMOVE_KILLED);
            }
        }
        if (num_disbanded_units < MAX_REPORT_ITEMS && player == PLAYER_HUMAN) {
            disbanded_units[num_disbanded_units].unit_type = unit_list[i].unit_type;
            disbanded_units[num_disbanded_units].reason = DISBANDED_NO_FOOD;
            num_disbanded_units++;
        }
        Remove_Unit(i, REMOVE_DISMISSED);
    }
}

/* Disbands a wizard's units that cost gold (not fantastic units or ships), newest first, while
   its gold falls short of gold_upkeep; returns the gold upkeep still owed.
   Changed in CP 1.60 (W434FEAT): heroes are never disbanded for lack of gold. */
int far Disband_Units_For_Gold(int player, int gold_upkeep)
{
    int passengers[MAX_STACK_UNITS];
    int unit_upkeep;
    int passenger_count;
    int j;
    int i;

    for (i = unit_count - 1; i > -1 && wizard_records[player].gold < gold_upkeep; i--) {
        if (unit_list[i].owner != player) {
            continue;
        }
        if (unit_types[unit_list[i].unit_type].abilities & ABILITY_FANTASTIC) {
            continue;
        }
        if (unit_types[unit_list[i].unit_type].transport_capacity != 0) {
            continue;
        }
        unit_upkeep = Unit_Gold_Upkeep(i);
        if (unit_upkeep <= 0) {
            continue;
        }
        gold_upkeep -= unit_upkeep;
        List_Wind_Walking_Passengers(i, &passenger_count, passengers);
        if (passenger_count > 0) {
            for (j = 0; j < passenger_count; j++) {
                gold_upkeep -= Unit_Gold_Upkeep(passengers[j]);
                if (num_disbanded_units < MAX_REPORT_ITEMS && player == PLAYER_HUMAN) {
                    disbanded_units[num_disbanded_units].unit_type = unit_list[passengers[j]].unit_type;
                    disbanded_units[num_disbanded_units].reason = DISBANDED_DROWNED;
                    num_disbanded_units++;
                }
                Remove_Unit(passengers[j], REMOVE_KILLED);
            }
        }
        if (num_disbanded_units < MAX_REPORT_ITEMS && unit_list[i].owner == PLAYER_HUMAN) {
            disbanded_units[num_disbanded_units].unit_type = unit_list[i].unit_type;
            disbanded_units[num_disbanded_units].reason = DISBANDED_NO_GOLD;
            num_disbanded_units++;
        }
        Remove_Unit(i, REMOVE_DISMISSED);
    }
    return gold_upkeep;
}

/* While a wizard's mana falls short of mana_upkeep, dissipates in random order its unit spells,
   city spells, enchantments and fantastic units, each kind once; returns the mana upkeep still owed. */
int far Dissipate_For_Mana_Upkeep(int player, int mana_upkeep)
{
    int i;
    int done[4];
    int tries;
    int kind;

    tries = 0;
    for (i = 0; i < 4; i++) {
        done[i] = 0;
    }
    while (wizard_records[player].mana < mana_upkeep && tries < 4) {
        tries++;
        /* a random kind, or the next one not yet dissipated */
        for (kind = Roll_Die(4) - 1; done[kind] > 0; kind = (kind + 1) % 4) {
        }
        switch (kind) {
        case 0:
            mana_upkeep = Dissipate_Unit_Spells(player, mana_upkeep);
            done[0] = 1;
            break;
        case 1:
            mana_upkeep = Dissipate_City_Spells(player, mana_upkeep);
            done[1] = 1;
            break;
        case 2:
            mana_upkeep = Dissipate_Enchantments(player, mana_upkeep);
            done[2] = 1;
            break;
        case 3:
            mana_upkeep = Dissipate_Fantastic_Units(player, mana_upkeep);
            done[3] = 1;
            break;
        }
    }
    return mana_upkeep;
}

/* Dissipates a wizard's fantastic units, newest first, while its mana falls short of mana_upkeep
   (their upkeep halved for Channeler); returns the mana upkeep still owed. */
int far Dissipate_Fantastic_Units(int player, int mana_upkeep)
{
    int passengers[MAX_STACK_UNITS];
    int passenger_count;
    int j;
    int divisor;
    int i;

    if (wizard_records[player].channeler > 0) {
        divisor = 2;
    } else {
        divisor = 1;
    }
    /* BUG: a fantastic unit can be listed as dissipated in the End of Turn Summary without being
       lost, its upkeep struck from what is owed, or listed twice. The loop starts at unit_count, one
       past the last unit, where Far_Delete_Record (Delete_Dead_Units) leaves a copy of the record
       now last: if that is one of the wizard's fantastic units, the copy is dissipated first. */
    for (i = unit_count; i > -1 && wizard_records[player].mana < mana_upkeep; i--) {
        if (unit_list[i].owner != player) {
            continue;
        }
        if (!(unit_types[unit_list[i].unit_type].abilities & ABILITY_FANTASTIC)) {
            continue;
        }
        mana_upkeep -= Unit_Mana_Upkeep(i) / divisor;
        List_Wind_Walking_Passengers(i, &passenger_count, passengers);
        if (passenger_count > 0) {
            for (j = 0; j < passenger_count; j++) {
                mana_upkeep -= Unit_Mana_Upkeep(passengers[j]) / divisor;
                if (num_disbanded_units < MAX_REPORT_ITEMS && player == PLAYER_HUMAN) {
                    disbanded_units[num_disbanded_units].unit_type = unit_list[passengers[j]].unit_type;
                    disbanded_units[num_disbanded_units].reason = DISBANDED_DROWNED;
                    num_disbanded_units++;
                }
                Remove_Unit(passengers[j], REMOVE_KILLED);
            }
        }
        if (num_disbanded_units < MAX_REPORT_ITEMS && player == PLAYER_HUMAN) {
            disbanded_units[num_disbanded_units].unit_type = unit_list[i].unit_type;
            disbanded_units[num_disbanded_units].reason = DISBANDED_NO_MANA;
            num_disbanded_units++;
        }
        Remove_Unit(i, REMOVE_DISMISSED);
    }
    return mana_upkeep;
}

/* While a wizard lacks the mana for upkeep, dissipates its city spells city by city, logging
   the cities for the End of Turn Summary; returns the mana upkeep still owed. */
int far Dissipate_City_Spells(int player, int mana_upkeep)
{
    int city;
    int spells_upkeep;
    signed char far *spells;
    int divisor;
    int i;

    if (wizard_records[player].channeler > 0) {
        divisor = 2;
    } else {
        divisor = 1;
    }
    for (city = 0; city < city_count && wizard_records[player].mana < mana_upkeep; city++) {
        spells_upkeep = City_Spells_Upkeep(city, player) / divisor;
        if (spells_upkeep > 0) {
            mana_upkeep -= spells_upkeep;
            spells = city_list[city].city_spells;
            for (i = 0; i < NUM_CITY_SPELLS; i++) {
                if (spells[i] == player + 1) {
                    spells[i] = 0;
                }
            }
            if (player == PLAYER_HUMAN && num_city_spells_dissipated < MAX_REPORT_ITEMS) {
                city_spells_dissipated[num_city_spells_dissipated] = city;
                num_city_spells_dissipated += 1;
            }
        }
    }
    return mana_upkeep;
}

/* Dissipates all of a wizard's global enchantments for lack of mana for upkeep (logged for the
   End of Turn Summary); returns the mana upkeep still owed. */
int far Dissipate_Enchantments(int player, int mana_upkeep)
{
    int enchantments_upkeep;
    signed char *enchantments;
    int divisor;
    int i;

    if (wizard_records[player].channeler > 0) {
        divisor = 2;
    } else {
        divisor = 1;
    }
    enchantments_upkeep = Enchantments_Upkeep(player) / divisor;
    if (enchantments_upkeep > 0) {
        mana_upkeep -= enchantments_upkeep;
        enchantments = wizard_records[player].enchantments;
        for (i = 0; i < NUM_GLOBAL_ENCHANTMENTS; i++) {
            if ((int)enchantments[i] > 0) {  /* without the cast Borland compares a byte, not the original's word */
                enchantments[i] = 0;
            }
        }
        if (player == PLAYER_HUMAN) {
            global_spells_dissipated = 1;
        }
    }
    return mana_upkeep;
}

/* While a wizard lacks the mana for upkeep, dissipates its units' enchantments unit by unit,
   logging the units for the End of Turn Summary; returns the mana upkeep still owed. */
int far Dissipate_Unit_Spells(int player, int mana_upkeep)
{
    int unit;
    int spells_upkeep;
    int unused;
    int divisor;

    if (wizard_records[player].channeler > 0) {
        divisor = 2;
    } else {
        divisor = 1;
    }
    unused = 0x95D0;
    for (unit = 0; unit < unit_count && wizard_records[player].mana < mana_upkeep; unit++) {
        if (unit_list[unit].owner != player) {
            continue;
        }
        /* a fantastic unit's own upkeep stays; only its enchantments' goes */
        /* BUG: the Chosen or an undead fantastic unit with no enchantments is listed as
           dissipated, and mana it goes on costing is struck from what is owed; a Conjurer's
           fantastic unit keeps enchantments that cost under about a quarter of its own upkeep.
           Unit_Mana_Upkeep counts the Chosen's upkeep, half again for an undead fantastic unit
           and Conjurer's cut to 3/4, but only a fantastic unit's plain unit_types upkeep is
           taken back out. */
        spells_upkeep = Unit_Mana_Upkeep(unit) / divisor;
        if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_FANTASTIC) {
            spells_upkeep -= unit_types[unit_list[unit].unit_type].upkeep / divisor;
        }
        if (spells_upkeep > 0) {
            mana_upkeep -= spells_upkeep;
            unit_list[unit].enchantments = 0;
            /* the original's test: the widened char has bit 0x4000 only when stasis bit 0x80 is set,
               and the byte stored back is unchanged */
            if (unit_list[unit].mutations & 0x4000) {
                unit_list[unit].mutations = unit_list[unit].mutations ^ 0x4000;
            }
            if (player == PLAYER_HUMAN && num_unit_spells_dissipated < MAX_REPORT_ITEMS) {
                unit_spells_dissipated[num_unit_spells_dissipated] = unit;
                num_unit_spells_dissipated += 1;
            }
        }
    }
    return mana_upkeep;
}

/* How much gold the human player lacks for its units' upkeep, counting its treasury and its
   cities' gold (before maintenance); 0 if none. Nothing calls it. */
int far Unused_Gold_Upkeep_Shortfall(void)
{
    int upkeep;
    int city_gold;
    int i;

    city_gold = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == PLAYER_HUMAN) {
            city_gold += city_list[i].gold;
        }
    }
    upkeep = Army_Gold_Upkeep(PLAYER_HUMAN);
    if (city_gold + wizard_records[PLAYER_HUMAN].gold < upkeep) {
        return upkeep - city_gold - wizard_records[PLAYER_HUMAN].gold;
    } else {
        return 0;
    }
}

/* How much mana the human player lacks for its mana upkeep, counting its mana reserve and its
   power's mana share this turn; 0 if none. Nothing calls it. */
int far Unused_Mana_Upkeep_Shortfall(void)
{
    int mana_income;
    int upkeep;

    Compute_Wizards_Power();
    mana_income = wizard_records[PLAYER_HUMAN].mana_percent * wizard_records[PLAYER_HUMAN].power / 100;
    upkeep = Total_Mana_Upkeep(PLAYER_HUMAN);
    if (mana_income + wizard_records[PLAYER_HUMAN].mana < upkeep) {
        return upkeep - mana_income - wizard_records[PLAYER_HUMAN].mana;
    } else {
        return 0;
    }
}

/*
 * At turn's end each city grows or shrinks (an outpost becomes a hamlet or is deserted), Pestilence
 * kills, it produces, and its Consecration, Stream of Life, Chaos Rift, Gaia's Blessing and
 * Nightshade act; the human's changes go to the End of Turn Summary.
 * Changed in CP 1.60 (IW132, W213FEAT): a city growing to its next size keeps the population past
 * the thousand instead of starting again from 0.
 */
void far Advance_Cities(void)
{
    int city;
    int growth;
    int min_farmers;
    int extra_farmers;  /* farmers beyond the minimum, kept as the city grows */

    for (city = 0; city < city_count; city++) {
        if (city_list[city].population == 0) {  /* an outpost */
            if (city_list[city].population_tens <= 0) {
                if (city_list[city].owner == PLAYER_HUMAN && num_deserted_outposts < MAX_REPORT_ITEMS) {
                    Far_String_Copy(deserted_outpost_names[num_deserted_outposts], 0, city_list[city].name);
                    num_deserted_outposts += 1;
                }
                Remove_City(city);
                /* BUG: when an outpost is deserted, the next city skips this turn's growth,
                   Pestilence and production, and if it has 100 or more people beyond its thousands it
                   drops to a hamlet of 1, which for the human shows as a grown outpost. Remove_City
                   moves the next city down into this slot, which is then tested below as an outpost. */
            }
            if (city_list[city].population_tens >= 10) {
                city_list[city].population = 1;
                city_list[city].size = CITY_HAMLET;
                city_list[city].farmers = City_Minimum_Farmers(city);
                Update_City_Economy(city);
                if (city_list[city].owner == PLAYER_HUMAN && num_grown_outposts < MAX_REPORT_ITEMS) {
                    grown_outposts[num_grown_outposts] = city;
                    num_grown_outposts += 1;
                }
            }
        } else {
            growth = City_Population_Growth(city);
            city_list[city].population_tens += growth;
            if (city_list[city].population_tens >= 100 && city_list[city].population < MAX_CITY_POPULATION) {
                extra_farmers = City_Minimum_Farmers(city);
                extra_farmers = city_list[city].farmers - extra_farmers;
                city_list[city].population += 1;
                city_list[city].population_tens = 0;
                min_farmers = City_Minimum_Farmers(city);
                city_list[city].farmers = min_farmers + extra_farmers;
                if (city_list[city].farmers > city_list[city].population) {
                    city_list[city].farmers = city_list[city].population;
                }
                city_list[city].size = (city_list[city].population + 3) / 4;
                if (city_list[city].size > CITY_CAPITAL) {
                    city_list[city].size = CITY_CAPITAL;
                }
                /* BUG: a neutral village of 8 that grows (only on Impossible) becomes a town of 8.
                   The size was set from the population of 9 before this cap. Fixed in
                   CP 1.60 (W522FIX). */
                if (city_list[city].owner == PLAYER_NEUTRAL && city_list[city].population > 8) {
                    city_list[city].population = 8;
                }
                if (city_list[city].owner == PLAYER_HUMAN && num_grown_cities < MAX_REPORT_ITEMS) {
                    grown_cities[num_grown_cities] = city;
                    num_grown_cities += 1;
                }
            }
            if (city_list[city].population_tens < 0) {
                if (city_list[city].population > 1) {
                    city_list[city].population -= 1;
                    /* BUG: a city that starves down to 21 to 24 gets size 6, past a capital, and is
                       named a Summoning Circle. The size is not capped at 5 here as on growth above.
                       Fixed in CP 1.60 (W605FIX). */
                    city_list[city].size = (city_list[city].population + 3) / 4;
                    if (city_list[city].owner == PLAYER_HUMAN && num_city_deaths < MAX_REPORT_ITEMS) {
                        city_deaths[num_city_deaths] = city;
                        num_city_deaths++;
                    }
                    city_list[city].population_tens = city_list[city].population_tens + 100;
                } else {
                    city_list[city].population_tens = 5;
                }
            }
            if (city_list[city].city_spells[CITY_SPELL_PESTILENCE] > 0 &&
                city_list[city].population > Roll_Die(10)) {
                /* BUG: a city that Pestilence shrinks below its size (a village of 5 to 4) keeps
                   the larger size and name. Unlike a death from hunger, the size is not set anew. */
                city_list[city].population -= 1;
                if (city_list[city].owner == PLAYER_HUMAN && num_city_deaths < MAX_REPORT_ITEMS) {
                    city_deaths[num_city_deaths] = city;
                    num_city_deaths++;
                }
            }
            Advance_City_Production(city);
        }
        if (city_list[city].city_spells[CITY_SPELL_CONSECRATION] > 0) {
            Apply_Consecration(city);
        }
        if (city_list[city].city_spells[CITY_SPELL_STREAM_OF_LIFE] > 0) {
            Stream_Of_Life_Heal_Garrison(city);
        }
        if (city_list[city].city_spells[CITY_SPELL_CHAOS_RIFT] > 0) {
            /* BUG: a Chaos Rift on an outpost razes it at the turn's end, and the next city in the list
               then skips this turn's growth, Pestilence and production. Damage_City removes an outpost
               whatever the damage, which moves the next city down into this slot, and the loop goes on
               past it. */
            Chaos_Rift_Strike_City(city);
        }
        if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] > 0) {
            Gaias_Blessing_Restore_Land(city);
        }
        if (city_list[city].city_spells[CITY_SPELL_NIGHTSHADE] > 0) {
            Nightshade_Dispel_City_Spells(city);
        }
    }
    Count_Volcanoes();
}

/*
 * Returns the casting skill the player's heroes add this turn: half the Caster mana of each hero
 * standing at the player's fortress.
 */
int far Hero_Caster_Skill_Bonus(int player)
{
    int bonus;
    int total;
    int slot;

    bonus = 0;  /* never read before it is set again */
    total = 0;
    for (slot = 0; slot < MAX_HIRED_HEROES; slot++) {
        if (wizard_records[player].heroes[slot].unit_idx > -1 &&
            unit_list[wizard_records[player].heroes[slot].unit_idx].x == wizard_fortresses[player].x &&
            unit_list[wizard_records[player].heroes[slot].unit_idx].y == wizard_fortresses[player].y &&
            unit_list[wizard_records[player].heroes[slot].unit_idx].plane == wizard_fortresses[player].plane) {
            Load_Battle_Unit(wizard_records[player].heroes[slot].unit_idx, battle_unit);
            bonus = battle_unit->caster / 2;
            total += bonus;
        }
    }
    return total;
}

/*
 * At turn's end puts each wizard's unspent casting skill, with its heroes' Caster bonus, and mana into
 * the spell being cast (only the Time Stop caster's while it lasts), finishing it early from next
 * turn's skill, then refills skill.
 */
void far Advance_Spell_Casting(void)
{
    int i;
    int spent;

    for (i = 0; i < num_players; i++) {
        if (time_stop_player != 0 && i + 1 != time_stop_player) {
            continue;
        }
        wizard_records[i].skill_left += Hero_Caster_Skill_Bonus(i);
        wizard_records[i].skill = Calculate_Wizard_Skill(i);
        if (wizard_records[i].casting_spell > 0) {
            if (wizard_records[i].skill_left > wizard_records[i].mana) {
                spent = wizard_records[i].mana;
            } else {
                spent = wizard_records[i].skill_left;
            }
            if (wizard_records[i].casting_cost_left < spent) {
                spent = wizard_records[i].casting_cost_left;
            }
            if (i == PLAYER_HUMAN || wizard_records[i].casting_spell != SPELL_SPELL_OF_RETURN) {
                wizard_records[i].casting_cost_left -= spent;
                wizard_records[i].mana -= spent;
            } else {
                /* a rival's Spell of Return takes its whole skill, whatever mana it has */
                wizard_records[i].casting_cost_left -= wizard_records[i].skill;
                if (wizard_records[i].casting_cost_left < 0) {
                    wizard_records[i].casting_cost_left = 0;
                }
                wizard_records[i].mana -= wizard_records[i].skill;
                if (wizard_records[i].mana < 0) {
                    wizard_records[i].mana = 0;
                }
            }
            spent = 0;
            wizard_records[i].skill_left = 0;
            if (wizard_records[i].casting_cost_left > 0) {
                /* if next turn's skill would finish the spell, finish it now on that skill */
                if (wizard_records[i].skill > wizard_records[i].mana) {
                    spent = wizard_records[i].mana;
                } else {
                    spent = wizard_records[i].skill;
                }
                if (wizard_records[i].casting_cost_left < spent) {
                    spent = wizard_records[i].casting_cost_left;
                }
                if (wizard_records[i].casting_cost_left - spent == 0) {
                    wizard_records[i].casting_cost_left -= spent;
                    wizard_records[i].mana -= spent;
                    wizard_records[i].skill_left = -spent;
                }
            }
        }
        if (wizard_records[i].skill_left < 0) {
            wizard_records[i].skill_left += wizard_records[i].skill;
        } else {
            wizard_records[i].skill_left = wizard_records[i].skill;
        }
    }
}

/*
 * At turn's end rolls, by Fame, each wizard with a fortress and not banished for the merchant's item
 * (the human only), for mercenaries to hire and for a hero to hire; computer wizards decide themselves.
 * Changed in CP 1.60 (IW099): it passes the number of heroes a computer wizard has on to
 * AI_Hire_Hero.
 * Changed in CP 1.60 (W473FEAT, W499FIX, W518FIX): mercenaries and heroes are offered while there
 * are fewer than 1980 units, instead of 947 and 1000.
 */
void far Roll_Merchant_And_Hire_Offers(void)
{
    int k;
    int fame;
    int unit_type;
    int hero_slot;
    int x;
    int y;
    int plane;
    int count;
    int cost;
    int level;
    int hired;
    int price;
    int spell_books[NUM_BOOK_REALMS];
    int chance;
    int i;

    /* the merchant's item may be of any realm */
    for (k = 0; k < REALM_ARCANE; k++) {
        spell_books[k] = 12;
    }
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].casting_spell == SPELL_SPELL_OF_RETURN || wizard_fortresses[i].active == 0) {
            continue;
        }
        if (i == PLAYER_HUMAN) {
            /* BUG: the computer wizards' chances of mercenaries and heroes go by the human's Fame, or
               by a value never set while the human is banished. fame is only set here, for i == PLAYER_HUMAN.
               Fixed in CP 1.60 (IW134). */
            fame = Wizard_Fame(i);
            chance = fame / 25 + 2;
            if (wizard_records[i].famous > 0) {
                chance *= 2;
            }
            if (chance > 10) {
                chance = 10;
            }
            if (Roll_Die(100) <= chance) {
                merchant_item = Create_Random_Item(ANY_ITEM, spell_books, 0);
                /* the merchant comes only to a wizard with thrice the item's cost; Show_Merchant_Offer
                   works out the price again, so the halved price here is never used */
                price = item_list[merchant_item].cost * 3;
                if (wizard_records[PLAYER_HUMAN].gold >= price) {
                    if (wizard_records[PLAYER_HUMAN].charismatic > 0) {
                        price /= 2;
                    }
                    Set_Mouse_Regions(1, standard_mouse_regions);
                    Show_Merchant_Offer();
                    Set_Mouse_Regions(1, &standard_mouse_regions[2]);
                } else {
                    Destroy_Item(merchant_item);
                }
            }
        }
        if (unit_count >= MAX_UNITS_FOR_COMPUTER - 3) {
            continue;
        }
        chance = fame / 20 + 1;
        if (wizard_records[i].famous > 0) {
            chance *= 2;
        }
        if (chance > 10) {
            chance = 10;
        }
        if (i > PLAYER_HUMAN) {
            chance += 10;
        }
        if (Roll_Die(100) <= chance) {
            unit_type = 0;
            Pick_Mercenary_Offer(i, &x, &y, &plane, &count, &unit_type, &cost, &level);
            /* the mercenaries arrive at the wizard's fortress */
            x = wizard_fortresses[i].x;
            y = wizard_fortresses[i].y;
            plane = wizard_fortresses[i].plane;
            if (count > 0 && unit_count + count < MAX_UNITS && wizard_records[i].gold >= cost) {
                hired = 1;
                if (i == PLAYER_HUMAN) {
                    Set_Mouse_Regions(1, standard_mouse_regions);
                    hired = Show_Mercenary_Offer(unit_type, count, level, cost);
                    Set_Mouse_Regions(1, &standard_mouse_regions[2]);
                }
                if (hired == 1) {
                    wizard_records[i].gold -= cost;
                    for (k = 0; k < count; k++) {
                        Add_Unit(unit_type, i, x, y, plane, HOME_CITY_NONE);
                        unit_list[unit_count - 1].level = level;
                        unit_list[unit_count - 1].experience = level_experience[level];
                        unit_list[unit_count - 1].finished = 0;
                        unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
                        Make_Room_In_Group(unit_count - 1);
                    }
                    if (i == PLAYER_HUMAN) {
                        map_focus_x = x;
                        map_focus_y = y;
                        map_plane = plane;
                        Empty_Player_Group_Hook(i);
                    }
                }
            }
        }
        /* a hero is offered less often the more heroes the wizard has */
        chance = fame / 25 + 3;
        if (wizard_records[i].famous > 0) {
            chance *= 2;
        }
        if (chance > 10) {
            chance = 10;
        }
        if (i > PLAYER_HUMAN) {
            chance += 10;
        }
        chance /= (Count_Wizard_Heroes(i) + 1) / 2 + 1;
        if (Roll_Die(100) <= chance && unit_count + 1 < MAX_UNITS) {
            hero_slot = First_Empty_Hero_Slot(i);
            unit_type = Pick_Random_Hero(i, 0, HERO_KIND_ANY);
            if (hero_slot > -1 && unit_type > -1) {
                if (i == PLAYER_HUMAN) {
                    Set_Mouse_Regions(1, standard_mouse_regions);
                    Show_Hero_Offer(hero_slot, unit_type, OFFER_FOR_HIRE);
                    Set_Mouse_Regions(1, &standard_mouse_regions[2]);
                } else {
                    AI_Hire_Hero(i, hero_slot, unit_type);
                }
            }
        }
    }
}

/*
 * Each wizard learns the spell it has finished researching and then, or at the game's start, chooses
 * the next spell to research (the human on the research screen), owing its research cost.
 */
void far Learn_Researched_Spells(void)
{
    int learned;
    int i;

    learned = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].research_left == 0 && wizard_records[i].researching_spell > 0) {
            Learn_Spell(i, wizard_records[i].researching_spell, 1);
            learned = 1;
        }
        if (wizard_records[i].researching_spell < 0 || (wizard_records[i].researching_spell == 0 && game_turn < 2)) {
            if (i == PLAYER_HUMAN) {
                Set_Mouse_Regions(1, standard_mouse_regions);
                Choose_Research_Spell();
                Set_Mouse_Regions(1, &standard_mouse_regions[2]);
                if (learned == 1) {
                    Fade_Music_And_Stop_Sound();
                    Play_Background_Music();
                }
            } else {
                AI_Pick_Research_Spell(i);
            }
            wizard_records[i].research_left = wizard_records[i].researching_spell == SPELL_SPELL_OF_MASTERY ?
                wizard_records[i].spell_of_mastery_research :
                spell_data[wizard_records[i].researching_spell].research_cost;
        }
    }
}

/*
 * The wizard learns a spell (researched, found as treasure, given in diplomacy or taken from a fallen
 * wizard's fortress), which takes half its research cost off the Spell of Mastery's and leaves the
 * research choices. With notify the human is shown it.
 */
void far Learn_Spell(int player, int spell, int notify)
{
    int realm;
    int realm_spell;
    int was_researched;
    int choices_left;
    int i;

    was_researched = 0;
    if (wizard_records[player].spell_of_mastery_research > spell_data[spell].research_cost / 2) {
        wizard_records[player].spell_of_mastery_research -= (int)(spell_data[spell].research_cost / 2);
    } else {
        wizard_records[player].spell_of_mastery_research = 0;
    }
    realm = (spell - 1) / SPELLS_PER_REALM;
    realm_spell = (spell - 1) % SPELLS_PER_REALM;
    wizard_records[player].spell_status[realm][realm_spell] = SPELL_STATUS_KNOWN;
    if (wizard_records[player].researching_spell == spell) {
        was_researched = 1;
        for (i = 0; i < NUM_RESEARCH_CHOICES; i++) {
            if (wizard_records[player].research_spells[i] == wizard_records[player].researching_spell) {
                Near_Delete_Record(i, wizard_records[player].research_spells, sizeof(int), NUM_RESEARCH_CHOICES);
                wizard_records[player].research_spells[NUM_RESEARCH_CHOICES - 1] = 0;
            }
        }
        choices_left = Update_Research_Spells(player);
        wizard_records[player].research_left = 0;
        /* negative: learned, a new one to be chosen; 0 when nothing is left to research */
        if (choices_left == 0) {
            wizard_records[player].researching_spell = 0;
        } else {
            wizard_records[player].researching_spell = -wizard_records[player].researching_spell;
        }
    } else {
        for (i = 0; i < NUM_RESEARCH_CHOICES; i++) {
            if (wizard_records[player].research_spells[i] == spell) {
                Near_Delete_Record(i, wizard_records[player].research_spells, sizeof(int), NUM_RESEARCH_CHOICES);
                wizard_records[player].research_spells[NUM_RESEARCH_CHOICES - 1] = 0;
                Update_Research_Spells(player);
            }
        }
    }
    if (player == PLAYER_HUMAN && notify == 1) {
        Show_Learned_Spell(spell, was_researched);
        if (was_researched == 0) {
            Fade_Music_And_Stop_Sound();
            Play_Background_Music();
        }
    } else if (was_researched == 1 && player != PLAYER_HUMAN) {
        /* a computer wizard chooses its next research at once */
        AI_Pick_Research_Spell(player);
        wizard_records[player].research_left = wizard_records[player].researching_spell == SPELL_SPELL_OF_MASTERY ?
            wizard_records[player].spell_of_mastery_research :
            spell_data[wizard_records[player].researching_spell].research_cost;
    }
}

/* Heals a unit for the turn: a fifth of its figures' hit points when a Healer tends it (marking it
   healed in unit_heal_divisors), else 1/divisor of them, the fraction left over by chance. */
void far Heal_Unit(int unit, int divisor, int by_healer)
{
    int hit_points;

    hit_points = Unit_Hit_Points(unit) * unit_types[unit_list[unit].unit_type].figures;
    if (by_healer != 0) {
        unit_list[unit].damage -= hit_points / 5;
        if (unit_list[unit].damage < 0) {
            unit_list[unit].damage = 0;
        }
        unit_heal_divisors[unit] = HEALED_BY_HEALER;
    } else if (unit_list[unit].damage < hit_points && unit_list[unit].damage > 0) {
        /* one hit point healed per divisor hit points */
        while (hit_points > divisor) {
            unit_list[unit].damage--;
            hit_points -= divisor;
        }
        if (Roll_Die(divisor) <= hit_points) {
            unit_list[unit].damage--;
        }
        if (unit_list[unit].damage < 0) {
            unit_list[unit].damage = 0;
        }
    }
}

/* Heals the units at turn's end (only the Time Stop caster's while it lasts), all but Death and
   undead ones: faster in a city or with an Animists Guild, and a fifth of their hit points beside a Healer.
   Changed in CP 1.60 (W397FEAT): at the end of each turn every unit is also checked for
   drowning. */
void far Heal_All_Units(void)
{
    int units[18];
    int num_units;
    int human_present;
    int k;
    int i;

    unit_heal_divisors = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space,
        ((unsigned)unit_count >> 4) + 4));
    for (i = 0; i < unit_count; i++) {
        unit_heal_divisors[i] = 20;
    }
    for (i = 0; i < city_count; i++) {
        List_City_Garrison(i, &num_units, units);
        /* another wizard's units in the city would go, but List_City_Garrison lists only the
           city owner's, so none ever does */
        for (k = 0; k < num_units; k++) {
            if (unit_list[units[k]].owner != city_list[i].owner) {
                Remove_Unit(units[k], REMOVE_FOR_GOOD);
            }
        }
        for (k = 0; k < num_units; k++) {
            unit_heal_divisors[units[k]] = 10;
        }
        if (city_list[i].buildings[BUILDING_ANIMISTS_GUILD] > REPLACED) {
            for (k = 0; k < num_units; k++) {
                unit_heal_divisors[units[k]] = 6;
            }
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (time_stop_player != 0 && unit_list[i].owner != time_stop_player - 1) {
            continue;
        }
        /* not Death */
        if (unit_types[unit_list[i].unit_type].race != RACE_DEATH &&
            (unit_list[i].mutations & MUTATION_UNDEAD) == 0) {
            /* BUG: a unit beside a Healer that comes before it in unit_list heals only a 66th of
               its hit points on its own instead of a 20th, 10th or 6th, while one the Healer comes
               after gets both healings in full. The Healer's mark (HEALED_BY_HEALER) is
               taken here as the unit's divisor. Fixed in CP 1.60 (W679FIX). */
            Heal_Unit(i, unit_heal_divisors[i], 0);
        }
        if (!(unit_types[unit_list[i].unit_type].abilities & ABILITY_HEALER)) {
            continue;
        }
        List_Square_Units(unit_list[i].x, unit_list[i].y, unit_list[i].plane, &num_units, units);
        if (num_units > MAX_STACK_UNITS) {
            /* more than a square holds: the neutral units go, and the others' too if the human's are there */
            human_present = 0;
            for (k = 0; k < num_units; k++) {
                if (unit_list[units[k]].owner == PLAYER_NEUTRAL) {
                    Remove_Unit(units[k], REMOVE_FOR_GOOD);
                }
                if (unit_list[units[k]].owner == PLAYER_HUMAN) {
                    human_present = 1;
                }
            }
            if (human_present == 1) {
                for (k = 0; k < num_units; k++) {
                    if (unit_list[units[k]].owner != PLAYER_HUMAN) {
                        Remove_Unit(units[k], REMOVE_FOR_GOOD);
                    }
                }
            }
            List_Square_Units(unit_list[i].x, unit_list[i].y, unit_list[i].plane, &num_units, units);
        }
        for (k = 0; k < num_units; k++) {
            if (unit_types[unit_list[units[k]].unit_type].race != RACE_DEATH &&
                (unit_list[units[k]].mutations & MUTATION_UNDEAD) == 0 &&
                unit_heal_divisors[units[k]] != HEALED_BY_HEALER) {
                Heal_Unit(units[k], 0, 1);
            }
        }
    }
}

/*
 * At turn's end each wizard's Enchantments, and a Spell of Mastery under way, change the other
 * wizards' relations toward it, and Great Wasting, Meteor Storm and Armageddon strike; a wizard
 * casting nothing has its casting cost cleared.
 */
void far Apply_Enchantment_Turn_Effects(void)
{
    int player;

    for (player = 0; player < num_players; player++) {
        if (wizard_records[player].casting_spell == 0) {
            wizard_records[player].casting_cost = 0;
        }
        if (wizard_records[player].casting_spell == SPELL_SPELL_OF_MASTERY) {
            Enchantment_Spell_Relations(player, SPELL_SPELL_OF_MASTERY, 2);
        }
        if (wizard_records[player].enchantments[GLOBAL_ETERNAL_NIGHT] > 0) {
            Enchantment_Spell_Relations(player, SPELL_ETERNAL_NIGHT, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_EVIL_OMENS] > 0) {
            Enchantment_Spell_Relations(player, SPELL_EVIL_OMENS, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_ZOMBIE_MASTERY] > 0) {
            Enchantment_Spell_Relations(player, SPELL_ZOMBIE_MASTERY, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_AURA_OF_MAJESTY] > 0) {
            Enchantment_Spell_Relations(player, SPELL_AURA_OF_MAJESTY, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_WIND_MASTERY] > 0) {
            Enchantment_Spell_Relations(player, SPELL_WIND_MASTERY, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_SUPPRESS_MAGIC] > 0) {
            Enchantment_Spell_Relations(player, SPELL_SUPPRESS_MAGIC, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_TIME_STOP] > 0) {
            Enchantment_Spell_Relations(player, SPELL_TIME_STOP, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_NATURE_AWARENESS] > 0) {
            Enchantment_Spell_Relations(player, SPELL_NATURE_AWARENESS, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_NATURES_WRATH] > 0) {
            Enchantment_Spell_Relations(player, SPELL_NATURES_WRATH, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_HERB_MASTERY] > 0) {
            Enchantment_Spell_Relations(player, SPELL_HERB_MASTERY, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_CHAOS_SURGE] > 0) {
            Enchantment_Spell_Relations(player, SPELL_CHAOS_SURGE, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_DOOM_MASTERY] > 0) {
            Enchantment_Spell_Relations(player, SPELL_DOOM_MASTERY, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_GREAT_WASTING] > 0) {
            Great_Wasting_Corrupt_Land(player);
            Enchantment_Spell_Relations(player, SPELL_GREAT_WASTING, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_METEOR_STORM] > 0) {
            Meteor_Storm_Strike(player);
            Enchantment_Spell_Relations(player, SPELL_METEOR_STORM, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_ARMAGEDDON] > 0) {
            Armageddon_Raise_Volcanoes(player);
            Enchantment_Spell_Relations(player, SPELL_ARMAGEDDON, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_TRANQUILITY] > 0) {
            Enchantment_Spell_Relations(player, SPELL_TRANQUILITY, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_LIFE_FORCE] > 0) {
            Enchantment_Spell_Relations(player, SPELL_LIFE_FORCE, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_CRUSADE] > 0) {
            Enchantment_Spell_Relations(player, SPELL_CRUSADE, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_JUST_CAUSE] > 0) {
            Enchantment_Spell_Relations(player, SPELL_JUST_CAUSE, 10);
        }
        if (wizard_records[player].enchantments[GLOBAL_HOLY_ARMS] > 0) {
            Enchantment_Spell_Relations(player, SPELL_HOLY_ARMS, 10);
        }
    }
}

/*
 * At turn's end Herb Mastery heals its wizard's units, units in Stasis try to break free, every unit
 * but fantastic and undead ones gains a point of experience, and units grouped with an Armsmaster
 * more; under Time Stop only its caster's units gain experience.
 */
void far End_Of_Turn_Unit_Effects(void)
{
    int j;
    int bonus;
    int best;
    int num_units;
    int hero_unit;
    int new_level;
    int units[MAX_STACK_UNITS];
    int slot_done[MAX_HIRED_HEROES];
    struct Battle_Unit stats;
    int i;
    int k;

    for (i = 0; i < unit_count; i++) {
        /* Herb Mastery heals all but Death and undead units fully */
        if (wizard_records[unit_list[i].owner].enchantments[GLOBAL_HERB_MASTERY] > 0 &&
            unit_types[unit_list[i].unit_type].race != RACE_DEATH &&
            (unit_list[i].mutations & MUTATION_UNDEAD) == 0) {
            unit_list[i].damage = 0;
        }
        /* Stasis: past its first turn the unit rolls each turn to resist (Sorcery) at -5 and go free */
        if (unit_list[i].mutations & MUTATION_STASIS) {
            Load_Battle_Unit(i, &stats);
            if (Roll_Resist(stats, -5, REALM_SORCERY) == 0) {
                unit_list[i].mutations = unit_list[i].mutations ^ MUTATION_STASIS;
            }
        }
        if (unit_list[i].mutations & MUTATION_STASIS_FIRST_TURN) {
            unit_list[i].mutations = unit_list[i].mutations | MUTATION_STASIS;
            unit_list[i].mutations = unit_list[i].mutations ^ MUTATION_STASIS_FIRST_TURN;
        }
        if (unit_types[unit_list[i].unit_type].abilities & ABILITY_FANTASTIC) {
            continue;
        }
        if (unit_list[i].mutations & MUTATION_UNDEAD) {
            continue;
        }
        if (time_stop_player == 0 || unit_list[i].owner == time_stop_player - 1) {
            unit_list[i].experience++;
            new_level = Calc_Unit_Level(i);
            if (unit_list[i].hero_idx > -1 && unit_list[i].owner == PLAYER_HUMAN && unit_list[i].level < new_level) {
                Show_Hero_Level_Up(i);
            }
            unit_list[i].level = Calc_Unit_Level(i);
        }
    }
    /* each group of a wizard's heroes once: its units that are no heroes gain its best Armsmaster's
       experience, (level + 1) * 2, or * 3 for Super Armsmaster */
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < MAX_HIRED_HEROES; j++) {
            slot_done[j] = 0;
        }
        if (time_stop_player != 0 && time_stop_player - 1 != i) {
            continue;
        }
        for (j = 0; j < MAX_HIRED_HEROES; j++) {
            if (wizard_records[i].heroes[j].unit_idx <= -1) {
                continue;
            }
            if (slot_done[j] != 0) {
                continue;
            }
            hero_unit = wizard_records[i].heroes[j].unit_idx;
            best = 0;
            List_Square_Units(unit_list[hero_unit].x, unit_list[hero_unit].y, unit_list[hero_unit].plane,
                &num_units, units);
            slot_done[j] = 1;
            for (k = 0; k < num_units; k++) {
                bonus = 0;
                /* LATENT BUG: each unit that is no hero in a hero's group would corrupt a local still
                   in use below slot_done. For hero_idx -1 this sets slot_done[-1], but that word is
                   the top of stats, which nothing reads after the first loop. */
                slot_done[unit_list[units[k]].hero_idx] = 1;
                if (unit_list[units[k]].hero_idx > -1) {
                    if (hero_stats[i][unit_list[units[k]].unit_type].abilities & HERO_ARMSMASTER) {
                        bonus = (unit_list[units[k]].level + 1) * 2;
                    } else if (hero_stats[i][unit_list[units[k]].unit_type].abilities & HERO_SUPER_ARMSMASTER) {
                        bonus = (unit_list[units[k]].level + 1) * 3;
                    }
                    if (bonus > best) {
                        best = bonus;
                    }
                }
            }
            if (best > 0) {
                for (k = 0; k < num_units; k++) {
                    /* BUG: an undead unit, which gains no experience in any other way, gains it from an
                       Armsmaster and rises in level. MUTATION_UNDEAD is not tested here as it is
                       above. */
                    if (unit_list[units[k]].hero_idx == -1) {
                        unit_list[units[k]].experience += best;
                        unit_list[units[k]].level = Calc_Unit_Level(units[k]);
                    }
                }
            }
        }
    }
}

/* At the end of a turn each Volcano on both planes has a 2-in-100 chance (Roll_Die(100) below 3)
   of cooling into a Mountain; the wizards' volcano counts are then taken again. */
void far Volcanoes_To_Mountains(void)
{
    int x;
    int y;
    int plane;
    unsigned terrain;

    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (x = 0; x < MAP_WIDTH; x++) {
            for (y = 0; y < MAP_HEIGHT; y++) {
                /* Myrror's tiles are Arcanus's + NUM_TERRAINS */
                terrain = square_terrain[plane][y][x] % NUM_TERRAINS;
                if (terrain == TERRAIN_VOLCANO && Roll_Die(100) < 3) {
                    Change_Square_To_Mountain(x, y, plane);
                }
            }
        }
    }
    Count_Volcanoes();
}

/* From turn 100 disbands the computer wizards' units costing under half their average_unit_cost
   (taken again every 25th turn), sparing their garrisons, though every 25th turn each of their
   cities disbands the first such unit of its garrison, whatever kind it is.
   Changed in CP 1.60 (IW126): a unit's worth is its cost times one plus half its level, plus one
   more if it is enchanted.
   Changed in CP 1.60 (W217AI, W473FEAT): it runs every turn once there are 1920 units instead of
   from turn 100, disbands units worth under a third of the average instead of half, and no longer
   takes a unit from garrisons every 25th turn.
   Changed in CP 1.60 (W513AI): a computer wizard with 500 or more units also disbands its least
   worth units, one for each 100, and the dead units are then cleared from the unit list. */
int far Disband_Cheap_Units(void)
{
    int type;
    int owner;
    char *in_garrison;
    int num_units;
    int disbanded;
    int units[MAX_STACK_UNITS];
    int k;
    int i;

    if (game_turn < 100) {
        return 0;
    }
    in_garrison = Near_Allocate_First(unit_count);
    for (i = 0; i < unit_count; i++) {
        in_garrison[i] = 0;
    }
    if (game_turn % 25 == 0) {
        Compute_Average_Unit_Costs();
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner != PLAYER_NEUTRAL /* neutral */ && city_list[i].owner != PLAYER_HUMAN /* human */) {
                List_City_Garrison(i, &num_units, units);
                for (k = 0; k < num_units; k++) {
                    in_garrison[units[k]] = 1;
                }
                disbanded = 0;
                for (k = 0; k < num_units && disbanded == 0; k++) {
                    if (unit_types[unit_list[units[k]].unit_type].cost <
                        wizard_records[city_list[i].owner].average_unit_cost / 2) {
                        Remove_Unit(units[k], REMOVE_KILLED);
                        disbanded = 1;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner != PLAYER_NEUTRAL && city_list[i].owner != PLAYER_HUMAN) {
                List_City_Garrison(i, &num_units, units);
                for (k = 0; k < num_units; k++) {
                    in_garrison[units[k]] = 1;
                }
            }
        }
    }
    /* not Create Outpost or Meld With Node units, Construction units, ships or heroes (unit types
       up to UNIT_TRIREME); scratch_count counts those disbanded */
    scratch_count = 0;
    for (i = 0; i < unit_count; i++) {
        owner = unit_list[i].owner;
        type = unit_list[i].unit_type;
        if (owner > PLAYER_HUMAN && owner < PLAYER_NEUTRAL && !(unit_types[type].abilities & ABILITY_CREATE_OUTPOST) &&
            !(unit_types[type].abilities & ABILITY_MELD_WITH_NODE) && unit_types[type].construction == 0 &&
            unit_types[type].transport_capacity == 0 && type > UNIT_TRIREME &&
            unit_types[type].cost < wizard_records[owner].average_unit_cost / 2 && in_garrison[i] == 0) {
            Remove_Unit(i, REMOVE_KILLED);
            scratch_count++;
        }
    }
    /* the original returns no value here */
}

/* Sets each computer wizard's average_unit_cost to the mean cost of its units, heroes included,
   leaving out Create Outpost, Meld With Node and Construction units and ships; Disband_Cheap_Units
   disbands those costing under half of it.
   Changed in CP 1.60 (IW126): the average weighs each unit by its level and enchantments and leaves
   heroes out.
   Changed in CP 1.60 (W217AI): it stores a third of the average instead of half. */
void far Compute_Average_Unit_Costs(void)
{
    int owner;
    long cost_sum[NUM_PLAYERS];
    int num_units[NUM_PLAYERS];
    int i;
    int type;

    for (i = 0; i < NUM_PLAYERS; i++) {
        cost_sum[i] = 0;
        num_units[i] = 0;
    }
    for (i = 0; i < unit_count; i++) {
        owner = unit_list[i].owner;
        type = unit_list[i].unit_type;
        if (owner > PLAYER_HUMAN && owner < PLAYER_NEUTRAL && !(unit_types[type].abilities & ABILITY_CREATE_OUTPOST) &&
            !(unit_types[type].abilities & ABILITY_MELD_WITH_NODE) && unit_types[type].construction == 0 &&
            unit_types[type].transport_capacity == 0) {
            cost_sum[owner] += unit_types[type].cost;
            num_units[owner]++;
        }
    }
    for (i = 1; i < num_players; i++) {
        if (num_units[i] != 0) {
            wizard_records[i].average_unit_cost = cost_sum[i] / num_units[i];
        }
    }
}
