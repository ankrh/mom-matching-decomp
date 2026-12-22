/* FUN_95BA0: recomputes city's city_list f_64, f_5D, f_60, f_61, f_63 and f_62, then for an owner
   other than 0 or 5 scales each by its ai_difficulty_percent[game_difficulty] percent.
   Remove_Unit: takes a unit out of the game; a hero leaves its slot, for hire again (mode 1, its
   items destroyed), dead (mode 0) or gone for good (mode 2).
   Calc_Unit_Level: unit's experience level from its experience (0..3, or 0..8 for a hero), capping the
   experience there, raised by Heroism, Warlord and Crusade; at most 8.
   Calc_Unit_Base_Level: the same level and experience cap, without Heroism, Warlord and Crusade.
   FUN_97921: runs FUN_77F8D on battle unit idx; if that took an owner-0 unit's f_03 to -1, appends
   its f_05 with 3 to disbanded_units (up to 20 entries, counted in num_disbanded_units).
   FUN_979A2: if more than 9 battle units share idx's tile, removes the one with the lowest
   Unit_Gold_Upkeep + Unit_Mana_Upkeep + f_0C (Remove_Unit mode 1 if owner 5, else FUN_97921).
   Compute_Wizards_Power: sets every wizard's power: its nodes' (Warp Node, magic setting, conjunctions,
   masteries, Node Mastery), scaled by difficulty for the computer, plus its cities' and volcanoes'.
   Unit_Gold_Upkeep: a unit's gold upkeep: normal units and heroes but Noble ones and the Chosen; none undead.
   Army_Gold_Upkeep: a wizard's units' gold upkeep less its fame, at least 0.
   Army_Food_Upkeep: a wizard's food upkeep: its normal units that are not undead.
   All_Armies_Food_Upkeep: the same food upkeep for every wizard at once.
   Wizard_Net_Income: a wizard's net gold, food and mana per turn; -200 mana for the wizard casting Time Stop.
   Total_Mana_Upkeep: a wizard's mana upkeep: units, city spells and global enchantments, halved by Channeler.
   Unit_Mana_Upkeep: a unit's mana upkeep: a fantastic unit's or the Chosen's, Conjurer's cut, enchantments.
   City_Spells_Upkeep: the upkeep of the city spells a wizard cast on a city.
   Enchantments_Upkeep: the upkeep of a wizard's global enchantments.
   Units_On_Same_Square: 1 if two units stand on the same square, else 0.
   Sort_Bytes_Descending: insertion-sorts count signed bytes, largest first.
   List_Square_Units: lists the units on a square of a plane.
   FUN_96F0A: sums each building of a wizard's cities times its building_data f_28.
   Distribute_Power: splits a wizard's power into mana, skill and research, adding its cities' research
   and its Sage heroes'.
   Mana_Research_Skill_Income: a wizard's mana, research (with Spell_Research_Bonus's bonus) and skill; none while banished.
   Spell_Research_Bonus: a wizard's research bonus percent for a spell, by retorts and spell books.
   Wizard_Fame: a wizard's fame, with its Legendary heroes' and Just Cause's.
   First_Empty_Hero_Slot: a wizard's first empty hero slot, or -1.
   City_Building_Maintenance: the gold maintenance of a city's buildings. */
#include "MOM.H"

