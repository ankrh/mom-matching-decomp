/*
 * A wizard's income and upkeep in gold, food, mana, research and skill, the power of its cities and
 * nodes, and its fame; unit levels; and what becomes of units on a square that is too full or that
 * they cannot stand on.
 */
#include "GLOBALS.H"

/* Recomputes a city's food, production, gold, building maintenance, research and power; a
   computer wizard's city (not the human's, 0, or the neutrals', 5) has each scaled by difficulty. */
void far Update_City_Economy(int city)
{
    int difficulty;

    Map_EMM_Data();
    city_list[city].food = City_Food(city);
    city_list[city].production = City_Production(city);
    city_list[city].gold = City_Gold(city);
    city_list[city].maintenance = City_Building_Maintenance(city);
    city_list[city].research = City_Research(city);
    city_list[city].power = City_Power(city);
    if (city_list[city].owner != PLAYER_HUMAN && city_list[city].owner != PLAYER_NEUTRAL) {
        difficulty = game_difficulty;
        /* BUG: a computer wizard's great city can yield less at a harder difficulty than at an
           easier one: production 115 at 400% makes 204, not 460. Each yield is an unsigned char, so
           a scaled value past 255 loses its multiples of 256. */
        city_list[city].food = (long)city_list[city].food * ai_difficulty_percent[difficulty][AI_PERCENT_FOOD] / 100;
        city_list[city].production = (long)city_list[city].production *
            ai_difficulty_percent[difficulty][AI_PERCENT_PRODUCTION] / 100;
        city_list[city].power = (long)city_list[city].power * ai_difficulty_percent[difficulty][AI_PERCENT_POWER] / 100;
        city_list[city].gold = (long)city_list[city].gold * ai_difficulty_percent[difficulty][AI_PERCENT_GOLD] / 100;
        city_list[city].research = (long)city_list[city].research *
            ai_difficulty_percent[difficulty][AI_PERCENT_RESEARCH] / 100;
        city_list[city].maintenance = (long)city_list[city].maintenance *
            ai_difficulty_percent[difficulty][AI_PERCENT_UPKEEP] / 100;
    }
}

/* Sets every wizard's power for the turn: each node's power (a Warp Node's -5), by the magic
   setting, conjunctions, masteries and Node Mastery, scaled by difficulty for the computer
   wizards, plus its cities' power and its volcanoes; 0 under Mana Short or while banished. */
void far Compute_Wizards_Power(void)
{
    int owner;
    int unused[6];
    int i;
    int node_power;

    for (i = 0; i < num_players; i++) {
        wizard_records[i].power = 0;
        unused[i] = 0;
    }
    if (random_events->mana_short_status == EVENT_STATUS_LASTING)
        return;
    for (i = 0; i < NUM_NODES; i++) {
        if (magic_nodes[i].owner > PLAYER_NONE) {
            owner = magic_nodes[i].owner;
            if ((magic_nodes[i].flags & NODE_WARPED) > 0) {
                wizard_records[owner].power -= 5;
            } else {
                node_power = magic_nodes[i].power * (game_magic + 1) / 2;
                /* by NODE_ constant */
                if (random_events->red_conjunction_status == EVENT_STATUS_LASTING) {
                    if (magic_nodes[i].type == NODE_SORCERY)
                        node_power /= 2;
                    if (magic_nodes[i].type == NODE_NATURE)
                        node_power /= 2;
                    if (magic_nodes[i].type == NODE_CHAOS)
                        node_power *= 2;
                }
                if (random_events->blue_conjunction_status == EVENT_STATUS_LASTING) {
                    if (magic_nodes[i].type == NODE_SORCERY)
                        node_power *= 2;
                    if (magic_nodes[i].type == NODE_NATURE)
                        node_power /= 2;
                    if (magic_nodes[i].type == NODE_CHAOS)
                        node_power /= 2;
                }
                if (random_events->green_conjunction_status == EVENT_STATUS_LASTING) {
                    if (magic_nodes[i].type == NODE_SORCERY)
                        node_power /= 2;
                    if (magic_nodes[i].type == NODE_NATURE)
                        node_power *= 2;
                    if (magic_nodes[i].type == NODE_CHAOS)
                        node_power /= 2;
                }
                if (magic_nodes[i].type == NODE_SORCERY && wizard_records[owner].sorcery_mastery > 0)
                    node_power *= 2;
                if (magic_nodes[i].type == NODE_CHAOS && wizard_records[owner].chaos_mastery > 0)
                    node_power *= 2;
                if (magic_nodes[i].type == NODE_NATURE && wizard_records[owner].nature_mastery > 0)
                    node_power *= 2;
                if (wizard_records[owner].node_mastery > 0)
                    node_power *= 2;
                wizard_records[owner].power += node_power;
            }
        }
    }
    for (i = 1; i < num_players; i++)
        wizard_records[i].power = (long)wizard_records[i].power *
            ai_difficulty_percent[game_difficulty][AI_PERCENT_POWER] / 100;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner > PLAYER_NONE && city_list[i].owner != PLAYER_NEUTRAL)
            wizard_records[city_list[i].owner].power += city_list[i].power;
    }
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].casting_spell == SPELL_SPELL_OF_RETURN) {  /* banished, casting Spell of Return */
            wizard_records[i].power = 0;
        } else {
            wizard_records[i].power += wizard_records[i].volcanoes;
            if (wizard_records[i].power < 0)
                wizard_records[i].power = 0;
        }
    }
}

