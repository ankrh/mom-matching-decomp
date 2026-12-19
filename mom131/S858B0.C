/*
   FUN_858B0: picks the mouse cursor for the combat grid square under the pointer (by unit, action mode and target validity) and sets it full-screen.
   FUN_85B59: builds a value from a string of this file's data with g_998E and passes it to FUN_13913 at (0xEE,0xA4), sets up drawing state, draws g_C7FC at (0xF1,0xA8), then refreshes the combat cursor (FUN_858B0).
   FUN_85BF7: picks the combat target mode (g_C8A6) for a spell, then loops on the combat grid until the player picks a valid target square or cancels, explaining invalid targets; returns the target unit, 99 for an empty square, 999 for cancel.
   FUN_86989: aims a unit's spell/missile at a target unit (or square, target 99), picks its figure and caption by the unit's type, starts the animation (FUN_F2BC2), then steps it to 100 in strides by distance, advancing the effect records g_D154, and applies the hit (FUN_9EE85, FUN_9EFB5).
   FUN_86E69: calls FUN_9EE85 on a unit and its target (unless 99), points each one's f_48/f_4A at the other's square (or at x,y for target 99) and sets f_5E, calls FUN_2467B with g_C41A and FUN_9ECB2(unit) when g_BD9E is 1, redraws the combat screen 5 or 1 times (by g_BE7E), then calls FUN_9EFB5 on both and clears f_5E.
   FUN_87036: works out a spell's damage to a unit: zeroes out[0..2], returns 0 if the unit is immune, otherwise rolls each hit's damage (strength, or the spell's f_20) against the unit's defense and resistance, carries it through the unit's f_10 per figure and its f_39 shield, and stores the total in out[0].
   FUN_87389: applies dmg[0..2] to a live unit: adds each to its f_36 tallies (capped at 200), takes whole figures (f_0D) off by total plus f_39 over f_10 and keeps the remainder in f_39, and when no figures are left sets g_C972 by FUN_88470, marks the type f_02 9 if FUN_9F0B2, sets f_34 to 6/5/4 by the largest tally, and calls FUN_7BDA0.
   FUN_876C0: classifies an attack of one unit on another from both units' ability masks (f_3A | f_2C | type f_18): 0 if the defender has bit 0x400000 or f_18 bit 8, 1 if the attacker has bit 0x8000 or f_1C bit 0x40, and 2 when g_9274's f_157A is 1, the defender lacks bit 0x400000, and FUN_9EFE3 is 1 for the attacker and 0 for the defender.
   FUN_87823: deploys a side's units on the combat grid: splits them by FUN_9BB03, moves the highest-f_00 of the second group into the first while the first has fewer than 4, places the first then the second group at fixed start squares (by side, skipping some squares per g_9274's f_1556/f_14F2), and faces each one sideways (f_48/f_4A).
   FUN_87BAA: cycles a unit's f_18 bits 0x1800 (0x800 cleared, 0x1000 becomes 0x800, otherwise 0x800 toggled), calls FUN_97B30 for its side, picks a random empty square (x = 14 - FUN_0FFA8(3) if its side is g_C586, else FUN_0FFA8(3) + 7; y = FUN_0FFA8(3) + 8), and places it there (FUN_75BE4, FUN_AF380).
   FUN_87D2D: returns 0 when g_9274's f_1556 is 1, the unit has none of f_16 bits 8/0x10/0x80 nor f_1C bit 0x800, FUN_9EFE3 is 1 for the other unit and 0 for this one, and the other's square is not (8,12) and passes FUN_9F046; otherwise 1.
   FUN_87E1D: picks a side from g_922E's f_1A/f_1B (g_C584, g_C586, or both as 0x29A); for each of that side's units with f_34 0, lowers f_40 by 5 (to at least 0), and if f_02 / 10 is 3, counts f_03 down and clears f_02 to -1 and f_01 to 0 when f_03 reaches 0 and f_40 < 3; then takes 5 off the side's g_9EF8 f_22E (or off both sides' when it is 0x29A), not going below 0.
   FUN_88041: sets up drawing state (colors 0xB6/0xB1), measures g_C7FC with FUN_0ED06/FUN_0ECA8, draws a box centred at the top of the screen sized to it (FUN_0B89D) with a two-tone border (FUN_0BB1E), and draws g_C7FC inside it (FUN_0E3D1).
   FUN_88174: builds a caption in g_C7FC from a caster's name (a wizard's g_9ECA f_01 for 20 and up, else its hero name from g_9EF8 or its unit type's name from g_01B4) and the spell's name (FUN_08211), then draws it in a two-tone bordered box centred at the top of the screen (FUN_0B89D, FUN_0BB1E, FUN_0CA11).
   FUN_883E4: marks the f_0E slots (0..17) used by combat units with f_34 0 and returns the first free one (no return value if all 18 are taken).
   FUN_88470: counts combat units with f_34 0 on sides g_C586 and g_C584 into two tallies (a g_C586 unit with f_56 2, or a g_C584 unit with f_56 other than 2, counts for g_C586; the rest for g_C584), and returns g_C584 if g_C584's tally is 0, else g_C586 if g_C586's is 0, else -1.
 */
