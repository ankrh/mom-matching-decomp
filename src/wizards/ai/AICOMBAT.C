/*
 * The computer's combat turn: the order and target each of its battle units gets, and carrying it out.
 */
#include "GLOBALS.H"
int *combat_spell_spells;    /* by battle_units combat_spells bit: the spell it comes from (dispelling) */
int *enchantment_spells;    /* by unit enchantment bit (unit_list and battle_units): the spell it comes from
                               (dispelling) */
int combat_caster;     /* battle unit casting, or CASTER_WIZARD + the player when a wizard casts */
int ai_heroes_attack_all;     /* 1: computer heroes no longer avoid stronger enemies this turn */
int ai_idle_turns;     /* combat turns since a computer unit last moved, attacked or cast; -1 once one has this turn */
int ai_defend_walls;     /* 1: the computer defender still holds its walls; cleared when it gives them up */
int ai_wall_flags;     /* walls the computer fights by: AI_WALLS_ constants */

/*
 * Gives each of a player's live battle units its combat order: ACTION_MELEE without a ranged
 * attack, ACTION_SHOOT with one, then by the odds (Rate_Combat_Odds) and how the sides' caster mana and
 * Range compare, some ACTION_MELEE units ACTION_ADVANCE_TO_FRONT and some ACTION_SHOOT units ACTION_STEP_AND_SHOOT.
 * Returns 0 when either side has no rating left, else no value.
 * Changed in CP 1.60 (W130AI, W772AI): when the enemy army's rating is at least twice the
 * computer's, its flying units stay put to stall, unless the enemy has flyers or the better
 * firepower.
 * Changed in CP 1.60 (W315AI): the computer no longer orders units to advance only as far as the
 * front or to close in before shooting: each keeps its plain melee or ranged order.
 */
int far AI_Set_Battle_Unit_Orders(int player)
{
    int own_firepower;          /* caster mana / 4 of each unit, plus the last ranged unit's Range */
    int enemy_firepower;
    int odds;
    int firepower_lead;
    int melee_rating;           /* the rating of the player's units ordered ACTION_MELEE */
    int own_rating;
    int enemy_rating;
    int margin;
    int i;

    own_firepower = 0;
    enemy_firepower = 0;
    own_rating = 0;
    enemy_rating = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE) {
            if (battle_units[i].owner == player) {
                if (Battle_Unit_Has_Ranged_Attack(i))
                    battle_units[i].action = ACTION_SHOOT;
                else
                    battle_units[i].action = ACTION_MELEE;
                own_rating += Battle_Unit_Rating(i);
                own_firepower += battle_units[i].mana / 4;
            } else {
                enemy_rating += Battle_Unit_Rating(i);
                enemy_firepower += battle_units[i].mana / 4;
            }
        }
    }
    own_firepower += Last_Ranged_Battle_Unit_Range(player);
    if (player == combat_attacker)
        enemy_firepower += Last_Ranged_Battle_Unit_Range(combat_defender);
    else
        enemy_firepower += Last_Ranged_Battle_Unit_Range(combat_attacker);
    if (own_rating == 0 || enemy_rating == 0)
        return 0;
    odds = Rate_Combat_Odds(player);
    firepower_lead = own_firepower - enemy_firepower;
    melee_rating = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
            && battle_units[i].action == ACTION_MELEE)
            melee_rating += Battle_Unit_Rating(i);
    }
    margin = Roll_Die(3) - 4;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status != BATTLE_ACTIVE)
            continue;
        if (battle_units[i].owner != player)
            continue;
        switch (odds) {
        case 0:
        case 1:
            if (battle_units[i].action == ACTION_MELEE && firepower_lead > margin && own_firepower > 0)
                battle_units[i].action = ACTION_ADVANCE_TO_FRONT;
            break;
        case 2:
            /* the original divides before it checks melee_rating for 0: harmless, as a unit ordered ACTION_MELEE
               adds its rating, never 0 for a unit with hit points left, to melee_rating */
            if (battle_units[i].action == ACTION_MELEE && enemy_rating / melee_rating > 2
                && firepower_lead > margin && own_firepower > 0)
                battle_units[i].action = ACTION_ADVANCE_TO_FRONT;
            if (battle_units[i].action == ACTION_SHOOT && melee_rating != 0
                && enemy_rating / melee_rating <= 2 && firepower_lead >= 0
                && (ai_wall_flags == 0 || battle_units[i].owner == combat_attacker))
                battle_units[i].action = ACTION_STEP_AND_SHOOT;
            break;
        case 3:
            if (battle_units[i].action == ACTION_MELEE) {
                if (firepower_lead > 0)
                    battle_units[i].action = ACTION_ADVANCE_TO_FRONT;
            } else if (firepower_lead < 0)
                battle_units[i].action = ACTION_STEP_AND_SHOOT;
            break;
        default:
            if (battle_units[i].action == ACTION_SHOOT && Roll_Die(2) == 1)
                battle_units[i].action = ACTION_STEP_AND_SHOOT;
            break;
        }
    }
}

/*
 * Carries out a computer battle unit's order: moves to and/or attacks its target while its moves last,
 * retargeting when the target falls, or casts its spell; then it is Done or out of moves.
 * (front_x, front_y): the side's front square (AI_Move_Battle_Unit_Along_Path); (0, 0) for none, then
 * the target's square stands for it.
 * Changed in CP 1.60 (W254AI): any attacking unit with nothing to fight in a city combat moves into
 * the city to damage it, not only monsters.
 * Changed in CP 1.60 (W408AI): a unit with no melee attack still fights in melee if it has a
 * Thrown, Breath or Gaze attack or a touch attack.
 * Changed in CP 1.60 (W551AI): a caster whose cast comes to nothing carries out whatever order it
 * is then given instead of only shooting at or closing on a target.
 */
