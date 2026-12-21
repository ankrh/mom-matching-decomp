/*
 * FUN_578B0: runs the hero item screen's input loop (queued items, hero and slot clicks, vault, alchemy, exit).
 * FUN_57E27: draws the hero and item screen via FUN_57E31.
 * FUN_57E31: draws the hero and item list, resources, and selected item.
 * FUN_58266: allocates buffers and loads army list and available hero portrait resources.
 * FUN_5839E: compares hero positions, including the selected and current positions.
 * FUN_58567: draws item_list item n's picture (FUN_61AD4 into g_C25E) at (x, y) and its name centred
 *   below it at (x + 12, y + 19).
 * FUN_585CC: asks whether to destroy the held item for half its value in mana crystals.
 * FUN_58724: picks up or drops the held item (g_C294) at hero slot's item slot idx (slot 6 is the
 *   vault), checking the slot type, drowning and, between heroes, a 20-mana transfer cost.
 * FUN_58B3D: sets up the hero item screen's click fields (heroes, their item slots, vault slots,
 *   two buttons with hotkeys "A" and "O" when no item is held, alchemy, screen and full-screen).
 * FUN_58D6D: copies up to six entries, initializes the screen, and resets its state.
 * FUN_58DD2: calculates the bounds of a 32 by 32 cell in a two-column grid.
 * FUN_58E29: checks whether removing item from hero slot's unit would leave it on water with
 *   nothing to keep it afloat; if so warns "This unit will drown..." and returns 0, else 1.
 */
#include "MOM.H"
int g_C25E;
int g_C260[6];
int g_C26C;
int g_C26E;
int g_C270;
int g_C272;
int *g_C274;
int *g_C276[6];
int *g_C282;
int g_C284;
int g_C286;
int g_C288;
int g_C28A;
int g_C28C;
int g_C28E;
int g_C290;
int g_C292;
int g_C294;
void far FUN_578B0(void)
{
    int done, input, mouse, x, y, esc, pic;
    int x1, y1, x2, y2;
    int i, j;
    FUN_58266();
    g_C28E = 17;
    g_C28C = 2;
    g_C294 = -1;
    g_C292 = -1;
    FUN_1E9D3();
    FUN_1278A();
    FUN_138DC(g_958C);
    FUN_0F818();
    FUN_1291A();
    FUN_1A147();
    FUN_224B9(FUN_57E27, 1);
    FUN_7B286();
    done = 0;
    while (done == 0) {
        if (g_C26C == 1 && g_C294 == -1) {
            g_C270 = g_C260[g_C26E];
            g_C26E++;
            if (g_C26E == g_C272) g_C26C = 0;
            FUN_57E27();
            FUN_619C5();
            g_C294 = g_C270;
            g_C292 = 6;
            if (g_C306 == 1) g_C292 = 7;
            FUN_224B9(FUN_57E27, 1);
            FUN_58266();
            continue;
        }
        FUN_07246();
        FUN_1E9D3();
        FUN_58B3D();
        esc = FUN_1DF57("\033");
        input = FUN_1FC38();
        mouse = FUN_1BDB9();
        if ((input == g_C288 && g_C294 == -1) || (input == g_C284 && g_C294 == -1) ||
            (input == esc && g_C294 == -1)) {
            FUN_071FF();
            done = 1;
        }
        if (input == g_C28A) {
            FUN_071FF();
            FUN_56437(g_C28E + 63, g_C28C + 58);
            FUN_224B9(FUN_57E27, 1);
            FUN_58266();
            FUN_1A147();
            FUN_7B286();
            screen_transition = 3;
        }
        for (i = 0; i < 6; i++) {
            if (g_C294 == -1 && -g_C274[i] == input) {
                FUN_0722B();
                FUN_1A147();
                FUN_58DD2(i, &x1, &y1, &x2, &y2);
                j = wizard_records[g_BD8C].heroes[i].unit_idx;
                FUN_49323(j, x1, y1, x2, y2);
                if (g_C294 != -1) FUN_181FC(1, &standard_mouse_regions[1]);
                FUN_224B9(FUN_57E27, 1);
                FUN_58266();
                FUN_1A147();
                FUN_7B286();
            }
        }
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 3; j++) {
                if (-g_C276[i][j] == input && wizard_records[g_BD8C].heroes[i].items[j] > -1) {
                    FUN_1A147();
                    FUN_0722B();
                    x = g_C28E + i % 2 * 136 + j * 29 + 54;
                    y = g_C28C + i / 2 * 47 + 28;
                    if (g_C294 != -1) FUN_181FC(1, &standard_mouse_regions[0]);
                    pic = FUN_07D1E(g_998E, 1);
                    FUN_616D0(wizard_records[0].heroes[i].items[j], x + 8, y + 8);
                    if (g_C294 != -1) FUN_181FC(1, &standard_mouse_regions[1]);
                    FUN_224B9(FUN_57E27, 1);
                    FUN_58266();
                    FUN_1A147();
                    FUN_7B286();
                    break;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (-g_C282[i] == input && wizard_records[g_BD8C].vault_items[i] > -1) {
                FUN_0722B();
                FUN_1A147();
                if (g_C294 != -1) FUN_181FC(1, &standard_mouse_regions[0]);
                pic = FUN_07D1E(g_998E, 1);
                FUN_616D0(wizard_records[0].vault_items[i], g_C28E + i * 21 + 59, g_C28C + 179);
                if (g_C294 != -1) FUN_181FC(1, &standard_mouse_regions[1]);
                FUN_224B9(FUN_57E27, 1);
                FUN_58266();
                FUN_1A147();
                FUN_7B286();
                break;
            }
        }
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 3; j++) {
                if (g_C276[i][j] == input) {
                    FUN_071FF();
                    FUN_1A147();
                    FUN_58724(i, j);
                    FUN_224B9(FUN_57E27, 1);
                    FUN_1A147();
                    FUN_7B286();
                    break;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (g_C282[i] == input) {
                FUN_071FF();
                FUN_1A147();
                FUN_58724(6, i);
                FUN_224B9(FUN_57E27, 1);
                FUN_1A147();
                FUN_7B286();
                break;
            }
        }
        if (input == g_C290 && g_C294 > -1) {
            FUN_22515();
            FUN_071FF();
            FUN_1A147();
            FUN_585CC();
            FUN_1A147();
            FUN_7B286();
            FUN_224B9(FUN_57E27, 1);
        }
        if (done == 0) {
            FUN_57E27();
            FUN_06DC3();
            if (g_C294 == -1) FUN_0726C(1);
        }
    }
    FUN_1E9D3();
    FUN_1A147();
    FUN_22515();
    g_9990 = 2;
    screen_transition = 3;
}

