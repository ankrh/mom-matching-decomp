#include "GLOBALS.H"
int work_picture_buf;
int screen_space;
int cur_screen;
int transition_zoom_steps;    /* frames of the zoom transition */
int transition_zoom_y;    /* screen y the zoom transition starts from */
int transition_zoom_x;    /* screen x the zoom transition starts from */
struct Random_Events far *random_events;
int num_cur_group_units;
struct Group_Unit cur_group_units[9];
char num_deserted_outposts;
char deserted_outpost_names[14][20];    /* names of the player's deserted outposts this turn */
char num_grown_outposts;
char grown_outposts[20];    /* city_list indices */
signed char num_production_reports;
struct Production_Report production_reports[20];
char destroyed_buildings_count;
struct Destroyed_Building destroyed_buildings[20];
signed char num_disbanded_units;
struct Disbanded_Unit disbanded_units[20];
char num_killed_units;
struct Killed_Unit killed_units[20];
char num_grown_cities;
unsigned char grown_cities[20];    /* city_list indices */
char num_city_deaths;
unsigned char city_deaths[20];    /* city_list indices */
char num_unit_spells_dissipated;
unsigned char unit_spells_dissipated[20];    /* unit_list indices */
char num_city_spells_dissipated;
unsigned char city_spells_dissipated[20];    /* city_list indices */
char global_spells_dissipated;    /* 1 if the player's global spells dissipated this turn */
int screen_transition;    /* the next page flip, a TRANSITION_ constant */
struct Path_Cache_Entry far *path_cache;
unsigned far *ai_square_threats[2];    /* per plane, y * 60 + x: others' unit and lair guard strength / 10
                                          (bits 0-13), 0x4000 owner at peace, 0x8000 city, lair or node */
char far *city_area_squares;
char far *shared_city_area_squares;
struct Path_Map far *path_map;
unsigned char far *terrain_minimap_colors;    /* by square_terrain tile */
char (far *square_movement_costs)[6][MAP_HEIGHT][MAP_WIDTH];
char (far *square_explored)[MAP_HEIGHT][MAP_WIDTH];
char (far *square_flags)[MAP_HEIGHT][MAP_WIDTH];
unsigned char (far *square_terrain_specials)[MAP_HEIGHT][MAP_WIDTH];
struct City_Data far *city_list;
struct Lair_Site far *lair_sites;
struct Tower_Site far *tower_sites;
struct Fortress_Site far *wizard_fortresses;
struct Magic_Node far *magic_nodes;
unsigned char (far *square_landmass)[MAP_HEIGHT][MAP_WIDTH];
char far *sailing_block_exits;
char far *walking_block_exits;
unsigned (far *square_terrain)[MAP_HEIGHT][MAP_WIDTH];
char far *racial_unrest[14];    /* [capital race][city race]: unrest in tens of percent */
int city_walls_build_picture;
int world_data_space_size;
int world_data_rest_block;
int picture_space;
int world_data_space;
int grand_vizier;
char unused_9D24[6];
int far *coastal_square_heads[2];    /* per plane, by square_landmass: first entry of its coastal squares, -1 none */
int far *coastal_square_next[2];    /* per plane: next entry of the same landmass, -1 last */
char far *coastal_square_y[2];    /* per plane: each entry's y (coastal_square_x its x) */
char far *coastal_square_x[2];
int ai_num_groups;
int far *ai_group_units[80];    /* per group: its units' unit_list indices, -1 for one already under orders */
signed char far *ai_group_sizes;    /* per group: entries in ai_group_units */
signed char far *ai_group_types;    /* per group: GROUP_TYPE_ constants */
signed char far *ai_group_plane;
signed char far *ai_group_y;
signed char far *ai_group_x;
int far *landmass_square_heads[2];    /* per plane, by square_landmass: first entry of its squares, -1 none */
int far *landmass_square_next[2];    /* per plane: next entry of the same landmass, -1 last */
char far *landmass_square_y[2];    /* per plane: each entry's y (landmass_square_x its x) */
char far *landmass_square_x[2];
int contxxx_emm_handle;
struct Overland_Unit far *unit_list;
struct Player_Hero far *player_heroes;
struct Wizard_Record wizard_records[5];
char unused_neutral_record_head[22];    /* wizard_records[5] (the neutrals'), portrait through capital_race;
                                           only saved and loaded */
char unused_neutral_banner;    /* banner of player 5, the neutrals, whose wizard record follows wizard_records; 5 */
char unused_neutral_after_banner[49];    /* wizard_records[5] at pad17 to 0x48; only saved and loaded */
int rampaging_monsters_counter;    /* grows by 1 to game_difficulty + 1 a turn; at 50 - 5 * game_difficulty
                                      monsters leave a lair */
char unused_neutral_after_rampaging[6];    /* wizard_records[5] at 0x4A to 0x50; only saved and loaded */
int raiders_counter;    /* grows by 1 to game_difficulty + 1 a turn; at 30 raiders leave a neutral city */
char unused_neutral_after_raiders[530];    /* wizard_records[5] at 0x52 to 0x264, where
                                              ai_target_landmass_arcanus_buf begins; only saved and loaded
                                              */
