/*
   FUN_EDF90: sets f_0B of every unit at g_9108[n]'s x, y, plane to 10 (type flag 0x20) or 1, then sets g_9108[n].f_04 to -1.
   FUN_EE083: sets f_0B of every unit at g_9108[n]'s x, y, plane to 8, then sets g_9108[n].f_04 to -1.
   FUN_EE329: sets f_0B of every unit at g_9108[n]'s x, y, plane to 1.
   FUN_EF794: returns the nearest distance to a unit with f_03 zero on the given plane, capped at 100.
   FUN_EFACC: finds an adjacent valid unoccupied location on the given plane, wrapping x.
   FUN_EFF3A: returns whether any g_9106 record has f_03 equal to the argument.
   FUN_EFF69: finds a matching g_9CBC record and checks it with FUN_F0046, returning the selected index on success.
   FUN_F0046: returns 1 if some g_9CCC record on g_9CBC[b]'s plane, not owned by a, on the same terrain, is free of g_9CC0 and g_9106 records and of a's units with type flag 0x400 on that terrain.
   FUN_F04BA: counts units at the x, y and plane of a g_9108 record.
   FUN_F055F: counts units on the given plane within one tile of the given x and y.
   FUN_F086F: selects up to nine random records matching a type within a budget, returning their indices and count.
   FUN_F2632: clears f_0B for units belonging to the given nonzero owner whose type has f_16 zero.
 */
#include "MOM.H"
void far FUN_EDF90(int n)
{
    int i;
    int x, y, p;

    x = g_9108[n].f_00;
    y = g_9108[n].f_01;
    p = g_9108[n].f_02;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_00 == x && g_9EC2[i].f_01 == y && g_9EC2[i].f_02 == p) {
            if (g_019C[g_9EC2[i].f_05].f_1E & 0x20) {
                g_9EC2[i].f_0B = 10;
            } else {
                g_9EC2[i].f_0B = 1;
            }
        }
    }
    g_9108[n].f_04 = -1;
}

void far FUN_EE083(int n)
{
    int i;
    int x, y, p;

    x = g_9108[n].f_00;
    y = g_9108[n].f_01;
    p = g_9108[n].f_02;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_00 == x && g_9EC2[i].f_01 == y && g_9EC2[i].f_02 == p) {
            g_9EC2[i].f_0B = 8;
        }
    }
    g_9108[n].f_04 = -1;
}

void far FUN_EE13E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_EE236(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EE329(int n)
{
    int i;
    int x, y, p;

    x = g_9108[n].f_00;
    y = g_9108[n].f_01;
    p = g_9108[n].f_02;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_00 == x && g_9EC2[i].f_01 == y && g_9EC2[i].f_02 == p) {
            g_9EC2[i].f_0B = 1;
        }
    }
}

