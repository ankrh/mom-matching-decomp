/*
 * Loading the game's pictures, sounds and data tables out of their LBX files: at start-up those
 * kept for the whole game, and then, each time the game moves between the overland screens, the
 * unit view, the group list and combat, the set of pictures that part needs, into picture_space.
 * Also the unit types' gold upkeep, set from their cost.
 */
#include "GLOBALS.H"
/* At start-up: loads the settings file, keeps the LBX files the screens reload in reserved EMM,
   loads the map, main screen and combat panel pictures, the sounds, spells and buildings kept
   for the whole game, and sets the unit types' upkeep. */
void far Load_Game_Resources(void)
{
    Load_Settings_File();
    Load_LBX_To_Reserved_EMM("MAIN.LBX");
    Load_LBX_To_Reserved_EMM("BACKGRND.LBX");
    Load_LBX_To_Reserved_EMM("UNITS1.LBX");
    Load_LBX_To_Reserved_EMM("UNITS2.LBX");
    Load_LBX_To_Reserved_EMM("UNITVIEW.LBX");
    Load_LBX_To_Reserved_EMM("SPECIAL.LBX");
    Load_LBX_To_Reserved_EMM("SPECIAL2.LBX");
    Load_LBX_To_Reserved_EMM("ITEMS.LBX");
    Load_LBX_To_Reserved_EMM("CHRIVER.LBX");
    Load_LBX_To_Reserved_EMM("ITEMISC.LBX");
    Load_LBX_To_Reserved_EMM("CITYSCAP.LBX");
    Load_LBX_To_Reserved_EMM("MAPBACK.LBX");
    Load_LBX_To_Reserved_EMM("CMBMAGIC.LBX");
    Load_LBX_To_Reserved_EMM("CMBTCITY.LBX");
    Load_LBX_To_Reserved_EMM("CITYWALL.LBX");
    Load_Terrain_And_Map_Pictures();
    Empty_Load_Step_1();
    Load_Main_Screen_Pictures();
    Empty_Load_Step_2();
    Empty_Load_Step_3();
    Empty_Load_Step_4();
    Empty_Load_Step_5();
    Load_Combat_Panel_Picture();
    Empty_Load_Step_6();
    Empty_Load_Step_7();
    Empty_Load_Step_8();
    Load_Spell_Data();
    Load_Building_Data();
    Empty_Load_Step_9();
    Load_Interface_Sounds();
    Set_Unit_Type_Upkeep();
}

/* Sets the gold upkeep of every hero and normal unit type from its cost: a hero's (the first
   35 types) is cost / 100, a normal unit's cost / 50. Fantastic units keep their own. */
void far Set_Unit_Type_Upkeep(void)
{
    int unit_type;

    /* Magic Spirit summons the first fantastic unit type */
    for (unit_type = 0; unit_type < spell_data[SPELL_MAGIC_SPIRIT].effect.w; unit_type++) {
        if (unit_type < NUM_HERO_TYPES)
            unit_types[unit_type].upkeep = unit_types[unit_type].cost / 100;
        else
            unit_types[unit_type].upkeep = unit_types[unit_type].cost / 50;
    }
}

/* Loads the overland map's terrain (TERRAIN.LBX, its tiles kept in EMM), the racial unrest table
   (TERRSTAT entry 1, 14 races by 14) and the MAPBACK.LBX pictures of cities, lairs, nodes,
   roads, terrain specials and banners. */
