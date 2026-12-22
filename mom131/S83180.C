/* Draw_Combat_Spell_Book_Screen(): runs Restore_Back_Page_From_Page_2, then calls Draw_Combat_Spell_Book(16, 10, combat_caster).
   FUN_831CB(caster): casts a combat spell for battle unit caster (below 20) or player caster - 20:
   picks the spell, works out its cost, lets Counter Magic and a node try to stop it, then casts it.
   Warn_Combat_Spell_Not_Castable(spell): returns 1 and shows the matching warning message when spell cannot be cast
   in this combat (no valid target, wrong place, already in effect, too many units), else 0.
   Spell_Resistance_Modifier(spell): returns the modifier a combat curse puts on its target's Resistance roll, 0 for none.
   Combat_Cost_Multiplier(player): returns the multiplier, in tenths, on player's combat casting cost by the combat's
   distance from their fortress (5 there, 10 to 30 farther, 1 for the neutral player).
   Pick_Earth_To_Mud_Target(player, x, y): picks the combat square for player's Earth to Mud, most enemy and fewest own units
   within 2 squares; stores it in *x, *y and returns 99, else -1.
   Pick_Disrupt_Target(player, x, y): meant to pick the first standing city wall square of five for the attacker's Disrupt;
   stores it in *x, *y and returns 99, else -1.
   Pick_Cracks_Call_Target(player, x, y): picks the enemy battle unit for player's Cracks Call, storing its square in *x, *y;
   failing one, the wall square Pick_Disrupt_Target would, returning 99; else -1.
   FUN_854F9(player): returns player's best-rated, most wounded live battle unit of cost 200 or more, else -1.
   Pick_Recall_Hero_Target(player): returns player's best-rated, most wounded live hero for Recall Hero, -1 at player's fortress. */
