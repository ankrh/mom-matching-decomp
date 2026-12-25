/*
 * The computer players' turn: surveying the map and rating its landmasses, then each wizard's power
 * distribution, taxes, alchemy and use of units; and the AI's tables of landmass squares.
 */
#include "GLOBALS.H"
int unused_6F60 = 0;
char unused_6F62[20] = {2, 3, 4, 5, 6, 7, 8, 0, 0, 0, 0, 0, 10, 0, 10, 0, 50, 0, 50, 0};

/* Whether computer wizard `player` hires a mercenary costing `cost` gold: not before turn 50,
   and only if the cost is at most half its gold. Returns 1 if so, else 0.
   Changed in CP 1.60 (IW129): the computer hires from turn 40, not 50, never Spearmen or Swordsmen,
   a ship whenever it can pay, and otherwise before turn 70 one costing up to a quarter of its gold,
   before turn 127 one costing 80 to a third of its gold, and later 120 to a third. */
int far AI_Will_Hire_Mercenary(int player, int cost)
{
    if (game_turn < 50) return 0;
    if (wizard_records[player].gold / 2 < cost) return 0;
    return 1;
}

/* The computer players' overland turn: each computer wizard still in the game (only the Time Stop
   caster while one runs) plans, casts, builds and moves its units, then the neutral player does.
   Changed in CP 1.60 (W179AI, W557AI): the computer goes on casting and picking spells while its
   casting skill left this turn covers them, picking again correctly after a Spell Blast.
   Changed in CP 1.60 (W351FIX): each computer wizard moves its units right after planning their
   orders, before the next wizard plans.
   Changed in CP 1.60 (W357AI, W367AI, W373AI, W396FIX): at the start of each computer turn every
   computer unit's go-to and move orders are cleared, so it gets fresh orders, except settlers and
   engineers not on a square with a ship.
   Changed in CP 1.60 (W548AI): the landmass evaluation (AI_Evaluate_Landmasses) is no longer
   done. */
void far AI_Take_Overland_Turn(void)
{
    register int player;
    int i;

    /* a unit off the map loses its owner */
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].plane < PLANE_ARCANUS || unit_list[i].plane > PLANE_MYRROR) {
            unit_list[i].plane = PLANE_ARCANUS;
            unit_list[i].owner = PLAYER_NONE;
        }
        if (unit_list[i].x < 0 || unit_list[i].x >= MAP_WIDTH) {
            unit_list[i].x = 0;
            unit_list[i].owner = PLAYER_NONE;
        }
        if (unit_list[i].y < 0 || unit_list[i].y >= MAP_HEIGHT) {
            unit_list[i].y = 0;
            unit_list[i].owner = PLAYER_NONE;
        }
    }
    Map_EMM_Data();
    AI_Allocate_Tables();
    /* time_stop_player is the Time Stop caster + 1; a wizard with neither fortress nor
       Spell of Return under way is out of the game */
    for (player = 1; player < num_players; player++) {
        if (time_stop_player != 0 && time_stop_player - 1 != player) continue;
        if (wizard_fortresses[player].active != 1 && wizard_records[player].casting_spell !=
            SPELL_SPELL_OF_RETURN)
            continue;
        summoning_circle_countdown[player]--;
        AI_Set_Hostility(player);
        AI_Set_Mode(player);
        unused_6F60 = 0;
        AI_List_Hostile_Wizards(player);
        AI_Survey_Cities_And_Groups(player);
        AI_Evaluate_Landmasses(player);
        AI_Choose_Target_Landmass(player);
        if (wizard_records[player].casting_cost_left <= 0 && wizard_records[player].casting_spell != SPELL_NONE) {
            Cast_Overland_Spell(player);
            Map_EMM_Data();
            wizard_records[player].casting_spell = SPELL_NONE;
            if (ai_refresh_needed == 1) {
                AI_Allocate_Tables();
                AI_List_Hostile_Wizards(player);
                AI_Survey_Cities_And_Groups(player);
            }
            if (wizard_records[player].casting_spell == SPELL_NONE) AI_Pick_Overland_Spell(player);
        }
        if (wizard_records[player].casting_spell == SPELL_NONE) AI_Pick_Overland_Spell(player);
        Map_EMM_Data();
        AI_Set_Power_Distribution(player);
        AI_Cancel_Harmful_Enchantments(player);
        AI_Balance_Gold_And_Mana(player);
        AI_Set_Tax_Rate_And_Farmers(player);
        unused_8FC4 = 0;
        unused_8FC6 = 0;
        /* LATENT BUG: a computer wizard's peace treaty turns would run down by two a turn, and
           below 0. This loop counts down each of its peace_turns that is not 0, and
           Count_Down_Peace_Turns counts them down again at the same end of turn. Nothing sets it
           off: only the human's peace_turns are ever set above 0 (Make_Peace_Treaty,
           Threaten_Or_Break_Treaty), so a computer wizard's are -1 (Init_Wizard_AI_State) or 0,
           and Count_Down_Peace_Turns puts them back to 0. Fixed in CP 1.60 (W223DIPL). */
        for (i = 0; i < num_players; i++)
            if (wizard_records[player].peace_turns[i] != 0)
                wizard_records[player].peace_turns[i] -= 1;
        AI_Manage_City_Production(player);
        AI_Build_Square_Threats(player);
        AI_Update_Landmass_Plans(player);
        AI_Give_Unit_Orders(player);
        Map_EMM_Data();
        AI_Trim_Settlers_And_Engineers(player);
    }
    Map_EMM_Data();
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner != PLAYER_HUMAN) unit_list[i].move_blocked = 0;
    for (player = 1; player < num_players; player++)
        if ((time_stop_player == 0 || time_stop_player - 1 == player) &&
            (wizard_fortresses[player].active == 1 || wizard_records[player].casting_spell == SPELL_SPELL_OF_RETURN))
            Carry_Out_Unit_Orders(player);
    /* then the neutral player's cities and units */
    /* BUG: during a wizard's Time Stop raiders and rampaging monsters still come out of neutral
       cities and lairs, though they cannot move until it ends. Carry_Out_Unit_Orders tests
       time_stop_player for the neutral player too, but nothing tests it for the rest of its turn. */
    Map_EMM_Data();
    AI_Manage_City_Production(PLAYER_NEUTRAL);
    AI_Set_Neutral_City_Farmers();
    AI_Send_Neutral_Groups();
    Carry_Out_Unit_Orders(PLAYER_NEUTRAL);
    AI_Spawn_Raiders();
    AI_Spawn_Rampaging_Monsters();
    AI_Trim_Neutral_Garrisons();
    AI_Disband_Units_In_Stasis();
}

