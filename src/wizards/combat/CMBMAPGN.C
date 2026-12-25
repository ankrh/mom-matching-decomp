/*
 * Making the combat map of a battle: its structures and walls, terrain, roads, tiles and movement
 * costs; converting between combat squares and the screen; and saving the overland map to disk
 * meanwhile.
 */
#include "GLOBALS.H"
int defender_floating_island; /* 1 if the defender has a Floating Island in the combat */
int attacker_floating_island; /* 1 if the attacker has a Floating Island in the combat */
int direction_dx[5] = {0, -1, 0, 1, 0}; /* combat grid x step of each DIRECTION_ */
int direction_dy[5] = {1, 0, -1, 0, 0}; /* combat grid y step of the same directions */

/*
 * Sets up the combat map for a battle at the overland square (x, y, plane): finds the city,
 * fortress, tower, node or lair there, its roads and terrain, loads the terrain's pictures, builds
 * the map from a random seed the square fixes (unless skip_combat_map_build) and draws its background.
 * Changed in CP 1.60 (W541FIX, W687FIX): an outpost is set up as a city is: a wizard's fortress
 * there, Flying Fortress, Wall of Fire, Wall of Darkness and its walls count.
 * Changed in CP 1.60 (W616FIX): it builds the combat map whatever skip_combat_map_build holds.
 */
void far Set_Up_Combat_Map(int x, int y, int plane)
{
    int player;
    int map_x;
    int map_y;
    long saved_seed;
    int site_kind;     /* as Build_Combat_Map's */
    int population;
    int house_set;
    int enchanted_road;
    int terrain_kind;  /* as Build_Combat_Map's */
    int flying_fortress;
    int unused_fortress_found;
    int city_walls;
    int wall_spells;
    signed char far *src;
    signed char far *dst;
    int road_flags[NUM_AROUND];   /* by AROUND_: 1 where a road runs */
    int river_flags[NUM_AROUND];  /* never set: no river is laid */
    int i;

    wall_spell_animating = 0;
    wall_spells = 0;
    src = combat_map->city_enchantments;
    /* LATENT BUG: clearing the city enchantments would also clear whatever the combat map kept in
       the 4 bytes after them. The loop clears 30 bytes from combat_map->city_enchantments, which
       holds 26; nothing is kept in the space after it (unused_1598), so nothing is lost. */
    for (i = 0; i < 30; i++)
        src[i] = 0;
    site_kind = COMBAT_SITE_OPEN;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            population = city_list[i].population;
            /* BUG: an outpost's Wall of Fire, Wall of Darkness and City Walls (from Wall of Stone)
               have no part in its battles. For population 0 the wall spell and City Walls tests
               are skipped with the rest of the else branch, so wall_spells stays 0 and city_walls
               is never set, and Build_Combat_Map's COMBAT_SITE_OUTPOST builds no walls. Fixed in CP 1.60
               (W541FIX, W687FIX). */
            if (population == 0) {
                site_kind = COMBAT_SITE_OUTPOST;
            } else {
                site_kind = COMBAT_SITE_CITY;
                for (player = 0; player < num_players; player++) {
                    if (wizard_fortresses[player].active == 1 && wizard_fortresses[player].x == x &&
                        wizard_fortresses[player].y == y && wizard_fortresses[player].plane == plane) {
                        site_kind = COMBAT_SITE_FORTRESS_CITY;
                        unused_fortress_found = 1;
                    }
                }
                /* the combat house pictures come as normal houses, mud huts, tree houses */
                house_set = race_types[city_list[i].race].house_type;
                if (house_set == HOUSES_TREES)
                    house_set = COMBAT_HOUSES_TREES;
                else if (house_set == HOUSES_HUTS)
                    house_set = COMBAT_HOUSES_HUTS;
                if (city_list[i].city_spells[CITY_SPELL_FLYING_FORTRESS] != 0)
                    flying_fortress = 1;
                else
                    flying_fortress = 0;
                wall_spells = 0;
                if (city_list[i].city_spells[CITY_SPELL_WALL_OF_FIRE] != 0)
                    wall_spells = WALL_SPELL_FIRE;
                if (city_list[i].city_spells[CITY_SPELL_WALL_OF_DARKNESS] != 0)
                    wall_spells += WALL_SPELL_DARKNESS;
                /* BUG: City Walls sold or destroyed this turn still stand, drawn and fought behind,
                   in a battle at the city later that turn. The test buildings[BUILDING_CITY_WALLS] >= 0 takes in 2,
                   sold or destroyed this turn, as well as 1, built. Fixed in CP 1.60 (W695FIX). */
                if (city_list[i].buildings[BUILDING_CITY_WALLS] >= REPLACED)
                    city_walls = 1;
                else
                    city_walls = 0;
            }
            for (src = city_list[i].city_spells, dst = combat_map->city_enchantments;
                 src <= &city_list[i].city_spells[CITY_SPELL_NIGHTSHADE]; src++, dst++)
                *dst = *src;
        }
    }
    combat_map->plane = plane;
    for (i = 0; i < NUM_TOWERS; i++)
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            site_kind = COMBAT_SITE_LAIR + LAIR_TOWER;
    for (i = 0; i < NUM_NODES; i++)
        if (magic_nodes[i].x == x && magic_nodes[i].y == y && magic_nodes[i].plane == plane)
            site_kind = COMBAT_SITE_LAIR + LAIR_SORCERY_NODE - magic_nodes[i].type;
    for (i = 0; i < NUM_LAIR_SITES; i++)
        if (lair_sites[i].x == x && lair_sites[i].y == y && lair_sites[i].plane == plane &&
            lair_sites[i].active == 1)
            site_kind = lair_sites[i].type + COMBAT_SITE_LAIR;
    for (i = 0; i < NUM_AROUND; i++)
        road_flags[i] = 0;
    for (i = 0; i < NUM_AROUND; i++)
        river_flags[i] = 0;
    /* BUG: a battle in the first or last column of the map has no road toward the squares across the
       map's edge, though a road runs there. map_x is not wrapped round the map but skipped when off
       it. Only the polar Tundra has land in those columns. */
    for (map_y = y - 1; map_y < y + 2; map_y++)
        for (map_x = x - 1; map_x < x + 2; map_x++)
            if (map_y >= 0 && map_y < MAP_HEIGHT && map_x >= 0 && map_x < MAP_WIDTH &&
                (square_flags[plane][map_y][map_x] & SQUARE_ROAD))
                road_flags[map_x - x + (map_y - y + 1) * 3 + 1] = 1;
    if (square_flags[plane][y][x] & SQUARE_ENCHANTED_ROAD)
        enchanted_road = 1;
    else
        enchanted_road = 0;
    terrain_kind = BATTLEFIELD_WATER;
    /* BUG: after a battle on Myrror, a city's walls on Arcanus are drawn in Myrror's style until a
       battle on an Arcanus desert or mountain. Plane 1 sets city_walls_style to 1, and only those
       two terrains set it back to 0. Fixed in CP 1.60 (W691FEAT). */
    if (Square_Is_Forest(x, y, plane) == 1)
        terrain_kind = BATTLEFIELD_FOREST;
    else if (Square_Is_Hills(x, y, plane) == 1)
        terrain_kind = BATTLEFIELD_HILLS;
    else if (Square_Is_Mountain(x, y, plane) == 1) {
        terrain_kind = BATTLEFIELD_MOUNTAIN;
        city_walls_style = 0;
    } else if (Square_Is_Desert(x, y, plane) == 1) {
        terrain_kind = BATTLEFIELD_DESERT;
        city_walls_style = 0;
    } else if (Square_Is_Swamp(x, y, plane) == 1 || Square_Is_Grasslands(x, y, plane) == 1)
        terrain_kind = BATTLEFIELD_GRASSLANDS;
    else if (Square_Is_River(x, y, plane) == 1)
        terrain_kind = BATTLEFIELD_GRASSLANDS;
    else if (Square_Is_Tundra(x, y, plane) == 1)
        terrain_kind = BATTLEFIELD_TUNDRA;
    else
        terrain_kind = BATTLEFIELD_WATER;
    if (site_kind == COMBAT_SITE_LAIR + LAIR_NATURE_NODE)    /* a Nature Node is fought in forest */
        terrain_kind = BATTLEFIELD_FOREST;
    if (plane == PLANE_MYRROR)
        city_walls_style = 1;
    saved_seed = Get_Random_Seed();
    Set_Random_Seed((long)x * y * (plane + 5) + 10039);
    Load_Combat_Terrain_Pictures(terrain_kind, plane);
    if (skip_combat_map_build == 0)
        Build_Combat_Map(site_kind, house_set, road_flags, enchanted_road, terrain_kind, river_flags,
                         flying_fortress, attacker_floating_island, defender_floating_island, city_walls,
                         population, wall_spells);
    num_vortexes = 0;
    Set_Random_Seed(saved_seed);
    Draw_Combat_Background();
}

