/*
 * MAGIC.EXE's start and main menu: reading CONFIG.MOM and the settings, starting the drivers, loading
 * the menu's pictures and the wizard portraits, and running the menu until the player quits.
 */
#include "TYPES.H"
unsigned (far *square_terrain)[MAP_HEIGHT][MAP_WIDTH];         /* [plane][y][x]: terrain picture, taken mod 762 */
char far *walking_block_exits;
char far *sailing_block_exits;
unsigned char (far *square_landmass)[MAP_HEIGHT][MAP_WIDTH];    /* [plane][y][x]: landmass number, 0 for none */
struct Magic_Node far *magic_nodes;
struct Fortress_Site far *wizard_fortresses;
struct Tower_Site far *tower_sites;
struct Lair_Site far *lair_sites;
struct City_Data far *city_list;
/* low nibble: the terrain special; high bits: flags */
unsigned char (far *square_terrain_specials)[MAP_HEIGHT][MAP_WIDTH];
char (far *square_flags)[MAP_HEIGHT][MAP_WIDTH];             /* low 3 bits: volcano owner + 1; 8 road, 0x10
                                                                enchanted road, 0x20 corruption */
char (far *square_explored)[MAP_HEIGHT][MAP_WIDTH];             /* 0 unexplored, 15 explored, 1-14 partly
                                                                   explored edges */
char (far *square_movement_costs)[6][MAP_HEIGHT][MAP_WIDTH];          /* [plane][movement type][y][x] */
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
char unused_magic_exe_config_rest[18];    /* CONFIG.MOM's last 4 of its 18 bytes, read but never used, then
                                             the space of WIZARDS.EXE's unused_BD80 through human_player */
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
char unused_neutral_record_rest[538];    /* wizard_records[5] at 0x4A to 0x264, where
                                            ai_target_landmass_arcanus_buf begins; only saved and loaded */
int unused_neutral_rampaging_counter;    /* wizard_records[5] at 0x48: WIZARDS.EXE's
                                            rampaging_monsters_counter; cleared for a new game */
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
int *ai_landmass_plan_countdown; /* per player, turns until the landmass plans are rebuilt; 0 when a target
                                    is threatened */
int *ai_new_landmass_arcanus; /* per player, square_landmass index of the free landmass to settle; 0 none */
int *unused_ai_new_landmass_myrror; /* per player, square_landmass index of the free landmass to settle; 0 none */
int *ai_target_landmass_arcanus; /* per player, square_landmass index of the landmass to attack; 0 none */
int *unused_ai_target_landmass_myrror; /* per player, square_landmass index of the landmass to attack; 0 none */
char unused_ai_planning_space[374]; /* the space of WIZARDS.EXE's ai_outpost_landmasses through
                                       ai_city_own_value; never used here */
struct Terrain_Move_Cost far *terrain_move_costs;
int music_buf;
char far *square_visible_myrror; /* one bit per square, y * 60 + x: in sight of the human player */
char far *square_visible_arcanus; /* one bit per square, y * 60 + x: in sight of the human player */
char unused_combat_tile_pictures[110]; /* unused here: the space of WIZARDS.EXE's combat_tile_pictures */
int notice_realm_pictures[32];
int research_spell_book_page; /* the four-per-page book's first research page; its browser leaves its last page here */
int casting_spell_book_page; /* page the overland spell book opens at when the spell being cast is on no
                                page; the page it was left at */
int combat_spell_book_page;
char unused_spell_book_alchemy_space[66]; /* the space of WIZARDS.EXE's unused_944E through
                                             alchemy_ok_button_picture (spell book, magic screen and alchemy
                                             pictures); never used here */
int new_game_ok_button;
char unused_screen_pictures_space[438]; /* the space of WIZARDS.EXE's unused_9490's last 2 bytes through
                                           unused_9646 (city, panel, army, hero item and magic screen
                                           pictures, cur_city); never used here */
int unit_picture_buf; /* a unit's picture copied and recoloured to its owner's banner */
char unused_main_screen_picture_space[834]; /* the space of WIZARDS.EXE's unused_964A through unused_998A
                                               (map view, unit view and main screen pictures); never used
                                               here */
int work_picture_buf;
int screen_space;
int cur_screen; /* a SCREEN_ constant */
char unused_magic_exe_transition_zoom[6]; /* unused here: the space of WIZARDS.EXE's transition_zoom_steps,
                                             transition_zoom_y and transition_zoom_x */
struct Random_Events far *random_events;
char unused_magic_exe_cur_group_units[38]; /* unused here: the space of WIZARDS.EXE's num_cur_group_units
                                              and cur_group_units */
char unused_num_deserted_outposts; /* the MAGIC.EXE copies of the end of turn summary's lists follow; only
                                      their counts are used */
char unused_deserted_outpost_names[280];
char unused_num_grown_outposts;
char unused_magic_exe_grown_outposts[102]; /* grown_outposts' 20 bytes, then the space of
                                              num_production_reports, a pad byte and production_reports */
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
char unused_magic_exe_banner_colors[68] =
    "ijklmIJKLMyz{|}\311\245\313\246-\240\241\242\262\26401234b\330{+\2632\311\000\245\000\313\000y"
    /* banner_colors' 35 bytes, neutral_banner_color, unused_00CE's 16 words */
    "\000z\000{\000\015\000\016\000\017\000I\000J\000K\000i\000j\000k\000\000";
char *unused_magic_exe_city_size_names[13] = {"Outpost", "Hamlet", "Village", "Town", "City", "Capital",
    "Summoning Circle", "Earth Gate", "Stream Of Life", "Astral Gate", "Fortress", "Dark Rituals",
    "Altar of Battle"}; /* the city sizes, then the city features 6-12 */
char unused_M0108[44] = {-116, 0, 0, 0, -126, 0, 5, 0, 120, 0, 10, 0, 110, 0, 15, 0, 100, 0, 20, 0, 90, 0,
    25, 0, 80, 0, 30, 0, 70, 0, 35, 0, 60, 0, 40, 0, 50, 0, 45, 0, 40, 0, 50, 0};
char *unused_city_spell_names[26] = {"Wall of Fire", "Chaos Rift", "Dark Rituals", "Evil Presence",
    "Cursed Lands", "Pestilence", "Cloud of Shadow", "Famine", "Flying", "Nature Ward", "Sorcery Ward",
    "Chaos Ward", "Life Ward", "Death Ward", "Nature's Eye", "Earth Gate", "Stream of Life", "Gaia's Blessing",
    "Inspirations", "Prosperity", "Astral Gate", "Heavenly Light", "Consecration", "Wall of Darkness",
    "Altar of Battle", "Nightshade"};
/* words: unit_enchantment_upkeep's 32, city_spell_upkeep's 26, then enchantment_upkeep's first 24 */
char unused_unit_spell_upkeep[164] = {2, 0, 2, 0, 0, 0, 1, 0, 1, 0, 3, 0, 10, 0, 1, 0, 1, 0, 1, 0, 5, 0, 1,
    0, 5, 0, 1, 0, 1, 0, 10, 0, 10, 0, 3, 0, 1, 0, 5, 0, 2, 0, 1, 0, 2, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 5,
    0, 2, 0, 2, 0, 5, 0, 2, 0, 10, 0, 0, 0, 4, 0, 2, 0, 5, 0, 3, 0, 5, 0, 25, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5,
    0, 1, 0, 5, 0, 8, 0, 3, 0, 2, 0, 2, 0, 5, 0, 2, 0, 8, 0, 5, 0, 5, 0, 0, 0, 15, 0, 10, 0, 40, 0, 5, 0, 5,
    0, 50, 0, -56, 0, 7, 0, 10, 0, 10, 0, 40, 0, 15, 0, 20, 0, 10, 0, 40, 0, 10, 0, 10, 0, 10, 0, 3, 0, 10,
    0, 5, 0, 10, 0, 3, 0, 3, 0};