void far AI_Carry_Out_Battle_Unit_Order(int unit, int front_x, int front_y)
{
    int last_moves;             /* the unit's moves before its last step or attack; first a battle unit index */
    int cast_result;            /* Cast_Combat_Spell's */
    int go_for_target;          /* 0: the unit headed for the city gate instead */

    /* BUG: a computer caster whose spell comes to nothing, when its side holds to no front square, may
       stop short of the enemy it then goes for. Given (0, 0), it takes the square of its target_idx, mostly
       -1 for ACTION_CAST, and battle_units[-1] wraps to memory far past the table in its segment: that stray
       square limits its moves in AI_Move_Battle_Unit_Along_Path. */
    if (front_x == 0 && front_y == 0) {
        front_x = battle_units[battle_units[unit].target_idx].x;
        front_y = battle_units[battle_units[unit].target_idx].y;
    }
    Set_Active_Battle_Unit(unit);
    active_battle_unit = unit;
    switch (battle_units[unit].action) {
    case ACTION_MELEE:                  /* melee: close in on the target and fight it while its moves last */
        if (battle_units[unit].melee != 0) {
            if ((ai_wall_flags & AI_WALLS_CITY_WALLS) && battle_units[unit].target_idx == -1) {
                go_for_target = 0;
                /* BUG: an attacking computer unit with no target before City Walls (as one that can neither
                   fly nor shoot, facing a flier) never takes the enemy standing in the gate (8, 12) for its
                   target, but stands where it is with its moves unspent: it makes for the gate square, which
                   that enemy blocks. The test target_idx != -1 is never true here, where target_idx is -1. */
                if (battle_units[unit].owner == combat_attacker && battle_units[unit].target_idx != -1) {
                    for (last_moves = 0; last_moves < num_battle_units; last_moves++) {
                        if (battle_units[last_moves].x == CITY_GATE_X && battle_units[last_moves].y == CITY_GATE_Y
                            && battle_units[unit].owner != battle_units[last_moves].owner
                            && battle_units[last_moves].status == BATTLE_ACTIVE) {
                            battle_units[unit].target_idx = last_moves;
                            go_for_target = 1;
                        }
                    }
                    if (go_for_target == 0)
                        AI_Move_Battle_Unit(unit, CITY_GATE_X, CITY_GATE_Y, TARGET_NO_DETOUR, CITY_GATE_X, CITY_GATE_Y);
                } else
                    AI_Move_Battle_Unit(unit, CITY_GATE_X, CITY_GATE_Y, TARGET_NO_DETOUR, CITY_GATE_X, CITY_GATE_Y);
            } else
                go_for_target = 1;
            if (go_for_target == 1) {
                last_moves = 220;
                /* attacking monsters with nothing to fight in a city combat */
                if (battle_units[unit].target_idx == -1 && battle_units[unit].owner == PLAYER_NEUTRAL
                    && battle_units[unit].owner == combat_attacker
                    && combat_target_type == COMBAT_TARGET_CITY)
                    AI_Move_Battle_Unit(unit, 0, 0, -1, 0, 0);
                else {
                    while (battle_units[unit].moves < last_moves && battle_units[unit].target_idx > -1
                        && battle_units[unit].moves > 0 && battle_units[unit].status == BATTLE_ACTIVE) {
                        last_moves = battle_units[unit].moves;
                        if (battle_units[unit].target_idx >= 0)
                            AI_Move_Battle_Unit(unit, battle_units[battle_units[unit].target_idx].x,
                                battle_units[battle_units[unit].target_idx].y, battle_units[unit].target_idx,
                                front_x, front_y);
                        if (battle_units[battle_units[unit].target_idx].status != BATTLE_ACTIVE)
                            AI_Set_Battle_Unit_Target(unit, 0);
                    }
                }
            }
        }
        battle_units[unit].action = ACTION_DONE;
        break;
    /* ranged: one step nearer the target, unless next to it, then shoot until out of moves */
    case ACTION_STEP_AND_SHOOT:
        if (battle_units[unit].target_idx >= 0) {
            if (Battle_Unit_Distance(unit, battle_units[unit].target_idx) != 1) {
                last_moves = battle_units[unit].moves;
                battle_units[unit].moves = 1;
                AI_Move_Battle_Unit(unit, battle_units[battle_units[unit].target_idx].x,
                    battle_units[battle_units[unit].target_idx].y, battle_units[unit].target_idx, front_x, front_y);
                battle_units[unit].moves = last_moves + battle_units[unit].moves - 1;
            }
            while (battle_units[unit].moves > 0 && battle_units[unit].target_idx > -1) {
                Battle_Unit_Attack(unit, battle_units[unit].target_idx, 0, 0);
                if (battle_units[battle_units[unit].target_idx].status != BATTLE_ACTIVE)
                    AI_Set_Battle_Unit_Target(unit, 0);
            }
        }
        battle_units[unit].action = ACTION_DONE;
        break;
    case ACTION_ADVANCE_TO_FRONT:                  /* advance toward the target, no further than the front */
        if (battle_units[unit].target_idx >= 0) {
            AI_Move_Battle_Unit(unit, battle_units[battle_units[unit].target_idx].x,
                battle_units[battle_units[unit].target_idx].y, battle_units[unit].target_idx, front_x, front_y);
            if (battle_units[battle_units[unit].target_idx].status != BATTLE_ACTIVE)
                AI_Set_Battle_Unit_Target(unit, 0);
        }
        battle_units[unit].action = ACTION_DONE;
        break;
    case ACTION_SHOOT:                  /* ranged: shoot the target, or close in once out of ammo or mana */
        if (battle_units[unit].target_idx >= 0) {
            last_moves = 220;
            while (battle_units[unit].moves < last_moves && battle_units[unit].target_idx > -1
                && battle_units[unit].moves > 0 && battle_units[unit].status == BATTLE_ACTIVE) {
                last_moves = battle_units[unit].moves;
                if (battle_units[unit].ranged_attack_type == RANGED_NONE)
                    AI_Move_Battle_Unit(unit, battle_units[battle_units[unit].target_idx].x,
                        battle_units[battle_units[unit].target_idx].y, battle_units[unit].target_idx, front_x,
                        front_y);
                else
                    Battle_Unit_Attack(unit, battle_units[unit].target_idx, 0, 0);
                if (battle_units[battle_units[unit].target_idx].status != BATTLE_ACTIVE)
                    AI_Set_Battle_Unit_Target(unit, 0);
            }
        }
        battle_units[unit].action = ACTION_DONE;
        break;
    case ACTION_DOOM_BOLT:                  /* Doombolt Spell, used up */
        battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ ABILITY_DOOM_BOLT_SPELL;
        Apply_Combat_Spell(SPELL_DOOM_BOLT, battle_units[unit].target_idx, unit,
            battle_units[battle_units[unit].target_idx].x, battle_units[battle_units[unit].target_idx].y, 0, 1);
        battle_units[unit].moves = 0;
        break;
    case ACTION_FIREBALL:                  /* Fire Ball Spell, used up */
        battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ ABILITY_FIREBALL_SPELL;
        Apply_Combat_Spell(SPELL_FIREBALL, battle_units[unit].target_idx, unit,
            battle_units[battle_units[unit].target_idx].x, battle_units[battle_units[unit].target_idx].y, 0, 1);
        battle_units[unit].moves = 0;
        break;
    case ACTION_SUMMON_DEMONS:
        Use_Summon_Demons(unit);
        battle_units[unit].moves = 0;
        break;
    case ACTION_WEB:                  /* Web Spell, used up */
        battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ ABILITY_WEB_SPELL;
        Apply_Combat_Spell(SPELL_WEB, battle_units[unit].target_idx, unit,
            battle_units[battle_units[unit].target_idx].x, battle_units[battle_units[unit].target_idx].y, 0, 1);
        battle_units[unit].moves = 0;
        break;
    case ACTION_ITEM_SPELL:                  /* its hero's item spell */
    case ACTION_CAST:                  /* a caster's spell */
        cast_result = Cast_Combat_Spell(unit, combat_x, combat_y, combat_plane);
        if (cast_result == CAST_NOTHING) {
            /* it cast nothing: it takes a target to fight instead, as for ACTION_SHOOT; having cast, it is
               out of moves */
            AI_Set_Battle_Unit_Target(unit, 1);
            if (battle_units[unit].target_idx >= 0) {
                last_moves = 220;
                while (battle_units[unit].moves < last_moves && battle_units[unit].target_idx > -1
                    && battle_units[unit].moves > 0) {
                    last_moves = battle_units[unit].moves;
                    if (battle_units[unit].ranged_attack_type == RANGED_NONE)
                        AI_Move_Battle_Unit(unit, battle_units[battle_units[unit].target_idx].x,
                            battle_units[battle_units[unit].target_idx].y, battle_units[unit].target_idx, front_x,
                            front_y);
                    else
                        Battle_Unit_Attack(unit, battle_units[unit].target_idx, 0, 0);
                    if (battle_units[battle_units[unit].target_idx].status != BATTLE_ACTIVE)
                        AI_Set_Battle_Unit_Target(unit, 0);
                }
            }
        } else
            battle_units[unit].moves = 0;
        battle_units[unit].action = ACTION_DONE;
        break;
    }
    if (battle_units[unit].moves < 0)
        battle_units[unit].moves = 0;
}

