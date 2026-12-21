/*
   FUN_418B0 runs the city g_9644 build-selection screen: lists what it can build, shows the chosen entry's description, and on a click selects an entry (or refuses with a message), storing the choice in f_1C on Ok or on a second click.
   FUN_41D4C allocates six buffers and stores their addresses in globals.
   FUN_41D9F allocates g_C002 from g_998E (30) and, if g_BFF8's entry g_C02C is at least 100, calls FUN_6A2D5(entry - 100, 1).
   FUN_41DEC creates selection regions, populates entries, and sets up the Cancel and Ok controls.
   FUN_41F9F calls FUN_1278A followed by FUN_41FAE.
   FUN_41FAE sets help_regions entries 28-42 for a summoned or normal selected entry, calls FUN_52AB9, and draws each g_BFF8 entry's row with its colors and name.
   FUN_422A0 lists into `list` (count in *count) what building `need_of` enables for city g_9644: buildings requiring it that its race allows and whose other requirement is met (via FUN_42A30 for those over 100, else FUN_42CB8), then unit_types units (index + 100) of its race or race 14 requiring it whose required buildings are not both absent.
   FUN_424B4 counts city `city`'s city_list f_1F buildings into f_1E, lists into `list` up to 12 unit_types units (index + 100) of its race or race 14 whose two required buildings it has (dropping Spearmen and Swordsmen when 12 qualify), then buildings it lacks that its race allows and whose requirements are met (via FUN_42A30 for those over 100), and stores the counts in *count, *units and *total.
   FUN_42A30 checks whether a city has a matching terrain type nearby, with a special check for type 110.
   FUN_42BB1 temporarily changes a record's f_1C, computes a nonnegative difference, and restores the field.
   FUN_42C28 divides a value by a record's f_5D, rounding up, or returns 1 or 999 when it is zero.
   FUN_42CB8 returns building p2 if city g_9644's race may build it (not in its race_types forbidden list, nor needing one through the building_data f_14/f_16 requirements over 50 passes), or -1, also -1 when the city already has both of its requirements at 1.
 */
