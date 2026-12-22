/*
 * None of these routines programs a port, an interrupt or DOS itself, so the file needs no number
 * of HARDWARE.INC. Draw_Map_Terrain and Build_Cartographer_Map read the terrain tiles' pictures out of the EMS page
 * frame (segment emm_page_frame), after EMM_Map_Four_Pages_Multiple has mapped the tile's four logical pages into it, in
 * inline assembly; the other routines are the game's own logic.
 *
 * The far routines take their arguments in C order on the stack: after push bp; mov bp, sp the
 * first is at [bp+6], the next at [bp+8] and so on. Each may change AX, BX, CX, DX, ES and the
 * flags, as Borland's convention allows, and keeps SI, DI, DS and BP.
 */
#include "MOM.H"
int saved_map_y;
int saved_map_x;
int saved_map_redraw_countdown;
int redraw_all_squares;         /* 1 draws every square of the map window, 0 only animated tiles */
int warped_node_picture;
int scratch_picture;         /* segment of a 70-paragraph picture, copied and recoloured before drawing */
int wild_game_overlay_picture;         /* drawn over wild_game_picture where square_terrain_specials has bit 0x10 */
int nightshade_picture;
int wild_game_picture;
int g_CB68;
int corruption_picture;
int g_CB6C;
int terrain_special_pictures[10];     /* by square_terrain_specials low nibble, 1-9; [0] unused */
int node_aura_pictures[6];      /* by banner */
int g_CB8E;
int warped_node_buf;         /* segment of a 24-paragraph (20 x 18) picture */
int unit_banner_pictures[7];      /* by banner, 5 the neutral player */
int enchanted_road_n_picture;
int enchanted_road_ne_picture;
int enchanted_road_e_picture;
int enchanted_road_se_picture;
int enchanted_road_s_picture;
int enchanted_road_sw_picture;
int enchanted_road_w_picture;
int enchanted_road_nw_picture;
int g_CBB0;
int road_n_picture;
int road_ne_picture;
int road_e_picture;
int road_se_picture;
int road_s_picture;
int road_sw_picture[1];      /* also read as the lair pictures, [lair type 4-10] in cave_picture-fallen_temple_picture */
int road_w_picture;
int road_nw_picture;
int g_CBC2;
int cave_picture;
int dungeon_picture;
int ancient_temple_picture;
int abandoned_keep_picture;
int monster_lair_picture;
int ancient_ruins_picture;
int fallen_temple_picture;
char g_CBD2[2];
int tower_picture;         /* a tower no wizard has cleared */
int owned_tower_picture;         /* a cleared tower, recoloured to its owner's banner */
int walled_city_picture;         /* chosen when the city's City Walls entry is nonzero; frames by population */
int unwalled_city_picture;
char g_CBDC[38];
int unexplored_edge_pictures[16];     /* by square_explored value 1-14; [0] and [15] unused */
unsigned char (far *terrain_picture_table)[2];     /* per tile: [0] first of its 4 EMS logical pages, bit 0x80 animated; [1] its picture's index there */
int terrain_picture_idx;         /* the tile being drawn's picture index in its EMS pages */
int terrain_ems_handle;
char g_CC2A[4];
int terrain_frame = 0;     /* 0-3 */
int enchanted_road_frame = 0;     /* 0-5 */
int node_aura_frame = 0;     /* 0-29999; a square's frame is (this + square) % 6 */
char g_6FFA[2] = {0, 0};
int animation_toggle = 0;     /* 0 or 1; the animation counters advance when it turns 0 */
int last_map_x = -1;    /* -1 forgets it, so that the next draw redraws every square */
int last_map_y = -1;
int map_redraw_countdown = 2;     /* calls left that redraw every square after the window moves */
int debug_landmasses = 0;     /* 1 prints each square's landmass and x over the map */
char g_7006[4] = {0, 0, 0, 0};
unsigned char banner_minimap_colors[6] = {171, 216, 205, 201, 210, 50};   /* by banner */
unsigned char neutral_minimap_color = 50;
unsigned char banner_city_colors[7][5] = {"`abcd", "HIJKL", {205, 206, 207, 208, 209}, {201, 165, 203, 166, 45}, {209, 210, 211, 212, 213}, {29, 29, 28, 28, 27}, {29, 29, 28, 28, 27}};     /* by banner: 5 shades, each colour + 1 */
signed char warped_node_offsets[20] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};     /* -1..1 each */
long warped_node_seed = 0xF9F9B;     /* kept apart from the game's own random seed */

