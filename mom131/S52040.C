/*
 * FUN_52040: loads the unit's portrait (a hero picture or a PORTRAIT entry), then runs the unit information screen FUN_5219F for it.
 * FUN_520E4: prepares the unit portrait and displays its information screen with the alternate screen setup.
 * FUN_5219F: displays a unit information screen and handles ability selection and unit dismissal.
 * FUN_529D6: draws the unit information screen and its available buttons.
 * FUN_538A9: draws three components of a unit's upkeep using their combined total.
 * FUN_53E02: selects an output value from the first matching bit in a flag word.
 * FUN_54314: initializes and, when enabled, creates the up and down controls.
 * FUN_54375: resets the screen's control and ability entries to their sentinel values.
 * FUN_543D4: handles list navigation and determines the number of entries to display.
 * FUN_544B9: maps values 2, 3 and 4 to 3, 2 and 4, and all others to zero.
 * FUN_544FB: maps unit type values to an output category.
 * FUN_5458B: initializes unit information state and loads a portrait when the unit has one.
 * FUN_54626: resets the unit information screen's selection state and sets its ability count.
 */
#include "MOM.H"
void far FUN_52040(int x, int y, int a, int b, int c, int d, int mode, int unit)
{
    FUN_3A64E();
    FUN_07CC2(g_998E);
    FUN_6A2A4();
    if (g_9EC2[unit].f_05 > 0x22)
        FUN_6A2D5(unit, 0);
    else
        g_C79E = FUN_08283("PORTRAIT", g_019C[g_9EC2[unit].f_05].f_0E, g_998E);
    g_C176 = 1;
    FUN_5219F(x, y, a, b, c, d, mode, unit);
    FUN_07CF0(g_998E);
    FUN_3A681();
}

void far FUN_520E4(int x, int y, int a, int b, int c, int d, int mode, int unit)
{
    int result;
    register int i = unit;
    FUN_3A64E();
    result = FUN_07D1E(g_998E, 1);
    FUN_07CC2(g_998E);
    FUN_6A2A4();
    g_C176 = 0;
    if (g_9EC2[i].f_05 > 0x22)
        FUN_6A2D5(i, 0);
    else
        g_C79E = FUN_08283("PORTRAIT", g_019C[g_9EC2[i].f_05].f_0E, g_998E);
    FUN_5219F(x, y, a, b, c, d, mode, i);
    FUN_07CF0(g_998E);
    FUN_3A631();
}

