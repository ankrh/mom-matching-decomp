/*
 * FUN_D5A00: calls FUN_F2B08, then passes its three arguments on to FUN_D89F0.
 * FUN_D5A1B: draws the 21x22 combat_map tile map (f_0 terrain, f_1324/f_56A overlays, f_14F2 pictures,
 *   tile_spell_animation marker), then the g_D18A/g_D188 cursors, steps the animation counters, calls FUN_D612C.
 * FUN_D612C: draws the combat_draw_entries entries in g_D280 order by f_0C (1: g_C550 shape, f_18/f_16 picture
 *   hit_pictures; 0: f_04 with f_06; 4: FUN_D858D), then 3 (g_7086)/2, then FUN_DBA32/FUN_DBA68.
 * FUN_D65A6: fills the 20 entries of g_D160 with FUN_0FFA8(4) - 1 each.
 * FUN_D65CA: adds an FUN_D82A8 entry for each of the combat_map->f_E70 points f_E72/f_F3A/f_1002.
 * FUN_D663D: adds an FUN_D82A8 entry for each of the combat_map->f_E70 points f_10CC/f_1194, its
 *   third argument taken from terrain_feature_pictures by f_1002.
 * FUN_D66B0: adds the FUN_D82A8 entry of the picture combat_map->f_14F2 (1..12) selects, the f_14F4
 *   pictures f_1536 if f_14F2 is 2 or 3, then the FUN_D690F/FUN_D6F42/FUN_D73F6 entries.
 * FUN_D690F: adds FUN_D82A8 entries for the 12 slots placed by FUN_DB8CE (0..6 if its argument is
 *   0, 7..11 if it is 1), from wall_rise_pictures with wall_spell_frame, or else from combat_city_walls_pictures[g_706E] by combat_map->f_1558.
 * FUN_D6F42: adds FUN_D82A8 entries for the 14 slots placed by FUN_DB8CE (0..6 if its argument is
 *   0, 7..13 if it is 1), from wall_rise_pictures with wall_spell_frame if g_D27E is 2, or else from combat_wall_of_darkness_pictures with g_7074.
 * FUN_D73F6: as FUN_D6F42, but from wall_rise_pictures with wall_spell_frame if g_D27E is 1, or else from combat_wall_of_fire_pictures.
 * FUN_D78AA: adds an FUN_D82A8 entry of picture vortex_picture (frame (g_7088 + i) mod its frame count)
 *   for each of the g_D152 vortexes records, f_08/8 of the way from point f_00/f_02 to f_04/f_06.
 * FUN_D79CA: adds an FUN_D82A8 entry for figure index of count (1..8), step/8 of the way from one
 *   tile to another, facing their direction (0..7), its frame stepped in g_D160 (+10 for side 1).
 * FUN_D7D7F: adds an FUN_D82A8 entry of picture combat_spell_pictures[pic] (frame g_7090), step/8 of the way
 *   from one tile to another.
 * FUN_D7E27: clears g_D15E and sets each of the 256 bytes of g_D280 to its own index.
 * FUN_D7E43: calls FUN_D84F1(n), loads entry 2 of emm_page_frame + n * 0x38 (+0x200 if n is odd), and
 *   draws its picture [frame] with FUN_13D2C(c) and FUN_13BBB into g_998C, then FUN_7B8A0/FUN_7BD5E.
 * FUN_D7ED5: adds an FUN_D82A8 entry of picture g_D18C[f_08][f_0C] for each of the g_D158 combat_missiles
 *   records, f_0A% of the way from f_00/f_02 to f_04/f_06, plus |f_0A - 50| / 4 on y if f_08 is 1/4/5.
 * FUN_D808B: stores in *x and *y the offset of figure index of a group of count (1..8) figures.
 * FUN_D82A8: fills entry g_D15E of combat_draw_entries from its 13 arguments, sets its sort key f_1A from the
 *   FUN_DBA32/FUN_DBA68 results, sorts it in with FUN_D8466 and counts it (error past 256).
 * FUN_D8466: inserts entry g_D15E into the order list g_D280 before the first entry whose combat_draw_entries
 *   long f_1A is not below its own, shifting the rest up; returns 0 if there is no such entry.
 * FUN_D84F1: calls FUN_09720(n * 3 / 2, figurex_emm_handle), then FUN_07A7D on emm_page_frame + n * 0x38 (+0x200 if
 *   n is odd) with 4/6/8/10 and 0x12FA/0x4ECF/0x637/1.
 * FUN_D858D: calls FUN_09720(0, tilexxx_emm_handle), then FUN_07A7D on emm_page_frame with 4/6/8/10 and
 *   0x12FA/0x4ECF/0xBFF/1.
 * FUN_D85F0: does nothing (an empty routine).
 * FUN_D85F5: for each battle_units unit with f_34 0, draws its emm_page_frame picture as FUN_D7E43 does, facing
 *   f_44/f_46 to f_48/f_4A, in a g_7094..g_709A colour, g_998C from g_C550[f_0E], restoring g_998C.
 * FUN_D887C: does nothing (an empty routine).
 */
