/*
 * The movement paths of groups on the overland map: finding the cheapest by a group's move types, and
 * keeping the computer wizards' paths from turn to turn.
 */
#include "GLOBALS.H"
int unused_path_cache_hits;
int unused_path_cache_misses;
int path_cache_idx = -1; /* path_cache record found or being filled; -1 none */

/* Returns 2; nothing in the three executables calls it.
   Changed in CP 1.60 (W816OPT): its bytes hold part of Find_Group_Path's new code. */
int far Unused_Return_2(void)
{
    return 2;
}

/* Gives the straight line of squares from start to dest on plane, with each step's movement cost for a group of the
   given move types (as Get_Group_Move_Types sets them); returns its number of steps, 0 if dest cannot be entered.
   Nothing in the three executables calls it.
   Changed in CP 1.60 (W816OPT): its bytes hold part of Find_Group_Path's new code. */
int far Unused_Get_Line_Path_Move_Costs(int start_x, int start_y, int dest_x, int dest_y, int plane,
    signed char *step_x, signed char *step_y, signed char *step_move_cost, int cavalry, int forester,
    int mountaineer, int swimming, int sailing, int flying)
{
    int num_steps, i;

    Map_EMM_Data();
    Set_Path_Map_Move_Costs(cavalry, forester, mountaineer, swimming, sailing, flying, plane);
    if (path_map->move_cost[dest_y][dest_x] == -1) return 0;
    num_steps = Get_Wrapped_Line_Path(start_x, start_y, dest_x, dest_y, step_x, step_y, MAP_WIDTH);
    for (i = 0; i < num_steps; i++)
        step_move_cost[i] = path_map->move_cost[(unsigned char)step_y[i]][(unsigned char)step_x[i]];
    return num_steps;
}

/* Finds the cheapest path for a player's group of the given move types (as Get_Group_Move_Types sets them)
   from start to dest on plane, a computer wizard's from path_cache when there; returns its number of steps,
   0 if there is none.
   Changed in CP 1.60 (W816OPT): it uses CP's new path search, and computer wizards' paths are no
   longer cached. */
