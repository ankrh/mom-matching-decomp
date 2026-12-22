/*
 * Find_Cheapest_Grid_Path: finds the cheapest 8-way path between two cells of a width x height grid of step costs
 *   (0xFF impassable) by relaxing every cell against its neighbours until nothing changes, writes
 *   the path's cells after the start, and returns its length (0 if unreachable).
 * FUN_D4766: paths from (x1, y1) to (x2, y2) on the 60 x 40 map, directly with Find_Local_Map_Path inside one 5 x 5 block, else block by block along a 12 x 8 block route (Get_Wrapped_Line_Path if mode is 1, else Find_Block_Route on grid), writing each step's cost from map to costs until moves + 6 run out, and returns the steps written (0 if unreachable).
 * Find_Local_Map_Path: finds the cheapest path between map squares on the 60 x 40 map through the 15 x 15 squares (3 x 3 blocks) round the start's 5 x 5 block (wrapping east-west, nothing past the north and south edges) with Find_Cheapest_Grid_Path, and returns the path's length.
 * Find_Block_Route: finds the shortest block route on the 12 x 8 grid of 5 x 5 blocks whose bits 1/4/8/2 open the exits north/south/west/east (west and east wrapping within the row), opening the goal block's exits from its bits 0x10-0x80 for the search, writes the route from the start and returns its length (1 if already there, 0 if none).
 * Get_Block_Edge_Squares: lists the passable squares (cost not 0xFF) on the edge of a 5 x 5 block facing the next block (west/east by the next block's x, west across the wrap from block 0 to 11, else south or north), in the order edge_square_order gives, and returns how many.
 */
#include "MOM.H"
int reverse_path_cells[100]; /* the path's cells from the goal back toward the start */
unsigned char path_cell_costs[226]; /* per cell: cheapest cost from the start, 0xFF unreached */
int path_prev_cells[225]; /* per cell: the cell it is reached from, itself if none */
int edge_square_order[5] = {2, 1, 3, 0, 4}; /* squares along a 5-square block edge, middle first */
/* relaxes cell against its count neighbours at the offsets, then moves to the next cell: entering
   a cell costs its own step cost */
#define RELAX(offsets, count) \
    step_cost = step_costs[cell]; \
    if (step_cost != 0xFF) { \
        old_from = path_prev_cells[cell]; \
        for (k = 0; k < count; k++) { \
            neighbour = cell + offsets[k]; \
            neighbour_cost = path_cell_costs[neighbour]; \
            if (neighbour_cost != 0xFF) { \
                new_cost = neighbour_cost + step_cost; \
                if (path_cell_costs[cell] > new_cost) { \
                    path_prev_cells[cell] = neighbour; \
                    path_cell_costs[cell] = new_cost; \
                    if (path_prev_cells[cell] != old_from) changed = 1; \
                } \
            } \
        } \
    } \
    cell++;

/* Finds the cheapest 8-way path from the start to the goal on a width x height grid of step costs
   (0xFF impassable), writes its cells after the start into path_xs/path_ys, returns its length or 0. */
