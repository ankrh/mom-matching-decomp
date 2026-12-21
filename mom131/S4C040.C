/*
 * FUN_4C040 runs the armies screen: sets up the unit grid and hero slots, then loops on input to scroll the list, select or inspect a unit or hero, open the info screen, or leave.
 * FUN_4C732 draws the armies screen: "The Armies Of " title, upkeep values, scroll arrows, the six hero slots, the unit grid with the selected unit framed, and the selected unit's name and enchantments.
 * FUN_4CDFE creates the armies screen's click regions: one per unit in the grid, one per grid row, and one per occupied hero slot.
 * FUN_4CFC9 maps an item index to a rectangle using row lengths and grid origins.
 * FUN_4D060 passes the selected record's first three fields to FUN_4F428 with a fixed rectangle.
 * FUN_4D0E7 searches successive groups for a record index and returns its position.
 * FUN_4D14B counts the current player's units and collects their distinct positions into groups.
 * FUN_4D256 groups matching records into an index list and counts them per row.
 * FUN_4D327 sets g_C0C6 to g_C0C8 plus six, capped at six and g_C0C4.
 * FUN_4D351 allocates the armies screen's work buffers, loads its ARMYLIST pictures and the portraits of the current player's six heroes, and sets minimap_picture.
 * FUN_4D509 draws text, splitting it into two lines with a hyphen if it does not fit.
 * FUN_4D5D0 maps an index to a 32 by 32 rectangle in a two-column grid.
 */
