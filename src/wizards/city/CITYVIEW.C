/*
 * The city view: laying out a city's buildings, houses, trees and roads on its grid, and drawing them
 * with the backdrop and the city's spells; and the small view of an outpost.
 */
#include "GLOBALS.H"
int new_building; /* building_data index, or a FEATURE_ constant, that dissolves in; -1 none */
int (far *city_view_grid)[CITY_VIEW_COLUMNS]; /* [row][column]: CITY_VIEW_ constants, 3 to 34 a
                                    building, or FEATURE_ constants */
int unused_vertical_mask_picture;
int horizontal_mask_picture;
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
/* per SHAPE_: three boxes x1, y1, x2, y2 from the lot's spot */
int city_view_area_boxes[5][3][4] = {
    {{0, -12, 18, 0}, {5, -20, 24, -13}, {19, -13, 24, -7}},
    {{0, -14, 29, 0}, {4, -17, 31, -4}, {7, -21, 35, -6}},
    {{0, -15, 19, 0}, {6, -20, 23, -6}, {10, -25, 30, -11}},
    {{0, -14, 29, 0}, {6, -19, 34, -5}, {11, -25, 39, -11}},
    {{6, -41, 30, -3}, {11, -47, 30, -42}, {25, -41, 30, -9}}
};

/* Starts new_building dissolving into the city view: each draw shows 10 percent more of it. */
void far Start_Building_Dissolve(void)
{
    new_building_percent = 0;
}

/*
 * Draws the city view of city at (x, y), its layout the same each time from the random numbers
 * seeded by its square. reserved_building (a building_data index, or a FEATURE_ constant;
 * else none) gets a lot even before the city has it, and as a feature is not drawn;
 * dissolve_building dissolves in, -1 none.
 */
void far Draw_City_View(int city, int x, int y, int reserved_building, int dissolve_building)
{
    int map_x;
    int map_y;
    int plane;
    int i;
    long seed;

    Build_Remap_Table_Range(7, 7);
    new_building = dissolve_building;
    /* the ground: Flying Fortress, Cursed Lands, Famine, Gaia's Blessing or none */
    if (city_list[city].city_spells[CITY_SPELL_FLYING_FORTRESS] != 0) {
        city_ground_frame = 1;
    } else if (city_list[city].city_spells[CITY_SPELL_CURSED_LANDS] != 0) {
        city_ground_frame = 0;
    } else if (city_list[city].city_spells[CITY_SPELL_FAMINE] != 0) {
        city_ground_frame = 2;
    } else if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] != 0) {
        city_ground_frame = 3;
    } else {
        city_ground_frame = 4;
    }
    /* only a building that takes a lot, or a feature */
    if (reserved_building < BUILDING_BARRACKS) reserved_building = BUILDING_NONE;
    if (reserved_building > BUILDING_MINERS_GUILD && reserved_building < FEATURE_SUMMONING_CIRCLE)
        reserved_building = BUILDING_NONE;
    seed = Get_Random_Seed();
    Mark_Space(screen_space);
    city_view_buf = Allocate_Next_Space_Block(screen_space, 0x4E2);
    city_view_areas =
        Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0xB0));
    city_view_grid = (int (far *)[23])Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0x2C));
    map_x = city_list[city].x;
    map_y = city_list[city].y;
    plane = city_list[city].plane;
    Set_Random_Seed((long)map_x * map_y + 10389);
    city_has_fortress = 0;
    city_has_summoning_circle = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_fortresses[i].active == 1) {
            if (wizard_fortresses[i].x == map_x && wizard_fortresses[i].y == map_y
                && wizard_fortresses[i].plane == plane) {
                city_has_fortress = 1;
            }
            if (city_list[city].x == wizard_records[i].summoning_circle_x
                && city_list[city].y == wizard_records[i].summoning_circle_y
                && city_list[city].plane == wizard_records[i].summoning_circle_plane) {
                city_has_summoning_circle = 1;
            }
        }
    }
    Draw_City_Backdrop(city, x, y, map_x, map_y, plane);
    Lay_Out_City_View_Grid(city, reserved_building);
    Draw_City_Ground_And_Roads(x, y);
    Draw_City_View_Grid(city, x, y, reserved_building);
    Draw_City_View_Spells(city, x, y);
    city_view_frame = (city_view_frame + 1) % 9;
    city_backdrop_frame = (city_backdrop_frame + 1) % 12;
    city_wall_spell_frame = (city_wall_spell_frame + 1) % 4;
    Set_Random_Seed(seed);
    VGA_Draw_Line(x, y, x + 204, y, 0);
    VGA_Draw_Line(x, y + 95, x + 204, y + 95, 0);
    VGA_Draw_Line(x, y, x, y + 95, 0);
    VGA_Draw_Line(x + 204, y, x + 204, y + 95, 0);
    if (new_building_percent < 100) new_building_percent += 10;
    Undo_Space_To_Mark(screen_space);
}

