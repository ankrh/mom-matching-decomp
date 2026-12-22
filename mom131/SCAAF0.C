/*
 * AI_Will_Hire_Mercenary: whether a computer wizard hires a mercenary at a cost: from turn 50, for at most half its gold.
 * FUN_CAB1F: the AI turn: resets unit_list units with out-of-range plane/x/y (f_02/f_00/f_01) to 0 with f_03 = -1, runs each AI wizard's (wizard_fortresses f_03 == 1 or f_52 == 0xD6, limited to time_stop_player - 1 when set) planning chain (FUN_F419C .. FUN_CD376, re-choosing f_52 via FUN_B29D4/FUN_DCD26, counting down f_4B0), clears active units' f_10, moves each wizard's units (FUN_77930) and then the neutral player 5's, and finishes with FUN_F34EA, FUN_F3092, FUN_F2EF0 and FUN_CD52A.
 * AI_Evaluate_Landmasses: rates each landmass for a wizard: own and enemy strength and value, and own strength's surplus (ai_landmass_*).
 * FUN_CB353: counts down wizard p's f_4AE (returns 0 until it reaches 0, then resets it to 16..25) and re-rolls its f_2A/f_2B/f_2C percentage split: no f_264 entry of 1 moves half of f_2A to f_2C, else five weighted rolls by its traits, overrides for f_262 == 0x5A, f_52 == 0xD5 and game_turn < 30, with f_2B the remainder of 100.
 * Wizard_Knows_Spell: whether a wizard knows a spell.
 * Count_Known_Spells: counts the spells a wizard knows.
 * FUN_CB7C7: for wizard p, scores city_list entries (own in ai_city_own_value, allied/owner-5 in ai_city_enemy_value), groups p's unit_list units by location into ai_own_groups stacks (flags, strength, area) adding their value to ai_city_own_strength, groups other units into enemy_groups adding value to ai_city_enemy_strength for matching/nearby entries, then counts p's units with f_14 > 0 in ai_num_transports.
 * AI_List_Hostile_Wizards: lists in ai_hostile_wizards the other wizards a wizard is hostile to, with no peace turns left.
 * AI_Find_Weakest_Landmass: finds the landmass holding something of the wizard's with the lowest ai_landmass_surplus below 10000.
 * Count_Units_At: counts the units on a square.
 * FUN_CCBB3: rebalances wizard p's f_356 and f_25C: for f_52 == 0xD6 moves f_356 (halved unless f_64 is 1) into f_25C; for f_64 == 1 splits their sum 90/10 (70/30 once game_turn reaches 150); else seeds an empty f_25C and on a 1-in-10 roll shifts a quarter of the larger toward the smaller, each capped at 30000.
 * FUN_CD083: adjusts wizard p's f_58 based on Wizard_Net_Income, then attempts to reduce a deficit by increasing f_15 in randomly selected owned cities.
 * FUN_CD1DD: for each city_list entry with f_12 == 5, sets f_15 to the rounded-up third (f_0E == 6 or f_29 == 1) or half of FUN_C1A99(i) plus Count_Units_At of its f_0F/f_10/f_11, capped at f_14.
 * FUN_CD376: for wizard p1's units, counts per square_landmass map cell (plane/y/x) those whose type has f_1E & 0x20 and, once game_turn exceeds 200, those whose type's f_16 > 0, calling Remove_Unit(i, 0) on each unit beyond the first in a cell (cell values 1..59).
 * FUN_CD52A: calls Remove_Unit for active flagged entries whose type's f_08 is below 7.
 * FUN_CD58D: calls EMM_Map_Four_Pages_Multiple(0, contxxx_emm_handle), then points the AI work tables (landmass_square_x, landmass_square_y, landmass_square_next, landmass_square_heads, ai_group_x..ai_group_sizes, ai_square_threats, coastal_square_x, coastal_square_y, coastal_square_next, coastal_square_heads and the 80 ai_group_units rows) at Segment_To_Far_Pointer of fixed offsets from the base emm_page_frame.
 * FUN_CD798: calls FUN_CD58D, then for each plane links the square_landmass map squares of each nonzero type into lists: landmass_square_heads[plane][type] heads each list, landmass_square_next chains the entries (-1 ends a list), and landmass_square_x/landmass_square_y hold each entry's x/y; ends with Map_EMM_Data.
 * FUN_CD965: like FUN_CD798, but links only the square_landmass squares of each nonzero type for which Square_Is_Sea(x+dx, y+dy, plane) returns 1 on some square of the 3x3 around them: coastal_square_heads heads each list, coastal_square_next chains the entries, coastal_square_x/coastal_square_y hold each entry's x/y; ends with Map_EMM_Data.
 */
