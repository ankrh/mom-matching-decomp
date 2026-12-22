/* FUN_9EAAF: rates the owner's Battle_Unit_Rating strength against everyone else's over active battle_units
   records (0 = far weaker ... 5 = far stronger; 0 if the owner has none, 5 if no one else does).
   FUN_9EC30: returns FUN_08283 of the unit_types f_22 / 16 of a battle_units record's unit_list type
   ("soundfx" entry 0x6A if 0, "newsound" entry 0 if 13, else "soundfx" entry of that value).
   FUN_9ECB2: returns FUN_08283 of the unit_types f_22 & 0xF of a battle_units record's unit_list type
   ("soundfx" entry 0x6A if 8, else "cmbtsnd" entry of that value).
   FUN_9ED16: if sound_effects is 1, sets spell_sound to FUN_08283 of "SOUNDFX" (spell_data field 0x1E >= 0)
   or "NEWSOUND" (abs of it) between Mark_Space/Undo_Space_To_Mark; else sets spell_sound to -1.
   FUN_9EDAA: if combat_map field 0x1578 > 0, the unit's field 0x16 bits 8/0x10/0x80 are clear,
   Battle_Unit_Within_City_Walls is false and fields 0x48/0x4A are 5-8/10-13, calls FUN_87036(0x60) and Apply_Battle_Unit_Damage.
   FUN_9EE85: sets a battle_units record's field 0x58 to (value + f_0D / 2) / (f_0D * 2) (3 if f_0D
   is 0, at most 5, at least 1 if value > 0) and field 0x4E to value / f_10 rounded up (at most
   f_0D, 0 if value <= 0), filling figure_hit_frames[20] with FUN_0FFA8(4) - 1.
   FUN_9F3E7: settles city combat_target_idx's capture by the units' owner: the old owner loses the city's
   f_13 from wizard_records f_24 and FUN_9DF98 from f_356; unless city_razed (city f_14 0, "Do you wish to completely destroy this city?" refused
   or FUN_9F89B) the new owner gains f_13 - 2, else loses f_13 and gains the buildings' f_2C / 10
   via Add_Gold; loads battle_units with owner 5's units if unit_types f_1E bit 1, then sets population_killed-combat_report_heading.
   FUN_9F7B8: if FUN_9EAAF of the owner is 0, returns 1 if any of the owner's battle_units records with
   field 0x34 0 or 3 has unit_list f_06 > -1, or all of them have field 0x1C bit 0x20 or f_14 > 0.
   FUN_9F89B: returns 1 if FUN_0FFA8(100) <= a chance for the wizard against a city_list record
   (0 if field 0x12 is 5): +25/+10/-200 by wizard_records f_18 (f_18 4: +25 or -200 by its byte 0x1A0 +
   field 0x12), +10 if fewer than 3 active battle_units records, +ours*50/theirs - 50 over unit_list
   records on the same square_landmass square type (-200 if theirs is 0), at least 10 if f_18 is 3.
   FUN_9FACE: shows a yes/no box with the message (message_box_text), loading its "RESOURCE"/"compix" images,
   and loops FUN_9FCBF until a key: returns 1 for the confirm_yes_button button, 0 for the other or escape.
   FUN_9FCBF: with Set_Window limited to rows message_box_y + Get_Wrapped_Text_Height(0xA6, message_box_text) + 12, draws
   confirm_box_picture/confirm_box_bottom_picture at (message_box_x, message_box_y), then draws message_box_text three times with FUN_0E3D1 at
   offsets 9-10 from (message_box_x, message_box_y), with message_shadow_colors/message_text_colors colours.
   Block_Moves_Through_City_Walls: makes the city walls impassable in combat_move_costs for a battle unit (the squares
   outside them if it is within them, else the wall squares) unless it flies, teleports, merges or
   is non corporeal; Flying Fortress walls the whole block.
   Block_Ring_Around_City_Walls: makes impassable the ring of squares round the city walls' block (rows 9 and 14,
   columns 4 and 9).
   Clear_Figures_Hit: clears a battle unit's figures_hit and hit_severity.
   Battle_Unit_Within_City_Walls: returns 1 if a battle unit stands within the city walls' block (columns 5-8, rows 10-13).
   Square_Has_Standing_City_Wall: returns 1 if combat square (x, y) holds a standing section of the city walls.
   Battle_Unit_Is_Combat_Summon: returns 1 if a battle unit is a combat summon (an elemental, a phantom or a Demon).
   Calculate_Battle_Unit_Movement: returns a battle unit's movement for its combat turn in half moves: its type's and its
   items', changed by Wind Mastery, Flight, Chaos Channels, Endurance and Haste; 0 while webbed. */
