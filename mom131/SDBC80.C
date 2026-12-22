/*
 * Find_Combat_Path: finds the cheapest combat path from (from_x, from_y) to (to_x, to_y) over the 21-wide
 *   combat_move_costs map (none if the destination is 0xFF, impassable): relaxes combat_path_costs/
 *   combat_path_from_cells until stable, then writes the path's squares to combat_path_x/combat_path_y
 *   and its length to combat_path_length.
 * Mark_Combat_Reach: finds the move costs from (from_x, from_y) the same way (diagonals at no extra cost),
 *   then turns combat_path_from_cells into a reach map: 1 where a unit with moves can still enter the square.
 */
#include "MOM.H"
int *combat_path_reverse_cells; /* path cells from destination back to start; reuses combat_move_costs's memory */
int combat_path_neighbor_offsets[8] = {-20, 20, 22, -22, -21, 21, -1, 1}; /* cell index offsets: 4 diagonals, then 4 straight */
int combat_path_left_edge_offsets[8] = {-20, -0x3E8, 22, -0x3E8, -21, 21, -0x3E8, 1}; /* for column 0; -1000 off the map */
int combat_path_right_edge_offsets[8] = {-0x3E8, 20, -0x3E8, -22, -21, 21, -1, -0x3E8}; /* for column 20; -1000 off the map */

/* Finds the cheapest combat path, diagonal steps costing 1 more, into combat_path_x/combat_path_y and
   combat_path_length (0 if there is none); returns 0 only when the destination is impassable. */
int far Find_Combat_Path(int from_x, int from_y, int to_x, int to_y)
{
    int i;
    int changed;
    int old_from;
    int row;
    int col;
    int cols;
    int neighbor_cost;
    int rows;
    unsigned char new_cost;
    unsigned char cost;
    register int cell;
    register int neighbor;
    register int dir;

    combat_path_length = 0;
    if (combat_move_costs[to_y * 21 + to_x] == 0xFF)
        return 0;
    for (i = 0; i < 462; i++)
        combat_path_from_cells[i] = i;
    for (i = 0; i < 462; i++)
        combat_path_costs[i] = 0xFF;
    combat_path_costs[from_x + from_y * 21] = 0;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        /* each row: column 0, the 19 inner columns, column 20; only the first 20 of the 22 rows */
        cols = 19;
        rows = 20;
        cell = 0;
        for (row = 0; row < rows; row++) {
            cost = combat_move_costs[cell];
            if (cost != 0xFF) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 4; dir++) {
                    neighbor = cell + combat_path_left_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < 462) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != 0xFF) {
                            new_cost = neighbor_cost + cost + 1;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = neighbor;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old_from)
                                    changed = 1;
                            }
                        }
                    }
                }
                for (dir = 4; dir < 8; dir++) {
                    neighbor = cell + combat_path_left_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < 462) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != 0xFF) {
                            new_cost = neighbor_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = neighbor;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old_from)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
            for (col = 0; col < cols; col++) {
                cost = combat_move_costs[cell];
                if (cost != 0xFF) {
                    old_from = combat_path_from_cells[cell];
                    for (dir = 0; dir < 4; dir++) {
                        neighbor = cell + combat_path_neighbor_offsets[dir];
                        if (neighbor >= 0 && neighbor < 462) {
                            neighbor_cost = combat_path_costs[neighbor];
                            if (neighbor_cost != 0xFF) {
                                new_cost = neighbor_cost + cost + 1;
                                if (combat_path_costs[cell] > new_cost) {
                                    combat_path_from_cells[cell] = neighbor;
                                    combat_path_costs[cell] = new_cost;
                                    if (combat_path_from_cells[cell] != old_from)
                                        changed = 1;
                                }
                            }
                        }
                    }
                    for (dir = 4; dir < 8; dir++) {
                        neighbor = cell + combat_path_neighbor_offsets[dir];
                        if (neighbor >= 0 && neighbor < 462) {
                            neighbor_cost = combat_path_costs[neighbor];
                            if (neighbor_cost != 0xFF) {
                                new_cost = neighbor_cost + cost;
                                if (combat_path_costs[cell] > new_cost) {
                                    combat_path_from_cells[cell] = neighbor;
                                    combat_path_costs[cell] = new_cost;
                                    if (combat_path_from_cells[cell] != old_from)
                                        changed = 1;
                                }
                            }
                        }
                    }
                }
                cell++;
            }
            cost = combat_move_costs[cell];
            if (cost != 0xFF) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 4; dir++) {
                    neighbor = cell + combat_path_right_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < 462) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != 0xFF) {
                            new_cost = neighbor_cost + cost + 1;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = neighbor;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old_from)
                                    changed = 1;
                            }
                        }
                    }
                }
                for (dir = 4; dir < 8; dir++) {
                    neighbor = cell + combat_path_right_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < 462) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != 0xFF) {
                            new_cost = neighbor_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = neighbor;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old_from)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
        }
    }
    combat_path_reverse_cells = (int *)combat_move_costs;
    combat_path_length = 0;
    cell = to_x + to_y * 21;
    while (combat_path_from_cells[cell] != cell) {
        combat_path_reverse_cells[combat_path_length] = cell;
        cell = combat_path_from_cells[cell];
        combat_path_length++;
    }
    for (i = 0; i < combat_path_length; i++) {
        combat_path_x[i] = combat_path_reverse_cells[combat_path_length - 1 - i] % 21;
        combat_path_y[i] = combat_path_reverse_cells[combat_path_length - 1 - i] / 21;
    }
}

