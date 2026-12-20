/* FUN_73F07 finds the first record matching three fields and excluding a fourth value.
   FUN_73F83 finds the first record matching three fields.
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
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_74096(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_740F9(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_7433F(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_743C3(int p1, int p2, int p3, int p4)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

