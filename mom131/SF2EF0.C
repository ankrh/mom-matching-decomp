/*
 * FUN_F2EF0: for each city_list record i with f_12 == 5, counts the unit_list entries at its (f_0F, f_10, f_11) and, if the count exceeds f_14 (plus 2 for each of f_1F[0x1D], f_1F[0x1E] that is 0 or 1), calls Remove_Unit(j, 0) on the entry j there with the lowest unit_types[f_05].f_0A.
 * FUN_F3092: selects an eligible lair_sites location near a non-5 city_list record and creates a randomly sized group there when its timing and other conditions permit.
 * FUN_F34EA: selects a type-5 city_list location sharing a region with another type and creates units drawn from its existing units.
 * FUN_F3877: for each ai_own_groups entry, if f_09 is 3, re-targets it via AI_Group_Attack to a non-5 city_list record within 1 of it when that scores better than the record at its first unit's (f_09, f_0A); otherwise targets the best-scoring reachable non-5 record on its plane, or with none calls Remove_Unit on each unit_list entry at its place.
 * FUN_F3E70: allocates buffers and initializes the ai_landmass_surplus pointers from ai_landmass_enemy_strength.
 * FUN_F3F51: counts down wizard_records f_4AC of player p (returns 0 while above 0), resets it to 15 plus FUN_0FFA8(10), and sets wizard_records f_49A of p to a mode: 3 if p is weaker than player 0 by Army_Gold_Upkeep + 2 * Total_Mana_Upkeep, 2 if Calculate_Wizard_Skill(p) is below 20 or 1.5 times player 0's, 1 if Count_Known_Spells(p) is below 20, 4 if any f_49E of p is 3 or more, and 5 if p has spell 0x3A, 0xAB or 0xBF (Wizard_Knows_Spell) and player 0 researches spell 0xD5 or p's f_49E[0] is 2 or more and its wizard_records f_52 spell's spell_data f_1A is at least spell 0xBF's.
 * FUN_F419C: from turn 100 (game_turn), counts down wizard_records f_4AA of player p (returns 0 while above 0), resets it to 15 plus FUN_0FFA8(10), sets f_49E[5] to 3 and recomputes p's f_49E stance toward each other contacted player (f_128 == 1): 3 (sometimes 4 by p's f_18) if f_158 is 3 or p's f_52 is 0x5A, else, unless f_158 is 1 or 2 or f_4B0 is set without the player researching 0xD5, 2 or 3 by FUN_0FFA8(100) rolls against a chance from f_152, f_1A0, the personality_relation_bonus entry for f_18 and that 0xD5 research.
 * FUN_F4477: rebuilds the ai_own_groups list (up to 80) from unit_list entries with f_03 == 5 at places not already listed and not at a city_list record, setting f_03 to 8 if Unit_Is_Flying or Unit_Can_Cross_Water holds for the entry, else 0 (an already listed place gets f_03 = 0 when neither holds); the parameter is unused.
 */
#include "MOM.H"
void far FUN_F2EF0(void)
{
    int count;
    int best;
    int bestIdx;
    int x;
    int y;
    int plane;
    int limit;
    register int i;
    register int j;

    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != 5) continue;
        x = city_list[i].x;
        y = city_list[i].y;
        plane = city_list[i].plane;
        best = 1000;
        bestIdx = -1;
        count = 0;
        for (j = 0; j < unit_count; j++) {
            if (unit_list[j].plane == plane && unit_list[j].x == x && unit_list[j].y == y) {
                count++;
                if (unit_types[unit_list[j].unit_type].cost < best) {
                    best = unit_types[unit_list[j].unit_type].cost;
                    bestIdx = j;
                }
            }
        }
        limit = city_list[i].population;
        if (city_list[i].buildings[0x1D] == 1 || city_list[i].buildings[0x1D] == 0) limit += 2;
        if (city_list[i].buildings[0x1E] == 1 || city_list[i].buildings[0x1E] == 0) limit += 2;
        if (count > limit && bestIdx != -1) {
            Remove_Unit(bestIdx, 0);
        }
    }
}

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