int ai_target_landmass_arcanus_buf[6];
int ai_target_landmass_myrror_buf[6];
int ai_landmass_plan_countdown_buf[8];
int unused_B93E[10];
int unused_B952[10];
int unused_B966[10];
int unused_B97A[10];
int ai_new_landmass_arcanus_buf[10];
int ai_new_landmass_myrror_buf[10];
int ai_new_landmass_x_arcanus_buf[10];
int ai_new_landmass_x_myrror_buf[10];
int ai_new_landmass_y_arcanus_buf[6];
int ai_new_landmass_y_myrror_buf[6];
int summoning_circle_countdown_buf[194];
struct Help_Region help_regions[14];
int unused_help_region14_entry;    /* help_regions[14].help_entry */
char unused_help_regions_after_14[28];    /* help_regions[14].x1 through help_regions[16] */
int unused_help_region17_entry;    /* help_regions[17].help_entry */
char unused_help_regions_after_17[328];    /* help_regions[17].x1 through help_regions[49], the last of the 50 */
int config_file_digi_io;
int config_file_digi_driver;    /* INSTALL's card code: 0 none, 0x10, 0x12, 0x18 ... 0x38 */
int config_file_digi_irq;
int config_file_midi_io;
int config_file_midi_driver;    /* INSTALL's card code: 0 none, 0x12, 0x18, 0x20 ... 0x38 */
int config_file_midi_irq;
int config_file_midi_dma;
char unused_config_file_rest[4];    /* CONFIG.MOM's last 4 of its 18 bytes, read but never used */
int unused_BD80;
int map_focus_y;
int map_focus_x;    /* map square the view last centred on; the next unit is sought nearest it */
int map_plane;    /* plane the main map shows: 0 Arcanus, 1 Myrror */
int map_view_y;    /* top row of the main map view */
int map_view_x;    /* left column of the main map view */
int human_player;    /* wizard_records index of the human player */
int cur_unit;
int game_turn;
int unit_count;
int city_count;
int game_difficulty;
int game_magic;
int land_size;
int num_players;
int sound_effects;
int background_music;
int event_music;
int unused_city_spell_events;
int unused_overland_spell_events;
int unused_summoning_events;
int end_of_turn_summary;
int raze_city;
int random_events_enabled;
int end_of_turn_wait;
int strategic_combat_only;
int auto_unit_information;
int enemy_moves;
int enemy_spells;
int spell_book_ordering;
int spell_animations;
int show_node_owners;
int expanding_help;
int sound_mode;
int input_mode;
int setup_difficulty;
int setup_opponents;
int setup_land_size;
int setup_magic;
int save_slot_used[8];
char saved_game_names[8][20];
int movement_animations;
char hall_of_fame_names[10][20];
int hall_of_fame_scores[10];
int hall_of_fame_races[10];
int city_resource_controls[7];    /* food eaten, food surplus, production, gold upkeep, gold surplus, power, research */
int *townsfolk_controls;    /* one per townsperson who is not a rebel */
int city_buy_disabled;    /* 1 when the Buy button is greyed out */
int *unused_buildings_sellable;    /* per building_data index: 0 if the city has it and cannot sell it back, else 1 */
int city_spells_down_control;
int city_spells_up_control;
int unused_city_control;
int city_map_y;    /* top row of the city screen's 5x5 map */
int city_map_x;    /* left column of the city screen's 5x5 map */
int num_city_view_area_controls;
int *city_view_area_controls;    /* one per city_view_areas entry */
int num_shown_city_spells;    /* at most 6 */
int unused_BF94;
int city_spells_scroll;    /* 1 when the city spell list has more than 6 and shows its scroll arrows */
int first_shown_city_spell;
int num_city_spells;
int *city_spell_owners;    /* per city_spell_list entry: its caster, 10 for Nightshade */
int *city_spell_list;    /* city_spells indices of the city's spells, sorted by city_spell_owners, highest first */
int *city_spell_controls;    /* one per shown city spell */
int city_unit_grid_top;
int city_unit_grid_left;
int city_escape_control;
int city_ok_control;
int city_change_control;
int city_buy_control;
char *producing_name;
int production_left;    /* production still needed to finish what the city is producing */
int production_turns_left;    /* turns to finish it; 999 when it never will */
int city_screen_new_building;    /* building_data index just completed, which the city screen dissolves in; -1 none */
int build_screen_caller;    /* screen that opened the build screen: 1 cities screen, 2 city screen */
char unused_BFB8[2];
/*
 * Runs the city screen of city cur_city until the player leaves it for the main screen,
 * by OK, Esc or a click on one of the units in the city: resource breakdowns, the
 * Change, Buy and OK buttons, the spell list (scrolling, turning off the player's own), selling
 * back a building, the unit view of a unit (right click), setting the farmers, and a debug dump
 * on the X key.
 */
