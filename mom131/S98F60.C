/* FUN_98F60: rolls n d10 and counts the rolls that reach 8 - t or come up 10.
   FUN_98F9D: rolls n d10 and counts the rolls that reach 8 - t.
   FUN_98FCB: rolls a d10 against unit u's FUN_9900D value for case b plus a; returns by how much
   the roll exceeds it, else 0.
   FUN_9900D: unit u's base value f_06 plus bonuses from its ability flags and type for case p.
   FUN_99150: the attack flags of unit a's ranged (f > 0) or melee attack, from its abilities and
   ranged attack type.
   FUN_99292: resolves an exchange between battle units a and b (e 1 ranged, else melee with b's
   first strike and counterattack), summing damage dealt to b in c[0..2] and to a in d[0..2].
   FUN_999C9: resolves n attacks of battle unit a on unit b (mode 0 melee, > 0 ranged), rolling
   hits against defense plus the attack's special effects, and adds the damage to out[0..2].
   FUN_9A587: unit a's defense f_05 plus ability bonuses against an attack with flags c of kind e,
   halved when d & 1; 0 when c has 8 and f_18 lacks it, 50 when an ability makes it immune.
   FUN_9A79E: the attack kind of attack type a (-1 for an unknown type); for a 0 it comes from
   unit b's f_0B: -1 below 15, 5 at 15, f_0B - 16 above it.
   FUN_9A8AB: sets the g_922E flags, then fills the per-player tables g_C89E, g_C89A and g_C896
   from each battle unit's f_15 and f_1A bits and its type's f_0C ability bonuses (a 1 adds 3 to
   g_C584's units' f_05), and adds g_C89E into g_C89A.
   FUN_9AD04: battle unit a attacks unit b, or the tile (x, y) when b is 99, and pays the attack's
   cost.
   FUN_9B50C: the distance between battle units a and b, the larger of |dx| and |dy| (f_44, f_46).
   FUN_9B590: scores unit b as a melee (f 0) or ranged (f 1) target for unit a.
   FUN_9BB03: 1 when battle unit a's ranged attack type f_02 is between 1 and 99, else 0.
   FUN_9BB3E: when unit a has the 0x20 f_1A bit or the 8 ability flag and unit b lacks the 0x40
   f_18 bit, calls FUN_98FCB(b, 0, 4) f_0D times and counts the positive results, else 0. */
#include "MOM.H"

int far FUN_98F60(int n, int t)
{
    int i, count, r;

    count = 0;
    for (i = 0; i < n; i++) {
        r = FUN_0FFA8(10);
        if (8 - t <= r || r == 10)
            count++;
    }
    return count;
}
int far FUN_98F9D(int n, int t)
{
    int i, count;

    count = 0;
    for (i = 0; i < n; i++) {
        if (FUN_0FFA8(10) >= 8 - t)
            count++;
    }
    return count;
}
int far FUN_98FCB(struct s_922A u, int a, int b)
{
    int r, v;

    v = FUN_9900D(u, b) + a;
    r = FUN_0FFA8(10);
    if (r > v)
        return r - v;
    else
        return 0;
}

