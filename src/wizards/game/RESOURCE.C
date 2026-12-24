/*
 * Loading the game's pictures, sounds and data tables out of their LBX files: at start-up those
 * kept for the whole game, and then, each time the game moves between the overland screens, the
 * unit view, the group list and combat, the set of pictures that part needs, into picture_space.
 * Also the unit types' gold upkeep, set from their cost.
 */
#include "GLOBALS.H"
int item_pictures[116];
struct Battle_Unit far *battle_unit;
struct Battle_Unit far *battle_units;
signed char far *combat_wide_enchantments; /* 30 bytes: [2n] cast by the attacker, [2n + 1] by the defender;
                                              > 0 in effect */
struct Hero_Stats far *hero_stats[6];
int opponent_fled; /* 1 when the computer's side fled */
int combat_stat_icons[18];
int wall_spell_frame;
int wall_spell_animating; /* 1 while a wall spell's animation plays */
struct Combat_Map far *combat_map;
int active_tile_y;
int active_tile_x;
int active_tile_shown;
int mouse_tile_y;
int mouse_tile_x;
int mouse_tile_shown;
int combat_target_type; /* a COMBAT_TARGET_ constant */
int combat_target_idx; /* city_list index (city) or lair_sites index (lair) */
char unused_9288[12];
int defender_spell_threat;
int attacker_spell_threat;
int defender_realm_strength[5]; /* per realm, percent of the defender's units' strength */
int attacker_realm_strength[5]; /* per realm, percent of the attacker's units' strength */
int defender_spell_realms; /* bit 1 << realm per realm of the defender's affordable combat spells */
int attacker_spell_realms; /* bit 1 << realm per realm of the attacker's affordable combat spells */
struct City_View_Area far *city_view_areas;
int num_city_view_areas;
int unit_land_backdrop;
int building_pictures[40]; /* by building type; 36 trade goods, 37 + house_type housing */
int fortress_picture;
int city_walls_picture;
int altar_of_battle_picture;
int evil_presence_picture;
int dark_rituals_picture;
int astral_gate_picture;
int stream_of_life_picture;
int earth_gate_picture;
int city_rock_pictures[3]; /* [0] the summoning circle, [1] .. [3] rocks */
int city_tree_pictures[3]; /* [1] .. [3] */
int city_house_pictures[3][5]; /* [house_type][1] .. [5] */
char unused_9342[2]; /* takes city_house_pictures[2][5], written past that table's end */
int city_ground_picture; /* frame 0 Cursed Lands, 1 Flying Fortress, 2 Famine, 3 Gaia's Blessing, 4 none */
int wall_of_darkness_picture;
char unused_9348[2];
int wall_of_fire_picture;
int consecration_picture;
int prosperity_picture;
int inspirations_picture;
int natures_eye_picture;
int sorcery_ward_picture;
int life_ward_picture;
int nature_ward_picture;
int chaos_ward_picture;
int death_ward_picture;
int small_famine_picture;
int arcanus_chaos_rift_picture;
int arcanus_heavenly_light_picture;
int arcanus_cloud_of_shadow_picture;
int arcanus_city_mountain_picture;
int arcanus_city_hills_picture;
int arcanus_city_ocean_picture;
int arcanus_city_river_picture;
int small_cursed_lands_picture;
int unused_small_city_spell_picture; /* CITYSCAP 89, loaded with the small city spell pictures; nothing draws it */
int small_gaias_blessing_picture;
int small_flying_fortress_picture;
int arcanus_city_backdrop_picture; /* frame city_ground_frame in the city view, 0 in the small view */
int myrror_city_river_picture;
int myrror_city_ocean_picture;
int arcanus_city_plains_picture; /* with no Mountain or Hills beside the city */
int myrror_chaos_rift_picture;
int myrror_cloud_of_shadow_picture;
int myrror_heavenly_light_picture;
int myrror_city_plains_picture; /* with no Mountain or Hills beside the city */
int myrror_city_mountain_picture;
int myrror_city_hills_picture;
int myrror_city_backdrop_picture; /* frame city_ground_frame */
struct Building_Type far *building_data;
int music_buf;
char far *square_visible_myrror;
char far *square_visible_arcanus;
int combat_tile_pictures[55]; /* by combat_map tile, 0 .. 0x2F loaded */
int notice_realm_pictures[6];
int button_click_sound;
char unused_9416[4];
int game_warning_sound;
char unused_flag_40_square_plane[5];
char unused_flag_40_square_y[5];
char unused_flag_40_square_x[6];
int num_flag_40_squares;
int unused_main_pictures[6]; /* MAIN 59 .. 64, loaded with the main screen's pictures; nothing draws them */
int sold_building_pictures[4]; /* by building_data shape */
int group_blink_frame; /* 0 .. 7, the active group drawn at 4 .. 7; -1 drawn steadily, -2 not drawn */
int all_units_moved; /* 1 when the player has no unit left to move */
int group_newly_selected; /* 1 until a click on a unit of the newly selected group deselects the others */
int research_spell_book_page;
int casting_spell_book_page;
int combat_spell_book_page;
char unused_944E[4];
int spell_book_page_picture;
int realm_bar_segment_pictures[6]; /* by realm; [8] .. [11], past its end, the page arrows */
int spell_book_screen_picture;
char unused_9462[6];
int spell_book_right_arrow_picture; /* realm_bar_segment_pictures[10] */
int spell_book_left_arrow_picture; /* realm_bar_segment_pictures[11] */
int city_spell_view_picture;
int spell_book_picture; /* the two-page book of the casting and item-making spell lists */
int report_scroll_bottom_picture;
char unused_9472[12];
int mana_locked; /* 1 when the player has locked the mana slider */
int research_locked; /* 1 when the player has locked the research slider */
int skill_locked; /* 1 when the player has locked the skill slider */
int alchemy_mana_to_gold_picture;
int alchemy_bar_picture;
int alchemy_to_gold_button_picture;
int alchemy_to_mana_button_picture;
int alchemy_cancel_button_picture;
int alchemy_ok_button_picture;
char unused_9490[4];
int alchemy_slider_picture;
int alchemy_panel_picture;
int blank_button_picture; /* blank button the label is printed on */
int build_unit_row_picture;
int build_building_row_picture;
int city_view_background_picture;
int resource_ten_pictures[5]; /* each worth 10, by resource: 0 food, 1 production, 2 gold, 3 power, 4
                                 research; [5], past its end, is gold_deficit_ten_picture */
