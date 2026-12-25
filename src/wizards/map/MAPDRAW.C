/*
 * Drawing the overland map: its terrain, unexplored edges, cities, towers, lairs, node auras, terrain
 * specials, roads and units; and building the minimap and the Cartographer's map.
 */
#include "GLOBALS.H"
int saved_map_x; /* last_map_x, set aside by Save_Map_Draw_State */
int saved_map_redraw_countdown; /* map_redraw_countdown, set aside likewise */
int redraw_all_squares;         /* 1 draws every square of the map window, 0 only animated tiles */
int warped_node_picture;
int scratch_picture;         /* segment of a 70-paragraph picture, copied and recolored before drawing */
int hunters_lodge_picture;         /* drawn over wild_game_picture where square_terrain_specials has
                                          SPECIAL_WILD_GAME_OVERLAY */
int nightshade_picture;
int wild_game_picture;
int unused_mine_picture;
int corruption_picture;
int unused_mud_picture;
int terrain_special_pictures[10];     /* by square_terrain_specials low nibble, 1-9; [0] unused */
int node_aura_pictures[6];      /* by banner */
int unused_lumber_camp_picture;
int warped_node_buf;         /* segment of a 24-paragraph (20 x 18) picture */
int unit_banner_pictures[7];      /* by banner, 5 the neutral player */
int map_enchanted_road_pictures[8]; /* by MAP_ROAD_ direction */
int unused_enchanted_road_center_pic;
int map_road_pictures[8]; /* by MAP_ROAD_ direction */
int unused_road_center_picture;
int lair_pictures[7]; /* by lair type less LAIR_MYSTERIOUS_CAVE */
char unused_CBD2[2];
int tower_picture;         /* a tower no wizard has cleared */
int owned_tower_picture;         /* a cleared tower, recolored to its owner's banner */
int walled_city_picture;         /* chosen when the city's City Walls entry is nonzero; frames by population */
int unwalled_city_picture;
char unused_CBDC[38];
int unexplored_edge_pictures[16];     /* by square_explored value 1-14; [0] and [15] unused */
unsigned char (far *terrain_picture_table)[2];     /* per tile: [0] first of its 4 EMS logical pages, with
                                                      TERRAIN_PICTURE_ANIMATED; [1] its picture's index
                                                      there */
int terrain_picture_idx;         /* the tile being drawn's picture index in its EMS pages */
int terrain_ems_handle;
char unused_CC2A[4];
int terrain_frame = 0;     /* 0-3 */
int enchanted_road_frame = 0;     /* 0-5 */
int node_aura_frame = 0;     /* 0-29999; a square's frame is (this + square) % 6 */
int unused_6FFA = 0;
int animation_toggle = 0;     /* 0 or 1; the animation counters advance when it turns 0 */
int last_map_x = -1;    /* -1 forgets it, so that the next draw redraws every square */
int last_map_y = -1;
int map_redraw_countdown = 2;     /* calls left that redraw every square after the window moves */
int debug_landmasses = 0;     /* 1 prints each square's landmass and x over the map */
int unused_7006[2] = {0};
unsigned char banner_minimap_colors[6] = {0xAB, 0xD8, 0xCD, 0xC9, 0xD2, 0x32};   /* by banner */
unsigned char neutral_minimap_color = 0x32;
/* by banner: 5 shades, each color + 1 */
unsigned char banner_city_colors[7][5] = {
    {0x60, 0x61, 0x62, 0x63, 0x64},
    {0x48, 0x49, 0x4A, 0x4B, 0x4C},
    {0xCD, 0xCE, 0xCF, 0xD0, 0xD1},
    {0xC9, 0xA5, 0xCB, 0xA6, 0x2D},
    {0xD1, 0xD2, 0xD3, 0xD4, 0xD5},
    {0x1D, 0x1D, 0x1C, 0x1C, 0x1B},
    {0x1D, 0x1D, 0x1C, 0x1C, 0x1B}
};
signed char warped_node_offsets[20] = {0};     /* -1..1 each */
long warped_node_seed = 0xF9F9B;     /* the game's random seed before a warped node's drift rolls, which its
                                        dissolve runs on */

/*
 * Forgets the map window's last position, so that the next Draw_Map_Window redraws every square.
 */
void far Reset_Map_Draw(void)
{
    last_map_x = -1;
    last_map_y = -1;
}

/*
 * Saves the map window's last position and redraw countdown for Restore_Map_Draw_State, then forgets
 * the last x, so that the next Draw_Map_Window (Redraw_Map_Around_Square's 3 x 3 block over the map
 * view) redraws every square.
 */
void far Save_Map_Draw_State(void)
{
    saved_map_x = last_map_x;
    saved_map_y = last_map_y;
    saved_map_redraw_countdown = map_redraw_countdown;
    last_map_x = -1;
}

/*
 * Restores the map window's last position and redraw countdown that Save_Map_Draw_State saved.
 */
void far Restore_Map_Draw_State(void)
{
    last_map_x = saved_map_x;
    last_map_y = saved_map_y;
    map_redraw_countdown = saved_map_redraw_countdown;
}

/*
 * Draws a window of the overland map, width x height squares from (map_x, map_y) on plane at
 * (screen_x, screen_y), layer by layer: terrain, minerals, Corruption and specials, roads, cities,
 * towers, lairs, units, node auras and unexplored edges; then it advances the animations.
 * The terrain is redrawn whole in the call that moves the window and in the next; after that only
 * its animated tiles are.
 */
