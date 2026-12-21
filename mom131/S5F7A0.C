/*
 * FUN_5F7A0 resets the random_events random-event states when g_0154 is 0; otherwise, with a turn- and difficulty-scaled chance, picks a random event (types 1-18) for a valid player and target and marks it pending in random_events.
 * FUN_600E7 processes pending game events and updates their effects and notifications.
 * FUN_60F20 returns 1 if any of the 6 players has a positive entry in its 24-byte f_482 array, else 0.
 */
#include "MOM.H"
int g_C2D8;
int g_C2DA;
int g_C2DC;
int g_C2DE;
int g_C2E0;
int g_C2E2;
int g_C2E4;
int g_C2E6;
int g_C2E8;
int g_C2EA;
int g_4A0C[19] = {1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0};
int g_4A32 = 0;
int far FUN_5F7A0(void)
{
    register int event, player;
    int chance, tries, i, scale, a, b, target, target2, c, d, count, strong, weak, n;
    int units[9];

    if (g_0154 == 0) {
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
        random_events[1].last_event_turn = 0;
        return 0;
    }
    if (random_events->last_event_turn > g_BD90) chance = 0;
    else {
        chance = g_BD90 - random_events->last_event_turn;
        if (chance < 0) chance = 0;
    }
    if (g_4A32 < 5) {
        g_4A32++;
        chance = 0;
    }
    switch (g_BD96) {
    case 0: chance = chance / 2; break;
    case 1: chance = chance * 2 / 3; break;
    case 2: chance = chance * 3 / 4; break;
    case 3: chance = chance * 4 / 5; break;
    }
    if (FUN_0FFA8(512) > chance) return;
    event = -1;
    for (tries = 0; tries < 5 && event == -1; tries++) {
        event = FUN_0FFA8(18);
        player = FUN_61475(g_4A0C[event]);
        if (player == -1) event = -1;
        if (wizard_fortresses[player].active == 0) event = -1;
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
        n = 0;
        if (random_events->good_moon_status == 2) n++;
        if (random_events->bad_moon_status == 2) n++;
        if (random_events->red_conjunction_status == 2) n++;
        if (random_events->green_conjunction_status == 2) n++;
        if (random_events->blue_conjunction_status == 2) n++;
        if (random_events->mana_short_status == 2) n++;
        if (n >= 1 && (event == 13 || event == 14 || event == 15 || event == 16 || event == 17 || event == 18))
            event = -1;
        if (event == 6 && wizard_records[player].gold < 100) event = -1;
        if (event == 1 || event == 4 || event == 5 || event == 7 || event == 8 || event == 12) {
            target = FUN_615C4(player);
            if (target == -1) event = -1;
            if (event == 4) {
                target2 = FUN_615C4(5);
                if (target2 == -1) event = -1;
            }
        }
        if (event == 4 && g_BD90 < 150) event = -1;
        if (event == 1 && g_BD90 < 150) event = -1;
        if (event == 8) {
            strong = 0;
            weak = 0;
            if (FUN_451E0(player) == target) event = -1;
            else {
                FUN_4533A(target, &count, units);
                for (i = 0; i < count && event == 8; i++) {
                    if (unit_types[unit_list[units[i]].unit_type].race >= 15) strong++;
                    else weak++;
                    if (unit_list[units[i]].hero_idx > -1) event = -1;
                }
                if (strong > weak) event = -1;
            }
        }
        if (event == 10 && FUN_C5309(player, &a, &b, &c, &d) == -1) event = -1;
        if (event == 11 && FUN_C54B8(player, &a, &b, &c, &d) == -1) event = -1;
        if (event == 3 && FUN_60F20() == 0) event = -1;
        if (event == 13 && random_events->bad_moon_status == 2) event = -1;
        if (event == 14 && random_events->good_moon_status == 2) event = -1;
        if (event == 7 && random_events->population_boom_status == 2 && random_events->population_boom_city == target) event = -1;
        if (event == 12 && random_events->plague_status == 2 && random_events->plague_city == target) event = -1;
    }
    if (event == -1) return;
    random_events->last_event_turn = g_BD90;
    g_4A32 = 0;
    switch (g_BD96) {
    case 0: scale = g_BD90 / 20; break;
    case 1: scale = g_BD90 / 18; break;
    case 2: scale = g_BD90 / 15; break;
    case 3: scale = g_BD90 / 13; break;
    case 4: scale = g_BD90 / 10; break;
    }
    switch (event) {
    case 1:
        random_events->meteor_status = 1;
        random_events->meteor_city = target;
        random_events->meteor_player = player;
        break;
    case 2:
        random_events->gift_status = 1;
        random_events->gift_player = player;
        random_events->gift_item = FUN_8D987(2, wizard_records[player].spell_books, 0);
        break;
    case 3:
        random_events->disjunction_status = 1;
        break;
    case 4:
        random_events->marriage_status = 1;
        random_events->marriage_city = target2;
        random_events->marriage_player_city = target;
        random_events->marriage_player = player;
        break;
    case 5:
        random_events->earthquake_status = 1;
        random_events->earthquake_player = player;
        random_events->earthquake_city = target;
        break;
    case 6:
        random_events->pirates_status = 1;
        random_events->pirates_player = player;
        n = (long)wizard_records[player].gold * (FUN_0FFA8(21) + 29L) / 100;
        n -= n % 10;
        random_events->pirates_gold = n;
        break;
    case 7:
        random_events->plague_status = 1;
        random_events->plague_city = target;
        random_events->plague_player = player;
        break;
    case 8:
        random_events->rebellion_status = 1;
        random_events->rebellion_city = target;
        random_events->rebellion_player = player;
        break;
    case 9:
        random_events->donation_status = 1;
        random_events->donation_player = player;
        random_events->donation_gold = FUN_0FFA8(100) * 5 + 100;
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
        random_events->population_boom_city = target;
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

void far FUN_600E7(void)
{
    register int p, i;
    int n, player;
    unsigned char *entries;
    int count, q1, q2, q3, q4, old_size, before, amount;
    int units[9];
    int other[18];
    g_C2EA = 0;
    if (random_events->meteor_status == 1 || random_events->meteor_status == 2) {
        if (city_list[random_events->meteor_city].owner == random_events->meteor_player) {
            player = random_events->meteor_player;
            g_C2E2 = 0;
            g_C2E0 = 0;
            g_C2E6 = 1;
            g_C2E4 = random_events->meteor_city;
            g_C2DE = player;
            if (player == g_BD8C) g_C2E8 = 0;
            else g_C2E8 = 4;
            random_events->meteor_status = 0;
            FUN_4533A(g_C2E4, &before, units);
            old_size = city_list[g_C2E4].population;
            g_C2DC = FUN_A48A2(g_C2E4);
            g_C2D8 = old_size - city_list[g_C2E4].population;
            FUN_4533A(g_C2E4, &count, units);
            g_C2DA = before - count;
            FUN_61010();
        } else random_events->meteor_status = 0;
    }
    if (random_events->gift_status == 1 || random_events->gift_status == 2) {
        g_C2E2 = random_events->gift_item;
        g_C2E0 = 0;
        g_C2E6 = 2;
        g_C2E4 = 0;
        g_C2DE = random_events->gift_player;
        random_events->gift_status = 0;
        if (random_events->gift_player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_61010();
        if (g_C2E8 == 0) {
            FUN_4A5D0();
            FUN_0F3DE(0, 255);
            FUN_0F3BB(0, 223);
            FUN_0F280();
            FUN_1278A();
            FUN_44927();
            FUN_0B89D(0, 0, 319, 199, 3);
            FUN_06DC3();
            FUN_127E3();
            units[0] = random_events->gift_item;
            FUN_58D6D(1, units);
        }
    }
    if (random_events->disjunction_status == 1 || random_events->disjunction_status == 2) {
        g_C2E2 = 0;
        g_C2E0 = 0;
        g_C2E6 = 3;
        g_C2E4 = 0;
        g_C2DE = 99;
        g_C2E8 = 3;
        random_events->disjunction_status = 0;
        for (i = 0; i < 6; i++) {
            entries = (unsigned char *)wizard_records[i].enchantments;
            for (n = 0; n < 24; n++)
                if ((int)entries[n] > 0) entries[n] = 0;
        }
        FUN_61010();
    }
    if (random_events->marriage_status == 1 || random_events->marriage_status == 2) {
        player = random_events->marriage_player;
        g_C2E4 = random_events->marriage_city;
        g_C2E2 = random_events->marriage_city;
        g_C2E6 = 4;
        g_C2DE = random_events->marriage_player;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        p = random_events->marriage_city;
        FUN_45534(city_list[p].x, city_list[p].y, city_list[p].plane, &count, units);
        for (i = 0; i < count; i++) {
            if (unit_list[units[i]].owner != -1)
                unit_list[units[i]].owner = player;
        }
        city_list[p].owner = player;
        city_list[p].producing = 1;
        city_list[p].production_accumulated = 0;
        city_list[p].sold_building = 0;
        if (player == g_BD8C)
            FUN_45B1F(city_list[p].x, city_list[p].y, city_list[p].plane, 3);
        FUN_BFDD7();
        FUN_95BA0(p);
        FUN_C2D99();
        FUN_C56FA();
        FUN_61010();
        random_events->marriage_status = 0;
    }
    if (random_events->earthquake_status == 1 || random_events->earthquake_status == 2) {
        player = random_events->earthquake_player;
        g_C2E6 = 5;
        g_C2DE = random_events->earthquake_player;
        g_C2E2 = 0;
        g_C2E4 = random_events->earthquake_city;
        random_events->earthquake_status = 0;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_4533A(g_C2E4, &before, units);
        old_size = city_list[g_C2E4].population;
        g_C2DC = FUN_A5DDF(g_C2E4, &amount, other);
        g_C2D8 = old_size - city_list[g_C2E4].population;
        FUN_4533A(g_C2E4, &count, units);
        g_C2DA = before - count;
        if (g_C2DA == 0 && g_C2D8 == 0 && g_C2DC == 0) {
        } else {
            FUN_61010();
            FUN_7DAF0(city_list[g_C2E4].owner, amount, other);
        }
    }
    if (random_events->pirates_status == 1 || random_events->pirates_status == 2) {
        player = random_events->pirates_player;
        g_C2E6 = 6;
        g_C2DE = random_events->pirates_player;
        g_C2E2 = random_events->pirates_gold;
        random_events->pirates_status = 0;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_61010();
        wizard_records[player].gold = wizard_records[player].gold - random_events->pirates_gold;
        if (wizard_records[player].gold < 0) wizard_records[player].gold = 0;
    }
    if (random_events->plague_status == 1 || random_events->plague_status == 2) {
        player = random_events->plague_player;
        g_C2E6 = 7;
        g_C2E4 = random_events->plague_city;
        g_C2DE = random_events->plague_player;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        if (FUN_0FFA8(10) < city_list[random_events->plague_city].population &&
            city_list[random_events->plague_city].population > 2)
            city_list[random_events->plague_city].population = city_list[random_events->plague_city].population - 1;
        if (random_events->plague_status == 1) {
            FUN_61010();
            random_events->plague_status = 2;
            random_events->plague_duration = 0;
        } else {
            if (FUN_0FFA8(20) == 1 && random_events->plague_duration > 3)
                random_events->plague_status = 0;
            random_events->plague_duration++;
            if (city_list[random_events->plague_city].population < 2) {
                random_events->plague_status = 0;
                city_list[random_events->plague_city].population = 2;
            }
            if (player == g_BD8C && random_events->plague_status == 0) {
                g_C2E8 = 1;
                FUN_61010();
            }
        }
    }
    if (random_events->rebellion_status == 1 || random_events->rebellion_status == 2) {
        player = random_events->rebellion_player;
        g_C2E4 = random_events->rebellion_city;
        g_C2DE = random_events->rebellion_player;
        g_C2E6 = 8;
        random_events->rebellion_status = 0;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        FUN_4533A(g_C2E4, &count, units);
        for (i = 0; i < count; i++) {
            if (unit_types[unit_list[units[i]].unit_type].race >= 15)
                FUN_45A73(units[i]);
            else unit_list[units[i]].owner = 5;
        }
        FUN_3E4F9(g_C2E4, 5);
        FUN_61010();
    }
    if (random_events->donation_status == 1 || random_events->donation_status == 2) {
        player = random_events->donation_player;
        g_C2E6 = 9;
        g_C2DE = random_events->donation_player;
        g_C2E2 = random_events->donation_gold;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        random_events->donation_status = 0;
        wizard_records[player].gold += g_C2E2;
        FUN_61010();
    }
    if (random_events->depletion_status == 1 || random_events->depletion_status == 2) {
        player = random_events->depletion_player;
        g_C2E6 = 10;
        g_C2DE = random_events->depletion_player;
        i = FUN_C5309(player, &q1, &q2, &q3, &q4);
        random_events->depletion_city = i;
        g_C2E4 = random_events->depletion_city;
        FUN_C56AE(q1, q2, q3);
        g_C2E2 = q4;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        random_events->depletion_status = 0;
        FUN_61010();
    }
    if (random_events->new_mine_status == 1 || random_events->new_mine_status == 2) {
        player = random_events->new_mine_player;
        g_C2E6 = 11;
        g_C2DE = random_events->new_mine_player;
        i = FUN_C54B8(player, &q1, &q2, &q3, &q4);
        random_events->new_mine_city = i;
        g_C2E4 = i;
        FUN_C565F(q1, q2, q3, q4);
        g_C2E2 = q4;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        random_events->new_mine_status = 0;
        FUN_61010();
    }
    if (random_events->population_boom_status == 1 || random_events->population_boom_status == 2) {
        player = random_events->population_boom_player;
        g_C2E6 = 12;
        g_C2DE = random_events->population_boom_player;
        g_C2E4 = random_events->population_boom_city;
        if (player == g_BD8C) g_C2E8 = 0;
        else g_C2E8 = 4;
        if (random_events->population_boom_status == 1) {
            FUN_61010();
            random_events->population_boom_status = 2;
            random_events->population_boom_duration = 0;
        } else {
            if (FUN_0FFA8(20) == 1 && random_events->population_boom_duration > 3) {
                random_events->population_boom_status = 0;
                if (player == g_BD8C) {
                    g_C2E8 = 1;
                    FUN_61010();
                }
            }
            random_events->population_boom_duration++;
        }
    }
    if (random_events->good_moon_status == 1 || random_events->good_moon_status == 2) {
        g_C2E6 = 13; g_C2DE = 99; g_C2E8 = 3;
        if (random_events->good_moon_status == 1) {
            FUN_61010(); random_events->good_moon_status = 2; random_events->good_moon_duration = 0;
        } else {
            if (FUN_0FFA8(20) <= random_events->good_moon_duration - 2 && random_events->good_moon_duration > 3) {
                random_events->good_moon_status = 0; g_C2E8 = 1; FUN_61010();
            }
            random_events->good_moon_duration++;
        }
    }
    if (random_events->bad_moon_status == 1 || random_events->bad_moon_status == 2) {
        g_C2E6 = 14; g_C2DE = 99; g_C2E8 = 3;
        if (random_events->bad_moon_status == 1) {
            FUN_61010(); random_events->bad_moon_status = 2; random_events->bad_moon_duration = 0;
        } else {
            if (FUN_0FFA8(20) <= random_events->bad_moon_duration - 2 && random_events->bad_moon_duration > 3) {
                random_events->bad_moon_status = 0; g_C2E8 = 1; FUN_61010();
            }
            random_events->bad_moon_duration++;
        }
    }
    if (random_events->red_conjunction_status == 1 || random_events->red_conjunction_status == 2) {
        g_C2E6 = 15; g_C2DE = 99; g_C2E8 = 3;
        if (random_events->red_conjunction_status == 1) {
            FUN_61010(); random_events->red_conjunction_status = 2; random_events->red_conjunction_duration = 0;
        } else {
            if (FUN_0FFA8(20) <= random_events->red_conjunction_duration - 2 && random_events->red_conjunction_duration > 3) {
                random_events->red_conjunction_status = 0; g_C2E8 = 1; FUN_61010();
            }
            random_events->red_conjunction_duration++;
        }
    }
    if (random_events->green_conjunction_status == 1 || random_events->green_conjunction_status == 2) {
        g_C2E6 = 16; g_C2DE = 99; g_C2E8 = 3;
        if (random_events->green_conjunction_status == 1) {
            FUN_61010(); random_events->green_conjunction_status = 2; random_events->green_conjunction_duration = 0;
        } else {
            if (FUN_0FFA8(20) <= random_events->green_conjunction_duration - 2 && random_events->green_conjunction_duration > 3) {
                random_events->green_conjunction_status = 0; g_C2E8 = 1; FUN_61010();
            }
            random_events->green_conjunction_duration++;
        }
    }
    if (random_events->blue_conjunction_status == 1 || random_events->blue_conjunction_status == 2) {
        g_C2E6 = 17; g_C2DE = 99; g_C2E8 = 3;
        if (random_events->blue_conjunction_status == 1) {
            FUN_61010(); random_events->blue_conjunction_status = 2; random_events->blue_conjunction_duration = 0;
        } else {
            if (FUN_0FFA8(20) <= random_events->blue_conjunction_duration - 2 && random_events->blue_conjunction_duration > 3) {
                random_events->blue_conjunction_status = 0; g_C2E8 = 1; FUN_61010();
            }
            random_events->blue_conjunction_duration++;
        }
    }
    if (random_events->mana_short_status == 1 || random_events->mana_short_status == 2) {
        g_C2E6 = 18; g_C2DE = 99; g_C2E8 = 3;
        if (random_events->mana_short_status == 1) {
            FUN_61010(); random_events->mana_short_status = 2; random_events[1].last_event_turn = 0;
        } else {
            if (FUN_0FFA8(20) <= random_events[1].last_event_turn - 2 && random_events[1].last_event_turn > 3) {
                random_events->mana_short_status = 0; g_C2E8 = 1; FUN_61010();
            }
            random_events[1].last_event_turn++;
        }
    }
}

int far FUN_60F20(void)
{
    int n;
    int i;
    unsigned char *entries;
    int found;
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        entries = (unsigned char *)wizard_records[i].enchantments;
        for (n = 0; n < 24 && found == 0; n++)
            if ((int)entries[n] > 0) found = 1;
    }
    return found;
}

