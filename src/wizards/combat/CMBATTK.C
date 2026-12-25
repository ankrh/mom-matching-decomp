/*
 * The human player's aiming of combat spells; the animation of attacks; damage dealt to battle units;
 * and the messages of a combat.
 */
#include "GLOBALS.H"
int spell_target_mode; /* SPELL_AIM_ constants */

/* While the human player aims a combat spell: sets the cursor over the whole screen for the
   square under the pointer, by spell_target_mode, the animated target cursor where the
   spell may be aimed and CURSOR_NOT_ALLOWED where not. */
void far Set_Spell_Target_Cursor(void)
{
    int x;
    int i;
    int unit;
    int pointer_x;
    int pointer_y;
    int y;
    int offset;

    combat_mouse_region->cursor = CURSOR_HAND;
    mouse_battle_unit = -1;
    offset = 4;
    pointer_x = Get_Pointer_X() + offset;
    pointer_y = Get_Pointer_Y() + offset;
    mouse_tile_shown = 0;
    if (offset + 0xA8 > pointer_y) {  /* above the combat panel */
        x = Screen_To_Combat_Square_X(pointer_x, pointer_y);
        y = Screen_To_Combat_Square_Y(pointer_x, pointer_y);
        switch (combat_grid[y][x]) {
        /* two empty-square cases, out of reach and in reach, each with its own
           copy of the code: the original's bytes have both */
        case GRID_OUT_OF_REACH:
            if (spell_target_mode < SPELL_AIM_ENEMY)
                combat_mouse_region->cursor = CURSOR_SPELL;
            else
                combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
            break;
        case GRID_REACHABLE:
            if (spell_target_mode < SPELL_AIM_ENEMY)
                combat_mouse_region->cursor = CURSOR_SPELL;
            else
                combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
            break;
        default:
            mouse_tile_shown = 1;
            mouse_tile_x = x;
            mouse_tile_y = y;
            tile_cursor_frame = (tile_cursor_frame + 1) % 3;
            unit = combat_grid[y][x];
            mouse_battle_unit = unit;
            if (battle_units[unit].owner != PLAYER_HUMAN) {
                if (spell_target_mode == SPELL_AIM_ENEMY || spell_target_mode == SPELL_AIM_SQUARE
                    || spell_target_mode == SPELL_AIM_ANY_UNIT
                    || (spell_target_mode == SPELL_AIM_NORMAL_ENEMY && battle_units[unit].race < RACE_ARCANE))
                    combat_mouse_region->cursor = CURSOR_SPELL;
                else
                    combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
            } else {
                if (spell_target_mode == SPELL_AIM_OWN || spell_target_mode == SPELL_AIM_SQUARE
                    || spell_target_mode == SPELL_AIM_ANY_UNIT
                    || (spell_target_mode == SPELL_AIM_NORMAL_OWN && battle_units[unit].race < RACE_ARCANE)
                    || (spell_target_mode == SPELL_AIM_HERO && unit_list[battle_units[unit].unit_idx].hero_idx > -1))
                    combat_mouse_region->cursor = CURSOR_SPELL;
                else
                    combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
            }
            break;
        }
    }
    /* BUG: while a summoning, Raise Dead, Animate Dead, Disrupt or Dispel Magic is aimed, the pointer
       over the combat panel and its Cancel button may show as the no-target or the target cursor.
       x and y are set only above the panel, so the tests below for SPELL_AIM_CITY_WALL,
       SPELL_AIM_RIGHT_HALF, SPELL_AIM_LEFT_HALF and SPELL_AIM_ANY_UNIT go by leftover
       stack values. Fixed in CP 1.60 (W729FIX). */
    if (spell_target_mode == SPELL_AIM_RIGHT_HALF && x < COMBAT_RIGHT_HALF_X)
        combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
    if (spell_target_mode == SPELL_AIM_LEFT_HALF && x > COMBAT_RIGHT_HALF_X - 1)
        combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
    if (spell_target_mode == SPELL_AIM_CITY_WALL) {
        combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
        if (Square_Has_Standing_City_Wall(x, y) != 0)
            combat_mouse_region->cursor = CURSOR_SPELL;
    }
    if (spell_target_mode == SPELL_AIM_ANY_UNIT) {
        for (i = 0; i < num_vortexes; i++) {
            if (vortexes[i].x == x && vortexes[i].y == y)
                combat_mouse_region->cursor = CURSOR_SPELL;
        }
    }
    if (combat_mouse_region->cursor == CURSOR_SPELL)
        combat_mouse_region->cursor = anim_frame + CURSOR_SPELL_ANIMATION;
    anim_frame = (anim_frame + 1) % 5;
    combat_mouse_region->hotspot = 2;
    combat_mouse_region->x1 = 0;
    combat_mouse_region->y1 = 0;
    combat_mouse_region->x2 = SCREEN_WIDTH - 1;
    combat_mouse_region->y2 = SCREEN_HEIGHT - 1;
    Set_Mouse_Regions(1, combat_mouse_region);
}

/* Redraws the combat screen while a combat spell's target is picked: the battlefield, the prompt
   box (CMBTFX 28) at the panel's right with message_buffer in it, and the target cursor. */
void far Draw_Combat_Spell_Target_Screen(void)
{
    int prompt_box;

    Draw_Combat_Screen();
    Mark_Space(screen_space);
    prompt_box = Append_LBX_Entry_To_Space("cmbtfx", 28, screen_space);
    Undo_Space_To_Mark(screen_space);  /* released at once: nothing is loaded before it is drawn */
    Draw_Picture(238, 164, prompt_box);
    Set_Text_Shadow_Color(0xF0);
    Set_Text_Background_Color(0xE3);
    Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    Set_Font_Space_Width(1);
    Draw_Wrapped_Text(241, 168, 75, message_buffer, ALIGN_LEFT);
    Set_Spell_Target_Cursor();
}

/* The human player aims a combat spell on the battlefield, warned of each target it may not
   take; returns the target battle unit, NOT_A_UNIT for a square with no unit or TARGET_CANCELLED, and
   the square in *square_x, *square_y. */
