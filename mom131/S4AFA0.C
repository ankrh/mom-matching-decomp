/*
 * FUN_4AFA0: runs the city list screen loop: scroll buttons/keys page through the player's cities, clicking a city centers the map on it, a negative (right-click) hit opens it, OK/Esc leave.
 * FUN_4B4E3: calls FUN_4F428(0x2A, 0xA2, 0x31, 0x21, f_11, f_0F, f_10) with bytes f_0F/f_10/f_11 of city city_list[g_C0B8[g_C098]].
 * FUN_4B56E: allocates buffers and loads RELOAD and ARMYLIST resources.
 * FUN_4B622: draws the city list screen: scroll arrows, title, column headers, gold/mana income, one row per listed city (highlighting g_C098's) and the selected city's name and units.
 * FUN_4BDE0: collects indices of cities belonging to g_BD8C and initializes their f_1C when zero.
 * FUN_4BE46: updates the count and copies entries from g_C0B6 into g_C0B8 starting at first_shown_row.
 * FUN_4BE79: creates a click area for each displayed city row and stores its handle in g_C0A0.
 * FUN_4BEE6: sets num_shown_rows to first_shown_row plus 9, capped at 9 and g_C09C.
 */
#include "MOM.H"
int g_C098;
int g_C09A;
int g_C09C;
int g_C09E;
int g_C0A0[9];
int g_C0B2;
int g_C0B4;
int *g_C0B6;
int *g_C0B8;
void far FUN_4AFA0(void)
{
    int done;
    int sel;
    int up_l;
    int dn_l;
    int up_r;
    int dn_r;
    int up_key;
    int dn_key;
    int ok;
    int redraw;
    int esc;
    int count;
    int units[9];
    int i;
    int input;

    FUN_4B56E();
    FUN_138DC(g_9514);
    FUN_0F818();
    FUN_0F3DE(0, 0xF3);
    FUN_0F3BB(0, 0xFF);
    FUN_0F31B(0, 1);
    g_C0B4 = 16;
    g_C0B2 = 16;
    FUN_4BDE0();
    first_shown_row = g_C09A;
    FUN_4BE46();
    FUN_4533A(first_shown_row, &count, units);
    FUN_22515();
    FUN_224B9(FUN_4B622, 1);
    FUN_1FC82(1);
    FUN_4B4E3();
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_4BEE6();
    g_C098 = 0;
    FUN_7B2B9();
    FUN_1FC82(2);
    redraw = 0;
    done = 0;
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        FUN_4BE79();
        FUN_0DE88(0, 0, 6, 0xF);
        ok = FUN_1DB79(0xEF, 0xB6, "", g_950E, "O", -1);
        esc = FUN_1DF57("\033");
        if (first_shown_row == 0) {
            help_regions[0].help_entry = -1;
            help_regions[2].help_entry = -1;
            up_key = -1000;
            up_l = -1000;
            up_r = -1000;
        } else {
            help_regions[0].help_entry = 0xF4;
            help_regions[2].help_entry = 0xF4;
            up_key = FUN_1DF57("U");
            up_l = FUN_1DB79(0xB, 0x1A, "", g_9512, "", -1);
            up_r = FUN_1DB79(0x12B, 0x1A, "", g_9512, "", -1);
        }
        if (first_shown_row + 9 == g_C09C || num_shown_rows == g_C09C) {
            help_regions[1].help_entry = -1;
            help_regions[3].help_entry = -1;
            dn_key = -1000;
            dn_l = -1000;
            dn_r = -1000;
        } else {
            help_regions[1].help_entry = 0xF5;
            help_regions[3].help_entry = 0xF5;
            dn_key = FUN_1DF57("D");
            dn_l = FUN_1DB79(0xB, 0x8B, "", g_9510, "", -1);
            dn_r = FUN_1DB79(0x12B, 0x8B, "", g_9510, "", -1);
        }
        input = FUN_1FC38();
        sel = FUN_1BDB9();
        if (input == -1 || input == ok || input == esc) {
            FUN_071FF();
            done = 1;
            g_9990 = 5;
        }
        if (input == up_l || input == up_r || input == up_key) {
            FUN_071FF();
            if (first_shown_row != 0) {
                if (first_shown_row - 5 >= 0)
                    first_shown_row -= 5;
                else
                    first_shown_row = 0;
                FUN_4BE46();
                redraw = 1;
            }
        }
        if (input == dn_l || input == dn_r || input == dn_key) {
            FUN_071FF();
            if (first_shown_row + 9 < g_C09C) {
                if (first_shown_row + 14 < g_C09C)
                    first_shown_row += 5;
                else
                    first_shown_row++;
                FUN_4BE46();
                redraw = 1;
            }
        }
        for (i = 0; i < g_C09E; i++) {
            if (g_C0A0[i] == input) {
                FUN_071FF();
                g_9644 = g_C0B8[i];
                if (city_list[g_9644].size == 0) {
                    g_BD86 = city_list[g_9644].plane;
                    FUN_4E4C0(&g_BD8A, &g_BD88, city_list[g_9644].x,
                              city_list[g_9644].y, city_list[g_9644].plane);
                    g_9990 = 5;
                } else {
                    g_BD86 = city_list[g_9644].plane;
                    FUN_4E4C0(&g_BD8A, &g_BD88, city_list[g_9644].x,
                              city_list[g_9644].y, city_list[g_9644].plane);
                    g_9990 = 0;
                }
                done = 1;
                break;
            }
        }
        for (i = 0; i < g_C09E; i++) {
            if (-g_C0A0[i] == input) {
                FUN_071FF();
                g_C09A = first_shown_row;
                g_9644 = g_C0B8[i];
                if (city_list[g_9644].size == 0) {
                    FUN_5B593(0, -1, -1);
                    FUN_224B9(FUN_4B622, 1);
                    FUN_4B56E();
                    FUN_4BDE0();
                    FUN_4BE46();
                    FUN_4533A(first_shown_row, &count, units);
                    FUN_4B4E3();
                    redraw = 1;
                } else {
                    g_9990 = 8;
                    g_BFB6 = 1;
                    done = 1;
                }
                break;
            }
        }
        for (i = 0; i < g_C09E; i++) {
            if (g_C0A0[i] == sel) {
                g_C098 = i;
                break;
            }
        }
        if (done == 0 && redraw == 0) {
            FUN_4B622();
            FUN_06DC3();
            FUN_0726C(1);
        }
        redraw = 0;
    }
    FUN_1A147();
    FUN_22515();
    FUN_0B2A7();
    FUN_1E9D3();
    FUN_0F3DE(0, 0xFF);
    FUN_0F3BB(0, 0xDF);
    FUN_0F280();
}

