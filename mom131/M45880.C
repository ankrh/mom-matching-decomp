/* * FUN_M45880: assigns AI wizards, copies spell picks to each AI player, initializes spells, and clears two globals.
   * FUN_06F96: selects an index by weight, halving the weights until their sum is below 512.
   * FUN_M48853: counts increments of two until their sum reaches the player's f_25E, then adds 10 if f_6E is positive.
   * FUN_M459EA: clears g_9D22, then for every pair of players in g_9ECA sets both ways a relation score from their f_5A traits (at least -90) into f_152 and f_182, and clears f_4B0.
   * FUN_M45C0E clears field 22 of 138 records and 250 bytes of another array.
   * FUN_M45D32: for each player picks the two highest f_5A traits into f_4C4/f_4C6; for the AI players also grants starting f_264 spells by the top trait and draws f_18/f_1A by FUN_0FFA8 from g_M354C/g_M3594 weights adjusted by the f_64..f_73 flags.
   * FUN_M45C46 copies player attributes and sets field 22, reducing it for trait 11.
   * FUN_M46287: for each player sets f_24 to 10 if f_71 is 1 (else 0), calls FUN_M48853 until f_56 reaches twice the f_5A sum (plus 5 with f_6E), counting the calls in f_25E, then resets f_25A..f_262, f_2A..f_2C, f_264[5][12], f_4E, f_52, f_482 flags, f_28, f_58 and sets f_120[0..3] and each f_76[j].f_00 to -1.
   * FUN_M461ED clears each player's f_4AA through f_4AE and initializes f_4B0 through f_4BC to -1.
   * FUN_M46FA6: for each player clears f_264 and fills it per realm from the f_5A book counts: all of a realm at 11, else the g_M8A42 picks plus FUN_0FFA8 draws for the four tiers; realm 5 gets fixed entries, more if f_75 is set.
   * FUN_M47C2B sets g_9998's f_00 to 50 and clears selected fields through f_60.
   * FUN_M47CED: for each of 5 players and 35 g_M35D0 entries fills g_9232[i][j]: starts from the entry's f_04 flags and f_08 count, then spends its f_00 points (kind f_02) on FUN_0FFA8(14) picks that set or upgrade flag pairs (some gated by magic_exe_unit_types f_04/f_1A), storing the flags, count and f_0A..f_10 bytes.
   * FUN_BC4B9 clears ten bytes at separate data offsets.
   * FUN_M48411: for one player, for each of eight f_5A index pairs in turn (4-2, 4-0, 4-1, 3-2, 3-0, 3-1, 1-2, 1-0) where both counts are nonzero, a FUN_0FFA8(2) coin flip moves all of one count into the other.
   * FUN_M483A0 sets three values according to an entry's f_0F category.
   * FUN_M465BE: gives each AI player a distinct random wizard from the g_M2AD0 table (name, f_5A book counts, f_64 retort), trims books and retorts by difficulty g_BD96, adds random books/retorts until a difficulty limit, retries the whole draw if too few or many have f_6D, then assigns each AI a distinct f_16 realm.
   * FUN_M45943: initializes player data and relations, copies player attributes, and sets starting values by difficulty. */