int far Select_Combat_Spell_Target(int spell, int *square_x, int *square_y)
{
    int map_control;
    int cancel_button;
    int x;
    int y;
    int input;
    int unit;
    int i;
    long enchantments;
    int j;
    char spell_name[20];
    int done;

    Set_Redraw_Routine(Draw_Combat_Spell_Target_Screen, 2);
    anim_frame = 0;
    if (spell == SPELL_NONE) {
        spell_target_mode = SPELL_AIM_EMPTY_SQUARE;
    } else {
        switch (spell_data[spell].type) {
        case SPELL_TYPE_DAMAGE:
        case SPELL_TYPE_DESTRUCTION:
        case SPELL_TYPE_CURSE:
        case SPELL_TYPE_UNRESISTED_CURSE:
        case SPELL_TYPE_VARIABLE_DAMAGE:
        case SPELL_TYPE_VARIABLE_DESTRUCTION:
            spell_target_mode = SPELL_AIM_ENEMY;
            break;
        case SPELL_TYPE_NORMAL_UNIT_CURSE:
            spell_target_mode = SPELL_AIM_NORMAL_ENEMY;
            break;
        case SPELL_TYPE_DISPEL_MAGIC:  /* Dispel Magic, Dispel Magic True */
            spell_target_mode = SPELL_AIM_ANY_UNIT;
            break;
        case SPELL_TYPE_UNIT_ENCHANTMENT:
            spell_target_mode = SPELL_AIM_OWN;
            break;
        case SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT:
            spell_target_mode = SPELL_AIM_NORMAL_OWN;
            break;
        case SPELL_TYPE_SUMMONING:  /* a summoning: a square on the caster's own half */
            if (combat_attacker == PLAYER_HUMAN)
                spell_target_mode = SPELL_AIM_RIGHT_HALF;
            else
                spell_target_mode = SPELL_AIM_LEFT_HALF;
            /* falls through, harmlessly: none of the spells below is a summoning */
        case SPELL_TYPE_SPECIAL:
            if (spell == SPELL_HEALING)
                spell_target_mode = SPELL_AIM_OWN;
            if (spell == SPELL_RAISE_DEAD || spell == SPELL_ANIMATE_DEAD) {
                if (combat_attacker == PLAYER_HUMAN)
                    spell_target_mode = SPELL_AIM_RIGHT_HALF;
                else
                    spell_target_mode = SPELL_AIM_LEFT_HALF;
            }
            if (spell == SPELL_WARP_CREATURE || spell == SPELL_CREATURE_BINDING || spell == SPELL_WARP_WOOD)
                spell_target_mode = SPELL_AIM_ENEMY;
            if (spell == SPELL_EARTH_TO_MUD || spell == SPELL_CRACKS_CALL)
                spell_target_mode = SPELL_AIM_SQUARE;
            if (spell == SPELL_MAGIC_VORTEX)
                spell_target_mode = SPELL_AIM_EMPTY_SQUARE;
            if (spell == SPELL_DISRUPT)
                spell_target_mode = SPELL_AIM_CITY_WALL;
            if (spell == SPELL_RECALL_HERO)
                spell_target_mode = SPELL_AIM_HERO;
            if (spell == SPELL_WORD_OF_RECALL)
                spell_target_mode = SPELL_AIM_OWN;
            break;
        }
    }
    Clear_Controls();
    map_control = Add_Grid_Control(0, 0, 1, 1, 319, 168, &x, &y, -1);
    cancel_button = Add_Button(263, 186, "", combat_cancel_button, HOTKEY_ESC, -1);
    done = 0;
    while (done == 0) {
        strcpy(message_buffer, "Select a target for a ");
        Far_String_Copy(spell_name, 0, spell_data[spell].name);
        strcat(message_buffer, spell_name);
        strcat(message_buffer, " spell.");
        Mark_Time();
        input = Get_Input();
        if (input == cancel_button) {
            done = 1;
            unit = TARGET_CANCELLED;
        }
        if (input == map_control) {
            /* the pointer's hotspot is 4 pixels in, as in Set_Spell_Target_Cursor */
            *square_x = Screen_To_Combat_Square_X(x + 4, y + 4);
            *square_y = Screen_To_Combat_Square_Y(x + 4, y + 4);
            if (spell_target_mode == SPELL_AIM_CITY_WALL && Square_Has_Standing_City_Wall(*square_x, *square_y) != 0) {
                /* LATENT BUG: Disrupt aimed at a standing wall section would be cancelled if unit
                   held a leftover 999. unit is not set here, on a first click a leftover stack value,
                   and Cast_Combat_Spell takes 999 for a cancel; any other value is harmless, Disrupt
                   acting only on the square, and Disrupt is always picked in the spell book, whose
                   run just before (Run_Combat_Spell_Book) overwrites a 999 a cancelled aim left */
                done = 1;
            } else {
                if (spell_target_mode == SPELL_AIM_ANY_UNIT) {
                    for (i = 0; i < num_vortexes; i++) {
                        if (vortexes[i].x == *square_x && vortexes[i].y == *square_y)
                            done = 1;
                    }
                }
                /* BUG: Dispel Magic aimed at a vortex with no unit on its square also has the
                   stats of a battle unit that is not there recalculated, overwriting other memory.
                   unit is the square's combat_grid value, GRID_OUT_OF_REACH (a vortex's square is
                   never reachable), not NOT_A_UNIT, and Apply_Combat_Spell recalculates
                   battle_units[unit] after the dispel: battle_units[-2], whose offset wraps within
                   the table's segment to 220 bytes short of 64K past its start, not before it */
                /* BUG: while the attacking human's active unit has Wall Crusher, a spell for an enemy
                   unit may be cast on a square of standing City Walls with no unit on it: its mana is
                   spent on nothing, and stray memory is changed. Fill_Combat_Grid puts NOT_A_UNIT in
                   combat_grid on those squares, which passes unit >= 0, so battle unit NOT_A_UNIT is
                   tested here and struck by the spell, far past the 36 there are; the pointer
                   (Set_Spell_Target_Cursor) goes by it too. */
                unit = combat_grid[*square_y][*square_x];
                if (unit >= 0) {
                    enchantments = unit_list[battle_units[unit].unit_idx].enchantments
                        | battle_units[unit].item_enchantments | battle_units[unit].combat_enchantments;
                    if (battle_units[unit].owner != PLAYER_HUMAN) {
                        if (spell_target_mode == SPELL_AIM_ENEMY || spell_target_mode == SPELL_AIM_SQUARE
                            || spell_target_mode == SPELL_AIM_ANY_UNIT)
                            done = 1;
                        if (spell_target_mode == SPELL_AIM_NORMAL_ENEMY && battle_units[unit].race < RACE_ARCANE)
                            done = 1;
                        /* Creature Binding on a normal unit */
                        if (spell == SPELL_CREATURE_BINDING && battle_units[unit].race < RACE_ARCANE) {
                            done = 0;
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                TEXT_NORMAL_UNITS_NOT_AFFECTED, 1, MESSAGE_RECORD_SIZE);
                            Far_String_Copy(spell_name, 0, spell_data[spell].name);
                            strcat(message_buffer, spell_name);
                            Show_Alt_Warning(message_buffer);
                        }
                        if (spell == SPELL_BANISH && battle_units[unit].race < RACE_ARCANE) {
                            done = 0;
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                TEXT_NORMAL_UNITS_NOT_AFFECTED, 1, MESSAGE_RECORD_SIZE);
                            Far_String_Copy(spell_name, 0, spell_data[spell].name);
                            strcat(message_buffer, spell_name);
                            Show_Alt_Warning(message_buffer);
                        }
                        /* Star Fires only on a Chaos or Death creature, Web not on a Non Corporeal
                           unit, Warp Wood only on a unit with a missile attack */
                        /* BUG: the human player can aim Dispel Evil at an enemy unit of any realm,
                           whose figures it destroys as a Chaos or Death creature's; the computer
                           (CMBTARG.C) aims it only at Chaos and Death creatures. Dispel Evil (134)
                           is not tested with Star Fires here. Fixed in CP 1.60 (IW061). */
                        if (spell == SPELL_STAR_FIRES && battle_units[unit].race != RACE_CHAOS
                            && battle_units[unit].race != RACE_DEATH) {
                            done = 0;
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                TEXT_STAR_FIRES_TARGETS, 1, MESSAGE_RECORD_SIZE);
                            Show_Alt_Warning(message_buffer);
                        }
                        if (spell == SPELL_WEB && (battle_units[unit].abilities & ABILITY_NON_CORPOREAL)) {
                            done = 0;
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                TEXT_WEB_NOT_NON_CORPOREAL, 1, MESSAGE_RECORD_SIZE);
                            Show_Alt_Warning(message_buffer);
                        }
                        if (spell == SPELL_WARP_WOOD
                            && battle_units[unit].ranged_attack_type / 10 != RANGED_KIND_MISSILES) {
                            done = 0;
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_WARP_WOOD_TARGETS,
                                1, MESSAGE_RECORD_SIZE);
                            Show_Alt_Warning(message_buffer);
                        }
                        /* a curse the unit already has, or one of a realm it is immune to */
                        /* BUG: the human player can aim Life Drain at a Death Immune unit, which it
                           then drains as any other; the computer (CMBTARG.C) never aims it at one.
                           Life Drain is of SPELL_TYPE_VARIABLE_DAMAGE, not a curse, so it skips the Death Immunity
                           test below. Fixed in CP 1.60 (IW062). */
                        if (spell_data[spell].type == SPELL_TYPE_CURSE
                            || spell_data[spell].type == SPELL_TYPE_NORMAL_UNIT_CURSE
                            || spell_data[spell].type == SPELL_TYPE_UNRESISTED_CURSE) {
                            if (spell == SPELL_WEB) {
                                if (battle_units[unit].web_hit_points > 0) {
                                    done = 0;
                                    Far_String_Copy(spell_name, 0, spell_data[spell].name);
                                    strcpy(message_buffer, "That unit already has ");
                                    strcat(message_buffer, spell_name);
                                    strcat(message_buffer, " cast on it");
                                    Show_Alt_Warning(message_buffer);
                                }
                            } else if (battle_units[unit].combat_spells & spell_data[spell].effect.l) {
                                done = 0;
                                Far_String_Copy(spell_name, 0, spell_data[spell].name);
                                strcpy(message_buffer, "That unit already has ");
                                strcat(message_buffer, spell_name);
                                strcat(message_buffer, " cast on it");
                                Show_Alt_Warning(message_buffer);
                            } else {
                                if (spell_data[spell].realm == REALM_SORCERY
                                    && (battle_units[unit].immunities & ABILITY_ILLUSIONS_IMMUNITY)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                        TEXT_IMMUNE_TO_SORCERY, 1, MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell_data[spell].realm == REALM_DEATH
                                    && (battle_units[unit].immunities & ABILITY_DEATH_IMMUNITY)) {
                                    done = 0;
                                    Show_Alt_Warning("That unit is immune to Death spells");
                                }
                            }
                        }
                    } else {
                        if (spell_target_mode == SPELL_AIM_OWN || spell_target_mode == SPELL_AIM_SQUARE
                            || spell_target_mode == SPELL_AIM_ANY_UNIT)
                            done = 1;
                        if (spell_target_mode == SPELL_AIM_NORMAL_OWN && battle_units[unit].race < RACE_ARCANE)
                            done = 1;
                        if (spell_target_mode == SPELL_AIM_HERO && unit_list[battle_units[unit].unit_idx].hero_idx > -1)
                            done = 1;
                        /* Healing not on a Death creature or an undead unit */
                        if (spell == SPELL_HEALING && (battle_units[unit].race == RACE_DEATH
                            || (unit_list[battle_units[unit].unit_idx].mutations & MUTATION_UNDEAD))) {
                            done = 0;
                            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_DEATH_NOT_HEALED,
                                1, MESSAGE_RECORD_SIZE);
                            Show_Alt_Warning(message_buffer);
                        }
                        /* an enchantment the unit already has, as a spell, item or ability */
                        if (spell_data[spell].type == SPELL_TYPE_UNIT_ENCHANTMENT
                            || spell_data[spell].type == SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT) {
                            if (spell == SPELL_HASTE) {
                                if (battle_units[unit].combat_spells & COMBAT_SPELL_HASTE) {
                                    done = 0;
                                    Far_String_Copy(spell_name, 0, spell_data[spell].name);
                                    strcpy(message_buffer, "That unit already has ");
                                    strcat(message_buffer, spell_name);
                                    strcat(message_buffer, " cast on it");
                                    Show_Alt_Warning(message_buffer);
                                }
                            } else if (enchantments & spell_data[spell].effect.l) {
                                done = 0;
                                Far_String_Copy(spell_name, 0, spell_data[spell].name);
                                strcpy(message_buffer, "That unit already has ");
                                strcat(message_buffer, spell_name);
                                strcat(message_buffer, " cast on it");
                                Show_Alt_Warning(message_buffer);
                            } else {
                                /* or one the unit has as an ability: Immolation, Cloak of Fear,
                                   True Sight, Magic Immunity, Planar Travel, Invisibility,
                                   Wraith Form, Wind Walking, Regeneration */
                                if (spell == SPELL_IMMOLATION
                                    && (battle_units[unit].spell_abilities & ABILITY_IMMOLATION)) {
                                    done = 0;
                                    /* BUG: this and each warning below shows an empty box, not "That
                                       unit already has that special ability.". They load record 90
                                       of MESSAGE.LBX, which is empty; the message is record 87.
                                       Fixed in CP 1.60 (W621FIX). */
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_CLOAK_OF_FEAR
                                    && (battle_units[unit].spell_abilities & ABILITY_CAUSE_FEAR_SPELL)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_TRUE_SIGHT
                                    && (battle_units[unit].immunities & ABILITY_ILLUSIONS_IMMUNITY)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_MAGIC_IMMUNITY
                                    && (battle_units[unit].immunities & ABILITY_MAGIC_IMMUNITY)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_PLANAR_TRAVEL
                                    && (battle_units[unit].abilities & ABILITY_PLANE_SHIFT)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_INVISIBILITY
                                    && (battle_units[unit].abilities & ABILITY_INVISIBILITY)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_WRAITH_FORM
                                    && (battle_units[unit].abilities & ABILITY_NON_CORPOREAL)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_WIND_WALKING
                                    && (battle_units[unit].abilities & ABILITY_WIND_WALKING)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                                if (spell == SPELL_REGENERATION
                                    && (battle_units[unit].abilities & ABILITY_REGENERATION)) {
                                    done = 0;
                                    Load_LBX_Records_To_Buffer("message.lbx", 0, message_buffer, TEXT_EMPTY, 1,
                                        MESSAGE_RECORD_SIZE);
                                    Show_Alt_Warning(message_buffer);
                                }
                            }
                        }
                    }
                } else {
                    if (spell_target_mode == SPELL_AIM_EMPTY_SQUARE || spell_target_mode == SPELL_AIM_SQUARE) {
                        done = 1;
                        unit = NOT_A_UNIT;
                    }
                    /* BUG: the human player can put a summoned creature on a square off the
                       battlefield's diamond, on the central structure's square (6, 11) or on a
                       corner of the City Walls. Only the square's half is tested, here and below.
                       Fixed in CP 1.60 (W558FIX). */
                    /* a summoning: on the caster's own half, and not on an invisible unit's square */
                    if (spell_target_mode == SPELL_AIM_LEFT_HALF && *square_x < COMBAT_RIGHT_HALF_X) {
                        done = 1;
                        unit = NOT_A_UNIT;
                        for (j = 0; j < num_battle_units && done == 1; j++) {
                            if (battle_units[j].status == BATTLE_ACTIVE && battle_units[j].x == *square_x
                                && battle_units[j].y == *square_y) {
                                done = 0;
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_INVISIBLE_UNIT_THERE, 1, MESSAGE_RECORD_SIZE);
                                Show_Alt_Warning(message_buffer);
                            }
                        }
                    }
                    if (spell_target_mode == SPELL_AIM_RIGHT_HALF && *square_x >= COMBAT_RIGHT_HALF_X) {
                        done = 1;
                        unit = NOT_A_UNIT;
                        for (j = 0; j < num_battle_units && done == 1; j++) {
                            if (battle_units[j].status == BATTLE_ACTIVE && battle_units[j].x == *square_x
                                && battle_units[j].y == *square_y) {
                                done = 0;
                                Load_LBX_Records_To_Buffer("message", 0, message_buffer,
                                    TEXT_INVISIBLE_UNIT_THERE, 1, MESSAGE_RECORD_SIZE);
                                Show_Alt_Warning(message_buffer);
                            }
                        }
                    }
                }
            }
        }
        if (done == 0) {
            strcpy(message_buffer, "Select a target for a ");
            Far_String_Copy(spell_name, 0, spell_data[spell].name);
            strcat(message_buffer, spell_name);
            strcat(message_buffer, " spell.");
            Draw_Combat_Spell_Target_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
    }
    Clear_Controls();
    Set_Redraw_Routine(Draw_Combat_Screen, 2);
    return unit;
}