int gold_deficit_ten_picture;
int food_deficit_ten_picture;
int rebel_pictures[14]; /* by race */
int farmer_pictures[14]; /* by race */
int resource_one_pictures[5]; /* each worth 1, by resource as resource_ten_pictures */
int food_deficit_one_picture;
int worker_pictures[14]; /* by race */
int cities_screen_ok_button_picture;
int cities_screen_down_arrow_picture;
int cities_screen_up_arrow_picture;
int cities_screen_background_picture;
int next_turn_pressed_picture;
int surveyor_panel_picture;
int ok_cancel_panel_picture;
int road_building_panel_picture;
int panel_ok_button_picture;
char unused_9520[2];
int bottom_panel_backdrop_picture;
int cancel_panel_picture;
int panel_cancel_button_picture;
int casting_panel_picture;
char unused_952A[2];
int next_turn_panel_picture;
int income_panel_picture;
int outpost_empty_house_pictures[3]; /* by house_type; drawn for each of the 10 places past population_tens */
int outpost_full_house_pictures[3]; /* by house_type; drawn for each population_tens */
int name_dialog_picture;
int outpost_background_picture;
int unit_view_button_panel_picture;
char unused_9542[6];
int unused_unit_view_picture; /* UNITVIEW 30, loaded with the unit view's pictures; nothing draws it */
int spell_book_pictures[18]; /* [realm * 3 + 0 .. 2], three looks per realm */
int mirror_background_picture;
int army_list_ok_button_picture;
int army_list_info_button_picture;
int army_list_down_arrow_picture;
int army_list_up_arrow_picture;
int item_slot_pictures[7]; /* [1] .. [6] by item_slots value; [0] the Army List background while that screen is up */
int hero_items_ok_button_picture;
int hero_alchemy_button_picture;
int hero_items_row_picture;
int hero_items_background_picture;
int wizard_portrait_pictures[14]; /* LILWIZ portraits, by the column or player each screen shows */
int skill_staff_locked_picture;
int research_staff_locked_picture;
int mana_staff_locked_picture;
int magic_ok_button_picture;
int magic_alchemy_button_picture;
int skill_staff_full_picture;
int skill_staff_empty_picture;
int research_staff_full_picture;
int research_staff_empty_picture;
int mana_staff_full_picture;
int mana_staff_empty_picture;
int wizard_gem_picture;
int defeated_wizard_gem_picture;
char unused_95C4[10];
int magic_background_picture;
char unused_95D0[32];
int shared_square_picture;
int path_marker_picture;
int hero_portrait_pictures[40]; /* by the wizard's hero slot */
int cur_city; /* city_list index */
char unused_9646[2];
int unit_picture_buf;
char unused_964A[2];
int map_view_squares[10][12]; /* [y][x] of the map view: unit_list index, 1000 + city_list index, 1100 +
                                 magic_nodes index, -1 none */
