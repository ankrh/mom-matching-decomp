/*
 * FUN_90C20: scans the 6x40 grid g_A12E and appends to out[g_C926++] each selected cell's
 *            record number (i*40+j+1), negated for kind 2, choosing cells by mode 0/1/2.
 * FUN_90D4E: appends to out[g_C926++] the record numbers row*40+j+1 (j = 0..39) whose
 *            g_912C f_18 is not 1.
 * FUN_90DA1: for each of the g_C926 entries of g_C910, tallies into g_C916..g_C920 the
 *            g_912C f_16 (if g_BDBA is 1) or f_17 value (0..5) of its FUN_02CC8 record.
 * FUN_91158: sets g_9EF8[p].f_28 from FUN_9801A, clamps f_2B*f_26/100 - FUN_966A2 + f_22E
 *            to 0..f_28, and returns FUN_9807C(p, arg, 0) divided by it (999 if it is 0).
 * FUN_917E0: draws up to six rows of rec.f_10 units (rec.f_1C of them): a bar of value/g_C90A
 *            segments, the unit's name and its value; blanks the unused rows.
 * FUN_91CB6: like FUN_917E0 for column p: a bar of f_1A (p < 19) or FUN_9807C value against
 *            g_C90A (p <= 19) or a FUN_84EAD/g_A126 limit (p > 19), none for some unit kinds.
 * FUN_921A7: draws at (x, y) the g_946E picture, g_9454[11]/[10] if more records lie before or
 *            after g_C924, then records g_C8FA[g_C924] and [g_C924 + 1] with FUN_917E0.
 * FUN_923B5: like FUN_921A7 but draws the two records with FUN_91CB6 for column p in g_CA34.
 */
#include "MOM.H"

void far FUN_90C20(int mode, int far *out)
{
    register int i;
    register int j;
    register int kind;
    int n;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 40; j++) {
            kind = 0;
            n = i * 40 + j + 1;
            switch (mode) {
            case 0:
                if (g_A12E[i][j] == 2 && g_912C[n].f_18 > -1 && g_912C[n].f_18 != 5)
                    kind = 1;
                break;
            case 1:
                if (g_A12E[i][j] == 2 && g_912C[n].f_18 != 1 && g_912C[n].f_18 != 5)
                    kind = 1;
                break;
            case 2:
                if (g_A12E[i][j] > 0) {
                    if (g_A12E[i][j] == 2)
                        kind = 1;
                    else
                        kind = 2;
                }
                break;
            }
            if (kind > 0) {
                if (kind == 1)
                    out[g_C926] = n;
                else
                    out[g_C926] = -n;
                g_C926++;
            }
        }
    }
}

void far FUN_90D4E(int far *out, int row)
{
    register int j;
    register int n;
    int i;
    int kind;

    i = row;
    for (j = 0; j < 40; j++) {
        kind = 0;
        n = i * 40 + j + 1;
        if (g_912C[n].f_18 != 1) {
            out[g_C926] = n;
            g_C926++;
        }
    }
}

void far FUN_90DA1(void)
{
    register int i;

    if (g_BDBA == 1) {
        for (i = 0; i < g_C926; i++) {
            switch (g_912C[FUN_02CC8(g_C910[i])].f_16) {
            case 1:
                g_C920++;
                break;
            case 0:
                g_C91E++;
                break;
            case 3:
                g_C91C++;
                break;
            case 2:
                g_C918++;
                break;
            case 4:
                g_C91A++;
                break;
            case 5:
                g_C916++;
                break;
            default:
                break;
            }
        }
    } else {
        for (i = 0; i < g_C926; i++) {
            switch (g_912C[FUN_02CC8(g_C910[i])].f_17) {
            case 5:
                g_C920++;
                break;
            case 2:
                g_C91E++;
                break;
            case 4:
                g_C91C++;
                break;
            case 3:
                g_C918++;
                break;
            case 0:
                g_C91A++;
                break;
            case 1:
                g_C916++;
                break;
            }
        }
    }
}

int far FUN_91158(int p, int arg)
{
    register int i;
    register int d;
    int total;
    int net;

    i = p;
    g_9EF8[i].f_28 = FUN_9801A(i);
    net = g_9ECA[i].f_2B * g_9ECA[i].f_26 / 100 - FUN_966A2(i);
    if (net + g_9EF8[i].f_22E > g_9EF8[i].f_28)
        d = g_9EF8[i].f_28;
    else if (net + g_9EF8[i].f_22E > 0)
        d = net + g_9EF8[i].f_22E;
    else
        d = 0;
    total = FUN_9807C(i, arg, 0);
    if (d == 0)
        return 999;
    else
        return total / d;
}

