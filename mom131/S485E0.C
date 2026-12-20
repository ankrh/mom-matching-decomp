/* FUN_485E0 returns zero.
   FUN_48B72 returns zero for any argument.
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

int far FUN_48ACF(int * p1, int * p2, int p3, int p4, int p5, int p6)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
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
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

