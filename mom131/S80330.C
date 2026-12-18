/*
 * FUN_81353: returns 0x63 if any g_922A record has f_0B 0x13 or 0x14 with f_34 zero, else -1.
 * FUN_813C3: returns the index of the g_922A record with f_35 == arg, f_34 zero and f_0B not 0x14
 *   that scores highest ((f_13 - f_0D) * f_10 + f_39, times f_00 + f_01 if above 2), else -1.
 * FUN_814CD: returns the index of the g_922A record with f_35 != arg, f_34 zero, no 0x20 in f_18,
 *   no 0x40000000 in its combined flags, and FUN_6D74C true that scores highest
 *   (f_01 * f_03 * f_0D if f_02 / 10 is 2, else -10), else -1.
 * FUN_8162B: returns the index of the g_922A record with f_35 != arg, f_34 zero, f_0B below 0x0F,
 *   no 0x20 in f_18, no 0x40000000 in its combined flags, no 0x380 in f_22, FUN_6D74C true and
 *   FUN_9900D below 10 that scores highest (((f_00 + f_01) * f_0D * (10 - that) + 9) / 10), else -1.
 * FUN_81810: returns the index of the g_922A record with f_35 != arg, f_34 zero, no 0x20 in f_18,
 *   no 0x40000000 in its combined flags, FUN_6D74C true and FUN_9900D at most 10 that scores
 *   highest ((f_00 + f_01) * f_0D), else -1.
 */
#include "MOM.H"

int far FUN_81353(int arg)
{
    int flag;
    int i;
    int result;

    result = -1;
    if (arg == 0x80) {
        flag = 1;
    } else {
        flag = 0;
    }
    for (i = 0; i < g_C588; i++) {
        if ((g_922A[i].f_0B == 0x13 || g_922A[i].f_0B == 0x14) && g_922A[i].f_34 == 0) {
            result = 0x63;
        }
    }
    return result;
}

int far FUN_813C3(int arg)
{
    int i;
    int score;
    int best;
    int result;

    best = 0;
    result = -1;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 != arg) continue;
        if (g_922A[i].f_34 != 0) continue;
        if (g_922A[i].f_0B == 0x14) continue;
        score = (g_922A[i].f_13 - g_922A[i].f_0D) * g_922A[i].f_10 + g_922A[i].f_39;
        if (score > 2) {
            score *= g_922A[i].f_00 + g_922A[i].f_01;
        } else {
            score = 0;
        }
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

int far FUN_814CD(int arg)
{
    int best;
    int result;
    unsigned long flags;
    int i;
    int score;

    result = -1;
    best = -1;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_18 & 0x20) continue;
        flags = g_9EC2[g_922A[i].f_30].f_18 | g_922A[i].f_3A | g_922A[i].f_2C;
        if ((flags & 0x40000000L) != 0) continue;
        if (g_922A[i].f_35 == arg) continue;
        if (g_922A[i].f_34 == 0) {
            if (!FUN_6D74C(i)) continue;
            if (g_922A[i].f_02 / 10 == 2) {
                score = g_922A[i].f_01 * g_922A[i].f_03 * g_922A[i].f_0D;
            } else {
                score = -10;
            }
            if (score > best) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}

int far FUN_8162B(int arg)
{
    int score;
    int best;
    int result;
    unsigned long flags;
    register int i;
    register int penalty;

    result = -1;
    best = -1;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_18 & 0x20) continue;
        flags = g_9EC2[g_922A[i].f_30].f_18 | g_922A[i].f_3A | g_922A[i].f_2C;
        if ((flags & 0x40000000L) != 0) continue;
        if ((g_922A[i].f_22 & 0x80) || (g_922A[i].f_22 & 0x100) || (g_922A[i].f_22 & 0x200)) continue;
        if (g_922A[i].f_35 == arg) continue;
        if (g_922A[i].f_34 != 0) continue;
        if (g_922A[i].f_0B >= 0x0F) continue;
        if (!FUN_6D74C(i)) continue;
        penalty = FUN_9900D(g_922A[i], g_912C[89].f_17);
        if (penalty >= 10) continue;
        score = ((g_922A[i].f_00 + g_922A[i].f_01) * g_922A[i].f_0D * (10 - penalty) + 9) / 10;
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}

int far FUN_81810(int arg)
{
    unsigned long flags;
    int penalty;
    int best;
    int result;
    register int i;
    register int score;

    result = -1;
    best = -1;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_18 & 0x20) continue;
        flags = g_9EC2[g_922A[i].f_30].f_18 | g_922A[i].f_3A | g_922A[i].f_2C;
        if ((flags & 0x40000000L) != 0) continue;
        if (g_922A[i].f_35 == arg) continue;
        if (g_922A[i].f_34 != 0) continue;
        if (!FUN_6D74C(i)) continue;
        penalty = FUN_9900D(g_922A[i], g_912C[112].f_17);
        if (penalty > 10) continue;
        score = (g_922A[i].f_00 + g_922A[i].f_01) * g_922A[i].f_0D;
        if (score > best) {
            best = score;
            result = i;
        }
    }
    return result;
}
