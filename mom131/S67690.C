/*
 * FUN_67690: runs the diplomacy screen with player g_C3FE for its pending message g_9ECA f_16A (none for 54 or 1), redirecting treaty/exchange proposals to FUN_67DB6 and applying the reply (treaties, gifts, relation penalties), looping until done, then restores the main screen.
 * FUN_67A20: unless g_9ECA[g_BD8C].f_52 is 0xD6 (returns 0), for each active pair i/j (g_9CC8 f_03 1) with f_128 1, on a 1-in-(15-2*g_BD96) roll scores f_1A0+f_152+g_1FC8 bonus+random and sets f_158 to 2 or 1 via FUN_65D6B or trades via FUN_A3252/FUN_65CBF, may call FUN_65F71 and FUN_65DE2, then FUN_65F28 x3, FUN_65CE3, FUN_68A41 and FUN_6911D; then for pairs at f_158 2 calls FUN_6652C(j, k) for each third k at f_158 3 with i but not with j.
 * FUN_67DB6: shows the diplomacy message g_C3EC for player g_C3FE with its reply choices (Accept/Reject, Agree/Forget It, or offered units), may sweeten a refusal with an extra offer, and returns the chosen reply or -1 for cancel.
 * FUN_6823F: prepares the display and draws g_C3E4 at (38, 140), adjusting text spacing if its height exceeds 39.
 * FUN_682D9: loads a diplomacy message, expands its substitution codes using the selected player's data, and caches the result.
 */
