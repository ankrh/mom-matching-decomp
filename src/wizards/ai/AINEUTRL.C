/*
 * The neutral player's raiders and rampaging monsters, the size of its garrisons, and the computer
 * wizards' changes of mood and hostility.
 */
#include "GLOBALS.H"
/* Disbands the cheapest unit of each neutral city whose garrison is larger than its population,
   plus 2 for a Granary and 2 for a Farmers Market, built or replaced:
   one unit per city a turn. */
void far AI_Trim_Neutral_Garrisons(void)
{
    int garrison;
    int lowest_cost;
    int cheapest;
    int x;
    int y;
    int plane;
    int max_garrison;
    register int city;
    int unit;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner != PLAYER_NEUTRAL) continue;
        x = city_list[city].x;
        y = city_list[city].y;
        plane = city_list[city].plane;
        lowest_cost = 1000;
        cheapest = -1;
        garrison = 0;
        for (unit = 0; unit < unit_count; unit++) {
            if (unit_list[unit].plane == plane && unit_list[unit].x == x && unit_list[unit].y == y) {
                garrison++;
                if (unit_types[unit_list[unit].unit_type].cost < lowest_cost) {
                    lowest_cost = unit_types[unit_list[unit].unit_type].cost;
                    cheapest = unit;
                }
            }
        }
        max_garrison = city_list[city].population;
        if (city_list[city].buildings[BUILDING_GRANARY] == BUILT ||
            city_list[city].buildings[BUILDING_GRANARY] == REPLACED)
            max_garrison += 2;
        if (city_list[city].buildings[BUILDING_FARMERS_MARKET] == BUILT ||
            city_list[city].buildings[BUILDING_FARMERS_MARKET] == REPLACED)
            max_garrison += 2;
        if (garrison > max_garrison && cheapest != -1) {
            Remove_Unit(cheapest, REMOVE_KILLED);
        }
    }
}

/*
 * Once rampaging_monsters_counter reaches 50 - 5 * game_difficulty, from turn 50 on, sends monsters
 * of its first guards' realm (Death for a normal race's) out of a random lair, not a Life one, that
 * shares a landmass with a wizard's city, as the neutral player's units beside it: 2d(game_difficulty
 * + 1) * game_turn / 5 worth, halved when a computer wizard's fortress is on that landmass and the
 * human's is not. Returns 0 when it stops early, and no value otherwise.
 */
