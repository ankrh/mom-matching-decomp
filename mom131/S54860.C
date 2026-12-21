/*
 * FUN_54860 runs the magic screen: sets up the wizard columns and power split, then loops on input
 *   (power locks, alchemy, cancelling a spell, wizard diplomacy, "More..." paging) until OK or a contact.
 * FUN_54EF3 draws the magic screen, including power allocations, spells and wizard relations.
 * FUN_55E9C sets up the magic screen's controls: the three power sliders, the OK/alchemy buttons,
 *   the staff, wizard-portrait and spell-list click areas (two columns of up to 18 when 10 or more),
 *   and the "More..." area g_C232 (-1000 unless g_C234 is 1).
 * FUN_56155 builds the list of active enchantment spells and their owners.
 * FUN_561EE allocates the magic screen's buffers and loads its MAGIC.LBX images and LILWIZ portraits.
 * FUN_56437 runs the alchemy panel at (x, y): loads its MAGIC images, halves the rate unless f_64 is 1,
 *   loops until cancel/Esc or OK (which converts g_C224 gold<->power by g_347E), toggling direction.
 * FUN_56668 draws an animated gold/power panel: steps the frame counter g_C220, picks the reserve
 *   (f_356 or f_25C by g_347E), prints the amount scaled by g_C222 (capped at 999) as GP and PP.
 * FUN_569CB sets up the alchemy panel's slider, buttons and click areas.
 */
