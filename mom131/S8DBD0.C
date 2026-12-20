/*
 * FUN_8DBD0: applies the three g_9136 items of g_9EC2[unit]'s g_9ECA f_76 slot to the battle unit p
 *            (stat bonuses, flag bits via FUN_8E039/FUN_8E4C4) and returns p->f_2C, or 0 with no entry.
 * FUN_8E039: collects selected flag bits of g_9136[n].f_2E (bit 0x200000 maps to 0x2000000)
 *            and ORs them into p->f_2C.
 * FUN_8E4C4: maps nine flag bits of g_9136[n].f_2E to other bits and ORs them into the word *p.
 * FUN_8E668: returns a value for g_9EC2[n] from g_019C's base, its flag bits, level and
 *            g_9232 ability bits, plus a quarter (at least 1) when g_9ECA[owner].f_482[21] > 0.
 * FUN_8E850: like FUN_8E668 for the battle unit p (its g_9EC2 entry p->f_30), also using p's
 *            flags, g_9ECA[p->f_35].f_482[17] and p->f_32, and adds its flag bonuses to p->f_68.
 * FUN_8EAB9: sets up the battle unit p for g_9EC2[n]: copies g_019C's base, clears its state,
 *            rebuilds its stats (FUN_8EDFD) and takes f_41 from its g_9ECA f_76 slot's g_9136 f_2C.
 * FUN_8EDFD: rebuilds the battle unit p's stats from g_019C's base for its g_9EC2 entry, applies
 *            level, ability, f_17 and flag bonuses, then sets f_07 and f_10 (via FUN_8E668).
 * FUN_8F310: applies the long flag bits and the byte flag bits to the battle unit p, setting
 *            its status bits and raising its stats (f_00..f_06 and their copies f_64..f_67).
 * FUN_8F881: raises the battle unit p's stats f_00, f_01 and f_04..f_06 by the level of
 *            g_9EC2[n] (at least 3 with flag bit 0x1000000), on one table when f_06 > -1, another otherwise.
 * FUN_8FB42: applies the g_9232[owner][type] ability bits of g_9EC2[n] to the battle unit p,
 *            raising its stats by the level, clearing f_0A and setting f_3F from g_9232's f_06.
 * FUN_8FF09: applies modifiers (+2 when g_C7C2 suits p->f_0B, g_C896/g_C89A/g_C89E by owner,
 *            g_922E effects and p->f_22 flag penalties) to the battle unit p's stats, then FUN_8F310 and f_10.
 * FUN_90B8E: sets up g_9226 for g_9EC2[n] (FUN_8EAB9) and returns 1 if its flags (f_18 | f_2C)
 *            share a bit with g_912C[m].f_20, else 0.
 */
#include "MOM.H"

