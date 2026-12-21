/* * FUN_M459EA: clears g_9D22, then for every pair of players in g_9ECA sets both ways a relation score from their f_5A traits (at least -90) into f_152 and f_182, and clears f_4B0.
   * FUN_M45C0E clears field 22 of 138 records and 250 bytes of another array.
   * FUN_M45D32: for each player picks the two highest f_5A traits into f_4C4/f_4C6; for the AI players also grants starting f_264 spells by the top trait and draws f_18/f_1A by FUN_0FFA8 from g_M354C/g_M3594 weights adjusted by the f_64..f_73 flags.
   * FUN_M45C46 copies player attributes and sets field 22, reducing it for trait 11.
   * FUN_M461ED clears each player's f_4AA through f_4AE and initializes f_4B0 through f_4BC to -1. */
#include "MOM.H"
void far FUN_M45880(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M45943(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_M459EA(void)
{
    int i;
    int j;
    int v;
    int a;
    int b;
    int c;
    int d;
    int e;

    g_9D22 = 0;
    for (i = 0; i < g_BD9C; i++) {
        for (j = i + 1; j < g_BD9C; j++) {
            v = 0;
            a = g_9ECA[i].f_5A[4];
            if (g_9ECA[j].f_5A[4] > a) a = g_9ECA[j].f_5A[4];
            b = g_9ECA[i].f_5A[3];
            b += g_9ECA[j].f_5A[3];
            c = g_9ECA[i].f_5A[2];
            if (g_9ECA[j].f_5A[2] > c) c = g_9ECA[j].f_5A[2];
            v = 0;
            if (b > 0 && a > 0) {
                v -= (b + a) * 5;
            } else {
                v += b * 2;
                v -= a * 3;
            }
            v -= c * 2;
            d = g_9ECA[j].f_5A[1];
            e = g_9ECA[i].f_5A[1];
            if (e < d) d = e;
            v += d * 2;
            d = g_9ECA[j].f_5A[2];
            e = g_9ECA[i].f_5A[2];
            if (e < d) d = e;
            v += d * 2;
            d = g_9ECA[j].f_5A[0];
            e = g_9ECA[i].f_5A[0];
            if (e < d) d = e;
            v += d * 2;
            d = g_9ECA[j].f_5A[3];
            e = g_9ECA[i].f_5A[3];
            if (e < d) d = e;
            v += d * 2;
            if (v < -90) v = -90;
            g_9ECA[i].f_152[j] = v;
            g_9ECA[j].f_152[i] = v;
            g_9ECA[i].f_182[j] = v;
            g_9ECA[j].f_182[i] = v;
            g_9ECA[i].f_4B0[j] = 0;
            g_9ECA[j].f_4B0[i] = 0;
        }
    }
}

void far FUN_M45C0E(void)
{
    register int i;
    for (i = 0; i < 138; i++)
        g_9136[i].f_22 = 0;
    for (i = 0; i < 250; i++)
        g_913A[i] = 0;
}

void far FUN_M45C46(void)
{
    register int i;
    for (i = 0; i < g_BD9C; i++) {
        g_9ECA[i].f_32 = g_9CC8[i].f_02;
        g_9ECA[i].f_2E = g_9CC8[i].f_00;
        g_9ECA[i].f_30 = g_9CC8[i].f_01;
        g_9ECA[i].f_22 = g_912C[213].f_1C;
        if (g_9ECA[i].f_5A[0] == 11 || g_9ECA[i].f_5A[1] == 11 ||
            g_9ECA[i].f_5A[2] == 11 || g_9ECA[i].f_5A[3] == 11 ||
            g_9ECA[i].f_5A[4] == 11)
            g_9ECA[i].f_22 -= 3000;
    }
}

void far FUN_M45D32(void)
{
    int best;
    int a;
    int b;
    int first;
    int second;
    int remaining;
    int total;
    int w1[6];
    int w2[6];
    int i;
    int p;

    first = 0;
    best = g_9ECA[0].f_5A[0];
    for (i = 1; i < 5; i++) {
        if (g_9ECA[0].f_5A[i] > best) {
            first = i;
            best = g_9ECA[0].f_5A[i];
        }
    }
    second = 0;
    best = g_9ECA[0].f_5A[0];
    for (i = 1; i < 5; i++) {
        if (g_9ECA[0].f_5A[i] > best && first != i) {
            second = i;
            best = g_9ECA[0].f_5A[i];
        }
    }
    if (g_9ECA[0].f_5A[second] == 0) second = first;
    g_9ECA[0].f_4C4 = first;
    g_9ECA[0].f_4C6 = second;
    for (p = 1; p < g_BD9C; p++) {
        first = 0;
        best = g_9ECA[p].f_5A[0];
        for (i = 1; i < 5; i++) {
            if (g_9ECA[p].f_5A[i] > best) {
                first = i;
                best = g_9ECA[p].f_5A[i];
            }
        }
        switch (first) {
        case 0: g_9ECA[p].f_264[0][8] = 2; break;
        case 3: g_9ECA[p].f_264[3][8] = 2; break;
        case 4: g_9ECA[p].f_264[4][5] = 2; break;
        case 2: g_9ECA[p].f_264[2][3] = 2; break;
        case 1: g_9ECA[p].f_264[1][8] = 2; break;
        }
        if (g_BD96 >= 3) {
            switch (first) {
            case 0:
                if (g_9ECA[p].f_264[0][19] == 0) g_9ECA[p].f_264[0][19] = 1;
                break;
            case 3:
                if (g_9ECA[p].f_264[0][15] == 0) g_9ECA[p].f_264[3][15] = 1;
                break;
            case 4:
                if (g_9ECA[p].f_264[0][19] == 0) g_9ECA[p].f_264[4][19] = 1;
                break;
            case 2:
                if (g_9ECA[p].f_264[0][19] == 0) g_9ECA[p].f_264[2][19] = 1;
                break;
            case 1:
                if (g_9ECA[p].f_264[0][19] == 0) g_9ECA[p].f_264[1][19] = 1;
                break;
            }
        }
        second = 0;
        best = g_9ECA[p].f_5A[0];
        for (i = 1; i < 5; i++) {
            if (g_9ECA[p].f_5A[i] > best && first != i) {
                second = i;
                best = g_9ECA[p].f_5A[i];
            }
        }
        if (g_9ECA[p].f_5A[second] == 0) second = first;
        g_9ECA[p].f_4C4 = first;
        g_9ECA[p].f_4C6 = second;
        for (i = 0; i < 6; i++) w1[i] = g_M354C[first][i];
        for (i = 0; i < 5; i++) w2[i] = g_M3594[first][i];
        if (g_9ECA[p].f_65 == 1) {
            w1[1] += 2;
            w1[2] += 3;
            w2[1] += 2;
            w2[4] += 3;
        }
        if (g_9ECA[p].f_66 == 1) {
            w1[3] += 3;
            w2[2]++;
        }
        if (g_9ECA[p].f_67 == 1) {
            w1[4] += 3;
            w2[2]++;
        }
        if (g_9ECA[p].f_69 == 1) w1[0] += 4;
        if (g_9ECA[p].f_6A == 1) w1[5] += 4;
        if (g_9ECA[p].f_6C == 1) w1[2] += 2;
        if (g_9ECA[p].f_64 == 1) w2[3] += 2;
        if (g_9ECA[p].f_6E == 1) w2[2] += 4;
        if (g_9ECA[p].f_6D == 1) w2[4] += 4;
        if (g_9ECA[p].f_73 == 1) w2[1] += 3;
        if (first == 3) w1[0] = 0;
        if (first == 4) w1[5] = 0;
        total = 0;
        for (i = 0; i < 6; i++) total += w1[i];
        remaining = FUN_0FFA8(total);
        a = 0;
        remaining -= w1[0];
        while (remaining > 0 && a < 5) {
            a++;
            remaining -= w1[a];
        }
        total = 0;
        for (i = 0; i < 5; i++) total += w2[i];
        remaining = FUN_0FFA8(total);
        b = 0;
        remaining -= w2[0];
        while (remaining > 0 && b < 4) {
            b++;
            remaining -= w2[b];
        }
        g_9ECA[p].f_18 = a;
        g_9ECA[p].f_1A = b;
    }
}

void far FUN_M461ED(void)
{
    register int i, j;
    for (i = 0; i < g_BD9C; i++) {
        g_9ECA[i].f_4AA = 0;
        g_9ECA[i].f_4AC = 0;
        g_9ECA[i].f_4AE = 0;
        for (j = 0; j < g_BD9C; j++)
            g_9ECA[i].f_4B0[j] = -1;
        g_9ECA[i].f_4B6 = -1;
        g_9ECA[i].f_4B8 = -1;
        g_9ECA[i].f_4BA = -1;
        g_9ECA[i].f_4BC = -1;
    }
}

void far FUN_M46287(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_M465BE(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_M46FA6(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_M47C2B(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M47CED(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_BC4B9(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_M483A0(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M48411(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M48853(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_06F96(int * p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