void far Run_City_Screen(void)
{
    int done, redraw, i, k, x, y, debug_hotkey, gold, building, x1, y1, x2, y2, min_farmers, rebels, no_units;
    register int debug_row;
    register int input;

    Set_City_Screen_Help();
    if (screen_transition != TRANSITION_NONE && screen_transition != TRANSITION_DISSOLVE)
        screen_transition = TRANSITION_NONE;
    path_shown = 0;
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_City_Screen, 1);
    Allocate_City_Screen_Buffers();
    city_map_x = 0;
    city_map_y = 0;
    Center_City_Map(&city_map_x, &city_map_y, city_list[cur_city].x, city_list[cur_city].y, map_plane);
    city_unit_grid_left = 215;
    city_unit_grid_top = 102;
    no_units = 0;
    if (num_cur_group_units == 0)
        no_units = 1;
    x = city_list[cur_city].x;
    y = city_list[cur_city].y;
    Select_Group_At_Square(human_player, &city_map_x, &city_map_y, map_plane, x, y);
    Stop_Group_Blink();
    Fill_Map_View_Squares(city_map_x, city_map_y, map_plane);
    Reset_Map_Draw();
    Set_Buildings_Sellable(cur_city);
    Fill_City_Spell_List();
    min_farmers = City_Minimum_Farmers(cur_city);
    if (city_list[cur_city].farmers < min_farmers)
        city_list[cur_city].farmers = min_farmers;
    rebels = City_Rebels(cur_city);
    if (city_list[cur_city].farmers > city_list[cur_city].population - rebels)
        city_list[cur_city].farmers = city_list[cur_city].population - rebels;
    if (city_list[cur_city].producing == BUILDING_NONE)
        city_list[cur_city].producing = BUILDING_HOUSING;
    Update_City_Economy(cur_city);
    production_left = City_Production_Left(city_list[cur_city].producing, cur_city);
    production_turns_left = City_Production_Turns(production_left, cur_city);
    if (city_list[cur_city].producing >= PRODUCING_UNIT) {
        k = city_list[cur_city].producing - PRODUCING_UNIT;
        strcpy(producing_name, unit_types[k].name);
    } else {
        Far_String_Copy(producing_name, 0, &building_data[city_list[cur_city].producing]);
    }
    num_city_view_areas = 0;
    Set_City_Buy_Disabled();
    hovered_city_control = -1;
    Load_Producing_Unit_Figure();
    Update_City_Economy(cur_city);
    production_left = City_Production_Left(city_list[cur_city].producing, cur_city);
    production_turns_left = City_Production_Turns(production_left, cur_city);
    Reset_Color_Cycle();
    Set_Input_Delay(2);
    redraw = 0;
    done = 0;
    hovered_city_control = -1;
    while (done == 0) {
        Mark_Time();
        Add_City_Screen_Controls();
        debug_hotkey = Add_Hotkey("X");
        input = Get_Input();
        hovered_city_control = Get_Hovered_Control();
        for (i = 0; i < 7; i++) {
            if (city_resource_controls[i] == input) {
                Run_Resource_Breakdown(i);
                redraw = 1;
                Allocate_City_Screen_Buffers();
                Clear_Help_Regions();
                Set_City_Screen_Help();
                Set_Redraw_Routine(Draw_City_Screen, 1);
                Set_City_Buy_Disabled();
                if (city_list[cur_city].producing >= PRODUCING_UNIT) {
                    k = city_list[cur_city].producing - PRODUCING_UNIT;
                    strcpy(producing_name, unit_types[k].name);
                } else {
                    Far_String_Copy(producing_name, 0, &building_data[city_list[cur_city].producing]);
                }
                Load_Producing_Unit_Figure();
                Fill_City_Spell_List();
                hovered_city_control = -1;
                redraw = 1;
                Clear_Controls();
                num_city_view_areas = 0;
                Set_Input_Delay(2);
                break;
            }
        }
        if (input == debug_hotkey) {    /* debug dump of the city, then the map view squares, until a key */
            Clear_Both_Pages();
            debug_row = 5;
            debug_row++;
            Draw_Debug_Labeled_Number(0, debug_row, city_list[cur_city].population, "population");
            debug_row++;
            Draw_Debug_Labeled_Number(0, debug_row, city_list[cur_city].production, "production");
            debug_row++;
            for (i = 0; i < 20; i++)
                Draw_Debug_Number(i, debug_row, city_list[cur_city].buildings[i]);
            debug_row++;
            for (i = 20; i < NUM_BUILDINGS; i++)
                Draw_Debug_Number(i - 20, debug_row, city_list[cur_city].buildings[i]);
            debug_row++;
            Draw_Debug_Number(0, debug_row, city_list[cur_city].x);
            Draw_Debug_Number(5, debug_row, city_list[cur_city].y);
            Draw_Debug_Number(10, debug_row, city_list[cur_city].plane);
            debug_row++;
            Draw_Debug_Labeled_Number(0, debug_row, cur_city, "city");
            debug_row++;
            Draw_Debug_Labeled_Number(0, debug_row, city_list[cur_city].buildings[BUILDING_CITY_WALLS], "walls");
            for (k = 0; k < 5; k++)
                for (i = 0; i < 5; i++)
                    Draw_Debug_Number(i, k, map_view_squares[k][i]);
            getch();
            Reset_Map_Draw();
        }
        if (input == city_spells_up_control) {
            Play_Click_Sound();
            first_shown_city_spell -= 6;
            if (first_shown_city_spell < 0)
                first_shown_city_spell = num_city_spells / 6 * 6;
            if (first_shown_city_spell >= num_city_spells)
                first_shown_city_spell = num_city_spells - 6;
            redraw = 1;
        }
        if (input == city_spells_down_control) {
            Play_Click_Sound();
            first_shown_city_spell += 6;
            if (first_shown_city_spell >= num_city_spells)
                first_shown_city_spell = 0;
            redraw = 1;
        }
        if (input == city_change_control) {
            Play_Click_Sound();
            build_screen_caller = 2;
            Run_Build_Screen();
            Allocate_City_Screen_Buffers();
            Clear_Help_Regions();
            Set_City_Screen_Help();
            Set_Redraw_Routine(Draw_City_Screen, 1);
            Update_City_Economy(cur_city);
            production_left = City_Production_Left(city_list[cur_city].producing, cur_city);
            production_turns_left = City_Production_Turns(production_left, cur_city);
            Set_City_Buy_Disabled();
            if (city_list[cur_city].producing >= PRODUCING_UNIT) {
                k = city_list[cur_city].producing - PRODUCING_UNIT;
                strcpy(producing_name, unit_types[k].name);
            } else {
                Far_String_Copy(producing_name, 0, &building_data[city_list[cur_city].producing]);
            }
            Load_Producing_Unit_Figure();
            build_screen_caller = 2;
            redraw = 1;
        }
        if (input == city_ok_control || input == city_escape_control) {
            num_cur_group_units = 0;
            Play_Click_Sound();
            map_view_target_x = map_view_x;
            map_view_target_y = map_view_y;
            Disable_Redraw_Routine();
            Clear_Help_Regions();
            if (no_units == 1) {    /* has no effect: the count is already 0 */
                num_cur_group_units = 0;
            } else {    /* empty, but the bytes have its jump */
            }
            done = 1;
            cur_screen = SCREEN_MAIN;
        }
        if (input == city_buy_control) {
            Play_Click_Sound();
            gold = wizard_records[human_player].gold;
            if (production_turns_left > 1 && Get_Buy_Price(cur_city) <= gold) {
                Clear_Help_Regions();
                Set_Mouse_Regions(1, &standard_mouse_regions[0]);
                strcpy(text_buf, "Do you wish to spend \002");
                itoa(Get_Buy_Price(cur_city), text_part_buf, 10);
                strcat(text_buf, text_part_buf);
                strcat(text_buf, " Gold");
                strcat(text_buf, "\001 by purchasing ");
                strcat(text_buf, Indefinite_Article((int)producing_name));
                strcat(text_buf, " ");
                strcat(text_buf, producing_name);
                strcat(text_buf, "?");
                if (Show_Confirm_Box(text_buf) == 1)
                    Buy_Production(human_player, cur_city);
                Disable_Redraw_Routine();
                Set_Redraw_Routine(Draw_City_Screen, 1);
                Update_City_Economy(cur_city);
                production_left = City_Production_Left(city_list[cur_city].producing, cur_city);
                production_turns_left = City_Production_Turns(production_left, cur_city);
                Set_City_Buy_Disabled();
            } else {    /* empty, but the bytes have its jump */
            }
            Disable_Redraw_Routine();
            Set_Redraw_Routine(Draw_City_Screen, 1);
            redraw = 1;
            Reset_Map_Draw();
            Clear_Help_Regions();
            Set_City_Screen_Help();
        }
        for (i = 0; i < num_shown_city_spells; i++) {
            if (city_spell_controls[i] == input && city_spell_owners[first_shown_city_spell + i] == human_player) {
                Play_Click_Sound();
                Clear_Help_Regions();
                strcpy(text_buf, "Do you wish to turn off the \002");
                strcat(text_buf, city_spell_names[city_spell_list[first_shown_city_spell + i]]);
                strcat(text_buf, "\001 spell?");
                if (Show_Confirm_Box(text_buf) == 1) {
                    Remove_City_Spell(cur_city, city_spell_list[first_shown_city_spell + i]);
                    List_City_Spells(cur_city, city_spell_list, city_spell_owners, &num_city_spells);
                    city_spells_scroll = 0;
                    if (num_city_spells > 6)
                        city_spells_scroll = 1;
                    else
                        first_shown_city_spell = 0;
                    Update_City_Economy(cur_city);
                    production_left = City_Production_Left(city_list[cur_city].producing, cur_city);
                    production_turns_left = City_Production_Turns(production_left, cur_city);
                }
                Disable_Redraw_Routine();
                Set_Redraw_Routine(Draw_City_Screen, 1);
                redraw = 1;
                Reset_Map_Draw();
                Clear_Help_Regions();
                Set_City_Screen_Help();
                break;
            }
        }
        for (i = 0; i < num_city_view_area_controls; i++) {
            if (city_view_area_controls[i] == input) {
                Play_Click_Sound();
                building = city_view_areas[i].building;
                if (building <= NUM_BUILDINGS) {    /* a building, not a feature (100 and up) */
                    if (city_list[cur_city].sold_building == 1) {
                        Show_Warning("You can only sell back one building each turn.");
                    } else if (Can_Sell_Building(building, cur_city, &k) == 1) {
                        /* k: the building that needs it; from here 1 if selling stops production */
                        Clear_Help_Regions();
                        k = 0;
                        if (Building_Unneeded_By_Producing(cur_city, building) == 0) {
                            strcpy(text_buf, "Selling back your \002");
                            Far_String_Copy(text_part_buf, 0, &building_data[building]);
                            strcat(text_buf, text_part_buf);
                            strcat(text_buf, "\001 will cease production of your \002");
                            if (city_list[cur_city].producing >= PRODUCING_UNIT) {
                                strcat(text_buf, unit_types[city_list[cur_city].producing - PRODUCING_UNIT].name);
                            } else {
                                Far_String_Copy(text_part_buf, 0, &building_data[city_list[cur_city].producing]);
                                strcat(text_buf, text_part_buf);
                            }
                            strcat(text_buf, "\001.");
                            Show_Warning(text_buf);
                            k = 1;
                        }
                        Clear_Help_Regions();
                        gold = Get_Building_Sell_Price(building, cur_city);
                        strcpy(text_buf, "Do you wish to sell back the \002");
                        Far_String_Copy(text_part_buf, 0, &building_data[building]);
                        strcat(text_buf, text_part_buf);
                        strcat(text_buf, "\001 for ");
                        itoa(gold, text_part_buf, 10);
                        strcat(text_buf, text_part_buf);
                        strcat(text_buf, " gold?");
                        if (Show_Confirm_Box(text_buf) == 1) {
                            Sell_Building(building, cur_city, gold);
                            if (k == 1)
                                city_list[cur_city].producing = BUILDING_HOUSING;
                            Set_Buildings_Sellable(cur_city);
                            Update_City_Economy(cur_city);
                            production_left = City_Production_Left(city_list[cur_city].producing, cur_city);
                            production_turns_left = City_Production_Turns(production_left, cur_city);
                            Set_City_Buy_Disabled();
                            if (city_list[cur_city].producing >= PRODUCING_UNIT) {
                                k = city_list[cur_city].producing - PRODUCING_UNIT;
                                strcpy(producing_name, unit_types[k].name);
                            } else {
                                Far_String_Copy(producing_name, 0, &building_data[city_list[cur_city].producing]);
                            }
                            city_list[cur_city].sold_building = 1;
                        }
                    } else {
                        Clear_Help_Regions();
                        if (k > -1) {
                            strcpy(text_buf, "You cannot sell back the ");
                            Far_String_Copy(text_part_buf, 0, &building_data[building]);
                            strcat(text_buf, text_part_buf);
                            strcat(text_buf, " because it is required by the ");
                            Far_String_Copy(text_part_buf, 0, &building_data[k]);
                            strcat(text_buf, text_part_buf);
                            strcat(text_buf, ".");
                            Copy_Shown_Page_To_Back_Page();
                            Clear_Controls();
                            Show_Warning(text_buf);
                        }
                    }
                }
                Disable_Redraw_Routine();
                Set_Redraw_Routine(Draw_City_Screen, 1);
                redraw = 1;
                Reset_Map_Draw();
                Clear_Help_Regions();
                Set_City_Screen_Help();
                break;
            }
        }
        for (i = 0; i < num_cur_group_units; i++) {
            if (group_unit_controls[i] == input) {
                Play_Click_Sound();
                map_view_target_x = map_view_x;
                map_view_target_y = map_view_y;
                done = 1;
                cur_screen = SCREEN_MAIN;
                if (all_units_moved == 1)
                    all_units_moved = 0;
                break;
            }
        }
        for (i = 0; i < num_cur_group_units; i++) {
            if (-group_unit_controls[i] == input) {
                Get_City_Unit_Box(i, &x1, &y1, &x2, &y2);
                Show_Overland_Unit_View(cur_group_units[i].unit, x1 + 1, y1 + 1, x2 + 1, y2 + 1);
                Set_Redraw_Routine(Draw_City_Screen, 1);
                Allocate_City_Screen_Buffers();
                Set_Buildings_Sellable(cur_city);
                if (city_list[cur_city].producing >= PRODUCING_UNIT) {
                    k = city_list[cur_city].producing - PRODUCING_UNIT;
                    strcpy(producing_name, unit_types[k].name);
                } else {
                    Far_String_Copy(producing_name, 0, &building_data[city_list[cur_city].producing]);
                }
                redraw = 1;
                Load_Producing_Unit_Figure();
                x = city_list[cur_city].x;
                y = city_list[cur_city].y;
                Select_Group_At_Square(human_player, &city_map_x, &city_map_y, map_plane, x, y);
                Fill_City_Spell_List();
                Reset_Map_Draw();
                Clear_Help_Regions();
                Set_City_Screen_Help();
                break;
            }
        }
        for (i = 0; i < city_list[cur_city].population - City_Rebels(cur_city); i++) {
            if (townsfolk_controls[i] == input) {
                Play_Click_Sound();
                min_farmers = City_Minimum_Farmers(cur_city);
                rebels = City_Rebels(cur_city);
                if (min_farmers == 0) {    /* the first of the townsfolk makes 0 farmers, or 1 if there were none */
                    if (city_list[cur_city].farmers == 0)
                        city_list[cur_city].farmers = i + 1;
                    else if (i == 0)
                        city_list[cur_city].farmers = 0;
                    else
                        city_list[cur_city].farmers = i + 1;
                } else {
                    if (i < min_farmers)
                        city_list[cur_city].farmers = min_farmers;
                    else
                        city_list[cur_city].farmers = i + 1;
                }
                Update_City_Economy(cur_city);
                production_left = City_Production_Left(city_list[cur_city].producing, cur_city);
                production_turns_left = City_Production_Turns(production_left, cur_city);
                Update_City_Economy(cur_city);
                Set_City_Buy_Disabled();
                break;
            }
        }
        if (done == 0 && redraw == 0) {
            Draw_City_Screen();
            Empty_City_Screen_Frame_Hook();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    city_screen_new_building = -1;
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Clear_Controls();
    Reset_Window();
    Start_Group_Blink();
}

/*
 * Draws the city screen of city cur_city (its redraw routine): points its help at what it shows,
 * then draws the 5x5 map, details, buttons, city view and the Trade Goods/Housing note or progress.
 */
void far Draw_City_Screen(void)
{
    register int i;

    help_regions[1].help_entry = city_list[cur_city].race + 279;
    help_regions[2].help_entry = -1;
    if (city_list[cur_city].food > 0)
        help_regions[2].help_entry = 295;
    help_regions[3].help_entry = -1;
    if (city_list[cur_city].production > 0)
        help_regions[3].help_entry = 296;
    help_regions[4].help_entry = -1;
    if (city_list[cur_city].gold > 0 || city_list[cur_city].maintenance > 0)
        help_regions[4].help_entry = 297;
    help_regions[5].help_entry = -1;
    if (city_list[cur_city].power > 0)
        help_regions[5].help_entry = 299;
    help_regions[6].help_entry = -1;
    if (city_list[cur_city].research > 0)
        help_regions[6].help_entry = 300;
    help_regions[7].help_entry = 301;
    for (i = 0; i < 6; i++)
        help_regions[i + 16].help_entry = -1;
    if (num_shown_city_spells > 0) {
        help_regions[7].help_entry = -1;
        for (i = 0; i < num_shown_city_spells; i++)
            help_regions[i + 16].help_entry = Get_City_Spell_Help_Entry(city_spell_list[first_shown_city_spell + i]);
    }
    help_regions[9].help_entry = 303;
    for (i = 0; i < num_city_view_area_controls; i++) {
        if (city_view_area_controls[i] == hovered_city_control) {
            if (city_view_areas[i].building >= FEATURE_SUMMONING_CIRCLE)
                help_regions[9].help_entry = city_view_areas[i].building + 649;
            else
                help_regions[9].help_entry = city_view_areas[i].building + 713;
            break;
        }
    }
    unused_help_region14_entry = -1;
    Reset_Window();
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Set_Minimap_Size(58, 30);
    Scroll_And_Draw_Map_View(215, 4, 5, 5, &city_map_x, &city_map_y, map_plane, map_view_target_x,
        map_view_target_y, human_player);
    Draw_City_Map_Overlays();
    Reset_Window();
    Draw_Picture(0, 0, city_screen_background_picture);
    Draw_City_Screen_Details();
    Draw_City_Buttons();
    Reset_Window();
    /* empty in the original, but its test is in the code */
    if (city_screen_new_building != -1) {
    } else {
    }
    Draw_City_View(cur_city, 4, 101, city_screen_new_building, city_screen_new_building);
    Draw_Hovered_Building_Label(hovered_city_control, 1, city_list[cur_city].owner);
    if (city_list[cur_city].producing == BUILDING_TRADE_GOODS || city_list[cur_city].producing == BUILDING_HOUSING) {
        Draw_Picture(260, 149, production_note_backdrop_picture);
        Set_Font_Style_Shadow_Up(0, 0, 0, 0);
        Set_Text_Shadow_Color(4);
        Set_Text_Background_Color(0x1A);
        Set_Font_Line_Spacing(0);
        if (city_list[cur_city].producing == BUILDING_TRADE_GOODS)
            Draw_Wrapped_Text(262, 159, 50, "Converts production to gold.", 2);
        else
            Draw_Wrapped_Text(262, 159, 50, "Increases population growth rate.", 2);
    } else {
        Draw_Production_Progress(cur_city);
    }
}

/* Draws city cur_city's details on the city screen: its size and name, race (with Plague or
   Pop. Boom), population and growth, townsfolk, resources, spells, units and what it is producing. */
void far Draw_City_Screen_Details(void)
{
    int producing, bitmap, left, top, width, height, x, y;
    char font_colors[6];
    register int n;    /* the population, then its growth */
    register int k;    /* the unit type produced, then the producing name's width, height and top */

    strcpy(text_buf, city_size_names[city_list[cur_city].size]);
    strcat(text_buf, " of ");
    Far_String_Copy(text_part_buf, 0, &city_list[cur_city]);
    strcat(text_buf, text_part_buf);
    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    Set_Text_Background_Color(0x1A);
    Set_Text_Shadow_Color(0);
    Draw_String_Centered(105, 3, text_buf);
    font_colors[0] = 0xBE;
    font_colors[1] = 0xB3;
    Set_Font_Colors(0, font_colors);
    Set_Text_Shadow_Color(0x13);
    Set_Font_Style_Shadow_Down(1, 0xF, 0, 0);
    strcpy(text_buf, race_types[city_list[cur_city].race].name);
    if (random_events->plague_status == EVENT_STATUS_LASTING && random_events->plague_city == cur_city) {
        unused_help_region14_entry = 0x300;
        strcat(text_buf, " (Plague)");
    }
    if (random_events->population_boom_status == EVENT_STATUS_LASTING &&
        random_events->population_boom_city == cur_city) {
        unused_help_region14_entry = 769;
        strcat(text_buf, " (Pop. Boom)");
    }
    Draw_String(6, 19, text_buf);
    n = city_list[cur_city].population * 1000 + city_list[cur_city].population_tens * 10;
    strcpy(text_buf, "Population: ");
    if (n > 999) {
        itoa(n / 1000, text_part_buf, 10);
        strcat(text_buf, text_part_buf);
        strcat(text_buf, ",");
        n = n - n / 1000 * 1000;
        itoa(n, text_part_buf, 10);
        if (n < 10)
            strcat(text_buf, "00");
        else if (n < 100)
            strcat(text_buf, "0");
    } else {
        itoa(n, text_part_buf, 10);
    }
    strcat(text_buf, text_part_buf);
    strcat(text_buf, " (");
    Map_EMM_Data();
    n = City_Population_Growth(cur_city) * 10;
    itoa(n, text_part_buf, 10);
    if (n > -1)
        strcat(text_buf, "+");
    strcat(text_buf, text_part_buf);
    strcat(text_buf, ")");
    Set_Font_Space_Width(1);
    Draw_String_Right(208, 19, text_buf);
    Draw_Townsfolk(cur_city, 4, 27);
    Draw_City_Resources(cur_city, 6, 52);
    Draw_City_Spell_List(139, 51);
    Draw_City_Units(city_unit_grid_left, city_unit_grid_top);
    font_colors[0] = 0xBE;
    font_colors[1] = 0xB3;
    Set_Font_Colors(0, font_colors);
    Set_Text_Shadow_Color(0x13);
    Set_Font_Style_Shadow_Down(1, 0xF, 0, 0);
    if (production_turns_left > 0 && city_list[cur_city].producing != BUILDING_HOUSING &&
        city_list[cur_city].producing != BUILDING_TRADE_GOODS) {
        Draw_Number_Right(286, 140, production_turns_left);
        if (production_turns_left > 1)
            strcpy(text_buf, "Turns");
        else
            strcpy(text_buf, "Turn");
        Draw_String(291, 140, text_buf);
    }
    producing = city_list[cur_city].producing;
    if (producing >= PRODUCING_UNIT) {
        k = producing - PRODUCING_UNIT;
        if (unit_types[k].transport_capacity > 0) {
            Draw_Picture(219, 157, unit_water_backdrop);
        } else {
            Set_Picture_Frame(unit_land_backdrop, 0);
            Draw_Picture(218, 144, unit_land_backdrop);
        }
        Draw_Unit_Figures(224, 136, k, 0);
    } else {
        x = 215;
        y = 147;
        /* a scratch bitmap: freed at once, used before anything else is allocated */
        Mark_Space(screen_space);
        bitmap = Allocate_Next_Space_Block(screen_space, 500);
        Undo_Space_To_Mark(screen_space);
        Draw_Building_To_Bitmap(cur_city, producing, &left, &top, &width, &height, bitmap);
        x = x + ((44 - width) / 2 - left);
        y = y + ((31 - height) / 2 - top);
        Set_Bitmap_Remap_Flag(bitmap);
        Draw_Bitmap(x, y, bitmap);
    }
    Set_Font_Style_Shadow_Up(1, 0, 0, 0);
    Set_Font_Line_Spacing(0);
    Set_Text_Background_Color(0x1A);
    Set_Font_Space_Width(1);
    k = Get_Wrapped_Text_Width(44, producing_name, 0);
    if (k > 42 || k <= 0) {
        Set_Font_Style_Shadow_Up(0, 0, 0, 0);
        Set_Font_Line_Spacing(0);
        Set_Font_Space_Width(1);
    }
    if (Get_Wrapped_Text_Height(44, producing_name) > 6) {
        Set_Font_Style_Shadow_Up(0, 0, 0, 0);
        Set_Font_Line_Spacing(0);
        Set_Font_Space_Width(1);
    }
    Set_Text_Background_Color(0x1A);
    Set_Text_Shadow_Color(4);
    k = Get_Wrapped_Text_Height(44, producing_name);
    if (k <= 0) {
        Draw_String(216, 179, producing_name);
    } else {
        k = 179 - (k - 6);
        Draw_Wrapped_Text(216, k, 44, producing_name, 2);
    }
    Set_Text_Shadow_Color(0);
}

/* Sets up the city screen's controls for city cur_city anew: a click area on each unit in the city,
   the city spell list, the city view's areas, the buttons, the townsfolk and the resources. */
void far Add_City_Screen_Controls(void)
{
    int x1, y1, x2, y2;
    int i;

    Clear_Controls();
    num_city_view_area_controls = 0;
    map_grid_control = NO_CONTROL;
    minimap_control = NO_CONTROL;
    unused_BF94 = 0;
    for (i = 0; i < 9; i++)
        group_unit_controls[i] = -100;
    city_buy_control = NO_CONTROL;
    city_change_control = NO_CONTROL;
    city_ok_control = NO_CONTROL;
    unused_city_control = NO_CONTROL;
    for (i = 0; i < num_cur_group_units; i++) {
        Get_City_Unit_Box(i, &x1, &y1, &x2, &y2);
        group_unit_controls[i] = Add_Click_Area(x1 + 1, y1 + 1, x2 + 1, y2 + 1, "", -1);
    }
    Add_City_Spell_List_Controls(139, 51);
    Add_City_View_Area_Controls();
    Add_City_Buttons();
    Add_Townsfolk_Controls(cur_city, 4, 27);
    Add_City_Resource_Controls(cur_city, 6, 52);
}

/* Makes each area of the city view (its buildings and features) clickable:
   city_view_area_controls[i] is the control of city_view_areas[i]. */
void far Add_City_View_Area_Controls(void)
{
    int x1, y1, x2, y2;
    int i;

    num_city_view_area_controls = 0;
    for (i = 0; i < num_city_view_areas; i++) {
        x1 = city_view_areas[i].x1;
        y1 = city_view_areas[i].y1;
        x2 = city_view_areas[i].x2;
        y2 = city_view_areas[i].y2;
        city_view_area_controls[num_city_view_area_controls] = Add_Click_Area(x1, y1, x2, y2, "", -1);
        num_city_view_area_controls++;
    }
}

/* Adds the city screen's Buy (unless city_buy_disabled), Change and OK buttons, each with its
   letter as hotkey, and the Esc hotkey. */
void far Add_City_Buttons(void)
{
    city_buy_control = NO_CONTROL;
    if (city_buy_disabled == 0)
        city_buy_control = Add_Button(214, 188, "", city_buy_button_picture, "B", -1);
    city_change_control = Add_Button(247, 188, "", city_change_button_picture, "C", -1);
    city_ok_control = Add_Button(286, 188, "", city_ok_button_picture, "O", -1);
    city_escape_control = Add_Hotkey("\033");
}

/* Draws the city screen's Buy (greyed out when city_buy_disabled), Change and OK buttons, and the
   city spell list's scroll arrows when it scrolls. */
void far Draw_City_Buttons(void)
{
    if (city_buy_disabled == 0) {
        Set_Picture_Frame(city_buy_button_picture, 0);
        Draw_Picture(214, 188, city_buy_button_picture);
    } else {
        Draw_Picture(214, 188, city_buy_disabled_picture);
    }
    Set_Picture_Frame(city_change_button_picture, 0);
    Draw_Picture(247, 188, city_change_button_picture);
    Set_Picture_Frame(city_ok_button_picture, 0);
    Draw_Picture(286, 188, city_ok_button_picture);
    if (city_spells_scroll == 1) {
        Set_Picture_Frame(city_spells_up_arrow_picture, 0);
        Draw_Picture(201, 50, city_spells_up_arrow_picture);
        Set_Picture_Frame(city_spells_down_arrow_picture, 0);
        Draw_Picture(201, 85, city_spells_down_arrow_picture);
    }
}

/* Shows the notice that city cur_city has completed completed_building, with its picture and music,
   and has the city screen dissolve it in. The only caller passes 5, 101, cur_city (all three unused)
   and building, completed_building again. */
void far Show_Building_Completed(int unused_1, int unused_2, int unused_city, int building)
{
    int left, top, height, width, music, len, bitmap;
    register int x, y;

    Fade_Music_And_Stop_Sound();
    Reset_Screen_Space();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Redraw_And_Show_Main_Screen();
    Copy_Shown_Page_To_Back_Page();
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    bitmap = Allocate_First_Space_Block(screen_space, 500);
    strcpy(text_buf, "The ");
    strcat(text_buf, city_size_names[city_list[cur_city].size]);
    strcat(text_buf, " of ");
    Far_String_Copy(text_part_buf, 0, &city_list[cur_city]);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, " has completed the construction of ");
    Far_String_Copy(text_part_buf, 0, &building_data[completed_building]);
    strcat(text_buf, Indefinite_Article((int)text_part_buf));
    strcat(text_buf, " ");
    if (completed_building == BUILDING_CITY_WALLS) {    /* City Walls: "a City Wall" */
        len = strlen(text_part_buf);
        ((char *)text_part_buf)[len - 1] = 0;
    }
    strcat(text_buf, text_part_buf);
    strcat(text_buf, ".");
    if (event_music == 1) {
        music = Load_LBX_Entry_Into_Space("MUSIC", MUSIC_BUILDING_FINISHED, music_buf);
        Play_Music_Or_Sound(music);
    }
    x = 0;
    y = 8;
    if (completed_building == BUILDING_CITY_WALLS)
        Draw_Picture_To_Bitmap(city_walls_build_picture, bitmap);
    else
        Draw_Picture_To_Bitmap(building_pictures[building], bitmap);
    Get_Bitmap_Solid_Bounds(bitmap, &left, &top, &width, &height);
    x = x + ((41 - width) / 2 - left);    /* centred in the backdrop's 41x43 frame */
    y = y + ((43 - height) / 2 - top);
    Copy_Shown_Page_To_Back_Page();
    if (completed_building == BUILDING_CITY_WALLS)
        Show_Realm_Notice(160, 60, 2, text_buf, 0, building_backdrop_picture, 0, 8,
            city_walls_build_picture, x, y, 0, 0);
    else
        Show_Realm_Notice(160, 60, 2, text_buf, 0, building_backdrop_picture, 0, 8,
            building_pictures[building], x, y, 0, 0);
    Play_Background_Music();
    Start_Building_Dissolve();
    city_screen_new_building = building;
}

