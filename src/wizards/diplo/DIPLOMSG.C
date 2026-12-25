/*
 * What the computer wizards bring up with the human player at a turn's end, their turning on allies,
 * their protests at units near their cities, and the timers of treaties and interest.
 */
#include "GLOBALS.H"
/* Marks each wizard the human player has newly contacted as due a greeting, with no treaty either way.
   Changed in CP 1.60 (W517FIX): meeting a wizard no longer cancels a treaty or war already between
   them. */
void far Queue_New_Contact_Greetings(void)
{
    int wizard;

    for (wizard = 1; wizard < num_players; wizard++) {
        if (wizard_records[human_player].greeting_state[wizard] == GREETING_NOT_MET &&
            wizard_records[human_player].contacted[wizard] == 1) {
            wizard_records[human_player].greeting_state[wizard] = GREETING_DUE;
            wizard_records[human_player].treaty[wizard] = TREATY_NONE;
            wizard_records[wizard].treaty[human_player] = TREATY_NONE;
        }
    }
}

/*
 * At each turn's end, picks the DIPLOMSG message each computer wizard whose fortress stands opens its
 * next talk with the human by: none at final war, its greeting once met, proposal 2 while pending_proposal is set,
 * a pending declaration of war or broken treaty kept; else, angered, a threat, broken treaty or
 * declaration of war, at war a peace proposal, and pleased a treaty or spell exchange proposal, or it
 * picks whom to ask the human to war on. With none, it may still turn on the human or react to the
 * human's units near its cities. Does nothing while the human is banished (casting the Spell of
 * Return, SPELL_SPELL_OF_RETURN). Returns 0 then, else nothing.
 * Changed in CP 1.60 (W081DIPL): a queued gold reward message is kept as it is, and final war no
 * longer clears the wizard's message.
 * Changed in CP 1.60 (W083DIPL): an angered wizard follows up its anger more often, on 1-25 instead
 * of 1-75 under twice the change of mood.
 * Changed in CP 1.60 (W084DIPL): at war the wizard always considers proposing peace, without the
 * roll against its peace interest.
 * Changed in CP 1.60 (W085DIPL): a pleased wizard acts when 1-7 falls under twice the change of
 * mood plus 2, with no further 1-in-4 roll, instead of 1-100 under it plus 3 with no threat and
 * then 1 in 4.
 * Changed in CP 1.60 (W610DIPL): a Chaotic wizard's personality modifier is rolled again each turn,
 * to 1-50.
 */
int far Choose_Diplomacy_Messages(void)
{
    int lowest_interest, mood;
    register int wizard;
    int chance;   /* percent; twice the change of mood behind the pending message */

    if (wizard_records[human_player].casting_spell == SPELL_SPELL_OF_RETURN) return 0;
    Clamp_Treaty_Interest();
    for (wizard = 1; wizard < num_players; wizard++) {
        if (wizard_fortresses[wizard].active == 0) {
            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
            continue;
        }
        if (wizard_records[PLAYER_HUMAN].treaty[wizard] == TREATY_FINAL_WAR) {
            /* final war: no more talks */
            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
        } else if (wizard_records[PLAYER_HUMAN].greeting_state[wizard] == GREETING_DUE) {
            /* the greeting of the wizard's personality */
            wizard_records[PLAYER_HUMAN].greeting_state[wizard] = GREETING_DONE;
            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = wizard_records[wizard].personality +
                MESSAGE_GREETING;
        } else if (wizard_records[PLAYER_HUMAN].pending_proposal[wizard] != 0) {
            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_OFFERS_GOLD_FOR_WAR;
        } else if (wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] == MESSAGE_DECLARES_WAR ||
            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] == MESSAGE_ENDS_TREATY ||
                   wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] == MESSAGE_DECLARES_WAR_FROM_BOREDOM ||
                   wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] == MESSAGE_DECLARES_WAR_TIRED_OF_PEACE) {
            /* a declaration of war or a broken treaty already pending is kept */
        } else {
            diplomacy_wizard = wizard;
            lowest_interest = Lowest_Diplomacy_Interest();
            mood = wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard] +
                wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] + lowest_interest +
                personality_relation_bonus[wizard_records[diplomacy_wizard].personality];
            /* BUG: a friendly wizard all but never proposes a treaty, peace or spell exchange to the
               human, and one too hostile to talk still does. The test lets the wizard act only at
               mood + relations below -100, counting relations twice and the wrong way round, where
               Choose_Diplomacy_Opening refuses to talk at mood - relations <= -100.
               Fixed in CP 1.60 (W082DIPL). */
            if (mood + wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] >= -100) {
                wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
            } else {
                chance = wizard_records[PLAYER_HUMAN].diplomacy_reaction[wizard] * 2;
                if (wizard_records[PLAYER_HUMAN].diplomacy_reaction[wizard] < 0) {
                    /* angered: after a threat always, else by how much */
                    if (wizard_records[PLAYER_HUMAN].threats[wizard] > 0 || Roll_Die(75) < abs(chance)) {
                        Consider_War_Or_Propose_Peace(wizard);
                    } else {
                        wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
                    }
                } else if (wizard_records[PLAYER_HUMAN].treaty[wizard] == TREATY_WAR &&
                    Roll_Die(100) + 30 < wizard_records[PLAYER_HUMAN].peace_interest[wizard]) {
                    Consider_War_Or_Propose_Peace(wizard);
                } else {
                    if (wizard_records[PLAYER_HUMAN].threats[wizard] == 0) chance += 3;
                    if (Roll_Die(100) < chance && Roll_Die(4) == 1) {
                        /* pleased: a past threat is forgotten, else it proposes */
                        if (wizard_records[PLAYER_HUMAN].threats[wizard] > 0) {
                            wizard_records[PLAYER_HUMAN].threats[wizard] = 0;
                        } else {
                            Propose_Treaty_Or_Exchange(0, wizard);
                        }
                    } else {
                        Choose_War_Request_Target(wizard);
                    }
                }
            }
        }
        if (wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] == MESSAGE_NONE)
            Consider_Treaty_Break_Or_War(0, wizard);
        if (wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] == MESSAGE_NONE)
            React_To_Units_Near_Cities(wizard, 0);
    }
}