#include "MOM.H"
int tilexxx_emm_handle;
int figurex_emm_handle;
char g_CF9E[2];
int combat_enchanted_road; /* 1 if the battle's square has an enchanted road: road_pictures 14-27 */
int wall_rise_pictures[13]; /* WALLRISE frames by wall section; the 14th of Wall of Fire's or Darkness's falls in hit_pictures[0] */
int hit_pictures[7]; /* [hit_severity] 1-5, CMBTCITY 24-28 */
int combat_spell_pictures[8]; /* CHRIVER 16-23, by FUN_7BFC0's first combat_spells bit (7 Web) */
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
int combat_city_walls_pictures[3][12]; /* [g_706E][wall section]; frame 0 standing, 1 broken */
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
int *combat_path_from_cells; /* [y * 21 + x] cell the cheapest path comes from; after FUN_DC12F 1 in reach, else 0 */
unsigned char *combat_path_costs; /* [y * 21 + x] cheapest path cost so far, 0xFF unreached */
unsigned char *g_D148;
int g_D14A;
int g_D14C;
struct Combat_Vortex far *vortexes;
int g_D152;
struct Combat_Missile far *combat_missiles;
int g_D158;
struct Combat_Draw_Entry far *combat_draw_entries;
int g_D15E;
int g_D160[20];
int g_D188;
int g_D18A;
int g_D18C[15][8];
int g_D27C;
int g_D27E;
unsigned char g_D280[256];
int g_706E = 0;
int g_7070 = 0;
char g_7072[2] = {1, 0};
int g_7074 = 0;
int g_7076 = 0;
int g_7078 = 0;
int g_707A = 0;
char g_707C[2] = {0, 0};
int g_707E = 0;
int g_7080 = 0;
int g_7082 = 0;
int g_7084 = 0;
int g_7086 = 0;
int g_7088 = 0;
int g_708A = 0;
char g_708C[2] = {0, 0};
int g_708E = 0;
int g_7090 = 0;
int g_7092 = 0;
int g_7094 = 0;
int g_7096 = 0;
int g_7098 = 1;
int g_709A = 3;
int g_709C = 0;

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

    FUN_1295D();
    FUN_D85F5();
    FUN_1278A();
    FUN_0B250(0, 0, 319, 163);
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
                    FUN_13D2C(mud_picture, (col + row + g_707A) % 8);
                    FUN_13A01(x, y, mud_picture);
                } else {
                    t = combat_map->tiles[row][col];
                    if (t >= 0x38) {
                        if (combat_map->plane == 0) {
                            FUN_13D2C(arcanus_river_pictures[t - 0x38], g_7078);
                            FUN_13A01(x, y, arcanus_river_pictures[t - 0x38]);
                        } else {
                            FUN_13D2C(myrror_river_pictures[t - 0x38], g_7078);
                            FUN_13A01(x, y, myrror_river_pictures[t - 0x38]);
                        }
                    } else if (t >= 0x30 && t < 0x34) {
                        if (combat_map->plane == 0) {
                            FUN_13D2C(arcanus_ocean_pictures[t - 0x30], g_7078);
                            FUN_13A01(x, y, arcanus_ocean_pictures[t - 0x30]);
                        } else {
                            FUN_13D2C(myrror_ocean_pictures[t - 0x30], g_7078);
                            FUN_13A01(x, y, myrror_ocean_pictures[t - 0x30]);
                        }
                    } else if (t >= 0x34 && t < 0x38) {
                        FUN_13D2C(flying_fortress_pictures[t - 0x34], g_7078);
                        FUN_13A01(x, y, flying_fortress_pictures[t - 0x34]);
                    }
                    if (combat_map->structure == 9 && col == 6 && row == 11) {
                        FUN_DB8CE(6, 11, 0, 0, &x, &y);
                        x -= 46;
                        y -= 15;
                        FUN_13D2C(combat_sorcery_node_picture, g_707E);
                        FUN_13A01(x, y, combat_sorcery_node_picture);
                        x += 46;
                        y += 15;
                    }
                    if (combat_map->structure == 10 && col == 6 && row == 11) {
                        FUN_DB8CE(6, 11, 0, 0, &x, &y);
                        x -= 10;
                        y -= 2;
                        FUN_13913(x, y, combat_chaos_node_pictures[g_707E % 8]);
                        x += 10;
                        y += 2;
                    }
                    flags = combat_map->roads[row][col];
                    if (flags != 0) {
                        if ((flags & 0x80) && (flags & 1)) {
                            FUN_13D2C(floating_island_picture, g_7076);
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
                                FUN_13D2C(road_pictures[f + e], g_7076);
                                FUN_13A01(x, y, road_pictures[f + e]);
                            }
                            if (flags & 4) {
                                FUN_13D2C(road_pictures[f + e + 1], g_7076);
                                FUN_13A01(x, y, road_pictures[f + e + 1]);
                            }
                            if (flags & 8) {
                                FUN_13D2C(road_pictures[f + e + 2], g_7076);
                                FUN_13A01(x, y, road_pictures[f + e + 2]);
                            }
                            if (flags & 0x10) {
                                FUN_13D2C(road_pictures[f + e + 3], g_7076);
                                FUN_13A01(x, y, road_pictures[f + e + 3]);
                            }
                            if (flags & 0x20) {
                                FUN_13D2C(road_pictures[f + e + 4], g_7076);
                                FUN_13A01(x, y, road_pictures[f + e + 4]);
                            }
                            if (flags & 0x40) {
                                FUN_13D2C(road_pictures[f + e + 5], g_7076);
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
                    if (g_708E == 1 && g_D14C == col && g_D14A == row) {
                        FUN_13D2C(tile_spell_animation, g_708A);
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
                FUN_13D2C(g_D18A, g_7080);
                FUN_13A01(x, y, g_D18A);
            }
            if (active_tile_shown == 1 && col == active_tile_x && row == active_tile_y) {
                FUN_13D2C(g_D188, g_7080);
                FUN_13A01(x, y, g_D188);
            }
        }
    }
    g_7076 = (g_7076 + 1) % 5;
    g_7078 = (g_7078 + 1) % 5;
    g_707E = (g_707E + 1) % 8;
    if (g_7070 == 0) {
        g_7074 = (g_7074 + 1) % 4;
    }
    g_7070 = 1 - g_7070;
    g_7090++;
    if (g_7090 > 30000) {
        g_7090 = 0;
    }
    if (g_7092 == 0) {
        g_7094++;
        if (g_7094 == 3) {
            g_7092 = 1;
            g_7094 = 1;
        }
    } else {
        g_7094--;
        if (g_7094 == -1) {
            g_7092 = 0;
            g_7094 = 1;
        }
    }
    g_7096 = (g_7096 + 1) % 3;
    if (g_7098 == 1) {
        g_7098 = 3;
    } else {
        g_7098 = 1;
    }
    if (g_709A == 1) {
        g_709A = 3;
    } else {
        g_709A = 1;
    }
    FUN_D612C();
    FUN_0B2A7();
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

    for (i = 0; i < g_D15E; i++) {
        n = g_D280[i];
        if (combat_draw_entries[n].kind == 1) {
            if (combat_draw_entries[n].hit_severity != 0) {
                if (combat_draw_entries[n].hit_frame != 3) {
                    FUN_1530B(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                              g_C550[combat_draw_entries[n].picture]);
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
                          g_C550[combat_draw_entries[n].picture]);
            }
        } else if (combat_draw_entries[n].kind == 0) {
            FUN_13D2C(combat_draw_entries[n].picture, combat_draw_entries[n].frame);
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        } else if (combat_draw_entries[n].kind == 4) {
            FUN_D858D();
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        }
    }
    for (i = 0; i < g_D15E; i++) {
        n = g_D280[i];
        if (combat_draw_entries[n].kind == 3) {
            FUN_13D2C(combat_draw_entries[n].picture, g_7086);
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        } else if (combat_draw_entries[n].kind == 2) {
            FUN_13D2C(combat_draw_entries[n].picture, (g_7090 + i) % 8);
            FUN_13A01(combat_draw_entries[n].x - combat_draw_entries[n].anchor_x, combat_draw_entries[n].y - combat_draw_entries[n].anchor_y,
                      combat_draw_entries[n].picture);
        }
    }
    FUN_DBA32(FUN_187EA(), FUN_187F5(), &x0, &x1);
    FUN_DBA68(FUN_187EA(), FUN_187F5(), &y0, &y1);
}