/* Insertion-sorts count battle unit indices in list by the units' moves left, fewest first.
   Changed in CP 1.60 (W569FIX): its bytes hold part of AI_Move_Battle_Unit_Along_Path's new
   code. */
void far Sort_Battle_Units_By_Moves(int *list, int count)
{
    char unit;                  /* char, not int: the code keeps the unit index in a byte */
    int i;
    signed char other_moves;
    signed char unit_moves;
    signed char j;

    for (i = 1; i < count; i++) {
        unit = list[i];
        j = i - 1;
        other_moves = battle_units[list[j]].moves;
        unit_moves = battle_units[unit].moves;
        while (j > -1 && other_moves > unit_moves) {
            list[j + 1] = list[j];
            j--;
            if (j > -1)
                other_moves = battle_units[list[j]].moves;
        }
        list[j + 1] = unit;
    }
}

/*
 * Finds the square a computer battle unit would reach this turn heading for its target, around
 * other units and vortexes, in *dest_x, *dest_y (AI_Take_Combat_Turn's front square); a unit ordered
 * ACTION_SHOOT or ACTION_ADVANCE_TO_FRONT gives its own square and returns 0, else no value.
 * Changed in CP 1.60 (W569FIX): its bytes hold part of AI_Move_Battle_Unit_Along_Path's new code.
 */
int far Find_Battle_Unit_Destination(int unit, int *dest_x, int *dest_y)
{
    int i;

    if (battle_units[unit].action == ACTION_ADVANCE_TO_FRONT || battle_units[unit].action == ACTION_SHOOT) {
        *dest_x = battle_units[unit].x;
        *dest_y = battle_units[unit].y;
        return 0;
    }
    Load_Combat_Move_Costs(unit);
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[unit].target_idx == i)
            combat_move_costs[battle_units[i].y * COMBAT_MAP_WIDTH + battle_units[i].x] = 2;
        else if (battle_units[i].status == BATTLE_ACTIVE)
            combat_move_costs[battle_units[i].y * COMBAT_MAP_WIDTH + battle_units[i].x] = COST_IMPASSABLE;
    }
    for (i = 0; i < num_vortexes; i++)
        combat_move_costs[vortexes[i].y * COMBAT_MAP_WIDTH + vortexes[i].x] = COST_IMPASSABLE;
    /* BUG: on a computer side's first combat turn, the front square its units hold to is a stray one, short
       of which they may stop. AI_Take_Combat_Turn asks this before it gives its units their targets, so
       target_idx is still -1 (Load_Battle_Unit's) and the path is sought to the square of battle_units[-1],
       which wraps to memory far past the table in its segment. Fixed in CP 1.60 (W262FIX). */
    Find_Combat_Path(battle_units[unit].x, battle_units[unit].y, battle_units[battle_units[unit].target_idx].x,
        battle_units[battle_units[unit].target_idx].y);
    /* step along the path until the unit's moves run out.
       BUG: when the unit has no path (as when hemmed in), the front square its side holds to is a stray
       one. With combat_path_length 0, step -1 is read, from before combat_path_x and combat_path_y.
       Fixed in CP 1.60 (W262FIX). */
    for (i = 0; i < combat_path_length && (i == 0
        || battle_units[unit].moves - combat_path_costs[combat_path_y[i - 1] * COMBAT_MAP_WIDTH + combat_path_x[i - 1]]
        > 0); i++)
        ;
    *dest_x = combat_path_x[i - 1];
    *dest_y = combat_path_y[i - 1];
}

/*
 * Plays a side's combat turn for the computer (also the human's side in Auto combat): decides whether to
 * hold its walls, gives orders, then targets and acts with each unit able to, and then once more with its heroes.
 * Changed in CP 1.60 (IW067): the side never holds to the front square of its middling melee unit:
 * each unit goes for its own target.
 * Changed in CP 1.60 (W263AI): outside city combats a melee unit with no target moves at random.
 * Changed in CP 1.60 (W399AI): a defender gives up its walls when the attacker's firepower exceeds
 * its own by more than 30, not only when it has none and the attacker more than 30, but holds to a
 * Wall of Darkness.
 * Changed in CP 1.60 (W562AI, W627FIX): the computer moves its units by kind, casters first, then
 * ranged units, then those with First Strike, a Thrown, Breath or Gaze attack or Armor Piercing,
 * then the other melee units, instead of in battle-unit order, and moves on from a unit that cannot
 * spend its moves.
 */
