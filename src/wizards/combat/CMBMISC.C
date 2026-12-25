/*
 * Combat odds and ends: city walls, the Wall of Fire, a unit's movement, the odds of a side, hit
 * animations and sounds; and taking or razing a city.
 */
#include "GLOBALS.H"

/* Returns the Range (ranged attack strength) of the player's last battle unit still in the combat
   that has a ranged attack, or 0 if none has.
   Changed in CP 1.60 (W163AI): each ranged unit adds the square of its Range times its figures,
   halved, where its patch text says Range times figures, halved. */
int far Last_Ranged_Battle_Unit_Range(int player)
{
    int i;
    int range;

    range = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == player
            && Battle_Unit_Has_Ranged_Attack(i)) {
            /* BUG: the computer in combat weighs a side's ranged attacks by the Range of its last
               ranged unit alone, however many it has. range is set to each ranged unit's Range in
               turn where += was meant, and AI_Set_Battle_Unit_Orders and AI_Take_Combat_Turn add it
               to the side's firepower. Fixed in CP 1.60 (IW091). */
            range = battle_units[i].range;
        }
    }
    return range;
}

/* Makes the city walls impassable in combat_move_costs for a battle unit about to move: always the
   standing corner sections, and square (6, 11) unless structure is 2 (a city without fortress); unless
   the unit flies, teleports, merges or is non corporeal, also the ring outside the standing walls if it
   is within them, else the standing wall squares (under Flying Fortress the whole ring or block, the
   gate too). */
