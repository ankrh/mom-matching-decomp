/*
 * The start of a combat turn, and battle units' moves: the squares a unit can reach, its movement
 * costs, and carrying out the player's click on a square.
 */
#include "GLOBALS.H"

/* Loads the battle unit's unit type figure pictures into the figure picture set numbered by the
   battle unit's own index, and records that set in it. */
void far Unused_Load_Battle_Unit_Figures(int unit)
{
    battle_units[unit].figure_pictures_idx =
        Load_Figure_Picture_Set(unit_list[battle_units[unit].unit_idx].unit_type, unit);
}

/*
 * Starts a combat turn: Mana Leak, Call Lightning, Wrack and the Magic Vortexes act, the combat's
 * bonuses are set again and attacking units within the city walls add to the collateral damage; then
 * each battle unit in play gets its stats and moves back and meets Terror, Entangle, Web, Black Sleep,
 * Confusion and Regeneration.
 */
void far Start_Combat_Turn(void)
{
    int roll;       /* also the strength a unit tears at a Web with */
    int saved_active_unit;
    int i;

    units_immobilized = 1;
    ai_idle_turns++;
    combat_turn++;
    wizard_can_cast = 1;
    mouse_battle_unit = -1;
    computer_side_moved = 0;
    Apply_Mana_Leak();
    if (combat_wide_enchantments[COMBAT_WIDE_CALL_LIGHTNING])     /* the attacker's Call Lightning */
        Apply_Call_Lightning(combat_attacker);
    if (combat_wide_enchantments[COMBAT_WIDE_CALL_LIGHTNING + 1])     /* the defender's */
        Apply_Call_Lightning(combat_defender);
    if (combat_wide_enchantments[COMBAT_WIDE_WRACK])     /* the attacker's Wrack */
        Apply_Wrack(combat_attacker);
    if (combat_wide_enchantments[COMBAT_WIDE_WRACK + 1])     /* the defender's */
        Apply_Wrack(combat_defender);
    saved_active_unit = active_battle_unit;
    Move_Vortexes();
    active_battle_unit = saved_active_unit;
    Calc_Combat_Bonuses(combat_terrain);
    Add_Collateral_Damage();
    for (i = 0; i < num_battle_units; i++) {
        battle_units[i].times_attacked = 0;
        if (battle_units[i].status != BATTLE_ACTIVE)
            continue;
        Calculate_Battle_Unit_Stats(&battle_units[i]);
        Apply_Combat_Effects(&battle_units[i]);
        battle_units[i].moves = Calculate_Battle_Unit_Movement(i);
        battle_units[i].action = ACTION_NONE;
        /* Terror, cast by the other side: a unit that fails a Death Resist roll at +1 is Done this turn. */
        /* BUG: against Terror, the Resistance To All bonus of a unit's side (Prayermaster, Holy
           Bonus) counts twice. Apply_Combat_Effects has already added resistance_to_all_bonus to its
           resistance, and the modifier passed to Roll_Resist adds it again. Fixed in CP 1.60
           (W314FIX). */
        /* BUG: a Death Immune unit that fails the roll cowers under Terror like any other, though
           Death Immunity negates all spells that cause fear. Death Immunity is not checked before
           Roll_Resist. Fixed in CP 1.60 (W440FIX). */
        if ((combat_wide_enchantments[COMBAT_WIDE_TERROR] && battle_units[i].owner == combat_defender) ||
            (combat_wide_enchantments[COMBAT_WIDE_TERROR + 1] && battle_units[i].owner == combat_attacker)) {
            roll = Roll_Resist(battle_units[i], resistance_to_all_bonus[battle_units[i].owner] + 1,
                spell_data[SPELL_TERROR].realm);
            if (roll > 0) {
                battle_units[i].action = ACTION_DONE;
                battle_units[i].moves = 0;
            }
        }
        /* Entangle, cast by the other side: one move (two half moves) less */
        /* BUG: Entangle slows Flying and Non-Corporeal units too, though the help says it holds only
           units that are neither. Neither ABILITY_FLYING nor ABILITY_NON_CORPOREAL is tested. */
        if ((combat_wide_enchantments[COMBAT_WIDE_ENTANGLE] && battle_units[i].owner == combat_defender) ||
            (combat_wide_enchantments[COMBAT_WIDE_ENTANGLE + 1] && battle_units[i].owner == combat_attacker)) {
            if (battle_units[i].moves > 0)
                battle_units[i].moves -= 2;
            if (battle_units[i].moves < 1)
                battle_units[i].moves = 0;
        }
        /* Web: the unit tears at it with its melee, the better of melee and a missile attack, or
           melee and a breath or gaze together; while the Web holds, it is Done */
        if (battle_units[i].web_hit_points > 0) {
            /* BUG: a unit with a missile attack tears at a Web with it, and a unit with a magical
               attack only with its melee, though the help says melee and magic ranged attacks tear
               at a Web. The test is for ranged_attack_type / 10 == 2 (missiles), not 3 (magic).
               Fixed in CP 1.60 (W784FIX). */
            if (battle_units[i].ranged_attack_type / 10 == RANGED_KIND_MISSILES)
                roll = battle_units[i].melee > battle_units[i].range ? battle_units[i].melee : battle_units[i].range;
            else if (battle_units[i].ranged_attack_type > RANGED_THROWN)
                roll = battle_units[i].melee + battle_units[i].range;
            else
                roll = battle_units[i].melee;
            battle_units[i].web_hit_points -= roll;
            if (battle_units[i].web_hit_points <= 0) {
                battle_units[i].web_hit_points = 0;
            } else {
                battle_units[i].action = ACTION_DONE;
                battle_units[i].moves = 0;
            }
        }
        if (battle_units[i].combat_spells & COMBAT_SPELL_BLACK_SLEEP) {
            battle_units[i].action = ACTION_DONE;
            battle_units[i].moves = 0;
        }
        /* BUG: a confused unit that once fights for the other side stays with it, counted as
           theirs, until it rolls 3 again or the combat ends. confusion is cleared without first
           giving back the owner a roll of 3 changed last turn. Fixed in CP 1.60 (W255FIX). */
        battle_units[i].confusion = 0;
        if (battle_units[i].combat_spells & COMBAT_SPELL_CONFUSION) {
            roll = Roll_Die(4);
            if (roll == 1) {        /* stands still */
                battle_units[i].action = ACTION_DONE;
                battle_units[i].moves = 0;
            }
            if (roll == 2)          /* moves at random */
                battle_units[i].confusion = CONFUSED_MOVES_AT_RANDOM;
            if (roll == 3) {        /* fights for the other side this turn */
                battle_units[i].confusion = CONFUSED_CHANGES_SIDE;
                if (battle_units[i].owner == combat_attacker)
                    battle_units[i].owner = combat_defender;
                else
                    battle_units[i].owner = combat_attacker;
            }
        }
        /* Regeneration, as a spell, an item power or an ability: heals 1 */
        if ((battle_units[i].combat_enchantments & ENCHANTMENT_REGENERATION) ||
            (battle_units[i].item_enchantments & ENCHANTMENT_REGENERATION) ||
            (unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_REGENERATION) ||
            (battle_units[i].abilities & ABILITY_REGENERATION)) {
            if (battle_units[i].status == BATTLE_ACTIVE)
                Heal_Battle_Unit(i, 1, 0);
        }
    }
}

