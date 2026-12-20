/*
 * FUN_639F9: appends a unit's name and " spell", or an amount and " gold", to the text at g_C3E4.
 * FUN_64104: prompts for a wizard to declare war on or break a treaty with and returns the selection.
 */
#include "MOM.H"
void far FUN_63790(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_6395A(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_639F9(int unit, int amount)
{
    char buf[30];

    if (amount == 0) {
        return 0;
    }
    if (unit != 0) {
        FUN_08211(buf, 0, &g_912C[unit]);
        FUN_065FE(g_C3E4, buf);
        FUN_065FE(g_C3E4, " spell");
    } else {
        FUN_05CD0(amount, buf, 10);
        FUN_065FE(g_C3E4, buf);
        FUN_065FE(g_C3E4, " gold");
    }
}

void far FUN_63A7D(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_63B23(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_63CC5(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_64104(int mode)
{
    int choice, count;
    int i;
    count = mode == 0 ? g_4C46 : g_C308;
    for (i = 0; i < count; i++) {
        FUN_06637(g_C3F0[i], "[ ");
        if (mode == 0) FUN_065FE(g_C3F0[i], g_9ECA[g_C30C[i]].f_01);
        else FUN_065FE(g_C3F0[i], g_9ECA[g_C30A[i]].f_01);
    }
    FUN_06637(g_C3F0[i], g_4D70);
    g_C3F0[i + 1][0] = 0;
    FUN_06637(g_C3E4, mode == 0 ? "Who should I declare war on?" : "Who should I break my treaty with?");
    FUN_0DE88(1, 4, 3);
    FUN_0C701(187);
    choice = FUN_1F4B7(38, 142, 245, g_4CB6, g_C3F0[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
    if (choice == -1) return 0;
    if (choice == count) return 0;
    if (mode == 0) return g_C30C[choice];
    else return g_C30A[choice];
}

void far FUN_6423A(int p1, int p2)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_643DB(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6462E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_646A2(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_64A7C(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16);
}

void far FUN_64AC1(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_64C83(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_64E3C(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_64FAD(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_65006(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_650AD(void)
{
}

void far FUN_650B2(int p1, int p2, long * p3, long * p4)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