/* Animates battle unit attacker's ranged attack on target, or on the city wall on square (x, y)
   when target is NOT_A_UNIT: turns the shooter, plays its missiles' flight and sound, and shows the
   target's hit with target_damage, the damage it takes. */
void far Animate_Ranged_Attack(int attacker, int target, int target_damage, int x, int y)
{
    int sound;
    int i;
    int j;
    int picture;
    int distance;
    int step;  /* the missiles' advance per frame, in percent of the way */

    if (target != NOT_A_UNIT) {
        distance = Battle_Unit_Distance(attacker, target);
        battle_units[attacker].facing_x = battle_units[target].x;
        battle_units[attacker].facing_y = battle_units[target].y;
    } else {
        battle_units[attacker].facing_x = x;
        battle_units[attacker].facing_y = y;
        step = abs(battle_units[attacker].x - x);  /* step holds the column distance for now */
        distance = abs(battle_units[attacker].y - y);
        if (step > distance)
            distance = step;
    }
    /* 3 frames close by or without Movement Animations, else 4 */
    if (distance < 3 || settings.movement_animations == 0)
        step = 49;
    else
        step = 33;
    if (settings.sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        Mark_Space(world_data_space);
    }
    /* the missile picture and SOUNDFX sound of each ranged attack type */
    switch (battle_units[attacker].ranged_attack_type) {
    case RANGED_ROCK:
        picture = MISSILE_ROCK;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_ROCK, world_data_space);
        break;
    case RANGED_CANNON:
        picture = MISSILE_CANNON;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_CANNON, world_data_space);
        break;
    case RANGED_BOW:
        picture = MISSILE_BOW;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_BOW, world_data_space);
        break;
    case RANGED_SLING:
        picture = MISSILE_SLING;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SLING, world_data_space);
        break;
    case RANGED_LIGHTNING:
        picture = MISSILE_LIGHTNING;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_LIGHTNING, world_data_space);
        break;
    case RANGED_FIREBALL:
        picture = MISSILE_FIREBALL;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_FIREBALL, world_data_space);
        break;
    case RANGED_ILLUSION:
        picture = MISSILE_ILLUSION;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_ILLUSION, world_data_space);
        break;
    case RANGED_DEATH_BOLT:
        picture = MISSILE_DEATH_BOLT;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_DEATH_BOLT, world_data_space);
        break;
    case RANGED_ICE_BOLT:
        picture = MISSILE_ICE_BOLT;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_ICE_BOLT, world_data_space);
        break;
    case RANGED_HOLY:
        picture = MISSILE_HOLY;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_HOLY, world_data_space);
        break;
    case RANGED_DARK_ELF:
        picture = MISSILE_DARK_ELF;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_DARK_ELF, world_data_space);
        break;
    case RANGED_SPRITE:
    case RANGED_NATURE:
        picture = MISSILE_SPRITE;
        if (settings.sound_effects == 1)
            sound = Append_LBX_Entry_To_Space("soundfx", SOUND_SPRITE, world_data_space);
        break;
    }
    if (settings.sound_effects == 0)
        sound = -1;
    if (target != NOT_A_UNIT)
        Start_Ranged_Attack_Missiles(battle_units[attacker].figures, battle_units[target].figures,
            battle_units[attacker].x, battle_units[attacker].y, battle_units[target].x, battle_units[target].y,
            picture);
    else
        Start_Ranged_Attack_Missiles(battle_units[attacker].figures, 1, battle_units[attacker].x,
            battle_units[attacker].y, x, y, picture);
    missile_frame = 0;
    unused_missile_frame = 0;
    if (sound != -1)
        Play_Music_Or_Sound(sound);
    for (i = 0; i < 100; i += step) {
        if (i + step > 99) {  /* the last frame: the missiles arrive */
            missile_frame = 4;
            unused_missile_frame = 4;
            if (target != NOT_A_UNIT)
                Start_Battle_Unit_Hit_Animation(target, target_damage);
        } else {
            missile_frame = (missile_frame + 1) % 3;
            unused_missile_frame = (unused_missile_frame + 1) % 3;
        }
        Draw_Combat_Screen();
        Show_Back_Page();
        for (j = 0; j < num_combat_missiles; j++) {
            combat_missiles[j].progress += step;
            if (combat_missiles[j].progress > 100)
                combat_missiles[j].progress = 100;
        }
    }
    num_combat_missiles = 0;
    if (target != NOT_A_UNIT)
        Clear_Figures_Hit(target);
    if (settings.sound_effects == 1)
        Undo_Space_To_Mark(world_data_space);
}

