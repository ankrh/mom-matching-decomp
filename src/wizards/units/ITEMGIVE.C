/*
 * Items given to a player, and the computer wizards' sharing of items among their heroes.
 */
#include "GLOBALS.H"
char message_buffer[154];

/* Gives a player new items (item_list indices): those of heroes slain in combat, by a spell or by
   an earthquake, or a computer wizard's item made by Enchant Item or Create Artifact. The human
   player is told so and places them on the hero item screen, a computer wizard hands them out. */
void far Give_Items_To_Player(int player, int num_items, int *items)
{
    if (num_items > 0) {
        if (player == PLAYER_HUMAN) {
            Reset_Screen_Space();
            Redraw_And_Show_Main_Screen();
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_HERO_DIED_ITEMS, 1, MESSAGE_RECORD_SIZE);
            Show_Warning(message_buffer);
            Dissolve_To_Main_Screen();
            Hero_Items_Place_New_Items(num_items, items);
            cur_screen = SCREEN_MAIN;
            Dissolve_To_Main_Screen();
        } else {
            AI_Distribute_Hero_Items(player, num_items, items);
        }
    }
}

/* Destroys an item: a cost of 0 marks its item_list record unused. */
void far Destroy_Item(int item_idx)
{
    item_list[item_idx].cost = 0;
}

/* Equips a computer wizard's heroes from num_items new items and all the items they already
   carry, highest unit type first; what no hero takes becomes mana at half its cost.
   The neutral player destroys the new items.
   Changed in CP 1.60 (W294AI): the items in the computer wizard's vault join the pool, and those no
   hero takes go into the vault, only those it has no room for becoming mana. */
void far AI_Distribute_Hero_Items(int player, int num_items, int *items)
{
    int pool_count;
    int k;
    int num_heroes;
    int pool[40];
    int hero_units[MAX_HIRED_HEROES];  /* unit_list indices */
    int i;

    if (player == PLAYER_NEUTRAL) {
        for (i = 0; i < num_items; i++)
            Destroy_Item(items[i]);
        return;
    }
    num_heroes = 0;
    pool_count = 0;
    for (i = 0; i < num_items; i++) {
        pool[pool_count] = items[i];
        pool_count++;
    }
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            hero_units[num_heroes] = wizard_records[player].heroes[i].unit_idx;
            num_heroes++;
            for (k = 0; k < NUM_HERO_ITEMS; k++) {
                if (wizard_records[player].heroes[i].items[k] > -1) {
                    pool[pool_count] = wizard_records[player].heroes[i].items[k];
                    pool_count++;
                    wizard_records[player].heroes[i].items[k] = -1;
                }
            }
        }
    }
    /* bubble sort, highest unit type first */
    if (num_heroes > 1) {
        for (k = 1; k < num_heroes; k++)
            for (i = 0; i < num_heroes - k; i++)
                if (unit_list[hero_units[i]].unit_type < unit_list[hero_units[i + 1]].unit_type)
                    Swap_Ints(&hero_units[i], &hero_units[i + 1]);
    }
    for (i = 0; i < num_heroes; i++)
        AI_Equip_Hero_Best_Items(player, unit_list[hero_units[i]].hero_idx, pool, &pool_count);
    for (i = 0; i < num_heroes; i++)
        AI_Fill_Empty_Hero_Slots(player, unit_list[hero_units[i]].hero_idx, pool, &pool_count);
    for (i = 0; i < pool_count; i++) {
        Add_Mana(player, item_list[pool[i]].cost / 2);
        Destroy_Item(pool[i]);
    }
}

/* Gives each slot of a computer wizard's hero (index into its six) the costliest item of the pool
   that suits it, taking it out: a bow slot prefers a bow, an axe is worth nothing without Thrown,
   Spell Skill or Spell Save nothing to a non-caster. */