#include "MOM.H"

/* Returns the Range (ranged attack strength) of the player's last battle unit still in the combat
   that has a ranged attack, or 0 if none has. */
int far Last_Ranged_Battle_Unit_Range(int player)
{
    int i;
    int range;

    range = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0 && battle_units[i].owner == player && Battle_Unit_Has_Ranged_Attack(i)) {
            range = battle_units[i].range;
        }
    }
    return range;
}
/* Makes the city walls impassable in combat_move_costs for a battle unit: always the standing corner
   sections, and square (6, 11) unless structure is 2 (a city without fortress); unless the unit flies,
   teleports, merges or is non corporeal, the ring outside the standing walls if it is within them,
   else the wall squares (under Flying Fortress the whole ring or block, gate too). */
void far Block_Moves_Through_City_Walls(int unit)
{
    int col;
    int row;

    if (combat_map->city_walls == 1) {
        if (combat_map->wall_sections[0][0] == 1) {
            combat_move_costs[10 * 21 + 5] = 0xFF;
        }
        if (combat_map->wall_sections[0][3] == 1) {
            combat_move_costs[10 * 21 + 8] = 0xFF;
        }
        if (combat_map->wall_sections[3][0] == 1) {
            combat_move_costs[13 * 21 + 5] = 0xFF;
        }
        if (combat_map->wall_sections[3][3] == 1) {
            combat_move_costs[13 * 21 + 8] = 0xFF;
        }
    }
    if (combat_map->structure != 2) {
        combat_move_costs[11 * 21 + 6] = 0xFF;
    }
    if ((battle_units[unit].movement_flags & 8) == 0 && (battle_units[unit].movement_flags & 0x10) == 0
        && (battle_units[unit].movement_flags & 0x80) == 0 && (battle_units[unit].abilities & 0x800) == 0
        && (combat_map->city_walls == 1 || combat_map->city_enchantments[8] != 0)) {
        /* the walls stand on columns 5-8 of rows 10-13; (8, 12) is the gate */
        if (Battle_Unit_Within_City_Walls(unit)) {
            for (col = 0; col < 4; col++) {
                for (row = 0; row < 4; row++) {
                    if (col == 3 && row == 2 && combat_map->city_enchantments[8] == 0) {
                        continue;
                    }
                    if (combat_map->wall_sections[row][col] == 1 || combat_map->city_enchantments[8] > 0) {
                        if (col == 0) {
                            combat_move_costs[(row + 10) * 21 + 4] = 0xFF;
                            if (row == 0) {
                                combat_move_costs[9 * 21 + 4] = 0xFF;
                            }
                            if (row == 3) {
                                combat_move_costs[14 * 21 + 4] = 0xFF;
                            }
                        }
                        if (row == 0) {
                            combat_move_costs[9 * 21 + 5 + col] = 0xFF;
                        }
                        if (col == 3) {
                            combat_move_costs[(row + 10) * 21 + 9] = 0xFF;
                            if (row == 0) {
                                combat_move_costs[9 * 21 + 9] = 0xFF;
                            }
                            if (row == 3) {
                                combat_move_costs[14 * 21 + 9] = 0xFF;
                            }
                        }
                        if (row == 3) {
                            combat_move_costs[14 * 21 + 5 + col] = 0xFF;
                        }
                    }
                }
            }
        } else {
            for (col = 0; col < 4; col++) {
                for (row = 0; row < 4; row++) {
                    if (col == 3 && row == 2 && combat_map->city_enchantments[8] == 0) {
                        continue;
                    }
                    if (combat_map->wall_sections[row][col] == 1 || combat_map->city_enchantments[8] > 0) {
                        combat_move_costs[(row + 10) * 21 + col + 5] = 0xFF;
                    }
                }
            }
        }
    }
    /* "abilities & 0" is never true: this Flying Fortress block is dead code in the original */
    if ((battle_units[unit].abilities & 0) && combat_map->city_enchantments[8] != 0
        && (battle_units[unit].movement_flags & 8) == 0 && (battle_units[unit].movement_flags & 0x10) == 0
        && !Battle_Unit_Within_City_Walls(unit)) {
        for (col = 0; col < 4; col++) {
            for (row = 0; row < 4; row++) {
                combat_move_costs[(row + 10) * 21 + col + 5] = 0xFF;
            }
        }
    }
}
/* Makes impassable in combat_move_costs the ring of squares round the city walls' block (rows 9
   and 14, columns 4 and 9), keeping a unit within them from leaving. */