#include "MOM.H"
int g_6F60 = 0;
char g_6F62[20] = {2, 3, 4, 5, 6, 7, 8, 0, 0, 0, 0, 0, 10, 0, 10, 0, 50, 0, 50, 0};
/* Whether computer wizard `player` hires a mercenary costing `cost` gold: not before turn 50,
   and only if the cost is at most half its gold. Returns 1 if so, else 0. */
int far AI_Will_Hire_Mercenary(int player, int cost)
{
    if (game_turn < 50) return 0;
    if (wizard_records[player].gold / 2 < cost) return 0;
    return 1;
}

void far FUN_CAB1F(void)
{
    register int p;
    register int i;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane < 0 || unit_list[i].plane > 1) {
            unit_list[i].plane = 0;
            unit_list[i].owner = -1;
        }
        if (unit_list[i].x < 0 || unit_list[i].x >= 60) {
            unit_list[i].x = 0;
            unit_list[i].owner = -1;
        }
        if (unit_list[i].y < 0 || unit_list[i].y >= 40) {
            unit_list[i].y = 0;
            unit_list[i].owner = -1;
        }
    }
    Map_EMM_Data();
    FUN_F3E70();
    for (p = 1; p < num_players; p++) {
        if (time_stop_player != 0 && time_stop_player - 1 != p) continue;
        if (wizard_fortresses[p].active != 1 && wizard_records[p].casting_spell != 0xD6) continue;
        summoning_circle_countdown[p]--;
        FUN_F419C(p);
        FUN_F3F51(p);
        g_6F60 = 0;
        AI_List_Hostile_Wizards(p);
        FUN_CB7C7(p);
        AI_Evaluate_Landmasses(p);
        FUN_F1EA4(p);
        if (wizard_records[p].casting_cost_left <= 0 && wizard_records[p].casting_spell != 0) {
            FUN_B29D4(p);
            Map_EMM_Data();
            wizard_records[p].casting_spell = 0;
            if (ai_refresh_needed == 1) {
                FUN_F3E70();
                AI_List_Hostile_Wizards(p);
                FUN_CB7C7(p);
            }
            if (wizard_records[p].casting_spell == 0) FUN_DCD26(p);
        }
        if (wizard_records[p].casting_spell == 0) FUN_DCD26(p);
        Map_EMM_Data();
        FUN_CB353(p);
        AI_Cancel_Harmful_Enchantments(p);
        FUN_CCBB3(p);
        FUN_CD083(p);
        g_8FC4 = 0;
        g_8FC6 = 0;
        for (i = 0; i < num_players; i++)
            if (wizard_records[p].peace_turns[i] != 0)
                wizard_records[p].peace_turns[i] = wizard_records[p].peace_turns[i] - 1;
        FUN_E3F00(p);
        FUN_F1A3B(p);
        FUN_F0AB2(p);
        FUN_E51D0(p);
        Map_EMM_Data();
        FUN_CD376(p);
    }
    Map_EMM_Data();
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner != 0) unit_list[i].f_10 = 0;
    for (p = 1; p < num_players; p++)
        if (time_stop_player == 0 || time_stop_player - 1 == p)
            if (wizard_fortresses[p].active == 1 || wizard_records[p].casting_spell == 0xD6)
                FUN_77930(p);
    Map_EMM_Data();
    FUN_E3F00(5);
    FUN_CD1DD();
    FUN_F3877();
    FUN_77930(5);
    FUN_F34EA();
    FUN_F3092();
    FUN_F2EF0();
    FUN_CD52A();
}

/* Rates each landmass of both planes for wizard `player`: own and enemy strength (groups, lair
   guards), own and enemy value (cities, nodes), and the surplus of own strength over enemy
   strength and a tenth of own value, less a margin of 25. */