#include "MOM.H"
char g_M354A[2] = {1, 0};
int g_M354C[6][6] = {{0, 1, 1, 1, 5, 2}, {1, 2, 3, 1, 2, 1}, {1, 2, 2, 5, 0, 0}, {0, 1, 2, 0, 2, 5}, {3, 3, 2, 1, 1, 0}, {0, 0, 0, 0, 0, 0}};
int g_M3594[6][5] = {{0, 2, 2, 4, 2}, {0, 1, 4, 2, 3}, {0, 3, 2, 2, 3}, {0, 2, 3, 4, 1}, {0, 4, 1, 1, 4}, {0, 0, 0, 0, 0}};
struct s_M35D0 g_M35D0[35] = {{0, 0, 0x1000, 0, 0, 0, 0, 0}, {0, 0, 0x8000, 0, 0, 0, 0, 0}, {0, 1, 0x200000, 2, 42, 48, 0, 0}, {0, 0, 0x20000000, 0, 0, 0, 0, 0}, {0, 0, 0, 1, 2, 0, 0, 0}, {0, 0, 0x40000001, 1, 46, 53, 0, 0}, {1, 0, 0, 0, 0, 0, 0, 0}, {1, 1, 0x40000000, 2, 125, 0, 0, 0}, {1, 0, 0x40000040, 0, 0, 0, 0, 0}, {0, 0, -0x30000000, 0, 0, 0, 0, 0}, {0, 0, 0, 2, 13, 22, 5, 0}, {1, 0, 0x4000000, 0, 0, 0, 0, 0}, {1, 2, 0, 1, 86, 88, 94, 0}, {1, 1, 0x40000, 3, 83, 96, 90, 109}, {1, 0, 64, 0, 0, 0, 0, 0}, {1, 1, 0, 2, 47, 44, 0, 0}, {0, 0, 0x8000, 1, 2, 7, 0, 0}, {2, 0, 0x8000, 0, 0, 0, 0, 0}, {2, 1, 0x50000000, 3, 169, 170, 174, 172}, {2, 2, 0, 1, 0, 0, 0, 0}, {2, 0, 64, 0, 0, 0, 0, 0}, {1, 0, 17, 0, 0, 0, 0, 0}, {1, 0, 0x50008040, 0, 0, 0, 0, 0}, {1, 1, 0, 5, 91, 101, 104, 0}, {5, 2, 0, 1, 0, 0, 0, 0}, {2, 1, 0x40000000, 3, 50, 53, 67, 0}, {1, 0, 0x9209, 0, 0, 0, 0, 0}, {0, 0, 0x72040000, 4, 134, 125, 140, 150}, {1, 0, 0x1010008, 0, 0, 0, 0, 0}, {1, 0, 0x9048, 0, 0, 0, 0, 0}, {3, 2, 0x40000040, 1, 41, 56, 0, 0}, {1, 0, 0x20001012, 0, 0, 0, 0, 0}, {2, 1, 0x40000, 4, 162, 165, 195, 182}, {3, 2, 0x41000, 3, 0, 0, 0, 0}, {2, 2, 0x1011002, 5, 128, 125, 126, 141}};
void far FUN_M45880(void)
{
    register int i, j;
    FUN_M465BE();
    for (i = 1; i < g_BD9C; i++) {
        for (j = 0; j < 13; j++) {
            g_M8A42[i].f_00[j] = g_M2C6A.f_00[j];
            g_M8A42[i].f_1A[j] = g_M2C6A.f_1A[j];
            g_M8A42[i].f_34[j] = g_M2C6A.f_34[j];
            g_M8A42[i].f_4E[j] = g_M2C6A.f_4E[j];
            g_M8A42[i].f_68[j] = g_M2C6A.f_68[j];
        }
    }
    FUN_M46FA6();
    g_M843C = 0;
    g_M8130 = 0;
}

void far FUN_M45943(void)
{
    register int i;
    FUN_M3FA23(100);
    FUN_M45C0E();
    FUN_M47CED();
    FUN_M46287();
    FUN_M461ED();
    FUN_M45D32();
    FUN_M45C46();
    FUN_BC4B9();
    for (i = 0; i < g_BD9C; i++)
        g_9ECA[i].f_15 = g_9CBC[i].f_0E;
    FUN_M459EA();
    g_9ECA[0].f_356 = (5 - g_BD96) * 25;
    for (i = 1; i < g_BD9C; i++) {
        g_9ECA[i].f_356 = 150;
        g_8F98[i] = FUN_0FFA8(40) + 80;
    }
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
        g_9ECA[i].f_22 = spell_data[213].research_cost;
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
    int i;
    int n;
    int j;

    for (i = 0; i < g_BD9C; i++) {
        if (g_9ECA[i].f_71 == 1)
            g_9ECA[i].f_24 = 10;
        else
            g_9ECA[i].f_24 = 0;
        n = g_9ECA[i].f_5A[0] + g_9ECA[i].f_5A[1] + g_9ECA[i].f_5A[2] +
            g_9ECA[i].f_5A[3] + g_9ECA[i].f_5A[4];
        if (g_9ECA[i].f_6E != 0) n += 5;
        n += n;
        g_9ECA[i].f_56 = 0;
        g_9ECA[i].f_25E = 0;
        while (g_9ECA[i].f_56 < n) {
            g_9ECA[i].f_25E++;
            g_9ECA[i].f_56 = FUN_M48853(i);
        }
        g_9ECA[i].f_262 = 0;
        g_9ECA[i].f_25C = 0;
        g_9ECA[i].f_25A = 0;
        g_9ECA[i].f_2C = 0x21;
        g_9ECA[i].f_2B = 0x21;
        g_9ECA[i].f_2A = 0x22;
        g_9ECA[i].f_264[5][12] = 3;
        g_9ECA[i].f_52 = 0;
        g_9ECA[i].f_4E = 0;
        g_9ECA[i].f_482[0] = 0;
        g_9ECA[i].f_482[1] = 0;
        g_9ECA[i].f_482[2] = 0;
        g_9ECA[i].f_482[3] = 0;
        g_9ECA[i].f_482[4] = 0;
        g_9ECA[i].f_482[5] = 0;
        g_9ECA[i].f_482[6] = 0;
        g_9ECA[i].f_482[7] = 0;
        g_9ECA[i].f_482[8] = 0;
        g_9ECA[i].f_482[9] = 0;
        g_9ECA[i].f_482[10] = 0;
        g_9ECA[i].f_482[11] = 0;
        g_9ECA[i].f_482[12] = 0;
        g_9ECA[i].f_482[13] = 0;
        g_9ECA[i].f_482[14] = 0;
        g_9ECA[i].f_482[15] = 0;
        g_9ECA[i].f_482[16] = 0;
        g_9ECA[i].f_482[17] = 0;
        g_9ECA[i].f_482[18] = 0;
        g_9ECA[i].f_482[19] = 0;
        g_9ECA[i].f_28 = 0;
        g_9ECA[i].f_482[22] = 0;
        g_9ECA[i].f_58 = 2;
        g_9ECA[i].f_120[0] = -1;
        g_9ECA[i].f_120[1] = -1;
        g_9ECA[i].f_120[2] = -1;
        g_9ECA[i].f_120[3] = -1;
        for (j = 0; j < 6; j++)
            g_9ECA[i].f_76[j].f_00 = -1;
    }
}