void far Block_Moves_Through_City_Walls(int unit)
{
    int col;
    int row;

    if (combat_map->city_walls == 1) {
        if (combat_map->wall_sections[0][0] == WALL_SECTION_STANDING) {
            combat_move_costs[CITY_MIN_Y * COMBAT_MAP_WIDTH + CITY_MIN_X] = COST_IMPASSABLE;
        }
        if (combat_map->wall_sections[0][CITY_SQUARES - 1] == WALL_SECTION_STANDING) {
            combat_move_costs[CITY_MIN_Y * COMBAT_MAP_WIDTH + CITY_MAX_X] = COST_IMPASSABLE;
        }
        if (combat_map->wall_sections[CITY_SQUARES - 1][0] == WALL_SECTION_STANDING) {
            combat_move_costs[CITY_MAX_Y * COMBAT_MAP_WIDTH + CITY_MIN_X] = COST_IMPASSABLE;
        }
        if (combat_map->wall_sections[CITY_SQUARES - 1][CITY_SQUARES - 1] == WALL_SECTION_STANDING) {
            combat_move_costs[CITY_MAX_Y * COMBAT_MAP_WIDTH + CITY_MAX_X] = COST_IMPASSABLE;
        }
    }
    /* BUG: on open land a unit the computer moves never steps onto the middle square (6, 11),
       where nothing stands, nor reaches a unit standing there to attack it. Only a city
       without fortress is spared, not STRUCTURE_NONE, which Set_Combat_Move_Costs and
       Move_Battle_Unit leave passable. Fixed in CP 1.60 (W348FIX). */
    if (combat_map->structure != STRUCTURE_CITY) {
        combat_move_costs[STRUCTURE_Y * COMBAT_MAP_WIDTH + STRUCTURE_X] = COST_IMPASSABLE;
    }
    if ((battle_units[unit].movement_flags & ABILITY_FLYING) == 0
        && (battle_units[unit].movement_flags & ABILITY_TELEPORTING) == 0
        && (battle_units[unit].movement_flags & ABILITY_MERGING) == 0
        && (battle_units[unit].abilities & ABILITY_NON_CORPOREAL) == 0
        && (combat_map->city_walls == 1 || combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] != 0)) {
        /* the walls stand on columns 5-8 of rows 10-13; (8, 12) is the gate */
        if (Battle_Unit_Within_City_Walls(unit)) {
            for (col = 0; col < CITY_SQUARES; col++) {
                for (row = 0; row < CITY_SQUARES; row++) {
                    if (col == CITY_GATE_X - CITY_MIN_X && row == CITY_GATE_Y - CITY_MIN_Y
                        && combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] == 0) {
                        continue;
                    }
                    if (combat_map->wall_sections[row][col] == WALL_SECTION_STANDING
                        || combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] > 0) {
                        if (col == 0) {
                            combat_move_costs[(row + CITY_MIN_Y) * COMBAT_MAP_WIDTH + (CITY_MIN_X - 1)] =
                                COST_IMPASSABLE;
                            if (row == 0) {
                                combat_move_costs[(CITY_MIN_Y - 1) * COMBAT_MAP_WIDTH + (CITY_MIN_X - 1)] =
                                    COST_IMPASSABLE;
                            }
                            if (row == CITY_SQUARES - 1) {
                                combat_move_costs[(CITY_MAX_Y + 1) * COMBAT_MAP_WIDTH + (CITY_MIN_X - 1)] =
                                    COST_IMPASSABLE;
                            }
                        }
                        if (row == 0) {
                            combat_move_costs[(CITY_MIN_Y - 1) * COMBAT_MAP_WIDTH + CITY_MIN_X + col] = COST_IMPASSABLE;
                        }
                        if (col == CITY_SQUARES - 1) {
                            combat_move_costs[(row + CITY_MIN_Y) * COMBAT_MAP_WIDTH + (CITY_MAX_X + 1)] =
                                COST_IMPASSABLE;
                            if (row == 0) {
                                combat_move_costs[(CITY_MIN_Y - 1) * COMBAT_MAP_WIDTH + (CITY_MAX_X + 1)] =
                                    COST_IMPASSABLE;
                            }
                            if (row == CITY_SQUARES - 1) {
                                combat_move_costs[(CITY_MAX_Y + 1) * COMBAT_MAP_WIDTH + (CITY_MAX_X + 1)] =
                                    COST_IMPASSABLE;
                            }
                        }
                        if (row == CITY_SQUARES - 1) {
                            combat_move_costs[(CITY_MAX_Y + 1) * COMBAT_MAP_WIDTH + CITY_MIN_X + col] = COST_IMPASSABLE;
                        }
                    }
                }
            }
        } else {
            for (col = 0; col < CITY_SQUARES; col++) {
                for (row = 0; row < CITY_SQUARES; row++) {
                    if (col == CITY_GATE_X - CITY_MIN_X && row == CITY_GATE_Y - CITY_MIN_Y
                        && combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] == 0) {
                        continue;
                    }
                    if (combat_map->wall_sections[row][col] == WALL_SECTION_STANDING
                        || combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] > 0) {
                        combat_move_costs[(row + CITY_MIN_Y) * COMBAT_MAP_WIDTH + col + CITY_MIN_X] = COST_IMPASSABLE;
                    }
                }
            }
        }
    }
    /* BUG: a Merging or Non-Corporeal unit that neither flies nor teleports walks into a city
       under Flying Fortress from outside. The walls above let such a unit through, and the test
       abilities & 0 is never true, so this block, which would make the walls' squares impassable
       to it, never runs. Fixed in CP 1.60 (W501FIX). */
    if ((battle_units[unit].abilities & 0) && combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] != 0
        && (battle_units[unit].movement_flags & ABILITY_FLYING) == 0
        && (battle_units[unit].movement_flags & ABILITY_TELEPORTING) == 0
        && !Battle_Unit_Within_City_Walls(unit)) {
        for (col = 0; col < CITY_SQUARES; col++) {
            for (row = 0; row < CITY_SQUARES; row++) {
                combat_move_costs[(row + CITY_MIN_Y) * COMBAT_MAP_WIDTH + col + CITY_MIN_X] = COST_IMPASSABLE;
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

    for (col = 0; col < CITY_SQUARES; col++) {
        for (row = 0; row < CITY_SQUARES; row++) {
            if (col == 0) {
                combat_move_costs[(row + CITY_MIN_Y) * COMBAT_MAP_WIDTH + (CITY_MIN_X - 1)] = COST_IMPASSABLE;
                if (row == 0) {
                    combat_move_costs[(CITY_MIN_Y - 1) * COMBAT_MAP_WIDTH + (CITY_MIN_X - 1)] = COST_IMPASSABLE;
                }
                if (row == CITY_SQUARES - 1) {
                    combat_move_costs[(CITY_MAX_Y + 1) * COMBAT_MAP_WIDTH + (CITY_MIN_X - 1)] = COST_IMPASSABLE;
                }
            }
            if (row == 0) {
                combat_move_costs[(CITY_MIN_Y - 1) * COMBAT_MAP_WIDTH + CITY_MIN_X + col] = COST_IMPASSABLE;
            }
            if (col == CITY_SQUARES - 1) {
                combat_move_costs[(row + CITY_MIN_Y) * COMBAT_MAP_WIDTH + (CITY_MAX_X + 1)] = COST_IMPASSABLE;
                if (row == 0) {
                    combat_move_costs[(CITY_MIN_Y - 1) * COMBAT_MAP_WIDTH + (CITY_MAX_X + 1)] = COST_IMPASSABLE;
                }
                if (row == CITY_SQUARES - 1) {
                    combat_move_costs[(CITY_MAX_Y + 1) * COMBAT_MAP_WIDTH + (CITY_MAX_X + 1)] = COST_IMPASSABLE;
                }
            }
            if (row == CITY_SQUARES - 1) {
                combat_move_costs[(CITY_MAX_Y + 1) * COMBAT_MAP_WIDTH + CITY_MIN_X + col] = COST_IMPASSABLE;
            }
        }
    }
}

/* Returns the combat terrain of map square (x, y) on a plane, as combat_terrain holds it (a
   COMBAT_TERRAIN_ constant): a city counts only in strategic combat. For a city it also gives
   the defender True Light under Heavenly Light and Darkness under Cloud of Shadow. */
int far Get_Combat_Terrain(int x, int y, int plane, int strategic)
{
    int terrain;
    unsigned tile;

    terrain = COMBAT_TERRAIN_LAND;
    if (Square_Is_Sailable(x, y, plane)) {
        terrain = COMBAT_TERRAIN_WATER;
    }
    if (combat_target_type == COMBAT_TARGET_CITY) {
        /* the casts: city_spells is unsigned, the test a signed byte's */
        if (city_list[combat_target_idx].city_spells[CITY_SPELL_HEAVENLY_LIGHT] > 0) {
            combat_wide_enchantments[COMBAT_WIDE_TRUE_LIGHT + 1] = 2;
        }
        if (city_list[combat_target_idx].city_spells[CITY_SPELL_CLOUD_OF_SHADOW] > 0) {
            combat_wide_enchantments[COMBAT_WIDE_DARKNESS + 1] = 2;
        }
        if (strategic == 1) {
            terrain = COMBAT_TERRAIN_CITY;
        }
    }
    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_SORCERY_NODE) {
        terrain = COMBAT_TERRAIN_SORCERY_NODE;
    }
    if (tile == TERRAIN_NATURE_NODE) {
        terrain = COMBAT_TERRAIN_NATURE_NODE;
    }
    if (tile == TERRAIN_CHAOS_NODE) {
        terrain = COMBAT_TERRAIN_CHAOS_NODE;
    }
    return terrain;
}

/* On water, unless one of the player's battle units has Wind Walking or is a Floating Island, leaves
   out of the combat the player's units that are not ships and neither fly nor swim, as
   they stay aboard ship; returns how many it left out. */
int far Keep_Units_Aboard_Ships(int player)
{
    int i;
    int count;

    count = 0;
    if (Square_Is_Sailable(combat_x, combat_y, combat_plane) == 1) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player) {
                if ((battle_units[i].abilities & ABILITY_WIND_WALKING)
                    || (unit_list[battle_units[i].unit_idx].enchantments & ENCHANTMENT_WIND_WALKING)
                    || unit_list[battle_units[i].unit_idx].unit_type == spell_data[SPELL_FLOATING_ISLAND].effect.w) {
                    return 0;
                }
            }
        }
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == player && battle_units[i].transport_capacity == 0
                && (battle_units[i].movement_flags & ABILITY_FLYING) == 0
                && (battle_units[i].movement_flags & ABILITY_SWIMMING) == 0) {
                battle_units[i].status = BATTLE_SITTING_OUT;
                count++;
            }
        }
    }
    return count;
}