#include "MOM.H"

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
int far FUN_831CB(int unit)
{
    int spell, amt;
    int v2, v4, v6, v8, va, vc, ve, pl, v12, v14, v16, ret, flag, hits;

    ret = 1;
    flag = 0;
    combat_caster = unit;
    if (unit > 19) {
        pl = unit - 20;
    } else {
        pl = battle_units[unit].owner;
        hits = battle_units[unit].mana;
    }
    if (unit == 25)
        return ret;

    if (pl == 0 && auto_combat == 0) {
        spell = 0;
        flag = 0;
        if (unit < 20) {
            if (battle_units[unit].spell_abilities & 4) { spell = 0x68; flag = 1; }
            if (battle_units[unit].spell_abilities & 2) { spell = 0x60; flag = 1; }
            if (battle_units[unit].spell_abilities & 0x10) { spell = 5; flag = 1; }
            if (battle_units[unit].spell_abilities & 1) { spell = 0x7d; flag = 1; }
            if (battle_units[unit].immunities & 0x1800) {
                if (unit_count < 1000) {
                    Use_Summon_Demons(unit);
                    battle_units[unit].moves = 0;
                    return 1;
                } else {
                    return 0;
                }
            }
        }
        if (spell == 0) {
            v2 = Build_Combat_Spell_Book(unit);
            if (v2 == 0)
                return 0;
            do {
                Save_Combat_Spell_Book_Screen();
                spell = Run_Combat_Spell_Book(unit, &v8);
                if (spell <= 0 || spell_data[spell].type < 0x11) {
                    screen_transition = 3;
                    Save_Combat_Spell_Book_Screen();
                }
            } while (Warn_Combat_Spell_Not_Castable(spell) != 0);
            if (spell_data[spell].type < 0x11 || flag == 1) {
                Draw_Combat_Background();
                Set_Draw_To_Back_Page();
                Draw_Combat_Screen();
                Show_Back_Page();
            }
        }
    } else {
        Calculate_Realm_Threats();
        if (unit < 20 && battle_units[unit].charges > 0 && battle_units[unit].action == 0x6b)
            spell = item_list[wizard_records[pl].heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items[0]].spell;
        else
            spell = AI_Choose_Combat_Spell(unit);
        if (spell > 0 && unit < 20) {
            battle_units[unit].target_idx = unit;
            if (battle_units[unit].owner != 0)
                ai_idle_turns = -1;
        }
    }

    if (spell != 0) {
        if (spell_data[spell].type >= 0x11 && flag == 0) {
            if (pl == 0 && auto_combat == 0) {
                v2 = wizard_records[0].casting_cost_left;
                v4 = wizard_records[0].casting_spell;
                wizard_records[0].casting_spell = spell;
                if (unit > 19)
                    wizard_records[0].casting_cost_left = Calculate_Spell_Cost(0, spell, 1);
                else
                    wizard_records[0].casting_cost_left = spell_data[spell].cost;
                amt = Run_Combat_Additional_Power(spell, v8, unit);
                if (unit > 19)
                    v6 = amt - (int)(amt * (long)Spell_Cost_Reduction(pl, spell) / 100);
                else
                    v6 = amt;
                wizard_records[0].casting_cost_left = v2;
                wizard_records[0].casting_spell = v4;
                Draw_Combat_Background();
                Set_Draw_To_Back_Page();
                Draw_Combat_Screen();
                Show_Back_Page();
            } else {
                if (unit > 19) {
                    amt = wizard_records[pl].combat_skill_left;
                    if (spell_data[spell].cost << 2 < amt)
                        amt = spell_data[spell].cost << 2;
                    v12 = Combat_Cost_Multiplier(pl);
                    if ((int)(10L * wizard_records[pl].mana / v12) < amt + spell_data[spell].cost)
                        amt = (int)(10L * wizard_records[pl].mana / v12) - spell_data[spell].cost;
                } else {
                    amt = hits - spell_data[spell].cost;
                    if (spell_data[spell].cost << 2 < amt)
                        amt = spell_data[spell].cost << 2;
                }
                v14 = spell_data[spell].cost;
                v12 = 0;
                if (spell == 0xa7 || spell == 0x40)
                    v12 = (Roll_Die(amt / 5 + 1) - 1) * 5;
                else if (spell == 0x30)
                    v12 = (Roll_Die(amt / 5 + 1) - 1) * 5;
                else
                    v12 = amt;
                amt = v14 + v12;
                if (unit > 19)
                    v6 = amt - (int)(amt * (long)Spell_Cost_Reduction(pl, spell) / 100);
                else
                    v6 = amt;
            }
        } else {
            if (unit > 19)
                amt = Calculate_Spell_Cost(pl, spell, 1);
            else
                amt = spell_data[spell].cost;
            v6 = amt;
        }

        if (spell != 5 || flag != 1) {
            if (pl == combat_attacker) {
                vc = 0x15;
                v16 = combat_defender;
            } else {
                vc = 0x14;
                v16 = combat_attacker;
            }
            if (combat_wide_enchantments[vc] > 0) {
                if (Roll_Spell_Fizzle(combat_wide_enchantments[vc], amt, pl, spell_data[spell].realm)) {
                    Set_Draw_To_Back_Page();
                    Draw_Combat_Screen();
                    Show_Back_Page();
                    Copy_Shown_Page_To_Back_Page();
                    Show_Spell_Fizzle_Message(unit, v16, spell, "Counter Magic");
                    if (unit > 19) {
                        vc = Combat_Cost_Multiplier(unit - 20);
                        wizard_records[unit - 20].combat_skill_left -= v6;
                        wizard_records[unit - 20].mana -= v6 * vc / 10;
                    } else {
                        if (flag == 1) {
                            if (spell == 0x68) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 4;
                            if (spell == 0x60) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 2;
                            if (spell == 0x7d) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 1;
                        } else {
                            if (battle_units[unit].charges > 0 &&
                                item_list[wizard_records[pl].heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items[0]].spell == spell)
                                battle_units[unit].charges = battle_units[unit].charges - 1;
                            else
                                hits -= v6;
                            if (hits < 0)
                                hits = 0;
                        }
                        battle_units[unit].moves = 0;
                    }
                    ret = 2;
                    spell = -1;
                }
                combat_wide_enchantments[vc] = combat_wide_enchantments[vc] - 5;
                if (combat_wide_enchantments[vc] < 0) {
                    combat_wide_enchantments[vc] = 0;
                    List_Combat_Enchantment_Icons();
                }
            }

            if (combat_map->structure == 9)
                vc = 1;
            else if (combat_map->structure == 10)
                vc = 2;
            else if (combat_map->structure == 11)
                vc = 0;
            else
                vc = -1;
            if (pl < num_players && wizard_records[pl].node_mastery > 0)
                vc = -1;

            if (vc > -1 && spell > -1 && spell_data[spell].realm != vc) {
                if (Roll_Spell_Fizzle(0x32, amt, pl, spell_data[spell].realm)) {
                    Set_Draw_To_Back_Page();
                    Draw_Combat_Screen();
                    Show_Back_Page();
                    Copy_Shown_Page_To_Back_Page();
                    Show_Spell_Fizzle_Message(unit, 5, spell, "");
                    if (unit > 19) {
                        vc = Combat_Cost_Multiplier(unit - 20);
                        wizard_records[unit - 20].combat_skill_left -= amt;
                        wizard_records[unit - 20].mana -= amt * vc / 10;
                    } else {
                        if (flag == 1) {
                            if (spell == 0x68) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 4;
                            if (spell == 0x60) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 2;
                            if (spell == 0x7d) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 1;
                        } else {
                            if (battle_units[unit].charges > 0 &&
                                item_list[wizard_records[pl].heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items[0]].spell == spell)
                                battle_units[unit].charges = battle_units[unit].charges - 1;
                            else
                                hits -= v6;
                            if (hits < 0)
                                hits = 0;
                        }
                        battle_units[unit].moves = 0;
                    }
                    ret = 2;
                    spell = 0;
                }
            }
        }
    }

    if (spell > 0) {
        if (spell_data[spell].type != 10 && spell_data[spell].type != 0x15 &&
            spell_data[spell].type != 0x13 && spell_data[spell].type != 2 && spell != 0xc3) {
            if (pl == 0 && auto_combat == 0) {
                va = Select_Combat_Spell_Target(spell, &vc, &ve);
            } else {
                va = Pick_Combat_Spell_Target(spell, pl, &vc, &ve);
                if (va != 99) {
                    vc = battle_units[va].x;
                    ve = battle_units[va].y;
                }
            }
        } else {
            va = 99;
            vc = 0;
            ve = 0;
        }
        if (va != 999) {
            Apply_Combat_Spell(spell, va, unit, vc, ve, amt, 1);
            ret = 2;
            if (unit > 19) {
                vc = Combat_Cost_Multiplier(unit - 20);
                wizard_records[unit - 20].combat_skill_left -= v6;
                wizard_records[unit - 20].mana -= v6 * vc / 10;
            } else {
                if (flag == 1) {
                    if (spell == 0x68) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 4;
                    if (spell == 5) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 0x10;
                    if (spell == 0x60) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 2;
                    if (spell == 0x7d) battle_units[unit].spell_abilities = battle_units[unit].spell_abilities ^ 1;
                } else {
                    if (battle_units[unit].charges > 0 &&
                        item_list[wizard_records[pl].heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items[0]].spell == spell)
                        battle_units[unit].charges = battle_units[unit].charges - 1;
                    else
                        hits -= v6;
                    if (hits < 0)
                        hits = 0;
                }
                battle_units[unit].moves = 0;
            }
        }
    }

    if (unit < 20) {
        battle_units[unit].mana = hits;
        if (hits < 3 && battle_units[unit].ammo == 0) {
            battle_units[unit].range = 0;
            battle_units[unit].ranged_attack_type = -1;
        }
    }
    return ret;
}

