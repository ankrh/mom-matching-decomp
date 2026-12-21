/*
   FUN_97B30: adds record g_BD92 to g_9EC2 (type, side, x, y, z; type traits from g_019C), returning 0 when the table is full (950 for side != 0 / 980 unless src is 2000, or 1000); for a source 0..1999 in g_9CBC it sets f_0E from its f_24/f_26/f_5B, f_17 by FUN_ED297, uses up a charge (f_14) for types with g_019C f_1E bit 0x20 (returning 0 with a message if the source's square matches a g_9CC8 entry), then applies the side's g_9ECA f_64/f_482[11] and sets f_0C by FUN_9761F; for src < -1 f_0E is g_1D74[abs(src) - 1]; on success counts g_BD92 up and returns 1.
   FUN_9801A: returns the least n for which 2 + 4 + ... + 2n reaches player p's long at g_9ECA offset 0x25E, plus 10 if p's f_6E is positive.
   FUN_9807C: returns player p's cost for a spell: g_912C f_1A, times 3/2 for realms 0/3 if any player has g_9ECA f_482[1] positive, times 5 for f_18 of 0/2/3 unless flag is set, then reduced by FUN_98189's percentage.
   FUN_98189: returns player p's percentage bonus for a spell: 10 per g_9ECA f_5A count above 7 for the spell's realm (g_912C f_17, none for realm 5), plus 15 for realms 0/1/2 with f_67/f_68/f_66, 50 for f_75 with f_15 == 11, 25 for f_73 with f_15 == 0, and 25 for realm 5 with f_72.
   FUN_982E9: returns how many of player p's six 0x1C-byte slots at g_9ECA offset 0x76 hold a word other than -1.
   FUN_9831B: returns how many of player p's 0x22 g_9232 records have a negative f_00 other than -20.
   FUN_98369: picks a random type for player p (kind 0: 1..0x22, 1: 1..0x18, 2: 0x18..0x21, falling back to kind 0) whose g_9232 f_00 is not negative, whose g_9ECA f_5A[3]/f_5A[4] is positive for types 0x1B/0x1C/0x1D/0x20, and whose (g_019C f_0A - 100) / 10 is at most FUN_9744E(p) (200 for mode 1), trying 10 times (100 for mode > 0) while g_BD92 + 1 < 1000; returns the type or -1.
   FUN_98494: returns unit n's value from its type's g_019C f_09: raised to 6 if its flags (f_18 or'd with its g_9ECA slot's three g_9136 f_2E) have 0x20000, to 4 if f_17 has 8, plus 2 for flag 0x2000, plus the slot items' f_27; for types with g_019C f_14 it is times 3/2 or halved as more or fewer players with g_9ECA f_482[4] are its owner than not.
   FUN_986BD: returns 0 if unit n's type has g_019C f_1E bit 1 or its f_17 has 0x20, else 1.
   FUN_98706: clears g_9ECA[0].f_34[0..7]; for each player sets f_25C, f_356 and the long f_25E to 10000, f_56 and f_54 to FUN_9801A(p), and turns each odd byte of the 6x40 table f_264 into 2; then sets g_9ECA[0].f_482[22] to 1 and g_9ECA[0].f_262 to 0.
   FUN_987FF: returns type n's rating from its g_019C fields: FUN_7FF43(f_12 * f_15, f_07), plus twice FUN_7FFC2(f_03, f_15, f_20) when f_04 / 10 is at most 3, plus FUN_800CA(f_02, f_03 or 0, f_15, f_20, f_04 or -1), taking f_03/f_04 only when f_04 is at least 100.
   FUN_98918: returns 0 unless 0 <= n <= g_BD92; else loads record n into *battle_unit by FUN_8EAB9 and returns its rating: FUN_7FF43(f_0D * f_10 - f_39, f_05), plus twice FUN_7FFC2(f_01, f_0D, f_1E | f_2A) when f_02 / 10 is at most 3 and f_02 is not -1, plus FUN_800CA(f_00, f_01 or 0, f_0D, f_1E | f_28, f_02 or -1), taking f_01/f_02 only when f_02 is at least 100.
   FUN_98A30: sets g_019C f_0C for types 0..0x99 to (g_019C f_0A - 1) / 50 + 1, or 0 for the 14 types 0x27, 0x2E, ..., 0x93, then stores a constant in g_019C f_22 for each of types 0..197.
   FUN_98EAF: for the g_9AF0 entries of g_9AF2, lowers each f_00 above n by 1 and removes each entry whose f_00 equals n by shifting the later entries' f_00 down and lowering g_9AF0 (without rechecking the entry moved into its place).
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
        if (g_9ECA[side].f_482[11] > 0 && !(g_019C[type].f_1E & 1))
            FUN_A4DEF(g_BD92);
        g_9EC2[g_BD92].f_0C = FUN_9761F(g_BD92);
    } else if (src < -1) {
        src = abs(src) - 1;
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
    while (g_9ECA[p].f_25E > sum) {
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
            if (g_9ECA[i].f_482[1] > 0) found = 1;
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
        if (g_9ECA[p].f_76[i].f_00 != -1) n++;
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
                && (g_019C[i].f_0A - 100) / 10 <= limit)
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
        slot = g_9ECA[g_9EC2[n].f_03].f_76[g_9EC2[n].f_06].f_10;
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
            if (g_9ECA[i].f_482[4] > 0) {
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
        g_9ECA[i].f_25C = 10000;
        g_9ECA[i].f_356 = 10000;
        g_9ECA[i].f_25E = 10000;
        g_9ECA[i].f_56 = FUN_9801A(i);
        g_9ECA[i].f_54 = g_9ECA[i].f_56;
        for (k = 0; k <= 5; k++) {
            for (j = 0; j < 40; j++) {
                if (g_9ECA[i].f_264[k][j] % 2 == 1)
                    g_9ECA[i].f_264[k][j] = 2;
            }
        }
    }
    g_9ECA[0].f_482[22] = 1;
    g_9ECA[0].f_262 = 0;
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
    FUN_8EAB9(n, battle_unit);
    t = battle_unit->figures * battle_unit->hit_points - battle_unit->front_figure_damage;
    v += FUN_7FF43(t, battle_unit->defense);
    if (battle_unit->ranged_attack_type / 10 <= 3 && battle_unit->ranged_attack_type != -1)
        v += FUN_7FFC2(battle_unit->range, battle_unit->figures, battle_unit->attack_flags | battle_unit->ranged_attack_flags) * 2;
    v += FUN_800CA(battle_unit->melee, t, battle_unit->figures, battle_unit->attack_flags | battle_unit->melee_attack_flags,
                   battle_unit->ranged_attack_type >= 100 ? (t = battle_unit->range, battle_unit->ranged_attack_type)
                                       : (t = 0, -1));
    return v;
}

void far FUN_98A30(void)
{
    int i;

    for (i = 0; i < 0x9A; i++) {
        switch (i) {
        case 0x27: case 0x2E: case 0x39: case 0x42: case 0x4C: case 0x53: case 0x59:
        case 0x5F: case 0x68: case 0x72: case 0x78: case 0x7F: case 0x89: case 0x93:
            g_019C[i].f_0C = 0;
            break;
        default:
            g_019C[i].f_0C = (g_019C[i].f_0A - 1) / 50 + 1;
        }
    }
    g_019C[0].f_22 = 0x66;
    g_019C[1].f_22 = 0x66;
    g_019C[2].f_22 = 0x67;
    g_019C[3].f_22 = 0x66;
    g_019C[4].f_22 = 0x66;
    g_019C[5].f_22 = 0x66;
    g_019C[6].f_22 = 0x66;
    g_019C[7].f_22 = 0x66;
    g_019C[8].f_22 = 0x66;
    g_019C[9].f_22 = 0x66;
    g_019C[10].f_22 = 0x67;
    g_019C[11].f_22 = 0x66;
    g_019C[12].f_22 = 0x66;
    g_019C[13].f_22 = 0x67;
    g_019C[14].f_22 = 0x66;
    g_019C[15].f_22 = 0x67;
    g_019C[16].f_22 = 0x66;
    g_019C[17].f_22 = 0x86;
    g_019C[18].f_22 = 0x67;
    g_019C[19].f_22 = 0x66;
    g_019C[20].f_22 = 0x66;
    g_019C[21].f_22 = 0x66;
    g_019C[22].f_22 = 0x66;
    g_019C[23].f_22 = 0x67;
    g_019C[24].f_22 = 0x66;
    g_019C[25].f_22 = 0x67;
    g_019C[26].f_22 = 0x66;
    g_019C[27].f_22 = 0x67;
    g_019C[28].f_22 = 0x66;
    g_019C[29].f_22 = 0x66;
    g_019C[30].f_22 = 0x66;
    g_019C[31].f_22 = 0x66;
    g_019C[32].f_22 = 0x67;
    g_019C[33].f_22 = 0x66;
    g_019C[34].f_22 = 0x66;
    g_019C[35].f_22 = 0x86;
    g_019C[36].f_22 = 0x86;
    g_019C[37].f_22 = 0x86;
    g_019C[38].f_22 = 0x86;
    g_019C[39].f_22 = 0x56;
    g_019C[40].f_22 = 0x56;
    g_019C[41].f_22 = 0x56;
    g_019C[42].f_22 = 0x66;
    g_019C[43].f_22 = 0x97;
    g_019C[44].f_22 = 0x96;
    g_019C[45].f_22 = 0x56;
    g_019C[46].f_22 = 0x56;
    g_019C[47].f_22 = 0x56;
    g_019C[48].f_22 = 0x56;
    g_019C[49].f_22 = 0x56;
    g_019C[50].f_22 = 0x97;
    g_019C[51].f_22 = 0x97;
    g_019C[52].f_22 = 0x56;
    g_019C[53].f_22 = 0x96;
    g_019C[54].f_22 = 0x66;
    g_019C[55].f_22 = 0x83;
    g_019C[56].f_22 = 0x55;
    g_019C[57].f_22 = 0x56;
    g_019C[58].f_22 = 0x56;
    g_019C[59].f_22 = 0x56;
    g_019C[60].f_22 = 0x66;
    g_019C[61].f_22 = 0x97;
    g_019C[62].f_22 = 0x96;
    g_019C[63].f_22 = 0x06;
    g_019C[64].f_22 = 0x97;
    g_019C[65].f_22 = 0x86;
    g_019C[66].f_22 = 0x86;
    g_019C[67].f_22 = 0x86;
    g_019C[68].f_22 = 0x86;
    g_019C[69].f_22 = 0x86;
    g_019C[70].f_22 = 0x87;
    g_019C[71].f_22 = 0x87;
    g_019C[72].f_22 = 0x86;
    g_019C[73].f_22 = 0x96;
    g_019C[74].f_22 = 0x74;
    g_019C[75].f_22 = 0x86;
    g_019C[76].f_22 = 0x56;
    g_019C[77].f_22 = 0x56;
    g_019C[78].f_22 = 0x56;
    g_019C[79].f_22 = 0x56;
    g_019C[80].f_22 = 0x96;
    g_019C[81].f_22 = 0xD6;
    g_019C[82].f_22 = 0x96;
    g_019C[83].f_22 = 0x56;
    g_019C[84].f_22 = 0x56;
    g_019C[85].f_22 = 0x56;
    g_019C[86].f_22 = 0x56;
    g_019C[87].f_22 = 0x96;
    g_019C[88].f_22 = 0x96;
    g_019C[89].f_22 = 0x56;
    g_019C[90].f_22 = 0x56;
    g_019C[91].f_22 = 0x56;
    g_019C[92].f_22 = 0x97;
    g_019C[93].f_22 = 0x96;
    g_019C[94].f_22 = 0x96;
    g_019C[95].f_22 = 0x56;
    g_019C[96].f_22 = 0x56;
    g_019C[97].f_22 = 0x56;
    g_019C[98].f_22 = 0x66;
    g_019C[99].f_22 = 0x97;
    g_019C[100].f_22 = 0x96;
    g_019C[101].f_22 = 0x56;
    g_019C[102].f_22 = 0x66;
    g_019C[103].f_22 = 0x86;
    g_019C[104].f_22 = 0x56;
    g_019C[105].f_22 = 0x56;
    g_019C[106].f_22 = 0x56;
    g_019C[107].f_22 = 0x66;
    g_019C[108].f_22 = 0x97;
    g_019C[109].f_22 = 0x97;
    g_019C[110].f_22 = 0x56;
    g_019C[111].f_22 = 0x96;
    g_019C[112].f_22 = 0x56;
    g_019C[113].f_22 = 0x66;
    g_019C[114].f_22 = 0x96;
    g_019C[115].f_22 = 0x96;
    g_019C[116].f_22 = 0x96;
    g_019C[117].f_22 = 0x96;
    g_019C[118].f_22 = 0x96;
    g_019C[119].f_22 = 0x96;
    g_019C[120].f_22 = 0x56;
    g_019C[121].f_22 = 0x56;
    g_019C[122].f_22 = 0x56;
    g_019C[123].f_22 = 0x56;
    g_019C[124].f_22 = 0x97;
    g_019C[125].f_22 = 0x96;
    g_019C[126].f_22 = 0xD6;
    g_019C[127].f_22 = 0x56;
    g_019C[128].f_22 = 0x56;
    g_019C[129].f_22 = 0x56;
    g_019C[130].f_22 = 0x97;
    g_019C[131].f_22 = 0x97;
    g_019C[132].f_22 = 0x96;
    g_019C[133].f_22 = 0x66;
    g_019C[134].f_22 = 0x56;
    g_019C[135].f_22 = 0x56;
    g_019C[136].f_22 = 0x84;
    g_019C[137].f_22 = 0x56;
    g_019C[138].f_22 = 0x56;
    g_019C[139].f_22 = 0x56;
    g_019C[140].f_22 = 0x56;
    g_019C[141].f_22 = 0x66;
    g_019C[142].f_22 = 0x97;
    g_019C[143].f_22 = 0x97;
    g_019C[144].f_22 = 0x56;
    g_019C[145].f_22 = 0x96;
    g_019C[146].f_22 = 0x74;
    g_019C[147].f_22 = 0x55;
    g_019C[148].f_22 = 0x55;
    g_019C[149].f_22 = 0x55;
    g_019C[150].f_22 = 0x97;
    g_019C[151].f_22 = 0x95;
    g_019C[152].f_22 = 0x55;
    g_019C[153].f_22 = 0xA2;
    g_019C[154].f_22 = 0x93;
    g_019C[155].f_22 = 0x93;
    g_019C[156].f_22 = 0x82;
    g_019C[157].f_22 = 0xD5;
    g_019C[158].f_22 = 0x83;
    g_019C[159].f_22 = 0x82;
    g_019C[160].f_22 = 0x82;
    g_019C[161].f_22 = 0x82;
    g_019C[162].f_22 = 0x86;
    g_019C[163].f_22 = 0xA1;
    g_019C[164].f_22 = 0x70;
    g_019C[165].f_22 = 0x96;
    g_019C[166].f_22 = 0x96;
    g_019C[167].f_22 = 0x93;
    g_019C[168].f_22 = 0x93;
    g_019C[169].f_22 = 0x82;
    g_019C[170].f_22 = 0x82;
    g_019C[171].f_22 = 0x82;
    g_019C[172].f_22 = 0x66;
    g_019C[173].f_22 = 0x71;
    g_019C[174].f_22 = 0x96;
    g_019C[175].f_22 = 0xB3;
    g_019C[176].f_22 = 0x83;
    g_019C[177].f_22 = 0x86;
    g_019C[178].f_22 = 0x86;
    g_019C[179].f_22 = 0x93;
    g_019C[180].f_22 = 0x87;
    g_019C[181].f_22 = 0x87;
    g_019C[182].f_22 = 0xD2;
    g_019C[183].f_22 = 0x93;
    g_019C[184].f_22 = 0xD5;
    g_019C[185].f_22 = 0xA5;
    g_019C[186].f_22 = 0x72;
    g_019C[187].f_22 = 0xA1;
    g_019C[188].f_22 = 0xA1;
    g_019C[189].f_22 = 0xC0;
    g_019C[190].f_22 = 0x08;
    g_019C[191].f_22 = 0x08;
    g_019C[192].f_22 = 0x08;
    g_019C[193].f_22 = 0xA5;
    g_019C[194].f_22 = 0x82;
    g_019C[195].f_22 = 0xB6;
    g_019C[196].f_22 = 0x70;
    g_019C[197].f_22 = 0x92;
}

void far FUN_98EAF(int n)
{
    int i;
    int j;

    for (i = 0; i < g_9AF0; i++) {
        if (g_9AF2[i].f_00 > n) {
            g_9AF2[i].f_00 = g_9AF2[i].f_00 - 1;
        } else if (g_9AF2[i].f_00 == n) {
            for (j = i; j < g_9AF0; j++)
                g_9AF2[j].f_00 = g_9AF2[j + 1].f_00;
            g_9AF0 = g_9AF0 - 1;
        }
    }
}

