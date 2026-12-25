/*
 * Drawing the combat screen: the battlefield, buttons, active unit panel, the wizard's casting stats
 * and the units' damage bars.
 */
#include "GLOBALS.H"
/* [banner * 4 + n]: font colors 1-4 for a name in the combat status bar; banner 5 neutral */
char banner_font_colors[24] = {
    0x61, 0x62, 0x63, 0x64,
    0x42, 0x43, 0x44, 0x45,
    0x21, 0x22, 0x23, 0x24,
    0xC9, 0xCA, 0xCB, 0xA6,
    0xA0, 0xA1, 0xA2, 0xA3,
    0x1C, 0x1B, 0x1A, 0x19
};

/*
 * Redraws the whole combat screen: the battlefield, the buttons, each side's combat enchantment
 * icons (the human's on the right), the opponent's name ("Monsters", "Raiders", the city or the
 * lair) and the human wizard's in their banner colors, the casting stats, the active unit's panel
 * (or "All units are immobilized..."); then steps the vortex, tile spell, cursor and mud animations.
 */
void far Draw_Combat_Screen(void)
{
    char colors[6];
    int x;
    int has_space;
    int neutral_kind;       /* the neutral units: 1 Monsters (fantastic creatures), 2 Raiders */
    int first_help_region;  /* the four icons' help regions: 9 on the right, 13 on the left */
    int i;
    int name_start;

    Set_Draw_To_Back_Page();
    Build_Combat_Draw_List();
    Draw_Combat_Map();
    Reset_Window();
    num_combat_effects = Count_Combat_Effects();
    Draw_Combat_Buttons();
    /* each side's combat enchantment icons, four at a time */
    if (combat_attacker == human_player) {
        x = 247;
        first_help_region = 9;
    } else {
        x = 8;
        first_help_region = 13;
    }
    help_regions[9].help_entry = HELP_NONE;
    help_regions[10].help_entry = HELP_NONE;
    help_regions[11].help_entry = HELP_NONE;
    help_regions[12].help_entry = HELP_NONE;
    help_regions[13].help_entry = HELP_NONE;
    help_regions[14].help_entry = HELP_NONE;
    help_regions[15].help_entry = HELP_NONE;
    help_regions[16].help_entry = HELP_NONE;
    for (i = 0; i + first_attacker_enchantment_icon < num_attacker_enchantment_icons && i < 4; i++) {
        Draw_Picture(x + i * 17, 179, attacker_enchantment_icons[i + first_attacker_enchantment_icon][0]);
        help_regions[first_help_region + i].help_entry =
            attacker_enchantment_icons[i + first_attacker_enchantment_icon][1];
    }
    if (combat_defender == human_player) {
        x = 247;
        first_help_region = 9;
    } else {
        x = 8;
        first_help_region = 13;
    }
    for (i = 0; i + first_defender_enchantment_icon < num_defender_enchantment_icons && i < 4; i++) {
        Draw_Picture(x + i * 17, 179, defender_enchantment_icons[i + first_defender_enchantment_icon][0]);
        help_regions[first_help_region + i].help_entry =
            defender_enchantment_icons[i + first_defender_enchantment_icon][1];
    }
    /* the opponent's name */
    colors[0] = 0xF1;
    neutral_kind = 0;
    if (combat_opponent == PLAYER_NEUTRAL) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == combat_opponent) {
                if (unit_types[unit_list[battle_units[i].unit_idx].unit_type].abilities & ABILITY_FANTASTIC) {
                    neutral_kind = 1;
                    break;
                } else {
                    neutral_kind = 2;
                    break;
                }
            }
        }
    }
    if (combat_target_type == COMBAT_TARGET_UNITS) {
        for (i = 1; i < 5; i++) {
            colors[i] = banner_font_colors[wizard_records[combat_opponent].banner * 4 + i - 1];
        }
        Set_Font_Colors(4, colors);
        Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xF1);
        if (combat_opponent != PLAYER_NEUTRAL) {
            Draw_String_Centered(40, 168, wizard_records[combat_opponent].name);
        } else if (neutral_kind == 1) {
            Draw_String_Centered(40, 168, "Monsters");
        } else {
            Draw_String_Centered(40, 168, "Raiders");
        }
    } else {
        switch (combat_target_type) {
        case COMBAT_TARGET_CITY:
            for (i = 1; i < 5; i++) {
                colors[i] = banner_font_colors[wizard_records[combat_opponent].banner * 4 + i - 1];
            }
            Set_Font_Colors(4, colors);
            Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
            Set_Text_Shadow_Color(0xF1);
            if (combat_opponent != PLAYER_NEUTRAL) {
                Draw_String_Centered(40, 168, wizard_records[combat_opponent].name);
            } else if (neutral_kind != 0 && combat_attacker == PLAYER_NEUTRAL) {
                if (neutral_kind == 1) {
                    Draw_String_Centered(40, 168, "Monsters");
                } else {
                    Draw_String_Centered(40, 168, "Raiders");
                }
            } else {
                Draw_String_Centered(40, 168, combat_city_name);
            }
            break;
        /* a lair: the last word of its name, capitalized ("mysterious cave" is "Cave") */
        case COMBAT_TARGET_LAIR:
            strcpy(text_buf, lair_site_names[lair_sites[combat_target_idx].type]);
            name_start = 0;
            has_space = 0;
            for (i = 0; i < strlen(text_buf); name_start++, i++) {
                if (text_buf[name_start] == ' ') {
                    has_space = 1;
                    break;
                }
            }
            name_start++;
            if (has_space == 0) {
                name_start = 0;
            }
            text_buf[name_start] -= 'a' - 'A';
            for (i = 1; i < 5; i++) {
                colors[i] = banner_font_colors[combat_opponent * 4 + i - 1];
            }
            Set_Font_Colors(4, colors);
            Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
            Set_Text_Shadow_Color(0xF1);
            Draw_String_Centered(40, 167, text_buf + name_start);
            break;
        }
    }
    /* the human wizard's name */
    for (i = 1; i < 5; i++) {
        colors[i] = banner_font_colors[wizard_records[human_player].banner * 4 + i - 1];
    }
    Set_Font_Colors(4, colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xF1);
    Draw_String_Centered(278, 167, wizard_records[human_player].name);
    Draw_Combat_Casting_Stats();
    if (settings.auto_unit_information == 1) {
        Draw_Auto_Unit_Information();
    }
    Cycle_Palette_Color(0xC6, 0, 0, 0, 0x37, 0, 0, 0x0B);
    if (units_immobilized == 1 && auto_combat == 0 && active_battle_unit != -1) {
        if (battle_units[active_battle_unit].owner != human_side) {
            Draw_Active_Unit_Panel();
        } else if (combat_turn_started == 1) {
            colors[0] = 0xE3;
            colors[1] = 0xF3;
            Set_Font_Colors(0, colors);
            Set_Text_Shadow_Color(0xE3);
            Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
            Set_Font_Line_Spacing(1);
            Draw_Wrapped_Text(84, 167, 58, "All units are immobilized. Select an action.", ALIGN_LEFT);
        }
    } else {
        Draw_Active_Unit_Panel();
    }
    vortex_frame = vortex_frame + 1;
    if (vortex_frame > 5) {
        vortex_frame = 0;
    }
    tile_spell_frame = tile_spell_frame + 1;
    if (tile_spell_frame > 7) {
        tile_spell_frame = 0;
    }
    tile_cursor_frame = tile_cursor_frame + 1;
    if (tile_cursor_frame > 2) {
        tile_cursor_frame = 0;
    }
    mud_frame = mud_frame + 1;
    if (mud_frame > 4) {
        mud_frame = 0;
    }
}