#include "MOM.H"

void far FUN_858B0(void)
{
    int x;
    int i;
    int unit;
    int mx;
    int my;
    int y;
    int margin;

    *g_C522 = 1;
    g_C58A = -1;
    margin = 4;
    mx = FUN_187EA() + margin;
    my = FUN_187F5() + margin;
    g_9282 = 0;
    if (margin + 0xA8 > my) {
        x = FUN_DB9DC(mx, my);
        y = FUN_DBA05(mx, my);
        switch (g_C524[y][x]) {
        case -2:
            if (g_C8A6 < 10)
                *g_C522 = 2;
            else
                *g_C522 = 3;
            break;
        case -1:
            if (g_C8A6 < 10)
                *g_C522 = 2;
            else
                *g_C522 = 3;
            break;
        default:
            g_9282 = 1;
            g_9280 = x;
            g_927E = y;
            g_7080 = (g_7080 + 1) % 3;
            unit = g_C524[y][x];
            g_C58A = unit;
            if (g_922A[unit].f_35 != 0) {
                if (g_C8A6 == 10 || g_C8A6 == 2 || g_C8A6 == 30
                    || (g_C8A6 == 11 && g_922A[unit].f_0B < 15))
                    *g_C522 = 2;
                else
                    *g_C522 = 3;
            } else {
                if (g_C8A6 == 20 || g_C8A6 == 2 || g_C8A6 == 30
                    || (g_C8A6 == 21 && g_922A[unit].f_0B < 15)
                    || (g_C8A6 == 23 && g_9EC2[g_922A[unit].f_30].f_06 > -1))
                    *g_C522 = 2;
                else
                    *g_C522 = 3;
            }
            break;
        }
    }
    if (g_C8A6 == 4 && x < 11)
        *g_C522 = 3;
    if (g_C8A6 == 5 && x > 10)
        *g_C522 = 3;
    if (g_C8A6 == 3) {
        *g_C522 = 3;
        if (FUN_9F046(x, y) != 0)
            *g_C522 = 2;
    }
    if (g_C8A6 == 30) {
        for (i = 0; i < g_D152; i++) {
            if (g_D14E[i].f_00 == x && g_D14E[i].f_02 == y)
                *g_C522 = 2;
        }
    }
    if (*g_C522 == 2)
        *g_C522 = g_C8FC + 9;
    g_C8FC = (g_C8FC + 1) % 5;
    g_C522[1] = 2;
    g_C522[2] = 0;
    g_C522[3] = 0;
    g_C522[4] = 319;
    g_C522[5] = 199;
    FUN_181FC(1, (int)g_C522);
}

void far FUN_85B59(void)
{
    int width;

    FUN_767A0();
    FUN_07CC2(g_998E);
    width = FUN_08283("cmbtfx",0x1C, g_998E);
    FUN_07CF0(g_998E);
    FUN_13913(0xEE, 0xA4, width);
    FUN_0C62F(0xF0);
    FUN_0C701(0xE3);
    FUN_0C54E(0, 0, 0, 0);
    FUN_0C662(1);
    FUN_0E3D1(0xF1, 0xA8, 0x4B, g_C7FC, 0);
    FUN_858B0();
}

