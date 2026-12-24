#include "GLOBALS.H"
int minimap_mark_blink_count; /* 0..7 each redraw; mark shown while below 4 */
/* Centers the 12 x 10 square map view on square (x, y) of a plane: sets *view_x, *view_y to its
   top-left square (the column wrapped round the world, the row kept on the map) and refills it. */
void far Center_Map_View(int *view_x, int *view_y, int x, int y, int plane)
{
    int left;
    int top;

    /* written out, not -= and +=: those compile to other bytes than the original's */
    if (x >= MAP_WIDTH)
        x = x - MAP_WIDTH;
    if (x < 0)
        x = x + MAP_WIDTH;
    top = y;    /* a dead store, kept: the original has it */
    left = x - 6;
    if (left > 0)
        *view_x = left;
    else
        *view_x = (left + MAP_WIDTH) % MAP_WIDTH;
    top = y - 5;
    if (top > 0)
        *view_y = top;
    else
        *view_y = 0;
    if (*view_y + 10 >= MAP_HEIGHT)
        *view_y = 30;
    map_view_target_x = *view_x;
    map_view_target_y = *view_y;
    unused_map_view_pixel_x = map_view_target_x * 20;
    unused_map_view_pixel_y = map_view_target_y * 18;
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*view_x, *view_y, plane);
}

/* Centers the city screen's 5 x 5 square map on the city's square (x, y) of a plane, as Center_Map_View
   does the map view: sets *map_x, *map_y to its top-left square and refills the map view squares. */
void far Center_City_Map(int *map_x, int *map_y, int x, int y, int plane)
{
    int left;
    int top;

    top = y;    /* a dead store, kept: the original has it */
    left = x - 2;
    if (left > 0)
        *map_x = left;
    else
        *map_x = (left + MAP_WIDTH) % MAP_WIDTH;
    top = y - 2;
    if (top > 0)
        *map_y = top;
    else
        *map_y = 0;
    if (*map_y + 5 >= MAP_HEIGHT)
        *map_y = 35;
    map_view_target_x = *map_x;
    map_view_target_y = *map_y;
    unused_map_view_pixel_x = map_view_target_x * 20;
    unused_map_view_pixel_y = map_view_target_y * 18;
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*map_x, *map_y, plane);
}

/* Sets *origin_x, *origin_y to the top-left square of a width x height minimap centred on
   square (x, y): the column wraps round the world, the row is not clamped. */
void far Get_Minimap_Origin(int *origin_x, int *origin_y, int x, int y, int width, int height)
{
    int left;
    int top;

    top = y;    /* a dead store, kept: the original has it */
    left = x - width / 2;
    if (left > 0)
        *origin_x = left;
    else
        *origin_x = (left + MAP_WIDTH) % MAP_WIDTH;
    top = y - height / 2;
    *origin_y = top;
}

/* Covers the unexplored land of a width x height square map drawn at (left, top) from square
   (map_x, map_y) of a plane: black over unexplored squares, an edge over partly explored ones. */
void far Draw_Unexplored_Squares(int left, int top, int width, int height, int map_x, int map_y, int plane)
{
    int explored, wrapped_x, unused_terrain, screen_y, screen_x;
    register int x, y;

    screen_y = top;
    for (y = map_y; y < map_y + height; y++) {
        screen_x = left;
        for (x = map_x; x < map_x + width; x++) {
            if (x >= MAP_WIDTH)
                wrapped_x = x - MAP_WIDTH;
            else
                wrapped_x = x;
            unused_terrain = square_terrain[plane][y][wrapped_x];    /* unused, but the original reads it */
            explored = (unsigned char)square_explored[plane][y][wrapped_x];
            if (explored != 0 && explored != 15)
                Draw_Picture(screen_x, screen_y, unexplored_edge_pictures[explored]);
            if (explored == 0)
                Fill_Clipped_Rectangle(screen_x, screen_y, screen_x + 19, screen_y + 17, 0);
            screen_x += 20;
        }
        screen_y += 18;
    }
}

/* Draws the cities on explored squares in or touching the overland map view, a width x height square
   map drawn at (left, top) from square (map_x, map_y) of a plane: walled or not, sized by
   population, in their owners' banner colours. */
