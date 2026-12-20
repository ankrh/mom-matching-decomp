/*
   FUN_61AD4 draws a unit image and an icon selected from its flags.
 */
#include "MOM.H"
void far FUN_616D0()
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6179D(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_617FC(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_619C5(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_61A99(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_61AD4(int p1, int p2)
{
    unsigned long flags;
    int category;
    FUN_13BBB(((int *)0x913E)[g_9136[p1].f_1E], g_998C);
    FUN_13176(19, 19, p2);
    FUN_15438(2, 2, p2, g_998C);
    flags = g_9136[p1].f_2E;
    category = -1;
    if (flags != 0) {
    if (flags & 0x4000UL) category = 4;
    else if (flags & 0x800000UL) category = 4;
    else if (flags & 0x800UL) category = 0;
    else if (flags & 0x400000UL) category = 2;
    else if (flags & 0x4000000UL) category = 2;
    else if (flags & 0x40UL) category = 3;
    else if (flags & 0x8000UL) category = 4;
    else if (flags & 0x20UL) category = 1;
    else if (flags & 0x10000000UL) category = 2;
    else if (flags & 0x80000000UL) category = 2;
    else if (flags & 1UL) category = 0;
    else if (flags & 4UL) category = 0;
    else if (flags & 0x10UL) category = 0;
    else if (flags & 0x1000000UL) category = 1;
    else if (flags & 0x400UL) category = 3;
    else if (flags & 0x80000UL) category = 4;
    else if (flags & 0x40000000UL) category = 2;
    else if (flags & 0x20000000UL) category = 3;
    else if (flags & 0x20000UL) category = 4;
    else if (flags & 0x80UL) category = 3;
    else if (flags & 2UL) category = 4;
    else if (flags & 0x8000000UL) category = 3;
    else if (flags & 0x200000UL) category = 2;
    else if (flags & 0x10000UL) category = 1;
    else if (flags & 0x100000UL) category = 0;
    else if (flags & 8UL) category = 1;
    else if (flags & 0x200UL) category = 3;
    else if (flags & 0x1000UL) category = 3;
    else if (flags & 0x40000UL) category = 4;
    else if (flags & 8UL) category = 1;
    else if (flags & 0x2000000UL) category = 2;
    else if (flags & 0x2000UL) category = 2;
    else if (flags & 0x100UL) category = 3;
    }
    if (category != -1) {
        FUN_15FEC(p2, 255);
        FUN_161A8(p2, 255, g_3062[category][g_C2F0]);
    }
}

void far FUN_61E5C(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

