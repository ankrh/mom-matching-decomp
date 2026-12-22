/* FUN_6C580: sets unit's f_0E to FUN_F2D72 of its type record's f_05 and the unit.
   FUN_6C5C7: starts a combat turn: sets turn globals, runs per-side spell effects, then for
   each live unit resets f_07/f_54/f_56, applies status effects (f_33, f_22 flags, owner
   swap on FUN_0FFA8(4) == 3) and calls FUN_7FCBA for units with flag 0x40 or f_1C 0x2000.
   Load_Combat_Move_Costs: fills combat_move_costs with the combat map's costs for how the battle unit moves
   (walking, flying, sailing, or swimming's cheaper of walking and sailing).
   FUN_6CC78: moves a unit to (x, y): blocks occupied squares in combat_move_costs, walks the combat_path_x/combat_path_y
   path from Find_Combat_Path (kinds 6/7 use FUN_AEDF4/FUN_AF07F) and deducts the cost from f_07.
   Battle_Unit_Is_Visible: returns 1 if the other side sees the battle unit: not invisible, seen through
   Illusions Immunity, or next to a live enemy unit; else 0.
   Add_Collateral_Damage: in a city combat, adds to collateral_damage one for each live attacking unit within
   the city walls (falls off the end, no return value); else returns 0.
   Get_Teleporting_Or_Merging: returns the unit's move kind if it moves by Teleporting (6) or Merging (7), else 0.
   Set_Active_Battle_Unit: makes a unit the active battle unit, clearing the old one's moving flag.
   FUN_6D1AB: acts on square (x, y) from combat_grid: attacks via FUN_9AD04 a target (99 or a live
   enemy unit) if adjacent or the unit's f_02 / 10 is 1-3, else moves there via FUN_6CC78 if empty.
   Fill_Combat_Grid: fills combat_grid for the active battle unit: the live battle units not hidden by
   Invisibility, -1 the squares it can move to, 99 the standing city walls a Wall Crusher
   attacker can attack, -2 the rest. */
#include "MOM.H"

void far FUN_6C580(int unit)
{
    battle_units[unit].figure_pictures_idx = FUN_F2D72(unit_list[battle_units[unit].unit_idx].unit_type, unit);
}

