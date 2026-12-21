/*
 * FUN_CF300: shows the given message in a box with two buttons (g_CACE gives 1, g_CACC or a
 *            click elsewhere gives 0), redrawing it with FUN_CF4F1 until one is picked.
 * FUN_CF4F1: draws the g_CB4E string at (g_CB52, g_CB50) with a box sized to its width,
 *            then the text in shadow and face colours.
 * FUN_CF622: sets g_CB54 (the alternate box style) and shows the given message with FUN_CF64A.
 * FUN_CF636: clears g_CB54 (the plain box style) and shows the given message with FUN_CF64A.
 * FUN_CF64A: after FUN_D20A6, loads the two FUN_CF752 box pictures (g_CB08/g_CB06, g_CB04/g_CB02)
 *            and places the given message at (0x44, centred), then tears down via FUN_D20F0.
 * FUN_CF752: like FUN_CF4F1 with style 2 text at an offset of 11, its box and palette picked
 *            by whether g_CB54 is set.
 * FUN_CF89D: loads the list box pictures and shows a FUN_CFD81 list of the given items and title,
 *            scrolled by up/down arrows (g_CB14, g_CB12) if the mode is 1, until a row (returning
 *            its item index) or Escape/a click elsewhere (returning -1) is picked.
 * FUN_CFD81: draws the g_CAB8-row list box framed by g_CAC6..g_CAC0, the row g_CABC
 *            highlighted (picked from FUN_1BDB9), and its g_CAB6 item texts from g_CABA on.
 * FUN_D04A1: counts the items of a list (into g_CACA) and centres on screen a list box sized
 *            to its widest item or title and the given rows, setting g_CAC6..g_CAC0.
 * FUN_D05B4: after FUN_D20A6, loads from the "RESOURCE" file the three box pictures of the given
 *            style (into g_CAF6, g_CAEE, g_CAE6) and the 5 portraits of g_9408.
 * FUN_D0744: like FUN_D0CC4 with the box centred on the given x (less half the text width) and
 *            the fade honoured, then shows it with FUN_D0967 (or FUN_1BF7E) and tears down.
 * FUN_D0967: draws the g_CB4E string in a style g_CAE2 box with up to two icons
 *            (g_CAE0, g_CADE), stepping the g_CAFE animation frame g_CB00 before and after.
 * FUN_D0CC4: loads a style's box pictures, picks the g_CB4C portrait from the largest wizard_records f_5A
 *            entry, stores the message, icons and animation in g_CB4E..g_CAD4 and shows it at
 *            the given y with FUN_D0967 (or FUN_1BF7E), then tears down via FUN_D20F0.
 * FUN_D0EFB: like FUN_D0967 with the g_CB4C portrait placed and the text offset by the
 *            g_6FC4/g_6FCE/g_6FD8 tables, stepping only the g_CAFE == 1 animation.
 * FUN_D1167: FUN_D119D with the grabbed rectangle also as the end one, so it zooms in place.
 * FUN_D119D: grabs the given screen rectangle into a picture and zooms it out in 5 steps from the
 *            start rectangle to the end one, hatching each step's frame with FUN_D1558 if asked.
 * FUN_D1503: if the last FUN_D119D zoom asked for hatching, hatches its full frame again
 *            (start rectangle g_CA96..g_CA90 to end rectangle g_CA9E..g_CA98).
 * FUN_D1558: under a fixed random seed, fills colour strips from three randomly swapped colour
 *            pairs and hatches the shape between the given corners with them, every 2 pixels.
 * FUN_D1F53: places a picture centred above a point, kept inside the screen, and steps its
 *            g_6FE2-of-steps growth from that point, scaling the picture to match.
 * FUN_D209B: restarts the FUN_D1F53 growth by setting its step counter g_6FE2 to 1.
 * FUN_D20A6: runs FUN_10336 on 64K between the segment FUN_EBE80 returns and g_998E, in two 0x8000-byte halves.
 * FUN_D20F0: the reverse of FUN_D20A6, running FUN_10336 from g_998E to the FUN_EBE80 segment.
 */
