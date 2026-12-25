/* Combat: setting up the battle units at its start, the turns passing between the sides, the
   combat screen's cursor and enchantment icons, how battle units move, fly and are summoned in,
   and, at its end, what becomes of the units that fled. */
#include "GLOBALS.H"
int combat_turn_started; /* 1 once the new combat turn has started, 0 while the turn passes to the other side */

/* Lists the combat enchantments in effect as icon and help-entry pairs: the attacker's (even
   combat_wide_enchantments entries) and the defender's (odd ones), for the combat screen. */
void far List_Combat_Enchantment_Icons(void)
{
    int i, kind, in_effect;

    num_attacker_enchantment_icons = 0;
    num_defender_enchantment_icons = 0;
    for (i = 0; i < NUM_COMBAT_WIDE; i++) {
        in_effect = 0;
        if (combat_wide_enchantments[i] == 1) in_effect = 1;
        /* Counter Magic: the entry holds its strength */
        if (i == COMBAT_WIDE_COUNTER_MAGIC || i == COMBAT_WIDE_COUNTER_MAGIC + 1) {
            if (combat_wide_enchantments[i] > 0)
                in_effect = 1;
            else
                in_effect = 0;
        }
        if (in_effect == 1) {
            kind = i / 2;
            if (i % 2 == 0) {
                attacker_enchantment_icons[num_attacker_enchantment_icons][0] =
                    combat_enchantment_icons[combat_enchantment_icon_table[kind][0]];
                attacker_enchantment_icons[num_attacker_enchantment_icons][1] = combat_enchantment_icon_table[kind][1];
                num_attacker_enchantment_icons++;
            } else {
                defender_enchantment_icons[num_defender_enchantment_icons][0] =
                    combat_enchantment_icons[combat_enchantment_icon_table[kind][0]];
                defender_enchantment_icons[num_defender_enchantment_icons][1] = combat_enchantment_icon_table[kind][1];
                num_defender_enchantment_icons++;
            }
        }
    }
}

/* 1 if the battle unit has a spell of its own to cast in combat, which gives it the Spell button:
   Healing, Fire Ball, Doombolt or Web Spell, Summon Demons uses left (ABILITY_SUMMON_DEMONS) or
   Caster 40; else 0. Caster 20 is not tested: the callers give either Caster the button by mana. */
int far Battle_Unit_Can_Cast_Spells(int battle_unit_idx)
{
    if (battle_units[battle_unit_idx].spell_abilities & ABILITY_HEALING_SPELL) return 1;
    if (battle_units[battle_unit_idx].spell_abilities & ABILITY_FIREBALL_SPELL) return 1;
    if (battle_units[battle_unit_idx].spell_abilities & ABILITY_DOOM_BOLT_SPELL) return 1;
    if (battle_units[battle_unit_idx].spell_abilities & ABILITY_WEB_SPELL) return 1;
    if (battle_units[battle_unit_idx].immunities & ABILITY_SUMMON_DEMONS) return 1;
    /* BUG: a Caster 40 unit keeps the Spell button when its mana has run out, unlike a Caster 20
       unit. Its callers already test its mana. Fixed in CP 1.60 (W689FIX). */
    if (battle_units[battle_unit_idx].immunities & ABILITY_CASTER_40) return 1;
    return 0;
}

/* The side whose Leadership bonus is greater: combat_attacker, else (also on a tie) combat_defender.
   Nothing calls it. */
int far Unused_Greater_Leadership_Side(void)
{
    if (leadership_bonus[combat_attacker] > leadership_bonus[combat_defender])
        return combat_attacker;
    return combat_defender;
}

/* Plays the player's side's combat turn for the computer: its wizard may cast a combat spell (not the
   human's on Auto), then, while the combat goes on, its units act. */
void far AI_Cast_Then_Take_Combat_Turn(int player)
{
    int winner;

    if (player == human_side) {
        /* the human's wizard is left to the player */
    } else
        Cast_Combat_Spell(player + CASTER_WIZARD, combat_x, combat_y, combat_plane);
    winner = Check_Combat_End();
    if (winner == PLAYER_NONE) {
        List_Combat_Enchantment_Icons();
        AI_Take_Combat_Turn(player);
    }
}

/* Ends the combat turn when the human's side has moved: the computer's side moves if it has not yet,
   then, while the combat goes on, the next turn starts, a computer defender moves first, and on Auto the
   computer moves the human's side too. */
void far End_Combat_Turn(void)
{
    int winner;

    mouse_battle_unit = -1;
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    Set_Mouse_Regions(1, standard_mouse_regions);
    combat_turn_started = 0;
    if (computer_side_moved == 0) {
        active_tile_shown = 0;
        mouse_tile_shown = 0;
        AI_Cast_Then_Take_Combat_Turn(computer_side);
    }
    winner = Check_Combat_End();
    if (winner == PLAYER_NONE) {
        Start_Combat_Turn();
        if (combat_defender == computer_side) {
            AI_Cast_Then_Take_Combat_Turn(combat_defender);
            computer_side_moved = 1;
        }
        combat_turn_started = 1;
        if (auto_combat == 1)
            AI_Cast_Then_Take_Combat_Turn(human_side);
    }
}

