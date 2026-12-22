/*
   FUN_37F90: writes a save game and updates the saved-slot settings.
   FUN_38388: loads save game SAVE<n+1>.GAM, reading player_heroes only if the file is 123300 bytes.
 */
#include "TYPES.H"
unsigned (far *square_terrain)[40][60];         /* [plane][y][x]: terrain picture, taken mod 762 */
char far *g_9CD8;
char far *g_9CD4;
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
char g_M89BE[4];
struct Path_Map far *path_map;
char far *shared_city_area_squares;                       /* bit per square, planes 2400 bytes apart */
char far *city_area_squares;                       /* bit per square, planes 2400 bytes apart */
char g_M89AA[8];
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
int summoning_events;
int overland_spell_events;
int city_spell_events;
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
char g_M87B2[18];
int config_midi_dma;
int config_midi_irq;
int config_midi_driver;                            /* INSTALL's card code: 0 none, 0x12, 0x18, 0x20 ... 0x38 */
int config_midi_io;
int config_digi_irq;
int config_digi_driver;                            /* INSTALL's card code: 0 none, 0x10, 0x12, 0x18 ... 0x38 */
int config_digi_io;
struct Help_Region help_regions[50];
char g_M843D[371];
char g_M843C;
int summoning_circle_countdown_buf[8];
int ai_new_landmass_y_myrror_buf[6];
int ai_new_landmass_y_arcanus_buf[6];
int ai_new_landmass_x_myrror_buf[10];
int ai_new_landmass_x_arcanus_buf[10];
int g_B9A2[10];
int g_B98E[10];
int g_B97A[10];
int g_B966[10];
int g_B952[10];
int g_B93E[10];
int g_B92E[8];
int g_B922[6];
int g_B916[6];
char g_M8132[538];
int g_M8130;
char g_M80E8[72];
struct Wizard_Record wizard_records[5];
struct Player_Hero far *player_heroes;
struct Overland_Unit far *unit_list;
int contxxx_emm_handle;
char g_M675A[412];
int grand_vizier;                             /* 1 if the Grand Vizier picks the player's buildings */
int world_data_space;
int picture_space;
int world_data_rest_block;
int world_data_space_size;                             /* in paragraphs */
char g_M6716[58];
struct Building_Type far *magic_exe_building_data;
char g_M6630[226];
struct Spell_Data far *spell_data;
struct Hero_Stats far *hero_stats[32];
char g_M65A4[8];
struct Battle_Unit far *battle_unit;
char g_M64B8[232];
char far *premade_items_used;                       /* [250]: 1 once that ITEMDATA.LBX item has been given out */
struct Item_Record far *item_list;
#include "MOM.H"
void far FUN_37F90(int p1)
{
    int fp;
    char name[20];
    char number[20];
    register int handle;
    itoa(p1 + 1, number, 10);
    strcpy(name, "SAVE");
    strcat(name, number);
    strcat(name, ".GAM");
    handle = DOS_Open_File(name, "wb");
    DOS_Write_File(hero_stats[0], 12, 35, handle);
    DOS_Write_File(hero_stats[1], 12, 35, handle);
    DOS_Write_File(hero_stats[2], 12, 35, handle);
    DOS_Write_File(hero_stats[3], 12, 35, handle);
    DOS_Write_File(hero_stats[4], 12, 35, handle);
    DOS_Write_File(hero_stats[5], 12, 35, handle);
    DOS_Write_File(&num_players, 0, 2, 1, handle);
    DOS_Write_File(&land_size, 0, 2, 1, handle);
    DOS_Write_File(&game_magic, 0, 2, 1, handle);
    DOS_Write_File(&game_difficulty, 0, 2, 1, handle);
    DOS_Write_File(&city_count, 0, 2, 1, handle);
    DOS_Write_File(&unit_count, 0, 2, 1, handle);
    DOS_Write_File(&game_turn, 0, 2, 1, handle);
    DOS_Write_File(&cur_unit, 0, 2, 1, handle);
    DOS_Write_File(wizard_records, 0, 0x4c8, 6, handle);
    DOS_Write_File(square_terrain, 0x12c0, 2, handle);
    DOS_Write_File(g_9CD8, 0x60, 2, handle);
    DOS_Write_File(g_9CD4, 0x60, 2, handle);
    DOS_Write_File(square_landmass, 0x960, 2, handle);
    DOS_Write_File(magic_nodes, 0x30, 30, handle);
    DOS_Write_File(wizard_fortresses, 4, 6, handle);
    DOS_Write_File(tower_sites, 4, 6, handle);
    DOS_Write_File(lair_sites, 0x18, 0x66, handle);
    DOS_Write_File(item_list, 0x32, 0x8a, handle);
    DOS_Write_File(city_list, 0x72, 100, handle);
    DOS_Write_File(unit_list, 0x20, 0x3f1, handle);
    DOS_Write_File(square_terrain_specials, 0x960, 2, handle);
    DOS_Write_File(square_explored, 0x960, 2, handle);
    Map_EMM_Data();
    DOS_Write_File(square_movement_costs, 0x3840, 2, handle);
    DOS_Write_File(random_events, 100, 1, handle);
    DOS_Write_File(square_flags, 0x960, 2, handle);
    DOS_Write_File(&grand_vizier, 0, 2, 1, handle);
    DOS_Write_File(premade_items_used, 1, 250, handle);
    DOS_Write_File(player_heroes, 16, 35, handle);
    DOS_Close_File(handle);
    if (p1 < 8) {
        save_slot_used[p1] = 1;
        fp = fopen("MAGIC.SET", "wb");
        fwrite(&sound_effects, 0x1d2, 1, fp);
        fclose(fp);
    }
}

