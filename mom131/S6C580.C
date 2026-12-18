/* FUN_6C580: sets unit's f_0E to FUN_F2D72 of its type record's f_05 and the unit.
   FUN_6C5C7: starts a combat turn: sets turn globals, runs per-side spell effects, then for
   each live unit resets f_07/f_54/f_56, applies status effects (f_33, f_22 flags, owner
   swap on FUN_0FFA8(4) == 3) and calls FUN_7FCBA for units with flag 0x40 or f_1C 0x2000.
   FUN_6CB64: picks a kind from FUN_75B58(unit), or FUN_6D8B4(unit) if positive, and fills
   g_D148 with g_9274's 22x21 byte map f_738/f_906/f_AD4/f_CA2 for it (kind 5: their minimum).
   FUN_6CC78: moves a unit to (x, y): blocks occupied squares in g_D148, walks the g_D140/g_D13E
   path from FUN_DBC80 (kinds 6/7 use FUN_AEDF4/FUN_AF07F) and deducts the cost from f_07.
   FUN_6D74C: returns 0 if the unit has flag 0x8000 (own or type flags) or f_1C bit 0x40, its
   owner is not g_C584/g_C586 with g_C420/g_C41E set, and no other-owner unit with f_34 zero
   has FUN_9B50C(unit, other) below 2; else 1.
   FUN_6D85B: returns 0 unless g_9284 is 1; then adds to g_C418 one for each g_C586-owned unit
   with f_34 zero for which FUN_9EFE3 returns 1 (falls off the end, no return value).
   FUN_6D8B4: returns 6 if the unit's f_16 has bit 0x10, else 7 if it has bit 0x80, else 0.
   FUN_6D18C: clears f_52 of the unit g_C582 names, then sets g_C582 to the given unit.
   FUN_6D1AB: acts on square (x, y) from g_C524: attacks via FUN_9AD04 a target (99 or a live
   enemy unit) if adjacent or the unit's f_02 / 10 is 1-3, else moves there via FUN_6CC78 if empty.
   FUN_6D3EE: builds g_C524 for unit g_C582: -2 everywhere, 99 where FUN_9F046 says so, unit
   indices, -1 where FUN_DC12F's g_D144 reach map is 1 (range f_07, or 20 for kinds 6/7). */
#include "MOM.H"

void far FUN_6C580(int unit)
{
    g_922A[unit].f_0E = FUN_F2D72(g_9EC2[g_922A[unit].f_30].f_05, unit);
}