/* Rates each landmass of both planes for wizard `player`: own and enemy strength (groups, lair
   guards), own and enemy value (cities, nodes), and the surplus of own strength over enemy
   strength and a tenth of own value, less a margin of 25.
   Changed in CP 1.60 (W548AI): it is no longer called and its code is blanked. */
void far AI_Evaluate_Landmasses(int player)
{
    int landmass, plane, surplus;
    int i;

    for (i = 0; i < NUM_LANDMASSES; i++) {
        ai_landmass_own_strength[PLANE_ARCANUS][i] = 0; ai_landmass_own_strength[PLANE_MYRROR][i] = 0;
        ai_landmass_enemy_strength[PLANE_ARCANUS][i] = 0; ai_landmass_enemy_strength[PLANE_MYRROR][i] = 0;
        ai_landmass_own_value[PLANE_ARCANUS][i] = 0; ai_landmass_own_value[PLANE_MYRROR][i] = 0;
        unused_ai_landmass_enemy_value[PLANE_ARCANUS][i] = 0; unused_ai_landmass_enemy_value[PLANE_MYRROR][i] = 0;
    }
    for (i = 0; i < ai_num_own_groups; i++) {
        plane = ai_own_groups[i].plane;
        landmass = square_landmass[plane][ai_own_groups[i].y][ai_own_groups[i].x];
        if (landmass < NUM_LANDMASSES) ai_landmass_own_strength[plane][landmass] += ai_own_groups[i].strength / 10;
    }
    for (i = 0; i < ai_num_enemy_groups; i++) {
        plane = enemy_groups[i].plane;
        landmass = square_landmass[plane][enemy_groups[i].y][enemy_groups[i].x];
        if (landmass < NUM_LANDMASSES) ai_landmass_enemy_strength[plane][landmass] += enemy_groups[i].strength / 10;
    }
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].active == 1) {
            plane = lair_sites[i].plane;
            landmass = square_landmass[plane][lair_sites[i].y][lair_sites[i].x];
            if (landmass < NUM_LANDMASSES) {
                ai_landmass_enemy_strength[plane][landmass] +=
                    (lair_sites[i].guard1_count & 15) * (unit_types[lair_sites[i].guard1_unit_type].cost /
                    10);
                ai_landmass_enemy_strength[plane][landmass] +=
                    (lair_sites[i].guard2_count & 15) * (unit_types[lair_sites[i].guard2_unit_type].cost /
                    10);
            }
        }
    }
    for (i = 0; i < city_count; i++) {
        plane = city_list[i].plane;
        landmass = square_landmass[plane][city_list[i].y][city_list[i].x];
        if (landmass < NUM_LANDMASSES) {
            ai_landmass_own_value[plane][landmass] += ai_city_own_value[i];
            unused_ai_landmass_enemy_value[plane][landmass] += ai_city_enemy_value[i];
        }
    }
    for (i = 0; i < NUM_NODES; i++) {
        plane = magic_nodes[i].plane;
        landmass = square_landmass[plane][magic_nodes[i].y][magic_nodes[i].x];
        if (landmass < NUM_LANDMASSES) {
            if (magic_nodes[i].owner == player)
                ai_landmass_own_value[plane][landmass] += magic_nodes[i].power * (game_magic + 1) * 2;
            else
                unused_ai_landmass_enemy_value[plane][landmass] += magic_nodes[i].power * (game_magic + 1) * 2;
        }
    }
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (landmass = 0; landmass < NUM_LANDMASSES; landmass++) {
            surplus = ai_landmass_own_strength[plane][landmass] -
                ai_landmass_own_value[plane][landmass] / 10 - ai_landmass_enemy_strength[plane][landmass];
            if (surplus > 0) {
                surplus -= 25;
                if (surplus < 0) surplus = 0;
            }
            ai_landmass_surplus[plane][landmass] = surplus;
        }
    }
}

/* Every 16..25 turns sets computer wizard `player`'s power distribution: with no spell left to
   learn, half its research share to skill; else five rolls of 10% by its objective, mode, skill and
   mana. Returns 0 while the timer runs; after setting it, falls off the end with no value.
   Changed in CP 1.60 (W224AI): the split is set every turn from 0/0/20 plus 8 rolls (was 10/10/30
   plus 5), Militarists lean to mana and Perfectionists to skill, skill under 250 gets a roll, the
   first 30 turns give research 0 and mana 75, and research is no longer forced to 70% for Fire
   Elemental or Spell of Mastery.
   Changed in CP 1.60 (W267AI): while the computer casts Time Stop all its power goes to mana. */
