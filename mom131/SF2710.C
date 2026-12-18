/*
 * FUN_F2710: picks a file name by kind (1-6) and alt flag, then loads its entries 0-47 into
 *            g_939A, 48-52 into g_CFE4 and 53-57 into g_CFDA (kind 0 does nothing, returns 0).
 */
#include "MOM.H"

int far FUN_F2710(int kind, int alt)
{
    int handle;
    char name[30];
    int i;

    FUN_D858D();
    if (kind == 0)
        return 0;
    if (kind == 1 || kind == 2 || kind == 6)
        FUN_06637(name, alt == 0 ? "STR_7188" : "STR_7191");
    else if (kind == 3)
        FUN_06637(name, alt == 0 ? "STR_719A" : "STR_71A3");
    else if (kind == 4)
        FUN_06637(name, alt == 0 ? "STR_71AC" : "STR_71B5");
    else if (kind == 5)
        FUN_06637(name, alt == 0 ? "STR_71BE" : "STR_71C7");
    handle = FUN_07D1E(g_760C, 1);
    for (i = 0; i < 0x30; i++)
        g_939A[i] = FUN_08283(name, i, g_760C);
    for (i = 0; i < 5; i++)
        g_CFE4[i] = FUN_08283(name, i + 0x30, g_760C);
    for (i = 0; i < 5; i++)
        g_CFDA[i] = FUN_08283(name, i + 0x35, g_760C);
}