/*
 * Draws the active unit's panel in the combat status bar: its figure centered in a 32x25 box (outlined
 * if its unit type has Invisibility), its Melee, Range and Moves, its hero or unit type name and its
 * damage bar; with no active unit (a Magic Vortex being moved) the vortex and "Move Magic Vortex 1 Space".
 */
void far Draw_Active_Unit_Panel(void)
{
    int hero_slot;
    int left;
    int top;
    int width;
    int height;
    int unit_idx;
    int unit_type;
    int owner;
    char colors[4];
    int x;
    int y;

    if (active_battle_unit != -1) {
        Draw_Figure_Picture_To_Bitmap(battle_units[active_battle_unit].figure_pictures_idx, FACING_RIGHT,
            battle_units[active_battle_unit].owner, battle_units[active_battle_unit].enchantment_outline,
            0);
        Apply_Picture_Effect(battle_units[active_battle_unit].picture_effect);
        if (unit_types[unit_list[battle_units[active_battle_unit].unit_idx].unit_type].abilities
            & ABILITY_INVISIBILITY) {
            Outline_Bitmap(work_picture_buf, 1);
        }
        unit_idx = battle_units[active_battle_unit].unit_idx;
        unit_type = unit_list[unit_idx].unit_type;
        x = 84;
        y = 173;
        Get_Bitmap_Solid_Bounds(work_picture_buf, &left, &top, &width, &height);
        x = x + ((32 - width) / 2 - left);
        y = y + ((25 - height) / 2 - top);
        Set_Bitmap_Remap_Flag(work_picture_buf);
        Draw_Bitmap(x, y, work_picture_buf);
        Draw_Active_Unit_Stats();
        colors[0] = 0xE3;
        colors[1] = 0xF3;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0xE3);
        Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
        Set_Font_Space_Width(1);
        owner = unit_list[unit_idx].owner;
        hero_slot = unit_list[unit_idx].hero_idx;
        if (hero_slot != -1) {
            strcpy(text_buf, wizard_records[owner].heroes[hero_slot].name);
        } else {
            strcpy(text_buf, unit_types[unit_type].name);
        }
        Draw_String_Centered(112, 167, text_buf);
        Draw_Picture(117, 194, damage_bar_picture);
        Draw_Damage_Bar(active_battle_unit, 118, 195);
    } else {
        /* the vortex's frame 1, then the frame its animation is at again */
        Set_Picture_Frame(vortex_picture, 1);
        Draw_Picture_To_Bitmap(vortex_picture, work_picture_buf);
        Set_Picture_Frame(vortex_picture, vortex_frame);
        x = 82;
        y = 170;
        Get_Bitmap_Solid_Bounds(work_picture_buf, &left, &top, &width, &height);
        x = x + ((32 - width) / 2 - left);
        y = y + ((25 - height) / 2 - top);
        Draw_Bitmap_Clipped(x, y, work_picture_buf);
        colors[0] = 0xE3;
        colors[1] = 0xF3;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(0xE3);
        Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
        Set_Font_Space_Width(1);
        Draw_String(115, 172, "Move");
        Draw_String(115, 178, "Magic");
        Draw_String(115, 184, "Vortex");
        Draw_String(115, 190, "1 Space");
    }
}

