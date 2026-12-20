/* FUN_485E0 returns zero.
   FUN_48ACF adjusts a viewport to keep a position inside it and updates its pixel offsets.
   FUN_48B72 returns zero for any argument.
   FUN_49323 resets input, prepares a battle unit and displays its information screen.
 */
#include "MOM.H"
int far FUN_485E0(void)
{
    return 0;
}

void far FUN_485E9(int p1, int * p2, int * p3, int p4, int p5, int p6)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_486FD(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_48876(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_489B8(int * p1, int * p2, int p3, int p4, int p5)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0);
}

int far FUN_48ACF(int * a, int * b, int p3, int p4, int p5, int p6)
{
    register int *p1;
    register int *p2;
    register int changed;
    p1 = a;
    p2 = b;
    changed = 0;
    if (*p1 == p3) {
        --*p1;
        if (*p1 < 0) *p1 = *p1 + 60;
        changed = 1;
    }
    if ((*p1 + p5 - 1) % 60 == p3) {
        *p1 = (*p1 + 1) % 60;
        changed = 1;
    }
    if (*p2 + p6 - 1 == p4 && *p2 + p6 + 1 < 40) {
        *p2 = *p2 + 1;
        changed = 1;
    }
    if (*p2 == p4 && *p2 != 0) {
        *p2 = *p2 - 1;
        changed = 1;
    }
    if (changed == 1) {
        g_974C = *p1;
        g_974A = *p2;
        g_9748 = g_974C * 20;
        g_9746 = g_974A * 18;
    }
    return changed;
}

int far FUN_48B72(int p1)
{
    if (p1 < 1)
        return 0;
    return 0;
}

void far FUN_48B83(int p1, int * p2, int * p3, int * p4, int p5, int p6, int p7)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

int far FUN_49009(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0);
}

void far FUN_49323(int p1, int p2, int p3, int p4, int p5)
{
    register int unit = p1;
    FUN_181FC(1, 0xEE);
    FUN_8EAB9(unit, g_9226);
    FUN_520E4(31, 6, p2, p3, p4, p5, 1, unit);
}

