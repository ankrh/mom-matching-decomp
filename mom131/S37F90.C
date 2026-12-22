/*
   FUN_37F90: writes a save game and updates the saved-slot settings.
   FUN_38388: loads save game SAVE<n+1>.GAM, reading player_heroes only if the file is 123300 bytes.
 */
#include "MOM.H"
struct Spell_Data far *spell_data;
int spell_animation;
int spell_sound;  /* -1 when none is loaded (sound effects off) */
int spell_music;
struct Item_Record far *item_list;
char far *premade_items_used;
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

