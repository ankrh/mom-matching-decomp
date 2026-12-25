/* Casting a finished overland spell: its counters (Suppress Magic, Tranquility, Life Force), its
   effect by spell type, and dispelling (Disenchant Area, Disjunction) with the spells' costs against
   a dispel. */
#include "GLOBALS.H"

/* Returns the spell (spell_data index) of a city spell slot of city_spells, 0 if none: the city
   enchantment or curse whose effect is that slot; the slots of the five wards are all Spell Ward. */
int far City_Spell_To_Spell(int slot)
{
    int i, spell;

    spell = SPELL_NONE;
    if (slot >= CITY_SPELL_NATURE_WARD && slot <= CITY_SPELL_DEATH_WARD)
        spell = SPELL_SPELL_WARD;
    for (i = 1; i < NUM_SPELLS && spell == SPELL_NONE; i++) {
        if ((spell_data[i].type == SPELL_TYPE_CITY_ENCHANTMENT || spell_data[i].type == SPELL_TYPE_CITY_CURSE)
            && spell_data[i].effect.w == slot)
            spell = i;
    }
    return spell;
}

/* Returns a spell's cost as it counts against a dispel or counter: once, once more if its wizard
   (-1 none) has its realm's Mastery retort (Nature, Sorcery or Chaos), once more if Archmage. */
int far Cost_Against_Dispel(int cost, int wizard, int realm)
{
    int multiplier;

    multiplier = 1;
    /* LATENT BUG: a neutral unit's spell would count once more against a dispel for each Mastery
       or Archmage the neutral player's record held. Only -1 is taken for no wizard, so for the
       neutral player the Mastery and Archmage bytes of wizard_records[PLAYER_NEUTRAL] are read; nothing but
       saving and loading touches them, so they stay 0. Fixed in CP 1.60 (W550FIX). */
    if (wizard != PLAYER_NONE) {
        switch (realm) {
        case REALM_CHAOS:
            if (wizard_records[wizard].chaos_mastery > 0)
                multiplier++;
            break;
        case REALM_NATURE:
            if (wizard_records[wizard].nature_mastery > 0)
                multiplier++;
            break;
        case REALM_SORCERY:
            if (wizard_records[wizard].sorcery_mastery > 0)
                multiplier++;
            break;
        default:
            break;
        }
        if (wizard_records[wizard].archmage > 0)
            multiplier++;
    }
    return cost * multiplier;
}

/* Casts Disenchant Area (or Disenchant True) of the given strength on map square x,y,plane for the
   caster: may end Warp Node on a node there, and dispel other wizards' city spells and unit
   enchantments there and Stasis on the caster's own units, each with chance
   250*strength/(cost+strength) in 250, showing the human player (caster 0) a notice for each Stasis
   and up to five other spells dispelled. */