void far FUN_5219F(int x, int y, int a, int b, int c, int d, int mode, int unit)
{
    int done, result, input, secondary, flag, count, redraw, selected, key1, key2;
    register int i;
    g_C1E8 = x;
    g_C1E6 = y;
    g_C1E4 = mode;
    g_C1E2 = unit;
    FUN_1E9D3();
    FUN_22515();
    FUN_224B9(0x2f, 0x240, 1);
    FUN_1A147();
    FUN_7B484(mode);
    g_C190 = 0;
    switch (mode) {
    case 1:
    case 2:
        FUN_5C1E0(g_C1E2, g_C192, &g_C190);
        break;
    }
    g_C18C = 0;
    g_C18E = 0;
    g_C178 = 0;
    if (g_9EC2[g_C1E2].f_06 != -1)
        g_C178 = 1;
    if (g_C178 == 1 && g_C190 > 4)
        g_C18E = 1;
    if (g_C190 > 8)
        g_C18E = 1;
    flag = 1;
    if (mode == 2)
        flag = 0;
    FUN_138DC(g_97B8);
    FUN_0F818();
    FUN_0F3BB(0xf4, 0xff);
    FUN_0F29D();
    FUN_1278A();
    FUN_127E3();
    FUN_1291A();
    FUN_1FC82(4);
    g_C17A = 1;
    FUN_1278A();
    FUN_529D6();
    if (g_C176 == 0)
        FUN_D119D(g_C1E8, g_C1E6, g_C1E8 + 0xd9, g_C1E6 + 0xb8,
                  g_C1E8, g_C1E6, g_C1E8 + 0x11a, g_C1E6 + 0xb8,
                  a, b, c, d, 1);
    g_C17A = 0;
    FUN_541D9(g_C192, g_C190, 0);
    done = 0;
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        FUN_54033(g_C1E8 + 8, g_C1E6 + 0x6c, g_C192, g_C190, g_C18C);
        ((void (far *)(int, int, int, int))FUN_0DE88)(4, 4, 0, 0);
        FUN_0C701(0xcb);
        g_C184 = -1000;
        if (mode != 2)
            g_C184 = FUN_1DB79(g_C1E8 + 0xde, g_C1E6 + 0xa2,
                               "Ok", g_9498, "O", -1);
        g_C182 = -1000;
        if (mode == 1)
            g_C182 = FUN_1DB79(g_C1E8 + 0xde, g_C1E6 + 0x8f,
                               "Dismiss", g_9498, "D", -1);
        g_C18A = FUN_1DCC9(g_C1E8, g_C1E6, g_C1E8 + 0xd9,
                           g_C1E6 + 0xb8, "", -1);
        g_C188 = -1000;
        if (mode != 2)
            g_C188 = FUN_1DCC9(g_C1E8 + 0xd5, g_C1E6 + 0x85,
                               g_C1E8 + 0x118, g_C1E6 + 0xb7, "", -1);
        g_C186 = FUN_1DCC9(0, 0, 0x13f, 0xc7, "", -1);
        key1 = FUN_1DF57("\x1b");
        key2 = FUN_1DF57("X");
        FUN_541D9(g_C192, g_C190, 0);
        input = FUN_1FC38();
        secondary = FUN_1BDB9();
        if (input == key2) {}
        FUN_543D4(input, &count);
        for (i = 0; i < 3; i++) {
            if (-g_C1BA[i] == input || -g_C1B4[i] == input) {
                FUN_071FF();
                selected = g_9ECA[g_9EC2[g_C1E2].f_03].f_76[g_9EC2[g_C1E2].f_06].f_10[i];
                if (selected != -1) {
                    FUN_1A147();
                    FUN_616D0(selected, g_C1E8 + 0x10, g_C1E6 + 0x74 + (i + 1) * 17);
                    FUN_22515();
                    FUN_224B9(0x2f, 0x240, 1);
                    FUN_1FC82(2);
                    redraw = 1;
                    FUN_07CF0(g_998E);
                    FUN_07CC2(g_998E);
                    FUN_6A2A4();
                    if (g_9EC2[g_C1E2].f_05 > 0x22)
                        FUN_6A2D5(g_C1E2, 0);
                    else
                        g_C79E = FUN_08283("PORTRAIT", g_019C[g_9EC2[g_C1E2].f_05].f_0E, g_998E);
                    FUN_5C1E0(g_C1E2, g_C192, &g_C190);
                    if (g_C18C >= g_C190)
                        g_C18C -= 8;
                    g_C18E = 0;
                    if (g_C178 == 1 && g_C190 > 4)
                        g_C18E = 1;
                    if (g_C190 > 8)
                        g_C18E = 1;
                    FUN_7B484(mode);
                    FUN_541D9(g_C192, g_C190, 0);
                }
                break;
            }
        }
        for (i = 0; i < count && flag == 1; i++) {
            if (g_C1D0[i] == input || g_C1C0[i] == input) {
                if (g_C194[i] != -1L && g_C194[i] != -99L) {
                FUN_071FF();
                FUN_1A147();
                result = FUN_6A7C0(g_C1E2, g_C194[i], g_BFBC);
                if (result == 1) {
                    done = -1;
                    FUN_46F75(g_BD8C, &g_BD8A, &g_BD88, &g_BD86);
                } else {
                    FUN_22515();
                    FUN_224B9(0x2f, 0x240, 1);
                    redraw = 1;
                    FUN_07CF0(g_998E);
                    FUN_07CC2(g_998E);
                    FUN_6A2A4();
                    if (g_9EC2[g_C1E2].f_05 > 0x22)
                        FUN_6A2D5(g_C1E2, 0);
                    else
                        g_C79E = FUN_08283("PORTRAIT", g_019C[g_9EC2[g_C1E2].f_05].f_0E, g_998E);
                    FUN_8EAB9(g_C1E2, g_9226);
                    FUN_5C1E0(g_C1E2, g_C192, &g_C190);
                    if (g_C18C >= g_C190)
                        g_C18C -= 8;
                    g_C18E = 0;
                    if (g_C178 == 1 && g_C190 > 4)
                        g_C18E = 1;
                    if (g_C190 > 8)
                        g_C18E = 1;
                    FUN_7B484(mode);
                    FUN_541D9(g_C192, g_C190, 0);
                }
                break;
                }
            }
        }
        if (input == g_C182) {
            FUN_071FF();
            if (g_9EC2[g_C1E2].f_06 == -1) {
                FUN_06637(g_BFBC, "Do you wish to disband the unit of \x02");
                FUN_065FE(g_BFBC, g_019C[g_9EC2[g_C1E2].f_05].f_00);
            } else {
                "\x01?";
                FUN_06637(g_BFBC, "Do you wish to dismiss \x02");
                FUN_065FE(g_BFBC, g_9ECA[g_BD8C].f_76[g_9EC2[g_C1E2].f_06].f_02);
            }
            FUN_065FE(g_BFBC, "\x01?");
            FUN_1A147();
            if (FUN_CF300(g_BFBC) == 1) {
                done = 1;
                FUN_45A73(g_C1E2);
                FUN_485E0(g_BD8C);
                FUN_485E9(g_BD8C, &g_BD8A, &g_BD88, g_BD86,
                          g_9EC2[g_C1E2].f_00, g_9EC2[g_C1E2].f_01);
                FUN_4E310();
                FUN_4E3F2();
            }
            FUN_22515();
            FUN_224B9(0x2f, 0x240, 1);
            FUN_7B484(mode);
            FUN_541D9(g_C192, g_C190, 0);
            redraw = 1;
        }
        if (input == g_C186 || input == g_C184 || input == key1) {
            FUN_071FF();
            done = -1;
        }
        if (done == 0 && redraw == 0) {
            FUN_1295D();
            FUN_529D6();
            FUN_06DC3();
            FUN_0726C(1);
        }
        redraw = 0;
    }
    g_9C8E = 3;
    FUN_0B2A7();
    FUN_1E9D3();
    FUN_22515();
    FUN_1A147();
}

