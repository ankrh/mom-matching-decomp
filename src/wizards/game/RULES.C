/*
 * Rules of units, heroes and spells: adding a unit, its movement and combat rating, casting skill and
 * spell costs, and the hero a wizard may be offered.
 */
#include "GLOBALS.H"

/*
 * Adds a unit of unit_type for the owner at square (x, y) of the plane as unit_list's last unit, its
 * turn done; returns 1, or 0 if the unit limit is reached or a Settlers would empty a fortress city.
 * home_city 0..1999 is the city that built it: its Fighters Guild, War College and Altar of Battle
 * give experience, its Alchemists Guild and ores its weapon quality (the owner's Alchemy at least
 * magic weapons), the owner's Doom Mastery Chaos Channels; Settlers cost it a thousand people, and
 * a city they empty is removed. home_city HOME_CITY_NO_LIMIT (combat summons,
 * lair guardians) passes the computer's 951 and everyone's 981 limits; -1 - level starts the unit at
 * that level; -1 is none.
 * Changed in CP 1.60 (W473FEAT): the unit limits it checks are 1950, 1980 and 2000 instead of 950,
 * 980 and 1000.
 */
int far Add_Unit(int unit_type, int owner, int x, int y, int plane, int home_city)
{
    int player;

    if (owner != PLAYER_HUMAN && unit_count > MAX_UNITS_FOR_COMPUTER && home_city != HOME_CITY_NO_LIMIT) return 0;
    if (home_city != HOME_CITY_NO_LIMIT && unit_count > MAX_UNITS_FOR_ALL) return 0;
    if (unit_count == MAX_UNITS) return 0;
    unit_list[unit_count].x = x;
    unit_list[unit_count].y = y;
    unit_list[unit_count].plane = plane;
    unit_list[unit_count].owner = owner;
    unit_list[unit_count].movement = unit_types[unit_type].movement;
    unit_list[unit_count].unit_type = unit_type;
    unit_list[unit_count].hero_idx = -1;
    unit_list[unit_count].in_tower = 0;
    unit_list[unit_count].finished = 1;
    unit_list[unit_count].moves = 0;
    unit_list[unit_count].scouting = unit_types[unit_type].scouting;
    unit_list[unit_count].dest_x = 0;
    unit_list[unit_count].dest_y = 0;
    unit_list[unit_count].order = ORDER_NONE;
    unit_list[unit_count].level = LEVEL_RECRUIT;
    unit_list[unit_count].experience = 0;
    unit_list[unit_count].damage = 0;
    unit_list[unit_count].draw_priority = 0;
    unit_list[unit_count].enchantments = 0;
    unit_list[unit_count].mutations = 0;
    unit_list[unit_count].move_blocked = 0;
    unit_list[unit_count].road_turns_left = NOT_BUILDING_ROAD;
    if (home_city >= 0 && home_city < HOME_CITY_NO_LIMIT) {
        /* buildings: 1 built, 0 replaced by a better one */
        if (city_list[home_city].buildings[BUILDING_FIGHTERS_GUILD] == BUILT
            || city_list[home_city].buildings[BUILDING_FIGHTERS_GUILD] == REPLACED)
            unit_list[unit_count].experience = level_experience[LEVEL_REGULAR];
        if (city_list[home_city].buildings[BUILDING_WAR_COLLEGE] == BUILT
            || city_list[home_city].buildings[BUILDING_WAR_COLLEGE] == REPLACED)
            unit_list[unit_count].experience = level_experience[LEVEL_VETERAN];
        if (city_list[home_city].city_spells[CITY_SPELL_ALTAR_OF_BATTLE] > 0)
            unit_list[unit_count].experience = level_experience[LEVEL_ELITE];
        unit_list[unit_count].mutations = City_Weapon_Quality(home_city);
        if (unit_types[unit_type].abilities & ABILITY_CREATE_OUTPOST) {  /* Settlers take a thousand people */
            city_list[home_city].population -= 1;
            if (city_list[home_city].population == 0) {
                /* BUG: a fortress city of 1,000 people refused its Settlers keeps its thousand but
                   loses its growth toward the next: its population becomes 1,030. population_tens
                   is set to 3 before the fortress test below, which gives back only population. */
                city_list[home_city].population_tens = 3;
                if (city_list[home_city].owner < num_players) {
                    /* BUG: a city standing where a wizard's fortress once was (captured, or its wizard
                       defeated) still may not give up its last thousand to Settlers, and the human is
                       warned if that fortress was theirs, whoever owns the city now. The loop compares
                       each wizard_fortresses[player]'s square but never tests its active flag. */
                    for (player = 0; player < num_players; player++) {
                        if (city_list[home_city].x == wizard_fortresses[player].x
                            && city_list[home_city].y == wizard_fortresses[player].y
                            && city_list[home_city].plane == wizard_fortresses[player].plane) {
                            city_list[home_city].population += 1;
                            if (player == PLAYER_HUMAN) {
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_LAST_PEOPLE_STAY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            return 0;
                        }
                    }
                }
                Remove_City(home_city);
            }
        }
        if (wizard_records[owner].alchemy > 0 && unit_list[unit_count].mutations == WEAPON_NORMAL)
            unit_list[unit_count].mutations = WEAPON_MAGIC;
        /* Doom Mastery, normal units */
        if (wizard_records[owner].enchantments[GLOBAL_DOOM_MASTERY] > 0
            && !(unit_types[unit_type].abilities & ABILITY_FANTASTIC))
            Apply_Chaos_Channels(unit_count);
        unit_list[unit_count].level = Calc_Unit_Level(unit_count);
    } else if (home_city < -1) {
        home_city = abs(home_city) - 1;  /* now the level */
        unit_list[unit_count].experience = level_experience[home_city];
        unit_list[unit_count].level = Calc_Unit_Level(unit_count);
    }
    unit_count++;
    return 1;
}

/* Returns the wizard's casting skill: the least n whose 2 + 4 + ... + 2n reaches its skill
   points, plus 10 for Archmage. */
int far Calculate_Wizard_Skill(int player)
{
    int step;
    int skill;
    long points;

    step = 0;
    skill = 0;
    points = 0;
    while (wizard_records[player].skill_points > points) {
        skill++;
        step += 2;
        points += step;
    }
    if (wizard_records[player].archmage > 0) skill += 10;
    return skill;
}

/* Returns the wizard's casting cost for spell, in combat (in_combat 1) or overland (0): half again
   for Nature and Life spells under any wizard's Evil Omens, five times overland for eligibility
   0, 2 and 3, less Spell_Cost_Reduction's percent. */
int far Calculate_Spell_Cost(int player, int spell, int in_combat)
{
    int i;
    int evil_omens;
    int reduction;
    int cost;

    reduction = Spell_Cost_Reduction(player, spell);
    cost = spell_data[spell].cost;
    if (spell_data[spell].realm == REALM_NATURE || spell_data[spell].realm == REALM_LIFE) {
        evil_omens = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[GLOBAL_EVIL_OMENS] > 0) evil_omens = 1;
        }
        if (evil_omens == 1) cost = cost * 3 / 2;
    }
    if ((spell_data[spell].eligibility == ELIGIBILITY_BOTH || spell_data[spell].eligibility == ELIGIBILITY_PROTECTION
        || spell_data[spell].eligibility == ELIGIBILITY_COMBAT_WALL)
        && in_combat == 0)
        cost = cost * 5;
    cost -= (long)cost * reduction / 100;
    return cost;
}

