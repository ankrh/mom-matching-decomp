/*
   FUN_A09B0: calls FUN_127E3, then draws g_C9CE at (0x9C, 0x0D) when g_C9DC is negative and
   g_C9CC at (0x9C, 0xAC) when g_C9DC exceeds 0x7F - g_C9DA (FUN_13913).
   FUN_A09F7: calls FUN_4A5D0 and loads three Scroll resources into g_C9D0, g_C9CE and g_C9CC.
   FUN_A0A45: prepares and displays the month's event report in a scrollable window.
   FUN_A1129: draws the month's event report at g_C9D8 + g_C9DC, section by section (random
   events from random_events, then the disbanded_units, killed_units, grown_cities, city_deaths, destroyed_buildings, unit_spells_dissipated, city_spells_dissipated and
   global_spells_dissipated logs), or "NO EVENTS THIS MONTH" if nothing showed and the argument is 1; then FUN_0B2A7.
 */
#include "MOM.H"
int g_C9CC;
int g_C9CE;
int g_C9D0;
int g_C9D2;
int g_C9D4;
int g_C9D6;
int g_C9D8;
int g_C9DA;
int g_C9DC;
void far FUN_A09B0(void)
{
    FUN_127E3();
    if (g_C9DC < 0) FUN_13913(0x9C, 0x0D, g_C9CE);
    if (-g_C9DA + 0x7F < g_C9DC) FUN_13913(0x9C, 0xAC, g_C9CC);
}

void far FUN_A09F7(void)
{
    FUN_4A5D0();
    g_C9D0 = FUN_08283("Scroll", 5, g_998E);
    g_C9CE = FUN_08283("Scroll", 0, g_998E);
    g_C9CC = FUN_08283("Scroll", 1, g_998E);
}

