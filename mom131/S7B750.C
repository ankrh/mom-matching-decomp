/* FUN_7B750: counts the units still in play on the combat_attacker and combat_defender sides and returns the side that won, or the side that retreats (it sets the field at 0x54 of each of that side's units and marks them retreating), or -1 if the battle goes on.
   FUN_7B90E: calls Set_Bitmap_Remap_Flag on work_picture_buf, then for modes 1-5 calls FUN_15708 on it with (0xE8, 0xE8), followed by Greyscale_Bitmap(1), Tint_Bitmap(0x68), Tint_Bitmap(0x28) or FUN_1387D(0xE9); mode 5 calls FUN_15708 with (1, 0xE4) before the (0xE8, 0xE8) call. Built with -a, which word-aligns its jump table.
   FUN_7BD5E: unless the row it is given is -1, calls Outline_Bitmap_Skip_Remaps(work_picture_buf, 0xFF), then passes Replace_Bitmap_Color_Scattered the 8-byte realm_glow_colors entry for that row and column glow_step, with 0xFF.
   FUN_7C326: unless mouse_battle_unit is -1 or 36 or more, draws that unit's info box at (0xFA, 4)-(0x13E, 0x2B): the name of its type's hero (wizard_records f_76 slot) or of its unit_types kind, the f_00 and f_01 bytes with the combat_stat_icons icons that Battle_Unit_Melee_Icon and Battle_Unit_Range_Icon pick, the f_07 byte, an icon for Get_Move_Kind's result, Draw_Damage_Bar's bar, the f_05 and f_06 bytes, f_40 or f_03 with a label, and one combat_stat_icons icon per point of its type's f_0C past 0, 3 or 6.
   Set_Enchantment_Outline: sets a battle unit's enchantment_outline to the realm_glow_colors row of its first unit enchantment (or Haste) in a fixed order, or -1 if it has none or is invisible.
   Set_Sees_Invisible: sets attacker_sees_invisible or defender_sees_invisible when a unit of that side still in play has Illusions Immunity.
   Set_Combat_Spell_Effect: sets a battle unit's picture_effect for Black Sleep or Warp Creature and returns the combat_spell_pictures index of the first combat spell shown over it, or -1.
   Battle_Unit_Melee_Icon: returns the combat_stat_icons index of a battle unit's Melee icon by its weapon_quality, or -1 if it has no melee attack.
   Battle_Unit_Range_Icon: returns the combat_stat_icons index of a battle unit's Range icon by its ranged_attack_type, or -1 unless that is 10-39. */
#include "MOM.H"

int far FUN_7B750(void)
{
    int i;
    int n1;
    int n2;

    n1 = 0;
    n2 = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0) {
            if (battle_units[i].owner == combat_attacker) {
                if (battle_units[i].confusion == 2) {
                    n2++;
                } else {
                    n1++;
                }
            } else if (battle_units[i].owner == combat_defender) {
                if (battle_units[i].confusion == 2) {
                    n1++;
                } else {
                    n2++;
                }
            }
        }
    }
    if (n1 == 0) {
        return combat_defender;
    }
    if (n2 == 0) {
        return combat_attacker;
    }
    if (combat_turn > 50) {
        return combat_defender;
    }
    if (computer_side != 5 && wizard_city_combat == 0 && combat_turn > 1 && FUN_9F7B8(computer_side) == 1) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == computer_side) {
                battle_units[i].action = 150;
                if (battle_units[i].status == 0) {
                    battle_units[i].status = 2;
                }
            }
        }
        opponent_fled = 1;
        return human_side;
    }
    return -1;
}

/* Recolours the figure picture in work_picture_buf to the player's banner: its colours 0xD6-0xDA
   become the five banner_colors of that wizard's banner. */
void far Set_Banner_Colors(int player)
{
    int banner;
    int i;

    banner = wizard_records[player].banner;
    for (i = 0; i < 5; i++) {
        Replace_Bitmap_Color(work_picture_buf, 0xD6 + i, banner_colors[banner][i]);
    }
}