/* Returns the percent the wizard's spell books above 7 in spell's realm, its masteries and
   Artificer (item creation), Conjurer (summoning) and Runemaster (Arcane) take off its cost. */
int far Spell_Cost_Reduction(int player, int spell)
{
    int extra_books;
    int spell_books;
    int percent;

    percent = 0;
    if (spell_data[spell].realm != REALM_ARCANE)
        spell_books = wizard_records[player].spell_books[spell_data[spell].realm];
    else
        spell_books = 0;
    if (spell_books > 7) {
        extra_books = spell_books - 7;
        percent += extra_books * 10;
    }
    if (spell_data[spell].realm == REALM_NATURE && wizard_records[player].nature_mastery > 0) percent += 15;
    if (spell_data[spell].realm == REALM_SORCERY && wizard_records[player].sorcery_mastery > 0) percent += 15;
    if (spell_data[spell].realm == REALM_CHAOS && wizard_records[player].chaos_mastery > 0) percent += 15;
    if (wizard_records[player].artificer > 0 && spell_data[spell].type == SPELL_TYPE_ITEM_CREATION) percent += 50;
    if (wizard_records[player].conjurer > 0 && spell_data[spell].type == SPELL_TYPE_SUMMONING) percent += 25;
    if (spell_data[spell].realm == REALM_ARCANE && wizard_records[player].runemaster > 0) percent += 25;
    return percent;
}

/* Returns how many of its six hero places the wizard has filled. */
int far Count_Wizard_Heroes(int player)
{
    int heroes;
    int i;

    heroes = 0;
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        if (wizard_records[player].heroes[i].unit_idx != -1) heroes++;
    }
    return heroes;
}

/* Returns how many of the wizard's 34 heroes are dead: hero_stats level negative, -20 being
   hired or gone. */
