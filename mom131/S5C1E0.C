/*
 * FUN_5C1E0: fills list with the names, g_97F8 words and values of unit unit's level and experience, hero items (wizard_records slots), item_enchantment_table and hero_abilities hero abilities with their bonuses, casting skill, ranged attack, to-hit, battle_unit movement and ability flags (ability_table, immunity_table, spell_ability_table, attack_flag_table, ranged_attack_abilities, combat_spell_table tables), chaos_channel_abilities and status flags, and unit_enchantment_table enchantments, and stores how many in *count.
 * FUN_5DDD5: fills list with the names, g_97F8 words and values of unit type type's abilities (its unit_types flags against the ability_table, immunity_table, spell_ability_table and attack_flag_table tables, with Roman-numeral or battle_unit numbers appended) and of battle_unit's ranged_attack_abilities entries, and stores how many in *count.
 * FUN_5E5CF: clears five texts, then fills names with item item's item_list bonuses ("+n Attack", g_45FD, Defense, Movement (halved), Resistance, Spell Skill, and "-n" " Spell Save"), its spell_data charges spell ("name x n") and the item_powers powers its f_2E flags hold (name and text), at most five, and stores how many in *count.
 */
#include "MOM.H"
struct Hero_Ability hero_abilities[23] = {{1, 43, 0, 0x203}, {2, 43, 0, 0x203}, {8, 45, 0, 0x204}, {16, 45, 0, 0x204}, {64, 47, 0, 0x205}, {128, 47, 0, 0x205}, {0x200, 46, 0, 0x206}, {0x400, 46, 0, 0x206}, {0x1000, 50, 0, 0x207}, {0x2000, 50, 0, 0x207}, {0x8000, 52, 0, 0x208}, {0x10000, 52, 0, 0x208}, {0x40000, 54, 0, 0x209}, {0x80000, 54, 0, 0x209}, {0x200000, 61, 0, 0x20A}, {0x400000, 61, 0, 0x20A}, {0x1000000, 57, 0, 0x20B}, {0x2000000, 57, 0, 0x20B}, {-0x80000000, 143, 0, 0x273}, {0x4000000, 143, 0, 0x273}, {0x8000000, 58, 0, 0x20C}, {0x10000000, 59, 0, 0x20D}, {0x20000000, 60, 0, 0x20E}};
struct Unit_Ability ability_table[15] = {{g_4064, 2, 14, 0, 0x18C}, {g_4070 + 1, 4, 4, 0, 0x18D}, {g_4070 + 13, 8, 15, 0, 0x18E}, {g_4070 + 26, 16, 16, 0, 0x18F}, {g_4070 + 33, 32, 17, 0, 0x190}, {g_4070 + 48, 64, 18, 0, 0x191}, {g_4070 + 61, 128, 19, 0, 0x192}, {g_40B4 + 7, 0x100, 129, 0, 0x193}, {g_40B4 + 18, 0x200, 21, 0, 0x194}, {g_40B4 + 34, 0x400, 40, 0, 0x195}, {g_40B4 + 49, 0x800, 22, 0, 0x196}, {g_40B4 + 63, 0x1000, 23, 0, 0x197}, {g_40B4 + 76, 0x2000, 24, 0, 0x198}, {g_40B4 + 89, 0x4000, 25, 0, 0x199}, {g_40B4 + 96, -0x8000, 48, 0, 0x19A}};
struct Unit_Ability immunity_table[10] = {{g_4128, 0x400, 127, 0, 0x19B}, {g_4128 + 6, 128, 5, 0, 0x19C}, {g_4128 + 22, 1, 6, 0, 0x19D}, {g_4128 + 36, 2, 7, 0, 0x19E}, {g_4128 + 53, 0x100, 8, 0, 0x19F}, {g_4128 + 69, 4, 9, 0, 0x1A0}, {g_4128 + 87, 8, 10, 0, 0x1A1}, {g_4128 + 106, 16, 11, 0, 0x1A2}, {g_4128 + 120, 32, 12, 0, 0x1A3}, {g_4128 + 135, 64, 49, 0, 0x1A4}};
struct Unit_Ability spell_ability_table[8] = {{g_4128 + 150, 1, 38, 0, 0x1A5}, {g_41C6 + 6, 2, 39, 0, 0x1A6}, {g_41C6 + 22, 4, 41, 0, 0x1A7}, {g_41C6 + 37, 8, 32, 0, 0x1A8}, {g_41C6 + 48, 32, 132, 0, 0x1A9}, {g_41C6 + 65, 16, 131, 0, 0x1AA}, {g_41C6 + 75, 64, 33, 0, 0x1AB}, {g_41C6 + 93, 128, 34, 0, 0x1AC}};
struct Unit_Ability attack_flag_table[11] = {{g_422C + 2, 1, 28, 0, 0x1AD}, {g_40B4 + 103, 2, 29, 0, 0x1AE}, {g_422C + 17, 4, 30, 0, 0x1AF}, {g_422C + 24, 8, 31, 0, 0x1B0}, {g_422C + 35, 16, 140, 0, 0x1B1}, {g_422C + 52, 32, 116, 0, 0x1B2}, {g_422C + 64, 64, 35, 0, 0x1B3}, {g_422C + 73, 128, 27, 0, 0x1B4}, {g_422C + 87, 0x200, 141, 0, 0x1B5}, {g_422C + 99, 0x400, 142, 0, 0x1B6}, {g_422C + 111, 0x800, 133, 0, 0x1B7}};
struct Chaos_Channel_Ability chaos_channel_abilities[3] = {{g_422C + 123, 4, 62, 0x1B8}, {g_422C + 123, 8, 63, 0x1B9}, {g_422C + 123, 16, 64, 0x1BA}};
struct Ranged_Attack_Ability ranged_attack_abilities[6] = {{g_422C + 137, 100, 130, 0x1BB}, {g_422C + 144, 101, 138, 0x1BC}, {g_422C + 156, 102, 137, 0x1BD}, {g_422C + 166, 103, 26, 0x1BE}, {g_422C + 179, 104, 134, 0x1BF}, {g_422C + 189, 105, 135, 0x1C0}};
struct Unit_Spell unit_enchantment_table[32] = {{g_41C6 + 37, 1, 117, 0, 0x1C1}, {g_422C + 200, 2, 118, 0, 0x1C2}, {g_422C + 214, 4, 128, 0, 0x1C3}, {g_422C + 222, 8, 97, 0, 0x1C4}, {g_422C + 236, 16, 67, 0, 0x1C5}, {g_422C + 251, 32, 68, 0, 0x1C6}, {g_422C + 263, 64, 69, 0, 0x1C7}, {g_422C + 274, 128, 70, 0, 0x1C8}, {g_422C + 287, 0x100, 71, 0, 0x1C9}, {g_422C + 301, 0x400, 73, 0, 0x1CA}, {g_422C + 317, 0x200, 72, 0, 0x1CB}, {g_422C + 333, 0x800, 74, 0, 0x1CC}, {g_422C + 344, 0x1000, 75, 0, 0x1CD}, {g_422C + 354, 0x2000, 76, 0, 0x1CE}, {g_422C + 364, 0x4000, 119, 0, 0x1CF}, {g_4070 + 48, 0x8000, 78, 0, 0x1D0}, {g_40B4 + 63, 0x10000, 79, 0, 0x1D1}, {g_422C + 375, 0x20000, 80, 0, 0x1D2}, {g_422C + 382, 0x40000, 81, 0, 0x1D3}, {g_4128 + 120, 0x80000, 82, 0, 0x1D4}, {g_422C + 395, 0x100000, 83, 0, 0x1D5}, {g_422C + 407, 0x200000, 84, 0, 0x1D6}, {g_422C + 423, 0x400000, 85, 0, 0x1D7}, {g_422C + 434, 0x800000, 86, 0, 0x1D8}, {g_422C + 446, 0x1000000, 87, 0, 0x1D9}, {g_422C + 454, 0x2000000, 88, 0, 0x1DA}, {g_422C + 460, 0x4000000, 89, 0, 0x1DB}, {g_422C + 471, 0x8000000, 65, 0, 0x1DC}, {g_422C + 486, 0x10000000, 91, 0, 0x1DD}, {g_422C + 500, 0x20000000, 92, 0, 0x1DE}, {g_422C + 511, 0x40000000, 93, 0, 0x1DF}, {g_422C + 525, -0x80000000, 94, 0, 0x1E0}};
struct Unit_Spell combat_spell_table[15] = {{g_422C + 541, 1, 101, 0, 0x1E1}, {g_422C + 549, 2, 111, 0, 0x1E2}, {g_422C + 559, 4, 112, 0, 0x1E3}, {g_422C + 569, 8, 113, 0, 0x1E4}, {g_422C + 580, 16, 95, 0, 0x1E5}, {g_422C + 588, 32, 96, 0, 0x1E6}, {g_422C + 597, 64, 114, 0, 0x1E7}, {g_422C + 609, 128, 122, 0, 0x1E8}, {g_422C + 609, 0x100, 123, 0, 0x1E9}, {g_422C + 609, 0x200, 124, 0, 0x1EA}, {g_422C + 623, 0x400, 121, 0, 0x1EB}, {g_422C + 634, 0x800, 77, 0, 0x1EC}, {g_422C + 640, 0x1000, 99, 0, 0x1ED}, {g_422C + 644, 0x2000, 100, 0, 0x1EE}, {g_422C + 661, 0x4000, 98, 0, 0x1EF}};
struct Unit_Spell item_enchantment_table[21] = {{g_4128 + 120, 0x80000, 0, 0, 0x22C}, {g_422C + 263, 64, 1, 0, 0x22D}, {g_422C + 634, 0x4000, 2, 0, 0x22E}, {g_422C + 423, 0x400000, 3, 0, 0x22F}, {g_422C + 274, 128, 4, 0, 0x230}, {g_422C + 287, 0x100, 5, 0, 0x231}, {g_422C + 454, 0x2000000, 6, 0, 0x232}, {g_422C + 460, 0x4000000, 7, 0, 0x233}, {g_4070 + 48, 0x8000, 8, 0, 0x234}, {g_422C + 486, 0x10000000, 9, 0, 0x235}, {g_422C + 354, 0x2000, 10, 0, 0x236}, {g_422C + 511, 0x40000000, 11, 0, 0x237}, {g_422C + 525, -0x80000000, 12, 0, 0x238}, {g_422C + 317, 0x200, 13, 0, 0x239}, {g_422C + 301, 0x400, 14, 0, 0x23A}, {g_422C + 222, 8, 15, 0, 0x23B}, {g_422C + 375, 0x20000, 16, 0, 0x23C}, {g_422C + 382, 0x40000, 17, 0, 0x23D}, {g_422C + 200, 2, 21, 0, 0x23E}, {g_422C + 471, 0x8000000, 20, 0, 0x23F}, {g_44CB, 0x20000000, 18, 0, 0x240}};
char *g_3F46[6] = {g_44CB + 8, g_44CB + 16, g_44CB + 24, g_44CB + 32, g_44CB + 38, g_44CB + 50};
char *g_3F52[9] = {g_44CB + 59, g_44CB + 64, g_44CB + 73, g_44CB + 81, g_44CB + 50, g_44CB + 91, g_44CB + 96, g_44CB + 107, g_44CB + 118};
void far FUN_5C1E0(int unit, struct Ability_List *list, int *count)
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

    strcpy(roman[0], g_4070);
    strcpy(roman[1], g_454A);
    strcpy(roman[2], g_454C);
    strcpy(roman[3], g_454F);
    strcpy(roman[4], g_4553);
    type = unit_list[unit].unit_type;
    *count = 0;
    n = 0;
    if (unit_list[unit].level >= 0 && type < 0x9a && (unit_list[unit].mutations & 0x20) == 0) {
        if (unit_list[unit].hero_idx != -1)
            strcpy(list->names[n], g_3F52[unit_list[unit].level]);
        else
            strcpy(list->names[n], g_3F46[unit_list[unit].level]);
        strcat(list->names[n], g_4556);
        itoa(unit_list[unit].experience, buf, 10);
        strcat(list->names[n], buf);
        strcat(list->names[n], g_4559);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[102 + unit_list[unit].level];
        if (unit_list[unit].hero_idx != -1)
            list->help_entries[n] = 0x215 + unit_list[unit].level;
        else
            list->help_entries[n] = 0x20F + unit_list[unit].level;
        n++;
    }
    if (unit_list[unit].hero_idx != -1) {
        owner = unit_list[unit].owner;
        slot = unit_list[unit].hero_idx;
        for (i = 0; i < 3; i++) {
            item = wizard_records[owner].heroes[slot].items[i];
            if (item > -1) {
                FUN_08211(list->names[n], 0, &item_list[item]);
                list->enchantments[n] = -99L;
                list->pictures[n] = item_pictures[item_list[item].picture];
                list->help_entries[n] = item;
            } else {
                strcpy(list->names[n], g_4070);
                list->enchantments[n] = -99L;
                list->pictures[n] = g_97F8[wizard_records[owner].heroes[slot].item_slots[i] - 78];
                list->help_entries[n] = -(wizard_records[owner].heroes[slot].item_slots[i] + 0x240);
            }
            n++;
        }
        for (i = 0; i < 21; i++) {
            if (battle_unit->item_enchantments & item_enchantment_table[i].flag) {
                strcpy(list->names[n], item_enchantment_table[i].name);
                list->enchantments[n] = -1L;
                list->pictures[n] = g_97F8[item_enchantment_table[i].picture - 69];
                list->help_entries[n] = item_enchantment_table[i].help_entry;
                n++;
            }
        }
        for (i = 0; i < 23; i++) {
            flags = hero_stats[owner][type].abilities & hero_abilities[i].flag;
            if (flags) {
                switch (flags) {
                case 1L:
                    strcpy(list->names[n], g_455E);
                    value = (unit_list[unit].level + 1) / 3;
                    break;
                case 2L:
                    strcpy(list->names[n], g_455E);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) / 2;
                    break;
                case 8L:
                    strcpy(list->names[n], g_456B);
                    value = (unit_list[unit].level + 1) * 3;
                    break;
                case 16L:
                    strcpy(list->names[n], g_456B);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 9 / 2;
                    break;
                case 0x40L:
                    strcpy(list->names[n], g_4575);
                    value = (unit_list[unit].level + 1) / 2;
                    break;
                case 0x80L:
                    strcpy(list->names[n], g_4575);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 3 / 4;
                    break;
                case 0x200L:
                    strcpy(list->names[n], g_4581);
                    value = (unit_list[unit].level + 1) * 2;
                    break;
                case 0x400L:
                    strcpy(list->names[n], g_4581);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 3;
                    break;
                case 0x1000L:
                    strcpy(list->names[n], g_458C);
                    value = unit_list[unit].level + 1;
                    break;
                case 0x2000L:
                    strcpy(list->names[n], g_458C);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case 0x8000L:
                    strcpy(list->names[n], g_4599);
                    value = unit_list[unit].level + 1;
                    break;
                case 0x10000L:
                    strcpy(list->names[n], g_4599);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case 0x40000L:
                    strcpy(list->names[n], g_459F);
                    value = unit_list[unit].level + 1;
                    break;
                case 0x80000L:
                    strcpy(list->names[n], g_459F);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case 0x200000L:
                    strcpy(list->names[n], g_45AC);
                    strcat(list->names[n], g_45B1);
                    value = (unit_list[unit].level + 1) * 3;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], g_45B3);
                    value = -1;
                    break;
                case 0x400000L:
                    strcpy(list->names[n], g_45AC);
                    strcat(list->names[n], g_4569);
                    strcat(list->names[n], g_45B1);
                    value = (unit_list[unit].level + 1) * 9 / 2;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], g_45B3);
                    value = -1;
                    break;
                case 0x1000000L:
                    strcpy(list->names[n], g_45B7);
                    value = unit_list[unit].level + 1;
                    break;
                case 0x2000000L:
                    strcpy(list->names[n], g_45B7);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case 0x80000000UL:
                    strcpy(list->names[n], g_45C4);
                    value = unit_list[unit].level + 1;
                    break;
                case 0x04000000L:
                    strcpy(list->names[n], g_45C4);
                    strcat(list->names[n], g_4569);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case 0x08000000L:
                    strcpy(list->names[n], g_4128);
                    value = -1;
                    break;
                case 0x10000000L:
                    strcpy(list->names[n], g_45CC);
                    value = -1;
                    break;
                case 0x20000000L:
                    strcpy(list->names[n], g_45D4);
                    value = -1;
                    break;
                }
                if (unit_list[unit].level >= 0 && value > 0) {
                    itoa(value, buf, 10);
                    strcat(list->names[n], g_45DA);
                    strcat(list->names[n], buf);
                }
                list->enchantments[n] = -1L;
                list->pictures[n] = g_97F8[hero_abilities[i].picture];
                list->help_entries[n] = hero_abilities[i].help_entry;
                n++;
            }
        }
        if (hero_stats[owner][type].caster > 0) {
            strcpy(list->names[n], g_45DD);
            if (unit_list[unit].level >= 0) {
                strcat(list->names[n], g_45B1);
                if (battle_unit->caster > battle_unit->mana) {
                    value = battle_unit->mana;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], g_4556);
                    value = battle_unit->caster;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], g_4559 + 3);
                } else {
                    value = battle_unit->caster;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                }
                strcat(list->names[n], g_45E4);
            }
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[55];
            list->help_entries[n] = 0x22b;
            n++;
        }
    }
    kind = battle_unit->ranged_attack_type / 10;
    if (kind == 1 || kind == 2 || kind == 3) {
        if ((kind == 3 && (battle_units[type].immunities & 0x6000)) ||
            (unit_list[unit].hero_idx != -1 && hero_stats[unit_list[unit].owner][type].caster > 0)) {
        } else {
            if (kind == 1)
                strcpy(list->names[n], g_45E8);
            if (kind == 2) {
                if (battle_unit->ranged_attack_type == 20)
                    strcpy(list->names[n], g_45ED);
                else
                    strcpy(list->names[n], g_45F3);
            }
            if (kind == 3)
                strcpy(list->names[n], g_41C6);
            value = battle_unit->ammo;
            itoa(value, buf, 10);
            if (value > 1)
                strcat(list->names[n], g_422C);
            strcat(list->names[n], g_45FA);
            strcat(list->names[n], buf);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[136];
            list->help_entries[n] = 0x21e;
            n++;
        }
    }
    if (battle_unit->to_hit != 0) {
        value = battle_unit->to_hit;
        itoa(value, buf, 10);
        if (value > 0) {
            strcpy(list->names[n], g_45DA + 1);
            list->pictures[n] = g_97F8[125];
            list->help_entries[n] = 0x21f;
        } else {
            strcpy(list->names[n], g_4070);
            list->pictures[n] = g_97F8[126];
            list->help_entries[n] = 0x220;
        }
        strcat(list->names[n], buf);
        strcat(list->names[n], g_45FD);
        list->enchantments[n] = -1L;
        n++;
    }
    if (battle_unit->construction > 0) {
        strcpy(list->names[n], g_4605);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[0x24];
        list->help_entries[n] = 0x221;
        n++;
    }
    if (battle_unit->scouting > 1) {
        strcpy(list->names[n], g_4612);
        value = battle_unit->scouting;
        strcpy(buf, roman[value]);
        strcat(list->names[n], g_45B1);
        strcat(list->names[n], buf);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[0x25];
        list->help_entries[n] = 0x222;
        n++;
    }
    if (battle_unit->movement_flags & 0x80) {
        strcpy(list->names[n], g_44CB);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_9792;
        list->help_entries[n] = 0x223;
        n++;
    }
    if (battle_unit->movement_flags & 0x10) {
        strcpy(list->names[n], g_461B);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[0];
        list->help_entries[n] = 0x224;
        n++;
    }
    if ((battle_unit->movement_flags & 0x20) && (battle_unit->movement_flags & 0x40)) {
        strcpy(list->names[n], g_4627);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[20];
        list->help_entries[n] = 0x225;
        n++;
    } else {
        if (battle_unit->movement_flags & 0x40) {
            strcpy(list->names[n], g_4633);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[2];
            list->help_entries[n] = 0x226;
            n++;
        }
        if (battle_unit->movement_flags & 0x20) {
            strcpy(list->names[n], g_463F);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[1];
            list->help_entries[n] = 0x227;
            n++;
        }
    }
    for (i = 0; i < 15 && n < 0x27; i++) {
        if (battle_unit->abilities & ability_table[i].flag) {
            strcpy(list->names[n], ability_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[ability_table[i].picture];
            list->help_entries[n] = ability_table[i].help_entry;
            n++;
        }
    }
    if (unit_types[type].immunities & 0x1800) {
        strcpy(list->names[n], g_4648);
        value = 0;
        if (unit_types[type].immunities & 0x1000)
            value = 2;
        if (unit_types[type].immunities & 0x800)
            value++;
        itoa(value, buf, 10);
        strcat(list->names[n], g_45B1);
        strcat(list->names[n], buf);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[139];
        list->help_entries[n] = 0x228;
        n++;
    }
    if (unit_types[type].immunities & 0x6000) {
        strcpy(list->names[n], g_45DD);
        strcat(list->names[n], g_45B1);
        if (battle_unit->caster > battle_unit->mana) {
            value = battle_unit->mana;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
            strcat(list->names[n], g_4556);
            value = battle_unit->caster;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
            strcat(list->names[n], g_4559 + 3);
        } else {
            value = battle_unit->caster;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
        }
        strcat(list->names[n], g_45E4);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[55];
        list->help_entries[n] = 0x22b;
        n++;
    }
    for (i = 0; i < 10 && n < 0x27; i++) {
        if (unit_types[type].immunities & immunity_table[i].flag) {
            strcpy(list->names[n], immunity_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[immunity_table[i].picture];
            list->help_entries[n] = immunity_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 8 && n < 0x27; i++) {
        if (spell_ability_table[i].flag & (signed char)battle_unit->spell_abilities) {
            strcpy(list->names[n], spell_ability_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[spell_ability_table[i].picture];
            list->help_entries[n] = spell_ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 11 && n < 0x27; i++) {
        if (battle_unit->attack_flags & attack_flag_table[i].flag) {
            strcpy(list->names[n], attack_flag_table[i].name);
            if (attack_flag_table[i].flag == 4) {
                value = battle_unit->poison_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
            }
            if (attack_flag_table[i].flag == 0x80) {
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
            }
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[attack_flag_table[i].picture];
            list->help_entries[n] = attack_flag_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 6 && n < 0x27; i++) {
        if (battle_unit->ranged_attack_type == ranged_attack_abilities[i].ranged_attack_type) {
            strcpy(list->names[n], ranged_attack_abilities[i].name);
            value = battle_unit->range;
            if (ranged_attack_abilities[i].ranged_attack_type == 0x67 || ranged_attack_abilities[i].ranged_attack_type == 0x69) {
                value = battle_unit->ability_strength;
            }
            itoa(value, buf, 10);
            strcat(list->names[n], g_45B1);
            strcat(list->names[n], buf);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[ranged_attack_abilities[i].picture];
            list->help_entries[n] = ranged_attack_abilities[i].help_entry;
            n++;
            if (ranged_attack_abilities[i].ranged_attack_type == 0x68) {
                strcpy(list->names[n], ranged_attack_abilities[i + 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1L;
                list->pictures[n] = g_97F8[ranged_attack_abilities[i + 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i + 1].help_entry;
                n++;
                strcpy(list->names[n], ranged_attack_abilities[i - 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1L;
                list->pictures[n] = g_97F8[ranged_attack_abilities[i - 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i - 1].help_entry;
                n++;
            }
        }
    }
    for (i = 0; i < 15 && n < 0x27; i++) {
        if ((long)battle_unit->combat_spells & combat_spell_table[i].flag) {
            strcpy(list->names[n], combat_spell_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[combat_spell_table[i].picture];
            list->help_entries[n] = combat_spell_table[i].help_entry;
            n++;
        }
    }
    bits = unit_list[unit].mutations;
    for (i = 0; i < 3 && n < 0x27; i++) {
        if (chaos_channel_abilities[i].flag & bits) {
            strcpy(list->names[n], chaos_channel_abilities[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = g_97F8[chaos_channel_abilities[i].picture];
            list->help_entries[n] = chaos_channel_abilities[i].help_entry;
            n++;
        }
    }
    bits = unit_list[unit].mutations;
    if (bits & 0x20) {
        strcpy(list->names[n], g_40B4);
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[120];
        list->help_entries[n] = 0x229;
        n++;
    }
    bits = unit_list[unit].mutations;
    if (bits & 0xC0) {
        strcpy(list->names[n], "Stasis");
        list->enchantments[n] = -1L;
        list->pictures[n] = g_97F8[115];
        list->help_entries[n] = 0x22a;
        n++;
    }
    flags2 = unit_list[unit].enchantments;
    for (i = 0; i < 32 && n < 0x27; i++) {
        if (flags2 & unit_enchantment_table[i].flag) {
            strcpy(list->names[n], unit_enchantment_table[i].name);
            list->enchantments[n] = unit_enchantment_table[i].flag;
            list->pictures[n] = g_97F8[unit_enchantment_table[i].picture];
            list->help_entries[n] = unit_enchantment_table[i].help_entry;
            n++;
        }
    }
    *count = n;
}

struct Item_Power item_powers[32] = {{"Vampiric", ", life draining", 1}, {g_422C + 156, ", armor piercing", 4}, {"Cloak of Fear", ", as cloak of fear spell", 8}, {g_422C + 52, ", resist or be disintegrated", 16}, {"Wraithform", ", as wraithform spell", 32}, {g_40B4 + 76, ", as regeneration spell", 64}, {g_4627, ", as pathfinding spell", 128}, {g_422C + 287, ", as water walking spell", 0x100}, {g_422C + 317, ", as resist elements spell", 0x200}, {g_422C + 301, ", as elemental armor spell", 0x400}, {"Doom", ", ignores armor", 0x800}, {g_422C + 354, ", as swiftness spell", 0x2000}, {g_422C + 634, ", doubles attacks", 0x4000}, {g_4070 + 48, ", as the invisibility spell", 0x8000}, {"Death", ", save at -3 or die", 0x10000}, {g_422C + 375, ", as flight spell", 0x20000}, {g_422C + 382, ", as resist magic spell", 0x40000}, {g_4128 + 120, ", as magic immunity spell", 0x80000}, {g_422C + 99, ", target loses 2-20 mana", 0x1000000}, {"Holy Avenger", ", as bless & dispel evil spell", 0x200000}, {g_422C + 423, ", as true sight spell", 0x400000}, {"Phantasmal", ", ignores armor & illusion attacks", 0x800000}, {"Flaming", ", +3 attack strength", 0x100000}, {g_422C + 454, ", as bless spell", 0x2000000}, {g_422C + 460, ", as lion heart spell", 0x4000000}, {"Stoning", ", resist at -1 or be stoned", 0x1000}, {g_422C + 486, ", as planar travel spell", 0x10000000}, {g_44CB, ", as merging spell", 0x20000000}, {g_422C + 511, ", as righteousness spell", 0x40000000}, {g_422C + 525, ", as invulnerability spell", 0x80000000}, {g_422C + 200, ", as guardian wind spell", 2}, {g_422C + 471, ", as giant strength spell", 0x8000000}};
char g_4064[12] = "Large Shield";
char g_4070[68] = "\000Plane Shift\000Wall Crusher\000Healer\000Create Outpost\000Invisibility\000Create ";
char g_40B4[116] = "Undead\000Long Range\000Land Corruption\000Meld With Node\000Non Corporeal\000Wind Walking\000Regeneration\000Purify\000Negate First Strike";
char g_4128[158] = "Lucky\000Poison Immunity\000Fire Immunity\000Stoning Immunity\000Weapon Immunity\000Missiles Immunity\000Illusions Immunity\000Cold Immunity\000Magic Immunity\000Death Immunity\000Healing ";
char g_41C6[102] = "Spell\000Fire Ball Spell\000Doombolt Spell\000Immolation\000Cause Fear Spell\000Web Spell\000Resistance To All\000Holy Bonu";
char g_422C[671] = "s\000Armor Piercing\000Poison\000Life Steal\000Automatic Damage\000Destruction\000Illusion\000Stoning Touch\000Death Touch\000Power Drain\000Dispel Evil\000Chaos Channel\000Thrown\000Fire Breath\000Lightning\000Stoning Gaze\000Doom Gaze\000Death Gaze\000Guardian Wind\000Berserk\000Cloak Of Fear\000Black Channels\000Wraith Form\000Regenerate\000Path Finding\000Water Walking\000Elemental Armor\000Resist Elements\000Stone Skin\000Iron Skin\000Endurance\000Spell Lock\000Flight\000Resist Magic\000Flame Blade\000Eldritch Weapon\000True Sight\000Holy Weapon\000Heroism\000Bless\000Lion Heart\000Giant Strength\000Planar Travel\000Holy Armor\000Righteousness\000Invulnerability\000Vertigo\000Confusion\000Whirlwind\000Mind Storm\000Shatter\000Weakness\000Black Sleep\000Warp Creature\000Mind Twist\000Haste\000Web\000Creature Binding\000Posession";
char g_44CB[127] = "Merging\000Recruit\000Regular\000Veteran\000Elite\000Ultra Elite\000Champion\000Hero\000Myrmidon\000Captain\000Commander\000Lord\000Grand Lord\000Super Hero\000Demi-God";
char g_454A[2] = "I";
char g_454C[3] = "II";
char g_454F[4] = "III";
char g_4553[3] = "IV";
char g_4556[3] = " (";
char g_4559[5] = " ep)";
char g_455E[11] = "Leadership";
char g_4569[2] = "}";
char g_456B[10] = "Legendary";
char g_4575[12] = "Blademaster";
char g_4581[11] = "Armsmaster";
char g_458C[13] = "Constitution";
char g_4599[6] = "Might";
char g_459F[13] = "Arcane Power";
char g_45AC[5] = "Sage";
char g_45B1[2] = " ";
char g_45B3[4] = " rp";
char g_45B7[13] = "Prayermaster";
char g_45C4[8] = "Agility";
char g_45CC[8] = "Charmed";
char g_45D4[6] = "Noble";
char g_45DA[1] = {32};
char g_45DB[2] = "+";
char g_45DD[7] = "Caster";
char g_45E4[4] = " mp";
char g_45E8[5] = "Rock";
char g_45ED[6] = "Arrow";
char g_45F3[7] = "Bullet";
char g_45FA[3] = " x";
char g_45FD[8] = " To Hit";
char g_4605[13] = "Construction";
char g_4612[9] = "Scouting";
char g_461B[12] = "Teleporting";
char g_4627[12] = "Pathfinding";
char g_4633[12] = "Mountaineer";
char g_463F[9] = "Forester";
char g_4648[14] = "Summon Demons";

void far FUN_5DDD5(int type, struct Ability_List *list, int *count)
{
    int i;
    char buf[10];
    int value;
    char roman[5][5];
    int n;

    strcpy(roman[0], g_4070);
    strcpy(roman[1], g_454A);
    strcpy(roman[2], g_454C);
    strcpy(roman[3], g_454F);
    strcpy(roman[4], g_4553);
    *count = 0;
    n = 0;
    if (unit_types[type].construction > 0) {
        strcpy(list->names[n], g_4605);
        list->enchantments[n] = -1;
        list->pictures[n] = g_97F8[0x24];
        list->help_entries[n] = 0x221;
        n++;
    }
    if (unit_types[type].scouting > 1) {
        strcpy(list->names[n], g_4612);
        value = unit_types[type].scouting;
        strcpy(buf, roman[value]);
        strcat(list->names[n], g_45B1);
        strcat(list->names[n], buf);
        list->enchantments[n] = -1;
        list->pictures[n] = g_97F8[0x25];
        list->help_entries[n] = 0x222;
        n++;
    }
    if (unit_types[type].movement_flags & 0x10) {
        strcpy(list->names[n], g_461B);
        list->enchantments[n] = -1;
        list->pictures[n] = g_97F8[0];
        list->help_entries[n] = 0x224;
        n++;
    }
    if (unit_types[type].movement_flags & 0x20) {
        strcpy(list->names[n], g_463F);
        list->enchantments[n] = -1;
        list->pictures[n] = g_97F8[1];
        list->help_entries[n] = 0x227;
        n++;
    }
    if (unit_types[type].movement_flags & 0x40) {
        strcpy(list->names[n], g_4633);
        list->enchantments[n] = -1;
        list->pictures[n] = g_97F8[2];
        list->help_entries[n] = 0x226;
        n++;
    }
    for (i = 0; i < 15; i++) {
        if (unit_types[type].abilities & ability_table[i].flag) {
            strcpy(list->names[n], ability_table[i].name);
            list->enchantments[n] = -1;
            list->pictures[n] = g_97F8[ability_table[i].picture];
            list->help_entries[n] = ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 10; i++) {
        if (unit_types[type].immunities & immunity_table[i].flag) {
            strcpy(list->names[n], immunity_table[i].name);
            list->enchantments[n] = -1;
            list->pictures[n] = g_97F8[immunity_table[i].picture];
            list->help_entries[n] = immunity_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 8; i++) {
        if (spell_ability_table[i].flag & unit_types[type].spell_abilities) {
            strcpy(list->names[n], spell_ability_table[i].name);
            list->enchantments[n] = -1;
            list->pictures[n] = g_97F8[spell_ability_table[i].picture];
            list->help_entries[n] = spell_ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 11; i++) {
        if (unit_types[type].attack_flags & attack_flag_table[i].flag) {
            strcpy(list->names[n], attack_flag_table[i].name);
            if (attack_flag_table[i].flag == 4) {
                value = battle_unit->poison_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
            }
            if (attack_flag_table[i].flag == 0x80) {
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
            }
            list->enchantments[n] = -1;
            list->pictures[n] = g_97F8[attack_flag_table[i].picture];
            list->help_entries[n] = attack_flag_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 6 && n < 0x27; i++) {
        if (battle_unit->ranged_attack_type == ranged_attack_abilities[i].ranged_attack_type) {
            strcpy(list->names[n], ranged_attack_abilities[i].name);
            value = battle_unit->range;
            if (ranged_attack_abilities[i].ranged_attack_type == 0x67 || ranged_attack_abilities[i].ranged_attack_type == 0x69) {
                value = battle_unit->ability_strength;
            }
            itoa(value, buf, 10);
            strcat(list->names[n], g_45B1);
            strcat(list->names[n], buf);
            list->enchantments[n] = -1;
            list->pictures[n] = g_97F8[ranged_attack_abilities[i].picture];
            list->help_entries[n] = ranged_attack_abilities[i].help_entry;
            n++;
            if (ranged_attack_abilities[i].ranged_attack_type == 0x68) {
                strcpy(list->names[n], ranged_attack_abilities[i + 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1;
                list->pictures[n] = g_97F8[ranged_attack_abilities[i + 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i + 1].help_entry;
                n++;
                strcpy(list->names[n], ranged_attack_abilities[i - 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], g_45B1);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1;
                list->pictures[n] = g_97F8[ranged_attack_abilities[i - 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i - 1].help_entry;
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
        strcpy(texts[i], g_4070);
    if (item_list[item].attack > 0) {
        strcpy(names[n], g_45DB);
        itoa(item_list[item].attack, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Attack");
        n++;
    }
    if (item_list[item].to_hit > 0 && n < 5) {
        strcpy(names[n], g_45DB);
        itoa(item_list[item].to_hit, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], g_45FD);
        n++;
    }
    if (item_list[item].defense > 0 && n < 5) {
        strcpy(names[n], g_45DB);
        itoa(item_list[item].defense, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Defense");
        n++;
    }
    if (item_list[item].movement > 0 && n < 5) {
        strcpy(names[n], g_45DB);
        itoa(item_list[item].movement / 2, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Movement");
        n++;
    }
    if (item_list[item].resistance > 0 && n < 5) {
        strcpy(names[n], g_45DB);
        itoa(item_list[item].resistance, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Resistance");
        n++;
    }
    if (item_list[item].spell_skill > 0 && n < 5) {
        strcpy(names[n], g_45DB);
        itoa(item_list[item].spell_skill, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Spell Skill");
        n++;
    }
    if (item_list[item].spell_save > 0 && n < 5) {
        strcpy(names[n], "-");
        itoa(item_list[item].spell_save, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Spell Save");
        n++;
    }
    if (item_list[item].spell > 0 && n < 5) {
        FUN_08211(buf, 0, &spell_data[item_list[item].spell]);
        strcpy(names[n], buf);
        strcat(names[n], g_45FA);
        itoa(item_list[item].charges, buf, 10);
        strcat(names[n], g_45B1);
        strcat(names[n], buf);
        n++;
    }
    for (i = 0; i < 32 && n < 5; i++) {
        if (item_list[item].powers & item_powers[i].power_bit) {
            strcpy(names[n], item_powers[i].name);
            strcpy(texts[n], item_powers[i].description);
            n++;
        }
    }
    if (n > 5)
        n = 5;
    *count = n;
}