int far AI_Set_Power_Distribution(int player)
{
    int realm;
    int spell;
    int learnable;
    int roll;
    int skill;
    int mana;
    int share;  /* SHARE_ constants */

    skill = Calculate_Wizard_Skill(player);
    mana = wizard_records[player].mana;
    wizard_records[player].power_distribution_timer--;
    if (wizard_records[player].power_distribution_timer > 0)
        return 0;
    wizard_records[player].power_distribution_timer = Roll_Die(10) + 15;
    learnable = 0;
    for (realm = 0; realm < NUM_REALMS && learnable == 0; realm++) {
        for (spell = 0; spell < SPELLS_PER_REALM && learnable == 0; spell++) {
            if (wizard_records[player].spell_status[realm][spell] == SPELL_STATUS_LEARNABLE)
                learnable++;
        }
    }
    if (learnable == 0) {
        /* BUG: a computer wizard with no spell left to research soon puts all its power into mana
           and none into casting skill. The skill share is set to half the research share instead
           of having half of it added, and the research share to 0, so from the next setting on
           skill gets 0 and mana 100. Fixed in CP 1.60 (W672FIX). */
        wizard_records[player].skill_percent = wizard_records[player].research_percent / 2;
        wizard_records[player].research_percent = 0;
    } else {
        wizard_records[player].research_percent = 10;
        wizard_records[player].skill_percent = 10;
        wizard_records[player].mana_percent = 30;
        for (roll = 0; roll < 5; roll++) {
            share = Roll_Die(3) - 1;
            if (wizard_records[player].objective == OBJECTIVE_THEURGIST && Roll_Die(3) == 1)
                share = SHARE_RESEARCH;
            if (wizard_records[player].objective == OBJECTIVE_MILITARIST && Roll_Die(3) == 1)
                share = SHARE_SKILL;
            if (wizard_records[player].objective == OBJECTIVE_PERFECTIONIST && Roll_Die(3) == 1)
                share = SHARE_MANA;
            if (Calculate_Wizard_Skill(player) > 100 && Roll_Die(3) == 1)
                share = SHARE_RESEARCH;
            if (wizard_records[player].alchemy != 0 && Roll_Die(3) == 1)
                share = SHARE_MANA;
            if (wizard_records[player].ai_mode == 6 && Roll_Die(3) == 1)  /* never: AI_Set_Mode sets 0..5 */
                share = SHARE_MANA;
            if (wizard_records[player].ai_mode == AI_MODE_RESEARCH && Roll_Die(3) == 1)
                share = SHARE_RESEARCH;
            if (wizard_records[player].ai_mode == AI_MODE_SKILL && Roll_Die(3) == 1)
                share = SHARE_SKILL;
            if (wizard_records[player].mana < game_turn * 3 && Roll_Die(2) == 1)
                share = SHARE_MANA;
            if (wizard_records[player].mana > 1000) {
                if (Roll_Die(2) == 1)
                    share = SHARE_RESEARCH;
                else
                    share = SHARE_SKILL;
            }
            /* no more skill while mana is under a quarter of it */
            if (share == SHARE_SKILL && mana * 4 < skill)
                share = SHARE_MANA;
            switch (share) {
            case SHARE_SKILL:
                wizard_records[player].skill_percent += 10;
                break;
            case SHARE_MANA:
                wizard_records[player].mana_percent += 10;
                break;
            case SHARE_RESEARCH:
                wizard_records[player].research_percent += 10;
                break;
            }
        }
        /* BUG: from turn 30 a computer wizard researching Fire Elemental puts 70% of its power into
           research, 10% into casting skill and 20% into mana whatever its rolls, and one
           researching Spell of Mastery gets no such push. The test is for researching_spell
           SPELL_FIRE_ELEMENTAL (90) where SPELL_SPELL_OF_MASTERY was meant, the same mix-up as in
           AI_Choose_Target_Landmass. */
        if (wizard_records[player].researching_spell == SPELL_FIRE_ELEMENTAL) {
            wizard_records[player].research_percent = 70;
            wizard_records[player].skill_percent = 10;
            wizard_records[player].mana_percent = 20;
        }
        if (wizard_records[player].casting_spell == SPELL_SPELL_OF_MASTERY) {
            wizard_records[player].research_percent = 0;
            wizard_records[player].skill_percent = 10;
            wizard_records[player].mana_percent = 90;
        }
        if (game_turn < 30) {
            wizard_records[player].research_percent = 35;
            wizard_records[player].skill_percent = 25;
            wizard_records[player].mana_percent = 40;
        }
    }
    /* mana takes what research and skill leave */
    wizard_records[player].mana_percent = 100 - wizard_records[player].skill_percent -
        wizard_records[player].research_percent;
}

/* Returns 1 if wizard `player` knows spell `spell` (a spell_data index, 0 for none), else 0. */
int far Wizard_Knows_Spell(int player, int spell)
{
    if (spell == SPELL_NONE)
        return 0;
    if (wizard_records[player].spell_status[(spell - 1) / SPELLS_PER_REALM][(spell - 1) % SPELLS_PER_REALM]
        == SPELL_STATUS_KNOWN)
        return 1;
    return 0;
}

/* Returns how many spells wizard `player` knows, over all realms. */
int far Count_Known_Spells(int player)
{
    int realm, spell, count;

    count = 0;
    for (realm = 0; realm < NUM_REALMS; realm++)
        for (spell = 0; spell < SPELLS_PER_REALM; spell++)
            if (wizard_records[player].spell_status[realm][spell] == SPELL_STATUS_KNOWN)
                count++;
    return count;
}

/* Surveys the map for computer wizard `player`: values its and its enemies' cities, gathers its
   own and all other units by square into groups, rates the forces at each city and counts its
   transports. It also handles the neutral player, which no caller passes.
   Changed in CP 1.60 (IW136): a group is marked as holding a hero only for unit types below 34, no
   longer up to 39, which take in ships, the Catapult and Barbarian Spearmen.
   Changed in CP 1.60 (W279AI): an enemy's fortress city adds 7, not 200, to its value as a target
   for curses.
   Changed in CP 1.60 (W548AI): it lists up to 345 of the computer's own groups, not 80, and no
   longer lists enemy groups. */