void far Block_Ring_Around_City_Walls(void)
{
    int col;
    int row;

    for (col = 0; col < 4; col++) {
        for (row = 0; row < 4; row++) {
            if (col == 0) {
                combat_move_costs[(row + 10) * 21 + 4] = 0xFF;
                if (row == 0) {
                    combat_move_costs[9 * 21 + 4] = 0xFF;
                }
                if (row == 3) {
                    combat_move_costs[14 * 21 + 4] = 0xFF;
                }
            }
            if (row == 0) {
                combat_move_costs[9 * 21 + 5 + col] = 0xFF;
            }
            if (col == 3) {
                combat_move_costs[(row + 10) * 21 + 9] = 0xFF;
                if (row == 0) {
                    combat_move_costs[9 * 21 + 9] = 0xFF;
                }
                if (row == 3) {
                    combat_move_costs[14 * 21 + 9] = 0xFF;
                }
            }
            if (row == 3) {
                combat_move_costs[14 * 21 + 5 + col] = 0xFF;
            }
        }
    }
}
/* Returns the combat terrain of map square (x, y) on a plane, as combat_terrain holds it: 6 water,
   1 a city in strategic combat, 2 a Sorcery, 3 a Nature, 4 a Chaos node, else 0. For a city it also
   gives the defender True Light under Heavenly Light and Darkness under Cloud of Shadow. */
int far Get_Combat_Terrain(int x, int y, int plane, int strategic)
{
    int terrain;
    unsigned tile;

    terrain = 0;
    if (Square_Is_Sailable(x, y, plane)) {
        terrain = 6;
    }
    if (combat_target_type == 1) {
        /* the casts: city_spells is unsigned, the test a signed byte's */
        if ((signed char)city_list[combat_target_idx].city_spells[0x15] > 0) {  /* Heavenly Light */
            combat_wide_enchantments[1] = 2;
        }
        if ((signed char)city_list[combat_target_idx].city_spells[6] > 0) {  /* Cloud of Shadow */
            combat_wide_enchantments[3] = 2;
        }
        if (strategic == 1) {
            terrain = 1;
        }
    }
    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA8) {  /* Sorcery node */
        terrain = 2;
    }
    if (tile == 0xA9) {  /* Nature node */
        terrain = 3;
    }
    if (tile == 0xAA) {  /* Chaos node */
        terrain = 4;
    }
    return terrain;
}
/* On water, unless one of the player's battle units has Wind Walking or is a Floating Island, leaves
   out of the combat (status 3) the player's units that neither sail, fly nor swim, as they stay
   aboard ship; returns how many it left out. */
