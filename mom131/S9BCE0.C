/*
   FUN_9D535: scans the unit table for a player's flagged units and returns the f_05 value of
   the best one's type (10 by default, or if a linked g_9136 record has bit 0 of f_2E set).
   FUN_9D6C2: calls FUN_0B250 on the box (0, 0)-(0x13F, g_C9D6 + g_C9DC), puts g_C9D0 and then
   g_9470 at x 0x36 (FUN_13A01, FUN_13913), and draws the FUN_9D9FC text panel.
   FUN_9D71C: loads the g_C9D0 picture chosen by g_C97E, g_9284 and g_C586, shows the panel for
   up to 400 input polls or until clicked, and on a confirmed g_5F80/g_5F82 key (picture 9 only)
   pays g_9CBC[g_9286].f_13 + 1 from g_9ECA[0].f_24 and g_C926, adding g_938C f_2C / 10 to g_C976.
   FUN_9D9FC: draws a text panel (a heading chosen by g_C97E, status lines by g_C582, values from
   g_C926, g_C976 and g_C97C, and a two-column list of g_938C names) and returns its bottom y.
   FUN_9DF98: for a g_9CBC record with f_12 5, returns the sum of f_14 rolls of FUN_0FFA8(10);
   otherwise its f_14 share, among the g_BD94 records of the same f_12, of g_9ECA[f_12].f_356.
   FUN_9E087: returns 0x29A on a 1 in 2 roll, no free g_9CC0 record or FUN_451E0 giving g_9286;
   else sets f_34 4 on f_35 5 units and fills the record with their two top races (by g_01A6).
 */
#include "MOM.H"

/* placeholder */
void far FUN_9BCE0(int a, int b, int c, int d)
{
}
int far FUN_9D535(int player)
{
    int i;
    int j;
    int result;
    int best;
    int value;
    int unit;

    best = -1;
    result = 10;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 == player &&
            ((g_922A[i].f_1E & 8) || (g_922A[i].f_1C & 0x80))) {
            value = g_922A[i].f_0A + 100;
            if (value > best && g_9EC2[g_922A[i].f_30].f_05 > 0x22) {
                best = value;
                result = g_9EC2[g_922A[i].f_30].f_05;
            }
        } else if (best < 10 && player < 6 && g_9EC2[g_922A[i].f_30].f_06 > -1) {
            for (j = 0; j < 3; j++) {
                unit = (&g_9EF8[player].f_58[g_9EC2[g_922A[i].f_30].f_06].f_00)[j];
                if (unit > -1 && (g_9136[unit].f_2E & 1)) {
                    best = 10;
                    result = 10;
                }
            }
        }
    }
    return result;
}

void far FUN_9D6C2(void)
{
    FUN_1295D();
    FUN_0B250(0, 0, 0x13F, g_C9D6 + g_C9DC);
    FUN_13A01(0x36, g_C9DC, g_C9D0);
    FUN_0B2A7();
    FUN_13913(0x36, g_C9DC + g_C9D6, g_9470);
    FUN_9D9FC();
}
#pragma option -a