int far FUN_85BF7(int spell, int *px, int *py)
{
    int cancel;
    int click;
    int x;
    int y;
    int input;
    int unit;
    int i;
    long mask;
    int j;
    char name[20];
    int done;

    FUN_224B9(0x25, 0x388, 2);
    g_C8FC = 0;
    if (spell == 0) {
        g_C8A6 = 1;
    } else {
        switch (g_912C[spell].f_15) {
        case 4:
        case 12:
        case 13:
        case 14:
        case 22:
        case 23:
            g_C8A6 = 10;
            break;
        case 16:
            g_C8A6 = 11;
            break;
        case 18:
            g_C8A6 = 30;
            break;
        case 1:
            g_C8A6 = 20;
            break;
        case 15:
            g_C8A6 = 21;
            break;
        case 0:
            if (g_C586 == 0)
                g_C8A6 = 4;
            else
                g_C8A6 = 5;
        case 5:
            if (spell == 0x7D)
                g_C8A6 = 20;
            if (spell == 0x89 || spell == 0xC3) {
                if (g_C586 == 0)
                    g_C8A6 = 4;
                else
                    g_C8A6 = 5;
            }
            if (spell == 0x59 || spell == 0x49 || spell == 0x51)
                g_C8A6 = 10;
            if (spell == 1 || spell == 0x0B)
                g_C8A6 = 2;
            if (spell == 0x69)
                g_C8A6 = 1;
            if (spell == 0x52)
                g_C8A6 = 3;
            if (spell == 0xCD)
                g_C8A6 = 23;
            if (spell == 0x2F)
                g_C8A6 = 20;
            break;
        }
    }
    FUN_1E9D3();
    cancel = FUN_1E187(0, 0, 1, 1, 0x13F, 0xA8, &x, &y, -1);
    click = FUN_1DB79(0x107, 0xBA, "", g_C422, "\x1b", -1);
    done = 0;
    while (done == 0) {
        FUN_06637(g_C7FC, "Select a target for a ");
        FUN_08211(name, 0, &g_912C[spell]);
        FUN_065FE(g_C7FC, name);
        FUN_065FE(g_C7FC, " spell.");
        FUN_07246();
        input = FUN_1FC38();
        if (input == click) {
            done = 1;
            unit = 999;
        }
        if (input == cancel) {
            *px = FUN_DB9DC(x + 4, y + 4);
            *py = FUN_DBA05(x + 4, y + 4);
            if (g_C8A6 == 3 && FUN_9F046(*px, *py) != 0) {
                done = 1;
            } else {
                if (g_C8A6 == 30) {
                    for (i = 0; i < g_D152; i++) {
                        if (g_D14E[i].f_00 == *px && g_D14E[i].f_02 == *py)
                            done = 1;
                    }
                }
                unit = g_C524[*py][*px];
                if (unit >= 0) {
                    mask = g_9EC2[g_922A[unit].f_30].f_18 | g_922A[unit].f_2C | g_922A[unit].f_3A;
                    if (g_922A[unit].f_35 != 0) {
                        if (g_C8A6 == 10 || g_C8A6 == 2 || g_C8A6 == 30)
                            done = 1;
                        if (g_C8A6 == 11 && g_922A[unit].f_0B < 15)
                            done = 1;
                        if (spell == 0x49 && g_922A[unit].f_0B < 15) {
                            done = 0;
                            FUN_08C3F("message", 0, g_C7FC, 0x45, 1, 0x96);
                            FUN_08211(name, 0, &g_912C[spell]);
                            FUN_065FE(g_C7FC, name);
                            FUN_CF622(g_C7FC);
                        }
                        if (spell == 0x40 && g_922A[unit].f_0B < 15) {
                            done = 0;
                            FUN_08C3F("message", 0, g_C7FC, 0x45, 1, 0x96);
                            FUN_08211(name, 0, &g_912C[spell]);
                            FUN_065FE(g_C7FC, name);
                            FUN_CF622(g_C7FC);
                        }
                        if (spell == 0x7A && g_922A[unit].f_0B != 0x12 && g_922A[unit].f_0B != 0x14) {
                            done = 0;
                            FUN_08C3F("message", 0, g_C7FC, 0x46, 1, 0x96);
                            FUN_CF622(g_C7FC);
                        }
                        if (spell == 5 && (g_922A[unit].f_1C & 0x800)) {
                            done = 0;
                            FUN_08C3F("message", 0, g_C7FC, 0x47, 1, 0x96);
                            FUN_CF622(g_C7FC);
                        }
                        if (spell == 0x51 && g_922A[unit].f_02 / 10 != 2) {
                            done = 0;
                            FUN_08C3F("message", 0, g_C7FC, 0x48, 1, 0x96);
                            FUN_CF622(g_C7FC);
                        }
                        if (g_912C[spell].f_15 == 13 || g_912C[spell].f_15 == 16
                            || g_912C[spell].f_15 == 14) {
                            if (spell == 5) {
                                if (g_922A[unit].f_33 > 0) {
                                    done = 0;
                                    FUN_08211(name, 0, &g_912C[spell]);
                                    FUN_06637(g_C7FC, "That unit already has ");
                                    FUN_065FE(g_C7FC, name);
                                    FUN_065FE(g_C7FC, " cast on it");
                                    FUN_CF622(g_C7FC);
                                }
                            } else if (g_922A[unit].f_22 & g_912C[spell].f_20.l) {
                                done = 0;
                                FUN_08211(name, 0, &g_912C[spell]);
                                FUN_06637(g_C7FC, "That unit already has ");
                                FUN_065FE(g_C7FC, name);
                                FUN_065FE(g_C7FC, " cast on it");
                                FUN_CF622(g_C7FC);
                            } else {
                                if (g_912C[spell].f_17 == 1 && (g_922A[unit].f_18 & 8)) {
                                    done = 0;
                                    FUN_08C3F("message", 0, g_C7FC, 0x49, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (g_912C[spell].f_17 == 4 && (g_922A[unit].f_18 & 0x40)) {
                                    done = 0;
                                    FUN_CF622("That unit is immune to Death spells");
                                }
                            }
                        }
                    } else {
                        if (g_C8A6 == 20 || g_C8A6 == 2 || g_C8A6 == 30)
                            done = 1;
                        if (g_C8A6 == 21 && g_922A[unit].f_0B < 15)
                            done = 1;
                        if (g_C8A6 == 23 && g_9EC2[g_922A[unit].f_30].f_06 > -1)
                            done = 1;
                        if (spell == 0x7D && (g_922A[unit].f_0B == 0x14
                            || (g_9EC2[g_922A[unit].f_30].f_17 & 0x20))) {
                            done = 0;
                            FUN_08C3F("message", 0, g_C7FC, 0x4A, 1, 0x96);
                            FUN_CF622(g_C7FC);
                        }
                        if (g_912C[spell].f_15 == 1 || g_912C[spell].f_15 == 15) {
                            if (spell == 0x46) {
                                if (g_922A[unit].f_22 & 0x800) {
                                    done = 0;
                                    FUN_08211(name, 0, &g_912C[spell]);
                                    FUN_06637(g_C7FC, "That unit already has ");
                                    FUN_065FE(g_C7FC, name);
                                    FUN_065FE(g_C7FC, " cast on it");
                                    FUN_CF622(g_C7FC);
                                }
                            } else if (mask & g_912C[spell].f_20.l) {
                                done = 0;
                                FUN_08211(name, 0, &g_912C[spell]);
                                FUN_06637(g_C7FC, "That unit already has ");
                                FUN_065FE(g_C7FC, name);
                                FUN_065FE(g_C7FC, " cast on it");
                                FUN_CF622(g_C7FC);
                            } else {
                                if (spell == 0x63 && (g_922A[unit].f_1A & 8)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0xA4 && (g_922A[unit].f_1A & 0x20)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0x83 && (g_922A[unit].f_18 & 8)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0x45 && (g_922A[unit].f_18 & 0x20)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0x8A && (g_922A[unit].f_1C & 4)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0x3E && (g_922A[unit].f_1C & 0x40)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0xB5 && (g_922A[unit].f_1C & 0x800)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0x3F && (g_922A[unit].f_1C & 0x1000)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                                if (spell == 0x1F && (g_922A[unit].f_1C & 0x2000)) {
                                    done = 0;
                                    FUN_08C3F("message.lbx", 0, g_C7FC, 0x5A, 1, 0x96);
                                    FUN_CF622(g_C7FC);
                                }
                            }
                        }
                    }
                } else {
                    if (g_C8A6 == 1 || g_C8A6 == 2) {
                        done = 1;
                        unit = 99;
                    }
                    if (g_C8A6 == 5 && *px < 11) {
                        done = 1;
                        unit = 99;
                        for (j = 0; j < g_C588 && done == 1; j++) {
                            if (g_922A[j].f_34 == 0 && g_922A[j].f_44 == *px
                                && g_922A[j].f_46 == *py) {
                                done = 0;
                                FUN_08C3F("message", 0, g_C7FC, 0x58, 1, 0x96);
                                FUN_CF622(g_C7FC);
                            }
                        }
                    }
                    if (g_C8A6 == 4 && *px >= 11) {
                        done = 1;
                        unit = 99;
                        for (j = 0; j < g_C588 && done == 1; j++) {
                            if (g_922A[j].f_34 == 0 && g_922A[j].f_44 == *px
                                && g_922A[j].f_46 == *py) {
                                done = 0;
                                FUN_08C3F("message", 0, g_C7FC, 0x58, 1, 0x96);
                                FUN_CF622(g_C7FC);
                            }
                        }
                    }
                }
            }
        }
        if (done == 0) {
            FUN_06637(g_C7FC, "Select a target for a ");
            FUN_08211(name, 0, &g_912C[spell]);
            FUN_065FE(g_C7FC, name);
            FUN_065FE(g_C7FC, " spell.");
            FUN_85B59();
            FUN_06DC3();
            FUN_0726C(2);
        }
    }
    FUN_1E9D3();
    FUN_224B9(0x20, 0x318, 2);
    return unit;
}

#pragma option -a
void far FUN_86989(int unit, int target, int arg, int x, int y)
{
    int width;
    int i;
    int j;
    int fig;
    int dist;
    int step;

    if (target != 99) {
        dist = FUN_9B50C(unit, target);
        g_922A[unit].f_48 = g_922A[target].f_44;
        g_922A[unit].f_4A = g_922A[target].f_46;
    } else {
        g_922A[unit].f_48 = x;
        g_922A[unit].f_4A = y;
        step = FUN_02CC8(g_922A[unit].f_44 - x);
        dist = FUN_02CC8(g_922A[unit].f_46 - y);
        if (step > dist)
            dist = step;
    }
    if (dist < 3 || g_BE7E == 0)
        step = 0x31;
    else
        step = 0x21;
    if (g_BD9E == 1) {
        FUN_2467B(g_C41A);
        FUN_07CC2(g_9D20);
    }
    switch (g_922A[unit].f_02) {
    case 10:
        fig = 4;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x0F, g_9D20);
        break;
    case 11:
        fig = 0x0E;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x10, g_9D20);
        break;
    case 20:
        fig = 1;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x11, g_9D20);
        break;
    case 21:
        fig = 5;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x12, g_9D20);
        break;
    case 30:
        fig = 0;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x13, g_9D20);
        break;
    case 31:
        fig = 2;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x14, g_9D20);
        break;
    case 32:
        fig = 3;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x15, g_9D20);
        break;
    case 33:
        fig = 6;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x16, g_9D20);
        break;
    case 34:
        fig = 7;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x17, g_9D20);
        break;
    case 35:
        fig = 9;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x18, g_9D20);
        break;
    case 36:
        fig = 0x0A;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x19, g_9D20);
        break;
    case 37:
    case 38:
        fig = 0x0B;
        if (g_BD9E == 1)
            width = FUN_08283("soundfx", 0x1A, g_9D20);
        break;
    }
    if (g_BD9E == 0)
        width = -1;
    if (target != 99)
        FUN_F2BC2(g_922A[unit].f_0D, g_922A[target].f_0D, g_922A[unit].f_44, g_922A[unit].f_46,
                  g_922A[target].f_44, g_922A[target].f_46, fig);
    else
        FUN_F2BC2(g_922A[unit].f_0D, 1, g_922A[unit].f_44, g_922A[unit].f_46, x, y, fig);
    g_7086 = 0;
    g_7084 = 0;
    if (width != -1)
        FUN_2467B(width);
    for (i = 0; i < 100; i += step) {
        if (i + step > 99) {
            g_7086 = 4;
            g_7084 = 4;
            if (target != 99)
                FUN_9EE85(target, arg);
        } else {
            g_7086 = (g_7086 + 1) % 3;
            g_7084 = (g_7084 + 1) % 3;
        }
        FUN_767A0();
        FUN_06DC3();
        for (j = 0; j < g_D158; j++) {
            g_D154[j].f_0A += step;
            if (g_D154[j].f_0A > 100)
                g_D154[j].f_0A = 100;
        }
    }
    g_D158 = 0;
    if (target != 99)
        FUN_9EFB5(target);
    if (g_BD9E == 1)
        FUN_07CF0(g_9D20);
}