/*
 * wizard weighs turning on target (met, not at war, target's fortress standing, the human not before
 * turn 100): a Chaotic wizard may declare war outright, else, 1 in 20 each, for a Militarist or
 * Expansionist that is not Lawful and then for any, its army against target's on its fortress's
 * landmass may decide; then an ally of wizard's at war with the human or, from Normal difficulty up
 * and while the human is at war with fewer wizards than the difficulty level, a low mood may also
 * make it break its treaty or declare war (Break_Treaty_Or_Declare_War).
 * Changed in CP 1.60 (IW005): the low-mood war still starts at Normal, but by CP's renumbered
 * levels the human may already be at war with only 0, 1, 2 or 3 wizards on Normal, Hard, Extreme
 * and Impossible.
 * Changed in CP 1.60 (W088DIPL): peace treaty turns keep a wizard from turning on a computer wizard
 * too, not only on the human.
 * Changed in CP 1.60 (W090DIPL): the ally check counts the human as an ally and turns on the target
 * 1 time in 15 instead of 1 in 10, and the low-mood war is only against the human, on 1-60 instead
 * of 1-15.
 * Changed in CP 1.60 (W374DIPL): the army comparison of a Militarist or Expansionist is ruled out
 * for a Peaceful wizard instead of a Lawful one.
 * Changed in CP 1.60 (W406DIPL): the second army check counts the armies' difference as up to 150
 * instead of 200, halves the personality modifier and turns on the target at a score of 10 or less
 * instead of -150.
 * Changed in CP 1.60 (W531DIPL): against the human the second army check takes 8 per difficulty
 * level, and the low-mood war needs a mood below -40 instead of -30.
 */
