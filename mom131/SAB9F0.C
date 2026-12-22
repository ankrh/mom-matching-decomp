#include "MOM.H"

/*
 * Gets a slot (First_Empty_Hero_Slot) and hero_stats[a] entry (Pick_Random_Hero) for a, failing with a
 * message_buffer message for a == 0 or past the unit_count limit; then Show_Hero_Offer for a == 0, else
 * Add_Hero.
 */
int far FUN_AB9F0(register int a, int b)
{
    int slot;
    int r;
    int j;

    slot = First_Empty_Hero_Slot(a);
    if (slot == -1) {
        if (a == 0) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x2F, 1, 0x96);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    j = Pick_Random_Hero(a, 1, b);
    if (j == -1 || (unit_count >= 950 && a != 0) || unit_count >= 980) {
        if (a == 0) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x30, 1, 0x96);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    if (a == 0) {
        if (hero_stats[a][j].abilities & 0x40000000L) {
            if (b == 1)
                Run_Summoning_Screen(-3, 3, a);
            else
                Run_Summoning_Screen(-30, 3, a);
        } else {
            if (b == 1)
                Run_Summoning_Screen(-2, 3, a);
            else
                Run_Summoning_Screen(-20, 3, a);
        }
        Reset_Screen_Space();
        r = Show_Hero_Offer(slot, j, b == 1 ? 1 : 3);
        if (r == 1) {
            map_focus_x = unit_list[unit_count - 1].x;
            map_focus_y = unit_list[unit_count - 1].y;
            map_plane = unit_list[unit_count - 1].plane;
            Select_Group_Of_Unit();
        }
    } else {
        if (enemy_spells == 1 && wizard_records[0].enchantments[22] > 0 && wizard_records[0].contacted[a] == 1) {
            if (hero_stats[a][j].abilities & 0x40000000L)
                Run_Summoning_Screen(-3, 3, a);
            else
                Run_Summoning_Screen(-2, 3, a);
        }
        Add_Hero(a, j, slot, 0);
        Make_Room_In_Group(unit_count - 1);
        hero_stats[a][j].level = -20;
    }
}
/* Like FUN_AB9F0, but for the fixed hero_stats[a] entry 34, failing if its f_00 is -20. */
int far FUN_ABC11(register int a)
{
    int slot;
    int r;
    int j;

    slot = First_Empty_Hero_Slot(a);
    if (slot == -1) {
        if (a == 0) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x31, 1, 0x96);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    if (hero_stats[a][34].level != -20)
        j = 34;
    else
        j = -1;
    if (unit_count >= 980 || (unit_count >= 950 && a != 0)) {
        if (a == 0) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x32, 1, 0x96);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    if (j == -1) {
        if (a == 0) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x33, 1, 0x96);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    if (a == 0) {
        Reset_Screen_Space();
        r = Show_Hero_Offer(slot, j, 1);
        if (r == 1) {
            map_focus_x = wizard_records[a].summoning_circle_x;
            map_focus_y = wizard_records[a].summoning_circle_y;
            map_plane = wizard_records[a].summoning_circle_plane;
            Select_Group_Of_Unit();
        }
    } else {
        Add_Hero(a, j, slot, 0);
        Make_Room_In_Group(unit_count - 1);
        hero_stats[a][j].level = -20;
    }
}

/*
 * Runs Strike_Unit_With_Spell on up to 5 random records of city_list[arg]'s List_City_Garrison list, passes the
 * result to Give_Slain_Hero_Items, and for f_12 == 0 appends the lost records to killed_units (f_03 = 110) and
 * Damage_City's positive counts to destroyed_buildings.
 */
