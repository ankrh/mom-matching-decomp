/*
 * FUN_D5A00: calls FUN_F2B08, then passes its three arguments on to FUN_D89F0.
 * FUN_D65A6: fills the 20 entries of g_D160 with FUN_0FFA8(4) - 1 each.
 * FUN_D7E27: clears g_D15E and sets each of the 256 bytes of g_D280 to its own index.
 * FUN_D808B: stores in *x and *y the offset of figure index of a group of count (1..8) figures;
 *   built with word alignment (-a), which pads its switch table to an even address.
 */
#include "MOM.H"

void far FUN_D5A00(int a, int b, int c)
{
    FUN_F2B08();
    FUN_D89F0(a, b, c);
}

void far FUN_D65A6(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        g_D160[i] = FUN_0FFA8(4) - 1;
    }
}

void far FUN_D7E27(void)
{
    int i;

    g_D15E = 0;
    for (i = 0; i < 256; i++) {
        g_D280[i] = i;
    }
}

#pragma option -a
void far FUN_D808B(int count, int index, int *x, int *y)
{
    switch (count) {
    case 1:
        *x = 1;
        *y = 8;
        break;
    case 2:
        if (index == 0) {
            *x = -7;
        } else {
            *x = 7;
        }
        *y = 9;
        break;
    case 3:
        if (index == 0) {
            *x = 0;
            *y = 4;
        } else {
            if (index == 1) {
                *x = -6;
            } else {
                *x = 7;
            }
            *y = 10;
        }
        break;
    case 4:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 8;
            *y = 8;
        } else if (index == 2) {
            *x = 1;
            *y = 12;
        } else {
            *x = -7;
            *y = 8;
        }
        break;
    case 5:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 8;
            *y = 8;
        } else if (index == 2) {
            *x = 1;
            *y = 12;
        } else {
            if (index == 3) {
                *x = -7;
            } else {
                *x = 1;
            }
            *y = 8;
        }
        break;
    case 6:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 9;
            *y = 8;
        } else if (index == 2) {
            *x = -8;
            *y = 8;
        } else if (index == 3) {
            *x = 1;
            *y = 12;
        } else if (index == 4) {
            *x = -3;
            *y = 9;
        } else {
            *x = 4;
            *y = 7;
        }
        break;
    case 7:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 10;
            *y = 8;
        } else if (index == 2) {
            *x = -8;
            *y = 8;
        } else if (index == 3) {
            *x = 1;
            *y = 12;
        } else if (index == 4) {
            *x = 6;
            *y = 6;
        } else if (index == 5) {
            *x = -3;
            *y = 11;
        } else {
            *x = 1;
            *y = 8;
        }
        break;
    case 8:
        if (index == 0) {
            *x = 1;
            *y = 4;
        } else if (index == 1) {
            *x = 10;
            *y = 8;
        } else if (index == 2) {
            *x = -8;
            *y = 8;
        } else if (index == 3) {
            *x = 2;
            *y = 12;
        } else if (index == 4) {
            *x = 6;
            *y = 6;
        } else if (index == 5) {
            *x = -3;
            *y = 12;
        } else if (index == 6) {
            *x = -2;
            *y = 7;
        } else {
            *x = 3;
            *y = 9;
        }
        break;
    }
}