int far Find_Cheapest_Grid_Path(int start_x, int start_y, int goal_x, int goal_y, int width, int height,
                  unsigned char *step_costs, char *path_xs, char *path_ys)
{
    int i;
    int changed;
    int neighbour;
    int old_from;
    int row;
    int col;
    int inner_cols;
    int neighbour_cost;
    int inner_rows;
    int step_cost;
    int num_cells;
    unsigned char new_cost;
    int path_length;
    int inner_offsets[8];
    int left_edge_offsets[8];
    int right_edge_offsets[8];
    int top_left_offsets[8];
    int top_right_offsets[8];
    int bottom_left_offsets[8];
    int bottom_right_offsets[8];
    int top_edge_offsets[8];
    int bottom_edge_offsets[8];
    register int cell;
    int k;

    inner_offsets[0] = -width - 1;
    inner_offsets[1] = -width;
    inner_offsets[2] = -width + 1;
    inner_offsets[3] = -1;
    inner_offsets[4] = 1;
    inner_offsets[5] = width - 1;
    inner_offsets[6] = width;
    inner_offsets[7] = width + 1;
    left_edge_offsets[0] = -width;
    left_edge_offsets[1] = -width + 1;
    left_edge_offsets[2] = 1;
    left_edge_offsets[3] = width;
    left_edge_offsets[4] = width + 1;
    right_edge_offsets[0] = -width - 1;
    right_edge_offsets[1] = -width;
    right_edge_offsets[2] = -1;
    right_edge_offsets[3] = width;
    right_edge_offsets[4] = width - 1;
    top_left_offsets[0] = 1;
    top_left_offsets[1] = width;
    top_left_offsets[2] = width + 1;
    top_right_offsets[0] = -1;
    top_right_offsets[1] = width;
    top_right_offsets[2] = width - 1;
    bottom_left_offsets[0] = 1;
    bottom_left_offsets[1] = -width;
    bottom_left_offsets[2] = -width + 1;
    bottom_right_offsets[0] = -1;
    bottom_right_offsets[1] = -width;
    bottom_right_offsets[2] = -width - 1;
    top_edge_offsets[0] = -1;
    top_edge_offsets[1] = 1;
    top_edge_offsets[2] = width;
    top_edge_offsets[3] = width - 1;
    top_edge_offsets[4] = width + 1;
    bottom_edge_offsets[0] = -1;
    bottom_edge_offsets[1] = 1;
    bottom_edge_offsets[2] = -width;
    bottom_edge_offsets[3] = -width - 1;
    bottom_edge_offsets[4] = -width + 1;
    path_length = 0;
    if (step_costs[goal_y * width + goal_x] == 0xFF) return 0;
    if (step_costs[start_y * width + start_x] == 0xFF) return 0;
    num_cells = width * height;
    for (i = 0; i < num_cells; i++) path_prev_cells[i] = i;
    for (i = 0; i < num_cells; i++) path_cell_costs[i] = 0xFF;
    path_cell_costs[start_x + start_y * width] = 0;
    /* sweep the grid row by row until a sweep changes no cell's way in */
    changed = 1;
    while (changed == 1) {
        changed = 0;
        inner_cols = width - 2;
        inner_rows = height - 2;
        cell = 0;
        RELAX(top_left_offsets, 3)
        for (col = 0; col < inner_cols; col++) {
            RELAX(top_edge_offsets, 5)
        }
        RELAX(top_right_offsets, 3)
        for (row = 0; row < inner_rows; row++) {
            RELAX(left_edge_offsets, 5)
            for (col = 0; col < inner_cols; col++) {
                RELAX(inner_offsets, 8)
            }
            RELAX(right_edge_offsets, 5)
        }
        RELAX(bottom_left_offsets, 3)
        for (col = 0; col < inner_cols; col++) {
            RELAX(bottom_edge_offsets, 5)
        }
        RELAX(bottom_right_offsets, 3)
    }
    path_length = 0;
    cell = goal_x + goal_y * width;
    while (path_prev_cells[cell] != cell) {
        reverse_path_cells[path_length] = cell;
        cell = path_prev_cells[cell];
        path_length++;
    }
    if (start_x + start_y * width != cell) return 0; /* the goal was not reached from the start */
    for (i = 0; i < path_length; i++) {
        path_xs[i] = reverse_path_cells[path_length - 1 - i] % width;
        path_ys[i] = reverse_path_cells[path_length - 1 - i] / width;
    }
    return path_length;
}