/* Fills combat_move_costs with the combat map's costs for how the battle unit moves: walking,
   flying (also Teleporting and Merging), sailing, or for swimming the cheaper of walking and sailing.
   Changed in CP 1.60 (W570FIX): move kind 0, which Get_Move_Kind now gives a non-corporeal unit,
   takes the flying costs, not the walking ones. */
void far Load_Combat_Move_Costs(int unit)
{
    int kind;
    int y;      /* first holds the Teleporting or Merging kind */
    int x;

    kind = Get_Move_Kind(unit);
    y = Get_Teleporting_Or_Merging(unit);
    if (y > 0)
        kind = y;
    switch (kind) {
    case 0:
    case MOVE_KIND_WALKING:
        Far_Copy((void far *)combat_move_costs, combat_map->walking_costs, sizeof combat_map->walking_costs);
        break;
    case MOVE_KIND_FLYING:
        Far_Copy((void far *)combat_move_costs, combat_map->flying_costs, sizeof combat_map->flying_costs);
        break;
    case MOVE_KIND_UNUSED:   /* Get_Move_Kind never gives it */
        Far_Copy((void far *)combat_move_costs, combat_map->unused_walking_costs,
            sizeof combat_map->unused_walking_costs);
        break;
    case MOVE_KIND_SAILING:
        Far_Copy((void far *)combat_move_costs, combat_map->sailing_costs, sizeof combat_map->sailing_costs);
        break;
    case MOVE_KIND_SWIMMING: /* by land or water */
        for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
            for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
                combat_move_costs[y * COMBAT_MAP_WIDTH + x] =
                    combat_map->sailing_costs[y][x] > combat_map->walking_costs[y][x] ?
                    combat_map->walking_costs[y][x] : combat_map->sailing_costs[y][x];
            }
        }
        break;
    case MOVE_KIND_TELEPORTING:
    case MOVE_KIND_MERGING:
        Far_Copy((void far *)combat_move_costs, combat_map->flying_costs, sizeof combat_map->flying_costs);
        break;
    }
}