long far FUN_8DBD0(int unit, struct s_922A far *p)
{
    long flags;
    int owner;
    int slot;
    register int n;
    register int i;

    p->f_2C = 0;
    p->f_28 = 0;
    p->f_2A = 0;
    owner = g_9EC2[unit].f_03;
    slot = g_9EC2[unit].f_06;
    if (slot == -1) return 0;
    flags = 0;
    for (i = 0; i < 3; i++) {
        if (g_9ECA[owner].f_76[slot].f_10[i] == -1) continue;
        n = g_9ECA[owner].f_76[slot].f_10[i];
        FUN_8E039(n, p);
        if (g_9136[n].f_21 == 7) p->f_1C = p->f_1C | 2;
        if (p->f_3F > 0) p->f_3F += g_9136[n].f_29;
        p->f_05 += g_9136[n].f_26;
        p->f_66 += g_9136[n].f_26;
        p->f_07 += g_9136[n].f_27;
        p->f_06 += g_9136[n].f_28;
        p->f_67 += g_9136[n].f_28;
        if (g_9136[n].f_21 <= 2 || g_9136[n].f_21 == 6) {
            p->f_00 += g_9136[n].f_24;
            p->f_64 += g_9136[n].f_24;
            p->f_24 += g_9136[n].f_25;
            if (((long)g_9136[n].f_2E & 0x100000L) > 0) {
                p->f_00 = p->f_00 + 3;
                p->f_64 = p->f_64 + 3;
            }
            if (((long)g_9136[n].f_2E & 0x8000000L) > 0) {
                p->f_00 = p->f_00 + 1;
                p->f_64 = p->f_64 + 1;
            }
            FUN_8E4C4(&p->f_28, n);
        }
        if ((g_9136[n].f_21 == 3 && p->f_02 / 10 == 2) ||
            (g_9136[n].f_21 == 4 && p->f_02 / 10 == 3) ||
            (g_9136[n].f_21 == 5 && p->f_02 / 10 == 3) ||
            (g_9136[n].f_21 == 2 && p->f_02 == 100) ||
            g_9136[n].f_21 == 6) {
            p->f_01 += g_9136[n].f_24;
            p->f_65 += g_9136[n].f_24;
            p->f_25 += g_9136[n].f_25;
            if (((long)g_9136[n].f_2E & 0x100000L) > 0) {
                p->f_01 = p->f_01 + 3;
                p->f_65 = p->f_65 + 3;
            }
            if (((long)g_9136[n].f_2E & 0x8000000L) > 0 && g_9136[n].f_21 == 2 && p->f_02 == 100) {
                p->f_01 = p->f_01 + 1;
                p->f_65 = p->f_65 + 1;
            }
            FUN_8E4C4(&p->f_2A, n);
        }
    }
    flags = flags | p->f_2C;
    return flags;
}
void far FUN_8E039(int n, struct s_922A far *p)
{
    long flags;

    flags = 0;
    if (((long)g_9136[n].f_2E & 0x8L) > 0) flags = flags | 0x8L;
    if (((long)g_9136[n].f_2E & 0x20L) > 0) flags = flags | 0x20L;
    if (((long)g_9136[n].f_2E & 0x40L) > 0) flags = flags | 0x40L;
    if (((long)g_9136[n].f_2E & 0x80L) > 0) flags = flags | 0x80L;
    if (((long)g_9136[n].f_2E & 0x100L) > 0) flags = flags | 0x100L;
    if (((long)g_9136[n].f_2E & 0x200L) > 0) flags = flags | 0x200L;
    if (((long)g_9136[n].f_2E & 0x400L) > 0) flags = flags | 0x400L;
    if (((long)g_9136[n].f_2E & 0x2000L) > 0) flags = flags | 0x2000L;
    if (((long)g_9136[n].f_2E & 0x8000L) > 0) flags = flags | 0x8000L;
    if (((long)g_9136[n].f_2E & 0x20000L) > 0) flags = flags | 0x20000L;
    if (((long)g_9136[n].f_2E & 0x40000L) > 0) flags = flags | 0x40000L;
    if (((long)g_9136[n].f_2E & 0x2L) > 0) flags = flags | 0x2L;
    if (((long)g_9136[n].f_2E & 0x80000L) > 0) flags = flags | 0x80000L;
    if (((long)g_9136[n].f_2E & 0x400000L) > 0) flags = flags | 0x400000L;
    if (((long)g_9136[n].f_2E & 0x2000000L) > 0) flags = flags | 0x2000000L;
    if (((long)g_9136[n].f_2E & 0x4000000L) > 0) flags = flags | 0x4000000L;
    if (((long)g_9136[n].f_2E & 0x10000000L) > 0) flags = flags | 0x10000000L;
    if (((long)g_9136[n].f_2E & 0x40000000L) > 0) flags = flags | 0x40000000L;
    if (((long)g_9136[n].f_2E & 0x80000000L) > 0) flags = flags | 0x80000000L;
    if (((long)g_9136[n].f_2E & 0x200000L) > 0) flags = flags | 0x2000000L;
    p->f_2C = p->f_2C | flags;
}

void far FUN_8E4C4(int far *p, int n)
{
    int flags;

    flags = *p;
    if (((long)g_9136[n].f_2E & 0x1L) > 0) flags = flags | 0x8;
    if (((long)g_9136[n].f_2E & 0x4L) > 0) flags = flags | 0x1;
    if (((long)g_9136[n].f_2E & 0x10L) > 0) flags = flags | 0x20;
    if (((long)g_9136[n].f_2E & 0x800L) > 0) flags = flags | 0x10;
    if (((long)g_9136[n].f_2E & 0x10000L) > 0) flags = flags | 0x200;
    if (((long)g_9136[n].f_2E & 0x1000000L) > 0) flags = flags | 0x400;
    if (((long)g_9136[n].f_2E & 0x200000L) > 0) flags = flags | 0x800;
    if (((long)g_9136[n].f_2E & 0x800000L) > 0) flags = flags | 0x40;
    if (((long)g_9136[n].f_2E & 0x1000L) > 0) flags = flags | 0x80;
    *p = flags;
}

