/* FUN_73940 walks a stack's move path, stopping at movement cost, lairs, cities, encounters or full stacks.
   FUN_73F07 finds the first record matching three fields and excluding a fourth value.
   FUN_73F83 finds the first record matching three fields.
   FUN_73FE8 finds the minimum field among listed units, with an early override for special units.
   FUN_74096 calls FUN_740F9 with unit data and sets a flag when it succeeds.
   FUN_740F9 flags each of five city defences (city_list f_4C..f_50) that a listed unit's type triggers, dropping some units, and returns whether any did.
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
            city = FUN_73F83(p2[i], p3[i], p4);
            if (city != -1) {
                r20 = FUN_74096(city, &p12, p11);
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
                                    FUN_51E11(units[j]) == 1 ||
                                    FUN_51DB8(units[j]) == 1 ||
                                    Unit_Can_Swim(units[j]) == 1 ||
                                    Unit_Has_Wind_Walking(units[j]) == 1 ||
                                    Unit_Is_Flying(units[j]) == 1)
                                    r24--;
                            }
                            r26 = p12;
                            for (j = 0; j < p12; j++) {
                                if (unit_list[p11[j]].unit_type <= 0x22 ||
                                    FUN_51E11(p11[j]) == 1 ||
                                    FUN_51DB8(p11[j]) == 1 ||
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

int far FUN_73F07(int p1, int p2, int p3, int p4)
{
    int found = -1;
    int i;
    for (i = 0; i < city_count && found == -1; i++) {
        if (city_list[i].owner != p4 && city_list[i].plane == p3 &&
            city_list[i].x == p1 && city_list[i].y == p2)
            found = i;
    }
    return found;
}

int far FUN_73F83(int p1, int p2, int p3)
{
    int found = -1;
    int i;
    for (i = 0; i < city_count && found == -1; i++) {
        if (city_list[i].plane == p3 && city_list[i].x == p1 &&
            city_list[i].y == p2)
            found = i;
    }
    return found;
}

int far FUN_73FE8(int * p1, int p2)
{
    register int result = 1000;
    int i;
    register int unit;
    for (i = 0; i < p2; i++) {
        unit = p1[i];
        if (unit_list[unit].moves < result)
            result = unit_list[unit].moves;
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
            result = unit_list[unit].moves;
            break;
        }
        if (Unit_Has_Wind_Walking(unit) == 1) {
            result = unit_list[unit].moves;
            break;
        }
    }
    if (result == 1000)
        result = 0;
    group_moves = result;
    return group_moves;
}

int far FUN_74096(int p1, int *p2, int *p3)
{
    int a, b, c, result, status, values[9];
    result = 0;
    a = unit_list[*p3].owner;
    b = *p2;
    status = FUN_740F9(p1, &b, p3, &c, values);
    if (status == 1) {
        spell_ward_blocked = 1;
        result = 1;
    }
    return result;
}

int far FUN_740F9(int p1, int *p2, int *p3, int *p4, int *p5)
{
    int count, found, flags;
    register int i;
    register int *units = p3;
    for (i = 0; i < 5; i++)
        path_x[0xB4 + i] = 0;
    count = *p2;
    found = 0;
    if ((signed char)city_list[p1].city_spells[0x4C - 0x43] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == 0x10) {
                    path_x[0xB4] = 1;
                    found = 1;
                }
            }
        }
    }
    if ((signed char)city_list[p1].city_spells[0x4D - 0x43] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == 0x11) {
                    path_x[0xB5] = 1;
                    found = 1;
                }
            }
        }
    }
    if ((signed char)city_list[p1].city_spells[0x4E - 0x43] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == 0x12) {
                    units[i] = -1;
                    path_x[0xB6] = 1;
                    found = 1;
                } else {
                    flags = unit_list[units[i]].mutations;
                    if (flags & 0x1C) {
                        path_x[0xB6] = 1;
                        found = 1;
                    }
                }
            }
        }
    }
    if ((signed char)city_list[p1].city_spells[0x4F - 0x43] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == 0x13) {
                    path_x[0xB7] = 1;
                    found = 1;
                }
            }
        }
    }
    if ((signed char)city_list[p1].city_spells[0x50 - 0x43] > 0) {
        for (i = 0; i < count; i++) {
            if (units[i] != -1) {
                if (unit_types[unit_list[units[i]].unit_type].race == 0x14) {
                    units[i] = -1;
                    path_x[0xB8] = 1;
                    found = 1;
                } else {
                    flags = unit_list[units[i]].mutations;
                    if (flags & 0x20) {
                        path_x[0xB8] = 1;
                        found = 1;
                    }
                }
            }
        }
    }
    return found;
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
    case 0: FUN_0CC63(p1, p2, text); break;
    case 1: FUN_0C9DC(p1, p2, text); break;
    }
}