void far FUN_ABD91(int arg)
{
    int idx;
    int n;
    int old_n;
    int j;
    int cnt;
    int list[9];
    int old_list[9];
    int buf[18];
    int arr[36];
    int i;
    int k;

    List_City_Garrison(arg, &n, list);
    old_n = n;
    Near_Copy(old_list, list, 18);
    cnt = 0;
    for (i = 0; i < 5 && n > 0; i++) {
        idx = Roll_Die(n) - 1;
        if (list[idx] > -1) {
            Strike_Unit_With_Spell(list[idx], 0x5B, &cnt, buf, 8);
        }
        List_City_Garrison(arg, &n, list);
    }
    found_items_at_square = 1;
    found_items_x = city_list[arg].x;
    found_items_y = city_list[arg].y;
    found_items_plane = city_list[arg].plane;
    Give_Slain_Hero_Items(city_list[arg].owner, cnt, buf);
    if (n != old_n && city_list[arg].owner == 0) {
        j = 0;
        for (i = 0; i < old_n; i++) {
            if (list[j] != old_list[i]) {
                if (num_killed_units < 20) {
                    killed_units[num_killed_units].unit_type = unit_list[old_list[i]].unit_type;
                    killed_units[num_killed_units].city = arg;
                    killed_units[num_killed_units].spell = 110;
                    num_killed_units = num_killed_units + 1;
                }
            } else {
                j++;
            }
        }
    }
    for (k = 0; k < 36; k++) {
        arr[k] = 0;
    }
    Damage_City(arg, 0, 5, arr);
    if (city_list[arg].owner == 0) {
        for (k = 0; k < 36; k++) {
            if (arr[k] > 0 && destroyed_buildings_count < 20) {
                destroyed_buildings[destroyed_buildings_count].city = arg;
                destroyed_buildings[destroyed_buildings_count].building = arr[k];
                destroyed_buildings_count++;
            }
        }
    }
}
/*
 * Appends Damage_City's positive counts for the city_list entries passing Spell_Passes_City_Defenses(0x71) with f_12
 * == 0 to destroyed_buildings, then the unit_list records no entry lists that Give_Slain_Hero_Items leaves at
 * 0 and have f_03 == -1 to killed_units.
 */
void far FUN_ABFDD(int arg)
{
    int i;
    int count;
    int a;
    int b;
    int c[3];
    int items[9];
    int list[36];
    register int j;
    char *flags;

    flags = Near_Allocate_First(unit_count);
    for (i = 0; i < unit_count; i++)
        flags[i] = 0;
    for (i = 0; i < city_count; i++) {
        List_City_Garrison(i, &count, items);
        for (j = 0; j < count; j++)
            flags[items[j]] = 1;
        if (Spell_Passes_City_Defenses(0x71, i, 0, 0) == 0)
            continue;
        if (city_list[i].owner == arg)
            continue;
        for (j = 0; j < 36; j++)
            list[j] = 0;
        Damage_City(i, 0, 1, list);
        if (city_list[i].owner == 0) {
            for (j = 0; j < 36; j++) {
                if (list[j] > 0 && destroyed_buildings_count < 20) {
                    destroyed_buildings[destroyed_buildings_count].city = i;
                    destroyed_buildings[destroyed_buildings_count].building = list[j];
                    destroyed_buildings_count++;
                }
            }
        }
    }
    for (i = 0; i < unit_count; i++) {
        if (flags[i] != 0)
            continue;
        a = unit_list[i].owner;
        b = 0;
        found_items_at_square = 1;
        found_items_x = unit_list[i].x;
        found_items_y = unit_list[i].y;
        found_items_plane = unit_list[i].plane;
        Strike_Unit_With_Spell(i, 0x73, &b, c, 0);
        Give_Slain_Hero_Items(a, b, c);
        if (a == 0 && unit_list[i].owner == -1 && num_killed_units < 20) {
            killed_units[num_killed_units].unit_type = unit_list[i].unit_type;
            killed_units[num_killed_units].city = -1;
            killed_units[num_killed_units].spell = 0x71;
            num_killed_units = num_killed_units + 1;
        }
    }
}
/* Stream of Life's turn effect: fully heals every unit in the city's garrison, except Death units
   (race 20) and undead ones (mutations bit 0x20). */
void far Stream_Of_Life_Heal_Garrison(int city)
{
    int count;
    int garrison[9];
    register int i;

    List_City_Garrison(city, &count, garrison);
    for (i = 0; i < count; i++) {
        if (unit_types[unit_list[garrison[i]].unit_type].race != 20
            && (unit_list[garrison[i]].mutations & 0x20) == 0)
            unit_list[garrison[i]].damage = 0;
    }
}

/*
 * Makes the hero of unit_type for the wizard player at their fortress, in hero_slot, with empty
 * item slots, its NAMES.LBX name and its level; resurrected (Resurrection) brings back the
 * level, and for the human the name and experience, it had when it died. Returns 1.
 */
