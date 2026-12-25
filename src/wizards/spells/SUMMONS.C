/*
 * Overland summoning of heroes and champions, Incarnation and Resurrection; Plane Shift, Floating
 * Island, Lycanthropy, Wall of Stone and the Spell of Return; and what lasting spells such as Chaos
 * Rift and Armageddon do each turn.
 */
#include "GLOBALS.H"

/*
 * Casts Summon Hero (HERO_KIND_ORDINARY) or Summon Champion (HERO_KIND_CHAMPION) for player: a random hero
 * of that kind for a free hero slot, offered to the human, joining a computer wizard. Returns 0 if no slot,
 * hero or room.
 * Changed in CP 1.60 (W473FEAT): the unit limits it checks are 1950 and 1980 instead of 950 and
 * 980.
 */
int far Cast_Summon_Hero_Or_Champion(int player, int kind)
{
    int hero_slot;
    int accepted;
    int hero;   /* the hero's unit type, its hero_stats index */

    hero_slot = First_Empty_Hero_Slot(player);
    if (hero_slot == -1) {
        if (player == PLAYER_HUMAN) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_SUMMON_HERO_NO_ROOM, 1, MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    hero = Pick_Random_Hero(player, 1, kind);
    if (hero == -1 || (unit_count >= MAX_UNITS_FOR_COMPUTER && player != PLAYER_HUMAN)
        || unit_count >= MAX_UNITS_FOR_ALL) {
        if (player == PLAYER_HUMAN) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_SUMMON_HERO_NO_ANSWER, 1,
                MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    if (player == PLAYER_HUMAN) {
        if (hero_stats[player][hero].abilities & HERO_FEMALE) {
            if (kind == HERO_KIND_ORDINARY)
                Run_Summoning_Screen(SUMMONED_HEROINE, RARITY_VERY_RARE, player);
            else
                Run_Summoning_Screen(SUMMONED_FEMALE_CHAMPION, RARITY_VERY_RARE, player);
        } else {
            if (kind == HERO_KIND_ORDINARY)
                Run_Summoning_Screen(SUMMONED_HERO, RARITY_VERY_RARE, player);
            else
                Run_Summoning_Screen(SUMMONED_CHAMPION, RARITY_VERY_RARE, player);
        }
        Reset_Screen_Space();
        accepted = Show_Hero_Offer(hero_slot, hero, kind == HERO_KIND_ORDINARY ? OFFER_SUMMONED : OFFER_CHAMPION);
        if (accepted == 1) {
            map_focus_x = unit_list[unit_count - 1].x;
            map_focus_y = unit_list[unit_count - 1].y;
            map_plane = unit_list[unit_count - 1].plane;
            Select_Group_Of_Unit();
        }
    } else {
        /* shown with the Enemy Spells option on to a human with Detect Magic who has met player */
        /* BUG: a computer wizard's Summon Champion is shown to the human as "Hero Summoned", not
           "Champion Summoned". kind is not tested here, so Run_Summoning_Screen gets SUMMONED_HERO
           or SUMMONED_HEROINE, never a champion's constant. */
        if (settings.enemy_spells == 1 && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0
            && wizard_records[PLAYER_HUMAN].contacted[player] == 1) {
            if (hero_stats[player][hero].abilities & HERO_FEMALE)
                Run_Summoning_Screen(SUMMONED_HEROINE, RARITY_VERY_RARE, player);
            else
                Run_Summoning_Screen(SUMMONED_HERO, RARITY_VERY_RARE, player);
        }
        Add_Hero(player, hero, hero_slot, 0);
        Make_Room_In_Group(unit_count - 1);
        hero_stats[player][hero].level = HERO_LEVEL_GONE;
    }
    /* LATENT BUG: were the spell Chaos or Death, Nature's Wrath would answer a successful cast
       only by chance. No value is returned on success, so Cast_Overland_Spell's ok holds whatever
       is left in AX; it reads ok only to test for Nature's Wrath, which answers only Chaos and
       Death spells, and both summonings are Arcane. */
}

/*
 * Casts Incarnation for player: the Chosen for a free hero slot, offered to the human,
 * joining a computer wizard. Returns 0 if no slot, no room, or the Chosen was already had.
 * Changed in CP 1.60 (W473FEAT): the unit limits it checks are 1950 and 1980 instead of 950 and
 * 980.
 */
int far Cast_Incarnation(int player)
{
    int hero_slot;
    int accepted;
    int hero;   /* the Chosen's unit type, or -1 once hired or gone */

    hero_slot = First_Empty_Hero_Slot(player);
    if (hero_slot == -1) {
        if (player == PLAYER_HUMAN) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_INCARNATION_NO_ROOM, 1, MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    /* only -20 counts as already had: Remove_Unit stores a Chosen who has died or left at its
       level, so Incarnation calls it back at that level */
    if (hero_stats[player][UNIT_HERO_CHOSEN].level != HERO_LEVEL_GONE)
        hero = UNIT_HERO_CHOSEN;
    else
        hero = -1;
    if (unit_count >= MAX_UNITS_FOR_ALL || (unit_count >= MAX_UNITS_FOR_COMPUTER && player != PLAYER_HUMAN)) {
        if (player == PLAYER_HUMAN) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_TOO_MANY_UNITS, 1, MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    if (hero == -1) {
        if (player == PLAYER_HUMAN) {
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_INCARNATION_ONLY_ONE, 1, MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
        }
        return 0;
    }
    if (player == PLAYER_HUMAN) {
        Reset_Screen_Space();
        accepted = Show_Hero_Offer(hero_slot, hero, OFFER_SUMMONED);
        if (accepted == 1) {
            map_focus_x = wizard_records[player].summoning_circle_x;
            map_focus_y = wizard_records[player].summoning_circle_y;
            map_plane = wizard_records[player].summoning_circle_plane;
            Select_Group_Of_Unit();
        }
    } else {
        Add_Hero(player, hero, hero_slot, 0);
        Make_Room_In_Group(unit_count - 1);
        hero_stats[player][hero].level = HERO_LEVEL_GONE;
    }
    /* LATENT BUG: were the spell Chaos or Death, Nature's Wrath would answer a successful cast
       only by chance. No value is returned on success, so Cast_Overland_Spell's ok holds whatever
       is left in AX; it reads ok only to test for Nature's Wrath, which answers only Chaos and
       Death spells, and Incarnation is Life. */
}

/*
 * Chaos Rift's effect each turn on the city: up to 5 strength-8 Lightning Bolts at random units of
 * its garrison, and a 5% chance for each building to be destroyed; the human is told of the losses.
 */
void far Chaos_Rift_Strike_City(int city)
{
    int pick;
    int count;
    int old_count;
    int survivor;       /* the next of garrison[] to match against old_garrison[] */
    int num_items;
    int garrison[MAX_STACK_UNITS];
    int old_garrison[MAX_STACK_UNITS];
    int items[18];      /* the slain heroes' items */
    int destroyed[NUM_BUILDINGS];  /* Damage_City's list of destroyed buildings */
    int i;
    int k;

    List_City_Garrison(city, &count, garrison);
    old_count = count;
    Near_Copy(old_garrison, garrison, sizeof(garrison));
    num_items = 0;
    for (i = 0; i < 5 && count > 0; i++) {
        pick = Roll_Die(count) - 1;
        if (garrison[pick] > -1) {
            Strike_Unit_With_Spell(garrison[pick], SPELL_LIGHTNING_BOLT, &num_items, items, 8);
        }
        List_City_Garrison(city, &count, garrison);
    }
    found_items_at_square = 1;
    found_items_x = city_list[city].x;
    found_items_y = city_list[city].y;
    found_items_plane = city_list[city].plane;
    Give_Items_To_Player(city_list[city].owner, num_items, items);
    if (count != old_count && city_list[city].owner == PLAYER_HUMAN) {
        survivor = 0;
        for (i = 0; i < old_count; i++) {
            /* BUG: a unit Chaos Rift slays can go unreported in the human's End of Turn Summary: such
               as one at the end of the garrison, and always the last to die if the whole garrison
               falls. List_City_Garrison leaves garrison[] past the new count as it was, so a slain
               unit can still match a stale entry there. */
            if (garrison[survivor] != old_garrison[i]) {
                if (num_killed_units < MAX_REPORT_ITEMS) {
                    killed_units[num_killed_units].unit_type = unit_list[old_garrison[i]].unit_type;
                    killed_units[num_killed_units].city = city;
                    killed_units[num_killed_units].spell = SPELL_CHAOS_RIFT;
                    num_killed_units += 1;
                }
            } else {
                survivor++;
            }
        }
    }
    for (k = 0; k < NUM_BUILDINGS; k++) {
        destroyed[k] = 0;
    }
    Damage_City(city, 0, 5, destroyed);
    if (city_list[city].owner == PLAYER_HUMAN) {
        for (k = 0; k < NUM_BUILDINGS; k++) {
            if (destroyed[k] > 0 && destroyed_buildings_count < MAX_REPORT_ITEMS) {
                destroyed_buildings[destroyed_buildings_count].city = city;
                destroyed_buildings[destroyed_buildings_count].building = destroyed[k];
                destroyed_buildings_count++;
            }
        }
    }
}

/*
 * Meteor Storm's effect each turn for the casting player: a 1% chance for each building of every
 * city not theirs to be destroyed, and a strike on every unit outside a city, the caster's too.
 */
void far Meteor_Storm_Strike(int player)
{
    int i;
    int count;
    int owner;
    int num_items;
    int items[NUM_HERO_ITEMS];       /* the slain hero's items */
    int garrison[MAX_STACK_UNITS];
    int destroyed[NUM_BUILDINGS];  /* Damage_City's list of destroyed buildings */
    int j;
    char *in_city;      /* by unit_list index: 1 for a unit in a city's garrison */

    in_city = Near_Allocate_First(unit_count);
    for (i = 0; i < unit_count; i++)
        in_city[i] = 0;
    for (i = 0; i < city_count; i++) {
        List_City_Garrison(i, &count, garrison);
        for (j = 0; j < count; j++)
            in_city[garrison[j]] = 1;
        /* BUG: a city's Nightshade stops a computer wizard's Meteor Storm by the human's casting
           cost and retorts, not the caster's. Spell_Passes_City_Defenses is passed the human (0)
           as the caster, not player. */
        if (Spell_Passes_City_Defenses(SPELL_METEOR_STORM, i, 0, 0) == 0)
            continue;
        if (city_list[i].owner == player)
            continue;
        for (j = 0; j < NUM_BUILDINGS; j++)
            destroyed[j] = 0;
        /* BUG: Meteor Storm spares the city after an outpost it strikes in city_list. Damage_City
           razes an outpost, moving the later cities down, and the loop goes on past the one now
           in its place. */
        Damage_City(i, 0, 1, destroyed);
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
    for (i = 0; i < unit_count; i++) {
        if (in_city[i] != 0)
            continue;
        owner = unit_list[i].owner;
        num_items = 0;
        found_items_at_square = 1;
        found_items_x = unit_list[i].x;
        found_items_y = unit_list[i].y;
        found_items_plane = unit_list[i].plane;
        Strike_Unit_With_Spell(i, SPELL_CALL_CHAOS, &num_items, items, 0);     /* with Call Chaos's damage */
        Give_Items_To_Player(owner, num_items, items);
        /* the human's, slain */
        if (owner == PLAYER_HUMAN && unit_list[i].owner == PLAYER_NONE && num_killed_units < MAX_REPORT_ITEMS) {
            killed_units[num_killed_units].unit_type = unit_list[i].unit_type;
            killed_units[num_killed_units].city = -1;
            killed_units[num_killed_units].spell = SPELL_METEOR_STORM;
            num_killed_units += 1;
        }
    }
}

/* Stream of Life's turn effect: fully heals every unit in the city's garrison, except Death
   fantastic units and undead units. */
void far Stream_Of_Life_Heal_Garrison(int city)
{
    int count;
    int garrison[MAX_STACK_UNITS];
    int i;

    List_City_Garrison(city, &count, garrison);
    for (i = 0; i < count; i++) {
        if (unit_types[unit_list[garrison[i]].unit_type].race != RACE_DEATH
            && (unit_list[garrison[i]].mutations & MUTATION_UNDEAD) == 0)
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

    /* BUG: a lair's prisoner, offered to the human when there are over 980 units, is never made:
       the last unit in unit_list, whoever's it is, takes the hero's slot, keeping its own type and
       owner, and if accepted is moved to the lair while the hero is gone for good; rejecting it
       removes that unit. Past Add_Unit's limit no unit is made, but its result goes unchecked and
       the routine returns 1 all the same. Hire offers stop at 947 units and the summonings at 950
       and 980, but Roll_Lair_Treasure checks no unit limit for a prisoner. */
    Add_Unit(unit_type, player, wizard_fortresses[player].x, wizard_fortresses[player].y,
        wizard_fortresses[player].plane, HOME_CITY_NONE);
    unit_list[unit_count - 1].finished = 0;
    unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
    unit_list[unit_count - 1].hero_idx = hero_slot;
    wizard_records[player].heroes[hero_slot].unit_idx = unit_count - 1;
    Set_Hero_Item_Slots(unit_type, wizard_records[player].heroes[hero_slot].item_slots);
    for (i = 0; i < NUM_HERO_ITEMS; i++)
        wizard_records[player].heroes[hero_slot].items[i] = -1;
    if (resurrected == 1) {
        if (player == PLAYER_HUMAN) {
            /* the human's heroes keep their name and experience in player_heroes */
            Far_String_Copy(wizard_records[PLAYER_HUMAN].heroes[hero_slot].name, 0, player_heroes[unit_type].name);
            unit_list[unit_count - 1].experience = player_heroes[unit_type].experience;
            unit_list[unit_count - 1].level = Calc_Unit_Level(unit_count - 1);
        } else {
            Load_LBX_Records_To_Buffer("NAMES", 0, wizard_records[player].heroes[hero_slot].name,
                player * NUM_HERO_TYPES + unit_type, 1, HERO_NAME_SIZE);
            /* a dead hero's level is stored as -(level + 1) */
            unit_list[unit_count - 1].level = abs(hero_stats[player][unit_type].level) - 1;
            unit_list[unit_count - 1].experience = level_experience[unit_list[unit_count - 1].level];
        }
    } else {
        Load_LBX_Records_To_Buffer("NAMES", 0, wizard_records[player].heroes[hero_slot].name,
            player * NUM_HERO_TYPES + unit_type, 1, HERO_NAME_SIZE);
        if (hero_stats[player][unit_type].level > HERO_LEVEL_GRAND_LORD)
            hero_stats[player][unit_type].level = HERO_LEVEL_GRAND_LORD;
        unit_list[unit_count - 1].level = hero_stats[player][unit_type].level;
        unit_list[unit_count - 1].experience = level_experience[hero_stats[player][unit_type].level];
    }
    return 1;
}

/*
 * Casts Resurrection for player: brings back one of their dead heroes (the human picks one, at the
 * summoning circle; a computer wizard gets the last in hero order, at its fortress). Returns 0 if
 * no dead hero, slot or room.
 * Changed in CP 1.60 (W473FEAT): the unit limits it checks are 1950 and 1980 instead of 950 and
 * 980.
 */
int far Cast_Resurrection(int player)
{
    int i;
    int hero;           /* the hero's unit type, its hero_stats index */
    int hero_slot;
    int dead_heroes[NUM_HERO_TYPES - 1];    /* the Chosen cannot be brought back */
    int count;

    count = 0;
    if (unit_count >= MAX_UNITS_FOR_ALL || (unit_count >= MAX_UNITS_FOR_COMPUTER && player != PLAYER_HUMAN)) {
        /* BUG: a computer wizard's Resurrection at 950 units or more shows the human the message on
           the unit limit. Unlike the routine's other messages, this one is shown without testing
           player == PLAYER_HUMAN. */
        Redraw_And_Show_Main_Screen();
        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_TOO_MANY_UNITS, 1, MESSAGE_RECORD_SIZE);
        Show_Warning(message_buffer);
        return 0;
    }
    /* dead heroes have a level of -(level + 1); -20 is hired or gone for good */
    for (i = 0; i < UNIT_HERO_CHOSEN; i++) {
        if (hero_stats[player][i].level < 0 && hero_stats[player][i].level != HERO_LEVEL_GONE) {
            dead_heroes[count] = i;
            count++;
        }
    }
    hero_slot = First_Empty_Hero_Slot(player);
    if (player == PLAYER_HUMAN) {
        if (count == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_DEAD_HEROES, 1, MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
            return 0;
        } else if (hero_slot == -1) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_RESURRECTION_NO_ROOM, 1, MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
            return 0;
        } else {
            Reset_Screen_Space();
            Set_Draw_To_Back_Page();
            Redraw_Main_Screen();
            Show_Back_Page();
            if (count == 1)
                hero = dead_heroes[0];
            else
                hero = Pick_Hero_To_Resurrect(count, dead_heroes);
            Add_Hero(player, hero, hero_slot, 1);
            unit_list[unit_count - 1].x = wizard_records[player].summoning_circle_x;
            unit_list[unit_count - 1].y = wizard_records[player].summoning_circle_y;
            unit_list[unit_count - 1].plane = wizard_records[player].summoning_circle_plane;
            Make_Room_In_Group(unit_count - 1);
            Load_Spell_Animation(SPELL_RESURRECTION);
            Load_Spell_Sound(SPELL_RESURRECTION);
            Play_Overland_Spell_Animation(wizard_records[player].summoning_circle_x,
                wizard_records[player].summoning_circle_y, wizard_records[player].summoning_circle_plane);
            unit_list[unit_count - 1].finished = 0;
            unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
            if (player == PLAYER_HUMAN) {
                map_focus_x = unit_list[unit_count - 1].x;
                map_focus_y = unit_list[unit_count - 1].y;
                map_plane = unit_list[unit_count - 1].plane;
                Select_Group_Of_Unit();
            }
        }
    } else {
        if (count == 0)
            return 0;
        if (hero_slot == -1)
            return 0;
        hero = dead_heroes[count - 1];
        Add_Hero(player, hero, hero_slot, 1);
        Make_Room_In_Group(unit_count - 1);
    }
    hero_stats[player][hero].level = HERO_LEVEL_GONE;
    /* LATENT BUG: were the spell Chaos or Death, Nature's Wrath would answer a successful cast
       only by chance. No value is returned on success, so Cast_Overland_Spell's ok holds whatever
       is left in AX; it reads ok only to test for Nature's Wrath, which answers only Chaos and
       Death spells, and Resurrection is Life. */
}

/*
 * Whether Plane Shift may move the group on (x, y) of plane to the other plane: a PLANE_SHIFT_
 * constant.
 */
int far Check_Plane_Shift(int x, int y, int plane)
{
    int count;
    int other_count;
    int other_plane;
    int units[MAX_STACK_UNITS];
    int other_units[MAX_STACK_UNITS];
    int move_types[NUM_GROUP_MOVE_TYPES];
    int result;

    result = PLANE_SHIFT_ALLOWED;
    other_plane = 1 - plane;
    List_Square_Units(x, y, plane, &count, units);
    Get_Group_Move_Types(move_types, units, count);
    if (Square_Is_Sailable(x, y, other_plane)) {
        result = PLANE_SHIFT_WATER;
        /* swimming, sailing or flying */
        if (move_types[MOVE_TYPE_SWIMMING] > 0 || move_types[MOVE_TYPE_SAILING] > 0 || move_types[MOVE_TYPE_FLYING] > 0)
            result = PLANE_SHIFT_ALLOWED;
    }
    /* BUG: Plane Shift can put a group in an enemy city that has no garrison, or on a node or lair whose
       monsters are not beaten, where it stands without having taken the city or fought. Only units on the
       square are looked for, not cities, nodes or lairs. */
    other_count = 0;
    List_Square_Units(x, y, other_plane, &other_count, other_units);
    if (other_count > 0) {
        if (unit_list[other_units[0]].owner == unit_list[units[0]].owner) {
            if (count + other_count > MAX_STACK_UNITS)
                result = PLANE_SHIFT_NO_ROOM;
        } else
            result = PLANE_SHIFT_ENEMIES;
    }
    return result;
}

/*
 * For Plane Shift's animation: draws the map with the units on (x, y) of plane moved to the other
 * plane, copies that square's picture, without them, into spell_animation, then puts them back.
 */
void far Capture_Square_Without_Units(int x, int y, int plane)
{
    int count;
    int screen_x;
    int screen_y;
    int units[MAX_STACK_UNITS];
    int i;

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
    Copy_Screen_Rectangle_To_Bitmap(screen_x, screen_y, screen_x + MAP_SQUARE_WIDTH,
        screen_y + MAP_SQUARE_HEIGHT, spell_animation);
    for (i = 0; i < count; i++)
        unit_list[units[i]].plane = (unit_list[units[i]].plane + 1) % 2;
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Set_Draw_To_Shown_Page();
}

/*
 * Casts Plane Shift for player: moves the group on the picked square to the other plane, with its
 * animation, unless Check_Plane_Shift bars it (then, if the human cast it, they see the group
 * bounce back and a message). Returns 1 if a target was picked, 0 if none was or any wizard's
 * Planar Seal is in effect.
 */
int far Cast_Plane_Shift(register int player)
{
    int x;              /* first the human's picked unit */
    int y;
    int plane;
    int screen_x;
    int screen_y;
    int picked;
    int count;
    int scouting;
    int frame;          /* the dissolving copy of spell_animation */
    int blocked;        /* Check_Plane_Shift's result */
    int other_plane;
    int sound;          /* SOUNDFX.LBX entry 106 */
    int old_view_x;
    int old_view_y;
    int old_map_plane;
    int units[MAX_STACK_UNITS];
    register int i;

    old_view_x = map_view_x;
    old_view_y = map_view_y;
    old_map_plane = map_plane;
    count = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].enchantments[GLOBAL_PLANAR_SEAL] > 0) {
            if (player == PLAYER_HUMAN) {
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_PLANAR_SEAL_STOPS_SHIFT, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Warning(message_buffer);
            }
            return 0;
        }
    }
    if (player == PLAYER_HUMAN) {
        picked = Pick_Spell_Target(TARGET_FRIENDLY_GROUP, &x, &y, &plane, &screen_x, &screen_y, "Plane Shift");
        y = unit_list[x].y;
        plane = unit_list[x].plane;
        x = unit_list[x].x;
    } else
        picked = AI_Pick_Square_Spell_Target(TARGET_FRIENDLY_GROUP, &x, &y, &plane, SPELL_PLANE_SHIFT, player);
    other_plane = (plane + 1) % 2;
    if (picked == 1) {
        List_Square_Units(x, y, plane, &count, units);
        blocked = Check_Plane_Shift(x, y, plane);
        /* the group fades out where it stands */
        if (player == PLAYER_HUMAN || (blocked == PLANE_SHIFT_ALLOWED && Square_Is_Visible(x, y, plane) != 0)) {
            Reset_Screen_Space();
            Mark_Space(screen_space);
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SILENCE, screen_space);
            Load_Spell_Sound(SPELL_PLANE_SHIFT);
            spell_animation = Allocate_Next_Space_Block(screen_space, 30);
            frame = Allocate_Next_Space_Block(screen_space, 30);
            Show_Square_In_Map_View(&map_view_x, &map_view_y, x, y, plane);
            map_plane = plane;
            screen_x = x;
            screen_y = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &screen_x, &screen_y);
            if (spell_sound != -1)
                Play_Music_Or_Sound(spell_sound);
            Capture_Square_Without_Units(x, y, plane);
            if (player == PLAYER_HUMAN || Square_Is_Visible(x, y, plane) != 0) {
                for (i = 0; i < 101; i += 5) {
                    Copy_Bitmap(frame, spell_animation);
                    Set_Draw_To_Back_Page();
                    Redraw_Main_Screen();
                    Dissolve_Bitmap(frame, i);
                    Draw_Bitmap(screen_x, screen_y, frame);
                    Apply_Palette();
                    Show_Back_Page();
                }
            }
        }
        if (blocked == PLANE_SHIFT_ALLOWED) {
            for (i = 0; i < count; i++)
                unit_list[units[i]].plane = (unit_list[units[i]].plane + 1) % 2;
            if (player == PLAYER_HUMAN) {
                map_plane = (map_plane + 1) % 2;
                scouting = Group_Scouting_Range(player, x, y, map_plane);
                Make_Contacts_In_Scouting_Range(player, x, y, map_plane, scouting);
                Explore_Square(x, y, map_plane);
                Update_Visible_Squares();
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            } else if (Square_Is_Visible(x, y, other_plane) != 0)
                /* BUG: when a computer wizard's group shifts from a square the human cannot see, on
                   the plane the human views, to one they can see, its arrival plays an unset sound
                   and copies the picture to an unset place in memory, corrupting it. map_plane, the
                   plane the human views, is set to the group's plane only if the human saw the
                   group fade out, which alone sets sound and frame; toggling it here shows the
                   arrival below without them. Fixed in CP 1.60 (W663FIX). */
                map_plane = (map_plane + 1) % 2;
        } else if (player == PLAYER_HUMAN) {
            /* the human sees the group shift across and bounce back */
            for (i = 0; i < count; i++)
                unit_list[units[i]].plane = (unit_list[units[i]].plane + 1) % 2;
            if (player == PLAYER_HUMAN || Square_Is_Visible(x, y, other_plane) != 0) {    /* always true here */
                map_plane = (map_plane + 1) % 2;
                Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
                Explore_Square(x, y, map_plane);
                screen_transition = TRANSITION_DISSOLVE;
                Set_Draw_To_Back_Page();
                Redraw_Main_Screen();
                Show_Back_Page();
                screen_transition = TRANSITION_NONE;
                Update_Visible_Squares();
                Capture_Square_Without_Units(x, y, map_plane);
                for (i = 100; i >= 50; i -= 10) {
                    Copy_Bitmap(frame, spell_animation);
                    Set_Draw_To_Back_Page();
                    Reset_Map_Draw();
                    Redraw_Main_Screen();
                    Dissolve_Bitmap(frame, i);
                    Draw_Bitmap(screen_x, screen_y, frame);
                    Apply_Palette();
                    Show_Back_Page();
                }
            }
            if (player == PLAYER_HUMAN) {      /* always true here */
                for (i = 50; i <= 100; i += 10) {
                    Copy_Bitmap(frame, spell_animation);
                    Set_Draw_To_Back_Page();
                    Reset_Map_Draw();
                    Redraw_Main_Screen();
                    Dissolve_Bitmap(frame, i);
                    Draw_Bitmap(screen_x, screen_y, frame);
                    Apply_Palette();
                    Show_Back_Page();
                }
            }
            for (i = 0; i < count; i++)
                unit_list[units[i]].plane = 1 - unit_list[units[i]].plane;
            if (player == PLAYER_HUMAN) {      /* always true here */
                switch (blocked) {
                case PLANE_SHIFT_WATER:
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_SHIFT_INTO_WATER, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                    break;
                case PLANE_SHIFT_ENEMIES:
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_SHIFT_INTO_COMBAT, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                    break;
                case PLANE_SHIFT_NO_ROOM:
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_SHIFT_NO_ROOM, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                    break;
                }
            }
        }
        /* the group fades in where it now stands */
        if (player == PLAYER_HUMAN || (blocked == PLANE_SHIFT_ALLOWED && Square_Is_Visible(x, y, map_plane) != 0)) {
            Play_Music_Or_Sound(sound);
            screen_x = x;
            screen_y = y;
            Square_To_Map_View_Position(map_view_x, map_view_y, &screen_x, &screen_y);
            map_plane = unit_list[units[0]].plane;
            Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            Capture_Square_Without_Units(x, y, map_plane);
            if (spell_sound != -1)
                Play_Music_Or_Sound(spell_sound);
            for (i = 100; i >= 0; i -= 5) {
                Copy_Bitmap(frame, spell_animation);
                Set_Draw_To_Back_Page();
                Reset_Map_Draw();
                Redraw_Main_Screen();
                Dissolve_Bitmap(frame, i);
                Draw_Bitmap(screen_x, screen_y, frame);
                Apply_Palette();
                Show_Back_Page();
            }
            Play_Music_Or_Sound(sound);
        }
    }
    Undo_Space_To_Mark(screen_space);
    map_view_x = old_view_x;
    map_view_y = old_view_y;
    map_plane = old_map_plane;
    return picked;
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
    void *unused_1;
    void *unused_2;
    register int city;
    int ok;

    unused_1 = Near_Allocate_First(50);
    unused_2 = Near_Allocate_Next(50);
    num_squares = Roll_Die(3) + 3;
    for (square = 0; square < num_squares; square++) {
        tries = 0;
        ok = 0;
        while (ok == 0 && tries < 50) {
            tries++;
            ok = 1;
            x = Roll_Die(MAP_WIDTH) - 1;
            y = Roll_Die(MAP_HEIGHT) - 1;
            plane = Roll_Die(2) - 1;
            for (city = 0; city < city_count; city++) {
                if (city_list[city].plane == plane && city_list[city].owner == player
                    && Wrapped_Distance(city_list[city].x, city_list[city].y, x, y, MAP_WIDTH) <= 2)
                    ok = 0;
            }
            if (Square_Is_Sailable(x, y, plane))
                ok = 0;
            if (Square_Has_Corruption(x, y, plane))
                ok = 0;
            if (ok == 1)
                square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_CORRUPTION;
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
            wrapped_x = x + MAP_WIDTH;
        /* BUG: for a city at x 58 or 59, Gaia's Blessing skips the squares at x 0 and acts on the
           next row's x 0 instead (or, from the bottom row, past the end of the plane's map). The
           test is x > 60, not x >= 60, so column 60 stays unwrapped. */
        else if (x > MAP_WIDTH)
            wrapped_x = x - MAP_WIDTH;
        else
            wrapped_x = x;
        for (y = city_list[city].y - 2; y <= city_list[city].y + 2; y++) {
            if (y < 0 || y >= MAP_HEIGHT)
                continue;
            if (Square_Is_Desert(wrapped_x, y, plane) && Roll_Die(100) <= 10)
                Change_Square_To_Grasslands(wrapped_x, y, plane);
            /* BUG: a Chaos Node near the city can turn into Hills. Square_Is_Volcano also counts a
               Chaos Node. Fixed in CP 1.60 (W492FIX). */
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
    int city;
    register int ok;

    num_volcanoes = Roll_Die(3) + 3;
    for (volcano = 0; volcano < num_volcanoes; volcano++) {
        tries = 0;
        ok = 0;
        while (ok == 0 && tries < 50) {
            tries++;
            ok = 1;
            x = Roll_Die(MAP_WIDTH) - 1;
            y = Roll_Die(MAP_HEIGHT) - 1;
            plane = Roll_Die(2) - 1;
            if (Square_Is_Sailable(x, y, plane))
                ok = 0;
            if (Square_Is_Volcano(x, y, plane))
                ok = 0;
            if (Square_Is_River(x, y, plane))
                ok = 0;
            tile = square_terrain[plane][y][x] % NUM_TERRAINS;
            if (tile == TERRAIN_CHAOS_NODE || tile == TERRAIN_SORCERY_NODE
                || tile == TERRAIN_NATURE_NODE)    /* Chaos, Sorcery, Nature Node */
                ok = 0;
            for (city = 0; city < city_count; city++) {
                if (city_list[city].plane == plane && city_list[city].owner == player
                    && Wrapped_Distance(city_list[city].x, city_list[city].y, x, y, MAP_WIDTH) <= 2)
                    ok = 0;
            }
            if (ok == 1)
                Change_Square_To_Volcano(x, y, plane, player);
        }
    }
    Count_Volcanoes();
}

/*
 * Casts Floating Island for player: makes the island on a water square that the human picks (not
 * one held by another wizard's units or by 9 of their own) or the computer's picker gives.
 */
void far Cast_Floating_Island(int player_arg)
{
    register int player = player_arg;
    int x;
    int y;
    int plane;
    int screen_x;
    int screen_y;
    int ok;
    int count;
    int units[MAX_STACK_UNITS];
    register int picked;

    if (player == PLAYER_HUMAN) {
        ok = 0;
        picked = 1;
        while (ok == 0 && picked == 1) {
            picked = Pick_Spell_Target(TARGET_SQUARE, &x, &y, &plane, &screen_x, &screen_y, "Floating Island");
            if (picked != 1)
                continue;
            ok = 1;
            if (Square_Is_Sailable(x, y, plane) == 0) {
                ok = 0;
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ISLAND_NOT_IN_WATER, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Warning(message_buffer);
            }
            List_Square_Units(x, y, plane, &count, units);
            if (count > 0) {
                if (unit_list[units[0]].owner != player) {
                    ok = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ISLAND_ENEMY_UNITS, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else if (count == MAX_STACK_UNITS) {
                    ok = 0;
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ISLAND_NO_ROOM, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                }
            }
        }
    } else
        picked = AI_Pick_Square_Spell_Target(TARGET_SQUARE, &x, &y, &plane, SPELL_FLOATING_ISLAND, player);
    if (picked == 1) {
        /* BUG: a computer wizard's Floating Island is shown to the human on a visible square even
           with the Enemy Spells option off. Unlike the other spells' tests, this one does not
           test settings.enemy_spells. Fixed in CP 1.60 (W754FIX). */
        if ((player == PLAYER_HUMAN || Square_Is_Visible(x, y, plane) != 0) && settings.spell_animations == 1) {
            ai_refresh_needed = 1;
            Reset_Screen_Space();
            Mark_Space(screen_space);
            Load_Spell_Animation(SPELL_FLOATING_ISLAND);
            Load_Spell_Sound(SPELL_FLOATING_ISLAND);
            Play_Overland_Spell_Animation(x, y, plane);
            Redraw_And_Show_Main_Screen();
            Undo_Space_To_Mark(screen_space);
        }
        /* Floating Island's unit type */
        Add_Unit(spell_data[SPELL_FLOATING_ISLAND].effect.w, player, x, y, plane, HOME_CITY_NONE);
    }
}

/*
 * Nightshade's effect each turn: tries to dispel each city spell on the city cast by a wizard other
 * than its owner, at strength 100 per Nightshade (counted in city_spells[CITY_SPELL_NIGHTSHADE]).
 */
void far Nightshade_Dispel_City_Spells(int city)
{
    int chance;
    int caster;
    unsigned char far *city_spells;
    int spell;
    int i;

    city_spells = city_list[city].city_spells;
    /* BUG: a city's Nightshade dispels itself every turn, unless there are as many as the owner's
       number + 1: Meteor Storm then strikes the city that turn past no Nightshade, and a city that
       has lost its Shrine, Temple, guilds and the like loses its Nightshade for good. The loop takes
       in CITY_SPELL_NIGHTSHADE, the Nightshade count itself, as if wizard count - 1 had cast a spell
       there; no spell has that number, so it costs 0 and the roll never fails.
       Count_Nightshade_In_Cities counts it anew only after Meteor Storm strikes, and skips such a
       city. */
    for (i = 0; i < NUM_CITY_SPELLS; i++) {
        if (city_spells[i] > 0 && city_spells[i] != city_list[city].owner + 1) {
            spell = City_Spell_To_Spell(i);
            caster = city_spells[i] - 1;
            chance = Cost_Against_Dispel(spell_data[spell].cost, caster, spell_data[spell].realm)
                + city_list[city].city_spells[CITY_SPELL_NIGHTSHADE] * 100;
            chance = city_list[city].city_spells[CITY_SPELL_NIGHTSHADE] * 25000L / chance;
            if (Roll_Die(250) <= chance)
                city_spells[i] = 0;
        }
    }
}

/*
 * Casts Lycanthropy for player: turns one of their normal units into Werewolves with no experience.
 * The human's pick refuses heroes, fantastic, Chaos Channeled and undead units; a computer wizard's
 * refuses the first two but not the last two (see the BUG below). Returns 1 if a unit was picked,
 * else 0.
 */
int far Cast_Lycanthropy(register int player)
{
    int unit;
    int y;              /* the pick's other outputs, unused for a unit */
    int plane;
    int screen_x;
    int screen_y;
    int ok;
    register int picked;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == PLAYER_HUMAN) {
        picked = 1;
        ok = 0;
        while (picked == 1 && ok == 0) {
            picked = Pick_Spell_Target(TARGET_FRIENDLY_UNIT, &unit, &y, &plane, &screen_x, &screen_y, "Lycanthropy");
            if (picked != 1)
                continue;
            if (unit_list[unit].unit_type < NUM_HERO_TYPES) {                          /* a hero */
                Redraw_And_Show_Main_Screen();
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_LYCANTHROPY_NOT_HEROES, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Warning(message_buffer);
            } else if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_FANTASTIC) {
                Redraw_And_Show_Main_Screen();
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_LYCANTHROPY_NOT_SUMMONED, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Warning(message_buffer);
            } else if (unit_list[unit].mutations & (MUTATION_DEMON_SKIN | MUTATION_DEMON_WINGS
                                                    | MUTATION_FIRE_BREATH | MUTATION_UNDEAD)) {
                Redraw_And_Show_Main_Screen();
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_LYCANTHROPY_NOT_CHANGED, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Warning(message_buffer);
            } else
                ok = 1;
        }
    } else
        /* BUG: a computer wizard may turn a Chaos Channeled or undead unit into Werewolves that
           keep their Demon Skin, Demon Wings, Fire Breath or undeath. Unlike the human's pick,
           AI_Pick_Unit_Spell_Target does not refuse units with those mutations. */
        picked = AI_Pick_Unit_Spell_Target(TARGET_FRIENDLY_UNIT, &unit, SPELL_LYCANTHROPY, player);
    if (picked == 1) {
        /* BUG: a computer wizard's Lycanthropy is shown to the human on a visible square even with
           the Enemy Spells option off. Unlike the other spells' tests, this one does not test
           settings.enemy_spells. Fixed in CP 1.60 (W754FIX). */
        if (player == PLAYER_HUMAN || Square_Is_Visible(unit_list[unit].x, unit_list[unit].y,
            unit_list[unit].plane) != 0) {
            Load_Spell_Sound(SPELL_LYCANTHROPY);
            Load_Spell_Animation(SPELL_LYCANTHROPY);
            Play_Overland_Spell_Animation(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
            Redraw_And_Show_Main_Screen();
        }
        unit_list[unit].unit_type = spell_data[SPELL_LYCANTHROPY].effect.b;    /* Werewolves */
        unit_list[unit].experience = 0;
        unit_list[unit].level = 0;
    }
    Undo_Space_To_Mark(screen_space);
    return picked;
}

/*
 * Casts Wall of Stone for player: builds City Walls in a city without them, shown in the city
 * spell view when the human casts it, owns the city, or has explored its square with Enemy Spells
 * on and Detect Magic in effect. Returns 1 if a city was picked, else 0.
 */
int far Cast_Wall_Of_Stone(register int player)
{
    int city;
    int y;              /* the pick's other outputs, unused for a city */
    int plane;
    int screen_x;
    int screen_y;
    int picked;
    int ok;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == PLAYER_HUMAN) {
        ok = 0;
        picked = 1;
        while (ok == 0 && picked == 1) {
            picked = Pick_Spell_Target(TARGET_FRIENDLY_CITY, &city, &y, &plane, &screen_x, &screen_y, "Wall of Stone");
            if (picked == 1) {
                if (city_list[city].buildings[BUILDING_CITY_WALLS] > REPLACED) {
                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_WALL_ALREADY_HERE, 1,
                        MESSAGE_RECORD_SIZE);
                    Show_Warning(message_buffer);
                } else
                    ok = 1;
            }
        }
    } else
        picked = AI_Pick_City_Spell_Target(TARGET_FRIENDLY_CITY, &city, SPELL_WALL_OF_STONE, player);
    if (picked == 1) {
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN
            || (settings.enemy_spells == 1
                && square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] != 0
                && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0))
            Open_City_Spell_View(city, SPELL_WALL_OF_STONE, player);
        city_list[city].buildings[BUILDING_CITY_WALLS] = BUILT;
        if (player == PLAYER_HUMAN || city_list[city].owner == PLAYER_HUMAN
            || (settings.enemy_spells == 1
                && square_explored[city_list[city].plane][city_list[city].y][city_list[city].x] != 0
                && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0))
            Run_City_Spell_View(city, SPELL_WALL_OF_STONE, player);
    }
    Undo_Space_To_Mark(screen_space);
    return picked;
}

