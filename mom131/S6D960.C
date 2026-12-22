/* Clear_Visible_Squares clears a plane's square_visible bits.
   Square_Is_Visible tests whether a square is in the human player's sight and explored.
   Set_Square_Visible puts a square in the human player's sight.
   Clear_Square_Visible takes a square out of the human player's sight.
   FUN_6DA79 rebuilds both buffers for player human_player from its units' and cities' ranges and marks contacts.
   Set_Squares_Visible_In_Range puts the explored squares within a range of a square in the human player's sight.
   Contact_Visible_Unit_Owner marks the human player and the wizard of an enemy unit in its sight, not invisible, as having met.
   Square_Is_Explored tests whether a square of a plane is explored (nonzero square_explored value).
 */
#include "MOM.H"
/* Clears a plane's square_visible bits: no square of it is in the human player's sight. */
void far Clear_Visible_Squares(int plane)
{
    register int size = 2400;  /* 60 x 40 squares, one bit each */
    register int i;
    size = size / 8;
    if (plane == 0) {
        for (i = 0; i < size; i++)
            square_visible_arcanus[i] = 0;
    } else {
        for (i = 0; i < size; i++)
            square_visible_myrror[i] = 0;
    }
}

/* Returns 1 if square (x, y) of a plane is in the human player's sight and explored, else 0. */
int far Square_Is_Visible(register int x, register int y, int plane)
{
    int in_sight, explored, bit;
    bit = y * 60 + x;
    if (plane == 0)
        in_sight = Far_Test_Bit(bit, square_visible_arcanus);
    else
        in_sight = Far_Test_Bit(bit, square_visible_myrror);
    explored = Square_Is_Explored(x, y, plane);
    if (in_sight != 0 && explored == 1)
        return 1;
    else
        return 0;
}

/* Puts square (x, y) of a plane in the human player's sight. */
void far Set_Square_Visible(int x, int y, int plane)
{
    register int bit = y * 60 + x;
    if (plane == 0)
        Far_Set_Bit(bit, square_visible_arcanus);
    else
        Far_Set_Bit(bit, square_visible_myrror);
}

/* Takes square (x, y) of a plane out of the human player's sight. */
void far Clear_Square_Visible(int x, int y, int plane)
{
    register int bit = y * 60 + x;
    if (plane == 0)
        Far_Clear_Bit(bit, square_visible_arcanus);
    else
        Far_Clear_Bit(bit, square_visible_myrror);
}

void far FUN_6DA79(void)
{
    int y, pass, range;
    register int i, p;
    p = 0;
    for (pass = 0; pass < 2; pass++) {
        Clear_Visible_Squares(p);
        if (wizard_records[human_player].enchantments[7] != 0) {
            for (y = 0; y < 40; y++) {
                for (i = 0; i < 60; i++) {
                    if (Square_Is_Explored(i, y, p) == 1)
                        Set_Square_Visible(i, y, p);
                }
            }
            for (i = 0; i < num_players; i++) {
                wizard_records[human_player].contacted[i] = 1;
                wizard_records[i].contacted[human_player] = 1;
            }
        } else {
            for (i = 0; i < unit_count; i++) {
                if (unit_list[i].owner == human_player &&
                    (unit_list[i].plane == p || unit_list[i].in_tower == 1)) {
                    range = unit_list[i].scouting;
                    if (Unit_Is_Flying(i) == 1 || Unit_Has_Wind_Walking(i) == 1 ||
                        Items_Give_Wind_Walking(i) == 1 || Items_Give_Flight(i) == 1) {
                        if (range < 2)
                            range = 2;
                    } else if (unit_list[i].order == 1) {
                        range++;
                    }
                    Set_Squares_Visible_In_Range(unit_list[i].x, unit_list[i].y, p, range);
                }
            }
            for (i = 0; i < city_count; i++) {
                if (city_list[i].owner == human_player &&
                    (city_list[i].plane == p || city_list[i].plane == 2)) {
                    range = 2;
                    if (city_list[i].buildings[0x42 - 0x1F] != -1)
                        range = 3;
                    if (city_list[i].city_spells[0x51 - 0x43] != 0)
                        range = 5;
                    if (city_list[i].buildings[0x31 - 0x1F] != -1)
                        range = 4;
                    Set_Squares_Visible_In_Range(city_list[i].x, city_list[i].y, p, range);
                }
            }
            for (i = 0; i < city_count; i++) {
                if (city_list[i].owner != human_player && city_list[i].owner != 5 &&
                    (city_list[i].plane == p || city_list[i].plane == 2) &&
                    Square_Is_Visible(city_list[i].x, city_list[i].y, p) == 1 &&
                    city_list[i].owner < 5) {
                    wizard_records[human_player].contacted[city_list[i].owner] = 1;
                    wizard_records[city_list[i].owner].contacted[human_player] = 1;
                }
            }
            for (i = 0; i < unit_count; i++)
                Contact_Visible_Unit_Owner(i, p);
        }
        p = 1;
    }
}

/* Puts in the human player's sight the explored squares of a plane within range squares of (x, y),
   wrapping east-west; the map's edges cut it north and south. Returns 0 for range 0, else nothing. */
int far Set_Squares_Visible_In_Range(int x, int y, int plane, int range)
{
    int square_x, wrapped_x, left, top;
    register int square_y, width;  /* width holds the range until it becomes 2 * range + 1 */
    width = range;
    if (width == 0)
        return 0;
    top = y - width;
    if (top < 0)
        top = 0;
    left = x - width;
    if (left < 0)
        left = left + 60;
    width = width * 2 + 1;
    for (square_y = top; square_y < top + width; square_y++) {
        if (square_y < 40) {
            for (square_x = left; square_x < left + width; square_x++) {
                wrapped_x = square_x >= 60 ? square_x - 60 : square_x;
                if (Square_Is_Explored(wrapped_x, square_y, plane) == 1)
                    Set_Square_Visible(wrapped_x, square_y, plane);
            }
        }
    }
}

/* If another wizard's unit is on plane (or in a tower), in the human player's sight there, and
   not invisible (enchantment 0x8000, Invisibility), the human player and that wizard have met. */
void far Contact_Visible_Unit_Owner(register int unit, register int plane)
{
    if (unit_list[unit].owner != human_player && unit_list[unit].owner != -1 &&
        unit_list[unit].owner != 5 &&
        (unit_list[unit].plane == plane || unit_list[unit].in_tower == 1) &&
        (unit_list[unit].enchantments & 0x8000L) == 0 &&
        Square_Is_Visible(unit_list[unit].x, unit_list[unit].y, plane) == 1) {
        wizard_records[human_player].contacted[unit_list[unit].owner] = 1;
        wizard_records[unit_list[unit].owner].contacted[human_player] = 1;
    }
}

/* Returns 1 if square (x, y) of a plane is explored, at least partly, else 0. */
int far Square_Is_Explored(int x, int y, int plane)
{
    if (square_explored[plane][y][x] != 0)  /* not "return ... != 0": that compiles differently */
        return 1;
    else
        return 0;
}