/* Highlights the figure picture in work_picture_buf (colour 1 becomes 0xC6) when the battle unit
   it shows is the one under the mouse. */
void far Highlight_Mouse_Battle_Unit(int unit)
{
    if (mouse_battle_unit == unit) {
        Replace_Bitmap_Color(work_picture_buf, 1, 0xC6);
    }
}

void far FUN_7B90E(int mode)
{
    Set_Bitmap_Remap_Flag(work_picture_buf);
    switch (mode) {
    case 1:
        FUN_15708(work_picture_buf, 0xE8, 0xE8);
        Greyscale_Bitmap(work_picture_buf, 1);
        break;
    case 2:
        FUN_15708(work_picture_buf, 0xE8, 0xE8);
        Tint_Bitmap(work_picture_buf, 0x68);
        break;
    case 3:
        FUN_15708(work_picture_buf, 0xE8, 0xE8);
        Tint_Bitmap(work_picture_buf, 0x28);
        break;
    case 4:
        FUN_15708(work_picture_buf, 0xE8, 0xE8);
        FUN_1387D(work_picture_buf, 0xE9);
        break;
    case 5:
        FUN_15708(work_picture_buf, 1, 0xE4);
        FUN_15708(work_picture_buf, 0xE8, 0xE8);
        break;
    }
}

/* Sets the battle unit's enchantment_outline to the realm_glow_colors row of the first of its unit
   enchantments (or Haste, combat_spells 0x800) in a fixed order; -1 if it has none or is invisible. */
void far Set_Enchantment_Outline(int unit)
{
    unsigned long flags;
    int combat_spells;
    int outline;

    outline = -1;
    flags = battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
    combat_spells = battle_units[unit].combat_spells;
    /* Invisibility, as an enchantment or an ability, shows no outline */
    if ((flags & 0x8000L) != 0 || (battle_units[unit].abilities & 0x40) != 0) {
        flags = 0;
        combat_spells = 0;
    }
    if (flags != 0 || combat_spells != 0) {
        if ((flags & 0x40L) != 0) {
            outline = 3;
        } else if ((flags & 0x40000L) != 0) {
            outline = 4;
        } else if ((flags & 0x40000000L) != 0) {
            outline = 2;
        } else if ((flags & 0x10000000L) != 0) {
            outline = 2;
        } else if ((combat_spells & 0x800) != 0) {
            outline = 4;
        } else if ((flags & 0x10L) != 0) {
            outline = 1;
        } else if ((flags & 0x4000000L) != 0) {
            outline = 2;
        } else if ((flags & 0x1000L) != 0) {
            outline = 3;
        } else if ((flags & 0x80000L) != 0) {
            outline = 4;
        } else if ((flags & 0x10000L) != 0) {
            outline = 4;
        } else if ((flags & 0x400L) != 0) {
            outline = 3;
        } else if ((flags & 0x400000L) != 0) {
            outline = 2;
        } else if ((flags & 0x80000000L) != 0) {
            outline = 2;
        } else if ((flags & 0x80L) != 0) {
            outline = 3;
        } else if ((flags & 0x20000L) != 0) {
            outline = 4;
        } else if ((flags & 0x200000L) != 0) {
            outline = 0;
        } else if ((flags & 0x20L) != 0) {
            outline = 1;
        } else if ((flags & 0x8000000L) != 0) {
            outline = 3;
        } else if ((flags & 0x1L) != 0) {
            outline = 0;
        } else if ((flags & 0x2L) != 0) {
            outline = 4;
        } else if ((flags & 0x4000L) != 0) {
            outline = 4;
        } else if ((flags & 0x1000000L) != 0) {
            outline = 2;
        } else if ((flags & 0x4L) != 0) {
            outline = 1;
        } else if ((flags & 0x20000000L) != 0) {
            outline = 2;
        } else if ((flags & 0x100L) != 0) {
            outline = 3;
        } else if ((flags & 0x2000L) != 0) {
            outline = 2;
        } else if ((flags & 0x8L) != 0) {
            outline = 1;
        } else if ((flags & 0x800L) != 0) {
            outline = 3;
        } else if ((flags & 0x100000L) != 0) {
            outline = 0;
        } else if ((flags & 0x2000000L) != 0) {
            outline = 2;
        } else if ((flags & 0x800000L) != 0) {
            outline = 2;
        } else if ((flags & 0x200L) != 0) {
            outline = 3;
        }
    }
    battle_units[unit].enchantment_outline = outline;
}

