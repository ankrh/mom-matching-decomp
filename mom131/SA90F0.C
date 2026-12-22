#include "MOM.H"
char specfx_caps_lbx[7] = "SPECFX";
char has_been_dispelled_text[21] = " has been dispelled.";
char message_lbx[8] = "message";
char specfx_lbx[7] = "specfx";
char select_unit_to_raise_text[23] = "Select a unit to Raise";

/*
 * Combat-wide dispel: rolls to remove the other side's combat enchantments
 * (combat_wide_enchantments), the side's matching magic_nodes entries, vortexes entries and global
 * enchantments, then dispels at every unit's square through FUN_A9746.
 */
void far FUN_A90F0(int c, int d)
{
    int k;
    int j;
    int spell;
    unsigned char far *p;
    int count;
    int pic;
    int side;
    int other;
    int spells[15];
    int i;
    int chance;

    spells[0] = 0x80;
    spells[1] = 0xA9;
    spells[2] = 0x6C;
    spells[3] = 0xAE;
    spells[4] = 0xB6;
    spells[5] = 0x66;
    spells[6] = 0x8C;
    spells[7] = 0x97;
    spells[8] = 0xA8;
    spells[9] = 0x23;
    spells[10] = 0x30;
    spells[11] = 0x4A;
    spells[12] = 0x21;
    spells[13] = 0xAA;
    spells[14] = 0x33;
    side = c > 19 ? c - 20 : battle_units[i].owner;
    count = 0;
    Copy_Shown_Page_To_Back_Page();
    other = side == combat_attacker ? (k = 1, combat_defender) : (k = 0, combat_attacker);

    if (other != 5) {
        for (i = 0; i < 30; i += 2) {
            if (combat_wide_enchantments[i + k] > 0) {
                spell = spells[i / 2];
                chance = Cost_Against_Dispel(spell_data[spell].cost, other, spell_data[spell].realm) + d;
                chance = 250L * d / chance;
                if (Roll_Die(250) <= chance) {
                    if (i == 22) {
                        for (j = 0; j < num_battle_units; j++) {
                            if (battle_units[j].owner == other) {
                                battle_units[j].combat_enchantments = battle_units[j].combat_enchantments ^ 0x8000L;
                            }
                        }
                    }
                    combat_wide_enchantments[i + k] = 0;
                    Mark_Space(screen_space);
                    pic = Append_LBX_Entry_To_Space(specfx_caps_lbx, 0x34, screen_space);
                    if (count < 5) {
                        if (count < 4) {
                            Far_String_Copy(message_buffer, 0, &spell_data[spell]);
                            strcat(message_buffer, has_been_dispelled_text);
                        } else {
                            Load_LBX_Records_To_Buffer(message_lbx, 0, message_buffer, 0x2D, 1, 150);
                        }
                        Show_Realm_Notice(160, count * 25 + 40, 3, message_buffer, 0, pic, 0, 8, 0, 0, 0, 1,
                                  0);
                        count++;
                    }
                    Undo_Space_To_Mark(screen_space);
                }
            }
        }
    }

    for (i = 0; i < 30; i++) {
        if ((magic_nodes[i].f_2E & 1) > 0 && magic_nodes[i].owner == side &&
            magic_nodes[i].x == combat_x && magic_nodes[i].y == combat_y &&
            magic_nodes[i].plane == combat_plane) {
            chance = Cost_Against_Dispel(spell_data[186].cost, -1, spell_data[186].realm) + d;
            chance = 250L * d / chance;
            if (Roll_Die(250) <= chance) {
                magic_nodes[i].f_2E = magic_nodes[i].f_2E ^ 1;
            }
        }
    }

    for (i = 0; i < num_vortexes; i++) {
        if (vortexes[i].owner != side) {
            chance = Cost_Against_Dispel(spell_data[105].cost, vortexes[i].owner, spell_data[105].realm) + d;
            chance = 250L * d / chance;
            if (Roll_Die(250) <= chance) {
                Far_Delete_Record(i, vortexes, 12, num_vortexes);
                i--;
                num_vortexes--;
            }
        }
    }

    p = (unsigned char far *)combat_map->city_enchantments;
    for (k = 0; k < 26; k++) {
        if (p[k] > 0 && p[k] != side + 1) {
            spell = City_Spell_To_Spell(k);
            chance = Cost_Against_Dispel(spell_data[spell].cost, p[k] - 1, spell_data[spell].realm) + d;
            chance = 250L * d / chance;
            if (Roll_Die(250) <= chance) {
                p[k] = 0;
                Mark_Space(screen_space);
                pic = Append_LBX_Entry_To_Space(specfx_lbx, 0x34, screen_space);
                if (spell == 0x57) {
                    combat_map->wall_of_fire = 0;
                }
                if (spell == 0xB2) {
                    combat_map->wall_of_darkness = 0;
                }
                if (count < 5) {
                    if (count < 4) {
                        Far_String_Copy(message_buffer, 0, &spell_data[spell]);
                        strcat(message_buffer, has_been_dispelled_text);
                    } else {
                        Load_LBX_Records_To_Buffer(message_lbx, 0, message_buffer, 0x2E, 1, 150);
                    }
                    Show_Realm_Notice(160, count * 25 + 40, 3, message_buffer, 0, pic, 0, 8, 0, 0, 0, 1, 0);
                    count++;
                }
                Undo_Space_To_Mark(screen_space);
            }
        }
    }

    count = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0) {
            FUN_A9746(battle_units[i].x, battle_units[i].y, c, d, &count);
        }
    }
}
/*
 * Dispels at map square (x, y): rolls to remove the square's vortexes entries, the enchantments on
 * enemy units (and on own units of the side given), announcing up to five.
 */
