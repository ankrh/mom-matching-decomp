/*
 * Overland attacks: a group's attack on another group, a city or a lair, fought on the combat map
 * or as a strategic combat and its outcome settled on the map; the lair's guards put on the map for
 * the combat; and showing the combat's square.
 */
#include "GLOBALS.H"

/* Resolves player's group of count units attacking target (by combat_target_type: a unit_list
   index, whose group it attacks; a city's owner; the neutral player at a lair); returns 1 if it won.
   Changed in CP 1.60 (IW064): the items of heroes slain in a strategic combat go to the winner, as
   after a fought combat, instead of being lost.
   Changed in CP 1.60 (W106DIPL): attacking a wizard despite a treaty lowers its relations by 20
   instead of 40, with a message that it ends the treaty (MESSAGE_ENDS_TREATY + 2) instead of
   MESSAGE_TREATY_BROKEN, and a failed attack on its city by 25 instead of 20, on its fortress
   city by 41 instead of 60.
   Changed in CP 1.60 (W107FIX): taking a wizard's outpost counts as taking a city: it angers the
   wizard and starts a war, and the outpost changes hands instead of being removed.
   Changed in CP 1.60 (W390DIPL): the attacker is counted as the one breaking the treaty.
   Changed in CP 1.60 (W419DIPL): taking a wizard's city queues its declaration of war first, ahead
   of other messages, instead of costing 40 mood.
   Changed in CP 1.60 (W438DIPL): taking a wizard's city brings its declaration of war (MESSAGE_DECLARES_WAR),
   instead of the threat over attacked cities (MESSAGE_WARNS_OF_ATTACKED_CITY).
   Changed in CP 1.60 (W546AI): a computer wizard's group calls its attack off, as against a wizard
   it has a pact or alliance with, when the computer wizard has no hostility toward the defender. */