void far Draw_Map_Window(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    if (map_x != last_map_x || map_y != last_map_y) {
        redraw_all_squares = 1;
        map_redraw_countdown = 1;
    } else {
        map_redraw_countdown--;
        if (map_redraw_countdown < 0)
            redraw_all_squares = 0;
        else
            redraw_all_squares = 1;
    }
    last_map_x = map_x;
    last_map_y = map_y;
    Draw_Map_Terrain(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Minerals(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Corruption_And_Specials(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Roads(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Cities(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Towers(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Lairs(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Units(screen_x, screen_y, width, height, map_x, map_y);
    Draw_Map_Node_Auras(screen_x, screen_y, width, height, map_x, map_y, plane);
    Draw_Map_Unexplored_Edges(screen_x, screen_y, width, height, map_x, map_y, plane);
    Advance_Map_Animation();
}

/*
 * Draws the terrain of the map window, width x height squares from (map_x, map_y) on plane at
 * (screen_x, screen_y): each explored square's tile picture out of EMS (only animated tiles unless
 * redraw_all_squares), each unexplored one black; debug_landmasses also prints landmass and x.
 * Changed in CP 1.60 (W565FEAT): with debug mode on, the Alt-N numbers also give a computer
 * wizard's evaluation of each continent and whether it is its main action continent or gathering
 * point.
 */
void far Draw_Map_Terrain(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int ems_page;
    int tile;
    int last_ems_page;
    int wrapped_x;
    int picture_seg;
    int x;
    int y;
    int tile_base;
    register int draw_y;
    int draw_x;

    /* Myrror's tiles follow Arcanus's NUM_TERRAINS in terrain_picture_table. */
    if (plane == PLANE_ARCANUS)
        tile_base = 0;
    else
        tile_base = NUM_TERRAINS;
    draw_y = screen_y;
    last_ems_page = -1;
    for (y = map_y; y < map_y + height; draw_y += MAP_SQUARE_HEIGHT, y++) {
        draw_x = screen_x;
        for (x = map_x; x < map_x + width; draw_x += MAP_SQUARE_WIDTH, x++) {
            if (x >= MAP_WIDTH)
                wrapped_x = x - MAP_WIDTH;
            else
                wrapped_x = x;
            if (square_explored[plane][y][wrapped_x] != 0) {
                tile = square_terrain[plane][y][wrapped_x] + tile_base;
                ems_page = 0;       /* a dead store of the original's */
                ems_page = terrain_picture_table[tile][0];
                terrain_picture_idx = terrain_picture_table[tile][1];
                if (ems_page & TERRAIN_PICTURE_ANIMATED) {
                    /* An animated tile: its frames follow one another. */
                    terrain_picture_idx += terrain_frame;
                    ems_page = ems_page & 0x7F;
                } else if (redraw_all_squares == 0)
                    continue;
                /* Assembly: register work in drawing code, 89/01 encodings (ASSEMBLY.md). */
                /* The picture's segment in the EMS page frame: each tile picture (16-byte header
                   and 20 x 18 pixels) takes 24 paragraphs, so emm_page_frame + index * 24, the multiply
                   done as (index * 3) << 3. */
                _AX = terrain_picture_idx;
                asm {
                    mov bx, ax
                    shl ax, 1
                    add ax, bx
                    shl ax, 1
                    shl ax, 1
                    shl ax, 1
                    add ax, emm_page_frame
                }
                picture_seg = _AX;
                /* Map the tile's four EMS logical pages into the page frame. last_ems_page stays
                   -1, so this maps them for every square. */
                if (last_ems_page != ems_page)
                    EMM_Map_Four_Pages_Multiple(ems_page, terrain_ems_handle);
                Draw_Bitmap(draw_x, draw_y, picture_seg);
            } else {
                VGA_Fill_Rectangle(draw_x, draw_y, draw_x + (MAP_SQUARE_WIDTH - 1),
                    draw_y + (MAP_SQUARE_HEIGHT - 1), 0);
            }
            if (debug_landmasses != 0) {
                Map_AI_Tables();
                Set_Font(0, 0);
                Draw_Number(draw_x, draw_y + 12, square_landmass[map_plane][y][wrapped_x]);
                Set_Font(0, 2);
                Draw_Number(draw_x, draw_y, wrapped_x);
            }
        }
    }
}

/*
 * Every second call (animation_toggle), advances the map's animation frames: terrain
 * (terrain_frame, 0-3), node auras (node_aura_frame, 0-29999) and enchanted roads (enchanted_road_frame, 0-5).
 */
void far Advance_Map_Animation(void)
{
    animation_toggle = 1 - animation_toggle;
    if (animation_toggle == 0) {
        terrain_frame = (terrain_frame + 1) % 4;
        node_aura_frame = (node_aura_frame + 1) % 30000;
        enchanted_road_frame = (enchanted_road_frame + 1) % 6;
    }
}

/*
 * Draws the edges of unexplored land over the map window: on each partly explored square (square_explored
 * 1-14; 0 unexplored, 15 fully explored) its edge picture, only on animated tiles unless redraw_all_squares.
 */
void far Draw_Map_Unexplored_Edges(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int explored;
    int wrapped_x;
    int tile;
    int draw_y;
    int draw_x;
    int x;
    int y;

    draw_y = screen_y;
    for (y = map_y; y < map_y + height; y++) {
        draw_x = screen_x;
        for (x = map_x; x < map_x + width; x++) {
            if (x >= MAP_WIDTH)
                wrapped_x = x - MAP_WIDTH;
            else
                wrapped_x = x;
            tile = square_terrain[plane][y][wrapped_x];
            if (redraw_all_squares == 1 || (terrain_picture_table[tile][0] & TERRAIN_PICTURE_ANIMATED)) {
                explored = square_explored[plane][y][wrapped_x];
                if (explored != 0 && explored != SQUARE_EXPLORED_FULLY)
                    Draw_Picture(draw_x, draw_y, unexplored_edge_pictures[explored]);
            }
            draw_x += MAP_SQUARE_WIDTH;
        }
        draw_y += MAP_SQUARE_HEIGHT;
    }
}

/*
 * Draws the cities on explored squares in or beside the map window, clipped to it: walled or not, larger
 * with population, their colors 0xD6-0xDA turned to the owner's banner shades (0x33-0x37 for neutral).
 */
void far Draw_Map_Cities(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int x;
    int y;
    int owner;
    int picture;
    int draw_x;
    int draw_y;
    int frame;
    int i;
    int j;

    /* The city screen's map or the overland map window. LATENT BUG: a city just
       right of or below the city screen's 5 x 5 map would show past the map's edge. The city
       screen's window is the overland one moved by (215, -16), running off the screen, not
       the map's own (215, 4)-(314, 93); none of it shows, as Draw_City_Screen draws the
       city screen's background after the map, over what spills out. Fixed in CP 1.60 (W681FIX). */
    if (cur_screen == SCREEN_CITY)
        Set_Window(215, 4, 454, 183);
    else
        Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane != plane)
            continue;
        x = city_list[i].x;
        y = city_list[i].y;
        if (square_explored[plane][y][x] == 0)
            continue;
        x = x - map_x;
        if (x < 0)
            x += MAP_WIDTH;
        y = y - map_y;
        /* BUG: a city just left of the map window leaves undrawn the 6 pixels its picture overlaps
           into the window's first column, while one just above, right or below shows. x has 60
           added when negative, so such a city is at x 59, never -1, and x + 1 >= 0 lets in none
           from that side. Fixed in CP 1.60 (W681FIX). */
        /* A city's picture overlaps its neighbors by 6 pixels, so one just outside shows too. */
        if (y + 1 >= 0 && y - 1 < height && x + 1 >= 0 && x - 1 < width) {
            owner = city_list[i].owner;
            draw_x = x * MAP_SQUARE_WIDTH + screen_x - 6;
            draw_y = y * MAP_SQUARE_HEIGHT + screen_y - 6;
            /* The two branches repeat the picture's choice, as the original does. BUG: every city
               is drawn with walled_city_picture (MAPBACK 20), City Walls or none, and
               unwalled_city_picture (MAPBACK 21) is never shown. A city without City Walls has -1
               in buildings[BUILDING_CITY_WALLS], not 0, so the test holds for every city. Fixed in CP 1.60
               (W523FIX). */
            if (owner == PLAYER_NEUTRAL) {
                if (city_list[i].buildings[BUILDING_CITY_WALLS])
                    picture = walled_city_picture;
                else
                    picture = unwalled_city_picture;
                frame = (city_list[i].population - 1) / 4;
                if (frame > 4)
                    frame = 4;
                Set_Picture_Frame(picture, frame);
                Draw_Picture_To_Bitmap(picture, scratch_picture);
                for (j = 0; j < 5; j++)
                    Replace_Bitmap_Color(scratch_picture, j + 0xD6, j + 0x33);
            } else {
                if (city_list[i].buildings[BUILDING_CITY_WALLS])
                    picture = walled_city_picture;
                else
                    picture = unwalled_city_picture;
                frame = (city_list[i].population - 1) / 4;
                if (frame > 4)
                    frame = 4;
                Set_Picture_Frame(picture, frame);
                Draw_Picture_To_Bitmap(picture, scratch_picture);
                for (j = 0; j < 5; j++)
                    Replace_Bitmap_Color(scratch_picture, j + 0xD6,
                        banner_city_colors[wizard_records[owner].banner][j] - 1);
            }
            Draw_Bitmap_Clipped(draw_x, draw_y, scratch_picture);
        }
    }
}

/*
 * Draws the six towers on explored squares of the map window, on either plane: a cleared one with its
 * colors 0xE0-0xE4 turned to the banner color of the wizard who cleared it.
 */
void far Draw_Map_Towers(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int i;
    int x;
    int y;
    int owner;
    int j;
    int draw_x;
    int draw_y;

    for (i = 0; i < NUM_TOWERS; i++) {
        x = tower_sites[i].x;
        y = tower_sites[i].y;
        if (square_explored[plane][y][x] == 0)
            continue;
        x = x - map_x;
        if (x < 0)
            x += MAP_WIDTH;
        y = y - map_y;
        if (y >= 0 && y < height && x >= 0 && x < width) {
            owner = tower_sites[i].owner;
            draw_x = x * MAP_SQUARE_WIDTH + screen_x;
            draw_y = y * MAP_SQUARE_HEIGHT + screen_y;
            if (owner == PLAYER_NONE) {
                Draw_Picture_To_Bitmap(tower_picture, scratch_picture);
            } else {
                Draw_Picture_To_Bitmap(owned_tower_picture, scratch_picture);
                /* BUG: a cleared tower is not shown in its owner's banner colors, but in one flat
                   color that is none of them. banner * 5 + 0xAA is the place of
                   banner_colors[banner] in the data segment, not a color from it, and all five
                   shades 0xE0-0xE4 are replaced by that one index. Fixed in CP 1.60 (W692FIX). */
                for (j = 0; j < 5; j++)
                    Replace_Bitmap_Color(scratch_picture, j + 0xE0, wizard_records[owner].banner * 5 + 0xAA);
            }
            Draw_Bitmap(draw_x, draw_y, scratch_picture);
        }
    }
}

/*
 * Draws the lairs still standing on explored squares of the map window, each by its type, from Mysterious
 * Cave to Fallen Temple; towers and nodes (types 0-3) have their own pictures.
 */
void far Draw_Map_Lairs(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int i;
    int x;
    int y;
    int draw_x;
    int draw_y;

    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].plane != plane)
            continue;
        if (lair_sites[i].active != 1)
            continue;
        if (lair_sites[i].type <= LAIR_SORCERY_NODE)
            continue;
        x = lair_sites[i].x;
        y = lair_sites[i].y;
        if (square_explored[plane][y][x] != 0) {
            x = x - map_x;
            if (x < 0)
                x += MAP_WIDTH;
            y = y - map_y;
            if (y >= 0 && y < height && x >= 0 && x < width) {
                draw_x = x * MAP_SQUARE_WIDTH + screen_x;
                draw_y = y * MAP_SQUARE_HEIGHT + screen_y;
                Draw_Picture(draw_x, draw_y, lair_pictures[lair_sites[i].type - LAIR_MYSTERIOUS_CAVE]);
            }
        }
    }
}

/*
 * Draws the node auras in the map window while Show Node Owners is on: each explored aura square of
 * an owned node in its owner's banner color, and a warped node's own square shimmering (Warp Node).
 */
void far Draw_Map_Node_Auras(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int x;
    int y;
    int node;
    int owner;
    int square;
    int unused_power;
    int aura_picture;
    int k;
    int draw_x;
    int draw_y;
    int offset;
    long saved_seed;

    for (node = 0; node < NUM_NODES; node++) {
        if (magic_nodes[node].plane != plane)
            continue;
        owner = magic_nodes[node].owner;
        if (owner == PLAYER_NONE)
            continue;
        if (settings.show_node_owners != 1)
            continue;
        aura_picture = node_aura_pictures[wizard_records[owner].banner];
        unused_power = magic_nodes[node].power;
        for (square = 0; square < magic_nodes[node].power; square++) {
            x = magic_nodes[node].aura_x[square];
            y = magic_nodes[node].aura_y[square];
            if (square_explored[plane][y][x] != 0) {
                x = x - map_x;
                if (x < 0)
                    x += MAP_WIDTH;
                y = y - map_y;
                if (y >= 0 && y < height && x >= 0 && x < width) {
                    draw_x = x * MAP_SQUARE_WIDTH + screen_x;
                    draw_y = y * MAP_SQUARE_HEIGHT + screen_y;
                    /* Each square runs its 6 frames a step ahead of the one before. */
                    Set_Picture_Frame(aura_picture, (node_aura_frame + square) % 6);
                    Draw_Picture(draw_x, draw_y, aura_picture);
                }
            }
        }
        if ((magic_nodes[node].flags & NODE_WARPED) > 0) {
            x = magic_nodes[node].aura_x[0];
            y = magic_nodes[node].aura_y[0];
            if (square_explored[plane][y][x] == 0)
                continue;
            x = x - map_x;
            if (x < 0)
                x += MAP_WIDTH;
            y = y - map_y;
            if (y >= 0 && y < height && x >= 0 && x < width) {
                draw_x = x * MAP_SQUARE_WIDTH + screen_x;
                draw_y = y * MAP_SQUARE_HEIGHT + screen_y;
                /* The warp picture, kept in scratch_picture as a mask; the square as drawn so far,
                   copied into warped_node_buf, is dissolved and its rows and columns shifted. */
                Set_Picture_Frame(warped_node_picture, 0);
                Draw_Picture_To_Bitmap(warped_node_picture, scratch_picture);
                Set_Picture_Frame(warped_node_picture, 0);
                Copy_Screen_Rectangle_To_Bitmap(draw_x, draw_y, draw_x + (MAP_SQUARE_WIDTH - 1),
                    draw_y + (MAP_SQUARE_HEIGHT - 1), warped_node_buf);
                /* terrain_frame is 0-3, so this always holds: the offsets drift and the dissolve
                   changes on every draw. */
                if (terrain_frame >= 0) {
                    warped_node_seed = Get_Random_Seed();
                    for (k = 0; k < 20; k++) {
                        offset = warped_node_offsets[k];
                        if (Roll_Die(4) == 1)
                            offset++;
                        if (Roll_Die(4) == 1)
                            offset--;
                        if (offset < -1)
                            offset = -1;
                        if (offset > 1)
                            offset = 1;
                        warped_node_offsets[k] = offset;
                    }
                }
                /* The dissolve runs on warped_node_seed, the seed from before the drift rolls,
                   and the game's seed is put back after it, so only the drift rolls advance the
                   game's random sequence. */
                saved_seed = Get_Random_Seed();
                Set_Random_Seed(warped_node_seed);
                Dissolve_Bitmap(warped_node_buf, 50);
                Set_Random_Seed(saved_seed);
                Shift_Bitmap_Rows(warped_node_offsets, warped_node_buf);
                Shift_Bitmap_Columns(warped_node_offsets, warped_node_buf);
                Mask_Bitmap(0, 0, warped_node_buf, scratch_picture);
                Draw_Bitmap(draw_x, draw_y, warped_node_buf);
            }
        }
    }
}

/*
 * Draws Corruption, Wild Game (not under a city; SPECIAL_WILD_GAME_OVERLAY adds a second picture)
 * and Nightshade on the explored squares of the map window.
 */
void far Draw_Map_Corruption_And_Specials(int screen_x, int screen_y, int width, int height, int map_x,
    int map_y, int plane)
{
    int wrapped_x;
    int x;
    int draw_y;
    int draw_x;
    int has_city;
    char flags;
    char specials;
    register int y;
    register int i;

    draw_y = screen_y;
    for (y = map_y; y < map_y + height; y++) {
        draw_x = screen_x;
        for (x = map_x; x < map_x + width; x++) {
            if (x >= MAP_WIDTH)
                wrapped_x = x - MAP_WIDTH;
            else
                wrapped_x = x;
            if (square_explored[plane][y][wrapped_x] != 0) {
                flags = square_flags[plane][y][wrapped_x];
                if (flags & SQUARE_CORRUPTION)
                    Draw_Picture(draw_x, draw_y, corruption_picture);
                specials = square_terrain_specials[plane][y][wrapped_x];
                if (specials & SPECIAL_WILD_GAME) {
                    has_city = 0;
                    for (i = 0; i < city_count; i++) {
                        if (city_list[i].x == wrapped_x && city_list[i].y == y
                            && city_list[i].plane == plane)
                            has_city = 1;
                    }
                    if (has_city == 0) {
                        Draw_Picture(draw_x, draw_y, wild_game_picture);
                        if (specials & SPECIAL_WILD_GAME_OVERLAY)
                            Draw_Picture(draw_x, draw_y, hunters_lodge_picture);
                    }
                }
                if (specials & SPECIAL_NIGHTSHADE)
                    Draw_Picture(draw_x, draw_y, nightshade_picture);
            }
            draw_x += MAP_SQUARE_WIDTH;
        }
        draw_y += MAP_SQUARE_HEIGHT;
    }
}

/*
 * Draws the minerals, the terrain specials Iron Ore to Crysx Crystals (square_terrain_specials' low
 * nibble, 1-9), on the explored squares of the map window where no city stands.
 */
void far Draw_Map_Minerals(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int wrapped_x;
    int has_city;
    int y;
    int draw_y;
    int draw_x;
    int mineral;
    unsigned char far *specials_row;
    char far *explored_row;
    register int i;
    register int x;

    draw_y = screen_y;
    for (y = map_y; y < map_y + height; y++) {
        draw_x = screen_x;
        specials_row = square_terrain_specials[plane][y];
        explored_row = square_explored[plane][y];
        for (x = map_x; x < map_x + width; x++) {
            if (x >= MAP_WIDTH)
                wrapped_x = x - MAP_WIDTH;
            else
                wrapped_x = x;
            if (explored_row[wrapped_x] != 0) {
                mineral = specials_row[wrapped_x] & 0xF;
                if (mineral != 0) {
                    has_city = 0;
                    for (i = 0; i < city_count; i++) {
                        if (city_list[i].x == wrapped_x && city_list[i].y == y
                            && city_list[i].plane == plane)
                            has_city = 1;
                    }
                    if (has_city == 0)
                        Draw_Picture(draw_x, draw_y, terrain_special_pictures[mineral]);
                }
            }
            draw_x += MAP_SQUARE_WIDTH;
        }
        draw_y += MAP_SQUARE_HEIGHT;
    }
}

/*
 * Draws the roads on the explored squares of the map window: from each square with a road, one picture
 * toward each neighbor with a road too; enchanted roads (Enchant Road) animate.
 */
void far Draw_Map_Roads(int screen_x, int screen_y, int width, int height, int map_x, int map_y, int plane)
{
    int wrapped_x;
    int x;
    int y;
    char road;
    char enchanted;
    char far *block;
    register int draw_y;
    int draw_x;

    draw_y = screen_y;
    for (y = map_y; y < map_y + height; y++) {
        draw_x = screen_x;
        for (x = map_x; x < map_x + width; x++) {
            if (x >= MAP_WIDTH)
                wrapped_x = x - MAP_WIDTH;
            else
                wrapped_x = x;
            if (square_explored[plane][y][wrapped_x] != 0) {
                /* block points at the north-west neighbor's square_flags: rows are MAP_WIDTH squares apart, so
                   block[MAP_WIDTH + 1] is the square itself, in the middle of its 3 x 3 block. BUG: a road on the
                   map's west or east edge branches toward the wrong squares, and one on its top or
                   bottom row as the bytes beyond the plane happen to hold. The block does not wrap
                   round the west and east edges: on column 0 the three western neighbors are read
                   from column 59 a row north, on column 59 the three eastern ones from column 0 a
                   row south; on rows 0 and 39 the north or south neighbors are read from off the
                   plane. */
                block = &square_flags[plane][y - 1][wrapped_x - 1];
                road = block[MAP_WIDTH + 1] & SQUARE_ROAD;
                if (road != 0) {
                    enchanted = block[MAP_WIDTH + 1] & SQUARE_ENCHANTED_ROAD;
                    if (enchanted == 0) {
                        if (block[1] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_NORTH]);
                        if (block[2] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_NORTH_EAST]);
                        if (block[MAP_WIDTH + 2] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_EAST]);
                        if (block[2 * MAP_WIDTH + 2] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_SOUTH_EAST]);
                        if (block[2 * MAP_WIDTH + 1] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_SOUTH]);
                        if (block[2 * MAP_WIDTH] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_SOUTH_WEST]);
                        if (block[MAP_WIDTH] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_WEST]);
                        if (block[0] & SQUARE_ROAD)
                            Draw_Picture(draw_x, draw_y, map_road_pictures[MAP_ROAD_NORTH_WEST]);
                    } else {
                        if (block[1] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_NORTH], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_NORTH]);
                        }
                        if (block[2] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_NORTH_EAST], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_NORTH_EAST]);
                        }
                        if (block[MAP_WIDTH + 2] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_EAST], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_EAST]);
                        }
                        if (block[2 * MAP_WIDTH + 2] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_SOUTH_EAST], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_SOUTH_EAST]);
                        }
                        if (block[2 * MAP_WIDTH + 1] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_SOUTH], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_SOUTH]);
                        }
                        if (block[2 * MAP_WIDTH] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_SOUTH_WEST], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_SOUTH_WEST]);
                        }
                        if (block[MAP_WIDTH] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_WEST], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_WEST]);
                        }
                        if (block[0] & SQUARE_ROAD) {
                            Set_Picture_Frame(map_enchanted_road_pictures[MAP_ROAD_NORTH_WEST], enchanted_road_frame);
                            Draw_Picture(draw_x, draw_y, map_enchanted_road_pictures[MAP_ROAD_NORTH_WEST]);
                        }
                    }
                }
            }
            draw_x += MAP_SQUARE_WIDTH;
        }
        draw_y += MAP_SQUARE_HEIGHT;
    }
}