/* Animates battle unit attacker's melee attack on target, or on the city wall on square (x, y)
   when target is NOT_A_UNIT: the two face and strike each other, with the attack sound, showing
   attacker_damage and target_damage, the damage each takes. */
void far Animate_Melee_Attack(int attacker, int target, int attacker_damage, int target_damage, int x, int y)
{
    int i;
    int num_frames;  /* 5 with Movement Animations, else 1 */
    int sound;

    if (settings.movement_animations == 1)
        num_frames = 5;
    else
        num_frames = 1;
    Start_Battle_Unit_Hit_Animation(attacker, attacker_damage);
    if (target != NOT_A_UNIT) {
        Start_Battle_Unit_Hit_Animation(target, target_damage);
        battle_units[target].melee_animation = MELEE_ANIMATION_DEFENDER;
        battle_units[target].facing_x = battle_units[attacker].x;
        battle_units[target].facing_y = battle_units[attacker].y;
        battle_units[attacker].facing_x = battle_units[target].x;
        battle_units[attacker].facing_y = battle_units[target].y;
    } else {
        battle_units[attacker].facing_x = x;
        battle_units[attacker].facing_y = y;
    }
    battle_units[attacker].melee_animation = MELEE_ANIMATION_ATTACKER;
    if (settings.sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        Mark_Space(world_data_space);
        sound = Load_Battle_Unit_Attack_Sound(attacker);
        Play_Music_Or_Sound(sound);
    }
    for (i = 0; i < num_frames; i++) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Clear_Figures_Hit(attacker);
    if (target != NOT_A_UNIT) {
        Clear_Figures_Hit(target);
        battle_units[target].melee_animation = MELEE_ANIMATION_NONE;
    }
    battle_units[attacker].melee_animation = MELEE_ANIMATION_NONE;
    if (settings.sound_effects == 1)
        Undo_Space_To_Mark(world_data_space);
}

