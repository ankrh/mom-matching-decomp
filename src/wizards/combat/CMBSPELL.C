/* Casting spells in combat: the combat spell book the player picks from and the checks on the pick, the casting
   itself with its cost, Counter Magic and node fizzles, the wizard's cost by distance from the fortress, and the
   computer's targets for some special spells. */
#include "GLOBALS.H"

/* Draws the battlefield with the open spell book over it on the back page and saves it in page 2,
   for Draw_Combat_Spell_Book_Screen to restore while the combat spell book is open. */
void far Save_Combat_Spell_Book_Screen(void)
{
    Draw_Combat_Background();
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Draw_Picture(16, 10, spell_book_picture);
    Save_Back_Page_To_Page_2();
}

/* Redraws the combat spell book screen: the battlefield Save_Combat_Spell_Book_Screen saved in page 2, under the open
   spell book of combat_caster; the spell book's redraw routine. */
void far Draw_Combat_Spell_Book_Screen(void)
{
    Restore_Back_Page_From_Page_2();
    Draw_Combat_Spell_Book(16, 10, combat_caster);
}

/* Casts a combat spell for caster (a battle unit, or CASTER_WIZARD + the wizard): the player's from the
   spell book, or the computer's choice; prices it with any additional power, lets Counter Magic and a node try to
   fizzle it, then aims and casts it and charges its mana; the player's unit with Summon Demons summons instead.
   Returns CAST_IMPOSSIBLE (also if the unit list is full), CAST_DONE or CAST_NOTHING.
   Changed in CP 1.60 (W125FIX): a city's Spell Ward also stops combat spells of its realm cast by
   the city's enemy.
   Changed in CP 1.60 (W126AI): the computer puts all the additional power it can into Counter
   Magic, not a random part.
   Changed in CP 1.60 (W473FEAT): a unit can be summoned in combat while there are fewer than 2000
   units instead of 1000. */
