#include "GLOBALS.H"
/* Marks each wizard the human player has newly contacted as due a greeting, with no treaty either way. */
void far Queue_New_Contact_Greetings(void)
{
    int wizard;

    for (wizard = 1; wizard < num_players; wizard++) {
        if (wizard_records[human_player].greeting_state[wizard] == 0 && wizard_records[human_player].contacted[wizard] == 1) {
            wizard_records[human_player].greeting_state[wizard] = 1;
            wizard_records[human_player].treaty[wizard] = 0;
            wizard_records[wizard].treaty[human_player] = 0;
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
 * Return, spell 214). Returns 0 then, else nothing.
 */
int far Choose_Diplomacy_Messages(void)
{
    int lowest_interest, mood;
    register int wizard;
    register int chance;   /* percent; twice the change of mood behind the pending message */

    if (wizard_records[human_player].casting_spell == SPELL_SPELL_OF_RETURN) return 0;
    Clamp_Treaty_Interest();
    for (wizard = 1; wizard < num_players; wizard++) {
        if (wizard_fortresses[wizard].active == 0) {
            wizard_records[0].diplomacy_message[wizard] = 0;
            continue;
        }
        if (wizard_records[0].treaty[wizard] == 4) {
            /* final war: no more talks */
            wizard_records[0].diplomacy_message[wizard] = 0;
        } else if (wizard_records[0].greeting_state[wizard] == 1) {
            /* the greeting of the wizard's personality */
            wizard_records[0].greeting_state[wizard] = 2;
            wizard_records[0].diplomacy_message[wizard] = wizard_records[wizard].personality + 15;
        } else if (wizard_records[0].pending_proposal[wizard] != 0) {
            wizard_records[0].diplomacy_message[wizard] = 2;
        } else if (wizard_records[0].diplomacy_message[wizard] == 39 || wizard_records[0].diplomacy_message[wizard] == 30 ||
                   wizard_records[0].diplomacy_message[wizard] == 40 || wizard_records[0].diplomacy_message[wizard] == 41) {
            /* a declaration of war or a broken treaty already pending is kept */
        } else {
            diplomacy_wizard = wizard;
            lowest_interest = Lowest_Diplomacy_Interest();
            mood = wizard_records[0].hidden_relations[diplomacy_wizard] + wizard_records[0].relations[diplomacy_wizard] + lowest_interest + personality_relation_bonus[wizard_records[diplomacy_wizard].personality];
            /* BUG: counts the relations twice and is the wrong way round (Choose_Diplomacy_Opening
               refuses to talk at mood less relations <= -100): the wizard opens a talk only when its
               mood plus its relations again comes to below -100, so a friendly wizard all but never
               proposes a treaty, peace or spell exchange, and one that would refuse to talk does.
               Fixed in CP 1.60 (W082DIPL). */
            if (mood + wizard_records[0].relations[diplomacy_wizard] >= -100) {
                wizard_records[0].diplomacy_message[wizard] = 0;
            } else {
                chance = wizard_records[0].diplomacy_reaction[wizard] * 2;
                if (wizard_records[0].diplomacy_reaction[wizard] < 0) {
                    /* angered: after a threat always, else by how much */
                    if (wizard_records[0].threats[wizard] > 0 || Roll_Die(75) < abs(chance)) {
                        Consider_War_Or_Propose_Peace(wizard);
                    } else {
                        wizard_records[0].diplomacy_message[wizard] = 0;
                    }
                } else if (wizard_records[0].treaty[wizard] == 3 && Roll_Die(100) + 30 < wizard_records[0].peace_interest[wizard]) {
                    Consider_War_Or_Propose_Peace(wizard);
                } else {
                    if (wizard_records[0].threats[wizard] == 0) chance += 3;
                    if (Roll_Die(100) < chance && Roll_Die(4) == 1) {
                        /* pleased: a past threat is forgotten, else it proposes */
                        if (wizard_records[0].threats[wizard] > 0) {
                            wizard_records[0].threats[wizard] = 0;
                        } else {
                            Propose_Treaty_Or_Exchange(0, wizard);
                        }
                    } else {
                        Choose_War_Request_Target(wizard);
                    }
                }
            }
        }
        if (wizard_records[0].diplomacy_message[wizard] == 0) Consider_Treaty_Break_Or_War(0, wizard);
        if (wizard_records[0].diplomacy_message[wizard] == 0) React_To_Units_Near_Cities(wizard, 0);
    }
}

/*
 * wizard weighs turning on target (met, not at war, target's fortress standing, the human not before
 * turn 100): a Chaotic wizard may declare war outright, else, 1 in 20 each, for a Militarist or
 * Expansionist that is not Lawful and then for any, its army against target's on its fortress's
 * landmass may decide; then an ally of wizard's at war with the human or, from Normal difficulty up
 * and while the human is at war with fewer wizards than the difficulty level, a low mood may also
 * make it break its treaty or declare war (Break_Treaty_Or_Declare_War).
 */
int far Consider_Treaty_Break_Or_War(int target, int wizard)
{
    int score, num_wars, i, j, modifier;
    long target_cost, wizard_cost;
    if (debug_diplomacy) {
        /* debug_diplomacy, which the game never sets, allies every computer wizard with every other */
        for (i = 1; i < num_players; i++)
            for (j = 1; j < num_players; j++)
                if (i != j) wizard_records[i].treaty[j] = 2;
        return 0;
    }
    if (target == human_player && game_turn < 100) return 0;
    if (wizard_records[target].treaty[wizard] >= 3) return 0;
    /* the war test again, as the game's code has it */
    if (!(wizard_records[target].treaty[wizard] < 3 && wizard_records[target].contacted[wizard] == 1 && wizard_fortresses[target].active != 0)) return 0;
    /* only the human (wizard 0) has peace treaty turns to wait out */
    if (wizard_records[wizard].personality == 3 && Roll_Die(300) <= game_difficulty && (target != 0 || wizard_records[target].peace_turns[wizard] < 1)) {
        wizard_records[target].diplomacy_message[wizard] = 40;
        wizard_records[target].diplomacy_reaction[wizard] = 2000;
        Declare_War(wizard, target);
    } else {
        /* a Militarist or Expansionist that is not Lawful compares armies */
        if (Roll_Die(20) == 1 && (wizard_records[wizard].objective == 1 || wizard_records[wizard].objective == 4) && wizard_records[wizard].personality != 4 && (target != 0 || wizard_records[target].peace_turns[wizard] < 1)) {
            /* LATENT BUG: target_cost is zeroed twice and wizard_cost not at all; harmless while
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
            score = wizard_records[target].relations[wizard] + modifier + personality_relation_bonus[wizard_records[wizard].personality] + wizard_records[target].hidden_relations[wizard];
            if (score <= -150) Break_Treaty_Or_Declare_War(target, wizard);
        }
        if (Roll_Die(20) == 1 && (target != 0 || wizard_records[target].peace_turns[wizard] < 1)) {
            /* LATENT BUG: as above, wizard_cost is never zeroed here. Fixed in CP 1.60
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
            score = wizard_records[target].relations[wizard] + modifier + personality_relation_bonus[wizard_records[wizard].personality] + wizard_records[target].hidden_relations[wizard];
            if (score <= -150) Break_Treaty_Or_Declare_War(target, wizard);
        }
    }
    for (i = 1; i < num_players; i++) {
        /* BUG: tests the human's wars (wizard_records[0]), not target's: a computer wizard turns on
           another computer wizard because the human is at war with its ally */
        if (wizard_records[0].treaty[i] == 3 && wizard_records[wizard].treaty[i] == 2 && wizard_records[target].peace_turns[wizard] < 1 && Roll_Die(10) == 1 && wizard_records[wizard].treaty[target] != 2) Break_Treaty_Or_Declare_War(target, wizard);
    }
    if (game_difficulty < 2) return 0;
    /* no more wars on the human than the difficulty level; it counts the human's wars for a computer target too */
    num_wars = 0;
    for (i = 1; i < num_players; i++) if (wizard_records[0].treaty[i] >= 3) num_wars++;
    if (num_wars >= game_difficulty) return 0;
    if (wizard_records[target].relations[wizard] < -30 && wizard_records[target].peace_turns[wizard] < 1) {
        score = -wizard_records[target].relations[wizard] / 10;
        if (Roll_Die(15) <= score) Break_Treaty_Or_Declare_War(target, wizard);
    }
}

/*
 * wizard turns on target: from Normal difficulty up it may break a wizard pact (1 in 2) or alliance
 * (1 in 4), surely or more often if an Expansionist; with no treaty it declares war unless in
 * peace treaty turns. Either way the human, as target, is told by DIPLOMSG message 30, 39 or 41.
 */
int far Break_Treaty_Or_Declare_War(int target, int wizard)
{
    if (wizard_records[target].treaty[wizard] == 2 || wizard_records[target].treaty[wizard] == 1) {
        if (game_difficulty < 2) return 0;
        if ((wizard_records[target].treaty[wizard] == 2 &&
             (Roll_Die(4) == 1 || (Roll_Die(2) == 1 && wizard_records[wizard].objective == 4))) ||
            (wizard_records[target].treaty[wizard] == 1 &&
             (Roll_Die(2) == 1 || wizard_records[wizard].objective == 4))) {
            Change_Relations(-10000, target, wizard, 30, 0, 0);
            Break_Treaty(wizard, target);
            if (wizard_records[target].relations[wizard] > 30) {
                wizard_records[target].relations[wizard] = 30;
                wizard_records[wizard].relations[target] = 30;
            }
        }
    } else if (wizard_records[target].peace_turns[wizard] < 1) {
        /* 39 when the mood is already bad, 41 when it is not */
        if (wizard_records[target].relations[wizard] < 0) {
            Change_Relations(-10000, target, wizard, 39, 0, 0);
        } else {
            Change_Relations(-10000, target, wizard, 41, 0, 0);
        }
        Declare_War(wizard, target);
    }
}

/*
 * If allied with the human, on a 1 in 10 roll the wizard picks the last wizard at war with it that the
 * human has met and is not at war with (-1 none) as the wizard it asks the human to war on (message
 * code 133); then clears its diplomacy message.
 */
void far Choose_War_Request_Target(register int wizard)
{
    volatile int human;  /* volatile, as the bytes need: the game's code reloads both from the stack */
    volatile int ally;
    int target;
    register int other;
    human = 0;
    ally = wizard;
    if (wizard_records[human].treaty[ally] == 2 && Roll_Die(10) == 1) {
        target = -1;
        for (other = 0; other < num_players; other++) {
            if (other != human && other != ally && wizard_records[other].treaty[ally] == 3 &&
                wizard_records[human].contacted[other] == 1 && wizard_records[human].treaty[other] != 3)
                target = other;
        }
        wizard_records[0].war_request_target[ally] = target;
    } else {
        /* empty, kept: the game's code has the jump over it */
    }
    wizard_records[0].diplomacy_message[wizard] = 0;
}

/*
 * At each turn's end, each computer wizard with a pending diplomacy message opens the diplomacy screen
 * to give it to the human (Run_Wizard_Initiated_Diplomacy opens none for messages 1 and 54), and the
 * message is cleared. Does nothing while the human is banished (casting the Spell of Return, spell
 * 214). Returns 0 then, else nothing.
 */
int far Deliver_Diplomacy_Messages(void)
{
    int wizard;
    if (wizard_records[human_player].casting_spell == SPELL_SPELL_OF_RETURN) return 0;
    for (wizard = 1; wizard < num_players; wizard++) {
        if (wizard_records[0].diplomacy_message[wizard]) {
            diplomacy_wizard = wizard;
            Run_Wizard_Initiated_Diplomacy();
        }
        wizard_records[0].diplomacy_message[wizard] = 0;
    }
}

/*
 * wizard reacts to intruder's units, other than Settlers and Engineers, within 2 squares of one of
 * its cities on their plane (or in a tower), unless at war: under a treaty it warns (DIPLOMSG 73),
 * and the third turn running breaks the treaty (message 5); with none its mood falls a little 1 time
 * in 20.
 */
int far React_To_Units_Near_Cities(int wizard, int intruder)
{
    int unit, city, distance, found, near_city, loss;
    if (wizard_records[intruder].treaty[wizard] == 3) return 0;
    near_city = -1;
    found = 0;
    for (unit = 0; unit < unit_count && !found; unit++) {
        if (unit_list[unit].owner != intruder) continue;
        if (unit_list[unit].owner == -1) continue;
        if (unit_list[unit].owner == 5) continue;
        if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_CREATE_OUTPOST) continue;
        if (unit_types[unit_list[unit].unit_type].construction >= 1) continue;
        for (city = 0; city < city_count && !found; city++) {
            if (city_list[city].owner != wizard) continue;
            if (unit_list[unit].plane == city_list[city].plane || unit_list[unit].in_tower == 1) {
                distance = Wrapped_Distance(unit_list[unit].x, unit_list[unit].y, city_list[city].x, city_list[city].y, 60);
                if (distance < 3) {
                    near_city = city;
                    found = 1;
                }
            }
        }
    }
    if (near_city != -1) {
        if (wizard_records[intruder].treaty[wizard] == 2 || wizard_records[intruder].treaty[wizard] == 1) {
            if (wizard_records[intruder].border_warnings[wizard] == 0) {
                loss = Roll_Die(5);
                Change_Relations(-loss, intruder, wizard, 73, near_city, 0);
                wizard_records[intruder].border_warnings[wizard] = 1;
            } else if (wizard_records[intruder].border_warnings[wizard] == 1) {
                wizard_records[intruder].border_warnings[wizard] = 2;
            } else {
                wizard_records[intruder].border_warnings[wizard] = 0;
                Change_Relations(-5, intruder, wizard, 5, near_city, 0);
                Break_Treaty(wizard, intruder);
                Break_Treaty(intruder, wizard);
            }
        } else {
            wizard_records[intruder].border_warnings[wizard] = 0;
            if (Roll_Die(100) < 6) {
                loss = Roll_Die(5);
                if (Roll_Die(5) == 1)
                    Change_Relations(-loss, intruder, wizard, 73, near_city, 0);
                else
                    Change_Relations(-loss, intruder, wizard, 0, near_city, 0);
            }
        }
    } else {
        wizard_records[intruder].border_warnings[wizard] = 0;
    }
}

/* Each turn, counts down every wizard's peace treaty turns toward each other wizard, to no less than 0. */
void far Count_Down_Peace_Turns(void)
{
    register int player, other;
    for (player = 0; player < num_players; player++) {
        for (other = 0; other < num_players; other++) {
            if (player != other) {
                /* not --, which compiles to other bytes */
                wizard_records[player].peace_turns[other] -= 1;
                if (wizard_records[player].peace_turns[other] < 0)
                    wizard_records[player].peace_turns[other] = 0;
            }
        }
    }
}

/* Each turn, raises every wizard's treaty, spell exchange and peace interest toward each other wizard by 10 while below 100. */
void far Raise_Diplomacy_Interests(void)
{
    register int player, other;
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

