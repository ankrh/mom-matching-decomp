#include "MOM.H"
int combat_winner; /* the winning player, -1 while the combat goes on */
int city_razed; /* 1 if the city is razed */
int gold_looted;
int num_destroyed_buildings;
int *destroyed_building_list; /* building indices, 0 where none */
int population_killed; /* in thousands */
int combat_report_heading; /* which heading the combat report shows: 1-7, 12 city conquered */

/*
 * Settles a battle won by player: updates the battle_units units' f_34/f_35, recruits f_34 5 units
 * and raises f_34 4 ones as type 0xAE, moves wizard_records f_24 and g_C926 for a
 * combat_target_type 1 city, removes the dead (their heroes go to the count/list arrays or
 * Destroy_Item), recomputes survivors' f_11, adds experience to f_0E, then shows Show_Combat_Report and the
 * message_buffer report texts.
 */
void far FUN_9BCE0(int player, int count, int list, int heading)
{
    long flags;
    int owner;
    int alive;
    int exp;
    int raised;
    int joined;
    char num[10];
    int lost;
    int swap;
    int chance2;
    int chance;
    int found;
    int loss;
    int fame;
    int picks[0x24];
    register int i;
    register int j;

    fame = 0;
    combat_report_heading = heading;
    population_killed = 0;
    num_destroyed_buildings = 0;
    gold_looted = 0;
    if (player < 0 || player > 5) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player) {
                battle_units[i].status = 6;
            }
        }
    }
    *(int *)count = 0;
    exp = 0;
    raised = 0;
    joined = 0;
    swap = 0;
    if (combat_target_type == 5) {
        lair_sites[combat_target_idx].guard1_count = lair_sites[combat_target_idx].guard1_count & 0xF0;
        if ((lair_sites[combat_target_idx].guard2_count & 0xF) == 0) {
            swap = 1;
        }
        lair_sites[combat_target_idx].guard2_count = lair_sites[combat_target_idx].guard2_count & 0xF0;
    }
    alive = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].combat_spells & 2) {
            if (unit_list[battle_units[i].unit_idx].owner == player) {
                battle_units[i].owner = unit_list[battle_units[i].unit_idx].owner;
            } else {
                battle_units[i].status = 4;
            }
        }
        if (battle_units[i].owner == player) {
            if (battle_units[i].status == 3) {
                battle_units[i].status = 0;
            }
        } else if (battle_units[i].status == 3) {
            battle_units[i].status = 4;
        }
        flags = battle_units[i].combat_enchantments | unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].item_enchantments;
        if ((battle_units[i].combat_spells & 0x4000) || (battle_units[i].combat_spells & 0x2000)) {
            if (battle_units[i].owner == player) {
                battle_units[i].status = 6;
            } else if (battle_units[i].owner == combat_attacker) {
                battle_units[i].owner = combat_defender;
            } else {
                battle_units[i].owner = combat_attacker;
            }
        }
        if ((battle_units[i].status <= 4 || battle_units[i].status == 2 || battle_units[i].status == 1) &&
            ((flags & 0x40) | (battle_units[i].abilities & 0x2000))) {
            if (battle_units[i].owner == player) {
                battle_units[i].status = 0;
            }
            battle_units[i].figures = battle_units[i].max_figures;
            battle_units[i].front_figure_damage = 0;
        }
        if (battle_units[i].status == 1) {
            owner = battle_units[i].owner;
            unit_list[battle_units[i].unit_idx].x = wizard_records[owner].summoning_circle_x;
            unit_list[battle_units[i].unit_idx].y = wizard_records[owner].summoning_circle_y;
            unit_list[battle_units[i].unit_idx].plane = wizard_records[owner].summoning_circle_plane;
            unit_list[battle_units[i].unit_idx].finished = 1;
            Make_Room_In_Group(battle_units[i].unit_idx);
            battle_units[i].status = 0;
            if (owner == player && owner == combat_attacker) {
                unit_list[battle_units[i].unit_idx].owner = 100;
            }
        }
        if (battle_units[i].owner == player && battle_units[i].status == 0) {
            alive++;
        }
    }
    Resolve_Fleeing_Units(player);
    g_C926 = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != player && battle_units[i].status == 5 && battle_units[i].race != 0x14 &&
            unit_list[battle_units[i].unit_idx].hero_idx == -1 && alive < 9) {
            battle_units[i].figures = battle_units[i].max_figures;
            battle_units[i].front_figure_damage = 0;
            unit_list[battle_units[i].unit_idx].x = combat_x;
            unit_list[battle_units[i].unit_idx].y = combat_y;
            unit_list[battle_units[i].unit_idx].plane = combat_plane;
            unit_list[battle_units[i].unit_idx].owner = player;
            unit_list[battle_units[i].unit_idx].mutations = unit_list[battle_units[i].unit_idx].mutations | 0x20;
            battle_units[i].owner = player;
            battle_units[i].status = 0;
            joined++;
            alive++;
            exp += 2;
        }
        if (wizard_records[player].enchantments[2] > 0 && battle_units[i].status == 4 && battle_units[i].race < 0xF &&
            unit_list[battle_units[i].unit_idx].hero_idx == -1 && alive < 9) {
            if (battle_units[i].owner != player) {
                exp += 2;
            }
            raised++;
            unit_list[battle_units[i].unit_idx].unit_type = 0xAE;
            unit_list[battle_units[i].unit_idx].owner = player;
            unit_list[battle_units[i].unit_idx].experience = 0;
            unit_list[battle_units[i].unit_idx].level = 0;
            unit_list[battle_units[i].unit_idx].x = combat_x;
            unit_list[battle_units[i].unit_idx].y = combat_y;
            unit_list[battle_units[i].unit_idx].plane = combat_plane;
            battle_units[i].figures = unit_types[0xAE].figures;
            battle_units[i].max_figures = unit_types[0xAE].figures;
            battle_units[i].front_figure_damage = 0;
            battle_units[i].status = 0;
            alive++;
        }
    }
    if (combat_target_type == 1) {
        population_killed = 0;
        num_destroyed_buildings = 0;
        if (player == combat_attacker) {
            if (combat_defender != 5) {
                wizard_records[combat_defender].fame -= city_list[combat_target_idx].size;
                if (wizard_records[combat_defender].fame < 0) {
                    wizard_records[combat_defender].fame = 0;
                }
            }
            if (combat_defender == 0) {
                g_C926 -= city_list[combat_target_idx].size;
            }
            if (city_list[combat_target_idx].population == 0) {
                city_razed = 1;
            } else if (player == 0) {
                if (raze_city == 1) {
                    i = Ask_Raze_City("Do you wish to completely destroy this city?");
                    if (i == 0) {
                        city_razed = 1;
                    }
                }
            } else if (player < num_players) {
                city_razed = Computer_Should_Raze_City(player, combat_target_idx);
            }
            if (city_razed == 0) {
                gold_looted = city_list[combat_target_idx].size - 2;
                if (gold_looted < 0) {
                    gold_looted = 0;
                }
                wizard_records[player].fame = wizard_records[player].fame + gold_looted;
                if (player == 0) {
                    g_C926 += gold_looted;
                }
                gold_looted = 0;
                gold_looted = Get_City_Loot_Gold(combat_target_idx);
                if (player < num_players) {
                    Add_Gold(player, gold_looted);
                }
                if (city_list[combat_target_idx].owner < num_players) {
                    wizard_records[combat_defender].gold -= gold_looted;
                }
            } else {
                gold_looted = city_list[combat_target_idx].size;
                if (player == 0) {
                    g_C926 -= gold_looted;
                }
                wizard_records[player].fame -= gold_looted;
                if (wizard_records[player].fame < 0) {
                    wizard_records[player].fame = 0;
                }
                gold_looted = Get_City_Loot_Gold(combat_target_idx);
                if (city_list[combat_target_idx].owner < num_players) {
                    wizard_records[combat_defender].gold -= gold_looted;
                }
                for (i = 3; i < 0x24; i++) {
                    if (city_list[combat_target_idx].buildings[i] > -1) {
                        gold_looted += building_data[i].cost / 10;
                    }
                }
                if (player < num_players) {
                    Add_Gold(player, gold_looted);
                }
            }
        } else {
            gold_looted = 0;
        }
        if (city_list[combat_target_idx].population != 0) {
            chance = collateral_damage * 2;
            if (player == combat_attacker) {
                if (player == 5) {
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].owner == 5) {
                            if (battle_units[i].abilities & 1) {
                                found = 1;
                            } else {
                                found = 0;
                            }
                            break;
                        }
                    }
                    if (found == 1) {
                        chance += 50;
                        active_battle_unit = FUN_9E087();
                    } else {
                        active_battle_unit = 0x29B;
                    }
                } else {
                    chance += 10;
                }
            }
            if (chance > 50) {
                chance = 50;
            }
            j = 0;
            for (i = 0; i < city_list[combat_target_idx].population - 1; i++) {
                if (Roll_Die(100) <= chance) {
                    j++;
                }
            }
            for (i = 0; i < 0x24; i++) {
                picks[i] = 0;
            }
            chance2 = collateral_damage;
            if (player == combat_attacker) {
                if (player == 5) {
                    chance2 += 50;
                } else {
                    chance2 += 10;
                }
            }
            if (chance2 > 75) {
                chance2 = 75;
            }
            if (active_battle_unit != 0x29C) {
                Damage_City(combat_target_idx, j, chance2, picks);
            }
            if (player != combat_defender) {
                for (i = 0; i < num_production_reports; i++) {
                    if (production_reports[i].city == combat_target_idx) {
                        for (j = i; j < num_production_reports; j++) {
                            production_reports[j].city = production_reports[j + 1].city;
                        }
                        num_production_reports = num_production_reports - 1;
                    }
                }
            }
            num_destroyed_buildings = 0;
            for (i = 0; i < 0x24; i++) {
                if (picks[i] > 0) {
                    num_destroyed_buildings++;
                }
            }
            population_killed = j;
            destroyed_building_list = picks;
        }
    }
    for (i = 0; i < num_battle_units; i++) {
        if (combat_target_type == 5 && player == 5 && battle_units[i].owner == 5 && battle_units[i].status == 0) {
            if ((int)unit_list[battle_units[i].unit_idx].unit_type == lair_sites[combat_target_idx].guard1_unit_type) {
                lair_sites[combat_target_idx].guard1_count = lair_sites[combat_target_idx].guard1_count + 1;
                battle_units[i].status = 4;
            } else if ((int)unit_list[battle_units[i].unit_idx].unit_type == lair_sites[combat_target_idx].guard2_unit_type) {
                lair_sites[combat_target_idx].guard2_count = lair_sites[combat_target_idx].guard2_count + 1;
                battle_units[i].status = 4;
            } else if (swap == 1) {
                lair_sites[combat_target_idx].guard2_unit_type = unit_list[battle_units[i].unit_idx].unit_type;
                lair_sites[combat_target_idx].guard2_count = lair_sites[combat_target_idx].guard2_count + 0x11;
                battle_units[i].status = 4;
                swap = 0;
            } else {
                battle_units[i].status = 4;
            }
        }
        loss = 0;
        if (battle_units[i].status > 0 || unit_list[battle_units[i].unit_idx].plane == 9 ||
            (unit_list[battle_units[i].unit_idx].owner == 5 && combat_target_type != 0 &&
             (combat_target_type != 1 || (battle_units[i].abilities & 1)))) {
            if (battle_units[i].owner != player) {
                exp += 2;
                if (unit_types[unit_list[battle_units[i].unit_idx].unit_type].cost >= 600) {
                    fame = 1;
                }
            }
            if (battle_units[i].owner == combat_defender && unit_list[battle_units[i].unit_idx].plane != 9) {
                if (unit_list[battle_units[i].unit_idx].hero_idx > -1) {
                    loss += 20;
                } else {
                    loss += Roll_Die(20);
                }
                if (battle_units[i].construction > 0 || (battle_units[i].abilities & 0x20)) {
                    loss += Roll_Die(10);
                }
            }
            if (unit_list[battle_units[i].unit_idx].hero_idx > -1) {
                for (j = 0; j < 3; j++) {
                    if (wizard_records[unit_list[battle_units[i].unit_idx].owner].heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j] > -1) {
                        if (battle_units[i].status == 6) {
                            Destroy_Item(wizard_records[unit_list[battle_units[i].unit_idx].owner].heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j]);
                        } else if (*(int *)count < 18) {
                            ((int *)list)[*(int *)count] = wizard_records[unit_list[battle_units[i].unit_idx].owner].heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j];
                            *(int *)count = *(int *)count + 1;
                        } else {
                            Destroy_Item(wizard_records[unit_list[battle_units[i].unit_idx].owner].heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j]);
                        }
                    }
                    wizard_records[unit_list[battle_units[i].unit_idx].owner].heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j] = -1;
                }
                if (battle_units[i].owner != player) {
                    if (battle_units[i].owner == 0) {
                        g_C926 -= (unit_list[battle_units[i].unit_idx].level + 1) / 2;
                    }
                    wizard_records[battle_units[i].owner].fame -= (unit_list[battle_units[i].unit_idx].level + 1) / 2;
                }
            }
            Remove_Unit(battle_units[i].unit_idx,
                      battle_units[i].status == 6 || (unit_list[battle_units[i].unit_idx].mutations & 0x20) ? 2 : 0);
        } else {
            if (battle_units[i].front_figure_damage < 0) {
                battle_units[i].front_figure_damage = 0;
            }
            battle_units[i].extra_hit_points = 0;
            battle_units[i].combat_enchantments = 0;
            lost = Battle_Unit_Hit_Points(&battle_units[i]);
            lost = battle_units[i].hit_points - lost;
            battle_units[i].front_figure_damage = battle_units[i].front_figure_damage - lost;
            if (battle_units[i].front_figure_damage < 0) {
                battle_units[i].front_figure_damage = 0;
            }
            unit_list[battle_units[i].unit_idx].damage = battle_units[i].front_figure_damage +
                (battle_units[i].max_figures - battle_units[i].figures) * (battle_units[i].hit_points - lost);
            unit_list[battle_units[i].unit_idx].moves = 0;
        }
    }
    if (combat_defender != 0 && combat_defender != 5 && combat_attacker != 5) {
        Change_Relations(-loss, combat_attacker, combat_defender, 8, 0, 0);
    }
    if (combat_target_type == 5 && player == 5) {
        if ((lair_sites[combat_target_idx].guard1_count & 0xF) == 0 && (lair_sites[combat_target_idx].guard2_count & 0xF) > 0) {
            lair_sites[combat_target_idx].guard1_count = lair_sites[combat_target_idx].guard2_count;
            lair_sites[combat_target_idx].guard1_unit_type = lair_sites[combat_target_idx].guard2_unit_type;
            lair_sites[combat_target_idx].guard2_count = 0;
            lair_sites[combat_target_idx].guard2_unit_type = 0x9C;
        }
        if (joined > 0 && lair_sites[combat_target_idx].guard1_unit_type >= 0x9A && lair_sites[combat_target_idx].guard2_unit_type >= 0x9A) {
            joined = 0;
        }
    }
    if (player != 5 && exp >= 8) {
        if (player == 0) {
            g_C926++;
        }
        wizard_records[player].fame = wizard_records[player].fame + 1;
        if (player == combat_attacker) {
            if (wizard_records[combat_defender].fame > 20) {
                if (combat_defender == 0) {
                    g_C926--;
                }
                wizard_records[combat_defender].fame--;
            }
        } else if (wizard_records[combat_attacker].fame > 20) {
            if (combat_attacker == 0) {
                g_C926--;
            }
            wizard_records[combat_attacker].fame--;
        }
    }
    if (player == 0) {
        g_C926 += fame;
    }
    wizard_records[player].fame += fame;
    if (combat_attacker == 0 || combat_defender == 0) {
        Show_Combat_Report();
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0 && battle_units[i].owner == player &&
            (battle_units[i].race < 0xF || unit_list[battle_units[i].unit_idx].unit_type == 0x22)) {
            unit_list[battle_units[i].unit_idx].experience += exp;
        }
    }
    if (combat_attacker == 0 || combat_defender == 0) {
        if (raised > 0) {
            itoa(raised, num, 10);
            strcpy(message_buffer, num);
            strcat(message_buffer, raised > 1 ? " units have" : " unit has");
            strcat(message_buffer, " been transformed into zombies.");
            Show_Raise_Undead_Screen(0xAE);
        }
        if (joined > 0) {
            itoa(joined, num, 10);
            strcpy(message_buffer, num);
            strcat(message_buffer, joined > 1 ? " units rise from the dead to serve " : " unit rises from the dead to serve ");
            if (player == 0) {
                strcat(message_buffer, "you.");
            } else if (player != 5) {
                strcat(message_buffer, wizard_records[player].name);
                strcat(message_buffer, ".");
            } else if (joined > 1) {
                strcat(message_buffer, " their creator.");
            } else {
                strcat(message_buffer, " its creator.");
            }
            Show_Raise_Undead_Screen(Find_Undead_Creator(player));
        }
    }
    if (combat_attacker != 0) {
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
    }
}
/* Returns the unit type whose picture shows with "units rise from the dead": player's
   highest-upkeep non-hero unit with Life Steal or Create Undead, else 10 (with or without a
   hero's Vampiric item). */