/* Lets the player name the starting city, city: offers a name picked for its race, and keeps that
   name if the player clears it. */
void far Name_Starting_City(register int city)
{
    int unused_result, x, y;
    char name[16], picked_name[16], cursor_colors[14];

    screen_transition = TRANSITION_NONE;
    cursor_colors[0] = 'a'; cursor_colors[1] = 'a'; cursor_colors[2] = 'b'; cursor_colors[3] = 'b';
    cursor_colors[4] = 'c'; cursor_colors[5] = 'c'; cursor_colors[6] = 'd'; cursor_colors[7] = 'd';
    cursor_colors[8] = 'e'; cursor_colors[9] = 'e'; cursor_colors[10] = 'f'; cursor_colors[11] = 'f';
    cursor_colors[12] = 'g'; cursor_colors[13] = 'g';
    x = 60; y = 30;
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Name_Starting_City_Dialog, 1);
    Save_Back_Page_To_Page_2();
    Pick_City_Name(city_list[city].race, &city_list[city]);
    Far_String_Copy(name, 0, &city_list[city]);
    strcpy(picked_name, name);
    Clear_Controls();
    Set_Font(4, 4, 3, 3);
    Set_Font_Space_Width(1);
    Set_Text_Background_Color(103);
    unused_result = Edit_Text(x + 16, y + 21, 75, name, 12, 0, 0, 0, cursor_colors, -1);
    Trim_String(name);
    if (strlen(name) < 1)
        strcpy(name, picked_name);
    Far_String_Copy(&city_list[city], name, 0);
    screen_transition = TRANSITION_DISSOLVE;
}

