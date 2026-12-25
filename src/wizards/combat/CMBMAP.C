/*
 * The picture of the battlefield: the draw list of terrain, structures, walls, units, vortexes, spells
 * and missiles, sorted by depth and drawn over the ground.
 */
#include "GLOBALS.H"
int tilexxx_emm_handle;
int figurex_emm_handle;
char unused_CF9E[2];
int combat_enchanted_road; /* 1 if the battle's square has an enchanted road: road_pictures 14-27 */
int wall_rise_pictures[13]; /* WALLRISE frames by wall section; the 14th of Wall of Fire's or Darkness's
                               falls in hit_pictures[0] */
int hit_pictures[7]; /* [hit_severity] 1-5, CMBTCITY 24-28 */
int combat_spell_pictures[NUM_SPELL_PICTURES]; /* CHRIVER 16-23, by SPELL_PICTURE_ constant */
int terrain_feature_pictures[5]; /* terrain file entries 53-57 */
int terrain_decoration_pictures[5]; /* [decoration_kinds], terrain file entries 48-52 */
int arcanus_river_pictures[12]; /* [tile - COMBAT_TILE_RIVER] */
int myrror_river_pictures[12]; /* [tile - COMBAT_TILE_RIVER] */
int road_pictures[28]; /* [enchanted * 14 + (COMBAT_ROAD_FIRST_STYLE clear) * 7 + piece], pieces
                          COMBAT_ROAD_WEST_EAST to _SOUTH_WEST */
int arcanus_ocean_pictures[4]; /* [tile - COMBAT_TILE_OCEAN] */
int myrror_ocean_pictures[4]; /* [tile - COMBAT_TILE_OCEAN] */
int flying_fortress_pictures[4]; /* [0] the cloud under a Flying Fortress city; also drawn for the
                                    COMBAT_TILE_CLOUD tiles */
int floating_island_picture;
int mud_picture;
int combat_sorcery_node_picture;
int combat_nature_node_picture;
int combat_chaos_node_pictures[9]; /* 8 frames, then the still picture */
int combat_wall_of_darkness_pictures[NUM_WALL_SECTIONS]; /* by wall section */
int combat_wall_of_fire_pictures[NUM_WALL_SECTIONS]; /* by wall section */
int combat_city_walls_pictures[3][12]; /* [city_walls_style][wall section]; frame 0 standing, 1 broken */
int combat_outpost_ground_picture;
int combat_city_ground_picture;
int combat_abandoned_keep_picture;
int combat_fallen_temple_picture;
int combat_ancient_temple_picture;
int combat_ruins_picture;
int combat_tower_picture;
int combat_cave_picture;
int combat_outpost_picture;
int combat_fortress_picture;
int combat_house_pictures[15]; /* [house set * 5 + 0..4]; sets 0 normal houses, 1 mud huts, 2 tree houses */
int tile_spell_animation;
int vortex_picture;
int *combat_path_y; /* square y of each step */
int *combat_path_x; /* square x of each step */
int combat_path_length; /* steps, 0 if no path */
int *combat_path_from_cells; /* [y * 21 + x] cell the cheapest path comes from; after Mark_Combat_Reach 1 in
                                reach, else 0 */
unsigned char *combat_path_costs; /* [y * 21 + x] cheapest path cost so far, 0xFF unreached */
unsigned char *combat_move_costs; /* [y * 21 + x] move cost of each square for the moving unit, 0xFF blocked */
int tile_spell_y;
int tile_spell_x;
struct Combat_Vortex far *vortexes;
int num_vortexes;
struct Combat_Missile far *combat_missiles;
int num_combat_missiles;
struct Combat_Draw_Entry far *combat_draw_entries;
int num_combat_draw_entries;
int figure_hit_frames[20]; /* [figure], +10 for side 1; hit_frame + 2 of each figure, up to 5 */
int active_tile_cursor_picture;
int mouse_tile_cursor_picture;
int missile_pictures[NUM_MISSILE_PICTURES][NUM_FACINGS]; /* [combat_missiles picture][facing], CMBMAGIC 0-119 */
int unused_damage_picture; /* CMBTCITY 119, loaded with the combat map's pictures; nothing draws it */
int wall_rise_kind; /* WALL_RISE_ constants */
unsigned char combat_draw_order[256]; /* combat_draw_entries indexes in sort_key order */
int city_walls_style = 0; /* CITYWALL set of 12: 1 on Myrror, 0 on Arcanus deserts and mountains */
int wall_frame_toggle = 0; /* 0 or 1, flipped each frame; wall_frame steps when 0 */
int unused_7072 = 1;
int wall_frame = 0; /* 0-3 */
int road_frame = 0; /* 0-4 */
int water_frame = 0; /* 0-4 */
int mud_frame = 0; /* 0-4 */
int unused_707C = 0;
int node_frame = 0; /* 0-7 */
int tile_cursor_frame = 0; /* 0-2 */
int unused_move_frame = 0;
int unused_missile_frame = 0;
int missile_frame = 0; /* 0-2 in flight, 4 on arrival */
int vortex_frame = 0; /* 0-5 */
int tile_spell_frame = 0;
int unused_708C = 0;
int tile_spell_animating = 0; /* 1 while tile_spell_animation plays at tile_spell_x, tile_spell_y */
int combat_spell_frame = 0; /* counts frames, back to 0 past 30000 */
int walk_frame_falling = 0; /* 0 while walk_frame counts up, 1 while it counts down */
int walk_frame = 0; /* 0-2, up and down */
int animated_unit_frame = 0; /* 0-2 */
int attacker_melee_frame = 1; /* 1 or 3, flipped each frame */
int defender_melee_frame = 3; /* 1 or 3, opposite attacker_melee_frame */
int skip_combat_map_build = 0; /* nonzero: Set_Up_Combat_Map skips building the combat map with Build_Combat_Map.
                                  Changed in CP 1.60 (W616FIX): it is set while a group moves along
                                  its path, for Scroll_And_Draw_Map_View, and no longer makes
                                  Set_Up_Combat_Map skip building the combat map. */

/* Allocates a battle's combat buffers and sets up the combat map for the overland square (x, y,
   plane); nothing in the game calls it. */
void far Unused_Allocate_Combat_Map(int x, int y, int plane)
{
    Allocate_Combat_Buffers();
    Set_Up_Combat_Map(x, y, plane);
}

/*
 * Draws the combat map over the background kept on page 2: readies each battle unit's figure
 * picture, draws the animated terrain square by square (mud, rivers, ocean, nodes, roads, Floating
 * Island, city ground, a spell's square animation), the mouse and active unit's square cursors,
 * steps the animation frames, and draws the combat draw list over it.
 * Changed in CP 1.60 (W457FEAT): after the terrain it draws each side's Floating Island under its
 * units, a block of squares that walking units can cross and ships cannot.
 * Changed in CP 1.60 (W541FIX): an outpost is drawn on a city's ground, or on Flying Fortress's
 * cloud, as a city is.
 * Changed in CP 1.60 (W690FIX): a road square with both straight pieces is drawn with its style's
 * seventh, crossroads picture, not the two pieces overlaid.
 */