int far Add_Hero(int player, int unit_type, int hero_slot, int resurrected)
{
    int i;

    /* BUG: Add_Unit's result goes unchecked, and the routine returns 1 all the same. Hero offers
       check only for 1000 units, so past Add_Unit's limit (over 950 units for a computer wizard,
       over 980 for the human) no unit is made: the last unit in unit_list, whoever's it is,
       becomes the hero instead. A computer wizard still pays for it; the human is offered it,
       and rejecting it removes that unit. */
    Add_Unit(unit_type, player, wizard_fortresses[player].x, wizard_fortresses[player].y, wizard_fortresses[player].plane, -1);
    unit_list[unit_count - 1].finished = 0;
    unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
    unit_list[unit_count - 1].hero_idx = hero_slot;
    wizard_records[player].heroes[hero_slot].unit_idx = unit_count - 1;
    Set_Hero_Item_Slots(unit_type, wizard_records[player].heroes[hero_slot].item_slots);
    for (i = 0; i < 3; i++)
        wizard_records[player].heroes[hero_slot].items[i] = -1;
    if (resurrected == 1) {
        if (player == 0) {
            /* the human's heroes keep their name and experience in player_heroes */
            Far_String_Copy(wizard_records[0].heroes[hero_slot].name, 0, &player_heroes[unit_type]);
            unit_list[unit_count - 1].experience = player_heroes[unit_type].experience;
            unit_list[unit_count - 1].level = Calc_Unit_Level(unit_count - 1);
        } else {
            Load_LBX_Records_To_Buffer("NAMES", 0, wizard_records[player].heroes[hero_slot].name, player * 35 + unit_type, 1, 13);
            /* a dead hero's level is stored as -(level + 1) */
            unit_list[unit_count - 1].level = abs(hero_stats[player][unit_type].level) - 1;
            unit_list[unit_count - 1].experience = level_experience[unit_list[unit_count - 1].level];
        }
    } else {
        Load_LBX_Records_To_Buffer("NAMES", 0, wizard_records[player].heroes[hero_slot].name, player * 35 + unit_type, 1, 13);
        if (hero_stats[player][unit_type].level > 6)
            hero_stats[player][unit_type].level = 6;
        unit_list[unit_count - 1].level = hero_stats[player][unit_type].level;
        unit_list[unit_count - 1].experience = level_experience[hero_stats[player][unit_type].level];
    }
    return 1;
}

/*
 * Picks one of the hero_stats[a] entries 0..33 with f_00 negative but not -20 (the last one, or
 * Pick_Hero_To_Resurrect's pick for a == 0, which also moves the new record to wizard_records[a]'s position),
 * makes it with Add_Hero and sets its f_00 to -20; fails past the unit_count limit.
 */
int far FUN_AC5A0(register int a)
{
    int i;
    int j;
    int slot;
    int list[34];
    int count;

    count = 0;
    if (unit_count >= 980 || (unit_count >= 950 && a != 0)) {
        Redraw_And_Show_Main_Screen();
        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x32, 1, 0x96);
        Show_Warning(message_buffer);
        return 0;
    }
    for (i = 0; i < 34; i++) {
        if (hero_stats[a][i].level < 0 && hero_stats[a][i].level != -20) {
            list[count] = i;
            count++;
        }
    }
    slot = First_Empty_Hero_Slot(a);
    if (a == 0) {
        if (count == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x34, 1, 0x96);
            Show_Warning(message_buffer);
            return 0;
        } else if (slot == -1) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x35, 1, 0x96);
            Show_Warning(message_buffer);
            return 0;
        } else {
            Reset_Screen_Space();
            Set_Draw_To_Back_Page();
            Redraw_Main_Screen();
            Show_Back_Page();
            if (count == 1)
                j = list[0];
            else
                j = Pick_Hero_To_Resurrect(count, list);
            Add_Hero(a, j, slot, 1);
            unit_list[unit_count - 1].x = wizard_records[a].summoning_circle_x;
            unit_list[unit_count - 1].y = wizard_records[a].summoning_circle_y;
            unit_list[unit_count - 1].plane = wizard_records[a].summoning_circle_plane;
            Make_Room_In_Group(unit_count - 1);
            Load_Spell_Animation(0x85);
            Load_Spell_Sound(0x85);
            Play_Overland_Spell_Animation(wizard_records[a].summoning_circle_x, wizard_records[a].summoning_circle_y, wizard_records[a].summoning_circle_plane);
            unit_list[unit_count - 1].finished = 0;
            unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
            if (a == 0) {
                map_focus_x = unit_list[unit_count - 1].x;
                map_focus_y = unit_list[unit_count - 1].y;
                map_plane = unit_list[unit_count - 1].plane;
                Select_Group_Of_Unit();
            }
        }
    } else {
        if (count == 0)
            return 0;
        if (slot == -1)
            return 0;
        j = list[count - 1];
        Add_Hero(a, j, slot, 1);
        Make_Room_In_Group(unit_count - 1);
    }
    hero_stats[a][j].level = -20;
}

