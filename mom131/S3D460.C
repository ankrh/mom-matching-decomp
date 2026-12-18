/*
 * FUN_3DD5A: allocates the segment's work buffers (g_BFBC, g_BFBA, g_BF9E, ...) via FUN_07AD2/FUN_07B09.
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
