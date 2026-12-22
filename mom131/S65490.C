/* * FUN_6551B: per turn, randomly calls FUN_65F71 to nudge pairs with wizard_records f_158 1 or 2, penalizes entries whose wizard_records f_35E is below player 0's, and (on even game_turn) all wizard_records f_128 pairs when unowned city_list records exceed (land_size+1)*3; drifts wizard_records f_152 of pairs with wizard_records f_15E 0 toward wizard_records f_182 by 0..1 (down only every 10th game_turn), clamps it to -100..100 and mirrors it, zeroing the diagonal.
   * FUN_6593A: picks the last i (1..num_players-1, not diplomacy_wizard) with wizard_records f_158 of diplomacy_wizard/i at 3 or more and wizard_records[0].f_158[i] 2 (returns 1 if none), sets cur_message to 0x2F, wizard_records f_1A6 of diplomacy_wizard to i and message_variant to -1; if FUN_67DB6 succeeds lowers wizard_records f_152 of diplomacy_wizard by 6..11, sets it both ways to -100 and returns 0, else calls FUN_66736(0, i) and returns 1.
   * FUN_65A1E: sums wizard_records f_12E/f_13A/f_146 (by k), wizard_records f_1A0, f_152, personality_relation_bonus, FUN_0FFA8(100) and a Fortress_Landmass_Unit_Costs ratio term, minus p, for entry diplomacy_wizard; lowers the k value, stores the sum in last_acceptance_score and returns 0..3 by how low it is.
   * FUN_65CBF: calls FUN_BE765(a, b, 0), then FUN_64E3C when a is human_player.
   * FUN_65CE3: for every i (1..num_players-1) and j, k above i where wizard_records f_158 of j/k is 3 and of i/j and i/k is 2, calls FUN_66736(i, j) and FUN_66736(i, k).
   * Set_Treaty: sets the treaty between two wizards both ways, ends their hostility, and clears their unit orders when the player is one of them.
   * FUN_65DE2: makes peace between a and b: Set_Treaty(a, b, 0), raises wizard_records f_152 of a/b by 40 (capped at 100, mirrored), sets wizard_records f_4B0 of player 0 toward the other to 7..12, calls Remove_City_Spells_Between(a, b), clears f_49E both ways, sets f_4AA of a and b to 15..24 and calls AI_Clear_Unit_Orders on both when either is human_player.
   * FUN_65F71: unless wizard_records f_128 of a/b is 0, changes b's wizard_records f_152 opinion of a by v (scaled by that opinion, wizard_records f_18 of b, f_74 of a and game_turn/game_difficulty, clamped to -100..100), adds it to wizard_records f_12E/f_146 and f_13A of the pair, maybe calls FUN_6652C(a, b) when e is 10, records the largest change toward player 0 in wizard_records f_15E/f_16A/f_170/f_17C (v -10000 forces it; with g_4C44 3 only a random record for b 0), caps wizard_records f_152 by wizard_records f_158, sets wizard_records f_49E and f_4AA of b; returns 0 on the early exits.
   * FUN_6652C: sets wizard_records f_188 of a/b (b/a) to 1 when a (b) is 0; unless a or b is above 5 or wizard_records f_158 of a/b is 3 or more (returns 0), calls FUN_66736(a, b), then both ways lowers wizard_records f_182 by 5, sets wizard_records f_152 to -75 minus 0..24, wizard_records f_158 and f_49E to 3, wizard_records f_12E and f_146 to -200, wizard_records f_13A to -130, and wizard_records f_4AA of b and a to 15..24.
   * FUN_66736: unless a or b is above 5 or wizard_records f_158 of b/a is 3 or more (returns 0), lowers wizard_records f_1A0 of a/b by a wizard_records f_158-based penalty (doubled when wizard_records f_18 of a is 4) and of every other i/b by 5, saves wizard_records f_158 in wizard_records f_18E and clears wizard_records f_158 and f_194 both ways, floors wizard_records f_182/f_152 at -100, sets wizard_records f_12E, f_146 and f_13A of the pair to -200 and wizard_records f_4AA of a and b to 15..24.
   * FUN_66A49: stores the count FUN_A3252(b, a, c, tradable_spells) gives in num_tradable_spells (0 and returns 0 when below 1), then sets each tradable_spell_costs[i] to Wizard_Research_Cost(b, tradable_spells[i]).
   * FUN_66AB0: offers entry diplomacy_wizard up to four gold amounts (by wizard_records f_356, those above player human_player's greyed out) via FUN_1F4B7; a paid amount comes off wizard_records[0].f_356 and raises wizard_records f_152 of diplomacy_wizard (capped at 100, mirrored); past the gold rows it lists FUN_66A49's items and a chosen one raises wizard_records f_152, f_13A and f_1A0 and is stored in wizard_records f_1B2; ends with FUN_6423A.
   * FUN_67051: groups FUN_66A49's items for entry diplomacy_wizard by each of their own FUN_66A49 lists (exchange_offers/exchange_num_offers/exchange_choice_spells), lets player human_player pick one of theirs and then one to get back via FUN_1F4B7, swaps them with FUN_65CBF and, when the one given has the lower spell_data f_1C, lowers relations twice and calls FUN_65F71(5, 0, diplomacy_wizard); else FUN_6423A(0x48, 3); always lowers relations three times more and caps wizard_records f_146 of diplomacy_wizard at 50.
   * Choose_Diplomacy_Opening: picks diplomacy_wizard's opening message by its mood with the player: a warm or cool welcome, or a refusal to talk.
   * Lowest_Diplomacy_Interest: returns the lowest of the player's treaty, exchange and peace interest with diplomacy_wizard (0 when g_4C44 is 3).
   * Clamp_Treaty_Interest: keeps every wizard's treaty interest in every other within -200..120.
   * Lower_Diplomacy_Interest: lowers one wizard's treaty, exchange and peace interest in another by 10 each.
   * Remove_City_Spells_Between: on making peace, ends every city spell either of two wizards has on the other's cities. */
