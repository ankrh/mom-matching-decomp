/* FUN_95BA0: recomputes city's g_9CBC f_64, f_5D, f_60, f_61, f_63 and f_62, then for an owner
   other than 0 or 5 scales each by its g_1FF2[g_BD96] percent.
   FUN_95E3B: totals each player's f_26 income from the g_9CCC sites (halved or doubled by the
   g_9998 conditions and owner bonuses), scales it by g_1FF2[g_BD96] percent, adds g_9CBC
   f_62 and f_28, clamping at 0.
   FUN_961F3: battle unit idx's g_019C f_0C (gated by f_1E, g_9232 flags, f_17), scaled by g_BD96.
   FUN_9632E: player's FUN_961F3 total over its g_BD92 battle units less FUN_9744E's bonus, at least 0.
   FUN_96380: counts owner's g_BD92 battle units of type > 0x22 without g_019C f_1E bit 0 or f_17 0x20.
   FUN_963F8: the same count for every owner up to g_BD9C at once, into counts[0..5] (zeroed first).
   FUN_96496: player's net food, mana and gold: FUN_971E3's gold less FUN_966A2, city f_60-f_61
   (+10 per g_9232 f_02 0x20000000 hero, + half the mana) less FUN_9632E, f_64-f_14 less
   FUN_96380, the costs scaled by g_1FF2[g_BD96][3]% if player != 0; 0, 0, -200 for g_912A - 1.
   FUN_966A2: player's total of FUN_96718 over its battle units, FUN_9687A over the cities and
   FUN_968CA, halved if g_9EF8 f_3E > 0.
   FUN_96718: battle unit idx's g_019C f_0C if f_1E bit 0 (x1.5 if f_17 0x20, again if type 0x22),
   cut to 3/4 (rounded up) if its owner's g_9ECA f_73 > 0, plus g_1F18[n] for each f_18 bit n.
   FUN_9687A: sums g_1F58[i] over the first 26 g_9CBC[city] f_43 entries that equal value + 1.
   FUN_968CA: sums g_1F8C[i] over the first 24 g_9EF8[player] f_454 entries that are nonzero.
   FUN_96906: 1 if battle units a and b have the same g_9EC2 f_00, f_01 and f_02, else 0.
   FUN_96984: removes battle unit idx (f_03, f_02 = -1) after setting f_0C to FUN_97822's level and
   f_07; a hero (f_06 > -1) frees its g_9ECA f_78 slot and items (FUN_7DB64 if mode 1 or type
   0x22), stores its level in g_9232 f_00 (-(level + 1), or -20 if mode 2, otherwise) and, for
   owner 0, its f_0E into g_9EC6 and saves the slot with FUN_08211.
   FUN_96E07: insertion-sorts the n signed bytes of arr into descending order.
   FUN_96E87: lists the g_BD92 battle units at x, y, plane with f_03 != -1 into list, their count
   into *count.
   FUN_96F0A: sums f_1F[j] * g_938C[j].f_28 over the 36 f_1F entries >= 1 of player's g_9CBC cities.
   FUN_96F84: splits player's g_9ECA f_26 into f_2B and f_2C percent shares (rounded) and the rest,
   plus the player's cities' f_63 and bonuses for heroes whose g_9232 f_02 has bit 0x200000 or 0x400000.
   FUN_971E3: player's FUN_96F84 shares clamped at 0, the second raised by FUN_972A8's percent for
   the type at g_9ECA f_262; all 0 if the player's f_52 is 0xd6.
   FUN_972A8: player's percent bonus for g_912C[type] (f_3D, f_45 if f_15 is 0, then by f_17 the
   g_9EF8 flag f_38/f_39/f_3A/f_44 and 10 per point of f_30/f_2C/f_2E/f_32/f_34 above 7).
   FUN_9744E: player's hero bonuses ((f_0C + 1) * 3 for g_9232 f_02 bit 8, * 9 / 2 for bit 0x10),
   plus 10 if g_9ECA f_494 > 0, plus f_24.
   FUN_97575: player's first of 6 g_9ECA f_78 hero slots whose unit is -1 (empty), else -1.
   FUN_975AB: sums FUN_02CC8(g_938C[j].f_20) over the 36 f_1F entries of city that are 0 or 1
   where that f_20 is negative.
   Level of battle unit idx: the highest experience threshold in g_1D74 its f_0E reaches (0..3,
   or 0..8 if f_06 >= 0), capping f_0E there, with owner bonuses; at most 8.
   FUN_97822: the same level of battle unit idx and f_0E cap, without the owner bonuses.
   FUN_97921: runs FUN_77F8D on battle unit idx; if that took an owner-0 unit's f_03 to -1, appends
   its f_05 with 3 to g_9B96 (up to 20 entries, counted in g_9B94).
   FUN_979A2: if more than 9 battle units share idx's tile, removes the one with the lowest
   FUN_961F3 + FUN_96718 + f_0C (FUN_96984 mode 1 if owner 5, else FUN_97921). */