void far FUN_529D6()
{
    if (g_C176 == 0)
        FUN_D1503();
    FUN_52AB9(g_C1E8, g_C1E6, g_C1E4, g_C1E2, g_C192, g_C190, g_C1E0);
    if (g_C1E4 != 2) {
        FUN_13D2C(g_9498, 0);
        FUN_13913(g_C1E8 + 0xde, g_C1E6 + 0xa2, g_9498);
        FUN_13D2C(g_9498, 0);
        FUN_13913(g_C1E8 + 0xde, g_C1E6 + 0x8f, g_9498);
    }
    if (g_C18E == 1) {
        FUN_13D2C(g_97B6, 0);
        FUN_13913(g_C1E8 + 0xcc, g_C1E6 + 0x69, g_97B6);
        FUN_13D2C(g_97B4, 0);
        FUN_13913(g_C1E8 + 0xcc, g_C1E6 + 0xa8, g_97B4);
    }
}

void far FUN_52AB9(void)
{
    "Cost";
    "(";
    ")";
    "The";
    "Moves";
    "Heads";
    "Damage";
    "Upkeep";
    "Melee";
    "Range";
    "Armor";
    "Resist";
    "Hits";
    "Maintenance";
    "Allows";
    ".";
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
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_538A9(int x, int y, int unit)
{
    int xpos, ypos, total, base, extra;
    register int i = unit;
    register int bonus;
    if (i > -1) {
        base = FUN_961F3(i);
        extra = FUN_96718(i);
        bonus = 0;
        if (!(g_019C[g_9EC2[i].f_05].f_1E & 1) && g_9EC2[i].f_05 > 0x23)
            bonus = 1;
        if (g_9EC2[i].f_17 & 0x20)
            bonus = 0;
    } else {
        i = FUN_02CC8(i);
        base = g_019C[i].f_0C;
        extra = 0;
        bonus = 1;
    }
    total = base + extra + bonus;
    ypos = y;
    xpos = x;
    FUN_3FA07(&xpos, ypos, total, base, g_94A0[2], g_94E6[2]);
    FUN_3FA07(&xpos, ypos, total, extra, g_94A0[3], g_94E6[3]);
    FUN_3FA07(&xpos, ypos, total, bonus, g_94A0[0], g_94E6[0]);
}

void far FUN_539B1(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_53B82(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_53E02(int flags, register int *out)
{
    int value = 11;
    if (flags & 0) value = 11;
    else if (flags & 1) value = 11;
    else if (flags & 2) value = 13;
    else if (flags & 8) value = 12;
    else if (flags & 4) value = 13;
    else if (flags & 16) value = 11;
    else if (flags & 32) value = 11;
    else if (flags & 64) value = 11;
    else if (flags & 128) value = 11;
    *out = value;
}

void far FUN_53E75(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_54033()
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_541D9()
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_54314(register int x, register int y)
{
    g_C180 = -1000;
    g_C17E = -1000;
    if (g_C18E == 1) {
        g_C180 = FUN_1DB79(x, y, "", g_97B6, "U", -1);
        g_C17E = FUN_1DB79(x, y + 0x3f, "", g_97B4, "D", -1);
    }
}

void far FUN_54375(void)
{
    register int i;
    for (i = 0; i < 8; i++) {
        g_C1D0[i] = -1000;
        g_C1C0[i] = -1000;
        g_C194[i] = -1000L;
    }
    g_C180 = -1000;
    g_C17E = -1000;
    for (i = 0; i < 3; i++) {
        g_C1BA[i] = -1000;
        g_C1B4[i] = -1000;
    }
}

void far FUN_543D4(register int input, register int *count)
{
    if (input == g_C17E) {
        FUN_071FF();
        if (g_C18C == 0 && g_C178 == 1)
            g_C18C += 4;
        else
            g_C18C += 8;
        if (g_C18C >= g_C190)
            g_C18C = 0;
    }
    if (input == g_C180) {
        FUN_071FF();
        if (g_C18C == 0 && g_C178 == 1) {
            g_C18C = ((g_C190 - 4) / 8) * 8 + 4;
            if (g_C18C != 4 && g_C18C == g_C190)
                g_C18C -= 8;
        } else
            g_C18C -= 8;
        if (g_C18C < 0) {
            if (g_C18C == -4 && g_C178 == 1)
                g_C18C = 0;
            else
                g_C18C = (g_C190 / 8) * 8;
        }
    }
    *count = 8;
    if (g_C18C + *count > g_C190)
        *count = g_C190 - g_C18C;
    if (g_C18C == 0 && g_C178 == 1)
        *count = 4;
}

void far FUN_544B9(int value, register int *out)
{
    int v = value;
    if (v > 0) {
        switch (v) {
        case 2: *out = 3; break;
        case 3: *out = 2; break;
        case 4: *out = 4; break;
        default: *out = 0; break;
        }
    } else
        *out = 0;
}

void far FUN_544FB(int value, int *out)
{
      switch (value) {
      case 100: *out = 8; break;
      case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: *out = 1; break;
      case 101: case 102: case 103: *out = 7; break;
      case 10: case 11: case 21: case 22: *out = 6; break;
      default: *out = 5; break;
      }
}

void far FUN_5458B(int unit, int count)
{
    register int i = unit;
    g_C18C = 0;
    g_C18E = 0;
    g_C190 = count;
    g_C178 = 0;
    if (g_9EC2[i].f_06 != -1) {
        g_C178 = 1;
        g_C18C = 4;
        g_C79E = FUN_08283("PORTRAIT", g_019C[g_9EC2[i].f_05].f_0E, g_998E);
    }
    if (g_C178 == 1 && g_C190 > 4)
        g_C18E = 1;
    if (g_C190 > 8)
        g_C18E = 1;
    g_C17A = 0;
}

void far FUN_54626(int count)
{
    g_C18C = 0;
    g_C18E = 0;
    g_C190 = count;
    g_C178 = 0;
    g_C17A = 0;
}

