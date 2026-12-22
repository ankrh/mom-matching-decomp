#include "MOM.H"
int new_building; /* building_data index, or 100 and up for a feature, that dissolves in; -1 none */
int (far *city_view_grid)[23]; /* [row][column], 15 rows: 0 empty, 1 lot, 2 house, -1 off the ground, -2 road, -3 tree,
                          -4 rock, -5 road kept beside a lot, 3 .. 34 building_data index, 100 .. 106 feature */
int g_CA7E;
int g_CA80;
int city_ground_frame; /* 0 Cursed Lands, 1 Flying Fortress, 2 Famine, 3 Gaia's Blessing, 4 none */
int city_has_summoning_circle;
int city_has_fortress;
int city_view_buf;
int city_view_frame = 0; /* 0 .. 8 in the city view, 0 .. 9 in the small view */
int city_backdrop_frame = 0; /* 0 .. 11; the backdrop's terrain overlay shows frame city_backdrop_frame / 2 */
int city_wall_spell_frame = 0; /* 0 .. 3 */
int new_building_percent = 100; /* percent of new_building shown, rising by 10 each draw */
int road_columns[4] = {4, 9, 13, 18};
int road_rows[4] = {0, 5, 9, 14};
int city_view_area_boxes[5][3][4] = /* per building_data shape (4 the fortress): three boxes x1, y1, x2, y2 from the lot's spot */ {{{0, -12, 18, 0}, {5, -20, 24, -13}, {19, -13, 24, -7}}, {{0, -14, 29, 0}, {4, -17, 31, -4}, {7, -21, 35, -6}}, {{0, -15, 19, 0}, {6, -20, 23, -6}, {10, -25, 30, -11}}, {{0, -14, 29, 0}, {6, -19, 34, -5}, {11, -25, 39, -11}}, {{6, -41, 30, -3}, {11, -47, 30, -42}, {25, -41, 30, -9}}};

/* Starts new_building dissolving into the city view: each draw shows 10 percent more of it. */
void far Start_Building_Dissolve(void)
{
    new_building_percent = 0;
}

/*
 * Draws the scene of player's record of city_list at (x, y): picks city_ground_frame by flags
 * f_43[], loads city_view_buf/city_view_areas/city_view_grid from screen_space, seeds the random
 * generator by map cell, sets city_has_fortress/city_has_summoning_circle from matching
 * wizard_fortresses/wizard_records records, lays out and draws the grid, steps the animation
 * counters city_view_frame/2/4, frames it with four lines and raises new_building_percent.
 */
void far FUN_C60EB(int player, int x, int y, int extra, int sel)
{
    int wx;
    int wy;
    int plane;
    int i;
    long seed;

    Build_Remap_Table_Range(7, 7);
    new_building = sel;
    if (city_list[player].city_spells[0x4B - 0x43] != 0) {
        city_ground_frame = 1;
    } else if (city_list[player].city_spells[0x47 - 0x43] != 0) {
        city_ground_frame = 0;
    } else if (city_list[player].city_spells[0x4A - 0x43] != 0) {
        city_ground_frame = 2;
    } else if (city_list[player].city_spells[0x54 - 0x43] != 0) {
        city_ground_frame = 3;
    } else {
        city_ground_frame = 4;
    }
    if (extra < 3) extra = 0;
    if (extra > 0x22 && extra < 0x64) extra = 0;
    seed = Get_Random_Seed();
    Mark_Space(screen_space);
    city_view_buf = Allocate_Next_Space_Block(screen_space, 0x4E2);
    city_view_areas = (struct City_View_Area far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0xB0));
    city_view_grid = (int (far *)[23])Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0x2C));
    wx = city_list[player].x;
    wy = city_list[player].y;
    plane = city_list[player].plane;
    Set_Random_Seed((long)wx * wy + 0x2895);
    city_has_fortress = 0;
    city_has_summoning_circle = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_fortresses[i].active == 1) {
            if (wizard_fortresses[i].x == wx && wizard_fortresses[i].y == wy && wizard_fortresses[i].plane == plane) {
                city_has_fortress = 1;
            }
            if (city_list[player].x == wizard_records[i].summoning_circle_x && city_list[player].y == wizard_records[i].summoning_circle_y
                && city_list[player].plane == wizard_records[i].summoning_circle_plane) {
                city_has_summoning_circle = 1;
            }
        }
    }
    Draw_City_Backdrop(player, x, y, wx, wy, plane);
    FUN_C8765(player, extra);
    Draw_City_Ground_And_Roads(x, y);
    FUN_C8021(player, x, y, extra);
    Draw_City_View_Spells(player, x, y);
    city_view_frame = (city_view_frame + 1) % 9;
    city_backdrop_frame = (city_backdrop_frame + 1) % 12;
    city_wall_spell_frame = (city_wall_spell_frame + 1) % 4;
    Set_Random_Seed(seed);
    VGA_Draw_Line(x, y, x + 0xCC, y, 0);
    VGA_Draw_Line(x, y + 0x5F, x + 0xCC, y + 0x5F, 0);
    VGA_Draw_Line(x, y, x, y + 0x5F, 0);
    VGA_Draw_Line(x + 0xCC, y, x + 0xCC, y + 0x5F, 0);
    if (new_building_percent < 100) new_building_percent += 10;
    Undo_Space_To_Mark(screen_space);
}
/*
 * Keeps the roads (grid cells -5) that run beside a taken cell (lot, house, building or feature),
 * joins kept roads that meet at neighbouring crossings, then draws the city ground with every
 * other road erased at (x, y).
 */
