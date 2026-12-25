/* What the computer players' turns work with. */
int *ai_city_own_value;  /* by city: worth of the wizard's own cities (population, buildings, fortress) */
/* by city: worth taking, for hostile and neutral cities (population, buildings, fortress) */
int *ai_city_enemy_value;
int *ai_city_own_strength;  /* by city: value of the wizard's own units in it */
/* by city: value of other players' units in it, half for those within 2 squares */
int *unused_ai_city_enemy_strength;
char *ai_known_spell_groups;  /* by spell_data ai_group: 1 if the wizard knows a spell of that group */
int ai_num_known_spells;
/* spell indices of the wizard's known spells, but for some AI groups; count in ai_num_known_spells */
char *unused_ai_known_spells;
int ai_num_hostile_wizards;
int ai_hostile_wizards[NUM_PLAYERS];
int ai_num_own_groups;
int ai_num_enemy_groups;
struct Ai_Group *ai_own_groups;
struct Enemy_Group *enemy_groups;
/* [plane][landmass]: strength of the wizard's own groups, unit ratings / 10 */
unsigned *ai_landmass_own_strength[2];
/* [plane][landmass]: strength of other players' units and lair guards, unit ratings / 10 */
unsigned *ai_landmass_enemy_strength[2];
int *ai_landmass_own_value[2];  /* [plane][landmass]: value of the wizard's own cities and nodes */
/* [plane][landmass]: value of hostile and neutral cities and of nodes not the wizard's */
int *unused_ai_landmass_enemy_value[2];
/* [plane][landmass], shares ai_landmass_enemy_strength's buffer: own strength less own value / 10 and enemy
   strength, less 25 if positive */
int *ai_landmass_surplus[2];
int ai_pickup_x[MAX_AI_PICKUPS];
int ai_pickup_y[MAX_AI_PICKUPS];
int ai_pickup_plane[MAX_AI_PICKUPS];  /* -1 once enough units are headed there */
int ai_num_pickup_points;
int ai_num_transports;
int ai_num_targets;
char unused_ai_target_bytes[2];
int ai_target_x[MAX_AI_TARGETS];
int ai_target_y[MAX_AI_TARGETS];
int ai_target_strength[MAX_AI_TARGETS];  /* strength of the units guarding each target (unit ratings / 10) */
int ai_target_value[MAX_AI_TARGETS];  /* weight of each target; 0 once a stack is sent there */
int unused_8FC6;
int unused_8FC4;
char ai_outpost_landmasses[2][8];  /* [plane]: a bit per landmass; nothing sets it */
int *ai_target_landmass[2];  /* [plane][player]: square_landmass index of the landmass to attack; 0 none */
int *ai_new_landmass[2];  /* [plane][player]: square_landmass index of the free landmass to settle; 0 none */
/* per player, turns until the landmass plans are rebuilt; 0 when a target is threatened */
int *ai_landmass_plan_countdown;
int *unused_8FA8;
int *unused_8FA6;
int *unused_8FA4;
int *unused_8FA2;
int *ai_new_landmass_x[2];
int *ai_new_landmass_y[2];
int *summoning_circle_countdown;  /* per player, turns */

/* by personality, added to the chance of turning hostile */
int personality_hostility_bonus[NUM_PERSONALITIES] = {40, 20, 10, 10, -40, -20};
/* [game_difficulty][AI_PERCENT_ constant]: the computer players' percent of the usual */
int ai_difficulty_percent[NUM_DIFFICULTIES][NUM_AI_PERCENTS] = {
    {100, 100, 100, 100, 100, 100, 100, 100},
    {100, 100, 125, 125, 125, 100, 125, 90},
    {150, 150, 150, 150, 150, 100, 150, 75},
    {200, 200, 200, 200, 200, 110, 200, 60},
    {400, 400, 400, 400, 400, 150, 400, 30}
};
/* [BUILD_CATEGORY_ constant][objective]: added to a computer player's build weight */
char ai_building_objective_bonus[NUM_BUILD_CATEGORIES][NUM_OBJECTIVES] = {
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
/* by BUILD_CATEGORY_ constant: a computer player's build weight */
int ai_building_category_weight[NUM_BUILD_CATEGORIES] = {10, 15, 30, 10, 10, 15, 15, 10, 10, 10};