int far Count_Dead_Heroes(int player)
{
    int i;
    int dead;

    dead = 0;
    for (i = 0; i < UNIT_HERO_CHOSEN; i++) {
        if (hero_stats[player][i].level < 0 && hero_stats[player][i].level != HERO_LEVEL_GONE) dead++;
    }
    return dead;
}

/* Picks a random hero the wizard can get (not hired or dead, Life/Death heroes only with such books, Fame
   enough unless any_fame): any but the Chosen, an ordinary one or a champion, by kind, a HERO_KIND_
   constant. Returns it or -1.
   Changed in CP 1.60 (W473FEAT, W499FIX): a hero can be picked while there are fewer than 1979
   units instead of 999. */
int far Pick_Random_Hero(int player, int any_fame, int kind)
{
    int found;
    int fame;
    int tries;
    int max_tries;
    int hero;

    tries = 0;
    /* any_fame: a lair's prisoner or Summon Hero/Champion; otherwise a hero offering to be hired */
    if (any_fame > 0) max_tries = 100;
    else max_tries = 10;
    fame = Wizard_Fame(player);
    if (any_fame == 1) fame = 200;
    found = 0;
retry:  /* a goto, not a loop: a for (;;) with break gives other code */
    if (unit_count + 1 < MAX_UNITS) {
        do {
            tries++;
            if (kind == HERO_KIND_ANY) hero = Roll_Die(NUM_HERO_TYPES - 1) - 1;  /* Dwarf .. Chaos Warrior */
            else if (kind == HERO_KIND_ORDINARY) hero = Roll_Die(NUM_ORDINARY_HEROES) - 1;  /* Dwarf .. Warlock */
            else hero = Roll_Die(NUM_CHAMPIONS) + NUM_ORDINARY_HEROES - 1;  /* Unknown .. Chaos Warrior */
            if (hero_stats[player][hero].level >= 0
                && ((hero != UNIT_HERO_PRIESTESS && hero != UNIT_HERO_PALADIN)
                || wizard_records[player].spell_books[REALM_LIFE] > 0)
                && ((hero != UNIT_HERO_BLACK_KNIGHT && hero != UNIT_HERO_NECROMANCER)
                || wizard_records[player].spell_books[REALM_DEATH] > 0)
                && (unit_types[hero].cost - 100) / 10 <= fame)
                found = 1;
        } while (found == 0 && tries < max_tries);
    }
    if (kind == HERO_KIND_CHAMPION && found == 0) {
        /* BUG: Summon Champion with no champion left that the wizard can get finds another hero
           only if a single roll among all 34 heroes hits one it can get; else it finds none. tries
           is not reset before goto retry, so the do loop, already at max_tries, rolls once.
           Fixed in CP 1.60 (W285FIX). */
        kind = HERO_KIND_ANY;   /* no champion: the tries are used up, so one roll among all heroes */
        goto retry;
    }
    if (found == 0) return -1;
    else return hero;
}

/* Returns the unit's movement in half moves: its type's, at least 3 moves with Flight and 2
   with Chaos Channels' Demon Wings, a move more with Endurance, plus its hero items'
   movement; a ship's is half again if its owner alone has Wind Mastery, halved if more of the
   other wizards have it than its owner. Unit enchantments and item powers share their bits. */
int far Calculate_Unit_Movement(int unit)
{
    int item_endurance;
    int item_movement;
    int wind_mastery;
    int *items;
    long enchantments;
    int i;
    int movement;

    item_movement = 0;
    item_endurance = 0;
    enchantments = 0;
    if (unit_list[unit].hero_idx > -1) {
        items = wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items;
        for (i = 0; i < NUM_HERO_ITEMS; i++) {
            if (items[i] > -1) {
                if ((item_list[items[i]].powers & POWER_ENDURANCE) > 0) item_endurance = 1;
                enchantments = enchantments | item_list[items[i]].powers;
                item_movement += item_list[items[i]].movement;
            }
        }
    }
    movement = unit_types[unit_list[unit].unit_type].movement;
    enchantments = enchantments | unit_list[unit].enchantments;
    if (movement < 6 && (enchantments & ENCHANTMENT_FLIGHT)) movement = 6;
    if ((unit_list[unit].mutations & MUTATION_DEMON_WINGS) && movement < 4) movement = 4;
    if ((enchantments & ENCHANTMENT_ENDURANCE) > 0 || item_endurance == 1) movement += 2;
    movement += item_movement;
    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
        wind_mastery = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[GLOBAL_WIND_MASTERY] > 0) {
                if (unit_list[unit].owner == i) wind_mastery++;
                else wind_mastery--;
            }
        }
        if (wind_mastery > 0) movement = movement * 3 / 2;
        if (wind_mastery < 0) movement /= 2;
    }
    return movement;
}