void far Draw_City_Ground_And_Roads(int x, int y)
{
    int roads;   /* kept road cells beside a crossing */
    int col;
    int row;
    int j;
    int k;
    int cross_col;
    int cross_row;
    int next_col;
    int next_row;

    /* Each stretch of a row road between two crossings is kept whole when a cell above or below
       it is taken; setting the loop counter to 1000 ends the search (a break changes the bytes). */
    for (col = 0; col < 4; col++) {
        if (city_view_grid[1][col] > 0) {
            for (j = 0; j < 4; j++) city_view_grid[0][j] = -5;
            col = 1000;
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[1][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[0][j] = -5;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[1][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[0][j] = -5;
            col = 1000;
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[1][col] > 0) {
            /* row 5, not row 0: so in the original */
            for (j = 14; j < 18; j++) city_view_grid[5][j] = -5;
            col = 1000;
        }
    }

    for (col = 1; col < 4; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 0; j < 4; j++) city_view_grid[5][j] = -5;
            col = 1000;
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[5][j] = -5;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[5][j] = -5;
            col = 1000;
        }
    }
    for (col = 19; col < 23; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 19; j < 23; j++) city_view_grid[5][j] = -5;
            col = 1000;
        }
    }

    for (col = 2; col < 4; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 2; j < 4; j++) city_view_grid[9][j] = -5;
            col = 1000;
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[9][j] = -5;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[9][j] = -5;
            col = 1000;
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 14; j < 18; j++) city_view_grid[9][j] = -5;
            col = 1000;
        }
    }
    for (col = 19; col < 23; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 19; j < 23; j++) city_view_grid[9][j] = -5;
            col = 1000;
        }
    }

    for (col = 5; col < 9; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[14][j] = -5;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[14][j] = -5;
            col = 1000;
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 14; j < 18; j++) city_view_grid[14][j] = -5;
            col = 1000;
        }
    }
    for (col = 19; col < 23; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 19; j < 23; j++) city_view_grid[14][j] = -5;
            col = 1000;
        }
    }

    /* Likewise each stretch of a column road (columns 4, 9, 13 and 18, as road_columns holds)
       beside a taken cell to its left or right. */
    for (j = 0; j < 4; j++) {
        switch (j) {
        case 0: col = 4; break;
        case 1: col = 9; break;
        case 2: col = 13; break;
        case 3: col = 18; break;
        }
        for (row = 1; row < 5; row++) {
            if (city_view_grid[row][col - 1] > 0 || city_view_grid[row][col + 1] > 0) {
                for (k = 1; k < 5; k++) city_view_grid[k][col] = -5;
                row = 1000;
            }
        }
        for (row = 6; row < 9; row++) {
            if (city_view_grid[row][col - 1] > 0 || city_view_grid[row][col + 1] > 0) {
                for (k = 6; k < 9; k++) city_view_grid[k][col] = -5;
                row = 1000;
            }
        }
        for (row = 10; row < 14; row++) {
            if (city_view_grid[row][col - 1] > 0 || city_view_grid[row][col + 1] > 0) {
                for (k = 10; k < 14; k++) city_view_grid[k][col] = -5;
                row = 1000;
            }
        }
    }

    /* A crossing with a kept road beside it is joined to each neighbouring crossing, along its
       row or column, that also has one. */
    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            cross_col = road_columns[j];
            cross_row = road_rows[k];
            roads = 0;
            if (city_view_grid[cross_row - 1][cross_col] == -5 && cross_row > 0) roads++;
            if (city_view_grid[cross_row + 1][cross_col] == -5 && cross_row < 14) roads++;
            if (city_view_grid[cross_row][cross_col - 1] == -5 && cross_col > 0) roads++;
            if (city_view_grid[cross_row][cross_col + 1] == -5 && cross_col < 22) roads++;
            if (roads > 0) {
                if (j > 0 && city_view_grid[cross_row][cross_col - 1] != -5) {
                    next_col = road_columns[j - 1];
                    next_row = cross_row;
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == -5 && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == -5 && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == -5 && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == -5 && next_col < 22) roads++;
                    if (roads > 0) {
                        for (col = next_col + 1; col < cross_col; col++) city_view_grid[cross_row][col] = -5;
                    }
                }
                if (j < 3 && city_view_grid[cross_row][cross_col + 1] != -5) {
                    next_col = road_columns[j + 1];
                    next_row = cross_row;
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == -5 && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == -5 && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == -5 && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == -5 && next_col < 22) roads++;
                    if (roads > 0) {
                        for (col = cross_col + 1; col < next_col; col++) city_view_grid[cross_row][col] = -5;
                    }
                }
                if (k > 0 && city_view_grid[cross_row - 1][cross_col] != -5) {
                    next_col = cross_col;
                    next_row = road_rows[k - 1];
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == -5 && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == -5 && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == -5 && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == -5 && next_col < 22) roads++;
                    if (roads > 0) {
                        for (row = next_row + 1; row < cross_row; row++) city_view_grid[row][cross_col] = -5;
                    }
                }
                if (k < 3 && city_view_grid[cross_row + 1][cross_col] != -5) {
                    next_col = cross_col;
                    next_row = road_rows[k + 1];
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == -5 && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == -5 && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == -5 && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == -5 && next_col < 22) roads++;
                    if (roads > 0) {
                        for (row = cross_row + 1; row < next_row; row++) city_view_grid[row][cross_col] = -5;
                    }
                }
            }
        }
    }

    /* A crossing that two kept roads meet is kept too. */
    roads = 0;
    if (city_view_grid[0][3] == -5) roads++;
    if (city_view_grid[0][5] == -5) roads++;
    if (city_view_grid[1][4] == -5) roads++;
    if (roads > 1) city_view_grid[0][4] = -5;
    roads = 0;
    if (city_view_grid[0][8] == -5) roads++;
    if (city_view_grid[0][10] == -5) roads++;
    if (city_view_grid[1][9] == -5) roads++;
    if (roads > 1) city_view_grid[0][9] = -5;
    roads = 0;
    if (city_view_grid[0][12] == -5) roads++;
    if (city_view_grid[0][14] == -5) roads++;
    if (city_view_grid[1][13] == -5) roads++;
    if (roads > 1) city_view_grid[0][13] = -5;

    roads = 0;
    if (city_view_grid[5][3] == -5) roads++;
    if (city_view_grid[5][5] == -5) roads++;
    if (city_view_grid[6][4] == -5) roads++;
    if (city_view_grid[4][4] == -5) roads++;
    if (roads > 1) city_view_grid[5][4] = -5;
    roads = 0;
    if (city_view_grid[5][8] == -5) roads++;
    if (city_view_grid[5][10] == -5) roads++;
    if (city_view_grid[6][9] == -5) roads++;
    if (city_view_grid[4][9] == -5) roads++;
    if (roads > 1) city_view_grid[5][9] = -5;
    roads = 0;
    if (city_view_grid[5][12] == -5) roads++;
    if (city_view_grid[5][14] == -5) roads++;
    if (city_view_grid[6][13] == -5) roads++;
    if (city_view_grid[4][13] == -5) roads++;
    if (roads > 1) city_view_grid[5][13] = -5;
    roads = 0;
    if (city_view_grid[5][17] == -5) roads++;
    if (city_view_grid[5][19] == -5) roads++;
    if (city_view_grid[6][18] == -5) roads++;
    if (city_view_grid[4][18] == -5) roads++;
    if (roads > 1) city_view_grid[5][18] = -5;

    roads = 0;
    if (city_view_grid[9][3] == -5) roads++;
    if (city_view_grid[9][5] == -5) roads++;
    if (city_view_grid[10][4] == -5) roads++;
    if (city_view_grid[8][4] == -5) roads++;
    if (roads > 1) city_view_grid[9][4] = -5;
    roads = 0;
    if (city_view_grid[9][8] == -5) roads++;
    if (city_view_grid[9][10] == -5) roads++;
    if (city_view_grid[10][9] == -5) roads++;
    if (city_view_grid[8][9] == -5) roads++;
    if (roads > 1) city_view_grid[9][9] = -5;
    roads = 0;
    if (city_view_grid[9][12] == -5) roads++;
    if (city_view_grid[9][14] == -5) roads++;
    if (city_view_grid[10][13] == -5) roads++;
    if (city_view_grid[8][13] == -5) roads++;
    if (roads > 1) city_view_grid[9][13] = -5;
    roads = 0;
    if (city_view_grid[9][17] == -5) roads++;
    if (city_view_grid[9][19] == -5) roads++;
    if (city_view_grid[10][18] == -5) roads++;
    if (city_view_grid[8][18] == -5) roads++;
    if (roads > 1) city_view_grid[9][18] = -5;

    roads = 0;
    if (city_view_grid[14][3] == -5) roads++;
    if (city_view_grid[14][5] == -5) roads++;
    if (city_view_grid[13][4] == -5) roads++;
    if (roads > 1) city_view_grid[14][4] = -5;
    roads = 0;
    if (city_view_grid[14][8] == -5) roads++;
    if (city_view_grid[14][10] == -5) roads++;
    if (city_view_grid[13][9] == -5) roads++;
    if (roads > 1) city_view_grid[14][9] = -5;
    roads = 0;
    if (city_view_grid[14][12] == -5) roads++;
    if (city_view_grid[14][14] == -5) roads++;
    if (city_view_grid[13][13] == -5) roads++;
    if (roads > 1) city_view_grid[14][13] = -5;
    roads = 0;
    if (city_view_grid[14][17] == -5) roads++;
    if (city_view_grid[14][19] == -5) roads++;
    if (city_view_grid[13][18] == -5) roads++;
    if (roads > 1) city_view_grid[14][18] = -5;

    Set_Picture_Frame(city_ground_picture, city_ground_frame);
    Draw_Picture_To_Bitmap(city_ground_picture, city_view_buf);
    ((void (far *)(int, int))Reset_Picture_Frame)(g_CA80, 0);   /* a stray 0, as in the original */
    Draw_Picture_To_Bitmap(g_CA80, work_picture_buf);
    Erase_Unused_City_Roads(city_view_buf);
    Draw_Bitmap(x + 1, y + 0x11, city_view_buf);
}
/* Erases the roads the city does not use (grid cells still -2) from bitmap, the city ground
   frame, which shows every road: their pixels become transparent, so the backdrop shows. */