/*
 * Reset_Map_Draw: forgets the map window's last position, so that the next FUN_D2525 redraws every square.
 */
void far Reset_Map_Draw(void)
{
    last_map_x = -1;
    last_map_y = -1;
}

/*
 * Save_Map_Draw_State: saves the map window's last position and redraw countdown for Restore_Map_Draw_State, then forgets
 * the last x, so that the next FUN_D2525 (of a small window drawn over the map) redraws every square.
 */
void far Save_Map_Draw_State(void)
{
    saved_map_x = last_map_x;
    saved_map_y = last_map_y;
    saved_map_redraw_countdown = map_redraw_countdown;
    last_map_x = -1;
}

/*
 * Restore_Map_Draw_State: restores the map window's last position and redraw countdown that Save_Map_Draw_State saved.
 */
void far Restore_Map_Draw_State(void)
{
    last_map_x = saved_map_x;
    last_map_y = saved_map_y;
    map_redraw_countdown = saved_map_redraw_countdown;
}

/*
 * FUN_D2525: game logic. Draws the map window, w x h squares of 20 x 18 pixels whose top left
 * square is (x0, y0) on plane, at screen position (scr_x, scr_y), one layer per routine: terrain
 * (Draw_Map_Terrain), terrain specials (FUN_D330B), the square flags of square_flags and square_terrain_specials (FUN_D3182),
 * roads (FUN_D3452), cities (FUN_D2954), fortresses (FUN_D2BC3), lairs (FUN_D2D04), units
 * (FUN_D3724), node auras (FUN_D2E21) and the edges of unexplored land (FUN_D2877); then it
 * advances the animation counters (Advance_Map_Animation).
 * redraw_all_squares tells the terrain layers whether to redraw every square (1) or only animated ones (0):
 * every square in the call that moves the window and in the call after it, by the countdown
 * map_redraw_countdown.
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D2525(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    if (x0 != last_map_x || y0 != last_map_y) {
        redraw_all_squares = 1;
        map_redraw_countdown = 1;
    } else {
        map_redraw_countdown--;
        if (map_redraw_countdown < 0)
            redraw_all_squares = 0;
        else
            redraw_all_squares = 1;
    }
    last_map_x = x0;
    last_map_y = y0;
    Draw_Map_Terrain(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D330B(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D3182(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D3452(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D2954(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D2BC3(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D2D04(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D3724(scr_x, scr_y, w, h, x0, y0);
    FUN_D2E21(scr_x, scr_y, w, h, x0, y0, plane);
    FUN_D2877(scr_x, scr_y, w, h, x0, y0, plane);
    Advance_Map_Animation();
}

/*
 * Draws the terrain of the map window, width x height squares from (map_x, map_y) on plane at
 * (screen_x, screen_y): each explored square's tile picture out of EMS (only animated tiles unless
 * redraw_all_squares), each unexplored one black; debug_landmasses also prints landmass and x.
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
    register int draw_x;

    /* Myrror's tiles follow Arcanus's 0x2FA in terrain_picture_table. */
    if (plane == 0)
        tile_base = 0;
    else
        tile_base = 0x2FA;
    draw_y = screen_y;
    last_ems_page = -1;
    for (y = map_y; y < map_y + height; draw_y += 18, y++) {
        draw_x = screen_x;
        for (x = map_x; x < map_x + width; draw_x += 20, x++) {
            if (x >= 60)
                wrapped_x = x - 60;
            else
                wrapped_x = x;
            if (square_explored[plane][y][wrapped_x] != 0) {
                tile = square_terrain[plane][y][wrapped_x] + tile_base;
                ems_page = 0;       /* a dead store of the original's */
                ems_page = terrain_picture_table[tile][0];
                terrain_picture_idx = terrain_picture_table[tile][1];
                if (ems_page & 0x80) {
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
                VGA_Fill_Rectangle(draw_x, draw_y, draw_x + 19, draw_y + 17, 0);
            }
            if (debug_landmasses != 0) {
                Map_AI_Tables();
                ((void (far *)(int, int))Set_Font)(0, 0);
                Draw_Number(draw_x, draw_y + 12, square_landmass[map_plane][y][wrapped_x]);
                ((void (far *)(int, int))Set_Font)(0, 2);
                Draw_Number(draw_x, draw_y, wrapped_x);
            }
        }
    }
}