/* Redraws the Name Starting City dialog: the saved screen, the dialog's picture and its title. */
void far Draw_Name_Starting_City_Dialog(void)
{
    register int x = 60, y = 30;

    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Draw_Picture(x, y, name_dialog_picture);
    Set_Font(4, 4, 0, 0);
    Draw_String(x + 10, y + 6, "Name Starting City");
}

/* Fills unused_buildings_sellable for the city: 0 for each building it has (standing, or sold or
   destroyed this turn) that it cannot sell back, 1 for the rest. */
void far Set_Buildings_Sellable(int city)
{
    register int i;
    int needed_by;

    for (i = 1; i < NUM_BUILDINGS; i++) {
        unused_buildings_sellable[i] = 1;
        if (city_list[city].buildings[i] >= BUILT && Can_Sell_Building(i, city, &needed_by) == 0)
            unused_buildings_sellable[i] = 0;
    }
}

/* Draws the units in the city, cur_group_units, in the city screen's unit grid and steps their
   enchantment glow; draws nothing when cur_unit is -1. left and top, the grid's corner, go
   unused: Get_City_Unit_Box places each unit from city_unit_grid_left and city_unit_grid_top,
   which are what the caller passes. Returns 0 when it draws nothing, else nothing meaningful. */
int far Draw_City_Units(int unused_left, int unused_top)
{
    int unit, x1, y1, x2, y2;
    register int i;

    if (cur_unit == -1)
        return 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        Get_City_Unit_Box(i, &x1, &y1, &x2, &y2);
        Draw_Unit_With_Banner(x1, y1, unit, 1);
    }
    Step_Unit_Glow();
}