/* Runs the combat spell book for caster (a battle unit, or 20 + the player), two pages at a time, until the
   player picks a spell that can be cast here or closes the book (0); returns the spell, its place (0-11) in *slot. */
int far Run_Combat_Spell_Book(int caster, int *slot)
{
    int i, x, done, input, y, close_button, spell, picked_slot, next_button, prev_button, cost;
    int spell_fields[12];      /* the left page's six rows, then the right page's */

    Load_Picture_Base_Palette(spell_book_picture);
    Reset_Color_Cycle();
    Mark_Space(screen_space);
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
    for (i = 0; i < 6; i++) {
        realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
        Draw_Picture_To_Bitmap(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
    }
    spell_book_mode = 1;
    cur_spell_book_page = combat_spell_book_page;
    Set_Redraw_Routine(Draw_Combat_Spell_Book_Screen, 2);
    Load_LBX_Records_To_Buffer("hlpentry", 0, (char *)help_regions, 0, 15, 10);
    Set_Help_Regions(help_regions, 15);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Shadow_Down(0, 3, 0, 0);
    Clear_Controls();
    x = 16;
    y = 12;
    for (i = 0; i < 6; i++)
        spell_fields[i] = Add_Click_Area(x + 0x10, y + i * 22 + 0x11, x + 0x89, y + i * 22 + 0x22, "", -1);
    for (i = 0; i < 6; i++)
        spell_fields[i + 6] = Add_Click_Area(x + 0x94, y + i * 22 + 0x11, x + 0x10c, y + i * 22 + 0x22, "", -1);
    close_button = Add_Click_Area(x + 0x9f, y + 0x9a, x + 0xb1, y + 0xb7, (char *)-1, -1);
    next_button = Add_Click_Area(x + 0x103, y + 2, x + 0x110, y + 0xf, "F", -1);
    prev_button = Add_Click_Area(x + 0xd, y + 2, x + 0x1a, y + 0xe, "B", -1);
    done = 0;
    while (done == 0) {
        input = Get_Input();
        if (input == close_button) {
            Play_Click_Sound_2();
            done = 1;
            spell = 0;
        }
        for (i = 0; i < 6; i++) {
            if (spell_book_pages[cur_spell_book_page].num_spells > i)
                help_regions[i + 3].help_entry = abs(spell_book_pages[cur_spell_book_page].spells[i]);
            else
                help_regions[i + 3].help_entry = -1;
        }
        for (i = 0; i < 6; i++) {
            if (spell_book_pages[cur_spell_book_page + 1].num_spells > i)
                help_regions[i + 9].help_entry = abs(spell_book_pages[cur_spell_book_page + 1].spells[i]);
            else
                help_regions[i + 9].help_entry = -1;
        }
        /* Animate_Casting_Book_Page_Turn makes its own bitmaps in screen_space: these are freed before it and made again after */
        if (input == next_button && num_spell_book_pages - 2 > cur_spell_book_page) {
            Undo_Space_To_Mark(screen_space);
            Play_Click_Sound_2();
            Animate_Casting_Book_Page_Turn(1, 1, caster);
            cur_spell_book_page += 2;
            Mark_Space(screen_space);
            work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
            for (i = 0; i < 6; i++) {
                realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
                Draw_Picture_To_Bitmap(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
            }
        }
        if (input == prev_button && cur_spell_book_page > 1) {
            Undo_Space_To_Mark(screen_space);
            Play_Click_Sound_2();
            Animate_Casting_Book_Page_Turn(0, 1, caster);
            cur_spell_book_page -= 2;
            Mark_Space(screen_space);
            work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
            for (i = 0; i < 6; i++) {
                realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
                Draw_Picture_To_Bitmap(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
            }
        }
        for (i = 0; i < 12; i++) {
            if (spell_fields[i] != input)
                continue;
            if (i < 6) {
                if (spell_book_pages[cur_spell_book_page].num_spells > i) {
                    Play_Click_Sound();
                    picked_slot = i;
                    spell = spell_book_pages[cur_spell_book_page].spells[i];
                } else
                    spell = -1;
            } else {
                if (spell_book_pages[cur_spell_book_page + 1].num_spells > i - 6) {
                    Play_Click_Sound();
                    spell = spell_book_pages[cur_spell_book_page + 1].spells[i - 6];
                    picked_slot = i;
                } else
                    spell = -1;
            }
            /* battle unit 19 is costed as the human wizard, as in Draw_Combat_Spell_Book_Page */
            if (caster < 19)
                cost = spell_data[abs(spell)].cost;
            else
                cost = Calculate_Spell_Cost(0, abs(spell), 1);
            /* at sea, only creatures that fly or are non corporeal can be summoned */
            /* BUG: unlike Build_Combat_Spell_Book and Draw_Combat_Spell_Book_Page, nothing here refuses
               Cracks Call (11) at sea, so the player can cast it in a sea battle although the book shows it uncastable */
            if (spell_data[abs(spell)].type == 0 && combat_terrain == 6 &&
                (unit_types[spell_data[abs(spell)].f_20.w].movement_flags & 8) == 0 &&
                (unit_types[spell_data[abs(spell)].f_20.w].abilities & 0x800) == 0)
                spell = -1;
            /* city enchantments and Wall of Stone only for the player defending a city */
            if ((spell_data[abs(spell)].type == 2 || abs(spell) == 3) &&
                (combat_attacker == 0 || combat_target_type != 1))
                spell = -1;
            /* a spell over the casting limit only from the hero's item, which pays with a charge */
            /* BUG: the item's charges are not checked as FUN_831CB checks them, so a hero who also knows a spent
               item's spell may cast it beyond their mana; for a unit that is no hero a stray item, heroes[-1]'s, is read */
            if (cost > casting_limit && (caster > 19 ||
                item_list[wizard_records[battle_units[caster].owner].heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell != spell))
                spell = -1;
            if (spell > -1)
                done = 1;
        }
        if (done == 0) {
            Clear_Controls();
            x = 16;
            y = 12;
            for (i = 0; i < 6; i++)
                spell_fields[i] = Add_Click_Area(x + 0x10, y + i * 22 + 0x11, x + 0x89, y + i * 22 + 0x22, "", -1);
            for (i = 0; i < 6; i++)
                spell_fields[i + 6] = Add_Click_Area(x + 0x94, y + i * 22 + 0x11, x + 0x10c, y + i * 22 + 0x22, "", -1);
            close_button = Add_Click_Area(x + 0x9f, y + 0x9a, x + 0xb1, y + 0xb7, "\x1b", -1);
            next_button = Add_Click_Area(x + 0x103, y + 2, x + 0x110, y + 0xf, "F", -1);
            prev_button = Add_Click_Area(x + 0xd, y + 2, x + 0x1a, y + 0xe, "B", -1);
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
   vortexes, already in effect), else 0. */
int far Warn_Combat_Spell_Not_Castable(int spell)
{
    int i, found, cannot_cast, num_own_units;

    cannot_cast = 0;
    if (spell == 0x29a)                 /* 666, a stand-in value; the spell book never gives it */
        return 1;
    if (spell <= 0)                     /* cancelled */
        return 0;
    if (spell == 0x69 && num_vortexes == 10) {          /* Magic Vortex: all 10 vortexes in play */
        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x4c, 1, 0x96);
        Show_Alt_Warning(message_buffer);
        cannot_cast = 1;
    }
    if (spell == 0x2f && wizard_records[0].casting_spell == 0xd6) {    /* Word of Recall while casting Spell of Return */
        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x55, 1, 0x96);
        Show_Alt_Warning(message_buffer);
        cannot_cast = 1;
    }
    /* BUG: the target checks for Recall Hero, Star Fires and spell types 15 and 16 below count fallen
       battle units too, so when only fallen targets are left the spell is not refused, and the player
       gets a target cursor with nothing to target and must cancel */
    if (spell == 0xcd) {                                /* Recall Hero */
        found = 0;
        if (wizard_records[0].casting_spell == 0xd6) {  /* banished: casting Spell of Return */
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x55, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else if (combat_x == wizard_records[0].summoning_circle_x && combat_y == wizard_records[0].summoning_circle_y && combat_plane == wizard_records[0].summoning_circle_plane) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x4d, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else {
            for (i = 0; i < num_battle_units && found == 0; i++)
                if (battle_units[i].owner == 0 && unit_list[battle_units[i].unit_idx].hero_idx > -1)
                    found = 1;
            if (found == 0) {                           /* no hero of the player's */
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x4e, 1, 0x96);
                Show_Alt_Warning(message_buffer);
                cannot_cast = 1;
            }
        }
    }
    if (spell == 0x7a) {                                /* Star Fires: needs an enemy Death or Chaos unit */
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner != 0 && (battle_units[i].race == 0x14 || battle_units[i].race == 0x12))
                found = 1;
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x4f, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell == 0xc3) {                                /* Animate Dead: a fallen unit to raise, room for one more */
        found = 0;
        num_own_units = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == 0)
                num_own_units++;
            /* fallen but not destroyed (6), not a Death creature, an enemy with Magic Immunity (0x20),
               a hero or a combat summon (plane 9) */
            if (battle_units[i].status > 0 && battle_units[i].status != 6 && battle_units[i].race != 0x14 &&
                ((battle_units[i].immunities & 0x20) == 0 || battle_units[i].owner == 0) &&
                unit_list[battle_units[i].unit_idx].hero_idx == -1 && unit_list[battle_units[i].unit_idx].plane != 9)
                found = 1;
        }
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x50, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else if (num_own_units == 9) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x54, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell == 0x89) {                                /* Raise Dead: an own fallen non-fantastic unit, room for one more */
        found = 0;
        num_own_units = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == 0)
                num_own_units++;
            if (battle_units[i].status > 0 && battle_units[i].owner == 0 && battle_units[i].race < 0xf &&
                battle_units[i].status != 6 && unit_list[battle_units[i].unit_idx].plane != 9)
                found = 1;
        }
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x51, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else if (num_own_units == 9) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x54, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    /* a combat enchantment (not Holy Word, Death Spell, Flame Strike or Call Chaos) already on the player's side */
    if ((spell_data[spell].type == 10 || spell_data[spell].type == 0x15) &&
        spell != 0x96 && spell != 0xc2 && spell != 0x6d && spell != 0x73) {
        if (combat_attacker == 0)       /* found here is the player's side: 0 attacker, 1 defender */
            found = 0;
        else
            found = 1;
        if (combat_wide_enchantments[spell_data[spell].f_20.w + found] > 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x52, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell_data[spell].type == 0xf) {                /* for own non-fantastic units only */
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner == 0 && battle_units[i].race < 0xf)
                found = 1;
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x53, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell_data[spell].type == 0x10) {               /* for enemy non-fantastic units only */
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner != 0 && battle_units[i].race < 0xf)
                found = 1;
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x53, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        }
    }
    if (spell_data[spell].type == 0) {                  /* summoning */
        if (unit_count == 1000) {                       /* the unit list is full */
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x32, 1, 0x96);
            Show_Alt_Warning(message_buffer);
            cannot_cast = 1;
        } else {
            num_own_units = 0;
            for (i = 0; i < num_battle_units; i++)
                if (battle_units[i].owner == 0 && battle_units[i].status == 0)
                    num_own_units++;
            if (num_own_units == 9) {
                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x54, 1, 0x96);
                Show_Alt_Warning(message_buffer);
                cannot_cast = 1;
            }
        }
    }
    return cannot_cast;
}
/* Returns the modifier a combat curse puts on its target's Resistance roll (negative makes it harder
   to resist), 0 for a spell with none. */
