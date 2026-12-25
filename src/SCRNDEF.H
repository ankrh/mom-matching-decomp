/* The screens: their pictures, sounds and controls, and the end of turn summary's lists. */
/* the next page flip, a TRANSITION_ constant; in MAGIC.EXE a flag, 1 while a fade in is due */
int screen_transition;
/* 1 if the player's global spells dissipated this turn: the first of the end of turn summary's lists, which
   go on to num_deserted_outposts; MAGIC.EXE only empties them */
char global_spells_dissipated;
unsigned char city_spells_dissipated[MAX_REPORT_ITEMS];  /* city_list indices */
char num_city_spells_dissipated;
unsigned char unit_spells_dissipated[MAX_REPORT_ITEMS];  /* unit_list indices */
char num_unit_spells_dissipated;
unsigned char city_deaths[MAX_REPORT_ITEMS];  /* city_list indices */
char num_city_deaths;
unsigned char grown_cities[MAX_REPORT_ITEMS];  /* city_list indices */
char num_grown_cities;
struct Killed_Unit killed_units[MAX_REPORT_ITEMS];
char num_killed_units;
struct Disbanded_Unit disbanded_units[MAX_REPORT_ITEMS];
signed char num_disbanded_units;
struct Destroyed_Building destroyed_buildings[MAX_REPORT_ITEMS];
char destroyed_buildings_count;
struct Production_Report production_reports[MAX_REPORT_ITEMS];
signed char num_production_reports;
unsigned char grown_outposts[MAX_REPORT_ITEMS];  /* city_list indices */
char num_grown_outposts;
char deserted_outpost_names[14][20];  /* names of the player's deserted outposts this turn */
char num_deserted_outposts;  /* the end of turn summary's lists; MAGIC.EXE only empties them */
struct Group_Unit cur_group_units[MAX_STACK_UNITS];
int num_cur_group_units;
struct Random_Events far *random_events;
int transition_zoom_x;  /* screen x the zoom transition starts from */
int transition_zoom_y;  /* screen y the zoom transition starts from */
int transition_zoom_steps;  /* frames of the zoom transition */
int cur_screen;  /* a SCREEN_ constant */
int screen_space;
int work_picture_buf;
char unused_998A[2];
int move_icon_pictures[9];  /* by MOVE_ICON_ constant */
int plane_button_picture;
int armies_button_picture;
int game_button_picture;
int cities_button_picture;
int magic_button_picture;
int info_button_picture;
int spells_button_picture;
int group_patrol_button_picture;
int group_wait_button_picture;
int group_done_button_picture;
int group_build_button_picture;  /* Construction or Create Outpost */
char unused_9960[2];
int group_purify_button_picture;
int group_meld_button_picture;
int group_done_disabled_picture;
int group_patrol_disabled_picture;
int group_wait_disabled_picture;
int group_build_disabled_picture;  /* special action slot when the group has none */
int group_purify_disabled_picture;  /* special action button while the group buttons are disabled */
int magic_weapon_picture;
int mithril_weapon_picture;
int adamantium_weapon_picture;
int white_medal_picture;  /* one per level, for levels 1-3 */
int gold_medal_picture;  /* one per level past 3, for levels 4-6 */
int red_medal_picture;  /* one per level past 6 */
int city_change_button_picture;
int city_buy_button_picture;
int city_ok_button_picture;
int city_buy_disabled_picture;
int production_empty_picture;  /* one per ten production still needed */
int production_filled_picture;  /* one per ten production accumulated */
int production_note_backdrop_picture;  /* covers the production icons while producing Trade Goods or Housing */
int city_screen_background_picture;
int group_unit_backdrop_pictures[MAX_STACK_UNITS];  /* MAIN.LBX 24-32, behind each unit of the group panel */
int main_screen_background_picture;
/* ITEMMAKE.EXE prints the timer ticks each frame takes if nonzero; the debug T key flips it in WIZARDS.EXE,
   which never reads it */