/*
 * Draws the combat screen's six buttons (Spell, Wait, Info, Auto, Flee, Done): in auto combat all but
 * Auto grayed; else Spell grayed unless the wizard or the active unit (with Moves left) can cast,
 * Info unless combat effects exist.
 */
void far Draw_Combat_Buttons(void)
{
    if (auto_combat == 1) {
        Set_Picture_Frame(combat_auto_button, 0);
        Draw_Picture(170, 178, combat_auto_button);
        Draw_Picture(144, 168, combat_spell_button_disabled);
        Draw_Picture(170, 168, combat_wait_button_disabled);
        Draw_Picture(170, 188, combat_done_button_disabled);
        Draw_Picture(144, 178, combat_info_button_disabled);
        Draw_Picture(144, 188, combat_flee_button_disabled);
    } else {
        /* LATENT BUG: while the human player moves their Magic Vortex, the Spell button would be
           grayed or not by whatever lies before the battle unit table. Player_Move_Vortex sets
           active_battle_unit to -1, so this reads battle_units[-1]; nothing sets it off, as the
           vortex moves only from Start_Combat_Turn, which has just set wizard_can_cast to 1. */
        if ((battle_units[active_battle_unit].moves > 0
             && (battle_units[active_battle_unit].mana >= 3 || Battle_Unit_Can_Cast_Spells(active_battle_unit) == 1
                 || battle_units[active_battle_unit].charges > 0))
            || wizard_can_cast == 1) {
            Set_Picture_Frame(combat_spell_button, 0);
            Draw_Picture(144, 168, combat_spell_button);
        } else {
            Draw_Picture(144, 168, combat_spell_button_disabled);
        }
        Set_Picture_Frame(combat_wait_button, 0);
        Draw_Picture(170, 168, combat_wait_button);
        Set_Picture_Frame(combat_done_button, 0);
        Draw_Picture(170, 188, combat_done_button);
        if (num_combat_effects > 0) {
            Set_Picture_Frame(combat_info_button, 0);
            Draw_Picture(144, 178, combat_info_button);
        } else {
            Draw_Picture(144, 178, combat_info_button_disabled);
        }
        Set_Picture_Frame(combat_auto_button, 0);
        Draw_Picture(170, 178, combat_auto_button);
        Set_Picture_Frame(combat_flee_button, 0);
        Draw_Picture(144, 188, combat_flee_button);
    }
}

