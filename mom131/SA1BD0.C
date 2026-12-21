/*
 * FUN_A1BD0 initializes resources for the HIRE screen.
 * FUN_A1C40 draws the merchant's offer: an item for sale and its price in gold.
 * FUN_A1D62 handles the purchase or rejection of the merchant's item.
 * FUN_A1EB4 loads hire screen resources and a hero's name.
 * FUN_A1F6E draws the hero-for-hire screen: the hero's portrait, the offer or summons text with its price, and once hired the Name Your Hero panel.
 * FUN_A2144 runs the hero-for-hire offer: prices the hero, shows Hire/Accept and Reject, and on acceptance hires the hero and names them.
 * FUN_A26A2 draws the mercenaries-for-hire offer and its price in gold.
 * FUN_A27A1 runs the mercenaries-for-hire offer: sets up the unit and price, shows Hire and Reject, and returns 1 if hired.
 * FUN_A2A35 checks funds and hires a unit, deducting its cost.
 */
#include "MOM.H"
char *g_C9DE;
int g_C9E0;
int g_C9E2;
int g_C9E4;
int g_C9E6;
int g_C9E8;
int g_C9EA;
int g_C9EC;
int g_C9EE;
void far FUN_A1BD0(void)
{
    FUN_4A5D0();
    FUN_1278A();
    FUN_44927();
    FUN_1291A();
    FUN_12778();
    g_C9E8 = FUN_08283("HIRE", 2, g_998E);
    g_C9E6 = FUN_08283("HIRE", 1, g_998E);
    g_C8DC = FUN_07E1C(g_998E, 1200);
    g_CA36 = FUN_07E1C(g_998E, 30);
}

void far FUN_A1C40(void)
{
    int x;
    int y;
    char buf[30];
    x = 5;
    y = 15;
    FUN_61E5C();
    FUN_617FC(g_C9E0, g_C8DC, g_CA36);
    FUN_1295D();
    FUN_13913(x, y, g_C9E8);
    strcpy(g_C7FC, "A merchant arrives and offers a magic ");
    FUN_08211(buf, 0, &item_list[g_C9E0]);
    strcat(g_C7FC, buf);
    strcat(g_C7FC, " for sale.  The price is only ");
    itoa(g_C9EE, buf, 10);
    strcat(g_C7FC, buf);
    strcat(g_C7FC, " gold pieces.");
    FUN_0C701(0xA3);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C62F(0xFD);
    FUN_0E3D1(x + 0x39, y + 9, 0xB6, g_C7FC, 0);
    FUN_152D2(x + 0x0E, y + 0x41, g_C8DC);
}

void far FUN_A1D62(void)
{
    int reject, buy, x, y;
    register int done, input;
    FUN_4AB89();
    FUN_1D9DE(1, 1);
    FUN_A1BD0();
    x = 5;
    y = 15;
    FUN_1E9D3();
    g_C9EE = item_list[g_C9E0].cost;
    if (wizard_records[0].charismatic > 0) g_C9EE /= 2;
    FUN_0DE88(4, 4, 0, 0);
    buy = FUN_1DB79(x + 0xfc, y + 0x79, "Buy", g_C9E6, "HIRE" + 4, -1);
    reject = FUN_1DB79(x + 0xfc, y + 0x8c, "Reject", g_C9E6, (char *)-1, -1);
    FUN_224B9(FUN_A1C40, 2);
    done = 0;
    FUN_1FC82(2);
    while (!done) {
        input = FUN_1FC38();
        if (input == reject) {
            FUN_7DB64(g_C9E0);
            done = 1;
        }
        if (input == buy) {
            wizard_records[0].gold -= g_C9EE;
            FUN_B16CC();
            FUN_58D6D(1, &g_C9E0);
            g_9990 = 5;
            done = 1;
        }
        if (!done) {
            FUN_1278A();
            FUN_A1C40();
            FUN_06DC3();
        }
    }
    FUN_07CF0(g_998E);
    FUN_1E9D3();
    FUN_22515();
}