void far AI_Take_Combat_Turn(int player)
{
    int num_listed;
    int front_x;
    int front_y;
    int own_firepower;
    int enemy_firepower;
    int attacker_vortexes;
    /* the player's battle units ordered ACTION_MELEE or ACTION_ADVANCE_TO_FRONT, by moves */
    int list[MAX_BATTLE_UNITS];
    int i;

    /* attacking monsters that have done nothing for more than 3 combat turns leave the combat */
    if (player == PLAYER_NEUTRAL && player == combat_attacker && ai_idle_turns > 3) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == PLAYER_NEUTRAL)
                battle_units[i].status = BATTLE_DEAD;
        }
    }
    /* BUG: whether a computer defender gives up its walls, and whether a computer side holds to a front
       square, turn on stale values, not on the sides' firepower. own_firepower and enemy_firepower are
       never set to 0 first (AI_Set_Battle_Unit_Orders does so), so the Range is added to whatever the
       stack holds. Fixed in CP 1.60 (IW066). */
    own_firepower += Last_Ranged_Battle_Unit_Range(player);
    if (player == combat_attacker)
        enemy_firepower += Last_Ranged_Battle_Unit_Range(combat_defender);
    else
        enemy_firepower += Last_Ranged_Battle_Unit_Range(combat_attacker);
    ai_wall_flags = 0;
    if (combat_map->city_walls == 1)
        ai_wall_flags = ai_wall_flags | AI_WALLS_CITY_WALLS;
    if (combat_map->wall_of_darkness == 1)
        ai_wall_flags = ai_wall_flags | AI_WALLS_WALL_OF_DARKNESS;
    if (combat_map->wall_of_fire == 1)
        ai_wall_flags = ai_wall_flags | AI_WALLS_WALL_OF_FIRE;
    /* the defender gives up its walls for good when it is outshot with no ranged attack of its own, or the
       attacker has a Magic Vortex, Wrack, Call Lightning or (against a wizard) Mana Leak */
    if (player == combat_defender) {
        if (ai_defend_walls == 1) {
            attacker_vortexes = 0;
            if (num_vortexes > 0) {     /* redundant before the loop */
                for (i = 0; i < num_vortexes; i++) {
                    if (vortexes[i].owner == combat_attacker)
                        attacker_vortexes++;
                }
            }
            if (enemy_firepower > 30 && own_firepower == 0) {
                ai_wall_flags = 0;
                ai_defend_walls = 0;
            }
            if (attacker_vortexes > 0 || combat_wide_enchantments[COMBAT_WIDE_WRACK] > 0
                || combat_wide_enchantments[COMBAT_WIDE_CALL_LIGHTNING] > 0
                || (combat_wide_enchantments[COMBAT_WIDE_MANA_LEAK] > 0 && player < num_players)) {
                ai_wall_flags = 0;
                ai_defend_walls = 0;
            }
        } else
            ai_wall_flags = 0;
    }
    combat_winner = PLAYER_NONE;
    AI_Set_Battle_Unit_Orders(player);
    /* unless outshot, the side holds to the front square of its melee unit with the middling moves */
    if (own_firepower >= enemy_firepower) {
        num_listed = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player && battle_units[i].status == BATTLE_ACTIVE
                && (battle_units[i].action == ACTION_MELEE || battle_units[i].action == ACTION_ADVANCE_TO_FRONT)) {
                list[num_listed] = i;
                num_listed++;
            }
        }
        Sort_Battle_Units_By_Moves(list, num_listed);
        /* BUG: a computer side whose units all have ranged attacks holds to a stray front square. With no
           unit ordered ACTION_MELEE or ACTION_ADVANCE_TO_FRONT, list[0] is never set, and the front square
           is that of whatever battle unit, or memory past them, the stack names. Fixed in CP 1.60 (W262FIX). */
        Find_Battle_Unit_Destination(list[(num_listed - 1) / 2], &front_x, &front_y);
    } else {
        front_x = 0;
        front_y = 0;
    }
    ai_heroes_attack_all = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == player && battle_units[i].status == BATTLE_ACTIVE && battle_units[i].moves > 0
            && !(battle_units[i].combat_spells & COMBAT_SPELL_BLACK_SLEEP)) {
            Set_Active_Battle_Unit(i);
            Fill_Combat_Grid();
            AI_Set_Battle_Unit_Target(i, 0);
            /* a defender outside the walls it holds makes straight for its target */
            if (battle_units[i].owner == combat_defender && ai_wall_flags > 0 && Battle_Unit_Within_City_Walls(i) == 0)
                AI_Carry_Out_Battle_Unit_Order(i, 0, 0);
            else
                AI_Carry_Out_Battle_Unit_Order(i, front_x, front_y);
        }
        if (combat_winner != PLAYER_NONE)
            break;
    }
    /* heroes with moves left act once more; when no unit has moved, attacked or cast this turn, they no
       longer avoid stronger enemies */
    if (ai_idle_turns != -1)
        ai_heroes_attack_all = 1;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == player && battle_units[i].status == BATTLE_ACTIVE && battle_units[i].moves > 0
            && unit_list[battle_units[i].unit_idx].hero_idx > -1
            && !(battle_units[i].combat_spells & COMBAT_SPELL_BLACK_SLEEP)) {
            Set_Active_Battle_Unit(i);
            Fill_Combat_Grid();
            AI_Set_Battle_Unit_Target(i, 0);
            AI_Carry_Out_Battle_Unit_Order(i, front_x, front_y);
        }
        if (combat_winner != PLAYER_NONE)
            break;
    }
}

/*
 * Gives a computer battle unit its order and target_idx: AI_Pick_Battle_Unit_Target's pick, in melee when
 * its ranged attack finds none, then a nearer enemy or an earlier ally's target of the same unit type and Defense.
 * no_cast 1: its cast has just come to nothing (Cast_Combat_Spell), so no ACTION_CAST to cast again.
 * Returns -1 for a unit out of the combat, else no value.
 * Changed in CP 1.60 (W130AI, W629FIX): a flying unit set to stall keeps that order when it picks a
 * target, where every other pick starts from no order.
 * Changed in CP 1.60 (W337FIX): a unit keeps the target it picked, no longer switching to a nearer
 * enemy of the same type and Defense or to an ally's target of that kind.
 * Changed in CP 1.60 (W657AI): a unit turns to melee when its missile attack meets Missiles
 * Immunity or its magical ranged attack meets Magic Immunity, whatever its melee strength, unless
 * its attack has Illusion or Doom.
 */
