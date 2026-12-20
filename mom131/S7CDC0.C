/*
 * FUN_7D1A1 displays the final score and its component scores.
 */
#include "MOM.H"
void far FUN_7CDC0(void)
{
    "HALOFAM";
    "\033";
    "MAGIC.SET";
    "wb";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_7D1A1(void)
{
    int i, j, x, y, count, base;
    char colors[4], colon[6], space[2];
    register int value, total;

    FUN_06637(colon, ": +");
    FUN_06637(space, " ");
    for (i = 0; i < 4; i++) colors[i] = i + 0x75;
    colors[0] = 0xf0;
    base = 47;
    FUN_1278A();
    FUN_0B2A7();
    FUN_1295D();
    FUN_0C54E(3, 4, 0, 0);
    FUN_0C62F(250);
    FUN_0C701(246);
    FUN_0CA11(160, 3, g_9ECA[g_BD8C].f_01);
    total = 0;
    value = 0;
    for (j = 0; j < 6; j++)
        for (i = 0; i < 40; i++)
            if (g_9ECA[g_BD8C].f_264[j][i] == 2) value++;
    total += value;
    FUN_0C54E(2, 4, 0, 0);
    FUN_0C62F(250);
    FUN_0C701(246);
    FUN_05CD0(value, g_BFBA, 10);
    FUN_06637(g_BFBC, g_BFBA);
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Spells");
    FUN_065FE(g_BFBC, colon);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_0CC63(base, 15, g_BFBC);
    x = base;
    y = 25;
    for (i = 0; i < value && i < 50; i++) {
        FUN_13913(x, y, g_C7F8);
        x += 8;
        if (i == 24) {
            x = base + 4;
            y += 3;
        }
    }
    value = 0;
    for (i = 0; i < g_BD94; i++)
        if (g_9CBC[i].f_12 == g_BD8C) value = value + g_9CBC[i].f_14;
    FUN_05CD0(value, g_BFBA, 10);
    FUN_06637(g_BFBC, g_BFBA);
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Townsfolk");
    FUN_065FE(g_BFBC, colon);
    value /= 2;
    FUN_05CD0(value, g_BFBA, 10);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_0CC63(base, 37, g_BFBC);
    total += value;
    x = base;
    y = 46;
    for (i = 0; i < value && i < 100; i++) {
        FUN_13913(x, y, g_C7FA);
        x += 9;
        if (i > 0 && (i + 1) % 25 == 0) {
            x = ((i + 1) / 25 == 1 || (i + 1) / 25 == 3) ? base + 4 : base;
            y += 5;
        }
    }
    value = 0;
    count = 0;
    for (i = 0; i < g_BD9C; i++)
        if (FUN_10431(i, g_9ECA[g_BD8C].pad354) == 1) count++;
    value = count;
    if (value == 0) FUN_06637(g_BFBC, "No");
    else {
        FUN_05CD0(value, g_BFBA, 10);
        FUN_06637(g_BFBC, g_BFBA);
    }
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Banished");
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Wizards");
    FUN_065FE(g_BFBC, colon);
    value = value * 50;
    FUN_05CD0(value, g_BFBA, 10);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_0CC63(base, 78, g_BFBC);
    total += value;
    x = base;
    y = 87;
    for (i = 0; i < count; i++) {
        FUN_13913(x, y, g_C7EE[i]);
        x += 35;
    }
    value = FUN_9744E(g_BD8C);
    FUN_05CD0(value, g_BFBA, 10);
    FUN_06637(g_BFBC, g_BFBA);
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Fame");
    FUN_065FE(g_BFBC, colon);
    value = value * 2;
    FUN_05CD0(value, g_BFBA, 10);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_13913(base, 123, g_C7EC);
    FUN_0CC63(base + 18, 128, g_BFBC);
    total += value;
    value = g_BD90 / 12 + 1400;
    FUN_06637(g_BFBC, "Year");
    FUN_065FE(g_BFBC, space);
    FUN_05CD0(value, g_BFBA, 10);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_065FE(g_BFBC, ":");
    FUN_065FE(g_BFBC, space);
    value = 0;
    if (g_9CC8[g_BD8C].f_03 == 1 && (g_CA56 == -1 || g_CA56 == g_BD8C))
        value = 2000 - g_BD90 * 2;
    if (value >= 0) FUN_065FE(g_BFBC, "+");
    else { }
    FUN_05CD0(value, g_BFBA, 10);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_13913(base, 142, g_C7F6);
    FUN_0CC63(base + 18, 147, g_BFBC);
    total = total + value;
    FUN_06637(g_BFBC, "Spell");
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Of");
    FUN_065FE(g_BFBC, space);
    FUN_065FE(g_BFBC, "Mastery");
    FUN_065FE(g_BFBC, colon);
    value = 0;
    if (g_CA56 == g_BD8C) value = 250;
    FUN_05CD0(value, g_BFBA, 10);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_13913(base, 161, g_C7EA);
    FUN_0CC63(base + 18, 166, g_BFBC);
    total += value;
    switch (g_BD96) {
    case 0: total = total / 2; break;
    case 1: total = total * 3 / 4; break;
    case 2: break;
    case 3: total = total * 2; break;
    case 4: total = total * 3; break;
    }
    FUN_06637(g_BFBC, "Final Score:");
    FUN_065FE(g_BFBC, space);
    FUN_05CD0(total, g_BFBA, 10);
    FUN_065FE(g_BFBC, g_BFBA);
    FUN_0CC63(base, 180, g_BFBC);
    value = total / 40;
    if (value > 200) value = 200;
    FUN_0B89D(47, 189, 251, 189, 3);
    FUN_0B89D(47, 190, 47, 197, 3);
    FUN_0B89D(48, 197, 251, 197, 15, 1);
    FUN_0B89D(251, 190, 251, 196, 15, 1);
    FUN_0B9E0(48, 190, 250, 196, 0);
    FUN_0B9E0(49, 191, value + 49, 195, 77);
    g_C7E8 = total;
}

