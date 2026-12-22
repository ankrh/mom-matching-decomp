#include "MOM.H"
/*
 * Resolves an attack by player p1's units on p2 (a stack, city combat_target_idx or lair
 * combat_target_idx by combat_target_type): asks before breaking a treaty, fights via Run_Combat
 * (human player) or Resolve_Strategic_Combat, moves the winners, updates relations and city ownership, and
 * returns 1 if the attacker won. Create_Lair_Guards creates units from two unit types, up to a total of
 * nine. FUN_73718 gathers the human player's units at a unit's location and resolves their attack
 * on another unit's owner. Show_Combat_Square_Briefly temporarily centers the view on combat_x, combat_y,
 * combat_plane, updates the display, and restores the previous coordinates.
 */
int far FUN_72D60(int p1, int p2, int count, int *units)
{
    int result;
    int attacker;
    int stacks;
    int l8;
    int flag;
    int buf[18];
    register int i;
    register int defender;

    flag = 0;
    city_razed = 0;
    num_cur_group_units = 0;
    attacker = p1;
    defender = p2;
    for (i = 0; i < count; i++) {
        unit_list[units[i]].x = attack_from_x;
        unit_list[units[i]].y = attack_from_y;
    }
    if (attacker == 5) {
        switch (combat_target_type) {
        case 0:
            if (unit_list[defender].owner == 5) {
                for (i = 0; i < count; i++)
                    unit_list[units[i]].order = 0;
                combat_target_idx = -1;
                combat_target_type = -1;
                return 0;
            }
            break;
        case 1:
            if (city_list[combat_target_idx].owner == 5) {
                for (i = 0; i < count; i++)
                    unit_list[units[i]].order = 0;
                combat_target_idx = -1;
                combat_target_type = -1;
                return 0;
            }
            break;
        case 5:
            for (i = 0; i < count; i++)
                unit_list[units[i]].order = 0;
            combat_target_idx = -1;
            combat_target_type = -1;
            return 0;
            break;
        }
    }
    switch (combat_target_type) {
    case 0:
        combat_x = unit_list[defender].x;
        combat_y = unit_list[defender].y;
        combat_plane = unit_list[defender].plane;
        defender = unit_list[defender].owner;
        break;
    case 1:
        wizard_records[5].banner = 5;
        combat_x = city_list[combat_target_idx].x;
        combat_y = city_list[combat_target_idx].y;
        combat_plane = city_list[combat_target_idx].plane;
        stacks = 0;
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == combat_x && unit_list[i].y == combat_y &&
                unit_list[i].plane == combat_plane && unit_list[i].owner == defender)
                stacks++;
        }
        break;
    case 5:
        wizard_records[5].banner = 5;
        Create_Lair_Guards(combat_target_idx);
        combat_x = lair_sites[combat_target_idx].x;
        combat_y = lair_sites[combat_target_idx].y;
        combat_plane = lair_sites[combat_target_idx].plane;
        break;
    }
    if (attacker < 5 && defender < 5 && (combat_target_type == 1 || combat_target_type == 0) &&
        (wizard_records[defender].treaty[attacker] == 2 || wizard_records[defender].treaty[attacker] == 1)) {
        if (attacker == human_player) {
            strcpy(message_buffer, "You have a treaty with ");
            strcat(message_buffer, wizard_records[defender].name);
            strcat(message_buffer, ".  Do you still wish to attack?");
            if (Show_Confirm_Box(message_buffer) == 0) {
                combat_target_idx = -1;
                combat_target_type = -1;
                return 0;
            } else if (attacker < 6 && defender < 6) {
                Change_Relations(-40, attacker, defender, 5, 0, 0);
                Break_Treaty(defender, attacker);
            }
        } else {
            for (i = 0; i < count; i++)
                unit_list[units[i]].order = 0;
            combat_target_idx = -1;
            combat_target_type = -1;
            return 0;
        }
    }
    if (combat_target_type == 1 && stacks < 1) {
        result = 1;
        l8 = 0;
        Conquer_Undefended_City(count, units);
    } else if ((attacker == human_player || defender == human_player) && strategic_combat_only == 0) {
        Fade_Music_And_Stop_Sound();
        result = Run_Combat(attacker, defender, units, count, combat_x, combat_y, combat_plane, (int)&l8,
            (int)buf);
        Play_Background_Music();
    } else {
        result = Resolve_Strategic_Combat(units, count, combat_x, combat_y, combat_plane, (int)&l8, (int)buf);
        l8 = 0;
    }
    if (result == 1) {
        for (i = 0; i < count; i++) {
            if (unit_list[units[i]].owner == 100) {
                unit_list[units[i]].owner = attacker;
                unit_list[units[i]].finished = 1;
            } else {
                unit_list[units[i]].x = combat_x;
                unit_list[units[i]].y = combat_y;
                unit_list[units[i]].plane = combat_plane;
            }
        }
        found_items_at_square = 1;
        found_items_x = combat_x;
        found_items_y = combat_y;
        found_items_plane = combat_plane;
        Give_Slain_Hero_Items(attacker, l8, buf);
        found_items_at_square = 0;
        if (combat_target_type == 1 && city_list[combat_target_idx].owner != attacker) {
            if (city_list[combat_target_idx].size != 0) {
                if (attacker < 6 && defender < 6)
                    Change_Relations(-40, attacker, defender, 9, combat_target_idx, 0);
                if (attacker == 5 && (unit_types[unit_list[units[0]].unit_type].abilities & 1)) {
                } else {
                    if (attacker < 6 && defender < 6)
                        Declare_War(attacker, defender);
                    if (city_razed == 0) {
                        Change_City_Owner(combat_target_idx, attacker);
                        if (attacker != human_player)
                            city_list[combat_target_idx].producing = -4;
                    }
                }
            } else {
                if (attacker == 5 && (unit_types[unit_list[units[0]].unit_type].abilities & 1)) {
                } else
                    flag = 1;
            }
        }
    } else {
        Give_Slain_Hero_Items(defender, l8, buf);
        found_items_at_square = 0;
        if (combat_target_type == 1) {
            if (city_list[combat_target_idx].owner != defender) {
                if (city_list[combat_target_idx].size != 0) {
                    if (city_razed == 0)
                        Change_City_Owner(combat_target_idx, defender);
                } else
                    flag = 1;
            } else if (attacker < 6 && defender < 6 && city_list[combat_target_idx].size != 0) {
                if (Find_Fortress_City(defender) == combat_target_idx)
                    Change_Relations(-60, attacker, defender, 9, combat_target_idx, 0);
                else
                    Change_Relations(-20, attacker, defender, 9, combat_target_idx, 0);
            }
        }
    }
    Provoke_Hostility(attacker, defender);
    if (flag == 1) {
        Change_City_Owner(combat_target_idx, attacker);
        Remove_City(combat_target_idx);
        city_razed = 0;
    }
    if (city_razed == 1) {
        Change_City_Owner(combat_target_idx, attacker);
        Remove_City(combat_target_idx);
        city_razed = 0;
    }
    combat_target_idx = -1;
    combat_target_type = -1;
    FUN_D887C();
    Reset_Screen_Space();
    if (attacker == human_player || defender == human_player) {
        Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
        Redraw_And_Show_Main_Screen();
        Copy_Shown_Page_To_Back_Page();
    }
    return result;
}

