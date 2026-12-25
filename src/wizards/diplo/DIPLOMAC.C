/*
 * Diplomacy's rules: the computer wizards' opening message and their answers to proposals, changes of
 * relations, treaties made and broken, wars declared, and the trade of spells and tribute.
 */
#include "GLOBALS.H"
unsigned char exchange_offers[10][10]; /* per choice, the player's spells that pay for it */
unsigned char exchange_num_offers[10];
unsigned char exchange_choice_spells[10]; /* spells the player can get in an exchange */
unsigned char num_exchange_choices;
unsigned char exchange_wanted_costs[10]; /* research cost of each wanted spell to the wizard wanting it */
unsigned char exchange_wanted_spells[10]; /* spells the other wizard knows that the wizard wanting them lacks */
unsigned char num_exchange_wanted;
unsigned char tradable_spell_costs[10]; /* research cost of each to the receiving wizard */
unsigned char tradable_spells[10]; /* spells one wizard knows that another lacks */
unsigned char num_tradable_spells;
char *tribute_prompt = "What do you offer as tribute?";
char *exchange_spell_prompt = "What type of spell interests you?";
char *exchange_offer_prompt = "What will you trade for it?";

/* With no message pending, picks what diplomacy_wizard opens a talk with: by its mood with
   the player, a warm or cool welcome, or, when its hidden relations, interest and
   personality alone come to -100 or less, a refusal to talk (DIPLOMACY_REFUSED).
   Changed in CP 1.60 (W385DIPL): the wizard welcomes warmly when its lowest interest is above
   -50, its moods and personality no longer counted. */
void far Choose_Diplomacy_Opening(void)
{
    int lowest_interest;
    int mood;

    lowest_interest = Lowest_Diplomacy_Interest();
    mood = wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard]
        + wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] + lowest_interest
        + personality_relation_bonus[wizard_records[diplomacy_wizard].personality];
    /* BUG: a wizard may welcome the player and then end the talk at once, tired of it. Its hidden
       relations and personality count here, but Run_Diplomacy_Menu ends the talk on the lowest
       interest alone. Fixed in CP 1.60 (W385DIPL). */
    if (mood - wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] <= -MAX_RELATIONS) {
        /* an empty test of the treaty, kept: the game's code has its compare */
        if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] >= TREATY_WAR) {
        } else {
        }
        cur_message = MESSAGE_REFUSES_AUDIENCE;
        diplomacy_mode = DIPLOMACY_REFUSED;
    } else {
        if (mood > -50) {
            cur_message = MESSAGE_GREETS_WARMLY;
        } else {
            cur_message = MESSAGE_GREETS_GRUDGINGLY;
        }
        diplomacy_mode = DIPLOMACY_MENU;
    }
}

/*
 * Each turn's change of relations: wizard pacts and alliances warm them, the human player's army
 * outstripping a wizard's and (every other turn) too many cities for the land size sour them, and
 * each computer wizard's mood with no message pending rises toward its base relations, falling
 * toward them only every tenth turn; then both sides of each pair are made equal.
 * Changed in CP 1.60 (W061DIPL): the cities a wizard may have before others sour are 4 per land
 * size step instead of 3.
 * Changed in CP 1.60 (W573DIPL): pacts and alliances warm by 1-3 and 1-5 instead of 1-6, a larger
 * human army no longer sours anyone, and every sixth turn each mood moves a ninth of the way to its
 * base relations, either way, pending messages or not.
 */
void far Update_Relations(void)
{
    int change;
    int base;
    int num_cities;
    int drift;
    int player_army;
    int chance;
    int i;
    int j;

    for (i = 0; i < num_players; i++) {
        for (j = i + 1; j < num_players; j++) {
            if (Roll_Die(2) == 1) {
                if (wizard_records[i].treaty[j] == TREATY_WIZARD_PACT)
                    Change_Relations(Roll_Die(3), i, j, MESSAGE_NONE, 0, 0);
                if (wizard_records[i].treaty[j] == TREATY_ALLIANCE)
                    Change_Relations(Roll_Die(6), i, j, MESSAGE_NONE, 0, 0);
            }
        }
    }
    player_army = wizard_records[PLAYER_HUMAN].astrologer_army_strength;
    if (player_army > 0) {
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].astrologer_army_strength < player_army
                && wizard_records[i].astrologer_army_strength > 0) {
                chance = (long)player_army * 50 / wizard_records[i].astrologer_army_strength;
                if (Roll_Die(100) >= chance && Roll_Die(20) == 1)
                    Change_Relations(-10, PLAYER_HUMAN, i, MESSAGE_WARNS_OF_TROOPS, 0, 0);
            }
        }
    }
    if (game_turn % 2 == 0) {
        for (i = 0; i < num_players; i++) {
            /* BUG: when the human player has too many cities for the land size, the wizards each
               computer wizard has met sour on that computer wizard too, and a computer wizard's own
               spread of cities never counts against it. The count tests city_list[j].owner == PLAYER_HUMAN,
               the human player, whichever wizard i is. Fixed in CP 1.60 (W391DIPL). */
            num_cities = 0;
            for (j = 0; j < city_count; j++) {
                if (city_list[j].owner == PLAYER_HUMAN) num_cities++;
            }
            if ((land_size + 1) * 3 < num_cities && Roll_Die(4) == 1) {
                change = Roll_Die(4) * (-(num_cities - (land_size + 1) * 3) / (land_size + 6 - game_difficulty)) / 3;
                change = change * 4;
                if (i != PLAYER_HUMAN) change /= 2;
                if (change < -15) change = -15;
                for (j = 1; j < num_players; j++) {
                    if (wizard_records[i].contacted[j] == 1 && wizard_records[i].treaty[j] != TREATY_ALLIANCE)
                        Change_Relations(change, i, j, MESSAGE_WARNS_OF_EXPANSION, 0, 0);
                }
            }
        }
    }
    for (i = 1; i < num_players; i++) {
        for (j = 0; j < num_players; j++) {
            if (Roll_Die(105) > abs(wizard_records[i].relations[j])) {
                drift = Roll_Die(2);
            } else {
                drift = 0;
            }
            if (j != i && wizard_records[i].diplomacy_reaction[j] == 0) {
                base = wizard_records[i].base_relations[j];
                if (wizard_records[i].relations[j] < base) {
                    wizard_records[i].relations[j] += drift;
                    if (wizard_records[i].relations[j] > base) wizard_records[i].relations[j] = base;
                } else if (game_turn % 10 == 0) {
                    wizard_records[i].relations[j] -= drift;
                    if (wizard_records[i].relations[j] < base) wizard_records[i].relations[j] = base;
                }
                if (wizard_records[i].relations[j] < -MAX_RELATIONS) wizard_records[i].relations[j] = -MAX_RELATIONS;
                if (wizard_records[i].relations[j] > MAX_RELATIONS) wizard_records[i].relations[j] = MAX_RELATIONS;
            }
        }
    }
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < num_players; j++) {
            if (i == j) {
                wizard_records[i].relations[j] = 0;
            } else {
                wizard_records[i].relations[j] = wizard_records[j].relations[i];
            }
        }
    }
}

