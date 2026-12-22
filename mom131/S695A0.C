/*
   FUN_695A0 rolls a player's diplomatic offer to another (pact, alliance or a spell trade priced by relations), sets its reply code and may add a gold or spell tribute.
   FUN_69AFD evaluates a player's relationship and may trigger an event.
   FUN_69CE8 adjusts relationship values and clears per-player temporary state.
   FUN_69FAF is a stub check on a player that always returns zero.
   FUN_69FB8 returns a randomized signed percentage difference between two players' army strengths.
   FUN_6A0CA returns a randomized signed percentage difference between two players' values.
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
    if (wizard_records[a].diplomacy_message[p] != 0 && FUN_0FFA8(2) == 1) return 0;
    result = 0;
    bonus = 0;
    score = wizard_records[a].hidden_relations[p] + wizard_records[a].relations[p] + bonus + personality_relation_bonus[wizard_records[p].personality];
    if (wizard_records[a].treaty[p] == 0 && wizard_records[a].relations[p] > 15) {
        roll = score + FUN_0FFA8(100) + wizard_records[a].treaty_interest[p];
        if (roll >= 50) result = 1;
    }
    if ((wizard_records[a].treaty[p] == 1 || result == 1) && wizard_records[a].relations[p] > 50) {
        roll = score + FUN_0FFA8(100) + wizard_records[a].treaty_interest[p];
        if (roll >= 100) result = 2;
    }
    if (result == 0) {
        other = 0;
        for (i = 1; i < num_players; i++)
            if (i != p && wizard_records[p].treaty[i] >= 3 && wizard_records[human_player].contacted[i] != 1) other = i;
        if (other != 0 && FUN_0FFA8(10) == 1 && wizard_records[a].f_194[p] == 0) {
            FUN_66A49(p, 0, 0);
            amount = 0;
            if (num_tradable_spells == 0) amount = (FUN_0FFA8(3) + 1) * game_turn / 50 * 50;
        }
    }
    if (result == 0) {
        roll = score + FUN_0FFA8(100);
        if (roll >= 25) {
            bonus = 0;
            adjustment = wizard_records[a].exchange_interest[p];
            if (adjustment > 0) adjustment = adjustment / 5;
            if (adjustment > 30) adjustment = 30;
            if (wizard_records[p].treaty[a] == 2) adjustment += 25;
            score = wizard_records[a].hidden_relations[p] + wizard_records[a].relations[p] / 2 + bonus + personality_relation_bonus[wizard_records[p].personality] + adjustment - 125;
            roll = score + FUN_0FFA8(100) + adjustment - 125;
            factor = roll < 0 ? abs(roll) + 100 : 20000 / (roll + 200);
            if (factor < 50) factor = 50;
            FUN_66A49(0, p, 0);
            if (num_tradable_spells > 0) {
                exchange_wanted_spells[0] = tradable_spells[0];
                exchange_wanted_costs[0] = (long)tradable_spell_costs[0] * 100 / factor;
                threshold = exchange_wanted_costs[0];
                FUN_66A49(p, 0, threshold);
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
        FUN_0FFA8(100) <= wizard_records[0].population_rating * 30 / wizard_records[p].population_rating && FUN_0FFA8(8) == 1) {
        if (FUN_0FFA8(4) > 1)
            wizard_records[0].incentive_gold[p] = ((wizard_records[p].population_rating / (FUN_0FFA8(3) + 1) + game_turn) / 25) * 25;
        else {
            FUN_66A49(p, 0, 0);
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
            FUN_6652C(player, 0);
            wizard_records[0].diplomacy_message[player] = 39;
        } else {
            roll = score - FUN_0FFA8(100) + wizard_records[0].treaty_interest[player];
            if (roll <= -100) {
                if (wizard_records[0].threats[player] > 0) {
                    wizard_records[0].threats[player] = wizard_records[0].threats[player] + 1;
                    if (wizard_records[0].threats[player] > 2 || wizard_records[0].treaty[player] == 0) {
                        if (FUN_0FFA8(100) < -(wizard_records[0].diplomacy_reaction[player] + personality_relation_bonus[wizard_records[player].personality] / 2)) {
                            FUN_6652C(player, 0);
                            wizard_records[0].diplomacy_message[player] = 39;
                            wizard_records[0].threats[player] = 1;
                        }
                    } else {
                        FUN_66736(player, 0);
                    }
                } else {
                    wizard_records[0].threats[player] = 1;
                }
            }
        }
    } else {
        roll = score + FUN_0FFA8(100) + wizard_records[0].peace_interest[player];
        if (roll >= 50 && FUN_0FFA8(8) == 1) {
            wizard_records[0].diplomacy_message[player] = 49;
            if (FUN_0FFA8(100) <= wizard_records[player].population_rating * 30 / wizard_records[0].population_rating) {
                if (FUN_0FFA8(4) > 1)
                    wizard_records[0].incentive_gold[player] = ((wizard_records[player].population_rating / (FUN_0FFA8(3) + 1) + game_turn) / 25) * 25;
                else {
                    FUN_66A49(player, 0, 0);
                    if (num_tradable_spells > 0)
                        wizard_records[0].incentive_spell[player] = tradable_spells[0];
                }
            }
        }
    }
}

void far FUN_69CE8(void)
{
    int value;
    int k;
    register int j, i;

    for (i = 0; i < num_players; i++) {
        for (j = 1; j < num_players; j++) {
            if (j == i) continue;
            value = wizard_records[i].diplomacy_message[j];
            if (wizard_records[i].treaty[j] == 4) continue;
            if (wizard_records[i].treaty_interest[j] < 0) wizard_records[i].treaty_interest[j] += FUN_0FFA8(5);
            if (wizard_records[i].treaty_interest[j] < 50) wizard_records[i].treaty_interest[j] += FUN_0FFA8(5);
            if (wizard_records[i].exchange_interest[j] < 0) wizard_records[i].exchange_interest[j] += FUN_0FFA8(5);
            if (wizard_records[i].exchange_interest[j] < 50) wizard_records[i].exchange_interest[j] += FUN_0FFA8(5);
            if (wizard_records[i].peace_interest[j] < 0) wizard_records[i].peace_interest[j] += FUN_0FFA8(5);
            if (wizard_records[i].peace_interest[j] < 50) wizard_records[i].peace_interest[j] += FUN_0FFA8(5);
            if (wizard_records[i].peace_interest[j] < -200) wizard_records[i].peace_interest[j] = -200;
            if (wizard_records[i].peace_interest[j] > 200) wizard_records[i].peace_interest[j] = 200;
        }
    }
    for (k = 0; k < num_players; k++) {
        for (j = 0; j < num_players; j++) {
            wizard_records[j].diplomacy_reaction[k] = 0;
            wizard_records[j].diplomacy_message[k] = 0;
            if (wizard_records[j].f_248[k] != 0) {
                wizard_records[j].f_194[k] = 0;
                wizard_records[j].f_248[k] = 0;
            }
            wizard_records[j].num_exchange_spells[k] = 0;
            wizard_records[j].incentive_spell[k] = 0;
            wizard_records[j].exchange_spell_wanted[k] = 0;
            wizard_records[j].incentive_gold[k] = 0;
        }
    }
}

/* A stub that never answers yes: FUN_695A0, lacking contact, also drops its offer to a player for whom this returns 1. */
int far FUN_69FAF(int player)
{
    return 0;
}

int far FUN_69FB8(int a, int b)
{
    long x, y, difference;
    register int value;

    x = wizard_records[a].astrologer_army_strength;
    y = wizard_records[b].astrologer_army_strength;
    if (x > 3250000L) x = 3250000L;
    if (x == 0) x = 1;
    if (y > 3250000L) y = 3250000L;
    if (y == 0) y = 1;
    difference = 100L * (x - y) / y;
    if (difference > 300) difference = 300;
    if (difference < -300) difference = -300;
    value = difference;
    if (value == 0) return 0;
    else if (value < 0) return -FUN_0FFA8(-value);
    else return FUN_0FFA8(value);
}

int far FUN_6A0CA(int a, int b)
{
    long x, y, difference;
    register int value;

    x = wizard_records[a].population_rating;
    y = wizard_records[b].population_rating;
    if (y > 3250000L) y = 3250000L;
    if (y == 0) y = 1;
    difference = 100L * (x - y) / y;
    if (difference > 300) difference = 300;
    if (difference < -300) difference = -300;
    value = difference;
    if (value == 0) return 0;
    else if (value < 0) return -FUN_0FFA8(-value);
    else return FUN_0FFA8(value);
}

