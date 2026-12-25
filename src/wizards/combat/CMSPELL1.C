/*
 * Combat spells that dispel, that strike every enemy, and that raise the dead, and the animation of a
 * spell being cast.
 */
#include "GLOBALS.H"

/*
 * Disenchant Area in combat: rolls against strength to dispel the enemy's combat-wide enchantments, other
 * wizards' Magic Vortexes and city spells here, and Warp Node on the caster's node here, then dispels at
 * every unit's square.
 * caster is a battle_units index, or CASTER_WIZARD + the wizard's index.
 * Changed in CP 1.60 (W741FIX): it also dispels the neutral player's combat enchantments, and a
 * Warp Node is handled first and announced when dispelled.
 */
void far Apply_Disenchant_Area(int caster, int strength)
{
    int k;          /* 1 when the enemy defends (its combat_wide_enchantments are the odd ones);
                       then the city spell */
    int unit;
    int spell;
    unsigned char far *city_spells;
    int notices;    /* spells announced so far */
    int picture;
    int side;
    int enemy;
    int wide_spells[15];    /* by pair of combat_wide_enchantments: the spell it comes from */
    int i;
    int chance;

    wide_spells[COMBAT_WIDE_TRUE_LIGHT / 2] = SPELL_TRUE_LIGHT;
    wide_spells[COMBAT_WIDE_DARKNESS / 2] = SPELL_DARKNESS;
    wide_spells[COMBAT_WIDE_WARP_REALITY / 2] = SPELL_WARP_REALITY;
    wide_spells[COMBAT_WIDE_BLACK_PRAYER / 2] = SPELL_BLACK_PRAYER;
    wide_spells[COMBAT_WIDE_WRACK / 2] = SPELL_WRACK;
    wide_spells[COMBAT_WIDE_METAL_FIRES / 2] = SPELL_METAL_FIRES;
    wide_spells[COMBAT_WIDE_PRAYER / 2] = SPELL_PRAYER;
    wide_spells[COMBAT_WIDE_HIGH_PRAYER / 2] = SPELL_HIGH_PRAYER;
    wide_spells[COMBAT_WIDE_TERROR / 2] = SPELL_TERROR;
    wide_spells[COMBAT_WIDE_CALL_LIGHTNING / 2] = SPELL_CALL_LIGHTNING;
    wide_spells[COMBAT_WIDE_COUNTER_MAGIC / 2] = SPELL_COUNTER_MAGIC;
    wide_spells[COMBAT_WIDE_MASS_INVISIBILITY / 2] = SPELL_MASS_INVISIBILITY;
    wide_spells[COMBAT_WIDE_ENTANGLE / 2] = SPELL_ENTANGLE;
    wide_spells[COMBAT_WIDE_MANA_LEAK / 2] = SPELL_MANA_LEAK;
    wide_spells[COMBAT_WIDE_BLUR / 2] = SPELL_BLUR;
    /* BUG: a hero's Disenchant Area may dispel its own side's spells and spare the enemy's. For a
       unit caster the side is read as battle_units[i].owner, with i not yet set, instead of
       battle_units[caster].owner: i, kept in a register, still holds Apply_Combat_Spell's unit, NOT_A_UNIT
       for a spell with no target, so the byte is read from far past the end of battle_units.
       Fixed in CP 1.60 (IW103). */
    side = caster > CASTER_WIZARD - 1 ? caster - CASTER_WIZARD : battle_units[i].owner;
    notices = 0;
    Copy_Shown_Page_To_Back_Page();
    if (side == combat_attacker) {
        k = 1;
        enemy = combat_defender;
    } else {
        k = 0;
        enemy = combat_attacker;
    }

    if (enemy != PLAYER_NEUTRAL) {   /* the neutral player casts none */
        /* BUG: Disenchant Area may announce that Darkness or True Light has been dispelled when it
           comes from Eternal Night, or from the city's Cloud of Shadow or Heavenly Light, and it is
           back the next turn: Calc_Combat_Bonuses sets it again while its source lasts. If the
           city's spell is dispelled, below, its Darkness or True Light lasts the battle all the same
           unless it is dispelled here too. */
        for (i = 0; i < NUM_COMBAT_WIDE; i += 2) {
            if (combat_wide_enchantments[i + k] > 0) {
                spell = wide_spells[i / 2];
                chance = Cost_Against_Dispel(spell_data[spell].cost, enemy, spell_data[spell].realm) + strength;
                chance = 250L * strength / chance;
                if (Roll_Die(250) <= chance) {
                    if (i == COMBAT_WIDE_MASS_INVISIBILITY) {  /* the enemy's units lose Invisibility */
                        for (unit = 0; unit < num_battle_units; unit++) {
                            if (battle_units[unit].owner == enemy) {
                                battle_units[unit].combat_enchantments =
                                    battle_units[unit].combat_enchantments ^ ENCHANTMENT_INVISIBILITY;
                            }
                        }
                    }
                    combat_wide_enchantments[i + k] = 0;
                    Mark_Space(screen_space);
                    picture = Append_LBX_Entry_To_Space("SPECFX", 52, screen_space);
                    if (notices < 5) {
                        if (notices < 4) {
                            Far_String_Copy(message_buffer, 0, spell_data[spell].name);
                            strcat(message_buffer, " has been dispelled.");
                        } else {
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                TEXT_COMBAT_GLOBALS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                        }
                        Show_Realm_Notice(160, notices * 25 + 40, NOTICE_BROWN, message_buffer, 0, picture,
                            0, 8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                        notices++;
                    }
                    Undo_Space_To_Mark(screen_space);
                }
            }
        }
    }

    /* Warp Node on the caster's own node where the battle is */
    for (i = 0; i < NUM_NODES; i++) {
        if ((magic_nodes[i].flags & NODE_WARPED) > 0 && magic_nodes[i].owner == side &&
            magic_nodes[i].x == combat_x && magic_nodes[i].y == combat_y &&
            magic_nodes[i].plane == combat_plane) {
            chance = Cost_Against_Dispel(spell_data[SPELL_WARP_NODE].cost, PLAYER_NONE,
                spell_data[SPELL_WARP_NODE].realm) + strength;
            chance = 250L * strength / chance;
            if (Roll_Die(250) <= chance) {
                magic_nodes[i].flags = magic_nodes[i].flags ^ NODE_WARPED;
            }
        }
    }

    /* the Magic Vortexes of other wizards */
    for (i = 0; i < num_vortexes; i++) {
        if (vortexes[i].owner != side) {
            chance = Cost_Against_Dispel(spell_data[SPELL_MAGIC_VORTEX].cost, vortexes[i].owner,
                spell_data[SPELL_MAGIC_VORTEX].realm) + strength;
            chance = 250L * strength / chance;
            if (Roll_Die(250) <= chance) {
                Far_Delete_Record(i, vortexes, sizeof(struct Combat_Vortex), num_vortexes);
                i--;
                num_vortexes--;
            }
        }
    }

    /* the city's spells cast by another wizard */
    city_spells = (unsigned char far *)combat_map->city_enchantments;
    /* BUG: Disenchant Area in a city with Nightshade may announce that None has been dispelled.
       Slot 25 of city_spells holds the city's count of Nightshade squares, not a spell: unless the
       count equals side + 1, it is rolled against as SPELL_NONE, which City_Spell_To_Spell gives for
       it, and on a success set to 0 and announced. Fixed in CP 1.60 (W742FIX). */
    for (k = 0; k < NUM_CITY_SPELLS; k++) {
        if (city_spells[k] > 0 && city_spells[k] != side + 1) {
            spell = City_Spell_To_Spell(k);
            chance = Cost_Against_Dispel(spell_data[spell].cost, city_spells[k] - 1,
                spell_data[spell].realm) + strength;
            chance = 250L * strength / chance;
            if (Roll_Die(250) <= chance) {
                city_spells[k] = 0;
                Mark_Space(screen_space);
                picture = Append_LBX_Entry_To_Space("specfx", 52, screen_space);
                if (spell == SPELL_WALL_OF_FIRE) {
                    combat_map->wall_of_fire = 0;
                }
                if (spell == SPELL_WALL_OF_DARKNESS) {
                    combat_map->wall_of_darkness = 0;
                }
                if (notices < 5) {
                    if (notices < 4) {
                        Far_String_Copy(message_buffer, 0, spell_data[spell].name);
                        strcat(message_buffer, " has been dispelled.");
                    } else {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                            TEXT_COMBAT_CITY_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                    }
                    Show_Realm_Notice(160, notices * 25 + 40, NOTICE_BROWN, message_buffer, 0, picture, 0,
                        8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                    notices++;
                }
                Undo_Space_To_Mark(screen_space);
            }
        }
    }

    notices = 0;
    /* BUG: Disenchant Area gets a second roll against a Magic Vortex that stands on a unit's square,
       and may dispel the caster's own there. Apply_Dispel_Magic, called for each unit's square, rolls
       against every vortex on the square whatever its owner, after the loop above has rolled against
       the other wizards' vortexes and spared the caster's. Fixed in CP 1.60 (W740FIX). */
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE) {
            Apply_Dispel_Magic(battle_units[i].x, battle_units[i].y, caster, strength, &notices);
        }
    }
}

