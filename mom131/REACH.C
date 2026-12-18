/* FUN_76350(idx, unused): 1 if battle unit idx's f_3A | f_2C | its type's f_18 has bit 0x10000 or
   0x20000, or its type's g_01B4 entry or its f_16 has bit 8; then 0 if its f_22 has 0x1000 or 0x40.
   FUN_7645F(a, d): 1 if FUN_76350(a, 1) is 1, else if FUN_76350(d, 1) is 1 then a's f_02 > 0, else 1. */
struct s_922A {
    char pad0[2];
    signed char f_02;
    char pad3[0x16 - 3];
    unsigned char f_16;
    char pad17[0x22 - 0x17];
    unsigned int f_22;
    char pad24[0x2C - 0x24];
    unsigned long f_2C;
    int f_30;
    char pad32[0x3A - 0x32];
    unsigned long f_3A;
    char pad3E[0x6E - 0x3E];
};

struct s_9EC2 {
    char pad0[5];
    unsigned char f_05;
    char pad6[0x18 - 6];
    unsigned long f_18;
    char pad1C[0x20 - 0x1C];
};

struct s_01B4 {
    unsigned char f_00;
    char pad01[0x24 - 1];
};

extern struct s_922A far *g_922A;
extern struct s_9EC2 far *g_9EC2;
extern struct s_01B4 g_01B4[];

int far FUN_76350(int battle_unit_idx, int unused_arg)
{
    unsigned long f;
    int r = 0;

    f = g_922A[battle_unit_idx].f_3A | g_9EC2[g_922A[battle_unit_idx].f_30].f_18
        | g_922A[battle_unit_idx].f_2C;
    if (f & 0x10000L) r = 1;
    if (f & 0x20000L) r = 1;
    if (g_01B4[g_9EC2[g_922A[battle_unit_idx].f_30].f_05].f_00 & 8) r = 1;
    if (g_922A[battle_unit_idx].f_16 & 8) r = 1;
    if (g_922A[battle_unit_idx].f_22 & 0x1000) r = 0;
    if (g_922A[battle_unit_idx].f_22 & 0x40) r = 0;
    return r;
}

int far FUN_7645F(int attacker_idx, int defender_idx)
{
    int attacker_flying, defender_flying;
    int result = 0;

    attacker_flying = FUN_76350(attacker_idx, 1);
    defender_flying = FUN_76350(defender_idx, 1);
    if (attacker_flying == 1)
        result = 1;
    else if (defender_flying == 1) {
        if (g_922A[attacker_idx].f_02 > 0)
            result = 1;
        else
            result = 0;
    } else
        result = 1;
    return result;
}
