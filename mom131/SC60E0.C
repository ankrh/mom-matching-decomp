/*
 * FUN_C60E0: clears the word g_6ED6.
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

