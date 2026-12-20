/*
 * FUN_58266: allocates buffers and loads army list and available hero portrait resources.
 * FUN_5839E: compares hero positions, including the selected and current positions.
 * FUN_58567: draws g_9136 item n's picture (FUN_61AD4 into g_C25E) at (x, y) and its name centred
 *   below it at (x + 12, y + 19).
 * FUN_58DD2: calculates the bounds of a 32 by 32 cell in a two-column grid.
 */
#include "MOM.H"
void far FUN_578B0(void)
{
    "\033";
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
    "Same Location";
    "Item Teleport";
    "GP";
    "MP";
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

int far FUN_5839E(int a, int b)
{
    int result;
    if (b == 6) return 1;
    if (a == 6) {
        if (g_9EC2[g_9ECA[0].f_76[b].f_00].f_00 == g_9CC8->f_00 &&
            g_9EC2[g_9ECA[0].f_76[b].f_00].f_01 == g_9CC8->f_01 &&
            g_9EC2[g_9ECA[0].f_76[b].f_00].f_02 == g_9CC8->f_02)
            return 1;
        else return 0;
    }
    if (a == 7) {
        if (g_9EC2[g_9ECA[0].f_76[b].f_00].f_00 == g_C304 &&
            g_9EC2[g_9ECA[0].f_76[b].f_00].f_01 == g_C302 &&
            g_9EC2[g_9ECA[0].f_76[b].f_00].f_02 == g_C300)
            return 1;
        else return 0;
    }
    if (g_9EC2[g_9ECA[0].f_76[a].f_00].f_00 == g_9EC2[g_9ECA[0].f_76[b].f_00].f_00 &&
           g_9EC2[g_9ECA[0].f_76[a].f_00].f_01 == g_9EC2[g_9ECA[0].f_76[b].f_00].f_01 &&
           g_9EC2[g_9ECA[0].f_76[a].f_00].f_02 == g_9EC2[g_9ECA[0].f_76[b].f_00].f_02)
        result = 1;
    else
        result = 0;
    return result;
}

void far FUN_58567(int x, int y, int item)
{
    FUN_61AD4(item, g_C25E);
    FUN_1530B(x, y, g_C25E);
    FUN_08211(g_BFBC, 0, (struct s_912C far *)&g_9136[item]);
    FUN_0CB97(x + 12, y + 19, g_BFBC);
}

void far FUN_585CC(void)
{
    "Do you want to destroy your \002";
    "\001 and gain ";
    " mana crystals?";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_58724(void)
{
    "Do you wish to make this transfer at a cost of \002";
    " mana crystals\001?";
    "You do not have enough mana crystals to transfer this item.";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0);
}

void far FUN_58B3D(void)
{
    "A";
    "O";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_58D6D(int p1, int * p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_58DD2(int n, int *x1, int *y1, int *x2, int *y2)
{
    *x1 = g_C28E + (n % 2) * 135 + 14;
    *y1 = g_C28C + (n / 2) * 46 + 12;
    *x2 = *x1 + 32;
    *y2 = *y1 + 32;
}

void far FUN_58E29(void)
{
    "This unit will drown if the item is removed.";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

