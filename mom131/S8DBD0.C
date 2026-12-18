/*
 * FUN_8E039: collects selected flag bits of g_9136[n].f_2E (bit 0x200000 maps to 0x2000000)
 *            and ORs them into p->f_2C.
 * FUN_8E4C4: maps nine flag bits of g_9136[n].f_2E to other bits and ORs them into the word *p.
 * FUN_8E668: returns a value for g_9EC2[n] from g_019C's base, its flag bits, level and
 *            g_9232 ability bits, plus a quarter (at least 1) when g_9EF8[owner].f_469 > 0.
 * FUN_8E850: like FUN_8E668 for the battle unit p (its g_9EC2 entry p->f_30), also using p's
 *            flags, g_9EF8[p->f_35].f_465 and p->f_32, and adds its flag bonuses to p->f_68.
 */
#include "MOM.H"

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
    if (g_9EF8[g_9EC2[n].f_03].f_469 > 0) {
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
    if (g_9EF8[p->f_35].f_465 > 0 && !(g_019C[g_9EC2[n].f_05].f_1E & 1)) level++;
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
    if (g_9EF8[g_9EC2[n].f_03].f_469 > 0) {
        extra = value / 4;
        if (extra < 1) extra = 1;
        value += extra;
    }
    value += p->f_32;
    p->f_68 += p->f_32;
    return value;
}