void far FUN_917E0(struct s_C8FA rec, int color)
{
    register int i;
    register int j;
    char marks[5];
    int unit;
    int val;
    int limit;
    int bars;
    int w;
    char num[10];
    char name[20];

    FUN_13BBB(g_9452, color);
    for (i = 0; i < 6; i++) {
        if (rec.f_1C > i) {
            marks[0] = 0xB8;
            for (j = 1; j < 5; j++)
                marks[j] = 0xBB;
            FUN_0C6BD(1, marks);
            unit = rec.f_10[i];
            val = FUN_02CC8(unit) == g_9F1C ? g_9F18 : FUN_9807C(0, FUN_02CC8(unit), 0);
            if (g_C90A == 0)
                bars = 40;
            else
                bars = val / g_C90A;
            if (bars > 40)
                bars = 40;
            if (bars < 1) {
                bars = 1;
                limit = g_9F1E > g_A126 ? g_A126 : g_9F1E;
                if (limit >= val) {
                    if (g_912C[FUN_02CC8(unit)].f_15 == 11) {
                        w = FUN_0E26A("XXXXXXX");
                        FUN_15896(9, i * 22 + 7, w + 12, i * 22 + 12, color);
                        FUN_0D8F9(9, i * 22 + 7, "XXXXXXX", color);
                    } else {
                        w = FUN_0E26A("YYYYYYY");
                        FUN_15896(9, i * 22 + 7, w + 12, i * 22 + 12, color);
                        FUN_0D8F9(9, i * 22 + 7, "YYYYYYY", color);
                    }
                }
                FUN_15896(0, i * 22 + 7, 8, i * 22 + 12, color);
                FUN_15438(1, i * 22 + 7, color, g_C8FE[g_912C[FUN_02CC8(unit)].f_17]);
            } else {
                if (bars < 20) {
                    FUN_15896(0, i * 22 + 7, bars * 6 + 3, i * 22 + 12, color);
                } else {
                    FUN_15896(0, i * 22 + 7, 0x79, i * 22 + 12, color);
                    FUN_15896(0, i * 22 + 13, (bars - 20) * 6 + 3, i * 22 + 19, color);
                }
                for (j = 0; j < bars; j++) {
                    if (j < 20)
                        FUN_15438(j * 6 + 1, i * 22 + 7, color,
                                  g_C8FE[g_912C[FUN_02CC8(unit)].f_17]);
                    else
                        FUN_15438(j % 20 * 6 + 1, i * 22 + 13, color,
                                  g_C8FE[g_912C[FUN_02CC8(unit)].f_17]);
                }
            }
            if (FUN_02CC8(unit) == g_9F1C) {
                for (j = 0; j < 5; j++)
                    marks[j] = 0xC6;
            } else {
                marks[0] = 0xB8;
                for (j = 1; j < 5; j++)
                    marks[j] = 0xBB;
            }
            FUN_0C6BD(1, marks);
            FUN_08211(name, 0, &g_912C[FUN_02CC8(unit)]);
            w = FUN_0E26A(name);
            FUN_15896(0, i * 22, w + 3, i * 22 + 5, color);
            FUN_0D8F9(0, i * 22, name, color);
            val = FUN_02CC8(unit) == g_9F1C ? g_9F18 : FUN_9807C(0, FUN_02CC8(unit), 0);
            if (val < 0)
                val = 0;
            if (val == 0 && g_912C[FUN_02CC8(unit)].f_15 == 11)
                FUN_06637(num, "Z");
            else
                FUN_05CD0(val, num, 10);
            FUN_065FE(num, "WWW");
            w = FUN_0E26A(num);
            FUN_15896(0x76 - w, i * 22, 0x79, i * 22 + 5, color);
            FUN_0DCCC(0x79, i * 22, num, color);
        } else {
            FUN_15896(0, i * 22, 0x79, i * 22 + 17, color);
        }
    }
}

