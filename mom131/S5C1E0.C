/*
 * FUN_5DDD5: fills list with the names, g_97F8 words and values of unit type type's abilities (its g_019C flags against the g_3B08, g_3B80, g_3BD0 and g_3C10 tables, with Roman-numeral or g_9226 numbers appended) and of g_9226's g_3C7A entries, and stores how many in *count.
 */
#include "MOM.H"
void far FUN_5C1E0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_5DDD5(int type, struct s_5DDD5 *list, int *count)
{
    int i;
    char buf[10];
    int value;
    char roman[5][5];
    int n;

    FUN_06637(roman[0], g_4070);
    FUN_06637(roman[1], g_454A);
    FUN_06637(roman[2], g_454C);
    FUN_06637(roman[3], g_454F);
    FUN_06637(roman[4], g_4553);
    *count = 0;
    n = 0;
    if (g_019C[type].f_16 > 0) {
        FUN_06637(list->f_000[n], g_4605);
        list->f_4B0[n] = -1;
        list->f_550[n] = g_97F8[0x24];
        list->f_5A0[n] = 0x221;
        n++;
    }
    if (g_019C[type].f_13 > 1) {
        FUN_06637(list->f_000[n], g_4612);
        value = g_019C[type].f_13;
        FUN_06637(buf, roman[value]);
        FUN_065FE(list->f_000[n], g_45B1);
        FUN_065FE(list->f_000[n], buf);
        list->f_4B0[n] = -1;
        list->f_550[n] = g_97F8[0x25];
        list->f_5A0[n] = 0x222;
        n++;
    }
    if (g_019C[type].f_18 & 0x10) {
        FUN_06637(list->f_000[n], g_461B);
        list->f_4B0[n] = -1;
        list->f_550[n] = g_97F8[0];
        list->f_5A0[n] = 0x224;
        n++;
    }
    if (g_019C[type].f_18 & 0x20) {
        FUN_06637(list->f_000[n], g_463F);
        list->f_4B0[n] = -1;
        list->f_550[n] = g_97F8[1];
        list->f_5A0[n] = 0x227;
        n++;
    }
    if (g_019C[type].f_18 & 0x40) {
        FUN_06637(list->f_000[n], g_4633);
        list->f_4B0[n] = -1;
        list->f_550[n] = g_97F8[2];
        list->f_5A0[n] = 0x226;
        n++;
    }
    for (i = 0; i < 15; i++) {
        if (g_019C[type].f_1E & g_3B08[i].f_02) {
            FUN_06637(list->f_000[n], g_3B08[i].f_00);
            list->f_4B0[n] = -1;
            list->f_550[n] = g_97F8[g_3B08[i].f_04];
            list->f_5A0[n] = g_3B08[i].f_06;
            n++;
        }
    }
    for (i = 0; i < 10; i++) {
        if (g_019C[type].f_1A & g_3B80[i].f_02) {
            FUN_06637(list->f_000[n], g_3B80[i].f_00);
            list->f_4B0[n] = -1;
            list->f_550[n] = g_97F8[g_3B80[i].f_04];
            list->f_5A0[n] = g_3B80[i].f_06;
            n++;
        }
    }
    for (i = 0; i < 8; i++) {
        if (g_3BD0[i].f_02 & g_019C[type].f_1C) {
            FUN_06637(list->f_000[n], g_3BD0[i].f_00);
            list->f_4B0[n] = -1;
            list->f_550[n] = g_97F8[g_3BD0[i].f_04];
            list->f_5A0[n] = g_3BD0[i].f_06;
            n++;
        }
    }
    for (i = 0; i < 11; i++) {
        if (g_019C[type].f_20 & g_3C10[i].f_02) {
            FUN_06637(list->f_000[n], g_3C10[i].f_00);
            if (g_3C10[i].f_02 == 4) {
                value = g_9226->f_42;
                FUN_05CD0(value, buf, 10);
                FUN_065FE(list->f_000[n], g_45B1);
                FUN_065FE(list->f_000[n], buf);
            }
            if (g_3C10[i].f_02 == 0x80) {
                value = g_9226->f_15;
                FUN_05CD0(value, buf, 10);
                FUN_065FE(list->f_000[n], g_45B1);
                FUN_065FE(list->f_000[n], buf);
            }
            list->f_4B0[n] = -1;
            list->f_550[n] = g_97F8[g_3C10[i].f_04];
            list->f_5A0[n] = g_3C10[i].f_06;
            n++;
        }
    }
    for (i = 0; i < 6 && n < 0x27; i++) {
        if (g_9226->f_02 == g_3C7A[i].f_02) {
            FUN_06637(list->f_000[n], g_3C7A[i].f_00);
            value = g_9226->f_01;
            if (g_3C7A[i].f_02 == 0x67 || g_3C7A[i].f_02 == 0x69) {
                value = g_9226->f_15;
            }
            FUN_05CD0(value, buf, 10);
            FUN_065FE(list->f_000[n], g_45B1);
            FUN_065FE(list->f_000[n], buf);
            list->f_4B0[n] = -1;
            list->f_550[n] = g_97F8[g_3C7A[i].f_03];
            list->f_5A0[n] = g_3C7A[i].f_04;
            n++;
            if (g_3C7A[i].f_02 == 0x68) {
                FUN_06637(list->f_000[n], g_3C7A[i + 1].f_00);
                value = g_9226->f_15;
                FUN_05CD0(value, buf, 10);
                FUN_065FE(list->f_000[n], g_45B1);
                FUN_065FE(list->f_000[n], buf);
                list->f_4B0[n] = -1;
                list->f_550[n] = g_97F8[g_3C7A[i + 1].f_03];
                list->f_5A0[n] = g_3C7A[i + 1].f_04;
                n++;
                FUN_06637(list->f_000[n], g_3C7A[i - 1].f_00);
                value = g_9226->f_15;
                FUN_05CD0(value, buf, 10);
                FUN_065FE(list->f_000[n], g_45B1);
                FUN_065FE(list->f_000[n], buf);
                list->f_4B0[n] = -1;
                list->f_550[n] = g_97F8[g_3C7A[i - 1].f_03];
                list->f_5A0[n] = g_3C7A[i - 1].f_04;
                n++;
            }
        }
    }
    *count = n;
}

void far FUN_5E5CF(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

