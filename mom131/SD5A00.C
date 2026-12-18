/*
 * FUN_D5A00: calls FUN_F2B08, then passes its three arguments on to FUN_D89F0.
 * FUN_D65A6: fills the 20 entries of g_D160 with FUN_0FFA8(4) - 1 each.
 * FUN_D7E27: clears g_D15E and sets each of the 256 bytes of g_D280 to its own index.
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

void far FUN_D7E27(void)
{
    int i;

    g_D15E = 0;
    for (i = 0; i < 256; i++) {
        g_D280[i] = i;
    }
}