/* After a combat that winner won, settles the units that fled it (BATTLE_FLED): the winner's
   go to (attack_from_x, attack_from_y); the loser's each may be lost, and survive at home if the loser
   attacked, else scatter to the squares around the combat; then puts the losses into message_buffer.
   Returns 0, also if none fled; after a fleeing defender it returns nothing (no return there). */
int far Resolve_Fleeing_Units(int winner)
{
    int num_attacker_fleeing, num_defender_fleeing, y, first_x, first_y, size, x, unit, num_lost,
        capacity, wind_walking;
    int lost_unit_types[MAX_STACK_UNITS];
    int i, loser;

    num_lost = 0;
    if (winner == combat_attacker)
        loser = combat_defender;
    else
        loser = combat_attacker;
    num_attacker_fleeing = 0;
    num_defender_fleeing = 0;
    for (i = 0; i < num_battle_units; i++) {
        /* a combat summon: gone with the combat */
        if (unit_list[battle_units[i].unit_idx].plane == PLANE_COMBAT_SUMMON)
            battle_units[i].status = BATTLE_DEAD;
        if (battle_units[i].status == BATTLE_FLED) {
            if (battle_units[i].owner == combat_attacker)
                num_attacker_fleeing++;
            else if (battle_units[i].owner == combat_defender)
                num_defender_fleeing++;
        }
    }
    if (num_attacker_fleeing == 0 && num_defender_fleeing == 0)
        return 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_SITTING_OUT)
            battle_units[i].status = BATTLE_FLED;
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == winner) {
            unit = battle_units[i].unit_idx;
            unit_list[unit].x = attack_from_x;
            unit_list[unit].y = attack_from_y;
            battle_units[i].status = BATTLE_ACTIVE;
        }
    }
    if (loser == combat_attacker) {
        /* the fleeing attacker's units stay on their own square; those lost keep BATTLE_FLED */
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_FLED) {
                if (unit_list[battle_units[i].unit_idx].road_turns_left > -1) {
                    unit_list[battle_units[i].unit_idx].order = ORDER_NONE;
                    unit_list[battle_units[i].unit_idx].road_turns_left = NOT_BUILDING_ROAD;
                }
                /* a human player on the lowest difficulties loses none; else half the units, a quarter of the heroes */
                if (game_difficulty > DIFFICULTY_EASY || loser != human_player) {
                    if (unit_list[battle_units[i].unit_idx].hero_idx == -1) {
                        if (Roll_Die(2) == 1)
                            battle_units[i].status = BATTLE_ACTIVE;
                    } else {
                        if (Roll_Die(4) != 1)
                            battle_units[i].status = BATTLE_ACTIVE;
                    }
                } else
                    battle_units[i].status = BATTLE_ACTIVE;
                if ((battle_units[i].combat_spells & COMBAT_SPELL_BLACK_SLEEP)
                    || (battle_units[i].combat_spells & COMBAT_SPELL_CONFUSION)
                    || ((battle_units[i].combat_spells & COMBAT_SPELL_WEB) && battle_units[i].web_hit_points > 0))
                    battle_units[i].status = BATTLE_FLED;
            }
        }
        if (Square_Is_Sailable(combat_x, combat_y, combat_plane) == 1) {
            /* over water only those that cross it, or ride the surviving ships, get away */
            /* BUG: a non-corporeal unit, such as one under Wraith Form, that flees an attack at sea is
               always lost if no ship gets away with it, though it walks on water. Neither test below,
               with ships or without, looks for Unit_Is_Non_Corporeal.
               Fixed in CP 1.60 (W369FIX). */
            capacity = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == loser
                    && battle_units[i].transport_capacity > 0)
                    capacity = capacity + battle_units[i].transport_capacity;
            }
            if (capacity == 0) {
                wind_walking = 0;
                for (i = 0; i < num_battle_units; i++) {
                    if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == loser) {
                        unit = battle_units[i].unit_idx;
                        if (Unit_Has_Wind_Walking(unit) == 1)
                            wind_walking = 1;
                    }
                }
                if (wind_walking != 1) {  /* else a unit with Wind Walking carries them all */
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == loser) {
                            unit = battle_units[i].unit_idx;
                            if (Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1
                                || Items_Give_Flight(unit) == 1
                                || Items_Give_Water_Walking(unit) == 1)
                                battle_units[i].status = BATTLE_ACTIVE;
                            else
                                battle_units[i].status = BATTLE_FLED;
                        }
                    }
                }
            } else {
                wind_walking = 0;
                for (i = 0; i < num_battle_units; i++) {
                    if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == loser) {
                        unit = battle_units[i].unit_idx;
                        if (Unit_Has_Wind_Walking(unit) == 1)
                            wind_walking = 1;
                    }
                }
                if (wind_walking != 1) {  /* else a unit with Wind Walking carries them all */
                    x = 0;  /* here: how many need a ship's place */
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == loser
                            && battle_units[i].transport_capacity < 1) {
                            if (unit_list[battle_units[i].unit_idx].unit_type <= UNIT_HERO_CHOSEN  /* a hero */
                                || Items_Give_Flight(battle_units[i].unit_idx) == 1
                                || Items_Give_Water_Walking(battle_units[i].unit_idx) == 1
                                || Unit_Can_Swim(battle_units[i].unit_idx) == 1
                                || Unit_Has_Wind_Walking(battle_units[i].unit_idx) == 1
                                || Unit_Is_Flying(battle_units[i].unit_idx) == 1)
                                continue;
                            x++;
                            if (x > capacity)
                                battle_units[i].status = BATTLE_FLED;
                        }
                    }
                }
            }
        }
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == loser) {
                lost_unit_types[num_lost] = unit_list[battle_units[i].unit_idx].unit_type;
                num_lost++;
            }
        }
        Build_Flee_Losses_Message(num_lost, lost_unit_types);
        return 0;
    }
    /* the fleeing defender's units: those lost die (BATTLE_DEAD) */
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_FLED) {
            if (loser != human_player) {
                unit_list[battle_units[i].unit_idx].order = ORDER_NONE;
                unit_list[battle_units[i].unit_idx].road_turns_left = NOT_BUILDING_ROAD;
            }
            if (unit_list[battle_units[i].unit_idx].road_turns_left > -1) {
                unit_list[battle_units[i].unit_idx].order = ORDER_NONE;
                unit_list[battle_units[i].unit_idx].road_turns_left = NOT_BUILDING_ROAD;
            }
            if (game_difficulty > DIFFICULTY_EASY || loser != human_player) {
                if (unit_list[battle_units[i].unit_idx].hero_idx == -1) {
                    if (Roll_Die(2) == 1)
                        battle_units[i].status = BATTLE_DEAD;
                } else {
                    if (Roll_Die(4) == 1)
                        battle_units[i].status = BATTLE_DEAD;
                }
            }
            if ((battle_units[i].combat_spells & COMBAT_SPELL_BLACK_SLEEP)
                || (battle_units[i].combat_spells & COMBAT_SPELL_CONFUSION)
                || ((battle_units[i].combat_spells & COMBAT_SPELL_WEB) && battle_units[i].web_hit_points > 0))
                battle_units[i].status = BATTLE_DEAD;
            if (battle_units[i].status == BATTLE_DEAD) {
                lost_unit_types[num_lost] = unit_list[battle_units[i].unit_idx].unit_type;
                num_lost++;
            }
        }
    }
    /* the survivors scatter to the 3 by 3 squares around the combat, but not into a lair or the
       loser's own city; the map wraps east to west */
    first_y = combat_y - 1;
    /* BUG: a defender that flees a combat on the map's top row can land two squares away. The first
       of the three rows is moved from -1 to 0, but three are still tried, so row 2 is too. */
    if (first_y < 0)
        first_y = 0;
    first_x = combat_x - 1;
    if (first_x < 0)
        first_x = first_x + MAP_WIDTH;
    size = 3;
    for (y = first_y; y < first_y + size; y++) {
        if (y < MAP_HEIGHT) {
            for (i = first_x; i < first_x + size; i++) {
                if (i >= MAP_WIDTH)
                    x = i - MAP_WIDTH;
                else
                    x = i;
                if (x == combat_x && y == combat_y)
                    continue;
                /* BUG: units that flee may end up standing in another player's city that has no garrison,
                   without taking it. Only a lair and the loser's own city are ruled out here, and
                   Move_Fleeing_Units_To_Square looks only for units on the square. */
                if (Find_Lair_At(x, y, combat_plane) == -1 && Find_Owned_City_At(x, y, combat_plane, loser) == -1)
                    Move_Fleeing_Units_To_Square(x, y, combat_plane, loser);
            }
        }
    }
    /* those that found no room die */
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == loser) {
            battle_units[i].status = BATTLE_DEAD;
            lost_unit_types[num_lost] = unit_list[battle_units[i].unit_idx].unit_type;
            num_lost++;
        }
    }
    Build_Flee_Losses_Message(num_lost, lost_unit_types);
}

