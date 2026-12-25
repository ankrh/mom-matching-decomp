/*
 * Overland spells, first part: those that strike units and cities, Cruel Unminding, Chaos Channels,
 * Warp Node, Stasis, Nature's Cures, Move Fortress, Earthquake and Nature's Wrath.
 */
#include "GLOBALS.H"
int ai_refresh_needed; /* 1: the spell just cast reused the scratch memory or changed units; AI rebuilds its tables */
char unused_C9F2[2];

/*
 * Cruel Unminding: destroys 1-10% (at least 1) of the wizard's casting skill for good, setting its
 * skill points to just reach the lowered skill (Archmage's 10 aside); returns the skill lost.
 */
int far Apply_Cruel_Unminding(int player)
{
    int new_skill;
    int i;
    long points;
    int step;
    int skill;
    int lost;

    skill = Calculate_Wizard_Skill(player);
    lost = Roll_Die(10);
    lost = (long)skill * lost / 100;
    if (lost == 0) lost = 1;
    new_skill = skill - lost;
    if (wizard_records[player].archmage > 0) new_skill -= 10;
    /* 0 + 2 + ... + 2(new_skill - 1), plus 1: the least points Calculate_Wizard_Skill reads as new_skill */
    points = 0;
    step = 0;
    for (i = 0; i < new_skill; i++) {
        points += step;
        step += 2;
    }
    wizard_records[player].skill_points = points + 1;
    return lost;
}

/*
 * Strikes the whole group on unit's square with an overland damage spell at its own strength
 * (Strike_Unit_With_Spell on each unit), then gives the slain heroes' items to their owner.
 */
void far Strike_Group_With_Spell(int unit, int spell)
{
    int owner;
    int x;
    int y;
    int plane;
    int num_items;
    int items[MAX_HIRED_HEROES * NUM_HERO_ITEMS];
    int i;

    x = unit_list[unit].x;
    y = unit_list[unit].y;
    plane = unit_list[unit].plane;
    num_items = 0;
    found_items_at_square = 1;
    found_items_x = x;
    found_items_y = y;
    found_items_plane = plane;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            owner = unit_list[i].owner;
            Strike_Unit_With_Spell(i, spell, &num_items, items, 0);
        }
    }
    Give_Items_To_Player(owner, num_items, items);
}

/*
 * Strikes an overland unit with a damage spell (for Fire Storm, Ice Storm, Call the Void, Chaos Rift and
 * Meteor Storm) at strength (0: the spell's own); a unit with Regeneration takes no harm. A slain hero's
 * items are added at items[*num_items].
 */
void far Strike_Unit_With_Spell(int unit, int spell, int *num_items, int *items, int strength)
{
    int i;
    int j;
    int damage[NUM_DAMAGE_KINDS];
    int total_damage;
    unsigned long enchantments;

    ai_refresh_needed = 1;
    for (i = 0; i < NUM_DAMAGE_KINDS; i++) damage[i] = 0;
    /* a lone battle unit in the scratch memory, so that the combat routines can roll its damage */
    battle_units = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 8));
    holy_bonus = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 3));
    for (i = 0; i < num_players; i++) holy_bonus[i] = 0;
    Load_Battle_Unit(unit, battle_units);
    Roll_Spell_Damage(spell, 0, damage, strength);
    enchantments = battle_units->combat_enchantments | unit_list[unit].enchantments | battle_units->item_enchantments;
    if ((enchantments & ENCHANTMENT_REGENERATION) || (battle_units->abilities & ABILITY_REGENERATION))
        damage[DAMAGE_NORMAL] = 0;
    total_damage = 0;
    for (j = 0; j < NUM_DAMAGE_KINDS; j++) total_damage += damage[j];
    total_damage += battle_units->front_figure_damage;
    battle_units->figures -= total_damage / battle_units->hit_points;
    battle_units->front_figure_damage = total_damage % battle_units->hit_points;
    if (battle_units->figures <= 0) {
        if (unit_list[unit].hero_idx > -1) {
            for (j = 0; j < NUM_HERO_ITEMS; j++) {
                if (wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] > -1) {
                    items[*num_items] = wizard_records[unit_list[unit].owner]
                        .heroes[unit_list[unit].hero_idx].items[j];
                    *num_items = *num_items + 1;
                }
                /* BUG: when the Chosen is slain, a magic item (item 0) is destroyed, whoever holds
                   it. The emptied slots are set to 0, an item, not to -1, and Remove_Unit destroys
                   the Chosen's items. Fixed in CP 1.60 (W618FIX). */
                wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] = 0;
            }
        }
        Remove_Unit(unit, REMOVE_KILLED);
    } else {
        if (battle_units->front_figure_damage < 0) battle_units->front_figure_damage = 0;
        unit_list[unit].damage = battle_units->front_figure_damage
            + (battle_units->max_figures - battle_units->figures) * battle_units->hit_points;
    }
}