#include "MOM.H"
int g_C1EA[15];
int g_C208;
int g_C20A;
int g_C20C[4];
int g_C214;
int g_C216;
int g_C218;
int g_C21A;
int g_C21C;
int g_C21E;
int g_C220;
int g_C222;
int g_C224;
int g_C226;
int g_C228;
int g_C22A;
int g_C22C;
int *g_C22E;
int *g_C230;
int g_C232;
int g_C234;
int g_C236;
int g_C238;
char *g_C23A;
int *g_C23C;
int g_C23E;
int g_C240;
int g_C242;
int g_C244;
int g_C246;
int g_C248;
int g_C24A;
int g_C24C;
int g_C24E;
int g_C250;
int g_C252;
int g_347E = 1;
void far FUN_54860(void)
{
    register int i;
    register int input;
    int quit;
    signed char *spells;
    int redraw;
    int hk_x;
    int x1, y1, x2, y2;
    int hk_esc;
    int hk_dest;
    int hk_ok;
    int hk_alch;

    FUN_1A147();
    FUN_7B2EC();
    redraw = 0;
    for (i = 0; i < 4; i++) {
        help_regions[i].help_entry = 0x106;
        help_regions[i + 10].help_entry = -1;
    }
    g_C214 = 0;
    for (i = 1; i < num_players; i++) {
        g_C20C[g_C214] = -2;
        help_regions[g_C214].help_entry = 0x107;
        help_regions[g_C214 + 10].help_entry = -1;
        if (wizard_fortresses[i].active == 1) {
            g_C20C[g_C214] = -1;
            help_regions[g_C214].help_entry = 0x106;
        }
        if (wizard_fortresses[i].active == 1 && wizard_records[g_BD8C].contacted[i] == 1) {
            g_C20C[g_C214] = i;
            help_regions[g_C214].help_entry = -1;
            help_regions[g_C214 + 10].help_entry = 0x10f;
        }
        g_C214++;
    }
    FUN_561EE();
    g_C252 = wizard_records[0].skill_percent / 2;
    g_C250 = wizard_records[0].research_percent / 2;
    g_C24E = 50 - g_C252 - g_C250;
    g_C246 = g_C252;
    g_C244 = g_C250;
    g_C242 = g_C24E;
    FUN_95E3B();
    FUN_22515();
    FUN_224B9(FUN_54EF3, 1);
    g_C236 = 0;
    FUN_56155();
    g_C234 = 0;
    if (g_C238 > 18) g_C234 = 1;
    g_C20A = FUN_452A0(g_BD8C);
    FUN_1FC82(1);
    quit = 0;
    hk_ok = FUN_1D577("RVL");
    hk_alch = FUN_1D577("PWR");
    hk_dest = FUN_1D577("DESTIN");
    while (quit == 0) {
        FUN_07246();
        FUN_1FB53(hk_dest);
        FUN_55E9C();
        hk_x = FUN_1DF57("X");
        hk_esc = FUN_1DF57("\033");
        input = FUN_1FC38();
        if (input == hk_ok) {
            FUN_45A86();
            redraw = 1;
        }
        if (input == hk_alch) {
            FUN_98706();
            redraw = 1;
        }
        if (input == hk_dest) {
            FUN_CF622("Write it up, give me a save game.");
            FUN_224B9(FUN_54EF3, 1);
            FUN_1A147();
            FUN_7B2EC();
            redraw = 1;
        }
        if (input == g_C248) {
            FUN_071FF();
            g_947E = !g_947E;
        }
        if (input == g_C24C) {
            FUN_071FF();
            g_9482 = !g_9482;
        }
        if (input == g_C24A) {
            FUN_071FF();
            g_9480 = !g_9480;
        }
        if (input == g_C240 || input == hk_esc) {
            FUN_071FF();
            quit = -1;
        }
        for (i = 0; i < g_C22C; i++) {
            if (g_C230[i] == input && g_C23A[i + g_C236] == g_BD8C) {
                FUN_071FF();
                strcpy(text_buf, "Do you wish to cancel your \002");
                FUN_08211(text_part_buf, 0, &spell_data[g_C23C[i + g_C236]]);
                strcat(text_buf, text_part_buf);
                strcat(text_buf, "\001 spell.");
                if (FUN_CF300(text_buf) == 1) {
                    spells = wizard_records[0].enchantments;
                    spells[spell_data[g_C23C[i + g_C236]].f_20.w] = 0;
                    if (spell_data[g_C23C[i + g_C236]].f_20.w == 7) FUN_6DA79();
                    if (spell_data[g_C23C[i + g_C236]].f_20.w == 6) g_912A = 0;
                    g_C236 = 0;
                    FUN_56155();
                    g_C234 = 0;
                    if (g_C238 > 18) g_C234 = 1;
                }
                FUN_224B9(FUN_54EF3, 1);
                FUN_1A147();
                FUN_7B2EC();
                redraw = 1;
                FUN_1E9D3();
                hk_ok = FUN_1D577("RVL");
                hk_alch = FUN_1D577("PWR");
                hk_dest = FUN_1D577("DESTIN");
                break;
            }
        }
        if (input == g_C23E) {
            FUN_071FF();
            FUN_56437(0x50, 0x3c);
            FUN_224B9(FUN_54EF3, 1);
            FUN_561EE();
            FUN_56155();
            redraw = 1;
            if (mana_income + wizard_records[0].mana > wizard_records[0].skill)
                casting_limit = wizard_records[0].skill;
            else if (mana_income + wizard_records[0].mana > 0)
                casting_limit = mana_income + wizard_records[0].mana;
            else
                casting_limit = 0;
            FUN_1A147();
            FUN_7B2EC();
            screen_transition = 3;
            FUN_1E9D3();
            hk_ok = FUN_1D577("RVL");
            hk_alch = FUN_1D577("PWR");
            hk_dest = FUN_1D577("DESTIN");
            redraw = 1;
        }
        for (i = 0; i < g_C214; i++) {
            if (-g_C22E[i] == input && g_C20C[i] > 0) {
                FUN_071FF();
                x1 = i * 0x4d + 0x1d;
                y1 = 10;
                x2 = x1 + 0x1e;
                y2 = y1 + 0x1e;
                FUN_56D20(g_C20C[i], x1, y1, x2, y2);
                FUN_561EE();
                FUN_56155();
                FUN_224B9(FUN_54EF3, 1);
                FUN_1A147();
                FUN_7B2EC();
                FUN_1E9D3();
                hk_ok = FUN_1D577("RVL");
                hk_alch = FUN_1D577("PWR");
                hk_dest = FUN_1D577("DESTIN");
                redraw = 1;
                break;
            }
        }
        for (i = 0; i < g_C214; i++) {
            if (g_C22E[i] == input && g_C20C[i] > 0) {
                if (wizard_records[g_BD8C].casting_spell == 0xd6) {
                    FUN_CF622("You may not contact other wizards while you are banished.");
                } else {
                    FUN_071FF();
                    g_C3FE = g_C20C[i];
                    g_9990 = 15;
                    quit = 2;
                }
                break;
            }
        }
        if (abs(input) == g_C232) {
            FUN_071FF();
            g_C236 += 18;
            if (g_C236 >= g_C238) g_C236 = 0;
            redraw = 1;
        }
        if (quit == 0 && redraw == 0) {
            FUN_54EF3();
            FUN_06DC3();
            FUN_0726C(1);
        }
        redraw = 0;
    }
    FUN_1E9D3();
    FUN_22515();
    FUN_1A147();
    g_9990 = 5;
    if (quit == 2) g_9990 = 15;
}