int far Resolve_Group_Attack(int player, int target, int count, int *units)
{
    int result;
    int attacker;
    int num_defenders;  /* the city's owner's units in the city */
    int num_items;
    int empty_city;     /* 1 if the city fought over is left with no population: it is removed */
    int items[18];      /* the slain heroes' items, at most 18 */
    register int i;
    int defender;

    empty_city = 0;
    city_razed = 0;
    num_cur_group_units = 0;
    attacker = player;
    defender = target;
    /* the group fights from the square it attacks from */
    for (i = 0; i < count; i++) {
        unit_list[units[i]].x = attack_from_x;
        unit_list[units[i]].y = attack_from_y;
    }
    /* the neutral player attacks neither its own units or cities nor a lair */
    if (attacker == PLAYER_NEUTRAL) {
        switch (combat_target_type) {
        case COMBAT_TARGET_UNITS:
            if (unit_list[defender].owner == PLAYER_NEUTRAL) {
                for (i = 0; i < count; i++)
                    unit_list[units[i]].order = ORDER_NONE;
                combat_target_idx = -1;
                combat_target_type = COMBAT_TARGET_NONE;
                return 0;
            }
            break;
        case COMBAT_TARGET_CITY:
            if (city_list[combat_target_idx].owner == PLAYER_NEUTRAL) {
                for (i = 0; i < count; i++)
                    unit_list[units[i]].order = ORDER_NONE;
                combat_target_idx = -1;
                combat_target_type = COMBAT_TARGET_NONE;
                return 0;
            }
            break;
        case COMBAT_TARGET_LAIR:
            for (i = 0; i < count; i++)
                unit_list[units[i]].order = ORDER_NONE;
            combat_target_idx = -1;
            combat_target_type = COMBAT_TARGET_NONE;
            return 0;
            break;
        }
    }
    switch (combat_target_type) {
    case COMBAT_TARGET_UNITS:
        combat_x = unit_list[defender].x;
        combat_y = unit_list[defender].y;
        combat_plane = unit_list[defender].plane;
        defender = unit_list[defender].owner;
        break;
    case COMBAT_TARGET_CITY:
        wizard_records[PLAYER_NEUTRAL].banner = BANNER_NEUTRAL;
        combat_x = city_list[combat_target_idx].x;
        combat_y = city_list[combat_target_idx].y;
        combat_plane = city_list[combat_target_idx].plane;
        num_defenders = 0;
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == combat_x && unit_list[i].y == combat_y &&
                unit_list[i].plane == combat_plane && unit_list[i].owner == defender)
                num_defenders++;
        }
        break;
    case COMBAT_TARGET_LAIR:
        wizard_records[PLAYER_NEUTRAL].banner = BANNER_NEUTRAL;
        Create_Lair_Guards(combat_target_idx);
        combat_x = lair_sites[combat_target_idx].x;
        combat_y = lair_sites[combat_target_idx].y;
        combat_plane = lair_sites[combat_target_idx].plane;
        break;
    }
    /* a wizard pact (1) or alliance (2): the human player may break it, a computer wizard backs off */
    if (attacker < PLAYER_NEUTRAL && defender < PLAYER_NEUTRAL &&
        (combat_target_type == COMBAT_TARGET_CITY || combat_target_type == COMBAT_TARGET_UNITS) &&
        (wizard_records[defender].treaty[attacker] == TREATY_ALLIANCE ||
        wizard_records[defender].treaty[attacker] == TREATY_WIZARD_PACT)) {
        if (attacker == human_player) {
            strcpy(message_buffer, "You have a treaty with ");
            strcat(message_buffer, wizard_records[defender].name);
            strcat(message_buffer, ".  Do you still wish to attack?");
            if (Show_Confirm_Box(message_buffer) == 0) {
                combat_target_idx = -1;
                combat_target_type = COMBAT_TARGET_NONE;
                return 0;
            } else if (attacker < NUM_PLAYERS && defender < NUM_PLAYERS) {
                Change_Relations(-40, attacker, defender, MESSAGE_TREATY_BROKEN, 0, 0);
                Break_Treaty(defender, attacker);
            }
        } else {
            for (i = 0; i < count; i++)
                unit_list[units[i]].order = ORDER_NONE;
            combat_target_idx = -1;
            combat_target_type = COMBAT_TARGET_NONE;
            return 0;
        }
    }
    if (combat_target_type == COMBAT_TARGET_CITY && num_defenders < 1) {
        result = 1;
        num_items = 0;
        Conquer_Undefended_City(count, units);
    } else if ((attacker == human_player || defender == human_player) && settings.strategic_combat_only == 0) {
        Fade_Music_And_Stop_Sound();
        result = Run_Combat(attacker, defender, units, count, combat_x, combat_y, combat_plane,
            &num_items, items);
        Play_Background_Music();
    } else {
        result = Resolve_Strategic_Combat(units, count, combat_x, combat_y, combat_plane, &num_items,
            items);
        /* the items of heroes slain in a strategic combat go to no one: they are lost */
        /* BUG: once heroes slain so have carried enough items with them, no new item can be made in
           that game. Nothing calls Destroy_Item for the lost ones, so each keeps one of item_list's
           MAX_ITEMS records, and Add_New_Item finds none free when all are taken. */
        num_items = 0;
    }
    if (result == 1) {
        /* units recalled to the summoning circle during the combat stay there,
           done for the turn; the rest move onto the square won */
        for (i = 0; i < count; i++) {
            if (unit_list[units[i]].owner == OWNER_RECALLED) {
                unit_list[units[i]].owner = attacker;
                unit_list[units[i]].finished = 1;
            } else {
                unit_list[units[i]].x = combat_x;
                unit_list[units[i]].y = combat_y;
                unit_list[units[i]].plane = combat_plane;
            }
        }
        found_items_at_square = 1;
        found_items_x = combat_x;
        found_items_y = combat_y;
        found_items_plane = combat_plane;
        Give_Items_To_Player(attacker, num_items, items);
        found_items_at_square = 0;
        /* a city taken: kept unless razed; neutral monsters (a fantastic lead unit) take no city */
        if (combat_target_type == COMBAT_TARGET_CITY && city_list[combat_target_idx].owner != attacker) {
            if (city_list[combat_target_idx].size != CITY_OUTPOST) {
                if (attacker < NUM_PLAYERS && defender < NUM_PLAYERS)
                    Change_Relations(-40, attacker, defender, MESSAGE_WARNS_OF_ATTACKED_CITY, combat_target_idx, 0);
                if (attacker == PLAYER_NEUTRAL &&
                    (unit_types[unit_list[units[0]].unit_type].abilities & ABILITY_FANTASTIC)) {
                } else {
                    if (attacker < NUM_PLAYERS && defender < NUM_PLAYERS)
                        Declare_War(attacker, defender);
                    if (city_razed == 0) {
                        Change_City_Owner(combat_target_idx, attacker);
                        if (attacker != human_player)
                            city_list[combat_target_idx].producing = PRODUCING_COMPUTER_CHOOSES;
                    }
                }
            } else if (attacker == PLAYER_NEUTRAL &&
                (unit_types[unit_list[units[0]].unit_type].abilities & ABILITY_FANTASTIC)) {
            } else
                empty_city = 1;
        }
    } else {
        Give_Items_To_Player(defender, num_items, items);
        found_items_at_square = 0;
        /* a city the defender held: back to it if the combat left it in other hands; else a failed
           attack angers it, the more if the city holds its fortress */
        if (combat_target_type == COMBAT_TARGET_CITY) {
            if (city_list[combat_target_idx].owner != defender) {
                if (city_list[combat_target_idx].size != CITY_OUTPOST) {
                    if (city_razed == 0)
                        Change_City_Owner(combat_target_idx, defender);
                } else
                    empty_city = 1;
            } else if (attacker < NUM_PLAYERS && defender < NUM_PLAYERS &&
                city_list[combat_target_idx].size != CITY_OUTPOST) {
                if (Find_Fortress_City(defender) == combat_target_idx)
                    Change_Relations(-60, attacker, defender, MESSAGE_WARNS_OF_ATTACKED_CITY, combat_target_idx, 0);
                else
                    Change_Relations(-20, attacker, defender, MESSAGE_WARNS_OF_ATTACKED_CITY, combat_target_idx, 0);
            }
        }
    }
    Provoke_Hostility(attacker, defender);
    /* a city left without people, or razed, is removed from the map */
    if (empty_city == 1) {
        Change_City_Owner(combat_target_idx, attacker);
        Remove_City(combat_target_idx);
        city_razed = 0;
    }
    /* BUG: when monsters take an undefended outpost and reduce it to ruins, the next city in
       city_list vanishes from the map as well (unless the outpost was the last). An outpost's
       population is 0, so Conquer_Undefended_City sets city_razed to 1, and its
       Turn_City_Into_Ruins has already removed the city, moving the later cities down; this
       removes city_list[combat_target_idx] again, now the next city. Fixed in CP 1.60 (W526FIX). */
    if (city_razed == 1) {
        Change_City_Owner(combat_target_idx, attacker);
        Remove_City(combat_target_idx);
        city_razed = 0;
    }
    combat_target_idx = -1;
    combat_target_type = COMBAT_TARGET_NONE;
    Empty_Combat_End_Hook();
    Reset_Screen_Space();
    if (attacker == human_player || defender == human_player) {
        Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
        Redraw_And_Show_Main_Screen();
        Copy_Shown_Page_To_Back_Page();
    }
    return result;
}

