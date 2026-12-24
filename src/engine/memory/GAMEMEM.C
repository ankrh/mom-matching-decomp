/* The game's start-up memory allocation, shared by WIZARDS.EXE and MAGIC.EXE. */
#include "GLOBALS.H"

/* Allocates the game's memory at start-up: its EMM handles, the screen, picture and music buffers,
   the map layers, the path and city area tables, and the city, hero, unit, node, site, event, item
   and spell tables, and points the AI's per-player tables at their buffers; the screen space gets
   0x203 blocks (paragraphs) more than the caller asks for.
   Changed in CP 1.60 (W473FEAT, M473FEAT): the unit list has room for 2028 units instead of 1014.
   Changed in CP 1.60 (W658FIX): in WIZARDS.EXE it no longer allocates the 7,760 bytes for the spell
   data, which loading SPELLDAT.LBX replaces.
   Changed in CP 1.60 (W816OPT): in WIZARDS.EXE it also makes CP's pathfinding maps, padded with
   rows of squares that cannot be entered, and the city area maps take 300 bytes a plane instead of
   2400. */
void far Allocate_Game_Data(unsigned screen_space_blocks)
{
    register int space;

    figurex_emm_handle = Allocate_EMM_Handle(0x1C, "FIGUREX", 1);
    tilexxx_emm_handle = Allocate_EMM_Handle(3, "TILEXXX", 1);
    world_data_space_size = 0xDBF;
    screen_space = Allocate_Far_Space(screen_space_blocks + 0x203);
    work_picture_buf = Allocate_Far_Space(0x96);
    picture_space = Allocate_Far_Space(0x27B);
    space = Allocate_Far_Space(world_data_space_size);
    world_data_space = space;
    city_list = (struct City_Data far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(space, 0x2CA));
    square_terrain = (unsigned (far *)[MAP_HEIGHT]
        [MAP_WIDTH])Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0x25A));
    walking_block_exits = (char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0xE));
    sailing_block_exits = (char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0xE));
    square_landmass = (unsigned char (far *)[MAP_HEIGHT]
        [MAP_WIDTH])Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0x12E));
    square_terrain_specials = (unsigned char (far *)[MAP_HEIGHT]
        [MAP_WIDTH])Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0x12E));
    square_flags = (char (far *)[MAP_HEIGHT][MAP_WIDTH])Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0x12E));
    square_explored = (char (far *)[MAP_HEIGHT]
        [MAP_WIDTH])Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0x12E));
    square_visible_arcanus = (char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0x13));
    square_visible_myrror = (char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(space, 0x13));
    world_data_rest_block = Allocate_Next_Space_Block(space, Space_Free_Blocks(space) - 1);
    path_map = (struct Path_Map far *)Segment_To_Far_Pointer(Allocate_First_EMM_Block(0x278));
    square_movement_costs = (char (far *)[6][MAP_HEIGHT]
        [MAP_WIDTH])Segment_To_Far_Pointer(Allocate_Next_EMM_Block(0x70A));
    shared_city_area_squares = (char far *)Segment_To_Far_Pointer(Allocate_Next_EMM_Block(0x12D));
    city_area_squares = (char far *)Segment_To_Far_Pointer(Allocate_Next_EMM_Block(0x12D));
    path_cache = (struct Path_Cache_Entry far *)Segment_To_Far_Pointer(Allocate_Next_EMM_Block(0x409));
    hero_stats[0] = (struct Hero_Stats far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1C));
    hero_stats[1] = (struct Hero_Stats far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1B));
    hero_stats[2] = (struct Hero_Stats far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1B));
    hero_stats[3] = (struct Hero_Stats far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1B));
    hero_stats[4] = (struct Hero_Stats far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1B));
    hero_stats[5] = (struct Hero_Stats far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1B));
    unit_list = (struct Overland_Unit far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x7EC));
    battle_unit = (struct Battle_Unit far *)Segment_To_Far_Pointer(Allocate_Far_Space(8));
    magic_nodes = (struct Magic_Node far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x5C));
    wizard_fortresses = (struct Fortress_Site far *)Segment_To_Far_Pointer(Allocate_Far_Space(3));
    tower_sites = (struct Tower_Site far *)Segment_To_Far_Pointer(Allocate_Far_Space(3));
    lair_sites = (struct Lair_Site far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x15F));
    random_events = (struct Random_Events far *)Segment_To_Far_Pointer(Allocate_Far_Space(7));
    player_heroes = (struct Player_Hero far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x25));
    item_list = (struct Item_Record far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1B1));
    premade_items_used = (char far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x11));
    spell_data = (struct Spell_Data far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x1E5));
    unit_picture_buf = Allocate_Far_Space(0x3C);
    music_buf = Allocate_Far_Space(0x15E);
    ai_target_landmass_arcanus = ai_target_landmass_arcanus_buf;
    unused_ai_target_landmass_myrror = ai_target_landmass_myrror_buf;
    ai_landmass_plan_countdown = ai_landmass_plan_countdown_buf;
    unused_8FA6 = unused_B93E;
    unused_8FA8 = unused_B952;
    unused_8FA2 = unused_B966;
    unused_8FA4 = unused_B97A;
    ai_new_landmass_arcanus = ai_new_landmass_arcanus_buf;
    unused_ai_new_landmass_myrror = ai_new_landmass_myrror_buf;
    ai_new_landmass_x_arcanus = ai_new_landmass_x_arcanus_buf;
    unused_ai_new_landmass_x_myrror = ai_new_landmass_x_myrror_buf;
    ai_new_landmass_y_arcanus = ai_new_landmass_y_arcanus_buf;
    unused_ai_new_landmass_y_myrror = ai_new_landmass_y_myrror_buf;
    summoning_circle_countdown = summoning_circle_countdown_buf;
    contxxx_emm_handle = Allocate_EMM_Handle(4, "CONTXXX", 1);
}