/*
 * Casts the Spell of Return for a banished player: moves their fortress and summoning circle to
 * one of their cities, whose race becomes their capital race. The human cannot cancel the pick;
 * a computer wizard picks the city as for Move Fortress. Returns 1 if a city was picked, else 0;
 * its caller does not read it.
 */
int far Cast_Spell_Of_Return(int player_arg)
{
    register int player = player_arg;
    int city;
    int y;              /* the pick's other outputs, unused for a city */
    int plane;
    int screen_x;
    int screen_y;
    int picked;

    Reset_Screen_Space();
    Mark_Space(screen_space);
    if (player == PLAYER_HUMAN) {
        do
            picked = Pick_Spell_Target(TARGET_FRIENDLY_CITY, &city, &y, &plane, &screen_x, &screen_y,
                "Spell of Return");
        while (picked == 0);
    } else
        /* BUG: a banished computer wizard with no units in its cities spends its Spell of Return
           with no effect and stays banished. Move Fortress's pick, AI_Find_Move_Fortress_City,
           takes only a city whose own units rate above those at the old fortress, and finds none. */
        picked = AI_Pick_City_Spell_Target(TARGET_FRIENDLY_CITY, &city, SPELL_MOVE_FORTRESS, player);
    if (picked == 1) {
        Open_City_Spell_View(city, SPELL_SPELL_OF_RETURN, player);
        wizard_records[player].summoning_circle_x = city_list[city].x;
        wizard_records[player].summoning_circle_y = city_list[city].y;
        wizard_records[player].summoning_circle_plane = city_list[city].plane;
        wizard_fortresses[player].x = city_list[city].x;
        wizard_fortresses[player].y = city_list[city].y;
        wizard_fortresses[player].plane = city_list[city].plane;
        wizard_fortresses[player].active = 1;
        wizard_records[player].capital_race = city_list[city].race;
        Run_City_Spell_View(city, SPELL_SPELL_OF_RETURN, player);
    }
    Undo_Space_To_Mark(screen_space);
    return picked;
}