void far FUN_6C5C7(void)
{
    int r;
    int saved;
    int i;

    g_C406 = 1;
    g_C8B0++;
    g_C51C++;
    g_C438 = 1;
    g_C58A = -1;
    g_C430 = 0;
    FUN_87E1D();
    if (g_922E[0x12])
        FUN_AE3E9(g_C586);
    if (g_922E[0x13])
        FUN_AE3E9(g_C584);
    if (g_922E[0x08])
        FUN_AE126(g_C586);
    if (g_922E[0x09])
        FUN_AE126(g_C584);
    saved = g_C582;
    FUN_AFA31();
    g_C582 = saved;
    FUN_9A8AB(g_C520);
    FUN_6D85B();
    for (i = 0; i < g_C588; i++) {
        g_922A[i].f_3E = 0;
        if (g_922A[i].f_34 != 0)
            continue;
        FUN_8EDFD(&g_922A[i]);
        FUN_8FF09(&g_922A[i]);
        g_922A[i].f_07 = FUN_9F12D(i);
        g_922A[i].f_54 = 0;
        if ((g_922E[0x10] && g_922A[i].f_35 == g_C584) ||
            (g_922E[0x11] && g_922A[i].f_35 == g_C586)) {
            r = FUN_98FCB(g_922A[i], g_C89A[g_922A[i].f_35] + 1, g_912C[168].f_17);
            if (r > 0) {
                g_922A[i].f_54 = 4;
                g_922A[i].f_07 = 0;
            }
        }
        if ((g_922E[0x18] && g_922A[i].f_35 == g_C584) ||
            (g_922E[0x19] && g_922A[i].f_35 == g_C586)) {
            if (g_922A[i].f_07 > 0)
                g_922A[i].f_07 = g_922A[i].f_07 - 2;
            if (g_922A[i].f_07 < 1)
                g_922A[i].f_07 = 0;
        }
        if (g_922A[i].f_33 > 0) {
            if (g_922A[i].f_02 / 10 == 2)
                r = g_922A[i].f_00 > g_922A[i].f_01 ? g_922A[i].f_00 : g_922A[i].f_01;
            else if (g_922A[i].f_02 > 100)
                r = g_922A[i].f_00 + g_922A[i].f_01;
            else
                r = g_922A[i].f_00;
            g_922A[i].f_33 = g_922A[i].f_33 - r;
            if (g_922A[i].f_33 <= 0) {
                g_922A[i].f_33 = 0;
            } else {
                g_922A[i].f_54 = 4;
                g_922A[i].f_07 = 0;
            }
        }
        if (g_922A[i].f_22 & 0x40) {
            g_922A[i].f_54 = 4;
            g_922A[i].f_07 = 0;
        }
        g_922A[i].f_56 = 0;
        if (g_922A[i].f_22 & 2) {
            r = FUN_0FFA8(4);
            if (r == 1) {
                g_922A[i].f_54 = 4;
                g_922A[i].f_07 = 0;
            }
            if (r == 2)
                g_922A[i].f_56 = 1;
            if (r == 3) {
                g_922A[i].f_56 = 2;
                if (g_922A[i].f_35 == g_C586)
                    g_922A[i].f_35 = g_C584;
                else
                    g_922A[i].f_35 = g_C586;
            }
        }
        if ((g_922A[i].f_3A & 0x40) || (g_922A[i].f_2C & 0x40) ||
            (g_9EC2[g_922A[i].f_30].f_18 & 0x40) || (g_922A[i].f_1C & 0x2000)) {
            if (g_922A[i].f_34 == 0)
                FUN_7FCBA(i, 1, 0);
        }
    }
}
void far FUN_6CB64(int unit)
{
    int kind;
    int i;
    int j;

    kind = FUN_75B58(unit);
    i = FUN_6D8B4(unit);
    if (i > 0)
        kind = i;
    switch (kind) {
    case 0:
    case 1:
        FUN_10336(g_D148, g_9274->f_738, 0x1CE);
        break;
    case 2:
        FUN_10336(g_D148, g_9274->f_906, 0x1CE);
        break;
    case 3:
        FUN_10336(g_D148, g_9274->f_AD4, 0x1CE);
        break;
    case 4:
        FUN_10336(g_D148, g_9274->f_CA2, 0x1CE);
        break;
    case 5:
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 21; j++) {
                g_D148[i * 21 + j] =g_9274->f_CA2[i][j] > g_9274->f_738[i][j] ?
                    g_9274->f_738[i][j] : g_9274->f_CA2[i][j];
            }
        }
        break;
    case 6:
    case 7:
        FUN_10336(g_D148, g_9274->f_906, 0x1CE);
        break;
    }
}