void far FUN_M465BE(void)
{
    int k;
    int found;
    int pick;
    int n;
    int roll;
    int total;
    int amt;
    int realm;
    int base;
    signed char *flags;
    int used[5];
    int limit;
    int cnt;
    int w[5];
    int m;
    int sum;
    int i;
    int j;

    for (j = 0; j < 5; j++) used[j] = 0;
    used[g_9ECA[0].f_16] = 1;
restart:
    for (i = 1; i < g_BD9C; i++) {
    again:
        found = 0;
        pick = FUN_0FFA8(14) - 1;
        for (k = 0; k < i; k++)
            if (g_9ECA[k].f_00 == pick) found = 1;
        if (found == 1) goto again;
        g_9ECA[i].f_00 = pick;
    }
    for (i = 1; i < g_BD9C; i++)
        strcpy(g_9ECA[i].f_01, g_M2AD0[g_9ECA[i].f_00].f_00);
    for (i = 1; i < g_BD9C; i++) {
        g_9ECA[i].f_5A[3] = g_M2AD0[g_9ECA[i].f_00].f_0A[0];
        g_9ECA[i].f_5A[4] = g_M2AD0[g_9ECA[i].f_00].f_0A[3];
        g_9ECA[i].f_5A[2] = g_M2AD0[g_9ECA[i].f_00].f_0A[4];
        g_9ECA[i].f_5A[0] = g_M2AD0[g_9ECA[i].f_00].f_0A[2];
        g_9ECA[i].f_5A[1] = g_M2AD0[g_9ECA[i].f_00].f_0A[1];
        if (FUN_0FFA8(5) == 1 && g_BD96 > 2) FUN_M48411(i);
        flags = &g_9ECA[i].f_64;
        for (j = 0; j < 18; j++) flags[j] = 0;
        if (g_M2AD0[g_9ECA[i].f_00].f_14 != -1)
            flags[g_M2AD0[g_9ECA[i].f_00].f_14] = 1;
    }
    for (i = 1; i < g_BD9C; i++) {
        switch (g_BD96) {
        case 0: n = 0; break;
        case 1: n = 0; break;
        case 2: n = FUN_0FFA8(3); break;
        case 3: n = FUN_0FFA8(3) + FUN_0FFA8(3); break;
        case 4: n = FUN_0FFA8(5) + FUN_0FFA8(5); break;
        case 5: n = FUN_0FFA8(8) + FUN_0FFA8(8); break;
        }
        flags = &g_9ECA[i].f_64;
        for (j = 0; j < n; j++) {
            roll = FUN_0FFA8(6);
            switch (roll) {
            case 1:
                if (g_9ECA[i].f_5A[3] > 1) g_9ECA[i].f_5A[3]--;
                break;
            case 2:
                if (g_9ECA[i].f_5A[4] > 1) g_9ECA[i].f_5A[4]--;
                break;
            case 3:
                if (g_9ECA[i].f_5A[2] > 1) g_9ECA[i].f_5A[2]--;
                break;
            case 4:
                if (g_9ECA[i].f_5A[0] > 1) g_9ECA[i].f_5A[0]--;
                break;
            case 5:
                if (g_9ECA[i].f_5A[1] > 1) g_9ECA[i].f_5A[1]--;
                break;
            case 6:
                flags = &g_9ECA[i].f_64;
                for (k = 0; k < 18; k++) flags[j] = 0;
                break;
            }
        }
    }
    for (i = 1; i < g_BD9C; i++) {
        flags = &g_9ECA[i].f_64;
        total = g_9ECA[i].f_5A[3] + g_9ECA[i].f_5A[4] + g_9ECA[i].f_5A[0] +
                g_9ECA[i].f_5A[2] + g_9ECA[i].f_5A[1];
        base = total;
        for (j = 0; j < 18; j++) {
            if (flags[j] != 0) {
                if (j == 9) total += 3;
                else if (j == 1 || j == 5 || j == 6 || j == 13 || j == 8) total += 2;
                else total++;
            }
        }
        limit = 11;
        if (g_BD96 == 3) limit = 13;
        if (g_BD96 == 4) limit = 15;
        while (total < limit) {
            roll = FUN_0FFA8(8);
            amt = FUN_0FFA8(4) + 1;
            if (amt + total > limit) amt = limit - total;
            if (amt + base > 12) amt = 12 - base;
            if (amt <= 0) roll = 6;
            if (roll == 6) amt = 1;
            switch (roll) {
            case 1:
                if (g_9ECA[i].f_5A[3] < 11 && g_9ECA[i].f_5A[4] == 0)
                    g_9ECA[i].f_5A[3] += amt;
                if (g_9ECA[i].f_5A[3] > 11) g_9ECA[i].f_5A[3] = 11;
                break;
            case 2:
                if (g_9ECA[i].f_5A[4] < 11 && g_9ECA[i].f_5A[3] == 0)
                    g_9ECA[i].f_5A[4] += amt;
                if (g_9ECA[i].f_5A[4] > 11) g_9ECA[i].f_5A[4] = 11;
                break;
            case 3:
                if (g_9ECA[i].f_5A[0] < 11) g_9ECA[i].f_5A[0] += amt;
                if (g_9ECA[i].f_5A[0] > 11) g_9ECA[i].f_5A[0] = 11;
                break;
            case 4:
                if (g_9ECA[i].f_5A[1] < 11) g_9ECA[i].f_5A[1] += amt;
                if (g_9ECA[i].f_5A[1] > 11) g_9ECA[i].f_5A[1] = 11;
                break;
            case 5:
                if (g_9ECA[i].f_5A[2] < 11) g_9ECA[i].f_5A[2] += amt;
                if (g_9ECA[i].f_5A[2] > 11) g_9ECA[i].f_5A[2] = 11;
                break;
            case 6:
            case 7:
            case 8:
                amt = FUN_0FFA8(18) - 1;
                if (amt >= 2 && amt <= 6) {
                    for (m = 0; m <= 4; m++) w[m] = g_9ECA[i].f_5A[m];
                    if (g_9ECA[i].f_66 > 0) w[2] = 0;
                    if (g_9ECA[i].f_67 > 0) w[0] = 0;
                    if (g_9ECA[i].f_68 > 0) w[1] = 0;
                    if (g_9ECA[i].f_6A > 0 || limit - 2 < total) w[3] = 0;
                    if (g_9ECA[i].f_69 > 0 || limit - 2 < total) w[4] = 0;
                    sum = 0;
                    for (m = 0; m <= 4; m++) sum += w[m];
                    if (sum > 0) {
                        amt = FUN_06F96(w, 5) + 2;
                        if (amt == 2) amt = 3;
                        else if (amt == 3) amt = 4;
                        else if (amt == 4) amt = 2;
                        else if (amt == 5) amt = 6;
                        else if (amt == 6) amt = 5;
                        flags[amt] = 1;
                    }
                } else if (amt == 1 || amt == 8 || amt == 13) {
                    if (limit - 1 > total) flags[amt] = 1;
                } else if (amt == 9) {
                    if (limit - 2 > total) flags[amt] = 1;
                } else {
                    flags[amt] = 1;
                }
                break;
            }
            total = g_9ECA[i].f_5A[3] + g_9ECA[i].f_5A[4] + g_9ECA[i].f_5A[0] +
                    g_9ECA[i].f_5A[2] + g_9ECA[i].f_5A[1];
            base = total;
            for (j = 0; j < 18; j++) {
                if (flags[j] != 0) {
                    if (j == 9) total += 3;
                    else if (j == 1 || j == 5 || j == 6 || j == 13 || j == 8) total += 2;
                    else total++;
                }
            }
        }
    }
    cnt = 0;
    for (j = 1; j < g_BD9C; j++)
        if (g_9ECA[j].f_6D != 0) cnt++;
    if ((cnt < 1 || cnt > 2) && g_BD96 > 2 && g_BD9C > 3) {
        goto restart;
        g_M2AD0[7].f_14 = -1;
        g_M2AD0[7].f_0A[4] = 7;
    }
    for (i = 1; i < g_BD9C; i++) {
        if (g_9ECA[i].f_5A[0] > 3 && used[1] == 0) {
            g_9ECA[i].f_16 = 1;
            used[1] = 1;
        } else if (g_9ECA[i].f_5A[2] > 3 && used[3] == 0) {
            g_9ECA[i].f_16 = 3;
            used[3] = 1;
        } else if (g_9ECA[i].f_5A[1] > 3 && used[0] == 0) {
            g_9ECA[i].f_16 = 0;
            used[0] = 1;
        } else if (g_9ECA[i].f_5A[4] > 3 && used[2] == 0) {
            g_9ECA[i].f_16 = 2;
            used[2] = 1;
        } else {
        pick_realm:
            realm = FUN_0FFA8(5) - 1;
            if (used[realm] == 1) goto pick_realm;
            used[realm] = 1;
            g_9ECA[i].f_16 = realm;
        }
    }
}