int show_frame_time;
int treasure_box_yes_no_picture;
int treasure_box_bottom_picture;
int treasure_box_top_picture;
int portrait_frame_picture;
int ability_icon_pictures[144];  /* by ICON_ constant */
int stat_icon_pictures[15];  /* by STAT_ICON_ constant */
int bonus_stat_icon_pictures[15];  /* gold, for points from bonuses; by STAT_ICON_ constant */
int build_view_background_picture;
int unit_view_background_picture;
int ability_up_arrow_picture;
int ability_down_arrow_picture;
int ability_frame_pictures[8];
int gold_deficit_one_picture;
int maintenance_gold_picture;
int hero_portrait_frame_picture;
int unit_water_backdrop;
int mood_portrait_picture;
int item_power_pictures[22];  /* by the picture of item_enchantment_table */
int item_popup_background_picture;
int row_marker_picture;
int unit_view_item_slot_pictures[6];  /* by ITEM_SLOT_ constant less 1 */
int city_spells_up_arrow_picture;
int city_spells_down_arrow_picture;
int building_backdrop_picture;
int group_list_top_picture;
int group_list_bottom_picture;
int hovered_city_control;  /* control_table entry under the mouse; -1 none */
int map_grid_col;  /* 0 .. 11 */
int map_grid_row;  /* 0 .. 9 */
int map_view_target_x;  /* map square of the left column the map view scrolls to */
int map_view_target_y;  /* map square of the top row the map view scrolls to */
int unused_map_view_pixel_x;  /* pixels: map square column times 20 */
int unused_map_view_pixel_y;  /* pixels: map square row times 18 */
int minimap_grid_col;  /* minimap column under the mouse, in squares right of minimap_x */
int minimap_grid_row;  /* minimap row under the mouse, in squares below minimap_y */
int map_grid_control;  /* the 12 x 10 grid of map view squares; NO_CONTROL while the view scrolls */
int minimap_control;
int combat_panel_picture;
/* [y][x] of the map view: a unit_list index, MAP_VIEW_CITY + a city_list index, MAP_VIEW_NODE + a
   magic_nodes index, -1 none */
