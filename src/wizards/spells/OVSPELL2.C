/*
 * Overland spells, second part: Death Wish, Great Unsummoning, Black Wind, Drain Power, Subversion and
 * Spell Binding, those that change the terrain, Word of Recall, Enchant Road, Spell Ward, Consecration
 * and Nature Awareness.
 */
#include "GLOBALS.H"

/* Sets a hero's three item slots (ITEM_SLOT_ constants) from its unit type's slot kind (a HERO_SLOTS_
   constant). */
void far Set_Hero_Item_Slots(int unit_type, int *item_slots)
{
    if (unit_types[unit_type].building_2_or_slots == HERO_SLOTS_SWORD_OR_STAVE) {
        item_slots[0] = ITEM_SLOT_SWORD_OR_STAVE;
        item_slots[1] = ITEM_SLOT_ARMOR;
        item_slots[2] = ITEM_SLOT_MISC;
    } else if (unit_types[unit_type].building_2_or_slots == HERO_SLOTS_STAVE) {
        item_slots[0] = ITEM_SLOT_STAVE;
        item_slots[1] = ITEM_SLOT_MISC;
        item_slots[2] = ITEM_SLOT_MISC;
    } else if (unit_types[unit_type].building_2_or_slots == HERO_SLOTS_BOW) {
        item_slots[0] = ITEM_SLOT_BOW;
        item_slots[1] = ITEM_SLOT_ARMOR;
        item_slots[2] = ITEM_SLOT_MISC;
    } else {
        item_slots[0] = ITEM_SLOT_SWORD;
        item_slots[1] = ITEM_SLOT_ARMOR;
        item_slots[2] = ITEM_SLOT_MISC;
    }
}

/*
 * Death Wish: every unit not the caster's and not fantastic must Resist (Death) or die,
 * except in cities whose defenses stop the spell; a slain hero's items go back to its owner.
 */
int far Cast_Death_Wish(int player)
{
    char *in_reach;        /* per unit_list unit: 1 unless it stands in a city the spell cannot enter */
    int num_garrison;
    int passes;
    int owner;
    int num_items;
    int items[NUM_HERO_ITEMS];
    int garrison[MAX_STACK_UNITS];
    int i;
    int j;

    Run_Global_Spell_Screen(player, SPELL_DEATH_WISH);
    in_reach = Near_Allocate_First(unit_count);
    for (j = 0; j < unit_count; j++) {
        in_reach[j] = 1;
    }
    for (i = 0; i < city_count; i++) {
        passes = Spell_Passes_City_Defenses(SPELL_DEATH_WISH, i, player, 0);
        if (passes == 0) {
            List_City_Garrison(i, &num_garrison, garrison);
            for (j = 0; j < num_garrison; j++) {
                in_reach[garrison[j]] = 0;
            }
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (in_reach[i] != 1) continue;
        Load_Battle_Unit(i, battle_unit);
        if (battle_unit->owner == player) continue;
        if (battle_unit->abilities & ABILITY_FANTASTIC) continue;
        num_items = 0;
        owner = unit_list[i].owner;
        if (Roll_Resist(*battle_unit, 0, REALM_DEATH) <= 0) continue;
        if (unit_list[i].hero_idx > -1) {
            for (j = 0; j < NUM_HERO_ITEMS; j++) {
                if (wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] > -1) {
                    items[num_items] = wizard_records[owner].heroes[unit_list[i].hero_idx].items[j];
                    num_items++;
                }
                /* BUG: when Death Wish slays the Chosen, item 0 is destroyed, whoever holds it.
                   The emptied slots are set to 0, an item, not -1, and Remove_Unit destroys the
                   items in the Chosen's slots. Fixed in CP 1.60 (W618FIX). */
                wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] = 0;
            }
        }
        found_items_at_square = 1;
        found_items_x = unit_list[i].x;
        found_items_y = unit_list[i].y;
        found_items_plane = unit_list[i].plane;
        Remove_Unit(i, REMOVE_KILLED);
        Give_Items_To_Player(owner, num_items, items);
    }
    /* BUG: Nature's Wrath strikes back at a Death Wish only by chance. The routine returns no
       value, so Cast_Overland_Spell's ok is whatever is left in AX, and Apply_Natures_Wrath runs
       only when that happens to be 1 */
}

/*
 * Great Unsummoning: every fantastic unit, the caster's own too, without Spell Lock must Resist
 * (Sorcery) at -3 or be unsummoned, except in cities whose defenses stop the spell.
 */
int far Cast_Great_Unsummoning(int player)
{
    char *in_reach;        /* per unit_list unit: 1 unless it stands in a city the spell cannot enter */
    int num_garrison;
    int passes;
    int num_items;
    int items[NUM_HERO_ITEMS];
    int owner;
    int garrison[MAX_STACK_UNITS];
    int i;
    int j;

    Run_Global_Spell_Screen(player, SPELL_GREAT_UNSUMMONING);
    in_reach = Near_Allocate_First(unit_count);
    for (j = 0; j < unit_count; j++) {
        in_reach[j] = 1;
    }
    for (i = 0; i < city_count; i++) {
        passes = Spell_Passes_City_Defenses(SPELL_GREAT_UNSUMMONING, i, player, 0);
        if (passes == 0) {
            List_City_Garrison(i, &num_garrison, garrison);
            for (j = 0; j < num_garrison; j++) {
                in_reach[garrison[j]] = 0;
            }
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (in_reach[i] != 1) continue;
        Load_Battle_Unit(i, battle_unit);
        if (!(battle_unit->abilities & ABILITY_FANTASTIC)) continue;
        if (unit_list[i].enchantments & ENCHANTMENT_SPELL_LOCK) continue;
        num_items = 0;
        owner = unit_list[i].owner;
        if (Roll_Resist(*battle_unit, -3, REALM_SORCERY) <= 0) continue;
        if (unit_list[i].hero_idx > -1) {
            for (j = 0; j < NUM_HERO_ITEMS; j++) {
                if (wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] > -1) {
                    items[num_items] = wizard_records[owner].heroes[unit_list[i].hero_idx].items[j];
                    num_items++;
                }
                /* BUG: when Great Unsummoning unsummons the Chosen under Black Channels (which
                   Load_Battle_Unit makes fantastic), item 0 is destroyed, whoever holds it. The
                   emptied slots are set to 0, an item, not -1, and Remove_Unit destroys the items
                   in the Chosen's slots. Fixed in CP 1.60 (W618FIX). */
                wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] = 0;
            }
            if (num_items > 0) {
                found_items_at_square = 1;
                found_items_x = unit_list[i].x;
                found_items_y = unit_list[i].y;
                found_items_plane = unit_list[i].plane;
                Give_Items_To_Player(owner, num_items, items);
            }
        }
        Remove_Unit(i, REMOVE_KILLED);
    }
    /* LATENT BUG: were Great Unsummoning a Chaos or Death spell, Nature's Wrath would strike back
       at it only by chance. The routine returns no value, so Cast_Overland_Spell's ok is whatever
       is left in AX; it reads ok only for Nature's Wrath after a Chaos or Death spell, and Great
       Unsummoning is Sorcery */
}

