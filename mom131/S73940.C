/* FUN_73F07 finds the first record matching three fields and excluding a fourth value.
   FUN_73F83 finds the first record matching three fields.
   FUN_73FE8 finds the minimum field among listed units, with an early override for special units.
   FUN_74096 calls FUN_740F9 with unit data and sets a flag when it succeeds.
   FUN_7433F displays the reasons troops cannot enter the city.
   FUN_743C3 formats a half-unit value and draws it at the given coordinates.
 */
#include "MOM.H"
void far FUN_73940(int p1, signed char * p2, signed char * p3, int p4, signed char * p5, int p6, int * p7, int * p8, int * p9, int * p10, int * p11, int p12)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

int far FUN_73F07(int p1, int p2, int p3, int p4)
{
    int found = -1;
    int i;
    for (i = 0; i < g_BD94 && found == -1; i++) {
        if (g_9CBC[i].f_12 != p4 && g_9CBC[i].f_11 == p3 &&
            g_9CBC[i].f_0F == p1 && g_9CBC[i].f_10 == p2)
            found = i;
    }
    return found;
}

int far FUN_73F83(int p1, int p2, int p3)
{
    int found = -1;
    int i;
    for (i = 0; i < g_BD94 && found == -1; i++) {
        if (g_9CBC[i].f_11 == p3 && g_9CBC[i].f_0F == p1 &&
            g_9CBC[i].f_10 == p2)
            found = i;
    }
    return found;
}

int far FUN_73FE8(int * p1, int p2)
{
    register int result = 1000;
    int i;
    register int unit;
    for (i = 0; i < p2; i++) {
        unit = p1[i];
        if (g_9EC2[unit].f_08 < result)
            result = g_9EC2[unit].f_08;
        if (g_019C[g_9EC2[unit].f_05].f_14 > 0) {
            result = g_9EC2[unit].f_08;
            break;
        }
        if (FUN_51C3C(unit) == 1) {
            result = g_9EC2[unit].f_08;
            break;
        }
    }
    if (result == 1000)
        result = 0;
    g_C08E = result;
    return g_C08E;
}

int far FUN_74096(int p1, int *p2, int *p3)
{
    int a, b, c, result, status, values[9];
    result = 0;
    a = g_9EC2[*p3].f_03;
    b = *p2;
    status = FUN_740F9(p1, &b, p3, &c, values);
    if (status == 1) {
        g_C5DC = 1;
        result = 1;
    }
    return result;
}

int far FUN_740F9(int p1, int *p2, int *p3, int *p4, int *p5)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_7433F(void)
{
    register int i, count;
    int current;
    count = 0;
    for (i = 0; i < 5; i++)
        if (g_C6E0[0xB4 + i])
            count++;
    FUN_06637(g_C7FC, "A ");
    current = 0;
    for (i = 0; i < 5; i++) {
        if (g_C6E0[0xB4 + i]) {
            FUN_62B5C(&current, count, g_C7FC);
            FUN_065FE(g_C7FC, g_1EE4[9 + i]);
        }
    }
    FUN_065FE(g_C7FC, " prevents your troops from entering the city.");
    FUN_CF636(g_C7FC);
}

void far FUN_743C3(int p1, int p2, int p3, int p4)
{
    char text[8], number[8];
    register int value = p3, whole;
    if (value >= 0)
        whole = value / 2;
    else
        whole = 0;
    FUN_06637(text, "");
    if (whole > 0) {
        FUN_05CD0(whole, number, 10);
        FUN_065FE(text, number);
    }
    if (value % 2)
        FUN_065FE(text, ".5");
    switch (p4) {
    case 0: FUN_0CC63(p1, p2, text); break;
    case 1: FUN_0C9DC(p1, p2, text); break;
    }
}