#include "MOM.H"
void *g_BFF2;
void *g_BFF4;
struct Ability_List *build_abilities;
void *g_BFF8;
int g_BFFA;
int g_BFFC;
int g_BFFE;
int g_C000;
int g_C002;
int g_C004;
int g_C006;
int g_C008;
char g_C00A[4];
int g_C00E;
int g_C010;
void *g_C012;
int g_C014;
int g_C016;
int g_C018;
int g_C01A;
int g_C01C;
int g_C01E;
int g_C020;
int g_C022;
int g_C024;
int g_C026;
int g_C028;
char g_C02A[2];
int g_C02C;
char g_C02E[12];
int g_C03A;
int g_C03C;
void far FUN_418B0(void)
{
    int other, input, redraw, n, value, help, first, escape, count, list[9];
    register int i, done;

    FUN_3A64E();
    FUN_1A147();
    g_C03C = 0;
    g_C03A = 0;
    g_C028 = 0x4a;
    g_C026 = 0xb;
    g_C018 = 0xe;
    g_C024 = 0x5a;
    g_C022 = 0x1c;
    g_C020 = 0x66;
    g_C01E = 0x37;
    g_C01C = g_C03C + 0xf0;
    g_C01A = g_C03A + 4;
    g_C016 = g_C03C;
    g_C014 = g_C03A + 4;
    FUN_7B451();
    FUN_41D4C();
    FUN_424B4(g_9644, &g_C000, &g_BFFE, &g_BFFC, g_BFF8);
    FUN_4533A(g_9644, &count, list);
    g_BFFA = 0;
    if (count == 9)
        g_BFFA = 1;
    n = city_list[g_9644].producing;
    for (i = 0; i < g_C000; i++) {
        if (((int *)g_BFF8)[i] == n) {
            g_C02C = i;
            break;
        }
    }
    value = ((int *)g_BFF8)[g_C02C];
    g_C190 = 0;
    if (((int *)g_BFF8)[g_C02C] >= 100) {
        n = ((int *)g_BFF8)[g_C02C] - 100;
        FUN_6A210(n, battle_unit);
        FUN_5DDD5(n, build_abilities, &g_C190);
    } else {
        FUN_08C3F("BUILDESC", 0, g_BFF2, ((int *)g_BFF8)[g_C02C], 1, 200);
    }
    g_C18C = 0;
    g_C18E = 0;
    if (g_C190 > 9)
        g_C18E = 1;
    FUN_22515();
    FUN_224B9(FUN_41F9F, 1);
    FUN_41D9F();
    g_C004 = 0;
    redraw = 0;
    first = 1;
    FUN_1E9D3();
    FUN_1278A();
    FUN_127E3();
    FUN_138DC(g_97BA);
    FUN_0F818();
    FUN_0F3DE(0, 0xff);
    FUN_0F3BB(0, 0xff);
    FUN_0F31B(0, 1);
    FUN_0B89D(0, 0, 0x13f, 0xc7, 3);
    FUN_1291A();
    FUN_1FC82(1);
    done = 0;
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        FUN_41DEC();
        escape = FUN_1DF57("\033");
        input = FUN_1FC38();
        other = FUN_1BDB9();
        if (input == g_C008 || input == escape) {
            FUN_071FF();
            done = 1;
            g_9990 = 0;
        }
        for (i = 0; i < g_C000; i++) {
            if (((int *)g_C012)[i] == input) {
                FUN_071FF();
                FUN_1A147();
                if (i < g_BFFE) {
                    if (g_BFFA == 1 && i < g_BFFC) {
                        strcpy(text_buf, "There are already too many units currently in the city.");
                        FUN_CF622(text_buf);
                        FUN_224B9(FUN_41F9F, 1);
                        redraw = 1;
                    } else if (g_C02C == i) {
                        city_list[g_9644].producing = ((int *)g_BFF8)[g_C02C];
                        done = 1;
                        g_9990 = 0;
                        FUN_95BA0(g_9644);
                    } else {
                        g_C02C = i;
                        value = ((int *)g_BFF8)[g_C02C];
                        redraw = 1;
                        FUN_41D9F();
                        if (value < 100)
                            FUN_08C3F("BUILDESC", 0, g_BFF2, ((int *)g_BFF8)[g_C02C], 1, 200);
                    }
                } else {
                    strcpy(text_buf, "There is not enough population to support new construction.");
                    FUN_CF622(text_buf);
                    FUN_224B9(FUN_41F9F, 1);
                    redraw = 1;
                }
                FUN_7B451();
                break;
            }
        }
        if (input == g_C006) {
            FUN_071FF();
            city_list[g_9644].producing = ((int *)g_BFF8)[g_C02C];
            done = 1;
            g_9990 = 0;
            FUN_95BA0(g_9644);
        }
        FUN_543D4(input, &help);
        if (done == 0 && redraw == 0) {
            FUN_1295D();
            FUN_41F9F();
            FUN_06DC3();
            first = 0;
            FUN_0726C(2);
        }
        redraw = 0;
    }
    FUN_22515();
    FUN_1A147();
    FUN_1E9D3();
    FUN_0B2A7();
    if (g_BFB6 == 1)
        g_9990 = 3;
    if (g_BFB6 == 2)
        g_9990 = 0;
    g_9C8E = 3;
    FUN_0F3DE(0, 0xff);
    FUN_0F3BB(0, 0xdf);
    FUN_0F280();
    FUN_3A631();
}

void far FUN_41D4C(void)
{
    text_buf = FUN_07AD2(0x50);
    build_abilities = FUN_07B09(0x5F0);
    g_BFF4 = FUN_07B09(0x6E);
    g_BFF8 = FUN_07B09(0x28);
    g_C012 = FUN_07B09(0x32);
    g_BFF2 = FUN_07B09(0xC8);
}

void far FUN_41D9F(void)
{
    int n;

    g_C002 = FUN_07D1E(g_998E, 30);
    if (((int *)g_BFF8)[g_C02C] >= 100) {
        n = ((int *)g_BFF8)[g_C02C] - 100;
        FUN_6A2D5(n, 1);
    }
}