int far Find_Group_Path(int cavalry, int forester, int mountaineer, int swimming, int sailing,
    int flying, int start_x, int start_y, int dest_x, int dest_y, int plane, signed char *step_x,
    signed char *step_y, signed char *step_move_cost, int in_search_box, int moves, int num_to_carry,
    int group_size, int player)
{
    int x, y, square, left, top, right, bottom;
    int i, num_steps;

    Map_EMM_Data();
    in_search_box = 1;     /* both set here whatever the caller passed */
    moves = 8;
    path_cache_idx = -1;
    if (player == PLAYER_HUMAN) {
        in_search_box = 0;
    } else {
        for (i = 0; i < MAX_CACHED_PATHS && path_cache[i].start_x != -1; i++) {
            if (path_cache[i].start_x == start_x &&
                path_cache[i].start_y == start_y &&
                path_cache[i].dest_x == dest_x &&
                path_cache[i].dest_y == dest_y && path_cache[i].plane == plane)
                path_cache_idx = i;
        }
        if (path_cache_idx != -1) {
            Far_Copy((void far *)step_x, path_cache[path_cache_idx].step_x, path_cache[path_cache_idx].num_steps);
            Far_Copy((void far *)step_y, path_cache[path_cache_idx].step_y, path_cache[path_cache_idx].num_steps);
            Far_Copy((void far *)step_move_cost, path_cache[path_cache_idx].step_move_cost,
                path_cache[path_cache_idx].num_steps);
            unused_path_cache_hits++;
            return path_cache[path_cache_idx].num_steps;
        } else {
            unused_path_cache_misses++;
        }
    }
    /* A computer wizard's path is first searched for in the Get_Path_Search_Box box only, and,
       if none is found there, again over the whole map; the human player's at once over the whole map. */
retry:
    Set_Path_Map_Move_Costs(cavalry, forester, mountaineer, swimming, sailing, flying, plane);
    if (player == PLAYER_HUMAN && moves == 1) {     /* never: moves is 8 */
        for (y = 0; y < MAP_HEIGHT; y++)
            for (x = 0; x < MAP_WIDTH; x++)
                if (path_map->move_cost[y][x] != -1 && (unsigned char)path_map->move_cost[y][x] > 2)
                    path_map->move_cost[y][x] = 2;
    }
    Block_Path_Map_Squares(path_map->move_cost, num_to_carry, group_size, plane, player, dest_x, dest_y,
        start_x, start_y);
    if (path_map->move_cost[dest_y][dest_x] == -1) return 0;
    if (in_search_box == 1) {
        Get_Path_Search_Box(start_x, start_y, dest_x, dest_y, &left, &top, &right, &bottom);
        /* Every square outside the box cannot be entered. */
        for (y = 0; y < top; y++)
            for (x = 0; x < MAP_WIDTH; x++)
                path_map->move_cost[y][x] = -1;
        for (y = bottom + 1; y < MAP_HEIGHT; y++)
            for (x = 0; x < MAP_WIDTH; x++)
                path_map->move_cost[y][x] = -1;
        if (left < right) {
            for (y = top; y <= bottom; y++) {
                for (x = 0; x < left; x++)
                    path_map->move_cost[y][x] = -1;
                for (x = right + 1; x < MAP_WIDTH; x++)
                    path_map->move_cost[y][x] = -1;
            }
        } else {
            for (y = top; y <= bottom; y++)
                for (x = right + 1; x < left; x++)
                    path_map->move_cost[y][x] = -1;
        }
        Find_Cheapest_Paths(start_x, start_y, path_map);
        /* The path is followed back from its end. */
        num_steps = 0;
        square = dest_x + dest_y * MAP_WIDTH;
        while (path_map->prev_square[square] != square) {
            path_map->path_squares[num_steps] = square;
            square = path_map->prev_square[square];
            num_steps++;
        }
        for (i = 0; i < num_steps; i++) {
            x = path_map->path_squares[num_steps - 1 - i] % MAP_WIDTH;
            y = path_map->path_squares[num_steps - 1 - i] / MAP_WIDTH;
            step_x[i] = x;
            step_y[i] = y;
            step_move_cost[i] = path_map->move_cost[y][x];
        }
        if (num_steps == 0) {
            in_search_box = 0;
            goto retry;     /* a loop's continue would jump through an extra jump at its end */
        }
    }
    if (in_search_box == 0) {
        Find_Cheapest_Paths(start_x, start_y, path_map);
        num_steps = 0;
        square = dest_x + dest_y * MAP_WIDTH;
        while (path_map->prev_square[square] != square) {
            path_map->path_squares[num_steps] = square;
            square = path_map->prev_square[square];
            num_steps++;
        }
        for (i = 0; i < num_steps; i++) {
            x = path_map->path_squares[num_steps - 1 - i] % MAP_WIDTH;
            y = path_map->path_squares[num_steps - 1 - i] / MAP_WIDTH;
            step_x[i] = x;
            step_y[i] = y;
            step_move_cost[i] = path_map->move_cost[y][x];
        }
    }
    return num_steps;
}

/* Gives the box of squares a path from (start_x, start_y) to (dest_x, dest_y) is first searched in: the
   span widened by a quarter each way, or, over 30 columns apart, the short way round the wrapping world by
   5; left > right when it wraps. */
void far Get_Path_Search_Box(int start_x, int start_y, int dest_x, int dest_y, int *left, int *top,
    int *right, int *bottom)
{
    int x_margin;
    int y_margin;
    int x_span;

    y_margin = abs(start_y - dest_y) / 4;
    if (start_y <= dest_y) {
        *top = start_y - y_margin;
        *bottom = dest_y + y_margin;
    } else {
        *top = dest_y - y_margin;
        *bottom = start_y + y_margin;
    }
    if (*top < 0) *top = 0;
    /* LATENT BUG: a computer wizard's search box reaching below the map's bottom row would block
       squares past the map's end, over the path search's total costs. *bottom (up to row 48) was
       meant here, not *top (never past row 39); but the rows past 39 that Find_Group_Path then
       blocks lie in path_map's total_cost, which Find_Cheapest_Paths sets afresh before reading it. */
    if (*top >= MAP_HEIGHT) *top = MAP_HEIGHT - 1;
    x_span = abs(start_x - dest_x);
    if (x_span > 30) {
        x_margin = 5;
        if (start_x <= dest_x) {
            *left = dest_x - x_margin;
            *right = start_x + x_margin;
        } else {
            *left = start_x - x_margin;
            *right = dest_x + x_margin;
        }
    } else {
        x_margin = x_span / 4;
        if (start_x <= dest_x) {
            *left = start_x - x_margin;
            *right = dest_x + x_margin;
        } else {
            *left = dest_x - x_margin;
            *right = start_x + x_margin;
        }
    }
    if (*left < 0) *left += MAP_WIDTH;
    if (*right >= MAP_WIDTH) *right -= MAP_WIDTH;
}