/*
 * Before diplomacy_wizard's proposal: if the player has an Alliance with a wizard it is at war with
 * (the last such, if several), it asks (Agree or Forget It) that the player break it.
 * A refusal turns the two to Hate and returns 0, which drops the proposal; else returns 1.
 * Changed in CP 1.60 (W063DIPL): a refusal costs 51-70 of the mood, down to -100, instead of Hate
 * both ways.
 */
int far Ask_Break_Alliance_With_Enemy(void)
{
    int wizard;
    int enemy;
    int reply;
    int last_enemy;

    last_enemy = 0;
    for (wizard = 1; wizard < num_players; wizard++) {
        if (wizard != diplomacy_wizard && wizard_records[diplomacy_wizard].treaty[wizard] >= TREATY_WAR
            && wizard_records[PLAYER_HUMAN].treaty[wizard] == TREATY_ALLIANCE)
            last_enemy = wizard;
    }
    enemy = last_enemy;
    if (enemy == PLAYER_HUMAN) return 1;
    cur_message = MESSAGE_ASKS_TO_TURN_ON_WIZARD;
    /* BUG: the request to break the Alliance does not name the player's ally it is
       at war with, but whichever wizard an earlier request to go to war named, or the player. The
       enemy is stored in break_alliance_target, which nothing reads, while the message's wizard
       name (DIPLOMSG_WAR_TARGET) comes from war_request_target. Fixed in CP 1.60 (W062DIPL). */
    wizard_records[PLAYER_HUMAN].break_alliance_target[diplomacy_wizard] = enemy;
    message_variant = -1;
    reply = Get_Proposal_Reply();
    if (reply != 0) {
        /* wizard, reused, holds a loss of 7..12, which is moot: the mood then goes to -100 (Hate) both ways */
        wizard = Roll_Die(6) + 6;
        wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] -= wizard;
        if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] < -MAX_RELATIONS)
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] = -MAX_RELATIONS;
        wizard_records[diplomacy_wizard].relations[PLAYER_HUMAN] =
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] = -MAX_RELATIONS;
        return 0;
    } else {
        Break_Treaty(PLAYER_HUMAN, enemy);
    }
    return 1;
}

/*
 * Rolls diplomacy_wizard's answer to the player's proposal, by its mood, the two armies on its
 * fortress's landmass and an Alliance: difficulty is how much the proposal asks, interest_kind the
 * interest it weighs and uses up (Propose_Treaty passes only INTEREST_TREATY).
 * Keeps the score in unused_last_acceptance_score; returns an ANSWER_ constant.
 * Changed in CP 1.60 (W064DIPL, W514DIPL): a proposal weighs half the treaty interest, the player's
 * whole army against the wizard's, a roll of 1-31, 40 more for an alliance and the difficulty
 * level, instead of the whole interest, the armies on the fortress's landmass and a roll of 1-100.
 * Changed in CP 1.60 (W378DIPL): a peace proposal uses up 40 of the peace interest instead of
 * 51-100.
 * Changed in CP 1.60 (W404DIPL): a peace proposal weighs half the wizard's own peace interest in
 * the player, not the player's in it, and uses up the wizard's.
 */
int far Roll_Proposal_Acceptance(int difficulty, int interest_kind)
{
    int unused;
    int mood;
    int interest;
    long player_cost;
    long wizard_cost;
    int strength_modifier;
    int score;

    unused = 0;
    switch (interest_kind) {
    case INTEREST_TREATY:
        interest = wizard_records[PLAYER_HUMAN].treaty_interest[diplomacy_wizard];
        break;
    case INTEREST_PEACE:
        interest = wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard];
        break;
    case INTEREST_EXCHANGE:
        interest = wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard];
        break;
    }
    mood = wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard]
        + wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard]
        + personality_relation_bonus[wizard_records[diplomacy_wizard].personality] + interest;
    player_cost = 0;
    wizard_cost = 0;
    Fortress_Landmass_Unit_Costs(human_player, diplomacy_wizard, &player_cost, &wizard_cost);
    /* BUG: with a single Spearmen on a wizard's home continent, the player gets every treaty from
       it if its own units there cost some 3300 to 6500 in all, though it should scorn so weak a
       neighbor; and a wizard as far outmatched by the player refuses. The ratio times 100 passes
       32767, at 327 to 1, and comes out in the int strength_modifier with its sign turned. */
    if (wizard_cost > player_cost) {
        if (player_cost > 0) {
            strength_modifier = -(wizard_cost * 100 / player_cost) - 50;
        } else {
            strength_modifier = -50;
        }
    } else {
        if (wizard_cost > 0) {
            strength_modifier = player_cost * 100 / wizard_cost - 50;
        } else {
            strength_modifier = 50;
        }
    }
    score = Roll_Die(100) + mood - difficulty + strength_modifier;
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] == TREATY_ALLIANCE) score += 40;
    Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
    if (interest_kind == INTEREST_TREATY)
        wizard_records[PLAYER_HUMAN].treaty_interest[diplomacy_wizard] -= Roll_Die(30) + 20;
    if (interest_kind == INTEREST_PEACE)
        wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard] -= Roll_Die(50) + 50;
    if (interest_kind == INTEREST_EXCHANGE)
        wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard] -= Roll_Die(50) + 20;
    unused_last_acceptance_score = score;
    if (score < -75) return ANSWER_REFUSES;
    if (score < -50) return ANSWER_WANTS_SPELL;
    if (score < 0) return ANSWER_WANTS_GOLD;
    return ANSWER_ACCEPTS;
}