void far Draw_Combat_Map(void)
{
    int screen_col;
    int first_x;    /* the square at the left of the screen row */
    int first_y;
    int x;
    int y;
    int square_x;
    int square_y;
    int road_set;   /* 14 for enchanted roads, else 0 */
    int road_style; /* 0 where COMBAT_ROAD_FIRST_STYLE is set, else 7 */
    unsigned char roads;
    register int screen_row;
    int tile;

    Restore_Back_Page_From_Page_2();
    Draw_Battle_Unit_Figure_Bitmaps();
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, SCREEN_WIDTH - 1, 163);
    /* 22 screen rows of 11 squares, half a square apart; along a row square_x rises and square_y falls */
    for (screen_row = 0; screen_row < COMBAT_SCREEN_ROWS; screen_row++) {
        first_x = screen_row / 2;
        first_y = (screen_row + 1) / 2 + 9;
        for (screen_col = 0; screen_col < COMBAT_SCREEN_COLUMNS; screen_col++) {
            square_x = first_x + screen_col;
            square_y = first_y - screen_col;
            x = screen_col * 32 - (screen_row & 1) * 16;
            y = screen_row * 8 - 8;
            if (square_x >= 0 && square_x < COMBAT_MAP_WIDTH && square_y >= 0 && square_y < COMBAT_MAP_HEIGHT) {
                /* BUG: Earth to Mud over square (6, 11) takes away a sorcery or chaos node's
                   picture or an outpost's ground, over (8, 13) a city's ground or Flying Fortress's
                   cloud, and on mud Cracks Call's and an appearing unit's animations are not drawn.
                   A square whose combat_map->mud is set gets mud_picture alone: the nodes, roads,
                   ground and tile_spell_animation are drawn only in the else branch. */
                if (combat_map->mud[square_y][square_x] != 0) {
                    Set_Picture_Frame(mud_picture, (square_x + square_y + mud_frame) % 8);
                    Draw_Clipped_Picture(x, y, mud_picture);
                } else {
                    tile = combat_map->tiles[square_y][square_x];
                    if (tile >= COMBAT_TILE_RIVER) {
                        if (combat_map->plane == PLANE_ARCANUS) {
                            Set_Picture_Frame(arcanus_river_pictures[tile - COMBAT_TILE_RIVER], water_frame);
                            Draw_Clipped_Picture(x, y, arcanus_river_pictures[tile - COMBAT_TILE_RIVER]);
                        } else {
                            Set_Picture_Frame(myrror_river_pictures[tile - COMBAT_TILE_RIVER], water_frame);
                            Draw_Clipped_Picture(x, y, myrror_river_pictures[tile - COMBAT_TILE_RIVER]);
                        }
                    } else if (tile >= COMBAT_TILE_OCEAN && tile < COMBAT_TILE_CLOUD) {
                        if (combat_map->plane == PLANE_ARCANUS) {
                            Set_Picture_Frame(arcanus_ocean_pictures[tile - COMBAT_TILE_OCEAN], water_frame);
                            Draw_Clipped_Picture(x, y, arcanus_ocean_pictures[tile - COMBAT_TILE_OCEAN]);
                        } else {
                            Set_Picture_Frame(myrror_ocean_pictures[tile - COMBAT_TILE_OCEAN], water_frame);
                            Draw_Clipped_Picture(x, y, myrror_ocean_pictures[tile - COMBAT_TILE_OCEAN]);
                        }
                    } else if (tile >= COMBAT_TILE_CLOUD && tile < COMBAT_TILE_RIVER) {
                        Set_Picture_Frame(flying_fortress_pictures[tile - COMBAT_TILE_CLOUD], water_frame);
                        Draw_Clipped_Picture(x, y, flying_fortress_pictures[tile - COMBAT_TILE_CLOUD]);
                    }
                    /* BUG: on a sorcery or chaos node, a road, Cracks Call's or an appearing unit's
                       animation on square (6, 11) is drawn 14 pixels too far right.
                       Combat_Square_To_Screen gives the square's x as 78, 14 more than this loop's
                       64, and adding back the 46 or 10 leaves x there. */
                    if (combat_map->structure == STRUCTURE_SORCERY_NODE && square_x == STRUCTURE_X &&
                        square_y == STRUCTURE_Y) {
                        Combat_Square_To_Screen(STRUCTURE_X, STRUCTURE_Y, 0, 0, &x, &y);
                        x -= 46;
                        y -= 15;
                        Set_Picture_Frame(combat_sorcery_node_picture, node_frame);
                        Draw_Clipped_Picture(x, y, combat_sorcery_node_picture);
                        x += 46;
                        y += 15;
                    }
                    if (combat_map->structure == STRUCTURE_CHAOS_NODE && square_x == STRUCTURE_X &&
                        square_y == STRUCTURE_Y) {
                        Combat_Square_To_Screen(STRUCTURE_X, STRUCTURE_Y, 0, 0, &x, &y);
                        x -= 10;
                        y -= 2;
                        Draw_Picture(x, y, combat_chaos_node_pictures[node_frame % 8]);
                        x += 10;
                        y += 2;
                    }
                    roads = combat_map->roads[square_y][square_x];
                    if (roads != 0) {
                        if ((roads & COMBAT_ROAD_FLOATING_ISLAND) && (roads & COMBAT_ROAD_ISLAND_PICTURE)) {
                            Set_Picture_Frame(floating_island_picture, road_frame);
                            Draw_Clipped_Picture(x - 32, y - 48, floating_island_picture);
                        } else {
                            if (combat_enchanted_road == 1) {
                                road_set = 14;
                            } else {
                                road_set = 0;
                            }
                            if (roads & COMBAT_ROAD_FIRST_STYLE) {
                                road_style = 0;
                            } else {
                                road_style = 7;
                            }
                            if (roads & COMBAT_ROAD_WEST_EAST) {
                                Set_Picture_Frame(road_pictures[road_set + road_style], road_frame);
                                Draw_Clipped_Picture(x, y, road_pictures[road_set + road_style]);
                            }
                            if (roads & COMBAT_ROAD_NORTH_SOUTH) {
                                Set_Picture_Frame(road_pictures[road_set + road_style + 1], road_frame);
                                Draw_Clipped_Picture(x, y, road_pictures[road_set + road_style + 1]);
                            }
                            if (roads & COMBAT_ROAD_NORTH_WEST) {
                                Set_Picture_Frame(road_pictures[road_set + road_style + 2], road_frame);
                                Draw_Clipped_Picture(x, y, road_pictures[road_set + road_style + 2]);
                            }
                            if (roads & COMBAT_ROAD_NORTH_EAST) {
                                Set_Picture_Frame(road_pictures[road_set + road_style + 3], road_frame);
                                Draw_Clipped_Picture(x, y, road_pictures[road_set + road_style + 3]);
                            }
                            if (roads & COMBAT_ROAD_SOUTH_EAST) {
                                Set_Picture_Frame(road_pictures[road_set + road_style + 4], road_frame);
                                Draw_Clipped_Picture(x, y, road_pictures[road_set + road_style + 4]);
                            }
                            if (roads & COMBAT_ROAD_SOUTH_WEST) {
                                Set_Picture_Frame(road_pictures[road_set + road_style + 5], road_frame);
                                Draw_Clipped_Picture(x, y, road_pictures[road_set + road_style + 5]);
                            }
                        }
                    }
                    if (combat_map->structure == STRUCTURE_OUTPOST && square_x == STRUCTURE_X &&
                        square_y == STRUCTURE_Y) {
                        Draw_Clipped_Picture(x, y, combat_outpost_ground_picture);
                    }
                    /* BUG: an outpost under Flying Fortress is drawn without its cloud, though the
                       spell still keeps walking units out of its squares. Set_Up_Combat_Map copies
                       city_enchantments for an outpost too, and Block_Moves_Through_City_Walls
                       acts on city_enchantments[CITY_SPELL_FLYING_FORTRESS], but this test leaves out
                       STRUCTURE_OUTPOST. Fixed in CP 1.60 (W541FIX). */
                    if ((combat_map->structure == STRUCTURE_CITY ||
                        combat_map->structure == STRUCTURE_FORTRESS_CITY) && square_x == CITY_MAX_X &&
                        square_y == CITY_MAX_Y) {
                        /* Flying Fortress: the city stands on a cloud */
                        if (combat_map->city_enchantments[CITY_SPELL_FLYING_FORTRESS] != 0) {
                            Draw_Clipped_Picture(x - 48, y - 48, flying_fortress_pictures[0]);
                        } else {
                            Draw_Clipped_Picture(x - 48, y - 48, combat_city_ground_picture);
                        }
                    }
                    if (tile_spell_animating == 1 && tile_spell_x == square_x && tile_spell_y == square_y) {
                        Set_Picture_Frame(tile_spell_animation, tile_spell_frame);
                        Draw_Clipped_Picture(x, y - 18, tile_spell_animation);
                    }
                }
            }
        }
    }
    for (screen_row = 0; screen_row < COMBAT_SCREEN_ROWS; screen_row++) {
        first_x = screen_row / 2;
        first_y = (screen_row + 1) / 2 + 9;
        for (screen_col = 0; screen_col < COMBAT_SCREEN_COLUMNS; screen_col++) {
            square_x = first_x + screen_col;
            square_y = first_y - screen_col;
            x = screen_col * 32 - (screen_row & 1) * 16;
            y = screen_row * 8 - 8;
            if (mouse_tile_shown == 1 && square_x == mouse_tile_x && square_y == mouse_tile_y) {
                Set_Picture_Frame(mouse_tile_cursor_picture, tile_cursor_frame);
                Draw_Clipped_Picture(x, y, mouse_tile_cursor_picture);
            }
            if (active_tile_shown == 1 && square_x == active_tile_x && square_y == active_tile_y) {
                Set_Picture_Frame(active_tile_cursor_picture, tile_cursor_frame);
                Draw_Clipped_Picture(x, y, active_tile_cursor_picture);
            }
        }
    }
    road_frame = (road_frame + 1) % 5;
    water_frame = (water_frame + 1) % 5;
    node_frame = (node_frame + 1) % 8;
    if (wall_frame_toggle == 0) {
        wall_frame = (wall_frame + 1) % 4;
    }
    wall_frame_toggle = 1 - wall_frame_toggle;
    combat_spell_frame++;
    if (combat_spell_frame > 30000) {
        combat_spell_frame = 0;
    }
    if (walk_frame_falling == 0) {
        walk_frame++;
        if (walk_frame == 3) {
            walk_frame_falling = 1;
            walk_frame = 1;
        }
    } else {
        walk_frame--;
        if (walk_frame == -1) {
            walk_frame_falling = 0;
            walk_frame = 1;
        }
    }
    animated_unit_frame = (animated_unit_frame + 1) % 3;
    if (attacker_melee_frame == 1) {
        attacker_melee_frame = 3;
    } else {
        attacker_melee_frame = 1;
    }
    if (defender_melee_frame == 1) {
        defender_melee_frame = 3;
    } else {
        defender_melee_frame = 1;
    }
    Draw_Combat_Draw_List();
    Reset_Window();
}

