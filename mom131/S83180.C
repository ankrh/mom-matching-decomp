/* FUN_83180(): runs FUN_F2840, Set_Draw_To_Back_Page and FUN_767A0, calls FUN_13913(16, 10, spell_book_picture), then Save_Back_Page_To_Page_2.
   FUN_831AD(): runs Restore_Back_Page_From_Page_2, then calls FUN_923B5(16, 10, combat_caster).
   FUN_831CB(caster): casts a combat spell for battle unit caster (below 20) or player caster - 20:
   picks the spell, works out its cost, lets Counter Magic and a node try to stop it, then casts it.
   FUN_83F12(unit, slot): runs the combat spellbook for unit, paging two pages at a time, until a
   castable spell (or cancel, 0) is picked; stores the picked slot in *slot and returns the spell.
   FUN_846C8(spell): returns 1 and shows the matching warning message when spell cannot be cast
   in this combat (no valid target, wrong place, already in effect, too many units), else 0.
   FUN_84DF8(spell): returns the fixed modifier (0, 1 or -1 to -5) for one of twenty listed spells, else 0.
   FUN_84EAD(pl): returns player pl's combat casting cost factor in tenths: 1 for player 5, 5 at distance 0
   from the combat location, else 10 plus 5 per step of 5 past distance 5 (30 on another plane), distance 2 if f_3E is set.
   FUN_84F81(pl, x, y): returns -1 when combat_terrain is 6; otherwise scores every square of the 21x22 combat grid (+3-d for
   each eligible enemy of pl, -(3-d) for each of pl's own, within distance 2), stores the best in *x, *y and returns 99, or -1 if no score is above 0.
   FUN_851E5(pl, x, y): for a player pl other than combat_defender, when combat_map->f_1556 is 1, stores the fixed square of the first set
   flag of five in combat_map->f_1558 ((8,13), (8,11), (8,10), (7,13) or (7,10)) in *x, *y and returns 99; else returns -1.
   FUN_8528D(pl, x, y): picks the eligible enemy battle unit of pl with the best FUN_BB9DF score (+30 on a flagged combat_map->f_1558
   square at x 5-7, y 11-13), stores its square in *x, *y and returns its index; failing one, tries the same fixed squares as FUN_851E5, else -1.
   FUN_854F9(pl): returns the index of pl's live battle unit with f_08 at least 200 and the best FUN_BB9DF score scaled by
   f_13*f_10 / (f_0D*f_10 - f_39), or -1 if none scores above 0.
   FUN_85606(pl): returns -1 when pl's wizard_fortresses location is the combat location; otherwise like FUN_854F9, but over pl's live
   battle units whose unit_list type has f_06 above -1. */
#include "MOM.H"

void far FUN_83180(void)
{
    FUN_F2840();
    Set_Draw_To_Back_Page();
    FUN_767A0();
    FUN_13913(16, 10, spell_book_picture);
    Save_Back_Page_To_Page_2();
}

