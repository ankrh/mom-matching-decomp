/* FUN_7458C(idx): 1 if battle unit idx's f_1A has bit 1, 2, 4 or 0x10, or its f_18 has 0x1800 or 0x4000; else 0.
   FUN_74621(): g_C586 if its leadership_bonus entry is greater than g_C584's, else g_C584.
   FUN_7464F(idx): unless idx is g_C436, calls FUN_831CB(idx + 20, g_C480, g_C47E, g_C47C); then if
   FUN_7B750() is -1, calls FUN_744A0 and FUN_8972C(idx).
   FUN_74699(): resets g_C58A, active_tile_shown, mouse_tile_shown, combat_turn_started, calls FUN_181FC(1, &standard_mouse_regions[0]) and FUN_7464F(g_C434) if
   g_C430 is 0; if FUN_7B750() is -1, calls FUN_6C5C7, FUN_7464F for g_C584 (setting g_C430) and g_C436.
   FUN_74727(player): 0 if neither side has battle units with f_34 2; sends player's home (attack_from_x, attack_from_y), then
   settles the other side's (FUN_0FFA8 rolls, FUN_51xxx checks), relocating them around (g_C480, g_C47E) with
   FUN_7518B unless the other side is g_C586, and lists their unit types with FUN_7651F.
   FUN_7510F(a, b, c, d): index of the first of city_count city_list records whose f_0F, f_10, f_11, f_12 are a, b, c, d; else -1.
   FUN_7518B(a, b, c, player): 0 if the units FUN_45534 lists at (a, b, c) are not player's or are 9, or a tower_sites entry is at (a, b);
   else moves player's battle units (f_34 2) there with FUN_7555E (filtered by FUN_51xxx checks and unit_types f_14 counts), returns 1.
   FUN_7555E(a, b, c, idx, n): 0 if 9 - n < 1; else sets unit_list[idx]'s f_00, f_01, f_02 to a, b, c and returns 1.
   FUN_755BB(): sets the combat mouse cursor combat_mouse_region->f_00 for the tile under the pointer (g_C524 grid: 3, 7, or by
   distance, FUN_7645F, FUN_87D2D and FUN_7592D against the unit there), records the tile, calls FUN_181FC(1, combat_mouse_region).
   FUN_7592D(a, d): 3 unless a's f_02 / 10 is 1-3; then 4 if a's f_3A | f_2C | type f_18 has 0x400000, else if d's has
   0x8000 or d's f_1C has 0x40, 4 if g_C420 is 1 else 3; otherwise 4.
   FUN_75A81(): for up to 4 g_C4C2 / g_C486 pairs from g_C43C / g_C43A, stores FUN_1D6C7(x + i * 17, 0xB3, pair[0],
   "", pair[1]) in g_C45E / g_C440 (x 0xF7 if g_C586 / g_C584 is human_player, else 8).
   FUN_75B58(idx): by battle unit idx's f_16: 2 if bit 8, else 5 if 4, else 1 if 0x20 or 0x40, else 4 if 2; else 1.
   FUN_75BE4(player, unit, x, y): if g_C588 < 36, adds battle unit g_C588 with FUN_75C69 and increments g_C588;
   else reuses the first battle unit with f_34 > 0 whose unit's f_02 is 9.
   FUN_75C69(idx, player, unit, x, y): fills battle unit idx from unit with FUN_8EAB9, sets its f_0E to
   FUN_F2D72(unit's f_05, FUN_883E4()), its f_35 to player, f_44/f_48 to x, f_46/f_4A to y, and zeroes f_4C-f_54.
   FUN_75D93(count, units): builds the battle units from g_C586's units and g_C584's at (g_C480, g_C47E, g_C47C),
   sets g_C43E/g_C436/g_C434, zeroes f_44-f_62, calls FUN_87823 for both sides; returns g_C584's unit count.
   FUN_762FB(idx): 1 if battle unit idx's f_16 has bit 8, then 0 if its f_22 has 0x1000 or 0x40.
   FUN_76350(idx, unused): 1 if battle unit idx's f_3A | f_2C | its type's f_18 has bit 0x10000 or
   0x20000, or its type's unit_types f_18 or its f_16 has bit 8; then 0 if its f_22 has 0x1000 or 0x40.
   FUN_7645F(a, d): 1 if FUN_76350(a, 1) is 1, else if FUN_76350(d, 1) is 1 then a's f_02 > 0, else 1.
   FUN_764C5(arg): calls FUN_2467B(g_C41A) if sound_effects is 1, then returns FUN_9EC30(arg) bracketed by
   FUN_07CC2(world_data_space) and FUN_07CF0(world_data_space).
   FUN_76505(): zeroes g_C432, calls FUN_7A80A(human_player), then FUN_6D3EE().
   FUN_7651F(count, ids): builds in message_buffer a list of the up to 9 distinct ids with their counts ("<n> <unit_types[id]
   name>", separators by FUN_62B5C, a trailing 's' cut when n is 1 unless id is 8 or 0x1B); "" if count < 1.
   (BCC stores its " " in the tail of "While fleeing you lost: ".)
   FUN_744A0(): for each of 30 combat_wide_enchantments entries that is 1 (entries 20 and 21: > 0), appends the pair
   (g_C4FE[g_50AC[i/2][0]], g_50AC[i/2][1]) to g_C4C2 (even i, count g_C482) or g_C486 (odd i, g_C484). */