/* A unit's gold upkeep per turn: its unit type's, for a normal unit or a hero (types up to UNIT_HERO_CHOSEN)
   other than a Noble one or the Chosen; none for a fantastic or undead unit. The computer
   wizards' is halved on Impossible and cut to 3/4 on Hard.
   Changed in CP 1.60 (IW075): computer wizards' units pay the full gold upkeep at every difficulty,
   not half at the highest level and three quarters at the next. */
int far Unit_Gold_Upkeep(int unit)
{
    int owner;
    int upkeep;

    owner = unit_list[unit].owner;
    upkeep = 0;
    if (!(unit_types[unit_list[unit].unit_type].abilities & ABILITY_FANTASTIC)) {
        if (unit_list[unit].unit_type > UNIT_HERO_CHOSEN) {
            upkeep += unit_types[unit_list[unit].unit_type].upkeep;
        } else if (!(hero_stats[owner][unit_list[unit].unit_type].abilities & HERO_NOBLE) &&
            unit_list[unit].unit_type != UNIT_HERO_CHOSEN) {
            upkeep += unit_types[unit_list[unit].unit_type].upkeep;
        }
    }
    if (unit_list[unit].mutations & MUTATION_UNDEAD)
        upkeep = 0;
    if (unit_list[unit].owner != PLAYER_HUMAN) {
        if (game_difficulty == DIFFICULTY_IMPOSSIBLE)
            upkeep /= 2;
        if (game_difficulty == DIFFICULTY_HARD)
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

/* A wizard's food upkeep: one per normal unit (type over UNIT_HERO_CHOSEN, not fantastic) that is not undead. */
int far Army_Food_Upkeep(int player)
{
    int i;
    int upkeep;

    upkeep = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == player && !(unit_types[unit_list[i].unit_type].abilities & ABILITY_FANTASTIC) &&
            unit_list[i].unit_type > UNIT_HERO_CHOSEN && (unit_list[i].mutations & MUTATION_UNDEAD) == 0)
            upkeep++;
    }
    return upkeep;
}