void far Draw_Map_View_Cities(int left, int top, int width, int height, int map_x, int map_y, int plane)
{
    int x, y, owner, picture, screen_x, screen_y, frame;
    register int city, color;

    Set_Window(0, 20, 239, 199);
    for (city = 0; city < city_count; city++) {
        if (city_list[city].plane != plane)
            continue;
        x = city_list[city].x;
        y = city_list[city].y;
        if (square_explored[plane][y][x] == 0)
            continue;
        x = x - map_x;
        if (x < 0)
            x += MAP_WIDTH;
        y = y - map_y;
        /* four tests, not one with ||: that compiles to other bytes than the original's */
        if (y + 1 < 0)
            continue;
        if (y - 1 >= height)
            continue;
        if (x + 1 < 0)
            continue;
        if (x - 1 >= width)
            continue;
        owner = city_list[city].owner;
        screen_x = x * 20 + left - 6;
        screen_y = y * 18 + top - 6;
        /* the two branches differ only in the colours: kept apart, as in the original */
        if (owner == PLAYER_NEUTRAL) {
            /* BUG: while a group's move is shown on the map view (Move_Group_Along_Path), every
               city is drawn walled, City Walls or none, as in Draw_Map_Cities. A city without City
               Walls has -1 in buildings[BUILDING_CITY_WALLS], not 0, so the test holds for every city. Fixed in
               CP 1.60 (W523FIX). */
            picture = city_list[city].buildings[BUILDING_CITY_WALLS] ? walled_city_picture : unwalled_city_picture;
            frame = (city_list[city].population - 1) / 4;
            if (frame > 4)
                frame = 4;
            Set_Picture_Frame(picture, frame);
            Draw_Picture_To_Bitmap(picture, scratch_picture);
            for (color = 0; color < 5; color++)
                Replace_Bitmap_Color(scratch_picture, color + 0xD6, color + 0x33);
        } else {
            picture = city_list[city].buildings[BUILDING_CITY_WALLS] ? walled_city_picture : unwalled_city_picture;
            frame = (city_list[city].population - 1) / 4;
            if (frame > 4)
                frame = 4;
            Set_Picture_Frame(picture, frame);
            Draw_Picture_To_Bitmap(picture, scratch_picture);
            for (color = 0; color < 5; color++)
                Replace_Bitmap_Color(scratch_picture, color + 0xD6,
                                     banner_city_colors[wizard_records[owner].banner][color] - 1);
        }
        Draw_Bitmap_Clipped(screen_x, screen_y, scratch_picture);
    }
}

/* Explores square (x, y) of a plane. A square's square_explored value is a mask of its explored
   corners (1 SW, 2 NW, 4 NE, 8 SE; 0 unexplored, 15 fully explored): the square gets all four and
   its eight neighbours the corners they share with it, then the edges round it are smoothed.
   Returns 0 for a square on row 0, which is only marked explored; otherwise returns nothing, which
   no caller reads. */