void far FUN_38388(int p1)
{
    char name[20];
    char number[20];
    register int handle;
    register int bad;
    itoa(p1 + 1, number, 10);
    strcpy(name, "SAVE");
    strcat(name, number);
    strcat(name, ".GAM");
    bad = 0;
    if (Get_File_Size(name) != 123300L)
        bad = 1;
    handle = DOS_Open_File(name, "rb");
    DOS_Read_File(hero_stats[0], 12, 35, handle);
    DOS_Read_File(hero_stats[1], 12, 35, handle);
    DOS_Read_File(hero_stats[2], 12, 35, handle);
    DOS_Read_File(hero_stats[3], 12, 35, handle);
    DOS_Read_File(hero_stats[4], 12, 35, handle);
    DOS_Read_File(hero_stats[5], 12, 35, handle);
    DOS_Read_File(&num_players, 0, 2, 1, handle);
    DOS_Read_File(&land_size, 0, 2, 1, handle);
    DOS_Read_File(&game_magic, 0, 2, 1, handle);
    DOS_Read_File(&game_difficulty, 0, 2, 1, handle);
    DOS_Read_File(&city_count, 0, 2, 1, handle);
    DOS_Read_File(&unit_count, 0, 2, 1, handle);
    DOS_Read_File(&game_turn, 0, 2, 1, handle);
    DOS_Read_File(&cur_unit, 0, 2, 1, handle);
    DOS_Read_File(wizard_records, 0, 0x4c8, 6, handle);
    DOS_Read_File(square_terrain, 0x12c0, 2, handle);
    DOS_Read_File(g_9CD8, 0x60, 2, handle);
    DOS_Read_File(g_9CD4, 0x60, 2, handle);
    DOS_Read_File(square_landmass, 0x960, 2, handle);
    DOS_Read_File(magic_nodes, 0x30, 30, handle);
    DOS_Read_File(wizard_fortresses, 4, 6, handle);
    DOS_Read_File(tower_sites, 4, 6, handle);
    DOS_Read_File(lair_sites, 0x18, 0x66, handle);
    DOS_Read_File(item_list, 0x32, 0x8a, handle);
    DOS_Read_File(city_list, 0x72, 100, handle);
    DOS_Read_File(unit_list, 0x20, 0x3f1, handle);
    DOS_Read_File(square_terrain_specials, 0x960, 2, handle);
    DOS_Read_File(square_explored, 0x960, 2, handle);
    Map_EMM_Data();
    DOS_Read_File(square_movement_costs, 0x3840, 2, handle);
    DOS_Read_File(random_events, 100, 1, handle);
    DOS_Read_File(square_flags, 0x960, 2, handle);
    DOS_Read_File(&grand_vizier, 0, 2, 1, handle);
    DOS_Read_File(premade_items_used, 1, 250, handle);
    if (bad == 0)
        DOS_Read_File(player_heroes, 16, 35, handle);
    else
        Far_Clear(player_heroes, 0x221);
    DOS_Close_File(handle);
}

