/*
 * FUN_38BA0 scales each table entry's word into its byte field, using a divisor based on its index.
 */
#include "MOM.H"
void far FUN_38AB0(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_38BA0(void)
{
    register int i;
    for (i = 0; i < g_912C[201].f_20.w; i++) {
        if (i < 35)
            g_019C[i].f_0C = g_019C[i].f_0A / 100;
        else
            g_019C[i].f_0C = g_019C[i].f_0A / 50;
    }
}

void far FUN_38BEE(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_38F16(void)
{
}

void far FUN_38F1B(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_392B5(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_3959F(void)
{
}

void far FUN_395A4(void)
{
}

void far FUN_395A9(void)
{
}

void far FUN_395AE(void)
{
}

void far FUN_395B3(void)
{
}

void far FUN_395B8(void)
{
}

void far FUN_395BD(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_395E5(void)
{
}

void far FUN_395EA(void)
{
}

void far FUN_395EF(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3961C(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_39649(void)
{
}

void far FUN_3964E(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_39665(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_39679(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3968D(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_396EF(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0);
}

void far FUN_39AF6(void)
{
}

void far FUN_39AFB(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A11B(void)
{
}

void far FUN_3A120(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A3D2(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A5A6(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A631(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A64E(void)
{
    __emit__(PAD16);
}

void far FUN_3A663(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A674(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A681(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