/* The city_list index of owner's city at square (x, y) of plane, or -1 if it has none there. */
int far Find_Owned_City_At(int x, int y, int plane, int owner)
{
    int found = -1;
    int i;

    for (i = 0; i < city_count && found == -1; i++) {
        if (city_list[i].plane == plane && city_list[i].owner == owner && city_list[i].y == y
            && city_list[i].x == x)
            found = i;
    }
    return found;
}

/* Moves player_idx's fleeing battle units (BATTLE_FLED) out of combat onto square (x, y) of plane, as
   many as the group there has room for, setting their status to 0. On water without Wind Walking
   only those that can cross water go, and the rest as far as their ships carry them. 0, moving
   none, if another player's units or a full group stand there, it is a tower, or it is land and a
   ship is among them; else 1. */
int far Move_Fleeing_Units_To_Square(int x, int y, int plane, int player_idx)
{
    int num_units, move_all, found, capacity, num_carried;
    int units[MAX_STACK_UNITS];
    int i, unit;

    List_First_9_Units_At(x, y, plane, &num_units, units);
    if (num_units > 0) {
        if (unit_list[units[0]].owner != player_idx)
            return 0;
        if (num_units >= MAX_STACK_UNITS)
            return 0;
    }
    found = 0;
    for (i = 0; i < NUM_TOWERS && found == 0; i++) {
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            return 0;
    }
    move_all = 0;
    if (Square_Is_Sailable(x, y, plane) == 1) {
        /* a unit with Wind Walking, fleeing or already there, carries them all */
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++) {
            if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == player_idx) {
                unit = battle_units[i].unit_idx;
                if (unit != -1 && Unit_Has_Wind_Walking(unit) == 1) {
                    move_all = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            found = 0;
            for (i = 0; i < num_units && found == 0; i++) {
                unit = units[i];
                if (unit != -1 && Unit_Has_Wind_Walking(unit) == 1) {
                    move_all = 1;
                    found = 1;
                }
            }
        }
        if (move_all == 0) {
            capacity = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == player_idx) {
                    unit = battle_units[i].unit_idx;
                    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
                        capacity = capacity + unit_types[unit_list[unit].unit_type].transport_capacity;
                }
            }
            found = 0;
            num_carried = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == player_idx) {
                    unit = battle_units[i].unit_idx;
                    /* BUG: a non-corporeal defender, such as a unit under Wraith Form, cannot flee onto
                       water without a ship to carry it, and is lost if there is no land beside the
                       combat to flee to, though it walks on water. Unit_Is_Non_Corporeal is not tested.
                       Fixed in CP 1.60 (W369FIX). */
                    if (Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1 || Items_Give_Flight(unit) == 1
                        || Items_Give_Water_Walking(unit) == 1) {
                        if (Move_Unit_If_Room(x, y, plane, unit, num_units) == 1) {
                            num_units++;
                            battle_units[i].status = BATTLE_ACTIVE;
                        }
                    } else {
                        num_carried++;
                        if (num_carried <= capacity) {
                            if (Move_Unit_If_Room(x, y, plane, unit, num_units) == 1) {
                                num_units++;
                                battle_units[i].status = BATTLE_ACTIVE;
                            }
                        }
                    }
                }
            }
        }
    } else {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == player_idx) {
                unit = battle_units[i].unit_idx;
                if (Unit_Is_Sailing(unit) == 1)
                    return 0;
            }
        }
        move_all = 1;
    }
    if (move_all == 1) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_FLED && battle_units[i].owner == player_idx) {
                unit = battle_units[i].unit_idx;
                if (Move_Unit_If_Room(x, y, plane, unit, num_units) == 1) {
                    num_units++;
                    battle_units[i].status = BATTLE_ACTIVE;
                }
            }
        }
    }
    return 1;
}