/*
 * Advance_Map_Animation: every second call (animation_toggle), advances the map's animation frames: terrain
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
 * FUN_D2877: game logic. Draws the edges of unexplored land over the map window: for each square
 * whose square_explored value t is 1-14 (0 unexplored, 15 fully explored), the edge picture unexplored_edge_pictures[t] at
 * 20 x 18 pixel steps, skipping squares of tiles that do not animate unless redraw_all_squares asks for every
 * square.
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D2877(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int t;
    int wx;
    int tile;
    int sy;
    int sx;
    int x;
    int y;

    sy = scr_y;
    for (y = y0; y < y0 + h; y++) {
        sx = scr_x;
        for (x = x0; x < x0 + w; x++) {
            if (x >= 60)
                wx = x - 60;
            else
                wx = x;
            tile = square_terrain[plane][y][wx];
            if (redraw_all_squares == 1 || (terrain_picture_table[tile][0] & 0x80)) {
                t = (unsigned char)square_explored[plane][y][wx];
                if (t != 0 && t != 15)
                    Draw_Picture(sx, sy, unexplored_edge_pictures[t]);
            }
            sx += 20;
        }
        sy += 18;
    }
}

/*
 * FUN_D2954: game logic. Draws the cities (city_list records) on explored squares in or touching the
 * map window: picture walled_city_picture or unwalled_city_picture (by the record's byte 0x42) at size frame (f_14 - 1) / 4,
 * at most 4, copied to scratch_picture with colours 0xD6-0xDA recoloured to the owner's banner colours
 * (from 0x33 for the neutral owner 5, else banner_city_colors by wizard_records[owner].f_16), 6 pixels up and left of
 * the square. First calls Set_Window with one of two screen rectangles, by cur_screen.
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D2954(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int x;
    int y;
    int kind;
    int pic;
    int sx;
    int sy;
    int frame;
    int i;
    int j;

    if (cur_screen == 0)
        Set_Window(0xD7, 4, 0x1C6, 0xB7);
    else
        Set_Window(0, 0x14, 0xEF, 0xC7);
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane != plane)
            continue;
        x = city_list[i].x;
        y = city_list[i].y;
        if (square_explored[plane][y][x] == 0)
            continue;
        x = x - x0;
        if (x < 0)
            x += 60;
        y = y - y0;
        if (y + 1 >= 0 && y - 1 < h && x + 1 >= 0 && x - 1 < w) {
            kind = city_list[i].owner;
            sx = x * 20 + scr_x - 6;
            sy = y * 18 + scr_y - 6;
            if (kind == 5) {
                if (city_list[i].buildings[0x42 - 0x1F])
                    pic = walled_city_picture;
                else
                    pic = unwalled_city_picture;
                frame = (city_list[i].population - 1) / 4;
                if (frame > 4)
                    frame = 4;
                Set_Picture_Frame(pic, frame);
                Draw_Picture_To_Bitmap(pic, scratch_picture);
                for (j = 0; j < 5; j++)
                    Replace_Bitmap_Color(scratch_picture, j + 0xD6, j + 0x33);
            } else {
                if (city_list[i].buildings[0x42 - 0x1F])
                    pic = walled_city_picture;
                else
                    pic = unwalled_city_picture;
                frame = (city_list[i].population - 1) / 4;
                if (frame > 4)
                    frame = 4;
                Set_Picture_Frame(pic, frame);
                Draw_Picture_To_Bitmap(pic, scratch_picture);
                for (j = 0; j < 5; j++)
                    Replace_Bitmap_Color(scratch_picture, j + 0xD6, banner_city_colors[wizard_records[kind].banner][j] - 1);
            }
            Draw_Bitmap_Clipped(sx, sy, scratch_picture);
        }
    }
}

/*
 * FUN_D2BC3: game logic. Draws the wizards' fortresses (the 6 tower_sites records) on explored squares
 * in the map window: picture tower_picture for owner -1, else owned_tower_picture with colours 0xE0-0xE4 recoloured
 * to the owner's banner colour (wizard_records[owner].f_16 * 5 + 0xAA), through scratch_picture.
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D2BC3(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int i;
    int x;
    int y;
    int kind;
    int j;
    int sx;
    int sy;

    for (i = 0; i < 6; i++) {
        x = tower_sites[i].x;
        y = tower_sites[i].y;
        if (square_explored[plane][y][x] == 0)
            continue;
        x = x - x0;
        if (x < 0)
            x += 60;
        y = y - y0;
        if (y >= 0 && y < h && x >= 0 && x < w) {
            kind = tower_sites[i].owner;
            sx = x * 20 + scr_x;
            sy = y * 18 + scr_y;
            if (kind == -1) {
                Draw_Picture_To_Bitmap(tower_picture, scratch_picture);
            } else {
                Draw_Picture_To_Bitmap(owned_tower_picture, scratch_picture);
                for (j = 0; j < 5; j++)
                    Replace_Bitmap_Color(scratch_picture, j + 0xE0, wizard_records[kind].banner * 5 + 0xAA);
            }
            Draw_Bitmap(sx, sy, scratch_picture);
        }
    }
}

/*
 * FUN_D2D04: game logic. Draws the lairs (the 0x66 lair_sites records) that are active (f_03 == 1),
 * of a kind above 3 (f_04) and on explored squares in the map window, as picture road_sw_picture[f_04].
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D2D04(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int i;
    int x;
    int y;
    int sx;
    int sy;

    for (i = 0; i < 0x66; i++) {
        if (lair_sites[i].plane != plane)
            continue;
        if (lair_sites[i].active != 1)
            continue;
        if (lair_sites[i].type <= 3)
            continue;
        x = lair_sites[i].x;
        y = lair_sites[i].y;
        if (square_explored[plane][y][x] != 0) {
            x = x - x0;
            if (x < 0)
                x += 60;
            y = y - y0;
            if (y >= 0 && y < h && x >= 0 && x < w) {
                sx = x * 20 + scr_x;
                sy = y * 18 + scr_y;
                Draw_Picture(sx, sy, road_sw_picture[lair_sites[i].type]);
            }
        }
    }
}

/*
 * FUN_D2E21: game logic. Draws the nodes (the 30 magic_nodes records) that have an owner, while show_node_owners
 * is 1: each of a node's f_04 aura squares (f_05[j], f_19[j]) that is explored and in the map
 * window as the owner's aura picture node_aura_pictures[wizard_records[owner].f_16] at frame (node_aura_frame + j) % 6. A
 * warped node (f_2E bit 0) also gets, on its first square, picture warped_node_picture distorted through
 * warped_node_buf by the 20 offsets of warped_node_offsets, which drift by -1..1 under the random seed warped_node_seed kept
 * apart from the game's own.
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D2E21(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int x;
    int y;
    int i;
    int owner;
    int j;
    int n;
    int pic;
    int k;
    int sx;
    int sy;
    int v;
    long saved;

    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].plane != plane)
            continue;
        owner = magic_nodes[i].owner;
        if (owner == -1)
            continue;
        if (show_node_owners != 1)
            continue;
        pic = node_aura_pictures[wizard_records[owner].banner];
        n = magic_nodes[i].power;
        for (j = 0; j < magic_nodes[i].power; j++) {
            x = magic_nodes[i].aura_x[j];
            y = magic_nodes[i].aura_y[j];
            if (square_explored[plane][y][x] != 0) {
                x = x - x0;
                if (x < 0)
                    x += 60;
                y = y - y0;
                if (y >= 0 && y < h && x >= 0 && x < w) {
                    sx = x * 20 + scr_x;
                    sy = y * 18 + scr_y;
                    Set_Picture_Frame(pic, (node_aura_frame + j) % 6);
                    Draw_Picture(sx, sy, pic);
                }
            }
        }
        if ((magic_nodes[i].f_2E & 1) > 0) {
            x = magic_nodes[i].aura_x[0];
            y = magic_nodes[i].aura_y[0];
            if (square_explored[plane][y][x] == 0)
                continue;
            x = x - x0;
            if (x < 0)
                x += 60;
            y = y - y0;
            if (y >= 0 && y < h && x >= 0 && x < w) {
                sx = x * 20 + scr_x;
                sy = y * 18 + scr_y;
                Set_Picture_Frame(warped_node_picture, 0);
                Draw_Picture_To_Bitmap(warped_node_picture, scratch_picture);
                Set_Picture_Frame(warped_node_picture, 0);
                Copy_Screen_Rectangle_To_Bitmap(sx, sy, sx + 0x13, sy + 0x11, warped_node_buf);
                if (terrain_frame >= 0) {
                    warped_node_seed = Get_Random_Seed();
                    for (k = 0; k < 20; k++) {
                        v = warped_node_offsets[k];
                        if (Roll_Die(4) == 1)
                            v++;
                        if (Roll_Die(4) == 1)
                            v--;
                        if (v < -1)
                            v = -1;
                        if (v > 1)
                            v = 1;
                        warped_node_offsets[k] = v;
                    }
                }
                saved = Get_Random_Seed();
                Set_Random_Seed(warped_node_seed);
                Dissolve_Bitmap(warped_node_buf, 0x32);
                Set_Random_Seed(saved);
                Shift_Bitmap_Rows(warped_node_offsets, warped_node_buf);
                Shift_Bitmap_Columns(warped_node_offsets, warped_node_buf);
                Mask_Bitmap(0, 0, warped_node_buf, scratch_picture);
                Draw_Bitmap(sx, sy, warped_node_buf);
            }
        }
    }
}

/*
 * FUN_D3182: game logic. Draws the square flags over each explored square of the map window:
 * corruption_picture for square_flags bit 0x20; for square_terrain_specials bit 0x40, unless a city (city_list record) stands there,
 * wild_game_picture and, with bit 0x10 too, wild_game_overlay_picture; and nightshade_picture for square_terrain_specials bit 0x80.
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D3182(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int wx;
    int x;
    int sy;
    int sx;
    int found;
    char a;
    char b;
    register int y;
    register int i;

    sy = scr_y;
    for (y = y0; y < y0 + h; y++) {
        sx = scr_x;
        for (x = x0; x < x0 + w; x++) {
            if (x >= 60)
                wx = x - 60;
            else
                wx = x;
            if (square_explored[plane][y][wx] != 0) {
                a = square_flags[plane][y][wx];
                if (a & 0x20)
                    Draw_Picture(sx, sy, corruption_picture);
                b = square_terrain_specials[plane][y][wx];
                if (b & 0x40) {
                    found = 0;
                    for (i = 0; i < city_count; i++) {
                        if (city_list[i].x == wx && city_list[i].y == y
                            && city_list[i].plane == plane)
                            found = 1;
                    }
                    if (found == 0) {
                        Draw_Picture(sx, sy, wild_game_picture);
                        if (b & 0x10)
                            Draw_Picture(sx, sy, wild_game_overlay_picture);
                    }
                }
                if (b & 0x80)
                    Draw_Picture(sx, sy, nightshade_picture);
            }
            sx += 20;
        }
        sy += 18;
    }
}

/*
 * FUN_D330B: game logic. Draws the terrain specials: on each explored square of the map window
 * whose square_terrain_specials low nibble t is not 0 and where no city (city_list record) stands, picture terrain_special_pictures[t].
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D330B(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int wx;
    int found;
    int y;
    int sy;
    int sx;
    int t;
    unsigned char far *row8;
    char far *row0;
    register int i;
    register int x;

    sy = scr_y;
    for (y = y0; y < y0 + h; y++) {
        sx = scr_x;
        row8 = square_terrain_specials[plane][y];
        row0 = square_explored[plane][y];
        for (x = x0; x < x0 + w; x++) {
            if (x >= 60)
                wx = x - 60;
            else
                wx = x;
            if (row0[wx] != 0) {
                t = row8[wx] & 0xF;
                if (t != 0) {
                    found = 0;
                    for (i = 0; i < city_count; i++) {
                        if (city_list[i].x == wx && city_list[i].y == y
                            && city_list[i].plane == plane)
                            found = 1;
                    }
                    if (found == 0)
                        Draw_Picture(sx, sy, terrain_special_pictures[t]);
                }
            }
            sx += 20;
        }
        sy += 18;
    }
}

/*
 * FUN_D3452: game logic. Draws the roads: on each explored square of the map window with a road
 * (square_flags bit 0x08), one picture for each of its 8 neighbours that also has one, road_n_picture-road_nw_picture
 * for a plain road, or enchanted_road_n_picture-enchanted_road_nw_picture at frame enchanted_road_frame for an enchanted one (bit 0x10).
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16],
 * plane [bp+18]. Returns nothing.
 */