int far Find_Undead_Creator(int player)
{
    int i;
    int slot;
    int creator_type;
    int best_value;
    int value;
    int item;

    best_value = -1;
    creator_type = 10;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == player &&
            ((battle_units[i].attack_flags & 8) || (battle_units[i].abilities & 0x80))) { /* Life Steal, Create Undead */
            value = battle_units[i].upkeep + 100;
            if (value > best_value && unit_list[battle_units[i].unit_idx].unit_type > 0x22) {
                best_value = value;
                creator_type = unit_list[battle_units[i].unit_idx].unit_type;
            }
        } else if (best_value < 10 && player < 6 && unit_list[battle_units[i].unit_idx].hero_idx > -1) {
            for (slot = 0; slot < 3; slot++) {
                item = wizard_records[player].heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[slot];
                if (item > -1 && (item_list[item].powers & 1)) { /* Vampiric */
                    best_value = 10;
                    creator_type = 10;
                }
            }
        }
    }
    return creator_type;
}

/* Draws the combat report scroll, cut to report_view_height and closed by its bottom
   picture, and its Draw_Combat_Report_Text text: Show_Combat_Report's redraw routine. */
void far Draw_Combat_Report(void)
{
    Restore_Back_Page_From_Page_2();
    Set_Window(0, 0, 0x13F, report_view_height + report_scroll_y);
    Draw_Clipped_Picture(0x36, report_scroll_y, report_scroll_pic);
    Reset_Window();
    Draw_Picture(0x36, report_scroll_y + report_view_height, report_scroll_bottom_picture);
    Draw_Combat_Report_Text();
}