/* Draws the combat draw list in its sorted order: unit figures with their hit animation, still
   pictures and the terrain decorations and features (from the TILEXXX EMM pages), then missiles and
   spell effects on top. */
void far Draw_Combat_Draw_List(void)
{
    int hit_dy;
    int hit_dx;
    int pointer_x;
    int pointer_y;
    int pointer_sub_x;
    int pointer_sub_y;
    register int entry;
    int i;

    for (i = 0; i < num_combat_draw_entries; i++) {
        entry = combat_draw_order[i];
        if (combat_draw_entries[entry].kind == DRAW_FIGURE) {
            if (combat_draw_entries[entry].hit_severity != 0) {
                if (combat_draw_entries[entry].hit_frame != 3) {
                    Draw_Bitmap_Clipped(combat_draw_entries[entry].x - combat_draw_entries[entry].anchor_x,
                                        combat_draw_entries[entry].y - combat_draw_entries[entry].anchor_y,
                                        figure_pictures[combat_draw_entries[entry].picture]);
                    if (combat_draw_entries[entry].hit_frame >= 0) {
                        Set_Picture_Frame(hit_pictures[combat_draw_entries[entry].hit_severity],
                                          combat_draw_entries[entry].hit_frame);
                        hit_dy = 11;
                        hit_dx = 3;
                        Draw_Clipped_Picture(combat_draw_entries[entry].x - hit_dx,
                            combat_draw_entries[entry].y - hit_dy,
                            hit_pictures[combat_draw_entries[entry].hit_severity]);
                    }
                }
            } else {
                Draw_Bitmap_Clipped(combat_draw_entries[entry].x - combat_draw_entries[entry].anchor_x,
                                    combat_draw_entries[entry].y - combat_draw_entries[entry].anchor_y,
                                    figure_pictures[combat_draw_entries[entry].picture]);
            }
        } else if (combat_draw_entries[entry].kind == DRAW_STILL) {
            Set_Picture_Frame(combat_draw_entries[entry].picture, combat_draw_entries[entry].frame);
            Draw_Clipped_Picture(combat_draw_entries[entry].x - combat_draw_entries[entry].anchor_x,
                                 combat_draw_entries[entry].y - combat_draw_entries[entry].anchor_y,
                                 combat_draw_entries[entry].picture);
        } else if (combat_draw_entries[entry].kind == DRAW_RECOLORED) {
            Reset_Combat_Tile_EMM_Space();
            Draw_Clipped_Picture(combat_draw_entries[entry].x - combat_draw_entries[entry].anchor_x,
                                 combat_draw_entries[entry].y - combat_draw_entries[entry].anchor_y,
                                 combat_draw_entries[entry].picture);
        }
    }
    for (i = 0; i < num_combat_draw_entries; i++) {
        entry = combat_draw_order[i];
        if (combat_draw_entries[entry].kind == DRAW_MISSILE) {
            Set_Picture_Frame(combat_draw_entries[entry].picture, missile_frame);
            Draw_Clipped_Picture(combat_draw_entries[entry].x - combat_draw_entries[entry].anchor_x,
                                 combat_draw_entries[entry].y - combat_draw_entries[entry].anchor_y,
                                 combat_draw_entries[entry].picture);
        } else if (combat_draw_entries[entry].kind == DRAW_SPELL) {
            Set_Picture_Frame(combat_draw_entries[entry].picture, (combat_spell_frame + i) % 8);
            Draw_Clipped_Picture(combat_draw_entries[entry].x - combat_draw_entries[entry].anchor_x,
                                 combat_draw_entries[entry].y - combat_draw_entries[entry].anchor_y,
                                 combat_draw_entries[entry].picture);
        }
    }
    /* the mouse pointer's square, worked out and not used */
    Screen_To_Combat_X_And_Offset(Get_Pointer_X(), Get_Pointer_Y(), &pointer_x, &pointer_sub_x);
    Screen_To_Combat_Y_And_Offset(Get_Pointer_X(), Get_Pointer_Y(), &pointer_y, &pointer_sub_y);
}

/* Gives every figure's hit animation a random start, 0-3 in figure_hit_frames; nothing calls it,
   Start_Battle_Unit_Hit_Animation does the same itself. */
void far Unused_Random_Figure_Hit_Frames(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        figure_hit_frames[i] = Roll_Die(4) - 1;
    }
}

/* Adds the combat map's terrain decorations to the combat draw list. */
void far Add_Combat_Decorations(void)
{
    int i;

    for (i = 0; i < combat_map->num_decorations; i++) {
        Add_Combat_Draw_Entry(combat_map->decoration_x[i], combat_map->decoration_y[i],
            terrain_decoration_pictures[combat_map->decoration_kinds[i]], 8, 13, 0, DRAW_RECOLORED, 0, 0, 0, 0, 0,
            0);
    }
}