/* Moves unit unit_idx to square (x, y) of plane if the num_units already there are fewer than
   the 9 a square holds; 1 if moved, else 0. */
int far Move_Unit_If_Room(int x, int y, int plane, int unit_idx, int num_units)
{
    int room;

    room = MAX_STACK_UNITS - num_units;
    if (room < 1)
        return 0;
    /* BUG: a unit that flees from a Tower of Wizardry stands on both planes at the square it flees
       to until the next turn: a computer wizard's units that flee the human player's attack show on
       the other plane's map too. Its in_tower is left at 1 until Update_Units_In_Towers. It leaves
       the combat with no moves, so selecting it on the other plane does not move it there. */
    unit_list[unit_idx].x = x;
    unit_list[unit_idx].y = y;
    unit_list[unit_idx].plane = plane;
    return 1;
}

/* While the player moves a battle unit: shows the active unit's square and the square under the
   pointer, and sets the cursor over the whole screen for what a click there would do; a wall section
   takes the ranged attack's, the panel and own units CURSOR_HAND. */
void far Set_Combat_Move_Cursor(void)
{
    int target, x;
    int dist_x, dist_y, pointer_x, pointer_y, y, ranged_kind;

    mouse_battle_unit = -1;
    active_tile_shown = 0;
    if (active_battle_unit > -1) {
        active_tile_shown = 1;
        active_tile_x = battle_units[active_battle_unit].x;
        active_tile_y = battle_units[active_battle_unit].y;
        if (units_immobilized == 1 && auto_combat == 0) {
            if (battle_units[active_battle_unit].owner != human_side) {
            } else
                active_tile_shown = 0;
        }
    }
    combat_mouse_region->cursor = CURSOR_HAND;
    pointer_x = Get_Pointer_X() + 4;
    pointer_y = Get_Pointer_Y() + 4;
    mouse_tile_shown = 0;
    if (pointer_y < 168) {  /* above the combat panel */
        x = Screen_To_Combat_Square_X(pointer_x, pointer_y);
        y = Screen_To_Combat_Square_Y(pointer_x, pointer_y);
        switch (combat_grid[y][x]) {
        case GRID_OUT_OF_REACH:  /* out of reach */
            combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
            break;
        case GRID_REACHABLE:  /* in reach */
            mouse_tile_shown = 1;
            mouse_tile_x = x;
            mouse_tile_y = y;
            combat_mouse_region->cursor = CURSOR_MOVE;
            break;
        case NOT_A_UNIT:  /* a standing city wall */
            mouse_tile_shown = 1;
            mouse_tile_x = x;
            mouse_tile_y = y;
            tile_cursor_frame = (tile_cursor_frame + 1) % 3;
            target = combat_grid[y][x];  /* not used here; the original's bytes have it */
            dist_x = abs(x - battle_units[active_battle_unit].x);
            dist_y = abs(y - battle_units[active_battle_unit].y);
            combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
            if (battle_units[active_battle_unit].moves > 0) {
                if (dist_x <= 1 && dist_y <= 1)
                    combat_mouse_region->cursor = CURSOR_MELEE_ATTACK;
                else {
                    ranged_kind = battle_units[active_battle_unit].ranged_attack_type / 10;
                    if (ranged_kind == RANGED_KIND_ROCKS || ranged_kind == RANGED_KIND_MISSILES
                        || ranged_kind == RANGED_KIND_MAGIC)
                        combat_mouse_region->cursor = CURSOR_RANGED_ATTACK;
                }
            }
            break;
        default:  /* a battle unit */
            mouse_tile_shown = 1;
            mouse_tile_x = x;
            mouse_tile_y = y;
            tile_cursor_frame = (tile_cursor_frame + 1) % 3;
            target = combat_grid[y][x];
            mouse_battle_unit = target;
            if ((units_immobilized != 1 || auto_combat != 0) && battle_units[target].owner != human_player) {
                dist_x = abs(battle_units[target].x - battle_units[active_battle_unit].x);
                dist_y = abs(battle_units[target].y - battle_units[active_battle_unit].y);
                combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
                if (battle_units[active_battle_unit].moves > 0
                    && Attacker_Can_Reach_Target(active_battle_unit, target) == 1) {
                    if (dist_x <= 1 && dist_y <= 1) {
                        if (City_Walls_Allow_Melee(active_battle_unit, target) == 1)
                            combat_mouse_region->cursor = CURSOR_MELEE_ATTACK;
                        else
                            combat_mouse_region->cursor = Get_Ranged_Attack_Cursor(active_battle_unit, target);
                    } else
                        combat_mouse_region->cursor = Get_Ranged_Attack_Cursor(active_battle_unit, target);
                }
            }
            break;
        }
    }
    if (auto_combat == 1) {
        active_tile_shown = 0;
        mouse_tile_shown = 0;
    }
    combat_mouse_region->hotspot = 0;
    combat_mouse_region->x1 = 0;
    combat_mouse_region->y1 = 0;
    combat_mouse_region->x2 = SCREEN_WIDTH - 1;
    combat_mouse_region->y2 = SCREEN_HEIGHT - 1;
    Set_Mouse_Regions(1, combat_mouse_region);
}

