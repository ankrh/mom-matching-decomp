/*
   FUN_97B30: adds record g_BD92 to g_9EC2 (type, side, x, y, z; type traits from g_019C), returning 0 when the table is full (950 for side != 0 / 980 unless src is 2000, or 1000); for a source 0..1999 in g_9CBC it sets f_0E from its f_24/f_26/f_5B, f_17 by FUN_ED297, uses up a charge (f_14) for types with g_019C f_1E bit 0x20 (returning 0 with a message if the source's square matches a g_9CC8 entry), then applies the side's g_9ECA f_64/f_48D and sets f_0C by FUN_9761F; for src < -1 f_0E is g_1D74[FUN_02CC8(src) - 1]; on success counts g_BD92 up and returns 1.
   FUN_9801A: returns the least n for which 2 + 4 + ... + 2n reaches player p's long at g_9ECA offset 0x25E, plus 10 if p's f_6E is positive.
   FUN_9807C: returns player p's cost for a spell: g_912C f_1A, times 3/2 for realms 0/3 if any player has g_9ECA f_483 positive, times 5 for f_18 of 0/2/3 unless flag is set, then reduced by FUN_98189's percentage.
   FUN_98189: returns player p's percentage bonus for a spell: 10 per g_9ECA f_5A count above 7 for the spell's realm (g_912C f_17, none for realm 5), plus 15 for realms 0/1/2 with f_67/f_68/f_66, 50 for f_75 with f_15 == 11, 25 for f_73 with f_15 == 0, and 25 for realm 5 with f_72.
   FUN_982E9: returns how many of player p's six 0x1C-byte slots at g_9ECA offset 0x76 hold a word other than -1.
   FUN_9831B: returns how many of player p's 0x22 g_9232 records have a negative f_00 other than -20.
   FUN_98369: picks a random type for player p (kind 0: 1..0x22, 1: 1..0x18, 2: 0x18..0x21, falling back to kind 0) whose g_9232 f_00 is not negative, whose g_9ECA f_5A[3]/f_5A[4] is positive for types 0x1B/0x1C/0x1D/0x20, and whose (g_01A6 f_00 - 100) / 10 is at most FUN_9744E(p) (200 for mode 1), trying 10 times (100 for mode > 0) while g_BD92 + 1 < 1000; returns the type or -1.
   FUN_98494: returns unit n's value from its type's g_019C f_09: raised to 6 if its flags (f_18 or'd with its g_9ECA slot's three g_9136 f_2E) have 0x20000, to 4 if f_17 has 8, plus 2 for flag 0x2000, plus the slot items' f_27; for types with g_019C f_14 it is times 3/2 or halved as more or fewer players with g_9ECA f_486 are its owner than not.
   FUN_986BD: returns 0 if unit n's type has g_019C f_1E bit 1 or its f_17 has 0x20, else 1.
   FUN_98706: clears g_9ECA[0].f_34[0..7]; for each player sets the words at offsets 0x25C and f_356 and the long at 0x25E to 10000, f_56 and f_54 to FUN_9801A(p), and turns each odd byte of the 6x40 table at offset 0x264 into 2; then sets g_A362 to 1 and the word at g_9ECA offset 0x262 to 0.
   FUN_987FF: returns type n's rating from its g_019C fields: FUN_7FF43(f_12 * f_15, f_07), plus twice FUN_7FFC2(f_03, f_15, f_20) when f_04 / 10 is at most 3, plus FUN_800CA(f_02, f_03 or 0, f_15, f_20, f_04 or -1), taking f_03/f_04 only when f_04 is at least 100.
   FUN_98918: returns 0 unless 0 <= n <= g_BD92; else loads record n into *g_9226 by FUN_8EAB9 and returns its rating: FUN_7FF43(f_0D * f_10 - f_39, f_05), plus twice FUN_7FFC2(f_01, f_0D, f_1E | f_2A) when f_02 / 10 is at most 3 and f_02 is not -1, plus FUN_800CA(f_00, f_01 or 0, f_0D, f_1E | f_28, f_02 or -1), taking f_01/f_02 only when f_02 is at least 100.
 */
