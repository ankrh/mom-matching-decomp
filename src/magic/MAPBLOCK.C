/*
 * The block-exit map: which ways each 5 x 5 block of a plane can be left, for path finding over long
 * distances.
 */
#include "GLOBALS.H"
int tilexxx_emm_handle;
int figurex_emm_handle;
char unused_M9488[2];

/* Builds a plane's 12 x 8 block-exit map of 5 x 5 blocks, of the kind Find_Block_Route searches, from
   its 60 x 40 square_costs (0xFF impassable): a block's edge is open (BLOCK_EDGE_*) where a passable
   square of it touches a passable square of its neighbor, and its exit too (BLOCK_EXIT_*) where a path
   also leads across the block into the neighbor; west and east wrap round the map. */
void far Build_Block_Exits(unsigned char far *square_costs, unsigned char far *block_exits)
{
    int block_y;
    int block_x;
    int left_x;
    int col;
    int row;
    int edge_y;
    int edge_x;
    int start_x;
    int start_y;
    int window_row;
    int path_found;
    int neighbor_x;
    int goal_x;
    int goal_y;
    unsigned char exits;
    /* the block's columns, one row beyond each edge */
    unsigned char north_south_costs[PATH_BLOCK_SIZE + 2][PATH_BLOCK_SIZE];
    /* the block's rows, one column beyond each edge */
    unsigned char west_east_costs[PATH_BLOCK_SIZE][PATH_BLOCK_SIZE + 2];
    char path_xs[16];
    char path_ys[16];
    register int top_y;
    register int window_col;

    for (top_y = 0, block_y = 0; block_y < PATH_BLOCKS_HIGH; top_y += PATH_BLOCK_SIZE, block_y++) {
        for (left_x = 0, block_x = 0; block_x < PATH_BLOCKS_WIDE; left_x += PATH_BLOCK_SIZE, block_x++) {
            exits = 0;
            /* north */
            if (block_y != 0) {
                if (*(square_costs + top_y * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                    (*(square_costs + (top_y - 1) * MAP_WIDTH + left_x) != COST_IMPASSABLE ||
                     *(square_costs + (top_y - 1) * MAP_WIDTH + left_x + 1) != COST_IMPASSABLE))
                    exits = exits | BLOCK_EXIT_NORTH;
                for (edge_x = left_x + 1; edge_x < left_x + 4 && (exits & BLOCK_EXIT_NORTH) == 0; edge_x++) {
                    if (*(square_costs + top_y * MAP_WIDTH + edge_x) != COST_IMPASSABLE &&
                        (*(square_costs + (top_y - 1) * MAP_WIDTH + edge_x - 1) != COST_IMPASSABLE ||
                         *(square_costs + (top_y - 1) * MAP_WIDTH + edge_x) != COST_IMPASSABLE ||
                         *(square_costs + (top_y - 1) * MAP_WIDTH + edge_x + 1) != COST_IMPASSABLE))
                        exits = exits | BLOCK_EXIT_NORTH;
                }
                if (*(square_costs + top_y * MAP_WIDTH + left_x + 4) != COST_IMPASSABLE &&
                    (exits & BLOCK_EXIT_NORTH) == 0 &&
                    (*(square_costs + (top_y - 1) * MAP_WIDTH + left_x + 4) != COST_IMPASSABLE ||
                     *(square_costs + (top_y - 1) * MAP_WIDTH + left_x + 3) != COST_IMPASSABLE))
                    exits = exits | BLOCK_EXIT_NORTH;
                if (exits & BLOCK_EXIT_NORTH) exits = exits | BLOCK_EDGE_NORTH;
                path_found = 0;
                for (window_row = 0; window_row < PATH_BLOCK_SIZE + 2; window_row++)
                    for (window_col = 0; window_col < PATH_BLOCK_SIZE; window_col++)
                        north_south_costs[window_row][window_col] =
                            *(square_costs + (top_y + window_row - 1) * MAP_WIDTH + left_x + window_col);
                if (block_y == PATH_BLOCKS_HIGH - 1)
                    for (window_col = 0; window_col < PATH_BLOCK_SIZE; window_col++)
                        north_south_costs[6][window_col] = COST_IMPASSABLE;
                for (start_x = 0; start_x < PATH_BLOCK_SIZE && path_found == 0; start_x++)
                    for (goal_x = 0; goal_x < PATH_BLOCK_SIZE && path_found == 0; goal_x++)
                        path_found += Find_Cheapest_Grid_Path(start_x, 4, goal_x, 0, PATH_BLOCK_SIZE,
                            PATH_BLOCK_SIZE + 2, north_south_costs[0], path_xs, path_ys);
                if (path_found == 0) exits = exits & ~BLOCK_EXIT_NORTH;
            }
            /* south */
            if (block_y != PATH_BLOCKS_HIGH - 1) {
                if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                    (*(square_costs + (top_y + PATH_BLOCK_SIZE) * MAP_WIDTH + left_x) != COST_IMPASSABLE ||
                     *(square_costs + (top_y + PATH_BLOCK_SIZE) * MAP_WIDTH + left_x + 1) != COST_IMPASSABLE))
                    exits = exits | BLOCK_EXIT_SOUTH;
                for (edge_x = left_x + 1; edge_x < left_x + 4 && (exits & BLOCK_EXIT_SOUTH) == 0; edge_x++) {
                    if (*(square_costs + (top_y + 4) * MAP_WIDTH + edge_x) != COST_IMPASSABLE &&
                        (*(square_costs + (top_y + PATH_BLOCK_SIZE) * MAP_WIDTH + edge_x - 1) != COST_IMPASSABLE ||
                         *(square_costs + (top_y + PATH_BLOCK_SIZE) * MAP_WIDTH + edge_x) != COST_IMPASSABLE ||
                         *(square_costs + (top_y + PATH_BLOCK_SIZE) * MAP_WIDTH + edge_x + 1) != COST_IMPASSABLE))
                        exits = exits | BLOCK_EXIT_SOUTH;
                }
                if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x + 4) != COST_IMPASSABLE &&
                    (exits & BLOCK_EXIT_SOUTH) == 0 &&
                    (*(square_costs + (top_y + PATH_BLOCK_SIZE) * MAP_WIDTH + left_x + 4) != COST_IMPASSABLE ||
                     *(square_costs + (top_y + PATH_BLOCK_SIZE) * MAP_WIDTH + left_x + 3) != COST_IMPASSABLE))
                    exits = exits | BLOCK_EXIT_SOUTH;
                if (exits & BLOCK_EXIT_SOUTH) exits = exits | BLOCK_EDGE_SOUTH;
                path_found = 0;
                for (window_row = 0; window_row < PATH_BLOCK_SIZE + 2; window_row++)
                    for (window_col = 0; window_col < PATH_BLOCK_SIZE; window_col++)
                        north_south_costs[window_row][window_col] =
                            *(square_costs + (top_y + window_row - 1) * MAP_WIDTH + left_x + window_col);
                if (block_y == 0)
                    for (window_col = 0; window_col < PATH_BLOCK_SIZE; window_col++)
                        north_south_costs[0][window_col] = COST_IMPASSABLE;
                for (start_x = 0; start_x < PATH_BLOCK_SIZE && path_found == 0; start_x++)
                    for (goal_x = 0; goal_x < PATH_BLOCK_SIZE && path_found == 0; goal_x++)
                        path_found += Find_Cheapest_Grid_Path(start_x, 2, goal_x, 6, PATH_BLOCK_SIZE,
                            PATH_BLOCK_SIZE + 2, north_south_costs[0], path_xs, path_ys);
                if (path_found == 0) exits = exits & ~BLOCK_EXIT_SOUTH;
            }
            /* west, wrapping to the east edge of the map */
            neighbor_x = left_x - 1;
            if (neighbor_x < 0) neighbor_x += MAP_WIDTH;
            if (*(square_costs + top_y * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                (*(square_costs + top_y * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                 *(square_costs + (top_y + 1) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE))
                exits = exits | BLOCK_EXIT_WEST;
            for (edge_y = top_y + 1; edge_y < top_y + 4 && (exits & BLOCK_EXIT_WEST) == 0; edge_y++) {
                if (*(square_costs + edge_y * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                    (*(square_costs + (edge_y - 1) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                     *(square_costs + edge_y * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                     *(square_costs + (edge_y + 1) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE))
                    exits = exits | BLOCK_EXIT_WEST;
            }
            if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                (exits & BLOCK_EXIT_WEST) == 0 &&
                (*(square_costs + (top_y + 4) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                 *(square_costs + (top_y + 3) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE))
                exits = exits | BLOCK_EXIT_WEST;
            if (exits & BLOCK_EXIT_WEST) exits = exits | BLOCK_EDGE_WEST;
            path_found = 0;
            for (window_row = 0; window_row < PATH_BLOCK_SIZE; window_row++)
                for (window_col = 0; window_col < PATH_BLOCK_SIZE + 2; window_col++)
                    west_east_costs[window_row][window_col] =
                        *(square_costs + (top_y + window_row) * MAP_WIDTH + left_x + window_col - 1);
            if (block_x == 0)
                for (window_row = 0; window_row < PATH_BLOCK_SIZE; window_row++)
                    west_east_costs[window_row][0] = *(square_costs + (top_y + window_row) * MAP_WIDTH + left_x + 59);
            for (start_y = 0; start_y < PATH_BLOCK_SIZE && path_found == 0; start_y++)
                for (goal_y = 0; goal_y < PATH_BLOCK_SIZE && path_found == 0; goal_y++)
                    path_found += Find_Cheapest_Grid_Path(4, start_y, 0, goal_y, PATH_BLOCK_SIZE + 2,
                        PATH_BLOCK_SIZE, west_east_costs[0], path_xs, path_ys);
            if (path_found == 0) exits = exits & ~BLOCK_EXIT_WEST;
            /* east, wrapping to the west edge of the map */
            /* LATENT BUG: a block with a way across into the block east of it would get no east exit
               unless its two westmost columns of squares touch, and its east edge would be marked open or
               shut by those two columns, not by its east edge. The east test is the west one with only
               - 1 made + 1: neighbor_x is left_x + 1, so it compares column left_x with left_x + 1, not
               left_x + 4 with left_x + 5, and sets BLOCK_EXIT_EAST and BLOCK_EDGE_EAST from that. Only
               Find_Block_Route reads the block-exit maps, and only Unused_Find_Map_Path, which nothing
               calls, calls it. */
            neighbor_x = left_x + 1;
            if (neighbor_x >= MAP_WIDTH) neighbor_x -= MAP_WIDTH;
            if (*(square_costs + top_y * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                (*(square_costs + top_y * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                 *(square_costs + (top_y + 1) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE))
                exits = exits | BLOCK_EXIT_EAST;
            for (edge_y = top_y + 1; edge_y < top_y + 4 && (exits & BLOCK_EXIT_EAST) == 0; edge_y++) {
                if (*(square_costs + edge_y * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                    (*(square_costs + (edge_y - 1) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                     *(square_costs + edge_y * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                     *(square_costs + (edge_y + 1) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE))
                    exits = exits | BLOCK_EXIT_EAST;
            }
            if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x) != COST_IMPASSABLE &&
                (exits & BLOCK_EXIT_EAST) == 0 &&
                (*(square_costs + (top_y + 4) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE ||
                 *(square_costs + (top_y + 3) * MAP_WIDTH + neighbor_x) != COST_IMPASSABLE))
                exits = exits | BLOCK_EXIT_EAST;
            if (exits & BLOCK_EXIT_EAST) exits = exits | BLOCK_EDGE_EAST;
            path_found = 0;
            for (window_row = 0; window_row < PATH_BLOCK_SIZE; window_row++)
                for (window_col = 0; window_col < PATH_BLOCK_SIZE + 2; window_col++)
                    west_east_costs[window_row][window_col] =
                        *(square_costs + (top_y + window_row) * MAP_WIDTH + left_x + window_col - 1);
            if (block_x == PATH_BLOCKS_WIDE - 1)
                for (window_row = 0; window_row < PATH_BLOCK_SIZE; window_row++)
                    west_east_costs[window_row][6] = square_costs[(top_y + window_row) * MAP_WIDTH];
            for (start_y = 0; start_y < PATH_BLOCK_SIZE && path_found == 0; start_y++)
                for (goal_y = 0; goal_y < PATH_BLOCK_SIZE && path_found == 0; goal_y++)
                    path_found += Find_Cheapest_Grid_Path(2, start_y, 6, goal_y, PATH_BLOCK_SIZE + 2,
                        PATH_BLOCK_SIZE, west_east_costs[0], path_xs, path_ys);
            if (path_found == 0) exits = exits & ~BLOCK_EXIT_EAST;
            *(block_exits + block_y * PATH_BLOCKS_WIDE + block_x) = exits;
        }
    }
    /* open each exit from the neighboring block's side too */
    for (row = 0; row < PATH_BLOCKS_HIGH; row++) {
        for (col = 0; col < PATH_BLOCKS_WIDE; col++) {
            if ((*(block_exits + row * PATH_BLOCKS_WIDE + col) & BLOCK_EXIT_NORTH) && row != 0)
                *(block_exits + (row - 1) * PATH_BLOCKS_WIDE + col) =
                    *(block_exits + (row - 1) * PATH_BLOCKS_WIDE + col) | BLOCK_EXIT_SOUTH;
            if ((*(block_exits + row * PATH_BLOCKS_WIDE + col) & BLOCK_EXIT_SOUTH) && row < PATH_BLOCKS_HIGH - 1)
                *(block_exits + (row + 1) * PATH_BLOCKS_WIDE + col) =
                    *(block_exits + (row + 1) * PATH_BLOCKS_WIDE + col) | BLOCK_EXIT_NORTH;
            if ((*(block_exits + row * PATH_BLOCKS_WIDE + col) & BLOCK_EXIT_WEST) && col != 0)
                *(block_exits + row * PATH_BLOCKS_WIDE + col - 1) =
                    *(block_exits + row * PATH_BLOCKS_WIDE + col - 1) | BLOCK_EXIT_EAST;
            /* LATENT BUG: an east exit of a row's last block would open a west exit in the next row's
               first block, and from the last row's last block would set a bit in the byte after the map.
               The test is row < 11, which always holds (row runs to 7), not col < 11. Only
               Find_Block_Route reads the block-exit maps, and only Unused_Find_Map_Path, which nothing
               calls, calls it. */
            if ((*(block_exits + row * PATH_BLOCKS_WIDE + col) & BLOCK_EXIT_EAST) && row < PATH_BLOCKS_WIDE - 1)
                *(block_exits + row * PATH_BLOCKS_WIDE + col + 1) =
                    *(block_exits + row * PATH_BLOCKS_WIDE + col + 1) | BLOCK_EXIT_WEST;
        }
    }
}