void far AI_Survey_Cities_And_Groups(int player)
{
    int city;
    int owner;
    int j;
    int found;
    int rating;
    int flying;
    int wind_walking;
    int hero_or_ship;
    int melds;
    int crosses_water;
    int k;
    int unit;

    for (city = 0; city < city_count; city++) {
        unused_ai_city_enemy_strength[city] = 0;
        ai_city_own_strength[city] = 0;
        ai_city_enemy_value[city] = 0;
        ai_city_own_value[city] = 0;
        owner = city_list[city].owner;
        if (owner == player) {
            /* population, doubled for the Myrran races Beastmen, Dark Elf, Draconian and Dwarven */
            /* BUG: Troll cities, the computer's own and its enemies' alike, are not valued double
               as the other Myrran races' are. The race tests have 14, which no city has, where
               Troll (13) was meant. */
            ai_city_own_value[city] = city_list[city].population;
            if (city_list[city].race == RACE_BEASTMEN || city_list[city].race == RACE_DARK_ELF ||
                city_list[city].race == RACE_DRACONIAN ||
                city_list[city].race == RACE_DWARVEN || city_list[city].race == RACE_NONE)
                ai_city_own_value[city] *= 2;
            ai_city_own_value[city] += city_list[city].num_buildings * 2;
            if (wizard_fortresses[player].x == city_list[city].x && wizard_fortresses[player].y == city_list[city].y &&
                wizard_fortresses[player].plane == city_list[city].plane)
                ai_city_own_value[city] += game_turn * 2;
        } else if ((wizard_records[player].hostility[owner] >= HOSTILITY_HOSTILE &&
            wizard_records[player].peace_turns[owner] == 0) || owner == PLAYER_NEUTRAL) {
            ai_city_enemy_value[city] = city_list[city].population;
            if (city_list[city].race == RACE_BEASTMEN || city_list[city].race == RACE_DARK_ELF ||
                city_list[city].race == RACE_DRACONIAN ||
                city_list[city].race == RACE_DWARVEN || city_list[city].race == RACE_NONE)
                ai_city_enemy_value[city] *= 2;
            ai_city_enemy_value[city] += city_list[city].num_buildings * 2;
            if (wizard_fortresses[owner].x == city_list[city].x && wizard_fortresses[owner].y == city_list[city].y &&
                wizard_fortresses[owner].plane == city_list[city].plane && owner != PLAYER_NEUTRAL)
                ai_city_enemy_value[city] += 200;
            /* BUG: the computer favors the human player's cities as targets no more than other
               enemies' cities: each wizard values every enemy city double, or none, by whether one
               city record that has nothing to do with them reads as the human's: number
               unit_count for the first computer wizard to plan each turn, number num_players for
               the others. With more units than cities but fewer than 100, the first is an unused
               record past the last city, which in a new game reads as the human's; from 100 units
               on it lies past the 100-city table, in whatever data follows. `unit`, not yet set
               here, indexes city_list where `city` was likely meant; it holds what
               AI_Take_Overland_Turn's `i` left in its register: unit_count after its first loop,
               num_players after its peace_turns loop. */
            if (city_list[unit].owner == PLAYER_HUMAN)
                ai_city_enemy_value[city] *= 2;
        }
    }
    ai_num_own_groups = 0;
    ai_num_enemy_groups = 0;
    for (unit = 0; unit < unit_count; unit++) {
        rating = Unit_Rating(unit);
        flying = Unit_Is_Flying(unit);
        wind_walking = Unit_Has_Wind_Walking(unit);
        crosses_water = Unit_Can_Cross_Water(unit);
        /* unit types 0-39: the heroes, the ships, the Catapult and Barbarian Spearmen */
        if (unit_list[unit].unit_type < UNIT_BARBARIAN_SWORDSMEN) hero_or_ship = 1; else hero_or_ship = 0;
        if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_MELD_WITH_NODE) melds = 1; else melds = 0;
        /* one of its own units: added to the group on its square, or the first of a new one. Transports, engineers
           and settlers add nothing to the group's strength, and heroes and ships two thirds of their rating. */
        if (unit_list[unit].owner == player) {
            if (ai_num_own_groups < MAX_AI_GROUPS) {
                found = 0;
                for (j = 0; j < ai_num_own_groups && found == 0; j++) {
                    if (unit_list[unit].x == ai_own_groups[j].x && unit_list[unit].y == ai_own_groups[j].y &&
                        unit_list[unit].plane == ai_own_groups[j].plane) {
                        ai_own_groups[j].num_units += 1;
                        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_TRANSPORT;
                            ai_own_groups[j].transport_room += unit_types[unit_list[unit].unit_type].transport_capacity;
                            rating = 0;
                        } else if (crosses_water == 0 && flying == 0) {
                            ai_own_groups[j].transport_room -= 1;
                        }
                        if (unit_types[unit_list[unit].unit_type].construction > 0) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_CONSTRUCTION;
                            rating = 0;
                        }
                        if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_PURIFY)
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_PURIFY;
                        if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_CREATE_OUTPOST;
                            rating = 0;
                        }
                        if (player == PLAYER_NEUTRAL &&
                            (unit_types[unit_list[unit].unit_type].abilities & ABILITY_FANTASTIC)) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_CREATE_OUTPOST;
                            rating = 0;
                        }
                        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_TRANSPORT;
                            rating = 0;
                        }
                        if (flying == 0 && crosses_water == 0)
                            ai_own_groups[j].flags = ai_own_groups[j].flags & ~AI_GROUP_CROSSES_WATER;
                        if (wind_walking == 1) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_WIND_WALKING;
                            ai_own_groups[j].transport_room = 8;
                        }
                        if (hero_or_ship == 1) {
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_HERO_OR_SHIP;
                            rating = rating * 2 / 3;
                        }
                        if (melds == 1)
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_MELD_WITH_NODE;
                        if (unit_types[unit_list[unit].unit_type].construction > 0) {
                            rating = 0;
                            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_CONSTRUCTION;
                        }
                        ai_own_groups[j].strength += rating;
                        if (unit_list[unit].order == ORDER_BUILD_ROAD)
                            ai_own_groups[j].group_order = ORDER_BUILD_ROAD;
                        else if (ai_own_groups[j].group_order != ORDER_BUILD_ROAD &&
                            unit_list[unit].order == ORDER_GO_TO)
                            ai_own_groups[j].group_order = ORDER_GO_TO;
                        found = 1;
                    }
                }
                if (found == 0) {
                    ai_own_groups[ai_num_own_groups].x = unit_list[unit].x;
                    ai_own_groups[ai_num_own_groups].y = unit_list[unit].y;
                    ai_own_groups[ai_num_own_groups].plane = unit_list[unit].plane;
                    ai_own_groups[ai_num_own_groups].flags = AI_GROUP_CROSSES_WATER;
                    ai_own_groups[ai_num_own_groups].strength = 0;
                    ai_own_groups[ai_num_own_groups].transport_room = 0;
                    ai_own_groups[ai_num_own_groups].num_units = 1;
                    ai_own_groups[ai_num_own_groups].landmass = 0;
                    ai_own_groups[ai_num_own_groups].landmass =
                        square_landmass[unit_list[unit].plane][unit_list[unit].y][unit_list[unit].x];
                    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags |
                            AI_GROUP_TRANSPORT;
                        ai_own_groups[ai_num_own_groups].transport_room +=
                            unit_types[unit_list[unit].unit_type].transport_capacity;
                        rating = 0;
                    } else if (crosses_water == 0 && flying == 0) {
                        ai_own_groups[ai_num_own_groups].transport_room =
                            ai_own_groups[ai_num_own_groups].transport_room - 1;
                    }
                    if (unit_types[unit_list[unit].unit_type].construction > 0) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags |
                            AI_GROUP_CONSTRUCTION;
                        rating = 0;
                    }
                    if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_PURIFY)
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags |
                            AI_GROUP_PURIFY;
                    if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags |
                            AI_GROUP_CREATE_OUTPOST;
                        rating = 0;
                    }
                    if (flying == 0 && crosses_water == 0)
                        ai_own_groups[ai_num_own_groups].flags =
                            ai_own_groups[ai_num_own_groups].flags & ~AI_GROUP_CROSSES_WATER;
                    if (wind_walking == 1) {
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags |
                            AI_GROUP_WIND_WALKING;
                        ai_own_groups[ai_num_own_groups].transport_room = 8;
                    }
                    if (hero_or_ship == 1)
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags |
                            AI_GROUP_HERO_OR_SHIP;
                    if (melds == 1)
                        ai_own_groups[ai_num_own_groups].flags = ai_own_groups[ai_num_own_groups].flags |
                            AI_GROUP_MELD_WITH_NODE;
                    ai_own_groups[ai_num_own_groups].strength = rating;
                    ai_own_groups[ai_num_own_groups].group_order = unit_list[unit].order;
                    if (unit_list[unit].order == ORDER_BUILD_ROAD)
                        ai_own_groups[ai_num_own_groups].group_order = ORDER_BUILD_ROAD;
                    else if (ai_own_groups[ai_num_own_groups].group_order != ORDER_BUILD_ROAD &&
                        unit_list[unit].order == ORDER_GO_TO)
                        ai_own_groups[ai_num_own_groups].group_order = ORDER_GO_TO;
                    /* the neutrals keep a new group only if its unit can Create Outpost and it stands
                       outside a city */
                    if (player == PLAYER_NEUTRAL) {
                        found = 0;
                        if ((ai_own_groups[ai_num_own_groups].flags & AI_GROUP_CREATE_OUTPOST) == 0)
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
                        ai_city_own_strength[j] += rating;
                }
            }
        } else if (ai_num_enemy_groups < MAX_AI_ENEMY_GROUPS) {
            /* a unit in a city joins no enemy group */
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
                        rating = 0;
                    if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST)
                        rating = 0;
                    if (unit_types[unit_list[unit].unit_type].construction > 0)
                        rating = 0;
                    enemy_groups[j].strength += rating;
                    found = 1;
                }
            }
            if (found == 0) {
                enemy_groups[ai_num_enemy_groups].x = unit_list[unit].x;
                enemy_groups[ai_num_enemy_groups].y = unit_list[unit].y;
                enemy_groups[ai_num_enemy_groups].plane = unit_list[unit].plane;
                if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
                    rating = 0;
                if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST)
                    rating = 0;
                if (unit_types[unit_list[unit].unit_type].construction > 0)
                    rating = 0;
                enemy_groups[ai_num_enemy_groups].strength = rating;
                ai_num_enemy_groups++;
            }
            /* full rating to a city it stands in, half to one within two squares */
            for (j = 0; j < city_count; j++) {
                if (unit_list[unit].plane == city_list[j].plane) {
                    if (unit_list[unit].x == city_list[j].x && unit_list[unit].y == city_list[j].y)
                        unused_ai_city_enemy_strength[j] += rating;
                    else if (abs(unit_list[unit].x - city_list[j].x) < 3 &&
                             abs(unit_list[unit].y - city_list[j].y) < 3)
                        unused_ai_city_enemy_strength[j] += rating / 2;
                }
            }
        }
    }
    /* BUG: with more than 100 enemy groups on the map, a computer wizard hostile (2, not at war)
       to the last city's owner garbles the squares, flags and strengths of up to its first 28
       groups. This loop runs to ai_num_enemy_groups, not city_count, and tests hostility[owner]
       with `owner` left as the last city's; past index 99 it doubles words beyond the 100-city
       unused_ai_city_enemy_strength, in ai_own_groups, which follows it. The doubled threats
       themselves are never read. Fixed in CP 1.60 (W467FIX). */
    for (unit = 0; unit < ai_num_enemy_groups; unit++)
        if (wizard_records[player].hostility[owner] == HOSTILITY_HOSTILE)
            unused_ai_city_enemy_strength[unit] *= 2;
    /* BUG: a computer wizard's Wind Walking groups are not marked as able to cross water; its
       group numbered as the cities are many is instead, or with 80 cities or more a byte of an
       enemy group's record (its landmass, row or strength). `j`, left at city_count by the loops
       above, indexes ai_own_groups where `unit` was meant. */
    for (unit = 0; unit < ai_num_own_groups; unit++)
        if (ai_own_groups[unit].flags & AI_GROUP_WIND_WALKING)
            ai_own_groups[j].flags = ai_own_groups[j].flags | AI_GROUP_CROSSES_WATER;
    ai_num_transports = 0;
    for (unit = 0; unit < unit_count; unit++)
        if (unit_list[unit].owner == player && unit_types[unit_list[unit].unit_type].transport_capacity > 0)
            ai_num_transports++;
}