/*
 * Keeps the roads (grid cells -5) that run beside a taken cell (lot, house, building or feature),
 * joins kept roads that meet at neighboring crossings, then draws the city ground with every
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
       it is taken; setting the loop counter to 1000 ends the search. */
    for (col = 0; col < 4; col++) {
        if (city_view_grid[1][col] > 0) {
            for (j = 0; j < 4; j++) city_view_grid[0][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[1][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[0][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[1][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[0][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[1][col] > 0) {
            /* BUG: in the city view the right-hand end of the back road can be erased though
               houses or buildings stand along it, and the stretch of the second road below it is
               kept or erased by what stands along the back road, not along itself. This loop tests
               row 1's cells under row 0's road from column 14 to 17 but marks row 5's stretch
               there as kept (-5), not row 0's, and no loop tests row 5's own neighbors there. */
            for (j = 14; j < 18; j++) city_view_grid[5][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }

    for (col = 1; col < 4; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 0; j < 4; j++) city_view_grid[5][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[5][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[5][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 19; col < CITY_VIEW_COLUMNS; col++) {
        if (city_view_grid[4][col] > 0 || city_view_grid[6][col] > 0) {
            for (j = 19; j < CITY_VIEW_COLUMNS; j++) city_view_grid[5][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }

    /* BUG: a house, tree or rock just left of where the third road begins is missing from the
       city view whenever a house, building or feature stands behind it or behind or in front of
       the road's start, as the ship buildings' lot always does. This loop starts at column 2,
       where row 9 has no road (it begins at column 3), so it marks cell [9][2] as kept road
       (-5), which Draw_City_View_Grid does not draw. */
    for (col = 2; col < 4; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 2; j < 4; j++) city_view_grid[9][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[9][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[9][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 14; j < 18; j++) city_view_grid[9][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 19; col < CITY_VIEW_COLUMNS; col++) {
        if (city_view_grid[8][col] > 0 || city_view_grid[10][col] > 0) {
            for (j = 19; j < CITY_VIEW_COLUMNS; j++) city_view_grid[9][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }

    for (col = 5; col < 9; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 5; j < 9; j++) city_view_grid[14][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 10; j < 13; j++) city_view_grid[14][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 14; j < 18; j++) city_view_grid[14][j] = CITY_VIEW_KEPT_ROAD;
            col = 1000;
        }
    }
    for (col = 19; col < CITY_VIEW_COLUMNS; col++) {
        if (city_view_grid[13][col] > 0) {
            for (j = 19; j < CITY_VIEW_COLUMNS; j++) city_view_grid[14][j] = CITY_VIEW_KEPT_ROAD;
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
                for (k = 1; k < 5; k++) city_view_grid[k][col] = CITY_VIEW_KEPT_ROAD;
                row = 1000;
            }
        }
        for (row = 6; row < 9; row++) {
            if (city_view_grid[row][col - 1] > 0 || city_view_grid[row][col + 1] > 0) {
                for (k = 6; k < 9; k++) city_view_grid[k][col] = CITY_VIEW_KEPT_ROAD;
                row = 1000;
            }
        }
        for (row = 10; row < 14; row++) {
            if (city_view_grid[row][col - 1] > 0 || city_view_grid[row][col + 1] > 0) {
                for (k = 10; k < 14; k++) city_view_grid[k][col] = CITY_VIEW_KEPT_ROAD;
                row = 1000;
            }
        }
    }

    /* A crossing with a kept road beside it is joined to each neighboring crossing, along its
       row or column, that also has one. */
    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            cross_col = road_columns[j];
            cross_row = road_rows[k];
            roads = 0;
            if (city_view_grid[cross_row - 1][cross_col] == CITY_VIEW_KEPT_ROAD && cross_row > 0) roads++;
            if (city_view_grid[cross_row + 1][cross_col] == CITY_VIEW_KEPT_ROAD && cross_row < 14) roads++;
            if (city_view_grid[cross_row][cross_col - 1] == CITY_VIEW_KEPT_ROAD && cross_col > 0) roads++;
            if (city_view_grid[cross_row][cross_col + 1] == CITY_VIEW_KEPT_ROAD && cross_col < 22) roads++;
            if (roads > 0) {
                if (j > 0 && city_view_grid[cross_row][cross_col - 1] != CITY_VIEW_KEPT_ROAD) {
                    next_col = road_columns[j - 1];
                    next_row = cross_row;
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == CITY_VIEW_KEPT_ROAD && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == CITY_VIEW_KEPT_ROAD && next_col < 22) roads++;
                    if (roads > 0) {
                        for (col = next_col + 1; col < cross_col; col++)
                            city_view_grid[cross_row][col] = CITY_VIEW_KEPT_ROAD;
                    }
                }
                if (j < 3 && city_view_grid[cross_row][cross_col + 1] != CITY_VIEW_KEPT_ROAD) {
                    next_col = road_columns[j + 1];
                    next_row = cross_row;
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == CITY_VIEW_KEPT_ROAD && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == CITY_VIEW_KEPT_ROAD && next_col < 22) roads++;
                    if (roads > 0) {
                        for (col = cross_col + 1; col < next_col; col++)
                            city_view_grid[cross_row][col] = CITY_VIEW_KEPT_ROAD;
                    }
                }
                if (k > 0 && city_view_grid[cross_row - 1][cross_col] != CITY_VIEW_KEPT_ROAD) {
                    next_col = cross_col;
                    next_row = road_rows[k - 1];
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == CITY_VIEW_KEPT_ROAD && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == CITY_VIEW_KEPT_ROAD && next_col < 22) roads++;
                    if (roads > 0) {
                        for (row = next_row + 1; row < cross_row; row++)
                            city_view_grid[row][cross_col] = CITY_VIEW_KEPT_ROAD;
                    }
                }
                if (k < 3 && city_view_grid[cross_row + 1][cross_col] != CITY_VIEW_KEPT_ROAD) {
                    next_col = cross_col;
                    next_row = road_rows[k + 1];
                    roads = 0;
                    if (city_view_grid[next_row - 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row > 0) roads++;
                    if (city_view_grid[next_row + 1][next_col] == CITY_VIEW_KEPT_ROAD && next_row < 14) roads++;
                    if (city_view_grid[next_row][next_col - 1] == CITY_VIEW_KEPT_ROAD && next_col > 0) roads++;
                    if (city_view_grid[next_row][next_col + 1] == CITY_VIEW_KEPT_ROAD && next_col < 22) roads++;
                    if (roads > 0) {
                        for (row = cross_row + 1; row < next_row; row++)
                            city_view_grid[row][cross_col] = CITY_VIEW_KEPT_ROAD;
                    }
                }
            }
        }
    }

    /* A crossing that two kept roads meet is kept too. */
    roads = 0;
    if (city_view_grid[0][3] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[0][5] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[1][4] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[0][4] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[0][8] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[0][10] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[1][9] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[0][9] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[0][12] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[0][14] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[1][13] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[0][13] = CITY_VIEW_KEPT_ROAD;

    roads = 0;
    if (city_view_grid[5][3] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[5][5] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[6][4] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[4][4] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[5][4] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[5][8] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[5][10] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[6][9] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[4][9] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[5][9] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[5][12] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[5][14] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[6][13] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[4][13] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[5][13] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[5][17] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[5][19] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[6][18] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[4][18] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[5][18] = CITY_VIEW_KEPT_ROAD;

    roads = 0;
    if (city_view_grid[9][3] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[9][5] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[10][4] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[8][4] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[9][4] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[9][8] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[9][10] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[10][9] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[8][9] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[9][9] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[9][12] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[9][14] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[10][13] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[8][13] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[9][13] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[9][17] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[9][19] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[10][18] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[8][18] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[9][18] = CITY_VIEW_KEPT_ROAD;

    roads = 0;
    if (city_view_grid[14][3] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[14][5] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[13][4] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[14][4] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[14][8] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[14][10] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[13][9] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[14][9] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[14][12] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[14][14] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[13][13] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[14][13] = CITY_VIEW_KEPT_ROAD;
    roads = 0;
    if (city_view_grid[14][17] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[14][19] == CITY_VIEW_KEPT_ROAD) roads++;
    if (city_view_grid[13][18] == CITY_VIEW_KEPT_ROAD) roads++;
    if (roads > 1) city_view_grid[14][18] = CITY_VIEW_KEPT_ROAD;

    Set_Picture_Frame(city_ground_picture, city_ground_frame);
    Draw_Picture_To_Bitmap(city_ground_picture, city_view_buf);
    /* horizontal_mask_picture (CITYSCAP entry 109) goes to work_picture_buf, which nothing reads before it is
       drawn over. */
    Reset_Picture_Frame(horizontal_mask_picture, 0);
    Draw_Picture_To_Bitmap(horizontal_mask_picture, work_picture_buf);
    Erase_Unused_City_Roads(city_view_buf);
    Draw_Bitmap(x + 1, y + 17, city_view_buf);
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
        if (city_view_grid[0][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 + 29, 4, bitmap);
        }
    }
    if (city_view_grid[0][4] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(69, 4, bitmap);
        if (city_view_grid[0][3] == CITY_VIEW_ROAD || city_view_grid[0][5] == CITY_VIEW_ROAD) {
            Erase_Crossing_Road_Piece(72, 1, bitmap);
        }
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[0][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 + 27, 4, bitmap);
        }
    }
    if (city_view_grid[0][9] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(117, 4, bitmap);
        if (city_view_grid[0][8] == CITY_VIEW_ROAD || city_view_grid[0][10] == CITY_VIEW_ROAD) {
            Erase_Crossing_Road_Piece(120, 1, bitmap);
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[0][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 + 25, 4, bitmap);
        }
    }
    if (city_view_grid[0][13] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(154, 4, bitmap);
        if (city_view_grid[0][12] == CITY_VIEW_ROAD || city_view_grid[0][14] == CITY_VIEW_ROAD) {
            Erase_Crossing_Road_Piece(157, 1, bitmap);
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[0][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 + 22, 4, bitmap);
        }
    }

    /* The road along grid row 5. */
    for (col = 1; col < 4; col++) {
        if (city_view_grid[5][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 + 6, 27, bitmap);
        }
    }
    if (city_view_grid[5][4] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(46, 27, bitmap);
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[5][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 + 4, 27, bitmap);
        }
    }
    if (city_view_grid[5][9] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(94, 27, bitmap);
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[5][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 + 2, 27, bitmap);
        }
    }
    if (city_view_grid[5][13] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(131, 27, bitmap);
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[5][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10, 27, bitmap);
        }
    }
    if (city_view_grid[5][18] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(180, 27, bitmap);
    }
    if (city_view_grid[5][19] == CITY_VIEW_ROAD) {
        Erase_Row_Road_Piece(188, 27, bitmap);
    }

    /* The road along grid row 9. */
    for (col = 3; col < 4; col++) {
        if (city_view_grid[9][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 12, 45, bitmap);
        }
    }
    if (city_view_grid[9][4] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(28, 45, bitmap);
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[9][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 14, 45, bitmap);
        }
    }
    if (city_view_grid[9][9] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(76, 45, bitmap);
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[9][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 16, 45, bitmap);
        }
    }
    if (city_view_grid[9][13] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(113, 45, bitmap);
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[9][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 19, 45, bitmap);
        }
    }
    if (city_view_grid[9][18] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(161, 45, bitmap);
    }
    for (col = 19; col < 22; col++) {
        if (city_view_grid[9][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 21, 45, bitmap);
        }
    }

    /* The road along grid row 14, the bottom one. */
    if (city_view_grid[14][4] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(5, 68, bitmap);
        Erase_Crossing_Road_Piece(0, 68, bitmap);
        Erase_Crossing_Road_Piece(2, 71, bitmap);
    }
    for (col = 5; col < 9; col++) {
        if (city_view_grid[14][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 37, 68, bitmap);
        }
    }
    if (city_view_grid[14][9] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(53, 68, bitmap);
        if (city_view_grid[14][8] == CITY_VIEW_ROAD || city_view_grid[14][10] == CITY_VIEW_ROAD) {
            Erase_Crossing_Road_Piece(52, 71, bitmap);
        }
    }
    for (col = 10; col < 13; col++) {
        if (city_view_grid[14][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 39, 68, bitmap);
        }
    }
    if (city_view_grid[14][13] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(91, 68, bitmap);
        if (city_view_grid[14][12] == CITY_VIEW_ROAD || city_view_grid[14][14] == CITY_VIEW_ROAD) {
            Erase_Crossing_Road_Piece(89, 71, bitmap);
        }
    }
    for (col = 14; col < 18; col++) {
        if (city_view_grid[14][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 41, 68, bitmap);
        }
    }
    if (city_view_grid[14][18] == CITY_VIEW_ROAD) {
        Erase_Crossing_Road_Piece(139, 68, bitmap);
        if (city_view_grid[14][17] == CITY_VIEW_ROAD || city_view_grid[14][19] == CITY_VIEW_ROAD) {
            Erase_Crossing_Road_Piece(137, 71, bitmap);
        }
    }
    for (col = 19; col < CITY_VIEW_COLUMNS; col++) {
        if (city_view_grid[14][col] == CITY_VIEW_ROAD) {
            Erase_Row_Road_Piece(col * 10 - 44, 68, bitmap);
        }
    }

    /* The roads down grid columns 4, 9, 13 and 18, between the row roads: each grid row lies
       5 pixels lower and 5 further left. */
    for (row = 1; row < 5; row++) {
        if (city_view_grid[row][4] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(70 - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][4] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(72 - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][4] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(74 - row * 5, row * 5 - 5, bitmap);
        }
    }
    for (row = 1; row < 5; row++) {
        if (city_view_grid[row][9] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(118 - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][9] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(120 - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][9] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(122 - row * 5, row * 5 - 5, bitmap);
        }
    }
    for (row = 1; row < 5; row++) {
        if (city_view_grid[row][13] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(156 - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][13] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(158 - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][13] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(160 - row * 5, row * 5 - 5, bitmap);
        }
    }
    for (row = 2; row < 5; row++) {
        if (city_view_grid[row][18] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(204 - row * 5, row * 5 - 1, bitmap);
        }
    }
    for (row = 6; row < 9; row++) {
        if (city_view_grid[row][18] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(206 - row * 5, row * 5 - 3, bitmap);
        }
    }
    for (row = 10; row < 14; row++) {
        if (city_view_grid[row][18] == CITY_VIEW_ROAD) {
            Erase_Column_Road_Piece(208 - row * 5, row * 5 - 5, bitmap);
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

    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    pixels = Segment_To_Far_Pointer(bitmap);
    pos = height * x + y + 18;   /* 16-byte header, then row y + 2 of column x */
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

    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    pixels = Segment_To_Far_Pointer(bitmap);
    pos = height * x + y + 18;   /* 16-byte header, then row y + 2 of column x */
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

    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    pixels = Segment_To_Far_Pointer(bitmap);
    pos = height * x + y + 23;   /* 16-byte header, then row y + 7 of column x */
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
 * Draws what stands on city's grid in the city view at (x, y): houses, trees, rocks, its buildings
 * (sold ones as rubble), its features but reserved_building, and its City Walls, adding their areas.
 */
void far Draw_City_View_Grid(int city, int x, int y, int reserved_building)
{
    int col;
    int row;
    int house_type;
    int offset;          /* a tree's or rock's random shift, 0 .. 2 */
    int cell;
    int picture;
    register int screen_x;
    register int screen_y;

    num_city_view_areas = 0;
    house_type = race_types[city_list[city].race].house_type;
    for (row = 1; row < CITY_VIEW_ROWS; row++) {
        for (col = 0; col < CITY_VIEW_COLUMNS; col++) {
            /* each grid row 5 pixels lower and as far left, each column 10 right; 2 less
               from rows 5, 9 and 14 and from columns 4, 9, 14 and 19 on */
            screen_y = (row - 1) * 5;
            if (row > 4) screen_y -= 2;
            if (row > 8) screen_y -= 2;
            if (row > 13) screen_y -= 2;
            screen_y += y + 27;
            screen_x = col * 10;
            if (col > 3) screen_x -= 2;
            if (col > 8) screen_x -= 2;
            if (col > 13) screen_x -= 2;
            if (col > 18) screen_x -= 2;
            screen_x += x + 27 - (screen_y - y - 27);
            cell = city_view_grid[row][col];
            if (cell == CITY_VIEW_HOUSE && x + 195 > screen_x) {
                Draw_Picture(screen_x, screen_y - 19, city_house_pictures[house_type][Roll_Die(5) - 1]);
            }
            if (cell == CITY_VIEW_TREE) {
                offset = Roll_Die(3) - 1;
                if (x + 0xC3 > screen_x + offset) {
                    Draw_Picture(screen_x + offset, screen_y - 6 - offset, city_tree_pictures[Roll_Die(3) - 1]);
                }
            }
            if (cell == CITY_VIEW_ROCK) {
                offset = Roll_Die(3) - 1;
                if (x + 0xC3 > screen_x + offset) {
                    Draw_Picture(screen_x + offset, screen_y - 6, city_rock_pictures[Roll_Die(3) - 1]);
                }
            }
            if (cell >= BUILDING_BARRACKS && cell <= BUILDING_MINERS_GUILD) {
                Add_City_View_Areas(screen_x, screen_y, cell, building_data[cell].shape);
                if (city_list[city].buildings[cell] == SOLD) {
                    picture = sold_building_pictures[building_data[cell].shape];
                    Set_Picture_Frame(picture, city_view_frame);
                    Set_Bitmap_Remap_Flag(work_picture_buf);
                    Draw_Picture_To_Bitmap(picture, work_picture_buf);
                } else {
                    Set_Picture_Frame(building_pictures[cell], city_view_frame);
                    Draw_Picture_To_Bitmap(building_pictures[cell], work_picture_buf);
                    if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                    Set_Bitmap_Remap_Flag(work_picture_buf);
                }
                Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                /* Evil Presence over the Shrine, Temple and Parthenon */
                /* BUG: Evil Presence's picture is not drawn over a Cathedral in the city view,
                   though the spell acts on it as on the Shrine, Temple and Parthenon. The test is
                   cell <= BUILDING_PARTHENON where BUILDING_CATHEDRAL was meant. Fixed in CP 1.60
                   (W253FIX). */
                if (cell >= BUILDING_SHRINE && cell <= BUILDING_PARTHENON
                    && city_list[city].city_spells[CITY_SPELL_EVIL_PRESENCE] != 0) {
                    Set_Picture_Frame(evil_presence_picture, city_view_frame);
                    Draw_Picture_To_Bitmap(evil_presence_picture, work_picture_buf);
                    if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                    Set_Bitmap_Remap_Flag(work_picture_buf);
                    Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                }
            }
            if (cell == FEATURE_DARK_RITUALS && reserved_building != FEATURE_DARK_RITUALS) {
                Set_Picture_Frame(dark_rituals_picture, city_view_frame);
                Draw_Picture_To_Bitmap(dark_rituals_picture, work_picture_buf);
                if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                Add_City_View_Areas(screen_x, screen_y, FEATURE_DARK_RITUALS, SHAPE_3X2);
            }
            if (cell == FEATURE_SUMMONING_CIRCLE && reserved_building != FEATURE_SUMMONING_CIRCLE) {
                Set_Picture_Frame(summoning_circle_picture, city_view_frame);
                Draw_Picture_To_Bitmap(summoning_circle_picture, work_picture_buf);
                if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                Add_City_View_Areas(screen_x, screen_y, FEATURE_SUMMONING_CIRCLE, SHAPE_3X2);
            }
            if (cell == FEATURE_EARTH_GATE && reserved_building != FEATURE_EARTH_GATE) {
                Set_Picture_Frame(earth_gate_picture, city_view_frame);
                Draw_Picture_To_Bitmap(earth_gate_picture, work_picture_buf);
                if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                Add_City_View_Areas(screen_x, screen_y, FEATURE_EARTH_GATE, SHAPE_2X2);
            }
            if (cell == FEATURE_STREAM_OF_LIFE && reserved_building != FEATURE_STREAM_OF_LIFE) {
                Set_Picture_Frame(stream_of_life_picture, city_view_frame);
                Draw_Picture_To_Bitmap(stream_of_life_picture, work_picture_buf);
                if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Set_Bitmap_Remap_Flag(work_picture_buf);   /* twice, to no further effect */
                Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                Add_City_View_Areas(screen_x, screen_y, FEATURE_STREAM_OF_LIFE, SHAPE_2X2);
            }
            if (cell == FEATURE_ASTRAL_GATE && reserved_building != FEATURE_ASTRAL_GATE) {
                Set_Picture_Frame(astral_gate_picture, city_view_frame);
                Draw_Picture_To_Bitmap(astral_gate_picture, work_picture_buf);
                if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                Add_City_View_Areas(screen_x, screen_y, FEATURE_ASTRAL_GATE, SHAPE_2X2);
            }
            if (cell == FEATURE_FORTRESS && reserved_building != FEATURE_FORTRESS) {
                Set_Picture_Frame(fortress_picture, city_view_frame);
                Draw_Picture_To_Bitmap(fortress_picture, work_picture_buf);
                if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(screen_x, screen_y - 47, work_picture_buf);
                Add_City_View_Areas(screen_x, screen_y, FEATURE_FORTRESS, SHAPE_FORTRESS);
            }
            if (cell == FEATURE_ALTAR_OF_BATTLE && reserved_building != FEATURE_ALTAR_OF_BATTLE) {
                Set_Picture_Frame(altar_of_battle_picture, city_view_frame);
                Draw_Picture_To_Bitmap(altar_of_battle_picture, work_picture_buf);
                if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
                Set_Bitmap_Remap_Flag(work_picture_buf);
                Draw_Bitmap(screen_x, screen_y - 32, work_picture_buf);
                Add_City_View_Areas(screen_x, screen_y, FEATURE_ALTAR_OF_BATTLE, SHAPE_3X2);
            }
        }
    }
    /* City Walls, along the foot of the view, with one area of its own */
    if (city_list[city].buildings[BUILDING_CITY_WALLS] == BUILT) {
        Set_Picture_Frame(city_walls_picture, 0);
        Draw_Picture_To_Bitmap(city_walls_picture, work_picture_buf);
        /* BUG: newly built City Walls appear in the city view at once instead of dissolving
           in. new_building (35 for City Walls) is compared with cell, still the last grid cell
           (row 14's road, -2 or -5), not with 35. */
        if (cell == new_building) Dissolve_Bitmap(work_picture_buf, new_building_percent);
        Set_Bitmap_Remap_Flag(work_picture_buf);
        Draw_Bitmap(x, y + 82, work_picture_buf);
        city_view_areas[num_city_view_areas].building = BUILDING_CITY_WALLS;
        city_view_areas[num_city_view_areas].x1 = x;
        city_view_areas[num_city_view_areas].y1 = y + 82;
        city_view_areas[num_city_view_areas].x2 = x + 204;
        city_view_areas[num_city_view_areas].y2 = y + 93;
        city_view_areas[num_city_view_areas].label_x = x + 102;
        city_view_areas[num_city_view_areas].label_y = y + 85;
        num_city_view_areas++;
    }
}

/*
 * Lays out city's grid (city_view_grid) for the city view: its edges and roads, a lot near the
 * middle for each building and feature it has and for reserved_building, by the lot's shape,
 * houses by its population, trees and rocks by its terrain, then each one's number in its lot;
 * it also empties city_view_areas for the drawing that follows.
 */
void far Lay_Out_City_View_Grid(int city, int reserved_building)
{
    int j;
    int k;
    int num_lots_2x2;     /* lots of building_data shape 0, 2 wide by 2 */
    int num_lots_2x3;     /* shape 2, 2 wide by 3 */
    int num_lots_3x2;     /* shape 1, 3 wide by 2 */
    int num_lots_3x3;     /* shape 3 */
    int used_lots_2x2;
    int used_lots_2x3;
    int used_lots_3x2;
    int used_lots_3x3;
    int tries;
    int x;                /* grid column */
    int y;                /* grid row */
    int spread;           /* how far from the middle a lot or cell may fall */
    int num_trees;
    int num_rocks;
    int built;
    int num_houses;
    int lot_2x2_x[14];    /* each lot's top left cell */
    int lot_2x2_y[14];
    int lot_2x3_x[8];
    int lot_2x3_y[8];
    int lot_3x2_x[8];
    int lot_3x2_y[8];
    int lot_3x3_x[8];
    int lot_3x3_y[8];
    int i;

    /* the corners off the ground, the fortress's lot, then the roads */
    for (i = 1; i < CITY_VIEW_ROWS; i++)
        for (j = 0; j < CITY_VIEW_COLUMNS; j++)
            city_view_grid[i][j] = CITY_VIEW_EMPTY;
    for (i = 4; i < CITY_VIEW_ROWS; i++) city_view_grid[i][0] = CITY_VIEW_OFF_GROUND;
    for (i = 7; i < CITY_VIEW_ROWS; i++) city_view_grid[i][1] = CITY_VIEW_OFF_GROUND;
    for (i = 10; i < CITY_VIEW_ROWS; i++) city_view_grid[i][2] = CITY_VIEW_OFF_GROUND;
    for (i = 12; i < CITY_VIEW_ROWS; i++) city_view_grid[i][3] = CITY_VIEW_OFF_GROUND;
    for (j = 19; j < CITY_VIEW_COLUMNS; j++)
        for (i = 0; i < 5; i++)
            city_view_grid[i][j] = CITY_VIEW_OFF_GROUND;
    city_view_grid[6][21] = CITY_VIEW_OFF_GROUND;
    city_view_grid[6][22] = CITY_VIEW_OFF_GROUND;
    city_view_grid[7][22] = CITY_VIEW_OFF_GROUND;
    city_view_grid[0][18] = CITY_VIEW_OFF_GROUND;
    if (city_has_fortress == 1 || reserved_building == FEATURE_FORTRESS) {
        for (j = 10; j < 13; j++)
            for (i = 6; i < 9; i++)
                city_view_grid[i][j] = CITY_VIEW_LOT;
        for (i = 1; i <= 2; i++) city_view_grid[i][7] = CITY_VIEW_OFF_GROUND;
        for (i = 1; i <= 2; i++) city_view_grid[i][8] = CITY_VIEW_OFF_GROUND;
        for (i = 3; i <= 4; i++) city_view_grid[i][10] = CITY_VIEW_OFF_GROUND;
    }
    city_view_grid[7][22] = CITY_VIEW_OFF_GROUND;
    city_view_grid[8][22] = CITY_VIEW_OFF_GROUND;
    city_view_grid[7][21] = CITY_VIEW_OFF_GROUND;
    city_view_grid[8][21] = CITY_VIEW_OFF_GROUND;
    for (j = 0; j < 18; j++) city_view_grid[0][j] = CITY_VIEW_ROAD;
    for (j = 1; j < CITY_VIEW_COLUMNS; j++) city_view_grid[5][j] = CITY_VIEW_ROAD;
    for (j = 3; j < CITY_VIEW_COLUMNS; j++) city_view_grid[9][j] = CITY_VIEW_ROAD;
    for (j = 4; j < CITY_VIEW_COLUMNS; j++) city_view_grid[14][j] = CITY_VIEW_ROAD;
    for (i = 0; i < CITY_VIEW_ROWS; i++) city_view_grid[i][4] = CITY_VIEW_ROAD;
    for (i = 0; i < CITY_VIEW_ROWS; i++) city_view_grid[i][9] = CITY_VIEW_ROAD;
    for (i = 0; i < CITY_VIEW_ROWS; i++) city_view_grid[i][13] = CITY_VIEW_ROAD;
    for (i = 1; i < CITY_VIEW_ROWS; i++) city_view_grid[i][18] = CITY_VIEW_ROAD;

    /* The lots each shape needs; the Ship Wrights Guild, Ship Yard and Maritime Guild (12 .. 14)
       share one fixed lot at the left edge, 2 wide by 3. */
    num_lots_2x2 = 0;
    num_lots_2x3 = 0;
    num_lots_3x2 = 0;
    num_lots_3x3 = 0;
    for (k = BUILDING_BARRACKS; k <= BUILDING_MINERS_GUILD; k++) {
        built = city_list[city].buildings[k];
        if ((built >= 1 || k == reserved_building) && k != BUILDING_SHIP_YARD
            && k != BUILDING_SHIP_WRIGHTS_GUILD && k != BUILDING_MARITIME_GUILD) {
            switch (building_data[k].shape) {
            case SHAPE_2X2: num_lots_2x2++; break;
            case SHAPE_3X2: num_lots_3x2++; break;
            case SHAPE_2X3: num_lots_2x3++; break;
            case SHAPE_3X3: num_lots_3x3++; break;
            }
        }
    }
    /* Summoning Circle, Earth Gate, Stream of Life, Astral Gate, Dark Rituals, Altar of Battle */
    if (city_has_summoning_circle != 0 || reserved_building == FEATURE_SUMMONING_CIRCLE) num_lots_3x2++;
    if (city_list[city].city_spells[CITY_SPELL_EARTH_GATE] != 0 || reserved_building == FEATURE_EARTH_GATE)
        num_lots_2x2++;
    if (city_list[city].city_spells[CITY_SPELL_STREAM_OF_LIFE] != 0
        || reserved_building == FEATURE_STREAM_OF_LIFE)
        num_lots_2x2++;
    if (city_list[city].city_spells[CITY_SPELL_ASTRAL_GATE] != 0
        || reserved_building == FEATURE_ASTRAL_GATE)
        num_lots_2x2++;
    if (city_list[city].city_spells[CITY_SPELL_DARK_RITUALS] != 0
        || reserved_building == FEATURE_DARK_RITUALS)
        num_lots_3x2++;
    if (city_list[city].city_spells[CITY_SPELL_ALTAR_OF_BATTLE] != 0
        || reserved_building == FEATURE_ALTAR_OF_BATTLE)
        num_lots_3x2++;
    for (k = 12; k <= 14; k++) {
        if (city_list[city].buildings[k] >= BUILT || k == reserved_building) {
            for (i = 6; i < 9; i++)
                for (j = 2; j < 4; j++)
                    city_view_grid[i][j] = CITY_VIEW_LOT;
        }
    }

    /* Each lot at a random spot round grid row 6, column 10, the spot spreading wider as it
       goes; after 500 tries without room one lot fewer is wanted. The largest go first. */
    spread = 3;
    k = 0;
    tries = 0;
    while (k < num_lots_3x3) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 20 && y >= 0 && y < 12) {
            if (city_view_grid[y][x] == CITY_VIEW_EMPTY && city_view_grid[y][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y][x + 2] == CITY_VIEW_EMPTY
                && city_view_grid[y + 1][x] == CITY_VIEW_EMPTY && city_view_grid[y + 1][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y + 1][x + 2] == CITY_VIEW_EMPTY
                && city_view_grid[y + 2][x] == CITY_VIEW_EMPTY && city_view_grid[y + 2][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y + 2][x + 2] == CITY_VIEW_EMPTY) {
                tries = 0;
                lot_3x3_x[k] = x;
                lot_3x3_y[k] = y;
                k++;
                for (i = 0; i < 3; i++)
                    for (j = 0; j < 3; j++)
                        city_view_grid[y + i][x + j] = CITY_VIEW_LOT;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                num_lots_3x3--;
            }
        }
        if (spread < 30) spread++;
    }

    spread = 3;
    k = 0;
    tries = 0;
    while (k < num_lots_3x2) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 20 && y >= 0 && y < 13) {
            if (city_view_grid[y][x] == CITY_VIEW_EMPTY && city_view_grid[y][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y][x + 2] == CITY_VIEW_EMPTY
                && city_view_grid[y + 1][x] == CITY_VIEW_EMPTY && city_view_grid[y + 1][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y + 1][x + 2] == CITY_VIEW_EMPTY) {
                tries = 0;
                lot_3x2_x[k] = x;
                lot_3x2_y[k] = y;
                k++;
                for (i = 0; i < 2; i++)
                    for (j = 0; j < 3; j++)
                        city_view_grid[y + i][x + j] = CITY_VIEW_LOT;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                num_lots_3x2--;
            }
        }
        if (spread < 30 && Roll_Die(3) == 1) spread++;
    }

    spread = 3;
    k = 0;
    tries = 0;
    while (k < num_lots_2x3) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 21 && y >= 0 && y < 12) {
            if (city_view_grid[y][x] == CITY_VIEW_EMPTY && city_view_grid[y][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y + 1][x] == CITY_VIEW_EMPTY && city_view_grid[y + 1][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y + 2][x] == CITY_VIEW_EMPTY && city_view_grid[y + 2][x + 1] == CITY_VIEW_EMPTY) {
                tries = 0;
                lot_2x3_x[k] = x;
                lot_2x3_y[k] = y;
                k++;
                for (i = 0; i < 3; i++)
                    for (j = 0; j < 2; j++)
                        city_view_grid[y + i][x + j] = CITY_VIEW_LOT;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                num_lots_2x3--;
            }
        }
        if (spread < 30 && Roll_Die(3) == 1) spread++;
    }

    spread = 3;
    k = 0;
    tries = 0;
    while (k < num_lots_2x2) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 21 && y >= 0 && y < 13) {
            if (city_view_grid[y][x] == CITY_VIEW_EMPTY && city_view_grid[y][x + 1] == CITY_VIEW_EMPTY
                && city_view_grid[y + 1][x] == CITY_VIEW_EMPTY && city_view_grid[y + 1][x + 1] == CITY_VIEW_EMPTY) {
                tries = 0;
                /* BUG: in a city with all 12 small buildings that can stand at once and Earth Gate,
                   Stream of Life and Astral Gate, the city view draws Earth Gate out of its lot,
                   and the Miners Guild in a place set by the city's population, at times beside
                   the view or not at all, each over whatever stood there. The arrays hold 14
                   lots: the 15th's row is written over the first lot's column, lot_2x2_x[0], and
                   its column over num_houses, which is set to 8 times the population before the
                   lot is used. */
                lot_2x2_x[k] = x;
                lot_2x2_y[k] = y;
                k++;
                for (i = 0; i < 2; i++)
                    for (j = 0; j < 2; j++)
                        city_view_grid[y + i][x + j] = CITY_VIEW_LOT;
            }
            tries++;
            if (tries > 500) {
                tries = 0;
                num_lots_2x2--;
            }
        }
        if (spread < 30 && Roll_Die(3) == 1) spread++;
    }

    /* Eight houses per thousand people, at least one, on empty cells round the middle; a cell
       found taken is retried three times in four. */
    num_houses = city_list[city].population << 3;
    if (num_houses == 0) num_houses = 1;
    spread = 3;
    for (k = 0; k < num_houses; k++) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 23 && y >= 0 && y < 15 && city_view_grid[y][x] == CITY_VIEW_EMPTY) {
            city_view_grid[y][x] = CITY_VIEW_HOUSE;
        } else {
            if (spread < 30 && Roll_Die(4) == 1) spread++;
            if (Roll_Die(4) != 1) k--;
        }
    }

    /* Many trees in a forest or with tree houses, many rocks on mountains or hills; a cell found
       taken is retried one time in two. */
    if (Square_Is_Forest(city_list[city].x, city_list[city].y, city_list[city].plane) == 1
        || race_types[city_list[city].race].house_type == HOUSES_TREES) {
        num_trees = Roll_Die(20) + 80;
    } else {
        num_trees = Roll_Die(8) + Roll_Die(8) + 5;
    }
    if (Square_Is_Mountain(city_list[city].x, city_list[city].y, city_list[city].plane) == 1
        || Square_Is_Hills(city_list[city].x, city_list[city].y, city_list[city].plane) == 1) {
        num_rocks = Roll_Die(10) + 20;
    } else {
        num_rocks = Roll_Die(8) + Roll_Die(8);
    }

    spread = 6;
    for (k = 0; k < num_trees; k++) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 23 && y >= 0 && y < 15 && city_view_grid[y][x] == CITY_VIEW_EMPTY) {
            city_view_grid[y][x] = CITY_VIEW_TREE;
        } else {
            if (spread < 30 && Roll_Die(4) == 1) spread++;
            if (Roll_Die(2) == 1) k--;
        }
    }
    spread = 6;
    for (k = 0; k < num_rocks; k++) {
        x = Roll_Die(spread + 1) + 10 - spread / 2;
        y = Roll_Die(spread + 1) + 6 - spread / 2;
        if (x >= 0 && x < 23 && y >= 0 && y < 15 && city_view_grid[y][x] == CITY_VIEW_EMPTY) {
            city_view_grid[y][x] = CITY_VIEW_ROCK;
        } else {
            if (spread < 30 && Roll_Die(4) == 1) spread++;
            if (Roll_Die(2) == 1) k--;
        }
    }

    /* Each feature, then each building, goes in the next lot of its shape, at the lot's bottom
       left cell, where it is drawn from; a reserved building the city lacks leaves its lot empty. */
    num_city_view_areas = 0;
    used_lots_2x2 = 0;
    used_lots_2x3 = 0;
    used_lots_3x2 = 0;
    used_lots_3x3 = 0;
    if (city_has_summoning_circle != 0 || reserved_building == FEATURE_SUMMONING_CIRCLE) {
        if (used_lots_3x2 < num_lots_3x2)
            city_view_grid[lot_3x2_y[used_lots_3x2] + 1][lot_3x2_x[used_lots_3x2]] =
                FEATURE_SUMMONING_CIRCLE;
        used_lots_3x2++;
    }
    if (city_list[city].city_spells[CITY_SPELL_EARTH_GATE] != 0 || reserved_building == FEATURE_EARTH_GATE) {
        if (used_lots_2x2 < num_lots_2x2)
            city_view_grid[lot_2x2_y[used_lots_2x2] + 1][lot_2x2_x[used_lots_2x2]] = FEATURE_EARTH_GATE;
        used_lots_2x2++;
    }
    if (city_list[city].city_spells[CITY_SPELL_STREAM_OF_LIFE] != 0 || reserved_building == FEATURE_STREAM_OF_LIFE) {
        if (used_lots_2x2 < num_lots_2x2)
            city_view_grid[lot_2x2_y[used_lots_2x2] + 1][lot_2x2_x[used_lots_2x2]] = FEATURE_STREAM_OF_LIFE;
        used_lots_2x2++;
    }
    if (city_list[city].city_spells[CITY_SPELL_ASTRAL_GATE] != 0 || reserved_building == FEATURE_ASTRAL_GATE) {
        if (used_lots_2x2 < num_lots_2x2)
            city_view_grid[lot_2x2_y[used_lots_2x2] + 1][lot_2x2_x[used_lots_2x2]] = FEATURE_ASTRAL_GATE;
        used_lots_2x2++;
    }
    if (city_list[city].city_spells[CITY_SPELL_ALTAR_OF_BATTLE] != 0 || reserved_building == FEATURE_ALTAR_OF_BATTLE) {
        if (used_lots_3x2 < num_lots_3x2)
            city_view_grid[lot_3x2_y[used_lots_3x2] + 1][lot_3x2_x[used_lots_3x2]] =
                FEATURE_ALTAR_OF_BATTLE;
        used_lots_3x2++;
    }
    if (city_list[city].city_spells[CITY_SPELL_DARK_RITUALS] != 0 || reserved_building == FEATURE_DARK_RITUALS) {
        if (used_lots_3x2 < num_lots_3x2)
            city_view_grid[lot_3x2_y[used_lots_3x2] + 1][lot_3x2_x[used_lots_3x2]] = FEATURE_DARK_RITUALS;
        used_lots_3x2++;
    }
    for (k = BUILDING_BARRACKS; k <= BUILDING_MINERS_GUILD; k++) {
        if ((city_list[city].buildings[k] >= BUILT || k == reserved_building) && k != BUILDING_SHIP_YARD
            && k != BUILDING_SHIP_WRIGHTS_GUILD && k != BUILDING_MARITIME_GUILD) {
            switch (building_data[k].shape) {
            case SHAPE_2X2:
                if (used_lots_2x2 < num_lots_2x2 && city_list[city].buildings[k] >= BUILT) {
                    city_view_grid[lot_2x2_y[used_lots_2x2] + 1][lot_2x2_x[used_lots_2x2]] = k;
                    used_lots_2x2++;
                }
                break;
            case SHAPE_2X3:
                if (used_lots_2x3 < num_lots_2x3 && city_list[city].buildings[k] >= BUILT) {
                    city_view_grid[lot_2x3_y[used_lots_2x3] + 2][lot_2x3_x[used_lots_2x3]] = k;
                    used_lots_2x3++;
                }
                break;
            case SHAPE_3X2:
                if (used_lots_3x2 < num_lots_3x2 && city_list[city].buildings[k] >= BUILT) {
                    city_view_grid[lot_3x2_y[used_lots_3x2] + 1][lot_3x2_x[used_lots_3x2]] = k;
                    used_lots_3x2++;
                }
                break;
            case SHAPE_3X3:
                if (used_lots_3x3 < num_lots_3x3 && city_list[city].buildings[k] >= BUILT) {
                    city_view_grid[lot_3x3_y[used_lots_3x3] + 2][lot_3x3_x[used_lots_3x3]] = k;
                    used_lots_3x3++;
                }
                break;
            }
        }
    }
    /* the fortress and the last of the ship buildings in their fixed lots */
    if (city_has_fortress != 0) city_view_grid[8][10] = FEATURE_FORTRESS;
    for (k = 12; k <= 14; k++) {
        if (city_list[city].buildings[k] >= BUILT || k == reserved_building) city_view_grid[8][2] = k;
    }
}