int far AI_Spawn_Rampaging_Monsters(void)
{
    int strength, num_lairs, lair, x, y, plane, landmass, dest_x, dest_y;
    int attempts, candidate, race, num_monsters, near_computer_fortress;
    int monster_types[10];
    int i;

    num_lairs = 0;
    for (i = 0; i < NUM_LAIR_SITES; i++)
        if (lair_sites[i].active == 1 && lair_sites[i].guard1_unit_type != 0 &&
            unit_types[lair_sites[i].guard1_unit_type].race != RACE_LIFE)
            num_lairs++;
    if (num_lairs == 0) return 0;
    rampaging_monsters_counter += Roll_Die(game_difficulty + 1);
    if (50 - game_difficulty * 5 > rampaging_monsters_counter) return 0;
    rampaging_monsters_counter = 0;
    if (game_turn < 50) return 0;
    attempts = 0;
    lair = -1;
    do {
        while (lair == -1 && attempts < 1000) {
            candidate = Roll_Die(102) - 1;
            if (lair_sites[candidate].active == 1 && lair_sites[candidate].guard1_unit_type != 0 &&
                unit_types[lair_sites[candidate].guard1_unit_type].race != RACE_LIFE) {
                for (i = 0; i < city_count && lair == -1; i++) {
                    if (city_list[i].owner != PLAYER_NEUTRAL && city_list[i].plane == lair_sites[candidate].plane &&
                        square_landmass[city_list[i].plane][city_list[i].y][city_list[i].x] ==
                        square_landmass[lair_sites[candidate].plane][lair_sites[candidate].y]
                        [lair_sites[candidate].x]) lair = candidate;
                }
            }
            attempts++;
        }
        /* BUG: rampaging monsters are not drawn to the human's plane: a lair found on the other
           plane stands, where two times in three another was meant to be picked. lair is not set
           back to -1 when Roll_Die(3) > 1 and the lair is off wizard_fortresses[0]'s plane, so the
           loop above picks nothing new. With no lair found after 1000 tries it also reads
           lair_sites[-1], harmlessly. Fixed in CP 1.60. */
    } while (Roll_Die(3) > 1 && wizard_fortresses[PLAYER_HUMAN].plane != lair_sites[lair].plane);
    if (attempts >= 1000) return 0;
    x = lair_sites[lair].x;
    y = lair_sites[lair].y;
    plane = lair_sites[lair].plane;
    landmass = square_landmass[plane][y][x];
    near_computer_fortress = 0;
    /* BUG: rampaging monsters may come at half strength, or at full, by a wizard's fortress on the
       other plane. The fortresses' square_landmass numbers are compared with landmass with no test
       of their plane, but each plane numbers its landmasses from 1, so a fortress on the
       same-numbered landmass of the other plane counts as on the lair's. Fixed in CP 1.60. */
    if (square_landmass[wizard_fortresses[PLAYER_HUMAN].plane][wizard_fortresses[PLAYER_HUMAN].y]
        [wizard_fortresses[PLAYER_HUMAN].x] != landmass)
        for (i = 1; i < num_players; i++)
            if (square_landmass[wizard_fortresses[i].plane][wizard_fortresses[i].y]
                [wizard_fortresses[i].x] == landmass)
                near_computer_fortress = 1;
    race = -1;
    if (lair_sites[lair].guard1_count > 0) {
        race = unit_types[lair_sites[lair].guard1_unit_type].race;
        if (race < RACE_ARCANE) race = RACE_DEATH;
    }
    if (race == -1) return 0;
    if (!Find_Empty_Adjacent_Land_Square(x, y, plane, &dest_x, &dest_y)) return 0;
    strength = (Roll_Die(game_difficulty + 1) + Roll_Die(game_difficulty + 1)) * game_turn / 5;
    if (near_computer_fortress == 1) strength /= 2;
    num_monsters = Pick_Random_Monsters(strength, race, monster_types);
    for (i = 0; i < num_monsters; i++)
        Add_Unit(monster_types[i], PLAYER_NEUTRAL, dest_x, dest_y, plane, HOME_CITY_NONE);
}

/*
 * Once raiders_counter reaches 30, sends raiders out of a random neutral city sharing a landmass
 * with a wizard's city, beside it: copies of its units, a sixth of them per game_difficulty level
 * (fewer near a computer wizard's fortress or on Myrror before turn 200, at least 1), of higher
 * level as game_turn grows; the city loses one unit per three sent. With no such city, rampaging
 * monsters come 15 sooner. Returns 0 when it stops early, and no value otherwise.
 * Changed in CP 1.60 (W634FIX): raiders can be Barbarian Spearmen and Swordsmen too.
 */
