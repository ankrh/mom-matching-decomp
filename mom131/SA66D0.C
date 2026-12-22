#include "MOM.H"

/* Sets a hero's three item slots (1 sword, 2 bow, 3 sword or stave, 4 stave, 5 armor, 6 misc)
   from its unit type's slot kind: 1 bow, 2 sword or stave, 3 stave and two misc, else sword. */
void far Set_Hero_Item_Slots(int unit_type, int *item_slots)
{
    if (unit_types[unit_type].building_2_or_slots == 2) {
        item_slots[0] = 3;
        item_slots[1] = 5;
        item_slots[2] = 6;
    } else if (unit_types[unit_type].building_2_or_slots == 3) {
        item_slots[0] = 4;
        item_slots[1] = 6;
        item_slots[2] = 6;
    } else if (unit_types[unit_type].building_2_or_slots == 1) {
        item_slots[0] = 2;
        item_slots[1] = 5;
        item_slots[2] = 6;
    } else {
        item_slots[0] = 1;
        item_slots[1] = 5;
        item_slots[2] = 6;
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
    int items[3];
    int garrison[9];
    int i;
    int j;

    Run_Global_Spell_Screen(player, 0xC7);
    in_reach = Near_Allocate_First(unit_count);
    for (j = 0; j < unit_count; j++) {
        in_reach[j] = 1;
    }
    for (i = 0; i < city_count; i++) {
        passes = Spell_Passes_City_Defenses(0xC7, i, player, 0);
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
        if (battle_unit->abilities & 1) continue;  /* fantastic */
        num_items = 0;
        owner = unit_list[i].owner;
        if (Roll_Resist(*battle_unit, 0, 4) <= 0) continue;
        if (unit_list[i].hero_idx > -1) {
            for (j = 0; j < 3; j++) {
                if (wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] > -1) {
                    items[num_items] = wizard_records[owner].heroes[unit_list[i].hero_idx].items[j];
                    num_items++;
                }
                /* BUG: 0 is an item, not an empty slot (-1); when Death Wish slays the Chosen,
                   Remove_Unit destroys its "items" and so wipes out item 0, whoever holds it */
                wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] = 0;
            }
        }
        found_items_at_square = 1;
        found_items_x = unit_list[i].x;
        found_items_y = unit_list[i].y;
        found_items_plane = unit_list[i].plane;
        Remove_Unit(i, 0);
        Give_Slain_Hero_Items(owner, num_items, items);
    }
    /* BUG: returns no value, so the caster's ok is whatever is left in AX, and Nature's Wrath
       strikes back at a Death Wish only when that happens to be 1 */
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
    int items[3];
    int owner;
    int garrison[9];
    int i;
    int j;

    Run_Global_Spell_Screen(player, 0x4B);
    in_reach = Near_Allocate_First(unit_count);
    for (j = 0; j < unit_count; j++) {
        in_reach[j] = 1;
    }
    for (i = 0; i < city_count; i++) {
        passes = Spell_Passes_City_Defenses(0x4B, i, player, 0);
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
        if (!(battle_unit->abilities & 1)) continue;          /* fantastic */
        if (unit_list[i].enchantments & 0x4000L) continue;    /* Spell Lock */
        num_items = 0;
        owner = unit_list[i].owner;
        if (Roll_Resist(*battle_unit, -3, 1) <= 0) continue;
        if (unit_list[i].hero_idx > -1) {
            for (j = 0; j < 3; j++) {
                if (wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] > -1) {
                    items[num_items] = wizard_records[owner].heroes[unit_list[i].hero_idx].items[j];
                    num_items++;
                }
                /* LATENT BUG: 0 is an item, not an empty slot (-1); were the Chosen fantastic,
                   Remove_Unit would destroy its "items" and so wipe out item 0 */
                wizard_records[owner].heroes[unit_list[i].hero_idx].items[j] = 0;
            }
            if (num_items > 0) {
                found_items_at_square = 1;
                found_items_x = unit_list[i].x;
                found_items_y = unit_list[i].y;
                found_items_plane = unit_list[i].plane;
                Give_Slain_Hero_Items(owner, num_items, items);
            }
        }
        Remove_Unit(i, 0);
    }
    /* LATENT BUG: returns no value, so the caster's ok is whatever is left in AX; harmless only
       because the caller uses ok for Chaos and Death spells alone */
}