/*
 * Black Wind: each figure of each unit of the group at (x, y, plane) dies if it fails a Resist roll
 * against the spell (at -1 for Black Wind); units left with no figures die, their heroes' items going to their owner.
 */
void far Apply_Black_Wind(int x, int y, int plane, int spell)
{
    int failed_by;
    int owner;
    int num_items;
    int resist_modifier;
    int damage[NUM_DAMAGE_KINDS];
    int items[MAX_HIRED_HEROES * NUM_HERO_ITEMS];
    int i;
    int j;

    ai_refresh_needed = 1;
    Mark_Space(screen_space);
    /* a lone battle unit in the scratch memory, so that the combat routines can roll its resistance */
    battle_units = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 8));
    num_items = 0;
    resist_modifier = 0;
    if (spell == SPELL_BLACK_WIND) resist_modifier = -1;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x != x) continue;
        if (unit_list[i].y != y) continue;
        if (unit_list[i].plane != plane) continue;
        owner = unit_list[i].owner;
        for (j = 0; j < NUM_DAMAGE_KINDS; j++) damage[j] = 0;
        Load_Battle_Unit(i, battle_units);
        for (j = 0; j < battle_units->figures; j++) {
            failed_by = Roll_Resist(*battle_units, resist_modifier, spell_data[spell].realm);
            if (failed_by > 0) damage[DAMAGE_NORMAL] += battle_units->hit_points;
        }
        Apply_Battle_Unit_Damage(0, damage);
        unit_list[i].damage += damage[DAMAGE_NORMAL];
        if (battle_units->status <= BATTLE_ACTIVE) continue;  /* still alive */
        if (unit_list[i].hero_idx > -1) {
            for (j = 0; j < NUM_HERO_ITEMS; j++) {
                if (wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] > -1) {
                    items[num_items] = wizard_records[owner].heroes[unit_list[i].hero_idx].items[j];
                    num_items++;
                }
                /* BUG: when the Chosen is slain, a magic item (item 0) is destroyed, whoever holds
                   it. The emptied slots are set to 0, an item, not to -1, and Remove_Unit destroys
                   the Chosen's items. Fixed in CP 1.60 (W618FIX). */
                wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] = 0;
            }
        }
        Remove_Unit(i, REMOVE_KILLED);
    }
    Undo_Space_To_Mark(screen_space);
    found_items_at_square = 1;
    found_items_x = x;
    found_items_y = y;
    found_items_plane = plane;
    Give_Items_To_Player(owner, num_items, items);
}

/*
 * Casts Call the Void for player on an enemy city (the human picks it) that its defenses do not stop,
 * shown where the human has explored. Returns 1 if cast, 0 if cancelled, no target or stopped.
 */
int far Cast_Call_The_Void(int player)
{
    int city;
    int target_y;
    int target_plane;
    int ok;
    int left;
    int top;

    ai_refresh_needed = 1;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == PLAYER_HUMAN)
        ok = Pick_Spell_Target(TARGET_ENEMY_CITY, &city, &target_y, &target_plane, &left, &top,
            "Call the Void");
    else ok = AI_Pick_City_Spell_Target(TARGET_ENEMY_CITY, &city, SPELL_CALL_THE_VOID, player);
    if (ok == 1) ok = Spell_Passes_City_Defenses(SPELL_CALL_THE_VOID, city, player, 1);
    if (ok == 1) {
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN ||
            square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] != 0) {
            ai_refresh_needed = 1;
            Load_Spell_Sound(SPELL_CALL_THE_VOID);
            Load_Spell_Animation(SPELL_CALL_THE_VOID);
            Play_Overland_Spell_Animation(city_list[city].x, city_list[city].y, city_list[city].plane);
        }
        Undo_Space_To_Mark(screen_space);
        Apply_Call_The_Void(city);
        Redraw_And_Show_Main_Screen();
        City_Attack_Spell_Relations(player, SPELL_CALL_THE_VOID, city);
    }
    return ok;
}

/*
 * Call the Void (and the Meteor event) strikes a city: Corruption on half the land within 2
 * squares, the spell on its garrison, half its people beyond one and half its buildings lost,
 * listed in destroyed_buildings for the report if it is the human player's. Returns how many buildings fell.
 */