void far FUN_95BA0(int city)
{
    int level;

    Map_EMM_Data();
    city_list[city].food = FUN_C0162(city);
    city_list[city].production = FUN_C039E(city);
    city_list[city].gold = FUN_C066D(city);
    city_list[city].maintenance = City_Building_Maintenance(city);
    city_list[city].research = City_Research(city);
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
/* Sets every wizard's power for the turn: each node's power (a Warp Node's -5), by the magic
   setting, conjunctions, masteries and Node Mastery, scaled by difficulty for the computer
   wizards, plus its cities' power and its volcanoes; 0 under Mana Short or while banished. */
void far Compute_Wizards_Power(void)
{
    int owner;
    int unused[6];  /* zeroed and never read */
    int i;
    int node_power;

    for (i = 0; i < num_players; i++) {
        wizard_records[i].power = 0;
        unused[i] = 0;
    }
    if (random_events->mana_short_status == 2)
        return;
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].owner > -1) {
            owner = magic_nodes[i].owner;
            if ((magic_nodes[i].f_2E & 1) > 0) {  /* bit 0: under Warp Node */
                wizard_records[owner].power -= 5;
            } else {
                node_power = magic_nodes[i].power * (game_magic + 1) / 2;
                /* node type 0 sorcery, 1 nature, 2 chaos */
                if (random_events->red_conjunction_status == 2) {
                    if (magic_nodes[i].type == 0)
                        node_power /= 2;
                    if (magic_nodes[i].type == 1)
                        node_power /= 2;
                    if (magic_nodes[i].type == 2)
                        node_power *= 2;
                }
                if (random_events->blue_conjunction_status == 2) {
                    if (magic_nodes[i].type == 0)
                        node_power *= 2;
                    if (magic_nodes[i].type == 1)
                        node_power /= 2;
                    if (magic_nodes[i].type == 2)
                        node_power /= 2;
                }
                if (random_events->green_conjunction_status == 2) {
                    if (magic_nodes[i].type == 0)
                        node_power /= 2;
                    if (magic_nodes[i].type == 1)
                        node_power *= 2;
                    if (magic_nodes[i].type == 2)
                        node_power /= 2;
                }
                if (magic_nodes[i].type == 0 && wizard_records[owner].sorcery_mastery > 0)
                    node_power *= 2;
                if (magic_nodes[i].type == 2 && wizard_records[owner].chaos_mastery > 0)
                    node_power *= 2;
                if (magic_nodes[i].type == 1 && wizard_records[owner].nature_mastery > 0)
                    node_power *= 2;
                if (wizard_records[owner].node_mastery > 0)
                    node_power *= 2;
                wizard_records[owner].power += node_power;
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
        if (wizard_records[i].casting_spell == 0xd6) {  /* banished, casting Spell of Return */
            wizard_records[i].power = 0;
        } else {
            wizard_records[i].power += wizard_records[i].volcanoes;
            if (wizard_records[i].power < 0)
                wizard_records[i].power = 0;
        }
    }
}
/* A unit's gold upkeep per turn: its unit type's, for a normal unit or a hero (types up to 0x22)
   other than a Noble one or the Chosen (0x22); none for a fantastic or undead unit. The computer
   wizards' is halved on Impossible and cut to 3/4 on Hard. */
