/*
 * FUN_C60E0: clears the word g_6ED6.
 * FUN_C6462: marks runs of cells -5 in fixed rows/columns of the grid g_CA7A beside occupied
 *            cells, joins marked crossing points g_6ED8[]/g_6EE0[], fills junctions with two or
 *            more marked neighbours, then redraws (FUN_13D2C/13BBB/13D92, FUN_C73C3, FUN_152D2).
 * FUN_C73C3: for each cell of fixed rows/columns of the 23-wide grid g_CA7A that holds -2,
 *            zeroes a pattern at a fixed spot in picture pic (FUN_C7D85/C7E2A/C7ECF).
 * FUN_C7D85: zeroes a fixed 12-row pattern of bytes in picture pic's data (past its 0x12-byte
 *            header), starting at x * stride + y, the stride being FUN_07A3D(pic, 2).
 * FUN_C7E2A: as FUN_C7D85, but a 10-row pattern (6 three-byte rows in the middle, not 8).
 * FUN_C7ECF: zeroes a fixed 10-row diamond-like pattern (rows of 1,2,3,4,5,5,4,3,2,1 bytes) in picture pic's data, starting at x * stride + y + 0x17.
 */
#include "MOM.H"

void far FUN_C60E0(void)
{
    g_6ED6 = 0;
}