int far Spell_Resistance_Modifier(int spell)
{
    int modifier;

    modifier = 0;
    if (spell == 0x58) modifier = 0;    /* Shatter */
    if (spell == 0x59) modifier = -1;   /* Warp Creature */
    if (spell == 0xa2) modifier = -2;   /* Weakness */
    if (spell == 0xa5) modifier = -2;   /* Black Sleep */
    if (spell == 0xac) modifier = -1;   /* Possession */
    if (spell == 0xbb) modifier = -1;   /* Black Wind */
    if (spell == 0xa8) modifier = 1;    /* Terror */
    if (spell == 0xb6) modifier = 1;    /* Wrack */
    if (spell == 0xc0) modifier = -5;   /* Word of Death */
    if (spell == 0xc2) modifier = -2;   /* Death Spell */
    if (spell == 0xc7) modifier = 0;    /* Death Wish */
    if (spell == 0x86) modifier = -4;   /* Dispel Evil */
    if (spell == 0x96) modifier = -2;   /* Holy Word */
    if (spell == 0x16) modifier = 0;    /* Petrify */
    if (spell == 0x35) modifier = 0;    /* Vertigo */
    if (spell == 0x40) modifier = -3;   /* Banish */
    if (spell == 0x2e) modifier = -4;   /* Confusion */
    if (spell == 0x44) modifier = -5;   /* Stasis */
    if (spell == 0x49) modifier = -2;   /* Creature Binding */
    if (spell == 0x4b) modifier = -3;   /* Great Unsummoning */
    return modifier;
}
/* Returns the multiplier, in tenths, on player's combat casting cost by the combat's distance from
   their fortress: 5 there, 10 to 30 farther (30 on the other plane; Channeler counts as near), 1 for
   the neutral player 5. */