void far FUN_4B4E3(void)
{
    int a;
    int b;
    int c;

    a = city_list[g_C0B8[g_C098]].x;
    b = city_list[g_C0B8[g_C098]].y;
    c = city_list[g_C0B8[g_C098]].plane;
    FUN_4F428(0x2A, 0xA2, 0x31, 0x21, c, a, b);
}

void far FUN_4B56E(void)
{
    g_C0B6 = FUN_07AD2(200);
    g_C0B8 = FUN_07B09(18);
    text_buf = FUN_07B09(80);
    g_BF9E = FUN_07B09(52);
    g_BF9C = FUN_07B09(52);
    minimap_picture = FUN_07D1E(g_998E, 0x99);
    g_9514 = FUN_08283("RELOAD", 0x15, g_998E);
    g_950E = FUN_08283("RELOAD", 0x16, g_998E);
    g_9512 = FUN_08283("ARMYLIST", 1, g_998E);
    g_9510 = FUN_08283("ARMYLIST", 2, g_998E);
}

void far FUN_4B622(void)
{
    int city;
    int n;
    int bld;
    int a;
    int b;
    char colors2[6];
    char colors[6];
    int i;
    int y;

    FUN_4BEE6();
    FUN_1278A();
    FUN_13913(0, 0, g_9514);
    if (first_shown_row == 0 && g_C09C > 9) {
        FUN_13D2C(g_9512, 1);
        FUN_13913(0xB, 0x1A, g_9512);
        FUN_13D2C(g_9512, 1);
        FUN_13913(0x12B, 0x1A, g_9512);
    } else if (g_C09C > 9) {
        FUN_13D2C(g_9512, 0);
        FUN_13913(0xB, 0x1A, g_9512);
        FUN_13D2C(g_9512, 0);
        FUN_13913(0x12B, 0x1A, g_9512);
    }
    if (g_C09C > 9 && (first_shown_row + 9 == g_C09C || num_shown_rows == g_C09C)) {
        FUN_13D2C(g_9510, 1);
        FUN_13913(0xB, 0x8B, g_9510);
        FUN_13D2C(g_9510, 1);
        FUN_13913(0x12B, 0x8B, g_9510);
    } else if (g_C09C > 9) {
        FUN_13D2C(g_9510, 0);
        FUN_13913(0xB, 0x8B, g_9510);
        FUN_13D2C(g_9510, 0);
        FUN_13913(0x12B, 0x8B, g_9510);
    }
    strcpy(text_buf, "The Cities Of ");
    strcat(text_buf, wizard_records[g_BD8C].name);
    for (i = 0; i < 5; i++)
        colors[i] = 0xED;
    FUN_0C6BD(4, colors);
    FUN_0CA11(0xA2, 5, text_buf);
    FUN_0CA11(0xA1, 5, text_buf);
    FUN_0CA11(0xA2, 4, text_buf);
    for (i = 0; i < 5; i++)
        colors[i] = 0xEE;
    FUN_0C6BD(4, colors);
    FUN_0CA11(0xA1, 3, text_buf);
    FUN_0CA11(0xA0, 4, text_buf);
    for (i = 0; i < 5; i++)
        colors[i] = 0xEF;
    FUN_0C6BD(4, colors);
    FUN_0CA11(0xA1, 4, text_buf);
    colors2[0] = 0xEC;
    colors2[1] = 0xB1;
    colors2[2] = 0xB2;
    colors2[3] = 0xB1;
    colors2[4] = 0xB0;
    FUN_0C6BD(4, colors2);
    FUN_0CA11(0xA0, 3, text_buf);
    FUN_0C62F(0xE7);
    colors[0] = 0xEC;
    colors[1] = 0x81;
    colors[2] = 0x81;
    FUN_0C6BD(1, colors);
    FUN_0C54E(1, 0xF, 0, 0);
    FUN_0CC63(0x20, 0x11, "Name");
    FUN_0CC63(0x58, 0x11, "Race");
    FUN_0CC63(0x88, 0x11, "Pop");
    FUN_0CC63(0x9A, 0x11, "Gold");
    FUN_0CC63(0xB0, 0x11, "Prd");
    FUN_0CC63(0xC5, 0x11, "Producing");
    FUN_0CC63(0x110, 0x11, "Time");
    itoa(wizard_records[g_BD8C].gold, text_buf, 10);
    strcat(text_buf, "GP");
    FUN_0CA11(0xF2, 0xAC, text_buf);
    itoa(wizard_records[g_BD8C].mana, text_buf, 10);
    strcat(text_buf, "MP");
    FUN_0CA11(0x114, 0xAC, text_buf);
    FUN_0C662(1);
    for (i = 0; i < num_shown_rows; i++) {
        city = g_C0B8[i];
        if (i == g_C098)
            FUN_0C62F(0xE7);
        else
            FUN_0C62F(0xE7);
        if (i == g_C098) {
            g_C0BE = 0;
            y = i * 14 + 0x19;
            FUN_0B89D(0x1E, y + 1, 0x51, y + 9, 0xF, 1);
            FUN_0B89D(0x56, y + 1, 0x82, y + 9, 0xF, 1);
            FUN_0B89D(0x87, y + 1, 0x96, y + 9, 0xF, 1);
            FUN_0B89D(0x9B, y + 1, 0xAA, y + 9, 0xF, 1);
            FUN_0B89D(0xAF, y + 1, 0xBE, y + 9, 0xF, 1);
            FUN_0B89D(0xC3, y + 1, 0x10E, y + 9, 0xF, 1);
            FUN_0B89D(0x113, y + 1, 0x121, y + 9, 0xF, 1);
        }
        FUN_0C863(0x1F, i * 14 + 0x1B, &city_list[city]);
        FUN_0CC63(0x57, i * 14 + 0x1B, race_types[city_list[city].race].name);
        FUN_0CA4C(0x94, i * 14 + 0x1B, city_list[city].population);
        FUN_0CA4C(0xA8, i * 14 + 0x1B, city_list[city].gold - city_list[city].maintenance);
        FUN_0CA4C(0xBC, i * 14 + 0x1B, city_list[city].production);
        bld = city_list[city].producing;
        if (bld >= 100) {
            n = bld - 100;
            strcpy(text_buf, unit_types[n].name);
        } else {
            FUN_08211(text_buf, 0, &building_data[bld]);
        }
        FUN_0CC63(0xC4, i * 14 + 0x1B, text_buf);
        a = FUN_42BB1(bld, city);
        b = FUN_42C28(a, city);
        FUN_0CA4C(0x11F, i * 14 + 0x1B, b);
    }
    if (g_C09C > 0) {
        city = g_C0B8[g_C098];
        FUN_0C62F(0xE7);
        colors[0] = 0xEC;
        colors[1] = 0x81;
        colors[2] = 0x81;
        FUN_0C6BD(1, colors);
        FUN_0C54E(1, 0xF, 0, 0);
        FUN_08211(text_buf, 0, &city_list[city]);
        FUN_10038(text_buf);
        FUN_0CC63(0x63, 0x9E, text_buf);
        FUN_3FC9A(city, g_BF9E, g_BF9C, &g_BF9A);
        n = g_BF9A;
        if (n > 8)
            n = 8;
        FUN_3E8CB(0x64, 0xA8, g_BF9E, g_BF9C, n);
        FUN_4B4E3();
    }
}

void far FUN_4BDE0(void)
{
    int i;

    g_C09C = 0;
    for (i = 0; i < g_BD94; i++) {
        if (city_list[i].owner == g_BD8C) {
            g_C0B6[g_C09C] = i;
            g_C09C++;
            if (city_list[i].producing == 0)
                city_list[i].producing = 2;
        }
    }
}

void far FUN_4BE46(void)
{
    int i;

    FUN_4BEE6();
    for (i = 0; i < num_shown_rows; i++)
        g_C0B8[i] = g_C0B6[i + first_shown_row];
}

void far FUN_4BE79(void)
{
    int i, x;
    int y, x2, y2;

    g_C09E = 0;
    FUN_4BEE6();
    for (i = 0; i < num_shown_rows; i++) {
        x = 30;
        y = i * 14 + 26;
        x2 = x + 0x103;
        y2 = y + 8;
        g_C0A0[g_C09E] = FUN_1DCC9(x, y, x2, y2, "", -1);
        g_C09E++;
    }
}

void far FUN_4BEE6(void)
{
    num_shown_rows = first_shown_row + 9;
    if (num_shown_rows > 9)
        num_shown_rows = 9;
    if (num_shown_rows > g_C09C)
        num_shown_rows = g_C09C;
}