void far Erase_Unused_City_Roads(int bitmap)
{
    int col;
    int row;

    /* The road along grid row 0; the crossings take the short piece, and a second one three
       rows up where the cell on either side is erased too. */
    for (col = 0; col < 4; col++) {
        if (city_view_grid[0][col] == -2) {
            Erase_Row_Road_Piece(col * 10 + 29, 4, bitmap);
        }
    }
    if (city_view_grid[0][4] == -2) {
        Erase_Crossing_Road_Piece(0x45, 4, bitmap);
        if (city_view_grid[0][3] == -2 || city_view_grid[0][5] == -2) {
            Erase_Crossing_Road_Piece(0x48, 1, bitmap);
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[0][col] == -2) {
            Erase_Row_Road_Piece(col * 10 + 27, 4, bitmap);
        }
    }
    if (city_view_grid[0][9] == -2) {
        Erase_Crossing_Road_Piece(0x75, 4, bitmap);
        if (city_view_grid[0][8] == -2 || city_view_grid[0][10] == -2) {
            Erase_Crossing_Road_Piece(0x78, 1, bitmap);
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[0][col] == -2) {
            Erase_Row_Road_Piece(col * 10 + 25, 4, bitmap);
        }
    }
    if (city_view_grid[0][13] == -2) {
        Erase_Crossing_Road_Piece(0x9A, 4, bitmap);
        if (city_view_grid[0][12] == -2 || city_view_grid[0][14] == -2) {
            Erase_Crossing_Road_Piece(0x9D, 1, bitmap);
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[0][col] == -2) {
            Erase_Row_Road_Piece(col * 10 + 22, 4, bitmap);
        }
    }

    /* The road along grid row 5. */
    for (col = 1; col < 4; col++) {
        if (city_view_grid[5][col] == -2) {
            Erase_Row_Road_Piece(col * 10 + 6, 0x1B, bitmap);
        }
    }
    if (city_view_grid[5][4] == -2) {
        Erase_Crossing_Road_Piece(0x2E, 0x1B, bitmap);
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[5][col] == -2) {
            Erase_Row_Road_Piece(col * 10 + 4, 0x1B, bitmap);
        }
    }
    if (city_view_grid[5][9] == -2) {
        Erase_Crossing_Road_Piece(0x5E, 0x1B, bitmap);
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[5][col] == -2) {
            Erase_Row_Road_Piece(col * 10 + 2, 0x1B, bitmap);
        }
    }
    if (city_view_grid[5][13] == -2) {
        Erase_Crossing_Road_Piece(0x83, 0x1B, bitmap);
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[5][col] == -2) {
            Erase_Row_Road_Piece(col * 10, 0x1B, bitmap);
        }
    }
    if (city_view_grid[5][18] == -2) {
        Erase_Crossing_Road_Piece(0xB4, 0x1B, bitmap);
    }
    if (city_view_grid[5][19] == -2) {
        Erase_Row_Road_Piece(0xBC, 0x1B, bitmap);
    }

    /* The road along grid row 9. */
    for (col = 3; col < 4; col++) {
        if (city_view_grid[9][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 12, 0x2D, bitmap);
        }
    }
    if (city_view_grid[9][4] == -2) {
        Erase_Crossing_Road_Piece(0x1C, 0x2D, bitmap);
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[9][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 14, 0x2D, bitmap);
        }
    }
    if (city_view_grid[9][9] == -2) {
        Erase_Crossing_Road_Piece(0x4C, 0x2D, bitmap);
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[9][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 16, 0x2D, bitmap);
        }
    }
    if (city_view_grid[9][13] == -2) {
        Erase_Crossing_Road_Piece(0x71, 0x2D, bitmap);
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[9][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 19, 0x2D, bitmap);
        }
    }
    if (city_view_grid[9][18] == -2) {
        Erase_Crossing_Road_Piece(0xA1, 0x2D, bitmap);
    }
    for (col = 19; col < 22; col++) {
        if (city_view_grid[9][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 21, 0x2D, bitmap);
        }
    }

    /* The road along grid row 14, the bottom one. */
    if (city_view_grid[14][4] == -2) {
        Erase_Crossing_Road_Piece(5, 0x44, bitmap);
        Erase_Crossing_Road_Piece(0, 0x44, bitmap);
        Erase_Crossing_Road_Piece(2, 0x47, bitmap);
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[14][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 37, 0x44, bitmap);
        }
    }
    if (city_view_grid[14][9] == -2) {
        Erase_Crossing_Road_Piece(0x35, 0x44, bitmap);
        if (city_view_grid[14][8] == -2 || city_view_grid[14][10] == -2) {
            Erase_Crossing_Road_Piece(0x34, 0x47, bitmap);
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[14][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 39, 0x44, bitmap);
        }
    }
    if (city_view_grid[14][13] == -2) {
        Erase_Crossing_Road_Piece(0x5B, 0x44, bitmap);
        if (city_view_grid[14][12] == -2 || city_view_grid[14][14] == -2) {
            Erase_Crossing_Road_Piece(0x59, 0x47, bitmap);
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[14][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 41, 0x44, bitmap);
        }
    }
    if (city_view_grid[14][18] == -2) {
        Erase_Crossing_Road_Piece(0x8B, 0x44, bitmap);
        if (city_view_grid[14][17] == -2 || city_view_grid[14][19] == -2) {
            Erase_Crossing_Road_Piece(0x89, 0x47, bitmap);
        }
    }
    for (col = 19; col < 23; col++) {
        if (city_view_grid[14][col] == -2) {
            Erase_Row_Road_Piece(col * 10 - 44, 0x44, bitmap);
        }
    }

    /* The roads down grid columns 4, 9, 13 and 18, between the row roads: each grid row lies
       5 pixels lower and 5 further left. */
    for (row = 1; row < 5; row++) {
        if (city_view_grid[row][4] == -2) {
            Erase_Column_Road_Piece(0x46 - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][4] == -2) {
            Erase_Column_Road_Piece(0x48 - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][4] == -2) {
            Erase_Column_Road_Piece(0x4A - row * 5, row * 5 - 5, bitmap);
        }
    }
    for (row = 1; row < 5; row++) {
        if (city_view_grid[row][9] == -2) {
            Erase_Column_Road_Piece(0x76 - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][9] == -2) {
            Erase_Column_Road_Piece(0x78 - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][9] == -2) {
            Erase_Column_Road_Piece(0x7A - row * 5, row * 5 - 5, bitmap);
        }
    }
    for (row = 1; row < 5; row++) {
        if (city_view_grid[row][13] == -2) {
            Erase_Column_Road_Piece(0x9C - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][13] == -2) {
            Erase_Column_Road_Piece(0x9E - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][13] == -2) {
            Erase_Column_Road_Piece(0xA0 - row * 5, row * 5 - 5, bitmap);
        }
    }
    for (row = 2; row < 5; row++) {
        if (city_view_grid[row][18] == -2) {
            Erase_Column_Road_Piece(0xCC - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][18] == -2) {
            Erase_Column_Road_Piece(0xCE - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][18] == -2) {
            Erase_Column_Road_Piece(0xD0 - row * 5, row * 5 - 5, bitmap);
        }
    }
}
/* Erases from bitmap one grid cell's piece of a road running along a grid row: a band 3 pixels
   high and 12 columns wide, slanting at its ends, from column x, row y. The pixels are stored
   column by column after the 16-byte header, so adding height moves one column right. */