int far Apply_Call_The_Void(int city)
{
    int garrison_count;
    int num_destroyed;
    int wrapped_x;
    int garrison[MAX_STACK_UNITS];
    int destroyed[NUM_BUILDINGS];
    int i;
    int j;

    for (i = city_list[city].x - 2; i <= city_list[city].x + 2; i++) {
        if (i < 0) wrapped_x = i + MAP_WIDTH;
        /* BUG: Call the Void on a city in the two eastmost columns may corrupt the westmost
           square of the next row south instead of column 0 across the map's edge. The test is
           i > 60, not i >= 60, so column 60 is left unwrapped: square_flags[plane][j][60] is
           square [j + 1][0]. */
        else if (i > MAP_WIDTH) wrapped_x = i - MAP_WIDTH;
        else wrapped_x = i;
        for (j = city_list[city].y - 2; j <= city_list[city].y + 2; j++) {
            /* BUG: Call the Void on a city in the two southmost rows may also corrupt a square on
               Myrror's north edge (cast on Arcanus) or memory past the map (on Myrror). The test
               is j > 40, not j >= 40, so row 40, past the plane, is let through. */
            if (j < 0 || j > MAP_HEIGHT) continue;
            if (Roll_Die(2) != 1) continue;
            if (Square_Is_Sailable(wrapped_x, j, city_list[city].plane) != 1)
                square_flags[city_list[city].plane][j][wrapped_x] =
                    square_flags[city_list[city].plane][j][wrapped_x] | SQUARE_CORRUPTION;
        }
    }
    List_City_Garrison(city, &garrison_count, garrison);
    if (garrison_count > 0) Strike_Group_With_Spell(garrison[0], SPELL_CALL_THE_VOID);
    for (i = 0; i < NUM_BUILDINGS; i++) destroyed[i] = 0;
    j = 0;  /* the people lost */
    for (i = 0; i < city_list[city].population - 1; i++) {
        if (Roll_Die(2) == 1) j++;
    }
    Damage_City(city, j, 50, destroyed);
    num_destroyed = 0;
    for (i = 0; i < NUM_BUILDINGS; i++) {
        if (destroyed[i] > 0) num_destroyed++;
    }
    if (city_list[city].owner == PLAYER_HUMAN) {
        for (j = 0; j < NUM_BUILDINGS; j++) {
            if (destroyed[j] > 0 && destroyed_buildings_count < MAX_REPORT_ITEMS) {
                destroyed_buildings[destroyed_buildings_count].city = city;
                destroyed_buildings[destroyed_buildings_count].building = destroyed[j];
                destroyed_buildings_count++;
            }
        }
    }
    return num_destroyed;
}

/*
 * Whether caster's overland spell gets through city's defenses: Consecration bars Death and Chaos,
 * each Spell Ward its realm, and Nightshade (100 strength each) may dispel it. Returns 1 if it gets
 * through, else 0; with show_message, Show_Overland_Fizzle_Message tells of each defense that stops it.
 */
int far Spell_Passes_City_Defenses(int spell, int city, int caster, int show_message)
{
    int passes;
    int chance;

    passes = 1;
    if (city_list[city].city_spells[CITY_SPELL_CONSECRATION] > 0 &&
        (spell_data[spell].realm == REALM_DEATH || spell_data[spell].realm == REALM_CHAOS)) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Consecration");
        passes = 0;
    }
    if (city_list[city].city_spells[CITY_SPELL_DEATH_WARD] > 0 && spell_data[spell].realm == REALM_DEATH) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Death Ward");
        passes = 0;
    }
    if (city_list[city].city_spells[CITY_SPELL_LIFE_WARD] > 0 && spell_data[spell].realm == REALM_LIFE) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Life Ward");
        passes = 0;
    }
    if (city_list[city].city_spells[CITY_SPELL_NATURE_WARD] > 0 &&
        spell_data[spell].realm == REALM_NATURE) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Nature Ward");
        passes = 0;
    }
    if (city_list[city].city_spells[CITY_SPELL_CHAOS_WARD] > 0 && spell_data[spell].realm == REALM_CHAOS) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Chaos Ward");
        passes = 0;
    }
    if (city_list[city].city_spells[CITY_SPELL_SORCERY_WARD] > 0 &&
        spell_data[spell].realm == REALM_SORCERY) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Sorcery Ward");
        passes = 0;
    }
    /* the city's Nightshades, counted in this byte, dispel at 250 * strength / (cost + strength) in 250 */
    if (city_list[city].city_spells[CITY_SPELL_NIGHTSHADE] > 0) {
        chance = Cost_Against_Dispel(wizard_records[caster].casting_cost, caster, spell_data[spell].realm) +
                 city_list[city].city_spells[CITY_SPELL_NIGHTSHADE] * 100;
        chance = 25000L * city_list[city].city_spells[CITY_SPELL_NIGHTSHADE] / chance;
        if (Roll_Die(250) <= chance) {
            if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Nightshade");
            passes = 0;
        }
    }
    return passes;
}