void far FUN_6C5C7(void)
{
    int r;
    int saved;
    int i;

    units_immobilized = 1;
    ai_idle_turns++;
    combat_turn++;
    wizard_can_cast = 1;
    mouse_battle_unit = -1;
    computer_side_moved = 0;
    Apply_Mana_Leak();
    if (combat_wide_enchantments[0x12])
        FUN_AE3E9(combat_attacker);
    if (combat_wide_enchantments[0x13])
        FUN_AE3E9(combat_defender);
    if (combat_wide_enchantments[0x08])
        FUN_AE126(combat_attacker);
    if (combat_wide_enchantments[0x09])
        FUN_AE126(combat_defender);
    saved = active_battle_unit;
    FUN_AFA31();
    active_battle_unit = saved;
    Calc_Combat_Bonuses(combat_terrain);
    Add_Collateral_Damage();
    for (i = 0; i < num_battle_units; i++) {
        battle_units[i].times_attacked = 0;
        if (battle_units[i].status != 0)
            continue;
        Calculate_Battle_Unit_Stats(&battle_units[i]);
        Apply_Combat_Effects(&battle_units[i]);
        battle_units[i].moves = Calculate_Battle_Unit_Movement(i);
        battle_units[i].action = 0;
        if ((combat_wide_enchantments[0x10] && battle_units[i].owner == combat_defender) ||
            (combat_wide_enchantments[0x11] && battle_units[i].owner == combat_attacker)) {
            r = FUN_98FCB(battle_units[i], resistance_to_all_bonus[battle_units[i].owner] + 1, spell_data[168].realm);
            if (r > 0) {
                battle_units[i].action = 4;
                battle_units[i].moves = 0;
            }
        }
        if ((combat_wide_enchantments[0x18] && battle_units[i].owner == combat_defender) ||
            (combat_wide_enchantments[0x19] && battle_units[i].owner == combat_attacker)) {
            if (battle_units[i].moves > 0)
                battle_units[i].moves = battle_units[i].moves - 2;
            if (battle_units[i].moves < 1)
                battle_units[i].moves = 0;
        }
        if (battle_units[i].web_hit_points > 0) {
            if (battle_units[i].ranged_attack_type / 10 == 2)
                r = battle_units[i].melee > battle_units[i].range ? battle_units[i].melee : battle_units[i].range;
            else if (battle_units[i].ranged_attack_type > 100)
                r = battle_units[i].melee + battle_units[i].range;
            else
                r = battle_units[i].melee;
            battle_units[i].web_hit_points = battle_units[i].web_hit_points - r;
            if (battle_units[i].web_hit_points <= 0) {
                battle_units[i].web_hit_points = 0;
            } else {
                battle_units[i].action = 4;
                battle_units[i].moves = 0;
            }
        }
        if (battle_units[i].combat_spells & 0x40) {
            battle_units[i].action = 4;
            battle_units[i].moves = 0;
        }
        battle_units[i].confusion = 0;
        if (battle_units[i].combat_spells & 2) {
            r = FUN_0FFA8(4);
            if (r == 1) {
                battle_units[i].action = 4;
                battle_units[i].moves = 0;
            }
            if (r == 2)
                battle_units[i].confusion = 1;
            if (r == 3) {
                battle_units[i].confusion = 2;
                if (battle_units[i].owner == combat_attacker)
                    battle_units[i].owner = combat_defender;
                else
                    battle_units[i].owner = combat_attacker;
            }
        }
        if ((battle_units[i].combat_enchantments & 0x40) || (battle_units[i].item_enchantments & 0x40) ||
            (unit_list[battle_units[i].unit_idx].enchantments & 0x40) || (battle_units[i].abilities & 0x2000)) {
            if (battle_units[i].status == 0)
                FUN_7FCBA(i, 1, 0);
        }
    }
}
/* Fills combat_move_costs with the combat map's costs for how the battle unit moves: walking,
   flying (also Teleporting and Merging), sailing, or for swimming the cheaper of walking and sailing. */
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
    case 1:     /* walking */
        Far_Copy(combat_move_costs, combat_map->walking_costs, sizeof combat_map->walking_costs);
        break;
    case 2:     /* flying */
        Far_Copy(combat_move_costs, combat_map->flying_costs, sizeof combat_map->flying_costs);
        break;
    case 3:     /* Get_Move_Kind never gives it */
        Far_Copy(combat_move_costs, combat_map->f_AD4, sizeof combat_map->f_AD4);
        break;
    case 4:     /* sailing */
        Far_Copy(combat_move_costs, combat_map->sailing_costs, sizeof combat_map->sailing_costs);
        break;
    case 5:     /* swimming: by land or water */
        for (y = 0; y < 22; y++) {
            for (x = 0; x < 21; x++) {
                combat_move_costs[y * 21 + x] = combat_map->sailing_costs[y][x] > combat_map->walking_costs[y][x] ?
                    combat_map->walking_costs[y][x] : combat_map->sailing_costs[y][x];
            }
        }
        break;
    case 6:     /* Teleporting */
    case 7:     /* Merging */
        Far_Copy(combat_move_costs, combat_map->flying_costs, sizeof combat_map->flying_costs);
        break;
    }
}

