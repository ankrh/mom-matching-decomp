/*
 * Exploring the map and smoothing the edges of what is explored; and minimaps with their marks, cities
 * and unexplored land.
 */
#include "GLOBALS.H"
int minimap_mark_blink_count; /* 0..7 each redraw; mark shown while below 4 */

/* Centers the 12 x 10 square map view on square (x, y) of a plane: sets *view_x, *view_y to its
   top-left square (the column wrapped round the world, the row kept on the map) and refills it. */
void far Center_Map_View(int *view_x, int *view_y, int x, int y, int plane)
{
    int left;
    int top;

    if (x >= MAP_WIDTH)
        x = x - MAP_WIDTH;
    if (x < 0)
        x = x + MAP_WIDTH;
    top = y;    /* a dead store, kept: the original has it */
    left = x - MAP_VIEW_WIDTH / 2;
    if (left > 0)
        *view_x = left;
    else
        *view_x = (left + MAP_WIDTH) % MAP_WIDTH;
    top = y - MAP_VIEW_HEIGHT / 2;
    if (top > 0)
        *view_y = top;
    else
        *view_y = 0;
    if (*view_y + MAP_VIEW_HEIGHT >= MAP_HEIGHT)
        *view_y = MAP_HEIGHT - MAP_VIEW_HEIGHT;
    map_view_target_x = *view_x;
    map_view_target_y = *view_y;
    unused_map_view_pixel_x = map_view_target_x * MAP_SQUARE_WIDTH;
    unused_map_view_pixel_y = map_view_target_y * MAP_SQUARE_HEIGHT;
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
    left = x - CITY_MAP_SQUARES / 2;
    if (left > 0)
        *map_x = left;
    else
        *map_x = (left + MAP_WIDTH) % MAP_WIDTH;
    top = y - CITY_MAP_SQUARES / 2;
    if (top > 0)
        *map_y = top;
    else
        *map_y = 0;
    if (*map_y + CITY_MAP_SQUARES >= MAP_HEIGHT)
        *map_y = MAP_HEIGHT - CITY_MAP_SQUARES;
    map_view_target_x = *map_x;
    map_view_target_y = *map_y;
    unused_map_view_pixel_x = map_view_target_x * MAP_SQUARE_WIDTH;
    unused_map_view_pixel_y = map_view_target_y * MAP_SQUARE_HEIGHT;
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    Fill_Map_View_Squares(*map_x, *map_y, plane);
}

/* Sets *origin_x, *origin_y to the top-left square of a width x height minimap centered on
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
            unused_terrain = square_terrain[plane][y][wrapped_x];
            explored = square_explored[plane][y][wrapped_x];
            if (explored != 0 && explored != SQUARE_EXPLORED_FULLY)
                Draw_Picture(screen_x, screen_y, unexplored_edge_pictures[explored]);
            if (explored == 0)
                Fill_Clipped_Rectangle(screen_x, screen_y, screen_x + (MAP_SQUARE_WIDTH - 1),
                    screen_y + (MAP_SQUARE_HEIGHT - 1), 0);
            screen_x += MAP_SQUARE_WIDTH;
        }
        screen_y += MAP_SQUARE_HEIGHT;
    }
}

/* Draws the cities on explored squares in or touching the overland map view, a width x height square
   map drawn at (left, top) from square (map_x, map_y) of a plane: walled or not, sized by
   population, in their owners' banner colors. */
