/*
 * FUN_3DD5A: allocates the segment's work buffers (g_BFBC, g_BFBA, g_BF9E, ...) via FUN_07AD2/FUN_07B09.
 * FUN_3E165: resets g_9CBC[g_BD94] to defaults and increments g_BD94, returning 1; returns 0 if g_BD94 is already 99.
 */
#include "MOM.H"

void far FUN_3DD5A(void)
{
    int n;

    g_BFBC = FUN_07AD2(80);
    g_BFBA = FUN_07B09(80);
    g_BF9E = FUN_07B09(52);
    g_BF9C = FUN_07B09(52);
    g_BFA0 = FUN_07B09(52);
    n = 72;
    g_BF90 = FUN_07B09(n * 2);
    g_BF7E = FUN_07B09(40);
    g_BFEA = FUN_07B09(18);
    g_BFE8 = FUN_07B09(18);
}

int far FUN_3E165(void)
{
    int i;

    if (g_BD94 == 99) {
        return 0;
    }
    g_9CBC[g_BD94].f_0E = 0;
    g_9CBC[g_BD94].f_0F = 0;
    g_9CBC[g_BD94].f_10 = 0;
    g_9CBC[g_BD94].f_11 = 0;
    g_9CBC[g_BD94].f_12 = -1;
    g_9CBC[g_BD94].f_13 = 0;
    g_9CBC[g_BD94].f_14 = 0;
    g_9CBC[g_BD94].f_16 = 0;
    g_9CBC[g_BD94].f_18 = 0;
    g_9CBC[g_BD94].f_1A = 0;
    g_9CBC[g_BD94].f_1C = 2;
    g_9CBC[g_BD94].f_1E = 0;
    for (i = 0; i < 0x24; i++) {
        g_9CBC[g_BD94].f_1F[i] = -1;
    }
    g_9CBC[g_BD94].f_1F[0] = 0;
    g_9CBC[g_BD94].f_43[0x43 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x44 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x45 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x46 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x47 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x48 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x49 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x4A - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x4B - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x4C - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x4D - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x4E - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x4F - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x50 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x51 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x52 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x53 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x54 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x55 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x56 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x57 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x58 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x59 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x5A - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x5C - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x5B - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x59 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x5D - 0x43] = 0;
    *(int far *)&g_9CBC[g_BD94].f_43[0x5E - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x60 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x62 - 0x43] = 0;
    g_9CBC[g_BD94].f_43[0x64 - 0x43] = 0;
    g_BD94++;
    return 1;
}