/*
 * Builds the combat map: the site's structure, a city's houses and walls, its Wall of Fire and
 * Wall of Darkness, then the terrain (on water, sea and any Floating Islands), roads, tiles,
 * move costs, decorations and terrain features. site_kind: a COMBAT_SITE_ constant; terrain_kind:
 * a BATTLEFIELD_ constant;
 * wall_spells: WALL_SPELL_ bits. flying_fortress goes unused.
 * Changed in CP 1.60 (W456FIX): at sea it no longer lays Floating Island squares; W457FEAT draws a
 * visible island instead.
 * Changed in CP 1.60 (W541FIX, W687FIX): an outpost gets its standing walls where it has City Walls
 * (Wall of Stone), as a city does.
 * Changed in CP 1.60 (W570FIX): it caps each square's cost in the spare walking grid at one move,
 * for units with Pathfinding to move by.
 */
void far Build_Combat_Map(int site_kind, int house_set, int *road_flags, int enchanted_road, int terrain_kind,
                   int *river_flags, int unused_flying_fortress, int attacker_has_floating_island,
                   int defender_has_floating_island, int city_walls, int population, int wall_spells)
{
    int num_rough_patches;
    int num_terrain_2_patches;
    int k;
    int taken;
    int block_x;
    int block_y;
    long saved_seed;
    register int x;
    int y;

    combat_map->num_houses = 0;
    for (y = 0; y <= CITY_SQUARES - 1; y++)
        for (x = 0; x <= CITY_SQUARES - 1; x++)
            combat_map->wall_sections[y][x] = WALL_SECTION_NONE;
    saved_seed = Get_Random_Seed();
    /* BUG: away from a city, a defender within the middle block (5-8, 10-13) can get the city
       walls' +1 defense against an attacker outside it, though no walls stand; where the field
       holds 1, the defenders are also set up leaving two squares free and the computer fights as
       at walls. Build_Combat_Map sets combat_map->city_walls only at a city (not an outpost);
       elsewhere it keeps what the reused screen space held. Fixed in CP 1.60 (W155FIX). */
    switch (site_kind) {
    case COMBAT_SITE_OPEN:
        combat_map->structure = STRUCTURE_NONE;
        break;
    case COMBAT_SITE_OUTPOST:
        combat_map->structure = STRUCTURE_OUTPOST;
        break;
    case COMBAT_SITE_CITY:
        combat_map->structure = STRUCTURE_CITY;
        /* the houses stand in the block of squares x 5-8, y 10-13, off its corners if walls stand */
        /* BUG: in a city of 12,000 or more without City Walls the houses fill the first three rows of
           the block and leave the fourth empty. Every square gets a house, 16 without the walls, but
           num_houses is set to 12, the number the walls leave room for; likewise 11 of 15 in a
           fortress city of 11,000 or more, below. */
        if (population >= CITY_SQUARES * CITY_SQUARES - 4) {
            k = 0;
            for (y = 0; y <= CITY_SQUARES - 1; y++) {
                for (x = 0; x <= CITY_SQUARES - 1; x++) {
                    if (!(((x == 0 && y == 0) || (x == CITY_SQUARES - 1 && y == 0) ||
                           (x == 0 && y == CITY_SQUARES - 1) ||
                           (x == CITY_SQUARES - 1 && y == CITY_SQUARES - 1)) && city_walls != 0)) {
                        combat_map->house_x[k] = x + CITY_MIN_X;
                        combat_map->house_y[k] = y + CITY_MIN_Y;
                        combat_map->house_pictures[k] =
                            combat_house_pictures[house_set * COMBAT_HOUSE_PICTURES +
                            Roll_Die(COMBAT_HOUSE_PICTURES) - 1];
                        k++;
                    }
                }
            }
            combat_map->num_houses = CITY_SQUARES * CITY_SQUARES - 4;
        } else {
            combat_map->num_houses = 0;
            while (combat_map->num_houses < population) {
                block_x = Roll_Die(CITY_SQUARES) - 1;
                block_y = Roll_Die(CITY_SQUARES) - 1;
                x = block_x + CITY_MIN_X;
                y = block_y + CITY_MIN_Y;
                taken = 0;
                if (city_walls == 1) {
                    if (block_x == 0 && block_y == 0)
                        taken = 1;
                    if (block_x == 0 && block_y == CITY_SQUARES - 1)
                        taken = 1;
                    if (block_x == CITY_SQUARES - 1 && block_y == 0)
                        taken = 1;
                    if (block_x == CITY_SQUARES - 1 && block_y == CITY_SQUARES - 1)
                        taken = 1;
                }
                for (k = 0; k < combat_map->num_houses; k++)
                    if (combat_map->house_x[k] == x && combat_map->house_y[k] == y)
                        taken = 1;
                if (taken == 0) {
                    combat_map->house_x[combat_map->num_houses] = x;
                    combat_map->house_y[combat_map->num_houses] = y;
                    combat_map->house_pictures[combat_map->num_houses] =
                        combat_house_pictures[house_set * COMBAT_HOUSE_PICTURES + Roll_Die(COMBAT_HOUSE_PICTURES) - 1];
                    combat_map->num_houses++;
                }
            }
        }
        combat_map->city_walls = city_walls;
        if (city_walls == 1) {
            for (y = 0; y <= CITY_SQUARES - 1; y++)
                for (x = 0; x <= CITY_SQUARES - 1; x++)
                    combat_map->wall_sections[y][x] = WALL_SECTION_STANDING;
            combat_map->wall_sections[1][1] = WALL_SECTION_NONE;
            combat_map->wall_sections[2][1] = WALL_SECTION_NONE;
            combat_map->wall_sections[1][2] = WALL_SECTION_NONE;
            combat_map->wall_sections[2][2] = WALL_SECTION_NONE;
        }
        break;
    case COMBAT_SITE_FORTRESS_CITY:
        combat_map->structure = STRUCTURE_FORTRESS_CITY;
        /* as a city, but square (6, 11) holds the fortress */
        if (population >= CITY_SQUARES * CITY_SQUARES - 5) {
            k = 0;
            for (y = 0; y <= CITY_SQUARES - 1; y++) {
                for (x = 0; x <= CITY_SQUARES - 1; x++) {
                    if (!(((x == 0 && y == 0) || (x == CITY_SQUARES - 1 && y == 0) ||
                           (x == 0 && y == CITY_SQUARES - 1) ||
                           (x == CITY_SQUARES - 1 && y == CITY_SQUARES - 1)) && city_walls != 0) &&
                           !(x == 1 && y == 1)) {
                        combat_map->house_x[k] = x + CITY_MIN_X;
                        combat_map->house_y[k] = y + CITY_MIN_Y;
                        combat_map->house_pictures[k] =
                            combat_house_pictures[house_set * COMBAT_HOUSE_PICTURES +
                            Roll_Die(COMBAT_HOUSE_PICTURES) - 1];
                        k++;
                    }
                }
            }
            combat_map->num_houses = CITY_SQUARES * CITY_SQUARES - 5;
        } else {
            combat_map->num_houses = 0;
            while (combat_map->num_houses < population) {
                block_x = Roll_Die(CITY_SQUARES) - 1;
                block_y = Roll_Die(CITY_SQUARES) - 1;
                x = block_x + CITY_MIN_X;
                y = block_y + CITY_MIN_Y;
                taken = 0;
                if (block_x == 1 && block_y == 1)
                    taken = 1;
                if (city_walls == 1) {
                    if (block_x == 0 && block_y == 0)
                        taken = 1;
                    if (block_x == 0 && block_y == CITY_SQUARES - 1)
                        taken = 1;
                    if (block_x == CITY_SQUARES - 1 && block_y == 0)
                        taken = 1;
                    if (block_x == CITY_SQUARES - 1 && block_y == CITY_SQUARES - 1)
                        taken = 1;
                }
                for (k = 0; k < combat_map->num_houses; k++)
                    if (combat_map->house_x[k] == x && combat_map->house_y[k] == y)
                        taken = 1;
                if (taken == 0) {
                    combat_map->house_x[combat_map->num_houses] = x;
                    combat_map->house_y[combat_map->num_houses] = y;
                    combat_map->house_pictures[combat_map->num_houses] =
                        combat_house_pictures[house_set * COMBAT_HOUSE_PICTURES + Roll_Die(COMBAT_HOUSE_PICTURES) - 1];
                    combat_map->num_houses++;
                }
            }
        }
        combat_map->city_walls = city_walls;
        if (city_walls == 1) {
            for (y = 0; y <= CITY_SQUARES - 1; y++)
                for (x = 0; x <= CITY_SQUARES - 1; x++)
                    combat_map->wall_sections[y][x] = WALL_SECTION_STANDING;
            combat_map->wall_sections[1][1] = WALL_SECTION_NONE;
            combat_map->wall_sections[2][1] = WALL_SECTION_NONE;
            combat_map->wall_sections[1][2] = WALL_SECTION_NONE;
            combat_map->wall_sections[2][2] = WALL_SECTION_NONE;
        }
        break;
    case COMBAT_SITE_LAIR + LAIR_TOWER:
        combat_map->structure = STRUCTURE_TOWER;
        break;
    case COMBAT_SITE_LAIR + LAIR_CHAOS_NODE:
        combat_map->structure = STRUCTURE_CHAOS_NODE;
        break;
    case COMBAT_SITE_LAIR + LAIR_NATURE_NODE:
        combat_map->structure = STRUCTURE_NATURE_NODE;
        break;
    case COMBAT_SITE_LAIR + LAIR_SORCERY_NODE:
        combat_map->structure = STRUCTURE_SORCERY_NODE;
        break;
    case COMBAT_SITE_LAIR + LAIR_MYSTERIOUS_CAVE:
        combat_map->structure = STRUCTURE_CAVE;
        break;
    case COMBAT_SITE_LAIR + LAIR_DUNGEON:
        combat_map->structure = STRUCTURE_RUINS;
        break;
    case COMBAT_SITE_LAIR + LAIR_ANCIENT_TEMPLE:
        combat_map->structure = STRUCTURE_ANCIENT_TEMPLE;
        break;
    case COMBAT_SITE_LAIR + LAIR_ABANDONED_KEEP:
        combat_map->structure = STRUCTURE_ABANDONED_KEEP;
        break;
    case COMBAT_SITE_LAIR + LAIR_MONSTER_LAIR:
        combat_map->structure = STRUCTURE_CAVE;
        break;
    case COMBAT_SITE_LAIR + LAIR_RUINS:
        combat_map->structure = STRUCTURE_RUINS;
        break;
    case COMBAT_SITE_LAIR + LAIR_FALLEN_TEMPLE:
        combat_map->structure = STRUCTURE_FALLEN_TEMPLE;
        break;
    }
    Set_Random_Seed(saved_seed);
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++)
        for (x = 0; x < COMBAT_MAP_WIDTH; x++)
            combat_map->mud[y][x] = 0;
    if (wall_spells & WALL_SPELL_FIRE)
        combat_map->wall_of_fire = 1;
    else
        combat_map->wall_of_fire = 0;
    if (wall_spells & WALL_SPELL_DARKNESS)
        combat_map->wall_of_darkness = 1;
    else
        combat_map->wall_of_darkness = 0;
    combat_enchanted_road = enchanted_road;
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++)
        for (x = 0; x < COMBAT_MAP_WIDTH; x++)
            combat_map->roads[y][x] = 0;
    if (terrain_kind == BATTLEFIELD_WATER) {
        /* open sea: only the Floating Islands give footing, the defender's in the middle */
        for (y = 0; y < COMBAT_MAP_HEIGHT; y++)
            for (x = 0; x < COMBAT_MAP_WIDTH; x++)
                combat_map->terrain[y][x] = COMBAT_SQUARE_OCEAN;
        if (defender_has_floating_island == 1) {
            combat_map->roads[12][5] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[12][6] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[12][7] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[11][5] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[11][6] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[11][7] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[13][5] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[13][6] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[13][7] = COMBAT_ROAD_FLOATING_ISLAND;
            combat_map->roads[13][8] = COMBAT_ROAD_FLOATING_ISLAND | COMBAT_ROAD_ISLAND_PICTURE;
        }
        if (attacker_has_floating_island == 1) {
            /* joined to the defender's on its east, else alone at x 16-18 */
            if (defender_has_floating_island == 1) {
                combat_map->roads[12][8] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[12][9] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[12][10] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[12][11] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[11][9] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[11][10] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[11][11] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[13][9] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[13][10] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[13][11] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[13][12] = COMBAT_ROAD_FLOATING_ISLAND | COMBAT_ROAD_ISLAND_PICTURE;
            } else {
                combat_map->roads[11][16] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[11][17] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[11][18] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[10][16] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[10][17] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[10][18] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[12][16] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[12][17] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[12][18] = COMBAT_ROAD_FLOATING_ISLAND;
                combat_map->roads[12][19] = COMBAT_ROAD_FLOATING_ISLAND | COMBAT_ROAD_ISLAND_PICTURE;
            }
        }
    } else {
        for (y = 0; y < COMBAT_MAP_HEIGHT; y++)
            for (x = 0; x < COMBAT_MAP_WIDTH; x++)
                combat_map->terrain[y][x] = COMBAT_SQUARE_OPEN;
        num_rough_patches = 0;
        num_terrain_2_patches = 8;
        if (terrain_kind == BATTLEFIELD_GRASSLANDS)
            num_rough_patches = 5;
        if (terrain_kind == BATTLEFIELD_HILLS)
            num_rough_patches = 20;
        if (terrain_kind == BATTLEFIELD_DESERT)
            num_rough_patches = 10;
        if (terrain_kind == BATTLEFIELD_MOUNTAIN)
            num_rough_patches = 30;
        if (terrain_kind == BATTLEFIELD_TUNDRA)
            num_rough_patches = 10;
        if (terrain_kind == BATTLEFIELD_FOREST)
            num_rough_patches = 5;
        Scatter_Combat_Terrain(COMBAT_SQUARE_ROUGH, num_rough_patches, 8, 3);
        Scatter_Combat_Terrain(COMBAT_SQUARE_GROUND_2, num_terrain_2_patches, 4, 0);
        if (terrain_kind == BATTLEFIELD_GRASSLANDS)
            Lay_Combat_River(river_flags);
        Lay_Combat_Roads(site_kind, road_flags);
        Trim_Combat_Rough_Ground(site_kind);
        Fill_Combat_Terrain_Gaps();
    }
    Set_Combat_Map_Tiles(terrain_kind);
    Set_Combat_Move_Costs(site_kind, city_walls);
    if (terrain_kind == BATTLEFIELD_WATER) {
        combat_map->num_decorations = 0;
        combat_map->num_features = 0;
    } else {
        combat_map->num_decorations = 0;
        combat_map->num_features = 0;
        Scatter_Combat_Decorations(terrain_kind, site_kind);
        Place_Combat_Terrain_Features(terrain_kind, site_kind);
    }
}

