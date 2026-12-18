/*
   FUN_ABFDD: appends FUN_3E6F2's positive counts for the g_9CBC entries passing FUN_A4AEA(0x71)
   with f_12 == 0 to g_9B44, then the g_9EC2 records no entry lists that FUN_7DAF0 leaves at 0
   and have f_03 == -1 to g_9BE8.
   FUN_AC22E: clears f_11 of each g_9EC2 record FUN_4533A lists for an entry, unless its f_05's
   g_019C record has f_0D == 20 or its f_17 has bit 0x20 set.
 */
#include "MOM.H"

void far FUN_ABFDD(int arg)
{
    int i;
    int count;
    int a;
    int b;
    int c[3];
    int items[9];
    int list[36];
    register int j;
    char *flags;

    flags = FUN_07AD2(g_BD92);
    for (i = 0; i < g_BD92; i++)
        flags[i] = 0;
    for (i = 0; i < g_BD94; i++) {
        FUN_4533A(i, &count, items);
        for (j = 0; j < count; j++)
            flags[items[j]] = 1;
        if (FUN_A4AEA(0x71, i, 0, 0) == 0)
            continue;
        if (g_9CBC[i].f_12 == arg)
            continue;
        for (j = 0; j < 36; j++)
            list[j] = 0;
        FUN_3E6F2(i, 0, 1, list);
        if (g_9CBC[i].f_12 == 0) {
            for (j = 0; j < 36; j++) {
                if (list[j] > 0 && g_9B42 < 20) {
                    g_9B44[g_9B42].f_00 = i;
                    g_9B44[g_9B42].f_02 = list[j];
                    g_9B42++;
                }
            }
        }
    }
    for (i = 0; i < g_BD92; i++) {
        if (flags[i] != 0)
            continue;
        a = g_9EC2[i].f_03;
        b = 0;
        g_C306 = 1;
        g_C304 = g_9EC2[i].f_00;
        g_C302 = g_9EC2[i].f_01;
        g_C300 = g_9EC2[i].f_02;
        FUN_A41C0(i, 0x73, &b, c, 0);
        FUN_7DAF0(a, b, c);
        if (a == 0 && g_9EC2[i].f_03 == -1 && g_9BE6 < 20) {
            g_9BE8[g_9BE6].f_00 = g_9EC2[i].f_05;
            g_9BE8[g_9BE6].f_02 = -1;
            g_9BE8[g_9BE6].f_03 = 0x71;
            g_9BE6 = g_9BE6 + 1;
        }
    }
}

void far FUN_AC22E(int arg)
{
    int count;
    int items[9];
    register int j;

    FUN_4533A(arg, &count, items);
    for (j = 0; j < count; j++) {
        if (g_019C[g_9EC2[items[j]].f_05].f_0D != 20
            && (g_9EC2[items[j]].f_17 & 0x20) == 0)
            g_9EC2[items[j]].f_11 = 0;
    }
}
