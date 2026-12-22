/*
   FUN_695A0 rolls a player's diplomatic offer to another (pact, alliance or a spell trade priced by relations), sets its reply code and may add a gold or spell tribute.
   FUN_69AFD evaluates a player's relationship and may trigger an event.
   Recover_Interests_Clear_Messages adjusts relationship values and clears per-player temporary state.
   FUN_69FAF is a stub check on a player that always returns zero.
   Roll_Army_Strength_Advantage returns a randomized signed percentage difference between two players' army strengths.
   Roll_Population_Advantage returns a randomized signed percentage difference between two players' values.
 */
#include "MOM.H"
int far FUN_695A0(int a, int player)
{
    int result, score, roll, other, amount, factor, found, threshold, bonus, adjustment;
    register int i, p = player;

    if ((wizard_records[human_player].contacted[p] == 0 || wizard_records[p].contacted[human_player] == 0) &&
        (wizard_records[0].diplomacy_reaction[0] == 0 || wizard_records[0].treaty[p] >= 3 || FUN_69FAF(p) == 1)) {
        wizard_records[0].diplomacy_message[p] = 0;
        return 0;
    }
    if (wizard_records[a].diplomacy_message[p] != 0 && Roll_Die(2) == 1) return 0;
    result = 0;
    bonus = 0;
    score = wizard_records[a].hidden_relations[p] + wizard_records[a].relations[p] + bonus + personality_relation_bonus[wizard_records[p].personality];
    if (wizard_records[a].treaty[p] == 0 && wizard_records[a].relations[p] > 15) {
        roll = score + Roll_Die(100) + wizard_records[a].treaty_interest[p];
        if (roll >= 50) result = 1;
    }
    if ((wizard_records[a].treaty[p] == 1 || result == 1) && wizard_records[a].relations[p] > 50) {
        roll = score + Roll_Die(100) + wizard_records[a].treaty_interest[p];
        if (roll >= 100) result = 2;
    }
    if (result == 0) {
        other = 0;
        for (i = 1; i < num_players; i++)
            if (i != p && wizard_records[p].treaty[i] >= 3 && wizard_records[human_player].contacted[i] != 1) other = i;
        if (other != 0 && Roll_Die(10) == 1 && wizard_records[a].f_194[p] == 0) {
            List_Exchange_Spells_And_Costs(p, 0, 0);
            amount = 0;
            if (num_tradable_spells == 0) amount = (Roll_Die(3) + 1) * game_turn / 50 * 50;
        }
    }
    if (result == 0) {
        roll = score + Roll_Die(100);
        if (roll >= 25) {
            bonus = 0;
            adjustment = wizard_records[a].exchange_interest[p];
            if (adjustment > 0) adjustment = adjustment / 5;
            if (adjustment > 30) adjustment = 30;
            if (wizard_records[p].treaty[a] == 2) adjustment += 25;
            score = wizard_records[a].hidden_relations[p] + wizard_records[a].relations[p] / 2 + bonus + personality_relation_bonus[wizard_records[p].personality] + adjustment - 125;
            roll = score + Roll_Die(100) + adjustment - 125;
            factor = roll < 0 ? abs(roll) + 100 : 20000 / (roll + 200);
            if (factor < 50) factor = 50;
            List_Exchange_Spells_And_Costs(0, p, 0);
            if (num_tradable_spells > 0) {
                exchange_wanted_spells[0] = tradable_spells[0];
                exchange_wanted_costs[0] = (long)tradable_spell_costs[0] * 100 / factor;
                threshold = exchange_wanted_costs[0];
                List_Exchange_Spells_And_Costs(p, 0, threshold);
                found = 0;
                for (i = 0; i < num_tradable_spells; i++) if (tradable_spell_costs[i] <= exchange_wanted_costs[0]) found = 1;
                if (found != 0) result = 5;
            }
        }
    }
    if (result == 0 && wizard_records[0].relations[p] > 0 && wizard_records[p].population_rating < wizard_records[0].population_rating && wizard_records[0].treaty[p] == 0) result = 1;
    switch (result) {
    case 1: wizard_records[0].diplomacy_message[p] = 45; break;
    case 2: wizard_records[0].diplomacy_message[p] = 46; break;
    case 5:
        if (num_tradable_spells > 0) {
            wizard_records[0].num_exchange_spells[p] = 0;
            for (i = 0; i < num_tradable_spells && i < 6; i++) {
                if (tradable_spell_costs[i] <= exchange_wanted_costs[0]) {
                    wizard_records[0].exchange_spells[p][wizard_records[0].num_exchange_spells[p]] = tradable_spells[i];
                    wizard_records[0].num_exchange_spells[p] = wizard_records[0].num_exchange_spells[p] + 1;
                }
            }
            if (wizard_records[0].num_exchange_spells[p] > 0) {
                wizard_records[0].diplomacy_message[p] = 48;
                wizard_records[0].exchange_spell_wanted[p] = exchange_wanted_spells[0];
            }
            wizard_records[p].exchange_interest[0] = 0;
            wizard_records[0].exchange_interest[p] = 0;
        }
        break;
    }
    if (wizard_records[p].population_rating != 0 && (result == 1 || result == 2) && wizard_records[p].personality > 1 &&
        Roll_Die(100) <= wizard_records[0].population_rating * 30 / wizard_records[p].population_rating && Roll_Die(8) == 1) {
        if (Roll_Die(4) > 1)
            wizard_records[0].incentive_gold[p] = ((wizard_records[p].population_rating / (Roll_Die(3) + 1) + game_turn) / 25) * 25;
        else {
            List_Exchange_Spells_And_Costs(p, 0, 0);
            if (num_tradable_spells > 0) wizard_records[0].incentive_spell[p] = tradable_spells[0];
        }
    }
}