void far AI_Equip_Hero_Best_Items(int player, int hero_idx, int *pool, int *pool_count)
{
    int slot;
    int best_worth;
    int best;
    int count;
    int worth;
    int unit_type;
    int i;

    /* best: the costliest item that suits the slot, by its place in the pool, -1 if none */
    count = *pool_count;
    for (slot = 0; slot < NUM_HERO_ITEMS; slot++) {
        unit_type = unit_list[wizard_records[player].heroes[hero_idx].unit_idx].unit_type;
        switch (wizard_records[player].heroes[hero_idx].item_slots[slot]) {
        case ITEM_SLOT_SWORD:
            best = -1;
            best_worth = 0;
            for (i = 0; i < count; i++) {
                if (item_list[pool[i]].type == ITEM_SWORD || item_list[pool[i]].type == ITEM_MACE ||
                    item_list[pool[i]].type == ITEM_AXE) {
                    worth = item_list[pool[i]].cost;
                    if (item_list[pool[i]].type == ITEM_AXE &&
                        unit_types[unit_type].ranged_attack_type != RANGED_THROWN)
                        worth = 0;
                    if ((item_list[pool[i]].spell_skill > 0 || item_list[pool[i]].spell_save > 0) &&
                        hero_stats[player][unit_type].caster == 0)
                        worth = 0;
                    if (worth > best_worth) {
                        best = i;
                        best_worth = worth;
                    }
                }
            }
            break;
        case ITEM_SLOT_BOW:
            best = -1;
            best_worth = 0;
            for (i = 0; i < count; i++) {
                if (item_list[pool[i]].type == ITEM_SWORD || item_list[pool[i]].type == ITEM_MACE ||
                    item_list[pool[i]].type == ITEM_AXE || item_list[pool[i]].type == ITEM_BOW) {
                    worth = item_list[pool[i]].cost;
                    if (item_list[pool[i]].type == ITEM_BOW)
                        worth += 2000;
                    if (item_list[pool[i]].type == ITEM_AXE &&
                        unit_types[unit_type].ranged_attack_type != RANGED_THROWN)
                        worth = 0;
                    if ((item_list[pool[i]].spell_skill > 0 || item_list[pool[i]].spell_save > 0) &&
                        hero_stats[player][unit_type].caster == 0)
                        worth = 0;
                    if (worth > best_worth) {
                        best = i;
                        best_worth = worth;
                    }
                }
            }
            break;
        case ITEM_SLOT_SWORD_OR_STAVE:
            best = -1;
            best_worth = 0;
            for (i = 0; i < count; i++) {
                if (item_list[pool[i]].type == ITEM_SWORD || item_list[pool[i]].type == ITEM_MACE ||
                    item_list[pool[i]].type == ITEM_AXE || item_list[pool[i]].type == ITEM_STAFF ||
                    item_list[pool[i]].type == ITEM_WAND) {
                    worth = item_list[pool[i]].cost;
                    if (item_list[pool[i]].type == ITEM_AXE &&
                        unit_types[unit_type].ranged_attack_type != RANGED_THROWN)
                        worth = 0;
                    if (worth > best_worth) {
                        best = i;
                        best_worth = worth;
                    }
                }
            }
            break;
        case ITEM_SLOT_STAVE:
            best = -1;
            best_worth = 0;
            for (i = 0; i < count; i++) {
                if (item_list[pool[i]].type == ITEM_STAFF || item_list[pool[i]].type == ITEM_WAND) {
                    worth = item_list[pool[i]].cost;
                    if (worth > best_worth) {
                        best = i;
                        best_worth = worth;
                    }
                }
            }
            /* BUG: a computer wizard's hero is given the costliest shield, chain mail or plate
               mail of the pool in its stave slot, and a staff or wand there only when no such
               armor is left. The case has no break, so it falls into ITEM_SLOT_ARMOR, which resets
               best and searches the pool for armor; only AI_Fill_Empty_Hero_Slots then puts a
               staff or wand in a stave slot left empty. Fixed in CP 1.60 (W293FIX). */
        case ITEM_SLOT_ARMOR:
            best = -1;
            best_worth = 0;
            for (i = 0; i < count; i++) {
                if (item_list[pool[i]].type == ITEM_SHIELD || item_list[pool[i]].type == ITEM_CHAIN_MAIL ||
                    item_list[pool[i]].type == ITEM_PLATE_MAIL) {
                    worth = item_list[pool[i]].cost;
                    if (worth > best_worth) {
                        best = i;
                        best_worth = worth;
                    }
                }
            }
            break;
        case ITEM_SLOT_MISC:
            best = -1;
            best_worth = 0;
            for (i = 0; i < count; i++) {
                if (item_list[pool[i]].type == ITEM_MISC) {
                    worth = item_list[pool[i]].cost;
                    if ((item_list[pool[i]].spell_skill > 0 || item_list[pool[i]].spell_save > 0) &&
                        hero_stats[player][unit_type].caster == 0)
                        worth = 0;
                    if (worth > best_worth) {
                        best = i;
                        best_worth = worth;
                    }
                }
            }
            break;
        }
        if (best > -1) {
            wizard_records[player].heroes[hero_idx].items[slot] = pool[best];
            Near_Delete_Record(best, pool, sizeof(int), count);
            count--;
        }
    }
    *pool_count = count;
}