int far FUN_A0A45(int show_empty)
{
    int j, total, key, done, all, up, down, random;
    char name[20];
    int i, sections;
    sections = 0;
    total = 0;
    random = 0;
    g_C9DC = 0;
    g_C9D2 = 0;
    FUN_A09F7();
    FUN_4DCE7(g_BD8A, g_BD88, g_BD86);
    FUN_B16B3();
    FUN_127E3();
    for (i = 0; i < num_deserted_outposts; i++) {
        strcpy(g_C7FC, "The outpost of ");
        strcat(g_C7FC, deserted_outpost_names[i]);
        strcat(g_C7FC, " has been deserted.");
        FUN_CF636(g_C7FC);
    }
    for (i = 0; i < num_grown_outposts; i++) {
        strcpy(g_C7FC, "The outpost of ");
        FUN_08211(name, 0, &city_list[(unsigned char)grown_outposts[i]]);
        strcat(g_C7FC, name);
        strcat(g_C7FC, " has grown into a hamlet.");
        FUN_CF636(g_C7FC);
    }
    for (i = 0; i < num_grown_cities; i++) {
        for (j = 0; j < num_city_deaths; j++) {
            if (grown_cities[i] == city_deaths[j]) {
                FUN_1014C(j, (char *)city_deaths, 1, num_city_deaths);
                num_city_deaths = num_city_deaths - 1;
                j--;
            }
        }
    }
    total = num_disbanded_units + num_grown_cities + destroyed_buildings_count + num_unit_spells_dissipated + num_city_spells_dissipated + num_killed_units + global_spells_dissipated + num_city_deaths;
    if (show_empty == 1) {
        if (random_events->plague_status == 2 && random_events->plague_player == 0) random++;
        if (random_events->population_boom_status == 2 && random_events->population_boom_player == 0) random++;
        if (random_events->good_moon_status == 2) random++;
        if (random_events->bad_moon_status == 2) random++;
        if (random_events->red_conjunction_status == 2) random++;
        if (random_events->green_conjunction_status == 2) random++;
        if (random_events->blue_conjunction_status == 2) random++;
        if (random_events->mana_short_status == 2) random++;
        total += random;
    }
    if (total == 0) {
        if (show_empty == 1) sections++;
        else return 1;
    }
    if (random > 0) sections++;
    if (num_disbanded_units > 0) sections++;
    if (num_killed_units > 0) sections++;
    if (num_grown_cities > 0) sections++;
    if (num_city_deaths > 0) sections++;
    if (destroyed_buildings_count > 0) sections++;
    if (num_unit_spells_dissipated > 0) sections++;
    if (num_city_spells_dissipated > 0) sections++;
    if (global_spells_dissipated > 0) sections++;
    g_C9D6 = total * 7 + sections * 12;
    g_C9DA = g_C9D6;
    if (g_C9D6 > 127) g_C9D6 = 127;
    g_C9D8 = 99 - g_C9D6 / 2 + 2;
    FUN_1E9D3();
    FUN_15BC0("scroll", 2);
    for (i = 0; i <= (g_C9D6 + 7) / 8; i++) {
        FUN_1278A(); FUN_D24E0(); FUN_44927();
        FUN_0B250(0, 88 - i * 4, 319, i * 4 + 108);
        FUN_13A01(62, 29, g_C9D0);
        FUN_A1129(show_empty);
        FUN_0B2A7(); FUN_15C35();
        if (i == 0) { FUN_0F818(); FUN_11964(); }
        else FUN_06DC3();
    }
    FUN_127E3();
    FUN_224B9(FUN_A09B0, 1);
    done = 0;
    if (g_C9DA > 127) {
        up = FUN_1DCC9(28, 9, 288, 25, "U", -1);
        down = FUN_1DCC9(28, 170, 288, 190, "D", -1);
    } else { up = -1000; down = -1000; }
    all = FUN_1DCC9(0, 0, 319, 199, "\033", -1);
    while (!done) {
        key = FUN_1FC38();
        if (key == all) done = 1;
        if (key == up && g_C9DC < 0) {
            FUN_0722B(); FUN_15BC0("Scroll", 3);
            for (i = 0; i < 5 && g_C9DC < 0; i++) {
                FUN_07246();
                g_C9DC = g_C9DC + 5;
                if (g_C9DC > 0) g_C9DC = 0;
                FUN_1278A(); FUN_D24E0(); FUN_44927();
                FUN_0B250(0, 29, 319, g_C9DC + 156);
                FUN_13A01(62, g_C9DC + 29, g_C9D0);
                FUN_0B250(0, g_C9DC + 156, 319, 177);
                FUN_13A01(62, g_C9DC + 156, g_C9D0);
                FUN_0B250(0, 22, 319, 176);
                FUN_A1129(show_empty); FUN_0B2A7(); FUN_15C35();
                if (g_C9DC < 0) FUN_13913(156, 13, g_C9CE);
                if (-g_C9DA + 127 < g_C9DC) FUN_13913(156, 172, g_C9CC);
                FUN_06DC3(); FUN_0726C(2);
            }
            FUN_127E3();
        }
        if (key == down && -g_C9DA + 127 < g_C9DC) {
            FUN_0722B(); FUN_15BC0("Scroll", 4);
            for (i = 0; i < 5 && -g_C9DA + 127 < g_C9DC; i++) {
                FUN_07246();
                g_C9DC = g_C9DC - 6;
                if (g_C9DC < -g_C9DA + 127) g_C9DC = -g_C9DA + 127;
                else g_C9D2 = (g_C9D2 + 1) % 7;
                FUN_1278A(); FUN_D24E0(); FUN_44927();
                FUN_0B250(0, 29, 319, g_C9DC + 156);
                FUN_13A01(62, g_C9DC + 29, g_C9D0);
                FUN_0B250(0, g_C9DC + 156, 319, 177);
                FUN_13A01(62, g_C9DC + 156, g_C9D0);
                FUN_0B250(0, 22, 319, 176);
                FUN_A1129(show_empty); FUN_0B2A7(); FUN_15C35();
                if (g_C9DC < 0) FUN_13913(156, 13, g_C9CE);
                if (-g_C9DA + 127 < g_C9DC) FUN_13913(156, 172, g_C9CC);
                FUN_06DC3(); FUN_0726C(2);
            }
            FUN_127E3();
        }
        if (!done) { FUN_1278A(); FUN_A09B0(); FUN_06DC3(); }
    }
    FUN_22515(); FUN_07CF0(g_998E); FUN_B16B3(); FUN_127E3();
}

/* FUN_0D400 and FUN_0C8E7 are void but leave the end x in AX, which this routine uses */
#define DRAW_TEXT ((int (far *)(int, int, char *))FUN_0D400)
#define DRAW_UNIT ((int (far *)(int, int, void far *))FUN_0C8E7)

