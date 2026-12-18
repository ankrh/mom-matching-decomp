/*
 * FUN_44287: sets its controls and g_C052[0..8] to -1000, re-creates them via FUN_448C7 (or
 *   g_C050 via FUN_1DCC9 if g_9444 is 1), FUN_1E187 at g_BD8A/g_BD88 == g_974C/g_974A,
 *   FUN_446DA and FUN_443D1.
 * FUN_443D1: sets g_C06A..g_C070 from FUN_1DB79 calls while g_999C > 0 (g_C070's
 *   by g_C04E), else sets them to -1000 and, if g_9444 is 0, sets g_C06C again from FUN_1DB79.
 * FUN_444EF: draws four images at 0xF6/0x118, 0xB0/0xBA via FUN_13D2C and FUN_13913 and sets
 *   g_BB7A[7..10].f_00 to their codes while g_999C > 0 (record 10's by g_C04E), else to -1.
 * FUN_446DA: sets g_C07E..g_C072 from seven FUN_1DB79 calls along the row y = 4.
 * FUN_447D4: draws the seven images g_9972..g_9976 along the row y = 4 via FUN_13D2C and FUN_13913.
 * FUN_448C7: for each of the g_999C entries, gets a rectangle from FUN_4AC47 and sets g_C052[i]
 *   from FUN_1DCC9 on it, shrunk by 1 at the top left and 2 at the bottom right.
 * FUN_44927: calls FUN_0B2A7 and FUN_1278A, then FUN_4948F on &g_BD8A, &g_BD88, g_BD86,
 *   g_974C, g_974A and g_BD8C.
 * FUN_44956: calls a fixed sequence of routines (FUN_4DCE7 on g_BD8A, g_BD88, g_BD86 and
 *   FUN_224B9 on 0x43, 0x1C8, 1 among them), then sets g_C088 to 1.
 * FUN_449C0: if g_999C, FUN_4A278() > 0 and g_9444 == 0, steps from g_9EC2[g_999E]'s x, y in
 *   the numpad direction dir (x wrapping by % 60, y clamped to 0..39) and, unless FUN_4A0CE is
 *   set and the record is on another plane (f_02 != g_BD86, f_14 != 1, which shows g_2F42 via
 *   FUN_CF636), moves there via FUN_46AAC; then calls FUN_44956.
 */
#include "MOM.H"

void far FUN_44287(void)
{
    int i;

    g_C04C = -1000;
    g_C04A = -1000;
    g_C048 = -1000;
    g_C046 = -1000;
    g_9740 = -1000;
    g_973E = -1000;
    g_C050 = -1000;
    g_C070 = -1000;
    g_C06E = -1000;
    g_C06C = -1000;
    g_C06A = -1000;
    g_C07E = -1000;
    g_C07C = -1000;
    g_C07A = -1000;
    g_C078 = -1000;
    g_C076 = -1000;
    g_C074 = -1000;
    g_C072 = -1000;
    for (i = 0; i < 9; i++) {
        g_C052[i] = -1000;
    }
    if (g_999C > 0) {
        FUN_448C7();
    } else if (g_9444 == 1) {
        g_C050 = FUN_1DCC9(0xF8, 0xAF, 0x139, 0xC7, g_2E22, -1);
    }
    if (g_BD8A == g_974C && g_BD88 == g_974A) {
        g_9740 = FUN_1E187(0, 0x14, 0x14, 0x12, 0xC, 0xA, &g_9750, &g_974E, -1);
    }
    if (g_BD8A == g_974C && g_BD88 == g_974A) {
        g_973E = FUN_1E187(0xFB, 0x15, 1, 1, 0x3A, 0x1E, &g_9744, &g_9742, -1);
    }
    FUN_446DA();
    FUN_443D1();
}
void far FUN_443D1(void)
{
    if (g_999C > 0) {
        g_C06A = FUN_1DB79(0xF6, 0xB0, g_2E17, g_9964, g_2F75, -1);
        g_C06E = FUN_1DB79(0x118, 0xB0, g_2E17, g_9968, g_2E17, -1);
        g_C06C = FUN_1DB79(0xF6, 0xBA, g_2E17, g_9966, g_2F77, -1);
        g_C070 = -1000;
        if (g_C04E != -1) {
            switch (g_C04E) {
            case 2:
                g_C070 = FUN_1DB79(0x118, 0xBA, g_2E17, g_995E, g_2E17, -1);
                break;
            case 9:
                g_C070 = FUN_1DB79(0x118, 0xBA, g_2E17, g_995C, g_2E17, -1);
                break;
            default:
                g_C070 = FUN_1DB79(0x118, 0xBA, g_2E17, g_9962, g_2F79, -1);
                break;
            }
        }
    }
    if (g_999C < 1) {
        g_C06A = -1000;
        g_C06E = -1000;
        g_C06C = -1000;
        g_C070 = -1000;
        if (g_9444 == 0) {
            g_C06C = FUN_1DB79(0xF6, 0xBA, g_2E17, g_9966, g_2F77, -1);
        }
    }
}

