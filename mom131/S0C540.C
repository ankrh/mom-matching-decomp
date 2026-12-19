/* * FUN_0C54E: passes its four arguments on to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 1).
   * FUN_0C57B: passes its four arguments to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 2).
   * FUN_0C5A8: passes its four arguments on to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 3).
   * FUN_0C5D5: passes its four arguments to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 4).
   * FUN_0C602: passes its four words on to FUN_0DE88 (declared with three, hence the cast), then
   *   calls FUN_07A68(g_E820, 0x12, 5).
   * FUN_0C62F: stores its argument in g_783C.
   * FUN_0C63A: adds its argument to FUN_07A3D(g_E820, 0x10) and passes the sum to
   *   FUN_07A7D(g_E820, 0x44, sum).
   * FUN_0C662: calls FUN_07A68(g_E820, 0x4A, value) with its argument.
   * FUN_0C67A: calls FUN_07A7D(g_E820, 0x48, value) with its argument.
   * FUN_0C692: for i = 0..7 calls FUN_07A7D(g_E820, 2*i, values[i]) with its eight signed bytes.
   * FUN_0C6BD: for i = 0..15 calls FUN_07A68(g_E828, 0xF0 + i, values[i]) with its sixteen signed
   *   bytes, then calls FUN_0DE88(a, 0xF) (two words; MOM.H declares three, hence the cast).
   * FUN_0C701: calls FUN_07A68(g_E828, 16*i, value) for i = 0..15, then FUN_07A68(g_E820, n, value)
   *   for n = 0, 0x14, 0x24, 0x34 (an unused local set to 0xF0 keeps the 2-byte frame).
   * FUN_0C778: the reverse of FUN_0C701: stores FUN_07A29(g_E828, 16*i) in g_E800[i] for
   *   i = 0..15, then FUN_07A29(g_E820, n) for n = 0, 0x14, 0x24, 0x34 in g_E810[0..3].
   * FUN_0C7E6: the inverse of FUN_0C778: writes g_E800[i] back with FUN_07A68(g_E828, 16*i, ...)
   *   for i = 0..15, then g_E810[0..3] with FUN_07A68(g_E820, n, ...) for n = 0, 0x14, 0x24, 0x34. */
#include "MOM.H"

void far FUN_0C54E(int a, int b, int c, int d)
{
    /* the call pushes four words, MOM.H declares three */
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 1);
}
void far FUN_0C57B(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 2);
}
void far FUN_0C5A8(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 3);
}
void far FUN_0C5D5(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 4);
}
void far FUN_0C602(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 5);
}
void far FUN_0C62F(int value)
{
    g_783C = value;
}
void far FUN_0C63A(int value)
{
    FUN_07A7D(g_E820, 0x44, FUN_07A3D(g_E820, 0x10) + value);
}
void far FUN_0C662(int value)
{
    FUN_07A68(g_E820, 0x4A, value);
}
void far FUN_0C67A(int value)
{
    FUN_07A7D(g_E820, 0x48, value);
}
void far FUN_0C692(char *values)
{
    int i;

    for (i = 0; i < 8; i++) {
        FUN_07A7D(g_E820, i + i, values[i]);
    }
}
void far FUN_0C6BD(int a, char *values)
{
    int base;
    int i;

    base = 0xF0;
    for (i = 0; i < 0x10; i++) {
        FUN_07A68(g_E828, base + i, values[i]);
    }
    /* the call pushes two words, MOM.H declares three */
    ((void (far *)(int, int))FUN_0DE88)(a, 0xF);
}
void far FUN_0C701(int value)
{
    int base;
    int i;

    base = 0xF0;
    for (i = 0; i < 0x10; i++) {
        FUN_07A68(g_E828, i * 16, value);
    }
    FUN_07A68(g_E820, 0, value);
    FUN_07A68(g_E820, 0x14, value);
    FUN_07A68(g_E820, 0x24, value);
    FUN_07A68(g_E820, 0x34, value);
}
void far FUN_0C778(void)
{
    int i;

    for (i = 0; i < 0x10; i++) {
        g_E800[i] = FUN_07A29(g_E828, i * 16);
    }
    g_E810[0] = FUN_07A29(g_E820, 0);
    g_E810[1] = FUN_07A29(g_E820, 0x14);
    g_E810[2] = FUN_07A29(g_E820, 0x24);
    g_E810[3] = FUN_07A29(g_E820, 0x34);
}
void far FUN_0C7E6(void)
{
    int i;

    for (i = 0; i < 0x10; i++) {
        FUN_07A68(g_E828, i * 16, g_E800[i]);
    }
    FUN_07A68(g_E820, 0, g_E810[0]);
    FUN_07A68(g_E820, 0x14, g_E810[1]);
    FUN_07A68(g_E820, 0x24, g_E810[2]);
    FUN_07A68(g_E820, 0x34, g_E810[3]);
}
