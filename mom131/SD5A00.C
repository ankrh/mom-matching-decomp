/*
 * FUN_D5A00: calls FUN_F2B08, then passes its three arguments on to FUN_D89F0.
 * FUN_D5A1B: draws the 21x22 combat_map tile map (f_0 terrain, f_1324/f_56A overlays, f_14F2 pictures,
 *   tile_spell_animation marker), then the mouse_tile_cursor_picture/active_tile_cursor_picture cursors, steps the animation counters, calls FUN_D612C.
 * FUN_D612C: draws the combat_draw_entries entries in combat_draw_order order by f_0C (1: figure_pictures shape, f_18/f_16 picture
 *   hit_pictures; 0: f_04 with f_06; 4: Reset_Combat_Tile_EMM_Space), then 3 (missile_frame)/2, then Screen_To_Combat_X_And_Offset/Screen_To_Combat_Y_And_Offset.
 * FUN_D65A6: fills the 20 entries of figure_hit_frames with FUN_0FFA8(4) - 1 each.
 * FUN_D65CA: adds an FUN_D82A8 entry for each of the combat_map->f_E70 points f_E72/f_F3A/f_1002.
 * FUN_D663D: adds an FUN_D82A8 entry for each of the combat_map->f_E70 points f_10CC/f_1194, its
 *   third argument taken from terrain_feature_pictures by f_1002.
 * FUN_D66B0: adds the FUN_D82A8 entry of the picture combat_map->f_14F2 (1..12) selects, the f_14F4
 *   pictures f_1536 if f_14F2 is 2 or 3, then the FUN_D690F/FUN_D6F42/FUN_D73F6 entries.
 * FUN_D690F: adds FUN_D82A8 entries for the 12 slots placed by Combat_Square_To_Screen (0..6 if its argument is
 *   0, 7..11 if it is 1), from wall_rise_pictures with wall_spell_frame, or else from combat_city_walls_pictures[city_walls_style] by combat_map->f_1558.
 * FUN_D6F42: adds FUN_D82A8 entries for the 14 slots placed by Combat_Square_To_Screen (0..6 if its argument is
 *   0, 7..13 if it is 1), from wall_rise_pictures with wall_spell_frame if wall_rise_kind is 2, or else from combat_wall_of_darkness_pictures with wall_frame.
 * FUN_D73F6: as FUN_D6F42, but from wall_rise_pictures with wall_spell_frame if wall_rise_kind is 1, or else from combat_wall_of_fire_pictures.
 * FUN_D78AA: adds an FUN_D82A8 entry of picture vortex_picture (frame (vortex_frame + i) mod its frame count)
 *   for each of the num_vortexes vortexes records, f_08/8 of the way from point f_00/f_02 to f_04/f_06.
 * FUN_D79CA: adds an FUN_D82A8 entry for figure index of count (1..8), step/8 of the way from one
 *   tile to another, facing their direction (0..7), its frame stepped in figure_hit_frames (+10 for side 1).
 * FUN_D7D7F: adds an FUN_D82A8 entry of picture combat_spell_pictures[pic] (frame combat_spell_frame), step/8 of the way
 *   from one tile to another.
 * Clear_Combat_Draw_List: empties the combat draw list, resetting combat_draw_order to 0..255.
 * FUN_D7E43: calls Reset_Figure_EMM_Space(n), loads entry 2 of emm_page_frame + n * 0x38 (+0x200 if n is odd), and
 *   draws its picture [frame] with FUN_13D2C(c) and FUN_13BBB into work_picture_buf, then Set_Banner_Colors/FUN_7BD5E.
 * FUN_D7ED5: adds an FUN_D82A8 entry of picture missile_pictures[f_08][f_0C] for each of the num_combat_missiles combat_missiles
 *   records, f_0A% of the way from f_00/f_02 to f_04/f_06, plus |f_0A - 50| / 4 on y if f_08 is 1/4/5.
 * Get_Combat_Figure_Position: stores in *x and *y where figure figure_idx of a unit of num_figures (1..8) figures stands on its square.
 * FUN_D82A8: fills entry num_combat_draw_entries of combat_draw_entries from its 13 arguments, sets its sort key f_1A from the
 *   Screen_To_Combat_X_And_Offset/Screen_To_Combat_Y_And_Offset results, sorts it in with Sort_Combat_Draw_Entry and counts it (error past 256).
 * Sort_Combat_Draw_Entry: sorts the new combat draw entry into combat_draw_order by its sort_key, before the first entry
 *   whose key is not below its own; one that sorts last keeps its place.
 * FUN_D85F0: does nothing (an empty routine nothing calls).
 * FUN_D85F5: for each battle_units unit with f_34 0, draws its emm_page_frame picture as FUN_D7E43 does, facing
 *   f_44/f_46 to f_48/f_4A, in a walk_frame..defender_melee_frame colour, work_picture_buf from figure_pictures[f_0E], restoring work_picture_buf.
 * FUN_D887C: does nothing (an empty routine, called as a combat ends).
 */