void far FUN_D3452(int scr_x, int scr_y, int w, int h, int x0, int y0, int plane)
{
    int wx;
    int x;
    int y;
    char a;
    char b;
    char far *p;
    register int sy;
    register int sx;

    sy = scr_y;
    for (y = y0; y < y0 + h; y++) {
        sx = scr_x;
        for (x = x0; x < x0 + w; x++) {
            if (x >= 60)
                wx = x - 60;
            else
                wx = x;
            if (square_explored[plane][y][wx] != 0) {
                p = &square_flags[plane][y - 1][wx - 1];
                a = p[61] & 8;
                if (a != 0) {
                    b = p[61] & 0x10;
                    if (b == 0) {
                        if (p[1] & 8)
                            Draw_Picture(sx, sy, road_n_picture);
                        if (p[2] & 8)
                            Draw_Picture(sx, sy, road_ne_picture);
                        if (p[62] & 8)
                            Draw_Picture(sx, sy, road_e_picture);
                        if (p[122] & 8)
                            Draw_Picture(sx, sy, road_se_picture);
                        if (p[121] & 8)
                            Draw_Picture(sx, sy, road_s_picture);
                        if (p[120] & 8)
                            Draw_Picture(sx, sy, road_sw_picture[0]);
                        if (p[60] & 8)
                            Draw_Picture(sx, sy, road_w_picture);
                        if (p[0] & 8)
                            Draw_Picture(sx, sy, road_nw_picture);
                    } else {
                        if (p[1] & 8) {
                            Set_Picture_Frame(enchanted_road_n_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_n_picture);
                        }
                        if (p[2] & 8) {
                            Set_Picture_Frame(enchanted_road_ne_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_ne_picture);
                        }
                        if (p[62] & 8) {
                            Set_Picture_Frame(enchanted_road_e_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_e_picture);
                        }
                        if (p[122] & 8) {
                            Set_Picture_Frame(enchanted_road_se_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_se_picture);
                        }
                        if (p[121] & 8) {
                            Set_Picture_Frame(enchanted_road_s_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_s_picture);
                        }
                        if (p[120] & 8) {
                            Set_Picture_Frame(enchanted_road_sw_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_sw_picture);
                        }
                        if (p[60] & 8) {
                            Set_Picture_Frame(enchanted_road_w_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_w_picture);
                        }
                        if (p[0] & 8) {
                            Set_Picture_Frame(enchanted_road_nw_picture, enchanted_road_frame);
                            Draw_Picture(sx, sy, enchanted_road_nw_picture);
                        }
                    }
                }
            }
            sx += 20;
        }
        sy += 18;
    }
}


