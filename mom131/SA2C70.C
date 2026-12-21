/*
 * FUN_A2EBF: lists into p2 (count in g_C926) the 1-based indices of player p1's f_264 entries set to 1, rows 0-4 keeping only the first group of ten with any set, then row 5's first 12 up to its group break.
 * FUN_A2F89: picks a random row of player p1 (row 5, or one whose f_5A entry is positive) and searches it, in groups chosen by p2 and the row's f_5A value, for an f_264 entry not equal to 2; returns row*40+index+1, or 0 if none is found.
 * FUN_A34FB: for spell p2 cast by player p1, calls FUN_65F71 on every other player with a per-spell amount divided by p3 (some spells only if that player's f_5A entries are set).
 * FUN_A3846: insertion-sorts player p1's first p2 f_34 spells by ascending cost (g_912C f_1C divided by a per-realm value b + b*FUN_972A8/100 from FUN_96F84, undivided where that is 0).
 * FUN_A3CFC: applies FUN_BE765 to player p1's spells 0xCF and 0xD3 with flag 0.
 */
#include "MOM.H"
int far FUN_A2C70(int p1)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A2EBF(int p1, int *p2)
{
    int row;
    int found;
    int col;
    int first;

    g_C926 = 0;
    for (row = 0; row <= 4; row++) {
        found = 0;
        for (col = 0; col < 40; col++) {
            if (found == 0) {
                first = col / 10;
            }
            if (col / 10 > first) {
                break;
            }
            if (g_9ECA[p1].f_264[row][col] == 1) {
                p2[g_C926] = row * 40 + col + 1;
                g_C926++;
                found = 1;
            }
        }
    }
    found = 0;
    for (col = 0; col < 12; col++) {
        if (found == 1 && (col == 3 || col == 8)) {
            break;
        }
        if (g_9ECA[p1].f_264[5][col] == 1) {
            p2[g_C926] = col + 201;
            g_C926++;
            found = 1;
        }
    }
}

int far FUN_A2F89(int p1, int p2)
{
    int k;
    int res;
    int count;
    int r;
    int found;
    int mod;
    int open[6];
    int i;
    int j;

    count = 0;
    found = 0;
    for (i = 0; i < 6; i++) {
        if (i == 6 || g_9ECA[p1].f_5A[i] > 0) {
            count++;
            open[i] = 0;
        } else {
            open[i] = 1;
        }
    }
    while (count > 0 && found == 0) {
        r = FUN_0FFA8(count);
        for (i = 0, j = 0; r != i; j++) {
            if (open[j] == 0)
                i++;
        }
        j--;
        if (j == 5)
            mod = 3;
        else if (g_9ECA[p1].f_5A[j] == 1)
            mod = 2;
        else if (g_9ECA[p1].f_5A[j] == 2)
            mod = 3;
        else
            mod = 4;
        for (k = 0; k < 4 && found == 0; k++) {
            r = FUN_0FFA8(10) - 1;
            for (i = 0; i < 10 && found == 0; i++) {
                if (j == 5)
                    res = FUN_0FFA8(11) - 1;
                else
                    res = (r + i) % 10 + (p2 + k - 1) % mod * 10;
                if (g_9ECA[p1].f_264[j][res] != 2) {
                    found = 1;
                    res = j * 40 + res + 1;
                }
            }
        }
        open[j] = 0;
        count--;
    }
    if (found == 0)
        res = 0;
    return res;
}

int far FUN_A312E(int p1, int p2)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_A3252(int p1, int p2, int p3, unsigned char * p4)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A33CE(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A34FB(int p1, int p2, int p3)
{
    int i;

    for (i = 0; i < g_BD9C; i++) {
        if (i == p1) {
            continue;
        }
        if (p2 == 0xD5) {
            FUN_65F71(-50 / p3, p1, i, 10, 0, p2);
        }
        if (p2 == 0xC5) {
            FUN_65F71(-12 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0xC6 && (g_9ECA[i].f_5A[3] > 0 || g_9ECA[i].f_5A[0] > 0)) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0xBC) {
            FUN_65F71(-14 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x3B) {
            FUN_65F71(10 / p3, p1, i, 0, 0, p2);
        }
        if (p2 == 0x39) {
            FUN_65F71(-4 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x4F) {
            FUN_65F71(-25 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x50) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x22) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x28 && (g_9ECA[i].f_5A[2] > 0 || g_9ECA[i].f_5A[4] > 0)) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x26) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x74 && g_9ECA[i].f_5A[2] == 0) {
            FUN_65F71(-10 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x75) {
            FUN_65F71(-8 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x72) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x71) {
            FUN_65F71(-15 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x78) {
            FUN_65F71(-25 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9D && g_9ECA[i].f_5A[2] > 0) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9C && g_9ECA[i].f_5A[4] > 0) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9E) {
            FUN_65F71(-10 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x7F) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9A) {
            FUN_65F71(-5 / p3, p1, i, 12, 0, p2);
        }
    }
}

void far FUN_A3846(int p1, int p2)
{
    int i;
    int a;
    int b;
    int cur;
    int k;
    int v1;
    int v2;
    int arr[6];
    int j;

    FUN_95E3B();
    FUN_96F84(&a, &a, &b, p1);
    for (i = 0; i < 6; i++) {
        a = FUN_972A8(p1, i * 40 + 1);
        arr[i] = b + (long)b * a / 100;
    }
    for (k = 1; k < p2; k++) {
        cur = g_9ECA[p1].f_34[k];
        j = k - 1;
        v1 = (arr[g_912C[g_9ECA[p1].f_34[j]].f_17] == 0) ? g_912C[g_9ECA[p1].f_34[j]].f_1C : g_912C[g_9ECA[p1].f_34[j]].f_1C / arr[g_912C[g_9ECA[p1].f_34[j]].f_17];
        v2 = (arr[g_912C[cur].f_17] == 0) ? g_912C[cur].f_1C : g_912C[cur].f_1C / arr[g_912C[cur].f_17];
        while (j > -1 && v1 > v2) {
            g_9ECA[p1].f_34[j + 1] = g_9ECA[p1].f_34[j];
            j--;
            if (j > -1) {
                v1 = (arr[g_912C[g_9ECA[p1].f_34[j]].f_17] == 0) ? g_912C[g_9ECA[p1].f_34[j]].f_1C : g_912C[g_9ECA[p1].f_34[j]].f_1C / arr[g_912C[g_9ECA[p1].f_34[j]].f_17];
            }
        }
        g_9ECA[p1].f_34[j + 1] = cur;
    }
}

void far FUN_A3B11(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_A3CFC(int p1)
{
    FUN_BE765(p1, 0xCF, 0);
    FUN_BE765(p1, 0xD3, 0);
}

void far FUN_A3D26(int p1, int p2)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