void far FUN_444EF(void)
{
    if (g_999C > 0) {
        FUN_13D2C(g_9964, 0);
        FUN_13913(0xF6, 0xB0, g_9964);
        g_BB7A[7].f_00 = 0xDF;
        FUN_13D2C(g_9968, 0);
        FUN_13913(0x118, 0xB0, g_9968);
        g_BB7A[8].f_00 = 0xE0;
        FUN_13D2C(g_9966, 0);
        FUN_13913(0xF6, 0xBA, g_9966);
        g_BB7A[9].f_00 = 0xE1;
        if (g_C04E != -1) {
            switch (g_C04E) {
            case 2:
                FUN_13D2C(g_995E, 0);
                FUN_13913(0x118, 0xBA, g_995E);
                g_BB7A[10].f_00 = 0xE3;
                break;
            case 9:
                FUN_13D2C(g_995C, 0);
                FUN_13913(0x118, 0xBA, g_995C);
                g_BB7A[10].f_00 = 0xE4;
                break;
            default:
                FUN_13D2C(g_9962, 0);
                FUN_13913(0x118, 0xBA, g_9962);
                g_BB7A[10].f_00 = 0xE2;
                break;
            }
        } else {
            FUN_13D2C(g_9954, 0);
            FUN_13913(0x118, 0xBA, g_9954);
            g_BB7A[10].f_00 = -1;
        }
    } else {
        FUN_13D2C(g_995A, 0);
        FUN_13913(0xF6, 0xB0, g_995A);
        g_BB7A[7].f_00 = -1;
        FUN_13D2C(g_9958, 0);
        FUN_13913(0x118, 0xB0, g_9958);
        g_BB7A[8].f_00 = -1;
        FUN_13D2C(g_9954, 0);
        FUN_13913(0x118, 0xBA, g_9954);
        g_BB7A[10].f_00 = -1;
        FUN_13D2C(g_9966, 0);
        FUN_13913(0xF6, 0xBA, g_9966);
        g_BB7A[9].f_00 = -1;
    }
}

void far FUN_446DA(void)
{
    g_C07E = FUN_1DB79(7, 4, g_2E17, g_9972, g_2F7B, -1);
    g_C07C = FUN_1DB79(0x2F, 4, g_2E17, g_996A, g_2F7D, -1);
    g_C07A = FUN_1DB79(0x59, 4, g_2E17, g_9974, g_2E50, -1);
    g_C078 = FUN_1DB79(0x8C, 4, g_2E17, g_9970, g_2E17, -1);
    g_C076 = FUN_1DB79(0xB8, 4, g_2E17, g_996E, g_2F7F, -1);
    g_C074 = FUN_1DB79(0xE2, 4, g_2E17, g_996C, g_2F81, -1);
    g_C072 = FUN_1DB79(0x10E, 4, g_2E17, g_9976, g_2E24, -1);
}