/* Returns the lowest of the player's treaty, exchange and peace interest with diplomacy_wizard
   (0 when debug_diplomacy is 3); below -100 the wizard will not talk with the player.
   Changed in CP 1.60 (W065DIPL): the peace interest is no longer counted. */
int far Lowest_Diplomacy_Interest(void)
{
    int lowest;

    if (debug_diplomacy == 3) {
        lowest = -1000; /* a dead store the game has */
        return 0;
    }
    lowest = wizard_records[PLAYER_HUMAN].treaty_interest[diplomacy_wizard];
    if (wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard] < lowest)
        lowest = wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard];
    if (wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard] < lowest)
        lowest = wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard];
    return lowest;
}

/* Keeps every wizard's treaty interest in every other within -200..120. */
void far Clamp_Treaty_Interest(void)
{
    int i;
    int j;

    for (i = 0; i < num_players; i++) {
        for (j = 0; j < num_players; j++) {
            if (i != j) {
                if (wizard_records[i].treaty_interest[j] > MAX_TREATY_INTEREST)
                    wizard_records[i].treaty_interest[j] = MAX_TREATY_INTEREST;
                if (wizard_records[i].treaty_interest[j] < MIN_INTEREST)
                    wizard_records[i].treaty_interest[j] = MIN_INTEREST;
            }
        }
    }
}

/* wizard learns a spell given in diplomacy (traded, paid as tribute or incentive, or ceded to a
   threat); for the human player the diplomacy screen's buffers and pictures are then loaded again. */
void far Learn_Diplomacy_Spell(int wizard, int spell)
{
    Learn_Spell(wizard, spell, 0);
    if (wizard == human_player) Load_Diplomacy_Pictures();
}

/* A computer wizard allied with two computer wizards at war with each other breaks both
   alliances (only for allies numbered above it).
   Changed in CP 1.60 (W452DIPL): it does nothing and is no longer called. */
void far Break_Conflicting_Alliances(void)
{
    int wizard;
    int ally;
    int other_ally;

    for (wizard = 1; wizard < num_players; wizard++) {
        /* BUG: a computer wizard allied with two computer wizards at war with each other does not
           break both alliances when either ally is numbered below it: it keeps both here, and by
           the turn's end it joins one ally's war on the other. Both the ally and the other_ally
           loop start at wizard + 1. */
        for (ally = wizard + 1; ally < num_players; ally++) {
            for (other_ally = wizard + 1; other_ally < num_players; other_ally++) {
                if (wizard_records[ally].treaty[other_ally] == TREATY_WAR
                    && wizard_records[wizard].treaty[ally] == TREATY_ALLIANCE
                    && wizard_records[wizard].treaty[other_ally] == TREATY_ALLIANCE) {
                    Break_Treaty(wizard, ally);
                    Break_Treaty(wizard, other_ally);
                }
            }
        }
    }
}

/* Sets the treaty between two wizards both ways, ends
   their hostility, and clears both wizards' unit orders when the player is one of them. */
void far Set_Treaty(int wizard, int other_wizard, int treaty)
{
    wizard_records[wizard].treaty[other_wizard] = treaty;
    wizard_records[other_wizard].treaty[wizard] = treaty;
    wizard_records[wizard].hostility[other_wizard] = HOSTILITY_NONE;
    wizard_records[other_wizard].hostility[wizard] = HOSTILITY_NONE;
    if (wizard == human_player || other_wizard == human_player) {
        AI_Clear_Unit_Orders(wizard);
        AI_Clear_Unit_Orders(other_wizard);
    }
}

/* Makes a peace treaty between two wizards: ends the war, improves their relations by 40,
   gives the player 8..13 turns of peace and ends their city spells on each other's cities.
   Changed in CP 1.60 (W066DIPL): peace treaty turns are set between two computer wizards too, not
   only with the human.
   Changed in CP 1.60 (W067DIPL): the peace lasts 16-40 turns instead of 8-13.
   Changed in CP 1.60 (W300DIPL): each computer wizard of the two picks its target continents
   afresh.
   Changed in CP 1.60 (W402DIPL): both sides get the same peace treaty turns, and peace no longer
   ends the city spells between them.
   Changed in CP 1.60 (W437DIPL): the mood rises by 40 but not above 0 instead of 100. */
void far Make_Peace_Treaty(int wizard, int other_wizard)
{
    Set_Treaty(wizard, other_wizard, TREATY_NONE);
    /* BUG: a wizard whose mood the player's tributes have raised to 88 or more during a war hates
       the player once peace is made, and if the player proposes the peace at a mood of 88 to 96 the
       game hangs on the diplomacy screen. A mood is a signed char, so the sum wraps to -128 or a
       little over before the test for more than 100 sees it; from -120 down, Draw_Relations_Images
       draws Relations image -1. */
    wizard_records[wizard].relations[other_wizard] += 40;
    if (wizard_records[wizard].relations[other_wizard] > MAX_RELATIONS)
        wizard_records[wizard].relations[other_wizard] = MAX_RELATIONS;
    wizard_records[other_wizard].relations[wizard] = wizard_records[wizard].relations[other_wizard];
    if (wizard == PLAYER_HUMAN) wizard_records[wizard].peace_turns[other_wizard] = Roll_Die(6) + 7;
    if (other_wizard == PLAYER_HUMAN) wizard_records[other_wizard].peace_turns[wizard] = Roll_Die(6) + 7;
    Remove_City_Spells_Between(wizard, other_wizard);
    wizard_records[wizard].hostility[other_wizard] = HOSTILITY_NONE;
    wizard_records[other_wizard].hostility[wizard] = HOSTILITY_NONE;
    wizard_records[wizard].hostility_timer = Roll_Die(10) + 15;
    wizard_records[other_wizard].hostility_timer = Roll_Die(10) + 15;
    if (wizard == human_player || other_wizard == human_player) {
        AI_Clear_Unit_Orders(wizard);
        AI_Clear_Unit_Orders(other_wizard);
    }
}