#include "MOM.H"
int g_C0BA;
char g_C0BC[2];
int g_C0BE;
int g_C0C0;
int *g_C0C2;
int g_C0C4;
int g_C0C6;
int g_C0C8;
int g_C0CA;
int g_C0CC;
int g_C0CE;
int g_C0D0;
int g_C0D2;
int g_C0D4;
int *g_C0D6;
int g_C0D8;
int *g_C0DA;
int *g_C0DC;
int g_C0DE;
int g_C0E0;
int g_C0E2;
int g_C0E4;
int g_C0E6;
char *g_C0E8[20];
int *g_C110;
char *g_C112;
signed char *g_C114;
char *g_C116;
char *g_C118;
char g_C11A[2];
void far FUN_4C040(void)
{
    int done, hover, upR, downR, upL, downL, upKey, downKey, ok, info, redraw;
    int x1, y1, x2, y2, first, esc;
    register int i, input;
    FUN_4D351();
    g_C0E0 = 0x4D;
    g_C0DE = 0x18;
    g_C0D4 = 0xC;
    g_C0D2 = 5;
    g_C0D0 = 5;
    g_C0CE = 0xA8;
    FUN_4D14B();
    g_C0C8 = 0;
    FUN_4D256();
    FUN_22515();
    FUN_224B9(FUN_4C732, 1);
    FUN_1FC82(1);
    first = 0;
    if (num_cur_group_units == 0)
        first = 1;
    FUN_4D060();
    g_C0E6 = FUN_9632E(g_BD8C);
    g_C0E4 = FUN_966A2(g_BD8C);
    g_C0E2 = FUN_96380(g_BD8C);
    FUN_138DC(g_9576);
    FUN_0F818();
    FUN_0F3DE(0, 0xF3);
    FUN_0F3BB(0, 0xFF);
    FUN_0F31B(0, 1);
    FUN_1A147();
    FUN_7B253();
    g_C0BA = 0;
    done = 0;
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        FUN_4CDFE();
        info = FUN_1DB79(0x111, 0xA3, "", g_9572, "I", -1);
        ok = FUN_1DB79(0x111, 0xB6, "", g_9570, "O", -1);
        esc = FUN_1DF57("\033");
        if (g_C0C8 == 0) {
            upKey = -1000;
            upR = -1000;
            upL = -1000;
        } else {
            upKey = FUN_1DF57("U");
            upR = FUN_1DB79(0xFA, 0x1A, "", g_9576, "", -1);
            upL = FUN_1DB79(0x3C, 0x1A, "", g_9576, "", -1);
        }
        if (g_C0C8 + 6 == g_C0C4 || g_C0C6 == g_C0C4) {
            downKey = -1000;
            downR = -1000;
            downL = -1000;
        } else {
            downKey = FUN_1DF57("D");
            downR = FUN_1DB79(0xFA, 0x8B, "", g_9574, "", -1);
            downL = FUN_1DB79(0x3C, 0x8B, "", g_9574, "", -1);
        }
        input = FUN_1FC38();
        hover = FUN_1BDB9();
        if (input == ok || input == esc) {
            FUN_071FF();
            done = 1;
            g_9990 = 5;
            FUN_485E0(g_BD8C);
            if (first == 1)
                num_cur_group_units = 0;
            else
                FUN_485E9(g_BD8C, &g_BD8A, &g_BD88, g_BD86, unit_list[g_BD8E].x, unit_list[g_BD8E].y);
        }
        if (input == info) {
            FUN_071FF();
            done = 1;
            g_C270 = -1;
            g_9990 = 9;
        }
        if (input == upR || input == upL || input == upKey) {
            FUN_071FF();
            if (g_C0C8 != 0) {
                g_C0C8--;
                FUN_4D256();
                redraw = 1;
            }
        }
        if (input == downR || input == downL || input == downKey) {
            FUN_071FF();
            if (g_C0C8 + 6 < g_C0C4) {
                g_C0C8++;
                FUN_4D256();
                redraw = 1;
            }
        }
        for (i = 0; i < g_C0CC; i++) {
            if (g_C0DC[i] == input) {
                FUN_071FF();
                g_BD8E = g_C110[i];
                g_BD86 = unit_list[g_BD8E].plane;
                FUN_485E9(g_BD8C, &g_BD8A, &g_BD88, g_BD86, unit_list[g_BD8E].x, unit_list[g_BD8E].y);
                if (g_9444 == 1)
                    g_9444 = 0;
                g_BD84 = unit_list[g_BD8E].x;
                g_BD82 = unit_list[g_BD8E].y;
                done = 1;
                g_9990 = 5;
                break;
            }
        }
        for (i = 0; i < g_C0CC; i++) {
            if (-g_C0DC[i] == input) {
                FUN_1A147();
                FUN_4CFC9(i, &x1, &y1, &x2, &y2);
                FUN_49323(g_C110[i], x1, y1, x2, y2);
                FUN_224B9(FUN_4C732, 1);
                FUN_4D351();
                FUN_4D14B();
                FUN_4D256();
                FUN_4D060();
                FUN_1FC82(1);
                g_C0E6 = FUN_9632E(g_BD8C);
                g_C0E4 = FUN_966A2(g_BD8C);
                g_C0E2 = FUN_96380(g_BD8C);
                FUN_1A147();
                FUN_7B253();
                redraw = 1;
                FUN_4D327();
                break;
            }
        }
        for (i = 0; i < g_C0CC; i++) {
            if (g_C0DC[i] == hover) {
                g_C0BA = i;
                break;
            }
        }
        for (i = 0; i < g_C0D8; i++) {
            if (g_C0DA[i] == hover) {
                g_C0BA = FUN_4D0E7(g_C0D6[i]);
                break;
            }
        }
        for (i = 0; i < g_C0D8; i++) {
            if (g_C0DA[i] == input) {
                FUN_071FF();
                g_BD8E = wizard_records[g_BD8C].heroes[i].unit_idx;
                g_BD86 = unit_list[g_BD8E].plane;
                FUN_485E9(g_BD8C, &g_BD8A, &g_BD88, g_BD86, unit_list[g_BD8E].x, unit_list[g_BD8E].y);
                if (g_9444 == 1)
                    g_9444 = 0;
                done = 1;
                g_9990 = 5;
                break;
            }
        }
        for (i = 0; i < g_C0D8; i++) {
            if (-g_C0DA[i] == input) {
                FUN_1A147();
                FUN_4D5D0(i, &x1, &y1, &x2, &y2);
                FUN_49323(g_C0D6[i], x1, y1, x2, y2);
                FUN_224B9(FUN_4C732, 1);
                FUN_4D351();
                FUN_4D14B();
                FUN_4D256();
                FUN_4D060();
                g_C0E6 = FUN_9632E(g_BD8C);
                g_C0E4 = FUN_966A2(g_BD8C);
                g_C0E2 = FUN_96380(g_BD8C);
                FUN_1A147();
                FUN_7B253();
                FUN_4D327();
                redraw = 1;
                break;
            }
        }
        if (done == 0 && redraw == 0) {
            FUN_4C732();
            FUN_06DC3();
            FUN_0726C(1);
        }
        redraw = 0;
    }
    FUN_0F3DE(0, 0xFF);
    FUN_0F3BB(0, 0xDF);
    FUN_0F280();
    FUN_22515();
    FUN_1A147();
    FUN_0B2A7();
    FUN_1E9D3();
}

