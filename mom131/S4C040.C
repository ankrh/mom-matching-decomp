/*
 * FUN_4CFC9 maps an item index to a rectangle using row lengths and grid origins.
 * FUN_4D060 passes the selected record's first three fields to FUN_4F428 with a fixed rectangle.
 * FUN_4D0E7 searches successive groups for a record index and returns its position.
 * FUN_4D256 groups matching records into an index list and counts them per row.
 * FUN_4D327 sets g_C0C6 to g_C0C8 plus six, capped at six and g_C0C4.
 * FUN_4D509 draws text, splitting it into two lines with a hyphen if it does not fit.
 * FUN_4D5D0 maps an index to a 32 by 32 rectangle in a two-column grid.
 */
#include "MOM.H"
void far FUN_4C040(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4C732(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_4CDFE(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_4CFC9(int n, int *x1, int *y1, int *x2, int *y2)
{
    int done, column;
    register int total, row;
    row = 0;
    total = g_C114[row];
    done = 0;
    while (!done) {
        if (total > n) {
            total = total - g_C114[row];
            column = n - total;
            total = column;
            *x1 = g_C0E0 + total * 18 - 1;
            *y1 = g_C0DE + row * 22 - 1;
            *x2 = *x1 + 18;
            *y2 = *y1 + 16;
            done = 1;
        } else {
            row++;
            total += g_C114[row];
        }
    }
}

void far FUN_4D060(void)
{
    int a, b, c;
    a = g_9EC2[g_C110[g_C0BA]].f_00;
    b = g_9EC2[g_C110[g_C0BA]].f_01;
    c = g_9EC2[g_C110[g_C0BA]].f_02;
    FUN_4F428(0x56, 0xa4, 0x31, 0x21, c, a, b);
}

int far FUN_4D0E7(int value)
{
    int result, started;
    register int i, found;
    started = 0;
    found = 0;
    while (!found) {
        for (i = 0; i < g_C0CC; i++) {
            if (g_C110[i] == value) {
                result = i;
                found = 1;
                break;
            }
        }
        if (!found) {
            if (!started) {
                g_C0C8 = 0;
                started = 1;
            } else {
                g_C0C8++;
            }
            FUN_4D256();
        }
    }
    return result;
}

void far FUN_4D14B(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0);
}

void far FUN_4D256(void)
{
    int count;
    register int i, j;
    FUN_4D327();
    count = 0;
    for (i = 0; i < g_C0C6; i++) {
        g_C114[i] = 0;
        for (j = 0; j < g_BD92; j++) {
            if (g_9EC2[j].f_03 == g_BD8C &&
                g_9EC2[j].f_00 == g_C118[i + g_C0C8] &&
                g_9EC2[j].f_01 == g_C116[i + g_C0C8] &&
                g_9EC2[j].f_02 == g_C112[i + g_C0C8]) {
                g_C110[count++] = j;
                g_C114[i] = g_C114[i] + 1;
            }
        }
    }
}

void far FUN_4D327(void)
{
    g_C0C6 = g_C0C8 + 6;
    if (g_C0C6 > 6)
        g_C0C6 = 6;
    if (g_C0C6 > g_C0C4)
        g_C0C6 = g_C0C4;
}

void far FUN_4D351(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_4D509(int x, int y, int w, int dy, int align, char *s)
{
    int width, remaining;
    char buf[12];
    register int i, half;
    width = FUN_0ED06(w, s, align);
    if (width < 1) {
        half = FUN_06699(s) / 2;
        remaining = FUN_06699(s) - half;
        for (i = 0; i < half; i++)
            buf[i] = s[i];
        buf[half] = '-';
        buf[half + 1] = 0;
        FUN_0E3D1(x, y, w, buf, align);
        for (i = 0; i < remaining; i++)
            buf[i] = s[half + i];
        buf[remaining] = 0;
        FUN_0E3D1(x, y + dy, w, buf, align);
    } else {
        FUN_0E3D1(x, y, w, s, align);
    }
}

void far FUN_4D5D0(int n, int *x1, int *y1, int *x2, int *y2)
{
    *x1 = g_C0D4 + (n % 2) * 265;
    *y1 = g_C0D2 + (n / 2) * 51;
    *x2 = *x1 + 32;
    *y2 = *y1 + 32;
}