#include "MOM.H"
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
   the player, a warm (0x2A) or cool (0x2B) welcome, or a refusal to talk (0x2C, mode 1). */
void far Choose_Diplomacy_Opening(void)
{
    int lowest_interest;
    int mood;

    lowest_interest = Lowest_Diplomacy_Interest();
    mood = wizard_records[0].hidden_relations[diplomacy_wizard] + wizard_records[0].relations[diplomacy_wizard] + lowest_interest + personality_relation_bonus[wizard_records[diplomacy_wizard].personality];
    if (mood - wizard_records[0].relations[diplomacy_wizard] <= -100) {
        /* an empty test of the treaty, kept: the game's code has its compare */
        if (wizard_records[0].treaty[diplomacy_wizard] >= 3) {
        } else {
        }
        cur_message = 0x2C;
        diplomacy_mode = 1;
    } else {
        if (mood > -50) {
            cur_message = 0x2A;
        } else {
            cur_message = 0x2B;
        }
        diplomacy_mode = 0;
    }
}
void far FUN_6551B(void)
{
    int v;
    int cap;
    int cnt;
    int d;
    int n0;
    int chance;
    int i;
    int j;

    for (i = 0; i < num_players; i++) {
        for (j = i + 1; j < num_players; j++) {
            if (FUN_0FFA8(2) == 1) {
                if (wizard_records[i].treaty[j] == 1) FUN_65F71(FUN_0FFA8(3), i, j, 0, 0, 0);
                if (wizard_records[i].treaty[j] == 2) FUN_65F71(FUN_0FFA8(6), i, j, 0, 0, 0);
            }
        }
    }
    n0 = wizard_records[0].astrologer_army_strength;
    if (n0 > 0) {
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].astrologer_army_strength < n0 && wizard_records[i].astrologer_army_strength > 0) {
                chance = (long)n0 * 50 / wizard_records[i].astrologer_army_strength;
                if (FUN_0FFA8(100) >= chance && FUN_0FFA8(20) == 1) FUN_65F71(-10, 0, i, 7, 0, 0);
            }
        }
    }
    if (game_turn % 2 == 0) {
        for (i = 0; i < num_players; i++) {
            cnt = 0;
            for (j = 0; j < city_count; j++) {
                if (city_list[j].owner == 0) cnt++;
            }
            if ((land_size + 1) * 3 < cnt && FUN_0FFA8(4) == 1) {
                v = FUN_0FFA8(4) * (-(cnt - (land_size + 1) * 3) / (land_size + 6 - game_difficulty)) / 3;
                v = v * 4;
                if (i != 0) v = v / 2;
                if (v < -15) v = -15;
                for (j = 1; j < num_players; j++) {
                    if (wizard_records[i].contacted[j] == 1 && wizard_records[i].treaty[j] != 2)
                        FUN_65F71(v, i, j, 14, 0, 0);
                }
            }
        }
    }
    for (i = 1; i < num_players; i++) {
        for (j = 0; j < num_players; j++) {
            if (FUN_0FFA8(105) > abs(wizard_records[i].relations[j])) {
                d = FUN_0FFA8(2);
            } else {
                d = 0;
            }
            if (j != i && wizard_records[i].diplomacy_reaction[j] == 0) {
                cap = wizard_records[i].base_relations[j];
                if (wizard_records[i].relations[j] < cap) {
                    wizard_records[i].relations[j] = wizard_records[i].relations[j] + d;
                    if (wizard_records[i].relations[j] > cap) wizard_records[i].relations[j] = cap;
                } else if (game_turn % 10 == 0) {
                    wizard_records[i].relations[j] = wizard_records[i].relations[j] - d;
                    if (wizard_records[i].relations[j] < cap) wizard_records[i].relations[j] = cap;
                }
                if (wizard_records[i].relations[j] < -100) wizard_records[i].relations[j] = -100;
                if (wizard_records[i].relations[j] > 100) wizard_records[i].relations[j] = 100;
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
int far FUN_6593A(void)
{
    int i;
    int t;
    int r;
    int best;

    best = 0;
    for (i = 1; i < num_players; i++) {
        if (i != diplomacy_wizard && wizard_records[diplomacy_wizard].treaty[i] >= 3 && wizard_records[0].treaty[i] == 2) best = i;
    }
    t = best;
    if (t == 0) return 1;
    cur_message = 0x2F;
    wizard_records[0].break_alliance_target[diplomacy_wizard] = t;
    message_variant = -1;
    r = FUN_67DB6();
    if (r != 0) {
        i = FUN_0FFA8(6) + 6;
        wizard_records[0].relations[diplomacy_wizard] -= i;
        if (wizard_records[0].relations[diplomacy_wizard] < -100) wizard_records[0].relations[diplomacy_wizard] = -100;
        wizard_records[diplomacy_wizard].relations[0] = wizard_records[0].relations[diplomacy_wizard] = -100;
        return 0;
    } else {
        FUN_66736(0, t);
    }
    return 1;
}
int far FUN_65A1E(int p, int k)
{
    int unused;
    int sum;
    int sel;
    long a;
    long c;
    int mod;
    int v;

    unused = 0;
    switch (k) {
    case 0:
        sel = wizard_records[0].treaty_interest[diplomacy_wizard];
        break;
    case 2:
        sel = wizard_records[0].peace_interest[diplomacy_wizard];
        break;
    case 3:
        sel = wizard_records[0].exchange_interest[diplomacy_wizard];
        break;
    }
    sum = wizard_records[0].hidden_relations[diplomacy_wizard] + wizard_records[0].relations[diplomacy_wizard] + personality_relation_bonus[wizard_records[diplomacy_wizard].personality] + sel;
    a = 0;
    c = 0;
    Fortress_Landmass_Unit_Costs(human_player, diplomacy_wizard, &a, &c);
    if (c > a) {
        if (a > 0) {
            mod = -(c * 100 / a) - 50;
        } else {
            mod = -50;
        }
    } else {
        if (c > 0) {
            mod = a * 100 / c - 50;
        } else {
            mod = 50;
        }
    }
    v = FUN_0FFA8(100) + sum - p + mod;
    if (wizard_records[0].treaty[diplomacy_wizard] == 2) v += 40;
    Lower_Diplomacy_Interest(0, diplomacy_wizard);
    if (k == 0) wizard_records[0].treaty_interest[diplomacy_wizard] -= FUN_0FFA8(30) + 20;
    if (k == 2) wizard_records[0].peace_interest[diplomacy_wizard] -= FUN_0FFA8(50) + 50;
    if (k == 3) wizard_records[0].exchange_interest[diplomacy_wizard] -= FUN_0FFA8(50) + 20;
    last_acceptance_score = v;
    if (v < -75) return 0;
    if (v < -50) return 1;
    if (v < 0) return 2;
    return 3;
}
/* Returns the lowest of the player's treaty, exchange and peace interest with diplomacy_wizard
   (0 when g_4C44 is 3); below -100 the wizard will not talk. */
int far Lowest_Diplomacy_Interest(void)
{
    int lowest;

    if (g_4C44 == 3) {
        lowest = -1000; /* a dead store the game has */
        return 0;
    }
    lowest = wizard_records[0].treaty_interest[diplomacy_wizard];
    if (wizard_records[0].exchange_interest[diplomacy_wizard] < lowest) lowest = wizard_records[0].exchange_interest[diplomacy_wizard];
    if (wizard_records[0].peace_interest[diplomacy_wizard] < lowest) lowest = wizard_records[0].peace_interest[diplomacy_wizard];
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
                if (wizard_records[i].treaty_interest[j] > 120) wizard_records[i].treaty_interest[j] = 120;
                if (wizard_records[i].treaty_interest[j] < -200) wizard_records[i].treaty_interest[j] = -200;
            }
        }
    }
}
void far FUN_65CBF(int a, int b)
{
    FUN_BE765(a, b, 0);
    if (a == human_player) FUN_64E3C();
}
void far FUN_65CE3(void)
{
    int i;
    int j;
    int k;

    for (i = 1; i < num_players; i++) {
        for (j = i + 1; j < num_players; j++) {
            for (k = i + 1; k < num_players; k++) {
                if (wizard_records[j].treaty[k] == 3
                    && wizard_records[i].treaty[j] == 2
                    && wizard_records[i].treaty[k] == 2) {
                    FUN_66736(i, j);
                    FUN_66736(i, k);
                }
            }
        }
    }
}
/* Sets the treaty between two wizards both ways (0 none, 1 wizard pact, 2 alliance), ends
   their hostility, and clears both wizards' unit orders when the player is one of them. */