int far FUN_D4766(int x1, int y1, int x2, int y2, unsigned char far *map,
                  unsigned char far *grid, char *outx, char *outy, char *costs,
                  int moves, int mode)
{
    int len;
    int cx1;
    int cy1;
    int cx2;
    int cy2;
    int curx;
    int cury;
    int pos;
    int n;
    int i;
    int xs[5];
    int ys[5];
    int cnt;
    unsigned char px[36];
    unsigned char py[36];
    register int j;

    moves += 6;
    if (*(map + y2 * 60 + x2) == 0xFF) return 0;
    cx1 = x1 / 5;
    cy1 = y1 / 5;
    cx2 = x2 / 5;
    cy2 = y2 / 5;
    if (cx1 == cx2 && cy1 == cy2) {
        n = Find_Local_Map_Path(x1, y1, x2, y2, outx, outy, map);
        if (n != 0) {
            for (j = 0; j < n; j++) {
                costs[j] = *(map + outy[j] * 60 + outx[j]);
                moves -= costs[j];
            }
            return n;
        }
    }
    if (mode == 1)
        len = Get_Wrapped_Line_Path(cx1, cy1, cx2, cy2, px, py, 12);
    else
        len = Find_Block_Route(cx1, cy1, cx2, cy2, px, py, grid);
    if (len == 0) return 0;
    curx = x1;
    cury = y1;
    pos = 0;
    for (i = 0; moves > 0 && i <= len && (curx != x2 || cury != y2); i++) {
        if (len - 2 <= i) {
            xs[0] = x2;
            ys[0] = y2;
            cnt = 1;
        } else {
            cnt = Get_Block_Edge_Squares(px[i + 1], py[i + 1], px[i + 2], py[i + 2], xs, ys, map);
        }
        if (cnt == 0) return 0;
        n = 0;
        for (j = 0; j < cnt && n == 0; j++)
            n = Find_Local_Map_Path(curx, cury, xs[j], ys[j], outx + pos, outy + pos, map);
        if (n == 0) return 0;
        for (j = 0; j < n; j++) {
            costs[pos + j] = *(map + outy[pos + j] * 60 + outx[pos + j]);
            moves -= costs[pos + j];
        }
        if (len - 2 <= i) {
            curx = outx[pos + n - 1];
            cury = outy[pos + n - 1];
            pos += n;
        } else {
            curx = outx[pos];
            cury = outy[pos];
            pos++;
            for (j = 0; j < n && (px[i + 1] != curx / 5 || py[i + 1] != cury / 5); j++) {
                curx = outx[pos];
                cury = outy[pos];
                pos++;
            }
        }
    }
    return pos;
}

/* Finds the cheapest path between map squares within the 3 x 3 blocks round the start's 5 x 5 block,
   on the 60 x 40 square_costs (0xFF impassable); writes it into path_xs/path_ys, returns its length or 0. */
int far Find_Local_Map_Path(int start_x, int start_y, int goal_x, int goal_y, char *path_xs, char *path_ys,
                  unsigned char far *square_costs)
{
    int window_size;
    int block_x;
    int block_y;
    int window_x;
    int window_y;
    int path_length;
    int i;
    int local_start_x;
    int local_goal_x;
    int local_start_y;
    int local_goal_y;
    unsigned char window_costs[225];
    register int col;
    register int row;

    block_x = start_x / 5;
    block_y = start_y / 5;
    window_x = (block_x - 1) * 5;
    window_y = (block_y - 1) * 5;
    local_start_x = start_x - window_x;
    local_start_y = start_y - window_y;
    local_goal_x = goal_x - window_x;
    local_goal_y = goal_y - window_y;
    /* the map wraps east-west */
    if (local_start_x > 15) local_start_x = start_x - 60 - window_x;
    if (local_goal_x > 15) local_goal_x = goal_x - 60 - window_x;
    if (local_start_x < 0) local_start_x = start_x + 60 - window_x;
    if (local_goal_x < 0) local_goal_x = goal_x + 60 - window_x;
    window_size = 15;
    for (row = 0; row < window_size; row++) {
        for (col = 0; col < window_size; col++) {
            window_costs[row * 15 + col] = *(square_costs + (row + window_y) * 60 + col + window_x);
        }
    }
    if (block_x == 0) { /* the west column of blocks comes from the east edge of the map */
        for (row = 0; row < window_size; row++) {
            for (col = 0; col < 5; col++) {
                window_costs[row * 15 + col] = *(square_costs + (row + window_y) * 60 + col + 55);
            }
        }
    }
    if (block_x == 11) { /* the east column of blocks comes from the west edge of the map */
        for (row = 0; row < window_size; row++) {
            for (col = 0; col < 5; col++) {
                window_costs[row * 15 + col + 10] = *(square_costs + (row + window_y) * 60 + col);
            }
        }
    }
    if (block_y == 0) { /* nothing beyond the north edge */
        for (row = 0; row < 5; row++) {
            for (col = 0; col < window_size; col++) {
                window_costs[row * 15 + col] = 0xFF;
            }
        }
    }
    if (block_y == 7) { /* nothing beyond the south edge */
        for (row = 0; row < 5; row++) {
            for (col = 0; col < window_size; col++) {
                window_costs[(row + 10) * 15 + col] = 0xFF;
            }
        }
    }
    path_length = Find_Cheapest_Grid_Path(local_start_x, local_start_y, local_goal_x, local_goal_y,
                            window_size, window_size, window_costs, path_xs, path_ys);
    for (i = 0; i < path_length; i++) {
        path_xs[i] += window_x;
        if (path_xs[i] < 0) path_xs[i] += 60;
        if (path_xs[i] >= 60) path_xs[i] -= 60;
        path_ys[i] += window_y;
        if (path_ys[i] < 0) path_ys[i] += 40;
        if (path_ys[i] >= 40) path_ys[i] -= 40;
    }
    return path_length;
}