int far Explore_Square(int x, int y, int plane)
{
    int east_x, west_x, south_y, north_y, far_east_x, far_west_x, far_south_y, far_north_y, i;
    char (far *explored)[MAP_WIDTH];

    explored = square_explored[plane];
    if (y == 0) {
        explored[y][x] = 15;
        return 0;
    }
    if (y == 0) {    /* never true after the return above, but the original tests it */
        north_y = 0;
        far_north_y = 0;
    } else {
        north_y = y - 1;
        far_north_y = y - 2;
        if (far_north_y < 0)
            far_north_y = 0;
    }
    if (y == MAP_HEIGHT - 1) {
        south_y = MAP_HEIGHT - 1;
        far_south_y = MAP_HEIGHT - 2;
    } else {
        south_y = y + 1;
        far_south_y = y + 2;
        if (far_south_y >= MAP_HEIGHT)
            far_south_y = MAP_HEIGHT - 1;
    }
    if (x == 0) {
        west_x = MAP_WIDTH - 1;
        far_west_x = MAP_WIDTH - 2;
    } else {
        west_x = x - 1;
        far_west_x = x - 2;
        if (far_west_x < 0)
            far_west_x = MAP_WIDTH - 1;
    }
    if (x == MAP_WIDTH - 1) {
        east_x = 0;
        far_east_x = 1;
    } else {
        east_x = x + 1;
        far_east_x = x + 2;
    }
    /* written out, not |=: |= compiles to other bytes than the original's */
    explored[north_y][west_x] = explored[north_y][west_x] | 8;
    explored[north_y][x] = explored[north_y][x] | 9;
    explored[north_y][east_x] = explored[north_y][east_x] | 1;
    explored[y][west_x] = explored[y][west_x] | 12;
    explored[y][x] = 15;
    explored[y][east_x] = explored[y][east_x] | 3;
    explored[south_y][west_x] = explored[south_y][west_x] | 4;
    explored[south_y][x] = explored[south_y][x] | 6;
    explored[south_y][east_x] = explored[south_y][east_x] | 2;
    Smooth_Explored_Edges(x, y, plane);
    /* the 2x2 blocks round the square.
       BUG: exploring a square on column 0, 1 or 59 can leave corners unexplored north and south of
       it, a ragged edge in explored land. far_west_x or far_east_x has wrapped round the world, so
       far_west_x is past far_east_x and neither row's loop runs: the blocks north and south of the
       square are never given to Explore_Block_Corner. Fixed in CP 1.60 (W674FIX). */
    for (i = far_west_x; i < far_east_x; i++)
        Explore_Block_Corner(i, far_north_y, plane);
    Explore_Block_Corner(east_x, north_y, plane);
    Explore_Block_Corner(east_x, y, plane);
    for (i = far_west_x; i < far_east_x; i++)
        Explore_Block_Corner(i, south_y, plane);
    Explore_Block_Corner(far_west_x, north_y, plane);
    Explore_Block_Corner(far_west_x, y, plane);
    Smooth_Explored_Edges(x, y, plane);
}

/* If each square of the 2x2 block from (x, y) of a plane has two opposite or three explored
   corners (Explore_Square), explores the corner the four share. */
void far Explore_Block_Corner(int x, int y, int plane)
{
    char open_masks[6] = { 5, 7, 10, 11, 13, 14 };
    int east_x;
    int south_y;
    char (far *explored)[MAP_WIDTH];
    register int i, matched;

    explored = square_explored[plane];
    /* BUG: exploring a square on column 1 or 58 can give partly explored squares on column 0, a
       row further south, corners the player never explored; exploring one on Arcanus's row 38 or
       39 can do so to squares on Myrror's row 0, and on Myrror's can change the memory after the
       map. east_x and south_y are neither wrapped nor kept on the map: for a block at column 59
       (which Explore_Square gives for a square on column 1 or 58) the east squares are those of
       column 0 one row further south, and for one on row 39 (a square on row 38 or 39) the south
       squares are past the plane. Fixed in CP 1.60 (W674FIX). */
    east_x = x + 1;
    south_y = y + 1;
    matched = 0;
    for (i = 0; i < 6; i++) {
        if (explored[y][x] == open_masks[i]) {
            matched++;
            break;
        }
    }
    if (matched == 0)
        return;
    for (i = 0; i < 6; i++) {
        if (explored[y][east_x] == open_masks[i]) {
            matched++;
            break;
        }
    }
    if (matched == 1)
        return;
    for (i = 0; i < 6; i++) {
        if (explored[south_y][x] == open_masks[i]) {
            matched++;
            break;
        }
    }
    if (matched == 2)
        return;
    for (i = 0; i < 6; i++) {
        if (explored[south_y][east_x] == open_masks[i]) {
            matched++;
            break;
        }
    }
    if (matched != 4)
        return;
    explored[y][x] = explored[y][x] | 8;
    explored[y][east_x] = explored[y][east_x] | 1;
    explored[south_y][x] = explored[south_y][x] | 4;
    explored[south_y][east_x] = explored[south_y][east_x] | 2;
}

/* Smooths the explored edges (Explore_Square) over the 5x5 squares round (center_x, center_y) of a
   plane: where a square's explored corners and its neighbour's match a rule, adds corners to each. */
