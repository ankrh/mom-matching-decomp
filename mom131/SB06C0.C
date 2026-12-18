/*
 * FUN_B06C0: runs a fixed sequence of calls, passing FUN_0B89D the full-screen rectangle
 *            0,0-319,199 with 3 and FUN_08C3F g_6994 and the g_BB7A table.
 * FUN_B072F: calls FUN_1295D, then FUN_921A7 with 16 and 10.
 */
#include "MOM.H"

void far FUN_B06C0(void)
{
    FUN_4A5D0();
    FUN_1278A();
    FUN_D24E0();
    FUN_44927();
    FUN_0B89D(0, 0, 0x13F, 0xC7, 3);
    FUN_13913(16, 10, g_946E);
    FUN_1291A();
    FUN_12778();
    FUN_08C3F(g_6994, 0, (char *)g_BB7A, 0, 15, 10);
}

void far FUN_B072F(void)
{
    FUN_1295D();
    FUN_921A7(16, 10);
}
