/*
 * FUN_77A15: returns 0 if unit g_9EC2[p1] has f_07 == 1; otherwise lists via FUN_453FB the units on its square and plane owned by its owner, passes the list to FUN_47FF7 and clears each listed unit's f_0B.
 * FUN_77ADB: lists units on the given unit's square and plane with the same owner, checks them with FUN_77BCA, and clears their f_0B; returns 0 if the given unit's f_07 is 1.
 * FUN_77BA1: lists the selected units and returns the result of checking them with FUN_77BCA.
 * FUN_77BCA: finds the first listed unit with type flag 0x20 and without unit flag 0x20, then checks it with FUN_5B320.
 * FUN_77CDA: skips units with f_07 == 1; otherwise refreshes the map and calls FUN_46C43 with the unit's fields and map position.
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

int far FUN_77ADB(int unit)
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
    FUN_77BCA(count, units);
    for (i = 0; i < count; i++)
        g_9EC2[units[i]].f_0B = 0;
}

int far FUN_77BA1(void)
{
    int count;
    int units[9];

    FUN_47441(&count, units);
    return FUN_77BCA(count, units);
}

int far FUN_77BCA(int count, int *units)
{
    int far FUN_5B320();
    int type, found, x, y, plane, value, owner;
    int unit, i;

    found = 0;
    for (i = 0; i < count && found == 0; i++) {
        unit = units[i];
        type = g_9EC2[unit].f_05;
        if ((g_019C[type].f_1E & 0x20) && (g_9EC2[unit].f_17 & 0x20U) == 0)
            found = 1;
    }
    if (found == 1) {
        x = g_9EC2[unit].f_00;
        y = g_9EC2[unit].f_01;
        plane = g_9EC2[unit].f_02;
        owner = g_9EC2[unit].f_03;
        value = g_019C[g_9EC2[unit].f_05].f_0D;
        if (FUN_5B320(x, y, plane, value, owner, unit) == 1) {
            return 1;
        } else {
            goto done;
        }
    }
done:
    return 0;
}

int far FUN_77CDA(int unit)
{
    int a, b, x, y, plane, owner, ux, uy, result;

    if (g_9EC2[unit].f_07 == 1)
        return 0;
    FUN_4A5D0();
    FUN_4A5FE();
    a = g_9EC2[unit].f_09;
    b = g_9EC2[unit].f_0A;
    plane = g_9EC2[unit].f_02;
    owner = g_9EC2[unit].f_03;
    ux = g_9EC2[unit].f_00;
    uy = g_9EC2[unit].f_01;
    x = g_BD8A;
    y = g_BD88;
    g_BD8A = x;
    g_BD88 = y;
    result = FUN_46C43(owner, unit, a, b, &x, &y, plane);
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