int combat_panel_picture;
int minimap_control;
int map_grid_control; /* the 12 x 10 grid of map view squares; -1000 while the view scrolls */
int minimap_grid_row; /* minimap row under the mouse, in squares below minimap_y */
int minimap_grid_col; /* minimap column under the mouse, in squares right of minimap_x */
int unused_map_view_pixel_y; /* pixels: map square row times 18 */
int unused_map_view_pixel_x; /* pixels: map square column times 20 */
int map_view_target_y; /* map square of the top row the map view scrolls to */
int map_view_target_x; /* map square of the left column the map view scrolls to */
int map_grid_row; /* 0 .. 9 */
int map_grid_col; /* 0 .. 11 */
int hovered_city_control; /* control_table entry under the mouse; -1 none */
int group_list_bottom_picture;
int group_list_top_picture;
int building_backdrop_picture;
int city_spells_down_arrow_picture;
int city_spells_up_arrow_picture;
int unused_itemisc_27_picture;
int unused_itemisc_28_picture;
int unused_itemisc_29_picture;
int unused_itemisc_30_picture;
int unused_itemisc_32_picture;
int unused_itemisc_31_picture;
int row_marker_picture;
int item_popup_background_picture;
int unused_itemisc_pictures[18]; /* ITEMISC.LBX 0 .. 17; loaded, never drawn */
int merging_picture; /* ITEMISC.LBX 18, loaded as unused_itemisc_pictures[18] */
int unused_itemisc_33_pictures[3]; /* ITEMISC.LBX 33 .. 35, loaded as unused_itemisc_pictures[19] .. [21];
                                      never drawn */
int mood_portrait_picture;
int unit_water_backdrop;
int hero_portrait_frame_picture;
int maintenance_gold_picture;
int gold_deficit_one_picture;
int ability_frame_pictures[8];
int ability_down_arrow_picture;
int ability_up_arrow_picture;
int unit_view_background_picture;
int build_view_background_picture;
int bonus_stat_icon_pictures[15]; /* gold, for points from bonuses; by icon as stat_icon_pictures */
int stat_icon_pictures[15]; /* by icon: 9 armor, 10 hits, 11 .. 13 movement, 14 resist, the others by weapon
                               or ranged type */