void far FUN_54EF3(void)
{
    register int delta;
    register int i;
    int half;
    int a, b, c, d, e;
    char buffer[6];
    char colors[5];
    int j, k, x, y;

    colors[0] = 0xac;
    colors[1] = 0xd8;
    colors[2] = 0x7b;
    colors[3] = 0xc9;
    colors[4] = 0xd3;
    for (i = 0; i < 4; i++) {
        help_regions[i].help_entry = 0x106;
        help_regions[i + 10].help_entry = -1;
        help_regions[i + 43].help_entry = -1;
    }
    j = 0;
    for (i = 1; i < num_players; i++) {
        help_regions[j].help_entry = 0x107;
        help_regions[j + 10].help_entry = -1;
        if (wizard_fortresses[i].active == 1)
            help_regions[j].help_entry = 0x106;
        if (wizard_fortresses[i].active == 1 && wizard_records[g_BD8C].contacted[i] == 1) {
            help_regions[j].help_entry = -1;
            help_regions[j + 10].help_entry = 0x10f;
        }
        j++;
    }
    FUN_1278A();
    FUN_13913(0, 0, g_95CE);
    FUN_13D2C(g_95B0, 0);
    FUN_13913(0x123, 0xb5, g_95B0);
    FUN_13D2C(g_95B2, 0);
    FUN_13913(0xe8, 0xb5, g_95B2);
    if (g_C246 != g_C252 && g_9482) g_C252 = g_C246;
    if (g_C244 != g_C250 && g_9480) g_C250 = g_C244;
    if (g_C242 != g_C24E && g_947E) g_C24E = g_C242;
    if (g_C246 != g_C252) {
        delta = g_C246 - g_C252;
        if (g_9480 + g_947E == 2) g_C252 = g_C246;
        else if (g_9480 && !g_947E) {
            if (g_C24E + delta < 0) {
                g_C252 = g_C246 + g_C24E;
                g_C24E = 0;
            } else g_C24E += delta;
        } else if (g_947E && !g_9480) {
            if (g_C250 + delta < 0) {
                g_C252 = g_C246 + g_C250;
                g_C250 = 0;
            } else g_C250 += delta;
        } else {
            g_C252 += delta % 2;
            half = delta / 2;
            delta = half;
            if (g_C250 + half < 0) {
                delta += g_C250 + half;
                g_C250 = 0;
            } else g_C250 += half;
            if (g_C24E + delta < 0) {
                g_C250 += g_C24E + delta;
                g_C24E = 0;
            } else g_C24E += delta;
        }
    } else if (g_C244 != g_C250) {
        delta = g_C244 - g_C250;
        if (g_9482 + g_947E == 2) g_C250 = g_C244;
        else if (g_9482 && !g_947E) {
            if (g_C24E + delta < 0) {
                g_C250 = g_C244 + g_C24E;
                g_C24E = 0;
            } else g_C24E += delta;
        } else if (g_947E && !g_9482) {
            if (g_C252 + delta < 0) {
                g_C250 = g_C244 + g_C252;
                g_C252 = 0;
            } else g_C252 += delta;
        } else {
            g_C250 += delta % 2;
            half = delta / 2;
            delta = half;
            if (g_C252 + half < 0) {
                delta += g_C252 + half;
                g_C252 = 0;
            } else g_C252 += half;
            if (g_C24E + delta < 0) {
                g_C252 += g_C24E + delta;
                g_C24E = 0;
            } else g_C24E += delta;
        }
    } else if (g_C242 != g_C24E) {
        delta = g_C242 - g_C24E;
        if (g_9480 + g_9482 == 2) g_C24E = g_C242;
        else if (g_9480 && !g_9482) {
            if (g_C252 + delta < 0) {
                g_C24E = g_C242 + g_C252;
                g_C252 = 0;
            } else g_C252 += delta;
        } else if (g_9482 && !g_9480) {
            if (g_C250 + delta < 0) {
                g_C24E = g_C242 + g_C250;
                g_C250 = 0;
            } else g_C250 += delta;
        } else {
            g_C24E += delta % 2;
            half = delta / 2;
            delta = half;
            if (g_C250 + half < 0) {
                delta += g_C250 + half;
                g_C250 = 0;
            } else g_C250 += half;
            if (g_C252 + delta < 0) {
                g_C250 += g_C252 + delta;
                g_C252 = 0;
            } else g_C252 += delta;
        }
    }
    g_C242 = g_C24E;
    g_C244 = g_C250;
    g_C246 = g_C252;
    if (g_C242 < 0) g_C242 = 0;
    if (g_C244 < 0) g_C244 = 0;
    if (g_C246 < 0) g_C246 = 0;
    FUN_0B250(0, 0x4f, 0x13f, 0x98 - g_C24E);
    FUN_13A01(0x1d, 0x53, g_95BE);
    FUN_0B250(0, 0x98 - g_C24E, 0x13f, 0xa6);
    if (g_947E) FUN_13913(0x1b, 0x51, g_95AE);
    FUN_13A01(0x20, 0x66, g_95BC);
    FUN_0B250(0, 0x4f, 0x13f, 0x98 - g_C250);
    FUN_13A01(0x4b, 0x55, g_95BA);
    FUN_0B250(0, 0x98 - g_C250, 0x13f, 0xa6);
    if (g_9480) FUN_13913(0x4a, 0x51, g_95AC);
    FUN_13A01(0x4f, 0x66, g_95B8);
    FUN_0B250(0, 0x4f, 0x13f, 0x98 - g_C252);
    FUN_13A01(0x7a, 0x53, g_95B6);
    FUN_0B250(0, 0x98 - g_C252, 0x13f, 0xa6);
    if (g_9482) FUN_13913(0x79, 0x51, g_95AA);
    FUN_13A01(0x7e, 0x66, g_95B4);
    FUN_0B2A7();
    wizard_records[0].mana_percent = g_C24E * 2;
    wizard_records[0].research_percent = g_C250 * 2;
    wizard_records[0].skill_percent = g_C252 * 2;
    FUN_971E3(&a, &c, &b, 0);
    FUN_0C54E(2, 3, 0, 0);
    FUN_0C62F(0x13);
    FUN_0C701(0xb9);
    itoa(a, text_buf, 10);
    strcat(text_buf, " MP");
    FUN_0C9DC(0x36, 0xa0, text_buf);
    if (wizard_records[g_BD8C].researching_spell == 0)
        FUN_0CC63(0x43, 0xa0, "No Spell");
    else {
        itoa(c, text_buf, 10);
        strcat(text_buf, " RP");
        FUN_0C9DC(0x65, 0xa0, text_buf);
    }
    itoa(b, text_buf, 10);
    strcat(text_buf, " SP");
    FUN_0C9DC(0x94, 0xa0, text_buf);
    FUN_0C54E(1, 3, 0, 0);
    FUN_0C62F(0xf0);
    FUN_0C701(0xe4);
    FUN_0C662(1);
    FUN_0CC63(5, 0xb1, "Casting Skill:");
    itoa(FUN_9801A(g_BD8C) + FUN_BDED6(g_BD8C), text_buf, 10);
    strcat(text_buf, "(");
    itoa(FUN_9801A(g_BD8C), text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, ")");
    FUN_0C9DC(0x5a, 0xb1, text_buf);
    FUN_0CC63(5, 0xb9, "Magic Reserve:");
    if (wizard_records[0].mana > 19999) {
        FUN_0C54E(0, 3, 0, 0);
        FUN_0C62F(0xf0);
        FUN_0C701(0xe4);
        FUN_0C662(1);
    }
    FUN_0CA4C(0x5a, 0xb9, wizard_records[0].mana);
    FUN_0C54E(1, 3, 0, 0);
    FUN_0C62F(0xf0);
    FUN_0C701(0xe4);
    FUN_0C662(1);
    FUN_0CC63(5, 0xc1, "Power Base:");
    FUN_0CA4C(0x5a, 0xc1, wizard_records[0].power);
    FUN_0CC63(0x64, 0xb1, "Casting:");
    FUN_0C863(0x9c, 0xb1, &spell_data[wizard_records[g_BD8C].casting_spell]);
    FUN_0CC63(0x64, 0xb9, "Researching:");
    FUN_0C863(0x9c, 0xb9, &spell_data[wizard_records[g_BD8C].researching_spell]);
    FUN_0CC63(0x64, 0xc1, "Summon To:");
    if (g_C20A == -1)
        FUN_0CC63(0x9c, 0xc1, "None");
    else
        FUN_0C863(0x9c, 0xc1, &city_list[g_C20A]);
    FUN_0C62F(0);
    for (i = 0; i < 4; i++)
        FUN_13913(i * 0x4d + 0x18, 4, g_95C0);
    x = 0x44;
    for (i = 0; i < g_C20C[4]; i++) {
        y = 2;
        ((void (far *)())FUN_0DE88)(0, 3, 0, 0);
        FUN_0C701(0xe4);
        switch (g_C20C[i]) {
        case -2:
            FUN_13913(i * 0x4d + 0x17, 3, g_95C2);
            break;
        case -1:
            FUN_13913(i * 0x4d + 0x18, 4, g_95C0);
            break;
        default:
            FUN_13913(i * 0x4d + 0x18, 4, g_958E[i]);
            e = (wizard_records[g_C20C[i]].relations[g_BD8C] + 100) / 20;
            FUN_0CA11(i * 0x4d + 0x2d, 0x35, g_35A4[e]);
            k = wizard_records[g_C20C[i]].treaty[g_BD8C];
            if (k > 0) {
                if (k > 2) k = 3;
                k--;
                FUN_13913(x, y, g_C1EA[wizard_records[g_BD8C].banner * 3 + k]);
                help_regions[i + 43].help_entry = 0x2f4;
                y += 12;
            }
            for (d = 0; d < g_C20C[4]; d++) {
                if (d != i && g_C20C[d] > -1) {
                    k = wizard_records[g_C20C[i]].treaty[g_C20C[d]];
                    if (k > 0) {
                        if (k > 2) k = 3;
                        k--;
                        FUN_13913(x, y, g_C1EA[wizard_records[g_C20C[d]].banner * 3 + k]);
                        help_regions[i + 43].help_entry = 0x2f4;
                        y += 12;
                    }
                }
            }
            if (wizard_records[g_BD8C].enchantments[22]) {
                buffer[0] = 0xb6;
                buffer[1] = 0xb1;
                FUN_0C6BD(0, buffer);
                FUN_0C5D5(0, 15, 0, 0);
                FUN_0C701(0xb6);
                FUN_0C62F(1);
                FUN_0C88F(i * 0x4d + 0x2d, 4,
                    &spell_data[wizard_records[g_C20C[i]].casting_spell]);
            }
            goto next_column;
        }
next_column:
        x += 0x4d;
    }
    help_regions[9].help_entry = 0x10e;
    if (g_C238 > 0) help_regions[9].help_entry = -1;
    if (g_C238 < 10) {
        for (i = 0; i < g_C238; i++) {
            help_regions[i + 16].help_entry = -1;
            buffer[0] = colors[wizard_records[g_C23A[i + g_C236]].banner];
            buffer[1] = colors[wizard_records[g_C23A[i + g_C236]].banner];
            buffer[2] = colors[wizard_records[g_C23A[i + g_C236]].banner];
            buffer[3] = colors[wizard_records[g_C23A[i + g_C236]].banner];
            buffer[4] = colors[wizard_records[g_C23A[i + g_C236]].banner];
            buffer[5] = colors[wizard_records[g_C23A[i + g_C236]].banner];
            FUN_0C6BD(2, buffer);
            FUN_0C54E(2, 15, 0, 0);
            FUN_0C62F(0x13);
            FUN_0C701(0xb9);
            FUN_0C863(0xab, i * 10 + 0x50, &spell_data[g_C23C[i + g_C236]]);
            help_regions[i + 16].help_entry = g_C23C[i + g_C236];
        }
    } else {
        for (i = 0; i < 18; i++) help_regions[i + 25].help_entry = -1;
        for (i = 0; i < g_C22C; i++) {
            if (g_C23C[i + g_C236] > 0) {
                buffer[0] = colors[wizard_records[g_C23A[i + g_C236]].banner];
                buffer[1] = colors[wizard_records[g_C23A[i + g_C236]].banner];
                buffer[2] = colors[wizard_records[g_C23A[i + g_C236]].banner];
                buffer[3] = colors[wizard_records[g_C23A[i + g_C236]].banner];
                buffer[4] = colors[wizard_records[g_C23A[i + g_C236]].banner];
                buffer[5] = colors[wizard_records[g_C23A[i + g_C236]].banner];
                FUN_0C6BD(0, buffer);
                FUN_0C54E(0, 15, 0, 0);
                FUN_0C62F(0x13);
                FUN_0C701(0xb9);
                FUN_0C863(i % 2 * 0x45 + 0xab, i / 2 * 9 + 0x51,
                    &spell_data[g_C23C[i + g_C236]]);
                help_regions[i + 25].help_entry = g_C23C[i + g_C236];
            }
        }
    }
    ((void (far *)())FUN_0DE88)(0, 13, 0, 0);
    FUN_0C701(0xb9);
    if (g_C234 == 1) FUN_0CC63(0x11e, 0xa3, "More...");
}

