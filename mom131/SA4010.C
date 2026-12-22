#include "MOM.H"
int ai_refresh_needed; /* 1: the spell just cast reused the scratch memory or changed units; AI rebuilds its tables */
char g_C9F2[2];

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
    int items[18];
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
    Give_Slain_Hero_Items(owner, num_items, items);
}
/*
 * Strikes an overland unit with a damage spell, as Call the Void, Chaos Rift or Meteor Storm do, at
 * strength (0: the spell's own); Regeneration takes no harm. A slain hero's items go to items[*num_items].
 */
void far Strike_Unit_With_Spell(int unit, int spell, int *num_items, int *items, int strength)
{
    int i;
    int j;
    int damage[3];
    int total_damage;
    unsigned long enchantments;

    ai_refresh_needed = 1;
    for (i = 0; i < 3; i++) damage[i] = 0;
    /* a lone battle unit in the scratch memory, so that the combat routines can roll its damage */
    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 8));
    holy_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 3));
    for (i = 0; i < num_players; i++) holy_bonus[i] = 0;
    Load_Battle_Unit(unit, battle_units);
    Roll_Spell_Damage(spell, 0, damage, strength);
    enchantments = battle_units->combat_enchantments | unit_list[unit].enchantments | battle_units->item_enchantments;
    if ((enchantments & 0x40) || (battle_units->abilities & 0x2000)) damage[0] = 0;  /* Regeneration */
    total_damage = 0;
    for (j = 0; j < 3; j++) total_damage += damage[j];
    total_damage += battle_units->front_figure_damage;
    battle_units->figures -= total_damage / battle_units->hit_points;
    battle_units->front_figure_damage = total_damage % battle_units->hit_points;
    if (battle_units->figures <= 0) {
        if (unit_list[unit].hero_idx > -1) {
            for (j = 0; j < 3; j++) {
                if (wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] > -1) {
                    items[*num_items] = wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j];
                    *num_items = *num_items + 1;
                }
                /* BUG: 0 is an item, not an empty slot (-1); when the Chosen dies, Remove_Unit destroys
                   its "items" and so wipes out item 0, whoever holds it */
                wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] = 0;
            }
        }
        Remove_Unit(unit, 0);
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
    int damage[3];
    int items[18];
    int i;
    int j;

    ai_refresh_needed = 1;
    Mark_Space(screen_space);
    /* a lone battle unit in the scratch memory, so that the combat routines can roll its resistance */
    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 8));
    num_items = 0;
    resist_modifier = 0;
    if (spell == 0xBB) resist_modifier = -1;  /* Black Wind */
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x != x) continue;
        if (unit_list[i].y != y) continue;
        if (unit_list[i].plane != plane) continue;
        owner = unit_list[i].owner;
        for (j = 0; j < 3; j++) damage[j] = 0;
        Load_Battle_Unit(i, battle_units);
        for (j = 0; j < battle_units->figures; j++) {
            failed_by = Roll_Resist(*battle_units, resist_modifier, spell_data[spell].realm);
            if (failed_by > 0) damage[0] += battle_units->hit_points;
        }
        Apply_Battle_Unit_Damage(0, damage);
        unit_list[i].damage = unit_list[i].damage + damage[0];
        if (battle_units->status <= 0) continue;  /* still alive */
        if (unit_list[i].hero_idx > -1) {
            for (j = 0; j < 3; j++) {
                if (wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] > -1) {
                    items[num_items] = wizard_records[owner].heroes[unit_list[i].hero_idx].items[j];
                    num_items++;
                }
                /* BUG: 0 is an item, not an empty slot (-1); when the Chosen dies, Remove_Unit destroys
                   its "items" and so wipes out item 0, whoever holds it */
                wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] = 0;
            }
        }
        Remove_Unit(i, 0);
    }
    Undo_Space_To_Mark(screen_space);
    found_items_at_square = 1;
    found_items_x = x;
    found_items_y = y;
    found_items_plane = plane;
    Give_Slain_Hero_Items(owner, num_items, items);
}