int far FUN_8E668(int n)
{
    int extra;
    int level;
    int value;

    level = g_9EC2[n].f_0C;
    if ((g_9EC2[n].f_18 & 0x1000000L) && level < 3) level = 3;
    value = g_019C[g_9EC2[n].f_05].f_12;
    if (g_9EC2[n].f_18 & 0x10L) value++;
    if (g_9EC2[n].f_18 & 0x4000000L) value += 3;
    if (g_9EC2[n].f_06 > -1) {
        if (level > 0) value++;
        if (g_9232[g_9EC2[n].f_03][g_9EC2[n].f_05].f_02 & 0x1000L) value += level + 1;
        if (g_9232[g_9EC2[n].f_03][g_9EC2[n].f_05].f_02 & 0x2000L) value += (level + 1) * 3 / 2;
        if (level > 1) value++;
        if (level > 3) value++;
    }
    if (level > 2) value++;
    if (level > 4) value++;
    if (level > 5) value++;
    if (level > 6) value++;
    if (level > 7) value++;
    if (g_9ECA[g_9EC2[n].f_03].f_482[21] > 0) {
        extra = value / 4;
        if (extra < 1) extra = 1;
        value += extra;
    }
    return value;
}

int far FUN_8E850(struct s_922A far *p)
{
    int n;
    long flags;
    int level;
    int extra;
    int value;

    n = p->f_30;
    level = g_9EC2[n].f_0C;
    flags = g_9EC2[n].f_18 | p->f_3A | p->f_2C;
    if ((flags & 0x1000000L) && level < 3) level = 3;
    if (g_9ECA[p->f_35].f_482[17] > 0 && !(g_019C[g_9EC2[n].f_05].f_1E & 1)) level++;
    value = g_019C[g_9EC2[n].f_05].f_12;
    if (flags & 0x10L) {
        value++;
        p->f_68 = p->f_68 + 1;
    }
    if (flags & 0x4000000L) {
        value += 3;
        p->f_68 += 3;
    }
    if (g_9EC2[n].f_06 > -1) {
        if (level > 0) value++;
        if (g_9232[g_9EC2[n].f_03][g_9EC2[n].f_05].f_02 & 0x1000L) value += level + 1;
        if (g_9232[g_9EC2[n].f_03][g_9EC2[n].f_05].f_02 & 0x2000L) value += (level + 1) * 3 / 2;
        if (level > 1) value++;
        if (level > 3) value++;
    }
    if (level > 2) value++;
    if (level > 4) value++;
    if (level > 5) value++;
    if (level > 6) value++;
    if (level > 7) value++;
    if (g_9ECA[g_9EC2[n].f_03].f_482[21] > 0) {
        extra = value / 4;
        if (extra < 1) extra = 1;
        value += extra;
    }
    value += p->f_32;
    p->f_68 += p->f_32;
    return value;
}