/* Lowers wizard's treaty, exchange and peace interest with other_wizard by 10 each,
   after a proposal, tribute or exchange.
   Changed in CP 1.60 (W405DIPL): it no longer lowers the peace interest, only the treaty and
   exchange interest. */
void far Lower_Diplomacy_Interest(int wizard, int other_wizard)
{
    wizard_records[wizard].treaty_interest[other_wizard] -= 10;
    wizard_records[wizard].exchange_interest[other_wizard] -= 10;
    wizard_records[wizard].peace_interest[other_wizard] -= 10;
}

/*
 * Changes other_wizard's relations with wizard by change, for something wizard did, scaled by the
 * mood, personalities and treaty; for the player, the largest change queues the DIPLOMSG message
 * (naming city and subject) the wizard opens with next. RELATIONS_MESSAGE_ONLY only queues it; early exits return 0.
 * Changed in CP 1.60 (W069DIPL): a gain of mood is no longer doubled, capped or scaled down by the
 * current mood, nor a loss doubled when the mood is good.
 * Changed in CP 1.60 (W299DIPL): war raises the hostility to warlike only from below, keeping a
 * higher one, and a Wizard Pact clears it as an alliance does.
 * Changed in CP 1.60 (W366DIPL): a troops-attacked message does not replace a pending town-attacked
 * one, which keeps its city.
 * Changed in CP 1.60 (W403DIPL): a loss of mood also cuts both wizards' peace treaty turns with
 * each other by half the loss.
 * Changed in CP 1.60 (W419DIPL): a change of mood no longer restarts the wizard's hostility
 * countdown.
 * Changed in CP 1.60 (W554DIPL): at war, a computer wizard's dispelling, global enchantment or city
 * curse no longer lowers the other's peace interest.
 * Changed in CP 1.60 (W594DIPL): a hostile spell's message (MESSAGE_WARNS_OF_ATTACKED_TROOPS to
 * _OF_EXPANSION) is also kept, with its city, as the wizard's next refusal reply.
 * Changed in CP 1.60 (W608DIPL): a wizard at war with one the human has fought thanks the human
 * only after a loss of 22 or more mood, 12% of the time.
 */