int far Consider_Treaty_Break_Or_War(int target, int wizard)
{
    int score, num_wars, i, j, modifier;
    long target_cost, wizard_cost;
    if (debug_diplomacy) {
        /* debug_diplomacy, which the game never sets, allies every computer wizard with every other */
        for (i = 1; i < num_players; i++)
            for (j = 1; j < num_players; j++)
                if (i != j) wizard_records[i].treaty[j] = TREATY_ALLIANCE;
        return 0;
    }
    if (target == human_player && game_turn < 100) return 0;
    if (wizard_records[target].treaty[wizard] >= TREATY_WAR) return 0;
    /* the war test again, as the game's code has it */
    if (!(wizard_records[target].treaty[wizard] < TREATY_WAR &&
        wizard_records[target].contacted[wizard] == 1 && wizard_fortresses[target].active != 0))
        return 0;
    /* only the human has peace treaty turns to wait out */
    if (wizard_records[wizard].personality == PERSONALITY_CHAOTIC && Roll_Die(300) <= game_difficulty &&
        (target != 0 || wizard_records[target].peace_turns[wizard] < 1)) {
        wizard_records[target].diplomacy_message[wizard] = MESSAGE_DECLARES_WAR_FROM_BOREDOM;
        wizard_records[target].diplomacy_reaction[wizard] = 2000;
        Declare_War(wizard, target);
    } else {
        /* a Militarist or Expansionist that is not Lawful compares armies */
        if (Roll_Die(20) == 1 && (wizard_records[wizard].objective == OBJECTIVE_MILITARIST ||
            wizard_records[wizard].objective == OBJECTIVE_EXPANSIONIST) &&
            wizard_records[wizard].personality != PERSONALITY_LAWFUL &&
            (target != 0 || wizard_records[target].peace_turns[wizard] < 1)) {
            /* LATENT BUG: wizard's army would be weighed with a leftover value added to its units'
               cost. target_cost is zeroed twice and wizard_cost not at all; nothing sets it off, as
               Fortress_Landmass_Unit_Costs zeroes both before anything else. Fixed in CP 1.60
               (W089DIPL). */
            target_cost = 0; target_cost = 0;
            Fortress_Landmass_Unit_Costs(target, wizard, &target_cost, &wizard_cost);
            /* the stronger wizard's army, the more it turns the mood against target */
            if (wizard_cost > target_cost) {
                if (target_cost > 0) modifier = -(int)(100L * wizard_cost / target_cost) - 50;
                else modifier = -100;
            } else {
                if (wizard_cost > 0) modifier = (int)(100L * target_cost / wizard_cost) - 50;
                else modifier = 100;
            }
            score = wizard_records[target].relations[wizard] + modifier +
                personality_relation_bonus[wizard_records[wizard].personality] +
                wizard_records[target].hidden_relations[wizard];
            if (score <= -150) Break_Treaty_Or_Declare_War(target, wizard);
        }
        if (Roll_Die(20) == 1 && (target != 0 || wizard_records[target].peace_turns[wizard] < 1)) {
            /* LATENT BUG: wizard's army would be weighed with a leftover value added to its units'
               cost. target_cost is zeroed twice and wizard_cost not at all; nothing sets it off, as
               Fortress_Landmass_Unit_Costs zeroes both before anything else. Fixed in CP 1.60
               (W089DIPL). */
            target_cost = 0; target_cost = 0;
            Fortress_Landmass_Unit_Costs(target, wizard, &target_cost, &wizard_cost);
            if (wizard_cost > target_cost) {
                if (target_cost > 0) modifier = -(int)(100L * wizard_cost / target_cost) - 50;
                else modifier = -100;
            } else {
                if (wizard_cost > 0) modifier = (int)(100L * target_cost / wizard_cost) - 50;
                else modifier = 100;
            }
            score = wizard_records[target].relations[wizard] + modifier +
                personality_relation_bonus[wizard_records[wizard].personality] +
                wizard_records[target].hidden_relations[wizard];
            if (score <= -150) Break_Treaty_Or_Declare_War(target, wizard);
        }
    }
    for (i = 1; i < num_players; i++) {
        /* BUG: a computer wizard turns on another computer wizard because the human is at war with
           its ally, not because the other wizard is. The test reads the human's wars,
           wizard_records[PLAYER_HUMAN].treaty[i], where target's are meant. Fixed in CP 1.60 (W090DIPL). */
        if (wizard_records[PLAYER_HUMAN].treaty[i] == TREATY_WAR &&
            wizard_records[wizard].treaty[i] == TREATY_ALLIANCE &&
            wizard_records[target].peace_turns[wizard] < 1 && Roll_Die(10) == 1 &&
            wizard_records[wizard].treaty[target] != TREATY_ALLIANCE)
            Break_Treaty_Or_Declare_War(target, wizard);
    }
    if (game_difficulty < DIFFICULTY_NORMAL) return 0;
    /* no more wars on the human than the difficulty level; it counts the human's wars for a computer target too */
    num_wars = 0;
    for (i = 1; i < num_players; i++) if (wizard_records[PLAYER_HUMAN].treaty[i] >= TREATY_WAR) num_wars++;
    if (num_wars >= game_difficulty) return 0;
    if (wizard_records[target].relations[wizard] < -30 && wizard_records[target].peace_turns[wizard] < 1) {
        score = -wizard_records[target].relations[wizard] / 10;
        if (Roll_Die(15) <= score) Break_Treaty_Or_Declare_War(target, wizard);
    }
}

