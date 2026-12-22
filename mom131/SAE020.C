#include "MOM.H"

/*
 * Gives the battle unit one of Warp Creature's three effects it does not yet have, at random:
 * melee halved (0x80), defense halved (0x100) or resistance 0 (0x200) in its combat_spells.
 */
void far Apply_Warp_Creature(int unit)
{
    int effect;

    effect = -2;
    while (effect < 0) {    /* a negative effect: already warped that way, roll again */
        effect = Roll_Die(3);
        switch (effect) {
        case 1:
            if (battle_units[unit].combat_spells & 0x80) {
                effect = -1;
            } else {
                /* not |=, which compiles differently */
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | 0x80;
            }
            break;
        case 2:
            if (battle_units[unit].combat_spells & 0x100) {
                effect = -2;
            } else {
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | 0x100;
            }
            break;
        case 3:
            if (battle_units[unit].combat_spells & 0x200) {
                effect = -3;
            } else {
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | 0x200;
            }
            break;
        }
    }
}

/*
 * Collects the figures of other players' units that Roll_Resist(unit, 1, 4) affects and plays an
 * animation over each, calling Apply_Battle_Unit_Damage on the units halfway through.
 */
void far FUN_AE126(int player)
{
    int i;
    int big;
    unsigned long flags;
    int unused_a;
    int unused_b;
    int count;
    int n;
    int x;
    int y;
    char units[0x24];
    char counts[0x24];
    int j;
    int k;

    count = 1;
    unused_a = 0;
    unused_b = 0;
    n = 0;
    for (i = 0; i < 0x24; i++) {
        counts[i] = 0;
    }
    Mark_Space(screen_space);
    big = Load_Spell_Animation(0xB6);
    for (i = 0; i < num_battle_units; i++) {
        flags = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner == player) continue;
        if (battle_units[i].status != 0) continue;
        if (flags & 0x20) continue;
        if (!(battle_units[i].immunities & 0x40)) {
            for (j = 0; j < battle_units[i].figures; j++) {
                if (Roll_Resist(battle_units[i], 1, 4) > 0) {
                    units[n] = i;
                    counts[i] = counts[i] + 1;
                    n++;
                }
            }
        }
    }
    for (i = 0; i < Get_Picture_Frame_Count(spell_animation) + n; i++) {
        if ((Get_Picture_Frame_Count(spell_animation) + n) / 2 == i) {
            for (j = 0; j < n; j++) {
                if (counts[units[j]] > 0) {
                    count = counts[units[j]];
                    Apply_Battle_Unit_Damage(units[j], &count);
                }
            }
        }
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        for (k = 0; k < n; k++) {
            if (k > i) continue;
            if (k + Get_Picture_Frame_Count(spell_animation) >= i) {
                Combat_Square_To_Screen(battle_units[units[k]].x, battle_units[units[k]].y, 4, 4, &x, &y);
                if (big == 0) {
                    x -= 14;
                    y -= 21;
                } else {
                    x -= 28;
                    y -= 30;
                }
                Set_Picture_Frame(spell_animation, i - k);
                Draw_Clipped_Picture(x, y, spell_animation);
            }
        }
        Show_Back_Page();
    }
    Undo_Space_To_Mark(screen_space);
}

/*
 * For Roll_Die(3) + 2 hits, in at most 30 tries each, picks a random unit of another player that
 * is not hidden or flagged 0x20 and, on a coin flip, strikes it via Roll_Spell_Damage(3, ...), Animate_Lightning_Bolt
 * at its tile and Apply_Battle_Unit_Damage, then waits Roll_Die(10) + 3 ticks.
 */
void far FUN_AE3E9(int player)
{
    unsigned long flags;
    int count;
    int out[3];
    int unit;
    int tries;

    for (unit = 0; unit < 3; unit++) {
        out[unit] = 0;
    }
    Mark_Space(screen_space);
    Load_Spell_Animation(0x23);
    Load_Combat_Spell_Sound(0x5B);
    count = Roll_Die(3) + 2;
    tries = 0;
    while (count > 0 && tries < 30) {
        tries++;
        unit = Roll_Die(num_battle_units) - 1;
        flags = unit_list[battle_units[unit].unit_idx].enchantments | battle_units[unit].combat_enchantments | battle_units[unit].item_enchantments;
        if (battle_units[unit].owner == player) continue;
        if (battle_units[unit].status != 0) continue;
        if (!(flags & 0x20)) {
            if (Roll_Die(2) == 1) {
                Mark_Time();
                Roll_Spell_Damage(3, unit, out, 0);
                Animate_Lightning_Bolt(battle_units[unit].x, battle_units[unit].y, -1);
                Apply_Battle_Unit_Damage(unit, out);
                Wait_Ticks_After_Mark(Roll_Die(10) + 3);
                count--;
                tries = 0;
            }
        }
    }
    Mark_Time();
    Wait_Ticks_After_Mark(12);
    Undo_Space_To_Mark(screen_space);
    Undo_Space_To_Mark(world_data_space);
}
/*
 * Life Drain on a battle unit: a Death Resist roll, at -1 per 5 mana of strength over the cost; the
 * margin of failure goes in damage[1] (undead-raising) and heals the casting unit by as much, or, cast
 * by a wizard (caster 20 + player), adds three times it to the wizard's casting skill points.
 */