/*
 * Black Wind: the caster picks an enemy group (the human player on the map, a computer wizard
 * its strongest seen enemy group); unless a city there stops the spell, Apply_Black_Wind strikes
 * the group there. Returns 1 if it was cast, 0 if cancelled or stopped.
 */
int far Cast_Black_Wind(int player)
{
    int x;          /* the human player's pick is a unit until its square replaces it */
    int y;
    int plane;
    int left;       /* the target's screen position, not used */
    int top;
    int ok;
    int i;

    if (player == PLAYER_HUMAN) {
        ok = Pick_Spell_Target(TARGET_ENEMY_GROUP, &x, &y, &plane, &left, &top, "Black Wind");
        y = unit_list[x].y;
        plane = unit_list[x].plane;
        x = unit_list[x].x;
    } else {
        ok = AI_Pick_Square_Spell_Target(TARGET_ENEMY_GROUP, &x, &y, &plane, SPELL_BLACK_WIND, player);
    }
    if (ok == 1) {
        for (i = 0; i < city_count; i++) {
            if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
                ok = Spell_Passes_City_Defenses(SPELL_BLACK_WIND, i, player,
                    (city_list[i].owner == PLAYER_HUMAN || player == PLAYER_HUMAN) ? 1 : 0);
            }
        }
    }
    if (ok == 1) {
        /* BUG: the owner of unit number x, not of the group struck, takes Black Wind's relations
           penalty, and the animation also shows whenever that unit is the human player's. x is
           the target's map column by now, not a unit, here and in Change_Relations below */
        if (player == PLAYER_HUMAN || unit_list[x].owner == PLAYER_HUMAN || Square_Is_Visible(x, y, plane) != 0) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(SPELL_BLACK_WIND);
            Load_Spell_Animation(SPELL_BLACK_WIND);
            Play_Overland_Spell_Animation(x, y, plane);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        Apply_Black_Wind(x, y, plane, SPELL_BLACK_WIND);
        Change_Relations(-3, player, unit_list[x].owner, MESSAGE_WARNS_OF_ATTACKED_TROOPS, 0, x);
    }
    return ok;
}

/* Drain Power: the target wizard loses 10d20 mana, or all it has if that is less;
   returns the mana lost. */
int far Apply_Drain_Power(int target)
{
    int amount;
    int i;

    amount = 0;
    for (i = 0; i < 10; i++) {
        amount += Roll_Die(20);
    }
    if (wizard_records[target].mana < amount) {
        amount = wizard_records[target].mana;
    }
    wizard_records[target].mana -= amount;
    return amount;
}

/*
 * Earth Lore: the human player picks a square, and the whole map view, on the plane picked,
 * is explored after the spell's animation. A computer wizard's cast does nothing.
 * Returns 1 if it was cast, else 0.
 */