void far FUN_9D71C(void)
{
    int result;
    int done;
    int skip;
    int key1;
    int key2;
    int flag;
    register int i;
    register int input;

    flag = 0;
    if (g_C97E == 4) {
        g_C9D0 = FUN_08283(g_5F74, 11, g_998E);
    } else if (g_9284 == 1) {
        if (g_C97E == 1 || g_C97E == 5 || g_C97E == 6) {
            if (g_C586 == 0) {
                g_C9D0 = FUN_08283(g_5F74, 9, g_998E);
                flag = 1;
            } else {
                g_C9D0 = FUN_08283(g_5F74, 10, g_998E);
            }
        } else {
            if (g_C586 == 0) {
                g_C9D0 = FUN_08283(g_5F74, 10, g_998E);
            } else {
                g_C9D0 = FUN_08283(g_5F74, 9, g_998E);
            }
        }
    } else {
        if (g_C97E == 1 || g_C97E == 5 || g_C97E == 6) {
            g_C9D0 = FUN_08283(g_5F74, 10, g_998E);
        } else {
            g_C9D0 = FUN_08283(g_5F74, 11, g_998E);
        }
    }
    g_9470 = FUN_08283(g_5F7B, 1, g_998E);
    FUN_1278A();
    g_C9D6 = FUN_9D9FC();
    g_C9DC = (0xC7 - (g_C9D6 + 0x16)) / 2;
    FUN_1E9D3();
    FUN_1278A();
    FUN_9D6C2();
    g_9C8E = 3;
    FUN_06DC3();
    g_9C8E = 0;
    FUN_127E3();
    FUN_224B9(0x2A, 0x3D8, 1);
    done = 0;
    key1 = FUN_1DF57(g_5F80);
    key2 = FUN_1DF57(g_5F82);
    skip = FUN_1DCC9(0, 0, 0x13F, 0xC7, g_5F84, -1);
    for (i = 0; i < 400 && done == 0; i++) {
        input = FUN_1FC38();
        if (input == skip) {
            done = 1;
        }
        if ((input == key1 || input == key2) && g_C974 == 0 && flag == 1) {
            result = FUN_9FACE(g_5EA6);
            if (result == 0) {
                g_C974 = 1;
                g_9ECA[0].f_24 -= g_9CBC[g_9286].f_13 + 1;
                g_C926 -= g_9CBC[g_9286].f_13 + 1;
                for (i = 3; i < 0x24; i++) {
                    if (g_9CBC[g_9286].f_1F[i] > -1) {
                        g_C976 += g_938C[i].f_2C / 10;
                    }
                }
                FUN_40478(0, g_C976);
                g_C9D6 = FUN_9D9FC();
                g_C9DC = (0xC7 - (g_C9D6 + 0x16)) / 2;
            }
            FUN_1E9D3();
            skip = FUN_1DCC9(0, 0, 0x13F, 0xC7, g_5F84, -1);
        }
        if (done == 0) {
            FUN_1278A();
            FUN_9D6C2();
            FUN_06DC3();
        }
    }
    FUN_22515();
    FUN_07CF0(g_998E);
}
int far FUN_9D9FC(void)
{
    int width;
    char color4[5];
    char color1[5];
    char num[20];
    char buf[150];
    int i;
    int y;

    g_C9D4 = 0;
    for (i = 0; i < 5; i++) {
        color4[i] = 0x2F;
    }
    for (i = 0; i < 5; i++) {
        color1[i] = 0x37;
    }
    color1[0] = 0xF7;
    color4[0] = 0xF5;
    y = 0x5C;
    FUN_0C6BD(4, color4);
    switch (g_C97E) {
    case 1:
        FUN_08C3F(g_5F86, 0, buf, 5, 1, 150);
        FUN_0CA11(0xA0, g_C9DC + 0x19, buf);
        break;
    case 2:
        FUN_08C3F(g_5F86, 0, buf, 6, 1, 150);
        FUN_0CA11(0xA0, g_C9DC + 0x19, buf);
        break;
    case 3:
        FUN_08C3F(g_5F86, 0, buf, 7, 1, 150);
        FUN_0CA11(0xA0, g_C9DC + 0x19, buf);
        if (g_C7FC[0] != 0) {
            FUN_0C6BD(1, color1);
            FUN_0C662(2);
            FUN_0E3D1(0x4B, y + g_C9DC, 0xAF, g_C7FC, 0);
            y += FUN_0ECA8(0xAF, g_C7FC, 0) + 2;
        }
        break;
    case 4:
        FUN_08C3F(g_5F86, 0, buf, 8, 1, 150);
        FUN_0CA11(0xA0, g_C9DC + 0x19, buf);
        break;
    case 5:
        FUN_08C3F(g_5F86, 0, buf, 9, 1, 150);
        FUN_0CA11(0xA0, g_C9DC + 0x19, buf);
        break;
    case 12:
        FUN_08211(g_C7FC, 0, (struct s_912C far *)&g_9CBC[g_9286]);
        FUN_065FE(g_C7FC, g_5F8E);
        FUN_0CA11(0xA0, g_C9DC + 0x19, g_C7FC);
        break;
    case 6:
        FUN_08C3F(g_5F86, 0, buf, 5, 1, 150);
        FUN_0CA11(0xA0, g_C9DC + 0x19, buf);
        break;
    case 7:
        FUN_08C3F(g_5F86, 0, buf, 6, 1, 150);
        FUN_0CA11(0xA0, g_C9DC + 0x19, buf);
        break;
    }
    if (g_C582 == 0x29A) {
        FUN_0C6BD(1, color1);
        FUN_08C3F(g_5F86, 0, buf, 10, 1, 150);
        FUN_0E3D1(0x4B, y + g_C9DC, 0xAF, buf, 2);
        y += FUN_0ECA8(0xAF, buf, 2) + 2;
    }
    if (g_C582 == 0x29C) {
        FUN_0C6BD(1, color1);
        FUN_08211(buf, 0, (struct s_912C far *)&g_9CBC[g_9286]);
        FUN_065FE(buf, g_5FA2);
        FUN_0E3D1(0x4B, y + g_C9DC, 0xAF, buf, 2);
        y += FUN_0ECA8(0xAF, buf, 2) + 2;
    }
    if (g_C582 == 0x29B) {
        FUN_08211(buf, 0, (struct s_912C far *)&g_9CBC[g_9286]);
        FUN_065FE(buf, g_5FBD);
        FUN_0E3D1(0x4B, y + g_C9DC, 0xAF, buf, 2);
        y += FUN_0ECA8(0xAF, buf, 2) + 2;
    }
    if (g_C926 != 0) {
        FUN_0C6BD(1, color1);
        FUN_06637(buf, g_5FD4);
        FUN_065FE(buf, g_C926 < 0 ? g_5FDE : g_5FE4);
        FUN_05CD0(FUN_02CC8(g_C926), num, 10);
        FUN_065FE(buf, num);
        FUN_065FE(buf, g_5FEC);
        FUN_0CA11(0xA0, y + g_C9DC, buf);
        y += 9;
    }
    if (g_C976 > 0) {
        FUN_0C6BD(1, color1);
        FUN_0C662(2);
        FUN_05CD0(g_C976, num, 10);
        FUN_06637(buf, num);
        FUN_065FE(buf, g_5FF3);
        FUN_0CA11(0xA0, y + g_C9DC, buf);
        y += 9;
    }
    if (g_C974 == 1) {
        FUN_0C6BD(1, color1);
        FUN_0C662(2);
        FUN_0CA11(0xA0, y + g_C9DC, g_600D);
        y += 7;
        y += 2;
    } else {
        if (g_C97C > 0) {
            FUN_0C6BD(1, color1);
            FUN_0C662(2);
            FUN_05CD0(g_C97C, num, 10);
            FUN_06637(buf, num);
            FUN_065FE(buf, g_6034);
            FUN_0CA11(0xA0, y + g_C9DC, buf);
            y += 7;
            y += 2;
        }
        if (g_C978 > 0) {
            FUN_0C6BD(4, color4);
            FUN_0CA11(0xA0, y + g_C9DC, g_6052);
            y += 11;
            FUN_0C6BD(1, color1);
            FUN_0C662(2);
            g_C9D8 = y;
            for (i = 0; i < g_C978; i++) {
                if (g_C97A[i] > 0) {
                    width = FUN_0C863(i % 2 * 90 + 0x4B, y + g_C9DC, &g_938C[g_C97A[i]]);
                }
                if (i % 2 == 1) {
                    y += 7;
                }
            }
            y += 2;
        }
        if (g_C9D4 > y) {
            y = g_C9D4;
        }
    }
    return y;
}
int far FUN_9DF98(int city)
{
    int result;
    int total;
    int i;

    result = 0;
    if (g_9CBC[city].f_12 == 5) {
        for (i = 0; i < g_9CBC[city].f_14; i++) {
            result += FUN_0FFA8(10);
        }
    } else {
        total = 0;
        for (i = 0; i < g_BD94; i++) {
            if (g_9CBC[i].f_12 == g_9CBC[city].f_12) {
                total += g_9CBC[i].f_14;
            }
        }
        result = (long)g_9CBC[city].f_14 * g_9ECA[g_9CBC[city].f_12].f_356 / total;
    }
    return result;
}
int far FUN_9E087(void)
{
    int count1;
    int count2;
    int race1;
    int race2;
    int found;
    int race;
    int slot;
    int i;

    slot = -1;
    for (i = 0; i < 0x66 && slot == -1; i++) {
        if (g_9CC0[i].f_03 == 0) {
            slot = i;
        }
    }
    race1 = 0;
    race2 = 0;
    count1 = 0;
    count2 = 0;
    if (FUN_0FFA8(2) == 1 || slot == -1 ||
        FUN_451E0(g_9CBC[g_9286].f_12) == g_9286) {
        return 0x29A;
    } else {
        FUN_3E4F9(g_9286, 5);
        FUN_3E82A(g_9286);
        found = 0;
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == 5) {
                g_922A[i].f_34 = 4;
                race = g_9EC2[g_922A[i].f_30].f_05;
                if (race1 == race) {
                    count1++;
                } else if (race2 == race) {
                    count2++;
                } else if (found == 0) {
                    race1 = race;
                    count1 = 1;
                    found = 1;
                } else if (found == 1) {
                    found = 2;
                    if (g_01A6[race].f_00 < g_01A6[race1].f_00) {
                        race2 = race;
                        count2 = 1;
                    } else {
                        race2 = race1;
                        count2 = count1;
                        race1 = race;
                        count1 = 1;
                    }
                } else if (g_01A6[race].f_00 > g_01A6[race1].f_00) {
                    race2 = race1;
                    count2 = count1;
                    race1 = race;
                    count1 = 1;
                } else if (g_01A6[race].f_00 > g_01A6[race2].f_00) {
                    race2 = race;
                    count2 = 1;
                }
            }
        }
        g_9CC0[slot].f_05 = race1;
        g_9CC0[slot].f_07 = race2;
        g_9CC0[slot].f_06 = count1 * 0x11;
        g_9CC0[slot].f_08 = count2 * 0x11;
        g_9CC0[slot].f_00 = g_C480;
        g_9CC0[slot].f_01 = g_C47E;
        g_9CC0[slot].f_02 = g_C47C;
        g_9CC0[slot].f_03 = 1;
        g_9CC0[slot].f_04 = 9;
        g_9CC0[slot].f_0A = g_C976;
        g_9CC0[slot].f_0C = 0;
        g_9CC0[slot].f_0E = 0;
        g_9CC0[slot].f_0F = 0;
        g_9CC0[slot].f_10 = 0;
        g_9CC0[slot].f_12 = 0;
        g_9CC0[slot].f_14 = 0;
        g_9CC0[slot].f_16 = 0;
    }
    return 0x29C;
}