void far Erase_Row_Road_Piece(int x, int y, int bitmap)
{
    int height;
    int i;
    unsigned char far *pixels;
    int pos;

    height = Far_Peek_Word(bitmap, 2);
    pixels = (unsigned char far *)Segment_To_Far_Pointer(bitmap);
    pos = height * x + y + 0x12;   /* 16-byte header, then row y + 2 of column x */
    pixels[pos] = 0;
    pos += height - 1;             /* next column, a row up */
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pos += height - 1;
    for (i = 0; i < 8; i++) {
        pixels[pos] = 0;
        pixels[pos + 1] = 0;
        pixels[pos + 2] = 0;
        pos += height;
    }
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pos += height;
    pixels[pos] = 0;
}

/* As Erase_Row_Road_Piece, but a band 10 columns wide: the narrower cell where a row road meets a road
   running down a grid column. */
void far Erase_Crossing_Road_Piece(int x, int y, int bitmap)
{
    int height;
    int i;
    unsigned char far *pixels;
    int pos;

    height = Far_Peek_Word(bitmap, 2);
    pixels = (unsigned char far *)Segment_To_Far_Pointer(bitmap);
    pos = height * x + y + 0x12;   /* 16-byte header, then row y + 2 of column x */
    pixels[pos] = 0;
    pos += height - 1;             /* next column, a row up */
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pos += height - 1;
    for (i = 0; i < 6; i++) {
        pixels[pos] = 0;
        pixels[pos + 1] = 0;
        pixels[pos + 2] = 0;
        pos += height;
    }
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pos += height;
    pixels[pos] = 0;
}

/* Erases from bitmap one grid cell's piece of a road running down a grid column, which slants
   down to the left on screen: 10 columns from column x, filling rows y + 3 to y + 7 as a
   diagonal band (columns of 1, 2, 3, 4, 5, 5, 4, 3, 2 and 1 pixels). */
void far Erase_Column_Road_Piece(int x, int y, int bitmap)
{
    int height;
    unsigned char far *pixels;
    int pos;

    height = Far_Peek_Word(bitmap, 2);
    pixels = (unsigned char far *)Segment_To_Far_Pointer(bitmap);
    pos = height * x + y + 0x17;   /* 16-byte header, then row y + 7 of column x */
    pixels[pos] = 0;
    pos += height - 1;             /* next column, a row up */
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pos += height - 1;
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pixels[pos + 2] = 0;
    pos += height - 1;
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pixels[pos + 2] = 0;
    pixels[pos + 3] = 0;
    pos += height - 1;
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pixels[pos + 2] = 0;
    pixels[pos + 3] = 0;
    pixels[pos + 4] = 0;
    pos += height;                 /* next column, same rows */
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pixels[pos + 2] = 0;
    pixels[pos + 3] = 0;
    pixels[pos + 4] = 0;
    pos += height;
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pixels[pos + 2] = 0;
    pixels[pos + 3] = 0;
    pos += height;
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pixels[pos + 2] = 0;
    pos += height;
    pixels[pos] = 0;
    pixels[pos + 1] = 0;
    pos += height;
    pixels[pos] = 0;
}

/*
 * Draws the grid city_view_grid of player's record of city_list at (x, y): random scenery for
 * cells 2/-3/-4, building pictures for 3..0x22 and specials 0x64..0x6A (except extra), adding hit
 * boxes via Add_City_View_Areas, plus a fixed record in city_view_areas if f_42 is 1.
 */