void far FUN_55E9C(void)
{
    register int i;
    register int x;
    int y;

    FUN_1E2E5(0x20, 0x66, 0, 0x32, 0, 0x32, 5, 0x32, &g_C24E, "M", -1);
    FUN_1E2E5(0x4f, 0x66, 0, 0x32, 0, 0x32, 5, 0x32, &g_C250, "PWR" + 2, -1);
    FUN_1E2E5(0x7e, 0x66, 0, 0x32, 0, 0x32, 5, 0x32, &g_C252, "S", -1);
    g_C240 = FUN_1DB79(0x123, 0xb5, "RVL" + 3, g_95B0, "O", -1);
    g_C23E = FUN_1DB79(0xe8, 0xb5, "RVL" + 3, g_95B2, "A", -1);
    g_C248 = FUN_1DCC9(0x1c, 0x52, 0x29, 0x65, "RVL" + 3, -1);
    g_C24A = FUN_1DCC9(0x4b, 0x52, 0x58, 0x65, "RVL" + 3, -1);
    g_C24C = FUN_1DCC9(0x7a, 0x52, 0x87, 0x65, "RVL" + 3, -1);
    for (i = 0; i < g_C214; i++) {
        x = i * 0x4d + 0x1d;
        y = 10;
        g_C22E[i] = FUN_1DCC9(x, y, x + 0x1e, y + 0x20, "RVL" + 3, -1);
    }
    g_C22C = 0;
    x = 0xa9;
    y = 0x50;
    if (g_C238 < 10) {
        g_C22C = g_C238;
        for (i = 0; i < g_C238; i++)
            g_C230[i] = FUN_1DCC9(x, i * 10 + y, x + 0x78, i * 10 + y + 9, "RVL" + 3, -1);
    } else {
        g_C22C = g_C238 - g_C236;
        if (g_C22C > 18) g_C22C = 18;
        for (i = 0; i < g_C22C; i++)
            g_C230[i] = FUN_1DCC9(i % 2 * 0x46 + x, i / 2 * 9 + y,
                i % 2 * 0x46 + x + 0x3f, i / 2 * 9 + y + 6, "RVL" + 3, -1);
    }
    g_C232 = -1000;
    if (g_C234 == 1) g_C232 = FUN_1DCC9(0x11e, 0xa3, 0x133, 0xa9, "RVL" + 3, -1);
}

