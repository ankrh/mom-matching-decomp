#include "MOM.H"
/* Disbands the cheapest unit of each neutral city whose garrison is larger than its population,
   plus 2 for a Granary (building 0x1D) and 2 for a Farmers Market (0x1E): one unit a turn. */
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
    register int unit;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner != 5) continue;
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
        if (city_list[city].buildings[0x1D] == 1 || city_list[city].buildings[0x1D] == 0) max_garrison += 2;
        if (city_list[city].buildings[0x1E] == 1 || city_list[city].buildings[0x1E] == 0) max_garrison += 2;
        if (garrison > max_garrison && cheapest != -1) {
            Remove_Unit(cheapest, 0);
        }
    }
}

/*
 * Selects an eligible lair_sites location near a non-5 city_list record and creates a randomly
 * sized group there when its timing and other conditions permit.
 */
int far FUN_F3092(void)
{
    int strength, count, chosen, x, y, plane, region, tx, ty;
    int attempts, candidate, kind, n, nearby;
    int units[10];
    register int i;
    count = 0;
    for (i = 0; i < 102; i++)
        if (lair_sites[i].active == 1 && lair_sites[i].guard1_unit_type != 0 && unit_types[lair_sites[i].guard1_unit_type].race != 19) count++;
    if (count == 0) return 0;
    rampaging_monsters_counter += Roll_Die(game_difficulty + 1);
    if (50 - game_difficulty * 5 > rampaging_monsters_counter) return 0;
    rampaging_monsters_counter = 0;
    if (game_turn < 50) return 0;
    attempts = 0;
    chosen = -1;
    do {
        while (chosen == -1 && attempts < 1000) {
            candidate = Roll_Die(102) - 1;
            if (lair_sites[candidate].active == 1 && lair_sites[candidate].guard1_unit_type != 0 && unit_types[lair_sites[candidate].guard1_unit_type].race != 19) {
                for (i = 0; i < city_count && chosen == -1; i++) {
                    if (city_list[i].owner != 5 && city_list[i].plane == lair_sites[candidate].plane &&
                        square_landmass[city_list[i].plane][city_list[i].y][city_list[i].x] == square_landmass[lair_sites[candidate].plane][lair_sites[candidate].y][lair_sites[candidate].x]) chosen = candidate;
                }
            }
            attempts++;
        }
    } while (Roll_Die(3) > 1 && wizard_fortresses[0].plane != lair_sites[chosen].plane);
    if (attempts >= 1000) return 0;
    x = lair_sites[chosen].x;
    y = lair_sites[chosen].y;
    plane = lair_sites[chosen].plane;
    region = square_landmass[plane][y][x];
    nearby = 0;
    if (square_landmass[wizard_fortresses[0].plane][wizard_fortresses[0].y][wizard_fortresses[0].x] != region)
        for (i = 1; i < num_players; i++)
            if (square_landmass[wizard_fortresses[i].plane][wizard_fortresses[i].y][wizard_fortresses[i].x] == region) nearby = 1;
    kind = -1;
    if (lair_sites[chosen].guard1_count > 0) {
        kind = unit_types[lair_sites[chosen].guard1_unit_type].race;
        if (kind < 15) kind = 20;
    }
    if (kind == -1) return 0;
    if (!Find_Empty_Adjacent_Land_Square(x, y, plane, &tx, &ty)) return 0;
    strength = (Roll_Die(game_difficulty + 1) + Roll_Die(game_difficulty + 1)) * game_turn / 5;
    if (nearby == 1) strength /= 2;
    n = Pick_Random_Monsters(strength, kind, units);
    for (i = 0; i < n; i++) FUN_97B30(units[i], 5, tx, ty, plane, -1);
}

/*
 * Selects a type-5 city_list location sharing a region with another type and creates units drawn
 * from its existing units.
 */
