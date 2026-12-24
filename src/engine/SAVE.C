/* Saved games: the SAVEn.GAM files, written and read whole, table by table in one fixed order. */
#include "GLOBALS.H"
/* Saves the game in progress to SAVE<slot + 1>.GAM. slot is 0-7 for the player's save slots, which
   MAGIC.SET then records as used, or 8 for SAVE9.GAM, the game in play: the one that Continue
   resumes, that MAGIC.EXE and WIZARDS.EXE hand each other, and that every fourth turn saves.
   Changed in CP 1.60 (W473FEAT, M473FEAT): a saved game holds 2018 unit records instead of 1009. */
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
    /* BUG: a game that cannot be saved, its SAVEn.GAM read-only say, seems to be saved.
       DOS_Open_File then returns DOS's error code, which is written to as if it were the file's
       handle, and nothing tests it. */
    file = DOS_Open_File(file_name, "wb");
    DOS_Write_File(hero_stats[PLAYER_HUMAN], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Write_File(hero_stats[1], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Write_File(hero_stats[2], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Write_File(hero_stats[3], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Write_File(hero_stats[4], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Write_File(hero_stats[5], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    /* Near data goes as its offset and a segment of 0, which stands for DS. */
    DOS_Write_File(&num_players, 0, sizeof(int), 1, file);
    DOS_Write_File(&land_size, 0, sizeof(int), 1, file);
    DOS_Write_File(&game_magic, 0, sizeof(int), 1, file);
    DOS_Write_File(&game_difficulty, 0, sizeof(int), 1, file);
    DOS_Write_File(&city_count, 0, sizeof(int), 1, file);
    DOS_Write_File(&unit_count, 0, sizeof(int), 1, file);
    DOS_Write_File(&game_turn, 0, sizeof(int), 1, file);
    DOS_Write_File(&cur_unit, 0, sizeof(int), 1, file);
    DOS_Write_File(wizard_records, 0, sizeof(struct Wizard_Record), NUM_PLAYERS, file);
    /* The maps go as two planes each. */
    DOS_Write_File(square_terrain, sizeof(square_terrain[0]), NUM_PLANES, file);
    DOS_Write_File(walking_block_exits, NUM_PATH_BLOCKS, NUM_PLANES, file);
    DOS_Write_File(sailing_block_exits, NUM_PATH_BLOCKS, NUM_PLANES, file);
    DOS_Write_File(square_landmass, sizeof(square_landmass[0]), NUM_PLANES, file);
    DOS_Write_File(magic_nodes, sizeof(struct Magic_Node), NUM_NODES, file);
    DOS_Write_File(wizard_fortresses, sizeof(struct Fortress_Site), NUM_PLAYERS, file);
    DOS_Write_File(tower_sites, sizeof(struct Tower_Site), NUM_TOWERS, file);
    DOS_Write_File(lair_sites, sizeof(struct Lair_Site), NUM_LAIR_SITES, file);
    DOS_Write_File(item_list, sizeof(struct Item_Record), ITEM_RECORDS, file);
    DOS_Write_File(city_list, sizeof(struct City_Data), MAX_CITIES, file);
    DOS_Write_File(unit_list, sizeof(struct Overland_Unit), UNIT_RECORDS, file);
    DOS_Write_File(square_terrain_specials, sizeof(square_terrain_specials[0]), NUM_PLANES, file);
    DOS_Write_File(square_explored, sizeof(square_explored[0]), NUM_PLANES, file);
    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    DOS_Write_File(square_movement_costs, sizeof(square_movement_costs[0]), NUM_PLANES, file);
    DOS_Write_File(random_events, sizeof(struct Random_Events), 1, file);
    DOS_Write_File(square_flags, sizeof(square_flags[0]), NUM_PLANES, file);
    DOS_Write_File(&grand_vizier, 0, sizeof(int), 1, file);
    DOS_Write_File(premade_items_used, 1, NUM_PREMADE_ITEMS, file);
    DOS_Write_File(player_heroes, sizeof(struct Player_Hero), NUM_HERO_TYPES, file);
    DOS_Close_File(file);
    if (slot < NUM_SAVE_SLOTS) {
        settings.save_slot_used[slot] = 1;
        /* MAGIC.SET holds settings. */
        settings_file = fopen("MAGIC.SET", "wb");
        fwrite(&settings, sizeof(settings), 1, settings_file);
        fclose(settings_file);
    }
}

/* Loads the game saved in SAVE<slot + 1>.GAM (slot as in Save_Game). A file that is not of the full
   123300 bytes is taken to lack player_heroes, the last data saved, which is then cleared.
   Changed in CP 1.60 (W473FEAT, M473FEAT, W519FIX, M555FIX): a saved game holds 2018 unit records instead of 1009,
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
    DOS_Read_File(hero_stats[PLAYER_HUMAN], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Read_File(hero_stats[1], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Read_File(hero_stats[2], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Read_File(hero_stats[3], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Read_File(hero_stats[4], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    DOS_Read_File(hero_stats[5], sizeof(struct Hero_Stats), NUM_HERO_TYPES, file);
    /* Near data goes as its offset and a segment of 0, which stands for DS. */
    DOS_Read_File(&num_players, 0, sizeof(int), 1, file);
    DOS_Read_File(&land_size, 0, sizeof(int), 1, file);
    DOS_Read_File(&game_magic, 0, sizeof(int), 1, file);
    DOS_Read_File(&game_difficulty, 0, sizeof(int), 1, file);
    DOS_Read_File(&city_count, 0, sizeof(int), 1, file);
    DOS_Read_File(&unit_count, 0, sizeof(int), 1, file);
    DOS_Read_File(&game_turn, 0, sizeof(int), 1, file);
    DOS_Read_File(&cur_unit, 0, sizeof(int), 1, file);
    DOS_Read_File(wizard_records, 0, sizeof(struct Wizard_Record), NUM_PLAYERS, file);
    /* The maps go as two planes each. */
    DOS_Read_File(square_terrain, sizeof(square_terrain[0]), NUM_PLANES, file);
    DOS_Read_File(walking_block_exits, NUM_PATH_BLOCKS, NUM_PLANES, file);
    DOS_Read_File(sailing_block_exits, NUM_PATH_BLOCKS, NUM_PLANES, file);
    DOS_Read_File(square_landmass, sizeof(square_landmass[0]), NUM_PLANES, file);
    DOS_Read_File(magic_nodes, sizeof(struct Magic_Node), NUM_NODES, file);
    DOS_Read_File(wizard_fortresses, sizeof(struct Fortress_Site), NUM_PLAYERS, file);
    DOS_Read_File(tower_sites, sizeof(struct Tower_Site), NUM_TOWERS, file);
    DOS_Read_File(lair_sites, sizeof(struct Lair_Site), NUM_LAIR_SITES, file);
    DOS_Read_File(item_list, sizeof(struct Item_Record), ITEM_RECORDS, file);
    DOS_Read_File(city_list, sizeof(struct City_Data), MAX_CITIES, file);
    DOS_Read_File(unit_list, sizeof(struct Overland_Unit), UNIT_RECORDS, file);
    DOS_Read_File(square_terrain_specials, sizeof(square_terrain_specials[0]), NUM_PLANES, file);
    DOS_Read_File(square_explored, sizeof(square_explored[0]), NUM_PLANES, file);
    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    DOS_Read_File(square_movement_costs, sizeof(square_movement_costs[0]), NUM_PLANES, file);
    DOS_Read_File(random_events, sizeof(struct Random_Events), 1, file);
    DOS_Read_File(square_flags, sizeof(square_flags[0]), NUM_PLANES, file);
    DOS_Read_File(&grand_vizier, 0, sizeof(int), 1, file);
    DOS_Read_File(premade_items_used, 1, NUM_PREMADE_ITEMS, file);
    if (!wrong_size)
        DOS_Read_File(player_heroes, sizeof(struct Player_Hero), NUM_HERO_TYPES, file);
    else
        /* LATENT BUG: loading a saved game of the wrong size would leave the Chosen the experience,
           and all but the first letter of the name, held from before the load. Far_Clear clears 545
           bytes, 15 short of the 35 16-byte records, the Chosen's being the last. Nothing shows it:
           the name still reads empty, and only Resurrection reads the experience, which never
           brings back the Chosen. */
        Far_Clear(player_heroes, 545);
    DOS_Close_File(file);
}