void far FUN_56155(void)
{
    register int i, j;
    int player;
    unsigned char *spells;

    g_C238 = 0;
    for (player = 0; player < 6; player++) {
        spells = (unsigned char *)wizard_records[player].enchantments;
        for (i = 0; i < 24; i++) {
            if ((int)spells[i] > 0) {
                for (j = 0; j < 215; j++) {
                    if (spell_data[j].f_20.w == i && spell_data[j].type == 9) {
                        g_C23C[g_C238] = j;
                        break;
                    }
                }
                g_C23A[g_C238] = player;
                g_C238++;
            }
        }
    }
}

void far FUN_561EE(void)
{
    register int i;

    text_buf = FUN_07AD2(100);
    text_part_buf = FUN_07B09(0x1e);
    g_C23C = FUN_07B09(0xc0);
    g_C23A = FUN_07B09(0x60);
    g_C230 = FUN_07B09(0x28);
    g_C22E = FUN_07B09(0xc);
    for (i = 0; i < 0x60; i++) {
        g_C23C[i] = 0;
        g_C23A[i] = -1;
    }
    g_95CE = FUN_08266("MAGIC", 0, g_998E);
    g_95B2 = FUN_08283("MAGIC", 13, g_998E);
    g_95B0 = FUN_08283("MAGIC", 14, g_998E);
    for (i = 0; i < g_C214; i++) {
        g_958E[i] = 0;
        if (g_C20C[i] > -1)
            g_958E[i] = FUN_08283("LILWIZ",
                wizard_records[g_C20C[i]].portrait * 5 + wizard_records[g_C20C[i]].banner, g_998E);
    }
    g_95C0 = FUN_08283("MAGIC", 6, g_998E);
    g_95C2 = FUN_08283("MAGIC", 0x33, g_998E);
    g_95BE = FUN_08283("MAGIC", 7, g_998E);
    g_95BC = FUN_08283("MAGIC", 8, g_998E);
    g_95BA = FUN_08283("MAGIC", 9, g_998E);
    g_95B8 = FUN_08283("MAGIC", 10, g_998E);
    g_95B6 = FUN_08283("MAGIC", 11, g_998E);
    g_95B4 = FUN_08283("MAGIC", 12, g_998E);
    g_95AE = FUN_08283("MAGIC", 15, g_998E);
    g_95AC = FUN_08283("MAGIC", 16, g_998E);
    g_95AA = FUN_08283("MAGIC", 17, g_998E);
    for (i = 0; i < 15; i++)
        g_C1EA[i] = FUN_08283("MAGIC", i + 0x3c, g_998E);
}