#include "MOM.H"

int far FUN_97B30(int type, int side, int x, int y, int z, int src)
{
    int i;

    if (side != 0 && g_BD92 > 950 && src != 2000) return 0;
    if (src != 2000 && g_BD92 > 980) return 0;
    if (g_BD92 == 1000) return 0;
    g_9EC2[g_BD92].f_00 = x;
    g_9EC2[g_BD92].f_01 = y;
    g_9EC2[g_BD92].f_02 = z;
    g_9EC2[g_BD92].f_03 = side;
    g_9EC2[g_BD92].f_04 = g_019C[type].f_09;
    g_9EC2[g_BD92].f_05 = type;
    g_9EC2[g_BD92].f_06 = -1;
    g_9EC2[g_BD92].f_14 = 0;
    g_9EC2[g_BD92].f_07 = 1;
    g_9EC2[g_BD92].f_08 = 0;
    g_9EC2[g_BD92].f_16 = g_019C[type].f_13;
    g_9EC2[g_BD92].f_09 = 0;
    g_9EC2[g_BD92].f_0A = 0;
    g_9EC2[g_BD92].f_0B = 0;
    g_9EC2[g_BD92].f_0C = 0;
    g_9EC2[g_BD92].f_0E = 0;
    g_9EC2[g_BD92].f_11 = 0;
    g_9EC2[g_BD92].f_12 = 0;
    g_9EC2[g_BD92].f_18 = 0;
    g_9EC2[g_BD92].f_17 = 0;
    g_9EC2[g_BD92].f_10 = 0;
    g_9EC2[g_BD92].f_1C = -1;
    if (src >= 0 && src < 2000) {
        if (g_9CBC[src].f_1F[5] == 1 || g_9CBC[src].f_1F[5] == 0)
            g_9EC2[g_BD92].f_0E = g_1D74[1];
        if (g_9CBC[src].f_1F[7] == 1 || g_9CBC[src].f_1F[7] == 0)
            g_9EC2[g_BD92].f_0E = g_1D74[2];
        if ((signed char)g_9CBC[src].f_43[0x18] > 0)
            g_9EC2[g_BD92].f_0E = g_1D74[3];
        g_9EC2[g_BD92].f_17 = FUN_ED297(src);
        if (g_019C[type].f_1E & 0x20) {
            g_9CBC[src].f_14 = g_9CBC[src].f_14 - 1;
            if (g_9CBC[src].f_14 == 0) {
                g_9CBC[src].f_18 = 3;
                if (g_9CBC[src].f_12 < g_BD9C) {
                    for (i = 0; i < g_BD9C; i++) {
                        if (g_9CBC[src].f_0F == g_9CC8[i].f_00
                            && g_9CBC[src].f_10 == g_9CC8[i].f_01
                            && g_9CBC[src].f_11 == g_9CC8[i].f_02) {
                            g_9CBC[src].f_14 = g_9CBC[src].f_14 + 1;
                            if (i == 0) {
                                FUN_08C3F("message", 0, g_C7FC, 0xB, 1, 0x96);
                                FUN_CF636(g_C7FC);
                            }
                            return 0;
                        }
                    }
                }
                FUN_3E82A(src);
            }
        }
        if (g_9ECA[side].f_64 > 0 && g_9EC2[g_BD92].f_17 == 0)
            g_9EC2[g_BD92].f_17 = 1;
        if (g_9ECA[side].f_48D > 0 && !(g_019C[type].f_1E & 1))
            FUN_A4DEF(g_BD92);
        g_9EC2[g_BD92].f_0C = FUN_9761F(g_BD92);
    } else if (src < -1) {
        src = FUN_02CC8(src) - 1;
        g_9EC2[g_BD92].f_0E = g_1D74[src];
        g_9EC2[g_BD92].f_0C = FUN_9761F(g_BD92);
    }
    g_BD92++;
    return 1;
}