int far FUN_6CC78(int unit, int x, int y)
{
    int step;
    int dx;
    int dy;
    char owner;
    int fromx;
    int fromy;
    int tox;
    int toy;
    int kind;
    int special;
    int saved;
    int i;

    owner = battle_units[unit].owner;
    Load_Combat_Move_Costs(unit);
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0)
            combat_move_costs[battle_units[i].y * 21 + battle_units[i].x] = 0xFF;
    }
    for (i = 0; i < num_vortexes; i++)
        combat_move_costs[vortexes[i].y * 21 + vortexes[i].x] = 0xFF;
    if (combat_map->structure != 0)
        combat_move_costs[0xED] = 0xFF;
    if (combat_map->city_walls == 1 || combat_map->city_enchantments[8] > 0)
        Block_Moves_Through_City_Walls(unit);
    special = 0;
    kind = Get_Teleporting_Or_Merging(unit);
    if (kind == 6 || kind == 7) {
        combat_path_length = 0;
        special = 1;
    } else {
        Find_Combat_Path(battle_units[unit].x, battle_units[unit].y, x, y);
        if (combat_path_length == 0)
            return 0;
    }
    fromx = battle_units[unit].x;
    fromy = battle_units[unit].y;
    g_7082 = 0;
    battle_units[unit].moving = 1;
    saved = FUN_764C5(unit);
    if (!special) {
        battle_units[unit].facing_x = x;
        battle_units[unit].facing_y = y;
        for (step = 0; step < combat_path_length; step++) {
            battle_units[unit].facing_x = combat_path_x[step];
            battle_units[unit].facing_y = combat_path_y[step];
            if (sound_effects == 1)
                FUN_2467B(saved);
            if (movement_animations == 1) {
                for (i = 0; i < 8; i++) {
                    battle_units[unit].move_step = battle_units[unit].move_step + 1;
                    FUN_767A0();
                    FUN_06DC3();
                }
            } else {
                battle_units[unit].move_step = 7;
                FUN_767A0();
                FUN_06DC3();
            }
            if (sound_effects == 1)
                FUN_2467B(silent_sound);
            FUN_9EDAA(unit);
            if (battle_units[unit].status > 0)
                break;
            battle_units[unit].move_step = 0;
            battle_units[unit].x = combat_path_x[step];
            battle_units[unit].y = combat_path_y[step];
        }
    } else if (kind == 6) {
        FUN_AEDF4(unit, x, y);
    } else {
        FUN_AF07F(unit, x, y);
    }
    battle_units[unit].move_step = 0;
    battle_units[unit].moving = 0;
    if (combat_path_length > 1) {
        fromx = combat_path_x[combat_path_length - 2];
        fromy = combat_path_y[combat_path_length - 2];
        tox = combat_path_x[combat_path_length - 1];
        toy = combat_path_y[combat_path_length - 1];
    } else {
        tox = x;
        toy = y;
    }
    dx = tox - fromx;
    dy = toy - fromy;
    if (!special) {
        battle_units[unit].x = battle_units[unit].facing_x;
        battle_units[unit].y = battle_units[unit].facing_y;
        battle_units[unit].facing_x = tox + dx;
        battle_units[unit].facing_y = toy + dy;
        battle_units[unit].moves = battle_units[unit].moves - combat_path_costs[battle_units[unit].y * 21 + battle_units[unit].x];
    } else if (battle_units[unit].moves > 2) {
        battle_units[unit].moves = battle_units[unit].moves - 2;
    } else {
        battle_units[unit].moves = 0;
    }
    if (battle_units[unit].moves < 0)
        battle_units[unit].moves = 0;
}

/* Makes battle unit `unit` the active battle unit; the old one stops moving. */
void far Set_Active_Battle_Unit(int unit)
{
    battle_units[active_battle_unit].moving = 0;
    active_battle_unit = unit;
}

void far FUN_6D1AB(int unit, int x, int y)
{
    int dx;
    int dy;
    int r;
    int kind;
    int tx;
    int ty;
    int other;

    other = combat_grid[y][x];
    if (other == 99 || (other >= 0 && battle_units[other].owner != battle_units[unit].owner &&
                        battle_units[other].status == 0)) {
        if (other == 99) {
            tx = x;
            ty = y;
        } else {
            tx = battle_units[other].x;
            ty = battle_units[other].y;
        }
        dx = abs(tx - battle_units[unit].x);
        dy = abs(ty - battle_units[unit].y);
        r = -2;
        if (battle_units[unit].moves > 0) {
            if (other == 99) {
                if (dx <= 1 && dy <= 1) {
                    FUN_9AD04(unit, other, tx, ty);
                } else {
                    kind = battle_units[unit].ranged_attack_type / 10;
                    if (kind == 1 || kind == 2 || kind == 3)
                        FUN_9AD04(unit, other, tx, ty);
                }
            } else if (Attacker_Can_Reach_Target(unit, other) == 1) {
                if (dx <= 1 && dy <= 1) {
                    if (City_Walls_Allow_Melee(unit, other) == 1) {
                        FUN_9AD04(unit, other, tx, ty);
                    } else {
                        kind = battle_units[unit].ranged_attack_type / 10;
                        if (kind == 1 || kind == 2 || kind == 3)
                            FUN_9AD04(unit, other, tx, ty);
                    }
                } else {
                    kind = battle_units[unit].ranged_attack_type / 10;
                    if (kind == 1 || kind == 2 || kind == 3)
                        FUN_9AD04(unit, other, tx, ty);
                }
            }
        }
    } else if (other == -1 && battle_units[unit].moves > 0) {
        FUN_6CC78(unit, x, y);
    }
}
/* Fills combat_grid for the active battle unit: the live battle units not hidden by Invisibility, -1 the
   squares it can move to, 99 the standing city walls a Wall Crusher attacker can attack, -2 the rest. */