int far Change_Relations(int change, int wizard, int other_wizard, int message, int city, int subject)
{
    int base_change;
    int divisor;

    if (wizard_records[wizard].contacted[other_wizard] == 0) return 0;
    if (debug_diplomacy == 3) {
        if (wizard != PLAYER_HUMAN && change < 0 && other_wizard == PLAYER_HUMAN && Roll_Die(100) <= abs(change) / 10) {
            wizard_records[PLAYER_HUMAN].diplomacy_reaction[PLAYER_HUMAN] = 100;
            wizard_records[PLAYER_HUMAN].diplomacy_message[PLAYER_HUMAN] = MESSAGE_DECLARES_WAR;
            wizard_records[PLAYER_HUMAN].diplomacy_subject[PLAYER_HUMAN] = subject;
            wizard_records[PLAYER_HUMAN].diplomacy_city[PLAYER_HUMAN] = city;
        }
        return 0;
    }
    if (wizard >= NUM_PLAYERS || other_wizard >= NUM_PLAYERS) return 0;
    if (wizard == other_wizard || change == 0 || other_wizard == PLAYER_HUMAN
        || wizard_records[wizard].treaty[other_wizard] == TREATY_FINAL_WAR
        || other_wizard > num_players || wizard > num_players) return 0;
    if (change == RELATIONS_MESSAGE_ONLY) {
        if (wizard == PLAYER_HUMAN && message != MESSAGE_NONE) {
            wizard_records[PLAYER_HUMAN].diplomacy_reaction[other_wizard] = 10000;
            wizard_records[PLAYER_HUMAN].diplomacy_message[other_wizard] = message;
            wizard_records[PLAYER_HUMAN].diplomacy_subject[other_wizard] = subject;
            wizard_records[PLAYER_HUMAN].diplomacy_city[other_wizard] = city;
        }
        return 0;
    }
    if (change > 0) {
        if (wizard_records[other_wizard].relations[wizard] < 0) {
            change = change * 2;
            if (wizard_records[other_wizard].relations[wizard] + change > 10)
                change = 10 - wizard_records[other_wizard].relations[wizard];
        } else {
            divisor = wizard_records[other_wizard].relations[wizard] / 25 + 1;
            if (divisor == 0) divisor = 1;
            change /= divisor;
        }
    } else {
        if (wizard_records[other_wizard].relations[wizard] > 0) {
            change = change * 2;
        } else {
            divisor = wizard_records[other_wizard].relations[wizard] / -25 + 1;
            if (divisor == 0) divisor = 1;
            change /= divisor;
        }
    }
    /* a Lawful wizard takes losses twice as hard; a Maniacal one takes losses half again as hard
       and gains at three quarters */
    if (wizard_records[other_wizard].personality == PERSONALITY_LAWFUL && change < 0) change = change * 2;
    if (wizard_records[other_wizard].personality == PERSONALITY_MANIACAL && change < 0) change = change * 3 / 2;
    if (wizard_records[other_wizard].personality == PERSONALITY_MANIACAL && change > 0) change = change * 3 / 4;
    base_change = change;
    if (wizard_records[wizard].charismatic == 1 && change > 0) change = change * 2;
    if (wizard_records[wizard].charismatic == 1 && change < 0) change /= 2;
    /* at war, a loss of mood only raises the interest in peace */
    if (wizard_records[other_wizard].treaty[wizard] == TREATY_WAR && message <= MESSAGE_WARNS_OF_EXPANSION
        && change < 0) {
        if (wizard_records[other_wizard].treaty[wizard] == TREATY_WAR && wizard == PLAYER_HUMAN) {
            wizard_records[other_wizard].peace_interest[wizard] += change / 4;
            wizard_records[wizard].peace_interest[other_wizard] -= change / 4;
        }
        change = 0;
    }
    if (wizard != PLAYER_HUMAN && other_wizard != PLAYER_HUMAN && change > 0 && game_turn > 200) change = change * 2;
    if (wizard != PLAYER_HUMAN && other_wizard != PLAYER_HUMAN && change < 0 && game_turn > 200)
        change /= game_difficulty / 2 + 1;
    if (change != 0) {
        /* BUG: a large loss of mood can leave a wizard friendly instead of at Hate: a Maniacal
           wizard of mood 10 whose fortress city is attacked (-60, doubled and half again to -180)
           ends at 65. relations is a signed char, so relations + change is stored in a byte and wraps
           past -128 before the -100 clamp reads it. Fixed in CP 1.60 (W384FIX). */
        wizard_records[other_wizard].relations[wizard] += change;
        if (wizard_records[other_wizard].relations[wizard] < -MAX_RELATIONS)
            wizard_records[other_wizard].relations[wizard] = -MAX_RELATIONS;
        if (wizard_records[other_wizard].relations[wizard] > MAX_RELATIONS)
            wizard_records[other_wizard].relations[wizard] = MAX_RELATIONS;
        wizard_records[other_wizard].treaty_interest[wizard] += change;
        wizard_records[other_wizard].exchange_interest[wizard] += change;
        wizard_records[wizard].treaty_interest[other_wizard] = wizard_records[other_wizard].treaty_interest[wizard];
        wizard_records[wizard].exchange_interest[other_wizard] = wizard_records[other_wizard].exchange_interest[wizard];
        if (base_change < 0) {
            wizard_records[wizard].peace_interest[other_wizard] -= base_change / 4;
            wizard_records[other_wizard].peace_interest[wizard] += base_change / 4;
        } else {
            wizard_records[other_wizard].peace_interest[wizard] += base_change;
        }
        /* BUG: casting the Spell of Mastery never brings this 10% chance of war, while a spell
           cast on the unit numbered 10 (or Black Wind on map column 10) does. The test is
           subject == 10 where message == 10, the Spell of Mastery's message, is meant. Fixed in
           CP 1.60 (W068DIPL). */
        if (subject == 10 && Roll_Die(100) < 11) Declare_War(wizard, other_wizard);
        if (wizard == PLAYER_HUMAN && message != MESSAGE_NONE && abs(change)
            > abs(wizard_records[PLAYER_HUMAN].diplomacy_reaction[other_wizard])) {
            wizard_records[PLAYER_HUMAN].diplomacy_reaction[other_wizard] = change;
            wizard_records[PLAYER_HUMAN].diplomacy_message[other_wizard] = message;
            wizard_records[PLAYER_HUMAN].diplomacy_subject[other_wizard] = subject;
            wizard_records[PLAYER_HUMAN].diplomacy_city[other_wizard] = city;
        }
    }
    if (wizard_records[other_wizard].treaty[wizard] >= TREATY_WAR
        && wizard_records[other_wizard].relations[wizard] > -25)
        wizard_records[other_wizard].relations[wizard] = -25;
    if (wizard_records[other_wizard].treaty[wizard] != TREATY_ALLIANCE
        && wizard_records[other_wizard].relations[wizard] > 65)
        wizard_records[other_wizard].relations[wizard] = 65;
    wizard_records[wizard].relations[other_wizard] = wizard_records[other_wizard].relations[wizard];
    if (wizard_records[other_wizard].treaty[wizard] >= TREATY_WAR)
        wizard_records[other_wizard].hostility[wizard] = HOSTILITY_WAR;
    if (wizard_records[other_wizard].treaty[wizard] == TREATY_ALLIANCE)
        wizard_records[other_wizard].hostility[wizard] = HOSTILITY_NONE;
    wizard_records[other_wizard].hostility_timer = Roll_Die(10) + 15;
}

/* wizard declares war on enemy, breaking any treaty first: relations fall to -76..-100 and all
   interest in talks ends; a human player who had not met the other is due its greeting.
   Returns 0 when they are already at war.
   Changed in CP 1.60 (W517FIX): a war between the human and a wizard not yet met marks the greeting
   as given, so no greeting replaces the declaration. */
int far Declare_War(int wizard, int enemy)
{
    if (wizard == PLAYER_HUMAN && wizard_records[wizard].greeting_state[enemy] == GREETING_NOT_MET)
        wizard_records[wizard].greeting_state[enemy] = GREETING_DUE;
    if (enemy == PLAYER_HUMAN && wizard_records[enemy].greeting_state[wizard] == GREETING_NOT_MET)
        wizard_records[enemy].greeting_state[wizard] = GREETING_DUE;
    if (wizard > PLAYER_NEUTRAL || enemy > PLAYER_NEUTRAL) return 0;
    if (wizard_records[wizard].treaty[enemy] >= TREATY_WAR) return 0;
    Break_Treaty(wizard, enemy);
    /* BUG: two wizards who go to war often enough (8 times from the lowest starting base
       relations, -90) then drift toward Harmony instead of Hate. Each war lowers base_relations, a
       signed char, by 5 with no clamp, so it wraps past -128 to about 126; only Break_Treaty's
       alliance branch clamps it at -100. Fixed in CP 1.60 (W388FIX). */
    wizard_records[wizard].base_relations[enemy] -= 5;
    wizard_records[enemy].base_relations[wizard] -= 5;
    wizard_records[wizard].relations[enemy] = -75 - Roll_Die(25);
    wizard_records[enemy].relations[wizard] = wizard_records[wizard].relations[enemy];
    wizard_records[wizard].treaty[enemy] = TREATY_WAR;
    wizard_records[enemy].treaty[wizard] = TREATY_WAR;
    wizard_records[wizard].treaty_interest[enemy] = MIN_INTEREST;
    wizard_records[enemy].treaty_interest[wizard] = MIN_INTEREST;
    wizard_records[wizard].exchange_interest[enemy] = MIN_INTEREST;
    wizard_records[enemy].exchange_interest[wizard] = MIN_INTEREST;
    wizard_records[wizard].peace_interest[enemy] = WAR_PEACE_INTEREST;
    wizard_records[enemy].peace_interest[wizard] = WAR_PEACE_INTEREST;
    wizard_records[enemy].hostility[wizard] = HOSTILITY_WAR;
    wizard_records[wizard].hostility[enemy] = HOSTILITY_WAR;
    wizard_records[enemy].hostility_timer = Roll_Die(10) + 15;
    wizard_records[wizard].hostility_timer = Roll_Die(10) + 15;
}