int far FUN_F34EA(void)
{
    int i, x, y, plane, unused, tx, ty, owner, region, count, strength, found;
    int done, attempts, candidate, other, unit, spawned, nearby;
    int units[9];
    register int j;
    found = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == 5) found = 1;
    if (!found) return 0;
    raiders_counter += Roll_Die(game_difficulty + 1);
    if (raiders_counter < 30) return 0;
    raiders_counter = 0;
    unused = 0;
    done = 0;
    attempts = 0;
    for (attempts = 0; attempts < 1000 && done == 0; attempts++) {
        candidate = Roll_Die(city_count) - 1;
        if (city_list[candidate].owner != 5) continue;
        x = city_list[candidate].x;
        y = city_list[candidate].y;
        plane = city_list[candidate].plane;
        region = square_landmass[plane][y][x];
        nearby = 0;
        for (i = 1; i < num_players; i++)
            if (square_landmass[wizard_fortresses[i].plane][wizard_fortresses[i].y][wizard_fortresses[i].x] == region) nearby = 1;
        other = 0;
        for (j = 0; j < city_count && other == 0; j++)
            if (city_list[j].owner != 5 && square_landmass[city_list[j].plane][city_list[j].y][city_list[j].x] == region) other = 1;
        if (other != 1) continue;
        if (Find_Empty_Adjacent_Land_Square(x, y, plane, &tx, &ty) != 1) continue;
        List_First_9_Units_At(x, y, plane, &count, units);
        if (count <= 0) continue;
        strength = count * game_difficulty / 6;
        if (nearby == 1) strength = strength * 2 / 3;
        if (plane == 1 && game_turn < 200) strength /= 2;
        if (strength < 1) strength = 1;
        if (game_turn > 250) owner = -4;
        else if (game_turn > 120) owner = -3;
        else if (game_turn > 40) owner = -2;
        else owner = -1;
        spawned = 0;
        for (j = 0; j < strength; j++) {
            unit = unit_list[units[Roll_Die(count) - 1]].unit_type;
            if (unit > 40 && unit_types[unit].transport_capacity == 0 && !(unit_types[unit].abilities & 0x20)) {
                FUN_97B30(unit, 5, tx, ty, plane, owner);
                spawned++;
            }
        }
        for (j = 0; j < spawned / 3; j++) Remove_Unit(units[j], 0);
        done = 1;
    }
    if (done == 0) rampaging_monsters_counter += 15;
}

/*
 * Sends each group of the neutral player 5 outside cities to attack a wizard's city. A city
 * scores 10 less its units and its distance, plus 5 (above Normal, 10 above Hard) for the human's.
 * A group on a go to order turns to an adjacent city that scores better than its destination.
 * Any other group goes to the best of the first 30 cities on its plane and its landmass (any
 * landmass if all its units fly or cross water). A group with no such city is removed.
 */
void far AI_Send_Neutral_Groups(void)
{
    int city, x, y, landmass, plane, targets, near_city, best_score, chosen, group, target, score,
        defenders, dest_x, dest_y;
    int units[18];
    register int j;

    Map_EMM_Data();
    Find_Neutral_Groups(5);
    for (group = 0; group < ai_num_own_groups; group++) {
        x = ai_own_groups[group].x;
        y = ai_own_groups[group].y;
        plane = ai_own_groups[group].plane;
        landmass = square_landmass[plane][y][x];
        near_city = -1;
        for (j = 0; j < city_count && near_city == -1; j++) {
            if (city_list[j].owner != 5 && city_list[j].plane == plane &&
                abs(x - city_list[j].x) < 2 && abs(y - city_list[j].y) < 2) near_city = j;
        }
        if (near_city > -1 && ai_own_groups[group].group_order == 3) {
            List_Square_Units(x, y, plane, &defenders, units);
            dest_x = unit_list[units[0]].dest_x;
            dest_y = unit_list[units[0]].dest_y;
            /* the city the group is going to; with none there, city_list[-1] is scored below */
            target = -1;
            for (j = 0; j < city_count && target == -1; j++) {
                if (city_list[j].x == dest_x && city_list[j].y == dest_y && city_list[j].plane == plane) target = j;
            }
            if (target != near_city) {
                List_Square_Units(city_list[near_city].x, city_list[near_city].y, city_list[near_city].plane, &defenders, units);
                best_score = 10 - defenders - Wrapped_Distance(city_list[near_city].x, city_list[near_city].y, x, y, 60);
                if (game_difficulty > 2 && city_list[near_city].owner == 0) best_score += 5;
                if (game_difficulty > 3 && city_list[near_city].owner == 0) best_score += 5;
                List_Square_Units(dest_x, dest_y, plane, &defenders, units);
                score = 10 - defenders - Wrapped_Distance(dest_x, dest_y, x, y, 60);
                if (game_difficulty > 2 && city_list[target].owner == 0) score += 5;
                if (game_difficulty > 3 && city_list[target].owner == 0) score += 5;
                if (best_score > score) {
                    AI_Group_Attack(group, city_list[near_city].x, city_list[near_city].y, 5);
                    ai_own_groups[group].group_order = 3;
                }
            }
        }
        if (ai_own_groups[group].group_order == 3) continue;
        best_score = -1000;
        target = -1;
        targets = 0;
        for (city = 0; city < city_count; city++) {
            if (city_list[city].owner == 5) continue;
            if (targets >= 30) continue;
            if (city_list[city].plane != plane) continue;
            if ((ai_own_groups[group].flags & 8) ||
                square_landmass[city_list[city].plane][city_list[city].y][city_list[city].x] == landmass) {
                List_Square_Units(city_list[city].x, city_list[city].y, city_list[city].plane, &defenders, units);
                score = 10 - defenders - Wrapped_Distance(city_list[city].x, city_list[city].y, x, y, 60);
                if (game_difficulty > 2 && city_list[city].owner == 0) score += 5;
                if (game_difficulty > 3 && city_list[city].owner == 0) score += 5;
                if (score > best_score) {
                    target = city;
                    best_score = score;
                }
                targets++;
            }
        }
        if (targets > 0) {
            chosen = target;  /* never read */
            AI_Group_Attack(group, city_list[target].x, city_list[target].y, 5);
        } else {
            for (j = 0; j < unit_count; j++) {
                if (unit_list[j].x == x && unit_list[j].y == y && unit_list[j].plane == plane) Remove_Unit(j, 0);
            }
        }
    }
}

