/*
 * Queue_New_Contact_Greetings: marks each wizard the human player has newly contacted as due a greeting, with no treaty either way.
 * FUN_6885B: unless the current player's f_52 is 214, updates player 0's f_16A mood toward each other active player (from f_158, f_188, f_248, relation score and FUN_0FFA8 rolls, calling FUN_69AFD, FUN_695A0 or FUN_6903C), then calls FUN_68A41(0, i) and FUN_6911D(i, 0) while it stays 0.
 * FUN_68A41: evaluates relations between two players and may trigger diplomatic actions based on their status, relative strength and random rolls.
 * FUN_68EE4: when wizard_records[a].f_158[b] is 1 or 2 (returns 0 if game_difficulty < 2), on a FUN_0FFA8 roll (or b's f_1A of 4) calls FUN_65F71(-10000, a, b, 30, 0, 0) and FUN_66736(b, a) and caps f_152 both ways at 30; otherwise, if f_4B0[b] < 1, calls FUN_65F71 with 39 (f_152[b] < 0) or 41, then FUN_6652C(b, a).
 * FUN_6903C: may select the last player meeting relationship conditions for player 0's f_22A, then clears f_16A for the given player.
 * FUN_690DF: unless the current player's f_52 is 214, processes and clears player 0's f_16A flags for each other player.
 * FUN_6911D(a, b): unless wizard_records[b].f_158[a] is 3 (returns 0), finds a unit of a within distance 3 of an eligible city of b; if found, by f_158 1/2 steps f_254[a] 0->1->2->0 with FUN_65F71 calls (73, then 5 plus FUN_66736 both ways), otherwise clears f_254 and on a 5-in-100 roll calls FUN_65F71 with 73 or 0; with no unit clears f_254.
 * Count_Down_Peace_Turns: counts down every wizard's peace treaty turns toward each other wizard, to no less than 0.
 * Raise_Diplomacy_Interests: raises every wizard's treaty, spell exchange and peace interest toward each other wizard by 10 while below 100.
 */
#include "MOM.H"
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

int far FUN_6885B(void)
{
    int t, v;
    register int i;
    register int chance;

    if (wizard_records[human_player].casting_spell == 214) return 0;
    Clamp_Treaty_Interest();
    for (i = 1; i < num_players; i++) {
        if (wizard_fortresses[i].active == 0) {
            wizard_records[0].diplomacy_message[i] = 0;
            continue;
        }
        if (wizard_records[0].treaty[i] == 4) {
            wizard_records[0].diplomacy_message[i] = 0;
        } else if (wizard_records[0].greeting_state[i] == 1) {
            wizard_records[0].greeting_state[i] = 2;
            wizard_records[0].diplomacy_message[i] = wizard_records[i].personality + 15;
        } else if (wizard_records[0].f_248[i] != 0) {
            wizard_records[0].diplomacy_message[i] = 2;
        } else if (wizard_records[0].diplomacy_message[i] == 39 || wizard_records[0].diplomacy_message[i] == 30 ||
                   wizard_records[0].diplomacy_message[i] == 40 || wizard_records[0].diplomacy_message[i] == 41) {
        } else {
            diplomacy_wizard = i;
            t = Lowest_Diplomacy_Interest();
            v = wizard_records[0].hidden_relations[diplomacy_wizard] + wizard_records[0].relations[diplomacy_wizard] + t + personality_relation_bonus[wizard_records[diplomacy_wizard].personality];
            if (v + wizard_records[0].relations[diplomacy_wizard] >= -100) {
                wizard_records[0].diplomacy_message[i] = 0;
            } else {
                chance = wizard_records[0].diplomacy_reaction[i] * 2;
                if (wizard_records[0].diplomacy_reaction[i] < 0) {
                    if (wizard_records[0].threats[i] > 0 || FUN_0FFA8(75) < abs(chance)) {
                        FUN_69AFD(i);
                    } else {
                        wizard_records[0].diplomacy_message[i] = 0;
                    }
                } else if (wizard_records[0].treaty[i] == 3 && FUN_0FFA8(100) + 30 < wizard_records[0].peace_interest[i]) {
                    FUN_69AFD(i);
                } else {
                    if (wizard_records[0].threats[i] == 0) chance += 3;
                    if (FUN_0FFA8(100) < chance && FUN_0FFA8(4) == 1) {
                        if (wizard_records[0].threats[i] > 0) {
                            wizard_records[0].threats[i] = 0;
                        } else {
                            FUN_695A0(0, i);
                        }
                    } else {
                        FUN_6903C(i);
                    }
                }
            }
        }
        if (wizard_records[0].diplomacy_message[i] == 0) FUN_68A41(0, i);
        if (wizard_records[0].diplomacy_message[i] == 0) FUN_6911D(i, 0);
    }
}

