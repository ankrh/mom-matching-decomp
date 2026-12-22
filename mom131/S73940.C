/* FUN_73940 walks a stack's move path, stopping at movement cost, lairs, cities, encounters or full stacks.
   Find_Enemy_City_At finds the city at a square that a given player does not own.
   Find_City_On_Square finds the city at a square.
   Listed_Units_Moves sets and returns group_moves, the Moves a list of units has left.
   Spell_Ward_Bars_Group returns whether a city's Spell Ward bars a group, setting spell_ward_blocked if so.
   Find_Barring_Spell_Wards marks each of a city's five Spell Wards that bars one of the listed units and returns whether any does.
   FUN_7433F displays the reasons troops cannot enter the city.
   FUN_743C3 formats a half-unit value and draws it at the given coordinates.
 */
#include "MOM.H"
void far FUN_73940(int p1, signed char * p2, signed char * p3, int p4, signed char * p5, int p6, int * p7, int * p8, int * p9, int * p10, int * p11, int p12)
{
    int r2, r4, r6, r8, unit, count, city, r10, r12, r14, r16, cost, r1A, r1C, r1E,
        r20, r22, r24, r26, units[9];
    register int j, i;
    r2 = -1;
    r4 = *p8;
    r6 = *p9;
    r1A = *p10;
    r1E = *p9;
    r2 = -1;
    r4 = *p8;
    r1A = *p10;
    r6 = r1E;
    cost = 0;
    r8 = 0;
    for (i = 0; i < r6 && r8 == 0; i++) {
        cost += p5[i];
        if (cost >= p6) {
            r6 = i + 1;
            r1A = 1;
            r4 = 0;
            r8 = 1;
        }
        r16 = Find_Lair_At(p2[i], p3[i], p4);
        if (r16 != -1) {
            r8 = 1;
            r14 = 1;
            r1A = 0;
            r6 = i;
            r6 = i + 1;
            r4 = 1;
            combat_target_type = 5;
            combat_target_idx = r16;
            r2 = 5;
            r1A = 0;
        } else {
            city = Find_City_On_Square(p2[i], p3[i], p4);
            if (city != -1) {
                r20 = Spell_Ward_Bars_Group(city, &p12, p11);
                if (r20 == 1) {
                    r8 = 1;
                    r6 = i;
                    r12 = 1;
                    r1A = 0;
                } else if (city_list[city].owner != p1) {
                    r8 = 1;
                    r6 = i;
                    r12 = 1;
                    r1A = 0;
                    r6 = i + 1;
                    r4 = 1;
                    r2 = city_list[city].owner;
                    combat_target_idx = city;
                    combat_target_type = 1;
                    r1A = 0;
                } else {
                    List_Owner_Units_At(p2[i], p3[i], p4, p1, &count, units);
                    if (p12 + count > 9) {
                        r8 = 1;
                        r6 = i;
                        r1A = 0;
                    }
                }
            } else {
                List_Enemy_Units_At(p2[i], p3[i], p4, p1, &count, units);
                if (count > 0) {
                    r8 = 1;
                    r10 = 1;
                    r1A = 0;
                    r6 = i;
                    r6 = i + 1;
                    r1A = 0;
                    r4 = 1;
                    r2 = units[0];
                    combat_target_type = 0;
                } else {
                    List_Owner_Units_At(p2[i], p3[i], p4, p1, &count, units);
                    if (p12 + count > 9) {
                        r8 = 1;
                        r6 = i;
                        r1A = 0;
                    } else if (count > 0) {
                        r22 = 0;
                        for (j = 0; j < count; j++) {
                            if (unit_types[unit_list[units[j]].unit_type].transport_capacity > 0) {
                                r22 += unit_types[unit_list[units[j]].unit_type].transport_capacity;
                                r8 = 1;
                                r6 = i + 1;
                                r1A = 0;
                            }
                        }
                        for (j = 0; j < p12; j++) {
                            if (unit_types[unit_list[p11[j]].unit_type].transport_capacity > 0) {
                                r22 += unit_types[unit_list[p11[j]].unit_type].transport_capacity;
                                r8 = 1;
                                r6 = i + 1;
                                r1A = 0;
                            }
                        }
                        if (r8 == 1 && r22 > 0) {
                            r24 = count;
                            for (j = 0; j < count; j++) {
                                if (unit_list[units[j]].unit_type <= 0x22 ||
                                    Items_Give_Flight(units[j]) == 1 ||
                                    Items_Give_Water_Walking(units[j]) == 1 ||
                                    Unit_Can_Swim(units[j]) == 1 ||
                                    Unit_Has_Wind_Walking(units[j]) == 1 ||
                                    Unit_Is_Flying(units[j]) == 1)
                                    r24--;
                            }
                            r26 = p12;
                            for (j = 0; j < p12; j++) {
                                if (unit_list[p11[j]].unit_type <= 0x22 ||
                                    Items_Give_Flight(p11[j]) == 1 ||
                                    Items_Give_Water_Walking(p11[j]) == 1 ||
                                    Unit_Can_Swim(p11[j]) == 1 ||
                                    Unit_Has_Wind_Walking(p11[j]) == 1 ||
                                    Unit_Is_Flying(p11[j]) == 1)
                                    r26--;
                            }
                            if (r24 + r26 - 1 <= r22) {
                                for (j = 0; j < p12; j++) {
                                    if (unit_types[unit_list[p11[j]].unit_type].transport_capacity < 1) {
                                    }
                                }
                            } else {
                                r6 = i;
                            }
                        }
                    }
                }
            }
        }
    }
    if (r1A == 0 && r8 == 1) {
        r1C = 0;
        for (j = 0; j < p12; j++) {
            unit = p11[j];
            if (unit_list[unit].order == 3 && p1 == human_player) {
                if (r4 == 1) {
                    r4 = 0;
                    r1C = 1;
                }
                unit_list[unit].order = 0;
                unit_list[unit].dest_x = 0;
                unit_list[unit].dest_y = 0;
            }
        }
        if (r1C == 1)
            r6--;
    }
    *p7 = r2;
    *p8 = r4;
    *p9 = r6;
    *p10 = r1A;
}