void far FUN_A1EB4(int n)
{
    register int i = n;
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_07DE7(g_998E);
    FUN_07AC1();
    FUN_6A2A4();
    g_C086 = FUN_07E1C(g_998E, 0x12F);
    g_C9E8 = FUN_08283("HIRE", 0, g_998E);
    g_C8DC = FUN_07E1C(g_998E, 30);
    g_C9E4 = FUN_08283("HIRE", 4, g_998E);
    g_C9DE = FUN_07B09(13);
    if (i > 34)
        FUN_6A2D5(i, 1);
    else
        FUN_08C3F("NAMES", 0, g_C9DE, i, 1, 13);
}

void far FUN_A1F6E(void)
{
    char buf[10];
    register int x, y;
    x = 0x19;
    y = 0x11;
    FUN_1295D();
    FUN_52AB9(x, y, 1, g_BD92 - 1, unit_abilities, num_abilities, g_C8DC);
    FUN_13913(x - 0x19, 0, g_C9E8);
    FUN_0C701(0xA3);
    FUN_0DE88(4, 4, 4, 4);
    if (g_C9E2 == 0) {
        strcpy(g_C7FC, "Hero for Hire: ");
        itoa(g_C9EE, buf, 10);
        strcat(g_C7FC, buf);
        strcat(g_C7FC, " gold");
    } else if (g_C9E2 == 1) {
        strcpy(g_C7FC, "Hero Summoned");
    } else if (g_C9E2 == 3) {
        strcpy(g_C7FC, "Champion Summoned");
    } else {
        strcpy(g_C7FC, "A prisoner asks to join your army");
    }
    FUN_0CA11(x + 0x67, y - 0x0B, g_C7FC);
    if (g_C9E0 == 1) {
        FUN_0DE88(4, 4, 4, 4);
        FUN_13913(x + 0x1D, y + 0x37, g_953C);
        FUN_0CA11(x + 0x68, y + 0x3D, "Name Your Hero");
        FUN_13D92(g_9498);
        FUN_13913(x + 0xDD, y + 0x8F, g_9498);
        FUN_13D92(g_9498);
        FUN_13913(x + 0xDD, y + 0xA2, g_9498);
        if (g_C9E2 == 0)
            FUN_0CA11(x + 0xF6, y + 0x90, "Hire");
        else
            FUN_0CA11(x + 0xF6, y + 0x90, "Accept");
        FUN_0CA11(x + 0xF6, y + 0xA3, "Reject");
    }
}