#include "MOM.H"

void far FUN_95BA0(int city)
{
    int level;

    FUN_0AD61();
    g_9CBC[city].f_43[0x64 - 0x43] = FUN_C0162(city);
    g_9CBC[city].f_43[0x5D - 0x43] = FUN_C039E(city);
    g_9CBC[city].f_43[0x60 - 0x43] = FUN_C066D(city);
    g_9CBC[city].f_43[0x61 - 0x43] = FUN_975AB(city);
    g_9CBC[city].f_43[0x63 - 0x43] = FUN_C0985(city);
    g_9CBC[city].f_43[0x62 - 0x43] = FUN_C0A7B(city);
    if (g_9CBC[city].f_12 != 0 && g_9CBC[city].f_12 != 5) {
        level = g_BD96;
        g_9CBC[city].f_43[0x64 - 0x43] = (long)g_9CBC[city].f_43[0x64 - 0x43] * g_1FF2[level][2] / 100;
        g_9CBC[city].f_43[0x5D - 0x43] = (long)g_9CBC[city].f_43[0x5D - 0x43] * g_1FF2[level][-2] / 100;
        g_9CBC[city].f_43[0x62 - 0x43] = (long)g_9CBC[city].f_43[0x62 - 0x43] * g_1FF2[level][0] / 100;
        g_9CBC[city].f_43[0x60 - 0x43] = (long)g_9CBC[city].f_43[0x60 - 0x43] * g_1FF2[level][-1] / 100;
        g_9CBC[city].f_43[0x63 - 0x43] = (long)g_9CBC[city].f_43[0x63 - 0x43] * g_1FF2[level][1] / 100;
        g_9CBC[city].f_43[0x61 - 0x43] = (long)g_9CBC[city].f_43[0x61 - 0x43] * g_1FF2[level][3] / 100;
    }
}
void far FUN_95E3B(void)
{
    int owner;
    int counts[6];
    int i;
    int amount;

    for (i = 0; i < g_BD9C; i++) {
        g_9ECA[i].f_26 = 0;
        counts[i] = 0;
    }
    if (g_9998->f_60 == 2)
        return;
    for (i = 0; i < 30; i++) {
        if (g_9CCC[i].f_03 > -1) {
            owner = g_9CCC[i].f_03;
            if ((g_9CCC[i].f_2E & 1) > 0) {
                g_9ECA[owner].f_26 -= 5;
            } else {
                amount = g_9CCC[i].f_04 * (g_BD98 + 1) / 2;
                if (g_9998->f_54 == 2) {
                    if (g_9CCC[i].f_2D == 0)
                        amount /= 2;
                    if (g_9CCC[i].f_2D == 1)
                        amount /= 2;
                    if (g_9CCC[i].f_2D == 2)
                        amount *= 2;
                }
                if (g_9998->f_5C == 2) {
                    if (g_9CCC[i].f_2D == 0)
                        amount *= 2;
                    if (g_9CCC[i].f_2D == 1)
                        amount /= 2;
                    if (g_9CCC[i].f_2D == 2)
                        amount /= 2;
                }
                if (g_9998->f_58 == 2) {
                    if (g_9CCC[i].f_2D == 0)
                        amount /= 2;
                    if (g_9CCC[i].f_2D == 1)
                        amount *= 2;
                    if (g_9CCC[i].f_2D == 2)
                        amount /= 2;
                }
                if (g_9CCC[i].f_2D == 0 && g_9ECA[owner].f_68 > 0)
                    amount *= 2;
                if (g_9CCC[i].f_2D == 2 && g_9ECA[owner].f_66 > 0)
                    amount *= 2;
                if (g_9CCC[i].f_2D == 1 && g_9ECA[owner].f_67 > 0)
                    amount *= 2;
                if (g_9ECA[owner].f_70 > 0)
                    amount *= 2;
                g_9ECA[owner].f_26 += amount;
            }
        }
    }
    for (i = 1; i < g_BD9C; i++)
        g_9ECA[i].f_26 = (long)g_9ECA[i].f_26 * g_1FF2[g_BD96][0] / 100;
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 > -1 && g_9CBC[i].f_12 != 5)
            g_9ECA[g_9CBC[i].f_12].f_26 += g_9CBC[i].f_43[0x62 - 0x43];
    }
    for (i = 0; i < g_BD9C; i++) {
        if (g_9ECA[i].f_52 == 0xd6) {
            g_9ECA[i].f_26 = 0;
        } else {
            g_9ECA[i].f_26 += g_9ECA[i].f_28;
            if (g_9ECA[i].f_26 < 0)
                g_9ECA[i].f_26 = 0;
        }
    }
}
int far FUN_961F3(int idx)
{
    int owner;
    int value;

    owner = g_9EC2[idx].f_03;
    value = 0;
    if (!(g_019C[g_9EC2[idx].f_05].f_1E & 1)) {
        if (g_9EC2[idx].f_05 > 0x22) {
            value += g_019C[g_9EC2[idx].f_05].f_0C;
        } else if (!(g_9232[owner][g_9EC2[idx].f_05].f_02 & 0x20000000L) && g_9EC2[idx].f_05 != 0x22) {
            value += g_019C[g_9EC2[idx].f_05].f_0C;
        }
    }
    if (g_9EC2[idx].f_17 & 0x20)
        value = 0;
    if (g_9EC2[idx].f_03 != 0) {
        if (g_BD96 == 4)
            value /= 2;
        if (g_BD96 == 3)
            value = value * 3 / 4;
    }
    return value;
}
int far FUN_9632E(int player)
{
    int bonus;
    int i;
    int total;

    total = 0;
    bonus = FUN_9744E(player);
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 == player)
            total += FUN_961F3(i);
    }
    total -= bonus;
    if (total < 0)
        total = 0;
    return total;
}
int far FUN_96380(int owner)
{
    int i;
    int count;

    count = 0;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 == owner && !(g_019C[g_9EC2[i].f_05].f_1E & 1) &&
            g_9EC2[i].f_05 > 0x22 && (g_9EC2[i].f_17 & 0x20) == 0)
            count++;
    }
    return count;
}
void far FUN_963F8(int *counts)
{
    int i;

    for (i = 0; i < 6; i++)
        counts[i] = 0;
    for (i = 0; i < g_BD92; i++) {
        if (!(g_019C[g_9EC2[i].f_05].f_1E & 1) && g_9EC2[i].f_05 > 0x22 &&
            g_9EC2[i].f_03 <= g_BD9C && (g_9EC2[i].f_17 & 0x20) == 0)
            counts[g_9EC2[i].f_03]++;
    }
}
void far FUN_96496(int player, int *food, int *mana, int *gold)
{
    int units;
    int count;
    int upkeep;
    int food_total;
    int mana_total;
    int gold_total;
    int i;

    FUN_971E3(&gold_total, &mana_total, &food_total, player);
    units = 0;
    food_total = 0;
    count = 0;
    mana_total = 0;
    upkeep = 0;
    if (g_912A - 1 == player) {
        *mana = 0;
        *food = 0;
        *gold = -200;
        return;
    }
    upkeep = FUN_966A2(player);
    units = FUN_9632E(player);
    count = FUN_96380(player);
    if (player != 0) {
        upkeep = g_1FF2[g_BD96][3] * upkeep / 100;
        units = g_1FF2[g_BD96][3] * units / 100;
        count = g_1FF2[g_BD96][3] * count / 100;
    }
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == player) {
            food_total += g_9CBC[i].f_43[0x60 - 0x43] - g_9CBC[i].f_43[0x61 - 0x43];
            if (g_9CBC[i].f_14 < g_9CBC[i].f_43[0x64 - 0x43])
                mana_total += g_9CBC[i].f_43[0x64 - 0x43] - g_9CBC[i].f_14;
        }
    }
    for (i = 0; i < 6; i++) {
        if (((int *)g_9ECA[player].f_78[i])[-1] > -1) {
            if (g_9232[player][g_9EC2[((int *)g_9ECA[player].f_78[i])[-1]].f_05].f_02 & 0x20000000L)
                food_total += 10;
        }
    }
    *mana = mana_total - count;
    food_total += *mana / 2;
    *food = food_total - units;
    *gold = gold_total - upkeep;
}
int far FUN_966A2(int player)
{
    int i;
    int total;

    total = 0;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 == player)
            total += FUN_96718(i);
    }
    for (i = 0; i < g_BD94; i++)
        total += FUN_9687A(i, player);
    total += FUN_968CA(player);
    if (g_9EF8[player].f_3E > 0)
        total /= 2;
    return total;
}
int far FUN_96718(int idx)
{
    int i;
    long flags;
    int bit;
    int value;

    value = 0;
    flags = g_9EC2[idx].f_18;
    if (g_019C[g_9EC2[idx].f_05].f_1E & 1) {
        if (g_9EC2[idx].f_17 & 0x20)
            value += g_019C[g_9EC2[idx].f_05].f_0C * 3 / 2;
        else
            value += g_019C[g_9EC2[idx].f_05].f_0C;
    }
    if (g_9EC2[idx].f_05 == 0x22)
        value += g_019C[g_9EC2[idx].f_05].f_0C;
    if (g_9EC2[idx].f_03 < g_BD9C && g_9ECA[g_9EC2[idx].f_03].f_73 > 0)
        value = (value * 3 + 3) / 4;
    for (i = 0; i < 32; i++) {
        bit = (int)flags & 1;
        if (bit == 1)
            value += g_1F18[i];
        flags >>= 1;
    }
    return value;
}
int far FUN_9687A(int city, int value)
{
    int total;
    unsigned char far *p;
    int i;

    total = 0;
    p = g_9CBC[city].f_43;
    for (i = 0; i < 26; i++) {
        if ((signed char)p[i] == value + 1)
            total += g_1F58[i];
    }
    return total;
}
int far FUN_968CA(int player)
{
    int total;
    unsigned char *p;
    int i;

    total = 0;
    p = g_9EF8[player].f_454;
    for (i = 0; i < 24; i++) {
        if (p[i] > 0)
            total += g_1F8C[i];
    }
    return total;
}
int far FUN_96906(int a, int b)
{
    if (g_9EC2[a].f_00 == g_9EC2[b].f_00 && g_9EC2[a].f_01 == g_9EC2[b].f_01 &&
        g_9EC2[a].f_02 == g_9EC2[b].f_02)
        return 1;
    else
        return 0;
}
void far FUN_96984(int idx, int mode)
{
    int owner;
    int i;

    owner = g_9EC2[idx].f_03;
    g_9EC2[idx].f_0C = FUN_97822(idx);
    if (mode == 1 || g_9EC2[idx].f_05 == 0x22) {
        g_9EC2[idx].f_07 = 1;
        if (g_9EC2[idx].f_06 > -1) {
            for (i = 0; i < 3; i++) {
                if (((int *)&g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06][0x0E])[i] > -1)
                    FUN_7DB64(((int *)&g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06][0x0E])[i]);
                ((int *)&g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06][0x0E])[i] = -1;
            }
            ((int *)g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06])[-1] = -1;
            g_9232[g_9EC2[idx].f_03][g_9EC2[idx].f_05].f_00 = g_9EC2[idx].f_0C;
            if (g_9EC2[idx].f_03 == 0) {
                g_9EC6[g_9EC2[idx].f_05].f_0E = g_9EC2[idx].f_0E;
                ((void (far *)(struct s_9EC6 far *, char *, int))FUN_08211)(g_9EC6 + g_9EC2[idx].f_05,
                    g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06], 0);
            }
        }
    } else {
        g_9EC2[idx].f_07 = 1;
        if (g_9EC2[idx].f_06 > -1) {
            for (i = 0; i < 3; i++)
                ((int *)&g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06][0x0E])[i] = -1;
            ((int *)g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06])[-1] = -1;
            if (mode != 2) {
                if (g_9EC2[idx].f_03 == 0) {
                    g_9EC6[g_9EC2[idx].f_05].f_0E = g_9EC2[idx].f_0E;
                    ((void (far *)(struct s_9EC6 far *, char *, int))FUN_08211)(g_9EC6 + g_9EC2[idx].f_05,
                        g_9ECA[g_9EC2[idx].f_03].f_78[g_9EC2[idx].f_06], 0);
                }
                g_9232[g_9EC2[idx].f_03][g_9EC2[idx].f_05].f_00 = -(g_9EC2[idx].f_0C + 1);
            } else {
                g_9232[g_9EC2[idx].f_03][g_9EC2[idx].f_05].f_00 = -20;
            }
        }
    }
    g_9EC2[idx].f_03 = -1;
    g_9EC2[idx].f_02 = -1;
}
void far FUN_96E07(signed char *arr, int n)
{
    signed char key;
    int i;
    signed char cur;
    signed char key2;
    signed char j;

    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        cur = arr[j];
        key2 = key;
        while (j > -1 && cur < key2) {
            arr[j + 1] = arr[j];
            j--;
            if (j > -1)
                cur = arr[j];
        }
        arr[j + 1] = key;
    }
}
void far FUN_96E87(int x, int y, int plane, int *count, int *list)
{
    int i;
    int n;

    n = 0;
    *count = 0;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_00 == x && g_9EC2[i].f_01 == y && g_9EC2[i].f_03 != -1 &&
            g_9EC2[i].f_02 == plane) {
            list[n] = i;
            n = n + 1;
        }
    }
    *count = n;
}
int far FUN_96F0A(int player)
{
    int total;
    int i;
    int j;

    total = 0;
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == player) {
            for (j = 0; j < 36; j++) {
                if (g_9CBC[i].f_1F[j] >= 1)
                    total += g_9CBC[i].f_1F[j] * g_938C[j].f_28;
            }
        }
    }
    return total;
}
void far FUN_96F84(int *first, int *second, int *rest, int player)
{
    int total;
    int a;
    int b;
    int c;
    int sum;
    int i;

    total = g_9ECA[player].f_26;
    a = ((long)g_9ECA[player].f_2B * total + 50) / 100;
    b = ((long)g_9ECA[player].f_2C * total + 50) / 100;
    c = total - a - b;
    if (g_9ECA[player].f_2A == 0 && c > 0) {
        if (g_9ECA[player].f_2C != 0)
            b += c;
        else
            a += c;
        c = 0;
    }
    if (g_9ECA[player].f_6F > 0)
        a += a / 4;
    sum = 0;
    for (i = 0; i < g_BD94; i++) {
        if (g_9CBC[i].f_12 == player)
            sum += g_9CBC[i].f_43[0x63 - 0x43];
    }
    c += sum;
    for (i = 0; i < 6; i++) {
        if (((int *)g_9ECA[player].f_78[i])[-1] > -1) {
            if (g_9232[player][g_9EC2[((int *)g_9ECA[player].f_78[i])[-1]].f_05].f_02 & 0x200000L)
                c += (g_9EC2[((int *)g_9ECA[player].f_78[i])[-1]].f_0C + 1) * 3;
            if (g_9232[player][g_9EC2[((int *)g_9ECA[player].f_78[i])[-1]].f_05].f_02 & 0x400000L)
                c += (g_9EC2[((int *)g_9ECA[player].f_78[i])[-1]].f_0C + 1) * 9 / 2;
        }
    }
    *first = a;
    *second = b;
    *rest = c;
}
void far FUN_971E3(int *first, int *second, int *rest, int player)
{
    int bonus;
    int a;
    int b;
    int c;

    if (g_9ECA[player].f_52 != 0xd6) {
        FUN_96F84(&a, &c, &b, player);
        bonus = FUN_972A8(player, *(int *)&g_9ECA[player].f_78[17][14]);
        if (b < 0)
            b = 0;
        if (a < 0)
            a = 0;
        if (c < 0)
            c = 0;
        b += (long)b * bonus / 100;
        *first = a;
        *second = b;
        *rest = c;
    } else {
        *first = 0;
        *second = 0;
        *rest = 0;
    }
}
int far FUN_972A8(int player, int type)
{
    int kind;
    int bonus;

    bonus = 0;
    kind = g_912C[type].f_17;
    if (g_9EF8[player].f_3D > 0)
        bonus += 25;
    if (g_9EF8[player].f_45 > 0 && g_912C[type].f_15 == 0)
        bonus += 25;
    switch (kind) {
    case 2:
        if (g_9EF8[player].f_38 > 0)
            bonus += 15;
        if (g_9EF8[player].f_30 > 7)
            bonus += (g_9EF8[player].f_30 - 7) * 10;
        break;
    case 0:
        if (g_9EF8[player].f_39 > 0)
            bonus += 15;
        if (g_9EF8[player].f_2C > 7)
            bonus += (g_9EF8[player].f_2C - 7) * 10;
        break;
    case 1:
        if (g_9EF8[player].f_3A > 0)
            bonus += 15;
        if (g_9EF8[player].f_2E > 7)
            bonus += (g_9EF8[player].f_2E - 7) * 10;
        break;
    case 3:
        if (g_9EF8[player].f_32 > 7)
            bonus += (g_9EF8[player].f_32 - 7) * 10;
        break;
    case 4:
        if (g_9EF8[player].f_34 > 7)
            bonus += (g_9EF8[player].f_34 - 7) * 10;
        break;
    case 5:
        if (g_9EF8[player].f_44 > 0)
            bonus += 25;
        break;
    default:
        break;
    }
    return bonus;
}
int far FUN_9744E(int player)
{
    int i;
    int hero;
    int total;

    total = 0;
    for (i = 0; i < 6; i++) {
        if (((int *)g_9ECA[player].f_78[i])[-1] > -1) {
            hero = ((int *)g_9ECA[player].f_78[i])[-1];
            if (g_9232[player][g_9EC2[hero].f_05].f_02 & 8)
                total += (g_9EC2[hero].f_0C + 1) * 3;
            if (g_9232[player][g_9EC2[hero].f_05].f_02 & 0x10)
                total += (g_9EC2[hero].f_0C + 1) * 9 / 2;
        }
    }
    if (g_9ECA[player].f_494 > 0)
        total += 10;
    total += g_9ECA[player].f_24;
    return total;
}
int far FUN_97575(int player)
{
    int slot;
    int i;

    slot = -1;
    for (i = 0; i < 6; i++) {
        if (((int *)g_9ECA[player].f_78[i])[-1] == -1) {
            slot = i;
            break;
        }
    }
    return slot;
}
int far FUN_975AB(int city)
{
    int i;
    int total;

    total = 0;
    for (i = 0; i < 36; i++) {
        if (g_9CBC[city].f_1F[i] == 1 || g_9CBC[city].f_1F[i] == 0) {
            if (g_938C[i].f_20 < 0)
                total += FUN_02CC8(g_938C[i].f_20);
        }
    }
    return total;
}
int far FUN_9761F(int idx)
{
    int level;
    int i;

    level = g_9EC2[idx].f_0C;
    if (g_9EC2[idx].f_05 < g_912C[201].f_20.w) {
        for (i = 0; i < 4; i++) {
            if (g_9EC2[idx].f_0E >= g_1D74[i])
                level = i;
        }
        if (g_9EC2[idx].f_06 > -1) {
            for (i = 4; i < 9; i++) {
                if (g_9EC2[idx].f_0E >= g_1D74[i])
                    level = i;
            }
            if (g_9EC2[idx].f_0E >= g_1D74[8])
                g_9EC2[idx].f_0E = g_1D74[8];
        } else {
            if (g_9EC2[idx].f_0E >= g_1D74[3])
                g_9EC2[idx].f_0E = g_1D74[3];
        }
        if (level >= 3 && (g_9EC2[idx].f_18 & 0x1000000L))
            g_9EC2[idx].f_18 = g_9EC2[idx].f_18 ^ 0x1000000L;
        if ((g_9EC2[idx].f_18 & 0x1000000L) && level < 3)
            level = 3;
        if (g_9EF8[g_9EC2[idx].f_03].f_37 > 0)
            level++;
        if (g_9EF8[g_9EC2[idx].f_03].f_465 > 0 && g_9EC2[idx].f_05 < 0x9a && (g_9EC2[idx].f_17 & 0x20) == 0)
            level++;
    }
    if (level > 8)
        level = 8;
    return level;
}
int far FUN_97822(int idx)
{
    int level;
    int i;

    level = g_9EC2[idx].f_0C;
    if (g_9EC2[idx].f_05 < g_912C[201].f_20.w) {
        for (i = 0; i < 4; i++) {
            if (g_9EC2[idx].f_0E >= g_1D74[i])
                level = i;
        }
        if (g_9EC2[idx].f_06 > -1) {
            for (i = 4; i < 9; i++) {
                if (g_9EC2[idx].f_0E >= g_1D74[i])
                    level = i;
            }
            if (g_9EC2[idx].f_0E >= g_1D74[8])
                g_9EC2[idx].f_0E = g_1D74[8];
        } else {
            if (g_9EC2[idx].f_0E >= g_1D74[3])
                g_9EC2[idx].f_0E = g_1D74[3];
        }
    }
    if (level > 8)
        level = 8;
    return level;
}
void far FUN_97921(int idx)
{
    int was_player;

    if (g_9EC2[idx].f_03 == 0)
        was_player = 1;
    else
        was_player = 0;
    FUN_77F8D(idx);
    if (g_9EC2[idx].f_03 == -1 && was_player == 1 && g_9B94 < 20) {
        g_9B96[g_9B94].f_00 = g_9EC2[idx].f_05;
        g_9B96[g_9B94].f_02 = 3;
        g_9B94++;
    }
}
void far FUN_979A2(int idx)
{
    int min;
    int value;
    int best;
    int count;
    int x;
    int y;
    int plane;
    int list[10];
    int i;

    best = -999;
    min = 999;
    x = g_9EC2[idx].f_00;
    y = g_9EC2[idx].f_01;
    plane = g_9EC2[idx].f_02;
    FUN_96E87(g_9EC2[idx].f_00, g_9EC2[idx].f_01, g_9EC2[idx].f_02, &count, list);
    if (count > 9) {
        for (i = 0; i < count; i++) {
            value = FUN_961F3(list[i]) + FUN_96718(list[i]);
            value += g_9EC2[list[i]].f_0C;
            if (value <= min) {
                min = value;
                best = list[i];
            }
        }
        if (g_9EC2[best].f_03 == 5)
            FUN_96984(best, 1);
        else
            FUN_97921(best);
    }
}

