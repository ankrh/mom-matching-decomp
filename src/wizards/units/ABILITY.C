/*
 * The names, pictures and help of a unit's abilities, items and enchantments, as the unit view lists
 * them.
 */
#include "GLOBALS.H"
struct Hero_Ability hero_abilities[NUM_HERO_ABILITIES] = {
    {HERO_LEADERSHIP, 43, 515},
    {HERO_SUPER_LEADERSHIP, 43, 515},
    {HERO_LEGENDARY, 45, 516},
    {HERO_SUPER_LEGENDARY, 45, 516},
    {HERO_BLADEMASTER, 47, 517},
    {HERO_SUPER_BLADEMASTER, 47, 517},
    {HERO_ARMSMASTER, 46, 518},
    {HERO_SUPER_ARMSMASTER, 46, 518},
    {HERO_CONSTITUTION, 50, 519},
    {HERO_SUPER_CONSTITUTION, 50, 519},
    {HERO_MIGHT, 52, 520},
    {HERO_SUPER_MIGHT, 52, 520},
    {HERO_ARCANE_POWER, 54, 521},
    {HERO_SUPER_ARCANE_POWER, 54, 521},
    {HERO_SAGE, 61, 522},
    {HERO_SUPER_SAGE, 61, 522},
    {HERO_PRAYERMASTER, 57, 523},
    {HERO_SUPER_PRAYERMASTER, 57, 523},
    {HERO_AGILITY, 143, 627},
    {HERO_SUPER_AGILITY, 143, 627},
    {HERO_LUCKY, 58, 524},
    {HERO_CHARMED, 59, 525},
    {HERO_NOBLE, 60, 526}
};
struct Unit_Ability ability_table[NUM_LISTED_ABILITIES] = {
    {"Large Shield", ABILITY_LARGE_SHIELD, 14, 396},
    {"Plane Shift", ABILITY_PLANE_SHIFT, 4, 397},
    {"Wall Crusher", ABILITY_WALL_CRUSHER, 15, 398},
    {"Healer", ABILITY_HEALER, 16, 399},
    {"Create Outpost", ABILITY_CREATE_OUTPOST, 17, 400},
    {"Invisibility", ABILITY_INVISIBILITY, 18, 401},
    {"Create Undead", ABILITY_CREATE_UNDEAD, 19, 402},
    {"Long Range", ABILITY_LONG_RANGE, 129, 403},
    {"Land Corruption", ABILITY_LAND_CORRUPTION, 21, 404},
    {"Meld With Node", ABILITY_MELD_WITH_NODE, 40, 405},
    {"Non Corporeal", ABILITY_NON_CORPOREAL, 22, 406},
    {"Wind Walking", ABILITY_WIND_WALKING, 23, 407},
    {"Regeneration", ABILITY_REGENERATION, 24, 408},
    {"Purify", ABILITY_PURIFY, 25, 409},
    {"Negate First Strike", ABILITY_NEGATE_FIRST_STRIKE, 48, 410}
};
struct Unit_Ability immunity_table[NUM_LISTED_IMMUNITIES] = {
    {"Lucky", ABILITY_LUCKY, 127, 411},
    {"Poison Immunity", ABILITY_POISON_IMMUNITY, 5, 412},
    {"Fire Immunity", ABILITY_FIRE_IMMUNITY, 6, 413},
    {"Stoning Immunity", ABILITY_STONING_IMMUNITY, 7, 414},
    {"Weapon Immunity", ABILITY_WEAPON_IMMUNITY, 8, 415},
    {"Missiles Immunity", ABILITY_MISSILES_IMMUNITY, 9, 416},
    {"Illusions Immunity", ABILITY_ILLUSIONS_IMMUNITY, 10, 417},
    {"Cold Immunity", ABILITY_COLD_IMMUNITY, 11, 418},
    {"Magic Immunity", ABILITY_MAGIC_IMMUNITY, 12, 419},
    {"Death Immunity", ABILITY_DEATH_IMMUNITY, 49, 420}
};
struct Unit_Ability spell_ability_table[NUM_SPELL_ABILITIES] = {
    {"Healing Spell", ABILITY_HEALING_SPELL, 38, 421},
    {"Fire Ball Spell", ABILITY_FIREBALL_SPELL, 39, 422},
    {"Doombolt Spell", ABILITY_DOOM_BOLT_SPELL, 41, 423},
    {"Immolation", ABILITY_IMMOLATION, 32, 424},
    {"Cause Fear Spell", ABILITY_CAUSE_FEAR_SPELL, 132, 425},
    {"Web Spell", ABILITY_WEB_SPELL, 131, 426},
    {"Resistance To All", ABILITY_RESISTANCE_TO_ALL, 33, 427},
    {"Holy Bonus", ABILITY_HOLY_BONUS, 34, 428}
};
struct Unit_Ability attack_flag_table[NUM_ATTACK_FLAGS] = {
    {"Armor Piercing", ABILITY_ARMOR_PIERCING, 28, 429},
    {"First Strike", ABILITY_FIRST_STRIKE, 29, 430},
    {"Poison", ABILITY_POISON, 30, 431},
    {"Life Steal", ABILITY_LIFE_STEAL, 31, 432},
    {"Automatic Damage", ABILITY_AUTOMATIC_DAMAGE, 140, 433},
    {"Destruction", ABILITY_DESTRUCTION, 116, 434},
    {"Illusion", ABILITY_ILLUSION, 35, 435},
    {"Stoning Touch", ABILITY_STONING_TOUCH, 27, 436},
    {"Death Touch", ABILITY_DEATH_TOUCH, 141, 437},
    {"Power Drain", ABILITY_POWER_DRAIN, 142, 438},
    {"Dispel Evil", ABILITY_DISPEL_EVIL, 133, 439}
};
struct Chaos_Channel_Ability chaos_channel_abilities[NUM_CHAOS_CHANNEL_ABILITIES] = {
    {"Chaos Channel", MUTATION_DEMON_SKIN, 62, 440},
    {"Chaos Channel", MUTATION_DEMON_WINGS, 63, 441},
    {"Chaos Channel", MUTATION_FIRE_BREATH, 64, 442}
};
struct Ranged_Attack_Ability ranged_attack_abilities[NUM_RANGED_ATTACK_ABILITIES] = {
    {"Thrown", RANGED_THROWN, 130, 443},
    {"Fire Breath", RANGED_FIRE_BREATH, 138, 444},
    {"Lightning", RANGED_LIGHTNING_BREATH, 137, 445},
    {"Stoning Gaze", RANGED_STONING_GAZE, 26, 446},
    {"Doom Gaze", RANGED_DOOM_GAZE, 134, 447},
    {"Death Gaze", RANGED_DEATH_GAZE, 135, 448}
};
struct Unit_Spell unit_enchantment_table[NUM_UNIT_ENCHANTMENTS] = {
    {"Immolation", ENCHANTMENT_IMMOLATION, 117, 449},
    {"Guardian Wind", ENCHANTMENT_GUARDIAN_WIND, 118, 450},
    {"Berserk", ENCHANTMENT_BERSERK, 128, 451},
    {"Cloak Of Fear", ENCHANTMENT_CLOAK_OF_FEAR, 97, 452},
    {"Black Channels", ENCHANTMENT_BLACK_CHANNELS, 67, 453},
    {"Wraith Form", ENCHANTMENT_WRAITH_FORM, 68, 454},
    {"Regenerate", ENCHANTMENT_REGENERATION, 69, 455},
    {"Path Finding", ENCHANTMENT_PATH_FINDING, 70, 456},
    {"Water Walking", ENCHANTMENT_WATER_WALKING, 71, 457},
    {"Elemental Armor", ENCHANTMENT_ELEMENTAL_ARMOR, 73, 458},
    {"Resist Elements", ENCHANTMENT_RESIST_ELEMENTS, 72, 459},
    {"Stone Skin", ENCHANTMENT_STONE_SKIN, 74, 460},
    {"Iron Skin", ENCHANTMENT_IRON_SKIN, 75, 461},
    {"Endurance", ENCHANTMENT_ENDURANCE, 76, 462},
    {"Spell Lock", ENCHANTMENT_SPELL_LOCK, 119, 463},
    {"Invisibility", ENCHANTMENT_INVISIBILITY, 78, 464},
    {"Wind Walking", ENCHANTMENT_WIND_WALKING, 79, 465},
    {"Flight", ENCHANTMENT_FLIGHT, 80, 466},
    {"Resist Magic", ENCHANTMENT_RESIST_MAGIC, 81, 467},
    {"Magic Immunity", ENCHANTMENT_MAGIC_IMMUNITY, 82, 468},
    {"Flame Blade", ENCHANTMENT_FLAME_BLADE, 83, 469},
    {"Eldritch Weapon", ENCHANTMENT_ELDRITCH_WEAPON, 84, 470},
    {"True Sight", ENCHANTMENT_TRUE_SIGHT, 85, 471},
    {"Holy Weapon", ENCHANTMENT_HOLY_WEAPON, 86, 472},
    {"Heroism", ENCHANTMENT_HEROISM, 87, 473},
    {"Bless", ENCHANTMENT_BLESS, 88, 474},
    {"Lion Heart", ENCHANTMENT_LIONHEART, 89, 475},
    {"Giant Strength", ENCHANTMENT_GIANT_STRENGTH, 65, 476},
    {"Planar Travel", ENCHANTMENT_PLANAR_TRAVEL, 91, 477},
    {"Holy Armor", ENCHANTMENT_HOLY_ARMOR, 92, 478},
    {"Righteousness", ENCHANTMENT_RIGHTEOUSNESS, 93, 479},
    {"Invulnerability", ENCHANTMENT_INVULNERABILITY, 94, 480}
};
struct Unit_Spell combat_spell_table[NUM_LISTED_COMBAT_SPELLS] = {
    {"Vertigo", COMBAT_SPELL_VERTIGO, 101, 481},
    {"Confusion", COMBAT_SPELL_CONFUSION, 111, 482},
    {"Whirlwind", COMBAT_SPELL_WHIRLWIND, 112, 483},
    {"Mind Storm", COMBAT_SPELL_MIND_STORM, 113, 484},
    {"Shatter", COMBAT_SPELL_SHATTER, 95, 485},
    {"Weakness", COMBAT_SPELL_WEAKNESS, 96, 486},
    {"Black Sleep", COMBAT_SPELL_BLACK_SLEEP, 114, 487},
    {"Warp Creature", COMBAT_SPELL_WARP_MELEE, 122, 488},
    {"Warp Creature", COMBAT_SPELL_WARP_DEFENSE, 123, 489},
    {"Warp Creature", COMBAT_SPELL_WARP_RESISTANCE, 124, 490},
    {"Mind Twist", COMBAT_SPELL_MIND_TWIST, 121, 491},
    {"Haste", COMBAT_SPELL_HASTE, 77, 492},
    {"Web", COMBAT_SPELL_WEB, 99, 493},
    {"Creature Binding", COMBAT_SPELL_CREATURE_BINDING, 100, 494},
    {"Posession", COMBAT_SPELL_POSSESSION, 98, 495}
};
struct Unit_Spell item_enchantment_table[NUM_ITEM_ENCHANTMENTS] = {
    {"Magic Immunity", POWER_MAGIC_IMMUNITY, 0, 556},
    {"Regenerate", POWER_REGENERATION, 1, 557},
    {"Haste", POWER_HASTE, 2, 558},
    {"True Sight", POWER_TRUE_SIGHT, 3, 559},
    {"Path Finding", POWER_PATH_FINDING, 4, 560},
    {"Water Walking", POWER_WATER_WALKING, 5, 561},
    {"Bless", POWER_BLESS, 6, 562},
    {"Lion Heart", POWER_LIONHEART, 7, 563},
    {"Invisibility", POWER_INVISIBILITY, 8, 564},
    {"Planar Travel", POWER_PLANAR_TRAVEL, 9, 565},
    {"Endurance", POWER_ENDURANCE, 10, 566},
    {"Righteousness", POWER_RIGHTEOUSNESS, 11, 567},
    {"Invulnerability", POWER_INVULNERABILITY, 12, 568},
    {"Resist Elements", POWER_RESIST_ELEMENTS, 13, 569},
    {"Elemental Armor", POWER_ELEMENTAL_ARMOR, 14, 570},
    {"Cloak Of Fear", POWER_CLOAK_OF_FEAR, 15, 571},
    {"Flight", POWER_FLIGHT, 16, 572},
    {"Resist Magic", POWER_RESIST_MAGIC, 17, 573},
    {"Guardian Wind", POWER_GUARDIAN_WIND, 21, 574},
    {"Giant Strength", POWER_GIANT_STRENGTH, 20, 575},
    {"Merging", POWER_MERGING, ITEM_POWER_ICON_MERGING, 576}
};
/* by level: Recruit to Ultra Elite, then Champion */
char *unit_level_names[NUM_LEVELS] = {"Recruit", "Regular", "Veteran", "Elite", "Ultra Elite", "Champion"};
char *hero_level_names[NUM_HERO_LEVELS] = {"Hero", "Myrmidon", "Captain", "Commander", "Champion", "Lord", "Grand Lord",
    "Super Hero", "Demi-God"}; /* by level: Hero to Demi-God */

