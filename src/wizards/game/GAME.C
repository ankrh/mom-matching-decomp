#include <dos.h>
#include "GLOBALS.H"
unsigned char banner_colors[7][5] = {"ijklm", "IJKLM", "yz{|}", {201, 165, 203, 166, 45}, {160, 161, 162, 178, 180}, "01234", "b\330{+\263"};  /* [banner][shade]: rows 0-5 replace picture colours 0xD6-0xDA (row 5 neutral); row 6 one colour per banner, banner 5's being neutral_banner_color */
unsigned char neutral_banner_color = 50;  /* colour of the neutral player (banner 5) on the map */
int unused_00CE[16] = {201, 165, 203, 121, 122, 123, 13, 14, 15, 73, 74, 75, 105, 106, 107, 0};
struct Ai_Landmass_Plan ai_landmass_plans[2];
int *summoning_circle_countdown;
int *ai_new_landmass_y_arcanus;
int *unused_ai_new_landmass_y_myrror;
int *ai_new_landmass_x_arcanus;
int *unused_ai_new_landmass_x_myrror;
int *unused_8FA2;
int *unused_8FA4;
int *unused_8FA6;
int *unused_8FA8;
int *ai_landmass_plan_countdown;
int *ai_new_landmass_arcanus;
int *unused_ai_new_landmass_myrror;
int *ai_target_landmass_arcanus;
int *unused_ai_target_landmass_myrror;
char ai_outpost_landmasses[2][8];  /* [plane]: a bit per landmass; nothing sets it */
int unused_8FC4;
int unused_8FC6;
int ai_target_value[25];  /* weight of each target; 0 once a stack is sent there */
int ai_target_strength[25];  /* strength of the units guarding each target (unit ratings / 10) */
int ai_target_y[25];
int ai_target_x[25];
char unused_ai_target_bytes[2];
int ai_num_targets;
int ai_num_transports;
int ai_num_pickup_points;
int ai_pickup_plane[15];  /* -1 once enough units are headed there */
int ai_pickup_y[15];
int ai_pickup_x[15];
int *ai_landmass_surplus[2];  /* [plane][landmass], shares ai_landmass_enemy_strength's buffer: own strength less own value / 10 and enemy strength, less 25 if positive */
int *unused_ai_landmass_enemy_value[2];  /* [plane][landmass]: value of hostile and neutral cities and of nodes not the wizard's */
int *ai_landmass_own_value[2];  /* [plane][landmass]: value of the wizard's own cities and nodes */
unsigned *ai_landmass_enemy_strength[2];  /* [plane][landmass]: strength of other players' units and lair guards, unit ratings / 10 */
unsigned *ai_landmass_own_strength[2];  /* [plane][landmass]: strength of the wizard's own groups, unit ratings / 10 */
struct Enemy_Group *enemy_groups;
struct Ai_Group *ai_own_groups;
int ai_num_enemy_groups;
int ai_num_own_groups;
int ai_hostile_wizards[6];
int ai_num_hostile_wizards;
char *unused_ai_known_spells;  /* spell indices of the wizard's known spells, but for some AI groups; count in ai_num_known_spells */
int ai_num_known_spells;
char *ai_known_spell_groups;  /* by spell_data ai_group: 1 if the wizard knows a spell of that group */
int *unused_ai_city_enemy_strength;  /* by city: value of other players' units in it, half for those within 2 squares */
int *ai_city_own_strength;  /* by city: value of the wizard's own units in it */
int *ai_city_enemy_value;  /* by city: worth taking, for hostile and neutral cities (population, buildings, fortress) */
int *ai_city_own_value;  /* by city: worth of the wizard's own cities (population, buildings, fortress) */
int time_stop_player;  /* 0 none, else the player index + 1 of the wizard whose Time Stop is in effect */
struct Spell_Data far *spell_data;
int spell_animation;
int spell_sound;  /* -1 when none is loaded (sound effects off) */
int spell_music;
struct Item_Record far *item_list;
char far *premade_items_used;
struct Mouse_Region standard_mouse_regions[5] = {{1, 0, 0, 0, 319, 199}, {0, 0, 0, 0, 319, 199}, {6, 0, 0, 0, 319, 199},
    {1, 0, 0, 0, 319, 199}, {7, 4, 0, 0, 319, 158}};
char unused_012A[6] = {1, 2, 4, 8, 16, 32};
char *retort_names[18] = {alchemy_name, empty_name + 1, empty_name + 9, empty_name + 23, empty_name + 38, empty_name + 54, empty_name + 69, empty_name + 82, empty_name + 94, empty_name + 104, empty_name + 111, empty_name + 120, empty_name + 134, empty_name + 147, empty_name + 154, empty_name + 165, empty_name + 174, empty_name + 186};
int random_events_on = 1;  /* never cleared; 0 would end every random event */
char *city_size_names[13] = {empty_name + 196, empty_name + 204, empty_name + 211, empty_name + 219, empty_name + 224, empty_name + 229, empty_name + 237, empty_name + 254, empty_name + 265, empty_name + 280, empty_name + 292, empty_name + 301, empty_name + 314};  /* 0-5 the city sizes, 6-12 the city features of city_view_areas buildings 100-106 */
char unused_0170[44] = {-116, 0, 0, 0, -126, 0, 5, 0, 120, 0, 10, 0, 110, 0, 15, 0, 100, 0, 20, 0, 90, 0, 25, 0, 80, 0, 30, 0, 70, 0, 35, 0, 60, 0, 40, 0, 50, 0, 45, 0, 40, 0, 50, 0};
/* Changed in CP 1.60 (IW003): a Trireme or Galley carries 8 units. Changed in CP 1.60 (W317FIX): a
   Floating Island has Death Immunity and its name no longer shows its race. */
