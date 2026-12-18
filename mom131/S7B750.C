/*
   FUN_7B750: counts the units still in play on the g_C586 and g_C584 sides and returns the side that won, or the side that retreats (it sets the field at 0x54 of each of that side's units and marks them retreating), or -1 if the battle goes on.
   FUN_7B8A0: takes the byte at 0x4B0 of the player's g_9EF8 record (the player number counts from 1) and passes its five g_00AA bytes, one at a time, to FUN_173E7 for entries 0xD6-0xDA of g_998C.
   FUN_7B8ED: if the side it is given is g_C58A, passes 0xC6 to FUN_173E7 for entry 1 of g_998C.
   FUN_7B90E: calls FUN_15FD4 on g_998C, then for modes 1-5 calls FUN_15708 on it with (0xE8, 0xE8), followed by FUN_177E5(1), FUN_17867(0x68), FUN_17867(0x28) or FUN_1387D(0xE9); mode 5 calls FUN_15708 with (1, 0xE4) before the (0xE8, 0xE8) call. Built with -a, which word-aligns its jump table.
   FUN_7B9EA: ORs the unit's long flags at 0x3A with the f_18 flags of its g_9EC2 type, clears them and the word at 0x22 if bit 0x8000 or bit 0x40 of 0x1C is set, then sets the field at 0x50 to a value 0-4 picked by the first flag found in a fixed priority order, or -1 if none is set.
   FUN_7BD5E: unless the row it is given is -1, calls FUN_160C6(g_998C, 0xFF), then passes FUN_161A8 the 8-byte g_3062 entry for that row and column g_305E, with 0xFF.
   FUN_7BDA0: sets g_C420 if any unit still in play on the g_C586 side has bit 8 of its f_18 flags set, and g_C41E if one on the g_C584 side does.
   FUN_7BE3B: if the unit has flag 0x8000 (its own long flags at 0x3A ORed with its g_9EC2 type's f_18) or bit 0x40 of 0x1C, sets its field at 0x60 to 4 when its side is g_C584 with g_C420 set, g_C586 with g_C41E set, or g_C436, or when FUN_9B50C gives under 2 for some enemy unit still in play; otherwise to 5.
   FUN_7BFC0: sets the unit's field at 0x60 to 1 if bit 0x40 of its word at 0x22 is set and to 3 if bit 0x80, 0x100 or 0x200 is, then returns 0-6 for the first of bits 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x400 set, 7 for bit 0x1000 with a positive byte at 0x33, or -1.
   FUN_7C12F: if bit 0x200 of the unit's f_18 flags is set, sets its field at 0x62 to 1 and its field at 0x5C to FUN_762FB(unit, 0), else both to 0; the field at 0x5C becomes 1 instead if the f_05 byte of its g_9EC2 type equals the f_20 word of g_912C record 39 or 90.
   FUN_7C1EE: returns -1 unless the unit's byte at 0x00 is positive; then maps its byte at 0x27 to 3 for 2, 2 for 3, 4 for 4, and 0 for anything else.
   FUN_7C256: returns -1 unless the unit's byte at 0x02 is in the tens 10-39; then maps it to 6 for 10, 11, 21 and 22, to 1 for 30-38, and to 5 for anything else (its switch also maps 100 to 8 and 101-103 to 7, which the tens test never lets through).
 */
#include "MOM.H"

int far FUN_7B750(void)
{
    int i;
    int n1;
    int n2;

    n1 = 0;
    n2 = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0) {
            if (g_922A[i].f_35 == g_C586) {
                if (g_922A[i].f_56 == 2) {
                    n2++;
                } else {
                    n1++;
                }
            } else if (g_922A[i].f_35 == g_C584) {
                if (g_922A[i].f_56 == 2) {
                    n1++;
                } else {
                    n2++;
                }
            }
        }
    }
    if (n1 == 0) {
        return g_C584;
    }
    if (n2 == 0) {
        return g_C586;
    }
    if (g_C51C > 50) {
        return g_C584;
    }
    if (g_C434 != 5 && g_C408 == 0 && g_C51C > 1 && FUN_9F7B8(g_C434) == 1) {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_35 == g_C434) {
                g_922A[i].f_54 = 150;
                if (g_922A[i].f_34 == 0) {
                    g_922A[i].f_34 = 2;
                }
            }
        }
        g_924A = 1;
        return g_C436;
    }
    return -1;
}

