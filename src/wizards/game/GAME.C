#include <dos.h>
#include "GLOBALS.H"
/* [banner][shade]: rows 0-5 replace picture colours 0xD6-0xDA (row 5 neutral); row 6 one colour per banner,
   banner 5's being neutral_banner_color */
unsigned char banner_colors[7][5] = {
    {0x69, 0x6A, 0x6B, 0x6C, 0x6D},
    {0x49, 0x4A, 0x4B, 0x4C, 0x4D},
    {0x79, 0x7A, 0x7B, 0x7C, 0x7D},
    {0xC9, 0xA5, 0xCB, 0xA6, 0x2D},
    {0xA0, 0xA1, 0xA2, 0xB2, 0xB4},
    {0x30, 0x31, 0x32, 0x33, 0x34},
    {0x62, 0xD8, 0x7B, 0x2B, 0xB3}
};
unsigned char neutral_banner_color = 0x32;  /* colour of the neutral player (banner 5) on the map */
int unused_banner_shades[16] = {  /* three each: red, purple, white, green, blue */
    0xC9, 0xA5, 0xCB,
    0x79, 0x7A, 0x7B,
    0x0D, 0x0E, 0x0F,
    0x49, 0x4A, 0x4B,
    0x69, 0x6A, 0x6B,
    0x00
};
struct Ai_Landmass_Plan ai_landmass_plans[2][5];  /* [plane][player] */
int *summoning_circle_countdown;
int *ai_new_landmass_y[2];
int *ai_new_landmass_x[2];
int *unused_8FA2;
int *unused_8FA4;
int *unused_8FA6;
int *unused_8FA8;
int *ai_landmass_plan_countdown;
int *ai_new_landmass[2]; /* [plane][player]: square_landmass index of the free landmass to settle; 0 none */
int *ai_target_landmass[2]; /* [plane][player]: square_landmass index of the landmass to attack; 0 none */
char ai_outpost_landmasses[2][8];  /* [plane]: a bit per landmass; nothing sets it */
int unused_8FC4;
int unused_8FC6;
int ai_target_value[MAX_AI_TARGETS];  /* weight of each target; 0 once a stack is sent there */
int ai_target_strength[MAX_AI_TARGETS];  /* strength of the units guarding each target (unit ratings / 10) */
int ai_target_y[MAX_AI_TARGETS];
int ai_target_x[MAX_AI_TARGETS];
char unused_ai_target_bytes[2];
int ai_num_targets;
int ai_num_transports;
int ai_num_pickup_points;
int ai_pickup_plane[MAX_AI_PICKUPS];  /* -1 once enough units are headed there */
int ai_pickup_y[MAX_AI_PICKUPS];
int ai_pickup_x[MAX_AI_PICKUPS];
int *ai_landmass_surplus[2];  /* [plane][landmass], shares ai_landmass_enemy_strength's buffer: own strength
                                 less own value / 10 and enemy strength, less 25 if positive */
int *unused_ai_landmass_enemy_value[2];  /* [plane][landmass]: value of hostile and neutral cities and of
                                            nodes not the wizard's */
int *ai_landmass_own_value[2];  /* [plane][landmass]: value of the wizard's own cities and nodes */
unsigned *ai_landmass_enemy_strength[2];  /* [plane][landmass]: strength of other players' units and lair
                                             guards, unit ratings / 10 */
unsigned *ai_landmass_own_strength[2];  /* [plane][landmass]: strength of the wizard's own groups, unit ratings / 10 */
struct Enemy_Group *enemy_groups;
struct Ai_Group *ai_own_groups;
int ai_num_enemy_groups;
int ai_num_own_groups;
int ai_hostile_wizards[NUM_PLAYERS];
int ai_num_hostile_wizards;
char *unused_ai_known_spells;  /* spell indices of the wizard's known spells, but for some AI groups; count
                                  in ai_num_known_spells */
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
struct Mouse_Region standard_mouse_regions[5] =
    {{CURSOR_HAND, 0, 0, 0, 319, 199}, {CURSOR_NONE, 0, 0, 0, 319, 199}, {CURSOR_WAIT, 0, 0, 0, 319, 199},
    {CURSOR_HAND, 0, 0, 0, 319, 199}, {CURSOR_MOVE, 4, 0, 0, 319, 158}};
char unused_bit_masks[6] = {1, 2, 4, 8, 16, 32};
char *retort_names[NUM_RETORTS] = {"Alchemy", "Warlord", "Chaos Mastery", "Nature Mastery", "Sorcery Mastery",
    "Infernal Power", "Divine Power", "Sage Master", "Channeler", "Myrran", "Archmage", "Mana Focusing",
    "Node Mastery", "Famous", "Runemaster", "Conjurer", "Charismatic", "Artificer"};
int random_events_on = 1;  /* never cleared; 0 would end every random event */
/* 0-5 the city sizes, 6-12 the city features of city_view_areas buildings 100-106 */
char *city_size_names[13] = {"Outpost", "Hamlet", "Village", "Town", "City", "Capital", "Summoning Circle",
    "Earth Gate", "Stream Of Life", "Astral Gate", "Fortress", "Dark Rituals", "Altar of Battle"};
int unused_0170[11][2] = {
    {140, 0},
    {130, 5},
    {120, 10},
    {110, 15},
    {100, 20},
    {90, 25},
    {80, 30},
    {70, 35},
    {60, 40},
    {50, 45},
    {40, 50}
};
/* Changed in CP 1.60 (IW003): a Trireme or Galley carries 8 units. Changed in CP 1.60 (W317FIX): a
   Floating Island has Death Immunity and its name no longer shows its race. */