void far Draw_Map_View_Cities(int left, int top, int width, int height, int map_x, int map_y, int plane)
{
    int x, y, owner, picture, screen_x, screen_y, frame;
    int city, color;

    Set_Window(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH - 1, SCREEN_HEIGHT - 1);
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
        if (y + 1 < 0)
            continue;
        if (y - 1 >= height)
            continue;
        if (x + 1 < 0)
            continue;
        if (x - 1 >= width)
            continue;
        owner = city_list[city].owner;
        screen_x = x * MAP_SQUARE_WIDTH + left - 6;
        screen_y = y * MAP_SQUARE_HEIGHT + top - 6;
        /* the two branches differ only in the colors: kept apart, as in the original */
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
   corners (EXPLORED_ constants): the square gets all four and
   its eight neighbors the corners they share with it, then the edges round it are smoothed.
   Returns 0 for a square on row 0, which is only marked explored; otherwise returns nothing, which
   no caller reads. */
int far Explore_Square(int x, int y, int plane)
{
    int east_x, west_x, south_y, north_y, far_east_x, far_west_x, far_south_y, far_north_y, i;
    unsigned char (far *explored)[MAP_WIDTH];

    explored = square_explored[plane];
    if (y == 0) {
        explored[y][x] = SQUARE_EXPLORED_FULLY;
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
    explored[north_y][west_x] = explored[north_y][west_x] | EXPLORED_SE;
    explored[north_y][x] = explored[north_y][x] | EXPLORED_SOUTH;
    explored[north_y][east_x] = explored[north_y][east_x] | EXPLORED_SW;
    explored[y][west_x] = explored[y][west_x] | EXPLORED_EAST;
    explored[y][x] = SQUARE_EXPLORED_FULLY;
    explored[y][east_x] = explored[y][east_x] | EXPLORED_WEST;
    explored[south_y][west_x] = explored[south_y][west_x] | EXPLORED_NE;
    explored[south_y][x] = explored[south_y][x] | EXPLORED_NORTH;
    explored[south_y][east_x] = explored[south_y][east_x] | EXPLORED_NW;
    Smooth_Explored_Edges(x, y, plane);
    /* the 2x2 blocks round the square.
       LATENT BUG: exploring a square on column 0, 1 or 59 would leave corners unexplored north and
       south of it, a ragged edge in explored land. far_west_x or far_east_x has wrapped round the
       world, so far_west_x is past far_east_x and neither row's loop runs: the blocks north and
       south of the square are never given to Explore_Block_Corner. Nothing shows it, as that
       routine never finds a corner to explore (see there). Fixed in CP 1.60 (W674FIX). */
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
    char open_masks[6] = { EXPLORED_SW_NE, EXPLORED_ALL_BUT_SE, EXPLORED_NW_SE,
        EXPLORED_ALL_BUT_NE, EXPLORED_ALL_BUT_NW, EXPLORED_ALL_BUT_SW };
    int east_x;
    int south_y;
    unsigned char (far *explored)[MAP_WIDTH];
    int i, matched;

    explored = square_explored[plane];
    /* LATENT BUG: exploring a square on column 1 or 58 would give partly explored squares on
       column 0, a row further south, corners the player never explored; exploring one on
       Arcanus's row 38 or 39 would do so to squares on Myrror's row 0, and on Myrror's would
       change the memory after the map. east_x and south_y are neither wrapped nor kept on the
       map: for a block at column 59 (which Explore_Square gives for a square on column 1 or 58)
       the east squares are those of column 0 one row further south, and for one on row 39 (a
       square on row 38 or 39) the south squares are past the plane. Nothing sets it off: the
       corner is explored only when all four squares read have two opposite or three corners
       explored, and after the Smooth_Explored_Edges that Explore_Square runs first no four
       squares in play ever do, neither a block nor the squares read at column 59, and no two
       side by side on row 39. Fixed in CP 1.60 (W674FIX). */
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
    explored[y][x] = explored[y][x] | EXPLORED_SE;
    explored[y][east_x] = explored[y][east_x] | EXPLORED_SW;
    explored[south_y][x] = explored[south_y][x] | EXPLORED_NE;
    explored[south_y][east_x] = explored[south_y][east_x] | EXPLORED_NW;
}

/* Sets one rule of Smooth_Explored_Edges. */
#define SMOOTHING_RULE(n, own, other, add_own, add_other, side) \
    rules[n][0] = own; rules[n][1] = other; rules[n][2] = add_own; rules[n][3] = add_other; \
    rules[n][4] = side;

/* Smooths the explored edges (Explore_Square) over the 5x5 squares round (center_x, center_y) of a
   plane: where a square's explored corners and its neighbor's match a rule, adds corners to each. */
void far Smooth_Explored_Edges(int center_x, int center_y, int plane)
{
    int rule, col, left_x, next_y, rule_count, row, mask, next_mask;
    unsigned char (far *explored)[MAP_WIDTH];
    /* each rule: the square's mask, its neighbor's mask, the corners added to the square and to
       the neighbor, and which neighbor (a RULE_ constant) */
    int rules[38][5];
    int next_x, x, y;

    rule_count = 38;
    SMOOTHING_RULE(0, EXPLORED_SW, EXPLORED_SE, EXPLORED_SOUTH, EXPLORED_SOUTH, RULE_EAST)
    SMOOTHING_RULE(1, EXPLORED_ALL_BUT_NE, EXPLORED_ALL_BUT_NW, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(2, EXPLORED_ALL_BUT_SE, EXPLORED_ALL_BUT_SW, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(3, EXPLORED_NW, EXPLORED_EAST, EXPLORED_NORTH, SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(4, EXPLORED_ALL_BUT_SE, EXPLORED_ALL_BUT_NE, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(5, EXPLORED_NW, EXPLORED_SOUTH, EXPLORED_WEST, EXPLORED_ALL_BUT_NE, RULE_SOUTH)
    SMOOTHING_RULE(6, EXPLORED_NORTH, EXPLORED_SOUTH, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(7, SQUARE_EXPLORED_FULLY, EXPLORED_ALL_BUT_NW, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(8, EXPLORED_WEST, EXPLORED_SE, EXPLORED_ALL_BUT_NE, EXPLORED_SOUTH, RULE_EAST)
    SMOOTHING_RULE(9, EXPLORED_NW, EXPLORED_SE, EXPLORED_NORTH, EXPLORED_SOUTH, RULE_EAST)
    SMOOTHING_RULE(10, EXPLORED_ALL_BUT_SE, EXPLORED_WEST, SQUARE_EXPLORED_FULLY, EXPLORED_WEST, RULE_EAST)
    SMOOTHING_RULE(11, SQUARE_EXPLORED_FULLY, EXPLORED_ALL_BUT_SW, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(12, SQUARE_EXPLORED_FULLY, EXPLORED_ALL_BUT_NW, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(13, EXPLORED_ALL_BUT_NE, EXPLORED_ALL_BUT_NE, EXPLORED_ALL_BUT_NE, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(14, EXPLORED_SOUTH, EXPLORED_ALL_BUT_NW, EXPLORED_SOUTH, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(15, EXPLORED_WEST, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(16, EXPLORED_NE, EXPLORED_SOUTH, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(17, SQUARE_EXPLORED_FULLY, EXPLORED_ALL_BUT_SE, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_WEST)
    SMOOTHING_RULE(18, SQUARE_EXPLORED_FULLY, EXPLORED_ALL_BUT_NW, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(19, SQUARE_EXPLORED_FULLY, EXPLORED_ALL_BUT_NE, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_WEST)
    SMOOTHING_RULE(20, SQUARE_EXPLORED_FULLY, EXPLORED_WEST, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_WEST)
    SMOOTHING_RULE(21, EXPLORED_ALL_BUT_SW, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(22, EXPLORED_ALL_BUT_SE, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY,
        SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(23, EXPLORED_NW, EXPLORED_SW, EXPLORED_WEST, EXPLORED_WEST, RULE_SOUTH)
    SMOOTHING_RULE(24, EXPLORED_NORTH, EXPLORED_SW, SQUARE_EXPLORED_FULLY, EXPLORED_WEST, RULE_SOUTH)
    SMOOTHING_RULE(25, EXPLORED_ALL_BUT_NE, EXPLORED_WEST, SQUARE_EXPLORED_FULLY, EXPLORED_WEST, RULE_EAST)
    SMOOTHING_RULE(26, EXPLORED_NW, EXPLORED_NE, EXPLORED_NORTH, EXPLORED_NORTH, RULE_EAST)
    SMOOTHING_RULE(27, EXPLORED_NORTH, EXPLORED_SE, EXPLORED_ALL_BUT_SW, EXPLORED_EAST, RULE_SOUTH)
    SMOOTHING_RULE(28, EXPLORED_NE, EXPLORED_SE, EXPLORED_EAST, EXPLORED_EAST, RULE_SOUTH)
    SMOOTHING_RULE(29, EXPLORED_EAST, EXPLORED_ALL_BUT_SW, EXPLORED_EAST, SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(30, EXPLORED_EAST, EXPLORED_ALL_BUT_NW, EXPLORED_EAST, SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(31, EXPLORED_WEST, EXPLORED_NE, EXPLORED_ALL_BUT_SE, EXPLORED_NORTH, RULE_EAST)
    SMOOTHING_RULE(32, EXPLORED_SW, EXPLORED_EAST, EXPLORED_SOUTH, SQUARE_EXPLORED_FULLY, RULE_EAST)
    SMOOTHING_RULE(33, EXPLORED_NORTH, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(34, EXPLORED_SOUTH, EXPLORED_EAST, EXPLORED_SOUTH, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(35, SQUARE_EXPLORED_FULLY, EXPLORED_EAST, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    SMOOTHING_RULE(36, SQUARE_EXPLORED_FULLY, EXPLORED_NW, SQUARE_EXPLORED_FULLY, EXPLORED_NORTH, RULE_SOUTH)
    SMOOTHING_RULE(37, SQUARE_EXPLORED_FULLY, EXPLORED_SW_NE, SQUARE_EXPLORED_FULLY, SQUARE_EXPLORED_FULLY, RULE_SOUTH)
    explored = square_explored[plane];
    left_x = center_x - 2;
    if (left_x < 0)
        left_x = left_x + MAP_WIDTH;
    x = left_x;    /* a dead store, kept: the original has it */
    y = center_y - 2;
    if (y < 1)
        y = 1;
    /* apply every rule that fits each square and its neighbor */
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 5; col++) {
            x = left_x + col;
            if (x >= MAP_WIDTH)
                x = x - MAP_WIDTH;
            mask = explored[y][x];
            for (rule = 0; rule < rule_count; rule++) {
                if (rules[rule][0] == mask) {
                    next_y = y;
                    next_x = x;
                    switch (rules[rule][4]) {
                    case RULE_EAST:
                        next_x = x + 1;
                        if (next_x >= MAP_WIDTH)
                            next_x = next_x - MAP_WIDTH;
                        break;
                    case RULE_SOUTH:
                        next_y++;
                        if (next_y >= MAP_HEIGHT)
                            next_y = MAP_HEIGHT - 1;
                        break;
                    case RULE_WEST:
                        next_x = x - 1;
                        if (next_x < 0)
                            next_x = MAP_WIDTH - 1;
                        break;
                    }
                    next_mask = explored[next_y][next_x];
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

/* Draws at (left, top) a minimap of squares_wide x squares_high squares centered on square (x, y)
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