void far FUN_7BD5E(int row)
{
    if (row != -1) {
        Outline_Bitmap_Skip_Remaps(work_picture_buf, 0xFF);
        Replace_Bitmap_Color_Scattered(work_picture_buf, 0xFF, realm_glow_colors[row][glow_step]);
    }
}

/* Sets attacker_sees_invisible or defender_sees_invisible when a unit of that side still in play has
   Illusions Immunity (immunities 0x8), which lets it see invisible units. */
void far Set_Sees_Invisible(void)
{
    int i;

    attacker_sees_invisible = 0;
    defender_sees_invisible = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == 0) {
            if (battle_units[i].owner == combat_attacker) {
                if ((battle_units[i].immunities & 8) != 0) {
                    attacker_sees_invisible = 1;
                }
            } else if (battle_units[i].owner == combat_defender) {
                if ((battle_units[i].immunities & 8) != 0) {
                    defender_sees_invisible = 1;
                }
            }
        }
    }
}

/* Sets an invisible battle unit's picture_effect: 4 (a silhouette) when the human player owns it, the
   other side sees invisible units or an enemy unit stands next to it; else 5 (hidden). */
void far Set_Invisibility_Effect(int unit)
{
    int i;
    unsigned long enchantments;
    int owner;
    int distance;
    int seen;

    owner = battle_units[unit].owner;
    enchantments = battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
    seen = 1;
    /* Invisibility, as an enchantment or an ability */
    if ((enchantments & 0x8000L) != 0 || (battle_units[unit].abilities & 0x40) != 0) {
        seen = 0;
        if (owner == combat_defender && attacker_sees_invisible == 1) {
            seen = 1;
            battle_units[unit].picture_effect = 4;
        }
        if (owner == combat_attacker && defender_sees_invisible == 1) {
            seen = 1;
            battle_units[unit].picture_effect = 4;
        }
        if (owner == human_side) {
            seen = 1;
            battle_units[unit].picture_effect = 4;
        }
        if (seen == 0) {
            battle_units[unit].picture_effect = 5;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == 0 && battle_units[i].owner != owner) {
                    distance = Battle_Unit_Distance(unit, i);
                    if (distance < 2) {
                        seen = 1;
                        battle_units[unit].picture_effect = 4;
                    }
                }
            }
        }
    }
}

/* Sets the battle unit's picture_effect for Black Sleep (1, grey) or Warp Creature (3, tinted), and
   returns the combat_spell_pictures index of its first combat spell shown over it, or -1:
   Vertigo, Confusion, Whirlwind, Mind Storm, Shatter, Weakness, Mind Twist, or Web while it holds. */
int far Set_Combat_Spell_Effect(int unit)
{
    if ((battle_units[unit].combat_spells & 0x40) != 0) {
        battle_units[unit].picture_effect = 1;
    }
    if ((battle_units[unit].combat_spells & 0x80) != 0 || (battle_units[unit].combat_spells & 0x100) != 0 ||
        (battle_units[unit].combat_spells & 0x200) != 0) {
        battle_units[unit].picture_effect = 3;
    }
    if ((battle_units[unit].combat_spells & 0x1) != 0) {
        return 0;
    }
    if ((battle_units[unit].combat_spells & 0x2) != 0) {
        return 1;
    }
    if ((battle_units[unit].combat_spells & 0x4) != 0) {
        return 2;
    }
    if ((battle_units[unit].combat_spells & 0x8) != 0) {
        return 3;
    }
    if ((battle_units[unit].combat_spells & 0x10) != 0) {
        return 4;
    }
    if ((battle_units[unit].combat_spells & 0x20) != 0) {
        return 5;
    }
    if ((battle_units[unit].combat_spells & 0x400) != 0) {
        return 6;
    }
    if ((battle_units[unit].combat_spells & 0x1000) != 0 && battle_units[unit].web_hit_points > 0) {
        return 7;
    }
    return -1;
}

