/* FUN_95BA0: recomputes city's city_list f_64, f_5D, f_60, f_61, f_63 and f_62, then for an owner
   other than 0 or 5 scales each by its ai_difficulty_percent[game_difficulty] percent.
   FUN_95E3B: totals each player's f_26 income from the magic_nodes sites (halved or doubled by the
   random_events conditions and owner bonuses), scales it by ai_difficulty_percent[game_difficulty] percent, adds city_list
   f_62 and f_28, clamping at 0.
   FUN_961F3: battle unit idx's unit_types f_0C (gated by f_1E, hero_stats flags, f_17), scaled by game_difficulty.
   FUN_9632E: player's FUN_961F3 total over its unit_count battle units less FUN_9744E's bonus, at least 0.
   FUN_96380: counts owner's unit_count battle units of type > 0x22 without unit_types f_1E bit 0 or f_17 0x20.
   FUN_963F8: the same count for every owner up to num_players at once, into counts[0..5] (zeroed first).
   FUN_96496: player's net food, mana and gold: FUN_971E3's gold less FUN_966A2, city f_60-f_61
   (+10 per hero_stats f_02 0x20000000 hero, + half the mana) less FUN_9632E, f_64-f_14 less
   FUN_96380, the costs scaled by ai_difficulty_percent[game_difficulty][7]% if player != 0; 0, 0, -200 for time_stop_player - 1.
   FUN_966A2: player's total of FUN_96718 over its battle units, FUN_9687A over the cities and
   FUN_968CA, halved if wizard_records f_6C > 0.
   FUN_96718: battle unit idx's unit_types f_0C if f_1E bit 0 (x1.5 if f_17 0x20, again if type 0x22),
   cut to 3/4 (rounded up) if its owner's wizard_records f_73 > 0, plus unit_enchantment_upkeep[n] for each f_18 bit n.
   FUN_9687A: sums city_spell_upkeep[i] over the first 26 city_list[city] f_43 entries that equal value + 1.
   FUN_968CA: sums enchantment_upkeep[i] over the first 24 wizard_records[player] f_482 entries that are nonzero.
   FUN_96906: 1 if battle units a and b have the same unit_list f_00, f_01 and f_02, else 0.
   FUN_96984: removes battle unit idx (f_03, f_02 = -1) after setting f_0C to Calc_Unit_Base_Level's level and
   f_07; a hero (f_06 > -1) frees its wizard_records f_76 slot and items (Destroy_Item if mode 1 or type
   0x22), stores its level in hero_stats f_00 (-(level + 1), or -20 if mode 2, otherwise) and, for
   owner 0, its f_0E into player_heroes and saves the slot with Far_String_Copy.
   FUN_96E07: insertion-sorts the n signed bytes of arr into descending order.
   FUN_96E87: lists the unit_count battle units at x, y, plane with f_03 != -1 into list, their count
   into *count.
   FUN_96F0A: sums f_1F[j] * building_data[j].f_28 over the 36 f_1F entries >= 1 of player's city_list cities.
   FUN_96F84: splits player's wizard_records f_26 into f_2B and f_2C percent shares (rounded) and the rest,
   plus the player's cities' f_63 and bonuses for heroes whose hero_stats f_02 has bit 0x200000 or 0x400000.
   FUN_971E3: player's FUN_96F84 shares clamped at 0, the second raised by FUN_972A8's percent for
   the type at wizard_records f_262; all 0 if the player's f_52 is 0xd6.
   FUN_972A8: player's percent bonus for spell_data[type] (f_6B, f_73 if f_15 is 0, then by f_17 the
   wizard_records flag f_66/f_67/f_68/f_72 and 10 per point of f_5A[2]/f_5A[0]/f_5A[1]/f_5A[3]/f_5A[4] above 7).
   FUN_9744E: player's hero bonuses ((f_0C + 1) * 3 for hero_stats f_02 bit 8, * 9 / 2 for bit 0x10),
   plus 10 if wizard_records f_482[18] > 0, plus f_24.
   FUN_97575: player's first of 6 wizard_records f_76 hero slots whose unit is -1 (empty), else -1.
   FUN_975AB: sums abs(building_data[j].f_20) over the 36 f_1F entries of city that are 0 or 1
   where that f_20 is negative.
   Calc_Unit_Level: unit's experience level from its experience (0..3, or 0..8 for a hero), capping the
   experience there, raised by Heroism, Warlord and Crusade; at most 8.
   Calc_Unit_Base_Level: the same level and experience cap, without Heroism, Warlord and Crusade.
   FUN_97921: runs FUN_77F8D on battle unit idx; if that took an owner-0 unit's f_03 to -1, appends
   its f_05 with 3 to disbanded_units (up to 20 entries, counted in num_disbanded_units).
   FUN_979A2: if more than 9 battle units share idx's tile, removes the one with the lowest
   FUN_961F3 + FUN_96718 + f_0C (FUN_96984 mode 1 if owner 5, else FUN_97921). */