/* Changed in CP 1.60 (M001FEAT): Phantom Warriors, Air and Earth Elementals, Werewolves, Demons and
   Guardian Spirits cost more to stock lairs with, Giant Spiders, Cockatrices, Night Stalkers and
   Phantom Beasts less. */
struct Unit_Type magic_exe_unit_types[198] = {
    {"Dwarf", 5, 0, RANGED_NONE, 0, 0, 4, 10, 4, 100, 2, RACE_DWARVEN, 10, 0, 0, 10, 1, 0, 1, 0, 0,
     ABILITY_WALKING | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Barbarian", 5, 3, RANGED_THROWN, 0, 0, 3, 6, 4, 100, 2, RACE_BARBARIAN, 17, 0, 1, 9, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Sage", 1, 6, RANGED_ILLUSION, 0, 0, 4, 6, 4, 100, 2, RACE_HIGH_MEN, 28, 3, 2, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Dervish", 4, 4, RANGED_BOW, 8, 0, 4, 6, 4, 100, 2, RACE_HIGH_MEN, 2, 1, 3, 6, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Beastmaster", 5, 0, RANGED_NONE, 0, 0, 4, 6, 4, 100, 2, RACE_BEASTMEN, 18, 0, 4, 7, 3, 0, 1, 0, 0,
     ABILITY_WALKING | ABILITY_FORESTER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Bard", 4, 0, RANGED_NONE, 0, 0, 5, 6, 4, 100, 2, RACE_HIGH_MEN, 22, 0, 5, 6, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Orc Warrior", 6, 3, RANGED_THROWN, 0, 0, 4, 6, 4, 100, 2, RACE_ORC, 6, 0, 6, 8, 1, 0, 1, 0, 0,
     ABILITY_WALKING | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Healer", 3, 6, RANGED_HOLY, 0, 0, 5, 7, 4, 100, 2, RACE_HIGH_MEN, 30, 0, 7, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, ABILITY_HEALER, 0, 0, 0},
    {"Huntress", 5, 4, RANGED_BOW, 8, 0, 3, 6, 4, 100, 2, RACE_HIGH_MEN, 31, 1, 8, 7, 1, 0, 1, 0, 0,
     ABILITY_FORESTER | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Thief", 5, 0, RANGED_NONE, 0, 0, 5, 6, 4, 100, 2, RACE_HIGH_MEN, 32, 0, 9, 7, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Druid", 1, 8, RANGED_NATURE, 0, 0, 5, 6, 4, 150, 3, RACE_HIGH_MEN, 12, 3, 10, 5, 3, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, ABILITY_PURIFY, 0, 0, 0},
    {"War Monk", 6, 0, RANGED_NONE, 0, 0, 5, 6, 4, 150, 3, RACE_HIGH_MEN, 20, 0, 11, 6, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Warrior Mage", 4, 4, RANGED_FIREBALL, 0, 0, 4, 6, 4, 150, 3, RACE_HIGH_MEN, 26, 2, 12, 7, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Magician", 1, 8, RANGED_FIREBALL, 0, 0, 5, 10, 4, 150, 3, RACE_HIGH_MEN, 15, 3, 13, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, 0, 0, 0},
    {"Assassin", 3, 0, RANGED_NONE, 0, 0, 5, 6, 4, 150, 3, RACE_HIGH_MEN, 33, 0, 14, 6, 1, 0, 1, 0, 5,
     ABILITY_WALKING, 0, 0, 0, 0, 0, ABILITY_POISON, 0, 0},
    {"Wind Mage", 1, 6, RANGED_ICE_BOLT, 0, 0, 5, 6, 4, 200, 4, RACE_HIGH_MEN, 19, 3, 15, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MISSILES_IMMUNITY, 0, 0, ABILITY_WIND_WALKING, 0, 0, 0},
    {"Ranger", 6, 5, RANGED_BOW, 8, 0, 5, 6, 4, 200, 4, RACE_HIGH_MEN, 25, 1, 16, 8, 2, 0, 1, 0, 0,
     ABILITY_WALKING | ABILITY_FORESTER | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Draconian", 7, 5, RANGED_FIRE_BREATH, 0, 0, 5, 6, 6, 200, 4, RACE_DRACONIAN, 1, 0, 17, 8, 1, 0, 1, 0, 0,
     ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0, 0, 0},
    {"Witch", 1, 8, RANGED_FIREBALL, 0, 0, 5, 6, 4, 200, 4, RACE_HIGH_MEN, 3, 3, 18, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, 0, 0, 0},
    {"Golden One", 6, 6, RANGED_FIREBALL, 0, 0, 6, 6, 4, 200, 4, RACE_HIGH_MEN, 34, 0, 19, 6, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Ninja", 6, 0, RANGED_NONE, 0, 0, 5, 6, 4, 300, 6, RACE_HIGH_MEN, 29, 0, 20, 7, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, ABILITY_INVISIBILITY, 0, 0, 0},
    {"Rogue", 7, 0, RANGED_NONE, 0, 0, 5, 6, 4, 300, 6, RACE_HIGH_MEN, 8, 0, 21, 8, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Amazon", 7, 4, RANGED_THROWN, 0, 0, 4, 6, 4, 300, 6, RACE_HIGH_MEN, 13, 0, 22, 8, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Warlock", 1, 8, RANGED_LIGHTNING, 0, 0, 5, 10, 4, 300, 6, RACE_HIGH_MEN, 21, 3, 23, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, 0, 0, 0},
    {"Unknown", 5, 5, RANGED_FIREBALL, 0, 0, 4, 10, 4, 300, 6, RACE_HIGH_MEN, 5, 2, 24, 8, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Illusionist", 1, 5, RANGED_ILLUSION, 0, 0, 4, 6, 4, 500, 10, RACE_HIGH_MEN, 24, 3, 25, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, ABILITY_ILLUSION, 0, 0},
    {"Swordsman", 6, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 7, 0, 26, 10, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Priestess", 2, 8, RANGED_HOLY, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 23, 3, 27, 5, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Paladin", 9, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 14, 0, 28, 8, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MAGIC_IMMUNITY, 0, 0, ABILITY_HEALER,
     ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0, 0},
    {"Black Knight", 9, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 16, 0, 29, 10, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MAGIC_IMMUNITY, 0, 0, 0, ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0, 0},
    {"Elven Archer", 5, 8, RANGED_BOW, 8, 0, 6, 6, 4, 500, 10, RACE_HIGH_ELF, 27, 1, 30, 6, 1, 0, 1, 0, 0,
     ABILITY_WALKING | ABILITY_FORESTER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Knight", 8, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 9, 0, 31, 9, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Necromancer", 1, 7, RANGED_DEATH_BOLT, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 11, 3, 32, 5, 1, 0, 1, 0,
     0, ABILITY_WALKING, 0, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, ABILITY_LIFE_STEAL, 0, 0},
    {"Chaos Warrior", 8, 8, RANGED_LIGHTNING, 0, 0, 5, 9, 4, 500, 10, RACE_HIGH_MEN, 4, 2, 33, 8, 1, 0, 1, 0,
     0, ABILITY_WALKING, 0, 0, 0, 0, 0, ABILITY_ARMOR_PIERCING, 0, 0},
    {"Chosen", 12, 0, RANGED_NONE, 0, 0, 8, 12, 4, 600, 0, RACE_LIFE, 0, 0, 39, 12, 1, 0, 1, 0, 0,
     ABILITY_WALKING, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_MAGIC_IMMUNITY, 0, 0, 0, 0, 0, 0},
    {"Trireme", 6, 0, RANGED_NONE, 0, 0, 4, 4, 4, 60, 2, RACE_NONE, BUILDING_SHIP_WRIGHTS_GUILD, 0, 0, 10, 1,
     2, 1, 0, 0, ABILITY_SAILING, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Galley", 8, 2, RANGED_BOW, 8, 0, 4, 6, 6, 100, 2, RACE_NONE, BUILDING_SHIP_YARD, 0, 0, 20, 1, 5, 1, 0, 0,
     ABILITY_SAILING, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Catapult", 0, 10, RANGED_ROCK, 10, 0, 2, 4, 2, 100, 2, RACE_NONE, BUILDING_MECHANICIANS_GUILD, 0, 0, 10,
     1, 0, 1, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_WALL_CRUSHER | ABILITY_LONG_RANGE, 0, 0, 0},
    {"Warship", 10, 10, RANGED_ROCK, 99, 0, 5, 7, 8, 160, 2, RACE_NONE, BUILDING_MARITIME_GUILD,
     BUILDING_BARRACKS, 0, 30, 1, 3, 1, 0, 0, ABILITY_SAILING, 0, ABILITY_RACE_IN_NAME, 0, 0,
     ABILITY_LONG_RANGE, 0, 0, 0},
    {"Spearmen", 1, 1, RANGED_THROWN, 0, 0, 2, 5, 2, 15, 1, RACE_BARBARIAN, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 1, RANGED_THROWN, 0, 0, 2, 5, 2, 30, 1, RACE_BARBARIAN, BUILDING_SMITHY,
     BUILDING_BARRACKS, 0, 1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 5, 2, 30, 1, RACE_BARBARIAN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Cavalry", 4, 1, RANGED_THROWN, 0, 0, 2, 5, 4, 60, 1, RACE_BARBARIAN, BUILDING_STABLES, BUILDING_BARRACKS,
     0, 3, 1, 0, 4, 0, 0, ABILITY_WALKING, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, ABILITY_FIRST_STRIKE, 0, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 3, 7, 2, 50, 1, RACE_BARBARIAN, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0,
     0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 5, 2, 60, 2, RACE_BARBARIAN, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Berserkers", 7, 3, RANGED_THROWN, 0, 0, 3, 7, 2, 120, 2, RACE_BARBARIAN, BUILDING_ARMORERS_GUILD, 0, 0,
     3, 1, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 2, 0, RANGED_NONE, 0, 0, 2, 5, 2, 20, 1, RACE_BEASTMEN, 0, 0, 0, 2, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 4, 0, RANGED_NONE, 0, 0, 2, 5, 2, 40, 1, RACE_BEASTMEN, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 2, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 5, 0, RANGED_NONE, 0, 0, 3, 5, 2, 80, 2, RACE_BEASTMEN, BUILDING_ARMORY, 0, 0, 2, 1, 0, 6,
     0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Bowmen", 2, 1, RANGED_BOW, 8, 0, 1, 5, 2, 60, 2, RACE_BEASTMEN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     2, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Priests", 4, 4, RANGED_HOLY, 4, 0, 4, 8, 2, 150, 3, RACE_BEASTMEN, BUILDING_PARTHENON, 0, 0, 2, 1, 0, 4,
     0, 0, 0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Magicians", 2, 5, RANGED_FIREBALL, 4, 0, 3, 9, 2, 180, 4, RACE_BEASTMEN, BUILDING_WIZARDS_GUILD, 0, 0, 2,
     1, 0, 4, 0, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0, 0,
     0},
    {"Engineers", 2, 0, RANGED_NONE, 0, 0, 1, 5, 2, 60, 2, RACE_BEASTMEN, BUILDING_BUILDERS_HALL, 0, 0, 2, 1,
     0, 6, 1, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Settlers", 1, 0, RANGED_NONE, 0, 0, 1, 5, 2, 120, 4, RACE_BEASTMEN, 0, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Centaurs", 3, 2, RANGED_BOW, 6, 0, 3, 5, 4, 100, 2, RACE_BEASTMEN, BUILDING_STABLES, BUILDING_BARRACKS,
     0, 3, 1, 0, 4, 0, 0, ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Manticores", 5, 0, RANGED_NONE, 0, 0, 3, 6, 4, 160, 3, RACE_BEASTMEN, BUILDING_ANIMISTS_GUILD,
     BUILDING_BARRACKS, 0, 7, 2, 0, 2, 0, 6, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, 0,
     ABILITY_POISON, 0, 0},
    {"Minotaurs", 12, 0, RANGED_NONE, 0, 2, 4, 7, 2, 200, 4, RACE_BEASTMEN, BUILDING_ARMORERS_GUILD, 0, 0, 12,
     1, 0, 2, 0, 0, 0, 0, 0, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Spearmen", 1, 1, RANGED_DARK_ELF, 4, 0, 2, 7, 2, 25, 1, RACE_DARK_ELF, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 1, RANGED_DARK_ELF, 4, 0, 2, 7, 2, 50, 1, RACE_DARK_ELF, BUILDING_BARRACKS,
     BUILDING_SMITHY, 0, 1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 4, 1, RANGED_DARK_ELF, 4, 0, 3, 7, 2, 100, 2, RACE_DARK_ELF, BUILDING_ARMORY, 0, 0, 1, 1,
     0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Cavalry", 4, 1, RANGED_DARK_ELF, 4, 0, 2, 7, 4, 100, 2, RACE_DARK_ELF, BUILDING_BARRACKS,
     BUILDING_STABLES, 0, 3, 1, 0, 4, 0, 0, ABILITY_WALKING, 0, ABILITY_RACE_IN_NAME, 0, 0, 0,
     ABILITY_FIRST_STRIKE, 0, 0},
    {"Priests", 3, 6, RANGED_HOLY, 4, 0, 4, 10, 2, 200, 2, RACE_DARK_ELF, BUILDING_PARTHENON, 0, 0, 1, 1, 0, 4,
     0, 0, 0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 7, 2, 150, 3, RACE_DARK_ELF, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Nightblades", 4, 0, RANGED_NONE, 0, 0, 3, 7, 2, 120, 3, RACE_DARK_ELF, BUILDING_FIGHTERS_GUILD, 0, 0, 1,
     1, 0, 6, 0, 1, 0, 0, 0, 0, 0, ABILITY_INVISIBILITY, ABILITY_POISON, 0, 0},
    {"Warlocks", 1, 7, RANGED_FIREBALL, 4, 0, 4, 9, 2, 240, 4, RACE_DARK_ELF, BUILDING_WIZARDS_GUILD, 0, 0, 1,
     1, 0, 4, 0, 0, 0, 0, ABILITY_MISSILES_IMMUNITY, ABILITY_DOOM_BOLT_SPELL, 0, 0, 0, 0, 0},
    {"Nightmares", 8, 5, RANGED_DARK_ELF, 4, 0, 4, 8, 6, 160, 4, RACE_DARK_ELF, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 10, 2, 0, 2, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 1, RANGED_FIRE_BREATH, 0, 0, 3, 6, 4, 25, 1, RACE_DRACONIAN, 0, 0, 0, 1, 1, 0, 8, 0, 0,
     ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 1, RANGED_FIRE_BREATH, 0, 0, 3, 6, 4, 50, 1, RACE_DRACONIAN, BUILDING_BARRACKS,
     BUILDING_SMITHY, 0, 1, 1, 0, 6, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME,
     0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 4, 1, RANGED_FIRE_BREATH, 0, 0, 4, 6, 4, 100, 2, RACE_DRACONIAN, BUILDING_ARMORY, 0, 0, 1,
     1, 0, 6, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 2, 6, 4, 45, 2, RACE_DRACONIAN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 4, 8, 4, 75, 2, RACE_DRACONIAN, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0,
     0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0,
     ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 4, 10, 4, 180, 3, RACE_DRACONIAN, BUILDING_WIZARDS_GUILD, 0, 0,
     1, 1, 0, 4, 0, 0, ABILITY_FLYING, 0,
     ABILITY_MISSILES_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0,
     0, 0, 0},
    {"Engineers", 1, 1, RANGED_FIRE_BREATH, 0, 0, 2, 6, 4, 100, 2, RACE_DRACONIAN, BUILDING_ANIMISTS_GUILD,
     BUILDING_MECHANICIANS_GUILD, 0, 1, 1, 0, 6, 1, 0, ABILITY_FLYING, 0,
     ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 2, 6, 2, 150, 3, RACE_DRACONIAN, 0, 0, 0, 10, 1, 0, 1, 0, 0,
     ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0,
     0},
    {"Doom Drakes", 8, 6, RANGED_FIRE_BREATH, 0, 0, 3, 9, 6, 160, 3, RACE_DRACONIAN, BUILDING_STABLES,
     BUILDING_BARRACKS, 0, 10, 2, 0, 2, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0, 0, 0},
    {"Air Ship", 5, 10, RANGED_ROCK, 10, 0, 5, 8, 8, 200, 4, RACE_DRACONIAN, BUILDING_SHIP_YARD, 0, 0, 20, 2,
     0, 1, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 8, 2, 50, 2, RACE_DWARVEN, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     3, 1, 0, 6, 0, 0, ABILITY_MOUNTAINEER, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 3, 8, 2, 100, 2, RACE_DWARVEN, BUILDING_ARMORY, 0, 0, 3, 1, 0, 6,
     0, 0, ABILITY_MOUNTAINEER, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 8, 2, 40, 2, RACE_DWARVEN, BUILDING_BUILDERS_HALL, 0, 0, 3, 1, 0,
     6, 2, 0, ABILITY_MOUNTAINEER, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Hammerhands", 8, 0, RANGED_NONE, 0, 0, 4, 9, 2, 160, 4, RACE_DWARVEN, BUILDING_FIGHTERS_GUILD, 0, 0, 4,
     1, 0, 6, 0, 0, ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Steam Cannon", 0, 12, RANGED_ROCK, 10, 0, 2, 9, 2, 180, 4, RACE_DWARVEN, BUILDING_MINERS_GUILD,
     BUILDING_BARRACKS, 0, 12, 1, 0, 1, 0, 0, ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Golem", 12, 0, RANGED_NONE, 0, 0, 8, 15, 2, 200, 4, RACE_DWARVEN, BUILDING_ARMORERS_GUILD, 0, 0, 20, 1,
     0, 1, 0, 0, 0, 0, ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0, 0, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 8, 2, 150, 2, RACE_DWARVEN, 0, 0, 0, 30, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Spearmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_GNOLL, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 5, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_GNOLL, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 6, 0, RANGED_NONE, 0, 0, 3, 4, 2, 40, 1, RACE_GNOLL, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6, 0,
     0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_NEGATE_FIRST_STRIKE, 0, 0, 0},
    {"Bowmen", 3, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_GNOLL, BUILDING_SAWMILL, BUILDING_BARRACKS, 0, 1,
     1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Settlers", 2, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_GNOLL, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Wolf Riders", 7, 0, RANGED_NONE, 0, 0, 3, 4, 6, 100, 2, RACE_GNOLL, BUILDING_STABLES, BUILDING_BARRACKS,
     0, 5, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 6, 2, 15, 1, RACE_HALFLING, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 2, 0, RANGED_NONE, 0, 0, 2, 6, 2, 30, 1, RACE_HALFLING, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 1, 1, 0, 8, 0, 0, 0, 0, ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 6, 2, 45, 1, RACE_HALFLING, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, 0, 0, ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Shaman", 1, 2, RANGED_HOLY, 4, 0, 3, 8, 2, 75, 1, RACE_HALFLING, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0, 0,
     0, 0, ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 6, 2, 90, 1, RACE_HALFLING, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Slingers", 1, 2, RANGED_SLING, 6, 0, 2, 6, 2, 100, 1, RACE_HALFLING, BUILDING_ARMORY, 0, 0, 1, 1, 0, 8,
     0, 0, 0, 0, ABILITY_LUCKY, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 1, 2, 6, 2, 15, 1, RACE_HIGH_ELF, 0, 0, 0, 1, 1, 0, 8, 0, 0,
     ABILITY_FORESTER, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 1, 2, 6, 2, 30, 1, RACE_HIGH_ELF, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 1, 1, 0, 6, 0, 0, ABILITY_FORESTER, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 1, 3, 6, 2, 60, 1, RACE_HIGH_ELF, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6,
     0, 0, ABILITY_FORESTER, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Cavalry", 4, 0, RANGED_NONE, 0, 1, 2, 6, 4, 60, 1, RACE_HIGH_ELF, BUILDING_BARRACKS, BUILDING_STABLES, 1,
     3, 1, 0, 4, 0, 0, ABILITY_WALKING | ABILITY_FORESTER, 0, ABILITY_RACE_IN_NAME, 0, 0, 0,
     ABILITY_FIRST_STRIKE, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 1, 3, 10, 4, 180, 2, RACE_HIGH_ELF, BUILDING_WIZARDS_GUILD, 0, 0,
     1, 1, 0, 4, 0, 0, ABILITY_FORESTER, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME,
     ABILITY_FIREBALL_SPELL, 0, 0, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 1, 1, 6, 2, 90, 2, RACE_HIGH_ELF, 0, 0, 0, 10, 1, 0, 1, 0, 0,
     ABILITY_FORESTER, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Longbowmen", 1, 3, RANGED_BOW, 8, 1, 2, 6, 2, 80, 2, RACE_HIGH_ELF, BUILDING_SAWMILL, BUILDING_BARRACKS,
     0, 1, 1, 0, 6, 0, 0, ABILITY_FORESTER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Elven Lords", 5, 0, RANGED_NONE, 0, 2, 4, 9, 4, 160, 3, RACE_HIGH_ELF, BUILDING_ARMORERS_GUILD, 0, 0, 3,
     1, 0, 4, 0, 0, ABILITY_WALKING | ABILITY_FORESTER, 0, 0, 0, 0, 0,
     ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0, 0},
    {"Pegasai", 5, 3, RANGED_BOW, 8, 1, 4, 8, 6, 160, 3, RACE_HIGH_ELF, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 5, 2, 0, 2, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_HIGH_MEN, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_HIGH_MEN, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_HIGH_MEN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Cavalry", 4, 0, RANGED_NONE, 0, 0, 2, 4, 4, 40, 1, RACE_HIGH_MEN, BUILDING_BARRACKS, BUILDING_STABLES, 0,
     3, 1, 0, 4, 0, 0, ABILITY_WALKING, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, ABILITY_FIRST_STRIKE, 0, 0},
    {"Priests", 3, 4, RANGED_HOLY, 4, 0, 4, 7, 2, 100, 1, RACE_HIGH_MEN, BUILDING_PARTHENON, 0, 0, 1, 1, 0, 4,
     0, 0, 0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 3, 8, 2, 120, 2, RACE_HIGH_MEN, BUILDING_WIZARDS_GUILD, 0, 0, 1,
     1, 0, 6, 0, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0, 0,
     0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 4, 2, 40, 1, RACE_HIGH_MEN, BUILDING_BUILDERS_HALL, 0, 0, 1, 1,
     0, 6, 1, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_HIGH_MEN, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Pikemen", 5, 0, RANGED_NONE, 0, 0, 3, 5, 2, 80, 1, RACE_HIGH_MEN, BUILDING_FIGHTERS_GUILD, 0, 0, 1, 1, 0,
     8, 0, 0, 0, 0, 0, 0, 0, ABILITY_NEGATE_FIRST_STRIKE, ABILITY_ARMOR_PIERCING, 0, 0},
    {"Paladins", 6, 0, RANGED_NONE, 0, 0, 5, 8, 4, 200, 3, RACE_HIGH_MEN, BUILDING_CATHEDRAL,
     BUILDING_ARMORERS_GUILD, 0, 4, 1, 0, 4, 0, 1, ABILITY_WALKING, 0, ABILITY_MAGIC_IMMUNITY,
     ABILITY_HOLY_BONUS, 0, 0, ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 4, 5, 2, 20, 1, RACE_KLACKON, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 4, 5, 2, 40, 1, RACE_KLACKON, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 5, 5, 2, 80, 1, RACE_KLACKON, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6,
     0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 5, 2, 80, 1, RACE_KLACKON, BUILDING_BUILDERS_HALL, 0, 0, 1, 1, 0,
     6, 1, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 5, 2, 120, 2, RACE_KLACKON, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Stag Beetle", 15, 5, RANGED_FIRE_BREATH, 0, 0, 7, 6, 4, 160, 2, RACE_KLACKON, BUILDING_STABLES,
     BUILDING_ARMORERS_GUILD, 0, 20, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 3, 4, 2, 10, 1, RACE_LIZARDMAN, 0, 0, 0, 2, 1, 0, 8, 0, 0,
     ABILITY_SWIMMING, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 3, 4, 2, 20, 1, RACE_LIZARDMAN, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 2, 1, 0, 6, 0, 0, ABILITY_SWIMMING, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 4, 4, 2, 40, 1, RACE_LIZARDMAN, BUILDING_ARMORY, 0, 0, 2, 1, 0, 6,
     0, 0, ABILITY_SWIMMING, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_NEGATE_FIRST_STRIKE, 0, 0, 0},
    {"Javelineers", 4, 3, RANGED_BOW, 6, 0, 4, 5, 2, 80, 2, RACE_LIZARDMAN, BUILDING_FIGHTERS_GUILD, 0, 0, 2,
     1, 0, 6, 0, 0, ABILITY_SWIMMING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 3, 6, 2, 60, 2, RACE_LIZARDMAN, BUILDING_SHRINE, 0, 0, 2, 1, 0, 4, 0,
     0, ABILITY_SWIMMING, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 2, 4, 2, 120, 2, RACE_LIZARDMAN, 0, 0, 0, 20, 1, 0, 1, 0, 0,
     ABILITY_SWIMMING, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Dragon Turtle", 10, 5, RANGED_FIRE_BREATH, 0, 0, 8, 8, 4, 100, 1, RACE_LIZARDMAN, BUILDING_STABLES,
     BUILDING_ARMORERS_GUILD, 0, 15, 1, 0, 1, 0, 0, ABILITY_SWIMMING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_NOMAD, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_NOMAD, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     1, 1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_NOMAD, BUILDING_SAWMILL, BUILDING_BARRACKS, 0, 1,
     1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Priests", 3, 4, RANGED_HOLY, 4, 0, 4, 7, 2, 100, 1, RACE_NOMAD, BUILDING_PARTHENON, 0, 0, 1, 1, 0, 4, 0,
     0, 0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 3, 8, 2, 120, 2, RACE_NOMAD, BUILDING_WIZARDS_GUILD, 0, 0, 1, 1,
     0, 4, 0, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0, 0,
     0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_NOMAD, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Horsebowmen", 4, 2, RANGED_BOW, 8, 0, 2, 4, 4, 60, 1, RACE_NOMAD, BUILDING_STABLES, BUILDING_BARRACKS, 0,
     3, 1, 0, 4, 0, 0, ABILITY_WALKING, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Pikemen", 5, 0, RANGED_NONE, 0, 0, 3, 5, 2, 80, 3, RACE_NOMAD, BUILDING_FIGHTERS_GUILD, 0, 0, 1, 1, 0, 8,
     0, 0, 0, 0, 0, 0, 0, ABILITY_NEGATE_FIRST_STRIKE, ABILITY_ARMOR_PIERCING, 0, 0},
    {"Rangers", 4, 3, RANGED_BOW, 8, 0, 4, 6, 4, 120, 2, RACE_NOMAD, BUILDING_ANIMISTS_GUILD,
     BUILDING_BARRACKS, 0, 2, 1, 0, 4, 0, 0, ABILITY_FORESTER | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Griffins", 9, 0, RANGED_NONE, 0, 0, 5, 7, 4, 200, 2, RACE_NOMAD, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 10, 1, 0, 2, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, 0,
     ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_ORC, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_ORC, BUILDING_BARRACKS, BUILDING_SMITHY, 0, 1,
     1, 0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD, 0, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 3, 4, 2, 40, 1, RACE_ORC, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6, 0, 0,
     0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_ORC, BUILDING_SAWMILL, BUILDING_BARRACKS, 0, 1, 1,
     0, 6, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Cavalry", 4, 0, RANGED_NONE, 0, 0, 2, 4, 4, 40, 1, RACE_ORC, BUILDING_BARRACKS, BUILDING_STABLES, 1, 3,
     1, 0, 4, 0, 0, ABILITY_WALKING, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0, 0, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 3, 6, 2, 60, 1, RACE_ORC, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0, 0, 0,
     0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 3, 8, 2, 120, 2, RACE_ORC, BUILDING_WIZARDS_GUILD, 0, 0, 1, 1,
     0, 4, 0, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0, 0,
     0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 4, 2, 40, 1, RACE_ORC, BUILDING_BUILDERS_HALL, 0, 0, 1, 1, 0, 6,
     1, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_ORC, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST, 0, 0, 0},
    {"Wyvern Riders", 5, 0, RANGED_NONE, 0, 0, 5, 7, 6, 200, 2, RACE_ORC, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 10, 1, 0, 2, 0, 6, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, 0,
     ABILITY_POISON, 0, 0},
    {"Spearmen", 3, 0, RANGED_NONE, 0, 0, 2, 7, 2, 30, 2, RACE_TROLL, 0, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_REGENERATION, 0, 0, 0},
    {"Swordsmen", 5, 0, RANGED_NONE, 0, 0, 2, 7, 2, 60, 3, RACE_TROLL, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     4, 1, 0, 4, 0, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_LARGE_SHIELD | ABILITY_REGENERATION, 0, 0, 0},
    {"Halberdiers", 6, 0, RANGED_NONE, 0, 0, 3, 7, 2, 120, 3, RACE_TROLL, BUILDING_ARMORY, 0, 0, 4, 1, 0, 4, 0,
     0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_REGENERATION | ABILITY_NEGATE_FIRST_STRIKE, 0, 0, 0},
    {"Shaman", 4, 2, RANGED_HOLY, 4, 0, 3, 8, 2, 180, 2, RACE_TROLL, BUILDING_SHRINE, 0, 0, 4, 1, 0, 4, 0, 0,
     0, 0, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_HEALER | ABILITY_REGENERATION | ABILITY_PURIFY, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 7, 2, 180, 2, RACE_TROLL, 0, 0, 0, 40, 1, 0, 1, 0, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, ABILITY_CREATE_OUTPOST | ABILITY_REGENERATION, 0, 0, 0},
    {"War Trolls", 8, 0, RANGED_NONE, 0, 0, 4, 8, 4, 160, 3, RACE_TROLL, BUILDING_FIGHTERS_GUILD, 0, 0, 5, 1,
     0, 4, 0, 0, 0, 0, 0, 0, 0, ABILITY_REGENERATION, 0, 0, 0},
    {"War Mammoths", 10, 0, RANGED_NONE, 0, 0, 6, 9, 4, 240, 4, RACE_TROLL, BUILDING_STABLES,
     BUILDING_ARMORERS_GUILD, 0, 12, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, ABILITY_WALL_CRUSHER, ABILITY_FIRST_STRIKE,
     0, 0},
    {"Magic Spirit", 5, 0, RANGED_NONE, 0, 0, 4, 8, 2, 30, 1, RACE_ARCANE, BUILDING_ARMORERS_GUILD, 0, 0, 10,
     1, 0, 1, 0, 0, 0, 0, 0, 0, 0, ABILITY_FANTASTIC | ABILITY_MELD_WITH_NODE | ABILITY_NON_CORPOREAL, 0, 0,
     0},
    {"Hell Hounds", 3, 3, RANGED_FIRE_BREATH, 0, 1, 2, 6, 4, 40, 1, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0,
     4, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Gargoyles", 4, 0, RANGED_NONE, 0, 1, 8, 7, 4, 200, 5, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 4, 1, 0,
     4, 0, 0, ABILITY_FLYING, 0, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0, ABILITY_FANTASTIC,
     0, 0, 0},
    {"Fire Giant", 10, 10, RANGED_ROCK, 2, 1, 5, 7, 4, 150, 3, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 15,
     1, 0, 1, 0, 0, ABILITY_MOUNTAINEER, 0, ABILITY_FIRE_IMMUNITY, 0, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Fire Elemental", 12, 0, RANGED_NONE, 0, 0, 4, 6, 2, 100, 4, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0,
     10, 1, 0, 1, 0, 0, 0, 0, ABILITY_FIRE_IMMUNITY | ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0,
     ABILITY_FANTASTIC, 0, 0, 0},
    {"Chaos Spawn", 1, 4, RANGED_DOOM_GAZE, 0, 0, 6, 10, 2, 400, 12, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0,
     15, 1, 0, 1, 0, 4, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, ABILITY_CAUSE_FEAR_SPELL, 0,
     ABILITY_FANTASTIC, ABILITY_POISON, 0, 0},
    {"Chimera", 7, 4, RANGED_FIRE_BREATH, 0, 1, 5, 8, 4, 350, 10, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 8,
     1, 0, 4, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Doom Bat", 10, 0, RANGED_NONE, 0, 1, 5, 9, 8, 300, 8, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 20, 1,
     0, 1, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, ABILITY_IMMOLATION, 0, ABILITY_FANTASTIC, 0, 0,
     0},
    {"Efreet", 9, 9, RANGED_FIREBALL, 0, 2, 7, 10, 6, 550, 15, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 12,
     1, 0, 1, 0, 0, ABILITY_FLYING, 0, ABILITY_FIRE_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_CASTER_20, 0,
     0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Hydra", 6, 5, RANGED_FIRE_BREATH, 0, 1, 4, 11, 2, 650, 14, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 10,
     1, 0, 9, 0, 0, 0, 0, 0, 0, 0, ABILITY_FANTASTIC | ABILITY_REGENERATION, 0, 0, 0},
    {"Great Drake", 30, 30, RANGED_FIRE_BREATH, 0, 3, 10, 12, 4, 900, 30, RACE_CHAOS, BUILDING_ARMORERS_GUILD,
     0, 0, 30, 1, 0, 1, 0, 0, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Skeletons", 3, 0, RANGED_NONE, 0, 1, 4, 5, 2, 25, 1, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 1, 1, 0,
     6, 0, 0, 0, 0,
     ABILITY_MISSILES_IMMUNITY | ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY |
         ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY,
     0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Ghouls", 4, 0, RANGED_NONE, 0, 1, 3, 6, 2, 80, 1, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 3, 1, 0, 4,
     0, 1, 0, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     0, ABILITY_FANTASTIC | ABILITY_CREATE_UNDEAD, ABILITY_POISON, 0, 0},
    {"Night Stalker", 7, 1, RANGED_DEATH_GAZE, 0, 1, 3, 8, 4, 250, 1, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0,
     0, 10, 1, 0, 1, 0, 254, 0, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     0, ABILITY_FANTASTIC | ABILITY_INVISIBILITY, 0, 0, 0},
    {"Werewolves", 5, 0, RANGED_NONE, 0, 1, 1, 6, 4, 250, 5, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 5, 1,
     0, 6, 0, 0, 0, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY,
     0, 0, ABILITY_FANTASTIC | ABILITY_REGENERATION, 0, 0, 0},
    {"Demon", 14, 0, RANGED_NONE, 0, 1, 5, 7, 4, 80, 3, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 12, 1, 0, 1,
     0, 0, ABILITY_FLYING, 0,
     ABILITY_MISSILES_IMMUNITY | ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY |
         ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY | ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Wraiths", 7, 0, RANGED_NONE, 0, 2, 6, 8, 4, 500, 5, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 8, 1, 0,
     4, 0, 253, ABILITY_FLYING, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, 0, ABILITY_FANTASTIC | ABILITY_NON_CORPOREAL, ABILITY_LIFE_STEAL, 0, 0},
    {"Shadow Demons", 5, 4, RANGED_DEATH_BOLT, 8, 2, 4, 8, 2, 325, 7, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0,
     0, 5, 1, 0, 4, 0, 0, ABILITY_FLYING, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, 0, ABILITY_FANTASTIC | ABILITY_PLANE_SHIFT | ABILITY_NON_CORPOREAL | ABILITY_REGENERATION, 0, 0, 0},
    {"Death Knights", 9, 0, RANGED_NONE, 0, 3, 8, 10, 6, 600, 8, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 8,
     1, 0, 4, 0, 252, ABILITY_FLYING, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, 0, ABILITY_FANTASTIC, ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE | ABILITY_LIFE_STEAL, 0, 0},
    {"Demon Lord", 20, 10, RANGED_DEATH_BOLT, 8, 3, 10, 12, 4, 900, 15, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0,
     0, 20, 1, 0, 1, 0, 251, ABILITY_FLYING, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_SUMMON_DEMONS,
     ABILITY_CAUSE_FEAR_SPELL, 0, ABILITY_FANTASTIC, ABILITY_LIFE_STEAL, 0, 0},
    {"Zombies", 4, 0, RANGED_NONE, 0, 1, 3, 3, 2, 30, 0, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 3, 1, 0, 6,
     0, 0, 0, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Unicorns", 5, 0, RANGED_NONE, 0, 2, 3, 7, 4, 250, 5, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0, 6, 1, 0,
     4, 0, 2, ABILITY_TELEPORTING, 0, ABILITY_POISON_IMMUNITY, ABILITY_RESISTANCE_TO_ALL, 0, ABILITY_FANTASTIC,
     0, 0, 0},
    {"Guardian Spirit", 10, 0, RANGED_NONE, 0, 0, 4, 10, 2, 50, 1, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0,
     10, 1, 0, 1, 0, 1, 0, 0, 0, ABILITY_RESISTANCE_TO_ALL, 0,
     ABILITY_FANTASTIC | ABILITY_MELD_WITH_NODE | ABILITY_NON_CORPOREAL, 0, 0, 0},
    {"Angel", 13, 0, RANGED_NONE, 0, 2, 7, 8, 6, 550, 15, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0, 15, 1, 0,
     1, 0, 1, ABILITY_FLYING, 0, ABILITY_ILLUSIONS_IMMUNITY | ABILITY_FLYING_ANIMATION, ABILITY_HOLY_BONUS, 0,
     ABILITY_FANTASTIC, ABILITY_DISPEL_EVIL, 0, 0},
    {"Arch Angel", 15, 0, RANGED_NONE, 0, 3, 10, 12, 8, 950, 20, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0, 18,
     1, 0, 1, 0, 2, ABILITY_FLYING, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_CASTER_40, ABILITY_HOLY_BONUS, 0,
     ABILITY_FANTASTIC, 0, 0, 0},
    {"War Bears", 7, 0, RANGED_NONE, 0, 0, 3, 6, 4, 70, 2, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 8, 1, 0,
     2, 0, 0, ABILITY_FORESTER, 0, 0, 0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Sprites", 2, 3, RANGED_SPRITE, 4, 1, 2, 8, 4, 100, 3, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 1, 1,
     0, 4, 0, 0, ABILITY_FLYING | ABILITY_FORESTER, 0, ABILITY_FLYING_ANIMATION, 0, 0, ABILITY_FANTASTIC, 0, 0,
     0},
    {"Cockatrices", 4, 0, RANGED_NONE, 0, 1, 3, 7, 4, 275, 8, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 3, 1,
     0, 4, 0, 253, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, ABILITY_FANTASTIC, ABILITY_STONING_TOUCH,
     0, 0},
    {"Basilisk", 15, 1, RANGED_STONING_GAZE, 0, 1, 4, 7, 4, 325, 7, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     30, 1, 0, 1, 0, 255, 0, 0, 0, 0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Giant Spiders", 4, 0, RANGED_NONE, 0, 1, 3, 7, 4, 200, 4, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 10,
     1, 0, 2, 0, 4, 0, 0, 0, ABILITY_WEB_SPELL, 0, ABILITY_FANTASTIC, ABILITY_POISON, 0, 0},
    {"Stone Giant", 15, 15, RANGED_ROCK, 2, 2, 8, 9, 4, 450, 9, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 20,
     1, 0, 1, 0, 0, ABILITY_MOUNTAINEER, 0, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Colossus", 20, 20, RANGED_ROCK, 2, 3, 10, 15, 4, 800, 17, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 30,
     1, 0, 1, 0, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, ABILITY_FIRST_STRIKE, 0, 0},
    {"Gorgons", 8, 1, RANGED_STONING_GAZE, 0, 2, 7, 9, 4, 599, 15, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     9, 1, 0, 4, 0, 254, ABILITY_FLYING, 0, ABILITY_FLYING_ANIMATION, 0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Earth Elemental", 25, 0, RANGED_NONE, 0, 1, 4, 8, 2, 160, 7, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     30, 1, 0, 1, 0, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, 0, 0, 0},
    {"Behemoth", 25, 0, RANGED_NONE, 0, 2, 9, 10, 4, 700, 15, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 45,
     1, 0, 1, 0, 0, 0, 0, 0, 0, 0, ABILITY_FANTASTIC, 0, 0, 0},
    {"Great Wyrm", 25, 0, RANGED_NONE, 0, 3, 12, 12, 6, 1000, 20, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     45, 1, 0, 1, 0, 15, ABILITY_MERGING, 0, 0, 0, 0, ABILITY_FANTASTIC, ABILITY_POISON, 0, 0},
    {"Floating Island", 0, 0, RANGED_NONE, 0, 0, 0, 10, 4, 50, 5, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     45, 1, 8, 1, 0, 0, ABILITY_SAILING, 0,
     ABILITY_STONING_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0, ABILITY_FANTASTIC, 0,
     0, 0},
    {"Phantom Beast", 18, 0, RANGED_NONE, 0, 1, 0, 8, 4, 225, 4, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     20, 1, 0, 1, 0, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     0, ABILITY_FANTASTIC | ABILITY_NON_CORPOREAL, ABILITY_ILLUSION, 0, 0},
    {"Phantom Warriors", 3, 0, RANGED_NONE, 0, 0, 0, 6, 2, 20, 2, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     1, 1, 0, 6, 0, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0,
     ABILITY_FANTASTIC | ABILITY_NON_CORPOREAL, ABILITY_ILLUSION, 0, 0},
    {"Storm Giant", 12, 10, RANGED_LIGHTNING, 4, 2, 7, 9, 4, 500, 10, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0,
     0, 20, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, ABILITY_ARMOR_PIERCING, 0,
     0},
    {"Air Elemental", 15, 0, RANGED_NONE, 0, 1, 8, 9, 10, 170, 8, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     10, 1, 0, 1, 0, 0, ABILITY_FLYING, 0,
     ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY | ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, 0, ABILITY_FANTASTIC | ABILITY_INVISIBILITY, 0, 0, 0},
    {"Djinn", 15, 8, RANGED_ICE_BOLT, 0, 3, 8, 10, 6, 650, 17, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0, 20,
     1, 0, 1, 0, 0, ABILITY_FLYING | ABILITY_TELEPORTING, 0, ABILITY_FLYING_ANIMATION | ABILITY_CASTER_20, 0,
     0, ABILITY_FANTASTIC | ABILITY_WIND_WALKING, 0, 0, 0},
    {"Sky Drake", 20, 20, RANGED_LIGHTNING_BREATH, 0, 3, 10, 14, 8, 1000, 25, RACE_SORCERY,
     BUILDING_ARMORERS_GUILD, 0, 0, 25, 1, 0, 1, 0, 0, ABILITY_FLYING, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_MAGIC_IMMUNITY | ABILITY_FLYING_ANIMATION, 0, 0, ABILITY_FANTASTIC,
     0, 0, 0},
    {"Nagas", 4, 0, RANGED_NONE, 0, 1, 3, 7, 2, 120, 2, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0, 6, 1, 0,
     2, 0, 4, ABILITY_SWIMMING, 0, 0, 0, 0, ABILITY_FANTASTIC, ABILITY_FIRST_STRIKE | ABILITY_POISON, 0, 0}
};
/* experience at which each level begins */
int magic_exe_level_experience[9] = {0, 20, 60, 120, 200, 300, 450, 600, 1000};
struct Magic_Exe_Race_Type magic_exe_race_types[14] = {
    {"Barbarian", 3, {20, 10, 25, 0, 0, 0, 0, 15, 2, 0}},
    {"Beastmen", 2, {11, 13, 0, 0, 0, 0, 0, 5, 0, 0}},
    {"Dark Elf", 2, {25, 14, 0, 0, 0, 0, 0, 2, -2, 1}},
    {"Draconian", 3, {33, 11, 14, 0, 0, 0, 0, 5, -1, 0}},
    {"Dwarven", 4, {9, 13, 20, 24, 0, 0, 0, 7, -2, 0}},
    {"Gnoll", 5, {10, 17, 24, 6, 14, 0, 0, 5, -1, 2}},
    {"Halfling", 4, {20, 6, 9, 13, 0, 0, 0, 15, 0, 0}},
    {"High Elf", 2, {24, 14, 0, 0, 0, 0, 0, 5, -2, 1}},
    {"High Men", 1, {11, 0, 0, 0, 0, 0, 0, 10, 0, 0}},
    {"Klackon", 3, {23, 17, 13, 0, 0, 0, 0, 5, -1, 2}},
    {"Lizardman", 7, {7, 10, 17, 24, 34, 12, 15, 10, 1, 2}},
    {"Nomad", 2, {14, 21, 0, 0, 0, 0, 0, 10, -1, 0}},
    {"Orc", 0, {0, 0, 0, 0, 0, 0, 0, 10, 0, 0}},
    {"Troll", 4, {11, 17, 34, 13, 0, 0, 0, 3, -2, 2}}
};
char *unused_magic_exe_realm_names[7] = {"", "Arcane", "Nature", "Sorcery", "Chaos", "Life", "Death"};
struct Mouse_Region standard_mouse_regions[5] = {
    {CURSOR_HAND, 0, 0, 0, 319, 199},
    {CURSOR_NONE, 0, 0, 0, 319, 199},
    {CURSOR_WAIT, 0, 0, 0, 319, 199},
    {CURSOR_HAND, 0, 0, 0, 319, 199},
    {CURSOR_MOVE, 4, 0, 0, 319, 158}
};
char unused_M1F90[6] = {1, 2, 4, 8, 16, 32};
char *magic_exe_retort_names[18] = {"Alchemy", "Warlord", "Chaos Mastery", "Nature Mastery",
    "Sorcery Mastery", "Infernal Power", "Divine Power", "Sage Master", "Channeler", "Myrran", "Archmage",
    "Mana Focusing", "Node Mastery", "Famous", "Runemaster", "Conjurer", "Charismatic", "Artificer"};
/* words: random_events_on (1), personality_relation_bonus[11..16], then ai_difficulty_percent rows 0-3 */
char unused_random_events_on[78] = {1, 0, 40, 0, 20, 0, 10, 0, 10, 0, -40, -1, -20, -1, 100, 0, 100, 0, 100,
    0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 100, 0, 125, 0, 125, 0, 125, 0, 100, 0, 125, 0, 90,
    0, -106, 0, -106, 0, -106, 0, -106, 0, -106, 0, 100, 0, -106, 0, 75, 0, -56, 0, -56, 0, -56, 0, -56, 0,
    -56, 0, 110, 0, -56, 0, 60,
    0}; /* words: random_events_on (1), personality_relation_bonus[11..16], then ai_difficulty_percent rows 0-3 */
/* ai_difficulty_percent[4][0..4]: 400 */
char *unused_impossible_ai_percent[5] = {(char *)0x0190, (char *)0x0190, (char *)0x0190, (char *)0x0190,
    (char *)0x0190};
char unused_impossible_ai_research[2] = {-106, 0}; /* ai_difficulty_percent[4][5]: 150 */
char *unused_impossible_ai_food[1] = {(char *)0x0190}; /* ai_difficulty_percent[4][6]: 400 */
char unused_impossible_ai_upkeep[4] = {30, 0, 0, 0}; /* ai_difficulty_percent[4][7] (30), then
                                                        ai_building_objective_bonus[0][0..1] */
int unused_ai_objective_bonus_0_2[1] = {0x500}; /* ai_building_objective_bonus[0][2..3] */
/* ai_building_objective_bonus[0][4] to [6][1] */
char unused_ai_objective_bonus_0_4[28] = {0, 0, 0, 0, 5, 0, 0, 0, 10, 0, 0, 0, 0, 10, 0, 0, 0, 10, 0, 0, 2,
    0, 0, 0, 5, 0, 0, 0};
int unused_ai_objective_bonus_6_2[1] = {0x500}; /* ai_building_objective_bonus[6][2..3] */
char unused_ai_objective_bonus_6_4[4] = {0, 0, 5, 0}; /* ai_building_objective_bonus[6][4] to [7][2] */
int unused_ai_objective_bonus_7_3[2] = {0x500, 0x500}; /* ai_building_objective_bonus[7][3] to [8][1] */
/* ai_building_objective_bonus[8][2] to [9][4], then ai_building_category_weight's 10 words */
char unused_ai_objective_bonus_8_2[28] = {0, 0, 3, 0, 0, 0, 0, 10, 10, 0, 15, 0, 30, 0, 10, 0, 10, 0, 15, 0,
    15, 0, 10, 0, 10, 0, 10, 0};
struct Mouse_Region main_menu_mouse_region[1] = {{CURSOR_HAND, 0, 0, 0, 319, 199}};
char unused_M206A[2] = {0, 0};
int main_menu_frame = 0; /* steps 0-19 with each main menu redraw; nothing reads it */
unsigned _ovrbuffer = 0x1000;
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
    fread(&config_digi_io, 18, 1, file);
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
    /* the music driver gets this card's IRQ and DMA */
    case 0x20: digi_drv = 5; music_irq = digi_irq; music_dma = digi_dma; break;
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
                strcpy(save_game_names[save_number - 1], "");
                file = fopen("MAGIC.SET", "wb");
                fwrite(&sound_effects, 466, 1, file);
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
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Set_Draw_To_Back_Page();
    Stop_Music();
    menu_music = Load_LBX_Entry("music", MUSIC_MAIN_MENU);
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
    fread(&config_digi_io, 18, 1, config_file);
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
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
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
        load_control = Add_Click_Area(108, 150, 211, 161, "", -1);
        help_regions[0].help_entry = 629;
        help_regions[0].x1 = 108;
        help_regions[0].y1 = 148;
        help_regions[0].x2 = 211;
        help_regions[0].y2 = 162;
    } else {
        load_control = NO_CONTROL;
        continue_row = 1;
    }
    if (continue_save_exists != 0) {
        continue_control = Add_Click_Area(108, continue_row * 12 + 138, 211, continue_row * 12 + 149, "", -1);
        help_regions[1].help_entry = 628;
        help_regions[1].x1 = 108;
        help_regions[1].y1 = continue_row * 12 + 138;
        help_regions[1].x2 = 211;
        help_regions[1].y2 = continue_row * 12 + 149;
    } else {
        continue_control = NO_CONTROL;
    }
    new_game_control = Add_Click_Area(108, 162, 211, 173, "", -1);
    help_regions[2].help_entry = 630;
    help_regions[2].x1 = 108;
    help_regions[2].y1 = 162;
    help_regions[2].x2 = 211;
    help_regions[2].y2 = 173;
    hall_of_fame_control = Add_Click_Area(108, 174, 211, 185, "", -1);
    help_regions[3].help_entry = 798;
    help_regions[3].x1 = 108;
    help_regions[3].y1 = 174;
    help_regions[3].x2 = 211;
    help_regions[3].y2 = 185;
    quit_control = Add_Click_Area(108, 186, 211, 199, "", -1);
    help_regions[4].help_entry = 631;
    help_regions[4].x1 = 108;
    help_regions[4].y1 = 186;
    help_regions[4].x2 = 211;
    help_regions[4].y2 = 199;
    if (continue_save_exists != 0)
        continue_hotkey = Add_Hotkey("C", -1);
    else
        continue_hotkey = NO_CONTROL;
    if (saved_games_exist != 0)
        load_hotkey = Add_Hotkey("L", -1);
    else
        load_hotkey = NO_CONTROL;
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
    register int x = 123;
    register int y = 141;
    int hovered;
    int continue_row; /* 1 when Continue takes the place of a missing Load */
    int i;
    int frame;

    hovered = Get_Hovered_Control();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    /* an animation frame draws over the ones before it, so redraw them all up to the current one */
    frame = Get_Picture_Frame(main_menu_animation);
    Set_Picture_Frame(main_menu_animation, 0);
    for (i = 0; i <= frame; i++)
        Draw_Picture(0, 0, main_menu_animation);
    Draw_Picture(0, 41, main_menu_background);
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
    terrain_move_costs = (struct Terrain_Move_Cost far *)Segment_To_Far_Pointer(Load_LBX_Records("TERRSTAT",
        0, 0, 770, 6));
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
    Load_LBX_Records_To_Buffer("hlpentry", HELP_MAIN_MENU, (char *)help_regions, 0, 4, 10);
    Set_Help_Regions(help_regions, 4);
}