int far Keep_Units_Aboard_Ships(int player)
{
    int i;
    int count;

    count = 0;
    if (Square_Is_Sailable(combat_x, combat_y, combat_plane) == 1) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player) {
                if ((battle_units[i].abilities & 0x1000)  /* Wind Walking, its type's or cast */
                    || (unit_list[battle_units[i].unit_idx].enchantments & 0x10000L)
                    || unit_list[battle_units[i].unit_idx].unit_type == spell_data[43].f_20.w) {  /* Floating Island */
                    return 0;
                }
            }
        }
        /* movement flags 8 fly, 4 swim */
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player && battle_units[i].transport_capacity == 0
                && (battle_units[i].movement_flags & 8) == 0 && (battle_units[i].movement_flags & 4) == 0) {
                battle_units[i].status = 3;
                count++;
            }
        }
    }
    return count;
}
int far FUN_9EAAF(int owner)
{
    int i;
    int ours;
    int theirs;
    int result;
    int strength;
    int ours_sum;
    int theirs_sum;

    ours = 0;
    theirs = 0;
    ours_sum = 0;
    theirs_sum = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status != 0) {
            continue;
        }
        if (combat_turn >= 2 && battle_units[i].target_idx == -1 && battle_units[i].owner != 0) {
            continue;
        }
        strength = Battle_Unit_Rating(i);
        if (battle_units[i].owner == owner) {
            ours += strength;
            ours_sum += battle_units[i].melee + battle_units[i].range;
        } else {
            theirs += strength;
            theirs_sum += battle_units[i].melee + battle_units[i].range;
        }
    }
    if (ours == 0 || ours_sum == 0) {
        return 0;
    }
    if (theirs == 0 || theirs_sum == 0) {
        return 5;
    }
    if (theirs / ours > 3) {
        result = 0;
    } else if (theirs / ours > 2) {
        result = 1;
    } else if (theirs * 2 >= ours * 3) {
        result = 2;
    } else if (ours / theirs > 3) {
        result = 5;
    } else if (ours / theirs > 2) {
        result = 4;
    } else {
        result = 3;
    }
    return result;
}
int far FUN_9EC30(int unit)
{
    int result;

    result = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].sounds / 16;
    if (result == 0) {
        result = FUN_08283("soundfx", 0x6A, world_data_space);
    } else if (result == 13) {
        result = FUN_08283("newsound", 0, world_data_space);
    } else {
        result = FUN_08283("soundfx", result, world_data_space);
    }
    return result;
}
int far FUN_9ECB2(int unit)
{
    int result;

    result = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].sounds & 0xF;
    if (result == 8) {
        result = FUN_08283("soundfx", 0x6A, world_data_space);
    } else {
        result = FUN_08283("cmbtsnd", result, world_data_space);
    }
    return result;
}
void far FUN_9ED16(int wizard)
{
    if (sound_effects == 1) {
        FUN_2467B(silent_sound);
        Mark_Space(world_data_space);
        if (spell_data[wizard].sound > -1) {
            spell_sound = FUN_08283("SOUNDFX", spell_data[wizard].sound, world_data_space);
        } else {
            spell_sound = FUN_08283("NEWSOUND", abs(spell_data[wizard].sound), world_data_space);
        }
        Undo_Space_To_Mark(world_data_space);
    } else {
        spell_sound = -1;
    }
}
void far FUN_9EDAA(int unit)
{
    int buf[3];

    if (combat_map->wall_of_fire > 0 && (battle_units[unit].movement_flags & 8) == 0
        && (battle_units[unit].movement_flags & 0x10) == 0 && (battle_units[unit].movement_flags & 0x80) == 0
        && !Battle_Unit_Within_City_Walls(unit)
        && battle_units[unit].facing_x >= 5 && battle_units[unit].facing_x <= 8
        && battle_units[unit].facing_y >= 10 && battle_units[unit].facing_y <= 13) {
        FUN_87036(0x60, unit, buf, 0);
        Apply_Battle_Unit_Damage(unit, buf);
    }
}
void far FUN_9EE85(int unit, int value)
{
    int rate;
    int count;
    int i;

    count = 0;
    if (battle_units[unit].figures == 0) {
        rate = 3;
    } else {
        rate = (value + battle_units[unit].figures / 2) / (battle_units[unit].figures * 2);
    }
    if (rate > 5) {
        rate = 5;
    }
    if (value > 0 && rate == 0) {
        rate = 1;
    }
    if (value > 0) {
        count = (value + battle_units[unit].hit_points - 1) / battle_units[unit].hit_points;
        if (battle_units[unit].figures < count) {
            count = battle_units[unit].figures;
        }
    }
    for (i = 0; i < 20; i++) {
        figure_hit_frames[i] = FUN_0FFA8(4) - 1;
    }
    battle_units[unit].figures_hit = count;
    battle_units[unit].hit_severity = rate;
}
/* Clears a battle unit's figures hit and hit severity once its damage has been shown (FUN_9EE85 sets them). */
void far Clear_Figures_Hit(int unit)
{
    battle_units[unit].figures_hit = 0;
    battle_units[unit].hit_severity = 0;
}
/* Returns 1 if a battle unit stands within the city walls' block (columns 5-8, rows 10-13), else 0. */
int far Battle_Unit_Within_City_Walls(int unit)
{
    if (battle_units[unit].x >= 5 && battle_units[unit].y >= 10
        && battle_units[unit].x <= 8 && battle_units[unit].y <= 13) {
        return 1;
    } else {
        return 0;
    }
}
/* Returns 1 if the city walls stand and combat square (x, y) is one of their sections, still standing
   (the block's ring, not its inner 2x2), else 0. */
