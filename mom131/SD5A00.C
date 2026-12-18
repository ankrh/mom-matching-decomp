/*
 * FUN_D5A00: calls FUN_F2B08, then passes its three arguments on to FUN_D89F0.
 * FUN_D65A6: fills the 20 entries of g_D160 with FUN_0FFA8(4) - 1 each.
 */
#include "MOM.H"

void far FUN_D5A00(int a, int b, int c)
{
    FUN_F2B08();
    FUN_D89F0(a, b, c);
}

void far FUN_D65A6(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        g_D160[i] = FUN_0FFA8(4) - 1;
    }
}