/* Adds the combat map's terrain features to the combat draw list.
   Changed in CP 1.60 (W732FIX): a terrain feature is drawn 2 pixels lower. */
void far Add_Combat_Terrain_Features(void)
{
    int i;

    /* BUG: a battlefield shows as many terrain features as it has decorations: those past
       num_features at stale places left in screen_space, and those past num_decorations not at
       all, though they still make walking over their squares dearer. The loop counts by
       num_decorations, not num_features, and picks each picture by decoration_kinds, not
       feature_pictures. Fixed in CP 1.60 (W686FIX). */
    for (i = 0; i < combat_map->num_decorations; i++) {
        Add_Combat_Draw_Entry(combat_map->feature_x[i], combat_map->feature_y[i],
            terrain_feature_pictures[combat_map->decoration_kinds[i]], 6, 12, 0, DRAW_RECOLORED, 0, 0, 0, 0, 0, 0);
    }
}

/* Adds the combat map's structures to the combat draw list: the outpost, fortress, lair or nature
   node picture at its center, a city's houses, then the far and the near sections of the City Walls,
   Wall of Darkness and Wall of Fire that stand. */
void far Add_Combat_Structures(void)
{
    int x;
    int y;
    register int picture;
    int i;

    if (combat_map->structure != STRUCTURE_NONE) {
        Combat_Square_To_Screen(STRUCTURE_X, STRUCTURE_Y, 0, 0, &x, &y);
        switch (combat_map->structure) {
        case STRUCTURE_OUTPOST:
            picture = combat_outpost_picture;
            break;
        case STRUCTURE_CITY:
            picture = 0;
            break;
        case STRUCTURE_FORTRESS_CITY:
            picture = combat_fortress_picture;
            break;
        case STRUCTURE_RUINS:
            picture = combat_ruins_picture;
            break;
        case STRUCTURE_TOWER:
            picture = combat_tower_picture;
            break;
        case STRUCTURE_CAVE:
            picture = combat_cave_picture;
            break;
        case STRUCTURE_ANCIENT_TEMPLE:
            picture = combat_ancient_temple_picture;
            break;
        case STRUCTURE_ABANDONED_KEEP:
            picture = combat_abandoned_keep_picture;
            break;
        case STRUCTURE_SORCERY_NODE:     /* the sorcery and chaos nodes are drawn with the terrain */
            picture = 0;
            break;
        case STRUCTURE_CHAOS_NODE:
            picture = 0;
            break;
        case STRUCTURE_NATURE_NODE:
            picture = combat_nature_node_picture;
            break;
        case STRUCTURE_FALLEN_TEMPLE:
            picture = combat_fallen_temple_picture;
            break;
        }
        if (picture != 0) {
            if (combat_map->structure == STRUCTURE_NATURE_NODE) {
                Add_Combat_Draw_Entry(x, y, picture, 16, 15, 0, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            } else {
                Add_Combat_Draw_Entry(x, y, picture, 15, Get_Bitmap_Height(picture) - 21, 0, DRAW_STILL, 0,
                    0, 0, 0, 0, 0);
            }
        }
    }
    if (combat_map->structure == STRUCTURE_CITY || combat_map->structure == STRUCTURE_FORTRESS_CITY) {
        for (i = 0; i < combat_map->num_houses; i++) {
            Combat_Square_To_Screen(combat_map->house_x[i], combat_map->house_y[i], 0, 0, &x, &y);
            y += 2;
            Add_Combat_Draw_Entry(x, y, combat_map->house_pictures[i],
                Get_Bitmap_Width(combat_map->house_pictures[i]) / 2,
                Get_Bitmap_Height(combat_map->house_pictures[i]) - 14, 0, DRAW_STILL, 0, 0, 0, 0, 0, 0);
        }
    }
    if (combat_map->city_walls == 1) {
        Add_Combat_City_Walls(0);
    }
    if (combat_map->wall_of_darkness == 1) {
        Add_Combat_Wall_Of_Darkness(0);
    }
    if (combat_map->wall_of_fire == 1) {
        Add_Combat_Wall_Of_Fire(0);
    }
    if (combat_map->wall_of_fire == 1) {
        Add_Combat_Wall_Of_Fire(1);
    }
    if (combat_map->wall_of_darkness == 1) {
        Add_Combat_Wall_Of_Darkness(1);
    }
    if (combat_map->city_walls == 1) {
        Add_Combat_City_Walls(1);
    }
}

/* Adds the city walls to the combat draw list, rising while Wall of Stone's animation plays, else
   each section standing or broken: near_side 0 the far sections 0-6, 1 the near sections 7-11. */
void far Add_Combat_City_Walls(int near_side)
{
    int x;
    int y;
    int section;

    /* section 0, the corner square (5, 10) */
    for (section = 0; section < 1 && near_side == 0; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, section + CITY_MIN_Y, 0, 0, &x, &y);
        y++;
        x++;
        if (wall_rise_kind == WALL_RISE_CITY_WALLS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 15, 18, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[section][0] == WALL_SECTION_STANDING) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section],
                    Get_Bitmap_Width(combat_city_walls_pictures[city_walls_style][section]) / 2, 18, 0, DRAW_STILL,
                    0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[section][0] == WALL_SECTION_BROKEN) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section],
                    Get_Bitmap_Width(combat_city_walls_pictures[city_walls_style][section]) / 2, 18, 1, DRAW_STILL,
                    0, 0, 0, 0, 0, 0);
            }
        }
    }
    /* sections 1-3, squares (5, 11) to (5, 13) */
    for (section = 1; section < 4 && near_side == 0; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, section + CITY_MIN_Y, 0, 0, &x, &y);
        x++;
        if (section > 0) {    /* always so here; the compiled code tests it */
            y++;
        }
        if (wall_rise_kind == WALL_RISE_CITY_WALLS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 17, 17, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[section][0] == WALL_SECTION_STANDING) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 17, 17,
                    0, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[section][0] == WALL_SECTION_BROKEN) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 17, 17,
                    1, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    /* sections 4-6, squares (6, 10) to (8, 10) */
    for (section = 4; section < 7 && near_side == 0; section++) {
        Combat_Square_To_Screen(section + 2, CITY_MIN_Y, 0, 0, &x, &y);
        x++;
        if (wall_rise_kind == WALL_RISE_CITY_WALLS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 17, 17, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[0][section - 3] == WALL_SECTION_STANDING) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 17, 17,
                    0, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[0][section - 3] == WALL_SECTION_BROKEN) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 17, 17,
                    1, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    /* sections 7-9, squares (6, 13) to (8, 13) */
    for (section = 7; section < 10 && near_side == 1; section++) {
        Combat_Square_To_Screen(section - 1, CITY_MAX_Y, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_CITY_WALLS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 30, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[CITY_SQUARES - 1][section - 6] == WALL_SECTION_STANDING) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 16, 30,
                    0, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[CITY_SQUARES - 1][section - 6] == WALL_SECTION_BROKEN) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 16, 30,
                    1, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    /* sections 10-11, squares (8, 11) and (8, 12) */
    for (section = 10; section < 12 && near_side == 1; section++) {
        Combat_Square_To_Screen(CITY_MAX_X, section + 1, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_CITY_WALLS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 30, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[section - 9][CITY_SQUARES - 1] == WALL_SECTION_STANDING) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 16, 30,
                    0, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[section - 9][CITY_SQUARES - 1] == WALL_SECTION_BROKEN) {
                Add_Combat_Draw_Entry(x, y, combat_city_walls_pictures[city_walls_style][section], 16, 30,
                    1, DRAW_STILL, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}

/* Adds the Wall of Darkness to the combat draw list, rising while its animation plays: near_side 0
   the far sections 0-6, 1 the near sections 7-13. */
void far Add_Combat_Wall_Of_Darkness(int near_side)
{
    int x;
    int y;
    int section;

    /* sections 0-11 lie on the squares of Add_Combat_City_Walls's; 12 and 13 on the corner squares (5, 13)
       and (8, 10) */
    for (section = 0; section < 1 && near_side == 0; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, section + CITY_MIN_Y, 0, 0, &x, &y);
        y++;
        x++;
        if (wall_rise_kind == WALL_RISE_DARKNESS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 15, 19, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_darkness_pictures[section],
                Get_Bitmap_Width(combat_wall_of_darkness_pictures[section]) / 2, 19, wall_frame, DRAW_STILL, 0, 0, 0,
                0, 0, 0);
        }
    }
    for (section = 1; section < 4 && near_side == 0; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, section + CITY_MIN_Y, 0, 0, &x, &y);
        x++;
        if (section > 0) {    /* always so here; the compiled code tests it */
            y++;
        }
        if (wall_rise_kind == WALL_RISE_DARKNESS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 17, 18, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_darkness_pictures[section], 17, 18, wall_frame, DRAW_STILL, 0,
                0, 0, 0, 0, 0);
        }
    }
    for (section = 4; section < 7 && near_side == 0; section++) {
        Combat_Square_To_Screen(section + 2, CITY_MIN_Y, 0, 0, &x, &y);
        x++;
        if (wall_rise_kind == WALL_RISE_DARKNESS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 17, 17, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_darkness_pictures[section], 17, 17, wall_frame, DRAW_STILL, 0,
                0, 0, 0, 0, 0);
        }
    }
    for (section = 7; section < 10 && near_side == 1; section++) {
        Combat_Square_To_Screen(section - 1, CITY_MAX_Y, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_DARKNESS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 29, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_darkness_pictures[section], 16, 29, wall_frame, DRAW_STILL, 0,
                0, 0, 0, 0, 0);
        }
    }
    for (section = 10; section < 12 && near_side == 1; section++) {
        Combat_Square_To_Screen(CITY_MAX_X, section + 1, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_DARKNESS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 29, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_darkness_pictures[section], 16, 29, wall_frame, DRAW_STILL, 0,
                0, 0, 0, 0, 0);
        }
    }
    for (section = 12; section < 13 && near_side == 1; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, CITY_MAX_Y, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_DARKNESS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 30, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_darkness_pictures[section], 16, 30, wall_frame, DRAW_STILL, 0,
                0, 0, 0, 0, 0);
        }
    }
    /* section 13's rising frame, past wall_rise_pictures' end, is hit_pictures[0], where
       Load_Wall_Rise_Pictures put it */
    for (section = 13; section < 14 && near_side == 1; section++) {
        Combat_Square_To_Screen(CITY_MAX_X, CITY_MIN_Y, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_DARKNESS && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 30, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_darkness_pictures[section], 16, 30, wall_frame, DRAW_STILL, 0,
                0, 0, 0, 0, 0);
        }
    }
}