/*
 * Draws the unit shown on each square of the map window, as Fill_Map_View_Squares chose it in
 * map_view_squares; cities' and nodes' entries there (1000 up) are skipped. A 3-wide window
 * (Redraw_Map_Around_Square's block) reads the grid from where (map_x, map_y) lies in the map view;
 * any other (the map view itself, or the city screen's 5 x 5 map) from the grid's top left.
 */
void far Draw_Map_Units(int screen_x, int screen_y, int width, int height, int map_x, int map_y)
{
    int row;
    int draw_x;
    int draw_y;
    int unit;
    int row_offset;
    register int col_offset;
    register int col;

    if (width == 3) {
        col_offset = map_x - map_view_x;
        if (col_offset < 0)
            col_offset += MAP_WIDTH;
        if (col_offset >= MAP_WIDTH)
            col_offset -= MAP_WIDTH;
        row_offset = map_y - map_view_y;
    } else {
        col_offset = 0;
        row_offset = 0;
    }
    draw_y = screen_y;
    for (row = 0; row < height; row++) {
        draw_x = screen_x;
        for (col = 0; col < width; col++) {
            unit = map_view_squares[row + row_offset][col + col_offset];
            if (unit != -1 && unit < MAP_VIEW_CITY) {
                Draw_Unit_With_Banner(draw_x, draw_y, unit, DRAW_UNIT_ON_MAP);
            } else {
            }
            draw_x += MAP_SQUARE_WIDTH;
        }
        draw_y += MAP_SQUARE_HEIGHT;
    }
}

