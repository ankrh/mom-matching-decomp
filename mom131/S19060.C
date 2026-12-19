/* FUN_19FF0: when g_8294 is set, calls FUN_18F24 and FUN_18F49 and sets g_8290 to 1.
   * FUN_1A00C: if g_8294 is set, calls FUN_18F42 and FUN_18F49 and sets g_8290 to -1.
   * FUN_1A028: clears g_8290, then calls FUN_18F50.
   FUN_1A038: calls FUN_07B8F with a*4/16+1, stores the result in g_8246, sets g_8294 to 1,
   g_8292 to b and g_8248 to a.
   * FUN_1A069: if g_8294 is set, reads g_8248 * 4 bytes of the named file into segment g_8246,
   *            calls FUN_18F6E and clears g_8290.
   * FUN_1A0BD: if g_8294 is set, writes g_8248 * 4 bytes at g_8246:0 to the named file ("wb")
   *            and clears g_8290.
   * FUN_1A104: sets the flag g_8272 to 1.
   * FUN_1A10F clears the word g_8272.
   * FUN_1A11A: sets the flag g_8274 to 1.
   * FUN_1A125: clears g_8274.
   * FUN_1A130: stores a record pointer in g_E872 and a count in g_8298, and sets flag g_8296 to 1.
   * FUN_1A147: clears g_8296, g_8298 and the record pointer g_E872.
   * FUN_1A15E: finds the first of the g_8298 records at g_E872 whose rectangle holds the point
   *            (FUN_187EA, FUN_187F5), calls FUN_291F0 with its id and returns 0; else returns 1.
   FUN_1A221: for entry |n| of the far table g_E8AC (g_E8A2 entries), returns f_04 - f_00 + 1,
   or 0 if n is out of range.
   FUN_1A26E: for entry |n| of the far table g_E8AC (g_E8A2 entries), returns f_06 - f_02 + 1,
   or 0 if n is out of range.
   * FUN_1A2BC: returns the global g_E878.
   FUN_1A2C6 returns g_E876.
   FUN_1A2D0 returns g_E874.
   FUN_1A2DA: returns the word at g_8268. */
#include "MOM.H"

void far FUN_19FF0(void)
{
    if (g_8294 != 0) {
        FUN_18F24();
        FUN_18F49();
        g_8290 = 1;
    }
}
void far FUN_1A00C(void)
{
    if (g_8294 != 0) {
        FUN_18F42();
        FUN_18F49();
        g_8290 = -1;
    }
}
void far FUN_1A028(void)
{
    g_8290 = 0;
    FUN_18F50();
}
void far FUN_1A038(int a, int b)
{
    g_8246 = FUN_07B8F(a * 4 / 16 + 1);
    g_8294 = 1;
    g_8292 = b;
    g_8248 = a;
}
void far FUN_1A069(char *name)
{
    int fh;
    int result;

    if (g_8294 != 0) {
        fh = FUN_093A1(name, "rb");
        FUN_09418(0, g_8246, g_8248 << 2, 1, fh);
        FUN_0948C(fh);
        result = FUN_18F6E();
        g_8290 = 0;
    }
}
void far FUN_1A0BD(char *name)
{
    int fp;

    if (g_8294 != 0) {
        fp = FUN_093A1(name, "wb");
        FUN_09447(0, g_8246, g_8248 << 2, 1, fp);
        FUN_0948C(fp);
        g_8290 = 0;
    }
}
void far FUN_1A104(void)
{
    g_8272 = 1;
}
void far FUN_1A10F(void)
{
    g_8272 = 0;
}
void far FUN_1A11A(void)
{
    g_8274 = 1;
}
void far FUN_1A125(void)
{
    g_8274 = 0;
}
void far FUN_1A130(struct s_BB7A *p, int n)
{
    g_E872 = p;
    g_8296 = 1;
    g_8298 = n;
}
void far FUN_1A147(void)
{
    g_8296 = 0;
    g_8298 = 0;
    g_E872 = 0;
}
int far FUN_1A15E(void)
{
    int unused;
    int x;
    int y;
    int i;
    int j;

    unused = 0;
    x = FUN_187EA();
    y = FUN_187F5();
    if (g_8298 == 0) {
        return 1;
    }
    for (i = 0; i < g_8298; i++) {
        j = i * 5;
        if (((int *)g_E872)[j] != -1 && ((int *)g_E872)[j + 1] <= x
            && ((int *)g_E872)[j + 3] >= x && ((int *)g_E872)[j + 2] <= y
            && ((int *)g_E872)[j + 4] >= y) {
            FUN_291F0(((int *)g_E872)[j]);
            i = g_8298;
            return 0;
        }
    }
    return 1;
}
int far FUN_1A221(int n)
{
    int count;

    if (n < 0) n = -n;
    if (n >= g_E8A2) return 0;
    count = g_E8AC[n].f_04 - g_E8AC[n].f_00 + 1;
    return count;
}
int far FUN_1A26E(int n)
{
    int count;

    if (n < 0) n = -n;
    if (n >= g_E8A2) return 0;
    count = g_E8AC[n].f_06 - g_E8AC[n].f_02 + 1;
    return count;
}
int far FUN_1A2BC(void)
{
    return g_E878;
}
int far FUN_1A2C6(void)
{
    return g_E876;
}
int far FUN_1A2D0(void)
{
    return g_E874;
}
int far FUN_1A2DA(void)
{
    return g_8268;
}