#include "MOM.H"
int g_CA8E;
int g_CA90;
int g_CA92;
int g_CA94;
int g_CA96;
int g_CA98;
int g_CA9A;
int g_CA9C;
int g_CA9E;
int g_CAA0[10];
char *g_CAB4;
char **g_CAB6;
int g_CAB8;
int g_CABA;
int g_CABC;
char g_CABE[2];
int g_CAC0;
int g_CAC2;
int g_CAC4;
int g_CAC6;
int g_CAC8;
int g_CACA;
int g_CACC;
int g_CACE;
int g_CAD0;
int g_CAD2;
int g_CAD4;
int g_CAD6;
int g_CAD8;
int g_CADA;
int g_CADC;
int g_CADE;
int g_CAE0;
int g_CAE2;
char g_CAE4[2];
int g_CAE6[4];
int g_CAEE[4];
int g_CAF6[4];
int g_CAFE;
int g_CB00;
int g_CB02;
int g_CB04;
int g_CB06;
int g_CB08;
int g_CB0A;
int g_CB0C;
int g_CB0E;
int g_CB10;
int g_CB12;
int g_CB14;
int g_CB16[9];
int g_CB28;
int g_CB2A[9];
int g_CB3C;
int g_CB3E;
int g_CB40;
int g_CB42;
int g_CB44;
int g_CB46;
int g_CB48;
int g_CB4A;
int g_CB4C;
char *g_CB4E;
int g_CB50;
int g_CB52;
int g_CB54;
int g_M9116;
char g_6F78[5] = {17, 17, 17, 17, 17};
char g_6F7D[5] = {6, 9, 11, 13, 15};
char g_6F82[5] = {20, -78, -77, -76, -76};
char g_6F87[5] = {102, -5, -5, -5, -5};
char g_6F8C[5] = {-28, -28, -28, -28, -28};
char g_6F91[5] = "-----";
int g_6F96 = 0;
int g_6F98 = 0;
int g_6F9A = 0;
char g_6F9C[4][5] = {{-16, -16, -16, -16, -16}, {-16, -16, -16, -16, -16}, {-16, -16, -16, -16, -16}, {20, 20, 20, 20, 20}};
char g_6FB0[4][5] = {{25, -78, -77, -76, -76}, {25, -78, -77, -76, -76}, {25, -78, -77, -76, -76}, {25, -78, -77, -76, -76}};
int g_6FC4[5] = {-2, 0, -22, 8, 2};
int g_6FCE[5] = {2, -20, -4, -12, -3};
int g_6FD8[5] = {70, 73, 62, 68, 70};
int g_6FE2 = 1;

int far FUN_CF300(char *msg)
{
    int height;
    int picked;
    int yes;
    int no;
    int anywhere;
    int box;
    int result;
    register int width;
    register int done;

    FUN_0C778();
    FUN_0C6BD(0, g_6F7D);
    FUN_D20A6();
    g_CAD2 = FUN_08266("RESOURCE", 0, g_998E);
    g_CAD0 = FUN_08283("RESOURCE", 1, g_998E);
    g_CACE = FUN_08283("RESOURCE", 3, g_998E);
    g_CACC = FUN_08283("RESOURCE", 4, g_998E);
    FUN_127E3();
    g_CB4E = msg;
    FUN_0DE88(4, 4, 15);
    width = ((int (far *)(int, char *))FUN_0ECA8)(0xA6, msg);
    height = width + 0x22;
    g_CB52 = g_6F96 + 0x44;
    g_CB50 = (200 - height) / 2 + g_6F98;
    FUN_1E9D3();
    yes = FUN_1DB79(g_CB52 + 0x65, g_CB50 + width + 15, "", g_CACE, "Y", -1);
    no = FUN_1DB79(g_CB52 + 0x12, g_CB50 + width + 15, "", g_CACC, "N", -1);
    box = FUN_1DCC9(g_CB52, g_CB50, g_CB52 + 0xB9, g_CB50 + 0x3F, "", -1);
    anywhere = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\x1B", -1);
    FUN_224B9(FUN_CF4F1, 1);
    done = 0;
    while (!done) {
        picked = abs(FUN_1FC38());
        if (picked == -1 || picked == no) {
            done = 1;
            result = 0;
        }
        if (picked == yes) {
            done = 1;
            result = 1;
        }
        FUN_CF4F1();
        FUN_06DC3();
    }
    FUN_22515();
    FUN_1E9D3();
    FUN_0C7E6();
    FUN_0B2A7();
    FUN_D20F0();
    return result;
}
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