/*
 * Scatters the combat map's decorations, more on forest, fewer on desert, in clusters on open
 * squares free of roads, structures and walls; each makes its square's walking cost 1 dearer, up
 * to 4. Gives up after 500 misses. The return value means nothing; the caller ignores it.
 * Changed in CP 1.60 (W685FIX): a decoration is placed only above screen line 174, not 180, clear
 * of the bottom panel.
 */
int far Scatter_Combat_Decorations(int terrain_kind, int site_kind)
{
    int num_wanted;
    int blocked;
    int k;
    int sub_x;
    int sub_y;
    int screen_x;
    int screen_y;
    int num_clusters;
    int cluster_x;
    int cluster_y;
    int cluster;
    int misses;
    int per_cluster;
    register int x;
    int y;

    if (terrain_kind == BATTLEFIELD_GRASSLANDS || terrain_kind == BATTLEFIELD_HILLS)
        num_wanted = Roll_Die(20);
    else if (terrain_kind == BATTLEFIELD_DESERT)
        num_wanted = Roll_Die(10);
    else if (terrain_kind == BATTLEFIELD_MOUNTAIN)
        num_wanted = Roll_Die(40);
    else if (terrain_kind == BATTLEFIELD_TUNDRA)
        num_wanted = Roll_Die(20);
    else
        num_wanted = Roll_Die(30) + 30;
    combat_map->num_decorations = 0;
    if (num_wanted == 0)
        return 0;
    num_clusters = Roll_Die(4) + num_wanted / 10;
    if (num_wanted < num_clusters)
        return 0;
    per_cluster = num_wanted / num_clusters;
    if (per_cluster < 1)
        per_cluster = 1;
    misses = 0;
    for (cluster = 0; cluster < num_clusters; cluster++) {
        /* the original retries with goto: a do-while compiles shorter, and a loop's continue
           goes by a jump at the loop's end */
    pick_center:
        if (misses > 500)
            return;
        cluster_x = Roll_Die(COMBAT_MAP_WIDTH) - 1;
        cluster_y = Roll_Die(COMBAT_MAP_HEIGHT) - 1;
        if (combat_map->roads[cluster_y][cluster_x] != 0)
            goto pick_center;
        if (combat_map->terrain[cluster_y][cluster_x] != COMBAT_SQUARE_OPEN)
            goto pick_center;
        /* BUG: a battlefield can get far fewer decorations than were wanted. A cluster may be
           centered off the battlefield and the screen, where all its decorations miss, and one
           such cluster can use up the 500 misses. This test never holds: Set_Combat_Map_Tiles
           stores only tile numbers below 0x44 in combat_map->tiles; walking_costs is what holds
           0xFF off the battlefield. Fixed in CP 1.60 (W685FIX). */
        if (combat_map->tiles[cluster_y][cluster_x] == 0xFF)
            goto pick_center;
        for (k = 0; k < per_cluster; k++) {
            x = Roll_Die(7) + cluster_x - 4;
            y = Roll_Die(7) + cluster_y - 4;
            sub_x = Roll_Die(6);
            sub_y = Roll_Die(6);
            blocked = 0;
            /* LATENT BUG: a decoration would be drawn at the screen's bottom right corner, on
               (21, 11), off the grid's east edge. The bounds tests check cluster_x and cluster_y,
               always on the grid, not x and y, up to 3 squares from them, and (21, 11) is read as
               (0, 12). One is placed there now and then, but nothing shows: at screen line 178 or
               179 it lies under the bottom panel, below line 163 where Draw_Combat_Map's window
               ends, and the walking cost it raises is (0, 12)'s, off the battlefield and impassable. */
            if (cluster_x < 0)
                blocked = 1;
            if (cluster_y < 0)
                blocked = 1;
            if (cluster_x >= COMBAT_MAP_WIDTH)
                blocked = 1;
            if (cluster_y >= COMBAT_MAP_HEIGHT)
                blocked = 1;
            /* except on open land and at towers, not on the middle squares (5-7, 11-13) */
            if (site_kind == COMBAT_SITE_OPEN || site_kind == COMBAT_SITE_LAIR + LAIR_TOWER) {
            } else if (y >= 11 && y <= 13 && x >= 5 && x <= 7)
                blocked = 1;
            if (combat_map->roads[y][x] != 0)
                blocked = 1;
            if (combat_map->terrain[y][x] != COMBAT_SQUARE_OPEN)
                blocked = 1;
            if (combat_map->tiles[y][x] == 0xFF)
                blocked = 1;
            if (combat_map->structure != STRUCTURE_NONE && combat_map->structure != STRUCTURE_NATURE_NODE &&
                x >= 5 && x <= 7 && y >= 10 && y <= 12)
                blocked = 1;
            /* a city's: the squares of its walls' east and south sides */
            if ((combat_map->structure == STRUCTURE_CITY || combat_map->structure == STRUCTURE_FORTRESS_CITY) &&
                ((x == 8 && y == 10) || (x == 8 && y == 11) || (x == 8 && y == 12) ||
                 (x == 8 && y == 13) || (x == 5 && y == 13) || (x == 6 && y == 13) ||
                 (x == 7 && y == 13) || (x == 8 && y == 13)))
                blocked = 1;
            Combat_Square_To_Screen(x, y, sub_x, sub_y, &screen_x, &screen_y);
            if (blocked == 0 && screen_x > 0 && screen_x < SCREEN_WIDTH && screen_y > 0 && screen_y < 180) {
                combat_map->decoration_x[combat_map->num_decorations] = screen_x - 5;
                combat_map->decoration_y[combat_map->num_decorations] = screen_y;
                if (combat_map->walking_costs[y][x] < 4)
                    combat_map->walking_costs[y][x] += 1;
                if (combat_map->unused_walking_costs[y][x] < 4)
                    combat_map->unused_walking_costs[y][x] += 1;
                combat_map->decoration_kinds[combat_map->num_decorations] = Roll_Die(5) - 1;
                combat_map->num_decorations++;
            } else {
                misses++;
                if (misses < 500)
                    k--;
            }
        }
    }
}