/* Army_Food_Upkeep's food upkeep for every wizard at once, into upkeep[0..5] by owner. */
void far All_Armies_Food_Upkeep(int *upkeep)
{
    int i;

    for (i = 0; i < NUM_PLAYERS; i++)
        upkeep[i] = 0;
    for (i = 0; i < unit_count; i++) {
        /* LATENT BUG: each unit lost earlier in the turn would add one food upkeep to a value outside
           the six counts by owner. Remove_Unit, as Disband_Cheap_Units calls it, leaves its owner -1
           until Delete_Dead_Units, and -1 passes owner <= num_players, so it is counted in
           upkeep[-1], the stack word below the six counts; in Collect_Gold_Income, the only caller,
           that word is set again before anything reads it. */
        if (!(unit_types[unit_list[i].unit_type].abilities & ABILITY_FANTASTIC) &&
            unit_list[i].unit_type > UNIT_HERO_CHOSEN &&
            unit_list[i].owner <= num_players && (unit_list[i].mutations & MUTATION_UNDEAD) == 0)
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
    if (player != PLAYER_HUMAN) {
        mana_upkeep = ai_difficulty_percent[game_difficulty][AI_PERCENT_UPKEEP] * mana_upkeep / 100;
        gold_upkeep = ai_difficulty_percent[game_difficulty][AI_PERCENT_UPKEEP] * gold_upkeep / 100;
        food_upkeep = ai_difficulty_percent[game_difficulty][AI_PERCENT_UPKEEP] * food_upkeep / 100;
    }
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            gold_total += city_list[i].gold - city_list[i].maintenance;
            if (city_list[i].population < city_list[i].food)
                food_total += city_list[i].food - city_list[i].population;
        }
    }
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            if (hero_stats[player]
                [unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & HERO_NOBLE)
                gold_total += 10;
        }
    }
    *food = food_total - food_upkeep;
    /* BUG: while the units eat more than the cities' surplus food, the gold income on the main screen
       is too low by half the shortage. Collect_Gold_Income sells a surplus but charges nothing for a
       shortage; here a negative food is halved and added too. */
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
   the Chosen, cut to 3/4 (rounded up) by Conjurer, plus each of its enchantments'. */
int far Unit_Mana_Upkeep(int unit)
{
    int i;
    long enchantments;
    int bit;
    int upkeep;

    upkeep = 0;
    enchantments = unit_list[unit].enchantments;
    if (unit_types[unit_list[unit].unit_type].abilities & ABILITY_FANTASTIC) {
        if (unit_list[unit].mutations & MUTATION_UNDEAD)
            upkeep += unit_types[unit_list[unit].unit_type].upkeep * 3 / 2;
        else
            upkeep += unit_types[unit_list[unit].unit_type].upkeep;
    }
    if (unit_list[unit].unit_type == UNIT_HERO_CHOSEN)
        upkeep += unit_types[unit_list[unit].unit_type].upkeep;
    if (unit_list[unit].owner < num_players && wizard_records[unit_list[unit].owner].conjurer > 0)
        upkeep = (upkeep * 3 + 3) / 4;
    for (i = 0; i < NUM_UNIT_ENCHANTMENTS; i++) {
        bit = enchantments & 1;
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
    signed char far *spells;
    int i;

    upkeep = 0;
    spells = city_list[city].city_spells;
    for (i = 0; i < NUM_CITY_SPELLS; i++) {
        if (spells[i] == player + 1)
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
    for (i = 0; i < NUM_GLOBAL_ENCHANTMENTS; i++) {
        if (enchantments[i] > 0)
            upkeep += enchantment_upkeep[i];
    }
    return upkeep;
}

/* 1 if two units stand on the same square of the same plane, else 0; nothing calls it. */
int far Unused_Units_On_Same_Square(int unit_a, int unit_b)
{
    if (unit_list[unit_a].x == unit_list[unit_b].x && unit_list[unit_a].y == unit_list[unit_b].y &&
        unit_list[unit_a].plane == unit_list[unit_b].plane)
        return 1;
    else
        return 0;
}

/* Takes a unit out of the game (owner and plane -1). A hero leaves its slot;
   what becomes of it is given by mode, a REMOVE_ constant.
   Changed in CP 1.60 (W148FIX): removing a unit already removed (its owner -1) does nothing. */
void far Remove_Unit(int unit, int mode)
{
    int unused_owner;
    int i;

    unused_owner = unit_list[unit].owner;
    unit_list[unit].level = Calc_Unit_Base_Level(unit);
    if (mode == REMOVE_DISMISSED || unit_list[unit].unit_type == UNIT_HERO_CHOSEN) {
        unit_list[unit].finished = 1;
        if (unit_list[unit].hero_idx > -1) {
            for (i = 0; i < NUM_HERO_ITEMS; i++) {
                if (wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[i] > -1)
                    Destroy_Item(wizard_records[unit_list[unit].owner]
                        .heroes[unit_list[unit].hero_idx].items[i]);
                wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[i] = -1;
            }
            wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].unit_idx = -1;
            hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].level = unit_list[unit].level;
            if (unit_list[unit].owner == PLAYER_HUMAN) {
                player_heroes[unit_list[unit].unit_type].experience = unit_list[unit].experience;
                /* segment 0: the name is in DS */
                Far_String_Copy(player_heroes + unit_list[unit].unit_type,
                    wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].name, 0);
            }
        }
    } else {
        unit_list[unit].finished = 1;
        if (unit_list[unit].hero_idx > -1) {
            /* BUG: the items of a computer wizard's hero that it disbands, when its income falls
               short or the hero is held in Stasis, are lost, but go on counting against the
               MAX_ITEMS items a game can hold. The slots are emptied without Destroy_Item, which
               only a caller that has taken the items out first can do without. */
            for (i = 0; i < NUM_HERO_ITEMS; i++)
                wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items[i] = -1;
            wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].unit_idx = -1;
            if (mode != REMOVE_FOR_GOOD) {
                if (unit_list[unit].owner == PLAYER_HUMAN) {
                    player_heroes[unit_list[unit].unit_type].experience = unit_list[unit].experience;
                    Far_String_Copy(player_heroes + unit_list[unit].unit_type,
                        wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].name, 0);
                }
                /* dead */
                hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].level =
                    -(unit_list[unit].level + 1);
            } else {
                /* gone for good */
                hero_stats[unit_list[unit].owner][unit_list[unit].unit_type].level = HERO_LEVEL_GONE;
            }
        }
    }
    unit_list[unit].owner = PLAYER_NONE;
    unit_list[unit].plane = -1;
}