int far FUN_9801A(int p)
{
    int step;
    int n;
    long sum;

    step = 0;
    n = 0;
    sum = 0;
    while (*(long *)(g_9ECA[p].f_78[17] + 0xA) > sum) {
        n++;
        step += 2;
        sum += step;
    }
    if (g_9ECA[p].f_6E > 0) n += 10;
    return n;
}

int far FUN_9807C(int p, int spell, int flag)
{
    int i;
    int found;
    int pct;
    int cost;

    pct = FUN_98189(p, spell);
    cost = g_912C[spell].f_1A;
    if (g_912C[spell].f_17 == 0 || g_912C[spell].f_17 == 3) {
        found = 0;
        for (i = 0; i < g_BD9C; i++) {
            if (g_9ECA[i].f_483 > 0) found = 1;
        }
        if (found == 1) cost = cost * 3 / 2;
    }
    if ((g_912C[spell].f_18 == 0 || g_912C[spell].f_18 == 2 || g_912C[spell].f_18 == 3)
        && flag == 0)
        cost = cost * 5;
    cost -= (long)cost * pct / 100;
    return cost;
}
int far FUN_98189(int p, int spell)
{
    int extra;
    int books;
    int pct;

    pct = 0;
    if (g_912C[spell].f_17 != 5)
        books = g_9ECA[p].f_5A[g_912C[spell].f_17];
    else
        books = 0;
    if (books > 7) {
        extra = books - 7;
        pct += extra * 10;
    }
    if (g_912C[spell].f_17 == 0 && g_9ECA[p].f_67 > 0) pct += 15;
    if (g_912C[spell].f_17 == 1 && g_9ECA[p].f_68 > 0) pct += 15;
    if (g_912C[spell].f_17 == 2 && g_9ECA[p].f_66 > 0) pct += 15;
    if (g_9ECA[p].f_75 > 0 && g_912C[spell].f_15 == 11) pct += 50;
    if (g_9ECA[p].f_73 > 0 && g_912C[spell].f_15 == 0) pct += 25;
    if (g_912C[spell].f_17 == 5 && g_9ECA[p].f_72 > 0) pct += 25;
    return pct;
}

int far FUN_982E9(int p)
{
    int n;
    int i;

    n = 0;
    for (i = 0; i < 6; i++) {
        if (*(int *)(g_9ECA[p].f_78[i] - 2) != -1) n++;
    }
    return n;
}

int far FUN_9831B(int p)
{
    int i;
    int n;

    n = 0;
    for (i = 0; i < 0x22; i++) {
        if (g_9232[p][i].f_00 < 0 && g_9232[p][i].f_00 != -20) n++;
    }
    return n;
}

int far FUN_98369(int p, int mode, int kind)
{
    int found;
    int limit;
    int tries;
    int maxTries;
    int i;

    tries = 0;
    if (mode > 0) maxTries = 100;
    else maxTries = 10;
    limit = FUN_9744E(p);
    if (mode == 1) limit = 200;
    found = 0;
retry:
    if (g_BD92 + 1 < 1000) {
        do {
            tries++;
            if (kind == 0) i = FUN_0FFA8(0x22) - 1;
            else if (kind == 1) i = FUN_0FFA8(0x18) - 1;
            else i = FUN_0FFA8(10) + 0x17;
            if (g_9232[p][i].f_00 >= 0
                && ((i != 0x1B && i != 0x1C) || g_9ECA[p].f_5A[3] > 0)
                && ((i != 0x1D && i != 0x20) || g_9ECA[p].f_5A[4] > 0)
                && (g_01A6[i].f_00 - 100) / 10 <= limit)
                found = 1;
        } while (found == 0 && tries < maxTries);
    }
    if (kind == 2 && found == 0) {
        kind = 0;
        goto retry;
    }
    if (found == 0) return -1;
    else return i;
}