int far Combat_Cost_Multiplier(int player)
{
    int dy, dx, dist;

    if (player == 5)
        return 1;
    if (wizard_fortresses[player].plane != combat_plane) {
        dist = 30;
    } else {
        dy = abs(wizard_fortresses[player].y - combat_y);
        dx = abs(wizard_fortresses[player].x - combat_x);
        if (dx > 30)                    /* the map wraps east to west */
            dx = 60 - dx;
        if (dx < dy)
            dist = dy;
        else
            dist = dx;
    }
    if (dist == 0) {
        return 5;
    } else {                            /* the else and the reused dx are as the bytes need */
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
/* Picks the combat square for player's Earth to Mud: the one with the most enemy and fewest own
   units (of those without movement flags 8, 0x10, 0x80 or ability 0x800) within 2 squares, nearer
   counting more. Stores it in *target_x, *target_y and returns 99; -1 if none scores above 0 or
   combat_terrain is 6. */
int far Pick_Earth_To_Mud_Target(int player, int *target_x, int *target_y)
{
    int dx, dy, result, x, y, best, i, score;

    result = -1;
    best = 0;
    if (combat_terrain == 6)
        return -1;
    for (x = 0; x < 21; x++) {
        for (y = 0; y < 22; y++) {
            score = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].owner != player && battle_units[i].status == 0 &&
                    (battle_units[i].movement_flags & 8) == 0 && (battle_units[i].movement_flags & 0x80) == 0 &&
                    (battle_units[i].movement_flags & 0x10) == 0 && (battle_units[i].abilities & 0x800) == 0) {
                    dx = abs(x - battle_units[i].x);
                    dy = abs(y - battle_units[i].y);
                    if (dx > dy) {
                        if (dx <= 2)
                            score = score + 3 - dx;
                    } else if (dy <= 2)
                        score = score + 3 - dy;
                }
                if (battle_units[i].owner == player && battle_units[i].status == 0 &&
                    (battle_units[i].movement_flags & 8) == 0 && (battle_units[i].movement_flags & 0x80) == 0 &&
                    (battle_units[i].movement_flags & 0x10) == 0 && (battle_units[i].abilities & 0x800) == 0) {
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
                result = 99;
            }
        }
    }
    return result;
}
/* Picks the city wall square for the attacking player's Disrupt: meant as the first standing one of
   five fixed squares, stored in *target_x, *target_y with 99 returned; else returns -1. */