int ability_icon_pictures[111]; /* SPECIAL.LBX; indices 111 and up reach unused_special2_pictures */
int unused_special2_pictures[33]; /* SPECIAL2.LBX 0 .. 33 */
int portrait_frame_picture;
int treasure_box_top_picture;
int treasure_box_bottom_picture;
int treasure_box_yes_no_picture;
int unused_debug_t_toggle; /* flipped between 0 and 1 by the debug T key; nothing else reads it */
int main_screen_background_picture;
int group_unit_backdrop_pictures[9];	/* MAIN.LBX 24-32, behind each unit of the group panel */
int city_screen_background_picture;
int production_note_backdrop_picture;	/* covers the production icons while producing Trade Goods or Housing */
int production_filled_picture;	/* one per ten production accumulated */
int production_empty_picture;	/* one per ten production still needed */
int city_buy_disabled_picture;
int city_ok_button_picture;
int city_buy_button_picture;
int city_change_button_picture;
int high_level_pip_picture;	/* one per level past 6 */
int mid_level_pip_picture;	/* one per level past 3, for levels 4-6 */
int low_level_pip_picture;	/* one per level, for levels 1-3 */
int adamantium_weapon_picture;
int mithril_weapon_picture;
int magic_weapon_picture;
int special_action_disabled_picture;	/* special action button while the group buttons are disabled */
int no_special_action_picture;	/* special action slot when the group has none */
int group_wait_disabled_picture;
int group_patrol_disabled_picture;
int group_done_disabled_picture;
int group_meld_button_picture;
int group_purify_button_picture;
char unused_9960[2];
int group_build_button_picture;	/* Construction or Create Outpost */
int group_done_button_picture;
int group_wait_button_picture;
int group_patrol_button_picture;
int spells_button_picture;
int info_button_picture;
int magic_button_picture;
int cities_button_picture;
int game_button_picture;
int armies_button_picture;
int plane_button_picture;
int move_sailing_picture;	/* movement icons move_sailing_picture..unused_move_walking_picture, indexed 0-8
                             as one table */