/* Adds the Wall of Fire to the combat draw list, rising while its animation plays: near_side 0
   the far sections 0-6, 1 the near sections 7-13. */
void far Add_Combat_Wall_Of_Fire(int near_side)
{
    int x;
    int y;
    int section;

    /* the sections lie as in Add_Combat_Wall_Of_Darkness */
    for (section = 0; section < 1 && near_side == 0; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, section + CITY_MIN_Y, 0, 0, &x, &y);
        y++;
        x++;
        if (wall_rise_kind == WALL_RISE_FIRE && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 15, 19, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_fire_pictures[section],
                Get_Bitmap_Width(combat_wall_of_fire_pictures[section]) / 2, 19, wall_frame, DRAW_STILL, 0, 0, 0, 0,
                0, 0);
        }
    }
    for (section = 1; section < 4 && near_side == 0; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, section + CITY_MIN_Y, 0, 0, &x, &y);
        x++;
        if (section > 0) {    /* always so here; the compiled code tests it */
            y++;
        }
        if (wall_rise_kind == WALL_RISE_FIRE && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 17, 18, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_fire_pictures[section], 17, 18, wall_frame,
                DRAW_STILL, 0, 0, 0, 0, 0, 0);
        }
    }
    for (section = 4; section < 7 && near_side == 0; section++) {
        Combat_Square_To_Screen(section + 2, CITY_MIN_Y, 0, 0, &x, &y);
        x++;
        if (wall_rise_kind == WALL_RISE_FIRE && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 17, 17, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_fire_pictures[section], 17, 17, wall_frame,
                DRAW_STILL, 0, 0, 0, 0, 0, 0);
        }
    }
    for (section = 7; section < 10 && near_side == 1; section++) {
        Combat_Square_To_Screen(section - 1, CITY_MAX_Y, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_FIRE && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 29, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_fire_pictures[section], 16, 29, wall_frame,
                DRAW_STILL, 0, 0, 0, 0, 0, 0);
        }
    }
    for (section = 10; section < 12 && near_side == 1; section++) {
        Combat_Square_To_Screen(CITY_MAX_X, section + 1, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_FIRE && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 29, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_fire_pictures[section], 16, 29, wall_frame,
                DRAW_STILL, 0, 0, 0, 0, 0, 0);
        }
    }
    for (section = 12; section < 13 && near_side == 1; section++) {
        Combat_Square_To_Screen(CITY_MIN_X, CITY_MAX_Y, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_FIRE && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 30, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_fire_pictures[section], 16, 30, wall_frame,
                DRAW_STILL, 0, 0, 0, 0, 0, 0);
        }
    }
    /* section 13's rising frame, as for Wall of Darkness, is hit_pictures[0] */
    for (section = 13; section < 14 && near_side == 1; section++) {
        Combat_Square_To_Screen(CITY_MAX_X, CITY_MIN_Y, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == WALL_RISE_FIRE && wall_spell_animating == 1) {
            Add_Combat_Draw_Entry(x, y, wall_rise_pictures[section], 16, 30, wall_spell_frame, DRAW_STILL,
                0, 0, 0, 0, 0, 0);
        } else {
            Add_Combat_Draw_Entry(x, y, combat_wall_of_fire_pictures[section], 16, 30, wall_frame,
                DRAW_STILL, 0, 0, 0, 0, 0, 0);
        }
    }
}

/* Adds the Magic Vortexes to the combat draw list, each move_frame eighths of the way from its
   square to the one it moves to. */
void far Add_Combat_Vortexes(void)
{
    int x;
    int y;
    int screen_x;
    int to_screen_x;
    int screen_y;
    int to_screen_y;
    int i;

    for (i = 0; i < num_vortexes; i++) {
        Combat_Square_To_Screen(vortexes[i].x, vortexes[i].y, 0, 0, &screen_x, &screen_y);
        Combat_Square_To_Screen(vortexes[i].prev_x, vortexes[i].prev_y, 0, 0, &to_screen_x, &to_screen_y);
        screen_y += 8;
        to_screen_y += 8;
        x = vortexes[i].move_frame * (to_screen_x - screen_x) / 8 + screen_x;
        y = vortexes[i].move_frame * (to_screen_y - screen_y) / 8 + screen_y;
        Add_Combat_Draw_Entry(x, y, vortex_picture, 13, 25,
            (vortex_frame + i) % Get_Picture_Frame_Count(vortex_picture), DRAW_STILL, 0, 0, 0, 0, 0, 0);
    }
}