int far FUN_69AFD(int player)
{
    int score;
    int bonus = 0;
    int roll;

    if (wizard_records[human_player].contacted[player] != 1 || wizard_records[0].diplomacy_reaction[player] == 0) {
        wizard_records[0].diplomacy_message[player] = 0;
        return 0;
    }
    score = wizard_records[0].hidden_relations[player] + wizard_records[0].relations[player] + bonus +
        personality_relation_bonus[wizard_records[player].personality];
    if (wizard_records[0].treaty[player] < 3) {
        if (wizard_records[0].relations[player] <= -75) {
            Declare_War(player, 0);
            wizard_records[0].diplomacy_message[player] = 39;
        } else {
            roll = score - Roll_Die(100) + wizard_records[0].treaty_interest[player];
            if (roll <= -100) {
                if (wizard_records[0].threats[player] > 0) {
                    wizard_records[0].threats[player] = wizard_records[0].threats[player] + 1;
                    if (wizard_records[0].threats[player] > 2 || wizard_records[0].treaty[player] == 0) {
                        if (Roll_Die(100) < -(wizard_records[0].diplomacy_reaction[player] + personality_relation_bonus[wizard_records[player].personality] / 2)) {
                            Declare_War(player, 0);
                            wizard_records[0].diplomacy_message[player] = 39;
                            wizard_records[0].threats[player] = 1;
                        }
                    } else {
                        Break_Treaty(player, 0);
                    }
                } else {
                    wizard_records[0].threats[player] = 1;
                }
            }
        }
    } else {
        roll = score + Roll_Die(100) + wizard_records[0].peace_interest[player];
        if (roll >= 50 && Roll_Die(8) == 1) {
            wizard_records[0].diplomacy_message[player] = 49;
            if (Roll_Die(100) <= wizard_records[player].population_rating * 30 / wizard_records[0].population_rating) {
                if (Roll_Die(4) > 1)
                    wizard_records[0].incentive_gold[player] = ((wizard_records[player].population_rating / (Roll_Die(3) + 1) + game_turn) / 25) * 25;
                else {
                    List_Exchange_Spells_And_Costs(player, 0, 0);
                    if (num_tradable_spells > 0)
                        wizard_records[0].incentive_spell[player] = tradable_spells[0];
                }
            }
        }
    }
}