/* Lists in ai_hostile_wizards (count in ai_num_hostile_wizards) the other wizards that wizard
   `player` is hostile to and has no peace turns left with.
   Changed in CP 1.60 (W271FIX): a wizard counts as hostile only once contacted, so curses are not
   aimed at wizards not met or already gone. */
void far AI_List_Hostile_Wizards(int player)
{
    int other;

    ai_num_hostile_wizards = 0;
    for (other = 0; other < num_players; other++) {
        if (wizard_records[player].hostility[other] >= HOSTILITY_HOSTILE &&
            wizard_records[player].peace_turns[other] == 0 && player != other) {
            ai_hostile_wizards[ai_num_hostile_wizards] = other;
            ai_num_hostile_wizards++;
        }
    }
}

/* Finds, among the landmasses holding something of the computer wizard's (ai_landmass_own_value),
   the one with the lowest ai_landmass_surplus below 10000; stores it and its plane (-1 if none)
   and returns 1 if one was found, else 0.
   Changed in CP 1.60 (IW129): its bytes hold part of AI_Will_Hire_Mercenary's new code. */
int far Unused_AI_Find_Weakest_Landmass(int *weakest_landmass, int *weakest_plane)
{
    int best_landmass, min_surplus;
    int plane, landmass, best_plane;

    best_landmass = -1;
    best_plane = -1;
    min_surplus = 10000;
    for (plane = 0; plane < NUM_PLANES; plane++)
        for (landmass = 0; landmass < NUM_LANDMASSES; landmass++)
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
    int count, unit;

    count = 0;
    for (unit = 0; unit < unit_count; unit++)
        if (unit_list[unit].x == x && unit_list[unit].y == y &&
            unit_list[unit].plane == plane)
            count++;
    return count;
}