/* Rates a player's side in combat against the other by its units' Battle_Unit_Rating, from 0 (the
   enemy at least four times as strong) to 5 (the player at least four times as strong); 0 if the player's
   units have no Melee or Range, 5 if the enemy's have none. From turn 2, computer units without a
   target are not counted.
   Changed in CP 1.60 (IW092): the odds are poor (2) when the enemy is more than a third stronger,
   not at least half as strong again.
   Changed in CP 1.60 (W164AI): computer units without a target are counted from turn 2 too.
   Changed in CP 1.60 (W165AI): the odds are hopeless (0) only when the enemy is at least six times
   as strong, not four.
   Changed in CP 1.60 (W376AI): a unit Confusion has turned to the enemy this turn counts for both
   sides. */
int far Rate_Combat_Odds(int player)
{
    int i;
    int own_rating;
    int enemy_rating;
    int odds;
    int rating;
    int own_attack;
    int enemy_attack;

    own_rating = 0;
    enemy_rating = 0;
    own_attack = 0;
    enemy_attack = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status != BATTLE_ACTIVE) {
            continue;
        }
        if (combat_turn >= 2 && battle_units[i].target_idx == -1 && battle_units[i].owner != PLAYER_HUMAN) {
            continue;
        }
        rating = Battle_Unit_Rating(i);
        if (battle_units[i].owner == player) {
            own_rating += rating;
            own_attack += battle_units[i].melee + battle_units[i].range;
        } else {
            enemy_rating += rating;
            enemy_attack += battle_units[i].melee + battle_units[i].range;
        }
    }
    if (own_rating == 0 || own_attack == 0) {
        return 0;
    }
    if (enemy_rating == 0 || enemy_attack == 0) {
        return 5;
    }
    /* BUG: the computer misjudges a fight against, or with, a very strong army: it takes an enemy
       with four Great Drakes, more than twice as strong as its own units, for an even match. The
       ratings are ints: a Great Drake's is 4280, so eight of them pass 32767 and count as a
       negative rating, and already enemy_rating * 2 does from 16384 and own_rating * 3 from 10923. */
    if (enemy_rating / own_rating > 3) {
        odds = 0;
    } else if (enemy_rating / own_rating > 2) {
        odds = 1;
    } else if (enemy_rating * 2 >= own_rating * 3) {  /* at least half as strong again */
        odds = 2;
    } else if (own_rating / enemy_rating > 3) {
        odds = 5;
    } else if (own_rating / enemy_rating > 2) {
        odds = 4;
    } else {
        odds = 3;
    }
    return odds;
}