void far FUN_86E69(int unit, int target, int arg, int arg2, int x, int y)
{
    int i;
    int count;
    int width;

    if (g_BE7E == 1)
        count = 5;
    else
        count = 1;
    FUN_9EE85(unit, arg);
    if (target != 99) {
        FUN_9EE85(target, arg2);
        g_922A[target].f_5E = 2;
        g_922A[target].f_48 = g_922A[unit].f_44;
        g_922A[target].f_4A = g_922A[unit].f_46;
        g_922A[unit].f_48 = g_922A[target].f_44;
        g_922A[unit].f_4A = g_922A[target].f_46;
    } else {
        g_922A[unit].f_48 = x;
        g_922A[unit].f_4A = y;
    }
    g_922A[unit].f_5E = 1;
    if (g_BD9E == 1) {
        FUN_2467B(g_C41A);
        FUN_07CC2(g_9D20);
        width = FUN_9ECB2(unit);
        FUN_2467B(width);
    }
    for (i = 0; i < count; i++) {
        FUN_07246();
        FUN_1278A();
        FUN_767A0();
        FUN_06DC3();
        FUN_0726C(2);
    }
    FUN_9EFB5(unit);
    if (target != 99) {
        FUN_9EFB5(target);
        g_922A[target].f_5E = 0;
    }
    g_922A[unit].f_5E = 0;
    if (g_BD9E == 1)
        FUN_07CF0(g_9D20);
}