/*
 * Whether Plane Shift may move the group on (x, y) of plane to the other plane: 0 if so; 1 if water
 * there it cannot cross, 2 if enemy units stand there, 3 if more than 9 units would be together.
 */
int far Check_Plane_Shift(register int x, int y, int plane)
{
    int count;
    int other_count;
    int other_plane;
    int units[9];
    int other_units[9];
    int move_types[6];
    register int result;

    result = 0;
    other_plane = 1 - plane;
    List_Square_Units(x, y, plane, &count, units);
    Get_Group_Move_Types(move_types, units, count);
    if (Square_Is_Sailable(x, y, other_plane)) {
        result = 1;
        /* swimming, sailing or flying */
        if (move_types[3] > 0 || move_types[4] > 0 || move_types[5] > 0)
            result = 0;
    }
    other_count = 0;
    List_Square_Units(x, y, other_plane, &other_count, other_units);
    if (other_count > 0) {
        if (unit_list[other_units[0]].owner == unit_list[units[0]].owner) {
            if (count + other_count > 9)
                result = 3;
        } else
            result = 2;
    }
    return result;
}

/*
 * For Plane Shift's animation: draws the map with the units on (x, y) of plane moved to the other
 * plane, copies that square's picture, without them, into spell_animation, then puts them back.
 */
void far Capture_Square_Without_Units(register int x, int y, int plane)
{
    int count;
    int screen_x;
    int screen_y;
    int units[9];
    register int i;

    screen_x = x;
    screen_y = y;
    Square_To_Map_View_Position(map_view_x, map_view_y, &screen_x, &screen_y);
    List_Square_Units(x, y, plane, &count, units);
    for (i = 0; i < count; i++)
        unit_list[units[i]].plane = 1 - unit_list[units[i]].plane;
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    /* a map square is 20 by 18 pixels */
    Copy_Screen_Rectangle_To_Bitmap(screen_x, screen_y, screen_x + 20, screen_y + 18, spell_animation);
    for (i = 0; i < count; i++)
        unit_list[units[i]].plane = (unit_list[units[i]].plane + 1) % 2;
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Set_Draw_To_Shown_Page();
}

/*
 * Fails if a wizard_records entry has f_482[20] > 0; else flips f_02 of the unit_list records at
 * the place Pick_Spell_Target (a == 0) or AI_Pick_Square_Spell_Target picks, animating it, unless Check_Plane_Shift objects (a
 * message_buffer message for a == 0); restores map_view_x/88/86 and returns the pick's result.
 */
