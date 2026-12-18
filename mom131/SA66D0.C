/*
   FUN_A66D0: fills three ints for record n of g_019C by its f_0F kind (2: 3,5,6; 3: 4,6,6; 1: 2,5,6; else 1,5,6).
   FUN_A6741: for each city (g_9EC2) not covered by player's 0xC7 checks and not the player's own, clears the owner's three g_9EF8 f_58 slots of its f_06 and reports the cleared ones via FUN_7DAF0.
   FUN_A697D: for each city (g_9EC2) not covered by player's 0x4B checks, with f_1C bit 1 set and no 0x4000 f_18 flag, clears the owner's three g_9EF8 f_58 slots of its f_06, reports any cleared via FUN_7DAF0 and calls FUN_96984.
 */
#include "MOM.H"

void far FUN_A66D0(int n, int *out)
{
    if (g_019C[n].f_0F == 2) {
        out[0] = 3;
        out[1] = 5;
        out[2] = 6;
    } else if (g_019C[n].f_0F == 3) {
        out[0] = 4;
        out[1] = 6;
        out[2] = 6;
    } else if (g_019C[n].f_0F == 1) {
        out[0] = 2;
        out[1] = 5;
        out[2] = 6;
    } else {
        out[0] = 1;
        out[1] = 5;
        out[2] = 6;
    }
}

int far FUN_A6741(int player)
{
    char *flags;
    int count;
    int r;
    int owner;
    int n;
    int found[3];
    int list[9];
    int i;
    int j;

    FUN_B79D0(player, 0xC7);
    flags = FUN_07AD2(g_BD92);
    for (j = 0; j < g_BD92; j++) {
        flags[j] = 1;
    }
    for (i = 0; i < g_BD94; i++) {
        r = FUN_A4AEA(0xC7, i, player, 0);
        if (r == 0) {
            FUN_4533A(i, &count, list);
            for (j = 0; j < count; j++) {
                flags[list[j]] = 0;
            }
        }
    }
    for (i = 0; i < g_BD92; i++) {
        if (flags[i] != 1) continue;
        FUN_8EAB9(i, g_9226);
        if (g_9226->f_35 == player) continue;
        if (g_9226->f_1C & 1) continue;
        n = 0;
        owner = g_9EC2[i].f_03;
        if (FUN_98FCB(*g_9226, 0, 4) <= 0) continue;
        if (g_9EC2[i].f_06 > -1) {
            for (j = 0; j < 3; j++) {
                if ((&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] > -1) {
                    found[n] = (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j];
                    n++;
                }
                (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] = 0;
            }
        }
        g_C306 = 1;
        g_C304 = g_9EC2[i].f_00;
        g_C302 = g_9EC2[i].f_01;
        g_C300 = g_9EC2[i].f_02;
        FUN_96984(i, 0);
        FUN_7DAF0(owner, n, found);
    }
}

int far FUN_A697D(int player)
{
    char *flags;
    int count;
    int r;
    int n;
    int found[3];
    int owner;
    int list[9];
    int i;
    int j;

    FUN_B79D0(player, 0x4B);
    flags = FUN_07AD2(g_BD92);
    for (j = 0; j < g_BD92; j++) {
        flags[j] = 1;
    }
    for (i = 0; i < g_BD94; i++) {
        r = FUN_A4AEA(0x4B, i, player, 0);
        if (r == 0) {
            FUN_4533A(i, &count, list);
            for (j = 0; j < count; j++) {
                flags[list[j]] = 0;
            }
        }
    }
    for (i = 0; i < g_BD92; i++) {
        if (flags[i] != 1) continue;
        FUN_8EAB9(i, g_9226);
        if (!(g_9226->f_1C & 1)) continue;
        if (g_9EC2[i].f_18 & 0x4000L) continue;
        n = 0;
        owner = g_9EC2[i].f_03;
        if (FUN_98FCB(*g_9226, -3, 1) <= 0) continue;
        if (g_9EC2[i].f_06 > -1) {
            for (j = 0; j < 3; j++) {
                if ((&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] > -1) {
                    found[n] = (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j];
                    n++;
                }
                (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] = 0;
            }
            if (n > 0) {
                g_C306 = 1;
                g_C304 = g_9EC2[i].f_00;
                g_C302 = g_9EC2[i].f_01;
                g_C300 = g_9EC2[i].f_02;
                FUN_7DAF0(owner, n, found);
            }
        }
        FUN_96984(i, 0);
    }
}