/*
 * Spell 0xBB: picks a location (player 0 via Pick_Spell_Target and the chosen city's unit_list
 * coordinates, else AI_Pick_Square_Spell_Target), runs Spell_Passes_City_Defenses on each city_list unit there, and on success shows
 * the effect (if visible) and applies it via Apply_Black_Wind and Change_Relations.
 */
int far FUN_A6BD1(int player)
{
    int x;
    int y;
    int p;
    int v4;
    int v5;
    int ok;
    int i;

    if (player == 0) {
        ok = Pick_Spell_Target(3, &x, &y, &p, &v4, &v5, "Black Wind");
        y = unit_list[x].y;
        p = unit_list[x].plane;
        x = unit_list[x].x;
    } else {
        ok = AI_Pick_Square_Spell_Target(3, &x, &y, &p, 0xBB, player);
    }
    if (ok == 1) {
        for (i = 0; i < city_count; i++) {
            if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == p) {
                ok = Spell_Passes_City_Defenses(0xBB, i, player, (city_list[i].owner == 0 || player == 0) ? 1 : 0);
            }
        }
    }
    if (ok == 1) {
        if (player == 0 || unit_list[x].owner == 0 || Square_Is_Visible(x, y, p) != 0) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(0xBB);
            Load_Spell_Animation(0xBB);
            Play_Overland_Spell_Animation(x, y, p);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        Apply_Black_Wind(x, y, p, 0xBB);
        Change_Relations(-3, player, unit_list[x].owner, 8, 0, x);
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
 * Player 0 picks a target via Pick_Spell_Target(4); on success runs 22 frames of the 0x6A picture effect,
 * then calls Explore_Square and FUN_BFDD2 on each tile of the 12x10 view at map_view_x,map_view_y
 * (x wrapping at 60, rows past 39 skipped); returns the pick result.
 */
int far FUN_A6E16(int player)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int ok;
    int wx;
    int i;
    int pic;
    int x;
    int y;

    ok = 0;
    if (player == 0) {
        Reset_Screen_Space();
        Mark_Space(screen_space);
        ok = Pick_Spell_Target(4, &v1, &v2, &v3, &v4, &v5, "Earth Lore");
    }
    pic = Append_LBX_Entry_To_Space("soundfx", 0x6A, screen_space);
    if (ok == 1 && player == 0) {
        Build_Remap_Table_Range(1, 4);
        Open_EMM_Animation("specfx", 0x2D);
        Load_Spell_Sound(10);
        if (spell_sound != -1) {
            Play_Music_Or_Sound(spell_sound);
        }
        for (i = 0; i < 22; i++) {
            Mark_Time();
            Set_Draw_To_Back_Page();
            VGA_Fill_Rectangle(0, 0x14, 0xF0, 0xC7, 0);
            Reset_Map_Draw();
            Redraw_Main_Screen();
            Draw_EMM_Animation();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
        for (x = map_view_x; x <= map_view_x + 11; x++) {
            if (x >= 60) {
                wx = x - 60;
            } else {
                wx = x;
            }
            for (y = map_view_y; y <= map_view_y + 9; y++) {
                if (y >= 40) continue;
                Explore_Square(wx, y, v3);
                FUN_BFDD2(wx, y, v3);
            }
        }
    }
    Play_Music_Or_Sound(pic);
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
    register int chance;

    if (player == 0) {
        return Run_Disjunction_Screen(0x4C, player);
    }
    ok = AI_Pick_Enemy_Enchantment(&wizard, &enchantment, 0x4C, player);
    if (ok != 1) return;
    /* BUG: enchantment is a slot of the wizard's enchantments (0..23), not a spell, as the computer's
       Disjunction knows (Enchantment_To_Spell); here cost, realm and slot are those of one of the
       first Nature spells, so the computer clears and takes some other slot, or a byte of the
       wizard records beyond the enchantments, while the enchantment it picked stays with its rival */
    chance = Cost_Against_Dispel(spell_data[enchantment].cost, wizard, spell_data[enchantment].realm) + wizard_records[player].casting_cost;
    chance = (long)wizard_records[player].casting_cost * 250 / chance;
    if (Roll_Die(250) <= chance) {
        enchantments = wizard_records[wizard].enchantments;
        enchantments[spell_data[enchantment].f_20.w] = 0;
        enchantments = wizard_records[player].enchantments;
        enchantments[spell_data[enchantment].f_20.w] = player + 1;
    }
    /* LATENT BUG: the computer's path returns no value, so the caster's ok is whatever is left in
       AX; harmless only because the caller uses ok for Chaos and Death spells alone */
}

/*
 * Spell 0xF: picks a tile (player 0 via Pick_Spell_Target(4), re-asking until FUN_ED* accepts it and its
 * square_terrain terrain % 0x2FA is not 0xA8-0xAA, else AI_Pick_Square_Spell_Target); if ok, applies the FUN_C4*
 * tile effects, with a Get_Picture_Frame_Count-long (at least 12) animation centered there when visible and
 * spell_animations is 1; restores map_view_x/map_view_y/map_plane if moved; returns ok.
 */
int far FUN_A70B8(int player)
{
    int x;
    int y;
    int p;
    int vx;
    int vy;
    int done;
    int tile;
    int frames;
    int saveX;
    int saveY;
    int saveP;
    register int i;
    register int ok;

    saveX = map_view_x;
    saveY = map_view_y;
    saveP = map_plane;
    ok = 1;
    if (player == 0) {
        done = 0;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(4, &x, &y, &p, &vx, &vy, "Change Terrain");
            if (ok == 1) {
                if (Square_Is_Grasslands(x, y, p) || Square_Is_Forest(x, y, p) || Square_Is_Desert(x, y, p) ||
                    Square_Is_Volcano(x, y, p) || Square_Is_Hills(x, y, p) || Square_Is_Mountain(x, y, p) ||
                    Square_Is_Swamp(x, y, p)) {
                    tile = square_terrain[p][y][x] % 0x2FA;
                    if (tile == 0xAA || tile == 0xA8 || tile == 0xA9) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x22, 1, 0x96);
                        Show_Warning(message_buffer);
                    } else {
                        done = 1;
                    }
                } else {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x23, 1, 0x96);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(4, &x, &y, &p, 0xF, player);
    }
    if (ok == 1) {
        if ((player == 0 || square_explored[p][y][x] != 0) && spell_animations == 1) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Sound(0xF);
            Load_Spell_Animation(0xF);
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
            Show_Square_In_Map_View(&map_view_x, &map_view_y, x, y, p);
            map_plane = p;
            Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            vx = x;
            vy = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &vx, &vy);
            for (i = 0; i < frames; i++) {
                Mark_Time();
                if (i == 8) {
                    if (Square_Is_Grasslands(x, y, p)) {
                        Change_Square_To_Forest(x, y, p);
                    } else if (Square_Is_Swamp(x, y, p) || Square_Is_Forest(x, y, p) ||
                               Square_Is_Desert(x, y, p) || Square_Is_Hills(x, y, p)) {
                        Change_Square_To_Grasslands(x, y, p);
                    }
                    if (Square_Is_Volcano(x, y, p)) {
                        Change_Square_To_Mountain(x, y, p);
                        Count_Volcanoes();
                    } else if (Square_Is_Mountain(x, y, p)) {
                        Change_Square_To_Hills(x, y, p);
                    }
                }
                Set_Draw_To_Back_Page();
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Set_Picture_Frame(spell_animation, i);
                Draw_Clipped_Picture(vx - 20, vy - 18, spell_animation);
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        } else {
            if (Square_Is_Grasslands(x, y, p)) {
                Change_Square_To_Forest(x, y, p);
            } else if (Square_Is_Swamp(x, y, p) || Square_Is_Forest(x, y, p) ||
                       Square_Is_Desert(x, y, p) || Square_Is_Hills(x, y, p)) {
                Change_Square_To_Grasslands(x, y, p);
            }
            if (Square_Is_Volcano(x, y, p)) {
                Change_Square_To_Mountain(x, y, p);
                Count_Volcanoes();
            } else if (Square_Is_Mountain(x, y, p)) {
                Change_Square_To_Hills(x, y, p);
            }
        }
    }
    if (map_view_x != saveX || map_view_y != saveY || map_plane != saveP) {
        map_view_x = saveX;
        map_view_y = saveY;
        map_plane = saveP;
        Show_Square_In_Map_View(&map_view_x, &map_view_y, map_view_x, map_view_y, map_plane);
        Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    }
    return ok;
}