/*
 * Draws the human wizard's combat casting stats in the status bar: Skill left this combat, Mana,
 * and "Range:", the casting cost multiplier for the distance from their fortress ("0.5x", "2x").
 * Changed in CP 1.60 (W109FEAT): the status bar also shows the combat turn's number.
 */
void far Draw_Combat_Casting_Stats(void)
{
    char digits[6];
    char multiplier_text[6];
    char colors[4];
    int cost_multiplier;

    colors[0] = 0xE3;
    colors[1] = 0xF3;
    Set_Font_Colors(0, colors);
    Set_Text_Shadow_Color(0xE3);
    Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
    Draw_Number_Right(236, 172, wizard_records[human_player].combat_skill_left);
    Draw_String(200, 172, "Skill:");
    Draw_Number_Right(236, 181, wizard_records[human_player].mana);
    Draw_String(200, 181, "Mana:");
    /* in tenths: 5 is 0.5x, 15 is 1.5x */
    cost_multiplier = Combat_Cost_Multiplier(human_player);
    itoa(cost_multiplier, digits, 10);
    Draw_String(200, 190, "Range:");
    if (cost_multiplier < 10) {
        multiplier_text[0] = '0';
        multiplier_text[1] = '.';
        multiplier_text[2] = digits[0];
        multiplier_text[3] = 'x';
        multiplier_text[4] = 0;
    } else {
        multiplier_text[0] = digits[0];
        multiplier_text[1] = 'x';
        multiplier_text[2] = 0;
        if (digits[1] != '0') {
            multiplier_text[1] = '.';
            multiplier_text[2] = digits[1];
            multiplier_text[3] = 'x';
            multiplier_text[4] = 0;
        }
    }
    Draw_String_Right(236, 190, multiplier_text);
}

/*
 * Draws the active unit's Melee, Range and Moves in the combat status bar, each with its icon:
 * the attack kinds' icons, and walking, flying or swimming/sailing for its movement.
 */
void far Draw_Active_Unit_Stats(void)
{
    int icon;
    int strength;
    int move_kind;
    char colors[4];

    colors[0] = 0xE3;
    colors[1] = 0xF3;
    Set_Font_Colors(0, colors);
    Set_Text_Shadow_Color(0xE3);
    Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
    icon = Battle_Unit_Melee_Icon(active_battle_unit);
    if (icon != -1) {
        strength = battle_units[active_battle_unit].melee;
        Draw_Number_Right(126, 174, strength);
        Draw_Picture(128, 172, active_unit_attack_icons[icon]);
    }
    icon = Battle_Unit_Range_Icon(active_battle_unit);
    if (icon != -1) {
        strength = battle_units[active_battle_unit].range;
        Draw_Number_Right(126, 181, strength);
        Draw_Picture(128, 179, active_unit_attack_icons[icon]);
    }
    if (battle_units[active_battle_unit].moves != 0) {
        Draw_Half_Moves(126, 188, battle_units[active_battle_unit].moves, ALIGN_RIGHT);
    } else {
        Draw_Number_Right(126, 188, battle_units[active_battle_unit].moves);
    }
    move_kind = Get_Move_Kind(active_battle_unit);
    icon = 0;               /* walking */
    if (move_kind == MOVE_KIND_FLYING) {
        icon = 1;
    }
    if (move_kind == MOVE_KIND_SAILING || move_kind == MOVE_KIND_SWIMMING) {
        icon = 2;
    }
    Draw_Picture(128, 186, movement_icons[icon]);
}