void far FUN_57E27(void)
{
    FUN_57E31();
}

void far FUN_57E31(void)
{
    int x, y, x1, y1, x2, y2;
    struct Wizard_Hero *hero;
    char colors[6];
    int kind;
    int i, j;
    FUN_181FC(1, g_C294 > -1 ? &standard_mouse_regions[1] : &standard_mouse_regions[0]);
    FUN_1278A();
    FUN_1295D();
    FUN_13913(g_C28E, g_C28C, g_958C);
    for (i = 0; i < 6; i++) {
        hero = &wizard_records[g_BD8C].heroes[i];
        if (hero->unit_idx > -1) {
            kind = unit_list[hero->unit_idx].unit_type;
            FUN_58DD2(i, &x1, &y1, &x2, &y2);
            FUN_13913(x1, y1, g_958A);
            FUN_13913(x1 + 1, y1 + 1, g_95F4[i]);
            colors[0] = 0xe1; colors[1] = 0xb3;
            FUN_0C6BD(1, colors);
            FUN_0C54E(1, 15, 0, 0);
            FUN_0C62F(0);
            FUN_0CC63(x1 + 37, y1, hero->name);
            for (j = 0; j < 3; j++) {
                if (hero->items[j] > -1) {
                    FUN_61AD4(hero->items[j], g_C25E);
                    FUN_152D2(x1 + j * 29 + 40, y1 + 15, g_C25E);
                } else {
                    FUN_13913(x1 + j * 29 + 41, y1 + 17, g_9578[hero->item_slots[j]]);
                    help_regions[5 + i * 3 + j].help_entry = hero->item_slots[j] + 0x246;
                }
            }
            if (g_C292 > -1) {
                if (FUN_5839E(g_C292, i) == 1) {
                    colors[0] = 0xe1; colors[1] = 0x9d;
                    FUN_0C6BD(1, colors);
                    FUN_0C54E(1, 15, 0, 0);
                    FUN_0C62F(0);
                    FUN_0CC63(x1 + 37, y1 + 7, "Same Location");
                } else {
                    FUN_0C54E(1, 2, 0, 0);
                    FUN_0C701(0xe1);
                    FUN_0CC63(x1 + 37, y1 + 7, "Item Teleport");
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (wizard_records[g_BD8C].vault_items[i] > -1) {
            x = g_C28E + i * 21 + 52;
            y = g_C28C + 170;
            FUN_61AD4(wizard_records[g_BD8C].vault_items[i], g_C25E);
            FUN_152D2(x, y, g_C25E);
        }
    }
    if (wizard_records[g_BD8C].gold > 19999 || wizard_records[g_BD8C].mana > 19999)
        FUN_0C54E(0, 0, 0, 0);
    else FUN_0C54E(1, 0, 0, 0);
    FUN_0C62F(0);
    FUN_0C701(0xe1);
    FUN_0CA4C(g_C28E + 166, g_C28C + 164, wizard_records[0].gold);
    FUN_0CA4C(g_C28E + 200, g_C28C + 164, wizard_records[0].mana);
    FUN_0C54E(0, 0, 0, 0);
    FUN_0C62F(0);
    FUN_0CC63(g_C28E + 169, g_C28C + 164, "GP");
    FUN_0CC63(g_C28E + 203, g_C28C + 164, "MP");
    FUN_13D2C(g_9588, 0);
    FUN_13913(g_C28E + 219, g_C28C + 155, g_9588);
    FUN_13D2C(g_9586, 0);
    FUN_13913(g_C28E + 219, g_C28C + 175, g_9586);
    if (g_C294 > -1) {
        x = FUN_187EA() - 5;
        y = FUN_187F5() - 5;
        FUN_58567(x, y, g_C294);
    }
    FUN_61E5C();
}

void far FUN_58266(void)
{
    int i, hero;
    text_buf = FUN_07AD2(100);
    text_part_buf = FUN_07B09(100);
    g_C282 = FUN_07B09(8);
    for (i = 0; i < 6; i++)
        g_C276[i] = FUN_07B09(6);
    g_C274 = FUN_07B09(12);
    g_C25E = FUN_07D1E(g_998E, 30);
    g_958C = FUN_08283("ARMYLIST", 5, g_998E);
    g_958A = FUN_08283("ARMYLIST", 6, g_998E);
    g_9588 = FUN_08283("ARMYLIST", 7, g_998E);
    g_9586 = FUN_08283("ARMYLIST", 8, g_998E);
    for (i = 0; i < 6; i++) {
        hero = wizard_records[g_BD8C].heroes[i].unit_idx;
        if (hero > -1 && unit_list[hero].owner != -1)
            g_95F4[i] = FUN_08283("PORTRAIT", unit_types[unit_list[hero].unit_type].building_1_or_portrait, g_998E);
    }
}

int far FUN_5839E(int a, int b)
{
    int result;
    if (b == 6) return 1;
    if (a == 6) {
        if (unit_list[wizard_records[0].heroes[b].unit_idx].x == wizard_fortresses->x &&
            unit_list[wizard_records[0].heroes[b].unit_idx].y == wizard_fortresses->y &&
            unit_list[wizard_records[0].heroes[b].unit_idx].plane == wizard_fortresses->plane)
            return 1;
        else return 0;
    }
    if (a == 7) {
        if (unit_list[wizard_records[0].heroes[b].unit_idx].x == g_C304 &&
            unit_list[wizard_records[0].heroes[b].unit_idx].y == g_C302 &&
            unit_list[wizard_records[0].heroes[b].unit_idx].plane == g_C300)
            return 1;
        else return 0;
    }
    if (unit_list[wizard_records[0].heroes[a].unit_idx].x == unit_list[wizard_records[0].heroes[b].unit_idx].x &&
           unit_list[wizard_records[0].heroes[a].unit_idx].y == unit_list[wizard_records[0].heroes[b].unit_idx].y &&
           unit_list[wizard_records[0].heroes[a].unit_idx].plane == unit_list[wizard_records[0].heroes[b].unit_idx].plane)
        result = 1;
    else
        result = 0;
    return result;
}

void far FUN_58567(int x, int y, int item)
{
    FUN_61AD4(item, g_C25E);
    FUN_1530B(x, y, g_C25E);
    FUN_08211(text_buf, 0, &item_list[item]);
    FUN_0CB97(x + 12, y + 19, text_buf);
}

void far FUN_585CC(void)
{
    int saved, x, y;
    int amount;
    FUN_1E9D3();
    FUN_181FC(1, &standard_mouse_regions[0]);
    saved = g_C294;
    g_C294 = -1;
    FUN_57E27();
    g_C294 = saved;
    x = g_C28E + 18;
    y = g_C28C + 160;
    FUN_58567(x, y, g_C294);
    FUN_06DC3();
    FUN_127E3();
    amount = item_list[g_C294].cost / 2;
    strcpy(text_buf, "Do you want to destroy your \002");
    FUN_08211(text_part_buf, 0, &item_list[g_C294]);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, "\001 and gain ");
    itoa(amount, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, " mana crystals?");
    FUN_181FC(1, &standard_mouse_regions[0]);
    if (FUN_CF300(text_buf) == 1) {
        FUN_404EC(g_BD8C, amount);
        item_list[g_C294].cost = -1;
        g_C292 = -1;
        g_C294 = -1;
        FUN_181FC(1, &standard_mouse_regions[0]);
    } else FUN_181FC(1, &standard_mouse_regions[1]);
}

void far FUN_58724(int slot, int idx)
{
    int flag;
    int *p;
    int ok;
    if (slot == 6) p = wizard_records[g_BD8C].vault_items;
    else p = wizard_records[g_BD8C].heroes[slot].items;
    if (g_C294 == -1) {
        if (p[idx] > -1) {
            ok = 1;
            if (slot != 6)
                if (FUN_58E29(slot, p[idx]) == 0) ok = 0;
            if (ok == 1) {
                g_C292 = slot;
                g_C294 = p[idx];
                p[idx] = -1;
                FUN_181FC(1, &standard_mouse_regions[1]);
            }
        }
    } else {
        flag = 0;
        if (p[idx] < 0) {
            if (wizard_records[g_BD8C].heroes[slot].item_slots[idx] == 3 &&
                (item_list[g_C294].slot == 1 || item_list[g_C294].slot == 4))
                flag = 1;
            if (wizard_records[0].heroes[slot].item_slots[idx] == 2 &&
                (item_list[g_C294].slot == 1 || item_list[g_C294].slot == 2))
                flag = 1;
            if (item_list[g_C294].slot == wizard_records[0].heroes[slot].item_slots[idx])
                flag = 1;
            if (slot == 6) flag = 1;
        } else {
            if (slot == 6) flag = 1;
            if (item_list[g_C294].slot == item_list[p[idx]].slot)
                flag = 1;
            if (wizard_records[0].heroes[slot].item_slots[idx] == 3 &&
                (item_list[g_C294].slot == 1 || item_list[g_C294].slot == 4))
                flag = 1;
            if (wizard_records[0].heroes[slot].item_slots[idx] == 2 &&
                (item_list[g_C294].slot == 1 || item_list[g_C294].slot == 2))
                flag = 1;
        }
        if (flag != 1) return;
        ok = 1;
        if (slot != 6 && p[idx] > -1) {
            if (FUN_58E29(slot, p[idx]) == 0) {
                ok = 0;
                flag = 0;
            }
        }
        if (ok == 1) {
            if (FUN_5839E(g_C292, slot) == 1) {
                flag = 1;
            } else if (wizard_records[g_BD8C].mana >= 20) {
                FUN_181FC(1, &standard_mouse_regions[0]);
                FUN_06DC3();
                strcpy(text_buf, "Do you wish to make this transfer at a cost of \002");
                itoa(20, text_part_buf, 10);
                strcat(text_buf, text_part_buf);
                strcat(text_buf, " mana crystals\001?");
                flag = FUN_CF300(text_buf);
                FUN_181FC(1, &standard_mouse_regions[1]);
                if (flag == 1)
                    wizard_records[g_BD8C].mana = wizard_records[g_BD8C].mana - 20;
            } else {
                FUN_181FC(1, &standard_mouse_regions[0]);
                FUN_127E3();
                FUN_06DC3();
                FUN_CF622("You do not have enough mana crystals to transfer this item.");
                FUN_181FC(1, &standard_mouse_regions[1]);
                flag = 0;
            }
        }
        if (p[idx] < 0) {
            if (flag == 1) {
                g_C292 = -1;
                p[idx] = g_C294;
                g_C294 = -1;
                FUN_181FC(1, &standard_mouse_regions[0]);
            }
        } else if (flag == 1) {
            FUN_181FC(1, &standard_mouse_regions[1]);
            FUN_102E1(p + idx, &g_C294);
            g_C292 = slot;
        }
    }
}

void far FUN_58B3D(void)
{
    int x, y, x1, y1, x2, y2;
    int i, j;
    for (i = 0; i < 6; i++) {
        g_C276[i][0] = -1000;
        g_C276[i][1] = -1000;
        g_C276[i][2] = -1000;
        g_C274[i] = -1000;
        if (wizard_records[0].heroes[i].unit_idx > -1) {
            FUN_58DD2(i, &x1, &y1, &x2, &y2);
            g_C274[i] = FUN_1DCC9(x1, y1, x2, y2, "", -1);
            for (j = 0; j < 3; j++)
                g_C276[i][j] = FUN_1DCC9(x1 + j * 29 + 40, y1 + 16, x1 + j * 29 + 61, y1 + 33, "", -1);
        }
    }
    for (i = 0; i < 4; i++) {
        x = g_C28E + i * 21 + 52;
        y = g_C28C + 172;
        g_C282[i] = FUN_1DCC9(x, y, x + 19, y + 15, "", -1);
    }
    g_C28A = -1000;
    g_C288 = -1000;
    if (g_C294 == -1) {
        g_C28A = FUN_1DB79(g_C28E + 219, g_C28C + 155, "", g_9588, "A", -1);
        g_C288 = FUN_1DB79(g_C28E + 219, g_C28C + 175, "", g_9586, "O", -1);
    }
    g_C290 = FUN_1DCC9(g_C28E + 9, g_C28C + 155, g_C28E + 48, g_C28C + 189, "", -1);
    g_C286 = FUN_1DCC9(g_C28E, g_C28C, g_C28E + 283, g_C28C + 195, "", -1);
    g_C284 = FUN_1DCC9(0, 0, 319, 199, "", -1);
}

void far FUN_58D6D(int p1, int * p2)
{
    int i;
    if (p1 > 6) p1 = 6;
    g_C26C = 1;
    g_C272 = p1;
    g_C26E = 0;
    for (i = 0; i < p1; i++)
        g_C260[i] = p2[i];
    FUN_578B0();
    screen_transition = 0;
    g_C270 = -1;
    FUN_181FC(1, &standard_mouse_regions[0]);
    g_C26C = 0;
}

void far FUN_58DD2(int n, int *x1, int *y1, int *x2, int *y2)
{
    *x1 = g_C28E + (n % 2) * 135 + 14;
    *y1 = g_C28C + (n / 2) * 46 + 12;
    *x2 = *x1 + 32;
    *y2 = *y1 + 32;
}

int far FUN_58E29(int slot, int item)
{
    int ok, count, flag, any, self, unused;
    unsigned long flags;
    int other;
    int units[9];
    int unit, i;
    unit = wizard_records[g_BD8C].heroes[slot].unit_idx;
    if (unit == -1) return 1;
    ok = 0;
    unused = 0;
    flag = FUN_ED6A5(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    if (flag == 1) {
        FUN_453FB(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane, unit_list[unit].owner,
                  &count, units);
        for (i = 0; i < count; i++)
            if (units[i] != unit && unit_types[unit_list[units[i]].unit_type].transport_capacity > 0)
                flag = 0;
    }
    if (flag == 1) {
        for (i = 0; i < 3; i++) {
            other = wizard_records[g_BD8C].heroes[slot].items[i];
            if (other > -1 && other != item) {
                flags = item_list[other].powers;
                if ((flags & 0x100) || (flags & 0x20000L))
                    flag = 0;
            }
        }
    }
    if (flag == 1 && g_C294 > -1) {
        flags = item_list[g_C294].powers;
        if ((flags & 0x100) || (flags & 0x20000L))
            flag = 0;
    }
    if (flag == 1) {
        FUN_453FB(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane, unit_list[unit].owner,
                  &count, units);
        self = 0;
        if (FUN_51C3C(unit) == 1 || FUN_51DAF(unit) == 1)
            self = 1;
        any = 0;
        for (i = 0; i < count; i++)
            if (units[i] != unit)
                if (FUN_51C3C(units[i]) == 1 || FUN_51DAF(units[i]) == 1)
                    any = 1;
        if (any == 0 && self == 0) {
            flags = item_list[item].powers;
            ok = 1;
            if (flags & 0x20000L)
                if (FUN_51C9B(unit) == 1 || FUN_51DB8(unit) == 1 || self == 1)
                    ok = 0;
            if (flags & 0x100)
                if (FUN_51BBC(unit) == 1 || FUN_51E11(unit) == 1 || self == 1)
                    ok = 0;
            if (FUN_51BBC(unit) == 1 || FUN_51C9B(unit) == 1)
                ok = 0;
        }
    }
    if (ok == 1) {
        FUN_CF622("This unit will drown if the item is removed.");
        return 0;
    }
    return 1;
}