void far FUN_C6462(int x0, int y0)
{
    int n;
    int i;
    int b;
    int a;
    int c;
    int x;
    int y;
    int x2;
    int y2;

    for (i = 0; i < 4; i++) {
        if (g_CA7A[1][i] > 0) {
            for (a = 0; a < 4; a++) g_CA7A[0][a] = -5;
            i = 1000;
        }
    }
    for (i = 5; i < 9; i++) {
        if (g_CA7A[1][i] > 0) {
            for (a = 5; a < 9; a++) g_CA7A[0][a] = -5;
            i = 1000;
        }
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[1][i] > 0) {
            for (a = 10; a < 13; a++) g_CA7A[0][a] = -5;
            i = 1000;
        }
    }
    for (i = 14; i < 18; i++) {
        if (g_CA7A[1][i] > 0) {
            for (a = 14; a < 18; a++) g_CA7A[5][a] = -5;
            i = 1000;
        }
    }

    for (i = 1; i < 4; i++) {
        if (g_CA7A[4][i] > 0 || g_CA7A[6][i] > 0) {
            for (a = 0; a < 4; a++) g_CA7A[5][a] = -5;
            i = 1000;
        }
    }
    for (i = 5; i < 9; i++) {
        if (g_CA7A[4][i] > 0 || g_CA7A[6][i] > 0) {
            for (a = 5; a < 9; a++) g_CA7A[5][a] = -5;
            i = 1000;
        }
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[4][i] > 0 || g_CA7A[6][i] > 0) {
            for (a = 10; a < 13; a++) g_CA7A[5][a] = -5;
            i = 1000;
        }
    }
    for (i = 19; i < 23; i++) {
        if (g_CA7A[4][i] > 0 || g_CA7A[6][i] > 0) {
            for (a = 19; a < 23; a++) g_CA7A[5][a] = -5;
            i = 1000;
        }
    }

    for (i = 2; i < 4; i++) {
        if (g_CA7A[8][i] > 0 || g_CA7A[10][i] > 0) {
            for (a = 2; a < 4; a++) g_CA7A[9][a] = -5;
            i = 1000;
        }
    }
    for (i = 5; i < 9; i++) {
        if (g_CA7A[8][i] > 0 || g_CA7A[10][i] > 0) {
            for (a = 5; a < 9; a++) g_CA7A[9][a] = -5;
            i = 1000;
        }
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[8][i] > 0 || g_CA7A[10][i] > 0) {
            for (a = 10; a < 13; a++) g_CA7A[9][a] = -5;
            i = 1000;
        }
    }
    for (i = 14; i < 18; i++) {
        if (g_CA7A[8][i] > 0 || g_CA7A[10][i] > 0) {
            for (a = 14; a < 18; a++) g_CA7A[9][a] = -5;
            i = 1000;
        }
    }
    for (i = 19; i < 23; i++) {
        if (g_CA7A[8][i] > 0 || g_CA7A[10][i] > 0) {
            for (a = 19; a < 23; a++) g_CA7A[9][a] = -5;
            i = 1000;
        }
    }

    for (i = 5; i < 9; i++) {
        if (g_CA7A[13][i] > 0) {
            for (a = 5; a < 9; a++) g_CA7A[14][a] = -5;
            i = 1000;
        }
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[13][i] > 0) {
            for (a = 10; a < 13; a++) g_CA7A[14][a] = -5;
            i = 1000;
        }
    }
    for (i = 14; i < 18; i++) {
        if (g_CA7A[13][i] > 0) {
            for (a = 14; a < 18; a++) g_CA7A[14][a] = -5;
            i = 1000;
        }
    }
    for (i = 19; i < 23; i++) {
        if (g_CA7A[13][i] > 0) {
            for (a = 19; a < 23; a++) g_CA7A[14][a] = -5;
            i = 1000;
        }
    }

    for (a = 0; a < 4; a++) {
        switch (a) {
        case 0: i = 4; break;
        case 1: i = 9; break;
        case 2: i = 13; break;
        case 3: i = 18; break;
        }
        for (b = 1; b < 5; b++) {
            if (g_CA7A[b][i - 1] > 0 || g_CA7A[b][i + 1] > 0) {
                for (c = 1; c < 5; c++) g_CA7A[c][i] = -5;
                b = 1000;
            }
        }
        for (b = 6; b < 9; b++) {
            if (g_CA7A[b][i - 1] > 0 || g_CA7A[b][i + 1] > 0) {
                for (c = 6; c < 9; c++) g_CA7A[c][i] = -5;
                b = 1000;
            }
        }
        for (b = 10; b < 14; b++) {
            if (g_CA7A[b][i - 1] > 0 || g_CA7A[b][i + 1] > 0) {
                for (c = 10; c < 14; c++) g_CA7A[c][i] = -5;
                b = 1000;
            }
        }
    }

    for (c = 0; c < 4; c++) {
        for (a = 0; a < 4; a++) {
            x = g_6ED8[a];
            y = g_6EE0[c];
            n = 0;
            if (g_CA7A[y - 1][x] == -5 && y > 0) n++;
            if (g_CA7A[y + 1][x] == -5 && y < 14) n++;
            if (g_CA7A[y][x - 1] == -5 && x > 0) n++;
            if (g_CA7A[y][x + 1] == -5 && x < 22) n++;
            if (n > 0) {
                if (a > 0 && g_CA7A[y][x - 1] != -5) {
                    x2 = g_6ED8[a - 1];
                    y2 = y;
                    n = 0;
                    if (g_CA7A[y2 - 1][x2] == -5 && y2 > 0) n++;
                    if (g_CA7A[y2 + 1][x2] == -5 && y2 < 14) n++;
                    if (g_CA7A[y2][x2 - 1] == -5 && x2 > 0) n++;
                    if (g_CA7A[y2][x2 + 1] == -5 && x2 < 22) n++;
                    if (n > 0) {
                        for (i = x2 + 1; i < x; i++) g_CA7A[y][i] = -5;
                    }
                }
                if (a < 3 && g_CA7A[y][x + 1] != -5) {
                    x2 = g_6ED8[a + 1];
                    y2 = y;
                    n = 0;
                    if (g_CA7A[y2 - 1][x2] == -5 && y2 > 0) n++;
                    if (g_CA7A[y2 + 1][x2] == -5 && y2 < 14) n++;
                    if (g_CA7A[y2][x2 - 1] == -5 && x2 > 0) n++;
                    if (g_CA7A[y2][x2 + 1] == -5 && x2 < 22) n++;
                    if (n > 0) {
                        for (i = x + 1; i < x2; i++) g_CA7A[y][i] = -5;
                    }
                }
                if (c > 0 && g_CA7A[y - 1][x] != -5) {
                    x2 = x;
                    y2 = g_6EE0[c - 1];
                    n = 0;
                    if (g_CA7A[y2 - 1][x2] == -5 && y2 > 0) n++;
                    if (g_CA7A[y2 + 1][x2] == -5 && y2 < 14) n++;
                    if (g_CA7A[y2][x2 - 1] == -5 && x2 > 0) n++;
                    if (g_CA7A[y2][x2 + 1] == -5 && x2 < 22) n++;
                    if (n > 0) {
                        for (b = y2 + 1; b < y; b++) g_CA7A[b][x] = -5;
                    }
                }
                if (c < 3 && g_CA7A[y + 1][x] != -5) {
                    x2 = x;
                    y2 = g_6EE0[c + 1];
                    n = 0;
                    if (g_CA7A[y2 - 1][x2] == -5 && y2 > 0) n++;
                    if (g_CA7A[y2 + 1][x2] == -5 && y2 < 14) n++;
                    if (g_CA7A[y2][x2 - 1] == -5 && x2 > 0) n++;
                    if (g_CA7A[y2][x2 + 1] == -5 && x2 < 22) n++;
                    if (n > 0) {
                        for (b = y + 1; b < y2; b++) g_CA7A[b][x] = -5;
                    }
                }
            }
        }
    }

    n = 0;
    if (g_CA7A[0][3] == -5) n++;
    if (g_CA7A[0][5] == -5) n++;
    if (g_CA7A[1][4] == -5) n++;
    if (n > 1) g_CA7A[0][4] = -5;
    n = 0;
    if (g_CA7A[0][8] == -5) n++;
    if (g_CA7A[0][10] == -5) n++;
    if (g_CA7A[1][9] == -5) n++;
    if (n > 1) g_CA7A[0][9] = -5;
    n = 0;
    if (g_CA7A[0][12] == -5) n++;
    if (g_CA7A[0][14] == -5) n++;
    if (g_CA7A[1][13] == -5) n++;
    if (n > 1) g_CA7A[0][13] = -5;

    n = 0;
    if (g_CA7A[5][3] == -5) n++;
    if (g_CA7A[5][5] == -5) n++;
    if (g_CA7A[6][4] == -5) n++;
    if (g_CA7A[4][4] == -5) n++;
    if (n > 1) g_CA7A[5][4] = -5;
    n = 0;
    if (g_CA7A[5][8] == -5) n++;
    if (g_CA7A[5][10] == -5) n++;
    if (g_CA7A[6][9] == -5) n++;
    if (g_CA7A[4][9] == -5) n++;
    if (n > 1) g_CA7A[5][9] = -5;
    n = 0;
    if (g_CA7A[5][12] == -5) n++;
    if (g_CA7A[5][14] == -5) n++;
    if (g_CA7A[6][13] == -5) n++;
    if (g_CA7A[4][13] == -5) n++;
    if (n > 1) g_CA7A[5][13] = -5;
    n = 0;
    if (g_CA7A[5][17] == -5) n++;
    if (g_CA7A[5][19] == -5) n++;
    if (g_CA7A[6][18] == -5) n++;
    if (g_CA7A[4][18] == -5) n++;
    if (n > 1) g_CA7A[5][18] = -5;

    n = 0;
    if (g_CA7A[9][3] == -5) n++;
    if (g_CA7A[9][5] == -5) n++;
    if (g_CA7A[10][4] == -5) n++;
    if (g_CA7A[8][4] == -5) n++;
    if (n > 1) g_CA7A[9][4] = -5;
    n = 0;
    if (g_CA7A[9][8] == -5) n++;
    if (g_CA7A[9][10] == -5) n++;
    if (g_CA7A[10][9] == -5) n++;
    if (g_CA7A[8][9] == -5) n++;
    if (n > 1) g_CA7A[9][9] = -5;
    n = 0;
    if (g_CA7A[9][12] == -5) n++;
    if (g_CA7A[9][14] == -5) n++;
    if (g_CA7A[10][13] == -5) n++;
    if (g_CA7A[8][13] == -5) n++;
    if (n > 1) g_CA7A[9][13] = -5;
    n = 0;
    if (g_CA7A[9][17] == -5) n++;
    if (g_CA7A[9][19] == -5) n++;
    if (g_CA7A[10][18] == -5) n++;
    if (g_CA7A[8][18] == -5) n++;
    if (n > 1) g_CA7A[9][18] = -5;

    n = 0;
    if (g_CA7A[14][3] == -5) n++;
    if (g_CA7A[14][5] == -5) n++;
    if (g_CA7A[13][4] == -5) n++;
    if (n > 1) g_CA7A[14][4] = -5;
    n = 0;
    if (g_CA7A[14][8] == -5) n++;
    if (g_CA7A[14][10] == -5) n++;
    if (g_CA7A[13][9] == -5) n++;
    if (n > 1) g_CA7A[14][9] = -5;
    n = 0;
    if (g_CA7A[14][12] == -5) n++;
    if (g_CA7A[14][14] == -5) n++;
    if (g_CA7A[13][13] == -5) n++;
    if (n > 1) g_CA7A[14][13] = -5;
    n = 0;
    if (g_CA7A[14][17] == -5) n++;
    if (g_CA7A[14][19] == -5) n++;
    if (g_CA7A[13][18] == -5) n++;
    if (n > 1) g_CA7A[14][18] = -5;

    FUN_13D2C(g_9344, g_CA82);
    FUN_13BBB(g_9344, g_CA88);
    ((void (far *)(int, int))FUN_13D92)(g_CA80, 0);
    FUN_13BBB(g_CA80, g_998C);
    FUN_C73C3(g_CA88);
    FUN_152D2(x0 + 1, y0 + 0x11, g_CA88);
}
void far FUN_C73C3(int pic)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        if (g_CA7A[0][i] == -2) {
            FUN_C7D85(i * 10 + 29, 4, pic);
        }
    }
    if (g_CA7A[0][4] == -2) {
        FUN_C7E2A(0x45, 4, pic);
        if (g_CA7A[0][3] == -2 || g_CA7A[0][5] == -2) {
            FUN_C7E2A(0x48, 1, pic);
        }
    }
    for (i = 5; i < 9; i++) {
        if (g_CA7A[0][i] == -2) {
            FUN_C7D85(i * 10 + 27, 4, pic);
        }
    }
    if (g_CA7A[0][9] == -2) {
        FUN_C7E2A(0x75, 4, pic);
        if (g_CA7A[0][8] == -2 || g_CA7A[0][10] == -2) {
            FUN_C7E2A(0x78, 1, pic);
        }
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[0][i] == -2) {
            FUN_C7D85(i * 10 + 25, 4, pic);
        }
    }
    if (g_CA7A[0][13] == -2) {
        FUN_C7E2A(0x9A, 4, pic);
        if (g_CA7A[0][12] == -2 || g_CA7A[0][14] == -2) {
            FUN_C7E2A(0x9D, 1, pic);
        }
    }
    for (i = 14; i < 18; i++) {
        if (g_CA7A[0][i] == -2) {
            FUN_C7D85(i * 10 + 22, 4, pic);
        }
    }

    for (i = 1; i < 4; i++) {
        if (g_CA7A[5][i] == -2) {
            FUN_C7D85(i * 10 + 6, 0x1B, pic);
        }
    }
    if (g_CA7A[5][4] == -2) {
        FUN_C7E2A(0x2E, 0x1B, pic);
    }
    for (i = 5; i < 9; i++) {
        if (g_CA7A[5][i] == -2) {
            FUN_C7D85(i * 10 + 4, 0x1B, pic);
        }
    }
    if (g_CA7A[5][9] == -2) {
        FUN_C7E2A(0x5E, 0x1B, pic);
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[5][i] == -2) {
            FUN_C7D85(i * 10 + 2, 0x1B, pic);
        }
    }
    if (g_CA7A[5][13] == -2) {
        FUN_C7E2A(0x83, 0x1B, pic);
    }
    for (i = 14; i < 18; i++) {
        if (g_CA7A[5][i] == -2) {
            FUN_C7D85(i * 10, 0x1B, pic);
        }
    }
    if (g_CA7A[5][18] == -2) {
        FUN_C7E2A(0xB4, 0x1B, pic);
    }
    if (g_CA7A[5][19] == -2) {
        FUN_C7D85(0xBC, 0x1B, pic);
    }

    for (i = 3; i < 4; i++) {
        if (g_CA7A[9][i] == -2) {
            FUN_C7D85(i * 10 - 12, 0x2D, pic);
        }
    }
    if (g_CA7A[9][4] == -2) {
        FUN_C7E2A(0x1C, 0x2D, pic);
    }
    for (i = 5; i < 9; i++) {
        if (g_CA7A[9][i] == -2) {
            FUN_C7D85(i * 10 - 14, 0x2D, pic);
        }
    }
    if (g_CA7A[9][9] == -2) {
        FUN_C7E2A(0x4C, 0x2D, pic);
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[9][i] == -2) {
            FUN_C7D85(i * 10 - 16, 0x2D, pic);
        }
    }
    if (g_CA7A[9][13] == -2) {
        FUN_C7E2A(0x71, 0x2D, pic);
    }
    for (i = 14; i < 18; i++) {
        if (g_CA7A[9][i] == -2) {
            FUN_C7D85(i * 10 - 19, 0x2D, pic);
        }
    }
    if (g_CA7A[9][18] == -2) {
        FUN_C7E2A(0xA1, 0x2D, pic);
    }
    for (i = 19; i < 22; i++) {
        if (g_CA7A[9][i] == -2) {
            FUN_C7D85(i * 10 - 21, 0x2D, pic);
        }
    }

    if (g_CA7A[14][4] == -2) {
        FUN_C7E2A(5, 0x44, pic);
        FUN_C7E2A(0, 0x44, pic);
        FUN_C7E2A(2, 0x47, pic);
    }
    for (i = 5; i < 9; i++) {
        if (g_CA7A[14][i] == -2) {
            FUN_C7D85(i * 10 - 37, 0x44, pic);
        }
    }
    if (g_CA7A[14][9] == -2) {
        FUN_C7E2A(0x35, 0x44, pic);
        if (g_CA7A[14][8] == -2 || g_CA7A[14][10] == -2) {
            FUN_C7E2A(0x34, 0x47, pic);
        }
    }
    for (i = 10; i < 13; i++) {
        if (g_CA7A[14][i] == -2) {
            FUN_C7D85(i * 10 - 39, 0x44, pic);
        }
    }
    if (g_CA7A[14][13] == -2) {
        FUN_C7E2A(0x5B, 0x44, pic);
        if (g_CA7A[14][12] == -2 || g_CA7A[14][14] == -2) {
            FUN_C7E2A(0x59, 0x47, pic);
        }
    }
    for (i = 14; i < 18; i++) {
        if (g_CA7A[14][i] == -2) {
            FUN_C7D85(i * 10 - 41, 0x44, pic);
        }
    }
    if (g_CA7A[14][18] == -2) {
        FUN_C7E2A(0x8B, 0x44, pic);
        if (g_CA7A[14][17] == -2 || g_CA7A[14][19] == -2) {
            FUN_C7E2A(0x89, 0x47, pic);
        }
    }
    for (i = 19; i < 23; i++) {
        if (g_CA7A[14][i] == -2) {
            FUN_C7D85(i * 10 - 44, 0x44, pic);
        }
    }

    for (j = 1; j < 5; j++) {
        if (g_CA7A[j][4] == -2) {
            FUN_C7ECF(0x46 - j * 5, j * 5 - 1, pic);
        }
    }
    for (j = 6; j < 9; j++) {
        if (g_CA7A[j][4] == -2) {
            FUN_C7ECF(0x48 - j * 5, j * 5 - 3, pic);
        }
    }
    for (j = 10; j < 14; j++) {
        if (g_CA7A[j][4] == -2) {
            FUN_C7ECF(0x4A - j * 5, j * 5 - 5, pic);
        }
    }
    for (j = 1; j < 5; j++) {
        if (g_CA7A[j][9] == -2) {
            FUN_C7ECF(0x76 - j * 5, j * 5 - 1, pic);
        }
    }
    for (j = 6; j < 9; j++) {
        if (g_CA7A[j][9] == -2) {
            FUN_C7ECF(0x78 - j * 5, j * 5 - 3, pic);
        }
    }
    for (j = 10; j < 14; j++) {
        if (g_CA7A[j][9] == -2) {
            FUN_C7ECF(0x7A - j * 5, j * 5 - 5, pic);
        }
    }
    for (j = 1; j < 5; j++) {
        if (g_CA7A[j][13] == -2) {
            FUN_C7ECF(0x9C - j * 5, j * 5 - 1, pic);
        }
    }
    for (j = 6; j < 9; j++) {
        if (g_CA7A[j][13] == -2) {
            FUN_C7ECF(0x9E - j * 5, j * 5 - 3, pic);
        }
    }
    for (j = 10; j < 14; j++) {
        if (g_CA7A[j][13] == -2) {
            FUN_C7ECF(0xA0 - j * 5, j * 5 - 5, pic);
        }
    }
    for (j = 2; j < 5; j++) {
        if (g_CA7A[j][18] == -2) {
            FUN_C7ECF(0xCC - j * 5, j * 5 - 1, pic);
        }
    }
    for (j = 6; j < 9; j++) {
        if (g_CA7A[j][18] == -2) {
            FUN_C7ECF(0xCE - j * 5, j * 5 - 3, pic);
        }
    }
    for (j = 10; j < 14; j++) {
        if (g_CA7A[j][18] == -2) {
            FUN_C7ECF(0xD0 - j * 5, j * 5 - 5, pic);
        }
    }
}
void far FUN_C7D85(int x, int y, int pic)
{
    int width;
    int i;
    char far *p;
    int pos;

    width = FUN_07A3D(pic, 2);
    p = (char far *)FUN_07F20(pic);
    pos = width * x + y + 0x12;
    p[pos] = 0;
    pos += width - 1;
    p[pos] = 0;
    p[pos + 1] = 0;
    pos += width - 1;
    for (i = 0; i < 8; i++) {
        p[pos] = 0;
        p[pos + 1] = 0;
        p[pos + 2] = 0;
        pos += width;
    }
    p[pos] = 0;
    p[pos + 1] = 0;
    pos += width;
    p[pos] = 0;
}