void far AI_Evaluate_Landmasses(int player)
{
    int landmass, plane, surplus;
    register int i;
    for (i = 0; i < 60; i++) {
        ai_landmass_own_strength[0][i] = 0; ai_landmass_own_strength[1][i] = 0;
        ai_landmass_enemy_strength[0][i] = 0; ai_landmass_enemy_strength[1][i] = 0;
        ai_landmass_own_value[0][i] = 0; ai_landmass_own_value[1][i] = 0;
        ai_landmass_enemy_value[0][i] = 0; ai_landmass_enemy_value[1][i] = 0;
    }
    for (i = 0; i < ai_num_own_groups; i++) {
        plane = ai_own_groups[i].plane;
        landmass = square_landmass[plane][ai_own_groups[i].y][ai_own_groups[i].x];
        if (landmass < 60) ai_landmass_own_strength[plane][landmass] += ai_own_groups[i].strength / 10;
    }
    for (i = 0; i < ai_num_enemy_groups; i++) {
        plane = enemy_groups[i].plane;
        landmass = square_landmass[plane][enemy_groups[i].y][enemy_groups[i].x];
        if (landmass < 60) ai_landmass_enemy_strength[plane][landmass] += enemy_groups[i].strength / 10;
    }
    for (i = 0; i < 102; i++) {
        if (lair_sites[i].active == 1) {
            plane = lair_sites[i].plane;
            landmass = square_landmass[plane][lair_sites[i].y][lair_sites[i].x];
            if (landmass < 60) {
                ai_landmass_enemy_strength[plane][landmass] += (lair_sites[i].guard1_count & 15) * (unit_types[lair_sites[i].guard1_unit_type].cost / 10);
                ai_landmass_enemy_strength[plane][landmass] += (lair_sites[i].guard2_count & 15) * (unit_types[lair_sites[i].guard2_unit_type].cost / 10);
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        plane = city_list[i].plane;
        landmass = square_landmass[plane][city_list[i].y][city_list[i].x];
        if (landmass < 60) {
            ai_landmass_own_value[plane][landmass] += ai_city_own_value[i];
            ai_landmass_enemy_value[plane][landmass] += ai_city_enemy_value[i];
        }
    }
    for (i = 0; i < 30; i++) {
        plane = magic_nodes[i].plane;
        landmass = square_landmass[plane][magic_nodes[i].y][magic_nodes[i].x];
        if (landmass < 60) {
            if (magic_nodes[i].owner == player)
                ai_landmass_own_value[plane][landmass] += magic_nodes[i].power * (game_magic + 1) * 2;
            else
                ai_landmass_enemy_value[plane][landmass] += magic_nodes[i].power * (game_magic + 1) * 2;
        }
    }
    for (plane = 0; plane < 2; plane++) {
        for (landmass = 0; landmass < 60; landmass++) {
            surplus = ai_landmass_own_strength[plane][landmass] - ai_landmass_own_value[plane][landmass] / 10 - ai_landmass_enemy_strength[plane][landmass];
            if (surplus > 0) {
                surplus -= 25;
                if (surplus < 0) surplus = 0;
            }
            ai_landmass_surplus[plane][landmass] = surplus;
        }
    }
}

int far FUN_CB353(int p)
{
    int j;
    int k;
    int found;
    int n;
    int a;
    int c;
    int r;

    a = Calculate_Wizard_Skill(p);
    c = wizard_records[p].mana;
    wizard_records[p].power_distribution_timer--;
    if (wizard_records[p].power_distribution_timer > 0)
        return 0;
    wizard_records[p].power_distribution_timer = FUN_0FFA8(10) + 15;
    found = 0;
    for (j = 0; j < 6 && found == 0; j++) {
        for (k = 0; k < 40 && found == 0; k++) {
            if (wizard_records[p].spell_status[j][k] == 1)
                found++;
        }
    }
    if (found == 0) {
        wizard_records[p].skill_percent = wizard_records[p].research_percent / 2;
        wizard_records[p].research_percent = 0;
    } else {
        wizard_records[p].research_percent = 10;
        wizard_records[p].skill_percent = 10;
        wizard_records[p].mana_percent = 30;
        for (n = 0; n < 5; n++) {
            r = FUN_0FFA8(3) - 1;
            if (wizard_records[p].objective == 2 && FUN_0FFA8(3) == 1)
                r = 2;
            if (wizard_records[p].objective == 1 && FUN_0FFA8(3) == 1)
                r = 1;
            if (wizard_records[p].objective == 3 && FUN_0FFA8(3) == 1)
                r = 0;
            if (Calculate_Wizard_Skill(p) > 100 && FUN_0FFA8(3) == 1)
                r = 2;
            if (wizard_records[p].alchemy != 0 && FUN_0FFA8(3) == 1)
                r = 0;
            if (wizard_records[p].ai_mode == 6 && FUN_0FFA8(3) == 1)
                r = 0;
            if (wizard_records[p].ai_mode == 1 && FUN_0FFA8(3) == 1)
                r = 2;
            if (wizard_records[p].ai_mode == 2 && FUN_0FFA8(3) == 1)
                r = 1;
            if (wizard_records[p].mana < game_turn * 3 && FUN_0FFA8(2) == 1)
                r = 0;
            if (wizard_records[p].mana > 1000) {
                if (FUN_0FFA8(2) == 1)
                    r = 2;
                else
                    r = 1;
            }
            if (r == 1 && (c << 2) < a)
                r = 0;
            switch (r) {
            case 1:
                wizard_records[p].skill_percent += 10;
                break;
            case 0:
                wizard_records[p].mana_percent += 10;
                break;
            case 2:
                wizard_records[p].research_percent += 10;
                break;
            }
        }
        if (wizard_records[p].researching_spell == 0x5A) {
            wizard_records[p].research_percent = 70;
            wizard_records[p].skill_percent = 10;
            wizard_records[p].mana_percent = 20;
        }
        if (wizard_records[p].casting_spell == 0xD5) {
            wizard_records[p].research_percent = 0;
            wizard_records[p].skill_percent = 10;
            wizard_records[p].mana_percent = 90;
        }
        if (game_turn < 30) {
            wizard_records[p].research_percent = 35;
            wizard_records[p].skill_percent = 25;
            wizard_records[p].mana_percent = 40;
        }
    }
    wizard_records[p].mana_percent = 100 - wizard_records[p].skill_percent - wizard_records[p].research_percent;
}

/* Returns 1 if wizard `player` knows spell `spell` (a spell_data index, 0 for none), else 0. */
int far Wizard_Knows_Spell(int player, int spell)
{
    if (spell == 0)
        return 0;
    if (wizard_records[player].spell_status[(spell - 1) / 40][(spell - 1) % 40] == 2)
        return 1;
    return 0;
}

/* Returns how many spells wizard `player` knows, over all realms. */
int far Count_Known_Spells(int player)
{
    register int realm, spell, count;
    count = 0;
    for (realm = 0; realm < 6; realm++)
        for (spell = 0; spell < 40; spell++)
            if (wizard_records[player].spell_status[realm][spell] == 2)
                count++;
    return count;
}

void far FUN_CB7C7(int p)
{
    int i;
    int owner;
    int j;
    int found;
    int value;
    int a0c;
    int a0e;
    int a10;
    int a12;
    int a14;
    int k;
    register int unit;

    for (i = 0; i < city_count; i++) {
        ai_city_enemy_strength[i] = 0;
        ai_city_own_strength[i] = 0;
        ai_city_enemy_value[i] = 0;
        ai_city_own_value[i] = 0;
        owner = city_list[i].owner;
        if (owner == p) {
            ai_city_own_value[i] = city_list[i].population;
            if (city_list[i].race == 1 || city_list[i].race == 2 || city_list[i].race == 3 ||
                city_list[i].race == 4 || city_list[i].race == 14)
                ai_city_own_value[i] *= 2;
            ai_city_own_value[i] += city_list[i].num_buildings * 2;
            if (wizard_fortresses[p].x == city_list[i].x && wizard_fortresses[p].y == city_list[i].y &&
                wizard_fortresses[p].plane == city_list[i].plane)
                ai_city_own_value[i] += game_turn * 2;
        } else if ((wizard_records[p].hostility[owner] >= 2 && wizard_records[p].peace_turns[owner] == 0) || owner == 5) {
            ai_city_enemy_value[i] = city_list[i].population;
            if (city_list[i].race == 1 || city_list[i].race == 2 || city_list[i].race == 3 ||
                city_list[i].race == 4 || city_list[i].race == 14)
                ai_city_enemy_value[i] *= 2;
            ai_city_enemy_value[i] += city_list[i].num_buildings * 2;
            if (wizard_fortresses[owner].x == city_list[i].x && wizard_fortresses[owner].y == city_list[i].y &&
                wizard_fortresses[owner].plane == city_list[i].plane && owner != 5)
                ai_city_enemy_value[i] += 200;
            if (city_list[unit].owner == 0)
                ai_city_enemy_value[i] *= 2;
        }
    }
    ai_num_own_groups = 0;
    ai_num_enemy_groups = 0;
    for (unit = 0; unit < unit_count; unit++) {
        value = FUN_98918(unit);
        a0c = Unit_Is_Flying(unit);
        a0e = Unit_Has_Wind_Walking(unit);
        a14 = Unit_Can_Cross_Water(unit);
        if (unit_list[unit].unit_type < 40) a10 = 1; else a10 = 0;
        if (unit_types[unit_list[unit].unit_type].abilities & 0x400) a12 = 1; else a12 = 0;
        if (unit_list[unit].owner == p) {
            if (ai_num_own_groups < 80) {
                found = 0;
                for (j = 0; j < ai_num_own_groups && found == 0; j++) {
                    if (unit_list[unit].x == ai_own_groups[j].x && unit_list[unit].y == ai_own_groups[j].y &&
                        unit_list[unit].plane == ai_own_groups[j].plane) {
                        ai_own_groups[j].num_units = ai_own_groups[j].num_units + 1;
                        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 1;
                            ai_own_groups[j].transport_room += unit_types[unit_list[unit].unit_type].transport_capacity;
                            value = 0;
                        } else if (a14 == 0 && a0c == 0) {
                            ai_own_groups[j].transport_room = ai_own_groups[j].transport_room - 1;
                        }
                        if (unit_types[unit_list[unit].unit_type].construction > 0) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 2;
                            value = 0;
                        }
                        if (unit_types[unit_list[unit].unit_type].abilities & 0x4000)
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 4;
                        if (unit_types[unit_list[unit].unit_type].abilities & 0x20) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 0x80;
                            value = 0;
                        }
                        if (p == 5 && (unit_types[unit_list[unit].unit_type].abilities & 1)) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 0x80;
                            value = 0;
                        }
                        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 1;
                            value = 0;
                        }
                        if (a0c == 0 && a14 == 0)
                            ai_own_groups[j].flags = ai_own_groups[j].flags & 0xF7;
                        if (a0e == 1) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 0x10;
                            ai_own_groups[j].transport_room = 8;
                        }
                        if (a10 == 1) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 0x20;
                            value = value * 2 / 3;
                        }
                        if (a12 == 1)
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 0x40;
                        if (unit_types[unit_list[unit].unit_type].construction > 0) {
                            value = 0;
                            ai_own_groups[j].flags = ai_own_groups[j].flags | 2;
                        }
                        ai_own_groups[j].strength += value;
                        if (unit_list[unit].order == 2)
                            ai_own_groups[j].group_order = 2;
                        else if (ai_own_groups[j].group_order != 2 && unit_list[unit].order == 3)
                            ai_own_groups[j].group_order = 3;
                        found = 1;
                    }
                }
                if (found == 0) {
                    ai_own_groups[ai_num_own_groups].x = unit_list[unit].x;
                    ai_own_groups[ai_num_own_groups].y = unit_list[unit].y;
                    ai_own_groups[ai_num_own_groups].plane = unit_list[unit].plane;
                    ai_own_groups[ai_num_own_groups].flags = 8;
                    ai_own_groups[ai_num_own_groups].strength = 0;
                    ai_own_groups[ai_num_own_groups].transport_room = 0;
                    ai_own_groups[ai_num_own_groups].num_units = 1;
                    ai_own_groups[ai_num_own_groups].landmass = 0;
                    ai_own_groups[ai_num_own_groups].landmass = square_landmass[unit_list[unit].plane][unit_list[unit].y][unit_list[unit].x];
                    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags | 1;
                        ai_own_groups[ai_num_own_groups].transport_room += unit_types[unit_list[unit].unit_type].transport_capacity;
                        value = 0;
                    } else if (a14 == 0 && a0c == 0) {
                        ai_own_groups[ai_num_own_groups].transport_room = ai_own_groups[ai_num_own_groups].transport_room - 1;
                    }
                    if (unit_types[unit_list[unit].unit_type].construction > 0) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags | 2;
                        value = 0;
                    }
                    if (unit_types[unit_list[unit].unit_type].abilities & 0x4000)
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags | 4;
                    if (unit_types[unit_list[unit].unit_type].abilities & 0x20) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags | 0x80;
                        value = 0;
                    }
                    if (a0c == 0 && a14 == 0)
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags & 0xF7;
                    if (a0e == 1) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags | 0x10;
                        ai_own_groups[ai_num_own_groups].transport_room = 8;
                    }
                    if (a10 == 1)
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags | 0x20;
                    if (a12 == 1)
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags | 0x40;
                    ai_own_groups[ai_num_own_groups].strength = value;
                    ai_own_groups[ai_num_own_groups].group_order = unit_list[unit].order;
                    if (unit_list[unit].order == 2)
                        ai_own_groups[ai_num_own_groups].group_order = 2;
                    else if (ai_own_groups[ai_num_own_groups].group_order != 2 && unit_list[unit].order == 3)
                        ai_own_groups[ai_num_own_groups].group_order = 3;
                    if (p == 5) {
                        found = 0;
                        if ((ai_own_groups[ai_num_own_groups].flags & 0x80) == 0)
                            found = 1;
                        for (k = 0; k < city_count && found == 0; k++) {
                            if (city_list[k].x == ai_own_groups[ai_num_own_groups].x &&
                                city_list[k].y == ai_own_groups[ai_num_own_groups].y &&
                                city_list[k].plane == ai_own_groups[ai_num_own_groups].plane)
                                found = 1;
                        }
                        if (found == 0)
                            ai_num_own_groups++;
                    } else {
                        ai_num_own_groups++;
                    }
                }
                for (j = 0; j < city_count; j++) {
                    if (unit_list[unit].x == city_list[j].x && unit_list[unit].y == city_list[j].y &&
                        unit_list[unit].plane == city_list[j].plane)
                        ai_city_own_strength[j] += value;
                }
            }
        } else if (ai_num_enemy_groups < 240) {
            found = 0;
            for (j = 0; j < city_count && found == 0; j++) {
                if (unit_list[unit].x == city_list[j].x && unit_list[unit].y == city_list[j].y &&
                    unit_list[unit].plane == city_list[j].plane)
                    found = 1;
            }
            for (j = 0; j < ai_num_enemy_groups && found == 0; j++) {
                if (unit_list[unit].x == enemy_groups[j].x && unit_list[unit].y == enemy_groups[j].y &&
                    unit_list[unit].plane == enemy_groups[j].plane) {
                    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
                        value = 0;
                    if (unit_types[unit_list[unit].unit_type].abilities & 0x20)
                        value = 0;
                    if (unit_types[unit_list[unit].unit_type].construction > 0)
                        value = 0;
                    enemy_groups[j].strength += value;
                    found = 1;
                }
            }
            if (found == 0) {
                enemy_groups[ai_num_enemy_groups].x = unit_list[unit].x;
                enemy_groups[ai_num_enemy_groups].y = unit_list[unit].y;
                enemy_groups[ai_num_enemy_groups].plane = unit_list[unit].plane;
                if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
                    value = 0;
                if (unit_types[unit_list[unit].unit_type].abilities & 0x20)
                    value = 0;
                if (unit_types[unit_list[unit].unit_type].construction > 0)
                    value = 0;
                enemy_groups[ai_num_enemy_groups].strength = value;
                ai_num_enemy_groups++;
            }
            for (j = 0; j < city_count; j++) {
                if (unit_list[unit].plane == city_list[j].plane) {
                    if (unit_list[unit].x == city_list[j].x && unit_list[unit].y == city_list[j].y)
                        ai_city_enemy_strength[j] += value;
                    else if (abs(unit_list[unit].x - city_list[j].x) < 3 &&
                             abs(unit_list[unit].y - city_list[j].y) < 3)
                        ai_city_enemy_strength[j] += value / 2;
                }
            }
        }
    }
    for (unit = 0; unit < ai_num_enemy_groups; unit++)
        if (wizard_records[p].hostility[owner] == 2)
            ai_city_enemy_strength[unit] *= 2;
    for (unit = 0; unit < ai_num_own_groups; unit++)
        if (ai_own_groups[unit].flags & 0x10)
            ai_own_groups[j].flags = ai_own_groups[j].flags | 8;
    ai_num_transports = 0;
    for (unit = 0; unit < unit_count; unit++)
        if (unit_list[unit].owner == p && unit_types[unit_list[unit].unit_type].transport_capacity > 0)
            ai_num_transports++;
}

