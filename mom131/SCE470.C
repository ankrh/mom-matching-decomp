#include "MOM.H"
int path_cache_hits;
int path_cache_misses;
int path_cache_idx = -1; /* path_cache record found or being filled; -1 none */
/* Returns 2; nothing in the three executables calls it. */
int far FUN_CE470(void)
{
    return 2;
}

/* Gives the straight line of squares from start to dest on plane, with each step's movement cost for a group of the
   given move types (as Get_Group_Move_Types sets them); returns its number of steps, 0 if dest cannot be entered. */
int far Get_Line_Path_Move_Costs(int start_x, int start_y, int dest_x, int dest_y, int plane, signed char *step_x, signed char *step_y, signed char *step_move_cost, int move_type_0, int forester, int mountaineer, int swimming, int sailing, int flying)
{
    int num_steps, i;
    Map_EMM_Data();
    Set_Path_Map_Move_Costs(move_type_0, forester, mountaineer, swimming, sailing, flying, plane);
    if (path_map->move_cost[dest_y][dest_x] == -1) return 0;
    num_steps = Get_Wrapped_Line_Path(start_x, start_y, dest_x, dest_y, step_x, step_y, 60);
    for (i = 0; i < num_steps; i++)
        step_move_cost[i] = path_map->move_cost[(unsigned char)step_y[i]][(unsigned char)step_x[i]];
    return num_steps;
}

/*
 * Returns a cached path_cache path matching (p7, p8)->(p9, p10) on plane p11 when p19 is set; else
 * builds the movement map, marks reachable tiles, and traces the path from Find_Cheapest_Paths
 * into p12/p13/p14, first confined to the Get_Path_Search_Box box and, if that finds none, again
 * over the whole map; returns its length (0 if the destination is blocked).
 */
int far FUN_CE51E(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11, signed char * p12, signed char * p13, signed char * p14, int p15, int p16, int p17, int p18, int p19)
{
    int x, y, pos, left, top, right, bottom;
    int i, n;

    Map_EMM_Data();
    p15 = 1;
    p16 = 8;
    path_cache_idx = -1;
    if (p19 == 0) {
        p15 = 0;
    } else {
        for (i = 0; i < 140 && path_cache[i].start_x != -1; i++) {
            if (path_cache[i].start_x == p7 &&
                path_cache[i].start_y == p8 &&
                path_cache[i].dest_x == p9 &&
                path_cache[i].dest_y == p10 &&
                path_cache[i].plane == p11)
                path_cache_idx = i;
        }
        if (path_cache_idx != -1) {
            Far_Copy(p12, path_cache[path_cache_idx].step_x, path_cache[path_cache_idx].num_steps);
            Far_Copy(p13, path_cache[path_cache_idx].step_y, path_cache[path_cache_idx].num_steps);
            Far_Copy(p14, path_cache[path_cache_idx].step_move_cost, path_cache[path_cache_idx].num_steps);
            path_cache_hits++;
            return path_cache[path_cache_idx].num_steps;
        } else {
            path_cache_misses++;
        }
    }
retry:
    Set_Path_Map_Move_Costs(p1, p2, p3, p4, p5, p6, p11);
    if (p19 == 0 && p16 == 1) {
        for (y = 0; y < 40; y++)
            for (x = 0; x < 60; x++)
                if (path_map->move_cost[y][x] != -1 && (unsigned char)path_map->move_cost[y][x] > 2)
                    path_map->move_cost[y][x] = 2;
    }
    Block_Path_Map_Squares(path_map->move_cost, p17, p18, p11, p19, p9, p10, p7, p8);
    if (path_map->move_cost[p10][p9] == -1) return 0;
    if (p15 == 1) {
        Get_Path_Search_Box(p7, p8, p9, p10, &left, &top, &right, &bottom);
        for (y = 0; y < top; y++)
            for (x = 0; x < 60; x++)
                path_map->move_cost[y][x] = -1;
        for (y = bottom + 1; y < 40; y++)
            for (x = 0; x < 60; x++)
                path_map->move_cost[y][x] = -1;
        if (left < right) {
            for (y = top; y <= bottom; y++) {
                for (x = 0; x < left; x++)
                    path_map->move_cost[y][x] = -1;
                for (x = right + 1; x < 60; x++)
                    path_map->move_cost[y][x] = -1;
            }
        } else {
            for (y = top; y <= bottom; y++)
                for (x = right + 1; x < left; x++)
                    path_map->move_cost[y][x] = -1;
        }
        Find_Cheapest_Paths(p7, p8, path_map);
        n = 0;
        pos = p9 + p10 * 60;
        while (path_map->prev_square[pos] != pos) {
            ((int far *)path_map[1].move_cost)[n] = pos;
            pos = path_map->prev_square[pos];
            n++;
        }
        for (i = 0; i < n; i++) {
            x = ((int far *)path_map[1].move_cost)[n - 1 - i] % 60;
            y = ((int far *)path_map[1].move_cost)[n - 1 - i] / 60;
            p12[i] = x;
            p13[i] = y;
            p14[i] = path_map->move_cost[y][x];
        }
        if (n == 0) {
            p15 = 0;
            goto retry;
        }
    }
    if (p15 == 0) {
        Find_Cheapest_Paths(p7, p8, path_map);
        n = 0;
        pos = p9 + p10 * 60;
        while (path_map->prev_square[pos] != pos) {
            ((int far *)path_map[1].move_cost)[n] = pos;
            pos = path_map->prev_square[pos];
            n++;
        }
        for (i = 0; i < n; i++) {
            x = ((int far *)path_map[1].move_cost)[n - 1 - i] % 60;
            y = ((int far *)path_map[1].move_cost)[n - 1 - i] / 60;
            p12[i] = x;
            p13[i] = y;
            p14[i] = path_map->move_cost[y][x];
        }
    }
    return n;
}

