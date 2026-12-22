/* FUN_6C580: sets unit's f_0E to FUN_F2D72 of its type record's f_05 and the unit.
   FUN_6C5C7: starts a combat turn: sets turn globals, runs per-side spell effects, then for
   each live unit resets f_07/f_54/f_56, applies status effects (f_33, f_22 flags, owner
   swap on FUN_0FFA8(4) == 3) and calls FUN_7FCBA for units with flag 0x40 or f_1C 0x2000.
   FUN_6CB64: picks a kind from Get_Move_Kind(unit), or Get_Teleporting_Or_Merging(unit) if positive, and fills
   combat_move_costs with combat_map's 22x21 byte map f_738/f_906/f_AD4/f_CA2 for it (kind 5: their minimum).
   FUN_6CC78: moves a unit to (x, y): blocks occupied squares in combat_move_costs, walks the combat_path_x/combat_path_y
   path from Find_Combat_Path (kinds 6/7 use FUN_AEDF4/FUN_AF07F) and deducts the cost from f_07.
   FUN_6D74C: returns 0 if the unit has flag 0x8000 (own or type flags) or f_1C bit 0x40, its
   owner is not combat_defender/combat_attacker with attacker_sees_invisible/defender_sees_invisible set, and no other-owner unit with f_34 zero
   has Battle_Unit_Distance(unit, other) below 2; else 1.
   FUN_6D85B: returns 0 unless combat_target_type is 1; then adds to collateral_damage one for each combat_attacker-owned unit
   with f_34 zero for which Battle_Unit_Within_City_Walls returns 1 (falls off the end, no return value).
   Get_Teleporting_Or_Merging: returns the unit's move kind if it moves by Teleporting (6) or Merging (7), else 0.
   Set_Active_Battle_Unit: makes a unit the active battle unit, clearing the old one's moving flag.
   FUN_6D1AB: acts on square (x, y) from combat_grid: attacks via FUN_9AD04 a target (99 or a live
   enemy unit) if adjacent or the unit's f_02 / 10 is 1-3, else moves there via FUN_6CC78 if empty.
   FUN_6D3EE: builds combat_grid for unit active_battle_unit: -2 everywhere, 99 where Square_Has_Standing_City_Wall says so, unit
   indices, -1 where Mark_Combat_Reach's combat_path_from_cells reach map is 1 (range f_07, or 20 for kinds 6/7). */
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
    FUN_6D85B();
    for (i = 0; i < num_battle_units; i++) {
        battle_units[i].times_attacked = 0;
        if (battle_units[i].status != 0)
            continue;
        FUN_8EDFD(&battle_units[i]);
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
void far FUN_6CB64(int unit)
{
    int kind;
    int i;
    int j;

    kind = Get_Move_Kind(unit);
    i = Get_Teleporting_Or_Merging(unit);
    if (i > 0)
        kind = i;
    switch (kind) {
    case 0:
    case 1:
        Far_Copy(combat_move_costs, combat_map->walking_costs, 0x1CE);
        break;
    case 2:
        Far_Copy(combat_move_costs, combat_map->flying_costs, 0x1CE);
        break;
    case 3:
        Far_Copy(combat_move_costs, combat_map->f_AD4, 0x1CE);
        break;
    case 4:
        Far_Copy(combat_move_costs, combat_map->sailing_costs, 0x1CE);
        break;
    case 5:
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 21; j++) {
                combat_move_costs[i * 21 + j] =combat_map->sailing_costs[i][j] > combat_map->walking_costs[i][j] ?
                    combat_map->walking_costs[i][j] : combat_map->sailing_costs[i][j];
            }
        }
        break;
    case 6:
    case 7:
        Far_Copy(combat_move_costs, combat_map->flying_costs, 0x1CE);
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
    FUN_6CB64(unit);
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
                    if (FUN_87D2D(unit, other) == 1) {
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
void far FUN_6D3EE(void)
{
    int j;
    int row;
    int x;
    int y;
    int count;
    int type;
    int moves;
    int kind;
    int special;
    int i;
    int range;

    FUN_6CB64(active_battle_unit);
    for (j = 0; j < num_battle_units; j++) {
        if (battle_units[j].status == 0)
            combat_move_costs[battle_units[j].y * 21 + battle_units[j].x] = 0xFF;
    }
    for (j = 0; j < num_vortexes; j++)
        combat_move_costs[vortexes[j].y * 21 + vortexes[j].x] = 0xFF;
    if (combat_map->structure != 0)
        combat_move_costs[0xED] = 0xFF;
    if (combat_map->city_walls == 1 || combat_map->city_enchantments[8] > 0)
        Block_Moves_Through_City_Walls(active_battle_unit);
    special = 0;
    kind = Get_Teleporting_Or_Merging(active_battle_unit);
    if (kind == 6 || kind == 7)
        special = 1;
    moves = battle_units[active_battle_unit].moves;
    type = Calculate_Unit_Movement(battle_units[active_battle_unit].unit_idx);
    x = battle_units[active_battle_unit].x;
    y = battle_units[active_battle_unit].y;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 21; j++)
            combat_grid[i][j] = -2;
    }
    if (combat_map->city_walls == 1 && battle_units[active_battle_unit].owner == combat_attacker &&
        (battle_units[active_battle_unit].abilities & 8)) {
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 21; j++) {
                if (Square_Has_Standing_City_Wall(j, i) == 1)
                    combat_grid[i][j] = 99;
            }
        }
    }
    for (j = 0; j < num_battle_units; j++) {
        if (battle_units[j].status == 0 && battle_units[j].picture_effect != 5)
            combat_grid[battle_units[j].y][battle_units[j].x] = j;
    }
    range = 0;
    if (!special)
        range = battle_units[active_battle_unit].moves;
    else if (battle_units[active_battle_unit].moves > 0)
        range = 20;
    count = 0;
    Mark_Combat_Reach(battle_units[active_battle_unit].x, battle_units[active_battle_unit].y, range);
    for (i = 0; i < 22; i++) {
        row = i * 21;
        for (j = 0; j < 21; j++) {
            if (combat_path_from_cells[row + j] == 1) {
                combat_grid[i][j] = -1;
                count++;
            }
        }
    }
    combat_grid[battle_units[active_battle_unit].y][battle_units[active_battle_unit].x] = active_battle_unit;
}

int far FUN_6D74C(int unit)
{
    unsigned long flags;
    int owner;
    int r;
    int i;
    int result;

    owner = battle_units[unit].owner;
    flags = battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
    result = 1;
    if ((flags & 0x8000L) || (battle_units[unit].abilities & 0x40)) {
        result = 0;
        if (owner == combat_defender && attacker_sees_invisible == 1)
            result = 1;
        if (owner == combat_attacker && defender_sees_invisible == 1)
            result = 1;
        if (!result) {
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner != owner) {
                    r = Battle_Unit_Distance(unit, i);
                    if (r < 2)
                        result = 1;
                }
            }
        }
    }
    return result;
}
int far FUN_6D85B(void)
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

/* Returns the battle unit's move kind (as FUN_6CB64 uses it) when it moves by Teleporting (6)
   or Merging (7), which skip pathing; else 0. */
int far Get_Teleporting_Or_Merging(int unit)
{
    if (battle_units[unit].movement_flags & 0x10)   /* Teleporting */
        return 6;
    if (battle_units[unit].movement_flags & 0x80)   /* Merging */
        return 7;
    return 0;
}




