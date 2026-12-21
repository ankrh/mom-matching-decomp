/*
 * FUN_5C1E0: fills list with the names, g_97F8 words and values of unit unit's level and experience, hero items (g_9ECA slots), g_3E74 and g_3A50 hero abilities with their bonuses, casting skill, ranged attack, to-hit, g_9226 movement and ability flags (g_3B08, g_3B80, g_3BD0, g_3C10, g_3C7A, g_3DDE tables), g_3C68 and status flags, and g_3C9E enchantments, and stores how many in *count.
 * FUN_5DDD5: fills list with the names, g_97F8 words and values of unit type type's abilities (its g_019C flags against the g_3B08, g_3B80, g_3BD0 and g_3C10 tables, with Roman-numeral or g_9226 numbers appended) and of g_9226's g_3C7A entries, and stores how many in *count.
 * FUN_5E5CF: clears five texts, then fills names with item item's g_9136 bonuses ("+n Attack", g_45FD, Defense, Movement (halved), Resistance, Spell Skill, and "-n" g_49DA), its g_912C charges spell ("name x n") and the g_3F64 powers its f_2E flags hold (name and text), at most five, and stores how many in *count.
 */
#include "MOM.H"
void far FUN_5C1E0(int unit, struct s_5DDD5 *list, int *count)
{
    int value;
    int i;
    int owner;
    int slot;
    int item;
    long flags2;
    long flags;
    int type;
    char bits;
    int kind;
    char buf[20];
    char roman[5][5];
    register int n;

    FUN_06637(roman[0], g_4070);
    FUN_06637(roman[1], g_454A);
    FUN_06637(roman[2], g_454C);
    FUN_06637(roman[3], g_454F);
    FUN_06637(roman[4], g_4553);
    type = g_9EC2[unit].f_05;
    *count = 0;
    n = 0;
    if (g_9EC2[unit].f_0C >= 0 && type < 0x9a && (g_9EC2[unit].f_17 & 0x20) == 0) {
        if (g_9EC2[unit].f_06 != -1)
            FUN_06637(list->f_000[n], g_3F52[g_9EC2[unit].f_0C]);
        else
            FUN_06637(list->f_000[n], g_3F46[g_9EC2[unit].f_0C]);
        FUN_065FE(list->f_000[n], g_4556);
        FUN_05CD0(g_9EC2[unit].f_0E, buf, 10);
        FUN_065FE(list->f_000[n], buf);
        FUN_065FE(list->f_000[n], g_4559);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[102 + g_9EC2[unit].f_0C];
        if (g_9EC2[unit].f_06 != -1)
            list->f_5A0[n] = 0x215 + g_9EC2[unit].f_0C;
        else
            list->f_5A0[n] = 0x20F + g_9EC2[unit].f_0C;
        n++;
    }
    if (g_9EC2[unit].f_06 != -1) {
        owner = g_9EC2[unit].f_03;
        slot = g_9EC2[unit].f_06;
        for (i = 0; i < 3; i++) {
            item = g_9ECA[owner].f_76[slot].f_10[i];
            if (item > -1) {
                FUN_08211(list->f_000[n], 0, &g_9136[item]);
                list->f_4B0[n] = -99L;
                list->f_550[n] = g_913E[g_9136[item].f_1E];
                list->f_5A0[n] = item;
            } else {
                FUN_06637(list->f_000[n], g_4070);
                list->f_4B0[n] = -99L;
                list->f_550[n] = g_97F8[g_9ECA[owner].f_76[slot].f_16[i] - 78];
                list->f_5A0[n] = -(g_9ECA[owner].f_76[slot].f_16[i] + 0x240);
            }
            n++;
        }
        for (i = 0; i < 21; i++) {
            if (g_9226->f_2C & g_3E74[i].f_02) {
                FUN_06637(list->f_000[n], g_3E74[i].f_00);
                list->f_4B0[n] = -1L;
                list->f_550[n] = g_97F8[g_3E74[i].f_06 - 69];
                list->f_5A0[n] = g_3E74[i].f_08;
                n++;
            }
        }
        for (i = 0; i < 23; i++) {
            flags = g_9232[owner][type].f_02 & g_3A50[i].f_00;
            if (flags) {
                switch (flags) {
                case 1L:
                    FUN_06637(list->f_000[n], g_455E);
                    value = (g_9EC2[unit].f_0C + 1) / 3;
                    break;
                case 2L:
                    FUN_06637(list->f_000[n], g_455E);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) / 2;
                    break;
                case 8L:
                    FUN_06637(list->f_000[n], g_456B);
                    value = (g_9EC2[unit].f_0C + 1) * 3;
                    break;
                case 16L:
                    FUN_06637(list->f_000[n], g_456B);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 9 / 2;
                    break;
                case 0x40L:
                    FUN_06637(list->f_000[n], g_4575);
                    value = (g_9EC2[unit].f_0C + 1) / 2;
                    break;
                case 0x80L:
                    FUN_06637(list->f_000[n], g_4575);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 4;
                    break;
                case 0x200L:
                    FUN_06637(list->f_000[n], g_4581);
                    value = (g_9EC2[unit].f_0C + 1) * 2;
                    break;
                case 0x400L:
                    FUN_06637(list->f_000[n], g_4581);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 3;
                    break;
                case 0x1000L:
                    FUN_06637(list->f_000[n], g_458C);
                    value = g_9EC2[unit].f_0C + 1;
                    break;
                case 0x2000L:
                    FUN_06637(list->f_000[n], g_458C);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                    break;
                case 0x8000L:
                    FUN_06637(list->f_000[n], g_4599);
                    value = g_9EC2[unit].f_0C + 1;
                    break;
                case 0x10000L:
                    FUN_06637(list->f_000[n], g_4599);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                    break;
                case 0x40000L:
                    FUN_06637(list->f_000[n], g_459F);
                    value = g_9EC2[unit].f_0C + 1;
                    break;
                case 0x80000L:
                    FUN_06637(list->f_000[n], g_459F);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                    break;
                case 0x200000L:
                    FUN_06637(list->f_000[n], g_45AC);
                    FUN_065FE(list->f_000[n], g_45B1);
                    value = (g_9EC2[unit].f_0C + 1) * 3;
                    FUN_05CD0(value, buf, 10);
                    FUN_065FE(list->f_000[n], buf);
                    FUN_065FE(list->f_000[n], g_45B3);
                    value = -1;
                    break;
                case 0x400000L:
                    FUN_06637(list->f_000[n], g_45AC);
                    FUN_065FE(list->f_000[n], g_4569);
                    FUN_065FE(list->f_000[n], g_45B1);
                    value = (g_9EC2[unit].f_0C + 1) * 9 / 2;
                    FUN_05CD0(value, buf, 10);
                    FUN_065FE(list->f_000[n], buf);
                    FUN_065FE(list->f_000[n], g_45B3);
                    value = -1;
                    break;
                case 0x1000000L:
                    FUN_06637(list->f_000[n], g_45B7);
                    value = g_9EC2[unit].f_0C + 1;
                    break;
                case 0x2000000L:
                    FUN_06637(list->f_000[n], g_45B7);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                    break;
                case 0x80000000UL:
                    FUN_06637(list->f_000[n], g_45C4);
                    value = g_9EC2[unit].f_0C + 1;
                    break;
                case 0x04000000L:
                    FUN_06637(list->f_000[n], g_45C4);
                    FUN_065FE(list->f_000[n], g_4569);
                    value = (g_9EC2[unit].f_0C + 1) * 3 / 2;
                    break;
                case 0x08000000L:
                    FUN_06637(list->f_000[n], g_4128);
                    value = -1;
                    break;
                case 0x10000000L:
                    FUN_06637(list->f_000[n], g_45CC);
                    value = -1;
                    break;
                case 0x20000000L:
                    FUN_06637(list->f_000[n], g_45D4);
                    value = -1;
                    break;
                }
                if (g_9EC2[unit].f_0C >= 0 && value > 0) {
                    FUN_05CD0(value, buf, 10);
                    FUN_065FE(list->f_000[n], g_45DA);
                    FUN_065FE(list->f_000[n], buf);
                }
                list->f_4B0[n] = -1L;
                list->f_550[n] = g_97F8[g_3A50[i].f_04];
                list->f_5A0[n] = g_3A50[i].f_06;
                n++;
            }
        }
        if (g_9232[owner][type].f_06 > 0) {
            FUN_06637(list->f_000[n], g_45DD);
            if (g_9EC2[unit].f_0C >= 0) {
                FUN_065FE(list->f_000[n], g_45B1);
                if (g_9226->f_3F > g_9226->f_40) {
                    value = g_9226->f_40;
                    FUN_05CD0(value, buf, 10);
                    FUN_065FE(list->f_000[n], buf);
                    FUN_065FE(list->f_000[n], g_4556);
                    value = g_9226->f_3F;
                    FUN_05CD0(value, buf, 10);
                    FUN_065FE(list->f_000[n], buf);
                    FUN_065FE(list->f_000[n], g_4559 + 3);
                } else {
                    value = g_9226->f_3F;
                    FUN_05CD0(value, buf, 10);
                    FUN_065FE(list->f_000[n], buf);
                }
                FUN_065FE(list->f_000[n], g_45E4);
            }
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[55];
            list->f_5A0[n] = 0x22b;
            n++;
        }
    }
    kind = g_9226->f_02 / 10;
    if (kind == 1 || kind == 2 || kind == 3) {
        if ((kind == 3 && (g_922A[type].f_18 & 0x6000)) ||
            (g_9EC2[unit].f_06 != -1 && g_9232[g_9EC2[unit].f_03][type].f_06 > 0)) {
        } else {
            if (kind == 1)
                FUN_06637(list->f_000[n], g_45E8);
            if (kind == 2) {
                if (g_9226->f_02 == 20)
                    FUN_06637(list->f_000[n], g_45ED);
                else
                    FUN_06637(list->f_000[n], g_45F3);
            }
            if (kind == 3)
                FUN_06637(list->f_000[n], g_41C6);
            value = g_9226->f_03;
            FUN_05CD0(value, buf, 10);
            if (value > 1)
                FUN_065FE(list->f_000[n], g_422C);
            FUN_065FE(list->f_000[n], g_45FA);
            FUN_065FE(list->f_000[n], buf);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[136];
            list->f_5A0[n] = 0x21e;
            n++;
        }
    }
    if (g_9226->f_04 != 0) {
        value = g_9226->f_04;
        FUN_05CD0(value, buf, 10);
        if (value > 0) {
            FUN_06637(list->f_000[n], g_45DA + 1);
            list->f_550[n] = g_97F8[125];
            list->f_5A0[n] = 0x21f;
        } else {
            FUN_06637(list->f_000[n], g_4070);
            list->f_550[n] = g_97F8[126];
            list->f_5A0[n] = 0x220;
        }
        FUN_065FE(list->f_000[n], buf);
        FUN_065FE(list->f_000[n], g_45FD);
        list->f_4B0[n] = -1L;
        n++;
    }
    if (g_9226->f_14 > 0) {
        FUN_06637(list->f_000[n], g_4605);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[0x24];
        list->f_5A0[n] = 0x221;
        n++;
    }
    if (g_9226->f_11 > 1) {
        FUN_06637(list->f_000[n], g_4612);
        value = g_9226->f_11;
        FUN_06637(buf, roman[value]);
        FUN_065FE(list->f_000[n], g_45B1);
        FUN_065FE(list->f_000[n], buf);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[0x25];
        list->f_5A0[n] = 0x222;
        n++;
    }
    if (g_9226->f_16 & 0x80) {
        FUN_06637(list->f_000[n], g_44CB);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_9792;
        list->f_5A0[n] = 0x223;
        n++;
    }
    if (g_9226->f_16 & 0x10) {
        FUN_06637(list->f_000[n], g_461B);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[0];
        list->f_5A0[n] = 0x224;
        n++;
    }
    if ((g_9226->f_16 & 0x20) && (g_9226->f_16 & 0x40)) {
        FUN_06637(list->f_000[n], g_4627);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[20];
        list->f_5A0[n] = 0x225;
        n++;
    } else {
        if (g_9226->f_16 & 0x40) {
            FUN_06637(list->f_000[n], g_4633);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[2];
            list->f_5A0[n] = 0x226;
            n++;
        }
        if (g_9226->f_16 & 0x20) {
            FUN_06637(list->f_000[n], g_463F);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[1];
            list->f_5A0[n] = 0x227;
            n++;
        }
    }
    for (i = 0; i < 15 && n < 0x27; i++) {
        if (g_9226->f_1C & g_3B08[i].f_02) {
            FUN_06637(list->f_000[n], g_3B08[i].f_00);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[g_3B08[i].f_04];
            list->f_5A0[n] = g_3B08[i].f_06;
            n++;
        }
    }
    if (g_019C[type].f_1A & 0x1800) {
        FUN_06637(list->f_000[n], g_4648);
        value = 0;
        if (g_019C[type].f_1A & 0x1000)
            value = 2;
        if (g_019C[type].f_1A & 0x800)
            value++;
        FUN_05CD0(value, buf, 10);
        FUN_065FE(list->f_000[n], g_45B1);
        FUN_065FE(list->f_000[n], buf);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[139];
        list->f_5A0[n] = 0x228;
        n++;
    }
    if (g_019C[type].f_1A & 0x6000) {
        FUN_06637(list->f_000[n], g_45DD);
        FUN_065FE(list->f_000[n], g_45B1);
        if (g_9226->f_3F > g_9226->f_40) {
            value = g_9226->f_40;
            FUN_05CD0(value, buf, 10);
            FUN_065FE(list->f_000[n], buf);
            FUN_065FE(list->f_000[n], g_4556);
            value = g_9226->f_3F;
            FUN_05CD0(value, buf, 10);
            FUN_065FE(list->f_000[n], buf);
            FUN_065FE(list->f_000[n], g_4559 + 3);
        } else {
            value = g_9226->f_3F;
            FUN_05CD0(value, buf, 10);
            FUN_065FE(list->f_000[n], buf);
        }
        FUN_065FE(list->f_000[n], g_45E4);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[55];
        list->f_5A0[n] = 0x22b;
        n++;
    }
    for (i = 0; i < 10 && n < 0x27; i++) {
        if (g_019C[type].f_1A & g_3B80[i].f_02) {
            FUN_06637(list->f_000[n], g_3B80[i].f_00);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[g_3B80[i].f_04];
            list->f_5A0[n] = g_3B80[i].f_06;
            n++;
        }
    }
    for (i = 0; i < 8 && n < 0x27; i++) {
        if (g_3BD0[i].f_02 & (signed char)g_9226->f_1A) {
            FUN_06637(list->f_000[n], g_3BD0[i].f_00);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[g_3BD0[i].f_04];
            list->f_5A0[n] = g_3BD0[i].f_06;
            n++;
        }
    }
    for (i = 0; i < 11 && n < 0x27; i++) {
        if (g_9226->f_1E & g_3C10[i].f_02) {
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
            list->f_4B0[n] = -1L;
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
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[g_3C7A[i].f_03];
            list->f_5A0[n] = g_3C7A[i].f_04;
            n++;
            if (g_3C7A[i].f_02 == 0x68) {
                FUN_06637(list->f_000[n], g_3C7A[i + 1].f_00);
                value = g_9226->f_15;
                FUN_05CD0(value, buf, 10);
                FUN_065FE(list->f_000[n], g_45B1);
                FUN_065FE(list->f_000[n], buf);
                list->f_4B0[n] = -1L;
                list->f_550[n] = g_97F8[g_3C7A[i + 1].f_03];
                list->f_5A0[n] = g_3C7A[i + 1].f_04;
                n++;
                FUN_06637(list->f_000[n], g_3C7A[i - 1].f_00);
                value = g_9226->f_15;
                FUN_05CD0(value, buf, 10);
                FUN_065FE(list->f_000[n], g_45B1);
                FUN_065FE(list->f_000[n], buf);
                list->f_4B0[n] = -1L;
                list->f_550[n] = g_97F8[g_3C7A[i - 1].f_03];
                list->f_5A0[n] = g_3C7A[i - 1].f_04;
                n++;
            }
        }
    }
    for (i = 0; i < 15 && n < 0x27; i++) {
        if ((long)g_9226->f_22 & g_3DDE[i].f_02) {
            FUN_06637(list->f_000[n], g_3DDE[i].f_00);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[g_3DDE[i].f_06];
            list->f_5A0[n] = g_3DDE[i].f_08;
            n++;
        }
    }
    bits = g_9EC2[unit].f_17;
    for (i = 0; i < 3 && n < 0x27; i++) {
        if (g_3C68[i].f_02 & bits) {
            FUN_06637(list->f_000[n], g_3C68[i].f_00);
            list->f_4B0[n] = -1L;
            list->f_550[n] = g_97F8[g_3C68[i].f_03];
            list->f_5A0[n] = g_3C68[i].f_04;
            n++;
        }
    }
    bits = g_9EC2[unit].f_17;
    if (bits & 0x20) {
        FUN_06637(list->f_000[n], g_40B4);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[120];
        list->f_5A0[n] = 0x229;
        n++;
    }
    bits = g_9EC2[unit].f_17;
    if (bits & 0xC0) {
        FUN_06637(list->f_000[n], g_4656);
        list->f_4B0[n] = -1L;
        list->f_550[n] = g_97F8[115];
        list->f_5A0[n] = 0x22a;
        n++;
    }
    flags2 = g_9EC2[unit].f_18;
    for (i = 0; i < 32 && n < 0x27; i++) {
        if (flags2 & g_3C9E[i].f_02) {
            FUN_06637(list->f_000[n], g_3C9E[i].f_00);
            list->f_4B0[n] = g_3C9E[i].f_02;
            list->f_550[n] = g_97F8[g_3C9E[i].f_06];
            list->f_5A0[n] = g_3C9E[i].f_08;
            n++;
        }
    }
    *count = n;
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