void far FUN_56437(int x, int y)
{
    register int input;
    register int done;
    int hk_esc;

    g_C228 = x;
    g_C226 = y;
    g_C220 = 0;
    g_C224 = 0;
    g_C222 = 3;
    FUN_1A147();
    FUN_224B9(FUN_56668, 1);
    FUN_7B41E();
    g_C22A = FUN_07D1E(g_998E, 0x28);
    g_9496 = FUN_08283("MAGIC", 0x34, g_998E);
    g_948C = FUN_08283("MAGIC", 0x35, g_998E);
    g_948E = FUN_08283("MAGIC", 0x36, g_998E);
    g_948A = FUN_08283("MAGIC", 0x38, g_998E);
    g_9488 = FUN_08283("MAGIC", 0x37, g_998E);
    g_9486 = FUN_08283("MAGIC", 0x39, g_998E);
    g_9494 = FUN_08283("MAGIC", 0x3a, g_998E);
    g_9484 = FUN_08283("MAGIC", 0x3b, g_998E);
    g_C208 = 2;
    if (wizard_records[g_BD8C].alchemy == 1) g_C208 = 1;
    FUN_1E9D3();
    FUN_1278A();
    FUN_127E3();
    FUN_1291A();
    FUN_06DC3();
    FUN_1FC82(1);
    done = 0;
    while (!done) {
        FUN_07246();
        FUN_1E9D3();
        FUN_569CB();
        hk_esc = FUN_1DF57("\033");
        input = FUN_1FC38();
        if (input == g_C21E || input == g_C216 || input == hk_esc) {
            FUN_071FF();
            done = 1;
        }
        if (input == g_C21C) {
            FUN_071FF();
            done = 1;
            if (g_347E == 1) {
                wizard_records[0].gold = wizard_records[0].gold - g_C224;
                FUN_404EC(g_BD8C, g_C224 / g_C208);
            } else {
                FUN_40478(g_BD8C, g_C224 / g_C208);
                wizard_records[0].mana = wizard_records[0].mana - g_C224;
            }
        }
        if (input == g_C21A) {
            FUN_071FF();
            g_347E = !g_347E;
        }
        if (!done) {
            FUN_1295D();
            FUN_56668();
            FUN_06DC3();
            FUN_0726C(2);
        }
    }
    FUN_1E9D3();
    FUN_22515();
    FUN_1A147();
}

