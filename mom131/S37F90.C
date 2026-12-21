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
    handle = FUN_093A1(name, "wb");
    FUN_09447(hero_stats[0], 12, 35, handle);
    FUN_09447(hero_stats[1], 12, 35, handle);
    FUN_09447(hero_stats[2], 12, 35, handle);
    FUN_09447(hero_stats[3], 12, 35, handle);
    FUN_09447(hero_stats[4], 12, 35, handle);
    FUN_09447(hero_stats[5], 12, 35, handle);
    FUN_09447(&num_players, 0, 2, 1, handle);
    FUN_09447(&land_size, 0, 2, 1, handle);
    FUN_09447(&game_magic, 0, 2, 1, handle);
    FUN_09447(&game_difficulty, 0, 2, 1, handle);
    FUN_09447(&city_count, 0, 2, 1, handle);
    FUN_09447(&unit_count, 0, 2, 1, handle);
    FUN_09447(&game_turn, 0, 2, 1, handle);
    FUN_09447(&cur_unit, 0, 2, 1, handle);
    FUN_09447(wizard_records, 0, 0x4c8, 6, handle);
    FUN_09447(square_terrain, 0x12c0, 2, handle);
    FUN_09447(g_9CD8, 0x60, 2, handle);
    FUN_09447(g_9CD4, 0x60, 2, handle);
    FUN_09447(square_landmass, 0x960, 2, handle);
    FUN_09447(magic_nodes, 0x30, 30, handle);
    FUN_09447(wizard_fortresses, 4, 6, handle);
    FUN_09447(tower_sites, 4, 6, handle);
    FUN_09447(lair_sites, 0x18, 0x66, handle);
    FUN_09447(item_list, 0x32, 0x8a, handle);
    FUN_09447(city_list, 0x72, 100, handle);
    FUN_09447(unit_list, 0x20, 0x3f1, handle);
    FUN_09447(square_terrain_specials, 0x960, 2, handle);
    FUN_09447(square_explored, 0x960, 2, handle);
    FUN_0AD61();
    FUN_09447(square_movement_costs, 0x3840, 2, handle);
    FUN_09447(random_events, 100, 1, handle);
    FUN_09447(square_flags, 0x960, 2, handle);
    FUN_09447(&grand_vizier, 0, 2, 1, handle);
    FUN_09447(premade_items_used, 1, 250, handle);
    FUN_09447(player_heroes, 16, 35, handle);
    FUN_0948C(handle);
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
    if (FUN_07396(name) != 123300L)
        bad = 1;
    handle = FUN_093A1(name, "rb");
    FUN_09418(hero_stats[0], 12, 35, handle);
    FUN_09418(hero_stats[1], 12, 35, handle);
    FUN_09418(hero_stats[2], 12, 35, handle);
    FUN_09418(hero_stats[3], 12, 35, handle);
    FUN_09418(hero_stats[4], 12, 35, handle);
    FUN_09418(hero_stats[5], 12, 35, handle);
    FUN_09418(&num_players, 0, 2, 1, handle);
    FUN_09418(&land_size, 0, 2, 1, handle);
    FUN_09418(&game_magic, 0, 2, 1, handle);
    FUN_09418(&game_difficulty, 0, 2, 1, handle);
    FUN_09418(&city_count, 0, 2, 1, handle);
    FUN_09418(&unit_count, 0, 2, 1, handle);
    FUN_09418(&game_turn, 0, 2, 1, handle);
    FUN_09418(&cur_unit, 0, 2, 1, handle);
    FUN_09418(wizard_records, 0, 0x4c8, 6, handle);
    FUN_09418(square_terrain, 0x12c0, 2, handle);
    FUN_09418(g_9CD8, 0x60, 2, handle);
    FUN_09418(g_9CD4, 0x60, 2, handle);
    FUN_09418(square_landmass, 0x960, 2, handle);
    FUN_09418(magic_nodes, 0x30, 30, handle);
    FUN_09418(wizard_fortresses, 4, 6, handle);
    FUN_09418(tower_sites, 4, 6, handle);
    FUN_09418(lair_sites, 0x18, 0x66, handle);
    FUN_09418(item_list, 0x32, 0x8a, handle);
    FUN_09418(city_list, 0x72, 100, handle);
    FUN_09418(unit_list, 0x20, 0x3f1, handle);
    FUN_09418(square_terrain_specials, 0x960, 2, handle);
    FUN_09418(square_explored, 0x960, 2, handle);
    FUN_0AD61();
    FUN_09418(square_movement_costs, 0x3840, 2, handle);
    FUN_09418(random_events, 100, 1, handle);
    FUN_09418(square_flags, 0x960, 2, handle);
    FUN_09418(&grand_vizier, 0, 2, 1, handle);
    FUN_09418(premade_items_used, 1, 250, handle);
    if (bad == 0)
        FUN_09418(player_heroes, 16, 35, handle);
    else
        FUN_10272(player_heroes, 0x221);
    FUN_0948C(handle);
}

