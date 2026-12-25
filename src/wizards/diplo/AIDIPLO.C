/*
 * The computer wizards' side of diplomacy with the human: the proposals, threats and declarations
 * of war they open a talk with, the turn's end recovery of their interest in talks, and the rolls
 * that weigh one wizard's army or population against another's.
 */
#include "GLOBALS.H"
/*
 * wizard picks a proposal to make target (the human; its one caller passes 0): a wizard pact,
 * an alliance or a spell exchange, sweetening a pact or alliance now and
 * then with gold or a spell as an incentive. Returns 0 on an early exit, else nothing.
 * Changed in CP 1.60 (W095DIPL): the computer's offers to the human player are reworked: a Wizard's
 * Pact or Alliance comes on a roll of its relations, hidden relations, personality and Treaty
 * Interest, a Wizard's Pact also when the player's army outweighs its own by half, and a spell
 * trade asks for a spell worth no more than its relations allow.
 * Changed in CP 1.60 (W097DIPL): the computer adds gold or a spell to a treaty offer on a roll by
 * the armies instead of the populations, a quarter of the time, three in four of those gold of 20
 * to 200 plus an eighth of its treasury.
 * Changed in CP 1.60 (W574DIPL): the Wizard's Pact offered for the player's larger army needs
 * relations plus hidden relations above -50, not relations alone.
 */