/* Shows the human player the combat report scroll until clicked or for 400 input polls; after
   the human conquers a city, the R key offers to raze it then, for its buildings' gold at a cost in fame. */
void far Show_Combat_Report(void)
{
    int answer;
    int done;
    int close_area;
    int lower_r_hotkey;
    int upper_r_hotkey;
    int can_raze;
    register int i;
    register int input;

    can_raze = 0;
    if (combat_report_heading == 4) {
        report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 11, screen_space);
    } else if (combat_target_type == 1) {
        if (combat_report_heading == 1 || combat_report_heading == 5 || combat_report_heading == 6) {
            if (combat_attacker == 0) {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 9, screen_space);
                can_raze = 1;
            } else {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 10, screen_space);
            }
        } else {
            if (combat_attacker == 0) {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 10, screen_space);
            } else {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 9, screen_space);
            }
        }
    } else {
        if (combat_report_heading == 1 || combat_report_heading == 5 || combat_report_heading == 6) {
            report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 10, screen_space);
        } else {
            report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 11, screen_space);
        }
    }
    report_scroll_bottom_picture = Append_LBX_Entry_To_Space("help", 1, screen_space);
    Set_Draw_To_Back_Page();
    report_view_height = Draw_Combat_Report_Text();
    report_scroll_y = (199 - (report_view_height + 22)) / 2;
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Draw_Combat_Report();
    screen_transition = 3;
    Show_Back_Page();
    screen_transition = 0;
    Copy_Shown_Page_To_Back_Page();
    Set_Redraw_Routine(Draw_Combat_Report, 1);
    done = 0;
    lower_r_hotkey = Add_Hotkey("r");
    upper_r_hotkey = Add_Hotkey("R");
    close_area = Add_Click_Area(0, 0, 319, 199, "\033", -1);
    for (i = 0; i < 400 && done == 0; i++) {
        input = Get_Input();
        if (input == close_area) {
            done = 1;
        }
        if ((input == lower_r_hotkey || input == upper_r_hotkey) && city_razed == 0 && can_raze == 1) {
            answer = Ask_Raze_City("Do you wish to completely destroy this city?");
            if (answer == 0) {
                city_razed = 1;
                /* BUG: unlike razing at FUN_9BCE0's prompt, fame is not kept from going below 0,
                   so a human with almost no fame is left with negative fame */
                wizard_records[0].fame -= city_list[combat_target_idx].size + 1;
                g_C926 -= city_list[combat_target_idx].size + 1;
                /* BUG: reuses the poll counter i, so after razing the report's wait restarts
                   at poll 37 of 400, whatever it had counted */
                for (i = 3; i < 0x24; i++) {
                    if (city_list[combat_target_idx].buildings[i] > -1) {
                        gold_looted += building_data[i].cost / 10;
                    }
                }
                /* BUG: gold_looted still holds the city's loot that FUN_9BCE0 already paid,
                   so razing here pays the human that loot a second time */
                Add_Gold(0, gold_looted);
                report_view_height = Draw_Combat_Report_Text();
                report_scroll_y = (199 - (report_view_height + 22)) / 2;
            }
            Clear_Controls();
            close_area = Add_Click_Area(0, 0, 319, 199, "\033", -1);
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            Draw_Combat_Report();
            Show_Back_Page();
        }
    }
    Disable_Redraw_Routine();
    Undo_Space_To_Mark(screen_space);
}
/* Draws the combat report's text on the scroll: its heading, the city's fate, the fame gained
   or lost, the gold looted, the inhabitants killed and the destroyed buildings; returns its bottom y. */
