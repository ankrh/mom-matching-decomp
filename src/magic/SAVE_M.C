/* Saved games: the SAVEn.GAM files, written and read whole, table by table in one fixed order. */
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
/* Saves the game in progress to SAVE<slot + 1>.GAM. slot is 0-7 for the player's save slots, which
   MAGIC.SET then records as used, or 8 for SAVE9.GAM, the game in play: the one that Continue
   resumes, that MAGIC.EXE and WIZARDS.EXE hand each other, and that every fourth turn saves.
   Changed in CP 1.60 (M473FEAT): a saved game holds 2018 unit records instead of 1009. */
void far Save_Game(int slot)
{
    int settings_file;
    char file_name[20];
    char number[20];
    int file;

    itoa(slot + 1, number, 10);
    strcpy(file_name, "SAVE");
    strcat(file_name, number);
    strcat(file_name, ".GAM");
    file = DOS_Open_File(file_name, "wb");
    DOS_Write_File(hero_stats[0], sizeof(struct Hero_Stats), 35, file);
    DOS_Write_File(hero_stats[1], sizeof(struct Hero_Stats), 35, file);
    DOS_Write_File(hero_stats[2], sizeof(struct Hero_Stats), 35, file);
    DOS_Write_File(hero_stats[3], sizeof(struct Hero_Stats), 35, file);
    DOS_Write_File(hero_stats[4], sizeof(struct Hero_Stats), 35, file);
    DOS_Write_File(hero_stats[5], sizeof(struct Hero_Stats), 35, file);
    /* Near data goes as its offset and a segment of 0, which stands for DS. */
    DOS_Write_File(&num_players, 0, sizeof(int), 1, file);
    DOS_Write_File(&land_size, 0, sizeof(int), 1, file);
    DOS_Write_File(&game_magic, 0, sizeof(int), 1, file);
    DOS_Write_File(&game_difficulty, 0, sizeof(int), 1, file);
    DOS_Write_File(&city_count, 0, sizeof(int), 1, file);
    DOS_Write_File(&unit_count, 0, sizeof(int), 1, file);
    DOS_Write_File(&game_turn, 0, sizeof(int), 1, file);
    DOS_Write_File(&cur_unit, 0, sizeof(int), 1, file);
    DOS_Write_File(wizard_records, 0, sizeof(struct Wizard_Record), 6, file);
    /* The maps go as two planes each. */
    DOS_Write_File(square_terrain, sizeof(square_terrain[0]), 2, file);
    DOS_Write_File(walking_block_exits, 96, 2, file);
    DOS_Write_File(sailing_block_exits, 96, 2, file);
    DOS_Write_File(square_landmass, sizeof(square_landmass[0]), 2, file);
    DOS_Write_File(magic_nodes, sizeof(struct Magic_Node), 30, file);
    DOS_Write_File(wizard_fortresses, sizeof(struct Fortress_Site), 6, file);
    DOS_Write_File(tower_sites, sizeof(struct Tower_Site), 6, file);
    DOS_Write_File(lair_sites, sizeof(struct Lair_Site), 102, file);
    DOS_Write_File(item_list, sizeof(struct Item_Record), 138, file);
    DOS_Write_File(city_list, sizeof(struct City_Data), 100, file);
    DOS_Write_File(unit_list, sizeof(struct Overland_Unit), 1009, file);
    DOS_Write_File(square_terrain_specials, sizeof(square_terrain_specials[0]), 2, file);
    DOS_Write_File(square_explored, sizeof(square_explored[0]), 2, file);
    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    DOS_Write_File(square_movement_costs, sizeof(square_movement_costs[0]), 2, file);
    DOS_Write_File(random_events, 100, 1, file);    /* the record and Mana Short's duration after it */
    DOS_Write_File(square_flags, sizeof(square_flags[0]), 2, file);
    DOS_Write_File(&grand_vizier, 0, sizeof(int), 1, file);
    DOS_Write_File(premade_items_used, 1, 250, file);
    DOS_Write_File(player_heroes, sizeof(struct Player_Hero), 35, file);
    DOS_Close_File(file);
    if (slot < 8) {
        save_slot_used[slot] = 1;
        /* MAGIC.SET is the data from sound_effects through hall_of_fame_races. */
        settings_file = fopen("MAGIC.SET", "wb");
        fwrite(&sound_effects, 0x1d2, 1, settings_file);
        fclose(settings_file);
    }
}