int far Propose_Treaty_Or_Exchange(int target, int player)
{
    int proposal;      /* PROPOSAL_ constants */
    int mood, roll, enemy, unused_gold, price_divisor, found, min_cost, bonus, interest;
    int i, wizard = player;

    /* BUG: a computer wizard at war with the human may still propose a spell exchange. The test
       reads wizard_records[PLAYER_HUMAN].diplomacy_reaction[0], the human's reaction to itself and always 0,
       where [wizard] is meant, and joins its halves with && where || is meant, so only a wizard
       that has not met the human, or that the human has not met, is stopped; the treaty test and
       Empty_Wizard_Refuses_Offers never run. */
    if ((wizard_records[human_player].contacted[wizard] == 0 || wizard_records[wizard].contacted[human_player] == 0) &&
        (wizard_records[PLAYER_HUMAN].diplomacy_reaction[PLAYER_HUMAN] == 0 ||
        wizard_records[PLAYER_HUMAN].treaty[wizard] >= TREATY_WAR ||
        Empty_Wizard_Refuses_Offers(wizard) == 1)) {
        wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
        return 0;
    }
    /* a message already pending is kept half the time */
    if (wizard_records[target].diplomacy_message[wizard] != MESSAGE_NONE && Roll_Die(2) == 1) return 0;
    proposal = PROPOSAL_NONE;
    bonus = 0;
    mood = wizard_records[target].hidden_relations[wizard] + wizard_records[target].relations[wizard] +
        bonus + personality_relation_bonus[wizard_records[wizard].personality];
    if (wizard_records[target].treaty[wizard] == TREATY_NONE && wizard_records[target].relations[wizard] > 15) {
        roll = mood + Roll_Die(100) + wizard_records[target].treaty_interest[wizard];
        if (roll >= 50) proposal = PROPOSAL_WIZARD_PACT;
    }
    if ((wizard_records[target].treaty[wizard] == TREATY_WIZARD_PACT || proposal == PROPOSAL_WIZARD_PACT) &&
        wizard_records[target].relations[wizard] > 50) {
        roll = mood + Roll_Die(100) + wizard_records[target].treaty_interest[wizard];
        if (roll >= 100) proposal = PROPOSAL_ALLIANCE;
    }
    if (proposal == PROPOSAL_NONE) {
        /* left unfinished: an enemy of wizard that the human has not met, and a gold sum, are
           picked and then never used, so no such proposal is made */
        enemy = 0;
        for (i = 1; i < num_players; i++)
            if (i != wizard && wizard_records[wizard].treaty[i] >= TREATY_WAR &&
                wizard_records[human_player].contacted[i] != 1)
                enemy = i;
        if (enemy != PLAYER_HUMAN && Roll_Die(10) == 1 && wizard_records[target].proposed_enemy[wizard] == 0) {
            List_Exchange_Spells_And_Costs(wizard, 0, 0);
            unused_gold = 0;
            if (num_tradable_spells == 0) unused_gold = (Roll_Die(3) + 1) * game_turn / 50 * 50;
        }
    }
    if (proposal == PROPOSAL_NONE) {
        roll = mood + Roll_Die(100);
        if (roll >= 25) {
            bonus = 0;
            interest = wizard_records[target].exchange_interest[wizard];
            if (interest > 0) interest = interest / 5;
            if (interest > 30) interest = 30;
            if (wizard_records[wizard].treaty[target] == TREATY_ALLIANCE) interest += 25;
            mood = wizard_records[target].hidden_relations[wizard] +
                wizard_records[target].relations[wizard] / 2 + bonus +
                personality_relation_bonus[wizard_records[wizard].personality] + interest - 125;
            /* BUG: a computer wizard proposing a spell exchange prices the human's spell it asks
               for far below its research cost, and offers in return only spells of that lower
               cost. interest - 125 is already in mood and is added again, so roll falls at least
               70 short and price_divisor grows. Fixed in CP 1.60 (W609DIPL). */
            roll = mood + Roll_Die(100) + interest - 125;
            price_divisor = roll < 0 ? abs(roll) + 100 : 20000 / (roll + 200);
            if (price_divisor < 50) price_divisor = 50;
            /* the human's spell wizard wants, and the research cost it will give for it */
            List_Exchange_Spells_And_Costs(0, wizard, 0);
            if (num_tradable_spells > 0) {
                exchange_wanted_spells[0] = tradable_spells[0];
                exchange_wanted_costs[0] = (long)tradable_spell_costs[0] * 100 / price_divisor;
                min_cost = exchange_wanted_costs[0];
                List_Exchange_Spells_And_Costs(wizard, 0, min_cost);
                found = 0;
                for (i = 0; i < num_tradable_spells; i++)
                    if (tradable_spell_costs[i] <= exchange_wanted_costs[0]) found = 1;
                if (found != 0) proposal = PROPOSAL_SPELL_EXCHANGE;
            }
        }
    }
    /* a smaller wizard on good terms seeks a pact anyway */
    if (proposal == PROPOSAL_NONE && wizard_records[PLAYER_HUMAN].relations[wizard] > 0 &&
        wizard_records[wizard].population_rating < wizard_records[PLAYER_HUMAN].population_rating &&
        wizard_records[PLAYER_HUMAN].treaty[wizard] == TREATY_NONE)
        proposal = PROPOSAL_WIZARD_PACT;
    switch (proposal) {
    case PROPOSAL_WIZARD_PACT:
        wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_PROPOSES_WIZARD_PACT; break;
    case PROPOSAL_ALLIANCE: wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_PROPOSES_ALLIANCE; break;
    case PROPOSAL_SPELL_EXCHANGE:
        if (num_tradable_spells > 0) {
            wizard_records[PLAYER_HUMAN].num_exchange_spells[wizard] = 0;
            for (i = 0; i < num_tradable_spells && i < 6; i++) {
                if (tradable_spell_costs[i] <= exchange_wanted_costs[0]) {
                    wizard_records[PLAYER_HUMAN].exchange_spells[wizard]
                        [wizard_records[PLAYER_HUMAN].num_exchange_spells[wizard]] = tradable_spells[i];
                    wizard_records[PLAYER_HUMAN].num_exchange_spells[wizard] += 1;
                }
            }
            if (wizard_records[PLAYER_HUMAN].num_exchange_spells[wizard] > 0) {
                wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_PROPOSES_SPELL_EXCHANGE;
                wizard_records[PLAYER_HUMAN].exchange_spell_wanted[wizard] = exchange_wanted_spells[0];
            }
            wizard_records[wizard].exchange_interest[PLAYER_HUMAN] = 0;
            wizard_records[PLAYER_HUMAN].exchange_interest[wizard] = 0;
        }
        break;
    }
    /* a wizard neither Maniacal nor Ruthless may add an incentive, the likelier the larger the
       human beside it: gold 3 times in 4, else a spell */
    if (wizard_records[wizard].population_rating != 0 &&
        (proposal == PROPOSAL_WIZARD_PACT || proposal == PROPOSAL_ALLIANCE) &&
        wizard_records[wizard].personality > PERSONALITY_RUTHLESS &&
        Roll_Die(100) <= wizard_records[PLAYER_HUMAN].population_rating * 30 /
        wizard_records[wizard].population_rating && Roll_Die(8) == 1) {
        if (Roll_Die(4) > 1)
            wizard_records[PLAYER_HUMAN].incentive_gold[wizard] = ((wizard_records[wizard].population_rating /
                (Roll_Die(3) + 1) + game_turn) / 25) * 25;
        else {
            List_Exchange_Spells_And_Costs(wizard, 0, 0);
            if (num_tradable_spells > 0) wizard_records[PLAYER_HUMAN].incentive_spell[wizard] = tradable_spells[0];
        }
    }
}