void far FUN_C7E2A(int x, int y, int pic)
{
    int width;
    int i;
    char far *p;
    int pos;

    width = FUN_07A3D(pic, 2);
    p = (char far *)FUN_07F20(pic);
    pos = width * x + y + 0x12;
    p[pos] = 0;
    pos += width - 1;
    p[pos] = 0;
    p[pos + 1] = 0;
    pos += width - 1;
    for (i = 0; i < 6; i++) {
        p[pos] = 0;
        p[pos + 1] = 0;
        p[pos + 2] = 0;
        pos += width;
    }
    p[pos] = 0;
    p[pos + 1] = 0;
    pos += width;
    p[pos] = 0;
}

void far FUN_C7ECF(int x, int y, int pic)
{
    int width;
    char far *p;
    int pos;

    width = FUN_07A3D(pic, 2);
    p = (char far *)FUN_07F20(pic);
    pos = width * x + y + 0x17;
    p[pos] = 0;
    pos += width - 1;
    p[pos] = 0;
    p[pos + 1] = 0;
    pos += width - 1;
    p[pos] = 0;
    p[pos + 1] = 0;
    p[pos + 2] = 0;
    pos += width - 1;
    p[pos] = 0;
    p[pos + 1] = 0;
    p[pos + 2] = 0;
    p[pos + 3] = 0;
    pos += width - 1;
    p[pos] = 0;
    p[pos + 1] = 0;
    p[pos + 2] = 0;
    p[pos + 3] = 0;
    p[pos + 4] = 0;
    pos += width;
    p[pos] = 0;
    p[pos + 1] = 0;
    p[pos + 2] = 0;
    p[pos + 3] = 0;
    p[pos + 4] = 0;
    pos += width;
    p[pos] = 0;
    p[pos + 1] = 0;
    p[pos + 2] = 0;
    p[pos + 3] = 0;
    pos += width;
    p[pos] = 0;
    p[pos + 1] = 0;
    p[pos + 2] = 0;
    pos += width;
    p[pos] = 0;
    p[pos + 1] = 0;
    pos += width;
    p[pos] = 0;
}