#include "MOM.H"
int g_C3C4;
int g_C3C6;
int g_C3C8;
int *g_C3CA;
int *g_C3CC;
char g_C3CE[4];
int g_C3D2;
int g_C3D4;
int g_C3D6;
int g_C3D8;
char g_C3DA[2];
int g_C3DC;
int g_C3DE;
int g_C3E0;
char *g_C3E2;
char *g_C3E4;
int g_C3E6;
int g_C3E8;
int g_C3EA;
int g_C3EC;
int g_C3EE;
char *g_C3F0[7];
int g_C3FE;
int g_C400;
int g_C402;
int g_C404;
int far FUN_67690(void)
{
    int field;
    int ok;
    register int input;
    register int done;

    FUN_65C47();
    g_C3D4 = -1;
    g_C3DE = -1;
    g_C3E0 = 0;
    FUN_0F818();
    done = 0;
    FUN_224B9(37, 672, 3);
    FUN_1FC82(1);
    FUN_1E9D3();
    g_C3EE = 6;
    g_C3EC = g_9ECA[0].f_16A[g_C3FE];
    g_9C8E = 0;
    if (g_C3EC == 54 || g_C3EC == 1)
        return 0;
    if (g_C3EC == 0) {
        g_C3EE = 0;
        FUN_65490();
    }
    FUN_64C83();
    g_C3EA = -1;
    if ((g_C3EC >= 45 && g_C3EC <= 50) || g_C3EC == 2 || g_C3EC == 47) {
        g_C3E8 = g_C3EC;
        g_C3EC = 42;
        g_C3EE = 2;
        g_C3E6 = g_9ECA[0].f_22A[g_C3FE];
    }
    field = -1000;
    while (!done) {
        FUN_07246();
        input = FUN_1FC38();
        switch (g_C3EE) {
        case 2:
            if (input == -1 || input == field) {
                ok = FUN_6593A();
                if (ok) {
                    g_C3EC = g_C3E8;
                    g_C3EA = -1;
                    input = FUN_67DB6();
                    if (input == 0) {
                        if (g_C3EC == 45)
                            FUN_65D6B(0, g_C3FE, 1);
                        if (g_C3EC == 46)
                            FUN_65D6B(0, g_C3FE, 2);
                        if (g_C3EC == 49) {
                            FUN_65DE2(0, g_C3FE);
                            if (g_9ECA[0].f_152[g_C3FE] < 80)
                                g_9ECA[0].f_152[g_C3FE] += 20;
                            g_9ECA[g_C3FE].f_152[0] = g_9ECA[0].f_152[g_C3FE];
                            FUN_65F28(0, g_C3FE);
                            FUN_65F28(0, g_C3FE);
                        }
                        if (g_C3EC == 47)
                            FUN_6652C(0, g_C3E6);
                        if (g_C3EC == 45 || g_C3EC == 46 || g_C3EC == 49) {
                            FUN_40478(g_BD8C, g_9ECA[0].f_21E[g_C3FE]);
                            if (g_9ECA[0].f_1BE[g_C3FE] != 0)
                                FUN_65CBF(0, g_9ECA[0].f_1BE[g_C3FE]);
                        }
                    } else {
                        if (g_C3EC == 47)
                            FUN_66736(g_C3FE, 0);
                    }
                    if (input > -1 && g_C3EC == 48)
                        FUN_65CBF(0, g_9ECA[0].f_1D0[g_C3FE][input]);
                }
                FUN_65F28(0, g_C3FE);
                if (g_C3EC == 45 || g_C3EC == 46)
                    g_9ECA[0].f_12E[g_C3FE] -= FUN_0FFA8(30) + 20;
                if (g_C3EC == 49)
                    g_9ECA[0].f_13A[g_C3FE] -= FUN_0FFA8(50) + 50;
                if (g_C3EC == 48)
                    g_9ECA[0].f_146[g_C3FE] -= FUN_0FFA8(30) + 20;
                done = 1;
            }
            break;
        case 6:
            FUN_6423A(g_C3EC, 3);
            done = 1;
            break;
        case 0:
            if (input == -1)
                done = 1;
            if (input == field) {
                FUN_63B23();
                done = 1;
            }
            break;
        }
        FUN_1E9D3();
        field = -1000;
        switch (g_C3EE) {
        case 0:
        case 1:
        case 2:
            field = FUN_1DCC9(0, 0, 319, 199, "", -1);
            break;
        }
        if (!done) {
            FUN_6395A();
            FUN_06DC3();
            FUN_0726C(3);
        }
    }
    FUN_24A57();
    FUN_22515();
    FUN_1E9D3();
    g_9990 = 6;
    FUN_DBAA0();
    FUN_3A631();
    FUN_45064();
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
    int sel;
    int def;
    int unused;
    int cancel;
    int roll;
    char buf[80];
    int i;
    int height;

    FUN_682D9(g_C3EC, g_C3FE);
    cancel = -1000;
    for (i = 0; i < 7; i++)
        FUN_06637(g_C3F0[i], "[ ");
    switch (g_C3EC) {
    case 45:
    case 46:
    case 49:
        FUN_065FE(g_C3F0[0], "Accept");
        FUN_065FE(g_C3F0[1], "Reject");
        g_C3F0[2][0] = 0;
        def = 1;
        break;
    case 47:
        FUN_065FE(g_C3F0[0], "Agree");
        FUN_065FE(g_C3F0[1], "Forget It");
        g_C3F0[2][0] = 0;
        def = 1;
        break;
    case 48:
        i = 0;
        for (i = 0; i < g_9ECA[0].f_218[g_C3FE] && i < 4; i++) {
            FUN_08211(buf, 0, g_912C + g_9ECA[0].f_1D0[g_C3FE][i]);
            FUN_065FE(g_C3F0[i], buf);
        }
        cancel = i;
        FUN_065FE(g_C3F0[cancel], "Forget It");
        g_C3F0[cancel + 1][0] = 0;
        def = cancel;
        FUN_682D9(g_C3EC, g_C3FE);
        break;
    }
    FUN_224B9(47, 688, 3);
    FUN_1FC82(1);
    sel = def;
    FUN_0C54E(4, 4);
    FUN_0C62F(0);
    FUN_0C701(187);
    FUN_0C63A(1);
    height = FUN_0ECA8(245, g_C3E4);
    if (height > 39) {
        FUN_0C63A(0);
        height = FUN_0ECA8(245, g_C3E4);
    }
    if (g_C3EC == 2 || g_C3EC == 48) {
        FUN_1E9D3();
        unused = FUN_1DCC9(0, 0, 319, 199, "", -1);
        while (!FUN_1FC38()) {
            FUN_07246();
            FUN_6823F();
            FUN_06DC3();
            FUN_0726C(3);
        }
        sel = 1;
        if (g_C3EC == 48) {
            FUN_06637(g_C3E4, "In exchange you will receive:");
            FUN_0DE88(1, 4, 3);
            FUN_0C701(187);
            sel = FUN_1F4B7(38, 147, 245, "", g_C3F0[0], 100, &sel, 0, 15, 11, 0, 0, 0, -1);
        }
    } else {
        FUN_0DE88(1, 4, 3);
        FUN_0C701(187);
        sel = FUN_1F4B7(38, height + 133, 245, "", g_C3F0[0], 100, &sel, 0, 15, 11, 0, 0, 0, -1);
        if (sel == 1 || sel == -1) {
            if (g_9ECA[0].f_1BE[g_C3FE] != 0 || g_9ECA[0].f_21E[g_C3FE] != 0) {
                roll = FUN_0FFA8(2);
                if (roll == 1)
                    FUN_06637(g_C3E4, "What if we were to also offer ");
                else
                    FUN_06637(g_C3E4, "Perhaps you would reconsider if we also provided ");
                FUN_639F9(g_9ECA[0].f_1BE[g_C3FE], g_9ECA[0].f_21E[g_C3FE]);
                if (roll == 1)
                    FUN_065FE(g_C3E4, " as an incentive");
                FUN_065FE(g_C3E4, "?");
                FUN_0C54E(4, 4);
                FUN_0C62F(0);
                FUN_0C701(187);
                FUN_0C63A(1);
                height = FUN_0ECA8(245, g_C3E4);
                if (height > 39) {
                    FUN_0C63A(0);
                    height = FUN_0ECA8(245, g_C3E4);
                }
                FUN_0DE88(1, 4, 3);
                FUN_0C701(187);
                if (g_C3EC == 47)
                    sel = 0;
                else
                    sel = 1;
                sel = FUN_1F4B7(38, height + 133, 245, "", g_C3F0[0], 100, &sel, 0, 15, 11, 0, 0, 0, -1);
            }
        }
    }
    if (sel == -1)
        sel = def;
    if (sel == cancel)
        sel = -1;
    FUN_224B9(37, 672, 3);
    FUN_1FC82(1);
    return sel;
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

void far FUN_682D9(int message, int player)
{
    int i, unused, entry;
    char buf[30];
    register int pos = 0;
    unused = 0;
    entry = message;
    if (g_C3EA == -1) {
        FUN_08C3F("DIPLOMSG", 0, (char *)&g_C400, message, 1, 6);
        if (g_BD9C == 2) g_C3EA = FUN_0FFA8(g_C404) - 2;
        else g_C3EA = FUN_0FFA8(g_C404) - 1;
        if (g_C3EA < 0) g_C3EA = 0;
        FUN_08C3F("DIPLOMSG", 1, g_C3E2, g_C3EA + entry * 15, 1, 200);
        for (i = 0; i < 200 && g_C3E2[i] != 0; i++) {
            g_C3E4[pos] = g_C3E2[i];
            switch ((unsigned char)g_C3E4[pos]) {
            case 128: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_9ECA[0].f_01); pos = FUN_06699(g_C3E4); break;
            case 129: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_9ECA[player].f_01); pos = FUN_06699(g_C3E4); break;
            case 130: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_9ECA[g_9ECA[0].f_170[player]].f_01); pos = FUN_06699(g_C3E4); break;
            case 131: FUN_08211(g_C3E4 + pos, 0, (struct s_912C far *)&g_9CBC[g_9ECA[0].f_17C[player]]); pos = FUN_06699(g_C3E4); break;
            case 132: FUN_06637(g_C3E4 + pos, g_0156[g_9CBC[g_9ECA[0].f_17C[player]].f_13]); pos = FUN_06699(g_C3E4); break;
            case 133: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_9ECA[g_9ECA[0].f_22A[player]].f_01); pos = FUN_06699(g_C3E4); break;
            case 135: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_9ECA[g_9ECA[0].f_194[player]].f_01); pos = FUN_06699(g_C3E4); break;
            case 136: g_C3E4[pos] = 0; FUN_05CD0(g_9ECA[0].f_23C[player], buf, 10); FUN_065FE(g_C3E4, buf); pos = FUN_06699(g_C3E4); break;
            case 137: g_C3E4[pos] = 0; FUN_08211(buf, 0, &g_912C[g_9ECA[0].f_1C4[player]]); FUN_065FE(g_C3E4, buf); pos = FUN_06699(g_C3E4); break;
            case 138: g_C3E4[pos] = 0; FUN_05CD0(g_9ECA[0].f_23C[player], buf, 10); FUN_065FE(g_C3E4, buf); FUN_065FE(g_C3E4, " gold"); pos = FUN_06699(g_C3E4); break;
            case 139: g_C3E4[pos] = 0; if (g_9ECA[0].f_18E[player] == 2) FUN_065FE(g_C3E4, "Alliance"); else if (g_9ECA[0].f_18E[player] == 1) FUN_065FE(g_C3E4, "Wizard Pact"); else FUN_065FE(g_C3E4, "treaty"); pos = FUN_06699(g_C3E4); break;
            case 140: g_C3E4[pos] = 0; FUN_08211(buf, 0, &g_912C[g_9ECA[0].f_170[player]]); FUN_065FE(g_C3E4, buf); pos = FUN_06699(g_C3E4); break;
            case 141: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_019C[g_9ECA[0].f_170[player]].f_00); pos = FUN_06699(g_C3E4); break;
            case 142: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, FUN_62B9B((int)g_019C[g_9ECA[0].f_170[player]].f_00)); pos = FUN_06699(g_C3E4); break;
            case 143: g_C3E4[pos] = 0; if (g_9ECA[0].f_158[player] == 2) FUN_065FE(g_C3E4, "Alliance"); else if (g_9ECA[0].f_158[player] == 1) FUN_065FE(g_C3E4, "Wizard Pact"); else FUN_065FE(g_C3E4, "treaty"); pos = FUN_06699(g_C3E4); break;
            case 144: g_C3E4[pos] = 0; FUN_05CD0(g_BD90 / 12 + 1400, buf, 10); FUN_065FE(g_C3E4, buf); pos = FUN_06699(g_C3E4); break;
            case 145: g_C3E4[pos] = 0; FUN_08211(buf, 0, &g_912C[g_C3C8]); FUN_065FE(g_C3E4, buf); pos = FUN_06699(g_C3E4); break;
            case 146: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_9ECA[g_C3C4].f_01); pos = FUN_06699(g_C3E4); break;
            case 147: g_C3E4[pos] = 0; FUN_065FE(g_C3E4, g_9ECA[g_C3E6].f_01); pos = FUN_06699(g_C3E4); break;
            case 148: g_C3E4[pos] = 0; FUN_05CD0(g_C3C6, buf, 10); FUN_065FE(g_C3E4, buf); pos = FUN_06699(g_C3E4); break;
            default: pos++; break;
            }
        }
        g_C3E4[pos] = 0;
        FUN_06637(g_C3E2, g_C3E4);
        FUN_64A7C(g_C400);
        g_C3E0 = g_C402;
    } else FUN_06637(g_C3E4, g_C3E2);
}