/* Lists the steps, with their movement costs, of the cheapest path Find_Cheapest_Paths found to (dest_x,
   dest_y), or for a flying group the straight line from (start_x, start_y) at 2 (one move) a step; returns
   the number of steps. Nothing in the three executables calls it. */
int far Unused_Trace_Cheapest_Path(int flying, int start_x, int start_y, int dest_x, int dest_y,
    signed char *step_x, signed char *step_y, signed char *step_move_cost)
{
    int square, num_line_steps, x, y;
    int i, num_steps;

    Map_EMM_Data();
    num_steps = 0;
    if (flying) {
        num_line_steps = Get_Wrapped_Line_Path(start_x, start_y, dest_x, dest_y, step_x, step_y, MAP_WIDTH);
        for (i = 0; i < num_line_steps; i++) step_move_cost[i] = 2;
        return num_line_steps;
    }
    /* The path is followed back from its end. */
    square = dest_x + dest_y * MAP_WIDTH;
    while (path_map->prev_square[square] != square) {
        path_map->path_squares[num_steps] = square;
        square = path_map->prev_square[square];
        num_steps++;
    }
    for (i = 0; i < num_steps; i++) {
        x = path_map->path_squares[num_steps - 1 - i] % MAP_WIDTH;
        y = path_map->path_squares[num_steps - 1 - i] / MAP_WIDTH;
        step_x[i] = x;
        step_y[i] = y;
        step_move_cost[i] = path_map->move_cost[y][x];
    }
    return num_steps;
}

/* Fills path_map's move costs for a group of the given move types (as Get_Group_Move_Types sets them) on
   plane: flying 2 a square, 0 on an enchanted road; sailing the sailing costs; forester and mountaineer 1 a
   square walking enters, 0 where walking costs nothing (1 any square if also swimming); else the cheapest
   of the square_movement_costs layers of its types (walking for none). */
void far Set_Path_Map_Move_Costs(int cavalry, int forester, int mountaineer, int swimming, int sailing,
    int flying, int plane)
{
    int x;
    int y;
    int i;
    unsigned char enchanted_road;
    int num_squares;
    char far *flags;
    char far *move_costs;

    Map_EMM_Data();
    if (flying == 1) {
        /* sic: 0x2760 bytes, past move_cost over prev_square and nearly all of path_map */
        Far_Fill(path_map, 0x2760, 2);
        flags = (char far *)square_flags[plane];
        move_costs = (char far *)path_map;
        num_squares = MAP_WIDTH * MAP_HEIGHT;
        enchanted_road = SQUARE_ROAD | SQUARE_ENCHANTED_ROAD;
        for (i = 0; i < num_squares; i++) {
            if ((flags[i] & enchanted_road) == enchanted_road)
                move_costs[i] = 0;
        }
    } else if (sailing == 1) {
        Far_Copy(path_map, square_movement_costs[plane][MOVE_COST_SAILING], MAP_WIDTH * MAP_HEIGHT);
    } else if (forester == 1 && mountaineer == 1) {
        if (swimming == 0) {
            for (y = 0; y < MAP_HEIGHT; y++) {
                for (x = 0; x < MAP_WIDTH; x++) {
                    if (square_movement_costs[plane][MOVE_COST_WALKING][y][x] == 0)
                        path_map->move_cost[y][x] = 0;
                    else if (square_movement_costs[plane][MOVE_COST_WALKING][y][x] != -1)
                        path_map->move_cost[y][x] = 1;
                    else
                        path_map->move_cost[y][x] = -1;
                }
            }
        } else {
            for (y = 0; y < MAP_HEIGHT; y++)
                for (x = 0; x < MAP_WIDTH; x++)
                    path_map->move_cost[y][x] = 1;
        }
    } else if (cavalry == 1) {
        Far_Copy(path_map, square_movement_costs[plane][MOVE_COST_CAVALRY], MAP_WIDTH * MAP_HEIGHT);
        if (swimming == 1)
            Far_Min_Bytes(path_map, square_movement_costs[plane][MOVE_COST_SWIMMING],
                MAP_WIDTH * MAP_HEIGHT);
        if (forester == 1)
            Far_Min_Bytes(path_map, square_movement_costs[plane][MOVE_COST_FORESTER],
                MAP_WIDTH * MAP_HEIGHT);
        if (mountaineer == 1)
            Far_Min_Bytes(path_map, square_movement_costs[plane][MOVE_COST_MOUNTAINEER],
                MAP_WIDTH * MAP_HEIGHT);
    } else if (forester == 1) {
        Far_Copy(path_map, square_movement_costs[plane][MOVE_COST_FORESTER], MAP_WIDTH * MAP_HEIGHT);
        if (swimming == 1)
            Far_Min_Bytes(path_map, square_movement_costs[plane][MOVE_COST_SWIMMING],
                MAP_WIDTH * MAP_HEIGHT);
        if (mountaineer == 1)
            Far_Min_Bytes(path_map, square_movement_costs[plane][MOVE_COST_MOUNTAINEER],
                MAP_WIDTH * MAP_HEIGHT);
    } else if (mountaineer == 1) {
        Far_Copy(path_map, square_movement_costs[plane][MOVE_COST_MOUNTAINEER], MAP_WIDTH * MAP_HEIGHT);
        if (swimming == 1)
            Far_Min_Bytes(path_map, square_movement_costs[plane][MOVE_COST_SWIMMING],
                MAP_WIDTH * MAP_HEIGHT);
    } else if (swimming == 1) {
        Far_Copy(path_map, square_movement_costs[plane][MOVE_COST_SWIMMING], MAP_WIDTH * MAP_HEIGHT);
    } else {
        Far_Copy(path_map, square_movement_costs[plane][MOVE_COST_WALKING], MAP_WIDTH * MAP_HEIGHT);
    }
}

