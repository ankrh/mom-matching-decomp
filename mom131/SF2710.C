/*
 * FUN_F2710: picks a file name by kind (1-6) and alt flag, then loads its entries 0-47 into
 *            combat_tile_pictures, 48-52 into terrain_decoration_pictures and 53-57 into terrain_feature_pictures (kind 0 does nothing, returns 0).
 * FUN_F2840: draws the 22x11 diamond grid of combat_map->f_0 tiles with combat_tile_pictures, steps the animation
 *            counters g_7070-g_709A, draws the f_14F2 == 10 overlay and the bottom bar, then flips.
 * FUN_F2A2D: stores kind in g_D27E, fills g_C550[0-17] from FUN_07E1C and loads the kind's
 *            WALLRISE entries (0: 12 from g_706E*12, 1: 14 from 0x24, 2: 14 from 0x32) into wall_rise_pictures.
 * FUN_F2B08: allocates combat_map, combat_draw_entries, combat_missiles and vortexes from the g_998E heap and the near
 *            buffers g_D148, combat_path_costs, combat_path_from_cells, combat_path_x and combat_path_y.
 * FUN_F2BC2: fills combat_missiles[0..count-1] with a missile from each source figure's screen point to
 *            its target figure's (i % count2), its fig, 10 and one of 8 directions by the
 *            FUN_17BF5 angle, and sets g_D158 to count.
 * FUN_F2D72: allocates 2 from the heap emm_page_frame + (unit & 1) * 0x200 + unit * 0x38 and loads the
 *            type's 8 figure pictures (file type / 15 + 1, entries (type % 15) * 8 on) into it,
 *            then returns unit.
 */
#include "MOM.H"

int far FUN_F2710(int kind, int alt)
{
    int handle;
    char name[30];
    int i;

    FUN_D858D();
    if (kind == 0)
        return 0;
    if (kind == 1 || kind == 2 || kind == 6)
        strcpy(name, alt == 0 ? "CMBGRASS" : "CMBGRASC");
    else if (kind == 3)
        strcpy(name, alt == 0 ? "CMBDESRT" : "CMBDESRC");
    else if (kind == 4)
        strcpy(name, alt == 0 ? "CMBMOUNT" : "CMBMOUNC");
    else if (kind == 5)
        strcpy(name, alt == 0 ? "CMBTUNDR" : "CMBTUNDC");
    handle = FUN_07D1E(emm_page_frame, 1);
    for (i = 0; i < 0x30; i++)
        combat_tile_pictures[i] = FUN_08283(name, i, emm_page_frame);
    for (i = 0; i < 5; i++)
        terrain_decoration_pictures[i] = FUN_08283(name, i + 0x30, emm_page_frame);
    for (i = 0; i < 5; i++)
        terrain_feature_pictures[i] = FUN_08283(name, i + 0x35, emm_page_frame);
}