int far Cast_Earth_Lore(int player)
{
    int target_x;       /* only the picked square's plane is used */
    int target_y;
    int plane;
    int left;           /* the target's screen position, not used */
    int top;
    int ok;
    int wrapped_x;
    int i;
    int sound;          /* SOUNDFX entry 106, played as the spell ends, even when cancelled */
    int x;
    int y;

    ok = 0;
    if (player == PLAYER_HUMAN) {
        Reset_Screen_Space();
        Mark_Space(screen_space);
        ok = Pick_Spell_Target(TARGET_SQUARE, &target_x, &target_y, &plane, &left, &top, "Earth Lore");
    }
    sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SILENCE, screen_space);
    if (ok == 1 && player == PLAYER_HUMAN) {
        Build_Remap_Table_Range(1, 4);
        Open_EMM_Animation("specfx", 45);
        Load_Spell_Sound(SPELL_EARTH_LORE);
        if (spell_sound != -1) {
            Play_Music_Or_Sound(spell_sound);
        }
        for (i = 0; i < 22; i++) {
            Mark_Time();
            Set_Draw_To_Back_Page();
            VGA_Fill_Rectangle(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH, SCREEN_HEIGHT - 1, 0);
            Reset_Map_Draw();
            Redraw_Main_Screen();
            Draw_EMM_Animation();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
        /* the 12 by 10 map view, its columns wrapped round the world */
        for (x = map_view_x; x <= map_view_x + (MAP_VIEW_WIDTH - 1); x++) {
            if (x >= MAP_WIDTH) {
                wrapped_x = x - MAP_WIDTH;
            } else {
                wrapped_x = x;
            }
            for (y = map_view_y; y <= map_view_y + (MAP_VIEW_HEIGHT - 1); y++) {
                if (y >= MAP_HEIGHT) continue;
                Explore_Square(wrapped_x, y, plane);
                Empty_Square_Explored_Hook(wrapped_x, y, plane);
            }
        }
    }
    Play_Music_Or_Sound(sound);
    Dissolve_To_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Spell Binding: the human player picks on the Disjunction screen; a computer wizard takes a rival's
 * global enchantment with a chance of mana spent / (Cost_Against_Dispel of it + mana spent).
 */
int far Cast_Spell_Binding(int player)
{
    int enchantment;
    int wizard;
    signed char far *enchantments;
    int ok;
    int chance;

    if (player == PLAYER_HUMAN) {
        return Run_Disjunction_Screen(SPELL_SPELL_BINDING, player);
    }
    ok = AI_Pick_Enemy_Enchantment(&wizard, &enchantment, SPELL_SPELL_BINDING, player);
    if (ok != 1) return;
    /* BUG: the computer's Spell Binding does not take the enchantment it picked, which stays with
       its rival: it clears and takes some other slot, or a byte of the wizard records beyond the
       enchantments, at odds worked from some other spell. enchantment is a slot of the wizard's
       enchantments (0..23), not a spell, as the computer's Disjunction knows
       (Enchantment_To_Spell); here cost, realm and slot are those of spell 0..23, none or one of
       the first Nature spells. Fixed in CP 1.60 (W171FIX). */
    chance = Cost_Against_Dispel(spell_data[enchantment].cost, wizard, spell_data[enchantment].realm) +
        wizard_records[player].casting_cost;
    chance = (long)wizard_records[player].casting_cost * 250 / chance;
    if (Roll_Die(250) <= chance) {
        enchantments = wizard_records[wizard].enchantments;
        enchantments[spell_data[enchantment].effect.w] = 0;
        enchantments = wizard_records[player].enchantments;
        enchantments[spell_data[enchantment].effect.w] = player + 1;
    }
    /* LATENT BUG: were Spell Binding a Chaos or Death spell, Nature's Wrath would strike back at
       the computer's casting of it only by chance. The computer's path returns no value, so
       Cast_Overland_Spell's ok is whatever is left in AX; it reads ok only for Nature's Wrath
       after a Chaos or Death spell, and Spell Binding is Sorcery */
}

/*
 * Change Terrain: a picked square that is no node changes: Desert, Forest, Hills or Swamp to
 * Grasslands, Grasslands to Forest, a Volcano to a Mountain, a Mountain to Hills; shown with the
 * spell's animation when the square is seen. Returns 1 if it was cast, 0 if cancelled.
 */
int far Cast_Change_Terrain(int player)
{
    int x;
    int y;
    int plane;
    int screen_x;       /* the square's screen position in the map view */
    int screen_y;
    int done;
    int tile;
    int frames;
    int saved_view_x;
    int saved_view_y;
    int saved_plane;
    register int i;
    int ok;

    saved_view_x = map_view_x;
    saved_view_y = map_view_y;
    saved_plane = map_plane;
    ok = 1;
    if (player == PLAYER_HUMAN) {
        done = 0;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(TARGET_SQUARE, &x, &y, &plane, &screen_x, &screen_y, "Change Terrain");
            if (ok == 1) {
                if (Square_Is_Grasslands(x, y, plane) || Square_Is_Forest(x, y, plane) ||
                    Square_Is_Desert(x, y, plane) ||
                    Square_Is_Volcano(x, y, plane) || Square_Is_Hills(x, y, plane) || Square_Is_Mountain(x, y, plane) ||
                    Square_Is_Swamp(x, y, plane)) {
                    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
                    if (tile == TERRAIN_CHAOS_NODE || tile == TERRAIN_SORCERY_NODE
                        || tile == TERRAIN_NATURE_NODE) {     /* a Chaos, Sorcery or Nature node */
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NODE_NOT_CHANGED, 1,
                            MESSAGE_RECORD_SIZE);
                        Show_Warning(message_buffer);
                    } else {
                        done = 1;
                    }
                } else {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_TERRAIN_NOT_CHANGED, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(TARGET_SQUARE, &x, &y, &plane, SPELL_CHANGE_TERRAIN, player);
    }
    if (ok == 1) {
        /* BUG: with Enemy Spells off, the human player still sees a computer wizard's Change
           Terrain played out on any square they have explored. The test checks square_explored
           for another caster but not settings.enemy_spells, as the other spells' tests do. Fixed in
           CP 1.60 (W754FIX). */
        if ((player == PLAYER_HUMAN || square_explored[plane][y][x] != 0) && settings.spell_animations == 1) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(SPELL_CHANGE_TERRAIN);
            Load_Spell_Animation(SPELL_CHANGE_TERRAIN);
            for (i = 0; i < 2; i++) {
                Set_Draw_To_Back_Page();
                Redraw_Main_Screen();
                Show_Back_Page();
            }
            if (spell_sound != -1) {
                Play_Music_Or_Sound(spell_sound);
            }
            frames = Get_Picture_Frame_Count(spell_animation);
            if (frames < 12) {
                frames = 12;
            }
            Show_Square_In_Map_View(&map_view_x, &map_view_y, x, y, plane);
            map_plane = plane;
            Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            screen_x = x;
            screen_y = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &screen_x, &screen_y);
            for (i = 0; i < frames; i++) {
                Mark_Time();
                if (i == 8) {       /* the square changes at the animation's ninth frame */
                    if (Square_Is_Grasslands(x, y, plane)) {
                        Change_Square_To_Forest(x, y, plane);
                    } else if (Square_Is_Swamp(x, y, plane) || Square_Is_Forest(x, y, plane) ||
                               Square_Is_Desert(x, y, plane) || Square_Is_Hills(x, y, plane)) {
                        Change_Square_To_Grasslands(x, y, plane);
                    }
                    if (Square_Is_Volcano(x, y, plane)) {
                        Change_Square_To_Mountain(x, y, plane);
                        Count_Volcanoes();
                    } else if (Square_Is_Mountain(x, y, plane)) {
                        Change_Square_To_Hills(x, y, plane);
                    }
                }
                Set_Draw_To_Back_Page();
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Set_Picture_Frame(spell_animation, i);
                Draw_Clipped_Picture(screen_x - MAP_SQUARE_WIDTH, screen_y - MAP_SQUARE_HEIGHT, spell_animation);
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        } else {
            if (Square_Is_Grasslands(x, y, plane)) {
                Change_Square_To_Forest(x, y, plane);
            } else if (Square_Is_Swamp(x, y, plane) || Square_Is_Forest(x, y, plane) ||
                       Square_Is_Desert(x, y, plane) || Square_Is_Hills(x, y, plane)) {
                Change_Square_To_Grasslands(x, y, plane);
            }
            if (Square_Is_Volcano(x, y, plane)) {
                Change_Square_To_Mountain(x, y, plane);
                Count_Volcanoes();
            } else if (Square_Is_Mountain(x, y, plane)) {
                Change_Square_To_Hills(x, y, plane);
            }
        }
    }
    if (map_view_x != saved_view_x || map_view_y != saved_view_y || map_plane != saved_plane) {
        map_view_x = saved_view_x;
        map_view_y = saved_view_y;
        map_plane = saved_plane;
        Show_Square_In_Map_View(&map_view_x, &map_view_y, map_view_x, map_view_y, map_plane);
        Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    }
    return ok;
}

/*
 * Raise Volcano: a picked land square that is no Mountain, Hills, river or node becomes the
 * caster's Volcano; a city there, unless its defenses stop the spell, loses each building on a
 * 15% roll, and up to two cities within 2 squares count it against the caster's relations.
 * Returns 1 if it was cast, 0 if cancelled or stopped.
 */
int far Cast_Raise_Volcano(int player)
{
    int x;
    int y;
    int plane;
    int left;           /* the target's screen position, not used */
    int top;
    int ok;
    int done;
    int j;
    int human_city_near;    /* also ends the search for cities nearby */
    int nearby_cities[2];
    int num_nearby;
    int destroyed[NUM_BUILDINGS];      /* the buildings Damage_City destroys */
    int i;         /* also the picked square's tile */

    ok = 1;
    human_city_near = 0;
    if (player == PLAYER_HUMAN) {
        done = 0;
        while (done == 0 && ok == 1) {
            done = 1;
            ok = Pick_Spell_Target(TARGET_SQUARE, &x, &y, &plane, &left, &top, "Raise Volcano");
            if (ok == 1) {
                if (Square_Is_Sailable(x, y, plane)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_VOLCANO_IN_WATER, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
                if (Square_Is_Mountain(x, y, plane)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_VOLCANO_IN_MOUNTAINS, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
                if (Square_Is_Hills(x, y, plane)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_VOLCANO_IN_HILLS, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
                if (Square_Is_River(x, y, plane)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_VOLCANO_ON_RIVER, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
                i = square_terrain[plane][y][x] % NUM_TERRAINS;
                if (i == TERRAIN_CHAOS_NODE || i == TERRAIN_SORCERY_NODE || i == TERRAIN_NATURE_NODE) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_VOLCANO_ON_NODE, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(TARGET_SQUARE, &x, &y, &plane, SPELL_RAISE_VOLCANO, player);
    }
    if (ok == 1) {
        num_nearby = 0;
        for (i = 0; i < city_count && human_city_near == 0; i++) {
            /* LATENT BUG: where three or four cities stand within 2 squares of the square, Raise
               Volcano stores the third city's number past nearby_cities, over human_city_near, yet
               nothing in the game comes out otherwise. That number (2 or more) ends the loop at
               once, so no fourth is stored; human_city_near is read only as == 1, which it is just
               when the third city is the human player's, as it should be; and a fourth city of
               theirs would have explored the square, so the animation shows anyway. Nothing stops
               num_nearby passing 2, and cities may stand 4 squares apart, as at the corners of the
               5x5 area */
            if ((abs(city_list[i].x - x) <= 2 || abs(city_list[i].x - x) >= MAP_WIDTH - 2) &&
                abs(city_list[i].y - y) <= 2 && city_list[i].plane == plane) {
                nearby_cities[num_nearby] = i;
                if (city_list[i].owner == PLAYER_HUMAN) {
                    human_city_near = 1;
                }
                num_nearby++;
            }
            if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
                ok = Spell_Passes_City_Defenses(SPELL_RAISE_VOLCANO, i, player,
                    (city_list[i].owner == PLAYER_HUMAN || player == PLAYER_HUMAN) ? 1 : 0);
                if (ok == 1) {
                    /* BUG: Raise Volcano on a city of the human player's can list in the turn's
                       report buildings it did not destroy. destroyed is never zeroed, as
                       Damage_City expects, so whatever the stack held past the buildings it lists
                       is reported too */
                    /* BUG: Raise Volcano on an outpost razes it, and the relations penalty then goes to
                       the owner of the next city in the list. Damage_City removes an outpost whatever
                       the damage, moving the later cities down, but nearby_cities keeps its number. */
                    Damage_City(i, 0, 15, destroyed);
                    if (city_list[i].owner == PLAYER_HUMAN) {
                        for (j = 0; j < NUM_BUILDINGS; j++) {
                            if (destroyed[j] > 0 && destroyed_buildings_count < MAX_REPORT_ITEMS) {
                                /* BUG: the report names city number x, not the city struck,
                                   as the one that lost the building. x is the city's map
                                   column, not the city i */
                                destroyed_buildings[destroyed_buildings_count].city = x;
                                destroyed_buildings[destroyed_buildings_count].building = destroyed[j];
                                destroyed_buildings_count++;
                            }
                        }
                    }
                }
            }
        }
    }
    if (ok == 1) {
        /* BUG: with Enemy Spells off, the human player still sees a computer wizard's Raise
           Volcano played out on any square they have explored. The test checks square_explored
           for another caster but not settings.enemy_spells, as the other spells' tests do. Fixed in
           CP 1.60 (W754FIX). */
        if (player == PLAYER_HUMAN || human_city_near == 1 || square_explored[plane][y][x] != 0) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Load_Spell_Sound(SPELL_RAISE_VOLCANO);
            Load_Spell_Animation(SPELL_RAISE_VOLCANO);
            Play_Overland_Spell_Animation(x, y, plane);
        }
        Change_Square_To_Volcano(x, y, plane, player);
        Redraw_And_Show_Main_Screen();
        wizard_records[player].volcanoes++;
        Count_Volcanoes();
        if (num_nearby > 0) {
            City_Attack_Spell_Relations(player, SPELL_RAISE_VOLCANO, nearby_cities[0]);
            if (num_nearby > 1) {
                City_Attack_Spell_Relations(player, SPELL_RAISE_VOLCANO, nearby_cities[1]);
            }
        }
    }
    Redraw_And_Show_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Transmute: turns a picked square's mineral into its pair, Mithril Ore and Silver Ore, Gold Ore
 * and Iron Ore, Gems and Coal, either way. Returns 1 if it was cast, 0 if cancelled.
 */
int far Cast_Transmute(int player)
{
    int x;
    int y;
    int plane;
    int left;           /* the target's screen position, not used */
    int top;
    int done;
    register int changed;
    register int ok;

    changed = 0;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    ok = 1;
    if (player == PLAYER_HUMAN) {
        done = 0;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(TARGET_SQUARE, &x, &y, &plane, &left, &top, "Transmute");
            if (ok == 1) {

                if ((square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_COAL ||
                    (square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_IRON_ORE ||
                    (square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_SILVER_ORE ||
                    (square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_GEMS ||
                    (square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_GOLD_ORE ||
                    (square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_MITHRIL_ORE) {
                    done = 1;
                } else {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NOTHING_TO_TRANSMUTE, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(TARGET_SQUARE, &x, &y, &plane, SPELL_TRANSMUTE, player);
    }
    if (ok == 1) {
        /* seen by the human player with Enemy Spells on and Detect Magic */
        if (player == PLAYER_HUMAN || (settings.enemy_spells == 1 &&
            wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0 &&
            square_explored[plane][y][x] != 0)) {
            Load_Spell_Sound(SPELL_TRANSMUTE);
            Load_Spell_Animation(SPELL_TRANSMUTE);
            Play_Overland_Spell_Animation(x, y, plane);
        }
        /* clears the special's top four bits too */
        if ((square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_MITHRIL_ORE) {
            square_terrain_specials[plane][y][x] = 0;
            square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] | SPECIAL_SILVER_ORE;
            changed = 1;
        }
        if ((square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_GOLD_ORE) {
            square_terrain_specials[plane][y][x] = 0;
            square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] | SPECIAL_IRON_ORE;
            changed = 1;
        }
        if ((square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_GEMS) {
            square_terrain_specials[plane][y][x] = 0;
            square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] | SPECIAL_COAL;
            changed = 1;
        }
        if ((square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_COAL && changed == 0) {
            square_terrain_specials[plane][y][x] = 0;
            square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] | SPECIAL_GEMS;
            changed = 1;
        }
        if ((square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_IRON_ORE && changed == 0) {
            square_terrain_specials[plane][y][x] = 0;
            square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] | SPECIAL_GOLD_ORE;
            changed = 1;
        }
        if ((square_terrain_specials[plane][y][x] & SPECIAL_MINERAL_MASK) == SPECIAL_SILVER_ORE && changed == 0) {
            square_terrain_specials[plane][y][x] = 0;
            square_terrain_specials[plane][y][x] = square_terrain_specials[plane][y][x] | SPECIAL_MITHRIL_ORE;
            changed = 1;
        }
    }
    Dissolve_To_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Corruption: corrupts a picked land square that is no node and not corrupted yet, unless a city
 * there stops the spell; up to two cities within 2 squares count it against the caster's
 * relations. Returns 1 if it was cast, 0 if cancelled or stopped.
 * Changed in CP 1.60 (W563FIX): it no longer puts the map view back where it was after showing the
 * spell.
 */
int far Cast_Corruption(int player)
{
    int x;
    int y;
    int plane;
    int screen_x;       /* the square's screen position in the map view */
    int screen_y;
    int ok;
    int done;
    int tile;
    int frames;
    int human_city_near;
    int unused_sound;          /* SOUNDFX entry 106, loaded for the human player but never played */
    int saved_plane;
    int saved_view_x;
    int saved_view_y;
    int nearby_cities[2];
    int num_nearby;
    register int i;

    human_city_near = 0;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    saved_plane = map_plane;
    saved_view_x = map_view_x;
    saved_view_y = map_view_y;
    if (player == PLAYER_HUMAN) {
        unused_sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SILENCE, screen_space);
        done = 0;
        ok = 1;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(TARGET_SQUARE, &x, &y, &plane, &screen_x, &screen_y, "Corruption");
            if (ok == 1) {
                tile = square_terrain[plane][y][x] % NUM_TERRAINS;
                if (tile == TERRAIN_CHAOS_NODE || tile == TERRAIN_SORCERY_NODE
                    || tile == TERRAIN_NATURE_NODE) {     /* a Chaos, Sorcery or Nature node */
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NODE_NOT_CORRUPTED, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else if (square_flags[plane][y][x] & SQUARE_CORRUPTION) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ALREADY_CORRUPTED, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else if (Square_Is_Sailable(x, y, plane)) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_WATER_NOT_CORRUPTED, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else {
                    done = 1;
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(TARGET_SQUARE, &x, &y, &plane, SPELL_CORRUPTION, player);
    }
    /* LATENT BUG: a computer wizard's Corruption that found no square would corrupt a city's
       square, should the x, y and plane the stack held be one; they never are. The cities are
       searched even when no square was picked; AI_Pick_Square_Spell_Target leaves x, y and plane
       unset, and that city's Spell_Passes_City_Defenses could turn ok to 1. But they hold what
       Cast_Overland_Spell's last call left: Far_String_Copy's return address and saved BP (x a
       code segment, plane a stack address), or after a Suppress Magic or Tranquility roll the
       spell survived, Roll_Die's (x the roll, which beat a chance of 201 or more in 250), never
       a map square */
    num_nearby = 0;
    for (i = 0; i < city_count; i++) {
        /* BUG: where three or four cities stand within 2 squares of the square, Corruption
           stores the third and fourth city's numbers past nearby_cities, over other locals of
           this routine. Nothing stops num_nearby passing 2, and cities may stand 4 squares
           apart, as at the corners of the 5x5 area */
        if ((abs(city_list[i].x - x) <= 2 || abs(city_list[i].x - x) >= MAP_WIDTH - 2) &&
            abs(city_list[i].y - y) <= 2 && city_list[i].plane == plane) {
            nearby_cities[num_nearby] = i;
            if (city_list[i].owner == PLAYER_HUMAN) {
                human_city_near = 1;
            }
            num_nearby++;
        }
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            ok = Spell_Passes_City_Defenses(SPELL_CORRUPTION, i, player,
                (city_list[i].owner == PLAYER_HUMAN || player == PLAYER_HUMAN) ? 1 : 0);
        }
    }
    if (ok == 1) {
        /* seen by the human player near a city of theirs, or with Enemy Spells on and Detect Magic */
        if (player == PLAYER_HUMAN || human_city_near == 1 || (settings.enemy_spells == 1 &&
            wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0 && square_explored[plane][y][x] != 0)) {
            Load_Spell_Sound(SPELL_CORRUPTION);
            Load_Spell_Animation(SPELL_CORRUPTION);
            for (i = 0; i < 2; i++) {
                Set_Draw_To_Back_Page();
                Redraw_Main_Screen();
                Show_Back_Page();
            }
            if (spell_sound != -1) {
                Play_Music_Or_Sound(spell_sound);
            }
            frames = Get_Picture_Frame_Count(spell_animation);
            if (frames < 12) {
                frames = 12;
            }
            Show_Square_In_Map_View(&map_view_x, &map_view_y, x, y, plane);
            map_plane = plane;
            screen_x = x;
            screen_y = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &screen_x, &screen_y);
            for (i = 0; i < frames; i++) {
                Mark_Time();
                if (i == 11) {
                    square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_CORRUPTION;
                }
                Set_Draw_To_Back_Page();
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Set_Picture_Frame(spell_animation, i);
                Draw_Clipped_Picture(screen_x - MAP_SQUARE_WIDTH, screen_y - MAP_SQUARE_HEIGHT, spell_animation);
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
        } else {
            square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_CORRUPTION;
        }
        if (num_nearby > 0) {
            City_Attack_Spell_Relations(player, SPELL_CORRUPTION, nearby_cities[0]);
            if (num_nearby > 1) {
                City_Attack_Spell_Relations(player, SPELL_CORRUPTION, nearby_cities[1]);
            }
        }
    }
    Redraw_And_Show_Main_Screen();
    map_view_x = saved_view_x;
    map_view_y = saved_view_y;
    map_plane = saved_plane;
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Word of Recall: one of the caster's units, picked, is sent back to the caster's Summoning
 * Circle. Returns 1 if it was cast, 0 if cancelled.
 */
int far Cast_Word_Of_Recall(int player)
{
    int unit;
    int target_y;       /* the target's square and screen position, not used */
    int target_plane;
    int left;
    int top;
    int ok;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == PLAYER_HUMAN) {
        ok = Pick_Spell_Target(TARGET_FRIENDLY_UNIT, &unit, &target_y, &target_plane, &left, &top, "Word of Recall");
    } else {
        /* LATENT BUG: a computer wizard's Word of Recall would be spent for nothing.
           AI_Pick_Unit_Spell_Target has no case for it, so no unit is ever picked. Nothing sets it
           off: no computer wizard's choice of overland spells includes Word of Recall. */
        ok = AI_Pick_Unit_Spell_Target(TARGET_FRIENDLY_UNIT, &unit, SPELL_WORD_OF_RECALL, player);
    }
    if (ok == 1) {
        if (player == PLAYER_HUMAN || Square_Is_Visible(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane)) {
            Load_Spell_Sound(SPELL_WORD_OF_RECALL);
            Load_Spell_Animation(SPELL_WORD_OF_RECALL);
            Play_Overland_Spell_Animation(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
        }
        /* BUG: a unit recalled from a Tower of Wizardry shows at the summoning circle's square on both
           planes until the next turn, and selecting it on the other plane moves it there for good. Its
           in_tower is left at 1, and Enter_Or_Leave_Tower then gives it the plane shown. */
        unit_list[unit].x = wizard_records[player].summoning_circle_x;
        unit_list[unit].y = wizard_records[player].summoning_circle_y;
        unit_list[unit].plane = wizard_records[player].summoning_circle_plane;
        Make_Room_In_Group(unit);
    }
    Redraw_And_Show_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Enchant Road: every road within 2 squares of a picked square becomes an enchanted road.
 * Returns 1 if it was cast, 0 if cancelled.
 * Changed in CP 1.60 (W563FIX): it no longer puts the map view back where it was after showing the
 * spell.
 */
int far Cast_Enchant_Road(int player)
{
    int wrapped_x;
    int i;
    int x;
    int y;
    int plane;
    int left;           /* the target's screen position, not used */
    int top;
    int ok;
    int sound;          /* SOUNDFX entry 106, played after the animation */
    int saved_plane;
    int saved_view_x;
    int saved_view_y;
    register int square_x;
    register int square_y;

    saved_plane = map_plane;
    saved_view_x = map_view_x;
    saved_view_y = map_view_y;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SILENCE, screen_space);
    if (player == PLAYER_HUMAN) {
        ok = Pick_Spell_Target(TARGET_SQUARE, &x, &y, &plane, &left, &top, "Enchant Road");
    } else {
        ok = AI_Pick_Square_Spell_Target(TARGET_SQUARE, &x, &y, &plane, SPELL_ENCHANT_ROAD, player);
    }
    if (ok == 1) {
        if (player == PLAYER_HUMAN || (settings.enemy_spells == 1 && square_explored[plane][y][x] != 0)) {
            Center_Map_View(&map_view_x, &map_view_y, x, y, plane);
            map_plane = plane;
            Mark_Time();
            Wait_Ticks_After_Mark(3);
            Load_Spell_Sound(SPELL_ENCHANT_ROAD);
            Build_Remap_Table_Range(1, 4);
            Open_EMM_Animation("specfx", 46);
            for (i = 0; i < 22; i++) {
                Mark_Time();
                Set_Draw_To_Back_Page();
                VGA_Fill_Rectangle(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH, SCREEN_HEIGHT - 1, 0);
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Draw_EMM_Animation();
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
            Play_Music_Or_Sound(sound);
        }
        for (square_x = x - 2; square_x <= x + 2; square_x++) {
            /* BUG: Enchant Road on a square in columns 58-59 leaves a road on the top square of
               the area's column 0 plain and enchants one on the square below its bottom. The test
               should be square_x >= 60; column 60, past the east edge, is column 0 of the next
               row */
            if (square_x < 0) {
                wrapped_x = square_x + MAP_WIDTH;
            } else if (square_x > MAP_WIDTH) {
                wrapped_x = square_x - MAP_WIDTH;
            } else {
                wrapped_x = square_x;
            }
            for (square_y = y - 2; square_y <= y + 2; square_y++) {
                /* BUG: Enchant Road on a square in rows 38-39 of Arcanus marks a road on Myrror's
                   north edge enchanted and zeroes all movement costs but Cavalry's of the square
                   in its column on Arcanus's north edge. On one in rows 38-39 of Myrror it zeroes
                   the same costs on Myrror's north edge in columns 36 and 38-40, and in columns
                   48-59 where Arcanus's north edge is explored in columns 0-11. Past Myrror's map
                   lie square_explored's block header (columns 36-47) and its first row (48-59,
                   15 once explored), and where those bytes have the road bit 0x10 is added to
                   them. The test should be square_y >= 40; row 40 lies past the plane */
                if (square_y < 0 || square_y > MAP_HEIGHT) continue;
                Enchant_Road_Square(wrapped_x, square_y, plane);
            }
        }
    }
    Dissolve_To_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    map_plane = saved_plane;
    map_view_x = saved_view_x;
    map_view_y = saved_view_y;
    return ok;
}

/* Spell Ward: the player picks one of their cities and a realm whose ward it lacks (the computer
   player as AI_Pick_Spell_Ward_Target), and the city gets that realm's ward. Meant to return 1 if
   cast, 0 if cancelled; it returns no value. */
int far Cast_Spell_Ward(int player)
{
    int i;
    int city;
    int target_y;       /* Pick_Spell_Target's other results, not used */
    int target_plane;
    int left;
    int top;
    int ok;
    int done;
    int ward;           /* the list row picked, then the ward's index in city_spells */
    char *ward_names[NUM_BOOK_REALMS];
    char *items[NUM_BOOK_REALMS];
    signed char item_realms[NUM_BOOK_REALMS];
    unsigned char far *city_spells;
    register int num_items;

    ward_names[REALM_NATURE] = "Nature Ward";
    ward_names[REALM_SORCERY] = "Sorcery Ward";
    ward_names[REALM_CHAOS] = "Chaos Ward";
    ward_names[REALM_LIFE] = "Life Ward";
    ward_names[REALM_DEATH] = "Death Ward";
    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == PLAYER_HUMAN) {
        done = 0;
        ok = 1;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(TARGET_FRIENDLY_CITY, &city, &target_y, &target_plane, &left, &top, "Spell Ward");
            if (ok == 1) {
                if (city_list[city].city_spells[CITY_SPELL_NATURE_WARD] > 0 &&
                    city_list[city].city_spells[CITY_SPELL_SORCERY_WARD] > 0 &&
                    city_list[city].city_spells[CITY_SPELL_CHAOS_WARD] > 0 &&
                    city_list[city].city_spells[CITY_SPELL_LIFE_WARD] > 0 &&
                    city_list[city].city_spells[CITY_SPELL_DEATH_WARD] > 0) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_COMPLETELY_WARDED, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else {
                    /* LATENT BUG: for a city with no ward at all, the list of wards would be drawn
                       wider than its names need, should what follows items point at a string
                       wider than the title; it never does. items has no room for the empty
                       string that ends the list, so Show_List_Box (Center_List_Box) counts on
                       past it, over ward_names, ward and done, whose 0 ends the count. The ward
                       names are narrower than the title, which sets the width, and ward holds 72
                       (a short string) the first time and -1 after a cancel */
                    for (i = 0; i < NUM_BOOK_REALMS; i++) {
                        items[i] = "";
                        item_realms[i] = REALM_NONE;
                    }
                    num_items = 0;
                    if (city_list[city].city_spells[CITY_SPELL_NATURE_WARD] == 0) {
                        items[num_items] = ward_names[REALM_NATURE];
                        item_realms[num_items] = REALM_NATURE;
                        num_items++;
                    }
                    if (city_list[city].city_spells[CITY_SPELL_SORCERY_WARD] == 0) {
                        items[num_items] = ward_names[REALM_SORCERY];
                        item_realms[num_items] = REALM_SORCERY;
                        num_items++;
                    }
                    if (city_list[city].city_spells[CITY_SPELL_CHAOS_WARD] == 0) {
                        items[num_items] = ward_names[REALM_CHAOS];
                        item_realms[num_items] = REALM_CHAOS;
                        num_items++;
                    }
                    if (city_list[city].city_spells[CITY_SPELL_LIFE_WARD] == 0) {
                        items[num_items] = ward_names[REALM_LIFE];
                        item_realms[num_items] = REALM_LIFE;
                        num_items++;
                    }
                    if (city_list[city].city_spells[CITY_SPELL_DEATH_WARD] == 0) {
                        items[num_items] = ward_names[REALM_DEATH];
                        item_realms[num_items] = REALM_DEATH;
                        num_items++;
                    }
                    ward = Show_List_Box(num_items, items, 0, "Select a Spell Ward To Cast");
                    if (ward != -1) {
                        done = 1;
                        ward = item_realms[ward] + CITY_SPELL_NATURE_WARD;
                    }
                }
            }
        }
    } else {
        ok = AI_Pick_Spell_Ward_Target(&city, &ward, player);
        ward += CITY_SPELL_NATURE_WARD;
    }
    if (ok == 1) {
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN ||
            (settings.enemy_spells == 1 && square_explored[city_list[city].plane][city_list[city].y]
            [city_list[city].x] && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
            Open_City_Spell_View(city, SPELL_SPELL_WARD, player);
        }
        city_spells = city_list[city].city_spells;
        city_spells[ward] = player + 1;
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN ||
            (settings.enemy_spells == 1 && square_explored[city_list[city].plane][city_list[city].y]
            [city_list[city].x] && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
            Run_City_Spell_View(city, SPELL_SPELL_WARD, player);
        }
    }
    /* LATENT BUG: were Spell Ward a Chaos or Death spell, Nature's Wrath would strike back at it
       only by chance. There is no return ok, so Cast_Overland_Spell's ok is whatever the last call
       left in AX; it reads ok only for Nature's Wrath after a Chaos or Death spell, and Spell Ward
       is Sorcery. */
}

/* Holy Arms: removes the Holy Weapon enchantment from every unit of the player, since Holy Arms
   now gives it to them all. */
void far Remove_Holy_Weapon_Enchantments(int player)
{
    int unit;

    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].owner == player && (unit_list[unit].enchantments & ENCHANTMENT_HOLY_WEAPON)) {
            unit_list[unit].enchantments = unit_list[unit].enchantments ^ ENCHANTMENT_HOLY_WEAPON;
        }
    }
}

/* Consecration: ends the Chaos Rift, Evil Presence, Cursed Lands, Famine and Pestilence on the
   city and removes Corruption from the 5x5 squares around it; cast and again every turn. */
void far Apply_Consecration(int city)
{
    int y;
    int plane;
    int map_x;
    int x;

    city_list[city].city_spells[CITY_SPELL_CHAOS_RIFT] = 0;
    city_list[city].city_spells[CITY_SPELL_EVIL_PRESENCE] = 0;
    city_list[city].city_spells[CITY_SPELL_CURSED_LANDS] = 0;
    city_list[city].city_spells[CITY_SPELL_FAMINE] = 0;
    city_list[city].city_spells[CITY_SPELL_PESTILENCE] = 0;
    plane = city_list[city].plane;
    for (x = city_list[city].x - 2; x <= city_list[city].x + 2; x++) {
        /* BUG: Consecration on a city in columns 58-59 leaves Corruption on the top square of
           the area's column 0 and cleanses the square below its bottom instead. The test should
           be x >= 60; column 60, past the east edge, is column 0 of the next row */
        if (x < 0) {
            map_x = x + MAP_WIDTH;
        } else if (x > MAP_WIDTH) {
            map_x = x - MAP_WIDTH;
        } else {
            map_x = x;
        }
        for (y = city_list[city].y - 2; y <= city_list[city].y + 2; y++) {
            /* BUG: Consecration on a city in rows 38-39 of Arcanus cleanses Corruption from
               Myrror's north edge, and on one of Myrror reads and changes memory past the map. The
               test should be y >= 40; row 40 lies past the plane */
            if (y < 0 || y > MAP_HEIGHT) continue;
            if (Square_Has_Corruption(map_x, y, plane)) {
                Remove_Corruption(map_x, y, plane);
            }
        }
    }
    screen_transition = TRANSITION_DISSOLVE;
}

/* Subversion: every computer wizard but the target that has met it (the caster too, when a
   computer wizard casts it) drops its Relations with the target by 25 (to Hate, -100, at worst),
   both sides alike, and any peace treaty between them ends. */
void far Apply_Subversion(int target)
{
    int wizard;

    for (wizard = 0; wizard < num_players; wizard++) {
        if (wizard == PLAYER_HUMAN || wizard == target) continue;
        if (wizard_records[wizard].contacted[target] != 1) continue;
        wizard_records[wizard].relations[target] -= 25;
        if (wizard_records[wizard].relations[target] < -MAX_RELATIONS) {
            wizard_records[wizard].relations[target] = -MAX_RELATIONS;
        }
        wizard_records[target].relations[wizard] = wizard_records[wizard].relations[target];
        wizard_records[target].peace_turns[wizard] = 0;
        wizard_records[wizard].peace_turns[target] = 0;
    }
}

/* Nature Awareness just cast by player: for the human player, explores both planes, has every
   wizard meet every other and works out contacts and sight anew; for a computer wizard, nothing. */
void far Cast_Nature_Awareness(int player)
{
    if (player == PLAYER_HUMAN) {
        Reset_Screen_Space();
        Apply_Nature_Awareness();
        Update_Wizard_Contacts();
        Undo_Space_To_Mark(screen_space);
    }
}