void far FUN_41DEC(void)
{
    int x, y, x2, y2, unused, n;
    register int i, j;
    unused = 0;
    j = 0;
    n = 0;
    for (i = 0; i < g_C000; i++) {
        if (((int *)g_BFF8)[i] < 100) {
            x = g_C016;
            y = g_C014 + j * g_C018;
            help_regions[j].help_entry = 0x176;
            j++;
        } else {
            x = g_C01C;
            y = g_C01A + n * g_C018;
            help_regions[n + 13].help_entry = 0x177;
            n++;
        }
        x2 = g_C028 + x - 1;
        y2 = g_C026 + y - 1;
        ((int *)g_C012)[i] = FUN_1DCC9(x, y, x2, y2, "", -1);
    }
    FUN_54375();
    if (((int *)g_BFF8)[g_C02C] >= 100) {
        FUN_54033(g_C03C + 0x55, g_C03A + 0x6c, build_abilities, g_C190, g_C18C);
        help_regions[38].help_entry = -1;
        help_regions[39].help_entry = -1;
        help_regions[40].help_entry = -1;
        help_regions[41].help_entry = -1;
        for (i = 0; i < g_C190; i++)
            help_regions[i + 38].help_entry = build_abilities->help_entries[i];
    }
    FUN_0DE88(4, 4, 0, 0);
    FUN_0C701(0xcb);
    g_C008 = FUN_1DB79(g_C03C + 0x63, g_C03A + 0xb5, "Cancel", g_9498, "C", -1);
    g_C006 = -1000;
    g_C006 = FUN_1DB79(g_C03C + 0xac, g_C03A + 0xb5, "Ok", g_9498, "O", -1);
}

void far FUN_41F9F(void)
{
    FUN_1278A();
    FUN_41FAE();
}

void far FUN_41FAE(void)
{
    int y, x1, y1, x2, y2, value, n, m, k;
    char colors[6];
    register int i, x;

    x = g_C03C;
    y = g_C03A;
    g_C004 = 0;
    x1 = x + g_C024;
    y1 = y + g_C022;
    FUN_0DE88(2, 1, 0, 0);
    x2 = x + g_C020;
    y2 = y + g_C01E;
    value = ((int *)g_BFF8)[g_C02C];
    if (value >= 100) {
        help_regions[28].help_entry = -1;
        help_regions[29].help_entry = -1;
        help_regions[30].help_entry = -1;
        help_regions[31].help_entry = 0x17e;
        help_regions[33].help_entry = 0x17f;
        help_regions[34].help_entry = 0x183;
        help_regions[35].help_entry = 0x189;
        help_regions[36].help_entry = 0x18a;
        help_regions[37].help_entry = 0x18b;
        help_regions[38].help_entry = -1;
        help_regions[39].help_entry = -1;
        help_regions[40].help_entry = -1;
        help_regions[41].help_entry = -1;
        help_regions[42].help_entry = 0x1f0;
        n = value - 100;
        FUN_6A210(n, battle_unit);
        FUN_5DDD5(n, build_abilities, &g_C190);
        FUN_54626(g_C190);
    } else {
        help_regions[28].help_entry = 0x17a;
        help_regions[29].help_entry = 0x17b;
        help_regions[30].help_entry = 0x17c;
        help_regions[31].help_entry = -1;
        help_regions[33].help_entry = -1;
        help_regions[34].help_entry = -1;
        help_regions[35].help_entry = -1;
        help_regions[36].help_entry = -1;
        help_regions[37].help_entry = -1;
        help_regions[38].help_entry = -1;
        help_regions[39].help_entry = -1;
        help_regions[40].help_entry = -1;
        help_regions[41].help_entry = -1;
        help_regions[42].help_entry = -1;
        FUN_54626(0);
    }
    FUN_52AB9(g_C03C + g_C028, g_C03A, 0, value, build_abilities, g_C190, g_C002);
    m = 0;
    k = 0;
    for (i = 0; i < g_C000; i++) {
        if (((int *)g_BFF8)[i] < 100) {
            x = g_C016;
            y = g_C014 + k * g_C018;
            FUN_13913(x, y, g_949C);
            k++;
        } else {
            x = g_C01C;
            y = g_C01A + m * g_C018;
            FUN_13913(x, y, g_949A);
            m++;
        }
        if (i < g_BFFE) {
            colors[0] = 0xfb;
            colors[1] = 1;
            FUN_0C62F(0xf4);
            if (i == g_C02C) {
                colors[0] = 0xf4;
                colors[1] = 0xff;
                FUN_0C62F(0xf8);
            }
            if (g_BFFA == 1 && i < g_BFFC) {
                colors[0] = 4;
                colors[1] = 5;
            }
        } else {
            colors[0] = 0xfb;
            colors[1] = 5;
            FUN_0C62F(0xf4);
        }
        FUN_0C6BD(2, colors);
        FUN_0C54E(2, 0xf, 0, 0);
        FUN_0C662(1);
        if (((int *)g_BFF8)[i] >= 100) {
            n = ((int *)g_BFF8)[i] - 100;
            FUN_0CC63(x + 3, y + 1, unit_types[n].name);
        } else {
            FUN_0C863(x + 2, y + 1, &building_data[((int *)g_BFF8)[i]]);
        }
    }
}