/* Allocates the computer players' tables anew from the near buffer: city, group, known spell and
   landmass tables; ai_landmass_surplus shares ai_landmass_enemy_strength's buffers. */
void far AI_Allocate_Tables(void)
{
    ai_city_own_value = Near_Allocate_First(200);
    ai_city_enemy_value = Near_Allocate_Next(200);
    ai_city_own_strength = Near_Allocate_Next(200);
    ai_city_enemy_strength = Near_Allocate_Next(200);
    ai_own_groups = Near_Allocate_Next(800);
    enemy_groups = Near_Allocate_Next(1440);
    ai_known_spell_groups = Near_Allocate_Next(92);
    ai_known_spells = Near_Allocate_Next(50);
    ai_landmass_own_strength[0] = Near_Allocate_Next(120);
    ai_landmass_own_strength[1] = Near_Allocate_Next(120);
    ai_landmass_enemy_strength[0] = Near_Allocate_Next(120);
    ai_landmass_enemy_strength[1] = Near_Allocate_Next(120);
    ai_landmass_own_value[0] = Near_Allocate_Next(120);
    ai_landmass_own_value[1] = Near_Allocate_Next(120);
    ai_landmass_enemy_value[0] = Near_Allocate_Next(120);
    ai_landmass_enemy_value[1] = Near_Allocate_Next(120);
    ai_landmass_surplus[0] = ai_landmass_enemy_strength[0];
    ai_landmass_surplus[1] = ai_landmass_enemy_strength[1];
}

/* Every 16..25 turns sets computer wizard `player`'s ai_mode to the last that applies: 0; 3 if its
   upkeep is below the human's; 2 if its skill is under 20 or under 1.5 times the human's; 1 if it
   knows under 20 spells; 4 at war (hostility 3) with anyone; 5 if it knows Spell Blast, Drain Power
   or Cruel Unminding and the human casts Spell of Mastery or it is hostile to the human and casts a
   spell costing Cruel Unminding's or more. Returns 0 while the timer runs; else falls off the end. */
int far AI_Set_Mode(register int player)
{
    int at_war;
    int mode;
    int unused_mode;  /* set and never read */
    int weaker;
    int num_cities;
    int few_spells;
    int i;

    wizard_records[player].ai_mode_timer--;
    if (wizard_records[player].ai_mode_timer > 0) return 0;
    wizard_records[player].ai_mode_timer = Roll_Die(10) + 15;
    at_war = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[player].hostility[i] >= 3) at_war = 1;
    }
    /* upkeep: its units' gold and twice its mana (units, city spells, enchantments) */
    if (Army_Gold_Upkeep(player) + Total_Mana_Upkeep(player) * 2 < Army_Gold_Upkeep(0) + Total_Mana_Upkeep(0) * 2) {
        weaker = 1;
    } else {
        weaker = 0;
    }
    num_cities = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) num_cities++;
    }
    /* BUG: the second test compares the wizard's spell count with itself and is never true; it
       likely meant the human's (as the skill test below), so falling behind the human in spells
       known never makes a computer wizard turn to research (mode 1) */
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
    mode = 0;
    if (weaker == 1) mode = 3;
    if (Calculate_Wizard_Skill(player) < Calculate_Wizard_Skill(0) * 3 / 2 || Calculate_Wizard_Skill(player) < 20) mode = 2;
    if (few_spells == 1) mode = 1;
    if (at_war == 1) mode = 4;
    /* Spell Blast, Drain Power, Cruel Unminding */
    if (Wizard_Knows_Spell(player, 0x3A) == 1 || Wizard_Knows_Spell(player, 0xAB) == 1 || Wizard_Knows_Spell(player, 0xBF) == 1) {
        if (wizard_records[0].casting_spell == 0xD5) mode = 5;  /* Spell of Mastery */
        /* the wizard's own spell, not the human's as in the test above */
        if (wizard_records[player].hostility[0] >= 2 && spell_data[wizard_records[player].casting_spell].cost >= spell_data[0xBF].cost) mode = 5;
    }
    wizard_records[player].ai_mode = mode;
}