/* Frees the path_cache record path_cache_idx (called once a moved group has no orders left). */
void far Free_Cached_Path(void)
{
    /* BUG: after a computer wizard's or the neutral player's group whose path is in path_cache
       record 0 arrives, any such group, of the same player or another, that later begins a turn
       on the square the first began its last turn on, bound for the same destination, follows
       that old path without a new search; where the way has since been blocked, it stands there
       turn after turn. path_cache_idx > 0 is tested where >= 0 was meant, so record 0 is never
       freed. */
    if (path_cache_idx > 0 && path_cache_idx < MAX_CACHED_PATHS)
        path_cache[path_cache_idx].start_x = -1;
}

/* For a computer wizard (player not 0), stores the rest of a moved group's path, the steps of
   step_x/step_y/step_move_cost after (start_x, start_y) up to (dest_x, dest_y), in path_cache record
   path_cache_idx, or the first free one; returns 0 when it stores nothing. */
int far Cache_Group_Path(int player, int start_x, int start_y, int dest_x, int dest_y, int plane,
    signed char *step_x, signed char *step_y, signed char *step_move_cost)
{
    int dest_step, found, i, start_step;

    if (player == PLAYER_HUMAN)
        return 0;
    start_step = -1;
    dest_step = -1;
    for (i = 0; i < MAX_CACHED_STEPS && (start_step == -1 || dest_step == -1); i++) {
        if (step_x[i] == start_x && step_y[i] == start_y)
            start_step = i;
        if (step_x[i] == dest_x && step_y[i] == dest_y)
            dest_step = i;
    }
    if (start_step == -1 || dest_step == -1 || dest_step <= start_step)
        return 0;
    for (i = 0; i < MAX_CACHED_PATHS && path_cache_idx == -1; i++) {
        if (path_cache[i].start_x == -1)
            path_cache_idx = i;
    }
    if (path_cache_idx == -1)
        return 0;
    found = 0;
    for (i = 0; i < MAX_CACHED_PATHS && found == 0; i++) {
        if (path_cache[i].start_x == start_x &&
            path_cache[i].start_y == start_y &&
            path_cache[i].dest_x == dest_x && path_cache[i].dest_y == dest_y)
            found = 1;
    }
    if (found == 1)
        return 0;
    path_cache[path_cache_idx].start_x = start_x;
    path_cache[path_cache_idx].start_y = start_y;
    path_cache[path_cache_idx].dest_x = dest_x;
    path_cache[path_cache_idx].dest_y = dest_y;
    path_cache[path_cache_idx].plane = plane;
    path_cache[path_cache_idx].num_steps = dest_step - start_step;
    Far_Copy(path_cache[path_cache_idx].step_x, (void far *)&step_x[start_step + 1],
        path_cache[path_cache_idx].num_steps);
    Far_Copy(path_cache[path_cache_idx].step_y, (void far *)&step_y[start_step + 1],
        path_cache[path_cache_idx].num_steps);
    Far_Copy(path_cache[path_cache_idx].step_move_cost, (void far *)&step_move_cost[start_step + 1],
        path_cache[path_cache_idx].num_steps);
    /* no return value here: the original falls off the end, and its one caller ignores the result */
}
