/* Level of battle unit idx: the highest experience threshold in g_1D74 its f_0E reaches (0..3,
   or 0..8 if f_06 >= 0), capping f_0E there, with owner bonuses; at most 8. */
#include "MOM.H"

int far FUN_9761F(int idx)
{
    int level;
    int i;

    level = g_9EC2[idx].f_0C;
    if (g_9EC2[idx].f_05 < g_912C[201].f_20.w) {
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
        if (g_9EF8[g_9EC2[idx].f_03].f_37 > 0)
            level++;
        if (g_9EF8[g_9EC2[idx].f_03].f_465 > 0 && g_9EC2[idx].f_05 < 0x9a && (g_9EC2[idx].f_17 & 0x20) == 0)
            level++;
    }
    if (level > 8)
        level = 8;
    return level;
}