void far Fill_Combat_Grid(void)
{
    int x;      /* also a battle unit's index */
    int row_start;
    int unit_x;     /* unit_x, unit_y, movement, moves and num_reachable are unused, as in the original */
    int unit_y;
    int num_reachable;
    int movement;
    int moves;
    int kind;
    int teleports_or_merges;
    int y;
    int reach;

    Load_Combat_Move_Costs(active_battle_unit);
    for (x = 0; x < num_battle_units; x++) {
        if (battle_units[x].status == 0)
            combat_move_costs[battle_units[x].y * 21 + battle_units[x].x] = 0xFF;
    }
    for (x = 0; x < num_vortexes; x++)
        combat_move_costs[vortexes[x].y * 21 + vortexes[x].x] = 0xFF;
    if (combat_map->structure != 0)
        combat_move_costs[11 * 21 + 6] = 0xFF;
    if (combat_map->city_walls == 1 || combat_map->city_enchantments[8] > 0)
        Block_Moves_Through_City_Walls(active_battle_unit);
    teleports_or_merges = 0;
    kind = Get_Teleporting_Or_Merging(active_battle_unit);
    if (kind == 6 || kind == 7)
        teleports_or_merges = 1;
    moves = battle_units[active_battle_unit].moves;
    movement = Calculate_Unit_Movement(battle_units[active_battle_unit].unit_idx);
    unit_x = battle_units[active_battle_unit].x;
    unit_y = battle_units[active_battle_unit].y;
    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++)
            combat_grid[y][x] = -2;
    }
    if (combat_map->city_walls == 1 && battle_units[active_battle_unit].owner == combat_attacker &&
        (battle_units[active_battle_unit].abilities & 8)) {    /* Wall Crusher */
        for (y = 0; y < 22; y++) {
            for (x = 0; x < 21; x++) {
                if (Square_Has_Standing_City_Wall(x, y) == 1)
                    combat_grid[y][x] = 99;
            }
        }
    }
    for (x = 0; x < num_battle_units; x++) {
        if (battle_units[x].status == 0 && battle_units[x].picture_effect != 5)    /* 5: hidden by Invisibility */
            combat_grid[battle_units[x].y][battle_units[x].x] = x;
    }
    reach = 0;
    if (!teleports_or_merges)
        reach = battle_units[active_battle_unit].moves;
    else if (battle_units[active_battle_unit].moves > 0)
        reach = 20;
    num_reachable = 0;
    Mark_Combat_Reach(battle_units[active_battle_unit].x, battle_units[active_battle_unit].y, reach);
    for (y = 0; y < 22; y++) {
        row_start = y * 21;
        for (x = 0; x < 21; x++) {
            if (combat_path_from_cells[row_start + x] == 1) {
                combat_grid[y][x] = -1;
                num_reachable++;
            }
        }
    }
    combat_grid[battle_units[active_battle_unit].y][battle_units[active_battle_unit].x] = active_battle_unit;
}

/* Returns 1 if the other side sees the battle unit: it is not invisible (Invisibility), or the other
   side has Illusions Immunity, or a live enemy unit stands next to it; else 0. */
int far Battle_Unit_Is_Visible(int unit)
{
    unsigned long enchantments;
    int owner;
    int distance;
    int i;
    int visible;

    owner = battle_units[unit].owner;
    enchantments = battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
    visible = 1;
    if ((enchantments & 0x8000L) || (battle_units[unit].abilities & 0x40)) {    /* Invisibility */
        visible = 0;
        if (owner == combat_defender && attacker_sees_invisible == 1)
            visible = 1;
        if (owner == combat_attacker && defender_sees_invisible == 1)
            visible = 1;
        if (!visible) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner != owner) {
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

    if (combat_target_type != 1)
        return 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0 && battle_units[i].owner == combat_attacker) {
            if (Battle_Unit_Within_City_Walls(i) == 1)
                collateral_damage++;
        }
    }
}

/* Returns the battle unit's move kind (as Load_Combat_Move_Costs uses it) when it moves by Teleporting (6)
   or Merging (7), which skip pathing; else 0. */
int far Get_Teleporting_Or_Merging(int unit)
{
    if (battle_units[unit].movement_flags & 0x10)   /* Teleporting */
        return 6;
    if (battle_units[unit].movement_flags & 0x80)   /* Merging */
        return 7;
    return 0;
}