void far FUN_7B8A0(int player)
{
    int k;
    int i;

    k = g_9EF8[player - 1].f_4B0;
    for (i = 0; i < 5; i++) {
        FUN_173E7(g_998C, i + 0xD6, g_00AA[k][i]);
    }
}

void far FUN_7B8ED(int side)
{
    if (g_C58A == side) {
        FUN_173E7(g_998C, 1, 0xC6);
    }
}

#pragma option -a
void far FUN_7B90E(int mode)
{
    FUN_15FD4(g_998C);
    switch (mode) {
    case 1:
        FUN_15708(g_998C, 0xE8, 0xE8);
        FUN_177E5(g_998C, 1);
        break;
    case 2:
        FUN_15708(g_998C, 0xE8, 0xE8);
        FUN_17867(g_998C, 0x68);
        break;
    case 3:
        FUN_15708(g_998C, 0xE8, 0xE8);
        FUN_17867(g_998C, 0x28);
        break;
    case 4:
        FUN_15708(g_998C, 0xE8, 0xE8);
        FUN_1387D(g_998C, 0xE9);
        break;
    case 5:
        FUN_15708(g_998C, 1, 0xE4);
        FUN_15708(g_998C, 0xE8, 0xE8);
        break;
    }
}

void far FUN_7B9EA(int unit)
{
    unsigned long flags;
    int flags2;
    int result;

    result = -1;
    flags = g_922A[unit].f_3A | g_9EC2[g_922A[unit].f_30].f_18;
    flags2 = g_922A[unit].f_22;
    if ((flags & 0x8000L) != 0 || (g_922A[unit].f_1C & 0x40) != 0) {
        flags = 0;
        flags2 = 0;
    }
    if (flags != 0 || flags2 != 0) {
        if ((flags & 0x40L) != 0) {
            result = 3;
        } else if ((flags & 0x40000L) != 0) {
            result = 4;
        } else if ((flags & 0x40000000L) != 0) {
            result = 2;
        } else if ((flags & 0x10000000L) != 0) {
            result = 2;
        } else if ((flags2 & 0x800) != 0) {
            result = 4;
        } else if ((flags & 0x10L) != 0) {
            result = 1;
        } else if ((flags & 0x4000000L) != 0) {
            result = 2;
        } else if ((flags & 0x1000L) != 0) {
            result = 3;
        } else if ((flags & 0x80000L) != 0) {
            result = 4;
        } else if ((flags & 0x10000L) != 0) {
            result = 4;
        } else if ((flags & 0x400L) != 0) {
            result = 3;
        } else if ((flags & 0x400000L) != 0) {
            result = 2;
        } else if ((flags & 0x80000000L) != 0) {
            result = 2;
        } else if ((flags & 0x80L) != 0) {
            result = 3;
        } else if ((flags & 0x20000L) != 0) {
            result = 4;
        } else if ((flags & 0x200000L) != 0) {
            result = 0;
        } else if ((flags & 0x20L) != 0) {
            result = 1;
        } else if ((flags & 0x8000000L) != 0) {
            result = 3;
        } else if ((flags & 0x1L) != 0) {
            result = 0;
        } else if ((flags & 0x2L) != 0) {
            result = 4;
        } else if ((flags & 0x4000L) != 0) {
            result = 4;
        } else if ((flags & 0x1000000L) != 0) {
            result = 2;
        } else if ((flags & 0x4L) != 0) {
            result = 1;
        } else if ((flags & 0x20000000L) != 0) {
            result = 2;
        } else if ((flags & 0x100L) != 0) {
            result = 3;
        } else if ((flags & 0x2000L) != 0) {
            result = 2;
        } else if ((flags & 0x8L) != 0) {
            result = 1;
        } else if ((flags & 0x800L) != 0) {
            result = 3;
        } else if ((flags & 0x100000L) != 0) {
            result = 0;
        } else if ((flags & 0x2000000L) != 0) {
            result = 2;
        } else if ((flags & 0x800000L) != 0) {
            result = 2;
        } else if ((flags & 0x200L) != 0) {
            result = 3;
        }
    }
    g_922A[unit].f_50 = result;
}

void far FUN_7BD5E(int row)
{
    if (row != -1) {
        FUN_160C6(g_998C, 0xFF);
        FUN_161A8(g_998C, 0xFF, g_3062[row][g_305E]);
    }
}

