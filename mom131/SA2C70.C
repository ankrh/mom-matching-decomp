/*
 * FUN_A2EBF: lists into p2 (count in g_C926) the 1-based indices of player p1's f_264 entries set to 1, rows 0-4 keeping only the first group of ten with any set, then row 5's first 12 up to its group break.
 * FUN_A3CFC: applies FUN_BE765 to player p1's spells 0xCF and 0xD3 with flag 0.
 */
#include "MOM.H"
int far FUN_A2C70(int p1)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A2EBF(int p1, int *p2)
{
    int row;
    int found;
    int col;
    int first;

    g_C926 = 0;
    for (row = 0; row <= 4; row++) {
        found = 0;
        for (col = 0; col < 40; col++) {
            if (found == 0) {
                first = col / 10;
            }
            if (col / 10 > first) {
                break;
            }
            if (g_9ECA[p1].f_264[row][col] == 1) {
                p2[g_C926] = row * 40 + col + 1;
                g_C926++;
                found = 1;
            }
        }
    }
    found = 0;
    for (col = 0; col < 12; col++) {
        if (found == 1 && (col == 3 || col == 8)) {
            break;
        }
        if (g_9ECA[p1].f_264[5][col] == 1) {
            p2[g_C926] = col + 201;
            g_C926++;
            found = 1;
        }
    }
}

void far FUN_A2F89(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

int far FUN_A312E(int p1, int p2)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_A3252(int p1, int p2, int p3, unsigned char * p4)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A33CE(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A34FB(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_A3846(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_A3B11(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_A3CFC(int p1)
{
    FUN_BE765(p1, 0xCF, 0);
    FUN_BE765(p1, 0xD3, 0);
}

void far FUN_A3D26(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

