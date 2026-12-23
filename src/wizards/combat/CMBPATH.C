#include "GLOBALS.H"
int *combat_path_reverse_cells; /* path cells from destination back to start; reuses combat_move_costs's memory */
int combat_path_neighbor_offsets[8] = {-20, 20, 22, -22, -21, 21, -1, 1}; /* cell index offsets: 4 diagonals, then 4 straight */
int combat_path_left_edge_offsets[8] = {-20, -0x3E8, 22, -0x3E8, -21, 21, -0x3E8, 1}; /* for column 0; -1000 off the map */
int combat_path_right_edge_offsets[8] = {-0x3E8, 20, -0x3E8, -22, -21, 21, -1, -0x3E8}; /* for column 20; -1000 off the map */

/* Finds the cheapest combat path from (from_x, from_y) to (to_x, to_y) over combat_move_costs, a diagonal
   step costing 1 more: its squares after the start in combat_path_x and combat_path_y, their number in
   combat_path_length (0 if there is none), and each square's cost from the start in combat_path_costs.
   The path's cells, gathered in combat_path_reverse_cells, overwrite the start of combat_move_costs.
   Returns 0 if the destination is impassable, else no value.
   Changed in CP 1.60 (W445FIX): a diagonal step costs no more than a straight one. */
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
    /* BUG: a unit moving in combat may take a path that is not the cheapest, or lose more moves than
       its path costs. The sweeps repeat only while some square's combat_path_from_cells changes, not
       while its combat_path_costs falls; a cost that falls through the same neighbor as before reaches
       the squares swept before it only in a further sweep, which may never come. */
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
    /* BUG: a computer unit attacking a city may head for a farther square within the City Walls than
       the nearest, or for none, when its paths cross the first squares of the combat map. The path's
       cells, 2 bytes each, overwrite the costs of the first squares of combat_move_costs, and
       AI_Move_Battle_Unit then reads them and seeks its 16 paths into the walls' block over them
       without reloading them. Fixed in CP 1.60 (W625FIX). */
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
    /* LATENT BUG: a caller that asked whether a path was found would get a meaningless answer for a
       passable destination. Find_Combat_Path falls off its end here and returns whatever AX last
       held; none of its callers, Move_Battle_Unit, Find_Battle_Unit_Destination, AI_Move_Battle_Unit
       and AI_Move_Battle_Unit_Along_Path, reads it. */
}

/* Marks in combat_path_from_cells (1, else 0) the squares a battle unit at (from_x, from_y) with moves
   left can move to over combat_move_costs, diagonal steps costing no more: those
   it reaches having spent less than moves before entering them. combat_path_costs keeps each square's
   cost from the start. */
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
    /* BUG: a unit in combat may be shown unable to move to a square its moves would reach. As in
       Find_Combat_Path, the sweeps repeat only while some square's combat_path_from_cells changes, so
       a cost that falls through the same neighbor as before may never reach the squares swept before
       it, and their combat_path_costs stays too high to mark them. */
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