/* Fills each still empty slot of a computer wizard's hero (index into its six) with the
   costliest item of the pool that fits the slot, taking it out of the pool. */
void far AI_Fill_Empty_Hero_Slots(int player, int hero_idx, int *pool, int *pool_count)
{
    int slot;
    int best_worth;
    int best;
    int count;
    int worth;
    int unused_unit_type;
    int i;

    count = *pool_count;
    for (slot = 0; slot < NUM_HERO_ITEMS; slot++) {
        unused_unit_type = unit_list[wizard_records[player].heroes[hero_idx].unit_idx].unit_type;
        if (wizard_records[player].heroes[hero_idx].items[slot] < 0) {
            switch (wizard_records[player].heroes[hero_idx].item_slots[slot]) {
            case ITEM_SLOT_SWORD:
                best = -1;
                best_worth = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[pool[i]].type == ITEM_SWORD || item_list[pool[i]].type == ITEM_MACE ||
                        item_list[pool[i]].type == ITEM_AXE) {
                        worth = item_list[pool[i]].cost;
                        if (worth > best_worth) {
                            best = i;
                            best_worth = worth;
                        }
                    }
                }
                break;
            case ITEM_SLOT_BOW:
                best = -1;
                best_worth = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[pool[i]].type == ITEM_SWORD || item_list[pool[i]].type == ITEM_MACE ||
                        item_list[pool[i]].type == ITEM_AXE || item_list[pool[i]].type == ITEM_BOW) {
                        worth = item_list[pool[i]].cost;
                        if (worth > best_worth) {
                            best = i;
                            best_worth = worth;
                        }
                    }
                }
                break;
            case ITEM_SLOT_SWORD_OR_STAVE:
                best = -1;
                best_worth = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[pool[i]].type == ITEM_SWORD || item_list[pool[i]].type == ITEM_MACE ||
                        item_list[pool[i]].type == ITEM_AXE || item_list[pool[i]].type == ITEM_STAFF ||
                        item_list[pool[i]].type == ITEM_WAND) {
                        worth = item_list[pool[i]].cost;
                        if (worth > best_worth) {
                            best = i;
                            best_worth = worth;
                        }
                    }
                }
                break;
            case ITEM_SLOT_STAVE:
                best = -1;
                best_worth = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[pool[i]].type == ITEM_STAFF || item_list[pool[i]].type == ITEM_WAND) {
                        worth = item_list[pool[i]].cost;
                        if (worth > best_worth) {
                            best = i;
                            best_worth = worth;
                        }
                    }
                }
                break;
            case ITEM_SLOT_ARMOR:
                best = -1;
                best_worth = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[pool[i]].type == ITEM_SHIELD || item_list[pool[i]].type == ITEM_CHAIN_MAIL ||
                        item_list[pool[i]].type == ITEM_PLATE_MAIL) {
                        worth = item_list[pool[i]].cost;
                        if (worth > best_worth) {
                            best = i;
                            best_worth = worth;
                        }
                    }
                }
                break;
            case ITEM_SLOT_MISC:
                best = -1;
                best_worth = 0;
                for (i = 0; i < count; i++) {
                    if (item_list[pool[i]].type == ITEM_MISC) {
                        worth = item_list[pool[i]].cost;
                        if (worth > best_worth) {
                            best = i;
                            best_worth = worth;
                        }
                    }
                }
                break;
            }
            if (best > -1) {
                wizard_records[player].heroes[hero_idx].items[slot] = pool[best];
                Near_Delete_Record(best, pool, sizeof(int), count);
                count--;
            }
        }
    }
    *pool_count = count;
}
