/*
 * FUN_7DAF0: displays a message and processes a list for player zero, or delegates for another player.
 * Destroy_Item: destroys an item, marking its record unused with a cost of 0.
 * FUN_7DB7D: for player 5 clears the listed entries; otherwise pools them with every f_10 slot of wizard_records[p1].f_76, sorts the f_76 types by unit_list f_05 (descending), reassigns via FUN_7DDD5 and FUN_7E443, then credits half of each leftover's f_22 via Add_Mana and clears it.
 * FUN_7DDD5: for each of wizard_records[p1].f_76[p2]'s three slots, picks by its f_16[k] kind the item_list entry in list with the highest f_22 among the allowed f_21 kinds, stores it in f_10[k] and removes it from list (via Near_Delete_Record), updating *pcount.
 * FUN_7E443: for each of wizard_records[p1].f_76[p2]'s three slots still empty (f_10[k] < 0), picks by its f_16[k] kind (1-6) the item_list entry in list with the highest f_22 among that kind's allowed f_21 values, stores it in f_10[k] and removes it from list (via Near_Delete_Record), updating *pcount.
 */
#include "MOM.H"
char message_buffer[154];
void far FUN_7DAF0(int p1, int p2, int * p3)
{
    register int a = p1;
    register int b = p2;
    if (b > 0) {
        if (a == 0) {
            FUN_4A5D0();
            FUN_B16B3();
            FUN_08C3F("message", 0, message_buffer, 0x43, 1, 150);
            FUN_CF636(message_buffer);
            FUN_B16CC();
            Hero_Items_Place_New_Items(b, p3);
            cur_screen = 5;
            FUN_B16CC();
        } else {
            FUN_7DB7D(a, b, p3);
        }
    }
}

/* Destroys an item: a cost of 0 marks its item_list record unused. */
void far Destroy_Item(int item_idx)
{
    item_list[item_idx].cost = 0;
}

void far FUN_7DB7D(int p1, int p2, int *p3)
{
    int count;
    int k;
    int n;
    int list[40];
    int types[6];
    register int i;

    if (p1 == 5) {
        for (i = 0; i < p2; i++)
            Destroy_Item(p3[i]);
        return;
    }
    n = 0;
    count = 0;
    for (i = 0; i < p2; i++) {
        list[count] = p3[i];
        count++;
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[p1].heroes[i].unit_idx > -1) {
            types[n] = wizard_records[p1].heroes[i].unit_idx;
            n++;
            for (k = 0; k < 3; k++) {
                if (wizard_records[p1].heroes[i].items[k] > -1) {
                    list[count] = wizard_records[p1].heroes[i].items[k];
                    count++;
                    wizard_records[p1].heroes[i].items[k] = -1;
                }
            }
        }
    }
    if (n > 1) {
        for (k = 1; k < n; k++)
            for (i = 0; i < n - k; i++)
                if (unit_list[types[i]].unit_type < unit_list[types[i + 1]].unit_type)
                    Swap_Ints(&types[i], &types[i + 1]);
    }
    for (i = 0; i < n; i++)
        FUN_7DDD5(p1, unit_list[types[i]].hero_idx, list, &count);
    for (i = 0; i < n; i++)
        FUN_7E443(p1, unit_list[types[i]].hero_idx, list, &count);
    for (i = 0; i < count; i++) {
        Add_Mana(p1, item_list[list[i]].cost / 2);
        Destroy_Item(list[i]);
    }
}