/*
 * Gives an overland unit a random Chaos Channels mutation (for Chaos Channels, Call Chaos and Doom
 * Mastery's new units): Demon Wings (not to a type that flies or sails), Fire Breath (only with no
 * ranged attack, or a Thrown one of at most 3) or Demon Skin.
 * Changed in CP 1.60 (IW102): Fire Breath is given only to a unit with no ranged attack strength,
 * no longer to one with a Thrown attack of 1 to 3, which it would replace.
 */
void far Apply_Chaos_Channels(int unit)
{
    int type;
    int gift;

    gift = -1;
    type = unit_list[unit].unit_type;
    while (gift == -1) {
        gift = Roll_Die(3) - 1;
        if (gift == 0 && ((unit_types[type].movement_flags & ABILITY_FLYING) ||
            (unit_types[type].movement_flags & ABILITY_SAILING)))
            gift = -1;
        if (gift == 1 && (unit_types[type].range > 3 ||
                          (unit_types[type].ranged_attack_type != RANGED_NONE &&
                          unit_types[type].ranged_attack_type != RANGED_THROWN))) gift = -1;
    }
    switch (gift) {
    case 0: unit_list[unit].mutations = unit_list[unit].mutations | MUTATION_DEMON_WINGS; break;
    case 1: unit_list[unit].mutations = unit_list[unit].mutations | MUTATION_FIRE_BREATH; break;
    case 2: unit_list[unit].mutations = unit_list[unit].mutations | MUTATION_DEMON_SKIN; break;
    }
}

/*
 * Casts Chaos Channels for player on one of its units that is neither fantastic, undead nor already
 * changed by Chaos Channels (the human picks it). Returns 1 if cast, 0 if cancelled or no target.
 */