int far Cast_Combat_Spell(int caster)
{
    int spell, strength;            /* strength: the spell's base cost plus its additional power */
    int saved, saved_casting_spell, cost, slot, target, n, target_y, player, extra_power, base_cost,
        counter_player, result, ability_spell, mana;

    /* cost: the mana caster pays, strength less the wizard's cost reduction; mana: a battle unit's own.
       ability_spell: 1 when a unit casts its own spell ability. Reused variables:
       saved is Build_Combat_Spell_Book's result, then the wizard's casting_cost_left; extra_power is
       first the cost multiplier; n is in turn the Counter Magic slot, the cost multiplier, the node's
       realm and the target's x. */

    result = CAST_NOTHING;
    ability_spell = 0;
    combat_caster = caster;
    if (caster > CASTER_WIZARD - 1) {
        player = caster - CASTER_WIZARD;
    } else {
        player = battle_units[caster].owner;
        mana = battle_units[caster].mana;
    }
    if (caster == CASTER_WIZARD + PLAYER_NEUTRAL)                       /* the neutral player casts nothing */
        return result;

    if (player == PLAYER_HUMAN && auto_combat == 0) {
        spell = SPELL_NONE;
        ability_spell = 0;
        if (caster < CASTER_WIZARD) {
            /* a unit's own spell ability is cast instead of the spell book */
            if (battle_units[caster].spell_abilities & ABILITY_DOOM_BOLT_SPELL) { spell = SPELL_DOOM_BOLT;
                ability_spell = 1; }
            if (battle_units[caster].spell_abilities & ABILITY_FIREBALL_SPELL) { spell = SPELL_FIREBALL;
                ability_spell = 1; }
            if (battle_units[caster].spell_abilities & ABILITY_WEB_SPELL) { spell = SPELL_WEB; ability_spell = 1; }
            if (battle_units[caster].spell_abilities & ABILITY_HEALING_SPELL) { spell = SPELL_HEALING;
                ability_spell = 1; }
            /* Summon Demons: ABILITY_SUMMON_DEMONS holds its uses left */
            if (battle_units[caster].immunities & ABILITY_SUMMON_DEMONS) {
                if (unit_count < MAX_UNITS) {
                    Use_Summon_Demons(caster);
                    battle_units[caster].moves = 0;
                    return 1;
                } else {
                    return 0;       /* the unit list is full */
                }
            }
        }
        if (spell == SPELL_NONE) {
            saved = Build_Combat_Spell_Book(caster);
            if (saved == 0)
                return 0;
            do {
                Save_Combat_Spell_Book_Screen();
                spell = Run_Combat_Spell_Book(caster, &slot);
                if (spell <= 0 || spell_data[spell].type < SPELL_TYPE_VARIABLE) {
                    screen_transition = TRANSITION_DISSOLVE;
                    Save_Combat_Spell_Book_Screen();
                }
            } while (Warn_Combat_Spell_Not_Castable(spell) != 0);
            if (spell_data[spell].type < SPELL_TYPE_VARIABLE || ability_spell == 1) {
                Draw_Combat_Background();
                Set_Draw_To_Back_Page();
                Draw_Combat_Screen();
                Show_Back_Page();
            }
        }
    } else {
        Calculate_Realm_Threats();
        /* a hero told to use its item casts the item's spell */
        /* BUG: a hero fighting for another side (Possession, Confusion) spends its item's charges on
           the spell of the item held by that side's wizard's hero in the same hero slot, not on its
           own item's spell. heroes is indexed by player, the side the hero fights for, not by its
           own wizard, here and in the charge tests below (and in Run_Combat_Spell_Book).
           Fixed in CP 1.60 (W721FIX). */
        if (caster < CASTER_WIZARD && battle_units[caster].charges > 0 &&
            battle_units[caster].action == ACTION_ITEM_SPELL)
            spell = item_list[wizard_records[player]
                .heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell;
        else
            spell = AI_Choose_Combat_Spell(caster);
        if (spell > 0 && caster < CASTER_WIZARD) {
            battle_units[caster].target_idx = caster;
            if (battle_units[caster].owner != PLAYER_HUMAN)
                ai_idle_turns = -1;
        }
    }

    if (spell != SPELL_NONE) {
        if (spell_data[spell].type >= SPELL_TYPE_VARIABLE && ability_spell == 0) {    /* takes additional power */
            if (player == PLAYER_HUMAN && auto_combat == 0) {
                saved = wizard_records[PLAYER_HUMAN].casting_cost_left;
                saved_casting_spell = wizard_records[PLAYER_HUMAN].casting_spell;
                wizard_records[PLAYER_HUMAN].casting_spell = spell;
                if (caster > CASTER_WIZARD - 1)
                    wizard_records[PLAYER_HUMAN].casting_cost_left = Calculate_Spell_Cost(PLAYER_HUMAN, spell, 1);
                else
                    wizard_records[PLAYER_HUMAN].casting_cost_left = spell_data[spell].cost;
                strength = Run_Combat_Additional_Power(spell, slot, caster);
                /* BUG: Evil Omens does not make Ice Bolt cost a wizard half as much again in combat,
                   though the spell book shows it so. The cost is worked out anew here, and for the
                   computer below, from the strength less Spell_Cost_Reduction alone. Ice Bolt is the
                   only Nature or Life spell that takes additional power. */
                if (caster > CASTER_WIZARD - 1)
                    cost = strength - (int)(strength * (long)Spell_Cost_Reduction(player, spell) / 100);
                else
                    cost = strength;
                wizard_records[PLAYER_HUMAN].casting_cost_left = saved;
                wizard_records[PLAYER_HUMAN].casting_spell = saved_casting_spell;
                Draw_Combat_Background();
                Set_Draw_To_Back_Page();
                Draw_Combat_Screen();
                Show_Back_Page();
            } else {
                /* the computer's additional power: up to 4 times the cost, as far as skill and mana go */
                if (caster > CASTER_WIZARD - 1) {
                    /* BUG: a computer wizard may spend up to the spell's cost beyond its casting skill
                       left. strength, the additional power, is capped at combat_skill_left without the
                       spell's base cost taken off, as it is off the mana just below.
                       Fixed in CP 1.60 (W720FIX). */
                    strength = wizard_records[player].combat_skill_left;
                    if (spell_data[spell].cost << 2 < strength)
                        strength = spell_data[spell].cost << 2;
                    extra_power = Combat_Cost_Multiplier(player);
                    if ((int)(10L * wizard_records[player].mana / extra_power) < strength + spell_data[spell].cost)
                        strength = (int)(10L * wizard_records[player].mana / extra_power) - spell_data[spell].cost;
                } else {
                    strength = mana - spell_data[spell].cost;
                    if (spell_data[spell].cost << 2 < strength)
                        strength = spell_data[spell].cost << 2;
                }
                base_cost = spell_data[spell].cost;
                extra_power = 0;
                /* Life Drain, Banish and Counter Magic get a random part of it, in fives */
                /* BUG: the game ends with "RND no 0's" when a wizard whose books or retorts take 5 or
                   more mana off Banish, such as Jafar with 10 Sorcery books, casts it by the computer's
                   choice or on auto combat with mana for no more than 15 at the battle's distance. The
                   spell was chosen at its lowered cost, 14 for Jafar, but the additional power is what
                   is left of the mana after its full cost, 20: from -9 to -5 it makes a die of 0 faces.
                   So it does when a hero under the computer or auto combat casts Life Drain with 1 to 5
                   mana, or Banish with 11 to 15, from an item's charge, which needs no mana. */
                if (spell == SPELL_LIFE_DRAIN || spell == SPELL_BANISH)
                    extra_power = (Roll_Die(strength / 5 + 1) - 1) * 5;
                else if (spell == SPELL_COUNTER_MAGIC)
                    extra_power = (Roll_Die(strength / 5 + 1) - 1) * 5;
                else
                    extra_power = strength;
                strength = base_cost + extra_power;
                if (caster > CASTER_WIZARD - 1)
                    cost = strength - (int)(strength * (long)Spell_Cost_Reduction(player, spell) / 100);
                else
                    cost = strength;
            }
        } else {
            if (caster > CASTER_WIZARD - 1)
                strength = Calculate_Spell_Cost(player, spell, 1);
            else
                strength = spell_data[spell].cost;
            cost = strength;
        }

        if (spell != SPELL_WEB || ability_spell != 1) {    /* a unit's Web ability cannot fizzle */
            /* the other side's Counter Magic */
            if (player == combat_attacker) {
                n = COMBAT_WIDE_COUNTER_MAGIC + 1;
                counter_player = combat_defender;
            } else {
                n = COMBAT_WIDE_COUNTER_MAGIC;
                counter_player = combat_attacker;
            }
            if (combat_wide_enchantments[n] > 0) {
                if (Roll_Spell_Fizzle(combat_wide_enchantments[n], strength, player, spell_data[spell].realm)) {
                    Set_Draw_To_Back_Page();
                    Draw_Combat_Screen();
                    Show_Back_Page();
                    Copy_Shown_Page_To_Back_Page();
                    Show_Spell_Fizzle_Message(caster, counter_player, spell, "Counter Magic");
                    if (caster > CASTER_WIZARD - 1) {
                        /* BUG: when Counter Magic fizzles a wizard's spell, Counter Magic keeps its strength and
                           another combat enchantment loses the 5 instead, which may end it. n, the Counter Magic
                           slot, now holds the wizard's cost multiplier (5 to 30), so combat_wide_enchantments[n]
                           below is that entry, or at 30 the byte past the table's end.
                           Fixed in CP 1.60 (IW056). */
                        n = Combat_Cost_Multiplier(caster - CASTER_WIZARD);
                        wizard_records[caster - CASTER_WIZARD].combat_skill_left -= cost;
                        wizard_records[caster - CASTER_WIZARD].mana -= cost * n / 10;
                    } else {
                        if (ability_spell == 1) {
                            if (spell == SPELL_DOOM_BOLT)
                                battle_units[caster].spell_abilities =
                                    battle_units[caster].spell_abilities ^ ABILITY_DOOM_BOLT_SPELL;
                            if (spell == SPELL_FIREBALL)
                                battle_units[caster].spell_abilities =
                                    battle_units[caster].spell_abilities ^ ABILITY_FIREBALL_SPELL;
                            if (spell == SPELL_HEALING)
                                battle_units[caster].spell_abilities =
                                    battle_units[caster].spell_abilities ^ ABILITY_HEALING_SPELL;
                        } else {
                            if (battle_units[caster].charges > 0 &&
                                item_list[wizard_records[player]
                                    .heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell == spell)
                                battle_units[caster].charges -= 1;
                            else
                                mana -= cost;
                            if (mana < 0)
                                mana = 0;
                        }
                        battle_units[caster].moves = 0;
                    }
                    result = CAST_DONE;
                    spell = -1;
                }
                combat_wide_enchantments[n] -= 5;
                if (combat_wide_enchantments[n] < 0) {
                    combat_wide_enchantments[n] = 0;
                    List_Combat_Enchantment_Icons();
                }
            }

            /* a node fizzles other realms' spells at strength 50, unless the caster has Node Mastery */
            if (combat_map->structure == STRUCTURE_SORCERY_NODE)
                n = REALM_SORCERY;
            else if (combat_map->structure == STRUCTURE_CHAOS_NODE)
                n = REALM_CHAOS;
            else if (combat_map->structure == STRUCTURE_NATURE_NODE)
                n = REALM_NATURE;
            else
                n = REALM_NONE;
            if (player < num_players && wizard_records[player].node_mastery > 0)
                n = REALM_NONE;

            if (n > REALM_NONE && spell > -1 && spell_data[spell].realm != n) {
                if (Roll_Spell_Fizzle(50, strength, player, spell_data[spell].realm)) {
                    Set_Draw_To_Back_Page();
                    Draw_Combat_Screen();
                    Show_Back_Page();
                    Copy_Shown_Page_To_Back_Page();
                    Show_Spell_Fizzle_Message(caster, PLAYER_NEUTRAL, spell, "");
                    if (caster > CASTER_WIZARD - 1) {
                        /* BUG: a wizard's spell with additional power that a node fizzles costs its full
                           strength, without the wizard's cost reduction. The wizard pays strength, not cost,
                           which the cast and Counter Magic's fizzle charge; only for additional power
                           (SPELL_TYPE_VARIABLE and up) does strength differ from cost. Fixed in CP 1.60 (W720FIX). */
                        n = Combat_Cost_Multiplier(caster - CASTER_WIZARD);
                        wizard_records[caster - CASTER_WIZARD].combat_skill_left -= strength;
                        wizard_records[caster - CASTER_WIZARD].mana -= strength * n / 10;
                    } else {
                        if (ability_spell == 1) {
                            if (spell == SPELL_DOOM_BOLT)
                                battle_units[caster].spell_abilities =
                                    battle_units[caster].spell_abilities ^ ABILITY_DOOM_BOLT_SPELL;
                            if (spell == SPELL_FIREBALL)
                                battle_units[caster].spell_abilities =
                                    battle_units[caster].spell_abilities ^ ABILITY_FIREBALL_SPELL;
                            if (spell == SPELL_HEALING)
                                battle_units[caster].spell_abilities =
                                    battle_units[caster].spell_abilities ^ ABILITY_HEALING_SPELL;
                        } else {
                            if (battle_units[caster].charges > 0 &&
                                item_list[wizard_records[player]
                                    .heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell == spell)
                                battle_units[caster].charges -= 1;
                            else
                                mana -= cost;
                            if (mana < 0)
                                mana = 0;
                        }
                        battle_units[caster].moves = 0;
                    }
                    result = CAST_DONE;
                    spell = SPELL_NONE;
                }
            }
        }
    }

    if (spell > 0) {
        /* combat enchantments (Counter Magic too), city enchantments, Disenchant spells and Animate Dead take no aim */
        if (spell_data[spell].type != SPELL_TYPE_COMBAT_ENCHANTMENT
            && spell_data[spell].type != SPELL_TYPE_COUNTER_MAGIC && spell_data[spell].type != SPELL_TYPE_DISENCHANT
            && spell_data[spell].type != SPELL_TYPE_CITY_ENCHANTMENT && spell != SPELL_ANIMATE_DEAD) {
            if (player == PLAYER_HUMAN && auto_combat == 0) {
                target = Select_Combat_Spell_Target(spell, &n, &target_y);
            } else {
                target = Pick_Combat_Spell_Target(spell, player, &n, &target_y);
                if (target != NOT_A_UNIT) {
                    n = battle_units[target].x;
                    target_y = battle_units[target].y;
                }
            }
        } else {
            target = NOT_A_UNIT;
            n = 0;
            target_y = 0;
        }
        if (target != TARGET_CANCELLED) {
            Apply_Combat_Spell(spell, target, caster, n, target_y, strength, 1);
            result = CAST_DONE;
            if (caster > CASTER_WIZARD - 1) {
                n = Combat_Cost_Multiplier(caster - CASTER_WIZARD);
                wizard_records[caster - CASTER_WIZARD].combat_skill_left -= cost;
                wizard_records[caster - CASTER_WIZARD].mana -= cost * n / 10;
            } else {
                /* a spell ability is used up; a hero pays with an item charge, else with its mana */
                if (ability_spell == 1) {
                    if (spell == SPELL_DOOM_BOLT)
                        battle_units[caster].spell_abilities =
                            battle_units[caster].spell_abilities ^ ABILITY_DOOM_BOLT_SPELL;
                    if (spell == SPELL_WEB)
                        battle_units[caster].spell_abilities =
                            battle_units[caster].spell_abilities ^ ABILITY_WEB_SPELL;
                    if (spell == SPELL_FIREBALL)
                        battle_units[caster].spell_abilities =
                            battle_units[caster].spell_abilities ^ ABILITY_FIREBALL_SPELL;
                    if (spell == SPELL_HEALING)
                        battle_units[caster].spell_abilities =
                            battle_units[caster].spell_abilities ^ ABILITY_HEALING_SPELL;
                } else {
                    if (battle_units[caster].charges > 0 &&
                        item_list[wizard_records[player]
                            .heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell == spell)
                        battle_units[caster].charges -= 1;
                    else
                        mana -= cost;
                    if (mana < 0)
                        mana = 0;
                }
                battle_units[caster].moves = 0;
            }
        }
    }

    if (caster < CASTER_WIZARD) {
        battle_units[caster].mana = mana;
        /* a caster whose ranged attack is its magic loses it below 3 mana */
        /* BUG: a unit or hero with Thrown or Breath and under 3 mana loses that attack for the rest
           of the combat when it casts a spell (from an item, say), or only opens its spell book and
           closes it. The test takes mana below 3 and ammo 0 for a spent magical ranged attack
           without checking that ranged_attack_type is magical. Fixed in CP 1.60 (W705FIX). */
        if (mana < 3 && battle_units[caster].ammo == 0) {
            battle_units[caster].range = 0;
            battle_units[caster].ranged_attack_type = RANGED_NONE;
        }
    }
    return result;
}

/* Runs the combat spell book for caster (a battle unit, or CASTER_WIZARD + the player), two pages at a time, until the
   player picks a spell that can be cast here or closes the book (0); returns the spell, its place (0-11) in *slot. */
int far Run_Combat_Spell_Book(int caster, int *slot)
{
    int i, x, done, input, y, close_button, spell, picked_slot, next_button, prev_button, cost;
    int spell_fields[12];      /* the left page's six rows, then the right page's */

    Load_Picture_Base_Palette(spell_book_picture);
    Reset_Color_Cycle();
    Mark_Space(screen_space);
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
    for (i = 0; i < NUM_REALMS; i++) {
        realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
        Draw_Picture_To_Bitmap(spell_screen_pictures[i], realm_bar_pictures[i]);
    }
    spell_book_mode = SPELL_BOOK_VIEW;
    cur_spell_book_page = combat_spell_book_page;
    Set_Redraw_Routine(Draw_Combat_Spell_Book_Screen, 2);
    Load_LBX_Records_To_Buffer("hlpentry", HELP_SPELL_BOOK, help_regions, 0, 15, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 15);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Shadow_Down(0, 3, 0, 0);
    Clear_Controls();
    x = 16;
    y = 12;
    for (i = 0; i < SPELLS_PER_PAGE; i++)
        spell_fields[i] = Add_Click_Area(x + 16, y + i * 22 + 17, x + 137, y + i * 22 + 34, "", -1);
    for (i = 0; i < SPELLS_PER_PAGE; i++)
        spell_fields[i + SPELLS_PER_PAGE] = Add_Click_Area(x + 148, y + i * 22 + 17, x + 268, y + i * 22 + 34, "", -1);
    close_button = Add_Click_Area(x + 159, y + 154, x + 177, y + 183, (char *)-1, -1);
    next_button = Add_Click_Area(x + 259, y + 2, x + 272, y + 15, "F", -1);
    prev_button = Add_Click_Area(x + 13, y + 2, x + 26, y + 14, "B", -1);
    done = 0;
    while (done == 0) {
        input = Get_Input();
        if (input == close_button) {
            Play_Click_Sound_2();
            done = 1;
            spell = SPELL_NONE;
        }
        for (i = 0; i < SPELLS_PER_PAGE; i++) {
            if (spell_book_pages[cur_spell_book_page].num_spells > i)
                help_regions[i + 3].help_entry = abs(spell_book_pages[cur_spell_book_page].spells[i]);
            else
                help_regions[i + 3].help_entry = HELP_NONE;
        }
        for (i = 0; i < SPELLS_PER_PAGE; i++) {
            if (spell_book_pages[cur_spell_book_page + 1].num_spells > i)
                help_regions[i + 9].help_entry = abs(spell_book_pages[cur_spell_book_page + 1].spells[i]);
            else
                help_regions[i + 9].help_entry = HELP_NONE;
        }
        /* Animate_Casting_Book_Page_Turn makes its own bitmaps in screen_space: these are freed before it
           and made again after */
        if (input == next_button && num_spell_book_pages - 2 > cur_spell_book_page) {
            Undo_Space_To_Mark(screen_space);
            Play_Click_Sound_2();
            Animate_Casting_Book_Page_Turn(1, 1, caster);
            cur_spell_book_page += 2;
            Mark_Space(screen_space);
            work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
            for (i = 0; i < NUM_REALMS; i++) {
                realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
                Draw_Picture_To_Bitmap(spell_screen_pictures[i], realm_bar_pictures[i]);
            }
        }
        if (input == prev_button && cur_spell_book_page > 1) {
            Undo_Space_To_Mark(screen_space);
            Play_Click_Sound_2();
            Animate_Casting_Book_Page_Turn(0, 1, caster);
            cur_spell_book_page -= 2;
            Mark_Space(screen_space);
            work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
            for (i = 0; i < NUM_REALMS; i++) {
                realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
                Draw_Picture_To_Bitmap(spell_screen_pictures[i], realm_bar_pictures[i]);
            }
        }
        for (i = 0; i < SPELLS_PER_PAGE * 2; i++) {
            if (spell_fields[i] != input)
                continue;
            if (i < SPELLS_PER_PAGE) {
                if (spell_book_pages[cur_spell_book_page].num_spells > i) {
                    Play_Click_Sound();
                    picked_slot = i;
                    spell = spell_book_pages[cur_spell_book_page].spells[i];
                } else
                    spell = -1;
            } else {
                if (spell_book_pages[cur_spell_book_page + 1].num_spells > i - SPELLS_PER_PAGE) {
                    Play_Click_Sound();
                    spell = spell_book_pages[cur_spell_book_page + 1].spells[i - SPELLS_PER_PAGE];
                    picked_slot = i;
                } else
                    spell = -1;
            }
            /* LATENT BUG: the player's battle unit 19 would have its spells checked against its mana
               at the human wizard's cost of them. caster < CASTER_WIZARD - 1 is tested where <
               CASTER_WIZARD was meant, as in Draw_Combat_Spell_Book_Page; but the two sides bring at most
               18 units, and those summoned in battle cast no spells. Fixed in CP 1.60 (W720FIX). */
            if (caster < CASTER_WIZARD - 1)
                cost = spell_data[abs(spell)].cost;
            else
                cost = Calculate_Spell_Cost(PLAYER_HUMAN, abs(spell), 1);
            /* at sea, only creatures that fly or are non corporeal can be summoned */
            /* BUG: the player can cast Cracks Call in a battle at sea, though the spell book shows it
               uncastable there. Unlike Build_Combat_Spell_Book and Draw_Combat_Spell_Book_Page, nothing
               here (or in Warn_Combat_Spell_Not_Castable) refuses SPELL_CRACKS_CALL at COMBAT_TERRAIN_WATER */
            if (spell_data[abs(spell)].type == SPELL_TYPE_SUMMONING && combat_terrain == COMBAT_TERRAIN_WATER &&
                (unit_types[spell_data[abs(spell)].effect.w].movement_flags & ABILITY_FLYING) == 0 &&
                (unit_types[spell_data[abs(spell)].effect.w].abilities & ABILITY_NON_CORPOREAL) == 0)
                spell = -1;
            /* city enchantments and Wall of Stone only for the player defending a city */
            if ((spell_data[abs(spell)].type == SPELL_TYPE_CITY_ENCHANTMENT || abs(spell) == SPELL_WALL_OF_STONE) &&
                (combat_attacker == PLAYER_HUMAN || combat_target_type != COMBAT_TARGET_CITY))
                spell = -1;
            /* a spell over the casting limit only from the hero's item, which pays with a charge */
            /* BUG: a hero whose item's charges are spent may still cast the item's spell beyond their
               mana if their book holds it, though the book grays it out; and a unit that is no hero may
               cast beyond its mana a spell that a stray item holds. The item's charges are not checked
               as Cast_Combat_Spell checks them, and for hero_idx -1 heroes[-1] is read, whose items[0]
               is the wizard's Divine Power and Sage Master bytes */
            if (cost > casting_limit && (caster > CASTER_WIZARD - 1 ||
                item_list[wizard_records[battle_units[caster].owner]
                    .heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell != spell))
                spell = -1;
            if (spell > -1)
                done = 1;
        }
        if (done == 0) {
            Clear_Controls();
            x = 16;
            y = 12;
            for (i = 0; i < SPELLS_PER_PAGE; i++)
                spell_fields[i] = Add_Click_Area(x + 16, y + i * 22 + 17, x + 137, y + i * 22 + 34, "", -1);
            for (i = 0; i < SPELLS_PER_PAGE; i++)
                spell_fields[i + SPELLS_PER_PAGE] = Add_Click_Area(x + 148, y + i * 22 + 17, x + 268,
                    y + i * 22 + 34, "", -1);
            close_button = Add_Click_Area(x + 159, y + 154, x + 177, y + 183, HOTKEY_ESC, -1);
            next_button = Add_Click_Area(x + 259, y + 2, x + 272, y + 15, "F", -1);
            prev_button = Add_Click_Area(x + 13, y + 2, x + 26, y + 14, "B", -1);
            Set_Draw_To_Back_Page();
            Draw_Combat_Spell_Book_Screen();
            Show_Back_Page();
        }
    }
    combat_spell_book_page = cur_spell_book_page;
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Near_Allocate_Undo();
    Undo_Space_To_Mark(screen_space);
    Clear_Controls();
    *slot = picked_slot;
    Draw_Combat_Background();
    return spell;
}

/* Checks the spell the player picked from the combat spell book: shows the MESSAGE.LBX warning and returns 1
   when it cannot be cast in this combat (no target, banished, at the Summoning Circle, too many units or
   vortexes, already in effect), else 0.
   Changed in CP 1.60 (IW059, W645FIX): Magic Vortex is refused once 3 vortexes are in play, not
   only when all 10 are.
   Changed in CP 1.60 (W473FEAT): a unit can be summoned in combat while there are fewer than 2000
   units instead of 1000.
   Changed in CP 1.60 (W677FIX): Dispel Evil (134) is refused as Star Fires is when no enemy Death
   or Chaos unit is in the combat.
   Changed in CP 1.60 (W704FIX): Word of Recall is refused at the player's Summoning Circle, as
   Recall Hero is, and after the Magic Vortex warning no other check follows. */
int far Warn_Combat_Spell_Not_Castable(int spell)
{
    int i, found, cannot_cast, num_own_units;

    cannot_cast = 0;
    if (spell == 666)                 /* 666, a stand-in value; the spell book never gives it */
        return 1;
    if (spell <= 0)                     /* cancelled */
        return 0;
    if (spell == SPELL_MAGIC_VORTEX && num_vortexes == MAX_VORTEXES) {
        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_TEN_VORTEXES_ONLY, 1, MESSAGE_RECORD_SIZE);
        Show_Alt_Warning(message_buffer);
        cannot_cast = 1;
    }
    if (spell == SPELL_WORD_OF_RECALL && wizard_records[PLAYER_HUMAN].casting_spell == SPELL_SPELL_OF_RETURN) {
        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_RECALL_WHILE_BANISHED, 1, MESSAGE_RECORD_SIZE);
        Show_Alt_Warning(message_buffer);
        cannot_cast = 1;
    }
    /* BUG: Recall Hero, Star Fires and the spells for normal units only are not refused when the only
       targets left have fallen, so the player gets a target cursor with nothing to target and must
       cancel. Their checks below (SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT and _CURSE for the last) count battle
       units of any status */
    if (spell == SPELL_RECALL_HERO) {
        found = 0;
        /* banished: casting Spell of Return */
        if (wizard_records[PLAYER_HUMAN].casting_spell == SPELL_SPELL_OF_RETURN) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_RECALL_WHILE_BANISHED, 1,
                MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else if (combat_x == wizard_records[PLAYER_HUMAN].summoning_circle_x &&
            combat_y == wizard_records[PLAYER_HUMAN].summoning_circle_y &&
            combat_plane == wizard_records[PLAYER_HUMAN].summoning_circle_plane) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_BATTLE_AT_CIRCLE, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else {
            for (i = 0; i < num_battle_units && found == 0; i++)
                if (battle_units[i].owner == PLAYER_HUMAN && unit_list[battle_units[i].unit_idx].hero_idx > -1)
                    found = 1;
            if (found == 0) {                           /* no hero of the player's */
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_HEROES_TO_RECALL, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Alt_Warning(message_buffer);
                cannot_cast = 1;
            }
        }
    }
    if (spell == SPELL_STAR_FIRES) {                    /* Star Fires: needs an enemy Death or Chaos unit */
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner != PLAYER_HUMAN && (battle_units[i].race == RACE_DEATH ||
                battle_units[i].race == RACE_CHAOS))
                found = 1;
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_CHAOS_OR_DEATH_UNITS, 1,
                MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell == SPELL_ANIMATE_DEAD) {                  /* Animate Dead: a fallen unit to raise, room for one more */
        found = 0;
        num_own_units = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == PLAYER_HUMAN)
                num_own_units++;
            /* fallen but not destroyed, and not a Death creature, an enemy with Magic Immunity,
               a hero or a combat summon */
            if (battle_units[i].status > BATTLE_ACTIVE && battle_units[i].status != BATTLE_GONE &&
                battle_units[i].race != RACE_DEATH &&
                ((battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) == 0 || battle_units[i].owner == PLAYER_HUMAN) &&
                unit_list[battle_units[i].unit_idx].hero_idx == -1 &&
                unit_list[battle_units[i].unit_idx].plane != PLANE_COMBAT_SUMMON)
                found = 1;
        }
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_DEAD_TO_ANIMATE, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else if (num_own_units == MAX_STACK_UNITS) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NINE_IN_COMBAT_ONLY, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    /* Raise Dead: an own fallen non-fantastic unit, room for one more */
    if (spell == SPELL_RAISE_DEAD) {
        found = 0;
        num_own_units = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == PLAYER_HUMAN)
                num_own_units++;
            if (battle_units[i].status > BATTLE_ACTIVE && battle_units[i].owner == PLAYER_HUMAN &&
                battle_units[i].race < RACE_ARCANE &&
                battle_units[i].status != BATTLE_GONE && unit_list[battle_units[i].unit_idx].plane !=
                PLANE_COMBAT_SUMMON)
                found = 1;
        }
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_DEAD_TO_RAISE, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else if (num_own_units == MAX_STACK_UNITS) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NINE_IN_COMBAT_ONLY, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    /* a combat enchantment (not Holy Word, Death Spell, Flame Strike or Call Chaos) already on the player's side */
    /* BUG: the player cannot cast Mass Healing while True Light is on the player's side. Mass Healing
       (149), an instant spell like these four, is not excepted, and its effect value names True
       Light's entry. Fixed in CP 1.60 (W370FIX). */
    if ((spell_data[spell].type == SPELL_TYPE_COMBAT_ENCHANTMENT
        || spell_data[spell].type == SPELL_TYPE_COUNTER_MAGIC) &&
        spell != SPELL_HOLY_WORD && spell != SPELL_DEATH_SPELL && spell != SPELL_FLAME_STRIKE &&
        spell != SPELL_CALL_CHAOS) {
        if (combat_attacker == PLAYER_HUMAN)       /* found here is the player's side: 0 attacker, 1 defender */
            found = 0;
        else
            found = 1;
        if (combat_wide_enchantments[spell_data[spell].effect.w + found] > 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ALREADY_IN_EFFECT, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    /* for own non-fantastic units only */
    if (spell_data[spell].type == SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT) {
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner == PLAYER_HUMAN && battle_units[i].race < RACE_ARCANE)
                found = 1;
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_NORMAL_UNITS, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell_data[spell].type == SPELL_TYPE_NORMAL_UNIT_CURSE) {               /* for enemy non-fantastic units only */
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner != PLAYER_HUMAN && battle_units[i].race < RACE_ARCANE)
                found = 1;
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NO_NORMAL_UNITS, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell_data[spell].type == SPELL_TYPE_SUMMONING) {
        if (unit_count == MAX_UNITS) {                       /* the unit list is full */
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_TOO_MANY_UNITS, 1, MESSAGE_RECORD_SIZE);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else {
            num_own_units = 0;
            for (i = 0; i < num_battle_units; i++)
                if (battle_units[i].owner == PLAYER_HUMAN && battle_units[i].status == BATTLE_ACTIVE)
                    num_own_units++;
            if (num_own_units == MAX_STACK_UNITS) {
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_NINE_IN_COMBAT_ONLY, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Alt_Warning(message_buffer);
                cannot_cast = 1;
            }
        }
    }
    return cannot_cast;
}