/* Loads a battle unit's movement sound into world_data_space and returns it: its unit type's sounds
   high nibble, 0 SOUNDFX entry 0x6A, 13 NEWSOUND entry 0, else that SOUNDFX entry. */
int far Load_Battle_Unit_Move_Sound(int unit)
{
    int sound;

    sound = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].sounds / 16;
    if (sound == 0) {
        sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SILENCE, world_data_space);
    } else if (sound == 13) {
        sound = Append_LBX_Entry_To_Space("newsound", 0, world_data_space);
    } else {
        sound = Append_LBX_Entry_To_Space("soundfx", sound, world_data_space);
    }
    return sound;
}

/* Loads a battle unit's attack sound into world_data_space and returns it: its unit type's sounds
   low nibble, 8 SOUNDFX entry 0x6A, else that CMBTSND entry. */
int far Load_Battle_Unit_Attack_Sound(int unit)
{
    int sound;

    sound = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].sounds & 0xF;
    if (sound == 8) {
        sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SILENCE, world_data_space);
    } else {
        sound = Append_LBX_Entry_To_Space("cmbtsnd", sound, world_data_space);
    }
    return sound;
}

/* Loads a combat spell's sound (SOUNDFX, or NEWSOUND for a negative entry) into spell_sound when
   Sound Effects are on, else sets spell_sound to -1 (none). */
void far Load_Combat_Spell_Sound(int spell)
{
    if (settings.sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        Mark_Space(world_data_space);
        if (spell_data[spell].sound > -1) {
            spell_sound = Append_LBX_Entry_To_Space("SOUNDFX", spell_data[spell].sound, world_data_space);
        } else {
            spell_sound = Append_LBX_Entry_To_Space("NEWSOUND", abs(spell_data[spell].sound), world_data_space);
        }
        Undo_Space_To_Mark(world_data_space);
    } else {
        spell_sound = -1;
    }
}

/* Burns a battle unit with Wall of Fire as it moves or attacks from outside the city walls' block into it
   (its facing square within columns 5-8, rows 10-13), unless it flies, teleports or merges: the damage of
   a Fireball at its base strength. */
void far Apply_Wall_Of_Fire_Damage(int unit)
{
    int damage[NUM_DAMAGE_KINDS];

    if (combat_map->wall_of_fire > 0 && (battle_units[unit].movement_flags & ABILITY_FLYING) == 0
        && (battle_units[unit].movement_flags & ABILITY_TELEPORTING) == 0
        && (battle_units[unit].movement_flags & ABILITY_MERGING) == 0
        && !Battle_Unit_Within_City_Walls(unit)
        && battle_units[unit].facing_x >= CITY_MIN_X && battle_units[unit].facing_x <= CITY_MAX_X
        && battle_units[unit].facing_y >= CITY_MIN_Y && battle_units[unit].facing_y <= CITY_MAX_Y) {
        Roll_Spell_Damage(SPELL_FIREBALL, unit, damage, 0);
        Apply_Battle_Unit_Damage(unit, damage);
    }
}

/* Starts a battle unit's hit animation for the damage it takes: its figures hit are the damage in
   Hit Points per figure rounded up (at most its figures), its hit severity half the damage per figure (1-5 if hit). */
void far Start_Battle_Unit_Hit_Animation(int unit, int damage)
{
    int hit_severity;
    int figures_hit;
    int i;

    figures_hit = 0;
    if (battle_units[unit].figures == 0) {
        hit_severity = 3;
    } else {
        hit_severity = (damage + battle_units[unit].figures / 2) / (battle_units[unit].figures * 2);
    }
    if (hit_severity > 5) {
        hit_severity = 5;
    }
    if (damage > 0 && hit_severity == 0) {
        hit_severity = 1;
    }
    if (damage > 0) {
        figures_hit = (damage + battle_units[unit].hit_points - 1) / battle_units[unit].hit_points;
        if (battle_units[unit].figures < figures_hit) {
            figures_hit = battle_units[unit].figures;
        }
    }
    for (i = 0; i < 20; i++) {
        figure_hit_frames[i] = Roll_Die(4) - 1;
    }
    battle_units[unit].figures_hit = figures_hit;
    battle_units[unit].hit_severity = hit_severity;
}