void far FUN_4C732(void)
{
    int j, x1, y1, x2, y2, k, type, count, unit, slot, race;
    char c2[6], c1[6];
    register int i, n;
    FUN_4D327();
    FUN_1278A();
    FUN_1295D();
    strcpy(text_buf, "The Armies Of ");
    strcat(text_buf, wizard_records[g_BD8C].name);
    for (i = 0; i < 5; i++)
        c1[i] = 0xED;
    FUN_0C6BD(4, c1);
    FUN_0CA11(0xA2, 9, text_buf);
    FUN_0CA11(0xA1, 9, text_buf);
    FUN_0CA11(0xA2, 8, text_buf);
    for (i = 0; i < 5; i++)
        c1[i] = 0xEE;
    FUN_0C6BD(4, c1);
    FUN_0CA11(0xA1, 7, text_buf);
    FUN_0CA11(0xA0, 8, text_buf);
    for (i = 0; i < 5; i++)
        c1[i] = 0xEF;
    FUN_0C6BD(4, c1);
    FUN_0CA11(0xA1, 8, text_buf);
    c2[0] = 0xEC;
    c2[1] = 0xB1;
    c2[2] = 0xB2;
    c2[3] = 0xB1;
    c2[4] = 0xB0;
    FUN_0C6BD(4, c2);
    FUN_0CA11(0xA0, 7, text_buf);
    FUN_0C62F(0xE7);
    c2[0] = 0xEC;
    c2[1] = 0x81;
    c2[2] = 0x81;
    FUN_0C6BD(1, c2);
    FUN_0C54E(1, 0xF, 0, 0);
    FUN_0CA82(0x2D, 0xAD, g_C0E6);
    FUN_0CA82(0x2D, 0xB7, g_C0E4);
    FUN_0CA82(0x2D, 0xC0, g_C0E2);
    FUN_0CA11(0x1E, 0xA2, "UPKEEP");
    FUN_13D2C(g_9576, (g_C0C8 == 0 && g_C0C4 > 6) ?
        (FUN_13D2C(g_9576, 1), FUN_13913(0xFA, 0x1A, g_9576), 1) :
        (FUN_13D2C(g_9576, 0), FUN_13913(0xFA, 0x1A, g_9576), 0));
    FUN_13913(0x3C, 0x1A, g_9576);
    FUN_13D2C(g_9574, (g_C0C4 > 6 && (g_C0C8 + 6 == g_C0C4 || g_C0C6 == g_C0C4)) ?
        (FUN_13D2C(g_9574, 1), FUN_13913(0xFA, 0x8B, g_9574), 1) :
        (FUN_13D2C(g_9574, 0), FUN_13913(0xFA, 0x8B, g_9574), 0));
    FUN_13913(0x3C, 0x8B, g_9574);
    FUN_13913(0x111, 0xA3, g_9572);
    FUN_13913(0x111, 0xB6, g_9570);
    if (g_C0C4 <= 6) {
        help_regions[12].help_entry = -1;
        help_regions[13].help_entry = -1;
        g_BC06 = -1;
        help_regions[15].help_entry = -1;
    }
    unit = g_C110[g_C0BA];
    FUN_0C62F(0xF0);
    for (i = 0; i < 6; i++) {
        slot = wizard_records[g_BD8C].heroes[i].unit_idx;
        if (slot > -1 && unit_list[slot].owner != -1) {
            FUN_4D5D0(i, &x1, &y1, &x2, &y2);
            FUN_13913(x1, y1, g_95F4[i]);
            c2[0] = 0xEC;
            c2[1] = 0x81;
            c2[2] = 0x81;
            FUN_0C6BD(0, c2);
            FUN_0C54E(0, 0xF, 0, 0);
            FUN_0C63A(0);
            FUN_0C662(1);
            FUN_0CA11(x1 + 0xF, y1 + 0x25, wizard_records[g_BD8C].heroes[i].name);
            help_regions[i + 6].help_entry = -1;
        } else {
            help_regions[i + 6].help_entry = 0xF3;
        }
    }
    FUN_0C62F(0xE7);
    k = 0;
    for (i = 0; i < g_C0C6; i++) {
        for (j = 0; j < g_C114[i]; j++) {
            x1 = g_C0E0 + j * 18;
            y1 = g_C0DE + i * 22;
            if (k == g_C0BA)
                FUN_0B89D(x1 + 1, y1 + 2, x1 + 0x13, y1 + 0x10, 0xF, 1);
            FUN_49959(x1, y1, g_C110[k], 1);
            k++;
        }
    }
    FUN_49897();
    if (g_C0C4 > 0) {
        type = unit_list[unit].unit_type;
        n = unit_list[unit].hero_idx;
        if (n != -1) {
            strcpy(text_buf, wizard_records[g_BD8C].heroes[unit_list[unit].hero_idx].name);
        } else if (unit_types[type].immunities & 0x8000) {
            race = unit_types[type].race;
            if (race >= 15)
                strcpy(text_buf, g_1EE4[race - 21]);
            else
                strcpy(text_buf, race_types[race].name);
            strcat(text_buf, " ");
            strcat(text_buf, unit_types[type].name);
        } else {
            strcpy(text_buf, unit_types[type].name);
        }
        FUN_0C62F(0xE7);
        c2[0] = 0xEC;
        c2[1] = 0x81;
        c2[2] = 0x81;
        FUN_0C6BD(1, c2);
        FUN_0C54E(1, 0xF, 0, 0);
        FUN_10038(text_buf);
        FUN_0CA11(0xBC, 0xA1, text_buf);
        FUN_6A390(unit, g_C0E8, &count);
        if (count > 0) {
            FUN_0C54E(1, 0xF, 0, 0);
            n = count;
            if (n > 4)
                n = 4;
            for (i = 0; i < n; i++) {
                if (n < 4)
                    FUN_0CC63(0x90, i * 7 + 0xAC, g_C0E8[i]);
                else
                    FUN_0CC63(0x90, i * 6 + 0xAC, g_C0E8[i]);
            }
        }
        FUN_0C62F(0);
        FUN_4D060();
    }
}