/* Gives the box of squares a path from (start_x, start_y) to (dest_x, dest_y) is first searched in: the span widened by a quarter
   each way, or, over 30 columns apart, the short way round the wrapping world by 5; left > right when it wraps. */
void far Get_Path_Search_Box(int start_x, int start_y, int dest_x, int dest_y, int *left, int *top, int *right, int *bottom)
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
    if (*top >= 40) *top = 39;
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
    if (*left < 0) *left += 60;
    if (*right >= 60) *right -= 60;
}

/* Lists the steps, with their movement costs, of the cheapest path Find_Cheapest_Paths found to (dest_x, dest_y), or for a
   flying group the straight line from (start_x, start_y) at 2 (one move) a step; returns the number of steps. */
int far Trace_Cheapest_Path(int flying, int start_x, int start_y, int dest_x, int dest_y, signed char *step_x, signed char *step_y, signed char *step_move_cost)
{
    int square, num_line_steps, x, y;
    int i, num_steps;
    Map_EMM_Data();
    num_steps = 0;
    if (flying) {
        num_line_steps = Get_Wrapped_Line_Path(start_x, start_y, dest_x, dest_y, step_x, step_y, 60);
        for (i = 0; i < num_line_steps; i++) step_move_cost[i] = 2;
        return num_line_steps;
    }
    /* The path is followed back from its end, its squares listed in the space after path_map. */
    square = dest_x + dest_y * 60;
    while (path_map->prev_square[square] != square) {
        ((int far *)path_map[1].move_cost)[num_steps] = square;
        square = path_map->prev_square[square];
        num_steps++;
    }
    for (i = 0; i < num_steps; i++) {
        x = ((int far *)path_map[1].move_cost)[num_steps - 1 - i] % 60;
        y = ((int far *)path_map[1].move_cost)[num_steps - 1 - i] / 60;
        step_x[i] = x;
        step_y[i] = y;
        step_move_cost[i] = path_map->move_cost[y][x];
    }
    return num_steps;
}

/* Fills path_map's move costs for a group of the given move types (as Get_Group_Move_Types sets them) on plane: flying 2
   a square, 0 on an enchanted road; sailing the sailing costs; forester and mountaineer 1 a land square (any square if also
   swimming); else the cheapest of the square_movement_costs layers of its types (layer 0 for move_type_0, walking for none). */
