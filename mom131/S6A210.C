/*
 * FUN_6A210: fills a battle unit record from unit type g_019C[type] (0x24 bytes), clears its per-battle flags and sets f_42 from the type's f_17.
 */
#include "MOM.H"
void far FUN_6A210(int type, struct s_922A far *p)
{
    FUN_10336(p, &g_019C[type].f_02, 0x24);
    p->f_39 = 0;
    p->f_27 = 0;
    p->f_64 = 0;
    p->f_65 = 0;
    p->f_66 = 0;
    p->f_67 = 0;
    p->f_68 = 0;
    p->f_69 = 0;
    p->f_6A = 0;
    p->f_6B = 0;
    p->f_6C = 0;
    p->f_42 = g_019C[type].f_17;
}

void far FUN_6A2A4(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6A2D5(int p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_6A390(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6A454(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6A5E2(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_6A7C0(int p1, long p2, char * p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6AB74(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_6ABAE(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_6AEA4(int p1, int * p2, int * p3)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