int far Draw_Combat_Report_Text(void)
{
    int width;
    char heading_colors[5];
    char text_colors[5];
    char number[20];
    char text[150];
    int i;
    int y;

    report_min_bottom = 0;
    for (i = 0; i < 5; i++) {
        heading_colors[i] = 0x2F;
    }
    for (i = 0; i < 5; i++) {
        text_colors[i] = 0x37;
    }
    text_colors[0] = 0xF7;
    heading_colors[0] = 0xF5;
    y = 0x5C;
    Set_Font_Colors(4, heading_colors);
    switch (combat_report_heading) {
    case 1:
        Load_LBX_Records_To_Buffer("message", 0, text, 5, 1, 150);
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, text);
        break;
    case 2:
        Load_LBX_Records_To_Buffer("message", 0, text, 6, 1, 150);
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, text);
        break;
    case 3:
        Load_LBX_Records_To_Buffer("message", 0, text, 7, 1, 150);
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, text);
        if (message_buffer[0] != 0) {
            Set_Font_Colors(1, text_colors);
            Set_Font_Space_Width(2);
            Draw_Wrapped_Text(0x4B, y + report_scroll_y, 0xAF, message_buffer, 0);
            y += Get_Wrapped_Text_Height(0xAF, message_buffer, 0) + 2;
        }
        break;
    case 4:
        Load_LBX_Records_To_Buffer("message", 0, text, 8, 1, 150);
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, text);
        break;
    case 5:
        Load_LBX_Records_To_Buffer("message", 0, text, 9, 1, 150);
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, text);
        break;
    case 12:
        Far_String_Copy(message_buffer, 0, &city_list[combat_target_idx]);
        strcat(message_buffer, " has been conquered");
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, message_buffer);
        break;
    case 6:
        Load_LBX_Records_To_Buffer("message", 0, text, 5, 1, 150);
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, text);
        break;
    case 7:
        Load_LBX_Records_To_Buffer("message", 0, text, 6, 1, 150);
        Draw_String_Centered(0xA0, report_scroll_y + 0x19, text);
        break;
    }
    /* active_battle_unit here holds what neutral raiders did with the city they took:
       FUN_9E087's 0x29A or 0x29C, or 0x29B */
    if (active_battle_unit == 0x29A) {
        Set_Font_Colors(1, text_colors);
        Load_LBX_Records_To_Buffer("message", 0, text, 10, 1, 150);
        Draw_Wrapped_Text(0x4B, y + report_scroll_y, 0xAF, text, 2);
        y += Get_Wrapped_Text_Height(0xAF, text, 2) + 2;
    }
    if (active_battle_unit == 0x29C) {
        Set_Font_Colors(1, text_colors);
        Far_String_Copy(text, 0, &city_list[combat_target_idx]);
        strcat(text, " has been reduced to ruins");
        Draw_Wrapped_Text(0x4B, y + report_scroll_y, 0xAF, text, 2);
        y += Get_Wrapped_Text_Height(0xAF, text, 2) + 2;
    }
    if (active_battle_unit == 0x29B) {
        Far_String_Copy(text, 0, &city_list[combat_target_idx]);
        strcat(text, " has fallen to raiders");
        Draw_Wrapped_Text(0x4B, y + report_scroll_y, 0xAF, text, 2);
        y += Get_Wrapped_Text_Height(0xAF, text, 2) + 2;
    }
    if (g_C926 != 0) {
        Set_Font_Colors(1, text_colors);
        strcpy(text, "You have ");
        strcat(text, g_C926 < 0 ? "lost " : "gained ");
        itoa(abs(g_C926), number, 10);
        strcat(text, number);
        strcat(text, " fame.");
        Draw_String_Centered(0xA0, y + report_scroll_y, text);
        y += 9;
    }
    if (gold_looted > 0) {
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        itoa(gold_looted, number, 10);
        strcpy(text, number);
        strcat(text, " gold pieces were looted.");
        Draw_String_Centered(0xA0, y + report_scroll_y, text);
        y += 9;
    }
    if (city_razed == 1) {
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        Draw_String_Centered(0xA0, y + report_scroll_y, "The city has been completly destroyed.");
        y += 7; /* line height and gap: two adds in the original */
        y += 2;
    } else {
        if (population_killed > 0) {
            Set_Font_Colors(1, text_colors);
            Set_Font_Space_Width(2);
            itoa(population_killed, number, 10);
            strcpy(text, number);
            strcat(text, " thousand inhabitants killed.");
            Draw_String_Centered(0xA0, y + report_scroll_y, text);
            y += 7;
            y += 2;
        }
        if (num_destroyed_buildings > 0) {
            Set_Font_Colors(4, heading_colors);
            Draw_String_Centered(0xA0, y + report_scroll_y, "Destroyed Buildings");
            y += 11;
            Set_Font_Colors(1, text_colors);
            Set_Font_Space_Width(2);
            report_text_top = y;
            for (i = 0; i < num_destroyed_buildings; i++) {
                if (destroyed_building_list[i] > 0) {
                    width = Draw_Far_String(i % 2 * 90 + 0x4B, y + report_scroll_y, &building_data[destroyed_building_list[i]]);
                }
                if (i % 2 == 1) {
                    y += 7;
                }
            }
            y += 2;
        }
        if (report_min_bottom > y) {
            y = report_min_bottom;
        }
    }
    return y;
}
/* Returns the gold looted from conquering city: 1d10 per population of a neutral city, else
   its owner's gold times the city's share of all the owner's population. */