int far Cast_Chaos_Channels(int player)
{
    int again;
    int unit;
    int target_y;
    int target_plane;
    int left;
    int top;
    int ok;

    if (player == PLAYER_HUMAN) {
        again = 0;
        do {
            if (again == 1) {
                Redraw_And_Show_Main_Screen();
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_CHANNEL_NORMAL_UNITS_ONLY, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Warning(message_buffer);
            }
            again = 1;
            ok = Pick_Spell_Target(TARGET_FRIENDLY_UNIT, &unit, &target_y, &target_plane, &left, &top,
                "Chaos Channels");
        } while (ok == 1 && ((unit_types[unit_list[unit].unit_type].abilities & ABILITY_FANTASTIC) ||
                             (unit_list[unit].mutations & (MUTATION_DEMON_SKIN | MUTATION_DEMON_WINGS |
                             MUTATION_FIRE_BREATH | MUTATION_UNDEAD))));
    } else {
        /* BUG: a computer wizard may cast Chaos Channels on an undead unit or one already changed by it,
           which can then get a second gift, or the same one again for nothing. AI_Pick_Unit_Spell_Target
           does not refuse units with those mutations, as the human's pick does. */
        ok = AI_Pick_Unit_Spell_Target(TARGET_FRIENDLY_UNIT, &unit, SPELL_CHAOS_CHANNELS, player);
    }
    if (ok == 1) {
        if (player == PLAYER_HUMAN) {
            Reset_Screen_Space();
            Mark_Space(screen_space);
            ai_refresh_needed = 1;
            Load_Spell_Sound(SPELL_CHAOS_CHANNELS);
            Load_Spell_Animation(SPELL_CHAOS_CHANNELS);
            Play_Overland_Spell_Animation(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        Apply_Chaos_Channels(unit);
    }
    return ok;
}

/*
 * Casts Warp Node for player on a node another wizard holds and that is not yet warped (the human
 * picks it, warned off any other). Returns 1 if cast, 0 if cancelled or no target.
 */
int far Cast_Warp_Node(int player)
{
    int node;
    int target_y;
    int target_plane;
    int left;
    int top;
    int done;
    int ok;

    if (player == PLAYER_HUMAN) {
        Reset_Screen_Space();
        Mark_Space(screen_space);
        done = 0;
        ok = 1;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(TARGET_NODE, &node, &target_y, &target_plane, &left, &top, "Warp Node");
            if (ok == 1) {
                if (magic_nodes[node].flags & NODE_WARPED) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NODE_ALREADY_WARPED, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else if (magic_nodes[node].owner == PLAYER_NONE) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NODE_HAS_NO_OWNER, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else if (magic_nodes[node].owner == PLAYER_HUMAN) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NODE_IS_YOURS, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else {
                    done = 1;
                }
            }
        }
    } else {
        ok = AI_Pick_Warp_Node_Target(&node, SPELL_WARP_NODE);
    }
    if (ok == 1) {
        /* shown to the human when theirs, or with enemy spells shown, explored and under Detect Magic */
        if (player == PLAYER_HUMAN || magic_nodes[node].owner == PLAYER_HUMAN ||
            (settings.enemy_spells == 1 &&
             square_explored[magic_nodes[node].plane][magic_nodes[node].y][magic_nodes[node].x] != 0 &&
             wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(SPELL_WARP_NODE);
            Load_Spell_Animation(SPELL_WARP_NODE);
            Play_Overland_Spell_Animation(magic_nodes[node].x, magic_nodes[node].y, magic_nodes[node].plane);
            Undo_Space_To_Mark(screen_space);
        }
        magic_nodes[node].flags = magic_nodes[node].flags | NODE_WARPED;
        Redraw_And_Show_Main_Screen();
    }
    return ok;
}

/*
 * Casts Stasis for player on an enemy group (the human picks it), unless a city's defenses there stop
 * it: each unit of the group is put in Stasis, its turn over. Returns 1 if cast, 0 if cancelled, no target or stopped.
 */
int far Cast_Stasis(int player)
{
    int x;              /* the human's pick: first a unit, then its map column */
    int y;
    int plane;
    int left;
    int top;
    int unused_own_units;      /* 1 if the group is the human's; set, never read */
    int valid;
    int checked;
    int i;
    int ok;

    unused_own_units = 0;
    if (player == PLAYER_HUMAN) {
        valid = 0;
        ok = 1;
        while (ok == 1 && valid == 0) {
            ok = Pick_Spell_Target(TARGET_ENEMY_GROUP, &x, &y, &plane, &left, &top, "Stasis");
            if (ok == 1) {
                /* with the picked unit in Stasis, the first unit listed on its square decides */
                checked = 0;
                if ((unit_list[x].mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) == 0) {
                    valid = 1;
                } else {
                    for (i = 0; i < unit_count && checked == 0; i++) {
                        if (unit_list[i].x == unit_list[x].x &&
                            unit_list[i].y == unit_list[x].y && unit_list[i].plane == unit_list[x].plane) {
                            if ((unit_list[i].mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) ==
                                0)
                                valid = 1;
                            checked = 1;
                        }
                    }
                }
            }
        }
        y = unit_list[x].y;
        plane = unit_list[x].plane;
        x = unit_list[x].x;
    } else {
        ok = AI_Pick_Square_Spell_Target(TARGET_ENEMY_GROUP, &x, &y, &plane, SPELL_STASIS, player);
    }
    if (ok == 1) {
        for (i = 0; i < city_count; i++) {
            if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane)
                ok = Spell_Passes_City_Defenses(SPELL_STASIS, i, player, 1);
        }
        if (ok == 1) {
            Reset_Screen_Space();
            ai_refresh_needed = 1;
            Mark_Space(screen_space);
            battle_units = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 8));
            for (i = 0; i < unit_count; i++) {
                if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
                    if (unit_list[i].owner == PLAYER_HUMAN) unused_own_units = 1;
                    unit_list[i].mutations = unit_list[i].mutations | MUTATION_STASIS_FIRST_TURN;
                    unit_list[i].moves = 0;
                    unit_list[i].finished = 1;
                }
            }
            Undo_Space_To_Mark(screen_space);
        }
        /* BUG: Stasis's animation plays even when a city's defenses stopped the spell. It lies
           outside the if (ok == 1) that follows Spell_Passes_City_Defenses. */
        /* BUG: a computer wizard's Stasis is shown when unit number x is the human's or the
           square is out of the human's sight, and not on a group the human sees. x is the map
           column by now, not a unit, and Square_Is_Visible is tested == 0, the wrong way round. */
        if (player == PLAYER_HUMAN || unit_list[x].owner == PLAYER_HUMAN || Square_Is_Visible(x, y, plane) == 0) {
            Load_Spell_Sound(SPELL_STASIS);
            Load_Spell_Animation(SPELL_STASIS);
            Play_Overland_Spell_Animation(x, y, plane);
            Redraw_And_Show_Main_Screen();
        }
    }
    return ok;
}

/*
 * Casts Nature's Cures for player on one of its groups (the human picks it): heals every unit there
 * but Death creatures and undead. Returns 1 if cast, 0 if cancelled or no target.
 */