/* Moves the battle unit to combat square (x, y) along the cheapest path, square by square with its
   sound and animation (by Teleporting or Merging in one go), and spends its moves; it then faces on
   along its last step. Returns 0 if there is no path, and nothing (falls off the end) otherwise. */
int far Move_Battle_Unit(int unit, int x, int y)
{
    int step;
    int dx;
    int dy;
    char unused_owner;
    int prev_x;
    int prev_y;
    int last_x;
    int last_y;
    int kind;
    int teleports_or_merges;
    int move_sound;
    int i;

    unused_owner = battle_units[unit].owner;
    Load_Combat_Move_Costs(unit);
    /* no path leads through units, vortexes, a city's fortress or other structure, or its walls */
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE)
            combat_move_costs[battle_units[i].y * COMBAT_MAP_WIDTH + battle_units[i].x] = COST_IMPASSABLE;
    }
    for (i = 0; i < num_vortexes; i++)
        combat_move_costs[vortexes[i].y * COMBAT_MAP_WIDTH + vortexes[i].x] = COST_IMPASSABLE;
    if (combat_map->structure != STRUCTURE_NONE)
        combat_move_costs[STRUCTURE_Y * COMBAT_MAP_WIDTH + STRUCTURE_X] = COST_IMPASSABLE;
    if (combat_map->city_walls == 1 || combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] > 0)
        Block_Moves_Through_City_Walls(unit);
    teleports_or_merges = 0;
    kind = Get_Teleporting_Or_Merging(unit);
    if (kind == MOVE_KIND_TELEPORTING || kind == MOVE_KIND_MERGING) {
        combat_path_length = 0;
        teleports_or_merges = 1;
    } else {
        Find_Combat_Path(battle_units[unit].x, battle_units[unit].y, x, y);
        if (combat_path_length == 0)
            return 0;
    }
    prev_x = battle_units[unit].x;
    prev_y = battle_units[unit].y;
    unused_move_frame = 0;
    battle_units[unit].moving = 1;
    move_sound = Get_Battle_Unit_Move_Sound(unit);
    if (!teleports_or_merges) {
        battle_units[unit].facing_x = x;
        battle_units[unit].facing_y = y;
        /* walk the path, eight steps of animation to a square */
        for (step = 0; step < combat_path_length; step++) {
            battle_units[unit].facing_x = combat_path_x[step];
            battle_units[unit].facing_y = combat_path_y[step];
            if (settings.sound_effects == 1)
                Play_Music_Or_Sound(move_sound);
            if (settings.movement_animations == 1) {
                for (i = 0; i < WALKING_STEPS; i++) {
                    battle_units[unit].move_step = battle_units[unit].move_step + 1;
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
            Apply_Wall_Of_Fire_Damage(unit);
            if (battle_units[unit].status > BATTLE_ACTIVE)      /* the Wall of Fire killed it */
                break;
            battle_units[unit].move_step = 0;
            battle_units[unit].x = combat_path_x[step];
            battle_units[unit].y = combat_path_y[step];
        }
    } else if (kind == MOVE_KIND_TELEPORTING) {
        Move_By_Teleporting(unit, x, y);
    } else {
        Move_By_Merging(unit, x, y);
    }
    battle_units[unit].move_step = 0;
    battle_units[unit].moving = 0;
    /* the direction of its last step, in which it goes on facing */
    if (combat_path_length > 1) {
        prev_x = combat_path_x[combat_path_length - 2];
        prev_y = combat_path_y[combat_path_length - 2];
        last_x = combat_path_x[combat_path_length - 1];
        last_y = combat_path_y[combat_path_length - 1];
    } else {
        last_x = x;
        last_y = y;
    }
    /* Teleporting and Merging cost one move (2 half moves) however far */
    dx = last_x - prev_x;
    dy = last_y - prev_y;
    if (!teleports_or_merges) {
        battle_units[unit].x = battle_units[unit].facing_x;
        battle_units[unit].y = battle_units[unit].facing_y;
        battle_units[unit].facing_x = last_x + dx;
        battle_units[unit].facing_y = last_y + dy;
        battle_units[unit].moves -= combat_path_costs[battle_units[unit].y * COMBAT_MAP_WIDTH + battle_units[unit].x];
    } else if (battle_units[unit].moves > 2) {
        battle_units[unit].moves -= 2;
    } else {
        battle_units[unit].moves = 0;
    }
    if (battle_units[unit].moves < 0)
        battle_units[unit].moves = 0;
    /* LATENT BUG: a caller that asked whether the unit moved would get a meaningless answer after
       a move. Move_Battle_Unit falls off its end here and returns whatever AX last held; neither
       caller, Battle_Unit_Move_Or_Attack nor Move_Confused_Unit_Randomly, reads it. */
}

/* Makes battle unit `unit` the active battle unit; the old one stops moving. */
void far Set_Active_Battle_Unit(int unit)
{
    battle_units[active_battle_unit].moving = 0;
    active_battle_unit = unit;
}

/*
 * Carries out the battle unit's order for the combat square (x, y) the player clicked, by combat_grid:
 * it attacks the enemy unit or city wall there, in melee if next to it and no City Walls stand between
 * them, else with a ranged attack; or it moves to the square if it can reach it.
 */
void far Battle_Unit_Move_Or_Attack(int unit, int x, int y)
{
    int dx;
    int dy;
    int unused_result;
    int ranged_kind;
    int target_x;
    int target_y;
    int target;     /* a battle unit's index, NOT_A_UNIT a city wall, or a GRID_ constant */

    target = combat_grid[y][x];
    if (target == NOT_A_UNIT || (target >= 0 && battle_units[target].owner != battle_units[unit].owner &&
                         battle_units[target].status == BATTLE_ACTIVE)) {
        if (target == NOT_A_UNIT) {
            target_x = x;
            target_y = y;
        } else {
            target_x = battle_units[target].x;
            target_y = battle_units[target].y;
        }
        dx = abs(target_x - battle_units[unit].x);
        dy = abs(target_y - battle_units[unit].y);
        unused_result = -2;
        if (battle_units[unit].moves > 0) {
            if (target == NOT_A_UNIT) {
                if (dx <= 1 && dy <= 1) {
                    Battle_Unit_Attack(unit, target, target_x, target_y);
                } else {
                    ranged_kind = battle_units[unit].ranged_attack_type / 10;
                    if (ranged_kind == RANGED_KIND_ROCKS || ranged_kind == RANGED_KIND_MISSILES
                        || ranged_kind == RANGED_KIND_MAGIC)     /* rocks, missiles or magic */
                        Battle_Unit_Attack(unit, target, target_x, target_y);
                }
            } else if (Attacker_Can_Reach_Target(unit, target) == 1) {
                if (dx <= 1 && dy <= 1) {
                    if (City_Walls_Allow_Melee(unit, target) == 1) {
                        Battle_Unit_Attack(unit, target, target_x, target_y);
                    } else {
                        /* BUG: a unit with a ranged attack still melees an enemy on the City Walls
                           next to it, unless its Range beats half its melee and the target is neither
                           immune to the shot nor hidden by Invisibility or Wall of Darkness. This
                           branch means to let it only shoot over the walls, but Battle_Unit_Attack
                           picks melee or a shot by itself for a target next to it. */
                        ranged_kind = battle_units[unit].ranged_attack_type / 10;
                        if (ranged_kind == RANGED_KIND_ROCKS || ranged_kind == RANGED_KIND_MISSILES
                            || ranged_kind == RANGED_KIND_MAGIC)
                            Battle_Unit_Attack(unit, target, target_x, target_y);
                    }
                } else {
                    ranged_kind = battle_units[unit].ranged_attack_type / 10;
                    if (ranged_kind == RANGED_KIND_ROCKS || ranged_kind == RANGED_KIND_MISSILES
                        || ranged_kind == RANGED_KIND_MAGIC)
                        Battle_Unit_Attack(unit, target, target_x, target_y);
                }
            }
        }
    } else if (target == GRID_REACHABLE && battle_units[unit].moves > 0) {
        Move_Battle_Unit(unit, x, y);
    }
}

/* Fills combat_grid for the active battle unit: the live battle units not hidden by Invisibility,
   GRID_REACHABLE the squares it can move to, NOT_A_UNIT the standing city walls a Wall Crusher attacker can
   attack, GRID_OUT_OF_REACH the rest. */
void far Fill_Combat_Grid(void)
{
    int x;      /* also a battle unit's index */
    int row_start;
    int unused_unit_x;
    int unused_unit_y;
    int unused_num_reachable;
    int unused_movement;
    int unused_moves;
    int kind;
    int teleports_or_merges;
    int y;
    int reach;

    Load_Combat_Move_Costs(active_battle_unit);
    for (x = 0; x < num_battle_units; x++) {
        if (battle_units[x].status == BATTLE_ACTIVE)
            combat_move_costs[battle_units[x].y * COMBAT_MAP_WIDTH + battle_units[x].x] = COST_IMPASSABLE;
    }
    for (x = 0; x < num_vortexes; x++)
        combat_move_costs[vortexes[x].y * COMBAT_MAP_WIDTH + vortexes[x].x] = COST_IMPASSABLE;
    if (combat_map->structure != STRUCTURE_NONE)
        combat_move_costs[STRUCTURE_Y * COMBAT_MAP_WIDTH + STRUCTURE_X] = COST_IMPASSABLE;
    if (combat_map->city_walls == 1 || combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] > 0)
        Block_Moves_Through_City_Walls(active_battle_unit);
    teleports_or_merges = 0;
    kind = Get_Teleporting_Or_Merging(active_battle_unit);
    if (kind == MOVE_KIND_TELEPORTING || kind == MOVE_KIND_MERGING)
        teleports_or_merges = 1;
    unused_moves = battle_units[active_battle_unit].moves;
    unused_movement = Calculate_Unit_Movement(battle_units[active_battle_unit].unit_idx);
    unused_unit_x = battle_units[active_battle_unit].x;
    unused_unit_y = battle_units[active_battle_unit].y;
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
        for (x = 0; x < COMBAT_MAP_WIDTH; x++)
            combat_grid[y][x] = GRID_OUT_OF_REACH;
    }
    if (combat_map->city_walls == 1 && battle_units[active_battle_unit].owner == combat_attacker &&
        (battle_units[active_battle_unit].abilities & ABILITY_WALL_CRUSHER)) {
        for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
            for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
                if (Square_Has_Standing_City_Wall(x, y) == 1)
                    combat_grid[y][x] = NOT_A_UNIT;
            }
        }
    }
    for (x = 0; x < num_battle_units; x++) {
        /* not one hidden by Invisibility */
        if (battle_units[x].status == BATTLE_ACTIVE && battle_units[x].picture_effect != PICTURE_EFFECT_HIDDEN)
            combat_grid[battle_units[x].y][battle_units[x].x] = x;
    }
    reach = 0;
    if (!teleports_or_merges)
        reach = battle_units[active_battle_unit].moves;
    else if (battle_units[active_battle_unit].moves > 0)
        reach = 20;
    unused_num_reachable = 0;
    Mark_Combat_Reach(battle_units[active_battle_unit].x, battle_units[active_battle_unit].y, reach);
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
        row_start = y * COMBAT_MAP_WIDTH;
        for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
            if (combat_path_from_cells[row_start + x] == 1) {
                combat_grid[y][x] = GRID_REACHABLE;
                unused_num_reachable++;
            }
        }
    }
    combat_grid[battle_units[active_battle_unit].y][battle_units[active_battle_unit].x] = active_battle_unit;
}

