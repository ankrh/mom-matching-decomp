/*
 * FUN_6A210: fills a battle unit record from unit type g_019C[type] (0x24 bytes), clears its per-battle flags and sets f_42 from the type's f_17.
 * FUN_6A2A4: allocates buffers g_BFBC and g_C192 and a block from g_998E in g_C1E0.
 * FUN_6A2D5: loads a figure from its numbered FIGURES LBX file into g_C17C.
 * FUN_6A390: copies names for a unit's set flags into a list and returns the count.
 * FUN_6AB74: toggles the specified bits in a g_9EC2 record's f_18.
 */
#include "MOM.H"
void far FUN_6A210(int type, struct s_922A far *p)
{
    FUN_10336(p, &g_019C[type].f_02, 0x24);
    p->f_39 = 0;
    p->f_27 = 0;
    p->f_64 = 0;
    p->f_65 = 0;
    p->f_66 = 0;
    p->f_67 = 0;
    p->f_68 = 0;
    p->f_69 = 0;
    p->f_6A = 0;
    p->f_6B = 0;
    p->f_6C = 0;
    p->f_42 = g_019C[type].f_17;
}

void far FUN_6A2A4(void)
{
    g_BFBC = FUN_07AD2(100);
    g_C192 = (int)FUN_07B09(0x5F0);
    g_C1E0 = FUN_07E1C(g_998E, 30);
}

void far FUN_6A2D5(int p1, int p2)
{
    int item;
    char number[6];
    char name[20];
    register int index;
    if (p2 == 1)
        index = p1;
    else
        index = g_9EC2[p1].f_05;
    FUN_05CD0(index / 15 + 1, number, 10);
    FUN_06637(name, "FIGURE");
    if (index / 15 + 1 < 10)
        FUN_065FE(name, "S");
    FUN_065FE(name, number);
    FUN_065FE(name, ".LBX");
    item = (index % 15) * 8 + 2;
    g_C17C = FUN_08283(name, item, g_998E);
}

void far FUN_6A390(int unit, char **names, int *count)
{
    long flags;
    char flags2;
    register int i, n;
    flags = g_9EC2[unit].f_18;
    n = 0;
    for (i = 0; i < 32; i++) {
        if (flags & g_3C9E[i].f_02) {
            FUN_06637(names[n], g_3C9E[i].f_00);
            n++;
        }
    }
    flags2 = g_9EC2[unit].f_17;
    for (i = 0; i < 3; i++) {
        if (flags2 & g_3C68[i].f_02) {
            FUN_06637(names[n], g_3C68[i].f_00);
            n++;
        }
    }
    *count = n;
}

void far FUN_6A454(int p1, int p2, int p3, int p4)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6A5E2(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_6A7C0(int p1, long p2, char * p3)
{
    "Do you wish to turn off the \002";
    "\001 spell?";
    "  This unit will die if the spell is removed!";
    "  This unit and other units will die if the spell is removed!";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6AB74(int index, long flags)
{
    g_9EC2[index].f_18 = g_9EC2[index].f_18 ^ flags;
}

void far FUN_6ABAE(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_6AEA4(int p1, int * p2, int * p3)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