/*
 * Adds figure figure_idx of a battle unit to the combat draw list, at its place in the square's
 * formation of formation_size (1-8, the unit's full number of figures), move_step eighths of the way
 * to the square it faces and facing it; the first figures_hit figures step through their hit
 * animation (side 1 would count from figure_hit_frames[10]; the one caller passes side 0).
 */
void far Add_Combat_Figure(int figure_pictures_idx, int square_x, int square_y, int facing_x, int facing_y,
                   int move_step, int figure_idx, int formation_size, int owner, int enchantment_outline,
                   int hit_severity, int moving, int figures_hit, int side)
{
    int screen_x;
    int facing_screen_x;
    int x;
    int screen_y;
    int facing_screen_y;
    int y;
    int figure_dy;
    int hit_step;
    int facing;
    int hit_frame;
    register int figure;
    int figure_dx;

    figure = figure_idx;
    Combat_Square_To_Screen(square_x, square_y, 0, 0, &screen_x, &screen_y);
    Combat_Square_To_Screen(facing_x, facing_y, 0, 0, &facing_screen_x, &facing_screen_y);
    /* the figure's place in the formation, in pixels from its square's, the back figures first */
    switch (formation_size) {
    case 1:
        figure_dx = 1;
        figure_dy = 8;
        break;
    case 2:
        if (figure == 0) {
            figure_dx = -7;
        } else {
            figure_dx = 7;
        }
        figure_dy = 9;
        break;
    case 3:
        if (figure == 0) {
            figure_dx = 0;
            figure_dy = 4;
        } else {
            if (figure == 1) {
                figure_dx = -6;
            } else {
                figure_dx = 7;
            }
            figure_dy = 10;
        }
        break;
    case 4:
        if (figure == 0) {
            figure_dx = 1;
            figure_dy = 4;
        } else if (figure == 1) {
            figure_dx = -7;
            figure_dy = 8;
        } else if (figure == 2) {
            figure_dx = 8;
            figure_dy = 8;
        } else {
            figure_dx = 1;
            figure_dy = 11;
        }
        break;
    case 5:
        if (figure == 0) {
            figure_dx = 1;
            figure_dy = 4;
        } else if (figure == 1) {
            figure_dx = -7;
            figure_dy = 8;
        } else if (figure == 2) {
            figure_dx = 1;
            figure_dy = 8;
        } else if (figure == 3) {
            figure_dx = 8;
            figure_dy = 8;
        } else {
            figure_dx = 1;
            figure_dy = 11;
        }
        break;
    case 6:
        if (figure == 0) {
            figure_dx = 1;
            figure_dy = 4;
        } else if (figure == 1) {
            figure_dx = 4;
            figure_dy = 7;
        } else if (figure == 2) {
            figure_dx = -8;
            figure_dy = 8;
        } else if (figure == 3) {
            figure_dx = 9;
            figure_dy = 8;
        } else if (figure == 4) {
            figure_dx = -3;
            figure_dy = 9;
        } else {
            figure_dx = 1;
            figure_dy = 11;
        }
        break;
    case 7:
        if (figure == 0) {
            figure_dx = 1;
            figure_dy = 4;
        } else if (figure == 1) {
            figure_dx = 6;
            figure_dy = 6;
        } else if (figure == 2) {
            figure_dx = -8;
            figure_dy = 8;
        } else if (figure == 3) {
            figure_dx = 1;
            figure_dy = 8;
        } else if (figure == 4) {
            figure_dx = 10;
            figure_dy = 8;
        } else {
            if (figure == 5) {
                figure_dx = -3;
            } else {
                figure_dx = 1;
            }
            figure_dy = 11;
        }
        break;
    case 8:
        if (figure == 0) {
            figure_dx = 1;
            figure_dy = 4;
        } else if (figure == 1) {
            figure_dx = 6;
            figure_dy = 6;
        } else if (figure == 2) {
            figure_dx = -2;
            figure_dy = 7;
        } else if (figure == 3) {
            figure_dx = -8;
            figure_dy = 8;
        } else if (figure == 4) {
            figure_dx = 10;
            figure_dy = 8;
        } else if (figure == 5) {
            figure_dx = 3;
            figure_dy = 9;
        } else {
            if (figure == 6) {
                figure_dx = -3;
            } else {
                figure_dx = 1;
            }
            figure_dy = 11;
        }
        break;
    }
    /* which of its eight pictures: the way from its square to the one it faces */
    if (square_x > facing_x) {
        if (square_y > facing_y) {
            facing = FACING_UP;
        } else if (square_y < facing_y) {
            facing = FACING_LEFT;
        } else {
            facing = FACING_UP_LEFT;
        }
    } else if (square_x < facing_x) {
        if (square_y > facing_y) {
            facing = FACING_RIGHT;
        } else if (square_y < facing_y) {
            facing = FACING_DOWN;
        } else {
            facing = FACING_DOWN_RIGHT;
        }
    } else {
        if (square_y > facing_y) {
            facing = FACING_UP_RIGHT;
        } else if (square_y < facing_y) {
            facing = FACING_DOWN_LEFT;
        } else {
            facing = FACING_RIGHT;
        }
    }
    /* a walking unit is part of the way to the next square */
    x = (facing_screen_x - screen_x) * move_step / 8 + screen_x + figure_dx;
    y = (facing_screen_y - screen_y) * move_step / 8 + screen_y + figure_dy;
    /* a figure hit goes on one step in its hit animation at each drawing */
    if (hit_severity > 0 && figure < figures_hit) {
        if (side == 0) {
            hit_step = figure_hit_frames[figure];
            figure_hit_frames[figure]++;
            if (figure_hit_frames[figure] > 5) {
                figure_hit_frames[figure] = 5;
            }
        } else {
            hit_step = figure_hit_frames[figure + 10];
            figure_hit_frames[figure + 10]++;
            if (figure_hit_frames[figure + 10] > 5) {
                figure_hit_frames[figure + 10] = 5;
            }
        }
        hit_step -= 2;
        hit_frame = hit_step;
        if (figures_hit - 1 == figure && hit_frame == 3) {
            hit_frame = 2;    /* the last figure hit is not taken away */
        }
    } else {
        hit_frame = 0;
        hit_severity = 0;
    }
    /* a figure's frame is its moving flag */
    Add_Combat_Draw_Entry(x, y, figure_pictures_idx, 13, 23, moving, DRAW_FIGURE, owner, facing, enchantment_outline,
        hit_severity, moving, hit_frame);
}

/* Adds the picture of the combat spell shown over a battle unit (a combat_spell_pictures index, as
   Set_Combat_Spell_Effect gives it) to the combat draw list, moving with the unit. */
void far Add_Combat_Spell_Effect(int square_x, int square_y, int facing_x, int facing_y, int move_step,
    int spell_effect)
{
    int screen_x;
    int facing_screen_x;
    int x;
    int screen_y;
    int facing_screen_y;
    int y;

    Combat_Square_To_Screen(square_x, square_y, 0, 0, &screen_x, &screen_y);
    Combat_Square_To_Screen(facing_x, facing_y, 0, 0, &facing_screen_x, &facing_screen_y);
    x = (facing_screen_x - screen_x) * move_step / 8 + screen_x;
    y = (facing_screen_y - screen_y) * move_step / 8 + screen_y;
    Add_Combat_Draw_Entry(x, y, combat_spell_pictures[spell_effect], 13, 15, combat_spell_frame, DRAW_SPELL,
        0, 0, 0, 0, 0, 0);
}

/* Empties the combat draw list before the combat scene is filled again, resetting its draw order. */
void far Clear_Combat_Draw_List(void)
{
    int i;

    num_combat_draw_entries = 0;
    for (i = 0; i < 256; i++) {
        combat_draw_order[i] = i;
    }
}