/* Rolls a damage spell's hits on battle unit unit, as Fire Bolt, Fireball or Warp Lightning deal
   them, into new_damage[DAMAGE_NORMAL] (the other kinds 0); strength, when above 0, replaces the spell's own.
   Magic Immunity, or Righteousness against Chaos or Death, leaves it 0 and returns 0. */
int far Roll_Spell_Damage(int spell, int unit, int *new_damage, int strength)
{
    int i;
    int front_damage;
    int attack_flags;
    int immunities;
    int defense;
    int attack_strength;
    int num_hits;
    int to_block;
    int figures_killed;
    int total_damage;
    long enchantments;
    int damage;

    figures_killed = 0;
    damage = 0;
    enchantments = unit_list[battle_units[unit].unit_idx].enchantments
        | battle_units[unit].combat_enchantments | battle_units[unit].item_enchantments;
    total_damage = 0;
    for (i = 0; i < NUM_DAMAGE_KINDS; i++)
        new_damage[i] = 0;
    /* against Chaos or Death */
    if (((enchantments & ENCHANTMENT_RIGHTEOUSNESS)
        && (spell_data[spell].realm == REALM_CHAOS || spell_data[spell].realm == REALM_DEATH))
        || (battle_units[unit].immunities & ABILITY_MAGIC_IMMUNITY))
        return 0;
    front_damage = battle_units[unit].front_figure_damage;
    attack_flags = spell_data[spell].effect.s.attack_flags;
    to_block = battle_units[unit].to_block;
    if (attack_flags & ABILITY_ELDRITCH_WEAPON)
        to_block--;
    immunities = spell_data[spell].effect.s.immunity_flags;
    attack_strength = strength > 0 ? strength : spell_data[spell].effect.s.strength;
    defense = Battle_Unit_Defense(unit, RANGED_NATURE, immunities, attack_flags, spell_data[spell].realm);
    if (attack_flags & ATTACK_EACH_FIGURE) {
        num_hits = battle_units[unit].figures;
        attack_flags = attack_flags | ATTACK_NO_CARRY_OVER;
    } else if (attack_flags & ATTACK_WEAKENING_HITS) {
        num_hits = attack_strength;
    } else {
        num_hits = 1;
    }
    if (battle_units[unit].combat_spells & COMBAT_SPELL_BLACK_SLEEP)  /* every point hits, unblocked */
        attack_flags = attack_flags | ABILITY_AUTOMATIC_DAMAGE;
    for (i = 0; i < num_hits; i++) {
        if (attack_flags & ABILITY_AUTOMATIC_DAMAGE) {
            damage = attack_strength;
        } else {
            damage += Roll_Attack_Hits(attack_strength, 0);
            damage -= Roll_Defense_Blocks(defense, to_block);
            if (enchantments & ENCHANTMENT_INVULNERABILITY)
                damage -= 2;
            if (damage < 0)
                damage = 0;
        }
        /* the first hit lands on the wounded front figure: its damage so far counts toward
           killing it, and comes off the total at the end */
        if (i == 0 && front_damage >= 0) {
            damage += front_damage;
            front_damage = 0;
        }
        if (front_damage < 0) {  /* never so: front figure damage is never below 0 */
            front_damage += damage;
            if (front_damage > 0) {
                damage = front_damage;
                front_damage = 0;
            } else {
                damage = 0;
            }
        }
        if (attack_flags & ATTACK_NO_CARRY_OVER) {
            if (battle_units[unit].hit_points < damage) {
                figures_killed++;
                damage = 0;
            }
        } else {
            /* what kills a figure carries on to the next, which blocks afresh */
            while (battle_units[unit].hit_points < damage) {
                figures_killed++;
                damage -= battle_units[unit].hit_points;
                if (!(attack_flags & ABILITY_AUTOMATIC_DAMAGE)) {
                    damage -= Roll_Defense_Blocks(defense, to_block);
                    if (enchantments & ENCHANTMENT_INVULNERABILITY)
                        damage -= 2;
                }
            }
            if (damage < 0)
                damage = 0;
        }
        total_damage += damage + battle_units[unit].hit_points * figures_killed;
        damage = 0;
        figures_killed = 0;
        if (attack_flags & ATTACK_WEAKENING_HITS)
            attack_strength--;
    }
    total_damage = total_damage - battle_units[unit].front_figure_damage;
    if (total_damage < 0)
        total_damage = 0;
    new_damage[DAMAGE_NORMAL] = total_damage;
    /* LATENT BUG: a caller that used the result of rolled damage would get a leftover value. The
       routine falls off the end with no return value, though it returns 0 above; every caller
       ignores the result */
}

/* Deals damage to a battle unit in play: new_damage[3] by kind (DAMAGE_ constants) is added to its tallies
   and kills whole figures. When the last falls it decides combat_winner and, by the largest tally, how the
   unit died: BATTLE_DEAD, BATTLE_UNDEAD or BATTLE_GONE. */