/*
 * wizard turns on target: from Normal difficulty up it may break a wizard pact (1 in 2) or alliance
 * (1 in 4), surely or more often if an Expansionist; with no treaty it declares war unless in
 * peace treaty turns. Either way the human, as target, is told by a message.
 * Changed in CP 1.60 (W091DIPL): a wizard turning on a treaty partner always breaks the treaty,
 * except on Easy where it breaks a pact 1 time in 2 and an alliance 1 in 3, instead of never below
 * Normal and 1 in 2 or 1 in 4 above.
 */
int far Break_Treaty_Or_Declare_War(int target, int wizard)
{
    if (wizard_records[target].treaty[wizard] == TREATY_ALLIANCE ||
        wizard_records[target].treaty[wizard] == TREATY_WIZARD_PACT) {
        if (game_difficulty < DIFFICULTY_NORMAL) return 0;
        if ((wizard_records[target].treaty[wizard] == TREATY_ALLIANCE &&
             (Roll_Die(4) == 1 || (Roll_Die(2) == 1 && wizard_records[wizard].objective == OBJECTIVE_EXPANSIONIST))) ||
            (wizard_records[target].treaty[wizard] == TREATY_WIZARD_PACT &&
             (Roll_Die(2) == 1 || wizard_records[wizard].objective == OBJECTIVE_EXPANSIONIST))) {
            Change_Relations(RELATIONS_MESSAGE_ONLY, target, wizard, MESSAGE_ENDS_TREATY, 0, 0);
            Break_Treaty(wizard, target);
            if (wizard_records[target].relations[wizard] > 30) {
                wizard_records[target].relations[wizard] = 30;
                wizard_records[wizard].relations[target] = 30;
            }
        }
    } else if (wizard_records[target].peace_turns[wizard] < 1) {
        /* 39 when the mood is already bad, 41 when it is not */
        if (wizard_records[target].relations[wizard] < 0) {
            Change_Relations(RELATIONS_MESSAGE_ONLY, target, wizard, MESSAGE_DECLARES_WAR, 0, 0);
        } else {
            Change_Relations(RELATIONS_MESSAGE_ONLY, target, wizard, MESSAGE_DECLARES_WAR_TIRED_OF_PEACE, 0, 0);
        }
        Declare_War(wizard, target);
    }
}

/*
 * If allied with the human, on a 1 in 10 roll the wizard picks the last wizard at war with it that the
 * human has met and is not at war with (-1 none) as the wizard it asks the human to war on (message
 * DIPLOMSG_WAR_TARGET); then clears its diplomacy message.
 */
void far Choose_War_Request_Target(int wizard)
{
    volatile int human;  /* volatile: the game's code reloads both from the stack */
    volatile int ally;
    int target;
    int other;
    human = 0;
    ally = wizard;
    if (wizard_records[human].treaty[ally] == TREATY_ALLIANCE && Roll_Die(10) == 1) {
        target = -1;
        for (other = 0; other < num_players; other++) {
            if (other != human && other != ally && wizard_records[other].treaty[ally] == TREATY_WAR &&
                wizard_records[human].contacted[other] == 1 && wizard_records[human].treaty[other] != TREATY_WAR)
                target = other;
        }
        wizard_records[PLAYER_HUMAN].war_request_target[ally] = target;
    } else {
        /* empty, kept: the game's code has the jump over it */
    }
    /* BUG: an allied computer wizard never asks the player to join its war. The wizard to war on is
       chosen above, but the message is then cleared where the request, MESSAGE_ASKS_TO_TURN_ON_WIZARD, was surely meant
       to be set, so the player's answer to it in Run_Wizard_Initiated_Diplomacy is never reached.
       */
    wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
}

/*
 * At each turn's end, each computer wizard with a pending diplomacy message opens the diplomacy screen
 * to give it to the human (Run_Wizard_Initiated_Diplomacy opens none for the thanks for a tribute), and the
 * message is cleared. Does nothing while the human is banished (casting the Spell of Return, spell
 * 214). Returns 0 then, else nothing.
 */
int far Deliver_Diplomacy_Messages(void)
{
    int wizard;
    if (wizard_records[human_player].casting_spell == SPELL_SPELL_OF_RETURN) return 0;
    for (wizard = 1; wizard < num_players; wizard++) {
        if (wizard_records[PLAYER_HUMAN].diplomacy_message[wizard]) {
            diplomacy_wizard = wizard;
            Run_Wizard_Initiated_Diplomacy();
        }
        wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
    }
}

