/*
 * FUN_D5540: allocates the FIGUREX/TILEXXX/CONTXXX memory blocks and the game's world buffers (map layers, unit/city/node tables), carving most from one FUN_07B8F block via FUN_07D1E/FUN_07E1C, and points summoning_circle_countdown..g_8FB2 at the static arrays g_B916..summoning_circle_countdown_buf.
 */
#include "MOM.H"
void far FUN_D5540(int size)
{
    register int seg;

    figurex_emm_handle = FUN_0AA8A(0x1C, "FIGUREX", 1);
    tilexxx_emm_handle = FUN_0AA8A(3, "TILEXXX", 1);
    world_data_space_size = 0xDBF;
    screen_space = FUN_07B8F(size + 0x203);
    work_picture_buf = FUN_07B8F(0x96);
    picture_space = FUN_07B8F(0x27B);
    seg = FUN_07B8F(world_data_space_size);
    world_data_space = seg;
    city_list = (struct City_Data far *)Segment_To_Far_Pointer(FUN_07D1E(seg, 0x2CA));
    square_terrain = (unsigned (far *)[40][60])Segment_To_Far_Pointer(FUN_07E1C(seg, 0x25A));
    g_9CD8 = (char far *)Segment_To_Far_Pointer(FUN_07E1C(seg, 0xE));
    g_9CD4 = (char far *)Segment_To_Far_Pointer(FUN_07E1C(seg, 0xE));
    square_landmass = (unsigned char (far *)[40][60])Segment_To_Far_Pointer(FUN_07E1C(seg, 0x12E));
    square_terrain_specials = (unsigned char (far *)[40][60])Segment_To_Far_Pointer(FUN_07E1C(seg, 0x12E));
    square_flags = (char (far *)[40][60])Segment_To_Far_Pointer(FUN_07E1C(seg, 0x12E));
    square_explored = (char (far *)[40][60])Segment_To_Far_Pointer(FUN_07E1C(seg, 0x12E));
    g_9396 = (char far *)Segment_To_Far_Pointer(FUN_07E1C(seg, 0x13));
    g_9392 = (char far *)Segment_To_Far_Pointer(FUN_07E1C(seg, 0x13));
    world_data_rest_block = FUN_07E1C(seg, FUN_07EED(seg) - 1);
    path_map = (struct Path_Map far *)Segment_To_Far_Pointer(FUN_0AD74(0x278));
    square_movement_costs = (char (far *)[6][40][60])Segment_To_Far_Pointer(FUN_0AE1E(0x70A));
    shared_city_area_squares = (char far *)Segment_To_Far_Pointer(FUN_0AE1E(0x12D));
    city_area_squares = (char far *)Segment_To_Far_Pointer(FUN_0AE1E(0x12D));
    path_cache = (struct Path_Cache_Entry far *)Segment_To_Far_Pointer(FUN_0AE1E(0x409));
    hero_stats[0] = (struct Hero_Stats far *)Segment_To_Far_Pointer(FUN_07B8F(0x1C));
    hero_stats[1] = (struct Hero_Stats far *)Segment_To_Far_Pointer(FUN_07B8F(0x1B));
    hero_stats[2] = (struct Hero_Stats far *)Segment_To_Far_Pointer(FUN_07B8F(0x1B));
    hero_stats[3] = (struct Hero_Stats far *)Segment_To_Far_Pointer(FUN_07B8F(0x1B));
    hero_stats[4] = (struct Hero_Stats far *)Segment_To_Far_Pointer(FUN_07B8F(0x1B));
    hero_stats[5] = (struct Hero_Stats far *)Segment_To_Far_Pointer(FUN_07B8F(0x1B));
    unit_list = (struct Overland_Unit far *)Segment_To_Far_Pointer(FUN_07B8F(0x7EC));
    battle_unit = (struct Battle_Unit far *)Segment_To_Far_Pointer(FUN_07B8F(8));
    magic_nodes = (struct Magic_Node far *)Segment_To_Far_Pointer(FUN_07B8F(0x5C));
    wizard_fortresses = (struct Fortress_Site far *)Segment_To_Far_Pointer(FUN_07B8F(3));
    tower_sites = (struct Tower_Site far *)Segment_To_Far_Pointer(FUN_07B8F(3));
    lair_sites = (struct Lair_Site far *)Segment_To_Far_Pointer(FUN_07B8F(0x15F));
    random_events = (struct Random_Events far *)Segment_To_Far_Pointer(FUN_07B8F(7));
    player_heroes = (struct Player_Hero far *)Segment_To_Far_Pointer(FUN_07B8F(0x25));
    item_list = (struct Item_Record far *)Segment_To_Far_Pointer(FUN_07B8F(0x1B1));
    premade_items_used = (char far *)Segment_To_Far_Pointer(FUN_07B8F(0x11));
    spell_data = (struct Spell_Data far *)Segment_To_Far_Pointer(FUN_07B8F(0x1E5));
    g_9648 = FUN_07B8F(0x3C);
    g_9390 = FUN_07B8F(0x15E);
    g_8FB0 = g_B916;
    g_8FB2 = g_B922;
    g_8FAA = g_B92E;
    g_8FA6 = g_B93E;
    g_8FA8 = g_B952;
    g_8FA2 = g_B966;
    g_8FA4 = g_B97A;
    g_8FAC = g_B98E;
    g_8FAE = g_B9A2;
    ai_new_landmass_x_arcanus = ai_new_landmass_x_arcanus_buf;
    ai_new_landmass_x_myrror = ai_new_landmass_x_myrror_buf;
    ai_new_landmass_y_arcanus = ai_new_landmass_y_arcanus_buf;
    ai_new_landmass_y_myrror = ai_new_landmass_y_myrror_buf;
    summoning_circle_countdown = summoning_circle_countdown_buf;
    contxxx_emm_handle = FUN_0AA8A(4, "CONTXXX", 1);
}