/* Puts the guards left in lair_sites[lair] on the map as the neutral player's units for a combat,
   first guards then second, at most nine; guards of a normal unit type (below 154) are undead. */
void far Create_Lair_Guards(int lair)
{
    int num_created, num_guards;
    int i;
    num_guards = lair_sites[lair].guard1_count & 15;
    num_created = 0;
    for (i = 0; i < num_guards && num_created < 9; i++) {
        if (Add_Unit(lair_sites[lair].guard1_unit_type, 5, lair_sites[lair].x, lair_sites[lair].y,
                lair_sites[lair].plane, 2000) == 1) {
            if (lair_sites[lair].guard1_unit_type < 154)  /* not "|=": that compiles differently */
                unit_list[unit_count - 1].mutations = unit_list[unit_count - 1].mutations | 0x20;
            num_created++;
        }
    }
    num_guards = lair_sites[lair].guard2_count & 15;
    for (i = 0; i < num_guards && num_created < 9; i++) {
        if (Add_Unit(lair_sites[lair].guard2_unit_type, 5, lair_sites[lair].x, lair_sites[lair].y,
                lair_sites[lair].plane, 2000) == 1) {
            if (lair_sites[lair].guard2_unit_type < 154)
                unit_list[unit_count - 1].mutations = unit_list[unit_count - 1].mutations | 0x20;
            num_created++;
        }
    }
}

/* Sends a player's units standing at lair_sites[lair] against its guardians (the neutral player
   5); returns 1 if the player won. */
int far Attack_Lair(register int lair, register int player)
{
    int won;   /* the original's own local: returning the call directly changes the frame */
    int num_units;
    int units[9];

    List_Owner_Units_At(lair_sites[lair].x, lair_sites[lair].y, lair_sites[lair].plane,
        player, &num_units, units);
    won = FUN_72D60(player, 5, num_units, units);
    return won;
}

int far FUN_73718(int attacker, int unit, int plane)
{
    int count, y, z, defender;
    int units[9];
    register int u, x;

    u = unit;
    x = unit_list[u].x;
    y = unit_list[u].y;
    z = plane;
    defender = unit_list[attacker].owner;
    attack_from_x = x;
    attack_from_y = y;
    combat_target_type = 0;
    List_Owner_Units_At(x, y, z, human_player, &count, units);
    FUN_72D60(human_player, defender, count, units);
}

/* After an attack, makes the defender hostile toward the attacker (war if they are at war, none
   if allied) and restarts the defender's hostility timer at 16..25 turns. */
void far Provoke_Hostility(int attacker, int defender)
{
    wizard_records[defender].hostility[attacker] = 2;
    if (wizard_records[defender].treaty[attacker] >= 3)
        wizard_records[defender].hostility[attacker] = 3;
    if (wizard_records[defender].treaty[attacker] == 2)
        wizard_records[defender].hostility[attacker] = 0;
    wizard_records[defender].hostility_timer = Roll_Die(10) + 15;
}

/* Briefly shows the combat's square (combat_x, combat_y, combat_plane) on the overland main
   screen, drawn and held for 6 ticks, then puts the map view's position back as it was. */
void far Show_Combat_Square_Briefly(void)
{
    int saved_view_x, saved_view_y, view_x, view_y;
    saved_view_x = map_view_x;
    saved_view_y = map_view_y;
    /* LATENT BUG: view_x, view_y are never set before Show_Square_In_Map_View reads them as the
       current view; if the stack garbage happened to hold the square in view, the view would be
       scrolled from that garbage instead of centred. Nothing in the game calls this routine. */
    Show_Square_In_Map_View(&view_x, &view_y, combat_x, combat_y, combat_plane);
    map_view_x = view_x;
    map_view_y = view_y;
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(view_x, view_y, combat_plane);
    Reset_Map_Draw();
    Build_Main_Screen_Minimap();
    Draw_Main_Screen(&view_x, &view_y, combat_plane, view_x, view_y, human_player);
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Reset_Map_Draw();
    Mark_Time();
    Wait_Ticks_After_Mark(6);
    map_view_x = saved_view_x;
    map_view_y = saved_view_y;
}