/* Clears a battle unit's figures hit and hit severity once its damage has been shown
   (Start_Battle_Unit_Hit_Animation sets them). */
void far Clear_Figures_Hit(int unit)
{
    battle_units[unit].figures_hit = 0;
    battle_units[unit].hit_severity = 0;
}

/* Returns 1 if a battle unit stands within the city walls' block (columns 5-8, rows 10-13), else 0. */
int far Battle_Unit_Within_City_Walls(int unit)
{
    if (battle_units[unit].x >= CITY_MIN_X && battle_units[unit].y >= CITY_MIN_Y
        && battle_units[unit].x <= CITY_MAX_X && battle_units[unit].y <= CITY_MAX_Y) {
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
    if (combat_map->city_walls == 1 && x >= CITY_MIN_X && x <= CITY_MAX_X && y >= CITY_MIN_Y && y <= CITY_MAX_Y
        && !((x == CITY_MIN_X + 1 || x == CITY_MAX_X - 1) && (y == CITY_MIN_Y + 1 || y == CITY_MAX_Y - 1))
        && combat_map->wall_sections[y - CITY_MIN_Y][x - CITY_MIN_X] == WALL_SECTION_STANDING) {
        result = 1;
    }
    return result;
}

/* Returns 1 if a battle unit is a combat summon, gone when killed: the unit of Fire Elemental,
   Earth Elemental, Phantom Beast, Phantom Warriors or Air Elemental, or a Demon; else 0. */
int far Battle_Unit_Is_Combat_Summon(int unit)
{
    int unit_type;

    unit_type = unit_list[battle_units[unit].unit_idx].unit_type;
    if (spell_data[SPELL_FIRE_ELEMENTAL].effect.w == unit_type) {
        return 1;
    }
    if (spell_data[SPELL_EARTH_ELEMENTAL].effect.w == unit_type) {
        return 1;
    }
    if (spell_data[SPELL_PHANTOM_BEAST].effect.w == unit_type) {
        return 1;
    }
    if (spell_data[SPELL_PHANTOM_WARRIORS].effect.w == unit_type) {
        return 1;
    }
    if (spell_data[SPELL_AIR_ELEMENTAL].effect.w == unit_type) {
        return 1;
    }
    if (unit_type == UNIT_DEMON) {
        return 1;
    }
    return 0;
}

/* Returns a battle unit's movement for its combat turn in half moves: its type's and its items',
   changed by Wind Mastery, Flight, Chaos Channels and Endurance much as Calculate_Unit_Movement does
   (but in another order), doubled under Haste; 0 while it is caught in a Web. */
int far Calculate_Battle_Unit_Movement(int unit)
{
    int item_endurance;  /* BUG: a unit without Endurance can get Endurance's extra move in combat.
                            item_endurance is never set to 0 first, unlike in Calculate_Unit_Movement,
                            so a 1 an earlier call left in its place counts as an item of Endurance.
                            Fixed in CP 1.60 (IW093). */
    int i;
    int item_movement;
    int wind_mastery;
    int *items;
    long enchantments;
    int movement;

    if (battle_units[unit].web_hit_points > 0) {
        return 0;
    }
    enchantments = unit_list[battle_units[unit].unit_idx].enchantments
        | battle_units[unit].combat_enchantments | battle_units[unit].item_enchantments;
    item_movement = 0;
    if (unit_list[battle_units[unit].unit_idx].hero_idx > -1) {
        /* BUG: a hero that Confusion or Possession turns to the other side moves in combat by the
           items of the other side's hero in its place, not by its own. items are taken from
           wizard_records[battle_units[unit].owner], the side it fights for, not from the hero's
           owner. Fixed in CP 1.60 (W724FIX). */
        items = wizard_records[battle_units[unit].owner]
            .heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items;
        for (i = 0; i < NUM_HERO_ITEMS; i++) {
            if (items[i] > -1) {
                if ((item_list[items[i]].powers & POWER_ENDURANCE) > 0) {
                    item_endurance = 1;
                }
                item_movement += item_list[items[i]].movement;
            }
        }
    }
    movement = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].movement;
    /* BUG: a unit can have other moves in combat than on the map: a hero with Flight loses its
       items' movement up to Flight's 3 moves, and a ship under Wind Mastery gets Endurance's move
       unchanged by it. The items' movement and Wind Mastery come before the Flight and Demon
       Wings minimums and Endurance, where Calculate_Unit_Movement adds them after.
       Fixed in CP 1.60 (W698FIX). */
    movement += item_movement;
    /* a ship gains half again for each wizard's Wind Mastery that is its owner's, loses half for another's */
    if (unit_types[unit_list[battle_units[unit].unit_idx].unit_type].transport_capacity > 0) {
        wind_mastery = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[GLOBAL_WIND_MASTERY] > 0) {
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
            movement /= 2;
        }
    }
    if (movement < 6 && (enchantments & ENCHANTMENT_FLIGHT)) {
        movement = 6;
    }
    if (movement < 4 && (unit_list[battle_units[unit].unit_idx].mutations & MUTATION_DEMON_WINGS)) {
        movement = 4;
    }
    if ((enchantments & ENCHANTMENT_ENDURANCE) > 0 || item_endurance == 1) {
        movement += 2;
    }
    if (battle_units[unit].combat_spells & COMBAT_SPELL_HASTE) {
        movement *= 2;
    }
    return movement;
}