/* Allocates the city screen's near buffers anew: its text buffers, the producing name, and the
   lists of sellable buildings, controls and city spells. */
void far Allocate_City_Screen_Buffers(void)
{
    int max_view_areas;
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    producing_name = Near_Allocate_Next(40);
    unused_buildings_sellable = Near_Allocate_Next(72);
    max_view_areas = 72;
    /* BUG: in a city showing more than 24 buildings and features (24 if it also has City Walls),
       clicking one past the 24th can first offer to turn off one of the human player's shown city
       spells, and clicking that spell in the list does nothing. Draw_City_View_Grid gives each
       building and feature three areas and City Walls one, but city_view_area_controls has room
       for max_view_areas, 72, so Add_City_View_Area_Controls writes the rest over
       city_spell_controls (and on), which Add_City_Spell_List_Controls has just filled. */
    city_view_area_controls = Near_Allocate_Next(max_view_areas * 2);
    city_spell_controls = Near_Allocate_Next(52);
    city_spell_list = Near_Allocate_Next(52);
    city_spell_owners = Near_Allocate_Next(52);
    /* LATENT BUG: the controls of townsfolk past the 20th would overwrite whatever followed them in
       the near buffer. townsfolk_controls has room for 20, but a city grows to 25 and
       Add_Townsfolk_Controls adds one for each who is not a rebel; it is the last of these
       allocations, and nothing else holds the near buffer space past it while the city screen
       uses the controls, so the extra ones harm nothing. */
    townsfolk_controls = Near_Allocate_Next(40);
}

