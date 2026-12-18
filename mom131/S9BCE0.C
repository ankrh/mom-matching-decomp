/*
   FUN_9D535: scans the unit table for a player's flagged units and returns the f_05 value of
   the best one's type (10 by default, or if a linked g_9136 record has bit 0 of f_2E set).
   FUN_9D6C2: calls FUN_0B250 on the box (0, 0)-(0x13F, g_C9D6 + g_C9DC), puts g_C9D0 and then
   g_9470 at x 0x36 (FUN_13A01, FUN_13913), and draws the FUN_9D9FC text panel.
   FUN_9D9FC: draws a text panel (a heading chosen by g_C97E, status lines by g_C582, values from
   g_C926, g_C976 and g_C97C, and a two-column list of g_938C names) and returns its bottom y.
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