int far Pick_Disrupt_Target(int player, int *target_x, int *target_y)
{
    int result;

    result = -1;
    if (combat_defender != player && combat_map->city_walls == 1) {
        /* indexed [y][x], not [y - 10][x - 5] as the field is laid out, so these read past
           wall_sections, not the walls: a quirk of the original */
        if (combat_map->wall_sections[13][8] == 1) {
            *target_x = 8;
            *target_y = 13;
            result = 99;
        } else if (combat_map->wall_sections[11][8] == 1) {
            *target_x = 8;
            *target_y = 11;
            result = 99;
        } else if (combat_map->wall_sections[10][8] == 1) {
            *target_x = 8;
            *target_y = 10;
            result = 99;
        } else if (combat_map->wall_sections[13][7] == 1) {
            *target_x = 7;
            *target_y = 13;
            result = 99;
        } else if (combat_map->wall_sections[10][7] == 1) {
            *target_x = 7;
            *target_y = 10;
            result = 99;
        }
    }
    return result;
}
/* The computer's target for player's Cracks Call: the visible enemy battle unit, not Flying, Merging or Non
   Corporeal, with the best Battle_Unit_Rating (meant +30 on a standing wall), its square in *target_x,
   *target_y; else Pick_Disrupt_Target's wall square, returning 99; else -1. */