/* Lists in ai_hostile_wizards (count in ai_num_hostile_wizards) the other wizards that wizard
   `player` is hostile to and has no peace turns left with. */
void far AI_List_Hostile_Wizards(register int player)
{
    register int other;
    ai_num_hostile_wizards = 0;
    for (other = 0; other < num_players; other++) {
        if (wizard_records[player].hostility[other] >= 2 &&
            wizard_records[player].peace_turns[other] == 0 && player != other) {
            ai_hostile_wizards[ai_num_hostile_wizards] = other;
            ai_num_hostile_wizards++;
        }
    }
}

/* Finds, among the landmasses holding something of the computer wizard's (ai_landmass_own_value),
   the one with the lowest ai_landmass_surplus below 10000; stores it and its plane (-1 if none)
   and returns 1 if one was found, else 0. */
int far AI_Find_Weakest_Landmass(int *weakest_landmass, int *weakest_plane)
{
    int best_landmass, min_surplus;
    register int plane, landmass, best_plane;
    best_landmass = -1;
    best_plane = -1;
    min_surplus = 10000;
    for (plane = 0; plane < 2; plane++)
        for (landmass = 0; landmass < 60; landmass++)
            if (ai_landmass_own_value[plane][landmass] != 0 && ai_landmass_surplus[plane][landmass] < min_surplus) {
                best_landmass = landmass;
                best_plane = plane;
                min_surplus = ai_landmass_surplus[plane][landmass];
            }
    *weakest_landmass = best_landmass;
    *weakest_plane = best_plane;
    if (best_plane != -1) return 1;
    return 0;
}