/* Conquers city combat_target_idx, which has no units to defend it, without a combat: settles Raze City,
   fame and gold looted as Settle_Combat_Results does, lets neutral monsters turn it into ruins and leave
   the map, and shows the combat report to a human attacker or defender. units: the unit_list indexes of
   the count attacking units. */
void far Conquer_Undefended_City(int count, int *units)
{
    int defender;
    int i;
    int attacker;

    Allocate_Unit_View_Buffers();
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Save_Back_Page_To_Page_2();
    attacker = unit_list[units[0]].owner;
    defender = city_list[combat_target_idx].owner;
    scratch_count = 0;  /* the human player's fame won or lost, for the combat report */
    if (defender < num_players) {
        wizard_records[defender].fame -= city_list[combat_target_idx].size;
        if (defender == PLAYER_HUMAN) {
            scratch_count -= city_list[combat_target_idx].size;
        }
        if (wizard_records[defender].fame < 0) {
            wizard_records[defender].fame = 0;
        }
    }
    if (city_list[combat_target_idx].population == 0) {
        city_razed = 1;
    } else {
        city_razed = 0;
        if (attacker == PLAYER_HUMAN) {
            if (settings.raze_city == 1) {
                i = Ask_Raze_City("Do you wish to completely destroy this city?");
                if (i == 0) {  /* Raze picked */
                    city_razed = 1;
                }
            }
        } else if (attacker < num_players) {
            /* BUG: a computer wizard that takes a city without a combat razes it with 10% more
               chance, or not, by what the last combat left behind, not by its own units: after a
               tactical combat, by whether fewer than 3 of that combat's units are left in play;
               after a strategic one, by stray bytes. No combat was fought, so
               Computer_Should_Raze_City counts the battle units of BATTLE_ACTIVE among the
               num_battle_units the last combat left, in its battle_units records, which
               Redraw_Main_Screen above overwrites where a strategic combat put them. */
            city_razed = Computer_Should_Raze_City(attacker, combat_target_idx);
        }
    }
    if (city_razed == 0) {
        /* gold_looted holds the fame won for the city first */
        gold_looted = city_list[combat_target_idx].size - 2;
        if (gold_looted < 0) {
            gold_looted = 0;
        }
        wizard_records[attacker].fame = wizard_records[attacker].fame + gold_looted;
        if (attacker == PLAYER_HUMAN) {
            scratch_count += gold_looted;
        }
        gold_looted = 0;
        gold_looted = Get_City_Loot_Gold(combat_target_idx);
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
        /* gold_looted holds the fame lost for razing the city first */
        gold_looted = city_list[combat_target_idx].size;
        if (attacker == PLAYER_HUMAN) {
            scratch_count -= gold_looted;
        }
        if (attacker < num_players) {
            wizard_records[attacker].fame -= gold_looted;
            if (wizard_records[attacker].fame < 0) {
                wizard_records[attacker].fame = 0;
            }
        }
        gold_looted = Get_City_Loot_Gold(combat_target_idx);
        if (defender < num_players) {
            wizard_records[defender].gold -= gold_looted;
            if (wizard_records[defender].gold < 0) {
                wizard_records[defender].gold = 0;
            }
        }
        for (i = 3; i < NUM_BUILDINGS; i++) {
            if (city_list[combat_target_idx].buildings[i] > NOT_BUILT) {
                gold_looted += building_data[i].cost / 10;
            }
        }
        if (attacker < num_players) {
            Add_Gold(attacker, gold_looted);
        }
    }
    battle_units = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 0x3F));
    /* neutral monsters (fantastic units) leave the map, after Turn_City_Into_Ruins may make the city
       ruins they guard; active_battle_unit carries the city's fate to Draw_Combat_Report_Text */
    if (unit_list[units[0]].owner == PLAYER_NEUTRAL
        && (unit_types[unit_list[units[0]].unit_type].abilities & ABILITY_FANTASTIC)) {
        for (i = 0; i < count; i++) {
            battle_units[i].owner = PLAYER_NEUTRAL;
            battle_units[i].status = BATTLE_ACTIVE;
            battle_units[i].unit_idx = units[i];
        }
        num_battle_units = count;
        active_battle_unit = Turn_City_Into_Ruins();
        for (i = 0; i < count; i++) {
            Remove_Unit(units[i], REMOVE_KILLED);
        }
    }
    population_killed = 0;
    if (attacker == PLAYER_HUMAN) {
        combat_report_heading = COMBAT_REPORT_WON;
    }
    if (defender == PLAYER_HUMAN) {
        combat_report_heading = COMBAT_REPORT_CITY_CONQUERED;
    }
    population_killed = 0;
    num_destroyed_buildings = 0;
    if (attacker == PLAYER_HUMAN || defender == PLAYER_HUMAN) {
        Show_Combat_Report();
    }
}