/* Sorts count signed bytes by insertion, largest first; nothing calls it. */
void far Unused_Sort_Bytes_Descending(signed char *bytes, int count)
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
    int num_units;

    num_units = 0;
    *count = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].owner != PLAYER_NONE &&
            unit_list[i].plane == plane) {
            units[num_units] = i;
            num_units = num_units + 1;
        }
    }
    *count = num_units;
}

/* Sums, over a wizard's cities, each building's state (1 built, 2 sold this turn) times its
   building_data unused_28, whose meaning is unknown; nothing calls it. */
int far Unused_Sum_Building_Field(int player)
{
    int total;
    int city;
    int building;

    total = 0;
    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == player) {
            for (building = 0; building < NUM_BUILDINGS; building++) {
                if (city_list[city].buildings[building] >= BUILT)
                    total += city_list[city].buildings[building] * building_data[building].unused_28;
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
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            if (hero_stats[player]
                [unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & HERO_SAGE)
                research_share += (unit_list[wizard_records[player].heroes[i].unit_idx].level + 1) * 3;
            if (hero_stats[player]
                [unit_list[wizard_records[player].heroes[i].unit_idx].unit_type].abilities & HERO_SUPER_SAGE)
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

    if (wizard_records[player].casting_spell != SPELL_SPELL_OF_RETURN) {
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
    if (wizard_records[player].conjurer > 0 && spell_data[spell].type == SPELL_TYPE_SUMMONING)
        bonus += 25;
    switch (realm) {
    case REALM_CHAOS:
        if (wizard_records[player].chaos_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[REALM_CHAOS] > 7)
            bonus += (wizard_records[player].spell_books[REALM_CHAOS] - 7) * 10;
        break;
    case REALM_NATURE:
        if (wizard_records[player].nature_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[REALM_NATURE] > 7)
            bonus += (wizard_records[player].spell_books[REALM_NATURE] - 7) * 10;
        break;
    case REALM_SORCERY:
        if (wizard_records[player].sorcery_mastery > 0)
            bonus += 15;
        if (wizard_records[player].spell_books[REALM_SORCERY] > 7)
            bonus += (wizard_records[player].spell_books[REALM_SORCERY] - 7) * 10;
        break;
    case REALM_LIFE:
        if (wizard_records[player].spell_books[REALM_LIFE] > 7)
            bonus += (wizard_records[player].spell_books[REALM_LIFE] - 7) * 10;
        break;
    case REALM_DEATH:
        if (wizard_records[player].spell_books[REALM_DEATH] > 7)
            bonus += (wizard_records[player].spell_books[REALM_DEATH] - 7) * 10;
        break;
    case REALM_ARCANE:
        if (wizard_records[player].runemaster > 0)
            bonus += 25;
        break;
    default:
        break;
    }
    return bonus;
}

/* A wizard's fame: its own, plus its Legendary heroes' (3 or 4.5 per level) and 10 for Just
   Cause. */
int far Wizard_Fame(int player)
{
    int i;
    int unit;
    int fame;

    fame = 0;
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        if (wizard_records[player].heroes[i].unit_idx > -1) {
            unit = wizard_records[player].heroes[i].unit_idx;
            if (hero_stats[player][unit_list[unit].unit_type].abilities & HERO_LEGENDARY)
                fame += (unit_list[unit].level + 1) * 3;
            if (hero_stats[player][unit_list[unit].unit_type].abilities & HERO_SUPER_LEGENDARY)
                fame += (unit_list[unit].level + 1) * 9 / 2;
        }
    }
    if (wizard_records[player].enchantments[GLOBAL_JUST_CAUSE] > 0)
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
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        if (wizard_records[player].heroes[i].unit_idx == -1) {
            slot = i;
            break;
        }
    }
    return slot;
}

/* The gold maintenance per turn of a city's buildings, built or replaced. */
int far City_Building_Maintenance(int city)
{
    int building;
    int maintenance;

    maintenance = 0;
    for (building = 0; building < NUM_BUILDINGS; building++) {
        if (city_list[city].buildings[building] == BUILT || city_list[city].buildings[building] == REPLACED) {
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
    /* Magic Spirit summons the first fantastic unit type */
    if (unit_list[unit].unit_type < spell_data[SPELL_MAGIC_SPIRIT].effect.w) {
        for (i = LEVEL_RECRUIT; i < LEVEL_ELITE + 1; i++) {
            if (unit_list[unit].experience >= level_experience[i])
                level = i;
        }
        if (unit_list[unit].hero_idx > -1) {
            for (i = HERO_LEVEL_CHAMPION; i < NUM_HERO_LEVELS; i++) {
                if (unit_list[unit].experience >= level_experience[i])
                    level = i;
            }
            if (unit_list[unit].experience >= level_experience[HERO_LEVEL_DEMI_GOD])
                unit_list[unit].experience = level_experience[HERO_LEVEL_DEMI_GOD];
        } else {
            if (unit_list[unit].experience >= level_experience[LEVEL_ELITE])
                unit_list[unit].experience = level_experience[LEVEL_ELITE];
        }
        if (level >= LEVEL_ELITE && (unit_list[unit].enchantments & ENCHANTMENT_HEROISM))
            unit_list[unit].enchantments = unit_list[unit].enchantments ^ ENCHANTMENT_HEROISM;
        if ((unit_list[unit].enchantments & ENCHANTMENT_HEROISM) && level < LEVEL_ELITE)
            level = LEVEL_ELITE;
        if (wizard_records[unit_list[unit].owner].warlord > 0)
            level++;
        /* Crusade, for a normal unit (below UNIT_MAGIC_SPIRIT) that is not undead */
        if (wizard_records[unit_list[unit].owner].enchantments[GLOBAL_CRUSADE] > 0 &&
            unit_list[unit].unit_type < UNIT_MAGIC_SPIRIT &&
            (unit_list[unit].mutations & MUTATION_UNDEAD) == 0)
            level++;
    }
    if (level > HERO_LEVEL_DEMI_GOD)
        level = HERO_LEVEL_DEMI_GOD;
    return level;
}

/* Unit's experience level from its experience alone, as Calc_Unit_Level without Heroism, Warlord and
   Crusade (capping the experience the same way); at most 8. */
int far Calc_Unit_Base_Level(int unit)
{
    int level;
    int i;

    level = unit_list[unit].level;
    /* Magic Spirit summons the first fantastic unit type */
    if (unit_list[unit].unit_type < spell_data[SPELL_MAGIC_SPIRIT].effect.w) {
        for (i = LEVEL_RECRUIT; i < LEVEL_ELITE + 1; i++) {
            if (unit_list[unit].experience >= level_experience[i])
                level = i;
        }
        if (unit_list[unit].hero_idx > -1) {
            for (i = HERO_LEVEL_CHAMPION; i < NUM_HERO_LEVELS; i++) {
                if (unit_list[unit].experience >= level_experience[i])
                    level = i;
            }
            if (unit_list[unit].experience >= level_experience[HERO_LEVEL_DEMI_GOD])
                unit_list[unit].experience = level_experience[HERO_LEVEL_DEMI_GOD];
        } else {
            if (unit_list[unit].experience >= level_experience[LEVEL_ELITE])
                unit_list[unit].experience = level_experience[LEVEL_ELITE];
        }
    }
    if (level > HERO_LEVEL_DEMI_GOD)
        level = HERO_LEVEL_DEMI_GOD;
    return level;
}

/* Moves a unit that does not fit its square to a square nearby, or loses it; a lost unit of the
   human player is logged in the End of Turn Summary as deserted to make room for new units. */
void far Move_Unit_Nearby_Or_Disband(int unit)
{
    int was_human;

    if (unit_list[unit].owner == PLAYER_HUMAN)
        was_human = 1;
    else
        was_human = 0;
    Move_Unit_Nearby_Or_Remove(unit);
    /* reason 3: " deserted to make room for new units" */
    if (unit_list[unit].owner == PLAYER_NONE && was_human == 1 && num_disbanded_units < MAX_REPORT_ITEMS) {
        disbanded_units[num_disbanded_units].unit_type = unit_list[unit].unit_type;
        disbanded_units[num_disbanded_units].reason = DISBANDED_FOR_ROOM;
        num_disbanded_units++;
    }
}

/* Makes room in a group grown past 9 units by a unit that has just arrived: the unit of least
   upkeep and level there is moved off or lost (Move_Unit_Nearby_Or_Disband), a neutral one removed.
   Changed in CP 1.60 (W149FEAT): the unit pushed out of an overfull stack is, for the human player,
   the unit just added, and for the computer players the one with the lowest cost/16 + level,
   instead of the lowest upkeep + level. */
void far Make_Room_In_Group(int unit)
{
    int least_value;
    int unit_value;
    int weakest;
    int count;
    int unused_x;
    int unused_y;
    int unused_plane;
    int units[10];
    int i;

    weakest = -999;
    least_value = 999;
    unused_x = unit_list[unit].x;
    unused_y = unit_list[unit].y;
    unused_plane = unit_list[unit].plane;
    List_Square_Units(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane, &count, units);
    if (count > MAX_STACK_UNITS) {
        for (i = 0; i < count; i++) {
            unit_value = Unit_Gold_Upkeep(units[i]) + Unit_Mana_Upkeep(units[i]);
            unit_value += unit_list[units[i]].level;
            if (unit_value <= least_value) {
                least_value = unit_value;
                weakest = units[i];
            }
        }
        if (unit_list[weakest].owner == PLAYER_NEUTRAL)
            Remove_Unit(weakest, REMOVE_DISMISSED);
        else
            Move_Unit_Nearby_Or_Disband(weakest);
    }
}