/*
 * Dispel Magic at combat square (x, y): rolls against strength to dispel the Magic Vortexes there, the
 * enchantments, Haste and Confusion's change of sides on enemy units, and every curse on the caster's
 * own. caster is a battle_units index, or CASTER_WIZARD + the wizard's index; *notices counts the spells announced.
 * Changed in CP 1.60 (W431FIX): a curse on the caster's own unit is rolled against like any other
 * enchantment instead of always being dispelled.
 * Changed in CP 1.60 (W738FIX): an enchantment cast overland resists at its plain cost instead of
 * five times it, and resistance is taken from the unit's overland owner.
 */
void far Apply_Dispel_Magic(int x, int y, int caster, int strength, int *notices)
{
    int side;
    int i;
    int j;
    long mask;
    int bit;
    int chance;
    int enemy;
    int picture;
    int unit;

    Near_Allocate_Mark();
    enchantment_spells = Near_Allocate_Next(NUM_UNIT_ENCHANTMENTS * sizeof(int));
    combat_spell_spells = Near_Allocate_Next(0x1E);
    enchantment_spells[0] = SPELL_IMMOLATION;
    combat_spell_spells[0] = SPELL_VERTIGO;
    enchantment_spells[1] = SPELL_GUARDIAN_WIND;
    combat_spell_spells[1] = SPELL_CONFUSION;
    enchantment_spells[2] = SPELL_BERSERK;
    combat_spell_spells[2] = SPELL_NONE;
    enchantment_spells[3] = SPELL_CLOAK_OF_FEAR;
    combat_spell_spells[3] = SPELL_MIND_STORM;
    enchantment_spells[4] = SPELL_BLACK_CHANNELS;
    combat_spell_spells[4] = SPELL_SHATTER;
    enchantment_spells[5] = SPELL_WRAITH_FORM;
    combat_spell_spells[5] = SPELL_WEAKNESS;
    enchantment_spells[6] = SPELL_REGENERATION;
    combat_spell_spells[6] = SPELL_BLACK_SLEEP;
    enchantment_spells[7] = SPELL_PATH_FINDING;
    combat_spell_spells[7] = SPELL_WARP_CREATURE;
    enchantment_spells[8] = SPELL_WATER_WALKING;
    combat_spell_spells[8] = SPELL_WARP_CREATURE;
    enchantment_spells[9] = SPELL_RESIST_ELEMENTS;
    combat_spell_spells[9] = SPELL_WARP_CREATURE;
    enchantment_spells[10] = SPELL_ELEMENTAL_ARMOR;
    combat_spell_spells[10] = SPELL_NONE;
    enchantment_spells[11] = SPELL_STONE_SKIN;
    combat_spell_spells[11] = SPELL_HASTE;
    enchantment_spells[12] = SPELL_IRON_SKIN;
    combat_spell_spells[12] = SPELL_WEB;
    enchantment_spells[13] = SPELL_ENDURANCE;
    combat_spell_spells[13] = SPELL_CREATURE_BINDING;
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
    Copy_Shown_Page_To_Back_Page();

    /* BUG: a hero's Dispel Magic, or the one its Disenchant Area casts on each square, may dispel
       the enchantments of its own side's units and lift the curses on the enemy's. For a unit
       caster the side is read as battle_units[unit].owner, with unit not yet set, instead of
       battle_units[caster].owner: unit, kept in a register, still holds the caller's value there,
       Apply_Combat_Spell's spell (42 or 202, past the end of battle_units) or
       Apply_Disenchant_Area's last chance. Fixed in CP 1.60 (IW103). */
    side = caster > CASTER_WIZARD - 1 ? caster - CASTER_WIZARD : battle_units[unit].owner;
    enemy = side == combat_attacker ? combat_defender : combat_attacker;

    /* Magic Vortexes here, the caster's own too */
    for (i = 0; i < num_vortexes; i++) {
        if (vortexes[i].x == x && vortexes[i].y == y) {
            chance = Cost_Against_Dispel(spell_data[SPELL_MAGIC_VORTEX].cost, vortexes[i].owner,
                spell_data[SPELL_MAGIC_VORTEX].realm) + strength;
            chance = 250L * strength / chance;
            if (Roll_Die(250) <= chance) {
                Far_Delete_Record(i, vortexes, sizeof(struct Combat_Vortex), num_vortexes);
                i--;
                num_vortexes--;
            }
        }
    }

    /* BUG: Dispel Magic also dispels, and announces, the enchantments of units that have fallen or
       been recalled on the square, besides those of the unit fighting there. The loop tests each
       unit's x and y but not its status. Fixed in CP 1.60 (W655FIX). */
    for (unit = 0; unit < num_battle_units; unit++) {
        if (battle_units[unit].x != x) continue;
        if (battle_units[unit].y != y) continue;
        /* BUG: an enemy unit given Spell Lock in this battle has its enchantments dispelled as if it
           had no Spell Lock. The test reads only its lasting enchantments in unit_list, not
           battle_units[unit].combat_enchantments. Fixed in CP 1.60 (IW104, W326FIX). */
        if (battle_units[unit].owner != side) {
            /* an enemy unit: under Spell Lock only the Spell Lock can go, unannounced */
            if (unit_list[battle_units[unit].unit_idx].enchantments & ENCHANTMENT_SPELL_LOCK) {
                chance = Cost_Against_Dispel(150, battle_units[unit].owner,
                    spell_data[SPELL_SPELL_LOCK].realm) + strength;
                chance = 250L * strength / chance;
                if (Roll_Die(250) <= chance) {
                    unit_list[battle_units[unit].unit_idx].enchantments =
                        unit_list[battle_units[unit].unit_idx].enchantments ^ ENCHANTMENT_SPELL_LOCK;
                }
            } else {
                /* the unit's lasting enchantments, at five times their cost */
                /* BUG: Dispel Magic never dispels Invulnerability. j stops at 30, here and in the loop
                   below, though bit 31 and enchantment_spells[31] are Invulnerability's, and the signed
                   "> 0" tests would fail on that top bit anyway. Fixed in CP 1.60 (W261FIX). */
                for (j = 0; j < NUM_UNIT_ENCHANTMENTS - 1; j++) {
                    mask = 1L << j;
                    if ((unit_list[battle_units[unit].unit_idx].enchantments & mask) > 0) {
                        chance = Cost_Against_Dispel(spell_data[enchantment_spells[j]].cost * 5,
                            battle_units[unit].owner, spell_data[enchantment_spells[j]].realm) + strength;
                        chance = 250L * strength / chance;
                        if (Roll_Die(250) <= chance) {
                            unit_list[battle_units[unit].unit_idx].enchantments =
                                unit_list[battle_units[unit].unit_idx].enchantments ^ mask;
                            if (j == ENCHANTMENT_BIT_HEROISM) {
                                unit_list[battle_units[unit].unit_idx].level =
                                    Calc_Unit_Level(battle_units[unit].unit_idx);
                            }
                            if (j == ENCHANTMENT_BIT_FLIGHT) {  /* no longer flying */
                                battle_units[unit].movement_flags = battle_units[unit].movement_flags ^ ABILITY_FLYING;
                            }
                            if (*notices < 5) {
                                Mark_Space(screen_space);
                                picture = Append_LBX_Entry_To_Space("specfx", 51, screen_space);
                                if (*notices < 4) {
                                    Far_String_Copy(message_buffer, 0, spell_data[enchantment_spells[j]].name);
                                    strcat(message_buffer, " has been dispelled.");
                                } else {
                                    Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                        TEXT_UNIT_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                                }
                                Show_Realm_Notice(*notices * 10 + 160, *notices * 25 + 20, NOTICE_BROWN,
                                    message_buffer, 0, picture, 0, 8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                                *notices = *notices + 1;
                                Undo_Space_To_Mark(screen_space);
                            }
                        }
                    }
                }
                /* the enchantments cast on it in this battle, but not the Invisibility the enemy's Mass
                   Invisibility gives nor the Holy Weapon that Holy Arms gives */
                for (j = 0; j < NUM_UNIT_ENCHANTMENTS - 1; j++) {
                    mask = 1L << j;
                    if (enemy == combat_attacker) {
                        if (combat_wide_enchantments[COMBAT_WIDE_MASS_INVISIBILITY] > 0 &&
                            mask == ENCHANTMENT_INVISIBILITY)
                            continue;
                    } else {
                        if (combat_wide_enchantments[COMBAT_WIDE_MASS_INVISIBILITY + 1] > 0 &&
                            mask == ENCHANTMENT_INVISIBILITY)
                            continue;
                    }
                    /* BUG: while the caster has Holy Arms, Dispel Magic never dispels an enemy unit's Holy
                       Weapon, and while only the enemy has it, the Holy Weapon its Holy Arms gives may be
                       dispelled. The test reads the caster's wizard_records[side], not the unit owner's.
                       Fixed in CP 1.60 (IW105). */
                    if (mask == ENCHANTMENT_HOLY_WEAPON &&
                        wizard_records[side].enchantments[GLOBAL_HOLY_ARMS] > 0)
                        continue;
                    if ((long)(battle_units[unit].combat_enchantments & mask) > 0) {
                        chance =
                            Cost_Against_Dispel(spell_data[enchantment_spells[j]].cost, battle_units[unit].owner,
                                spell_data[enchantment_spells[j]].realm)
                                + strength;
                        chance = 250L * strength / chance;
                        if (Roll_Die(250) <= chance) {
                            Mark_Space(screen_space);
                            picture = Append_LBX_Entry_To_Space("specfx", 51, screen_space);
                            battle_units[unit].combat_enchantments = battle_units[unit].combat_enchantments ^ mask;
                            if (j == ENCHANTMENT_BIT_HEROISM) {
                                unit_list[battle_units[unit].unit_idx].level =
                                    Calc_Unit_Level(battle_units[unit].unit_idx);
                            }
                            if (j == ENCHANTMENT_BIT_FLIGHT) {
                                battle_units[unit].movement_flags = battle_units[unit].movement_flags ^ ABILITY_FLYING;
                            }
                            if (*notices < 5) {
                                if (*notices < 4) {
                                    Far_String_Copy(message_buffer, 0, spell_data[enchantment_spells[j]].name);
                                    strcat(message_buffer, " has been dispelled.");
                                } else {
                                    Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                        TEXT_UNIT_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                                }
                                Show_Realm_Notice(*notices * 10 + 160, *notices * 25 + 20, NOTICE_BROWN,
                                    message_buffer, 0, picture, 0, 8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                                *notices = *notices + 1;
                            }
                            Undo_Space_To_Mark(screen_space);
                        }
                    }
                }
            }
            /* Haste */
            if (battle_units[unit].combat_spells & COMBAT_SPELL_HASTE) {
                chance = Cost_Against_Dispel(spell_data[SPELL_HASTE].cost, battle_units[unit].owner,
                    spell_data[SPELL_HASTE].realm) + strength;
                chance = 250L * strength / chance;
                if (Roll_Die(250) <= chance) {
                    Mark_Space(screen_space);
                    picture = Append_LBX_Entry_To_Space("specfx", 51, screen_space);
                    battle_units[unit].combat_spells = battle_units[unit].combat_spells ^ COMBAT_SPELL_HASTE;
                    if (*notices < 5) {
                        if (*notices < 4) {
                            Far_String_Copy(message_buffer, 0, spell_data[SPELL_HASTE].name);
                            strcat(message_buffer, " has been dispelled.");
                        } else {
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                TEXT_UNIT_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                        }
                        Show_Realm_Notice(*notices * 10 + 160, *notices * 25 + 20, NOTICE_BROWN,
                            message_buffer, 0, picture, 0, 8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                        *notices = *notices + 1;
                    }
                    Undo_Space_To_Mark(screen_space);
                }
            }
            /* Confusion that has made the unit change sides: it changes back */
            if ((battle_units[unit].combat_spells & COMBAT_SPELL_CONFUSION) &&
                battle_units[unit].confusion == CONFUSED_CHANGES_SIDE) {
                chance = Cost_Against_Dispel(spell_data[SPELL_CONFUSION].cost, battle_units[unit].owner,
                    spell_data[SPELL_CONFUSION].realm) + strength;
                chance = 250L * strength / chance;
                if (Roll_Die(250) <= chance) {
                    Mark_Space(screen_space);
                    if (battle_units[unit].owner == combat_attacker) {
                        battle_units[unit].owner = combat_defender;
                    } else {
                        battle_units[unit].owner = combat_attacker;
                    }
                    picture = Append_LBX_Entry_To_Space("specfx", 51, screen_space);
                    battle_units[unit].combat_spells = battle_units[unit].combat_spells ^ COMBAT_SPELL_CONFUSION;
                    if (*notices < 5) {
                        if (*notices < 4) {
                            Far_String_Copy(message_buffer, 0, spell_data[SPELL_CONFUSION].name);
                            strcat(message_buffer, " has been dispelled.");
                        } else {
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                TEXT_UNIT_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                        }
                        Show_Realm_Notice(*notices * 10 + 160, *notices * 25 + 20, NOTICE_BROWN,
                            message_buffer, 0, picture, 0, 8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                        *notices = *notices + 1;
                    }
                    Undo_Space_To_Mark(screen_space);
                }
            }
        } else {
            /* the caster's own unit: every curse on it (Haste is kept), but not a Confusion that brought it
               over from the enemy */
            /* BUG: Dispel Magic or Disenchant Area on a creature that the caster's own Creature Binding
               has won over ends the binding, yet the creature fights on for the caster, and if it lives
               through a battle they win it goes back to the enemy instead of being gone. Only its
               COMBAT_SPELL_CREATURE_BINDING goes, not its owner, and Settle_Combat_Results goes by that bit.
               Fixed in CP 1.60 (W619FIX). */
            for (j = 0; j < 14; j++) {
                bit = 1 << j;
                if ((battle_units[unit].combat_spells & bit) > 0 && bit != COMBAT_SPELL_HASTE &&
                    (bit != COMBAT_SPELL_CONFUSION || battle_units[unit].confusion != CONFUSED_CHANGES_SIDE)) {
                    chance =
                        Cost_Against_Dispel(spell_data[combat_spell_spells[j]].cost, enemy,
                            spell_data[combat_spell_spells[j]].realm)
                            + strength;
                    chance = 250L * strength / chance;
                    if (Roll_Die(250) <= chance + 500) {    /* + 500: the roll always succeeds */
                        if (bit == COMBAT_SPELL_WEB) {
                            battle_units[unit].web_hit_points = 0;
                        }
                        Mark_Space(screen_space);
                        picture = Append_LBX_Entry_To_Space("specfx", 51, screen_space);
                        battle_units[unit].combat_spells = battle_units[unit].combat_spells ^ bit;
                        if (*notices < 5) {
                            if (*notices < 4) {
                                Far_String_Copy(message_buffer, 0, spell_data[combat_spell_spells[j]].name);
                                strcat(message_buffer, " has been dispelled.");
                            } else {
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_UNIT_SPELLS_DISPELLED, 1, MESSAGE_RECORD_SIZE);
                            }
                            chance = *notices * 10 + 160;   /* chance holds the x, as the original does */
                            Show_Realm_Notice(chance, *notices * 25 + 20, NOTICE_BROWN, message_buffer, 0,
                                picture, 0, 8, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
                            *notices = *notices + 1;
                        }
                        Undo_Space_To_Mark(screen_space);
                    }
                }
            }
        }
    }
    Near_Allocate_Undo();
    Draw_Combat_Background();
}

/*
 * Cracks Call at combat square (x, y): each unit there that is neither Flying nor Non Corporeal has a
 * 1-in-4 chance of being destroyed by 200 irreversible damage, and a standing city wall there breaks.
 * Changed in CP 1.60 (IW106): a unit with Merging is spared as well.
 */
void far Apply_Cracks_Call(int x, int y)
{
    int damage[NUM_DAMAGE_KINDS];
    int section_x;
    int section_y;
    int i;
    int j;

    for (i = 0; i < num_battle_units; i++) {
        for (j = 0; j < NUM_DAMAGE_KINDS; j++) {
            damage[j] = 0;
        }
        if (battle_units[i].x == x && battle_units[i].y == y &&
            (battle_units[i].movement_flags & ABILITY_FLYING) == 0 &&
            !(battle_units[i].abilities & ABILITY_NON_CORPOREAL)) {
            j = Roll_Die(4);    /* the roll kept in j, as the original does */
            if (j == 1) {
                damage[DAMAGE_IRREVERSIBLE] = 200;
                Apply_Battle_Unit_Damage(i, damage);
            }
        }
    }
    if (Square_Has_Standing_City_Wall(x, y) == 1) {
        section_x = x - CITY_MIN_X;      /* through locals, as the original does */
        section_y = y - CITY_MIN_Y;
        combat_map->wall_sections[section_y][section_x] = WALL_SECTION_BROKEN;
    }
}

/*
 * Casts a combat spell that strikes every enemy unit in play (Flame Strike, Holy Word, Death Spell; Call
 * Chaos goes to Cast_Call_Chaos) or heals every own unit (Mass Healing): each unit's animation starts a
 * random 0-4 frames late and the effect is dealt halfway through. side is the casting wizard; caster is
 * a battle unit or CASTER_WIZARD + the wizard; animate 0 is meant to deal the effect unseen. Returns nothing useful.
 */
int far Cast_Spell_On_All_Units(int side, int spell, int animate, int caster)
{
    int frame;
    int num_frames;
    int screen_x;
    int screen_y;
    int big;
    int delay[MAX_BATTLE_UNITS];      /* by battle unit: frames its animation starts late, -1 for none */
    int i;

    if (spell == SPELL_CALL_CHAOS) {
        Cast_Call_Chaos(caster, animate);
    } else {
        if (animate == 0) {
            /* LATENT BUG: Flame Strike, Holy Word, Death Spell or Mass Healing cast unseen would take
               effect only by chance. frame and num_frames are read here before they are set, so the
               spell takes effect only if their leftover values agree; nothing sets it off, as every
               call of Apply_Combat_Spell passes animate 1. Fixed in CP 1.60 (IW057). */
            if (spell == SPELL_DEATH_SPELL && (num_frames + 4) / 2 == frame) {
                Apply_Death_Spell(side);
            }
            if (spell == SPELL_HOLY_WORD && (num_frames + 4) / 2 == frame) {
                Apply_Holy_Word(side);
            }
            if (spell == SPELL_FLAME_STRIKE && (num_frames + 4) / 2 == frame) {
                Apply_Flame_Strike(side);
            }
            if (spell == SPELL_MASS_HEALING && (num_frames + 4) / 2 == frame) {
                for (i = 0; i < num_battle_units; i++) {
                    if (battle_units[i].owner == side && battle_units[i].status == BATTLE_ACTIVE &&
                        battle_units[i].race != RACE_DEATH) {   /* not Death creatures */
                        Heal_Battle_Unit(i, 5, 0);
                    }
                }
            }
            return 0;
        }
        Mark_Space(screen_space);
        big = Load_Spell_Animation(spell);
        Load_Combat_Spell_Sound(spell);
        num_frames = Get_Picture_Frame_Count(spell_animation);
        if (spell_sound != -1) {
            Play_Music_Or_Sound(spell_sound);
        }
        for (i = 0; i < num_battle_units; i++) {
            if (((battle_units[i].owner != side && spell != SPELL_MASS_HEALING) ||
                 (battle_units[i].owner == side && spell == SPELL_MASS_HEALING)) &&
                 battle_units[i].status == BATTLE_ACTIVE) {
                delay[i] = Roll_Die(5) - 1;
            } else {
                delay[i] = -1;
            }
        }
        for (frame = 0; frame < num_frames + 4; frame++) {
            Mark_Time();
            if ((num_frames + 4) / 2 == frame) {
                if (spell == SPELL_DEATH_SPELL) {
                    Apply_Death_Spell(side);
                }
                if (spell == SPELL_HOLY_WORD) {
                    Apply_Holy_Word(side);
                }
                if (spell == SPELL_FLAME_STRIKE) {
                    Apply_Flame_Strike(side);
                }
                if (spell == SPELL_MASS_HEALING) {
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].owner == side && battle_units[i].status == BATTLE_ACTIVE &&
                            battle_units[i].race != RACE_DEATH) {   /* not Death creatures */
                            Heal_Battle_Unit(i, 5, 0);
                        }
                    }
                }
            }
            Draw_Combat_Screen();
            Draw_Spell_Cast_Message(caster, spell);
            for (i = 0; i < num_battle_units; i++) {
                if (delay[i] > -1) {
                    Combat_Square_To_Screen(battle_units[i].x, battle_units[i].y, 4, 4, &screen_x, &screen_y);
                    if (big == 0) {
                        screen_x -= 14;
                        screen_y -= 21;
                    } else {
                        screen_x -= 28;
                        screen_y -= 30;
                    }
                    if (frame - delay[i] < num_frames && frame - delay[i] >= 0) {
                        Set_Picture_Frame(spell_animation, frame - delay[i]);
                        Draw_Clipped_Picture(screen_x, screen_y, spell_animation);
                    }
                }
            }
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
        Undo_Space_To_Mark(screen_space);
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
    }
}

/*
 * Flame Strike's effect: every enemy unit in play without Wraith Form or Righteousness takes the
 * spell's fire attack.
 * Changed in CP 1.60 (W318FIX): Wraith Form no longer protects against it.
 */
void far Apply_Flame_Strike(int side)
{
    int damage[NUM_DAMAGE_KINDS];
    unsigned long enchantments;
    int i;

    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments |
            battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner != side && battle_units[i].status == BATTLE_ACTIVE &&
            !(enchantments & ENCHANTMENT_WRAITH_FORM) && !(enchantments & ENCHANTMENT_RIGHTEOUSNESS)) {
            Roll_Spell_Damage(SPELL_FLAME_STRIKE, i, damage, 0);
            Apply_Battle_Unit_Damage(i, damage);
        }
    }
}