int far Square_Has_Standing_City_Wall(int x, int y)
{
    int result;

    result = 0;
    if (combat_map->city_walls == 1 && x >= 5 && x <= 8 && y >= 10 && y <= 13
        && !((x == 6 || x == 7) && (y == 11 || y == 12))
        && combat_map->wall_sections[y - 10][x - 5] == 1) {
        result = 1;
    }
    return result;
}
/* Returns 1 if a battle unit is a combat summon, gone when killed: the unit of Fire Elemental,
   Earth Elemental, Phantom Beast, Phantom Warriors or Air Elemental, or a Demon (0xA9); else 0. */
int far Battle_Unit_Is_Combat_Summon(int unit)
{
    int unit_type;

    unit_type = unit_list[battle_units[unit].unit_idx].unit_type;
    if (spell_data[90].f_20.w == unit_type) {
        return 1;
    }
    if (spell_data[30].f_20.w == unit_type) {
        return 1;
    }
    if (spell_data[60].f_20.w == unit_type) {
        return 1;
    }
    if (spell_data[45].f_20.w == unit_type) {
        return 1;
    }
    if (spell_data[66].f_20.w == unit_type) {
        return 1;
    }
    if (unit_type == 0xA9) {
        return 1;
    }
    return 0;
}
/* Returns a battle unit's movement for its combat turn in half moves: its type's and its items',
   changed by Wind Mastery, Flight, Chaos Channels and Endurance much as Calculate_Unit_Movement does
   (but in another order), doubled under Haste (combat_spells 0x800); 0 while it is caught in a Web. */