void far Load_Terrain_And_Map_Pictures(void)
{
    int unrest_seg;
    register int i;

    terrain_picture_table = (unsigned char (far *)[2])Segment_To_Far_Pointer(Load_LBX_Entry("TERRAIN.LBX", 1));
    scratch_picture = Allocate_Far_Space(70);
    terrain_minimap_colors = Segment_To_Far_Pointer(Load_LBX_Entry("TERRAIN.LBX", 2));
    terrain_ems_handle = Load_LBX_File_To_EMM("TERRAIN.LBX", 1);
    unrest_seg = Load_LBX_Records("TERRSTAT", 1, 0, 1, 196);
    racial_unrest[0] = Segment_To_Far_Pointer(unrest_seg);
    for (i = 1; i < NUM_RACES; i++)
        racial_unrest[i] = racial_unrest[i - 1] + NUM_RACES;
    for (i = 1; i < 15; i++)
        unexplored_edge_pictures[i] = Load_LBX_Entry("MAPBACK.LBX", i - 1);
    for (i = 0; i < NUM_PLAYERS; i++)
        unit_banner_pictures[i] = Load_LBX_Entry("MAPBACK", i + 14);
    walled_city_picture = Load_LBX_Entry("MAPBACK", 20);
    unwalled_city_picture = Load_LBX_Entry("MAPBACK", 21);
    tower_picture = Load_LBX_Entry("MAPBACK", 69);
    owned_tower_picture = Load_LBX_Entry("MAPBACK", 70);
    lair_pictures[LAIR_MYSTERIOUS_CAVE - LAIR_MYSTERIOUS_CAVE] = Load_LBX_Entry("MAPBACK", 71);
    lair_pictures[LAIR_DUNGEON - LAIR_MYSTERIOUS_CAVE] = Load_LBX_Entry("MAPBACK", 74);
    lair_pictures[LAIR_ANCIENT_TEMPLE - LAIR_MYSTERIOUS_CAVE] = Load_LBX_Entry("MAPBACK", 72);
    lair_pictures[LAIR_ABANDONED_KEEP - LAIR_MYSTERIOUS_CAVE] = Load_LBX_Entry("MAPBACK", 73);
    lair_pictures[LAIR_MONSTER_LAIR - LAIR_MYSTERIOUS_CAVE] = Load_LBX_Entry("MAPBACK", 71);
    lair_pictures[LAIR_RUINS - LAIR_MYSTERIOUS_CAVE] = Load_LBX_Entry("MAPBACK", 74);
    lair_pictures[LAIR_FALLEN_TEMPLE - LAIR_MYSTERIOUS_CAVE] = Load_LBX_Entry("MAPBACK", 75);
    for (i = 1; i < 10; i++)
        terrain_special_pictures[i] = Load_LBX_Entry("MAPBACK", i + 77);
    unused_mud_picture = Load_LBX_Entry("MAPBACK", 76);
    corruption_picture = Load_LBX_Entry("MAPBACK", 77);
    unused_mine_picture = Load_LBX_Entry("MAPBACK", 87);
    unused_lumber_camp_picture = Load_LBX_Entry("MAPBACK", 88);
    unused_road_center_picture = Load_LBX_Entry("MAPBACK", 45);
    for (i = 0; i < 8; i++)
        map_road_pictures[i] = Load_LBX_Entry("MAPBACK", i + 46);
    unused_enchanted_road_center_pic = Load_LBX_Entry("MAPBACK", 54);
    for (i = 0; i < 8; i++)
        map_enchanted_road_pictures[i] = Load_LBX_Entry("MAPBACK", i + 55);
    warped_node_buf = Allocate_Far_Space(24);
    for (i = 0; i < 5; i++)
        node_aura_pictures[i] = Load_LBX_Entry("MAPBACK", i + 63);
    unused_worked_area_picture = Load_LBX_Entry("MAPBACK", 89);
    hunters_lodge_picture = Load_LBX_Entry("MAPBACK", 90);
    nightshade_picture = Load_LBX_Entry("MAPBACK", 91);
    wild_game_picture = Load_LBX_Entry("MAPBACK", 92);
    warped_node_picture = Load_LBX_Entry("MAPBACK", 93);
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_1(void)
{
}

/* Loads the main overland screen's pictures from MAIN.LBX (background, buttons, group panel,
   movement icons, level pips, bottom panels) and the Mirror's background from BACKGRND. */
void far Load_Main_Screen_Pictures(void)
{
    int i;

    main_screen_background_picture = Load_LBX_Entry("MAIN", 0);
    game_button_picture = Load_LBX_Entry("MAIN", 1);
    spells_button_picture = Load_LBX_Entry("MAIN", 2);
    armies_button_picture = Load_LBX_Entry("MAIN", 3);
    cities_button_picture = Load_LBX_Entry("MAIN", 4);
    magic_button_picture = Load_LBX_Entry("MAIN", 5);
    info_button_picture = Load_LBX_Entry("MAIN", 6);
    plane_button_picture = Load_LBX_Entry("MAIN", 7);
    group_done_button_picture = Load_LBX_Entry("MAIN", 8);
    group_patrol_button_picture = Load_LBX_Entry("MAIN", 9);
    group_wait_button_picture = Load_LBX_Entry("MAIN", 10);
    group_build_button_picture = Load_LBX_Entry("MAIN", 11);
    group_purify_button_picture = Load_LBX_Entry("MAIN", 42);
    group_meld_button_picture = Load_LBX_Entry("MAIN", 49);
    group_done_disabled_picture = Load_LBX_Entry("MAIN", 12);
    group_patrol_disabled_picture = Load_LBX_Entry("MAIN", 13);
    group_wait_disabled_picture = Load_LBX_Entry("MAIN", 14);
    group_build_disabled_picture = Load_LBX_Entry("MAIN", 15);
    group_purify_disabled_picture = Load_LBX_Entry("MAIN", 43);
    white_medal_picture = Load_LBX_Entry("MAIN", 51);
    gold_medal_picture = Load_LBX_Entry("MAIN", 52);
    red_medal_picture = Load_LBX_Entry("MAIN", 53);
    magic_weapon_picture = Load_LBX_Entry("MAIN", 54);
    mithril_weapon_picture = Load_LBX_Entry("MAIN", 55);
    adamantium_weapon_picture = Load_LBX_Entry("MAIN", 56);
    move_icon_pictures[MOVE_ICON_SAILING] = Load_LBX_Entry("MAIN", 18);
    move_icon_pictures[MOVE_ICON_SWIMMING] = Load_LBX_Entry("MAIN", 19);
    move_icon_pictures[MOVE_ICON_MOUNTAINEER] = Load_LBX_Entry("MAIN", 20);
    move_icon_pictures[MOVE_ICON_FORESTER] = Load_LBX_Entry("MAIN", 21);
    move_icon_pictures[MOVE_ICON_FLYING] = Load_LBX_Entry("MAIN", 22);
    move_icon_pictures[MOVE_ICON_PATH_FINDING] = Load_LBX_Entry("MAIN", 23);
    move_icon_pictures[MOVE_ICON_PLANAR_TRAVEL] = Load_LBX_Entry("MAIN", 36);
    move_icon_pictures[MOVE_ICON_WIND_WALKING] = Load_LBX_Entry("MAIN", 37);
    move_icon_pictures[MOVE_ICON_WALKING] = Load_LBX_Entry("MAIN", 38);
    for (i = 0; i < MAX_STACK_UNITS; i++)
        group_unit_backdrop_pictures[i] = Load_LBX_Entry("MAIN", i + 24);
    next_turn_pressed_picture = Load_LBX_Entry("MAIN", 58);
    income_panel_picture = Load_LBX_Entry("MAIN", 34);
    next_turn_panel_picture = Load_LBX_Entry("MAIN", 35);
    casting_panel_picture = Load_LBX_Entry("MAIN", 40);
    panel_cancel_button_picture = Load_LBX_Entry("MAIN", 41);
    cancel_panel_picture = Load_LBX_Entry("MAIN", 47);
    bottom_panel_backdrop_picture = Load_LBX_Entry("MAIN", 44);
    road_building_panel_picture = Load_LBX_Entry("MAIN", 45);
    panel_ok_button_picture = Load_LBX_Entry("MAIN", 46);
    ok_cancel_panel_picture = Load_LBX_Entry("MAIN", 48);
    surveyor_panel_picture = Load_LBX_Entry("MAIN", 57);
    mirror_background_picture = Load_LBX_Entry("BACKGRND", 4);
    path_marker_picture = Load_LBX_Entry("MAIN", 50);
    for (i = 0; i < 6; i++)
        unused_event_icon_pictures[i] = Load_LBX_Entry("MAIN", i + 59);
}

/* Loads into picture_space the city screen's BACKGRND.LBX pictures: its background and buttons,
   the townsfolk and resource icons, the outpost view, the treasure box and the shared square. */
void far Load_City_Screen_Pictures(void)
{
    int i;

    city_screen_background_picture = Append_LBX_Entry_To_Space("BACKGRND", 6, picture_space);
    city_buy_button_picture = Append_LBX_Entry_To_Space("BACKGRND", 7, picture_space);
    city_change_button_picture = Append_LBX_Entry_To_Space("BACKGRND", 8, picture_space);
    city_ok_button_picture = Append_LBX_Entry_To_Space("BACKGRND", 9, picture_space);
    building_backdrop_picture = Append_LBX_Entry_To_Space("BACKGRND", 10, picture_space);
    production_empty_picture = Append_LBX_Entry_To_Space("BACKGRND", 11, picture_space);
    production_filled_picture = Append_LBX_Entry_To_Space("BACKGRND", 12, picture_space);
    production_note_backdrop_picture = Append_LBX_Entry_To_Space("BACKGRND", 13, picture_space);
    city_buy_disabled_picture = Append_LBX_Entry_To_Space("BACKGRND", 14, picture_space);
    city_spells_up_arrow_picture = Append_LBX_Entry_To_Space("BACKGRND", 15, picture_space);
    city_spells_down_arrow_picture = Append_LBX_Entry_To_Space("BACKGRND", 16, picture_space);
    blank_button_picture = Append_LBX_Entry_To_Space("BACKGRND", 24, picture_space);
    for (i = 0; i < NUM_RACES; i++)
        worker_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 45, picture_space);
    for (i = 0; i < NUM_RACES; i++)
        farmer_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 59, picture_space);
    for (i = 0; i < NUM_RACES; i++)
        rebel_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 74, picture_space);
    for (i = 0; i < 5; i++)
        resource_one_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 40, picture_space);
    food_deficit_one_picture = Append_LBX_Entry_To_Space("BACKGRND", 94, picture_space);
    for (i = 0; i < 6; i++)
        resource_ten_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 88, picture_space);
    food_deficit_ten_picture = Append_LBX_Entry_To_Space("BACKGRND", 95, picture_space);
    outpost_background_picture = Append_LBX_Entry_To_Space("BACKGRND", 32, picture_space);
    name_dialog_picture = Append_LBX_Entry_To_Space("BACKGRND", 33, picture_space);
    for (i = 0; i < 3; i++)
        outpost_full_house_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 34, picture_space);
    for (i = 0; i < 3; i++)
        outpost_empty_house_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 37, picture_space);
    treasure_box_top_picture = Append_LBX_Entry_To_Space("BACKGRND", 25, picture_space);
    treasure_box_yes_no_picture = Append_LBX_Entry_To_Space("BACKGRND", 26, picture_space);
    treasure_box_bottom_picture = Append_LBX_Entry_To_Space("BACKGRND", 27, picture_space);
    shared_square_picture = Append_LBX_Entry_To_Space("BACKGRND", 0, picture_space);
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_4(void)
{
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_2(void)
{
}

/* Empty, and called nowhere. */
void far Unused_Load_Step(void)
{
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_3(void)
{
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_5(void)
{
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_6(void)
{
}

/* Loads the warning sound (SOUNDFX.LBX entry 0) and the button click sound (entry 2). */
void far Load_Interface_Sounds(void)
{
    warning_sound = Load_LBX_Entry("SOUNDFX", SOUND_WARNING);
    button_click_sound = Load_LBX_Entry("SOUNDFX", SOUND_BUTTON_CLICK);
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_7(void)
{
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_8(void)
{
}

/* Loads the 215 spell records (36 bytes each) of SPELLDAT.LBX entry 0 into spell_data. */
void far Load_Spell_Data(void)
{
    spell_data = Segment_To_Far_Pointer(Load_LBX_Records("SPELLDAT.LBX", 0, 0, NUM_SPELLS, sizeof(struct Spell_Data)));
}

/* Loads the 36 building records (52 bytes each) of BUILDDAT.LBX entry 0 into building_data. */
void far Load_Building_Data(void)
{
    building_data = Segment_To_Far_Pointer(Load_LBX_Records("BUILDDAT.LBX", 0, 0, NUM_BUILDINGS,
        sizeof(struct Building_Type)));
}

/* Empty: one of Load_Game_Resources's loading steps, left with no body. */
void far Empty_Load_Step_9(void)
{
}

/* Loads the panel drawn along the bottom of the combat screen (BACKGRND.LBX entry 3). */
void far Load_Combat_Panel_Picture(void)
{
    combat_panel_picture = Load_LBX_Entry("BACKGRND", 3);
}

/* Frees every picture loaded into picture_space, leaving it empty for the next screen's pictures. */
void far Clear_Picture_Space(void)
{
    Allocate_First_Space_Block(picture_space, 1);
}

/* Frees everything allocated from world_data_rest_block, the rest of world_data_space; nothing calls it. */
void far Unused_Clear_World_Rest_Block(void)
{
    Allocate_First_Space_Block(world_data_rest_block, 1);
}

/* Loads into picture_space each unit type's picture: the first 120 from UNITS1.LBX, the other 78
   from UNITS2.LBX. */
void far Load_Unit_Pictures(void)
{
    int unit_type;

    for (unit_type = 0; unit_type < UNITS1_PICTURES; unit_type++)
        unit_types[unit_type].picture = Append_LBX_Entry_To_Space("UNITS1", unit_type, picture_space);
    for (unit_type = UNITS1_PICTURES; unit_type < NUM_UNIT_TYPES; unit_type++)
        unit_types[unit_type].picture = Append_LBX_Entry_To_Space("UNITS2", unit_type - UNITS1_PICTURES, picture_space);
}

/* Loads into picture_space the combat map's pictures: missiles and the vortex (CMBMAGIC.LBX),
   city, lair and node scenery, roads, water and hits (CMBTCITY, CHRIVER), walls (CITYWALL) and
   the combat spells' effects. */
void far Load_Combat_Map_Pictures(void)
{
    register int i;
    int j;

    for (i = 0; i < NUM_MISSILE_PICTURES; i++)
        for (j = 0; j < NUM_FACINGS; j++)
            missile_pictures[i][j] = Append_LBX_Entry_To_Space("CMBMAGIC", i * NUM_FACINGS + j, picture_space);
    vortex_picture = Append_LBX_Entry_To_Space("CMBMAGIC", 120, picture_space);
    for (i = 0; i < 5; i++)
        hit_pictures[i + 1] = Append_LBX_Entry_To_Space("CMBTCITY", i + 24, picture_space);
    unused_damage_picture = Append_LBX_Entry_To_Space("CMBTCITY", 119, picture_space);
    tile_spell_animation = Append_LBX_Entry_To_Space("CMBTCITY", 120, picture_space);
    for (i = 0; i < 15; i++)
        combat_house_pictures[i] = Append_LBX_Entry_To_Space("CMBTCITY", i + 2, picture_space);
    combat_fortress_picture = Append_LBX_Entry_To_Space("CMBTCITY", 17, picture_space);
    combat_outpost_picture = Append_LBX_Entry_To_Space("CMBTCITY", 18, picture_space);
    combat_cave_picture = Append_LBX_Entry_To_Space("CMBTCITY", 19, picture_space);
    combat_tower_picture = Append_LBX_Entry_To_Space("CMBTCITY", 20, picture_space);
    combat_ruins_picture = Append_LBX_Entry_To_Space("CMBTCITY", 21, picture_space);
    combat_abandoned_keep_picture = Append_LBX_Entry_To_Space("CMBTCITY", 22, picture_space);
    combat_ancient_temple_picture = Append_LBX_Entry_To_Space("CMBTCITY", 23, picture_space);
    combat_city_ground_picture = Append_LBX_Entry_To_Space("CMBTCITY", 0, picture_space);
    combat_outpost_ground_picture = Append_LBX_Entry_To_Space("CMBTCITY", 1, picture_space);
    combat_fallen_temple_picture = Append_LBX_Entry_To_Space("CMBTCITY", 121, picture_space);
    combat_nature_node_picture = Append_LBX_Entry_To_Space("CMBTCITY", 65, picture_space);
    combat_sorcery_node_picture = Append_LBX_Entry_To_Space("CMBTCITY", 66, picture_space);
    mouse_tile_cursor_picture = Append_LBX_Entry_To_Space("CMBTCITY", 67, picture_space);
    active_tile_cursor_picture = Append_LBX_Entry_To_Space("CMBTCITY", 68, picture_space);
    mud_picture = Append_LBX_Entry_To_Space("CMBTCITY", 118, picture_space);
    floating_island_picture = Append_LBX_Entry_To_Space("CMBTCITY", 117, picture_space);
    flying_fortress_pictures[0] = Append_LBX_Entry_To_Space("CMBTCITY", 113, picture_space);
    for (i = 0; i < 4; i++)
        arcanus_ocean_pictures[i] = Append_LBX_Entry_To_Space("CMBTCITY", i + 109, picture_space);
    for (i = 0; i < 28; i++)
        road_pictures[i] = Append_LBX_Entry_To_Space("CMBTCITY", i + 69, picture_space);
    for (i = 0; i < 12; i++)
        arcanus_river_pictures[i] = Append_LBX_Entry_To_Space("CMBTCITY", i + 97, picture_space);
    for (i = 0; i < 12; i++)
        myrror_river_pictures[i] = Append_LBX_Entry_To_Space("CHRIVER", i, picture_space);
    for (i = 0; i < 4; i++)
        myrror_ocean_pictures[i] = Append_LBX_Entry_To_Space("CHRIVER", i + 12, picture_space);
    for (i = 0; i < 9; i++)
        combat_chaos_node_pictures[i] = Append_LBX_Entry_To_Space("CHRIVER", i + 24, picture_space);
    for (i = 0; i < NUM_WALL_SECTIONS; i++)
        combat_wall_of_fire_pictures[i] = Append_LBX_Entry_To_Space("CITYWALL", i + 36, picture_space);
    for (i = 0; i < NUM_WALL_SECTIONS; i++)
        combat_wall_of_darkness_pictures[i] = Append_LBX_Entry_To_Space("CITYWALL", i + 50, picture_space);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 12; j++)
            combat_city_walls_pictures[i][j] = Append_LBX_Entry_To_Space("CITYWALL", i * 12 + j, picture_space);
    for (i = 0; i < 8; i++)
        combat_spell_pictures[i] = Append_LBX_Entry_To_Space("CHRIVER", i + 16, picture_space);
}

/* Empty, and called nowhere. */
void far Unused_Picture_Load_Step_1(void)
{
}

/* Loads into picture_space the city view's CITYSCAP.LBX pictures: its backdrops by plane and
   terrain, the buildings, houses, trees and rocks and the city spells' looks; also the unit
   backdrops (the water one from UNITVIEW) and the gold deficit icon (BACKGRND). */
void far Load_City_View_Pictures(void)
{
    int i, j;

    arcanus_city_backdrop_picture = Append_LBX_Entry_To_Space("CITYSCAP", 0, picture_space);
    small_flying_fortress_picture = Append_LBX_Entry_To_Space("CITYSCAP", 87, picture_space);
    small_gaias_blessing_picture = Append_LBX_Entry_To_Space("CITYSCAP", 90, picture_space);
    unused_living_lands_picture = Append_LBX_Entry_To_Space("CITYSCAP", 89, picture_space);
    small_cursed_lands_picture = Append_LBX_Entry_To_Space("CITYSCAP", 86, picture_space);
    arcanus_city_river_picture = Append_LBX_Entry_To_Space("CITYSCAP", 3, picture_space);
    arcanus_city_ocean_picture = Append_LBX_Entry_To_Space("CITYSCAP", 4, picture_space);
    arcanus_city_hills_picture = Append_LBX_Entry_To_Space("CITYSCAP", 1, picture_space);
    arcanus_city_mountain_picture = Append_LBX_Entry_To_Space("CITYSCAP", 2, picture_space);
    arcanus_cloud_of_shadow_picture = Append_LBX_Entry_To_Space("CITYSCAP", 91, picture_space);
    arcanus_heavenly_light_picture = Append_LBX_Entry_To_Space("CITYSCAP", 93, picture_space);
    arcanus_chaos_rift_picture = Append_LBX_Entry_To_Space("CITYSCAP", 92, picture_space);
    small_famine_picture = Append_LBX_Entry_To_Space("CITYSCAP", 88, picture_space);
    arcanus_city_plains_picture = Append_LBX_Entry_To_Space("CITYSCAP", 7, picture_space);
    myrror_city_backdrop_picture = Append_LBX_Entry_To_Space("CITYSCAP", 8, picture_space);
    myrror_city_hills_picture = Append_LBX_Entry_To_Space("CITYSCAP", 9, picture_space);
    myrror_city_mountain_picture = Append_LBX_Entry_To_Space("CITYSCAP", 10, picture_space);
    myrror_city_plains_picture = Append_LBX_Entry_To_Space("CITYSCAP", 11, picture_space);
    myrror_heavenly_light_picture = Append_LBX_Entry_To_Space("CITYSCAP", 113, picture_space);
    myrror_cloud_of_shadow_picture = Append_LBX_Entry_To_Space("CITYSCAP", 111, picture_space);
    myrror_chaos_rift_picture = Append_LBX_Entry_To_Space("CITYSCAP", 112, picture_space);
    myrror_city_river_picture = Append_LBX_Entry_To_Space("CITYSCAP", 115, picture_space);
    myrror_city_ocean_picture = Append_LBX_Entry_To_Space("CITYSCAP", 116, picture_space);
    death_ward_picture = Append_LBX_Entry_To_Space("CITYSCAP", 94, picture_space);
    chaos_ward_picture = Append_LBX_Entry_To_Space("CITYSCAP", 95, picture_space);
    nature_ward_picture = Append_LBX_Entry_To_Space("CITYSCAP", 98, picture_space);
    life_ward_picture = Append_LBX_Entry_To_Space("CITYSCAP", 96, picture_space);
    sorcery_ward_picture = Append_LBX_Entry_To_Space("CITYSCAP", 97, picture_space);
    natures_eye_picture = Append_LBX_Entry_To_Space("CITYSCAP", 99, picture_space);
    inspirations_picture = Append_LBX_Entry_To_Space("CITYSCAP", 100, picture_space);
    prosperity_picture = Append_LBX_Entry_To_Space("CITYSCAP", 101, picture_space);
    consecration_picture = Append_LBX_Entry_To_Space("CITYSCAP", 102, picture_space);
    wall_of_fire_picture = Append_LBX_Entry_To_Space("CITYSCAP", 77, picture_space);
    wall_of_darkness_picture = Append_LBX_Entry_To_Space("CITYSCAP", 79, picture_space);
    for (i = BUILDING_BARRACKS; i <= BUILDING_FARMERS_MARKET; i++)
        building_pictures[i] = Append_LBX_Entry_To_Space("CITYSCAP", i + 42, picture_space);
    building_pictures[BUILDING_FORESTERS_GUILD] = Append_LBX_Entry_To_Space("CITYSCAP", 78, picture_space);
    for (i = BUILDING_BUILDERS_HALL; i <= BUILDING_MINERS_GUILD; i++)
        building_pictures[i] = Append_LBX_Entry_To_Space("CITYSCAP", i + 41, picture_space);
    city_ground_picture = Append_LBX_Entry_To_Space("CITYSCAP", 5, picture_space);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 5; j++)
            city_house_pictures[i][j] = Append_LBX_Entry_To_Space("CITYSCAP", i * 5 + j + 25, picture_space);
    for (i = 0; i < 3; i++)
        city_tree_pictures[i] = Append_LBX_Entry_To_Space("CITYSCAP", i + 19, picture_space);
    for (i = 0; i < 3; i++)
        city_rock_pictures[i] = Append_LBX_Entry_To_Space("CITYSCAP", i + 22, picture_space);
    summoning_circle_picture = Append_LBX_Entry_To_Space("CITYSCAP", 6, picture_space);
    earth_gate_picture = Append_LBX_Entry_To_Space("CITYSCAP", 83, picture_space);
    stream_of_life_picture = Append_LBX_Entry_To_Space("CITYSCAP", 84, picture_space);
    astral_gate_picture = Append_LBX_Entry_To_Space("CITYSCAP", 85, picture_space);
    altar_of_battle_picture = Append_LBX_Entry_To_Space("CITYSCAP", 12, picture_space);
    dark_rituals_picture = Append_LBX_Entry_To_Space("CITYSCAP", 81, picture_space);
    evil_presence_picture = Append_LBX_Entry_To_Space("CITYSCAP", 82, picture_space);
    city_walls_picture = Append_LBX_Entry_To_Space("CITYSCAP", 76, picture_space);
    fortress_picture = Append_LBX_Entry_To_Space("CITYSCAP", 40, picture_space);
    building_pictures[36] = Append_LBX_Entry_To_Space("CITYSCAP", 41, picture_space);
    building_pictures[37] = Append_LBX_Entry_To_Space("CITYSCAP", 42, picture_space);
    building_pictures[38] = Append_LBX_Entry_To_Space("CITYSCAP", 43, picture_space);
    building_pictures[39] = Append_LBX_Entry_To_Space("CITYSCAP", 44, picture_space);
    unit_water_backdrop = Append_LBX_Entry_To_Space("UNITVIEW", 34, picture_space);
    unit_land_backdrop = Append_LBX_Entry_To_Space("CITYSCAP", 103, picture_space);
    building_pictures[35] = Append_LBX_Entry_To_Space("CITYSCAP", 104, picture_space);
    for (i = 0; i < 4; i++)
        sold_building_pictures[i] = Append_LBX_Entry_To_Space("CITYSCAP", i + 105, picture_space);
    horizontal_mask_picture = Append_LBX_Entry_To_Space("CITYSCAP", 109, picture_space);
    unused_vertical_mask_picture = Append_LBX_Entry_To_Space("CITYSCAP", 110, picture_space);
    city_walls_build_picture = Append_LBX_Entry_To_Space("CITYSCAP", 114, picture_space);
    gold_deficit_one_picture = Append_LBX_Entry_To_Space("BACKGRND", 73, picture_space);
}

/* Empty: Clear_Pictures_For_Diplomacy's only loading step after Clear_Picture_Space, left with no body. */
void far Empty_Diplomacy_Load_Step(void)
{
}

/* Loads into picture_space the unit view's pictures: the ability icons (SPECIAL.LBX, SPECIAL2),
   its background, stat icons and frames (UNITVIEW), and the build screen's rows and resource icons. */
void far Load_Unit_View_Pictures(void)
{
    register int i;

    for (i = 0; i < ICON_FIRST_SPECIAL2; i++)
        ability_icon_pictures[i] = Append_LBX_Entry_To_Space("SPECIAL", i, picture_space);
    /* LATENT BUG: loading the unit view's pictures loses the diplomacy screen's portrait frame. SPECIAL2's
       34th picture lands past the end of ability_icon_pictures, on portrait_frame_picture; every
       screen that draws the frame loads it again first. */
    for (i = 0; i < 34; i++)
        ability_icon_pictures[i + ICON_FIRST_SPECIAL2] = Append_LBX_Entry_To_Space("SPECIAL2", i, picture_space);
    build_view_background_picture = Append_LBX_Entry_To_Space("UNITVIEW", 0, picture_space);
    unit_view_background_picture = Append_LBX_Entry_To_Space("UNITVIEW", 1, picture_space);
    unit_view_button_panel_picture = Append_LBX_Entry_To_Space("UNITVIEW", 2, picture_space);
    ability_up_arrow_picture = Append_LBX_Entry_To_Space("UNITVIEW", 3, picture_space);
    ability_down_arrow_picture = Append_LBX_Entry_To_Space("UNITVIEW", 4, picture_space);
    for (i = 0; i < 8; i++)
        ability_frame_pictures[i] = Append_LBX_Entry_To_Space("UNITVIEW", i + 5, picture_space);
    for (i = 0; i < 15; i++)
        stat_icon_pictures[i] = Append_LBX_Entry_To_Space("UNITVIEW", i + 13, picture_space);
    for (i = 0; i < 15; i++)
        bonus_stat_icon_pictures[i] = Append_LBX_Entry_To_Space("UNITVIEW", i + 35, picture_space);
    group_list_top_picture = Append_LBX_Entry_To_Space("UNITVIEW", 28, picture_space);
    group_list_bottom_picture = Append_LBX_Entry_To_Space("UNITVIEW", 29, picture_space);
    unused_build_view_panel_picture = Append_LBX_Entry_To_Space("UNITVIEW", 30, picture_space);
    blank_button_picture = Append_LBX_Entry_To_Space("BACKGRND", 24, picture_space);
    gold_deficit_one_picture = Append_LBX_Entry_To_Space("BACKGRND", 73, picture_space);
    maintenance_gold_picture = Append_LBX_Entry_To_Space("BACKGRND", 42, picture_space);
    build_building_row_picture = Append_LBX_Entry_To_Space("UNITVIEW", 31, picture_space);
    build_unit_row_picture = Append_LBX_Entry_To_Space("UNITVIEW", 32, picture_space);
    hero_portrait_frame_picture = Append_LBX_Entry_To_Space("UNITVIEW", 33, picture_space);
    unit_water_backdrop = Append_LBX_Entry_To_Space("UNITVIEW", 34, picture_space);
    unit_land_backdrop = Append_LBX_Entry_To_Space("CITYSCAP", 103, picture_space);
    for (i = 0; i < 5; i++)
        resource_one_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 40, picture_space);
    food_deficit_one_picture = Append_LBX_Entry_To_Space("BACKGRND", 94, picture_space);
    for (i = 0; i < 6; i++)
        resource_ten_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 88, picture_space);
    food_deficit_ten_picture = Append_LBX_Entry_To_Space("BACKGRND", 95, picture_space);
}

/* Loads into picture_space the items' pictures (ITEMS.LBX) and the ITEMISC.LBX pictures: the
   hero's item slots, the item popup's background and row marker, the Merging icon and others. */
void far Load_Item_Pictures(void)
{
    int i;

    for (i = 0; i < NUM_ITEM_PICTURES; i++)
        item_pictures[i] = Append_LBX_Entry_To_Space("ITEMS", i, picture_space);
    for (i = 0; i < 19; i++)
        item_power_pictures[i] = Append_LBX_Entry_To_Space("ITEMISC", i, picture_space);
    item_power_pictures[19] = Append_LBX_Entry_To_Space("ITEMISC", 33, picture_space);
    item_power_pictures[20] = Append_LBX_Entry_To_Space("ITEMISC", 34, picture_space);
    item_power_pictures[21] = Append_LBX_Entry_To_Space("ITEMISC", 35, picture_space);
    item_slot_pictures[ITEM_SLOT_SWORD - 1] = Append_LBX_Entry_To_Space("ITEMISC", 19, picture_space);
    item_slot_pictures[ITEM_SLOT_BOW - 1] = Append_LBX_Entry_To_Space("ITEMISC", 20, picture_space);
    item_slot_pictures[ITEM_SLOT_SWORD_OR_STAVE - 1] = Append_LBX_Entry_To_Space("ITEMISC", 21, picture_space);
    item_slot_pictures[ITEM_SLOT_STAVE - 1] = Append_LBX_Entry_To_Space("ITEMISC", 22, picture_space);
    item_slot_pictures[ITEM_SLOT_ARMOR - 1] = Append_LBX_Entry_To_Space("ITEMISC", 24, picture_space);
    item_slot_pictures[ITEM_SLOT_MISC - 1] = Append_LBX_Entry_To_Space("ITEMISC", 23, picture_space);
    item_popup_background_picture = Append_LBX_Entry_To_Space("ITEMISC", 25, picture_space);
    row_marker_picture = Append_LBX_Entry_To_Space("ITEMISC", 26, picture_space);
    unit_view_item_slot_pictures[ITEM_SLOT_SWORD - 1] = Append_LBX_Entry_To_Space("ITEMISC", 27, picture_space);
    unit_view_item_slot_pictures[ITEM_SLOT_BOW - 1] = Append_LBX_Entry_To_Space("ITEMISC", 28, picture_space);
    unit_view_item_slot_pictures[ITEM_SLOT_SWORD_OR_STAVE - 1] =
        Append_LBX_Entry_To_Space("ITEMISC", 29, picture_space);
    unit_view_item_slot_pictures[ITEM_SLOT_STAVE - 1] = Append_LBX_Entry_To_Space("ITEMISC", 30, picture_space);
    unit_view_item_slot_pictures[ITEM_SLOT_ARMOR - 1] = Append_LBX_Entry_To_Space("ITEMISC", 32, picture_space);
    unit_view_item_slot_pictures[ITEM_SLOT_MISC - 1] = Append_LBX_Entry_To_Space("ITEMISC", 31, picture_space);
}

/* Loads into picture_space the spell book's pictures (SPECIAL2.LBX entries 34-43): the book, its
   page arrows, the realm bar segments and the page. */
void far Load_Spell_Book_Pictures(void)
{
    int i;

    spell_book_picture = Append_LBX_Entry_To_Space("special2", 34, picture_space);
    spell_screen_pictures[SPELL_SCREEN_BOOK_LEFT] = Append_LBX_Entry_To_Space("special2", 35, picture_space);
    spell_screen_pictures[SPELL_SCREEN_BOOK_RIGHT] = Append_LBX_Entry_To_Space("special2", 36, picture_space);
    for (i = 0; i <= 5; i++)
        spell_screen_pictures[i] = Append_LBX_Entry_To_Space("special2", i + 37, picture_space);
    spell_book_page_picture = Append_LBX_Entry_To_Space("special2", 43, picture_space);
}

/* Empties picture_space and loads the overland screens' pictures into it: the units, the items,
   the city view and city screen, and the spell book. */
void far Load_Pictures_For_Overland(void)
{
    Clear_Picture_Space();
    Load_Unit_Pictures();
    Load_Item_Pictures();
    Load_City_View_Pictures();
    Load_City_Screen_Pictures();
    Load_Spell_Book_Pictures();
}

/* Empties picture_space and loads the unit view's pictures into it, with the items and the city
   view, for the unit view, the build screen, a hero's level-up and the hero and mercenary offers. */
void far Load_Pictures_For_Unit_View(void)
{
    Clear_Picture_Space();
    Load_Unit_View_Pictures();
    Load_Item_Pictures();
    Load_City_View_Pictures();
}

/* Empties picture_space and loads the units' and the unit view's pictures into it, for the list
   of the units on a square. */
void far Load_Pictures_For_Group_List(void)
{
    Clear_Picture_Space();
    Load_Unit_Pictures();
    Load_Unit_View_Pictures();
}

/* Frees the pictures in picture_space for the diplomacy screen, which loads its own into other
   spaces; its loading step, Empty_Diplomacy_Load_Step, is empty. */
void far Clear_Pictures_For_Diplomacy(void)
{
    Clear_Picture_Space();
    Empty_Diplomacy_Load_Step();
}

/* Empties picture_space and loads the combat map's and the spell book's pictures into it. */
void far Load_Pictures_For_Combat(void)
{
    Clear_Picture_Space();
    Load_Combat_Map_Pictures();
    Load_Spell_Book_Pictures();
}