int far FUN_A2144(int p1, int p2, int p3)
{
    int input, done, i, reject, accept, y, ok, result;
    char buf[20];
    register int unit = p2, x;
    for (i = 0; i < 20; i++)
        buf[i] = i % 10 + 0xB0;
    result = 0;
    g_C9E0 = 0;
    g_C9E2 = p3;
    FUN_4AB89();
    FUN_4A5D0();
    FUN_1278A();
    FUN_D24E0();
    FUN_44927();
    FUN_1291A();
    FUN_12778();
    FUN_3A64E();
    FUN_A1EB4(unit);
    FUN_224B9(FUN_A1F6E, 2);
    FUN_1D9DE(1, 1);
    g_9C8E = 0;
    x = 0x19;
    y = 0x11;
    strcpy(wizard_records[0].heroes[p1].name, g_C9DE);
    ok = FUN_AC2B6(0, unit, p1, 0);
    if (ok == 0) {
        FUN_3A631();
        return 0;
    }
    g_C9EE = unit_types[unit].cost + unit_list[g_BD92 - 1].level * unit_types[unit].cost / 4;
    if (wizard_records[0].gold < g_C9EE && p3 == 0) {
        if (unit_list[g_BD92 - 1].level < 4) {
            unit_list[g_BD92 - 1].level = unit_list[g_BD92 - 1].level + 1;
            unit_list[g_BD92 - 1].experience = g_1D74[unit_list[g_BD92 - 1].level];
        }
        FUN_96984(g_BD92 - 1, 1);
        FUN_3A631();
        return 0;
    }
    if (wizard_records[0].charismatic > 0) g_C9EE /= 2;
    FUN_8EAB9(g_BD92 - 1, battle_unit);
    FUN_5C1E0(g_BD92 - 1, unit_abilities, &num_abilities);
    FUN_5458B(g_BD92 - 1, num_abilities);
    FUN_1E9D3();
    FUN_0DE88(4, 4, 0, 0);
    if (g_C9E2 == 0)
        accept = FUN_1DB79(x + 0xdd, y + 0x8f, "Hire", g_9498, "H", -1);
    else
        accept = FUN_1DB79(x + 0xdd, y + 0x8f, "Accept", g_9498, "A", -1);
    reject = FUN_1DB79(x + 0xdd, y + 0xa2, "Reject", g_9498, (char *)-1, -1);
    FUN_54033(x + 8, y + 0x6c, unit_abilities, num_abilities, first_shown_ability);
    FUN_0DE88(0, 0, 2, 0);
    FUN_1278A();
    FUN_A1F6E();
    FUN_1FCFF();
    FUN_0F818();
    FUN_11964();
    FUN_08C3F("hlpentry", 0x17, (char *)help_regions, 0, 0x17, 10);
    FUN_1A130(help_regions, 0x17);
    done = 0;
    FUN_1FC82(2);
    while (!done) {
        FUN_541D9(unit_abilities, num_abilities, 0);
        FUN_07246();
        input = FUN_1FC38();
        FUN_543D4(input, &i);
        if (input == reject) {
            done = 1;
            FUN_0722B();
            if (unit_list[g_BD92 - 1].level < 4 && p3 == 0) {
                unit_list[g_BD92 - 1].level = unit_list[g_BD92 - 1].level + 1;
                unit_list[g_BD92 - 1].experience = g_1D74[unit_list[g_BD92 - 1].level];
            }
            FUN_96984(g_BD92 - 1, 1);
        }
        if (input == accept) {
            FUN_071FF();
            g_C9E0 = 1;
            hero_stats[0][unit].level = -20;
            if (g_C9E2 == 0) wizard_records[0].gold -= g_C9EE;
            if (g_C9E2 % 2 == 1) {
                unit_list[g_BD92 - 1].x = wizard_records[0].summoning_circle_x;
                unit_list[g_BD92 - 1].y = wizard_records[0].summoning_circle_y;
                unit_list[g_BD92 - 1].plane = wizard_records[0].summoning_circle_plane;
            }
            FUN_979A2(g_BD92 - 1);
            result = 1;
            done = 1;
        }
        FUN_1FB53(reject);
        FUN_54033(x + 8, y + 0x6c, unit_abilities, num_abilities, first_shown_ability);
        if (!done) {
            FUN_1278A();
            FUN_A1F6E();
            FUN_06DC3();
            FUN_0726C(1);
        }
    }
    if (result == 1) {
        FUN_0DE88(4, 4, 4, 4);
        FUN_1C841(x + 0x2d, y + 0x4b, 0x78, wizard_records[0].heroes[p1].name, 0xd, 0, 0, 0, buf, "HIRE" + 4, -1);
        FUN_08211(&player_heroes[unit], wizard_records[0].heroes[p1].name, 0);
    }
    FUN_1E9D3();
    FUN_22515();
    FUN_3A631();
    FUN_B16B3();
    FUN_4AB94();
    FUN_1A147();
    return result;
}

