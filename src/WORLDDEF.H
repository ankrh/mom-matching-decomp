/* Units, heroes, unrest and the memory they and the pictures are kept in, and the computer players'
   lists of groups and of each landmass's squares. */
struct Player_Hero far *player_heroes;
struct Overland_Unit far *unit_list;
int contxxx_emm_handle;
char far *landmass_square_x[2];
char far *landmass_square_y[2];  /* per plane: each entry's y (landmass_square_x its x) */
int far *landmass_square_next[2];  /* per plane: next entry of the same landmass, -1 last */
int far *landmass_square_heads[2];  /* per plane, by square_landmass: first entry of its squares, -1 none */
signed char far *ai_group_x;
signed char far *ai_group_y;
signed char far *ai_group_plane;
signed char far *ai_group_types;  /* per group: GROUP_TYPE_ constants */
signed char far *ai_group_sizes;  /* per group: entries in ai_group_units */
/* per group: its units' unit_list indices, -1 for one already under orders */
int far *ai_group_units[MAX_AI_GROUPS];
int ai_num_groups;
char far *coastal_square_x[2];
char far *coastal_square_y[2];  /* per plane: each entry's y (coastal_square_x its x) */
int far *coastal_square_next[2];  /* per plane: next entry of the same landmass, -1 last */
/* per plane, by square_landmass: first entry of its coastal squares, -1 none */
int far *coastal_square_heads[2];
char unused_9D24[6];
int grand_vizier;  /* 1 if the Grand Vizier picks the player's buildings */
int world_data_space;
int picture_space;
int world_data_rest_block;
int world_data_space_size;  /* in paragraphs */
int city_walls_build_picture;
char far *racial_unrest[NUM_RACES];  /* [capital race][city race]: unrest in tens of percent */