struct Unit_Type unit_types[198] = {{empty_name + 330, 5, 0, -1, 0, 0, 4, 10, 4, 100, 2, 4, 10, 0, 0, 10, 1, 0, 1, 0, 0, 65, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 336, 5, 3, 100, 0, 0, 3, 6, 4, 100, 2, 0, 17, 0, 1, 9, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 346, 1, 6, 32, 0, 0, 4, 6, 4, 100, 2, 8, 28, 3, 2, 5, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 351, 4, 4, 20, 8, 0, 4, 6, 4, 100, 2, 8, 2, 1, 3, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 359, 5, 0, -1, 0, 0, 4, 6, 4, 100, 2, 1, 18, 0, 4, 7, 3, 0, 1, 0, 0, 33, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 371, 4, 0, -1, 0, 0, 5, 6, 4, 100, 2, 8, 22, 0, 5, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 376, 6, 3, 100, 0, 0, 4, 6, 4, 100, 2, 12, 6, 0, 6, 8, 1, 0, 1, 0, 0, 65, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 388, 3, 6, 35, 0, 0, 5, 7, 4, 100, 2, 8, 30, 0, 7, 5, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 16, 0, 0, 0}, {empty_name + 395, 5, 4, 20, 8, 0, 3, 6, 4, 100, 2, 8, 31, 1, 8, 7, 1, 0, 1, 0, 0, 96, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 404, 5, 0, -1, 0, 0, 5, 6, 4, 100, 2, 8, 32, 0, 9, 7, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 410, 1, 8, 38, 0, 0, 5, 6, 4, 150, 3, 8, 12, 3, 10, 5, 3, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0x4000, 0, 0, 0}, {empty_name + 416, 6, 0, -1, 0, 0, 5, 6, 4, 150, 3, 8, 20, 0, 11, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 425, 4, 4, 31, 0, 0, 4, 6, 4, 150, 3, 8, 26, 2, 12, 7, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 438, 1, 8, 31, 0, 0, 5, 10, 4, 150, 3, 8, 15, 3, 13, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 0, 0, 0}, {empty_name + 447, 3, 0, -1, 0, 0, 5, 6, 4, 150, 3, 8, 33, 0, 14, 6, 1, 0, 1, 0, 5, 1, 0, 0, 0, 0, 0, 4, 0, 0}, {empty_name + 456, 1, 6, 34, 0, 0, 5, 6, 4, 200, 4, 8, 19, 3, 15, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0x1000, 0, 0, 0}, {empty_name + 466, 6, 5, 20, 8, 0, 5, 6, 4, 200, 4, 8, 25, 1, 16, 8, 2, 0, 1, 0, 0, 97, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 473, 7, 5, 101, 0, 0, 5, 6, 6, 200, 4, 3, 1, 0, 17, 8, 1, 0, 1, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {empty_name + 483, 1, 8, 31, 0, 0, 5, 6, 4, 200, 4, 8, 3, 3, 18, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 0, 0, 0}, {empty_name + 489, 6, 6, 31, 0, 0, 6, 6, 4, 200, 4, 8, 34, 0, 19, 6, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 500, 6, 0, -1, 0, 0, 5, 6, 4, 0x12C, 6, 8, 29, 0, 20, 7, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 64, 0, 0, 0}, {empty_name + 506, 7, 0, -1, 0, 0, 5, 6, 4, 0x12C, 6, 8, 8, 0, 21, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 512, 7, 4, 100, 0, 0, 4, 6, 4, 0x12C, 6, 8, 13, 0, 22, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 519, 1, 8, 30, 0, 0, 5, 10, 4, 0x12C, 6, 8, 21, 3, 23, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 0, 0, 0}, {empty_name + 527, 5, 5, 31, 0, 0, 4, 10, 4, 0x12C, 6, 8, 5, 2, 24, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 535, 1, 5, 32, 0, 0, 4, 6, 4, 0x1F4, 10, 8, 24, 3, 25, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 64, 0, 0}, {empty_name + 547, 6, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 7, 0, 26, 10, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 557, 2, 8, 35, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 23, 3, 27, 5, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0x4010, 0, 0, 0}, {empty_name + 567, 9, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 14, 0, 28, 8, 1, 0, 1, 0, 0, 1, 0, 32, 0, 0, 16, 3, 0, 0}, {empty_name + 575, 9, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 16, 0, 29, 10, 1, 0, 1, 0, 0, 1, 0, 32, 0, 0, 0, 3, 0, 0}, {empty_name + 588, 5, 8, 20, 8, 0, 6, 6, 4, 0x1F4, 10, 7, 27, 1, 30, 6, 1, 0, 1, 0, 0, 33, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 581, 8, 0, -1, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 9, 0, 31, 9, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 601, 1, 7, 33, 0, 0, 5, 6, 4, 0x1F4, 10, 8, 11, 3, 32, 5, 1, 0, 1, 0, 0, 1, 0, 4, 0, 0, 0, 8, 0, 0}, {empty_name + 613, 8, 8, 30, 0, 0, 5, 9, 4, 0x1F4, 10, 8, 4, 2, 33, 8, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0}, {empty_name + 627, 12, 0, -1, 0, 0, 8, 12, 4, 0x258, 0, 19, 0, 0, 39, 12, 1, 0, 1, 0, 0, 1, 0, 36, 0, 0, 0, 0, 0, 0}, {empty_name + 634, 6, 0, -1, 0, 0, 4, 4, 4, 60, 2, 14, 12, 0, 0, 10, 1, 2, 1, 0, 0, 2, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 642, 8, 2, 20, 8, 0, 4, 6, 6, 100, 2, 14, 13, 0, 0, 20, 1, 5, 1, 0, 0, 2, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 649, 0, 10, 10, 10, 0, 2, 4, 2, 100, 2, 14, 33, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 0x108, 0, 0, 0}, {empty_name + 658, 10, 10, 10, 99, 0, 5, 7, 8, 160, 2, 14, 14, 3, 0, 30, 1, 3, 1, 0, 0, 2, 0, -0x8000, 0, 0, 0x100, 0, 0, 0}, {empty_name + 666, 1, 1, 100, 0, 0, 2, 5, 2, 15, 1, 0, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 1, 100, 0, 0, 2, 5, 2, 30, 1, 0, 8, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 685, 1, 1, 20, 8, 0, 1, 5, 2, 30, 1, 0, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 692, 4, 1, 100, 0, 0, 2, 5, 4, 60, 1, 0, 9, 3, 0, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {empty_name + 700, 2, 2, 35, 4, 0, 3, 7, 2, 50, 1, 0, 22, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x4010, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 5, 2, 60, 2, 0, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 716, 7, 3, 100, 0, 0, 3, 7, 2, 120, 2, 0, 6, 0, 0, 3, 1, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 666, 2, 0, -1, 0, 0, 2, 5, 2, 20, 1, 1, 0, 0, 0, 2, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 4, 0, -1, 0, 0, 2, 5, 2, 40, 1, 1, 3, 8, 0, 2, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 5, 0, -1, 0, 0, 3, 5, 2, 80, 2, 1, 4, 0, 0, 2, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 685, 2, 1, 20, 8, 0, 1, 5, 2, 60, 2, 1, 15, 3, 0, 2, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 739, 4, 4, 35, 4, 0, 4, 8, 2, 150, 3, 1, 24, 0, 0, 2, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {empty_name + 747, 2, 5, 31, 4, 0, 3, 9, 2, 180, 4, 1, 21, 0, 0, 2, 1, 0, 4, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {empty_name + 757, 2, 0, -1, 0, 0, 1, 5, 2, 60, 2, 1, 32, 0, 0, 2, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {empty_name + 707, 1, 0, -1, 0, 0, 1, 5, 2, 120, 4, 1, 0, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 767, 3, 2, 20, 6, 0, 3, 5, 4, 100, 2, 1, 9, 3, 0, 3, 1, 0, 4, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 776, 5, 0, -1, 0, 0, 3, 6, 4, 160, 3, 1, 10, 3, 0, 7, 2, 0, 2, 0, 6, 8, 0, 0x200, 0, 0, 0, 4, 0, 0}, {empty_name + 787, 12, 0, -1, 0, 2, 4, 7, 2, 200, 4, 1, 6, 0, 0, 12, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0}, {empty_name + 666, 1, 1, 36, 4, 0, 2, 7, 2, 25, 1, 2, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 1, 36, 4, 0, 2, 7, 2, 50, 1, 2, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 4, 1, 36, 4, 0, 3, 7, 2, 100, 2, 2, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 692, 4, 1, 36, 4, 0, 2, 7, 4, 100, 2, 2, 3, 9, 0, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {empty_name + 739, 3, 6, 35, 4, 0, 4, 10, 2, 200, 2, 2, 24, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 7, 2, 150, 3, 2, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 797, 4, 0, -1, 0, 0, 3, 7, 2, 120, 3, 2, 5, 0, 0, 1, 1, 0, 6, 0, 1, 0, 0, 0, 0, 0, 64, 4, 0, 0}, {empty_name + 809, 1, 7, 31, 4, 0, 4, 9, 2, 240, 4, 2, 21, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0, 0}, {empty_name + 818, 8, 5, 36, 4, 0, 4, 8, 6, 160, 4, 2, 11, 3, 0, 10, 2, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {empty_name + 666, 1, 1, 101, 0, 0, 3, 6, 4, 25, 1, 3, 0, 0, 0, 1, 1, 0, 8, 0, 0, 8, 0, -0x7E00, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 1, 101, 0, 0, 3, 6, 4, 50, 1, 3, 3, 8, 0, 1, 1, 0, 6, 0, 0, 8, 0, -0x7E00, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 4, 1, 101, 0, 0, 4, 6, 4, 100, 2, 3, 4, 0, 0, 1, 1, 0, 6, 0, 0, 8, 0, -0x7E00, 0, 0, 0, 0, 0, 0}, {empty_name + 685, 1, 1, 20, 8, 0, 2, 6, 4, 45, 2, 3, 15, 3, 0, 1, 1, 0, 6, 0, 0, 8, 0, -0x7E00, 0, 0, 0, 0, 0, 0}, {empty_name + 700, 2, 2, 35, 4, 0, 4, 8, 4, 75, 2, 3, 22, 0, 0, 1, 1, 0, 4, 0, 0, 8, 0, -0x7E00, 0, 0, 0x4010, 0, 0, 0}, {empty_name + 747, 1, 5, 31, 4, 0, 4, 10, 4, 180, 3, 3, 21, 0, 0, 1, 1, 0, 4, 0, 0, 8, 0, -0x7DFC, 2, 0, 0, 0, 0, 0}, {empty_name + 757, 1, 1, 101, 0, 0, 2, 6, 4, 100, 2, 3, 10, 33, 0, 1, 1, 0, 6, 1, 0, 8, 0, -0x7E00, 0, 0, 8, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 2, 6, 2, 150, 3, 3, 0, 0, 0, 10, 1, 0, 1, 0, 0, 8, 0, -0x7E00, 0, 0, 32, 0, 0, 0}, {empty_name + 829, 8, 6, 101, 0, 0, 3, 9, 6, 160, 3, 3, 9, 3, 0, 10, 2, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {empty_name + 841, 5, 10, 10, 10, 0, 5, 8, 8, 200, 4, 3, 13, 0, 0, 20, 2, 0, 1, 0, 0, 8, 0, 0x200, 0, 0, 8, 0, 0, 0}, {empty_name + 675, 3, 0, -1, 0, 0, 2, 8, 2, 50, 2, 4, 3, 8, 0, 3, 1, 0, 6, 0, 0, 64, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 4, 0, -1, 0, 0, 3, 8, 2, 100, 2, 4, 4, 0, 0, 3, 1, 0, 6, 0, 0, 64, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 757, 1, 0, -1, 0, 0, 1, 8, 2, 40, 2, 4, 32, 0, 0, 3, 1, 0, 6, 2, 0, 64, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {empty_name + 850, 8, 0, -1, 0, 0, 4, 9, 2, 160, 4, 4, 5, 0, 0, 4, 1, 0, 6, 0, 0, 64, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 862, 0, 12, 10, 10, 0, 2, 9, 2, 180, 4, 4, 34, 3, 0, 12, 1, 0, 1, 0, 0, 64, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 875, 12, 0, -1, 0, 0, 8, 15, 2, 200, 4, 4, 6, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, 192, 0, 0, 0, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 8, 2, 150, 2, 4, 0, 0, 0, 30, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 666, 3, 0, -1, 0, 0, 2, 4, 2, 10, 1, 5, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 5, 0, -1, 0, 0, 2, 4, 2, 20, 1, 5, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 6, 0, -1, 0, 0, 3, 4, 2, 40, 1, 5, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, -0x8000, 0, 0, 0}, {empty_name + 685, 3, 1, 20, 8, 0, 1, 4, 2, 30, 1, 5, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 707, 2, 0, -1, 0, 0, 1, 4, 2, 60, 2, 5, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 881, 7, 0, -1, 0, 0, 3, 4, 6, 100, 2, 5, 9, 3, 0, 5, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 666, 1, 0, -1, 0, 0, 2, 6, 2, 15, 1, 6, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x7C00, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 2, 0, -1, 0, 0, 2, 6, 2, 30, 1, 6, 3, 8, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x7C00, 0, 0, 2, 0, 0, 0}, {empty_name + 685, 1, 1, 20, 8, 0, 1, 6, 2, 45, 1, 6, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x7C00, 0, 0, 0, 0, 0, 0}, {empty_name + 700, 1, 2, 35, 4, 0, 3, 8, 2, 75, 1, 6, 22, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x7C00, 0, 0, 0x4010, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 6, 2, 90, 1, 6, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x7C00, 0, 0, 32, 0, 0, 0}, {empty_name + 893, 1, 2, 21, 6, 0, 2, 6, 2, 100, 1, 6, 4, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, 0x400, 0, 0, 0, 0, 0, 0}, {empty_name + 666, 1, 0, -1, 0, 1, 2, 6, 2, 15, 1, 7, 0, 0, 0, 1, 1, 0, 8, 0, 0, 32, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 0, -1, 0, 1, 2, 6, 2, 30, 1, 7, 3, 8, 0, 1, 1, 0, 6, 0, 0, 32, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 4, 0, -1, 0, 1, 3, 6, 2, 60, 1, 7, 4, 0, 0, 1, 1, 0, 6, 0, 0, 32, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 692, 4, 0, -1, 0, 1, 2, 6, 4, 60, 1, 7, 3, 9, 1, 3, 1, 0, 4, 0, 0, 33, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {empty_name + 747, 1, 5, 31, 4, 1, 3, 10, 4, 180, 2, 7, 21, 0, 0, 1, 1, 0, 4, 0, 0, 32, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 1, 1, 6, 2, 90, 2, 7, 0, 0, 0, 10, 1, 0, 1, 0, 0, 32, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 902, 1, 3, 20, 8, 1, 2, 6, 2, 80, 2, 7, 15, 3, 0, 1, 1, 0, 6, 0, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 913, 5, 0, -1, 0, 2, 4, 9, 4, 160, 3, 7, 6, 0, 0, 3, 1, 0, 4, 0, 0, 33, 0, 0, 0, 0, 0, 3, 0, 0}, {empty_name + 925, 5, 3, 20, 8, 1, 4, 8, 6, 160, 3, 7, 11, 3, 0, 5, 2, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 0, 0, 0}, {empty_name + 666, 1, 0, -1, 0, 0, 2, 4, 2, 10, 1, 8, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 0, -1, 0, 0, 2, 4, 2, 20, 1, 8, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 685, 1, 1, 20, 8, 0, 1, 4, 2, 30, 1, 8, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 692, 4, 0, -1, 0, 0, 2, 4, 4, 40, 1, 8, 3, 9, 0, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 2, 0, 0}, {empty_name + 739, 3, 4, 35, 4, 0, 4, 7, 2, 100, 1, 8, 24, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {empty_name + 747, 1, 5, 31, 4, 0, 3, 8, 2, 120, 2, 8, 21, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {empty_name + 757, 1, 0, -1, 0, 0, 1, 4, 2, 40, 1, 8, 32, 0, 0, 1, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 4, 2, 60, 2, 8, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 933, 5, 0, -1, 0, 0, 3, 5, 2, 80, 1, 8, 5, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, 0, 0, 0, -0x8000, 1, 0, 0}, {empty_name + 941, 6, 0, -1, 0, 0, 5, 8, 4, 200, 3, 8, 25, 6, 0, 4, 1, 0, 4, 0, 1, 1, 0, 32, -128, 0, 0, 3, 0, 0}, {empty_name + 666, 1, 0, -1, 0, 0, 4, 5, 2, 20, 1, 9, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 0, -1, 0, 0, 4, 5, 2, 40, 1, 9, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 4, 0, -1, 0, 0, 5, 5, 2, 80, 1, 9, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 757, 1, 0, -1, 0, 0, 1, 5, 2, 80, 1, 9, 32, 0, 0, 1, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 5, 2, 120, 2, 9, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 950, 15, 5, 101, 0, 0, 7, 6, 4, 160, 2, 9, 9, 6, 0, 20, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 666, 1, 0, -1, 0, 0, 3, 4, 2, 10, 1, 10, 0, 0, 0, 2, 1, 0, 8, 0, 0, 4, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 0, -1, 0, 0, 3, 4, 2, 20, 1, 10, 3, 8, 0, 2, 1, 0, 6, 0, 0, 4, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 4, 0, -1, 0, 0, 4, 4, 2, 40, 1, 10, 4, 0, 0, 2, 1, 0, 6, 0, 0, 4, 0, -0x8000, 0, 0, -0x8000, 0, 0, 0}, {empty_name + 962, 4, 3, 20, 6, 0, 4, 5, 2, 80, 2, 10, 5, 0, 0, 2, 1, 0, 6, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 700, 2, 2, 35, 4, 0, 3, 6, 2, 60, 2, 10, 22, 0, 0, 2, 1, 0, 4, 0, 0, 4, 0, -0x8000, 0, 0, 0x4010, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 2, 4, 2, 120, 2, 10, 0, 0, 0, 20, 1, 0, 1, 0, 0, 4, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 974, 10, 5, 101, 0, 0, 8, 8, 4, 100, 1, 10, 9, 6, 0, 15, 1, 0, 1, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 666, 1, 0, -1, 0, 0, 2, 4, 2, 10, 1, 11, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 0, -1, 0, 0, 2, 4, 2, 20, 1, 11, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 685, 1, 1, 20, 8, 0, 1, 4, 2, 30, 1, 11, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 739, 3, 4, 35, 4, 0, 4, 7, 2, 100, 1, 11, 24, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 1, 0, 0x4010, 0, 0, 0}, {empty_name + 747, 1, 5, 31, 4, 0, 3, 8, 2, 120, 2, 11, 21, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 4, 2, 60, 2, 11, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 988, 4, 2, 20, 8, 0, 2, 4, 4, 60, 1, 11, 9, 3, 0, 3, 1, 0, 4, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 933, 5, 0, -1, 0, 0, 3, 5, 2, 80, 3, 11, 5, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, 0, 0, 0, -0x8000, 1, 0, 0}, {empty_name + 1000, 4, 3, 20, 8, 0, 4, 6, 4, 120, 2, 11, 10, 3, 0, 2, 1, 0, 4, 0, 0, 96, 0, 0, 0, 0, 0, 0, 0, 0}, {empty_name + 1008, 9, 0, -1, 0, 0, 5, 7, 4, 200, 2, 11, 11, 3, 0, 10, 1, 0, 2, 0, 0, 8, 0, 0x200, 0, 0, 0, 3, 0, 0}, {empty_name + 666, 1, 0, -1, 0, 0, 2, 4, 2, 10, 1, 12, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 675, 3, 0, -1, 0, 0, 2, 4, 2, 20, 1, 12, 3, 8, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 2, 0, 0, 0}, {empty_name + 727, 4, 0, -1, 0, 0, 3, 4, 2, 40, 1, 12, 4, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 685, 1, 1, 20, 8, 0, 1, 4, 2, 30, 1, 12, 15, 3, 0, 1, 1, 0, 6, 0, 0, 0, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 692, 4, 0, -1, 0, 0, 2, 4, 4, 40, 1, 12, 3, 9, 1, 3, 1, 0, 4, 0, 0, 1, 0, -0x8000, 0, 0, 0, 0, 0, 0}, {empty_name + 700, 2, 2, 35, 4, 0, 3, 6, 2, 60, 1, 12, 22, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x4010, 0, 0, 0}, {empty_name + 747, 1, 5, 31, 4, 0, 3, 8, 2, 120, 2, 12, 21, 0, 0, 1, 1, 0, 4, 0, 0, 0, 0, -0x7FFC, 2, 0, 0, 0, 0, 0}, {empty_name + 757, 1, 0, -1, 0, 0, 1, 4, 2, 40, 1, 12, 32, 0, 0, 1, 1, 0, 6, 1, 0, 0, 0, -0x8000, 0, 0, 8, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 4, 2, 60, 2, 12, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 32, 0, 0, 0}, {empty_name + 1017, 5, 0, -1, 0, 0, 5, 7, 6, 200, 2, 12, 11, 3, 0, 10, 1, 0, 2, 0, 6, 8, 0, 0x200, 0, 0, 0, 4, 0, 0}, {empty_name + 666, 3, 0, -1, 0, 0, 2, 7, 2, 30, 2, 13, 0, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x2000, 0, 0, 0}, {empty_name + 675, 5, 0, -1, 0, 0, 2, 7, 2, 60, 3, 13, 3, 8, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x2002, 0, 0, 0}, {empty_name + 727, 6, 0, -1, 0, 0, 3, 7, 2, 120, 3, 13, 4, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, -0x6000, 0, 0, 0}, {empty_name + 700, 4, 2, 35, 4, 0, 3, 8, 2, 180, 2, 13, 22, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, -0x8000, 0, 0, 0x6010, 0, 0, 0}, {empty_name + 707, 0, 0, -1, 0, 0, 1, 7, 2, 180, 2, 13, 0, 0, 0, 40, 1, 0, 1, 0, 0, 0, 0, -0x8000, 0, 0, 0x2020, 0, 0, 0}, {empty_name + 1031, 8, 0, -1, 0, 0, 4, 8, 4, 160, 3, 13, 5, 0, 0, 5, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0x2000, 0, 0, 0}, {empty_name + 1042, 10, 0, -1, 0, 0, 6, 9, 4, 240, 4, 13, 9, 6, 0, 12, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0}, {empty_name + 1055, 5, 0, -1, 0, 0, 4, 8, 2, 30, 1, 15, 6, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0xC01, 0, 0, 0}, {empty_name + 1068, 3, 3, 101, 0, 1, 2, 6, 4, 40, 1, 18, 6, 0, 0, 4, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}, {empty_name + 1080, 4, 0, -1, 0, 1, 8, 7, 4, 200, 5, 18, 6, 0, 0, 4, 1, 0, 4, 0, 0, 8, 0, 130, 0, 0, 1, 0, 0, 0}, {empty_name + 1090, 10, 10, 10, 2, 1, 5, 7, 4, 150, 3, 18, 6, 0, 0, 15, 1, 0, 1, 0, 0, 64, 0, 1, 0, 0, 9, 0, 0, 0}, {empty_name + 1101, 12, 0, -1, 0, 0, 4, 6, 2, 100, 4, 18, 6, 0, 0, 10, 1, 0, 1, 0, 0, 0, 0, 131, 0, 0, 1, 0, 0, 0}, {empty_name + 1116, 1, 4, 104, 0, 0, 6, 10, 2, 0x190, 12, 18, 6, 0, 0, 15, 1, 0, 1, 0, 4, 8, 0, 0x200, 32, 0, 1, 4, 0, 0}, {empty_name + 1128, 7, 4, 101, 0, 1, 5, 8, 4, 0x15E, 10, 18, 6, 0, 0, 8, 1, 0, 4, 0, 0, 8, 0, 0x200, 0, 0, 1, 0, 0, 0}, {empty_name + 1136, 10, 0, -1, 0, 1, 5, 9, 8, 0x12C, 8, 18, 6, 0, 0, 20, 1, 0, 1, 0, 0, 8, 0, 0x200, 8, 0, 1, 0, 0, 0}, {empty_name + 1145, 9, 9, 31, 0, 2, 7, 10, 6, 0x226, 15, 18, 6, 0, 0, 12, 1, 0, 1, 0, 0, 8, 0, 0x2201, 0, 0, 1, 0, 0, 0}, {empty_name + 1152, 6, 5, 101, 0, 1, 4, 11, 2, 0x28A, 14, 18, 6, 0, 0, 10, 1, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0x2001, 0, 0, 0}, {empty_name + 1158, 30, 30, 101, 0, 3, 10, 12, 4, 0x384, 30, 18, 6, 0, 0, 30, 1, 0, 1, 0, 0, 8, 0, 0x200, 0, 0, 1, 0, 0, 0}, {empty_name + 1170, 3, 0, -1, 0, 1, 4, 5, 2, 25, 1, 20, 6, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, 220, 0, 0, 1, 0, 0, 0}, {empty_name + 1180, 4, 0, -1, 0, 1, 3, 6, 2, 80, 1, 20, 6, 0, 0, 3, 1, 0, 4, 0, 1, 0, 0, 216, 0, 0, 129, 4, 0, 0}, {empty_name + 1187, 7, 1, 105, 0, 1, 3, 8, 4, 250, 1, 20, 6, 0, 0, 10, 1, 0, 1, 0, 254, 0, 0, 216, 0, 0, 65, 0, 0, 0}, {empty_name + 1201, 5, 0, -1, 0, 1, 1, 6, 4, 250, 5, 20, 6, 0, 0, 5, 1, 0, 6, 0, 0, 0, 0, 0x1D8, 0, 0, 0x2001, 0, 0, 0}, {empty_name + 1212, 14, 0, -1, 0, 1, 5, 7, 4, 80, 3, 20, 6, 0, 0, 12, 1, 0, 1, 0, 0, 8, 0, 0x3DC, 0, 0, 1, 0, 0, 0}, {empty_name + 1218, 7, 0, -1, 0, 2, 6, 8, 4, 0x1F4, 5, 20, 6, 0, 0, 8, 1, 0, 4, 0, 253, 8, 0, 0x3D8, 0, 0, 0x801, 8, 0, 0}, {empty_name + 1226, 5, 4, 33, 8, 2, 4, 8, 2, 0x145, 7, 20, 6, 0, 0, 5, 1, 0, 4, 0, 0, 8, 0, 0x3D8, 0, 0, 0x2805, 0, 0, 0}, {empty_name + 1240, 9, 0, -1, 0, 3, 8, 10, 6, 0x258, 8, 20, 6, 0, 0, 8, 1, 0, 4, 0, 252, 8, 0, 0x3D8, 0, 0, 1, 11, 0, 0}, {empty_name + 1254, 20, 10, 33, 8, 3, 10, 12, 4, 0x384, 15, 20, 6, 0, 0, 20, 1, 0, 1, 0, 251, 8, 0, 0x1BD8, 32, 0, 1, 8, 0, 0}, {empty_name + 1265, 4, 0, -1, 0, 1, 3, 3, 2, 30, 0, 20, 6, 0, 0, 3, 1, 0, 6, 0, 0, 0, 0, 216, 0, 0, 1, 0, 0, 0}, {empty_name + 1273, 5, 0, -1, 0, 2, 3, 7, 4, 250, 5, 19, 6, 0, 0, 6, 1, 0, 4, 0, 2, 16, 0, 128, 64, 0, 1, 0, 0, 0}, {empty_name + 1282, 10, 0, -1, 0, 0, 4, 10, 2, 50, 1, 19, 6, 0, 0, 10, 1, 0, 1, 0, 1, 0, 0, 0, 64, 0, 0xC01, 0, 0, 0}, {empty_name + 1298, 13, 0, -1, 0, 2, 7, 8, 6, 0x226, 15, 19, 6, 0, 0, 15, 1, 0, 1, 0, 1, 8, 0, 0x208, -128, 0, 1, 0x800, 0, 0}, {empty_name + 1304, 15, 0, -1, 0, 3, 10, 12, 8, 0x3B6, 20, 19, 6, 0, 0, 18, 1, 0, 1, 0, 2, 8, 0, 0x4208, -128, 0, 1, 0, 0, 0}, {empty_name + 1315, 7, 0, -1, 0, 0, 3, 6, 4, 70, 2, 16, 6, 0, 0, 8, 1, 0, 2, 0, 0, 32, 0, 0, 0, 0, 1, 0, 0, 0}, {empty_name + 1325, 2, 3, 37, 4, 1, 2, 8, 4, 100, 3, 16, 6, 0, 0, 1, 1, 0, 4, 0, 0, 40, 0, 0x200, 0, 0, 1, 0, 0, 0}, {empty_name + 1333, 4, 0, -1, 0, 1, 3, 7, 4, 0x113, 8, 16, 6, 0, 0, 3, 1, 0, 4, 0, 253, 8, 0, 0x200, 0, 0, 1, 128, 0, 0}, {empty_name + 1345, 15, 1, 103, 0, 1, 4, 7, 4, 0x145, 7, 16, 6, 0, 0, 30, 1, 0, 1, 0, 255, 0, 0, 0, 0, 0, 1, 0, 0, 0}, {empty_name + 1354, 4, 0, -1, 0, 1, 3, 7, 4, 200, 4, 16, 6, 0, 0, 10, 1, 0, 2, 0, 4, 0, 0, 0, 16, 0, 1, 4, 0, 0}, {empty_name + 1368, 15, 15, 10, 2, 2, 8, 9, 4, 0x1C2, 9, 16, 6, 0, 0, 20, 1, 0, 1, 0, 0, 64, 0, 130, 0, 0, 9, 0, 0, 0}, {empty_name + 1380, 20, 20, 10, 2, 3, 10, 15, 4, 0x320, 17, 16, 6, 0, 0, 30, 1, 0, 1, 0, 0, 0, 0, 130, 0, 0, 9, 2, 0, 0}, {empty_name + 1389, 8, 1, 103, 0, 2, 7, 9, 4, 0x257, 15, 16, 6, 0, 0, 9, 1, 0, 4, 0, 254, 8, 0, 0x200, 0, 0, 1, 0, 0, 0}, {empty_name + 1397, 25, 0, -1, 0, 1, 4, 8, 2, 160, 7, 16, 6, 0, 0, 30, 1, 0, 1, 0, 0, 0, 0, 130, 0, 0, 9, 0, 0, 0}, {empty_name + 1413, 25, 0, -1, 0, 2, 9, 10, 4, 0x2BC, 15, 16, 6, 0, 0, 45, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}, {empty_name + 1422, 25, 0, -1, 0, 3, 12, 12, 6, 0x3E8, 20, 16, 6, 0, 0, 45, 1, 0, 1, 0, 15, 128, 0, 0, 0, 0, 1, 4, 0, 0}, {empty_name + 1433, 0, 0, -1, 0, 0, 0, 10, 4, 50, 5, 17, 6, 0, 0, 45, 1, 8, 1, 0, 0, 2, 0, 194, 0, 0, 1, 0, 0, 0}, {empty_name + 1449, 18, 0, -1, 0, 1, 0, 8, 4, 225, 4, 17, 6, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, 194, 0, 0, 0x801, 64, 0, 0}, {empty_name + 1463, 3, 0, -1, 0, 0, 0, 6, 2, 20, 2, 17, 6, 0, 0, 1, 1, 0, 6, 0, 0, 0, 0, 194, 0, 0, 0x801, 64, 0, 0}, {empty_name + 1480, 12, 10, 30, 4, 2, 7, 9, 4, 0x1F4, 10, 17, 6, 0, 0, 20, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 9, 1, 0, 0}, {empty_name + 1492, 15, 0, -1, 0, 1, 8, 9, 10, 170, 8, 17, 6, 0, 0, 10, 1, 0, 1, 0, 0, 8, 0, 0x382, 0, 0, 65, 0, 0, 0}, {empty_name + 1506, 15, 8, 34, 0, 3, 8, 10, 6, 0x28A, 17, 17, 6, 0, 0, 20, 1, 0, 1, 0, 0, 24, 0, 0x2200, 0, 0, 0x1001, 0, 0, 0}, {empty_name + 1512, 20, 20, 102, 0, 3, 10, 14, 8, 0x3E8, 25, 17, 6, 0, 0, 25, 1, 0, 1, 0, 0, 8, 0, 0x228, 0, 0, 1, 0, 0, 0}, {empty_name + 1522, 4, 0, -1, 0, 1, 3, 7, 2, 120, 2, 17, 6, 0, 0, 6, 1, 0, 2, 0, 4, 4, 0, 0, 0, 0, 1, 6, 0, 0}};
int level_experience[9] = {0, 20, 60, 120, 200, 0x12C, 0x1C2, 0x258, 0x3E8};  /* experience at which each level begins */
struct Race_Type race_types[14] = {{empty_name + 336, 3, {20, 10, 25}, 15, 2, 0},
    {empty_name + 1528, 2, {11, 13}, 5, 0, 0},
    {empty_name + 1537, 2, {25, 14}, 2, -2, 1},
    {empty_name + 473, 3, {33, 11, 14}, 5, -1, 0},
    {empty_name + 1546, 4, {9, 13, 20, 24}, 7, -2, 0},
    {empty_name + 1554, 5, {10, 17, 24, 6, 14}, 5, -1, 2},
    {empty_name + 1560, 4, {20, 6, 9, 13}, 15, 0, 0},
    {empty_name + 1569, 2, {24, 14}, 5, -2, 1},
    {empty_name + 1578, 1, {11}, 10, 0, 0},
    {empty_name + 1587, 3, {23, 17, 13}, 5, -1, 2},
    {empty_name + 1595, 7, {7, 10, 17, 24, 34, 12, 15}, 10, 1, 2},
    {empty_name + 1605, 2, {14, 21}, 10, -1, 0},
    {empty_name + 1611, 0, {0}, 10, 0, 0},
    {empty_name + 1615, 4, {11, 17, 34, 13}, 3, -2, 2}};
char *unused_blank_arcane_realm_names[2] = {empty_name, empty_name + 1621};  /* "" and "Arcane", just before realm_names */
char *realm_names[3] = {empty_name + 1628, empty_name + 1635, empty_name + 1643};  /* by realm: Nature, Sorcery, Chaos; Life and Death follow in unused_life_realm_name and unused_death_realm_name */
char unused_life_realm_name[2] = "\234!";  /* realm_names[3]: points to "Life" */
char *unused_death_realm_name[1] = {empty_name + 1649};  /* realm_names[4] */
char *city_spell_names[26] = {empty_name + 1655, empty_name + 1668, empty_name + 301, empty_name + 1679, empty_name + 1693, empty_name + 1706, empty_name + 1717, empty_name + 1733, empty_name + 1740, empty_name + 1747, empty_name + 1759, empty_name + 1772, empty_name + 1783, empty_name + 1793, empty_name + 1804, empty_name + 254, empty_name + 1817, empty_name + 1832, empty_name + 1848, empty_name + 1861, empty_name + 280, empty_name + 1872, empty_name + 1887, empty_name + 1900, empty_name + 314, empty_name + 1917};
int unit_enchantment_upkeep[32] = {2, 2, 0, 1, 1, 3, 10, 1, 1, 1, 5, 1, 5, 1, 1, 10, 10, 3, 1, 5, 2, 1, 2, 1, 2, 1, 4, 1, 5, 2, 2, 5};  /* mana per turn, by bit of a unit's enchantments */
int city_spell_upkeep[26] = {2, 10, 0, 4, 2, 5, 3, 5, 25, 5, 5, 5, 5, 5, 1, 5, 8, 3, 2, 2, 5, 2, 8, 5, 5, 0};  /* mana per turn, by city_spells entry */
int enchantment_upkeep[30] = {15, 10, 40, 5, 5, 50, 200, 7, 10, 10, 40, 15, 20, 10, 40, 10, 10, 10, 3, 10, 5, 10, 3, 3, 0x2811, 0x281A, 0x2823, 0x282E, 0x2836, 0x283D};  /* 0-23 mana per turn by wizard enchantments entry; 24-29 point to the personality names */
/* Changed in CP 1.60 (W035DIPL): a Chaotic wizard's personality modifier starts at 20 instead of
   30. Changed in CP 1.60 (W036AI): the values by personality added to the chance of turning hostile
   and to the weight of harmful spells (entries 11-16) are 1000, 500, 200, 200, -200 and -200
   instead of 40, 20, 10, 10, -40 and -20. */
int personality_relation_bonus[17] = {0, 10, 20, 30, 40, 50, 0x2846, 0x2851, 0x285C, 0x2866, 0x2874, 40, 20, 10, 10, -40, -20};  /* 0-5 by personality, added to relations scores; 6-10 point to the objective names; 11-16 by personality, added to the chance of turning hostile */
/* Changed in CP 1.60 (IW005): the rows are Easy, Normal, Hard, Extreme and Impossible, the
   computer's power bonus being 125%, 150% and 200% on Easy to Hard, its research 110% on Hard and
   130% on Extreme and its upkeep 40% on Extreme. */
int ai_difficulty_percent[5][8] ={{100, 100, 100, 100, 100, 100, 100, 100}, {100, 100, 125, 125, 125, 100, 125, 90}, {150, 150, 150, 150, 150, 100, 150, 75}, {200, 200, 200, 200, 200, 110, 200, 60}, {0x190, 0x190, 0x190, 0x190, 0x190, 150, 0x190, 30}};  /* [game_difficulty][kind]: computer players' percent of 0 population growth, 1 growth chance, 2 production, 3 gold, 4 power, 5 research, 6 food, 7 upkeep and maintenance */
/* Changed in CP 1.60 (IW006): a Perfectionist's bonus is 0 for housing and 15 for money, a
   Theurgist's 15 for religion and research, a Militarist's 15 for military, and an Expansionist's 5
   for military and 10 for food. */
char ai_building_objective_bonus[10][5] = {{0, 0, 0, 5, 0}, {0, 0, 0, 5, 0}, {0, 0, 10, 0, 0}, {0, 0, 10, 0, 0}, {0, 10, 0, 0, 2}, {0, 0, 0, 5, 0}, {0, 0, 0, 5, 0}, {0, 5, 0, 0, 5}, {0, 5, 0, 0, 3}, {0, 0, 0, 0, 10}};  /* [building category][objective]: added to a computer player's build weight */
/* Changed in CP 1.60 (IW006): housing and trade goods weigh 1 instead of 10, money 20, religion 22,
   research 12, military 15, production 18, food 18 and ships 7. */
int ai_building_category_weight[10] = {10, 15, 30, 10, 10, 15, 15, 10, 10, 10};  /* by building category: a computer player's build weight */
unsigned _ovrbuffer = 0x1000;
char alchemy_name[6] = "Alchem";  /* "Alchemy" with unused_alchemy_name_last_letter and empty_name's first byte */
char unused_alchemy_name_last_letter[1] = {121};
char empty_name[2040] = "\000Warlord\000Chaos Mastery\000Nature Mastery\000Sorcery Mastery\000Infernal Power\000Divine Power\000Sage Master\000Channeler\000Myrran\000Archmage\000Mana Focusing\000Node Mastery\000Famous\000Runemaster\000Conjurer\000Charismatic\000Artificer\000Outpost\000Hamlet\000Village\000Town\000City\000Capital\000Summoning Circle\000Earth Gate\000Stream Of Life\000Astral Gate\000Fortress\000Dark Rituals\000Altar of Battle\000Dwarf\000Barbarian\000Sage\000Dervish\000Beastmaster\000Bard\000Orc Warrior\000Healer\000Huntress\000Thief\000Druid\000War Monk\000Warrior Mage\000Magician\000Assassin\000Wind Mage\000Ranger\000Draconian\000Witch\000Golden One\000Ninja\000Rogue\000Amazon\000Warlock\000Unknown\000Illusionist\000Swordsman\000Priestess\000Paladin\000Black Knight\000Elven Archer\000Necromancer\000Chaos Warrior\000Chosen\000Trireme\000Galley\000Catapult\000Warship\000Spearmen\000Swordsmen\000Bowmen\000Cavalry\000Shaman\000Settlers\000Berserkers\000Halberdiers\000Priests\000Magicians\000Engineers\000Centaurs\000Manticores\000Minotaurs\000Nightblades\000Warlocks\000Nightmares\000Doom Drakes\000Air Ship\000Hammerhands\000Steam Cannon\000Golem\000Wolf Riders\000Slingers\000Longbowmen\000Elven Lords\000Pegasai\000Pikemen\000Paladins\000Stag Beetle\000Javelineers\000Dragon Turtle\000Horsebowmen\000Rangers\000Griffins\000Wyvern Riders\000War Trolls\000War Mammoths\000Magic Spirit\000Hell Hounds\000Gargoyles\000Fire Giant\000Fire Elemental\000Chaos Spawn\000Chimera\000Doom Bat\000Efreet\000Hydra\000Great Drake\000Skeletons\000Ghouls\000Night Stalker\000Werewolves\000Demon\000Wraiths\000Shadow Demons\000Death Knights\000Demon Lord\000Zombies\000Unicorns\000Guardian Spirit\000Angel\000Arch Angel\000War Bears\000Sprites\000Cockatrices\000Basilisk\000Giant Spiders\000Stone Giant\000Colossus\000Gorgons\000Earth Elemental\000Behemoth\000Great Wyrm\000Floating Island\000Phantom Beast\000Phantom Warriors\000Storm Giant\000Air Elemental\000Djinn\000Sky Drake\000Nagas\000Beastmen\000Dark Elf\000Dwarven\000Gnoll\000Halfling\000High Elf\000High Men\000Klackon\000Lizardman\000Nomad\000Orc\000Troll\000Arcane\000Nature\000Sorcery\000Chaos\000Death\000Wall of Fire\000Chaos Rift\000Evil Presence\000Cursed Lands\000Pestilence\000Cloud of Shadow\000Famine\000Flying\000Nature Ward\000Sorcery Ward\000Chaos Ward\000Life Ward\000Death Ward\000Nature's Eye\000Stream of Life\000Gaia's Blessing\000Inspirations\000Prosperity\000Heavenly Light\000Consecration\000Wall of Darkness\000Nightshade\000Maniacal\000Ruthless\000Aggressive\000Chaotic\000Lawful\000Peaceful\000Pragmatist\000Militarist\000Theurgist\000Perfectionist\000Expansionist";  /* "", then the retort, city size, unit, race, realm, city spell, personality and objective names */
/* WIZARDS.EXE's start: reads CONFIG.MOM and MAGIC.SET, starts the sound drivers, resumes the game
   MAGIC.EXE left in SAVE9.GAM, gives the overlays the free EMS and runs the game's screens until it quits. */
void far main(void)
{
    int free_ems_pages;
    int file;
    int save_number;
    int music_io;
    int music_irq;
    int digi_drv;
    int digi_io;
    int digi_irq;
    int digi_dma;
    char file_name[40];
    char found_name[30];  /* also the save number's digits */
    register int music_drv;
    register int music_dma;

    reserved_emm_left = 0x9e;
    if (!Find_File("CONFIG.MOM", found_name))
        Quit_With_Message("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    file = fopen("CONFIG.MOM", "rb");
    fread(&config_file_digi_io, 0x12, 1, file);
    fclose(file);
    Load_Settings_File();
    /* CONFIG.MOM's first card, in config_file_digi_*, goes to the music driver (Init_Sound_Drivers' order), the
       second, in config_file_midi_*, to the digi driver. Each INSTALL card code becomes a SNDDRV.LBX driver number;
       a -1 setting lets the driver find its own. */
    /* LATENT BUG: a card code not listed here would start the sound drivers with a stray driver number.
       Only the switch's cases set music_drv (and below, digi_drv); INSTALL writes no other code. */
    music_io = config_file_digi_io;
    music_irq = config_file_digi_irq;
    music_dma = -1;
    switch (config_file_digi_driver) {
    case 0: music_drv = 0; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 1: music_drv = 1; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x10: music_drv = 2; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x12: music_drv = 3; music_irq = -1; music_dma = -1; break;
    case 0x18: music_drv = 4; music_irq = -1; music_dma = -1; break;
    case 0x20: music_drv = 5; music_irq = -1; music_dma = -1; break;
    case 0x19: music_drv = 6; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x21: music_drv = 7; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x22: music_drv = 8; music_io = -1; music_irq = -1; music_dma = -1; break;
    case 0x30: music_drv = 9; music_dma = -1; break;
    case 0x31: music_drv = 9; music_dma = -1; break;
    case 0x38: music_drv = 10; music_dma = -1; break;
    }
    if (music_drv >= 9) {
        DOS_Print_String("Initializing Roland Drivers...$");
        Mark_Time();
        Wait_Ticks_After_Mark(2);
    }
    digi_io = config_file_midi_io;
    digi_irq = config_file_midi_irq;
    digi_dma = config_file_midi_dma;
    switch (config_file_midi_driver) {
    case 0: digi_drv = 0; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 1: digi_drv = 1; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x10: digi_drv = 0; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x12: digi_drv = 3; break;
    case 0x18: digi_drv = 4; break;
    case 0x20: digi_drv = 5; music_irq = digi_irq; music_dma = digi_dma; break;  /* the music driver gets this card's IRQ and DMA */
    case 0x19: digi_drv = 6; digi_io = -1; break;
    case 0x21: digi_drv = 7; digi_io = -1; break;
    case 0x22: digi_drv = 8; break;
    case 0x30: digi_drv = 9; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x31: digi_drv = 9; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case 0x38: digi_drv = 10; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    }
    if (music_drv == 2)
        digi_drv = 2;
    if (sound_mode > 2 || sound_mode < 0)  /* moot: sound_mode is set to 2 below */
        sound_mode = 0;
    input_mode = 1;
    /* A save slot whose SAVEn.GAM is gone is freed and its name cleared, in MAGIC.SET too. */
    for (save_number = 1; save_number < 9; save_number++) {
        if (save_slot_used[save_number - 1] != 0) {
            itoa(save_number, found_name, 10);
            strcpy(file_name, "SAVE");
            strcat(file_name, found_name);
            strcat(file_name, ".GAM");
            Find_File(file_name, found_name);
            if (found_name[0] == 0) {
                save_slot_used[save_number - 1] = 0;
                strcpy(saved_game_names[save_number - 1], empty_name);
                file = fopen("MAGIC.SET", "wb");
                fwrite(&sound_effects, 0x1d2, 1, file);
                fclose(file);
            }
        }
    }
    Set_Required_EMM(0xa8c);
    Set_Required_Free_Memory(0x247);
    input_mode = 1;
    sound_mode = 2;
    Init_Graphics_Sound_And_Input(input_mode, sound_mode, "FONTS.LBX", music_drv, music_io, music_irq, music_dma,
        digi_drv, digi_io, digi_irq, digi_dma);
    Disable_Debug();
    Disable_Cancel();
    Allocate_Game_Data(0x11f8);
    Load_Game(8);
    Load_Game_Resources();
    /* Pseudo-registers: EMS function 59h called in the routine itself (ASSEMBLY.md). Subfunction 1 gives
       the unallocated raw pages in BX; the overlays get them all, once a handle "OVERXYZ" has taken and
       released them. */
    _AX = 0x5901;
    geninterrupt(0x67);
    free_ems_pages = _BX;
    if (free_ems_pages != 0) {
        emm_overlay_handle = EMM_Allocate_Named_Handle(free_ems_pages, "OVERXYZ");
        EMM_Release_Handle(emm_overlay_handle);
        _OvrInitEms(0, 0, free_ems_pages);
    } else
        emm_overlay_handle = 0;
    Load_Palette(0, -1);
    Build_Remap_Tables();
    Set_Pressed_Text_Offset(1, 1);
    Cycle_Palette_Color(0xc6, 0x28, 0, 0, 0x3f, 0, 0, 1);
    Apply_Palette();
    Fade_In_4_Steps();
    cur_screen = 5;
    unused_neutral_banner = 5;
    Clear_Controls();
    Init_Resumed_Game();
    spell_of_mastery_winner = -1;
    Run_Game_Screens();
    Empty_Exit_Hook();
    Quit_With_Memory_Report();
}

/* Runs the game: shows the screen cur_screen names, then the one it leaves set, until one quits
   (cur_screen 4); after the load/save screen, starts or stops the music if its setting changed. */
void far Run_Game_Screens(void)
{
    int done;
    int old_background_music;

    done = 0;
    while (!done) {
        Clear_Controls();
        Set_Mouse_Regions(1, &standard_mouse_regions[0]);
        switch (cur_screen) {
        case 0:
            Run_City_Screen();
            break;
        case 1:
            old_background_music = background_music;
            Run_Load_Save_Screen();
            spell_of_mastery_winner = -1;
            city_razed = 0;
            if (old_background_music != background_music) {
                if (background_music == 1)
                    Play_Background_Music();
                else
                    Stop_Music();
            }
            break;
        case 4:
            done = 1;
            break;
        case 5:
            Run_Main_Screen();
            break;
        case 2:
            Run_Army_List_Screen();
            break;
        case 3:
            Run_Cities_Screen();
            break;
        case 6:
            Run_Magic_Screen();
            break;
        case 7:
            Run_Road_Building_Screen();
            break;
        case 8:
            Run_Build_Screen();
            break;
        case 9:
            Run_Hero_Items_Screen();
            break;
        case 10:
            Run_Next_Turn();
            break;
        case 12:
            Run_Overland_Spell_Book();
            break;
        case 14:
            Run_Advisor(-1);
            break;
        case 15:
            Run_Diplomacy_Screen();
            break;
        }
    }
}

/* Shows the back page with the transition screen_transition asks for (1 wipe, 2 fade in, 3
   dissolve, 4 zoom, 5 palette only, else a plain flip), then resets it to none. */
void far Show_Back_Page(void)
{
    switch (screen_transition) {
    case 1:
        Left_To_Right_Wipe_To_Back_Page();
        break;
    case 2:
        Draw_Controls_And_Flip();
        Fade_In_4_Steps();
        break;
    case 3:
        Apply_Palette();
        Dissolve_To_Back_Page();
        break;
    case 5:
        Apply_Palette();
        break;
    case 4:
        Zoom_To_Back_Page(transition_zoom_x, transition_zoom_y, transition_zoom_steps, screen_space + 0x190);
        break;
    default:
        Apply_Palette();
        Draw_Controls_And_Flip();
        break;
    }
    screen_transition = 0;
}

/* Fades the whole screen to black in four steps of 25%, one tick each. */
void far Fade_Out_4_Steps(void)
{
    int fade_percent;
    for (fade_percent = 25; fade_percent < 101; fade_percent += 25) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen in from black in four steps (75%, 50%, 25%, 0% faded), one tick each;
   it starts at 75%, as if the screen were already black. */
void far Fade_In_4_Steps(void)
{
    int fade_percent;
    for (fade_percent = 75; fade_percent >= 0; fade_percent -= 25) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Sets up the game WIZARDS.EXE resumes from SAVE9.GAM at startup: recomputes what the save does not
   keep, clears the path cache and the computer wizards' plans, and finds whose Time Stop is in effect. */
void far Init_Resumed_Game(void)
{
    int i;
    city_razed = 0;
    human_player = 0;
    screen_transition = 0;
    Update_City_Areas();
    Init_Loaded_Game();
    Set_Unit_Type_Upkeep_And_Sounds();
    Explore_Hook_Near_Human_Cities();
    List_Squares_With_Flag_40();
    Update_All_Cities();
    num_cur_group_units = 0;
    Play_Background_Music();
    Load_Pictures_For_Overland();
    Update_Road_Connections();
    Delete_Dead_Units();
    Reset_Computer_Unit_Turns();
    for (i = 1; i < num_players; i++)
        wizard_records[i].average_unit_cost = 0;
    Reset_Overland_View();
    if (game_difficulty == 0)
        random_events_enabled = 0;
    for (i = 0; i < 100; i++)
        path_cache[i].start_x = -1;
    path_cache_idx = -1;
    Build_Landmass_Square_Lists();
    Build_Coastal_Square_Lists();
    for (i = 0; i < num_players; i++)
        ai_landmass_plan_countdown[i] = 0;
    time_stop_player = 0;
    for (i = 0; i < num_players; i++)
        if (wizard_records[i].enchantments[6] > 0)  /* Time Stop */
            time_stop_player = i + 1;
}

/* Picks one of count choices at random, each as likely as its weight; returns 0 if all weigh
   nothing. Halves every weight, in the caller's array, until they sum to less than 512. */
int far Pick_By_Weight(int *weight_list, int count)
{
    int i, remaining, pick, j;
    register int *weights = weight_list;
    register unsigned total;

restart:
    total = 0;
    for (i = 0; i < count; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < count; j++)
                weights[j] = (unsigned)weights[j] >> 1;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    remaining = Roll_Die(total) - weights[0];
    pick = 0;
    while (remaining > 0 && pick < count - 1) {
        pick++;
        remaining = remaining - weights[pick];  /* not -=, which compiles differently */
    }
    return pick;
}

/* Pick_By_Weight for long weights: picks one of count choices at random, each as likely as its
   weight; returns 0 if all weigh nothing. Halves every weight until they sum to less than 512. */
int far Pick_By_Long_Weight(long *weight_list, int count)
{
    long total;
    int i, remaining, pick, j;
    register long *weights = weight_list;

restart:
    total = 0;
    for (i = 0; i < count; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < count; j++)
                weights[j] = weights[j] / 2;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    remaining = Roll_Die((int)total) - weights[0];
    pick = 0;
    while (remaining > 0 && pick < count - 1) {
        pick++;
        remaining -= (int)weights[pick];
    }
    return pick;
}

/* Adds a random 1 to amount to each nonzero value, in the caller's array, and returns the index
   of the highest value then (the first, of equals). Nothing calls it. */
int far Unused_Pick_Highest_Plus_Random(unsigned *value_list, int count, int amount)
{
    unsigned best;
    int pick;
    register unsigned *values = value_list;
    register int i;

    for (i = 0; i < count; i++)
        if (values[i] != 0)
            values[i] += Roll_Die(amount);
    best = values[0];
    pick = 0;
    for (i = 1; i < count; i++)
        if (values[i] > best) {
            pick = i;
            best = values[i];
        }
    return pick;
}

/* Unused_Pick_Highest_Plus_Random for long values: adds a random 1 to amount to each nonzero value and returns the
   index of the highest value then (the first, of equals). Nothing calls it. */
int far Unused_Pick_Max_Long_Plus_Random(long *values, int count, int amount)
{
    long best;
    int pick;
    register int i;

    for (i = 0; i < count; i++)
        if (values[i] != 0)
            values[i] += Roll_Die(amount);
    best = values[0];
    pick = 0;
    for (i = 1; i < count; i++)
        if (values[i] > best) {
            pick = i;
            best = values[i];
        }
    return pick;
}

/* Empty: called by Zoom_Window_To (Expanding Help's zoom of a window) instead of zooming when Expanding
   Help is off. */
void far Empty_Expanding_Help_Off_Hook(void)
{
}

/* Empty: called by Zoom_Window_To (Expanding Help's zoom of a window) just before its five steps. */
void far Empty_Window_Zoom_Start_Hook(void)
{
}

/* Plays the button click sound (SOUNDFX.LBX entry 2) if Sound Effects is on. */
void far Play_Click_Sound(void)
{
    if (sound_effects == 1)
        Play_Music_Or_Sound(button_click_sound);
}

/* Plays the warning sound (SOUNDFX.LBX entry 0, game_warning_sound) if Sound Effects is on: for the warning
   box, and for a spell that fizzles in auto combat. */
void far Play_Warning_Sound(void)
{
    if (sound_effects == 1)
        Play_Music_Or_Sound(game_warning_sound);
}

/* Plays the button click sound, the same as Play_Click_Sound; used for the spell book's page turns
   and close, scrolling, Reject on a hero or mercenary offer and picking a unit or item. */
void far Play_Click_Sound_2(void)
{
    if (sound_effects == 1)
        Play_Music_Or_Sound(button_click_sound);
}

/* Empty: called each time WIZARDS.EXE is left, at the end of main and before running MAGIC.EXE
   on quitting, winning or losing. */
void far Empty_Exit_Hook(void)
{
}