int far Calculate_Battle_Unit_Movement(int unit)
{
    int item_endurance;  /* never set to 0 first, unlike in Calculate_Unit_Movement: a quirk of the original */
    int i;
    int item_movement;
    int wind_mastery;
    int *items;
    long enchantments;
    int movement;

    if (battle_units[unit].web_hit_points > 0) {
        return 0;
    }
    enchantments = unit_list[battle_units[unit].unit_idx].enchantments | battle_units[unit].combat_enchantments | battle_units[unit].item_enchantments;
    item_movement = 0;
    if (unit_list[battle_units[unit].unit_idx].hero_idx > -1) {
        items = wizard_records[battle_units[unit].owner].heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items;
        for (i = 0; i < 3; i++) {
            if (items[i] > -1) {
                if ((long)(item_list[items[i]].powers & 0x2000) > 0) {
                    item_endurance = 1;
                }
                item_movement += item_list[items[i]].movement;
            }
        }
    }
    movement = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].movement;
    movement += item_movement;
    /* a ship gains half again for each wizard's Wind Mastery that is its owner's, loses half for another's */
    if (unit_types[unit_list[battle_units[unit].unit_idx].unit_type].transport_capacity > 0) {
        wind_mastery = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[4] > 0) {
                if (battle_units[unit].owner == i) {
                    wind_mastery++;
                } else {
                    wind_mastery--;
                }
            }
        }
        if (wind_mastery > 0) {
            movement = movement * 3 / 2;
        }
        if (wind_mastery < 0) {
            movement = movement / 2;
        }
    }
    if (movement < 6 && (enchantments & 0x20000L)) {  /* Flight */
        movement = 6;
    }
    if (movement < 4 && (unit_list[battle_units[unit].unit_idx].mutations & 8)) {  /* Chaos Channels wings */
        movement = 4;
    }
    if ((enchantments & 0x2000) > 0 || item_endurance == 1) {  /* Endurance */
        movement += 2;
    }
    if (battle_units[unit].combat_spells & 0x800) {
        movement *= 2;
    }
    return movement;
}
void far FUN_9F3E7(int count, int *units)
{
    int defender;
    int i;
    int attacker;

    FUN_6A2A4();
    Set_Draw_To_Back_Page();
    FUN_44927();
    Save_Back_Page_To_Page_2();
    attacker = unit_list[units[0]].owner;
    defender = city_list[combat_target_idx].owner;
    g_C926 = 0;
    if (defender < num_players) {
        wizard_records[defender].fame -= city_list[combat_target_idx].size;
        if (defender == 0) {
            g_C926 -= city_list[combat_target_idx].size;
        }
        if (wizard_records[defender].fame < 0) {
            wizard_records[defender].fame = 0;
        }
    }
    if (city_list[combat_target_idx].population == 0) {
        city_razed = 1;
    } else {
        city_razed = 0;
        if (attacker == 0) {
            if (raze_city == 1) {
                i = FUN_9FACE("Do you wish to completely destroy this city?");
                if (i == 0) {
                    city_razed = 1;
                }
            }
        } else if (attacker < num_players) {
            city_razed = FUN_9F89B(attacker, combat_target_idx);
        }
    }
    if (city_razed == 0) {
        gold_looted = city_list[combat_target_idx].size - 2;
        if (gold_looted < 0) {
            gold_looted = 0;
        }
        wizard_records[attacker].fame = wizard_records[attacker].fame + gold_looted;
        if (attacker == 0) {
            g_C926 += gold_looted;
        }
        gold_looted = 0;
        gold_looted = FUN_9DF98(combat_target_idx);
        if (attacker < num_players) {
            Add_Gold(attacker, gold_looted);
        }
        if (defender < num_players) {
            wizard_records[defender].gold -= gold_looted;
            if (wizard_records[defender].gold < 0) {
                wizard_records[defender].gold = 0;
            }
        }
    } else {
        gold_looted = city_list[combat_target_idx].size;
        if (attacker == 0) {
            g_C926 -= gold_looted;
        }
        if (attacker < num_players) {
            wizard_records[attacker].fame -= gold_looted;
            if (wizard_records[attacker].fame < 0) {
                wizard_records[attacker].fame = 0;
            }
        }
        gold_looted = FUN_9DF98(combat_target_idx);
        if (defender < num_players) {
            wizard_records[defender].gold -= gold_looted;
            if (wizard_records[defender].gold < 0) {
                wizard_records[defender].gold = 0;
            }
        }
        for (i = 3; i < 0x24; i++) {
            if (city_list[combat_target_idx].buildings[i] > -1) {
                gold_looted += building_data[i].cost / 10;
            }
        }
        if (attacker < num_players) {
            Add_Gold(attacker, gold_looted);
        }
    }
    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(FUN_07D1E(screen_space, 0x3F));
    if (unit_list[units[0]].owner == 5 && (unit_types[unit_list[units[0]].unit_type].abilities & 1)) {
        for (i = 0; i < count; i++) {
            battle_units[i].owner = 5;
            battle_units[i].status = 0;
            battle_units[i].unit_idx = units[i];
        }
        num_battle_units = count;
        active_battle_unit = FUN_9E087();
        for (i = 0; i < count; i++) {
            Remove_Unit(units[i], 0);
        }
    }
    population_killed = 0;
    if (attacker == 0) {
        combat_report_heading = 1;
    }
    if (defender == 0) {
        combat_report_heading = 12;
    }
    population_killed = 0;
    num_destroyed_buildings = 0;
    if (attacker == 0 || defender == 0) {
        FUN_9D71C();
    }
}
int far FUN_9F7B8(int owner)
{
    int rating;
    int equipped;
    int ready;
    int count;
    int i;

    equipped = 0;
    ready = 0;
    count = 0;
    rating = FUN_9EAAF(owner);
    if (rating == 0) {
        for (i = 0; i < num_battle_units; i++) {
            if ((battle_units[i].status == 0 || battle_units[i].status == 3) && battle_units[i].owner == owner) {
                count++;
                if (unit_list[battle_units[i].unit_idx].hero_idx > -1) {
                    equipped++;
                }
                if ((battle_units[i].abilities & 0x20) || battle_units[i].construction > 0) {
                    ready++;
                }
            }
        }
        if (equipped > 0 || count == ready) {
            return 1;
        }
    }
    return 0;
}
int far FUN_9F89B(int wizard, int city)
{
    int i;
    int count;
    int terrain;
    int ours;
    int theirs;
    int chance;

    chance = 0;
    if (city_list[city].owner == 5) {
        return 0;
    }
    switch (wizard_records[wizard].personality) {
    case 0:
        chance += 25;
        break;
    case 1:
        chance += 10;
        break;
    case 2:
        if (0) {
            chance += 0;
        }
    case 3:
        break;
    case 4:
        if (wizard_records[wizard].hidden_relations[city_list[city].owner]) {
            chance += 25;
        } else {
            chance -= 200;
        }
        break;
    case 5:
        chance -= 200;
        break;
    }
    count = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0) {
            count++;
        }
    }
    if (count < 3) {
        chance += 10;
    }
    terrain = square_landmass[city_list[city].plane][city_list[city].y][city_list[city].x];
    ours = 0;
    theirs = 0;
    for (i = 0; i < unit_count; i++) {
        if (square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == terrain) {
            if (unit_list[i].owner == wizard) {
                ours++;
            } else if (unit_list[i].owner == city_list[city].owner) {
                theirs++;
            }
        }
    }
    if (theirs == 0) {
        chance -= 200;
    } else {
        chance += ours * 50 / theirs - 50;
    }
    if (wizard_records[wizard].personality == 3 && chance < 10) {
        chance = 10;
    }
    if (FUN_0FFA8(100) <= chance) {
        return 1;
    } else {
        return 0;
    }
}
int far FUN_9FACE(char *msg)
{
    int height;
    int key;
    int yes;
    int no;
    int background;
    int box;
    int result;
    register int width;
    register int done;

    Save_Text_Background_Colors();
    Set_Font_Colors(0, message_text_colors);
    FUN_D20A6();
    confirm_box_picture = FUN_08266("RESOURCE", 0, screen_space);
    confirm_box_bottom_picture = FUN_08283("RESOURCE", 1, screen_space);
    confirm_yes_button = FUN_08283("compix", 0x51, screen_space);
    confirm_no_button = FUN_08283("compix", 0x52, screen_space);
    Copy_Shown_Page_To_Back_Page();
    message_box_text = msg;
    Set_Font(4, 4, 15);
    width = ((int (far *)(int, char *))Get_Wrapped_Text_Height)(0xA6, msg);
    height = width + 0x22;
    message_box_x = confirm_box_x_offset + 0x44;
    message_box_y = (200 - height) / 2 + confirm_box_y_offset;
    Clear_Controls();
    yes = FUN_1DB79(message_box_x + 0x65, message_box_y + width + 15, "", confirm_yes_button, "N", -1);
    no = FUN_1DB79(message_box_x + 0x12, message_box_y + width + 15, "", confirm_no_button, "R", -1);
    box = Add_Click_Area(message_box_x, message_box_y, message_box_x + 0xB9, message_box_y + 0x3F, "", -1);
    background = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
    Set_Redraw_Routine(FUN_9FCBF, 1);
    done = 0;
    while (done == 0) {
        key = abs(FUN_1FC38());
        if (key == -1 || key == no) {
            done = 1;
            result = 0;
        }
        if (key == yes) {
            done = 1;
            result = 1;
        }
        FUN_9FCBF();
        FUN_06DC3();
    }
    Disable_Redraw_Routine();
    Clear_Controls();
    Restore_Text_Background_Colors();
    Reset_Window();
    FUN_D20F0();
    return result;
}
void far FUN_9FCBF(void)
{
    int width;

    Set_Font(4, 4, 15);
    width = ((int (far *)(int, char *))Get_Wrapped_Text_Height)(0xA6, message_box_text);
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, 0x13F, message_box_y + width + 12);
    FUN_13A01(message_box_x, message_box_y, confirm_box_picture);
    Reset_Window();
    FUN_13913(message_box_x, message_box_y + width + 10, confirm_box_bottom_picture);
    Set_Font_Colors(4, message_shadow_colors);
    Set_Font(4, 15, 15);
    FUN_0E3D1(message_box_x + 10, message_box_y + 10, 0xA6, message_box_text, 0);
    FUN_0E3D1(message_box_x + 9, message_box_y + 10, 0xA6, message_box_text, 0);
    Set_Text_Background_Color(0x12);
    Set_Font_Colors(4, message_text_colors);
    Set_Font(4, 4, 15);
    FUN_0E3D1(message_box_x + 9, message_box_y + 9, 0xA6, message_box_text, 0);
}

