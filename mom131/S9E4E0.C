/*
   FUN_9E4E0: returns field 0x01 of the last g_922A record with field 0x34 zero, field 0x35
   equal to the given value and FUN_9BB03 true, or 0 if there is none.
   FUN_9EFB5: clears fields 0x4E and 0x58 of a g_922A record.
 */
#include "MOM.H"

int far FUN_9E4E0(int owner)
{
    int i;
    int result;

    result = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == owner && FUN_9BB03(i)) {
            result = g_922A[i].f_01;
        }
    }
    return result;
}
void far FUN_9EFB5(int unit)
{
    g_922A[unit].f_4E = 0;
    g_922A[unit].f_58 = 0;
}