int far AI_Spawn_Raiders(void)
{
    int i, x, y, plane, unused, dest_x, dest_y, start_level, landmass, num_units, num_raiders, have_neutral_city;
    int done, attempts, city, near_wizard_city, unit_type, num_sent, near_computer_fortress;
    int units[MAX_STACK_UNITS];
    int j;

    have_neutral_city = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == PLAYER_NEUTRAL) have_neutral_city = 1;
    if (!have_neutral_city) return 0;
    raiders_counter += Roll_Die(game_difficulty + 1);
    if (raiders_counter < 30) return 0;
    raiders_counter = 0;
    unused = 0;
    done = 0;
    attempts = 0;  /* set twice, as the original's bytes show */
    for (attempts = 0; attempts < 1000 && done == 0; attempts++) {
        city = Roll_Die(city_count) - 1;
        if (city_list[city].owner != PLAYER_NEUTRAL) continue;
        x = city_list[city].x;
        y = city_list[city].y;
        plane = city_list[city].plane;
        landmass = square_landmass[plane][y][x];
        /* BUG: raiders may come out of a neutral city with no wizard's city on its landmass, and
           fewer of them by a computer wizard's fortress on the other plane. The fortresses' and
           the cities' square_landmass numbers below are compared with landmass with no test of
           their plane, but each plane numbers its landmasses from 1, so one on the same-numbered
           landmass of the other plane counts as on the city's. Fixed in CP 1.60. */
        near_computer_fortress = 0;
        for (i = 1; i < num_players; i++)
            if (square_landmass[wizard_fortresses[i].plane][wizard_fortresses[i].y]
                [wizard_fortresses[i].x] == landmass)
                near_computer_fortress = 1;
        near_wizard_city = 0;
        for (j = 0; j < city_count && near_wizard_city == 0; j++)
            if (city_list[j].owner != PLAYER_NEUTRAL && square_landmass[city_list[j].plane][city_list[j].y]
                [city_list[j].x] == landmass)
                near_wizard_city = 1;
        if (near_wizard_city != 1) continue;
        if (Find_Empty_Adjacent_Land_Square(x, y, plane, &dest_x, &dest_y) != 1) continue;
        List_First_9_Units_At(x, y, plane, &num_units, units);
        if (num_units <= 0) continue;
        num_raiders = num_units * game_difficulty / 6;
        if (near_computer_fortress == 1) num_raiders = num_raiders * 2 / 3;
        if (plane == PLANE_MYRROR && game_turn < 200) num_raiders /= 2;
        if (num_raiders < 1) num_raiders = 1;
        /* Add_Unit's home city -1 - level starts the unit at that level */
        if (game_turn > 250) start_level = -1 - LEVEL_ELITE;
        else if (game_turn > 120) start_level = -1 - LEVEL_VETERAN;
        else if (game_turn > 40) start_level = -1 - LEVEL_REGULAR;
        else start_level = -1;
        num_sent = 0;
        for (j = 0; j < num_raiders; j++) {
            unit_type = unit_list[units[Roll_Die(num_units) - 1]].unit_type;
            /* no hero, ship, Catapult, Barbarian Spearmen or Swordsmen (unit types 0-40), and no
               settlers (Create Outpost) */
            if (unit_type > UNIT_BARBARIAN_SWORDSMEN && unit_types[unit_type].transport_capacity == 0 &&
                !(unit_types[unit_type].abilities & ABILITY_CREATE_OUTPOST)) {
                Add_Unit(unit_type, PLAYER_NEUTRAL, dest_x, dest_y, plane, start_level);
                num_sent++;
            }
        }
        for (j = 0; j < num_sent / 3; j++) Remove_Unit(units[j], REMOVE_KILLED);
        done = 1;
    }
    if (done == 0) rampaging_monsters_counter += 15;
}

/*
 * Sends each group of the neutral player outside cities to attack a wizard's city. A city
 * scores 10 less its units and its distance, plus 5 (above Normal, 10 above Hard) for the human's.
 * A group on a go to order turns to an adjacent city that scores better than its destination.
 * Any other group goes to the best of the first 30 cities on its plane and its landmass (any
 * landmass if all its units fly or cross water). A group with no such city is removed.
 * Changed in CP 1.60 (IW005): with CP's difficulty levels a human's city scores 5 more from Hard up
 * and 10 more from Extreme up.
 */