/* Returns the modifier a combat curse puts on its target's Resistance roll (negative makes it harder
   to resist), 0 for a spell with none.
   Changed in CP 1.60 (IW060): the modifiers are read from a table, with the same values, so that a
   tweaker can change them. */
int far Spell_Resistance_Modifier(int spell)
{
    int modifier;

    modifier = 0;
    if (spell == SPELL_SHATTER) modifier = 0;
    if (spell == SPELL_WARP_CREATURE) modifier = -1;
    if (spell == SPELL_WEAKNESS) modifier = -2;
    if (spell == SPELL_BLACK_SLEEP) modifier = -2;
    if (spell == SPELL_POSSESSION) modifier = -1;
    if (spell == SPELL_BLACK_WIND) modifier = -1;
    if (spell == SPELL_TERROR) modifier = 1;
    if (spell == SPELL_WRACK) modifier = 1;
    if (spell == SPELL_WORD_OF_DEATH) modifier = -5;
    if (spell == SPELL_DEATH_SPELL) modifier = -2;
    if (spell == SPELL_DEATH_WISH) modifier = 0;
    if (spell == SPELL_DISPEL_EVIL) modifier = -4;
    if (spell == SPELL_HOLY_WORD) modifier = -2;
    if (spell == SPELL_PETRIFY) modifier = 0;
    if (spell == SPELL_VERTIGO) modifier = 0;
    if (spell == SPELL_BANISH) modifier = -3;
    if (spell == SPELL_CONFUSION) modifier = -4;
    if (spell == SPELL_STASIS) modifier = -5;
    if (spell == SPELL_CREATURE_BINDING) modifier = -2;
    if (spell == SPELL_GREAT_UNSUMMONING) modifier = -3;
    return modifier;
}