int far Get_City_Loot_Gold(int city)
{
    int gold;
    int owner_population;
    int i;

    gold = 0;
    if (city_list[city].owner == 5) {
        for (i = 0; i < city_list[city].population; i++) {
            gold += Roll_Die(10);
        }
    } else {
        owner_population = 0;
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner == city_list[city].owner) {
                owner_population += city_list[i].population;
            }
        }
        gold = (long)city_list[city].population * wizard_records[city_list[city].owner].gold / owner_population;
    }
    return gold;
}
/*
 * Returns 0x29A on a 1 in 2 roll, no free lair_sites record or Find_Fortress_City giving
 * combat_target_idx; else sets f_34 4 on f_35 5 units and fills the record with their two top
 * races (by unit_types f_0A).
 */
int far FUN_9E087(void)
{
    int count1;
    int count2;
    int race1;
    int race2;
    int found;
    int race;
    int slot;
    int i;

    slot = -1;
    for (i = 0; i < 0x66 && slot == -1; i++) {
        if (lair_sites[i].active == 0) {
            slot = i;
        }
    }
    race1 = 0;
    race2 = 0;
    count1 = 0;
    count2 = 0;
    if (Roll_Die(2) == 1 || slot == -1 ||
        Find_Fortress_City(city_list[combat_target_idx].owner) == combat_target_idx) {
        return 0x29A;
    } else {
        Change_City_Owner(combat_target_idx, 5);
        Remove_City(combat_target_idx);
        found = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == 5) {
                battle_units[i].status = 4;
                race = unit_list[battle_units[i].unit_idx].unit_type;
                if (race1 == race) {
                    count1++;
                } else if (race2 == race) {
                    count2++;
                } else if (found == 0) {
                    race1 = race;
                    count1 = 1;
                    found = 1;
                } else if (found == 1) {
                    found = 2;
                    if (unit_types[race].cost < unit_types[race1].cost) {
                        race2 = race;
                        count2 = 1;
                    } else {
                        race2 = race1;
                        count2 = count1;
                        race1 = race;
                        count1 = 1;
                    }
                } else if (unit_types[race].cost > unit_types[race1].cost) {
                    race2 = race1;
                    count2 = count1;
                    race1 = race;
                    count1 = 1;
                } else if (unit_types[race].cost > unit_types[race2].cost) {
                    race2 = race;
                    count2 = 1;
                }
            }
        }
        lair_sites[slot].guard1_unit_type = race1;
        lair_sites[slot].guard2_unit_type = race2;
        lair_sites[slot].guard1_count = count1 * 0x11;
        lair_sites[slot].guard2_count = count2 * 0x11;
        lair_sites[slot].x = combat_x;
        lair_sites[slot].y = combat_y;
        lair_sites[slot].plane = combat_plane;
        lair_sites[slot].active = 1;
        lair_sites[slot].type = 9;
        lair_sites[slot].gold = gold_looted;
        lair_sites[slot].mana = 0;
        lair_sites[slot].spell_or_special = 0;
        lair_sites[slot].flags = 0;
        lair_sites[slot].num_items = 0;
        lair_sites[slot].item_value_1 = 0;
        lair_sites[slot].item_value_2 = 0;
        lair_sites[slot].item_value_3 = 0;
    }
    return 0x29C;
}