void far FUN_8EAB9(int n, struct s_922A far *p)
{
    int value;
    int i;

    FUN_10336(p, &g_019C[g_9EC2[n].f_05].f_02, 0x24);
    p->f_22 = 0;
    p->f_24 = 0;
    p->f_25 = 0;
    p->f_04 = 0;
    p->f_26 = 0;
    p->f_27 = 0;
    p->f_28 = 0;
    p->f_2A = 0;
    p->f_2C = 0;
    p->f_32 = 0;
    p->f_30 = n;
    p->f_33 = 0;
    p->f_64 = 0;
    p->f_65 = 0;
    p->f_66 = 0;
    p->f_67 = 0;
    p->f_68 = 0;
    p->f_69 = 0;
    p->f_6A = 0;
    p->f_6B = 0;
    p->f_6C = 0;
    p->f_0E = -1;
    p->f_34 = 0;
    p->f_35 = g_9EC2[n].f_03;
    for (i = 0; i < 3; i++) p->f_36[i] = 0;
    p->f_3A = 0;
    p->f_3E = 0;
    p->f_3F = 0;
    p->f_41 = 0;
    p->f_43 = -1;
    p->f_42 = 0;
    p->f_0A = FUN_961F3(n);
    if (p->f_1E & 4) {
        p->f_42 = p->f_15;
        if (p->f_02 != 0x68) p->f_15 = 0;
    }
    FUN_8EDFD(p);
    p->f_40 = p->f_3F;
    p->f_36[0] = g_9EC2[n].f_11;
    p->f_39 = g_9EC2[n].f_11 % p->f_10;
    p->f_0D = p->f_13 - g_9EC2[n].f_11 / p->f_10;
    p->f_4E = 0;
    p->f_56 = 0;
    p->f_58 = 0;
    p->f_5A = 0;
    p->f_5A = 0;
    p->f_5E = 0;
    p->f_50 = 0;
    p->f_4C = 0;
    p->f_52 = 0;
    p->f_54 = 0;
    p->f_5C = 0;
    p->f_60 = 0;
    p->f_62 = 0;
    if (g_9EC2[n].f_06 > -1) {
        if (g_9ECA[g_9EC2[n].f_03].f_76[g_9EC2[n].f_06].f_10[0] > -1) {
            value = g_9136[g_9ECA[g_9EC2[n].f_03].f_76[g_9EC2[n].f_06].f_10[0]].f_2C;
        } else {
            value = 0;
        }
        if (value > 0) p->f_41 = value;
    }
}
void far FUN_8EDFD(struct s_922A far *p)
{
    int found;
    long flags;
    unsigned char flags2;
    int bonus;
    int n;
    int i;

    n = p->f_30;
    flags2 = g_9EC2[n].f_17;
    p->f_04 = g_019C[g_9EC2[p->f_30].f_05].f_06;
    p->f_24 = 0;
    p->f_25 = 0;
    p->f_26 = 0;
    p->f_64 = 0;
    p->f_65 = 0;
    p->f_66 = 0;
    p->f_67 = 0;
    p->f_68 = 0;
    p->f_69 = 0;
    p->f_6A = 0;
    p->f_6B = 0;
    p->f_6C = 0;
    p->f_06 = g_019C[g_9EC2[n].f_05].f_08;
    p->f_05 = g_019C[g_9EC2[n].f_05].f_07;
    p->f_00 = g_019C[g_9EC2[n].f_05].f_02;
    p->f_01 = g_019C[g_9EC2[n].f_05].f_03;
    if (p->f_18 & 0x4000) p->f_3F = 0x28;
    if (p->f_18 & 0x2000) p->f_3F = 0x14;
    FUN_8F881(n, p);
    if (p->f_18 & 0x400) {
        p->f_04 = p->f_04 + 1;
        p->f_26 = p->f_26 + 1;
        p->f_06 = p->f_06 + 1;
        p->f_67 = p->f_67 + 1;
    }
    if (g_9EC2[n].f_06 > -1) {
        if (p->f_27 == 0) p->f_27 = 1;
        FUN_8FB42(n, p);
        FUN_8DBD0(n, p);
    }
    flags = g_9EC2[n].f_18 | p->f_2C;
    bonus = (char)g_9EC2[n].f_17 & 3;
    if (bonus > 0) {
        if (p->f_00 > 0) {
            p->f_00 = bonus + p->f_00 - 1;
            p->f_64 = bonus + p->f_64 - 1;
            p->f_24 = p->f_24 + 1;
        }
        if (p->f_02 / 10 == 2 || p->f_02 / 10 == 1 || p->f_02 == 100) {
            p->f_01 = bonus + p->f_01 - 1;
            p->f_65 = bonus + p->f_65 - 1;
            p->f_25 = p->f_25 + 1;
        }
        p->f_05 = bonus + p->f_05 - 1;
        p->f_66 = bonus + p->f_66 - 1;
        p->f_27 = bonus + 1;
    }
    found = 0;
    for (i = 0; i < g_BD9C; i++) {
        if (g_9ECA[0].f_482[10] > 0) found = 1;
    }
    if (found == 1 && p->f_0B == 0x12) {
        if (p->f_01 > 0) {
            p->f_01 = p->f_01 + 2;
            p->f_65 = p->f_65 + 2;
        }
        if (p->f_00 > 0) {
            p->f_00 = p->f_00 + 2;
            p->f_64 = p->f_64 + 2;
        }
    }
    if ((g_9ECA[g_9EC2[n].f_03].f_482[19] > 0 && !(p->f_1C & 1) && (flags2 & 0x20) == 0) || (flags & 0x800000L)) {
        p->f_3A = p->f_3A | 0x800000L;
        p->f_24 = p->f_24 + 1;
        if (p->f_02 == 100 || p->f_02 / 10 == 1 || p->f_02 / 10 == 2) p->f_25 = p->f_25 + 1;
        if (p->f_27 == 0) p->f_27 = 1;
    }
    if (((p->f_1C & 1) || p->f_0B > 0x0D) && p->f_27 == 0) p->f_27 = 1;
    if (p->f_1C & 0x800) p->f_16 = p->f_16 | 4;
    FUN_8F310(p, flags, flags2);
    p->f_07 = FUN_98494(n);
    flags = g_9EC2[n].f_18 | p->f_2C;
    if (p->f_07 < 3 && (flags & 0x20000L)) p->f_07 = 6;
    p->f_10 = FUN_8E668(n);
}