void far FUN_A1129(int show_empty)
{
    int x2;
    char hdr[5];
    char txt[5];
    int x;
    int n;
    char name[20];
    int y;
    int i;

    n = 0;
    if (show_empty != 0) {
        if (random_events->plague_status == 2 && random_events->plague_player == 0) n++;
        if (random_events->population_boom_status == 2 && random_events->population_boom_player == 0) n++;
        if (random_events->good_moon_status == 2) n++;
        if (random_events->bad_moon_status == 2) n++;
        if (random_events->red_conjunction_status == 2) n++;
        if (random_events->green_conjunction_status == 2) n++;
        if (random_events->blue_conjunction_status == 2) n++;
        if (random_events->mana_short_status == 2) n++;
    }
    for (i = 0; i < 5; i++) hdr[i] = 0x2F;
    for (i = 0; i < 5; i++) txt[i] = 0x37;
    txt[0] = 0xF7;
    hdr[0] = 0xF0;
    y = 0;
    if (n > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0xA5, g_C9D8 + g_C9DC + y, "RANDOM EVENTS");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        if (random_events->plague_status == 2 && random_events->plague_player == 0) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Plague in ");
            DRAW_UNIT(x, g_C9D8 + g_C9DC + y, &city_list[random_events->plague_city]);
            y += 7;
        }
        if (random_events->population_boom_status == 2 && random_events->population_boom_player == 0) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Population Boom in ");
            DRAW_UNIT(x, g_C9D8 + g_C9DC + y, &city_list[random_events->population_boom_city]);
            y += 7;
        }
        if (random_events->good_moon_status == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Good Moon");
            y += 7;
        }
        if (random_events->bad_moon_status == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Bad Moon");
            y += 7;
        }
        if (random_events->red_conjunction_status == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Red Conjunction");
            y += 7;
        }
        if (random_events->green_conjunction_status == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Green Conjunction");
            y += 7;
        }
        if (random_events->blue_conjunction_status == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Blue Conjunction");
            y += 7;
        }
        if (random_events->mana_short_status == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Mana Short");
            y += 7;
        }
        y += 2;
    }
    if (num_disbanded_units > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0xA5, g_C9D8 + g_C9DC + y, "UNITS DISBANDED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < num_disbanded_units; i++) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, unit_types[disbanded_units[i].unit_type].name);
            switch (disbanded_units[i].reason) {
            case 0:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " - deserted: lack of food.");
                break;
            case 1:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " - deserted: lack of gold.");
                break;
            case 2:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " - dispelled: lack of mana.");
                break;
            case 3:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " deserted to make room for new units");
                break;
            case 4:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " drowned because unit carrying it was destroyed.");
                break;
            }
            y += 7;
        }
        y += 2;
    }
    if (num_killed_units > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0xA5, g_C9D8 + g_C9DC + y, "UNITS KILLED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < num_killed_units; i++) {
            if (killed_units[i].unit_type <= 0x22)
                FUN_08211(g_C7FC, 0, &player_heroes[killed_units[i].unit_type]);
            else
                strcpy(g_C7FC, unit_types[killed_units[i].unit_type].name);
            strcat(g_C7FC, " killed by ");
            FUN_08211(name, 0, &spell_data[killed_units[i].spell]);
            strcat(g_C7FC, name);
            if (killed_units[i].city >= 0) {
                strcat(g_C7FC, "Plague in " + 6);
                FUN_08211(name, 0, &city_list[killed_units[i].city]);
                strcat(g_C7FC, name);
            }
            FUN_0D400(0x46, g_C9D8 + g_C9DC + y, g_C7FC);
            y += 7;
        }
        y += 2;
    }
    if (num_grown_cities > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "CITY GROWTH");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(1);
        for (i = 0; i < num_grown_cities; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, &city_list[grown_cities[i]]);
            x2 = DRAW_TEXT(x2 + 1, g_C9D8 + g_C9DC + y, " has grown to a population of ");
            FUN_0CAF1(x2 + 1, g_C9D8 + g_C9DC + y, city_list[grown_cities[i]].population);
            y += 7;
        }
        y += 2;
    }
    if (num_city_deaths > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "CITY DEATHS");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < num_city_deaths; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, &city_list[city_deaths[i]]);
            x2 = DRAW_TEXT(x2 + 1, g_C9D8 + g_C9DC + y, " now has a population of ");
            FUN_0CAF1(x2 + 1, g_C9D8 + g_C9DC + y, city_list[city_deaths[i]].population);
            y += 7;
        }
        y += 2;
    }
    if (destroyed_buildings_count > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "Destroyed Buildings");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < destroyed_buildings_count; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, &city_list[destroyed_buildings[i].city]);
            x2 = DRAW_TEXT(x2 + 1, g_C9D8 + g_C9DC + y, " has lost its ");
            x2 = DRAW_UNIT(x2 + 1, g_C9D8 + g_C9DC + y, &building_data[destroyed_buildings[i].building]);
            y += 7;
        }
        y += 2;
    }
    if (num_unit_spells_dissipated > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "UNIT SPELLS DISSIPATED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < num_unit_spells_dissipated; i++) {
            x2 = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, unit_types[unit_spells_dissipated[i]].name);
            y += 7;
        }
        y += 2;
    }
    if (num_city_spells_dissipated > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "CITY SPELLS DISSIPATED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < num_city_spells_dissipated; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, &city_list[city_spells_dissipated[i]]);
            y += 7;
        }
        y += 2;
    }
    if (global_spells_dissipated > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "GLOBAL SPELLS DISSIPATED");
        y += 13;
    }
    if (y == 0 && show_empty == 1) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "NO EVENTS THIS MONTH");
        y += 11;
    }
    FUN_0B2A7();
}