/*
 * wizard reacts to intruder's units, other than Settlers and Engineers, within 2 squares of one of
 * its cities on their plane (or in a tower), unless at war: under a treaty it warns,
 * and the third turn running breaks the treaty; with none its mood falls a little 1 time
 * in 20.
 * Changed in CP 1.60 (W092DIPL): an ally's units near the wizard's cities are let be.
 * Changed in CP 1.60 (W093DIPL): the warning and the broken treaty use their own messages (22 and
 * 31) instead of the general 73 and 5.
 */
int far React_To_Units_Near_Cities(int wizard, int intruder)
{
    int unit, city, distance, found, near_city, loss;
    if (wizard_records[intruder].treaty[wizard] == TREATY_WAR) return 0;
    near_city = -1;
    found = 0;
    for (unit = 0; unit < unit_count && !found; unit++) {
        if (unit_list[unit].owner != intruder) continue;
        if (unit_list[unit].owner == PLAYER_NONE) continue;
        if (unit_list[unit].owner == PLAYER_NEUTRAL) continue;
        if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST) continue;
        if (unit_types[unit_list[unit].unit_type].construction >= 1) continue;
        for (city = 0; city < city_count && !found; city++) {
            if (city_list[city].owner != wizard) continue;
            if (unit_list[unit].plane == city_list[city].plane || unit_list[unit].in_tower == 1) {
                distance = Wrapped_Distance(unit_list[unit].x, unit_list[unit].y, city_list[city].x,
                    city_list[city].y, MAP_WIDTH);
                if (distance < 3) {
                    near_city = city;
                    found = 1;
                }
            }
        }
    }
    if (near_city != -1) {
        if (wizard_records[intruder].treaty[wizard] == TREATY_ALLIANCE ||
            wizard_records[intruder].treaty[wizard] == TREATY_WIZARD_PACT) {
            if (wizard_records[intruder].border_warnings[wizard] == 0) {
                loss = Roll_Die(5);
                Change_Relations(-loss, intruder, wizard, MESSAGE_TROOPS_NEAR_CITY, near_city, 0);
                wizard_records[intruder].border_warnings[wizard] = 1;
            } else if (wizard_records[intruder].border_warnings[wizard] == 1) {
                wizard_records[intruder].border_warnings[wizard] = 2;
            } else {
                wizard_records[intruder].border_warnings[wizard] = 0;
                Change_Relations(-5, intruder, wizard, MESSAGE_TREATY_BROKEN, near_city, 0);
                Break_Treaty(wizard, intruder);
                Break_Treaty(intruder, wizard);
            }
        } else {
            wizard_records[intruder].border_warnings[wizard] = 0;
            if (Roll_Die(100) < 6) {
                loss = Roll_Die(5);
                if (Roll_Die(5) == 1)
                    Change_Relations(-loss, intruder, wizard, MESSAGE_TROOPS_NEAR_CITY, near_city, 0);
                else
                    Change_Relations(-loss, intruder, wizard, MESSAGE_NONE, near_city, 0);
            }
        }
    } else {
        wizard_records[intruder].border_warnings[wizard] = 0;
    }
}

/* Each turn, counts down every wizard's peace treaty turns toward each other wizard, to no less than 0. */
void far Count_Down_Peace_Turns(void)
{
    int player, other;
    for (player = 0; player < num_players; player++) {
        for (other = 0; other < num_players; other++) {
            if (player != other) {
                wizard_records[player].peace_turns[other] -= 1;
                if (wizard_records[player].peace_turns[other] < 0)
                    wizard_records[player].peace_turns[other] = 0;
            }
        }
    }
}

/* Each turn, raises every wizard's treaty, spell exchange and peace interest toward each other wizard by 10
   while below 100. Changed in CP 1.60 (W094DIPL): the treaty and exchange interests rise by 5 each turn instead of
   10. */
void far Raise_Diplomacy_Interests(void)
{
    int player, other;
    for (player = 0; player < num_players; player++) {
        for (other = 0; other < num_players; other++) {
            if (player != other) {
                if (wizard_records[player].treaty_interest[other] < 100)
                    wizard_records[player].treaty_interest[other] += 10;
                if (wizard_records[player].exchange_interest[other] < 100)
                    wizard_records[player].exchange_interest[other] += 10;
                if (wizard_records[player].peace_interest[other] < 100)
                    wizard_records[player].peace_interest[other] += 10;
            }
        }
    }
}