struct Unit_Type unit_types[NUM_UNIT_TYPES] = {
    {"Dwarf", 5, 0, RANGED_NONE, 0, 0, 4, 10, 4, 100, 2, RACE_DWARVEN, 10, 0, 0, 10, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0},
    {"Barbarian", 5, 3, RANGED_THROWN, 0, 0, 3, 6, 4, 100, 2, RACE_BARBARIAN, 17, 0, 1, 9, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Sage", 1, 6, RANGED_ILLUSION, 0, 0, 4, 6, 4, 100, 2, RACE_HIGH_MEN, 28, 3, 2, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Dervish", 4, 4, RANGED_BOW, 8, 0, 4, 6, 4, 100, 2, RACE_HIGH_MEN, 2, 1, 3, 6, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Beastmaster", 5, 0, RANGED_NONE, 0, 0, 4, 6, 4, 100, 2, RACE_BEASTMEN, 18, 0, 4, 7, 3, 0, 1, 0, 0,
     ABILITY_CAVALRY | ABILITY_FORESTER, 0, 0, 0, 0, 0},
    {"Bard", 4, 0, RANGED_NONE, 0, 0, 5, 6, 4, 100, 2, RACE_HIGH_MEN, 22, 0, 5, 6, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Orc Warrior", 6, 3, RANGED_THROWN, 0, 0, 4, 6, 4, 100, 2, RACE_ORC, 6, 0, 6, 8, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0},
    {"Healer", 3, 6, RANGED_HOLY, 0, 0, 5, 7, 4, 100, 2, RACE_HIGH_MEN, 30, 0, 7, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, ABILITY_HEALER, 0, 0},
    {"Huntress", 5, 4, RANGED_BOW, 8, 0, 3, 6, 4, 100, 2, RACE_HIGH_MEN, 31, 1, 8, 7, 1, 0, 1, 0, 0,
     ABILITY_FORESTER | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0},
    {"Thief", 5, 0, RANGED_NONE, 0, 0, 5, 6, 4, 100, 2, RACE_HIGH_MEN, 32, 0, 9, 7, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Druid", 1, 8, RANGED_NATURE, 0, 0, 5, 6, 4, 150, 3, RACE_HIGH_MEN, 12, 3, 10, 5, 3, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, ABILITY_PURIFY, 0, 0},
    {"War Monk", 6, 0, RANGED_NONE, 0, 0, 5, 6, 4, 150, 3, RACE_HIGH_MEN, 20, 0, 11, 6, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Warrior Mage", 4, 4, RANGED_FIREBALL, 0, 0, 4, 6, 4, 150, 3, RACE_HIGH_MEN, 26, 2, 12, 7, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Magician", 1, 8, RANGED_FIREBALL, 0, 0, 5, 10, 4, 150, 3, RACE_HIGH_MEN, 15, 3, 13, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, 0},
    {"Assassin", 3, 0, RANGED_NONE, 0, 0, 5, 6, 4, 150, 3, RACE_HIGH_MEN, 33, 0, 14, 6, 1, 0, 1, 0, 5,
     ABILITY_CAVALRY, 0, 0, 0, ABILITY_POISON, 0},
    {"Wind Mage", 1, 6, RANGED_ICE_BOLT, 0, 0, 5, 6, 4, 200, 4, RACE_HIGH_MEN, 19, 3, 15, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MISSILES_IMMUNITY, 0, ABILITY_WIND_WALKING, 0, 0},
    {"Ranger", 6, 5, RANGED_BOW, 8, 0, 5, 6, 4, 200, 4, RACE_HIGH_MEN, 25, 1, 16, 8, 2, 0, 1, 0, 0,
     ABILITY_CAVALRY | ABILITY_FORESTER | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0},
    {"Draconian", 7, 5, RANGED_FIRE_BREATH, 0, 0, 5, 6, 6, 200, 4, RACE_DRACONIAN, 1, 0, 17, 8, 1, 0, 1, 0, 0,
     ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0},
    {"Witch", 1, 8, RANGED_FIREBALL, 0, 0, 5, 6, 4, 200, 4, RACE_HIGH_MEN, 3, 3, 18, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, 0},
    {"Golden One", 6, 6, RANGED_FIREBALL, 0, 0, 6, 6, 4, 200, 4, RACE_HIGH_MEN, 34, 0, 19, 6, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Ninja", 6, 0, RANGED_NONE, 0, 0, 5, 6, 4, 300, 6, RACE_HIGH_MEN, 29, 0, 20, 7, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, ABILITY_INVISIBILITY, 0, 0},
    {"Rogue", 7, 0, RANGED_NONE, 0, 0, 5, 6, 4, 300, 6, RACE_HIGH_MEN, 8, 0, 21, 8, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Amazon", 7, 4, RANGED_THROWN, 0, 0, 4, 6, 4, 300, 6, RACE_HIGH_MEN, 13, 0, 22, 8, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Warlock", 1, 8, RANGED_LIGHTNING, 0, 0, 5, 10, 4, 300, 6, RACE_HIGH_MEN, 21, 3, 23, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MISSILES_IMMUNITY, 0, 0, 0, 0},
    {"Unknown", 5, 5, RANGED_FIREBALL, 0, 0, 4, 10, 4, 300, 6, RACE_HIGH_MEN, 5, 2, 24, 8, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Illusionist", 1, 5, RANGED_ILLUSION, 0, 0, 4, 6, 4, 500, 10, RACE_HIGH_MEN, 24, 3, 25, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MISSILES_IMMUNITY, 0, 0, ABILITY_ILLUSION, 0},
    {"Swordsman", 6, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 7, 0, 26, 10, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Priestess", 2, 8, RANGED_HOLY, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 23, 3, 27, 5, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Paladin", 9, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 14, 0, 28, 8, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MAGIC_IMMUNITY, 0, ABILITY_HEALER,
     ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0},
    {"Black Knight", 9, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 16, 0, 29, 10, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MAGIC_IMMUNITY, 0, 0, ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0},
    {"Elven Archer", 5, 8, RANGED_BOW, 8, 0, 6, 6, 4, 500, 10, RACE_HIGH_ELF, 27, 1, 30, 6, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY | ABILITY_FORESTER, 0, 0, 0, 0, 0},
    {"Knight", 8, 0, RANGED_NONE, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 9, 0, 31, 9, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Necromancer", 1, 7, RANGED_DEATH_BOLT, 0, 0, 5, 6, 4, 500, 10, RACE_HIGH_MEN, 11, 3, 32, 5, 1, 0, 1, 0,
     0, ABILITY_CAVALRY, ABILITY_MISSILES_IMMUNITY, 0, 0, ABILITY_LIFE_STEAL, 0},
    {"Chaos Warrior", 8, 8, RANGED_LIGHTNING, 0, 0, 5, 9, 4, 500, 10, RACE_HIGH_MEN, 4, 2, 33, 8, 1, 0, 1, 0,
     0, ABILITY_CAVALRY, 0, 0, 0, ABILITY_ARMOR_PIERCING, 0},
    {"Chosen", 12, 0, RANGED_NONE, 0, 0, 8, 12, 4, 600, 0, RACE_LIFE, 0, 0, 39, 12, 1, 0, 1, 0, 0,
     ABILITY_CAVALRY, ABILITY_MISSILES_IMMUNITY | ABILITY_MAGIC_IMMUNITY, 0, 0, 0, 0},
    {"Trireme", 6, 0, RANGED_NONE, 0, 0, 4, 4, 4, 60, 2, RACE_NONE, BUILDING_SHIP_WRIGHTS_GUILD, 0, 0, 10, 1,
     2, 1, 0, 0, ABILITY_SAILING, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Galley", 8, 2, RANGED_BOW, 8, 0, 4, 6, 6, 100, 2, RACE_NONE, BUILDING_SHIP_YARD, 0, 0, 20, 1, 5, 1, 0, 0,
     ABILITY_SAILING, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Catapult", 0, 10, RANGED_ROCK, 10, 0, 2, 4, 2, 100, 2, RACE_NONE, BUILDING_MECHANICIANS_GUILD, 0, 0, 10,
     1, 0, 1, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_WALL_CRUSHER | ABILITY_LONG_RANGE, 0, 0},
    {"Warship", 10, 10, RANGED_ROCK, 99, 0, 5, 7, 8, 160, 2, RACE_NONE, BUILDING_MARITIME_GUILD,
     BUILDING_BARRACKS, 0, 30, 1, 3, 1, 0, 0, ABILITY_SAILING, ABILITY_RACE_IN_NAME, 0,
     ABILITY_LONG_RANGE, 0, 0},
    {"Spearmen", 1, 1, RANGED_THROWN, 0, 0, 2, 5, 2, 15, 1, RACE_BARBARIAN, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 1, RANGED_THROWN, 0, 0, 2, 5, 2, 30, 1, RACE_BARBARIAN, BUILDING_SMITHY,
     BUILDING_BARRACKS, 0, 1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 5, 2, 30, 1, RACE_BARBARIAN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Cavalry", 4, 1, RANGED_THROWN, 0, 0, 2, 5, 4, 60, 1, RACE_BARBARIAN, BUILDING_STABLES, BUILDING_BARRACKS,
     0, 3, 1, 0, 4, 0, 0, ABILITY_CAVALRY, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_FIRST_STRIKE, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 3, 7, 2, 50, 1, RACE_BARBARIAN, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0,
     0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 5, 2, 60, 2, RACE_BARBARIAN, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Berserkers", 7, 3, RANGED_THROWN, 0, 0, 3, 7, 2, 120, 2, RACE_BARBARIAN, BUILDING_ARMORERS_GUILD, 0, 0,
     3, 1, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 2, 0, RANGED_NONE, 0, 0, 2, 5, 2, 20, 1, RACE_BEASTMEN, 0, 0, 0, 2, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 4, 0, RANGED_NONE, 0, 0, 2, 5, 2, 40, 1, RACE_BEASTMEN, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 2, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 5, 0, RANGED_NONE, 0, 0, 3, 5, 2, 80, 2, RACE_BEASTMEN, BUILDING_ARMORY, 0, 0, 2, 1, 0, 6,
     0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Bowmen", 2, 1, RANGED_BOW, 8, 0, 1, 5, 2, 60, 2, RACE_BEASTMEN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     2, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Priests", 4, 4, RANGED_HOLY, 4, 0, 4, 8, 2, 150, 3, RACE_BEASTMEN, BUILDING_PARTHENON, 0, 0, 2, 1, 0, 4,
     0, 0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Magicians", 2, 5, RANGED_FIREBALL, 4, 0, 3, 9, 2, 180, 4, RACE_BEASTMEN, BUILDING_WIZARDS_GUILD, 0, 0, 2,
     1, 0, 4, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0},
    {"Engineers", 2, 0, RANGED_NONE, 0, 0, 1, 5, 2, 60, 2, RACE_BEASTMEN, BUILDING_BUILDERS_HALL, 0, 0, 2, 1,
     0, 6, 1, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_WALL_CRUSHER, 0, 0},
    {"Settlers", 1, 0, RANGED_NONE, 0, 0, 1, 5, 2, 120, 4, RACE_BEASTMEN, 0, 0, 0, 20, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Centaurs", 3, 2, RANGED_BOW, 6, 0, 3, 5, 4, 100, 2, RACE_BEASTMEN, BUILDING_STABLES, BUILDING_BARRACKS,
     0, 3, 1, 0, 4, 0, 0, ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Manticores", 5, 0, RANGED_NONE, 0, 0, 3, 6, 4, 160, 3, RACE_BEASTMEN, BUILDING_ANIMISTS_GUILD,
     BUILDING_BARRACKS, 0, 7, 2, 0, 2, 0, 6, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, 0,
     ABILITY_POISON, 0},
    {"Minotaurs", 12, 0, RANGED_NONE, 0, 2, 4, 7, 2, 200, 4, RACE_BEASTMEN, BUILDING_ARMORERS_GUILD, 0, 0, 12,
     1, 0, 2, 0, 0, 0, 0, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Spearmen", 1, 1, RANGED_DARK_ELF, 4, 0, 2, 7, 2, 25, 1, RACE_DARK_ELF, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 1, RANGED_DARK_ELF, 4, 0, 2, 7, 2, 50, 1, RACE_DARK_ELF, BUILDING_BARRACKS,
     BUILDING_SMITHY, 0, 1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 4, 1, RANGED_DARK_ELF, 4, 0, 3, 7, 2, 100, 2, RACE_DARK_ELF, BUILDING_ARMORY, 0, 0, 1, 1,
     0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Cavalry", 4, 1, RANGED_DARK_ELF, 4, 0, 2, 7, 4, 100, 2, RACE_DARK_ELF, BUILDING_BARRACKS,
     BUILDING_STABLES, 0, 3, 1, 0, 4, 0, 0, ABILITY_CAVALRY, ABILITY_RACE_IN_NAME, 0, 0,
     ABILITY_FIRST_STRIKE, 0},
    {"Priests", 3, 6, RANGED_HOLY, 4, 0, 4, 10, 2, 200, 2, RACE_DARK_ELF, BUILDING_PARTHENON, 0, 0, 1, 1, 0, 4,
     0, 0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 7, 2, 150, 3, RACE_DARK_ELF, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Nightblades", 4, 0, RANGED_NONE, 0, 0, 3, 7, 2, 120, 3, RACE_DARK_ELF, BUILDING_FIGHTERS_GUILD, 0, 0, 1,
     1, 0, 6, 0, 1, 0, 0, 0, ABILITY_INVISIBILITY, ABILITY_POISON, 0},
    {"Warlocks", 1, 7, RANGED_FIREBALL, 4, 0, 4, 9, 2, 240, 4, RACE_DARK_ELF, BUILDING_WIZARDS_GUILD, 0, 0, 1,
     1, 0, 4, 0, 0, 0, ABILITY_MISSILES_IMMUNITY, ABILITY_DOOM_BOLT_SPELL, 0, 0, 0},
    {"Nightmares", 8, 5, RANGED_DARK_ELF, 4, 0, 4, 8, 6, 160, 4, RACE_DARK_ELF, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 10, 2, 0, 2, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0},
    {"Spearmen", 1, 1, RANGED_FIRE_BREATH, 0, 0, 3, 6, 4, 25, 1, RACE_DRACONIAN, 0, 0, 0, 1, 1, 0, 8, 0, 0,
     ABILITY_FLYING, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 1, RANGED_FIRE_BREATH, 0, 0, 3, 6, 4, 50, 1, RACE_DRACONIAN, BUILDING_BARRACKS,
     BUILDING_SMITHY, 0, 1, 1, 0, 6, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME,
     0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 4, 1, RANGED_FIRE_BREATH, 0, 0, 4, 6, 4, 100, 2, RACE_DRACONIAN, BUILDING_ARMORY, 0, 0, 1,
     1, 0, 6, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 2, 6, 4, 45, 2, RACE_DRACONIAN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 4, 8, 4, 75, 2, RACE_DRACONIAN, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0,
     0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0,
     ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 4, 10, 4, 180, 3, RACE_DRACONIAN, BUILDING_WIZARDS_GUILD, 0, 0,
     1, 1, 0, 4, 0, 0, ABILITY_FLYING,
     ABILITY_MISSILES_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0,
     0, 0},
    {"Engineers", 1, 1, RANGED_FIRE_BREATH, 0, 0, 2, 6, 4, 100, 2, RACE_DRACONIAN, BUILDING_ANIMISTS_GUILD,
     BUILDING_MECHANICIANS_GUILD, 0, 1, 1, 0, 6, 1, 0, ABILITY_FLYING,
     ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, ABILITY_WALL_CRUSHER, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 2, 6, 2, 150, 3, RACE_DRACONIAN, 0, 0, 0, 10, 1, 0, 1, 0, 0,
     ABILITY_FLYING, ABILITY_FLYING_ANIMATION | ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Doom Drakes", 8, 6, RANGED_FIRE_BREATH, 0, 0, 3, 9, 6, 160, 3, RACE_DRACONIAN, BUILDING_STABLES,
     BUILDING_BARRACKS, 0, 10, 2, 0, 2, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0},
    {"Air Ship", 5, 10, RANGED_ROCK, 10, 0, 5, 8, 8, 200, 4, RACE_DRACONIAN, BUILDING_SHIP_YARD, 0, 0, 20, 2,
     0, 1, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, ABILITY_WALL_CRUSHER, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 8, 2, 50, 2, RACE_DWARVEN, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     3, 1, 0, 6, 0, 0, ABILITY_MOUNTAINEER, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 3, 8, 2, 100, 2, RACE_DWARVEN, BUILDING_ARMORY, 0, 0, 3, 1, 0, 6,
     0, 0, ABILITY_MOUNTAINEER, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 8, 2, 40, 2, RACE_DWARVEN, BUILDING_BUILDERS_HALL, 0, 0, 3, 1, 0,
     6, 2, 0, ABILITY_MOUNTAINEER, ABILITY_RACE_IN_NAME, 0, ABILITY_WALL_CRUSHER, 0, 0},
    {"Hammerhands", 8, 0, RANGED_NONE, 0, 0, 4, 9, 2, 160, 4, RACE_DWARVEN, BUILDING_FIGHTERS_GUILD, 0, 0, 4,
     1, 0, 6, 0, 0, ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0},
    {"Steam Cannon", 0, 12, RANGED_ROCK, 10, 0, 2, 9, 2, 180, 4, RACE_DWARVEN, BUILDING_MINERS_GUILD,
     BUILDING_BARRACKS, 0, 12, 1, 0, 1, 0, 0, ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0},
    {"Golem", 12, 0, RANGED_NONE, 0, 0, 8, 15, 2, 200, 4, RACE_DWARVEN, BUILDING_ARMORERS_GUILD, 0, 0, 20, 1,
     0, 1, 0, 0, 0, ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 8, 2, 150, 2, RACE_DWARVEN, 0, 0, 0, 30, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Spearmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_GNOLL, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 5, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_GNOLL, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 6, 0, RANGED_NONE, 0, 0, 3, 4, 2, 40, 1, RACE_GNOLL, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6, 0,
     0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_NEGATE_FIRST_STRIKE, 0, 0},
    {"Bowmen", 3, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_GNOLL, BUILDING_SAWMILL, BUILDING_BARRACKS, 0, 1,
     1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Settlers", 2, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_GNOLL, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Wolf Riders", 7, 0, RANGED_NONE, 0, 0, 3, 4, 6, 100, 2, RACE_GNOLL, BUILDING_STABLES, BUILDING_BARRACKS,
     0, 5, 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 6, 2, 15, 1, RACE_HALFLING, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 2, 0, RANGED_NONE, 0, 0, 2, 6, 2, 30, 1, RACE_HALFLING, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 1, 1, 0, 8, 0, 0, 0, ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 6, 2, 45, 1, RACE_HALFLING, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, 0, ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Shaman", 1, 2, RANGED_HOLY, 4, 0, 3, 8, 2, 75, 1, RACE_HALFLING, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0, 0,
     0, ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 6, 2, 90, 1, RACE_HALFLING, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_LUCKY | ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Slingers", 1, 2, RANGED_SLING, 6, 0, 2, 6, 2, 100, 1, RACE_HALFLING, BUILDING_ARMORY, 0, 0, 1, 1, 0, 8,
     0, 0, 0, ABILITY_LUCKY, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 1, 2, 6, 2, 15, 1, RACE_HIGH_ELF, 0, 0, 0, 1, 1, 0, 8, 0, 0,
     ABILITY_FORESTER, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 1, 2, 6, 2, 30, 1, RACE_HIGH_ELF, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 1, 1, 0, 6, 0, 0, ABILITY_FORESTER, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 1, 3, 6, 2, 60, 1, RACE_HIGH_ELF, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6,
     0, 0, ABILITY_FORESTER, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Cavalry", 4, 0, RANGED_NONE, 0, 1, 2, 6, 4, 60, 1, RACE_HIGH_ELF, BUILDING_BARRACKS, BUILDING_STABLES, 1,
     3, 1, 0, 4, 0, 0, ABILITY_CAVALRY | ABILITY_FORESTER, ABILITY_RACE_IN_NAME, 0, 0,
     ABILITY_FIRST_STRIKE, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 1, 3, 10, 4, 180, 2, RACE_HIGH_ELF, BUILDING_WIZARDS_GUILD, 0, 0,
     1, 1, 0, 4, 0, 0, ABILITY_FORESTER, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME,
     ABILITY_FIREBALL_SPELL, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 1, 1, 6, 2, 90, 2, RACE_HIGH_ELF, 0, 0, 0, 10, 1, 0, 1, 0, 0,
     ABILITY_FORESTER, ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Longbowmen", 1, 3, RANGED_BOW, 8, 1, 2, 6, 2, 80, 2, RACE_HIGH_ELF, BUILDING_SAWMILL, BUILDING_BARRACKS,
     0, 1, 1, 0, 6, 0, 0, ABILITY_FORESTER, 0, 0, 0, 0, 0},
    {"Elven Lords", 5, 0, RANGED_NONE, 0, 2, 4, 9, 4, 160, 3, RACE_HIGH_ELF, BUILDING_ARMORERS_GUILD, 0, 0, 3,
     1, 0, 4, 0, 0, ABILITY_CAVALRY | ABILITY_FORESTER, 0, 0, 0,
     ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0},
    {"Pegasai", 5, 3, RANGED_BOW, 8, 1, 4, 8, 6, 160, 3, RACE_HIGH_ELF, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 5, 2, 0, 2, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_HIGH_MEN, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_HIGH_MEN, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_HIGH_MEN, BUILDING_SAWMILL, BUILDING_BARRACKS, 0,
     1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Cavalry", 4, 0, RANGED_NONE, 0, 0, 2, 4, 4, 40, 1, RACE_HIGH_MEN, BUILDING_BARRACKS, BUILDING_STABLES, 0,
     3, 1, 0, 4, 0, 0, ABILITY_CAVALRY, ABILITY_RACE_IN_NAME, 0, 0, ABILITY_FIRST_STRIKE, 0},
    {"Priests", 3, 4, RANGED_HOLY, 4, 0, 4, 7, 2, 100, 1, RACE_HIGH_MEN, BUILDING_PARTHENON, 0, 0, 1, 1, 0, 4,
     0, 0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 3, 8, 2, 120, 2, RACE_HIGH_MEN, BUILDING_WIZARDS_GUILD, 0, 0, 1,
     1, 0, 6, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 4, 2, 40, 1, RACE_HIGH_MEN, BUILDING_BUILDERS_HALL, 0, 0, 1, 1,
     0, 6, 1, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_WALL_CRUSHER, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_HIGH_MEN, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Pikemen", 5, 0, RANGED_NONE, 0, 0, 3, 5, 2, 80, 1, RACE_HIGH_MEN, BUILDING_FIGHTERS_GUILD, 0, 0, 1, 1, 0,
     8, 0, 0, 0, 0, 0, ABILITY_NEGATE_FIRST_STRIKE, ABILITY_ARMOR_PIERCING, 0},
    {"Paladins", 6, 0, RANGED_NONE, 0, 0, 5, 8, 4, 200, 3, RACE_HIGH_MEN, BUILDING_CATHEDRAL,
     BUILDING_ARMORERS_GUILD, 0, 4, 1, 0, 4, 0, 1, ABILITY_CAVALRY, ABILITY_MAGIC_IMMUNITY,
     ABILITY_HOLY_BONUS, 0, ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 4, 5, 2, 20, 1, RACE_KLACKON, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 4, 5, 2, 40, 1, RACE_KLACKON, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 5, 5, 2, 80, 1, RACE_KLACKON, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6,
     0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 5, 2, 80, 1, RACE_KLACKON, BUILDING_BUILDERS_HALL, 0, 0, 1, 1, 0,
     6, 1, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_WALL_CRUSHER, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 5, 2, 120, 2, RACE_KLACKON, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Stag Beetle", 15, 5, RANGED_FIRE_BREATH, 0, 0, 7, 6, 4, 160, 2, RACE_KLACKON, BUILDING_STABLES,
     BUILDING_ARMORERS_GUILD, 0, 20, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 3, 4, 2, 10, 1, RACE_LIZARDMAN, 0, 0, 0, 2, 1, 0, 8, 0, 0,
     ABILITY_SWIMMING, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 3, 4, 2, 20, 1, RACE_LIZARDMAN, BUILDING_BARRACKS, BUILDING_SMITHY,
     0, 2, 1, 0, 6, 0, 0, ABILITY_SWIMMING, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 4, 4, 2, 40, 1, RACE_LIZARDMAN, BUILDING_ARMORY, 0, 0, 2, 1, 0, 6,
     0, 0, ABILITY_SWIMMING, ABILITY_RACE_IN_NAME, 0, ABILITY_NEGATE_FIRST_STRIKE, 0, 0},
    {"Javelineers", 4, 3, RANGED_BOW, 6, 0, 4, 5, 2, 80, 2, RACE_LIZARDMAN, BUILDING_FIGHTERS_GUILD, 0, 0, 2,
     1, 0, 6, 0, 0, ABILITY_SWIMMING, 0, 0, 0, 0, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 3, 6, 2, 60, 2, RACE_LIZARDMAN, BUILDING_SHRINE, 0, 0, 2, 1, 0, 4, 0,
     0, ABILITY_SWIMMING, ABILITY_RACE_IN_NAME, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 2, 4, 2, 120, 2, RACE_LIZARDMAN, 0, 0, 0, 20, 1, 0, 1, 0, 0,
     ABILITY_SWIMMING, ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Dragon Turtle", 10, 5, RANGED_FIRE_BREATH, 0, 0, 8, 8, 4, 100, 1, RACE_LIZARDMAN, BUILDING_STABLES,
     BUILDING_ARMORERS_GUILD, 0, 15, 1, 0, 1, 0, 0, ABILITY_SWIMMING, 0, 0, 0, 0, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_NOMAD, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_NOMAD, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     1, 1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_NOMAD, BUILDING_SAWMILL, BUILDING_BARRACKS, 0, 1,
     1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Priests", 3, 4, RANGED_HOLY, 4, 0, 4, 7, 2, 100, 1, RACE_NOMAD, BUILDING_PARTHENON, 0, 0, 1, 1, 0, 4, 0,
     0, 0, ABILITY_RACE_IN_NAME, ABILITY_HEALING_SPELL, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 3, 8, 2, 120, 2, RACE_NOMAD, BUILDING_WIZARDS_GUILD, 0, 0, 1, 1,
     0, 4, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_NOMAD, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Horsebowmen", 4, 2, RANGED_BOW, 8, 0, 2, 4, 4, 60, 1, RACE_NOMAD, BUILDING_STABLES, BUILDING_BARRACKS, 0,
     3, 1, 0, 4, 0, 0, ABILITY_CAVALRY, 0, 0, 0, 0, 0},
    {"Pikemen", 5, 0, RANGED_NONE, 0, 0, 3, 5, 2, 80, 3, RACE_NOMAD, BUILDING_FIGHTERS_GUILD, 0, 0, 1, 1, 0, 8,
     0, 0, 0, 0, 0, ABILITY_NEGATE_FIRST_STRIKE, ABILITY_ARMOR_PIERCING, 0},
    {"Rangers", 4, 3, RANGED_BOW, 8, 0, 4, 6, 4, 120, 2, RACE_NOMAD, BUILDING_ANIMISTS_GUILD,
     BUILDING_BARRACKS, 0, 2, 1, 0, 4, 0, 0, ABILITY_FORESTER | ABILITY_MOUNTAINEER, 0, 0, 0, 0, 0},
    {"Griffins", 9, 0, RANGED_NONE, 0, 0, 5, 7, 4, 200, 2, RACE_NOMAD, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 10, 1, 0, 2, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, 0,
     ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE, 0},
    {"Spearmen", 1, 0, RANGED_NONE, 0, 0, 2, 4, 2, 10, 1, RACE_ORC, 0, 0, 0, 1, 1, 0, 8, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Swordsmen", 3, 0, RANGED_NONE, 0, 0, 2, 4, 2, 20, 1, RACE_ORC, BUILDING_BARRACKS, BUILDING_SMITHY, 0, 1,
     1, 0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD, 0, 0},
    {"Halberdiers", 4, 0, RANGED_NONE, 0, 0, 3, 4, 2, 40, 1, RACE_ORC, BUILDING_ARMORY, 0, 0, 1, 1, 0, 6, 0, 0,
     0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Bowmen", 1, 1, RANGED_BOW, 8, 0, 1, 4, 2, 30, 1, RACE_ORC, BUILDING_SAWMILL, BUILDING_BARRACKS, 0, 1, 1,
     0, 6, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Cavalry", 4, 0, RANGED_NONE, 0, 0, 2, 4, 4, 40, 1, RACE_ORC, BUILDING_BARRACKS, BUILDING_STABLES, 1, 3,
     1, 0, 4, 0, 0, ABILITY_CAVALRY, ABILITY_RACE_IN_NAME, 0, 0, 0, 0},
    {"Shaman", 2, 2, RANGED_HOLY, 4, 0, 3, 6, 2, 60, 1, RACE_ORC, BUILDING_SHRINE, 0, 0, 1, 1, 0, 4, 0, 0,
    0, ABILITY_RACE_IN_NAME, 0, ABILITY_HEALER | ABILITY_PURIFY, 0, 0},
    {"Magicians", 1, 5, RANGED_FIREBALL, 4, 0, 3, 8, 2, 120, 2, RACE_ORC, BUILDING_WIZARDS_GUILD, 0, 0, 1, 1,
     0, 4, 0, 0, 0, ABILITY_MISSILES_IMMUNITY | ABILITY_RACE_IN_NAME, ABILITY_FIREBALL_SPELL, 0, 0, 0},
    {"Engineers", 1, 0, RANGED_NONE, 0, 0, 1, 4, 2, 40, 1, RACE_ORC, BUILDING_BUILDERS_HALL, 0, 0, 1, 1, 0, 6,
     1, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_WALL_CRUSHER, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 4, 2, 60, 2, RACE_ORC, 0, 0, 0, 10, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST, 0, 0},
    {"Wyvern Riders", 5, 0, RANGED_NONE, 0, 0, 5, 7, 6, 200, 2, RACE_ORC, BUILDING_FANTASTIC_STABLE,
     BUILDING_BARRACKS, 0, 10, 1, 0, 2, 0, 6, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, 0,
     ABILITY_POISON, 0},
    {"Spearmen", 3, 0, RANGED_NONE, 0, 0, 2, 7, 2, 30, 2, RACE_TROLL, 0, 0, 0, 4, 1, 0, 4, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_REGENERATION, 0, 0},
    {"Swordsmen", 5, 0, RANGED_NONE, 0, 0, 2, 7, 2, 60, 3, RACE_TROLL, BUILDING_BARRACKS, BUILDING_SMITHY, 0,
     4, 1, 0, 4, 0, 0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_LARGE_SHIELD | ABILITY_REGENERATION, 0, 0},
    {"Halberdiers", 6, 0, RANGED_NONE, 0, 0, 3, 7, 2, 120, 3, RACE_TROLL, BUILDING_ARMORY, 0, 0, 4, 1, 0, 4, 0,
     0, 0, ABILITY_RACE_IN_NAME, 0, ABILITY_REGENERATION | ABILITY_NEGATE_FIRST_STRIKE, 0, 0},
    {"Shaman", 4, 2, RANGED_HOLY, 4, 0, 3, 8, 2, 180, 2, RACE_TROLL, BUILDING_SHRINE, 0, 0, 4, 1, 0, 4, 0, 0,
     0, ABILITY_RACE_IN_NAME, 0, ABILITY_HEALER | ABILITY_REGENERATION | ABILITY_PURIFY, 0, 0},
    {"Settlers", 0, 0, RANGED_NONE, 0, 0, 1, 7, 2, 180, 2, RACE_TROLL, 0, 0, 0, 40, 1, 0, 1, 0, 0, 0,
     ABILITY_RACE_IN_NAME, 0, ABILITY_CREATE_OUTPOST | ABILITY_REGENERATION, 0, 0},
    {"War Trolls", 8, 0, RANGED_NONE, 0, 0, 4, 8, 4, 160, 3, RACE_TROLL, BUILDING_FIGHTERS_GUILD, 0, 0, 5, 1,
     0, 4, 0, 0, 0, 0, 0, ABILITY_REGENERATION, 0, 0},
    {"War Mammoths", 10, 0, RANGED_NONE, 0, 0, 6, 9, 4, 240, 4, RACE_TROLL, BUILDING_STABLES,
     BUILDING_ARMORERS_GUILD, 0, 12, 1, 0, 2, 0, 0, 0, 0, 0, ABILITY_WALL_CRUSHER, ABILITY_FIRST_STRIKE,
     0},
    {"Magic Spirit", 5, 0, RANGED_NONE, 0, 0, 4, 8, 2, 30, 1, RACE_ARCANE, BUILDING_ARMORERS_GUILD, 0, 0, 10,
     1, 0, 1, 0, 0, 0, 0, 0, ABILITY_FANTASTIC | ABILITY_MELD_WITH_NODE | ABILITY_NON_CORPOREAL, 0, 0},
    {"Hell Hounds", 3, 3, RANGED_FIRE_BREATH, 0, 1, 2, 6, 4, 40, 1, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0,
     4, 1, 0, 4, 0, 0, 0, 0, 0, ABILITY_FANTASTIC, 0, 0},
    {"Gargoyles", 4, 0, RANGED_NONE, 0, 1, 8, 7, 4, 200, 5, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 4, 1, 0,
     4, 0, 0, ABILITY_FLYING, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, ABILITY_FANTASTIC,
     0, 0},
    {"Fire Giant", 10, 10, RANGED_ROCK, 2, 1, 5, 7, 4, 150, 3, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 15,
     1, 0, 1, 0, 0, ABILITY_MOUNTAINEER, ABILITY_FIRE_IMMUNITY, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, 0, 0},
    {"Fire Elemental", 12, 0, RANGED_NONE, 0, 0, 4, 6, 2, 100, 4, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0,
     10, 1, 0, 1, 0, 0, 0, ABILITY_FIRE_IMMUNITY | ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     ABILITY_FANTASTIC, 0, 0},
    {"Chaos Spawn", 1, 4, RANGED_DOOM_GAZE, 0, 0, 6, 10, 2, 400, 12, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0,
     15, 1, 0, 1, 0, 4, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, ABILITY_CAUSE_FEAR_SPELL,
     ABILITY_FANTASTIC, ABILITY_POISON, 0},
    {"Chimera", 7, 4, RANGED_FIRE_BREATH, 0, 1, 5, 8, 4, 350, 10, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 8,
     1, 0, 4, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, ABILITY_FANTASTIC, 0, 0},
    {"Doom Bat", 10, 0, RANGED_NONE, 0, 1, 5, 9, 8, 300, 8, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 20, 1,
     0, 1, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, ABILITY_IMMOLATION, ABILITY_FANTASTIC, 0, 0},
    {"Efreet", 9, 9, RANGED_FIREBALL, 0, 2, 7, 10, 6, 550, 15, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 12,
     1, 0, 1, 0, 0, ABILITY_FLYING, ABILITY_FIRE_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_CASTER_20, 0,
     ABILITY_FANTASTIC, 0, 0},
    {"Hydra", 6, 5, RANGED_FIRE_BREATH, 0, 1, 4, 11, 2, 650, 14, RACE_CHAOS, BUILDING_ARMORERS_GUILD, 0, 0, 10,
     1, 0, 9, 0, 0, 0, 0, 0, ABILITY_FANTASTIC | ABILITY_REGENERATION, 0, 0},
    {"Great Drake", 30, 30, RANGED_FIRE_BREATH, 0, 3, 10, 12, 4, 900, 30, RACE_CHAOS, BUILDING_ARMORERS_GUILD,
     0, 0, 30, 1, 0, 1, 0, 0, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, ABILITY_FANTASTIC, 0, 0},
    {"Skeletons", 3, 0, RANGED_NONE, 0, 1, 4, 5, 2, 25, 1, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 1, 1, 0,
     6, 0, 0, 0,
     ABILITY_MISSILES_IMMUNITY | ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY |
         ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY,
     0, ABILITY_FANTASTIC, 0, 0},
    {"Ghouls", 4, 0, RANGED_NONE, 0, 1, 3, 6, 2, 80, 1, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 3, 1, 0, 4,
     0, 1, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY,
     0, ABILITY_FANTASTIC | ABILITY_CREATE_UNDEAD, ABILITY_POISON, 0},
    {"Night Stalker", 7, 1, RANGED_DEATH_GAZE, 0, 1, 3, 8, 4, 250, 1, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0,
     0, 10, 1, 0, 1, 0, 254, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY,
     0, ABILITY_FANTASTIC | ABILITY_INVISIBILITY, 0, 0},
    {"Werewolves", 5, 0, RANGED_NONE, 0, 1, 1, 6, 4, 250, 5, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 5, 1,
     0, 6, 0, 0, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY,
     0, ABILITY_FANTASTIC | ABILITY_REGENERATION, 0, 0},
    {"Demon", 14, 0, RANGED_NONE, 0, 1, 5, 7, 4, 80, 3, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 12, 1, 0, 1,
     0, 0, ABILITY_FLYING,
     ABILITY_MISSILES_IMMUNITY | ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY |
         ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY | ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, ABILITY_FANTASTIC, 0, 0},
    {"Wraiths", 7, 0, RANGED_NONE, 0, 2, 6, 8, 4, 500, 5, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 8, 1, 0,
     4, 0, 253, ABILITY_FLYING,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, ABILITY_FANTASTIC | ABILITY_NON_CORPOREAL, ABILITY_LIFE_STEAL, 0},
    {"Shadow Demons", 5, 4, RANGED_DEATH_BOLT, 8, 2, 4, 8, 2, 325, 7, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0,
     0, 5, 1, 0, 4, 0, 0, ABILITY_FLYING,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, ABILITY_FANTASTIC | ABILITY_PLANE_SHIFT | ABILITY_NON_CORPOREAL | ABILITY_REGENERATION, 0, 0},
    {"Death Knights", 9, 0, RANGED_NONE, 0, 3, 8, 10, 6, 600, 8, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 8,
     1, 0, 4, 0, 252, ABILITY_FLYING,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, ABILITY_FANTASTIC, ABILITY_ARMOR_PIERCING | ABILITY_FIRST_STRIKE | ABILITY_LIFE_STEAL, 0},
    {"Demon Lord", 20, 10, RANGED_DEATH_BOLT, 8, 3, 10, 12, 4, 900, 15, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0,
     0, 20, 1, 0, 1, 0, 251, ABILITY_FLYING,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY |
         ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_SUMMON_DEMONS,
     ABILITY_CAUSE_FEAR_SPELL, ABILITY_FANTASTIC, ABILITY_LIFE_STEAL, 0},
    {"Zombies", 4, 0, RANGED_NONE, 0, 1, 3, 3, 2, 30, 0, RACE_DEATH, BUILDING_ARMORERS_GUILD, 0, 0, 3, 1, 0, 6,
     0, 0, 0,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_COLD_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY,
     0, ABILITY_FANTASTIC, 0, 0},
    {"Unicorns", 5, 0, RANGED_NONE, 0, 2, 3, 7, 4, 250, 5, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0, 6, 1, 0,
     4, 0, 2, ABILITY_TELEPORTING, ABILITY_POISON_IMMUNITY, ABILITY_RESISTANCE_TO_ALL, ABILITY_FANTASTIC,
     0, 0},
    {"Guardian Spirit", 10, 0, RANGED_NONE, 0, 0, 4, 10, 2, 50, 1, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0,
     10, 1, 0, 1, 0, 1, 0, 0, ABILITY_RESISTANCE_TO_ALL,
     ABILITY_FANTASTIC | ABILITY_MELD_WITH_NODE | ABILITY_NON_CORPOREAL, 0, 0},
    {"Angel", 13, 0, RANGED_NONE, 0, 2, 7, 8, 6, 550, 15, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0, 15, 1, 0,
     1, 0, 1, ABILITY_FLYING, ABILITY_ILLUSIONS_IMMUNITY | ABILITY_FLYING_ANIMATION, ABILITY_HOLY_BONUS,
     ABILITY_FANTASTIC, ABILITY_DISPEL_EVIL, 0},
    {"Arch Angel", 15, 0, RANGED_NONE, 0, 3, 10, 12, 8, 950, 20, RACE_LIFE, BUILDING_ARMORERS_GUILD, 0, 0, 18,
     1, 0, 1, 0, 2, ABILITY_FLYING,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_FLYING_ANIMATION | ABILITY_CASTER_40, ABILITY_HOLY_BONUS,
     ABILITY_FANTASTIC, 0, 0},
    {"War Bears", 7, 0, RANGED_NONE, 0, 0, 3, 6, 4, 70, 2, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 8, 1, 0,
     2, 0, 0, ABILITY_FORESTER, 0, 0, ABILITY_FANTASTIC, 0, 0},
    {"Sprites", 2, 3, RANGED_SPRITE, 4, 1, 2, 8, 4, 100, 3, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 1, 1,
     0, 4, 0, 0, ABILITY_FLYING | ABILITY_FORESTER, ABILITY_FLYING_ANIMATION, 0, ABILITY_FANTASTIC, 0, 0},
    {"Cockatrices", 4, 0, RANGED_NONE, 0, 1, 3, 7, 4, 275, 8, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 3, 1,
     0, 4, 0, 253, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, ABILITY_FANTASTIC, ABILITY_STONING_TOUCH,
     0},
    {"Basilisk", 15, 1, RANGED_STONING_GAZE, 0, 1, 4, 7, 4, 325, 7, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     30, 1, 0, 1, 0, 255, 0, 0, 0, ABILITY_FANTASTIC, 0, 0},
    {"Giant Spiders", 4, 0, RANGED_NONE, 0, 1, 3, 7, 4, 200, 4, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 10,
     1, 0, 2, 0, 4, 0, 0, ABILITY_WEB_SPELL, ABILITY_FANTASTIC, ABILITY_POISON, 0},
    {"Stone Giant", 15, 15, RANGED_ROCK, 2, 2, 8, 9, 4, 450, 9, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 20,
     1, 0, 1, 0, 0, ABILITY_MOUNTAINEER, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, 0, 0},
    {"Colossus", 20, 20, RANGED_ROCK, 2, 3, 10, 15, 4, 800, 17, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 30,
     1, 0, 1, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, ABILITY_FIRST_STRIKE, 0},
    {"Gorgons", 8, 1, RANGED_STONING_GAZE, 0, 2, 7, 9, 4, 599, 15, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     9, 1, 0, 4, 0, 254, ABILITY_FLYING, ABILITY_FLYING_ANIMATION, 0, ABILITY_FANTASTIC, 0, 0},
    {"Earth Elemental", 25, 0, RANGED_NONE, 0, 1, 4, 8, 2, 160, 7, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     30, 1, 0, 1, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, 0, 0},
    {"Behemoth", 25, 0, RANGED_NONE, 0, 2, 9, 10, 4, 700, 15, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0, 45,
     1, 0, 1, 0, 0, 0, 0, 0, ABILITY_FANTASTIC, 0, 0},
    {"Great Wyrm", 25, 0, RANGED_NONE, 0, 3, 12, 12, 6, 1000, 20, RACE_NATURE, BUILDING_ARMORERS_GUILD, 0, 0,
     45, 1, 0, 1, 0, 15, ABILITY_MERGING, 0, 0, ABILITY_FANTASTIC, ABILITY_POISON, 0},
    {"Floating Island", 0, 0, RANGED_NONE, 0, 0, 0, 10, 4, 50, 5, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     45, 1, 8, 1, 0, 0, ABILITY_SAILING,
     ABILITY_STONING_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0, ABILITY_FANTASTIC, 0,
     0},
    {"Phantom Beast", 18, 0, RANGED_NONE, 0, 1, 0, 8, 4, 225, 4, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     20, 1, 0, 1, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     ABILITY_FANTASTIC | ABILITY_NON_CORPOREAL, ABILITY_ILLUSION, 0},
    {"Phantom Warriors", 3, 0, RANGED_NONE, 0, 0, 0, 6, 2, 20, 2, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     1, 1, 0, 6, 0, 0, 0, ABILITY_STONING_IMMUNITY | ABILITY_DEATH_IMMUNITY | ABILITY_POISON_IMMUNITY, 0,
     ABILITY_FANTASTIC | ABILITY_NON_CORPOREAL, ABILITY_ILLUSION, 0},
    {"Storm Giant", 12, 10, RANGED_LIGHTNING, 4, 2, 7, 9, 4, 500, 10, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0,
     0, 20, 1, 0, 1, 0, 0, 0, 0, 0, ABILITY_FANTASTIC | ABILITY_WALL_CRUSHER, ABILITY_ARMOR_PIERCING, 0},
    {"Air Elemental", 15, 0, RANGED_NONE, 0, 1, 8, 9, 10, 170, 8, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0,
     10, 1, 0, 1, 0, 0, ABILITY_FLYING,
     ABILITY_STONING_IMMUNITY | ABILITY_POISON_IMMUNITY | ABILITY_WEAPON_IMMUNITY | ABILITY_FLYING_ANIMATION,
     0, ABILITY_FANTASTIC | ABILITY_INVISIBILITY, 0, 0},
    {"Djinn", 15, 8, RANGED_ICE_BOLT, 0, 3, 8, 10, 6, 650, 17, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0, 20,
     1, 0, 1, 0, 0, ABILITY_FLYING | ABILITY_TELEPORTING, ABILITY_FLYING_ANIMATION | ABILITY_CASTER_20, 0,
     ABILITY_FANTASTIC | ABILITY_WIND_WALKING, 0, 0},
    {"Sky Drake", 20, 20, RANGED_LIGHTNING_BREATH, 0, 3, 10, 14, 8, 1000, 25, RACE_SORCERY,
     BUILDING_ARMORERS_GUILD, 0, 0, 25, 1, 0, 1, 0, 0, ABILITY_FLYING,
     ABILITY_ILLUSIONS_IMMUNITY | ABILITY_MAGIC_IMMUNITY | ABILITY_FLYING_ANIMATION, 0, ABILITY_FANTASTIC,
     0, 0},
    {"Nagas", 4, 0, RANGED_NONE, 0, 1, 3, 7, 2, 120, 2, RACE_SORCERY, BUILDING_ARMORERS_GUILD, 0, 0, 6, 1, 0,
     2, 0, 4, ABILITY_SWIMMING, 0, 0, ABILITY_FANTASTIC, ABILITY_FIRST_STRIKE | ABILITY_POISON, 0}
};
/* experience at which each level begins */
int level_experience[NUM_HERO_LEVELS] = {0, 20, 60, 120, 200, 300, 450, 600, 1000};
struct Race_Type race_types[NUM_RACES] = {
    {"Barbarian", 3, {BUILDING_UNIVERSITY, BUILDING_ANIMISTS_GUILD, BUILDING_CATHEDRAL}, 15, 2, 0},
    {"Beastmen", 2, {BUILDING_FANTASTIC_STABLE, BUILDING_SHIP_YARD}, 5, 0, 0},
    {"Dark Elf", 2, {BUILDING_CATHEDRAL, BUILDING_MARITIME_GUILD}, 2, -2, 1},
    {"Draconian", 3, {BUILDING_MECHANICIANS_GUILD, BUILDING_FANTASTIC_STABLE, BUILDING_MARITIME_GUILD}, 5, -1, 0},
    {"Dwarven", 4, {BUILDING_STABLES, BUILDING_SHIP_YARD, BUILDING_UNIVERSITY, BUILDING_PARTHENON}, 7, -2, 0},
    {"Gnoll", 5,
     {BUILDING_ANIMISTS_GUILD, BUILDING_SAGES_GUILD, BUILDING_PARTHENON, BUILDING_ARMORERS_GUILD,
      BUILDING_MARITIME_GUILD},
     5, -1, 2},
    {"Halfling", 4, {BUILDING_UNIVERSITY, BUILDING_ARMORERS_GUILD, BUILDING_STABLES, BUILDING_SHIP_YARD}, 15, 0, 0},
    {"High Elf", 2, {BUILDING_PARTHENON, BUILDING_MARITIME_GUILD}, 5, -2, 1},
    {"High Men", 1, {BUILDING_FANTASTIC_STABLE}, 10, 0, 0},
    {"Klackon", 3, {BUILDING_TEMPLE, BUILDING_SAGES_GUILD, BUILDING_SHIP_YARD}, 5, -1, 2},
    {"Lizardman", 7,
     {BUILDING_WAR_COLLEGE, BUILDING_ANIMISTS_GUILD, BUILDING_SAGES_GUILD, BUILDING_PARTHENON,
      BUILDING_MINERS_GUILD, BUILDING_SHIP_WRIGHTS_GUILD, BUILDING_SAWMILL},
     10, 1, 2},
    {"Nomad", 2, {BUILDING_MARITIME_GUILD, BUILDING_WIZARDS_GUILD}, 10, -1, 0},
    {"Orc", 0, {0}, 10, 0, 0},
    {"Troll", 4,
     {BUILDING_FANTASTIC_STABLE, BUILDING_SAGES_GUILD, BUILDING_MINERS_GUILD, BUILDING_SHIP_YARD},
     3, -2, 2}
};
char *realm_names[7] = {"", "Arcane", "Nature", "Sorcery", "Chaos", "Life", "Death"};
char *city_spell_names[NUM_CITY_SPELLS] = {"Wall of Fire", "Chaos Rift", "Dark Rituals", "Evil Presence",
    "Cursed Lands",
    "Pestilence", "Cloud of Shadow", "Famine", "Flying", "Nature Ward", "Sorcery Ward", "Chaos Ward",
    "Life Ward", "Death Ward", "Nature's Eye", "Earth Gate", "Stream of Life", "Gaia's Blessing",
    "Inspirations", "Prosperity", "Astral Gate", "Heavenly Light", "Consecration", "Wall of Darkness",
    "Altar of Battle", "Nightshade"};
/* mana per turn, by bit of a unit's enchantments */
int unit_enchantment_upkeep[32] = {2, 2, 0, 1, 1, 3, 10, 1, 1, 1, 5, 1, 5, 1, 1, 10, 10, 3, 1, 5, 2, 1, 2,
    1, 2, 1, 4, 1, 5, 2, 2, 5};
/* mana per turn, by city_spells entry */
int city_spell_upkeep[NUM_CITY_SPELLS] = {2, 10, 0, 4, 2, 5, 3, 5, 25, 5, 5, 5, 5, 5, 1, 5, 8, 3, 2, 2, 5, 2, 8, 5, 5,
    0};
/* mana per turn, by GLOBAL_ constants */
int enchantment_upkeep[NUM_GLOBAL_ENCHANTMENTS] =
    {15, 10, 40, 5, 5, 50, 200, 7, 10, 10, 40, 15, 20, 10, 40, 10, 10, 10, 3, 10,
    5, 10, 3, 3};
char *personality_names[NUM_PERSONALITIES] = {"Maniacal", "Ruthless", "Aggressive", "Chaotic", "Lawful", "Peaceful"};
/* Changed in CP 1.60 (W035DIPL): a Chaotic wizard's personality modifier starts at 20 instead of
   30. Changed in CP 1.60 (W036AI): the values by personality added to the chance of turning hostile
   and to the weight of harmful spells (personality_hostility_bonus) are 1000, 500, 200, 200, -200 and -200
   instead of 40, 20, 10, 10, -40 and -20. */
/* by personality, added to relations scores */
int personality_relation_bonus[NUM_PERSONALITIES] = {0, 10, 20, 30, 40, 50};
char *objective_names[NUM_OBJECTIVES] = {"Pragmatist", "Militarist", "Theurgist", "Perfectionist", "Expansionist"};
/* by personality, added to the chance of turning hostile */
int personality_hostility_bonus[NUM_PERSONALITIES] = {40, 20, 10, 10, -40, -20};
/* Changed in CP 1.60 (IW005): the rows are Easy, Normal, Hard, Extreme and Impossible, the
   computer's power bonus being 125%, 150% and 200% on Easy to Hard, its research 110% on Hard and
   130% on Extreme and its upkeep 40% on Extreme. */
/* [game_difficulty][AI_PERCENT_ constant]: the computer players' percent of the usual */
int ai_difficulty_percent[5][NUM_AI_PERCENTS] = {
    {100, 100, 100, 100, 100, 100, 100, 100},
    {100, 100, 125, 125, 125, 100, 125, 90},
    {150, 150, 150, 150, 150, 100, 150, 75},
    {200, 200, 200, 200, 200, 110, 200, 60},
    {400, 400, 400, 400, 400, 150, 400, 30}
};
/* Changed in CP 1.60 (IW006): a Perfectionist's bonus is 0 for housing and 15 for money, a
   Theurgist's 15 for religion and research, a Militarist's 15 for military, and an Expansionist's 5
   for military and 10 for food. */
/* [building category][objective]: added to a computer player's build weight */
char ai_building_objective_bonus[10][5] = {
    {0, 0, 0, 5, 0},
    {0, 0, 0, 5, 0},
    {0, 0, 10, 0, 0},
    {0, 0, 10, 0, 0},
    {0, 10, 0, 0, 2},
    {0, 0, 0, 5, 0},
    {0, 0, 0, 5, 0},
    {0, 5, 0, 0, 5},
    {0, 5, 0, 0, 3},
    {0, 0, 0, 0, 10}
};
/* Changed in CP 1.60 (IW006): housing and trade goods weigh 1 instead of 10, money 20, religion 22,
   research 12, military 15, production 18, food 18 and ships 7. */
/* by building category: a computer player's build weight */
int ai_building_category_weight[10] = {10, 15, 30, 10, 10, 15, 15, 10, 10, 10};
unsigned _ovrbuffer = 0x1000;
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
    int music_dma;

    reserved_emm_left = 0x9E;
    if (!Find_File("CONFIG.MOM", found_name))
        Quit_With_Message("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    file = fopen("CONFIG.MOM", "rb");
    fread(&sound_config, sizeof(sound_config), 1, file);
    fclose(file);
    Load_Settings_File();
    /* CONFIG.MOM's music card goes to the music driver and its other card to the digi driver. Each CARD_ code
       becomes a DRIVER_ number; a -1 setting lets the driver find its own. */
    /* LATENT BUG: a card code not listed here would start the sound drivers with a stray driver number.
       Only the switch's cases set music_drv (and below, digi_drv); INSTALL writes no other code. */
    music_io = sound_config.music_io;
    music_irq = sound_config.music_irq;
    music_dma = -1;
    switch (sound_config.music_driver) {
    case CARD_NONE: music_drv = DRIVER_NONE; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_PC_SPEAKER: music_drv = DRIVER_PC_SPEAKER; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_ADLIB: music_drv = DRIVER_ADLIB; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_SOUND_BLASTER: music_drv = DRIVER_SOUND_BLASTER; music_irq = -1; music_dma = -1; break;
    case CARD_SB_PRO_EARLY: music_drv = DRIVER_SB_PRO_EARLY; music_irq = -1; music_dma = -1; break;
    case CARD_SB_PRO_LATER: music_drv = DRIVER_SB_PRO_LATER; music_irq = -1; music_dma = -1; break;
    case CARD_PRO_AUDIO: music_drv = DRIVER_PRO_AUDIO; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_PRO_AUDIO_PLUS: music_drv = DRIVER_PRO_AUDIO_PLUS; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_ADLIB_GOLD: music_drv = DRIVER_ADLIB_GOLD; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_MT32: music_drv = DRIVER_MT32; music_dma = -1; break;
    case CARD_LAPC1: music_drv = DRIVER_MT32; music_dma = -1; break;
    case CARD_GENERAL_MIDI: music_drv = DRIVER_GENERAL_MIDI; music_dma = -1; break;
    }
    if (music_drv >= DRIVER_MT32) {
        DOS_Print_String("Initializing Roland Drivers...$");
        Mark_Time();
        Wait_Ticks_After_Mark(2);
    }
    digi_io = sound_config.digi_io;
    digi_irq = sound_config.digi_irq;
    digi_dma = sound_config.digi_dma;
    switch (sound_config.digi_driver) {
    case CARD_NONE: digi_drv = DRIVER_NONE; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_PC_SPEAKER: digi_drv = DRIVER_PC_SPEAKER; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_ADLIB: digi_drv = DRIVER_NONE; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_SOUND_BLASTER: digi_drv = DRIVER_SOUND_BLASTER; break;
    case CARD_SB_PRO_EARLY: digi_drv = DRIVER_SB_PRO_EARLY; break;
    /* the music driver gets this card's IRQ and DMA */
    case CARD_SB_PRO_LATER: digi_drv = DRIVER_SB_PRO_LATER; music_irq = digi_irq; music_dma = digi_dma; break;
    case CARD_PRO_AUDIO: digi_drv = DRIVER_PRO_AUDIO; digi_io = -1; break;
    case CARD_PRO_AUDIO_PLUS: digi_drv = DRIVER_PRO_AUDIO_PLUS; digi_io = -1; break;
    case CARD_ADLIB_GOLD: digi_drv = DRIVER_ADLIB_GOLD; break;
    case CARD_MT32: digi_drv = DRIVER_MT32; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_LAPC1: digi_drv = DRIVER_MT32; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_GENERAL_MIDI: digi_drv = DRIVER_GENERAL_MIDI; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    }
    if (music_drv == DRIVER_ADLIB)
        digi_drv = DRIVER_ADLIB;
    /* moot: settings.sound_mode is set to 2 below */
    if (settings.sound_mode > PLAY_MUSIC_AND_SOUNDS || settings.sound_mode < PLAY_NOTHING)
        settings.sound_mode = PLAY_NOTHING;
    settings.input_mode = INPUT_MOUSE;
    /* A save slot whose SAVEn.GAM is gone is freed and its name cleared, in MAGIC.SET too. */
    for (save_number = 1; save_number < NUM_SAVE_SLOTS + 1; save_number++) {
        if (settings.save_slot_used[save_number - 1] != 0) {
            itoa(save_number, found_name, 10);
            strcpy(file_name, "SAVE");
            strcat(file_name, found_name);
            strcat(file_name, ".GAM");
            Find_File(file_name, found_name);
            if (found_name[0] == 0) {
                settings.save_slot_used[save_number - 1] = 0;
                strcpy(settings.save_game_names[save_number - 1], "");
                file = fopen("MAGIC.SET", "wb");
                fwrite(&settings, sizeof(settings), 1, file);
                fclose(file);
            }
        }
    }
    Set_Required_EMM(0xA8C);
    Set_Required_Free_Memory(0x247);
    settings.input_mode = INPUT_MOUSE;
    settings.sound_mode = PLAY_MUSIC_AND_SOUNDS;
    Init_Graphics_Sound_And_Input(settings.input_mode, settings.sound_mode, "FONTS.LBX", music_drv,
        music_io, music_irq, music_dma,
        digi_drv, digi_io, digi_irq, digi_dma);
    Disable_Debug();
    Disable_Cancel();
    Allocate_Game_Data(0x11F8);
    Load_Game(AUTOSAVE_SLOT);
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
    Cycle_Palette_Color(0xC6, 0x28, 0, 0, 0x3F, 0, 0, 1);
    Apply_Palette();
    Fade_In_4_Steps();
    cur_screen = SCREEN_MAIN;
    unused_neutral_banner = BANNER_NEUTRAL;
    Clear_Controls();
    Init_Resumed_Game();
    spell_of_mastery_winner = -1;
    Run_Game_Screens();
    Empty_Exit_Hook();
    Quit_With_Memory_Report();
}

/* Runs the game: shows the screen cur_screen names, then the one it leaves set, until one quits
   (SCREEN_QUIT); after the load/save screen, starts or stops the music if its setting changed. */
void far Run_Game_Screens(void)
{
    int done;
    int old_background_music;

    done = 0;
    while (!done) {
        Clear_Controls();
        Set_Mouse_Regions(1, standard_mouse_regions);
        switch (cur_screen) {
        case SCREEN_CITY:
            Run_City_Screen();
            break;
        case SCREEN_LOAD_SAVE:
            old_background_music = settings.background_music;
            Run_Load_Save_Screen();
            spell_of_mastery_winner = -1;
            city_razed = 0;
            if (old_background_music != settings.background_music) {
                if (settings.background_music == 1)
                    Play_Background_Music();
                else
                    Stop_Music();
            }
            break;
        case SCREEN_QUIT:
            done = 1;
            break;
        case SCREEN_MAIN:
            Run_Main_Screen();
            break;
        case SCREEN_ARMY_LIST:
            Run_Army_List_Screen();
            break;
        case SCREEN_CITY_LIST:
            Run_Cities_Screen();
            break;
        case SCREEN_MAGIC:
            Run_Magic_Screen();
            break;
        case SCREEN_ROAD_BUILDING:
            Run_Road_Building_Screen();
            break;
        case SCREEN_BUILD:
            Run_Build_Screen();
            break;
        case SCREEN_HERO_ITEMS:
            Run_Hero_Items_Screen();
            break;
        case SCREEN_NEXT_TURN:
            Run_Next_Turn();
            break;
        case SCREEN_SPELL_BOOK:
            Run_Overland_Spell_Book();
            break;
        case SCREEN_ADVISOR:
            Run_Advisor(ADVISOR_ASK);
            break;
        case SCREEN_DIPLOMACY:
            Run_Diplomacy_Screen();
            break;
        }
    }
}

/* Shows the back page with the transition screen_transition asks for, then resets it to none. */
void far Show_Back_Page(void)
{
    switch (screen_transition) {
    case TRANSITION_WIPE:
        Left_To_Right_Wipe_To_Back_Page();
        break;
    case TRANSITION_FADE_IN:
        Draw_Controls_And_Flip();
        Fade_In_4_Steps();
        break;
    case TRANSITION_DISSOLVE:
        Apply_Palette();
        Dissolve_To_Back_Page();
        break;
    case TRANSITION_PALETTE_ONLY:
        Apply_Palette();
        break;
    case TRANSITION_ZOOM:
        Zoom_To_Back_Page(transition_zoom_x, transition_zoom_y, transition_zoom_steps, screen_space + 400);
        break;
    default:
        Apply_Palette();
        Draw_Controls_And_Flip();
        break;
    }
    screen_transition = TRANSITION_NONE;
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
    human_player = PLAYER_HUMAN;
    screen_transition = TRANSITION_NONE;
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
    if (game_difficulty == DIFFICULTY_INTRO)
        settings.random_events_enabled = 0;
    for (i = 0; i < 100; i++)
        path_cache[i].start_x = -1;
    path_cache_idx = -1;
    Build_Landmass_Square_Lists();
    Build_Coastal_Square_Lists();
    for (i = 0; i < num_players; i++)
        ai_landmass_plan_countdown[i] = 0;
    time_stop_player = 0;
    for (i = 0; i < num_players; i++)
        if (wizard_records[i].enchantments[GLOBAL_TIME_STOP] > 0)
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
        remaining = remaining - weights[pick];
    }
    return pick;
}

/* Pick_By_Weight for long weights: picks one of count choices at random, each as likely as its
   weight; returns 0 if all weigh nothing. Halves every weight until they sum to less than 512. */
int far Pick_By_Long_Weight(long *weight_list, int count)
{
    long total;
    int i, remaining, pick, j;
    long *weights = weight_list;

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
    remaining = Roll_Die(total) - weights[0];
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
    unsigned *values = value_list;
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
    int i;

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
    if (settings.sound_effects == 1)
        Play_Music_Or_Sound(button_click_sound);
}

/* Plays the warning sound (SOUNDFX.LBX entry 0, warning_sound) if Sound Effects is on: for the warning
   box, and for a spell that fizzles in auto combat. */
void far Play_Warning_Sound(void)
{
    if (settings.sound_effects == 1)
        Play_Music_Or_Sound(warning_sound);
}

/* Plays the button click sound, the same as Play_Click_Sound; used for the spell book's page turns
   and close, scrolling, Reject on a hero or mercenary offer and picking a unit or item. */
void far Play_Click_Sound_2(void)
{
    if (settings.sound_effects == 1)
        Play_Music_Or_Sound(button_click_sound);
}

/* Empty: called each time WIZARDS.EXE is left, at the end of main and before running MAGIC.EXE
   on quitting, winning or losing. */
void far Empty_Exit_Hook(void)
{
}