void far Apply_Life_Drain(int unit, int *damage, int caster, int strength)
{
    int drained;
    int modifier;
    int i;

    for (i = 0; i < 3; i++) {
        damage[i] = 0;
    }
    strength = strength - spell_data[167].cost;    /* not -=, which compiles differently */
    strength /= 5;
    if (strength < 0) {
        strength = 0;
    }
    modifier = -strength;
    drained = Roll_Resist(battle_units[unit], modifier, 4);
    if (drained > 0) {
        damage[1] = drained;
        if (caster >= 20) {
            wizard_records[caster - 20].skill_points += drained * 3;
        } else {
            Heal_Battle_Unit(caster, drained, 1);
        }
    }
}

/*
 * Picks a kind 0/1/2 for spell 3 / 0x57 / other, calls Load_Wall_Rise_Pictures(kind), sets the matching
 * combat_map flags and plays 10 frames (8 for kind 1) of Draw_Spell_Cast_Message(arg, spell), counting in
 * wall_spell_frame.
 */
void far FUN_AE656(int spell, int arg)
{
    int kind;
    int i;
    int j;
    int frames;

    frames = 10;
    if (spell == 3) {
        kind = 0;
    } else if (spell == 0x57) {
        kind = 1;
    } else {
        kind = 2;
    }
    if (kind == 1) {
        frames -= 2;
    }
    Load_Wall_Rise_Pictures(kind);
    wall_spell_animating = 1;
    switch (kind) {
    case 0:
        combat_map->city_walls = 1;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                combat_map->wall_sections[i][j] = 1;
            }
        }
        break;
    case 1:
        combat_map->wall_of_fire = 1;
        break;
    case 2:
        combat_map->wall_of_darkness = 1;
        break;
    }
    for (wall_spell_frame = 0; wall_spell_frame < frames; wall_spell_frame++) {
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(arg, spell);
        Show_Back_Page();
    }
    wall_spell_animating = 0;
}

/*
 * Builds in message_buffer a message naming the owner (player, or the node for player 5), what,
 * the unit's or wizard's possessive name and spell_data[item]'s text, then shows it with Show_Alt_Warning
 * or, when auto_combat is set, for 30 frames.
 */