/* Returns the multiplier, in tenths, on player's combat casting cost by the combat's distance from
   their fortress: 5 there, 10 to 30 farther (30 on the other plane; Channeler counts as near), 1 for
   the neutral player. */
int far Combat_Cost_Multiplier(int player)
{
    int dy, dx, dist;

    if (player == PLAYER_NEUTRAL)
        return 1;
    if (wizard_fortresses[player].plane != combat_plane) {
        dist = 30;
    } else {
        dy = abs(wizard_fortresses[player].y - combat_y);
        dx = abs(wizard_fortresses[player].x - combat_x);
        if (dx > 30)                    /* the map wraps east to west */
            dx = MAP_WIDTH - dx;
        if (dx < dy)
            dist = dy;
        else
            dist = dx;
    }
    if (dist == 0) {
        return 5;
    } else {
        if (wizard_records[player].channeler > 0)
            dist = 2;
        dx = 10;                        /* now the multiplier */
        if (dist > 5) dx += 5;
        if (dist > 10) dx += 5;
        if (dist > 15) dx += 5;
        if (dist > 20) dx += 5;
    }
    return dx;
}

/* The computer's target for player's Earth to Mud: the combat square with the most enemy and fewest
   own units within 2 squares, nearer counting more, counting only units not Flying, Teleporting, Merging
   or Non Corporeal. Stores it in *target_x, *target_y and returns NOT_A_UNIT; -1 if none scores above 0, or at sea.
   Changed in CP 1.60 (W714AI): it picks the square that slows the enemy most: each unit up to 3
   squares from it counts (3 - distance) times its moves, Entangle allowed for, the enemy's for and
   its own against, units with a ranged attack not counted, each square mud cannot cover 5 against,
   and a road at the center deciding whether units of 1 move count. */