void far FUN_A9746(int x, int y, int c, int d, int *count)
{
    int side;
    int i;
    int j;
    long mask;
    int bit;
    int chance;
    int other;
    int pic;
    int u;

    Near_Allocate_Mark();
    enchantment_spells = Near_Allocate_Next(0x40);
    combat_spell_spells = Near_Allocate_Next(0x1E);
    enchantment_spells[0] = 0x63;
    combat_spell_spells[0] = 0x35;
    enchantment_spells[1] = 0x2C;
    combat_spell_spells[1] = 0x2E;
    enchantment_spells[2] = 0xB3;
    combat_spell_spells[2] = 0;
    enchantment_spells[3] = 0xA4;
    combat_spell_spells[3] = 0x43;
    enchantment_spells[4] = 0xAF;
    combat_spell_spells[4] = 0x58;
    enchantment_spells[5] = 0xB5;
    combat_spell_spells[5] = 0xA2;
    enchantment_spells[6] = 0x1F;
    combat_spell_spells[6] = 0xA5;
    enchantment_spells[7] = 0x10;
    combat_spell_spells[7] = 0x59;
    enchantment_spells[8] = 8;
    combat_spell_spells[8] = 0x59;
    enchantment_spells[9] = 2;
    combat_spell_spells[9] = 0x59;
    enchantment_spells[10] = 0x15;
    combat_spell_spells[10] = 0;
    enchantment_spells[11] = 7;
    combat_spell_spells[11] = 0x46;
    enchantment_spells[12] = 0x18;
    combat_spell_spells[12] = 5;
    enchantment_spells[13] = 0x7B;
    combat_spell_spells[13] = 0x49;
    enchantment_spells[14] = 0x36;
    enchantment_spells[15] = 0x3E;
    enchantment_spells[16] = 0x3F;
    enchantment_spells[17] = 0x38;
    enchantment_spells[18] = 0x29;
    enchantment_spells[19] = 0x45;
    enchantment_spells[20] = 0x5E;
    enchantment_spells[21] = 0x56;
    enchantment_spells[22] = 0x83;
    enchantment_spells[23] = 0x7C;
    enchantment_spells[24] = 0x82;
    enchantment_spells[25] = 0x79;
    enchantment_spells[26] = 0x8D;
    enchantment_spells[27] = 4;
    enchantment_spells[28] = 0x8A;
    enchantment_spells[29] = 0x7E;
    enchantment_spells[30] = 0x90;
    enchantment_spells[31] = 0x8F;
    Copy_Shown_Page_To_Back_Page();

    side = c > 19 ? c - 20 : battle_units[u].owner;
    other = side == combat_attacker ? combat_defender : combat_attacker;

    for (i = 0; i < num_vortexes; i++) {
        if (vortexes[i].x != x) continue;
        if (vortexes[i].y != y) continue;
        chance = Cost_Against_Dispel(spell_data[105].cost, vortexes[i].owner, spell_data[105].realm) + d;
        chance = 250L * d / chance;
        if (Roll_Die(250) <= chance) {
            Far_Delete_Record(i, vortexes, 12, num_vortexes);
            i--;
            num_vortexes--;
        }
    }

    for (u = 0; u < num_battle_units; u++) {
        if (battle_units[u].x != x) continue;
        if (battle_units[u].y != y) continue;
        if (battle_units[u].owner != side) {
            if (unit_list[battle_units[u].unit_idx].enchantments & 0x4000L) {
                chance = Cost_Against_Dispel(150, battle_units[u].owner, spell_data[54].realm) + d;
                chance = 250L * d / chance;
                if (Roll_Die(250) <= chance) {
                    unit_list[battle_units[u].unit_idx].enchantments = unit_list[battle_units[u].unit_idx].enchantments ^ 0x4000L;
                }
            } else {
                for (j = 0; j < 31; j++) {
                    mask = 1L << j;
                    if ((unit_list[battle_units[u].unit_idx].enchantments & mask) > 0) {
                        chance = Cost_Against_Dispel(spell_data[enchantment_spells[j]].cost * 5, battle_units[u].owner,
                                           spell_data[enchantment_spells[j]].realm) + d;
                        chance = 250L * d / chance;
                        if (Roll_Die(250) <= chance) {
                            unit_list[battle_units[u].unit_idx].enchantments = unit_list[battle_units[u].unit_idx].enchantments ^ mask;
                            if (j == 24) {
                                unit_list[battle_units[u].unit_idx].level = Calc_Unit_Level(battle_units[u].unit_idx);
                            }
                            if (j == 17) {
                                battle_units[u].movement_flags = battle_units[u].movement_flags ^ 8;
                            }
                            if (*count < 5) {
                                Mark_Space(screen_space);
                                pic = Append_LBX_Entry_To_Space(specfx_lbx, 0x33, screen_space);
                                if (*count < 4) {
                                    Far_String_Copy(message_buffer, 0, &spell_data[enchantment_spells[j]]);
                                    strcat(message_buffer, has_been_dispelled_text);
                                } else {
                                    Load_LBX_Records_To_Buffer(message_lbx, 0, message_buffer, 0x13, 1, 150);
                                }
                                Show_Realm_Notice(*count * 10 + 160, *count * 25 + 20, 3, message_buffer, 0,
                                          pic, 0, 8, 0, 0, 0, 1, 0);
                                *count = *count + 1;
                                Undo_Space_To_Mark(screen_space);
                            }
                        }
                    }
                }
                for (j = 0; j < 31; j++) {
                    mask = 1L << j;
                    if (other == combat_attacker) {
                        if (combat_wide_enchantments[0x16] > 0 && mask == 0x8000L) continue;
                    } else {
                        if (combat_wide_enchantments[0x17] > 0 && mask == 0x8000L) continue;
                    }
                    if (mask == 0x800000L && wizard_records[side].enchantments[19] > 0) continue;
                    if ((long)(battle_units[u].combat_enchantments & mask) > 0) {
                        chance = Cost_Against_Dispel(spell_data[enchantment_spells[j]].cost, battle_units[u].owner,
                                           spell_data[enchantment_spells[j]].realm) + d;
                        chance = 250L * d / chance;
                        if (Roll_Die(250) <= chance) {
                            Mark_Space(screen_space);
                            pic = Append_LBX_Entry_To_Space(specfx_lbx, 0x33, screen_space);
                            battle_units[u].combat_enchantments = battle_units[u].combat_enchantments ^ mask;
                            if (j == 24) {
                                unit_list[battle_units[u].unit_idx].level = Calc_Unit_Level(battle_units[u].unit_idx);
                            }
                            if (j == 17) {
                                battle_units[u].movement_flags = battle_units[u].movement_flags ^ 8;
                            }
                            if (*count < 5) {
                                if (*count < 4) {
                                    Far_String_Copy(message_buffer, 0, &spell_data[enchantment_spells[j]]);
                                    strcat(message_buffer, has_been_dispelled_text);
                                } else {
                                    Load_LBX_Records_To_Buffer(message_lbx, 0, message_buffer, 0x13, 1, 150);
                                }
                                Show_Realm_Notice(*count * 10 + 160, *count * 25 + 20, 3, message_buffer, 0,
                                          pic, 0, 8, 0, 0, 0, 1, 0);
                                *count = *count + 1;
                            }
                            Undo_Space_To_Mark(screen_space);
                        }
                    }
                }
            }
            if (battle_units[u].combat_spells & 0x800) {
                chance = Cost_Against_Dispel(spell_data[70].cost, battle_units[u].owner, spell_data[70].realm) + d;
                chance = 250L * d / chance;
                if (Roll_Die(250) <= chance) {
                    Mark_Space(screen_space);
                    pic = Append_LBX_Entry_To_Space(specfx_lbx, 0x33, screen_space);
                    battle_units[u].combat_spells = battle_units[u].combat_spells ^ 0x800;
                    if (*count < 5) {
                        if (*count < 4) {
                            Far_String_Copy(message_buffer, 0, &spell_data[70]);
                            strcat(message_buffer, has_been_dispelled_text);
                        } else {
                            Load_LBX_Records_To_Buffer(message_lbx, 0, message_buffer, 0x13, 1, 150);
                        }
                        Show_Realm_Notice(*count * 10 + 160, *count * 25 + 20, 3, message_buffer, 0, pic, 0,
                                  8, 0, 0, 0, 1, 0);
                        *count = *count + 1;
                    }
                    Undo_Space_To_Mark(screen_space);
                }
            }
            if ((battle_units[u].combat_spells & 2) && battle_units[u].confusion == 2) {
                chance = Cost_Against_Dispel(spell_data[46].cost, battle_units[u].owner, spell_data[46].realm) + d;
                chance = 250L * d / chance;
                if (Roll_Die(250) <= chance) {
                    Mark_Space(screen_space);
                    if (battle_units[u].owner == combat_attacker) {
                        battle_units[u].owner = combat_defender;
                    } else {
                        battle_units[u].owner = combat_attacker;
                    }
                    pic = Append_LBX_Entry_To_Space(specfx_lbx, 0x33, screen_space);
                    battle_units[u].combat_spells = battle_units[u].combat_spells ^ 2;
                    if (*count < 5) {
                        if (*count < 4) {
                            Far_String_Copy(message_buffer, 0, &spell_data[46]);
                            strcat(message_buffer, has_been_dispelled_text);
                        } else {
                            Load_LBX_Records_To_Buffer(message_lbx, 0, message_buffer, 0x13, 1, 150);
                        }
                        Show_Realm_Notice(*count * 10 + 160, *count * 25 + 20, 3, message_buffer, 0, pic, 0,
                                  8, 0, 0, 0, 1, 0);
                        *count = *count + 1;
                    }
                    Undo_Space_To_Mark(screen_space);
                }
            }
        } else {
            for (j = 0; j < 14; j++) {
                bit = 1 << j;
                if ((battle_units[u].combat_spells & bit) > 0 && bit != 0x800 &&
                    (bit != 2 || battle_units[u].confusion != 2)) {
                    chance = Cost_Against_Dispel(spell_data[combat_spell_spells[j]].cost, other,
                                       spell_data[combat_spell_spells[j]].realm) + d;
                    chance = 250L * d / chance;
                    if (Roll_Die(250) <= chance + 500) {
                        if (bit == 0x1000) {
                            battle_units[u].web_hit_points = 0;
                        }
                        Mark_Space(screen_space);
                        pic = Append_LBX_Entry_To_Space(specfx_lbx, 0x33, screen_space);
                        battle_units[u].combat_spells = battle_units[u].combat_spells ^ bit;
                        if (*count < 5) {
                            if (*count < 4) {
                                Far_String_Copy(message_buffer, 0, &spell_data[combat_spell_spells[j]]);
                                strcat(message_buffer, has_been_dispelled_text);
                            } else {
                                Load_LBX_Records_To_Buffer(message_lbx, 0, message_buffer, 0x13, 1, 150);
                            }
                            chance = *count * 10 + 160;
                            Show_Realm_Notice(chance, *count * 25 + 20, 3, message_buffer, 0, pic, 0, 8, 0, 0,
                                      0, 1, 0);
                            *count = *count + 1;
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
 */
void far Apply_Cracks_Call(int x, int y)
{
    int damage[3];
    int section_x;
    int section_y;
    int i;
    int j;

    for (i = 0; i < num_battle_units; i++) {
        for (j = 0; j < 3; j++) {
            damage[j] = 0;
        }
        if (battle_units[i].x == x && battle_units[i].y == y &&
            (battle_units[i].movement_flags & 8) == 0 &&    /* Flying */
            !(battle_units[i].abilities & 0x800)) {         /* Non Corporeal */
            j = Roll_Die(4);    /* the roll kept in j, as the original does */
            if (j == 1) {
                damage[2] = 200;
                Apply_Battle_Unit_Damage(i, damage);
            }
        }
    }
    if (Square_Has_Standing_City_Wall(x, y) == 1) {
        section_x = x - 5;      /* through locals, as the original does */
        section_y = y - 10;
        combat_map->wall_sections[section_y][section_x] = 2;
    }
}
/*
 * Plays spell's combat animation over the target units (side's own for 0x95, else the others; 0x73
 * goes to FUN_AFE51), applying 0xC2/0x96/0x6D/0x95 effects midway.
 */
int far FUN_AA6DD(int side, int spell, int c, int d)
{
    int frame;
    int frames;
    int x;
    int y;
    int big;
    int delay[36];
    int i;

    if (spell == 0x73) {
        FUN_AFE51(d, c);
    } else {
        if (c == 0) {
            if (spell == 0xC2 && (frames + 4) / 2 == frame) {
                Apply_Death_Spell(side);
            }
            if (spell == 0x96 && (frames + 4) / 2 == frame) {
                Apply_Holy_Word(side);
            }
            if (spell == 0x6D && (frames + 4) / 2 == frame) {
                Apply_Flame_Strike(side);
            }
            if (spell == 0x95 && (frames + 4) / 2 == frame) {
                for (i = 0; i < num_battle_units; i++) {
                    if (battle_units[i].owner == side && battle_units[i].status == 0 &&
                        battle_units[i].race != 20) {
                        Heal_Battle_Unit(i, 5, 0);
                    }
                }
            }
            return 0;
        }
        Mark_Space(screen_space);
        big = Load_Spell_Animation(spell);
        Load_Combat_Spell_Sound(spell);
        frames = Get_Picture_Frame_Count(spell_animation);
        if (spell_sound != -1) {
            Play_Music_Or_Sound(spell_sound);
        }
        for (i = 0; i < num_battle_units; i++) {
            if (((battle_units[i].owner != side && spell != 0x95) ||
                 (battle_units[i].owner == side && spell == 0x95)) && battle_units[i].status == 0) {
                delay[i] = Roll_Die(5) - 1;
            } else {
                delay[i] = -1;
            }
        }
        for (frame = 0; frame < frames + 4; frame++) {
            Mark_Time();
            if ((frames + 4) / 2 == frame) {
                if (spell == 0xC2) {
                    Apply_Death_Spell(side);
                }
                if (spell == 0x96) {
                    Apply_Holy_Word(side);
                }
                if (spell == 0x6D) {
                    Apply_Flame_Strike(side);
                }
                if (spell == 0x95) {
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].owner == side && battle_units[i].status == 0 &&
                            battle_units[i].race != 20) {
                            Heal_Battle_Unit(i, 5, 0);
                        }
                    }
                }
            }
            Draw_Combat_Screen();
            Draw_Spell_Cast_Message(d, spell);
            for (i = 0; i < num_battle_units; i++) {
                if (delay[i] > -1) {
                    Combat_Square_To_Screen(battle_units[i].x, battle_units[i].y, 4, 4, &x, &y);
                    if (big == 0) {
                        x -= 14;
                        y -= 21;
                    } else {
                        x -= 28;
                        y -= 30;
                    }
                    if (frame - delay[i] < frames && frame - delay[i] >= 0) {
                        Set_Picture_Frame(spell_animation, frame - delay[i]);
                        Draw_Clipped_Picture(x, y, spell_animation);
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
 */
void far Apply_Flame_Strike(int side)
{
    int damage[3];
    unsigned long enchantments;
    int i;

    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner != side && battle_units[i].status == 0 &&
            !(enchantments & 0x20) &&           /* Wraith Form */
            !(enchantments & 0x40000000L)) {    /* Righteousness */
            Roll_Spell_Damage(0x6D, i, damage, 0);    /* Flame Strike */
            Apply_Battle_Unit_Damage(i, damage);
        }
    }
}
/*
 * Holy Word's effect: each figure of every enemy fantastic unit in play without Wraith Form or Spell
 * Lock resists against Life at -2 (-7 if undead) or is destroyed by irreversible damage.
 */
void far Apply_Holy_Word(int side)
{
    int i;
    int figure;
    int num_figures;
    unsigned long enchantments;
    int modifier;
    int damage[3];

    damage[0] = 0;
    damage[1] = 0;
    damage[2] = 0;
    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner != side && battle_units[i].status == 0 &&
            !(enchantments & 0x20) &&           /* Wraith Form */
            !(enchantments & 0x4000L) &&        /* Spell Lock */
            battle_units[i].race >= 15) {       /* fantastic */
            modifier = -2;
            if (unit_list[battle_units[i].unit_idx].mutations & 0x20) {    /* undead */
                modifier += -5;     /* not -= 5, which compiles to other bytes */
            }
            num_figures = battle_units[i].figures;
            for (figure = 0; figure < num_figures; figure++) {
                damage[2] = 0;
                if (Roll_Resist(battle_units[i], modifier, 3) > 0) {    /* Life */
                    damage[2] = battle_units[i].hit_points;
                    Apply_Battle_Unit_Damage(i, damage);
                }
            }
        }
    }
}
/*
 * Death Spell's effect: each figure of every enemy unit in play without Wraith Form or Death Immunity
 * resists against Death at -2 or is killed by a figure's worth of damage.
 */
void far Apply_Death_Spell(int side)
{
    int num_figures;
    unsigned long enchantments;
    int damage[3];
    int i;
    int figure;

    damage[0] = 0;
    damage[1] = 0;
    damage[2] = 0;
    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner != side && battle_units[i].status == 0 &&
            !(enchantments & 0x20) &&                   /* Wraith Form */
            !(battle_units[i].immunities & 0x40)) {     /* Death Immunity */
            num_figures = battle_units[i].figures;
            for (figure = 0; figure < num_figures; figure++) {
                damage[0] = 0;
                if (Roll_Resist(battle_units[i], -2, 4) > 0) {    /* Death */
                    damage[0] = battle_units[i].hit_points;
                    Apply_Battle_Unit_Damage(i, damage);
                }
            }
        }
    }
}
/*
 * Casts a combat spell's effect: by spell, FUN_AEB40/AF5D2/AEAD6/AED48 for ordinary ones,
 * FUN_AA6DD for 0x6D/0x96/0xC2/0x73/0x95, else steps Apply_Tinted_Palette from 0 to 38 and 40 to 0
 * in an RGB chosen by the spell's f_17.
 */
int far FUN_AAE11(int a, int b, int spell, int side, int c, int d)
{
    int big;
    int r;
    int g;
    int bl;
    int i;

    if (!(spell_data[spell].type == 10 || spell_data[spell].type == 0x15 || spell_data[spell].type == 0x13 ||
          spell == 0x89 || spell == 0xC3)) {
        if (c == 0) {
            return 0;
        }
        Load_Combat_Spell_Sound(spell);
        if (spell == 0x60 || spell == 0x53 || spell == 0x0D || spell == 0x68) {
            FUN_AEB40(a, b, spell, d);
        } else if (spell == 0x5B) {
            Load_Spell_Animation(0x23);
            Animate_Lightning_Bolt(a, b, d);
        } else {
            Mark_Space(screen_space);
            big = Load_Spell_Animation(spell);
            Undo_Space_To_Mark(screen_space);
            if (spell == 0x0B) {
                Animate_Cracks_Call(a, b, d);
            } else {
                Animate_Spell_On_Square(a, b, big, d, spell);
            }
        }
        Undo_Space_To_Mark(screen_space);
    } else if (spell == 0x6D || spell == 0x96 || spell == 0xC2 || spell == 0x73 ||
               spell == 0x95) {
        FUN_AA6DD(side, spell, c, d);
    } else {
        if (c == 0) {
            return 0;
        }
        switch (spell_data[spell].realm) {
        case 0:
            r = 0;
            g = 0x3F;
            bl = 0;
            break;
        case 2:
            r = 0x3F;
            g = 0;
            bl = 0;
            break;
        case 1:
            r = 0;
            g = 0;
            bl = 0x3F;
            break;
        case 3:
            r = 0x3F;
            g = 0x3F;
            bl = 0x3F;
            break;
        case 4:
            r = 0;
            g = 0;
            bl = 0;
            break;
        case 5:
            r = 0x3F;
            g = 0x3F;
            bl = 0x3F;
            break;
        }
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(d, spell);
        Show_Back_Page();
        for (i = 0; i < 20; i++) {
            Flag_Palette_Range(0, 0xFF);
            Apply_Tinted_Palette(i * 2, r, g, bl);
        }
        for (i = 20; i > -1; i--) {
            Flag_Palette_Range(0, 0xFF);
            Apply_Tinted_Palette(i * 2, r, g, bl);
        }
    }
}
/*
 * Brings back a fallen unit of the side (f_34 > 0 but not 6, f_0B < 15, unit_list f_02 not 9),
 * picked through FUN_CF89D for side 0 or the first one otherwise, at a random free square for side
 * != 0, resetting its state and placing it with FUN_AF380 spell 0x89.
 */
void far FUN_AB04D(int side, int c, int x, int y)
{
    int count;
    int choice;
    int units[8];
    char *names[8];
    int i;
    int u;

    Draw_Combat_Background();
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    count = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status > 0 && battle_units[i].owner == side && battle_units[i].race < 15 &&
            battle_units[i].status != 6 && unit_list[battle_units[i].unit_idx].plane != 9) {
            units[count] = i;
            strcpy(names[count], unit_types[unit_list[battle_units[i].unit_idx].unit_type].name);
            count++;
        }
    }
    choice = -1;
    if (count > 0) {
        if (side != 0) {
            choice = 0;
        } else if (count == 1) {
            choice = 0;
        } else if (count < 7) {
            choice = FUN_CF89D(count, names, 0, select_unit_to_raise_text);
        } else {
            choice = FUN_CF89D(6, names, 1, select_unit_to_raise_text);
        }
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    if (choice != -1) {
        if (side != 0) {
            do {
                if (side == combat_attacker) {
                    x = 14 - Roll_Die(3);
                } else {
                    x = Roll_Die(3) + 7;
                }
                y = Roll_Die(3) + 8;
            } while (combat_grid[y][x] >= 0);
        }
        u = units[choice];
        if (battle_units[u].max_figures > 1) {
            battle_units[u].figures = battle_units[u].max_figures / 2;
            battle_units[u].front_figure_damage = 0;
        } else {
            battle_units[u].figures = battle_units[u].max_figures;
            battle_units[u].front_figure_damage = battle_units[u].hit_points / 2;
        }
        battle_units[u].combat_spells = 0;
        battle_units[u].combat_enchantments = 0;
        unit_list[battle_units[u].unit_idx].enchantments = 0;
        battle_units[u].x = x;
        battle_units[u].y = y;
        battle_units[u].facing_x = x;
        battle_units[u].facing_y = y;
        battle_units[u].move_step = 0;
        battle_units[u].enchantment_outline = 0;
        battle_units[u].figures_hit = 0;
        battle_units[u].moving = 0;
        battle_units[u].action = 0;
        battle_units[u].figure_pictures_idx = Load_Figure_Picture_Set(unit_list[battle_units[u].unit_idx].unit_type, Get_Free_Figure_Pictures_Idx());
        battle_units[u].status = 0;
        Calculate_Battle_Unit_Stats(&battle_units[u]);
        Apply_Combat_Effects(&battle_units[u]);
        FUN_AF380(u, x, y, 0x89, c);
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
}
/*
 * Raises a fallen unit (not 6, f_0B not 20, unit_list f_06 -1, f_02 not 9) for the side, picked
 * through FUN_CF89D, at a random free square, resetting its state, flagging unit_list f_17 0x20
 * and placing it with FUN_AF380 spell 0xC3.
 */
void far FUN_AB474(int side, int c)
{
    int count;
    int choice;
    int x;
    int y;
    int units[17];
    char *names[17];
    int i;
    int u;

    count = 0;
    Draw_Combat_Background();
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status > 0 && battle_units[i].status != 6 && battle_units[i].race != 20 &&
            (!(battle_units[i].immunities & 0x20) || battle_units[i].owner == side) &&
            unit_list[battle_units[i].unit_idx].hero_idx == -1 && unit_list[battle_units[i].unit_idx].plane != 9) {
            units[count] = i;
            strcpy(names[count], unit_types[unit_list[battle_units[i].unit_idx].unit_type].name);
            count++;
        }
    }
    if (count < 7) {
        choice = FUN_CF89D(count, names, 0, "Select a unit to Animate");
    } else {
        choice = FUN_CF89D(6, names, 1, "Select a unit to Animate");
    }
    if (choice == -1) {
        return;
    }
    do {
        if (side == combat_attacker) {
            x = 14 - Roll_Die(3);
        } else {
            x = Roll_Die(3) + 7;
        }
        y = Roll_Die(3) + 8;
    } while (combat_grid[y][x] >= 0);
    u = units[choice];
    battle_units[u].owner = side;
    battle_units[u].figures = battle_units[u].max_figures;
    battle_units[u].front_figure_damage = 0;
    battle_units[u].combat_spells = 0;
    battle_units[u].combat_enchantments = 0;
    battle_units[u].move_step = 0;
    battle_units[u].enchantment_outline = 0;
    battle_units[u].figures_hit = 0;
    battle_units[u].moving = 0;
    battle_units[u].action = 0;
    unit_list[battle_units[u].unit_idx].enchantments = 0;
    unit_list[battle_units[u].unit_idx].mutations = unit_list[battle_units[u].unit_idx].mutations | 0x20;
    battle_units[u].x = x;
    battle_units[u].y = y;
    battle_units[u].figure_pictures_idx = Load_Figure_Picture_Set(unit_list[battle_units[u].unit_idx].unit_type, Get_Free_Figure_Pictures_Idx());
    battle_units[u].status = 0;
    Calculate_Battle_Unit_Stats(&battle_units[u]);
    Apply_Combat_Effects(&battle_units[u]);
    FUN_AF380(u, x, y, 0xC3, c);
}