void far Set_Treaty(int wizard, int other_wizard, int treaty)
{
    wizard_records[wizard].treaty[other_wizard] = treaty;
    wizard_records[other_wizard].treaty[wizard] = treaty;
    wizard_records[wizard].hostility[other_wizard] = 0;
    wizard_records[other_wizard].hostility[wizard] = 0;
    if (wizard == human_player || other_wizard == human_player) {
        AI_Clear_Unit_Orders(wizard);
        AI_Clear_Unit_Orders(other_wizard);
    }
}
void far FUN_65DE2(int a, int b)
{
    Set_Treaty(a, b, 0);
    wizard_records[a].relations[b] = wizard_records[a].relations[b] + 40;
    if (wizard_records[a].relations[b] > 100) wizard_records[a].relations[b] = 100;
    wizard_records[b].relations[a] = wizard_records[a].relations[b];
    if (a == 0) wizard_records[a].peace_turns[b] = FUN_0FFA8(6) + 7;
    if (b == 0) wizard_records[b].peace_turns[a] = FUN_0FFA8(6) + 7;
    Remove_City_Spells_Between(a, b);
    wizard_records[a].hostility[b] = 0;
    wizard_records[b].hostility[a] = 0;
    wizard_records[a].hostility_timer = FUN_0FFA8(10) + 15;
    wizard_records[b].hostility_timer = FUN_0FFA8(10) + 15;
    if (a == human_player || b == human_player) {
        AI_Clear_Unit_Orders(a);
        AI_Clear_Unit_Orders(b);
    }
}
/* Lowers wizard's treaty, exchange and peace interest with other_wizard by 10 each,
   after a proposal, tribute or exchange. */
