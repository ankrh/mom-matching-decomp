/*
 * FUN_90C20: scans the 6x40 grid g_A12E and appends to out[g_C926++] each selected cell's
 *            record number (i*40+j+1), negated for kind 2, choosing cells by mode 0/1/2.
 * FUN_90D4E: appends to out[g_C926++] the record numbers row*40+j+1 (j = 0..39) whose
 *            g_912C f_18 is not 1.
 * FUN_90DA1: for each of the g_C926 entries of g_C910, tallies into g_C916..g_C920 the
 *            g_912C f_16 (if g_BDBA is 1) or f_17 value (0..5) of its FUN_02CC8 record.
 * FUN_91158: sets g_9EF8[p].f_28 from FUN_9801A, clamps f_2B*f_26/100 - FUN_966A2 + f_22E
 *            to 0..f_28, and returns FUN_9807C(p, arg, 0) divided by it (999 if it is 0).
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