void far FUN_422A0(int need_of, register int *count, int *list)
{
    int k, race, found, need, r;
    register int i;

    *count = 0;
    race = city_list[g_9644].race;
    for (i = 0; i < 0x24; i++) {
        found = 0;
        if (building_data[i].building_1_or_terrain == need_of || building_data[i].building_2 == need_of) {
            for (k = 0; k < race_types[race].num_forbidden_buildings; k++) {
                if (race_types[race].forbidden_buildings[k] == i) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                if (building_data[i].building_1_or_terrain > 100) {
                    need = building_data[i].building_1_or_terrain;
                    if (FUN_42A30(g_9644, need) == 1
                        && city_list[g_9644].buildings[building_data[i].building_2] != 1) {
                        list[*count] = i;
                        *count = *count + 1;
                    }
                } else {
                    r = FUN_42CB8(need_of, i);
                    if (r != -1) {
                        list[*count] = r;
                        *count = *count + 1;
                    }
                }
            }
        }
    }
    for (i = 0x23; i < 0xc6; i++) {
        if ((unit_types[i].race == race || unit_types[i].race == 14)
            && (unit_types[i].building_1_or_portrait == need_of || unit_types[i].building_2_or_slots == need_of)
            && (city_list[g_9644].buildings[unit_types[i].building_1_or_portrait] != -1
                || city_list[g_9644].buildings[unit_types[i].building_2_or_slots] != -1)) {
            list[*count] = i + 100;
            *count = *count + 1;
        }
    }
}

void far FUN_424B4(int city, int *count, int *units, int *total, int *list)
{
    int k, need, found, race, built, first;
    register int i, n;

    race = city_list[city].race;
    n = 0;
    city_list[city].num_buildings = 0;
    built = 0;
    for (i = 1; i < 0x24; i++) {
        if (city_list[city].buildings[i] != -1)
            city_list[city].num_buildings = city_list[city].num_buildings + 1;
        if (city_list[city].buildings[i] == 1)
            built++;
    }
    for (i = 0x23; i < 0xc6 && n < 12; i++) {
        if ((unit_types[i].race == race || unit_types[i].race == 14)
            && unit_types[i].building_1_or_portrait != -1 && unit_types[i].building_2_or_slots != -1
            && city_list[city].buildings[unit_types[i].building_1_or_portrait] != -1
            && city_list[city].buildings[unit_types[i].building_1_or_portrait] != 2
            && city_list[city].buildings[unit_types[i].building_2_or_slots] != -1
            && city_list[city].buildings[unit_types[i].building_2_or_slots] != 2) {
            list[n] = i + 100;
            n = n + 1;
        }
    }
    if (n > 11) {
        for (i = 0; i < n; i++)
            list[i] = 0;
        n = 0;
        for (i = 0x23; i < 0xc6 && n < 12; i++) {
            if ((unit_types[i].race == race || unit_types[i].race == 14)
                && unit_types[i].building_1_or_portrait != -1 && unit_types[i].building_2_or_slots != -1
                && city_list[city].buildings[unit_types[i].building_1_or_portrait] != -1
                && city_list[city].buildings[unit_types[i].building_1_or_portrait] != 2
                && city_list[city].buildings[unit_types[i].building_2_or_slots] != -1
                && city_list[city].buildings[unit_types[i].building_2_or_slots] != 2) {
                if (stricmp(unit_types[i].name, "Spearmen") == 0
                    || stricmp(unit_types[i].name, "Swordsmen") == 0)
                    continue;
                list[n] = i + 100;
                n = n + 1;
            }
        }
    }
    *units = n;
    *total = n;
    first = n;
    for (i = 1; i < 0x24 && n < 20; i++) {
        found = 0;
        if (city_list[city].buildings[i] == -1 || city_list[city].buildings[i] == 2) {
            for (k = 0; k < race_types[race].num_forbidden_buildings; k++) {
                if (race_types[race].forbidden_buildings[k] == i) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                if (building_data[i].building_1_or_terrain > 100) {
                    need = building_data[i].building_1_or_terrain;
                    if (FUN_42A30(city, need) == 1
                        && city_list[city].buildings[building_data[i].building_2] != -1
                        && city_list[city].buildings[building_data[i].building_2] != 2) {
                        list[n] = i;
                        n = n + 1;
                    }
                } else {
                    if (city_list[city].buildings[building_data[i].building_1_or_terrain] != -1
                        && city_list[city].buildings[building_data[i].building_1_or_terrain] != 2
                        && city_list[city].buildings[building_data[i].building_2] != -1
                        && city_list[city].buildings[building_data[i].building_2] != 2) {
                        list[n] = i;
                        n = n + 1;
                    }
                }
            }
        }
    }
    *units = *units + 2;
    first = n - first;
    if (first > 12) {
        first = first - 12;
        n = n - first;
    }
    *units = n;
    *count = n;
}