void far Apply_Battle_Unit_Damage(int unit, int *new_damage)
{
    int total_damage;
    int figures_lost;
    int i;

    total_damage = 0;
    for (i = 0; i < NUM_DAMAGE_KINDS; i++)
        total_damage += new_damage[i];
    if (total_damage <= 0)
        return;
    if (battle_units[unit].status != BATTLE_ACTIVE)
        return;
    for (i = 0; i < NUM_DAMAGE_KINDS; i++) {
        if (battle_units[unit].damage[i] + new_damage[i] > 200)
            battle_units[unit].damage[i] = 200;
        else
            battle_units[unit].damage[i] += new_damage[i];
    }
    total_damage += battle_units[unit].front_figure_damage;
    if (total_damage > 0) {
        figures_lost = total_damage / battle_units[unit].hit_points;
        if (battle_units[unit].figures < figures_lost)
            figures_lost = battle_units[unit].figures;
        battle_units[unit].figures -= figures_lost;
        battle_units[unit].front_figure_damage = total_damage % battle_units[unit].hit_points;
    }
    if (battle_units[unit].figures > 0)
        return;
    battle_units[unit].figures = 0;
    /* BUG: when a computer player has killed its enemy's last unit, its other units go on with
       their turn. combat_winner is decided while the dying unit's status is still 0, so
       Get_Combat_Winner counts it in play and returns -1. Fixed in CP 1.60 (W561FIX). */
    combat_winner = Get_Combat_Winner();
    if (Battle_Unit_Is_Combat_Summon(unit) != 0)
        unit_list[battle_units[unit].unit_idx].plane = PLANE_COMBAT_SUMMON;  /* gone with the combat */
    if (battle_units[unit].damage[DAMAGE_IRREVERSIBLE] >= battle_units[unit].damage[DAMAGE_RAISES_UNDEAD]
        && battle_units[unit].damage[DAMAGE_IRREVERSIBLE] >= battle_units[unit].damage[DAMAGE_NORMAL]) {
        battle_units[unit].status = BATTLE_GONE;
    } else if (battle_units[unit].damage[DAMAGE_RAISES_UNDEAD] > battle_units[unit].damage[DAMAGE_IRREVERSIBLE]
               && battle_units[unit].damage[DAMAGE_RAISES_UNDEAD] >= battle_units[unit].damage[DAMAGE_NORMAL]) {
        if (unit_list[battle_units[unit].unit_idx].plane == PLANE_COMBAT_SUMMON)
            battle_units[unit].status = BATTLE_GONE;
        else
            battle_units[unit].status = BATTLE_UNDEAD;
    } else if (battle_units[unit].damage[DAMAGE_NORMAL] > battle_units[unit].damage[DAMAGE_IRREVERSIBLE]
               && battle_units[unit].damage[DAMAGE_NORMAL] > battle_units[unit].damage[DAMAGE_RAISES_UNDEAD]) {
        battle_units[unit].status = BATTLE_DEAD;
    }
    Set_Sees_Invisible();
}

/* Whether an attacker can see its target to shoot at it, as a HIDDEN_ constant: an invisible target is hidden
   unless the attacker has True Sight or Illusions Immunity, one behind a Wall of Darkness from an
   attacker outside it without True Sight. */
int far Target_Hidden_From_Attacker(int attacker, int target)
{
    unsigned long attacker_enchantments;
    unsigned long target_enchantments;
    int hidden;

    target_enchantments = battle_units[target].combat_enchantments | battle_units[target].item_enchantments
        | unit_list[battle_units[target].unit_idx].enchantments;
    attacker_enchantments = battle_units[attacker].combat_enchantments
        | battle_units[attacker].item_enchantments
        | unit_list[battle_units[attacker].unit_idx].enchantments;
    hidden = HIDDEN_NOT;
    if ((attacker_enchantments & ENCHANTMENT_TRUE_SIGHT)
        || (battle_units[attacker].immunities & ABILITY_ILLUSIONS_IMMUNITY))
        hidden = HIDDEN_NOT;
    else if ((target_enchantments & ENCHANTMENT_INVISIBILITY)
        || (battle_units[target].abilities & ABILITY_INVISIBILITY))
        hidden = HIDDEN_INVISIBLE;
    /* BUG: a unit with Illusions Immunity cannot shoot from outside a Wall of Darkness at units
       within it, though it sees invisible units and AI_Pick_Battle_Unit_Target lets the computer's
       such units aim through the wall. Only the True Sight enchantment is tested here, not the
       immunities bit ABILITY_ILLUSIONS_IMMUNITY as above, which True Sight sets too.
       Fixed in CP 1.60 (W470FIX). */
    if (combat_map->wall_of_darkness == 1 && !(attacker_enchantments & ENCHANTMENT_TRUE_SIGHT)
        && Battle_Unit_Within_City_Walls(target) == 1
        && Battle_Unit_Within_City_Walls(attacker) == 0)
        hidden = HIDDEN_WALL_OF_DARKNESS;
    return hidden;
}

/* Sets out a side's battle units at the start of a combat, facing the enemy: those without a
   ranged attack first, in the columns nearest the enemy, then those with one behind them. */