void far FUN_C8021(int player, int x, int y, int extra)
{
    int col;
    int row;
    int plane;
    int r;
    int v;
    int pic;
    register int sx;
    register int sy;

    num_city_view_areas = 0;
    plane = race_types[city_list[player].race].house_type;
    for (row = 1; row < 15; row++) {
        for (col = 0; col < 23; col++) {
            sy = (row - 1) * 5;
            if (row > 4) sy -= 2;
            if (row > 8) sy -= 2;
            if (row > 13) sy -= 2;
            sy += y + 0x1B;
            sx = col * 10;
            if (col > 3) sx -= 2;
            if (col > 8) sx -= 2;
            if (col > 13) sx -= 2;
            if (col > 18) sx -= 2;
            sx += x + 0x1B - (sy - y - 0x1B);
            v = city_view_grid[row][col];
            if (v == 2 && x + 0xC3 > sx) {
                Draw_Picture(sx, sy - 0x13, city_house_pictures[plane][Roll_Die(5)]);
            }
            if (v == -3) {
                r = Roll_Die(3) - 1;
                if (x + 0xC3 > sx + r) {
                    Draw_Picture(sx + r, sy - 6 - r, city_tree_pictures[Roll_Die(3)]);
                }
            }
            if (v == -4) {
                r = Roll_Die(3) - 1;
                if (x + 0xC3 > sx + r) {
                    Draw_Picture(sx + r, sy - 6, city_rock_pictures[Roll_Die(3)]);
                }
            }
            if (v >= 3 && v <= 0x22) {
                Add_City_View_Areas(sx, sy, v, building_data[v].shape);
                if (city_list[player].buildings[v] == 2) {
                    pic = sold_building_pictures[building_data[v].shape];
                    Set_Picture_Frame(pic, city_view_frame);
                    Set_Bitmap_Remap_Flag(work_picture_buf);
                    Draw_Picture_To_Bitmap(pic, work_picture_buf);
                } else {
                    Set_Picture_Frame(building_pictures[v], city_view_frame);
                    Draw_Picture_To_Bitmap(building_pictures[v], work_picture_buf);
                    if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                    Set_Bitmap_Remap_Flag(work_picture_buf);
                }
                Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                if (v >= 0x16 && v <= 0x18 && city_list[player].city_spells[0x46 - 0x43] != 0) {
                    Set_Picture_Frame(evil_presence_picture, city_view_frame);
                    Draw_Picture_To_Bitmap(evil_presence_picture, work_picture_buf);
                    if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                    Set_Bitmap_Remap_Flag(work_picture_buf);
                    Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                }
            }
            if (v == 0x69 && extra != 0x69) {
                Set_Picture_Frame(dark_rituals_picture, city_view_frame);
                Draw_Picture_To_Bitmap(dark_rituals_picture, work_picture_buf);
                if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                Add_City_View_Areas(sx, sy, 0x69, 1);
            }
            if (v == 0x64 && extra != 0x64) {
                Set_Picture_Frame(city_rock_pictures[0], city_view_frame);
                Draw_Picture_To_Bitmap(city_rock_pictures[0], work_picture_buf);
                if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                Add_City_View_Areas(sx, sy, 0x64, 1);
            }
            if (v == 0x65 && extra != 0x65) {
                Set_Picture_Frame(earth_gate_picture, city_view_frame);
                Draw_Picture_To_Bitmap(earth_gate_picture, work_picture_buf);
                if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                Add_City_View_Areas(sx, sy, 0x65, 0);
            }
            if (v == 0x66 && extra != 0x66) {
                Set_Picture_Frame(stream_of_life_picture, city_view_frame);
                Draw_Picture_To_Bitmap(stream_of_life_picture, work_picture_buf);
                if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                Add_City_View_Areas(sx, sy, 0x66, 0);
            }
            if (v == 0x67 && extra != 0x67) {
                Set_Picture_Frame(astral_gate_picture, city_view_frame);
                Draw_Picture_To_Bitmap(astral_gate_picture, work_picture_buf);
                if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                Add_City_View_Areas(sx, sy, 0x67, 0);
            }
            if (v == 0x68 && extra != 0x68) {
                Set_Picture_Frame(fortress_picture, city_view_frame);
                Draw_Picture_To_Bitmap(fortress_picture, work_picture_buf);
                if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(sx, sy - 0x2F, work_picture_buf);
                Add_City_View_Areas(sx, sy, 0x68, 4);
            }
            if (v == 0x6A && extra != 0x6A) {
                Set_Picture_Frame(altar_of_battle_picture, city_view_frame);
                Draw_Picture_To_Bitmap(altar_of_battle_picture, work_picture_buf);
                if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(sx, sy - 0x20, work_picture_buf);
                Add_City_View_Areas(sx, sy, 0x6A, 1);
            }
        }
    }
    if (city_list[player].buildings[0x42 - 0x1F] == 1) {
        Set_Picture_Frame(city_walls_picture, 0);
        Draw_Picture_To_Bitmap(city_walls_picture, work_picture_buf);
        if (v == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
        Set_Bitmap_Remap_Flag(work_picture_buf);
        Draw_Bitmap(x, y + 0x52, work_picture_buf);
        city_view_areas[num_city_view_areas].building = 0x23;
        city_view_areas[num_city_view_areas].x1 = x;
        city_view_areas[num_city_view_areas].y1 = y + 0x52;
        city_view_areas[num_city_view_areas].x2 = x + 0xCC;
        city_view_areas[num_city_view_areas].y2 = y + 0x5D;
        city_view_areas[num_city_view_areas].label_x = x + 0x66;
        city_view_areas[num_city_view_areas].label_y = y + 0x55;
        num_city_view_areas++;
    }
}

/*
 * Lays out the grid city_view_grid for player's record of city_list: blocks off edges, marks -2
 * roads, randomly places 3x3/3x2/2x3/2x2 lots by building_data[k].f_30 size, scatters 2/-3/-4
 * cells, then writes building numbers k (and 0x64..0x6A specials) into the lots.
 */
void far FUN_C8765(int player, int extra)
{
    int j;
    int k;
    int cnt0;
    int cnt2;
    int cnt1;
    int cnt3;
    int n0;
    int n2;
    int n1;
    int n3;
    int tries;
    int x;
    int y;
    int spread;
    int count1;
    int count2;
    int v;
    int count0;
    int x0[14];
    int y0[14];
    int x2[8];
    int y2[8];
    int x1[8];
    int y1[8];
    int x3[8];
    int y3[8];
    int i;

    for (i = 1; i < 15; i++)
        for (j = 0; j < 23; j++)
            city_view_grid[i][j] = 0;
    for (i = 4; i < 15; i++) city_view_grid[i][0] = -1;
    for (i = 7; i < 15; i++) city_view_grid[i][1] = -1;
    for (i = 10; i < 15; i++) city_view_grid[i][2] = -1;
    for (i = 12; i < 15; i++) city_view_grid[i][3] = -1;
    for (j = 19; j < 23; j++)
        for (i = 0; i < 5; i++)
            city_view_grid[i][j] = -1;
    city_view_grid[6][21] = -1;
    city_view_grid[6][22] = -1;
    city_view_grid[7][22] = -1;
    city_view_grid[0][18] = -1;
    if (city_has_fortress == 1 || extra == 0x68) {
        for (j = 10; j < 13; j++)
            for (i = 6; i < 9; i++)
                city_view_grid[i][j] = 1;
        for (i = 1; i <= 2; i++) city_view_grid[i][7] = -1;
        for (i = 1; i <= 2; i++) city_view_grid[i][8] = -1;
        for (i = 3; i <= 4; i++) city_view_grid[i][10] = -1;
    }
    city_view_grid[7][22] = -1;
    city_view_grid[8][22] = -1;
    city_view_grid[7][21] = -1;
    city_view_grid[8][21] = -1;
    for (j = 0; j < 18; j++) city_view_grid[0][j] = -2;
    for (j = 1; j < 23; j++) city_view_grid[5][j] = -2;
    for (j = 3; j < 23; j++) city_view_grid[9][j] = -2;
    for (j = 4; j < 23; j++) city_view_grid[14][j] = -2;
    for (i = 0; i < 15; i++) city_view_grid[i][4] = -2;
    for (i = 0; i < 15; i++) city_view_grid[i][9] = -2;
    for (i = 0; i < 15; i++) city_view_grid[i][13] = -2;
    for (i = 1; i < 15; i++) city_view_grid[i][18] = -2;

    cnt0 = 0;
    cnt2 = 0;
    cnt1 = 0;
    cnt3 = 0;
    for (k = 3; k <= 0x22; k++) {
        v = city_list[player].buildings[k];
        if ((v >= 1 || k == extra) && k != 13 && k != 12 && k != 14) {
            switch (building_data[k].shape) {
            case 0: cnt0++; break;
            case 1: cnt1++; break;
            case 2: cnt2++; break;
            case 3: cnt3++; break;
            }
        }
    }
    if (city_has_summoning_circle != 0 || extra == 0x64) cnt1++;
    if (city_list[player].city_spells[0x52 - 0x43] != 0 || extra == 0x65) cnt0++;
    if (city_list[player].city_spells[0x53 - 0x43] != 0 || extra == 0x66) cnt0++;
    if (city_list[player].city_spells[0x57 - 0x43] != 0 || extra == 0x67) cnt0++;
    if (city_list[player].city_spells[0x45 - 0x43] != 0 || extra == 0x69) cnt1++;
    if (city_list[player].city_spells[0x5B - 0x43] != 0 || extra == 0x6A) cnt1++;
    for (k = 12; k <= 14; k++) {
        if (city_list[player].buildings[k] >= 1 || k == extra) {
            for (i = 6; i < 9; i++)
                for (j = 2; j < 4; j++)
                    city_view_grid[i][j] = 1;
        }
    }

    spread = 3;
    k = 0;
    tries = 0;
    while (k < cnt3) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 20 && y >= 0 && y < 12) {
            if (city_view_grid[y][x] == 0 && city_view_grid[y][x + 1] == 0 && city_view_grid[y][x + 2] == 0
                && city_view_grid[y + 1][x] == 0 && city_view_grid[y + 1][x + 1] == 0 && city_view_grid[y + 1][x + 2] == 0
                && city_view_grid[y + 2][x] == 0 && city_view_grid[y + 2][x + 1] == 0 && city_view_grid[y + 2][x + 2] == 0) {
                tries = 0;
                x3[k] = x;
                y3[k] = y;
                k++;
                for (i = 0; i < 3; i++)
                    for (j = 0; j < 3; j++)
                        city_view_grid[y + i][x + j] = 1;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                cnt3--;
            }
        }
        if (spread < 30) spread++;
    }

    spread = 3;
    k = 0;
    tries = 0;
    while (k < cnt1) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 20 && y >= 0 && y < 13) {
            if (city_view_grid[y][x] == 0 && city_view_grid[y][x + 1] == 0 && city_view_grid[y][x + 2] == 0
                && city_view_grid[y + 1][x] == 0 && city_view_grid[y + 1][x + 1] == 0 && city_view_grid[y + 1][x + 2] == 0) {
                tries = 0;
                x1[k] = x;
                y1[k] = y;
                k++;
                for (i = 0; i < 2; i++)
                    for (j = 0; j < 3; j++)
                        city_view_grid[y + i][x + j] = 1;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                cnt1--;
            }
        }
        if (spread < 30 && Roll_Die(3) == 1) spread++;
    }

    spread = 3;
    k = 0;
    tries = 0;
    while (k < cnt2) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 21 && y >= 0 && y < 12) {
            if (city_view_grid[y][x] == 0 && city_view_grid[y][x + 1] == 0
                && city_view_grid[y + 1][x] == 0 && city_view_grid[y + 1][x + 1] == 0
                && city_view_grid[y + 2][x] == 0 && city_view_grid[y + 2][x + 1] == 0) {
                tries = 0;
                x2[k] = x;
                y2[k] = y;
                k++;
                for (i = 0; i < 3; i++)
                    for (j = 0; j < 2; j++)
                        city_view_grid[y + i][x + j] = 1;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                cnt2--;
            }
        }
        if (spread < 30 && Roll_Die(3) == 1) spread++;
    }

    spread = 3;
    k = 0;
    tries = 0;
    while (k < cnt0) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 21 && y >= 0 && y < 13) {
            if (city_view_grid[y][x] == 0 && city_view_grid[y][x + 1] == 0
                && city_view_grid[y + 1][x] == 0 && city_view_grid[y + 1][x + 1] == 0) {
                tries = 0;
                x0[k] = x;
                y0[k] = y;
                k++;
                for (i = 0; i < 2; i++)
                    for (j = 0; j < 2; j++)
                        city_view_grid[y + i][x + j] = 1;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                cnt0--;
            }
        }
        if (spread < 30 && Roll_Die(3) == 1) spread++;
    }

    count0 = city_list[player].population << 3;
    if (count0 == 0) count0 = 1;
    spread = 3;
    for (k = 0; k < count0; k++) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 23 && y >= 0 && y < 15 && city_view_grid[y][x] == 0) {
            city_view_grid[y][x] = 2;
        } else {
            if (spread < 30 && Roll_Die(4) == 1) spread++;
            if (Roll_Die(4) != 1) k--;
        }
    }

    if (Square_Is_Forest(city_list[player].x, city_list[player].y, city_list[player].plane) == 1
        || race_types[city_list[player].race].house_type == 1) {
        count1 = Roll_Die(20) + 80;
    } else {
        count1 = Roll_Die(8) + Roll_Die(8) + 5;
    }
    if (Square_Is_Mountain(city_list[player].x, city_list[player].y, city_list[player].plane) == 1
        || Square_Is_Hills(city_list[player].x, city_list[player].y, city_list[player].plane) == 1) {
        count2 = Roll_Die(10) + 20;
    } else {
        count2 = Roll_Die(8) + Roll_Die(8);
    }

    spread = 6;
    for (k = 0; k < count1; k++) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 23 && y >= 0 && y < 15 && city_view_grid[y][x] == 0) {
            city_view_grid[y][x] = -3;
        } else {
            if (spread < 30 && Roll_Die(4) == 1) spread++;
            if (Roll_Die(2) == 1) k--;
        }
    }
    spread = 6;
    for (k = 0; k < count2; k++) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 23 && y >= 0 && y < 15 && city_view_grid[y][x] == 0) {
            city_view_grid[y][x] = -4;
        } else {
            if (spread < 30 && Roll_Die(4) == 1) spread++;
            if (Roll_Die(2) == 1) k--;
        }
    }

    num_city_view_areas = 0;
    n0 = 0;
    n2 = 0;
    n1 = 0;
    n3 = 0;
    if (city_has_summoning_circle != 0 || extra == 0x64) {
        if (n1 < cnt1) city_view_grid[y1[n1] + 1][x1[n1]] = 0x64;
        n1++;
    }
    if (city_list[player].city_spells[0x52 - 0x43] != 0 || extra == 0x65) {
        if (n0 < cnt0) city_view_grid[y0[n0] + 1][x0[n0]] = 0x65;
        n0++;
    }
    if (city_list[player].city_spells[0x53 - 0x43] != 0 || extra == 0x66) {
        if (n0 < cnt0) city_view_grid[y0[n0] + 1][x0[n0]] = 0x66;
        n0++;
    }
    if (city_list[player].city_spells[0x57 - 0x43] != 0 || extra == 0x67) {
        if (n0 < cnt0) city_view_grid[y0[n0] + 1][x0[n0]] = 0x67;
        n0++;
    }
    if (city_list[player].city_spells[0x5B - 0x43] != 0 || extra == 0x6A) {
        if (n1 < cnt1) city_view_grid[y1[n1] + 1][x1[n1]] = 0x6A;
        n1++;
    }
    if (city_list[player].city_spells[0x45 - 0x43] != 0 || extra == 0x69) {
        if (n1 < cnt1) city_view_grid[y1[n1] + 1][x1[n1]] = 0x69;
        n1++;
    }
    for (k = 3; k <= 0x22; k++) {
        if ((city_list[player].buildings[k] >= 1 || k == extra) && k != 13 && k != 12 && k != 14) {
            switch (building_data[k].shape) {
            case 0:
                if (n0 < cnt0 && city_list[player].buildings[k] >= 1) {
                    city_view_grid[y0[n0] + 1][x0[n0]] = k;
                    n0++;
                }
                break;
            case 2:
                if (n2 < cnt2 && city_list[player].buildings[k] >= 1) {
                    city_view_grid[y2[n2] + 2][x2[n2]] = k;
                    n2++;
                }
                break;
            case 1:
                if (n1 < cnt1 && city_list[player].buildings[k] >= 1) {
                    city_view_grid[y1[n1] + 1][x1[n1]] = k;
                    n1++;
                }
                break;
            case 3:
                if (n3 < cnt3 && city_list[player].buildings[k] >= 1) {
                    city_view_grid[y3[n3] + 2][x3[n3]] = k;
                    n3++;
                }
                break;
            }
        }
    }
    if (city_has_fortress != 0) city_view_grid[8][10] = 0x68;
    for (k = 12; k <= 14; k++) {
        if (city_list[player].buildings[k] >= 1 || k == extra) city_view_grid[8][2] = k;
    }
}