/* Empties screen_space down to a fresh minimap_picture block and, when city cur_city is
   producing a unit, loads that unit type's figure picture for the city screen to show. */
void far Load_Producing_Unit_Figure(void)
{
    int unit_type;

    minimap_picture = Allocate_First_Space_Block(screen_space, 0x12f);
    if (city_list[cur_city].producing >= PRODUCING_UNIT) {
        unit_type = city_list[cur_city].producing - PRODUCING_UNIT;
        Load_Unit_Figure_Picture(unit_type, 1);
    }
}

/*
 * Draws building's picture into bitmap as city shows it (Trade Goods, the city race's Housing, the
 * City Walls build picture) at its current frame, and returns in left, top, width and height the
 * solid box of its largest frame, to centre it by in the city screen's production box and the
 * build screen's panel.
 */
void far Draw_Building_To_Bitmap(int city, register int building, int *left, int *top, int *width,
    int *height, register unsigned bitmap)
{
    int start_frame, num_frames, best_left, best_top, best_width, best_height, frame_left, frame_top,
        frame_height, frame_width, frame;

    switch (building) {
    case BUILDING_TRADE_GOODS:
        start_frame = Get_Picture_Frame(building_pictures[36]);
        num_frames = Get_Picture_Frame_Count(building_pictures[36]);
        break;
    case BUILDING_HOUSING:
        start_frame = Get_Picture_Frame(building_pictures[race_types[city_list[city].race].house_type + 37]);
        num_frames = Get_Picture_Frame_Count(building_pictures[race_types[city_list[city].race].house_type + 37]);
        break;
    case BUILDING_CITY_WALLS:
        start_frame = Get_Picture_Frame(city_walls_build_picture);
        num_frames = Get_Picture_Frame_Count(city_walls_build_picture);
        break;
    default:
        start_frame = Get_Picture_Frame(building_pictures[building]);
        num_frames = Get_Picture_Frame_Count(building_pictures[building]);
        break;
    }
    best_left = 0;
    best_top = 0;
    best_height = 0;
    best_width = 0;
    for (frame = 0; frame < num_frames; frame++) {
        switch (building) {
        case BUILDING_TRADE_GOODS:
            Set_Picture_Frame(building_pictures[36], frame);
            Draw_Picture_To_Bitmap(building_pictures[36], bitmap);
            break;
        case BUILDING_HOUSING:
            Set_Picture_Frame(building_pictures[race_types[city_list[city].race].house_type + 37], frame);
            Draw_Picture_To_Bitmap(building_pictures[race_types[city_list[city].race].house_type + 37], bitmap);
            break;
        case BUILDING_CITY_WALLS:
            Set_Picture_Frame(city_walls_build_picture, frame);
            Draw_Picture_To_Bitmap(city_walls_build_picture, bitmap);
            break;
        default:
            Set_Picture_Frame(building_pictures[building], frame);
            Draw_Picture_To_Bitmap(building_pictures[building], bitmap);
            break;
        }
        Get_Bitmap_Solid_Bounds(bitmap, &frame_left, &frame_top, &frame_width, &frame_height);
        /* BUG: an animated building taller than wide can be centred a little off in the city
           screen's production box and the build screen's panel. The test compares frame_height
           with best_width, not best_height, so a later frame no larger than the largest takes its
           box whenever it is taller than the largest frame is wide. */
        if (frame_width > best_width || frame_height > best_width) {
            best_left = frame_left;
            best_top = frame_top;
            best_width = frame_width;
            best_height = frame_height;
        }
    }
    *left = best_left;
    *top = best_top;
    *height = best_height;
    *width = best_width;
    /* leave the starting frame drawn in bitmap */
    switch (building) {
    case BUILDING_TRADE_GOODS:
        Set_Picture_Frame(building_pictures[36], start_frame);
        Draw_Picture_To_Bitmap(building_pictures[36], bitmap);
        break;
    case BUILDING_HOUSING:
        Set_Picture_Frame(building_pictures[race_types[city_list[city].race].house_type + 37], start_frame);
        Draw_Picture_To_Bitmap(building_pictures[race_types[city_list[city].race].house_type + 37], bitmap);
        break;
    case BUILDING_CITY_WALLS:
        Set_Picture_Frame(city_walls_build_picture, start_frame);
        Draw_Picture_To_Bitmap(city_walls_build_picture, bitmap);
        break;
    default:
        Set_Picture_Frame(building_pictures[building], start_frame);
        Draw_Picture_To_Bitmap(building_pictures[building], bitmap);
        break;
    }
}

