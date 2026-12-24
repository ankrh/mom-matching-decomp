/*
 * MAGIC.EXE's start and main menu: reading CONFIG.MOM and the settings, starting the drivers, loading
 * the menu's pictures and the wizard portraits, and running the menu until the player quits.
 */
#include "TYPES.H"
unsigned (far *square_terrain)[40][60];         /* [plane][y][x]: terrain picture, taken mod 762 */
char far *walking_block_exits;
char far *sailing_block_exits;
unsigned char (far *square_landmass)[40][60];    /* [plane][y][x]: landmass number, 0 for none */
struct Magic_Node far *magic_nodes;
struct Fortress_Site far *wizard_fortresses;
struct Tower_Site far *tower_sites;
struct Lair_Site far *lair_sites;
struct City_Data far *city_list;
unsigned char (far *square_terrain_specials)[40][60];    /* low nibble: the terrain special; high bits: flags */
char (far *square_flags)[40][60];             /* low 3 bits: volcano owner + 1; 8 road, 0x10 enchanted road, 0x20 corruption */
char (far *square_explored)[40][60];             /* 0 unexplored, 15 explored, 1-14 partly explored edges */
char (far *square_movement_costs)[6][40][60];          /* [plane][movement type][y][x] */
char unused_terrain_minimap_colors[4];    /* the space of WIZARDS.EXE's terrain_minimap_colors */
struct Path_Map far *path_map;
char far *shared_city_area_squares;                       /* bit per square, planes 2400 bytes apart */
char far *city_area_squares;                       /* bit per square, planes 2400 bytes apart */
char unused_ai_square_threats[8];    /* the space of WIZARDS.EXE's ai_square_threats */
struct Path_Cache_Entry far *path_cache;
int hall_of_fame_races[10];
int hall_of_fame_scores[10];
char hall_of_fame_names[10][20];
int movement_animations;
char save_game_names[8][20];
int save_slot_used[8];                          /* 1 if SAVEn.GAM holds a game */
int setup_magic;                             /* 0 weak, 1 normal, 2 powerful */
int setup_land_size;                             /* 0 small, 1 medium, 2 large */
int setup_opponents;                             /* 1 to 4 */
int setup_difficulty;                             /* 0 intro to 4 impossible */
int input_mode;                             /* 1 mouse; 0 or 2 keyboard only */
int sound_mode;                             /* 0 off, 1 music only, 2 music and digitized sound */
int expanding_help;
int show_node_owners;
int spell_animations;
int spell_book_ordering;
int enemy_spells;
int enemy_moves;
int auto_unit_information;
int strategic_combat_only;
int end_of_turn_wait;
int random_events_enabled;
int raze_city;
int end_of_turn_summary;
int unused_summoning_events;
int unused_overland_spell_events;
int unused_city_spell_events;
int event_music;
int background_music;
int sound_effects;
int num_players;
int land_size;
int game_magic;                             /* 0 weak, 1 normal, 2 powerful */
int game_difficulty;                             /* 0 intro to 4 impossible */
int city_count;
int unit_count;
int game_turn;                             /* months since the start: year 1400 + turn / 12 */
int cur_unit;                             /* unit_list index, -1 for none */
char unused_magic_exe_config_rest[18];    /* CONFIG.MOM's last 4 of its 18 bytes, read but never used, then the space of WIZARDS.EXE's unused_BD80 through human_player */
int config_midi_dma;
int config_midi_irq;
int config_midi_driver;                            /* INSTALL's card code: 0 none, 0x12, 0x18, 0x20 ... 0x38 */
int config_midi_io;
int config_digi_irq;
int config_digi_driver;                            /* INSTALL's card code: 0 none, 0x10, 0x12, 0x18 ... 0x38 */
int config_digi_io;
struct Help_Region help_regions[50];
char unused_neutral_record_end[371];    /* wizard_records[5] at 0x355 to its end, 0x4C8; only saved and loaded */
char unused_neutral_banished_wizards;    /* wizard_records[5].banished_wizards[0]; cleared for a new game */
int summoning_circle_countdown_buf[8];
int ai_new_landmass_y_myrror_buf[6];
int ai_new_landmass_y_arcanus_buf[6];
int ai_new_landmass_x_myrror_buf[10];
int ai_new_landmass_x_arcanus_buf[10];
int ai_new_landmass_myrror_buf[10];
int ai_new_landmass_arcanus_buf[10];
int unused_B97A[10];
int unused_B966[10];
int unused_B952[10];
int unused_B93E[10];
int ai_landmass_plan_countdown_buf[8];
int ai_target_landmass_myrror_buf[6];
int ai_target_landmass_arcanus_buf[6];
char unused_neutral_record_rest[538];    /* wizard_records[5] at 0x4A to 0x264, where ai_target_landmass_arcanus_buf begins; only saved and loaded */
int unused_neutral_rampaging_counter;    /* wizard_records[5] at 0x48: WIZARDS.EXE's rampaging_monsters_counter; cleared for a new game */
char unused_neutral_record_start[72];    /* wizard_records[5] (the neutrals'), 0 to 0x48; only saved and loaded */
struct Wizard_Record wizard_records[5];
struct Player_Hero far *player_heroes;
struct Overland_Unit far *unit_list;
int contxxx_emm_handle;
char unused_M675A[412];
int grand_vizier;                             /* 1 if the Grand Vizier picks the player's buildings */
int world_data_space;
int picture_space;
int world_data_rest_block;
int world_data_space_size;                             /* in paragraphs */
char unused_M6716[58];
struct Building_Type far *magic_exe_building_data;
char unused_M6630[226];
struct Spell_Data far *spell_data;
struct Hero_Stats far *hero_stats[32];
char unused_M65A4[8];
struct Battle_Unit far *battle_unit;
char unused_M64B8[232];
char far *premade_items_used;                       /* [250]: 1 once that ITEMDATA.LBX item has been given out */
struct Item_Record far *item_list;
#include "GLOBALS.H"
void *text_part_buf;
char *text_buf;
int load_control;
int screen_background;
int quit_button;
int hall_of_fame_control;
int hall_of_fame_button;
int quit_control;
int load_button;
int menu_selection; /* main menu: 0 continue, 1 load, 2 new game, 3 quit, 4 hall of fame, -1 none */
int wizard_portraits[15];
int saved_games_exist;
char unused_M52E6[2];
int main_menu_animation;
int new_game_control;
int new_game_button;
int continue_control;
int continue_button;
int continue_save_exists;
int main_menu_background;
char unused_M52F6[2];
int load_button_disabled;
char unused_M52FA[2];
int pending_menu_choice; /* as menu_selection; -1 none */
int num_saved_games;
int unused_save_slots[909]; /* 0-based slot of each SAVE1..8.GAM found */
int *summoning_circle_countdown; /* per player, turns */
int *ai_new_landmass_y_arcanus;
int *unused_ai_new_landmass_y_myrror;
int *ai_new_landmass_x_arcanus;
int *unused_ai_new_landmass_x_myrror;
int *unused_8FA2;
int *unused_8FA4;
int *unused_8FA6;
int *unused_8FA8;
int *ai_landmass_plan_countdown; /* per player, turns until the landmass plans are rebuilt; 0 when a target is threatened */
int *ai_new_landmass_arcanus; /* per player, square_landmass index of the free landmass to settle; 0 none */
int *unused_ai_new_landmass_myrror; /* per player, square_landmass index of the free landmass to settle; 0 none */
int *ai_target_landmass_arcanus; /* per player, square_landmass index of the landmass to attack; 0 none */
int *unused_ai_target_landmass_myrror; /* per player, square_landmass index of the landmass to attack; 0 none */
char unused_ai_planning_space[374]; /* the space of WIZARDS.EXE's ai_outpost_landmasses through ai_city_own_value; never used here */
struct Terrain_Move_Cost far *terrain_move_costs;
int music_buf;
char far *square_visible_myrror; /* one bit per square, y * 60 + x: in sight of the human player */
char far *square_visible_arcanus; /* one bit per square, y * 60 + x: in sight of the human player */
char unused_combat_tile_pictures[110]; /* unused here: the space of WIZARDS.EXE's combat_tile_pictures */
int notice_realm_pictures[32];
int research_spell_book_page; /* the four-per-page book's first research page; its browser leaves its last page here */
int casting_spell_book_page; /* page the overland spell book opens at when the spell being cast is on no page; the page it was left at */
int combat_spell_book_page;
char unused_spell_book_alchemy_space[66]; /* the space of WIZARDS.EXE's unused_944E through alchemy_ok_button_picture (spell book, magic screen and alchemy pictures); never used here */
int new_game_ok_button;
char unused_screen_pictures_space[438]; /* the space of WIZARDS.EXE's unused_9490's last 2 bytes through unused_9646 (city, panel, army, hero item and magic screen pictures, cur_city); never used here */
int unit_picture_buf; /* a unit's picture copied and recoloured to its owner's banner */
char unused_main_screen_picture_space[834]; /* the space of WIZARDS.EXE's unused_964A through unused_998A (map view, unit view and main screen pictures); never used here */
int work_picture_buf;
int screen_space;
int cur_screen; /* 0 city, 1 settings, 2 armies, 3 cities, 4 quit, 5 overland map, 6 magic, 8 production, 9 hero items, 10 turn reports, 12 cast, 14 advisors, 15 diplomacy */
char unused_magic_exe_transition_zoom[6]; /* unused here: the space of WIZARDS.EXE's transition_zoom_steps, transition_zoom_y and transition_zoom_x */
struct Random_Events far *random_events;
char unused_magic_exe_cur_group_units[38]; /* unused here: the space of WIZARDS.EXE's num_cur_group_units and cur_group_units */
char unused_num_deserted_outposts; /* the MAGIC.EXE copies of the end of turn summary's lists follow; only their counts are used */
char unused_deserted_outpost_names[280];
char unused_num_grown_outposts;
char unused_magic_exe_grown_outposts[102]; /* grown_outposts' 20 bytes, then the space of num_production_reports, a pad byte and production_reports */
char unused_destroyed_buildings_count;
char unused_destroyed_buildings[81]; /* a pad byte, then destroyed_buildings' 80 */
char unused_num_disbanded_units;
char unused_magic_exe_disbanded_units[81]; /* a pad byte, then disbanded_units' 80 */
char unused_num_killed_units;
char unused_magic_exe_killed_units[81]; /* a pad byte, then killed_units' 80 */
char unused_num_grown_cities;
char unused_magic_exe_grown_cities[20];
char unused_magic_exe_num_city_deaths;
char unused_magic_exe_city_deaths[20];
char unused_m_unit_dissipated_count;
char unused_unit_spells_dissipated[20];
char unused_m_city_dissipated_count;
char unused_city_spells_dissipated[20];
char unused_global_spells_dissipated;
int fade_in_pending; /* 1 from fading the screen to black until the screen's first redraw fades it back in */
char unused_magic_exe_banner_colors[70] = "ijklmIJKLMyz{|}\311\245\313\246-\240\241\242\262\26401234b\330{+\2632\311\000\245\000\313\000y\000z\000{\000\015\000\016\000\017\000I\000J\000K\000i\000j\000k\000\000\000p "; /* banner_colors' 35 bytes, neutral_banner_color, unused_00CE's 16 words, then the pointer to unused_magic_exe_outpost_name (city size 0) */
char *unused_magic_exe_city_size_names[12] = {magic_exe_empty_name + 1, magic_exe_empty_name + 8, magic_exe_empty_name + 16, magic_exe_empty_name + 21, magic_exe_empty_name + 26, magic_exe_empty_name + 34, magic_exe_empty_name + 51, magic_exe_empty_name + 62, magic_exe_empty_name + 77, magic_exe_empty_name + 89, magic_exe_empty_name + 98, magic_exe_empty_name + 111}; /* city sizes 1-5 (size 0's pointer ends unused_magic_exe_banner_colors), then the city features 6-12 */
char unused_M0108[44] = {-116, 0, 0, 0, -126, 0, 5, 0, 120, 0, 10, 0, 110, 0, 15, 0, 100, 0, 20, 0, 90, 0, 25, 0, 80, 0, 30, 0, 70, 0, 35, 0, 60, 0, 40, 0, 50, 0, 45, 0, 40, 0, 50, 0};
char *unused_city_spell_names[26] = {magic_exe_empty_name + 127, magic_exe_empty_name + 140, magic_exe_empty_name + 98, magic_exe_empty_name + 151, magic_exe_empty_name + 165, magic_exe_empty_name + 178, magic_exe_empty_name + 189, magic_exe_empty_name + 205, magic_exe_empty_name + 212, magic_exe_empty_name + 219, magic_exe_empty_name + 231, magic_exe_empty_name + 244, magic_exe_empty_name + 255, magic_exe_empty_name + 265, magic_exe_empty_name + 276, magic_exe_empty_name + 51, magic_exe_empty_name + 289, magic_exe_empty_name + 304, magic_exe_empty_name + 320, magic_exe_empty_name + 333, magic_exe_empty_name + 77, magic_exe_empty_name + 344, magic_exe_empty_name + 359, magic_exe_empty_name + 372, magic_exe_empty_name + 111, magic_exe_empty_name + 389};
char unused_unit_spell_upkeep[164] = {2, 0, 2, 0, 0, 0, 1, 0, 1, 0, 3, 0, 10, 0, 1, 0, 1, 0, 1, 0, 5, 0, 1, 0, 5, 0, 1, 0, 1, 0, 10, 0, 10, 0, 3, 0, 1, 0, 5, 0, 2, 0, 1, 0, 2, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 5, 0, 2, 0, 2, 0, 5, 0, 2, 0, 10, 0, 0, 0, 4, 0, 2, 0, 5, 0, 3, 0, 5, 0, 25, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 1, 0, 5, 0, 8, 0, 3, 0, 2, 0, 2, 0, 5, 0, 2, 0, 8, 0, 5, 0, 5, 0, 0, 0, 15, 0, 10, 0, 40, 0, 5, 0, 5, 0, 50, 0, -56, 0, 7, 0, 10, 0, 10, 0, 40, 0, 15, 0, 20, 0, 10, 0, 40, 0, 10, 0, 10, 0, 10, 0, 3, 0, 10, 0, 5, 0, 10, 0, 3, 0, 3, 0}; /* words: unit_enchantment_upkeep's 32, city_spell_upkeep's 26, then enchantment_upkeep's first 24 */
/* Changed in CP 1.60 (M001FEAT): Phantom Warriors, Air and Earth Elementals, Werewolves, Demons and
   Guardian Spirits cost more to stock lairs with, Giant Spiders, Cockatrices, Night Stalkers and
   Phantom Beasts less. */
