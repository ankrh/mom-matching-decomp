/* FUN_485E0 returns zero.
   FUN_485E9 selects units at a position, centers the map on the lead unit, and updates the selection.
   FUN_486FD sorts the unit list by combat strength and chooses its first selected unit.
   FUN_48876 builds the unit list for a player and position, selecting units that can act.
   FUN_489B8 centers or adjusts the viewport around a position and redraws the map.
   FUN_48ACF adjusts a viewport to keep a position inside it and updates its pixel offsets.
   FUN_48B72 returns zero for any argument.
   FUN_48B83 sets the order f_0B (with f_07, f_08, f_09/f_0A, f_1C) of the selected g_999E units by action p5 (0 clear, 1/2 and 5 orders, 3 move to p6, p7, 4 and 8 special), then redraws the map at *p2, *p3, *p4.
   FUN_49009 moves the selected ready g_999E units from g_999E's city to the city at p1, p2, p3 when both share f_11, f_12 and have f_52 set and the target has room (at most 9), spending 2 of each unit's f_08, then updates the map; returns 1 if it moved them.
   FUN_49323 resets input, prepares a battle unit and displays its information screen.
 */
#include "MOM.H"
int far FUN_485E0(void)
{
    return 0;
}

int far FUN_485E9(int p1, int * p2, int * p3, int p4, int p5, int p6)
{
    int unit;
    int count;
    int list[9];
    register int i;
    register int chosen;
    g_9446 = 1;
    FUN_48876(p1, p4, p5, p6);
    if (g_999C == 0) return 0;
    FUN_486FD();
    g_C068 = 0;
    chosen = -1;
    if (p1 == g_BD8C) {
        for (i = 0; i < g_999C; i++) {
            unit = ((struct s_999E *)&g_999E)[i].f_00;
            if (g_9EC2[unit].f_0B == 3) chosen = unit;
            else { chosen = -1; break; }
        }
    }
    if (chosen != -1) FUN_4AC99(chosen);
    unit = g_BD8E;
    p5 = g_9EC2[g_BD8E].f_00;
    p6 = g_9EC2[g_BD8E].f_01;
    FUN_489B8(p2, p3, p5, p6, p4);
    FUN_473EA();
    FUN_47441(&count, list);
    FUN_48B72(count, list);
    FUN_45805(count, list, p4);
    if (g_999C < 1) g_C068 = 0;
}

void far FUN_486FD(void)
{
    int unit2;
    int pass;
    int score1;
    int score2;
    register int i;
    register int unit1;

    for (pass = 0; pass < g_999C; pass++) {
        for (i = 0; i < g_999C - 1; i++) {
            unit1 = ((struct s_999E *)&g_999E)[i].f_00;
            unit2 = ((struct s_999E *)&g_999E)[i + 1].f_00;
            score1 = g_019C[g_9EC2[unit1].f_05].f_02 + g_019C[g_9EC2[unit1].f_05].f_03;
            score2 = g_019C[g_9EC2[unit2].f_05].f_02 + g_019C[g_9EC2[unit2].f_05].f_03;
            if (g_019C[g_9EC2[unit1].f_05].f_14 > 0) score1 = 50;
            if (g_019C[g_9EC2[unit2].f_05].f_14 > 0) score2 = 50;
            if (score1 < score2)
                FUN_10303((char *)&((struct s_999E *)&g_999E)[i], (char *)&((struct s_999E *)&g_999E)[i + 1], 4);
        }
    }
    g_BD8E = g_999E;
    for (i = 0; i < g_999C; i++) {
        if (((struct s_999E *)&g_999E)[i].f_02 == 1) {
            g_BD8E = ((struct s_999E *)&g_999E)[i].f_00;
            break;
        }
    }
}

void far FUN_48876(int p1, int p2, int p3, int p4)
{
    register int i;
    register int count;
    register int unit;
    count = 0;
    for (i = 0; i < 9; i++)
        ((struct s_999E *)&g_999E)[i].f_02 = 0;
    for (i = 0; i < g_BD92; i++) {
        unit = i;
        if (g_9EC2[unit].f_03 == p1 && g_9EC2[unit].f_00 == p3
            && g_9EC2[unit].f_01 == p4 && g_9EC2[unit].f_03 != -1
            && (g_9EC2[unit].f_02 == p2 || g_9EC2[unit].f_14 == 1)) {
            ((struct s_999E *)&g_999E)[count].f_00 = unit;
            if (g_9EC2[unit].f_08 > 0 && g_9EC2[unit].f_07 == 0) {
                ((struct s_999E *)&g_999E)[count].f_02 = 1;
                if (g_9EC2[unit].f_0B == 5)
                    g_9EC2[unit].f_0B = 0;
            }
            if (g_9EC2[unit].f_0B == 8)
                ((struct s_999E *)&g_999E)[count].f_02 = 0;
            count++;
        }
    }
    g_999C = count;
}