int far Pick_Earth_To_Mud_Target(int player, int *target_x, int *target_y)
{
    int dx, dy, result, x, y, best, i, score;

    result = -1;
    best = 0;
    if (combat_terrain == COMBAT_TERRAIN_WATER)
        return -1;
    for (x = 0; x < COMBAT_MAP_WIDTH; x++) {
        for (y = 0; y < COMBAT_MAP_HEIGHT; y++) {
            score = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].owner != player && battle_units[i].status == BATTLE_ACTIVE &&
                    (battle_units[i].movement_flags & ABILITY_FLYING) == 0 &&
                    (battle_units[i].movement_flags & ABILITY_MERGING) == 0 &&
                    (battle_units[i].movement_flags & ABILITY_TELEPORTING) == 0 &&
                    (battle_units[i].abilities & ABILITY_NON_CORPOREAL) == 0) {
                    dx = abs(x - battle_units[i].x);
                    dy = abs(y - battle_units[i].y);
                    if (dx > dy) {
                        if (dx <= 2)
                            score = score + 3 - dx;
                    } else if (dy <= 2)
                        score = score + 3 - dy;
                }
                if (battle_units[i].owner == player && battle_units[i].status == BATTLE_ACTIVE &&
                    (battle_units[i].movement_flags & ABILITY_FLYING) == 0 &&
                    (battle_units[i].movement_flags & ABILITY_MERGING) == 0 &&
                    (battle_units[i].movement_flags & ABILITY_TELEPORTING) == 0 &&
                    (battle_units[i].abilities & ABILITY_NON_CORPOREAL) == 0) {
                    dx = abs(x - battle_units[i].x);
                    dy = abs(y - battle_units[i].y);
                    if (dx > dy) {
                        if (dx <= 2)
                            score = score - (3 - dx);
                    } else if (dy <= 2)
                        score = score - (3 - dy);
                }
            }
            if (score > best) {
                best = score;
                *target_x = x;
                *target_y = y;
                result = NOT_A_UNIT;
            }
        }
    }
    return result;
}