int far AI_Set_Battle_Unit_Target(int unit, int no_cast)
{
    int target;
    int order;                  /* AI_Pick_Battle_Unit_Target's: ACTION_NONE attack target, ACTION_NO_CAST the same but
                                   no ACTION_CAST, else a special order */
    int ranged;
    int unused_player;
    int i;

    if (battle_units[unit].status != BATTLE_ACTIVE)
        return -1;
    if (no_cast == 1)
        order = ACTION_NO_CAST;
    else
        order = ACTION_NONE;
    unused_player = battle_units[unit].owner;
    target = -1;
    ranged = Battle_Unit_Has_Ranged_Attack(unit);
    target = AI_Pick_Battle_Unit_Target(unit, &order, ranged);
    /* missiles against Missiles Immunity: rather melee, if that is at least 2/3 as strong */
    if (target > -1 && ranged == 1 && battle_units[unit].ranged_attack_type / 10 == RANGED_KIND_MISSILES
        && (battle_units[target].immunities & ABILITY_MISSILES_IMMUNITY)
        && battle_units[unit].melee * 3 >= battle_units[unit].range * 2)
        target = -1;
    if (ranged == 1 && target == -1
        && (order == ACTION_NONE || order == ACTION_NO_CAST || order == ACTION_SHOOT
            || order == ACTION_STEP_AND_SHOOT)) {
        ranged = 0;
        target = AI_Pick_Battle_Unit_Target(unit, &order, ranged);
        /* never true: AI_Pick_Battle_Unit_Target gives no ACTION_SHOOT or ACTION_STEP_AND_SHOOT */
        if (order == ACTION_SHOOT || order == ACTION_STEP_AND_SHOOT)
            order = ACTION_MELEE;
    }
    if (order == ACTION_NONE || order == ACTION_NO_CAST) {
        if (ranged == 1)
            battle_units[unit].action = ACTION_SHOOT;
        else
            battle_units[unit].action = ACTION_MELEE;
    } else
        battle_units[unit].action = order;
    if ((battle_units[unit].action == ACTION_SHOOT || battle_units[unit].action == ACTION_MELEE)
        && (battle_units[unit].owner == combat_defender || ai_wall_flags == 0)) {
        if (target > -1 && target < MAX_BATTLE_UNITS) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status != BATTLE_ACTIVE)
                    continue;
                if (battle_units[i].owner == battle_units[unit].owner)
                    continue;
                if (unit_list[battle_units[target].unit_idx].unit_type == unit_list[battle_units[i].unit_idx].unit_type
                    && battle_units[target].defense == battle_units[i].defense
                    && Battle_Unit_Distance(unit, i) < Battle_Unit_Distance(unit, target))
                    target = i;
            }
        }
        if (ranged == 0) {
            for (i = 0; i < unit; i++) {
                if (battle_units[i].status != BATTLE_ACTIVE)
                    continue;
                if (battle_units[i].owner != battle_units[unit].owner)
                    continue;
                /* BUG: a computer melee unit may by chance take up an ally's target though it found no enemy
                   to fight (as a hero shunning stronger ones), or give up its own target for none. target
                   may be -1, and an ally's target_idx -1, or NOT_A_UNIT after Summon Demons: these read outside
                   battle_units, unchecked, where the loop above checks target > -1 && target < MAX_BATTLE_UNITS. */
                if (unit_list[battle_units[battle_units[i].target_idx].unit_idx].unit_type
                    == unit_list[battle_units[target].unit_idx].unit_type
                    && battle_units[battle_units[i].target_idx].status == BATTLE_ACTIVE
                    && battle_units[battle_units[i].target_idx].defense == battle_units[target].defense)
                    target = battle_units[i].target_idx;
            }
        }
    }
    battle_units[unit].target_idx = target;
}

/*
 * Picks a computer battle unit's order and its target: Summon Demons, a Doombolt, Fire Ball, Healing or Web
 * Spell, its hero's item spell or a cast (*order), else the enemy AI_Rate_Attack_Target
 * rates best for a ranged (ranged 1) or melee attack (*order ACTION_NONE). *order ACTION_NO_CAST on entry: no cast.
 * Returns the target, NOT_A_UNIT to summon, else -1.
 * Changed in CP 1.60 (IW068): a unit with Illusions Immunity may attack invisible enemies.
 * Changed in CP 1.60 (IW069): between targets rated alike a unit attacks the one with fewer hit
 * points left, not more.
 * Changed in CP 1.60 (W130AI): a flying unit set to stall picks no target.
 * Changed in CP 1.60 (W132AI): a unit with fewer than 10 mana is not set to cast, instead of fewer
 * than 3.
 * Changed in CP 1.60 (W473FEAT): a unit can be summoned in combat while there are fewer than 2000
 * units instead of 1000.
 * Changed in CP 1.60 (W535AI): a unit uses a spell charge of its hero's item only if the computer
 * scores that spell above 10.
 * Changed in CP 1.60 (W624AI): a unit no longer attacks across a Wall of Fire even an enemy close
 * by, as it already would not go out to one farther off.
 */