void far FUN_56668(void)
{
    char buffer[6];
    long scale;

    buffer[0] = 0xc0;
    buffer[1] = 0xb3;
    FUN_1278A();
    if (g_347E == 1)
        g_C220 = (g_C220 + 1) % 8;
    else
        g_C220 = (g_C220 + 7) % 8;
    FUN_13913(g_C228 - 5, g_C226, g_9496);
    FUN_0C6BD(1, buffer);
    FUN_0C62F(0);
    FUN_0C54E(3, 15, 0, 0);
    if (g_347E == 1) {
        if (wizard_records[0].gold <= 1) {
            FUN_0C54E(4, 2, 0, 0);
            g_C222 = 3;
        }
    } else {
        FUN_13913(g_C228 + 7, g_C226 + 10, g_9484);
        if (wizard_records[0].mana <= 1) {
            FUN_0C54E(4, 2, 0, 0);
            g_C222 = 3;
        }
    }
    FUN_0DE88(1, 15, 0, 0);
    if (g_347E == 1) {
        scale = 50;
        if ((int)(wizard_records[0].gold * 50L / scale) > 999)
            scale = (int)(wizard_records[0].gold * 50L / 999);
        g_C224 = (int)((g_C222 - 3L) * wizard_records[0].gold / scale);
        if (g_C224 > 999) g_C224 = 999;
        FUN_0CA4C(g_C228 + 0x1c, g_C226 + 0x1a, g_C224);
        FUN_0C9DC(g_C228 + 0x28, g_C226 + 0x1a, "GP");
        FUN_0CA4C(g_C228 + 0x82, g_C226 + 0x1a, g_C224 / g_C208);
    } else {
        scale = 50;
        if ((int)(wizard_records[0].mana * 50L / scale) > 999)
            scale = (int)(wizard_records[0].mana * 50L / 999);
        g_C224 = (int)((g_C222 - 3L) * wizard_records[0].mana / scale);
        if (g_C224 > 999) g_C224 = 999;
        FUN_0CA4C(g_C228 + 0x1c, g_C226 + 0x1a, g_C224 / g_C208);
        FUN_0C9DC(g_C228 + 0x28, g_C226 + 0x1a, "GP");
        FUN_0CA4C(g_C228 + 0x82, g_C226 + 0x1a, g_C224);
    }
    FUN_0C9DC(g_C228 + 0x8e, g_C226 + 0x1a, "PP");
    FUN_13BBB(g_9486, g_C22A);
    if (g_347E == 0) FUN_173A5(g_C22A);
    FUN_0B250(g_C228 + 0x32, 0, g_C228 + g_C222 + 0x32, 199);
    FUN_1530B(g_C228 + g_C220 + 0x32, g_C226 + 0x19, g_C22A);
    FUN_1530B(g_C228 + g_C220 + 2, g_C226 + 0x19, g_C22A);
    FUN_0B2A7();
    FUN_13913(g_C228 + g_C222 + 0x2f, g_C226 + 0x19, g_9494);
}

void far FUN_569CB(void)
{
    FUN_1E2E5(g_C228 + 0x32, g_C226 + 0x19, 0, 0x37, 3, 0x35, 0x37, 7, &g_C222, "A", -1);
    g_C21E = FUN_1DB79(g_C228 + 0x0d, g_C226 + 0x27, "RVL" + 3, g_948C, "MAGIC" + 4, -1);
    g_C21C = FUN_1DB79(g_C228 + 0x60, g_C226 + 0x27, "RVL" + 3, g_948E, "O", -1);
    if (g_347E == 1)
        g_C21A = FUN_1DB79(g_C228 + 0x42, g_C226 + 0x27, "RVL" + 3, g_948A, " ", -1);
    else
        g_C21A = FUN_1DB79(g_C228 + 0x42, g_C226 + 0x27, "RVL" + 3, g_9488, " ", -1);
    g_C218 = FUN_1DCC9(g_C228, g_C226, g_C228 + 0x9d, g_C226 + 0x41, "RVL" + 3, -1);
    g_C216 = FUN_1DCC9(0, 0, 0x13f, 0xc7, "RVL" + 3, -1);
}