/* The mouse cursor for the human's battle unit attacker_idx aiming at target_idx: the
   ranged attack's if it has a rock, missile or magical ranged attack and can see the target, else
   CURSOR_NOT_ALLOWED. An invisible target is seen with True Sight or when attacker_sees_invisible is set. */
int far Get_Ranged_Attack_Cursor(int attacker_idx, int target_idx)
{
    int cursor;
    int ranged_kind;
    unsigned long attacker_enchantments, target_enchantments;

    cursor = CURSOR_NOT_ALLOWED;
    ranged_kind = battle_units[attacker_idx].ranged_attack_type / 10;
    if (ranged_kind == RANGED_KIND_ROCKS || ranged_kind == RANGED_KIND_MISSILES || ranged_kind == RANGED_KIND_MAGIC) {
        cursor = CURSOR_RANGED_ATTACK;
        target_enchantments = battle_units[target_idx].combat_enchantments | battle_units[target_idx].item_enchantments
            | unit_list[battle_units[target_idx].unit_idx].enchantments;
        attacker_enchantments = battle_units[attacker_idx].combat_enchantments
            | battle_units[attacker_idx].item_enchantments
            | unit_list[battle_units[attacker_idx].unit_idx].enchantments;
        if (attacker_enchantments & ENCHANTMENT_TRUE_SIGHT)
            cursor = CURSOR_RANGED_ATTACK;
        else if ((target_enchantments & ENCHANTMENT_INVISIBILITY)
            || (battle_units[target_idx].abilities & ABILITY_INVISIBILITY)) {
            /* BUG: when the human player defends, the cursor over an invisible enemy unit shows a ranged
               attack only if the attacking side has a unit with Illusions Immunity, not if the human
               player's side has one. attacker_sees_invisible, the attacking side's, is tested whichever
               side aims, never defender_sees_invisible. */
            if (attacker_sees_invisible == 1)
                cursor = CURSOR_RANGED_ATTACK;
            else
                cursor = CURSOR_NOT_ALLOWED;
        }
    } else
        cursor = CURSOR_NOT_ALLOWED;
    return cursor;
}

/* Adds the combat screen's controls for the combat enchantments shown, up to 4 a side from
   first_attacker_enchantment_icon and first_defender_enchantment_icon on: the human player's at x 247, the
   other's at 8. */
void far Add_Combat_Enchantment_Controls(void)
{
    int i, x;

    if (combat_attacker == human_player)
        x = 247;
    else
        x = 8;
    for (i = 0; i + first_attacker_enchantment_icon < num_attacker_enchantment_icons && i < 4; i++)
        attacker_enchantment_controls[i] =
            Add_Picture_Area(x + i * 17, 179, attacker_enchantment_icons[i + first_attacker_enchantment_icon][0], "",
                attacker_enchantment_icons[i + first_attacker_enchantment_icon][1]);
    if (combat_defender == human_player)
        x = 247;
    else
        x = 8;
    for (i = 0; i + first_defender_enchantment_icon < num_defender_enchantment_icons && i < 4; i++)
        defender_enchantment_controls[i] =
            Add_Picture_Area(x + i * 17, 179, defender_enchantment_icons[i + first_defender_enchantment_icon][0], "",
                defender_enchantment_icons[i + first_defender_enchantment_icon][1]);
}