/*
 * Picks a city (Pick_Spell_Target for player 0, else AI_Pick_City_Spell_Target) for spell 0x77; if Spell_Passes_City_Defenses allows it,
 * shows Play_Overland_Spell_Animation at the city where seen, runs Apply_Call_The_Void, City_Attack_Spell_Relations.
 */
int far FUN_A471B(int p)
{
    int c;
    int a;
    int b;
    int r;
    int d;
    int e;

    ai_refresh_needed = 1;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (p == 0) r = Pick_Spell_Target(6, &c, &a, &b, &d, &e, "Call the Void");
    else r = AI_Pick_City_Spell_Target(6, &c, 0x77, p);
    if (r == 1) r = Spell_Passes_City_Defenses(0x77, c, p, 1);
    if (r == 1) {
        if (p == 0 || city_list[c].owner == 0 ||
            square_explored[city_list[c].plane][city_list[c].y][city_list[c].x] != 0) {
            ai_refresh_needed = 1;
            Load_Spell_Sound(0x77);
            Load_Spell_Animation(0x77);
            Play_Overland_Spell_Animation(city_list[c].x, city_list[c].y, city_list[c].plane);
        }
        Undo_Space_To_Mark(screen_space);
        Apply_Call_The_Void(c);
        Redraw_And_Show_Main_Screen();
        City_Attack_Spell_Relations(p, 0x77, c);
    }
    return r;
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
    int garrison[9];
    int destroyed[36];
    int i;
    int j;

    for (i = city_list[city].x - 2; i <= city_list[city].x + 2; i++) {
        if (i < 0) wrapped_x = i + 60;
        /* BUG: should be i >= 60; for a city in the last two columns, column 60 is left
           unwrapped and corrupts the westmost square of the row below instead */
        else if (i > 60) wrapped_x = i - 60;
        else wrapped_x = i;
        for (j = city_list[city].y - 2; j <= city_list[city].y + 2; j++) {
            /* BUG: should be j >= 40; for a city in the two southmost rows, row 40 lies past the
               plane, so Myrror's north edge (from Arcanus) or memory past the map gets corrupted */
            if (j < 0 || j > 40) continue;
            if (Roll_Die(2) != 1) continue;
            if (Square_Is_Sailable(wrapped_x, j, city_list[city].plane) != 1)
                square_flags[city_list[city].plane][j][wrapped_x] = square_flags[city_list[city].plane][j][wrapped_x] | 0x20;  /* Corruption */
        }
    }
    List_City_Garrison(city, &garrison_count, garrison);
    if (garrison_count > 0) Strike_Group_With_Spell(garrison[0], 0x77);  /* Call the Void */
    for (i = 0; i < 36; i++) destroyed[i] = 0;
    j = 0;  /* the people lost */
    for (i = 0; i < city_list[city].population - 1; i++) {
        if (Roll_Die(2) == 1) j++;
    }
    Damage_City(city, j, 50, destroyed);
    num_destroyed = 0;
    for (i = 0; i < 36; i++) {
        if (destroyed[i] > 0) num_destroyed++;
    }
    if (city_list[city].owner == 0) {
        for (j = 0; j < 36; j++) {
            if (destroyed[j] > 0 && destroyed_buildings_count < 20) {
                destroyed_buildings[destroyed_buildings_count].city = city;
                destroyed_buildings[destroyed_buildings_count].building = destroyed[j];
                destroyed_buildings_count++;
            }
        }
    }
    return num_destroyed;
}

/*
 * Whether caster's overland spell gets through city's defences: Consecration bars Death and Chaos,
 * each Spell Ward its realm, and Nightshade (100 strength each) may dispel it. Returns 1 if it gets
 * through, else 0; with show_message, Show_Overland_Fizzle_Message tells of each defence that stops it.
 */