/*
 * wizard, angered by the human, may declare war or, after a threat, break its treaty;
 * at war, it may propose a peace treaty with gold or a spell as an incentive. Returns 0 on an early exit.
 * Changed in CP 1.60 (W096DIPL): when the computer breaks its treaty over a threat, the human
 * player gets the treaty-broken message instead of the threat's.
 * Changed in CP 1.60 (W098DIPL): a computer wizard the human player has met weighs war or a peace
 * offer every turn, not only on turns it reacts to something the human did.
 * Changed in CP 1.60 (W099DIPL): an angered computer wizard acts on a threat when its relations,
 * hidden relations, personality and half its Treaty Interest fall below a roll of 1 to 100, not 100
 * below it, and its chance of then declaring war no longer counts its personality.
 * Changed in CP 1.60 (W100DIPL): at war, a computer wizard proposes peace whenever its relations,
 * hidden relations, personality, Peace Interest and a roll of 1 to 100 reach 50, without a further
 * 1 in 8, then loses 100 Peace Interest, and adds an incentive the likelier the weaker its army
 * beside the human's: gold of 20 to 200 plus an eighth of its treasury, or a spell, at even odds.
 * Changed in CP 1.60 (W278DIPL): each threat the human has drawn adds 4 to the chance that the
 * computer declares war after the next.
 */
int far Consider_War_Or_Propose_Peace(int wizard)
{
    int mood;
    int bonus = 0;
    int roll;

    if (wizard_records[human_player].contacted[wizard] != 1 ||
        wizard_records[PLAYER_HUMAN].diplomacy_reaction[wizard] == 0) {
        wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_NONE;
        return 0;
    }
    mood = wizard_records[PLAYER_HUMAN].hidden_relations[wizard] +
        wizard_records[PLAYER_HUMAN].relations[wizard] + bonus +
        personality_relation_bonus[wizard_records[wizard].personality];
    if (wizard_records[PLAYER_HUMAN].treaty[wizard] < TREATY_WAR) {
        if (wizard_records[PLAYER_HUMAN].relations[wizard] <= -75) {
            Declare_War(wizard, 0);
            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_DECLARES_WAR;
        } else {
            roll = mood - Roll_Die(100) + wizard_records[PLAYER_HUMAN].treaty_interest[wizard];
            if (roll <= -100) {
                /* the first time only counts a threat; then, with no treaty or from the third
                   time, it may declare war, else it breaks its treaty */
                if (wizard_records[PLAYER_HUMAN].threats[wizard] > 0) {
                    wizard_records[PLAYER_HUMAN].threats[wizard] += 1;
                    if (wizard_records[PLAYER_HUMAN].threats[wizard] > 2 ||
                        wizard_records[PLAYER_HUMAN].treaty[wizard] == TREATY_NONE) {
                        if (Roll_Die(100) < -(wizard_records[PLAYER_HUMAN].diplomacy_reaction[wizard] +
                            personality_relation_bonus[wizard_records[wizard].personality] / 2)) {
                            Declare_War(wizard, 0);
                            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_DECLARES_WAR;
                            wizard_records[PLAYER_HUMAN].threats[wizard] = 1;
                        }
                    } else {
                        Break_Treaty(wizard, PLAYER_HUMAN);
                    }
                } else {
                    wizard_records[PLAYER_HUMAN].threats[wizard] = 1;
                }
            }
        }
    } else {
        roll = mood + Roll_Die(100) + wizard_records[PLAYER_HUMAN].peace_interest[wizard];
        if (roll >= 50 && Roll_Die(8) == 1) {
            wizard_records[PLAYER_HUMAN].diplomacy_message[wizard] = MESSAGE_PROPOSES_PEACE;
            /* BUG: the game stops with a divide error when a computer wizard proposes peace to a
               human whose cities hold fewer than 10,000 people. The incentive roll divides by
               wizard_records[PLAYER_HUMAN].population_rating, a tenth of the human's population in thousands
               and then 0, unchecked. */
            if (Roll_Die(100) <= wizard_records[wizard].population_rating * 30 /
                wizard_records[PLAYER_HUMAN].population_rating) {
                if (Roll_Die(4) > 1)
                    wizard_records[PLAYER_HUMAN].incentive_gold[wizard] =
                        ((wizard_records[wizard].population_rating / (Roll_Die(3) + 1) + game_turn) / 25) *
                        25;
                else {
                    List_Exchange_Spells_And_Costs(wizard, 0, 0);
                    if (num_tradable_spells > 0)
                        wizard_records[PLAYER_HUMAN].incentive_spell[wizard] = tradable_spells[0];
                }
            }
        }
    }
}