#include "MOM.H"
int tilexxx_emm_handle;
int figurex_emm_handle;
char g_CF9E[2];
int combat_enchanted_road; /* 1 if the battle's square has an enchanted road: road_pictures 14-27 */
int wall_rise_pictures[13]; /* WALLRISE frames by wall section; the 14th of Wall of Fire's or Darkness's falls in hit_pictures[0] */
int hit_pictures[7]; /* [hit_severity] 1-5, CMBTCITY 24-28 */
int combat_spell_pictures[8]; /* CHRIVER 16-23, by Set_Combat_Spell_Effect's first combat_spells bit (7 Web) */
int terrain_feature_pictures[5]; /* terrain file entries 53-57 */
int terrain_decoration_pictures[5]; /* [decoration_kinds], terrain file entries 48-52 */
int arcanus_river_pictures[12]; /* [tile - 0x38] */
int myrror_river_pictures[12]; /* [tile - 0x38] */
int road_pictures[28]; /* [enchanted * 14 + (bit 0 clear) * 7 + connection], connections by roads bits 0x02-0x40 */
int arcanus_ocean_pictures[4]; /* [tile - 0x30] */
int myrror_ocean_pictures[4]; /* [tile - 0x30] */
int flying_fortress_pictures[4]; /* [0] the cloud under a Flying Fortress city; also drawn for tiles 0x34-0x37 */
int floating_island_picture;
int mud_picture;
int combat_sorcery_node_picture;
int combat_nature_node_picture;
int combat_chaos_node_pictures[8]; /* [frame % 8] */
int combat_chaos_node_still_picture; /* CHRIVER 32, loaded as a ninth combat_chaos_node_pictures entry */
int combat_wall_of_darkness_pictures[14]; /* by wall section */
int combat_wall_of_fire_pictures[14]; /* by wall section */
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
int *combat_path_from_cells; /* [y * 21 + x] cell the cheapest path comes from; after Mark_Combat_Reach 1 in reach, else 0 */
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
int missile_pictures[15][8]; /* [combat_missiles picture][facing], CMBMAGIC 0-119 */
int g_D27C;
int wall_rise_kind; /* 0 city walls (Wall of Stone), 1 Wall of Fire, 2 Wall of Darkness */
unsigned char combat_draw_order[256]; /* combat_draw_entries indexes in sort_key order */
int city_walls_style = 0; /* CITYWALL set of 12: 1 on Myrror, 0 on Arcanus deserts and mountains */
int wall_frame_toggle = 0; /* 0 or 1, flipped each frame; wall_frame steps when 0 */
char g_7072[2] = {1, 0};
int wall_frame = 0; /* 0-3 */
int road_frame = 0; /* 0-4 */
int water_frame = 0; /* 0-4 */
int mud_frame = 0; /* 0-4 */
char g_707C[2] = {0, 0};
int node_frame = 0; /* 0-7 */
int tile_cursor_frame = 0; /* 0-2 */
int g_7082 = 0;
int g_7084 = 0;
int missile_frame = 0; /* 0-2 in flight, 4 on arrival */
int vortex_frame = 0; /* 0-5 */
int tile_spell_frame = 0;
char g_708C[2] = {0, 0};
int tile_spell_animating = 0; /* 1 while tile_spell_animation plays at tile_spell_x, tile_spell_y */
int combat_spell_frame = 0; /* counts frames, back to 0 past 30000 */
int walk_frame_falling = 0; /* 0 while walk_frame counts up, 1 while it counts down */
int walk_frame = 0; /* 0-2, up and down */
int animated_unit_frame = 0; /* 0-2 */
int attacker_melee_frame = 1; /* 1 or 3, flipped each frame */
int defender_melee_frame = 3; /* 1 or 3, opposite attacker_melee_frame */
int skip_combat_map_build = 0; /* nonzero: FUN_D89F0 skips building the combat map with FUN_D8FC8 */

void far FUN_D5A00(int a, int b, int c)
{
    FUN_F2B08();
    FUN_D89F0(a, b, c);
}

