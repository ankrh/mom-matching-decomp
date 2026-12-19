/*
 * FUN_51BBC: returns 1 if unit's type has g_019C flag 8 in f_18, or the unit has f_18 bits 0x30000 or f_17 flag 8, else 0.
 */
#include "MOM.H"
void far FUN_51540(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_515F8(int * p1, int * p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_51BBC(int unit)
{
    int type;
    int r;

    r = 0;
    type = g_9EC2[unit].f_05;
    if (((char)g_019C[type].f_18 & 8) == 8) r = 1;
    if ((g_9EC2[unit].f_18 & 0x30000L) != 0 || ((char)g_9EC2[unit].f_17 & 8) == 8) r = 1;
    return r;
}

int far FUN_51C3C(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_51C9B(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

int far FUN_51D11(int p1)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_51D4D(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_51DAF(int p1)
{
    __emit__(0, 0, 0, 0);
}

int far FUN_51DB8(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

int far FUN_51E11(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

int far FUN_51E69(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

int far FUN_51F04(int p1)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_51F32(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_51F8A(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