int far Spell_Passes_City_Defenses(int spell, int city, int caster, int show_message)
{
    int passes;
    int chance;

    /* realms: 0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death */
    passes = 1;
    if ((signed char)city_list[city].city_spells[0x59 - 0x43] > 0 &&
        (spell_data[spell].realm == 4 || spell_data[spell].realm == 2)) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Consecration");
        passes = 0;
    }
    if ((signed char)city_list[city].city_spells[0x50 - 0x43] > 0 && spell_data[spell].realm == 4) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Death Ward");
        passes = 0;
    }
    if ((signed char)city_list[city].city_spells[0x4F - 0x43] > 0 && spell_data[spell].realm == 3) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Life Ward");
        passes = 0;
    }
    if ((signed char)city_list[city].city_spells[0x4C - 0x43] > 0 && spell_data[spell].realm == 0) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Nature Ward");
        passes = 0;
    }
    if ((signed char)city_list[city].city_spells[0x4E - 0x43] > 0 && spell_data[spell].realm == 2) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Chaos Ward");
        passes = 0;
    }
    if ((signed char)city_list[city].city_spells[0x4D - 0x43] > 0 && spell_data[spell].realm == 1) {
        if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Sorcery Ward");
        passes = 0;
    }
    /* the city's Nightshades, counted in this byte, dispel at 250 * strength / (cost + strength) in 250 */
    if ((signed char)city_list[city].city_spells[0x5C - 0x43] > 0) {
        chance = Cost_Against_Dispel(wizard_records[caster].casting_cost, caster, spell_data[spell].realm) +
                 (signed char)city_list[city].city_spells[0x5C - 0x43] * 100;
        chance = 25000L * (signed char)city_list[city].city_spells[0x5C - 0x43] / chance;
        if (Roll_Die(250) <= chance) {
            if (show_message) Show_Overland_Fizzle_Message(caster, city_list[city].owner, spell, "Nightshade");
            passes = 0;
        }
    }
    return passes;
}

/*
 * Chaos Channels: gives the unit a random one of Demon Wings (mutation 8; not to a type that flies
 * or sails), Fire Breath (0x10; only with no ranged attack or a Thrown one of at most 3) or Demon Skin (4).
 */
void far Apply_Chaos_Channels(int unit)
{
    int type;
    int gift;

    gift = -1;
    type = unit_list[unit].unit_type;
    while (gift == -1) {
        gift = Roll_Die(3) - 1;
        if (gift == 0 && ((unit_types[type].movement_flags & 8) || (unit_types[type].movement_flags & 2))) gift = -1;
        if (gift == 1 && (unit_types[type].range > 3 ||
                          (unit_types[type].ranged_attack_type != -1 && unit_types[type].ranged_attack_type != 100))) gift = -1;
    }
    switch (gift) {
    case 0: unit_list[unit].mutations = unit_list[unit].mutations | 8; break;     /* Demon Wings */
    case 1: unit_list[unit].mutations = unit_list[unit].mutations | 0x10; break;  /* Fire Breath */
    case 2: unit_list[unit].mutations = unit_list[unit].mutations | 4; break;     /* Demon Skin */
    }
}

/*
 * Picks a unit for spell 0x5D (Pick_Spell_Target for player 0, re-asking with message 0x1D while its
 * type's unit_types f_1E has bit 1 or its f_17 has 0x3C; else AI_Pick_Unit_Spell_Target), then Apply_Chaos_Channels.
 */
