/* The game in progress and its settings: definitions that all three programs share. */
struct Game_Settings settings;  /* MAGIC.SET */
int num_players;
int land_size;
int game_magic;  /* a MAGIC_ constant */
int game_difficulty;  /* 0 intro to 4 impossible */
int city_count;
int unit_count;
int game_turn;  /* months since the start: year 1400 + turn / 12 */
int cur_unit;  /* unit_list index, -1 for none */
int human_player;  /* wizard_records index of the human player */
int map_view_x;  /* left column of the main map view */
int map_view_y;  /* top row of the main map view */
int map_plane;  /* plane the main map shows */
int map_focus_x;  /* map square the view last centred on; the next unit is sought nearest it */
int map_focus_y;
int unused_worked_area_picture;
struct Sound_Config sound_config;
struct Help_Region help_regions[50];
/* the last is the neutral player's, whose spell statuses hold the arrays that Allocate_Game_Data points
   into them */
struct Wizard_Record wizard_records[NUM_PLAYERS];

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
