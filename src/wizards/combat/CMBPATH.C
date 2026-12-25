/*
 * Path finding on the combat map: the cheapest path to a square, and every square within a unit's
 * moves.
 */
#include "GLOBALS.H"

#define OFF_MAP (-1000)  /* the offset of a neighbor off the map */
int *combat_path_reverse_cells; /* path cells from destination back to start; reuses combat_move_costs's memory */
/* cell index offsets: 4 diagonals, then 4 straight */
int combat_path_neighbor_offsets[8] = {-20, 20, 22, -22, -21, 21, -1, 1};
int combat_path_left_edge_offsets[8] = {-20, OFF_MAP, 22, OFF_MAP, -21, 21, OFF_MAP, 1}; /* for column 0 */
/* for column 20 */
int combat_path_right_edge_offsets[8] = {OFF_MAP, 20, OFF_MAP, -22, -21, 21, -1, OFF_MAP};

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
    int dir;

    combat_path_length = 0;
    if (combat_move_costs[to_y * COMBAT_MAP_WIDTH + to_x] == COST_IMPASSABLE)
        return 0;
    for (i = 0; i < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT; i++)
        combat_path_from_cells[i] = i;
    for (i = 0; i < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT; i++)
        combat_path_costs[i] = COST_IMPASSABLE;
    combat_path_costs[from_x + from_y * COMBAT_MAP_WIDTH] = 0;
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
        /* each square takes the cheapest way in from its eight neighbors: first the diagonal ones, at 1 more, then
           the straight ones */
        for (row = 0; row < rows; row++) {
            cost = combat_move_costs[cell];
            if (cost != COST_IMPASSABLE) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 4; dir++) {
                    neighbor = cell + combat_path_left_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != COST_IMPASSABLE) {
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
                    if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != COST_IMPASSABLE) {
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
                if (cost != COST_IMPASSABLE) {
                    old_from = combat_path_from_cells[cell];
                    for (dir = 0; dir < 4; dir++) {
                        neighbor = cell + combat_path_neighbor_offsets[dir];
                        if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                            neighbor_cost = combat_path_costs[neighbor];
                            if (neighbor_cost != COST_IMPASSABLE) {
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
                        if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                            neighbor_cost = combat_path_costs[neighbor];
                            if (neighbor_cost != COST_IMPASSABLE) {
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
            if (cost != COST_IMPASSABLE) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 4; dir++) {
                    neighbor = cell + combat_path_right_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != COST_IMPASSABLE) {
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
                    if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != COST_IMPASSABLE) {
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
    combat_path_reverse_cells = combat_move_costs;
    combat_path_length = 0;
    cell = to_x + to_y * COMBAT_MAP_WIDTH;
    while (combat_path_from_cells[cell] != cell) {
        combat_path_reverse_cells[combat_path_length] = cell;
        cell = combat_path_from_cells[cell];
        combat_path_length++;
    }
    for (i = 0; i < combat_path_length; i++) {
        combat_path_x[i] = combat_path_reverse_cells[combat_path_length - 1 - i] % COMBAT_MAP_WIDTH;
        combat_path_y[i] = combat_path_reverse_cells[combat_path_length - 1 - i] / COMBAT_MAP_WIDTH;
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
    int dir;

    combat_path_length = 0;
    for (i = 0; i < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT; i++)
        combat_path_from_cells[i] = i;
    for (i = 0; i < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT; i++)
        combat_path_costs[i] = COST_IMPASSABLE;
    combat_path_costs[from_x + from_y * COMBAT_MAP_WIDTH] = 0;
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
            if (cost != COST_IMPASSABLE) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 8; dir++) {
                    neighbor = cell + combat_path_left_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != COST_IMPASSABLE) {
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
                if (cost != COST_IMPASSABLE) {
                    old_from = combat_path_from_cells[cell];
                    for (dir = 0; dir < 8; dir++) {
                        neighbor = cell + combat_path_neighbor_offsets[dir];
                        if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                            neighbor_cost = combat_path_costs[neighbor];
                            if (neighbor_cost != COST_IMPASSABLE) {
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
            if (cost != COST_IMPASSABLE) {
                old_from = combat_path_from_cells[cell];
                for (dir = 0; dir < 8; dir++) {
                    neighbor = cell + combat_path_right_edge_offsets[dir];
                    if (neighbor >= 0 && neighbor < COMBAT_MAP_WIDTH * COMBAT_MAP_HEIGHT) {
                        neighbor_cost = combat_path_costs[neighbor];
                        if (neighbor_cost != COST_IMPASSABLE) {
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
    for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
        for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
            cell = y * COMBAT_MAP_WIDTH + x;
            combat_path_from_cells[cell] = 0;
            if (combat_path_costs[cell] != COST_IMPASSABLE) {
                cost = combat_move_costs[cell];
                spent_before = combat_path_costs[cell] - cost;
                if (moves > spent_before)
                    combat_path_from_cells[cell] = 1;
            }
        }
    }
}