/* Returns 1 if the other side sees the battle unit: it is not invisible (Invisibility), or a unit of
   the other side has Illusions Immunity, or a live enemy unit stands next to it; else 0. */
int far Battle_Unit_Is_Visible(int unit)
{
    unsigned long enchantments;
    int owner;
    int distance;
    int i;
    int visible;

    owner = battle_units[unit].owner;
    /* BUG: the computer aims its spells and its melee at a hero made invisible by an item as though
       it saw the hero. item_enchantments is left out of enchantments. Fixed in CP 1.60 (IW045). */
    enchantments = battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
    visible = 1;
    if ((enchantments & ENCHANTMENT_INVISIBILITY) || (battle_units[unit].abilities & ABILITY_INVISIBILITY)) {
        visible = 0;
        if (owner == combat_defender && attacker_sees_invisible == 1)
            visible = 1;
        if (owner == combat_attacker && defender_sees_invisible == 1)
            visible = 1;
        if (!visible) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != owner) {
                    distance = Battle_Unit_Distance(unit, i);
                    if (distance < 2)
                        visible = 1;
                }
            }
        }
    }
    return visible;
}

/* In a city combat, adds to collateral_damage one for each live attacking unit within the city
   walls' block. Returns 0 for any other combat, and nothing (falls off the end) for a city. */
int far Add_Collateral_Damage(void)
{
    int i;

    if (combat_target_type != COMBAT_TARGET_CITY)
        return 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == combat_attacker &&
            Battle_Unit_Within_City_Walls(i) == 1)
            collateral_damage++;
    }
    /* LATENT BUG: a caller that read the result in a city combat would get a meaningless value.
       Add_Collateral_Damage falls off its end here and returns whatever AX last held; its one
       caller, Start_Combat_Turn, does not read it. */
}

/* Returns the battle unit's move kind (as Load_Combat_Move_Costs uses it) when it moves by Teleporting
   or Merging, which skip pathing; else 0. */
int far Get_Teleporting_Or_Merging(int unit)
{
    if (battle_units[unit].movement_flags & ABILITY_TELEPORTING)
        return MOVE_KIND_TELEPORTING;
    if (battle_units[unit].movement_flags & ABILITY_MERGING)
        return MOVE_KIND_MERGING;
    return 0;
}