int far FUN_98494(int n)
{
    int flagB;
    int bonus;
    int balance;
    int *slot;
    long flags;
    int i;
    int v;

    bonus = 0;
    flagB = 0;
    flags = 0;
    if (g_9EC2[n].f_06 > -1) {
        slot = (int *)(g_9ECA[g_9EC2[n].f_03].f_78[g_9EC2[n].f_06] + 0xE);
        for (i = 0; i < 3; i++) {
            if (slot[i] > -1) {
                if ((long)(g_9136[slot[i]].f_2E & 0x2000) > 0) flagB = 1;
                flags = flags | g_9136[slot[i]].f_2E;
                bonus += g_9136[slot[i]].f_27;
            }
        }
    }
    v = g_019C[g_9EC2[n].f_05].f_09;
    flags = flags | g_9EC2[n].f_18;
    if (v < 6 && (flags & 0x20000L)) v = 6;
    if ((g_9EC2[n].f_17 & 8) && v < 4) v = 4;
    if ((flags & 0x2000) > 0 || flagB == 1) v += 2;
    v += bonus;
    if (g_019C[g_9EC2[n].f_05].f_14 > 0) {
        balance = 0;
        for (i = 0; i < g_BD9C; i++) {
            if (g_9ECA[i].f_486 > 0) {
                if (g_9EC2[n].f_03 == i) balance++;
                else balance--;
            }
        }
        if (balance > 0) v = v * 3 / 2;
        if (balance < 0) v = v / 2;
    }
    return v;
}

int far FUN_986BD(int n)
{
    int ok;

    ok = 1;
    if ((g_019C[g_9EC2[n].f_05].f_1E & 1) || (g_9EC2[n].f_17 & 0x20)) ok = 0;
    return ok;
}

void far FUN_98706(void)
{
    int k;
    int j;
    int i;

    for (i = 0; i < 8; i++) g_9ECA[0].f_34[i] = 0;
    for (i = 0; i < g_BD9C; i++) {
        *(int *)(g_9ECA[i].f_78[17] + 8) = 10000;
        g_9ECA[i].f_356 = 10000;
        *(long *)(g_9ECA[i].f_78[17] + 0xA) = 10000;
        g_9ECA[i].f_56 = FUN_9801A(i);
        g_9ECA[i].f_54 = g_9ECA[i].f_56;
        for (k = 0; k <= 5; k++) {
            for (j = 0; j < 40; j++) {
                if (((signed char (*)[40])(g_9ECA[i].f_78[17] + 0x10))[k][j] % 2 == 1)
                    ((signed char (*)[40])(g_9ECA[i].f_78[17] + 0x10))[k][j] = 2;
            }
        }
    }
    g_A362 = 1;
    *(int *)(g_9ECA[0].f_78[17] + 0xE) = 0;
}

int far FUN_987FF(int n)
{
    int t;
    int v;

    v = 0;
    t = g_019C[n].f_12 * g_019C[n].f_15;
    v += FUN_7FF43(t, g_019C[n].f_07);
    if (g_019C[n].f_04 / 10 <= 3)
        v += FUN_7FFC2(g_019C[n].f_03, g_019C[n].f_15, g_019C[n].f_20) * 2;
    v += FUN_800CA(g_019C[n].f_02, t, g_019C[n].f_15, g_019C[n].f_20,
                   g_019C[n].f_04 >= 100 ? (t = g_019C[n].f_03, g_019C[n].f_04)
                                         : (t = 0, -1));
    return v;
}

int far FUN_98918(int n)
{
    int v;
    int t;

    if (n < 0 || n > g_BD92) return 0;
    v = 0;
    FUN_8EAB9(n, g_9226);
    t = g_9226->f_0D * g_9226->f_10 - g_9226->f_39;
    v += FUN_7FF43(t, g_9226->f_05);
    if (g_9226->f_02 / 10 <= 3 && g_9226->f_02 != -1)
        v += FUN_7FFC2(g_9226->f_01, g_9226->f_0D, g_9226->f_1E | g_9226->f_2A) * 2;
    v += FUN_800CA(g_9226->f_00, t, g_9226->f_0D, g_9226->f_1E | g_9226->f_28,
                   g_9226->f_02 >= 100 ? (t = g_9226->f_01, g_9226->f_02)
                                       : (t = 0, -1));
    return v;
}