void far FUN_8F310(struct s_922A far *p, long flags, char flags2)
{
    if (flags & 0x100L) p->f_16 = p->f_16 | 4;
    if (flags & 0x400000L) p->f_18 = p->f_18 | 8;
    if (flags & 0x80000000L) p->f_18 = p->f_18 | 0x100;
    if (flags & 0x20000L) p->f_16 = p->f_16 | 8;
    if (flags & 0x20L) {
        p->f_1C = p->f_1C | 0x800;
        p->f_18 = p->f_18 | 0x100;
        p->f_16 = p->f_16 | 4;
    }
    if (flags2 & 0x20) {
        p->f_0B = 0x14;
        p->f_1C = p->f_1C | 1;
    }
    if (flags & 0x10L) {
        if (p->f_00 > 0) {
            p->f_00 = p->f_00 + 2;
            p->f_64 = p->f_64 + 2;
        }
        if (p->f_02 != -1) {
            p->f_01 = p->f_01 + 1;
            p->f_65 = p->f_65 + 1;
        }
        p->f_05 = p->f_05 + 1;
        p->f_66 = p->f_66 + 1;
        p->f_06 = p->f_06 + 1;
        p->f_67 = p->f_67 + 1;
        p->f_0B = 0x14;
        p->f_1C = p->f_1C | 1;
        p->f_18 = p->f_18 | 0x98;
    }
    if (flags & 0x1000L) {
        p->f_05 = p->f_05 + 5;
        p->f_66 = p->f_66 + 5;
    } else if (flags & 0x800L) {
        p->f_05 = p->f_05 + 1;
        p->f_66 = p->f_66 + 1;
    }
    if (flags & 0x2L) p->f_18 = p->f_18 | 4;
    if (flags & 0x80000L) p->f_18 = p->f_18 | 0x20;
    if (flags & 0x100000L) {
        if (p->f_00 > 0) {
            p->f_00 = p->f_00 + 2;
            p->f_64 = p->f_64 + 2;
        }
        if (p->f_02 == 100 || p->f_02 / 10 == 2) {
            p->f_01 = p->f_01 + 2;
            p->f_65 = p->f_65 + 2;
        }
        if (p->f_27 == 0) p->f_27 = 1;
    }
    if (flags & 0x8000000L) {
        if (p->f_00 > 0) {
            p->f_00 = p->f_00 + 1;
            p->f_64 = p->f_64 + 1;
        }
        if (p->f_02 == 100) {
            p->f_01 = p->f_01 + 1;
            p->f_65 = p->f_65 + 1;
        }
    }
    if (flags & 0x1L) p->f_1A = p->f_1A | 8;
    if (flags & 0x200000L) {
        p->f_28 = p->f_28 | 0x4000;
        if (p->f_02 / 10 == 2 || p->f_02 == 100) p->f_2A = p->f_2A | 0x4000;
        if (p->f_27 == 0) p->f_27 = 1;
    }
    if (flags2 & 4) {
        p->f_05 = p->f_05 + 3;
        p->f_66 = p->f_66 + 3;
        p->f_0B = 0x12;
    }
    if (flags2 & 8) {
        p->f_16 = p->f_16 | 8;
        p->f_0B = 0x12;
    }
    if (flags2 & 0x10) {
        p->f_01 = 2;
        p->f_02 = 0x65;
        p->f_0B = 0x12;
    }
    if (flags & 0x4000000L) {
        if (p->f_00 > 0) {
            p->f_00 = p->f_00 + 3;
            p->f_64 = p->f_64 + 3;
        }
        if (p->f_02 / 10 == 2 || p->f_02 / 10 == 1 || p->f_02 == 100) {
            p->f_01 = p->f_01 + 3;
            p->f_65 = p->f_65 + 3;
        }
        p->f_06 = p->f_06 + 3;
        p->f_67 = p->f_67 + 3;
    }
    if (flags & 0x20000000L) {
        p->f_05 = p->f_05 + 2;
        p->f_66 = p->f_66 + 2;
    }
    if (p->f_0B == 0x14) p->f_18 = p->f_18 | 0x40;
    if (flags & 0x4L) {
        if (p->f_00 > 0) {
            p->f_64 += p->f_00;
            p->f_00 = p->f_00 * 2;
        }
        p->f_6B = p->f_05;
        p->f_05 = -20;
    }
}
void far FUN_8F881(int n, struct s_922A far *p)
{
    int level;

    level = g_9EC2[n].f_0C;
    if (((g_9EC2[n].f_18 & 0x1000000L) || (p->f_3A & 0x1000000L)) && level < 3) level = 3;
    if (g_9EC2[n].f_06 > -1) {
        if (level > 0) {
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
            p->f_05++;
        }
        if (level > 1) {
            p->f_04++;
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
        }
        if (level > 2) {
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
            p->f_05++;
        }
        if (level > 3) {
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
        }
        if (level > 4) {
            p->f_04++;
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
            p->f_05++;
        }
        if (level > 5) {
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
        }
        if (level > 6) {
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
            p->f_05++;
        }
        if (level > 7) {
            p->f_04++;
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
        }
    } else {
        if (level > 0) {
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
        }
        if (level > 1) {
            p->f_06++;
            p->f_05++;
        }
        if (level > 2) {
            p->f_04++;
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
        }
        if (level > 3) {
            p->f_04++;
            p->f_06++;
            p->f_05++;
        }
        if (level > 4) {
            p->f_04++;
            p->f_06++;
            if (p->f_01 > 0) p->f_01++;
            if (p->f_00 > 0) p->f_00++;
        }
    }
}


