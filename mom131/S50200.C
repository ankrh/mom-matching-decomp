/* FUN_50AB2 resets interface handles and creates controls for the current view.
   FUN_50B84 draws the current view and its interface.
   FUN_50C2C converts map coordinates within a 12 by 10 view to screen coordinates.
   FUN_50CC9 allocates a heap block and two buffers.
   FUN_50CFA builds a spell target selection prompt.
   FUN_50DB3 copies two coordinates and moves boundary values inward.
   FUN_50DE8 resets three values to -1.
   FUN_50DFF sets one value and resets the other two to -1.
   FUN_50E16 sets one value and resets the other two to -1.
   FUN_50E2D sets one value and resets the other two to -1.
   FUN_50E44 sets one value and resets the other two to -1.
   FUN_50E5B converts view offsets to map coordinates and checks the map cell.
 */
#include "MOM.H"
int far FUN_50200(int p1, int * p2, int * p3, int * p4, int * p5, int * p6, char * p7)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_50AB2(void)
{
    g_9740 = -1000;
    g_973E = -1000;
    g_C04C = -1000;
    g_C04A = -1000;
    g_C048 = -1000;
    g_C046 = -1000;
    FUN_446DA();
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_9740 = FUN_1E187(0, 20, 20, 18, 12, 10, &g_9750, &g_974E, -1);
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_973E = FUN_1E187(251, 21, 1, 1, 58, 30, &g_9744, &g_9742, -1);
    g_C174 = FUN_1DB79(263, 181, "", g_9526, "C", -1);
}

void far FUN_50B84(void)
{
    FUN_0B2A7();
    FUN_1278A();
    FUN_D24E0();
    FUN_4D7A0(0, 20, 12, 10, &g_BD8A, &g_BD88, g_BD86, g_974C, g_974A, g_BD8C);
    FUN_13913(0, 0, g_9922);
    FUN_4DB9D(251, 21, 58, 30);
    FUN_4AB9F();
    FUN_447D4();
    FUN_493B0();
    FUN_512D5();
    FUN_50F0A();
    FUN_13D2C(g_9526, 0);
    FUN_13913(263, 181, g_9526);
}

int far FUN_50C2C(int p1, int p2, int * p3, int * p4)
{
    int y, found;
    int x;

    found = 0;
    y = *p4;
    if (y >= p2 && y < p2 + 10) {
        y = y - p2;
        x = *p3;
        if (x >= p1 && x < p1 + 12) {
            x -= p1;
            found = 1;
        } else {
            x += 60;
            if (x >= p1 && x < p1 + 12) {
                x -= p1;
                found = 1;
            }
        }
    }
    if (found == 1) {
        *p3 = x * 20;
        *p4 = y * 18 + 20;
    } else {
        *p3 = 0;
        *p4 = 0;
    }
    return found;
}

void far FUN_50CC9(void)
{
    g_C086 = FUN_07D1E(g_998E, 0x12f);
    g_C16E = FUN_07AD2(0x618);
    g_C148 = FUN_07B09(100);
}

void far FUN_50CFA(int kind, char *spell)
{
    FUN_06637(g_C148, "Select a");
    switch (kind) {
    case 0: FUN_065FE(g_C148, " friendly unit "); break;
    case 1: FUN_065FE(g_C148, " friendly group "); break;
    case 2: FUN_065FE(g_C148, "n enemy unit "); break;
    case 3: FUN_065FE(g_C148, "n enemy group "); break;
    case 4: FUN_065FE(g_C148, " space "); break;
    case 5: FUN_065FE(g_C148, " friendly city "); break;
    case 6: FUN_065FE(g_C148, "n enemy city "); break;
    case 7: FUN_065FE(g_C148, " magic node "); break;
    }
    FUN_065FE(g_C148, "as the target for ");
    FUN_065FE(g_C148, FUN_62B9B((int)spell));
    FUN_065FE(g_C148, " \002");
    FUN_065FE(g_C148, spell);
    FUN_065FE(g_C148, "\001 spell.");
}

void far FUN_50DB3(int *x, int *y, int a, int b)
{
    *x = a;
    *y = b;
    if (*x == 0) ++*x;
    if (*x == 11) --*x;
    if (*y == 0) ++*y;
    if (*y == 9) --*y;
}

void far FUN_50DE8(void)
{
    g_C16A = -1;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50DFF(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50E16(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50E2D(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50E44(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

int far FUN_50E5B(int x, int y)
{
    int result = 0;
    g_C162 = x;
    g_C160 = y;
    if (g_C162 == 0) g_C162++;
    if (g_C162 == 11) g_C162--;
    if (g_C160 == 0) g_C160++;
    if (g_C160 == 9) g_C160--;
    g_C16A = g_BD8A + x;
    if (g_C16A >= 60) g_C16A = g_C16A - 60;
    g_C168 = g_BD88 + y;
    g_C166 = g_BD86;
    if (g_9CB0[g_C166][g_C168][g_C16A] == 0 && g_C13E != 10) {
        g_C16A = -1;
        g_C168 = -1;
        g_C166 = -1;
    } else result = 1;
    return result;
}

void far FUN_50F0A(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_512D5(void)
{
    "Casting";
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