/* Fills list with unit unit's experience level, a hero's items, abilities and enchantments for the
   unit view and the offers to hire a hero or mercenaries, and stores how many in *count.
   Its stats, movement and abilities come from battle_unit, which the caller loads with unit.
   Changed in CP 1.60 (IW001): To Hit is no longer listed as an ability.
   Changed in CP 1.60 (W049FIX): Scouting shows one less than the unit's scouting range, the bonus
   over a plain unit's.
   Changed in CP 1.60 (W050FIX): Summon Demons shows the uses the unit has left instead of its
   type's full count.
   Changed in CP 1.60 (W051FIX): the Caster ability and the immunities listed are the unit's current
   ones, with its enchantments and items, instead of its type's.
   Changed in CP 1.60 (W052FEAT): Life Steal and Death Touch show their save modifier beside their
   name.
   Changed in CP 1.60 (W284FEAT): a hero's unit view also lists the spells the hero knows.
   Changed in CP 1.60 (W412FEAT): Holy Bonus and Resistance to All show their bonus (1 or 2) beside
   their name.
   Changed in CP 1.60 (W460FEAT): attack abilities that the unit's weapons give, such as Armor
   Piercing or Destruction from a hero's item, are listed too, without a save modifier.
   Changed in CP 1.60 (W579FIX): the Death and Stoning Gazes listed with Chaos Spawn's Doom Gaze
   show their modifier as -4 instead of 4. */