/* Loads the game saved in SAVE<slot + 1>.GAM (slot as in Save_Game). A file that is not of the full
   123300 bytes is taken to lack player_heroes, the last data saved, which is then cleared.
   Changed in CP 1.60 (M473FEAT, M555FIX): a saved game holds 2018 unit records instead of 1009,
   155588 bytes in all instead of 123300. */
void far Load_Game(int slot)
{
    char file_name[20];
    char number[20];
    int file;
    int wrong_size;

    itoa(slot + 1, number, 10);
    strcpy(file_name, "SAVE");
    strcat(file_name, number);
    strcat(file_name, ".GAM");
    wrong_size = 0;
    if (Get_File_Size(file_name) != 123300L)
        wrong_size = 1;
    file = DOS_Open_File(file_name, "rb");
    DOS_Read_File(hero_stats[0], sizeof(struct Hero_Stats), 35, file);
    DOS_Read_File(hero_stats[1], sizeof(struct Hero_Stats), 35, file);
    DOS_Read_File(hero_stats[2], sizeof(struct Hero_Stats), 35, file);
    DOS_Read_File(hero_stats[3], sizeof(struct Hero_Stats), 35, file);
    DOS_Read_File(hero_stats[4], sizeof(struct Hero_Stats), 35, file);
    DOS_Read_File(hero_stats[5], sizeof(struct Hero_Stats), 35, file);
    /* Near data goes as its offset and a segment of 0, which stands for DS. */
    DOS_Read_File(&num_players, 0, sizeof(int), 1, file);
    DOS_Read_File(&land_size, 0, sizeof(int), 1, file);
    DOS_Read_File(&game_magic, 0, sizeof(int), 1, file);
    DOS_Read_File(&game_difficulty, 0, sizeof(int), 1, file);
    DOS_Read_File(&city_count, 0, sizeof(int), 1, file);
    DOS_Read_File(&unit_count, 0, sizeof(int), 1, file);
    DOS_Read_File(&game_turn, 0, sizeof(int), 1, file);
    DOS_Read_File(&cur_unit, 0, sizeof(int), 1, file);
    DOS_Read_File(wizard_records, 0, sizeof(struct Wizard_Record), 6, file);
    /* The maps go as two planes each. */
    DOS_Read_File(square_terrain, sizeof(square_terrain[0]), 2, file);
    DOS_Read_File(walking_block_exits, 96, 2, file);
    DOS_Read_File(sailing_block_exits, 96, 2, file);
    DOS_Read_File(square_landmass, sizeof(square_landmass[0]), 2, file);
    DOS_Read_File(magic_nodes, sizeof(struct Magic_Node), 30, file);
    DOS_Read_File(wizard_fortresses, sizeof(struct Fortress_Site), 6, file);
    DOS_Read_File(tower_sites, sizeof(struct Tower_Site), 6, file);
    DOS_Read_File(lair_sites, sizeof(struct Lair_Site), 102, file);
    DOS_Read_File(item_list, sizeof(struct Item_Record), 138, file);
    DOS_Read_File(city_list, sizeof(struct City_Data), 100, file);
    DOS_Read_File(unit_list, sizeof(struct Overland_Unit), 1009, file);
    DOS_Read_File(square_terrain_specials, sizeof(square_terrain_specials[0]), 2, file);
    DOS_Read_File(square_explored, sizeof(square_explored[0]), 2, file);
    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    DOS_Read_File(square_movement_costs, sizeof(square_movement_costs[0]), 2, file);
    DOS_Read_File(random_events, 100, 1, file);     /* the record and Mana Short's duration after it */
    DOS_Read_File(square_flags, sizeof(square_flags[0]), 2, file);
    DOS_Read_File(&grand_vizier, 0, sizeof(int), 1, file);
    DOS_Read_File(premade_items_used, 1, 250, file);
    if (!wrong_size)
        DOS_Read_File(player_heroes, sizeof(struct Player_Hero), 35, file);
    else
        /* LATENT BUG: loading a saved game of the wrong size would leave the Chosen the experience,
           and all but the first letter of the name, held from before the load. Far_Clear clears 545
           bytes, 15 short of the 35 16-byte records, the Chosen's being the last. Nothing shows it:
           the name still reads empty, and only Resurrection reads the experience, which never
           brings back the Chosen. */
        Far_Clear(player_heroes, 545);
    DOS_Close_File(file);
}