/* From turn 100, every 16..25 turns sets computer wizard `player`'s hostility toward each wizard
   it has met: war (3, by personality at times 4) at war or while it casts Fire Elemental; else,
   with no pact, alliance or peace unless the other casts Spell of Mastery, a roll on relations
   and personality for hostile (2) or war (3); 3 toward the neutral player. Returns 0 while the
   timer runs; else falls off the end. */
int far AI_Set_Hostility(int player)
{
    int chance;
    int other;

    if (game_turn < 100) return 0;
    wizard_records[player].hostility_timer--;
    if (wizard_records[player].hostility_timer > 0) return 0;
    wizard_records[player].hostility_timer = Roll_Die(10) + 15;
    wizard_records[player].hostility[5] = 3;
    for (other = 0; other < num_players; other++) {
        wizard_records[player].hostility[other] = 0;
        if (other == player) continue;
        if (wizard_records[player].contacted[other] != 1) continue;
        if (wizard_records[player].treaty[other] == 3 || wizard_records[player].casting_spell == 0x5A) {  /* War, Fire Elemental */
            wizard_records[player].hostility[other] = 3;
            /* Maniacal 40%, Ruthless 20%, Chaotic, Lawful and Peaceful 10%; Aggressive never */
            if (wizard_records[player].personality == 0) {
                if (Roll_Die(10) <= 4) wizard_records[player].hostility[other] = 4;
            } else if (wizard_records[player].personality == 1) {
                if (Roll_Die(10) <= 2) wizard_records[player].hostility[other] = 4;
            } else if (wizard_records[player].personality >= 3) {
                if (Roll_Die(10) == 1) wizard_records[player].hostility[other] = 4;
            }
            continue;
        }
        if ((wizard_records[player].treaty[other] == 2 || wizard_records[player].treaty[other] == 1 || wizard_records[player].peace_turns[other] != 0)
            && wizard_records[other].casting_spell != 0xD5) continue;  /* Spell of Mastery */
        chance = wizard_records[player].relations[other] < 0 ? -wizard_records[player].relations[other] / 2 + 50
                                        : (100 - wizard_records[player].relations[other]) / 4;
        /* a Lawful wizard (bonus -40) bearing a grudge adds 40 instead */
        if (wizard_records[player].personality == 4 && wizard_records[player].hidden_relations[other] < 0)
            chance -= personality_relation_bonus[15];
        else
            chance += personality_relation_bonus[wizard_records[player].personality + 11];
        chance += wizard_records[player].hidden_relations[other];
        if (wizard_records[other].casting_spell == 0xD5) chance += 50;
        if (Roll_Die(100) < chance) {
            wizard_records[player].hostility[other] = 2;
            if (Roll_Die(100) < chance && Roll_Die(100) < chance)
                wizard_records[player].hostility[other] = 3;
        }
    }
}

/* Rebuilds ai_own_groups (at most 80) as the neutral player's groups outside cities, each with its
   first unit's order and flag 8 only while all its units fly or cross water; player is unused. */
void far Find_Neutral_Groups(int player)
{
    int listed, in_city, x, y, plane;
    int unit, j;

    ai_num_own_groups = 0;
    for (unit = 0; unit < unit_count && ai_num_own_groups < 80; unit++) {
        if (unit_list[unit].owner != 5) continue;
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
        if (Unit_Is_Flying(unit) || Unit_Can_Cross_Water(unit)) ai_own_groups[ai_num_own_groups].flags = 8;
        else ai_own_groups[ai_num_own_groups].flags = 0;
        ai_num_own_groups++;
    }
}