/* Returns 1 if the computer player should flee the combat: its side is far the weaker (Rate_Combat_Odds 0)
   and it has a hero there, or all its units there (aboard ship too) are Settlers or Engineers;
   else 0.
   Changed in CP 1.60 (W552FIX): the computer flees only while its side moves, not during the
   human's turn. */
int far Computer_Should_Flee_Combat(int player)
{
    int odds;
    int num_heroes;
    int num_settlers_engineers;
    int num_units;
    int i;

    num_heroes = 0;
    num_settlers_engineers = 0;
    num_units = 0;
    odds = Rate_Combat_Odds(player);
    if (odds == 0) {
        for (i = 0; i < num_battle_units; i++) {
            if ((battle_units[i].status == BATTLE_ACTIVE || battle_units[i].status == BATTLE_SITTING_OUT)
                && battle_units[i].owner == player) {
                num_units++;
                if (unit_list[battle_units[i].unit_idx].hero_idx > -1) {
                    num_heroes++;
                }
                if ((battle_units[i].abilities & ABILITY_CREATE_OUTPOST) || battle_units[i].construction > 0) {
                    num_settlers_engineers++;
                }
            }
        }
        if (num_heroes > 0 || num_units == num_settlers_engineers) {
            return 1;
        }
    }
    return 0;
}

/* Returns 1 if a computer wizard razes a city it has conquered, rolling a percent chance set by its
   personality, fewer than 3 battle units left and its units against the old owner's on the city's landmass;
   never a neutral city.
   Changed in CP 1.60 (IW095): a city taken from another computer player (not the human) is razed
   with 10 less chance.
   Changed in CP 1.60 (IW096): the more of its own units against the old owner's on the landmass,
   the less likely it razes, not the more.
   Changed in CP 1.60 (W310FIX): a Lawful wizard is more likely to raze only where the hidden
   relation is below 0, else almost never, not wherever it is nonzero.
   Changed in CP 1.60 (W583DIPL): a Lawful wizard goes by the old owner's hidden relation to it, not
   its own to the old owner. */
int far Computer_Should_Raze_City(int wizard, int city)
{
    int i;
    int num_active_units;
    int landmass;
    int own_units;
    int enemy_units;
    int chance;

    chance = 0;
    if (city_list[city].owner == PLAYER_NEUTRAL) {
        return 0;
    }
    switch (wizard_records[wizard].personality) {
    case PERSONALITY_MANIACAL:
        chance += 25;
        break;
    case PERSONALITY_RUTHLESS:
        chance += 10;
        break;
    case PERSONALITY_AGGRESSIVE:  /* no change */
        if (0) {
            chance += 0;
        }
    case PERSONALITY_CHAOTIC:
        break;
    case PERSONALITY_LAWFUL:  /* Lawful: only if its hidden relation to the old owner is not 0 */
        if (wizard_records[wizard].hidden_relations[city_list[city].owner]) {
            chance += 25;
        } else {
            chance -= 200;
        }
        break;
    case PERSONALITY_PEACEFUL:
        chance -= 200;
        break;
    }
    num_active_units = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE) {
            num_active_units++;
        }
    }
    if (num_active_units < 3) {
        chance += 10;
    }
    landmass = square_landmass[city_list[city].plane][city_list[city].y][city_list[city].x];
    own_units = 0;
    enemy_units = 0;
    for (i = 0; i < unit_count; i++) {
        /* BUG: a computer wizard deciding whether to raze a city it has conquered also counts its
           own and the old owner's units on the other plane, on the landmass there that bears the
           city's landmass number. Each plane numbers its landmasses from 1 (Clear_Landmasses), and
           square_landmass is compared without unit_list[i].plane == city_list[city].plane.
           Fixed in CP 1.60 (IW095). */
        if (square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == landmass) {
            if (unit_list[i].owner == wizard) {
                own_units++;
            } else if (unit_list[i].owner == city_list[city].owner) {
                enemy_units++;
            }
        }
    }
    /* the old owner has no units left on the landmass */
    if (enemy_units == 0) {
        chance -= 200;
    } else {
        chance += own_units * 50 / enemy_units - 50;
    }
    if (wizard_records[wizard].personality == PERSONALITY_CHAOTIC && chance < 10) {  /* Chaotic: at least 10% */
        chance = 10;
    }
    if (Roll_Die(100) <= chance) {
        return 1;
    } else {
        return 0;
    }
}