void far AI_Send_Neutral_Groups(void)
{
    int city, x, y, landmass, plane, targets, near_city, best_score, unused_chosen, group, target, score,
        defenders, dest_x, dest_y;
    int units[18];
    int j;

    Map_EMM_Data();
    Find_Neutral_Groups(PLAYER_NEUTRAL);
    for (group = 0; group < ai_num_own_groups; group++) {
        x = ai_own_groups[group].x;
        y = ai_own_groups[group].y;
        plane = ai_own_groups[group].plane;
        landmass = square_landmass[plane][y][x];
        near_city = -1;
        /* BUG: a neutral group on the move never turns to the city beside it across the map's west
           or east edge. x - city_list[j].x is not wrapped round the world, as Wrapped_Distance
           below is, so columns 0 and 59 are 59 apart here. */
        for (j = 0; j < city_count && near_city == -1; j++) {
            if (city_list[j].owner != PLAYER_NEUTRAL && city_list[j].plane == plane &&
                abs(x - city_list[j].x) < 2 && abs(y - city_list[j].y) < 2) near_city = j;
        }
        if (near_city > -1 && ai_own_groups[group].group_order == ORDER_GO_TO) {
            List_Square_Units(x, y, plane, &defenders, units);
            dest_x = unit_list[units[0]].dest_x;
            dest_y = unit_list[units[0]].dest_y;
            /* the city the group is going to. BUG: a neutral group going to a city that is gone (as
               once it is razed) may keep on to the empty square rather than turn to the wizard's
               city beside it. With no city there target stays -1, and city_list[-1].owner, a stray
               byte near the end of the table's 64K segment, is read below: where it is 0 the
               destination scores 5 or 10 more as the human's. */
            target = -1;
            for (j = 0; j < city_count && target == -1; j++) {
                if (city_list[j].x == dest_x && city_list[j].y == dest_y && city_list[j].plane == plane) target = j;
            }
            if (target != near_city) {
                List_Square_Units(city_list[near_city].x, city_list[near_city].y,
                    city_list[near_city].plane, &defenders, units);
                best_score = 10 - defenders - Wrapped_Distance(city_list[near_city].x,
                    city_list[near_city].y, x, y, MAP_WIDTH);
                if (game_difficulty > DIFFICULTY_NORMAL && city_list[near_city].owner == PLAYER_HUMAN) best_score += 5;
                if (game_difficulty > DIFFICULTY_HARD && city_list[near_city].owner == PLAYER_HUMAN) best_score += 5;
                List_Square_Units(dest_x, dest_y, plane, &defenders, units);
                score = 10 - defenders - Wrapped_Distance(dest_x, dest_y, x, y, MAP_WIDTH);
                if (game_difficulty > DIFFICULTY_NORMAL && city_list[target].owner == PLAYER_HUMAN) score += 5;
                if (game_difficulty > DIFFICULTY_HARD && city_list[target].owner == PLAYER_HUMAN) score += 5;
                if (best_score > score) {
                    AI_Group_Attack(group, city_list[near_city].x, city_list[near_city].y, PLAYER_NEUTRAL);
                    ai_own_groups[group].group_order = ORDER_GO_TO;
                }
            }
        }
        if (ai_own_groups[group].group_order == ORDER_GO_TO) continue;
        best_score = -1000;
        target = -1;
        targets = 0;
        for (city = 0; city < city_count; city++) {
            if (city_list[city].owner == PLAYER_NEUTRAL) continue;
            if (targets >= 30) continue;
            if (city_list[city].plane != plane) continue;
            if ((ai_own_groups[group].flags & AI_GROUP_CROSSES_WATER) ||
                square_landmass[city_list[city].plane][city_list[city].y][city_list[city].x] == landmass) {
                List_Square_Units(city_list[city].x, city_list[city].y, city_list[city].plane, &defenders, units);
                score = 10 - defenders - Wrapped_Distance(city_list[city].x, city_list[city].y, x, y, MAP_WIDTH);
                if (game_difficulty > DIFFICULTY_NORMAL && city_list[city].owner == PLAYER_HUMAN) score += 5;
                if (game_difficulty > DIFFICULTY_HARD && city_list[city].owner == PLAYER_HUMAN) score += 5;
                if (score > best_score) {
                    target = city;
                    best_score = score;
                }
                targets++;
            }
        }
        if (targets > 0) {
            unused_chosen = target;
            AI_Group_Attack(group, city_list[target].x, city_list[target].y, PLAYER_NEUTRAL);
        } else {
            for (j = 0; j < unit_count; j++) {
                if (unit_list[j].x == x && unit_list[j].y == y && unit_list[j].plane == plane)
                    Remove_Unit(j, REMOVE_KILLED);
            }
        }
    }
}

/* Allocates the computer players' tables anew from the near buffer: city, group, known spell and
   landmass tables; ai_landmass_surplus shares ai_landmass_enemy_strength's buffers.
   Changed in CP 1.60 (W548AI): the table of the computer player's own groups holds 345 groups, not
   80, and the enemy-group, landmass and unused tables are no longer allocated. */