void far List_Unit_Abilities(int unit, struct Ability_List *list, int *count)
{
    int value;
    int i;
    int owner;
    int hero;
    int item;
    long enchantments;
    long hero_ability;
    int type;
    char mutations;
    int ammo_kind;
    char buf[20];
    char roman[5][5];
    int n;

    strcpy(roman[0], "");
    strcpy(roman[1], "I");
    strcpy(roman[2], "II");
    strcpy(roman[3], "III");
    strcpy(roman[4], "IV");
    type = unit_list[unit].unit_type;
    *count = 0;
    n = 0;
    /* a fantastic unit (from UNIT_MAGIC_SPIRIT) or an undead one has no experience level */
    if (unit_list[unit].level >= 0 && type < UNIT_MAGIC_SPIRIT && (unit_list[unit].mutations & MUTATION_UNDEAD) == 0) {
        if (unit_list[unit].hero_idx != -1)
            strcpy(list->names[n], hero_level_names[unit_list[unit].level]);
        else
            strcpy(list->names[n], unit_level_names[unit_list[unit].level]);
        strcat(list->names[n], " (");
        itoa(unit_list[unit].experience, buf, 10);
        strcat(list->names[n], buf);
        strcat(list->names[n], " ep)");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_FIRST_LEVEL + unit_list[unit].level];
        if (unit_list[unit].hero_idx != -1)
            list->help_entries[n] = HELP_ON_FIRST_HERO_LEVEL + unit_list[unit].level;
        else
            list->help_entries[n] = HELP_ON_FIRST_LEVEL + unit_list[unit].level;
        n++;
    }
    if (unit_list[unit].hero_idx != -1) {
        owner = unit_list[unit].owner;
        hero = unit_list[unit].hero_idx;
        for (i = 0; i < NUM_HERO_ITEMS; i++) {
            item = wizard_records[owner].heroes[hero].items[i];
            if (item > -1) {
                Far_String_Copy(list->names[n], 0, item_list[item].name);
                list->enchantments[n] = LISTED_ITEM_SLOT;
                list->pictures[n] = item_pictures[item_list[item].picture];
                list->help_entries[n] = item;
            } else {
                strcpy(list->names[n], "");
                list->enchantments[n] = LISTED_ITEM_SLOT;
                list->pictures[n] = unit_view_item_slot_pictures[wizard_records[owner].heroes[hero].item_slots[i] - 1];
                list->help_entries[n] = -(wizard_records[owner].heroes[hero].item_slots[i] +
                    (HELP_ON_FIRST_EMPTY_ITEM_SLOT - 1));
            }
            n++;
        }
        for (i = 0; i < NUM_ITEM_ENCHANTMENTS; i++) {
            if (battle_unit->item_enchantments & item_enchantment_table[i].flag) {
                strcpy(list->names[n], item_enchantment_table[i].name);
                list->enchantments[n] = LISTED_ABILITY;
                list->pictures[n] = item_power_pictures[item_enchantment_table[i].picture];
                list->help_entries[n] = item_enchantment_table[i].help_entry;
                n++;
            }
        }
        for (i = 0; i < NUM_HERO_ABILITIES; i++) {
            hero_ability = hero_stats[owner][type].abilities & hero_abilities[i].flag;
            if (hero_ability) {
                switch (hero_ability) {
                case HERO_LEADERSHIP:
                    strcpy(list->names[n], "Leadership");
                    value = (unit_list[unit].level + 1) / 3;
                    break;
                case HERO_SUPER_LEADERSHIP:
                    strcpy(list->names[n], "Leadership");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) / 2;
                    break;
                case HERO_LEGENDARY:
                    strcpy(list->names[n], "Legendary");
                    value = (unit_list[unit].level + 1) * 3;
                    break;
                case HERO_SUPER_LEGENDARY:
                    strcpy(list->names[n], "Legendary");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 9 / 2;
                    break;
                case HERO_BLADEMASTER:
                    strcpy(list->names[n], "Blademaster");
                    value = (unit_list[unit].level + 1) / 2;
                    break;
                case HERO_SUPER_BLADEMASTER:
                    strcpy(list->names[n], "Blademaster");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 4;
                    break;
                case HERO_ARMSMASTER:
                    strcpy(list->names[n], "Armsmaster");
                    value = (unit_list[unit].level + 1) * 2;
                    break;
                case HERO_SUPER_ARMSMASTER:
                    strcpy(list->names[n], "Armsmaster");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3;
                    break;
                case HERO_CONSTITUTION:
                    strcpy(list->names[n], "Constitution");
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_CONSTITUTION:
                    strcpy(list->names[n], "Constitution");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_MIGHT:
                    strcpy(list->names[n], "Might");
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_MIGHT:
                    strcpy(list->names[n], "Might");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_ARCANE_POWER:
                    strcpy(list->names[n], "Arcane Power");
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_ARCANE_POWER:
                    strcpy(list->names[n], "Arcane Power");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_SAGE:
                    strcpy(list->names[n], "Sage");
                    strcat(list->names[n], " ");
                    value = (unit_list[unit].level + 1) * 3;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], " rp");
                    value = -1;
                    break;
                case HERO_SUPER_SAGE:
                    strcpy(list->names[n], "Sage");
                    strcat(list->names[n], "}");
                    strcat(list->names[n], " ");
                    value = (unit_list[unit].level + 1) * 9 / 2;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], " rp");
                    value = -1;
                    break;
                case HERO_PRAYERMASTER:
                    strcpy(list->names[n], "Prayermaster");
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_PRAYERMASTER:
                    strcpy(list->names[n], "Prayermaster");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_AGILITY:
                    strcpy(list->names[n], "Agility");
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_AGILITY:
                    strcpy(list->names[n], "Agility");
                    strcat(list->names[n], "}");
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_LUCKY:
                    strcpy(list->names[n], "Lucky");
                    value = -1;
                    break;
                case HERO_CHARMED:
                    strcpy(list->names[n], "Charmed");
                    value = -1;
                    break;
                case HERO_NOBLE:
                    strcpy(list->names[n], "Noble");
                    value = -1;
                    break;
                }
                if (unit_list[unit].level >= 0 && value > 0) {
                    itoa(value, buf, 10);
                    strcat(list->names[n], " +");
                    strcat(list->names[n], buf);
                }
                list->enchantments[n] = LISTED_ABILITY;
                list->pictures[n] = ability_icon_pictures[hero_abilities[i].picture];
                list->help_entries[n] = hero_abilities[i].help_entry;
                n++;
            }
        }
        if (hero_stats[owner][type].caster > 0) {
            strcpy(list->names[n], "Caster");
            if (unit_list[unit].level >= 0) {
                strcat(list->names[n], " ");
                if (battle_unit->caster > battle_unit->mana) {
                    value = battle_unit->mana;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], " (");
                    value = battle_unit->caster;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], ")");
                } else {
                    value = battle_unit->caster;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                }
                strcat(list->names[n], " mp");
            }
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ICON_CASTER];
            list->help_entries[n] = HELP_ON_CASTER;
            n++;
        }
    }
    /* ammo by ranged attack type: 10s rock, 20 arrow, other 20s bullet, 30s spell; a caster shows mana instead */
    ammo_kind = battle_unit->ranged_attack_type / 10;
    if (ammo_kind == RANGED_KIND_ROCKS || ammo_kind == RANGED_KIND_MISSILES || ammo_kind == RANGED_KIND_MAGIC) {
        /* BUG: whether a unit with a magical ranged attack lists its Spell ammo hangs on whatever
           lies in memory, not on whether its type has Caster. The test reads
           battle_units[type].immunities, the combat units' scratch memory at the unit type's
           index, instead of unit_types[type].immunities. Fixed in CP 1.60 (W749FIX). */
        if ((ammo_kind == RANGED_KIND_MAGIC && (battle_units[type].immunities & (ABILITY_CASTER_20 |
            ABILITY_CASTER_40))) ||
            (unit_list[unit].hero_idx != -1 && hero_stats[unit_list[unit].owner][type].caster > 0)) {
        } else {
            if (ammo_kind == RANGED_KIND_ROCKS)
                strcpy(list->names[n], "Rock");
            if (ammo_kind == RANGED_KIND_MISSILES) {
                if (battle_unit->ranged_attack_type == RANGED_BOW)
                    strcpy(list->names[n], "Arrow");
                else
                    strcpy(list->names[n], "Bullet");
            }
            if (ammo_kind == RANGED_KIND_MAGIC)
                strcpy(list->names[n], "Spell");
            value = battle_unit->ammo;
            itoa(value, buf, 10);
            if (value > 1)
                strcat(list->names[n], "s");
            strcat(list->names[n], " x");
            strcat(list->names[n], buf);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ICON_AMMO];
            list->help_entries[n] = HELP_ON_QUIVER;
            n++;
        }
    }
    /* then the abilities and spells every unit can have */
    if (battle_unit->to_hit != 0) {
        value = battle_unit->to_hit;
        itoa(value, buf, 10);
        if (value > 0) {
            strcpy(list->names[n], "+");
            list->pictures[n] = ability_icon_pictures[ICON_TO_HIT_BONUS];
            list->help_entries[n] = HELP_ON_TO_HIT_BONUS;
        } else {
            strcpy(list->names[n], "");
            list->pictures[n] = ability_icon_pictures[ICON_TO_HIT_PENALTY];
            list->help_entries[n] = HELP_ON_TO_HIT_PENALTY;
        }
        strcat(list->names[n], buf);
        strcat(list->names[n], " To Hit");
        list->enchantments[n] = LISTED_ABILITY;
        n++;
    }
    if (battle_unit->construction > 0) {
        strcpy(list->names[n], "Construction");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_CONSTRUCTION];
        list->help_entries[n] = HELP_ON_CONSTRUCTION;
        n++;
    }
    if (battle_unit->scouting > 1) {
        strcpy(list->names[n], "Scouting");
        value = battle_unit->scouting;
        strcpy(buf, roman[value]);
        strcat(list->names[n], " ");
        strcat(list->names[n], buf);
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_SCOUTING];
        list->help_entries[n] = HELP_ON_SCOUTING;
        n++;
    }
    if (battle_unit->movement_flags & ABILITY_MERGING) {
        strcpy(list->names[n], "Merging");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = item_power_pictures[ITEM_POWER_ICON_MERGING];
        list->help_entries[n] = HELP_ON_MERGING;
        n++;
    }
    if (battle_unit->movement_flags & ABILITY_TELEPORTING) {
        strcpy(list->names[n], "Teleporting");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_TELEPORTING];
        list->help_entries[n] = HELP_ON_TELEPORTING;
        n++;
    }
    if ((battle_unit->movement_flags & ABILITY_FORESTER) && (battle_unit->movement_flags & ABILITY_MOUNTAINEER)) {
        strcpy(list->names[n], "Pathfinding");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_PATHFINDING];
        list->help_entries[n] = HELP_ON_PATHFINDING;
        n++;
    } else {
        if (battle_unit->movement_flags & ABILITY_MOUNTAINEER) {
            strcpy(list->names[n], "Mountaineer");
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ICON_MOUNTAINEER];
            list->help_entries[n] = HELP_ON_MOUNTAINEER;
            n++;
        }
        if (battle_unit->movement_flags & ABILITY_FORESTER) {
            strcpy(list->names[n], "Forester");
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ICON_FORESTER];
            list->help_entries[n] = HELP_ON_FORESTER;
            n++;
        }
    }
    for (i = 0; i < NUM_LISTED_ABILITIES && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (battle_unit->abilities & ability_table[i].flag) {
            strcpy(list->names[n], ability_table[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ability_table[i].picture];
            list->help_entries[n] = ability_table[i].help_entry;
            n++;
        }
    }
    if (unit_types[type].immunities & ABILITY_SUMMON_DEMONS) {
        strcpy(list->names[n], "Summon Demons");
        value = 0;  /* its uses: the higher bit counts two, the lower one */
        if (unit_types[type].immunities & (ABILITY_SUMMON_DEMONS ^ ABILITY_SUMMON_DEMONS_USE))
            value = 2;
        if (unit_types[type].immunities & ABILITY_SUMMON_DEMONS_USE)
            value++;
        itoa(value, buf, 10);
        strcat(list->names[n], " ");
        strcat(list->names[n], buf);
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_SUMMON_DEMONS];
        list->help_entries[n] = HELP_ON_SUMMON_DEMONS;
        n++;
    }
    if (unit_types[type].immunities & (ABILITY_CASTER_20 | ABILITY_CASTER_40)) {
        strcpy(list->names[n], "Caster");
        strcat(list->names[n], " ");
        if (battle_unit->caster > battle_unit->mana) {
            value = battle_unit->mana;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
            strcat(list->names[n], " (");
            value = battle_unit->caster;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
            strcat(list->names[n], ")");
        } else {
            value = battle_unit->caster;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
        }
        strcat(list->names[n], " mp");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_CASTER];
        list->help_entries[n] = HELP_ON_CASTER;
        n++;
    }
    for (i = 0; i < NUM_LISTED_IMMUNITIES && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (unit_types[type].immunities & immunity_table[i].flag) {
            strcpy(list->names[n], immunity_table[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[immunity_table[i].picture];
            list->help_entries[n] = immunity_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < NUM_SPELL_ABILITIES && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (spell_ability_table[i].flag & battle_unit->spell_abilities) {
            strcpy(list->names[n], spell_ability_table[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[spell_ability_table[i].picture];
            list->help_entries[n] = spell_ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < NUM_ATTACK_FLAGS && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (battle_unit->attack_flags & attack_flag_table[i].flag) {
            strcpy(list->names[n], attack_flag_table[i].name);
            if (attack_flag_table[i].flag == ABILITY_POISON) {
                value = battle_unit->poison_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
            }
            if (attack_flag_table[i].flag == ABILITY_STONING_TOUCH) {
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
            }
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[attack_flag_table[i].picture];
            list->help_entries[n] = attack_flag_table[i].help_entry;
            n++;
        }
    }
    /* a Thrown, Breath or Gaze attack with its strength; a gaze that the target resists (Stoning, Death)
       with ability_strength instead; Doom Gaze (Chaos Spawn) also lists the Death and Stoning Gazes on
       either side of it in the table */
    for (i = 0; i < NUM_RANGED_ATTACK_ABILITIES && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (battle_unit->ranged_attack_type == ranged_attack_abilities[i].ranged_attack_type) {
            strcpy(list->names[n], ranged_attack_abilities[i].name);
            value = battle_unit->range;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_STONING_GAZE ||
                ranged_attack_abilities[i].ranged_attack_type == RANGED_DEATH_GAZE) {
                value = battle_unit->ability_strength;
            }
            itoa(value, buf, 10);
            strcat(list->names[n], " ");
            strcat(list->names[n], buf);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i].picture];
            list->help_entries[n] = ranged_attack_abilities[i].help_entry;
            n++;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_DOOM_GAZE) {
                strcpy(list->names[n], ranged_attack_abilities[i + 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
                list->enchantments[n] = LISTED_ABILITY;
                list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i + 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i + 1].help_entry;
                n++;
                strcpy(list->names[n], ranged_attack_abilities[i - 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
                list->enchantments[n] = LISTED_ABILITY;
                list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i - 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i - 1].help_entry;
                n++;
            }
        }
    }
    for (i = 0; i < NUM_LISTED_COMBAT_SPELLS && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (battle_unit->combat_spells & combat_spell_table[i].flag) {
            strcpy(list->names[n], combat_spell_table[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[combat_spell_table[i].picture];
            list->help_entries[n] = combat_spell_table[i].help_entry;
            n++;
        }
    }
    mutations = unit_list[unit].mutations;
    for (i = 0; i < NUM_CHAOS_CHANNEL_ABILITIES && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (chaos_channel_abilities[i].flag & mutations) {
            strcpy(list->names[n], chaos_channel_abilities[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[chaos_channel_abilities[i].picture];
            list->help_entries[n] = chaos_channel_abilities[i].help_entry;
            n++;
        }
    }
    mutations = unit_list[unit].mutations;
    if (mutations & MUTATION_UNDEAD) {
        strcpy(list->names[n], "Undead");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_UNDEAD];
        list->help_entries[n] = HELP_ON_UNDEAD;
        n++;
    }
    mutations = unit_list[unit].mutations;
    if (mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) {
        strcpy(list->names[n], "Stasis");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_STASIS];
        list->help_entries[n] = HELP_ON_STASIS;
        n++;
    }
    enchantments = unit_list[unit].enchantments;
    for (i = 0; i < NUM_UNIT_ENCHANTMENTS && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (enchantments & unit_enchantment_table[i].flag) {
            strcpy(list->names[n], unit_enchantment_table[i].name);
            list->enchantments[n] = unit_enchantment_table[i].flag;
            list->pictures[n] = ability_icon_pictures[unit_enchantment_table[i].picture];
            list->help_entries[n] = unit_enchantment_table[i].help_entry;
            n++;
        }
    }
    *count = n;
}

/* Changed in CP 1.60 (IW008): the Endurance power's description no longer says ', as swiftness
   spell'. */
struct Item_Power item_powers[32] = {
    {"Vampiric", ", life draining", POWER_VAMPIRIC},
    {"Lightning", ", armor piercing", POWER_LIGHTNING},
    {"Cloak of Fear", ", as cloak of fear spell", POWER_CLOAK_OF_FEAR},
    {"Destruction", ", resist or be disintegrated", POWER_DESTRUCTION},
    {"Wraithform", ", as wraithform spell", POWER_WRAITH_FORM},
    {"Regeneration", ", as regeneration spell", POWER_REGENERATION},
    {"Pathfinding", ", as pathfinding spell", POWER_PATH_FINDING},
    {"Water Walking", ", as water walking spell", POWER_WATER_WALKING},
    {"Resist Elements", ", as resist elements spell", POWER_RESIST_ELEMENTS},
    {"Elemental Armor", ", as elemental armor spell", POWER_ELEMENTAL_ARMOR},
    {"Doom", ", ignores armor", POWER_CHAOS},
    {"Endurance", ", as swiftness spell", POWER_ENDURANCE},
    {"Haste", ", doubles attacks", POWER_HASTE},
    {"Invisibility", ", as the invisibility spell", POWER_INVISIBILITY},
    {"Death", ", save at -3 or die", POWER_DEATH},
    {"Flight", ", as flight spell", POWER_FLIGHT},
    {"Resist Magic", ", as resist magic spell", POWER_RESIST_MAGIC},
    {"Magic Immunity", ", as magic immunity spell", POWER_MAGIC_IMMUNITY},
    {"Power Drain", ", target loses 2-20 mana", POWER_POWER_DRAIN},
    {"Holy Avenger", ", as bless & dispel evil spell", POWER_HOLY_AVENGER},
    {"True Sight", ", as true sight spell", POWER_TRUE_SIGHT},
    {"Phantasmal", ", ignores armor & illusion attacks", POWER_PHANTASMAL},
    {"Flaming", ", +3 attack strength", POWER_FLAMING},
    {"Bless", ", as bless spell", POWER_BLESS},
    {"Lion Heart", ", as lion heart spell", POWER_LIONHEART},
    {"Stoning", ", resist at -1 or be stoned", POWER_STONING},
    {"Planar Travel", ", as planar travel spell", POWER_PLANAR_TRAVEL},
    {"Merging", ", as merging spell", POWER_MERGING},
    {"Righteousness", ", as righteousness spell", POWER_RIGHTEOUSNESS},
    {"Invulnerability", ", as invulnerability spell", POWER_INVULNERABILITY},
    {"Guardian Wind", ", as guardian wind spell", POWER_GUARDIAN_WIND},
    {"Giant Strength", ", as giant strength spell", POWER_GIANT_STRENGTH}
};

/* Fills list with unit type type's abilities for the build screen, and stores how many in *count.
   Poison, ability strengths and ranged abilities come from battle_unit, which the caller loads with type. */
void far List_Unit_Type_Abilities(int type, struct Ability_List *list, int *count)
{
    int i;
    char buf[10];
    int value;
    char roman[5][5];
    int n;

    strcpy(roman[0], "");
    strcpy(roman[1], "I");
    strcpy(roman[2], "II");
    strcpy(roman[3], "III");
    strcpy(roman[4], "IV");
    *count = 0;
    n = 0;
    if (unit_types[type].construction > 0) {
        strcpy(list->names[n], "Construction");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_CONSTRUCTION];
        list->help_entries[n] = HELP_ON_CONSTRUCTION;
        n++;
    }
    if (unit_types[type].scouting > 1) {
        strcpy(list->names[n], "Scouting");
        value = unit_types[type].scouting;
        strcpy(buf, roman[value]);
        strcat(list->names[n], " ");
        strcat(list->names[n], buf);
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_SCOUTING];
        list->help_entries[n] = HELP_ON_SCOUTING;
        n++;
    }
    if (unit_types[type].movement_flags & ABILITY_TELEPORTING) {
        strcpy(list->names[n], "Teleporting");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_TELEPORTING];
        list->help_entries[n] = HELP_ON_TELEPORTING;
        n++;
    }
    if (unit_types[type].movement_flags & ABILITY_FORESTER) {
        strcpy(list->names[n], "Forester");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_FORESTER];
        list->help_entries[n] = HELP_ON_FORESTER;
        n++;
    }
    if (unit_types[type].movement_flags & ABILITY_MOUNTAINEER) {
        strcpy(list->names[n], "Mountaineer");
        list->enchantments[n] = LISTED_ABILITY;
        list->pictures[n] = ability_icon_pictures[ICON_MOUNTAINEER];
        list->help_entries[n] = HELP_ON_MOUNTAINEER;
        n++;
    }
    for (i = 0; i < NUM_LISTED_ABILITIES; i++) {
        if (unit_types[type].abilities & ability_table[i].flag) {
            strcpy(list->names[n], ability_table[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ability_table[i].picture];
            list->help_entries[n] = ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < NUM_LISTED_IMMUNITIES; i++) {
        if (unit_types[type].immunities & immunity_table[i].flag) {
            strcpy(list->names[n], immunity_table[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[immunity_table[i].picture];
            list->help_entries[n] = immunity_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < NUM_SPELL_ABILITIES; i++) {
        if (spell_ability_table[i].flag & unit_types[type].spell_abilities) {
            strcpy(list->names[n], spell_ability_table[i].name);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[spell_ability_table[i].picture];
            list->help_entries[n] = spell_ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < NUM_ATTACK_FLAGS; i++) {
        if (unit_types[type].attack_flags & attack_flag_table[i].flag) {
            strcpy(list->names[n], attack_flag_table[i].name);
            if (attack_flag_table[i].flag == ABILITY_POISON) {
                value = battle_unit->poison_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
            }
            if (attack_flag_table[i].flag == ABILITY_STONING_TOUCH) {
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
            }
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[attack_flag_table[i].picture];
            list->help_entries[n] = attack_flag_table[i].help_entry;
            n++;
        }
    }
    /* Thrown, Breath and Gaze attacks, as List_Unit_Abilities lists them */
    for (i = 0; i < NUM_RANGED_ATTACK_ABILITIES && n < MAX_LISTED_ABILITIES - 1; i++) {
        if (battle_unit->ranged_attack_type == ranged_attack_abilities[i].ranged_attack_type) {
            strcpy(list->names[n], ranged_attack_abilities[i].name);
            value = battle_unit->range;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_STONING_GAZE ||
                ranged_attack_abilities[i].ranged_attack_type == RANGED_DEATH_GAZE) {
                value = battle_unit->ability_strength;
            }
            itoa(value, buf, 10);
            strcat(list->names[n], " ");
            strcat(list->names[n], buf);
            list->enchantments[n] = LISTED_ABILITY;
            list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i].picture];
            list->help_entries[n] = ranged_attack_abilities[i].help_entry;
            n++;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_DOOM_GAZE) {
                strcpy(list->names[n], ranged_attack_abilities[i + 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
                list->enchantments[n] = LISTED_ABILITY;
                list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i + 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i + 1].help_entry;
                n++;
                strcpy(list->names[n], ranged_attack_abilities[i - 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], " ");
                strcat(list->names[n], buf);
                list->enchantments[n] = LISTED_ABILITY;
                list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i - 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i - 1].help_entry;
                n++;
            }
        }
    }
    *count = n;
}

/* Fills names with item item's bonuses, spell charges and item powers for its popup, at most five,
   each power's description (", life draining") in descriptions, and stores how many in *count. */
void far List_Item_Popup_Powers(int item, char (*names)[20], char (*descriptions)[40], int *count)
{
    int i;
    char buf[30];
    register int num_powers;

    *count = 0;
    num_powers = 0;
    for (i = 0; i < 5; i++)
        strcpy(descriptions[i], "");
    if (item_list[item].attack > 0) {
        strcpy(names[num_powers], "+");
        itoa(item_list[item].attack, buf, 10);
        strcat(names[num_powers], buf);
        strcat(names[num_powers], " Attack");
        num_powers++;
    }
    if (item_list[item].to_hit > 0 && num_powers < MAX_POPUP_POWERS) {
        strcpy(names[num_powers], "+");
        itoa(item_list[item].to_hit, buf, 10);
        strcat(names[num_powers], buf);
        strcat(names[num_powers], " To Hit");
        num_powers++;
    }
    if (item_list[item].defense > 0 && num_powers < MAX_POPUP_POWERS) {
        strcpy(names[num_powers], "+");
        itoa(item_list[item].defense, buf, 10);
        strcat(names[num_powers], buf);
        strcat(names[num_powers], " Defense");
        num_powers++;
    }
    if (item_list[item].movement > 0 && num_powers < MAX_POPUP_POWERS) {
        strcpy(names[num_powers], "+");
        itoa(item_list[item].movement / 2, buf, 10);
        strcat(names[num_powers], buf);
        strcat(names[num_powers], " Movement");
        num_powers++;
    }
    if (item_list[item].resistance > 0 && num_powers < MAX_POPUP_POWERS) {
        strcpy(names[num_powers], "+");
        itoa(item_list[item].resistance, buf, 10);
        strcat(names[num_powers], buf);
        strcat(names[num_powers], " Resistance");
        num_powers++;
    }
    if (item_list[item].spell_skill > 0 && num_powers < MAX_POPUP_POWERS) {
        strcpy(names[num_powers], "+");
        itoa(item_list[item].spell_skill, buf, 10);
        strcat(names[num_powers], buf);
        strcat(names[num_powers], " Spell Skill");
        num_powers++;
    }
    if (item_list[item].spell_save > 0 && num_powers < MAX_POPUP_POWERS) {
        strcpy(names[num_powers], "-");
        itoa(item_list[item].spell_save, buf, 10);
        strcat(names[num_powers], buf);
        strcat(names[num_powers], " Spell Save");
        num_powers++;
    }
    if (item_list[item].spell > SPELL_NONE && num_powers < MAX_POPUP_POWERS) {
        /* BUG: the popup of an item with charges of Creature Binding, Mass Invisibility, Dispel Magic
           True, Phantom Warriors or Wall of Darkness and another power after them runs the two lines
           together, as "Creature Binding x 4Flaming". A spell's name of 16 letters or more with its
           charges overruns the 20 characters of its entry in names, and the next power's name is
           written over the end. */
        Far_String_Copy(buf, 0, spell_data[item_list[item].spell].name);
        strcpy(names[num_powers], buf);
        strcat(names[num_powers], " x");
        itoa(item_list[item].charges, buf, 10);
        strcat(names[num_powers], " ");
        strcat(names[num_powers], buf);
        num_powers++;
    }
    for (i = 0; i < 32 && num_powers < MAX_POPUP_POWERS; i++) {
        if (item_list[item].powers & item_powers[i].power_bit) {
            strcpy(names[num_powers], item_powers[i].name);
            strcpy(descriptions[num_powers], item_powers[i].description);
            num_powers++;
        }
    }
    if (num_powers > 5)
        num_powers = 5;
    *count = num_powers;
}
