/*
 * The end of a combat: its undead, captured city, loot and fame, the loser's losses, and the combat
 * report scroll.
 */
#include "GLOBALS.H"
int combat_winner; /* the winning player, -1 while the combat goes on */
int city_razed; /* 1 if the city is razed */
int gold_looted;
int num_destroyed_buildings;
int *destroyed_building_list; /* building indices, 0 where none */
int population_killed; /* in thousands */
int combat_report_heading; /* COMBAT_REPORT_ constants */

/* Settles a combat won by winner (outcome is the combat report's heading): raises undead and zombies,
   captures, loots or razes the city, damages it, removes the dead units, putting their heroes' items
   in items (counted in num_items, at most 18), fixes the survivors' damage, gives experience and fame,
   and shows the human the combat report and the undead risen.
   Changed in CP 1.60 (IW089): a defender that wins keeps its surviving units' overland moves; other
   survivors still lose theirs.
   Changed in CP 1.60 (IW090): a Chaos Channelled unit gains experience too.
   Changed in CP 1.60 (W498FIX): a unit with Death or Magic Immunity rises neither as undead nor as
   a Zombie.
   Changed in CP 1.60 (W580FIX): when the combat report heading is 6 or more no undead or zombies
   are counted as risen, so the screen showing them is not shown. */
