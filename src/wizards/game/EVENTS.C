/*
 * Random events: rolling for a new one at the end of a turn, carrying out the new and lasting
 * ones with their messages, and the tests that decide whether an event can strike.
 */
#include "GLOBALS.H"
int event_population_lost; /* in thousands */
int event_units_lost;
int event_buildings_destroyed;
int event_player; /* or EVENT_PLAYER_ALL */
int unused_C2E0;
int event_value; /* a city, an item, gold or a mineral_names mineral, by event */
int event_city;
int event_type; /* an EVENT_ constant */
int event_message_variant; /* an EVENT_MESSAGE_ constant */
int unused_C2EA;
/* by event type: 1 good (goes to weaker wizards, happy music), 0 bad */
int event_is_good[NUM_EVENTS + 1] = {1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0};
int turns_since_last_event = 0; /* counts up to 5; no event until it reaches 5 */

/*
 * Rolls for a new random event at the end of a turn: a chance of the turns since the last one in
 * 512, cut by difficulty, then up to 5 tries for an event that can strike the picked wizard,
 * marked new (1). With random_events_on 0 it turns every event off (3). The return means nothing.
 */
int far Roll_Random_Event(void)
{
    int event, player;
    int chance, tries, i;
    int unused_turn_scale;     /* set by difficulty and never used */
    int x, y;           /* the Depletion or New Mine square, unused here */
    int city;           /* the wizard's city it strikes */
    int neutral_city;   /* Diplomatic Marriage: the neutral city that joins */
    int plane, mineral; /* the Depletion or New Mine square, unused here */
    int garrison_count, fantastic_units, normal_units;
    int amount;         /* the lasting moons and conjunctions, then the gold Pirates steal */
    int garrison[MAX_STACK_UNITS];

    if (random_events_on == 0) {
        random_events->meteor_status = EVENT_STATUS_OFF;
        random_events->gift_status = EVENT_STATUS_OFF;
        random_events->disjunction_status = EVENT_STATUS_OFF;
        random_events->marriage_status = EVENT_STATUS_OFF;
        random_events->earthquake_status = EVENT_STATUS_OFF;
        random_events->pirates_status = EVENT_STATUS_OFF;
        random_events->plague_status = EVENT_STATUS_OFF;
        random_events->plague_duration = 0;
        random_events->rebellion_status = EVENT_STATUS_OFF;
        random_events->donation_status = EVENT_STATUS_OFF;
        random_events->depletion_status = EVENT_STATUS_OFF;
        random_events->new_mine_status = EVENT_STATUS_OFF;
        random_events->population_boom_status = EVENT_STATUS_OFF;
        random_events->population_boom_duration = 0;
        random_events->good_moon_status = EVENT_STATUS_OFF;
        random_events->good_moon_duration = 0;
        random_events->bad_moon_status = EVENT_STATUS_OFF;
        random_events->bad_moon_duration = 0;
        random_events->red_conjunction_status = EVENT_STATUS_OFF;
        random_events->red_conjunction_duration = 0;
        random_events->green_conjunction_status = EVENT_STATUS_OFF;
        random_events->green_conjunction_duration = 0;
        random_events->blue_conjunction_status = EVENT_STATUS_OFF;
        random_events->blue_conjunction_duration = 0;
        random_events->mana_short_status = EVENT_STATUS_OFF;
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
    case DIFFICULTY_INTRO: chance /= 2; break;
    case DIFFICULTY_EASY: chance = chance * 2 / 3; break;
    case DIFFICULTY_NORMAL: chance = chance * 3 / 4; break;
    case DIFFICULTY_HARD: chance = chance * 4 / 5; break;
    }
    if (Roll_Die(512) > chance) return;
    event = EVENT_NONE;
    for (tries = 0; tries < 5 && event == EVENT_NONE; tries++) {
        event = Roll_Die(NUM_EVENTS);
        player = Pick_Event_Wizard(event_is_good[event]);
        if (player == PLAYER_NONE) event = EVENT_NONE;
        /* reads index -1 when no wizard was picked; harmless */
        if (wizard_fortresses[player].active == 0) event = EVENT_NONE;
        /* an event that is off or still lasting cannot strike again */
        if (event == EVENT_METEOR && (random_events->meteor_status == EVENT_STATUS_OFF ||
            random_events->meteor_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_THE_GIFT && (random_events->gift_status == EVENT_STATUS_OFF ||
            random_events->gift_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_DISJUNCTION && (random_events->disjunction_status == EVENT_STATUS_OFF ||
            random_events->disjunction_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_DIPLOMATIC_MARRIAGE && (random_events->marriage_status == EVENT_STATUS_OFF ||
            random_events->marriage_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_EARTHQUAKE && (random_events->earthquake_status == EVENT_STATUS_OFF ||
            random_events->earthquake_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_PIRATES && (random_events->pirates_status == EVENT_STATUS_OFF ||
            random_events->pirates_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_PLAGUE && (random_events->plague_status == EVENT_STATUS_OFF ||
            random_events->plague_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_DONATION && (random_events->donation_status == EVENT_STATUS_OFF ||
            random_events->donation_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_REBELLION && (random_events->rebellion_status == EVENT_STATUS_OFF ||
            random_events->rebellion_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_DEPLETION && (random_events->depletion_status == EVENT_STATUS_OFF ||
            random_events->depletion_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_NEW_MINE && (random_events->new_mine_status == EVENT_STATUS_OFF ||
            random_events->new_mine_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_POPULATION_BOOM && (random_events->population_boom_status == EVENT_STATUS_OFF ||
            random_events->population_boom_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_GOOD_MOON && (random_events->good_moon_status == EVENT_STATUS_OFF ||
            random_events->good_moon_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_BAD_MOON && (random_events->bad_moon_status == EVENT_STATUS_OFF ||
            random_events->bad_moon_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_RED_CONJUNCTION && (random_events->red_conjunction_status == EVENT_STATUS_OFF ||
            random_events->red_conjunction_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_GREEN_CONJUNCTION && (random_events->green_conjunction_status ==
            EVENT_STATUS_OFF || random_events->green_conjunction_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_BLUE_CONJUNCTION && (random_events->blue_conjunction_status ==
            EVENT_STATUS_OFF || random_events->blue_conjunction_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        if (event == EVENT_MANA_SHORT && (random_events->mana_short_status == EVENT_STATUS_OFF ||
            random_events->mana_short_status == EVENT_STATUS_LASTING))
            event = EVENT_NONE;
        /* only one moon, conjunction or Mana Short lasts at a time */
        amount = 0;
        if (random_events->good_moon_status == EVENT_STATUS_LASTING) amount++;
        if (random_events->bad_moon_status == EVENT_STATUS_LASTING) amount++;
        if (random_events->red_conjunction_status == EVENT_STATUS_LASTING) amount++;
        if (random_events->green_conjunction_status == EVENT_STATUS_LASTING) amount++;
        if (random_events->blue_conjunction_status == EVENT_STATUS_LASTING) amount++;
        if (random_events->mana_short_status == EVENT_STATUS_LASTING) amount++;
        if (amount >= 1 && (event == EVENT_GOOD_MOON || event == EVENT_BAD_MOON ||
            event == EVENT_RED_CONJUNCTION || event == EVENT_GREEN_CONJUNCTION ||
            event == EVENT_BLUE_CONJUNCTION || event == EVENT_MANA_SHORT))
            event = EVENT_NONE;
        if (event == EVENT_PIRATES && wizard_records[player].gold < 100) event = EVENT_NONE;
        /* Meteor, Diplomatic Marriage, Earthquake, Plague, Rebellion and Population Boom strike a city */
        if (event == EVENT_METEOR || event == EVENT_DIPLOMATIC_MARRIAGE || event == EVENT_EARTHQUAKE ||
            event == EVENT_PLAGUE || event == EVENT_REBELLION || event == EVENT_POPULATION_BOOM) {
            city = Pick_Event_City(player);
            if (city == -1) event = EVENT_NONE;
            if (event == EVENT_DIPLOMATIC_MARRIAGE) {
                neutral_city = Pick_Event_City(PLAYER_NEUTRAL);
                if (neutral_city == -1) event = EVENT_NONE;
            }
        }
        if (event == EVENT_DIPLOMATIC_MARRIAGE && game_turn < 150) event = EVENT_NONE;
        if (event == EVENT_METEOR && game_turn < 150) event = EVENT_NONE;
        if (event == EVENT_REBELLION) {
            /* no Rebellion in the capital, nor where a hero or more fantastic than normal units stand */
            fantastic_units = 0;
            normal_units = 0;
            if (Find_Fortress_City(player) == city) event = EVENT_NONE;
            else {
                List_City_Garrison(city, &garrison_count, garrison);
                for (i = 0; i < garrison_count && event == EVENT_REBELLION; i++) {
                    if (unit_types[unit_list[garrison[i]].unit_type].race >= RACE_ARCANE) fantastic_units++;
                    else normal_units++;
                    if (unit_list[garrison[i]].hero_idx > -1) event = EVENT_NONE;
                }
                if (fantastic_units > normal_units) event = EVENT_NONE;
            }
        }
        /* both finders always return -1, so Depletion and New Mine never strike (noted there) */
        if (event == EVENT_DEPLETION && Find_Depletion_Square(player, &x, &y, &plane, &mineral) == -1)
            event = EVENT_NONE;
        if (event == EVENT_NEW_MINE && Find_New_Mine_Square(player, &x, &y, &plane, &mineral) == -1) event = EVENT_NONE;
        if (event == EVENT_DISJUNCTION && Any_Enchantment_Active() == 0) event = EVENT_NONE;
        if (event == EVENT_GOOD_MOON && random_events->bad_moon_status == EVENT_STATUS_LASTING) event = EVENT_NONE;
        if (event == EVENT_BAD_MOON && random_events->good_moon_status == EVENT_STATUS_LASTING) event = EVENT_NONE;
        if (event == EVENT_PLAGUE && random_events->population_boom_status == EVENT_STATUS_LASTING &&
            random_events->population_boom_city == city)
            event = EVENT_NONE;
        if (event == EVENT_POPULATION_BOOM && random_events->plague_status == EVENT_STATUS_LASTING &&
            random_events->plague_city == city)
            event = EVENT_NONE;
    }
    if (event == EVENT_NONE) return;
    random_events->last_event_turn = game_turn;
    turns_since_last_event = 0;
    switch (game_difficulty) {
    case DIFFICULTY_INTRO: unused_turn_scale = game_turn / 20; break;
    case DIFFICULTY_EASY: unused_turn_scale = game_turn / 18; break;
    case DIFFICULTY_NORMAL: unused_turn_scale = game_turn / 15; break;
    case DIFFICULTY_HARD: unused_turn_scale = game_turn / 13; break;
    case DIFFICULTY_IMPOSSIBLE: unused_turn_scale = game_turn / 10; break;
    }
    switch (event) {
    case EVENT_METEOR:
        random_events->meteor_status = EVENT_STATUS_NEW;
        random_events->meteor_city = city;
        random_events->meteor_player = player;
        break;
    case EVENT_THE_GIFT:
        random_events->gift_status = EVENT_STATUS_NEW;
        random_events->gift_player = player;
        random_events->gift_item = Create_Random_Item(ONLY_ARTIFACT, wizard_records[player].spell_books, 0);
        break;
    case EVENT_DISJUNCTION:
        random_events->disjunction_status = EVENT_STATUS_NEW;
        break;
    case EVENT_DIPLOMATIC_MARRIAGE:
        random_events->marriage_status = EVENT_STATUS_NEW;
        random_events->marriage_city = neutral_city;
        random_events->marriage_player_city = city;
        random_events->marriage_player = player;
        break;
    case EVENT_EARTHQUAKE:
        random_events->earthquake_status = EVENT_STATUS_NEW;
        random_events->earthquake_player = player;
        random_events->earthquake_city = city;
        break;
    case EVENT_PIRATES:
        random_events->pirates_status = EVENT_STATUS_NEW;
        random_events->pirates_player = player;
        /* 30-50% of the wizard's gold, rounded down to tens */
        amount = wizard_records[player].gold * (Roll_Die(21) + 29L) / 100;
        amount -= amount % 10;
        random_events->pirates_gold = amount;
        break;
    case EVENT_PLAGUE:
        random_events->plague_status = EVENT_STATUS_NEW;
        random_events->plague_city = city;
        random_events->plague_player = player;
        break;
    case EVENT_REBELLION:
        random_events->rebellion_status = EVENT_STATUS_NEW;
        random_events->rebellion_city = city;
        random_events->rebellion_player = player;
        break;
    case EVENT_DONATION:
        random_events->donation_status = EVENT_STATUS_NEW;
        random_events->donation_player = player;
        random_events->donation_gold = Roll_Die(100) * 5 + 100;
        break;
    case EVENT_DEPLETION:
        random_events->depletion_status = EVENT_STATUS_NEW;
        random_events->depletion_player = player;
        break;
    case EVENT_NEW_MINE:
        random_events->new_mine_status = EVENT_STATUS_NEW;
        random_events->new_mine_player = player;
        break;
    case EVENT_POPULATION_BOOM:
        random_events->population_boom_status = EVENT_STATUS_NEW;
        random_events->population_boom_city = city;
        random_events->population_boom_player = player;
        break;
    case EVENT_GOOD_MOON: random_events->good_moon_status = EVENT_STATUS_NEW; break;
    case EVENT_BAD_MOON: random_events->bad_moon_status = EVENT_STATUS_NEW; break;
    case EVENT_RED_CONJUNCTION: random_events->red_conjunction_status = EVENT_STATUS_NEW; break;
    case EVENT_GREEN_CONJUNCTION: random_events->green_conjunction_status = EVENT_STATUS_NEW; break;
    case EVENT_BLUE_CONJUNCTION: random_events->blue_conjunction_status = EVENT_STATUS_NEW; break;
    case EVENT_MANA_SHORT: random_events->mana_short_status = EVENT_STATUS_NEW; break;
    }
}

/*
 * Carries out the random events at the end of a turn and shows them: a new one
 * strikes; Plague, Population Boom, the moons, conjunctions and Mana Short last, ending by chance.
 */
void far Apply_Random_Events(void)
{
    int city, i;  /* city: the Diplomatic Marriage's; i also the Depletion or New Mine city */
    int enchantment, player;
    unsigned char *enchantments; /* read unsigned: any nonzero entry counts */
    int unit_count, x, y, plane, mineral, old_population, units_before, item_count;
    int units[MAX_STACK_UNITS];   /* a city's units; for The Gift, the item */
    int items[MAX_HIRED_HEROES * NUM_HERO_ITEMS];  /* the items of heroes an Earthquake slays */

    unused_C2EA = 0;
    if (random_events->meteor_status == EVENT_STATUS_NEW || random_events->meteor_status == EVENT_STATUS_LASTING) {
        if (city_list[random_events->meteor_city].owner == random_events->meteor_player) {
            player = random_events->meteor_player;
            event_value = 0;
            unused_C2E0 = 0;
            event_type = EVENT_METEOR;
            event_city = random_events->meteor_city;
            event_player = player;
            if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
            else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
            random_events->meteor_status = EVENT_STATUS_NONE;
            List_City_Garrison(event_city, &units_before, units);
            old_population = city_list[event_city].population;
            event_buildings_destroyed = Apply_Call_The_Void(event_city);
            event_population_lost = old_population - city_list[event_city].population;
            List_City_Garrison(event_city, &unit_count, units);
            event_units_lost = units_before - unit_count;
            Show_Random_Event();
        } else random_events->meteor_status = EVENT_STATUS_NONE;   /* the city has changed hands: no Meteor */
    }
    if (random_events->gift_status == EVENT_STATUS_NEW || random_events->gift_status == EVENT_STATUS_LASTING) {
        event_value = random_events->gift_item;
        unused_C2E0 = 0;
        event_type = EVENT_THE_GIFT;
        event_city = 0;
        event_player = random_events->gift_player;
        random_events->gift_status = EVENT_STATUS_NONE;
        if (random_events->gift_player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        Show_Random_Event();
        /* BUG: a computer wizard gets nothing from The Gift: the item goes to none of its heroes
           and stays in the item table, held by nobody. Only the human player's item is placed
           (Hero_Items_Place_New_Items, for event_message_variant 0); a computer wizard's is not
           handed to AI_Distribute_Hero_Items. Fixed in CP 1.60 (W516FIX). */
        if (event_message_variant == EVENT_MESSAGE_HUMAN_PLAYER) {
            Reset_Screen_Space();
            Unflag_Palette_Range(0, 0xFF);
            Flag_Palette_Range(0, 0xDF);
            Build_Shade_Remap_Table();
            Set_Draw_To_Back_Page();
            Redraw_Main_Screen();
            Draw_Rectangle_Effect(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, RECTANGLE_DARKEN);
            Show_Back_Page();
            Copy_Shown_Page_To_Back_Page();
            units[0] = random_events->gift_item;
            Hero_Items_Place_New_Items(1, units);
        }
    }
    if (random_events->disjunction_status == EVENT_STATUS_NEW ||
        random_events->disjunction_status == EVENT_STATUS_LASTING) {
        event_value = 0;
        unused_C2E0 = 0;
        event_type = EVENT_DISJUNCTION;
        event_city = 0;
        event_player = EVENT_PLAYER_ALL;
        event_message_variant = EVENT_MESSAGE_EVERY_WIZARD;
        random_events->disjunction_status = EVENT_STATUS_NONE;
        for (i = 0; i < NUM_PLAYERS; i++) {
            enchantments = (unsigned char *)wizard_records[i].enchantments;
            for (enchantment = 0; enchantment < NUM_GLOBAL_ENCHANTMENTS; enchantment++)
                if ((int)enchantments[enchantment] > 0) enchantments[enchantment] = 0;
        }
        Show_Random_Event();
    }
    if (random_events->marriage_status == EVENT_STATUS_NEW || random_events->marriage_status == EVENT_STATUS_LASTING) {
        player = random_events->marriage_player;
        event_city = random_events->marriage_city;
        event_value = random_events->marriage_city;
        event_type = EVENT_DIPLOMATIC_MARRIAGE;
        event_player = random_events->marriage_player;
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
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
        random_events->marriage_status = EVENT_STATUS_NONE;
    }
    if (random_events->earthquake_status == EVENT_STATUS_NEW ||
        random_events->earthquake_status == EVENT_STATUS_LASTING) {
        player = random_events->earthquake_player;
        event_type = EVENT_EARTHQUAKE;
        event_player = random_events->earthquake_player;
        event_value = 0;
        event_city = random_events->earthquake_city;
        random_events->earthquake_status = EVENT_STATUS_NONE;
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        List_City_Garrison(event_city, &units_before, units);
        old_population = city_list[event_city].population;
        event_buildings_destroyed = Apply_Earthquake(event_city, &item_count, items);
        event_population_lost = old_population - city_list[event_city].population;
        List_City_Garrison(event_city, &unit_count, units);
        event_units_lost = units_before - unit_count;
        if (event_units_lost == 0 && event_population_lost == 0 && event_buildings_destroyed == 0) {
        } else {   /* shown only if the Earthquake did harm */
            Show_Random_Event();
            Give_Items_To_Player(city_list[event_city].owner, item_count, items);
        }
    }
    if (random_events->pirates_status == EVENT_STATUS_NEW || random_events->pirates_status == EVENT_STATUS_LASTING) {
        player = random_events->pirates_player;
        event_type = EVENT_PIRATES;
        event_player = random_events->pirates_player;
        event_value = random_events->pirates_gold;
        random_events->pirates_status = EVENT_STATUS_NONE;
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        Show_Random_Event();
        wizard_records[player].gold = wizard_records[player].gold - random_events->pirates_gold;
        if (wizard_records[player].gold < 0) wizard_records[player].gold = 0;
    }
    if (random_events->plague_status == EVENT_STATUS_NEW || random_events->plague_status == EVENT_STATUS_LASTING) {
        player = random_events->plague_player;
        event_type = EVENT_PLAGUE;
        event_city = random_events->plague_city;
        event_player = random_events->plague_player;
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        /* BUG: a city that Plague shrinks below its size (a village of 5 to 4) keeps the larger size
           and name until it next grows or starves, or is damaged, as by an Earthquake. The size is
           not set anew. */
        if (Roll_Die(10) < city_list[random_events->plague_city].population &&
            city_list[random_events->plague_city].population > 2)
            city_list[random_events->plague_city].population -= 1;
        if (random_events->plague_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->plague_status = EVENT_STATUS_LASTING;
            random_events->plague_duration = 0;
        } else {
            if (Roll_Die(20) == 1 && random_events->plague_duration > 3)
                random_events->plague_status = EVENT_STATUS_NONE;
            random_events->plague_duration++;
            /* BUG: Plague on a hamlet of 1,000 leaves it the next turn a hamlet of 2,000, and on an
               outpost makes it, still named an outpost, 2,000 people that the same turn's end
               starves to a hamlet of 1,900 or more; an outpost whose maximum population is 2,000 (as
               under Famine) stays an outpost of 2,000. Pick_Event_City does not pass over them, and
               this, there to keep a city from dying out, raises any smaller population to 2; an
               outpost's food, reckoned while it had no people, is 0, and City_Population_Growth
               leaves a city at its maximum population as it is. */
            if (city_list[random_events->plague_city].population < 2) {
                random_events->plague_status = EVENT_STATUS_NONE;
                city_list[random_events->plague_city].population = 2;
            }
            if (player == human_player && random_events->plague_status == EVENT_STATUS_NONE) {
                event_message_variant = EVENT_MESSAGE_ENDED;
                Show_Random_Event();
            }
        }
    }
    if (random_events->rebellion_status == EVENT_STATUS_NEW ||
        random_events->rebellion_status == EVENT_STATUS_LASTING) {
        player = random_events->rebellion_player;
        event_city = random_events->rebellion_city;
        event_player = random_events->rebellion_player;
        event_type = EVENT_REBELLION;
        random_events->rebellion_status = EVENT_STATUS_NONE;
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        List_City_Garrison(event_city, &unit_count, units);
        for (i = 0; i < unit_count; i++) {   /* fantastic units leave; the rest go over to the rebels */
            if (unit_types[unit_list[units[i]].unit_type].race >= RACE_ARCANE)
                Disband_Unit(units[i]);
            else unit_list[units[i]].owner = PLAYER_NEUTRAL;
        }
        Change_City_Owner(event_city, PLAYER_NEUTRAL);
        Show_Random_Event();
    }
    if (random_events->donation_status == EVENT_STATUS_NEW || random_events->donation_status == EVENT_STATUS_LASTING) {
        player = random_events->donation_player;
        event_type = EVENT_DONATION;
        event_player = random_events->donation_player;
        event_value = random_events->donation_gold;
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        random_events->donation_status = EVENT_STATUS_NONE;
        wizard_records[player].gold += event_value;
        Show_Random_Event();
    }
    if (random_events->depletion_status == EVENT_STATUS_NEW ||
        random_events->depletion_status == EVENT_STATUS_LASTING) {
        player = random_events->depletion_player;
        event_type = EVENT_DEPLETION;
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
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        random_events->depletion_status = EVENT_STATUS_NONE;
        Show_Random_Event();
    }
    if (random_events->new_mine_status == EVENT_STATUS_NEW || random_events->new_mine_status == EVENT_STATUS_LASTING) {
        player = random_events->new_mine_player;
        event_type = EVENT_NEW_MINE;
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
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        random_events->new_mine_status = EVENT_STATUS_NONE;
        Show_Random_Event();
    }
    /* Population Boom ends with a chance of 1 in 20 a turn once it has lasted 4 turns */
    if (random_events->population_boom_status == EVENT_STATUS_NEW ||
        random_events->population_boom_status == EVENT_STATUS_LASTING) {
        player = random_events->population_boom_player;
        event_type = EVENT_POPULATION_BOOM;
        event_player = random_events->population_boom_player;
        event_city = random_events->population_boom_city;
        if (player == human_player) event_message_variant = EVENT_MESSAGE_HUMAN_PLAYER;
        else event_message_variant = EVENT_MESSAGE_OTHER_WIZARD;
        if (random_events->population_boom_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->population_boom_status = EVENT_STATUS_LASTING;
            random_events->population_boom_duration = 0;
        } else {
            if (Roll_Die(20) == 1 && random_events->population_boom_duration > 3) {
                random_events->population_boom_status = EVENT_STATUS_NONE;
                if (player == human_player) {
                    event_message_variant = EVENT_MESSAGE_ENDED;
                    Show_Random_Event();
                }
            }
            random_events->population_boom_duration++;
        }
    }
    /* the moons, the conjunctions and Mana Short last at least 4 turns; from then on their chance to end grows by 1
       in 20 each turn */
    if (random_events->good_moon_status == EVENT_STATUS_NEW ||
        random_events->good_moon_status == EVENT_STATUS_LASTING) {
        event_type = EVENT_GOOD_MOON;
        event_player = EVENT_PLAYER_ALL; event_message_variant = EVENT_MESSAGE_EVERY_WIZARD;
        if (random_events->good_moon_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->good_moon_status = EVENT_STATUS_LASTING; random_events->good_moon_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->good_moon_duration - 2 && random_events->good_moon_duration > 3) {
                random_events->good_moon_status = EVENT_STATUS_NONE;
                event_message_variant = EVENT_MESSAGE_ENDED; Show_Random_Event();
            }
            random_events->good_moon_duration++;
        }
    }
    if (random_events->bad_moon_status == EVENT_STATUS_NEW || random_events->bad_moon_status == EVENT_STATUS_LASTING) {
        event_type = EVENT_BAD_MOON;
        event_player = EVENT_PLAYER_ALL; event_message_variant = EVENT_MESSAGE_EVERY_WIZARD;
        if (random_events->bad_moon_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->bad_moon_status = EVENT_STATUS_LASTING; random_events->bad_moon_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->bad_moon_duration - 2 && random_events->bad_moon_duration > 3) {
                random_events->bad_moon_status = EVENT_STATUS_NONE;
                event_message_variant = EVENT_MESSAGE_ENDED; Show_Random_Event();
            }
            random_events->bad_moon_duration++;
        }
    }
    if (random_events->red_conjunction_status == EVENT_STATUS_NEW ||
        random_events->red_conjunction_status == EVENT_STATUS_LASTING) {
        event_type = EVENT_RED_CONJUNCTION;
        event_player = EVENT_PLAYER_ALL; event_message_variant = EVENT_MESSAGE_EVERY_WIZARD;
        if (random_events->red_conjunction_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->red_conjunction_status = EVENT_STATUS_LASTING;
            random_events->red_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->red_conjunction_duration - 2 &&
                random_events->red_conjunction_duration > 3) {
                random_events->red_conjunction_status = EVENT_STATUS_NONE;
                event_message_variant = EVENT_MESSAGE_ENDED; Show_Random_Event();
            }
            random_events->red_conjunction_duration++;
        }
    }
    if (random_events->green_conjunction_status == EVENT_STATUS_NEW ||
        random_events->green_conjunction_status == EVENT_STATUS_LASTING) {
        event_type = EVENT_GREEN_CONJUNCTION;
        event_player = EVENT_PLAYER_ALL; event_message_variant = EVENT_MESSAGE_EVERY_WIZARD;
        if (random_events->green_conjunction_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->green_conjunction_status = EVENT_STATUS_LASTING;
            random_events->green_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->green_conjunction_duration - 2 &&
                random_events->green_conjunction_duration > 3) {
                random_events->green_conjunction_status = EVENT_STATUS_NONE;
                event_message_variant = EVENT_MESSAGE_ENDED; Show_Random_Event();
            }
            random_events->green_conjunction_duration++;
        }
    }
    if (random_events->blue_conjunction_status == EVENT_STATUS_NEW ||
        random_events->blue_conjunction_status == EVENT_STATUS_LASTING) {
        event_type = EVENT_BLUE_CONJUNCTION;
        event_player = EVENT_PLAYER_ALL; event_message_variant = EVENT_MESSAGE_EVERY_WIZARD;
        if (random_events->blue_conjunction_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->blue_conjunction_status = EVENT_STATUS_LASTING;
            random_events->blue_conjunction_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->blue_conjunction_duration - 2 &&
                random_events->blue_conjunction_duration > 3) {
                random_events->blue_conjunction_status = EVENT_STATUS_NONE;
                event_message_variant = EVENT_MESSAGE_ENDED; Show_Random_Event();
            }
            random_events->blue_conjunction_duration++;
        }
    }
    if (random_events->mana_short_status == EVENT_STATUS_NEW ||
        random_events->mana_short_status == EVENT_STATUS_LASTING) {
        event_type = EVENT_MANA_SHORT;
        event_player = EVENT_PLAYER_ALL; event_message_variant = EVENT_MESSAGE_EVERY_WIZARD;
        if (random_events->mana_short_status == EVENT_STATUS_NEW) {
            Show_Random_Event();
            random_events->mana_short_status = EVENT_STATUS_LASTING; random_events->mana_short_duration = 0;
        } else {
            if (Roll_Die(20) <= random_events->mana_short_duration - 2 && random_events->mana_short_duration > 3) {
                random_events->mana_short_status = EVENT_STATUS_NONE;
                event_message_variant = EVENT_MESSAGE_ENDED; Show_Random_Event();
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
    for (player = 0; player < NUM_PLAYERS && found == 0; player++) {
        enchantments = (unsigned char *)wizard_records[player].enchantments;
        for (enchantment = 0; enchantment < NUM_GLOBAL_ENCHANTMENTS && found == 0; enchantment++)
            if ((int)enchantments[enchantment] > 0) found = 1;
    }
    return found;
}
