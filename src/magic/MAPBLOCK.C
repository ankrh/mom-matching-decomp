#include "GLOBALS.H"
int tilexxx_emm_handle;
int figurex_emm_handle;
char unused_M9488[2];
/* Builds a plane's 12 x 8 block-exit map of 5 x 5 blocks, of the kind Find_Block_Route searches, from
   its 60 x 40 square_costs (0xFF impassable): a block's edge is open (BLOCK_EDGE_*) where a passable
   square of it touches a passable square of its neighbour, and its exit too (BLOCK_EXIT_*) where a path
   also leads across the block into the neighbour; west and east wrap round the map. */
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
    int neighbour_x;
    int goal_x;
    int goal_y;
    unsigned char exits;
    unsigned char north_south_costs[7][5]; /* the block's columns, one row beyond each edge */
    unsigned char west_east_costs[5][7]; /* the block's rows, one column beyond each edge */
    char path_xs[16];
    char path_ys[16];
    register int top_y;
    register int window_col;

    /* exits = exits | bit and *(square_costs + offset) written out in full: |= and subscripts
       compile differently */
    for (top_y = 0, block_y = 0; block_y < 8; top_y += 5, block_y++) {
        for (left_x = 0, block_x = 0; block_x < 12; left_x += 5, block_x++) {
            exits = 0;
            /* north */
            if (block_y != 0) {
                if (*(square_costs + top_y * MAP_WIDTH + left_x) != 0xFF &&
                    (*(square_costs + (top_y - 1) * MAP_WIDTH + left_x) != 0xFF ||
                     *(square_costs + (top_y - 1) * MAP_WIDTH + left_x + 1) != 0xFF))
                    exits = exits |BLOCK_EXIT_NORTH;
                for (edge_x = left_x + 1; edge_x < left_x + 4 && (exits & BLOCK_EXIT_NORTH) == 0; edge_x++) {
                    if (*(square_costs + top_y * MAP_WIDTH + edge_x) != 0xFF &&
                        (*(square_costs + (top_y - 1) * MAP_WIDTH + edge_x - 1) != 0xFF ||
                         *(square_costs + (top_y - 1) * MAP_WIDTH + edge_x) != 0xFF ||
                         *(square_costs + (top_y - 1) * MAP_WIDTH + edge_x + 1) != 0xFF))
                        exits = exits |BLOCK_EXIT_NORTH;
                }
                if (*(square_costs + top_y * MAP_WIDTH + left_x + 4) != 0xFF && (exits & BLOCK_EXIT_NORTH) == 0 &&
                    (*(square_costs + (top_y - 1) * MAP_WIDTH + left_x + 4) != 0xFF ||
                     *(square_costs + (top_y - 1) * MAP_WIDTH + left_x + 3) != 0xFF))
                    exits = exits |BLOCK_EXIT_NORTH;
                if (exits & BLOCK_EXIT_NORTH) exits = exits |BLOCK_EDGE_NORTH;
                path_found = 0;
                for (window_row = 0; window_row < 7; window_row++)
                    for (window_col = 0; window_col < 5; window_col++)
                        north_south_costs[window_row][window_col] =
                            *(square_costs + (top_y + window_row - 1) * MAP_WIDTH + left_x + window_col);
                if (block_y == 7)
                    for (window_col = 0; window_col < 5; window_col++) north_south_costs[6][window_col] = 0xFF;
                for (start_x = 0; start_x < 5 && path_found == 0; start_x++)
                    for (goal_x = 0; goal_x < 5 && path_found == 0; goal_x++)
                        path_found += Find_Cheapest_Grid_Path(start_x, 4, goal_x, 0, 5, 7,
                            north_south_costs[0], path_xs, path_ys);
                if (path_found == 0) exits = exits & ~BLOCK_EXIT_NORTH;
            }
            /* south */
            if (block_y != 7) {
                if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x) != 0xFF &&
                    (*(square_costs + (top_y + 5) * MAP_WIDTH + left_x) != 0xFF ||
                     *(square_costs + (top_y + 5) * MAP_WIDTH + left_x + 1) != 0xFF))
                    exits = exits |BLOCK_EXIT_SOUTH;
                for (edge_x = left_x + 1; edge_x < left_x + 4 && (exits & BLOCK_EXIT_SOUTH) == 0; edge_x++) {
                    if (*(square_costs + (top_y + 4) * MAP_WIDTH + edge_x) != 0xFF &&
                        (*(square_costs + (top_y + 5) * MAP_WIDTH + edge_x - 1) != 0xFF ||
                         *(square_costs + (top_y + 5) * MAP_WIDTH + edge_x) != 0xFF ||
                         *(square_costs + (top_y + 5) * MAP_WIDTH + edge_x + 1) != 0xFF))
                        exits = exits |BLOCK_EXIT_SOUTH;
                }
                if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x + 4) != 0xFF && (exits & BLOCK_EXIT_SOUTH) == 0 &&
                    (*(square_costs + (top_y + 5) * MAP_WIDTH + left_x + 4) != 0xFF ||
                     *(square_costs + (top_y + 5) * MAP_WIDTH + left_x + 3) != 0xFF))
                    exits = exits |BLOCK_EXIT_SOUTH;
                if (exits & BLOCK_EXIT_SOUTH) exits = exits |BLOCK_EDGE_SOUTH;
                path_found = 0;
                for (window_row = 0; window_row < 7; window_row++)
                    for (window_col = 0; window_col < 5; window_col++)
                        north_south_costs[window_row][window_col] =
                            *(square_costs + (top_y + window_row - 1) * MAP_WIDTH + left_x + window_col);
                if (block_y == 0)
                    for (window_col = 0; window_col < 5; window_col++) north_south_costs[0][window_col] = 0xFF;
                for (start_x = 0; start_x < 5 && path_found == 0; start_x++)
                    for (goal_x = 0; goal_x < 5 && path_found == 0; goal_x++)
                        path_found += Find_Cheapest_Grid_Path(start_x, 2, goal_x, 6, 5, 7,
                            north_south_costs[0], path_xs, path_ys);
                if (path_found == 0) exits = exits & ~BLOCK_EXIT_SOUTH;
            }
            /* west, wrapping to the east edge of the map */
            neighbour_x = left_x - 1;
            if (neighbour_x < 0) neighbour_x += MAP_WIDTH;
            if (*(square_costs + top_y * MAP_WIDTH + left_x) != 0xFF &&
                (*(square_costs + top_y * MAP_WIDTH + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 1) * MAP_WIDTH + neighbour_x) != 0xFF))
                exits = exits |BLOCK_EXIT_WEST;
            for (edge_y = top_y + 1; edge_y < top_y + 4 && (exits & BLOCK_EXIT_WEST) == 0; edge_y++) {
                if (*(square_costs + edge_y * MAP_WIDTH + left_x) != 0xFF &&
                    (*(square_costs + (edge_y - 1) * MAP_WIDTH + neighbour_x) != 0xFF ||
                     *(square_costs + edge_y * MAP_WIDTH + neighbour_x) != 0xFF ||
                     *(square_costs + (edge_y + 1) * MAP_WIDTH + neighbour_x) != 0xFF))
                    exits = exits |BLOCK_EXIT_WEST;
            }
            if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x) != 0xFF && (exits & BLOCK_EXIT_WEST) == 0 &&
                (*(square_costs + (top_y + 4) * MAP_WIDTH + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 3) * MAP_WIDTH + neighbour_x) != 0xFF))
                exits = exits |BLOCK_EXIT_WEST;
            if (exits & BLOCK_EXIT_WEST) exits = exits |BLOCK_EDGE_WEST;
            path_found = 0;
            for (window_row = 0; window_row < 5; window_row++)
                for (window_col = 0; window_col < 7; window_col++)
                    west_east_costs[window_row][window_col] =
                        *(square_costs + (top_y + window_row) * MAP_WIDTH + left_x + window_col - 1);
            if (block_x == 0)
                for (window_row = 0; window_row < 5; window_row++)
                    west_east_costs[window_row][0] = *(square_costs + (top_y + window_row) * MAP_WIDTH + left_x + 59);
            for (start_y = 0; start_y < 5 && path_found == 0; start_y++)
                for (goal_y = 0; goal_y < 5 && path_found == 0; goal_y++)
                    path_found += Find_Cheapest_Grid_Path(4, start_y, 0, goal_y, 7, 5, west_east_costs[0],
                        path_xs, path_ys);
            if (path_found == 0) exits = exits & ~BLOCK_EXIT_WEST;
            /* east, wrapping to the west edge of the map */
            /* LATENT BUG: a block with a way across into the block east of it would get no east exit
               unless its two westmost columns of squares touch, and its east edge would be marked open or
               shut by those two columns, not by its east edge. The east test is the west one with only
               - 1 made + 1: neighbour_x is left_x + 1, so it compares column left_x with left_x + 1, not
               left_x + 4 with left_x + 5, and sets BLOCK_EXIT_EAST and BLOCK_EDGE_EAST from that. Only
               Find_Block_Route reads the block-exit maps, and only Unused_Find_Map_Path, which nothing
               calls, calls it. */
            neighbour_x = left_x + 1;
            if (neighbour_x >= MAP_WIDTH) neighbour_x -= MAP_WIDTH;
            if (*(square_costs + top_y * MAP_WIDTH + left_x) != 0xFF &&
                (*(square_costs + top_y * MAP_WIDTH + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 1) * MAP_WIDTH + neighbour_x) != 0xFF))
                exits = exits |BLOCK_EXIT_EAST;
            for (edge_y = top_y + 1; edge_y < top_y + 4 && (exits & BLOCK_EXIT_EAST) == 0; edge_y++) {
                if (*(square_costs + edge_y * MAP_WIDTH + left_x) != 0xFF &&
                    (*(square_costs + (edge_y - 1) * MAP_WIDTH + neighbour_x) != 0xFF ||
                     *(square_costs + edge_y * MAP_WIDTH + neighbour_x) != 0xFF ||
                     *(square_costs + (edge_y + 1) * MAP_WIDTH + neighbour_x) != 0xFF))
                    exits = exits |BLOCK_EXIT_EAST;
            }
            if (*(square_costs + (top_y + 4) * MAP_WIDTH + left_x) != 0xFF && (exits & BLOCK_EXIT_EAST) == 0 &&
                (*(square_costs + (top_y + 4) * MAP_WIDTH + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 3) * MAP_WIDTH + neighbour_x) != 0xFF))
                exits = exits |BLOCK_EXIT_EAST;
            if (exits & BLOCK_EXIT_EAST) exits = exits |BLOCK_EDGE_EAST;
            path_found = 0;
            for (window_row = 0; window_row < 5; window_row++)
                for (window_col = 0; window_col < 7; window_col++)
                    west_east_costs[window_row][window_col] =
                        *(square_costs + (top_y + window_row) * MAP_WIDTH + left_x + window_col - 1);
            if (block_x == 11)
                for (window_row = 0; window_row < 5; window_row++)
                    west_east_costs[window_row][6] = *(square_costs + (top_y + window_row) * MAP_WIDTH);
            for (start_y = 0; start_y < 5 && path_found == 0; start_y++)
                for (goal_y = 0; goal_y < 5 && path_found == 0; goal_y++)
                    path_found += Find_Cheapest_Grid_Path(2, start_y, 6, goal_y, 7, 5, west_east_costs[0],
                        path_xs, path_ys);
            if (path_found == 0) exits = exits & ~BLOCK_EXIT_EAST;
            *(block_exits + block_y * 12 + block_x) = exits;
        }
    }
    /* open each exit from the neighbouring block's side too */
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 12; col++) {
            if ((*(block_exits + row * 12 + col) & BLOCK_EXIT_NORTH) && row != 0)
                *(block_exits + (row - 1) * 12 + col) = *(block_exits + (row - 1) * 12 + col) | BLOCK_EXIT_SOUTH;
            if ((*(block_exits + row * 12 + col) & BLOCK_EXIT_SOUTH) && row < 7)
                *(block_exits + (row + 1) * 12 + col) = *(block_exits + (row + 1) * 12 + col) | BLOCK_EXIT_NORTH;
            if ((*(block_exits + row * 12 + col) & BLOCK_EXIT_WEST) && col != 0)
                *(block_exits + row * 12 + col - 1) = *(block_exits + row * 12 + col - 1) | BLOCK_EXIT_EAST;
            /* LATENT BUG: an east exit of a row's last block would open a west exit in the next row's
               first block, and from the last row's last block would set a bit in the byte after the map.
               The test is row < 11, which always holds (row runs to 7), not col < 11. Only
               Find_Block_Route reads the block-exit maps, and only Unused_Find_Map_Path, which nothing
               calls, calls it. */
            if ((*(block_exits + row * 12 + col) & BLOCK_EXIT_EAST) && row < 11)
                *(block_exits + row * 12 + col + 1) = *(block_exits + row * 12 + col + 1) | BLOCK_EXIT_WEST;
        }
    }
}
