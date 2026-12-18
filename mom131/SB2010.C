/* FUN_B29D4 resolves the overland spell a wizard has finished casting: another wizard's Suppress
   Magic, Tranquility or Life Force may counter it, else it takes effect by spell type.
   FUN_B2010 finds the spell of type 2 or 3 whose f_20 is the given value (0x48 for 9..13), or 0.
   FUN_B207C multiplies a value by 1, plus 1 if wizard p has the flag (f_39/f_3A/f_38) for kind
   0/1/2, plus 1 if p has f_40 (no wizard if p is -1). */
#include "MOM.H"

int far FUN_B2010(int p)
{
    int i, r;

    r = 0;
    if (p >= 9 && p <= 13)
        r = 0x48;
    for (i = 1; i < 0xd7 && r == 0; i++) {
        if ((g_912C[i].f_15 == 2 || g_912C[i].f_15 == 3) && g_912C[i].f_20.w == p)
            r = i;
    }
    return r;
}
/* Placeholders for the routines FUN_B29D4 near-calls. FUN_B20F4's body names the strings the
   real routine uses, in its order, so that they and FUN_B29D4's land at their data offsets. */
int far FUN_B207C(int a, int p, int kind)
{
    int m;

    m = 1;
    if (p != -1) {
        switch (kind) {
        case 2:
            if (g_9EF8[p].f_38 > 0)
                m++;
            break;
        case 0:
            if (g_9EF8[p].f_39 > 0)
                m++;
            break;
        case 1:
            if (g_9EF8[p].f_3A > 0)
                m++;
            break;
        default:
            break;
        }
        if (g_9EF8[p].f_40 > 0)
            m++;
    }
    return a * m;
}

int far FUN_B20F4(int a, int b, int c, int d, int e)
{
    char *s;

    s = "SpEcFx";
    s = " has been dispelled.";
    s = "message";
    return a + b + c + d + e;
}

int far FUN_B28AD(int a, int b, int c)
{
    return a - b - c;
}