/* Puts the guards left in lair_sites[lair] on the map as the neutral player's units for a combat,
   first guards then second, at most nine; guards of a normal unit type (below 154) are undead. */
void far Create_Lair_Guards(int lair)
{
    int num_created, num_guards;
    int i;

    num_guards = lair_sites[lair].guard1_count & 15;
    num_created = 0;
    for (i = 0; i < num_guards && num_created < MAX_STACK_UNITS; i++) {
        if (Add_Unit(lair_sites[lair].guard1_unit_type, PLAYER_NEUTRAL, lair_sites[lair].x, lair_sites[lair].y,
                lair_sites[lair].plane, HOME_CITY_NO_LIMIT) == 1) {
            if (lair_sites[lair].guard1_unit_type < UNIT_MAGIC_SPIRIT)
                unit_list[unit_count - 1].mutations = unit_list[unit_count - 1].mutations | MUTATION_UNDEAD;
            num_created++;
        }
    }
    num_guards = lair_sites[lair].guard2_count & 15;
    for (i = 0; i < num_guards && num_created < MAX_STACK_UNITS; i++) {
        if (Add_Unit(lair_sites[lair].guard2_unit_type, PLAYER_NEUTRAL, lair_sites[lair].x, lair_sites[lair].y,
                lair_sites[lair].plane, HOME_CITY_NO_LIMIT) == 1) {
            if (lair_sites[lair].guard2_unit_type < UNIT_MAGIC_SPIRIT)
                unit_list[unit_count - 1].mutations = unit_list[unit_count - 1].mutations | MUTATION_UNDEAD;
            num_created++;
        }
    }
}

