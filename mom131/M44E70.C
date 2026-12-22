/*
 * Build_Block_Exits: builds the 12 x 8 grid of block exits from a plane's 60 x 40 square costs: for each 5 x 5 block sets bits 1/4/8/2 (north/south/west/east) where a passable square borders the next block and Find_Cheapest_Grid_Path finds a path across the edge (0x10/0x40/0x80/0x20 where the edge is open at all), then opens each set exit from the neighbour's side too.
 */
#include "MOM.H"
int tilexxx_emm_handle;
int figurex_emm_handle;
char g_M9488[2];
/* Builds the 12 x 8 block_exits that Find_Block_Route searches from the 60 x 40 square_costs (0xFF
   impassable): bits 1/4/8/2 open a block's exits north/south/west/east, 0x10/0x40/0x80/0x20 an open edge. */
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
                if (*(square_costs + top_y * 60 + left_x) != 0xFF &&
                    (*(square_costs + (top_y - 1) * 60 + left_x) != 0xFF ||
                     *(square_costs + (top_y - 1) * 60 + left_x + 1) != 0xFF))
                    exits = exits |1;
                for (edge_x = left_x + 1; edge_x < left_x + 4 && (exits & 1) == 0; edge_x++) {
                    if (*(square_costs + top_y * 60 + edge_x) != 0xFF &&
                        (*(square_costs + (top_y - 1) * 60 + edge_x - 1) != 0xFF ||
                         *(square_costs + (top_y - 1) * 60 + edge_x) != 0xFF ||
                         *(square_costs + (top_y - 1) * 60 + edge_x + 1) != 0xFF))
                        exits = exits |1;
                }
                if (*(square_costs + top_y * 60 + left_x + 4) != 0xFF && (exits & 1) == 0 &&
                    (*(square_costs + (top_y - 1) * 60 + left_x + 4) != 0xFF ||
                     *(square_costs + (top_y - 1) * 60 + left_x + 3) != 0xFF))
                    exits = exits |1;
                if (exits & 1) exits = exits |0x10;
                path_found = 0;
                for (window_row = 0; window_row < 7; window_row++)
                    for (window_col = 0; window_col < 5; window_col++)
                        north_south_costs[window_row][window_col] = *(square_costs + (top_y + window_row - 1) * 60 + left_x + window_col);
                if (block_y == 7)
                    for (window_col = 0; window_col < 5; window_col++) north_south_costs[6][window_col] = 0xFF;
                for (start_x = 0; start_x < 5 && path_found == 0; start_x++)
                    for (goal_x = 0; goal_x < 5 && path_found == 0; goal_x++)
                        path_found += Find_Cheapest_Grid_Path(start_x, 4, goal_x, 0, 5, 7, north_south_costs[0], path_xs, path_ys);
                if (path_found == 0) exits = exits & ~1;
            }
            /* south */
            if (block_y != 7) {
                if (*(square_costs + (top_y + 4) * 60 + left_x) != 0xFF &&
                    (*(square_costs + (top_y + 5) * 60 + left_x) != 0xFF ||
                     *(square_costs + (top_y + 5) * 60 + left_x + 1) != 0xFF))
                    exits = exits |4;
                for (edge_x = left_x + 1; edge_x < left_x + 4 && (exits & 4) == 0; edge_x++) {
                    if (*(square_costs + (top_y + 4) * 60 + edge_x) != 0xFF &&
                        (*(square_costs + (top_y + 5) * 60 + edge_x - 1) != 0xFF ||
                         *(square_costs + (top_y + 5) * 60 + edge_x) != 0xFF ||
                         *(square_costs + (top_y + 5) * 60 + edge_x + 1) != 0xFF))
                        exits = exits |4;
                }
                if (*(square_costs + (top_y + 4) * 60 + left_x + 4) != 0xFF && (exits & 4) == 0 &&
                    (*(square_costs + (top_y + 5) * 60 + left_x + 4) != 0xFF ||
                     *(square_costs + (top_y + 5) * 60 + left_x + 3) != 0xFF))
                    exits = exits |4;
                if (exits & 4) exits = exits |0x40;
                path_found = 0;
                for (window_row = 0; window_row < 7; window_row++)
                    for (window_col = 0; window_col < 5; window_col++)
                        north_south_costs[window_row][window_col] = *(square_costs + (top_y + window_row - 1) * 60 + left_x + window_col);
                if (block_y == 0)
                    for (window_col = 0; window_col < 5; window_col++) north_south_costs[0][window_col] = 0xFF;
                for (start_x = 0; start_x < 5 && path_found == 0; start_x++)
                    for (goal_x = 0; goal_x < 5 && path_found == 0; goal_x++)
                        path_found += Find_Cheapest_Grid_Path(start_x, 2, goal_x, 6, 5, 7, north_south_costs[0], path_xs, path_ys);
                if (path_found == 0) exits = exits & ~4;
            }
            /* west, wrapping to the east edge of the map */
            neighbour_x = left_x - 1;
            if (neighbour_x < 0) neighbour_x += 60;
            if (*(square_costs + top_y * 60 + left_x) != 0xFF &&
                (*(square_costs + top_y * 60 + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 1) * 60 + neighbour_x) != 0xFF))
                exits = exits |8;
            for (edge_y = top_y + 1; edge_y < top_y + 4 && (exits & 8) == 0; edge_y++) {
                if (*(square_costs + edge_y * 60 + left_x) != 0xFF &&
                    (*(square_costs + (edge_y - 1) * 60 + neighbour_x) != 0xFF ||
                     *(square_costs + edge_y * 60 + neighbour_x) != 0xFF ||
                     *(square_costs + (edge_y + 1) * 60 + neighbour_x) != 0xFF))
                    exits = exits |8;
            }
            if (*(square_costs + (top_y + 4) * 60 + left_x) != 0xFF && (exits & 8) == 0 &&
                (*(square_costs + (top_y + 4) * 60 + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 3) * 60 + neighbour_x) != 0xFF))
                exits = exits |8;
            if (exits & 8) exits = exits |0x80;
            path_found = 0;
            for (window_row = 0; window_row < 5; window_row++)
                for (window_col = 0; window_col < 7; window_col++)
                    west_east_costs[window_row][window_col] = *(square_costs + (top_y + window_row) * 60 + left_x + window_col - 1);
            if (block_x == 0)
                for (window_row = 0; window_row < 5; window_row++)
                    west_east_costs[window_row][0] = *(square_costs + (top_y + window_row) * 60 + left_x + 59);
            for (start_y = 0; start_y < 5 && path_found == 0; start_y++)
                for (goal_y = 0; goal_y < 5 && path_found == 0; goal_y++)
                    path_found += Find_Cheapest_Grid_Path(4, start_y, 0, goal_y, 7, 5, west_east_costs[0], path_xs, path_ys);
            if (path_found == 0) exits = exits & ~8;
            /* east, wrapping to the west edge of the map */
            neighbour_x = left_x + 1;
            if (neighbour_x >= 60) neighbour_x -= 60;
            if (*(square_costs + top_y * 60 + left_x) != 0xFF &&
                (*(square_costs + top_y * 60 + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 1) * 60 + neighbour_x) != 0xFF))
                exits = exits |2;
            for (edge_y = top_y + 1; edge_y < top_y + 4 && (exits & 2) == 0; edge_y++) {
                if (*(square_costs + edge_y * 60 + left_x) != 0xFF &&
                    (*(square_costs + (edge_y - 1) * 60 + neighbour_x) != 0xFF ||
                     *(square_costs + edge_y * 60 + neighbour_x) != 0xFF ||
                     *(square_costs + (edge_y + 1) * 60 + neighbour_x) != 0xFF))
                    exits = exits |2;
            }
            if (*(square_costs + (top_y + 4) * 60 + left_x) != 0xFF && (exits & 2) == 0 &&
                (*(square_costs + (top_y + 4) * 60 + neighbour_x) != 0xFF ||
                 *(square_costs + (top_y + 3) * 60 + neighbour_x) != 0xFF))
                exits = exits |2;
            if (exits & 2) exits = exits |0x20;
            path_found = 0;
            for (window_row = 0; window_row < 5; window_row++)
                for (window_col = 0; window_col < 7; window_col++)
                    west_east_costs[window_row][window_col] = *(square_costs + (top_y + window_row) * 60 + left_x + window_col - 1);
            if (block_x == 11)
                for (window_row = 0; window_row < 5; window_row++)
                    west_east_costs[window_row][6] = *(square_costs + (top_y + window_row) * 60);
            for (start_y = 0; start_y < 5 && path_found == 0; start_y++)
                for (goal_y = 0; goal_y < 5 && path_found == 0; goal_y++)
                    path_found += Find_Cheapest_Grid_Path(2, start_y, 6, goal_y, 7, 5, west_east_costs[0], path_xs, path_ys);
            if (path_found == 0) exits = exits & ~2;
            *(block_exits + block_y * 12 + block_x) = exits;
        }
    }
    /* open each exit from the neighbouring block's side too */
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 12; col++) {
            if ((*(block_exits + row * 12 + col) & 1) && row != 0)
                *(block_exits + (row - 1) * 12 + col) = *(block_exits + (row - 1) * 12 + col) | 4;
            if ((*(block_exits + row * 12 + col) & 4) && row < 7)
                *(block_exits + (row + 1) * 12 + col) = *(block_exits + (row + 1) * 12 + col) | 1;
            if ((*(block_exits + row * 12 + col) & 8) && col != 0)
                *(block_exits + row * 12 + col - 1) = *(block_exits + row * 12 + col - 1) | 2;
            /* a quirk of the original: tests row < 11, not col < 11, so the east edge's exit opens
               the next row's west block (and, from the last row, the byte after the grid) */
            if ((*(block_exits + row * 12 + col) & 2) && row < 11)
                *(block_exits + row * 12 + col + 1) = *(block_exits + row * 12 + col + 1) | 8;
        }
    }
}