/* How the battle unit moves on the combat map, by its movement flags (a MOVE_KIND_ constant);
   a sailing unit with Forester or Mountaineer walks.
   Changed in CP 1.60 (W570FIX): a non-corporeal unit that does not fly moves as a flying unit does,
   and one with both Forester and Mountaineer (Pathfinding) by costs of at most one move a square,
   as a flyer if it also swims. */
int far Get_Move_Kind(int battle_unit_idx)
{
    if (battle_units[battle_unit_idx].movement_flags & ABILITY_FLYING)
        return MOVE_KIND_FLYING;
    else if (battle_units[battle_unit_idx].movement_flags & ABILITY_SWIMMING)
        return MOVE_KIND_SWIMMING;
    else if (battle_units[battle_unit_idx].movement_flags & ABILITY_FORESTER)
        return MOVE_KIND_WALKING;
    else if (battle_units[battle_unit_idx].movement_flags & ABILITY_MOUNTAINEER)
        return MOVE_KIND_WALKING;
    else if (battle_units[battle_unit_idx].movement_flags & ABILITY_SAILING)
        return MOVE_KIND_SAILING;
    return MOVE_KIND_WALKING;
}

/* Brings a unit summoned in combat (unit_list[unit_idx], owner's) onto the combat map at (x, y) as a
   new battle unit; with all 36 battle units in use, in the slot of a combat summon no longer in play. */
void far Add_Summoned_Battle_Unit(int owner, int unit_idx, int x, int y)
{
    int i;

    if (num_battle_units < MAX_BATTLE_UNITS) {
        Load_Summoned_Battle_Unit(num_battle_units, owner, unit_idx, x, y);
        num_battle_units++;
    } else {
        /* BUG: in a combat that already holds 36 battle units, a unit summoned in combat is in play at
           once, and the summoning plays for the last battle unit instead, unless that is the one it
           replaces: the sparkle on that unit's square, and that unit's figures rising on the summoned
           unit's, or, if it is out of play, a picture an earlier animation left. The last battle unit
           is put back in play where it stood: a dead one, with no figures and unseen, keeps its side
           in the combat when the rest of that side has fallen. With no combat summon out of play to
           replace, the summoned unit never joins the combat at all. The callers play
           Animate_Unit_Appearing, which sets BATTLE_ACTIVE, for battle unit num_battle_units - 1, not
           for slot i. */
        for (i = 0; i < num_battle_units; i++) {
            /* a combat summon */
            if (battle_units[i].status > BATTLE_ACTIVE && unit_list[battle_units[i].unit_idx].plane
                == PLANE_COMBAT_SUMMON) {
                Load_Summoned_Battle_Unit(i, owner, unit_idx, x, y);
                break;
            }
        }
    }
}

/* Loads unit_list[unit_idx] into battle unit battle_unit_idx as owner's, standing at (x, y), with a
   free set of figure pictures. */
void far Load_Summoned_Battle_Unit(int battle_unit_idx, int owner, int unit_idx, int x, int y)
{
    int figure_pictures_idx;

    /* BUG: a unit summoned in combat fights until the next combat turn begins without what the
       combat adds to its stats: the node's aura, Leadership, Holy Bonus, combat enchantments and
       the like. Unlike Apply_Raise_Dead and Apply_Animate_Dead, this does not call
       Apply_Combat_Effects on the new battle unit. Fixed in CP 1.60 (W701FIX). */
    Load_Battle_Unit(unit_idx, &battle_units[battle_unit_idx]);
    figure_pictures_idx = Get_Free_Figure_Pictures_Idx();
    battle_units[battle_unit_idx].figure_pictures_idx =
        Load_Figure_Picture_Set(unit_list[unit_idx].unit_type, figure_pictures_idx);
    battle_units[battle_unit_idx].owner = owner;
    battle_units[battle_unit_idx].x = x;
    battle_units[battle_unit_idx].y = y;
    battle_units[battle_unit_idx].facing_x = x;
    battle_units[battle_unit_idx].facing_y = y;
    battle_units[battle_unit_idx].move_step = 0;
    battle_units[battle_unit_idx].enchantment_outline = 0;
    battle_units[battle_unit_idx].figures_hit = 0;
    battle_units[battle_unit_idx].moving = 0;
    battle_units[battle_unit_idx].action = ACTION_NONE;
}

/* Sets up the battle units at the start of a combat: the attacker's num_attackers units (unit_list
   indices) and the defender's at the combat square, the sides, their deployment and the wizards'
   combat skill (none while banished). Returns how many battle units the defender has.
   Changed in CP 1.60 (W458FIX): a transport ship sits out any battle not on water unless it flies
   or is Non Corporeal, not only city battles. */