int far FUN_42A30(int a, int b)
{
    int y, terrain, x, result, x2, y2, count, startx, starty;
    int xs[25], ys[25];
    register int i, city;
    city = a;
    result = 0;
    if (b == 110) {
        starty = city_list[city].y - 1;
        if (starty < 0) starty = 0;
        startx = city_list[city].x - 1;
        if (startx < 0) startx = startx + 60;
        for (y = starty; y < starty + 3; y++) {
            if (y < 40) {
                for (i = startx; i < startx + 3; i++) {
                    if (i >= 60) x = i - 60;
                    else x = i;
                    if (FUN_EDDC7(x, y, city_list[city].plane) == 1) {
                        result = 1;
                        break;
                    }
                }
            }
        }
    } else {
        count = FUN_C008C(city_list[city].x, city_list[city].y, city_list[city].plane, xs, ys);
        for (i = 0; i < count && result == 0; i++) {
            x2 = xs[i];
            y2 = ys[i];
            terrain = FUN_ED7D9(x2, y2, city_list[city].plane);
            if (terrain == b) result = 1;
        }
    }
    return result;
}

int far FUN_42BB1(int p1, int p2)
{
    int saved;
    register int result, index;
    index = p2;
    result = 0;
    saved = city_list[index].producing;
    city_list[index].producing = p1;
    result = FUN_C1257(index);
    result = result - city_list[index].production_accumulated;
    if (result < 0)
        result = 0;
    city_list[index].producing = saved;
    return result;
}

int far FUN_42C28(int p1, int p2)
{
    register int result, index;
    index = p2;
    result = 0;
    if (city_list[index].production > 0) {
        result = p1 / city_list[index].production;
        if (p1 % city_list[index].production)
            result++;
        if (result == 0)
            result = 1;
    } else {
        if (FUN_42BB1(city_list[index].producing, index) == 0)
            result = 1;
        else
            result = 999;
    }
    return result;
}

int far FUN_42CB8(int p1, int p2)
{
    int result, race, allowed[36];
    register int i, building, j;

    building = p2;
    for (i = 0; i < 36; i++)
        allowed[i] = 1;
    race = city_list[g_9644].race;
    result = -1;
    if (city_list[g_9644].buildings[building_data[building].building_1_or_terrain] != 1
        || city_list[g_9644].buildings[building_data[building].building_2] != 1) {
        for (j = 0; j < race_types[race].num_forbidden_buildings; j++)
            allowed[race_types[race].forbidden_buildings[j]] = 0;
        for (i = 0; i < 50; i++) {
            for (j = 0; j < 36; j++) {
                if (building_data[j].building_1_or_terrain > 100) {
                    if (allowed[building_data[j].building_2] == 0)
                        allowed[j] = 0;
                } else {
                    if (allowed[building_data[j].building_1_or_terrain] == 0)
                        allowed[j] = 0;
                    if (allowed[building_data[j].building_2] == 0)
                        allowed[j] = 0;
                }
            }
        }
        if (allowed[building] == 1)
            result = building;
    }
    return result;
}