void far FUN_447D4(void)
{
    FUN_13D2C(g_9972, 0);
    FUN_13913(7, 4, g_9972);
    FUN_13D2C(g_996A, 0);
    FUN_13913(0x2F, 4, g_996A);
    FUN_13D2C(g_9974, 0);
    FUN_13913(0x59, 4, g_9974);
    FUN_13D2C(g_9970, 0);
    FUN_13913(0x8C, 4, g_9970);
    FUN_13D2C(g_996E, 0);
    FUN_13913(0xB8, 4, g_996E);
    FUN_13D2C(g_996C, 0);
    FUN_13913(0xE2, 4, g_996C);
    FUN_13D2C(g_9976, 0);
    FUN_13913(0x10E, 4, g_9976);
}

void far FUN_448C7(void)
{
    int x1;
    int y1;
    int x2;
    int y2;
    int i;

    for (i = 0; i < g_999C; i++) {
        FUN_4AC47(i, &x1, &y1, &x2, &y2);
        g_C052[i] = FUN_1DCC9(x1 - 1, y1 - 1, x2 - 2, y2 - 2, g_2E17, -1);
    }
}

void far FUN_44927(void)
{
    FUN_0B2A7();
    FUN_1278A();
    FUN_4948F(&g_BD8A, &g_BD88, g_BD86, g_974C, g_974A, g_BD8C);
}

void far FUN_44956(void)
{
    FUN_4A5E7();
    FUN_22515();
    FUN_1E9D3();
    FUN_4D9ED();
    FUN_4E310();
    FUN_4E3F2();
    FUN_4DCE7(g_BD8A, g_BD88, g_BD86);
    FUN_44F1A();
    FUN_4A5FE();
    FUN_224B9(0x43, 0x1C8, 1);
    FUN_D24E0();
    FUN_1A147();
    FUN_7B220();
    g_C088 = 1;
}

void far FUN_449C0(int dir)
{
    int count;
    int y;
    int x;

    if (g_999C == 0) {
        return;
    }
    count = FUN_4A278();
    if (count <= 0) {
        return;
    }
    if (g_9444 != 0) {
        return;
    }
    switch (dir) {
    case 1:
        x = (g_9EC2[g_999E].f_00 - 1) % 60;
        y = g_9EC2[g_999E].f_01 + 1;
        break;
    case 2:
        x = g_9EC2[g_999E].f_00;
        y = g_9EC2[g_999E].f_01 + 1;
        break;
    case 3:
        x = (g_9EC2[g_999E].f_00 + 1) % 60;
        y = g_9EC2[g_999E].f_01 + 1;
        break;
    case 4:
        x = (g_9EC2[g_999E].f_00 - 1) % 60;
        y = g_9EC2[g_999E].f_01;
        break;
    case 6:
        x = (g_9EC2[g_999E].f_00 + 1) % 60;
        y = g_9EC2[g_999E].f_01;
        break;
    case 7:
        x = (g_9EC2[g_999E].f_00 - 1) % 60;
        y = g_9EC2[g_999E].f_01 - 1;
        break;
    case 8:
        x = g_9EC2[g_999E].f_00;
        y = g_9EC2[g_999E].f_01 - 1;
        break;
    case 9:
        x = (g_9EC2[g_999E].f_00 + 1) % 60;
        y = g_9EC2[g_999E].f_01 - 1;
        break;
    }
    if (y < 0) {
        y = 0;
    }
    if (y >= 40) {
        y = 39;
    }
    if (FUN_4A0CE() == 0) {
        FUN_46AAC(x, y, g_BD8C, &g_BD8A, &g_BD88, &g_BD86);
    } else if (g_9EC2[g_999E].f_02 == g_BD86 || g_9EC2[g_999E].f_14 == 1) {
        FUN_46AAC(x, y, g_BD8C, &g_BD8A, &g_BD88, &g_BD86);
    } else {
        FUN_CF636(g_2F42);
    }
    FUN_44956();
}