int far Unit_Gold_Upkeep(int unit)
{
    int owner;
    int upkeep;

    owner = unit_list[unit].owner;
    upkeep = 0;
    if (!(unit_types[unit_list[unit].unit_type].abilities & 1)) {  /* bit 0: fantastic */
        if (unit_list[unit].unit_type > 0x22) {
            upkeep += unit_types[unit_list[unit].unit_type].upkeep;
        } else if (!(hero_stats[owner][unit_list[unit].unit_type].abilities & 0x20000000L) && unit_list[unit].unit_type != 0x22) {  /* Noble */
            upkeep += unit_types[unit_list[unit].unit_type].upkeep;
        }
    }
    if (unit_list[unit].mutations & 0x20)  /* undead */
        upkeep = 0;
    if (unit_list[unit].owner != 0) {
        if (game_difficulty == 4)
            upkeep /= 2;
        if (game_difficulty == 3)
            upkeep = upkeep * 3 / 4;
    }
    return upkeep;
}
/* A wizard's gold upkeep for its units, less its fame (Wizard_Fame), at least 0. */
int far Army_Gold_Upkeep(int player)
{
    int fame;
    int i;
    int upkeep;

    upkeep = 0;
    fame = Wizard_Fame(player);
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player)
            upkeep += Unit_Gold_Upkeep(i);
    }
    upkeep -= fame;
    if (upkeep < 0)
        upkeep = 0;
    return upkeep;
}
/* A wizard's food upkeep: one per normal unit (type over 0x22, not fantastic) that is not undead. */
int far Army_Food_Upkeep(int player)
{
    int i;
    int upkeep;

    upkeep = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && !(unit_types[unit_list[i].unit_type].abilities & 1) &&
            unit_list[i].unit_type > 0x22 && (unit_list[i].mutations & 0x20) == 0)
            upkeep++;
    }
    return upkeep;
}
/* Army_Food_Upkeep's food upkeep for every wizard at once, into upkeep[0..5] by owner. */
void far All_Armies_Food_Upkeep(int *upkeep)
{
    int i;

    for (i = 0; i < 6; i++)
        upkeep[i] = 0;
    for (i = 0; i < unit_count; i++) {
        if (!(unit_types[unit_list[i].unit_type].abilities & 1) && unit_list[i].unit_type > 0x22 &&
            unit_list[i].owner <= num_players && (unit_list[i].mutations & 0x20) == 0)
            upkeep[unit_list[i].owner]++;
    }
}
/* A wizard's net gold, food and mana per turn: its cities' gold less maintenance, Noble heroes'
   10 each and half the surplus food, less the units' gold upkeep; its cities' food surplus less
   the units' food; Mana_Research_Skill_Income's mana less mana upkeep. The upkeeps of computer wizards are
   scaled by difficulty. The wizard casting Time Stop gets 0 gold and food and -200 mana. */
void far Wizard_Net_Income(int player, int *gold, int *food, int *mana)
{
    int gold_upkeep;
    int food_upkeep;
    int mana_upkeep;
    int gold_total;
    int food_total;
    int mana_total;
    int i;

    /* also fills food_total and gold_total with research and skill, cleared at once */
    Mana_Research_Skill_Income(&mana_total, &food_total, &gold_total, player);
    gold_upkeep = 0;
    gold_total = 0;
    food_upkeep = 0;
    food_total = 0;
    mana_upkeep = 0;
    if (time_stop_player - 1 == player) {
        *food = 0;
        *gold = 0;
        *mana = -200;
        return;
    }
    mana_upkeep = Total_Mana_Upkeep(player);
    gold_upkeep = Army_Gold_Upkeep(player);
    food_upkeep = Army_Food_Upkeep(player);
    if (player != 0) {
        mana_upkeep = ai_difficulty_percent[game_difficulty][7] * mana_upkeep / 100;
        gold_upkeep = ai_difficulty_percent[game_difficulty][7] * gold_upkeep / 100;
        food_upkeep = ai_difficulty_percent[game_difficulty][7] * food_upkeep / 100;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            gold_total += city_list[i].gold - city_list[i].maintenance;
            if (city_list[i].population < city_list[i].food)
                food_total += city_list[i].food - city_list[i].population;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            if (hero_stats[player][unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & 0x20000000L)  /* Noble */
                gold_total += 10;
        }
    }
    *food = food_total - food_upkeep;
    gold_total += *food / 2;
    *gold = gold_total - gold_upkeep;
    *mana = mana_total - mana_upkeep;
}
/* A wizard's mana upkeep: its units' (Unit_Mana_Upkeep), its city spells' and its global
   enchantments', halved by Channeler. */
int far Total_Mana_Upkeep(int player)
{
    int i;
    int upkeep;

    upkeep = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player)
            upkeep += Unit_Mana_Upkeep(i);
    }
    for (i = 0; i < city_count; i++)
        upkeep += City_Spells_Upkeep(i, player);
    upkeep += Enchantments_Upkeep(player);
    if (wizard_records[player].channeler > 0)
        upkeep /= 2;
    return upkeep;
}
/* A unit's mana upkeep per turn: its unit type's for a fantastic unit (half again if undead) or
   the Chosen (0x22), cut to 3/4 (rounded up) by Conjurer, plus each of its enchantments'. */
