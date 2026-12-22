/*
 * FUN_5F7A0 resets the random_events random-event states when random_events_on is 0; otherwise, with a turn- and difficulty-scaled chance, picks a random event (types 1-18) for a valid player and target and marks it pending in random_events.
 * FUN_600E7 processes pending game events and updates their effects and notifications.
 * Any_Enchantment_Active returns 1 if any wizard has an Enchantment in play, else 0.
 */
#include "MOM.H"
int event_population_lost; /* in thousands */
int event_units_lost;
int event_buildings_destroyed;
int event_player; /* 99: every wizard */
int g_C2E0;
int event_value; /* a city, an item, gold or a mineral_names mineral, by event */
int event_city;
int event_type; /* 1 Meteor .. 18 Mana Short */
int event_message_variant; /* EVENTMSG record within the event's 7: 0 own wizard, 4 another, 3 every wizard, 1 ended */
int g_C2EA;
int event_is_good[19] = {1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0}; /* by event type: 1 good (goes to weaker wizards, happy music), 0 bad */
int turns_since_last_event = 0; /* counts up to 5; no event until it reaches 5 */
int far FUN_5F7A0(void)
{
    register int event, player;
    int chance, tries, i, scale, a, b, target, target2, c, d, count, strong, weak, n;
    int units[9];

    if (random_events_on == 0) {
        random_events->meteor_status = 3;
        random_events->gift_status = 3;
        random_events->disjunction_status = 3;
        random_events->marriage_status = 3;
        random_events->earthquake_status = 3;
        random_events->pirates_status = 3;
        random_events->plague_status = 3;
        random_events->plague_duration = 0;
        random_events->rebellion_status = 3;
        random_events->donation_status = 3;
        random_events->depletion_status = 3;
        random_events->new_mine_status = 3;
        random_events->population_boom_status = 3;
        random_events->population_boom_duration = 0;
        random_events->good_moon_status = 3;
        random_events->good_moon_duration = 0;
        random_events->bad_moon_status = 3;
        random_events->bad_moon_duration = 0;
        random_events->red_conjunction_status = 3;
        random_events->red_conjunction_duration = 0;
        random_events->green_conjunction_status = 3;
        random_events->green_conjunction_duration = 0;
        random_events->blue_conjunction_status = 3;
        random_events->blue_conjunction_duration = 0;
        random_events->mana_short_status = 3;
        random_events[1].last_event_turn = 0;
        return 0;
    }
    if (random_events->last_event_turn > game_turn) chance = 0;
    else {
        chance = game_turn - random_events->last_event_turn;
        if (chance < 0) chance = 0;
    }
    if (turns_since_last_event < 5) {
        turns_since_last_event++;
        chance = 0;
    }
    switch (game_difficulty) {
    case 0: chance = chance / 2; break;
    case 1: chance = chance * 2 / 3; break;
    case 2: chance = chance * 3 / 4; break;
    case 3: chance = chance * 4 / 5; break;
    }
    if (Roll_Die(512) > chance) return;
    event = -1;
    for (tries = 0; tries < 5 && event == -1; tries++) {
        event = Roll_Die(18);
        player = Pick_Event_Wizard(event_is_good[event]);
        if (player == -1) event = -1;
        if (wizard_fortresses[player].active == 0) event = -1;
        if (event == 1 && (random_events->meteor_status == 3 || random_events->meteor_status == 2)) event = -1;
        if (event == 2 && (random_events->gift_status == 3 || random_events->gift_status == 2)) event = -1;
        if (event == 3 && (random_events->disjunction_status == 3 || random_events->disjunction_status == 2)) event = -1;
        if (event == 4 && (random_events->marriage_status == 3 || random_events->marriage_status == 2)) event = -1;
        if (event == 5 && (random_events->earthquake_status == 3 || random_events->earthquake_status == 2)) event = -1;
        if (event == 6 && (random_events->pirates_status == 3 || random_events->pirates_status == 2)) event = -1;
        if (event == 7 && (random_events->plague_status == 3 || random_events->plague_status == 2)) event = -1;
        if (event == 9 && (random_events->donation_status == 3 || random_events->donation_status == 2)) event = -1;
        if (event == 8 && (random_events->rebellion_status == 3 || random_events->rebellion_status == 2)) event = -1;
        if (event == 10 && (random_events->depletion_status == 3 || random_events->depletion_status == 2)) event = -1;
        if (event == 11 && (random_events->new_mine_status == 3 || random_events->new_mine_status == 2)) event = -1;
        if (event == 12 && (random_events->population_boom_status == 3 || random_events->population_boom_status == 2)) event = -1;
        if (event == 13 && (random_events->good_moon_status == 3 || random_events->good_moon_status == 2)) event = -1;
        if (event == 14 && (random_events->bad_moon_status == 3 || random_events->bad_moon_status == 2)) event = -1;
        if (event == 15 && (random_events->red_conjunction_status == 3 || random_events->red_conjunction_status == 2)) event = -1;
        if (event == 16 && (random_events->green_conjunction_status == 3 || random_events->green_conjunction_status == 2)) event = -1;
        if (event == 17 && (random_events->blue_conjunction_status == 3 || random_events->blue_conjunction_status == 2)) event = -1;
        if (event == 18 && (random_events->mana_short_status == 3 || random_events->mana_short_status == 2)) event = -1;
        n = 0;
        if (random_events->good_moon_status == 2) n++;
        if (random_events->bad_moon_status == 2) n++;
        if (random_events->red_conjunction_status == 2) n++;
        if (random_events->green_conjunction_status == 2) n++;
        if (random_events->blue_conjunction_status == 2) n++;
        if (random_events->mana_short_status == 2) n++;
        if (n >= 1 && (event == 13 || event == 14 || event == 15 || event == 16 || event == 17 || event == 18))
            event = -1;
        if (event == 6 && wizard_records[player].gold < 100) event = -1;
        if (event == 1 || event == 4 || event == 5 || event == 7 || event == 8 || event == 12) {
            target = Pick_Event_City(player);
            if (target == -1) event = -1;
            if (event == 4) {
                target2 = Pick_Event_City(5);
                if (target2 == -1) event = -1;
            }
        }
        if (event == 4 && game_turn < 150) event = -1;
        if (event == 1 && game_turn < 150) event = -1;
        if (event == 8) {
            strong = 0;
            weak = 0;
            if (Find_Fortress_City(player) == target) event = -1;
            else {
                List_City_Garrison(target, &count, units);
                for (i = 0; i < count && event == 8; i++) {
                    if (unit_types[unit_list[units[i]].unit_type].race >= 15) strong++;
                    else weak++;
                    if (unit_list[units[i]].hero_idx > -1) event = -1;
                }
                if (strong > weak) event = -1;
            }
        }
        if (event == 10 && Find_Depletion_Square(player, &a, &b, &c, &d) == -1) event = -1;
        if (event == 11 && Find_New_Mine_Square(player, &a, &b, &c, &d) == -1) event = -1;
        if (event == 3 && Any_Enchantment_Active() == 0) event = -1;
        if (event == 13 && random_events->bad_moon_status == 2) event = -1;
        if (event == 14 && random_events->good_moon_status == 2) event = -1;
        if (event == 7 && random_events->population_boom_status == 2 && random_events->population_boom_city == target) event = -1;
        if (event == 12 && random_events->plague_status == 2 && random_events->plague_city == target) event = -1;
    }
    if (event == -1) return;
    random_events->last_event_turn = game_turn;
    turns_since_last_event = 0;
    switch (game_difficulty) {
    case 0: scale = game_turn / 20; break;
    case 1: scale = game_turn / 18; break;
    case 2: scale = game_turn / 15; break;
    case 3: scale = game_turn / 13; break;
    case 4: scale = game_turn / 10; break;
    }
    switch (event) {
    case 1:
        random_events->meteor_status = 1;
        random_events->meteor_city = target;
        random_events->meteor_player = player;
        break;
    case 2:
        random_events->gift_status = 1;
        random_events->gift_player = player;
        random_events->gift_item = Create_Random_Item(2, wizard_records[player].spell_books, 0);
        break;
    case 3:
        random_events->disjunction_status = 1;
        break;
    case 4:
        random_events->marriage_status = 1;
        random_events->marriage_city = target2;
        random_events->marriage_player_city = target;
        random_events->marriage_player = player;
        break;
    case 5:
        random_events->earthquake_status = 1;
        random_events->earthquake_player = player;
        random_events->earthquake_city = target;
        break;
    case 6:
        random_events->pirates_status = 1;
        random_events->pirates_player = player;
        n = (long)wizard_records[player].gold * (Roll_Die(21) + 29L) / 100;
        n -= n % 10;
        random_events->pirates_gold = n;
        break;
    case 7:
        random_events->plague_status = 1;
        random_events->plague_city = target;
        random_events->plague_player = player;
        break;
    case 8:
        random_events->rebellion_status = 1;
        random_events->rebellion_city = target;
        random_events->rebellion_player = player;
        break;
    case 9:
        random_events->donation_status = 1;
        random_events->donation_player = player;
        random_events->donation_gold = Roll_Die(100) * 5 + 100;
        break;
    case 10:
        random_events->depletion_status = 1;
        random_events->depletion_player = player;
        break;
    case 11:
        random_events->new_mine_status = 1;
        random_events->new_mine_player = player;
        break;
    case 12:
        random_events->population_boom_status = 1;
        random_events->population_boom_city = target;
        random_events->population_boom_player = player;
        break;
    case 13: random_events->good_moon_status = 1; break;
    case 14: random_events->bad_moon_status = 1; break;
    case 15: random_events->red_conjunction_status = 1; break;
    case 16: random_events->green_conjunction_status = 1; break;
    case 17: random_events->blue_conjunction_status = 1; break;
    case 18: random_events->mana_short_status = 1; break;
    }
}