/* Sends a player's units standing at lair_sites[lair] against its guardians (the neutral player); returns 1
   if the player won. */
int far Attack_Lair(int lair, int player)
{
    int won;   /* the original's own local: returning the call directly changes the frame */
    int num_units;
    int units[MAX_STACK_UNITS];

    List_Owner_Units_At(lair_sites[lair].x, lair_sites[lair].y, lair_sites[lair].plane,
        player, &num_units, units);
    won = Resolve_Group_Attack(player, PLAYER_NEUTRAL, num_units, units);
    return won;
}

/* Makes the human player's group on unit's square (on plane) attack target_unit's group, from that
   square. Nothing in the game calls it. */
void far Unused_Human_Group_Attack_Unit(int target_unit, int unit, int plane)
{
    int num_units, y, on_plane, defender;
    int units[MAX_STACK_UNITS];
    register int u, x;

    u = unit;
    x = unit_list[u].x;
    y = unit_list[u].y;
    on_plane = plane;
    defender = unit_list[target_unit].owner;
    attack_from_x = x;
    attack_from_y = y;
    combat_target_type = COMBAT_TARGET_UNITS;
    List_Owner_Units_At(x, y, on_plane, human_player, &num_units, units);
    /* LATENT BUG: the human player's group would attack not target_unit's group but the group on
       the square of whichever unit's unit_list index equals the target's owner (0..5). An attack
       on a group (COMBAT_TARGET_UNITS) takes a unit_list index as its target, but this passes
       defender, unit_list[target_unit].owner. Nothing in the game calls this routine. */
    Resolve_Group_Attack(human_player, defender, num_units, units);
}

/* After an attack, makes the defender hostile toward the attacker (war if they are at war, none
   if allied) and restarts the defender's hostility timer at 16..25 turns.
   Changed in CP 1.60 (W401DIPL): an attack raises the defender's hostility toward the attacker to 2
   only if it is lower, never lowering it, and no longer sets it to 3 at war or to 0 with an
   alliance. */
void far Provoke_Hostility(int attacker, int defender)
{
    wizard_records[defender].hostility[attacker] = HOSTILITY_HOSTILE;
    if (wizard_records[defender].treaty[attacker] >= TREATY_WAR)
        wizard_records[defender].hostility[attacker] = HOSTILITY_WAR;
    if (wizard_records[defender].treaty[attacker] == TREATY_ALLIANCE)
        wizard_records[defender].hostility[attacker] = HOSTILITY_NONE;
    wizard_records[defender].hostility_timer = Roll_Die(10) + 15;
}

/* Briefly shows the combat's square (combat_x, combat_y, combat_plane) on the overland main
   screen, drawn and held for 6 ticks, then puts the map view's position back as it was. */
void far Unused_Show_Combat_Square(void)
{
    int saved_view_x, saved_view_y, view_x, view_y;

    saved_view_x = map_view_x;
    saved_view_y = map_view_y;
    /* LATENT BUG: the combat's square would be shown in a view picked by stack garbage: where the
       garbage happens to put the square in view, that view is kept (scrolled a square at its edge)
       instead of the map view's own. view_x, view_y are never set, to map_view_x, map_view_y,
       before Show_Square_In_Map_View reads them as the current view. Nothing in the game calls
       this routine. */
    Show_Square_In_Map_View(&view_x, &view_y, combat_x, combat_y, combat_plane);
    map_view_x = view_x;
    map_view_y = view_y;
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(view_x, view_y, combat_plane);
    Reset_Map_Draw();
    Build_Main_Screen_Minimap();
    Draw_Main_Screen(&view_x, &view_y, combat_plane, view_x, view_y, human_player);
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Reset_Map_Draw();
    Mark_Time();
    Wait_Ticks_After_Mark(6);
    map_view_x = saved_view_x;
    map_view_y = saved_view_y;
}