/* Returns how many units, of any owner, stand on square `x`, `y` of `plane`. */
int far Count_Units_At(int x, int y, int plane)
{
    register int count, unit;
    count = 0;
    for (unit = 0; unit < unit_count; unit++)
        if (unit_list[unit].x == x && unit_list[unit].y == y &&
            unit_list[unit].plane == plane)
            count++;
    return count;
}

void far FUN_CCBB3(int p)
{
    long sum;
    long x;
    long y;

    if (wizard_records[p].casting_spell == 0xD6) {
        if (wizard_records[p].alchemy == 1)
            wizard_records[p].mana = wizard_records[p].gold;
        else
            wizard_records[p].mana = wizard_records[p].gold / 2;
        wizard_records[p].gold = 0;
    } else if (wizard_records[p].alchemy == 1) {
        if (game_turn < 150) {
            sum = (long)wizard_records[p].gold + (long)wizard_records[p].mana;
            x = sum * 9 / 10;
            if (x > 30000L) x = 30000L;
            y = sum - x;
            if (y > 30000L) y = 30000L;
        } else {
            sum = (long)wizard_records[p].gold + (long)wizard_records[p].mana;
            y = sum * 7 / 10;
            if (y > 30000L) y = 30000L;
            x = sum - y;
            if (x > 30000L) x = 30000L;
        }
        wizard_records[p].gold = x;
        wizard_records[p].mana = y;
    } else {
        if (wizard_records[p].mana == 0) {
            wizard_records[p].mana = wizard_records[p].gold / 4;
            wizard_records[p].gold = wizard_records[p].gold / 2;
        }
        if (FUN_0FFA8(10) == 1) {
            if (wizard_records[p].mana < wizard_records[p].gold / 5) {
                if (wizard_records[p].gold > 100) {
                    x = wizard_records[p].gold;
                    y = wizard_records[p].mana;
                    y += x / 4;
                    x -= x / 2;
                    if (y > 30000L) y = 30000L;
                    if (x > 30000L) x = 30000L;
                    wizard_records[p].gold = x;
                    wizard_records[p].mana = y;
                }
            } else if (wizard_records[p].gold < wizard_records[p].mana / 4) {
                if (wizard_records[p].mana > 100) {
                    x = wizard_records[p].gold;
                    y = wizard_records[p].mana;
                    x += y / 4;
                    y -= y / 2;
                    if (y > 30000L) y = 30000L;
                    if (x > 30000L) x = 30000L;
                    wizard_records[p].gold = x;
                    wizard_records[p].mana = y;
                }
            } else if (game_turn < 100) {
                if (wizard_records[p].mana > 50) {
                    x = wizard_records[p].gold;
                    y = wizard_records[p].mana;
                    x += y / 4;
                    y -= y / 2;
                    if (y > 30000L) y = 30000L;
                    if (x > 30000L) x = 30000L;
                    wizard_records[p].gold = x;
                    wizard_records[p].mana = y;
                }
            }
        }
    }
}