int far FUN_A4EEE(int p)
{
    int again;
    int unit;
    int a;
    int b;
    int c;
    int d;
    int r;

    if (p == 0) {
        again = 0;
    retry:
        if (again == 1) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1D, 1, 0x96);
            Show_Warning(message_buffer);
        }
        again = 1;
        r = Pick_Spell_Target(0, &unit, &a, &b, &c, &d, "Chaos Channels");
        if (r == 1) {
            if (unit_types[unit_list[unit].unit_type].abilities & 1) goto retry;
            if (unit_list[unit].mutations & 0x3C) goto retry;
        }
    } else {
        r = AI_Pick_Unit_Spell_Target(0, &unit, 0x5D, p);
    }
    if (r == 1) {
        if (p == 0) {
            Reset_Screen_Space();
            Mark_Space(screen_space);
            ai_refresh_needed = 1;
            Load_Spell_Sound(0x5D);
            Load_Spell_Animation(0x5D);
            Play_Overland_Spell_Animation(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        Apply_Chaos_Channels(unit);
    }
    return r;
}

/*
 * Picks a magic_nodes node for spell 0xBA (Pick_Spell_Target for player 0, re-asking with message
 * 0x1E/0x1F/0x20 if f_2E bit 1, unowned or own; else AI_Pick_Warp_Node_Target), shows it if seen, sets f_2E bit
 * 1.
 */
int far FUN_A5052(int p)
{
    int node;
    int d;
    int c;
    int b;
    int a;
    int done;
    int r;

    if (p == 0) {
        Reset_Screen_Space();
        Mark_Space(screen_space);
        done = 0;
        r = 1;
        while (done == 0 && r == 1) {
            r = Pick_Spell_Target(7, &node, &d, &c, &b, &a, "Warp Node");
            if (r == 1) {
                if (magic_nodes[node].f_2E & 1) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1E, 1, 0x96);
                    Show_Warning(message_buffer);
                } else if (magic_nodes[node].owner == -1) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1F, 1, 0x96);
                    Show_Warning(message_buffer);
                } else if (magic_nodes[node].owner == 0) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x20, 1, 0x96);
                    Show_Warning(message_buffer);
                } else {
                    done = 1;
                }
            }
        }
    } else {
        r = AI_Pick_Warp_Node_Target(&node, 0xBA);
    }
    if (r == 1) {
        if (p == 0 || magic_nodes[node].owner == 0 ||
            (enemy_spells == 1 &&
             square_explored[magic_nodes[node].plane][magic_nodes[node].y][magic_nodes[node].x] != 0 &&
             wizard_records[0].enchantments[22] > 0)) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(0xBA);
            Load_Spell_Animation(0xBA);
            Play_Overland_Spell_Animation(magic_nodes[node].x, magic_nodes[node].y, magic_nodes[node].plane);
            Undo_Space_To_Mark(screen_space);
        }
        magic_nodes[node].f_2E = magic_nodes[node].f_2E | 1;
        Redraw_And_Show_Main_Screen();
    }
    return r;
}

/*
 * Picks a stack for spell 0x44 (Pick_Spell_Target for player 0, until one unit lacks f_17 0xC0; else
 * AI_Pick_Square_Spell_Target); if no city there blocks it via Spell_Passes_City_Defenses, sets f_17 0x40, f_08 = 0, f_07 = 1.
 */
int far FUN_A52C7(int p)
{
    int x;
    int y;
    int plane;
    int d;
    int e;
    int own;
    int ok;
    int hit;
    int i;
    int r;

    own = 0;
    if (p == 0) {
        ok = 0;
        r = 1;
        while (r == 1 && ok == 0) {
            r = Pick_Spell_Target(3, &x, &y, &plane, &d, &e, "Stasis");
            if (r == 1) {
                hit = 0;
                if ((unit_list[x].mutations & 0xC0) == 0) {
                    ok = 1;
                } else {
                    for (i = 0; i < unit_count && hit == 0; i++) {
                        if (unit_list[i].x == unit_list[x].x &&
                            unit_list[i].y == unit_list[x].y &&
                            unit_list[i].plane == unit_list[x].plane) {
                            if ((unit_list[i].mutations & 0xC0) == 0) ok = 1;
                            hit = 1;
                        }
                    }
                }
            }
        }
        y = unit_list[x].y;
        plane = unit_list[x].plane;
        x = unit_list[x].x;
    } else {
        r = AI_Pick_Square_Spell_Target(3, &x, &y, &plane, 0x44, p);
    }
    if (r == 1) {
        for (i = 0; i < city_count; i++) {
            if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane)
                r = Spell_Passes_City_Defenses(0x44, i, p, 1);
        }
        if (r == 1) {
            Reset_Screen_Space();
            ai_refresh_needed = 1;
            Mark_Space(screen_space);
            battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 8));
            for (i = 0; i < unit_count; i++) {
                if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
                    if (unit_list[i].owner == 0) own = 1;
                    unit_list[i].mutations = unit_list[i].mutations | 0x40;
                    unit_list[i].moves = 0;
                    unit_list[i].finished = 1;
                }
            }
            Undo_Space_To_Mark(screen_space);
        }
        if (p == 0 || unit_list[x].owner == 0 || Square_Is_Visible(x, y, plane) == 0) {
            Load_Spell_Sound(0x44);
            Load_Spell_Animation(0x44);
            Play_Overland_Spell_Animation(x, y, plane);
            Redraw_And_Show_Main_Screen();
        }
    }
    return r;
}

