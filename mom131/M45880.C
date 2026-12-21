/* * FUN_M459EA: clears g_9D22, then for every pair of players in g_9ECA sets both ways a relation score from their f_5A traits (at least -90) into f_152 and f_182, and clears f_4B0.
   * FUN_M45C0E clears field 22 of 138 records and 250 bytes of another array. */
#include "MOM.H"
void far FUN_M45880(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M45943(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_M459EA(void)
{
    int i;
    int j;
    int v;
    int a;
    int b;
    int c;
    int d;
    int e;

    g_9D22 = 0;
    for (i = 0; i < g_BD9C; i++) {
        for (j = i + 1; j < g_BD9C; j++) {
            v = 0;
            a = g_9ECA[i].f_5A[4];
            if (g_9ECA[j].f_5A[4] > a) a = g_9ECA[j].f_5A[4];
            b = g_9ECA[i].f_5A[3];
            b += g_9ECA[j].f_5A[3];
            c = g_9ECA[i].f_5A[2];
            if (g_9ECA[j].f_5A[2] > c) c = g_9ECA[j].f_5A[2];
            v = 0;
            if (b > 0 && a > 0) {
                v -= (b + a) * 5;
            } else {
                v += b * 2;
                v -= a * 3;
            }
            v -= c * 2;
            d = g_9ECA[j].f_5A[1];
            e = g_9ECA[i].f_5A[1];
            if (e < d) d = e;
            v += d * 2;
            d = g_9ECA[j].f_5A[2];
            e = g_9ECA[i].f_5A[2];
            if (e < d) d = e;
            v += d * 2;
            d = g_9ECA[j].f_5A[0];
            e = g_9ECA[i].f_5A[0];
            if (e < d) d = e;
            v += d * 2;
            d = g_9ECA[j].f_5A[3];
            e = g_9ECA[i].f_5A[3];
            if (e < d) d = e;
            v += d * 2;
            if (v < -90) v = -90;
            g_9ECA[i].f_152[j] = v;
            g_9ECA[j].f_152[i] = v;
            g_9ECA[i].f_182[j] = v;
            g_9ECA[j].f_182[i] = v;
            g_9ECA[i].f_4B0[j] = 0;
            g_9ECA[j].f_4B0[i] = 0;
        }
    }
}

void far FUN_M45C0E(void)
{
    register int i;
    for (i = 0; i < 138; i++)
        g_9136[i].f_22 = 0;
    for (i = 0; i < 250; i++)
        g_913A[i] = 0;
}

void far FUN_M45C46(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M45D32(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_M461ED(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_M46287(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_M465BE(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_M46FA6(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_M47C2B(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M47CED(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_BC4B9(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_M483A0(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M48411(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M48853(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_06F96(int * p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