int far Unit_Mana_Upkeep(int unit)
{
    int i;
    long enchantments;
    int bit;
    int upkeep;

    upkeep = 0;
    enchantments = unit_list[unit].enchantments;
    if (unit_types[unit_list[unit].unit_type].abilities & 1) {  /* bit 0: fantastic */
        if (unit_list[unit].mutations & 0x20)  /* undead */
            upkeep += unit_types[unit_list[unit].unit_type].upkeep * 3 / 2;
        else
            upkeep += unit_types[unit_list[unit].unit_type].upkeep;
    }
    if (unit_list[unit].unit_type == 0x22)
        upkeep += unit_types[unit_list[unit].unit_type].upkeep;
    if (unit_list[unit].owner < num_players && wizard_records[unit_list[unit].owner].conjurer > 0)
        upkeep = (upkeep * 3 + 3) / 4;
    for (i = 0; i < 32; i++) {
        bit = (int)enchantments & 1;
        if (bit == 1)
            upkeep += unit_enchantment_upkeep[i];
        enchantments >>= 1;
    }
    return upkeep;
}
/* The mana upkeep of the city spells that player cast on city. */
int far City_Spells_Upkeep(int city, int player)
{
    int upkeep;
    unsigned char far *spells;
    int i;

    upkeep = 0;
    spells = city_list[city].city_spells;
    for (i = 0; i < 26; i++) {
        if ((signed char)spells[i] == player + 1)
            upkeep += city_spell_upkeep[i];
    }
    return upkeep;
}
/* The mana upkeep of a wizard's global enchantments. */
int far Enchantments_Upkeep(int player)
{
    int upkeep;
    unsigned char *enchantments;  /* compared unsigned, as the original did */
    int i;

    upkeep = 0;
    enchantments = (unsigned char *)wizard_records[player].enchantments;
    for (i = 0; i < 24; i++) {
        if (enchantments[i] > 0)
            upkeep += enchantment_upkeep[i];
    }
    return upkeep;
}
/* 1 if two units stand on the same square of the same plane, else 0. */
int far Units_On_Same_Square(int unit_a, int unit_b)
{
    if (unit_list[unit_a].x == unit_list[unit_b].x && unit_list[unit_a].y == unit_list[unit_b].y &&
        unit_list[unit_a].plane == unit_list[unit_b].plane)
        return 1;
    else
        return 0;
}
/* Takes a unit out of the game (owner and plane -1). A hero leaves its slot: with mode 1 (or the
   Chosen) its items are destroyed and it can be hired again at its level; with mode 0 it is dead
   (its item slots only emptied), with mode 2 gone for good. */
void far Remove_Unit(int unit, int mode)
{
    int owner;  /* read and never used */
    int i;

    owner = unit_list[unit].owner;
    unit_list[unit].level = Calc_Unit_Base_Level(unit);
    if (mode == 1 || unit_list[unit].unit_type == 0x22) {  /* the Chosen */
        unit_list[unit].finished = 1;
        if (unit_list[unit].hero_idx > -1) {
            for (i = 0; i < 3; i++) {
                if (wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[i] > -1)
                    Destroy_Item(wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[i]);
                wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[i] = -1;
            }
            wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].unit_idx = -1;
            hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].level = unit_list[unit].level;
            if (unit_list[unit].owner == 0) {
                player_heroes[unit_list[unit].unit_type].experience = unit_list[unit].experience;
                ((void (far *)(struct Player_Hero far *, char *, int))Far_String_Copy)(player_heroes + unit_list[unit].unit_type,
                    wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].name, 0);
            }
        }
    } else {
        unit_list[unit].finished = 1;
        if (unit_list[unit].hero_idx > -1) {
            for (i = 0; i < 3; i++)
                wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[i] = -1;
            wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].unit_idx = -1;
            if (mode != 2) {
                if (unit_list[unit].owner == 0) {
                    player_heroes[unit_list[unit].unit_type].experience = unit_list[unit].experience;
                    ((void (far *)(struct Player_Hero far *, char *, int))Far_String_Copy)(player_heroes + unit_list[unit].unit_type,
                        wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].name, 0);
                }
                hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].level = -(unit_list[unit].level + 1);  /* dead */
            } else {
                hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].level = -20;  /* gone for good */
            }
        }
    }
    unit_list[unit].owner = -1;
    unit_list[unit].plane = -1;
}
/* Sorts count signed bytes by insertion, largest first. */
void far Sort_Bytes_Descending(signed char *bytes, int count)
{
    signed char key;
    int i;
    signed char cur;
    signed char key_copy;  /* a second copy of key, as the original compares it */
    signed char j;

    for (i = 1; i < count; i++) {
        key = bytes[i];
        j = i - 1;
        cur = bytes[j];
        key_copy = key;
        while (j > -1 && cur < key_copy) {
            bytes[j + 1] = bytes[j];
            j--;
            if (j > -1)
                cur = bytes[j];
        }
        bytes[j + 1] = key;
    }
}
/* Lists in units[] the unit_list indices of the units on square (x, y) of plane, skipping
   removed units (owner -1), and stores their number in *count; as List_Units_On_Plane_At. */
