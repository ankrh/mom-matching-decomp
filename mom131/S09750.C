/* FUN_09FCB: opens a file, reads the offset table entry of record b, allocates memory for the
   record by mode d and reads it in 32K chunks; returns the segment, or 0.
   FUN_0A92A: passes the first word of each of the g_762A 12-byte records at g_E606, then
   g_E5EC if it is nonzero, to FUN_095C2.
   FUN_0A960: calls FUN_095C2 with f_01 of each g_E605 record, of g_762A, whose f_00 is 1.
   FUN_0AA80: returns the word at ds:0xE5FA. */
#include "MOM.H"

int far FUN_09FCB(int a, int b, int c, int d, int e)
{
    int h;
    int n;
    int flag;
    int chunk;
    int dst;
    unsigned paras;
    long start;
    long len;
    long pos;
    register int s = c;
    register int result = 0;

    h = FUN_0A8D5(a);
    if (h == 0)
        goto done;
    if (g_E5F6 == 1) {
        FUN_095DC(&flag, 0, 6L, 2, h);
        if (flag != 0)
            FUN_0919A(a, 13, b);
        else
            result = FUN_0A269(h, a, b, s, d, e);
        goto done;
    }
    FUN_095DC(&n, 0, 0, 0, 2, h);
    if (b >= n)
        return 0;
    if (e == 0)
        pos = ((long)b << 2) + 8;
    else
        pos = ((long)b << 2) + 0x208;
    FUN_095DC(&start, 0, pos, 4, h);
    FUN_095DC(&len, 0, pos + 4, 4, h);
    len -= start;
    if (len > 0) {
        paras = len / 16;
        if (paras & 0xF)
            paras++;
        switch (d) {
        case 0:
            result = FUN_07C78(paras);
            if (result == 0)
                return 0;
            break;
        case 1:
            if (FUN_07A02(s) == 0)
                return 0;
            if (FUN_07A3D(s, 8) - 1 < paras)
                return 0;
            result = s + 1;
            FUN_07A7D(s, 10, paras + 1);
            break;
        case 2:
            if (FUN_07A02(s == 0 ? 1 : 0) != 0)
                return 0;
            if (FUN_07EED(s) < paras)
                return 0;
            result = s + FUN_07A3D(s, 10);
            FUN_07A7D(s, 10, paras + FUN_07A3D(s, 10));
            break;
        }
        if (result != 0) {
            dst = result;
            chunk = 0x8000;
            while (len > 0x8000L) {
                len -= 0x8000L;
                FUN_095DC(0, dst, start, chunk, h);
                start += 0x8000L;
                dst += 0x800;
            }
            if (len > 0) {
                chunk = len % 0x8000L;
                FUN_095DC(0, dst, start, chunk, h);
            }
        }
    }
done:
    return result;
}
int far FUN_0A269(int a, int b, int c, int d, int e, int f)
{
    return 0;
}
int far FUN_0A8D5(int a)
{
    return 0;
}
void far FUN_0A92A(void)
{
    int i;

    for (i = 0; i < g_762A; i++) {
        FUN_095C2(g_E606[i].f_00);
    }
    if (g_E5EC != 0) {
        FUN_095C2(g_E5EC);
    }
}

void far FUN_0A960(void)
{
    int i;

    for (i = 0; i < g_762A; i++) {
        if (g_E605[i].f_00 == 1) {
            FUN_095C2(g_E605[i].f_01);
        }
    }
}

int far FUN_0AA80(void)
{
    return g_E5FA;
}