void far Set_Path_Map_Move_Costs(int move_type_0, int forester, int mountaineer, int swimming, int sailing, int flying, int plane)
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
        Far_Fill(path_map, 0x2760, 2);     /* sic: 0x2760 bytes, past move_cost over prev_square and nearly all of path_map's 0x2780-byte block */
        flags = (char far *)square_flags[plane];
        move_costs = (char far *)path_map;
        num_squares = 0x960;
        enchanted_road = 0x18;     /* road (8) and enchanted (0x10) */
        for (i = 0; i < num_squares; i++) {
            if ((flags[i] & enchanted_road) == enchanted_road)
                move_costs[i] = 0;
        }
    } else if (sailing == 1) {
        Far_Copy(path_map, square_movement_costs[plane][5], 0x960);
    } else if (forester == 1 && mountaineer == 1) {
        if (swimming == 0) {
            for (y = 0; y < 40; y++) {
                for (x = 0; x < 60; x++) {
                    if (square_movement_costs[plane][1][y][x] == 0)
                        path_map->move_cost[y][x] = 0;
                    else if (square_movement_costs[plane][1][y][x] != -1)
                        path_map->move_cost[y][x] = 1;
                    else
                        path_map->move_cost[y][x] = -1;
                }
            }
        } else {
            for (y = 0; y < 40; y++)
                for (x = 0; x < 60; x++)
                    path_map->move_cost[y][x] = 1;
        }
    } else if (move_type_0 == 1) {
        Far_Copy(path_map, square_movement_costs[plane][0], 0x960);
        if (swimming == 1) Far_Min_Bytes(path_map, square_movement_costs[plane][4], 0x960);
        if (forester == 1) Far_Min_Bytes(path_map, square_movement_costs[plane][2], 0x960);
        if (mountaineer == 1) Far_Min_Bytes(path_map, square_movement_costs[plane][3], 0x960);
    } else if (forester == 1) {
        Far_Copy(path_map, square_movement_costs[plane][2], 0x960);
        if (swimming == 1) Far_Min_Bytes(path_map, square_movement_costs[plane][4], 0x960);
        if (mountaineer == 1) Far_Min_Bytes(path_map, square_movement_costs[plane][3], 0x960);
    } else if (mountaineer == 1) {
        Far_Copy(path_map, square_movement_costs[plane][3], 0x960);
        if (swimming == 1) Far_Min_Bytes(path_map, square_movement_costs[plane][4], 0x960);
    } else if (swimming == 1) {
        Far_Copy(path_map, square_movement_costs[plane][4], 0x960);
    } else {
        Far_Copy(path_map, square_movement_costs[plane][1], 0x960);
    }
}

/* Frees the path_cache record path_cache_idx (called once a moved group has no orders left); record 0 is never freed here. */
void far Free_Cached_Path(void)
{
    if (path_cache_idx > 0 && path_cache_idx < 140)
        path_cache[path_cache_idx].start_x = -1;
}

/* For a computer wizard (player not 0), stores the rest of a moved group's path, the steps of step_x/step_y/step_move_cost after
   (start_x, start_y) up to (dest_x, dest_y), in path_cache record path_cache_idx, or the first free one; returns 0 when it stores nothing. */
int far Cache_Group_Path(int player, int start_x, int start_y, int dest_x, int dest_y, int plane, signed char * step_x, signed char * step_y, signed char * step_move_cost)
{
    int dest_step, found, i, start_step;
    if (player == 0)
        return 0;
    start_step = -1;
    dest_step = -1;
    for (i = 0; i < 35 && (start_step == -1 || dest_step == -1); i++) {
        if (step_x[i] == start_x && step_y[i] == start_y)
            start_step = i;
        if (step_x[i] == dest_x && step_y[i] == dest_y)
            dest_step = i;
    }
    if (start_step == -1 || dest_step == -1 || dest_step <= start_step)
        return 0;
    for (i = 0; i < 140 && path_cache_idx == -1; i++) {
        if (path_cache[i].start_x == -1)
            path_cache_idx = i;
    }
    if (path_cache_idx == -1)
        return 0;
    found = 0;
    for (i = 0; i < 140 && found == 0; i++) {
        if (path_cache[i].start_x == start_x &&
            path_cache[i].start_y == start_y &&
            path_cache[i].dest_x == dest_x &&
            path_cache[i].dest_y == dest_y)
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
    Far_Copy(path_cache[path_cache_idx].step_x, &step_x[start_step + 1], path_cache[path_cache_idx].num_steps);
    Far_Copy(path_cache[path_cache_idx].step_y, &step_y[start_step + 1], path_cache[path_cache_idx].num_steps);
    Far_Copy(path_cache[path_cache_idx].step_move_cost, &step_move_cost[start_step + 1], path_cache[path_cache_idx].num_steps);
    /* no return value here: the original falls off the end, and its one caller ignores the result */
}