/*
 * Draws the city spells on city in the city view at (x, y): the Spell Wards, Nature's Eye,
 * Inspirations, Prosperity and Consecration in a row along its foot, then Wall of Darkness and Wall of Fire.
 */
void far Draw_City_View_Spells(int city, int x, int y)
{
    if (city_list[city].city_spells[0x50 - 0x43] != 0) Draw_Picture(x + 8, y + 0x53, death_ward_picture);
    if (city_list[city].city_spells[0x4E - 0x43] != 0) Draw_Picture(x + 0x1D, y + 0x53, chaos_ward_picture);
    if (city_list[city].city_spells[0x4C - 0x43] != 0) Draw_Picture(x + 0x32, y + 0x53, nature_ward_picture);
    if (city_list[city].city_spells[0x4F - 0x43] != 0) Draw_Picture(x + 0x47, y + 0x53, life_ward_picture);
    if (city_list[city].city_spells[0x4D - 0x43] != 0) Draw_Picture(x + 0x5C, y + 0x53, sorcery_ward_picture);
    if (city_list[city].city_spells[0x51 - 0x43] != 0) Draw_Picture(x + 0x71, y + 0x53, natures_eye_picture);
    if (city_list[city].city_spells[0x55 - 0x43] != 0) Draw_Picture(x + 0x86, y + 0x53, inspirations_picture);
    if (city_list[city].city_spells[0x56 - 0x43] != 0) Draw_Picture(x + 0x9B, y + 0x53, prosperity_picture);
    if (city_list[city].city_spells[0x59 - 0x43] != 0) Draw_Picture(x + 0xB0, y + 0x53, consecration_picture);
    if (city_list[city].city_spells[0x5A - 0x43] != 0) {
        Set_Picture_Frame(wall_of_darkness_picture, city_wall_spell_frame);
        Draw_Picture_To_Bitmap(wall_of_darkness_picture, city_view_buf);
        Draw_Bitmap(x, y + 0x54, city_view_buf);
    }
    if (city_list[city].city_spells[0x43 - 0x43] != 0) {
        Set_Picture_Frame(wall_of_fire_picture, city_wall_spell_frame);
        Draw_Picture_To_Bitmap(wall_of_fire_picture, city_view_buf);
        Draw_Bitmap(x, y + 0x54, city_view_buf);
    }
}