int far Pick_Cracks_Call_Target(int player, int *target_x, int *target_y)
{
    int best, result, score, i;

    best = 0;
    result = -1;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner != player && battle_units[i].status == 0 &&
            (battle_units[i].movement_flags & 8) == 0 &&        /* Flying */
            (battle_units[i].movement_flags & 0x80) == 0 &&     /* Merging */
            (battle_units[i].abilities & 0x800) == 0) {         /* Non Corporeal */
            if (!Battle_Unit_Is_Visible(i))
                continue;
            score = Battle_Unit_Rating(i);
            /* indexed [y][x], not [y - 10][x - 5] as the field is laid out, so this reads past
               wall_sections, not the walls: a quirk of the original */
            if (combat_defender != player && combat_map->city_walls == 1 &&
                battle_units[i].x >= 5 && battle_units[i].x <= 7 &&
                battle_units[i].y >= 11 && battle_units[i].y <= 13 &&
                combat_map->wall_sections[battle_units[i].y][battle_units[i].x] == 1)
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
        /* the same squares, and the same quirk, as Pick_Disrupt_Target */
        if (combat_map->wall_sections[13][8] == 1) {
            *target_x = 8;
            *target_y = 13;
            result = 99;
        } else if (combat_map->wall_sections[11][8] == 1) {
            *target_x = 8;
            *target_y = 11;
            result = 99;
        } else if (combat_map->wall_sections[10][8] == 1) {
            *target_x = 8;
            *target_y = 10;
            result = 99;
        } else if (combat_map->wall_sections[13][7] == 1) {
            *target_x = 7;
            *target_y = 13;
            result = 99;
        } else if (combat_map->wall_sections[10][7] == 1) {
            *target_x = 7;
            *target_y = 10;
            result = 99;
        }
    }
    return result;
}
/* Picks player's live battle unit of cost 200 or more with the best Battle_Unit_Rating, the more so the
   more it is wounded, else -1. Nothing calls it; Pick_Recall_Hero_Target does the same for heroes. */
int far FUN_854F9(int player)
{
    int best, result, full_hits, hits_left, i, score;

    best = 0;
    result = -1;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner == player && battle_units[i].status == 0 && battle_units[i].cost >= 200) {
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
    if (wizard_fortresses[player].x == combat_x && wizard_fortresses[player].y == combat_y &&
        wizard_fortresses[player].plane == combat_plane)
        return result;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner == player && battle_units[i].status == 0 &&
            unit_list[battle_units[i].unit_idx].hero_idx > -1) {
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