void far Smooth_Explored_Edges(int center_x, int center_y, int plane)
{
    int rule, col, left_x, next_y, rule_count, row, mask, next_mask;
    char (far *explored)[MAP_WIDTH];
    /* each rule: the square's mask, its neighbour's mask, the corners added to the square and to
       the neighbour, and which neighbour (0 east, 1 south, 2 west) */
    int rules[38][5];
    int next_x, x, y;

    rule_count = 38;
    rules[0][0] = 1; rules[0][1] = 8; rules[0][2] = 9; rules[0][3] = 9; rules[0][4] = 0;
    rules[1][0] = 11; rules[1][1] = 13; rules[1][2] = 15; rules[1][3] = 15; rules[1][4] = 0;
    rules[2][0] = 7; rules[2][1] = 14; rules[2][2] = 15; rules[2][3] = 15; rules[2][4] = 0;
    rules[3][0] = 2; rules[3][1] = 12; rules[3][2] = 6; rules[3][3] = 15; rules[3][4] = 0;
    rules[4][0] = 7; rules[4][1] = 11; rules[4][2] = 15; rules[4][3] = 15; rules[4][4] = 1;
    rules[5][0] = 2; rules[5][1] = 9; rules[5][2] = 3; rules[5][3] = 11; rules[5][4] = 1;
    rules[6][0] = 6; rules[6][1] = 9; rules[6][2] = 15; rules[6][3] = 15; rules[6][4] = 1;
    rules[7][0] = 15; rules[7][1] = 13; rules[7][2] = 15; rules[7][3] = 15; rules[7][4] = 1;
    rules[8][0] = 3; rules[8][1] = 8; rules[8][2] = 11; rules[8][3] = 9; rules[8][4] = 0;
    rules[9][0] = 2; rules[9][1] = 8; rules[9][2] = 6; rules[9][3] = 9; rules[9][4] = 0;
    rules[10][0] = 7; rules[10][1] = 3; rules[10][2] = 15; rules[10][3] = 3; rules[10][4] = 0;
    rules[11][0] = 15; rules[11][1] = 14; rules[11][2] = 15; rules[11][3] = 15; rules[11][4] = 0;
    rules[12][0] = 15; rules[12][1] = 13; rules[12][2] = 15; rules[12][3] = 15; rules[12][4] = 0;
    rules[13][0] = 11; rules[13][1] = 11; rules[13][2] = 11; rules[13][3] = 15; rules[13][4] = 1;
    rules[14][0] = 9; rules[14][1] = 13; rules[14][2] = 9; rules[14][3] = 15; rules[14][4] = 1;
    rules[15][0] = 3; rules[15][1] = 15; rules[15][2] = 15; rules[15][3] = 15; rules[15][4] = 0;
    rules[16][0] = 4; rules[16][1] = 9; rules[16][2] = 15; rules[16][3] = 15; rules[16][4] = 1;
    rules[17][0] = 15; rules[17][1] = 7; rules[17][2] = 15; rules[17][3] = 15; rules[17][4] = 2;
    rules[18][0] = 15; rules[18][1] = 13; rules[18][2] = 15; rules[18][3] = 15; rules[18][4] = 1;
    rules[19][0] = 15; rules[19][1] = 11; rules[19][2] = 15; rules[19][3] = 15; rules[19][4] = 2;
    rules[20][0] = 15; rules[20][1] = 3; rules[20][2] = 15; rules[20][3] = 15; rules[20][4] = 2;
    rules[21][0] = 14; rules[21][1] = 15; rules[21][2] = 15; rules[21][3] = 15; rules[21][4] = 1;
    rules[22][0] = 7; rules[22][1] = 15; rules[22][2] = 15; rules[22][3] = 15; rules[22][4] = 1;
    rules[23][0] = 2; rules[23][1] = 1; rules[23][2] = 3; rules[23][3] = 3; rules[23][4] = 1;
    rules[24][0] = 6; rules[24][1] = 1; rules[24][2] = 15; rules[24][3] = 3; rules[24][4] = 1;
    rules[25][0] = 11; rules[25][1] = 3; rules[25][2] = 15; rules[25][3] = 3; rules[25][4] = 0;
    rules[26][0] = 2; rules[26][1] = 4; rules[26][2] = 6; rules[26][3] = 6; rules[26][4] = 0;
    rules[27][0] = 6; rules[27][1] = 8; rules[27][2] = 14; rules[27][3] = 12; rules[27][4] = 1;
    rules[28][0] = 4; rules[28][1] = 8; rules[28][2] = 12; rules[28][3] = 12; rules[28][4] = 1;
    rules[29][0] = 12; rules[29][1] = 14; rules[29][2] = 12; rules[29][3] = 15; rules[29][4] = 0;
    rules[30][0] = 12; rules[30][1] = 13; rules[30][2] = 12; rules[30][3] = 15; rules[30][4] = 0;
    rules[31][0] = 3; rules[31][1] = 4; rules[31][2] = 7; rules[31][3] = 6; rules[31][4] = 0;
    rules[32][0] = 1; rules[32][1] = 12; rules[32][2] = 9; rules[32][3] = 15; rules[32][4] = 0;
    rules[33][0] = 6; rules[33][1] = 15; rules[33][2] = 15; rules[33][3] = 15; rules[33][4] = 1;
    rules[34][0] = 9; rules[34][1] = 12; rules[34][2] = 9; rules[34][3] = 15; rules[34][4] = 1;
    rules[35][0] = 15; rules[35][1] = 12; rules[35][2] = 15; rules[35][3] = 15; rules[35][4] = 1;
    rules[36][0] = 15; rules[36][1] = 2; rules[36][2] = 15; rules[36][3] = 6; rules[36][4] = 1;
    rules[37][0] = 15; rules[37][1] = 5; rules[37][2] = 15; rules[37][3] = 15; rules[37][4] = 1;
    explored = square_explored[plane];
    left_x = center_x - 2;
    if (left_x < 0)
        left_x = left_x + MAP_WIDTH;
    x = left_x;    /* a dead store, kept: the original has it */
    y = center_y - 2;
    if (y < 1)
        y = 1;
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 5; col++) {
            x = left_x + col;
            if (x >= MAP_WIDTH)
                x = x - MAP_WIDTH;
            mask = (unsigned char)explored[y][x];
            for (rule = 0; rule < rule_count; rule++) {
                if (rules[rule][0] == mask) {
                    next_y = y;
                    next_x = x;
                    switch (rules[rule][4]) {
                    case 0:
                        next_x = x + 1;
                        if (next_x >= MAP_WIDTH)
                            next_x = next_x - MAP_WIDTH;
                        break;
                    case 1:
                        next_y++;
                        if (next_y >= MAP_HEIGHT)
                            next_y = MAP_HEIGHT - 1;
                        break;
                    case 2:
                        next_x = x - 1;
                        if (next_x < 0)
                            next_x = MAP_WIDTH - 1;
                        break;
                    }
                    next_mask = (unsigned char)explored[next_y][next_x];
                    if (rules[rule][1] == next_mask) {
                        explored[y][x] = mask | rules[rule][2];
                        explored[next_y][next_x] = next_mask | rules[rule][3];
                    }
                }
            }
        }
        y++;
        if (y >= MAP_HEIGHT)
            y = MAP_HEIGHT - 1;
    }
}

/* Draws at (left, top) a minimap of squares_wide x squares_high squares centred on square (x, y)
   of a plane, that square marked in white for four redraws of every eight (the Cities and Army
   lists' minimap of the selected city or unit). */
void far Draw_Minimap_Marking_Square(int left, int top, int squares_wide, int squares_high, int plane, int x, int y)
{
    int origin_x, origin_y, show_mark;
    register int width, height;

    width = squares_wide;
    height = squares_high;
    minimap_mark_blink_count = (minimap_mark_blink_count + 1) % 8;
    show_mark = 0;
    if (minimap_mark_blink_count < 4)
        show_mark = 1;
    Get_Minimap_Origin(&origin_x, &origin_y, x, y, width, height);
    Build_Minimap(origin_x, origin_y, plane, minimap_picture, width, height, x, y, show_mark);
    Reset_Window();
    Draw_Bitmap(left, top, minimap_picture);
}