/*
 * Spell 0x62: picks a tile (player 0 via Pick_Spell_Target(4), re-asking while
 * Square_Is_Sailable/ED904/ED8B7/ECC94 reject it or its square_terrain terrain % 0x2FA is
 * 0xA8-0xAA, else AI_Pick_Square_Spell_Target); notes up to two city_list units nearby, runs Spell_Passes_City_Defenses on units on
 * the tile and logs their Damage_City results in destroyed_buildings; if ok, shows the effect when
 * visible, applies Change_Square_To_Volcano, bumps the player's wizard_records f_28 and calls
 * City_Attack_Spell_Relations on the noted units; returns ok.
 */
int far FUN_A7607(int player)
{
    int x;
    int y;
    int p;
    int v4;
    int v5;
    int ok;
    int done;
    int j;
    int stop;
    int list[2];
    int count;
    int found[36];
    register int i;

    ok = 1;
    stop = 0;
    if (player == 0) {
        done = 0;
        while (done == 0 && ok == 1) {
            done = 1;
            ok = Pick_Spell_Target(4, &x, &y, &p, &v4, &v5, "Raise Volcano");
            if (ok == 1) {
                if (Square_Is_Sailable(x, y, p)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x24, 1, 0x96);
                    Show_Warning(message_buffer);
                }
                if (Square_Is_Mountain(x, y, p)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x25, 1, 0x96);
                    Show_Warning(message_buffer);
                }
                if (Square_Is_Hills(x, y, p)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x26, 1, 0x96);
                    Show_Warning(message_buffer);
                }
                if (Square_Is_River(x, y, p)) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x56, 1, 0x96);
                    Show_Warning(message_buffer);
                }
                i = square_terrain[p][y][x] % 0x2FA;
                if (i == 0xAA || i == 0xA8 || i == 0xA9) {
                    done = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x27, 1, 0x96);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(4, &x, &y, &p, 0x62, player);
    }
    if (ok == 1) {
        count = 0;
        for (i = 0; i < city_count && stop == 0; i++) {
            if ((abs(city_list[i].x - x) <= 2 || abs(city_list[i].x - x) >= 0x3A) &&
                abs(city_list[i].y - y) <= 2 && city_list[i].plane == p) {
                list[count] = i;
                if (city_list[i].owner == 0) {
                    stop = 1;
                }
                count++;
            }
            if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == p) {
                ok = Spell_Passes_City_Defenses(0x62, i, player, (city_list[i].owner == 0 || player == 0) ? 1 : 0);
                if (ok == 1) {
                    Damage_City(i, 0, 0xF, found);
                    if (city_list[i].owner == 0) {
                        for (j = 0; j < 36; j++) {
                            if (found[j] > 0 && destroyed_buildings_count < 20) {
                                destroyed_buildings[destroyed_buildings_count].city = x;
                                destroyed_buildings[destroyed_buildings_count].building = found[j];
                                destroyed_buildings_count++;
                            }
                        }
                    }
                }
            }
        }
    }
    if (ok == 1) {
        if (player == 0 || stop == 1 || square_explored[p][y][x] != 0) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Load_Spell_Sound(0x62);
            Load_Spell_Animation(0x62);
            Play_Overland_Spell_Animation(x, y, p);
        }
        Change_Square_To_Volcano(x, y, p, player);
        Redraw_And_Show_Main_Screen();
        wizard_records[player].volcanoes++;
        Count_Volcanoes();
        if (count > 0) {
            City_Attack_Spell_Relations(player, 0x62, list[0]);
            if (count > 1) {
                City_Attack_Spell_Relations(player, 0x62, list[1]);
            }
        }
    }
    Redraw_And_Show_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Spell 0x12: picks a tile (player 0 via Pick_Spell_Target(4), re-asking until its square_terrain_specials
 * low nibble is 1-6, else AI_Pick_Square_Spell_Target); if ok, shows the effect (player 0, or enemy_spells 1,
 * wizard_records[0].f_482[22] > 0 and square_explored set) and swaps that nibble 6->3, 4->1, 5->2,
 * else 2->5, 1->4, 3->6; returns ok.
 */