/* takes the way in from the neighbour block at block + offset if the exit bit is set and it is
   cheaper: each block entered costs 1 */
#define STEP(bit, offset) \
    if (exits & bit) { \
        neighbour = block + offset; \
        new_cost = block_costs[neighbour] + 1; \
        if (block_costs[block] > new_cost) { \
            old_from = prev_blocks[block]; \
            prev_blocks[block] = neighbour; \
            block_costs[block] = new_cost; \
            if (prev_blocks[block] != old_from) changed = 1; \
        } \
    }

/* Finds the shortest route from block to block on the 12 x 8 grid of 5 x 5 blocks through the exits
   block_exits opens; writes it from the start into route_xs/route_ys, returns its length or 0. */
int far Find_Block_Route(int start_x, int start_y, int goal_x, int goal_y, char *route_xs, char *route_ys,
                  unsigned char far *block_exits)
{
    int route_length;
    int new_cost;
    int goal_block;
    int neighbour;
    int goal_north;
    int goal_south;
    int goal_east;
    int goal_west;
    int exits;
    int i;
    int col;
    int inner_cols;
    int num_rows;
    int row;
    int changed;
    int old_from;
    int goal_exits;
    int *reverse_route;
    register int *prev_blocks;
    register unsigned char *block_costs;
    register int block;

    route_length = 0;
    prev_blocks = path_prev_cells;
    block_costs = path_cell_costs;
    reverse_route = reverse_path_cells;
    if (start_x == goal_x && start_y == goal_y) {
        *route_xs = start_x;
        *route_ys = start_y;
        return 1;
    }
    for (i = 0; i < 96; i++) prev_blocks[i] = i;
    for (i = 0; i < 96; i++) block_costs[i] = 0xFF;
    block_costs[start_x + start_y * 12] = 0;
    goal_block = goal_y * 12 + goal_x;
    goal_exits = block_exits[goal_block];
    /* for the search, open the goal block's exits north/south/west/east (1/4/8/2) wherever its
       edge is open at all (0x10/0x40/0x80/0x20) */
    goal_north = goal_exits & 1;
    goal_south = goal_exits & 4;
    goal_east = goal_exits & 2;
    goal_west = goal_exits & 8;
    if (goal_exits & 0x10) goal_exits = goal_exits | 1;
    if (goal_exits & 0x40) goal_exits = goal_exits | 4;
    if (goal_exits & 0x80) goal_exits = goal_exits | 8;
    if (goal_exits & 0x20) goal_exits = goal_exits | 2;
    block_exits[goal_block] = goal_exits;
    /* sweep the grid row by row until a sweep changes no block's way in */
    changed = 1;
    while (changed == 1) {
        changed = 0;
        inner_cols = 10;
        num_rows = 8;
        block = 0;
        for (row = 0; row < num_rows; row++) {
            exits = block_exits[block]; /* west edge: west wraps to the row's east end */
            STEP(1, -12)
            STEP(4, 12)
            STEP(8, 11)
            STEP(2, 1)
            block++;
            for (col = 0; col < inner_cols; col++) {
                exits = block_exits[block];
                STEP(1, -12)
                STEP(4, 12)
                STEP(8, -1)
                STEP(2, 1)
                block++;
            }
            exits = block_exits[block]; /* east edge: east wraps to the row's west end */
            STEP(1, -12)
            STEP(4, 12)
            STEP(8, -1)
            STEP(2, -11)
            block++;
        }
    }
    /* give the goal block back its own exits */
    block_exits[goal_block] = (block_exits[goal_block] & 0xFE) + goal_north;
    block_exits[goal_block] = (block_exits[goal_block] & 0xFB) + goal_south;
    block_exits[goal_block] = (block_exits[goal_block] & 0xFD) + goal_east;
    block_exits[goal_block] = (block_exits[goal_block] & 0xF7) + goal_west;
    route_length = 0;
    block = goal_x + goal_y * 12;
    while (prev_blocks[block] != block) {
        reverse_route[route_length] = block;
        block = prev_blocks[block];
        route_length++;
    }
    if (route_length == 0) return 0;
    *route_xs = start_x;
    *route_ys = start_y;
    for (i = 0; i < route_length; i++) {
        route_xs[i + 1] = reverse_route[route_length - 1 - i] % 12;
        if (route_xs[i + 1] < 0) route_xs[i + 1] += 12;
        route_ys[i + 1] = reverse_route[route_length - 1 - i] / 12;
    }
    return route_length + 1;
}