/*
 * Draws the backdrop of the city view of city at (x, y) for its plane and its square (map_x, map_y):
 * a river or the ocean if one is near, then Cloud of Shadow, Heavenly Light, Chaos Rift,
 * mountains, hills or plains, unless Flying Fortress lifts the city.
 */
void far Draw_City_Backdrop(int city, int x, int y, int map_x, int map_y, int plane)
{
    int i;

    if (city_list[city].plane == 0) {
        Set_Picture_Frame(arcanus_city_backdrop_picture, city_ground_frame);
        Draw_Picture(x, y, arcanus_city_backdrop_picture);
    } else {
        Set_Picture_Frame(myrror_city_backdrop_picture, city_ground_frame);
        Draw_Picture(x, y, myrror_city_backdrop_picture);
    }
    /* A river or the ocean on any of the nine squares round the city; its picture is drawn frame
       by frame from 0 up to city_backdrop_frame / 2, so it animates. */
    if (Square_Is_River(map_x - 1, map_y - 1, plane) == 1 || Square_Is_River(map_x - 1, map_y, plane) == 1
        || Square_Is_River(map_x - 1, map_y + 1, plane) == 1 || Square_Is_River(map_x, map_y - 1, plane) == 1
        || Square_Is_River(map_x, map_y, plane) == 1 || Square_Is_River(map_x, map_y + 1, plane) == 1
        || Square_Is_River(map_x + 1, map_y - 1, plane) == 1 || Square_Is_River(map_x + 1, map_y, plane) == 1
        || Square_Is_River(map_x + 1, map_y + 1, plane) == 1) {
        if (plane == 0) {
            Set_Picture_Frame(arcanus_city_river_picture, 0);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, arcanus_city_river_picture);
        } else {
            Set_Picture_Frame(myrror_city_river_picture, 0);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, myrror_city_river_picture);
        }
    } else if (Wrapped_Square_Is_Ocean_Or_Shore(map_x - 1, map_y - 1, plane) == 1 || Wrapped_Square_Is_Ocean_Or_Shore(map_x - 1, map_y, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x - 1, map_y + 1, plane) == 1 || Wrapped_Square_Is_Ocean_Or_Shore(map_x, map_y - 1, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x, map_y, plane) == 1 || Wrapped_Square_Is_Ocean_Or_Shore(map_x, map_y + 1, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x + 1, map_y - 1, plane) == 1 || Wrapped_Square_Is_Ocean_Or_Shore(map_x + 1, map_y, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x + 1, map_y + 1, plane) == 1) {
        if (plane == 0) {
            Reset_Picture_Frame(arcanus_city_ocean_picture);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, arcanus_city_ocean_picture);
        } else {
            /* the original passes Reset_Picture_Frame a stray 0 here */
            ((void (far *)(int, int))Reset_Picture_Frame)(myrror_city_ocean_picture, 0);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, myrror_city_ocean_picture);
        }
    }
    if (city_list[city].city_spells[0x4B - 0x43] == 0) {
        if (city_list[city].city_spells[0x49 - 0x43] != 0) {
            if (city_list[city].plane == 0) Draw_Picture(x, y, arcanus_cloud_of_shadow_picture);
            else Draw_Picture(x, y, myrror_cloud_of_shadow_picture);
        } else if (city_list[city].city_spells[0x58 - 0x43] != 0) {
            if (city_list[city].plane == 0) Draw_Picture(x, y, arcanus_heavenly_light_picture);
            else Draw_Picture(x, y, myrror_heavenly_light_picture);
        } else if (city_list[city].city_spells[0x44 - 0x43] != 0) {
            if (city_list[city].plane == 0) Draw_Picture(x, y, arcanus_chaos_rift_picture);
            else Draw_Picture(x, y, myrror_chaos_rift_picture);
        } else if (Square_Is_Mountain(map_x - 1, map_y - 1, plane) == 1 || Square_Is_Mountain(map_x, map_y - 1, plane) == 1
            || Square_Is_Mountain(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Mountain(map_x, map_y, plane) == 1) {
            if (city_list[city].plane == 0) {
                Reset_Picture_Frame(arcanus_city_mountain_picture);
                Draw_Picture(x, y, arcanus_city_mountain_picture);
            } else {
                Reset_Picture_Frame(myrror_city_mountain_picture);
                Draw_Picture(x, y, myrror_city_mountain_picture);
            }
        } else if (Square_Is_Hills(map_x - 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y - 1, plane) == 1
            || Square_Is_Hills(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y, plane) == 1) {
            if (city_list[city].plane == 0) {
                Reset_Picture_Frame(arcanus_city_hills_picture);
                Draw_Picture(x, y, arcanus_city_hills_picture);
            } else {
                Reset_Picture_Frame(myrror_city_hills_picture);
                Draw_Picture(x, y, myrror_city_hills_picture);
            }
        } else {
            if (city_list[city].plane == 0) Draw_Picture(x, y, arcanus_city_plains_picture);
            else Draw_Picture(x, y, myrror_city_plains_picture);
        }
    }
}
/* Adds the three clickable areas of building (a building_data index, or 100 and up for a feature)
   drawn at (x, y) to city_view_areas, from its shape's boxes, its name label centred over them. */