/*
 * Draws the city spells on city in the city view at (x, y): the Spell Wards, Nature's Eye,
 * Inspirations, Prosperity and Consecration in a row along its foot, then Wall of Darkness and Wall of Fire.
 */
void far Draw_City_View_Spells(int city, int x, int y)
{
    if (city_list[city].city_spells[CITY_SPELL_DEATH_WARD] != 0) Draw_Picture(x + 8, y + 83, death_ward_picture);
    if (city_list[city].city_spells[CITY_SPELL_CHAOS_WARD] != 0) Draw_Picture(x + 29, y + 83, chaos_ward_picture);
    if (city_list[city].city_spells[CITY_SPELL_NATURE_WARD] != 0) Draw_Picture(x + 50, y + 83, nature_ward_picture);
    if (city_list[city].city_spells[CITY_SPELL_LIFE_WARD] != 0) Draw_Picture(x + 71, y + 83, life_ward_picture);
    if (city_list[city].city_spells[CITY_SPELL_SORCERY_WARD] != 0) Draw_Picture(x + 92, y + 83, sorcery_ward_picture);
    if (city_list[city].city_spells[CITY_SPELL_NATURES_EYE] != 0) Draw_Picture(x + 113, y + 83, natures_eye_picture);
    if (city_list[city].city_spells[CITY_SPELL_INSPIRATIONS] != 0) Draw_Picture(x + 134, y + 83, inspirations_picture);
    if (city_list[city].city_spells[CITY_SPELL_PROSPERITY] != 0) Draw_Picture(x + 155, y + 83, prosperity_picture);
    if (city_list[city].city_spells[CITY_SPELL_CONSECRATION] != 0) Draw_Picture(x + 176, y + 83, consecration_picture);
    if (city_list[city].city_spells[CITY_SPELL_WALL_OF_DARKNESS] != 0) {
        Set_Picture_Frame(wall_of_darkness_picture, city_wall_spell_frame);
        Draw_Picture_To_Bitmap(wall_of_darkness_picture, city_view_buf);
        Draw_Bitmap(x, y + 84, city_view_buf);
    }
    if (city_list[city].city_spells[CITY_SPELL_WALL_OF_FIRE] != 0) {
        Set_Picture_Frame(wall_of_fire_picture, city_wall_spell_frame);
        Draw_Picture_To_Bitmap(wall_of_fire_picture, city_view_buf);
        Draw_Bitmap(x, y + 84, city_view_buf);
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

    if (city_list[city].plane == PLANE_ARCANUS) {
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
        if (plane == PLANE_ARCANUS) {
            Set_Picture_Frame(arcanus_city_river_picture, 0);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, arcanus_city_river_picture);
        } else {
            Set_Picture_Frame(myrror_city_river_picture, 0);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, myrror_city_river_picture);
        }
    } else if (Wrapped_Square_Is_Ocean_Or_Shore(map_x - 1, map_y - 1, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x - 1, map_y, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x - 1, map_y + 1, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x, map_y - 1, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x, map_y, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x, map_y + 1, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x + 1, map_y - 1, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x + 1, map_y, plane) == 1
        || Wrapped_Square_Is_Ocean_Or_Shore(map_x + 1, map_y + 1, plane) == 1) {
        if (plane == PLANE_ARCANUS) {
            Reset_Picture_Frame(arcanus_city_ocean_picture);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, arcanus_city_ocean_picture);
        } else {
            Reset_Picture_Frame(myrror_city_ocean_picture, 0);
            for (i = 0; i <= city_backdrop_frame / 2; i++) Draw_Picture(x, y, myrror_city_ocean_picture);
        }
    }
    if (city_list[city].city_spells[CITY_SPELL_FLYING_FORTRESS] == 0) {
        if (city_list[city].city_spells[CITY_SPELL_CLOUD_OF_SHADOW] != 0) {
            if (city_list[city].plane == PLANE_ARCANUS) Draw_Picture(x, y, arcanus_cloud_of_shadow_picture);
            else Draw_Picture(x, y, myrror_cloud_of_shadow_picture);
        } else if (city_list[city].city_spells[CITY_SPELL_HEAVENLY_LIGHT] != 0) {
            if (city_list[city].plane == PLANE_ARCANUS) Draw_Picture(x, y, arcanus_heavenly_light_picture);
            else Draw_Picture(x, y, myrror_heavenly_light_picture);
        } else if (city_list[city].city_spells[CITY_SPELL_CHAOS_RIFT] != 0) {
            if (city_list[city].plane == PLANE_ARCANUS) Draw_Picture(x, y, arcanus_chaos_rift_picture);
            else Draw_Picture(x, y, myrror_chaos_rift_picture);
        /* Mountains or hills on the row behind the city or under it. BUG: the city view of a city
           in the map's first or last column can show mountains or hills that are not there, or
           miss ones that are. Unlike Square_Is_River, Square_Is_Mountain and Square_Is_Hills do
           not wrap x, so for map_x - 1 of -1 or map_x + 1 of 60 they read the square at the map's
           other edge a row too high or too low. */
        } else if (Square_Is_Mountain(map_x - 1, map_y - 1, plane) == 1
            || Square_Is_Mountain(map_x, map_y - 1, plane) == 1
            || Square_Is_Mountain(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Mountain(map_x, map_y, plane) == 1) {
            if (city_list[city].plane == PLANE_ARCANUS) {
                Reset_Picture_Frame(arcanus_city_mountain_picture);
                Draw_Picture(x, y, arcanus_city_mountain_picture);
            } else {
                Reset_Picture_Frame(myrror_city_mountain_picture);
                Draw_Picture(x, y, myrror_city_mountain_picture);
            }
        } else if (Square_Is_Hills(map_x - 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y - 1, plane) == 1
            || Square_Is_Hills(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y, plane) == 1) {
            if (city_list[city].plane == PLANE_ARCANUS) {
                Reset_Picture_Frame(arcanus_city_hills_picture);
                Draw_Picture(x, y, arcanus_city_hills_picture);
            } else {
                Reset_Picture_Frame(myrror_city_hills_picture);
                Draw_Picture(x, y, myrror_city_hills_picture);
            }
        } else {
            if (city_list[city].plane == PLANE_ARCANUS) Draw_Picture(x, y, arcanus_city_plains_picture);
            else Draw_Picture(x, y, myrror_city_plains_picture);
        }
    }
}

