/* Clear_Visible_Squares clears a plane's square_visible bits.
   FUN_6D9A2 tests the selected buffer bit and the map square at a coordinate.
   FUN_6DA0F sets the bit for a coordinate in the selected buffer.
   FUN_6DA44 clears the bit for a coordinate in the selected buffer.
   FUN_6DA79 rebuilds both buffers for player human_player from its units' and cities' ranges and marks contacts.
   FUN_6DDF3 sets buffer bits for nonzero map squares within a rectangular radius.
   FUN_6DE9D marks contact between the current player and a visible unit's owner.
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

int far FUN_6D9A2(register int p1, register int p2, int p3)
{
    int a, b, index;
    index = p2 * 60 + p1;
    if (p3 == 0)
        a = Far_Test_Bit(index, square_visible_arcanus);
    else
        a = Far_Test_Bit(index, square_visible_myrror);
    b = Square_Is_Explored(p1, p2, p3);
    if (a != 0 && b == 1)
        return 1;
    else
        return 0;
}

void far FUN_6DA0F(int p1, int p2, int p3)
{
    register int index = p2 * 60 + p1;
    if (p3 == 0)
        Far_Set_Bit(index, square_visible_arcanus);
    else
        Far_Set_Bit(index, square_visible_myrror);
}

void far FUN_6DA44(int p1, int p2, int p3)
{
    register int index = p2 * 60 + p1;
    if (p3 == 0)
        Far_Clear_Bit(index, square_visible_arcanus);
    else
        Far_Clear_Bit(index, square_visible_myrror);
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
                        FUN_6DA0F(i, y, p);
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
                    FUN_6DDF3(unit_list[i].x, unit_list[i].y, p, range);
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
                    FUN_6DDF3(city_list[i].x, city_list[i].y, p, range);
                }
            }
            for (i = 0; i < city_count; i++) {
                if (city_list[i].owner != human_player && city_list[i].owner != 5 &&
                    (city_list[i].plane == p || city_list[i].plane == 2) &&
                    FUN_6D9A2(city_list[i].x, city_list[i].y, p) == 1 &&
                    city_list[i].owner < 5) {
                    wizard_records[human_player].contacted[city_list[i].owner] = 1;
                    wizard_records[city_list[i].owner].contacted[human_player] = 1;
                }
            }
            for (i = 0; i < unit_count; i++)
                FUN_6DE9D(i, p);
        }
        p = 1;
    }
}

int far FUN_6DDF3(int x, int y, int p, int range)
{
    int i, wrapped, startx, starty;
    register int j, radius;
    radius = range;
    if (radius == 0)
        return 0;
    starty = y - radius;
    if (starty < 0)
        starty = 0;
    startx = x - radius;
    if (startx < 0)
        startx = startx + 60;
    radius = radius * 2 + 1;
    for (j = starty; j < starty + radius; j++) {
        if (j < 40) {
            for (i = startx; i < startx + radius; i++) {
                wrapped = i >= 60 ? i - 60 : i;
                if (Square_Is_Explored(wrapped, j, p) == 1)
                    FUN_6DA0F(wrapped, j, p);
            }
        }
    }
}

void far FUN_6DE9D(register int i, register int p)
{
    if (unit_list[i].owner != human_player && unit_list[i].owner != -1 &&
        unit_list[i].owner != 5 &&
        (unit_list[i].plane == p || unit_list[i].in_tower == 1) &&
        (unit_list[i].enchantments & 0x8000L) == 0 &&
        FUN_6D9A2(unit_list[i].x, unit_list[i].y, p) == 1) {
        wizard_records[human_player].contacted[unit_list[i].owner] = 1;
        wizard_records[unit_list[i].owner].contacted[human_player] = 1;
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