void far Deploy_Battle_Units(int side)
{
    int num_front;
    int num_back;
    int j;
    int best_melee;
    int best_idx;
    int num_to_move;
    int front_units[MAX_STACK_UNITS];
    int back_units[MAX_STACK_UNITS];
    int square_x[12];  /* the start squares, filled in this order */
    int square_y[12];
    int i;
    int square;

    Keep_Units_Aboard_Ships(side);
    if (side == combat_defender) {
        square_x[0] = 8;
        square_x[1] = 8;
        square_x[2] = 8;
        square_x[3] = 8;
        square_x[4] = 7;
        square_x[5] = 7;
        square_x[6] = 7;
        square_x[7] = 7;
        square_x[8] = 6;
        square_x[9] = 6;
        square_x[10] = 6;
        square_x[11] = 6;
    } else {
        square_x[0] = 14;
        square_x[1] = 14;
        square_x[2] = 14;
        square_x[3] = 14;
        square_x[4] = 15;
        square_x[5] = 15;
        square_x[6] = 15;
        square_x[7] = 15;
        square_x[8] = 16;
        square_x[9] = 16;
        square_x[10] = 16;
        square_x[11] = 16;
    }
    square_y[0] = 12;
    square_y[1] = 11;
    square_y[2] = 13;
    square_y[3] = 10;
    square_y[4] = 12;
    square_y[5] = 11;
    square_y[6] = 13;
    square_y[7] = 10;
    square_y[8] = 12;
    square_y[9] = 11;
    square_y[10] = 13;
    square_y[11] = 10;
    num_front = 0;
    num_back = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == side) {
            if (Battle_Unit_Has_Ranged_Attack(i) != 0)
                back_units[num_back++] = i;
            else
                front_units[num_front++] = i;
        }
    }
    /* with more than 5 ranged units, the strongest in melee go to the front, up to 4 there */
    if (num_back > 5) {
        num_to_move = num_back - 4;
        for (i = 0; i < num_to_move && num_front < 4; i++) {
            best_melee = -1;
            best_idx = -1;
            for (j = 0; j < num_back; j++) {
                /* BUG: the ranged units put in front are picked by the melee of the first battle
                   units of the table, of either side, not by their own. The loop reads battle
                   unit j, not back_units[j]. Fixed in CP 1.60 (W454FEAT). */
                if (battle_units[j].melee > best_melee) {
                    best_melee = battle_units[j].melee;
                    best_idx = j;
                }
            }
            if (num_front < 4) {  /* checked again in the original */
                front_units[num_front] = back_units[best_idx];
                num_front++;
                Near_Delete_Record(best_idx, back_units, sizeof(int), num_back);
                num_back--;
            }
        }
    }
    /* the defender leaves (8,13) and (8,10) free where City Walls stand, and (6,11) unless the
       combat is in a city without a fortress */
    square = 0;
    for (i = 0; i < num_front; i++) {
        if (combat_defender == side) {
            while (combat_map->city_walls == 1 && (square == 2 || square == 3))
                square++;
            if (combat_map->structure != STRUCTURE_CITY && square == 9)
                square++;
        }
        battle_units[front_units[i]].x = square_x[square];
        battle_units[front_units[i]].y = square_y[square];
        square++;
    }
    for (i = 0; i < num_back; i++) {
        if (combat_defender == side) {
            while (combat_map->city_walls == 1 && (square == 2 || square == 3))
                square++;
            if (combat_map->structure != STRUCTURE_CITY && square == 9)
                square++;
        }
        battle_units[back_units[i]].x = square_x[square];
        battle_units[back_units[i]].y = square_y[square];
        square++;
    }
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == side) {
            battle_units[i].facing_x = combat_attacker == side ? battle_units[i].x - 1 : battle_units[i].x + 1;
            battle_units[i].facing_y = battle_units[i].y;
        }
    }
}

/* A battle unit uses its Summon Demons ability: one use fewer left, and a Demon for its owner
   appears on a random empty square of a 3x3 block on its side's half, next to the middle. */
void far Use_Summon_Demons(int unit)
{
    int uses_left;  /* the immunities bits ABILITY_SUMMON_DEMONS: ABILITY_SUMMON_DEMONS_USE per use left, up to 3 */
    int y;
    int x;

    uses_left = battle_units[unit].immunities & ABILITY_SUMMON_DEMONS;
    if (uses_left == ABILITY_SUMMON_DEMONS_USE) {
        battle_units[unit].immunities = battle_units[unit].immunities ^ ABILITY_SUMMON_DEMONS_USE;
    } else if (uses_left == 2 * ABILITY_SUMMON_DEMONS_USE) {
        battle_units[unit].immunities = battle_units[unit].immunities ^ 2 * ABILITY_SUMMON_DEMONS_USE;
        battle_units[unit].immunities = battle_units[unit].immunities | ABILITY_SUMMON_DEMONS_USE;
    } else {  /* 3 uses left */
        battle_units[unit].immunities = battle_units[unit].immunities ^ ABILITY_SUMMON_DEMONS_USE;
    }
    /* BUG: the human player's Demon Lord summons a Demon even when its side already has nine units
       in play, the most the summoning spells allow. Neither this nor Cast_Combat_Spell, which calls
       it for the human player's unit, counts them; the computer's (AI_Pick_Battle_Unit_Target)
       does. Fixed in CP 1.60 (W129FIX). */
    Add_Unit(UNIT_DEMON, battle_units[unit].owner, 0, 0, PLANE_COMBAT_SUMMON, HOME_CITY_NO_LIMIT);
    /* columns 11..13 for the attacker, 8..10 for the defender; rows 9..11; tried until one is empty */
    /* BUG: the Demon can appear on the square of a unit hidden by Invisibility, and with all nine
       squares of the block taken the game hangs. combat_grid leaves out invisible units, and the
       loop has no limit on its tries */
    do {
        if (battle_units[unit].owner == combat_attacker)
            x = 14 - Roll_Die(3);
        else
            x = Roll_Die(3) + 7;
        y = Roll_Die(3) + 8;
    } while (combat_grid[y][x] >= 0);
    Add_Summoned_Battle_Unit(battle_units[unit].owner, unit_count - 1, x, y);
    Animate_Unit_Appearing(num_battle_units - 1, x, y, SPELL_NONE, unit);
}

/* Returns 1 if an attacker may melee a target next to it, 0 if the City Walls stand between
   them: the target inside on a standing wall section other than the gate (8,12), the attacker
   outside and not flying, teleporting, merging or non corporeal.
   Changed in CP 1.60 (W476FIX): a Wall Crusher may melee a unit on a standing wall from outside, as
   a non-corporeal unit may. */
int far City_Walls_Allow_Melee(int attacker, int target)
{
    if (combat_map->city_walls == 1 && (battle_units[attacker].movement_flags & ABILITY_FLYING) == 0
        && (battle_units[attacker].movement_flags & ABILITY_TELEPORTING) == 0
        && (battle_units[attacker].movement_flags & ABILITY_MERGING) == 0
        && (battle_units[attacker].abilities & ABILITY_NON_CORPOREAL) == 0
        && Battle_Unit_Within_City_Walls(target) == 1 && Battle_Unit_Within_City_Walls(attacker) == 0
        && !(battle_units[target].x == CITY_GATE_X && battle_units[target].y == CITY_GATE_Y)
        && Square_Has_Standing_City_Wall(battle_units[target].x, battle_units[target].y) == 1)
        return 0;
    else
        return 1;
}

/* Mana Leak at the start of a combat turn: each unit in play on the side it was cast against
   loses 5 mana and one shot of a magical ranged attack (losing that attack with no shots and
   under 3 mana left), and that side's wizard loses 5 mana. */