/*
 * Holy Word's effect: each figure of every enemy fantastic unit in play without Wraith Form or Spell
 * Lock resists against Life at -2 (-7 if undead) or is destroyed by irreversible damage.
 * Changed in CP 1.60 (W318FIX): Wraith Form no longer protects against it.
 */
void far Apply_Holy_Word(int side)
{
    int i;
    int figure;
    int num_figures;
    unsigned long enchantments;
    int modifier;
    int damage[NUM_DAMAGE_KINDS];

    damage[DAMAGE_NORMAL] = 0;
    damage[DAMAGE_RAISES_UNDEAD] = 0;
    damage[DAMAGE_IRREVERSIBLE] = 0;
    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments |
            battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner != side && battle_units[i].status == BATTLE_ACTIVE &&
            !(enchantments & ENCHANTMENT_WRAITH_FORM) &&
            !(enchantments & ENCHANTMENT_SPELL_LOCK) &&
            battle_units[i].race >= RACE_ARCANE) {       /* fantastic */
            modifier = -2;
            if (unit_list[battle_units[i].unit_idx].mutations & MUTATION_UNDEAD) {
                modifier += -5;
            }
            num_figures = battle_units[i].figures;
            for (figure = 0; figure < num_figures; figure++) {
                damage[DAMAGE_IRREVERSIBLE] = 0;
                if (Roll_Resist(battle_units[i], modifier, REALM_LIFE) > 0) {    /* Life */
                    damage[DAMAGE_IRREVERSIBLE] = battle_units[i].hit_points;
                    Apply_Battle_Unit_Damage(i, damage);
                }
            }
        }
    }
}