void far FUN_600E7(void)
{
    register int p, i;
    int n, player;
    unsigned char *entries;
    int count, q1, q2, q3, q4, old_size, before, amount;
    int units[9];
    int other[18];
    g_C2EA = 0;
    if (random_events->meteor_status == 1 || random_events->meteor_status == 2) {
        if (city_list[random_events->meteor_city].owner == random_events->meteor_player) {
            player = random_events->meteor_player;
            event_value = 0;
            g_C2E0 = 0;
            event_type = 1;
            event_city = random_events->meteor_city;
            event_player = player;
            if (player == human_player) event_message_variant = 0;
            else event_message_variant = 4;
            random_events->meteor_status = 0;
            List_City_Garrison(event_city, &before, units);
            old_size = city_list[event_city].population;
            event_buildings_destroyed = FUN_A48A2(event_city);
            event_population_lost = old_size - city_list[event_city].population;
            List_City_Garrison(event_city, &count, units);
            event_units_lost = before - count;
            FUN_61010();
        } else random_events->meteor_status = 0;
    }
    if (random_events->gift_status == 1 || random_events->gift_status == 2) {
        event_value = random_events->gift_item;
        g_C2E0 = 0;
        event_type = 2;
        event_city = 0;
        event_player = random_events->gift_player;
        random_events->gift_status = 0;
        if (random_events->gift_player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        FUN_61010();
        if (event_message_variant == 0) {
            Reset_Screen_Space();
            Unflag_Palette_Range(0, 255);
            Flag_Palette_Range(0, 223);
            Build_Shade_Remap_Table();
            Set_Draw_To_Back_Page();
            FUN_44927();
            Draw_Rectangle_Effect(0, 0, 319, 199, 3);
            Show_Back_Page();
            Copy_Shown_Page_To_Back_Page();
            units[0] = random_events->gift_item;
            Hero_Items_Place_New_Items(1, units);
        }
    }
    if (random_events->disjunction_status == 1 || random_events->disjunction_status == 2) {
        event_value = 0;
        g_C2E0 = 0;
        event_type = 3;
        event_city = 0;
        event_player = 99;
        event_message_variant = 3;
        random_events->disjunction_status = 0;
        for (i = 0; i < 6; i++) {
            entries = (unsigned char *)wizard_records[i].enchantments;
            for (n = 0; n < 24; n++)
                if ((int)entries[n] > 0) entries[n] = 0;
        }
        FUN_61010();
    }
    if (random_events->marriage_status == 1 || random_events->marriage_status == 2) {
        player = random_events->marriage_player;
        event_city = random_events->marriage_city;
        event_value = random_events->marriage_city;
        event_type = 4;
        event_player = random_events->marriage_player;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        p = random_events->marriage_city;
        List_First_9_Units_At(city_list[p].x, city_list[p].y, city_list[p].plane, &count, units);
        for (i = 0; i < count; i++) {
            if (unit_list[units[i]].owner != -1)
                unit_list[units[i]].owner = player;
        }
        city_list[p].owner = player;
        city_list[p].producing = 1;
        city_list[p].production_accumulated = 0;
        city_list[p].sold_building = 0;
        if (player == human_player)
            Explore_Scouting_Range(city_list[p].x, city_list[p].y, city_list[p].plane, 3);
        FUN_BFDD7();
        Update_City_Economy(p);
        Update_City_Areas();
        Update_Road_Connections();
        FUN_61010();
        random_events->marriage_status = 0;
    }
    if (random_events->earthquake_status == 1 || random_events->earthquake_status == 2) {
        player = random_events->earthquake_player;
        event_type = 5;
        event_player = random_events->earthquake_player;
        event_value = 0;
        event_city = random_events->earthquake_city;
        random_events->earthquake_status = 0;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        List_City_Garrison(event_city, &before, units);
        old_size = city_list[event_city].population;
        event_buildings_destroyed = FUN_A5DDF(event_city, &amount, other);
        event_population_lost = old_size - city_list[event_city].population;
        List_City_Garrison(event_city, &count, units);
        event_units_lost = before - count;
        if (event_units_lost == 0 && event_population_lost == 0 && event_buildings_destroyed == 0) {
        } else {
            FUN_61010();
            FUN_7DAF0(city_list[event_city].owner, amount, other);
        }
    }
    if (random_events->pirates_status == 1 || random_events->pirates_status == 2) {
        player = random_events->pirates_player;
        event_type = 6;
        event_player = random_events->pirates_player;
        event_value = random_events->pirates_gold;
        random_events->pirates_status = 0;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        FUN_61010();
        wizard_records[player].gold = wizard_records[player].gold - random_events->pirates_gold;
        if (wizard_records[player].gold < 0) wizard_records[player].gold = 0;
    }
    if (random_events->plague_status == 1 || random_events->plague_status == 2) {
        player = random_events->plague_player;
        event_type = 7;
        event_city = random_events->plague_city;
        event_player = random_events->plague_player;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        if (Roll_Die(10) < city_list[random_events->plague_city].population &&
            city_list[random_events->plague_city].population > 2)
            city_list[random_events->plague_city].population = city_list[random_events->plague_city].population - 1;
        if (random_events->plague_status == 1) {
            FUN_61010();
            random_events->plague_status = 2;
            random_events->plague_duration = 0;
        } else {
            if (Roll_Die(20) == 1 && random_events->plague_duration > 3)
                random_events->plague_status = 0;
            random_events->plague_duration++;
            if (city_list[random_events->plague_city].population < 2) {
                random_events->plague_status = 0;
                city_list[random_events->plague_city].population = 2;
            }
            if (player == human_player && random_events->plague_status == 0) {
                event_message_variant = 1;
                FUN_61010();
            }
        }
    }
    if (random_events->rebellion_status == 1 || random_events->rebellion_status == 2) {
        player = random_events->rebellion_player;
        event_city = random_events->rebellion_city;
        event_player = random_events->rebellion_player;
        event_type = 8;
        random_events->rebellion_status = 0;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        List_City_Garrison(event_city, &count, units);
        for (i = 0; i < count; i++) {
            if (unit_types[unit_list[units[i]].unit_type].race >= 15)
                Disband_Unit(units[i]);
            else unit_list[units[i]].owner = 5;
        }
        FUN_3E4F9(event_city, 5);
        FUN_61010();
    }
    if (random_events->donation_status == 1 || random_events->donation_status == 2) {
        player = random_events->donation_player;
        event_type = 9;
        event_player = random_events->donation_player;
        event_value = random_events->donation_gold;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        random_events->donation_status = 0;
        wizard_records[player].gold += event_value;
        FUN_61010();
    }
    if (random_events->depletion_status == 1 || random_events->depletion_status == 2) {
        player = random_events->depletion_player;
        event_type = 10;
        event_player = random_events->depletion_player;
        i = Find_Depletion_Square(player, &q1, &q2, &q3, &q4);
        random_events->depletion_city = i;
        event_city = random_events->depletion_city;
        Remove_Terrain_Special(q1, q2, q3);
        event_value = q4;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        random_events->depletion_status = 0;
        FUN_61010();
    }
    if (random_events->new_mine_status == 1 || random_events->new_mine_status == 2) {
        player = random_events->new_mine_player;
        event_type = 11;
        event_player = random_events->new_mine_player;
        i = Find_New_Mine_Square(player, &q1, &q2, &q3, &q4);
        random_events->new_mine_city = i;
        event_city = i;
        Set_Terrain_Special(q1, q2, q3, q4);
        event_value = q4;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        random_events->new_mine_status = 0;
        FUN_61010();
    }
    if (random_events->population_boom_status == 1 || random_events->population_boom_status == 2) {
        player = random_events->population_boom_player;
        event_type = 12;
        event_player = random_events->population_boom_player;
        event_city = random_events->population_boom_city;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        if (random_events->population_boom_status == 1) {
            FUN_61010();
            random_events->population_boom_status = 2;
            random_events->population_boom_duration = 0;
        } else {
            if (Roll_Die(20) == 1 && random_events->population_boom_duration > 3) {
                random_events->population_boom_status = 0;
                if (player == human_player) {
                    event_message_variant = 1;
                    FUN_61010();
                }
            }
            random_events->population_boom_duration++;
        }
    }
    if (random_events->good_moon_status == 1 || random_events->good_moon_status == 2) {
        event_type = 13; event_player = 99; event_message_variant = 3;
        if (random_events->good_moon_status == 1) {
            FUN_61010(); random_events->good_moon_status = 2; random_events->good_moon_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->good_moon_duration - 2 && random_events->good_moon_duration > 3) {
                random_events->good_moon_status = 0; event_message_variant = 1; FUN_61010();
            }
            random_events->good_moon_duration++;
        }
    }
    if (random_events->bad_moon_status == 1 || random_events->bad_moon_status == 2) {
        event_type = 14; event_player = 99; event_message_variant = 3;
        if (random_events->bad_moon_status == 1) {
            FUN_61010(); random_events->bad_moon_status = 2; random_events->bad_moon_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->bad_moon_duration - 2 && random_events->bad_moon_duration > 3) {
                random_events->bad_moon_status = 0; event_message_variant = 1; FUN_61010();
            }
            random_events->bad_moon_duration++;
        }
    }
    if (random_events->red_conjunction_status == 1 || random_events->red_conjunction_status == 2) {
        event_type = 15; event_player = 99; event_message_variant = 3;
        if (random_events->red_conjunction_status == 1) {
            FUN_61010(); random_events->red_conjunction_status = 2; random_events->red_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->red_conjunction_duration - 2 && random_events->red_conjunction_duration > 3) {
                random_events->red_conjunction_status = 0; event_message_variant = 1; FUN_61010();
            }
            random_events->red_conjunction_duration++;
        }
    }
    if (random_events->green_conjunction_status == 1 || random_events->green_conjunction_status == 2) {
        event_type = 16; event_player = 99; event_message_variant = 3;
        if (random_events->green_conjunction_status == 1) {
            FUN_61010(); random_events->green_conjunction_status = 2; random_events->green_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->green_conjunction_duration - 2 && random_events->green_conjunction_duration > 3) {
                random_events->green_conjunction_status = 0; event_message_variant = 1; FUN_61010();
            }
            random_events->green_conjunction_duration++;
        }
    }
    if (random_events->blue_conjunction_status == 1 || random_events->blue_conjunction_status == 2) {
        event_type = 17; event_player = 99; event_message_variant = 3;
        if (random_events->blue_conjunction_status == 1) {
            FUN_61010(); random_events->blue_conjunction_status = 2; random_events->blue_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->blue_conjunction_duration - 2 && random_events->blue_conjunction_duration > 3) {
                random_events->blue_conjunction_status = 0; event_message_variant = 1; FUN_61010();
            }
            random_events->blue_conjunction_duration++;
        }
    }
    if (random_events->mana_short_status == 1 || random_events->mana_short_status == 2) {
        event_type = 18; event_player = 99; event_message_variant = 3;
        if (random_events->mana_short_status == 1) {
            FUN_61010(); random_events->mana_short_status = 2; random_events[1].last_event_turn = 0;
        } else {
            if (Roll_Die(20) <= random_events[1].last_event_turn - 2 && random_events[1].last_event_turn > 3) {
                random_events->mana_short_status = 0; event_message_variant = 1; FUN_61010();
            }
            random_events[1].last_event_turn++;
        }
    }
}

/* Returns 1 if any wizard has an Enchantment in play, else 0: a Disjunction event needs one. */
int far Any_Enchantment_Active(void)
{
    int enchantment;
    int player;
    unsigned char *enchantments; /* read unsigned: any nonzero entry counts */
    int found;
    found = 0;
    for (player = 0; player < 6 && found == 0; player++) {
        enchantments = (unsigned char *)wizard_records[player].enchantments;
        for (enchantment = 0; enchantment < 24 && found == 0; enchantment++)
            if ((int)enchantments[enchantment] > 0) found = 1; /* the original's bytes need the (int) */
    }
    return found;
}