/*
 * Places the combat map's terrain features, more on mountains and tundra, one by one on open
 * squares free of roads, structures and walls; each makes its square's walking cost 1 dearer, up
 * to 4. A feature that will not fit is tried again elsewhere, with no limit.
 * Changed in CP 1.60 (W685FIX): a terrain feature is placed only above screen line 165, not 180.
 * Changed in CP 1.60 (W732FIX): a terrain feature sits further back in its square (in-square
 * offsets 2-3, not 4-5) and is not shifted 5 pixels left, so that it no longer covers a unit's
 * figure.
 */
void far Place_Combat_Terrain_Features(int terrain_kind, int site_kind)
{
    int num_wanted;
    int blocked;
    int k;
    int sub_x;
    int sub_y;
    int screen_x;
    int screen_y;
    register int x;
    int y;

    if (terrain_kind == BATTLEFIELD_GRASSLANDS || terrain_kind == BATTLEFIELD_HILLS)
        num_wanted = Roll_Die(5) - 1;
    else if (terrain_kind == BATTLEFIELD_DESERT)
        num_wanted = Roll_Die(8) - 1;
    else if (terrain_kind == BATTLEFIELD_MOUNTAIN)
        num_wanted = Roll_Die(12);
    else if (terrain_kind == BATTLEFIELD_TUNDRA)
        num_wanted = Roll_Die(12) + 4;
    else
        num_wanted = Roll_Die(8);
    combat_map->num_features = 0;
    for (k = 0; k < num_wanted; k++) {
        x = Roll_Die(COMBAT_MAP_WIDTH) - 1;
        y = Roll_Die(COMBAT_MAP_HEIGHT) - 1;
        sub_x = Roll_Die(2) + 3;
        sub_y = Roll_Die(2) + 3;
        blocked = 0;
        /* except on open land and at towers, not on the middle squares (5-7, 11-13) */
        if (site_kind == COMBAT_SITE_OPEN || site_kind == COMBAT_SITE_LAIR + LAIR_TOWER) {
        } else if (y >= 11 && y <= 13 && x >= 5 && x <= 7)
            blocked = 1;
        if (combat_map->roads[y][x] != 0)
            blocked = 1;
        if (combat_map->terrain[y][x] != COMBAT_SQUARE_OPEN)
            blocked = 1;
        if (combat_map->tiles[y][x] == 0xFF)
            blocked = 1;
        if (combat_map->structure != STRUCTURE_NONE && combat_map->structure != STRUCTURE_NATURE_NODE &&
            x >= 5 && x <= 7 && y >= 10 && y <= 12)
            blocked = 1;
        /* BUG: on every battlefield, not only a city's, squares (8, 11-13) and (5-7, 13) get no
           terrain feature. The bracket of the structure test closes after the first square, so
           only (8, 10) is kept free for a city's walls alone. */
        if (((combat_map->structure == STRUCTURE_CITY ||
            combat_map->structure == STRUCTURE_FORTRESS_CITY) && x == 8 && y == 10) ||
            (x == 8 && y == 11) || (x == 8 && y == 12) || (x == 8 && y == 13) ||
            (x == 5 && y == 13) || (x == 6 && y == 13) || (x == 7 && y == 13) ||
            (x == 8 && y == 13))
            blocked = 1;
        Combat_Square_To_Screen(x, y, sub_x, sub_y, &screen_x, &screen_y);
        if (blocked == 0 && screen_x > 0 && screen_x < SCREEN_WIDTH && screen_y > 0 && screen_y < 180) {
            combat_map->feature_x[combat_map->num_features] = screen_x - 5;
            combat_map->feature_y[combat_map->num_features] = screen_y;
            if (combat_map->walking_costs[y][x] < 4)
                combat_map->walking_costs[y][x] += 1;
            if (combat_map->unused_walking_costs[y][x] < 4)
                combat_map->unused_walking_costs[y][x] += 1;
            combat_map->feature_pictures[combat_map->num_features] = terrain_feature_pictures[Roll_Die(5) - 1];
            combat_map->num_features++;
        } else
            k--;
    }
}

/*
 * Lays the combat map's roads: if the battle's overland square has one, a winding road from the
 * middle (a city's houses) to each edge whose overland neighbors have one, road_flags giving the
 * 3x3 squares around it as Lay_Combat_River's river_flags do. Then each road square gets the bits
 * of the pieces joining its road neighbors, and half of them, at random, the other road style.
 */