int unused_move_swimming_picture;	/* also a group mixing flying and swimming units */
int unused_move_mountaineer_picture;
int unused_move_forester_picture;
int unused_move_flying_picture;
int unused_move_path_finding_picture;	/* also Non Corporeal and Wraith Form */
int unused_planar_travel_picture;	/* Planar Travel or Plane Shift */
int unused_main_37_picture;	/* MAIN.LBX 37, index 7 of the movement icon table, which no move type draws */
int unused_move_walking_picture;	/* a group with no movement ability */
char unused_998A[2];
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
    register int unit_type;
    /* spell 201, Magic Spirit, summons the first fantastic unit type */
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
    terrain_minimap_colors = (unsigned char far *)Segment_To_Far_Pointer(Load_LBX_Entry("TERRAIN.LBX", 2));
    terrain_ems_handle = Load_LBX_File_To_EMM("TERRAIN.LBX", 1);
    unrest_seg = Load_LBX_Records("TERRSTAT", 1, 0, 1, 196);
    racial_unrest[0] = (char far *)Segment_To_Far_Pointer(unrest_seg);
    for (i = 1; i < 14; i++)
        racial_unrest[i] = racial_unrest[i - 1] + 14;
    for (i = 1; i < 15; i++)
        unexplored_edge_pictures[i] = Load_LBX_Entry("MAPBACK.LBX", i - 1);
    for (i = 0; i < 6; i++)
        unit_banner_pictures[i] = Load_LBX_Entry("MAPBACK", i + 14);
    walled_city_picture = Load_LBX_Entry("MAPBACK", 20);
    unwalled_city_picture = Load_LBX_Entry("MAPBACK", 21);
    tower_picture = Load_LBX_Entry("MAPBACK", 69);
    owned_tower_picture = Load_LBX_Entry("MAPBACK", 70);
    cave_picture = Load_LBX_Entry("MAPBACK", 71);
    unused_dungeon_picture = Load_LBX_Entry("MAPBACK", 74);
    unused_ancient_temple_picture = Load_LBX_Entry("MAPBACK", 72);
    unused_abandoned_keep_picture = Load_LBX_Entry("MAPBACK", 73);
    unused_monster_lair_picture = Load_LBX_Entry("MAPBACK", 71);
    unused_ancient_ruins_picture = Load_LBX_Entry("MAPBACK", 74);
    unused_fallen_temple_picture = Load_LBX_Entry("MAPBACK", 75);
    for (i = 1; i < 10; i++)
        terrain_special_pictures[i] = Load_LBX_Entry("MAPBACK", i + 77);
    unused_CB6C = Load_LBX_Entry("MAPBACK", 76);
    corruption_picture = Load_LBX_Entry("MAPBACK", 77);
    unused_CB68 = Load_LBX_Entry("MAPBACK", 87);
    unused_CB8E = Load_LBX_Entry("MAPBACK", 88);
    unused_road_center_picture = Load_LBX_Entry("MAPBACK", 45);
    /* road_n_picture .. road_nw_picture, eight globals in a row, filled as one table */
    for (i = 0; i < 8; i++)
        (&road_n_picture)[i] = Load_LBX_Entry("MAPBACK", i + 46);
    unused_enchanted_road_center_pic = Load_LBX_Entry("MAPBACK", 54);
    /* enchanted_road_n_picture .. enchanted_road_nw_picture, likewise */
    for (i = 0; i < 8; i++)
        (&enchanted_road_n_picture)[i] = Load_LBX_Entry("MAPBACK", i + 55);
    warped_node_buf = Allocate_Far_Space(24);
    for (i = 0; i < 5; i++)
        node_aura_pictures[i] = Load_LBX_Entry("MAPBACK", i + 63);
    unused_BD80 = Load_LBX_Entry("MAPBACK", 89);
    wild_game_overlay_picture = Load_LBX_Entry("MAPBACK", 90);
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
    register int i;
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
    no_special_action_picture = Load_LBX_Entry("MAIN", 15);
    special_action_disabled_picture = Load_LBX_Entry("MAIN", 43);
    low_level_pip_picture = Load_LBX_Entry("MAIN", 51);
    mid_level_pip_picture = Load_LBX_Entry("MAIN", 52);
    high_level_pip_picture = Load_LBX_Entry("MAIN", 53);
    magic_weapon_picture = Load_LBX_Entry("MAIN", 54);
    mithril_weapon_picture = Load_LBX_Entry("MAIN", 55);
    adamantium_weapon_picture = Load_LBX_Entry("MAIN", 56);
    move_sailing_picture = Load_LBX_Entry("MAIN", 18);
    unused_move_swimming_picture = Load_LBX_Entry("MAIN", 19);
    unused_move_mountaineer_picture = Load_LBX_Entry("MAIN", 20);
    unused_move_forester_picture = Load_LBX_Entry("MAIN", 21);
    unused_move_flying_picture = Load_LBX_Entry("MAIN", 22);
    unused_move_path_finding_picture = Load_LBX_Entry("MAIN", 23);
    unused_planar_travel_picture = Load_LBX_Entry("MAIN", 36);
    unused_main_37_picture = Load_LBX_Entry("MAIN", 37);
    unused_move_walking_picture = Load_LBX_Entry("MAIN", 38);
    for (i = 0; i < 9; i++)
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
        unused_main_pictures[i] = Load_LBX_Entry("MAIN", i + 59);
}

/* Loads into picture_space the city screen's BACKGRND.LBX pictures: its background and buttons,
   the townsfolk and resource icons, the outpost view, the treasure box and the shared square. */
void far Load_City_Screen_Pictures(void)
{
    register int i;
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
    for (i = 0; i < 14; i++)
        worker_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 45, picture_space);
    for (i = 0; i < 14; i++)
        farmer_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 59, picture_space);
    for (i = 0; i < 14; i++)
        rebel_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 74, picture_space);
    for (i = 0; i < 5; i++)
        resource_one_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 40, picture_space);
    food_deficit_one_picture = Append_LBX_Entry_To_Space("BACKGRND", 94, picture_space);
    /* the sixth, past the table's end, is gold_deficit_ten_picture, declared just after it */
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
    game_warning_sound = Load_LBX_Entry("SOUNDFX", SOUND_WARNING);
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
    spell_data = (struct Spell_Data far *)Segment_To_Far_Pointer(Load_LBX_Records("SPELLDAT.LBX", 0, 0, 215, 36));
}