/*
 * Asks the player whether to raze the city just conquered, showing the question in a box with
 * Raze and No buttons until one is picked; returns 0 for Raze, 1 for No (or, playing without a mouse,
 * Esc). A click elsewhere on the screen does nothing.
 */
int far Ask_Raze_City(char *question)
{
    int box_height;
    int picked;
    int no_button;
    int raze_button;
    int unused_anywhere;    /* set and never read: takes Esc and clicks outside the box */
    int unused_box_area;    /* set and never read: takes clicks on the box */
    int keep_city;
    register int text_height;
    register int done;

    Save_Text_Background_Colors();
    Set_Font_Colors(0, message_text_colors);
    Save_Screen_Space_To_EMM();
    confirm_box_picture = Load_LBX_Entry_Into_Space("RESOURCE", 0, screen_space);
    confirm_box_bottom_picture = Append_LBX_Entry_To_Space("RESOURCE", 1, screen_space);
    confirm_right_button = Append_LBX_Entry_To_Space("compix", 81, screen_space);
    confirm_left_button = Append_LBX_Entry_To_Space("compix", 82, screen_space);
    Copy_Shown_Page_To_Back_Page();
    message_box_text = question;
    Set_Font(4, 4, COLOR_SET_CUSTOM);
    text_height = Get_Wrapped_Text_Height(166, question);
    box_height = text_height + 34;
    message_box_x = confirm_box_x_offset + 68;
    message_box_y = (SCREEN_HEIGHT - box_height) / 2 + confirm_box_y_offset;
    Clear_Controls();
    /* the right button is No, the left Raze */
    no_button = Add_Button(message_box_x + 101, message_box_y + text_height + 15, "", confirm_right_button, "N", -1);
    raze_button = Add_Button(message_box_x + 18, message_box_y + text_height + 15, "", confirm_left_button, "R", -1);
    unused_box_area = Add_Click_Area(message_box_x, message_box_y, message_box_x + 185, message_box_y + 63, "", -1);
    unused_anywhere = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    Set_Redraw_Routine(Draw_Combat_Confirm_Box, 1);
    done = 0;
    while (done == 0) {
        picked = abs(Get_Input());
        /* abs() lets a right-click on a button (-its control) count as a click on it. */
        /* BUG: playing without a mouse, Esc spares the city, where the test for -1 was written to
           raze it. abs() also turns the -1 Get_Keyboard_Input gives for Esc into 1, no_button (the
           first control added), so picked == -1 is never true. */
        if (picked == -1 || picked == raze_button) {
            done = 1;
            keep_city = 0;
        }
        if (picked == no_button) {
            done = 1;
            keep_city = 1;
        }
        Draw_Combat_Confirm_Box();
        Show_Back_Page();
    }
    Disable_Redraw_Routine();
    Clear_Controls();
    Restore_Text_Background_Colors();
    Reset_Window();
    Restore_Screen_Space_From_EMM();
    return keep_city;
}

/*
 * Draws Ask_Raze_City's combat confirmation box on the back page: its frame cut to the message's
 * height, its bottom edge, and message_box_text in shadow and face colors.
 */
void far Draw_Combat_Confirm_Box(void)
{
    int text_height;

    Set_Font(4, 4, COLOR_SET_CUSTOM);
    text_height = Get_Wrapped_Text_Height(166, message_box_text);
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, SCREEN_WIDTH - 1, message_box_y + text_height + 12);
    Draw_Clipped_Picture(message_box_x, message_box_y, confirm_box_picture);
    Reset_Window();
    Draw_Picture(message_box_x, message_box_y + text_height + 10, confirm_box_bottom_picture);
    Set_Font_Colors(4, message_shadow_colors);
    Set_Font(4, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
    Draw_Wrapped_Text(message_box_x + 10, message_box_y + 10, 166, message_box_text, ALIGN_LEFT);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 10, 166, message_box_text, ALIGN_LEFT);
    Set_Text_Background_Color(0x12);
    Set_Font_Colors(4, message_text_colors);
    Set_Font(4, 4, COLOR_SET_CUSTOM);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 9, 166, message_box_text, ALIGN_LEFT);
}