int far FUN_A7AA2(int player)
{
    int x;
    int y;
    int p;
    int v4;
    int v5;
    int done;
    register int changed;
    register int ok;

    changed = 0;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    ok = 1;
    if (player == 0) {
        done = 0;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(4, &x, &y, &p, &v4, &v5, "Transmute");
            if (ok == 1) {
                if ((square_terrain_specials[p][y][x] & 0xF) == 2 || (square_terrain_specials[p][y][x] & 0xF) == 1 ||
                    (square_terrain_specials[p][y][x] & 0xF) == 3 || (square_terrain_specials[p][y][x] & 0xF) == 5 ||
                    (square_terrain_specials[p][y][x] & 0xF) == 4 || (square_terrain_specials[p][y][x] & 0xF) == 6) {
                    done = 1;
                } else {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x28, 1, 0x96);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(4, &x, &y, &p, 0x12, player);
    }
    if (ok == 1) {
        if (player == 0 || (enemy_spells == 1 && wizard_records[0].enchantments[22] > 0 && square_explored[p][y][x] != 0)) {
            Load_Spell_Sound(0x12);
            Load_Spell_Animation(0x12);
            Play_Overland_Spell_Animation(x, y, p);
        }
        if ((square_terrain_specials[p][y][x] & 0xF) == 6) {
            square_terrain_specials[p][y][x] = 0;
            square_terrain_specials[p][y][x] = square_terrain_specials[p][y][x] | 3;
            changed = 1;
        }
        if ((square_terrain_specials[p][y][x] & 0xF) == 4) {
            square_terrain_specials[p][y][x] = 0;
            square_terrain_specials[p][y][x] = square_terrain_specials[p][y][x] | 1;
            changed = 1;
        }
        if ((square_terrain_specials[p][y][x] & 0xF) == 5) {
            square_terrain_specials[p][y][x] = 0;
            square_terrain_specials[p][y][x] = square_terrain_specials[p][y][x] | 2;
            changed = 1;
        }
        if ((square_terrain_specials[p][y][x] & 0xF) == 2 && changed == 0) {
            square_terrain_specials[p][y][x] = 0;
            square_terrain_specials[p][y][x] = square_terrain_specials[p][y][x] | 5;
            changed = 1;
        }
        if ((square_terrain_specials[p][y][x] & 0xF) == 1 && changed == 0) {
            square_terrain_specials[p][y][x] = 0;
            square_terrain_specials[p][y][x] = square_terrain_specials[p][y][x] | 4;
            changed = 1;
        }
        if ((square_terrain_specials[p][y][x] & 0xF) == 3 && changed == 0) {
            square_terrain_specials[p][y][x] = 0;
            square_terrain_specials[p][y][x] = square_terrain_specials[p][y][x] | 6;
            changed = 1;
        }
    }
    Dissolve_To_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Spell 0x55: picks a tile (player 0 via Pick_Spell_Target(4), re-asking while its square_terrain terrain
 * % 0x2FA is 0xA8-0xAA, its square_flags bit 0x20 is set or Square_Is_Sailable rejects it, else
 * AI_Pick_Square_Spell_Target); notes up to two city_list units nearby and runs Spell_Passes_City_Defenses on units on the tile; if
 * ok, sets the tile's square_flags bit 0x20 (at frame 11 of a Get_Picture_Frame_Count-long, at least 12,
 * animation when visible) and calls City_Attack_Spell_Relations on the noted units; restores
 * map_view_x/map_view_y/map_plane; returns ok.
 */
int far FUN_A8017(int player)
{
    int x;
    int y;
    int p;
    int vx;
    int vy;
    int ok;
    int done;
    int tile;
    int frames;
    int stop;
    int pic;
    int saveP;
    int saveX;
    int saveY;
    int list[2];
    int count;
    register int i;

    stop = 0;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    saveP = map_plane;
    saveX = map_view_x;
    saveY = map_view_y;
    if (player == 0) {
        pic = Append_LBX_Entry_To_Space("soundfx", 0x6A, screen_space);
        done = 0;
        ok = 1;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(4, &x, &y, &p, &vx, &vy, "Corruption");
            if (ok == 1) {
                tile = square_terrain[p][y][x] % 0x2FA;
                if (tile == 0xAA || tile == 0xA8 || tile == 0xA9) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x29, 1, 0x96);
                    Show_Warning(message_buffer);
                } else if (square_flags[p][y][x] & 0x20) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x2A, 1, 0x96);
                    Show_Warning(message_buffer);
                } else if (Square_Is_Sailable(x, y, p)) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x2B, 1, 0x96);
                    Show_Warning(message_buffer);
                } else {
                    done = 1;
                }
            }
        }
    } else {
        ok = AI_Pick_Square_Spell_Target(4, &x, &y, &p, 0x55, player);
    }
    count = 0;
    for (i = 0; i < city_count; i++) {
        if ((abs(city_list[i].x - x) <= 2 || abs(city_list[i].x - x) >= 0x3A) &&
            abs(city_list[i].y - y) <= 2 && city_list[i].plane == p) {
            list[count] = i;
            if (city_list[i].owner == 0) {
                stop = 1;
            }
            count++;
        }
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == p) {
            ok = Spell_Passes_City_Defenses(0x55, i, player, (city_list[i].owner == 0 || player == 0) ? 1 : 0);
        }
    }
    if (ok == 1) {
        if (player == 0 || stop == 1 || (enemy_spells == 1 && wizard_records[0].enchantments[22] > 0 && square_explored[p][y][x] != 0)) {
            Load_Spell_Sound(0x55);
            Load_Spell_Animation(0x55);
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
            Show_Square_In_Map_View(&map_view_x, &map_view_y, x, y, p);
            map_plane = p;
            vx = x;
            vy = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &vx, &vy);
            for (i = 0; i < frames; i++) {
                Mark_Time();
                if (i == 11) {
                    square_flags[p][y][x] = square_flags[p][y][x] | 0x20;
                }
                Set_Draw_To_Back_Page();
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Set_Picture_Frame(spell_animation, i);
                Draw_Clipped_Picture(vx - 20, vy - 18, spell_animation);
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
        } else {
            square_flags[p][y][x] = square_flags[p][y][x] | 0x20;
        }
        if (count > 0) {
            City_Attack_Spell_Relations(player, 0x55, list[0]);
            if (count > 1) {
                City_Attack_Spell_Relations(player, 0x55, list[1]);
            }
        }
    }
    Redraw_And_Show_Main_Screen();
    map_view_x = saveX;
    map_view_y = saveY;
    map_plane = saveP;
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Spell 0x2F: picks a city (player 0 via Pick_Spell_Target(0), else AI_Pick_Unit_Spell_Target); if ok, shows the effect
 * (player 0 or Square_Is_Visible visible) and moves the city's unit_list coordinates to the
 * player's wizard_records f_2E/f_30/f_32, then calls Make_Room_In_Group; returns ok.
 */