int far AI_Pick_Battle_Unit_Target(int unit, int *order, int ranged)
{
    int hits;                   /* a candidate's hit points left; first the unit's hero_idx */
    int target_hits;
    int best;
    int target;
    int value;                  /* own live units, the item's spell, then a candidate's rating */
    int done;
    int spell;
    int spell_x;                /* the spell's square, unused */
    int spell_y;
    int i;

    best = -100;
    target = -1;
    done = 0;
    if (combat_winner != PLAYER_NONE)
        return -1;
    /* Summon Demons, while its side has fewer than 9 units alive and there is room for one more */
    if ((battle_units[unit].immunities & ABILITY_SUMMON_DEMONS) && num_battle_units < MAX_BATTLE_UNITS
        && unit_count < MAX_UNITS) {
        value = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == battle_units[unit].owner && battle_units[i].status == BATTLE_ACTIVE)
                value++;
        }
        if (value < MAX_STACK_UNITS) {
            *order = ACTION_SUMMON_DEMONS;
            done = 1;
            target = NOT_A_UNIT;
        }
    }
    /* Doombolt Spell, rated 30 against the attack targets below */
    if ((battle_units[unit].spell_abilities & ABILITY_DOOM_BOLT_SPELL) && !done) {
        spell = SPELL_DOOM_BOLT;
        target = Pick_Combat_Spell_Target(spell, battle_units[unit].owner, &spell_x, &spell_y);
        if (target > -1) {
            best = 30;
            *order = ACTION_DOOM_BOLT;
        }
    }
    /* Fire Ball Spell, rated 16 less the target's Defense against it */
    if ((battle_units[unit].spell_abilities & ABILITY_FIREBALL_SPELL) && !done) {
        spell = SPELL_FIREBALL;
        target = Pick_Combat_Spell_Target(spell, battle_units[unit].owner, &spell_x, &spell_y);
        if (target > -1) {
            best = 16 - Battle_Unit_Defense(target, RANGED_FIREBALL,
                ABILITY_FIRE_IMMUNITY | ABILITY_MAGIC_IMMUNITY, 0, REALM_CHAOS);
            *order = ACTION_FIREBALL;
        }
    }
    /* Healing Spell */
    if ((battle_units[unit].spell_abilities & ABILITY_HEALING_SPELL) && !done) {
        spell = SPELL_HEALING;
        target = Pick_Combat_Spell_Target(spell, battle_units[unit].owner, &spell_x, &spell_y);
        if (target > -1) {
            done = 1;
            /* BUG: a computer unit with Healing Spell (as Priests have) spends it, heals no one and does
               nothing else this turn. It is cleared here for ACTION_HEALING, which AI_Carry_Out_Battle_Unit_Order
               does not carry out. Fixed in CP 1.60 (IW063). */
            battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ ABILITY_HEALING_SPELL;
            *order = ACTION_HEALING;
        }
    }
    /* Web Spell */
    if ((battle_units[unit].spell_abilities & ABILITY_WEB_SPELL) && !done) {
        spell = SPELL_WEB;
        target = Pick_Combat_Spell_Target(spell, battle_units[unit].owner, &spell_x, &spell_y);
        if (target > -1) {
            done = 1;
            *order = ACTION_WEB;
        }
    }
    /* a hero's spell from the item in its first slot, while it has charges */
    if (unit_list[battle_units[unit].unit_idx].hero_idx > -1 && !done) {
        hits = unit_list[battle_units[unit].unit_idx].hero_idx;
        /* BUG: a hero fighting for another side (Possession, Confusion) is set to cast the spell of
           the item held by that side's wizard's hero in the same hero slot, or none, not its own
           item's. heroes is indexed by battle_units owner, the side it fights for, not by its unit_list
           owner, its own wizard. */
        value = item_list[wizard_records[battle_units[unit].owner].heroes[hits].items[0]].spell;
        if (value > 0 && battle_units[unit].charges > 0) {
            spell = value;
            target = Pick_Combat_Spell_Target(spell, battle_units[unit].owner, &spell_x, &spell_y);
            if (target > -1) {
                done = 1;
                *order = ACTION_ITEM_SPELL;
            }
        }
    }
    /* a caster casts, the likelier the weaker its Range */
    if (battle_units[unit].mana > 2 && !done && *order != ACTION_NO_CAST
        && battle_units[unit].range - 5 <= Roll_Die(15)) {
        *order = ACTION_CAST;
        done = 1;
    }
    if (!done) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[unit].owner == battle_units[i].owner)
                continue;
            if (battle_units[i].status != BATTLE_ACTIVE)
                continue;
            /* no ranged attack on an invisible unit (Invisibility) */
            if (ranged == 1 && ((battle_units[i].combat_enchantments & ENCHANTMENT_INVISIBILITY)
                || (battle_units[i].item_enchantments & ENCHANTMENT_INVISIBILITY)
                || (unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_INVISIBILITY)
                || (battle_units[i].abilities & ABILITY_INVISIBILITY)))
                continue;
            /* none through Wall of Darkness without Illusions Immunity */
            /* BUG: a computer unit outside a Wall of Darkness raised in this combat may take an enemy
               behind it for the target of its ranged attack, whose shot Battle_Unit_Attack then refuses,
               and do nothing this turn. This reads city_enchantments[CITY_SPELL_WALL_OF_DARKNESS], the
               city's own Wall of Darkness, which Cast_Wall_Spell does not set; Target_Hidden_From_Attacker reads
               wall_of_darkness. */
            if (ranged == 1 && combat_map->city_enchantments[CITY_SPELL_WALL_OF_DARKNESS] > 0
                && !(battle_units[unit].immunities & ABILITY_ILLUSIONS_IMMUNITY)
                && Battle_Unit_Within_City_Walls(unit) == 0 && Battle_Unit_Within_City_Walls(i) == 1)
                continue;
            if (Battle_Unit_Is_Visible(i) == 0 && !(battle_units[i].x == CITY_GATE_X
                && battle_units[i].y == CITY_GATE_Y))
                continue;
            /* a hero shuns melee with enemies stronger than itself, until ai_heroes_attack_all */
            if (unit_list[battle_units[unit].unit_idx].hero_idx > -1 && ranged == 0 && ai_heroes_attack_all != 1
                && (battle_units[unit].melee < battle_units[i].defense
                    || battle_units[unit].defense < battle_units[i].melee * 2 / 3
                    || (battle_units[i].ranged_attack_type >= RANGED_THROWN
                    && battle_units[unit].defense < battle_units[i].range * 2 / 3)))
                continue;
            /* a defender within its walls leaves them only to fight next to it */
            if (ai_wall_flags > 0 && ranged == 0 && Battle_Unit_Distance(unit, i) != 1
                && battle_units[unit].owner == combat_defender
                && Battle_Unit_Within_City_Walls(unit) == 1
                && ((battle_units[unit].x == CITY_GATE_X && battle_units[unit].y == CITY_GATE_Y
                && (ai_wall_flags & AI_WALLS_CITY_WALLS))
                    || Battle_Unit_Within_City_Walls(i) == 0))
                continue;
            value = AI_Rate_Attack_Target(unit, i, ranged);
            if (ranged == 1) {
                /* within 3 of the best: shoot the one with fewer hit points left */
                if (best - 3 <= value && value - 3 <= best && target > -1) {
                    hits = battle_units[i].figures * battle_units[i].hit_points - battle_units[i].front_figure_damage;
                    target_hits = battle_units[target].figures * battle_units[target].hit_points
                        - battle_units[target].front_figure_damage;
                    if (hits < target_hits) {
                        if (best < value)
                            best = value;
                        target = i;
                        *order = ACTION_NONE;
                    }
                } else if (best < value) {
                    best = value;
                    target = i;
                    *order = ACTION_NONE;
                }
            } else if (value >= best) {
                /* a tie: fight the one with more hit points left */
                if (value == best) {
                    hits = battle_units[i].figures * battle_units[i].hit_points - battle_units[i].front_figure_damage;
                    target_hits = battle_units[target].figures * battle_units[target].hit_points
                        - battle_units[target].front_figure_damage;
                    if (hits > target_hits) {
                        best = value;
                        target = i;
                        *order = ACTION_NONE;
                    }
                } else {
                    best = value;
                    target = i;
                    *order = ACTION_NONE;
                }
            }
        }
    }
    return target;
}

/*
 * Moves a computer battle unit toward combat square (x, y) or battle unit target, attacking it if it
 * gets there (AI_Move_Battle_Unit_Along_Path). An attacker with no target (-1), or whose target stands
 * where it cannot step (within the city walls), first goes to the nearest square it can reach in the walls'
 * block. target
 * TARGET_NO_DETOUR: no target, but no detour either. (front_x, front_y): the side's front square, see
 * AI_Move_Battle_Unit_Along_Path.
 */