void far List_Square_Units(int x, int y, int plane, int *count, int *units)
{
    int i;
    int n;

    n = 0;
    *count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].owner != -1 &&
            unit_list[i].plane == plane) {
            units[n] = i;
            n = n + 1;  /* not n++, which compiles differently here */
        }
    }
    *count = n;
}
/* Sums, over a wizard's cities, each building's state (1 built, 2 sold this turn) times its
   building_data f_28, whose meaning is unknown; nothing calls it. */
int far FUN_96F0A(int player)
{
    int total;
    int city;
    int building;

    total = 0;
    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == player) {
            for (building = 0; building < 36; building++) {
                if (city_list[city].buildings[building] >= 1)
                    total += city_list[city].buildings[building] * building_data[building].f_28;
            }
        }
    }
    return total;
}
/* Splits a wizard's power into mana, skill and research by its power distribution (rounded;
   with no research share the rest goes to skill, or to mana if skill has none), adds Mana
   Focusing's quarter to mana, and its cities' research and Sage heroes' to research. */
void far Distribute_Power(int *mana, int *skill, int *research, int player)
{
    int power;
    int mana_share;
    int skill_share;
    int research_share;
    int city_research;
    int i;

    power = wizard_records[player].power;
    mana_share = ((long)wizard_records[player].mana_percent * power + 50) / 100;
    skill_share = ((long)wizard_records[player].skill_percent * power + 50) / 100;
    research_share = power - mana_share - skill_share;
    if (wizard_records[player].research_percent == 0 && research_share > 0) {
        if (wizard_records[player].skill_percent != 0)
            skill_share += research_share;
        else
            mana_share += research_share;
        research_share = 0;
    }
    if (wizard_records[player].mana_focusing > 0)
        mana_share += mana_share / 4;
    city_research = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player)
            city_research += city_list[i].research;
    }
    research_share += city_research;
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            if (hero_stats[player][unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & 0x200000L)  /* Sage */
                research_share += (unit_list[wizard_records[player].heroes[i].unit_idx].level + 1) * 3;
            if (hero_stats[player][unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & 0x400000L)  /* super Sage */
                research_share += (unit_list[wizard_records[player].heroes[i].unit_idx].level + 1) * 9 / 2;
        }
    }
    *mana = mana_share;
    *skill = skill_share;
    *research = research_share;
}
/* A wizard's mana, research and skill per turn: Distribute_Power's shares at least 0, research raised by
   Spell_Research_Bonus's bonus for the spell being researched; all 0 while banished, casting Spell of Return. */