/* Computer wizard `player`'s alchemy: banished, its gold becomes its mana; with the Alchemy retort,
   gold and mana split 90/10 (30/70 from turn 150); else, with no mana, half its gold at half rate,
   and 1 turn in 10 half the richer at half rate to the poorer (mana to gold before turn 100).
   Changed in CP 1.60 (IW137): an Alchemist keeps 70% of its gold before turn 150, not 90%, and 50%
   after, not 30%; other wizards, at 1 in 10, turn gold into mana when mana is under a quarter of
   their gold (was a fifth) and mana into gold when gold is under an eighth of their mana (was a
   quarter), with no early mana-to-gold before turn 100.
   Changed in CP 1.60 (W268AI): a non-Alchemist turns half its gold into mana at half rate when it
   has over 24000 gold or its mana is below a sixteenth of its gold, at most 30000 mana. */
void far AI_Balance_Gold_And_Mana(int player)
{
    long total;
    long gold;
    long mana;

    if (wizard_records[player].casting_spell == SPELL_SPELL_OF_RETURN) {  /* Spell of Return: banished */
        /* BUG: a banished computer wizard loses its saved mana each turn, left with only what its
           gold turns into. The mana is set to the gold (half of it without Alchemy) instead of
           having it added. Fixed in CP 1.60 (W582FIX). */
        if (wizard_records[player].alchemy == 1)
            wizard_records[player].mana = wizard_records[player].gold;
        else
            wizard_records[player].mana = wizard_records[player].gold / 2;
        wizard_records[player].gold = 0;
    } else if (wizard_records[player].alchemy == 1) {
        if (game_turn < 150) {
            total = wizard_records[player].gold + (long)wizard_records[player].mana;
            gold = total * 9 / 10;
            if (gold > MAX_GOLD) gold = MAX_GOLD;
            mana = total - gold;
            if (mana > MAX_MANA) mana = MAX_MANA;
        } else {
            total = (long)wizard_records[player].gold + (long)wizard_records[player].mana;
            mana = total * 7 / 10;
            if (mana > MAX_MANA) mana = MAX_MANA;
            gold = total - mana;
            if (gold > MAX_GOLD) gold = MAX_GOLD;
        }
        wizard_records[player].gold = gold;
        wizard_records[player].mana = mana;
    } else {
        if (wizard_records[player].mana == 0) {  /* half its gold at half rate */
            wizard_records[player].mana = wizard_records[player].gold / 4;
            wizard_records[player].gold /= 2;
        }
        if (Roll_Die(10) == 1) {
            if (wizard_records[player].mana < wizard_records[player].gold / 5) {
                if (wizard_records[player].gold > 100) {
                    gold = wizard_records[player].gold;
                    mana = wizard_records[player].mana;
                    mana += gold / 4;
                    gold -= gold / 2;
                    if (mana > MAX_MANA) mana = MAX_MANA;
                    if (gold > MAX_GOLD) gold = MAX_GOLD;
                    wizard_records[player].gold = gold;
                    wizard_records[player].mana = mana;
                }
            } else if (wizard_records[player].gold < wizard_records[player].mana / 4) {
                if (wizard_records[player].mana > 100) {
                    gold = wizard_records[player].gold;
                    mana = wizard_records[player].mana;
                    gold += mana / 4;
                    mana -= mana / 2;
                    if (mana > MAX_MANA) mana = MAX_MANA;
                    if (gold > MAX_GOLD) gold = MAX_GOLD;
                    wizard_records[player].gold = gold;
                    wizard_records[player].mana = mana;
                }
            } else if (game_turn < 100) {
                if (wizard_records[player].mana > 50) {
                    gold = wizard_records[player].gold;
                    mana = wizard_records[player].mana;
                    gold += mana / 4;
                    mana -= mana / 2;
                    if (mana > MAX_MANA) mana = MAX_MANA;
                    if (gold > MAX_GOLD) gold = MAX_GOLD;
                    wizard_records[player].gold = gold;
                    wizard_records[player].mana = mana;
                }
            }
        }
    }
}