#include "MOM.H"
int combat_turn_started; /* 1 once the new combat turn has started, 0 while the turn passes to the other side */

void far FUN_744A0(void)
{
    int i, j, present;

    g_C482 = 0;
    g_C484 = 0;
    for (i = 0; i < 30; i++) {
        present = 0;
        if (combat_wide_enchantments[i] == 1) present = 1;
        if (i == 20 || i == 21) {
            if (combat_wide_enchantments[i] > 0)
                present = 1;
            else
                present = 0;
        }
        if (present == 1) {
            j = i / 2;
            if (i % 2 == 0) {
                g_C4C2[g_C482][0] = g_C4FE[g_50AC[j][0]];
                g_C4C2[g_C482][1] = g_50AC[j][1];
                g_C482++;
            } else {
                g_C486[g_C484][0] = g_C4FE[g_50AC[j][0]];
                g_C486[g_C484][1] = g_50AC[j][1];
                g_C484++;
            }
        }
    }
}
int far FUN_7458C(int battle_unit_idx)
{
    if (battle_units[battle_unit_idx].spell_abilities & 1) return 1;
    if (battle_units[battle_unit_idx].spell_abilities & 2) return 1;
    if (battle_units[battle_unit_idx].spell_abilities & 4) return 1;
    if (battle_units[battle_unit_idx].spell_abilities & 0x10) return 1;
    if (battle_units[battle_unit_idx].immunities & 0x1800) return 1;
    if (battle_units[battle_unit_idx].immunities & 0x4000) return 1;
    return 0;
}

int far FUN_74621(void)
{
    if (leadership_bonus[g_C586] > leadership_bonus[g_C584])
        return g_C586;
    return g_C584;
}

void far FUN_7464F(int player_idx)
{
    int r;

    if (player_idx == g_C436) {
    } else
        ((int (far *)(int, int, int, int))FUN_831CB)(player_idx + 20, g_C480, g_C47E, g_C47C);
    r = FUN_7B750();
    if (r == -1) {
        FUN_744A0();
        FUN_8972C(player_idx);
    }
}

void far FUN_74699(void)
{
    int r;

    g_C58A = -1;
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    FUN_181FC(1, &standard_mouse_regions[0]);
    combat_turn_started = 0;
    if (g_C430 == 0) {
        active_tile_shown = 0;
        mouse_tile_shown = 0;
        FUN_7464F(g_C434);
    }
    r = FUN_7B750();
    if (r == -1) {
        FUN_6C5C7();
        if (g_C584 == g_C434) {
            FUN_7464F(g_C584);
            g_C430 = 1;
        }
        combat_turn_started = 1;
        if (g_C432 == 1)
            FUN_7464F(g_C436);
    }
}