int far FUN_ACA3D(register int a)
{
    int x;
    int y;
    int z;
    int sx;
    int sy;
    int r;
    int n;
    int t;
    int h;
    int kind;
    int other;
    int hdl;
    int save8A;
    int save88;
    int save86;
    int list[9];
    register int i;

    save8A = map_view_x;
    save88 = map_view_y;
    save86 = map_plane;
    n = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].enchantments[20] > 0) {
            if (a == 0) {
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x36, 1, 0x96);
                Show_Warning(message_buffer);
            }
            return 0;
        }
    }
    if (a == 0) {
        r = Pick_Spell_Target(1, &x, &y, &z, &sx, &sy, "Plane Shift");
        y = unit_list[x].y;
        z = unit_list[x].plane;
        x = unit_list[x].x;
    } else
        r = AI_Pick_Square_Spell_Target(1, &x, &y, &z, 0x84, a);
    other = (z + 1) % 2;
    if (r == 1) {
        List_Square_Units(x, y, z, &n, list);
        kind = Check_Plane_Shift(x, y, z);
        if (a == 0 || (kind == 0 && Square_Is_Visible(x, y, z) != 0)) {
            Reset_Screen_Space();
            Mark_Space(screen_space);
            hdl = Append_LBX_Entry_To_Space("soundfx", 0x6A, screen_space);
            Load_Spell_Sound(0x84);
            spell_animation = Allocate_Next_Space_Block(screen_space, 0x1E);
            h = Allocate_Next_Space_Block(screen_space, 0x1E);
            Show_Square_In_Map_View(&map_view_x, &map_view_y, x, y, z);
            map_plane = z;
            sx = x;
            sy = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &sx, &sy);
            if (spell_sound != -1)
                Play_Music_Or_Sound(spell_sound);
            Capture_Square_Without_Units(x, y, z);
            if (a == 0 || Square_Is_Visible(x, y, z) != 0) {
                for (i = 0; i < 0x65; i += 5) {
                    Copy_Bitmap(h, spell_animation);
                    Set_Draw_To_Back_Page();
                    Redraw_Main_Screen();
                    Dissolve_Bitmap(h, i);
                    Draw_Bitmap(sx, sy, h);
                    Apply_Palette();
                    Show_Back_Page();
                }
            }
        }
        if (kind == 0) {
            for (i = 0; i < n; i++)
                unit_list[list[i]].plane = (unit_list[list[i]].plane + 1) % 2;
            if (a == 0) {
                map_plane = (map_plane + 1) % 2;
                t = Group_Scouting_Range(a, x, y, map_plane);
                Make_Contacts_In_Scouting_Range(a, x, y, map_plane, t);
                Explore_Square(x, y, map_plane);
                Update_Visible_Squares();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            } else if (Square_Is_Visible(x, y, other) != 0)
                map_plane = (map_plane + 1) % 2;
        } else if (a == 0) {
            for (i = 0; i < n; i++)
                unit_list[list[i]].plane = (unit_list[list[i]].plane + 1) % 2;
            if (a == 0 || Square_Is_Visible(x, y, other) != 0) {
                map_plane = (map_plane + 1) % 2;
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                Explore_Square(x, y, map_plane);
                screen_transition = 3;
                Set_Draw_To_Back_Page();
                Redraw_Main_Screen();
                Show_Back_Page();
                screen_transition = 0;
                Update_Visible_Squares();
                Capture_Square_Without_Units(x, y, map_plane);
                for (i = 100; i >= 0x32; i -= 10) {
                    Copy_Bitmap(h, spell_animation);
                    Set_Draw_To_Back_Page();
                    Reset_Map_Draw();
                    Redraw_Main_Screen();
                    Dissolve_Bitmap(h, i);
                    Draw_Bitmap(sx, sy, h);
                    Apply_Palette();
                    Show_Back_Page();
                }
            }
            if (a == 0) {
                for (i = 0x32; i <= 100; i += 10) {
                    Copy_Bitmap(h, spell_animation);
                    Set_Draw_To_Back_Page();
                    Reset_Map_Draw();
                    Redraw_Main_Screen();
                    Dissolve_Bitmap(h, i);
                    Draw_Bitmap(sx, sy, h);
                    Apply_Palette();
                    Show_Back_Page();
                }
            }
            for (i = 0; i < n; i++)
                unit_list[list[i]].plane = 1 - unit_list[list[i]].plane;
            if (a == 0) {
                switch (kind) {
                case 1:
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x37, 1, 0x96);
                    Show_Warning(message_buffer);
                    break;
                case 2:
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x38, 1, 0x96);
                    Show_Warning(message_buffer);
                    break;
                case 3:
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x39, 1, 0x96);
                    Show_Warning(message_buffer);
                    break;
                }
            }
        }
        if (a == 0 || (kind == 0 && Square_Is_Visible(x, y, map_plane) != 0)) {
            Play_Music_Or_Sound(hdl);
            sx = x;
            sy = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &sx, &sy);
            map_plane = unit_list[list[0]].plane;
            Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            Capture_Square_Without_Units(x, y, map_plane);
            if (spell_sound != -1)
                Play_Music_Or_Sound(spell_sound);
            for (i = 100; i >= 0; i -= 5) {
                Copy_Bitmap(h, spell_animation);
                Set_Draw_To_Back_Page();
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Dissolve_Bitmap(h, i);
                Draw_Bitmap(sx, sy, h);
                Apply_Palette();
                Show_Back_Page();
            }
            Play_Music_Or_Sound(hdl);
        }
    }
    Undo_Space_To_Mark(screen_space);
    map_view_x = save8A;
    map_view_y = save88;
    map_plane = save86;
    return r;
}

