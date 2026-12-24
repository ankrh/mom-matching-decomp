/*
 * Random events: rolling for a new one at the end of a turn, carrying out the new and lasting
 * ones with their messages, and the tests that decide whether an event can strike.
 */
#include "GLOBALS.H"
int event_population_lost; /* in thousands */
int event_units_lost;
int event_buildings_destroyed;
int event_player; /* 99: every wizard */
int unused_C2E0;
int event_value; /* a city, an item, gold or a mineral_names mineral, by event */
int event_city;
int event_type; /* 1 Meteor .. 18 Mana Short */
int event_message_variant; /* EVENTMSG record within the event's 7: 0 own wizard, 4 another, 3 every wizard, 1 ended */
int unused_C2EA;
int event_is_good[19] = {1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0}; /* by event type: 1 good (goes to weaker wizards, happy music), 0 bad */
int turns_since_last_event = 0; /* counts up to 5; no event until it reaches 5 */
/*
 * Rolls for a new random event at the end of a turn: a chance of the turns since the last one in
 * 512, cut by difficulty, then up to 5 tries for an event that can strike the picked wizard,
 * marked new (1). With random_events_on 0 it turns every event off (3). The return means nothing.
 */
int far Roll_Random_Event(void)
{
    register int event, player;
    int chance, tries, i;
    int unused_turn_scale;     /* set by difficulty and never used */
    int x, y;           /* the Depletion or New Mine square, unused here */
    int city;           /* the wizard's city it strikes */
    int neutral_city;   /* Diplomatic Marriage: the neutral city that joins */
    int plane, mineral; /* the Depletion or New Mine square, unused here */
    int garrison_count, fantastic_units, normal_units;
    int amount;         /* the lasting moons and conjunctions, then the gold Pirates steal */
    int garrison[9];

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
        random_events->mana_short_duration = 0;
        return 0;
    }
    if (random_events->last_event_turn > game_turn) chance = 0;
    else {
        chance = game_turn - random_events->last_event_turn;
        if (chance < 0) chance = 0;
    }
    /* BUG: after a game is resumed from the main menu (Load or Continue), no random event can
       strike for five turns, while a game loaded from the in-game Load screen keeps the count of
       the game played before it. turns_since_last_event is not saved with the game: it is 0 each
       time WIZARDS.EXE starts and Load_Game leaves it as it is. Fixed in CP 1.60 (W810FIX). */
    if (turns_since_last_event < 5) {
        turns_since_last_event++;
        chance = 0;
    }
    switch (game_difficulty) {     /* Impossible keeps the full chance */
    case 0: chance = chance / 2; break;         /* Intro */
    case 1: chance = chance * 2 / 3; break;     /* Easy */
    case 2: chance = chance * 3 / 4; break;     /* Normal */
    case 3: chance = chance * 4 / 5; break;     /* Hard */
    }
    if (Roll_Die(512) > chance) return;
    event = -1;
    for (tries = 0; tries < 5 && event == -1; tries++) {
        event = Roll_Die(18);
        player = Pick_Event_Wizard(event_is_good[event]);
        if (player == -1) event = -1;
        if (wizard_fortresses[player].active == 0) event = -1;  /* reads index -1 when no wizard was picked; harmless */
        /* an event that is off (3) or still lasting (2) cannot strike again */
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
        /* only one moon, conjunction or Mana Short lasts at a time */
        amount = 0;
        if (random_events->good_moon_status == 2) amount++;
        if (random_events->bad_moon_status == 2) amount++;
        if (random_events->red_conjunction_status == 2) amount++;
        if (random_events->green_conjunction_status == 2) amount++;
        if (random_events->blue_conjunction_status == 2) amount++;
        if (random_events->mana_short_status == 2) amount++;
        if (amount >= 1 && (event == 13 || event == 14 || event == 15 || event == 16 || event == 17 || event == 18))
            event = -1;
        if (event == 6 && wizard_records[player].gold < 100) event = -1;
        /* Meteor, Diplomatic Marriage, Earthquake, Plague, Rebellion and Population Boom strike a city */
        if (event == 1 || event == 4 || event == 5 || event == 7 || event == 8 || event == 12) {
            city = Pick_Event_City(player);
            if (city == -1) event = -1;
            if (event == 4) {
                neutral_city = Pick_Event_City(5);  /* 5: the neutral player */
                if (neutral_city == -1) event = -1;
            }
        }
        if (event == 4 && game_turn < 150) event = -1;
        if (event == 1 && game_turn < 150) event = -1;
        if (event == 8) {
            /* no Rebellion in the capital, nor where a hero or more fantastic than normal units stand */
            fantastic_units = 0;
            normal_units = 0;
            if (Find_Fortress_City(player) == city) event = -1;
            else {
                List_City_Garrison(city, &garrison_count, garrison);
                for (i = 0; i < garrison_count && event == 8; i++) {
                    if (unit_types[unit_list[garrison[i]].unit_type].race >= RACE_ARCANE) fantastic_units++;
                    else normal_units++;
                    if (unit_list[garrison[i]].hero_idx > -1) event = -1;
                }
                if (fantastic_units > normal_units) event = -1;
            }
        }
        /* both finders always return -1, so Depletion and New Mine never strike (noted there) */
        if (event == 10 && Find_Depletion_Square(player, &x, &y, &plane, &mineral) == -1) event = -1;
        if (event == 11 && Find_New_Mine_Square(player, &x, &y, &plane, &mineral) == -1) event = -1;
        if (event == 3 && Any_Enchantment_Active() == 0) event = -1;
        if (event == 13 && random_events->bad_moon_status == 2) event = -1;
        if (event == 14 && random_events->good_moon_status == 2) event = -1;
        if (event == 7 && random_events->population_boom_status == 2 && random_events->population_boom_city == city) event = -1;
        if (event == 12 && random_events->plague_status == 2 && random_events->plague_city == city) event = -1;
    }
    if (event == -1) return;
    random_events->last_event_turn = game_turn;
    turns_since_last_event = 0;
    switch (game_difficulty) {     /* turn_scale is never used; kept for the original's bytes */
    case 0: unused_turn_scale = game_turn / 20; break;
    case 1: unused_turn_scale = game_turn / 18; break;
    case 2: unused_turn_scale = game_turn / 15; break;
    case 3: unused_turn_scale = game_turn / 13; break;
    case 4: unused_turn_scale = game_turn / 10; break;
    }
    switch (event) {
    case 1:
        random_events->meteor_status = 1;
        random_events->meteor_city = city;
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
        random_events->marriage_city = neutral_city;
        random_events->marriage_player_city = city;
        random_events->marriage_player = player;
        break;
    case 5:
        random_events->earthquake_status = 1;
        random_events->earthquake_player = player;
        random_events->earthquake_city = city;
        break;
    case 6:
        random_events->pirates_status = 1;
        random_events->pirates_player = player;
        /* 30-50% of the wizard's gold, rounded down to tens */
        amount = (long)wizard_records[player].gold * (Roll_Die(21) + 29L) / 100;
        amount -= amount % 10;
        random_events->pirates_gold = amount;
        break;
    case 7:
        random_events->plague_status = 1;
        random_events->plague_city = city;
        random_events->plague_player = player;
        break;
    case 8:
        random_events->rebellion_status = 1;
        random_events->rebellion_city = city;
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
        random_events->population_boom_city = city;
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

/*
 * Carries out the random events at the end of a turn and shows them: a new one (status 1)
 * strikes; Plague, Population Boom, the moons, conjunctions and Mana Short last, ending by chance.
 */
void far Apply_Random_Events(void)
{
    register int city, i;  /* city: the Diplomatic Marriage's; i also the Depletion or New Mine city */
    int enchantment, player;
    unsigned char *enchantments; /* read unsigned: any nonzero entry counts */
    int unit_count, x, y, plane, mineral, old_population, units_before, item_count;
    int units[9];   /* a city's units; for The Gift, the item */
    int items[18];  /* the items of heroes an Earthquake slays */
    unused_C2EA = 0;
    if (random_events->meteor_status == 1 || random_events->meteor_status == 2) {
        if (city_list[random_events->meteor_city].owner == random_events->meteor_player) {
            player = random_events->meteor_player;
            event_value = 0;
            unused_C2E0 = 0;
            event_type = 1;
            event_city = random_events->meteor_city;
            event_player = player;
            if (player == human_player) event_message_variant = 0;
            else event_message_variant = 4;
            random_events->meteor_status = 0;
            List_City_Garrison(event_city, &units_before, units);
            old_population = city_list[event_city].population;
            event_buildings_destroyed = Apply_Call_The_Void(event_city);
            event_population_lost = old_population - city_list[event_city].population;
            List_City_Garrison(event_city, &unit_count, units);
            event_units_lost = units_before - unit_count;
            Show_Random_Event();
        } else random_events->meteor_status = 0;   /* the city has changed hands: no Meteor */
    }
    if (random_events->gift_status == 1 || random_events->gift_status == 2) {
        event_value = random_events->gift_item;
        unused_C2E0 = 0;
        event_type = 2;
        event_city = 0;
        event_player = random_events->gift_player;
        random_events->gift_status = 0;
        if (random_events->gift_player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        Show_Random_Event();
        /* BUG: a computer wizard gets nothing from The Gift: the item goes to none of its heroes
           and stays in the item table, held by nobody. Only the human player's item is placed
           (Hero_Items_Place_New_Items, for event_message_variant 0); a computer wizard's is not
           handed to AI_Distribute_Hero_Items. Fixed in CP 1.60 (W516FIX). */
        if (event_message_variant == 0) {
            Reset_Screen_Space();
            Unflag_Palette_Range(0, 255);
            Flag_Palette_Range(0, 223);
            Build_Shade_Remap_Table();
            Set_Draw_To_Back_Page();
            Redraw_Main_Screen();
            Draw_Rectangle_Effect(0, 0, 319, 199, 3);
            Show_Back_Page();
            Copy_Shown_Page_To_Back_Page();
            units[0] = random_events->gift_item;
            Hero_Items_Place_New_Items(1, units);
        }
    }
    if (random_events->disjunction_status == 1 || random_events->disjunction_status == 2) {
        event_value = 0;
        unused_C2E0 = 0;
        event_type = 3;
        event_city = 0;
        event_player = 99;
        event_message_variant = 3;
        random_events->disjunction_status = 0;
        for (i = 0; i < 6; i++) {
            enchantments = (unsigned char *)wizard_records[i].enchantments;
            for (enchantment = 0; enchantment < 24; enchantment++)
                if ((int)enchantments[enchantment] > 0) enchantments[enchantment] = 0; /* the bytes need the (int) */
        }
        Show_Random_Event();
    }
    if (random_events->marriage_status == 1 || random_events->marriage_status == 2) {
        player = random_events->marriage_player;
        event_city = random_events->marriage_city;
        event_value = random_events->marriage_city;
        event_type = 4;
        event_player = random_events->marriage_player;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        city = random_events->marriage_city;
        List_First_9_Units_At(city_list[city].x, city_list[city].y, city_list[city].plane, &unit_count, units);
        for (i = 0; i < unit_count; i++) {
            if (unit_list[units[i]].owner != PLAYER_NONE)
                unit_list[units[i]].owner = player;
        }
        city_list[city].owner = player;
        city_list[city].producing = BUILDING_TRADE_GOODS;
        city_list[city].production_accumulated = 0;
        city_list[city].sold_building = 0;
        if (player == human_player)
            Explore_Scouting_Range(city_list[city].x, city_list[city].y, city_list[city].plane, 3);
        Explore_Hook_Near_Human_Cities();
        Update_City_Economy(city);
        Update_City_Areas();
        Update_Road_Connections();
        Show_Random_Event();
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
        List_City_Garrison(event_city, &units_before, units);
        old_population = city_list[event_city].population;
        event_buildings_destroyed = Apply_Earthquake(event_city, &item_count, items);
        event_population_lost = old_population - city_list[event_city].population;
        List_City_Garrison(event_city, &unit_count, units);
        event_units_lost = units_before - unit_count;
        /* an empty then-branch: the inverted test compiles otherwise */
        if (event_units_lost == 0 && event_population_lost == 0 && event_buildings_destroyed == 0) {
        } else {   /* shown only if the Earthquake did harm */
            Show_Random_Event();
            Give_Items_To_Player(city_list[event_city].owner, item_count, items);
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
        Show_Random_Event();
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
            Show_Random_Event();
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
                Show_Random_Event();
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
        List_City_Garrison(event_city, &unit_count, units);
        for (i = 0; i < unit_count; i++) {   /* fantastic units leave; the rest go over to the rebels */
            if (unit_types[unit_list[units[i]].unit_type].race >= RACE_ARCANE)
                Disband_Unit(units[i]);
            else unit_list[units[i]].owner = PLAYER_NEUTRAL;
        }
        Change_City_Owner(event_city, 5);
        Show_Random_Event();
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
        Show_Random_Event();
    }
    if (random_events->depletion_status == 1 || random_events->depletion_status == 2) {
        player = random_events->depletion_player;
        event_type = 10;
        event_player = random_events->depletion_player;
        /* LATENT BUG: Depletion would remove the terrain special of a stray square, the one the
           unset x, y and plane point at. Find_Depletion_Square is called again here and its -1
           (no square found) goes unchecked. Nothing sets it off: Roll_Random_Event marks
           Depletion new only when Find_Depletion_Square finds a square, and it always returns -1.
           Fixed in CP 1.60 (W273FIX). */
        i = Find_Depletion_Square(player, &x, &y, &plane, &mineral);
        random_events->depletion_city = i;
        event_city = random_events->depletion_city;
        Remove_Terrain_Special(x, y, plane);
        event_value = mineral;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        random_events->depletion_status = 0;
        Show_Random_Event();
    }
    if (random_events->new_mine_status == 1 || random_events->new_mine_status == 2) {
        player = random_events->new_mine_player;
        event_type = 11;
        event_player = random_events->new_mine_player;
        /* LATENT BUG: New Mine would put a stray mineral on a stray square: mineral, x, y and
           plane are all unset. As for Depletion, Find_New_Mine_Square's -1 goes
           unchecked; Roll_Random_Event marks New Mine new only when it finds a square, and it
           always returns -1. Fixed in CP 1.60 (W273FIX). */
        i = Find_New_Mine_Square(player, &x, &y, &plane, &mineral);
        random_events->new_mine_city = i;
        event_city = i;
        Set_Terrain_Special(x, y, plane, mineral);
        event_value = mineral;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        random_events->new_mine_status = 0;
        Show_Random_Event();
    }
    if (random_events->population_boom_status == 1 || random_events->population_boom_status == 2) {
        player = random_events->population_boom_player;
        event_type = 12;
        event_player = random_events->population_boom_player;
        event_city = random_events->population_boom_city;
        if (player == human_player) event_message_variant = 0;
        else event_message_variant = 4;
        if (random_events->population_boom_status == 1) {
            Show_Random_Event();
            random_events->population_boom_status = 2;
            random_events->population_boom_duration = 0;
        } else {
            if (Roll_Die(20) == 1 && random_events->population_boom_duration > 3) {
                random_events->population_boom_status = 0;
                if (player == human_player) {
                    event_message_variant = 1;
                    Show_Random_Event();
                }
            }
            random_events->population_boom_duration++;
        }
    }
    if (random_events->good_moon_status == 1 || random_events->good_moon_status == 2) {
        event_type = 13; event_player = 99; event_message_variant = 3;
        if (random_events->good_moon_status == 1) {
            Show_Random_Event(); random_events->good_moon_status = 2; random_events->good_moon_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->good_moon_duration - 2 && random_events->good_moon_duration > 3) {
                random_events->good_moon_status = 0; event_message_variant = 1; Show_Random_Event();
            }
            random_events->good_moon_duration++;
        }
    }
    if (random_events->bad_moon_status == 1 || random_events->bad_moon_status == 2) {
        event_type = 14; event_player = 99; event_message_variant = 3;
        if (random_events->bad_moon_status == 1) {
            Show_Random_Event(); random_events->bad_moon_status = 2; random_events->bad_moon_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->bad_moon_duration - 2 && random_events->bad_moon_duration > 3) {
                random_events->bad_moon_status = 0; event_message_variant = 1; Show_Random_Event();
            }
            random_events->bad_moon_duration++;
        }
    }
    if (random_events->red_conjunction_status == 1 || random_events->red_conjunction_status == 2) {
        event_type = 15; event_player = 99; event_message_variant = 3;
        if (random_events->red_conjunction_status == 1) {
            Show_Random_Event(); random_events->red_conjunction_status = 2; random_events->red_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->red_conjunction_duration - 2 && random_events->red_conjunction_duration > 3) {
                random_events->red_conjunction_status = 0; event_message_variant = 1; Show_Random_Event();
            }
            random_events->red_conjunction_duration++;
        }
    }
    if (random_events->green_conjunction_status == 1 || random_events->green_conjunction_status == 2) {
        event_type = 16; event_player = 99; event_message_variant = 3;
        if (random_events->green_conjunction_status == 1) {
            Show_Random_Event(); random_events->green_conjunction_status = 2; random_events->green_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->green_conjunction_duration - 2 && random_events->green_conjunction_duration > 3) {
                random_events->green_conjunction_status = 0; event_message_variant = 1; Show_Random_Event();
            }
            random_events->green_conjunction_duration++;
        }
    }
    if (random_events->blue_conjunction_status == 1 || random_events->blue_conjunction_status == 2) {
        event_type = 17; event_player = 99; event_message_variant = 3;
        if (random_events->blue_conjunction_status == 1) {
            Show_Random_Event(); random_events->blue_conjunction_status = 2; random_events->blue_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->blue_conjunction_duration - 2 && random_events->blue_conjunction_duration > 3) {
                random_events->blue_conjunction_status = 0; event_message_variant = 1; Show_Random_Event();
            }
            random_events->blue_conjunction_duration++;
        }
    }
    if (random_events->mana_short_status == 1 || random_events->mana_short_status == 2) {
        event_type = 18; event_player = 99; event_message_variant = 3;
        if (random_events->mana_short_status == 1) {
            Show_Random_Event(); random_events->mana_short_status = 2; random_events->mana_short_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->mana_short_duration - 2 && random_events->mana_short_duration > 3) {
                random_events->mana_short_status = 0; event_message_variant = 1; Show_Random_Event();
            }
            random_events->mana_short_duration++;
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