/* Returns 1 if the unit is neither fantastic nor undead, as the unit enchantments for normal
   units only and Call Chaos's Chaos Channels need (Black Channels takes undead
   too); else 0.
   Changed in CP 1.60 (IW078): a unit changed by Chaos Channels no longer counts as a normal unit,
   as an undead one does not. */
int far Unit_Not_Fantastic_Or_Undead(int unit)
{
    int ok;

    ok = 1;
    if ((unit_types[unit_list[unit].unit_type].abilities & ABILITY_FANTASTIC)
        || (unit_list[unit].mutations & MUTATION_UNDEAD))
        ok = 0;
    return ok;
}

/* The PWR cheat of the magic screen: every wizard gets 10000 mana, gold and skill points, the
   skill they give, and every learnable spell; the human wizard loses its research choices and
   gets Detect Magic. */
void far Power_Cheat(void)
{
    int realm;
    int j;
    int i;

    for (i = 0; i < NUM_RESEARCH_CHOICES; i++) wizard_records[PLAYER_HUMAN].research_spells[i] = SPELL_NONE;
    for (i = 0; i < num_players; i++) {
        wizard_records[i].mana = 10000;
        wizard_records[i].gold = 10000;
        wizard_records[i].skill_points = 10000;
        wizard_records[i].skill = Calculate_Wizard_Skill(i);
        wizard_records[i].skill_left = wizard_records[i].skill;
        for (realm = 0; realm <= REALM_ARCANE; realm++) {
            for (j = 0; j < SPELLS_PER_REALM; j++) {
                if (wizard_records[i].spell_status[realm][j] % 2 == 1)
                    wizard_records[i].spell_status[realm][j] = SPELL_STATUS_KNOWN;
            }
        }
    }
    wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] = 1;
    wizard_records[PLAYER_HUMAN].researching_spell = SPELL_NONE;
}

/* Returns a unit type's combat rating, as the AI weighs a lair's guards: the Defense_Rating of
   all its figures' hit points, twice its Ranged_Attack_Rating (rocks, missiles, magic) and
   its Melee_Attack_Rating with any Thrown, Breath or Gaze (ranged attack type RANGED_THROWN and up).
   Changed in CP 1.60 (W151AI): a unit type's rating is its defense rating times its attack ratings
   over 8192, at most 1024, instead of their sum.
   Changed in CP 1.60 (W539): the unit type's To Hit raises its melee and ranged ratings. */
int far Unit_Type_Rating(int unit_type)
{
    int hit_points;     /* later the Thrown, Breath or Gaze range */
    int rating;

    rating = 0;
    hit_points = unit_types[unit_type].hit_points * unit_types[unit_type].figures;
    rating += Defense_Rating(hit_points, unit_types[unit_type].defense);
    if (unit_types[unit_type].ranged_attack_type / 10 <= RANGED_KIND_MAGIC)
        rating += Ranged_Attack_Rating(unit_types[unit_type].range, unit_types[unit_type].figures,
                                       unit_types[unit_type].attack_flags) * 2;
    /* arguments are evaluated right to left: the last one sets the range passed second */
    rating += Melee_Attack_Rating(unit_types[unit_type].melee, hit_points, unit_types[unit_type].figures,
                                  unit_types[unit_type].attack_flags,
                                  unit_types[unit_type].ranged_attack_type >= RANGED_THROWN
                                      ? (hit_points = unit_types[unit_type].range,
                                      unit_types[unit_type].ranged_attack_type)
                                      : (hit_points = 0, -1));
    return rating;
}

/* Returns a unit's combat rating, as the AI weighs its armies: like Unit_Type_Rating, but from
   the unit as it stands (Load_Battle_Unit), less its damage; 0 for no unit.
   Changed in CP 1.60 (W151AI): a unit's rating is its defense rating times its attack ratings over
   8192, at most 1024, instead of their sum.
   Changed in CP 1.60 (W539): the unit's To Hit, To Melee, To Range and To Defend bonuses raise its
   rating. */
int far Unit_Rating(int unit)
{
    int rating;
    int hit_points;     /* later the Thrown, Breath or Gaze range */

    /* BUG: a computer unit whose unit type number equals the number of units in the game is
       weighed as whatever unit's record was left one past the last unit, not as 0. The test is
       unit > unit_count where >= was meant; the AI's callers that pass a unit type for a unit
       (AIUNITS.C) reach unit_count. */
    if (unit < 0 || unit > unit_count) return 0;
    rating = 0;
    Load_Battle_Unit(unit, battle_unit);
    hit_points = battle_unit->figures * battle_unit->hit_points - battle_unit->front_figure_damage;
    rating += Defense_Rating(hit_points, battle_unit->defense);
    if (battle_unit->ranged_attack_type / 10 <= RANGED_KIND_MAGIC && battle_unit->ranged_attack_type != RANGED_NONE)
        rating += Ranged_Attack_Rating(battle_unit->range, battle_unit->figures,
                                       battle_unit->attack_flags | battle_unit->ranged_attack_flags) * 2;
    /* arguments are evaluated right to left: the last one sets the range passed second */
    rating += Melee_Attack_Rating(battle_unit->melee, hit_points, battle_unit->figures,
                                  battle_unit->attack_flags | battle_unit->melee_attack_flags,
                                  battle_unit->ranged_attack_type >= RANGED_THROWN
                                      ? (hit_points = battle_unit->range, battle_unit->ranged_attack_type)
                                      : (hit_points = 0, -1));
    return rating;
}

