/* Casting a finished overland spell: its counters (Suppress Magic, Tranquility, Life Force), its
   effect by spell type, and dispelling (Disenchant Area, Disjunction) with the spells' costs against
   a dispel. */
#include "GLOBALS.H"

/* Returns the spell (spell_data index) of a city spell slot of city_spells, 0 if none: the city
   enchantment or curse whose effect is that slot; slots 9..13, one per realm, are all Spell Ward. */
int far City_Spell_To_Spell(int slot)
{
    int i, spell;

    spell = 0;
    if (slot >= 9 && slot <= 13)
        spell = 72;  /* Spell Ward */
    for (i = 1; i < 215 && spell == 0; i++) {
        if ((spell_data[i].type == 2 || spell_data[i].type == 3) && spell_data[i].effect.w == slot)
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
    /* LATENT BUG: only -1 is taken for no wizard, so the neutral player (5) has the Mastery and
       Archmage bytes of wizard_records[5] read; nothing but saving and loading touches them, so
       they stay 0. Fixed in CP 1.60 (W550FIX). */
    if (wizard != -1) {
        switch (realm) {
        case 2:
            if (wizard_records[wizard].chaos_mastery > 0)
                multiplier++;
            break;
        case 0:
            if (wizard_records[wizard].nature_mastery > 0)
                multiplier++;
            break;
        case 1:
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
    register int i;

    notices = 0;
    unit_picture = Append_LBX_Entry_To_Space("SpEcFx", 0x33, screen_space);
    city_picture = Append_LBX_Entry_To_Space("SpEcFx", 0x34, screen_space);
    /* set one by one: an initialized local array would be copied from the data segment */
    enchantment_spells[0] = 0x63;   /* Immolation */
    enchantment_spells[1] = 0x2c;   /* Guardian Wind */
    enchantment_spells[2] = 0xb3;   /* Berserk */
    enchantment_spells[3] = 0xa4;   /* Cloak of Fear */
    enchantment_spells[4] = 0xaf;   /* Black Channels */
    enchantment_spells[5] = 0xb5;   /* Wraith Form */
    enchantment_spells[6] = 0x1f;   /* Regeneration */
    enchantment_spells[7] = 0x10;   /* Path Finding */
    enchantment_spells[8] = 8;      /* Water Walking */
    enchantment_spells[9] = 2;      /* Resist Elements */
    enchantment_spells[10] = 0x15;  /* Elemental Armor */
    enchantment_spells[11] = 7;     /* Stone Skin */
    enchantment_spells[12] = 0x18;  /* Iron Skin */
    enchantment_spells[13] = 0x7b;  /* Endurance */
    enchantment_spells[14] = 0x36;  /* Spell Lock */
    enchantment_spells[15] = 0x3e;  /* Invisibility */
    enchantment_spells[16] = 0x3f;  /* Wind Walking */
    enchantment_spells[17] = 0x38;  /* Flight */
    enchantment_spells[18] = 0x29;  /* Resist Magic */
    enchantment_spells[19] = 0x45;  /* Magic Immunity */
    enchantment_spells[20] = 0x5e;  /* Flame Blade */
    enchantment_spells[21] = 0x56;  /* Eldritch Weapon */
    enchantment_spells[22] = 0x83;  /* True Sight */
    enchantment_spells[23] = 0x7c;  /* Holy Weapon */
    enchantment_spells[24] = 0x82;  /* Heroism */
    enchantment_spells[25] = 0x79;  /* Bless */
    enchantment_spells[26] = 0x8d;  /* Lionheart */
    enchantment_spells[27] = 4;     /* Giant Strength */
    enchantment_spells[28] = 0x8a;  /* Planar Travel */
    enchantment_spells[29] = 0x7e;  /* Holy Armor */
    enchantment_spells[30] = 0x90;  /* Righteousness */
    enchantment_spells[31] = 0x8f;  /* Invulnerability */

    for (i = 0; i < 30; i++) {
        if ((magic_nodes[i].flags & NODE_WARPED) > 0 && magic_nodes[i].x == x && magic_nodes[i].y == y &&
            magic_nodes[i].plane == plane) {
            chance = Cost_Against_Dispel(spell_data[186].cost, -1, 2) + strength;  /* Warp Node */
            chance = 250L * strength / chance;
            if (Roll_Die(250) <= chance)
                magic_nodes[i].flags = magic_nodes[i].flags ^ NODE_WARPED;
        }
    }

    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            city_spells = city_list[i].city_spells;
            for (slot = 0; slot < 26; slot++) {
                if (city_spells[slot] > 0 && city_spells[slot] != caster + 1) {
                    spell = City_Spell_To_Spell(slot);
                    chance = Cost_Against_Dispel(spell_data[spell].cost, city_spells[slot] - 1, spell_data[spell].realm) + strength;
                    chance = 250L * strength / chance;
                    if (Roll_Die(250) <= chance) {
                        city_spells[slot] = 0;
                        if (caster == 0 && notices < 5) {
                            if (notices < 4) {
                                Far_String_Copy(message_buffer, 0, spell_data + spell);
                                strcat(message_buffer, " has been dispelled.");
                            } else
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x12, 1, 0x96);
                            Show_Realm_Notice(160, notices * 25 + 40, 2, message_buffer, 0, city_picture, 0, 8, 0, 0, 0, 1, 0);
                            notices++;
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x == x && unit_list[i].y == y && unit_list[i].plane == plane) {
            if (unit_list[i].owner != caster) {
                if (unit_list[i].enchantments & ENCHANTMENT_SPELL_LOCK) {
                    /* Spell Lock: it alone can be dispelled, at a cost of 150 */
                    chance = Cost_Against_Dispel(150, unit_list[i].owner, 1) + strength;
                    chance = 250L * strength / chance;
                    if (Roll_Die(250) <= chance)
                        unit_list[i].enchantments = unit_list[i].enchantments ^ ENCHANTMENT_SPELL_LOCK;
                } else {
                    /* BUG: stops before bit 31, so Invulnerability is never dispelled; and as
                       enchantments is signed, the > 0 test below would miss that bit anyway. Fixed
                       in CP 1.60 (W444FIX). */
                    for (slot = 0; slot < 31; slot++) {
                        bit = 1L << slot;
                        if ((unit_list[i].enchantments & bit) > 0) {
                            chance = Cost_Against_Dispel(spell_data[enchantment_spells[slot]].cost * 5, unit_list[i].owner, spell_data[enchantment_spells[slot]].realm) + strength;
                            chance = 250L * strength / chance;
                            if (Roll_Die(250) <= chance) {
                                unit_list[i].enchantments = unit_list[i].enchantments ^ bit;
                                if (caster == 0 && notices < 5) {
                                    if (notices < 4) {
                                        Far_String_Copy(message_buffer, 0, spell_data + enchantment_spells[slot]);
                                        strcat(message_buffer, " has been dispelled.");
                                    } else
                                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x13, 1, 0x96);
                                    Show_Realm_Notice(160, notices * 25 + 40, 2, message_buffer, 0, unit_picture, 4, 8, 0, 0, 0, 1, 0);
                                    notices++;
                                }
                            }
                        }
                    }
                }
            } else if (unit_list[i].mutations & (MUTATION_STASIS_FIRST_TURN | MUTATION_STASIS)) {
                chance = Cost_Against_Dispel(spell_data[68].cost, unit_list[i].owner, spell_data[68].realm) + strength;  /* Stasis */
                chance = 250L * strength / chance;
                if (Roll_Die(250) <= chance) {
                    /* BUG: tests mutations == MUTATION_STASIS_FIRST_TURN, not & it: a unit in its first turn
                       of Stasis that also has magic weapons, Chaos Channels or is undead gets MUTATION_STASIS
                       set as well, and stays in Stasis. */
                    unit_list[i].mutations = unit_list[i].mutations == MUTATION_STASIS_FIRST_TURN ? unit_list[i].mutations ^ MUTATION_STASIS_FIRST_TURN : unit_list[i].mutations ^ MUTATION_STASIS;
                    if (caster == 0) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x14, 1, 0x96);
                        Show_Realm_Notice(160, notices * 25 + 40, 2, message_buffer, 0, unit_picture, 4, 8, 0, 0, 0, 1, 0);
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
        for (i = 0; i < 30; i++) {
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
    register int spell;

    if (player == 0)
        show_message = 1;
    else
        show_message = 0;
    ok = 1;
    ai_refresh_needed = 0;
    spell = wizard_records[player].casting_spell;
    if (spell == 0)
        return 0;
    Far_String_Copy(spell_name, 0, spell_data + spell);

    /* each counter's chance in 250 is 125000 / (cost + 500): 250 * 500 / (500 + cost) */
    for (i = 0; i < num_players && ok == 1; i++) {
        if (wizard_records[i].enchantments[5] > 0 && i != player) {  /* Suppress Magic */
            tmp = Cost_Against_Dispel(wizard_records[player].casting_cost, player, spell_data[spell].realm) + 500;
            tmp = 125000L / tmp;
            if (Roll_Die(250) <= tmp) {
                Show_Overland_Fizzle_Message(player, i, spell, "Suppress Magic");
                ok = 0;
            }
        }
    }
    if (spell_data[spell].realm == 2 && ok == 1) {  /* Chaos */
        for (i = 0; i < num_players && ok == 1; i++) {
            if (wizard_records[i].enchantments[15] > 0 && i != player) {  /* Tranquility */
                tmp = Cost_Against_Dispel(wizard_records[player].casting_cost, player, spell_data[spell].realm) + 500;
                tmp = 125000L / tmp;
                if (Roll_Die(250) <= tmp) {
                    Show_Overland_Fizzle_Message(player, i, spell, "Tranquility");
                    ok = 0;
                }
            }
        }
    }
    if (spell_data[spell].realm == 4 && ok == 1) {  /* Death */
        for (i = 0; i < num_players && ok == 1; i++) {
            if (wizard_records[i].enchantments[16] > 0 && i != player) {  /* Life Force */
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
        if (spell == 0xd5) {  /* Spell of Mastery */
            End_Game_By_Spell_Of_Mastery(player);
            ai_refresh_needed = 1;
        } else {
            switch (spell_data[spell].type) {
            case 0:  /* summoning: the unit appears at the Summoning Circle, if there is room for it */
                if (unit_count < 980 && (player == 0 || unit_count < 950)) {
                    if (spell == 0x2b) {  /* Floating Island */
                        ai_refresh_needed = 1;
                        Cast_Floating_Island(player);
                    } else {
                        Add_Unit(spell_data[spell].effect.w, player, wizard_records[player].summoning_circle_x, wizard_records[player].summoning_circle_y, wizard_records[player].summoning_circle_plane, -1);
                        Make_Room_In_Group(unit_count - 1);
                    }
                    valid = (spell - 1) % 40;  /* the spell's rarity, 0 Common .. 3 Very Rare */
                    valid = valid / 10;
                    if (spell != 0x2b && (player == 0 || (enemy_spells == 1 && wizard_records[0].contacted[player] == 1 && wizard_records[0].enchantments[22] > 0))) {  /* Detect Magic */
                        Run_Summoning_Screen(spell_data[spell].effect.w, valid, player);
                        ai_refresh_needed = 1;
                    }
                    /* BUG: when Floating Island's square pick is cancelled or finds none, no unit is added, yet
                       the last unit in unit_list, anyone's, gets its moves back and, for the human player,
                       the map view jumps to it. */
                    unit_list[unit_count - 1].finished = 0;
                    unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
                    if (player == 0) {
                        map_focus_x = unit_list[unit_count - 1].x;
                        map_focus_y = unit_list[unit_count - 1].y;
                        map_plane = unit_list[unit_count - 1].plane;
                        Select_Group_Of_Unit();  /* passes no unit: see the BUG there */
                    }
                    ok = 1;
                } else {
                    if (player == 0) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x15, 1, 0x96);
                        Show_Warning(message_buffer);
                    }
                    ok = 0;
                }
                break;
            case 4:  /* Ice Storm, Fire Storm: strikes an enemy group */
                /* BUG: the computer's picker gives the group's square, x in target, but target is used
                   below as a unit index: the computer's storm strikes the group of the unit numbered x.
                   Fixed in CP 1.60 (W468FIX). */
                ok = player == 0 ? Pick_Spell_Target(3, &target, &target_y, &target_plane, &target_left, &target_top, spell_name)
                                 : AI_Pick_Square_Spell_Target(3, &target, &target_y, &target_plane, spell, player);
                if (ok == 1) {
                    for (i = 0; i < city_count; i++) {
                        if (city_list[i].x == unit_list[target].x && city_list[i].y == unit_list[target].y && city_list[i].plane == unit_list[target].plane)
                            ok = Spell_Passes_City_Defenses(spell, i, player, show_message);
                    }
                }
                if (ok == 1) {
                    if (player == 0 || unit_list[target].owner == 0 ||
                        (Square_Is_Visible(unit_list[target].x, unit_list[target].y, unit_list[target].plane) && enemy_spells == 1)) {
                        ai_refresh_needed = 1;
                        Reset_Screen_Space();
                        Load_Spell_Animation(spell);
                        Load_Spell_Sound(spell);
                        Play_Overland_Spell_Animation(unit_list[target].x, unit_list[target].y, unit_list[target].plane);
                        Redraw_And_Show_Main_Screen();
                    }
                    Change_Relations(-3, player, unit_list[target].owner, 8, 0, target);
                    Strike_Group_With_Spell(target, spell);
                }
                break;
            case 1:   /* unit enchantment */
            case 15:  /* unit enchantment for normal units only */
                if (player == 0) {
                    /* the human player picks a friendly unit until one may take the spell, or cancels */
                    valid = 0;
                    ok = 1;
                    while (valid == 0 && ok == 1) {
                        valid = 1;
                        ok = Pick_Spell_Target(0, &target, &target_y, &target_plane, &target_left, &target_top, spell_name);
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
                            if (spell == 7 && (unit_list[target].enchantments & ENCHANTMENT_IRON_SKIN)) {  /* Stone Skin */
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x16, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 2 && (unit_list[target].enchantments & ENCHANTMENT_ELEMENTAL_ARMOR)) {  /* Resist Elements */
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x17, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            /* BUG: tests Wraith Form where, like the two tests above, the stronger spell, Magic
                               Immunity (bit 19), is meant: Resist Magic cannot be cast on a unit with Wraith
                               Form, but can be on one that already has Magic Immunity. Fixed in
                               CP 1.60 (W525FIX). */
                            if (spell == 0x29 && (unit_list[target].enchantments & ENCHANTMENT_WRAITH_FORM)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x18, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            /* Chaos Channels (0x5D) is a special spell (type 5), which never comes here */
                            if ((spell_data[spell].type == 0xf || spell == 0x5d) && !Unit_Not_Fantastic_Or_Undead(target)) {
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
                            if (spell == 0x63 && (unit_types[unit_list[target].unit_type].spell_abilities & ABILITY_IMMOLATION)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0xa4 && (unit_types[unit_list[target].unit_type].spell_abilities & ABILITY_CAUSE_FEAR_SPELL)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0x83 && (unit_types[unit_list[target].unit_type].immunities & ABILITY_ILLUSIONS_IMMUNITY)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0x45 && (unit_types[unit_list[target].unit_type].immunities & ABILITY_MAGIC_IMMUNITY)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0x8a && (unit_types[unit_list[target].unit_type].abilities & ABILITY_PLANE_SHIFT)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0x3e && (unit_types[unit_list[target].unit_type].abilities & ABILITY_INVISIBILITY)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0xb5 && (unit_types[unit_list[target].unit_type].abilities & ABILITY_NON_CORPOREAL)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0x3f && (unit_types[unit_list[target].unit_type].abilities & ABILITY_WIND_WALKING)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (spell == 0x1f && (unit_types[unit_list[target].unit_type].abilities & ABILITY_REGENERATION)) {
                                valid = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            /* Black Channels: normal units and undead only */
                            if (spell == 0xaf && !Unit_Not_Fantastic_Or_Undead(target) && (unit_list[target].mutations & MUTATION_UNDEAD) == 0) {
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
                    ok = AI_Pick_Unit_Spell_Target(0, &target, spell, player);
                if (ok == 1) {
                    if (player == 0) {
                        Reset_Screen_Space();
                        Load_Spell_Sound(spell);
                        Load_Spell_Animation(spell);
                        Play_Overland_Spell_Animation(unit_list[target].x, unit_list[target].y, unit_list[target].plane);
                        Redraw_And_Show_Main_Screen();
                    }
                    unit_list[target].enchantments = unit_list[target].enchantments | spell_data[spell].effect.l;
                    if (spell == 0x82)  /* Heroism */
                        unit_list[target].level = Calc_Unit_Level(target);
                    if (spell == 0xaf)  /* Black Channels makes the unit undead */
                        unit_list[target].mutations = unit_list[target].mutations | MUTATION_UNDEAD;
                }
                break;
            case 2:  /* city enchantment, on a friendly city */
                if (player == 0) {
                    valid = 0;
                    ok = 1;
                    while (valid == 0 && ok == 1) {
                        valid = 1;
                        ok = Pick_Spell_Target(5, &target, &target_y, &target_plane, &target_left, &target_top, spell_name);
                        if (ok == 1) {
                            if (spell == 0xcb) {  /* Summoning Circle: not where it already is */
                                if (city_list[target].x == wizard_records[0].summoning_circle_x && city_list[target].y == wizard_records[0].summoning_circle_y &&
                                    city_list[target].plane == wizard_records[0].summoning_circle_plane) {
                                    valid = 0;
                                    Redraw_And_Show_Main_Screen();
                                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x19, 1, 0x96);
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
                    ok = AI_Pick_City_Spell_Target(5, &target, spell, player);
                if (ok == 1) {
                    if (player == 0 || city_list[target].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y][city_list[target].x] && wizard_records[0].enchantments[22] > 0)) {
                        ai_refresh_needed = 1;
                        Open_City_Spell_View(target, spell, player);
                    }
                    if (spell == 0xcb) {
                        wizard_records[player].summoning_circle_x = city_list[target].x;
                        wizard_records[player].summoning_circle_y = city_list[target].y;
                        wizard_records[player].summoning_circle_plane = city_list[target].plane;
                    } else {
                        spells = city_list[target].city_spells;
                        tmp = spell_data[spell].effect.w;  /* via tmp, as the bytes need */
                        spells[tmp] = player + 1;
                    }
                    if (player == 0 || city_list[target].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y][city_list[target].x] && wizard_records[0].enchantments[22] > 0))
                        Run_City_Spell_View(target, spell, player);
                    if (player == 0 && spell == 0xc)  /* Nature's Eye */
                        Explore_Scouting_Range(city_list[target].x, city_list[target].y, city_list[target].plane, 5);
                    if (spell == 0x9b)  /* Consecration */
                        Apply_Consecration(target);
                }
                break;
            case 11:  /* Enchant Item, Create Artifact: adds the item designed in its scratch record */
                if (player == 0) {
                    Run_Summoning_Screen(-1, 3, player);
                    item = Add_New_Item(0x89);
                    Hero_Items_Place_New_Items(1, &item);
                } else {
                    item = Add_New_Item(0x88 - player);
                    Give_Items_To_Player(player, 1, &item);
                }
                cur_screen = 5;
                ok = 1;
                break;
            case 3:  /* city curse, on an enemy city */
                if (player == 0) {
                    valid = 0;
                    ok = 1;
                    while (valid == 0 && ok == 1) {
                        ok = Pick_Spell_Target(6, &target, &target_y, &target_plane, &target_left, &target_top, spell_name);
                        if (ok == 1) {
                            spells = city_list[target].city_spells;
                            if (spells[spell_data[spell].effect.w] > 0) {
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "That city already has ");
                                strcat(message_buffer, spell_name);
                                strcat(message_buffer, " cast on it");
                                Show_Warning(message_buffer);
                            } else if (spell == 0xb7 && city_list[target].owner < num_players && wizard_records[city_list[target].owner].spell_books[4] > 0) {
                                /* Evil Presence: not on a city of a wizard with Death books */
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1a, 1, 0x96);
                                Show_Warning(message_buffer);
                            } else
                                valid = 1;
                        }
                    }
                } else
                    ok = AI_Pick_City_Spell_Target(6, &target, spell, player);
                if (ok == 1)
                    ok = Spell_Passes_City_Defenses(spell, target, player, show_message);
                if (ok == 1) {
                    if (player == 0 || city_list[target].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y][city_list[target].x] && wizard_records[0].enchantments[22] > 0)) {
                        ai_refresh_needed = 1;
                        Reset_Screen_Space();
                        Mark_Space(screen_space);
                        Open_City_Spell_View(target, spell, player);
                    }
                    spells = city_list[target].city_spells;
                    tmp = spell_data[spell].effect.w;
                    spells[tmp] = player + 1;
                    if (player == 0 || city_list[target].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[target].plane][city_list[target].y][city_list[target].x] && wizard_records[0].enchantments[22] > 0))
                        Run_City_Spell_View(target, spell, player);
                }
                /* BUG: outside the ok test: when the human player cancels the pick (target -1) or the
                   computer finds no city (target unset), a curse still reads city_list[target].owner and
                   may lower that stray wizard's relations toward the caster. */
                City_Attack_Spell_Relations(player, spell, target);
                break;
            case 9:  /* global enchantment */
                ai_refresh_needed = 1;
                Run_Global_Spell_Screen(player, spell);
                ok = 1;
                spells = (unsigned char far *)wizard_records[player].enchantments;
                tmp = spell_data[spell].effect.w;
                spells[tmp] = player + 1;
                if (spell == 0x50)  /* Time Stop */
                    time_stop_player = player + 1;
                if (spell == 0x22)  /* Nature Awareness */
                    Cast_Nature_Awareness(player);
                if (spell == 0x9a)  /* Holy Arms */
                    Remove_Holy_Weapon_Enchantments(player);
                if (spell == 0x9e) {  /* Crusade: the wizard's units go up a level */
                    for (i = 0; i < unit_count; i++) {
                        if (unit_list[i].owner == player)
                            unit_list[i].level = Calc_Unit_Level(i);
                    }
                }
                if (spell == 0xd1)  /* Awareness */
                    Awareness_Reveal_Cities(player);
                Enchantment_Spell_Relations(player, spell, 1);
                break;
            case 5:  /* special spell: its own routine casts it */
                ai_refresh_needed = 1;
                if (spell == 0xd6)
                    Cast_Spell_Of_Return(player);
                if (spell == 0x55)
                    ok = Cast_Corruption(player);
                if (spell == 0xa)
                    ok = Cast_Earth_Lore(player);
                if (spell == 0xf)
                    ok = Cast_Change_Terrain(player);
                if (spell == 0x44)
                    ok = Cast_Stasis(player);
                if (spell == 0x13)
                    ok = Cast_Natures_Cures(player);
                if (spell == 0x1c)
                    ok = Cast_Move_Fortress(player);
                if (spell == 0x12)
                    ok = Cast_Transmute(player);
                if (spell == 3)
                    ok = Cast_Wall_Of_Stone(player);
                if (spell == 0x1a)
                    ok = Cast_Earthquake(player);
                if (spell == 0x2f)
                    ok = Cast_Word_Of_Recall(player);
                if (spell == 0x37)
                    ok = Cast_Enchant_Road(player);
                if (spell == 0x48)
                    ok = Cast_Spell_Ward(player);
                if (spell == 0x4c)
                    ok = Cast_Spell_Binding(player);
                if (spell == 0x5d)
                    ok = Cast_Chaos_Channels(player);
                if (spell == 0xba)
                    ok = Cast_Warp_Node(player);
                if (spell == 0x62)
                    ok = Cast_Raise_Volcano(player);
                if (spell == 0x77)
                    ok = Cast_Call_The_Void(player);
                if (spell == 0x84)
                    ok = Cast_Plane_Shift(player);
                if (spell == 0x85)
                    ok = Cast_Resurrection(player);
                if (spell == 0x8e)
                    ok = Cast_Incarnation(player);
                if (spell == 0x4b)
                    ok = Cast_Great_Unsummoning(player);
                if (spell == 0xc7)
                    ok = Cast_Death_Wish(player);
                if (spell == 0xbb)
                    ok = Cast_Black_Wind(player);
                if (spell == 0xad)
                    ok = Cast_Lycanthropy(player);
                if (spell == 0xd0)  /* Summon Hero */
                    ok = Cast_Summon_Hero_Or_Champion(player, 1);
                if (spell == 0xd4)  /* Summon Champion */
                    ok = Cast_Summon_Hero_Or_Champion(player, 2);
                break;
            case 6:
            case 17:  /* on another wizard: Spell Blast, Cruel Unminding, Drain Power, Subversion */
                if (player == 0) {
                    target = 0;  /* first: 1 if any wizard met still has a fortress */
                    for (i = 1; i < num_players; i++) {
                        if (wizard_records[0].contacted[i] == 1 && wizard_fortresses[i].active == 1)
                            target = 1;
                    }
                    if (target == 1) {
                        ok = 1;
                        target = Run_Target_Wizard_Screen(spell);
                    } else {
                        ok = 0;
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1b, 1, 0x96);
                        Far_String_Copy(spell_name, 0, spell_data + spell);
                        strcat(message_buffer, spell_name);
                        strcat(message_buffer, " spell has failed.");
                        Show_Warning(message_buffer);
                    }
                } else {
                    ok = AI_Pick_Wizard_Spell_Target(&target, spell, player);
                    if (ok == 1) {
                        switch (spell_data[spell].effect.w) {
                        case 0:  /* Spell Blast: costs the mana the target has put into its spell, and ends it */
                            blast_cost = spell_data[wizard_records[target].casting_spell].cost - wizard_records[target].casting_cost_left;
                            if (wizard_records[player].mana >= blast_cost) {
                                if (target == 0)
                                    Show_Overland_Fizzle_Message(0, player, wizard_records[0].casting_spell, "Spell Blast");
                                wizard_records[player].mana -= blast_cost;
                                if (wizard_records[target].casting_spell != 0xd6) {
                                    wizard_records[target].casting_spell = 0;
                                    wizard_records[target].casting_cost_left = 0;
                                    wizard_records[target].casting_cost = 0;
                                } else  /* Spell of Return starts over */
                                    wizard_records[target].casting_cost_left = Calculate_Spell_Cost(target, 0xd6, 0);
                            }
                            break;
                        case 1:
                            Apply_Cruel_Unminding(target);
                            break;
                        case 2:
                            Apply_Drain_Power(target);
                            break;
                        case 3:
                            Apply_Subversion(target);
                            break;
                        }
                    }
                }
                break;
            case 19:  /* Disenchant Area, Disenchant True: on a map square */
                if (player == 0) {
                    valid = 0;
                    ok = 1;
                    Reset_Screen_Space();
                    Mark_Space(screen_space);
                    while (valid == 0 && ok == 1) {
                        ok = Pick_Spell_Target(4, &target, &target_y, &target_plane, &target_left, &target_top, spell_name);
                        if (ok == 1) {
                            valid = Square_Has_Dispel_Target(target, target_y, target_plane);
                            if (valid == 0) {
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1c, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                        }
                    }
                } else
                    ok = AI_Pick_Square_Spell_Target(4, &target, &target_y, &target_plane, spell, player);
                if (ok == 1) {
                    /* valid now: 1 if the human player sees the square, to show the animation */
                    valid = 0;
                    if (player == 0)
                        valid = 1;
                    else {
                        for (i = 0; i < city_count && valid == 0; i++) {
                            if (city_list[i].x == target && city_list[i].y == target_y && city_list[i].plane == target_plane) {
                                if (city_list[i].owner == 0 ||
                                    (enemy_spells == 1 && square_explored[city_list[i].plane][city_list[i].y][city_list[i].x] && wizard_records[0].enchantments[22] > 0)) {
                                    ai_refresh_needed = 1;
                                    valid = 1;
                                    Reset_Screen_Space();
                                    Mark_Space(screen_space);
                                }
                            }
                        }
                    }
                    for (i = 0; i < unit_count && valid == 0; i++) {
                        if (unit_list[i].x == target && unit_list[i].y == target_y && unit_list[i].plane == target_plane) {
                            if (unit_list[i].owner == 0 ||
                                (Square_Is_Visible(unit_list[i].x, unit_list[i].y, unit_list[i].plane) && enemy_spells == 1 &&
                                 wizard_records[0].enchantments[22] > 0)) {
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
                    if (spell == 0x34)
                        wizard_records[player].casting_cost *= 3;
                    Apply_Overland_Disenchant_Area(target, target_y, target_plane, player, wizard_records[player].casting_cost);
                }
                break;
            case 20:  /* Disjunction, Disjunction True: on another wizard's enchantment */
                if (player == 0)
                    ok = Run_Disjunction_Screen(spell, player);
                else {
                    /* target: the wizard; target_y: its enchantment slot */
                    ok = AI_Pick_Enemy_Enchantment(&target, &target_y, spell, player);
                    if (ok == 1) {
                        if (wizard_records[player].runemaster > 0)
                            wizard_records[player].casting_cost *= 2;
                        if (spell == 0x3d)
                            wizard_records[player].casting_cost *= 3;
                        tmp = Enchantment_To_Spell(target_y);
                        /* item holds the chance in 250 here */
                        item = Cost_Against_Dispel(spell_data[tmp].cost, target, spell_data[tmp].realm) + wizard_records[player].casting_cost;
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
            if (wizard_records[i].enchantments[8] > 0 && i != player)
                valid = i;
        }
        if (valid >= 0 && (spell_data[spell].realm == 2 || spell_data[spell].realm == 4)) {
            ai_refresh_needed = 1;
            Apply_Natures_Wrath(player);
        }
    }
    wizard_records[player].casting_cost_left = 0;
    wizard_records[player].casting_cost = 0;
    wizard_records[player].casting_spell = 0;
}

/* Returns the spell (spell_data index) of an enchantment slot 0..23 of a wizard's enchantments. */
int far Enchantment_To_Spell(int slot)
{
    int spell;

    switch (slot) {
    case 0: spell = 197; break;   /* Eternal Night */
    case 1: spell = 198; break;   /* Evil Omens */
    case 2: spell = 188; break;   /* Zombie Mastery */
    case 3: spell = 59; break;    /* Aura of Majesty */
    case 4: spell = 57; break;    /* Wind Mastery */
    case 5: spell = 79; break;    /* Suppress Magic */
    case 6: spell = 80; break;    /* Time Stop */
    case 7: spell = 34; break;    /* Nature Awareness */
    case 8: spell = 40; break;    /* Nature's Wrath */
    case 9: spell = 38; break;    /* Herb Mastery */
    case 10: spell = 116; break;  /* Chaos Surge */
    case 11: spell = 117; break;  /* Doom Mastery */
    case 12: spell = 114; break;  /* Great Wasting */
    case 13: spell = 113; break;  /* Meteor Storm */
    case 14: spell = 120; break;  /* Armageddon */
    case 15: spell = 157; break;  /* Tranquility */
    case 16: spell = 156; break;  /* Life Force */
    case 17: spell = 158; break;  /* Crusade */
    case 18: spell = 127; break;  /* Just Cause */
    case 19: spell = 154; break;  /* Holy Arms */
    case 20: spell = 135; break;  /* Planar Seal */
    case 21: spell = 160; break;  /* Charm of Life */
    case 22: spell = 206; break;  /* Detect Magic */
    case 23: spell = 209; break;  /* Awareness */
    }
    return spell;
}