int far FUN_87036(int spell, int unit, int *out, int strength)
{
    int i;
    int shield;
    int flags;
    int attr;
    int defense;
    int count;
    int n;
    int resist;
    int hits;
    int total;
    long mask;
    int dmg;

    hits = 0;
    dmg = 0;
    mask = g_9EC2[g_922A[unit].f_30].f_18 | g_922A[unit].f_3A | g_922A[unit].f_2C;
    total = 0;
    for (i = 0; i < 3; i++)
        out[i] = 0;
    if (((mask & 0x40000000L) && (g_912C[spell].f_17 == 2 || g_912C[spell].f_17 == 4))
        || (g_922A[unit].f_18 & 0x20))
        return 0;
    shield = g_922A[unit].f_39;
    flags = g_912C[spell].f_20.s.f_22;
    resist = g_922A[unit].f_26;
    if (flags & 0x4000)
        resist--;
    attr = g_912C[spell].f_20.s.f_21;
    count = strength > 0 ? strength : g_912C[spell].f_20.b;
    defense = FUN_9A587(unit, 0x26, attr, flags, g_912C[spell].f_17);
    if (flags & 0x1000) {
        n = g_922A[unit].f_0D;
        flags = flags | 0x2000;
    } else if (flags & 0x8000) {
        n = count;
    } else {
        n = 1;
    }
    if (g_922A[unit].f_22 & 0x40)
        flags = flags | 0x10;
    for (i = 0; i < n; i++) {
        if (flags & 0x10) {
            dmg = count;
        } else {
            dmg += FUN_98F60(count, 0);
            dmg -= FUN_98F9D(defense, resist);
            if (mask & 0x80000000L)
                dmg -= 2;
            if (dmg < 0)
                dmg = 0;
        }
        if (i == 0 && shield >= 0) {
            dmg += shield;
            shield = 0;
        }
        if (shield < 0) {
            shield += dmg;
            if (shield > 0) {
                dmg = shield;
                shield = 0;
            } else {
                dmg = 0;
            }
        }
        if (flags & 0x2000) {
            if (g_922A[unit].f_10 < dmg) {
                hits++;
                dmg = 0;
            }
        } else {
            while (g_922A[unit].f_10 < dmg) {
                hits++;
                dmg -= g_922A[unit].f_10;
                if (!(flags & 0x10)) {
                    dmg -= FUN_98F9D(defense, resist);
                    if (mask & 0x80000000L)
                        dmg -= 2;
                }
            }
            if (dmg < 0)
                dmg = 0;
        }
        total += dmg + g_922A[unit].f_10 * hits;
        dmg = 0;
        hits = 0;
        if (flags & 0x8000)
            count--;
    }
    total = total - g_922A[unit].f_39;
    if (total < 0)
        total = 0;
    *out = total;
}