void far Lower_Diplomacy_Interest(int wizard, int other_wizard)
{
    wizard_records[wizard].treaty_interest[other_wizard] -= 10;
    wizard_records[wizard].exchange_interest[other_wizard] -= 10;
    wizard_records[wizard].peace_interest[other_wizard] -= 10;
}
int far FUN_65F71(int v, int a, int b, int c, int d, int e)
{
    int orig;
    int div;

    if (wizard_records[a].contacted[b] == 0) return 0;
    if (g_4C44 == 3) {
        if (a != 0 && v < 0 && b == 0 && FUN_0FFA8(100) <= abs(v) / 10) {
            wizard_records[0].diplomacy_reaction[0] = 100;
            wizard_records[0].diplomacy_message[0] = 0x27;
            wizard_records[0].diplomacy_subject[0] = e;
            wizard_records[0].diplomacy_city[0] = d;
        }
        return 0;
    }
    if (a >= 6 || b >= 6) return 0;
    if (a == b || v == 0 || b == 0 || wizard_records[a].treaty[b] == 4
        || b > num_players || a > num_players) return 0;
    if (v == -10000) {
        if (a == 0 && c != 0) {
            wizard_records[0].diplomacy_reaction[b] = 10000;
            wizard_records[0].diplomacy_message[b] = c;
            wizard_records[0].diplomacy_subject[b] = e;
            wizard_records[0].diplomacy_city[b] = d;
        }
        return 0;
    }
    if (v > 0) {
        if (wizard_records[b].relations[a] < 0) {
            v = v * 2;
            if (wizard_records[b].relations[a] + v > 10) v = 10 - wizard_records[b].relations[a];
        } else {
            div = wizard_records[b].relations[a] / 25 + 1;
            if (div == 0) div = 1;
            v = v / div;
        }
    } else {
        if (wizard_records[b].relations[a] > 0) {
            v = v * 2;
        } else {
            div = wizard_records[b].relations[a] / -25 + 1;
            if (div == 0) div = 1;
            v = v / div;
        }
    }
    if (wizard_records[b].personality == 4 && v < 0) v = v * 2;
    if (wizard_records[b].personality == 0 && v < 0) v = v * 3 / 2;
    if (wizard_records[b].personality == 0 && v > 0) v = v * 3 / 4;
    orig = v;
    if (wizard_records[a].charismatic == 1 && v > 0) v = v * 2;
    if (wizard_records[a].charismatic == 1 && v < 0) v = v / 2;
    if (wizard_records[b].treaty[a] == 3 && c <= 14 && v < 0) {
        if (wizard_records[b].treaty[a] == 3 && a == 0) {
            wizard_records[b].peace_interest[a] += v / 4;
            wizard_records[a].peace_interest[b] -= v / 4;
        }
        v = 0;
    }
    if (a != 0 && b != 0 && v > 0 && game_turn > 200) v = v * 2;
    if (a != 0 && b != 0 && v < 0 && game_turn > 200) v = v / (game_difficulty / 2 + 1);
    if (v != 0) {
        wizard_records[b].relations[a] = wizard_records[b].relations[a] + v;
        if (wizard_records[b].relations[a] < -100) wizard_records[b].relations[a] = -100;
        if (wizard_records[b].relations[a] > 100) wizard_records[b].relations[a] = 100;
        wizard_records[b].treaty_interest[a] += v;
        wizard_records[b].exchange_interest[a] += v;
        wizard_records[a].treaty_interest[b] = wizard_records[b].treaty_interest[a];
        wizard_records[a].exchange_interest[b] = wizard_records[b].exchange_interest[a];
        if (orig < 0) {
            wizard_records[a].peace_interest[b] -= orig / 4;
            wizard_records[b].peace_interest[a] += orig / 4;
        } else {
            wizard_records[b].peace_interest[a] += orig;
        }
        if (e == 10 && FUN_0FFA8(100) < 11) FUN_6652C(a, b);
        if (a == 0 && c != 0 && abs(v) > abs(wizard_records[0].diplomacy_reaction[b])) {
            wizard_records[0].diplomacy_reaction[b] = v;
            wizard_records[0].diplomacy_message[b] = c;
            wizard_records[0].diplomacy_subject[b] = e;
            wizard_records[0].diplomacy_city[b] = d;
        }
    }
    if (wizard_records[b].treaty[a] >= 3 && wizard_records[b].relations[a] > -25)
        wizard_records[b].relations[a] = -25;
    if (wizard_records[b].treaty[a] != 2 && wizard_records[b].relations[a] > 65)
        wizard_records[b].relations[a] = 65;
    wizard_records[a].relations[b] = wizard_records[b].relations[a];
    if (wizard_records[b].treaty[a] >= 3) wizard_records[b].hostility[a] = 3;
    if (wizard_records[b].treaty[a] == 2) wizard_records[b].hostility[a] = 0;
    wizard_records[b].hostility_timer = FUN_0FFA8(10) + 15;
}
int far FUN_6652C(int a, int b)
{
    if (a == 0 && wizard_records[a].greeting_state[b] == 0) wizard_records[a].greeting_state[b] = 1;
    if (b == 0 && wizard_records[b].greeting_state[a] == 0) wizard_records[b].greeting_state[a] = 1;
    if (a > 5 || b > 5) return 0;
    if (wizard_records[a].treaty[b] >= 3) return 0;
    FUN_66736(a, b);
    wizard_records[a].base_relations[b] -= 5;
    wizard_records[b].base_relations[a] -= 5;
    wizard_records[a].relations[b] = -75 - FUN_0FFA8(25);
    wizard_records[b].relations[a] = wizard_records[a].relations[b];
    wizard_records[a].treaty[b] = 3;
    wizard_records[b].treaty[a] = 3;
    wizard_records[a].treaty_interest[b] = -200;
    wizard_records[b].treaty_interest[a] = -200;
    wizard_records[a].exchange_interest[b] = -200;
    wizard_records[b].exchange_interest[a] = -200;
    wizard_records[a].peace_interest[b] = -130;
    wizard_records[b].peace_interest[a] = -130;
    wizard_records[b].hostility[a] = 3;
    wizard_records[a].hostility[b] = 3;
    wizard_records[b].hostility_timer = FUN_0FFA8(10) + 15;
    wizard_records[a].hostility_timer = FUN_0FFA8(10) + 15;
}
int far FUN_66736(int a, int b)
{
    int pen;
    int i;

    if (b > 5 || a > 5) return 0;
    if (wizard_records[b].treaty[a] >= 3) return 0;
    pen = 0;
    if (wizard_records[a].treaty[b] == 1) pen = -10;
    if (wizard_records[a].treaty[b] == 2) pen = -20;
    if (wizard_records[a].personality == 4) pen = pen * 2;
    wizard_records[a].hidden_relations[b] -= pen;
    for (i = 0; i < num_players; i++) {
        if (i != a && i != b) wizard_records[i].hidden_relations[b] -= 5;
    }
    if (wizard_records[a].treaty[b] == 2) {
        wizard_records[a].base_relations[b] -= pen;
        if (wizard_records[a].base_relations[b] < -100) wizard_records[a].base_relations[b] = -100;
        wizard_records[b].base_relations[a] = wizard_records[a].base_relations[b];
    }
    if (pen != 0) {
        wizard_records[a].broken_treaty[b] = wizard_records[a].treaty[b];
        wizard_records[b].broken_treaty[a] = wizard_records[a].treaty[b];
        wizard_records[a].relations[b] -= FUN_0FFA8(20);
    }
    wizard_records[a].treaty[b] = 0;
    wizard_records[b].treaty[a] = 0;
    wizard_records[a].f_194[b] = 0;
    wizard_records[b].f_194[a] = 0;
    if (wizard_records[a].relations[b] < -100) wizard_records[a].relations[b] = -100;
    wizard_records[b].relations[a] = wizard_records[a].relations[b];
    wizard_records[a].treaty_interest[b] = -200;
    wizard_records[a].exchange_interest[b] = -200;
    wizard_records[a].peace_interest[b] = -200;
    wizard_records[b].treaty_interest[a] = -200;
    wizard_records[b].exchange_interest[a] = -200;
    wizard_records[b].peace_interest[a] = -200;
    wizard_records[a].hostility_timer = FUN_0FFA8(10) + 15;
    wizard_records[b].hostility_timer = FUN_0FFA8(10) + 15;
}
int far FUN_66A49(int a, int b, int c)
{
    int n;
    int i;

    num_tradable_spells = 0;
    n = 0;
    n = FUN_A3252(b, a, c, tradable_spells);
    if (n < 1) {
        num_tradable_spells = 0;
        return 0;
    }
    num_tradable_spells = n;
    for (i = 0; i < num_tradable_spells; i++) tradable_spell_costs[i] = Wizard_Research_Cost(b, tradable_spells[i]);
}
void far FUN_66AB0(void)
{
    int choice;
    int count;
    int mult;
    int v;
    long gold;
    int avail[10];
    int amounts[10];
    char buf[30];
    int i;
    int amt;

    for (i = 0; i < 10; i++) avail[i] = 1;
    gold = wizard_records[diplomacy_wizard].gold;
    if (gold > 32000) gold = 32000;
    amt = (int)gold / 25 * 25;
    if (amt < 100) {
        count = amt / 25;
        amounts[0] = 25;
        amounts[1] = 50;
        amounts[2] = 75;
        amounts[3] = 100;
    } else {
        count = 4;
        amounts[0] = amt / 4 / 25 * 25;
        amounts[1] = amt / 2 / 25 * 25;
        amounts[2] = (int)((long)amt * 3 / 4) / 25 * 25;
        amounts[3] = amt / 25 * 25;
    }
    choice = 0;
    strcpy(message_text, tribute_prompt);
    for (i = 0; i < count; i++) {
        itoa(amounts[i], buf, 10);
        strcpy(menu_options[i], "[ ");
        strcat(menu_options[i], buf);
        strcat(menu_options[i], " gold");
        if (amounts[i] > wizard_records[human_player].gold) avail[i] = 0;
    }
    strcpy(menu_options[i], "[ Spells");
    strcpy(menu_options[i + 1], "[ Forget It");
    *menu_options[i + 2] = 0;
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(0xBB);
    Set_Font_Line_Spacing(2);
    choice = FUN_1F4B7(0x26, 0x8E, 0xF5, "", menu_options[0], 100, &choice, avail, 15, 11, 0, 0, 0, -1);
    if (choice == -1) return;
    if (count + 1 == choice) return;
    if (choice < count) {
        if (wizard_records[diplomacy_wizard].astrologer_army_strength != 0) {
            mult = (choice + 1) << 2;
        } else {
            mult = 8;
        }
        i = FUN_0FFA8(3);
        v = (long)(choice + 1) * i * mult / 10;
        wizard_records[0].gold -= amounts[choice];
        Add_Gold(diplomacy_wizard, amounts[choice]);
        if (v > 100) v = 100;
        if (wizard_records[0].relations[diplomacy_wizard] + v > 100) {
            wizard_records[0].relations[diplomacy_wizard] = 100;
        } else {
            wizard_records[0].relations[diplomacy_wizard] += v;
        }
        if (wizard_records[0].relations[diplomacy_wizard] > 100) wizard_records[0].relations[diplomacy_wizard] = 100;
        wizard_records[diplomacy_wizard].relations[0] = wizard_records[0].relations[diplomacy_wizard];
        FUN_6423A(1, 3);
        return;
    }
    FUN_66A49(0, diplomacy_wizard, exchange_wanted_costs[i]);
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
        choice = FUN_1F4B7(0x26, 0x8E, 0xF5, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
        if (choice != -1 && num_tradable_spells > choice && choice < 4) {
            FUN_65CBF(diplomacy_wizard, tradable_spells[choice]);
            if (wizard_records[0].relations[diplomacy_wizard] < 0) {
                mult = 20;
            } else {
                mult = (100 - wizard_records[0].relations[diplomacy_wizard]) / 10;
            }
            v = (FUN_0FFA8(8) + FUN_0FFA8(8)) * mult / 10;
            wizard_records[0].relations[diplomacy_wizard] += v;
            if (wizard_records[0].relations[diplomacy_wizard] > 100) wizard_records[0].relations[diplomacy_wizard] = 100;
            wizard_records[diplomacy_wizard].relations[0] = wizard_records[0].relations[diplomacy_wizard];
            wizard_records[0].peace_interest[diplomacy_wizard] += v;
            if (wizard_records[0].peace_interest[diplomacy_wizard] > 200) wizard_records[0].peace_interest[diplomacy_wizard] = 200;
            wizard_records[0].hidden_relations[diplomacy_wizard] += FUN_0FFA8(8) + 2;
            if (wizard_records[0].hidden_relations[diplomacy_wizard] > 30) wizard_records[0].hidden_relations[diplomacy_wizard] = 30;
            wizard_records[0].tribute_spell[diplomacy_wizard] = tradable_spells[choice];
            FUN_6423A(1, 3);
        }
    } else {
        FUN_6423A(0x47, 3);
    }
}
void far FUN_67051(void)
{
    int choice;
    int j;
    int last;
    int theirs;
    int mine;
    int count;
    int sel;
    int bonus;
    int v;
    int t;
    char buf[30];
    int i;
    int d;

    bonus = 0;
    d = wizard_records[0].exchange_interest[diplomacy_wizard];
    if (d > 0) d = d / 5;
    if (d > 30) d = 30;
    if (wizard_records[0].treaty[diplomacy_wizard] == 2) d += 25;
    v = wizard_records[0].hidden_relations[diplomacy_wizard] + wizard_records[0].relations[diplomacy_wizard] / 2 + bonus + personality_relation_bonus[wizard_records[diplomacy_wizard].personality] * 2 + d - 125;
    t = FUN_0FFA8(100) + v;
    FUN_66A49(diplomacy_wizard, 0, 0);
    if (num_tradable_spells > 0) {
        num_exchange_wanted = num_tradable_spells;
        for (i = 0; i < num_tradable_spells; i++) {
            exchange_wanted_spells[i] = tradable_spells[i];
            exchange_wanted_costs[i] = tradable_spell_costs[i];
        }
        num_exchange_choices = 0;
        for (i = 0; i < num_exchange_wanted; i++) {
            FUN_66A49(0, diplomacy_wizard, exchange_wanted_costs[i]);
            if (num_tradable_spells > 0) {
                exchange_num_offers[num_exchange_choices] = num_tradable_spells;
                for (j = 0; j < num_tradable_spells; j++) exchange_offers[num_exchange_choices][j] = tradable_spells[j];
                exchange_choice_spells[num_exchange_choices] = exchange_wanted_spells[i];
                num_exchange_choices = num_exchange_choices + 1;
            }
        }
        Set_Redraw_Routine(FUN_63A7D, 3);
        if (num_exchange_choices > 0) {
            Lower_Diplomacy_Interest(0, diplomacy_wizard);
            wizard_records[0].exchange_interest[diplomacy_wizard] -= FUN_0FFA8(50) + 20;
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
            choice = FUN_1F4B7(0x26, 0x8E, 0xF5, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
            if (choice != -1) {
                theirs = exchange_choice_spells[choice];
                count = exchange_num_offers[choice];
                sel = choice;
                for (i = 0; i < count && i < 4; i++) {
                    strcpy(menu_options[i], "[ ");
                    Far_String_Copy(buf, 0, spell_data + exchange_offers[sel][i]);
                    strcat(menu_options[i], buf);
                }
                strcpy(menu_options[i], "[ Forget It");
                last = i;
                *menu_options[last + 1] = 0;
                choice = 0;
                strcpy(message_text, exchange_offer_prompt);
                Set_Font(1, 4, 3);
                Set_Text_Background_Color(0xBB);
                choice = FUN_1F4B7(0x26, 0x8E, 0xF5, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
                if (choice != -1 && choice != last) {
                    mine = exchange_offers[sel][choice];
                    FUN_65CBF(human_player, theirs);
                    FUN_65CBF(diplomacy_wizard, mine);
                    if (spell_data[theirs].research_cost < spell_data[mine].research_cost) {
                        Lower_Diplomacy_Interest(0, diplomacy_wizard);
                        Lower_Diplomacy_Interest(0, diplomacy_wizard);
                        FUN_65F71(5, 0, diplomacy_wizard, 0, 0, 0);
                    }
                }
            }
        } else {
            FUN_6423A(0x48, 3);
        }
    } else {
        FUN_6423A(0x48, 3);
    }
    Lower_Diplomacy_Interest(0, diplomacy_wizard);
    Lower_Diplomacy_Interest(0, diplomacy_wizard);
    Lower_Diplomacy_Interest(0, diplomacy_wizard);
    if (wizard_records[0].exchange_interest[diplomacy_wizard] > 50) wizard_records[0].exchange_interest[diplomacy_wizard] = 50;
}
/* On making peace: ends every city spell either wizard has on the other's cities. */
void far Remove_City_Spells_Between(int wizard_a, int wizard_b)
{
    char far *spells; /* signed char compares, as the game's code does */
    int city;
    int spell;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == wizard_a || city_list[city].owner == wizard_b) {
            spells = (char far *)city_list[city].city_spells;
            for (spell = 0; spell < 26; spell++) { /* one per city spell */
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