/*
 * At each turn's end, raises every wizard's treaty, spell exchange and peace interest toward each
 * computer wizard, short of final war, by 1-5 below 50 (twice below 0), then clears all pending messages and offers.
 */
void far Recover_Interests_Clear_Messages(void)
{
    int message;    /* read and never used, but the bytes need the read */
    int target;
    register int other, player;

    for (player = 0; player < num_players; player++) {
        for (other = 1; other < num_players; other++) {
            if (other == player) continue;
            message = wizard_records[player].diplomacy_message[other];
            if (wizard_records[player].treaty[other] == 4) continue;
            if (wizard_records[player].treaty_interest[other] < 0) wizard_records[player].treaty_interest[other] += Roll_Die(5);
            if (wizard_records[player].treaty_interest[other] < 50) wizard_records[player].treaty_interest[other] += Roll_Die(5);
            if (wizard_records[player].exchange_interest[other] < 0) wizard_records[player].exchange_interest[other] += Roll_Die(5);
            if (wizard_records[player].exchange_interest[other] < 50) wizard_records[player].exchange_interest[other] += Roll_Die(5);
            if (wizard_records[player].peace_interest[other] < 0) wizard_records[player].peace_interest[other] += Roll_Die(5);
            if (wizard_records[player].peace_interest[other] < 50) wizard_records[player].peace_interest[other] += Roll_Die(5);
            if (wizard_records[player].peace_interest[other] < -200) wizard_records[player].peace_interest[other] = -200;
            if (wizard_records[player].peace_interest[other] > 200) wizard_records[player].peace_interest[other] = 200;
        }
    }
    for (target = 0; target < num_players; target++) {
        for (other = 0; other < num_players; other++) {
            wizard_records[other].diplomacy_reaction[target] = 0;
            wizard_records[other].diplomacy_message[target] = 0;
            if (wizard_records[other].f_248[target] != 0) {
                wizard_records[other].f_194[target] = 0;
                wizard_records[other].f_248[target] = 0;
            }
            wizard_records[other].num_exchange_spells[target] = 0;
            wizard_records[other].incentive_spell[target] = 0;
            wizard_records[other].exchange_spell_wanted[target] = 0;
            wizard_records[other].incentive_gold[target] = 0;
        }
    }
}

/* A stub that never answers yes: FUN_695A0, lacking contact, also drops its offer to a player for whom this returns 1. */
int far FUN_69FAF(int player)
{
    return 0;
}

/*
 * Rolls how far player's army strength (the Astrologer's) is above other's: a random 1..percent
 * by which it exceeds it, capped at 300, negative where it falls short, 0 if equal.
 */
int far Roll_Army_Strength_Advantage(int player, int other)
{
    long strength, other_strength, percent;
    register int advantage;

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
    /* the else chain is needed for the bytes */
    if (advantage == 0) return 0;
    else if (advantage < 0) return -Roll_Die(-advantage);
    else return Roll_Die(advantage);
}

/*
 * Rolls how far player's population rating is above other's: a random 1..percent by which it
 * exceeds it, capped at 300, negative where it falls short, 0 if equal.
 */
int far Roll_Population_Advantage(int player, int other)
{
    long population, other_population, percent;
    register int advantage;

    population = wizard_records[player].population_rating;
    other_population = wizard_records[other].population_rating;
    if (other_population > 3250000L) other_population = 3250000L;
    if (other_population == 0) other_population = 1;
    percent = 100L * (population - other_population) / other_population;
    if (percent > 300) percent = 300;
    if (percent < -300) percent = -300;
    advantage = percent;
    /* the else chain is needed for the bytes */
    if (advantage == 0) return 0;
    else if (advantage < 0) return -Roll_Die(-advantage);
    else return Roll_Die(advantage);
}