/* Lists in edge_xs/edge_ys the passable squares (cost not 0xFF) on the edge of 5 x 5 block
   (block_x, block_y) that faces the next block, middle first; returns how many. */
int far Get_Block_Edge_Squares(int block_x, int block_y, int next_x, int next_y, int *edge_xs, int *edge_ys,
                  unsigned char far *square_costs)
{
    int left_x;
    int top_y;
    int count;
    int j;
    int i;

    left_x = block_x * 5;
    top_y = block_y * 5;
    count = 0;
    if (next_y == block_y) {
        if (next_x < block_x || (block_x == 0 && next_x == 11)) { /* west, or west across the wrap */
            for (i = 0; i < 5; i++) {
                if (*(square_costs + (edge_square_order[i] + top_y) * 60 + left_x) != 0xFF) {
                    edge_xs[count] = left_x;
                    edge_ys[count] = top_y + edge_square_order[i];
                    count++;
                }
            }
        } else { /* east */
            for (i = 0; i < 5; i++) {
                if (*(square_costs + (edge_square_order[i] + top_y) * 60 + left_x + 4) != 0xFF) {
                    edge_xs[count] = left_x + 4;
                    edge_ys[count] = edge_square_order[i] + top_y;
                    count++;
                }
            }
        }
    } else if (next_y > block_y) { /* south */
        for (j = 0; j < 5; j++) {
            if (*(square_costs + (top_y + 4) * 60 + edge_square_order[j] + left_x) != 0xFF) {
                edge_xs[count] = edge_square_order[j] + left_x;
                edge_ys[count] = top_y + 4;
                count++;
            }
        }
    } else { /* north */
        for (j = 0; j < 5; j++) {
            if (*(square_costs + top_y * 60 + edge_square_order[j] + left_x) != 0xFF) {
                edge_xs[count] = edge_square_order[j] + left_x;
                edge_ys[count] = top_y;
                count++;
            }
        }
    }
    return count;
}