struct Unit_Type magic_exe_unit_types[198] = {{magic_exe_empty_name + 400, 5, 0, -1, 0, 0, 4, 10, 4, 100, 2, 4, 10, 0, 0, 10, 1, 0, 1, 0, 0, 65, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 406, 5, 3, 100, 0, 0, 3, 6, 4, 100, 2, 0, 17, 0, 1, 9, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 416, 1, 6, 32, 0, 0, 4, 6, 4, 100, 2, 8, 28, 3, 2, 5, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 421, 4, 4, 20, 8, 0, 4, 6, 4, 100, 2, 8, 2, 1, 3, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 429, 5, 0, -1, 0, 0, 4, 6, 4, 100, 2, 1, 18, 0, 4, 7, 3, 0, 1, 0, 0, 33, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 441, 4, 0, -1, 0, 0, 5, 6, 4, 100, 2, 8, 22, 0, 5, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 446, 6, 3, 100, 0, 0, 4, 6, 4, 100, 2, 12, 6, 0, 6, 8, 1, 0, 1, 0, 0, 65, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 458, 3, 6, 35, 0, 0, 5, 7, 4, 100, 2, 8, 30, 0, 7, 5, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 16, 0, 0, 0}, {magic_exe_empty_name + 465, 5, 4, 20, 8, 0, 3, 6, 4, 100, 2, 8, 31, 1, 8, 7, 1, 0, 1, 0, 0, 96, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 474, 5, 0, -1, 0, 0, 5, 6, 4, 100, 2, 8, 32, 0, 9, 7, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 480, 1, 8, 38, 0, 0, 5, 6, 4, 150, 3, 8, 12, 3, 10, 5, 3, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0x4000, 0, 0, 0}, {magic_exe_empty_name + 486, 6, 0, -1, 0, 0, 5, 6, 4, 150, 3, 8, 20, 0, 11, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 495, 4, 4, 31, 0, 0, 4, 6, 4, 150, 3, 8, 26, 2, 12, 7, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 508, 1, 8, 31, 0, 0, 5, 10, 4, 150, 3, 8, 15, 3, 13, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 517, 3, 0, -1, 0, 0, 5, 6, 4, 150, 3, 8, 33, 0, 14, 6, 1, 0, 1, 0, 5, 1, 0, 0, 0, 0, 0, 4, 0, 0}, {magic_exe_empty_name + 526, 1, 6, 34, 0, 0, 5, 6, 4, 200, 4, 8, 19, 3, 15, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0x1000, 0, 0, 0}, {magic_exe_empty_name + 536, 6, 5, 20, 8, 0, 5, 6, 4, 200, 4, 8, 25, 1, 16, 8, 2, 0, 1, 0, 0, 97, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 543, 7, 5, 101, 0, 0, 5, 6, 6, 200, 4, 3, 1, 0, 17, 8, 1, 0, 1, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 553, 1, 8, 31, 0, 0, 5, 6, 4, 200, 4, 8, 3, 3, 18, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 559, 6, 6, 31, 0, 0, 6, 6, 4, 200, 4, 8, 34, 0, 19, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 570, 6, 0, -1, 0, 0, 5, 6, 4, 0x12C, 6, 8, 29, 0, 20, 7, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 64, 0, 0, 0}, {magic_exe_empty_name + 576, 7, 0, -1, 0, 0, 5, 6, 4, 0x12C, 6, 8, 8, 0, 21, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 582, 7, 4, 100, 0, 0, 4, 6, 4, 0x12C, 6, 8, 13, 0, 22, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 589, 1, 8, 30, 0, 0, 5, 10, 4, 0x12C, 6, 8, 21, 3, 23, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 597, 5, 5, 31, 0, 0, 4, 10, 4, 0x12C, 6, 8, 5, 2, 24, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 605, 1, 5, 32, 0, 0, 4, 6, 4, 0x1F4, 10, 8, 24, 3, 25, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 64, 0, 0}, {magic_exe_empty_name + 617, 6, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 7, 0, 26, 10, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 627, 2, 8, 35, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 23, 3, 27, 5, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 637, 9, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 14, 0, 28, 8, 1, 0, 1, 0, 0, 1, 0, 32, 0, 0, 16, 3, 0, 0}, {magic_exe_empty_name + 645, 9, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 16, 0, 29, 10, 1, 0, 1, 0, 0, 1, 0, 32, 0, 0, 0, 3, 0, 0}, {magic_exe_empty_name + 658, 5, 8, 20, 8, 0, 6, 6, 4, 0x1F4, 10, 7, 27, 1, 30, 6, 1, 0, 1, 0, 0, 33, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 651, 8, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 9, 0, 31, 9, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 671, 1, 7, 33, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 11, 3, 32, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 8, 0, 0}, {magic_exe_empty_name + 683, 8, 8, 30, 0, 0, 5, 9, 4, 0x1F4, 10, 8, 4, 2, 33, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0}, {magic_exe_empty_name + 697, 12, 0, -1, 0, 0, 8, 12, 4, 0x258, 0, 19, 0, 0, 39, 12, 1, 0, 1, 0, 0, 1, 0, 36, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 704, 6, 0, -1, 0, 0, 4, 4, 4, 60, 2, 14, 12, 0, 0, 10, 1, 2, 1, 0, 0, 2, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 712, 8, 2, 20, 8, 0, 4, 6, 6, 100, 2, 14, 13, 0, 0, 20, 1, 5, 1, 0, 0, 2, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 719, 0, 10, 10, 10, 0, 2, 4, 2, 100, 2, 14, 33, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 0x108, 0, 0, 0}, {magic_exe_empty_name + 728, 10, 10, 10, 99, 0, 5, 7, 8, 160, 2, 14, 14, 3, 0, 30, 1, 3, 1, 0, 0, 2, 0, -0x8000, 0, 0, 0x100, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 1, 100, 0, 0, 2, 5, 2, 15, 1, 0, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 1, 100, 0, 0, 2, 5, 2, 30, 1, 0, 8, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 755, 1, 1, 20, 8, 0, 1, 5, 2, 30, 1, 0, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 762, 4, 1, 100, 0, 0, 2, 5, 4, 60, 1, 0, 9, 3, 0, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {magic_exe_empty_name + 770, 2, 2, 35, 4, 0, 3, 7, 2, 50, 1, 0, 22, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 5, 2, 60, 2, 0, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 786, 7, 3, 100, 0, 0, 3, 7, 2, 120, 2, 0, 6, 0, 0, 3, 1, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 736, 2, 0, -1, 0, 0, 2, 5, 2, 20, 1, 1, 0, 0, 0, 2, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 4, 0, -1, 0, 0, 2, 5, 2, 40, 1, 1, 3, 8, 0, 2, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 5, 0, -1, 0, 0, 3, 5, 2, 80, 2, 1, 4, 0, 0, 2, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 755, 2, 1, 20, 8, 0, 1, 5, 2, 60, 2, 1, 15, 3, 0, 2, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 809, 4, 4, 35, 4, 0, 4, 8, 2, 150, 3, 1, 24, 0, 0, 2, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 817, 2, 5, 31, 4, 0, 3, 9, 2, 180, 4, 1, 21, 0, 0, 2, 1, 0, 4, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 827, 2, 0, -1, 0, 0, 1, 5, 2, 60, 2, 1, 32, 0, 0, 2, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {magic_exe_empty_name + 777, 1, 0, -1, 0, 0, 1, 5, 2, 120, 4, 1, 0, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 837, 3, 2, 20, 6, 0, 3, 5, 4, 100, 2, 1, 9, 3, 0, 3, 1, 0, 4, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 846, 5, 0, -1, 0, 0, 3, 6, 4, 160, 3, 1, 10, 3, 0, 7, 2, 0, 2, 0, 6, 8, 0, 0x200, 0, 0, 0, 4, 0, 0}, {magic_exe_empty_name + 857, 12, 0, -1, 0, 2, 4, 7, 2, 200, 4, 1, 6, 0, 0, 12, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 1, 36, 4, 0, 2, 7, 2, 25, 1, 2, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 1, 36, 4, 0, 2, 7, 2, 50, 1, 2, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 4, 1, 36, 4, 0, 3, 7, 2, 100, 2, 2, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 762, 4, 1, 36, 4, 0, 2, 7, 4, 100, 2, 2, 3, 9, 0, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {magic_exe_empty_name + 809, 3, 6, 35, 4, 0, 4, 10, 2, 200, 2, 2, 24, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 7, 2, 150, 3, 2, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 867, 4, 0, -1, 0, 0, 3, 7, 2, 120, 3, 2, 5, 0, 0, 1, 1, 0, 6, 0, 1, 0, 0, 0, 0, 0, 64, 4, 0, 0}, {magic_exe_empty_name + 879, 1, 7, 31, 4, 0, 4, 9, 2, 240, 4, 2, 21, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 888, 8, 5, 36, 4, 0, 4, 8, 6, 160, 4, 2, 11, 3, 0, 10, 2, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 1, 101, 0, 0, 3, 6, 4, 25, 1, 3, 0, 0, 0, 1, 1, 0, 8, 0, 0, 8, 0, -0x7E00, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 1, 101, 0, 0, 3, 6, 4, 50, 1, 3, 3, 8, 0, 1, 1, 0, 6, 0, 0, 8, 0, -0x7E00, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 4, 1, 101, 0, 0, 4, 6, 4, 100, 2, 3, 4, 0, 0, 1, 1, 0, 6, 0, 0, 8, 0, -0x7E00, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 755, 1, 1, 20, 8, 0, 2, 6, 4, 45, 2, 3, 15, 3, 0, 1, 1, 0, 6, 0, 0, 8, 0, -0x7E00, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 770, 2, 2, 35, 4, 0, 4, 8, 4, 75, 2, 3, 22, 0, 0, 1, 1, 0, 4, 0, 0, 8, 0, -0x7E00, 0, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 817, 1, 5, 31, 4, 0, 4, 10, 4, 180, 3, 3, 21, 0, 0, 1, 1, 0, 4, 0, 0, 8, 0, -0x7DFC, 2, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 827, 1, 1, 101, 0, 0, 2, 6, 4, 100, 2, 3, 10, 33, 0, 1, 1, 0, 6, 1, 0, 8, 0, -0x7E00, 0, 0, 8, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 2, 6, 2, 150, 3, 3, 0, 0, 0, 10, 1, 0, 1, 0, 0, 8, 0, -0x7E00, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 899, 8, 6, 101, 0, 0, 3, 9, 6, 160, 3, 3, 9, 3, 0, 10, 2, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 911, 5, 10, 10, 10, 0, 5, 8, 8, 200, 4, 3, 13, 0, 0, 20, 2, 0, 1, 0, 0, 8, 0, 0x200, 0, 0, 8, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 0, -1, 0, 0, 2, 8, 2, 50, 2, 4, 3, 8, 0, 3, 1, 0, 6, 0, 0, 64, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 4, 0, -1, 0, 0, 3, 8, 2, 100, 2, 4, 4, 0, 0, 3, 1, 0, 6, 0, 0, 64, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 827, 1, 0, -1, 0, 0, 1, 8, 2, 40, 2, 4, 32, 0, 0, 3, 1, 0, 6, 2, 0, 64, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {magic_exe_empty_name + 920, 8, 0, -1, 0, 0, 4, 9, 2, 160, 4, 4, 5, 0, 0, 4, 1, 0, 6, 0, 0, 64, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 932, 0, 12, 10, 10, 0, 2, 9, 2, 180, 4, 4, 34, 3, 0, 12, 1, 0, 1, 0, 0, 64, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 945, 12, 0, -1, 0, 0, 8, 15, 2, 200, 4, 4, 6, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, 192, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 8, 2, 150, 2, 4, 0, 0, 0, 30, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 736, 3, 0, -1, 0, 0, 2, 4, 2, 10, 1, 5, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 5, 0, -1, 0, 0, 2, 4, 2, 20, 1, 5, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 6, 0, -1, 0, 0, 3, 4, 2, 40, 1, 5, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, -0x8000, 0, 0, 0}, {magic_exe_empty_name + 755, 3, 1, 20, 8, 0, 1, 4, 2, 30, 1, 5, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 777, 2, 0, -1, 0, 0, 1, 4, 2, 60, 2, 5, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 951, 7, 0, -1, 0, 0, 3, 4, 6, 100, 2, 5, 9, 3, 0, 5, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 0, -1, 0, 0, 2, 6, 2, 15, 1, 6, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x7C00, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 2, 0, -1, 0, 0, 2, 6, 2, 30, 1, 6, 3, 8, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x7C00, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 755, 1, 1, 20, 8, 0, 1, 6, 2, 45, 1, 6, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x7C00, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 770, 1, 2, 35, 4, 0, 3, 8, 2, 75, 1, 6, 22, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x7C00, 0, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 6, 2, 90, 1, 6, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x7C00, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 963, 1, 2, 21, 6, 0, 2, 6, 2, 100, 1, 6, 4, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, 0x400, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 0, -1, 0, 1, 2, 6, 2, 15, 1, 7, 0, 0, 0, 1, 1, 0, 8, 0, 0, 32, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 0, -1, 0, 1, 2, 6, 2, 30, 1, 7, 3, 8, 0, 1, 1, 0, 6, 0, 0, 32, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 4, 0, -1, 0, 1, 3, 6, 2, 60, 1, 7, 4, 0, 0, 1, 1, 0, 6, 0, 0, 32, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 762, 4, 0, -1, 0, 1, 2, 6, 4, 60, 1, 7, 3, 9, 1, 3, 1, 0, 4, 0, 0, 33, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {magic_exe_empty_name + 817, 1, 5, 31, 4, 1, 3, 10, 4, 180, 2, 7, 21, 0, 0, 1, 1, 0, 4, 0, 0, 32, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 1, 1, 6, 2, 90, 2, 7, 0, 0, 0, 10, 1, 0, 1, 0, 0, 32, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 972, 1, 3, 20, 8, 1, 2, 6, 2, 80, 2, 7, 15, 3, 0, 1, 1, 0, 6, 0, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 983, 5, 0, -1, 0, 2, 4, 9, 4, 160, 3, 7, 6, 0, 0, 3, 1, 0, 4, 0, 0, 33, 0, 0, 0, 0, 0, 3, 0, 0}, {magic_exe_empty_name + 995, 5, 3, 20, 8, 1, 4, 8, 6, 160, 3, 7, 11, 3, 0, 5, 2, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 0, -1, 0, 0, 2, 4, 2, 10, 1, 8, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 0, -1, 0, 0, 2, 4, 2, 20, 1, 8, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 755, 1, 1, 20, 8, 0, 1, 4, 2, 30, 1, 8, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 762, 4, 0, -1, 0, 0, 2, 4, 4, 40, 1, 8, 3, 9, 0, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {magic_exe_empty_name + 809, 3, 4, 35, 4, 0, 4, 7, 2, 100, 1, 8, 24, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 817, 1, 5, 31, 4, 0, 3, 8, 2, 120, 2, 8, 21, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 827, 1, 0, -1, 0, 0, 1, 4, 2, 40, 1, 8, 32, 0, 0, 1, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 4, 2, 60, 2, 8, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 1003, 5, 0, -1, 0, 0, 3, 5, 2, 80, 1, 8, 5, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, 0, 0, 0, -0x8000, 1, 0, 0}, {magic_exe_empty_name + 1011, 6, 0, -1, 0, 0, 5, 8, 4, 200, 3, 8, 25, 6, 0, 4, 1, 0, 4, 0, 1, 1, 0, 32, -128, 0, 0, 3, 0, 0}, {magic_exe_empty_name + 736, 1, 0, -1, 0, 0, 4, 5, 2, 20, 1, 9, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 0, -1, 0, 0, 4, 5, 2, 40, 1, 9, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 4, 0, -1, 0, 0, 5, 5, 2, 80, 1, 9, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 827, 1, 0, -1, 0, 0, 1, 5, 2, 80, 1, 9, 32, 0, 0, 1, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 5, 2, 120, 2, 9, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 1020, 15, 5, 101, 0, 0, 7, 6, 4, 160, 2, 9, 9, 6, 0, 20, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 0, -1, 0, 0, 3, 4, 2, 10, 1, 10, 0, 0, 0, 2, 1, 0, 8, 0, 0, 4, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 0, -1, 0, 0, 3, 4, 2, 20, 1, 10, 3, 8, 0, 2, 1, 0, 6, 0, 0, 4, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 4, 0, -1, 0, 0, 4, 4, 2, 40, 1, 10, 4, 0, 0, 2, 1, 0, 6, 0, 0, 4, 0, -0x8000, 0, 0, -0x8000, 0, 0, 0}, {magic_exe_empty_name + 1032, 4, 3, 20, 6, 0, 4, 5, 2, 80, 2, 10, 5, 0, 0, 2, 1, 0, 6, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 770, 2, 2, 35, 4, 0, 3, 6, 2, 60, 2, 10, 22, 0, 0, 2, 1, 0, 4, 0, 0, 4, 0, -0x8000, 0, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 2, 4, 2, 120, 2, 10, 0, 0, 0, 20, 1, 0, 1, 0, 0, 4, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 1044, 10, 5, 101, 0, 0, 8, 8, 4, 100, 1, 10, 9, 6, 0, 15, 1, 0, 1, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 736, 1, 0, -1, 0, 0, 2, 4, 2, 10, 1, 11, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 0, -1, 0, 0, 2, 4, 2, 20, 1, 11, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 755, 1, 1, 20, 8, 0, 1, 4, 2, 30, 1, 11, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 809, 3, 4, 35, 4, 0, 4, 7, 2, 100, 1, 11, 24, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 817, 1, 5, 31, 4, 0, 3, 8, 2, 120, 2, 11, 21, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 4, 2, 60, 2, 11, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 1058, 4, 2, 20, 8, 0, 2, 4, 4, 60, 1, 11, 9, 3, 0, 3, 1, 0, 4, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 1003, 5, 0, -1, 0, 0, 3, 5, 2, 80, 3, 11, 5, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, 0, 0, 0, -0x8000, 1, 0, 0}, {magic_exe_empty_name + 1070, 4, 3, 20, 8, 0, 4, 6, 4, 120, 2, 11, 10, 3, 0, 2, 1, 0, 4, 0, 0, 96, 0, 0, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 1078, 9, 0, -1, 0, 0, 5, 7, 4, 200, 2, 11, 11, 3, 0, 10, 1, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 3, 0, 0}, {magic_exe_empty_name + 736, 1, 0, -1, 0, 0, 2, 4, 2, 10, 1, 12, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 745, 3, 0, -1, 0, 0, 2, 4, 2, 20, 1, 12, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {magic_exe_empty_name + 797, 4, 0, -1, 0, 0, 3, 4, 2, 40, 1, 12, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 755, 1, 1, 20, 8, 0, 1, 4, 2, 30, 1, 12, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 762, 4, 0, -1, 0, 0, 2, 4, 4, 40, 1, 12, 3, 9, 1, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 770, 2, 2, 35, 4, 0, 3, 6, 2, 60, 1, 12, 22, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x4010, 0, 0, 0}, {magic_exe_empty_name + 817, 1, 5, 31, 4, 0, 3, 8, 2, 120, 2, 12, 21, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {magic_exe_empty_name + 827, 1, 0, -1, 0, 0, 1, 4, 2, 40, 1, 12, 32, 0, 0, 1, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 4, 2, 60, 2, 12, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {magic_exe_empty_name + 1087, 5, 0, -1, 0, 0, 5, 7, 6, 200, 2, 12, 11, 3, 0, 10, 1, 0, 2, 0, 6, 8, 0, 0x200, 0, 0, 0, 4, 0, 0}, {magic_exe_empty_name + 736, 3, 0, -1, 0, 0, 2, 7, 2, 30, 2, 13, 0, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x2000, 0, 0, 0}, {magic_exe_empty_name + 745, 5, 0, -1, 0, 0, 2, 7, 2, 60, 3, 13, 3, 8, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x2002, 0, 0, 0}, {magic_exe_empty_name + 797, 6, 0, -1, 0, 0, 3, 7, 2, 120, 3, 13, 4, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, -0x6000, 0, 0, 0}, {magic_exe_empty_name + 770, 4, 2, 35, 4, 0, 3, 8, 2, 180, 2, 13, 22, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x6010, 0, 0, 0}, {magic_exe_empty_name + 777, 0, 0, -1, 0, 0, 1, 7, 2, 180, 2, 13, 0, 0, 0, 40, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 0x2020, 0, 0, 0}, {magic_exe_empty_name + 1101, 8, 0, -1, 0, 0, 4, 8, 4, 160, 3, 13, 5, 0, 0, 5, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0x2000, 0, 0, 0}, {magic_exe_empty_name + 1112, 10, 0, -1, 0, 0, 6, 9, 4, 240, 4, 13, 9, 6, 0, 12, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0}, {magic_exe_empty_name + 1125, 5, 0, -1, 0, 0, 4, 8, 2, 30, 1, 15, 6, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0xC01, 0, 0, 0}, {magic_exe_empty_name + 1138, 3, 3, 101, 0, 1, 2, 6, 4, 40, 1, 18, 6, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1150, 4, 0, -1, 0, 1, 8, 7, 4, 200, 5, 18, 6, 0, 0, 4, 1, 0, 4, 0, 0, 8, 0, 130, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1160, 10, 10, 10, 2, 1, 5, 7, 4, 150, 3, 18, 6, 0, 0, 15, 1, 0, 1, 0, 0, 64, 0, 1, 0, 0, 9, 0, 0, 0}, {magic_exe_empty_name + 1171, 12, 0, -1, 0, 0, 4, 6, 2, 100, 4, 18, 6, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, 131, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1186, 1, 4, 104, 0, 0, 6, 10, 2, 0x190, 12, 18, 6, 0, 0, 15, 1, 0, 1, 0, 4, 8, 0, 0x200, 32, 0, 1, 4, 0, 0}, {magic_exe_empty_name + 1198, 7, 4, 101, 0, 1, 5, 8, 4, 0x15E, 10, 18, 6, 0, 0, 8, 1, 0, 4, 0, 0, 8, 0, 0x200, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1206, 10, 0, -1, 0, 1, 5, 9, 8, 0x12C, 8, 18, 6, 0, 0, 20, 1, 0, 1, 0, 0, 8, 0, 0x200, 8, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1215, 9, 9, 31, 0, 2, 7, 10, 6, 0x226, 15, 18, 6, 0, 0, 12, 1, 0, 1, 0, 0, 8, 0, 0x2201, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1222, 6, 5, 101, 0, 1, 4, 11, 2, 0x28A, 14, 18, 6, 0, 0, 10, 1, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0x2001, 0, 0, 0}, {magic_exe_empty_name + 1228, 30, 30, 101, 0, 3, 10, 12, 4, 0x384, 30, 18, 6, 0, 0, 30, 1, 0, 1, 0, 0, 8, 0, 0x200, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1240, 3, 0, -1, 0, 1, 4, 5, 2, 25, 1, 20, 6, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, 220, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1250, 4, 0, -1, 0, 1, 3, 6, 2, 80, 1, 20, 6, 0, 0, 3, 1, 0, 4, 0, 1, 0, 0, 216, 0, 0, 129, 4, 0, 0}, {magic_exe_empty_name + 1257, 7, 1, 105, 0, 1, 3, 8, 4, 250, 1, 20, 6, 0, 0, 10, 1, 0, 1, 0, 254, 0, 0, 216, 0, 0, 65, 0, 0, 0}, {magic_exe_empty_name + 1271, 5, 0, -1, 0, 1, 1, 6, 4, 250, 5, 20, 6, 0, 0, 5, 1, 0, 6, 0, 0, 0, 0, 0x1D8, 0, 0, 0x2001, 0, 0, 0}, {magic_exe_empty_name + 1282, 14, 0, -1, 0, 1, 5, 7, 4, 80, 3, 20, 6, 0, 0, 12, 1, 0, 1, 0, 0, 8, 0, 0x3DC, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1288, 7, 0, -1, 0, 2, 6, 8, 4, 0x1F4, 5, 20, 6, 0, 0, 8, 1, 0, 4, 0, 253, 8, 0, 0x3D8, 0, 0, 0x801, 8, 0, 0}, {magic_exe_empty_name + 1296, 5, 4, 33, 8, 2, 4, 8, 2, 0x145, 7, 20, 6, 0, 0, 5, 1, 0, 4, 0, 0, 8, 0, 0x3D8, 0, 0, 0x2805, 0, 0, 0}, {magic_exe_empty_name + 1310, 9, 0, -1, 0, 3, 8, 10, 6, 0x258, 8, 20, 6, 0, 0, 8, 1, 0, 4, 0, 252, 8, 0, 0x3D8, 0, 0, 1, 11, 0, 0}, {magic_exe_empty_name + 1324, 20, 10, 33, 8, 3, 10, 12, 4, 0x384, 15, 20, 6, 0, 0, 20, 1, 0, 1, 0, 251, 8, 0, 0x1BD8, 32, 0, 1, 8, 0, 0}, {magic_exe_empty_name + 1335, 4, 0, -1, 0, 1, 3, 3, 2, 30, 0, 20, 6, 0, 0, 3, 1, 0, 6, 0, 0, 0, 0, 216, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1343, 5, 0, -1, 0, 2, 3, 7, 4, 250, 5, 19, 6, 0, 0, 6, 1, 0, 4, 0, 2, 16, 0, 128, 64, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1352, 10, 0, -1, 0, 0, 4, 10, 2, 50, 1, 19, 6, 0, 0, 10, 1, 0, 1, 0, 1, 0, 0, 0, 64, 0, 0xC01, 0, 0, 0}, {magic_exe_empty_name + 1368, 13, 0, -1, 0, 2, 7, 8, 6, 0x226, 15, 19, 6, 0, 0, 15, 1, 0, 1, 0, 1, 8, 0, 0x208, -128, 0, 1, 0x800, 0, 0}, {magic_exe_empty_name + 1374, 15, 0, -1, 0, 3, 10, 12, 8, 0x3B6, 20, 19, 6, 0, 0, 18, 1, 0, 1, 0, 2, 8, 0, 0x4208, -128, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1385, 7, 0, -1, 0, 0, 3, 6, 4, 70, 2, 16, 6, 0, 0, 8, 1, 0, 2, 0, 0, 32, 0, 0, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1395, 2, 3, 37, 4, 1, 2, 8, 4, 100, 3, 16, 6, 0, 0, 1, 1, 0, 4, 0, 0, 40, 0, 0x200, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1403, 4, 0, -1, 0, 1, 3, 7, 4, 0x113, 8, 16, 6, 0, 0, 3, 1, 0, 4, 0, 253, 8, 0, 0x200, 0, 0, 1, 128, 0, 0}, {magic_exe_empty_name + 1415, 15, 1, 103, 0, 1, 4, 7, 4, 0x145, 7, 16, 6, 0, 0, 30, 1, 0, 1, 0, 255, 0, 0, 0, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1424, 4, 0, -1, 0, 1, 3, 7, 4, 200, 4, 16, 6, 0, 0, 10, 1, 0, 2, 0, 4, 0, 0, 0, 16, 0, 1, 4, 0, 0}, {magic_exe_empty_name + 1438, 15, 15, 10, 2, 2, 8, 9, 4, 0x1C2, 9, 16, 6, 0, 0, 20, 1, 0, 1, 0, 0, 64, 0, 130, 0, 0, 9, 0, 0, 0}, {magic_exe_empty_name + 1450, 20, 20, 10, 2, 3, 10, 15, 4, 0x320, 17, 16, 6, 0, 0, 30, 1, 0, 1, 0, 0, 0, 0, 130, 0, 0, 9, 2, 0, 0}, {magic_exe_empty_name + 1459, 8, 1, 103, 0, 2, 7, 9, 4, 0x257, 15, 16, 6, 0, 0, 9, 1, 0, 4, 0, 254, 8, 0, 0x200, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1467, 25, 0, -1, 0, 1, 4, 8, 2, 160, 7, 16, 6, 0, 0, 30, 1, 0, 1, 0, 0, 0, 0, 130, 0, 0, 9, 0, 0, 0}, {magic_exe_empty_name + 1483, 25, 0, -1, 0, 2, 9, 10, 4, 0x2BC, 15, 16, 6, 0, 0, 45, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1492, 25, 0, -1, 0, 3, 12, 12, 6, 0x3E8, 20, 16, 6, 0, 0, 45, 1, 0, 1, 0, 15, 128, 0, 0, 0, 0, 1, 4, 0, 0}, {magic_exe_empty_name + 1503, 0, 0, -1, 0, 0, 0, 10, 4, 50, 5, 17, 6, 0, 0, 45, 1, 8, 1, 0, 0, 2, 0, 194, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1519, 18, 0, -1, 0, 1, 0, 8, 4, 225, 4, 17, 6, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, 194, 0, 0, 0x801, 64, 0, 0}, {magic_exe_empty_name + 1533, 3, 0, -1, 0, 0, 0, 6, 2, 20, 2, 17, 6, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, 194, 0, 0, 0x801, 64, 0, 0}, {magic_exe_empty_name + 1550, 12, 10, 30, 4, 2, 7, 9, 4, 0x1F4, 10, 17, 6, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 9, 1, 0, 0}, {magic_exe_empty_name + 1562, 15, 0, -1, 0, 1, 8, 9, 10, 170, 8, 17, 6, 0, 0, 10, 1, 0, 1, 0, 0, 8, 0, 0x382, 0, 0, 65, 0, 0, 0}, {magic_exe_empty_name + 1576, 15, 8, 34, 0, 3, 8, 10, 6, 0x28A, 17, 17, 6, 0, 0, 20, 1, 0, 1, 0, 0, 24, 0, 0x2200, 0, 0, 0x1001, 0, 0, 0}, {magic_exe_empty_name + 1582, 20, 20, 102, 0, 3, 10, 14, 8, 0x3E8, 25, 17, 6, 0, 0, 25, 1, 0, 1, 0, 0, 8, 0, 0x228, 0, 0, 1, 0, 0, 0}, {magic_exe_empty_name + 1592, 4, 0, -1, 0, 1, 3, 7, 2, 120, 2, 17, 6, 0, 0, 6, 1, 0, 2, 0, 4, 4, 0, 0, 0, 0, 1, 6, 0, 0}};
int magic_exe_level_experience[9] = {0, 20, 60, 120, 200, 0x12C, 0x1C2, 0x258, 0x3E8}; /* experience at which each level begins */
struct Magic_Exe_Race_Type magic_exe_race_types[14] = {{magic_exe_empty_name + 406, 3, {20, 10, 25, 0, 0, 0, 0, 15, 2, 0}}, {magic_exe_empty_name + 1598, 2, {11, 13, 0, 0, 0, 0, 0, 5, 0, 0}}, {magic_exe_empty_name + 1607, 2, {25, 14, 0, 0, 0, 0, 0, 2, -2, 1}}, {magic_exe_empty_name + 543, 3, {33, 11, 14, 0, 0, 0, 0, 5, -1, 0}}, {magic_exe_empty_name + 1616, 4, {9, 13, 20, 24, 0, 0, 0, 7, -2, 0}}, {magic_exe_empty_name + 1624, 5, {10, 17, 24, 6, 14, 0, 0, 5, -1, 2}}, {magic_exe_empty_name + 1630, 4, {20, 6, 9, 13, 0, 0, 0, 15, 0, 0}}, {magic_exe_empty_name + 1639, 2, {24, 14, 0, 0, 0, 0, 0, 5, -2, 1}}, {magic_exe_empty_name + 1648, 1, {11, 0, 0, 0, 0, 0, 0, 10, 0, 0}}, {magic_exe_empty_name + 1657, 3, {23, 17, 13, 0, 0, 0, 0, 5, -1, 2}}, {magic_exe_empty_name + 1665, 7, {7, 10, 17, 24, 34, 12, 15, 10, 1, 2}}, {magic_exe_empty_name + 1675, 2, {14, 21, 0, 0, 0, 0, 0, 10, -1, 0}}, {magic_exe_empty_name + 1681, 0, {0, 0, 0, 0, 0, 0, 0, 10, 0, 0}}, {magic_exe_empty_name + 1685, 4, {11, 17, 34, 13, 0, 0, 0, 3, -2, 2}}};
char unused_magic_exe_realm_names[14] = "w \022'\031' '('\277 .'"; /* seven pointers into magic_exe_empty_name: "", Arcane, then the realm names Nature, Sorcery, Chaos, Life, Death */
struct Mouse_Region standard_mouse_regions[5] = {{1, 0, 0, 0, 0x13F, 199}, {0, 0, 0, 0, 0x13F, 199}, {6, 0, 0, 0, 0x13F, 199}, {1, 0, 0, 0, 0x13F, 199}, {7, 4, 0, 0, 0x13F, 158}};
char unused_M1F90[6] = {1, 2, 4, 8, 16, 32};
char *magic_exe_retort_names[18] = {"Alchemy", "Warlord", "Chaos Mastery", "Nature Mastery", "Sorcery Mastery", "Infernal Power", "Divine Power", "Sage Master", "Channeler", "Myrran", "Archmage", "Mana Focusing", "Node Mastery", "Famous", "Runemaster", "Conjurer", "Charismatic", "Artificer"};
char unused_random_events_on[78] = {1, 0, 40, 0, 20, 0, 10, 0, 10, 0, -40, -1, -20, -1, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 125, 0, 125, 0, 125, 0, 100, 0, 125, 0, 90, 0, -106, 0, -106, 0, -106, 0, -106, 0, -106, 0, 100, 0, -106, 0, 75, 0, -56, 0, -56, 0, -56, 0, -56, 0, -56, 0, 110, 0, -56, 0, 60, 0}; /* words: random_events_on (1), personality_relation_bonus[11..16], then ai_difficulty_percent rows 0-3 */ /* words: random_events_on (1), personality_relation_bonus[11..16], then ai_difficulty_percent rows 0-3 */
char *unused_impossible_ai_percent[5] = {(char *)0x0190, (char *)0x0190, (char *)0x0190, (char *)0x0190, (char *)0x0190}; /* ai_difficulty_percent[4][0..4]: 400 */
char unused_impossible_ai_research[2] = {-106, 0}; /* ai_difficulty_percent[4][5]: 150 */
char *unused_impossible_ai_food[1] = {(char *)0x0190}; /* ai_difficulty_percent[4][6]: 400 */
char unused_impossible_ai_upkeep[4] = {30, 0, 0, 0}; /* ai_difficulty_percent[4][7] (30), then ai_building_objective_bonus[0][0..1] */
int unused_ai_objective_bonus_0_2[1] = {0x500}; /* ai_building_objective_bonus[0][2..3] */
char unused_ai_objective_bonus_0_4[28] = {0, 0, 0, 0, 5, 0, 0, 0, 10, 0, 0, 0, 0, 10, 0, 0, 0, 10, 0, 0, 2, 0, 0, 0, 5, 0, 0, 0}; /* ai_building_objective_bonus[0][4] to [6][1] */
int unused_ai_objective_bonus_6_2[1] = {0x500}; /* ai_building_objective_bonus[6][2..3] */
char unused_ai_objective_bonus_6_4[4] = {0, 0, 5, 0}; /* ai_building_objective_bonus[6][4] to [7][2] */
int unused_ai_objective_bonus_7_3[2] = {0x500, 0x500}; /* ai_building_objective_bonus[7][3] to [8][1] */
char unused_ai_objective_bonus_8_2[28] = {0, 0, 3, 0, 0, 0, 0, 10, 10, 0, 15, 0, 30, 0, 10, 0, 10, 0, 15, 0, 15, 0, 10, 0, 10, 0, 10, 0}; /* ai_building_objective_bonus[8][2] to [9][4], then ai_building_category_weight's 10 words */
struct Mouse_Region main_menu_mouse_region[1] = {{1, 0, 0, 0, 0x13F, 199}};
char unused_M206A[2] = {0, 0};
int main_menu_frame = 0; /* steps 0-19 with each main menu redraw; nothing reads it */
unsigned _ovrbuffer = 0x1000;
char unused_magic_exe_outpost_name[7] = "Outpost"; /* "Outpost" with magic_exe_empty_name's first byte: city size 0's name */
char magic_exe_empty_name[1725] = "\000Hamlet\000Village\000Town\000City\000Capital\000Summoning Circle\000Earth Gate\000Stream Of Life\000Astral Gate\000Fortress\000Dark Rituals\000Altar of Battle\000Wall of Fire\000Chaos Rift\000Evil Presence\000Cursed Lands\000Pestilence\000Cloud of Shadow\000Famine\000Flying\000Nature Ward\000Sorcery Ward\000Chaos Ward\000Life Ward\000Death Ward\000Nature's Eye\000Stream of Life\000Gaia's Blessing\000Inspirations\000Prosperity\000Heavenly Light\000Consecration\000Wall of Darkness\000Nightshade\000Dwarf\000Barbarian\000Sage\000Dervish\000Beastmaster\000Bard\000Orc Warrior\000Healer\000Huntress\000Thief\000Druid\000War Monk\000Warrior Mage\000Magician\000Assassin\000Wind Mage\000Ranger\000Draconian\000Witch\000Golden One\000Ninja\000Rogue\000Amazon\000Warlock\000Unknown\000Illusionist\000Swordsman\000Priestess\000Paladin\000Black Knight\000Elven Archer\000Necromancer\000Chaos Warrior\000Chosen\000Trireme\000Galley\000Catapult\000Warship\000Spearmen\000Swordsmen\000Bowmen\000Cavalry\000Shaman\000Settlers\000Berserkers\000Halberdiers\000Priests\000Magicians\000Engineers\000Centaurs\000Manticores\000Minotaurs\000Nightblades\000Warlocks\000Nightmares\000Doom Drakes\000Air Ship\000Hammerhands\000Steam Cannon\000Golem\000Wolf Riders\000Slingers\000Longbowmen\000Elven Lords\000Pegasai\000Pikemen\000Paladins\000Stag Beetle\000Javelineers\000Dragon Turtle\000Horsebowmen\000Rangers\000Griffins\000Wyvern Riders\000War Trolls\000War Mammoths\000Magic Spirit\000Hell Hounds\000Gargoyles\000Fire Giant\000Fire Elemental\000Chaos Spawn\000Chimera\000Doom Bat\000Efreet\000Hydra\000Great Drake\000Skeletons\000Ghouls\000Night Stalker\000Werewolves\000Demon\000Wraiths\000Shadow Demons\000Death Knights\000Demon Lord\000Zombies\000Unicorns\000Guardian Spirit\000Angel\000Arch Angel\000War Bears\000Sprites\000Cockatrices\000Basilisk\000Giant Spiders\000Stone Giant\000Colossus\000Gorgons\000Earth Elemental\000Behemoth\000Great Wyrm\000Floating Island\000Phantom Beast\000Phantom Warriors\000Storm Giant\000Air Elemental\000Djinn\000Sky Drake\000Nagas\000Beastmen\000Dark Elf\000Dwarven\000Gnoll\000Halfling\000High Elf\000High Men\000Klackon\000Lizardman\000Nomad\000Orc\000Troll\000Arcane\000Nature\000Sorcery\000Chaos\000Death"; /* "", then the city size, city spell, unit, race and realm names */
/* MAGIC.EXE's start: reads CONFIG.MOM and MAGIC.SET, starts the sound drivers, plays the intro unless
   WIZARDS.EXE ran it with "JENNY", and runs the main menu; on Quit saves SAVE9.GAM. */
void far main(int unused_argc, char **argv)
{
    int menu_music;
    int file;
    int save_number;
    int music_io;
    int music_irq;
    int digi_drv;
    int digi_io;
    int digi_irq;
    int digi_dma;
    char file_name[40];
    char found_name[30];  /* also the save number's digits */
    register int music_drv;
    register int music_dma;

    reserved_emm_left = 0x9e;
    if (!Find_File("CONFIG.MOM", found_name))
        Quit_With_Message("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    file = fopen("CONFIG.MOM", "rb");
    fread(&config_digi_io, 0x12, 1, file);
    fclose(file);
    Load_Settings_File();
    /* CONFIG.MOM's first card, in config_digi_*, goes to the music driver (Init_Sound_Drivers' order), the
       second, in config_midi_*, to the digi driver. Each INSTALL card code becomes a SNDDRV.LBX driver number;
       a -1 setting lets the driver find its own. */
    /* LATENT BUG: a card code not listed here would start the sound drivers with a stray driver number.
       Only the switch's cases set music_drv (and below, digi_drv); INSTALL writes no other code. */
    music_io = config_digi_io;
    music_irq = config_digi_irq;
    music_dma = -1;
    switch (config_digi_driver) {
    case 0: music_drv = 0; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 1: music_drv = 1; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x10: music_drv = 2; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x12: music_drv = 3; music_irq = -1; music_dma = -1; break;
    case 0x18: music_drv = 4; music_irq = -1; music_dma = -1; break;
    case 0x20: music_drv = 5; music_irq = -1; music_dma = -1; break;
    case 0x19: music_drv = 6; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x21: music_drv = 7; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x22: music_drv = 8; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x30: music_drv = 9; music_dma = -1; break;
    case 0x31: music_drv = 9; music_dma = -1; break;
    case 0x38: music_drv = 10; music_dma = -1; break;
    }
    if (music_drv >= 9) {
        DOS_Print_String("Initializing Roland Drivers...$");
        Mark_Time();
        Wait_Ticks_After_Mark(2);
    }
    digi_io = config_midi_io;
    digi_irq = config_midi_irq;
    digi_dma = config_midi_dma;
    switch (config_midi_driver) {
    case 0: digi_drv = 0; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 1: digi_drv = 1; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x10: digi_drv = 0; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x12: digi_drv = 3; break;
    case 0x18: digi_drv = 4; break;
    case 0x20: digi_drv = 5; music_irq = digi_irq; music_dma = digi_dma; break;  /* the music driver gets this card's IRQ and DMA */
    case 0x19: digi_drv = 6; digi_io = -1; break;
    case 0x21: digi_drv = 7; digi_io = -1; break;
    case 0x22: digi_drv = 8; break;
    case 0x30: digi_drv = 9; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x31: digi_drv = 9; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x38: digi_drv = 10; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    }
    if (music_drv == 2)
        digi_drv = 2;
    if (sound_mode > 2 || sound_mode < 0)  /* moot: sound_mode is set to 2 below */
        sound_mode = 0;
    input_mode = 1;
    /* A save slot whose SAVEn.GAM is gone is freed and its name cleared, in MAGIC.SET too. */
    for (save_number = 1; save_number < 9; save_number++) {
        if (save_slot_used[save_number - 1] != 0) {
            itoa(save_number, found_name, 10);
            strcpy(file_name, "SAVE");
            strcat(file_name, found_name);
            strcat(file_name, ".GAM");
            Find_File(file_name, found_name);
            if (found_name[0] == 0) {
                save_slot_used[save_number - 1] = 0;
                strcpy(save_game_names[save_number - 1], magic_exe_empty_name);
                file = fopen("MAGIC.SET", "wb");
                fwrite(&sound_effects, 0x1d2, 1, file);
                fclose(file);
            }
        }
    }
    Set_Required_EMM(0xa8c);
    Set_Required_Free_Memory(0x247);
    input_mode = 1;
    sound_mode = 2;
    Init_Graphics_Sound_And_Input(input_mode, sound_mode, "FONTS.LBX", music_drv, music_io, music_irq, music_dma,
        digi_drv, digi_io, digi_irq, digi_dma);
    Disable_Debug();
    Allocate_Game_Data(0x17d4);
    Disable_Cancel();
    Load_Palette(0, -1);
    Apply_Palette();
    /* LATENT BUG: argc goes unchecked; run with no argument, argv[1] is NULL and this reads DS:0, where
       Borland's null-pointer check area holds zeros, so the intro plays as meant. */
    if (argv[1][0] == 'J' && argv[1][1] == 'E' && argv[1][2] == 'N' && argv[1][3] == 'N' &&
        argv[1][4] == 'Y') {
    } else {
        Play_Intro_Animation();
    }
    Load_Main_Menu_And_Portraits();
    Load_Terrain_Move_Costs();
    Load_Spell_Data();
    Init_Credits();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Set_Draw_To_Back_Page();
    Stop_Music();
    menu_music = Load_LBX_Entry("music", 0x68);
    if (background_music == 1)
        Play_Music_Or_Sound(menu_music);
    Load_Palette(0, -1);
    Apply_Palette();
    Run_Main_Menu_Until_Quit();
    Save_Game(8);
    Quit_With_Memory_Report();
}

/* Empty: MAGIC.EXE's warning sound plays nothing (its warning box and the load screen's Quit call it). */
void far Play_Warning_Sound(void)
{
}

/*
 * Runs the main menu until the player quits: Continue starts SAVE9.GAM in WIZARDS.EXE, Load, New Game and
 * Hall of Fame run their screens and come back here; Quit ends the game. Rereads CONFIG.MOM first, as main did.
 */
void far Run_Main_Menu_Until_Quit(void)
{
    register int config_file;
    register int quit;
    int choice; /* as menu_selection */
    char found[30];

    if (!Find_File("CONFIG.MOM", found))
        Quit_With_Message("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    config_file = fopen("CONFIG.MOM", "rb");
    fread(&config_digi_io, 0x12, 1, config_file);
    fclose(config_file);
    quit = 0;
    fade_in_pending = 1;
    pending_menu_choice = -1;
    Disable_Cancel();
    while (!quit) {
        Set_Text_Shadow_Color(0);
        Clear_Help_Regions();
        choice = Run_Main_Menu();
        Clear_Help_Regions();
        fade_in_pending = 0;
        switch (choice) {
        case 0: Stop_Music(); Start_Game_From_Save(8); settings_screen_state = -1; break;
        case 1: Run_Load_Screen(); break;
        case 2: Run_New_Game_Screens(); settings_screen_state = -1; break;
        case 3: quit = 1; settings_screen_state = -1; break;
        case 4: Run_Hall_Of_Fame_Screen(); Init_Credits(); break;
        }
    }
    Quit_With_Message("Thank you for playing Master of Magic!");
}

/*
 * Loads the main menu's pictures (MAINSCRN's title animation and background, VORTEX's five
 * buttons) and the fourteen wizard portraits, and puts MAINSCRN, WIZARDS and SPELLDAT in reserved EMM.
 */
void far Load_Main_Menu_And_Portraits(void)
{
    int i;

    Load_LBX_To_Reserved_EMM("MAINSCRN");
    main_menu_animation = Load_LBX_Entry("MAINSCRN", 0);
    continue_button = Load_LBX_Entry("VORTEX", 1);
    hall_of_fame_button = Load_LBX_Entry("VORTEX", 2);
    load_button = Load_LBX_Entry("VORTEX", 5);
    new_game_button = Load_LBX_Entry("VORTEX", 4);
    quit_button = Load_LBX_Entry("VORTEX", 3);
    main_menu_background = Load_LBX_Entry("MAINSCRN", 5);
    Load_LBX_To_Reserved_EMM("WIZARDS");
    for (i = 0; i < 14; i++)
        wizard_portraits[i] = Load_LBX_Entry("WIZARDS", i);
    Load_LBX_To_Reserved_EMM("SPELLDAT");
}

/*
 * Shows the main menu, with Continue only when SAVE9.GAM exists and Load only when a saved game does, and
 * returns the player's choice as menu_selection (0-4); a choice the load screen left in pending_menu_choice instead.
 */
int far Run_Main_Menu(void)
{
    register int input;
    register int done;
    int i; /* the save slot, 1-9; first the pending choice */
    int continue_row; /* 1 when Continue takes the place of a missing Load */
    int continue_hotkey;
    int new_game_hotkey;
    int quit_hotkey;
    int faded_in;
    int escape_hotkey;
    int hall_of_fame_hotkey;
    int load_hotkey;
    char file_name[30];
    char slot_text[30];
    char found[30];

    if (pending_menu_choice != -1) {
        i = pending_menu_choice;
        pending_menu_choice = -1;
        return i;
    }
    settings_screen_state = -1;
    faded_in = 0;
    continue_save_exists = 0;
    menu_selection = -1;
    saved_games_exist = 0;
    main_menu_frame = 0;
    done = 0;
    fade_in_pending = 1;
    if (fade_in_pending != 0) /* always true: the flag was just set */
        Fade_Out_4_Steps();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Set_Draw_To_Back_Page();
    Load_Palette(2, -1);
    Load_Settings_File();
    help_regions[0].help_entry = -1;
    help_regions[1].help_entry = -1;
    help_regions[2].help_entry = -1;
    help_regions[3].help_entry = -1;
    help_regions[4].help_entry = -1;
    num_saved_games = 0;
    for (i = 1; i < 10; i++) {
        strcpy(file_name, "SAVE");
        itoa(i, slot_text, 10);
        strcat(file_name, slot_text);
        strcat(file_name, ".GAM");
        if (Find_File(file_name, found)) {
            if (i < 9) {
                unused_save_slots[num_saved_games] = i - 1;
                num_saved_games++;
            } else {
                continue_save_exists = 1;
            }
        } else {
            unused_save_slots[num_saved_games] = -1; /* ends the list, until a later slot is found */
        }
    }
    if (num_saved_games > 0)
        saved_games_exist = 1;
    Clear_Controls();
    continue_row = 0;
    if (saved_games_exist != 0) {
        load_control = Add_Click_Area(0x6C, 0x96, 0xD3, 0xA1, magic_exe_empty_name, -1);
        help_regions[0].help_entry = 0x275;
        help_regions[0].x1 = 0x6C;
        help_regions[0].y1 = 0x94;
        help_regions[0].x2 = 0xD3;
        help_regions[0].y2 = 0xA2;
    } else {
        load_control = -1000;
        continue_row = 1;
    }
    if (continue_save_exists != 0) {
        continue_control = Add_Click_Area(0x6C, continue_row * 12 + 0x8A, 0xD3, continue_row * 12 + 0x95, magic_exe_empty_name, -1);
        help_regions[1].help_entry = 0x274;
        help_regions[1].x1 = 0x6C;
        help_regions[1].y1 = continue_row * 12 + 0x8A;
        help_regions[1].x2 = 0xD3;
        help_regions[1].y2 = continue_row * 12 + 0x95;
    } else {
        continue_control = -1000;
    }
    new_game_control = Add_Click_Area(0x6C, 0xA2, 0xD3, 0xAD, magic_exe_empty_name, -1);
    help_regions[2].help_entry = 0x276;
    help_regions[2].x1 = 0x6C;
    help_regions[2].y1 = 0xA2;
    help_regions[2].x2 = 0xD3;
    help_regions[2].y2 = 0xAD;
    hall_of_fame_control = Add_Click_Area(0x6C, 0xAE, 0xD3, 0xB9, magic_exe_empty_name, -1);
    help_regions[3].help_entry = 0x31E;
    help_regions[3].x1 = 0x6C;
    help_regions[3].y1 = 0xAE;
    help_regions[3].x2 = 0xD3;
    help_regions[3].y2 = 0xB9;
    quit_control = Add_Click_Area(0x6C, 0xBA, 0xD3, 0xC7, magic_exe_empty_name, -1);
    help_regions[4].help_entry = 0x277;
    help_regions[4].x1 = 0x6C;
    help_regions[4].y1 = 0xBA;
    help_regions[4].x2 = 0xD3;
    help_regions[4].y2 = 0xC7;
    if (continue_save_exists != 0)
        continue_hotkey = Add_Hotkey("C", -1);
    else
        continue_hotkey = -1000;
    if (saved_games_exist != 0)
        load_hotkey = Add_Hotkey("L", -1);
    else
        load_hotkey = -1000;
    new_game_hotkey = Add_Hotkey("N", -1);
    hall_of_fame_hotkey = Add_Hotkey("H", -1);
    quit_hotkey = Add_Hotkey("Q", -1);
    escape_hotkey = Add_Hotkey("\x1b", -1);
    Set_Mouse_Regions(1, main_menu_mouse_region);
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
    Move_Pointer_To_Control(new_game_control);
    Reset_Picture_Frame(main_menu_animation);
    menu_selection = -1;
    Set_Redraw_Routine(Draw_Main_Menu, 2);
    Set_Help_Regions(help_regions, 5);
    Set_Input_Delay(4);
    while (done == 0) {
        Mark_Time();
        input = Get_Input();
        if (input != 0)
            done = 1;
        if (input == continue_hotkey || input == continue_control) {
            done = 1;
            menu_selection = 0;
        }
        if (input == load_hotkey || input == load_control) {
            done = 1;
            menu_selection = 1;
        }
        if (input == new_game_hotkey || input == new_game_control) {
            done = 1;
            menu_selection = 2;
        }
        if (input == quit_hotkey || input == quit_control || input == escape_hotkey) {
            done = 1;
            menu_selection = 3;
        }
        if (input == hall_of_fame_hotkey || input == hall_of_fame_control) {
            done = 1;
            menu_selection = 4;
        }
        if (menu_selection == -1)
            done = 0;
        if (done == 0) {
            Draw_Main_Menu();
            Draw_Controls_And_Flip();
            if (fade_in_pending != 0 && faded_in == 0) {
                Fade_In_4_Steps();
                Copy_Shown_Page_To_Back_Page();
                faded_in = 1;
                fade_in_pending = 0;
            }
            Wait_Ticks_After_Mark(2);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    return menu_selection;
}

/*
 * Draws one frame of the main menu: the animated title, the background, the credits once faded in,
 * and the Continue, Load, New Game, Hall of Fame and Quit buttons, the hovered one lit (frame 0).
 */
void far Draw_Main_Menu(void)
{
    register int x = 0x7B;
    register int y = 0x8D;
    int hovered;
    int continue_row; /* 1 when Continue takes the place of a missing Load */
    int i;
    int frame;

    hovered = Get_Hovered_Control();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    /* an animation frame draws over the ones before it, so redraw them all up to the current one */
    frame = Get_Picture_Frame(main_menu_animation);
    Set_Picture_Frame(main_menu_animation, 0);
    for (i = 0; i <= frame; i++)
        Draw_Picture(0, 0, main_menu_animation);
    Draw_Picture(0, 0x29, main_menu_background);
    if (fade_in_pending == 0)
        Draw_Credits_Frame();
    continue_row = 0;
    if (saved_games_exist != 0) {
        if (hovered == load_control)
            Reset_Picture_Frame(load_button);
        else
            Set_Picture_Frame(load_button, 1);
        Draw_Picture(x, y + 12, load_button);
    } else {
        continue_row = 1;
    }
    if (continue_save_exists != 0) {
        if (hovered == continue_control)
            Reset_Picture_Frame(continue_button);
        else
            Set_Picture_Frame(continue_button, 1);
        Draw_Picture(x, y + continue_row * 12, continue_button);
    }
    if (hovered == new_game_control)
        Reset_Picture_Frame(new_game_button);
    else
        Set_Picture_Frame(new_game_button, 1);
    Draw_Picture(x, y + 24, new_game_button);
    if (hovered == hall_of_fame_control)
        Reset_Picture_Frame(hall_of_fame_button);
    else
        Set_Picture_Frame(hall_of_fame_button, 1);
    Draw_Picture(x, y + 36, hall_of_fame_button);
    if (hovered == quit_control)
        Reset_Picture_Frame(quit_button);
    else
        Set_Picture_Frame(quit_button, 1);
    Draw_Picture(x, y + 48, quit_button);
    main_menu_frame = (main_menu_frame + 1) % 20;
}

/* Loads the movement costs of each of the 770 terrain pictures a square can show (TERRSTAT
   entry 0, 6 bytes each) into terrain_move_costs. */
void far Load_Terrain_Move_Costs(void)
{
    terrain_move_costs = (struct Terrain_Move_Cost far *)Segment_To_Far_Pointer(Load_LBX_Records("TERRSTAT", 0, 0, 0x302, 6));
}

/* Loads the 215 spell records (36 bytes each) of SPELLDAT.LBX entry 0 into spell_data. */
void far Load_Spell_Data(void)
{
    spell_data = (struct Spell_Data far *)Segment_To_Far_Pointer(Load_LBX_Records("SPELLDAT", 0, 0, 215, 36));
}

/* Sets the main menu's help from HLPENTRY.LBX entry 25: 4 regions, most likely an older menu's Continue,
   Load, New Game and Quit, without Hall of Fame. Nothing calls it; Run_Main_Menu builds its five regions itself. */
void far Unused_Set_Main_Menu_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", 25, (char *)help_regions, 0, 4, 10);
    Set_Help_Regions(help_regions, 4);
}