void far FUN_EE3D2(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_EE4C8(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EE6C5(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_EE7ED(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EE92F(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EEAD2(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_EEC69(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_EEE4F(void)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EEF72(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0);
}

void far FUN_EF07A(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EF1F6(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EF413(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EF55F(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EF68C(void)
{
    __emit__(PAD256);
    __emit__(0, 0, 0);
}

int far FUN_EF794(int x, int y, int p)
{
    int best, distance, dy;
    register int i, dx;
    best = 100;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 == 0 && g_9EC2[i].f_02 == p) {
            dx = x - g_9EC2[i].f_00;
            if (dx < 0) dx = -dx;
            dy = y - g_9EC2[i].f_01;
            if (dy < 0) dy = -dy;
            if (dx < dy) distance = dy;
            else distance = dx;
            if (distance < best) best = distance;
        }
    }
    return best;
}

void far FUN_EF84A(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EF9B6(void)
{
    __emit__(PAD256);
    __emit__(PAD16, 0);
}

int far FUN_EFACC(int x, int y, int p, int *outx, int *outy)
{
    int i;
    register int xx, yy;
    for (yy = y - 1; yy < y + 2; yy++) {
        if (yy > 0 && yy < 40) {
            for (i = x - 1; i < x + 2; i++) {
                xx = i;
                if (xx < 0) xx += 60;
                if (xx >= 60) xx -= 60;
                if (FUN_EDD57(xx, yy, p) == 1 && g_9C94[p][yy * 60 + xx] == 0) {
                    *outx = xx;
                    *outy = yy;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void far FUN_EFB62(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_EFDBD(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_EFF3A(int value)
{
    int i;
    for (i = 0; i < g_910A; i++) {
        if (g_9106[i].f_03 == value)
            return 1;
    }
    return 0;
}

int far FUN_EFF69(int value, int *result)
{
    int found, i;
    found = value;
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_0F == g_9ECA[value].f_2E &&
            g_9CBC[i].f_10 == g_9ECA[value].f_30 &&
            g_9CBC[i].f_11 == g_9ECA[value].f_32)
            found = i;
    }
    if (FUN_F0046(value, found) == 1) {
success:
        *result = found;
        return 1;
    }
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == value && FUN_F0046(value, i) == 1)
            goto success;
    }
    return 0;
}

int far FUN_F0046(int a, int b)
{
    int unused;
    int found;
    int j;
    int plane;
    int terrain;
    int k;
    int m;
    int i;

    plane = g_9CBC[b].f_11;
    terrain = g_9CD0[plane][g_9CBC[b].f_10][g_9CBC[b].f_0F];
    unused = 0;
    for (i = 0; i < 30; i++) {
        if (g_9CCC[i].f_02 != plane) continue;
        if (g_9CCC[i].f_03 == a) continue;
        if (g_9CD0[plane][g_9CCC[i].f_01][g_9CCC[i].f_00] != terrain) continue;
        found = 0;
        for (k = 0; k < 102; k++) {
            if (g_9CC0[k].f_00 == g_9CCC[i].f_00 &&
                g_9CC0[k].f_01 == g_9CCC[i].f_01 &&
                g_9CC0[k].f_02 == g_9CCC[i].f_02 &&
                g_9CC0[k].f_03 == 1)
                found = 1;
        }
        for (j = 0; j < g_910A && found == 0; j++) {
            if (g_9106[j].f_00 == g_9CCC[i].f_00 &&
                g_9106[j].f_01 == g_9CCC[i].f_01 &&
                g_9106[j].f_02 == g_9CCC[i].f_02)
                found = 1;
        }
        if (found != 0) continue;
        for (m = 0; m < g_BD92; m++) {
            if (g_9EC2[m].f_03 == a && g_9EC2[m].f_02 == plane &&
                (g_019C[g_9EC2[m].f_05].f_1E & 0x400) &&
                g_9CD0[plane][g_9EC2[m].f_01][g_9EC2[m].f_00] == terrain)
                found = 1;
        }
        if (found == 0) return 1;
    }
    return 0;
}

void far FUN_F034B(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_F04BA(register int n)
{
    int x, y, p, count;
    register int i;
    x = g_9108[n].f_00;
    y = g_9108[n].f_01;
    p = g_9108[n].f_02;
    count = 0;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_02 == p && g_9EC2[i].f_00 == x && g_9EC2[i].f_01 == y)
            count++;
    }
    return count;
}

int far FUN_F055F(int x, int y, int p)
{
    int count;
    register int dx, dy, i;
    count = 0;
    for (i = 0; i < g_BD92; i++) {
        for (dx = -1; dx < 2; dx++) {
            for (dy = -1; dy < 2; dy++) {
                if (g_9EC2[i].f_02 == p && g_9EC2[i].f_00 + dx == x &&
                    g_9EC2[i].f_01 + dy == y)
                    count++;
            }
        }
    }
    return count;
}

int far FUN_F05E0(int p1, int p2, int p3, int * p4, int * p5)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_F086F(int p1, int p2, int * p3)
{
    int i, n;
    register int budget, count;
    budget = p1;
    if (budget < 0) budget = 0;
    count = 0;
    for (i = 0; budget >= 25 && i < 2000; i++) {
        n = FUN_0FFA8(47) + 150;
        if (g_019C[n].f_0D == p2 && g_019C[n].f_0A <= budget &&
            g_019C[n].f_14 == 0 && count < 9) {
            budget -= g_019C[n].f_0A;
            p3[count++] = n;
        }
    }
    return count;
}

void far FUN_F0909(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_F0AB2(void)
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
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_F1A3B(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_F1EA4(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_F2632(register int p1)
{
    register int i;
    if (p1 == 0)
        return 0;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 == p1 && g_019C[g_9EC2[i].f_05].f_16 == 0)
            g_9EC2[i].f_0B = 0;
    }
}