void far AI_Move_Battle_Unit(int unit, int x, int y, int target, int front_x, int front_y)
{
    int try_x;
    int try_y;
    int best;                   /* path length to the nearest square of the walls' block yet */
    int best_x;
    int best_y;
    int i;

    Load_Combat_Move_Costs(unit);
    for (i = 0; i < num_battle_units; i++) {
        if (i != target && battle_units[i].status == BATTLE_ACTIVE)
            combat_move_costs[battle_units[i].y * COMBAT_MAP_WIDTH + battle_units[i].x] = COST_IMPASSABLE;
    }
    Block_Moves_Through_City_Walls(unit);
    if (battle_units[unit].owner == combat_defender && ai_defend_walls == 1
        && (combat_map->wall_of_fire > 0 || combat_map->wall_of_darkness > 0)
        && Battle_Unit_Within_City_Walls(unit) == 1)
        Block_Ring_Around_City_Walls();
    for (i = 0; i < num_vortexes; i++)
        combat_move_costs[vortexes[i].y * COMBAT_MAP_WIDTH + vortexes[i].x] = COST_IMPASSABLE;
    Find_Combat_Path(battle_units[unit].x, battle_units[unit].y, x, y);
    if (((target > -1 && combat_move_costs[y * COMBAT_MAP_WIDTH + x] == COST_IMPASSABLE) || target == -1)
        && battle_units[unit].owner == combat_attacker) {
        best = 999;
        for (try_x = CITY_MIN_X; try_x < CITY_MAX_X + 1; try_x++) {
            for (try_y = CITY_MIN_Y; try_y < CITY_MAX_Y + 1; try_y++) {
                Find_Combat_Path(battle_units[unit].x, battle_units[unit].y, try_x, try_y);
                if (combat_path_length > 0 && combat_path_length < best) {
                    best_x = try_x;
                    best_y = try_y;
                    best = combat_path_length;
                }
            }
        }
        if (best < 999)
            AI_Move_Battle_Unit_Along_Path(unit, best_x, best_y, -1, best_x, best_y);
    }
    AI_Move_Battle_Unit_Along_Path(unit, x, y, target, front_x, front_y);
}

/*
 * Moves a computer battle unit square by square along its path to combat square (x, y) or battle unit
 * target while its moves last, shown with sound and animation, and attacks the target when it gets
 * next to it. It goes no further than the row or column of (max_x, max_y), the side's front square
 * (Find_Battle_Unit_Destination), but for the step onto its destination; no limit when that is the
 * destination. Returns 0 if there is no path, else 1.
 */