/*
 * FUN_D3724: game logic. Draws the units of the w x h map window from the map_view_squares grid of unit
 * indices, offset (when w is 3, a small window) by x0 - map_view_x, wrapped at 60, and y0 - map_view_y:
 * Draw_Unit_With_Banner(sx, sy, index, 2) for each index other than -1 and below 1000.
 * Arguments: scr_x [bp+6], scr_y [bp+8], w [bp+10], h [bp+12], x0 [bp+14], y0 [bp+16].
 * Returns nothing.
 */
void far FUN_D3724(int scr_x, int scr_y, int w, int h, int x0, int y0)
{
    int row;
    int sx;
    int sy;
    int v;
    int dy;
    register int dx;
    register int col;

    if (w == 3) {
        dx = x0 - map_view_x;
        if (dx < 0)
            dx += 60;
        if (dx >= 60)
            dx -= 60;
        dy = y0 - map_view_y;
    } else {
        dx = 0;
        dy = 0;
    }
    sy = scr_y;
    for (row = 0; row < h; row++) {
        sx = scr_x;
        for (col = 0; col < w; col++) {
            v = map_view_squares[row + dy][col + dx];
            if (v != -1 && v < 1000) {
                Draw_Unit_With_Banner(sx, sy, v, 2);
            } else {
            }
            sx += 20;
        }
        sy += 18;
    }
}

