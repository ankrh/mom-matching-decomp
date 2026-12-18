/*
   FUN_9E4E0: returns field 0x01 of the last g_922A record with field 0x34 zero, field 0x35
   equal to the given value and FUN_9BB03 true, or 0 if there is none.
   FUN_9E81B: sets to 0xFF the ring of bytes (rows 9 and 14, columns 4 and 9) around the 4x4
   block at rows 10-13, columns 5-8 of the 21-byte-row grid at g_D148.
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
void far FUN_9E81B(void)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == 0) {
                g_D148[(j + 10) * 21 + 4] = 0xFF;
                if (j == 0) {
                    g_D148[9 * 21 + 4] = 0xFF;
                }
                if (j == 3) {
                    g_D148[14 * 21 + 4] = 0xFF;
                }
            }
            if (j == 0) {
                g_D148[9 * 21 + 5 + i] = 0xFF;
            }
            if (i == 3) {
                g_D148[(j + 10) * 21 + 9] = 0xFF;
                if (j == 0) {
                    g_D148[9 * 21 + 9] = 0xFF;
                }
                if (j == 3) {
                    g_D148[14 * 21 + 9] = 0xFF;
                }
            }
            if (j == 3) {
                g_D148[14 * 21 + 5 + i] = 0xFF;
            }
        }
    }
}
void far FUN_9EFB5(int unit)
{
    g_922A[unit].f_4E = 0;
    g_922A[unit].f_58 = 0;
}