void far Add_City_View_Areas(int x, int y, int building, int shape)
{
    int right;
    int left;
    int i;

    right = 0;
    left = 1000;
    for (i = 0; i < 3; i++) {
        city_view_areas[num_city_view_areas].building = building;
        city_view_areas[num_city_view_areas].x1 = x + city_view_area_boxes[shape][i][0];
        city_view_areas[num_city_view_areas].y1 = y + city_view_area_boxes[shape][i][1];
        city_view_areas[num_city_view_areas].x2 = x + city_view_area_boxes[shape][i][2];
        city_view_areas[num_city_view_areas].y2 = y + city_view_area_boxes[shape][i][3];
        city_view_areas[num_city_view_areas].label_y = y + 1;
        if (city_view_areas[num_city_view_areas].x1 < left) left = city_view_areas[num_city_view_areas].x1;
        if (city_view_areas[num_city_view_areas].x2 > right) right = city_view_areas[num_city_view_areas].x2;
        num_city_view_areas++;
    }
    for (i = num_city_view_areas - 3; i < num_city_view_areas; i++) {
        city_view_areas[i].label_x = (left + right) / 2 - 3;
    }
}
/*
 * Draws the small view of the outpost city at (x, y) on the new outpost screen, framed in black,
 * with the random numbers seeded by its square as in the city view, and steps its animation.
 */
void far Draw_Outpost_View(int city, int x, int y)
{
    int map_x;
    int map_y;
    int plane;   /* read, never used */
    long seed;

    seed = Get_Random_Seed();
    map_x = city_list[city].x;
    map_y = city_list[city].y;
    plane = city_list[city].plane;
    Set_Random_Seed((long)map_x * map_y + 0x2895);
    Draw_Outpost_View_Scene(city, x, y);
    city_view_frame = (city_view_frame + 1) % 10;
    Set_Random_Seed(seed);
    VGA_Draw_Line(x, y, x + 0x47, y, 0);
    VGA_Draw_Line(x, y + 0x41, x + 0x47, y + 0x41, 0);
    VGA_Draw_Line(x, y, x, y + 0x41, 0);
    VGA_Draw_Line(x + 0x47, y, x + 0x47, y + 0x41, 0);
}

/*
 * Draws the scene of the small outpost view of city at (x, y), clipped to it: a corner of the
 * city backdrop, its city spells, mountains or hills nearby, and one house of its race's kind.
 */
void far Draw_Outpost_View_Scene(int city, int x, int y)
{
    int map_x;
    int map_y;
    int plane;
    int i;
    int house_type;

    map_x = city_list[city].x;
    map_y = city_list[city].y;
    plane = city_list[city].plane;
    Set_Window(x, y, x + 0x47, y + 0x41);
    if (city_list[city].city_spells[0x54 - 0x43] != 0) {
        Set_Picture_Frame(small_gaias_blessing_picture, 0);
        Draw_Clipped_Picture(x - 0x41, y, small_gaias_blessing_picture);
    } else if (city_list[city].city_spells[0x4B - 0x43] != 0) {
        Set_Picture_Frame(small_flying_fortress_picture, 0);
        Draw_Clipped_Picture(x - 0x41, y, small_flying_fortress_picture);
    } else {
        Set_Picture_Frame(arcanus_city_backdrop_picture, 0);
        Draw_Clipped_Picture(x - 0x41, y, arcanus_city_backdrop_picture);
    }
    /* a stray 0 to Draw_Clipped_Picture in these two, as in the original */
    if (city_list[city].city_spells[0x4A - 0x43] != 0) {
        Set_Picture_Frame(small_famine_picture, 0);
        ((void (far *)(int, int, int, int))Draw_Clipped_Picture)(x - 0x41, y, small_famine_picture, 0);
    }
    if (city_list[city].city_spells[0x47 - 0x43] != 0) {
        Set_Picture_Frame(small_cursed_lands_picture, 0);
        ((void (far *)(int, int, int, int))Draw_Clipped_Picture)(x - 0x41, y, small_cursed_lands_picture, 0);
    }
    if (city_list[city].city_spells[0x4B - 0x43] == 0) {
        if (Square_Is_Mountain(map_x - 1, map_y - 1, plane) == 1 || Square_Is_Mountain(map_x, map_y - 1, plane) == 1
            || Square_Is_Mountain(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Mountain(map_x, map_y, plane) == 1) {
            Set_Picture_Frame(arcanus_city_mountain_picture, 0);
            Draw_Clipped_Picture(x - 0x41, y, arcanus_city_mountain_picture);
        } else if (Square_Is_Hills(map_x - 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y - 1, plane) == 1
            || Square_Is_Hills(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y, plane) == 1) {
            Set_Picture_Frame(arcanus_city_mountain_picture, 0);   /* the mountains, not the hills: so in the original */
            Draw_Clipped_Picture(x - 0x41, y, arcanus_city_hills_picture);
        }
    }
    if (city_list[city].city_spells[0x49 - 0x43] != 0) {
        Set_Picture_Frame(arcanus_cloud_of_shadow_picture, 0);
        for (i = 0; i <= city_view_frame; i++) Draw_Clipped_Picture(x - 0x41, y, arcanus_cloud_of_shadow_picture);
    }
    if (city_list[city].city_spells[0x58 - 0x43] != 0) {
        Set_Picture_Frame(arcanus_heavenly_light_picture, 0);
        for (i = 0; i <= city_view_frame; i++) Draw_Clipped_Picture(x - 0x41, y, arcanus_heavenly_light_picture);
    }
    if (city_list[city].city_spells[0x44 - 0x43] != 0) {
        Set_Picture_Frame(arcanus_chaos_rift_picture, 0);
        for (i = 0; i <= city_view_frame; i++) Draw_Clipped_Picture(x - 0x41, y, arcanus_chaos_rift_picture);
    }
    house_type = race_types[city_list[city].race].house_type;
    Set_Picture_Frame(city_house_pictures[house_type][1], 0);
    Draw_Clipped_Picture(x + 0x1E, y + 0x1E, city_house_pictures[house_type][1]);
    Reset_Window();
}