/* The computer's target for player's Disrupt, when player attacks a walled city: meant as the first
   standing city wall square of five, stored in *target_x, *target_y with NOT_A_UNIT returned; else returns -1. */
int far Pick_Disrupt_Target(int player, int *target_x, int *target_y)
{
    int result;

    result = -1;
    if (combat_defender != player && combat_map->city_walls == 1) {
        /* BUG: the computer aims Disrupt at one of these squares only when an unrelated value happens
           to be 1, wall or no wall. wall_sections is indexed [y][x], not [y - 10][x - 5] as the field
           is laid out, so these read combat-map bytes past it, not the walls.
           Fixed in CP 1.60 (W585AI). */
        if (combat_map->wall_sections[13][8] == WALL_SECTION_STANDING) {
            *target_x = 8;
            *target_y = 13;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[11][8] == WALL_SECTION_STANDING) {
            *target_x = 8;
            *target_y = 11;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[10][8] == WALL_SECTION_STANDING) {
            *target_x = 8;
            *target_y = 10;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[13][7] == WALL_SECTION_STANDING) {
            *target_x = 7;
            *target_y = 13;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[10][7] == WALL_SECTION_STANDING) {
            *target_x = 7;
            *target_y = 10;
            result = NOT_A_UNIT;
        }
    }
    return result;
}