void far FUN_5E5CF(int item, register char (*names)[20], char (*texts)[40], int *count)
{
    int i;
    char buf[30];
    register int n;

    *count = 0;
    n = 0;
    for (i = 0; i < 5; i++)
        FUN_06637(texts[i], g_4070);
    if (g_9136[item].f_24 > 0) {
        FUN_06637(names[n], g_45DB);
        FUN_05CD0(g_9136[item].f_24, buf, 10);
        FUN_065FE(names[n], buf);
        FUN_065FE(names[n], g_49A4);
        n++;
    }
    if (g_9136[item].f_25 > 0 && n < 5) {
        FUN_06637(names[n], g_45DB);
        FUN_05CD0(g_9136[item].f_25, buf, 10);
        FUN_065FE(names[n], buf);
        FUN_065FE(names[n], g_45FD);
        n++;
    }
    if (g_9136[item].f_26 > 0 && n < 5) {
        FUN_06637(names[n], g_45DB);
        FUN_05CD0(g_9136[item].f_26, buf, 10);
        FUN_065FE(names[n], buf);
        FUN_065FE(names[n], g_49AC);
        n++;
    }
    if (g_9136[item].f_27 > 0 && n < 5) {
        FUN_06637(names[n], g_45DB);
        FUN_05CD0(g_9136[item].f_27 / 2, buf, 10);
        FUN_065FE(names[n], buf);
        FUN_065FE(names[n], g_49B5);
        n++;
    }
    if (g_9136[item].f_28 > 0 && n < 5) {
        FUN_06637(names[n], g_45DB);
        FUN_05CD0(g_9136[item].f_28, buf, 10);
        FUN_065FE(names[n], buf);
        FUN_065FE(names[n], g_49BF);
        n++;
    }
    if (g_9136[item].f_29 > 0 && n < 5) {
        FUN_06637(names[n], g_45DB);
        FUN_05CD0(g_9136[item].f_29, buf, 10);
        FUN_065FE(names[n], buf);
        FUN_065FE(names[n], g_49CB);
        n++;
    }
    if (g_9136[item].f_2A > 0 && n < 5) {
        FUN_06637(names[n], g_49D8);
        FUN_05CD0(g_9136[item].f_2A, buf, 10);
        FUN_065FE(names[n], buf);
        FUN_065FE(names[n], g_49DA);
        n++;
    }
    if (g_9136[item].f_2B > 0 && n < 5) {
        FUN_08211(buf, 0, &g_912C[g_9136[item].f_2B]);
        FUN_06637(names[n], buf);
        FUN_065FE(names[n], g_45FA);
        FUN_05CD0(g_9136[item].f_2C, buf, 10);
        FUN_065FE(names[n], g_45B1);
        FUN_065FE(names[n], buf);
        n++;
    }
    for (i = 0; i < 32 && n < 5; i++) {
        if (g_9136[item].f_2E & g_3F64[i].f_4) {
            FUN_06637(names[n], g_3F64[i].f_0);
            FUN_06637(texts[n], g_3F64[i].f_2);
            n++;
        }
    }
    if (n > 5)
        n = 5;
    *count = n;
}