int far FUN_6CC78(int unit, int x, int y)
{
    int step;
    int dx;
    int dy;
    char owner;
    int fromx;
    int fromy;
    int tox;
    int toy;
    int kind;
    int special;
    int saved;
    int i;

    owner = g_922A[unit].f_35;
    FUN_6CB64(unit);
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0)
            g_D148[g_922A[i].f_46 * 21 + g_922A[i].f_44] = 0xFF;
    }
    for (i = 0; i < g_D152; i++)
        g_D148[g_D14E[i].f_02 * 21 + g_D14E[i].f_00] = 0xFF;
    if (g_9274->f_14F2 != 0)
        g_D148[0xED] = 0xFF;
    if (g_9274->f_1556 == 1 || (signed char)g_9274->f_1558[5][3] > 0)
        FUN_9E544(unit);
    special = 0;
    kind = FUN_6D8B4(unit);
    if (kind == 6 || kind == 7) {
        g_D142 = 0;
        special = 1;
    } else {
        FUN_DBC80(g_922A[unit].f_44, g_922A[unit].f_46, x, y);
        if (g_D142 == 0)
            return 0;
    }
    fromx = g_922A[unit].f_44;
    fromy = g_922A[unit].f_46;
    g_7082 = 0;
    g_922A[unit].f_52 = 1;
    saved = FUN_764C5(unit);
    if (!special) {
        g_922A[unit].f_48 = x;
        g_922A[unit].f_4A = y;
        for (step = 0; step < g_D142; step++) {
            g_922A[unit].f_48 = g_D140[step];
            g_922A[unit].f_4A = g_D13E[step];
            if (g_BD9E == 1)
                FUN_2467B(saved);
            if (g_BE7E == 1) {
                for (i = 0; i < 8; i++) {
                    g_922A[unit].f_4C = g_922A[unit].f_4C + 1;
                    FUN_767A0();
                    FUN_06DC3();
                }
            } else {
                g_922A[unit].f_4C = 7;
                FUN_767A0();
                FUN_06DC3();
            }
            if (g_BD9E == 1)
                FUN_2467B(g_C41A);
            FUN_9EDAA(unit);
            if (g_922A[unit].f_34 > 0)
                break;
            g_922A[unit].f_4C = 0;
            g_922A[unit].f_44 = g_D140[step];
            g_922A[unit].f_46 = g_D13E[step];
        }
    } else if (kind == 6) {
        FUN_AEDF4(unit, x, y);
    } else {
        FUN_AF07F(unit, x, y);
    }
    g_922A[unit].f_4C = 0;
    g_922A[unit].f_52 = 0;
    if (g_D142 > 1) {
        fromx = g_D140[g_D142 - 2];
        fromy = g_D13E[g_D142 - 2];
        tox = g_D140[g_D142 - 1];
        toy = g_D13E[g_D142 - 1];
    } else {
        tox = x;
        toy = y;
    }
    dx = tox - fromx;
    dy = toy - fromy;
    if (!special) {
        g_922A[unit].f_44 = g_922A[unit].f_48;
        g_922A[unit].f_46 = g_922A[unit].f_4A;
        g_922A[unit].f_48 = tox + dx;
        g_922A[unit].f_4A = toy + dy;
        g_922A[unit].f_07 = g_922A[unit].f_07 - g_D146[g_922A[unit].f_46 * 21 + g_922A[unit].f_44];
    } else if (g_922A[unit].f_07 > 2) {
        g_922A[unit].f_07 = g_922A[unit].f_07 - 2;
    } else {
        g_922A[unit].f_07 = 0;
    }
    if (g_922A[unit].f_07 < 0)
        g_922A[unit].f_07 = 0;
}
void far FUN_6D18C(int unit)
{
    g_922A[g_C582].f_52 = 0;
    g_C582 = unit;
}