int far FUN_9900D(struct s_922A u, int p)
{
    int r, t;
    long flags;

    flags = g_9EC2[u.f_30].f_18 | u.f_3A | u.f_2C;
    r = u.f_06;
    t = u.f_30;
    if (g_9EC2[t].f_06 > -1 &&
        (g_9232[g_9EC2[t].f_03][g_9EC2[t].f_05].f_02 & 0x10000000L))
        r += 30;
    if ((u.f_18 & 0x20) && p >= 0)
        r += 30;
    if ((flags & 0x40000000L) && (p == 2 || p == 4))
        r += 30;
    if (p == 2 || p == 0) {
        if (flags & 0x400)
            r += 10;
        else if (flags & 0x200)
            r += 3;
    }
    if ((flags & 0x02000000L) && (p == 2 || p == 4))
        r += 3;
    if ((flags & 0x40000L) && p >= 0)
        r += 5;
    return r;
}
int far FUN_99150(int a, int f)
{
    int flags;

    flags = 0;
    if ((g_922A[a].f_1E & 0x40) > 0)
        flags = flags | 8;
    if (f > 0) {
        if ((g_922A[a].f_2A & 0x40) > 0)
            flags = flags | 8;
        if (g_922A[a].f_02 / 10 == 2)
            flags = flags | 4;
        if (g_922A[a].f_02 == 101)
            flags = flags | 1;
        if (g_922A[a].f_02 / 10 == 3)
            flags = flags | 0x20;
        if ((g_922A[a].f_02 / 10 < 3 || g_922A[a].f_02 / 10 == 100) && g_922A[a].f_27 == 0)
            flags = flags | 0x100;
    } else {
        if (g_922A[a].f_27 == 0)
            flags = flags | 0x100;
        if ((g_922A[a].f_28 & 0x40) > 0)
            flags = flags | 8;
    }
    return flags;
}
void far FUN_99292(int a, int b, int *c, int *d, int e, int f)
{
    int i;
    int arr[3];
    int total, n, r1, v, sum, flag;

    v = 0;
    for (i = 0; i < 3; i++) {
        c[i] = 0;
        d[i] = 0;
    }
    sum = 0;
    r1 = FUN_876C0(a, b);
    if (e == 1) {
        if (g_922A[a].f_01 > 0 && r1 == 0) {
            FUN_999C9(a, g_922A[a].f_0D, b, 2, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
            if (g_922A[a].f_22 & 0x800) {
                flag = 0;
                if (g_922A[i].f_02 / 10 == 3 || (g_922A[a].f_18 & 0x6000)) {
                    if (g_922A[a].f_40 > 6) {
                        g_922A[a].f_40 = g_922A[a].f_40 - 3;
                        flag = 1;
                    }
                } else if (g_922A[a].f_03 > 1) {
                    flag = 1;
                    g_922A[a].f_03 = g_922A[a].f_03 - 1;
                }
                if (flag == 1) {
                    FUN_999C9(a, g_922A[a].f_0D, b, 2, arr, 0, f);
                    for (i = 0; i < 3; i++)
                        c[i] += arr[i];
                }
            }
        } else {
            for (i = 0; i < 3; i++)
                c[i] += -5;
        }
    } else {
        if (g_922A[a].f_02 >= 100) {
            FUN_999C9(a, g_922A[a].f_0D, b, 1, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
            if ((g_922A[a].f_22 & 0x800) && g_922A[a].f_02 < 0x67) {
                FUN_999C9(a, g_922A[a].f_0D, b, 1, arr, 0, f);
                for (i = 0; i < 3; i++)
                    c[i] += arr[i];
            }
        }
        if (!(g_922A[b].f_22 & 0x40) && g_922A[b].f_02 >= 0x67) {
            total = 0;
            for (i = 0; i < 3; i++)
                total += c[i];
            total += g_922A[b].f_39;
            if (total > 0)
                n = g_922A[b].f_0D - total / g_922A[b].f_10;
            else
                n = g_922A[b].f_0D;
            FUN_999C9(b, n, a, 1, arr, 1, f);
            for (i = 0; i < 3; i++) {
                d[i] += arr[i];
                sum += arr[i];
            }
        }
        if (f)
            FUN_9EDAA(a);
        if (g_922A[a].f_34 != 0)
            return;
        if ((g_922A[a].f_1E & 2) && !(g_922A[b].f_1C & 0x8000)) {
            if (f == 1)
                v = FUN_9BB3E(a, b);
            for (i = 0; i < 3; i++)
                v += d[i] / g_922A[a].f_10;
            FUN_999C9(a, g_922A[a].f_0D - v, b, 0, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
        }
        if (!(g_922A[b].f_22 & 0x40)) {
            total = 0;
            for (i = 0; i < 3; i++)
                total += c[i];
            total += g_922A[b].f_39;
            if (total > 0)
                n = g_922A[b].f_0D - total / g_922A[b].f_10;
            else
                n = g_922A[b].f_0D;
            if (f == 1)
                n -= FUN_9BB3E(a, b);
            if (n > 0) {
                FUN_999C9(b, n, a, 0, arr, 1, f);
                for (i = 0; i < 3; i++)
                    d[i] += arr[i];
                if (g_922A[b].f_22 & 0x800) {
                    FUN_999C9(b, n, a, 0, arr, 1, f);
                    for (i = 0; i < 3; i++)
                        d[i] += arr[i];
                }
            }
        }
        if (!(g_922A[a].f_1E & 2) || (g_922A[b].f_1C & 0x8000)) {
            if (f == 1)
                v = FUN_9BB3E(a, b);
            sum += g_922A[a].f_39;
            v += sum / g_922A[a].f_10;
            FUN_999C9(a, g_922A[a].f_0D - v, b, 0, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
        }
        if (g_922A[a].f_22 & 0x800) {
            FUN_999C9(a, g_922A[a].f_0D - v, b, 0, arr, 0, f);
            for (i = 0; i < 3; i++)
                c[i] += arr[i];
        }
    }
}

int far FUN_999C9(int a, int n, int b, int mode, int *out, int f, int g)
{
    int i, j, k, dmg, va, def, atype, kind, str, aflags, aflags2, aflags3, tohit, v1c;
    int tohitdef, total, carry;
    int arr[3];
    long flags;
    int t;

    carry = g_922A[b].f_39;
    flags = g_9EC2[g_922A[b].f_30].f_18 | g_922A[b].f_3A | g_922A[b].f_2C;
    v1c = 0;
    str = 0;
    dmg = 0;
    tohit = g_922A[a].f_04;
    for (i = 0; i < 3; i++)
        out[i] = 0;
    if (n <= 0)
        return 0;
    aflags = g_922A[a].f_1E;
    tohitdef = g_922A[b].f_26;
    aflags3 = FUN_99150(a, mode);
    if (mode > 0) {
        aflags = aflags | g_922A[a].f_2A;
        aflags2 = g_922A[a].f_2A;
        str = g_922A[a].f_01;
        kind = FUN_9A79E(g_922A[a].f_02, a);
        atype = g_922A[a].f_02;
        if (atype == 0x66)
            aflags = aflags | 1;
        if (atype == 0x68)
            aflags = aflags | 0x10;
        if (mode == 2) {
            if (FUN_9BB03(a)) {
                tohit += g_922A[a].f_25;
                if (g_922A[a].f_02 / 10 != 3) {
                    va = FUN_9B50C(a, b) / 3;
                    if ((g_922A[a].f_1C & 0x100) && va > 0)
                        va = 1;
                    tohit -= va;
                }
            } else
                str = 0;
        }
    } else {
        aflags = aflags | g_922A[a].f_28;
        aflags2 = g_922A[a].f_28;
        tohit = tohit + (g_922A[a].f_24 - g_922A[b].f_26);
        str = g_922A[a].f_00;
        kind = FUN_9A79E(0, a);
        atype = 0;
    }
    for (i = 0; i < 3; i++)
        arr[i] = 0;
    if (((flags & 0x8000L) || (g_922A[b].f_1C & 0x40)) && !(g_922A[a].f_18 & 8))
        tohit--;
    if (f == 1)
        tohit -= g_922A[a].f_3E / 2;
    if ((g_922A[b].f_16 & 8) && mode == 0 && (g_922A[a].f_16 & 8) == 0 && f != 1 &&
        g_922A[a].f_02 < 100)
        return;
    if (!(g_922A[b].f_18 & 0x20)) {
        if (g_922A[a].f_1A & 8)
            FUN_87036(0x60, b, arr, 4);
        if ((atype == 0x67 || atype == 0x68) && !(g_922A[b].f_18 & 2)) {
            for (i = 0; i < g_922A[b].f_0D; i++) {
                if (FUN_98FCB(g_922A[b], -FUN_02CC8(g_922A[a].f_15), 0) > 0)
                    arr[2] += g_922A[b].f_10;
            }
        }
        if ((atype == 0x68 || atype == 0x69) && !(g_922A[b].f_18 & 0x40)) {
            for (i = 0; i < g_922A[b].f_0D; i++) {
                if (FUN_98FCB(g_922A[b], -FUN_02CC8(g_922A[a].f_15), 4) > 0)
                    arr[0] += g_922A[b].f_10;
            }
        }
    }
    if (g_922A[b].f_22 & 0x40)
        aflags = aflags | 0x10;
    if (str <= 0)
        return;
    def = FUN_9A587(b, atype, aflags3, aflags, kind);
    if (aflags & 0x4000)
        tohitdef--;
    if (FUN_9EFE3(b) == 1 && FUN_9EFE3(a) == 0 && g_9274->f_1556 != 0) {
        if (FUN_9F046(g_922A[b].f_44, g_922A[b].f_46))
            def += 3;
        else
            def++;
    }
    for (i = 0; i < n; i++) {
        if (!(g_922A[b].f_18 & 0x20)) {
            if ((aflags & 0x800) && (g_922A[b].f_0B == 0x12 || g_922A[b].f_0B == 0x14)) {
                t = -4;
                if (g_9EC2[g_922A[b].f_30].f_17 & 0x20)
                    t -= 5;
                if (FUN_98FCB(g_922A[b], t, 3) > 0)
                    arr[2] += g_922A[b].f_10;
            }
            if ((aflags & 0x80) && !(g_922A[b].f_18 & 2)) {
                t = -FUN_02CC8(g_922A[a].f_15);
                if (aflags2 & 0x80)
                    t--;
                if (FUN_98FCB(g_922A[b], t, 0) > 0)
                    arr[2] += g_922A[b].f_10;
            }
            if ((aflags & 0x200) && !(g_922A[b].f_18 & 0x40)) {
                t = -FUN_02CC8(g_922A[a].f_15);
                if (aflags2 & 0x200)
                    t -= 3;
                if (FUN_98FCB(g_922A[b], t, 4) > 0)
                    arr[0] += g_922A[b].f_10;
            }
            if ((aflags & 8) && !(g_922A[b].f_18 & 0x40)) {
                t = -FUN_02CC8(g_922A[a].f_15);
                j = FUN_98FCB(g_922A[b], t, 4);
                arr[1] += j;
                if (g)
                    FUN_7FCBA(a, j, 1);
            }
            if (aflags & 0x20) {
                if (FUN_98FCB(g_922A[b], 0, 2) > 0)
                    arr[2] += g_922A[b].f_10;
            }
        }
        if (aflags & 0x10) {
            dmg = (aflags2 & 0x10) ? str / 2 : str;
        } else {
            dmg += FUN_98F60(str, tohit);
            if ((g_922A[b].f_35 == g_C586 && g_922E[0x1C] > 0 && !(g_922A[b].f_18 & 8)) ||
                (g_922A[b].f_35 == g_C584 && g_922E[0x1D] > 0 && !(g_922A[b].f_18 & 8))) {
                for (k = 0; k < dmg; k++) {
                    if (FUN_0FFA8(10) == 10)
                        dmg--;
                }
            }
            dmg -= FUN_98F9D(def, tohitdef);
            if (flags & 0x80000000L)
                dmg -= 2;
            if (dmg < 0)
                dmg = 0;
        }
        if ((g_922A[a].f_1E & 4) && !(g_922A[b].f_18 & 0x80)) {
            for (j = 0; j < g_922A[a].f_42; j++) {
                if (FUN_98FCB(g_922A[b], 0, -1) > 0) {
                    if ((g_922A[a].f_1C & 0x80) && !(g_922A[b].f_18 & 0x20))
                        arr[1]++;
                    else
                        arr[0]++;
                }
            }
        }
        total = 0;
        for (j = 0; j < 3; j++)
            total += arr[j];
        total += carry;
        while (g_922A[b].f_10 <= dmg + total) {
            dmg -= g_922A[b].f_10;
            if (dmg < 0) {
                if ((g_922A[a].f_1C & 0x80) && !(g_922A[b].f_18 & 0x20))
                    out[1] += g_922A[b].f_10 + dmg;
                else
                    out[0] += g_922A[b].f_10 + dmg;
                total += dmg;
                dmg = 0;
            } else {
                if ((g_922A[a].f_1C & 0x80) && !(g_922A[b].f_18 & 0x20))
                    out[1] += g_922A[b].f_10;
                else
                    out[0] += g_922A[b].f_10;
                if (!(aflags & 0x10)) {
                    dmg -= FUN_98F9D(def, tohitdef);
                    if (flags & 0x80000000L)
                        dmg -= 2;
                }
                if (dmg < 0)
                    dmg = 0;
            }
        }
        if ((g_922A[a].f_1C & 0x80) && !(g_922A[b].f_18 & 0x20))
            out[1] += dmg;
        else
            out[0] += dmg;
        carry = total + dmg;
        dmg = 0;
        v1c = 0;
        for (j = 0; j < 3; j++) {
            out[j] += arr[j];
            arr[j] = 0;
        }
    }
}
int far FUN_9A587(int a, int b, int c, int d, int e)
{
    long flags;
    int r, v;

    v = 0;
    flags = g_9EC2[g_922A[a].f_30].f_18 | g_922A[a].f_3A | g_922A[a].f_2C;
    r = g_922A[a].f_05;
    if ((c & g_922A[a].f_18) & 8)
        c = c ^ 8;
    if (c & 8)
        return 0;
    if ((g_922A[a].f_1C & 2) > 0 && b)
        r += 2;
    if ((g_922A[a].f_18 & c) && b)
        v = 2;
    if ((c & g_922A[a].f_18) & 0x100)
        v = 1;
    if ((g_922A[a].f_18 & 0x20) && e > -1 && b)
        v = 2;
    if (e == 2 || e == 4) {
        if (flags & 0x02000000L)
            r += 3;
        if (((g_9EC2[g_922A[a].f_30].f_18 & 0x40000000L) ||
             (g_922A[a].f_3A & 0x40000000L)) && b)
            v = 2;
    }
    if ((e == 2 || e == 0) && b) {
        if (flags & 0x400)
            r += 10;
        else if (flags & 0x200)
            r += 3;
    }
    if (d & 1)
        r = r / 2;
    if (v == 1 && r < 10)
        r = 10;
    if (v == 2)
        return 50;
    return r;
}
int far FUN_9A79E(int a, int b)
{
    int r;

    r = -1;
    switch (a) {
    case 0:
        if (g_922A[b].f_0B < 15)
            r = -1;
        else if (g_922A[b].f_0B == 15)
            r = 5;
        else
            r = g_922A[b].f_0B - 16;
        break;
    case 10:
    none:
        r = -1;
        break;
    case 11: goto none;
    case 20: goto none;
    case 21: goto none;
    case 22: goto none;
    case 30: goto two;
    case 31: goto two;
    case 32:
        r = 1;
        break;
    case 33: goto two;
    case 34: goto zero;
    case 35: goto zero;
    case 36: goto two;
    case 37: goto zero;
    case 38: goto zero;
    case 100: goto none;
    case 101: goto two;
    case 102: goto two;
    case 103:
    zero:
        r = 0;
        break;
    case 104:
    two:
        r = 2;
        break;
    case 105:
        r = 4;
        break;
    }
    return r;
}

void far FUN_9A8AB(int a)
{
    int i, p;
    int v2, v4;

    if (((signed char far *)g_9274)[0x1584] > 0)
        g_922E[3] = 2;
    if (((signed char far *)g_9274)[0x1593] > 0)
        g_922E[1] = 2;
    for (i = 0; i < g_BD9C; i++) {
        if (g_9ECA[i].f_482[0] > 0 && g_922E[1] != 2) {
            if (i == g_C586)
                g_922E[2] = 3;
            else if (i == g_C584)
                g_922E[3] = 3;
            else {
                g_922E[3] = 3;
                g_922E[2] = 3;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        g_C89E[i] = 0;
        g_C89A[i] = 0;
        g_C896[i] = 0;
    }
    for (i = 0; i < g_C588; i++) {
        v4 = 0;
        if (g_922A[i].f_34 != 0)
            continue;
        if (a == 1 && g_922A[i].f_35 == g_C584)
            g_922A[i].f_05 = g_922A[i].f_05 + 3;
        p = g_922A[i].f_35;
        if ((g_922A[i].f_1A & 0x80) && g_922A[i].f_15 > g_C89E[p])
            g_C89E[p] = g_922A[i].f_15;
        if ((g_922A[i].f_1A & 0x40) && g_922A[i].f_15 > g_C89A[p])
            g_C89A[p] = g_922A[i].f_15;
        if (g_9EC2[g_922A[i].f_30].f_06 < 0)
            continue;
        if (g_9232[p][g_9EC2[g_922A[i].f_30].f_05].f_02 & 0x01000000L) {
            v2 = g_9EC2[g_922A[i].f_30].f_0C + 1;
            if (g_C89A[p] < v2)
                g_C89A[p] = v2;
        }
        if (g_9232[p][g_9EC2[g_922A[i].f_30].f_05].f_02 & 0x02000000L) {
            v2 = (g_9EC2[g_922A[i].f_30].f_0C + 1) * 3 / 2;
            if (g_C89A[p] < v2)
                g_C89A[p] = v2;
        }
        if (g_9232[p][g_9EC2[g_922A[i].f_30].f_05].f_02 & 1L)
            v4 = (g_9EC2[g_922A[i].f_30].f_0C + 1) / 3;
        if (g_9232[p][g_9EC2[g_922A[i].f_30].f_05].f_02 & 2L)
            v4 = (g_9EC2[g_922A[i].f_30].f_0C + 1) / 2;
        if (g_C896[p] < v4)
            g_C896[p] = v4;
    }
    for (i = 0; i < g_BD9C; i++)
        g_C89A[i] += g_C89E[i];
}
int far FUN_9AD04(int a, int b, int x, int y)
{
    int i, sA, sB;
    int arrB[3], arrA[3];
    int r2, r1, flag;

    if (g_922A[a].f_35)
        g_C8B0 = -1;
    if (b != 99) {
        x = g_922A[b].f_44;
        y = g_922A[b].f_46;
        r1 = FUN_876C0(a, b);
        r2 = FUN_9B50C(a, b);
        if (r2 > 1) {
            if (r1 != 0) {
                if (r1 == 1) {
                    if (g_922A[a].f_35 == 0 && g_C432 == 0) {
                        FUN_08C3F("message", 0, g_C7FC, 3, 1, 0x96);
                        FUN_CF622(g_C7FC);
                    }
                    return 0;
                }
                if (r1 == 2) {
                    if (g_922A[a].f_35 == 0 && g_C432 == 0) {
                        FUN_08C3F("message", 0, g_C7FC, 4, 1, 0x96);
                        FUN_CF622(g_C7FC);
                    }
                    return 0;
                }
            } else
                r2 = 1;
        } else {
            if (g_922A[a].f_01 > g_922A[a].f_00 / 2 && FUN_9BB03(a)) {
                if ((g_922A[a].f_02 / 10 == 2 && (g_922A[b].f_18 & 4)) ||
                    (g_922A[a].f_02 / 10 == 3 && (g_922A[b].f_18 & 0x20)))
                    r2 = 0;
                else
                    r2 = 1;
            } else
                r2 = 0;
        }
        if (r1 > 0)
            r2 = 0;
        g_922A[a].f_48 = g_922A[b].f_44;
        g_922A[a].f_4A = g_922A[b].f_46;
        FUN_99292(a, b, arrB, arrA, r2, 1);
        g_922A[b].f_3E = g_922A[b].f_3E + 1;
        sA = 0;
        sB = 0;
        for (i = 0; i < 3; i++) {
            sA += arrA[i];
            sB += arrB[i];
        }
        if (r2 == 1) {
            FUN_86989(a, b, sB, x, y);
            g_922A[a].f_07 = g_922A[a].f_07 - 20;
            if (g_922A[a].f_07 < 0)
                g_922A[a].f_07 = 0;
            if ((g_9EC2[g_922A[a].f_30].f_06 > -1 || (g_922A[a].f_18 & 0x6000)) &&
                g_922A[a].f_02 / 10 == 3) {
                if (g_922A[a].f_40 > 3)
                    g_922A[a].f_40 = g_922A[a].f_40 - 3;
                else
                    g_922A[a].f_40 = 0;
                if (g_922A[a].f_40 < 3) {
                    g_922A[a].f_02 = -1;
                    g_922A[a].f_01 = 0;
                }
            } else {
                g_922A[a].f_03 = g_922A[a].f_03 - 1;
                if (g_922A[a].f_03 <= 0) {
                    g_922A[a].f_02 = -1;
                    g_922A[a].f_01 = 0;
                }
            }
        } else {
            FUN_86E69(a, b, sA, sB, g_922A[b].f_44, g_922A[b].f_46);
            g_922A[a].f_07 = g_922A[a].f_07 - (FUN_9F12D(a) + 1) / 2;
            if (g_922A[a].f_07 < 0)
                g_922A[a].f_07 = 0;
        }
        FUN_87389(b, arrB);
        FUN_87389(a, arrA);
    }
    flag = 0;
    if ((g_922A[a].f_1C & 8) && g_922A[a].f_35 != g_C584 && FUN_9F046(x, y)) {
        if (b == 99) {
            if (FUN_02CC8(g_922A[a].f_44 - x) > 1 || FUN_02CC8(g_922A[a].f_46 - y) > 1) {
                if (FUN_0FFA8(100) <= 25)
                    flag = 1;
                FUN_86989(a, b, sB, x, y);
                g_922A[a].f_07 = g_922A[a].f_07 - 20;
                if (g_9EC2[g_922A[a].f_30].f_06 > -1 && g_922A[a].f_02 / 10 == 3) {
                    if (g_922A[a].f_40 > 3)
                        g_922A[a].f_40 = g_922A[a].f_40 - 3;
                    else
                        g_922A[a].f_40 = 0;
                    if (g_922A[a].f_40 < 5) {
                        g_922A[a].f_02 = -1;
                        g_922A[a].f_01 = 0;
                    }
                } else {
                    g_922A[a].f_03 = g_922A[a].f_03 - 1;
                    if (g_922A[a].f_03 <= 0) {
                        g_922A[a].f_02 = -1;
                        g_922A[a].f_01 = 0;
                    }
                }
            } else {
                if (FUN_0FFA8(100) <= 50)
                    flag = 1;
                FUN_86E69(a, b, sA, sB, x, y);
                g_922A[a].f_07 = g_922A[a].f_07 - (FUN_9F12D(a) + 1) / 2;
            }
        } else {
            if (FUN_02CC8(g_922A[a].f_44 - x) > 1 || FUN_02CC8(g_922A[a].f_46 - y) > 1) {
                if (FUN_0FFA8(100) <= 25)
                    flag = 1;
            } else {
                if (FUN_0FFA8(100) <= 50)
                    flag = 1;
            }
        }
        if (flag)
            g_9274->f_1558[y - 10][x - 5] = 2;
    }
    FUN_1278A();
    FUN_767A0();
    FUN_06DC3();
}

int far FUN_9B50C(int a, int b)
{
    int dx, dy;

    dx = FUN_02CC8(g_922A[a].f_44 - g_922A[b].f_44);
    dy = FUN_02CC8(g_922A[a].f_46 - g_922A[b].f_46);
    if (dx > dy)
        return dx;
    else
        return dy;
}
/* Placeholder. */

int far FUN_9B590(int a, int b, int f)
{
  int v2, v4, r = -100, v8, v10, vc, ve, w28, v12, v14, v16;
  int loc[3];

  if ((g_922A[b].f_16 & 8) && (g_922A[a].f_16 & 8) == 0 && g_922A[a].f_02 == -1)
    return -200;

  v8 = g_922A[b].f_01 > g_922A[b].f_00 ? g_922A[b].f_01 : g_922A[b].f_00;
  v12 = g_922A[a].f_1E;
  v16 = g_922A[a].f_04;

  if (f) {
    v14 = FUN_99150(a, f);
    v12 = v12 | g_922A[a].f_2A;
    v2 = g_922A[a].f_01;
    ve = FUN_9A79E(g_922A[a].f_02, a);
    vc = g_922A[a].f_02;
    v16 += g_922A[a].f_25;
    if (g_922A[a].f_02 / 10 != 3) {
      v10 = FUN_9B50C(a, b) / 3;
      if ((g_922A[a].f_1C & 0x100) && v10 > 0) v10 = 1;
      v16 -= v10;
    }
  } else {
    v14 = FUN_99150(a, f);
    v12 = v12 | g_922A[a].f_28;
    w28 = g_922A[a].f_28;
    v16 += g_922A[a].f_24 - g_922A[b].f_26;
    v2 = g_922A[a].f_00;
    ve = FUN_9A79E(0, a);
    vc = 0;
  }

  v4 = FUN_9A587(b, vc, v14, v12, ve);
  r = v2 - v4;

  if (FUN_9BB03(b))
    r += g_922A[b].f_01 / 3 + 2;

  if ((g_922A[b].f_22 & 2) > 0)
    r -= 10;

  if (g_9274->f_14F2 >= 9 && r > 0 && a < 40 && g_922A[a].f_35 == g_C584 && (g_922A[b].f_1C & 0x400))
    r += 3;
  else if (r > 0 && a < 40 && g_922A[a].f_05 / 2 > v8)
    r -= 10;

  if (g_922A[a].f_43 == b)
    r += 10;

  if ((g_C8B4 & 1) && f == 0 && g_922A[a].f_35 == g_C586 && (g_922A[a].f_16 & 8) == 0
      && (g_922A[a].f_1C & 0x800) == 0 && (g_922A[a].f_16 & 0x10) == 0 && (g_922A[a].f_16 & 0x80) == 0) {
    if (FUN_9F046(g_922A[b].f_44, g_922A[b].f_46) > 0) {
      if (g_922A[b].f_44 != 8 || g_922A[b].f_46 != 12)
        r = -20;
      else
        r += 5;
    }
    if (g_922A[b].f_44 == 6 || g_922A[b].f_44 == 7) {
      if (g_922A[b].f_46 == 11 || g_922A[b].f_46 == 12)
        r = -20;
    }
  }

  if ((g_C8B4 & 2) && f == 0 && g_922A[a].f_35 == g_C586 && (g_922A[a].f_16 & 8) == 0
      && (g_922A[a].f_16 & 0x10) == 0 && (g_922A[a].f_16 & 0x80) == 0
      && FUN_9EFE3(b) == 1 && FUN_9EFE3(a) == 0) {
    FUN_87036(0x60, a, loc, 0);
    if (loc[0] > 1)
      r = -20;
  }

  if (f == 1 && (g_922A[b].f_22 & 0x40))
    r += 20;

  if (f == 0 && FUN_9B50C(a, b) * 2 <= g_922A[a].f_07) {
    if (g_922A[b].f_22 & 0x40)
      r += 20;
    r += 25;
  }

  return r;
}

int far FUN_9BB03(int a)
{
    int r;

    r = 0;
    if (g_922A[a].f_02 > 0 && g_922A[a].f_02 < 100)
        r = 1;
    return r;
}

int far FUN_9BB3E(int a, int b)
{
    int r, i;

    r = 0;
    if (((g_922A[a].f_1A & 0x20) || (g_922A[a].f_3A & 8) || (g_922A[a].f_2C & 8) ||
         (g_9EC2[g_922A[a].f_30].f_18 & 8)) && !(g_922A[b].f_18 & 0x40)) {
        for (i = 0; i < g_922A[b].f_0D; i++) {
            if (FUN_98FCB(g_922A[b], 0, 4) > 0)
                r++;
        }
    }
    return r;
}