void far FUN_CF622(char *msg)
{
    g_CB54 = 1;
    FUN_CF64A(msg);
}
void far FUN_CF636(char *msg)
{
    g_CB54 = 0;
    FUN_CF64A(msg);
}
void far FUN_CF64A(char *msg)
{
    int width;
    int height;
    int done;

    FUN_D20A6();
    g_CB08 = FUN_08266("RESOURCE", 0x26, g_998E);
    g_CB06 = FUN_08283("RESOURCE", 0x27, g_998E);
    g_CB04 = FUN_08283("RESOURCE", 0x31, g_998E);
    g_CB02 = FUN_08283("RESOURCE", 0x32, g_998E);
    FUN_224E9();
    FUN_0C778();
    FUN_0C6BD(0, g_6F7D);
    FUN_127E3();
    g_CB4E = msg;
    FUN_0DE88(4, 4, 4);
    width = ((int (far *)(int, char *))FUN_0ECA8)(0xA6, msg);
    height = width + 0x21;
    g_CB52 = 0x44;
    g_CB50 = (200 - height) / 2;
    FUN_224B9(FUN_CF752, 1);
    done = 0;
    FUN_07215();
    FUN_1BF7E();
    FUN_0C7E6();
    FUN_0B2A7();
    FUN_224FC();
    FUN_D20F0();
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

int far FUN_CF89D(int rows, char **items, int mode, char *title)
{
    int done;
    int up;
    int down;
    int cancel;
    int result;
    int box;
    register int i;
    register int picked;

    FUN_0C778();
    FUN_127E3();
    FUN_1291A();
    FUN_D20A6();
    g_CB4A = FUN_08266("RESOURCE", 5, g_998E);
    g_CB48 = FUN_08283("RESOURCE", 6, g_998E);
    g_CB46 = FUN_08283("RESOURCE", 7, g_998E);
    g_CB44 = FUN_08283("RESOURCE", 9, g_998E);
    g_CB42 = FUN_08283("RESOURCE", 8, g_998E);
    g_CB40 = FUN_08283("RESOURCE", 10, g_998E);
    g_CB3E = FUN_08283("RESOURCE", 11, g_998E);
    g_CB14 = FUN_08283("RESOURCE", 0x20, g_998E);
    g_CB12 = FUN_08283("RESOURCE", 0x21, g_998E);
    g_CB10 = FUN_08283("RESOURCE", 0x22, g_998E);
    g_CB0E = FUN_08283("RESOURCE", 0x23, g_998E);
    g_CB0C = FUN_08283("RESOURCE", 0x24, g_998E);
    g_CB0A = FUN_08283("RESOURCE", 0x25, g_998E);
    for (i = 0; i < 5; i++) {
        g_CB2A[i] = FUN_08283("RESOURCE", i + 12, g_998E);
        g_CB16[i] = FUN_08283("RESOURCE", 0x16, g_998E);
    }
    for (i = 5; i < 10; i++) {
        g_CB2A[i] = g_CB2A[i - 5];
        g_CB16[i] = g_CB16[i - 5];
    }
    g_CAC8 = mode;
    g_CAB8 = rows;
    g_CAB6 = items;
    g_CAB4 = title;
    g_CABA = 0;
    g_CABC = 0;
    FUN_D04A1(rows, g_CAB6, title);
    FUN_224B9(FUN_CFD81, 1);
    done = 0;
    up = -1000;
    down = -1000;
    for (i = 0; i < 10; i++)
        g_CAA0[i] = -1000;
    cancel = -1000;
    while (!done) {
        picked = FUN_1FC38();
        if (picked == cancel) {
            done = 1;
            result = -1;
        }
        for (i = 0; i < g_CAB8 && i < g_CACA; i++) {
            if (g_CAA0[i] == picked) {
                done = 1;
                result = i + g_CABA;
            }
        }
        if (picked == up)
            g_CABA--;
        if (picked == down)
            g_CABA++;
        FUN_1278A();
        FUN_CFD81();
        FUN_1E9D3();
        up = -1000;
        down = -1000;
        for (i = 0; i < 10; i++)
            g_CAA0[i] = -1000;
        for (i = 0; i < g_CAB8 && i < g_CACA; i++) {
            if (g_CAC8 == 1)
                g_CAA0[i] = FUN_1DCC9(g_CAC6 + FUN_13DD3(g_CB4A) + FUN_13DD3(g_CB3E),
                                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i,
                                      g_CAC2 - FUN_13DD3(g_CB42),
                                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * (i + 1) - 1,
                                      "", -1);
            else
                g_CAA0[i] = FUN_1DCC9(g_CAC6 + FUN_13DD3(g_CB4A),
                                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * i,
                                      g_CAC2 - FUN_13DD3(g_CB42),
                                      g_CAC4 + FUN_13DE7(g_CB46) + FUN_13DE7(g_CB2A[0]) * (i + 1) - 1,
                                      "", -1);
        }
        if (g_CAC8 == 1) {
            if (g_CABA > 0)
                up = FUN_1DB79(g_CAC6 + FUN_13DD3(g_CB4A) + 4, g_CAC4 + FUN_13DE7(g_CB46) + 3,
                               "", g_CB14, "", -1);
            if (g_CABA + rows < g_CACA)
                down = FUN_1DB79(g_CAC6 + FUN_13DD3(g_CB4A) + 4,
                                 g_CAC0 - FUN_13DE7(g_CB44) - 2 - FUN_13DE7(g_CB12),
                                 "", g_CB12, "", -1);
        }
        box = FUN_1DCC9(g_CAC6, g_CAC4, g_CAC2, g_CAC0, "", -1);
        cancel = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\x1B", -1);
        FUN_06DC3();
    }
    FUN_22515();
    FUN_0C7E6();
    FUN_D20F0();
    return result;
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

void far FUN_D05B4(int style, unsigned need)
{
    int i;

    FUN_D20A6();
    FUN_07A7D(g_998E, 10, g_998E + 0x5DC < need ? 1 : 0x5DC);
    switch (style) {
    case 0:
        g_CAF6[0] = FUN_08283("RESOURCE", 0x2E, g_998E);
        g_CAEE[0] = FUN_08283("RESOURCE", 0x2F, g_998E);
        g_CAE6[0] = FUN_08283("RESOURCE", 0x30, g_998E);
        break;
    case 1:
        g_CAF6[1] = FUN_08283("RESOURCE", 0x2B, g_998E);
        g_CAEE[1] = FUN_08283("RESOURCE", 0x2C, g_998E);
        g_CAE6[1] = FUN_08283("RESOURCE", 0x2D, g_998E);
        break;
    case 2:
        g_CAF6[2] = FUN_08283("RESOURCE", 0x28, g_998E);
        g_CAEE[2] = FUN_08283("RESOURCE", 0x29, g_998E);
        g_CAE6[2] = FUN_08283("RESOURCE", 0x2A, g_998E);
        break;
    case 3:
        g_CAF6[3] = FUN_08283("RESOURCE", 0x38, g_998E);
        g_CAEE[3] = FUN_08283("RESOURCE", 0x39, g_998E);
        g_CAE6[3] = FUN_08283("RESOURCE", 0x3A, g_998E);
        break;
    }
    for (i = 0; i < 5; i++)
        g_9408[i] = FUN_08283("RESOURCE", i + 0x33, g_998E);
}
void far FUN_D0744(int x, int y, int style, char *msg, int frame, int pic1, int x1, int y1,
                   int pic2, int x2, int y2, int anim, int fade)
{
    int width;
    int done;

    FUN_D05B4(style, pic1);
    g_CB4C = 3;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[2])
        g_CB4C = 2;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[4])
        g_CB4C = 4;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[0])
        g_CB4C = 0;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[1])
        g_CB4C = 1;
    switch (g_CB4C) {
    case 2:
        g_CB4C = 0;
        break;
    case 4:
        g_CB4C = 1;
        break;
    case 3:
        g_CB4C = 2;
        break;
    case 0:
        g_CB4C = 3;
        break;
    case 1:
        g_CB4C = 4;
        break;
    }
    g_CAFE = anim;
    g_CB00 = 0;
    FUN_0C778();
    if (g_6F9A == 2)
        FUN_127E3();
    if (fade == 1) {
        FUN_1278A();
        FUN_0B89D(0, 0, 0x13F, 0xC7, 3);
    }
    FUN_1291A();
    g_CB4E = msg;
    g_CAE0 = pic1;
    g_CADE = pic2;
    g_CAE2 = style;
    g_CADC = frame;
    g_CADA = x1;
    g_CAD8 = y1;
    g_CAD4 = x2;
    g_CAD6 = y2;
    g_CB00 = 0;
    ((void (far *)(int, int))FUN_0DE88)(4, 0);
    width = FUN_0ED06(0xAF, msg, 0);
    g_CB52 = x - (width + 0x60) / 2;
    g_CB50 = y;
    FUN_224B9(FUN_D0967, 1);
    FUN_138DC(g_CAF6[g_CAE2]);
    if (pic1 != 0)
        FUN_138DC(pic1);
    FUN_0F3BB(0xE0, 0xFF);
    FUN_0F3DE(0xC6, 0xC6);
    FUN_0F280();
    FUN_0F818();
    done = 0;
    if (g_6F9A == 1) {
        FUN_1278A();
        FUN_D0967();
    } else
        FUN_1BF7E();
    FUN_0F3BB(0, 0xDF);
    FUN_0F3DE(0xC6, 0xC6);
    FUN_0F280();
    FUN_22515();
    FUN_0C7E6();
    FUN_0B2A7();
    FUN_D20F0();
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