/* Greys out the city screen's Buy button (city_buy_disabled) when city cur_city's production ends
   within a turn or needs nothing more, it produces Trade Goods or Housing, or the human player
   cannot pay the price. */
void far Set_City_Buy_Disabled(void)
{
    city_buy_disabled = 0;
    if (production_turns_left < 2)
        city_buy_disabled = 1;
    if (city_list[cur_city].producing == BUILDING_HOUSING || city_list[cur_city].producing == BUILDING_TRADE_GOODS)
        city_buy_disabled = 1;
    else if (Get_Buy_Price(cur_city) > wizard_records[human_player].gold)
        city_buy_disabled = 1;
    if (production_left == 0)
        city_buy_disabled = 1;
}

/* Draws over the city screen's 5x5 map: shades the four corner squares, which lie outside the
   city's area, marks the squares it shares with another city, and draws unexplored squares and units. */
void far Draw_City_Map_Overlays(void)
{
    int x, y, map_x, map_y, plane, corner;
    register int col, row;
    plane = map_plane;
    map_y = city_map_y;
    y = 4;
    for (row = 0; row < 5; row++) {
        map_x = city_map_x;
        x = 215;
        for (col = 0; col < 5; col++) {
            corner = 0;    /* the flag, not an else, gives the original's code */
            if ((row == 0 || row == 4) && (col == 0 || col == 4)) {
                Draw_Rectangle_Effect(x, y, x + 19, y + 17, 15, 7);
                corner = 1;
            }
            if (corner == 0) {
                Map_EMM_Data();
                if (Square_Is_Shared(map_x, map_y, plane) == 1)
                    Draw_Picture(x + 7, y + 4, shared_square_picture);
            }
            x += 20;
            map_x++;
            if (map_x >= MAP_WIDTH)
                map_x = 0;
        }
        y += 18;
        map_y++;
    }
    Draw_Unexplored_Squares(215, 4, 5, 5, city_map_x, city_map_y, map_plane);
    Draw_Map_Units(215, 4, 5, 5, city_map_x, city_map_y);
}