/*
 * wizard breaks its wizard pact or alliance with other_wizard: the treaty ends both ways, is
 * remembered as broken, relations sour and all interest in talks ends; returns 0 when the two
 * are already at war.
 * Changed in CP 1.60 (W071DIPL): the other wizards' hidden relations with the betrayed wizard no
 * longer fall by 5.
 * Changed in CP 1.60 (W300DIPL): each computer wizard of the two picks its target continents
 * afresh.
 * Changed in CP 1.60 (W390DIPL): the penalty doubles when the betrayed wizard is Lawful instead of
 * the breaker.
 */
int far Break_Treaty(int wizard, int other_wizard)
{
    int penalty;
    int i;

    if (other_wizard > PLAYER_NEUTRAL || wizard > PLAYER_NEUTRAL) return 0;
    if (wizard_records[other_wizard].treaty[wizard] >= TREATY_WAR) return 0;
    penalty = 0;
    if (wizard_records[wizard].treaty[other_wizard] == TREATY_WIZARD_PACT) penalty = -10;
    if (wizard_records[wizard].treaty[other_wizard] == TREATY_ALLIANCE) penalty = -20;
    if (wizard_records[wizard].personality == PERSONALITY_LAWFUL) penalty = penalty * 2;
    /* BUG: breaking a Wizard Pact or Alliance raises the betrayed wizard's hidden relations with
       the breaker by 10 or 20 (twice that for a Lawful breaker), and breaking an Alliance raises
       both base relations by as much, instead of lowering them. penalty is negative, and is
       subtracted. Fixed in CP 1.60 (W070DIPL). */
    wizard_records[wizard].hidden_relations[other_wizard] -= penalty;
    for (i = 0; i < num_players; i++) {
        if (i != wizard && i != other_wizard) wizard_records[i].hidden_relations[other_wizard] -= 5;
    }
    if (wizard_records[wizard].treaty[other_wizard] == TREATY_ALLIANCE) {
        wizard_records[wizard].base_relations[other_wizard] -= penalty;
        if (wizard_records[wizard].base_relations[other_wizard] < -MAX_RELATIONS)
            wizard_records[wizard].base_relations[other_wizard] = -MAX_RELATIONS;
        wizard_records[other_wizard].base_relations[wizard] = wizard_records[wizard].base_relations[other_wizard];
    }
    if (penalty != 0) {
        wizard_records[wizard].broken_treaty[other_wizard] = wizard_records[wizard].treaty[other_wizard];
        wizard_records[other_wizard].broken_treaty[wizard] = wizard_records[wizard].treaty[other_wizard];
        wizard_records[wizard].relations[other_wizard] -= Roll_Die(20);
    }
    wizard_records[wizard].treaty[other_wizard] = TREATY_NONE;
    wizard_records[other_wizard].treaty[wizard] = TREATY_NONE;
    wizard_records[wizard].proposed_enemy[other_wizard] = 0;
    wizard_records[other_wizard].proposed_enemy[wizard] = 0;
    if (wizard_records[wizard].relations[other_wizard] < -MAX_RELATIONS)
        wizard_records[wizard].relations[other_wizard] = -MAX_RELATIONS;
    wizard_records[other_wizard].relations[wizard] = wizard_records[wizard].relations[other_wizard];
    wizard_records[wizard].treaty_interest[other_wizard] = MIN_INTEREST;
    wizard_records[wizard].exchange_interest[other_wizard] = MIN_INTEREST;
    wizard_records[wizard].peace_interest[other_wizard] = MIN_INTEREST;
    wizard_records[other_wizard].treaty_interest[wizard] = MIN_INTEREST;
    wizard_records[other_wizard].exchange_interest[wizard] = MIN_INTEREST;
    wizard_records[other_wizard].peace_interest[wizard] = MIN_INTEREST;
    wizard_records[wizard].hostility_timer = Roll_Die(10) + 15;
    wizard_records[other_wizard].hostility_timer = Roll_Die(10) + 15;
}

/* Lists in tradable_spells up to ten spells giver knows and receiver lacks, costing receiver at
   least min_cost to research, with each one's cost to receiver; returns 0 if none, else nothing. */
int far List_Exchange_Spells_And_Costs(int giver, int receiver, int min_cost)
{
    int count;
    int i;

    num_tradable_spells = 0;
    count = 0;   /* overwritten at once, but the original stores it */
    count = List_Exchange_Spells(receiver, giver, min_cost, tradable_spells);
    if (count < 1) {
        num_tradable_spells = 0;
        return 0;
    }
    num_tradable_spells = count;
    /* BUG: a spell whose research cost is over 255 is valued in diplomacy at that cost modulo 256,
       so the least cost a spell given in an exchange or as tribute must have, and the price a
       computer wizard sets on the human player's spell, are wrong. Wizard_Research_Cost returns
       costs running past 255, but tradable_spell_costs holds bytes. */
    for (i = 0; i < num_tradable_spells; i++)
        tradable_spell_costs[i] = Wizard_Research_Cost(receiver, tradable_spells[i]);
}

