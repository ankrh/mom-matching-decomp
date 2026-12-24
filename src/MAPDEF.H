/* The map: its squares and the sites on it. */
unsigned (far *square_terrain)[MAP_HEIGHT][MAP_WIDTH];  /* [plane][y][x]: terrain picture, taken mod 762 */
unsigned char far *walking_block_exits;
unsigned char far *sailing_block_exits;
unsigned char (far *square_landmass)[MAP_HEIGHT][MAP_WIDTH];  /* [plane][y][x]: landmass number, 0 for none */
struct Magic_Node far *magic_nodes;
struct Fortress_Site far *wizard_fortresses;
struct Tower_Site far *tower_sites;
struct Lair_Site far *lair_sites;
struct City_Data far *city_list;
/* low nibble: the terrain special; high bits: flags */
unsigned char (far *square_terrain_specials)[MAP_HEIGHT][MAP_WIDTH];
/* low 3 bits: volcano owner + 1; 8 road, 0x10 enchanted road, 0x20 corruption */
unsigned char (far *square_flags)[MAP_HEIGHT][MAP_WIDTH];
/* 0 unexplored, 15 explored, 1-14 partly explored edges */
unsigned char (far *square_explored)[MAP_HEIGHT][MAP_WIDTH];
char (far *square_movement_costs)[NUM_MOVE_COSTS][MAP_HEIGHT][MAP_WIDTH];  /* [plane][movement type][y][x] */
unsigned char far *terrain_minimap_colors;  /* by square_terrain tile */
struct Path_Map far *path_map;
char far *shared_city_area_squares;  /* bit per square, planes 2400 bytes apart */
char far *city_area_squares;  /* bit per square, planes 2400 bytes apart */
/* per plane, y * 60 + x: others' unit and lair guard strength / 10 (bits 0-13), 0x4000 owner at peace,
   0x8000 city, lair or node */
unsigned far *ai_square_threats[2];
struct Path_Cache_Entry far *path_cache;
