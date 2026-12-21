/*
 * FUN_DBC80: finds a path from (x0, y0) to (x1, y1) over the 21-wide combat_move_costs move-cost map
 *   (0 if the destination is 0xFF): relaxes combat_path_costs costs/combat_path_from_cells links until stable, then
 *   writes the path's x and y to combat_path_x/combat_path_y and its length to combat_path_length.
 * FUN_DC12F: relaxes combat_path_costs move costs from (x0, y0) over combat_move_costs the same way (all 8 directions
 *   at plain cost), then turns combat_path_from_cells into a reach map: 1 where cost minus the square's own
 *   cost is below range, else 0.
 */
#include "MOM.H"
int *combat_path_reverse_cells; /* path cells from destination back to start; reuses combat_move_costs's memory */
int combat_path_neighbor_offsets[8] = {-20, 20, 22, -22, -21, 21, -1, 1}; /* cell index offsets: 4 diagonals, then 4 straight */
int combat_path_left_edge_offsets[8] = {-20, -0x3E8, 22, -0x3E8, -21, 21, -0x3E8, 1}; /* for column 0; -1000 off the map */
int combat_path_right_edge_offsets[8] = {-0x3E8, 20, -0x3E8, -22, -21, 21, -1, -0x3E8}; /* for column 20; -1000 off the map */

int far FUN_DBC80(int x0, int y0, int x1, int y1)
{
    int i;
    int changed;
    int old;
    int row;
    int col;
    int cols;
    int nb_cost;
    int rows;
    unsigned char new_cost;
    unsigned char cost;
    register int cell;
    register int nb;
    register int dir;

    combat_path_length = 0;
    if (combat_move_costs[y1 * 21 + x1] == 0xFF)
        return 0;
    for (i = 0; i < 462; i++)
        combat_path_from_cells[i] = i;
    for (i = 0; i < 462; i++)
        combat_path_costs[i] = 0xFF;
    combat_path_costs[x0 + y0 * 21] = 0;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        cols = 19;
        rows = 20;
        cell = 0;
        for (row = 0; row < rows; row++) {
            cost = combat_move_costs[cell];
            if (cost != 0xFF) {
                old = combat_path_from_cells[cell];
                for (dir = 0; dir < 4; dir++) {
                    nb = cell + combat_path_left_edge_offsets[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = combat_path_costs[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost + 1;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = nb;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
                for (dir = 4; dir < 8; dir++) {
                    nb = cell + combat_path_left_edge_offsets[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = combat_path_costs[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = nb;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old)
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
                    old = combat_path_from_cells[cell];
                    for (dir = 0; dir < 4; dir++) {
                        nb = cell + combat_path_neighbor_offsets[dir];
                        if (nb >= 0 && nb < 462) {
                            nb_cost = combat_path_costs[nb];
                            if (nb_cost != 0xFF) {
                                new_cost = nb_cost + cost + 1;
                                if (combat_path_costs[cell] > new_cost) {
                                    combat_path_from_cells[cell] = nb;
                                    combat_path_costs[cell] = new_cost;
                                    if (combat_path_from_cells[cell] != old)
                                        changed = 1;
                                }
                            }
                        }
                    }
                    for (dir = 4; dir < 8; dir++) {
                        nb = cell + combat_path_neighbor_offsets[dir];
                        if (nb >= 0 && nb < 462) {
                            nb_cost = combat_path_costs[nb];
                            if (nb_cost != 0xFF) {
                                new_cost = nb_cost + cost;
                                if (combat_path_costs[cell] > new_cost) {
                                    combat_path_from_cells[cell] = nb;
                                    combat_path_costs[cell] = new_cost;
                                    if (combat_path_from_cells[cell] != old)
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
                old = combat_path_from_cells[cell];
                for (dir = 0; dir < 4; dir++) {
                    nb = cell + combat_path_right_edge_offsets[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = combat_path_costs[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost + 1;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = nb;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old)
                                    changed = 1;
                            }
                        }
                    }
                }
                for (dir = 4; dir < 8; dir++) {
                    nb = cell + combat_path_right_edge_offsets[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = combat_path_costs[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = nb;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old)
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
    cell = x1 + y1 * 21;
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

void far FUN_DC12F(int x0, int y0, int range)
{
    int x;
    int y;
    int i;
    int changed;
    int old;
    int row;
    int col;
    int cols;
    int nb_cost;
    int rows;
    int left;
    unsigned char new_cost;
    unsigned char cost;
    register int cell;
    register int nb;
    register int dir;

    combat_path_length = 0;
    for (i = 0; i < 462; i++)
        combat_path_from_cells[i] = i;
    for (i = 0; i < 462; i++)
        combat_path_costs[i] = 0xFF;
    combat_path_costs[x0 + y0 * 21] = 0;
    changed = 1;
    while (changed == 1) {
        changed = 0;
        cols = 19;
        rows = 20;
        cell = 0;
        for (row = 0; row < rows; row++) {
            cost = combat_move_costs[cell];
            if (cost != 0xFF) {
                old = combat_path_from_cells[cell];
                for (dir = 0; dir < 8; dir++) {
                    nb = cell + combat_path_left_edge_offsets[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = combat_path_costs[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = nb;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old)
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
                    old = combat_path_from_cells[cell];
                    for (dir = 0; dir < 8; dir++) {
                        nb = cell + combat_path_neighbor_offsets[dir];
                        if (nb >= 0 && nb < 462) {
                            nb_cost = combat_path_costs[nb];
                            if (nb_cost != 0xFF) {
                                new_cost = nb_cost + cost;
                                if (combat_path_costs[cell] > new_cost) {
                                    combat_path_from_cells[cell] = nb;
                                    combat_path_costs[cell] = new_cost;
                                    if (combat_path_from_cells[cell] != old)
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
                old = combat_path_from_cells[cell];
                for (dir = 0; dir < 8; dir++) {
                    nb = cell + combat_path_right_edge_offsets[dir];
                    if (nb >= 0 && nb < 462) {
                        nb_cost = combat_path_costs[nb];
                        if (nb_cost != 0xFF) {
                            new_cost = nb_cost + cost;
                            if (combat_path_costs[cell] > new_cost) {
                                combat_path_from_cells[cell] = nb;
                                combat_path_costs[cell] = new_cost;
                                if (combat_path_from_cells[cell] != old)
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
                left = combat_path_costs[cell] - cost;
                if (range > left)
                    combat_path_from_cells[cell] = 1;
            }
        }
    }
}