/*
 * The player offers diplomacy_wizard tribute: up to four gold amounts scaled to the wizard's own
 * gold (those the player cannot pay grayed out), or one of up to four spells; either raises its
 * Relations, a spell also its interest in peace and hidden relations, and is kept as the tribute
 * spell. With no spell to give, reply 71 ends the talk.
 * Changed in CP 1.60 (W072DIPL): a gold tribute raises the mood by 3-6 for the first amount up to
 * 9-18 for the fourth, and a spell's base gain is 10-24 instead of 2-16.
 * Changed in CP 1.60 (W514DIPL): a gold tribute also raises the wizard's peace interest by 12 per
 * amount, a spell by 60 instead of the mood gained, and a spell's gain is scaled by 100 less the
 * mood even at a bad mood instead of doubled.
 * Changed in CP 1.60 (W662DIPL): a tribute to a wizard hostile to the human makes it reconsider its
 * hostility next turn.
 */
void far Offer_Tribute(void)
{
    int choice;
    int num_amounts;
    int scale;
    int gain;
    long gold;
    int available[10];
    int amounts[10];
    char buf[30];
    int i;
    int max_amount;

    for (i = 0; i < 10; i++) available[i] = 1;
    gold = wizard_records[diplomacy_wizard].gold;
    if (gold > 32000) gold = 32000;
    max_amount = (int)gold / 25 * 25;
    if (max_amount < 100) {
        num_amounts = max_amount / 25;
        amounts[0] = 25;
        amounts[1] = 50;
        amounts[2] = 75;
        amounts[3] = 100;
    } else {
        num_amounts = 4;
        amounts[0] = max_amount / 4 / 25 * 25;
        amounts[1] = max_amount / 2 / 25 * 25;
        amounts[2] = (int)((long)max_amount * 3 / 4) / 25 * 25;
        amounts[3] = max_amount / 25 * 25;
    }
    choice = 0;
    strcpy(message_text, tribute_prompt);
    for (i = 0; i < num_amounts; i++) {
        itoa(amounts[i], buf, 10);
        strcpy(menu_options[i], "[ ");
        strcat(menu_options[i], buf);
        strcat(menu_options[i], " gold");
        if (amounts[i] > wizard_records[human_player].gold) available[i] = 0;
    }
    strcpy(menu_options[i], "[ Spells");
    strcpy(menu_options[i + 1], "[ Forget It");
    *menu_options[i + 2] = 0;
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(0xBB);
    Set_Font_Line_Spacing(2);
    choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, available, 15, 11, 0, 0, 0, -1);
    if (choice == -1) return;
    if (choice == num_amounts + 1) return; /* Forget It */
    if (choice < num_amounts) {
        if (wizard_records[diplomacy_wizard].astrologer_army_strength != 0) {
            scale = (choice + 1) << 2;
        } else {
            scale = 8;
        }
        i = Roll_Die(3); /* i, reused, holds a roll of 1..3 */
        gain = (long)(choice + 1) * i * scale / 10;
        wizard_records[PLAYER_HUMAN].gold -= amounts[choice];
        Add_Gold(diplomacy_wizard, amounts[choice]);
        if (gain > 100) gain = 100;
        if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] + gain > 100) {
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] = MAX_RELATIONS;
        } else {
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] += gain;
        }
        if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] > MAX_RELATIONS)
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] = MAX_RELATIONS;
        wizard_records[diplomacy_wizard].relations[PLAYER_HUMAN] =
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard];
        Show_Diplomacy_Reply(MESSAGE_THANKS_FOR_TRIBUTE, ANSWER_ACCEPTS);
        return;
    }
    /* BUG: a spell tribute offers only spells costing the wizard at least a research cost left
       over from an earlier spell exchange, the player's or a computer wizard's proposal, and the
       player may be told there is nothing to give though the Offer Tribute option let them in.
       i is still num_amounts from the gold loop, so exchange_wanted_costs[i] is passed as the
       least cost where 0 is meant. Fixed in CP 1.60 (W606DIPL). */
    List_Exchange_Spells_And_Costs(0, diplomacy_wizard, exchange_wanted_costs[i]);
    if (num_tradable_spells > 0) {
        choice = 0;
        for (i = 0; i < num_tradable_spells && i < 4; i++) {
            strcpy(menu_options[i], "[ ");
            Far_String_Copy(buf, 0, spell_data + tradable_spells[i]);
            strcat(menu_options[i], buf);
        }
        strcpy(menu_options[i], "[ Forget It");
        *menu_options[i + 1] = 0;
        strcpy(message_text, tribute_prompt);
        Set_Font(1, 4, 3);
        Set_Text_Background_Color(0xBB);
        choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
        if (choice != -1 && choice < num_tradable_spells && choice < 4) {
            Learn_Diplomacy_Spell(diplomacy_wizard, tradable_spells[choice]);
            if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] < 0) {
                scale = 20;
            } else {
                scale = (100 - wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard]) / 10;
            }
            gain = (Roll_Die(8) + Roll_Die(8)) * scale / 10;
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] += gain;
            if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] > MAX_RELATIONS)
                wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] = MAX_RELATIONS;
            wizard_records[diplomacy_wizard].relations[PLAYER_HUMAN] =
                wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard];
            wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard] += gain;
            if (wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard] > MAX_PEACE_INTEREST)
                wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard] = MAX_PEACE_INTEREST;
            wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard] += Roll_Die(8) + 2;
            if (wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard] > 30)
                wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard] = 30;
            wizard_records[PLAYER_HUMAN].tribute_spell[diplomacy_wizard] = tradable_spells[choice];
            Show_Diplomacy_Reply(MESSAGE_THANKS_FOR_TRIBUTE, ANSWER_ACCEPTS);
        }
    } else {
        Show_Diplomacy_Reply(MESSAGE_TIRED_OF_TALKING, ANSWER_ACCEPTS);
    }
}