void far FUN_A26A2(void)
{
    char buf[10];
    register int x = 25, y = 17;
    FUN_1295D();
    FUN_52AB9(x, y, 1, g_BD92 - 1, unit_abilities, num_abilities, g_C8DC);
    FUN_13913(x - 25, 0, g_C9E8);
    FUN_0C701(0xa3);
    FUN_0DE88(4, 4, 0, 0);
    if (g_C9EA == 1) {
        strcpy(g_C7FC, "Mercenary for Hire: ");
    } else {
        itoa(g_C9EA, buf, 10);
        strcpy(g_C7FC, buf);
        strcat(g_C7FC, " Mercenaries for Hire: ");
    }
    itoa(g_C9EE, buf, 10);
    strcat(g_C7FC, buf);
    strcat(g_C7FC, " gold");
    FUN_0CA11(x + 0x67, y - 11, g_C7FC);
}

int far FUN_A27A1(int p1, int p2, int p3, int p4)
{
    int input, reject, hire, x, y, result;
    register int done, unit = p1;
    x = 0x19;
    y = 0x11;
    FUN_4AB89();
    FUN_4A5D0();
    FUN_1278A();
    FUN_D24E0();
    FUN_44927();
    FUN_1291A();
    FUN_12778();
    FUN_3A64E();
    g_C9EC = unit;
    g_C9EA = p2;
    g_C9EE = p4;
    FUN_1D9DE(1, 1);
    FUN_97B30(g_C9EC, 0, wizard_fortresses->x, wizard_fortresses->y, wizard_fortresses->plane, -1);
    unit_list[g_BD92 - 1].level = p3;
    unit_list[g_BD92 - 1].experience = g_1D74[p3];
    FUN_A1EB4(unit);
    FUN_8EAB9(g_BD92 - 1, battle_unit);
    FUN_5C1E0(g_BD92 - 1, unit_abilities, &num_abilities);
    FUN_5458B(g_BD92 - 1, num_abilities);
    FUN_224B9(FUN_A26A2, 2);
    FUN_1E9D3();
    FUN_0DE88(4, 4, 0, 0);
    hire = FUN_1DB79(x + 0xdd, y + 0x8f, "Hire", g_9498, "HIRE" + 4, -1);
    reject = FUN_1DB79(x + 0xdd, y + 0xa2, "Reject", g_9498, (char *)-1, -1);
    FUN_0DE88(0, 0, 2, 0);
    g_9C8E = 3;
    FUN_1278A();
    FUN_A26A2();
    FUN_1FCFF();
    FUN_06DC3();
    g_9C8E = 0;
    done = 0;
    FUN_1FC82(2);
    FUN_08C3F("hlpentry", 0x17, (char *)help_regions, 0, 0x17, 10);
    FUN_1A130(help_regions, 0x17);
    while (!done) {
        FUN_541D9(unit_abilities, num_abilities, 0);
        input = FUN_1FC38();
        if (input == reject) {
            done = 1;
            FUN_0722B();
            g_BD92 = g_BD92 - 1;
            result = 0;
        }
        if (input == hire) {
            FUN_071FF();
            done = 1;
            g_BD92 = g_BD92 - 1;
            result = 1;
        }
        if (!done) {
            FUN_1278A();
            FUN_A26A2();
            FUN_06DC3();
        }
    }
    FUN_1E9D3();
    FUN_3A631();
    FUN_B16B3();
    FUN_22515();
    FUN_07CF0(g_998E);
    ((void (far *)(int))FUN_07AB6)(g_998E);
    FUN_4AB94();
    FUN_1A147();
    return result;
}

int far FUN_A2A35(int p1, int p2, int p3)
{
    int amount, result;
    register int player = p1, cost;
    cost = unit_types[p3].cost;
    if (wizard_records[player].charismatic > 0) cost /= 2;
    amount = (long)wizard_records[player].gold * 90 / 100;
    if (amount >= cost) {
        result = FUN_AC2B6(player, p3, p2, 0);
        if (result == 0) return 0;
        FUN_979A2(g_BD92 - 1);
        wizard_records[player].gold -= cost;
        hero_stats[player][p3].level = -20;
    }
}