int far Cast_Natures_Cures(int player)
{
    int x;              /* the human's pick: first a unit, then its map column */
    int y;
    int plane;
    int left;
    int top;
    int ok;
    int i;

    if (player == PLAYER_HUMAN)
        ok = Pick_Spell_Target(TARGET_FRIENDLY_GROUP, &x, &y, &plane, &left, &top, "Nature's Cures");
    else ok = AI_Pick_Square_Spell_Target(TARGET_FRIENDLY_GROUP, &x, &y, &plane, SPELL_NATURES_CURES, player);
    /* BUG: a computer wizard's Nature's Cures heals the group of unit number x (its target's map
       column) instead of the group it aimed at. AI_Pick_Square_Spell_Target has already stored
       a square in x, y and plane, but x is taken as a unit here too. */
    y = unit_list[x].y;
    plane = unit_list[x].plane;
    x = unit_list[x].x;
    if (ok == 1) {
        /* BUG: whether the human is shown a computer wizard's Nature's Cures depends on the
           square of unit number x, not on the group healed. x is a map column by now, not a
           unit. */
        if (player == PLAYER_HUMAN || Square_Is_Visible(unit_list[x].x, unit_list[x].y, unit_list[x].plane) != 0) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(SPELL_NATURES_CURES);
            Load_Spell_Animation(SPELL_NATURES_CURES);
            Play_Overland_Spell_Animation(x, y, plane);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
                unit_types[unit_list[i].unit_type].race != RACE_DEATH &&
                (unit_list[i].mutations & MUTATION_UNDEAD) == 0)
                unit_list[i].damage = 0;
        }
    }
    return ok;
}

/*
 * Casts Move Fortress for player to one of its cities other than its capital (the human picks it): the
 * fortress moves there, the summoning circle with it if it was at the fortress, and the wizard's
 * capital race becomes the city's race. Returns 1 if cast, 0 if cancelled or no target.
 */
int far Cast_Move_Fortress(int player)
{
    int city;
    int target_y;
    int target_plane;
    int left;
    int top;
    int ok;
    int done;

    if (player == PLAYER_HUMAN) {
        done = 0;
        ok = 1;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(TARGET_FRIENDLY_CITY, &city, &target_y, &target_plane, &left, &top, "Move Fortress");
            if (ok == 1) {
                if (city_list[city].x == wizard_fortresses[PLAYER_HUMAN].x &&
                    wizard_fortresses[PLAYER_HUMAN].y == city_list[city].y &&
                    wizard_fortresses[PLAYER_HUMAN].plane == city_list[city].plane) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_FORTRESS_ALREADY_HERE, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else {
                    done = 1;
                }
            }
        }
    } else {
        ok = AI_Pick_City_Spell_Target(TARGET_FRIENDLY_CITY, &city, SPELL_MOVE_FORTRESS, player);
    }
    if (ok == 1) {
        /* shown to the human when theirs, or with enemy spells shown, explored and under Detect Magic */
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN ||
            (settings.enemy_spells == 1 &&
             square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] != 0 &&
             wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
            ai_refresh_needed = 1;
            Open_City_Spell_View(city, SPELL_MOVE_FORTRESS, player);
        }
        if (wizard_fortresses[player].x == wizard_records[player].summoning_circle_x &&
            wizard_fortresses[player].y == wizard_records[player].summoning_circle_y &&
            wizard_fortresses[player].plane == wizard_records[player].summoning_circle_plane) {
            wizard_records[player].summoning_circle_x = city_list[city].x;
            wizard_records[player].summoning_circle_y = city_list[city].y;
            wizard_records[player].summoning_circle_plane = city_list[city].plane;
        }
        wizard_fortresses[player].x = city_list[city].x;
        wizard_fortresses[player].y = city_list[city].y;
        wizard_fortresses[player].plane = city_list[city].plane;
        wizard_records[player].capital_race = city_list[city].race;
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN ||
            (settings.enemy_spells == 1 &&
             square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] != 0 &&
             wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
            Run_City_Spell_View(city, SPELL_MOVE_FORTRESS, player);
            Undo_Space_To_Mark(screen_space);
        }
    }
    return ok;
}

/*
 * Casts Earthquake for player on an enemy city (the human picks it), shown where the human may see it;
 * the slain heroes' items go to the city's owner. Returns 1 if cast, 0 if cancelled or no target.
 */