void far FUN_F3877(void)
{
    int k, x, y, region, plane, count, city, score, chosen, i, best, score2, n, ex, ey;
    int units[18];
    register int j;

    Map_EMM_Data();
    FUN_F4477(5);
    for (i = 0; i < ai_num_own_groups; i++) {
        x = ai_own_groups[i].x;
        y = ai_own_groups[i].y;
        plane = ai_own_groups[i].plane;
        region = square_landmass[plane][y][x];
        city = -1;
        for (j = 0; j < city_count && city == -1; j++) {
            if (city_list[j].owner != 5 && city_list[j].plane == plane &&
                abs(x - city_list[j].x) < 2 && abs(y - city_list[j].y) < 2) city = j;
        }
        if (city > -1 && ai_own_groups[i].group_order == 3) {
            List_Square_Units(x, y, plane, &n, units);
            ex = unit_list[units[0]].dest_x;
            ey = unit_list[units[0]].dest_y;
            best = -1;
            for (j = 0; j < city_count && best == -1; j++) {
                if (city_list[j].x == ex && city_list[j].y == ey && city_list[j].plane == plane) best = j;
            }
            if (best != city) {
                List_Square_Units(city_list[city].x, city_list[city].y, city_list[city].plane, &n, units);
                score = 10 - n - Wrapped_Distance(city_list[city].x, city_list[city].y, x, y, 60);
                if (game_difficulty > 2 && city_list[city].owner == 0) score += 5;
                if (game_difficulty > 3 && city_list[city].owner == 0) score += 5;
                List_Square_Units(ex, ey, plane, &n, units);
                score2 = 10 - n - Wrapped_Distance(ex, ey, x, y, 60);
                if (game_difficulty > 2 && city_list[best].owner == 0) score2 += 5;
                if (game_difficulty > 3 && city_list[best].owner == 0) score2 += 5;
                if (score > score2) {
                    AI_Group_Attack(i, city_list[city].x, city_list[city].y, 5);
                    ai_own_groups[i].group_order = 3;
                }
            }
        }
        if (ai_own_groups[i].group_order == 3) continue;
        score = -1000;
        best = -1;
        count = 0;
        for (k = 0; k < city_count; k++) {
            if (city_list[k].owner == 5) continue;
            if (count >= 30) continue;
            if (city_list[k].plane != plane) continue;
            if ((ai_own_groups[i].flags & 8) ||
                square_landmass[city_list[k].plane][city_list[k].y][city_list[k].x] == region) {
                List_Square_Units(city_list[k].x, city_list[k].y, city_list[k].plane, &n, units);
                score2 = 10 - n - Wrapped_Distance(city_list[k].x, city_list[k].y, x, y, 60);
                if (game_difficulty > 2 && city_list[k].owner == 0) score2 += 5;
                if (game_difficulty > 3 && city_list[k].owner == 0) score2 += 5;
                if (score2 > score) {
                    best = k;
                    score = score2;
                }
                count++;
            }
        }
        if (count > 0) {
            chosen = best;
            AI_Group_Attack(i, city_list[best].x, city_list[best].y, 5);
        } else {
            for (j = 0; j < unit_count; j++) {
                if (unit_list[j].x == x && unit_list[j].y == y && unit_list[j].plane == plane) Remove_Unit(j, 0);
            }
        }
    }
}

void far FUN_F3E70(void)
{
    ai_city_own_value = FUN_07AD2(200);
    ai_city_enemy_value = FUN_07B09(200);
    ai_city_own_strength = FUN_07B09(200);
    ai_city_enemy_strength = FUN_07B09(200);
    ai_own_groups = FUN_07B09(800);
    enemy_groups = FUN_07B09(1440);
    ai_known_spell_groups = FUN_07B09(92);
    ai_known_spells = FUN_07B09(50);
    ai_landmass_own_strength[0] = FUN_07B09(120);
    ai_landmass_own_strength[1] = FUN_07B09(120);
    ai_landmass_enemy_strength[0] = FUN_07B09(120);
    ai_landmass_enemy_strength[1] = FUN_07B09(120);
    ai_landmass_own_value[0] = FUN_07B09(120);
    ai_landmass_own_value[1] = FUN_07B09(120);
    ai_landmass_enemy_value[0] = FUN_07B09(120);
    ai_landmass_enemy_value[1] = FUN_07B09(120);
    ai_landmass_surplus[0] = ai_landmass_enemy_strength[0];
    ai_landmass_surplus[1] = ai_landmass_enemy_strength[1];
}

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

void far FUN_F4477(int p1)
{
    int found1, found2, x, y, plane;
    int i, j;

    ai_num_own_groups = 0;
    for (i = 0; i < unit_count && ai_num_own_groups < 80; i++) {
        if (unit_list[i].owner != 5) continue;
        x = unit_list[i].x;
        y = unit_list[i].y;
        plane = unit_list[i].plane;
        found1 = 0;
        for (j = 0; j < ai_num_own_groups; j++) {
            if (ai_own_groups[j].x == x && ai_own_groups[j].y == y && ai_own_groups[j].plane == plane) {
                found1 = 1;
                if (Unit_Is_Flying(i) == 0 && Unit_Can_Cross_Water(i) == 0) ai_own_groups[j].flags = 0;
            }
        }
        if (found1) continue;
        found2 = 0;
        for (j = 0; j < city_count; j++) {
            if (city_list[j].x == x && city_list[j].y == y && city_list[j].plane == plane) found2 = 1;
        }
        if (found2) continue;
        ai_own_groups[ai_num_own_groups].x = x;
        ai_own_groups[ai_num_own_groups].y = y;
        ai_own_groups[ai_num_own_groups].plane = plane;
        ai_own_groups[ai_num_own_groups].group_order = unit_list[i].order;
        if (Unit_Is_Flying(i) != 0 || Unit_Can_Cross_Water(i) != 0) ai_own_groups[ai_num_own_groups].flags = 8;
        else ai_own_groups[ai_num_own_groups].flags = 0;
        ai_num_own_groups++;
    }
}

