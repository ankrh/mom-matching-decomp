/*
 * FUN_C60E0: clears the word g_6ED6.
 * FUN_C7D85: zeroes a fixed 12-row pattern of bytes in picture pic's data (past its 0x12-byte
 *            header), starting at x * stride + y, the stride being FUN_07A3D(pic, 2).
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