int far Cast_Earthquake(int player)
{
    int city;
    int target_y;
    int target_plane;
    int left;
    int top;
    int ok;
    int num_items;
    int old_population;
    int new_population;
    int items[MAX_HIRED_HEROES * NUM_HERO_ITEMS];

    if (player == PLAYER_HUMAN)
        ok = Pick_Spell_Target(TARGET_ENEMY_CITY, &city, &target_y, &target_plane, &left, &top,
            "Earthquake");
    else ok = AI_Pick_City_Spell_Target(TARGET_ENEMY_CITY, &city, SPELL_EARTHQUAKE, player);
    if (ok == 1) {
        /* shown to the human when theirs, or with enemy spells shown, explored and under Detect Magic */
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN ||
            (settings.enemy_spells == 1 &&
             square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] != 0 &&
             wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Open_City_Spell_View(city, SPELL_EARTHQUAKE, player);
        }
        /* the view shows the city with its population as before the quake */
        old_population = city_list[city].population;
        Apply_Earthquake(city, &num_items, items);
        new_population = city_list[city].population;
        city_list[city].population = old_population;
        City_Attack_Spell_Relations(player, SPELL_EARTHQUAKE, city);
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN ||
            (settings.enemy_spells == 1 &&
             square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] != 0 &&
             wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
            Run_City_Spell_View(city, SPELL_EARTHQUAKE, player);
            Undo_Space_To_Mark(screen_space);
        }
        city_list[city].population = new_population;
        found_items_at_square = 1;
        found_items_x = city_list[city].x;
        found_items_y = city_list[city].y;
        found_items_plane = city_list[city].plane;
        Give_Items_To_Player(city_list[city].owner, num_items, items);
    }
    return ok;
}

/*
 * Earthquake strikes a city: each garrison unit that neither flies nor is Non-Corporeal dies on a
 * 1-in-4 roll, its hero's items going into items[*item_count]; each building falls on a 15% roll,
 * listed in destroyed_buildings for the report if the city is the human player's. Returns how many fell.
 */
int far Apply_Earthquake(int city, int *item_count, int *items)
{
    int unit;
    int garrison_count;
    int num_destroyed;
    int garrison[MAX_STACK_UNITS];
    int destroyed[NUM_BUILDINGS];
    int i;
    int j;

    ai_refresh_needed = 1;
    Mark_Space(screen_space);
    battle_units = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 8));
    List_City_Garrison(city, &garrison_count, garrison);
    *item_count = 0;
    for (i = 0; i < garrison_count; i++) {
        Load_Battle_Unit(garrison[i], battle_units);
        if ((battle_units->movement_flags & ABILITY_FLYING) ||
            (battle_units->abilities & ABILITY_NON_CORPOREAL))
            continue;
        if (Roll_Die(4) == 1) {
            unit = garrison[i];
            if (unit_list[unit].hero_idx > -1) {
                for (j = 0; j < NUM_HERO_ITEMS; j++) {
                    if (wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] > -1) {
                        items[*item_count] = wizard_records[unit_list[unit].owner]
                            .heroes[unit_list[unit].hero_idx].items[j];
                        *item_count = *item_count + 1;
                    }
                    wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] = -1;
                }
            }
            Remove_Unit(garrison[i], REMOVE_KILLED);
        }
    }
    Undo_Space_To_Mark(screen_space);
    for (i = 0; i < NUM_BUILDINGS; i++) destroyed[i] = 0;
    Damage_City(city, 0, 15, destroyed);
    num_destroyed = 0;
    for (i = 0; i < NUM_BUILDINGS; i++) {
        if (destroyed[i] > 0) num_destroyed++;
    }
    if (city_list[city].owner == PLAYER_HUMAN) {
        for (j = 0; j < NUM_BUILDINGS; j++) {
            if (destroyed[j] > 0 && destroyed_buildings_count < MAX_REPORT_ITEMS) {
                destroyed_buildings[destroyed_buildings_count].city = city;
                destroyed_buildings[destroyed_buildings_count].building = destroyed[j];
                destroyed_buildings_count++;
            }
        }
    }
    return num_destroyed;
}

/*
 * Nature's Wrath strikes caster, who cast a Chaos or Death spell: after a shaking "Nature's Wrath
 * strikes" message, each garrison unit of its cities that neither flies nor is Non-Corporeal dies
 * on a 15% roll, its hero's items going back to caster, and each building falls on a 5% roll.
 */