int far FUN_B29D4(int p)
{
    unsigned char far *fp;
    int tmp, i, v1, v2, v3, v4, v5, ok, flag, x, y, me;
    char buf[20];
    register int id;

    if (p == 0)
        me = 1;
    else
        me = 0;
    ok = 1;
    g_C9F0 = 0;
    id = g_9EF8[p].f_24;
    if (id == 0)
        return 0;
    FUN_08211(buf, 0, g_912C + id);

    for (i = 0; i < g_BD9C && ok == 1; i++) {
        if (g_9EF8[i].f_459 > 0 && i != p) {
            tmp = FUN_B207C(g_9EF8[p].f_22, p, g_912C[id].f_17) + 500;
            tmp = 125000L / tmp;
            if (FUN_0FFA8(250) <= tmp) {
                FUN_B16E5(p, i, id, "Suppress Magic");
                ok = 0;
            }
        }
    }
    if (g_912C[id].f_17 == 2 && ok == 1) {
        for (i = 0; i < g_BD9C && ok == 1; i++) {
            if (g_9EF8[i].f_463 > 0 && i != p) {
                tmp = FUN_B207C(g_9EF8[p].f_22, p, g_912C[id].f_17) + 500;
                tmp = 125000L / tmp;
                if (FUN_0FFA8(250) <= tmp) {
                    FUN_B16E5(p, i, id, "Tranquility");
                    ok = 0;
                }
            }
        }
    }
    if (g_912C[id].f_17 == 4 && ok == 1) {
        for (i = 0; i < g_BD9C && ok == 1; i++) {
            if (g_9EF8[i].f_464 > 0 && i != p) {
                tmp = FUN_B207C(g_9EF8[p].f_22, p, g_912C[id].f_17) + 500;
                tmp = 125000L / tmp;
                if (FUN_0FFA8(250) <= tmp) {
                    FUN_B16E5(p, i, id, "Life Force");
                    ok = 0;
                }
            }
        }
    }
    if (ok == 1) {
        g_CA16 = id;
        if (id == 0xd5) {
            FUN_B94AC(p);
            g_C9F0 = 1;
        } else {
            switch (g_912C[id].f_15) {
            case 0:
                if (g_BD92 < 0x3d4 && (p == 0 || g_BD92 < 0x3b6)) {
                    if (id == 0x2b) {
                        g_C9F0 = 1;
                        FUN_AD52E(p);
                    } else {
                        FUN_97B30(g_912C[id].f_20.w, p, g_9EF8[p].f_00, g_9EF8[p].f_02, g_9EF8[p].f_04, -1);
                        FUN_979A2(g_BD92 - 1);
                    }
                    flag = (id - 1) % 40;
                    flag = flag / 10;
                    if (id != 0x2b && (p == 0 || (g_BDB8 == 1 && g_9FF2[p] == 1 && g_9EF8[0].f_46A > 0))) {
                        FUN_B6C92(g_912C[id].f_20.w, flag, p);
                        g_C9F0 = 1;
                    }
                    g_9EC2[g_BD92 - 1].f_07 = 0;
                    g_9EC2[g_BD92 - 1].f_08 = g_9EC2[g_BD92 - 1].f_04;
                    if (p == 0) {
                        g_BD84 = g_9EC2[g_BD92 - 1].f_00;
                        g_BD82 = g_9EC2[g_BD92 - 1].f_01;
                        g_BD86 = g_9EC2[g_BD92 - 1].f_02;
                        FUN_450AA();
                    }
                    ok = 1;
                } else {
                    if (p == 0) {
                        FUN_08C3F("message", 0, g_C7FC, 0x15, 1, 0x96);
                        FUN_CF636(g_C7FC);
                    }
                    ok = 0;
                }
                break;
            case 4:
                ok = p == 0 ? FUN_50200(3, &v1, &v2, &v3, &v5, &v4, buf)
                            : FUN_E25A2(3, &v1, &v2, &v3, id, p);
                if (ok == 1) {
                    for (i = 0; i < g_BD94; i++) {
                        if (g_9CBC[i].f_0F == g_9EC2[v1].f_00 && g_9CBC[i].f_10 == g_9EC2[v1].f_01 && g_9CBC[i].f_11 == g_9EC2[v1].f_02)
                            ok = FUN_A4AEA(id, i, p, me);
                    }
                }
                if (ok == 1) {
                    if (p == 0 || g_9EC2[v1].f_03 == 0 ||
                        (FUN_6D9A2(g_9EC2[v1].f_00, g_9EC2[v1].f_01, g_9EC2[v1].f_02) && g_BDB8 == 1)) {
                        g_C9F0 = 1;
                        FUN_4A5D0();
                        FUN_B1A03(id);
                        FUN_B1D29(id);
                        FUN_B1D9F(g_9EC2[v1].f_00, g_9EC2[v1].f_01, g_9EC2[v1].f_02);
                        FUN_B16B3();
                    }
                    FUN_65F71(-3, p, g_9EC2[v1].f_03, 8, 0, v1);
                    FUN_A40CE(v1, id);
                }
                break;
            case 1:
            case 15:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    while (flag == 0 && ok == 1) {
                        flag = 1;
                        ok = FUN_50200(0, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            if (g_9EC2[v1].f_18 & g_912C[id].f_20.l) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_06637(g_C7FC, "That unit already has ");
                                FUN_065FE(g_C7FC, buf);
                                FUN_065FE(g_C7FC, " cast on it");
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 7 && (g_9EC2[v1].f_18 & 0x1000L)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x16, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 2 && (g_9EC2[v1].f_18 & 0x400L)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x17, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x29 && (g_9EC2[v1].f_18 & 0x20L)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x18, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if ((g_912C[id].f_15 == 0xf || id == 0x5d) && !FUN_986BD(v1)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_06637(g_C7FC, "Only normal units may have ");
                                FUN_065FE(g_C7FC, buf);
                                FUN_065FE(g_C7FC, " cast on them");
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x63 && (g_01B4[g_9EC2[v1].f_05].f_04 & 8)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0xa4 && (g_01B4[g_9EC2[v1].f_05].f_04 & 0x20)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x83 && (g_01B4[g_9EC2[v1].f_05].f_02 & 8)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x45 && (g_01B4[g_9EC2[v1].f_05].f_02 & 0x20)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x8a && (g_01B4[g_9EC2[v1].f_05].f_06 & 4)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x3e && (g_01B4[g_9EC2[v1].f_05].f_06 & 0x40)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0xb5 && (g_01B4[g_9EC2[v1].f_05].f_06 & 0x800)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x3f && (g_01B4[g_9EC2[v1].f_05].f_06 & 0x1000)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0x1f && (g_01B4[g_9EC2[v1].f_05].f_06 & 0x2000)) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x57, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            if (id == 0xaf && !FUN_986BD(v1) && (g_9EC2[v1].f_17 & 0x20) == 0) {
                                flag = 0;
                                FUN_4A5D0();
                                FUN_B16B3();
                                FUN_06637(g_C7FC, "Only normal units and created undead may have ");
                                FUN_065FE(g_C7FC, buf);
                                FUN_065FE(g_C7FC, " cast on them");
                                FUN_CF636(g_C7FC);
                            }
                        }
                    }
                } else
                    ok = FUN_E1330(0, &v1, id, p);
                if (ok == 1) {
                    if (p == 0) {
                        FUN_4A5D0();
                        FUN_B1D29(id);
                        FUN_B1A03(id);
                        FUN_B1D9F(g_9EC2[v1].f_00, g_9EC2[v1].f_01, g_9EC2[v1].f_02);
                        FUN_B16B3();
                    }
                    g_9EC2[v1].f_18 = g_9EC2[v1].f_18 | g_912C[id].f_20.l;
                    if (id == 0x82)
                        g_9EC2[v1].f_0C = FUN_9761F(v1);
                    if (id == 0xaf)
                        g_9EC2[v1].f_17 = g_9EC2[v1].f_17 | 0x20;
                }
                break;
            case 2:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    while (flag == 0 && ok == 1) {
                        flag = 1;
                        ok = FUN_50200(5, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            if (id == 0xcb) {
                                if (g_9CBC[v1].f_0F == g_9EF8[0].f_00 && g_9CBC[v1].f_10 == g_9EF8[0].f_02 &&
                                    g_9CBC[v1].f_11 == g_9EF8[0].f_04) {
                                    flag = 0;
                                    FUN_B16B3();
                                    FUN_08C3F("message", 0, g_C7FC, 0x19, 1, 0x96);
                                    FUN_CF636(g_C7FC);
                                }
                            } else {
                                fp = g_9CBC[v1].f_43;
                                if (fp[g_912C[id].f_20.w] > 0) {
                                    flag = 0;
                                    FUN_B16B3();
                                    FUN_06637(g_C7FC, "That city already has ");
                                    FUN_065FE(g_C7FC, buf);
                                    FUN_065FE(g_C7FC, " cast on it");
                                    FUN_CF636(g_C7FC);
                                }
                            }
                        }
                    }
                } else
                    ok = FUN_E0F89(5, &v1, id, p);
                if (ok == 1) {
                    if (p == 0 || g_9CBC[v1].f_12 == 0 ||
                        (g_BDB8 == 1 && g_9CB0[g_9CBC[v1].f_11][g_9CBC[v1].f_10][g_9CBC[v1].f_0F] && g_9EF8[0].f_46A > 0)) {
                        g_C9F0 = 1;
                        FUN_B7148(v1, id, p);
                    }
                    if (id == 0xcb) {
                        g_9EF8[p].f_00 = g_9CBC[v1].f_0F;
                        g_9EF8[p].f_02 = g_9CBC[v1].f_10;
                        g_9EF8[p].f_04 = g_9CBC[v1].f_11;
                    } else {
                        fp = g_9CBC[v1].f_43;
                        tmp = g_912C[id].f_20.w;
                        fp[tmp] = p + 1;
                    }
                    if (p == 0 || g_9CBC[v1].f_12 == 0 ||
                        (g_BDB8 == 1 && g_9CB0[g_9CBC[v1].f_11][g_9CBC[v1].f_10][g_9CBC[v1].f_0F] && g_9EF8[0].f_46A > 0))
                        FUN_B73AF(v1, id, p);
                    if (p == 0 && id == 0xc)
                        FUN_45B1F(g_9CBC[v1].f_0F, g_9CBC[v1].f_10, g_9CBC[v1].f_11, 5);
                    if (id == 0x9b)
                        FUN_A8CC9(v1);
                }
                break;
            case 11:
                if (p == 0) {
                    FUN_B6C92(-1, 3, p);
                    x = FUN_8D70B(0x89);
                    FUN_58D6D(1, &x);
                } else {
                    x = FUN_8D70B(0x88 - p);
                    FUN_7DAF0(p, 1, &x);
                }
                g_9990 = 5;
                ok = 1;
                break;
            case 3:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    while (flag == 0 && ok == 1) {
                        ok = FUN_50200(6, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            fp = g_9CBC[v1].f_43;
                            if (fp[g_912C[id].f_20.w] > 0) {
                                FUN_B16B3();
                                FUN_06637(g_C7FC, "That city already has ");
                                FUN_065FE(g_C7FC, buf);
                                FUN_065FE(g_C7FC, " cast on it");
                                FUN_CF636(g_C7FC);
                            } else if (id == 0xb7 && g_9CBC[v1].f_12 < g_BD9C && g_9EF8[g_9CBC[v1].f_12].f_34 > 0) {
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x1a, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            } else
                                flag = 1;
                        }
                    }
                } else
                    ok = FUN_E0F89(6, &v1, id, p);
                if (ok == 1)
                    ok = FUN_A4AEA(id, v1, p, me);
                if (ok == 1) {
                    if (p == 0 || g_9CBC[v1].f_12 == 0 ||
                        (g_BDB8 == 1 && g_9CB0[g_9CBC[v1].f_11][g_9CBC[v1].f_10][g_9CBC[v1].f_0F] && g_9EF8[0].f_46A > 0)) {
                        g_C9F0 = 1;
                        FUN_4A5D0();
                        FUN_07CC2(g_998E);
                        FUN_B7148(v1, id, p);
                    }
                    fp = g_9CBC[v1].f_43;
                    tmp = g_912C[id].f_20.w;
                    fp[tmp] = p + 1;
                    if (p == 0 || g_9CBC[v1].f_12 == 0 ||
                        (g_BDB8 == 1 && g_9CB0[g_9CBC[v1].f_11][g_9CBC[v1].f_10][g_9CBC[v1].f_0F] && g_9EF8[0].f_46A > 0))
                        FUN_B73AF(v1, id, p);
                }
                FUN_A33CE(p, id, v1);
                break;
            case 9:
                g_C9F0 = 1;
                FUN_B79D0(p, id);
                ok = 1;
                fp = g_9EF8[p].f_454;
                tmp = g_912C[id].f_20.w;
                fp[tmp] = p + 1;
                if (id == 0x50)
                    g_912A = p + 1;
                if (id == 0x22)
                    FUN_A8ECE(p);
                if (id == 0x9a)
                    FUN_A8C53(p);
                if (id == 0x9e) {
                    for (i = 0; i < g_BD92; i++) {
                        if (g_9EC2[i].f_03 == p)
                            g_9EC2[i].f_0C = FUN_9761F(i);
                    }
                }
                if (id == 0xd1)
                    FUN_5C048(p);
                FUN_A34FB(p, id, 1);
                break;
            case 5:
                g_C9F0 = 1;
                if (id == 0xd6)
                    FUN_ADCA5(p);
                if (id == 0x55)
                    ok = FUN_A8017(p);
                if (id == 0xa)
                    ok = FUN_A6E16(p);
                if (id == 0xf)
                    ok = FUN_A70B8(p);
                if (id == 0x44)
                    ok = FUN_A52C7(p);
                if (id == 0x13)
                    ok = FUN_A5602(p);
                if (id == 0x1c)
                    ok = FUN_A57CE(p);
                if (id == 0x12)
                    ok = FUN_A7AA2(p);
                if (id == 3)
                    ok = FUN_ADA97(p);
                if (id == 0x1a)
                    ok = FUN_A5B60(p);
                if (id == 0x2f)
                    ok = FUN_A8518(p);
                if (id == 0x37)
                    ok = FUN_A8690(p);
                if (id == 0x48)
                    ok = FUN_A889C(p);
                if (id == 0x4c)
                    ok = FUN_A6F8F(p);
                if (id == 0x5d)
                    ok = FUN_A4EEE(p);
                if (id == 0xba)
                    ok = FUN_A5052(p);
                if (id == 0x62)
                    ok = FUN_A7607(p);
                if (id == 0x77)
                    ok = FUN_A471B(p);
                if (id == 0x84)
                    ok = FUN_ACA3D(p);
                if (id == 0x85)
                    ok = FUN_AC5A0(p);
                if (id == 0x8e)
                    ok = FUN_ABC11(p);
                if (id == 0x4b)
                    ok = FUN_A697D(p);
                if (id == 0xc7)
                    ok = FUN_A6741(p);
                if (id == 0xbb)
                    ok = FUN_A6BD1(p);
                if (id == 0xad)
                    ok = FUN_AD83C(p);
                if (id == 0xd0)
                    ok = FUN_AB9F0(p, 1);
                if (id == 0xd4)
                    ok = FUN_AB9F0(p, 2);
                break;
            case 6:
            case 17:
                if (p == 0) {
                    v1 = 0;
                    for (i = 1; i < g_BD9C; i++) {
                        if (g_9FF2[i] == 1 && g_9CC8[i].f_03 == 1)
                            v1 = 1;
                    }
                    if (v1 == 1) {
                        ok = 1;
                        v1 = FUN_B8101(id);
                    } else {
                        ok = 0;
                        FUN_08C3F("message", 0, g_C7FC, 0x1b, 1, 0x96);
                        FUN_08211(buf, 0, g_912C + id);
                        FUN_065FE(g_C7FC, buf);
                        FUN_065FE(g_C7FC, " spell has failed.");
                        FUN_CF636(g_C7FC);
                    }
                } else {
                    ok = FUN_E36FC(&v1, id, p);
                    if (ok == 1) {
                        switch (g_912C[id].f_20.w) {
                        case 0:
                            y = g_912C[g_9EF8[v1].f_24].f_1A - g_9EF8[v1].f_20;
                            if (g_9EF8[p].f_22E >= y) {
                                if (v1 == 0)
                                    FUN_B16E5(0, p, g_9EF8[0].f_24, "Spell Blast");
                                g_9EF8[p].f_22E -= y;
                                if (g_9EF8[v1].f_24 != 0xd6) {
                                    g_9EF8[v1].f_24 = 0;
                                    g_9EF8[v1].f_20 = 0;
                                    g_9EF8[v1].f_22 = 0;
                                } else
                                    g_9EF8[v1].f_20 = FUN_9807C(v1, 0xd6, 0);
                            }
                            break;
                        case 1:
                            FUN_A4010(v1);
                            break;
                        case 2:
                            FUN_A6DBA(v1);
                            break;
                        case 3:
                            FUN_A8E11(v1);
                            break;
                        }
                    }
                }
                break;
            case 19:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    FUN_4A5D0();
                    FUN_07CC2(g_998E);
                    while (flag == 0 && ok == 1) {
                        ok = FUN_50200(4, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            flag = FUN_B28AD(v1, v2, v3);
                            if (flag == 0) {
                                FUN_B16B3();
                                FUN_08C3F("message", 0, g_C7FC, 0x1c, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                        }
                    }
                } else
                    ok = FUN_E25A2(4, &v1, &v2, &v3, id, p);
                if (ok == 1) {
                    flag = 0;
                    if (p == 0)
                        flag = 1;
                    else {
                        for (i = 0; i < g_BD94 && flag == 0; i++) {
                            if (g_9CBC[i].f_0F == v1 && g_9CBC[i].f_10 == v2 && g_9CBC[i].f_11 == v3) {
                                if (g_9CBC[i].f_12 == 0 ||
                                    (g_BDB8 == 1 && g_9CB0[g_9CBC[i].f_11][g_9CBC[i].f_10][g_9CBC[i].f_0F] && g_9EF8[0].f_46A > 0)) {
                                    g_C9F0 = 1;
                                    flag = 1;
                                    FUN_4A5D0();
                                    FUN_07CC2(g_998E);
                                }
                            }
                        }
                    }
                    for (i = 0; i < g_BD92 && flag == 0; i++) {
                        if (g_9EC2[i].f_00 == v1 && g_9EC2[i].f_01 == v2 && g_9EC2[i].f_02 == v3) {
                            if (g_9EC2[i].f_03 == 0 ||
                                (FUN_6D9A2(g_9EC2[i].f_00, g_9EC2[i].f_01, g_9EC2[i].f_02) && g_BDB8 == 1 &&
                                 g_9EF8[0].f_46A > 0)) {
                                flag = 1;
                                g_C9F0 = 1;
                                FUN_4A5D0();
                                FUN_07CC2(g_998E);
                            }
                        }
                    }
                    if (flag == 1) {
                        g_C9F0 = 1;
                        FUN_B1D29(id);
                        FUN_B1A03(id);
                        FUN_B1D9F(v1, v2, v3);
                        FUN_B16B3();
                        FUN_07CF0(g_998E);
                    }
                    if (g_9EF8[p].f_44 > 0)
                        g_9EF8[p].f_22 *= 2;
                    if (id == 0x34)
                        g_9EF8[p].f_22 *= 3;
                    FUN_B20F4(v1, v2, v3, p, g_9EF8[p].f_22);
                }
                break;
            case 20:
                if (p == 0)
                    ok = FUN_B5DC0(id, p);
                else {
                    ok = FUN_E1BB3(&v1, &v2, id, p);
                    if (ok == 1) {
                        if (g_9EF8[p].f_44 > 0)
                            g_9EF8[p].f_22 *= 2;
                        if (id == 0x3d)
                            g_9EF8[p].f_22 *= 3;
                        tmp = FUN_B48EE(v2);
                        x = FUN_B207C(g_912C[tmp].f_1A, v1, g_912C[tmp].f_17) + g_9EF8[p].f_22;
                        x = 250L * g_9EF8[p].f_22 / x;
                        if (FUN_0FFA8(250) <= x) {
                            fp = g_9EF8[v1].f_454;
                            fp[g_912C[tmp].f_20.w] = 0;
                            FUN_B16E5(v1, p, tmp, "Disjunction");
                        }
                    }
                }
                break;
            default:
                break;
            }
        }
    }
    if (ok == 1) {
        flag = -1;
        for (i = 0; i < g_BD9C; i++) {
            if (g_9EF8[i].f_45C > 0 && i != p)
                flag = i;
        }
        if (flag >= 0 && (g_912C[id].f_17 == 2 || g_912C[id].f_17 == 4)) {
            g_C9F0 = 1;
            FUN_A6061(p);
        }
    }
    g_9EF8[p].f_20 = 0;
    g_9EF8[p].f_22 = 0;
    g_9EF8[p].f_24 = 0;
}

/* Placeholder. */
int far FUN_B48EE(int a) { return 0; }