/* Loads the 36 building records (52 bytes each) of BUILDDAT.LBX entry 0 into building_data. */
void far Load_Building_Data(void)
{
    building_data = (struct Building_Type far *)Segment_To_Far_Pointer(Load_LBX_Records("BUILDDAT.LBX", 0, 0, 36, 52));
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
    for (unit_type = 0; unit_type < 120; unit_type++)
        unit_types[unit_type].picture = Append_LBX_Entry_To_Space("UNITS1", unit_type, picture_space);
    for (unit_type = 120; unit_type < NUM_UNIT_TYPES; unit_type++)
        unit_types[unit_type].picture = Append_LBX_Entry_To_Space("UNITS2", unit_type - 120, picture_space);
}

/* Loads into picture_space the combat map's pictures: missiles and the vortex (CMBMAGIC.LBX),
   city, lair and node scenery, roads, water and hits (CMBTCITY, CHRIVER), walls (CITYWALL) and
   the combat spells' effects. */
void far Load_Combat_Map_Pictures(void)
{
    register int i;
    register int j;
    for (i = 0; i < 15; i++)
        for (j = 0; j < 8; j++)
            missile_pictures[i][j] = Append_LBX_Entry_To_Space("CMBMAGIC", i * 8 + j, picture_space);
    vortex_picture = Append_LBX_Entry_To_Space("CMBMAGIC", 120, picture_space);
    for (i = 0; i < 5; i++)
        hit_pictures[i + 1] = Append_LBX_Entry_To_Space("CMBTCITY", i + 24, picture_space);
    unused_combat_picture = Append_LBX_Entry_To_Space("CMBTCITY", 119, picture_space);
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
    /* the ninth, past the table's end, is combat_chaos_node_still_picture, declared just after it */
    for (i = 0; i < 9; i++)
        combat_chaos_node_pictures[i] = Append_LBX_Entry_To_Space("CHRIVER", i + 24, picture_space);
    for (i = 0; i < 14; i++)
        combat_wall_of_fire_pictures[i] = Append_LBX_Entry_To_Space("CITYWALL", i + 36, picture_space);
    for (i = 0; i < 14; i++)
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
    unused_small_city_spell_picture = Append_LBX_Entry_To_Space("CITYSCAP", 89, picture_space);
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
    for (i = 3; i <= 30; i++)
        building_pictures[i] = Append_LBX_Entry_To_Space("CITYSCAP", i + 42, picture_space);
    building_pictures[31] = Append_LBX_Entry_To_Space("CITYSCAP", 78, picture_space);
    for (i = 32; i <= 34; i++)
        building_pictures[i] = Append_LBX_Entry_To_Space("CITYSCAP", i + 41, picture_space);
    city_ground_picture = Append_LBX_Entry_To_Space("CITYSCAP", 5, picture_space);
    /* LATENT BUG: loading the city view's pictures would overwrite whatever was kept just after
       its house pictures. city_house_pictures, city_tree_pictures and city_rock_pictures are
       filled and drawn from [1] but declared one short, so each last entry lands on the unused
       [0] of the table after it, and city_house_pictures[2][5] on unused_9342; nothing reads
       those, so the city view draws right. */
    for (i = 0; i < 3; i++)
        for (j = 0; j < 5; j++)
            city_house_pictures[i][j + 1] = Append_LBX_Entry_To_Space("CITYSCAP", i * 5 + j + 25, picture_space);
    for (i = 0; i < 3; i++)
        city_tree_pictures[i + 1] = Append_LBX_Entry_To_Space("CITYSCAP", i + 19, picture_space);
    for (i = 0; i < 3; i++)
        city_rock_pictures[i + 1] = Append_LBX_Entry_To_Space("CITYSCAP", i + 22, picture_space);
    city_rock_pictures[0] = Append_LBX_Entry_To_Space("CITYSCAP", 6, picture_space);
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
    cityscap_109_picture = Append_LBX_Entry_To_Space("CITYSCAP", 109, picture_space);
    unused_cityscap_110_picture = Append_LBX_Entry_To_Space("CITYSCAP", 110, picture_space);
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
    for (i = 0; i < 111; i++)
        ability_icon_pictures[i] = Append_LBX_Entry_To_Space("SPECIAL", i, picture_space);
    for (i = 0; i < 34; i++)
        unused_special2_pictures[i] = Append_LBX_Entry_To_Space("SPECIAL2", i, picture_space);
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
    unused_unit_view_picture = Append_LBX_Entry_To_Space("UNITVIEW", 30, picture_space);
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
    /* the sixth, past the table's end, is gold_deficit_ten_picture, declared just after it */
    for (i = 0; i < 6; i++)
        resource_ten_pictures[i] = Append_LBX_Entry_To_Space("BACKGRND", i + 88, picture_space);
    food_deficit_ten_picture = Append_LBX_Entry_To_Space("BACKGRND", 95, picture_space);
}

