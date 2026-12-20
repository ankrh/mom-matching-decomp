/*
   FUN_124DE (entry inside FUN_124D9): calls FUN_12446(a, b), then FUN_0B9E0 to fill the screen right of column a-1 and below row b-1 when they are nonzero.
 */
#pragma inline  /* passes the asm to TASM for FUN_124DE's entry label */
#include "MOM.H"
void far FUN_124D9(int p1, int p2)
{
    register int a;
    register int b;

    /* second entry point (ASSEMBLY.md) */
    asm public _FUN_124DE
    asm _FUN_124DE label far
    a = p1;
    b = p2;
    FUN_12446(a, b);
    if (a) {
        FUN_0B9E0(0, 0, a - 1, 0xC7, 0);
    }
    if (b) {
        FUN_0B9E0(0, 0, 0x13F, b - 1, 0);
    }
}

void far FUN_1252B(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_1257E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_125D6(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_12658(void)
{
    __emit__(PAD16, PAD16, PAD16);
}

void far FUN_1268D(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_12718(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_12748(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
