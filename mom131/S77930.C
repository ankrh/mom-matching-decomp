/*
 * FUN_77A15: returns 0 if unit g_9EC2[p1] has f_07 == 1; otherwise lists via FUN_453FB the units on its square and plane owned by its owner, passes the list to FUN_47FF7 and clears each listed unit's f_0B.
 */
#include "MOM.H"
void far FUN_77930(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

int far FUN_77A15(int unit)
{
    int count;
    int x;
    int y;
    int plane;
    int owner;
    int units[9];
    int i;

    if (g_9EC2[unit].f_07 == 1)
        return 0;
    x = g_9EC2[unit].f_00;
    y = g_9EC2[unit].f_01;
    plane = g_9EC2[unit].f_02;
    owner = g_9EC2[unit].f_03;
    FUN_453FB(x, y, plane, owner, &count, units);
    FUN_47FF7(count, units);
    for (i = 0; i < count; i++)
        g_9EC2[units[i]].f_0B = 0;
}

void far FUN_77ADB(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

int far FUN_77BA1(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_77BCA(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_77CDA(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_77DBA(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_77EB7(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_77F8D(int p1)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_7813D(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_782C4(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_783B3(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16);
}

void far FUN_785E8(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