void far FUN_489B8(int * a, int * b, int p3, int p4, int p5)
{
    int x;
    int y;
    int found;
    register int *p1;
    register int *p2;
    p1 = a;
    p2 = b;
    y = p4;
    found = 0;
    if (*p2 <= y && *p2 + 10 > y) {
        x = p3;
        if (*p1 <= x && *p1 + 12 > x) {
            x -= *p1;
            found = 1;
        } else {
            x += 60;
            if (*p1 <= x && *p1 + 12 > x) {
                x -= *p1;
                found = 1;
            }
        }
    }
    if (!found) {
        x = p3 - 6;
        if (x > 0) *p1 = x;
        else *p1 = (x + 60) % 60;
        y = p4 - 5;
        if (y > 0) *p2 = y;
        else *p2 = 0;
        if (*p2 + 10 >= 40) *p2 = 30;
        g_974C = *p1;
        g_974A = *p2;
        g_9748 = g_974C * 20;
        g_9746 = g_974A * 18;
    } else {
        FUN_48ACF(p1, p2, p3, p4, 12, 10);
    }
    FUN_4E310();
    FUN_4E3F2();
    FUN_4DCE7(*p1, *p2, p5);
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
    int city2;
    int result;
    int city1;
    int v8;
    int va;
    int cnt;
    int count;
    int buf[9];
    register int unit;
    register int i;

    if (g_999C < 1)
        return 0;
    city1 = FUN_4A496(p1, p2, p3);
    if (city1 == -1)
        return 0;
    FUN_453FB(p1, p2, p3, g_BD8C, &cnt, buf);
    if (cnt >= 9)
        return 0;
    count = 0;
    result = 0;
    unit = g_999E;
    city2 = FUN_4A496(g_9EC2[unit].f_00, g_9EC2[unit].f_01, g_9EC2[unit].f_02);
    if (city2 != -1 && g_9CBC[city2].f_11 == g_9CBC[city1].f_11
        && g_9CBC[city2].f_12 == g_9CBC[city1].f_12
        && g_9CBC[city2].f_43[0x52 - 0x43] == 1
        && g_9CBC[city1].f_43[0x52 - 0x43] == 1) {
        for (i = 0; i < g_999C; i++) {
            unit = ((struct s_999E *)&g_999E)[i].f_00;
            if (g_9EC2[unit].f_07 == 0 && ((struct s_999E *)&g_999E)[i].f_02 == 1
                && g_9EC2[unit].f_08 > 0)
                count++;
        }
        if (count + cnt <= 9) {
            for (i = 0; i < g_999C; i++) {
                unit = ((struct s_999E *)&g_999E)[i].f_00;
                if (g_9EC2[unit].f_07 == 0 && ((struct s_999E *)&g_999E)[i].f_02 == 1
                    && g_9EC2[unit].f_08 > 0) {
                    g_9EC2[unit].f_00 = g_9CBC[city1].f_0F;
                    g_9EC2[unit].f_01 = g_9CBC[city1].f_10;
                    g_9EC2[unit].f_08 = g_9EC2[unit].f_08 - 2;
                    if (g_9EC2[unit].f_08 < 1)
                        g_9EC2[unit].f_07 = 1;
                }
            }
            v8 = g_9CBC[city2].f_12;
            va = FUN_4614F(v8, p1, p2, p3);
            FUN_7216E(v8, p1, p2, p3, va);
            FUN_45B1F(p1, p2, p3, va);
            g_BD84 = g_9CBC[city1].f_0F;
            g_BD82 = g_9CBC[city1].f_10;
            FUN_46F75(v8, &g_BD8A, &g_BD88, &p3);
            result = 1;
            FUN_6DA79();
        }
    }
    return result;
}

void far FUN_49323(int p1, int p2, int p3, int p4, int p5)
{
    register int unit = p1;
    FUN_181FC(1, &g_00EE[0]);
    FUN_8EAB9(unit, g_9226);
    FUN_520E4(31, 6, p2, p3, p4, p5, 1, unit);
}