/*
 * The player's Exchange Spells: picks one of up to five spells diplomacy_wizard knows, then one of
 * theirs (up to four, worth at least as much to the wizard) to give; both learn. Giving the dearer
 * spell also improves Relations (a change of 5). Reply 72 when there is nothing to trade.
 * Changed in CP 1.60 (W073DIPL): an exchange lowers the exchange interest by 11-50 instead of 21-70
 * at the start, not at all when it pleases the wizard, by 10 instead of 30 afterwards, and no
 * longer caps it at 50.
 * Changed in CP 1.60 (W074DIPL): giving a spell worth as much as or more than the one received
 * raises the mood by 7 instead of 5, not only a dearer one.
 */
void far Exchange_Spells(void)
{
    int choice;
    int j;
    int forget_it;
    int wanted_spell;
    int offered_spell;
    int num_offers;
    int wanted_choice;
    int bonus;
    int mood;
    int unused_score;
    char buf[30];
    int i;
    int interest;

    /* BUG: a computer wizard agrees to every spell exchange the player proposes, however much it
       dislikes them. Its mood, treaty and interest are weighed here and a die rolled, but the
       result, unused_score, is never tested. */
    bonus = 0;
    interest = wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard];
    if (interest > 0) interest = interest / 5;
    if (interest > 30) interest = 30;
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] == TREATY_ALLIANCE) interest += 25;
    mood = wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard]
        + wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] / 2 + bonus
        + personality_relation_bonus[wizard_records[diplomacy_wizard].personality] * 2 + interest - 125;
    unused_score = Roll_Die(100) + mood;
    List_Exchange_Spells_And_Costs(diplomacy_wizard, 0, 0);
    if (num_tradable_spells > 0) {
        num_exchange_wanted = num_tradable_spells;
        for (i = 0; i < num_tradable_spells; i++) {
            exchange_wanted_spells[i] = tradable_spells[i];
            exchange_wanted_costs[i] = tradable_spell_costs[i];
        }
        /* each spell the player may get, with the player's spells that would pay for it */
        num_exchange_choices = 0;
        for (i = 0; i < num_exchange_wanted; i++) {
            List_Exchange_Spells_And_Costs(0, diplomacy_wizard, exchange_wanted_costs[i]);
            if (num_tradable_spells > 0) {
                exchange_num_offers[num_exchange_choices] = num_tradable_spells;
                for (j = 0; j < num_tradable_spells; j++) exchange_offers[num_exchange_choices][j] = tradable_spells[j];
                exchange_choice_spells[num_exchange_choices] = exchange_wanted_spells[i];
                num_exchange_choices += 1;
            }
        }
        /* the player picks the spell to get, then the one to give for it */
        Set_Redraw_Routine(Draw_Diplomacy_Menu_Screen, 3);
        if (num_exchange_choices > 0) {
            Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
            wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard] -= Roll_Die(50) + 20;
            choice = 0;
            for (i = 0; i < num_exchange_choices && i < 5; i++) {
                strcpy(menu_options[i], "[ ");
                Far_String_Copy(buf, 0, spell_data + exchange_choice_spells[i]);
                strcat(menu_options[i], buf);
            }
            *menu_options[i] = 0;
            strcpy(message_text, exchange_spell_prompt);
            Set_Font(1, 4, 3);
            Set_Text_Background_Color(0xBB);
            choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
            if (choice != -1) {
                wanted_spell = exchange_choice_spells[choice];
                num_offers = exchange_num_offers[choice];
                wanted_choice = choice;
                for (i = 0; i < num_offers && i < 4; i++) {
                    strcpy(menu_options[i], "[ ");
                    Far_String_Copy(buf, 0, spell_data + exchange_offers[wanted_choice][i]);
                    strcat(menu_options[i], buf);
                }
                strcpy(menu_options[i], "[ Forget It");
                forget_it = i;
                *menu_options[forget_it + 1] = 0;
                choice = 0;
                strcpy(message_text, exchange_offer_prompt);
                Set_Font(1, 4, 3);
                Set_Text_Background_Color(0xBB);
                choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
                if (choice != -1 && choice != forget_it) {
                    offered_spell = exchange_offers[wanted_choice][choice];
                    Learn_Diplomacy_Spell(human_player, wanted_spell);
                    Learn_Diplomacy_Spell(diplomacy_wizard, offered_spell);
                    /* the wizard is pleased to get the dearer spell */
                    if (spell_data[wanted_spell].research_cost < spell_data[offered_spell].research_cost) {
                        Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
                        Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
                        Change_Relations(5, PLAYER_HUMAN, diplomacy_wizard, MESSAGE_NONE, 0, 0);
                    }
                }
            }
        } else {
            Show_Diplomacy_Reply(MESSAGE_WANTS_NO_SPELL, ANSWER_ACCEPTS);
        }
    } else {
        Show_Diplomacy_Reply(MESSAGE_WANTS_NO_SPELL, ANSWER_ACCEPTS);
    }
    Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
    Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
    Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
    if (wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard] > 50)
        wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard] = 50;
}

/* On making peace: ends every city spell either wizard has on the other's cities. */
void far Remove_City_Spells_Between(int wizard_a, int wizard_b)
{
    signed char far *spells;
    int city;
    int spell;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == wizard_a || city_list[city].owner == wizard_b) {
            spells = city_list[city].city_spells;
            /* BUG: making peace can switch off a city's Nightshade until the end of the turn. The
               last of the 26 entries is no spell but the number of Nightshades near the city, and
               it is cleared when it equals the other wizard's index + 1; Count_Nightshade_In_Cities
               sets it again. */
            for (spell = 0; spell < NUM_CITY_SPELLS; spell++) { /* one per city spell */
                if (spells[spell] > 0) {
                    if (city_list[city].owner == wizard_a) {
                        if (spells[spell] - 1 == wizard_b) spells[spell] = 0;
                    } else {
                        if (spells[spell] - 1 == wizard_a) spells[spell] = 0;
                    }
                }
            }
        }
    }
}