void far FUN_91CB6(struct s_C8FA rec, int color, int p)
{
    register int i;
    register int j;
    char marks[5];
    int unit;
    int val;
    int bars;
    int w;
    char num[10];
    char name[20];

    FUN_13BBB(g_9452, color);
    for (i = 0; i < 6; i++) {
        if (rec.f_1C > i) {
            unit = rec.f_10[i];
            val = p < 0x13 ? g_912C[FUN_02CC8(unit)].f_1A : FUN_9807C(0, FUN_02CC8(unit), 1);
            if (val == 0) {
                bars = 40;
            } else {
                if (p > 0x13) {
                    bars = FUN_84EAD(0);
                    w = g_9EF8[0].f_1E;
                    if ((int)(g_A126 * 10L / bars) < w)
                        w = (int)(g_A126 * 10L / bars);
                    if (val > w)
                        bars = 0;
                    else
                        bars = w / val;
                } else {
                    if (val > g_C90A)
                        bars = 0;
                    else
                        bars = g_C90A / val;
                    if (g_922A[p].f_41 > 0 &&
                        g_9136[g_9EF8[0].f_58[g_9EC2[g_922A[p].f_30].f_06].f_00].f_2B == unit) {
                        bars = g_922A[p].f_41;
                        val = 0x56CE;
                    }
                }
                if (g_912C[FUN_02CC8(unit)].f_15 == 2 || FUN_02CC8(unit) == 3) {
                    if (g_C586 == 0 || g_9284 != 1)
                        bars = 0;
                }
                if (g_912C[FUN_02CC8(unit)].f_15 == 0 && g_C520 == 6 &&
                    (g_01B4[g_912C[FUN_02CC8(unit)].f_20.w].f_00 & 8) == 0 &&
                    !(g_01B4[g_912C[FUN_02CC8(unit)].f_20.w].f_06 & 0x800))
                    bars = 0;
                if (unit == 11 && g_C520 == 6)
                    bars = 0;
            }
            if (bars > 40)
                bars = 40;
            if (bars < 1) {
                for (j = 0; j < 5; j++)
                    marks[j] = 0x1A;
            } else {
                if (bars < 20) {
                    FUN_15896(0, i * 22 + 7, bars * 6 + 3, i * 22 + 12, color);
                } else {
                    FUN_15896(0, i * 22 + 7, 0x79, i * 22 + 12, color);
                    FUN_15896(0, i * 22 + 13, (bars - 20) * 6 + 3, i * 22 + 19, color);
                }
                for (j = 0; j < bars; j++) {
                    if (j < 20)
                        FUN_15438(j * 6 + 1, i * 22 + 7, color,
                                  g_C8FE[g_912C[FUN_02CC8(unit)].f_17]);
                    else
                        FUN_15438(j % 20 * 6 + 1, i * 22 + 13, color,
                                  g_C8FE[g_912C[FUN_02CC8(unit)].f_17]);
                }
                marks[0] = 0xB8;
                for (j = 1; j < 5; j++)
                    marks[j] = 0xBB;
            }
            FUN_0C6BD(1, marks);
            FUN_08211(name, 0, &g_912C[FUN_02CC8(unit)]);
            w = FUN_0E26A(name);
            FUN_15896(0, i * 22, w + 3, i * 22 + 5, color);
            FUN_0D8F9(0, i * 22, name, color);
            if (val == 0) {
                FUN_06637(num, "Z");
            } else if (val == 0x56CE) {
                FUN_06637(num, "VVV");
            } else {
                FUN_05CD0(val, num, 10);
                FUN_065FE(num, "WWW");
            }
            w = FUN_0E26A(num);
            FUN_15896(0x76 - w, i * 22, 0x79, i * 22 + 5, color);
            FUN_0DCCC(0x78, i * 22, num, color);
        } else {
            FUN_15896(0, i * 22, 0x79, i * 22 + 17, color);
        }
    }
}

void far FUN_921A7(int px, int y)
{
    register int i;
    register int x;
    char marks[5];
    int color;

    x = px;
    FUN_07CC2(g_998E);
    color = ((int (far *)(int, int))FUN_07E1C)(g_998E, 0x41A);
    for (i = 0; i < 6; i++) {
        g_C8FE[i] = ((int (far *)(int, int))FUN_07E1C)(g_998E, 4);
        FUN_13BBB(g_9454[i], g_C8FE[i]);
    }
    FUN_0F4D3(0xC6, 0x29, 0x21, 0x1D, 0x30, 0x2B, 0x2B, 3);
    FUN_13913(x, y, g_946E);
    if (g_C922 == 1) {
        if (g_C924 != 0)
            FUN_13913(x + 0xD, y + 4, g_9454[11]);
        if (g_C924 != g_C914 && g_C914 - 2 > g_C924)
            FUN_13913(x + 0x102, y + 4, g_9454[10]);
    }
    FUN_917E0(g_C8FA[g_C924], color);
    FUN_152D2(x + 0x10, y + 0x15, color);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0x46, y + 6, g_C8FA[g_C924].f_00);
    FUN_13BBB(g_9452, color);
    FUN_917E0(g_C8FA[g_C924 + 1], color);
    FUN_152D2(x + 0x94, y + 0x15, color);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0xD0, y + 6, g_C8FA[g_C924 + 1].f_00);
    FUN_07CF0(g_998E);
}

void far FUN_923B5(int px, int y, int p)
{
    register int i;
    register int x;
    char marks[5];

    x = px;
    FUN_13913(x, y, g_946E);
    if (g_C922 == 1) {
        if (g_C924 != 0)
            FUN_13913(x + 0xD, y + 4, g_9454[11]);
        if (g_C924 != g_C914 && g_C914 - 2 > g_C924)
            FUN_13913(x + 0x102, y + 4, g_9454[10]);
    }
    FUN_91CB6(g_C8FA[g_C924], g_CA34, p);
    FUN_152D2(x + 0x10, y + 0x15, g_CA34);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0x46, y + 6, g_C8FA[g_C924].f_00);
    FUN_13BBB(g_9452, g_CA34);
    FUN_91CB6(g_C8FA[g_C924 + 1], g_CA34, p);
    FUN_152D2(x + 0x94, y + 0x15, g_CA34);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0xD0, y + 6, g_C8FA[g_C924 + 1].f_00);
}
