/* * FUN_4E4C0: wraps x to 0..59, sets *px/*py to the view origin around (x, y) (x - 6 wrapped, y - 5 clamped to 0..30), copies it to map_view_target_x/map_view_target_y (and *20/*18 to map_view_pixel_x/map_view_pixel_y), then redraws via FUN_4E310, Clear_Group_Draw_Priority and FUN_4DCE7.
   * FUN_4E57D: like FUN_4E4C0 without the x wrap, for a smaller view: origin at x - 2 (wrapped) and y - 2 (clamped to 0..35), copied to map_view_target_x/map_view_target_y and map_view_pixel_x/map_view_pixel_y, then the same redraw.
   * FUN_4E66F: draws the map cells in a rectangle, wrapping x and filling cells with no tile.
   * FUN_4E759: for each city_list record on plane p7 whose square is explored in square_explored and lies in the p3 x p4 view at (p5, p6), draws picture walled_city_picture or unwalled_city_picture (by f_42) at frame (f_14 - 1) / 4 (at most 4), recolouring five colours: fixed for type 5, otherwise from banner_city_colors by wizard_records[type].f_16.
   * FUN_4F428: advances an eight-step animation flag, computes a view origin, draws the view and updates the display.
   * Get_Minimap_Origin: gives the top-left square of a width x height minimap centred on a square.
   * Explore_Square: explores a square, and the corners its eight neighbours share with it, then smooths the explored edges round it.
   * Explore_Block_Corner: explores the corner shared by a 2x2 block of squares when each has two opposite or three explored corners.
   * Smooth_Explored_Edges: smooths the explored edges over the 5x5 squares round a square, by 38 rules on a square and its neighbour. */
#include "MOM.H"
int minimap_mark_blink_count; /* 0..7 each redraw; mark shown while below 4 */
void far FUN_4E4C0(int *px, int *py, int x, int y, int plane)
{
    int tx;
    int ty;

    if (x >= 60)
        x = x - 60;
    if (x < 0)
        x = x + 60;
    ty = y;
    tx = x - 6;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - 5;
    if (ty > 0)
        *py = ty;
    else
        *py = 0;
    if (*py + 10 >= 40)
        *py = 30;
    map_view_target_x = *px;
    map_view_target_y = *py;
    map_view_pixel_x = map_view_target_x * 20;
    map_view_pixel_y = map_view_target_y * 18;
    FUN_4E310();
    Clear_Group_Draw_Priority();
    FUN_4DCE7(*px, *py, plane);
}

void far FUN_4E57D(int *px, int *py, int x, int y, int plane)
{
    int tx;
    int ty;

    ty = y;
    tx = x - 2;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - 2;
    if (ty > 0)
        *py = ty;
    else
        *py = 0;
    if (*py + 5 >= 40)
        *py = 35;
    map_view_target_x = *px;
    map_view_target_y = *py;
    map_view_pixel_x = map_view_target_x * 20;
    map_view_pixel_y = map_view_target_y * 18;
    FUN_4E310();
    Clear_Group_Draw_Priority();
    FUN_4DCE7(*px, *py, plane);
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
        *origin_x = (left + 60) % 60;
    top = y - height / 2;
    *origin_y = top;
}

void far FUN_4E66F(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int tile, wrapped, terrain, screen_y, screen_x;
    register int x, y;

    screen_y = p2;
    for (y = p6; y < p6 + p4; y++) {
        screen_x = p1;
        for (x = p5; x < p5 + p3; x++) {
            if (x >= 60)
                wrapped = x - 60;
            else
                wrapped = x;
            terrain = square_terrain[p7][y][wrapped];
            tile = (unsigned char)square_explored[p7][y][wrapped];
            if (tile != 0 && tile != 15)
                FUN_13913(screen_x, screen_y, unexplored_edge_pictures[tile]);
            if (tile == 0)
                Fill_Clipped_Rectangle(screen_x, screen_y, screen_x + 19, screen_y + 17, 0);
            screen_x += 20;
        }
        screen_y += 18;
    }
}

