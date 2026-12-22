/* FUN_B29D4 resolves the overland spell a wizard has finished casting: another wizard's Suppress
   Magic, Tranquility or Life Force may counter it, else it takes effect by spell type.
   City_Spell_To_Spell returns the spell of a city spell slot (Spell Ward for the five ward slots), or 0.
   Cost_Against_Dispel returns a spell's cost against a dispel, raised by its wizard's realm Mastery retort
   and Archmage.
   Square_Has_Dispel_Target returns 1 if map square x,y,plane holds a city, a warped node or a unit.
   Enchantment_To_Spell returns the spell of a wizard's enchantment slot 0..23. */
#include "MOM.H"

/* Returns the spell (spell_data index) of a city spell slot of city_spells, 0 if none: the city
   enchantment or curse whose f_20 is that slot; slots 9..13, one per realm, are all Spell Ward. */
int far City_Spell_To_Spell(int slot)
{
    int i, spell;

    spell = 0;
    if (slot >= 9 && slot <= 13)
        spell = 72;  /* Spell Ward */
    for (i = 1; i < 215 && spell == 0; i++) {
        if ((spell_data[i].type == 2 || spell_data[i].type == 3) && spell_data[i].f_20.w == slot)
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

/* Casts Disenchant Area (or Disenchant True) of the given strength on map square x,y,plane for a
   wizard: may unwarp a Warped node there, and dispel other wizards' city spells and unit enchantments
   there and Stasis on the wizard's own units, each with chance 250*strength/(cost+strength) in 250,
   showing the human player (wizard 0) a notice for each Stasis and up to five other spells dispelled. */
void far Apply_Overland_Disenchant_Area(int x, int y, int plane, int wizard, int strength)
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
        if ((magic_nodes[i].f_2E & 1) > 0 && magic_nodes[i].x == x && magic_nodes[i].y == y &&
            magic_nodes[i].plane == plane) {
            chance = Cost_Against_Dispel(spell_data[186].cost, -1, 2) + strength;  /* Warp Node */
            chance = 250L * strength / chance;
            if (Roll_Die(250) <= chance)
                magic_nodes[i].f_2E = magic_nodes[i].f_2E ^ 1;
        }
    }

    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane) {
            city_spells = city_list[i].city_spells;
            for (slot = 0; slot < 26; slot++) {
                if (city_spells[slot] > 0 && city_spells[slot] != wizard + 1) {
                    spell = City_Spell_To_Spell(slot);
                    chance = Cost_Against_Dispel(spell_data[spell].cost, city_spells[slot] - 1, spell_data[spell].realm) + strength;
                    chance = 250L * strength / chance;
                    if (Roll_Die(250) <= chance) {
                        city_spells[slot] = 0;
                        if (wizard == 0 && notices < 5) {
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
            if (unit_list[i].owner != wizard) {
                if (unit_list[i].enchantments & 0x4000L) {
                    /* Spell Lock: it alone can be dispelled, at a cost of 150 */
                    chance = Cost_Against_Dispel(150, unit_list[i].owner, 1) + strength;
                    chance = 250L * strength / chance;
                    if (Roll_Die(250) <= chance)
                        unit_list[i].enchantments = unit_list[i].enchantments ^ 0x4000L;
                } else {
                    /* BUG: stops before bit 31, so Invulnerability is never dispelled; and as
                       enchantments is signed, the > 0 test below would miss that bit anyway. */
                    for (slot = 0; slot < 31; slot++) {
                        bit = 1L << slot;
                        if ((unit_list[i].enchantments & bit) > 0) {
                            chance = Cost_Against_Dispel(spell_data[enchantment_spells[slot]].cost * 5, unit_list[i].owner, spell_data[enchantment_spells[slot]].realm) + strength;
                            chance = 250L * strength / chance;
                            if (Roll_Die(250) <= chance) {
                                unit_list[i].enchantments = unit_list[i].enchantments ^ bit;
                                if (wizard == 0 && notices < 5) {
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
            } else if (unit_list[i].mutations & 0xc0) {  /* Stasis, first turn 0x40, later 0x80 */
                chance = Cost_Against_Dispel(spell_data[68].cost, unit_list[i].owner, spell_data[68].realm) + strength;  /* Stasis */
                chance = 250L * strength / chance;
                if (Roll_Die(250) <= chance) {
                    /* BUG: tests mutations == 0x40, not & 0x40: a unit in its first turn of Stasis that also
                       has magic weapons, Chaos Channels or is undead gets 0x80 set and stays in Stasis. */
                    unit_list[i].mutations = unit_list[i].mutations == 0x40 ? unit_list[i].mutations ^ 0x40 : unit_list[i].mutations ^ 0x80;
                    if (wizard == 0) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x14, 1, 0x96);
                        Show_Realm_Notice(160, notices * 25 + 40, 2, message_buffer, 0, unit_picture, 4, 8, 0, 0, 0, 1, 0);
                    }
                }
            }
        }
    }
}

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
            if ((magic_nodes[i].f_2E & 1) > 0 && magic_nodes[i].x == x && magic_nodes[i].y == y &&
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

/* Returns 1 if map square x,y,plane is a target for Disenchant Area: it holds a city, a warped
   node (f_2E bit 0) or a unit; else 0. */
int far FUN_B29D4(int p)
{
    unsigned char far *fp;
    int tmp, i, v1, v2, v3, v4, v5, ok, flag, x, y, me;
    char buf[20];
    register int id;

    if (p == 0)
        me = 1;
    else
        me = 0;
    ok = 1;
    ai_refresh_needed = 0;
    id = wizard_records[p].casting_spell;
    if (id == 0)
        return 0;
    Far_String_Copy(buf, 0, spell_data + id);

    for (i = 0; i < num_players && ok == 1; i++) {
        if (wizard_records[i].enchantments[5] > 0 && i != p) {
            tmp = Cost_Against_Dispel(wizard_records[p].casting_cost, p, spell_data[id].realm) + 500;
            tmp = 125000L / tmp;
            if (Roll_Die(250) <= tmp) {
                Show_Overland_Fizzle_Message(p, i, id, "Suppress Magic");
                ok = 0;
            }
        }
    }
    if (spell_data[id].realm == 2 && ok == 1) {
        for (i = 0; i < num_players && ok == 1; i++) {
            if (wizard_records[i].enchantments[15] > 0 && i != p) {
                tmp = Cost_Against_Dispel(wizard_records[p].casting_cost, p, spell_data[id].realm) + 500;
                tmp = 125000L / tmp;
                if (Roll_Die(250) <= tmp) {
                    Show_Overland_Fizzle_Message(p, i, id, "Tranquility");
                    ok = 0;
                }
            }
        }
    }
    if (spell_data[id].realm == 4 && ok == 1) {
        for (i = 0; i < num_players && ok == 1; i++) {
            if (wizard_records[i].enchantments[16] > 0 && i != p) {
                tmp = Cost_Against_Dispel(wizard_records[p].casting_cost, p, spell_data[id].realm) + 500;
                tmp = 125000L / tmp;
                if (Roll_Die(250) <= tmp) {
                    Show_Overland_Fizzle_Message(p, i, id, "Life Force");
                    ok = 0;
                }
            }
        }
    }
    if (ok == 1) {
        cur_spell = id;
        if (id == 0xd5) {
            End_Game_By_Spell_Of_Mastery(p);
            ai_refresh_needed = 1;
        } else {
            switch (spell_data[id].type) {
            case 0:
                if (unit_count < 0x3d4 && (p == 0 || unit_count < 0x3b6)) {
                    if (id == 0x2b) {
                        ai_refresh_needed = 1;
                        Cast_Floating_Island(p);
                    } else {
                        Add_Unit(spell_data[id].f_20.w, p, wizard_records[p].summoning_circle_x, wizard_records[p].summoning_circle_y, wizard_records[p].summoning_circle_plane, -1);
                        Make_Room_In_Group(unit_count - 1);
                    }
                    flag = (id - 1) % 40;
                    flag = flag / 10;
                    if (id != 0x2b && (p == 0 || (enemy_spells == 1 && wizard_records[0].contacted[p] == 1 && wizard_records[0].enchantments[22] > 0))) {
                        Run_Summoning_Screen(spell_data[id].f_20.w, flag, p);
                        ai_refresh_needed = 1;
                    }
                    unit_list[unit_count - 1].finished = 0;
                    unit_list[unit_count - 1].moves = unit_list[unit_count - 1].movement;
                    if (p == 0) {
                        map_focus_x = unit_list[unit_count - 1].x;
                        map_focus_y = unit_list[unit_count - 1].y;
                        map_plane = unit_list[unit_count - 1].plane;
                        Select_Group_Of_Unit();
                    }
                    ok = 1;
                } else {
                    if (p == 0) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x15, 1, 0x96);
                        Show_Warning(message_buffer);
                    }
                    ok = 0;
                }
                break;
            case 4:
                ok = p == 0 ? Pick_Spell_Target(3, &v1, &v2, &v3, &v5, &v4, buf)
                            : AI_Pick_Square_Spell_Target(3, &v1, &v2, &v3, id, p);
                if (ok == 1) {
                    for (i = 0; i < city_count; i++) {
                        if (city_list[i].x == unit_list[v1].x && city_list[i].y == unit_list[v1].y && city_list[i].plane == unit_list[v1].plane)
                            ok = Spell_Passes_City_Defenses(id, i, p, me);
                    }
                }
                if (ok == 1) {
                    if (p == 0 || unit_list[v1].owner == 0 ||
                        (Square_Is_Visible(unit_list[v1].x, unit_list[v1].y, unit_list[v1].plane) && enemy_spells == 1)) {
                        ai_refresh_needed = 1;
                        Reset_Screen_Space();
                        Load_Spell_Animation(id);
                        Load_Spell_Sound(id);
                        Play_Overland_Spell_Animation(unit_list[v1].x, unit_list[v1].y, unit_list[v1].plane);
                        Redraw_And_Show_Main_Screen();
                    }
                    Change_Relations(-3, p, unit_list[v1].owner, 8, 0, v1);
                    Strike_Group_With_Spell(v1, id);
                }
                break;
            case 1:
            case 15:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    while (flag == 0 && ok == 1) {
                        flag = 1;
                        ok = Pick_Spell_Target(0, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            if (unit_list[v1].enchantments & spell_data[id].f_20.l) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "That unit already has ");
                                strcat(message_buffer, buf);
                                strcat(message_buffer, " cast on it");
                                Show_Warning(message_buffer);
                            }
                            if (id == 7 && (unit_list[v1].enchantments & 0x1000L)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x16, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 2 && (unit_list[v1].enchantments & 0x400L)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x17, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x29 && (unit_list[v1].enchantments & 0x20L)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x18, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if ((spell_data[id].type == 0xf || id == 0x5d) && !Unit_Not_Fantastic_Or_Undead(v1)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "Only normal units may have ");
                                strcat(message_buffer, buf);
                                strcat(message_buffer, " cast on them");
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x63 && (unit_types[unit_list[v1].unit_type].spell_abilities & 8)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0xa4 && (unit_types[unit_list[v1].unit_type].spell_abilities & 0x20)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x83 && (unit_types[unit_list[v1].unit_type].immunities & 8)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x45 && (unit_types[unit_list[v1].unit_type].immunities & 0x20)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x8a && (unit_types[unit_list[v1].unit_type].abilities & 4)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x3e && (unit_types[unit_list[v1].unit_type].abilities & 0x40)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0xb5 && (unit_types[unit_list[v1].unit_type].abilities & 0x800)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x3f && (unit_types[unit_list[v1].unit_type].abilities & 0x1000)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0x1f && (unit_types[unit_list[v1].unit_type].abilities & 0x2000)) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x57, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                            if (id == 0xaf && !Unit_Not_Fantastic_Or_Undead(v1) && (unit_list[v1].mutations & 0x20) == 0) {
                                flag = 0;
                                Reset_Screen_Space();
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "Only normal units and created undead may have ");
                                strcat(message_buffer, buf);
                                strcat(message_buffer, " cast on them");
                                Show_Warning(message_buffer);
                            }
                        }
                    }
                } else
                    ok = AI_Pick_Unit_Spell_Target(0, &v1, id, p);
                if (ok == 1) {
                    if (p == 0) {
                        Reset_Screen_Space();
                        Load_Spell_Sound(id);
                        Load_Spell_Animation(id);
                        Play_Overland_Spell_Animation(unit_list[v1].x, unit_list[v1].y, unit_list[v1].plane);
                        Redraw_And_Show_Main_Screen();
                    }
                    unit_list[v1].enchantments = unit_list[v1].enchantments | spell_data[id].f_20.l;
                    if (id == 0x82)
                        unit_list[v1].level = Calc_Unit_Level(v1);
                    if (id == 0xaf)
                        unit_list[v1].mutations = unit_list[v1].mutations | 0x20;
                }
                break;
            case 2:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    while (flag == 0 && ok == 1) {
                        flag = 1;
                        ok = Pick_Spell_Target(5, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            if (id == 0xcb) {
                                if (city_list[v1].x == wizard_records[0].summoning_circle_x && city_list[v1].y == wizard_records[0].summoning_circle_y &&
                                    city_list[v1].plane == wizard_records[0].summoning_circle_plane) {
                                    flag = 0;
                                    Redraw_And_Show_Main_Screen();
                                    Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x19, 1, 0x96);
                                    Show_Warning(message_buffer);
                                }
                            } else {
                                fp = city_list[v1].city_spells;
                                if (fp[spell_data[id].f_20.w] > 0) {
                                    flag = 0;
                                    Redraw_And_Show_Main_Screen();
                                    strcpy(message_buffer, "That city already has ");
                                    strcat(message_buffer, buf);
                                    strcat(message_buffer, " cast on it");
                                    Show_Warning(message_buffer);
                                }
                            }
                        }
                    }
                } else
                    ok = AI_Pick_City_Spell_Target(5, &v1, id, p);
                if (ok == 1) {
                    if (p == 0 || city_list[v1].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[v1].plane][city_list[v1].y][city_list[v1].x] && wizard_records[0].enchantments[22] > 0)) {
                        ai_refresh_needed = 1;
                        Open_City_Spell_View(v1, id, p);
                    }
                    if (id == 0xcb) {
                        wizard_records[p].summoning_circle_x = city_list[v1].x;
                        wizard_records[p].summoning_circle_y = city_list[v1].y;
                        wizard_records[p].summoning_circle_plane = city_list[v1].plane;
                    } else {
                        fp = city_list[v1].city_spells;
                        tmp = spell_data[id].f_20.w;
                        fp[tmp] = p + 1;
                    }
                    if (p == 0 || city_list[v1].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[v1].plane][city_list[v1].y][city_list[v1].x] && wizard_records[0].enchantments[22] > 0))
                        Run_City_Spell_View(v1, id, p);
                    if (p == 0 && id == 0xc)
                        Explore_Scouting_Range(city_list[v1].x, city_list[v1].y, city_list[v1].plane, 5);
                    if (id == 0x9b)
                        Apply_Consecration(v1);
                }
                break;
            case 11:
                if (p == 0) {
                    Run_Summoning_Screen(-1, 3, p);
                    x = Add_New_Item(0x89);
                    Hero_Items_Place_New_Items(1, &x);
                } else {
                    x = Add_New_Item(0x88 - p);
                    Give_Slain_Hero_Items(p, 1, &x);
                }
                cur_screen = 5;
                ok = 1;
                break;
            case 3:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    while (flag == 0 && ok == 1) {
                        ok = Pick_Spell_Target(6, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            fp = city_list[v1].city_spells;
                            if (fp[spell_data[id].f_20.w] > 0) {
                                Redraw_And_Show_Main_Screen();
                                strcpy(message_buffer, "That city already has ");
                                strcat(message_buffer, buf);
                                strcat(message_buffer, " cast on it");
                                Show_Warning(message_buffer);
                            } else if (id == 0xb7 && city_list[v1].owner < num_players && wizard_records[city_list[v1].owner].spell_books[4] > 0) {
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1a, 1, 0x96);
                                Show_Warning(message_buffer);
                            } else
                                flag = 1;
                        }
                    }
                } else
                    ok = AI_Pick_City_Spell_Target(6, &v1, id, p);
                if (ok == 1)
                    ok = Spell_Passes_City_Defenses(id, v1, p, me);
                if (ok == 1) {
                    if (p == 0 || city_list[v1].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[v1].plane][city_list[v1].y][city_list[v1].x] && wizard_records[0].enchantments[22] > 0)) {
                        ai_refresh_needed = 1;
                        Reset_Screen_Space();
                        Mark_Space(screen_space);
                        Open_City_Spell_View(v1, id, p);
                    }
                    fp = city_list[v1].city_spells;
                    tmp = spell_data[id].f_20.w;
                    fp[tmp] = p + 1;
                    if (p == 0 || city_list[v1].owner == 0 ||
                        (enemy_spells == 1 && square_explored[city_list[v1].plane][city_list[v1].y][city_list[v1].x] && wizard_records[0].enchantments[22] > 0))
                        Run_City_Spell_View(v1, id, p);
                }
                City_Attack_Spell_Relations(p, id, v1);
                break;
            case 9:
                ai_refresh_needed = 1;
                Run_Global_Spell_Screen(p, id);
                ok = 1;
                fp = (unsigned char far *)wizard_records[p].enchantments;
                tmp = spell_data[id].f_20.w;
                fp[tmp] = p + 1;
                if (id == 0x50)
                    time_stop_player = p + 1;
                if (id == 0x22)
                    Cast_Nature_Awareness(p);
                if (id == 0x9a)
                    Remove_Holy_Weapon_Enchantments(p);
                if (id == 0x9e) {
                    for (i = 0; i < unit_count; i++) {
                        if (unit_list[i].owner == p)
                            unit_list[i].level = Calc_Unit_Level(i);
                    }
                }
                if (id == 0xd1)
                    Awareness_Reveal_Cities(p);
                Enchantment_Spell_Relations(p, id, 1);
                break;
            case 5:
                ai_refresh_needed = 1;
                if (id == 0xd6)
                    Cast_Spell_Of_Return(p);
                if (id == 0x55)
                    ok = Cast_Corruption(p);
                if (id == 0xa)
                    ok = Cast_Earth_Lore(p);
                if (id == 0xf)
                    ok = Cast_Change_Terrain(p);
                if (id == 0x44)
                    ok = Cast_Stasis(p);
                if (id == 0x13)
                    ok = Cast_Natures_Cures(p);
                if (id == 0x1c)
                    ok = Cast_Move_Fortress(p);
                if (id == 0x12)
                    ok = Cast_Transmute(p);
                if (id == 3)
                    ok = Cast_Wall_Of_Stone(p);
                if (id == 0x1a)
                    ok = Cast_Earthquake(p);
                if (id == 0x2f)
                    ok = Cast_Word_Of_Recall(p);
                if (id == 0x37)
                    ok = Cast_Enchant_Road(p);
                if (id == 0x48)
                    ok = Cast_Spell_Ward(p);
                if (id == 0x4c)
                    ok = Cast_Spell_Binding(p);
                if (id == 0x5d)
                    ok = Cast_Chaos_Channels(p);
                if (id == 0xba)
                    ok = Cast_Warp_Node(p);
                if (id == 0x62)
                    ok = Cast_Raise_Volcano(p);
                if (id == 0x77)
                    ok = Cast_Call_The_Void(p);
                if (id == 0x84)
                    ok = Cast_Plane_Shift(p);
                if (id == 0x85)
                    ok = Cast_Resurrection(p);
                if (id == 0x8e)
                    ok = Cast_Incarnation(p);
                if (id == 0x4b)
                    ok = Cast_Great_Unsummoning(p);
                if (id == 0xc7)
                    ok = Cast_Death_Wish(p);
                if (id == 0xbb)
                    ok = Cast_Black_Wind(p);
                if (id == 0xad)
                    ok = Cast_Lycanthropy(p);
                if (id == 0xd0)
                    ok = Cast_Summon_Hero_Or_Champion(p, 1);
                if (id == 0xd4)
                    ok = Cast_Summon_Hero_Or_Champion(p, 2);
                break;
            case 6:
            case 17:
                if (p == 0) {
                    v1 = 0;
                    for (i = 1; i < num_players; i++) {
                        if (wizard_records[0].contacted[i] == 1 && wizard_fortresses[i].active == 1)
                            v1 = 1;
                    }
                    if (v1 == 1) {
                        ok = 1;
                        v1 = Run_Target_Wizard_Screen(id);
                    } else {
                        ok = 0;
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1b, 1, 0x96);
                        Far_String_Copy(buf, 0, spell_data + id);
                        strcat(message_buffer, buf);
                        strcat(message_buffer, " spell has failed.");
                        Show_Warning(message_buffer);
                    }
                } else {
                    ok = AI_Pick_Wizard_Spell_Target(&v1, id, p);
                    if (ok == 1) {
                        switch (spell_data[id].f_20.w) {
                        case 0:
                            y = spell_data[wizard_records[v1].casting_spell].cost - wizard_records[v1].casting_cost_left;
                            if (wizard_records[p].mana >= y) {
                                if (v1 == 0)
                                    Show_Overland_Fizzle_Message(0, p, wizard_records[0].casting_spell, "Spell Blast");
                                wizard_records[p].mana -= y;
                                if (wizard_records[v1].casting_spell != 0xd6) {
                                    wizard_records[v1].casting_spell = 0;
                                    wizard_records[v1].casting_cost_left = 0;
                                    wizard_records[v1].casting_cost = 0;
                                } else
                                    wizard_records[v1].casting_cost_left = Calculate_Spell_Cost(v1, 0xd6, 0);
                            }
                            break;
                        case 1:
                            Apply_Cruel_Unminding(v1);
                            break;
                        case 2:
                            Apply_Drain_Power(v1);
                            break;
                        case 3:
                            Apply_Subversion(v1);
                            break;
                        }
                    }
                }
                break;
            case 19:
                if (p == 0) {
                    flag = 0;
                    ok = 1;
                    Reset_Screen_Space();
                    Mark_Space(screen_space);
                    while (flag == 0 && ok == 1) {
                        ok = Pick_Spell_Target(4, &v1, &v2, &v3, &v5, &v4, buf);
                        if (ok == 1) {
                            flag = Square_Has_Dispel_Target(v1, v2, v3);
                            if (flag == 0) {
                                Redraw_And_Show_Main_Screen();
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer, 0x1c, 1, 0x96);
                                Show_Warning(message_buffer);
                            }
                        }
                    }
                } else
                    ok = AI_Pick_Square_Spell_Target(4, &v1, &v2, &v3, id, p);
                if (ok == 1) {
                    flag = 0;
                    if (p == 0)
                        flag = 1;
                    else {
                        for (i = 0; i < city_count && flag == 0; i++) {
                            if (city_list[i].x == v1 && city_list[i].y == v2 && city_list[i].plane == v3) {
                                if (city_list[i].owner == 0 ||
                                    (enemy_spells == 1 && square_explored[city_list[i].plane][city_list[i].y][city_list[i].x] && wizard_records[0].enchantments[22] > 0)) {
                                    ai_refresh_needed = 1;
                                    flag = 1;
                                    Reset_Screen_Space();
                                    Mark_Space(screen_space);
                                }
                            }
                        }
                    }
                    for (i = 0; i < unit_count && flag == 0; i++) {
                        if (unit_list[i].x == v1 && unit_list[i].y == v2 && unit_list[i].plane == v3) {
                            if (unit_list[i].owner == 0 ||
                                (Square_Is_Visible(unit_list[i].x, unit_list[i].y, unit_list[i].plane) && enemy_spells == 1 &&
                                 wizard_records[0].enchantments[22] > 0)) {
                                flag = 1;
                                ai_refresh_needed = 1;
                                Reset_Screen_Space();
                                Mark_Space(screen_space);
                            }
                        }
                    }
                    if (flag == 1) {
                        ai_refresh_needed = 1;
                        Load_Spell_Sound(id);
                        Load_Spell_Animation(id);
                        Play_Overland_Spell_Animation(v1, v2, v3);
                        Redraw_And_Show_Main_Screen();
                        Undo_Space_To_Mark(screen_space);
                    }
                    if (wizard_records[p].runemaster > 0)
                        wizard_records[p].casting_cost *= 2;
                    if (id == 0x34)
                        wizard_records[p].casting_cost *= 3;
                    Apply_Overland_Disenchant_Area(v1, v2, v3, p, wizard_records[p].casting_cost);
                }
                break;
            case 20:
                if (p == 0)
                    ok = Run_Disjunction_Screen(id, p);
                else {
                    ok = AI_Pick_Enemy_Enchantment(&v1, &v2, id, p);
                    if (ok == 1) {
                        if (wizard_records[p].runemaster > 0)
                            wizard_records[p].casting_cost *= 2;
                        if (id == 0x3d)
                            wizard_records[p].casting_cost *= 3;
                        tmp = Enchantment_To_Spell(v2);
                        x = Cost_Against_Dispel(spell_data[tmp].cost, v1, spell_data[tmp].realm) + wizard_records[p].casting_cost;
                        x = 250L * wizard_records[p].casting_cost / x;
                        if (Roll_Die(250) <= x) {
                            fp = (unsigned char far *)wizard_records[v1].enchantments;
                            fp[spell_data[tmp].f_20.w] = 0;
                            Show_Overland_Fizzle_Message(v1, p, tmp, "Disjunction");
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
        flag = -1;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[8] > 0 && i != p)
                flag = i;
        }
        if (flag >= 0 && (spell_data[id].realm == 2 || spell_data[id].realm == 4)) {
            ai_refresh_needed = 1;
            Apply_Natures_Wrath(p);
        }
    }
    wizard_records[p].casting_cost_left = 0;
    wizard_records[p].casting_cost = 0;
    wizard_records[p].casting_spell = 0;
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