int map_view_squares[MAP_VIEW_HEIGHT][MAP_VIEW_WIDTH];
char unused_964A[2];
int unit_picture_buf;  /* a unit's picture copied and recolored to its owner's banner */
char unused_9646[2];
int cur_city;  /* city_list index */
int hero_portrait_pictures[40];  /* by the wizard's hero slot */
int path_marker_picture;
int shared_square_picture;
char unused_95D0[32];
int magic_background_picture;
char unused_95C4[10];
int defeated_wizard_gem_picture;
int wizard_gem_picture;
int mana_staff_empty_picture;
int mana_staff_full_picture;
int research_staff_empty_picture;
int research_staff_full_picture;
int skill_staff_empty_picture;
int skill_staff_full_picture;
int magic_alchemy_button_picture;
int magic_ok_button_picture;
int mana_staff_locked_picture;
int research_staff_locked_picture;
int skill_staff_locked_picture;
int wizard_portrait_pictures[NUM_PORTRAITS];  /* LILWIZ portraits, by the column or player each screen shows */
int hero_items_background_picture;
int hero_items_row_picture;
int hero_alchemy_button_picture;
int hero_items_ok_button_picture;
int item_slot_pictures[6];  /* by ITEM_SLOT_ constant less 1 */
int army_list_background_picture;
int army_list_up_arrow_picture;
int army_list_down_arrow_picture;
int army_list_info_button_picture;
int army_list_ok_button_picture;
int mirror_background_picture;
int spell_book_pictures[18];  /* [realm * 3 + 0 .. 2], three looks per realm */
/* UNITVIEW 30, loaded with the unit view's pictures; nothing draws it */
int unused_build_view_panel_picture;
char unused_9542[6];
int unit_view_button_panel_picture;
int outpost_background_picture;
int name_dialog_picture;
int outpost_full_house_pictures[3];  /* by house_type; drawn for each population_tens */
int outpost_empty_house_pictures[3];  /* by house_type; drawn for each of the 10 places past population_tens */
int income_panel_picture;
int next_turn_panel_picture;
char unused_952A[2];
int casting_panel_picture;
int panel_cancel_button_picture;
int cancel_panel_picture;
int bottom_panel_backdrop_picture;
char unused_9520[2];
int panel_ok_button_picture;
int road_building_panel_picture;
int ok_cancel_panel_picture;
int surveyor_panel_picture;
int next_turn_pressed_picture;
int cities_screen_background_picture;
int cities_screen_up_arrow_picture;
int cities_screen_down_arrow_picture;
int cities_screen_ok_button_picture;
int worker_pictures[NUM_RACES];  /* by race */
int food_deficit_one_picture;
int resource_one_pictures[5];  /* each worth 1, by resource as resource_ten_pictures */
int farmer_pictures[NUM_RACES];  /* by race */
int rebel_pictures[NUM_RACES];  /* by race */
int food_deficit_ten_picture;
int resource_ten_pictures[6];  /* each worth 10, by RESOURCE_ constant */
int city_view_background_picture;
int build_building_row_picture;
int build_unit_row_picture;
int blank_button_picture;  /* blank button the label is printed on */
int alchemy_panel_picture;
int alchemy_slider_picture;
char unused_9492[2];
int new_game_ok_button;  /* the new game screens', in MAGIC.EXE */
int alchemy_ok_button_picture;
int alchemy_cancel_button_picture;
int alchemy_to_mana_button_picture;
int alchemy_to_gold_button_picture;
int alchemy_bar_picture;
int alchemy_mana_to_gold_picture;
int skill_locked;  /* 1 when the player has locked the skill slider */
int research_locked;  /* 1 when the player has locked the research slider */
int mana_locked;  /* 1 when the player has locked the mana slider */
char unused_9472[12];
int report_scroll_bottom_picture;
int spell_book_picture;  /* the two-page book of the casting and item-making spell lists */
int city_spell_view_picture;
/* [0] .. [5] the bar segment of each realm's spells, then by SPELL_SCREEN_ constant */
int spell_screen_pictures[12];
int spell_book_page_picture;
char unused_944E[4];
int combat_spell_book_page;
/* page the overland spell book opens at when the spell being cast is on no page; the page it was left at */
int casting_spell_book_page;
/* the four-per-page book's first research page; its browser leaves its last page here */
int research_spell_book_page;
int group_newly_selected;  /* 1 until a click on a unit of the newly selected group deselects the others */
int all_units_moved;  /* 1 when the player has no unit left to move */
int group_blink_frame;  /* 0 .. 7, the active group drawn at 4 .. 7; -1 drawn steadily, -2 not drawn */
int sold_building_pictures[4];  /* by building_data shape */
/* MAIN 59 .. 64, loaded with the main screen's pictures; nothing draws them */
int unused_event_icon_pictures[6];
int num_flag_40_squares;
char unused_flag_40_square_x[6];
char unused_flag_40_square_y[5];
char unused_flag_40_square_plane[5];
int warning_sound;
char unused_9416[4];
int button_click_sound;
int notice_realm_pictures[NUM_REALMS];
int combat_tile_pictures[55];  /* by combat_map tile, 0 .. 0x2F loaded */
char far *square_visible_arcanus;  /* one bit per square, y * 60 + x: in sight of the human player */
char far *square_visible_myrror;  /* one bit per square, y * 60 + x: in sight of the human player */
int music_buf;

struct Mouse_Region standard_mouse_regions[5] =
    {{CURSOR_HAND, 0, 0, 0, 319, 199}, {CURSOR_NONE, 0, 0, 0, 319, 199}, {CURSOR_WAIT, 0, 0, 0, 319, 199},
    {CURSOR_HAND, 0, 0, 0, 319, 199}, {CURSOR_MOVE, 4, 0, 0, 319, 158}};
char unused_bit_masks[6] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20};
char *retort_names[NUM_RETORTS] = {"Alchemy", "Warlord", "Chaos Mastery", "Nature Mastery", "Sorcery Mastery",
    "Infernal Power", "Divine Power", "Sage Master", "Channeler", "Myrran", "Archmage", "Mana Focusing",
    "Node Mastery", "Famous", "Runemaster", "Conjurer", "Charismatic", "Artificer"};
int random_events_on = 1;  /* never cleared; 0 would end every random event */