/*
 * Death Spell's effect: each figure of every enemy unit in play without Wraith Form or Death Immunity
 * resists against Death at -2 or is killed by a figure's worth of damage.
 * Changed in CP 1.60 (W318FIX): Wraith Form no longer protects against it.
 */
void far Apply_Death_Spell(int side)
{
    int num_figures;
    unsigned long enchantments;
    int damage[NUM_DAMAGE_KINDS];
    int i;
    int figure;

    damage[DAMAGE_NORMAL] = 0;
    damage[DAMAGE_RAISES_UNDEAD] = 0;
    damage[DAMAGE_IRREVERSIBLE] = 0;
    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments |
            battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner != side && battle_units[i].status == BATTLE_ACTIVE &&
            !(enchantments & ENCHANTMENT_WRAITH_FORM) &&
            !(battle_units[i].immunities & ABILITY_DEATH_IMMUNITY)) {
            num_figures = battle_units[i].figures;
            for (figure = 0; figure < num_figures; figure++) {
                damage[DAMAGE_NORMAL] = 0;
                if (Roll_Resist(battle_units[i], -2, REALM_DEATH) > 0) {    /* Death */
                    damage[DAMAGE_NORMAL] = battle_units[i].hit_points;
                    Apply_Battle_Unit_Damage(i, damage);
                }
            }
        }
    }
}