void far FUN_D65A6(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        g_D160[i] = FUN_0FFA8(4) - 1;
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
        FUN_DB8CE(6, 11, 0, 0, &x, &y);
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
            FUN_DB8CE(combat_map->house_x[i], combat_map->house_y[i], 0, 0, &x, &y);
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
        FUN_DB8CE(5, i + 10, 0, 0, &x, &y);
        y++;
        x++;
        if (g_D27E == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 15, 18, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[i][0] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], FUN_13DD3(combat_city_walls_pictures[g_706E][i]) / 2, 18, 0,
                          0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[i][0] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], FUN_13DD3(combat_city_walls_pictures[g_706E][i]) / 2, 18, 1,
                          0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 1; i < 4 && all == 0; i++) {
        FUN_DB8CE(5, i + 10, 0, 0, &x, &y);
        x++;
        if (i > 0) {
            y++;
        }
        if (g_D27E == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[i][0] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 17, 17, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[i][0] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 17, 17, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 4; i < 7 && all == 0; i++) {
        FUN_DB8CE(i + 2, 10, 0, 0, &x, &y);
        x++;
        if (g_D27E == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[0][i - 3] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 17, 17, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[0][i - 3] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 17, 17, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 7; i < 10 && all == 1; i++) {
        FUN_DB8CE(i - 1, 13, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[3][i - 6] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 16, 30, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[3][i - 6] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 16, 30, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 10; i < 12 && all == 1; i++) {
        FUN_DB8CE(8, i + 1, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 0 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            if (combat_map->wall_sections[i - 9][3] == 1) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 16, 30, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (combat_map->wall_sections[i - 9][3] == 2) {
                FUN_D82A8(x, y, combat_city_walls_pictures[g_706E][i], 16, 30, 1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}
/* placeholder: keeps FUN_D808B at an odd offset, as in the executable */
void far FUN_D6F42(int all)
{
    int x;
    int y;
    int i;

    for (i = 0; i < 1 && all == 0; i++) {
        FUN_DB8CE(5, i + 10, 0, 0, &x, &y);
        y++;
        x++;
        if (g_D27E == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 15, 19, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], FUN_13DD3(combat_wall_of_darkness_pictures[i]) / 2, 19, g_7074, 0, 0, 0, 0, 0, 0,
                      0);
        }
    }
    for (i = 1; i < 4 && all == 0; i++) {
        FUN_DB8CE(5, i + 10, 0, 0, &x, &y);
        x++;
        if (i > 0) {
            y++;
        }
        if (g_D27E == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 18, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 17, 18, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 4; i < 7 && all == 0; i++) {
        FUN_DB8CE(i + 2, 10, 0, 0, &x, &y);
        x++;
        if (g_D27E == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 17, 17, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 7; i < 10 && all == 1; i++) {
        FUN_DB8CE(i - 1, 13, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 29, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 10; i < 12 && all == 1; i++) {
        FUN_DB8CE(8, i + 1, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 29, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 12; i < 13 && all == 1; i++) {
        FUN_DB8CE(5, 13, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 30, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 13; i < 14 && all == 1; i++) {
        FUN_DB8CE(8, 10, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 2 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_darkness_pictures[i], 16, 30, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}
void far FUN_D73F6(int all)
{
    int x;
    int y;
    int i;

    for (i = 0; i < 1 && all == 0; i++) {
        FUN_DB8CE(5, i + 10, 0, 0, &x, &y);
        y++;
        x++;
        if (g_D27E == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 15, 19, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], FUN_13DD3(combat_wall_of_fire_pictures[i]) / 2, 19, g_7074, 0, 0, 0, 0, 0, 0,
                      0);
        }
    }
    for (i = 1; i < 4 && all == 0; i++) {
        FUN_DB8CE(5, i + 10, 0, 0, &x, &y);
        x++;
        if (i > 0) {
            y++;
        }
        if (g_D27E == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 18, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 17, 18, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 4; i < 7 && all == 0; i++) {
        FUN_DB8CE(i + 2, 10, 0, 0, &x, &y);
        x++;
        if (g_D27E == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 17, 17, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 17, 17, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 7; i < 10 && all == 1; i++) {
        FUN_DB8CE(i - 1, 13, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 29, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 10; i < 12 && all == 1; i++) {
        FUN_DB8CE(8, i + 1, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 29, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 29, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 12; i < 13 && all == 1; i++) {
        FUN_DB8CE(5, 13, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 30, g_7074, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    for (i = 13; i < 14 && all == 1; i++) {
        FUN_DB8CE(8, 10, 0, 0, &x, &y);
        y += 14;
        if (g_D27E == 1 && wall_spell_animating == 1) {
            FUN_D82A8(x, y, wall_rise_pictures[i], 16, 30, wall_spell_frame, 0, 0, 0, 0, 0, 0, 0);
        } else {
            FUN_D82A8(x, y, combat_wall_of_fire_pictures[i], 16, 30, g_7074, 0, 0, 0, 0, 0, 0, 0);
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

    for (i = 0; i < g_D152; i++) {
        FUN_DB8CE(vortexes[i].x, vortexes[i].y, 0, 0, &x1, &y1);
        FUN_DB8CE(vortexes[i].prev_x, vortexes[i].prev_y, 0, 0, &x2, &y2);
        y1 += 8;
        y2 += 8;
        x = vortexes[i].move_frame * (x2 - x1) / 8 + x1;
        y = vortexes[i].move_frame * (y2 - y1) / 8 + y1;
        FUN_D82A8(x, y, vortex_picture, 13, 25, (g_7088 + i) % FUN_13DBE(vortex_picture), 0, 0, 0, 0, 0, 0, 0);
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
    FUN_DB8CE(fx, fy, 0, 0, &x1, &y1);
    FUN_DB8CE(tx, ty, 0, 0, &x2, &y2);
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
            k = g_D160[sx];
            g_D160[sx]++;
            if (g_D160[sx] > 5) {
                g_D160[sx] = 5;
            }
        } else {
            k = g_D160[sx + 10];
            g_D160[sx + 10]++;
            if (g_D160[sx + 10] > 5) {
                g_D160[sx + 10] = 5;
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
/* placeholder: its odd length keeps FUN_D808B at an odd offset after FUN_D690F's odd length */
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
    FUN_DB8CE(fx, fy, 0, 0, &x1, &y1);
    FUN_DB8CE(tx, ty, 0, 0, &x2, &y2);
    x = (x2 - x1) * s / 8 + x1;
    y = (y2 - y1) * s / 8 + y1;
    FUN_D82A8(x, y, combat_spell_pictures[pic], 13, 15, g_7090, 2, 0, 0, 0, 0, 0, 0);
}
void far FUN_D7E27(void)
{
    int i;

    g_D15E = 0;
    for (i = 0; i < 256; i++) {
        g_D280[i] = i;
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
    FUN_D84F1(n);
    handle = FUN_07D1E(emm_page_frame + offset, 2);
    pictures = FUN_07F20(handle);
    FUN_13D2C(pictures[frame], c);
    FUN_13BBB(pictures[frame], g_998C);
    FUN_7B8A0(a);
    FUN_7BD5E(b);
}
void far FUN_D7ED5(void)
{
    int x;
    int y;
    int h;
    register int i;

    for (i = 0; i < g_D158; i++) {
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
        FUN_D82A8(x, y + h, g_D18C[combat_missiles[i].picture][combat_missiles[i].facing], 14, 22, 0, 3, 0, 0, 0, 0, 0,
                  0);
    }
}
void far FUN_D808B(int count, int index, int *x, int *y)
{
    switch (count) {
    case 1:
        *x = 1;
        *y = 8;
        break;
    case 2:
        if (index == 0) {
            *x = -7;
        } else {
            *x = 7;
        }
        *y = 9;
        break;
    case 3:
        if (index == 0) {
            *x = 0;
            *y = 4;
        } else {
            if (index == 1) {
                *x = -6;
            } else {
                *x = 7;
            }
            *y = 10;
        }
        break;
    case 4:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 8;
            *y = 8;
        } else if (index == 2) {
            *x = 1;
            *y = 12;
        } else {
            *x = -7;
            *y = 8;
        }
        break;
    case 5:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 8;
            *y = 8;
        } else if (index == 2) {
            *x = 1;
            *y = 12;
        } else {
            if (index == 3) {
                *x = -7;
            } else {
                *x = 1;
            }
            *y = 8;
        }
        break;
    case 6:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 9;
            *y = 8;
        } else if (index == 2) {
            *x = -8;
            *y = 8;
        } else if (index == 3) {
            *x = 1;
            *y = 12;
        } else if (index == 4) {
            *x = -3;
            *y = 9;
        } else {
            *x = 4;
            *y = 7;
        }
        break;
    case 7:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 10;
            *y = 8;
        } else if (index == 2) {
            *x = -8;
            *y = 8;
        } else if (index == 3) {
            *x = 1;
            *y = 12;
        } else if (index == 4) {
            *x = 6;
            *y = 6;
        } else if (index == 5) {
            *x = -3;
            *y = 11;
        } else {
            *x = 1;
            *y = 8;
        }
        break;
    case 8:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 10;
            *y = 8;
        } else if (index == 2) {
            *x = -8;
            *y = 8;
        } else if (index == 3) {
            *x = 2;
            *y = 12;
        } else if (index == 4) {
            *x = 6;
            *y = 6;
        } else if (index == 5) {
            *x = -3;
            *y = 12;
        } else if (index == 6) {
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

    if (g_D15E > 256) {
        FUN_07689("E1");
    }
    combat_draw_entries[g_D15E].x = a;
    combat_draw_entries[g_D15E].y = b;
    combat_draw_entries[g_D15E].picture = c;
    combat_draw_entries[g_D15E].frame = d;
    combat_draw_entries[g_D15E].anchor_x = f;
    combat_draw_entries[g_D15E].anchor_y = e;
    combat_draw_entries[g_D15E].kind = g;
    combat_draw_entries[g_D15E].owner = h;
    combat_draw_entries[g_D15E].facing = i;
    combat_draw_entries[g_D15E].enchantment_outline = j;
    combat_draw_entries[g_D15E].moving = k;
    combat_draw_entries[g_D15E].hit_frame = l;
    combat_draw_entries[g_D15E].hit_severity = m;
    FUN_DBA32(a, b, &x0, &x1);
    FUN_DBA68(a, b, &y0, &y1);
    combat_draw_entries[g_D15E].sort_key = (long)y0 * 8000 + (long)x0 * 320 + ((long)y1 << 4) + x1;
    FUN_D8466();
    g_D15E++;
}
int far FUN_D8466(void)
{
    long value;
    int i;
    int j;
    int k;

    if (g_D15E == 0) {
        return 0;
    }
    value = combat_draw_entries[g_D15E].sort_key;
    for (i = 0; i < g_D15E && combat_draw_entries[g_D280[i]].sort_key < value; i++) {
    }
    if (i == g_D15E) {
        return 0;
    }
    k = i;
    for (j = g_D15E; j >= k; j--) {
        g_D280[j] = g_D280[j - 1];
    }
    g_D280[k] = g_D15E;
}
void far FUN_D84F1(int n)
{
    int half;
    register int offset;

    half = n * 3 / 2;
    if ((n & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += n * 0x38;
    FUN_09720(half, figurex_emm_handle);
    FUN_07A7D(emm_page_frame + offset, 4, 0x12FA);
    FUN_07A7D(emm_page_frame + offset, 6, 0x4ECF);
    FUN_07A7D(emm_page_frame + offset, 8, 0x637);
    FUN_07A7D(emm_page_frame + offset, 10, 1);
}
void far FUN_D858D(void)
{
    FUN_09720(0, tilexxx_emm_handle);
    FUN_07A7D(emm_page_frame, 4, 0x12FA);
    FUN_07A7D(emm_page_frame, 6, 0x4ECF);
    FUN_07A7D(emm_page_frame, 8, 0xBFF);
    FUN_07A7D(emm_page_frame, 10, 1);
}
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

    saved = g_998C;
    for (i = 0; i < g_C588; i++) {
        if (battle_units[i].status != 0) {
            continue;
        }
        n = battle_units[i].figure_pictures_idx;
        a = battle_units[i].owner;
        b = battle_units[i].enchantment_outline;
        c = battle_units[i].picture_effect;
        if (battle_units[i].always_animated == 1) {
            color = g_7096;
        } else if (battle_units[i].moving == 1) {
            color = battle_units[i].f_62 == 1 ? g_7096 : g_7094;
        } else {
            color = 1;
        }
        if (battle_units[i].melee_animation != 0) {
            color = battle_units[i].melee_animation == 1 ? g_7098 : g_709A;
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
        FUN_D84F1(n);
        if ((n & 1) == 0) {
            offset = 0;
        } else {
            offset = 0x200;
        }
        offset += n * 0x38;
        handle = FUN_07D1E(emm_page_frame + offset, 2);
        pictures = FUN_07F20(handle);
        FUN_13D2C(pictures[dir], color);
        g_998C = g_C550[battle_units[i].figure_pictures_idx];
        FUN_13BBB(pictures[dir], g_998C);
        FUN_7B8A0(a);
        FUN_7BD5E(b);
        FUN_7B90E(c);
        FUN_7B8ED(i);
    }
    g_998C = saved;
}
void far FUN_D887C(void)
{
}