void far AI_Allocate_Tables(void)
{
    ai_city_own_value = Near_Allocate_First(MAX_CITIES * sizeof(int));
    ai_city_enemy_value = Near_Allocate_Next(MAX_CITIES * sizeof(int));
    ai_city_own_strength = Near_Allocate_Next(MAX_CITIES * sizeof(int));
    unused_ai_city_enemy_strength = Near_Allocate_Next(MAX_CITIES * sizeof(int));
    ai_own_groups = Near_Allocate_Next(MAX_AI_GROUPS * sizeof(struct Ai_Group));
    enemy_groups = Near_Allocate_Next(MAX_AI_ENEMY_GROUPS * sizeof(struct Enemy_Group));
    ai_known_spell_groups = Near_Allocate_Next(NUM_SPELL_GROUPS);
    unused_ai_known_spells = Near_Allocate_Next(50);
    ai_landmass_own_strength[PLANE_ARCANUS] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    ai_landmass_own_strength[PLANE_MYRROR] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    ai_landmass_enemy_strength[PLANE_ARCANUS] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    ai_landmass_enemy_strength[PLANE_MYRROR] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    ai_landmass_own_value[PLANE_ARCANUS] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    ai_landmass_own_value[PLANE_MYRROR] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    unused_ai_landmass_enemy_value[PLANE_ARCANUS] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    unused_ai_landmass_enemy_value[PLANE_MYRROR] = Near_Allocate_Next(NUM_LANDMASSES * sizeof(int));
    ai_landmass_surplus[PLANE_ARCANUS] = ai_landmass_enemy_strength[PLANE_ARCANUS];
    ai_landmass_surplus[PLANE_MYRROR] = ai_landmass_enemy_strength[PLANE_MYRROR];
}

/* Every 16..25 turns chooses computer wizard `player`'s ai_mode anew. It is the last that applies:
   AI_MODE_NONE; AI_MODE_LOW_UPKEEP if its upkeep is below the human's; AI_MODE_SKILL if its skill is
   under 20 or under 1.5 times the human's; AI_MODE_RESEARCH if it knows under 20 spells; AI_MODE_WAR
   at war (HOSTILITY_WAR) with anyone; AI_MODE_HOSTILE_SPELLS if it knows Spell Blast, Drain Power
   or Cruel Unminding and the human casts Spell of Mastery or it is hostile to the human and casts a
   spell costing Cruel Unminding's or more. Returns 0 while the timer runs; else falls off the end.
   Changed in CP 1.60 (W224AI): the mode is reset every 6 to 10 turns, not 16 to 25; research mode
   with under 15 spells known or no more than 4/5 of the human's; skill mode with casting skill
   under 80, not 20; and never AI_MODE_LOW_UPKEEP nor AI_MODE_HOSTILE_SPELLS. */