void far FUN_D5A1B(void)
{
    int j;
    int a;
    int b;
    int x;
    int y;
    int col;
    int row;
    int f;
    int e;
    unsigned char flags;
    register int i;
    register int t;

    Restore_Back_Page_From_Page_2();
    FUN_D85F5();
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, 319, 163);
    for (i = 0; i < 22; i++) {
        a = i / 2;
        b = (i + 1) / 2 + 9;
        for (j = 0; j < 11; j++) {
            col = a + j;
            row = b - j;
            x = j * 32 - (i & 1) * 16;
            y = i * 8 - 8;
            if (col >= 0 && col < 21 && row >= 0 && row < 22) {
                if (combat_map->mud[row][col] != 0) {
                    FUN_13D2C(mud_picture, (col + row + mud_frame) % 8);
                    FUN_13A01(x, y, mud_picture);
                } else {
                    t = combat_map->tiles[row][col];
                    if (t >= 0x38) {
                        if (combat_map->plane == 0) {
                            FUN_13D2C(arcanus_river_pictures[t - 0x38], water_frame);
                            FUN_13A01(x, y, arcanus_river_pictures[t - 0x38]);
                        } else {
                            FUN_13D2C(myrror_river_pictures[t - 0x38], water_frame);
                            FUN_13A01(x, y, myrror_river_pictures[t - 0x38]);
                        }
                    } else if (t >= 0x30 && t < 0x34) {
                        if (combat_map->plane == 0) {
                            FUN_13D2C(arcanus_ocean_pictures[t - 0x30], water_frame);
                            FUN_13A01(x, y, arcanus_ocean_pictures[t - 0x30]);
                        } else {
                            FUN_13D2C(myrror_ocean_pictures[t - 0x30], water_frame);
                            FUN_13A01(x, y, myrror_ocean_pictures[t - 0x30]);
                        }
                    } else if (t >= 0x34 && t < 0x38) {
                        FUN_13D2C(flying_fortress_pictures[t - 0x34], water_frame);
                        FUN_13A01(x, y, flying_fortress_pictures[t - 0x34]);
                    }
                    if (combat_map->structure == 9 && col == 6 && row == 11) {
                        Combat_Square_To_Screen(6, 11, 0, 0, &x, &y);
                        x -= 46;
                        y -= 15;
                        FUN_13D2C(combat_sorcery_node_picture, node_frame);
                        FUN_13A01(x, y, combat_sorcery_node_picture);
                        x += 46;
                        y += 15;
                    }
                    if (combat_map->structure == 10 && col == 6 && row == 11) {
                        Combat_Square_To_Screen(6, 11, 0, 0, &x, &y);
                        x -= 10;
                        y -= 2;
                        FUN_13913(x, y, combat_chaos_node_pictures[node_frame % 8]);
                        x += 10;
                        y += 2;
                    }
                    flags = combat_map->roads[row][col];
                    if (flags != 0) {
                        if ((flags & 0x80) && (flags & 1)) {
                            FUN_13D2C(floating_island_picture, road_frame);
                            FUN_13A01(x - 32, y - 48, floating_island_picture);
                        } else {
                            if (combat_enchanted_road == 1) {
                                f = 14;
                            } else {
                                f = 0;
                            }
                            if (flags & 1) {
                                e = 0;
                            } else {
                                e = 7;
                            }
                            if (flags & 2) {
                                FUN_13D2C(road_pictures[f + e], road_frame);
                                FUN_13A01(x, y, road_pictures[f + e]);
                            }
                            if (flags & 4) {
                                FUN_13D2C(road_pictures[f + e + 1], road_frame);
                                FUN_13A01(x, y, road_pictures[f + e + 1]);
                            }
                            if (flags & 8) {
                                FUN_13D2C(road_pictures[f + e + 2], road_frame);
                                FUN_13A01(x, y, road_pictures[f + e + 2]);
                            }
                            if (flags & 0x10) {
                                FUN_13D2C(road_pictures[f + e + 3], road_frame);
                                FUN_13A01(x, y, road_pictures[f + e + 3]);
                            }
                            if (flags & 0x20) {
                                FUN_13D2C(road_pictures[f + e + 4], road_frame);
                                FUN_13A01(x, y, road_pictures[f + e + 4]);
                            }
                            if (flags & 0x40) {
                                FUN_13D2C(road_pictures[f + e + 5], road_frame);
                                FUN_13A01(x, y, road_pictures[f + e + 5]);
                            }
                        }
                    }
                    if (combat_map->structure == 1 && col == 6 && row == 11) {
                        FUN_13A01(x, y, combat_outpost_ground_picture);
                    }
                    if ((combat_map->structure == 2 || combat_map->structure == 3) && col == 8 && row == 13) {
                        if (combat_map->city_enchantments[8] != 0) {
                            FUN_13A01(x - 48, y - 48, flying_fortress_pictures[0]);
                        } else {
                            FUN_13A01(x - 48, y - 48, combat_city_ground_picture);
                        }
                    }
                    if (tile_spell_animating == 1 && tile_spell_x == col && tile_spell_y == row) {
                        FUN_13D2C(tile_spell_animation, tile_spell_frame);
                        FUN_13A01(x, y - 18, tile_spell_animation);
                    }
                }
            }
        }
    }
    for (i = 0; i < 22; i++) {
        a = i / 2;
        b = (i + 1) / 2 + 9;
        for (j = 0; j < 11; j++) {
            col = a + j;
            row = b - j;
            x = j * 32 - (i & 1) * 16;
            y = i * 8 - 8;
            if (mouse_tile_shown == 1 && col == mouse_tile_x && row == mouse_tile_y) {
                FUN_13D2C(mouse_tile_cursor_picture, tile_cursor_frame);
                FUN_13A01(x, y, mouse_tile_cursor_picture);
            }
            if (active_tile_shown == 1 && col == active_tile_x && row == active_tile_y) {
                FUN_13D2C(active_tile_cursor_picture, tile_cursor_frame);
                FUN_13A01(x, y, active_tile_cursor_picture);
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
    FUN_D612C();
    Reset_Window();
}
void far FUN_D612C(void)
{
    int dy;
    int dx;
    int x0;
    int y0;
    int x1;
    int y1;
    register int n;
    register int i;

    for (i = 0; i < num_combat_draw_entries; i++) {
        n = combat_draw_order[i];
        if (combat_draw_entries[n].kind == 1) {
            if (combat_draw_entries[n].hit_severity != 0) {
                if (combat_draw_entries[n].hit_frame != 3) {
                    FUN_1530B(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                              figure_pictures[combat_draw_entries[n].picture]);
                    if (combat_draw_entries[n].hit_frame >= 0) {
                        FUN_13D2C(hit_pictures[combat_draw_entries[n].hit_severity], combat_draw_entries[n].hit_frame);
                        dy = 11;
                        dx = 3;
                        FUN_13A01(combat_draw_entries[n].x - dx, combat_draw_entries[n].y - dy,
                                  hit_pictures[combat_draw_entries[n].hit_severity]);
                    }
                }
            } else {
                FUN_1530B(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                          figure_pictures[combat_draw_entries[n].picture]);
            }
        } else if (combat_draw_entries[n].kind == 0) {
            FUN_13D2C(combat_draw_entries[n].picture, combat_draw_entries[n].frame);
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        } else if (combat_draw_entries[n].kind == 4) {
            Reset_Combat_Tile_EMM_Space();
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        }
    }
    for (i = 0; i < num_combat_draw_entries; i++) {
        n = combat_draw_order[i];
        if (combat_draw_entries[n].kind == 3) {
            FUN_13D2C(combat_draw_entries[n].picture, missile_frame);
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        } else if (combat_draw_entries[n].kind == 2) {
            FUN_13D2C(combat_draw_entries[n].picture, (combat_spell_frame + i) % 8);
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        }
    }
    Screen_To_Combat_X_And_Offset(Get_Pointer_X(), Get_Pointer_Y(), &x0, &x1);
    Screen_To_Combat_Y_And_Offset(Get_Pointer_X(), Get_Pointer_Y(), &y0, &y1);
}

void far FUN_D65A6(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        figure_hit_frames[i] = FUN_0FFA8(4) - 1;
    }
}
void far FUN_D65CA(void)
{
    int i;

    for (i = 0; i < combat_map->num_decorations; i++) {
        FUN_D82A8(combat_map->decoration_x[i], combat_map->decoration_y[i], terrain_decoration_pictures[combat_map->decoration_kinds[i]], 8, 13, 0, 4,
                  0, 0, 0, 0, 0, 0);
    }
}
void far FUN_D663D(void)
{
    int i;

    for (i = 0; i < combat_map->num_decorations; i++) {
        FUN_D82A8(combat_map->feature_x[i], combat_map->feature_y[i], terrain_feature_pictures[combat_map->decoration_kinds[i]], 6, 12, 0, 4,
                  0, 0, 0, 0, 0, 0);
    }
}

void far FUN_D66B0(void)
{
    int x;
    int y;
    register int pic;
    register int i;

    if (combat_map->structure != 0) {
        Combat_Square_To_Screen(6, 11, 0, 0, &x, &y);
        switch (combat_map->structure) {
        case 1:
            pic = combat_outpost_picture;
            break;
        case 2:
            pic = 0;
            break;
        case 3:
            pic = combat_fortress_picture;
            break;
        case 4:
            pic = combat_ruins_picture;
            break;
        case 5:
            pic = combat_tower_picture;
            break;
        case 6:
            pic = combat_cave_picture;
            break;
        case 7:
            pic = combat_ancient_temple_picture;
            break;
        case 8:
            pic = combat_abandoned_keep_picture;
            break;
        case 9:
            pic = 0;
            break;
        case 10:
            pic = 0;
            break;
        case 11:
            pic = combat_nature_node_picture;
            break;
        case 12:
            pic = combat_fallen_temple_picture;
            break;
        }
        if (pic != 0) {
            if (combat_map->structure == 11) {
                FUN_D82A8(x, y, pic, 16, 15, 0, 0, 0, 0, 0, 0, 0, 0);
            } else {
                FUN_D82A8(x, y, pic, 15, FUN_13DE7(pic) - 21, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    if (combat_map->structure == 2 || combat_map->structure == 3) {
        for (i = 0; i < combat_map->num_houses; i++) {
            Combat_Square_To_Screen(combat_map->house_x[i], combat_map->house_y[i], 0, 0, &x, &y);
            y += 2;
            FUN_D82A8(x, y, combat_map->house_pictures[i], FUN_13DD3(combat_map->house_pictures[i]) / 2,
                      FUN_13DE7(combat_map->house_pictures[i]) - 14, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    if (combat_map->city_walls == 1) {
        FUN_D690F(0);
    }
    if (combat_map->wall_of_darkness == 1) {
        FUN_D6F42(0);
    }
    if (combat_map->wall_of_fire == 1) {
        FUN_D73F6(0);
    }
    if (combat_map->wall_of_fire == 1) {
        FUN_D73F6(1);
    }
    if (combat_map->wall_of_darkness == 1) {
        FUN_D6F42(1);
    }
    if (combat_map->city_walls == 1) {
        FUN_D690F(1);
    }
}
void far FUN_D690F(int all)
{
    int x;
    int y;
    int i;

    for (i = 0; i < 1 && all == 0; i++) {
        Combat_Square_To_Screen(5, i + 10, 0, 0, &x, &y);
        y++;
        x++;
        if (wall_rise_kind == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 15, 18, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[i][0] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], FUN_13DD3(combat_city_walls_pictures[city_walls_style][i]) / 2, 18, 0,
                          0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[i][0] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], FUN_13DD3(combat_city_walls_pictures[city_walls_style][i]) / 2, 18, 1,
                          0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 1; i < 4 && all == 0; i++) {
        Combat_Square_To_Screen(5, i + 10, 0, 0, &x, &y);
        x++;
        if (i > 0) {
            y++;
        }
        if (wall_rise_kind == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[i][0] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 17, 17, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[i][0] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 17, 17, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 4; i < 7 && all == 0; i++) {
        Combat_Square_To_Screen(i + 2, 10, 0, 0, &x, &y);
        x++;
        if (wall_rise_kind == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[0][i - 3] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 17, 17, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[0][i - 3] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 17, 17, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 7; i < 10 && all == 1; i++) {
        Combat_Square_To_Screen(i - 1, 13, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[3][i - 6] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 16, 30, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[3][i - 6] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 16, 30, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 10; i < 12 && all == 1; i++) {
        Combat_Square_To_Screen(8, i + 1, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[i - 9][3] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 16, 30, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[i - 9][3] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[city_walls_style][i], 16, 30, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}
/* placeholder: keeps Get_Combat_Figure_Position at an odd offset, as in the executable */
void far FUN_D6F42(int all)
{
    int x;
    int y;
    int i;

    for (i = 0; i < 1 && all == 0; i++) {
        Combat_Square_To_Screen(5, i + 10, 0, 0, &x, &y);
        y++;
        x++;
        if (wall_rise_kind == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 15, 19, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], FUN_13DD3(combat_wall_of_darkness_pictures[i]) / 2, 19, wall_frame, 0, 0, 0, 0, 0, 0,
                      0);
        }
    }
    for (i = 1; i < 4 && all == 0; i++) {
        Combat_Square_To_Screen(5, i + 10, 0, 0, &x, &y);
        x++;
        if (i > 0) {
            y++;
        }
        if (wall_rise_kind == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 18, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 17, 18, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 4; i < 7 && all == 0; i++) {
        Combat_Square_To_Screen(i + 2, 10, 0, 0, &x, &y);
        x++;
        if (wall_rise_kind == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 17, 17, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 7; i < 10 && all == 1; i++) {
        Combat_Square_To_Screen(i - 1, 13, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 29, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 10; i < 12 && all == 1; i++) {
        Combat_Square_To_Screen(8, i + 1, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 29, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 12; i < 13 && all == 1; i++) {
        Combat_Square_To_Screen(5, 13, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 30, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 13; i < 14 && all == 1; i++) {
        Combat_Square_To_Screen(8, 10, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 30, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}
void far FUN_D73F6(int all)
{
    int x;
    int y;
    int i;

    for (i = 0; i < 1 && all == 0; i++) {
        Combat_Square_To_Screen(5, i + 10, 0, 0, &x, &y);
        y++;
        x++;
        if (wall_rise_kind == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 15, 19, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], FUN_13DD3(combat_wall_of_fire_pictures[i]) / 2, 19, wall_frame, 0, 0, 0, 0, 0, 0,
                      0);
        }
    }
    for (i = 1; i < 4 && all == 0; i++) {
        Combat_Square_To_Screen(5, i + 10, 0, 0, &x, &y);
        x++;
        if (i > 0) {
            y++;
        }
        if (wall_rise_kind == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 18, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 17, 18, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 4; i < 7 && all == 0; i++) {
        Combat_Square_To_Screen(i + 2, 10, 0, 0, &x, &y);
        x++;
        if (wall_rise_kind == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 17, 17, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 7; i < 10 && all == 1; i++) {
        Combat_Square_To_Screen(i - 1, 13, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 29, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 10; i < 12 && all == 1; i++) {
        Combat_Square_To_Screen(8, i + 1, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 29, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 12; i < 13 && all == 1; i++) {
        Combat_Square_To_Screen(5, 13, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 30, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 13; i < 14 && all == 1; i++) {
        Combat_Square_To_Screen(8, 10, 0, 0, &x, &y);
        y += 14;
        if (wall_rise_kind == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 30, wall_frame, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}
void far FUN_D78AA(void)
{
    int x;
    int y;
    int x1;
    int x2;
    int y1;
    int y2;
    register int i;

    for (i = 0; i < num_vortexes; i++) {
        Combat_Square_To_Screen(vortexes[i].x, vortexes[i].y, 0, 0, &x1, &y1);
        Combat_Square_To_Screen(vortexes[i].prev_x, vortexes[i].prev_y, 0, 0, &x2, &y2);
        y1 += 8;
        y2 += 8;
        x = vortexes[i].move_frame * (x2 - x1) / 8 + x1;
        y = vortexes[i].move_frame * (y2 - y1) / 8 + y1;
        FUN_D82A8(x, y, vortex_picture, 13, 25, (vortex_frame + i) % FUN_13DBE(vortex_picture), 0, 0, 0, 0, 0, 0, 0);
    }
}

void far FUN_D79CA(int pic, int fx, int fy, int tx, int ty, int step, int index, int count,
                   int h, int j, int m, int d, int limit, int side)
{
    int x1;
    int x2;
    int x;
    int y1;
    int y2;
    int y;
    int dy;
    int k;
    int dir;
    int frame;
    register int sx;
    register int dx;

    sx = index;
    Combat_Square_To_Screen(fx, fy, 0, 0, &x1, &y1);
    Combat_Square_To_Screen(tx, ty, 0, 0, &x2, &y2);
    switch (count) {
    case 1:
        dx = 1;
        dy = 8;
        break;
    case 2:
        if (sx == 0) {
            dx = -7;
        } else {
            dx = 7;
        }
        dy = 9;
        break;
    case 3:
        if (sx == 0) {
            dx = 0;
            dy = 4;
        } else {
            if (sx == 1) {
                dx = -6;
            } else {
                dx = 7;
            }
            dy = 10;
        }
        break;
    case 4:
        if (sx == 0) {
            dx = 1;
            dy = 4;
        } else if (sx == 1) {
            dx = -7;
            dy = 8;
        } else if (sx == 2) {
            dx = 8;
            dy = 8;
        } else {
            dx = 1;
            dy = 11;
        }
        break;
    case 5:
        if (sx == 0) {
            dx = 1;
            dy = 4;
        } else if (sx == 1) {
            dx = -7;
            dy = 8;
        } else if (sx == 2) {
            dx = 1;
            dy = 8;
        } else if (sx == 3) {
            dx = 8;
            dy = 8;
        } else {
            dx = 1;
            dy = 11;
        }
        break;
    case 6:
        if (sx == 0) {
            dx = 1;
            dy = 4;
        } else if (sx == 1) {
            dx = 4;
            dy = 7;
        } else if (sx == 2) {
            dx = -8;
            dy = 8;
        } else if (sx == 3) {
            dx = 9;
            dy = 8;
        } else if (sx == 4) {
            dx = -3;
            dy = 9;
        } else {
            dx = 1;
            dy = 11;
        }
        break;
    case 7:
        if (sx == 0) {
            dx = 1;
            dy = 4;
        } else if (sx == 1) {
            dx = 6;
            dy = 6;
        } else if (sx == 2) {
            dx = -8;
            dy = 8;
        } else if (sx == 3) {
            dx = 1;
            dy = 8;
        } else if (sx == 4) {
            dx = 10;
            dy = 8;
        } else {
            if (sx == 5) {
                dx = -3;
            } else {
                dx = 1;
            }
            dy = 11;
        }
        break;
    case 8:
        if (sx == 0) {
            dx = 1;
            dy = 4;
        } else if (sx == 1) {
            dx = 6;
            dy = 6;
        } else if (sx == 2) {
            dx = -2;
            dy = 7;
        } else if (sx == 3) {
            dx = -8;
            dy = 8;
        } else if (sx == 4) {
            dx = 10;
            dy = 8;
        } else if (sx == 5) {
            dx = 3;
            dy = 9;
        } else {
            if (sx == 6) {
                dx = -3;
            } else {
                dx = 1;
            }
            dy = 11;
        }
        break;
    }
    if (fx > tx) {
        if (fy > ty) {
            dir = 0;
        } else if (fy < ty) {
            dir = 6;
        } else {
            dir = 7;
        }
    } else if (fx < tx) {
        if (fy > ty) {
            dir = 2;
        } else if (fy < ty) {
            dir = 4;
        } else {
            dir = 3;
        }
    } else {
        if (fy > ty) {
            dir = 1;
        } else if (fy < ty) {
            dir = 5;
        } else {
            dir = 2;
        }
    }
    x = (x2 - x1) * step / 8 + x1 + dx;
    y = (y2 - y1) * step / 8 + y1 + dy;
    if (m > 0 && sx < limit) {
        if (side == 0) {
            k = figure_hit_frames[sx];
            figure_hit_frames[sx]++;
            if (figure_hit_frames[sx] > 5) {
                figure_hit_frames[sx] = 5;
            }
        } else {
            k = figure_hit_frames[sx + 10];
            figure_hit_frames[sx + 10]++;
            if (figure_hit_frames[sx + 10] > 5) {
                figure_hit_frames[sx + 10] = 5;
            }
        }
        k -= 2;
        frame = k;
        if (limit - 1 == sx && frame == 3) {
            frame = 2;
        }
    } else {
        frame = 0;
        m = 0;
    }
    FUN_D82A8(x, y, pic, 13, 23, d, 1, h, dir, j, m, d, frame);
}
/* placeholder: its odd length keeps Get_Combat_Figure_Position at an odd offset after FUN_D690F's odd length */
void far FUN_D7D7F(int fx, int fy, int tx, int ty, int step, int pic)
{
    int x1;
    int x2;
    int x;
    int y1;
    int y2;
    int y;
    register int s;

    s = step;
    Combat_Square_To_Screen(fx, fy, 0, 0, &x1, &y1);
    Combat_Square_To_Screen(tx, ty, 0, 0, &x2, &y2);
    x = (x2 - x1) * s / 8 + x1;
    y = (y2 - y1) * s / 8 + y1;
    FUN_D82A8(x, y, combat_spell_pictures[pic], 13, 15, combat_spell_frame, 2, 0, 0, 0, 0, 0, 0);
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
void far FUN_D7E43(int n, int frame, int a, int b, int c)
{
    int handle;
    int far *pictures;
    register int offset;

    if ((n & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += n * 0x38;
    Reset_Figure_EMM_Space(n);
    handle = FUN_07D1E(emm_page_frame + offset, 2);
    pictures = Segment_To_Far_Pointer(handle);
    FUN_13D2C(pictures[frame], c);
    FUN_13BBB(pictures[frame], work_picture_buf);
    Set_Banner_Colors(a);
    FUN_7BD5E(b);
}
void far FUN_D7ED5(void)
{
    int x;
    int y;
    int h;
    register int i;

    for (i = 0; i < num_combat_missiles; i++) {
        x = (int)((long)(combat_missiles[i].target_x - combat_missiles[i].start_x) * combat_missiles[i].progress / 100) + combat_missiles[i].start_x;
        y = (int)((long)(combat_missiles[i].target_y - combat_missiles[i].start_y) * combat_missiles[i].progress / 100) + combat_missiles[i].start_y;
        if (combat_missiles[i].picture == 1 || combat_missiles[i].picture == 4 || combat_missiles[i].picture == 5) {
            h = (combat_missiles[i].progress - 50) / 2 / 2;
        } else {
            h = 0;
        }
        if (h < 0) {
            h = -h;
        }
        FUN_D82A8(x, y + h, missile_pictures[combat_missiles[i].picture][combat_missiles[i].facing], 14, 22, 0, 3, 0, 0, 0, 0, 0,
                  0);
    }
}
/* Stores in *x and *y where figure figure_idx of a unit of num_figures (1..8) figures stands, in
   pixels from its square's position. */
void far Get_Combat_Figure_Position(int num_figures, int figure_idx, int *x, int *y)
{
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

void far FUN_D82A8(int a, int b, int c, int f, int e, int d, int g, int h, int i, int j,
                   int m, int k, int l)
{
    int x0;
    int y0;
    int x1;
    int y1;

    if (num_combat_draw_entries > 256) {
        FUN_07689("E1");
    }
    combat_draw_entries[num_combat_draw_entries].x = a;
    combat_draw_entries[num_combat_draw_entries].y = b;
    combat_draw_entries[num_combat_draw_entries].picture = c;
    combat_draw_entries[num_combat_draw_entries].frame = d;
    combat_draw_entries[num_combat_draw_entries].anchor_x = f;
    combat_draw_entries[num_combat_draw_entries].anchor_y = e;
    combat_draw_entries[num_combat_draw_entries].kind = g;
    combat_draw_entries[num_combat_draw_entries].owner = h;
    combat_draw_entries[num_combat_draw_entries].facing = i;
    combat_draw_entries[num_combat_draw_entries].enchantment_outline = j;
    combat_draw_entries[num_combat_draw_entries].moving = k;
    combat_draw_entries[num_combat_draw_entries].hit_frame = l;
    combat_draw_entries[num_combat_draw_entries].hit_severity = m;
    Screen_To_Combat_X_And_Offset(a, b, &x0, &x1);
    Screen_To_Combat_Y_And_Offset(a, b, &y0, &y1);
    combat_draw_entries[num_combat_draw_entries].sort_key = (long)y0 * 8000 + (long)x0 * 320 + ((long)y1 << 4) + x1;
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
    for (pos = 0; pos < num_combat_draw_entries && combat_draw_entries[combat_draw_order[pos]].sort_key < sort_key; pos++) {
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
    register int offset; /* paragraphs into the mapped pages: idx * 0x38, + half a page if idx is odd */

    first_page = figure_pictures_idx * 3 / 2;
    if ((figure_pictures_idx & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += figure_pictures_idx * 0x38;
    EMM_Map_Four_Pages_Multiple(first_page, figurex_emm_handle);
    Far_Poke_Word(emm_page_frame + offset, 4, 0x12FA);
    Far_Poke_Word(emm_page_frame + offset, 6, 0x4ECF);
    Far_Poke_Word(emm_page_frame + offset, 8, 0x637);
    Far_Poke_Word(emm_page_frame + offset, 10, 1);
}
/* Maps the TILEXXX EMM pages, which hold the combat terrain tiles, and makes the 0xBFF-paragraph
   space there empty again: its header gets the space signature and only itself used. */
void far Reset_Combat_Tile_EMM_Space(void)
{
    EMM_Map_Four_Pages_Multiple(0, tilexxx_emm_handle);
    Far_Poke_Word(emm_page_frame, 4, 0x12FA);
    Far_Poke_Word(emm_page_frame, 6, 0x4ECF);
    Far_Poke_Word(emm_page_frame, 8, 0xBFF);
    Far_Poke_Word(emm_page_frame, 10, 1);
}
/* Does nothing, and nothing calls it: a stub. */
void far FUN_D85F0(void)
{
}
void far FUN_D85F5(void)
{
    int fx;
    int tx;
    int fy;
    int ty;
    int handle;
    int offset;
    int far *pictures;
    int n;
    int a;
    int b;
    int color;
    int c;
    int saved;
    register int i;
    register int dir;

    saved = work_picture_buf;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status != 0) {
            continue;
        }
        n = battle_units[i].figure_pictures_idx;
        a = battle_units[i].owner;
        b = battle_units[i].enchantment_outline;
        c = battle_units[i].picture_effect;
        if (battle_units[i].always_animated == 1) {
            color = animated_unit_frame;
        } else if (battle_units[i].moving == 1) {
            color = battle_units[i].f_62 == 1 ? animated_unit_frame : walk_frame;
        } else {
            color = 1;
        }
        if (battle_units[i].melee_animation != 0) {
            color = battle_units[i].melee_animation == 1 ? attacker_melee_frame : defender_melee_frame;
        }
        fx = battle_units[i].x;
        fy = battle_units[i].y;
        tx = battle_units[i].facing_x;
        ty = battle_units[i].facing_y;
        if (fx > tx) {
            if (fy > ty) {
                dir = 0;
            } else if (fy < ty) {
                dir = 6;
            } else {
                dir = 7;
            }
        } else if (fx < tx) {
            if (fy > ty) {
                dir = 2;
            } else if (fy < ty) {
                dir = 4;
            } else {
                dir = 3;
            }
        } else {
            if (fy > ty) {
                dir = 1;
            } else if (fy < ty) {
                dir = 5;
            } else {
                dir = 2;
            }
        }
        Reset_Figure_EMM_Space(n);
        if ((n & 1) == 0) {
            offset = 0;
        } else {
            offset = 0x200;
        }
        offset += n * 0x38;
        handle = FUN_07D1E(emm_page_frame + offset, 2);
        pictures = Segment_To_Far_Pointer(handle);
        FUN_13D2C(pictures[dir], color);
        work_picture_buf = figure_pictures[battle_units[i].figure_pictures_idx];
        FUN_13BBB(pictures[dir], work_picture_buf);
        Set_Banner_Colors(a);
        FUN_7BD5E(b);
        FUN_7B90E(c);
        Highlight_Mouse_Battle_Unit(i);
    }
    work_picture_buf = saved;
}
/* Does nothing: a stub, called once as a combat ends. */
void far FUN_D887C(void)
{
}