/* Loads into picture_space the items' pictures (ITEMS.LBX) and the ITEMISC.LBX pictures: the
   hero's item slots, the item popup's background and row marker, the Merging icon and others. */
void far Load_Item_Pictures(void)
{
    register int i;
    for (i = 0; i < 116; i++)
        item_pictures[i] = Append_LBX_Entry_To_Space("ITEMS", i, picture_space);
    /* unused_itemisc_pictures[18], past the table's end, is merging_picture, declared just after it, and
       unused_itemisc_pictures[19] .. [21] below are unused_itemisc_33_pictures after that */
    for (i = 0; i < 19; i++)
        unused_itemisc_pictures[i] = Append_LBX_Entry_To_Space("ITEMISC", i, picture_space);
    unused_itemisc_pictures[19] = Append_LBX_Entry_To_Space("ITEMISC", 33, picture_space);
    unused_itemisc_pictures[20] = Append_LBX_Entry_To_Space("ITEMISC", 34, picture_space);
    unused_itemisc_pictures[21] = Append_LBX_Entry_To_Space("ITEMISC", 35, picture_space);
    item_slot_pictures[1] = Append_LBX_Entry_To_Space("ITEMISC", 19, picture_space);
    item_slot_pictures[2] = Append_LBX_Entry_To_Space("ITEMISC", 20, picture_space);
    item_slot_pictures[3] = Append_LBX_Entry_To_Space("ITEMISC", 21, picture_space);
    item_slot_pictures[4] = Append_LBX_Entry_To_Space("ITEMISC", 22, picture_space);
    item_slot_pictures[5] = Append_LBX_Entry_To_Space("ITEMISC", 24, picture_space);
    item_slot_pictures[6] = Append_LBX_Entry_To_Space("ITEMISC", 23, picture_space);
    item_popup_background_picture = Append_LBX_Entry_To_Space("ITEMISC", 25, picture_space);
    row_marker_picture = Append_LBX_Entry_To_Space("ITEMISC", 26, picture_space);
    unused_itemisc_27_picture = Append_LBX_Entry_To_Space("ITEMISC", 27, picture_space);
    unused_itemisc_28_picture = Append_LBX_Entry_To_Space("ITEMISC", 28, picture_space);
    unused_itemisc_29_picture = Append_LBX_Entry_To_Space("ITEMISC", 29, picture_space);
    unused_itemisc_30_picture = Append_LBX_Entry_To_Space("ITEMISC", 30, picture_space);
    unused_itemisc_32_picture = Append_LBX_Entry_To_Space("ITEMISC", 32, picture_space);
    unused_itemisc_31_picture = Append_LBX_Entry_To_Space("ITEMISC", 31, picture_space);
}

/* Loads into picture_space the spell book's pictures (SPECIAL2.LBX entries 34-43): the book, its
   page arrows, the realm bar segments and the page. */
void far Load_Spell_Book_Pictures(void)
{
    register int i;
    spell_book_picture = Append_LBX_Entry_To_Space("special2", 34, picture_space);
    spell_book_left_arrow_picture = Append_LBX_Entry_To_Space("special2", 35, picture_space);
    spell_book_right_arrow_picture = Append_LBX_Entry_To_Space("special2", 36, picture_space);
    for (i = 0; i <= 5; i++)
        realm_bar_segment_pictures[i] = Append_LBX_Entry_To_Space("special2", i + 37, picture_space);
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