int far Set_Up_Battle_Units(int num_attackers, int *attacker_units)
{
    int i, num_defenders;

    /* BUG: once a battle has had a Floating Island in it, every later battle at sea has Floating
       Island squares for that side, whether or not it brings one. attacker_floating_island and
       defender_floating_island are set to 1 below but never back to 0, and Run_Combat builds the
       combat map (Set_Up_Combat_Map) from them before this routine runs. Fixed in CP 1.60 (W456FIX). */
    for (i = 0; i < MAX_BATTLE_UNITS; i++) {
        battle_units[i].status = BATTLE_GONE;
        battle_units[i].figure_pictures_idx = -1;
    }
    num_battle_units = 0;
    for (i = 0; i < num_attackers; i++) {
        Load_Battle_Unit(attacker_units[i], &battle_units[num_battle_units]);
        if (unit_list[battle_units[num_battle_units].unit_idx].unit_type
            == spell_data[SPELL_FLOATING_ISLAND].effect.w) {
            attacker_floating_island = 1;
            battle_units[num_battle_units].status = BATTLE_SITTING_OUT;
        }
        battle_units[num_battle_units].figure_pictures_idx =
            Load_Figure_Picture_Set(unit_list[attacker_units[i]].unit_type, i);
        battle_units[num_battle_units].owner = combat_attacker;
        if (battle_units[num_battle_units].owner != human_player) {
            unit_list[battle_units[num_battle_units].unit_idx].order = ORDER_NONE;
            unit_list[battle_units[num_battle_units].unit_idx].road_turns_left = NOT_BUILDING_ROAD;
        }
        num_battle_units++;
    }
    if (combat_attacker != human_player)
        combat_opponent = combat_attacker;
    num_defenders = 0;
    for (i = 0; i < unit_count; i++) {
        /* BUG: when a Tower holds units that entered it from both planes, only those from the plane of
           the unit attacked fight; the others sit the battle out. A unit in a Tower keeps the plane it
           came from and has in_tower 1, but this test takes only units whose plane is combat_plane,
           the attacked unit's (Resolve_Group_Attack), without in_tower. Fixed in CP 1.60 (W469FIX). */
        if (unit_list[i].x == combat_x && unit_list[i].y == combat_y && unit_list[i].plane == combat_plane
            && unit_list[i].owner == combat_defender) {
            if (unit_list[i].owner != human_player)
                unit_list[i].order = ORDER_NONE;
            Load_Battle_Unit(i, &battle_units[num_battle_units]);
            if (unit_list[battle_units[num_battle_units].unit_idx].unit_type
                == spell_data[SPELL_FLOATING_ISLAND].effect.w) {
                defender_floating_island = 1;
                battle_units[num_battle_units].status = BATTLE_SITTING_OUT;
            }
            battle_units[num_battle_units].figure_pictures_idx =
                Load_Figure_Picture_Set(unit_list[i].unit_type, num_battle_units);
            battle_units[num_battle_units].owner = combat_defender;
            num_defenders++;
            num_battle_units++;
        }
    }
    if (combat_defender == PLAYER_NONE)
        combat_defender = PLAYER_UNOWNED;
    if (combat_attacker == PLAYER_NONE)
        combat_attacker = PLAYER_UNOWNED;
    if (combat_defender != human_player)
        combat_opponent = combat_defender;
    if (combat_opponent == PLAYER_NONE)
        combat_opponent = PLAYER_UNOWNED;
    if (combat_attacker == human_player) {
        human_side = combat_attacker;
        computer_side = combat_defender;
    } else {
        human_side = combat_defender;
        computer_side = combat_attacker;
    }
    for (i = 0; i < num_battle_units; i++) {
        battle_units[i].x = 0;
        battle_units[i].y = 0;
        battle_units[i].facing_x = 0;
        battle_units[i].facing_y = 0;
        battle_units[i].move_step = 0;
        battle_units[i].enchantment_outline = 0;
        battle_units[i].figures_hit = 0;
        battle_units[i].moving = 0;
        battle_units[i].action = ACTION_NONE;
        battle_units[i].hit_severity = 0;
        battle_units[i].unused_5A = 0;
        battle_units[i].always_animated = 0;
        battle_units[i].melee_animation = MELEE_ANIMATION_NONE;
        battle_units[i].picture_effect = PICTURE_EFFECT_NONE;
        battle_units[i].animated_moving = 0;
        if (combat_target_type == COMBAT_TARGET_CITY
            && unit_types[unit_list[battle_units[i].unit_idx].unit_type].transport_capacity > 0
            && (battle_units[i].movement_flags & ABILITY_SAILING)
            && (battle_units[i].movement_flags & ABILITY_FLYING) == 0)
            battle_units[i].status = BATTLE_SITTING_OUT;  /* a sailing transport sits out a city combat */
    }
    Deploy_Battle_Units(combat_attacker);
    Deploy_Battle_Units(combat_defender);
    if (wizard_records[combat_attacker].casting_spell == SPELL_SPELL_OF_RETURN)
        wizard_records[combat_attacker].combat_skill_left = 0;
    else
        wizard_records[combat_attacker].combat_skill_left = wizard_records[combat_attacker].skill;
    if (combat_defender != PLAYER_UNOWNED) {
        if (wizard_records[combat_defender].casting_spell == SPELL_SPELL_OF_RETURN)
            wizard_records[combat_defender].combat_skill_left = 0;
        else
            wizard_records[combat_defender].combat_skill_left = wizard_records[combat_defender].skill;
    } else
        /* LATENT BUG: a combat with no defending player would set a word of other data to 0, as one
           with no attacking player would overwrite one above. combat_defender (combat_attacker) -1 is
           made 6 above, and wizard_records[6] lies past the neutral player's record; but Run_Combat's
           only caller, Resolve_Group_Attack, always passes players 0 to 5 for both sides. */
        wizard_records[combat_defender].combat_skill_left = 0;
    return num_defenders;
}