/*
 * Picks a stack for spell 0x13 (Pick_Spell_Target for player 0, else AI_Pick_Square_Spell_Target), shows it if seen, and
 * clears f_11 of each unit there whose unit_types f_0D is not 20 and f_17 lacks 0x20.
 */
int far FUN_A5602(int p)
{
    int x;
    int y;
    int plane;
    int d;
    int e;
    int r;
    int i;

    if (p == 0) r = Pick_Spell_Target(1, &x, &y, &plane, &d, &e, "Nature's Cures");
    else r = AI_Pick_Square_Spell_Target(1, &x, &y, &plane, 0x13, p);
    y = unit_list[x].y;
    plane = unit_list[x].plane;
    x = unit_list[x].x;
    if (r == 1) {
        if (p == 0 || Square_Is_Visible(unit_list[x].x, unit_list[x].y, unit_list[x].plane) != 0) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(0x13);
            Load_Spell_Animation(0x13);
            Play_Overland_Spell_Animation(x, y, plane);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane &&
                unit_types[unit_list[i].unit_type].race != 20 && (unit_list[i].mutations & 0x20) == 0)
                unit_list[i].damage = 0;
        }
    }
    return r;
}

/*
 * Picks a city for spell 0x1C (Pick_Spell_Target for player 0, re-asking with message 0x21 at the
 * wizard_fortresses spot; else AI_Pick_City_Spell_Target), moves p's wizard_fortresses spot (and wizard_records
 * f_2E..f_32 if equal) there.
 */
int far FUN_A57CE(int p)
{
    int c;
    int a;
    int b;
    int d;
    int e;
    int r;
    int done;

    if (p == 0) {
        done = 0;
        r = 1;
        while (done == 0 && r == 1) {
            r = Pick_Spell_Target(5, &c, &a, &b, &d, &e, "Move Fortress");
            if (r == 1) {
                if (city_list[c].x == wizard_fortresses->x && wizard_fortresses->y == city_list[c].y &&
                    wizard_fortresses->plane == city_list[c].plane) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x21, 1, 0x96);
                    Show_Warning(message_buffer);
                } else {
                    done = 1;
                }
            }
        }
    } else {
        r = AI_Pick_City_Spell_Target(5, &c, 0x1C, p);
    }
    if (r == 1) {
        if (p == 0 || city_list[c].owner == 0 ||
            (enemy_spells == 1 &&
             square_explored[city_list[c].plane][city_list[c].y][city_list[c].x] != 0 &&
             wizard_records[0].enchantments[22] > 0)) {
            ai_refresh_needed = 1;
            Open_City_Spell_View(c, 0x1C, p);
        }
        if (wizard_fortresses[p].x == wizard_records[p].summoning_circle_x && wizard_fortresses[p].y == wizard_records[p].summoning_circle_y &&
            wizard_fortresses[p].plane == wizard_records[p].summoning_circle_plane) {
            wizard_records[p].summoning_circle_x = city_list[c].x;
            wizard_records[p].summoning_circle_y = city_list[c].y;
            wizard_records[p].summoning_circle_plane = city_list[c].plane;
        }
        wizard_fortresses[p].x = city_list[c].x;
        wizard_fortresses[p].y = city_list[c].y;
        wizard_fortresses[p].plane = city_list[c].plane;
        wizard_records[p].capital_race = city_list[c].race;
        if (p == 0 || city_list[c].owner == 0 ||
            (enemy_spells == 1 &&
             square_explored[city_list[c].plane][city_list[c].y][city_list[c].x] != 0 &&
             wizard_records[0].enchantments[22] > 0)) {
            Run_City_Spell_View(c, 0x1C, p);
            Undo_Space_To_Mark(screen_space);
        }
    }
    return r;
}