/* The computer's target for player's Cracks Call: returns the visible enemy battle unit, not Flying, Merging
   or Non Corporeal, with the best Battle_Unit_Rating (meant +30 on a standing wall), its square in *target_x,
   *target_y; else Pick_Disrupt_Target's wall square, returning NOT_A_UNIT; else -1. */
int far Pick_Cracks_Call_Target(int player, int *target_x, int *target_y)
{
    int best, result, score, i;

    best = 0;
    result = -1;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner != player && battle_units[i].status == BATTLE_ACTIVE &&
            (battle_units[i].movement_flags & ABILITY_FLYING) == 0 &&
            (battle_units[i].movement_flags & ABILITY_MERGING) == 0 &&
            (battle_units[i].abilities & ABILITY_NON_CORPOREAL) == 0) {
            if (!Battle_Unit_Is_Visible(i))
                continue;
            score = Battle_Unit_Rating(i);
            /* BUG: the computer's Cracks Call gives the +30 for a unit on a standing wall always to a
               unit at x 5, y 13, whether its wall section stands or is broken, and on any other square
               never, unless a leftover value read there happens to be 1. wall_sections is indexed
               [y][x], not [y - 10][x - 5] as the field is laid out: for y 11 this reads leftover bytes
               at the end of the combat map's block, for y 12 and 13 the header of screen_space's next
               block (the draw list's), whose count of blocks used, read at x 5, y 13, is always 1 */
            if (combat_defender != player && combat_map->city_walls == 1 &&
                battle_units[i].x >= CITY_MIN_X && battle_units[i].x <= CITY_MAX_X - 1 &&
                battle_units[i].y >= CITY_MIN_Y + 1 && battle_units[i].y <= CITY_MAX_Y &&
                combat_map->wall_sections[battle_units[i].y][battle_units[i].x] == WALL_SECTION_STANDING)
                score += 30;
        }
        if (score > best) {
            best = score;
            result = i;
            *target_x = battle_units[i].x;
            *target_y = battle_units[i].y;
        }
    }
    if (combat_defender != player && combat_map->city_walls == 1 && result == -1) {
        /* the same squares, and the same bug, as Pick_Disrupt_Target */
        if (combat_map->wall_sections[13][8] == WALL_SECTION_STANDING) {
            *target_x = 8;
            *target_y = 13;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[11][8] == WALL_SECTION_STANDING) {
            *target_x = 8;
            *target_y = 11;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[10][8] == WALL_SECTION_STANDING) {
            *target_x = 8;
            *target_y = 10;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[13][7] == WALL_SECTION_STANDING) {
            *target_x = 7;
            *target_y = 13;
            result = NOT_A_UNIT;
        } else if (combat_map->wall_sections[10][7] == WALL_SECTION_STANDING) {
            *target_x = 7;
            *target_y = 10;
            result = NOT_A_UNIT;
        }
    }
    return result;
}