/* Sets a battle unit's always_animated (a unit of immunities flag 0x200 while it flies, a Great Wyrm
   or a Fire Elemental) and f_62 (a unit of flag 0x200 shows that animation, not walking, as it moves). */
void far Set_Battle_Unit_Animation(int unit)
{
    int animated_moving;
    int always_animated;

    animated_moving = 0;
    always_animated = 0;
    if ((battle_units[unit].immunities & 0x200) != 0) {
        animated_moving = 1;
        /* called with an extra 0 argument, as the original pushes it */
        always_animated = ((int (far *)(int, int))Battle_Unit_Has_Flying_Movement)(unit, 0);
    }
    /* the units of Great Wyrm and Fire Elemental */
    if (unit_list[battle_units[unit].unit_idx].unit_type == spell_data[39].f_20.w ||
        unit_list[battle_units[unit].unit_idx].unit_type == spell_data[90].f_20.w) {
        always_animated = 1;
    }
    battle_units[unit].always_animated = always_animated;
    battle_units[unit].f_62 = animated_moving;
}

/* Returns the combat_stat_icons index of the battle unit's Melee icon, as Get_Melee_Icon picks it from
   its weapon_quality, or -1 if it has no melee attack. */
int far Battle_Unit_Melee_Icon(int unit)
{
    int weapon_quality;
    int icon;

    icon = -1;
    if (battle_units[unit].melee > 0) {
        weapon_quality = battle_units[unit].weapon_quality;
        if (weapon_quality > 0) {
            switch (weapon_quality) {
            case 2:
                icon = 3;
                break;
            case 3:
                icon = 2;
                break;
            case 4:
                icon = 4;
                break;
            default:
                icon = 0;
                break;
            }
        } else {
            icon = 0;
        }
    }
    return icon;
}

/* Returns the combat_stat_icons index of the battle unit's Range icon, as Get_Range_Icon picks it
   (1 magical, 6 rocks or bullets, 5 arrows), or -1 unless its ranged_attack_type is 10-39. */
int far Battle_Unit_Range_Icon(int unit)
{
    int icon;
    int ranged_attack_type;

    icon = -1;
    ranged_attack_type = battle_units[unit].ranged_attack_type;
    if (ranged_attack_type != -1) {
        if (ranged_attack_type / 10 == 1 || ranged_attack_type / 10 == 2 || ranged_attack_type / 10 == 3) {
            /* Get_Range_Icon's switch: its cases 100-103 never get past the test above */
            switch (ranged_attack_type) {
            case 100:
                icon = 8;
                break;
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
                icon = 1;
                break;
            case 101:
            case 102:
            case 103:
                icon = 7;
                break;
            case 10:
            case 11:
            case 21:
            case 22:
                icon = 6;
                break;
            default:
                icon = 5;
                break;
            }
        }
    }
    return icon;
}

