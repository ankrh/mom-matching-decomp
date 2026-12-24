/* The human player's sight on the overland map: which squares of each plane its units and cities
   see, and the wizards it meets by seeing their cities and units. */
#include "GLOBALS.H"
/* Clears a plane's square_visible bits: no square of it is in the human player's sight. */
void far Clear_Visible_Squares(int plane)
{
    register int size = MAP_WIDTH * MAP_HEIGHT;  /* one bit a square */
    register int i;
    size = size / 8;
    if (plane == PLANE_ARCANUS) {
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
    bit = y * MAP_WIDTH + x;
    if (plane == PLANE_ARCANUS)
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
    register int bit = y * MAP_WIDTH + x;
    if (plane == PLANE_ARCANUS)
        Far_Set_Bit(bit, square_visible_arcanus);
    else
        Far_Set_Bit(bit, square_visible_myrror);
}

/* Takes square (x, y) of a plane out of the human player's sight. */
void far Unused_Clear_Square_Visible(int x, int y, int plane)
{
    register int bit = y * MAP_WIDTH + x;
    if (plane == PLANE_ARCANUS)
        Far_Clear_Bit(bit, square_visible_arcanus);
    else
        Far_Clear_Bit(bit, square_visible_myrror);
}

/* Works out anew which squares of both planes are in the human player's sight, from Nature
   Awareness or its units' and cities' scouting ranges, and marks the wizards it sees (under
   Nature Awareness, all of them) as met.
   Changed in CP 1.60 (W041FIX): Nature Awareness no longer makes contact with every wizard each
   time the human player's sight is worked out. */
void far Update_Visible_Squares(void)
{
    int y, pass, range;
    register int i, plane;  /* i is the square's column, then the unit or city */
    plane = PLANE_ARCANUS;
    for (pass = 0; pass < 2; pass++) {
        Clear_Visible_Squares(plane);
        if (wizard_records[human_player].enchantments[GLOBAL_NATURE_AWARENESS] != 0) {
            for (y = 0; y < MAP_HEIGHT; y++) {
                for (i = 0; i < MAP_WIDTH; i++) {
                    if (Square_Is_Explored(i, y, plane) == 1)
                        Set_Square_Visible(i, y, plane);
                }
            }
            for (i = 0; i < num_players; i++) {
                wizard_records[human_player].contacted[i] = 1;
                wizard_records[i].contacted[human_player] = 1;
            }
        } else {
            for (i = 0; i < unit_count; i++) {
                if (unit_list[i].owner == human_player &&
                    (unit_list[i].plane == plane || unit_list[i].in_tower == 1)) {
                    range = unit_list[i].scouting;
                    if (Unit_Is_Flying(i) == 1 || Unit_Has_Wind_Walking(i) == 1 ||
                        Items_Give_Wind_Walking(i) == 1 || Items_Give_Flight(i) == 1) {
                        if (range < 2)
                            range = 2;
                    } else if (unit_list[i].order == ORDER_PATROL) {
                        range++;
                    }
                    Set_Squares_Visible_In_Range(unit_list[i].x, unit_list[i].y, plane, range);
                }
            }
            for (i = 0; i < city_count; i++) {
                if (city_list[i].owner == human_player &&
                    (city_list[i].plane == plane || city_list[i].plane == 2)) {
                    range = 2;
                    if (city_list[i].buildings[BUILDING_CITY_WALLS] != NOT_BUILT)
                        range = 3;
                    if (city_list[i].city_spells[CITY_SPELL_NATURES_EYE] != 0)
                        range = 5;
                    /* BUG: a city with an Oracle under Nature's Eye sees 4 squares, not Nature's
                       Eye's 5. The Oracle is tested after Nature's Eye and sets range to 4 over
                       its 5. Fixed in CP 1.60 (W636FIX). */
                    if (city_list[i].buildings[BUILDING_ORACLE] != NOT_BUILT)
                        range = 4;
                    Set_Squares_Visible_In_Range(city_list[i].x, city_list[i].y, plane, range);
                }
            }
            for (i = 0; i < city_count; i++) {
                if (city_list[i].owner != human_player && city_list[i].owner != PLAYER_NEUTRAL &&
                    (city_list[i].plane == plane || city_list[i].plane == 2) &&
                    Square_Is_Visible(city_list[i].x, city_list[i].y, plane) == 1 &&
                    city_list[i].owner < PLAYER_NEUTRAL) {
                    wizard_records[human_player].contacted[city_list[i].owner] = 1;
                    wizard_records[city_list[i].owner].contacted[human_player] = 1;
                }
            }
            for (i = 0; i < unit_count; i++)
                Contact_Visible_Unit_Owner(i, plane);
        }
        plane = PLANE_MYRROR;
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
    /* BUG: a unit or city near the north edge sees up to range rows farther south than its
       range. When top is cut to 0, the rows still run for the full width of 2 * range + 1. */
    if (top < 0)
        top = 0;
    left = x - width;
    if (left < 0)
        left = left + MAP_WIDTH;
    width = width * 2 + 1;
    for (square_y = top; square_y < top + width; square_y++) {
        if (square_y < MAP_HEIGHT) {
            for (square_x = left; square_x < left + width; square_x++) {
                wrapped_x = square_x >= MAP_WIDTH ? square_x - MAP_WIDTH : square_x;
                if (Square_Is_Explored(wrapped_x, square_y, plane) == 1)
                    Set_Square_Visible(wrapped_x, square_y, plane);
            }
        }
    }
}

/* Marks the human player and another wizard as having met if that wizard's unit is on plane (or
   in a tower), in the human player's sight there, and not under Invisibility. */
void far Contact_Visible_Unit_Owner(register int unit, register int plane)
{
    if (unit_list[unit].owner != human_player && unit_list[unit].owner != PLAYER_NONE &&
        unit_list[unit].owner != PLAYER_NEUTRAL &&
        (unit_list[unit].plane == plane || unit_list[unit].in_tower == 1) &&
        (unit_list[unit].enchantments & ENCHANTMENT_INVISIBILITY) == 0 &&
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

