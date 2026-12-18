/*
   FUN_9EFB5: clears fields 0x4E and 0x58 of a g_922A record.
 */
#include "MOM.H"

void far FUN_9EFB5(int unit)
{
    g_922A[unit].f_4E = 0;
    g_922A[unit].f_58 = 0;
}
