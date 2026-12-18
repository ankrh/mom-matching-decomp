/* FUN_83180(): runs FUN_F2840, FUN_1278A and FUN_767A0, calls FUN_13913(16, 10, g_946E), then FUN_1291A.
   FUN_831AD(): runs FUN_1295D, then calls FUN_923B5(16, 10, g_C8AC).
   FUN_831CB(caster): casts a combat spell for battle unit caster (below 20) or player caster - 20:
   picks the spell, works out its cost, lets Counter Magic and a node try to stop it, then casts it. */
#include "MOM.H"

void far FUN_83180(void)
{
    FUN_F2840();
    FUN_1278A();
    FUN_767A0();
    FUN_13913(16, 10, g_946E);
    FUN_1291A();
}

void far FUN_831AD(void)
{
    FUN_1295D();
    FUN_923B5(16, 10, g_C8AC);
}
int far FUN_831CB(int unit)
{
    int spell, amt;
    int v2, v4, v6, v8, va, vc, ve, pl, v12, v14, v16, ret, flag, hits;

    ret = 1;
    flag = 0;
    g_C8AC = unit;
    if (unit > 19) {
        pl = unit - 20;
    } else {
        pl = g_922A[unit].f_35;
        hits = g_922A[unit].f_40;
    }
    if (unit == 25)
        return ret;

    if (pl == 0 && g_C432 == 0) {
        spell = 0;
        flag = 0;
        if (unit < 20) {
            if (g_922A[unit].f_1A & 4) { spell = 0x68; flag = 1; }
            if (g_922A[unit].f_1A & 2) { spell = 0x60; flag = 1; }
            if (g_922A[unit].f_1A & 0x10) { spell = 5; flag = 1; }
            if (g_922A[unit].f_1A & 1) { spell = 0x7d; flag = 1; }
            if (g_922A[unit].f_18 & 0x1800) {
                if (g_BD92 < 1000) {
                    FUN_87BAA(unit);
                    g_922A[unit].f_07 = 0;
                    return 1;
                } else {
                    return 0;
                }
            }
        }
        if (spell == 0) {
            v2 = FUN_9122D(unit);
            if (v2 == 0)
                return 0;
            do {
                FUN_83180();
                spell = FUN_83F12(unit, &v8);
                if (spell <= 0 || g_912C[spell].f_15 < 0x11) {
                    g_9C8E = 3;
                    FUN_83180();
                }
            } while (FUN_846C8(spell) != 0);
            if (g_912C[spell].f_15 < 0x11 || flag == 1) {
                FUN_F2840();
                FUN_1278A();
                FUN_767A0();
                FUN_06DC3();
            }
        }
    } else {
        FUN_BBB4E();
        if (unit < 20 && g_922A[unit].f_41 > 0 && g_922A[unit].f_54 == 0x6b)
            spell = g_9136[g_9EF8[pl].f_58[g_9EC2[g_922A[unit].f_30].f_06].f_00].f_2B;
        else
            spell = FUN_B9B60(unit);
        if (spell > 0 && unit < 20) {
            g_922A[unit].f_43 = unit;
            if (g_922A[unit].f_35 != 0)
                g_C8B0 = -1;
        }
    }

    if (spell != 0) {
        if (g_912C[spell].f_15 >= 0x11 && flag == 0) {
            if (pl == 0 && g_C432 == 0) {
                v2 = g_9EF8[0].f_20;
                v4 = g_9EF8[0].f_24;
                g_9EF8[0].f_24 = spell;
                if (unit > 19)
                    g_9EF8[0].f_20 = FUN_9807C(0, spell, 1);
                else
                    g_9EF8[0].f_20 = g_912C[spell].f_1A;
                amt = FUN_B54BD(spell, v8, unit);
                if (unit > 19)
                    v6 = amt - (int)(amt * (long)FUN_98189(pl, spell) / 100);
                else
                    v6 = amt;
                g_9EF8[0].f_20 = v2;
                g_9EF8[0].f_24 = v4;
                FUN_F2840();
                FUN_1278A();
                FUN_767A0();
                FUN_06DC3();
            } else {
                if (unit > 19) {
                    amt = g_9EF8[pl].f_1E;
                    if (g_912C[spell].f_1A << 2 < amt)
                        amt = g_912C[spell].f_1A << 2;
                    v12 = FUN_84EAD(pl);
                    if ((int)(10L * g_9EF8[pl].f_22E / v12) < amt + g_912C[spell].f_1A)
                        amt = (int)(10L * g_9EF8[pl].f_22E / v12) - g_912C[spell].f_1A;
                } else {
                    amt = hits - g_912C[spell].f_1A;
                    if (g_912C[spell].f_1A << 2 < amt)
                        amt = g_912C[spell].f_1A << 2;
                }
                v14 = g_912C[spell].f_1A;
                v12 = 0;
                if (spell == 0xa7 || spell == 0x40)
                    v12 = (FUN_0FFA8(amt / 5 + 1) - 1) * 5;
                else if (spell == 0x30)
                    v12 = (FUN_0FFA8(amt / 5 + 1) - 1) * 5;
                else
                    v12 = amt;
                amt = v14 + v12;
                if (unit > 19)
                    v6 = amt - (int)(amt * (long)FUN_98189(pl, spell) / 100);
                else
                    v6 = amt;
            }
        } else {
            if (unit > 19)
                amt = FUN_9807C(pl, spell, 1);
            else
                amt = g_912C[spell].f_1A;
            v6 = amt;
        }

        if (spell != 5 || flag != 1) {
            if (pl == g_C586) {
                vc = 0x15;
                v16 = g_C584;
            } else {
                vc = 0x14;
                v16 = g_C586;
            }
            if (g_922E[vc] > 0) {
                if (FUN_AEA76(g_922E[vc], amt, pl, g_912C[spell].f_17)) {
                    FUN_1278A();
                    FUN_767A0();
                    FUN_06DC3();
                    FUN_127E3();
                    FUN_AE73A(unit, v16, spell, "Counter Magic");
                    if (unit > 19) {
                        vc = FUN_84EAD(unit - 20);
                        g_9EF8[unit - 20].f_1E -= v6;
                        g_9EF8[unit - 20].f_22E -= v6 * vc / 10;
                    } else {
                        if (flag == 1) {
                            if (spell == 0x68) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 4;
                            if (spell == 0x60) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 2;
                            if (spell == 0x7d) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 1;
                        } else {
                            if (g_922A[unit].f_41 > 0 &&
                                g_9136[g_9EF8[pl].f_58[g_9EC2[g_922A[unit].f_30].f_06].f_00].f_2B == spell)
                                g_922A[unit].f_41 = g_922A[unit].f_41 - 1;
                            else
                                hits -= v6;
                            if (hits < 0)
                                hits = 0;
                        }
                        g_922A[unit].f_07 = 0;
                    }
                    ret = 2;
                    spell = -1;
                }
                g_922E[vc] = g_922E[vc] - 5;
                if (g_922E[vc] < 0) {
                    g_922E[vc] = 0;
                    FUN_744A0();
                }
            }

            if (g_9274->f_14F2 == 9)
                vc = 1;
            else if (g_9274->f_14F2 == 10)
                vc = 2;
            else if (g_9274->f_14F2 == 11)
                vc = 0;
            else
                vc = -1;
            if (pl < g_BD9C && g_9EF8[pl].f_42 > 0)
                vc = -1;

            if (vc > -1 && spell > -1 && g_912C[spell].f_17 != vc) {
                if (FUN_AEA76(0x32, amt, pl, g_912C[spell].f_17)) {
                    FUN_1278A();
                    FUN_767A0();
                    FUN_06DC3();
                    FUN_127E3();
                    FUN_AE73A(unit, 5, spell, "");
                    if (unit > 19) {
                        vc = FUN_84EAD(unit - 20);
                        g_9EF8[unit - 20].f_1E -= amt;
                        g_9EF8[unit - 20].f_22E -= amt * vc / 10;
                    } else {
                        if (flag == 1) {
                            if (spell == 0x68) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 4;
                            if (spell == 0x60) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 2;
                            if (spell == 0x7d) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 1;
                        } else {
                            if (g_922A[unit].f_41 > 0 &&
                                g_9136[g_9EF8[pl].f_58[g_9EC2[g_922A[unit].f_30].f_06].f_00].f_2B == spell)
                                g_922A[unit].f_41 = g_922A[unit].f_41 - 1;
                            else
                                hits -= v6;
                            if (hits < 0)
                                hits = 0;
                        }
                        g_922A[unit].f_07 = 0;
                    }
                    ret = 2;
                    spell = 0;
                }
            }
        }
    }

    if (spell > 0) {
        if (g_912C[spell].f_15 != 10 && g_912C[spell].f_15 != 0x15 &&
            g_912C[spell].f_15 != 0x13 && g_912C[spell].f_15 != 2 && spell != 0xc3) {
            if (pl == 0 && g_C432 == 0) {
                va = FUN_85BF7(spell, &vc, &ve);
            } else {
                va = FUN_80330(spell, pl, &vc, &ve);
                if (va != 99) {
                    vc = g_922A[va].f_44;
                    ve = g_922A[va].f_46;
                }
            }
        } else {
            va = 99;
            vc = 0;
            ve = 0;
        }
        if (va != 999) {
            FUN_81DBE(spell, va, unit, vc, ve, amt, 1);
            ret = 2;
            if (unit > 19) {
                vc = FUN_84EAD(unit - 20);
                g_9EF8[unit - 20].f_1E -= v6;
                g_9EF8[unit - 20].f_22E -= v6 * vc / 10;
            } else {
                if (flag == 1) {
                    if (spell == 0x68) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 4;
                    if (spell == 5) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 0x10;
                    if (spell == 0x60) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 2;
                    if (spell == 0x7d) g_922A[unit].f_1A = g_922A[unit].f_1A ^ 1;
                } else {
                    if (g_922A[unit].f_41 > 0 &&
                        g_9136[g_9EF8[pl].f_58[g_9EC2[g_922A[unit].f_30].f_06].f_00].f_2B == spell)
                        g_922A[unit].f_41 = g_922A[unit].f_41 - 1;
                    else
                        hits -= v6;
                    if (hits < 0)
                        hits = 0;
                }
                g_922A[unit].f_07 = 0;
            }
        }
    }

    if (unit < 20) {
        g_922A[unit].f_40 = hits;
        if (hits < 3 && g_922A[unit].f_03 == 0) {
            g_922A[unit].f_01 = 0;
            g_922A[unit].f_02 = -1;
        }
    }
    return ret;
}

/* Placeholders. */
int far FUN_83F12(int a, int *b) { return 0; }
int far FUN_846C8(int a) { return 0; }
int far FUN_84EAD(int a) { return 0; }
int far FUN_85BF7(int a, int *b, int *c) { return 0; }