/*
 * Builds the minimap in the picture at segment picture: width x height squares from (map_x, map_y)
 * on plane, a pixel each, explored terrain and cities in their owners' colours; show_mark marks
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
    char (far *explored)[60];
    unsigned (far *terrain)[60];
    unsigned char far *pixels;
    register int pixel_x;
    register int pixel_y;

    /* Myrror's tiles follow Arcanus's 0x2FA in terrain_minimap_colors. */
    if (plane == 0)
        tile_base = 0;
    else
        tile_base = 0x2FA;
    explored = square_explored[plane];
    terrain = square_terrain[plane];
    /* The pixels, column by column, start a paragraph on, after the picture's header. */
    pixels = (unsigned char far *)Segment_To_Far_Pointer(picture + 1);
    Create_Filled_Bitmap(width, height, picture, 1);
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            y = row + map_y;
            x = col + map_x;
            if (x < 0)
                x += 60;
            if (x >= 60)
                x -= 60;
            if (y >= 0 && y < 40 && explored[y][x] != 0) {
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
            pixel_x += 60;
        pixel_y = pixel_y - map_y;
        if (pixel_y >= 0 && pixel_y < height && pixel_x >= 0 && pixel_x < width) {
            owner = city_list[city].owner;
            if (owner == 5)     /* the neutral player */
                pixels[pixel_x * height + pixel_y] = neutral_minimap_color;
            else
                pixels[pixel_x * height + pixel_y] = banner_minimap_colors[wizard_records[owner].banner];
        }
    }
    if (show_mark != 0) {
        pixel_x = mark_x - map_x;
        pixel_y = mark_y - map_y;
        if (pixel_x < 0)
            pixel_x += 60;
        if (pixel_x >= 60)
            pixel_x -= 60;
        if (pixel_y < 0)
            pixel_y += 40;
        /* The original's slip: it wraps x, not y; the bounds test below catches it. */
        if (pixel_y >= 40)
            pixel_x -= 40;
        if (pixel_y >= 0 && pixel_y < height && pixel_x >= 0 && pixel_x < width)
            pixels[pixel_x * height + pixel_y] = 15;
    }
}