/*
 * Fills the combat draw list with the battlefield: decorations, terrain features, the figures and
 * combat spell pictures of every battle unit still in combat, missiles, Magic Vortexes, structures;
 * then advances the enchanted units' outline glow.
 */
void far Build_Combat_Draw_List(void)
{
    int figures_shown;
    int formation_size;
    int spell_effect;
    int unit;
    int figure;

    Clear_Combat_Draw_List();
    Add_Combat_Decorations();
    Add_Combat_Terrain_Features();
    Set_Sees_Invisible();
    for (unit = 0; unit < num_battle_units; unit++) {
        if (battle_units[unit].status != BATTLE_ACTIVE) {
            continue;
        }
        figures_shown = battle_units[unit].figures;
        formation_size = battle_units[unit].max_figures;
        /* Hydra: its unit is one figure, its figures are its heads */
        if (unit_list[battle_units[unit].unit_idx].unit_type == spell_data[SPELL_HYDRA].effect.w) {
            figures_shown = 1;
            formation_size = 1;
        }
        battle_units[unit].picture_effect = PICTURE_EFFECT_NONE;
        Set_Enchantment_Outline(unit);
        Set_Battle_Unit_Animation(unit);
        spell_effect = Set_Combat_Spell_Effect(unit);
        Set_Invisibility_Effect(unit);
        for (figure = 0; figure < figures_shown; figure++) {
            Add_Combat_Figure(battle_units[unit].figure_pictures_idx, battle_units[unit].x, battle_units[unit].y,
                battle_units[unit].facing_x, battle_units[unit].facing_y, battle_units[unit].move_step, figure,
                formation_size, battle_units[unit].owner, battle_units[unit].enchantment_outline,
                battle_units[unit].hit_severity, battle_units[unit].moving, battle_units[unit].figures_hit, 0);
        }
        /* BUG: a curse's animation, such as Confusion's or Weakness's, shows over an invisible enemy
           unit the human player cannot see, giving away where it stands. Add_Combat_Spell_Effect is
           called whenever Set_Combat_Spell_Effect returns a picture, even when
           Set_Invisibility_Effect has set PICTURE_EFFECT_HIDDEN. Fixed in CP 1.60 (W688FIX). */
        if (spell_effect != SPELL_PICTURE_NONE) {
            Add_Combat_Spell_Effect(battle_units[unit].x, battle_units[unit].y, battle_units[unit].facing_x,
                battle_units[unit].facing_y, battle_units[unit].move_step, spell_effect);
        }
    }
    Add_Combat_Missiles();
    Add_Combat_Vortexes();
    Add_Combat_Structures();
    Step_Unit_Glow();
}

/* Draws battle unit `battle_unit`'s damage bar: a line from (x, y) up to 20 pixels long for the
   share of its figures' Hit Points it has left, colored by that length. */
void far Draw_Damage_Bar(int battle_unit, int x, int y)
{
    int bar_length;
    int max_hits;
    int hits_left;
    int damage;
    int color;

    max_hits = battle_units[battle_unit].hit_points * battle_units[battle_unit].max_figures;
    /* the figures lost, plus the damage the front figure has taken */
    damage = (battle_units[battle_unit].max_figures - battle_units[battle_unit].figures)
        * battle_units[battle_unit].hit_points;
    if (battle_units[battle_unit].front_figure_damage > 0) {
        damage += battle_units[battle_unit].front_figure_damage;
    }
    hits_left = max_hits - damage;
    if (hits_left > 0) {
        bar_length = hits_left * 20 / max_hits - 1;
        if (bar_length >= 13) {
            color = 0xD9;
        } else if (bar_length >= 6) {
            color = 0xD3;
        } else {
            color = 0xCA;
        }
        VGA_Draw_Line(x, y, x + bar_length, y, color);
    }
}
