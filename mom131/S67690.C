/*
 * FUN_67A20: unless g_9ECA[g_BD8C].f_52 is 0xD6 (returns 0), for each active pair i/j (g_9CC8 f_03 1) with f_128 1, on a 1-in-(15-2*g_BD96) roll scores f_1A0+f_152+g_1FC8 bonus+random and sets f_158 to 2 or 1 via FUN_65D6B or trades via FUN_A3252/FUN_65CBF, may call FUN_65F71 and FUN_65DE2, then FUN_65F28 x3, FUN_65CE3, FUN_68A41 and FUN_6911D; then for pairs at f_158 2 calls FUN_6652C(j, k) for each third k at f_158 3 with i but not with j.
 * FUN_6823F: prepares the display and draws g_C3E4 at (38, 140), adjusting text spacing if its height exceeds 39.
 */
#include "MOM.H"
void far FUN_67690(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_67A20(void)
{
    int i;
    int j;
    int base;
    int k;
    int ca;
    int cb;
    int ra;
    int rb;
    int v;

    if (g_9ECA[g_BD8C].f_52 == 0xD6)
        return 0;
    for (i = 1; i < g_BD9C; i++) {
        for (j = 1; j < g_BD9C; j++) {
            if (g_9CC8[i].f_03 != 1) continue;
            if (g_9CC8[j].f_03 != 1) continue;
            if (i == j) continue;
            if (FUN_0FFA8(15 - g_BD96 * 2) != 1) continue;
            if (g_9ECA[i].f_128[j] != 1) continue;
            base = g_9ECA[i].f_1A0[j] + g_9ECA[i].f_152[j] + g_1FC8[g_9ECA[j].f_18];
            v = base + FUN_0FFA8(100);
            v = v + (FUN_0FFA8(5) + 3) * g_BD96;
            if (g_9ECA[i].f_158[j] == 1)
                v += 10;
            if (g_9ECA[i].f_158[j] == 2)
                v += 20;
            if (v + g_9ECA[i].f_12E[j] > 150 && g_9ECA[i].f_158[j] != 2) {
                FUN_65D6B(i, j, 2);
            } else if (v + g_9ECA[i].f_12E[j] > 150 && g_9ECA[i].f_158[j] != 1) {
                FUN_65D6B(i, j, 1);
            } else if (g_9ECA[i].f_146[j] + 80 < v) {
                ra = FUN_A3252(i, j, 1, g_C3B8);
                ca = g_C3B8[0];
                rb = FUN_A3252(j, i, 1, g_C3B8);
                cb = g_C3B8[0];
                if (ra > 0 && rb > 0) {
                    FUN_65CBF(j, ca);
                    FUN_65CBF(i, cb);
                }
            }
            if (FUN_0FFA8(20) == 1)
                FUN_65F71(FUN_0FFA8(5) + 5, i, j, 1, 0, 0);
            if (g_9ECA[i].f_158[j] == 3 && g_C3EA + g_9ECA[i].f_13A[j] > 100)
                FUN_65DE2(i, j);
            FUN_65F28(i, j);
            FUN_65F28(i, j);
            FUN_65F28(i, j);
            FUN_65CE3();
            FUN_68A41(i, j);
            if (g_9ECA[i].f_16A[j] == 0)
                FUN_6911D(j, i);
        }
    }
    for (i = 1; i < g_BD9C; i++) {
        for (j = 1; j < g_BD9C; j++) {
            if (g_9CC8[i].f_03 != 1) continue;
            if (g_9CC8[j].f_03 == 1 && g_9ECA[i].f_158[j] == 2) {
                for (k = 1; k < g_BD9C; k++) {
                    if (g_9CC8[k].f_03 == 1 && k != i && k != j
                        && g_9ECA[k].f_158[i] == 3 && g_9ECA[k].f_158[j] != 3)
                        FUN_6652C(j, k);
                }
            }
        }
    }
}

int far FUN_67DB6(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_6823F(void)
{
    int height;
    FUN_1278A();
    FUN_1295D();
    FUN_64AC1();
    FUN_13913(95, 1, g_9918);
    FUN_64FAD();
    FUN_0C54E(4, 4);
    FUN_0C62F(0);
    FUN_0C701(187);
    FUN_0C63A(1);
    height = FUN_0ECA8(245, g_C3E4);
    if (height > 39)
        FUN_0C63A(0);
    FUN_0E3D1(38, 140, 245, g_C3E4, 0);
}

void far FUN_682D9(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

