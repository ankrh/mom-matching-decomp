/*
   FUN_A66D0: fills three ints for record n of g_019C by its f_0F kind (2: 3,5,6; 3: 4,6,6; 1: 2,5,6; else 1,5,6).
 */
#include "MOM.H"

void far FUN_A66D0(int n, int *out)
{
    if (g_019C[n].f_0F == 2) {
        out[0] = 3;
        out[1] = 5;
        out[2] = 6;
    } else if (g_019C[n].f_0F == 3) {
        out[0] = 4;
        out[1] = 6;
        out[2] = 6;
    } else if (g_019C[n].f_0F == 1) {
        out[0] = 2;
        out[1] = 5;
        out[2] = 6;
    } else {
        out[0] = 1;
        out[1] = 5;
        out[2] = 6;
    }
}