void far FUN_7BDA0(void)
{
    int i;

    g_C420 = 0;
    g_C41E = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0) {
            if (g_922A[i].f_35 == g_C586) {
                if ((g_922A[i].f_18 & 8) != 0) {
                    g_C420 = 1;
                }
            } else if (g_922A[i].f_35 == g_C584) {
                if ((g_922A[i].f_18 & 8) != 0) {
                    g_C41E = 1;
                }
            }
        }
    }
}

void far FUN_7BE3B(int unit)
{
    int i;
    unsigned long flags;
    int side;
    int r;
    int found;

    side = g_922A[unit].f_35;
    flags = g_922A[unit].f_3A | g_9EC2[g_922A[unit].f_30].f_18;
    found = 1;
    if ((flags & 0x8000L) != 0 || (g_922A[unit].f_1C & 0x40) != 0) {
        found = 0;
        if (side == g_C584 && g_C420 == 1) {
            found = 1;
            g_922A[unit].f_60 = 4;
        }
        if (side == g_C586 && g_C41E == 1) {
            found = 1;
            g_922A[unit].f_60 = 4;
        }
        if (side == g_C436) {
            found = 1;
            g_922A[unit].f_60 = 4;
        }
        if (found == 0) {
            g_922A[unit].f_60 = 5;
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 != side) {
                    r = FUN_9B50C(unit, i);
                    if (r < 2) {
                        found = 1;
                        g_922A[unit].f_60 = 4;
                    }
                }
            }
        }
    }
}

int far FUN_7BFC0(int unit)
{
    if ((g_922A[unit].f_22 & 0x40) != 0) {
        g_922A[unit].f_60 = 1;
    }
    if ((g_922A[unit].f_22 & 0x80) != 0 || (g_922A[unit].f_22 & 0x100) != 0 ||
        (g_922A[unit].f_22 & 0x200) != 0) {
        g_922A[unit].f_60 = 3;
    }
    if ((g_922A[unit].f_22 & 0x1) != 0) {
        return 0;
    }
    if ((g_922A[unit].f_22 & 0x2) != 0) {
        return 1;
    }
    if ((g_922A[unit].f_22 & 0x4) != 0) {
        return 2;
    }
    if ((g_922A[unit].f_22 & 0x8) != 0) {
        return 3;
    }
    if ((g_922A[unit].f_22 & 0x10) != 0) {
        return 4;
    }
    if ((g_922A[unit].f_22 & 0x20) != 0) {
        return 5;
    }
    if ((g_922A[unit].f_22 & 0x400) != 0) {
        return 6;
    }
    if ((g_922A[unit].f_22 & 0x1000) != 0 && g_922A[unit].f_33 > 0) {
        return 7;
    }
    return -1;
}

void far FUN_7C12F(int unit)
{
    int flag;
    int value;

    flag = 0;
    value = 0;
    if ((g_922A[unit].f_18 & 0x200) != 0) {
        flag = 1;
        value = ((int (far *)(int, int))FUN_762FB)(unit, 0);
    }
    if (g_9EC2[g_922A[unit].f_30].f_05 == g_912C[39].f_20.w ||
        g_9EC2[g_922A[unit].f_30].f_05 == g_912C[90].f_20.w) {
        value = 1;
    }
    g_922A[unit].f_5C = value;
    g_922A[unit].f_62 = flag;
}

int far FUN_7C1EE(int unit)
{
    int kind;
    int result;

    result = -1;
    if (g_922A[unit].f_00 > 0) {
        kind = g_922A[unit].f_27;
        if (kind > 0) {
            switch (kind) {
            case 2:
                result = 3;
                break;
            case 3:
                result = 2;
                break;
            case 4:
                result = 4;
                break;
            default:
                result = 0;
                break;
            }
        } else {
            result = 0;
        }
    }
    return result;
}

int far FUN_7C256(int unit)
{
    int result;
    int kind;

    result = -1;
    kind = g_922A[unit].f_02;
    if (kind != -1) {
        if (kind / 10 == 1 || kind / 10 == 2 || kind / 10 == 3) {
            switch (kind) {
            case 100:
                result = 8;
                break;
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
                result = 1;
                break;
            case 101:
            case 102:
            case 103:
                result = 7;
                break;
            case 10:
            case 11:
            case 21:
            case 22:
                result = 6;
                break;
            default:
                result = 5;
                break;
            }
        }
    }
    return result;
}