void far FUN_7C326(void)
{
    int x1;
    int y1;
    int n;
    int owner;
    int kind;
    int type;
    int pic;
    int r;
    int i;
    int x2;
    int y2;
    int j;
    char buf[2];
    int v1;
    int v2;

    if (mouse_battle_unit == -1) {
        return;
    }
    if (mouse_battle_unit >= 36) {
        return;
    }
    x1 = 0xFA;
    y1 = 4;
    x2 = 0x13E;
    y2 = 0x2B;
    Draw_Rectangle_Effect(x1, y1, x2, y2, 0xF, 8);
    VGA_Draw_Line(x1, y1, x1, y2, 0xE6);
    VGA_Draw_Line(x1, y1, x2 - 1, y1, 0xE6);
    VGA_Draw_Line(x2, y1, x2, y2, 0xED);
    VGA_Draw_Line(x1 + 1, y2, x2, y2, 0xED);
    buf[0] = 0xB6;
    buf[1] = 0xB1;
    Set_Font_Colors(0, buf);
    Set_Font_Style_Shadow_Down(0, 0xF, 0, 0);
    Set_Text_Background_Color(0xB6);
    Set_Text_Shadow_Color(2);
    type = battle_units[mouse_battle_unit].unit_idx;
    owner = unit_list[type].owner;
    n = unit_list[type].hero_idx;
    kind = unit_list[type].unit_type;
    if (n != -1) {
        strcpy(text_buf, wizard_records[owner].heroes[n].name);
    } else {
        strcpy(text_buf, unit_types[kind].name);
    }
    Draw_String_Centered(x1 + (x2 - x1) / 2, y1 + 2, text_buf);
    n = Battle_Unit_Melee_Icon(mouse_battle_unit);
    if (n != -1) {
        j = battle_units[mouse_battle_unit].melee;
        Draw_Number_Right(x1 + 9, y1 + 10, j);
        FUN_13913(x1 + 11, y1 + 8, combat_stat_icons[n]);
    }
    n = Battle_Unit_Range_Icon(mouse_battle_unit);
    if (n != -1) {
        j = battle_units[mouse_battle_unit].range;
        Draw_Number_Right(x1 + 9, y1 + 17, j);
        FUN_13913(x1 + 11, y1 + 15, combat_stat_icons[n]);
    }
    if (battle_units[mouse_battle_unit].moves != 0) {
        FUN_743C3(x1 + 9, y1 + 24, battle_units[mouse_battle_unit].moves, 1);
    } else {
        Draw_Number_Right(x1 + 9, y1 + 24, battle_units[mouse_battle_unit].moves);
    }
    r = Get_Move_Kind(mouse_battle_unit);
    n = 11;
    if (r == 2) {
        n = 12;
    }
    if (r == 4 || r == 5) {
        n = 13;
    }
    FUN_13913(x1 + 11, y1 + 22, combat_stat_icons[n]);
    Draw_String(x1 + 3, y1 + 32, "Hits");
    Draw_Rectangle_Effect(x1 + 19, y1 + 34, x1 + 38, y1 + 34, 3);
    VGA_Draw_Line(x1 + 19, y1 + 35, x1 + 38, y1 + 35, 1);
    Draw_Damage_Bar(mouse_battle_unit, x1 + 19, y1 + 34);
    v1 = battle_units[mouse_battle_unit].defense;
    Draw_Number_Right(x1 + 48, y1 + 10, v1);
    FUN_13913(x1 + 50, y1 + 8, combat_stat_icons[9]);
    v2 = battle_units[mouse_battle_unit].resistance;
    Draw_Number_Right(x1 + 48, y1 + 17, v2);
    FUN_13913(x1 + 50, y1 + 15, combat_stat_icons[14]);
    if (battle_units[mouse_battle_unit].mana > 0) {
        Draw_Number_Right(x1 + 48, y1 + 24, battle_units[mouse_battle_unit].mana);
        Draw_String(x1 + 51, y1 + 24, "mp");
    } else if (battle_units[mouse_battle_unit].ammo > 0) {
        Draw_Number_Right(x1 + 48, y1 + 24, battle_units[mouse_battle_unit].ammo);
        Draw_String(x1 + 51, y1 + 24, "ammo");
    }
    if (unit_list[type].level > 0) {
        if (unit_list[type].level > 6) {
            pic = combat_stat_icons[17];
            n = 6;
        } else if (unit_list[type].level > 3) {
            pic = combat_stat_icons[16];
            n = 3;
        } else {
            pic = combat_stat_icons[15];
            n = 0;
        }
        for (i = 0, j = n; j < unit_list[type].level; i++, j++) {
            FUN_13913(x1 + i * 5 + 48, y1 + 33, pic);
        }
    }
}