int far FUN_68A41(int a, int b)
{
    int score, count, i, j, modifier;
    long x, y;
    if (g_4C44) {
        for (i = 1; i < num_players; i++)
            for (j = 1; j < num_players; j++)
                if (i != j) wizard_records[i].treaty[j] = 2;
        return 0;
    }
    if (a == human_player && game_turn < 100) return 0;
    if (wizard_records[a].treaty[b] >= 3) return 0;
    if (!(wizard_records[a].treaty[b] < 3 && wizard_records[a].contacted[b] == 1 && wizard_fortresses[a].active != 0)) return 0;
    if (wizard_records[b].personality == 3 && FUN_0FFA8(300) <= game_difficulty && (a != 0 || wizard_records[a].peace_turns[b] < 1)) {
        wizard_records[a].diplomacy_message[b] = 40;
        wizard_records[a].diplomacy_reaction[b] = 2000;
        FUN_6652C(b, a);
    } else {
        if (FUN_0FFA8(20) == 1 && (wizard_records[b].objective == 1 || wizard_records[b].objective == 4) && wizard_records[b].personality != 4 && (a != 0 || wizard_records[a].peace_turns[b] < 1)) {
            x = 0; x = 0;
            Fortress_Landmass_Unit_Costs(a, b, &x, &y);
            if (y > x) {
                if (x > 0) modifier = -(int)(100L * y / x) - 50;
                else modifier = -100;
            } else {
                if (y > 0) modifier = (int)(100L * x / y) - 50;
                else modifier = 100;
            }
            score = wizard_records[a].relations[b] + modifier + personality_relation_bonus[wizard_records[b].personality] + wizard_records[a].hidden_relations[b];
            if (score <= -150) FUN_68EE4(a, b);
        }
        if (FUN_0FFA8(20) == 1 && (a != 0 || wizard_records[a].peace_turns[b] < 1)) {
            x = 0; x = 0;
            Fortress_Landmass_Unit_Costs(a, b, &x, &y);
            if (y > x) {
                if (x > 0) modifier = -(int)(100L * y / x) - 50;
                else modifier = -100;
            } else {
                if (y > 0) modifier = (int)(100L * x / y) - 50;
                else modifier = 100;
            }
            score = wizard_records[a].relations[b] + modifier + personality_relation_bonus[wizard_records[b].personality] + wizard_records[a].hidden_relations[b];
            if (score <= -150) FUN_68EE4(a, b);
        }
    }
    for (i = 1; i < num_players; i++) {
        if (wizard_records[0].treaty[i] == 3 && wizard_records[b].treaty[i] == 2 && wizard_records[a].peace_turns[b] < 1 && FUN_0FFA8(10) == 1 && wizard_records[b].treaty[a] != 2) FUN_68EE4(a, b);
    }
    if (game_difficulty < 2) return 0;
    count = 0;
    for (i = 1; i < num_players; i++) if (wizard_records[0].treaty[i] >= 3) count++;
    if (count >= game_difficulty) return 0;
    if (wizard_records[a].relations[b] < -30 && wizard_records[a].peace_turns[b] < 1) {
        score = -wizard_records[a].relations[b] / 10;
        if (FUN_0FFA8(15) <= score) FUN_68EE4(a, b);
    }
}