#include "MOM.H"

void far FUN_95BA0(int city)
{
    int level;

    FUN_0AD61();
    city_list[city].food = FUN_C0162(city);
    city_list[city].production = FUN_C039E(city);
    city_list[city].gold = FUN_C066D(city);
    city_list[city].maintenance = FUN_975AB(city);
    city_list[city].research = FUN_C0985(city);
    city_list[city].power = FUN_C0A7B(city);
    if (city_list[city].owner != 0 && city_list[city].owner != 5) {
        level = game_difficulty;
        city_list[city].food = (long)city_list[city].food * ai_difficulty_percent[level][6] / 100;
        city_list[city].production = (long)city_list[city].production * ai_difficulty_percent[level][2] / 100;
        city_list[city].power = (long)city_list[city].power * ai_difficulty_percent[level][4] / 100;
        city_list[city].gold = (long)city_list[city].gold * ai_difficulty_percent[level][3] / 100;
        city_list[city].research = (long)city_list[city].research * ai_difficulty_percent[level][5] / 100;
        city_list[city].maintenance = (long)city_list[city].maintenance * ai_difficulty_percent[level][7] / 100;
    }
}
void far FUN_95E3B(void)
{
    int owner;
    int counts[6];
    int i;
    int amount;

    for (i = 0; i < num_players; i++) {
        wizard_records[i].power = 0;
        counts[i] = 0;
    }
    if (random_events->mana_short_status == 2)
        return;
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].owner > -1) {
            owner = magic_nodes[i].owner;
            if ((magic_nodes[i].f_2E & 1) > 0) {
                wizard_records[owner].power -= 5;
            } else {
                amount = magic_nodes[i].power * (game_magic + 1) / 2;
                if (random_events->red_conjunction_status == 2) {
                    if (magic_nodes[i].type == 0)
                        amount /= 2;
                    if (magic_nodes[i].type == 1)
                        amount /= 2;
                    if (magic_nodes[i].type == 2)
                        amount *= 2;
                }
                if (random_events->blue_conjunction_status == 2) {
                    if (magic_nodes[i].type == 0)
                        amount *= 2;
                    if (magic_nodes[i].type == 1)
                        amount /= 2;
                    if (magic_nodes[i].type == 2)
                        amount /= 2;
                }
                if (random_events->green_conjunction_status == 2) {
                    if (magic_nodes[i].type == 0)
                        amount /= 2;
                    if (magic_nodes[i].type == 1)
                        amount *= 2;
                    if (magic_nodes[i].type == 2)
                        amount /= 2;
                }
                if (magic_nodes[i].type == 0 && wizard_records[owner].sorcery_mastery > 0)
                    amount *= 2;
                if (magic_nodes[i].type == 2 && wizard_records[owner].chaos_mastery > 0)
                    amount *= 2;
                if (magic_nodes[i].type == 1 && wizard_records[owner].nature_mastery > 0)
                    amount *= 2;
                if (wizard_records[owner].node_mastery > 0)
                    amount *= 2;
                wizard_records[owner].power += amount;
            }
        }
    }
    for (i = 1; i < num_players; i++)
        wizard_records[i].power = (long)wizard_records[i].power * ai_difficulty_percent[game_difficulty][4] / 100;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner > -1 && city_list[i].owner != 5)
            wizard_records[city_list[i].owner].power += city_list[i].power;
    }
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].casting_spell == 0xd6) {
            wizard_records[i].power = 0;
        } else {
            wizard_records[i].power += wizard_records[i].volcanoes;
            if (wizard_records[i].power < 0)
                wizard_records[i].power = 0;
        }
    }
}
int far FUN_961F3(int idx)
{
    int owner;
    int value;

    owner = unit_list[idx].owner;
    value = 0;
    if (!(unit_types[unit_list[idx].unit_type].abilities & 1)) {
        if (unit_list[idx].unit_type > 0x22) {
            value += unit_types[unit_list[idx].unit_type].upkeep;
        } else if (!(hero_stats[owner][unit_list[idx].unit_type].abilities & 0x20000000L) && unit_list[idx].unit_type != 0x22) {
            value += unit_types[unit_list[idx].unit_type].upkeep;
        }
    }
    if (unit_list[idx].mutations & 0x20)
        value = 0;
    if (unit_list[idx].owner != 0) {
        if (game_difficulty == 4)
            value /= 2;
        if (game_difficulty == 3)
            value = value * 3 / 4;
    }
    return value;
}
int far FUN_9632E(int player)
{
    int bonus;
    int i;
    int total;

    total = 0;
    bonus = FUN_9744E(player);
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player)
            total += FUN_961F3(i);
    }
    total -= bonus;
    if (total < 0)
        total = 0;
    return total;
}
int far FUN_96380(int owner)
{
    int i;
    int count;

    count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == owner && !(unit_types[unit_list[i].unit_type].abilities & 1) &&
            unit_list[i].unit_type > 0x22 && (unit_list[i].mutations & 0x20) == 0)
            count++;
    }
    return count;
}
void far FUN_963F8(int *counts)
{
    int i;

    for (i = 0; i < 6; i++)
        counts[i] = 0;
    for (i = 0; i < unit_count; i++) {
        if (!(unit_types[unit_list[i].unit_type].abilities & 1) && unit_list[i].unit_type > 0x22 &&
            unit_list[i].owner <= num_players && (unit_list[i].mutations & 0x20) == 0)
            counts[unit_list[i].owner]++;
    }
}
void far FUN_96496(int player, int *food, int *mana, int *gold)
{
    int units;
    int count;
    int upkeep;
    int food_total;
    int mana_total;
    int gold_total;
    int i;

    FUN_971E3(&gold_total, &mana_total, &food_total, player);
    units = 0;
    food_total = 0;
    count = 0;
    mana_total = 0;
    upkeep = 0;
    if (time_stop_player - 1 == player) {
        *mana = 0;
        *food = 0;
        *gold = -200;
        return;
    }
    upkeep = FUN_966A2(player);
    units = FUN_9632E(player);
    count = FUN_96380(player);
    if (player != 0) {
        upkeep = ai_difficulty_percent[game_difficulty][7] * upkeep / 100;
        units = ai_difficulty_percent[game_difficulty][7] * units / 100;
        count = ai_difficulty_percent[game_difficulty][7] * count / 100;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            food_total += city_list[i].gold - city_list[i].maintenance;
            if (city_list[i].population < city_list[i].food)
                mana_total += city_list[i].food - city_list[i].population;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            if (hero_stats[player][unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & 0x20000000L)
                food_total += 10;
        }
    }
    *mana = mana_total - count;
    food_total += *mana / 2;
    *food = food_total - units;
    *gold = gold_total - upkeep;
}
int far FUN_966A2(int player)
{
    int i;
    int total;

    total = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player)
            total += FUN_96718(i);
    }
    for (i = 0; i < city_count; i++)
        total += FUN_9687A(i, player);
    total += FUN_968CA(player);
    if (wizard_records[player].channeler > 0)
        total /= 2;
    return total;
}
int far FUN_96718(int idx)
{
    int i;
    long flags;
    int bit;
    int value;

    value = 0;
    flags = unit_list[idx].enchantments;
    if (unit_types[unit_list[idx].unit_type].abilities & 1) {
        if (unit_list[idx].mutations & 0x20)
            value += unit_types[unit_list[idx].unit_type].upkeep * 3 / 2;
        else
            value += unit_types[unit_list[idx].unit_type].upkeep;
    }
    if (unit_list[idx].unit_type == 0x22)
        value += unit_types[unit_list[idx].unit_type].upkeep;
    if (unit_list[idx].owner < num_players && wizard_records[unit_list[idx].owner].conjurer > 0)
        value = (value * 3 + 3) / 4;
    for (i = 0; i < 32; i++) {
        bit = (int)flags & 1;
        if (bit == 1)
            value += unit_enchantment_upkeep[i];
        flags >>= 1;
    }
    return value;
}
int far FUN_9687A(int city, int value)
{
    int total;
    unsigned char far *p;
    int i;

    total = 0;
    p = city_list[city].city_spells;
    for (i = 0; i < 26; i++) {
        if ((signed char)p[i] == value + 1)
            total += city_spell_upkeep[i];
    }
    return total;
}
int far FUN_968CA(int player)
{
    int total;
    unsigned char *p;
    int i;

    total = 0;
    p = (unsigned char *)wizard_records[player].enchantments;
    for (i = 0; i < 24; i++) {
        if (p[i] > 0)
            total += enchantment_upkeep[i];
    }
    return total;
}
int far FUN_96906(int a, int b)
{
    if (unit_list[a].x == unit_list[b].x && unit_list[a].y == unit_list[b].y &&
        unit_list[a].plane == unit_list[b].plane)
        return 1;
    else
        return 0;
}
void far FUN_96984(int idx, int mode)
{
    int owner;
    int i;

    owner = unit_list[idx].owner;
    unit_list[idx].level = Calc_Unit_Base_Level(idx);
    if (mode == 1 || unit_list[idx].unit_type == 0x22) {
        unit_list[idx].finished = 1;
        if (unit_list[idx].hero_idx > -1) {
            for (i = 0; i < 3; i++) {
                if (wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].items[i] > -1)
                    Destroy_Item(wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].items[i]);
                wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].items[i] = -1;
            }
            wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].unit_idx = -1;
            hero_stats[unit_list[idx].owner][unit_list[idx].unit_type].level = unit_list[idx].level;
            if (unit_list[idx].owner == 0) {
                player_heroes[unit_list[idx].unit_type].experience = unit_list[idx].experience;
                ((void (far *)(struct Player_Hero far *, char *, int))Far_String_Copy)(player_heroes + unit_list[idx].unit_type,
                    wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].name, 0);
            }
        }
    } else {
        unit_list[idx].finished = 1;
        if (unit_list[idx].hero_idx > -1) {
            for (i = 0; i < 3; i++)
                wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].items[i] = -1;
            wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].unit_idx = -1;
            if (mode != 2) {
                if (unit_list[idx].owner == 0) {
                    player_heroes[unit_list[idx].unit_type].experience = unit_list[idx].experience;
                    ((void (far *)(struct Player_Hero far *, char *, int))Far_String_Copy)(player_heroes + unit_list[idx].unit_type,
                        wizard_records[unit_list[idx].owner].heroes[unit_list[idx].hero_idx].name, 0);
                }
                hero_stats[unit_list[idx].owner][unit_list[idx].unit_type].level = -(unit_list[idx].level + 1);
            } else {
                hero_stats[unit_list[idx].owner][unit_list[idx].unit_type].level = -20;
            }
        }
    }
    unit_list[idx].owner = -1;
    unit_list[idx].plane = -1;
}
void far FUN_96E07(signed char *arr, int n)
{
    signed char key;
    int i;
    signed char cur;
    signed char key2;
    signed char j;

    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        cur = arr[j];
        key2 = key;
        while (j > -1 && cur < key2) {
            arr[j + 1] = arr[j];
            j--;
            if (j > -1)
                cur = arr[j];
        }
        arr[j + 1] = key;
    }
}
void far FUN_96E87(int x, int y, int plane, int *count, int *list)
{
    int i;
    int n;

    n = 0;
    *count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].owner != -1 &&
            unit_list[i].plane == plane) {
            list[n] = i;
            n = n + 1;
        }
    }
    *count = n;
}
int far FUN_96F0A(int player)
{
    int total;
    int i;
    int j;

    total = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            for (j = 0; j < 36; j++) {
                if (city_list[i].buildings[j] >= 1)
                    total += city_list[i].buildings[j] * building_data[j].f_28;
            }
        }
    }
    return total;
}
void far FUN_96F84(int *first, int *second, int *rest, int player)
{
    int total;
    int a;
    int b;
    int c;
    int sum;
    int i;

    total = wizard_records[player].power;
    a = ((long)wizard_records[player].mana_percent * total + 50) / 100;
    b = ((long)wizard_records[player].skill_percent * total + 50) / 100;
    c = total - a - b;
    if (wizard_records[player].research_percent == 0 && c > 0) {
        if (wizard_records[player].skill_percent != 0)
            b += c;
        else
            a += c;
        c = 0;
    }
    if (wizard_records[player].mana_focusing > 0)
        a += a / 4;
    sum = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player)
            sum += city_list[i].research;
    }
    c += sum;
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            if (hero_stats[player][unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & 0x200000L)
                c += (unit_list[wizard_records[player].heroes[i].unit_idx].level + 1) * 3;
            if (hero_stats[player][unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & 0x400000L)
                c += (unit_list[wizard_records[player].heroes[i].unit_idx].level + 1) * 9 / 2;
        }
    }
    *first = a;
    *second = b;
    *rest = c;
}
void far FUN_971E3(int *first, int *second, int *rest, int player)
{
    int bonus;
    int a;
    int b;
    int c;

    if (wizard_records[player].casting_spell != 0xd6) {
        FUN_96F84(&a, &c, &b, player);
        bonus = FUN_972A8(player, wizard_records[player].researching_spell);
        if (b < 0)
            b = 0;
        if (a < 0)
            a = 0;
        if (c < 0)
            c = 0;
        b += (long)b * bonus / 100;
        *first = a;
        *second = b;
        *rest = c;
    } else {
        *first = 0;
        *second = 0;
        *rest = 0;
    }
}
int far FUN_972A8(int player, int type)
{
    int kind;
    int bonus;

    bonus = 0;
    kind = spell_data[type].realm;
    if (wizard_records[player].sage_master > 0)
        bonus += 25;
    if (wizard_records[player].conjurer > 0 && spell_data[type].type == 0)
        bonus += 25;
    switch (kind) {
    case 2:
        if (wizard_records[player].chaos_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[2] > 7)
            bonus += (wizard_records[player].spell_books[2] - 7) * 10;
        break;
    case 0:
        if (wizard_records[player].nature_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[0] > 7)
            bonus += (wizard_records[player].spell_books[0] - 7) * 10;
        break;
    case 1:
        if (wizard_records[player].sorcery_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[1] > 7)
            bonus += (wizard_records[player].spell_books[1] - 7) * 10;
        break;
    case 3:
        if (wizard_records[player].spell_books[3] > 7)
            bonus += (wizard_records[player].spell_books[3] - 7) * 10;
        break;
    case 4:
        if (wizard_records[player].spell_books[4] > 7)
            bonus += (wizard_records[player].spell_books[4] - 7) * 10;
        break;
    case 5:
        if (wizard_records[player].runemaster > 0)
            bonus += 25;
        break;
    default:
        break;
    }
    return bonus;
}
int far FUN_9744E(int player)
{
    int i;
    int hero;
    int total;

    total = 0;
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            hero = wizard_records[player].heroes[i].unit_idx;
            if (hero_stats[player][unit_list[hero].unit_type].abilities & 8)
                total += (unit_list[hero].level + 1) * 3;
            if (hero_stats[player][unit_list[hero].unit_type].abilities & 0x10)
                total += (unit_list[hero].level + 1) * 9 / 2;
        }
    }
    if (wizard_records[player].enchantments[18] > 0)
        total += 10;
    total += wizard_records[player].fame;
    return total;
}
int far FUN_97575(int player)
{
    int slot;
    int i;

    slot = -1;
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx == -1) {
            slot = i;
            break;
        }
    }
    return slot;
}
int far FUN_975AB(int city)
{
    int i;
    int total;

    total = 0;
    for (i = 0; i < 36; i++) {
        if (city_list[city].buildings[i] == 1 || city_list[city].buildings[i] == 0) {
            if (building_data[i].maintenance < 0)
                total += abs(building_data[i].maintenance);
        }
    }
    return total;
}
/* Unit's experience level from its experience (capping that at Elite's, or Demi-God's for a hero),
   raised to level 3 (Elite) by Heroism (which ends there) and by one each for Warlord and Crusade;
   at most 8. */