int far FUN_A8518(int player)
{
    int city;
    int v2;
    int v3;
    int v4;
    int v5;
    int ok;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == 0) {
        ok = Pick_Spell_Target(0, &city, &v2, &v3, &v4, &v5, "Word of Recall");
    } else {
        ok = AI_Pick_Unit_Spell_Target(0, &city, 0x2F, player);
    }
    if (ok == 1) {
        if (player == 0 || Square_Is_Visible(unit_list[city].x, unit_list[city].y, unit_list[city].plane)) {
            Load_Spell_Sound(0x2F);
            Load_Spell_Animation(0x2F);
            Play_Overland_Spell_Animation(unit_list[city].x, unit_list[city].y, unit_list[city].plane);
        }
        unit_list[city].x = wizard_records[player].summoning_circle_x;
        unit_list[city].y = wizard_records[player].summoning_circle_y;
        unit_list[city].plane = wizard_records[player].summoning_circle_plane;
        Make_Room_In_Group(city);
    }
    Redraw_And_Show_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    return ok;
}

/*
 * Spell 0x37: picks a tile (player 0 via Pick_Spell_Target(4), else AI_Pick_Square_Spell_Target); if ok, plays 22 frames of
 * the 0x6A picture effect centered there when visible (player 0, or enemy_spells 1 and
 * square_explored set), then calls Enchant_Road_Square on each tile of the 5x5 square around it (x wrapping
 * at 60, rows outside 0-40 skipped); restores map_plane/map_view_x/map_view_y; returns ok.
 */