void far Lay_Combat_Roads(int site_kind, int *road_flags)
{
    int center_x;
    int center_y;
    int dir;
    int next_x;
    int next_y;
    int straight_steps;
    int unused_north_west;
    int north;
    int unused_north_east;
    int prev_dir;
    int west;
    int unused_square;
    int east;
    int unused_south_west;
    int south;
    int unused_south_east;
    register int x;
    int y;

    for (y = 0; y < COMBAT_MAP_HEIGHT; y++)
        for (x = 0; x < COMBAT_MAP_WIDTH; x++)
            combat_map->roads[y][x] = 0;

    /* each road keeps its direction for two steps, then mostly heads on toward its edge, at
       random turning aside but never back */
    if (road_flags[AROUND_MIDDLE] == 1) {
        center_x = 10;
        center_y = 10;
        /* to the east edge */
        if (road_flags[AROUND_EAST] == 1 || road_flags[AROUND_NORTH_EAST] == 1) {
            x = center_x;
            y = center_y;
            if (site_kind == COMBAT_SITE_CITY || site_kind == COMBAT_SITE_FORTRESS_CITY) {
                x = 7;
                y = 12;
            }
            combat_map->roads[y][x] = 1;
            prev_dir = DIRECTION_EAST;
            dir = DIRECTION_EAST;
            straight_steps = 0;
            while (x < COMBAT_MAP_WIDTH - 1) {
                if (straight_steps < 2) {
                    dir = prev_dir;
                    straight_steps++;
                } else {
                pick_east:
                    if (Roll_Die(4) != 1)
                        dir = DIRECTION_EAST;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == DIRECTION_WEST)
                        goto pick_east;
                    straight_steps = 1;
                }
                prev_dir = dir;
                next_x = x + direction_dx[dir];
                next_y = y + direction_dy[dir];
                if (next_x >= 0 && next_x < COMBAT_MAP_WIDTH && next_y >= 0 && dir != DIRECTION_WEST &&
                    next_y < COMBAT_MAP_HEIGHT) {
                    x = next_x;
                    y = next_y;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
        /* to the north edge */
        if (road_flags[AROUND_NORTH] == 1 || road_flags[AROUND_NORTH_WEST] == 1) {
            x = center_x;
            y = center_y;
            if (site_kind == COMBAT_SITE_CITY || site_kind == COMBAT_SITE_FORTRESS_CITY) {
                x = 7;
                y = 11;
            }
            combat_map->roads[y][x] = 1;
            prev_dir = DIRECTION_NORTH;
            straight_steps = 0;
            dir = DIRECTION_NORTH;
            while (y > 0) {
                if (straight_steps < 2) {
                    dir = prev_dir;
                    straight_steps++;
                } else {
                pick_north:
                    if (Roll_Die(3) != 1)
                        dir = DIRECTION_NORTH;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == DIRECTION_SOUTH)
                        goto pick_north;
                    if (dir != prev_dir)
                        straight_steps = 1;
                }
                prev_dir = dir;
                next_x = x + direction_dx[dir];
                next_y = y + direction_dy[dir];
                if (next_x >= 0 && next_x < COMBAT_MAP_WIDTH && next_y >= 0 && next_y < COMBAT_MAP_HEIGHT) {
                    x = next_x;
                    y = next_y;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
        /* to the west edge */
        if (road_flags[AROUND_WEST] == 1 || road_flags[AROUND_SOUTH_WEST] == 1) {
            x = center_x;
            y = center_y;
            if (site_kind == COMBAT_SITE_CITY || site_kind == COMBAT_SITE_FORTRESS_CITY) {
                x = 6;
                y = 12;
            }
            combat_map->roads[y][x] = 1;
            prev_dir = DIRECTION_WEST;
            dir = DIRECTION_SOUTH;
            straight_steps = 0;
            while (x > 0) {
                if (straight_steps < 2) {
                    dir = prev_dir;
                    straight_steps++;
                } else {
                pick_west:
                    if (Roll_Die(4) != 1)
                        dir = DIRECTION_WEST;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == DIRECTION_EAST)
                        goto pick_west;
                    straight_steps = 1;
                }
                prev_dir = dir;
                next_x = x + direction_dx[dir];
                next_y = y + direction_dy[dir];
                if (next_x >= 0 && next_x < COMBAT_MAP_WIDTH && next_y >= 0 && next_y < COMBAT_MAP_HEIGHT) {
                    x = next_x;
                    y = next_y;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
        /* to the south edge */
        if (road_flags[AROUND_SOUTH] == 1 || road_flags[AROUND_SOUTH_EAST] == 1) {
            x = center_x;
            y = center_y;
            if (site_kind == COMBAT_SITE_CITY || site_kind == COMBAT_SITE_FORTRESS_CITY) {
                x = 7;
                y = 12;
            }
            combat_map->roads[y][x] = 1;
            prev_dir = DIRECTION_SOUTH;
            dir = DIRECTION_SOUTH;
            straight_steps = 0;
            while (y < COMBAT_MAP_HEIGHT - 1) {
                if (straight_steps < 2) {
                    dir = prev_dir;
                    straight_steps++;
                } else {
                pick_south:
                    if (Roll_Die(4) != 1)
                        dir = DIRECTION_SOUTH;
                    else
                        dir = Roll_Die(4) - 1;
                    if (dir == DIRECTION_NORTH)
                        goto pick_south;
                    straight_steps = 1;
                }
                prev_dir = dir;
                next_x = x + direction_dx[dir];
                next_y = y + direction_dy[dir];
                if (next_x >= 0 && next_x < COMBAT_MAP_WIDTH && next_y >= 0 && next_y < COMBAT_MAP_HEIGHT) {
                    x = next_x;
                    y = next_y;
                    combat_map->roads[y][x] = 1;
                }
            }
        }
    }

    /* a piece for each pair of its north, south, east and west neighbors that are road; off the
       grid counts as road */
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
        for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
            if (combat_map->roads[y][x] != 0) {
                unused_north_west = combat_map->roads[y - 1][x - 1];
                north = combat_map->roads[y - 1][x];
                unused_north_east = combat_map->roads[y - 1][x + 1];
                west = combat_map->roads[y][x - 1];
                unused_square = combat_map->roads[y][x];
                east = combat_map->roads[y][x + 1];
                unused_south_west = combat_map->roads[y + 1][x - 1];
                south = combat_map->roads[y + 1][x];
                unused_south_east = combat_map->roads[y + 1][x + 1];
                if (y == 0) {
                    unused_north_west = 1;
                    north = 1;
                    unused_north_east = 1;
                }
                if (y == COMBAT_MAP_HEIGHT - 1) {
                    unused_south_west = 1;
                    south = 1;
                    unused_south_east = 1;
                }
                if (x == 0) {
                    unused_north_west = 1;
                    west = 1;
                    unused_south_west = 1;
                }
                if (x == COMBAT_MAP_WIDTH - 1) {
                    unused_north_east = 1;
                    east = 1;
                    unused_south_east = 1;
                }
                if (west != 0 && east != 0)
                    combat_map->roads[y][x] += COMBAT_ROAD_WEST_EAST;
                if (north != 0 && south != 0)
                    combat_map->roads[y][x] += COMBAT_ROAD_NORTH_SOUTH;
                if (north != 0 && west != 0)
                    combat_map->roads[y][x] += COMBAT_ROAD_NORTH_WEST;
                if (east != 0 && north != 0)
                    combat_map->roads[y][x] += COMBAT_ROAD_NORTH_EAST;
                if (south != 0 && east != 0)
                    combat_map->roads[y][x] += COMBAT_ROAD_SOUTH_EAST;
                if (west != 0 && south != 0)
                    combat_map->roads[y][x] += COMBAT_ROAD_SOUTH_WEST;
            }
        }
    }

    /* half the road squares, at random, drawn in the other style */
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++)
        for (x = 0; x < COMBAT_MAP_WIDTH; x++)
            if (combat_map->roads[y][x] != 0 && Roll_Die(2) == 1)
                combat_map->roads[y][x] = combat_map->roads[y][x] & ~COMBAT_ROAD_FIRST_STYLE;
}

/* Lays a river across the combat map when river_flags, the 3x3 overland squares around
   the battle's (AROUND_), marks its own: a random walk east and north if
   it marks E, NE, W or SW, else east and south if NW, N, S or SE. Set_Up_Combat_Map passes an array it
   only zeroes, so no river is ever laid. */
void far Lay_Combat_River(int *river_flags)
{
    int x;
    int y;
    int next_x;
    int next_y;
    int alternate;
    int allowed;
    int dir;

    alternate = 0;
    if (river_flags[AROUND_MIDDLE] != 1)
        return;
    if (river_flags[AROUND_EAST] == 1 || river_flags[AROUND_NORTH_EAST] == 1 ||
        river_flags[AROUND_WEST] == 1 || river_flags[AROUND_SOUTH_WEST] == 1) {
        x = 7;
        y = 20;
        while (x < COMBAT_MAP_WIDTH - 1 && y > 0) {
            if (Roll_Die(2) != 1) {
                if (alternate == 0)
                    dir = DIRECTION_EAST;
                else
                    dir = DIRECTION_NORTH;
            } else
                dir = Roll_Die(4) - 1;
            alternate = 1 - alternate;
            next_x = x + direction_dx[dir];
            next_y = y + direction_dy[dir];
            allowed = 1;
            if (dir == DIRECTION_WEST)
                allowed = 0;
            if (dir == DIRECTION_SOUTH)
                allowed = 0;
            if (next_x >= 0 && next_x < COMBAT_MAP_WIDTH && next_y >= 0 && allowed == 1 && next_y < COMBAT_MAP_HEIGHT) {
                x = next_x;
                y = next_y;
                combat_map->terrain[y][x] = COMBAT_SQUARE_RIVER;
            }
        }
    } else if (river_flags[AROUND_NORTH_WEST] == 1 || river_flags[AROUND_NORTH] == 1 ||
        river_flags[AROUND_SOUTH] == 1 || river_flags[AROUND_SOUTH_EAST] == 1) {
        x = Roll_Die(8) + 4;
        /* LATENT BUG: the river would be a few squares along the bottom edge, most off the
           battlefield's diamond, not one across it. The walk starts on row 20, so its first step
           south, to row 21, ends the loop. Set_Up_Combat_Map never sets a river flag, so no river
           is laid. Fixed in CP 1.60 (W691FEAT). */
        y = 20;
        while (x < COMBAT_MAP_WIDTH - 1 && y < COMBAT_MAP_HEIGHT - 1) {
            if (Roll_Die(2) != 1) {
                if (alternate == 0)
                    dir = DIRECTION_EAST;
                else
                    dir = DIRECTION_SOUTH;
            } else
                dir = Roll_Die(4) - 1;
            alternate = 1 - alternate;
            next_x = x + direction_dx[dir];
            next_y = y + direction_dy[dir];
            allowed = 1;
            if (dir == DIRECTION_WEST)
                allowed = 0;
            if (dir == DIRECTION_NORTH)
                allowed = 0;
            if (next_x >= 0 && next_x < COMBAT_MAP_WIDTH && next_y >= 0 && allowed == 1 && next_y < COMBAT_MAP_HEIGHT) {
                x = next_x;
                y = next_y;
                combat_map->terrain[y][x] = COMBAT_SQUARE_RIVER;
            }
        }
    }
}

/* Fills the one-square gaps in the combat map's patches of COMBAT_SQUARE_GROUND_2: over 10 passes, an open
   square between two such squares, left and right or above and below, becomes one too. */
void far Fill_Combat_Terrain_Gaps(void)
{
    int pass;
    register int x;
    register int y;

    for (pass = 0; pass < 10; pass++) {
        for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
            for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
                if (combat_map->terrain[y][x] != COMBAT_SQUARE_OPEN)
                    continue;
                if (combat_map->terrain[y][x + 1] == COMBAT_SQUARE_GROUND_2 &&
                    combat_map->terrain[y][x - 1] == COMBAT_SQUARE_GROUND_2)
                    combat_map->terrain[y][x] = COMBAT_SQUARE_GROUND_2;
                if (combat_map->terrain[y - 1][x] == COMBAT_SQUARE_GROUND_2 &&
                    combat_map->terrain[y + 1][x] == COMBAT_SQUARE_GROUND_2)
                    combat_map->terrain[y][x] = COMBAT_SQUARE_GROUND_2;
            }
        }
    }
}

/* Trims the combat map's rough ground: over 8 passes, a rough square next to a
   terrain-2 square or on a road becomes open; at any site but open land so do
   the rough squares of the middle block, rows 10-13, columns 5-8, where its buildings stand. */
void far Trim_Combat_Rough_Ground(int site_kind)
{
    int pass;
    register int x;
    register int y;

    for (pass = 0; pass < 8; pass++) {
        for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
            for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
                if (combat_map->terrain[y][x] != COMBAT_SQUARE_ROUGH)
                    continue;
                if (combat_map->terrain[y - 1][x - 1] == COMBAT_SQUARE_GROUND_2 ||
                    combat_map->terrain[y - 1][x] == COMBAT_SQUARE_GROUND_2 ||
                    combat_map->terrain[y - 1][x + 1] == COMBAT_SQUARE_GROUND_2 ||
                    combat_map->terrain[y][x - 1] == COMBAT_SQUARE_GROUND_2 ||
                    combat_map->terrain[y][x + 1] == COMBAT_SQUARE_GROUND_2 ||
                    combat_map->terrain[y + 1][x - 1] == COMBAT_SQUARE_GROUND_2 ||
                    combat_map->terrain[y + 1][x] == COMBAT_SQUARE_GROUND_2 ||
                    combat_map->terrain[y + 1][x + 1] == COMBAT_SQUARE_GROUND_2)
                    combat_map->terrain[y][x] = COMBAT_SQUARE_OPEN;
                if (combat_map->roads[y][x] != 0)
                    combat_map->terrain[y][x] = COMBAT_SQUARE_OPEN;
            }
        }
    }
    if (site_kind != COMBAT_SITE_OPEN) {
        for (y = CITY_MIN_Y; y <= CITY_MAX_Y; y++)
            for (x = CITY_MIN_X; x <= CITY_MAX_X; x++)
                if (combat_map->terrain[y][x] == COMBAT_SQUARE_ROUGH)
                    combat_map->terrain[y][x] = COMBAT_SQUARE_OPEN;
    }
}

