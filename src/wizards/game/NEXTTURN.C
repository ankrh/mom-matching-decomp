/*
 * Next Turn and the start of a new overland turn: dead units cleared out of the unit list, the
 * human player's production reports, every unit's moves and orders renewed, and the wizards met
 * through Nature Awareness; also the scouting range of the units on a square.
 */
#include "GLOBALS.H"
int completed_building;
/* Deletes from unit_list every dead unit (owner not a player 0..5; Remove_Unit sets -1),
   lowering by one each wizard's hero unit index above it. */
void far Delete_Dead_Units(void)
{
    register int unit;
    register int player;
    int hero;
    int unused_unit_type;  /* read and never used; the original reads it */
    unit = 0;
    while (unit < unit_count) {
        unused_unit_type = unit_list[unit].unit_type;
        if (unit_list[unit].owner < 0 || unit_list[unit].owner > PLAYER_NEUTRAL) {
            Far_Delete_Record(unit, unit_list, sizeof(struct Overland_Unit), unit_count);
            for (player = 0; player < num_players; player++) {
                for (hero = 0; hero < 6; hero++) {
                    if (wizard_records[player].heroes[hero].unit_idx != -1 &&
                        wizard_records[player].heroes[hero].unit_idx > unit)
                        wizard_records[player].heroes[hero].unit_idx--;
                }
            }
            unit_count--;
        } else {
            unit++;
        }
    }
}

/* Returns the longest scouting range among the player's units on the square (x, y, plane),
   counting units in a tower on either plane; at least 1. */
int far Group_Scouting_Range(int player, int x, int y, int plane)
{
    register int i;
    char range = 1;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player &&
            (unit_list[i].plane == plane || unit_list[i].in_tower == 1) &&
            unit_list[i].x == x && unit_list[i].y == y &&
            unit_list[i].scouting > range)
            range = unit_list[i].scouting;
    }
    return range;
}

/* An empty routine; nothing calls it. */
void far Unused_Turn_Stub(void)
{
}

/* Runs Next Turn: ends the overland turn, shows the human player's production reports, each with
   the city screen (an item a city can no longer produce, which it trades for Housing, or a building
   completed), and starts the new turn: the units' moves, an overland spell whose casting is done,
   and the next unit to move.
   Changed in CP 1.60 (W032FIX): it autosaves the game as its last step, once the new turn has
   started.
   Changed in CP 1.60 (W347FIX): while a computer wizard's Time Stop is in force it neither picks
   nor starts the human player's next unit to move.
   Changed in CP 1.60 (W566FEAT): with the Grand Vizier on, the turn's production reports and their
   city screens are not shown. */
void far Run_Next_Turn(void)
{
    register int report;
    register int item;  /* a building index, or a unit type + 100 */
    char building_name[20];
    int saved_plane;
    Delete_Dead_Units();
    Update_Units_In_Towers();
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Reset_Map_Draw();
    Process_End_Of_Turn();
    Load_Pictures_For_Overland();
    Delete_Dead_Units();
    Update_Units_In_Towers();
    if (end_of_turn_summary == 1)
        Run_Chancellor_Screen(0);
    if (num_production_reports > 0) {
        Empty_Player_Group_Hook(human_player);
        for (report = 0; report < num_production_reports; report++) {
            if (production_reports[report].city != -1) {
                cur_city = production_reports[report].city;
                saved_plane = map_plane;
                map_plane = city_list[cur_city].plane;
                if (production_reports[report].producing < 0) {
                    /* no message when the Grand Vizier is to choose (-4) */
                    if (city_list[cur_city].producing != PRODUCING_COMPUTER_CHOOSES) {
                        strcpy(message_buffer, "The ");
                        strcat(message_buffer, city_size_names[city_list[cur_city].size]);
                        strcat(message_buffer, " of ");
                        Far_String_Copy(near_buffer, 0, &city_list[cur_city]);
                        strcat(message_buffer, near_buffer);
                        strcat(message_buffer, " can no longer produce ");
                        item = city_list[cur_city].producing;
                        if (item >= 100) {
                            item -= 100;
                            strcat(message_buffer, unit_types[item].name);
                        } else {
                            Far_String_Copy(building_name, 0, &building_data[item]);
                            strcat(message_buffer, Indefinite_Article((int)building_name));
                            strcat(message_buffer, " ");
                            strcat(message_buffer, building_name);
                        }
                        strcat(message_buffer, ".");
                        Show_Warning(message_buffer);
                    }
                    city_list[cur_city].producing = BUILDING_HOUSING;
                } else {
                    completed_building = production_reports[report].producing;
                    Center_Map_View(&map_view_x, &map_view_y, city_list[cur_city].x, city_list[cur_city].y, map_plane);
                    Show_Building_Completed(5, 101, cur_city, completed_building);
                }
                cur_screen = SCREEN_CITY;
                Run_City_Screen();
                Stop_Group_Blink();
                map_plane = saved_plane;
                production_reports[report].city = -1;
            }
        }
    }
    cur_screen = SCREEN_MAIN;
    num_production_reports = 0;
    Reset_Unit_Turns();
    Empty_Player_Group_Hook(human_player);
    Empty_Overland_Update_Hook();
    if (wizard_records[human_player].casting_cost_left <= 0 && wizard_records[human_player].casting_spell > 0)
        Cast_Overland_Spell(human_player);
    all_units_moved = 0;
    Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
    Start_Group_Blink();
}