void far FUN_7DDD5(int p1, int p2, int *list, int *pcount)
{
    int k;
    int best;
    int bestIdx;
    int count;
    int val;
    int type;
    register int i;

    count = *pcount;
    for (k = 0; k < 3; k++) {
        type = unit_list[wizard_records[p1].heroes[p2].unit_idx].unit_type;
        switch (wizard_records[p1].heroes[p2].item_slots[k]) {
        case 1:
            bestIdx = -1;
            best = 0;
            for (i = 0; i < count; i++) {
                if (item_list[list[i]].type == 0 || item_list[list[i]].type == 1 ||
                    item_list[list[i]].type == 2) {
                    val = item_list[list[i]].cost;
                    if (item_list[list[i]].type == 2 && unit_types[type].ranged_attack_type != 100)
                        val = 0;
                    if ((item_list[list[i]].spell_skill > 0 || item_list[list[i]].spell_save > 0) &&
                        hero_stats[p1][type].caster == 0)
                        val = 0;
                    if (val > best) {
                        bestIdx = i;
                        best = val;
                    }
                }
            }
            break;
        case 2:
            bestIdx = -1;
            best = 0;
            for (i = 0; i < count; i++) {
                if (item_list[list[i]].type == 0 || item_list[list[i]].type == 1 ||
                    item_list[list[i]].type == 2 || item_list[list[i]].type == 3) {
                    val = item_list[list[i]].cost;
                    if (item_list[list[i]].type == 3)
                        val += 2000;
                    if (item_list[list[i]].type == 2 && unit_types[type].ranged_attack_type != 100)
                        val = 0;
                    if ((item_list[list[i]].spell_skill > 0 || item_list[list[i]].spell_save > 0) &&
                        hero_stats[p1][type].caster == 0)
                        val = 0;
                    if (val > best) {
                        bestIdx = i;
                        best = val;
                    }
                }
            }
            break;
        case 3:
            bestIdx = -1;
            best = 0;
            for (i = 0; i < count; i++) {
                if (item_list[list[i]].type == 0 || item_list[list[i]].type == 1 ||
                    item_list[list[i]].type == 2 || item_list[list[i]].type == 4 ||
                    item_list[list[i]].type == 5) {
                    val = item_list[list[i]].cost;
                    if (item_list[list[i]].type == 2 && unit_types[type].ranged_attack_type != 100)
                        val = 0;
                    if (val > best) {
                        bestIdx = i;
                        best = val;
                    }
                }
            }
            break;
        case 4:
            bestIdx = -1;
            best = 0;
            for (i = 0; i < count; i++) {
                if (item_list[list[i]].type == 4 || item_list[list[i]].type == 5) {
                    val = item_list[list[i]].cost;
                    if (val > best) {
                        bestIdx = i;
                        best = val;
                    }
                }
            }
        case 5:
            bestIdx = -1;
            best = 0;
            for (i = 0; i < count; i++) {
                if (item_list[list[i]].type == 7 || item_list[list[i]].type == 8 ||
                    item_list[list[i]].type == 9) {
                    val = item_list[list[i]].cost;
                    if (val > best) {
                        bestIdx = i;
                        best = val;
                    }
                }
            }
            break;
        case 6:
            bestIdx = -1;
            best = 0;
            for (i = 0; i < count; i++) {
                if (item_list[list[i]].type == 6) {
                    val = item_list[list[i]].cost;
                    if ((item_list[list[i]].spell_skill > 0 || item_list[list[i]].spell_save > 0) &&
                        hero_stats[p1][type].caster == 0)
                        val = 0;
                    if (val > best) {
                        bestIdx = i;
                        best = val;
                    }
                }
            }
            break;
        }
        if (bestIdx > -1) {
            wizard_records[p1].heroes[p2].items[k] = list[bestIdx];
            Near_Delete_Record(bestIdx, (char *)list, 2, count);
            count--;
        }
    }
    *pcount = count;
}

void far FUN_7E443(int p1, int p2, int *list, int *pcount)
{
    int k;
    int bestval;
    int best;
    int count;
    int v;
    int t;
    int i;

    count = *pcount;
    for (k = 0; k < 3; k++) {
        t = unit_list[wizard_records[p1].heroes[p2].unit_idx].unit_type;
        if (wizard_records[p1].heroes[p2].items[k] < 0) {
            switch (wizard_records[p1].heroes[p2].item_slots[k]) {
            case 1:
                best = -1;
                bestval = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[list[i]].type == 0 || item_list[list[i]].type == 1 ||
                        item_list[list[i]].type == 2) {
                        v = item_list[list[i]].cost;
                        if (v > bestval) {
                            best = i;
                            bestval = v;
                        }
                    }
                }
                break;
            case 2:
                best = -1;
                bestval = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[list[i]].type == 0 || item_list[list[i]].type == 1 ||
                        item_list[list[i]].type == 2 || item_list[list[i]].type == 3) {
                        v = item_list[list[i]].cost;
                        if (v > bestval) {
                            best = i;
                            bestval = v;
                        }
                    }
                }
                break;
            case 3:
                best = -1;
                bestval = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[list[i]].type == 0 || item_list[list[i]].type == 1 ||
                        item_list[list[i]].type == 2 || item_list[list[i]].type == 4 ||
                        item_list[list[i]].type == 5) {
                        v = item_list[list[i]].cost;
                        if (v > bestval) {
                            best = i;
                            bestval = v;
                        }
                    }
                }
                break;
            case 4:
                best = -1;
                bestval = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[list[i]].type == 4 || item_list[list[i]].type == 5) {
                        v = item_list[list[i]].cost;
                        if (v > bestval) {
                            best = i;
                            bestval = v;
                        }
                    }
                }
                break;
            case 5:
                best = -1;
                bestval = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[list[i]].type == 7 || item_list[list[i]].type == 8 ||
                        item_list[list[i]].type == 9) {
                        v = item_list[list[i]].cost;
                        if (v > bestval) {
                            best = i;
                            bestval = v;
                        }
                    }
                }
                break;
            case 6:
                best = -1;
                bestval = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[list[i]].type == 6) {
                        v = item_list[list[i]].cost;
                        if (v > bestval) {
                            best = i;
                            bestval = v;
                        }
                    }
                }
                break;
            }
            if (best > -1) {
                wizard_records[p1].heroes[p2].items[k] = list[best];
                Near_Delete_Record(best, (char *)list, 2, count);
                count--;
            }
        }
    }
    *pcount = count;
}