int far AI_Set_Mode(int player)
{
    int at_war;
    int mode;
    int unused_mode;
    int weaker;
    int num_cities;
    int few_spells;
    int i;

    wizard_records[player].ai_mode_timer--;
    if (wizard_records[player].ai_mode_timer > 0) return 0;
    wizard_records[player].ai_mode_timer = Roll_Die(10) + 15;
    at_war = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[player].hostility[i] >= HOSTILITY_WAR) at_war = 1;
    }
    /* upkeep: its units' gold and twice its mana (units, city spells, enchantments) */
    if (Army_Gold_Upkeep(player) + Total_Mana_Upkeep(player) * 2 < Army_Gold_Upkeep(PLAYER_HUMAN) +
        Total_Mana_Upkeep(PLAYER_HUMAN) * 2) {
        weaker = 1;
    } else {
        weaker = 0;
    }
    num_cities = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) num_cities++;
    }
    /* BUG: a computer wizard that falls behind the human in spells known never turns to research
       (AI_MODE_RESEARCH) for it. The second test compares Count_Known_Spells(player) * 3 / 4 with
       Count_Known_Spells(player) itself and is never true; it likely meant the human's,
       Count_Known_Spells(PLAYER_HUMAN), as the skill test below. Fixed in CP 1.60 (IW135). */
    if (Count_Known_Spells(player) < 20 || Count_Known_Spells(player) * 3 / 4 > Count_Known_Spells(player)) {
        few_spells = 1;
    } else {
        few_spells = 0;
    }
    unused_mode = 0;
    if (few_spells == 1) unused_mode = 5;
    if (num_cities < 4) unused_mode = 4;
    if (num_cities < 10) unused_mode = 3;
    if (weaker == 1) unused_mode = 1;
    if (Army_Gold_Upkeep(player) * 2 > wizard_records[player].gold) unused_mode = 2;
    mode = AI_MODE_NONE;
    if (weaker == 1) mode = AI_MODE_LOW_UPKEEP;
    if (Calculate_Wizard_Skill(player) < Calculate_Wizard_Skill(PLAYER_HUMAN) * 3 / 2 ||
        Calculate_Wizard_Skill(player) < 20)
        mode = AI_MODE_SKILL;
    if (few_spells == 1) mode = AI_MODE_RESEARCH;
    if (at_war == 1) mode = AI_MODE_WAR;
    if (Wizard_Knows_Spell(player, SPELL_SPELL_BLAST) == 1 ||
        Wizard_Knows_Spell(player, SPELL_DRAIN_POWER) == 1 ||
        Wizard_Knows_Spell(player, SPELL_CRUEL_UNMINDING) == 1) {
        if (wizard_records[PLAYER_HUMAN].casting_spell == SPELL_SPELL_OF_MASTERY) mode = AI_MODE_HOSTILE_SPELLS;
        /* the wizard's own spell, not the human's as in the test above */
        if (wizard_records[player].hostility[PLAYER_HUMAN] >= HOSTILITY_HOSTILE &&
            spell_data[wizard_records[player].casting_spell].cost >= spell_data[SPELL_CRUEL_UNMINDING].cost)
            mode = AI_MODE_HOSTILE_SPELLS;
    }
    wizard_records[player].ai_mode = mode;
}

/* From turn 100, every 16..25 turns sets computer wizard `player`'s hostility toward each wizard
   it has met: war (3, by personality at times 4) at war or while it casts Fire Elemental; else,
   with no pact, alliance or peace unless the other casts Spell of Mastery, a roll on relations
   and personality for hostile (2) or war (3); 3 toward the neutral player. Returns 0 while the
   timer runs; else falls off the end.
   Changed in CP 1.60 (W252AI, W661DIPL): a Lawful or Peaceful wizard never re-evaluates its
   hostility here, so turns hostile only when attacked.
   Changed in CP 1.60 (W298AI): an Aggressive wizard at war also gets the 1 in 10 chance of the
   highest hostility, and the personality bonus is (4 - personality) x 8 (Maniacal +32 down to
   Peaceful -8) in place of the personality_relation_bonus table.
   Changed in CP 1.60 (W389DIPL): the other wizard's hidden relation toward this one is used in
   place of this one's toward the other. */