/* 1 if the battle unit's movement flags say it flies and neither Web nor Black Sleep holds it; else 0. */
int far Battle_Unit_Has_Flying_Movement(int battle_unit_idx)
{
    int flying = 0;

    if (battle_units[battle_unit_idx].movement_flags & ABILITY_FLYING) flying = 1;
    if (battle_units[battle_unit_idx].combat_spells & COMBAT_SPELL_WEB) flying = 0;
    if (battle_units[battle_unit_idx].combat_spells & COMBAT_SPELL_BLACK_SLEEP) flying = 0;
    return flying;
}

/* 1 if the battle unit flies (Wind Walking, Flight, its unit type's or its own movement flags)
   and neither Web nor Black Sleep holds it; else 0. The second parameter is not used.
   Changed in CP 1.60 (W108FIX): Wind Walking no longer counts as flying in combat. */
int far Battle_Unit_Is_Flying(int battle_unit_idx, int unused)
{
    unsigned long enchantments;
    int flying = 0;

    enchantments = battle_units[battle_unit_idx].combat_enchantments
        | unit_list[battle_units[battle_unit_idx].unit_idx].enchantments
        | battle_units[battle_unit_idx].item_enchantments;
    if (enchantments & ENCHANTMENT_WIND_WALKING) flying = 1;
    if (enchantments & ENCHANTMENT_FLIGHT) flying = 1;
    if (unit_types[unit_list[battle_units[battle_unit_idx].unit_idx].unit_type].movement_flags & ABILITY_FLYING)
        flying = 1;
    if (battle_units[battle_unit_idx].movement_flags & ABILITY_FLYING) flying = 1;
    if (battle_units[battle_unit_idx].combat_spells & COMBAT_SPELL_WEB) flying = 0;
    if (battle_units[battle_unit_idx].combat_spells & COMBAT_SPELL_BLACK_SLEEP) flying = 0;
    return flying;
}

/* 1 if battle unit attacker_idx can reach target_idx: always, unless the target flies and the
   attacker neither flies nor has a ranged attack of any kind; else 0. */
int far Attacker_Can_Reach_Target(int attacker_idx, int target_idx)
{
    int attacker_flying, target_flying;
    int result = 0;

    attacker_flying = Battle_Unit_Is_Flying(attacker_idx, 1);
    target_flying = Battle_Unit_Is_Flying(target_idx, 1);
    if (attacker_flying == 1)
        result = 1;
    else if (target_flying == 1) {
        if (battle_units[attacker_idx].ranged_attack_type > 0)
            result = 1;
        else
            result = 0;
    } else
        result = 1;
    return result;
}

/* Stops the sound playing and returns the battle unit's movement sound, loaded into world_data_space
   past its mark, which is undone at once: the sound stays there until the space is next filled. */
int far Get_Battle_Unit_Move_Sound(int battle_unit_idx)
{
    int sound;

    if (settings.sound_effects == 1)
        Play_Music_Or_Sound(silent_sound);
    Mark_Space(world_data_space);
    sound = Load_Battle_Unit_Move_Sound(battle_unit_idx);
    Undo_Space_To_Mark(world_data_space);
    return sound;
}

/* Gives combat back to the player when they stop Auto: turns auto_combat off, makes their next
   battle unit that can move the active one and fills combat_grid for it. */
void far End_Auto_Combat(void)
{
    auto_combat = 0;
    Activate_Next_Battle_Unit(human_player);
    Fill_Combat_Grid();
}

/* Writes into message_buffer "While fleeing you lost: " and how many of each unit type (up to 9 kinds) in the
   count entries of unit_types_lost, e.g. "... 2 Spearmen and 1 Priest."; "" if count < 1. */
void far Build_Flee_Losses_Message(int count, int *unit_types_lost)
{
    int j, listed, num_kinds;
    char number[6];
    int last;
    int kinds[MAX_STACK_UNITS][2];  /* [0] unit type, [1] how many were lost */
    int i;

    if (count > 0) {
        for (i = 0; i < MAX_STACK_UNITS; i++)
            kinds[i][1] = 0;
        num_kinds = 0;
        for (i = 0; i < count; i++) {
            listed = 0;
            for (j = 0; j < num_kinds; j++) {
                if (kinds[j][0] == unit_types_lost[i]) {
                    kinds[j][1] = kinds[j][1] + 1;
                    listed = 1;
                }
            }
            if (listed == 0) {
                kinds[num_kinds][0] = unit_types_lost[i];
                kinds[num_kinds][1] = kinds[num_kinds][1] + 1;
                num_kinds++;
            }
        }
        strcpy(message_buffer, "While fleeing you lost: ");
        listed = 0;
        for (i = 0; i < num_kinds; i++) {
            Add_List_Separator(&listed, num_kinds, message_buffer);
            itoa(kinds[i][1], number, 10);
            strcat(message_buffer, number);
            strcat(message_buffer, " ");  /* BCC stores this " " in the tail of "While fleeing you lost: " */
            strcat(message_buffer, unit_types[kinds[i][0]].name);
            if (kinds[i][1] == 1) {
                /* one lost: drop the plural 's', but not from the Huntress's or the Priestess's name */
                if (kinds[i][0] == UNIT_HERO_HUNTRESS || kinds[i][0] == UNIT_HERO_PRIESTESS)
                    continue;
                last = strlen(message_buffer) - 1;
                if (message_buffer[last] == 's')
                    message_buffer[last] = 0;
            }
        }
        strcat(message_buffer, ".");
    } else
        strcpy(message_buffer, "");
}
