/*
   FUN_6C580: sets unit's f_0E to FUN_F2D72 of its type record's f_05 and the unit.
   FUN_6D74C: returns 0 if the unit has flag 0x8000 (own or type flags) or f_1C bit 0x40, its
     owner is not g_C584/g_C586 with g_C420/g_C41E set, and no other-owner unit with f_34 zero
     has FUN_9B50C(unit, other) below 2; else 1.
   FUN_6D85B: returns 0 unless g_9284 is 1; then adds to g_C418 one for each g_C586-owned unit
     with f_34 zero for which FUN_9EFE3 returns 1 (falls off the end, no return value).
   FUN_6D8B4: returns 6 if the unit's f_16 has bit 0x10, else 7 if it has bit 0x80, else 0.
 */
#include "MOM.H"

void far FUN_6C580(int unit)
{
    g_922A[unit].f_0E = FUN_F2D72(g_9EC2[g_922A[unit].f_30].f_05, unit);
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
