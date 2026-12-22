/*
   FUN_E3F00 visits a player's units, choosing new orders or considering their costs based on their current orders.
   FUN_E3FE8 picks a new city_list f_1C order for `player`'s unit `unit`: a fixed order by Count_Units_At's value or chance, else a weighted pick (Pick_By_Weight) among List_Build_Choices's candidates.
   FUN_E475C selects a unit's order from weighted candidates, filtering by their properties and a random threshold.
   FUN_E4A28 compares a randomized unit cost with a player's funds and calls Buy_Production when funds exceed it.
   FUN_E4ACD picks a new city_list f_1C order for player 0's unit `unit` (none if its f_14 is 0) like FUN_E3FE8, with no random fixed order, testing Roll_Die(15) against Count_Units_At's value (never when game_turn < 20 and the value is over 1), and weighing unit_types f_14 candidates by game_turn / 30 against ai_num_transports, the count of such units on its tile.
 */
#include "MOM.H"
void far FUN_E3F00(int player)
{
    int choose;
    register int i;
    register int p = player;

    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == p) {
            choose = 0;
            if (city_list[i].producing == -4)
                choose = 1;
            if ((city_list[i].producing == 2 || city_list[i].producing == 1) && Roll_Die(6) == 1)
                choose = 1;
            if (choose == 1) {
                if (p == 5)
                    FUN_E475C(i);
                else
                    FUN_E3FE8(p, i);
            } else if (city_list[i].producing != 2 && city_list[i].producing != 1 && p != 5)
                FUN_E4A28(p, i);
        }
    }
}

int far FUN_E3FE8(int player, int unit)
{
    int a2;
    int a4;
    int count;
    int pick;
    int lucky;
    int noA;
    int tile;
    int val;
    int t12;
    int noB;
    int t16;
    int chance;
    int plane;
    int x;
    int y;
    int total;
    int busy;
    int owner;
    int targets[50];
    int weights[50];
    register int i;

    busy = 0;
    total = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            if (city_list[unit].producing == 1)
                busy++;
            total++;
        }
    }
    chance = (total / 8 - busy) * 10 + 40;
    if (player == 0)
        chance = 0;
    if (game_turn > 200)
        owner = -1;
    else
        owner = square_landmass[wizard_fortresses->plane][wizard_fortresses->y][wizard_fortresses->x];
    plane = city_list[unit].plane;
    x = city_list[unit].x;
    y = city_list[unit].y;
    List_Build_Choices(unit, &count, &a2, &a4, targets);
    tile = square_landmass[plane][y][x];
    noA = 1;
    noB = 1;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && unit_list[i].plane == plane
            && square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == tile) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x20)
                noA = 0;
            if (unit_types[unit_list[i].unit_type].construction > 0)
                noB = 0;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player && i != unit) {
            t16 = city_list[i].producing;
            if (t16 >= 100) {
                t16 = t16 - 100;
                if (unit_types[t16].abilities & 0x20)
                    noA = 0;
                if (unit_types[t16].construction > 0)
                    noB = 0;
            }
        }
    }
    val = Count_Units_At(x, y, plane);
    if (tile == owner) {
        if (Roll_Die(30) > val)
            lucky = 1;
        else
            lucky = 0;
    } else {
        if (Roll_Die(15) > val)
            lucky = 1;
        else
            lucky = 0;
        if (val > 0 && city_list[unit].buildings[0x22 - 0x1F] == -1) {
            city_list[unit].producing = 3;
            return 0;
        }
        if (val > 1 && city_list[unit].buildings[0x3F - 0x1F] == -1) {
            city_list[unit].producing = 0x20;
            return 0;
        }
        if (val > 2 && city_list[unit].buildings[0x35 - 0x1F] == -1) {
            city_list[unit].producing = 0x16;
            return 0;
        }
        if (val > 3 && city_list[unit].buildings[0x27 - 0x1F] == -1) {
            city_list[unit].producing = 8;
            return 0;
        }
        if (val > 4 && city_list[unit].buildings[0x3C - 0x1F] == -1) {
            city_list[unit].producing = 0x1D;
            return 0;
        }
    }
    if (Roll_Die(100) <= chance) {
        city_list[unit].producing = 1;
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (targets[i] >= 100) {
            weights[i] = unit_types[targets[i] - 100].cost / 10;
            weights[i] *= weights[i];
        } else {
            weights[i] = ai_building_category_weight[building_data[targets[i]].category]
                + ai_building_objective_bonus[building_data[targets[i]].category][wizard_records[player].objective];
        }
    }
    if (city_list[i].population < 5) {
        for (i = 0; i < count; i++) {
            if (targets[i] == 2)
                weights[i] *= 2;
        }
    }
    for (i = 0; i < count; i++) {
        if (targets[i] >= 100) {
            t12 = targets[i] - 100;
            if (unit_types[t12].abilities & 0x20) {
                if (noA == 1 && city_list[unit].population > 2) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[9][wizard_records[player].objective] + 10) * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[t12].construction > 0) {
                if (noB == 1) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[9][wizard_records[player].objective] + 10) * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[t12].transport_capacity > 0) {
                if (game_turn / 40 >= ai_num_transports && ai_num_transports <= 8)
                    weights[i] = weights[i] * (game_turn / 40 - ai_num_transports);
                else
                    weights[i] = 0;
            } else if (lucky == 0) {
                weights[i] = 0;
            } else {
                weights[i] = (ai_building_objective_bonus[8][wizard_records[player].objective] + 10) * weights[i] / 10;
            }
        } else if (lucky == 1) {
            weights[i] = 0;
        }
    }
    pick = Pick_By_Weight(weights, count);
    city_list[unit].producing = targets[pick];
}