void far FUN_6D1AB(int unit, int x, int y)
{
    int dx;
    int dy;
    int r;
    int kind;
    int tx;
    int ty;
    int other;

    other = g_C524[y][x];
    if (other == 99 || (other >= 0 && g_922A[other].f_35 != g_922A[unit].f_35 &&
                        g_922A[other].f_34 == 0)) {
        if (other == 99) {
            tx = x;
            ty = y;
        } else {
            tx = g_922A[other].f_44;
            ty = g_922A[other].f_46;
        }
        dx = FUN_02CC8(tx - g_922A[unit].f_44);
        dy = FUN_02CC8(ty - g_922A[unit].f_46);
        r = -2;
        if (g_922A[unit].f_07 > 0) {
            if (other == 99) {
                if (dx <= 1 && dy <= 1) {
                    FUN_9AD04(unit, other, tx, ty);
                } else {
                    kind = g_922A[unit].f_02 / 10;
                    if (kind == 1 || kind == 2 || kind == 3)
                        FUN_9AD04(unit, other, tx, ty);
                }
            } else if (FUN_7645F(unit, other) == 1) {
                if (dx <= 1 && dy <= 1) {
                    if (FUN_87D2D(unit, other) == 1) {
                        FUN_9AD04(unit, other, tx, ty);
                    } else {
                        kind = g_922A[unit].f_02 / 10;
                        if (kind == 1 || kind == 2 || kind == 3)
                            FUN_9AD04(unit, other, tx, ty);
                    }
                } else {
                    kind = g_922A[unit].f_02 / 10;
                    if (kind == 1 || kind == 2 || kind == 3)
                        FUN_9AD04(unit, other, tx, ty);
                }
            }
        }
    } else if (other == -1 && g_922A[unit].f_07 > 0) {
        FUN_6CC78(unit, x, y);
    }
}
void far FUN_6D3EE(void)
{
    int j;
    int row;
    int x;
    int y;
    int count;
    int type;
    int moves;
    int kind;
    int special;
    int i;
    int range;

    FUN_6CB64(g_C582);
    for (j = 0; j < g_C588; j++) {
        if (g_922A[j].f_34 == 0)
            g_D148[g_922A[j].f_46 * 21 + g_922A[j].f_44] = 0xFF;
    }
    for (j = 0; j < g_D152; j++)
        g_D148[g_D14E[j].f_02 * 21 + g_D14E[j].f_00] = 0xFF;
    if (g_9274->f_14F2 != 0)
        g_D148[0xED] = 0xFF;
    if (g_9274->f_1556 == 1 || (signed char)g_9274->f_1558[5][3] > 0)
        FUN_9E544(g_C582);
    special = 0;
    kind = FUN_6D8B4(g_C582);
    if (kind == 6 || kind == 7)
        special = 1;
    moves = g_922A[g_C582].f_07;
    type = FUN_98494(g_922A[g_C582].f_30);
    x = g_922A[g_C582].f_44;
    y = g_922A[g_C582].f_46;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 21; j++)
            g_C524[i][j] = -2;
    }
    if (g_9274->f_1556 == 1 && g_922A[g_C582].f_35 == g_C586 &&
        (g_922A[g_C582].f_1C & 8)) {
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 21; j++) {
                if (FUN_9F046(j, i) == 1)
                    g_C524[i][j] = 99;
            }
        }
    }
    for (j = 0; j < g_C588; j++) {
        if (g_922A[j].f_34 == 0 && g_922A[j].f_60 != 5)
            g_C524[g_922A[j].f_46][g_922A[j].f_44] = j;
    }
    range = 0;
    if (!special)
        range = g_922A[g_C582].f_07;
    else if (g_922A[g_C582].f_07 > 0)
        range = 20;
    count = 0;
    FUN_DC12F(g_922A[g_C582].f_44, g_922A[g_C582].f_46, range);
    for (i = 0; i < 22; i++) {
        row = i * 21;
        for (j = 0; j < 21; j++) {
            if (g_D144[row + j] == 1) {
                g_C524[i][j] = -1;
                count++;
            }
        }
    }
    g_C524[g_922A[g_C582].f_46][g_922A[g_C582].f_44] = g_C582;
}

int far FUN_6D74C(int unit)
{
    unsigned long flags;
    int owner;
    int r;
    int i;
    int result;

    owner = g_922A[unit].f_35;
    flags = g_922A[unit].f_3A | g_9EC2[g_922A[unit].f_30].f_18;
    result = 1;
    if ((flags & 0x8000L) || (g_922A[unit].f_1C & 0x40)) {
        result = 0;
        if (owner == g_C584 && g_C420 == 1)
            result = 1;
        if (owner == g_C586 && g_C41E == 1)
            result = 1;
        if (!result) {
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != owner) {
                    r = FUN_9B50C(unit, i);
                    if (r < 2)
                        result = 1;
                }
            }
        }
    }
    return result;
}
int far FUN_6D85B(void)
{
    int i;

    if (g_9284 != 1)
        return 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == g_C586) {
            if (FUN_9EFE3(i) == 1)
                g_C418++;
        }
    }
}
int far FUN_6D8B4(int unit)
{
    if (g_922A[unit].f_16 & 0x10)
        return 6;
    if (g_922A[unit].f_16 & 0x80)
        return 7;
    return 0;
}




