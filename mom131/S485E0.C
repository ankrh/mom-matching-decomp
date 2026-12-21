/* FUN_485E0 returns zero.
   FUN_48ACF adjusts a viewport to keep a position inside it and updates its pixel offsets.
   FUN_48B72 returns zero for any argument.
   FUN_48B83 sets the order f_0B (with f_07, f_08, f_09/f_0A, f_1C) of the selected g_999E units by action p5 (0 clear, 1/2 and 5 orders, 3 move to p6, p7, 4 and 8 special), then redraws the map at *p2, *p3, *p4.
   FUN_49323 resets input, prepares a battle unit and displays its information screen.
 */
#include "MOM.H"
int far FUN_485E0(void)
{
    return 0;
}

void far FUN_485E9(int p1, int * p2, int * p3, int p4, int p5, int p6)
{
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_486FD(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_48876(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_489B8(int * p1, int * p2, int p3, int p4, int p5)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0);
}

int far FUN_48ACF(int * a, int * b, int p3, int p4, int p5, int p6)
{
    register int *p1;
    register int *p2;
    register int changed;
    p1 = a;
    p2 = b;
    changed = 0;
    if (*p1 == p3) {
        --*p1;
        if (*p1 < 0) *p1 = *p1 + 60;
        changed = 1;
    }
    if ((*p1 + p5 - 1) % 60 == p3) {
        *p1 = (*p1 + 1) % 60;
        changed = 1;
    }
    if (*p2 + p6 - 1 == p4 && *p2 + p6 + 1 < 40) {
        *p2 = *p2 + 1;
        changed = 1;
    }
    if (*p2 == p4 && *p2 != 0) {
        *p2 = *p2 - 1;
        changed = 1;
    }
    if (changed == 1) {
        g_974C = *p1;
        g_974A = *p2;
        g_9748 = g_974C * 20;
        g_9746 = g_974A * 18;
    }
    return changed;
}

int far FUN_48B72(int p1)
{
    if (p1 < 1)
        return 0;
    return 0;
}

void far FUN_48B83(int p1, int * p2, int * p3, int * p4, int p5, int p6, int p7)
{
    register int i;
    register int unit;
    int count;
    int type;

    count = 0;
    g_C042 = 1;
    g_C044 = 0;
    switch (p5) {
    case 1:
    case 2:
        for (i = 0; i < g_999C; i++) {
            unit = ((struct s_999E *)&g_999E)[i].f_00;
            if (((struct s_999E *)&g_999E)[i].f_02 != 0 && g_9EC2[unit].f_08 > 0
                && g_9EC2[unit].f_07 == 0) {
                g_9EC2[unit].f_0B = p5;
                g_9EC2[unit].f_07 = 1;
                ((struct s_999E *)&g_999E)[i].f_02 = 0;
                g_9EC2[unit].f_09 = 0;
                g_9EC2[unit].f_0A = 0;
                count++;
            }
        }
        break;
    case 4:
        for (i = 0; i < g_999C; i++) {
            if (((struct s_999E *)&g_999E)[i].f_02 == 1
                && g_9EC2[((struct s_999E *)&g_999E)[i].f_00].f_0B != 3
                && g_9EC2[((struct s_999E *)&g_999E)[i].f_00].f_0B != 8) {
                unit = ((struct s_999E *)&g_999E)[i].f_00;
                ((struct s_999E *)&g_999E)[i].f_02 = 0;
                g_9EC2[unit].f_07 = 1;
                g_9EC2[unit].f_0B = 4;
                g_9EC2[unit].f_1C = -1;
                g_9EC2[unit].f_08 = 0;
                g_9EC2[unit].f_09 = 0;
                g_9EC2[unit].f_0A = 0;
            }
        }
        break;
    case 5:
        for (i = 0; i < g_999C; i++) {
            unit = ((struct s_999E *)&g_999E)[i].f_00;
            if (((struct s_999E *)&g_999E)[i].f_02 != 0 && g_9EC2[unit].f_08 > 0
                && g_9EC2[unit].f_07 == 0) {
                g_9EC2[unit].f_0B = 5;
                ((struct s_999E *)&g_999E)[i].f_02 = 0;
                g_9EC2[unit].f_09 = 0;
                g_9EC2[unit].f_0A = 0;
            }
        }
        break;
    case 0:
        for (i = 0; i < g_999C; i++) {
            unit = ((struct s_999E *)&g_999E)[i].f_00;
            g_9EC2[unit].f_0B = 0;
            g_9EC2[unit].f_1C = -1;
            if (g_9EC2[unit].f_08 > 0) {
                ((struct s_999E *)&g_999E)[i].f_02 = 1;
                g_9EC2[unit].f_07 = 0;
            } else {
                g_9EC2[unit].f_0B = 4;
                g_9EC2[unit].f_07 = 1;
            }
            g_9EC2[unit].f_09 = 0;
            g_9EC2[unit].f_0A = 0;
        }
        break;
    case 3:
        for (i = 0; i < g_999C; i++) {
            unit = ((struct s_999E *)&g_999E)[i].f_00;
            if (g_9EC2[unit].f_0B == 4 || g_9EC2[unit].f_0B == 3 || g_9EC2[unit].f_0B == 0) {
                g_9EC2[unit].f_0B = 3;
                g_9EC2[unit].f_09 = p6;
                g_9EC2[unit].f_0A = p7;
                g_9EC2[unit].f_1C = -1;
            }
        }
        break;
    case 8:
        for (i = 0; i < g_999C; i++) {
            if (((struct s_999E *)&g_999E)[i].f_02 == 1) {
                unit = ((struct s_999E *)&g_999E)[i].f_00;
                type = g_9EC2[unit].f_05;
                if (g_019C[type].f_1E & 0x4000) {
                    ((struct s_999E *)&g_999E)[i].f_02 = 0;
                    g_9EC2[unit].f_07 = 1;
                    g_9EC2[unit].f_0B = 8;
                    g_9EC2[unit].f_08 = 0;
                    g_9EC2[unit].f_09 = 0;
                    g_9EC2[unit].f_0A = 0;
                    g_9EC2[unit].f_1C = -1;
                }
            }
        }
        break;
    }
    FUN_4D9ED();
    FUN_4E310();
    FUN_4E3F2();
    FUN_4DCE7(*p2, *p3, *p4);
}

int far FUN_49009(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0);
}

void far FUN_49323(int p1, int p2, int p3, int p4, int p5)
{
    register int unit = p1;
    FUN_181FC(1, 0xEE);
    FUN_8EAB9(unit, g_9226);
    FUN_520E4(31, 6, p2, p3, p4, p5, 1, unit);
}