void far FUN_4CDFE(void)
{
    int x1, y1, x2, y2, slot;
    register int i, j;
    g_C0CC = 0;
    FUN_4D327();
    for (i = 0; i < g_C0C6; i++) {
        for (j = 0; j < g_C114[i]; j++) {
            x1 = g_C0E0 + j * 18 + 1;
            y1 = g_C0DE + i * 22 + 1;
            x2 = x1 + 18;
            y2 = y1 + 15;
            g_C0DC[g_C0CC] = FUN_1DCC9(x1, y1, x2, y2, "", -1);
            g_C0CC++;
        }
    }
    g_C0C0 = 0;
    for (i = 0; i < g_C0C6; i++) {
        x1 = g_C0E0 + 1;
        y1 = g_C0DE + i * 22 + 1;
        x2 = x1 + 0xA2;
        y2 = y1 + 15;
        g_C0C2[g_C0C0] = FUN_1DCC9(x1, y1, x2, y2, "", -1);
        g_C0C0++;
    }
    g_C0D8 = 6;
    for (i = 0; i < 6; i++) {
        slot = wizard_records[g_BD8C].heroes[i].unit_idx;
        if (slot > -1 && unit_list[slot].owner != -1) {
            FUN_4D5D0(i, &x1, &y1, &x2, &y2);
            g_C0DA[i] = FUN_1DCC9(x1, y1, x2, y2, "", -1);
            g_C0D6[i] = wizard_records[g_BD8C].heroes[i].unit_idx;
        } else {
            g_C0DA[i] = -1000;
            g_C0D6[i] = -1;
        }
    }
}

void far FUN_4CFC9(int n, int *x1, int *y1, int *x2, int *y2)
{
    int done, column;
    register int total, row;
    row = 0;
    total = g_C114[row];
    done = 0;
    while (!done) {
        if (total > n) {
            total = total - g_C114[row];
            column = n - total;
            total = column;
            *x1 = g_C0E0 + total * 18 - 1;
            *y1 = g_C0DE + row * 22 - 1;
            *x2 = *x1 + 18;
            *y2 = *y1 + 16;
            done = 1;
        } else {
            row++;
            total += g_C114[row];
        }
    }
}

void far FUN_4D060(void)
{
    int a, b, c;
    a = unit_list[g_C110[g_C0BA]].x;
    b = unit_list[g_C110[g_C0BA]].y;
    c = unit_list[g_C110[g_C0BA]].plane;
    FUN_4F428(0x56, 0xa4, 0x31, 0x21, c, a, b);
}

int far FUN_4D0E7(int value)
{
    int result, started;
    register int i, found;
    started = 0;
    found = 0;
    while (!found) {
        for (i = 0; i < g_C0CC; i++) {
            if (g_C110[i] == value) {
                result = i;
                found = 1;
                break;
            }
        }
        if (!found) {
            if (!started) {
                g_C0C8 = 0;
                started = 1;
            } else {
                g_C0C8++;
            }
            FUN_4D256();
        }
    }
    return result;
}