void far FUN_831AD(void)
{
    Restore_Back_Page_From_Page_2();
    FUN_923B5(16, 10, combat_caster);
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
                    FUN_87BAA(unit);
                    battle_units[unit].moves = 0;
                    return 1;
                } else {
                    return 0;
                }
            }
        }
        if (spell == 0) {
            v2 = FUN_9122D(unit);
            if (v2 == 0)
                return 0;
            do {
                FUN_83180();
                spell = FUN_83F12(unit, &v8);
                if (spell <= 0 || spell_data[spell].type < 0x11) {
                    screen_transition = 3;
                    FUN_83180();
                }
            } while (FUN_846C8(spell) != 0);
            if (spell_data[spell].type < 0x11 || flag == 1) {
                FUN_F2840();
                Set_Draw_To_Back_Page();
                FUN_767A0();
                FUN_06DC3();
            }
        }
    } else {
        FUN_BBB4E();
        if (unit < 20 && battle_units[unit].charges > 0 && battle_units[unit].action == 0x6b)
            spell = item_list[wizard_records[pl].heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items[0]].spell;
        else
            spell = FUN_B9B60(unit);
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
                    wizard_records[0].casting_cost_left = FUN_9807C(0, spell, 1);
                else
                    wizard_records[0].casting_cost_left = spell_data[spell].cost;
                amt = FUN_B54BD(spell, v8, unit);
                if (unit > 19)
                    v6 = amt - (int)(amt * (long)FUN_98189(pl, spell) / 100);
                else
                    v6 = amt;
                wizard_records[0].casting_cost_left = v2;
                wizard_records[0].casting_spell = v4;
                FUN_F2840();
                Set_Draw_To_Back_Page();
                FUN_767A0();
                FUN_06DC3();
            } else {
                if (unit > 19) {
                    amt = wizard_records[pl].combat_skill_left;
                    if (spell_data[spell].cost << 2 < amt)
                        amt = spell_data[spell].cost << 2;
                    v12 = FUN_84EAD(pl);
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
                    v12 = (FUN_0FFA8(amt / 5 + 1) - 1) * 5;
                else if (spell == 0x30)
                    v12 = (FUN_0FFA8(amt / 5 + 1) - 1) * 5;
                else
                    v12 = amt;
                amt = v14 + v12;
                if (unit > 19)
                    v6 = amt - (int)(amt * (long)FUN_98189(pl, spell) / 100);
                else
                    v6 = amt;
            }
        } else {
            if (unit > 19)
                amt = FUN_9807C(pl, spell, 1);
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
                if (FUN_AEA76(combat_wide_enchantments[vc], amt, pl, spell_data[spell].realm)) {
                    Set_Draw_To_Back_Page();
                    FUN_767A0();
                    FUN_06DC3();
                    FUN_127E3();
                    FUN_AE73A(unit, v16, spell, "Counter Magic");
                    if (unit > 19) {
                        vc = FUN_84EAD(unit - 20);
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
                if (FUN_AEA76(0x32, amt, pl, spell_data[spell].realm)) {
                    Set_Draw_To_Back_Page();
                    FUN_767A0();
                    FUN_06DC3();
                    FUN_127E3();
                    FUN_AE73A(unit, 5, spell, "");
                    if (unit > 19) {
                        vc = FUN_84EAD(unit - 20);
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
                va = FUN_85BF7(spell, &vc, &ve);
            } else {
                va = FUN_80330(spell, pl, &vc, &ve);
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
            FUN_81DBE(spell, va, unit, vc, ve, amt, 1);
            ret = 2;
            if (unit > 19) {
                vc = FUN_84EAD(unit - 20);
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

int far FUN_83F12(int unit, int *slot)
{
    int i, x, done, input, y, ok, result, idx, next, prev, cost, right[6], left[6];

    FUN_138DC(spell_book_picture);
    Reset_Color_Cycle();
    FUN_07CC2(screen_space);
    work_picture_buf1 = ((int (far *)(int, int))FUN_07E1C)(screen_space, 0x442);
    for (i = 0; i < 6; i++) {
        realm_bar_pictures[i] = ((int (far *)(int, int))FUN_07E1C)(screen_space, 4);
        FUN_13BBB(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
    }
    spell_book_mode = 1;
    cur_spell_book_page = combat_spell_book_page;
    Set_Redraw_Routine(FUN_831AD, 2);
    FUN_08C3F("hlpentry", 0, (char *)help_regions, 0, 15, 10);
    Set_Help_Regions(help_regions, 15);
    FUN_0C62F(0);
    FUN_0C54E(0, 3, 0, 0);
    Clear_Controls();
    x = 16;
    y = 12;
    for (i = 0; i < 6; i++)
        left[i] = Add_Click_Area(x + 0x10, y + i * 22 + 0x11, x + 0x89, y + i * 22 + 0x22, "", -1);
    for (i = 0; i < 6; i++)
        right[i] = Add_Click_Area(x + 0x94, y + i * 22 + 0x11, x + 0x10c, y + i * 22 + 0x22, "", -1);
    ok = Add_Click_Area(x + 0x9f, y + 0x9a, x + 0xb1, y + 0xb7, (char *)-1, -1);
    next = Add_Click_Area(x + 0x103, y + 2, x + 0x110, y + 0xf, "F", -1);
    prev = Add_Click_Area(x + 0xd, y + 2, x + 0x1a, y + 0xe, "B", -1);
    done = 0;
    while (done == 0) {
        input = FUN_1FC38();
        if (input == ok) {
            FUN_0722B();
            done = 1;
            result = 0;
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
        if (input == next && num_spell_book_pages - 2 > cur_spell_book_page) {
            FUN_07CF0(screen_space);
            FUN_0722B();
            FUN_92548(1, 1, unit);
            cur_spell_book_page += 2;
            FUN_07CC2(screen_space);
            work_picture_buf1 = ((int (far *)(int, int))FUN_07E1C)(screen_space, 0x442);
            for (i = 0; i < 6; i++) {
                realm_bar_pictures[i] = ((int (far *)(int, int))FUN_07E1C)(screen_space, 4);
                FUN_13BBB(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
            }
        }
        if (input == prev && cur_spell_book_page > 1) {
            FUN_07CF0(screen_space);
            FUN_0722B();
            FUN_92548(0, 1, unit);
            cur_spell_book_page -= 2;
            FUN_07CC2(screen_space);
            work_picture_buf1 = ((int (far *)(int, int))FUN_07E1C)(screen_space, 0x442);
            for (i = 0; i < 6; i++) {
                realm_bar_pictures[i] = ((int (far *)(int, int))FUN_07E1C)(screen_space, 4);
                FUN_13BBB(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
            }
        }
        for (i = 0; i < 12; i++) {
            if (left[i] == input) {
                if (i < 6) {
                    if (spell_book_pages[cur_spell_book_page].num_spells > i) {
                        FUN_071FF();
                        idx = i;
                        result = spell_book_pages[cur_spell_book_page].spells[i];
                    } else
                        result = -1;
                } else {
                    if (spell_book_pages[cur_spell_book_page + 1].num_spells > i - 6) {
                        FUN_071FF();
                        result = spell_book_pages[cur_spell_book_page + 1].spells[i - 6];
                        idx = i;
                    } else
                        result = -1;
                }
                if (unit < 19)
                    cost = spell_data[abs(result)].cost;
                else
                    cost = FUN_9807C(0, abs(result), 1);
                if (spell_data[abs(result)].type == 0 && combat_terrain == 6 &&
                    (unit_types[spell_data[abs(result)].f_20.w].movement_flags & 8) == 0 &&
                    (unit_types[spell_data[abs(result)].f_20.w].abilities & 0x800) == 0)
                    result = -1;
                if ((spell_data[abs(result)].type == 2 || abs(result) == 3) &&
                    (combat_attacker == 0 || combat_target_type != 1))
                    result = -1;
                if (cost > casting_limit && (unit > 19 ||
                    item_list[wizard_records[battle_units[unit].owner].heroes[unit_list[battle_units[unit].unit_idx].hero_idx].items[0]].spell != result))
                    result = -1;
                if (result > -1)
                    done = 1;
            }
        }
        if (done == 0) {
            Clear_Controls();
            x = 16;
            y = 12;
            for (i = 0; i < 6; i++)
                left[i] = Add_Click_Area(x + 0x10, y + i * 22 + 0x11, x + 0x89, y + i * 22 + 0x22, "", -1);
            for (i = 0; i < 6; i++)
                right[i] = Add_Click_Area(x + 0x94, y + i * 22 + 0x11, x + 0x10c, y + i * 22 + 0x22, "", -1);
            ok = Add_Click_Area(x + 0x9f, y + 0x9a, x + 0xb1, y + 0xb7, "\x1b", -1);
            next = Add_Click_Area(x + 0x103, y + 2, x + 0x110, y + 0xf, "F", -1);
            prev = Add_Click_Area(x + 0xd, y + 2, x + 0x1a, y + 0xe, "B", -1);
            Set_Draw_To_Back_Page();
            FUN_831AD();
            FUN_06DC3();
        }
    }
    combat_spell_book_page = cur_spell_book_page;
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Near_Allocate_Undo();
    FUN_07CF0(screen_space);
    Clear_Controls();
    *slot = idx;
    FUN_F2840();
    return result;
}
int far FUN_846C8(int spell)
{
    int i, found, ret, count;

    ret = 0;
    if (spell == 0x29a)
        return 1;
    if (spell <= 0)
        return 0;
    if (spell == 0x69 && num_vortexes == 10) {
        FUN_08C3F("message", 0, message_buffer, 0x4c, 1, 0x96);
        FUN_CF622(message_buffer);
        ret = 1;
    }
    if (spell == 0x2f && wizard_records[0].casting_spell == 0xd6) {
        FUN_08C3F("message", 0, message_buffer, 0x55, 1, 0x96);
        FUN_CF622(message_buffer);
        ret = 1;
    }
    if (spell == 0xcd) {
        found = 0;
        if (wizard_records[0].casting_spell == 0xd6) {
            FUN_08C3F("message", 0, message_buffer, 0x55, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        } else if (combat_x == wizard_records[0].summoning_circle_x && combat_y == wizard_records[0].summoning_circle_y && combat_plane == wizard_records[0].summoning_circle_plane) {
            FUN_08C3F("message", 0, message_buffer, 0x4d, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        } else {
            for (i = 0; i < num_battle_units && found == 0; i++)
                if (battle_units[i].owner == 0 && unit_list[battle_units[i].unit_idx].hero_idx > -1)
                    found = 1;
            if (found == 0) {
                FUN_08C3F("message", 0, message_buffer, 0x4e, 1, 0x96);
                FUN_CF622(message_buffer);
                ret = 1;
            }
        }
    }
    if (spell == 0x7a) {
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner != 0 && (battle_units[i].race == 0x14 || battle_units[i].race == 0x12))
                found = 1;
        if (found == 0) {
            FUN_08C3F("message", 0, message_buffer, 0x4f, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        }
    }
    if (spell == 0xc3) {
        found = 0;
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == 0)
                count++;
            if (battle_units[i].status > 0 && battle_units[i].status != 6 && battle_units[i].race != 0x14 &&
                ((battle_units[i].immunities & 0x20) == 0 || battle_units[i].owner == 0) &&
                unit_list[battle_units[i].unit_idx].hero_idx == -1 && unit_list[battle_units[i].unit_idx].plane != 9)
                found = 1;
        }
        if (found == 0) {
            FUN_08C3F("message", 0, message_buffer, 0x50, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        } else if (count == 9) {
            FUN_08C3F("message", 0, message_buffer, 0x54, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        }
    }
    if (spell == 0x89) {
        found = 0;
        count = 0;
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].status == 0 && battle_units[i].owner == 0)
                count++;
            if (battle_units[i].status > 0 && battle_units[i].owner == 0 && battle_units[i].race < 0xf &&
                battle_units[i].status != 6 && unit_list[battle_units[i].unit_idx].plane != 9)
                found = 1;
        }
        if (found == 0) {
            FUN_08C3F("message", 0, message_buffer, 0x51, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        } else if (count == 9) {
            FUN_08C3F("message", 0, message_buffer, 0x54, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        }
    }
    if ((spell_data[spell].type == 10 || spell_data[spell].type == 0x15) &&
        spell != 0x96 && spell != 0xc2 && spell != 0x6d && spell != 0x73) {
        if (combat_attacker == 0)
            found = 0;
        else
            found = 1;
        if (combat_wide_enchantments[spell_data[spell].f_20.w + found] > 0) {
            FUN_08C3F("message", 0, message_buffer, 0x52, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        }
    }
    if (spell_data[spell].type == 0xf) {
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner == 0 && battle_units[i].race < 0xf)
                found = 1;
        if (found == 0) {
            FUN_08C3F("message", 0, message_buffer, 0x53, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        }
    }
    if (spell_data[spell].type == 0x10) {
        found = 0;
        for (i = 0; i < num_battle_units && found == 0; i++)
            if (battle_units[i].owner != 0 && battle_units[i].race < 0xf)
                found = 1;
        if (found == 0) {
            FUN_08C3F("message", 0, message_buffer, 0x53, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        }
    }
    if (spell_data[spell].type == 0) {
        if (unit_count == 1000) {
            FUN_08C3F("message", 0, message_buffer, 0x32, 1, 0x96);
            FUN_CF622(message_buffer);
            ret = 1;
        } else {
            count = 0;
            for (i = 0; i < num_battle_units; i++)
                if (battle_units[i].owner == 0 && battle_units[i].status == 0)
                    count++;
            if (count == 9) {
                FUN_08C3F("message", 0, message_buffer, 0x54, 1, 0x96);
                FUN_CF622(message_buffer);
                ret = 1;
            }
        }
    }
    return ret;
}
int far FUN_84DF8(int spell)
{
    int r;

    r = 0;
    if (spell == 0x58) r = 0;
    if (spell == 0x59) r = -1;
    if (spell == 0xa2) r = -2;
    if (spell == 0xa5) r = -2;
    if (spell == 0xac) r = -1;
    if (spell == 0xbb) r = -1;
    if (spell == 0xa8) r = 1;
    if (spell == 0xb6) r = 1;
    if (spell == 0xc0) r = -5;
    if (spell == 0xc2) r = -2;
    if (spell == 0xc7) r = 0;
    if (spell == 0x86) r = -4;
    if (spell == 0x96) r = -2;
    if (spell == 0x16) r = 0;
    if (spell == 0x35) r = 0;
    if (spell == 0x40) r = -3;
    if (spell == 0x2e) r = -4;
    if (spell == 0x44) r = -5;
    if (spell == 0x49) r = -2;
    if (spell == 0x4b) r = -3;
    return r;
}
int far FUN_84EAD(int pl)
{
    int dy, d, dist;

    if (pl == 5)
        return 1;
    if (wizard_fortresses[pl].plane != combat_plane) {
        dist = 30;
    } else {
        dy = abs(wizard_fortresses[pl].y - combat_y);
        d = abs(wizard_fortresses[pl].x - combat_x);
        if (d > 30)
            d = 60 - d;
        if (d < dy)
            dist = dy;
        else
            dist = d;
    }
    if (dist == 0) {
        return 5;
    } else {
        if (wizard_records[pl].channeler > 0)
            dist = 2;
        d = 10;
        if (dist > 5) d += 5;
        if (dist > 10) d += 5;
        if (dist > 15) d += 5;
        if (dist > 20) d += 5;
    }
    return d;
}
int far FUN_84F81(int pl, int *px, int *py)
{
    int dx, dy, ret, x, y, best, i, score;

    ret = -1;
    best = 0;
    if (combat_terrain == 6)
        return -1;
    for (x = 0; x < 21; x++) {
        for (y = 0; y < 22; y++) {
            score = 0;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].owner != pl && battle_units[i].status == 0 &&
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
                if (battle_units[i].owner == pl && battle_units[i].status == 0 &&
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
                *px = x;
                *py = y;
                ret = 99;
            }
        }
    }
    return ret;
}
int far FUN_851E5(int pl, int *px, int *py)
{
    int ret;

    ret = -1;
    if (combat_defender != pl && combat_map->city_walls == 1) {
        if (combat_map->wall_sections[15][0] == 1) {
            *px = 8;
            *py = 13;
            ret = 99;
        } else if (combat_map->wall_sections[13][0] == 1) {
            *px = 8;
            *py = 11;
            ret = 99;
        } else if (combat_map->wall_sections[12][0] == 1) {
            *px = 8;
            *py = 10;
            ret = 99;
        } else if (combat_map->wall_sections[14][3] == 1) {
            *px = 7;
            *py = 13;
            ret = 99;
        } else if (combat_map->wall_sections[11][3] == 1) {
            *px = 7;
            *py = 10;
            ret = 99;
        }
    }
    return ret;
}
int far FUN_8528D(int pl, int *px, int *py)
{
    int best, ret, score, i;

    best = 0;
    ret = -1;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner != pl && battle_units[i].status == 0 &&
            (battle_units[i].movement_flags & 8) == 0 && (battle_units[i].movement_flags & 0x80) == 0 &&
            (battle_units[i].abilities & 0x800) == 0) {
            if (FUN_6D74C(i) == 0)
                continue;
            score = FUN_BB9DF(i);
            if (combat_defender != pl && combat_map->city_walls == 1 &&
                battle_units[i].x >= 5 && battle_units[i].x <= 7 &&
                battle_units[i].y >= 11 && battle_units[i].y <= 13 &&
                combat_map->wall_sections[battle_units[i].y][battle_units[i].x] == 1)
                score += 30;
        }
        if (score > best) {
            best = score;
            ret = i;
            *px = battle_units[i].x;
            *py = battle_units[i].y;
        }
    }
    if (combat_defender != pl && combat_map->city_walls == 1 && ret == -1) {
        if (combat_map->wall_sections[15][0] == 1) {
            *px = 8;
            *py = 13;
            ret = 99;
        } else if (combat_map->wall_sections[13][0] == 1) {
            *px = 8;
            *py = 11;
            ret = 99;
        } else if (combat_map->wall_sections[12][0] == 1) {
            *px = 8;
            *py = 10;
            ret = 99;
        } else if (combat_map->wall_sections[14][3] == 1) {
            *px = 7;
            *py = 13;
            ret = 99;
        } else if (combat_map->wall_sections[11][3] == 1) {
            *px = 7;
            *py = 10;
            ret = 99;
        }
    }
    return ret;
}
int far FUN_854F9(int pl)
{
    int best, ret, num, den, i, score;

    best = 0;
    ret = -1;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner == pl && battle_units[i].status == 0 && battle_units[i].cost >= 200) {
            score = FUN_BB9DF(i);
            num = battle_units[i].max_figures * battle_units[i].hit_points;
            den = battle_units[i].figures * battle_units[i].hit_points - battle_units[i].front_figure_damage;
            if (den != 0)
                score = score * num / den;
            if (score > best) {
                best = score;
                ret = i;
            }
        }
    }
    return ret;
}
int far FUN_85606(int pl)
{
    int best, ret, num, den, i, score;

    best = 0;
    ret = -1;
    if (wizard_fortresses[pl].x == combat_x && wizard_fortresses[pl].y == combat_y && wizard_fortresses[pl].plane == combat_plane)
        return ret;
    for (i = 0; i < num_battle_units; i++) {
        score = -1;
        if (battle_units[i].owner == pl && battle_units[i].status == 0 && unit_list[battle_units[i].unit_idx].hero_idx > -1) {
            score = FUN_BB9DF(i);
            num = battle_units[i].max_figures * battle_units[i].hit_points;
            den = battle_units[i].figures * battle_units[i].hit_points - battle_units[i].front_figure_damage;
            if (den != 0)
                score = score * num / den;
            if (score > best) {
                best = score;
                ret = i;
            }
        }
    }
    return ret;
}