/*
 * Shows a combat spell being cast at combat square (x, y): a bolt, lightning, Cracks Call or the spell's
 * animation on the square; spells on every unit go to Cast_Spell_On_All_Units, which also deals them;
 * combat-wide enchantments, Disenchant Area/True, and Raise Dead and Animate Dead (which Apply_Combat_Spell
 * never passes here) flash the screen in their realm's color. side is the casting wizard; caster a
 * battle unit or CASTER_WIZARD + the wizard; animate 0 shows nothing. Returns nothing useful.
 */
int far Animate_Combat_Spell(int x, int y, int spell, int side, int animate, int caster)
{
    int big;
    int red;
    int green;
    int blue;
    int i;

    if (spell_data[spell].type != SPELL_TYPE_COMBAT_ENCHANTMENT
        && spell_data[spell].type != SPELL_TYPE_COUNTER_MAGIC && spell_data[spell].type != SPELL_TYPE_DISENCHANT &&
        spell != SPELL_RAISE_DEAD && spell != SPELL_ANIMATE_DEAD) {
        if (animate == 0) {
            return 0;
        }
        Load_Combat_Spell_Sound(spell);
        if (spell == SPELL_FIREBALL || spell == SPELL_FIRE_BOLT || spell == SPELL_ICE_BOLT ||
            spell == SPELL_DOOM_BOLT) {
            Animate_Bolt_Spell(x, y, spell, caster);
        } else if (spell == SPELL_LIGHTNING_BOLT) {
            Load_Spell_Animation(SPELL_CALL_LIGHTNING);
            Animate_Lightning_Bolt(x, y, caster);
        } else {
            Mark_Space(screen_space);
            big = Load_Spell_Animation(spell);
            Undo_Space_To_Mark(screen_space);
            if (spell == SPELL_CRACKS_CALL) {
                Animate_Cracks_Call(x, y, caster);
            } else {
                Animate_Spell_On_Square(x, y, big, caster, spell);
            }
        }
        Undo_Space_To_Mark(screen_space);
    } else if (spell == SPELL_FLAME_STRIKE || spell == SPELL_HOLY_WORD || spell == SPELL_DEATH_SPELL ||
               spell == SPELL_CALL_CHAOS || spell == SPELL_MASS_HEALING) {
        Cast_Spell_On_All_Units(side, spell, animate, caster);
    } else {
        if (animate == 0) {
            return 0;
        }
        switch (spell_data[spell].realm) {
        case REALM_NATURE:
            red = 0;
            green = 63;
            blue = 0;
            break;
        case REALM_CHAOS:
            red = 63;
            green = 0;
            blue = 0;
            break;
        case REALM_SORCERY:
            red = 0;
            green = 0;
            blue = 63;
            break;
        case REALM_LIFE:
            red = 63;
            green = 63;
            blue = 63;
            break;
        case REALM_DEATH:
            red = 0;
            green = 0;
            blue = 0;
            break;
        case REALM_ARCANE:
            red = 63;
            green = 63;
            blue = 63;
            break;
        }
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(caster, spell);
        Show_Back_Page();
        /* fade toward the color to 38 percent, then back from 40 percent */
        for (i = 0; i < 20; i++) {
            Flag_Palette_Range(0, 0xFF);
            Apply_Tinted_Palette(i * 2, red, green, blue);
        }
        for (i = 20; i > -1; i--) {
            Flag_Palette_Range(0, 0xFF);
            Apply_Tinted_Palette(i * 2, red, green, blue);
        }
    }
}