int far AI_Move_Battle_Unit_Along_Path(int unit, int x, int y, int target, int max_x, int max_y)
{
    int i;
    int dx;
    int dy;
    int prev_x;
    int prev_y;
    int last_x;
    int last_y;
    int reached;
    int first;                  /* 1 until the first step: it takes one whatever its moves */
    int unit_x;
    int unit_y;
    int min_x;                  /* min_x to max_x, min_y to max_y: the squares it may step on */
    int min_y;
    int dist_x;
    int dist_y;
    int shown;                  /* 1 unless Invisibility hides it from a side */
    int move_sound;
    int start;
    int frame_step;             /* 2 in Auto combat: half the animation frames */
    int step;

    if (auto_combat == 1)
        frame_step = 2;
    else
        frame_step = 1;
    Load_Combat_Move_Costs(unit);
    for (i = 0; i < num_battle_units; i++) {
        if (i != target && battle_units[i].status == BATTLE_ACTIVE)
            combat_move_costs[battle_units[i].y * COMBAT_MAP_WIDTH + battle_units[i].x] = COST_IMPASSABLE;
    }
    Block_Moves_Through_City_Walls(unit);
    if (battle_units[unit].owner == combat_defender && ai_defend_walls == 1
        && (combat_map->wall_of_fire > 0 || combat_map->wall_of_darkness > 0)
        && Battle_Unit_Within_City_Walls(unit) == 1)
        Block_Ring_Around_City_Walls();
    for (i = 0; i < num_vortexes; i++)
        combat_move_costs[vortexes[i].y * COMBAT_MAP_WIDTH + vortexes[i].x] = COST_IMPASSABLE;
    Find_Combat_Path(battle_units[unit].x, battle_units[unit].y, x, y);
    if (combat_path_length == 0)
        return 0;
    if (battle_units[unit].owner != PLAYER_HUMAN)
        ai_idle_turns = -1;
    prev_x = battle_units[unit].x;
    prev_y = battle_units[unit].y;
    battle_units[unit].facing_x = x;
    battle_units[unit].facing_y = y;
    unused_move_frame = 0;
    battle_units[unit].moving = 1;
    unit_x = battle_units[unit].x;
    unit_y = battle_units[unit].y;
    if (target > -1) {
        x = battle_units[target].x;
        y = battle_units[target].y;
    }
    /* the front limits the way it mostly goes: down or up, right or left, or both on a diagonal */
    if (max_x == x && max_y == y) {
        min_x = 0;
        max_x = COMBAT_MAP_WIDTH;
        min_y = 0;
        max_y = COMBAT_MAP_HEIGHT;
    } else {
        dist_x = abs(unit_x - x);
        dist_y = abs(unit_y - y);
        if (dist_x < dist_y) {
            min_x = 0;
            max_x = COMBAT_MAP_WIDTH;
            if (unit_y < y)
                min_y = 0;
            else {
                min_y = max_y;
                max_y = COMBAT_MAP_HEIGHT;
            }
        }
        if (dist_x > dist_y) {
            min_y = 0;
            max_y = COMBAT_MAP_HEIGHT;
            if (unit_x < x)
                min_x = 0;
            else {
                min_x = max_x;
                max_x = COMBAT_MAP_WIDTH;
            }
        }
        if (dist_x == dist_y) {
            if (unit_x < x)
                min_x = 0;
            else {
                min_x = max_x;
                max_x = COMBAT_MAP_WIDTH;
            }
            if (unit_y < y)
                min_y = 0;
            else {
                min_y = max_y;
                max_y = COMBAT_MAP_HEIGHT;
            }
        }
    }
    first = 1;
    if (((battle_units[unit].combat_enchantments & ENCHANTMENT_INVISIBILITY)
            || (battle_units[unit].item_enchantments & ENCHANTMENT_INVISIBILITY)
            || (battle_units[unit].abilities & ABILITY_INVISIBILITY)
            || (unit_list[battle_units[unit].unit_idx].enchantments & ENCHANTMENT_INVISIBILITY))
        && battle_units[unit].owner != PLAYER_HUMAN) {
        /* shown only when each side owns it or sees invisible units */
        if ((battle_units[unit].owner == combat_attacker || attacker_sees_invisible == 1)
            && (battle_units[unit].owner == combat_defender || defender_sees_invisible == 1))
            shown = 1;
        else
            shown = 0;
    } else
        shown = 1;
    /* Teleporting or Merging: one jump, to the square before the target or to the destination */
    start = 0;
    if ((battle_units[unit].movement_flags & ABILITY_TELEPORTING)
        || (battle_units[unit].movement_flags & ABILITY_MERGING)) {
        if (target > -1 && combat_path_x[combat_path_length - 1] == battle_units[target].x
            && combat_path_y[combat_path_length - 1] == battle_units[target].y) {
            if (combat_path_length > 1)
                start = combat_path_length - 2;
        } else
            start = combat_path_length - 1;
    }
    /* BUG: a computer unit with Teleporting or Merging that starts next to its target may attack it once
       less than its moves allow. Having attacked at step 0, it tests here again with combat_path_x[-1] and
       combat_path_y[-1], outside the path, mostly (0, 0), so the path cost of that stray square (255 when
       not reached) is taken from its moves, not 0 for its own: it stops after one attack, and each call
       then costs such a unit 2 moves (below). A walking unit attacks on, as AI_Carry_Out_Battle_Unit_Order
       calls this again while its moves fall. */
    for (step = start; step < combat_path_length
         && (first == 1 || battle_units[unit].moves - combat_path_costs[combat_path_y[step - 1] * COMBAT_MAP_WIDTH
         + combat_path_x[step - 1]] > 0); step++) {
        if ((combat_path_x[step] > max_x || combat_path_x[step] < min_x || combat_path_y[step] > max_y
            || combat_path_y[step] < min_y)
            && (combat_path_x[step] != x || combat_path_y[step] != y))
            break;
        first = 0;
        battle_units[unit].facing_x = combat_path_x[step];
        battle_units[unit].facing_y = combat_path_y[step];
        reached = 0;
        /* LATENT BUG: a computer unit moving with no target would attack a battle unit that does not exist.
           With target -1 or TARGET_NO_DETOUR this reads battle_units[target], whose far index wraps to memory far past
           the table, in its segment; only a live unit's status and a square of the path there would set
           it off, and no battle unit lies there. */
        if (battle_units[unit].facing_x == battle_units[target].x
            && battle_units[unit].facing_y == battle_units[target].y
            && battle_units[target].status == BATTLE_ACTIVE)
            reached = 1;
        if (reached == 1) {
            if (battle_units[unit].figures <= 0)
                battle_units[unit].moves = -2;
            else
                Battle_Unit_Attack(unit, target, 0, 0);
            step--;             /* stays put: attacks again while its moves last */
            continue;
        }
        /* a defender behind City Walls alone does not step out of their block */
        if (battle_units[unit].owner == combat_defender && ai_wall_flags == 1
            && (combat_path_x[step] < CITY_MIN_X || combat_path_x[step] > CITY_MAX_X || combat_path_y[step] < CITY_MIN_Y
            || combat_path_y[step] > CITY_MAX_Y)
            && Battle_Unit_Within_City_Walls(unit) == 1)
            break;
        /* BUG: a computer unit that walks into a city through its Wall of Fire takes no damage from
           it, where the player's units are burned. Unlike Move_Battle_Unit, this loop never calls
           Apply_Wall_Of_Fire_Damage for the step. Fixed in CP 1.60 (W569FIX). */
        if (shown == 1) {
            if (!((battle_units[unit].movement_flags & ABILITY_TELEPORTING)
                || (battle_units[unit].movement_flags & ABILITY_MERGING))) {
                if (settings.sound_effects == 1) {
                    Play_Music_Or_Sound(silent_sound);
                    Mark_Space(world_data_space);
                    move_sound = Load_Battle_Unit_Move_Sound(unit);
                    Undo_Space_To_Mark(world_data_space);
                } else
                    move_sound = -1;
                battle_units[unit].move_step = 1;
                if (move_sound != -1)
                    Play_Music_Or_Sound(move_sound);
                if (settings.movement_animations == 1) {
                    for (i = 0; i < WALKING_STEPS; i += frame_step) {
                        battle_units[unit].move_step = battle_units[unit].move_step + frame_step;
                        Draw_Combat_Screen();
                        Show_Back_Page();
                    }
                } else {
                    battle_units[unit].move_step = WALKING_STEPS - 1;
                    Draw_Combat_Screen();
                    Show_Back_Page();
                }
                if (settings.sound_effects == 1)
                    Play_Music_Or_Sound(silent_sound);
            } else if (battle_units[unit].movement_flags & ABILITY_TELEPORTING)
                Move_By_Teleporting(unit, combat_path_x[step], combat_path_y[step]);
            else
                Move_By_Merging(unit, combat_path_x[step], combat_path_y[step]);
        }
        battle_units[unit].move_step = 0;
        battle_units[unit].x = combat_path_x[step];
        battle_units[unit].y = combat_path_y[step];
    }
    battle_units[unit].move_step = 0;
    battle_units[unit].moving = 0;
    /* it faces on along its last step */
    if (step > 1) {
        prev_x = combat_path_x[step - 2];
        prev_y = combat_path_y[step - 2];
        last_x = combat_path_x[step - 1];
        last_y = combat_path_y[step - 1];
    } else {
        last_x = x;
        last_y = y;
    }
    dx = last_x - prev_x;
    dy = last_y - prev_y;
    if (step != 0) {
        battle_units[unit].x = combat_path_x[step - 1];
        battle_units[unit].y = combat_path_y[step - 1];
        battle_units[unit].facing_x = last_x + dx;
        battle_units[unit].facing_y = last_y + dy;
    }
    /* BUG: a computer unit with Teleporting or Merging that attacks without moving, or does not
       move at all, still loses 2 moves as if it had jumped, and may attack once less. The 2 are
       taken whether or not the loop took a step; a walking unit that took none pays
       combat_path_costs of its own square, 0. */
    if (!((battle_units[unit].movement_flags & ABILITY_TELEPORTING)
        || (battle_units[unit].movement_flags & ABILITY_MERGING)))
        battle_units[unit].moves -= combat_path_costs[battle_units[unit].y * COMBAT_MAP_WIDTH + battle_units[unit].x];
    else
        battle_units[unit].moves = battle_units[unit].moves - 2;
    return 1;
}
