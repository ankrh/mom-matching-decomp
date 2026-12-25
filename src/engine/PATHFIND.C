/*
 * Path finding on the 60 x 40 map of squares: cheapest paths over a small grid of step costs
 * (0xFF impassable), relaxed until nothing changes; routes over the 12 x 8 grid of 5 x 5 blocks
 * through the exits each block opens; and long paths found block by block along such a route.
 * The map wraps east-west and ends at the north and south edges.
 */
#include "GLOBALS.H"
int reverse_path_cells[100]; /* the path's cells from the goal back toward the start */
/* per cell: cheapest cost from the start, 0xFF unreached */
unsigned char path_cell_costs[PATH_WINDOW_SIZE * PATH_WINDOW_SIZE + 1];
int path_prev_cells[PATH_WINDOW_SIZE * PATH_WINDOW_SIZE]; /* per cell: the cell it is reached from, itself if none */
int edge_square_order[PATH_BLOCK_SIZE] = {2, 1, 3, 0, 4}; /* squares along a 5-square block edge, middle first */
/* relaxes cell against its count neighbors at the offsets, then moves to the next cell: entering
   a cell costs its own step cost */
#define RELAX(offsets, count) \
    step_cost = step_costs[cell]; \
    if (step_cost != COST_IMPASSABLE) { \
        old_from = path_prev_cells[cell]; \
        for (k = 0; k < count; k++) { \
            neighbor = cell + offsets[k]; \
            neighbor_cost = path_cell_costs[neighbor]; \
            if (neighbor_cost != COST_IMPASSABLE) { \
                new_cost = neighbor_cost + step_cost; \
                if (path_cell_costs[cell] > new_cost) { \
                    path_prev_cells[cell] = neighbor; \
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
    int neighbor;
    int old_from;
    int row;
    int col;
    int inner_cols;
    int neighbor_cost;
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
    int cell;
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
    if (step_costs[goal_y * width + goal_x] == COST_IMPASSABLE) return 0;
    if (step_costs[start_y * width + start_x] == COST_IMPASSABLE) return 0;
    num_cells = width * height;
    for (i = 0; i < num_cells; i++) path_prev_cells[i] = i;
    for (i = 0; i < num_cells; i++) path_cell_costs[i] = COST_IMPASSABLE;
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
    /* LATENT BUG: a path of more than 100 squares would overrun the list it is traced back into.
       reverse_path_cells holds 100 cells, but a path winding through the 225 cells of
       Find_Local_Map_Path's 15 x 15 window can be longer, running on into path_cell_costs (done with
       by then); only Find_Local_Map_Path, called only by Unused_Find_Map_Path, which nothing calls,
       asks for so big a grid (Build_Block_Exits' grids have 35 cells) */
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

/* Finds a path between map squares on the 60 x 40 square_costs (0xFF impassable), block by block
   along a route of 5 x 5 blocks (a straight line if straight_route is 1, else through block_exits),
   writing each step's square and cost; stops once moves + 6 are spent, returns the steps or 0. */
int far Unused_Find_Map_Path(int start_x, int start_y, int goal_x, int goal_y, unsigned char far *square_costs,
                  unsigned char far *block_exits, char *path_xs, char *path_ys, char *path_costs,
                  int moves, int straight_route)
{
    int route_length;
    int start_block_x;
    int start_block_y;
    int goal_block_x;
    int goal_block_y;
    int square_x;
    int square_y;
    int path_length;
    int leg_length;
    int i;
    int edge_xs[PATH_BLOCK_SIZE];
    int edge_ys[PATH_BLOCK_SIZE];
    int num_edge_squares;
    /* LATENT BUG: a route of more than 36 blocks would overrun route_xs and route_ys, overwriting the
       stack. Find_Block_Route can return a route through all 96 blocks of the 12 x 8 grid; nothing
       calls Unused_Find_Map_Path */
    unsigned char route_xs[36];
    unsigned char route_ys[36];
    int j;

    moves += 6;
    if (*(square_costs + goal_y * MAP_WIDTH + goal_x) == COST_IMPASSABLE) return 0;
    start_block_x = start_x / PATH_BLOCK_SIZE;
    start_block_y = start_y / PATH_BLOCK_SIZE;
    goal_block_x = goal_x / PATH_BLOCK_SIZE;
    goal_block_y = goal_y / PATH_BLOCK_SIZE;
    if (start_block_x == goal_block_x && start_block_y == goal_block_y) {
        leg_length = Find_Local_Map_Path(start_x, start_y, goal_x, goal_y, path_xs, path_ys, square_costs);
        if (leg_length != 0) {
            for (j = 0; j < leg_length; j++) {
                path_costs[j] = *(square_costs + path_ys[j] * MAP_WIDTH + path_xs[j]);
                moves -= path_costs[j];
            }
            return leg_length;
        }
    }
    if (straight_route == 1)
        route_length = Get_Wrapped_Line_Path(start_block_x, start_block_y, goal_block_x, goal_block_y,
                                             route_xs, route_ys, PATH_BLOCKS_WIDE);
    else
        route_length = Find_Block_Route(start_block_x, start_block_y, goal_block_x, goal_block_y,
                                        route_xs, route_ys, block_exits);
    if (route_length == 0) return 0;
    square_x = start_x;
    square_y = start_y;
    path_length = 0;
    for (i = 0; moves > 0 && i <= route_length && (square_x != goal_x || square_y != goal_y); i++) {
        /* each leg heads for the edge of the next block facing the one after it, the last for the goal */
        if (route_length - 2 <= i) {
            edge_xs[0] = goal_x;
            edge_ys[0] = goal_y;
            num_edge_squares = 1;
        } else {
            num_edge_squares = Get_Block_Edge_Squares(route_xs[i + 1], route_ys[i + 1], route_xs[i + 2],
                                                      route_ys[i + 2], edge_xs, edge_ys, square_costs);
        }
        if (num_edge_squares == 0) return 0;
        leg_length = 0;
        for (j = 0; j < num_edge_squares && leg_length == 0; j++)
            leg_length = Find_Local_Map_Path(square_x, square_y, edge_xs[j], edge_ys[j],
                                             path_xs + path_length, path_ys + path_length, square_costs);
        if (leg_length == 0) return 0;
        for (j = 0; j < leg_length; j++) {
            path_costs[path_length + j] = *(square_costs + path_ys[path_length + j] * MAP_WIDTH +
                path_xs[path_length + j]);
            moves -= path_costs[path_length + j];
        }
        if (route_length - 2 <= i) {
            square_x = path_xs[path_length + leg_length - 1];
            square_y = path_ys[path_length + leg_length - 1];
            path_length += leg_length;
        } else {
            /* keep the leg only as far as the first square inside the next block */
            square_x = path_xs[path_length];
            square_y = path_ys[path_length];
            path_length++;
            for (j = 0; j < leg_length && (route_xs[i + 1] != square_x / PATH_BLOCK_SIZE ||
                route_ys[i + 1] != square_y / PATH_BLOCK_SIZE); j++) {
                square_x = path_xs[path_length];
                square_y = path_ys[path_length];
                path_length++;
            }
        }
    }
    return path_length;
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
    unsigned char window_costs[PATH_WINDOW_SIZE * PATH_WINDOW_SIZE];
    register int col;
    int row;

    block_x = start_x / PATH_BLOCK_SIZE;
    block_y = start_y / PATH_BLOCK_SIZE;
    window_x = (block_x - 1) * PATH_BLOCK_SIZE;
    window_y = (block_y - 1) * PATH_BLOCK_SIZE;
    local_start_x = start_x - window_x;
    local_start_y = start_y - window_y;
    local_goal_x = goal_x - window_x;
    local_goal_y = goal_y - window_y;
    /* the map wraps east-west */
    if (local_start_x > PATH_WINDOW_SIZE) local_start_x = start_x - MAP_WIDTH - window_x;
    if (local_goal_x > PATH_WINDOW_SIZE) local_goal_x = goal_x - MAP_WIDTH - window_x;
    if (local_start_x < 0) local_start_x = start_x + MAP_WIDTH - window_x;
    if (local_goal_x < 0) local_goal_x = goal_x + MAP_WIDTH - window_x;
    window_size = PATH_WINDOW_SIZE;
    for (row = 0; row < window_size; row++) {
        for (col = 0; col < window_size; col++) {
            window_costs[row * PATH_WINDOW_SIZE + col] =
                *(square_costs + (row + window_y) * MAP_WIDTH + col + window_x);
        }
    }
    if (block_x == 0) { /* the west column of blocks comes from the east edge of the map */
        for (row = 0; row < window_size; row++) {
            for (col = 0; col < PATH_BLOCK_SIZE; col++) {
                window_costs[row * PATH_WINDOW_SIZE + col] = *(square_costs + (row + window_y) * MAP_WIDTH + col
                    + (MAP_WIDTH - PATH_BLOCK_SIZE));
            }
        }
    }
    if (block_x == PATH_BLOCKS_WIDE - 1) { /* the east column of blocks comes from the west edge of the map */
        for (row = 0; row < window_size; row++) {
            for (col = 0; col < PATH_BLOCK_SIZE; col++) {
                window_costs[row * PATH_WINDOW_SIZE + col + PATH_BLOCK_SIZE * 2] =
                    *(square_costs + (row + window_y) * MAP_WIDTH + col);
            }
        }
    }
    if (block_y == 0) { /* nothing beyond the north edge */
        for (row = 0; row < PATH_BLOCK_SIZE; row++) {
            for (col = 0; col < window_size; col++) {
                window_costs[row * PATH_WINDOW_SIZE + col] = COST_IMPASSABLE;
            }
        }
    }
    if (block_y == PATH_BLOCKS_HIGH - 1) { /* nothing beyond the south edge */
        for (row = 0; row < PATH_BLOCK_SIZE; row++) {
            for (col = 0; col < window_size; col++) {
                window_costs[(row + PATH_BLOCK_SIZE * 2) * PATH_WINDOW_SIZE + col] = COST_IMPASSABLE;
            }
        }
    }
    path_length =
        Find_Cheapest_Grid_Path(local_start_x, local_start_y, local_goal_x, local_goal_y, window_size, window_size,
            window_costs, path_xs, path_ys);
    for (i = 0; i < path_length; i++) {
        path_xs[i] += window_x;
        if (path_xs[i] < 0) path_xs[i] += MAP_WIDTH;
        if (path_xs[i] >= MAP_WIDTH) path_xs[i] -= MAP_WIDTH;
        path_ys[i] += window_y;
        if (path_ys[i] < 0) path_ys[i] += MAP_HEIGHT;
        if (path_ys[i] >= MAP_HEIGHT) path_ys[i] -= MAP_HEIGHT;
    }
    return path_length;
}

/* takes the way in from the neighbor block at block + offset if the exit bit is set and it is
   cheaper: each block entered costs 1 */
#define STEP(bit, offset) \
    if (exits & bit) { \
        neighbor = block + offset; \
        new_cost = block_costs[neighbor] + 1; \
        if (block_costs[block] > new_cost) { \
            old_from = prev_blocks[block]; \
            prev_blocks[block] = neighbor; \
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
    int neighbor;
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
    for (i = 0; i < NUM_PATH_BLOCKS; i++) prev_blocks[i] = i;
    for (i = 0; i < NUM_PATH_BLOCKS; i++) block_costs[i] = COST_IMPASSABLE;
    block_costs[start_x + start_y * PATH_BLOCKS_WIDE] = 0;
    goal_block = goal_y * PATH_BLOCKS_WIDE + goal_x;
    goal_exits = block_exits[goal_block];
    /* for the search, open the goal block's exits wherever its edge is open at all: a path only
       has to enter it, not cross it */
    goal_north = goal_exits & BLOCK_EXIT_NORTH;
    goal_south = goal_exits & BLOCK_EXIT_SOUTH;
    goal_east = goal_exits & BLOCK_EXIT_EAST;
    goal_west = goal_exits & BLOCK_EXIT_WEST;
    if (goal_exits & BLOCK_EDGE_NORTH) goal_exits = goal_exits | BLOCK_EXIT_NORTH;
    if (goal_exits & BLOCK_EDGE_SOUTH) goal_exits = goal_exits | BLOCK_EXIT_SOUTH;
    if (goal_exits & BLOCK_EDGE_WEST) goal_exits = goal_exits | BLOCK_EXIT_WEST;
    if (goal_exits & BLOCK_EDGE_EAST) goal_exits = goal_exits | BLOCK_EXIT_EAST;
    block_exits[goal_block] = goal_exits;
    /* sweep the grid row by row until a sweep changes no block's way in */
    changed = 1;
    while (changed == 1) {
        changed = 0;
        inner_cols = PATH_BLOCKS_WIDE - 2;
        num_rows = PATH_BLOCKS_HIGH;
        block = 0;
        for (row = 0; row < num_rows; row++) {
            exits = block_exits[block]; /* west edge: west wraps to the row's east end */
            STEP(BLOCK_EXIT_NORTH, -PATH_BLOCKS_WIDE)
            STEP(BLOCK_EXIT_SOUTH, PATH_BLOCKS_WIDE)
            STEP(BLOCK_EXIT_WEST, PATH_BLOCKS_WIDE - 1)
            STEP(BLOCK_EXIT_EAST, 1)
            block++;
            for (col = 0; col < inner_cols; col++) {
                exits = block_exits[block];
                STEP(BLOCK_EXIT_NORTH, -PATH_BLOCKS_WIDE)
                STEP(BLOCK_EXIT_SOUTH, PATH_BLOCKS_WIDE)
                STEP(BLOCK_EXIT_WEST, -1)
                STEP(BLOCK_EXIT_EAST, 1)
                block++;
            }
            exits = block_exits[block]; /* east edge: east wraps to the row's west end */
            STEP(BLOCK_EXIT_NORTH, -PATH_BLOCKS_WIDE)
            STEP(BLOCK_EXIT_SOUTH, PATH_BLOCKS_WIDE)
            STEP(BLOCK_EXIT_WEST, -1)
            STEP(BLOCK_EXIT_EAST, -(PATH_BLOCKS_WIDE - 1))
            block++;
        }
    }
    /* give the goal block back its own exits */
    block_exits[goal_block] = (block_exits[goal_block] & ~BLOCK_EXIT_NORTH) + goal_north;
    block_exits[goal_block] = (block_exits[goal_block] & ~BLOCK_EXIT_SOUTH) + goal_south;
    block_exits[goal_block] = (block_exits[goal_block] & ~BLOCK_EXIT_EAST) + goal_east;
    block_exits[goal_block] = (block_exits[goal_block] & ~BLOCK_EXIT_WEST) + goal_west;
    route_length = 0;
    block = goal_x + goal_y * PATH_BLOCKS_WIDE;
    while (prev_blocks[block] != block) {
        reverse_route[route_length] = block;
        block = prev_blocks[block];
        route_length++;
    }
    if (route_length == 0) return 0;
    *route_xs = start_x;
    *route_ys = start_y;
    for (i = 0; i < route_length; i++) {
        route_xs[i + 1] = reverse_route[route_length - 1 - i] % PATH_BLOCKS_WIDE;
        if (route_xs[i + 1] < 0) route_xs[i + 1] += PATH_BLOCKS_WIDE;
        route_ys[i + 1] = reverse_route[route_length - 1 - i] / PATH_BLOCKS_WIDE;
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

    left_x = block_x * PATH_BLOCK_SIZE;
    top_y = block_y * PATH_BLOCK_SIZE;
    count = 0;
    if (next_y == block_y) {
        /* LATENT BUG: a path leaving a block at the map's east edge east across the wrap would head
           for the block's west edge, away from the next block, and find no path if no square there
           can be reached. next_x < block_x also holds for that step (block_x 11, next_x 0), so it
           takes the west branch; only Unused_Find_Map_Path asks, and nothing calls it */
        if (next_x < block_x || (block_x == 0 && next_x == PATH_BLOCKS_WIDE - 1)) { /* west, or west across the wrap */
            for (i = 0; i < PATH_BLOCK_SIZE; i++) {
                if (*(square_costs + (edge_square_order[i] + top_y) * MAP_WIDTH + left_x) != COST_IMPASSABLE) {
                    edge_xs[count] = left_x;
                    edge_ys[count] = top_y + edge_square_order[i];
                    count++;
                }
            }
        } else { /* east */
            for (i = 0; i < PATH_BLOCK_SIZE; i++) {
                if (*(square_costs + (edge_square_order[i] + top_y) * MAP_WIDTH
                    + left_x + (PATH_BLOCK_SIZE - 1)) != COST_IMPASSABLE) {
                    edge_xs[count] = left_x + (PATH_BLOCK_SIZE - 1);
                    edge_ys[count] = edge_square_order[i] + top_y;
                    count++;
                }
            }
        }
    } else if (next_y > block_y) { /* south */
        for (j = 0; j < PATH_BLOCK_SIZE; j++) {
            if (*(square_costs + (top_y + (PATH_BLOCK_SIZE - 1)) * MAP_WIDTH + edge_square_order[j]
                + left_x) != COST_IMPASSABLE) {
                edge_xs[count] = edge_square_order[j] + left_x;
                edge_ys[count] = top_y + (PATH_BLOCK_SIZE - 1);
                count++;
            }
        }
    } else { /* north */
        for (j = 0; j < PATH_BLOCK_SIZE; j++) {
            if (*(square_costs + top_y * MAP_WIDTH + edge_square_order[j] + left_x) != COST_IMPASSABLE) {
                edge_xs[count] = edge_square_order[j] + left_x;
                edge_ys[count] = top_y;
                count++;
            }
        }
    }
    return count;
}