/* Sets computer wizard `player`'s tax rate by its gold income (up when below 75 per 50 turns
   played, down above 200, at most 4), then adds farmers in its cities to make up a food shortage.
   Changed in CP 1.60 (W532AI): for the first 50 turns the tax rate is held at 1.5 gold (setting 3);
   later it goes up a step when under 10% of its cities' people rebel and down a step at 30% or
   more, between 0.5 and 3 gold; then, recounting the income, it adds a farmer for each food short
   (up to a city's people less its rebels) and takes one away for each 3 food spare, and recounts
   again. */
void far AI_Set_Tax_Rate_And_Farmers(int player_arg)
{
    register int player = player_arg;
    int city;
    int unused1, unused2, unused3;
    int tries, gold, mana, food;

    unused1 = 0;
    unused3 = 0;
    unused2 = 0;
    Wizard_Net_Income(player, &gold, &food, &mana);
    if (game_turn / 50 * 75 > gold && wizard_records[player].tax_rate < 6)
        wizard_records[player].tax_rate++;
    Wizard_Net_Income(player, &gold, &food, &mana);
    if (gold > 200 && wizard_records[player].tax_rate > 1)
        wizard_records[player].tax_rate--;
    if (wizard_records[player].tax_rate > 4)
        wizard_records[player].tax_rate = 4;
    tries = 0;
    if (food < 0) {
        /* up to 50 tries at random cities, reckoning 2 food per farmer added */
        food = -food;
        while (food > 0 && tries < 50) {
            city = Roll_Die(city_count) - 1;
            if (city_list[city].owner == player && city_list[city].farmers < city_list[city].population) {
                city_list[city].farmers += 1;
                food -= 2;
            }
            tries++;
        }
    }
}

/* Sets each neutral city's farmers to feed its people and garrison: City_Minimum_Farmers plus the
   units there, over the 3 or 2 food a farmer grows, rounded up and at most its population. */
void far AI_Set_Neutral_City_Farmers(void)
{
    int min_farmers;
    register int city;
    register int num_units;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == PLAYER_NEUTRAL) {
            min_farmers = City_Minimum_Farmers(city);
            num_units = Count_Units_At(city_list[city].x, city_list[city].y, city_list[city].plane);
            /* BUG: a neutral city with few or no units in it is given too few farmers and shrinks
               for lack of food: it gets half the farmers its people need plus half a farmer for
               each unit there, rounded up (a third of each if Halfling or with an Animists Guild),
               so a city of 3 with no units has 1 of the 2 it needs. City_Minimum_Farmers already
               counts farmers, not food, yet it is added to the units there and divided by the 3 or
               2 food a farmer grows. */
            if (city_list[city].race == RACE_HALFLING || city_list[city].buildings[BUILDING_ANIMISTS_GUILD] == BUILT) {
                city_list[city].farmers = (min_farmers + num_units) / 3;
                if ((min_farmers + num_units) % 3)
                    city_list[city].farmers = city_list[city].farmers + 1;
            } else {
                city_list[city].farmers = (min_farmers + num_units) / 2;
                if ((min_farmers + num_units) % 2)
                    city_list[city].farmers = city_list[city].farmers + 1;
            }
            if (city_list[city].farmers > city_list[city].population)
                city_list[city].farmers = city_list[city].population;
        }
    }
}

/* Disbands computer wizard `player`'s settlers (Create Outpost) beyond the first on each landmass,
   and after turn 200 its engineers (Construction) beyond the first on each landmass. */
void far AI_Trim_Settlers_And_Engineers(int player)
{
    int landmass;
    int settlers[NUM_LANDMASSES];
    int engineers[NUM_LANDMASSES];
    int unit;

    /* BUG: a computer wizard's settler or engineer is disbanded when another of its own stands on
       the same-numbered landmass of the other plane. settlers and engineers count by landmass
       number alone, though each plane numbers its landmasses from 1. Fixed in CP 1.60 (W334AI). */
    for (unit = 0; unit < NUM_LANDMASSES; unit++) {
        settlers[unit] = 0;
        engineers[unit] = 0;
    }
    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].owner == player) {
            if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST) {
                landmass = square_landmass[unit_list[unit].plane][unit_list[unit].y][unit_list[unit].x];
                if (landmass != 0 && landmass < NUM_LANDMASSES) {
                    settlers[landmass]++;
                    if (settlers[landmass] > 1) Remove_Unit(unit, REMOVE_KILLED);
                }
            }
            if (unit_types[unit_list[unit].unit_type].construction > 0 && game_turn > 200) {
                landmass = square_landmass[unit_list[unit].plane][unit_list[unit].y][unit_list[unit].x];
                if (landmass != 0 && landmass < NUM_LANDMASSES) {
                    engineers[landmass]++;
                    if (engineers[landmass] > 1) Remove_Unit(unit, REMOVE_KILLED);
                }
            }
        }
    }
}

/* Disbands every unit not the human player's that is held in Stasis and whose unit type's
   resistance is below 7 (each turn's roll to escape Stasis is made at -5).
   Changed in CP 1.60 (W227AI): the computer no longer disbands its units in Stasis. */
void far AI_Disband_Units_In_Stasis(void)
{
    int unit;

    for (unit = 0; unit < unit_count; unit++)
        if (unit_list[unit].owner != PLAYER_HUMAN && (unit_list[unit].mutations & (MUTATION_STASIS_FIRST_TURN |
            MUTATION_STASIS)) &&
            unit_types[unit_list[unit].unit_type].resistance < 7)
            Remove_Unit(unit, REMOVE_KILLED);
}

/* Maps CONTXXX's four EMM pages into the page frame and points the AI's work tables (the landmass
   and coastal square lists, the groups' squares, types, sizes and units, and ai_square_threats)
   at their places there. */
