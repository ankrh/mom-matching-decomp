/*
 * FUN_D5A00: calls FUN_F2B08, then passes its three arguments on to FUN_D89F0.
 */
#include "MOM.H"

void far FUN_D5A00(int a, int b, int c)
{
    FUN_F2B08();
    FUN_D89F0(a, b, c);
}