int far AI_Set_Hostility(int player)
{
    int chance;
    int other;

    if (game_turn < 100) return 0;
    wizard_records[player].hostility_timer--;
    if (wizard_records[player].hostility_timer > 0) return 0;
    wizard_records[player].hostility_timer = Roll_Die(10) + 15;
    wizard_records[player].hostility[PLAYER_NEUTRAL] = HOSTILITY_WAR;
    for (other = 0; other < num_players; other++) {
        wizard_records[player].hostility[other] = HOSTILITY_NONE;
        if (other == player) continue;
        if (wizard_records[player].contacted[other] != 1) continue;
        /* BUG: a computer wizard does not go to war with a wizard casting Spell of Mastery; it
           turns hostile to it only by the roll below. The test is for the wizard's own
           casting_spell being SPELL_FIRE_ELEMENTAL (90), a combat spell no wizard casts overland,
           where the other's being SPELL_SPELL_OF_MASTERY was meant, as in the tests below
           and in AI_Choose_Target_Landmass. Fixed in CP 1.60 (W252AI, W661DIPL). */
        /* War, Fire Elemental */
        if (wizard_records[player].treaty[other] == TREATY_WAR ||
            wizard_records[player].casting_spell == SPELL_FIRE_ELEMENTAL) {
            wizard_records[player].hostility[other] = HOSTILITY_WAR;
            /* Maniacal 40%, Ruthless 20%, Chaotic, Lawful and Peaceful 10%; Aggressive never */
            if (wizard_records[player].personality == PERSONALITY_MANIACAL) {
                if (Roll_Die(10) <= 4) wizard_records[player].hostility[other] = HOSTILITY_ALL_OUT_WAR;
            } else if (wizard_records[player].personality == PERSONALITY_RUTHLESS) {
                if (Roll_Die(10) <= 2) wizard_records[player].hostility[other] = HOSTILITY_ALL_OUT_WAR;
            } else if (wizard_records[player].personality >= PERSONALITY_CHAOTIC) {
                if (Roll_Die(10) == 1) wizard_records[player].hostility[other] = HOSTILITY_ALL_OUT_WAR;
            }
            continue;
        }
        if ((wizard_records[player].treaty[other] == TREATY_ALLIANCE ||
            wizard_records[player].treaty[other] == TREATY_WIZARD_PACT ||
            wizard_records[player].peace_turns[other] != 0)
            && wizard_records[other].casting_spell != SPELL_SPELL_OF_MASTERY) continue;
        chance = wizard_records[player].relations[other] < 0 ? -wizard_records[player].relations[other] / 2 + 50
                                        : (100 - wizard_records[player].relations[other]) / 4;
        /* a Lawful wizard (bonus -40) bearing a grudge adds 40 instead */
        if (wizard_records[player].personality == PERSONALITY_LAWFUL &&
            wizard_records[player].hidden_relations[other] < 0)
            chance -= personality_hostility_bonus[PERSONALITY_LAWFUL];
        else
            chance += personality_hostility_bonus[wizard_records[player].personality];
        /* BUG: a wizard bearing the other a grudge (a negative hidden relation) is less likely to
           turn hostile to it, and one that favors it more likely. chance adds
           hidden_relations[other] where it should take it away. Fixed in CP 1.60 (W372FIX). */
        chance += wizard_records[player].hidden_relations[other];
        if (wizard_records[other].casting_spell == SPELL_SPELL_OF_MASTERY) chance += 50;
        if (Roll_Die(100) < chance) {
            wizard_records[player].hostility[other] = HOSTILITY_HOSTILE;
            if (Roll_Die(100) < chance && Roll_Die(100) < chance)
                wizard_records[player].hostility[other] = HOSTILITY_WAR;
        }
    }
}

/* Rebuilds ai_own_groups (at most 80) as the neutral player's groups outside cities, each with its
   first unit's order and AI_GROUP_CROSSES_WATER only while all its units fly or cross water;
   player is unused. */
void far Find_Neutral_Groups(int unused_player)
{
    int listed, in_city, x, y, plane;
    int unit, j;

    ai_num_own_groups = 0;
    for (unit = 0; unit < unit_count && ai_num_own_groups < MAX_AI_GROUPS; unit++) {
        if (unit_list[unit].owner != PLAYER_NEUTRAL) continue;
        x = unit_list[unit].x;
        y = unit_list[unit].y;
        plane = unit_list[unit].plane;
        listed = 0;
        for (j = 0; j < ai_num_own_groups; j++) {
            if (ai_own_groups[j].x == x && ai_own_groups[j].y == y && ai_own_groups[j].plane == plane) {
                listed = 1;
                if (!Unit_Is_Flying(unit) && !Unit_Can_Cross_Water(unit)) ai_own_groups[j].flags = 0;
            }
        }
        if (listed) continue;
        in_city = 0;
        for (j = 0; j < city_count; j++) {
            if (city_list[j].x == x && city_list[j].y == y && city_list[j].plane == plane) in_city = 1;
        }
        if (in_city) continue;
        ai_own_groups[ai_num_own_groups].x = x;
        ai_own_groups[ai_num_own_groups].y = y;
        ai_own_groups[ai_num_own_groups].plane = plane;
        ai_own_groups[ai_num_own_groups].group_order = unit_list[unit].order;
        if (Unit_Is_Flying(unit) || Unit_Can_Cross_Water(unit))
            ai_own_groups[ai_num_own_groups].flags = AI_GROUP_CROSSES_WATER;
        else ai_own_groups[ai_num_own_groups].flags = 0;
        ai_num_own_groups++;
    }
}
