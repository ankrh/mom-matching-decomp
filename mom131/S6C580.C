/* FUN_6C580: sets unit's f_0E to FUN_F2D72 of its type record's f_05 and the unit.
   FUN_6C5C7: starts a combat turn: sets turn globals, runs per-side spell effects, then for
   each live unit resets f_07/f_54/f_56, applies status effects (f_33, f_22 flags, owner
   swap on FUN_0FFA8(4) == 3) and calls FUN_7FCBA for units with flag 0x40 or f_1C 0x2000.
   FUN_6CB64: picks a kind from FUN_75B58(unit), or FUN_6D8B4(unit) if positive, and fills
   g_D148 with g_9274's 22x21 byte map f_738/f_906/f_AD4/f_CA2 for it (kind 5: their minimum).
   FUN_6D74C: returns 0 if the unit has flag 0x8000 (own or type flags) or f_1C bit 0x40, its
   owner is not g_C584/g_C586 with g_C420/g_C41E set, and no other-owner unit with f_34 zero
   has FUN_9B50C(unit, other) below 2; else 1.
   FUN_6D85B: returns 0 unless g_9284 is 1; then adds to g_C418 one for each g_C586-owned unit
   with f_34 zero for which FUN_9EFE3 returns 1 (falls off the end, no return value).
   FUN_6D8B4: returns 6 if the unit's f_16 has bit 0x10, else 7 if it has bit 0x80, else 0.
   FUN_6D18C: clears f_52 of the unit g_C582 names, then sets g_C582 to the given unit. */
#include "MOM.H"

void far FUN_6C580(int unit)
{
    g_922A[unit].f_0E = FUN_F2D72(g_9EC2[g_922A[unit].f_30].f_05, unit);
}

void far FUN_6D18C(int unit)
{
    g_922A[g_C582].f_52 = 0;
    g_C582 = unit;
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

