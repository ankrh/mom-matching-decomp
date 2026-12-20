/*
 * FUN_0F29D: calls FUN_0FBF9(0, 0, 0, 0, 0x32), then for i = 1..23 FUN_0FBF9(i, ...) with the four
 *   words FUN_07A29(g_E7E2, 4*i + 0..3).
 * FUN_0F31B: same as FUN_0F29D for entries first..last only (swapped into order, entry 0 set to 0x32).
 */
#include "MOM.H"
void far FUN_0F19E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F280(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F29D(void)
{
    int i;
    int j;

    FUN_0FBF9(0, 0, 0, 0, 0x32);
    for (i = 1; i < 24; i++) {
        j = i * 4;
        FUN_0FBF9(i, FUN_07A29(g_E7E2, j), FUN_07A29(g_E7E2, j + 1),
                  FUN_07A29(g_E7E2, j + 2), FUN_07A29(g_E7E2, j + 3));
    }
}

void far FUN_0F31B(int first, int last)
{
    int i;
    int j;

    if (last < first) {
        FUN_102E1(&first, &last);
    }
    if (first == 0) {
        FUN_0FBF9(0, 0, 0, 0, 0x32);
        first = 1;
    }
    for (i = first; i <= last; i++) {
        j = i * 4;
        FUN_0FBF9(i, FUN_07A29(g_E7E2, j), FUN_07A29(g_E7E2, j + 1),
                  FUN_07A29(g_E7E2, j + 2), FUN_07A29(g_E7E2, j + 3));
    }
}

void far FUN_0F3BB(int p1, int p2)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F3DE(int p1, int p2)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F400(void)
{
    __emit__(PAD16, PAD16, PAD16);
}

void far FUN_0F435(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F454(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F480(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_0F4C8(void)
{
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_0F4D3(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F69F(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0F733(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

