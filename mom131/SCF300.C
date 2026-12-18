/*
 * FUN_CF4F1: draws the g_CB4E string at (g_CB52, g_CB50) with a box sized to its width,
 *            then the text in shadow and face colours.
 * FUN_CF752: like FUN_CF4F1 with style 2 text at an offset of 11, its box and palette picked
 *            by whether g_CB54 is set.
 * FUN_CFD81: draws the g_CAB8-row list box framed by g_CAC6..g_CAC0, the row g_CABC
 *            highlighted (picked from FUN_1BDB9), and its g_CAB6 item texts from g_CABA on.
 * FUN_D04A1: counts the items of a list (into g_CACA) and centres on screen a list box sized
 *            to its widest item or title and the given rows, setting g_CAC6..g_CAC0.
 * FUN_D0967: draws the g_CB4E string in a style g_CAE2 box with up to two icons
 *            (g_CAE0, g_CADE), stepping the g_CAFE animation frame g_CB00 before and after.
 * FUN_D0EFB: like FUN_D0967 with the g_CB4C portrait placed and the text offset by the
 *            g_6FC4/g_6FCE/g_6FD8 tables, stepping only the g_CAFE == 1 animation.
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

void far FUN_CFD81(void)
{
    int i;
    int picked;

    picked = FUN_1BDB9();
    if (picked > g_CACA || picked > g_CAB8)
        picked = 0;
    if (picked > 0)
        g_CABC = picked - 1;
    FUN_1295D();
    FUN_0B250(g_CAC6, g_CAC4, g_CAC2, g_CAC0);
    FUN_13A01(g_CAC6, g_CAC4, g_CB4A);
    FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A), g_CAC4, g_CB46);
    FUN_0B250(g_CAC6, g_CAC4, g_CAC2 - 5, g_CAC0);
    if (g_CAC8 == 0) {
        for (i = 0; i < g_CAB8 - 1; i++) {
            FUN_13D2C(g_CB16[i], i == g_CABC ? (FUN_13D2C(g_CB2A[i], 1), 1)
                                             : (FUN_13D2C(g_CB2A[i], 0), 0));
            FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A),
                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i, g_CB2A[i]);
            FUN_13A01(g_CAC2 - FUN_13DD3(g_CB42) + 1,
                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i, g_CB16[i]);
        }
        FUN_13D2C(g_CB28, g_CAB8 - 1 == g_CABC ? (FUN_13D2C(g_CB3C, 1), 1)
                                               : (FUN_13D2C(g_CB3C, 0), 0));
        FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A),
                  g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * (g_CAB8 - 1), g_CB3C);
        FUN_13A01(g_CAC2 - FUN_13DD3(g_CB42) + 1,
                  g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * (g_CAB8 - 1), g_CB28);
    } else {
        for (i = 0; i < g_CAB8 - 1; i++) {
            FUN_13D2C(g_CB16[i], i == g_CABC ? (FUN_13D2C(g_CB2A[i], 1), 1)
                                             : (FUN_13D2C(g_CB2A[i], 0), 0));
            FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A) + FUN_13DD3(g_CB3E),
                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i, g_CB2A[i]);
            FUN_13A01(g_CAC2 - FUN_13DD3(g_CB42) + 1,
                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i, g_CB16[i]);
        }
        FUN_13D2C(g_CB28, g_CAB8 - 1 == g_CABC ? (FUN_13D2C(g_CB3C, 1), 1)
                                               : (FUN_13D2C(g_CB3C, 0), 0));
        FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A) + FUN_13DD3(g_CB3E),
                  g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * (g_CAB8 - 1), g_CB3C);
        FUN_13A01(g_CAC2 - FUN_13DD3(g_CB42) + 1,
                  g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * (g_CAB8 - 1), g_CB28);
        FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A),
                  g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB10), g_CB3E);
        FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A) + 4, g_CAC4 + FUN_13DE7(g_CB46) + 3, g_CB0C);
        FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A) + 4,
                  g_CAC0 - FUN_13DE7(g_CB44) - 2 - FUN_13DE7(g_CB0A), g_CB0A);
        FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A), g_CAC4 + FUN_13DE7(g_CB46), g_CB10);
        FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A), g_CAC0 - FUN_13DE7(g_CB44), g_CB0E);
    }
    FUN_0B250(g_CAC6, g_CAC4, g_CAC2, g_CAC0);
    FUN_13A01(g_CAC6 + FUN_13DD3(g_CB4A), g_CAC0 - FUN_13DE7(g_CB44) + 1, g_CB44);
    FUN_13A01(g_CAC6, g_CAC0 - FUN_13DE7(g_CB48) + 1, g_CB48);
    FUN_13A01(g_CAC2 - FUN_13DD3(g_CB42) + 1, g_CAC4, g_CB42);
    FUN_13A01(g_CAC2 - FUN_13DD3(g_CB40) + 1, g_CAC0 - FUN_13DE7(g_CB40) + 1, g_CB40);
    FUN_0C6BD(4, g_6F87);
    FUN_0C701(0xFB);
    FUN_0CA11((g_CAC6 + g_CAC2) / 2 + 1, g_CAC4 + 5, g_CAB4);
    FUN_0C6BD(4, g_6F82);
    FUN_0C701(0x14);
    FUN_0CA11((g_CAC6 + g_CAC2) / 2, g_CAC4 + 4, g_CAB4);
    FUN_0B2A7();
    ((void (far *)(int, int))FUN_0C54E)(4, 1);
    for (i = 0; i < g_CAB8 && i < g_CACA; i++) {
        FUN_0C701(i == g_CABC ? (FUN_0C62F(0xB2), 0xB6) : (FUN_0C62F(0xB6), 0x35));
        if (g_CAC8 == 1)
            FUN_0CC63(g_CAC6 + FUN_13DD3(g_CB4A) + FUN_13DD3(g_CB3E) + 4,
                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i + 2,
                      g_CAB6[i + g_CABA]);
        else
            FUN_0CC63(g_CAC6 + FUN_13DD3(g_CB4A) + 4,
                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i + 2,
                      g_CAB6[i + g_CABA]);
    }
}

void far FUN_D04A1(int rows, char **items, char *title)
{
    int width;
    int height;
    int titleWidth;
    int maxWidth;
    int i;

    for (g_CACA = 0; *items[g_CACA] != 0; g_CACA++)
        ;
    ((void (far *)(int, int))FUN_0DE88)(4, 0);
    maxWidth = 0;
    for (i = 0; i < g_CACA; i++) {
        if (FUN_0E26A(items[i]) > maxWidth)
            maxWidth = FUN_0E26A(items[i]);
    }
    if (g_CAC8 != 0)
        maxWidth += FUN_13DD3(g_CB3E);
    titleWidth = FUN_0E26A(title);
    if (titleWidth > maxWidth)
        maxWidth = titleWidth;
    maxWidth += 8;
    width = maxWidth + FUN_13DD3(g_CB4A) + FUN_13DD3(g_CB42);
    height = FUN_13DE7(g_CB2A[0]) * rows + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB44);
    g_CAC6 = (320 - width) / 2;
    g_CAC4 = (200 - height) / 2;
    g_CAC2 = g_CAC6 + width - 1;
    g_CAC0 = g_CAC4 + height - 1;
}

void far FUN_D0967(void)
{
    int off;
    int width;

    if (g_CAE2 == 2)
        off = 50;
    else
        off = 0;
    if (g_CAFE == 1) {
        FUN_0FA92(0xF4, 11, g_CB00);
        g_CB00 = (g_CB00 + 1) % 11;
    }
    if (g_CAFE == 2) {
        FUN_0FA92(0xF7, 8, g_CB00);
        g_CB00 = (g_CB00 + 1) % 8;
    }
    FUN_1295D();
    ((void (far *)(int, int))FUN_0DE88)(4, 0);
    width = FUN_0ED06(0xAF, g_CB4E, 0);
    FUN_1278A();
    FUN_0B250(0, 0, width + g_CB52 + off + 12, 0xC7);
    FUN_13A01(g_CB52, g_CB50, g_CAF6[g_CAE2]);
    if (g_CAE2 == 2)
        FUN_13913(g_CB52 - 23, g_CB50 - 19, g_9408[g_CB4C]);
    FUN_0B2A7();
    FUN_0B9E0(g_CB52 + width + off + 12, g_CB50, g_CB52 + width + off + 0x3E, g_CB50 + 0x37, 0);
    if (g_CADC == 0)
        FUN_13913(g_CB52 + width + off + 12, g_CB50, g_CAEE[g_CAE2]);
    else
        FUN_13913(g_CB52 + width + off + 12, g_CB50, g_CAE6[g_CAE2]);
    if (g_CAE0 != 0) {
        FUN_13BBB(g_CAE0, g_998C);
        FUN_152D2(g_CB52 + width + g_CADA + off + 16, g_CB50 + g_CAD8, g_998C);
    }
    if (g_CADE != 0) {
        FUN_13BBB(g_CADE, g_998C);
        FUN_152D2(g_CB52 + width + g_CAD4 + off + 16, g_CB50 + g_CAD6, g_998C);
    }
    if (g_CAE2 == 3) {
        FUN_0C6BD(4, g_6F78);
        FUN_0DE88(4, 15, 15);
        FUN_0E3D1(g_CB52 + off + 11, g_CB50 + 9, width + 1, g_CB4E, 0);
        FUN_0E3D1(g_CB52 + off + 10, g_CB50 + 9, width + 1, g_CB4E, 0);
        FUN_0DE88(4, 4, 15);
        FUN_0C701(0x15);
    } else {
        FUN_0C6BD(4, g_6F9C[g_CAE2]);
        FUN_0DE88(4, 15, 15);
        FUN_0E3D1(g_CB52 + off + 11, g_CB50 + 9, width + 1, g_CB4E, 0);
        FUN_0E3D1(g_CB52 + off + 10, g_CB50 + 9, width + 1, g_CB4E, 0);
        FUN_0C6BD(4, g_6FB0[g_CAE2]);
    }
    FUN_0E3D1(g_CB52 + off + 10, g_CB50 + 8, width + 1, g_CB4E, 0);
    if (g_CAFE == 1) {
        FUN_0FA92(0xF4, 11, g_CB00);
        g_CB00 = (g_CB00 + 1) % 11;
    }
    if (g_CAFE == 2) {
        FUN_0FA92(0xF7, 8, g_CB00);
        g_CB00 = (g_CB00 + 1) % 8;
    }
}

void far FUN_D0EFB(void)
{
    int width;
    int x;

    if (g_CAFE == 1) {
        FUN_0FA92(0xF4, 11, g_CB00);
        g_CB00 = (g_CB00 + 1) % 11;
    }
    FUN_1295D();
    ((void (far *)(int, int))FUN_0DE88)(4, 0);
    width = FUN_0ED06(0xAF, g_CB4E, 0);
    x = width + g_CB52 + g_6FD8[g_CB4C];
    FUN_1278A();
    FUN_0B250(0, 0, x, 0xC7);
    FUN_13A01(g_CB52, g_CB50, g_CAF6[g_CAE2]);
    FUN_13913(g_CB52 + g_6FC4[g_CB4C] - 1, g_CB50 + g_6FCE[g_CB4C], g_9408[g_CB4C]);
    FUN_0B2A7();
    FUN_0B9E0(x + 2, g_CB50, x + 0x2F, g_CB50 + 0x37, 0);
    if (g_CADC == 0)
        FUN_13913(x + 1, g_CB50, g_CAEE[g_CAE2]);
    else
        FUN_13913(x + 1, g_CB50, g_CAE6[g_CAE2]);
    if (g_CAE0 != 0) {
        FUN_13BBB(g_CAE0, g_998C);
        FUN_152D2(x + g_CADA + 7, g_CB50 + g_CAD8, g_998C);
    }
    if (g_CADE != 0) {
        FUN_13BBB(g_CADE, g_998C);
        FUN_152D2(g_CAD4 + x + 7, g_CB50 + g_CAD6, g_998C);
    }
    FUN_0C6BD(4, g_6F9C[g_CAE2]);
    FUN_0DE88(4, 15, 15);
    FUN_0E3D1(g_CB52 + g_6FD8[g_CB4C] + 1, g_CB50 + 9, width + 1, g_CB4E, 0);
    FUN_0E3D1(g_CB52 + g_6FD8[g_CB4C], g_CB50 + 9, width + 1, g_CB4E, 0);
    FUN_0C6BD(4, g_6FB0[g_CAE2]);
    FUN_0E3D1(g_CB52 + g_6FD8[g_CB4C], g_CB50 + 8, width + 1, g_CB4E, 0);
    if (g_CAFE == 1) {
        FUN_0FA92(0xF4, 11, g_CB00);
        g_CB00 = (g_CB00 + 1) % 11;
    }
}
