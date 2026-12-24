#include "GLOBALS.H"
struct Hero_Ability hero_abilities[23] = {{1, 43, 0, 515}, {2, 43, 0, 515}, {8, 45, 0, 516}, {16, 45, 0, 516}, {64, 47, 0, 517}, {128, 47, 0, 517}, {0x200, 46, 0, 518}, {0x400, 46, 0, 518}, {0x1000, 50, 0, 519}, {0x2000, 50, 0, 519}, {0x8000, 52, 0, 520}, {0x10000, 52, 0, 520}, {0x40000, 54, 0, 521}, {0x80000, 54, 0, 521}, {0x200000, 61, 0, 522}, {0x400000, 61, 0, 522}, {0x1000000, 57, 0, 523}, {0x2000000, 57, 0, 523}, {-0x80000000, 143, 0, 627}, {0x4000000, 143, 0, 627}, {0x8000000, 58, 0, 524}, {0x10000000, 59, 0, 525}, {0x20000000, 60, 0, 526}};
struct Unit_Ability ability_table[15] = {{large_shield_name, 2, 14, 0, 396}, {empty_string + 1, 4, 4, 0, 397}, {empty_string + 13, 8, 15, 0, 398}, {empty_string + 26, 16, 16, 0, 399}, {empty_string + 33, 32, 17, 0, 400}, {empty_string + 48, 64, 18, 0, 401}, {empty_string + 61, 128, 19, 0, 402}, {undead_name + 7, 0x100, 129, 0, 403}, {undead_name + 18, 0x200, 21, 0, 404}, {undead_name + 34, 0x400, 40, 0, 405}, {undead_name + 49, 0x800, 22, 0, 406}, {undead_name + 63, 0x1000, 23, 0, 407}, {undead_name + 76, 0x2000, 24, 0, 408}, {undead_name + 89, 0x4000, 25, 0, 409}, {undead_name + 96, -0x8000, 48, 0, 410}};
struct Unit_Ability immunity_table[10] = {{lucky_name, 0x400, 127, 0, 411}, {lucky_name + 6, 128, 5, 0, 412}, {lucky_name + 22, 1, 6, 0, 413}, {lucky_name + 36, 2, 7, 0, 414}, {lucky_name + 53, 0x100, 8, 0, 415}, {lucky_name + 69, 4, 9, 0, 416}, {lucky_name + 87, 8, 10, 0, 417}, {lucky_name + 106, 16, 11, 0, 418}, {lucky_name + 120, 32, 12, 0, 419}, {lucky_name + 135, 64, 49, 0, 420}};
struct Unit_Ability spell_ability_table[8] = {{lucky_name + 150, 1, 38, 0, 421}, {spell_ammo_name + 6, 2, 39, 0, 422}, {spell_ammo_name + 22, 4, 41, 0, 423}, {spell_ammo_name + 37, 8, 32, 0, 424}, {spell_ammo_name + 48, 32, 132, 0, 425}, {spell_ammo_name + 65, 16, 131, 0, 426}, {spell_ammo_name + 75, 64, 33, 0, 427}, {spell_ammo_name + 93, 128, 34, 0, 428}};
struct Unit_Ability attack_flag_table[11] = {{plural_suffix + 2, 1, 28, 0, 429}, {undead_name + 103, 2, 29, 0, 430}, {plural_suffix + 17, 4, 30, 0, 431}, {plural_suffix + 24, 8, 31, 0, 432}, {plural_suffix + 35, 16, 140, 0, 433}, {plural_suffix + 52, 32, 116, 0, 434}, {plural_suffix + 64, 64, 35, 0, 435}, {plural_suffix + 73, 128, 27, 0, 436}, {plural_suffix + 87, 0x200, 141, 0, 437}, {plural_suffix + 99, 0x400, 142, 0, 438}, {plural_suffix + 111, 0x800, 133, 0, 439}};
struct Chaos_Channel_Ability chaos_channel_abilities[3] = {{plural_suffix + 123, 4, 62, 440}, {plural_suffix + 123, 8, 63, 441}, {plural_suffix + 123, 16, 64, 442}};
struct Ranged_Attack_Ability ranged_attack_abilities[6] = {{plural_suffix + 137, 100, 130, 443}, {plural_suffix + 144, 101, 138, 444}, {plural_suffix + 156, 102, 137, 445}, {plural_suffix + 166, 103, 26, 446}, {plural_suffix + 179, 104, 134, 447}, {plural_suffix + 189, 105, 135, 448}};
struct Unit_Spell unit_enchantment_table[32] = {{spell_ammo_name + 37, 1, 117, 0, 449}, {plural_suffix + 200, 2, 118, 0, 450}, {plural_suffix + 214, 4, 128, 0, 451}, {plural_suffix + 222, 8, 97, 0, 452}, {plural_suffix + 236, 16, 67, 0, 453}, {plural_suffix + 251, 32, 68, 0, 454}, {plural_suffix + 263, 64, 69, 0, 455}, {plural_suffix + 274, 128, 70, 0, 456}, {plural_suffix + 287, 0x100, 71, 0, 457}, {plural_suffix + 301, 0x400, 73, 0, 458}, {plural_suffix + 317, 0x200, 72, 0, 459}, {plural_suffix + 333, 0x800, 74, 0, 460}, {plural_suffix + 344, 0x1000, 75, 0, 461}, {plural_suffix + 354, 0x2000, 76, 0, 462}, {plural_suffix + 364, 0x4000, 119, 0, 463}, {empty_string + 48, 0x8000, 78, 0, 464}, {undead_name + 63, 0x10000, 79, 0, 465}, {plural_suffix + 375, 0x20000, 80, 0, 466}, {plural_suffix + 382, 0x40000, 81, 0, 467}, {lucky_name + 120, 0x80000, 82, 0, 468}, {plural_suffix + 395, 0x100000, 83, 0, 469}, {plural_suffix + 407, 0x200000, 84, 0, 470}, {plural_suffix + 423, 0x400000, 85, 0, 471}, {plural_suffix + 434, 0x800000, 86, 0, 472}, {plural_suffix + 446, 0x1000000, 87, 0, 473}, {plural_suffix + 454, 0x2000000, 88, 0, 474}, {plural_suffix + 460, 0x4000000, 89, 0, 475}, {plural_suffix + 471, 0x8000000, 65, 0, 476}, {plural_suffix + 486, 0x10000000, 91, 0, 477}, {plural_suffix + 500, 0x20000000, 92, 0, 478}, {plural_suffix + 511, 0x40000000, 93, 0, 479}, {plural_suffix + 525, -0x80000000, 94, 0, 480}};
struct Unit_Spell combat_spell_table[15] = {{plural_suffix + 541, 1, 101, 0, 481}, {plural_suffix + 549, 2, 111, 0, 482}, {plural_suffix + 559, 4, 112, 0, 483}, {plural_suffix + 569, 8, 113, 0, 484}, {plural_suffix + 580, 16, 95, 0, 485}, {plural_suffix + 588, 32, 96, 0, 486}, {plural_suffix + 597, 64, 114, 0, 487}, {plural_suffix + 609, 128, 122, 0, 488}, {plural_suffix + 609, 0x100, 123, 0, 489}, {plural_suffix + 609, 0x200, 124, 0, 490}, {plural_suffix + 623, 0x400, 121, 0, 491}, {plural_suffix + 634, 0x800, 77, 0, 492}, {plural_suffix + 640, 0x1000, 99, 0, 493}, {plural_suffix + 644, 0x2000, 100, 0, 494}, {plural_suffix + 661, 0x4000, 98, 0, 495}};
struct Unit_Spell item_enchantment_table[21] = {{lucky_name + 120, 0x80000, 0, 0, 556}, {plural_suffix + 263, 64, 1, 0, 557}, {plural_suffix + 634, 0x4000, 2, 0, 558}, {plural_suffix + 423, 0x400000, 3, 0, 559}, {plural_suffix + 274, 128, 4, 0, 560}, {plural_suffix + 287, 0x100, 5, 0, 561}, {plural_suffix + 454, 0x2000000, 6, 0, 562}, {plural_suffix + 460, 0x4000000, 7, 0, 563}, {empty_string + 48, 0x8000, 8, 0, 564}, {plural_suffix + 486, 0x10000000, 9, 0, 565}, {plural_suffix + 354, 0x2000, 10, 0, 566}, {plural_suffix + 511, 0x40000000, 11, 0, 567}, {plural_suffix + 525, -0x80000000, 12, 0, 568}, {plural_suffix + 317, 0x200, 13, 0, 569}, {plural_suffix + 301, 0x400, 14, 0, 570}, {plural_suffix + 222, 8, 15, 0, 571}, {plural_suffix + 375, 0x20000, 16, 0, 572}, {plural_suffix + 382, 0x40000, 17, 0, 573}, {plural_suffix + 200, 2, 21, 0, 574}, {plural_suffix + 471, 0x8000000, 20, 0, 575}, {merging_name, 0x20000000, 18, 0, 576}};
char *unit_level_names[6] = {merging_name + 8, merging_name + 16, merging_name + 24, merging_name + 32, merging_name + 38, merging_name + 50}; /* by level: Recruit to Ultra Elite, then Champion */
char *hero_level_names[9] = {merging_name + 59, merging_name + 64, merging_name + 73, merging_name + 81, merging_name + 50, merging_name + 91, merging_name + 96, merging_name + 107, merging_name + 118}; /* by level: Hero to Demi-God */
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
    register int n;

    strcpy(roman[0], empty_string);
    strcpy(roman[1], roman_numeral_1);
    strcpy(roman[2], roman_numeral_2);
    strcpy(roman[3], roman_numeral_3);
    strcpy(roman[4], roman_numeral_4);
    type = unit_list[unit].unit_type;
    *count = 0;
    n = 0;
    /* a fantastic unit (from UNIT_MAGIC_SPIRIT) or an undead one has no experience level */
    if (unit_list[unit].level >= 0 && type < UNIT_MAGIC_SPIRIT && (unit_list[unit].mutations & MUTATION_UNDEAD) == 0) {
        if (unit_list[unit].hero_idx != -1)
            strcpy(list->names[n], hero_level_names[unit_list[unit].level]);
        else
            strcpy(list->names[n], unit_level_names[unit_list[unit].level]);
        strcat(list->names[n], open_paren_text);
        itoa(unit_list[unit].experience, buf, 10);
        strcat(list->names[n], buf);
        strcat(list->names[n], experience_suffix);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[102 + unit_list[unit].level];
        if (unit_list[unit].hero_idx != -1)
            list->help_entries[n] = 533 + unit_list[unit].level;
        else
            list->help_entries[n] = 527 + unit_list[unit].level;
        n++;
    }
    if (unit_list[unit].hero_idx != -1) {
        owner = unit_list[unit].owner;
        hero = unit_list[unit].hero_idx;
        for (i = 0; i < 3; i++) {
            item = wizard_records[owner].heroes[hero].items[i];
            if (item > -1) {
                Far_String_Copy(list->names[n], 0, &item_list[item]);
                list->enchantments[n] = -99L;
                list->pictures[n] = item_pictures[item_list[item].picture];
                list->help_entries[n] = item;
            } else {
                strcpy(list->names[n], empty_string);
                list->enchantments[n] = -99L;
                list->pictures[n] = ability_icon_pictures[wizard_records[owner].heroes[hero].item_slots[i] - 78];
                list->help_entries[n] = -(wizard_records[owner].heroes[hero].item_slots[i] + 576);
            }
            n++;
        }
        for (i = 0; i < 21; i++) {
            if (battle_unit->item_enchantments & item_enchantment_table[i].flag) {
                strcpy(list->names[n], item_enchantment_table[i].name);
                list->enchantments[n] = -1L;
                list->pictures[n] = ability_icon_pictures[item_enchantment_table[i].picture - 69];
                list->help_entries[n] = item_enchantment_table[i].help_entry;
                n++;
            }
        }
        for (i = 0; i < 23; i++) {
            hero_ability = hero_stats[owner][type].abilities & hero_abilities[i].flag;
            if (hero_ability) {
                switch (hero_ability) {
                case HERO_LEADERSHIP:
                    strcpy(list->names[n], leadership_name);
                    value = (unit_list[unit].level + 1) / 3;
                    break;
                case HERO_SUPER_LEADERSHIP:
                    strcpy(list->names[n], leadership_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) / 2;
                    break;
                case HERO_LEGENDARY:
                    strcpy(list->names[n], legendary_name);
                    value = (unit_list[unit].level + 1) * 3;
                    break;
                case HERO_SUPER_LEGENDARY:
                    strcpy(list->names[n], legendary_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 9 / 2;
                    break;
                case HERO_BLADEMASTER:
                    strcpy(list->names[n], blademaster_name);
                    value = (unit_list[unit].level + 1) / 2;
                    break;
                case HERO_SUPER_BLADEMASTER:
                    strcpy(list->names[n], blademaster_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 3 / 4;
                    break;
                case HERO_ARMSMASTER:
                    strcpy(list->names[n], armsmaster_name);
                    value = (unit_list[unit].level + 1) * 2;
                    break;
                case HERO_SUPER_ARMSMASTER:
                    strcpy(list->names[n], armsmaster_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 3;
                    break;
                case HERO_CONSTITUTION:
                    strcpy(list->names[n], constitution_name);
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_CONSTITUTION:
                    strcpy(list->names[n], constitution_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_MIGHT:
                    strcpy(list->names[n], might_name);
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_MIGHT:
                    strcpy(list->names[n], might_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_ARCANE_POWER:
                    strcpy(list->names[n], arcane_power_name);
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_ARCANE_POWER:
                    strcpy(list->names[n], arcane_power_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_SAGE:
                    strcpy(list->names[n], sage_name);
                    strcat(list->names[n], space_text);
                    value = (unit_list[unit].level + 1) * 3;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], research_points_suffix);
                    value = -1;
                    break;
                case HERO_SUPER_SAGE:
                    strcpy(list->names[n], sage_name);
                    strcat(list->names[n], super_ability_mark);
                    strcat(list->names[n], space_text);
                    value = (unit_list[unit].level + 1) * 9 / 2;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], research_points_suffix);
                    value = -1;
                    break;
                case HERO_PRAYERMASTER:
                    strcpy(list->names[n], prayermaster_name);
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_PRAYERMASTER:
                    strcpy(list->names[n], prayermaster_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_AGILITY:
                    strcpy(list->names[n], agility_name);
                    value = unit_list[unit].level + 1;
                    break;
                case HERO_SUPER_AGILITY:
                    strcpy(list->names[n], agility_name);
                    strcat(list->names[n], super_ability_mark);
                    value = (unit_list[unit].level + 1) * 3 / 2;
                    break;
                case HERO_LUCKY:
                    strcpy(list->names[n], lucky_name);
                    value = -1;
                    break;
                case HERO_CHARMED:
                    strcpy(list->names[n], charmed_name);
                    value = -1;
                    break;
                case HERO_NOBLE:
                    strcpy(list->names[n], noble_name);
                    value = -1;
                    break;
                }
                if (unit_list[unit].level >= 0 && value > 0) {
                    itoa(value, buf, 10);
                    strcat(list->names[n], space_plus_text);
                    strcat(list->names[n], buf);
                }
                list->enchantments[n] = -1L;
                list->pictures[n] = ability_icon_pictures[hero_abilities[i].picture];
                list->help_entries[n] = hero_abilities[i].help_entry;
                n++;
            }
        }
        if (hero_stats[owner][type].caster > 0) {
            strcpy(list->names[n], caster_name);
            if (unit_list[unit].level >= 0) {
                strcat(list->names[n], space_text);
                if (battle_unit->caster > battle_unit->mana) {
                    value = battle_unit->mana;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], open_paren_text);
                    value = battle_unit->caster;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                    strcat(list->names[n], experience_suffix + 3);
                } else {
                    value = battle_unit->caster;
                    itoa(value, buf, 10);
                    strcat(list->names[n], buf);
                }
                strcat(list->names[n], mana_points_suffix);
            }
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[55];
            list->help_entries[n] = 555;
            n++;
        }
    }
    /* ammo by ranged attack type: 10s rock, 20 arrow, other 20s bullet, 30s spell; a caster shows mana instead */
    ammo_kind = battle_unit->ranged_attack_type / 10;
    if (ammo_kind == 1 || ammo_kind == 2 || ammo_kind == 3) {
        /* BUG: whether a unit with a magical ranged attack lists its Spell ammo hangs on whatever
           lies in memory, not on whether its type has Caster. The test reads
           battle_units[type].immunities, the combat units' scratch memory at the unit type's
           index, instead of unit_types[type].immunities. Fixed in CP 1.60 (W749FIX). */
        if ((ammo_kind == 3 && (battle_units[type].immunities & (ABILITY_CASTER_20 | ABILITY_CASTER_40))) ||
            (unit_list[unit].hero_idx != -1 && hero_stats[unit_list[unit].owner][type].caster > 0)) {
            /* empty: the compiler needs this form for the bytes */
        } else {
            if (ammo_kind == 1)
                strcpy(list->names[n], rock_ammo_name);
            if (ammo_kind == 2) {
                if (battle_unit->ranged_attack_type == 20)
                    strcpy(list->names[n], arrow_ammo_name);
                else
                    strcpy(list->names[n], bullet_ammo_name);
            }
            if (ammo_kind == 3)
                strcpy(list->names[n], spell_ammo_name);
            value = battle_unit->ammo;
            itoa(value, buf, 10);
            if (value > 1)
                strcat(list->names[n], plural_suffix);
            strcat(list->names[n], times_text);
            strcat(list->names[n], buf);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[136];
            list->help_entries[n] = 542;
            n++;
        }
    }
    if (battle_unit->to_hit != 0) {
        value = battle_unit->to_hit;
        itoa(value, buf, 10);
        if (value > 0) {
            strcpy(list->names[n], space_plus_text + 1);
            list->pictures[n] = ability_icon_pictures[125];
            list->help_entries[n] = 543;
        } else {
            strcpy(list->names[n], empty_string);
            list->pictures[n] = ability_icon_pictures[126];
            list->help_entries[n] = 544;
        }
        strcat(list->names[n], buf);
        strcat(list->names[n], to_hit_suffix);
        list->enchantments[n] = -1L;
        n++;
    }
    if (battle_unit->construction > 0) {
        strcpy(list->names[n], construction_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[0x24];
        list->help_entries[n] = 545;
        n++;
    }
    if (battle_unit->scouting > 1) {
        strcpy(list->names[n], scouting_name);
        value = battle_unit->scouting;
        strcpy(buf, roman[value]);
        strcat(list->names[n], space_text);
        strcat(list->names[n], buf);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[0x25];
        list->help_entries[n] = 546;
        n++;
    }
    if (battle_unit->movement_flags & ABILITY_MERGING) {
        strcpy(list->names[n], merging_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = merging_picture;
        list->help_entries[n] = 547;
        n++;
    }
    if (battle_unit->movement_flags & ABILITY_TELEPORTING) {
        strcpy(list->names[n], teleporting_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[0];
        list->help_entries[n] = 548;
        n++;
    }
    if ((battle_unit->movement_flags & ABILITY_FORESTER) && (battle_unit->movement_flags & ABILITY_MOUNTAINEER)) {
        strcpy(list->names[n], path_finding_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[20];
        list->help_entries[n] = 549;
        n++;
    } else {
        if (battle_unit->movement_flags & ABILITY_MOUNTAINEER) {
            strcpy(list->names[n], mountaineer_name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[2];
            list->help_entries[n] = 550;
            n++;
        }
        if (battle_unit->movement_flags & ABILITY_FORESTER) {
            strcpy(list->names[n], forester_name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[1];
            list->help_entries[n] = 551;
            n++;
        }
    }
    for (i = 0; i < 15 && n < 39; i++) {
        if (battle_unit->abilities & ability_table[i].flag) {
            strcpy(list->names[n], ability_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[ability_table[i].picture];
            list->help_entries[n] = ability_table[i].help_entry;
            n++;
        }
    }
    if (unit_types[type].immunities & ABILITY_SUMMON_DEMONS) {
        strcpy(list->names[n], summon_demons_name);
        value = 0;  /* its uses: 0x1000 counts two, 0x800 one */
        if (unit_types[type].immunities & 0x1000)
            value = 2;
        if (unit_types[type].immunities & 0x800)
            value++;
        itoa(value, buf, 10);
        strcat(list->names[n], space_text);
        strcat(list->names[n], buf);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[139];
        list->help_entries[n] = 552;
        n++;
    }
    if (unit_types[type].immunities & (ABILITY_CASTER_20 | ABILITY_CASTER_40)) {
        strcpy(list->names[n], caster_name);
        strcat(list->names[n], space_text);
        if (battle_unit->caster > battle_unit->mana) {
            value = battle_unit->mana;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
            strcat(list->names[n], open_paren_text);
            value = battle_unit->caster;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
            strcat(list->names[n], experience_suffix + 3);
        } else {
            value = battle_unit->caster;
            itoa(value, buf, 10);
            strcat(list->names[n], buf);
        }
        strcat(list->names[n], mana_points_suffix);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[55];
        list->help_entries[n] = 555;
        n++;
    }
    for (i = 0; i < 10 && n < 39; i++) {
        if (unit_types[type].immunities & immunity_table[i].flag) {
            strcpy(list->names[n], immunity_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[immunity_table[i].picture];
            list->help_entries[n] = immunity_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 8 && n < 39; i++) {
        if (spell_ability_table[i].flag & (signed char)battle_unit->spell_abilities) {
            strcpy(list->names[n], spell_ability_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[spell_ability_table[i].picture];
            list->help_entries[n] = spell_ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 11 && n < 39; i++) {
        if (battle_unit->attack_flags & attack_flag_table[i].flag) {
            strcpy(list->names[n], attack_flag_table[i].name);
            if (attack_flag_table[i].flag == ABILITY_POISON) {
                value = battle_unit->poison_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
            }
            if (attack_flag_table[i].flag == ABILITY_STONING_TOUCH) {
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
            }
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[attack_flag_table[i].picture];
            list->help_entries[n] = attack_flag_table[i].help_entry;
            n++;
        }
    }
    /* a Thrown, Breath or Gaze attack with its strength; a gaze that the target resists (Stoning
       103, Death 105) with ability_strength instead; Doom Gaze 104 (Chaos Spawn) also lists
       the Death and Stoning Gazes on either side of it in the table */
    for (i = 0; i < 6 && n < 39; i++) {
        if (battle_unit->ranged_attack_type == ranged_attack_abilities[i].ranged_attack_type) {
            strcpy(list->names[n], ranged_attack_abilities[i].name);
            value = battle_unit->range;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_STONING_GAZE || ranged_attack_abilities[i].ranged_attack_type == RANGED_DEATH_GAZE) {
                value = battle_unit->ability_strength;
            }
            itoa(value, buf, 10);
            strcat(list->names[n], space_text);
            strcat(list->names[n], buf);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i].picture];
            list->help_entries[n] = ranged_attack_abilities[i].help_entry;
            n++;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_DOOM_GAZE) {
                strcpy(list->names[n], ranged_attack_abilities[i + 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1L;
                list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i + 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i + 1].help_entry;
                n++;
                strcpy(list->names[n], ranged_attack_abilities[i - 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1L;
                list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i - 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i - 1].help_entry;
                n++;
            }
        }
    }
    for (i = 0; i < 15 && n < 39; i++) {
        if ((long)battle_unit->combat_spells & combat_spell_table[i].flag) {
            strcpy(list->names[n], combat_spell_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[combat_spell_table[i].picture];
            list->help_entries[n] = combat_spell_table[i].help_entry;
            n++;
        }
    }
    mutations = unit_list[unit].mutations;
    for (i = 0; i < 3 && n < 39; i++) {
        if (chaos_channel_abilities[i].flag & mutations) {
            strcpy(list->names[n], chaos_channel_abilities[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[chaos_channel_abilities[i].picture];
            list->help_entries[n] = chaos_channel_abilities[i].help_entry;
            n++;
        }
    }
    mutations = unit_list[unit].mutations;
    if (mutations & MUTATION_UNDEAD) {
        strcpy(list->names[n], undead_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[120];
        list->help_entries[n] = 553;
        n++;
    }
    mutations = unit_list[unit].mutations;
    if (mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) {
        strcpy(list->names[n], "Stasis");
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[115];
        list->help_entries[n] = 554;
        n++;
    }
    enchantments = unit_list[unit].enchantments;
    for (i = 0; i < 32 && n < 39; i++) {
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
struct Item_Power item_powers[32] = {{"Vampiric", ", life draining", 1}, {plural_suffix + 156, ", armor piercing", 4}, {"Cloak of Fear", ", as cloak of fear spell", 8}, {plural_suffix + 52, ", resist or be disintegrated", 16}, {"Wraithform", ", as wraithform spell", 32}, {undead_name + 76, ", as regeneration spell", 64}, {path_finding_name, ", as pathfinding spell", 128}, {plural_suffix + 287, ", as water walking spell", 0x100}, {plural_suffix + 317, ", as resist elements spell", 0x200}, {plural_suffix + 301, ", as elemental armor spell", 0x400}, {"Doom", ", ignores armor", 0x800}, {plural_suffix + 354, ", as swiftness spell", 0x2000}, {plural_suffix + 634, ", doubles attacks", 0x4000}, {empty_string + 48, ", as the invisibility spell", 0x8000}, {"Death", ", save at -3 or die", 0x10000}, {plural_suffix + 375, ", as flight spell", 0x20000}, {plural_suffix + 382, ", as resist magic spell", 0x40000}, {lucky_name + 120, ", as magic immunity spell", 0x80000}, {plural_suffix + 99, ", target loses 2-20 mana", 0x1000000}, {"Holy Avenger", ", as bless & dispel evil spell", 0x200000}, {plural_suffix + 423, ", as true sight spell", 0x400000}, {"Phantasmal", ", ignores armor & illusion attacks", 0x800000}, {"Flaming", ", +3 attack strength", 0x100000}, {plural_suffix + 454, ", as bless spell", 0x2000000}, {plural_suffix + 460, ", as lion heart spell", 0x4000000}, {"Stoning", ", resist at -1 or be stoned", 0x1000}, {plural_suffix + 486, ", as planar travel spell", 0x10000000}, {merging_name, ", as merging spell", 0x20000000}, {plural_suffix + 511, ", as righteousness spell", 0x40000000}, {plural_suffix + 525, ", as invulnerability spell", 0x80000000}, {plural_suffix + 200, ", as guardian wind spell", 2}, {plural_suffix + 471, ", as giant strength spell", 0x8000000}};
char large_shield_name[12] = "Large Shield";
char empty_string[68] = "\000Plane Shift\000Wall Crusher\000Healer\000Create Outpost\000Invisibility\000Create "; /* "", then ability names */
char undead_name[116] = "Undead\000Long Range\000Land Corruption\000Meld With Node\000Non Corporeal\000Wind Walking\000Regeneration\000Purify\000Negate First Strike";
char lucky_name[158] = "Lucky\000Poison Immunity\000Fire Immunity\000Stoning Immunity\000Weapon Immunity\000Missiles Immunity\000Illusions Immunity\000Cold Immunity\000Magic Immunity\000Death Immunity\000Healing ";
char spell_ammo_name[102] = "Spell\000Fire Ball Spell\000Doombolt Spell\000Immolation\000Cause Fear Spell\000Web Spell\000Resistance To All\000Holy Bonu";
char plural_suffix[671] = "s\000Armor Piercing\000Poison\000Life Steal\000Automatic Damage\000Destruction\000Illusion\000Stoning Touch\000Death Touch\000Power Drain\000Dispel Evil\000Chaos Channel\000Thrown\000Fire Breath\000Lightning\000Stoning Gaze\000Doom Gaze\000Death Gaze\000Guardian Wind\000Berserk\000Cloak Of Fear\000Black Channels\000Wraith Form\000Regenerate\000Path Finding\000Water Walking\000Elemental Armor\000Resist Elements\000Stone Skin\000Iron Skin\000Endurance\000Spell Lock\000Flight\000Resist Magic\000Flame Blade\000Eldritch Weapon\000True Sight\000Holy Weapon\000Heroism\000Bless\000Lion Heart\000Giant Strength\000Planar Travel\000Holy Armor\000Righteousness\000Invulnerability\000Vertigo\000Confusion\000Whirlwind\000Mind Storm\000Shatter\000Weakness\000Black Sleep\000Warp Creature\000Mind Twist\000Haste\000Web\000Creature Binding\000Posession"; /* "s", then ability and enchantment names */
char merging_name[127] = "Merging\000Recruit\000Regular\000Veteran\000Elite\000Ultra Elite\000Champion\000Hero\000Myrmidon\000Captain\000Commander\000Lord\000Grand Lord\000Super Hero\000Demi-God"; /* "Merging", then the level names */
char roman_numeral_1[2] = "I";
char roman_numeral_2[3] = "II";
char roman_numeral_3[4] = "III";
char roman_numeral_4[3] = "IV";
char open_paren_text[3] = " (";
char experience_suffix[5] = " ep)"; /* +3 is ")" */
char leadership_name[11] = "Leadership";
char super_ability_mark[2] = "}"; /* marks a hero ability's super form */
char legendary_name[10] = "Legendary";
char blademaster_name[12] = "Blademaster";
char armsmaster_name[11] = "Armsmaster";
char constitution_name[13] = "Constitution";
char might_name[6] = "Might";
char arcane_power_name[13] = "Arcane Power";
char sage_name[5] = "Sage";
char space_text[2] = " ";
char research_points_suffix[4] = " rp";
char prayermaster_name[13] = "Prayermaster";
char agility_name[8] = "Agility";
char charmed_name[8] = "Charmed";
char noble_name[6] = "Noble";
char space_plus_text[1] = {32}; /* " ", read on into the "+" after it as " +" */
char plus_sign_text[2] = "+";
char caster_name[7] = "Caster";
char mana_points_suffix[4] = " mp";
char rock_ammo_name[5] = "Rock";
char arrow_ammo_name[6] = "Arrow";
char bullet_ammo_name[7] = "Bullet";
char times_text[3] = " x";
/* Changed in CP 1.60 (IW007): it reads " to Hit", not " To Hit". */
char to_hit_suffix[8] = " To Hit";
char construction_name[13] = "Construction";
char scouting_name[9] = "Scouting";
char teleporting_name[12] = "Teleporting";
char path_finding_name[12] = "Pathfinding";
char mountaineer_name[12] = "Mountaineer";
char forester_name[9] = "Forester";
char summon_demons_name[14] = "Summon Demons";

/* Fills list with unit type type's abilities for the build screen, and stores how many in *count.
   Poison, ability strengths and ranged abilities come from battle_unit, which the caller loads with type. */
void far List_Unit_Type_Abilities(int type, struct Ability_List *list, int *count)
{
    int i;
    char buf[10];
    int value;
    char roman[5][5];
    int n;

    strcpy(roman[0], empty_string);
    strcpy(roman[1], roman_numeral_1);
    strcpy(roman[2], roman_numeral_2);
    strcpy(roman[3], roman_numeral_3);
    strcpy(roman[4], roman_numeral_4);
    *count = 0;
    n = 0;
    if (unit_types[type].construction > 0) {
        strcpy(list->names[n], construction_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[0x24];
        list->help_entries[n] = 545;
        n++;
    }
    if (unit_types[type].scouting > 1) {
        strcpy(list->names[n], scouting_name);
        value = unit_types[type].scouting;
        strcpy(buf, roman[value]);
        strcat(list->names[n], space_text);
        strcat(list->names[n], buf);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[0x25];
        list->help_entries[n] = 546;
        n++;
    }
    if (unit_types[type].movement_flags & ABILITY_TELEPORTING) {
        strcpy(list->names[n], teleporting_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[0];
        list->help_entries[n] = 548;
        n++;
    }
    if (unit_types[type].movement_flags & ABILITY_FORESTER) {
        strcpy(list->names[n], forester_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[1];
        list->help_entries[n] = 551;
        n++;
    }
    if (unit_types[type].movement_flags & ABILITY_MOUNTAINEER) {
        strcpy(list->names[n], mountaineer_name);
        list->enchantments[n] = -1L;
        list->pictures[n] = ability_icon_pictures[2];
        list->help_entries[n] = 550;
        n++;
    }
    for (i = 0; i < 15; i++) {
        if (unit_types[type].abilities & ability_table[i].flag) {
            strcpy(list->names[n], ability_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[ability_table[i].picture];
            list->help_entries[n] = ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 10; i++) {
        if (unit_types[type].immunities & immunity_table[i].flag) {
            strcpy(list->names[n], immunity_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[immunity_table[i].picture];
            list->help_entries[n] = immunity_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 8; i++) {
        if (spell_ability_table[i].flag & unit_types[type].spell_abilities) {
            strcpy(list->names[n], spell_ability_table[i].name);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[spell_ability_table[i].picture];
            list->help_entries[n] = spell_ability_table[i].help_entry;
            n++;
        }
    }
    for (i = 0; i < 11; i++) {
        if (unit_types[type].attack_flags & attack_flag_table[i].flag) {
            strcpy(list->names[n], attack_flag_table[i].name);
            if (attack_flag_table[i].flag == ABILITY_POISON) {
                value = battle_unit->poison_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
            }
            if (attack_flag_table[i].flag == ABILITY_STONING_TOUCH) {
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
            }
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[attack_flag_table[i].picture];
            list->help_entries[n] = attack_flag_table[i].help_entry;
            n++;
        }
    }
    /* Thrown, Breath and Gaze attacks, as List_Unit_Abilities lists them */
    for (i = 0; i < 6 && n < 39; i++) {
        if (battle_unit->ranged_attack_type == ranged_attack_abilities[i].ranged_attack_type) {
            strcpy(list->names[n], ranged_attack_abilities[i].name);
            value = battle_unit->range;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_STONING_GAZE || ranged_attack_abilities[i].ranged_attack_type == RANGED_DEATH_GAZE) {
                value = battle_unit->ability_strength;
            }
            itoa(value, buf, 10);
            strcat(list->names[n], space_text);
            strcat(list->names[n], buf);
            list->enchantments[n] = -1L;
            list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i].picture];
            list->help_entries[n] = ranged_attack_abilities[i].help_entry;
            n++;
            if (ranged_attack_abilities[i].ranged_attack_type == RANGED_DOOM_GAZE) {
                strcpy(list->names[n], ranged_attack_abilities[i + 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1L;
                list->pictures[n] = ability_icon_pictures[ranged_attack_abilities[i + 1].picture];
                list->help_entries[n] = ranged_attack_abilities[i + 1].help_entry;
                n++;
                strcpy(list->names[n], ranged_attack_abilities[i - 1].name);
                value = battle_unit->ability_strength;
                itoa(value, buf, 10);
                strcat(list->names[n], space_text);
                strcat(list->names[n], buf);
                list->enchantments[n] = -1L;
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
void far List_Item_Popup_Powers(int item, register char (*names)[20], char (*descriptions)[40], int *count)
{
    int i;
    char buf[30];
    register int n;

    *count = 0;
    n = 0;
    for (i = 0; i < 5; i++)
        strcpy(descriptions[i], empty_string);
    if (item_list[item].attack > 0) {
        strcpy(names[n], plus_sign_text);
        itoa(item_list[item].attack, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Attack");
        n++;
    }
    if (item_list[item].to_hit > 0 && n < 5) {
        strcpy(names[n], plus_sign_text);
        itoa(item_list[item].to_hit, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], to_hit_suffix);
        n++;
    }
    if (item_list[item].defense > 0 && n < 5) {
        strcpy(names[n], plus_sign_text);
        itoa(item_list[item].defense, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Defense");
        n++;
    }
    if (item_list[item].movement > 0 && n < 5) {
        strcpy(names[n], plus_sign_text);
        itoa(item_list[item].movement / 2, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Movement");
        n++;
    }
    if (item_list[item].resistance > 0 && n < 5) {
        strcpy(names[n], plus_sign_text);
        itoa(item_list[item].resistance, buf, 10);
        strcat(names[n], buf);
        strcat(names[n], " Resistance");
        n++;
    }
    if (item_list[item].spell_skill > 0 && n < 5) {
        strcpy(names[n], plus_sign_text);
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
    if (item_list[item].spell > SPELL_NONE && n < 5) {
        Far_String_Copy(buf, 0, &spell_data[item_list[item].spell]);
        strcpy(names[n], buf);
        strcat(names[n], times_text);
        itoa(item_list[item].charges, buf, 10);
        strcat(names[n], space_text);
        strcat(names[n], buf);
        n++;
    }
    for (i = 0; i < 32 && n < 5; i++) {
        if (item_list[item].powers & item_powers[i].power_bit) {
            strcpy(names[n], item_powers[i].name);
            strcpy(descriptions[n], item_powers[i].description);
            n++;
        }
    }
    if (n > 5)
        n = 5;
    *count = n;
}