int far FUN_A8690(int player)
{
    int wx;
    int i;
    int x;
    int y;
    int p;
    int v4;
    int v5;
    int ok;
    int pic;
    int saveP;
    int saveX;
    int saveY;
    register int tx;
    register int ty;

    saveP = map_plane;
    saveX = map_view_x;
    saveY = map_view_y;
    Reset_Screen_Space();
    Mark_Space(screen_space);
    pic = Append_LBX_Entry_To_Space("soundfx", 0x6A, screen_space);
    if (player == 0) {
        ok = Pick_Spell_Target(4, &x, &y, &p, &v4, &v5, "Enchant Road");
    } else {
        ok = AI_Pick_Square_Spell_Target(4, &x, &y, &p, 0x37, player);
    }
    if (ok == 1) {
        if (player == 0 || (enemy_spells == 1 && square_explored[p][y][x] != 0)) {
            Center_Map_View(&map_view_x, &map_view_y, x, y, p);
            map_plane = p;
            Mark_Time();
            Wait_Ticks_After_Mark(3);
            Load_Spell_Sound(0x37);
            Build_Remap_Table_Range(1, 4);
            Open_EMM_Animation("specfx", 0x2E);
            for (i = 0; i < 22; i++) {
                Mark_Time();
                Set_Draw_To_Back_Page();
                VGA_Fill_Rectangle(0, 0x14, 0xF0, 0xC7, 0);
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Draw_EMM_Animation();
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
            Play_Music_Or_Sound(pic);
        }
        for (tx = x - 2; tx <= x + 2; tx++) {
            if (tx < 0) {
                wx = tx + 60;
            } else if (tx > 60) {
                wx = tx - 60;
            } else {
                wx = tx;
            }
            for (ty = y - 2; ty <= y + 2; ty++) {
                if (ty < 0 || ty > 40) continue;
                Enchant_Road_Square(wx, ty, p);
            }
        }
    }
    Dissolve_To_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    map_plane = saveP;
    map_view_x = saveX;
    map_view_y = saveY;
    return ok;
}

/*
 * Spell 0x48: picks a city (player 0 via Pick_Spell_Target(5), re-asking until Show_List_Box picks one of the
 * five kinds whose city_list f_43[9+kind] is 0, else AI_Pick_Spell_Ward_Target); if ok, shows the effect (player
 * 0, unowned city, or enemy_spells 1, square_explored set and wizard_records[0].f_482[22] > 0)
 * around setting f_43[9+kind] to player + 1.
 */
int far FUN_A889C(int player)
{
    int i;
    int city;
    int v2;
    int v3;
    int v4;
    int v5;
    int ok;
    int done;
    int choice;
    char *names[5];
    char *list[5];
    signed char kinds[5];
    unsigned char far *fp;
    register int n;

    names[0] = "Nature Ward";
    names[1] = "Sorcery Ward";
    names[2] = "Chaos Ward";
    names[3] = "Life Ward";
    names[4] = "Death Ward";
    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == 0) {
        done = 0;
        ok = 1;
        while (done == 0 && ok == 1) {
            ok = Pick_Spell_Target(5, &city, &v2, &v3, &v4, &v5, "Spell Ward");
            if (ok == 1) {
                if (((signed char far *)city_list[city].city_spells)[9] > 0 &&
                    ((signed char far *)city_list[city].city_spells)[10] > 0 &&
                    ((signed char far *)city_list[city].city_spells)[11] > 0 &&
                    ((signed char far *)city_list[city].city_spells)[12] > 0 &&
                    ((signed char far *)city_list[city].city_spells)[13] > 0) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x2C, 1, 0x96);
                    Show_Warning(message_buffer);
                } else {
                    for (i = 0; i < 5; i++) {
                        list[i] = "";
                        kinds[i] = -1;
                    }
                    n = 0;
                    if (city_list[city].city_spells[9] == 0) {
                        list[n] = names[0];
                        kinds[n] = 0;
                        n++;
                    }
                    if (city_list[city].city_spells[10] == 0) {
                        list[n] = names[1];
                        kinds[n] = 1;
                        n++;
                    }
                    if (city_list[city].city_spells[11] == 0) {
                        list[n] = names[2];
                        kinds[n] = 2;
                        n++;
                    }
                    if (city_list[city].city_spells[12] == 0) {
                        list[n] = names[3];
                        kinds[n] = 3;
                        n++;
                    }
                    if (city_list[city].city_spells[13] == 0) {
                        list[n] = names[4];
                        kinds[n] = 4;
                        n++;
                    }
                    choice = Show_List_Box(n, list, 0, "Select a Spell Ward To Cast");
                    if (choice != -1) {
                        done = 1;
                        choice = kinds[choice] + 9;
                    }
                }
            }
        }
    } else {
        ok = AI_Pick_Spell_Ward_Target(&city, &choice, player);
        choice += 9;
    }
    if (ok == 1) {
        if (player == 0 || city_list[city].owner == 0 ||
            (enemy_spells == 1 && square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] && wizard_records[0].enchantments[22] > 0)) {
            Open_City_Spell_View(city, 0x48, player);
        }
        fp = city_list[city].city_spells;
        fp[choice] = player + 1;
        if (player == 0 || city_list[city].owner == 0 ||
            (enemy_spells == 1 && square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] && wizard_records[0].enchantments[22] > 0)) {
            Run_City_Spell_View(city, 0x48, player);
        }
    }
}