void far FUN_87389(int unit, int *dmg)
{
    int total;
    int lost;
    int i;

    total = 0;
    for (i = 0; i < 3; i++)
        total += dmg[i];
    if (total <= 0)
        return;
    if (g_922A[unit].f_34 != 0)
        return;
    for (i = 0; i < 3; i++) {
        if (g_922A[unit].f_36[i] + dmg[i] > 200)
            g_922A[unit].f_36[i] = 200;
        else
            g_922A[unit].f_36[i] += dmg[i];
    }
    total += g_922A[unit].f_39;
    if (total > 0) {
        lost = total / g_922A[unit].f_10;
        if (g_922A[unit].f_0D < lost)
            lost = g_922A[unit].f_0D;
        g_922A[unit].f_0D -= lost;
        g_922A[unit].f_39 = total % g_922A[unit].f_10;
    }
    if (g_922A[unit].f_0D > 0)
        return;
    g_922A[unit].f_0D = 0;
    g_C972 = FUN_88470();
    if (FUN_9F0B2(unit) != 0)
        g_9EC2[g_922A[unit].f_30].f_02 = 9;
    if (g_922A[unit].f_36[2] >= g_922A[unit].f_36[1]
        && g_922A[unit].f_36[2] >= g_922A[unit].f_36[0]) {
        g_922A[unit].f_34 = 6;
    } else if (g_922A[unit].f_36[1] > g_922A[unit].f_36[2]
               && g_922A[unit].f_36[1] >= g_922A[unit].f_36[0]) {
        if (g_9EC2[g_922A[unit].f_30].f_02 == 9)
            g_922A[unit].f_34 = 6;
        else
            g_922A[unit].f_34 = 5;
    } else if (g_922A[unit].f_36[0] > g_922A[unit].f_36[2]
               && g_922A[unit].f_36[0] > g_922A[unit].f_36[1]) {
        g_922A[unit].f_34 = 4;
    }
    FUN_7BDA0();
}
int far FUN_876C0(int unit, int other)
{
    long mask;
    long other_mask;
    int result;

    other_mask = g_922A[other].f_3A | g_922A[other].f_2C | g_9EC2[g_922A[other].f_30].f_18;
    mask = g_922A[unit].f_3A | g_922A[unit].f_2C | g_9EC2[g_922A[unit].f_30].f_18;
    result = 0;
    if ((mask & 0x400000L) || (g_922A[unit].f_18 & 8))
        result = 0;
    else if ((other_mask & 0x8000L) || (g_922A[other].f_1C & 0x40))
        result = 1;
    if (g_9274->f_1558[4][1] == 1 && !(mask & 0x400000L) && FUN_9EFE3(other) == 1
        && FUN_9EFE3(unit) == 0)
        result = 2;
    return result;
}