int far Calc_Unit_Level(int unit)
{
    int level;
    int i;

    level = unit_list[unit].level;
    /* spell 201, Magic Spirit, summons the first fantastic unit type */
    if (unit_list[unit].unit_type < spell_data[201].f_20.w) {
        for (i = 0; i < 4; i++) {
            if (unit_list[unit].experience >= level_experience[i])
                level = i;
        }
        if (unit_list[unit].hero_idx > -1) {
            for (i = 4; i < 9; i++) {
                if (unit_list[unit].experience >= level_experience[i])
                    level = i;
            }
            if (unit_list[unit].experience >= level_experience[8])
                unit_list[unit].experience = level_experience[8];
        } else {
            if (unit_list[unit].experience >= level_experience[3])
                unit_list[unit].experience = level_experience[3];
        }
        /* Heroism (0x1000000); x = x ^ y, as ^= compiles differently */
        if (level >= 3 && (unit_list[unit].enchantments & 0x1000000L))
            unit_list[unit].enchantments = unit_list[unit].enchantments ^ 0x1000000L;
        if ((unit_list[unit].enchantments & 0x1000000L) && level < 3)
            level = 3;
        if (wizard_records[unit_list[unit].owner].warlord > 0)
            level++;
        /* Crusade, for a normal unit (below Magic Spirit, 0x9a) that is not undead (0x20) */
        if (wizard_records[unit_list[unit].owner].enchantments[17] > 0 && unit_list[unit].unit_type < 0x9a && (unit_list[unit].mutations & 0x20) == 0)
            level++;
    }
    if (level > 8)
        level = 8;
    return level;
}
/* Unit's experience level from its experience alone, as Calc_Unit_Level without Heroism, Warlord and
   Crusade (capping the experience the same way); at most 8. */