void far FUN_CD083(int p1)
{
    register int p = p1;
    register int city;
    int a, b, c, tries, value, other, deficit;
    a = 0;
    c = 0;
    b = 0;
    Wizard_Net_Income(p, &value, &deficit, &other);
    if (game_turn / 50 * 75 > value && wizard_records[p].tax_rate < 6)
        wizard_records[p].tax_rate++;
    Wizard_Net_Income(p, &value, &deficit, &other);
    if (value > 200 && wizard_records[p].tax_rate > 1)
        wizard_records[p].tax_rate--;
    if (wizard_records[p].tax_rate > 4)
        wizard_records[p].tax_rate = 4;
    tries = 0;
    if (deficit < 0) {
        deficit = -deficit;
        while (deficit > 0 && tries < 50) {
            city = FUN_0FFA8(city_count) - 1;
            if (city_list[city].owner == p && city_list[city].farmers < city_list[city].population) {
                city_list[city].farmers = city_list[city].farmers + 1;
                deficit -= 2;
            }
            tries++;
        }
    }
}

void far FUN_CD1DD(void)
{
    int a;
    register int i;
    register int b;

    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == 5) {
            a = FUN_C1A99(i);
            b = Count_Units_At(city_list[i].x, city_list[i].y, city_list[i].plane);
            if (city_list[i].race == 6 || city_list[i].buildings[0x29 - 0x1F] == 1) {
                city_list[i].farmers = (a + b) / 3;
                if ((a + b) % 3) {
                    city_list[i].farmers = city_list[i].farmers + 1;
                }
            } else {
                city_list[i].farmers = (a + b) / 2;
                if ((a + b) % 2) {
                    city_list[i].farmers = city_list[i].farmers + 1;
                }
            }
            if (city_list[i].farmers > city_list[i].population) {
                city_list[i].farmers = city_list[i].population;
            }
        }
    }
}