/* Marks in combat_path_from_cells (1, else 0) the squares a unit at (from_x, from_y) with moves left
   can move into: those it reaches with less than moves spent before entering them. */
void far Mark_Combat_Reach(int from_x, int from_y, int moves)
{
    int x;
    int y;
    int i;
    int changed;
    int old_from;
    int row;
    int col;
    int cols;
    int neighbor_cost;
    int rows;
    int spent_before;
    unsigned char new_cost;
    unsigned char cost;
    register int cell;
    register int neighbor;
    register int dir;

    combat_path_length = 0;
    for (i = 0; i < 462; i++)
        combat_path_from_cells[i] = i;
    for (i = 0; i < 462; i++)
        combat_path_costs[i] = 0xFF;
    combat_path_costs[from_x + from_y * 21] = 0;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        cols = 19;
        rows = 20;
        cell = 0;
        for (row = 0; row < rows; row++) {
            cost = combat_move_costs[cell];
            if (cost != 0xFF) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 8; dir++) {
                    neighbor = cell + combat_path_left_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < 462) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != 0xFF) {
                            new_cost = neighbor_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = neighbor;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old_from)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
            for (col = 0; col < cols; col++) {
                cost = combat_move_costs[cell];
                if (cost != 0xFF) {
                    old_from = combat_path_from_cells[cell];
                    for (dir = 0; dir < 8; dir++) {
                        neighbor = cell + combat_path_neighbor_offsets[dir];
                        if (neighbor >= 0 && neighbor < 462) {
                            neighbor_cost = combat_path_costs[neighbor];
                            if (neighbor_cost != 0xFF) {
                                new_cost = neighbor_cost + cost;
                                if (combat_path_costs[cell] > new_cost) {
                                    combat_path_from_cells[cell] = neighbor;
                                    combat_path_costs[cell] = new_cost;
                                    if (combat_path_from_cells[cell] != old_from)
                                        changed = 1;
                                }
                            }
                        }
                    }
                }
                cell++;
            }
            cost = combat_move_costs[cell];
            if (cost != 0xFF) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 8; dir++) {
                    neighbor = cell + combat_path_right_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < 462) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != 0xFF) {
                            new_cost = neighbor_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = neighbor;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old_from)
                                    changed = 1;
                            }
                        }
                    }
                }
            }
            cell++;
        }
    }
    for (y = 0; y < 22; y++) {
        for (x = 0; x < 21; x++) {
            cell = y * 21 + x;
            combat_path_from_cells[cell] = 0;
            if (combat_path_costs[cell] != 0xFF) {
                cost = combat_move_costs[cell];
                spent_before = combat_path_costs[cell] - cost;
                if (moves > spent_before)
                    combat_path_from_cells[cell] = 1;
            }
        }
    }
}