/*
 * Builds the minimap in the picture at segment picture: width x height squares from (map_x, map_y)
 * on plane, a pixel each, explored terrain and cities in their owners' colors; show_mark marks
 * square (mark_x, mark_y) in white.
 */
void far Build_Minimap(int map_x, int map_y, int plane, int picture, int width, int height, int mark_x,
                   int mark_y, int show_mark)
{
    int col;
    int row;
    int x;
    int tile;
    int y;
    int city;
    int owner;
    int tile_base;
    char (far *explored)[MAP_WIDTH];
    unsigned (far *terrain)[MAP_WIDTH];
    unsigned char far *pixels;
    register int pixel_x;
    int pixel_y;

    /* Myrror's tiles follow Arcanus's NUM_TERRAINS in terrain_minimap_colors. */
    if (plane == PLANE_ARCANUS)
        tile_base = 0;
    else
        tile_base = NUM_TERRAINS;
    explored = square_explored[plane];
    terrain = square_terrain[plane];
    /* The pixels, column by column, start a paragraph on, after the picture's header. */
    pixels = Segment_To_Far_Pointer(picture + 1);
    Create_Filled_Bitmap(width, height, picture, 1);
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            y = row + map_y;
            x = col + map_x;
            if (x < 0)
                x += MAP_WIDTH;
            if (x >= MAP_WIDTH)
                x -= MAP_WIDTH;
            if (y >= 0 && y < MAP_HEIGHT && explored[y][x] != 0) {
                tile = terrain[y][x] + tile_base;
                pixels[col * height + row] = terrain_minimap_colors[tile];
            }
        }
    }
    for (city = 0; city < city_count; city++) {
        if (city_list[city].plane != plane)
            continue;
        pixel_x = city_list[city].x;
        pixel_y = city_list[city].y;
        if (explored[pixel_y][pixel_x] == 0)
            continue;
        pixel_x = pixel_x - map_x;
        if (pixel_x < 0)
            pixel_x += MAP_WIDTH;
        pixel_y = pixel_y - map_y;
        if (pixel_y >= 0 && pixel_y < height && pixel_x >= 0 && pixel_x < width) {
            owner = city_list[city].owner;
            if (owner == PLAYER_NEUTRAL)
                pixels[pixel_x * height + pixel_y] = neutral_minimap_color;
            else
                pixels[pixel_x * height + pixel_y] = banner_minimap_colors[wizard_records[owner].banner];
        }
    }
    if (show_mark != 0) {
        pixel_x = mark_x - map_x;
        pixel_y = mark_y - map_y;
        if (pixel_x < 0)
            pixel_x += MAP_WIDTH;
        if (pixel_x >= MAP_WIDTH)
            pixel_x -= MAP_WIDTH;
        /* BUG: with the map view near the bottom of the map and the active group near its top,
           Draw_Group_Blink marks the group in the minimap's blank band below the map, not
           leaving it unmarked as off the minimap. The map does not wrap north to south, but the
           mark's row is wrapped by 40 as if it did. The second wrap changes x, not y, harmlessly:
           a row of 40 or more fails the test below. */
        if (pixel_y < 0)
            pixel_y += MAP_HEIGHT;
        if (pixel_y >= MAP_HEIGHT)
            pixel_x -= MAP_HEIGHT;
        if (pixel_y >= 0 && pixel_y < height && pixel_x >= 0 && pixel_x < width)
            pixels[pixel_x * height + pixel_y] = 15;
    }
}