/* Picks each combat square's tile picture from its terrain and its neighbors': plain ground, its
   edges next to COMBAT_SQUARE_GROUND_2, that ground, rough ground in 16 shapes by which sides adjoin more, the
   river's joined pieces, ocean and COMBAT_SQUARE_CLOUD. terrain_kind (Set_Up_Combat_Map's) goes unused. */
void far Set_Combat_Map_Tiles(int unused_terrain_kind)
{
    int north_west;
    int north;
    int north_east;
    int west;
    int square;
    int east;
    int south_west;
    int south;
    int south_east;
    int shape;
    int ground_base;   /* the five tile bases are all 0 */
    int terrain_2_base;
    int edge_base;
    int unused_base;
    int rough_base;
    register int x;
    int y;

    ground_base = 0;
    terrain_2_base = 0;
    edge_base = 0;
    unused_base = 0;
    rough_base = 0;
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
        for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
            north_west = combat_map->terrain[y - 1][x - 1];
            north = combat_map->terrain[y - 1][x];
            north_east = combat_map->terrain[y - 1][x + 1];
            west = combat_map->terrain[y][x - 1];
            square = combat_map->terrain[y][x];
            east = combat_map->terrain[y][x + 1];
            south_west = combat_map->terrain[y + 1][x - 1];
            south = combat_map->terrain[y + 1][x];
            south_east = combat_map->terrain[y + 1][x + 1];
            /* off the grid counts as open ground */
            if (y == 0) {
                north_west = COMBAT_SQUARE_OPEN;
                north = COMBAT_SQUARE_OPEN;
                north_east = COMBAT_SQUARE_OPEN;
            }
            if (y == COMBAT_MAP_HEIGHT - 1) {
                south_west = COMBAT_SQUARE_OPEN;
                south = COMBAT_SQUARE_OPEN;
                south_east = COMBAT_SQUARE_OPEN;
            }
            if (x == 0) {
                north_west = COMBAT_SQUARE_OPEN;
                west = COMBAT_SQUARE_OPEN;
                south_west = COMBAT_SQUARE_OPEN;
            }
            if (x == COMBAT_MAP_WIDTH - 1) {
                north_east = COMBAT_SQUARE_OPEN;
                east = COMBAT_SQUARE_OPEN;
                south_east = COMBAT_SQUARE_OPEN;
            }
            if (square == COMBAT_SQUARE_OPEN) {
                if (east == COMBAT_SQUARE_GROUND_2) {
                    if (north == COMBAT_SQUARE_GROUND_2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 27;
                    else if (south == COMBAT_SQUARE_GROUND_2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 11;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 29;
                } else if (north == COMBAT_SQUARE_GROUND_2) {
                    if (west == COMBAT_SQUARE_GROUND_2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 21;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 23;
                } else if (west == COMBAT_SQUARE_GROUND_2) {
                    /* the north test here and the east and west tests below are never true:
                       those cases were taken above */
                    if (north == COMBAT_SQUARE_GROUND_2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 21;
                    else if (south == COMBAT_SQUARE_GROUND_2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 15;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 17;
                } else if (south == COMBAT_SQUARE_GROUND_2) {
                    if (east == COMBAT_SQUARE_GROUND_2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 11;
                    else if (west == COMBAT_SQUARE_GROUND_2)
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 15;
                    else
                        combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 9;
                } else if (south_east == COMBAT_SQUARE_GROUND_2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 7;
                else if (north_east == COMBAT_SQUARE_GROUND_2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 25;
                else if (north_west == COMBAT_SQUARE_GROUND_2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 19;
                else if (south_west == COMBAT_SQUARE_GROUND_2)
                    combat_map->tiles[y][x] = Roll_Die(2) + edge_base + 13;
                else
                    combat_map->tiles[y][x] = Roll_Die(4) + ground_base - 1;
            }
            if (combat_map->terrain[y][x] == COMBAT_SQUARE_RIVER) {
                /* the river runs on off the grid */
                if (y == 0) {
                    north_west = COMBAT_SQUARE_RIVER;
                    north = COMBAT_SQUARE_RIVER;
                    north_east = COMBAT_SQUARE_RIVER;
                }
                if (y == COMBAT_MAP_HEIGHT - 1) {
                    south_west = COMBAT_SQUARE_RIVER;
                    south = COMBAT_SQUARE_RIVER;
                    south_east = COMBAT_SQUARE_RIVER;
                }
                if (x == 0) {
                    north_west = COMBAT_SQUARE_RIVER;
                    west = COMBAT_SQUARE_RIVER;
                    south_west = COMBAT_SQUARE_RIVER;
                }
                if (x == COMBAT_MAP_WIDTH - 1) {
                    north_east = COMBAT_SQUARE_RIVER;
                    east = COMBAT_SQUARE_RIVER;
                    south_east = COMBAT_SQUARE_RIVER;
                }
                /* LATENT BUG: a river square with river on one side only, such as the first one
                   Lay_Combat_River lays, would show whatever tile the memory last held. None of
                   these tests sets its tile; but only Lay_Combat_River lays river, and
                   Set_Up_Combat_Map never gives it a river flag. Fixed in CP 1.60 (W691FEAT). */
                if (west == COMBAT_SQUARE_RIVER && east == COMBAT_SQUARE_RIVER)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + COMBAT_TILE_RIVER;
                if (north == COMBAT_SQUARE_RIVER && south == COMBAT_SQUARE_RIVER)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + COMBAT_TILE_RIVER + 1;
                if (north == COMBAT_SQUARE_RIVER && west == COMBAT_SQUARE_RIVER)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + COMBAT_TILE_RIVER + 2;
                if (east == COMBAT_SQUARE_RIVER && north == COMBAT_SQUARE_RIVER)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + COMBAT_TILE_RIVER + 3;
                if (south == COMBAT_SQUARE_RIVER && east == COMBAT_SQUARE_RIVER)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + COMBAT_TILE_RIVER + 4;
                if (west == COMBAT_SQUARE_RIVER && south == COMBAT_SQUARE_RIVER)
                    combat_map->tiles[y][x] = (Roll_Die(2) - 1) * 6 + COMBAT_TILE_RIVER + 5;
                if (y == 0) {
                    north_west = COMBAT_SQUARE_OPEN;
                    north = COMBAT_SQUARE_OPEN;
                    north_east = COMBAT_SQUARE_OPEN;
                }
                if (y == COMBAT_MAP_HEIGHT - 1) {
                    south_west = COMBAT_SQUARE_OPEN;
                    south = COMBAT_SQUARE_OPEN;
                    south_east = COMBAT_SQUARE_OPEN;
                }
                if (x == 0) {
                    north_west = COMBAT_SQUARE_OPEN;
                    west = COMBAT_SQUARE_OPEN;
                    south_west = COMBAT_SQUARE_OPEN;
                }
                if (x == COMBAT_MAP_WIDTH - 1) {
                    north_east = COMBAT_SQUARE_OPEN;
                    east = COMBAT_SQUARE_OPEN;
                    south_east = COMBAT_SQUARE_OPEN;
                }
            }
            if (square == COMBAT_SQUARE_GROUND_2)
                combat_map->tiles[y][x] = Roll_Die(4) + terrain_2_base + 3;
            if (square == COMBAT_SQUARE_OCEAN)
                combat_map->tiles[y][x] = Roll_Die(4) + COMBAT_TILE_OCEAN - 1;
            if (square == COMBAT_SQUARE_CLOUD)
                combat_map->tiles[y][x] = Roll_Die(4) + COMBAT_TILE_CLOUD - 1;
            /* rough ground: the picture by which of the four squares next to it are rough too */
            if (square == COMBAT_SQUARE_ROUGH) {
                if (north == COMBAT_SQUARE_ROUGH) {
                    if (east == COMBAT_SQUARE_ROUGH) {
                        if (south == COMBAT_SQUARE_ROUGH) {
                            if (west == COMBAT_SQUARE_ROUGH)
                                shape = 4;
                            else
                                shape = 10;
                        } else {
                            if (west == COMBAT_SQUARE_ROUGH)
                                shape = 13;
                            else
                                shape = 12;
                        }
                    } else {
                        if (south == COMBAT_SQUARE_ROUGH) {
                            if (west == COMBAT_SQUARE_ROUGH)
                                shape = 11;
                            else
                                shape = 1;
                        } else {
                            if (west == COMBAT_SQUARE_ROUGH)
                                shape = 14;
                            else
                                shape = 5;
                        }
                    }
                } else if (east == COMBAT_SQUARE_ROUGH) {
                    if (south == COMBAT_SQUARE_ROUGH) {
                        if (west == COMBAT_SQUARE_ROUGH)
                            shape = 8;
                        else
                            shape = 7;
                    } else {
                        if (west == COMBAT_SQUARE_ROUGH)
                            shape = 3;
                        else
                            shape = 2;
                    }
                } else if (south == COMBAT_SQUARE_ROUGH) {
                    if (west == COMBAT_SQUARE_ROUGH)
                        shape = 9;
                    else
                        shape = 0;
                } else {
                    if (west == COMBAT_SQUARE_ROUGH)
                        shape = 6;
                    else
                        shape = 15;
                }
                combat_map->tiles[y][x] = shape + rough_base + 32;
            }
        }
    }
}

/* Sets the combat map's four move cost grids from each square's terrain, roads and Floating
   Islands, makes the corners off the diamond-shaped battlefield impassable and, except on open
   land or at a city, the middle square (6, 11) too, where the outpost,
   fortress, tower, node or lair stands. site_kind and city_walls go unused. */
void far Set_Combat_Move_Costs(int unused_site_kind, int unused_city_walls)
{
    register int y;
    register int x;
    int square;

    for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
        for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
            square = combat_map->terrain[y][x];
            switch (square) {
            case COMBAT_SQUARE_OPEN:
                combat_map->walking_costs[y][x] = 2;
                combat_map->flying_costs[y][x] = 2;
                combat_map->unused_walking_costs[y][x] = 2;
                combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
                break;
            case COMBAT_SQUARE_ROUGH:
                combat_map->walking_costs[y][x] = 4;
                combat_map->flying_costs[y][x] = 2;
                combat_map->unused_walking_costs[y][x] = 4;
                combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
                break;
            case COMBAT_SQUARE_GROUND_2:
                combat_map->walking_costs[y][x] = 2;
                combat_map->flying_costs[y][x] = 2;
                combat_map->unused_walking_costs[y][x] = 2;
                combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
                break;
            case COMBAT_SQUARE_RIVER:
                combat_map->walking_costs[y][x] = 4;
                combat_map->flying_costs[y][x] = 2;
                combat_map->unused_walking_costs[y][x] = 4;
                combat_map->sailing_costs[y][x] = 2;
                break;
            case COMBAT_SQUARE_OCEAN:
                combat_map->walking_costs[y][x] = COST_IMPASSABLE;
                combat_map->flying_costs[y][x] = 2;
                combat_map->unused_walking_costs[y][x] = COST_IMPASSABLE;
                combat_map->sailing_costs[y][x] = 2;
                break;
            }
        }
    }

    for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
        for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
            square = combat_map->roads[y][x];
            /* a Floating Island's picture square, beside the island, gives no footing */
            if (square != 0 && square != (COMBAT_ROAD_FLOATING_ISLAND | COMBAT_ROAD_ISLAND_PICTURE)) {
                combat_map->walking_costs[y][x] = 1;
                combat_map->flying_costs[y][x] = 2;
                combat_map->unused_walking_costs[y][x] = 1;
                combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
            }
        }
    }

    for (y = 0; y < 11; y++) {
        for (x = 0; x < 11 - y; x++) {
            combat_map->walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->flying_costs[y][x] = COST_IMPASSABLE;
            combat_map->unused_walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
        }
    }
    for (y = 10; y < COMBAT_MAP_HEIGHT; y++) {
        for (x = 0; x < y - 9; x++) {
            combat_map->walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->flying_costs[y][x] = COST_IMPASSABLE;
            combat_map->unused_walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
        }
    }
    for (y = 0; y < 12; y++) {
        for (x = y + 10; x < COMBAT_MAP_WIDTH; x++) {
            combat_map->walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->flying_costs[y][x] = COST_IMPASSABLE;
            combat_map->unused_walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
        }
    }
    for (y = 10; y < COMBAT_MAP_HEIGHT; y++) {
        /* BUG: units can walk off the bottom of the visible battlefield. Starting at 32 - y leaves
           open the squares whose x + y is 31, which Draw_Combat_Map never draws, and 30, of which
           it shows only the top above the panel. Fixed in CP 1.60 (W559FIX). */
        for (x = 32 - y; x < COMBAT_MAP_WIDTH; x++) {
            combat_map->walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->flying_costs[y][x] = COST_IMPASSABLE;
            combat_map->unused_walking_costs[y][x] = COST_IMPASSABLE;
            combat_map->sailing_costs[y][x] = COST_IMPASSABLE;
        }
    }

    if (combat_map->structure != STRUCTURE_NONE && combat_map->structure != STRUCTURE_CITY) {
        combat_map->walking_costs[STRUCTURE_Y][STRUCTURE_X] = COST_IMPASSABLE;
        combat_map->flying_costs[STRUCTURE_Y][STRUCTURE_X] = COST_IMPASSABLE;
        combat_map->unused_walking_costs[STRUCTURE_Y][STRUCTURE_X] = COST_IMPASSABLE;
        combat_map->sailing_costs[STRUCTURE_Y][STRUCTURE_X] = COST_IMPASSABLE;
    }
}

/* Scatters num_patches patches of the given terrain over the combat map: each a random walk of
   base_steps + 1 to base_steps + step_range steps from a random square, kept on the grid. */
void far Scatter_Combat_Terrain(int terrain, int num_patches, int step_range, int base_steps)
{
    int patch;
    int start_x;
    int start_y;
    int walk_x;
    int walk_y;
    int dir;
    int unused;
    int num_steps;
    int step;
    register int x;
    int y;

    for (patch = 0; patch < num_patches; patch++) {
        start_x = Roll_Die(COMBAT_MAP_WIDTH) - 1;
        start_y = Roll_Die(COMBAT_MAP_HEIGHT) - 1;
        walk_x = direction_dx[Roll_Die(4) - 1] + start_x;
        walk_y = direction_dy[Roll_Die(4) - 1] + start_y;
        unused = -1;
        num_steps = Roll_Die(step_range) + base_steps;
        for (step = 0; step < num_steps; step++) {
            dir = Roll_Die(4) - 1;
            x = walk_x + direction_dx[dir];
            y = walk_y + direction_dy[dir];
            if (x >= COMBAT_MAP_WIDTH)
                x = COMBAT_MAP_WIDTH - 1;
            if (y >= COMBAT_MAP_HEIGHT)
                y = COMBAT_MAP_HEIGHT - 1;
            if (x < 0)
                x = 0;
            if (y < 0)
                y = 0;
            walk_x = x;
            walk_y = y;
            combat_map->terrain[y][x] = terrain;
        }
    }
}

/* Gives the screen position of a point of combat square (x, y): its top corner, moved (sub_x,
   sub_y) eighths of a square along its sides, so that (4, 4) is its center. The squares are
   32x16-pixel diamonds, square (0, 0) at the grid's top. */
void far Combat_Square_To_Screen(int x, int y, int sub_x, int sub_y, int *screen_x, int *screen_y)
{
    register int sx;
    int sy;

    sx = (x - y) * 16 + 158;
    sy = (x + y) * 8 - 80;
    sx += (sub_x - sub_y) * 2;
    sy += sub_x + sub_y;
    *screen_x = sx;
    *screen_y = sy;
}

/* Earth to Mud: turns the squares of COMBAT_SQUARE_OPEN and COMBAT_SQUARE_GROUND_2 in the 5x5 around combat
   square (x, y) to mud, which costs 12 to cross by any movement but flying. */
void far Apply_Earth_To_Mud(int x, int y)
{
    register int dx;
    int dy;

    /* BUG: Earth to Mud near the grid's edge spreads past it. Within two squares of the west or
       east edge the mud runs on into the row before or after, on the grid's far side, where most
       squares are off the battlefield and become passable; past the north or south edge it
       changes the combat map's other grids and tables, such as the roads, the flying costs of
       off-map squares, and the positions of the decorations and a city's houses, which are then
       drawn elsewhere. Nothing keeps the 5x5 on the grid, and the spell may be aimed at any
       square on the screen. Fixed in CP 1.60 (W656FIX). */
    for (dy = -2; dy < 3; dy++) {
        for (dx = -2; dx < 3; dx++) {
            if (combat_map->terrain[y + dy][x + dx] == COMBAT_SQUARE_OPEN ||
                combat_map->terrain[y + dy][x + dx] == COMBAT_SQUARE_GROUND_2) {
                combat_map->mud[y + dy][x + dx] = 1;
                combat_map->walking_costs[y + dy][x + dx] = 12;
                combat_map->unused_walking_costs[y + dy][x + dx] = 12;
                combat_map->sailing_costs[y + dy][x + dx] = 12;
            }
        }
    }
}

/* Gives the x of the combat square at screen position (screen_x, screen_y). */
int far Screen_To_Combat_Square_X(int screen_x, int screen_y)
{
    int x;

    x = ((screen_x - 158) / 2 + screen_y + 80) / 16;
    return x;
}

/* Gives the y of the combat square at screen position (screen_x, screen_y). */
int far Screen_To_Combat_Square_Y(int screen_x, int screen_y)
{
    int y;

    y = (screen_y + 80 - (screen_x - 158) / 2) / 16;
    return y;
}

/* Gives the x of the combat square at screen position (screen_x, screen_y) and, in *sub_x,
   how many sixteenths of the square along x the position lies into it. */
void far Screen_To_Combat_X_And_Offset(int screen_x, int screen_y, int *x, int *sub_x)
{
    int sixteenths;

    sixteenths = (screen_x - 158) / 2 + screen_y + 80;
    *x = sixteenths / 16;
    *sub_x = sixteenths % 16;
}

/* Gives the y of the combat square at screen position (screen_x, screen_y) and, in *sub_y,
   how many sixteenths of the square along y the position lies into it. */
void far Screen_To_Combat_Y_And_Offset(int screen_x, int screen_y, int *y, int *sub_y)
{
    int sixteenths;

    sixteenths = screen_y + 80 - (screen_x - 158) / 2;
    *y = sixteenths / 16;
    *sub_y = sixteenths % 16;
}

/* Loads the world data space (cities, map squares) back from COMBAT.TMP, where Save_World_Data_Space
   saved it before a screen that loaded its pictures there. */
void far Load_World_Data_Space(void)
{
    int rest_paragraphs;
    register int first_paragraphs;
    int handle;

    /* In two parts, as a byte count must fit a signed int: at most 0x7FF paragraphs, then the rest */
    first_paragraphs = world_data_space_size;
    if (first_paragraphs > 0x800) {
        first_paragraphs = 0x7FF;
        rest_paragraphs = world_data_space_size - 0x7FF;
    } else
        rest_paragraphs = 0;
    handle = DOS_Open_File("COMBAT.TMP", "rb");
    DOS_Read_File(0, world_data_space, first_paragraphs << 4, 1, handle);
    DOS_Read_File(first_paragraphs << 4, world_data_space, rest_paragraphs << 4, 1, handle);
    DOS_Close_File(handle);
}

/* Saves the world data space (cities, map squares) to COMBAT.TMP, so that diplomacy, combat,
   the Spell of Mastery or a victory scene can load pictures and music there;
   Load_World_Data_Space loads it back. */
void far Save_World_Data_Space(void)
{
    int rest_paragraphs;
    register int first_paragraphs;
    int handle;

    /* In two parts, as a byte count must fit a signed int: at most 0x7FF paragraphs, then the rest */
    first_paragraphs = world_data_space_size;
    if (first_paragraphs > 0x800) {
        first_paragraphs = 0x7FF;
        rest_paragraphs = world_data_space_size - 0x7FF;
    } else
        rest_paragraphs = 0;
    handle = DOS_Open_File("COMBAT.TMP", "wb");
    DOS_Write_File(0, world_data_space, first_paragraphs << 4, 1, handle);
    DOS_Write_File(first_paragraphs << 4, world_data_space, rest_paragraphs << 4, 1, handle);
    DOS_Close_File(handle);
}