int far FUN_74727(int player_idx)
{
    int count_a, count_b, y, x0, y0, range, x, unit, n, total, found;
    int ids[9];
    int i, other;

    n = 0;
    if (player_idx == g_C586)
        other = g_C584;
    else
        other = g_C586;
    count_a = 0;
    count_b = 0;
    for (i = 0; i < g_C588; i++) {
        if (unit_list[battle_units[i].unit_idx].plane == 9)
            battle_units[i].status = 4;
        if (battle_units[i].status == 2) {
            if (battle_units[i].owner == g_C586)
                count_a++;
            else if (battle_units[i].owner == g_C584)
                count_b++;
        }
    }
    if (count_a == 0 && count_b == 0)
        return 0;
    for (i = 0; i < g_C588; i++) {
        if (battle_units[i].status == 3)
            battle_units[i].status = 2;
    }
    for (i = 0; i < g_C588; i++) {
        if (battle_units[i].status == 2 && battle_units[i].owner == player_idx) {
            unit = battle_units[i].unit_idx;
            unit_list[unit].x = attack_from_x;
            unit_list[unit].y = attack_from_y;
            battle_units[i].status = 0;
        }
    }
    if (other == g_C586) {
        for (i = 0; i < g_C588; i++) {
            if (battle_units[i].status == 2) {
                if (unit_list[battle_units[i].unit_idx].road_turns_left > -1) {
                    unit_list[battle_units[i].unit_idx].order = 0;
                    unit_list[battle_units[i].unit_idx].road_turns_left = -1;
                }
                if (game_difficulty > 1 || other != human_player) {
                    if (unit_list[battle_units[i].unit_idx].hero_idx == -1) {
                        if (FUN_0FFA8(2) == 1)
                            battle_units[i].status = 0;
                    } else {
                        if (FUN_0FFA8(4) != 1)
                            battle_units[i].status = 0;
                    }
                } else
                    battle_units[i].status = 0;
                if ((battle_units[i].combat_spells & 0x40) || (battle_units[i].combat_spells & 2)
                    || ((battle_units[i].combat_spells & 0x1000) && battle_units[i].web_hit_points > 0))
                    battle_units[i].status = 2;
            }
        }
        if (FUN_ED6A5(g_C480, g_C47E, g_C47C) == 1) {
            total = 0;
            for (i = 0; i < g_C588; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner == other && battle_units[i].transport_capacity > 0)
                    total = total + battle_units[i].transport_capacity;
            }
            if (total == 0) {
                found = 0;
                for (i = 0; i < g_C588; i++) {
                    if (battle_units[i].status == 0 && battle_units[i].owner == other) {
                        unit = battle_units[i].unit_idx;
                        if (FUN_51C3C(unit) == 1)
                            found = 1;
                    }
                }
                if (found == 1) {
                } else {
                    for (i = 0; i < g_C588; i++) {
                        if (battle_units[i].status == 0 && battle_units[i].owner == other) {
                            unit = battle_units[i].unit_idx;
                            if (FUN_51BBC(unit) == 1 || FUN_51C9B(unit) == 1 || FUN_51E11(unit) == 1
                                || FUN_51DB8(unit) == 1)
                                battle_units[i].status = 0;
                            else
                                battle_units[i].status = 2;
                        }
                    }
                }
            } else {
                found = 0;
                for (i = 0; i < g_C588; i++) {
                    if (battle_units[i].status == 0 && battle_units[i].owner == other) {
                        unit = battle_units[i].unit_idx;
                        if (FUN_51C3C(unit) == 1)
                            found = 1;
                    }
                }
                if (found == 1) {
                } else {
                    x = 0;
                    for (i = 0; i < g_C588; i++) {
                        if (battle_units[i].status == 0 && battle_units[i].owner == other && battle_units[i].transport_capacity < 1) {
                            if (unit_list[battle_units[i].unit_idx].unit_type <= 0x22
                                || FUN_51E11(battle_units[i].unit_idx) == 1
                                || FUN_51DB8(battle_units[i].unit_idx) == 1
                                || FUN_51D4D(battle_units[i].unit_idx) == 1
                                || FUN_51C3C(battle_units[i].unit_idx) == 1
                                || FUN_51BBC(battle_units[i].unit_idx) == 1)
                                continue;
                            x++;
                            if (x > total)
                                battle_units[i].status = 2;
                        }
                    }
                }
            }
        }
        for (i = 0; i < g_C588; i++) {
            if (battle_units[i].status == 2 && battle_units[i].owner == other) {
                ids[n] = unit_list[battle_units[i].unit_idx].unit_type;
                n++;
            }
        }
        FUN_7651F(n, ids);
        return 0;
    }
    for (i = 0; i < g_C588; i++) {
        if (battle_units[i].status == 2) {
            if (other != human_player) {
                unit_list[battle_units[i].unit_idx].order = 0;
                unit_list[battle_units[i].unit_idx].road_turns_left = -1;
            }
            if (unit_list[battle_units[i].unit_idx].road_turns_left > -1) {
                unit_list[battle_units[i].unit_idx].order = 0;
                unit_list[battle_units[i].unit_idx].road_turns_left = -1;
            }
            if (game_difficulty > 1 || other != human_player) {
                if (unit_list[battle_units[i].unit_idx].hero_idx == -1) {
                    if (FUN_0FFA8(2) == 1)
                        battle_units[i].status = 4;
                } else {
                    if (FUN_0FFA8(4) == 1)
                        battle_units[i].status = 4;
                }
            }
            if ((battle_units[i].combat_spells & 0x40) || (battle_units[i].combat_spells & 2)
                || ((battle_units[i].combat_spells & 0x1000) && battle_units[i].web_hit_points > 0))
                battle_units[i].status = 4;
            if (battle_units[i].status == 4) {
                ids[n] = unit_list[battle_units[i].unit_idx].unit_type;
                n++;
            }
        }
    }
    y0 = g_C47E - 1;
    if (y0 < 0)
        y0 = 0;
    x0 = g_C480 - 1;
    if (x0 < 0)
        x0 = x0 + 60;
    range = 3;
    for (y = y0; y < y0 + range; y++) {
        if (y < 40) {
            for (i = x0; i < x0 + range; i++) {
                if (i >= 60)
                    x = i - 60;
                else
                    x = i;
                if (x == g_C480 && y == g_C47E)
                    continue;
                if (FUN_61F20(x, y, g_C47C) == -1 && FUN_7510F(x, y, g_C47C, other) == -1)
                    FUN_7518B(x, y, g_C47C, other);
            }
        }
    }
    for (i = 0; i < g_C588; i++) {
        if (battle_units[i].status == 2 && battle_units[i].owner == other) {
            battle_units[i].status = 4;
            ids[n] = unit_list[battle_units[i].unit_idx].unit_type;
            n++;
        }
    }
    FUN_7651F(n, ids);
}
int far FUN_7510F(int a, int b, int c, int d)
{
    int found = -1;
    int i;

    for (i = 0; i < city_count && found == -1; i++) {
        if (city_list[i].plane == c && city_list[i].owner == d && city_list[i].y == b
            && city_list[i].x == a)
            found = i;
    }
    return found;
}
int far FUN_7518B(int a, int b, int c, int player_idx)
{
    int count, placed, found, total, extra;
    int units[9];
    int i, unit;

    FUN_45534(a, b, c, &count, units);
    if (count > 0) {
        if (unit_list[units[0]].owner != player_idx)
            return 0;
        if (count >= 9)
            return 0;
    }
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        if (tower_sites[i].x == a && tower_sites[i].y == b)
            return 0;
    }
    placed = 0;
    if (FUN_ED6A5(a, b, c) == 1) {
        found = 0;
        for (i = 0; i < g_C588 && found == 0; i++) {
            if (battle_units[i].status == 2 && battle_units[i].owner == player_idx) {
                unit = battle_units[i].unit_idx;
                if (unit != -1 && FUN_51C3C(unit) == 1) {
                    placed = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            found = 0;
            for (i = 0; i < count && found == 0; i++) {
                unit = units[i];
                if (unit != -1 && FUN_51C3C(unit) == 1) {
                    placed = 1;
                    found = 1;
                }
            }
        }
        if (placed == 0) {
            total = 0;
            for (i = 0; i < g_C588; i++) {
                if (battle_units[i].status == 2 && battle_units[i].owner == player_idx) {
                    unit = battle_units[i].unit_idx;
                    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
                        total = total + unit_types[unit_list[unit].unit_type].transport_capacity;
                }
            }
            found = 0;
            extra = 0;
            for (i = 0; i < g_C588; i++) {
                if (battle_units[i].status == 2 && battle_units[i].owner == player_idx) {
                    unit = battle_units[i].unit_idx;
                    if (FUN_51BBC(unit) == 1 || FUN_51C9B(unit) == 1 || FUN_51E11(unit) == 1
                        || FUN_51DB8(unit) == 1) {
                        if (FUN_7555E(a, b, c, unit, count) == 1) {
                            count++;
                            battle_units[i].status = 0;
                        }
                    } else {
                        extra++;
                        if (extra <= total) {
                            if (FUN_7555E(a, b, c, unit, count) == 1) {
                                count++;
                                battle_units[i].status = 0;
                            }
                        }
                    }
                }
            }
        }
    } else {
        for (i = 0; i < g_C588; i++) {
            if (battle_units[i].status == 2 && battle_units[i].owner == player_idx) {
                unit = battle_units[i].unit_idx;
                if (FUN_51D11(unit) == 1)
                    return 0;
            }
        }
        placed = 1;
    }
    if (placed == 1) {
        for (i = 0; i < g_C588; i++) {
            if (battle_units[i].status == 2 && battle_units[i].owner == player_idx) {
                unit = battle_units[i].unit_idx;
                if (FUN_7555E(a, b, c, unit, count) == 1) {
                    count++;
                    battle_units[i].status = 0;
                }
            }
        }
    }
    return 1;
}

int far FUN_7555E(int a, int b, int c, int idx, int n)
{
    int room;

    room = 9 - n;
    if (room < 1)
        return 0;
    unit_list[idx].x = a;
    unit_list[idx].y = b;
    unit_list[idx].plane = c;
    return 1;
}
void far FUN_755BB(void)
{
    int target, tx;
    int dist_x, dist_y, mx, my, ty, tier;

    g_C58A = -1;
    active_tile_shown = 0;
    if (g_C582 > -1) {
        active_tile_shown = 1;
        active_tile_x = battle_units[g_C582].x;
        active_tile_y = battle_units[g_C582].y;
        if (g_C406 == 1 && g_C432 == 0) {
            if (battle_units[g_C582].owner != g_C436) {
            } else
                active_tile_shown = 0;
        }
    }
    combat_mouse_region->cursor = 1;
    mx = FUN_187EA() + 4;
    my = FUN_187F5() + 4;
    mouse_tile_shown = 0;
    if (my < 0xA8) {
        tx = FUN_DB9DC(mx, my);
        ty = FUN_DBA05(mx, my);
        switch (g_C524[ty][tx]) {
        case -2:
            combat_mouse_region->cursor = 3;
            break;
        case -1:
            mouse_tile_shown = 1;
            mouse_tile_x = tx;
            mouse_tile_y = ty;
            combat_mouse_region->cursor = 7;
            break;
        case 99:
            mouse_tile_shown = 1;
            mouse_tile_x = tx;
            mouse_tile_y = ty;
            tile_cursor_frame = (tile_cursor_frame + 1) % 3;
            target = g_C524[ty][tx];
            dist_x = abs(tx - battle_units[g_C582].x);
            dist_y = abs(ty - battle_units[g_C582].y);
            combat_mouse_region->cursor = 3;
            if (battle_units[g_C582].moves > 0) {
                if (dist_x <= 1 && dist_y <= 1)
                    combat_mouse_region->cursor = 5;
                else {
                    tier = battle_units[g_C582].ranged_attack_type / 10;
                    if (tier == 1 || tier == 2 || tier == 3)
                        combat_mouse_region->cursor = 4;
                }
            }
            break;
        default:
            mouse_tile_shown = 1;
            mouse_tile_x = tx;
            mouse_tile_y = ty;
            tile_cursor_frame = (tile_cursor_frame + 1) % 3;
            target = g_C524[ty][tx];
            g_C58A = target;
            if (g_C406 == 1 && g_C432 == 0) {
            } else if (battle_units[target].owner == human_player) {
            } else {
                dist_x = abs(battle_units[target].x - battle_units[g_C582].x);
                dist_y = abs(battle_units[target].y - battle_units[g_C582].y);
                combat_mouse_region->cursor = 3;
                if (battle_units[g_C582].moves > 0 && FUN_7645F(g_C582, target) == 1) {
                    if (dist_x <= 1 && dist_y <= 1) {
                        if (FUN_87D2D(g_C582, target) == 1)
                            combat_mouse_region->cursor = 5;
                        else
                            combat_mouse_region->cursor = FUN_7592D(g_C582, target);
                    } else
                        combat_mouse_region->cursor = FUN_7592D(g_C582, target);
                }
            }
            break;
        }
    }
    if (g_C432 == 1) {
        active_tile_shown = 0;
        mouse_tile_shown = 0;
    }
    combat_mouse_region->hotspot = 0;
    combat_mouse_region->x1 = 0;
    combat_mouse_region->y1 = 0;
    combat_mouse_region->x2 = 0x13F;
    combat_mouse_region->y2 = 0xC7;
    FUN_181FC(1, combat_mouse_region);
}
int far FUN_7592D(int attacker_idx, int defender_idx)
{
    int r;
    int tier;
    unsigned long attacker_flags, defender_flags;

    r = 3;
    tier = battle_units[attacker_idx].ranged_attack_type / 10;
    if (tier == 1 || tier == 2 || tier == 3) {
        r = 4;
        defender_flags = battle_units[defender_idx].combat_enchantments | battle_units[defender_idx].item_enchantments
            | unit_list[battle_units[defender_idx].unit_idx].enchantments;
        attacker_flags = battle_units[attacker_idx].combat_enchantments | battle_units[attacker_idx].item_enchantments
            | unit_list[battle_units[attacker_idx].unit_idx].enchantments;
        if (attacker_flags & 0x400000L)
            r = 4;
        else if ((defender_flags & 0x8000L) || (battle_units[defender_idx].abilities & 0x40)) {
            if (g_C420 == 1)
                r = 4;
            else
                r = 3;
        }
    } else
        r = 3;
    return r;
}
void far FUN_75A81(void)
{
    int i, x;

    if (g_C586 == human_player)
        x = 0xF7;
    else
        x = 8;
    for (i = 0; i + g_C43C < g_C482 && i < 4; i++)
        g_C45E[i] = FUN_1D6C7(x + i * 17, 0xB3, g_C4C2[i + g_C43C][0], "",
                              g_C4C2[i + g_C43C][1]);
    if (g_C584 == human_player)
        x = 0xF7;
    else
        x = 8;
    for (i = 0; i + g_C43A < g_C484 && i < 4; i++)
        g_C440[i] = FUN_1D6C7(x + i * 17, 0xB3, g_C486[i + g_C43A][0], "",
                              g_C486[i + g_C43A][1]);
}
int far FUN_75B58(int battle_unit_idx)
{
    if (battle_units[battle_unit_idx].movement_flags & 8)
        return 2;
    else if (battle_units[battle_unit_idx].movement_flags & 4)
        return 5;
    else if (battle_units[battle_unit_idx].movement_flags & 0x20)
        goto done;
    else if (battle_units[battle_unit_idx].movement_flags & 0x40)
        goto done;
    else if (battle_units[battle_unit_idx].movement_flags & 2)
        return 4;
done:
    return 1;
}

void far FUN_75BE4(int player_idx, int unit_idx, int x, int y)
{
    int i;

    if (g_C588 < 36) {
        FUN_75C69(g_C588, player_idx, unit_idx, x, y);
        g_C588++;
    } else {
        for (i = 0; i < g_C588; i++) {
            if (battle_units[i].status > 0 && unit_list[battle_units[i].unit_idx].plane == 9) {
                FUN_75C69(i, player_idx, unit_idx, x, y);
                break;
            }
        }
    }
}
void far FUN_75C69(int battle_unit_idx, int player_idx, int unit_idx, int x, int y)
{
    int r;

    FUN_8EAB9(unit_idx, &battle_units[battle_unit_idx]);
    r = FUN_883E4();
    battle_units[battle_unit_idx].figure_pictures_idx = FUN_F2D72(unit_list[unit_idx].unit_type, r);
    battle_units[battle_unit_idx].owner = player_idx;
    battle_units[battle_unit_idx].x = x;
    battle_units[battle_unit_idx].y = y;
    battle_units[battle_unit_idx].facing_x = x;
    battle_units[battle_unit_idx].facing_y = y;
    battle_units[battle_unit_idx].move_step = 0;
    battle_units[battle_unit_idx].enchantment_outline = 0;
    battle_units[battle_unit_idx].figures_hit = 0;
    battle_units[battle_unit_idx].moving = 0;
    battle_units[battle_unit_idx].action = 0;
}
int far FUN_75D93(int count, int *units)
{
    int i, n;

    for (i = 0; i < 36; i++) {
        battle_units[i].status = 6;
        battle_units[i].figure_pictures_idx = -1;
    }
    g_C588 = 0;
    for (i = 0; i < count; i++) {
        FUN_8EAB9(units[i], &battle_units[g_C588]);
        if (unit_list[battle_units[g_C588].unit_idx].unit_type == spell_data[43].f_20.w) {
            attacker_floating_island = 1;
            battle_units[g_C588].status = 3;
        }
        battle_units[g_C588].figure_pictures_idx = FUN_F2D72(unit_list[units[i]].unit_type, i);
        battle_units[g_C588].owner = g_C586;
        if (battle_units[g_C588].owner != human_player) {
            unit_list[battle_units[g_C588].unit_idx].order = 0;
            unit_list[battle_units[g_C588].unit_idx].road_turns_left = -1;
        }
        g_C588++;
    }
    if (g_C586 != human_player)
        g_C43E = g_C586;
    n = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == g_C480 && unit_list[i].y == g_C47E && unit_list[i].plane == g_C47C
            && unit_list[i].owner == g_C584) {
            if (unit_list[i].owner != human_player)
                unit_list[i].order = 0;
            FUN_8EAB9(i, &battle_units[g_C588]);
            if (unit_list[battle_units[g_C588].unit_idx].unit_type == spell_data[43].f_20.w) {
                defender_floating_island = 1;
                battle_units[g_C588].status = 3;
            }
            battle_units[g_C588].figure_pictures_idx = FUN_F2D72(unit_list[i].unit_type, g_C588);
            battle_units[g_C588].owner = g_C584;
            n++;
            g_C588++;
        }
    }
    if (g_C584 == -1)
        g_C584 = 6;
    if (g_C586 == -1)
        g_C586 = 6;
    if (g_C584 != human_player)
        g_C43E = g_C584;
    if (g_C43E == -1)
        g_C43E = 6;
    if (g_C586 == human_player) {
        g_C436 = g_C586;
        g_C434 = g_C584;
    } else {
        g_C436 = g_C584;
        g_C434 = g_C586;
    }
    for (i = 0; i < g_C588; i++) {
        battle_units[i].x = 0;
        battle_units[i].y = 0;
        battle_units[i].facing_x = 0;
        battle_units[i].facing_y = 0;
        battle_units[i].move_step = 0;
        battle_units[i].enchantment_outline = 0;
        battle_units[i].figures_hit = 0;
        battle_units[i].moving = 0;
        battle_units[i].action = 0;
        battle_units[i].hit_severity = 0;
        battle_units[i].f_5A = 0;
        battle_units[i].always_animated = 0;
        battle_units[i].melee_animation = 0;
        battle_units[i].picture_effect = 0;
        battle_units[i].f_62 = 0;
        if (combat_target_type == 1 && unit_types[unit_list[battle_units[i].unit_idx].unit_type].transport_capacity > 0
            && (battle_units[i].movement_flags & 2) && (battle_units[i].movement_flags & 8) == 0)
            battle_units[i].status = 3;
    }
    FUN_87823(g_C586);
    FUN_87823(g_C584);
    if (wizard_records[g_C586].casting_spell == 0xD6)
        wizard_records[g_C586].combat_skill_left = 0;
    else
        wizard_records[g_C586].combat_skill_left = wizard_records[g_C586].skill;
    if (g_C584 != 6) {
        if (wizard_records[g_C584].casting_spell == 0xD6)
            wizard_records[g_C584].combat_skill_left = 0;
        else
            wizard_records[g_C584].combat_skill_left = wizard_records[g_C584].skill;
    } else
        wizard_records[g_C584].combat_skill_left = 0;
    return n;
}
int far FUN_762FB(int battle_unit_idx)
{
    int r = 0;

    if (battle_units[battle_unit_idx].movement_flags & 8) r = 1;
    if (battle_units[battle_unit_idx].combat_spells & 0x1000) r = 0;
    if (battle_units[battle_unit_idx].combat_spells & 0x40) r = 0;
    return r;
}
int far FUN_76350(int battle_unit_idx, int unused_arg)
{
    unsigned long f;
    int r = 0;

    f = battle_units[battle_unit_idx].combat_enchantments | unit_list[battle_units[battle_unit_idx].unit_idx].enchantments
        | battle_units[battle_unit_idx].item_enchantments;
    if (f & 0x10000L) r = 1;
    if (f & 0x20000L) r = 1;
    if (unit_types[unit_list[battle_units[battle_unit_idx].unit_idx].unit_type].movement_flags & 8) r = 1;
    if (battle_units[battle_unit_idx].movement_flags & 8) r = 1;
    if (battle_units[battle_unit_idx].combat_spells & 0x1000) r = 0;
    if (battle_units[battle_unit_idx].combat_spells & 0x40) r = 0;
    return r;
}
int far FUN_7645F(int attacker_idx, int defender_idx)
{
    int attacker_flying, defender_flying;
    int result = 0;

    attacker_flying = FUN_76350(attacker_idx, 1);
    defender_flying = FUN_76350(defender_idx, 1);
    if (attacker_flying == 1)
        result = 1;
    else if (defender_flying == 1) {
        if (battle_units[attacker_idx].ranged_attack_type > 0)
            result = 1;
        else
            result = 0;
    } else
        result = 1;
    return result;
}
int far FUN_764C5(int arg)
{
    int result;

    if (sound_effects == 1)
        FUN_2467B(g_C41A);
    FUN_07CC2(world_data_space);
    result = FUN_9EC30(arg);
    FUN_07CF0(world_data_space);
    return result;
}
void far FUN_76505(void)
{
    g_C432 = 0;
    FUN_7A80A(human_player);
    FUN_6D3EE();
}
void far FUN_7651F(int count, int *ids)
{
    int j, found, n;
    char buf[6];
    int len;
    int list[9][2];
    int i;

    if (count > 0) {
        for (i = 0; i < 9; i++)
            list[i][1] = 0;
        n = 0;
        for (i = 0; i < count; i++) {
            found = 0;
            for (j = 0; j < n; j++) {
                if (list[j][0] == ids[i]) {
                    list[j][1] = list[j][1] + 1;
                    found = 1;
                }
            }
            if (found == 0) {
                list[n][0] = ids[i];
                list[n][1] = list[n][1] + 1;
                n++;
            }
        }
        strcpy(message_buffer, "While fleeing you lost: ");
        found = 0;
        for (i = 0; i < n; i++) {
            FUN_62B5C(&found, n, message_buffer);
            itoa(list[i][1], buf, 10);
            strcat(message_buffer, buf);
            strcat(message_buffer, " ");
            strcat(message_buffer, unit_types[list[i][0]].name);
            if (list[i][1] == 1) {
                if (list[i][0] == 8 || list[i][0] == 0x1B)
                    continue;
                len = strlen(message_buffer) - 1;
                if (message_buffer[len] == 's')
                    message_buffer[len] = 0;
            }
        }
        strcat(message_buffer, ".");
    } else
        strcpy(message_buffer, "");
}