int far FUN_68EE4(int a, int b)
{
    if (wizard_records[a].treaty[b] == 2 || wizard_records[a].treaty[b] == 1) {
        if (game_difficulty < 2) return 0;
        if ((wizard_records[a].treaty[b] == 2 &&
             (FUN_0FFA8(4) == 1 || (FUN_0FFA8(2) == 1 && wizard_records[b].objective == 4))) ||
            (wizard_records[a].treaty[b] == 1 &&
             (FUN_0FFA8(2) == 1 || wizard_records[b].objective == 4))) {
            FUN_65F71(-10000, a, b, 30, 0, 0);
            FUN_66736(b, a);
            if (wizard_records[a].relations[b] > 30) {
                wizard_records[a].relations[b] = 30;
                wizard_records[b].relations[a] = 30;
            }
        }
    } else if (wizard_records[a].peace_turns[b] < 1) {
        if (wizard_records[a].relations[b] < 0) {
            FUN_65F71(-10000, a, b, 39, 0, 0);
        } else {
            FUN_65F71(-10000, a, b, 41, 0, 0);
        }
        FUN_6652C(b, a);
    }
}

void far FUN_6903C(register int player)
{
    volatile int a;
    volatile int b;
    int found;
    register int i;
    a = 0;
    b = player;
    if (wizard_records[a].treaty[b] == 2 && FUN_0FFA8(10) == 1) {
        found = -1;
        for (i = 0; i < num_players; i++) {
            if (i != a && i != b && wizard_records[i].treaty[b] == 3 &&
                wizard_records[a].contacted[i] == 1 && wizard_records[a].treaty[i] != 3)
                found = i;
        }
        wizard_records[0].war_request_target[b] = found;
    } else {
    }
    wizard_records[0].diplomacy_message[player] = 0;
}

int far FUN_690DF(void)
{
    int i;
    if (wizard_records[human_player].casting_spell == 214) return 0;
    for (i = 1; i < num_players; i++) {
        if (wizard_records[0].diplomacy_message[i]) {
            diplomacy_wizard = i;
            FUN_67690();
        }
        wizard_records[0].diplomacy_message[i] = 0;
    }
}

int far FUN_6911D(int a, int b)
{
    int i, k, dist, found, unit, roll;
    if (wizard_records[b].treaty[a] == 3) return 0;
    unit = -1;
    found = 0;
    for (i = 0; i < unit_count && !found; i++) {
        if (unit_list[i].owner != b) continue;
        if (unit_list[i].owner == -1) continue;
        if (unit_list[i].owner == 5) continue;
        if (unit_types[unit_list[i].unit_type].abilities & 0x20) continue;
        if (unit_types[unit_list[i].unit_type].construction >= 1) continue;
        for (k = 0; k < city_count && !found; k++) {
            if (city_list[k].owner != a) continue;
            if (unit_list[i].plane == city_list[k].plane || unit_list[i].in_tower == 1) {
                dist = Wrapped_Distance(unit_list[i].x, unit_list[i].y, city_list[k].x, city_list[k].y, 60);
                if (dist < 3) {
                    unit = k;
                    found = 1;
                }
            }
        }
    }
    if (unit != -1) {
        if (wizard_records[b].treaty[a] == 2 || wizard_records[b].treaty[a] == 1) {
            if (wizard_records[b].border_warnings[a] == 0) {
                roll = FUN_0FFA8(5);
                FUN_65F71(-roll, b, a, 0x49, unit, 0);
                wizard_records[b].border_warnings[a] = 1;
            } else if (wizard_records[b].border_warnings[a] == 1) {
                wizard_records[b].border_warnings[a] = 2;
            } else {
                wizard_records[b].border_warnings[a] = 0;
                FUN_65F71(-5, b, a, 5, unit, 0);
                FUN_66736(a, b);
                FUN_66736(b, a);
            }
        } else {
            wizard_records[b].border_warnings[a] = 0;
            if (FUN_0FFA8(100) < 6) {
                roll = FUN_0FFA8(5);
                if (FUN_0FFA8(5) == 1)
                    FUN_65F71(-roll, b, a, 0x49, unit, 0);
                else
                    FUN_65F71(-roll, b, a, 0, unit, 0);
            }
        }
    } else {
        wizard_records[b].border_warnings[a] = 0;
    }
}

/* Each turn, counts down every wizard's peace treaty turns toward each other wizard, to no less than 0. */
void far Count_Down_Peace_Turns(void)
{
    register int player, other;
    for (player = 0; player < num_players; player++) {
        for (other = 0; other < num_players; other++) {
            if (player != other) {
                /* not --: the compiler needs the load, subtract and store for the bytes */
                wizard_records[player].peace_turns[other] = wizard_records[player].peace_turns[other] - 1;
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

