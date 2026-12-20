/*
 * FUN_58266: allocates buffers and loads army list and available hero portrait resources.
 */
#include "MOM.H"
void far FUN_578B0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_57E27(void)
{
    __emit__(0, 0, 0, 0, 0);
}

void far FUN_57E31(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16);
}

void far FUN_58266(void)
{
    int i, hero;
    g_BFBC = FUN_07AD2(100);
    g_BFBA = FUN_07B09(100);
    g_C282 = FUN_07B09(8);
    for (i = 0; i < 6; i++)
        g_C276[i] = FUN_07B09(6);
    g_C274 = FUN_07B09(12);
    g_C25E = FUN_07D1E(g_998E, 30);
    g_958C = FUN_08283("ARMYLIST", 5, g_998E);
    g_958A = FUN_08283("ARMYLIST", 6, g_998E);
    g_9588 = FUN_08283("ARMYLIST", 7, g_998E);
    g_9586 = FUN_08283("ARMYLIST", 8, g_998E);
    for (i = 0; i < 6; i++) {
        hero = g_9ECA[g_BD8C].f_76[i].f_00;
        if (hero > -1 && g_9EC2[hero].f_03 != -1)
            g_95F4[i] = FUN_08283("PORTRAIT", g_019C[g_9EC2[hero].f_05].f_0E, g_998E);
    }
}

void far FUN_5839E(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_58567(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_585CC(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_58724(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0);
}

void far FUN_58B3D(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_58D6D(int p1, int * p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_58DD2(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_58E29(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