void far FUN_E475C(int unit)
{
    int a2, a4, count, pick, lucky, tile;
    int targets[50];
    int weights[50];
    register int i;

    List_Build_Choices(unit, &count, &a2, &a4, targets);
    tile = square_landmass[city_list[unit].plane][city_list[unit].y][city_list[unit].x];
    if (Count_Units_At(city_list[unit].x, city_list[unit].y, city_list[unit].plane) < Roll_Die(15) + 5)
        lucky = 1;
    else
        lucky = 0;
    for (i = 0; i < count; i++) {
        if (targets[i] >= 100) {
            weights[i] = unit_types[targets[i] - 100].cost / 10;
            weights[i] *= weights[i];
        } else {
            weights[i] = ai_building_category_weight[building_data[targets[i]].category];
        }
    }
    for (i = 0; i < count; i++) {
        if (targets[i] >= 100) {
            if ((unit_types[targets[i] - 100].abilities & 0x20) || unit_types[targets[i] - 100].transport_capacity != 0 || unit_types[targets[i] - 100].construction != 0)
                weights[i] = 0;
            else if (lucky == 0)
                weights[i] = 0;
        } else if (lucky == 1)
            weights[i] = 0;
    }
    for (i = 0; i < count; i++) {
        if (targets[i] == 12) weights[i] = 0;
        if (targets[i] == 14) weights[i] = 0;
    }
    if (city_list[unit].buildings[0x22 - 0x1F] == -1)
        city_list[unit].producing = 3;
    else {
        pick = Pick_By_Weight(weights, count);
        city_list[unit].producing = targets[pick];
    }
}

void far FUN_E4A28(int player, int unit)
{
    register int u = unit;
    register int cost;

    if (city_list[u].producing >= 100) {
        if (unit_types[city_list[u].producing - 100].abilities & 0x20)
            cost = Roll_Die(4) * Get_Buy_Price(u);
        else
            cost = (Roll_Die(5) + 3) * Get_Buy_Price(u);
    } else
        cost = (Roll_Die(4) + 1) * Get_Buy_Price(u);
    if (wizard_records[player].gold > cost)
        Buy_Production(player, u);
}