void far Apply_Overland_Disenchant_Area(int x, int y, int plane, int caster, int strength)
{
    int slot, spell;
    unsigned char far *city_spells;
    int chance, notices, unit_picture, city_picture;
    long bit;
    int enchantment_spells[32];  /* per bit of unit_list enchantments, its spell */
    int i;

    notices = 0;
    unit_picture = Append_LBX_Entry_To_Space("SpEcFx", 51, screen_space);
    city_picture = Append_LBX_Entry_To_Space("SpEcFx", 52, screen_space);
    /* set one by one: an initialized local array would be copied from the data segment */
    enchantment_spells[0] = SPELL_IMMOLATION;
    enchantment_spells[1] = SPELL_GUARDIAN_WIND;
    enchantment_spells[2] = SPELL_BERSERK;
    enchantment_spells[3] = SPELL_CLOAK_OF_FEAR;
    enchantment_spells[4] = SPELL_BLACK_CHANNELS;
    enchantment_spells[5] = SPELL_WRAITH_FORM;
    enchantment_spells[6] = SPELL_REGENERATION;
    enchantment_spells[7] = SPELL_PATH_FINDING;
    enchantment_spells[8] = SPELL_WATER_WALKING;
    enchantment_spells[9] = SPELL_RESIST_ELEMENTS;
    enchantment_spells[10] = SPELL_ELEMENTAL_ARMOR;
    enchantment_spells[11] = SPELL_STONE_SKIN;
    enchantment_spells[12] = SPELL_IRON_SKIN;
    enchantment_spells[13] = SPELL_ENDURANCE;
    enchantment_spells[14] = SPELL_SPELL_LOCK;
    enchantment_spells[15] = SPELL_INVISIBILITY;
    enchantment_spells[16] = SPELL_WIND_WALKING;
    enchantment_spells[17] = SPELL_FLIGHT;
    enchantment_spells[18] = SPELL_RESIST_MAGIC;
    enchantment_spells[19] = SPELL_MAGIC_IMMUNITY;
    enchantment_spells[20] = SPELL_FLAME_BLADE;
    enchantment_spells[21] = SPELL_ELDRITCH_WEAPON;
    enchantment_spells[22] = SPELL_TRUE_SIGHT;
    enchantment_spells[23] = SPELL_HOLY_WEAPON;
    enchantment_spells[24] = SPELL_HEROISM;
    enchantment_spells[25] = SPELL_BLESS;
    enchantment_spells[26] = SPELL_LIONHEART;
    enchantment_spells[27] = SPELL_GIANT_STRENGTH;
    enchantment_spells[28] = SPELL_PLANAR_TRAVEL;
    enchantment_spells[29] = SPELL_HOLY_ARMOR;
    enchantment_spells[30] = SPELL_RIGHTEOUSNESS;
    enchantment_spells[31] = SPELL_INVULNERABILITY;

    for (i = 0; i < NUM_NODES; i++) {
        if ((magic_nodes[i].flags & NODE_WARPED) > 0 && magic_nodes[i].x == x && magic_nodes[i].y == y &&
            magic_nodes[i].plane == plane) {
            chance = Cost_Against_Dispel(spell_data[SPELL_WARP_NODE].cost, PLAYER_NONE, REALM_CHAOS) + strength;
            chance = 250L * strength / chance;
            if (Roll_Die(250) <= chance)
                magic_nodes[i].flags = magic_nodes[i].flags ^ NODE_WARPED;
        }
    }

    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            city_spells = city_list[i].city_spells;
            for (slot = 0; slot < NUM_CITY_SPELLS; slot++) {
                if (city_spells[slot] > 0 && city_spells[slot] != caster + 1) {
                    spell = City_Spell_To_Spell(slot);
                    chance = Cost_Against_Dispel(spell_data[spell].cost, city_spells[slot] - 1,
                        spell_data[spell].realm) + strength;
                    chance = 250L * strength / chance;
                    if (Roll_Die(250) <= chance) {
                        city_spells[slot] = 0;
                        if (caster == PLAYER_HUMAN && notices < 5) {
                            if (notices < 4) {
                                Far_String_Copy(message_buffer, 0, spell_data + spell);
                                strcat(message_buffer, " has been dispelled.");
                            } else
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_CITY_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                            Show_Realm_Notice(160, notices * 25 + 40, NOTICE_GREEN, message_buffer, 0, city_picture, 0,
                                8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                            notices++;
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            /* LATENT BUG: Disenchant Area would dispel the spells of units already dead on the
               square, showing the human player notices for them. A dead unit (owner -1) is not
               skipped, and -1 is never the caster, so its enchantments are rolled against. Remove_Unit
               sets a dead unit's plane to -1, which no square matches; only those Disband_Cheap_Units
               removes are set back to plane 0 by AI_Take_Overland_Turn, and before Delete_Dead_Units
               clears them only computer wizards cast, who get no notices. Fixed in CP 1.60 (W673FIX). */
            if (unit_list[i].owner != caster) {
                if (unit_list[i].enchantments & ENCHANTMENT_SPELL_LOCK) {
                    /* Spell Lock: it alone can be dispelled, at a cost of 150 */
                    chance = Cost_Against_Dispel(150, unit_list[i].owner, REALM_SORCERY) + strength;
                    chance = 250L * strength / chance;
                    if (Roll_Die(250) <= chance)
                        unit_list[i].enchantments = unit_list[i].enchantments ^ ENCHANTMENT_SPELL_LOCK;
                } else {
                    /* BUG: Disenchant Area never dispels Invulnerability. The loop stops before
                       slot 31, Invulnerability's bit; and as enchantments is signed, the > 0 test
                       below would miss that bit anyway. Fixed in CP 1.60 (W444FIX). */
                    for (slot = 0; slot < NUM_UNIT_ENCHANTMENTS - 1; slot++) {
                        bit = 1L << slot;
                        if ((unit_list[i].enchantments & bit) > 0) {
                            chance = Cost_Against_Dispel(spell_data[enchantment_spells[slot]].cost * 5,
                                unit_list[i].owner, spell_data[enchantment_spells[slot]].realm) + strength;
                            chance = 250L * strength / chance;
                            if (Roll_Die(250) <= chance) {
                                unit_list[i].enchantments = unit_list[i].enchantments ^ bit;
                                if (caster == PLAYER_HUMAN && notices < 5) {
                                    if (notices < 4) {
                                        Far_String_Copy(message_buffer, 0, spell_data + enchantment_spells[slot]);
                                        strcat(message_buffer, " has been dispelled.");
                                    } else
                                        Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                            TEXT_UNIT_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                                    Show_Realm_Notice(160, notices * 25 + 40, NOTICE_GREEN, message_buffer, 0,
                                        unit_picture, 4, 8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                                    notices++;
                                }
                            }
                        }
                    }
                }
            } else if (unit_list[i].mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) {
                chance = Cost_Against_Dispel(spell_data[SPELL_STASIS].cost, unit_list[i].owner,
                    spell_data[SPELL_STASIS].realm) + strength;
                chance = 250L * strength / chance;
                if (Roll_Die(250) <= chance) {
                    /* BUG: a unit in its first turn of Stasis that has magic weapons, Chaos Channels or
                       is undead stays in Stasis when Disenchant Area dispels it. The test is mutations ==
                       MUTATION_STASIS_FIRST_TURN, not & it, so such a unit gets MUTATION_STASIS set as well. */
                    unit_list[i].mutations = unit_list[i].mutations == MUTATION_STASIS_FIRST_TURN ?
                    unit_list[i].mutations ^ MUTATION_STASIS_FIRST_TURN : unit_list[i].mutations ^ MUTATION_STASIS;
                    if (caster == PLAYER_HUMAN) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_STASIS_DISPELLED, 1,
                            MESSAGE_RECORD_SIZE);
                        Show_Realm_Notice(160, notices * 25 + 40, NOTICE_GREEN, message_buffer, 0, unit_picture, 4, 8,
                            0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                    }
                }
            }
        }
    }
}

/* Returns 1 if map square x,y,plane is a target for Disenchant Area: it holds a city, a node under
   Warp Node or a unit; else 0. */
int far Square_Has_Dispel_Target(int x, int y, int plane)
{
    int i, found;

    found = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < NUM_NODES; i++) {
            if ((magic_nodes[i].flags & NODE_WARPED) > 0 && magic_nodes[i].x == x && magic_nodes[i].y == y &&
                magic_nodes[i].plane == plane) {
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        for (i = 0; i < unit_count; i++) {
            if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Casts the overland spell player has finished paying for: another wizard's Suppress Magic (or
   Tranquility against Chaos, Life Force against Death) may make it fizzle; else it takes effect by
   its spell type, and a Chaos or Death spell then brings on Nature's Wrath if another wizard has it.
   Returns 0 if player casts no spell; else it returns no value, which no caller reads.
   Changed in CP 1.60 (IW114): Suppress Magic no longer tries to counter Spell of Return.
   Changed in CP 1.60 (W473FEAT): the unit limits it checks are 1950 and 1980 instead of 950 and
   980. */
int far Cast_Overland_Spell(int player)
{
    unsigned char far *spells;    /* a city's city_spells or a wizard's enchantments: caster + 1 or 0 */
    int tmp, i, target, target_y, target_plane, target_top, target_left, ok, valid, item, blast_cost, show_message;
    char spell_name[20];
    int spell;

    if (player == PLAYER_HUMAN)
        show_message = 1;
    else
        show_message = 0;
    ok = 1;
    ai_refresh_needed = 0;
    spell = wizard_records[player].casting_spell;
    if (spell == SPELL_NONE)
        return 0;
    Far_String_Copy(spell_name, 0, spell_data + spell);

    /* each counter's chance in 250 is 125000 / (cost + 500): 250 * 500 / (500 + cost) */
    for (i = 0; i < num_players && ok == 1; i++) {
        if (wizard_records[i].enchantments[GLOBAL_SUPPRESS_MAGIC] > 0 && i != player) {
            tmp = Cost_Against_Dispel(wizard_records[player].casting_cost, player, spell_data[spell].realm) + 500;
            tmp = 125000L / tmp;
            if (Roll_Die(250) <= tmp) {
                Show_Overland_Fizzle_Message(player, i, spell, "Suppress Magic");
                ok = 0;
            }
        }
    }
    if (spell_data[spell].realm == REALM_CHAOS && ok == 1) {
        for (i = 0; i < num_players && ok == 1; i++) {
            if (wizard_records[i].enchantments[GLOBAL_TRANQUILITY] > 0 && i != player) {
                tmp = Cost_Against_Dispel(wizard_records[player].casting_cost, player, spell_data[spell].realm) + 500;
                tmp = 125000L / tmp;
                if (Roll_Die(250) <= tmp) {
                    Show_Overland_Fizzle_Message(player, i, spell, "Tranquility");
                    ok = 0;
                }
            }
        }
    }
    if (spell_data[spell].realm == REALM_DEATH && ok == 1) {
        for (i = 0; i < num_players && ok == 1; i++) {
            if (wizard_records[i].enchantments[GLOBAL_LIFE_FORCE] > 0 && i != player) {
                tmp = Cost_Against_Dispel(wizard_records[player].casting_cost, player, spell_data[spell].realm) + 500;
                tmp = 125000L / tmp;
                if (Roll_Die(250) <= tmp) {
                    Show_Overland_Fizzle_Message(player, i, spell, "Life Force");
                    ok = 0;
                }
            }
        }
    }
    if (ok == 1) {
        cur_spell = spell;
        if (spell == SPELL_SPELL_OF_MASTERY) {
            End_Game_By_Spell_Of_Mastery(player);
            ai_refresh_needed = 1;
        } else {
            switch (spell_data[spell].type) {
            /* summoning: the unit appears at the Summoning Circle, if there is room for it */
            case SPELL_TYPE_SUMMONING:
                if (unit_count < MAX_UNITS_FOR_ALL && (player == PLAYER_HUMAN || unit_count < MAX_UNITS_FOR_COMPUTER)) {
                    if (spell == SPELL_FLOATING_ISLAND) {
                        ai_refresh_needed = 1;
                        Cast_Floating_Island(player);
                    } else {
                        Add_Unit(spell_data[spell].effect.w, player,
                            wizard_records[player].summoning_circle_x,
                            wizard_records[player].summoning_circle_y,
                            wizard_records[player].summoning_circle_plane, HOME_CITY_NONE);
                        Make_Room_In_Group(unit_count - 1);
                    }
                    valid = (spell - 1) % SPELLS_PER_REALM;  /* the spell's rarity, 0 Common .. 3 Very Rare */
                    valid = valid / 10;
                    if (spell != SPELL_FLOATING_ISLAND && (player == PLAYER_HUMAN ||
                        (settings.enemy_spells == 1 && wizard_records[PLAYER_HUMAN].contacted[player] == 1 &&
                        wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0))) {
                        Run_Summoning_Screen(spell_data[spell].effect.w, valid, player);
                        ai_refresh_needed = 1;
                    }
                    /* BUG: when Floating Island's square pick is cancelled or finds none, the last unit
                       in unit_list, anyone's, gets its moves back and, for the human player, the map view
                       jumps to it. Cast_Floating_Island then adds no unit, yet unit_list[unit_count - 1]
                       is readied as the new one. */
                    unit_list[unit_count - 1].finished = 0;
                    unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
                    if (player == PLAYER_HUMAN) {
                        map_focus_x = unit_list[unit_count - 1].x;
                        map_focus_y = unit_list[unit_count - 1].y;
                        /* BUG: when the human player's new unit is the one put out of a full Summoning Circle
                           city and no square around has room for it, the main screen goes to a plane that is
                           neither Arcanus nor Myrror. Make_Room_In_Group has then removed the unit, its plane
                           now -1. Cast_Summon_Hero_Or_Champion and Cast_Resurrection do the same. */
                        map_plane = unit_list[unit_count - 1].plane;
                        Select_Group_Of_Unit();  /* passes no unit: see the BUG there */
                    }
                    ok = 1;
                } else {
                    if (player == PLAYER_HUMAN) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_SUMMONS_FAILS, 1,
                            MESSAGE_RECORD_SIZE);
                        Show_Warning(message_buffer);
                    }
                    ok = 0;
                }
                break;
            case SPELL_TYPE_DAMAGE:  /* Ice Storm, Fire Storm: strikes an enemy group */
                /* BUG: a computer wizard's Ice Storm or Fire Storm strikes not the enemy group it chose
                   but the group of the unit whose unit_list index is that group's x, which may be its
                   own. AI_Pick_Square_Spell_Target stores the square's x in target, but target is used
                   below as a unit index. Fixed in CP 1.60 (W468FIX). */
                ok = player == PLAYER_HUMAN ? Pick_Spell_Target(TARGET_ENEMY_GROUP, &target, &target_y, &target_plane,
                    &target_left, &target_top, spell_name)
                                 : AI_Pick_Square_Spell_Target(TARGET_ENEMY_GROUP, &target, &target_y,
                                 &target_plane, spell, player);
                if (ok == 1) {
                    for (i = 0; i < city_count; i++) {
                        if (city_list[i].x == unit_list[target].x &&
                            city_list[i].y == unit_list[target].y &&
                            city_list[i].plane == unit_list[target].plane)
                            ok = Spell_Passes_City_Defenses(spell, i, player, show_message);
                    }
                }
                if (ok == 1) {
                    if (player == PLAYER_HUMAN || unit_list[target].owner == PLAYER_HUMAN ||
                        (Square_Is_Visible(unit_list[target].x, unit_list[target].y,
                        unit_list[target].plane) && settings.enemy_spells == 1)) {
                        ai_refresh_needed = 1;
                        Reset_Screen_Space();
                        Load_Spell_Animation(spell);
                        Load_Spell_Sound(spell);
                        Play_Overland_Spell_Animation(unit_list[target].x, unit_list[target].y,
                            unit_list[target].plane);
                        Redraw_And_Show_Main_Screen();
                    }
                    Change_Relations(-3, player, unit_list[target].owner, MESSAGE_WARNS_OF_ATTACKED_TROOPS, 0, target);
                    Strike_Group_With_Spell(target, spell);
                }
                break;
            case SPELL_TYPE_UNIT_ENCHANTMENT:
            case SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT:  /* unit enchantment for normal units only */
                if (player == PLAYER_HUMAN) {
                    /* the human player picks a friendly unit until one may take the spell, or cancels */
                    valid = 0;
                    ok = 1;
                    while (valid == 0 && ok == 1) {
                        valid = 1;
                        ok = Pick_Spell_Target(TARGET_FRIENDLY_UNIT, &target, &target_y, &target_plane,
                            &target_left, &target_top, spell_name);
                        if (ok == 1) {
                            if (unit_list[target].enchantments & spell_data[spell].effect.l) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "That unit already has ");
                                strcat(message_buffer, spell_name);
                                strcat(message_buffer, " cast on it");
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_STONE_SKIN && (unit_list[target].enchantments & ENCHANTMENT_IRON_SKIN)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_IRON_SKIN_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_RESIST_ELEMENTS &&
                                (unit_list[target].enchantments & ENCHANTMENT_ELEMENTAL_ARMOR)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ELEMENTAL_ARMOR_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            /* BUG: Resist Magic cannot be cast on a unit with Wraith Form, but can be on one
                               that already has Magic Immunity. The test is of ENCHANTMENT_WRAITH_FORM where,
                               as in the two tests above, the stronger spell, ENCHANTMENT_MAGIC_IMMUNITY, is
                               meant. Fixed in CP 1.60 (W525FIX). */
                            if (spell == SPELL_RESIST_MAGIC &&
                                (unit_list[target].enchantments & ENCHANTMENT_WRAITH_FORM)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_MAGIC_IMMUNITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            /* Chaos Channels is a special spell, which never comes here */
                            if ((spell_data[spell].type == SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT
                                || spell == SPELL_CHAOS_CHANNELS) && !Unit_Not_Fantastic_Or_Undead(target)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "Only normal units may have ");
                                strcat(message_buffer, spell_name);
                                strcat(message_buffer, " cast on them");
                                Show_Warning(message_buffer);
                            }
                            /* the unit's type has the spell's effect already: Immolation, Cloak of Fear, True Sight,
                               Magic Immunity, Planar Travel, Invisibility, Wraith Form, Wind Walking, Regeneration */
                            if (spell == SPELL_IMMOLATION &&
                                (unit_types[unit_list[target].unit_type].spell_abilities & ABILITY_IMMOLATION)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_CLOAK_OF_FEAR &&
                                (unit_types[unit_list[target].unit_type].spell_abilities & ABILITY_CAUSE_FEAR_SPELL)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_TRUE_SIGHT &&
                                (unit_types[unit_list[target].unit_type].immunities & ABILITY_ILLUSIONS_IMMUNITY)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_MAGIC_IMMUNITY &&
                                (unit_types[unit_list[target].unit_type].immunities & ABILITY_MAGIC_IMMUNITY)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_PLANAR_TRAVEL &&
                                (unit_types[unit_list[target].unit_type].abilities & ABILITY_PLANE_SHIFT)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_INVISIBILITY &&
                                (unit_types[unit_list[target].unit_type].abilities & ABILITY_INVISIBILITY)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_WRAITH_FORM &&
                                (unit_types[unit_list[target].unit_type].abilities & ABILITY_NON_CORPOREAL)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_WIND_WALKING &&
                                (unit_types[unit_list[target].unit_type].abilities & ABILITY_WIND_WALKING)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            if (spell == SPELL_REGENERATION &&
                                (unit_types[unit_list[target].unit_type].abilities & ABILITY_REGENERATION)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_ABILITY_ALREADY, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                            /* Black Channels: normal units and undead only */
                            if (spell == SPELL_BLACK_CHANNELS && !Unit_Not_Fantastic_Or_Undead(target) &&
                                (unit_list[target].mutations & MUTATION_UNDEAD) == 0) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "Only normal units and created undead may have ");
                                strcat(message_buffer, spell_name);
                                strcat(message_buffer, " cast on them");
                                Show_Warning(message_buffer);
                            }
                        }
                    }
                } else
                    ok = AI_Pick_Unit_Spell_Target(TARGET_FRIENDLY_UNIT, &target, spell, player);
                if (ok == 1) {
                    if (player == PLAYER_HUMAN) {
                        Reset_Screen_Space();
                        Load_Spell_Sound(spell);
                        Load_Spell_Animation(spell);
                        Play_Overland_Spell_Animation(unit_list[target].x, unit_list[target].y,
                            unit_list[target].plane);
                        Redraw_And_Show_Main_Screen();
                    }
                    unit_list[target].enchantments = unit_list[target].enchantments | spell_data[spell].effect.l;
                    if (spell == SPELL_HEROISM)
                        unit_list[target].level = Calc_Unit_Level(target);
                    if (spell == SPELL_BLACK_CHANNELS)  /* Black Channels makes the unit undead */
                        unit_list[target].mutations = unit_list[target].mutations | MUTATION_UNDEAD;
                }
                break;
            case SPELL_TYPE_CITY_ENCHANTMENT:  /* city enchantment, on a friendly city */
                if (player == PLAYER_HUMAN) {
                    valid = 0;
                    ok = 1;
                    while (valid == 0 && ok == 1) {
                        valid = 1;
                        ok = Pick_Spell_Target(TARGET_FRIENDLY_CITY, &target, &target_y, &target_plane,
                            &target_left, &target_top, spell_name);
                        if (ok == 1) {
                            if (spell == SPELL_SUMMONING_CIRCLE) {  /* Summoning Circle: not where it already is */
                                if (city_list[target].x == wizard_records[PLAYER_HUMAN].summoning_circle_x &&
                                    city_list[target].y == wizard_records[PLAYER_HUMAN].summoning_circle_y &&
                                    city_list[target].plane == wizard_records[PLAYER_HUMAN].summoning_circle_plane) {
                                    valid = 0;
                                    Redraw_And_Show_Main_Screen();
                                    Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                        TEXT_CIRCLE_ALREADY_HERE, 1, MESSAGE_RECORD_SIZE);
                                    Show_Warning(message_buffer);
                                }
                            } else {
                                spells = city_list[target].city_spells;
                                if (spells[spell_data[spell].effect.w] > 0) {
                                    valid = 0;
                                    Redraw_And_Show_Main_Screen();
                                    strcpy(message_buffer, "That city already has ");
                                    strcat(message_buffer, spell_name);
                                    strcat(message_buffer, " cast on it");
                                    Show_Warning(message_buffer);
                                }
                            }
                        }
                    }
                } else
                    ok = AI_Pick_City_Spell_Target(TARGET_FRIENDLY_CITY, &target, spell, player);
                if (ok == 1) {
                    if (player == PLAYER_HUMAN || city_list[target].owner == PLAYER_HUMAN ||
                        (settings.enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y]
                        [city_list[target].x] && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
                        ai_refresh_needed = 1;
                        Open_City_Spell_View(target, spell, player);
                    }
                    if (spell == SPELL_SUMMONING_CIRCLE) {
                        wizard_records[player].summoning_circle_x = city_list[target].x;
                        wizard_records[player].summoning_circle_y = city_list[target].y;
                        wizard_records[player].summoning_circle_plane = city_list[target].plane;
                    } else {
                        spells = city_list[target].city_spells;
                        tmp = spell_data[spell].effect.w;
                        spells[tmp] = player + 1;
                    }
                    if (player == PLAYER_HUMAN || city_list[target].owner == PLAYER_HUMAN ||
                        (settings.enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y]
                        [city_list[target].x] && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0))
                        Run_City_Spell_View(target, spell, player);
                    if (player == PLAYER_HUMAN && spell == SPELL_NATURES_EYE)
                        Explore_Scouting_Range(city_list[target].x, city_list[target].y, city_list[target].plane, 5);
                    if (spell == SPELL_CONSECRATION)
                        Apply_Consecration(target);
                }
                break;
            /* Enchant Item, Create Artifact: adds the item designed in its scratch record */
            case SPELL_TYPE_ITEM_CREATION:
                if (player == PLAYER_HUMAN) {
                    Run_Summoning_Screen(SUMMONED_ITEM, RARITY_VERY_RARE, player);
                    item = Add_New_Item(DESIGNED_ITEM);
                    Hero_Items_Place_New_Items(1, &item);
                } else {
                    item = Add_New_Item(SCRATCH_ITEM - player);
                    Give_Items_To_Player(player, 1, &item);
                }
                cur_screen = SCREEN_MAIN;
                ok = 1;
                break;
            case SPELL_TYPE_CITY_CURSE:  /* city curse, on an enemy city */
                if (player == PLAYER_HUMAN) {
                    valid = 0;
                    ok = 1;
                    while (valid == 0 && ok == 1) {
                        ok = Pick_Spell_Target(TARGET_ENEMY_CITY, &target, &target_y, &target_plane,
                            &target_left, &target_top, spell_name);
                        if (ok == 1) {
                            spells = city_list[target].city_spells;
                            if (spells[spell_data[spell].effect.w] > 0) {
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "That city already has ");
                                strcat(message_buffer, spell_name);
                                strcat(message_buffer, " cast on it");
                                Show_Warning(message_buffer);
                            } else if (spell == SPELL_EVIL_PRESENCE &&
                                city_list[target].owner < num_players &&
                                wizard_records[city_list[target].owner].spell_books[REALM_DEATH] > 0) {
                                /* Evil Presence: not on a city of a wizard with Death books */
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_EVIL_PRESENCE_NO_EFFECT, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            } else
                                valid = 1;
                        }
                    }
                } else
                    ok = AI_Pick_City_Spell_Target(TARGET_ENEMY_CITY, &target, spell, player);
                if (ok == 1)
                    ok = Spell_Passes_City_Defenses(spell, target, player, show_message);
                if (ok == 1) {
                    if (player == PLAYER_HUMAN || city_list[target].owner == PLAYER_HUMAN ||
                        (settings.enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y]
                        [city_list[target].x] && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
                        ai_refresh_needed = 1;
                        Reset_Screen_Space();
                        Mark_Space(screen_space);
                        Open_City_Spell_View(target, spell, player);
                    }
                    spells = city_list[target].city_spells;
                    tmp = spell_data[spell].effect.w;
                    spells[tmp] = player + 1;
                    if (player == PLAYER_HUMAN || city_list[target].owner == PLAYER_HUMAN ||
                        (settings.enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y]
                        [city_list[target].x] && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0))
                        Run_City_Spell_View(target, spell, player);
                }
                /* BUG: a city curse that is cancelled or finds no city may still lower some wizard's
                   relations toward the caster. City_Attack_Spell_Relations is called outside the ok
                   test, so with target -1 (the human player cancelled the pick) or unset (the computer
                   found no city) it reads a stray city_list[target].owner. */
                City_Attack_Spell_Relations(player, spell, target);
                break;
            case SPELL_TYPE_GLOBAL_ENCHANTMENT:
                ai_refresh_needed = 1;
                Run_Global_Spell_Screen(player, spell);
                ok = 1;
                spells = (unsigned char far *)wizard_records[player].enchantments;
                tmp = spell_data[spell].effect.w;
                spells[tmp] = player + 1;
                if (spell == SPELL_TIME_STOP)
                    time_stop_player = player + 1;
                if (spell == SPELL_NATURE_AWARENESS)
                    Cast_Nature_Awareness(player);
                if (spell == SPELL_HOLY_ARMS)
                    Remove_Holy_Weapon_Enchantments(player);
                if (spell == SPELL_CRUSADE) {  /* Crusade: the wizard's units go up a level */
                    for (i = 0; i < unit_count; i++) {
                        if (unit_list[i].owner == player)
                            unit_list[i].level = Calc_Unit_Level(i);
                    }
                }
                if (spell == SPELL_AWARENESS)
                    Awareness_Reveal_Cities(player);
                Enchantment_Spell_Relations(player, spell, 1);
                break;
            case SPELL_TYPE_SPECIAL:  /* special spell: its own routine casts it */
                ai_refresh_needed = 1;
                if (spell == SPELL_SPELL_OF_RETURN)
                    Cast_Spell_Of_Return(player);
                if (spell == SPELL_CORRUPTION)
                    ok = Cast_Corruption(player);
                if (spell == SPELL_EARTH_LORE)
                    ok = Cast_Earth_Lore(player);
                if (spell == SPELL_CHANGE_TERRAIN)
                    ok = Cast_Change_Terrain(player);
                if (spell == SPELL_STASIS)
                    ok = Cast_Stasis(player);
                if (spell == SPELL_NATURES_CURES)
                    ok = Cast_Natures_Cures(player);
                if (spell == SPELL_MOVE_FORTRESS)
                    ok = Cast_Move_Fortress(player);
                if (spell == SPELL_TRANSMUTE)
                    ok = Cast_Transmute(player);
                if (spell == SPELL_WALL_OF_STONE)
                    ok = Cast_Wall_Of_Stone(player);
                if (spell == SPELL_EARTHQUAKE)
                    ok = Cast_Earthquake(player);
                if (spell == SPELL_WORD_OF_RECALL)
                    ok = Cast_Word_Of_Recall(player);
                if (spell == SPELL_ENCHANT_ROAD)
                    ok = Cast_Enchant_Road(player);
                if (spell == SPELL_SPELL_WARD)
                    ok = Cast_Spell_Ward(player);
                if (spell == SPELL_SPELL_BINDING)
                    ok = Cast_Spell_Binding(player);
                if (spell == SPELL_CHAOS_CHANNELS)
                    ok = Cast_Chaos_Channels(player);
                if (spell == SPELL_WARP_NODE)
                    ok = Cast_Warp_Node(player);
                if (spell == SPELL_RAISE_VOLCANO)
                    ok = Cast_Raise_Volcano(player);
                if (spell == SPELL_CALL_THE_VOID)
                    ok = Cast_Call_The_Void(player);
                if (spell == SPELL_PLANE_SHIFT)
                    ok = Cast_Plane_Shift(player);
                if (spell == SPELL_RESURRECTION)
                    ok = Cast_Resurrection(player);
                if (spell == SPELL_INCARNATION)
                    ok = Cast_Incarnation(player);
                if (spell == SPELL_GREAT_UNSUMMONING)
                    ok = Cast_Great_Unsummoning(player);
                if (spell == SPELL_DEATH_WISH)
                    ok = Cast_Death_Wish(player);
                if (spell == SPELL_BLACK_WIND)
                    ok = Cast_Black_Wind(player);
                if (spell == SPELL_LYCANTHROPY)
                    ok = Cast_Lycanthropy(player);
                if (spell == SPELL_SUMMON_HERO)
                    ok = Cast_Summon_Hero_Or_Champion(player, HERO_KIND_ORDINARY);
                if (spell == SPELL_SUMMON_CHAMPION)
                    ok = Cast_Summon_Hero_Or_Champion(player, HERO_KIND_CHAMPION);
                break;
            case SPELL_TYPE_AGAINST_WIZARD:
            /* on another wizard: Spell Blast, Cruel Unminding, Drain Power, Subversion */
            case SPELL_TYPE_VARIABLE_AGAINST_WIZARD:
                if (player == PLAYER_HUMAN) {
                    target = 0;  /* first: 1 if any wizard met still has a fortress */
                    for (i = 1; i < num_players; i++) {
                        if (wizard_records[PLAYER_HUMAN].contacted[i] == 1 && wizard_fortresses[i].active == 1)
                            target = 1;
                    }
                    if (target == 1) {
                        ok = 1;
                        target = Run_Target_Wizard_Screen(spell);
                    } else {
                        ok = 0;
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_CONTACT, 1,
                            MESSAGE_RECORD_SIZE);
                        Far_String_Copy(spell_name, 0, spell_data + spell);
                        strcat(message_buffer, spell_name);
                        strcat(message_buffer, " spell has failed.");
                        Show_Warning(message_buffer);
                    }
                } else {
                    ok = AI_Pick_Wizard_Spell_Target(&target, spell, player);
                    if (ok == 1) {
                        switch (spell_data[spell].effect.w) {
                        /* Spell Blast: costs the mana the target has put into its spell, and ends it */
                        case WIZARD_EFFECT_SPELL_BLAST:
                            /* BUG: a computer wizard's Spell Blast costs it less than the target has put into its
                               spell, and may even give it mana, when the spell costs more overland than its cost in
                               spell_data: one that can also be cast in combat at a fifth of the cost, a Nature or
                               Life spell while Evil Omens is in play, or one cast with additional power (as a
                               computer wizard's Disenchant Area and True and Disjunction and True always are, at
                               triple cost). The cost is worked out from the spell's cost in spell_data, not from the
                               target's casting_cost, as the human player's is. Against a wizard whose books or
                               retorts make the spell cheaper it pays too much instead, as the human player does:
                               casting_cost_left starts at the reduced cost. */
                            blast_cost = spell_data[wizard_records[target].casting_spell].cost -
                                wizard_records[target].casting_cost_left;
                            if (wizard_records[player].mana >= blast_cost) {
                                if (target == 0)
                                    Show_Overland_Fizzle_Message(0, player, wizard_records[PLAYER_HUMAN].casting_spell,
                                        "Spell Blast");
                                wizard_records[player].mana -= blast_cost;
                                if (wizard_records[target].casting_spell != SPELL_SPELL_OF_RETURN) {
                                    wizard_records[target].casting_spell = SPELL_NONE;
                                    wizard_records[target].casting_cost_left = 0;
                                    wizard_records[target].casting_cost = 0;
                                } else  /* Spell of Return starts over */
                                    wizard_records[target].casting_cost_left =
                                        Calculate_Spell_Cost(target, SPELL_SPELL_OF_RETURN, 0);
                            }
                            break;
                        case WIZARD_EFFECT_CRUEL_UNMINDING:
                            Apply_Cruel_Unminding(target);
                            break;
                        case WIZARD_EFFECT_DRAIN_POWER:
                            Apply_Drain_Power(target);
                            break;
                        case WIZARD_EFFECT_SUBVERSION:
                            Apply_Subversion(target);
                            break;
                        }
                    }
                }
                break;
            case SPELL_TYPE_DISENCHANT:  /* Disenchant Area, Disenchant True: on a map square */
                if (player == PLAYER_HUMAN) {
                    valid = 0;
                    ok = 1;
                    Reset_Screen_Space();
                    Mark_Space(screen_space);
                    while (valid == 0 && ok == 1) {
                        ok = Pick_Spell_Target(TARGET_SQUARE, &target, &target_y, &target_plane,
                            &target_left, &target_top, spell_name);
                        if (ok == 1) {
                            valid = Square_Has_Dispel_Target(target, target_y, target_plane);
                            if (valid == 0) {
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_NOTHING_TO_DISPEL, 1, MESSAGE_RECORD_SIZE);
                                Show_Warning(message_buffer);
                            }
                        }
                    }
                } else
                    ok = AI_Pick_Square_Spell_Target(TARGET_SQUARE, &target, &target_y, &target_plane, spell, player);
                if (ok == 1) {
                    /* valid now: 1 if the human player sees the square, to show the animation */
                    valid = 0;
                    if (player == PLAYER_HUMAN)
                        valid = 1;
                    else {
                        for (i = 0; i < city_count && valid == 0; i++) {
                            if (city_list[i].x == target && city_list[i].y == target_y &&
                                city_list[i].plane == target_plane) {
                                if (city_list[i].owner == PLAYER_HUMAN ||
                                    (settings.enemy_spells == 1 && square_explored[city_list[i].plane]
                                    [city_list[i].y][city_list[i].x] &&
                                    wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
                                    ai_refresh_needed = 1;
                                    valid = 1;
                                    Reset_Screen_Space();
                                    Mark_Space(screen_space);
                                }
                            }
                        }
                    }
                    for (i = 0; i < unit_count && valid == 0; i++) {
                        if (unit_list[i].x == target && unit_list[i].y == target_y &&
                            unit_list[i].plane == target_plane) {
                            if (unit_list[i].owner == PLAYER_HUMAN ||
                                (Square_Is_Visible(unit_list[i].x, unit_list[i].y, unit_list[i].plane) &&
                                    settings.enemy_spells == 1 &&
                                    wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_DETECT_MAGIC] > 0)) {
                                valid = 1;
                                ai_refresh_needed = 1;
                                Reset_Screen_Space();
                                Mark_Space(screen_space);
                            }
                        }
                    }
                    if (valid == 1) {
                        ai_refresh_needed = 1;
                        Load_Spell_Sound(spell);
                        Load_Spell_Animation(spell);
                        Play_Overland_Spell_Animation(target, target_y, target_plane);
                        Redraw_And_Show_Main_Screen();
                        Undo_Space_To_Mark(screen_space);
                    }
                    /* the strength is the mana spent, doubled by Runemaster and tripled for Disenchant True */
                    if (wizard_records[player].runemaster > 0)
                        wizard_records[player].casting_cost *= 2;
                    if (spell == SPELL_DISENCHANT_TRUE)
                        wizard_records[player].casting_cost *= 3;
                    Apply_Overland_Disenchant_Area(target, target_y, target_plane, player,
                        wizard_records[player].casting_cost);
                }
                break;
            case SPELL_TYPE_DISJUNCTION:  /* Disjunction, Disjunction True: on another wizard's enchantment */
                if (player == PLAYER_HUMAN)
                    ok = Run_Disjunction_Screen(spell, player);
                else {
                    /* target: the wizard; target_y: its enchantment slot */
                    ok = AI_Pick_Enemy_Enchantment(&target, &target_y, spell, player);
                    if (ok == 1) {
                        if (wizard_records[player].runemaster > 0)
                            wizard_records[player].casting_cost *= 2;
                        if (spell == SPELL_DISJUNCTION_TRUE)
                            wizard_records[player].casting_cost *= 3;
                        tmp = Enchantment_To_Spell(target_y);
                        /* item holds the chance in 250 here */
                        item = Cost_Against_Dispel(spell_data[tmp].cost, target, spell_data[tmp].realm) +
                            wizard_records[player].casting_cost;
                        item = 250L * wizard_records[player].casting_cost / item;
                        if (Roll_Die(250) <= item) {
                            spells = (unsigned char far *)wizard_records[target].enchantments;
                            spells[spell_data[tmp].effect.w] = 0;
                            Show_Overland_Fizzle_Message(target, player, tmp, "Disjunction");
                        }
                    }
                }
                break;
            default:
                break;
            }
        }
    }
    if (ok == 1) {
        /* valid now: the last other wizard with Nature's Wrath, -1 none */
        valid = -1;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[GLOBAL_NATURES_WRATH] > 0 && i != player)
                valid = i;
        }
        if (valid >= 0 && (spell_data[spell].realm == REALM_CHAOS || spell_data[spell].realm == REALM_DEATH)) {
            ai_refresh_needed = 1;
            Apply_Natures_Wrath(player);
        }
    }
    wizard_records[player].casting_cost_left = 0;
    wizard_records[player].casting_cost = 0;
    wizard_records[player].casting_spell = SPELL_NONE;
}

