/*
 * FUN_8E039: collects selected flag bits of g_9136[n].f_2E (bit 0x200000 maps to 0x2000000)
 *            and ORs them into p->f_2C.
 * FUN_8E4C4: maps nine flag bits of g_9136[n].f_2E to other bits and ORs them into the word *p.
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