/*
 * Picks a city for spell 0x1A (Pick_Spell_Target for player 0, else AI_Pick_City_Spell_Target), runs Apply_Earthquake on it
 * between Open_City_Spell_View/Run_City_Spell_View where seen (f_14 held at its old value meanwhile), then Give_Slain_Hero_Items.
 */
int far FUN_A5B60(int p)
{
    int c;
    int a;
    int b;
    int d;
    int e;
    int r;
    int count;
    int pop;
    int left;
    int list[18];

    if (p == 0) r = Pick_Spell_Target(6, &c, &a, &b, &d, &e, "Earthquake");
    else r = AI_Pick_City_Spell_Target(6, &c, 0x1A, p);
    if (r == 1) {
        if (p == 0 || city_list[c].owner == 0 ||
            (enemy_spells == 1 &&
             square_explored[city_list[c].plane][city_list[c].y][city_list[c].x] != 0 &&
             wizard_records[0].enchantments[22] > 0)) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Open_City_Spell_View(c, 0x1A, p);
        }
        pop = city_list[c].population;
        Apply_Earthquake(c, &count, list);
        left = city_list[c].population;
        city_list[c].population = pop;
        City_Attack_Spell_Relations(p, 0x1A, c);
        if (p == 0 || city_list[c].owner == 0 ||
            (enemy_spells == 1 &&
             square_explored[city_list[c].plane][city_list[c].y][city_list[c].x] != 0 &&
             wizard_records[0].enchantments[22] > 0)) {
            Run_City_Spell_View(c, 0x1A, p);
            Undo_Space_To_Mark(screen_space);
        }
        city_list[c].population = left;
        found_items_at_square = 1;
        found_items_x = city_list[c].x;
        found_items_y = city_list[c].y;
        found_items_plane = city_list[c].plane;
        Give_Slain_Hero_Items(city_list[c].owner, count, list);
    }
    return r;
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
    int garrison[9];
    int destroyed[36];
    int i;
    int j;

    ai_refresh_needed = 1;
    Mark_Space(screen_space);
    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 8));
    List_City_Garrison(city, &garrison_count, garrison);
    *item_count = 0;
    for (i = 0; i < garrison_count; i++) {
        Load_Battle_Unit(garrison[i], battle_units);
        /* flying (movement flag 8) or Non-Corporeal (ability 0x800) units are spared */
        if ((battle_units->movement_flags & 8) || (battle_units->abilities & 0x800)) continue;
        if (Roll_Die(4) == 1) {
            unit = garrison[i];
            if (unit_list[unit].hero_idx > -1) {
                for (j = 0; j < 3; j++) {
                    if (wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] > -1) {
                        items[*item_count] = wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j];
                        *item_count = *item_count + 1;
                    }
                    wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[j] = -1;
                }
            }
            Remove_Unit(garrison[i], 0);
        }
    }
    Undo_Space_To_Mark(screen_space);
    for (i = 0; i < 36; i++) destroyed[i] = 0;
    Damage_City(city, 0, 15, destroyed);
    num_destroyed = 0;
    for (i = 0; i < 36; i++) {
        if (destroyed[i] > 0) num_destroyed++;
    }
    if (city_list[city].owner == 0) {
        for (j = 0; j < 36; j++) {
            if (destroyed[j] > 0 && destroyed_buildings_count < 20) {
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
    int garrison[9];
    int destroyed[36];
    int items[18];
    int k;
    int j;

    ai_refresh_needed = 1;
    Fade_Music_And_Stop_Sound();
    spell_music = Load_LBX_Entry_Into_Space("music", 0x1B, music_buf);
    if (background_music == 1) Play_Music_Or_Sound(spell_music);
    strcpy(message_buffer, "Nature's Wrath strikes ");
    strcat(message_buffer, caster == 0 ? "you" : wizard_records[caster].name);
    Reset_Screen_Space();
    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 8));
    spell_animation = Append_LBX_Entry_To_Space("Specfx", 0x17, screen_space);
    portrait_frame_picture = Append_LBX_Entry_To_Space("BACKGRND", 0x12, screen_space);
    Load_Spell_Sound(0x1A);
    if (spell_sound != -1) Play_Music_Or_Sound(spell_sound);
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Redraw_Main_Screen();
    Draw_Picture(0x3A, 0x21, portrait_frame_picture);
    Draw_Picture(0x44, 0x29, spell_animation);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Outline(5, 0, 0, 0);
    Draw_Wrapped_Text(0x2D, 0xA6, 0x98, message_buffer, 2);
    Save_Back_Page_To_Page_2();
    Show_Back_Page();
    Clear_Controls();
    k = Add_Click_Area(0, 0, 0x13F, 0xC7, "", -1);  /* a click anywhere ends the message */
    for (i = 0; i < 120 && Get_Input() == 0; i++) {
        if (i < 16) {  /* the screen shakes for the first 16 frames */
            Draw_Screen_Shake_Frame(Roll_Die(4) + 1, Roll_Die(3) + 1);
        } else {
            Set_Draw_To_Back_Page();
            Reset_Map_Draw();
            Redraw_Main_Screen();
            Draw_Picture(0x3A, 0x21, portrait_frame_picture);
            Draw_Picture(0x44, 0x29, spell_animation);
            Set_Text_Shadow_Color(0);
            Set_Font_Style_Outline(5, 0, 0, 0);
            Draw_Wrapped_Text(0x2D, 0xA6, 0x98, message_buffer, 2);
        }
        Show_Back_Page();
    }
    for (i = 0; i < city_count; i++) {
        num_items = 0;
        if (city_list[i].owner == caster) {
            List_City_Garrison(i, &garrison_count, garrison);
            for (k = 0; k < garrison_count; k++) {
                Load_Battle_Unit(garrison[k], battle_units);
                /* flying (movement flag 8) or Non-Corporeal (ability 0x800) units are spared */
                if ((battle_units->movement_flags & 8) || (battle_units->abilities & 0x800)) continue;
                if (Roll_Die(100) > 15) continue;
                if (unit_list[garrison[k]].hero_idx > -1) {
                    for (j = 0; j < 3; j++) {
                        if (wizard_records[unit_list[garrison[k]].owner].heroes[unit_list[garrison[k]].hero_idx].items[j] > -1) {
                            items[num_items] = wizard_records[unit_list[garrison[k]].owner].heroes[unit_list[garrison[k]].hero_idx].items[j];
                            num_items++;
                        }
                        /* BUG: 0 is an item, not an empty slot (-1); when the Chosen dies, Remove_Unit destroys
                           its "items" and so wipes out item 0, whoever holds it */
                        wizard_records[unit_list[garrison[k]].owner].heroes[unit_list[garrison[k]].hero_idx].items[j] = 0;
                    }
                }
                Remove_Unit(garrison[k], 0);
            }
            for (k = 0; k < 36; k++) destroyed[k] = 0;
            Damage_City(i, 0, 5, destroyed);
            if (city_list[i].owner == 0) {
                for (j = 0; j < 36; j++) {
                    if (destroyed[j] > 0 && destroyed_buildings_count < 20) {
                        destroyed_buildings[destroyed_buildings_count].city = i;
                        destroyed_buildings[destroyed_buildings_count].building = destroyed[j];
                        destroyed_buildings_count++;
                    }
                }
            }
        }
        /* for every city, the caster's or not: with no items Give_Slain_Hero_Items does nothing */
        found_items_at_square = 1;
        found_items_x = city_list[i].x;
        found_items_y = city_list[i].y;
        found_items_plane = city_list[i].plane;
        Give_Slain_Hero_Items(caster, num_items, items);
    }
    Fade_Music_And_Stop_Sound();
    Play_Background_Music();
}


