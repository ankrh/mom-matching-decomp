/* Level of battle unit idx: the highest experience threshold in g_1D74 its f_0E reaches (0..3,
   or 0..8 if f_06 >= 0), capping f_0E there, with owner bonuses; at most 8. */
struct s_9EC2 {
    char pad0[3];
    char f_03;
    char pad4;
    unsigned char f_05;
    signed char f_06;
    char pad7[0x0C - 7];
    char f_0C;
    char padD;
    int f_0E;
    char pad10[0x17 - 0x10];
    unsigned char f_17;
    long f_18;
    char pad1C[0x20 - 0x1C];
};

struct s_9F2F {
    char f_00;
    char pad1[0x42E - 1];
    char f_42E;
    char pad42F[0x4C8 - 0x42F];
};

struct s_912C {
    char pad0[0x1C64];
    int f_1C64;
};

extern struct s_9EC2 far *g_9EC2;
extern struct s_912C far *g_912C;
extern int g_1D74[];
extern struct s_9F2F g_9F2F[];

int far FUN_9761F(int idx)
{
    int level;
    int i;

    level = g_9EC2[idx].f_0C;
    if (g_9EC2[idx].f_05 < g_912C->f_1C64) {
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
        if (g_9F2F[g_9EC2[idx].f_03].f_00 > 0)
            level++;
        if (g_9F2F[g_9EC2[idx].f_03].f_42E > 0 && g_9EC2[idx].f_05 < 0x9a && (g_9EC2[idx].f_17 & 0x20) == 0)
            level++;
    }
    if (level > 8)
        level = 8;
    return level;
}