void far FUN_AE73A(int unit, int player, int item, char *what)
{
    char name[20];
    int i;
    int kind;
    int n;

    if (player != 5) {
        if (player == 0) {
            strcpy(message_buffer, "Your ");
        } else {
            strcpy(message_buffer, wizard_records[player].name);
            n = strlen(wizard_records[player].name);
            if (wizard_records[player].name[n - 1] == 's') {
                strcat(message_buffer, "' ");
            } else {
                strcat(message_buffer, "'s ");
            }
        }
        strcat(message_buffer, what);
        strcat(message_buffer, " spell has caused ");
    } else {
        strcpy(message_buffer, "The power of the ");
        switch (combat_map->structure) {
        case 9:
            strcat(message_buffer, "Sorcery");
            break;
        case 10:
            strcat(message_buffer, "Chaos");
            break;
        case 11:
            strcat(message_buffer, "Nature");
            break;
        }
        strcat(message_buffer, " Node has caused ");
    }
    if (unit == 20) {
        strcat(message_buffer, "your ");
    } else if (unit < 20) {
        kind = unit_list[battle_units[unit].unit_idx].hero_idx;
        if (kind > -1) {
            strcpy(name, wizard_records[battle_units[unit].owner].heroes[kind].name);
            strcat(message_buffer, name);
            n = strlen(name);
            if (name[n - 1] == 's') {
                strcat(message_buffer, "' ");
            } else {
                strcat(message_buffer, "'s ");
            }
        } else {
            strcat(message_buffer, "the ");
            strcat(message_buffer, unit_types[unit_list[battle_units[unit].unit_idx].unit_type].name);
            n = strlen(unit_types[unit_list[battle_units[unit].unit_idx].unit_type].name);
            if (unit_types[unit_list[battle_units[unit].unit_idx].unit_type].name[n - 1] == 's') {
                strcat(message_buffer, "' ");
            } else {
                strcat(message_buffer, "'s ");
            }
        }
    } else {
        strcat(message_buffer, &wizard_records[unit - 20].name[0]);
        n = strlen(&wizard_records[unit - 20].name[0]);
        if (wizard_records[unit - 20].name[n - 1] == 's') {
            strcat(message_buffer, "' ");
        } else {
            strcat(message_buffer, "'s ");
        }
    }
    Far_String_Copy(name, 0, &spell_data[item]);
    strcat(message_buffer, name);
    strcat(message_buffer, " spell to fizzle.");
    if (auto_combat == 0) {
        Show_Alt_Warning(message_buffer);
    } else {
        Play_Warning_Sound();
        for (i = 0; i < 30; i++) {
            Mark_Time();
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Draw_Combat_Message();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
    }
}

/*
 * Rolls whether a combat spell of cost and realm, cast by wizard, fizzles against a counter of
 * strength (Counter Magic, or a node's 50): 1 with chance strength / (strength + its dispel cost).
 */
int far Roll_Spell_Fizzle(int strength, int cost, int wizard, int realm)
{
    int total;
    int chance;

    total = Cost_Against_Dispel(cost, wizard, realm) + strength;
    chance = (long)strength * 250 / total;
    if (Roll_Die(250) <= chance) {
        return 1;
    } else {
        return 0;
    }
}

/*
 * Plays Cracks Call's animation in the ground of combat square (x, y), under the units, with the
 * spell's sound and its cast message; caster is a battle unit or 20 + the casting wizard.
 */
void far Animate_Cracks_Call(int x, int y, int caster)
{
    int frame;

    if (spell_sound != -1) {
        Play_Music_Or_Sound(spell_sound);
    }
    tile_spell_x = x;
    tile_spell_y = y;
    tile_spell_animation = spell_animation;
    tile_spell_animating = 1;
    for (frame = 0; frame < Get_Picture_Frame_Count(spell_animation); frame++) {
        tile_spell_frame = frame;
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(caster, 11);    /* Cracks Call */
        Show_Back_Page();
    }
    tile_spell_animating = 0;
}

/*
 * For spell 0x60/0x53/0x0D/0x68 picks a start, step and frame count from the tile's screen
 * position and draws spell_animation over Draw_Spell_Cast_Message(arg, spell), moving it each frame until frame
 * 10.
 */
void far FUN_AEB40(int x, int y, int spell, int arg)
{
    int count;
    int sx;
    int sy;
    int i;
    int dx;
    int dy;

    Combat_Square_To_Screen(x, y, 4, 4, &sx, &sy);
    switch (spell) {
    case 0x60:
        sx -= 14;
        sy -= 21;
        x = sx + 0x6E;
        y = sy - 0x42;
        dx = -10;
        dy = 6;
        count = 16;
        break;
    case 0x53:
        sx -= 16;
        sy -= 20;
        x = sx + 0x6E;
        y = sy - 0x42;
        dx = -10;
        dy = 6;
        count = 11;
        break;
    case 0x0D:
        sx -= 17;
        sy -= 20;
        x = sx + 0x6E;
        y = sy - 0x6E;
        dx = -10;
        dy = 10;
        count = 11;
        break;
    case 0x68:
        sx -= 14;
        sy -= 25;
        x = sx;
        y = sy - 0x48;
        dx = 0;
        dy = 6;
        count = 13;
        break;
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Draw_Spell_Cast_Message(arg, spell);
    Save_Back_Page_To_Page_2();
    Mark_Space(screen_space);
    Load_Spell_Animation(spell);
    if (spell_sound != -1) {
        Play_Music_Or_Sound(spell_sound);
    }
    for (i = 0; i < count; i++) {
        Mark_Time();
        if (spell == 0x60) {
            Set_Picture_Frame(spell_animation, i);
        } else if (spell == 0x68) {
            Set_Picture_Frame(spell_animation, i / 4);
        } else if (count - 1 == i) {
            Set_Picture_Frame(spell_animation, 3);
        } else {
            Set_Picture_Frame(spell_animation, i % 3);
        }
        Set_Draw_To_Back_Page();
        Restore_Back_Page_From_Page_2();
        if (i > 10) {
            Draw_Clipped_Picture(sx, sy, spell_animation);
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        } else {
            Draw_Clipped_Picture(x, y, spell_animation);
            x += dx;
            y += dy;
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Undo_Space_To_Mark(screen_space);
    Draw_Combat_Background();
}

/*
 * Plays a combat spell's animation (spell_animation, big as FUN_B1A03 returns it) over combat
 * square (x, y), with its sound and the message that caster has cast spell.
 */
void far Animate_Spell_On_Square(int x, int y, int big, int caster, int spell)
{
    int num_frames;
    int screen_x;
    int screen_y;
    int frame;

    Combat_Square_To_Screen(x, y, 4, 4, &screen_x, &screen_y);
    if (big == 0) {
        screen_x -= 14;
        screen_y -= 25;
    } else {
        screen_x -= 28;
        screen_y -= 30;
    }
    if (spell_sound != -1) {
        Play_Music_Or_Sound(spell_sound);
    }
    num_frames = Get_Picture_Frame_Count(spell_animation);
    Reset_Picture_Frame(spell_animation);
    for (frame = 0; frame < num_frames; frame++) {
        Mark_Time();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(caster, spell);
        Draw_Clipped_Picture(screen_x, screen_y, spell_animation);
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
}

/*
 * Moves a battle unit to combat square (x, y) by Teleporting: with its sound, its figures fade out
 * on the old square while they fade in on the new; its facing moves along with it.
 */
void far Move_By_Teleporting(int unit, int x, int y)
{
    int from_x;
    int from_y;
    int to_x;
    int to_y;
    int old_x;
    int old_y;
    int sound;
    int step;
    int fade;

    Combat_Square_To_Screen(battle_units[unit].x, battle_units[unit].y, 4, 4, &from_x, &from_y);
    Combat_Square_To_Screen(x, y, 4, 4, &to_x, &to_y);
    from_x -= 13;
    to_x -= 13;
    from_y -= 27;
    to_y -= 27;
    if (movement_animations == 0) {
        step = 50;
    } else {
        step = 20;
    }
    old_x = battle_units[unit].x;
    old_y = battle_units[unit].y;
    Mark_Space(world_data_space);
    if (sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        sound = Append_LBX_Entry_To_Space("soundfx", 11, world_data_space);
        Play_Music_Or_Sound(sound);
    }
    Draw_Unit_Figures_Picture(unit);
    battle_units[unit].status = 4;      /* not drawn by Draw_Combat_Screen meanwhile */
    Undo_Space_To_Mark(world_data_space);
    /* fade runs 150 to 0: 100-0 percent kept on the old square, 0-100 on the new */
    for (fade = 150; fade > 0; fade -= step) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        if (fade > 50) {
            Create_Blank_Bitmap(45, 42, work_picture_buf);
            Copy_Bitmap(work_picture_buf, unit_figures_picture);
            Dissolve_Bitmap(work_picture_buf, fade - 50);
            Set_Bitmap_Remap_Flag(work_picture_buf);
            Draw_Bitmap_Clipped(from_x, from_y, work_picture_buf);
        }
        if (fade <= 100) {
            Create_Blank_Bitmap(45, 42, work_picture_buf);
            Copy_Bitmap(work_picture_buf, unit_figures_picture);
            Dissolve_Bitmap(work_picture_buf, 100 - fade);
            Set_Bitmap_Remap_Flag(work_picture_buf);
            Draw_Bitmap_Clipped(to_x, to_y, work_picture_buf);
        }
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    battle_units[unit].status = 0;
    battle_units[unit].x = x;
    battle_units[unit].y = y;
    battle_units[unit].facing_x = battle_units[unit].facing_x - (old_x - x);
    battle_units[unit].facing_y = battle_units[unit].facing_y - (old_y - y);
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
}

/*
 * Moves a battle unit to combat square (x, y) by Merging: with its sound, its figures sink fading
 * into the old square, then rise fading in out of the new; its facing moves along with it.
 */
void far Move_By_Merging(int unit, int x, int y)
{
    int from_x;
    int from_y;
    int to_x;
    int to_y;
    int old_x;
    int old_y;
    int sound;
    int i;

    Combat_Square_To_Screen(battle_units[unit].x, battle_units[unit].y, 4, 4, &from_x, &from_y);
    Combat_Square_To_Screen(x, y, 4, 4, &to_x, &to_y);
    from_x -= 13;
    to_x -= 13;
    from_y -= 27;
    to_y -= 27;
    old_x = battle_units[unit].x;
    old_y = battle_units[unit].y;
    Mark_Space(world_data_space);
    if (sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        sound = Append_LBX_Entry_To_Space("soundfx", 12, world_data_space);
        Play_Music_Or_Sound(sound);
    }
    Draw_Unit_Figures_Picture(unit);
    Undo_Space_To_Mark(world_data_space);
    battle_units[unit].status = 4;      /* not drawn by Draw_Combat_Screen meanwhile */
    /* sinking: 80-20 percent kept, 5-20 pixels down, clipped at the square's foot */
    for (i = 4; i > 0; i--) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Create_Blank_Bitmap(45, 42, work_picture_buf);
        Copy_Bitmap(work_picture_buf, unit_figures_picture);
        Dissolve_Bitmap(work_picture_buf, i * 20);
        Set_Window(0, 0, 0x13F, from_y + 30);
        Set_Bitmap_Remap_Flag(work_picture_buf);
        Draw_Bitmap_Clipped(from_x, from_y + (5 - i) * 5, work_picture_buf);
        Reset_Window();
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    /* rising: 0-80 percent kept, 20-0 pixels down */
    for (i = 0; i < 5; i++) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Create_Blank_Bitmap(45, 42, work_picture_buf);
        Copy_Bitmap(work_picture_buf, unit_figures_picture);
        Dissolve_Bitmap(work_picture_buf, i * 20);
        Set_Window(0, 0, 0x13F, to_y + 30);
        Set_Bitmap_Remap_Flag(work_picture_buf);
        Draw_Bitmap_Clipped(to_x, to_y + 20 - i * 5, work_picture_buf);
        Reset_Window();
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    battle_units[unit].status = 0;
    battle_units[unit].x = x;
    battle_units[unit].y = y;
    battle_units[unit].facing_x = battle_units[unit].facing_x - (old_x - x);
    battle_units[unit].facing_y = battle_units[unit].facing_y - (old_y - y);
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
}

/*
 * Plays the unit's arrival at (x, y) over 16 frames of Draw_Spell_Cast_Message(b, a), with sound 0x6B when
 * sound_effects is 1, drawing work_picture_buf rising into the tile in frames 7-13 and unhiding it
 * at 14.
 */
void far FUN_AF380(int unit, int x, int y, int a, int b)
{
    int sx;
    int sy;
    int unused_x;
    int unused_y;
    int i;

    tile_spell_x = battle_units[unit].x;
    tile_spell_y = battle_units[unit].y;
    Combat_Square_To_Screen(x, y, 4, 4, &sx, &sy);
    unused_x = sx - 14;
    unused_y = sy - 25;
    sx -= 13;
    sy -= 27;
    Mark_Space(screen_space);
    Load_Spell_Animation(0x5A);
    tile_spell_animation = spell_animation;
    tile_spell_animating = 1;
    Mark_Space(world_data_space);
    if (sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        spell_sound = Append_LBX_Entry_To_Space("SOUNDFX", 0x6B, world_data_space);
    } else {
        spell_sound = -1;
    }
    if (battle_units[unit].owner == combat_attacker) {
        battle_units[unit].facing_x = 8;
    } else {
        battle_units[unit].facing_x = 14;
    }
    battle_units[unit].facing_y = 12;
    Draw_Unit_Figures_Picture(unit);
    battle_units[unit].status = 4;
    if (spell_sound != -1) {
        Play_Music_Or_Sound(spell_sound);
    }
    for (i = 0; i < 16; i++) {
        tile_spell_frame = i;
        Mark_Time();
        if (i == 14) {
            battle_units[unit].status = 0;
        }
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(b, a);
        Create_Blank_Bitmap(45, 42, work_picture_buf);
        Copy_Bitmap(work_picture_buf, unit_figures_picture);
        if (i > 6 && i < 14) {
            Dissolve_Bitmap(work_picture_buf, (i - 6) * 14);
            Set_Window(0, 0, 0x13F, sy + 30);
            Set_Bitmap_Remap_Flag(work_picture_buf);
            Draw_Bitmap_Clipped(sx, sy + 21 - (i - 6) * 3, work_picture_buf);
            Reset_Window();
        }
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    tile_spell_animating = 0;
    Undo_Space_To_Mark(screen_space);
    Undo_Space_To_Mark(world_data_space);
}

/*
 * Plays a lightning bolt striking combat square (x, y) from the top of the screen (Lightning Bolt,
 * Call Lightning), with its sound; caster gets Lightning Bolt's cast message, none when -1.
 */
void far Animate_Lightning_Bolt(int x, int y, int caster)
{
    int screen_x;
    int screen_y;
    int i;

    for (i = 0; i < 5; i++) {
        Draw_Combat_Screen();
        if (caster > -1) {
            Draw_Spell_Cast_Message(caster, 0x5B);    /* Lightning Bolt */
        }
        Show_Back_Page();
    }
    for (i = 0; i < 2; i++) {
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        if (caster > -1) {
            Draw_Spell_Cast_Message(caster, 0x5B);
        }
        Combat_Square_To_Screen(x, y, 4, 4, &screen_x, &screen_y);
        if (i == 0 && sound_effects == 1) {
            Play_Music_Or_Sound(spell_sound);
        }
        Set_Picture_Frame(spell_animation, Roll_Die(4) - 1);    /* a random one of the 4 bolts */
        Draw_Clipped_Picture(screen_x, screen_y - 0xC7, spell_animation);
        Show_Back_Page();
    }
    for (i = 0; i < 5; i++) {
        Draw_Combat_Screen();
        if (caster > -1) {
            Draw_Spell_Cast_Message(caster, 0x5B);
        }
        Show_Back_Page();
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
}

/* Magic Vortex: adds a vortex belonging to player owner at combat tile (x, y). */
void far Add_Vortex(int owner, int x, int y)
{
    vortexes[num_vortexes].x = x;
    vortexes[num_vortexes].y = y;
    vortexes[num_vortexes].prev_x = x;
    vortexes[num_vortexes].prev_y = y;
    vortexes[num_vortexes].move_frame = 0;
    vortexes[num_vortexes].owner = owner;
    num_vortexes++;
}

/* While the player moves Magic Vortex vortex: marks its square and sets the cursor over the whole
   screen, the move cursor (7) on a square next to it that it may move to, else 3. */
void far Set_Vortex_Move_Cursor(int vortex)
{
    int x;
    int pointer_x;
    int pointer_y;
    int y;
    int offset;

    combat_mouse_region->cursor = 3;
    offset = 4;
    pointer_x = Get_Pointer_X() + offset;
    pointer_y = Get_Pointer_Y() + offset;
    active_tile_shown = 1;
    active_tile_x = vortexes[vortex].x;
    active_tile_y = vortexes[vortex].y;
    tile_cursor_frame = (tile_cursor_frame + 1) % 3;
    if (offset + 0xA8 > pointer_y) {  /* above the combat panel */
        mouse_tile_shown = 0;
        x = Screen_To_Combat_Square_X(pointer_x, pointer_y);
        y = Screen_To_Combat_Square_Y(pointer_x, pointer_y);
        if ((vortexes[vortex].x != x || vortexes[vortex].y != y)
            && combat_map->flying_costs[y][x] != 0xFF
            && abs(x - vortexes[vortex].x) <= 1 && abs(y - vortexes[vortex].y) <= 1) {
            mouse_tile_shown = 1;
            mouse_tile_x = x;
            mouse_tile_y = y;
            combat_mouse_region->cursor = 7;
        }
    }
    combat_mouse_region->hotspot = 2;
    combat_mouse_region->x1 = 0;
    combat_mouse_region->y1 = 0;
    combat_mouse_region->x2 = 0x13F;
    combat_mouse_region->y2 = 0xC7;
    Set_Mouse_Regions(1, combat_mouse_region);
}

/*
 * Unless vortexes[index].f_0A or auto_combat is set, adds a map click field and redraws via
 * Set_Vortex_Move_Cursor each frame until a click on a valid tile next to vortexes[index]'s moves
 * it there with Move_Vortex.
 */
void far FUN_AF8BF(int index)
{
    int tx;
    int done;
    int key;
    int field;
    int mx;
    int my;
    int ty;

    if (vortexes[index].owner == 0 && auto_combat == 0) {
        Clear_Controls();
        field = Add_Grid_Control(0, 0, 1, 1, 0x13F, 0xA8, &mx, &my, -1);
        done = 0;
        active_battle_unit = -1;
        while (done == 0) {
            Mark_Time();
            key = Get_Input();
            if (key == field) {
                tx = Screen_To_Combat_Square_X(mx + 4, my + 4);
                ty = Screen_To_Combat_Square_Y(mx + 4, my + 4);
                if (vortexes[index].x != tx || vortexes[index].y != ty) {
                    if (combat_map->flying_costs[ty][tx] != 0xFF) {
                        if (abs(tx - vortexes[index].x) <= 1) {
                            if (abs(ty - vortexes[index].y) <= 1) {
                                Move_Vortex(index, tx, ty);
                                done = 1;
                            }
                        }
                    }
                }
            }
            if (done == 0) {
                Draw_Combat_Screen();
                Set_Vortex_Move_Cursor(index);
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
        }
    }
}
/*
 * Loads sound 7 into spell_sound when sound_effects is 1, then moves each vortexes record 3 times
 * with Move_Vortex to a random valid neighbouring tile (not back next to f_04/f_06 within 50 tries)
 * and calls FUN_AF8BF.
 */
void far FUN_AFA31(void)
{
    int i;
    int nx;
    int j;
    int ny;
    int x0;
    int y0;
    int tries;

    if (sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        Mark_Space(world_data_space);
        spell_sound = Append_LBX_Entry_To_Space("soundfx", 7, world_data_space);
        Undo_Space_To_Mark(world_data_space);
    }
    for (i = 0; i < num_vortexes; i++) {
        for (j = 0; j < 3; j++) {
            x0 = vortexes[i].x;
            y0 = vortexes[i].y;
            nx = x0;
            ny = y0;
            tries = 0;
            while ((nx == x0 && ny == y0) || combat_map->flying_costs[ny][nx] == 0xFF ||
                   nx < 0 || nx > 21 || ny < 0 || ny > 22 ||
                   (abs(nx - vortexes[i].prev_x) + abs(ny - vortexes[i].prev_y) <= 1 && tries < 50)) {
                tries++;
                nx = x0 + Roll_Die(3) - 2;
                ny = y0 + Roll_Die(3) - 2;
            }
            Move_Vortex(i, nx, ny);
        }
        vortexes[i].prev_x = vortexes[i].x;
        vortexes[i].prev_y = vortexes[i].y;
        FUN_AF8BF(i);
    }
}

/*
 * Moves Magic Vortex vortex one square to (x, y): 5 damage to each unit there without Magic
 * Immunity or Righteousness, a Lightning Bolt on a 1 in 3 to each unit next to it, and 5 to
 * collateral_damage inside the city.
 */
void far Move_Vortex(int vortex, int x, int y)
{
    int dist_x;
    int dist_y;
    int damage[3];
    unsigned long enchantments;
    int old_x;
    int old_y;
    int i;

    old_x = vortexes[vortex].x;
    old_y = vortexes[vortex].y;
    active_tile_shown = 0;
    vortexes[vortex].prev_x = x;
    vortexes[vortex].prev_y = y;
    if (sound_effects == 1) {
        Play_Music_Or_Sound(spell_sound);
    }
    for (i = 0; i < 8; i++) {
        vortexes[vortex].move_frame = i;
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Show_Back_Page();
    }
    vortexes[vortex].x = x;
    vortexes[vortex].y = y;
    if (x >= 5 && x <= 8 && y >= 10 && y <= 13) {    /* the city's squares */
        collateral_damage += 5;
    }
    vortexes[vortex].prev_x = old_x;
    vortexes[vortex].prev_y = old_y;
    vortexes[vortex].move_frame = 0;
    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments | battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].x == x && battle_units[i].y == y &&
            !(battle_units[i].immunities & 0x20) &&     /* Magic Immunity */
            !(enchantments & 0x40000000L)) {            /* Righteousness */
            damage[0] = 5;
            damage[1] = 0;
            damage[2] = 0;
            Apply_Battle_Unit_Damage(i, damage);
        }
        dist_x = abs(battle_units[i].x - x);
        dist_y = abs(battle_units[i].y - y);
        if (dist_x <= 1 && dist_y <= 1 && dist_x + dist_y != 0 && Roll_Die(3) == 1) {
            Roll_Spell_Damage(0x5B, i, damage, 0);     /* Lightning Bolt */
            Apply_Battle_Unit_Damage(i, damage);
        }
    }
}

/*
 * Picks a random effect 1-8 per enemy unit of the caster's player and, unless animate is 0, plays
 * its picture over each unit with random delays, applying them via Apply_Call_Chaos halfway through.
 */
int far FUN_AFE51(int unit, int animate)
{
    int frame;
    int longest;
    int frames;
    int player;
    int x;
    int y;
    int actions[36];
    int pics[8];
    int delays[36];
    int xs[36];
    int ys[36];
    int i;

    player = unit > 19 ? unit - 20 : battle_units[unit].owner;
    longest = 0;
    if (animate == 0) {
        Apply_Call_Chaos(player, actions);
        return 0;
    }
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != player && battle_units[i].status == 0) {
            delays[i] = Roll_Die(5) - 1;
            xs[i] = battle_units[i].x;
            ys[i] = battle_units[i].y;
        } else {
            delays[i] = -1;
        }
    }
    Draw_Combat_Background();
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Save_Screen_Space_To_EMM();
    pics[0] = Load_LBX_Entry_Into_Space("monster", 0x2F, screen_space);
    pics[1] = Append_LBX_Entry_To_Space("specfx", 3, screen_space);
    pics[2] = Append_LBX_Entry_To_Space("specfx", 2, screen_space);
    pics[3] = pics[2];
    pics[4] = Append_LBX_Entry_To_Space("cmbtfx", 0x21, screen_space);
    pics[5] = Append_LBX_Entry_To_Space("cmbtfx", 3, screen_space);
    pics[6] = pics[2];
    pics[7] = Append_LBX_Entry_To_Space("cmbtfx", 4, screen_space);
    for (i = 0; i < num_battle_units; i++) {
        actions[i] = Roll_Die(8) - 1;
        frames = Get_Picture_Frame_Count(pics[actions[i]]);
        if (frames > longest) {
            longest = frames;
        }
    }
    if (sound_effects == 1) {
        Load_Combat_Spell_Sound(0x73);
        if (spell_sound != -1) {
            Play_Music_Or_Sound(spell_sound);
        }
    }
    for (frame = 0; frame < longest + 4; frame++) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        if ((longest + 4) / 2 == frame) {
            Restore_Screen_Space_From_EMM();
            Apply_Call_Chaos(player, actions);
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Draw_Spell_Cast_Message(unit, 0x73);
            Save_Back_Page_To_Page_2();
            Save_Screen_Space_To_EMM();
            pics[0] = Load_LBX_Entry_Into_Space("monster", 0x2F, screen_space);
            pics[1] = Append_LBX_Entry_To_Space("specfx", 3, screen_space);
            pics[2] = Append_LBX_Entry_To_Space("specfx", 2, screen_space);
            pics[3] = pics[2];
            pics[4] = Append_LBX_Entry_To_Space("cmbtfx", 0x21, screen_space);
            pics[5] = Append_LBX_Entry_To_Space("cmbtfx", 3, screen_space);
            pics[6] = pics[2];
            pics[7] = Append_LBX_Entry_To_Space("cmbtfx", 4, screen_space);
        }
        Restore_Back_Page_From_Page_2();
        for (i = 0; i < num_battle_units; i++) {
            if (delays[i] > -1) {
                Combat_Square_To_Screen(xs[i], ys[i], 4, 4, &x, &y);
                if (actions[i] == 2 || actions[i] == 3 || actions[i] == 6) {
                    x -= 28;
                    y -= 30;
                } else {
                    x -= 14;
                    y -= 27;
                }
                if (frame - delays[i] < longest && frame - delays[i] >= 0 &&
                    Get_Picture_Frame_Count(pics[actions[i]]) > frame - delays[i]) {
                    Set_Picture_Frame(pics[actions[i]], frame - delays[i]);
                    Draw_Clipped_Picture(x, y, pics[actions[i]]);
                }
            }
        }
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Restore_Screen_Space_From_EMM();
    Draw_Combat_Background();
}
/*
 * Call Chaos's effects on each unit in play that player does not own: effects[unit] is 0 none, 1 Healing,
 * 2 Chaos Channels, 3 Warp Creature, 4 Fire Bolt, 5 Warp Lightning, 6 Doom Bolt, 7 Disintegrate.
 */
void far Apply_Call_Chaos(int player, int *effects)
{
    int damage[3];
    int result;
    int i;

    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == player) continue;
        if (battle_units[i].status != 0) continue;
        switch (effects[i]) {
        case 0:
            break;
        case 1:     /* Healing, not of a Death creature */
            if (battle_units[i].race != 0x14) {
                Heal_Battle_Unit(i, 5, 0);
            }
            break;
        case 2:
            if (Unit_Not_Fantastic_Or_Undead(battle_units[i].unit_idx)) {
                Apply_Chaos_Channels(battle_units[i].unit_idx);
            }
            break;
        case 3:     /* Warp Creature: resist against Chaos at -1 */
            result = Roll_Resist(battle_units[i], -1, 2);
            if (result > 0) {
                Apply_Warp_Creature(i);
            }
            break;
        case 4:
            Roll_Spell_Damage(0x53, i, damage, 15);    /* Fire Bolt of strength 15 */
            Apply_Battle_Unit_Damage(i, damage);
            break;
        case 5:
            Roll_Spell_Damage(0x65, i, damage, 0);     /* Warp Lightning */
            Apply_Battle_Unit_Damage(i, damage);
            break;
        case 6:
            Roll_Spell_Damage(0x68, i, damage, 0);     /* Doom Bolt */
            Apply_Battle_Unit_Damage(i, damage);
            break;
        case 7:     /* Disintegrate: Chaos resistance under 10 */
            if (Battle_Unit_Resistance(battle_units[i], 2) < 10) {
                damage[0] = 0;
                damage[1] = 0;
                damage[2] = 200;
            }
            /* BUG: a unit that resists Disintegrate is still dealt damage[], left as it was: it
               takes again the hits an earlier unit took from this Call Chaos, or whatever the
               stack held */
            Apply_Battle_Unit_Damage(i, damage);
            break;
        }
    }
}




