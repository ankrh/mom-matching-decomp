/*
 * FUN_C60E0: clears the word g_6ED6.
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