void far FUN_M46FA6(void)
{
    int w;
    int r;
    int k;
    int n;
    int pick;
    int m;
    int cnt;
    int taken[10];
    int i;

    for (w = 0; w < g_BD9C; w++) {
        for (r = 0; r < 6; r++)
            for (k = 0; k < 40; k++)
                g_9ECA[w].f_264[r][k] = 0;
        for (r = 0; r < 6; r++) {
            if (r == 5) {
                g_9ECA[w].f_264[r][0] = 1;
                g_9ECA[w].f_264[r][1] = 1;
                g_9ECA[w].f_264[r][2] = 1;
                g_9ECA[w].f_264[r][3] = 1;
                g_9ECA[w].f_264[r][4] = 1;
                g_9ECA[w].f_264[r][5] = 1;
                g_9ECA[w].f_264[r][6] = 1;
                g_9ECA[w].f_264[r][7] = 1;
                g_9ECA[w].f_264[r][8] = 1;
                g_9ECA[w].f_264[r][9] = 1;
                g_9ECA[w].f_264[r][10] = 1;
                g_9ECA[w].f_264[r][11] = 1;
                g_9ECA[w].f_264[r][13] = 2;
            } else if (g_9ECA[w].f_5A[r] != 0) {
                if (g_9ECA[w].f_5A[r] == 11) {
                    for (i = 0; i < 40; i++)
                        g_9ECA[w].f_264[r][i] = 1;
                    switch (r) {
                    case 0:
                        for (m = 0; m < 10; m++)
                            g_9ECA[w].f_264[r][m] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_14[0] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_14[1] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_14[2] - 1) % 40] = 2;
                        break;
                    case 4:
                        for (m = 0; m < 10; m++)
                            g_9ECA[w].f_264[r][m] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_7C[0] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_7C[1] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_7C[2] - 1) % 40] = 2;
                        break;
                    case 2:
                        for (m = 0; m < 10; m++)
                            g_9ECA[w].f_264[r][m] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_48[0] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_48[1] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_48[2] - 1) % 40] = 2;
                        break;
                    case 3:
                        for (m = 0; m < 10; m++)
                            g_9ECA[w].f_264[r][m] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_62[0] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_62[1] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_62[2] - 1) % 40] = 2;
                        break;
                    case 1:
                        for (m = 0; m < 10; m++)
                            g_9ECA[w].f_264[r][m] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_2E[0] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_2E[1] - 1) % 40] = 2;
                        g_9ECA[w].f_264[r][(g_M8A42[w].f_2E[2] - 1) % 40] = 2;
                        break;
                    }
                } else {
                    for (i = 0; i < 10; i++)
                        taken[i] = 0;
                    switch (g_9ECA[w].f_5A[r]) {
                    case 1: n = 3; break;
                    case 2: n = 5; break;
                    case 3: n = 6; break;
                    case 4: n = 7; break;
                    case 5: n = 8; break;
                    case 6: n = 9; break;
                    case 7: n = 10; break;
                    case 8: n = 10; break;
                    case 9: n = 10; break;
                    case 10: n = 10; break;
                    }
                    switch (r) {
                    case 0:
                        for (i = 0; i < g_9ECA[w].f_5A[r] - 1; i++)
                            g_9ECA[w].f_264[r][(g_M8A42[w].f_00[i] - 1) % 40] = 2;
                        break;
                    case 3:
                        for (i = 0; i < g_9ECA[w].f_5A[r] - 1; i++)
                            g_9ECA[w].f_264[r][(g_M8A42[w].f_4E[i] - 1) % 40] = 2;
                        break;
                    case 4:
                        for (i = 0; i < g_9ECA[w].f_5A[r] - 1; i++)
                            g_9ECA[w].f_264[r][(g_M8A42[w].f_68[i] - 1) % 40] = 2;
                        break;
                    case 2:
                        for (i = 0; i < g_9ECA[w].f_5A[r] - 1; i++)
                            g_9ECA[w].f_264[r][(g_M8A42[w].f_34[i] - 1) % 40] = 2;
                        break;
                    case 1:
                        for (i = 0; i < g_9ECA[w].f_5A[r] - 1; i++)
                            g_9ECA[w].f_264[r][(g_M8A42[w].f_1A[i] - 1) % 40] = 2;
                        break;
                    }
                    for (cnt = g_9ECA[w].f_5A[r] - 1; cnt < n; ) {
                        i = FUN_0FFA8(10) - 1;
                        if (g_9ECA[w].f_264[r][i] == 0)
                            g_9ECA[w].f_264[r][i] = 1;
                        cnt = 0;
                        for (i = 0; i < 10; i++)
                            if (g_9ECA[w].f_264[r][i] != 0)
                                cnt++;
                    }
                    if (g_9ECA[w].f_5A[r] > 7) {
                        for (i = 0; i < 10; i++)
                            g_9ECA[w].f_264[r][i + 10] = 1;
                    } else {
                        for (i = 0; i < 10; i++)
                            taken[i] = 0;
                        switch (g_9ECA[w].f_5A[r]) {
                        case 1: n = 1; break;
                        case 2: n = 2; break;
                        case 3: n = 3; break;
                        case 4: n = 4; break;
                        case 5: n = 5; break;
                        case 6: n = 6; break;
                        case 7: n = 8; break;
                        case 8: n = 10; break;
                        case 9: n = 10; break;
                        case 10: n = 10; break;
                        }
                        for (i = 0; i < n; i++) {
                        pick10:
                            pick = FUN_0FFA8(10) - 1;
                            if (taken[pick] == 1) goto pick10;
                            taken[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (taken[i] == 1)
                                g_9ECA[w].f_264[r][i + 10] = 1;
                    }
                    if (g_9ECA[w].f_5A[r] > 9) {
                        for (i = 0; i < 10; i++)
                            g_9ECA[w].f_264[r][i + 20] = 1;
                    } else {
                        for (i = 0; i < 10; i++)
                            taken[i] = 0;
                        switch (g_9ECA[w].f_5A[r]) {
                        case 1: n = 0; break;
                        case 2: n = 1; break;
                        case 3: n = 2; break;
                        case 4: n = 3; break;
                        case 5: n = 4; break;
                        case 6: n = 5; break;
                        case 7: n = 6; break;
                        case 8: n = 7; break;
                        case 9: n = 9; break;
                        }
                        for (i = 0; i < n; i++) {
                        pick20:
                            pick = FUN_0FFA8(10) - 1;
                            if (taken[pick] == 1) goto pick20;
                            taken[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (taken[i] == 1)
                                g_9ECA[w].f_264[r][i + 20] = 1;
                    }
                    if (g_9ECA[w].f_5A[r] > 9) {
                        for (i = 0; i < 10; i++)
                            g_9ECA[w].f_264[r][i + 30] = 1;
                    } else {
                        for (i = 0; i < 10; i++)
                            taken[i] = 0;
                        switch (g_9ECA[w].f_5A[r]) {
                        case 1: n = 0; break;
                        case 2: n = 0; break;
                        case 3: n = 1; break;
                        case 4: n = 2; break;
                        case 5: n = 3; break;
                        case 6: n = 4; break;
                        case 7: n = 5; break;
                        case 8: n = 6; break;
                        case 9: n = 7; break;
                        }
                        for (i = 0; i < n; i++) {
                        pick30:
                            pick = FUN_0FFA8(10) - 1;
                            if (taken[pick] == 1) goto pick30;
                            taken[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (taken[i] == 1)
                                g_9ECA[w].f_264[r][i + 30] = 1;
                    }
                }
            }
        }
        g_9ECA[w].f_264[5][0] = 2;
        if (g_9ECA[w].f_75 != 0) {
            g_9ECA[w].f_264[5][6] = 2;
            g_9ECA[w].f_264[5][10] = 2;
        }
    }
}

void far FUN_M47C2B(void)
{
    g_9998->f_00 = 50;
    g_9998->f_02 = 0;
    g_9998->f_08 = 0;
    g_9998->f_0E = 0;
    g_9998->f_10 = 0;
    g_9998->f_18 = 0;
    g_9998->f_1E = 0;
    g_9998->f_24 = 0;
    g_9998->f_2C = 0;
    g_9998->f_32 = 0;
    g_9998->f_38 = 0;
    g_9998->f_3E = 0;
    g_9998->f_44 = 0;
    g_9998->f_4C = 0;
    g_9998->f_50 = 0;
    g_9998->f_54 = 0;
    g_9998->f_58 = 0;
    g_9998->f_5C = 0;
    g_9998->f_60 = 0;
}

void far FUN_M47CED(void)
{
    int i;
    int j;
    int extra;
    int b;
    int c;
    long flags;
    register int a;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 35; j++) {
            g_9232[i][j].f_00 = 0;
            a = 0;
            b = 0;
            c = 0;
            switch (g_M35D0[j].f_02) {
            case 0: a = g_M35D0[j].f_00; break;
            case 1: b = g_M35D0[j].f_00; break;
            case 2: c = g_M35D0[j].f_00; break;
            }
            flags = g_M35D0[j].f_04;
            extra = g_M35D0[j].f_08;
            if (c > 0) {
                a = c;
                b = c;
            }
            while (a > 0 || b > 0) {
                switch (FUN_0FFA8(14)) {
                case 1:
                    if (!(flags & 2) && a > 0) {
                        if (flags & 1) {
                            flags = flags ^1;
                            flags = flags |2;
                        } else
                            flags = flags |1;
                        a--;
                        b--;
                    }
                    break;
                case 2:
                    if (!(flags & 0x10) && a > 0) {
                        if (flags & 8) {
                            flags = flags ^8;
                            flags = flags |0x10;
                        } else
                            flags = flags |8;
                        a--;
                        b--;
                    }
                    break;
                case 3:
                    if (!(flags & 0x400) && a > 0) {
                        if (flags & 0x200) {
                            flags = flags ^0x200;
                            flags = flags |0x400;
                        } else
                            flags = flags |0x200;
                        a--;
                        b--;
                    }
                    break;
                case 4:
                    if (!(flags & 0x80) && a > 0) {
                        if (flags & 0x40) {
                            flags = flags ^0x40;
                            flags = flags |0x80;
                        } else
                            flags = flags |0x40;
                        a--;
                        b--;
                    }
                    break;
                case 5:
                    if (!(flags & 0x10000L) && a > 0) {
                        if (flags & 0x8000L) {
                            flags = flags ^0x8000L;
                            flags = flags |0x10000L;
                        } else
                            flags = flags |0x8000L;
                        a--;
                        b--;
                    }
                    break;
                case 6:
                    if (!(flags & 0x2000) && a > 0) {
                        if (flags & 0x1000) {
                            flags = flags ^0x1000;
                            flags = flags |0x2000;
                        } else
                            flags = flags |0x1000;
                        a--;
                        b--;
                    }
                    break;
                case 7:
                    if (!(flags & 0x80000L) && b > 0 && j != 31) {
                        if ((flags & 0x40000L) && magic_exe_unit_types[j].ranged_attack_type >= 31 && magic_exe_unit_types[j].ranged_attack_type <= 38) {
                            flags = flags ^0x40000L;
                            flags = flags |0x80000L;
                        } else
                            flags = flags |0x40000L;
                        a--;
                        b--;
                    }
                    break;
                case 8:
                    if (!(flags & 0x2000000L) && b > 0) {
                        if (flags & 0x1000000L) {
                            flags = flags ^0x1000000L;
                            flags = flags |0x2000000L;
                        } else
                            flags = flags |0x1000000L;
                        a--;
                        b--;
                    }
                    break;
                case 9:
                    if (b > 0) {
                        extra++;
                        a--;
                        b--;
                    }
                    break;
                case 10:
                    if (!(flags & 0x20000000L) && j != 34) {
                        flags = flags |0x20000000L;
                        a--;
                        b--;
                    }
                    break;
                case 11:
                    if (!(flags & 0x10000000L) && !(magic_exe_unit_types[j].immunities & 0x20)) {
                        flags = flags |0x10000000L;
                        a--;
                        b--;
                    }
                    break;
                case 12:
                    if (!(flags & 0x8000000L)) {
                        flags = flags |0x8000000L;
                        a--;
                        b--;
                    }
                case 13:
                    if (!(flags & 0x4000000L) && a > 0) {
                        if (flags & 0x80000000L) {
                            flags = flags ^0x80000000L;
                            flags = flags |0x4000000L;
                        } else
                            flags = flags |0x80000000L;
                        a--;
                        b--;
                    }
                    break;
                case 14:
                    if (!(flags & 0x400000L) && b > 0) {
                        if (flags & 0x200000L) {
                            flags = flags ^0x200000L;
                            flags = flags |0x400000L;
                        } else
                            flags = flags |0x200000L;
                        a--;
                        b--;
                    }
                    break;
                }
            }
            g_9232[i][j].f_02 = flags;
            g_9232[i][j].f_06 = extra;
            g_9232[i][j].f_07[0] = g_M35D0[j].f_0A;
            g_9232[i][j].f_07[1] = g_M35D0[j].f_0C;
            g_9232[i][j].f_07[2] = g_M35D0[j].f_0E;
            g_9232[i][j].f_07[3] = g_M35D0[j].f_10;
        }
    }
}