/*
 * Builds the Cartographer's map of plane for Draw_Cartographer_Map, 4 x 4 gray pixels a square, in
 * the space block at segment buffer_seg: a 256-byte gray map of the palette at buffer_seg:0, then at
 * buffer_seg + 0x10 the 240 x 160 bitmap, sampled from each explored square's terrain picture, with
 * unexplored squares and the unexplored edges of partly explored ones black (color 0).
 */
void far Build_Cartographer_Map(int plane, int buffer_seg)
{
    int ems_page;
    int tile;
    int last_ems_page;
    unsigned palette_offset;
    unsigned pixel_offset;
    unsigned y;
    int picture_seg;
    int gray;
    int explored;
    int color;
    int map_seg;
    char far *palette;          /* DAC levels, 0-63 */
    unsigned char far *gray_map;
    register unsigned x;

    map_seg = buffer_seg + 0x10;
    Create_Blank_Bitmap(MAP_WIDTH * 4, MAP_HEIGHT * 4, map_seg);
    palette = Segment_To_Far_Pointer(palette_seg);
    gray_map = Segment_To_Far_Pointer(buffer_seg);
    /* The gray map: each of the 256 colors of palette_seg (DAC levels 0-63, red, green, blue) to
       one of the 32 grays 0xE0-0xFF, by (r + g + b / 2) / 5; colors 0x66 and 0x67 to color 0. */
    color = 0;
    for (palette_offset = 0; palette_offset < NUM_COLORS * 3; color++, palette_offset += 3) {
        if (color == 0x66)
            gray_map[color] = 0;
        else if (color == 0x67)
            gray_map[color] = 0;
        else {
            gray = palette[palette_offset] + palette[palette_offset + 1]
                 + (palette[palette_offset + 2] >> 1);
            gray_map[color] = gray / 5 + 0xE0;
        }
    }
    /* pixel_offset walks buffer_seg:0x110, the map's pixels: 4 rows (bytes) a square down, 4 columns
       of 160 bytes a square across, 0x1E0 after the 0xA0 that the 40 squares down add. */
    last_ems_page = -1;
    pixel_offset = 0x110;
    for (x = 0; x < MAP_WIDTH; pixel_offset += 0x1E0, x++) {
        for (y = 0; y < MAP_HEIGHT; pixel_offset += 4, y++) {
            /* An if, not a continue: BCC first sizes a continue's jump short, which moves the
               pad byte before the switch table below. */
            if (square_explored[plane][y][x] != 0) {
                /* BUG: Myrror's Cartographer map is shaded from Arcanus's pictures of its tiles, not
                   Myrror's. Unlike Draw_Map_Terrain and Build_Minimap, this adds no NUM_TERRAINS to the
                   tile on Myrror. */
                tile = square_terrain[plane][y][x];
                ems_page = 0;       /* a dead store of the original's */
                ems_page = terrain_picture_table[tile][0];
                terrain_picture_idx = terrain_picture_table[tile][1];
                if (ems_page & TERRAIN_PICTURE_ANIMATED) {
                    terrain_picture_idx += terrain_frame;
                    ems_page = ems_page & 0x7F;
                }
                /* Assembly: register work in drawing code, 89/01 encodings (ASSEMBLY.md). */
                /* The picture's segment in the EMS page frame, emm_page_frame + index * 24, as in
                   Draw_Map_Terrain. */
                _AX = terrain_picture_idx;
                asm {
                    mov bx, ax
                    shl ax, 1
                    add ax, bx
                    shl ax, 1
                    shl ax, 1
                    shl ax, 1
                    add ax, emm_page_frame
                }
                picture_seg = _AX;
                /* Map the tile's four EMS logical pages into the page frame (every time:
                   last_ems_page stays -1). */
                if (last_ems_page != ems_page)
                    EMM_Map_Four_Pages_Multiple(ems_page, terrain_ems_handle);
                /* Assembly: DS switched, sampling the tile's picture with stosb (ASSEMBLY.md). */
                /* Samples pixels 0, 5, 10 and 15 of columns 0, 5, 10 and 15 of the 20 x 18 tile
                   (18 bytes a column), through the gray map, into the square's 4 x 4 block. */
                asm {
                    /* DS:0 = the tile's pixels, a paragraph past its header; ES = buffer_seg,
                       both the gray map (ES:BX, BH kept 0) and the map's pixels (ES:DI) */
                    push es
                    push ds
                    push di
                    mov di, pixel_offset
                    mov ax, picture_seg
                    mov bx, buffer_seg
                    inc ax
                    mov ds, ax
                    mov es, bx
                    mov bx, 0
                    /* Tile column 0 into the block's column 0 */
                    mov bl, ds:[0]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[5]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x0A]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x0F]
                    mov al, es:[bx]
                    stosb
                    /* Tile column 5 into the block's column 1: 160 bytes on, less the 4 stored */
                    add di, 0x9C
                    mov bl, ds:[0x5A]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x5F]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x64]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x69]
                    mov al, es:[bx]
                    stosb
                    /* Tile column 10 into the block's column 2 */
                    add di, 0x9C
                    mov bl, ds:[0xB4]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0xB9]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0xBE]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0xC3]
                    mov al, es:[bx]
                    stosb
                    /* Tile column 15 into the block's column 3 */
                    add di, 0x9C
                    mov bl, ds:[0x10E]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x113]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x118]
                    mov al, es:[bx]
                    stosb
                    mov bl, ds:[0x11D]
                    mov al, es:[bx]
                    stosb
                    /* Back to the C code's DS, DI and ES */
                    pop di
                    pop ds
                    pop es
                }
            }
        }
    }
    /* Clear the unexplored edges. pixel_offset now counts from map_seg, whose pixels start at
       map_seg:0x10, so the block's pixel (column i, row j) is at map_seg:pixel_offset + 0x10 +
       i * 0xA0 + j: its top row 0x10, 0xB0, 0x150, 0x1F0, its bottom row 0x13, 0xB3, 0x153,
       0x1F3, its left column 0x10-0x13 and its right column 0x1F0-0x1F3. */
    pixel_offset = 0;
    for (x = 0; x < MAP_WIDTH; pixel_offset += 0x1E0, x++) {
        for (y = 0; y < MAP_HEIGHT; pixel_offset += 4, y++) {
            explored = square_explored[plane][y][x];
            if (explored == 0)
                continue;
            if (explored == SQUARE_EXPLORED_FULLY)
                continue;
            /* Assembly: ES saved around far writes (ASSEMBLY.md). */
            /* Each case points ES:DI at the square's block (map_seg:pixel_offset) and stores
               color 0 (AL) in the pixels of the sides and corners that this explored value leaves
               unexplored, an inner pixel rounding the corner where two sides meet. */
            switch (explored) {
            case EXPLORED_SW:  /* top and right sides, inner pixel (2, 1) */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x10], al
                asm mov es:[di+0xB0], al
                asm mov es:[di+0x150], al
                asm mov es:[di+0x1F0], al
                asm mov es:[di+0x1F1], al
                asm mov es:[di+0x1F2], al
                asm mov es:[di+0x1F3], al
                asm mov es:[di+0x151], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_NW:  /* bottom and right sides, inner pixel (2, 2) */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x13], al
                asm mov es:[di+0xB3], al
                asm mov es:[di+0x153], al
                asm mov es:[di+0x1F0], al
                asm mov es:[di+0x1F1], al
                asm mov es:[di+0x1F2], al
                asm mov es:[di+0x1F3], al
                asm mov es:[di+0x152], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_WEST:  /* right side */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x1F0], al
                asm mov es:[di+0x1F1], al
                asm mov es:[di+0x1F2], al
                asm mov es:[di+0x1F3], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_NE:  /* left and bottom sides, inner pixel (1, 2) */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x10], al
                asm mov es:[di+0x11], al
                asm mov es:[di+0x12], al
                asm mov es:[di+0x13], al
                asm mov es:[di+0xB3], al
                asm mov es:[di+0x153], al
                asm mov es:[di+0x1F3], al
                asm mov es:[di+0xB2], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_SW_NE:  /* bottom left and top right corners */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x13], al
                asm mov es:[di+0x1F0], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_NORTH:  /* bottom side */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x13], al
                asm mov es:[di+0xB3], al
                asm mov es:[di+0x153], al
                asm mov es:[di+0x1F3], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_ALL_BUT_SE:  /* bottom right corner */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x1F3], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_SE:  /* left and top sides, inner pixel (1, 1) */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x10], al
                asm mov es:[di+0x11], al
                asm mov es:[di+0x12], al
                asm mov es:[di+0x13], al
                asm mov es:[di+0xB0], al
                asm mov es:[di+0x150], al
                asm mov es:[di+0x1F0], al
                asm mov es:[di+0xB1], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_SOUTH:  /* top side */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x10], al
                asm mov es:[di+0xB0], al
                asm mov es:[di+0x150], al
                asm mov es:[di+0x1F0], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_NW_SE:  /* top left and bottom right corners */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x10], al
                asm mov es:[di+0x1F3], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_ALL_BUT_NE:  /* bottom left corner */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x13], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_EAST:  /* left side */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x10], al
                asm mov es:[di+0x11], al
                asm mov es:[di+0x12], al
                asm mov es:[di+0x13], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_ALL_BUT_NW:  /* top left corner */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x10], al
                asm pop di
                asm pop es
                break;
            case EXPLORED_ALL_BUT_SW:  /* top right corner */
                asm push es
                asm push di
                asm mov al, 0
                asm mov di, pixel_offset
                asm mov bx, map_seg
                asm mov es, bx
                asm mov es:[di+0x1F0], al
                asm pop di
                asm pop es
                break;
            }
        }
    }
}

/*
 * Returns 1 if square (x, y) of the plane is ocean or shore, else 0: its square_terrain tile, mod
 * 0x2FA (one plane's tiles), in 0-0xA1 but for tile 1 (Grasslands), 0xC5-0xE8, 0x1C4-0x1D3 or
 * 0x1D9-0x259. x does not wrap round the map; world generation tests its squares with it.
 * Changed in CP 1.60 (W565FEAT): in WIZARDS.EXE, where nothing calls it, its bytes hold part of
 * Draw_Map_Terrain's new code.
 */
int far Square_Is_Ocean_Or_Shore(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_GRASSLANDS_5)
        return 0;
    if (tile < TERRAIN_GRASSLANDS)
        return 1;
    if (tile > TERRAIN_LAST_RIVER && tile < TERRAIN_FIRST_RIVER_2)
        return 1;
    if (tile > TERRAIN_LAST_DESERT_EDGE && tile < TERRAIN_FIRST_RIVER_3)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_3 && tile < TERRAIN_FIRST_TUNDRA_EDGE)
        return 1;
    return 0;
}
