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
    rampaging_monsters_counter += FUN_0FFA8(game_difficulty + 1);
    if (50 - game_difficulty * 5 > rampaging_monsters_counter) return 0;
    rampaging_monsters_counter = 0;
    if (game_turn < 50) return 0;
    attempts = 0;
    chosen = -1;
    do {
        while (chosen == -1 && attempts < 1000) {
            candidate = FUN_0FFA8(102) - 1;
            if (lair_sites[candidate].active == 1 && lair_sites[candidate].guard1_unit_type != 0 && unit_types[lair_sites[candidate].guard1_unit_type].race != 19) {
                for (i = 0; i < city_count && chosen == -1; i++) {
                    if (city_list[i].owner != 5 && city_list[i].plane == lair_sites[candidate].plane &&
                        square_landmass[city_list[i].plane][city_list[i].y][city_list[i].x] == square_landmass[lair_sites[candidate].plane][lair_sites[candidate].y][lair_sites[candidate].x]) chosen = candidate;
                }
            }
            attempts++;
        }
    } while (FUN_0FFA8(3) > 1 && wizard_fortresses[0].plane != lair_sites[chosen].plane);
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
    strength = (FUN_0FFA8(game_difficulty + 1) + FUN_0FFA8(game_difficulty + 1)) * game_turn / 5;
    if (nearby == 1) strength /= 2;
    n = FUN_F086F(strength, kind, units);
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
    raiders_counter += FUN_0FFA8(game_difficulty + 1);
    if (raiders_counter < 30) return 0;
    raiders_counter = 0;
    unused = 0;
    done = 0;
    attempts = 0;
    for (attempts = 0; attempts < 1000 && done == 0; attempts++) {
        candidate = FUN_0FFA8(city_count) - 1;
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
            unit = unit_list[units[FUN_0FFA8(count) - 1]].unit_type;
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

/*
 * Allocates buffers and initializes the ai_landmass_surplus pointers from
 * ai_landmass_enemy_strength.
 */
void far FUN_F3E70(void)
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

/*
 * Counts down wizard_records f_4AC of player p (returns 0 while above 0), resets it to 15 plus
 * FUN_0FFA8(10), and sets wizard_records f_49A of p to a mode: 3 if p is weaker than player 0 by
 * Army_Gold_Upkeep + 2 * Total_Mana_Upkeep, 2 if Calculate_Wizard_Skill(p) is below 20 or 1.5
 * times player 0's, 1 if Count_Known_Spells(p) is below 20, 4 if any f_49E of p is 3 or more, and
 * 5 if p has spell 0x3A, 0xAB or 0xBF (Wizard_Knows_Spell) and player 0 researches spell 0xD5 or
 * p's f_49E[0] is 2 or more and its wizard_records f_52 spell's spell_data f_1A is at least spell
 * 0xBF's.
 */
int far FUN_F3F51(register int p)
{
    int war;
    int mode;
    int unused;
    int weaker;
    int cities;
    int big;
    int i;

    wizard_records[p].ai_mode_timer--;
    if (wizard_records[p].ai_mode_timer > 0) return 0;
    wizard_records[p].ai_mode_timer = FUN_0FFA8(10) + 15;
    war = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[p].hostility[i] >= 3) war = 1;
    }
    if (Army_Gold_Upkeep(p) + Total_Mana_Upkeep(p) * 2 < Army_Gold_Upkeep(0) + Total_Mana_Upkeep(0) * 2) {
        weaker = 1;
    } else {
        weaker = 0;
    }
    cities = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == p) cities++;
    }
    if (Count_Known_Spells(p) < 20 || Count_Known_Spells(p) * 3 / 4 > Count_Known_Spells(p)) {
        big = 1;
    } else {
        big = 0;
    }
    unused = 0;
    if (big == 1) unused = 5;
    if (cities < 4) unused = 4;
    if (cities < 10) unused = 3;
    if (weaker == 1) unused = 1;
    if (Army_Gold_Upkeep(p) * 2 > wizard_records[p].gold) unused = 2;
    mode = 0;
    if (weaker == 1) mode = 3;
    if (Calculate_Wizard_Skill(p) < Calculate_Wizard_Skill(0) * 3 / 2 || Calculate_Wizard_Skill(p) < 20) mode = 2;
    if (big == 1) mode = 1;
    if (war == 1) mode = 4;
    if (Wizard_Knows_Spell(p, 0x3A) == 1 || Wizard_Knows_Spell(p, 0xAB) == 1 || Wizard_Knows_Spell(p, 0xBF) == 1) {
        if (wizard_records[0].casting_spell == 0xD5) mode = 5;
        if (wizard_records[p].hostility[0] >= 2 && spell_data[wizard_records[p].casting_spell].cost >= spell_data[0xBF].cost) mode = 5;
    }
    wizard_records[p].ai_mode = mode;
}

/*
 * From turn 100 (game_turn), counts down wizard_records f_4AA of player p (returns 0 while above
 * 0), resets it to 15 plus FUN_0FFA8(10), sets f_49E[5] to 3 and recomputes p's f_49E stance
 * toward each other contacted player (f_128 == 1): 3 (sometimes 4 by p's f_18) if f_158 is 3 or
 * p's f_52 is 0x5A, else, unless f_158 is 1 or 2 or f_4B0 is set without the player researching
 * 0xD5, 2 or 3 by FUN_0FFA8(100) rolls against a chance from f_152, f_1A0, the
 * personality_relation_bonus entry for f_18 and that 0xD5 research.
 */
int far FUN_F419C(int p)
{
    int chance;
    int i;

    if (game_turn < 100) return 0;
    wizard_records[p].hostility_timer--;
    if (wizard_records[p].hostility_timer > 0) return 0;
    wizard_records[p].hostility_timer = FUN_0FFA8(10) + 15;
    wizard_records[p].hostility[5] = 3;
    for (i = 0; i < num_players; i++) {
        wizard_records[p].hostility[i] = 0;
        if (i == p) continue;
        if (wizard_records[p].contacted[i] != 1) continue;
        if (wizard_records[p].treaty[i] == 3 || wizard_records[p].casting_spell == 0x5A) {
            wizard_records[p].hostility[i] = 3;
            if (wizard_records[p].personality == 0) {
                if (FUN_0FFA8(10) <= 4) wizard_records[p].hostility[i] = 4;
            } else if (wizard_records[p].personality == 1) {
                if (FUN_0FFA8(10) <= 2) wizard_records[p].hostility[i] = 4;
            } else if (wizard_records[p].personality >= 3) {
                if (FUN_0FFA8(10) == 1) wizard_records[p].hostility[i] = 4;
            }
            continue;
        }
        if ((wizard_records[p].treaty[i] == 2 || wizard_records[p].treaty[i] == 1 || wizard_records[p].peace_turns[i] != 0)
            && wizard_records[i].casting_spell != 0xD5) continue;
        chance = wizard_records[p].relations[i] < 0 ? -wizard_records[p].relations[i] / 2 + 50
                                        : (100 - wizard_records[p].relations[i]) / 4;
        if (wizard_records[p].personality == 4 && wizard_records[p].hidden_relations[i] < 0)
            chance -= personality_relation_bonus[15];
        else
            chance += personality_relation_bonus[wizard_records[p].personality + 11];
        chance += wizard_records[p].hidden_relations[i];
        if (wizard_records[i].casting_spell == 0xD5) chance += 50;
        if (FUN_0FFA8(100) < chance) {
            wizard_records[p].hostility[i] = 2;
            if (FUN_0FFA8(100) < chance && FUN_0FFA8(100) < chance)
                wizard_records[p].hostility[i] = 3;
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

