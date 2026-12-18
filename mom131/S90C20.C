/*
 * FUN_90C20: scans the 6x40 grid g_A12E and appends to out[g_C926++] each selected cell's
 *            record number (i*40+j+1), negated for kind 2, choosing cells by mode 0/1/2.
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