/*
 * Builds the Cartographer's map of plane, 4 x 4 grey pixels a square, in the buffer at segment
 * buffer: a 256-byte grey map of the palette at buffer:0, then at buffer + 0x10 the 240 x 160
 * picture, sampled from each explored square's terrain picture, with unexplored edges black.
 */
void far Build_Cartographer_Map(int plane, int buffer)
{
    int ems_page;
    int tile;
    int last_ems_page;
    unsigned palette_offset;
    unsigned pixel_offset;
    unsigned y;
    int picture_seg;
    int grey;
    int explored;
    int color;
    int map_seg;
    char far *palette;          /* plain char, as the bytes need: DAC levels are 0-63 anyway */
    unsigned char far *grey_map;
    register unsigned x;

    map_seg = buffer + 0x10;
    Create_Blank_Bitmap(240, 160, map_seg);
    palette = (char far *)Segment_To_Far_Pointer(palette_seg);
    grey_map = (unsigned char far *)Segment_To_Far_Pointer(buffer);
    /* The grey map: each of the 256 colours of palette_seg (DAC levels 0-63, red, green, blue) to
       one of the 32 greys 0xE0-0xFF, by (r + g + b / 2) / 5; colours 0x66 and 0x67 to colour 0. */
    color = 0;
    for (palette_offset = 0; palette_offset < 0x300; color++, palette_offset += 3) {
        if (color == 0x66)
            grey_map[color] = 0;
        else if (color == 0x67)
            grey_map[color] = 0;
        else {
            grey = palette[palette_offset] + palette[palette_offset + 1]
                 + (palette[palette_offset + 2] >> 1);
            grey_map[color] = grey / 5 + 0xE0;
        }
    }
    /* pixel_offset walks buffer:0x110, the map's pixels: 4 rows (bytes) a square down, 4 columns
       of 160 bytes (0x280) a square across, 0x1E0 after the 0xA0 that the 40 squares down add. */
    last_ems_page = -1;
    pixel_offset = 0x110;
    for (x = 0; x < 60; pixel_offset += 0x1E0, x++) {
        for (y = 0; y < 40; pixel_offset += 4, y++) {
            /* An if, not a continue: BCC first sizes a continue's jump short, which moves the
               pad byte before the switch table below. */
            if (square_explored[plane][y][x] != 0) {
                tile = square_terrain[plane][y][x];
                ems_page = 0;       /* a dead store of the original's */
                ems_page = terrain_picture_table[tile][0];
                terrain_picture_idx = terrain_picture_table[tile][1];
                if (ems_page & 0x80) {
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
                   (18 bytes a column), through the grey map, into the square's 4 x 4 block. */
                asm {
                    /* DS:0 = the tile's pixels, a paragraph past its header; ES = buffer, both
                       the grey map (ES:BX, BH kept 0) and the map's pixels (ES:DI) */
                    push es
                    push ds
                    push di
                    mov di, pixel_offset
                    mov ax, picture_seg
                    mov bx, buffer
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
    for (x = 0; x < 60; pixel_offset += 0x1E0, x++) {
        for (y = 0; y < 40; pixel_offset += 4, y++) {
            explored = (unsigned char)square_explored[plane][y][x];
            /* Two tests, not one ||, which compiles shorter. */
            if (explored == 0)
                continue;
            if (explored == 15)
                continue;
            /* Assembly: ES saved around far writes (ASSEMBLY.md). */
            /* Each case points ES:DI at the square's block (map_seg:pixel_offset) and stores
               colour 0 (AL) in the pixels of the sides and corners that this explored value leaves
               unexplored, an inner pixel rounding the corner where two sides meet. */
            switch (explored) {
            case 1:     /* top and right sides, inner pixel (2, 1) */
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
            case 2:     /* bottom and right sides, inner pixel (2, 2) */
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
            case 3:     /* right side */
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
            case 4:     /* left and bottom sides, inner pixel (1, 2) */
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
            case 5:     /* bottom left and top right corners */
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
            case 6:     /* bottom side */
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
            case 7:     /* bottom right corner */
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
            case 8:     /* left and top sides, inner pixel (1, 1) */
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
            case 9:     /* top side */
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
            case 10:    /* top left and bottom right corners */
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
            case 11:    /* bottom left corner */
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
            case 12:    /* left side */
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
            case 13:    /* top left corner */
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
            case 14:    /* top right corner */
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
 * Square_Is_Ocean_Or_Shore: returns 1 if square (x, y) on plane is ocean or shore: its square_terrain tile, mod
 * 0x2FA (one plane's tiles), in 0-0xA1, 0xC5-0xE8, 0x1C4-0x1D3 or 0x1D9-0x259, but not tile 1.
 */
int far Square_Is_Ocean_Or_Shore(int x, int y, int plane)
{
    register int tile;

    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 1)
        return 0;
    if (tile < 0xA2)
        return 1;
    if (tile > 0xC4 && tile < 0xE9)
        return 1;
    if (tile > 0x1C3 && tile < 0x1D4)
        return 1;
    if (tile > 0x1D8 && tile < 0x25A)
        return 1;
    return 0;
}