void far FUN_F2840(void)
{
    int half;
    int half2;
    int x;
    int y;
    int col;
    int row;
    int tile;
    int i;
    int j;

    FUN_1278A();
    FUN_0B2A7();
    FUN_D858D();
    for (i = 0; i < 0x16; i++) {
        half = i / 2;
        half2 = (i + 1) / 2 + 9;
        for (j = 0; j < 0xB; j++) {
            col = half + j;
            row = half2 - j;
            x = j * 32 - (i & 1) * 16;
            y = i * 8 - 8;
            tile = combat_map->tiles[row][col];
            if (tile >= 0x38)
                tile = (col + row) & 3;
            if (tile < 0x30)
                FUN_13A01(x, y, combat_tile_pictures[tile]);
        }
    }
    g_7076 = (g_7076 + 1) % 5;
    g_7078 = (g_7078 + 1) % 5;
    g_707E = (g_707E + 1) % 8;
    if (g_7070 == 0)
        g_7074 = (g_7074 + 1) % 4;
    g_7070 = 1 - g_7070;
    g_7090++;
    if (g_7090 > 30000)
        g_7090 = 0;
    if (combat_map->structure == 10) {
        FUN_DB8CE(6, 11, 0, 0, &x, &y);
        x -= 0x2E;
        y -= 0xD;
        FUN_13913(x, y, combat_chaos_node_still_picture);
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
    if (g_7098 == 1)
        g_7098 = 3;
    else
        g_7098 = 1;
    if (g_709A == 1)
        g_709A = 3;
    else
        g_709A = 1;
    FUN_13913(0, 0xA4, g_973C);
    FUN_1291A();
}

void far FUN_F2A2D(int kind)
{
    int i;

    g_D27E = kind;
    FUN_07CC2(g_998E);
    for (i = 0; i < 0x12; i++)
        g_C550[i] = FUN_07E1C(g_998E, 0x37);
    switch (kind) {
    case 0:
        for (i = 0; i < 0xC; i++)
            wall_rise_pictures[i] = FUN_08283("WALLRISE", g_706E * 12 + i, g_998E);
        break;
    case 1:
        for (i = 0; i < 0xE; i++)
            wall_rise_pictures[i] = FUN_08283("WALLRISE", i + 0x24, g_998E);
        break;
    case 2:
        for (i = 0; i < 0xE; i++)
            wall_rise_pictures[i] = FUN_08283("WALLRISE", i + 0x32, g_998E);
        break;
    }
    FUN_07CF0(g_998E);
}

void far FUN_F2B08(void)
{
    combat_map = (struct Combat_Map far *)FUN_07F20(FUN_07D1E(g_998E, 0x15C));
    combat_draw_entries = (struct Combat_Draw_Entry far *)FUN_07F20(FUN_07E1C(g_998E, 0x1E2));
    combat_missiles = (struct Combat_Missile far *)FUN_07F20(FUN_07E1C(g_998E, 0xA));
    vortexes = (struct Combat_Vortex far *)FUN_07F20(FUN_07E1C(g_998E, 9));
    g_D148 = FUN_07AD2(0x1F8);
    combat_path_costs = FUN_07B09(0x1F8);
    combat_path_from_cells = FUN_07B09(0x3F0);
    combat_path_x = FUN_07B09(0x3C);
    combat_path_y = FUN_07B09(0x3C);
}

void far FUN_F2BC2(int count, int count2, int sx_cell, int sy_cell, int tx_cell, int ty_cell,
                   int fig)
{
    int i;
    int dir;
    int angle;
    int x1;
    int y1;
    int x2;
    int y2;
    int sx;
    int sy;
    int tx;
    int ty;
    int ox;
    int oy;

    for (i = 0; i < count; i++) {
        FUN_D808B(count, i, &x1, &y1);
        FUN_D808B(count, i % count2, &x2, &y2);
        FUN_DB8CE(sx_cell, sy_cell, 0, 0, &sx, &sy);
        FUN_DB8CE(tx_cell, ty_cell, 0, 0, &tx, &ty);
        y1 -= 8;
        y2 -= 8;
        ox = sx;
        oy = sy + 8;
        sx += x1;
        sy += y1;
        tx += x2;
        ty += y2;
        angle = FUN_17BF5(tx - ox, ty - oy);
        if (angle < 0x16 || angle > 0x151)
            dir = 2;
        else if (angle < 0x45)
            dir = 3;
        else if (angle < 0x70)
            dir = 4;
        else if (angle < 0x9E)
            dir = 5;
        else if (angle < 0xCA)
            dir = 6;
        else if (angle < 0xF8)
            dir = 7;
        else if (angle < 0x124)
            dir = 0;
        else
            dir = 1;
        combat_missiles[i].start_x = sx;
        combat_missiles[i].start_y = sy;
        combat_missiles[i].target_x = tx;
        combat_missiles[i].target_y = ty;
        combat_missiles[i].picture = fig;
        combat_missiles[i].progress = 10;
        combat_missiles[i].facing = dir;
    }
    g_D158 = count;
}

int far FUN_F2D72(int type, int unit)
{
    int i;
    int handle;
    int base;
    int off;
    int far *pics;
    char num[6];
    char name[20];

    FUN_D84F1(unit);
    if ((unit & 1) == 0)
        off = 0;
    else
        off = 0x200;
    off += unit * 0x38;
    handle = FUN_07D1E(emm_page_frame + off, 2);
    pics = FUN_07F20(handle);
    itoa(type / 15 + 1, num, 10);
    strcpy(name, "FIGURE");
    if (type / 15 + 1 < 10)
        strcat(name, "S");
    strcat(name, num);
    strcat(name, "");
    base = type % 15 * 8;
    for (i = 0; i < 8; i++)
        pics[i] = FUN_08283(name, base + i, emm_page_frame + off);
    FUN_D7E43(unit, 0, 0, 0, 0);
    return unit;
}
