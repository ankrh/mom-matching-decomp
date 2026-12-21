/*
   FUN_BFB20: on every fourth tick of g_BD90, sets a full-screen (0,0)-(319,199) region via
   FUN_181FC, calls FUN_37F90(8), restores state 0xEE, and clears g_CA74; otherwise returns 0.
 */
#include "MOM.H"
int g_M34C2 = 0;
int g_CA74;
int far FUN_BFB20(void)
{
    struct s_00EE r;

    if (g_BD90 % 4 != 0)
        return 0;
    r.f_00 = 6;
    r.f_02 = 0;
    r.f_04 = 0;
    r.f_06 = 0;
    r.f_08 = 319;
    r.f_0A = 199;
    FUN_181FC(1, &r);
    FUN_37F90(8);
    FUN_181FC(1, &g_00EE[0]);
    g_CA74 = 0;
}
