/*
 * FUN_AE020: polls FUN_0FFA8(3) until it returns a choice 1-3 and sets bit 0x80/0x100/0x200 in
 *   the unit's f_22 flags for it, polling again if that bit was already set.
 */
#include "MOM.H"

void far FUN_AE020(int unit)
{
    int result;

    result = -2;
    while (result < 0) {
        result = FUN_0FFA8(3);
        switch (result) {
        case 1:
            if (g_922A[unit].f_22 & 0x80) {
                result = -1;
            } else {
                g_922A[unit].f_22 = g_922A[unit].f_22 | 0x80;
            }
            break;
        case 2:
            if (g_922A[unit].f_22 & 0x100) {
                result = -2;
            } else {
                g_922A[unit].f_22 = g_922A[unit].f_22 | 0x100;
            }
            break;
        case 3:
            if (g_922A[unit].f_22 & 0x200) {
                result = -3;
            } else {
                g_922A[unit].f_22 = g_922A[unit].f_22 | 0x200;
            }
            break;
        }
    }
}