void far FUN_4E759(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int x, y, type, pic, screen_x, screen_y, frame;
    register int i, j;

    Set_Window(0, 20, 239, 199);
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane != p7)
            continue;
        x = city_list[i].x;
        y = city_list[i].y;
        if (square_explored[p7][y][x] == 0)
            continue;
        x = x - p5;
        if (x < 0)
            x += 60;
        y = y - p6;
        if (y + 1 < 0)
            continue;
        if (y - 1 >= p4)
            continue;
        if (x + 1 < 0)
            continue;
        if (x - 1 >= p3)
            continue;
        type = city_list[i].owner;
        screen_x = x * 20 + p1 - 6;
        screen_y = y * 18 + p2 - 6;
        if (type == 5) {
            pic = city_list[i].buildings[0x42 - 0x1F] ? walled_city_picture : unwalled_city_picture;
            frame = (city_list[i].population - 1) / 4;
            if (frame > 4)
                frame = 4;
            FUN_13D2C(pic, frame);
            FUN_13BBB(pic, scratch_picture);
            for (j = 0; j < 5; j++)
                Replace_Bitmap_Color(scratch_picture, j + 0xD6, j + 0x33);
        } else {
            pic = city_list[i].buildings[0x42 - 0x1F] ? walled_city_picture : unwalled_city_picture;
            frame = (city_list[i].population - 1) / 4;
            if (frame > 4)
                frame = 4;
            FUN_13D2C(pic, frame);
            FUN_13BBB(pic, scratch_picture);
            for (j = 0; j < 5; j++)
                Replace_Bitmap_Color(scratch_picture, j + 0xD6, banner_city_colors[wizard_records[type].banner][j] - 1);
        }
        FUN_1530B(screen_x, screen_y, scratch_picture);
    }
}

/* Explores square (x, y) of a plane. A square's square_explored value is a mask of its explored
   corners (1 SW, 2 NW, 4 NE, 8 SE; 0 unexplored, 15 fully explored): the square gets all four and
   its eight neighbours the corners they share with it, then the edges round it are smoothed.
   Returns 0 for a square on row 0, which is only marked explored; otherwise returns nothing. */
int far Explore_Square(int x, int y, int plane)
{
    int east_x, west_x, south_y, north_y, far_east_x, far_west_x, far_south_y, far_north_y, i;
    char (far *explored)[60];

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
    if (y == 39) {
        south_y = 39;
        far_south_y = 38;
    } else {
        south_y = y + 1;
        far_south_y = y + 2;
        if (far_south_y >= 40)
            far_south_y = 39;
    }
    if (x == 0) {
        west_x = 59;
        far_west_x = 58;
    } else {
        west_x = x - 1;
        far_west_x = x - 2;
        if (far_west_x < 0)
            far_west_x = 59;
    }
    if (x == 59) {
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
    /* the 2x2 blocks round the square; a row's loop does not run where it wraps */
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
    char (far *explored)[60];
    register int i, matched;

    explored = square_explored[plane];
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
    char (far *explored)[60];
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
        left_x = left_x + 60;
    x = left_x;    /* a dead store, kept: the original has it */
    y = center_y - 2;
    if (y < 1)
        y = 1;
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 5; col++) {
            x = left_x + col;
            if (x >= 60)
                x = x - 60;
            mask = (unsigned char)explored[y][x];
            for (rule = 0; rule < rule_count; rule++) {
                if (rules[rule][0] == mask) {
                    next_y = y;
                    next_x = x;
                    switch (rules[rule][4]) {
                    case 0:
                        next_x = x + 1;
                        if (next_x >= 60)
                            next_x = next_x - 60;
                        break;
                    case 1:
                        next_y++;
                        if (next_y >= 40)
                            next_y = 39;
                        break;
                    case 2:
                        next_x = x - 1;
                        if (next_x < 0)
                            next_x = 59;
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
        if (y >= 40)
            y = 39;
    }
}

void far FUN_4F428(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int x, y, flag;
    register int width, height;

    width = p3;
    height = p4;
    minimap_mark_blink_count = (minimap_mark_blink_count + 1) % 8;
    flag = 0;
    if (minimap_mark_blink_count < 4)
        flag = 1;
    Get_Minimap_Origin(&x, &y, p6, p7, width, height);
    FUN_D37D3(x, y, p5, minimap_picture, width, height, p6, p7, flag);
    Reset_Window();
    FUN_152D2(p1, p2, minimap_picture);
}