void far Apply_Natures_Wrath(int caster)
{
    int i;
    int garrison_count;
    int num_items;
    int garrison[MAX_STACK_UNITS];
    int destroyed[NUM_BUILDINGS];
    int items[MAX_HIRED_HEROES * NUM_HERO_ITEMS];
    int k;
    int j;

    ai_refresh_needed = 1;
    Fade_Music_And_Stop_Sound();
    spell_music = Load_LBX_Entry_Into_Space("music", MUSIC_GLOBAL_ENCHANTMENT + GLOBAL_NATURES_WRATH, music_buf);
    if (settings.background_music == 1) Play_Music_Or_Sound(spell_music);
    strcpy(message_buffer, "Nature's Wrath strikes ");
    strcat(message_buffer, caster == PLAYER_HUMAN ? "you" : wizard_records[caster].name);
    Reset_Screen_Space();
    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 8));
    spell_animation = Append_LBX_Entry_To_Space("Specfx", 23, screen_space);
    portrait_frame_picture = Append_LBX_Entry_To_Space("BACKGRND", 18, screen_space);
    Load_Spell_Sound(SPELL_EARTHQUAKE);
    if (spell_sound != -1) Play_Music_Or_Sound(spell_sound);
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Redraw_Main_Screen();
    Draw_Picture(58, 33, portrait_frame_picture);
    Draw_Picture(68, 41, spell_animation);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Outline(5, 0, 0, 0);
    Draw_Wrapped_Text(45, 166, 152, message_buffer, ALIGN_CENTER);
    Save_Back_Page_To_Page_2();
    Show_Back_Page();
    Clear_Controls();
    k = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);  /* a click anywhere ends the message */
    for (i = 0; i < 120 && Get_Input() == 0; i++) {
        if (i < 16) {  /* the screen shakes for the first 16 frames */
            Draw_Screen_Shake_Frame(Roll_Die(4) + 1, Roll_Die(3) + 1);
        } else {
            Set_Draw_To_Back_Page();
            Reset_Map_Draw();
            Redraw_Main_Screen();
            Draw_Picture(58, 33, portrait_frame_picture);
            Draw_Picture(68, 41, spell_animation);
            Set_Text_Shadow_Color(0);
            Set_Font_Style_Outline(5, 0, 0, 0);
            Draw_Wrapped_Text(45, 166, 152, message_buffer, ALIGN_CENTER);
        }
        Show_Back_Page();
    }
    for (i = 0; i < city_count; i++) {
        num_items = 0;
        if (city_list[i].owner == caster) {
            List_City_Garrison(i, &garrison_count, garrison);
            for (k = 0; k < garrison_count; k++) {
                Load_Battle_Unit(garrison[k], battle_units);
                if ((battle_units->movement_flags & ABILITY_FLYING) ||
                    (battle_units->abilities & ABILITY_NON_CORPOREAL))
                    continue;
                if (Roll_Die(100) > 15) continue;
                if (unit_list[garrison[k]].hero_idx > -1) {
                    for (j = 0; j < NUM_HERO_ITEMS; j++) {
                        if (wizard_records[unit_list[garrison[k]].owner]
                            .heroes[unit_list[garrison[k]].hero_idx].items[j] > -1) {
                            items[num_items] = wizard_records[unit_list[garrison[k]].owner]
                                .heroes[unit_list[garrison[k]].hero_idx].items[j];
                            num_items++;
                        }
                        /* BUG: when the Chosen is slain, a magic item (item 0) is destroyed, whoever
                           holds it. The emptied slots are set to 0, an item, not to -1, and
                           Remove_Unit destroys the Chosen's items. Fixed in CP 1.60 (W618FIX). */
                        wizard_records[unit_list[garrison[k]].owner]
                            .heroes[unit_list[garrison[k]].hero_idx].items[j] = 0;
                    }
                }
                Remove_Unit(garrison[k], REMOVE_KILLED);
            }
            for (k = 0; k < NUM_BUILDINGS; k++) destroyed[k] = 0;
            /* BUG: Nature's Wrath spares the city after an outpost of the caster's in city_list.
               Damage_City razes an outpost, moving the later cities down, and the loop goes on past
               the one now in its place. */
            Damage_City(i, 0, 5, destroyed);
            if (city_list[i].owner == PLAYER_HUMAN) {
                for (j = 0; j < NUM_BUILDINGS; j++) {
                    if (destroyed[j] > 0 && destroyed_buildings_count < MAX_REPORT_ITEMS) {
                        destroyed_buildings[destroyed_buildings_count].city = i;
                        destroyed_buildings[destroyed_buildings_count].building = destroyed[j];
                        destroyed_buildings_count++;
                    }
                }
            }
        }
        /* for every city, the caster's or not: with no items Give_Items_To_Player does nothing */
        found_items_at_square = 1;
        found_items_x = city_list[i].x;
        found_items_y = city_list[i].y;
        found_items_plane = city_list[i].plane;
        Give_Items_To_Player(caster, num_items, items);
    }
    Fade_Music_And_Stop_Sound();
    Play_Background_Music();
}
