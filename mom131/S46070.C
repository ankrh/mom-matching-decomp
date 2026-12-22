/*
 * Delete_Dead_Units deletes the dead units (owner outside 0..5) from unit_list and moves the heroes' unit indexes down to match.
 * Group_Scouting_Range returns the longest scouting range of a player's units on a square, at least 1.
 * FUN_46204 is empty and never called.
 * FUN_46209 refreshes state, then for each pending production_reports entry either reports that a city can no longer produce its item (and resets its production) or runs FUN_3C6F1 for it, then resets the list and ends the turn steps for human_player.
 * FUN_46509 resets movement and status fields for units outside the current player.
 * FUN_4663C resets movement and status fields for all units, then calls FUN_46755.
 * FUN_46755 marks player pairs associated with eligible units, then calls Update_Visible_Squares.
 */
#include "MOM.H"
int completed_building;
/* Deletes from unit_list every dead unit (owner not a player 0..5; Remove_Unit sets -1),
   lowering by one each wizard's hero unit index above it. */
void far Delete_Dead_Units(void)
{
    register int unit;
    register int player;
    int hero;
    int unit_type;  /* read and never used; the original reads it */
    unit = 0;
    while (unit < unit_count) {
        unit_type = unit_list[unit].unit_type;
        if (unit_list[unit].owner < 0 || unit_list[unit].owner > 5) {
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
void far FUN_46204(void)
{
}

void far FUN_46209(void)
{
    register int i;
    register int k;
    char name[20];
    int saved;
    Delete_Dead_Units();
    Update_Units_In_Towers();
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Reset_Map_Draw();
    FUN_957C0();
    FUN_3A631();
    Delete_Dead_Units();
    Update_Units_In_Towers();
    if (end_of_turn_summary == 1)
        FUN_A0A45(0);
    if (num_production_reports > 0) {
        FUN_485E0(human_player);
        for (i = 0; i < num_production_reports; i++) {
            if (production_reports[i].city != -1) {
                cur_city = production_reports[i].city;
                saved = map_plane;
                map_plane = city_list[cur_city].plane;
                if (production_reports[i].producing < 0) {
                    if (city_list[cur_city].producing != -4) {
                        strcpy(message_buffer, "The ");
                        strcat(message_buffer, city_size_names[city_list[cur_city].size]);
                        strcat(message_buffer, " of ");
                        Far_String_Copy(near_buffer, 0, &city_list[cur_city]);
                        strcat(message_buffer, near_buffer);
                        strcat(message_buffer, " can no longer produce ");
                        k = city_list[cur_city].producing;
                        if (k >= 100) {
                            k -= 100;
                            strcat(message_buffer, unit_types[k].name);
                        } else {
                            Far_String_Copy(name, 0, &building_data[k]);
                            strcat(message_buffer, Indefinite_Article((int)name));
                            strcat(message_buffer, " ");
                            strcat(message_buffer, name);
                        }
                        strcat(message_buffer, ".");
                        FUN_CF636(message_buffer);
                    }
                    city_list[cur_city].producing = 2;
                } else {
                    completed_building = production_reports[i].producing;
                    FUN_4E4C0(&map_view_x, &map_view_y, city_list[cur_city].x, city_list[cur_city].y, map_plane);
                    FUN_3C6F1(5, 0x65, cur_city, completed_building);
                }
                cur_screen = 0;
                FUN_3A900();
                Stop_Group_Blink();
                map_plane = saved;
                production_reports[i].city = -1;
            }
        }
    }
    cur_screen = 5;
    num_production_reports = 0;
    FUN_4663C();
    FUN_485E0(human_player);
    FUN_45798();
    if (wizard_records[human_player].casting_cost_left <= 0 && wizard_records[human_player].casting_spell > 0)
        FUN_B29D4(human_player);
    all_units_moved = 0;
    FUN_46F75(human_player, &map_view_x, &map_view_y, &map_plane);
    Start_Group_Blink();
}

void far FUN_46509(void)
{
    int i;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != human_player) {
            unit_list[i].finished = 0;
            if (unit_list[i].order == 1 || unit_list[i].order == 2 || unit_list[i].order == 6)
                unit_list[i].finished = 1;
            if (unit_list[i].order == 5 || unit_list[i].order == 4)
                unit_list[i].order = 0;
            unit_list[i].movement = Calculate_Unit_Movement(i);
            unit_list[i].moves = unit_list[i].movement;
            if (unit_list[i].mutations & 0xC0) {
                unit_list[i].moves = 0;
                unit_list[i].finished = 1;
            }
        }
    }
    FUN_46755();
}

void far FUN_4663C(void)
{
    register int i;
    for (i = 0; i < unit_count; i++) {
        unit_list[i].finished = 0;
        if (unit_list[i].order == 1 || unit_list[i].order == 2 || unit_list[i].order == 6)
            unit_list[i].finished = 1;
        if (unit_list[i].order == 5 || unit_list[i].order == 4)
            unit_list[i].order = 0;
        unit_list[i].movement = Calculate_Unit_Movement(i);
        unit_list[i].moves = unit_list[i].movement;
        if (unit_list[i].mutations & 0xC0) {
            unit_list[i].moves = 0;
            unit_list[i].finished = 1;
        }
    }
    FUN_46755();
}

void far FUN_46755(void)
{
    register int i, j;
    for (i = 0; i < num_players; i++) {
        wizard_records[i].contacted[i] = 1;
        if (wizard_records[i].enchantments[7] != 0) {
            for (j = 0; j < unit_count; j++) {
                if (unit_list[j].owner != -1 && unit_list[j].owner != i &&
                    unit_list[j].owner != 5 && !(unit_list[j].enchantments & 0x8000L)) {
                    wizard_records[i].contacted[unit_list[j].owner] = 1;
                    wizard_records[unit_list[j].owner].contacted[i] = 1;
                }
            }
        }
    }
    Update_Visible_Squares();
}