void far FUN_8FB42(int n, struct s_922A far *p)
{
    int owner;
    int type;

    owner = g_9EC2[n].f_03;
    type = g_9EC2[n].f_05;
    if ((g_9232[owner][type].f_02 & 0x20000000L) || g_9ECA[owner].f_71 > 0) p->f_0A = 0;
    if (g_9232[owner][type].f_02 & 0x80000000L) p->f_05 += g_9EC2[n].f_0C + 1;
    if (g_9232[owner][type].f_02 & 0x4000000L) p->f_05 += (g_9EC2[n].f_0C + 1) * 3 / 2;
    if (g_9232[owner][type].f_02 & 0x40L) p->f_04 += (g_9EC2[n].f_0C + 1) / 2;
    if (g_9232[owner][type].f_02 & 0x80L) p->f_04 += (g_9EC2[n].f_0C + 1) * 3 / 4;
    if (g_9232[owner][type].f_02 & 0x8000L) p->f_00 += g_9EC2[n].f_0C + 1;
    if (g_9232[owner][type].f_02 & 0x10000L) p->f_00 += (g_9EC2[n].f_0C + 1) * 3 / 2;
    if ((g_9232[owner][type].f_02 & 0x40000L) && p->f_02 / 10 == 3) p->f_01 += g_9EC2[n].f_0C + 1;
    if ((g_9232[owner][type].f_02 & 0x80000L) && p->f_02 / 10 == 3) p->f_01 += (g_9EC2[n].f_0C + 1) * 3 / 2;
    if (g_9232[owner][type].f_06 > 0) {
        p->f_3F = (g_9232[owner][type].f_06 + 1) * (g_9EC2[n].f_0C + 1) * 5 / 2;
    } else {
        p->f_3F = 0;
    }
    if (g_9232[owner][type].f_02 & 0x8000000L) {
        p->f_04 = p->f_04 + 1;
        p->f_26 = p->f_26 + 1;
        p->f_06 = p->f_06 + 1;
        p->f_67 = p->f_67 + 1;
    }
}