/* Starts the turn of every unit but the human player's (a loaded game keeps theirs as saved), as
   Reset_Unit_Turns does for all, then runs Update_Wizard_Contacts. */
void far Reset_Computer_Unit_Turns(void)
{
    int unit;
    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].owner != human_player) {
            unit_list[unit].finished = 0;
            /* patrol, build road and casting go on: the unit stays finished */
            if (unit_list[unit].order == ORDER_PATROL || unit_list[unit].order == ORDER_BUILD_ROAD ||
                unit_list[unit].order == ORDER_CASTING)
                unit_list[unit].finished = 1;
            if (unit_list[unit].order == ORDER_WAIT || unit_list[unit].order == ORDER_DONE)
                unit_list[unit].order = ORDER_NONE;
            unit_list[unit].movement = Calculate_Unit_Movement(unit);
            unit_list[unit].moves = unit_list[unit].movement;
            if (unit_list[unit].mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) {
                unit_list[unit].moves = 0;
                unit_list[unit].finished = 1;
            }
        }
    }
    Update_Wizard_Contacts();
}

/* Starts every unit's turn: full moves, wait and done orders cleared, units on patrol, building
   a road, casting or in Stasis finished; then runs Update_Wizard_Contacts. */
void far Reset_Unit_Turns(void)
{
    register int unit;
    for (unit = 0; unit < unit_count; unit++) {
        unit_list[unit].finished = 0;
        /* patrol, build road and casting go on: the unit stays finished */
        if (unit_list[unit].order == ORDER_PATROL || unit_list[unit].order == ORDER_BUILD_ROAD ||
            unit_list[unit].order == ORDER_CASTING)
            unit_list[unit].finished = 1;
        if (unit_list[unit].order == ORDER_WAIT || unit_list[unit].order == ORDER_DONE)
            unit_list[unit].order = ORDER_NONE;
        unit_list[unit].movement = Calculate_Unit_Movement(unit);
        unit_list[unit].moves = unit_list[unit].movement;
        if (unit_list[unit].mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) {
            unit_list[unit].moves = 0;
            unit_list[unit].finished = 1;
        }
    }
    Update_Wizard_Contacts();
}

/* Marks each wizard as having met itself, and a wizard under Nature Awareness and every other
   wizard with a unit that is not under Invisibility as having met each other; then works out the
   human player's sight anew (Update_Visible_Squares). */
void far Update_Wizard_Contacts(void)
{
    register int player, unit;
    for (player = 0; player < num_players; player++) {
        wizard_records[player].contacted[player] = 1;
        if (wizard_records[player].enchantments[GLOBAL_NATURE_AWARENESS] != 0) {
            for (unit = 0; unit < unit_count; unit++) {
                if (unit_list[unit].owner != PLAYER_NONE && unit_list[unit].owner != player &&
                    unit_list[unit].owner != PLAYER_NEUTRAL &&
                    !(unit_list[unit].enchantments & ENCHANTMENT_INVISIBILITY)) {
                    wizard_records[player].contacted[unit_list[unit].owner] = 1;
                    wizard_records[unit_list[unit].owner].contacted[player] = 1;
                }
            }
        }
    }
    Update_Visible_Squares();
}