void far FUN_87823(int side)
{
    int cnt1;
    int cnt2;
    int j;
    int best;
    int best_idx;
    int limit;
    int list1[9];
    int list2[9];
    int xs[12];
    int ys[12];
    int i;
    int k;

    FUN_9E979(side);
    if (side == g_C584) {
        xs[0] = 8;
        xs[1] = 8;
        xs[2] = 8;
        xs[3] = 8;
        xs[4] = 7;
        xs[5] = 7;
        xs[6] = 7;
        xs[7] = 7;
        xs[8] = 6;
        xs[9] = 6;
        xs[10] = 6;
        xs[11] = 6;
    } else {
        xs[0] = 14;
        xs[1] = 14;
        xs[2] = 14;
        xs[3] = 14;
        xs[4] = 15;
        xs[5] = 15;
        xs[6] = 15;
        xs[7] = 15;
        xs[8] = 16;
        xs[9] = 16;
        xs[10] = 16;
        xs[11] = 16;
    }
    ys[0] = 12;
    ys[1] = 11;
    ys[2] = 13;
    ys[3] = 10;
    ys[4] = 12;
    ys[5] = 11;
    ys[6] = 13;
    ys[7] = 10;
    ys[8] = 12;
    ys[9] = 11;
    ys[10] = 13;
    ys[11] = 10;
    cnt1 = 0;
    cnt2 = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 == side) {
            if (FUN_9BB03(i) != 0)
                list2[cnt2++] = i;
            else
                list1[cnt1++] = i;
        }
    }
    if (cnt2 > 5) {
        limit = cnt2 - 4;
        for (i = 0; i < limit && cnt1 < 4; i++) {
            best = -1;
            best_idx = -1;
            for (j = 0; j < cnt2; j++) {
                if (g_922A[j].f_00 > best) {
                    best = g_922A[j].f_00;
                    best_idx = j;
                }
            }
            if (cnt1 < 4) {
                list1[cnt1] = list2[best_idx];
                cnt1++;
                FUN_1014C(best_idx, list2, 2, cnt2);
                cnt2--;
            }
        }
    }
    k = 0;
    for (i = 0; i < cnt1; i++) {
        if (g_C584 == side) {
            while (g_9274->f_1556 == 1 && (k == 2 || k == 3))
                k++;
            if (g_9274->f_14F2 != 2 && k == 9)
                k++;
        }
        g_922A[list1[i]].f_44 = xs[k];
        g_922A[list1[i]].f_46 = ys[k];
        k++;
    }
    for (i = 0; i < cnt2; i++) {
        if (g_C584 == side) {
            while (g_9274->f_1556 == 1 && (k == 2 || k == 3))
                k++;
            if (g_9274->f_14F2 != 2 && k == 9)
                k++;
        }
        g_922A[list2[i]].f_44 = xs[k];
        g_922A[list2[i]].f_46 = ys[k];
        k++;
    }
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_35 == side) {
            g_922A[i].f_48 = g_C586 == side ? g_922A[i].f_44 - 1 : g_922A[i].f_44 + 1;
            g_922A[i].f_4A = g_922A[i].f_46;
        }
    }
}

void far FUN_87BAA(int unit)
{
    int mode;
    int y;
    int x;

    mode = g_922A[unit].f_18 & 0x1800;
    if (mode == 0x800) {
        g_922A[unit].f_18 = g_922A[unit].f_18 ^ 0x800;
    } else if (mode == 0x1000) {
        g_922A[unit].f_18 = g_922A[unit].f_18 ^ 0x1000;
        g_922A[unit].f_18 = g_922A[unit].f_18 | 0x800;
    } else {
        g_922A[unit].f_18 = g_922A[unit].f_18 ^ 0x800;
    }
    FUN_97B30(0xA9, g_922A[unit].f_35, 0, 0, 9, 0x7D0);
    do {
        if (g_922A[unit].f_35 == g_C586)
            x = 14 - FUN_0FFA8(3);
        else
            x = FUN_0FFA8(3) + 7;
        y = FUN_0FFA8(3) + 8;
    } while (g_C524[y][x] >= 0);
    FUN_75BE4(g_922A[unit].f_35, g_BD92 - 1, x, y);
    FUN_AF380(g_C588 - 1, x, y, 0, unit);
}

int far FUN_87D2D(int unit, int other)
{
    if (g_9274->f_1556 == 1 && (g_922A[unit].f_16 & 8) == 0 && (g_922A[unit].f_16 & 0x10) == 0
        && (g_922A[unit].f_16 & 0x80) == 0 && (g_922A[unit].f_1C & 0x800) == 0
        && FUN_9EFE3(other) == 1 && FUN_9EFE3(unit) == 0
        && !(g_922A[other].f_44 == 8 && g_922A[other].f_46 == 12)
        && FUN_9F046(g_922A[other].f_44, g_922A[other].f_46) == 1)
        return 0;
    else
        return 1;
}

void far FUN_87E1D(void)
{
    int side;
    int i;

    side = -1;
    if (g_922E[0x1A] > 0) {
        side = g_C584;
        if (g_922E[0x1B] > 0)
            side = 0x29A;
    } else if (g_922E[0x1B] > 0) {
        side = g_C586;
    }
    if (side < 0)
        return;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0 && (g_922A[i].f_35 == side || side == 0x29A)) {
            if (g_922A[i].f_40 >= 5)
                g_922A[i].f_40 = g_922A[i].f_40 - 5;
            else
                g_922A[i].f_40 = 0;
            if (g_922A[i].f_02 / 10 == 3) {
                if (g_922A[i].f_03 > 0)
                    g_922A[i].f_03 = g_922A[i].f_03 - 1;
                if (g_922A[i].f_03 == 0 && g_922A[i].f_40 < 3) {
                    g_922A[i].f_02 = -1;
                    g_922A[i].f_01 = 0;
                }
            }
        }
    }
    if (side < g_BD9C) {
        g_9EF8[side].f_22E -= 5;
        if (g_9EF8[side].f_22E < 0)
            g_9EF8[side].f_22E = 0;
    } else if (side != 5) {
        if (g_C586 < g_BD9C)
            g_9EF8[g_C586].f_22E -= 5;
        if (g_9EF8[g_C586].f_22E < 0)
            g_9EF8[g_C586].f_22E = 0;
        if (g_C584 < g_BD9C)
            g_9EF8[g_C584].f_22E -= 5;
        if (g_9EF8[g_C584].f_22E < 0)
            g_9EF8[g_C584].f_22E = 0;
    }
}