/*
 * Raise Dead's effect: brings back a fallen normal unit of the side, picked by the player in a list
 * box (the computer takes the first), at the target square (x, y), or for the computer a random free
 * square of the 3 by 3 on its side, with half its figures, or half its hit points if it has one figure.
 * caster is the casting battle unit or CASTER_WIZARD + the wizard.
 * Changed in CP 1.60 (W172FIX): the list of fallen units no longer scrolls, even with seven or
 * more.
 * Changed in CP 1.60 (W503FIX): the screen is no longer saved to page 2 before the list of fallen
 * units is shown.
 * Changed in CP 1.60 (W812FIX): when the computer defends, the raised unit comes back in columns
 * 9-10 instead of 8-10, off the city walls.
 */
void far Apply_Raise_Dead(int side, int caster, int x, int y)
{
    int num_fallen;
    int choice;
    /* BUG: with nine or more of the side's units to raise (summoned units keeping the battle on,
       more joined by Animate Dead), Raise Dead writes past its lists, over the start of the data
       segment and from the tenth over its own locals. fallen and names hold 8: the ninth's index
       lands on choice, set only afterwards, and its name is copied to names[8], the address in
       fallen[0], a battle unit index; a tenth's lands on num_fallen, so any later one is stored over
       the routine's stack frame. */
    int fallen[8];
    char *names[8];
    int i;
    int unit;

    Draw_Combat_Background();
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    num_fallen = 0;
    for (i = 0; i < num_battle_units; i++) {
        /* fallen but not destroyed, normal, not a combat summon */
        /* BUG: Raise Dead also offers units that have not fallen, one recalled from the battle or one
           sitting it out (carried by a ship, or a transport in a city combat), and brings it into
           the battle at half strength. status > 0 takes BATTLE_RECALLED and BATTLE_SITTING_OUT
           besides BATTLE_DEAD and BATTLE_UNDEAD. Fixed in CP 1.60 (W731FIX, W127FIX). */
        if (battle_units[i].status > BATTLE_ACTIVE && battle_units[i].owner == side &&
            battle_units[i].race < RACE_ARCANE &&
            battle_units[i].status != BATTLE_GONE && unit_list[battle_units[i].unit_idx].plane != PLANE_COMBAT_SUMMON) {
            fallen[num_fallen] = i;
            /* BUG: Raise Dead copies each unit's name over whatever game data the stack's leftover
               words point at, and its list box may be widened by, or with seven or more scroll on to,
               junk text after the fallen units. names[] is never pointed at any buffer, so strcpy
               writes to wherever names[num_fallen] points, and no empty string ends the list for
               Center_List_Box. */
            strcpy(names[num_fallen], unit_types[unit_list[battle_units[i].unit_idx].unit_type].name);
            num_fallen++;
        }
    }
    choice = -1;
    if (num_fallen > 0) {
        if (side != PLAYER_HUMAN) {    /* the computer takes the first */
            choice = 0;
        } else if (num_fallen == 1) {
            choice = 0;
        } else if (num_fallen < 7) {
            choice = Show_List_Box(num_fallen, names, 0, "Select a unit to Raise");
        } else {    /* six rows, scrolling */
            choice = Show_List_Box(6, names, 1, "Select a unit to Raise");
        }
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    if (choice != -1) {
        /* BUG: when on Auto a hero or other unit of the player's casts Raise Dead, the unit comes
           back at (0, 0), the combat grid's top corner, off the top of the screen, even onto a unit
           already there. Side 0 is taken to have picked (x, y), but Pick_Combat_Spell_Target gives
           Raise Dead the square (0, 0). */
        if (side != PLAYER_HUMAN) {
            /* a free square in columns 11-13 for the attacker, 8-10 for the defender, rows 9-11 */
            do {
                if (side == combat_attacker) {
                    x = 14 - Roll_Die(3);
                } else {
                    x = Roll_Die(3) + 7;
                }
                y = Roll_Die(3) + 8;
            } while (combat_grid[y][x] >= 0);
        }
        unit = fallen[choice];
        if (battle_units[unit].max_figures > 1) {
            battle_units[unit].figures = battle_units[unit].max_figures / 2;
            battle_units[unit].front_figure_damage = 0;
        } else {
            battle_units[unit].figures = battle_units[unit].max_figures;
            battle_units[unit].front_figure_damage = battle_units[unit].hit_points / 2;
        }
        /* BUG: a unit that died caught in a Web comes back still held by it, though the Web is no
           longer drawn: it may move in the turn it comes back, but from the next combat turn on it
           stands until it has torn through what was left of the Web. combat_spells is cleared but
           web_hit_points is not. Apply_Animate_Dead does the same. */
        battle_units[unit].combat_spells = 0;
        battle_units[unit].combat_enchantments = 0;
        unit_list[battle_units[unit].unit_idx].enchantments = 0;
        battle_units[unit].x = x;
        battle_units[unit].y = y;
        battle_units[unit].facing_x = x;
        battle_units[unit].facing_y = y;
        battle_units[unit].move_step = 0;
        battle_units[unit].enchantment_outline = 0;
        battle_units[unit].figures_hit = 0;
        battle_units[unit].moving = 0;
        battle_units[unit].action = ACTION_NONE;
        battle_units[unit].figure_pictures_idx =
            Load_Figure_Picture_Set(unit_list[battle_units[unit].unit_idx].unit_type,
            Get_Free_Figure_Pictures_Idx());
        battle_units[unit].status = BATTLE_ACTIVE;
        Calculate_Battle_Unit_Stats(&battle_units[unit]);
        Apply_Combat_Effects(&battle_units[unit]);
        Animate_Unit_Appearing(unit, x, y, SPELL_RAISE_DEAD, caster);
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
}

/*
 * Animate Dead's effect: raises a fallen unit of either side, picked in a list box, as an undead
 * unit of the side at full strength on a random free square of the 3 by 3 on its side.
 * caster is the casting battle unit or CASTER_WIZARD + the wizard.
 * Changed in CP 1.60 (W172FIX): the list of fallen units no longer scrolls, even with seven or
 * more.
 * Changed in CP 1.60 (W503FIX): the screen is no longer saved to page 2 before the list of fallen
 * units is shown.
 * Changed in CP 1.60 (W812FIX): for the defender the raised unit comes back in columns 9-10, off
 * the city walls.
 */
void far Apply_Animate_Dead(int side, int caster)
{
    int num_fallen;
    int choice;
    int x;
    int y;
    /* BUG: with all eighteen units of both sides' full stacks to animate (summoned units keeping
       the battle on), Animate Dead copies the eighteenth's name over the start of the data segment.
       fallen and names hold 17: the eighteenth's index lands on y, set only afterwards, and its
       name is copied to names[17], the address in fallen[0], a battle unit index. */
    int fallen[17];
    char *names[17];
    int i;
    int unit;

    num_fallen = 0;
    Draw_Combat_Background();
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    for (i = 0; i < num_battle_units; i++) {
        /* fallen but not destroyed, not a Death creature, an enemy with Magic Immunity,
           a hero or a combat summon */
        /* BUG: Animate Dead also offers units of either side that have not fallen, one recalled from
           the battle or one sitting it out (carried by a ship, or a transport in a city combat), and
           brings it into the battle as the caster's undead unit. status > 0 takes in the recalled and the
           sitting out besides the fallen. Fixed in CP 1.60 (W127FIX). */
        if (battle_units[i].status > BATTLE_ACTIVE && battle_units[i].status != BATTLE_GONE &&
            battle_units[i].race != RACE_DEATH &&
            (!(battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) || battle_units[i].owner == side) &&
            unit_list[battle_units[i].unit_idx].hero_idx == -1 &&
            unit_list[battle_units[i].unit_idx].plane != PLANE_COMBAT_SUMMON) {
            fallen[num_fallen] = i;
            /* BUG: Animate Dead copies each unit's name over whatever game data the stack's leftover
               words point at, and its list box may be widened by, or with seven or more scroll on to,
               junk text after the fallen units. names[] is never pointed at any buffer, so strcpy
               writes to wherever names[num_fallen] points, and no empty string ends the list for
               Center_List_Box. */
            strcpy(names[num_fallen], unit_types[unit_list[battle_units[i].unit_idx].unit_type].name);
            num_fallen++;
        }
    }
    /* LATENT BUG: a computer wizard's Animate Dead would have the player pick the unit it raises, or
       waste its spell with Esc. Unlike Apply_Raise_Dead this shows the list box whatever side
       casts; nothing sets it off, as Pick_Combat_Spell_Target finds Animate Dead no target, so
       AI_Score_Combat_Spell scores it -1 and AI_Choose_Combat_Spell never picks it. */
    if (num_fallen < 7) {
        choice = Show_List_Box(num_fallen, names, 0, "Select a unit to Animate");
    } else {    /* six rows, scrolling */
        choice = Show_List_Box(6, names, 1, "Select a unit to Animate");
    }
    if (choice == -1) {
        return;
    }
    /* a free square in columns 11-13 for the attacker, 8-10 for the defender, rows 9-11 */
    do {
        if (side == combat_attacker) {
            x = 14 - Roll_Die(3);
        } else {
            x = Roll_Die(3) + 7;
        }
        y = Roll_Die(3) + 8;
    } while (combat_grid[y][x] >= 0);
    unit = fallen[choice];
    /* BUG: an enemy unit raised by Animate Dead that lives through a battle its new side wins goes
       back to the enemy as an undead unit, even standing on the square the winner has taken. Only its
       battle_units owner changes: its unit_list owner stays the enemy, and Settle_Combat_Results
       takes it for any survivor. Fixed in CP 1.60 (IW108, W173FIX). */
    battle_units[unit].owner = side;
    battle_units[unit].figures = battle_units[unit].max_figures;
    battle_units[unit].front_figure_damage = 0;
    battle_units[unit].combat_spells = 0;
    battle_units[unit].combat_enchantments = 0;
    battle_units[unit].move_step = 0;
    battle_units[unit].enchantment_outline = 0;
    battle_units[unit].figures_hit = 0;
    battle_units[unit].moving = 0;
    battle_units[unit].action = ACTION_NONE;
    unit_list[battle_units[unit].unit_idx].enchantments = 0;
    unit_list[battle_units[unit].unit_idx].mutations = unit_list[battle_units[unit].unit_idx].mutations |
        MUTATION_UNDEAD;
    battle_units[unit].x = x;
    battle_units[unit].y = y;
    battle_units[unit].figure_pictures_idx =
        Load_Figure_Picture_Set(unit_list[battle_units[unit].unit_idx].unit_type,
        Get_Free_Figure_Pictures_Idx());
    battle_units[unit].status = BATTLE_ACTIVE;
    Calculate_Battle_Unit_Stats(&battle_units[unit]);
    Apply_Combat_Effects(&battle_units[unit]);
    Animate_Unit_Appearing(unit, x, y, SPELL_ANIMATE_DEAD, caster);
}