/* Returns the spell (spell_data index) of an enchantment slot 0..23 of a wizard's enchantments. */
int far Enchantment_To_Spell(int slot)
{
    int spell;

    switch (slot) {
    case GLOBAL_ETERNAL_NIGHT: spell = SPELL_ETERNAL_NIGHT; break;
    case GLOBAL_EVIL_OMENS: spell = SPELL_EVIL_OMENS; break;
    case GLOBAL_ZOMBIE_MASTERY: spell = SPELL_ZOMBIE_MASTERY; break;
    case GLOBAL_AURA_OF_MAJESTY: spell = SPELL_AURA_OF_MAJESTY; break;
    case GLOBAL_WIND_MASTERY: spell = SPELL_WIND_MASTERY; break;
    case GLOBAL_SUPPRESS_MAGIC: spell = SPELL_SUPPRESS_MAGIC; break;
    case GLOBAL_TIME_STOP: spell = SPELL_TIME_STOP; break;
    case GLOBAL_NATURE_AWARENESS: spell = SPELL_NATURE_AWARENESS; break;
    case GLOBAL_NATURES_WRATH: spell = SPELL_NATURES_WRATH; break;
    case GLOBAL_HERB_MASTERY: spell = SPELL_HERB_MASTERY; break;
    case GLOBAL_CHAOS_SURGE: spell = SPELL_CHAOS_SURGE; break;
    case GLOBAL_DOOM_MASTERY: spell = SPELL_DOOM_MASTERY; break;
    case GLOBAL_GREAT_WASTING: spell = SPELL_GREAT_WASTING; break;
    case GLOBAL_METEOR_STORM: spell = SPELL_METEOR_STORM; break;
    case GLOBAL_ARMAGEDDON: spell = SPELL_ARMAGEDDON; break;
    case GLOBAL_TRANQUILITY: spell = SPELL_TRANQUILITY; break;
    case GLOBAL_LIFE_FORCE: spell = SPELL_LIFE_FORCE; break;
    case GLOBAL_CRUSADE: spell = SPELL_CRUSADE; break;
    case GLOBAL_JUST_CAUSE: spell = SPELL_JUST_CAUSE; break;
    case GLOBAL_HOLY_ARMS: spell = SPELL_HOLY_ARMS; break;
    case GLOBAL_PLANAR_SEAL: spell = SPELL_PLANAR_SEAL; break;
    case GLOBAL_CHARM_OF_LIFE: spell = SPELL_CHARM_OF_LIFE; break;
    case GLOBAL_DETECT_MAGIC: spell = SPELL_DETECT_MAGIC; break;
    case GLOBAL_AWARENESS: spell = SPELL_AWARENESS; break;
    }
    return spell;
}