/*
 * Great Wasting's effect each turn: Corruption on 4 to 6 random land squares (up to 50 tries
 * each) not yet corrupted and not within 2 squares of one of the casting wizard's own cities.
 */
void far Great_Wasting_Corrupt_Land(int player)
{
    int square;
    int num_squares;
    int tries;
    int x;
    int y;
    int plane;
    void *unused_1;  /* allocated and never used */
    void *unused_2;
    register int city;
    register int ok;

    unused_1 = Near_Allocate_First(50);
    unused_2 = Near_Allocate_Next(50);
    num_squares = Roll_Die(3) + 3;
    for (square = 0; square < num_squares; square++) {
        tries = 0;
        ok = 0;
        while (ok == 0 && tries < 50) {
            tries++;
            ok = 1;
            x = Roll_Die(60) - 1;
            y = Roll_Die(40) - 1;
            plane = Roll_Die(2) - 1;
            for (city = 0; city < city_count; city++) {
                if (city_list[city].plane == plane && city_list[city].owner == player
                    && Wrapped_Distance(city_list[city].x, city_list[city].y, x, y, 60) <= 2)
                    ok = 0;
            }
            if (Square_Is_Sailable(x, y, plane))
                ok = 0;
            if (Square_Has_Corruption(x, y, plane))
                ok = 0;
            if (ok == 1)
                square_flags[plane][y][x] = square_flags[plane][y][x] | 0x20;  /* not |=: that compiles differently */
        }
    }
}

/*
 * Gaia's Blessing's effect each turn on the squares within 2 of the city: each Desert turns to
 * Grasslands and each Volcano to Hills with a 10% chance, and Corruption lifts with a 20% chance.
 */
void far Gaias_Blessing_Restore_Land(int city)
{
    int plane;
    int wrapped_x;
    register int y;
    register int x;

    plane = city_list[city].plane;
    for (x = city_list[city].x - 2; x <= city_list[city].x + 2; x++) {
        if (x < 0)
            wrapped_x = x + 60;
        /* BUG: should be x >= 60: for a city at x 58 or 59, column 60 stays unwrapped, so the
           blessing skips the square at x 0 and acts on the next row's x 0 instead (or, on the
           bottom row, past the end of the plane's map) */
        else if (x > 60)
            wrapped_x = x - 60;
        else
            wrapped_x = x;
        for (y = city_list[city].y - 2; y <= city_list[city].y + 2; y++) {
            if (y < 0 || y >= 40)
                continue;
            if (Square_Is_Desert(wrapped_x, y, plane) && Roll_Die(100) <= 10)
                Change_Square_To_Grasslands(wrapped_x, y, plane);
            /* BUG: Square_Is_Volcano also counts a Chaos Node, so a Chaos Node near the city can
               turn into Hills */
            if (Square_Is_Volcano(wrapped_x, y, plane) && Roll_Die(100) <= 10)
                Change_Square_To_Hills(wrapped_x, y, plane);
            if (Square_Has_Corruption(wrapped_x, y, plane) && Roll_Die(100) <= 20)
                Remove_Corruption(wrapped_x, y, plane);
        }
    }
}

/*
 * Armageddon's effect each turn: raises 4 to 6 Volcanoes owned by the casting wizard on random
 * land squares (up to 50 tries each) that are no Volcano, river or node and not within 2 squares
 * of one of the wizard's own cities; then recounts the wizards' volcanoes.
 */
void far Armageddon_Raise_Volcanoes(int player)
{
    int volcano;
    int num_volcanoes;
    int tries;
    int x;
    int y;
    int plane;
    int tile;
    register int city;
    register int ok;

    num_volcanoes = Roll_Die(3) + 3;
    for (volcano = 0; volcano < num_volcanoes; volcano++) {
        tries = 0;
        ok = 0;
        while (ok == 0 && tries < 50) {
            tries++;
            ok = 1;
            x = Roll_Die(60) - 1;
            y = Roll_Die(40) - 1;
            plane = Roll_Die(2) - 1;
            if (Square_Is_Sailable(x, y, plane))
                ok = 0;
            if (Square_Is_Volcano(x, y, plane))
                ok = 0;
            if (Square_Is_River(x, y, plane))
                ok = 0;
            tile = square_terrain[plane][y][x] % 0x2FA;
            if (tile == 0xAA || tile == 0xA8 || tile == 0xA9)    /* Chaos, Sorcery, Nature Node */
                ok = 0;
            for (city = 0; city < city_count; city++) {
                if (city_list[city].plane == plane && city_list[city].owner == player
                    && Wrapped_Distance(city_list[city].x, city_list[city].y, x, y, 60) <= 2)
                    ok = 0;
            }
            if (ok == 1)
                Change_Square_To_Volcano(x, y, plane, player);
        }
    }
    Count_Volcanoes();
}