void far FUN_BC4B9(void)
{
    g_M63B4 = 0;
    g_M6406 = 0;
    g_M6482 = 0;
    g_M6497 = 0;
    g_M64AC = 0;
    g_M6458 = 0;
    g_M646D = 0;
    g_M6362 = 0;
    g_M61E2 = 0;
    g_M62FB = 0;
}

void far FUN_M483A0(register int i, register int *v)
{
    if (magic_exe_unit_types[i].building_2_or_slots == 2) {
        v[0] = 3; v[1] = 5; v[2] = 6;
    } else if (magic_exe_unit_types[i].building_2_or_slots == 3) {
        v[0] = 4; v[1] = 6;
        v[2] = 6;
    } else {
        if (magic_exe_unit_types[i].building_2_or_slots == 1) { v[0] = 2; v[1] = 5; v[2] = 6; }
        else { v[0] = 1; v[1] = 5; v[2] = 6; }
    }
}

void far FUN_M48411(int player)
{
    if (g_9ECA[player].f_5A[4] != 0 && g_9ECA[player].f_5A[2] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[4] += g_9ECA[player].f_5A[2];
            g_9ECA[player].f_5A[2] = 0;
        } else {
            g_9ECA[player].f_5A[2] += g_9ECA[player].f_5A[4];
            g_9ECA[player].f_5A[4] = 0;
        }
    }
    if (g_9ECA[player].f_5A[4] != 0 && g_9ECA[player].f_5A[0] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[4] += g_9ECA[player].f_5A[0];
            g_9ECA[player].f_5A[0] = 0;
        } else {
            g_9ECA[player].f_5A[0] += g_9ECA[player].f_5A[4];
            g_9ECA[player].f_5A[4] = 0;
        }
    }
    if (g_9ECA[player].f_5A[4] != 0 && g_9ECA[player].f_5A[1] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[4] += g_9ECA[player].f_5A[1];
            g_9ECA[player].f_5A[1] = 0;
        } else {
            g_9ECA[player].f_5A[1] += g_9ECA[player].f_5A[4];
            g_9ECA[player].f_5A[4] = 0;
        }
    }
    if (g_9ECA[player].f_5A[3] != 0 && g_9ECA[player].f_5A[2] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[3] += g_9ECA[player].f_5A[2];
            g_9ECA[player].f_5A[2] = 0;
        } else {
            g_9ECA[player].f_5A[2] += g_9ECA[player].f_5A[3];
            g_9ECA[player].f_5A[3] = 0;
        }
    }
    if (g_9ECA[player].f_5A[3] != 0 && g_9ECA[player].f_5A[0] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[3] += g_9ECA[player].f_5A[0];
            g_9ECA[player].f_5A[0] = 0;
        } else {
            g_9ECA[player].f_5A[0] += g_9ECA[player].f_5A[3];
            g_9ECA[player].f_5A[3] = 0;
        }
    }
    if (g_9ECA[player].f_5A[3] != 0 && g_9ECA[player].f_5A[1] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[3] += g_9ECA[player].f_5A[1];
            g_9ECA[player].f_5A[1] = 0;
        } else {
            g_9ECA[player].f_5A[1] += g_9ECA[player].f_5A[3];
            g_9ECA[player].f_5A[3] = 0;
        }
    }
    if (g_9ECA[player].f_5A[1] != 0 && g_9ECA[player].f_5A[2] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[1] += g_9ECA[player].f_5A[2];
            g_9ECA[player].f_5A[2] = 0;
        } else {
            g_9ECA[player].f_5A[2] += g_9ECA[player].f_5A[1];
            g_9ECA[player].f_5A[1] = 0;
        }
    }
    if (g_9ECA[player].f_5A[1] != 0 && g_9ECA[player].f_5A[0] != 0) {
        if (FUN_0FFA8(2) == 1) {
            g_9ECA[player].f_5A[1] += g_9ECA[player].f_5A[0];
            g_9ECA[player].f_5A[0] = 0;
        } else {
            g_9ECA[player].f_5A[0] += g_9ECA[player].f_5A[1];
            g_9ECA[player].f_5A[1] = 0;
        }
    }
}

int far FUN_M48853(int p1)
{
    register int p = p1;
    register int step = 0;
    register int count = 0;
    long total = 0;

    while (g_9ECA[p].f_25E > total) {
        count++;
        step += 2;
        total += step;
    }
    if (g_9ECA[p].f_6E > 0) count += 10;
    return count;
}

int far FUN_06F96(int *p1, int p2)
{
    int i, remaining, index, j;
    register int *weights;
    register unsigned total;
    weights = p1;
restart:
    total = 0;
    for (i = 0; i < p2; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < p2; j++)
                weights[j] = (unsigned)weights[j] >> 1;
            goto restart;
        }
    }
    if (total == 0) return 0;
    remaining = FUN_0FFA8(total) - weights[0];
    index = 0;
    while (remaining > 0 && index < p2 - 1) {
        index++;
        remaining = remaining - weights[index];
    }
    return index;
}