void far FUN_CD376(int p1)
{
    int v;
    int a[60];
    int b[60];
    register int i;
    for (i = 0; i < 60; i++) {
        a[i] = 0;
        b[i] = 0;
    }
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == p1) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x20) {
                v = square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x];
                if (v != 0 && v < 60) {
                    a[v]++;
                    if (a[v] > 1) Remove_Unit(i, 0);
                }
            }
            if (unit_types[unit_list[i].unit_type].construction > 0 && game_turn > 200) {
                v = square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x];
                if (v != 0 && v < 60) {
                    b[v]++;
                    if (b[v] > 1) Remove_Unit(i, 0);
                }
            }
        }
    }
}

void far FUN_CD52A(void)
{
    register int i;
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner != 0 && (unit_list[i].mutations & 0xC0) &&
            unit_types[unit_list[i].unit_type].resistance < 7)
            Remove_Unit(i, 0);
}

void far FUN_CD58D(void)
{
    int i;

    EMM_Map_Four_Pages_Multiple(0, contxxx_emm_handle);
    landmass_square_x[0] = (char far *)Segment_To_Far_Pointer(emm_page_frame);
    landmass_square_x[1] = (char far *)Segment_To_Far_Pointer(emm_page_frame + 100);
    landmass_square_y[0] = (char far *)Segment_To_Far_Pointer(emm_page_frame + 200);
    landmass_square_y[1] = (char far *)Segment_To_Far_Pointer(emm_page_frame + 300);
    landmass_square_next[0] = Segment_To_Far_Pointer(emm_page_frame + 400);
    landmass_square_next[1] = Segment_To_Far_Pointer(emm_page_frame + 600);
    landmass_square_heads[0] = Segment_To_Far_Pointer(emm_page_frame + 800);
    landmass_square_heads[1] = Segment_To_Far_Pointer(emm_page_frame + 825);
    ai_group_x = (signed char far *)Segment_To_Far_Pointer(emm_page_frame + 850);
    ai_group_y = (signed char far *)Segment_To_Far_Pointer(emm_page_frame + 860);
    ai_group_plane = (signed char far *)Segment_To_Far_Pointer(emm_page_frame + 870);
    ai_group_types = (signed char far *)Segment_To_Far_Pointer(emm_page_frame + 880);
    ai_group_sizes = (signed char far *)Segment_To_Far_Pointer(emm_page_frame + 890);
    ai_square_threats[0] = (unsigned far *)Segment_To_Far_Pointer(emm_page_frame + 900);
    ai_square_threats[1] = (unsigned far *)Segment_To_Far_Pointer(emm_page_frame + 1500);
    coastal_square_x[0] = (char far *)Segment_To_Far_Pointer(emm_page_frame + 2100);
    coastal_square_x[1] = (char far *)Segment_To_Far_Pointer(emm_page_frame + 2200);
    coastal_square_y[0] = (char far *)Segment_To_Far_Pointer(emm_page_frame + 2300);
    coastal_square_y[1] = (char far *)Segment_To_Far_Pointer(emm_page_frame + 2400);
    coastal_square_next[0] = Segment_To_Far_Pointer(emm_page_frame + 2500);
    coastal_square_next[1] = Segment_To_Far_Pointer(emm_page_frame + 2700);
    coastal_square_heads[0] = Segment_To_Far_Pointer(emm_page_frame + 2900);
    coastal_square_heads[1] = Segment_To_Far_Pointer(emm_page_frame + 3000);
    for (i = 0; i < 80; i++) {
        ai_group_units[i] = Segment_To_Far_Pointer(emm_page_frame + i * 2 + 3200);
    }
}