void far FUN_4D14B(void)
{
    register int j, found, i;
    g_C0CA = 0;
    g_C0C4 = 0;
    for (i = 0; i < g_BD92; i++) {
        if (unit_list[i].owner == g_BD8C) {
            g_C0CA++;
            found = -1;
            for (j = 0; j < g_C0C4; j++) {
                if (unit_list[i].x == g_C118[j] &&
                    unit_list[i].y == g_C116[j] &&
                    (unit_list[i].plane == g_C112[j] || unit_list[i].in_tower == 1)) {
                    found = 1;
                    break;
                }
            }
            if (found == -1) {
                g_C118[g_C0C4] = unit_list[i].x;
                g_C116[g_C0C4] = unit_list[i].y;
                g_C112[g_C0C4] = unit_list[i].plane;
                g_C0C4++;
            }
        }
    }
}

void far FUN_4D256(void)
{
    int count;
    register int i, j;
    FUN_4D327();
    count = 0;
    for (i = 0; i < g_C0C6; i++) {
        g_C114[i] = 0;
        for (j = 0; j < g_BD92; j++) {
            if (unit_list[j].owner == g_BD8C &&
                unit_list[j].x == g_C118[i + g_C0C8] &&
                unit_list[j].y == g_C116[i + g_C0C8] &&
                unit_list[j].plane == g_C112[i + g_C0C8]) {
                g_C110[count++] = j;
                g_C114[i] = g_C114[i] + 1;
            }
        }
    }
}

void far FUN_4D327(void)
{
    g_C0C6 = g_C0C8 + 6;
    if (g_C0C6 > 6)
        g_C0C6 = 6;
    if (g_C0C6 > g_C0C4)
        g_C0C6 = g_C0C4;
}

void far FUN_4D351(void)
{
    register int i, unit;
    g_C118 = FUN_07AD2(1000);
    g_C116 = FUN_07B09(1000);
    g_C112 = FUN_07B09(1000);
    g_C114 = FUN_07B09(0x36);
    g_C110 = FUN_07B09(0x6C);
    text_buf = FUN_07B09(100);
    for (i = 0; i < 20; i++)
        g_C0E8[i] = FUN_07B09(20);
    g_C0DC = FUN_07B09(0x6C);
    g_C0DA = FUN_07B09(12);
    g_C0D6 = FUN_07B09(12);
    g_C0C2 = FUN_07B09(12);
    FUN_1278A();
    g_9578[0] = FUN_08266("ARMYLIST", 0, g_998E);
    FUN_13913(0, 0, g_9578[0]);
    FUN_1291A();
    g_9576 = FUN_08266("ARMYLIST", 1, g_998E);
    g_9574 = FUN_08283("ARMYLIST", 2, g_998E);
    g_9572 = FUN_08283("ARMYLIST", 3, g_998E);
    g_9570 = FUN_08283("ARMYLIST", 4, g_998E);
    for (i = 0; i < 6; i++) {
        unit = wizard_records[g_BD8C].heroes[i].unit_idx;
        if (unit > -1 && unit_list[unit].owner != -1)
            g_95F4[i] = FUN_08283("PORTRAIT", unit_types[unit_list[unit].unit_type].building_1_or_portrait, g_998E);
    }
    minimap_picture = FUN_07E1C(g_998E, 0x99);
}

void far FUN_4D509(int x, int y, int w, int dy, int align, char *s)
{
    int width, remaining;
    char buf[12];
    register int i, half;
    width = FUN_0ED06(w, s, align);
    if (width < 1) {
        half = strlen(s) / 2;
        remaining = strlen(s) - half;
        for (i = 0; i < half; i++)
            buf[i] = s[i];
        buf[half] = '-';
        buf[half + 1] = 0;
        FUN_0E3D1(x, y, w, buf, align);
        for (i = 0; i < remaining; i++)
            buf[i] = s[half + i];
        buf[remaining] = 0;
        FUN_0E3D1(x, y + dy, w, buf, align);
    } else {
        FUN_0E3D1(x, y, w, s, align);
    }
}

void far FUN_4D5D0(int n, int *x1, int *y1, int *x2, int *y2)
{
    *x1 = g_C0D4 + (n % 2) * 265;
    *y1 = g_C0D2 + (n / 2) * 51;
    *x2 = *x1 + 32;
    *y2 = *y1 + 32;
}

