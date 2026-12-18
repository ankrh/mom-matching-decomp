/*
 * FUN_CF4F1: draws the g_CB4E string at (g_CB52, g_CB50) with a box sized to its width,
 *            then the text in shadow and face colours.
 * FUN_CF752: like FUN_CF4F1 with style 2 text at an offset of 11, its box and palette picked
 *            by whether g_CB54 is set.
 */
#include "MOM.H"

void far FUN_CF4F1(void)
{
    int width;

    FUN_0DE88(4, 4, 15);
    width = ((int (far *)(int, char *))FUN_0ECA8)(0xA6, g_CB4E);
    FUN_1278A();
    FUN_0B250(0, 0, 0x13F, g_CB50 + width + 12);
    FUN_13A01(g_CB52, g_CB50, g_CAD2);
    FUN_0B2A7();
    FUN_13913(g_CB52, g_CB50 + width + 10, g_CAD0);
    FUN_0C6BD(4, g_6F78);
    FUN_0DE88(4, 15, 15);
    FUN_0E3D1(g_CB52 + 10, g_CB50 + 10, 0xA6, g_CB4E, 0);
    FUN_0E3D1(g_CB52 + 9, g_CB50 + 10, 0xA6, g_CB4E, 0);
    FUN_0C701(18);
    FUN_0C6BD(4, g_6F7D);
    FUN_0DE88(4, 4, 15);
    FUN_0E3D1(g_CB52 + 9, g_CB50 + 9, 0xA6, g_CB4E, 0);
}

void far FUN_CF752(void)
{
    int width;

    FUN_0DE88(4, 4, 4);
    width = ((int (far *)(int, char *))FUN_0ECA8)(0xA6, g_CB4E);
    FUN_1278A();
    FUN_0B250(0, 0, 0x13F, g_CB50 + width + 12);
    if (g_CB54 == 0)
        FUN_13A01(g_CB52, g_CB50, g_CB08);
    else
        FUN_13A01(g_CB52, g_CB50, g_CB04);
    FUN_0B2A7();
    FUN_0C6BD(4, g_CB54 == 0 ? g_6F8C : g_6F91);
    FUN_0DE88(4, 15, 15);
    FUN_0E3D1(g_CB52 + 11, g_CB50 + 11, 0xA6, g_CB4E, 2);
    FUN_0E3D1(g_CB52 + 10, g_CB50 + 11, 0xA6, g_CB4E, 2);
    FUN_0C701(0xB8);
    FUN_0DE88(4, 4, 4);
    FUN_0E3D1(g_CB52 + 10, g_CB50 + 10, 0xA6, g_CB4E, 2);
    if (g_CB54 == 0)
        FUN_13913(g_CB52, g_CB50 + width + 10, g_CB06);
    else
        FUN_13913(g_CB52, g_CB50 + width + 10, g_CB02);
}