/* Returns the index in city_list of the city at x, y on plane that player does not own, or -1. */
int far Find_Enemy_City_At(int x, int y, int plane, int player)
{
    int city = -1;
    int i;
    for (i = 0; i < city_count && city == -1; i++) {
        if (city_list[i].owner != player && city_list[i].plane == plane &&
            city_list[i].x == x && city_list[i].y == y)
            city = i;
    }
    return city;
}

/* Returns the index in city_list of the city at x, y on plane, or -1 if there is none
   (the movement code's own copy of Find_City_At). */
int far Find_City_On_Square(int x, int y, int plane)
{
    int city = -1;
    int i;
    for (i = 0; i < city_count && city == -1; i++) {
        if (city_list[i].plane == plane && city_list[i].x == x &&
            city_list[i].y == y)
            city = i;
    }
    return city;
}

/* Sets group_moves to, and returns, the Moves (in half moves) the num_units units have left, as
   Selected_Units_Moves does: the lowest of theirs, or the first transport ship's or Wind Walking unit's; 0 if none. */
int far Listed_Units_Moves(int *units, int num_units)
{
    register int moves = 1000;
    int i;
    register int unit;
    for (i = 0; i < num_units; i++) {
        unit = units[i];
        if (unit_list[unit].moves < moves)
            moves = unit_list[unit].moves;
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
            moves = unit_list[unit].moves;
            break;
        }
        if (Unit_Has_Wind_Walking(unit) == 1) {
            moves = unit_list[unit].moves;
            break;
        }
    }
    if (moves == 1000)
        moves = 0;
    group_moves = moves;
    return group_moves;
}