/* Holy Arms: removes the Holy Weapon enchantment (0x800000) from every unit of the player,
   since Holy Arms now gives it to them all. */
void far Remove_Holy_Weapon_Enchantments(int player)
{
    register int unit;

    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].owner == player && (unit_list[unit].enchantments & 0x800000L)) {
            /* spelled out, not ^=: the compiler needs it so for the bytes */
            unit_list[unit].enchantments = unit_list[unit].enchantments ^ 0x800000L;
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

    city_list[city].city_spells[1] = 0;     /* Chaos Rift */
    city_list[city].city_spells[3] = 0;     /* Evil Presence */
    city_list[city].city_spells[4] = 0;     /* Cursed Lands */
    city_list[city].city_spells[7] = 0;     /* Famine */
    city_list[city].city_spells[5] = 0;     /* Pestilence */
    plane = city_list[city].plane;
    for (x = city_list[city].x - 2; x <= city_list[city].x + 2; x++) {
        /* the map is 60 squares wide; the original wraps only past 60, not at it */
        if (x < 0) {
            map_x = x + 60;
        } else if (x > 60) {
            map_x = x - 60;
        } else {
            map_x = x;
        }
        for (y = city_list[city].y - 2; y <= city_list[city].y + 2; y++) {
            if (y < 0 || y > 40) continue;
            if (Square_Has_Corruption(map_x, y, plane)) {
                Remove_Corruption(map_x, y, plane);
            }
        }
    }
    screen_transition = 3;
}

/* Subversion: every other computer wizard that has met the target wizard drops its Relations
   with it by 25 (to Hate, -100, at worst), both sides alike, and any peace treaty between them ends. */
void far Apply_Subversion(int target)
{
    register int wizard;

    for (wizard = 0; wizard < num_players; wizard++) {
        if (wizard == 0 || wizard == target) continue;
        if (wizard_records[wizard].contacted[target] != 1) continue;
        wizard_records[wizard].relations[target] -= 25;
        if (wizard_records[wizard].relations[target] < -100) {
            wizard_records[wizard].relations[target] = -100;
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
    if (player == 0) {
        Reset_Screen_Space();
        Apply_Nature_Awareness();
        Update_Wizard_Contacts();
        Undo_Space_To_Mark(screen_space);
    }
}