int far FUN_E4ACD(int unit)
{
    int a2;
    int a4;
    int count;
    int pick;
    int lucky;
    int noA;
    int tile;
    int val;
    int t12;
    int noB;
    int t16;
    int plane;
    int x;
    int y;
    int player;
    int targets[50];
    int weights[50];
    register int i;

    if (city_list[unit].population == 0)
        return 0;
    player = 0;
    plane = city_list[unit].plane;
    x = city_list[unit].x;
    y = city_list[unit].y;
    List_Build_Choices(unit, &count, &a2, &a4, targets);
    tile = square_landmass[plane][y][x];
    noA = 1;
    noB = 1;
    ai_num_transports = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && unit_list[i].plane == plane
            && square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == tile) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x20)
                noA = 0;
            if (unit_types[unit_list[i].unit_type].construction > 0)
                noB = 0;
            if (unit_types[unit_list[i].unit_type].transport_capacity > 0)
                ai_num_transports++;
        }
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player && i != unit) {
            t16 = city_list[i].producing;
            if (t16 >= 100) {
                t16 = t16 - 100;
                if (unit_types[t16].abilities & 0x20)
                    noA = 0;
                if (unit_types[t16].construction > 0)
                    noB = 0;
            }
        }
    }
    val = Count_Units_At(x, y, plane);
    if (Roll_Die(15) > val)
        lucky = 1;
    else
        lucky = 0;
    if (game_turn < 20 && val > 1)
        lucky = 0;
    if (val > 0 && city_list[unit].buildings[0x22 - 0x1F] == -1) {
        city_list[unit].producing = 3;
        return 0;
    }
    if (val > 1 && city_list[unit].buildings[0x3F - 0x1F] == -1) {
        city_list[unit].producing = 0x20;
        return 0;
    }
    if (val > 2 && city_list[unit].buildings[0x35 - 0x1F] == -1) {
        city_list[unit].producing = 0x16;
        return 0;
    }
    if (val > 3 && city_list[unit].buildings[0x27 - 0x1F] == -1) {
        city_list[unit].producing = 8;
        return 0;
    }
    if (val > 4 && city_list[unit].buildings[0x3C - 0x1F] == -1) {
        city_list[unit].producing = 0x1D;
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (targets[i] >= 100) {
            weights[i] = unit_types[targets[i] - 100].cost / 10;
            weights[i] *= weights[i];
        } else {
            weights[i] = ai_building_category_weight[building_data[targets[i]].category]
                + ai_building_objective_bonus[building_data[targets[i]].category][wizard_records[player].objective];
        }
    }
    if (city_list[i].population < 5) {
        for (i = 0; i < count; i++) {
            if (targets[i] == 2)
                weights[i] *= 2;
        }
    }
    for (i = 0; i < count; i++) {
        if (targets[i] >= 100) {
            t12 = targets[i] - 100;
            if (unit_types[t12].abilities & 0x20) {
                if (noA == 1 && city_list[unit].population > 2) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[9][wizard_records[player].objective] + 10) * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[t12].construction > 0) {
                if (noB == 1) {
                    if (game_turn < 50)
                        weights[i] = weights[i] * 3 / 2;
                    weights[i] = (ai_building_objective_bonus[9][wizard_records[player].objective] + 10) * weights[i] / 10;
                } else {
                    weights[i] = 0;
                }
            } else if (unit_types[t12].transport_capacity > 0) {
                if (game_turn / 30 >= ai_num_transports && ai_num_transports <= 10)
                    weights[i] = weights[i] * (game_turn / 30 - ai_num_transports);
                else
                    weights[i] = 0;
            } else if (lucky == 0) {
                weights[i] = 0;
            } else {
                weights[i] = (ai_building_objective_bonus[8][wizard_records[player].objective] + 10) * weights[i] / 10;
            }
        } else if (lucky == 1) {
            weights[i] = 0;
        }
    }
    pick = Pick_By_Weight(weights, count);
    city_list[unit].producing = targets[pick];
}

