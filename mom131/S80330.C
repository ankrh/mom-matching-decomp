/*
 * FUN_81353: returns 0x63 if any g_922A record has f_0B 0x13 or 0x14 with f_34 zero, else -1.
 */
#include "MOM.H"

int far FUN_81353(int arg)
{
    int flag;
    int i;
    int result;

    result = -1;
    if (arg == 0x80) {
        flag = 1;
    } else {
        flag = 0;
    }
    for (i = 0; i < g_C588; i++) {
        if ((g_922A[i].f_0B == 0x13 || g_922A[i].f_0B == 0x14) && g_922A[i].f_34 == 0) {
            result = 0x63;
        }
    }
    return result;
}
