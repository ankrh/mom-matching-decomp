/*
 * FUN_B06C0: runs a fixed sequence of calls, passing FUN_0B89D the full-screen rectangle
 *            0,0-319,199 with 3 and FUN_08C3F g_6994 and the g_BB7A table.
 * FUN_B072F: calls FUN_1295D, then FUN_921A7 with 16 and 10.
 * FUN_B1427: checks a spell against its preconditions; when one fails, loads message 12-17
 *            into g_C7FC with FUN_08C3F, shows it and replaces *result with its answer
 *            (with 0 for spell 0x7C).
 * FUN_B16B3: calls FUN_1278A, FUN_D24E0, FUN_44927 and FUN_06DC3 in turn.
 * FUN_B16CC: calls FUN_1278A, FUN_D24E0, FUN_44927 and FUN_11964 in turn.
 */
#include "MOM.H"

void far FUN_B06C0(void)
{
    FUN_4A5D0();
    FUN_1278A();
    FUN_D24E0();
    FUN_44927();
    FUN_0B89D(0, 0, 0x13F, 0xC7, 3);
    FUN_13913(16, 10, g_946E);
    FUN_1291A();
    FUN_12778();
    FUN_08C3F(g_6994, 0, (char *)g_BB7A, 0, 15, 10);
}

void far FUN_B072F(void)
{
    FUN_1295D();
    FUN_921A7(16, 10);
}

void far FUN_B1427(int spell, int *result)
{
    int i;
    int value;
    int j;
    unsigned char far *p;
    int found;

    value = *result;
    if (spell == 0x84) {
        found = 0;
        for (i = 0; i < g_BD9C; i++) {
            if (g_9EF8[i].f_468 > 0)
                found = 1;
        }
        if (found == 1) {
            FUN_08C3F(g_69C6, 0, g_C7FC, 12, 1, 150);
            value = FUN_CF300(g_C7FC);
        }
    }
    if (spell == 0x8E || spell == 0xD0 || spell == 0xD4) {
        found = FUN_97575(0);
        if (found == -1) {
            FUN_08C3F(g_69C6, 0, g_C7FC, 13, 1, 150);
            value = FUN_CF300(g_C7FC);
        }
    }
    if (spell == 0x3D || spell == 0xD2 || spell == 0x4C) {
        found = 0;
        for (j = 1; j < g_BD9C && found == 0; j++) {
            p = g_9EF8[j].f_454;
            for (i = 0; i < 24 && found == 0; i++) {
                if (p[i] > 0)
                    found++;
            }
        }
        if (found == 0) {
            FUN_08C3F(g_69C6, 0, g_C7FC, 14, 1, 150);
            value = FUN_CF300(g_C7FC);
        }
    }
    if (g_912C[spell].f_15 == 6 || g_912C[spell].f_15 == 0x11) {
        found = 0;
        for (j = 1; j < g_BD9C; j++) {
            if (g_9FF2[j] == 1 && g_9CC8[j].f_03 == 1)
                found = 1;
        }
        if (found == 0) {
            FUN_08C3F(g_69C6, 0, g_C7FC, 15, 1, 150);
            value = FUN_CF300(g_C7FC);
        }
    }
    if (g_912C[spell].f_15 == 9) {
        p = g_9EF8[0].f_454;
        if (p[g_912C[spell].f_20.w] > 0) {
            FUN_08C3F(g_69C6, 0, g_C7FC, 16, 1, 150);
            value = FUN_CF300(g_C7FC);
        }
    }
    if (spell == 0x7C && g_9EF8[0].f_467 > 0) {
        FUN_08C3F(g_69C6, 0, g_C7FC, 17, 1, 150);
        FUN_CF636(g_C7FC);
        value = 0;
    }
    *result = value;
}

void far FUN_B16B3(void)
{
    FUN_1278A();
    FUN_D24E0();
    FUN_44927();
    FUN_06DC3();
}

void far FUN_B16CC(void)
{
    FUN_1278A();
    FUN_D24E0();
    FUN_44927();
    FUN_11964();
}