/*
 * Draws frame frame of figure picture set figure_pictures_idx's picture facing facing (0-7) into
 * work_picture_buf, in player's banner colors, with realm's enchantment outline (none if -1).
 */
void far Draw_Figure_Picture_To_Bitmap(int figure_pictures_idx, int facing, int player, int realm, int frame)
{
    int handle;
    int far *pictures;  /* the set's eight pictures, one by facing, as Load_Figure_Picture_Set loaded them */
    int offset; /* paragraphs into the mapped pages: idx * 0x38, + half a page if idx is odd */

    if ((figure_pictures_idx & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += figure_pictures_idx * 0x38;
    /* the space emptied, its first block is again the one Load_Figure_Picture_Set loaded the pictures into */
    Reset_Figure_EMM_Space(figure_pictures_idx);
    handle = Allocate_First_Space_Block(emm_page_frame + offset, 2);
    pictures = Segment_To_Far_Pointer(handle);
    Set_Picture_Frame(pictures[facing], frame);
    Draw_Picture_To_Bitmap(pictures[facing], work_picture_buf);
    Set_Banner_Colors(player);
    Add_Enchantment_Outline(realm);
}

/* Adds the missiles in flight to the combat draw list, each progress percent of the way from its
   start to its target; those of pictures 1, 4 and 5 fly in an arc, drawn |progress - 50| / 4 pixels
   below the straight line, so that they are highest halfway. */
void far Add_Combat_Missiles(void)
{
    int x;
    int y;
    int arc;
    int i;

    for (i = 0; i < num_combat_missiles; i++) {
        x = (int)((long)(combat_missiles[i].target_x - combat_missiles[i].start_x) * combat_missiles[i].progress / 100)
            + combat_missiles[i].start_x;
        y = (int)((long)(combat_missiles[i].target_y - combat_missiles[i].start_y) * combat_missiles[i].progress / 100)
            + combat_missiles[i].start_y;
        if (combat_missiles[i].picture == MISSILE_BOW || combat_missiles[i].picture == MISSILE_ROCK
            || combat_missiles[i].picture == MISSILE_SLING) {  /* these fly in an arc */
            arc = (combat_missiles[i].progress - 50) / 2 / 2;
        } else {
            arc = 0;
        }
        if (arc < 0) {
            arc = -arc;
        }
        Add_Combat_Draw_Entry(x, y + arc, missile_pictures[combat_missiles[i].picture][combat_missiles[i].facing],
            14, 22, 0, DRAW_MISSILE, 0, 0, 0, 0, 0, 0);
    }
}

/* Stores in *x and *y where figure figure_idx of a unit of num_figures (1..8) figures stands, in
   pixels from its square's position. */
void far Get_Combat_Figure_Position(int num_figures, int figure_idx, int *x, int *y)
{
    /* BUG: from 4 figures up, while a unit teleports (Unicorns) or appears (summoned, or by Raise
       Dead or Animate Dead), its front figure stands a pixel lower than on the battlefield (an
       8-figure unit's two front ones, one also a pixel right), and its figures overlap in another
       order; a unit short of figures shows other ones then (Unicorns with 3 of 4 lose the left
       one, not the front one). A full unit's missiles leave from, and at a like target land on,
       the front figure a pixel low. From 4 figures up these positions, and their order, differ
       from Add_Combat_Figure's. Fixed in CP 1.60 (W711FIX). */
    switch (num_figures) {
    case 1:
        *x = 1;
        *y = 8;
        break;
    case 2:
        if (figure_idx == 0) {
            *x = -7;
        } else {
            *x = 7;
        }
        *y = 9;
        break;
    case 3:
        if (figure_idx == 0) {
            *x = 0;
            *y = 4;
        } else {
            if (figure_idx == 1) {
                *x = -6;
            } else {
                *x = 7;
            }
            *y = 10;
        }
        break;
    case 4:
        if (figure_idx == 0) {
            *x = 1;
            *y = 4;
        } else if (figure_idx == 1) {
            *x = 8;
            *y = 8;
        } else if (figure_idx == 2) {
            *x = 1;
            *y = 12;
        } else {
            *x = -7;
            *y = 8;
        }
        break;
    case 5:
        if (figure_idx == 0) {
            *x = 1;
            *y = 4;
        } else if (figure_idx == 1) {
            *x = 8;
            *y = 8;
        } else if (figure_idx == 2) {
            *x = 1;
            *y = 12;
        } else {
            if (figure_idx == 3) {
                *x = -7;
            } else {
                *x = 1;
            }
            *y = 8;
        }
        break;
    case 6:
        if (figure_idx == 0) {
            *x = 1;
            *y = 4;
        } else if (figure_idx == 1) {
            *x = 9;
            *y = 8;
        } else if (figure_idx == 2) {
            *x = -8;
            *y = 8;
        } else if (figure_idx == 3) {
            *x = 1;
            *y = 12;
        } else if (figure_idx == 4) {
            *x = -3;
            *y = 9;
        } else {
            *x = 4;
            *y = 7;
        }
        break;
    case 7:
        if (figure_idx == 0) {
            *x = 1;
            *y = 4;
        } else if (figure_idx == 1) {
            *x = 10;
            *y = 8;
        } else if (figure_idx == 2) {
            *x = -8;
            *y = 8;
        } else if (figure_idx == 3) {
            *x = 1;
            *y = 12;
        } else if (figure_idx == 4) {
            *x = 6;
            *y = 6;
        } else if (figure_idx == 5) {
            *x = -3;
            *y = 11;
        } else {
            *x = 1;
            *y = 8;
        }
        break;
    case 8:
        if (figure_idx == 0) {
            *x = 1;
            *y = 4;
        } else if (figure_idx == 1) {
            *x = 10;
            *y = 8;
        } else if (figure_idx == 2) {
            *x = -8;
            *y = 8;
        } else if (figure_idx == 3) {
            *x = 2;
            *y = 12;
        } else if (figure_idx == 4) {
            *x = 6;
            *y = 6;
        } else if (figure_idx == 5) {
            *x = -3;
            *y = 12;
        } else if (figure_idx == 6) {
            *x = -2;
            *y = 7;
        } else {
            *x = 3;
            *y = 9;
        }
        break;
    }
}

/* Adds a picture at screen point (x, y) to the combat draw list, sorted in by the combat square and
   the place in it the point falls on; the anchors say how far up and left of the point it is drawn. */
void far Add_Combat_Draw_Entry(int x, int y, int picture, int anchor_x, int anchor_y, int frame, int kind, int owner,
                   int facing, int enchantment_outline, int hit_severity, int moving, int hit_frame)
{
    int square_x;
    int square_y;
    int sub_x;
    int sub_y;

    /* BUG: in a battle crowded with 257 pictures, one of them is not drawn and another is drawn in
       its place. combat_draw_order holds 256 byte indexes, but a 257th entry (index 256) passes
       this check: Sort_Combat_Draw_Entry stores its index as 0, shifting the others a byte past
       the table's end, or, if it sorts last, not at all. */
    if (num_combat_draw_entries > 256) {
        Quit_With_Message("E1");
    }
    combat_draw_entries[num_combat_draw_entries].x = x;
    combat_draw_entries[num_combat_draw_entries].y = y;
    combat_draw_entries[num_combat_draw_entries].picture = picture;
    combat_draw_entries[num_combat_draw_entries].frame = frame;
    combat_draw_entries[num_combat_draw_entries].anchor_x = anchor_x;
    combat_draw_entries[num_combat_draw_entries].anchor_y = anchor_y;
    combat_draw_entries[num_combat_draw_entries].kind = kind;
    combat_draw_entries[num_combat_draw_entries].owner = owner;
    combat_draw_entries[num_combat_draw_entries].facing = facing;
    combat_draw_entries[num_combat_draw_entries].enchantment_outline = enchantment_outline;
    combat_draw_entries[num_combat_draw_entries].moving = moving;
    combat_draw_entries[num_combat_draw_entries].hit_frame = hit_frame;
    combat_draw_entries[num_combat_draw_entries].hit_severity = hit_severity;
    Screen_To_Combat_X_And_Offset(x, y, &square_x, &sub_x);
    Screen_To_Combat_Y_And_Offset(x, y, &square_y, &sub_y);
    combat_draw_entries[num_combat_draw_entries].sort_key =
        (long)square_y * 8000 + (long)square_x * 320 + ((long)sub_y << 4) + sub_x;
    Sort_Combat_Draw_Entry();
    num_combat_draw_entries++;
}

/* Sorts the new combat draw entry (num_combat_draw_entries) into combat_draw_order before the first
   entry whose sort_key is not below its own; one that sorts last keeps its place. Returns 0 then;
   the original falls off the end after an insert, returning nothing, and no caller uses it. */
int far Sort_Combat_Draw_Entry(void)
{
    long sort_key;
    int pos;
    int i;
    int insert_pos;

    if (num_combat_draw_entries == 0) {
        return 0;
    }
    sort_key = combat_draw_entries[num_combat_draw_entries].sort_key;
    for (pos = 0; pos < num_combat_draw_entries &&
        combat_draw_entries[combat_draw_order[pos]].sort_key < sort_key; pos++) {
    }
    if (pos == num_combat_draw_entries) {
        return 0;
    }
    insert_pos = pos; /* a copy of pos, which the compiled code keeps */
    for (i = num_combat_draw_entries; i >= insert_pos; i--) {
        combat_draw_order[i] = combat_draw_order[i - 1];
    }
    combat_draw_order[insert_pos] = num_combat_draw_entries;
}

/* Maps the FIGUREX EMM pages of figure picture set figure_pictures_idx (0x638 paragraphs each, from
   EMM page idx * 3 / 2) and makes its space there empty again, so that it can be loaded or reread. */
void far Reset_Figure_EMM_Space(int figure_pictures_idx)
{
    int first_page;
    int offset; /* paragraphs into the mapped pages: idx * 0x38, + half a page if idx is odd */

    first_page = figure_pictures_idx * 3 / 2;
    if ((figure_pictures_idx & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += figure_pictures_idx * 0x38;
    EMM_Map_Four_Pages_Multiple(first_page, figurex_emm_handle);
    Far_Poke_Word(emm_page_frame + offset, SPACE_HDR_SIGNATURE_1, SPACE_SIGNATURE_1);
    Far_Poke_Word(emm_page_frame + offset, SPACE_HDR_SIGNATURE_2, SPACE_SIGNATURE_2);
    Far_Poke_Word(emm_page_frame + offset, SPACE_HDR_SIZE, 0x637);
    Far_Poke_Word(emm_page_frame + offset, SPACE_HDR_USED, 1);
}

/* Maps the TILEXXX EMM pages, which hold the combat terrain tiles, and makes the 0xBFF-paragraph
   space there empty again: its header gets the space signature and only itself used. */
void far Reset_Combat_Tile_EMM_Space(void)
{
    EMM_Map_Four_Pages_Multiple(0, tilexxx_emm_handle);
    Far_Poke_Word(emm_page_frame, SPACE_HDR_SIGNATURE_1, SPACE_SIGNATURE_1);
    Far_Poke_Word(emm_page_frame, SPACE_HDR_SIGNATURE_2, SPACE_SIGNATURE_2);
    Far_Poke_Word(emm_page_frame, SPACE_HDR_SIZE, 0xBFF);
    Far_Poke_Word(emm_page_frame, SPACE_HDR_USED, 1);
}

/* Does nothing, and nothing calls it: a stub. */
void far Unused_Combat_Draw_Stub(void)
{
}

/*
 * Draws each battle unit still in combat into its figure_pictures bitmap, which the combat draw list
 * draws for each of its figures: facing its facing square, at its walking, melee or standing frame,
 * colored as Draw_Figure_Picture_To_Bitmap does, with its picture effect and highlighted under the mouse.
 */
void far Draw_Battle_Unit_Figure_Bitmaps(void)
{
    int square_x;
    int facing_x;
    int square_y;
    int facing_y;
    int handle;
    int offset;
    int far *pictures;
    int figure_pictures_idx;
    int owner;
    int enchantment_outline;
    int frame;
    int picture_effect;
    int saved_work_picture_buf;
    register int unit;
    int facing;

    saved_work_picture_buf = work_picture_buf;
    for (unit = 0; unit < num_battle_units; unit++) {
        if (battle_units[unit].status != BATTLE_ACTIVE) {
            continue;
        }
        figure_pictures_idx = battle_units[unit].figure_pictures_idx;
        owner = battle_units[unit].owner;
        enchantment_outline = battle_units[unit].enchantment_outline;
        picture_effect = battle_units[unit].picture_effect;
        if (battle_units[unit].always_animated == 1) {
            frame = animated_unit_frame;
        } else if (battle_units[unit].moving == 1) {
            frame = battle_units[unit].animated_moving == 1 ? animated_unit_frame : walk_frame;
        } else {
            frame = 1;
        }
        if (battle_units[unit].melee_animation != MELEE_ANIMATION_NONE) {
            frame = battle_units[unit].melee_animation == MELEE_ANIMATION_ATTACKER ? attacker_melee_frame :
                defender_melee_frame;
        }
        square_x = battle_units[unit].x;
        square_y = battle_units[unit].y;
        facing_x = battle_units[unit].facing_x;
        facing_y = battle_units[unit].facing_y;
        if (square_x > facing_x) {
            if (square_y > facing_y) {
                facing = FACING_UP;
            } else if (square_y < facing_y) {
                facing = FACING_LEFT;
            } else {
                facing = FACING_UP_LEFT;
            }
        } else if (square_x < facing_x) {
            if (square_y > facing_y) {
                facing = FACING_RIGHT;
            } else if (square_y < facing_y) {
                facing = FACING_DOWN;
            } else {
                facing = FACING_DOWN_RIGHT;
            }
        } else {
            if (square_y > facing_y) {
                facing = FACING_UP_RIGHT;
            } else if (square_y < facing_y) {
                facing = FACING_DOWN_LEFT;
            } else {
                facing = FACING_RIGHT;
            }
        }
        /* as Draw_Figure_Picture_To_Bitmap finds the set's pictures */
        Reset_Figure_EMM_Space(figure_pictures_idx);
        if ((figure_pictures_idx & 1) == 0) {
            offset = 0;
        } else {
            offset = 0x200;
        }
        offset += figure_pictures_idx * 0x38;
        handle = Allocate_First_Space_Block(emm_page_frame + offset, 2);
        pictures = Segment_To_Far_Pointer(handle);
        Set_Picture_Frame(pictures[facing], frame);
        work_picture_buf = figure_pictures[battle_units[unit].figure_pictures_idx];
        Draw_Picture_To_Bitmap(pictures[facing], work_picture_buf);
        Set_Banner_Colors(owner);
        Add_Enchantment_Outline(enchantment_outline);
        Apply_Picture_Effect(picture_effect);
        Highlight_Mouse_Battle_Unit(unit);
    }
    work_picture_buf = saved_work_picture_buf;
}

/* Does nothing: a stub, called once as a combat ends. */
void far Empty_Combat_End_Hook(void)
{
}
