/* * FUN_CE47A: prepares the map, finds a path if the destination is reachable, and copies its tile values to the output array.
   * FUN_CE51E: returns a cached path_cache path matching (p7, p8)->(p9, p10) on plane p11 when p19 is set; else builds the movement map, marks reachable tiles, and traces the path from Find_Cheapest_Paths into p12/p13/p14, first confined to the Get_Path_Search_Box box and, if that finds none, again over the whole map; returns its length (0 if the destination is blocked).
   * FUN_CEB6B: fills coordinate and value arrays from a computed path, or calls Get_Wrapped_Line_Path and marks its entries with 2.
   * FUN_CEC7F: after Map_EMM_Data, builds the path_map movement map of plane p7: with p6, fills it with 2 and clears tiles whose square_flags bits 0x18 are both set; with p5, copies square_movement_costs layer 5; with p2 and p3, sets each tile to 0/1/-1 from layer 1 (0 stays 0, -1 stays -1, else 1) or all to 1 if p4; else copies layer 0 (p1), 2 (p2), 3 (p3), 4 (p4) or 1, merging in the lower bytes of layers 4, 2 and 3 for the flags set after it via Far_Min_Bytes.
   * FUN_CE470: returns 2; uncalled.
   * Get_Path_Search_Box: gives the box a path from start to destination is first searched in: the span widened by a quarter each way (top clamped to 0..39), or, over 30 columns apart, the short way round the 60-wide world by 5.
   * Free_Cached_Path: frees the path_cache record path_cache_idx (start_x -1) when it is between 1 and 139. */
#include "MOM.H"
int path_cache_hits;
int path_cache_misses;
int path_cache_idx = -1; /* path_cache record found or being filled; -1 none */
/* Returns 2; nothing in the three executables calls it. */
int far FUN_CE470(void)
{
    return 2;
}

int far FUN_CE47A(int a, int b, int x, int y, int mode, signed char *xs, signed char *ys, signed char *out, int p9, int p10, int p11, int p12, int p13, int p14)
{
    int count, i;
    Map_EMM_Data();
    FUN_CEC7F(p9, p10, p11, p12, p13, p14, mode);
    if (path_map->move_cost[y][x] == -1) return 0;
    count = Get_Wrapped_Line_Path(a, b, x, y, xs, ys, 60);
    for (i = 0; i < count; i++)
        out[i] = path_map->move_cost[(unsigned char)ys[i]][(unsigned char)xs[i]];
    return count;
}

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
    FUN_CEC7F(p1, p2, p3, p4, p5, p6, p11);
    if (p19 == 0 && p16 == 1) {
        for (y = 0; y < 40; y++)
            for (x = 0; x < 60; x++)
                if (path_map->move_cost[y][x] != -1 && (unsigned char)path_map->move_cost[y][x] > 2)
                    path_map->move_cost[y][x] = 2;
    }
    FUN_723F5(path_map->move_cost, p17, p18, p11, p19, p9, p10, p7, p8);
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

int far FUN_CEB6B(int mode, int a, int b, int x, int y, signed char *xs, signed char *ys, signed char *out)
{
    int pos, count, px, py;
    int i, n;
    Map_EMM_Data();
    n = 0;
    if (mode) {
        count = Get_Wrapped_Line_Path(a, b, x, y, xs, ys, 60);
        for (i = 0; i < count; i++) out[i] = 2;
        return count;
    }
    pos = x + y * 60;
    while (path_map->prev_square[pos] != pos) {
        ((int far *)path_map[1].move_cost)[n] = pos;
        pos = path_map->prev_square[pos];
        n++;
    }
    for (i = 0; i < n; i++) {
        px = ((int far *)path_map[1].move_cost)[n - 1 - i] % 60;
        py = ((int far *)path_map[1].move_cost)[n - 1 - i] / 60;
        xs[i] = px;
        ys[i] = py;
        out[i] = path_map->move_cost[py][px];
    }
    return n;
}

void far FUN_CEC7F(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int x;
    int y;
    int i;
    unsigned char mask;
    int n;
    char far *src;
    char far *dst;

    Map_EMM_Data();
    if (p6 == 1) {
        Far_Fill(path_map, 0x2760, 2);
        src = (char far *)square_flags[p7];
        dst = (char far *)path_map;
        n = 0x960;
        mask = 0x18;
        for (i = 0; i < n; i++) {
            if ((src[i] & mask) == mask)
                dst[i] = 0;
        }
    } else if (p5 == 1) {
        Far_Copy(path_map, square_movement_costs[p7][5], 0x960);
    } else if (p2 == 1 && p3 == 1) {
        if (p4 == 0) {
            for (y = 0; y < 40; y++) {
                for (x = 0; x < 60; x++) {
                    if (square_movement_costs[p7][1][y][x] == 0)
                        path_map->move_cost[y][x] = 0;
                    else if (square_movement_costs[p7][1][y][x] != -1)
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
    } else if (p1 == 1) {
        Far_Copy(path_map, square_movement_costs[p7][0], 0x960);
        if (p4 == 1) Far_Min_Bytes(path_map, square_movement_costs[p7][4], 0x960);
        if (p2 == 1) Far_Min_Bytes(path_map, square_movement_costs[p7][2], 0x960);
        if (p3 == 1) Far_Min_Bytes(path_map, square_movement_costs[p7][3], 0x960);
    } else if (p2 == 1) {
        Far_Copy(path_map, square_movement_costs[p7][2], 0x960);
        if (p4 == 1) Far_Min_Bytes(path_map, square_movement_costs[p7][4], 0x960);
        if (p3 == 1) Far_Min_Bytes(path_map, square_movement_costs[p7][3], 0x960);
    } else if (p3 == 1) {
        Far_Copy(path_map, square_movement_costs[p7][3], 0x960);
        if (p4 == 1) Far_Min_Bytes(path_map, square_movement_costs[p7][4], 0x960);
    } else if (p4 == 1) {
        Far_Copy(path_map, square_movement_costs[p7][4], 0x960);
    } else {
        Far_Copy(path_map, square_movement_costs[p7][1], 0x960);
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