void far Map_AI_Tables(void)
{
    int i;

    EMM_Map_Four_Pages_Multiple(0, contxxx_emm_handle);
    landmass_square_x[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame);
    landmass_square_x[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 100);
    landmass_square_y[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 200);
    landmass_square_y[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 300);
    landmass_square_next[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 400);
    landmass_square_next[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 600);
    landmass_square_heads[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 800);
    landmass_square_heads[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 825);
    ai_group_x = Segment_To_Far_Pointer(emm_page_frame + 850);
    ai_group_y = Segment_To_Far_Pointer(emm_page_frame + 860);
    ai_group_plane = Segment_To_Far_Pointer(emm_page_frame + 870);
    ai_group_types = Segment_To_Far_Pointer(emm_page_frame + 880);
    ai_group_sizes = Segment_To_Far_Pointer(emm_page_frame + 890);
    ai_square_threats[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 900);
    ai_square_threats[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 1500);
    coastal_square_x[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 2100);
    coastal_square_x[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 2200);
    coastal_square_y[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 2300);
    coastal_square_y[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 2400);
    coastal_square_next[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 2500);
    coastal_square_next[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 2700);
    coastal_square_heads[PLANE_ARCANUS] = Segment_To_Far_Pointer(emm_page_frame + 2900);
    coastal_square_heads[PLANE_MYRROR] = Segment_To_Far_Pointer(emm_page_frame + 3000);
    for (i = 0; i < MAX_AI_GROUPS; i++) {
        ai_group_units[i] = Segment_To_Far_Pointer(emm_page_frame + i * 2 + 3200);
    }
}

/* Lists, in the AI's EMM tables, the land squares of each landmass of both planes: a chain per
   landmass from landmass_square_heads through landmass_square_next (-1 ends it), each square's
   x and y in landmass_square_x and landmass_square_y. */
void far Build_Landmass_Square_Lists(void)
{
    int x;
    int y;
    int i;
    int num_squares[2];
    int landmass;
    int last;
    int plane;

    Map_AI_Tables();
    for (i = 0; i < NUM_LANDMASSES; i++) {
        landmass_square_heads[PLANE_ARCANUS][i] = -1;
        landmass_square_heads[PLANE_MYRROR][i] = -1;
    }
    for (i = 0; i < MAX_LANDMASS_SQUARES; i++) {
        landmass_square_next[PLANE_ARCANUS][i] = -1;
        landmass_square_next[PLANE_MYRROR][i] = -1;
    }
    num_squares[PLANE_ARCANUS] = 0;
    num_squares[PLANE_MYRROR] = 0;
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (y = 0; y < MAP_HEIGHT; y++) {
            for (x = 0; x < MAP_WIDTH; x++) {
                landmass = square_landmass[plane][y][x];
                if (landmass == 0) continue;  /* sea */
                if (landmass_square_heads[plane][landmass] == -1) {
                    landmass_square_heads[plane][landmass] = num_squares[plane];
                } else {
                    /* walk to the chain's last square and append this one */
                    i = landmass_square_heads[plane][landmass];
                    last = i;
                    while (i != -1) {
                        last = i;
                        i = landmass_square_next[plane][i];
                    }
                    landmass_square_next[plane][last] = num_squares[plane];
                }
                landmass_square_x[plane][num_squares[plane]] = x;
                landmass_square_y[plane][num_squares[plane]] = y;
                landmass_square_next[plane][num_squares[plane]] = -1;
                num_squares[plane]++;
            }
        }
    }
    Map_EMM_Data();
}

/* Like Build_Landmass_Square_Lists, but lists only each landmass's coastal squares, those with sea
   (Square_Is_Sea) on one of the eight squares around them, in coastal_square_heads,
   coastal_square_next, coastal_square_x and coastal_square_y; done as a game starts or is loaded. */
void far Build_Coastal_Square_Lists(void)
{
    int x;
    int y;
    int i;
    int num_squares[2];
    int landmass;
    int last;
    int dx;
    int dy;
    int coastal;
    int plane;

    Map_AI_Tables();
    /* LATENT BUG: the computer would take another island's coast for a landmass's own: a landmass
       numbered past 59 would have its coastal squares chained on to the list holding coastal
       square 0. Only the heads of landmasses 0-59 are cleared, and the rest hold 0 after a load.
       None is known to arise: world building numbers the landmasses of both planes, and the
       islands of their nodes and towers, from one count, which nothing caps but which in 1,344
       worlds went no higher than 56, and past 52 in fewer than 1 in 100 Small worlds. */
    for (i = 0; i < NUM_LANDMASSES; i++) {
        coastal_square_heads[PLANE_ARCANUS][i] = -1;
        coastal_square_heads[PLANE_MYRROR][i] = -1;
    }
    num_squares[PLANE_ARCANUS] = 0;
    num_squares[PLANE_MYRROR] = 0;
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (y = 0; y < MAP_HEIGHT; y++) {
            for (x = 0; x < MAP_WIDTH; x++) {
                landmass = square_landmass[plane][y][x];
                if (landmass == 0) continue;  /* sea or polar Tundra */
                coastal = 0;
                /* LATENT BUG: the neighbors are neither wrapped east-west nor kept on the map, so a
                   square in column 0 or 59 or row 0 or 39 would be judged by squares of the row
                   above or below, of the other plane or outside the map. No square on an edge has
                   a landmass (the polar Tundra rows have none), so none is judged. */
                for (dx = -1; dx < 2 && coastal == 0; dx++) {
                    for (dy = -1; dy < 2 && coastal == 0; dy++) {
                        if (Square_Is_Sea(x + dx, y + dy, plane) == 1) {
                            coastal = 1;
                        }
                    }
                }
                if (coastal != 1) continue;  /* inland */
                if (coastal_square_heads[plane][landmass] == -1) {
                    coastal_square_heads[plane][landmass] = num_squares[plane];
                } else {
                    /* walk to the chain's last square and append this one */
                    i = coastal_square_heads[plane][landmass];
                    last = i;
                    while (i != -1) {
                        last = i;
                        i = coastal_square_next[plane][i];
                    }
                    coastal_square_next[plane][last] = num_squares[plane];
                }
                coastal_square_x[plane][num_squares[plane]] = x;
                coastal_square_y[plane][num_squares[plane]] = y;
                coastal_square_next[plane][num_squares[plane]] = -1;
                num_squares[plane]++;
            }
        }
    }
    Map_EMM_Data();
}