void far Mana_Research_Skill_Income(int *mana, int *research, int *skill, int player)
{
    int bonus;
    int mana_share;
    int research_share;
    int skill_share;

    if (wizard_records[player].casting_spell != 0xd6) {
        Distribute_Power(&mana_share, &skill_share, &research_share, player);
        bonus = Spell_Research_Bonus(player, wizard_records[player].researching_spell);
        if (research_share < 0)
            research_share = 0;
        if (mana_share < 0)
            mana_share = 0;
        if (skill_share < 0)
            skill_share = 0;
        research_share += (long)research_share * bonus / 100;
        *mana = mana_share;
        *research = research_share;
        *skill = skill_share;
    } else {
        *mana = 0;
        *research = 0;
        *skill = 0;
    }
}
/* A wizard's research bonus, in percent, for a spell: Sage Master 25, Conjurer 25 for a
   summoning, its realm's Mastery 15 and 10 per spell book of the realm over 7, Runemaster 25
   for an Arcane spell. */
int far Spell_Research_Bonus(int player, int spell)
{
    int realm;
    int bonus;

    bonus = 0;
    realm = spell_data[spell].realm;
    if (wizard_records[player].sage_master > 0)
        bonus += 25;
    if (wizard_records[player].conjurer > 0 && spell_data[spell].type == 0)  /* summoning */
        bonus += 25;
    switch (realm) {
    case 2:  /* Chaos */
        if (wizard_records[player].chaos_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[2] > 7)
            bonus += (wizard_records[player].spell_books[2] - 7) * 10;
        break;
    case 0:  /* Nature */
        if (wizard_records[player].nature_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[0] > 7)
            bonus += (wizard_records[player].spell_books[0] - 7) * 10;
        break;
    case 1:  /* Sorcery */
        if (wizard_records[player].sorcery_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[1] > 7)
            bonus += (wizard_records[player].spell_books[1] - 7) * 10;
        break;
    case 3:  /* Life */
        if (wizard_records[player].spell_books[3] > 7)
            bonus += (wizard_records[player].spell_books[3] - 7) * 10;
        break;
    case 4:  /* Death */
        if (wizard_records[player].spell_books[4] > 7)
            bonus += (wizard_records[player].spell_books[4] - 7) * 10;
        break;
    case 5:  /* Arcane */
        if (wizard_records[player].runemaster > 0)
            bonus += 25;
        break;
    default:
        break;
    }
    return bonus;
}
/* A wizard's fame: its own, plus its Legendary heroes' (3 or 4.5 per level) and 10 for Just
   Cause (global enchantment 18). */
int far Wizard_Fame(int player)
{
    int i;
    int unit;
    int fame;

    fame = 0;
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            unit = wizard_records[player].heroes[i].unit_idx;
            if (hero_stats[player][unit_list[unit].unit_type].abilities & 8)  /* Legendary */
                fame += (unit_list[unit].level + 1) * 3;
            if (hero_stats[player][unit_list[unit].unit_type].abilities & 0x10)  /* super Legendary */
                fame += (unit_list[unit].level + 1) * 9 / 2;
        }
    }
    if (wizard_records[player].enchantments[18] > 0)
        fame += 10;
    fame += wizard_records[player].fame;
    return fame;
}
/* The first of a wizard's six hero slots with no unit, or -1 if all are taken. */
int far First_Empty_Hero_Slot(int player)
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
/* The gold maintenance per turn of a city's buildings, built (1) or replaced (0). */
int far City_Building_Maintenance(int city)
{
    int building;
    int maintenance;

    maintenance = 0;
    for (building = 0; building < 36; building++) {
        if (city_list[city].buildings[building] == 1 || city_list[city].buildings[building] == 0) {
            if (building_data[building].maintenance < 0)
                maintenance += abs(building_data[building].maintenance);
        }
    }
    return maintenance;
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
    List_Square_Units(unit_list[idx].x, unit_list[idx].y, unit_list[idx].plane, &count, list);
    if (count > 9) {
        for (i = 0; i < count; i++) {
            value = Unit_Gold_Upkeep(list[i]) + Unit_Mana_Upkeep(list[i]);
            value += unit_list[list[i]].level;
            if (value <= min) {
                min = value;
                best = list[i];
            }
        }
        if (unit_list[best].owner == 5)
            Remove_Unit(best, 1);
        else
            FUN_97921(best);
    }
}

