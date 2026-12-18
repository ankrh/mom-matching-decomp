/*
   FUN_6C580: sets unit's f_0E to FUN_F2D72 of its type record's f_05 and the unit.
 */
#include "MOM.H"

void far FUN_6C580(int unit)
{
    g_922A[unit].f_0E = FUN_F2D72(g_9EC2[g_922A[unit].f_30].f_05, unit);
}