/*
 * At each turn's end, raises every wizard's treaty, spell exchange and peace interest toward each
 * computer wizard, short of final war, by 1-5 below 50 (twice below 0), holding peace interest to
 * -200..200, then clears every wizard's pending reactions, messages and offers.
 * Changed in CP 1.60 (W101DIPL): the end-of-turn changes to each wizard's interests cover its
 * interests toward the human player too, not only toward the computer wizards.
 * Changed in CP 1.60 (W609DIPL, W611FIX): at the end of each turn a wizard's Peace Interest toward
 * a wizard it is at war with changes by its personality (0 Maniacal to 5 Peaceful) less ten times
 * its own and its allies' average army strength over everyone else's, foes counted three times, and
 * otherwise no longer changes, instead of rising by 1 to 5 below 50 (twice below 0).
 */
void far Recover_Interests_Clear_Messages(void)
{
    int unused_message;
    int target;
    int other, player;

    for (player = 0; player < num_players; player++) {
        for (other = 1; other < num_players; other++) {
            if (other == player) continue;
            unused_message = wizard_records[player].diplomacy_message[other];
            if (wizard_records[player].treaty[other] == TREATY_FINAL_WAR) continue;
            if (wizard_records[player].treaty_interest[other] < 0)
                wizard_records[player].treaty_interest[other] += Roll_Die(5);
            if (wizard_records[player].treaty_interest[other] < 50)
                wizard_records[player].treaty_interest[other] += Roll_Die(5);
            if (wizard_records[player].exchange_interest[other] < 0)
                wizard_records[player].exchange_interest[other] += Roll_Die(5);
            if (wizard_records[player].exchange_interest[other] < 50)
                wizard_records[player].exchange_interest[other] += Roll_Die(5);
            if (wizard_records[player].peace_interest[other] < 0)
                wizard_records[player].peace_interest[other] += Roll_Die(5);
            if (wizard_records[player].peace_interest[other] < 50)
                wizard_records[player].peace_interest[other] += Roll_Die(5);
            if (wizard_records[player].peace_interest[other] < MIN_INTEREST)
                wizard_records[player].peace_interest[other] = MIN_INTEREST;
            if (wizard_records[player].peace_interest[other] > MAX_PEACE_INTEREST)
                wizard_records[player].peace_interest[other] = MAX_PEACE_INTEREST;
        }
    }
    for (target = 0; target < num_players; target++) {
        for (other = 0; other < num_players; other++) {
            wizard_records[other].diplomacy_reaction[target] = 0;
            wizard_records[other].diplomacy_message[target] = MESSAGE_NONE;
            if (wizard_records[other].pending_proposal[target] != 0) {
                wizard_records[other].proposed_enemy[target] = 0;
                wizard_records[other].pending_proposal[target] = 0;
            }
            wizard_records[other].num_exchange_spells[target] = 0;
            wizard_records[other].incentive_spell[target] = SPELL_NONE;
            wizard_records[other].exchange_spell_wanted[target] = SPELL_NONE;
            wizard_records[other].incentive_gold[target] = 0;
        }
    }
}

/* A stub that always returns 0: Propose_Treaty_Or_Exchange would drop its offer to a wizard for whom it returned 1. */
int far Empty_Wizard_Refuses_Offers(int unused_player)
{
    return 0;
}

/*
 * Rolls how far player's army strength (the Astrologer's) is above other's: a random 1..percent
 * by which it exceeds it, capped at 300, negative where it falls short, 0 within 1 percent.
 */
int far Unused_Roll_Army_Advantage(int player, int other)
{
    long strength, other_strength, percent;
    int advantage;

    strength = wizard_records[player].astrologer_army_strength;
    other_strength = wizard_records[other].astrologer_army_strength;
    if (strength > 3250000L) strength = 3250000L;
    if (strength == 0) strength = 1;
    if (other_strength > 3250000L) other_strength = 3250000L;
    if (other_strength == 0) other_strength = 1;
    percent = 100L * (strength - other_strength) / other_strength;
    if (percent > 300) percent = 300;
    if (percent < -300) percent = -300;
    advantage = percent;
    if (advantage == 0) return 0;
    else if (advantage < 0) return -Roll_Die(-advantage);
    else return Roll_Die(advantage);
}

/*
 * Rolls how far player's population rating is above other's: a random 1..percent by which it
 * exceeds it, capped at 300, negative where it falls short, 0 within 1 percent.
 */
int far Unused_Roll_Population_Advantage(int player, int other)
{
    long population, other_population, percent;
    int advantage;

    population = wizard_records[player].population_rating;
    other_population = wizard_records[other].population_rating;
    if (other_population > 3250000L) other_population = 3250000L;
    if (other_population == 0) other_population = 1;
    percent = 100L * (population - other_population) / other_population;
    if (percent > 300) percent = 300;
    if (percent < -300) percent = -300;
    advantage = percent;
    if (advantage == 0) return 0;
    else if (advantage < 0) return -Roll_Die(-advantage);
    else return Roll_Die(advantage);
}