/* Picks player's live battle unit of cost 200 or more with the best Battle_Unit_Rating, the more so the
   more it is wounded, else -1. Nothing calls it; Pick_Recall_Hero_Target does the same for heroes. */
int far Unused_Pick_Unit_To_Heal(int player)
{
    int best, result, full_hits, hits_left, i, score;

    best = 0;
    result = -1;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner == player && battle_units[i].status == BATTLE_ACTIVE && battle_units[i].cost >= 200) {
            score = Battle_Unit_Rating(i);
            full_hits = battle_units[i].max_figures * battle_units[i].hit_points;
            hits_left = battle_units[i].figures * battle_units[i].hit_points - battle_units[i].front_figure_damage;
            if (hits_left != 0)
                score = score * full_hits / hits_left;
            if (score > best) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}

/* The computer's target for player's Recall Hero: none (-1) when fighting at player's fortress, else player's
   live hero with the best Battle_Unit_Rating, the more so the more it is wounded, else -1. */
int far Pick_Recall_Hero_Target(int player)
{
    int best, result, full_hits, hits_left, i, score;

    best = 0;
    result = -1;
    /* BUG: once a computer wizard's summoning circle has moved, it may recall a hero from a battle
       at the circle to the square it stands on, and never recalls one from a battle at its
       fortress. This tests wizard_fortresses, but Recall Hero sends a hero to the summoning
       circle. Fixed in CP 1.60 (W717FIX). */
    if (wizard_fortresses[player].x == combat_x && wizard_fortresses[player].y == combat_y &&
        wizard_fortresses[player].plane == combat_plane)
        return result;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner == player && battle_units[i].status == BATTLE_ACTIVE &&
            unit_list[battle_units[i].unit_idx].hero_idx > -1) {
            score = Battle_Unit_Rating(i);
            full_hits = battle_units[i].max_figures * battle_units[i].hit_points;
            hits_left = battle_units[i].figures * battle_units[i].hit_points - battle_units[i].front_figure_damage;
            /* BUG: the computer passes over its strongest heroes when it picks one to recall. The
               rating times the hero's full Hits is an int product, and passes 32767 and turns
               negative at a defense of 13 with 14 Hits. */
            if (hits_left != 0)
                score = score * full_hits / hits_left;
            if (score > best) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}