void far FUN_CD798(void)
{
    int x;
    int y;
    int i;
    int count[2];
    int type;
    int prev;
    register int plane;

    FUN_CD58D();
    for (i = 0; i < 60; i++) {
        landmass_square_heads[0][i] = -1;
        landmass_square_heads[1][i] = -1;
    }
    for (i = 0; i < 1600; i++) {
        landmass_square_next[0][i] = -1;
        landmass_square_next[1][i] = -1;
    }
    count[0] = 0;
    count[1] = 0;
    for (plane = 0; plane < 2; plane++) {
        for (y = 0; y < 40; y++) {
            for (x = 0; x < 60; x++) {
                type = square_landmass[plane][y][x];
                if (type == 0) continue;
                if (landmass_square_heads[plane][type] == -1) {
                    landmass_square_heads[plane][type] = count[plane];
                } else {
                    i = landmass_square_heads[plane][type];
                    prev = i;
                    while (i != -1) {
                        prev = i;
                        i = landmass_square_next[plane][i];
                    }
                    landmass_square_next[plane][prev] = count[plane];
                }
                landmass_square_x[plane][count[plane]] = x;
                landmass_square_y[plane][count[plane]] = y;
                landmass_square_next[plane][count[plane]] = -1;
                count[plane]++;
            }
        }
    }
    Map_EMM_Data();
}

void far FUN_CD965(void)
{
    int x;
    int y;
    int i;
    int count[2];
    int type;
    int prev;
    int dx;
    int dy;
    int found;
    register int plane;

    FUN_CD58D();
    for (i = 0; i < 60; i++) {
        coastal_square_heads[0][i] = -1;
        coastal_square_heads[1][i] = -1;
    }
    count[0] = 0;
    count[1] = 0;
    for (plane = 0; plane < 2; plane++) {
        for (y = 0; y < 40; y++) {
            for (x = 0; x < 60; x++) {
                type = square_landmass[plane][y][x];
                if (type == 0) continue;
                found = 0;
                for (dx = -1; dx < 2 && found == 0; dx++) {
                    for (dy = -1; dy < 2 && found == 0; dy++) {
                        if (Square_Is_Sea(x + dx, y + dy, plane) == 1) {
                            found = 1;
                        }
                    }
                }
                if (found == 1) {
                    if (coastal_square_heads[plane][type] == -1) {
                        coastal_square_heads[plane][type] = count[plane];
                    } else {
                        i = coastal_square_heads[plane][type];
                        prev = i;
                        while (i != -1) {
                            prev = i;
                            i = coastal_square_next[plane][i];
                        }
                        coastal_square_next[plane][prev] = count[plane];
                    }
                    coastal_square_x[plane][count[plane]] = x;
                    coastal_square_y[plane][count[plane]] = y;
                    coastal_square_next[plane][count[plane]] = -1;
                    count[plane]++;
                }
            }
        }
    }
    Map_EMM_Data();
}