/* Returns 1, and sets spell_ward_blocked, if a Spell Ward of city bars any of the *num_units
   units from entering it, else 0. */
int far Spell_Ward_Bars_Group(int city, int *num_units, int *units)
{
    int owner, count, unused, barred, ward_bars, unused_list[9];
    barred = 0;
    owner = unit_list[*units].owner;
    count = *num_units;
    ward_bars = Find_Barring_Spell_Wards(city, &count, units, &unused, unused_list);
    if (ward_bars == 1) {
        spell_ward_blocked = 1;
        barred = 1;
    }
    return barred;
}

/* Marks, in path_x[0xB4..0xB8] (which FUN_7433F lists), each of city's Nature, Sorcery, Chaos,
   Life and Death Wards that bars one of units: a fantastic unit of its realm, and for the Chaos
   and Death Wards also a Chaos Channels or undead unit, those two setting the realm's fantastic
   units to -1 in units. Returns 1 if any ward bars a unit, else 0. The last two parameters go unused. */
int far Find_Barring_Spell_Wards(int city, int *num_units, register int *units, int *unused, int *unused_list)
{
    int count, barred, mutations;
    register int i;
    for (i = 0; i < 5; i++)
        path_x[0xB4 + i] = 0;
    count = *num_units;
    barred = 0;
    /* city spells 9..13 are the Nature, Sorcery, Chaos, Life and Death Wards; races 16..20 the
       fantastic units of those realms */
    if ((signed char)city_list[city].city_spells[9] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1 && unit_types[unit_list[units[i]].unit_type].race == 16) {
                path_x[0xB4] = 1;
                barred = 1;
            }
        }
    }
    if ((signed char)city_list[city].city_spells[10] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1 && unit_types[unit_list[units[i]].unit_type].race == 17) {
                path_x[0xB5] = 1;
                barred = 1;
            }
        }
    }
    if ((signed char)city_list[city].city_spells[11] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == 18) {
                    units[i] = -1;
                    path_x[0xB6] = 1;
                    barred = 1;
                } else {
                    mutations = unit_list[units[i]].mutations;
                    if (mutations & 0x1C) {     /* Chaos Channels */
                        path_x[0xB6] = 1;
                        barred = 1;
                    }
                }
            }
        }
    }
    if ((signed char)city_list[city].city_spells[12] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1 && unit_types[unit_list[units[i]].unit_type].race == 19) {
                path_x[0xB7] = 1;
                barred = 1;
            }
        }
    }
    if ((signed char)city_list[city].city_spells[13] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == 20) {
                    units[i] = -1;
                    path_x[0xB8] = 1;
                    barred = 1;
                } else {
                    mutations = unit_list[units[i]].mutations;
                    if (mutations & 0x20) {     /* undead */
                        path_x[0xB8] = 1;
                        barred = 1;
                    }
                }
            }
        }
    }
    return barred;
}

void far FUN_7433F(void)
{
    register int i, count;
    int current;
    count = 0;
    for (i = 0; i < 5; i++)
        if (path_x[0xB4 + i])
            count++;
    strcpy(message_buffer, "A ");
    current = 0;
    for (i = 0; i < 5; i++) {
        if (path_x[0xB4 + i]) {
            Add_List_Separator(&current, count, message_buffer);
            strcat(message_buffer, city_spell_names[9 + i]);
        }
    }
    strcat(message_buffer, " prevents your troops from entering the city.");
    FUN_CF636(message_buffer);
}

void far FUN_743C3(int p1, int p2, int p3, int p4)
{
    char text[8], number[8];
    register int value = p3, whole;
    if (value >= 0)
        whole = value / 2;
    else
        whole = 0;
    strcpy(text, "");
    if (whole > 0) {
        itoa(whole, number, 10);
        strcat(text, number);
    }
    if (value % 2)
        strcat(text, ".5");
    switch (p4) {
    case 0: Draw_String(p1, p2, text); break;
    case 1: Draw_String_Right(p1, p2, text); break;
    }
}