int far Calc_Unit_Base_Level(int unit)
{
    int level;
    int i;

    level = unit_list[unit].level;
    /* spell 201, Magic Spirit, summons the first fantastic unit type */
    if (unit_list[unit].unit_type < spell_data[201].f_20.w) {
        for (i = 0; i < 4; i++) {
            if (unit_list[unit].experience >= level_experience[i])
                level = i;
        }
        if (unit_list[unit].hero_idx > -1) {
            for (i = 4; i < 9; i++) {
                if (unit_list[unit].experience >= level_experience[i])
                    level = i;
            }
            if (unit_list[unit].experience >= level_experience[8])
                unit_list[unit].experience = level_experience[8];
        } else {
            if (unit_list[unit].experience >= level_experience[3])
                unit_list[unit].experience = level_experience[3];
        }
    }
    if (level > 8)
        level = 8;
    return level;
}
void far FUN_97921(int idx)
{
    int was_player;

    if (unit_list[idx].owner == 0)
        was_player = 1;
    else
        was_player = 0;
    FUN_77F8D(idx);
    if (unit_list[idx].owner == -1 && was_player == 1 && num_disbanded_units < 20) {
        disbanded_units[num_disbanded_units].unit_type = unit_list[idx].unit_type;
        disbanded_units[num_disbanded_units].reason = 3;
        num_disbanded_units++;
    }
}
void far FUN_979A2(int idx)
{
    int min;
    int value;
    int best;
    int count;
    int x;
    int y;
    int plane;
    int list[10];
    int i;

    best = -999;
    min = 999;
    x = unit_list[idx].x;
    y = unit_list[idx].y;
    plane = unit_list[idx].plane;
    FUN_96E87(unit_list[idx].x, unit_list[idx].y, unit_list[idx].plane, &count, list);
    if (count > 9) {
        for (i = 0; i < count; i++) {
            value = FUN_961F3(list[i]) + FUN_96718(list[i]);
            value += unit_list[list[i]].level;
            if (value <= min) {
                min = value;
                best = list[i];
            }
        }
        if (unit_list[best].owner == 5)
            FUN_96984(best, 1);
        else
            FUN_97921(best);
    }
}