/*
 * Picks a place (Pick_Spell_Target for a == 0, re-asking with a message_buffer message unless
 * Square_Is_Sailable passes and its List_Square_Units list is empty or side a's and under 9, else
 * AI_Pick_Square_Spell_Target), animates it if shown (spell_animations == 1), then makes a unit_list record there
 * with Add_Unit.
 */
void far FUN_AD52E(int arg)
{
    register int a = arg;
    int x;
    int y;
    int z;
    int sx;
    int sy;
    int ok;
    int n;
    int list[9];
    register int r;

    if (a == 0) {
        ok = 0;
        r = 1;
        while (ok == 0 && r == 1) {
            r = Pick_Spell_Target(4, &x, &y, &z, &sx, &sy, "Floating Island");
            if (r != 1)
                continue;
            ok = 1;
            if (Square_Is_Sailable(x, y, z) == 0) {
                ok = 0;
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x3A, 1, 0x96);
                Show_Warning(message_buffer);
            }
            List_Square_Units(x, y, z, &n, list);
            if (n > 0) {
                if (unit_list[list[0]].owner != a) {
                    ok = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x3B, 1, 0x96);
                    Show_Warning(message_buffer);
                } else if (n == 9) {
                    ok = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x3C, 1, 0x96);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else
        r = AI_Pick_Square_Spell_Target(4, &x, &y, &z, 0x2B, a);
    if (r == 1) {
        if ((a == 0 || Square_Is_Visible(x, y, z) != 0) && spell_animations == 1) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Animation(0x2B);
            Load_Spell_Sound(0x2B);
            Play_Overland_Spell_Animation(x, y, z);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        Add_Unit(spell_data[43].f_20.w, a, x, y, z, -1);
    }
}

/*
 * Nightshade's effect each turn: tries to dispel each city spell on the city cast by a wizard other
 * than its owner, at strength 100 per Nightshade (counted in city_spells[0x5C - 0x43]).
 */
void far Nightshade_Dispel_City_Spells(register int city)
{
    int chance;
    int caster;
    unsigned char far *city_spells;
    int spell;
    register int i;

    city_spells = city_list[city].city_spells;
    for (i = 0; i < 26; i++) {
        if (city_spells[i] > 0 && city_spells[i] != city_list[city].owner + 1) {
            spell = City_Spell_To_Spell(i);
            caster = city_spells[i] - 1;
            chance = Cost_Against_Dispel(spell_data[spell].cost, caster, spell_data[spell].realm)
                + (signed char)city_list[city].city_spells[0x5C - 0x43] * 100;
            chance = (long)(signed char)city_list[city].city_spells[0x5C - 0x43] * 25000L / chance;
            if (Roll_Die(250) <= chance)
                city_spells[i] = 0;
        }
    }
}

/*
 * Picks a unit_list record (Pick_Spell_Target for a == 0, re-asking with a message_buffer message if its
 * f_05 is under 0x23, its unit_types f_1E has bit 0 or its f_17 has bits 0x3C, else AI_Pick_Unit_Spell_Target),
 * animates spell 0xAD there if shown, then sets f_05 to spell_data[173]'s and clears f_0E and
 * f_0C.
 */
int far FUN_AD83C(register int a)
{
    int u;
    int x;
    int y;
    int z;
    int sx;
    int ok;
    register int r;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (a == 0) {
        r = 1;
        ok = 0;
        while (r == 1 && ok == 0) {
            r = Pick_Spell_Target(0, &u, &x, &y, &z, &sx, "Lycanthropy");
            if (r != 1)
                continue;
            if (unit_list[u].unit_type < 0x23) {
                Redraw_And_Show_Main_Screen();
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x3E, 1, 0x96);
                Show_Warning(message_buffer);
            } else if (unit_types[unit_list[u].unit_type].abilities & 1) {
                Redraw_And_Show_Main_Screen();
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x3F, 1, 0x96);
                Show_Warning(message_buffer);
            } else if (unit_list[u].mutations & 0x3C) {
                Redraw_And_Show_Main_Screen();
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x40, 1, 0x96);
                Show_Warning(message_buffer);
            } else
                ok = 1;
        }
    } else
        r = AI_Pick_Unit_Spell_Target(0, &u, 0xAD, a);
    if (r == 1) {
        if (a == 0 || Square_Is_Visible(unit_list[u].x, unit_list[u].y, unit_list[u].plane) != 0) {
            Load_Spell_Sound(0xAD);
            Load_Spell_Animation(0xAD);
            Play_Overland_Spell_Animation(unit_list[u].x, unit_list[u].y, unit_list[u].plane);
            Redraw_And_Show_Main_Screen();
        }
        unit_list[u].unit_type = spell_data[173].f_20.b;
        unit_list[u].experience = 0;
        unit_list[u].level = 0;
    }
    Undo_Space_To_Mark(screen_space);
    return r;
}