/* Adds the three clickable areas of building (a building_data index, or a FEATURE_ constant)
   drawn at (x, y) to city_view_areas, from its shape's boxes, its name label centered under them. */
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
 * Draws the small view of the outpost city at (x, y) on the outpost screen, framed in black,
 * with the random numbers seeded by its square as in the city view, and steps its animation.
 */
void far Draw_Outpost_View(int city, int x, int y)
{
    int map_x;
    int map_y;
    int unused_plane;
    long seed;

    seed = Get_Random_Seed();
    map_x = city_list[city].x;
    map_y = city_list[city].y;
    unused_plane = city_list[city].plane;
    Set_Random_Seed((long)map_x * map_y + 10389);
    Draw_Outpost_View_Scene(city, x, y);
    city_view_frame = (city_view_frame + 1) % 10;
    Set_Random_Seed(seed);
    VGA_Draw_Line(x, y, x + 71, y, 0);
    VGA_Draw_Line(x, y + 65, x + 71, y + 65, 0);
    VGA_Draw_Line(x, y, x, y + 65, 0);
    VGA_Draw_Line(x + 71, y, x + 71, y + 65, 0);
}

/*
 * Draws the scene of the small outpost view of city at (x, y), clipped to it: part of the city
 * backdrop, its city spells, mountains or hills behind or under it, and one house of its race's
 * kind, all from Arcanus's pictures whatever its plane.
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
    Set_Window(x, y, x + 71, y + 65);
    if (city_list[city].city_spells[CITY_SPELL_GAIAS_BLESSING] != 0) {
        Set_Picture_Frame(small_gaias_blessing_picture, 0);
        Draw_Clipped_Picture(x - 65, y, small_gaias_blessing_picture);
    } else if (city_list[city].city_spells[CITY_SPELL_FLYING_FORTRESS] != 0) {
        Set_Picture_Frame(small_flying_fortress_picture, 0);
        Draw_Clipped_Picture(x - 65, y, small_flying_fortress_picture);
    } else {
        Set_Picture_Frame(arcanus_city_backdrop_picture, 0);
        Draw_Clipped_Picture(x - 65, y, arcanus_city_backdrop_picture);
    }
    if (city_list[city].city_spells[CITY_SPELL_FAMINE] != 0) {
        Set_Picture_Frame(small_famine_picture, 0);
        Draw_Clipped_Picture(x - 65, y, small_famine_picture, 0);
    }
    if (city_list[city].city_spells[CITY_SPELL_CURSED_LANDS] != 0) {
        Set_Picture_Frame(small_cursed_lands_picture, 0);
        Draw_Clipped_Picture(x - 65, y, small_cursed_lands_picture, 0);
    }
    /* BUG: the outpost screen's view of a city in the map's first or last column can show
       mountains or hills that are not there, or miss ones that are. As in Draw_City_Backdrop,
       Square_Is_Mountain and Square_Is_Hills do not wrap map_x - 1 or map_x + 1. */
    if (city_list[city].city_spells[CITY_SPELL_FLYING_FORTRESS] == 0) {
        if (Square_Is_Mountain(map_x - 1, map_y - 1, plane) == 1 || Square_Is_Mountain(map_x, map_y - 1, plane) == 1
            || Square_Is_Mountain(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Mountain(map_x, map_y, plane) == 1) {
            Set_Picture_Frame(arcanus_city_mountain_picture, 0);
            Draw_Clipped_Picture(x - 65, y, arcanus_city_mountain_picture);
        } else if (Square_Is_Hills(map_x - 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y - 1, plane) == 1
            || Square_Is_Hills(map_x + 1, map_y - 1, plane) == 1 || Square_Is_Hills(map_x, map_y, plane) == 1) {
            /* LATENT BUG: the outpost view would show the hills at whatever frame they were left
               at, not their first. Set_Picture_Frame is given arcanus_city_mountain_picture, not
               the arcanus_city_hills_picture drawn; nothing comes of it while the hills picture
               has only one frame. */
            Set_Picture_Frame(arcanus_city_mountain_picture, 0);
            Draw_Clipped_Picture(x - 65, y, arcanus_city_hills_picture);
        }
    }
    if (city_list[city].city_spells[CITY_SPELL_CLOUD_OF_SHADOW] != 0) {
        Set_Picture_Frame(arcanus_cloud_of_shadow_picture, 0);
        for (i = 0; i <= city_view_frame; i++) Draw_Clipped_Picture(x - 65, y, arcanus_cloud_of_shadow_picture);
    }
    if (city_list[city].city_spells[CITY_SPELL_HEAVENLY_LIGHT] != 0) {
        Set_Picture_Frame(arcanus_heavenly_light_picture, 0);
        for (i = 0; i <= city_view_frame; i++) Draw_Clipped_Picture(x - 65, y, arcanus_heavenly_light_picture);
    }
    if (city_list[city].city_spells[CITY_SPELL_CHAOS_RIFT] != 0) {
        Set_Picture_Frame(arcanus_chaos_rift_picture, 0);
        for (i = 0; i <= city_view_frame; i++) Draw_Clipped_Picture(x - 65, y, arcanus_chaos_rift_picture);
    }
    house_type = race_types[city_list[city].race].house_type;
    Set_Picture_Frame(city_house_pictures[house_type][0], 0);
    Draw_Clipped_Picture(x + 30, y + 30, city_house_pictures[house_type][0]);
    Reset_Window();
}
