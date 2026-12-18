/*
   FUN_A4010: takes 1-10% of player p's FUN_9801A value as r (at least 1), stores the sum of
   the first (value - r, less 10 if f_40 > 0) even numbers plus 1 in f_230, and returns r.
 */
#include "MOM.H"

int far FUN_A4010(int p)
{
    int n;
    int i;
    long sum;
    int k;
    int x;
    int r;

    x = FUN_9801A(p);
    r = FUN_0FFA8(10);
    r = (long)x * r / 100;
    if (r == 0) r = 1;
    n = x - r;
    if (g_9EF8[p].f_40 > 0) n -= 10;
    sum = 0;
    k = 0;
    for (i = 0; i < n; i++) {
        sum += k;
        k += 2;
    }
    g_9EF8[p].f_230 = sum + 1;
    return r;
}