void far Settle_Combat_Results(int winner, int *num_items, int *items, int outcome)
{
    long enchantments;
    int owner;
    int num_alive;
    int experience;
    int num_zombies;
    int num_undead;
    char number[10];
    int hit_point_bonus;
    int guard2_free;
    int building_chance;
    int death_chance;
    int monsters;
    int relation_loss;
    int fame_bonus;
    int destroyed_buildings[NUM_BUILDINGS];
    register int i;
    int j;

    fame_bonus = 0;
    combat_report_heading = outcome;
    population_killed = 0;
    num_destroyed_buildings = 0;
    gold_looted = 0;
    if (winner < 0 || winner > PLAYER_NEUTRAL) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == winner) {
                battle_units[i].status = BATTLE_GONE;
            }
        }
    }
    *num_items = 0;
    experience = 0;
    num_zombies = 0;
    num_undead = 0;
    guard2_free = 0;
    if (combat_target_type == COMBAT_TARGET_LAIR) {
        /* the lair's guards left are counted again below from the survivors */
        lair_sites[combat_target_idx].guard1_count = lair_sites[combat_target_idx].guard1_count & 0xF0;
        if ((lair_sites[combat_target_idx].guard2_count & 0xF) == 0) {
            guard2_free = 1;
        }
        lair_sites[combat_target_idx].guard2_count = lair_sites[combat_target_idx].guard2_count & 0xF0;
    }
    num_alive = 0;
    for (i = 0; i < num_battle_units; i++) {
        /* a confused unit goes back to its owner if the owner won, else it is lost */
        if (battle_units[i].combat_spells & COMBAT_SPELL_CONFUSION) {
            if (unit_list[battle_units[i].unit_idx].owner == winner) {
                battle_units[i].owner = unit_list[battle_units[i].unit_idx].owner;
            } else {
                battle_units[i].status = BATTLE_DEAD;
            }
        }
        if (battle_units[i].owner == winner) {
            if (battle_units[i].status == BATTLE_SITTING_OUT) {
                battle_units[i].status = BATTLE_ACTIVE;
            }
        } else if (battle_units[i].status == BATTLE_SITTING_OUT) {
            /* BUG: when a computer wizard flees a combat, or either side's attack ends with all units
               retreating exhausted, the loser's units that took no part, such as those aboard its
               ships, die. The human's Flee button marks such units BATTLE_FLED too, but
               Check_Combat_End marks only those in play, and none after 50 turns. Fixed in CP 1.60
               (W160FIX, W568FIX). */
            battle_units[i].status = BATTLE_DEAD;
        }
        enchantments = battle_units[i].combat_enchantments |
            unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].item_enchantments;
        /* a possessed or bound unit is gone for good if the side controlling it won, and goes back
           to its owner's side otherwise */
        if ((battle_units[i].combat_spells & COMBAT_SPELL_POSSESSION) ||
            (battle_units[i].combat_spells & COMBAT_SPELL_CREATURE_BINDING)) {
            if (battle_units[i].owner == winner) {
                battle_units[i].status = BATTLE_GONE;
            } else if (battle_units[i].owner == combat_attacker) {
                battle_units[i].owner = combat_defender;
            } else {
                battle_units[i].owner = combat_attacker;
            }
        }
        /* Regeneration brings the winner's dead back and heals every unit; status <= BATTLE_DEAD already
           takes in the other two */
        /* BUG: the winner's unit with Regeneration that Recall Hero or Word of Recall took off the
           battlefield stays with its army instead of going to its wizard's summoning circle. The
           test takes in BATTLE_RECALLED too, so the unit is set back to BATTLE_ACTIVE before the recall below.
           Fixed in CP 1.60 (IW088). */
        if ((battle_units[i].status <= BATTLE_DEAD || battle_units[i].status == BATTLE_FLED ||
            battle_units[i].status == BATTLE_RECALLED) &&
            ((enchantments & ENCHANTMENT_REGENERATION) | (battle_units[i].abilities & ABILITY_REGENERATION))) {
            if (battle_units[i].owner == winner) {
                battle_units[i].status = BATTLE_ACTIVE;
            }
            battle_units[i].figures = battle_units[i].max_figures;
            battle_units[i].front_figure_damage = 0;
        }
        if (battle_units[i].status == BATTLE_RECALLED) {  /* recalled to its wizard's summoning circle */
            owner = battle_units[i].owner;
            /* BUG: a unit recalled from a combat it fought from a Tower of Wizardry shows at the summoning
               circle's square on both planes until the next turn. in_tower is left at 1, as in
               Cast_Word_Of_Recall, but the combat leaves the unit no moves, so it is not selected
               on the other plane and keeps its own. */
            unit_list[battle_units[i].unit_idx].x = wizard_records[owner].summoning_circle_x;
            unit_list[battle_units[i].unit_idx].y = wizard_records[owner].summoning_circle_y;
            unit_list[battle_units[i].unit_idx].plane = wizard_records[owner].summoning_circle_plane;
            unit_list[battle_units[i].unit_idx].finished = 1;
            Make_Room_In_Group(battle_units[i].unit_idx);
            battle_units[i].status = BATTLE_ACTIVE;
            /* BUG: a winning attacker's recalled unit that finds no room at a full Summoning Circle, nor
               on any square around it, stays in its wizard's army, with nowhere on the map to stand,
               until the computer players' next turn. Make_Room_In_Group has removed it, but
               Resolve_Group_Attack gives it its owner back. */
            if (owner == winner && owner == combat_attacker) {
                /* this keeps it from moving onto the square won; Resolve_Group_Attack gives it back */
                unit_list[battle_units[i].unit_idx].owner = OWNER_RECALLED;
            }
        }
        if (battle_units[i].owner == winner && battle_units[i].status == BATTLE_ACTIVE) {
            num_alive++;
        }
    }
    Resolve_Fleeing_Units(winner);
    scratch_count = 0;
    for (i = 0; i < num_battle_units; i++) {
        /* a unit slain as undead rises to serve the winner, up to 9 units on the square */
        if (battle_units[i].owner != winner && battle_units[i].status == BATTLE_UNDEAD &&
            battle_units[i].race != RACE_DEATH &&
            unit_list[battle_units[i].unit_idx].hero_idx == -1 && num_alive < MAX_STACK_UNITS) {
            battle_units[i].figures = battle_units[i].max_figures;
            battle_units[i].front_figure_damage = 0;
            unit_list[battle_units[i].unit_idx].x = combat_x;
            unit_list[battle_units[i].unit_idx].y = combat_y;
            unit_list[battle_units[i].unit_idx].plane = combat_plane;
            unit_list[battle_units[i].unit_idx].owner = winner;
            unit_list[battle_units[i].unit_idx].mutations = unit_list[battle_units[i].unit_idx].mutations |
                MUTATION_UNDEAD;
            battle_units[i].owner = winner;
            battle_units[i].status = BATTLE_ACTIVE;
            num_undead++;
            num_alive++;
            experience += 2;
        }
        /* Zombie Mastery makes the dead of the races into the winner's Zombies */
        if (wizard_records[winner].enchantments[GLOBAL_ZOMBIE_MASTERY] > 0 &&
            battle_units[i].status == BATTLE_DEAD && battle_units[i].race < RACE_ARCANE &&
            unit_list[battle_units[i].unit_idx].hero_idx == -1 && num_alive < MAX_STACK_UNITS) {
            if (battle_units[i].owner != winner) {
                experience += 2;
            }
            num_zombies++;
            unit_list[battle_units[i].unit_idx].unit_type = UNIT_ZOMBIES;
            unit_list[battle_units[i].unit_idx].owner = winner;
            unit_list[battle_units[i].unit_idx].experience = 0;
            unit_list[battle_units[i].unit_idx].level = LEVEL_RECRUIT;
            unit_list[battle_units[i].unit_idx].x = combat_x;
            unit_list[battle_units[i].unit_idx].y = combat_y;
            unit_list[battle_units[i].unit_idx].plane = combat_plane;
            /* BUG: Zombies raised from units of fewer hit points a figure than theirs rise wounded, by the
               difference. battle_units[i].hit_points still holds the slain unit's, and the survivors' loop
               below takes how far it falls short of the Zombies' for damage to their front figure. */
            battle_units[i].figures = unit_types[UNIT_ZOMBIES].figures;
            battle_units[i].max_figures = unit_types[UNIT_ZOMBIES].figures;
            battle_units[i].front_figure_damage = 0;
            battle_units[i].status = BATTLE_ACTIVE;
            num_alive++;
        }
    }
    if (combat_target_type == COMBAT_TARGET_CITY) {
        population_killed = 0;
        num_destroyed_buildings = 0;
        if (winner == combat_attacker) {
            if (combat_defender != PLAYER_NEUTRAL) {
                wizard_records[combat_defender].fame -= city_list[combat_target_idx].size;
                if (wizard_records[combat_defender].fame < 0) {
                    wizard_records[combat_defender].fame = 0;
                }
            }
            if (combat_defender == PLAYER_HUMAN) {
                scratch_count -= city_list[combat_target_idx].size;
            }
            if (city_list[combat_target_idx].population == 0) {
                city_razed = 1;
            } else if (winner == PLAYER_HUMAN) {
                if (settings.raze_city == 1) {
                    i = Ask_Raze_City("Do you wish to completely destroy this city?");
                    if (i == 0) {
                        city_razed = 1;
                    }
                }
            } else if (winner < num_players) {
                city_razed = Computer_Should_Raze_City(winner, combat_target_idx);
            }
            if (city_razed == 0) {
                /* gold_looted holds the fame won for the city first */
                gold_looted = city_list[combat_target_idx].size - 2;
                if (gold_looted < 0) {
                    gold_looted = 0;
                }
                wizard_records[winner].fame = wizard_records[winner].fame + gold_looted;
                if (winner == PLAYER_HUMAN) {
                    scratch_count += gold_looted;
                }
                gold_looted = 0;
                gold_looted = Get_City_Loot_Gold(combat_target_idx);
                if (winner < num_players) {
                    Add_Gold(winner, gold_looted);
                }
                if (city_list[combat_target_idx].owner < num_players) {
                    wizard_records[combat_defender].gold -= gold_looted;
                }
            } else {
                /* gold_looted holds the fame lost for razing the city first */
                gold_looted = city_list[combat_target_idx].size;
                if (winner == PLAYER_HUMAN) {
                    scratch_count -= gold_looted;
                }
                wizard_records[winner].fame -= gold_looted;
                if (wizard_records[winner].fame < 0) {
                    wizard_records[winner].fame = 0;
                }
                gold_looted = Get_City_Loot_Gold(combat_target_idx);
                if (city_list[combat_target_idx].owner < num_players) {
                    wizard_records[combat_defender].gold -= gold_looted;
                }
                for (i = 3; i < NUM_BUILDINGS; i++) {
                    if (city_list[combat_target_idx].buildings[i] > NOT_BUILT) {
                        gold_looted += building_data[i].cost / 10;
                    }
                }
                if (winner < num_players) {
                    Add_Gold(winner, gold_looted);
                }
            }
        } else {
            gold_looted = 0;
        }
        if (city_list[combat_target_idx].population != 0) {
            death_chance = collateral_damage * 2;
            if (winner == combat_attacker) {
                if (winner == PLAYER_NEUTRAL) {
                    /* the raiders' first unit tells monsters (fantastic) from neutral troops */
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].owner == PLAYER_NEUTRAL) {
                            if (battle_units[i].abilities & ABILITY_FANTASTIC) {
                                monsters = 1;
                            } else {
                                monsters = 0;
                            }
                            break;
                        }
                    }
                    /* active_battle_unit carries the city's fate to Draw_Combat_Report_Text */
                    if (monsters == 1) {
                        death_chance += 50;
                        active_battle_unit = Turn_City_Into_Ruins();
                    } else {
                        active_battle_unit = RAIDED_CITY_UNDECIDED;
                    }
                } else {
                    death_chance += 10;
                }
            }
            if (death_chance > 50) {
                death_chance = 50;
            }
            j = 0;  /* the population killed */
            for (i = 0; i < city_list[combat_target_idx].population - 1; i++) {
                if (Roll_Die(100) <= death_chance) {
                    j++;
                }
            }
            for (i = 0; i < NUM_BUILDINGS; i++) {
                destroyed_buildings[i] = 0;
            }
            building_chance = collateral_damage;
            if (winner == combat_attacker) {
                if (winner == PLAYER_NEUTRAL) {
                    building_chance += 50;
                } else {
                    building_chance += 10;
                }
            }
            if (building_chance > 75) {
                building_chance = 75;
            }
            /* BUG: after monsters have reduced a city to ruins, later attacks on cities settled as
               strategic combats kill no one and destroy no building, until a combat is fought on the
               combat map, monsters take a city and leave it standing, or raiders take a defended
               one. Only those set active_battle_unit anew, so it still holds RAIDED_CITY_RUINED. */
            if (active_battle_unit != RAIDED_CITY_RUINED) {
                Damage_City(combat_target_idx, j, building_chance, destroyed_buildings);
            }
            /* BUG: when monsters reduce the city to ruins, the combat report's inhabitants killed are
               rolled from the next city's population (unless this was the last), and that city, if
               the human's, loses its production reports, the report then giving a count of them as
               the inhabitants killed (as below). Turn_City_Into_Ruins has removed the city from
               city_list, so combat_target_idx now indexes the city after it. */
            if (winner != combat_defender) {
                for (i = 0; i < num_production_reports; i++) {
                    if (production_reports[i].city == combat_target_idx) {
                        /* BUG: when the human loses a city that had a production report, the combat
                           report gives as the thousand inhabitants killed the number of reports there
                           were before the city's last one was removed, a report of the city right
                           after another of it stays, and each later city is reported with the
                           building of the report before its own. The loop reuses j, the population
                           killed; the report moved into the removed one's place is not tested again;
                           and only the city moves down, not what it produced. */
                        for (j = i; j < num_production_reports; j++) {
                            production_reports[j].city = production_reports[j + 1].city;
                        }
                        num_production_reports -= 1;
                    }
                }
            }
            num_destroyed_buildings = 0;
            for (i = 0; i < NUM_BUILDINGS; i++) {
                if (destroyed_buildings[i] > 0) {
                    num_destroyed_buildings++;
                }
            }
            population_killed = j;
            destroyed_building_list = destroyed_buildings;
        }
    }
    for (i = 0; i < num_battle_units; i++) {
        /* a lair's surviving monsters go back to guarding it, a new kind into a cleared second
           guard's place; the rest leave the map with the dead */
        if (combat_target_type == COMBAT_TARGET_LAIR && winner == PLAYER_NEUTRAL &&
            battle_units[i].owner == PLAYER_NEUTRAL && battle_units[i].status == BATTLE_ACTIVE) {
            if ((int)unit_list[battle_units[i].unit_idx].unit_type == lair_sites[combat_target_idx].guard1_unit_type) {
                lair_sites[combat_target_idx].guard1_count += 1;
                battle_units[i].status = BATTLE_DEAD;
            } else if ((int)unit_list[battle_units[i].unit_idx].unit_type ==
                lair_sites[combat_target_idx].guard2_unit_type) {
                lair_sites[combat_target_idx].guard2_count += 1;
                battle_units[i].status = BATTLE_DEAD;
            } else if (guard2_free == 1) {
                lair_sites[combat_target_idx].guard2_unit_type = unit_list[battle_units[i].unit_idx].unit_type;
                lair_sites[combat_target_idx].guard2_count += 0x11;  /* one left, one at the start */
                battle_units[i].status = BATTLE_DEAD;
                guard2_free = 0;
            } else {
                battle_units[i].status = BATTLE_DEAD;
            }
        }
        /* BUG: the defender's relations with the attacker fall only for the last battle unit in the
           list, not for every unit it lost. relation_loss is reset to 0 for every battle unit.
           Fixed in CP 1.60 (W159DIPL). */
        relation_loss = 0;
        if (battle_units[i].status > BATTLE_ACTIVE ||
            unit_list[battle_units[i].unit_idx].plane == PLANE_COMBAT_SUMMON ||
            (unit_list[battle_units[i].unit_idx].owner == PLAYER_NEUTRAL && combat_target_type != COMBAT_TARGET_UNITS &&
             (combat_target_type != COMBAT_TARGET_CITY || (battle_units[i].abilities & ABILITY_FANTASTIC)))) {
            /* killed, or a neutral unit that leaves the map: 2 experience each, fame for a unit
               costing 600 or more */
            if (battle_units[i].owner != winner) {
                experience += 2;
                if (unit_types[unit_list[battle_units[i].unit_idx].unit_type].cost >= 600) {
                    fame_bonus = 1;
                }
            }
            if (battle_units[i].owner == combat_defender &&
                unit_list[battle_units[i].unit_idx].plane != PLANE_COMBAT_SUMMON) {
                if (unit_list[battle_units[i].unit_idx].hero_idx > -1) {
                    relation_loss += 20;
                } else {
                    relation_loss += Roll_Die(20);
                }
                if (battle_units[i].construction > 0 || (battle_units[i].abilities & ABILITY_CREATE_OUTPOST)) {
                    relation_loss += Roll_Die(10);
                }
            }
            if (unit_list[battle_units[i].unit_idx].hero_idx > -1) {
                for (j = 0; j < NUM_HERO_ITEMS; j++) {
                    if (wizard_records[unit_list[battle_units[i].unit_idx].owner]
                        .heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j] > -1) {
                        if (battle_units[i].status == BATTLE_GONE) {
                            Destroy_Item(wizard_records[unit_list[battle_units[i].unit_idx].owner]
                                .heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j]);
                        } else if (*num_items < 18) {
                            items[*num_items] =
                                wizard_records[unit_list[battle_units[i].unit_idx].owner]
                                .heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j];
                            *num_items = *num_items + 1;
                        } else {
                            Destroy_Item(wizard_records[unit_list[battle_units[i].unit_idx].owner]
                                .heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j]);
                        }
                    }
                    wizard_records[unit_list[battle_units[i].unit_idx].owner]
                        .heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[j] = -1;
                }
                if (battle_units[i].owner != winner) {
                    if (battle_units[i].owner == PLAYER_HUMAN) {
                        scratch_count -= (unit_list[battle_units[i].unit_idx].level + 1) / 2;
                    }
                    /* BUG: a wizard of little fame who loses a hero in combat can be left with negative
                       fame, which adds to the gold upkeep of their units. Unlike the fame lost with a
                       city, this is not kept from going below 0. */
                    wizard_records[battle_units[i].owner].fame -= (unit_list[battle_units[i].unit_idx].level + 1) / 2;
                }
            }
            Remove_Unit(battle_units[i].unit_idx,
                      battle_units[i].status == BATTLE_GONE ||
                      (unit_list[battle_units[i].unit_idx].mutations & MUTATION_UNDEAD) ?
                      REMOVE_FOR_GOOD : REMOVE_KILLED);
        } else {
            /* a survivor keeps its damage, less the hit points its combat enchantments gave */
            if (battle_units[i].front_figure_damage < 0) {
                battle_units[i].front_figure_damage = 0;
            }
            battle_units[i].extra_hit_points = 0;
            battle_units[i].combat_enchantments = 0;
            hit_point_bonus = Battle_Unit_Hit_Points(&battle_units[i]);
            hit_point_bonus = battle_units[i].hit_points - hit_point_bonus;
            battle_units[i].front_figure_damage -= hit_point_bonus;
            if (battle_units[i].front_figure_damage < 0) {
                battle_units[i].front_figure_damage = 0;
            }
            /* LATENT BUG: a unit that lost 128 hit points or more and lived would enter its next combat
               with more figures than it has. damage is a signed char, which wraps below 0. Only a Hydra
               under both Lionheart and Charm of Life has so many, 144, and its Regeneration has healed
               it above. */
            unit_list[battle_units[i].unit_idx].damage = battle_units[i].front_figure_damage +
                (battle_units[i].max_figures - battle_units[i].figures) *
                (battle_units[i].hit_points - hit_point_bonus);
            unit_list[battle_units[i].unit_idx].moves = 0;
        }
    }
    if (combat_defender != PLAYER_HUMAN && combat_defender != PLAYER_NEUTRAL && combat_attacker != PLAYER_NEUTRAL) {
        Change_Relations(-relation_loss, combat_attacker, combat_defender, MESSAGE_WARNS_OF_ATTACKED_TROOPS, 0, 0);
    }
    if (combat_target_type == COMBAT_TARGET_LAIR && winner == PLAYER_NEUTRAL) {
        /* the second guards move up when the first are all gone */
        if ((lair_sites[combat_target_idx].guard1_count & 0xF) == 0 &&
            (lair_sites[combat_target_idx].guard2_count & 0xF) > 0) {
            lair_sites[combat_target_idx].guard1_count = lair_sites[combat_target_idx].guard2_count;
            lair_sites[combat_target_idx].guard1_unit_type = lair_sites[combat_target_idx].guard2_unit_type;
            lair_sites[combat_target_idx].guard2_count = 0;
            lair_sites[combat_target_idx].guard2_unit_type = UNIT_GARGOYLES;
        }
        if (num_undead > 0 && lair_sites[combat_target_idx].guard1_unit_type >= UNIT_MAGIC_SPIRIT &&
            lair_sites[combat_target_idx].guard2_unit_type >= UNIT_MAGIC_SPIRIT) {
            num_undead = 0;
        }
    }
    /* four or more enemy units lost: the winner gains 1 fame, the loser loses 1 above 20 */
    if (winner != PLAYER_NEUTRAL && experience >= 8) {
        if (winner == PLAYER_HUMAN) {
            scratch_count++;
        }
        wizard_records[winner].fame = wizard_records[winner].fame + 1;
        if (winner == combat_attacker) {
            if (wizard_records[combat_defender].fame > 20) {
                if (combat_defender == PLAYER_HUMAN) {
                    scratch_count--;
                }
                wizard_records[combat_defender].fame--;
            }
        } else if (wizard_records[combat_attacker].fame > 20) {
            if (combat_attacker == PLAYER_HUMAN) {
                scratch_count--;
            }
            wizard_records[combat_attacker].fame--;
        }
    }
    if (winner == PLAYER_HUMAN) {
        scratch_count += fame_bonus;
    }
    wizard_records[winner].fame += fame_bonus;
    if (combat_attacker == PLAYER_HUMAN || combat_defender == PLAYER_HUMAN) {
        Show_Combat_Report();
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == winner &&
            (battle_units[i].race < RACE_ARCANE || unit_list[battle_units[i].unit_idx].unit_type == UNIT_HERO_CHOSEN)) {
            unit_list[battle_units[i].unit_idx].experience += experience;
        }
    }
    if (combat_attacker == PLAYER_HUMAN || combat_defender == PLAYER_HUMAN) {
        if (num_zombies > 0) {
            itoa(num_zombies, number, 10);
            strcpy(message_buffer, number);
            strcat(message_buffer, num_zombies > 1 ? " units have" : " unit has");
            strcat(message_buffer, " been transformed into zombies.");
            Show_Raise_Undead_Screen(UNIT_ZOMBIES);
        }
        if (num_undead > 0) {
            itoa(num_undead, number, 10);
            strcpy(message_buffer, number);
            strcat(message_buffer, num_undead > 1 ? " units rise from the dead to serve " :
                " unit rises from the dead to serve ");
            if (winner == PLAYER_HUMAN) {
                strcat(message_buffer, "you.");
            } else if (winner != PLAYER_NEUTRAL) {
                strcat(message_buffer, wizard_records[winner].name);
                strcat(message_buffer, ".");
            } else if (num_undead > 1) {
                strcat(message_buffer, " their creator.");  /* the leading space doubles the one above */
            } else {
                strcat(message_buffer, " its creator.");
            }
            Show_Raise_Undead_Screen(Find_Undead_Creator(winner));
        }
    }
    if (combat_attacker != PLAYER_HUMAN) {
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
    creator_type = RAISED_BY_ITEM;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == player &&
            ((battle_units[i].attack_flags & ABILITY_LIFE_STEAL) ||
            (battle_units[i].abilities & ABILITY_CREATE_UNDEAD))) {
            value = battle_units[i].upkeep + 100;
            if (value > best_value && unit_list[battle_units[i].unit_idx].unit_type > UNIT_HERO_CHOSEN) {
                best_value = value;
                creator_type = unit_list[battle_units[i].unit_idx].unit_type;
            }
        } else if (best_value < 10 && player < NUM_PLAYERS && unit_list[battle_units[i].unit_idx].hero_idx > -1) {
            for (slot = 0; slot < NUM_HERO_ITEMS; slot++) {
                item = wizard_records[player].heroes[unit_list[battle_units[i].unit_idx].hero_idx].items[slot];
                if (item > -1 && (item_list[item].powers & POWER_VAMPIRIC)) {
                    best_value = 10;
                    creator_type = RAISED_BY_ITEM;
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
    Set_Window(0, 0, SCREEN_WIDTH - 1, report_view_height + report_scroll_y);
    Draw_Clipped_Picture(54, report_scroll_y, report_scroll_pic);
    Reset_Window();
    Draw_Picture(54, report_scroll_y + report_view_height, report_scroll_bottom_picture);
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
    if (combat_report_heading == COMBAT_REPORT_OUT_OF_TURNS) {
        report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 11, screen_space);
    } else if (combat_target_type == COMBAT_TARGET_CITY) {
        if (combat_report_heading == COMBAT_REPORT_WON ||
            combat_report_heading == COMBAT_REPORT_ENEMY_FLED ||
            combat_report_heading == COMBAT_REPORT_WON_2) {
            if (combat_attacker == PLAYER_HUMAN) {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 9, screen_space);
                can_raze = 1;
            } else {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 10, screen_space);
            }
        } else {
            if (combat_attacker == PLAYER_HUMAN) {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 10, screen_space);
            } else {
                report_scroll_pic = Append_LBX_Entry_To_Space("scroll", 9, screen_space);
            }
        }
    } else {
        if (combat_report_heading == COMBAT_REPORT_WON ||
            combat_report_heading == COMBAT_REPORT_ENEMY_FLED ||
            combat_report_heading == COMBAT_REPORT_WON_2) {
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
    screen_transition = TRANSITION_DISSOLVE;
    Show_Back_Page();
    screen_transition = TRANSITION_NONE;
    Copy_Shown_Page_To_Back_Page();
    Set_Redraw_Routine(Draw_Combat_Report, 1);
    done = 0;
    lower_r_hotkey = Add_Hotkey("r");
    upper_r_hotkey = Add_Hotkey("R");
    close_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    for (i = 0; i < 400 && done == 0; i++) {
        input = Get_Input();
        if (input == close_area) {
            done = 1;
        }
        if ((input == lower_r_hotkey || input == upper_r_hotkey) && city_razed == 0 && can_raze == 1) {
            answer = Ask_Raze_City("Do you wish to completely destroy this city?");
            if (answer == 0) {
                city_razed = 1;
                /* BUG: a human with less fame than the city's size plus 1 who razes it here is left
                   with negative fame. Unlike razing at Settle_Combat_Results's prompt,
                   wizard_records[PLAYER_HUMAN].fame is not kept from going below 0. Fixed in CP 1.60
                   (W682FIX). */
                wizard_records[PLAYER_HUMAN].fame -= city_list[combat_target_idx].size + 1;
                scratch_count -= city_list[combat_target_idx].size + 1;
                /* BUG: after razing, the report's wait restarts at poll 37 of 400, however long it
                   had waited. The building loop reuses the poll counter i and leaves it at 36. */
                for (i = 3; i < NUM_BUILDINGS; i++) {
                    if (city_list[combat_target_idx].buildings[i] > NOT_BUILT) {
                        gold_looted += building_data[i].cost / 10;
                    }
                }
                /* BUG: razing here pays the human the city's loot a second time. gold_looted still
                   holds the loot that Settle_Combat_Results or Conquer_Undefended_City already paid.
                   Fixed in CP 1.60 (W682FIX). */
                Add_Gold(PLAYER_HUMAN, gold_looted);
                report_view_height = Draw_Combat_Report_Text();
                report_scroll_y = (199 - (report_view_height + 22)) / 2;
            }
            Clear_Controls();
            close_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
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
    int unused_width;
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
    y = 92;
    Set_Font_Colors(4, heading_colors);
    switch (combat_report_heading) {
    case COMBAT_REPORT_WON:
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_TRIUMPHANT, 1, MESSAGE_RECORD_SIZE);
        Draw_String_Centered(160, report_scroll_y + 25, text);
        break;
    case COMBAT_REPORT_LOST:
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_DEFEATED, 1, MESSAGE_RECORD_SIZE);
        Draw_String_Centered(160, report_scroll_y + 25, text);
        break;
    case COMBAT_REPORT_FLED:
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_FORCES_RETREATED, 1, MESSAGE_RECORD_SIZE);
        Draw_String_Centered(160, report_scroll_y + 25, text);
        if (message_buffer[0] != 0) {
            Set_Font_Colors(1, text_colors);
            Set_Font_Space_Width(2);
            Draw_Wrapped_Text(75, y + report_scroll_y, 175, message_buffer, ALIGN_LEFT);
            y += Get_Wrapped_Text_Height(175, message_buffer, 0) + 2;
        }
        break;
    case COMBAT_REPORT_OUT_OF_TURNS:
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_RETREAT_EXHAUSTED, 1, MESSAGE_RECORD_SIZE);
        Draw_String_Centered(160, report_scroll_y + 25, text);
        break;
    case COMBAT_REPORT_ENEMY_FLED:
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_OPPONENT_FLED, 1, MESSAGE_RECORD_SIZE);
        Draw_String_Centered(160, report_scroll_y + 25, text);
        break;
    case COMBAT_REPORT_CITY_CONQUERED:
        Far_String_Copy(message_buffer, 0, city_list[combat_target_idx].name);
        strcat(message_buffer, " has been conquered");
        Draw_String_Centered(160, report_scroll_y + 25, message_buffer);
        break;
    case COMBAT_REPORT_WON_2:
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_TRIUMPHANT, 1, MESSAGE_RECORD_SIZE);
        Draw_String_Centered(160, report_scroll_y + 25, text);
        break;
    case COMBAT_REPORT_LOST_2:
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_DEFEATED, 1, MESSAGE_RECORD_SIZE);
        Draw_String_Centered(160, report_scroll_y + 25, text);
        break;
    }
    /* active_battle_unit here holds what neutral raiders did with the city they took:
       RAIDED_CITY_ constants */
    /* BUG: after monsters or raiders have taken a city, the report of each later combat not fought
       on the combat map, or of an undefended city taken, says again that monsters rampaged through
       the city, or that it fell to raiders or was reduced to ruins, naming the city now fought
       over; in a lair combat it names the city whose place in city_list is the lair's, in one over
       units whatever name lies before city_list. Only the combat map, monsters taking a city, or
       raiders taking a defended one set active_battle_unit anew, and combat_target_idx indexes
       city_list only in a city combat: else it is a lair's index, or -1. */
    if (active_battle_unit == RAIDED_CITY_LEFT) {
        Set_Font_Colors(1, text_colors);
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_MONSTERS_RAMPAGE, 1, MESSAGE_RECORD_SIZE);
        Draw_Wrapped_Text(75, y + report_scroll_y, 175, text, ALIGN_CENTER);
        y += Get_Wrapped_Text_Height(175, text, 2) + 2;
    }
    if (active_battle_unit == RAIDED_CITY_RUINED) {
        Set_Font_Colors(1, text_colors);
        Far_String_Copy(text, 0, city_list[combat_target_idx].name);
        strcat(text, " has been reduced to ruins");
        Draw_Wrapped_Text(75, y + report_scroll_y, 175, text, ALIGN_CENTER);
        y += Get_Wrapped_Text_Height(175, text, 2) + 2;
    }
    if (active_battle_unit == RAIDED_CITY_UNDECIDED) {
        Far_String_Copy(text, 0, city_list[combat_target_idx].name);
        strcat(text, " has fallen to raiders");
        Draw_Wrapped_Text(75, y + report_scroll_y, 175, text, ALIGN_CENTER);
        y += Get_Wrapped_Text_Height(175, text, 2) + 2;
    }
    if (scratch_count != 0) {
        Set_Font_Colors(1, text_colors);
        strcpy(text, "You have ");
        strcat(text, scratch_count < 0 ? "lost " : "gained ");
        itoa(abs(scratch_count), number, 10);
        strcat(text, number);
        strcat(text, " fame.");
        Draw_String_Centered(160, y + report_scroll_y, text);
        y += 9;
    }
    if (gold_looted > 0) {
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        itoa(gold_looted, number, 10);
        strcpy(text, number);
        strcat(text, " gold pieces were looted.");
        Draw_String_Centered(160, y + report_scroll_y, text);
        y += 9;
    }
    if (city_razed == 1) {
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        Draw_String_Centered(160, y + report_scroll_y, "The city has been completly destroyed.");
        y += 7; /* line height and gap: two adds in the original */
        y += 2;
    } else {
        if (population_killed > 0) {
            Set_Font_Colors(1, text_colors);
            Set_Font_Space_Width(2);
            itoa(population_killed, number, 10);
            strcpy(text, number);
            strcat(text, " thousand inhabitants killed.");
            Draw_String_Centered(160, y + report_scroll_y, text);
            y += 7;
            y += 2;
        }
        if (num_destroyed_buildings > 0) {
            Set_Font_Colors(4, heading_colors);
            Draw_String_Centered(160, y + report_scroll_y, "Destroyed Buildings");
            y += 11;
            Set_Font_Colors(1, text_colors);
            Set_Font_Space_Width(2);
            report_text_top = y;
            for (i = 0; i < num_destroyed_buildings; i++) {
                if (destroyed_building_list[i] > 0) {
                    unused_width = Draw_Far_String(i % 2 * 90 + 75, y + report_scroll_y,
                        building_data[destroyed_building_list[i]].name);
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

/* Returns the gold looted from conquering or razing city: 1d10 per population of a neutral city,
   else its owner's gold times the city's share of all the owner's population. */
int far Get_City_Loot_Gold(int city)
{
    int gold;
    int owner_population;
    int i;

    gold = 0;
    if (city_list[city].owner == PLAYER_NEUTRAL) {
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
        /* BUG: taking an outpost from a wizard whose cities are all outposts stops the game with a
           divide error. An outpost's population is 0, so owner_population is 0 and the gold is
           divided by it. Fixed in CP 1.60 (W775FIX). */
        gold = (long)city_list[city].population * wizard_records[city_list[city].owner].gold / owner_population;
    }
    return gold;
}

/* Monsters that took a city: half the time, unless it is its owner's fortress city or no lair record
   is free, they reduce it to Ruins and guard it, with the gold looted as its treasure. Returns the
   combat report's word on the city: RAIDED_CITY_RUINED, or RAIDED_CITY_LEFT. */
int far Turn_City_Into_Ruins(void)
{
    int guard1_count;
    int guard2_count;
    int guard1_type;
    int guard2_type;
    int num_types;
    int unit_type;
    int lair;
    int i;

    lair = -1;
    for (i = 0; i < NUM_LAIR_SITES && lair == -1; i++) {
        if (lair_sites[i].active == 0) {
            lair = i;
        }
    }
    guard1_type = 0;
    guard2_type = 0;
    guard1_count = 0;
    guard2_count = 0;
    if (Roll_Die(2) == 1 || lair == -1 ||
        Find_Fortress_City(city_list[combat_target_idx].owner) == combat_target_idx) {
        return RAIDED_CITY_LEFT;
    } else {
        Change_City_Owner(combat_target_idx, PLAYER_NEUTRAL);
        /* BUG: the combat report names the next city in city_list, not this one, as "reduced to
           ruins" (unless this was the last). Remove_City moves the later cities down in city_list,
           and Draw_Combat_Report_Text names city_list[combat_target_idx]. */
        Remove_City(combat_target_idx);
        /* the monsters of the two costliest kinds among them become its guards; the rest leave
           the map */
        num_types = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == PLAYER_NEUTRAL) {
                battle_units[i].status = BATTLE_DEAD;
                unit_type = unit_list[battle_units[i].unit_idx].unit_type;
                if (guard1_type == unit_type) {
                    guard1_count++;
                } else if (guard2_type == unit_type) {
                    guard2_count++;
                } else if (num_types == 0) {
                    guard1_type = unit_type;
                    guard1_count = 1;
                    num_types = 1;
                } else if (num_types == 1) {
                    num_types = 2;
                    if (unit_types[unit_type].cost < unit_types[guard1_type].cost) {
                        guard2_type = unit_type;
                        guard2_count = 1;
                    } else {
                        guard2_type = guard1_type;
                        guard2_count = guard1_count;
                        guard1_type = unit_type;
                        guard1_count = 1;
                    }
                } else if (unit_types[unit_type].cost > unit_types[guard1_type].cost) {
                    guard2_type = guard1_type;
                    guard2_count = guard1_count;
                    guard1_type = unit_type;
                    guard1_count = 1;
                } else if (unit_types[unit_type].cost > unit_types[guard2_type].cost) {
                    guard2_type = unit_type;
                    guard2_count = 1;
                }
            }
        }
        lair_sites[lair].guard1_unit_type = guard1_type;
        lair_sites[lair].guard2_unit_type = guard2_type;
        /* as many left as at the start */
        lair_sites[lair].guard1_count = guard1_count * 17;
        lair_sites[lair].guard2_count = guard2_count * 17;
        lair_sites[lair].x = combat_x;
        lair_sites[lair].y = combat_y;
        lair_sites[lair].plane = combat_plane;
        lair_sites[lair].active = 1;
        lair_sites[lair].type = LAIR_RUINS;
        lair_sites[lair].gold = gold_looted;
        lair_sites[lair].mana = 0;
        lair_sites[lair].spell_or_special = 0;
        lair_sites[lair].flags = 0;
        lair_sites[lair].num_items = 0;
        lair_sites[lair].item_value_1 = 0;
        lair_sites[lair].item_value_2 = 0;
        lair_sites[lair].item_value_3 = 0;
    }
    return RAIDED_CITY_RUINED;
}