void far FUN_D0CC4(int unused, int y, int style, char *msg, int frame, int pic1, int x1, int y1,
                   int pic2, int x2, int y2, int anim, int fade)
{
    int width;
    int done;

    FUN_D05B4(style, pic1);
    fade = 0;
    g_CB4C = 3;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[2])
        g_CB4C = 2;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[4])
        g_CB4C = 4;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[0])
        g_CB4C = 0;
    if (wizard_records[0].spell_books[g_CB4C] < wizard_records[0].spell_books[1])
        g_CB4C = 1;
    switch (g_CB4C) {
    case 2:
        g_CB4C = 0;
        break;
    case 4:
        g_CB4C = 1;
        break;
    case 3:
        g_CB4C = 2;
        break;
    case 0:
        g_CB4C = 3;
        break;
    case 1:
        g_CB4C = 4;
        break;
    }
    g_CAFE = anim;
    g_CB00 = 0;
    FUN_0C778();
    if (g_6F9A == 2)
        FUN_127E3();
    if (fade == 1) {
        FUN_1278A();
        FUN_0B89D(0, 0, 0x13F, 0xC7, 3);
    }
    FUN_1291A();
    g_CB4E = msg;
    g_CAE0 = pic1;
    g_CADE = pic2;
    g_CAE2 = style;
    g_CADC = frame;
    g_CADA = x1;
    g_CAD8 = y1;
    g_CAD4 = x2;
    g_CAD6 = y2;
    g_CB00 = 0;
    ((void (far *)(int, int))FUN_0DE88)(4, 0);
    width = FUN_0ED06(0xAF, msg, 0);
    if (g_6FC4[g_CB4C] < 0)
        g_CB52 = 6 - g_6FC4[g_CB4C];
    else
        g_CB52 = 6;
    g_CB50 = y;
    FUN_224B9(FUN_D0EFB, 1);
    FUN_138DC(g_CAF6[g_CAE2]);
    if (pic1 != 0)
        FUN_138DC(pic1);
    FUN_0F818();
    FUN_0F3BB(0, 0xF3);
    FUN_0F3DE(0xC6, 0xC6);
    FUN_0F280();
    done = 0;
    if (g_6F9A == 1) {
        FUN_1278A();
        FUN_D0967();
    } else
        FUN_1BF7E();
    FUN_0F3BB(0, 0xDF);
    FUN_0F3DE(0xC6, 0xC6);
    FUN_0F280();
    FUN_22515();
    FUN_0C7E6();
    FUN_0B2A7();
    FUN_D20F0();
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
void far FUN_D1167(int x1, int y1, int x2, int y2, int sx1, int sy1, int sx2, int sy2, int hatch)
{
    FUN_D119D(x1, y1, x2, y2, x1, y1, x2, y2, sx1, sy1, sx2, sy2, hatch);
}
int far FUN_D119D(int ex1, int ey1, int ex2, int ey2, int x1, int y1, int x2, int y2,
                  int sx1, int sy1, int sx2, int sy2, int hatch)
{
    int h;
    int w;
    int screenSeg;
    int pctX;
    int pctY;
    int cx1;
    int cy1;
    int cx2;
    int cy2;
    int size;
    unsigned fullW;
    unsigned fullH;
    register int i;
    register int pic;

    g_CA8E = hatch;
    g_CA9E = ex1;
    g_CA9C = ey1;
    g_CA9A = ex2;
    g_CA98 = ey2;
    g_CA96 = sx1;
    g_CA94 = sy1;
    g_CA92 = sx2;
    g_CA90 = sy2;
    if (g_BDC0 == 0) {
        FUN_071F5();
        return 0;
    }
    FUN_1E9D3();
    if (x1 > x2)
        FUN_102E1(&x1, &x2);
    if (y1 > y2)
        FUN_102E1(&y1, &y2);
    if (sx1 > sx2)
        FUN_102E1(&sx1, &sx2);
    if (sy1 > sy2)
        FUN_102E1(&sy1, &sy2);
    FUN_096E5(g_E5F4, 0);
    screenSeg = g_760C;
    FUN_07CC2(g_998E);
    pic = ((int (far *)(int, int))FUN_07E1C)(g_998E, 0xC35);
    size = (y2 - y1) * (x2 - x1) + 32;
    w = x2 - x1 + 1;
    h = y2 - y1 + 1;
    FUN_13176(w, h, pic);
    fullW = x2 - x1 + 1;
    fullH = y2 - y1 + 1;
    FUN_1278A();
    FUN_11371(pic + 1, x1, y1, x2, y2);
    FUN_10336((void _seg *)screenSeg + (void near *)0, (void _seg *)pic + (void near *)0, size);
    FUN_127E3();
    FUN_1291A();
    FUN_071FA();
    for (i = 0; i < 5; i++) {
        FUN_07246();
        FUN_1295D();
        cx1 = (x1 - sx1) * i / 5 + sx1;
        cy1 = (y1 - sy1) * i / 5 + sy1;
        cx2 = (x2 - sx2) * i / 5 + sx2;
        cy2 = (y2 - sy2) * i / 5 + sy2;
        if (cx1 > cx2)
            FUN_102E1(&cx1, &cx2);
        if (cy1 > cy2)
            FUN_102E1(&cy1, &cy2);
        w = cx2 - cx1 + 1;
        h = cy2 - cy1 + 1;
        pctX = w * 100 / fullW;
        pctY = h * 100 / fullH;
        FUN_15AE7(pic, pctX, pctY);
        FUN_1278A();
        cx1 = (ex1 - sx1) * i / 5 + sx1;
        cy1 = (ey1 - sy1) * i / 5 + sy1;
        cx2 = (ex2 - sx2) * i / 5 + sx2;
        cy2 = (ey2 - sy2) * i / 5 + sy2;
        if (cx1 > cx2)
            FUN_102E1(&cx1, &cx2);
        if (cy1 > cy2)
            FUN_102E1(&cy1, &cy2);
        w = cx2 - cx1 + 1;
        h = cy2 - cy1 + 1;
        if (i != 0 && g_CA8E != 0)
            FUN_D1558(sx1, sy1, sx2, sy2, cx1, cy1, cx2, cy2,
                      0xB4, 0xB5, 0xB9, 0xBA, 0xBB, 0xBA);
        FUN_152D2(cx1, cy1, pic);
        FUN_225C1();
        if (i != 4)
            FUN_10336((void _seg *)pic + (void near *)0, (void _seg *)screenSeg + (void near *)0,
                      size);
        FUN_0726C(1);
    }
    FUN_07CF0(g_998E);
}
int far FUN_D1503(void)
{
    if (g_CA8E == 0)
        return 0;
    FUN_1278A();
    FUN_D1558(g_CA96, g_CA94, g_CA92, g_CA90, g_CA9E, g_CA9C, g_CA9A, g_CA98,
              0xB4, 0xB5, 0xB9, 0xBA, 0xBB, 0xBA);
}
void far FUN_D1558(int a, int b, int c, int d, int e, int f, int g, int h,
                   int c0a, int c0b, int c1a, int c1b, int c2a, int c2b)
{
    int t2;
    int t4;
    int t6;
    int t8;
    int i;
    int j;
    int te;
    long seed;
    char colors[3][4][12];
    register int s;

    FUN_1278A();
    seed = FUN_0FF59();
    FUN_0FF48(0x188EDL);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 12; j++) {
            if (FUN_0FFA8(2) == 1) {
                FUN_102E1(&c0b, &c0a);
                FUN_102E1(&c1b, &c1a);
                FUN_102E1(&c2b, &c2a);
            }
            if (FUN_0FFA8(4) == 1)
                colors[0][i][j] = c0b;
            else
                colors[0][i][j] = c0a;
            if (FUN_0FFA8(4) == 1)
                colors[1][i][j] = c1b;
            else
                colors[1][i][j] = c1a;
            if (FUN_0FFA8(4) == 1)
                colors[2][i][j] = c2b;
            else
                colors[2][i][j] = c2a;
        }
    }
    if (b < f) {
        if (a < e) {
            for (s = a; s < e; s += 2) {
                t4 = (s - a) * (f - b) / (e - a) + b;
                t8 = (s - a) * (h - d) / (e - a) + d;
                t6 = (g - c) * (s - a) / (e - a) + c;
                FUN_0BC27(t6, t4, t6, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t8, t6, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, s, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, t6, t4, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        } else if (c > g) {
            for (s = c - 2; s > g; s -= 2) {
                t4 = (s - c) * (f - b) / (g - c) + b;
                t8 = (s - c) * (h - d) / (g - c) + d;
                t2 = (e - a) * (s - c) / (g - c) + a;
                FUN_0BC27(t2, t4, t2, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t2, t8, s, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t2, t4, t2, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, s, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        } else {
            for (te = b; te < f; te += 2) {
                t2 = (te - b) * (e - a) / (f - b) + a;
                t6 = (te - b) * (g - c) / (f - b) + c;
                t8 = (h - d) * (te - b) / (f - b) + d;
                FUN_0BC27(t2, te, t2, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t6, te, t6, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t2, te, t6, te, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        }
    } else if (d > h) {
        if (a < e) {
            for (s = a; s < e; s += 2) {
                t4 = (s - a) * (f - b) / (e - a) + b;
                t8 = (s - a) * (h - d) / (e - a) + d;
                t6 = (g - c) * (s - a) / (e - a) + c;
                FUN_0BC27(t6, t4, t6, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, t6, t4, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, s, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t8, t6, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        } else if (c > g) {
            for (s = c - 2; s > g; s -= 2) {
                t4 = (s - a) * (f - b) / (e - a) + b;
                t8 = (s - a) * (h - d) / (e - a) + d;
                t2 = (e - a) * (s - c) / (g - c) + a;
                FUN_0BC27(t2, t4, t2, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t2, t4, s, t4, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, s, t4, colors[0][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, s, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        } else {
            for (te = d - 2; te > h; te -= 2) {
                t2 = (te - d) * (e - a) / (h - d) + a;
                t6 = (te - d) * (g - c) / (h - d) + c;
                t4 = (f - b) * (te - d) / (h - d) + b;
                FUN_0BC27(t2, t4, t2, te, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t6, t4, t6, te, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t2, te, t6, te, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        }
    } else {
        if (a < e) {
            for (s = a; s < e; s += 2) {
                t4 = (s - a) * (f - b) / (e - a) + b;
                t8 = (s - a) * (h - d) / (e - a) + d;
                t6 = (g - c) * (s - a) / (e - a) + c;
                FUN_0BC27(s, t4, t6, t4, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t8, t6, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t4, s, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        } else {
            for (s = c - 2; s > g; s -= 2) {
                t4 = (s - c) * (f - b) / (g - c) + b;
                t8 = (s - c) * (h - d) / (g - c) + d;
                t6 = (g - c) * (s - c) / (g - c) + c;
                FUN_0BC27(s, t4, t6, t4, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(s, t8, t6, t8, colors[2][FUN_0FFA8(4) - 1], 12, 0);
                FUN_0BC27(t6, t4, t6, t8, colors[0][FUN_0FFA8(4) - 1], 12, 0);
            }
        }
    }
    FUN_0FF48(seed);
}

void far FUN_D1F53(int x, int y, int pic, int steps, int *outX, int *outY)
{
    int left;
    int h;
    int w;
    int top;
    int right;
    int bottom;
    int pct;

    w = FUN_07A3D(pic, 0);
    h = FUN_07A3D(pic, 2);
    left = x - w / 2;
    top = y - h;
    right = left + w - 1;
    bottom = top + h - 1;
    if (left < 5) {
        left = 5;
        right = w / 2 + 4;
    }
    if (top < 5) {
        top = 5;
        bottom = h / 2 + 4;
    }
    if (right > 0x13B) {
        right = 0x13B;
        left = 0x13B - w + 1;
    }
    if (bottom > 0x13B) {
        bottom = 0x13B;
        top = 0x13B - h + 1;
    }
    if (g_6FE2 > steps)
        g_6FE2 = steps;
    if (g_6FE2 == steps) {
        *outX = left;
        *outY = top;
    } else {
        *outX = (long)g_6FE2 * (left - x) / steps + x;
        *outY = (long)g_6FE2 * (top - y) / steps + y;
        pct = g_6FE2 * 100 / steps;
        FUN_15AE7(pic, pct, pct);
    }
    g_6FE2++;
}

void far FUN_D209B(void)
{
    g_6FE2 = 1;
}

void far FUN_D20A6(void)
{
    register int seg;

    seg = FUN_EBE80();
    ((void (far *)(void far *, void far *, long))FUN_10336)(
        (void _seg *)seg + (void near *)0, (void _seg *)g_998E + (void near *)0, 0x8000L);
    ((void (far *)(void far *, void far *, long))FUN_10336)(
        (void _seg *)(seg + 0x800) + (void near *)0,
        (void _seg *)(g_998E + 0x800) + (void near *)0, 0x8000L);
}

void far FUN_D20F0(void)
{
    register int seg;

    seg = FUN_EBE80();
    ((void (far *)(void far *, void far *, long))FUN_10336)(
        (void _seg *)g_998E + (void near *)0, (void _seg *)seg + (void near *)0, 0x8000L);
    ((void (far *)(void far *, void far *, long))FUN_10336)(
        (void _seg *)(g_998E + 0x800) + (void near *)0,
        (void _seg *)(seg + 0x800) + (void near *)0, 0x8000L);
}