/* Sets the gold upkeep of the heroes and normal unit types (all before the first fantastic one,
   UNIT_MAGIC_SPIRIT) to cost / 50 rounded up, none for each race's Spearmen, and every unit type's sounds. */
void far Set_Unit_Type_Upkeep_And_Sounds(void)
{
    int unit_type;

    for (unit_type = 0; unit_type < UNIT_MAGIC_SPIRIT; unit_type++) {
        switch (unit_type) {
        /* the Spearmen of each of the 14 races */
        case UNIT_BARBARIAN_SPEARMEN:
        case UNIT_BEASTMEN_SPEARMEN:
        case UNIT_DARK_ELF_SPEARMEN:
        case UNIT_DRACONIAN_SPEARMEN:
        case UNIT_DWARVEN_SWORDSMEN: case UNIT_GNOLL_SPEARMEN: case UNIT_HALFLING_SPEARMEN:
        case UNIT_HIGH_ELF_SPEARMEN:
        case UNIT_HIGH_MEN_SPEARMEN:
        case UNIT_KLACKON_SPEARMEN:
        case UNIT_LIZARDMAN_SPEARMEN:
        case UNIT_NOMAD_SPEARMEN: case UNIT_ORC_SPEARMEN: case UNIT_TROLL_SPEARMEN:
            unit_types[unit_type].upkeep = 0;
            break;
        default:
            unit_types[unit_type].upkeep = (unit_types[unit_type].cost - 1) / 50 + 1;
        }
    }
    /* sounds: the high nibble is how the unit moves, the low one how it attacks */
    unit_types[UNIT_HERO_DWARF].sounds = 0x66;
    unit_types[UNIT_HERO_BARBARIAN].sounds = 0x66;
    unit_types[UNIT_HERO_SAGE].sounds = 0x67;
    unit_types[UNIT_HERO_DERVISH].sounds = 0x66;
    unit_types[UNIT_HERO_BEASTMASTER].sounds = 0x66;
    unit_types[UNIT_HERO_BARD].sounds = 0x66;
    unit_types[UNIT_HERO_ORC_WARRIOR].sounds = 0x66;
    unit_types[UNIT_HERO_HEALER].sounds = 0x66;
    unit_types[UNIT_HERO_HUNTRESS].sounds = 0x66;
    unit_types[UNIT_HERO_THIEF].sounds = 0x66;
    unit_types[UNIT_HERO_DRUID].sounds = 0x67;
    unit_types[UNIT_HERO_WAR_MONK].sounds = 0x66;
    unit_types[UNIT_HERO_WARRIOR_MAGE].sounds = 0x66;
    unit_types[UNIT_HERO_MAGICIAN].sounds = 0x67;
    unit_types[UNIT_HERO_ASSASSIN].sounds = 0x66;
    unit_types[UNIT_HERO_WIND_MAGE].sounds = 0x67;
    unit_types[UNIT_HERO_RANGER].sounds = 0x66;
    unit_types[UNIT_HERO_DRACONIAN].sounds = 0x86;
    unit_types[UNIT_HERO_WITCH].sounds = 0x67;
    unit_types[UNIT_HERO_GOLDEN_ONE].sounds = 0x66;
    unit_types[UNIT_HERO_NINJA].sounds = 0x66;
    unit_types[UNIT_HERO_ROGUE].sounds = 0x66;
    unit_types[UNIT_HERO_AMAZON].sounds = 0x66;
    unit_types[UNIT_HERO_WARLOCK].sounds = 0x67;
    unit_types[UNIT_HERO_UNKNOWN].sounds = 0x66;
    unit_types[UNIT_HERO_ILLUSIONIST].sounds = 0x67;
    unit_types[UNIT_HERO_SWORDSMAN].sounds = 0x66;
    unit_types[UNIT_HERO_PRIESTESS].sounds = 0x67;
    unit_types[UNIT_HERO_PALADIN].sounds = 0x66;
    unit_types[UNIT_HERO_BLACK_KNIGHT].sounds = 0x66;
    unit_types[UNIT_HERO_ELVEN_ARCHER].sounds = 0x66;
    unit_types[UNIT_HERO_KNIGHT].sounds = 0x66;
    unit_types[UNIT_HERO_NECROMANCER].sounds = 0x67;
    unit_types[UNIT_HERO_CHAOS_WARRIOR].sounds = 0x66;
    unit_types[UNIT_HERO_CHOSEN].sounds = 0x66;
    unit_types[UNIT_TRIREME].sounds = 0x86;
    unit_types[UNIT_GALLEY].sounds = 0x86;
    unit_types[UNIT_CATAPULT].sounds = 0x86;
    unit_types[UNIT_WARSHIP].sounds = 0x86;
    unit_types[UNIT_BARBARIAN_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_BARBARIAN_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_BARBARIAN_BOWMEN].sounds = 0x56;
    unit_types[UNIT_BARBARIAN_CAVALRY].sounds = 0x66;
    unit_types[UNIT_BARBARIAN_SHAMAN].sounds = 0x97;
    unit_types[UNIT_BARBARIAN_SETTLERS].sounds = 0x96;
    unit_types[UNIT_BARBARIAN_BERSERKERS].sounds = 0x56;
    unit_types[UNIT_BEASTMEN_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_BEASTMEN_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_BEASTMEN_HALBERDIERS].sounds = 0x56;
    unit_types[UNIT_BEASTMEN_BOWMEN].sounds = 0x56;
    unit_types[UNIT_BEASTMEN_PRIESTS].sounds = 0x97;
    unit_types[UNIT_BEASTMEN_MAGICIANS].sounds = 0x97;
    unit_types[UNIT_BEASTMEN_ENGINEERS].sounds = 0x56;
    unit_types[UNIT_BEASTMEN_SETTLERS].sounds = 0x96;
    unit_types[UNIT_BEASTMEN_CENTAURS].sounds = 0x66;
    unit_types[UNIT_BEASTMEN_MANTICORES].sounds = 0x83;
    unit_types[UNIT_BEASTMEN_MINOTAURS].sounds = 0x55;
    unit_types[UNIT_DARK_ELF_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_DARK_ELF_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_DARK_ELF_HALBERDIERS].sounds = 0x56;
    unit_types[UNIT_DARK_ELF_CAVALRY].sounds = 0x66;
    unit_types[UNIT_DARK_ELF_PRIESTS].sounds = 0x97;
    unit_types[UNIT_DARK_ELF_SETTLERS].sounds = 0x96;
    unit_types[UNIT_DARK_ELF_NIGHTBLADES].sounds = 0x06;
    unit_types[UNIT_DARK_ELF_WARLOCKS].sounds = 0x97;
    unit_types[UNIT_DARK_ELF_NIGHTMARES].sounds = 0x86;
    unit_types[UNIT_DRACONIAN_SPEARMEN].sounds = 0x86;
    unit_types[UNIT_DRACONIAN_SWORDSMEN].sounds = 0x86;
    unit_types[UNIT_DRACONIAN_HALBERDIERS].sounds = 0x86;
    unit_types[UNIT_DRACONIAN_BOWMEN].sounds = 0x86;
    unit_types[UNIT_DRACONIAN_SHAMAN].sounds = 0x87;
    unit_types[UNIT_DRACONIAN_MAGICIANS].sounds = 0x87;
    unit_types[UNIT_DRACONIAN_ENGINEERS].sounds = 0x86;
    unit_types[UNIT_DRACONIAN_SETTLERS].sounds = 0x96;
    unit_types[UNIT_DRACONIAN_DOOM_DRAKES].sounds = 0x74;
    unit_types[UNIT_DRACONIAN_AIR_SHIP].sounds = 0x86;
    unit_types[UNIT_DWARVEN_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_DWARVEN_HALBERDIERS].sounds = 0x56;
    unit_types[UNIT_DWARVEN_ENGINEERS].sounds = 0x56;
    unit_types[UNIT_DWARVEN_HAMMERHANDS].sounds = 0x56;
    unit_types[UNIT_DWARVEN_STEAM_CANNON].sounds = 0x96;
    unit_types[UNIT_DWARVEN_GOLEM].sounds = 0xD6;
    unit_types[UNIT_DWARVEN_SETTLERS].sounds = 0x96;
    unit_types[UNIT_GNOLL_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_GNOLL_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_GNOLL_HALBERDIERS].sounds = 0x56;
    unit_types[UNIT_GNOLL_BOWMEN].sounds = 0x56;
    unit_types[UNIT_GNOLL_SETTLERS].sounds = 0x96;
    unit_types[UNIT_GNOLL_WOLF_RIDERS].sounds = 0x96;
    unit_types[UNIT_HALFLING_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_HALFLING_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_HALFLING_BOWMEN].sounds = 0x56;
    unit_types[UNIT_HALFLING_SHAMAN].sounds = 0x97;
    unit_types[UNIT_HALFLING_SETTLERS].sounds = 0x96;
    unit_types[UNIT_HALFLING_SLINGERS].sounds = 0x96;
    unit_types[UNIT_HIGH_ELF_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_HIGH_ELF_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_HIGH_ELF_HALBERDIERS].sounds = 0x56;
    unit_types[UNIT_HIGH_ELF_CAVALRY].sounds = 0x66;
    unit_types[UNIT_HIGH_ELF_MAGICIANS].sounds = 0x97;
    unit_types[UNIT_HIGH_ELF_SETTLERS].sounds = 0x96;
    unit_types[UNIT_HIGH_ELF_LONGBOWMEN].sounds = 0x56;
    unit_types[UNIT_HIGH_ELF_ELVEN_LORDS].sounds = 0x66;
    unit_types[UNIT_HIGH_ELF_PEGASAI].sounds = 0x86;
    unit_types[UNIT_HIGH_MEN_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_HIGH_MEN_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_HIGH_MEN_BOWMEN].sounds = 0x56;
    unit_types[UNIT_HIGH_MEN_CAVALRY].sounds = 0x66;
    unit_types[UNIT_HIGH_MEN_PRIESTS].sounds = 0x97;
    unit_types[UNIT_HIGH_MEN_MAGICIANS].sounds = 0x97;
    unit_types[UNIT_HIGH_MEN_ENGINEERS].sounds = 0x56;
    unit_types[UNIT_HIGH_MEN_SETTLERS].sounds = 0x96;
    unit_types[UNIT_HIGH_MEN_PIKEMEN].sounds = 0x56;
    unit_types[UNIT_HIGH_MEN_PALADINS].sounds = 0x66;
    unit_types[UNIT_KLACKON_SPEARMEN].sounds = 0x96;
    unit_types[UNIT_KLACKON_SWORDSMEN].sounds = 0x96;
    unit_types[UNIT_KLACKON_HALBERDIERS].sounds = 0x96;
    unit_types[UNIT_KLACKON_ENGINEERS].sounds = 0x96;
    unit_types[UNIT_KLACKON_SETTLERS].sounds = 0x96;
    unit_types[UNIT_KLACKON_STAG_BEETLE].sounds = 0x96;
    unit_types[UNIT_LIZARDMAN_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_LIZARDMAN_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_LIZARDMAN_HALBERDIERS].sounds = 0x56;
    unit_types[UNIT_LIZARDMAN_JAVELINEERS].sounds = 0x56;
    unit_types[UNIT_LIZARDMAN_SHAMAN].sounds = 0x97;
    unit_types[UNIT_LIZARDMAN_SETTLERS].sounds = 0x96;
    unit_types[UNIT_LIZARDMAN_DRAGON_TURTLE].sounds = 0xD6;
    unit_types[UNIT_NOMAD_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_NOMAD_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_NOMAD_BOWMEN].sounds = 0x56;
    unit_types[UNIT_NOMAD_PRIESTS].sounds = 0x97;
    unit_types[UNIT_NOMAD_MAGICIANS].sounds = 0x97;
    unit_types[UNIT_NOMAD_SETTLERS].sounds = 0x96;
    unit_types[UNIT_NOMAD_HORSEBOWMEN].sounds = 0x66;
    unit_types[UNIT_NOMAD_PIKEMEN].sounds = 0x56;
    unit_types[UNIT_NOMAD_RANGERS].sounds = 0x56;
    unit_types[UNIT_NOMAD_GRIFFINS].sounds = 0x84;
    unit_types[UNIT_ORC_SPEARMEN].sounds = 0x56;
    unit_types[UNIT_ORC_SWORDSMEN].sounds = 0x56;
    unit_types[UNIT_ORC_HALBERDIERS].sounds = 0x56;
    unit_types[UNIT_ORC_BOWMEN].sounds = 0x56;
    unit_types[UNIT_ORC_CAVALRY].sounds = 0x66;
    unit_types[UNIT_ORC_SHAMAN].sounds = 0x97;
    unit_types[UNIT_ORC_MAGICIANS].sounds = 0x97;
    unit_types[UNIT_ORC_ENGINEERS].sounds = 0x56;
    unit_types[UNIT_ORC_SETTLERS].sounds = 0x96;
    unit_types[UNIT_ORC_WYVERN_RIDERS].sounds = 0x74;
    unit_types[UNIT_TROLL_SPEARMEN].sounds = 0x55;
    unit_types[UNIT_TROLL_SWORDSMEN].sounds = 0x55;
    unit_types[UNIT_TROLL_HALBERDIERS].sounds = 0x55;
    unit_types[UNIT_TROLL_SHAMAN].sounds = 0x97;
    unit_types[UNIT_TROLL_SETTLERS].sounds = 0x95;
    unit_types[UNIT_TROLL_WAR_TROLLS].sounds = 0x55;
    unit_types[UNIT_TROLL_WAR_MAMMOTHS].sounds = 0xA2;
    unit_types[UNIT_MAGIC_SPIRIT].sounds = 0x93;
    unit_types[UNIT_HELL_HOUNDS].sounds = 0x93;
    unit_types[UNIT_GARGOYLES].sounds = 0x82;
    unit_types[UNIT_FIRE_GIANT].sounds = 0xD5;
    unit_types[UNIT_FIRE_ELEMENTAL].sounds = 0x83;
    unit_types[UNIT_CHAOS_SPAWN].sounds = 0x82;
    unit_types[UNIT_CHIMERA].sounds = 0x82;
    unit_types[UNIT_DOOM_BAT].sounds = 0x82;
    unit_types[UNIT_EFREET].sounds = 0x86;
    unit_types[UNIT_HYDRA].sounds = 0xA1;
    unit_types[UNIT_GREAT_DRAKE].sounds = 0x70;
    unit_types[UNIT_SKELETONS].sounds = 0x96;
    unit_types[UNIT_GHOULS].sounds = 0x96;
    unit_types[UNIT_NIGHT_STALKER].sounds = 0x93;
    unit_types[UNIT_WEREWOLVES].sounds = 0x93;
    unit_types[UNIT_DEMON].sounds = 0x82;
    unit_types[UNIT_WRAITHS].sounds = 0x82;
    unit_types[UNIT_SHADOW_DEMONS].sounds = 0x82;
    unit_types[UNIT_DEATH_KNIGHTS].sounds = 0x66;
    unit_types[UNIT_DEMON_LORD].sounds = 0x71;
    unit_types[UNIT_ZOMBIES].sounds = 0x96;
    unit_types[UNIT_UNICORNS].sounds = 0xB3;
    unit_types[UNIT_GUARDIAN_SPIRIT].sounds = 0x83;
    unit_types[UNIT_ANGEL].sounds = 0x86;
    unit_types[UNIT_ARCH_ANGEL].sounds = 0x86;
    unit_types[UNIT_WAR_BEARS].sounds = 0x93;
    unit_types[UNIT_SPRITES].sounds = 0x87;
    unit_types[UNIT_COCKATRICES].sounds = 0x87;
    unit_types[UNIT_BASILISK].sounds = 0xD2;
    unit_types[UNIT_GIANT_SPIDERS].sounds = 0x93;
    unit_types[UNIT_STONE_GIANT].sounds = 0xD5;
    unit_types[UNIT_COLOSSUS].sounds = 0xA5;
    unit_types[UNIT_GORGONS].sounds = 0x72;
    unit_types[UNIT_EARTH_ELEMENTAL].sounds = 0xA1;
    unit_types[UNIT_BEHEMOTH].sounds = 0xA1;
    unit_types[UNIT_GREAT_WYRM].sounds = 0xC0;
    unit_types[UNIT_FLOATING_ISLAND].sounds = 0x08;
    unit_types[UNIT_PHANTOM_BEAST].sounds = 0x08;
    unit_types[UNIT_PHANTOM_WARRIORS].sounds = 0x08;
    unit_types[UNIT_STORM_GIANT].sounds = 0xA5;
    unit_types[UNIT_AIR_ELEMENTAL].sounds = 0x82;
    unit_types[UNIT_DJINN].sounds = 0xB6;
    unit_types[UNIT_SKY_DRAKE].sounds = 0x70;
    unit_types[UNIT_NAGAS].sounds = 0x92;
}

/* Removes the production reports of city, which is leaving city_list (Remove_City), and
   renumbers those of the cities after it. */
void far Remove_City_Production_Reports(int city)
{
    int i;
    int j;

    for (i = 0; i < num_production_reports; i++) {
        if (production_reports[i].city > city) {
            production_reports[i].city -= 1;
        } else if (production_reports[i].city == city) {
            /* BUG: when a city of the human's with a production report is removed, each later city
               is reported with what the report before its own held, and the next report is shown
               for the city after its own (a second report of the removed city stays, shown for the
               city that takes its place in city_list). Only .city is
               moved down, not .producing, and the report moved into place i is not tested again. */
            for (j = i; j < num_production_reports; j++)
                production_reports[j].city = production_reports[j + 1].city;
            num_production_reports -= 1;
        }
    }
}