void far Apply_Mana_Leak(void)
{
    int leaking_side;
    int i;

    leaking_side = PLAYER_NONE;
    if (combat_wide_enchantments[COMBAT_WIDE_MANA_LEAK] > 0) {  /* the attacker's Mana Leak */
        leaking_side = combat_defender;
        if (combat_wide_enchantments[COMBAT_WIDE_MANA_LEAK + 1] > 0)
            leaking_side = LEAKING_BOTH_SIDES;
    } else if (combat_wide_enchantments[COMBAT_WIDE_MANA_LEAK + 1] > 0) {  /* the defender's */
        leaking_side = combat_attacker;
    }
    if (leaking_side < 0)
        return;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE && (battle_units[i].owner == leaking_side
            || leaking_side == LEAKING_BOTH_SIDES)) {
            if (battle_units[i].mana >= 5)
                battle_units[i].mana -= 5;
            else
                battle_units[i].mana = 0;
            if (battle_units[i].ranged_attack_type / 10 == RANGED_KIND_MAGIC) {  /* a magical ranged attack */
                if (battle_units[i].ammo > 0)
                    battle_units[i].ammo -= 1;
                if (battle_units[i].ammo == 0 && battle_units[i].mana < 3) {
                    battle_units[i].ranged_attack_type = RANGED_NONE;
                    battle_units[i].range = 0;
                }
            }
        }
    }
    if (leaking_side < num_players) {
        wizard_records[leaking_side].mana -= 5;
        if (wizard_records[leaking_side].mana < 0)
            wizard_records[leaking_side].mana = 0;
    } else if (leaking_side != PLAYER_NEUTRAL) {  /* both sides; only the clamp, not the loss, reaches a neutral side */
        if (combat_attacker < num_players)
            wizard_records[combat_attacker].mana -= 5;
        if (wizard_records[combat_attacker].mana < 0)
            wizard_records[combat_attacker].mana = 0;
        if (combat_defender < num_players)
            wizard_records[combat_defender].mana -= 5;
        if (wizard_records[combat_defender].mana < 0)
            wizard_records[combat_defender].mana = 0;
    }
}

/* Draws message_buffer, wrapped to 150 pixels, in a box at the top of the combat screen, as
   auto combat shows a spell's fizzling (Draw_Spell_Cast_Message draws its one-line message alike). */
void far Draw_Combat_Message(void)
{
    int x1;
    int y1;
    int x2;
    int y2;
    char colors[2];
    int width;
    int height;

    colors[0] = 0xB6;
    colors[1] = 0xB1;
    Set_Font_Colors(0, colors);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Background_Color(0xB6);
    Set_Text_Shadow_Color(2);
    width = Get_Wrapped_Text_Width(150, message_buffer, ALIGN_CENTER);
    height = Get_Wrapped_Text_Height(150, message_buffer, 2);
    x1 = 160 - width / 2 - 5;
    x2 = width / 2 + 168;
    y1 = 5;
    y2 = height + 8;
    Draw_Rectangle_Effect(x1, y1, x2, y2, RECTANGLE_REMAP, 8);
    VGA_Draw_Line(x1, y1, x1, y2, 0xE6);
    VGA_Draw_Line(x1, y1, x2 - 1, y1, 0xE6);
    VGA_Draw_Line(x2, y1, x2, y2, 0xED);
    VGA_Draw_Line(x1 + 1, y2, x2, y2, 0xED);
    Draw_Wrapped_Text(x1 + 6, 8, 150, message_buffer, ALIGN_CENTER);
}

/* Draws the "<caster> has cast <spell>" message in a box at the top of the combat screen, while
   a spell is shown; caster is a battle unit, or CASTER_WIZARD + the casting wizard, and SPELL_NONE is
   "summon demon". */
void far Draw_Spell_Cast_Message(int caster, int spell)
{
    int x1;
    int y1;
    int x2;
    int y2;
    char colors[2];
    int width;
    char spell_name[20];

    if (caster >= CASTER_WIZARD) {
        strcpy(message_buffer, wizard_records[caster - CASTER_WIZARD].name);
        strcat(message_buffer, " has cast ");
    } else if (unit_list[battle_units[caster].unit_idx].hero_idx > -1) {
        /* BUG: a hero under Confusion or Possession that casts is named after the other wizard's
           hero in its slot. The hero is looked up in the heroes of battle_units' owner, the side
           that controls it, not of its own wizard. Fixed in CP 1.60 (W719FIX). */
        strcpy(message_buffer,
            wizard_records[battle_units[caster].owner].heroes[unit_list[battle_units[caster].unit_idx].hero_idx].name);
        strcat(message_buffer, " has cast ");
    } else {
        strcpy(message_buffer, "The ");
        strcat(message_buffer, unit_types[unit_list[battle_units[caster].unit_idx].unit_type].name);
        if (battle_units[caster].max_figures > 1)
            strcat(message_buffer, " have cast ");
        else
            strcat(message_buffer, " has cast ");
    }
    if (spell != SPELL_NONE) {
        Far_String_Copy(spell_name, 0, spell_data[spell].name);
        strcat(message_buffer, spell_name);
    } else {
        strcat(message_buffer, "summon demon");
    }
    colors[0] = 0xB6;
    colors[1] = 0xB1;
    Set_Font_Colors(0, colors);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Background_Color(0xB6);
    Set_Text_Shadow_Color(2);
    width = Get_String_Width(message_buffer);
    x1 = 160 - width / 2 - 5;
    x2 = width / 2 + 165;
    y1 = 5;
    y2 = 15;
    Draw_Rectangle_Effect(x1, y1, x2, y2, RECTANGLE_REMAP, 8);
    VGA_Draw_Line(x1, y1, x1, y2, 0xE6);
    VGA_Draw_Line(x1, y1, x2 - 1, y1, 0xE6);
    VGA_Draw_Line(x2, y1, x2, y2, 0xED);
    VGA_Draw_Line(x1 + 1, y2, x2, y2, 0xED);
    Draw_String_Centered(160, 8, message_buffer);
}

/* Returns the first of the 18 figure picture sets that no battle unit in play is using. */
int far Get_Free_Figure_Pictures_Idx(void)
{
    int in_use[MAX_FIGURE_PICTURES];
    int i;

    for (i = 0; i < MAX_FIGURE_PICTURES; i++)
        in_use[i] = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].figure_pictures_idx > -1 && battle_units[i].status == BATTLE_ACTIVE)
            in_use[battle_units[i].figure_pictures_idx] = 1;
    }
    for (i = 0; i < MAX_FIGURE_PICTURES; i++) {
        if (in_use[i] == 0)
            return i;
    }
    /* BUG: a 19th unit in play, as the human player can bring past the limit of 9 units a side
       with a Demon Lord (Use_Summon_Demons), or with a summoning spell once Possession has made
       the side ten, ends the game with "Insufficient memory. You need at least 583K free.".
       With all 18 sets in use the routine falls off the end and returns no set
       at all but a leftover stack address, a negative number, and Load_Figure_Picture_Set fails
       to load the unit's figures into that set */
}

/* Returns the side that has won the combat, the other having no units left in play (a unit
   Confusion has turned to the enemy counts for the enemy), or -1 while both still fight. */
int far Get_Combat_Winner(void)
{
    int attacker_units;
    int defender_units;
    int i;

    attacker_units = 0;
    defender_units = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE) {
            if (battle_units[i].owner == combat_attacker) {
                if (battle_units[i].confusion == CONFUSED_CHANGES_SIDE)
                    defender_units++;
                else
                    attacker_units++;
            } else if (battle_units[i].owner == combat_defender) {
                if (battle_units[i].confusion == CONFUSED_CHANGES_SIDE)
                    attacker_units++;
                else
                    defender_units++;
            }
        }
    }
    if (attacker_units == 0)
        return combat_defender;
    if (defender_units == 0)
        return combat_attacker;
    return -1;
}