void far FUN_8FF09(struct s_922A far *p)
{
    int n;
    long flags;
    char flags2;
    int item;
    int i;
    int found;

    n = p->f_30;
    found = 0;
    if (g_C7C2 == 0 && p->f_0B == 0x11) found = 1;
    else if (g_C7C2 == 2 && p->f_0B == 0x12) found = 1;
    else if (g_C7C2 == 1 && p->f_0B == 0x10) found = 1;
    if (found) {
        p->f_00 = p->f_00 + 2;
        p->f_64 = p->f_64 + 2;
        if (p->f_01 > 0) {
            p->f_01 = p->f_01 + 2;
            p->f_65 = p->f_65 + 2;
        }
        p->f_06 = p->f_06 + 2;
        p->f_67 = p->f_67 + 2;
        p->f_05 = p->f_05 + 2;
        p->f_66 = p->f_66 + 2;
    }
    if (p->f_00 > 0 && p->f_0B < 0x0F) {
        p->f_00 = p->f_00 + g_C896[p->f_35];
        p->f_64 = p->f_64 + g_C896[p->f_35];
    }
    if (p->f_01 > 0 && p->f_0B < 0x0F && p->f_02 / 10 != 3) {
        p->f_01 = p->f_01 + g_C896[p->f_35] / 2;
        p->f_65 = p->f_65 + g_C896[p->f_35] / 2;
    }
    if (p->f_00 > 0) {
        p->f_00 = p->f_00 + g_C89E[p->f_35];
        p->f_64 = p->f_64 + g_C89E[p->f_35];
    }
    p->f_06 = p->f_06 + g_C89A[p->f_35];
    p->f_67 = p->f_67 + g_C89A[p->f_35];
    p->f_05 = p->f_05 + g_C89E[p->f_35];
    p->f_66 = p->f_66 + g_C89E[p->f_35];
    if (g_9EC2[n].f_06 > -1) {
        for (i = 0; i < 3; i++) {
            item = g_9ECA[g_9EC2[n].f_03].f_76[g_9EC2[n].f_06].f_10[i];
            if (item > -1 && (g_9136[item].f_2E & 0x4000L)) p->f_22 = p->f_22 | 0x800;
        }
    }
    flags2 = g_9EC2[p->f_30].f_17;
    if ((g_922E[0x0E] == 1 && p->f_35 == g_C586) || (g_922E[0x0F] == 1 && p->f_35 == g_C584)) {
        p->f_04 = p->f_04 + 1;
        p->f_26 = p->f_26 + 1;
        p->f_06 = p->f_06 + 1;
        p->f_67 = p->f_67 + 1;
        if (p->f_00 > 0) {
            p->f_00 = p->f_00 + 2;
            p->f_64 = p->f_64 + 2;
        }
        p->f_06 = p->f_06 + 2;
        p->f_67 = p->f_67 + 2;
        p->f_05 = p->f_05 + 2;
        p->f_66 = p->f_66 + 2;
    } else if ((g_922E[0x0C] == 1 && p->f_35 == g_C586) || (g_922E[0x0D] == 1 && p->f_35 == g_C584)) {
        p->f_04 = p->f_04 + 1;
        p->f_26 = p->f_26 + 1;
        p->f_06 = p->f_06 + 1;
        p->f_67 = p->f_67 + 1;
    }
    if (p->f_0B == 0x13) {
        if (g_922E[0] != 0 || g_922E[1] != 0) {
            if (p->f_00 > 0) {
                p->f_00 = p->f_00 + 1;
                p->f_64 = p->f_64 + 1;
            }
            if (p->f_01 > 0) {
                p->f_01 = p->f_01 + 1;
                p->f_65 = p->f_65 + 1;
            }
            p->f_06 = p->f_06 + 1;
            p->f_67 = p->f_67 + 1;
            p->f_05 = p->f_05 + 1;
            p->f_66 = p->f_66 + 1;
        }
        if (g_922E[2] != 0 || g_922E[3] != 0) {
            p->f_00 = p->f_00 - 1;
            p->f_69 = p->f_69 + 1;
            p->f_01 = p->f_01 - 1;
            p->f_6A = p->f_6A + 1;
            p->f_06 = p->f_06 - 1;
            p->f_6C = p->f_6C + 1;
            p->f_05 = p->f_05 - 1;
            p->f_6B = p->f_6B + 1;
        }
    }
    if (p->f_0B == 0x14) {
        if (g_922E[2] != 0 || g_922E[3] != 0) {
            if (p->f_00 > 0) {
                p->f_00 = p->f_00 + 1;
                p->f_64 = p->f_64 + 1;
            }
            if (p->f_01 > 0) {
                p->f_01 = p->f_01 + 1;
                p->f_65 = p->f_65 + 1;
            }
            p->f_06 = p->f_06 + 1;
            p->f_67 = p->f_67 + 1;
            p->f_05 = p->f_05 + 1;
            p->f_66 = p->f_66 + 1;
        }
        if (g_922E[0] != 0 || g_922E[1] != 0) {
            p->f_00 = p->f_00 - 1;
            p->f_69 = p->f_69 + 1;
            p->f_01 = p->f_01 - 1;
            p->f_6A = p->f_6A + 1;
            p->f_06 = p->f_06 - 1;
            p->f_6C = p->f_6C + 1;
            p->f_05 = p->f_05 - 1;
            p->f_6B = p->f_6B + 1;
        }
    }
    flags = g_9EC2[p->f_30].f_18 | p->f_3A;
    if (((g_922E[0x0A] != 0 && p->f_35 == g_C586) || (g_922E[0x0B] != 0 && p->f_35 != g_C586))
        && !(p->f_1C & 1) && !(flags & 0x100000L)) {
        if (p->f_00 > 0) {
            p->f_00 = p->f_00 + 1;
            p->f_64 = p->f_64 + 1;
        }
        if (p->f_02 / 10 == 2 || p->f_02 == 100) {
            p->f_01 = p->f_01 + 1;
            p->f_65 = p->f_65 + 1;
        }
        if (p->f_27 == 0) p->f_27 = 1;
    }
    if ((g_922E[0x16] != 0 && p->f_35 == g_C586) || (g_922E[0x17] != 0 && p->f_35 != g_C586)) {
        p->f_3A = p->f_3A | 0x8000L;
    }
    if ((g_922E[4] != 0 || g_922E[5] != 0) && p->f_0B != 0x12) p->f_04 = p->f_04 - 2;
    if ((g_922E[6] != 0 && p->f_35 != g_C586) || (g_922E[7] != 0 && p->f_35 == g_C586)) {
        p->f_00 = p->f_00 - 1;
        p->f_01 = p->f_01 - 1;
        p->f_06 = p->f_06 - 2;
        p->f_69 = p->f_69 + 1;
        p->f_6A = p->f_6A + 1;
        p->f_6C = p->f_6C + 2;
        p->f_05 = p->f_05 - 1;
        p->f_6B = p->f_6B + 1;
    }
    if (p->f_22 & 0x400) {
        p->f_04 = p->f_04 - 1;
        p->f_06 = p->f_06 - 1;
        p->f_67 = p->f_67 + 1;
    }
    if (p->f_22 & 1) {
        p->f_04 = p->f_04 - 2;
        p->f_05 = p->f_05 - 1;
        p->f_6B = p->f_6B + 1;
    }
    if (p->f_22 & 0x20) {
        p->f_00 = p->f_00 - 2;
        p->f_69 = p->f_69 + 2;
        if (p->f_02 / 10 == 2 || p->f_02 / 10 == 100) {
            p->f_01 = p->f_01 - 2;
            p->f_6A = p->f_6A + 2;
        }
    }
    if (p->f_22 & 8) {
        p->f_00 = p->f_00 - 5;
        p->f_01 = p->f_01 - 5;
        p->f_06 = p->f_06 - 5;
        p->f_05 = p->f_05 - 5;
        p->f_6B = p->f_6B + 5;
        p->f_69 = p->f_69 + 5;
        p->f_6A = p->f_6A + 5;
        p->f_6C = p->f_6C + 5;
    }
    flags = g_9EC2[p->f_30].f_18;
    flags = (flags ^ p->f_3A) & p->f_3A;
    FUN_8F310(p, flags, flags2);
    if (p->f_22 & 0x80) {
        p->f_69 = p->f_69 + (p->f_00 + 1) / 2;
        p->f_00 = p->f_00 - (p->f_00 + 1) / 2;
    }
    if (p->f_22 & 0x100) {
        p->f_6B = p->f_6B + (p->f_05 + 1) / 2;
        p->f_05 = p->f_05 - (p->f_05 + 1) / 2;
    }
    if (p->f_22 & 0x200) {
        p->f_6C += p->f_06;
        p->f_06 = 0;
    }
    if (p->f_22 & 0x10) {
        if (p->f_00 > 1) {
            p->f_00 = 1;
            p->f_69 = p->f_00 - 1;
        }
        if (p->f_01 > 1) {
            p->f_01 = 1;
            p->f_6A = p->f_01 - 1;
        }
    }
    if (p->f_00 < 0) p->f_00 = 0;
    if (p->f_01 < 0) p->f_01 = 0;
    if (p->f_05 < 0) p->f_05 = 0;
    if ((p->f_22 & 0x1000) && (p->f_16 & 8)) p->f_16 = p->f_16 ^ 8;
    p->f_10 = FUN_8E850(p);
}
int far FUN_90B8E(int n, int m)
{
    long flags;
    int result;

    FUN_8EAB9(n, g_9226);
    flags = g_9EC2[n].f_18 | g_9226->f_2C;
    if (flags & g_912C[m].f_20.l) result = 1;
    else result = 0;
    return result;
}