/*
 * Picks a city_list entry (Pick_Spell_Target for a == 0, re-asking with a message_buffer message while its
 * f_42 is positive, else AI_Pick_City_Spell_Target), sets its f_42 to 1 between Open_City_Spell_View and Run_City_Spell_View, which run
 * for a == 0, f_12 == 0, or a shown (enemy_spells == 1, square_explored set,
 * wizard_records[0].f_482[22] > 0) place.
 */
int far FUN_ADA97(register int a)
{
    int u;
    int x;
    int y;
    int z;
    int sx;
    int r;
    int ok;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (a == 0) {
        ok = 0;
        r = 1;
        while (ok == 0 && r == 1) {
            r = Pick_Spell_Target(5, &u, &x, &y, &z, &sx, "Wall of Stone");
            if (r == 1) {
                if (city_list[u].buildings[0x42 - 0x1F] > 0) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x41, 1, 0x96);
                    Show_Warning(message_buffer);
                } else
                    ok = 1;
            }
        }
    } else
        r = AI_Pick_City_Spell_Target(5, &u, 3, a);
    if (r == 1) {
        if (a == 0 || city_list[u].owner == 0
            || (enemy_spells == 1
                && square_explored[city_list[u].plane][city_list[u].y][city_list[u].x] != 0
                && wizard_records[0].enchantments[22] > 0))
            Open_City_Spell_View(u, 3, a);
        city_list[u].buildings[0x42 - 0x1F] = 1;
        if (a == 0 || city_list[u].owner == 0
            || (enemy_spells == 1
                && square_explored[city_list[u].plane][city_list[u].y][city_list[u].x] != 0
                && wizard_records[0].enchantments[22] > 0))
            Run_City_Spell_View(u, 3, a);
    }
    Undo_Space_To_Mark(screen_space);
    return r;
}

/*
 * Picks a city_list entry (Pick_Spell_Target for a == 0, else AI_Pick_City_Spell_Target) and, between Open_City_Spell_View and
 * Run_City_Spell_View (0xD6), copies its f_0F/10/11 to wizard_records[a] and wizard_fortresses[a] (f_03 = 1)
 * and its f_0E to wizard_records[a].f_15; returns the pick's result.
 */
int far FUN_ADCA5(int arg)
{
    register int a = arg;
    int u;
    int x;
    int y;
    int z;
    int sx;
    register int r;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (a == 0) {
        do
            r = Pick_Spell_Target(5, &u, &x, &y, &z, &sx, "Spell of Return");
        while (r == 0);
    } else
        r = AI_Pick_City_Spell_Target(5, &u, 0x1C, a);
    if (r == 1) {
        Open_City_Spell_View(u, 0xD6, a);
        wizard_records[a].summoning_circle_x = city_list[u].x;
        wizard_records[a].summoning_circle_y = city_list[u].y;
        wizard_records[a].summoning_circle_plane = city_list[u].plane;
        wizard_fortresses[a].x = city_list[u].x;
        wizard_fortresses[a].y = city_list[u].y;
        wizard_fortresses[a].plane = city_list[u].plane;
        wizard_fortresses[a].active = 1;
        wizard_records[a].capital_race = city_list[u].race;
        Run_City_Spell_View(u, 0xD6, a);
    }
    Undo_Space_To_Mark(screen_space);
    return r;
}