void far FUN_88041(void)
{
    int x1;
    int y1;
    int x2;
    int y2;
    char colors[2];
    int width;
    int height;

    colors[0] = 0xB6;
    colors[1] = 0xB1;
    FUN_0C6BD(0, colors);
    FUN_0C54E(1, 0xF, 0, 0);
    FUN_0C701(0xB6);
    FUN_0C62F(2);
    width = FUN_0ED06(0x96, g_C7FC, 2);
    height = FUN_0ECA8(0x96, g_C7FC, 2);
    x1 = 0xA0 - width / 2 - 5;
    x2 = width / 2 + 0xA8;
    y1 = 5;
    y2 = height + 8;
    FUN_0B89D(x1, y1, x2, y2, 0xF, 8);
    FUN_0BB1E(x1, y1, x1, y2, 0xE6);
    FUN_0BB1E(x1, y1, x2 - 1, y1, 0xE6);
    FUN_0BB1E(x2, y1, x2, y2, 0xED);
    FUN_0BB1E(x1 + 1, y2, x2, y2, 0xED);
    FUN_0E3D1(x1 + 6, 8, 0x96, g_C7FC, 2);
}

void far FUN_88174(int unit, int spell)
{
    int x1;
    int y1;
    int x2;
    int y2;
    char colors[2];
    int width;
    char name[20];

    if (unit >= 20) {
        FUN_06637(g_C7FC, &g_9ECA[unit - 20].f_01[0]);
        FUN_065FE(g_C7FC, " has cast ");
    } else if (g_9EC2[g_922A[unit].f_30].f_06 > -1) {
        FUN_06637(g_C7FC,
                  g_9EF8[g_922A[unit].f_35].f_58[g_9EC2[g_922A[unit].f_30].f_06 - 1].f_0E);
        FUN_065FE(g_C7FC, " has cast ");
    } else {
        FUN_06637(g_C7FC, "The ");
        FUN_065FE(g_C7FC, g_01B4[g_9EC2[g_922A[unit].f_30].f_05 - 1].f_0C);
        if (g_922A[unit].f_13 > 1)
            FUN_065FE(g_C7FC, " have cast ");
        else
            FUN_065FE(g_C7FC, " has cast ");
    }
    FUN_065FE(g_C7FC, spell != 0 ? (FUN_08211(name, 0, &g_912C[spell]), name) : "summon demon");
    colors[0] = 0xB6;
    colors[1] = 0xB1;
    FUN_0C6BD(0, colors);
    FUN_0C54E(1, 0xF, 0, 0);
    FUN_0C701(0xB6);
    FUN_0C62F(2);
    width = FUN_0E26A(g_C7FC);
    x1 = 0xA0 - width / 2 - 5;
    x2 = width / 2 + 0xA5;
    y1 = 5;
    y2 = 0xF;
    FUN_0B89D(x1, y1, x2, y2, 0xF, 8);
    FUN_0BB1E(x1, y1, x1, y2, 0xE6);
    FUN_0BB1E(x1, y1, x2 - 1, y1, 0xE6);
    FUN_0BB1E(x2, y1, x2, y2, 0xED);
    FUN_0BB1E(x1 + 1, y2, x2, y2, 0xED);
    FUN_0CA11(0xA0, 8, g_C7FC);
}

int far FUN_883E4(void)
{
    int used[18];
    int i;

    for (i = 0; i < 18; i++)
        used[i] = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_0E > -1 && g_922A[i].f_34 == 0)
            used[g_922A[i].f_0E] = 1;
    }
    for (i = 0; i < 18; i++) {
        if (used[i] == 0)
            return i;
    }
}

int far FUN_88470(void)
{
    int a;
    int b;
    int i;

    a = 0;
    b = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 0) {
            if (g_922A[i].f_35 == g_C586) {
                if (g_922A[i].f_56 == 2)
                    b++;
                else
                    a++;
            } else if (g_922A[i].f_35 == g_C584) {
                if (g_922A[i].f_56 == 2)
                    a++;
                else
                    b++;
            }
        }
    }
    if (a == 0)
        return g_C584;
    if (b == 0)
        return g_C586;
    return -1;
}

