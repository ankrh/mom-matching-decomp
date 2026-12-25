/*
 * Combat spells' animations and effects: bolts, walls, teleporting and summoning; Warp Creature,
 * Wrack, Call Lightning, Life Drain and Call Chaos; Magic Vortexes; and spells that fizzle.
 */
#include "GLOBALS.H"

/*
 * Gives the battle unit one of Warp Creature's three effects it does not yet have, at random:
 * melee halved, defense halved or resistance 0 (the COMBAT_SPELL_WARP_ bits of its combat_spells).
 */
void far Apply_Warp_Creature(int unit)
{
    int effect;

    effect = -2;
    /* BUG: Warp Creature, or Call Chaos's, on a unit that already has all three of its effects
       hangs the game. The loop rolls Roll_Die(3) again while the effect rolled is one the unit
       has, and none is left; nothing stops the player's Warp Creature, or any Call Chaos, warping
       such a unit, which, its resistance now 0, will hardly resist. Fixed in CP 1.60 (W275FIX). */
    while (effect < 0) {    /* a negative effect: already warped that way, roll again */
        effect = Roll_Die(3);
        switch (effect) {
        case 1:
            if (battle_units[unit].combat_spells & COMBAT_SPELL_WARP_MELEE) {
                effect = -1;
            } else {
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | COMBAT_SPELL_WARP_MELEE;
            }
            break;
        case 2:
            if (battle_units[unit].combat_spells & COMBAT_SPELL_WARP_DEFENSE) {
                effect = -2;
            } else {
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | COMBAT_SPELL_WARP_DEFENSE;
            }
            break;
        case 3:
            if (battle_units[unit].combat_spells & COMBAT_SPELL_WARP_RESISTANCE) {
                effect = -3;
            } else {
                battle_units[unit].combat_spells = battle_units[unit].combat_spells | COMBAT_SPELL_WARP_RESISTANCE;
            }
            break;
        }
    }
}

/*
 * Wrack's turn: each figure of player's foes in play, but for Wraith Form or Death Immunity, makes
 * a Death Resist roll, with 1 added to its resistance, or takes 1 damage; Wrack's animation plays
 * over each hit in turn.
 * Changed in CP 1.60 (W529FIX): Wraith Form no longer protects against it.
 */
void far Apply_Wrack(int player)
{
    int i;
    int big;
    unsigned long enchantments;
    int damage[NUM_DAMAGE_KINDS];
    int num_hits;
    int screen_x;
    int screen_y;
    char hit_units[MAX_BATTLE_UNITS];
    char unit_hits[MAX_BATTLE_UNITS];
    int j;
    int hit;

    damage[DAMAGE_NORMAL] = 1;
    damage[DAMAGE_IRREVERSIBLE] = 0;
    damage[DAMAGE_RAISES_UNDEAD] = 0;
    num_hits = 0;
    for (i = 0; i < MAX_BATTLE_UNITS; i++) {
        unit_hits[i] = 0;
    }
    Mark_Space(screen_space);
    big = Load_Spell_Animation(SPELL_WRACK);
    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments |
            battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].owner == player) continue;
        if (battle_units[i].status != BATTLE_ACTIVE) continue;
        if (enchantments & ENCHANTMENT_WRAITH_FORM) continue;
        if (!(battle_units[i].immunities & ABILITY_DEATH_IMMUNITY)) {
            for (j = 0; j < battle_units[i].figures; j++) {
                if (Roll_Resist(battle_units[i], 1, REALM_DEATH) > 0) {
                    /* BUG: when more than 36 of the foes' figures fail against Wrack, the hits
                       past the 36th are written over Apply_Wrack's other locals, and the damage
                       it deals can go wrong. hit_units holds 36 hits, one per figure that fails,
                       and num_hits is never checked against it; an army of many-figure units can
                       fail more often. Fixed in CP 1.60 (W697FIX). */
                    hit_units[num_hits] = i;
                    unit_hits[i] += 1;
                    num_hits++;
                }
            }
        }
    }
    /* hit by hit, each a frame after the last, the animation plays; halfway the damage is dealt */
    for (i = 0; i < Get_Picture_Frame_Count(spell_animation) + num_hits; i++) {
        if ((Get_Picture_Frame_Count(spell_animation) + num_hits) / 2 == i) {
            for (j = 0; j < num_hits; j++) {
                if (unit_hits[hit_units[j]] > 0) {
                    /* BUG: a unit n of whose figures fail against Wrack takes n * n damage, not n.
                       This runs once for each of the unit's n entries in hit_units and deals all
                       its unit_hits each time. Fixed in CP 1.60 (W697FIX). */
                    damage[DAMAGE_NORMAL] = unit_hits[hit_units[j]];
                    Apply_Battle_Unit_Damage(hit_units[j], damage);
                }
            }
        }
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        for (hit = 0; hit < num_hits; hit++) {
            if (hit <= i && hit + Get_Picture_Frame_Count(spell_animation) >= i) {
                Combat_Square_To_Screen(battle_units[hit_units[hit]].x, battle_units[hit_units[hit]].y, 4,
                    4, &screen_x, &screen_y);
                if (big == 0) {
                    screen_x -= 14;
                    screen_y -= 21;
                } else {
                    screen_x -= 28;
                    screen_y -= 30;
                }
                Set_Picture_Frame(spell_animation, i - hit);
                Draw_Clipped_Picture(screen_x, screen_y, spell_animation);
            }
        }
        Show_Back_Page();
    }
    Undo_Space_To_Mark(screen_space);
}

/*
 * Call Lightning's turn: 3-5 bolts, each striking a random unit of player's foes in play without
 * Wraith Form (giving up after 30 picks in a row strike none), with the bolt's animation and sound.
 * Changed in CP 1.60 (IW112): units with Magic Immunity, not Wraith Form, are spared.
 * Changed in CP 1.60 (W176FIX): a bolt strikes the first foe it picks, without a 1-in-2 skip, and
 * gives up after 100 misses instead of 30.
 */
void far Apply_Call_Lightning(int player)
{
    unsigned long enchantments;
    int bolts;
    int damage[NUM_DAMAGE_KINDS];
    int unit;
    int tries;

    for (unit = 0; unit < NUM_DAMAGE_KINDS; unit++) {
        damage[unit] = 0;
    }
    Mark_Space(screen_space);
    Load_Spell_Animation(SPELL_CALL_LIGHTNING);
    Load_Combat_Spell_Sound(SPELL_LIGHTNING_BOLT);
    bolts = Roll_Die(3) + 2;
    tries = 0;
    while (bolts > 0 && tries < 30) {
        tries++;
        unit = Roll_Die(num_battle_units) - 1;
        enchantments = unit_list[battle_units[unit].unit_idx].enchantments |
            battle_units[unit].combat_enchantments | battle_units[unit].item_enchantments;
        if (battle_units[unit].owner == player) continue;
        if (battle_units[unit].status != BATTLE_ACTIVE) continue;
        if (!(enchantments & ENCHANTMENT_WRAITH_FORM) && Roll_Die(2) == 1) {
            Mark_Time();
            /* the bolt's strength is that of Wall of Stone's record */
            Roll_Spell_Damage(SPELL_WALL_OF_STONE, unit, damage, 0);
            Animate_Lightning_Bolt(battle_units[unit].x, battle_units[unit].y, -1);
            Apply_Battle_Unit_Damage(unit, damage);
            Wait_Ticks_After_Mark(Roll_Die(10) + 3);
            bolts--;
            tries = 0;
        }
    }
    Mark_Time();
    Wait_Ticks_After_Mark(12);
    Undo_Space_To_Mark(screen_space);
    /* BUG: with Sound Effects off, Call Lightning striking before any unit has moved in the
       battle can free the memory the battle's music plays from, for the next sound or picture
       loaded to overwrite. Nothing here marks world_data_space: with the sound on,
       Load_Combat_Spell_Sound's Mark_Space makes this undo do nothing, but otherwise it returns
       the space to a mark left from before the battle, which can lie inside the silent_sound
       and combat_music the battle loaded first. Fixed in CP 1.60 (W465FIX). */
    Undo_Space_To_Mark(world_data_space);
}

/*
 * Life Drain on a battle unit: a Death Resist roll, at -1 per 5 mana spent (strength) over the
 * cost; the margin of failure goes in damage[DAMAGE_RAISES_UNDEAD] (undead-raising) and heals the casting unit by as
 * much, the excess as extra hit points, or, cast by a wizard (caster CASTER_WIZARD + the wizard), adds three
 * times it to the wizard's casting skill points.
 */
void far Apply_Life_Drain(int unit, int *damage, int caster, int strength)
{
    int drained;
    int modifier;
    int i;

    for (i = 0; i < NUM_DAMAGE_KINDS; i++) {
        damage[i] = 0;
    }
    strength = strength - spell_data[SPELL_LIFE_DRAIN].cost;
    strength /= 5;
    if (strength < 0) {
        strength = 0;
    }
    modifier = -strength;
    drained = Roll_Resist(battle_units[unit], modifier, REALM_DEATH);
    if (drained > 0) {
        damage[DAMAGE_RAISES_UNDEAD] = drained;
        if (caster >= CASTER_WIZARD) {
            wizard_records[caster - CASTER_WIZARD].skill_points += drained * 3;
        } else {
            Heal_Battle_Unit(caster, drained, 1);
        }
    }
}

/*
 * Raises the wall of Wall of Stone, Wall of Fire or Wall of Darkness (spell) around the city in
 * combat, showing it rise with the message that caster (a battle unit or CASTER_WIZARD + the wizard) cast it.
 */
void far Cast_Wall_Spell(int spell, int caster)
{
    int wall_kind;
    int i;
    int j;
    int frames;

    frames = 10;
    if (spell == SPELL_WALL_OF_STONE) {
        wall_kind = WALL_RISE_CITY_WALLS;
    } else if (spell == SPELL_WALL_OF_FIRE) {
        wall_kind = WALL_RISE_FIRE;
    } else {                        /* Wall of Darkness */
        wall_kind = WALL_RISE_DARKNESS;
    }
    if (wall_kind == WALL_RISE_FIRE) {
        frames -= 2;
    }
    Load_Wall_Rise_Pictures(wall_kind);
    wall_spell_animating = 1;
    switch (wall_kind) {
    case WALL_RISE_CITY_WALLS:
        combat_map->city_walls = 1;
        for (i = 0; i < CITY_SQUARES; i++) {       /* every section standing */
            for (j = 0; j < CITY_SQUARES; j++) {
                combat_map->wall_sections[i][j] = WALL_SECTION_STANDING;
            }
        }
        break;
    case WALL_RISE_FIRE:
        combat_map->wall_of_fire = 1;
        break;
    case WALL_RISE_DARKNESS:
        combat_map->wall_of_darkness = 1;
        break;
    }
    for (wall_spell_frame = 0; wall_spell_frame < frames; wall_spell_frame++) {
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(caster, spell);
        Show_Back_Page();
    }
    wall_spell_animating = 0;
}

/*
 * Tells that caster's (a battle unit, or CASTER_WIZARD + the wizard) spell fizzled: by counter_spell of
 * counter_player, or by the node's power for counter_player PLAYER_NEUTRAL; a warning box, or under auto combat
 * a message at the top of the combat screen for 30 frames.
 */
void far Show_Spell_Fizzle_Message(int caster, int counter_player, int spell, char *counter_spell)
{
    char name[20];
    int i;
    int hero_slot;
    int length;

    if (counter_player != PLAYER_NEUTRAL) {
        if (counter_player == PLAYER_HUMAN) {
            strcpy(message_buffer, "Your ");
        } else {
            strcpy(message_buffer, wizard_records[counter_player].name);
            length = strlen(wizard_records[counter_player].name);
            if (wizard_records[counter_player].name[length - 1] == 's') {
                strcat(message_buffer, "' ");
            } else {
                strcat(message_buffer, "'s ");
            }
        }
        strcat(message_buffer, counter_spell);
        strcat(message_buffer, " spell has caused ");
    } else {
        strcpy(message_buffer, "The power of the ");
        switch (combat_map->structure) {
        case STRUCTURE_SORCERY_NODE:
            strcat(message_buffer, "Sorcery");
            break;
        case STRUCTURE_CHAOS_NODE:
            strcat(message_buffer, "Chaos");
            break;
        case STRUCTURE_NATURE_NODE:
            strcat(message_buffer, "Nature");
            break;
        }
        strcat(message_buffer, " Node has caused ");
    }
    if (caster == CASTER_WIZARD) {             /* the human player */
        strcat(message_buffer, "your ");
    } else if (caster < CASTER_WIZARD) {
        hero_slot = unit_list[battle_units[caster].unit_idx].hero_idx;
        if (hero_slot > -1) {
            /* BUG: when a hero fighting for the other side (under Possession or Confusion) has
               a spell fizzle, the message names the hero in the same slot of the wizard it now
               fights for, not its own. hero_slot indexes the heroes of the unit's own wizard,
               unit_list[].owner, but the name is taken from those of battle_units[caster].owner,
               its side in the battle. Fixed in CP 1.60 (W723FIX). */
            strcpy(name, wizard_records[battle_units[caster].owner].heroes[hero_slot].name);
            strcat(message_buffer, name);
            length = strlen(name);
            if (name[length - 1] == 's') {
                strcat(message_buffer, "' ");
            } else {
                strcat(message_buffer, "'s ");
            }
        } else {
            strcat(message_buffer, "the ");
            strcat(message_buffer, unit_types[unit_list[battle_units[caster].unit_idx].unit_type].name);
            length = strlen(unit_types[unit_list[battle_units[caster].unit_idx].unit_type].name);
            if (unit_types[unit_list[battle_units[caster].unit_idx].unit_type].name[length - 1] == 's') {
                strcat(message_buffer, "' ");
            } else {
                strcat(message_buffer, "'s ");
            }
        }
    } else {
        /* strlen's &name[0], not name, which compiles differently */
        strcat(message_buffer, wizard_records[caster - CASTER_WIZARD].name);
        length = strlen(&wizard_records[caster - CASTER_WIZARD].name[0]);
        if (wizard_records[caster - CASTER_WIZARD].name[length - 1] == 's') {
            strcat(message_buffer, "' ");
        } else {
            strcat(message_buffer, "'s ");
        }
    }
    Far_String_Copy(name, 0, spell_data[spell].name);    /* segment 0: DS */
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
 * Rolls whether a combat spell of realm, cast by wizard with cost mana (extra mana included),
 * fizzles against a counter of counter_strength (Counter Magic's, or a node's 50): 1 with chance
 * counter_strength / (counter_strength + Cost_Against_Dispel of cost), else 0.
 */
int far Roll_Spell_Fizzle(int counter_strength, int cost, int wizard, int realm)
{
    int total;
    int chance;

    total = Cost_Against_Dispel(cost, wizard, realm) + counter_strength;
    chance = (long)counter_strength * 250 / total;
    if (Roll_Die(250) <= chance) {
        return 1;
    } else {
        return 0;
    }
}

/*
 * Plays Cracks Call's animation in the ground of combat square (x, y), under the units, with the
 * spell's sound and its cast message; caster is a battle unit or CASTER_WIZARD + the casting wizard.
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
        Draw_Spell_Cast_Message(caster, SPELL_CRACKS_CALL);
        Show_Back_Page();
    }
    tile_spell_animating = 0;
}

/*
 * Plays a Fireball, Fire Bolt, Ice Bolt or Doom Bolt (spell) flying onto combat square (x, y), with
 * its sound and the message that caster (a battle unit or CASTER_WIZARD + the wizard) cast it.
 */
void far Animate_Bolt_Spell(int x, int y, int spell, int caster)
{
    int frames;
    int target_x;
    int target_y;
    int frame;
    int step_x;
    int step_y;

    /* x and y go on as the screen place of the flying spell: 11 frames from up right (Doom Bolt:
       straight down) onto the square, the rest drawn on it */
    Combat_Square_To_Screen(x, y, 4, 4, &target_x, &target_y);
    switch (spell) {
    case SPELL_FIREBALL:
        target_x -= 14;
        target_y -= 21;
        x = target_x + 110;
        y = target_y - 66;
        step_x = -10;
        step_y = 6;
        frames = 16;
        break;
    case SPELL_FIRE_BOLT:
        target_x -= 16;
        target_y -= 20;
        x = target_x + 110;
        y = target_y - 66;
        step_x = -10;
        step_y = 6;
        frames = 11;
        break;
    case SPELL_ICE_BOLT:
        target_x -= 17;
        target_y -= 20;
        x = target_x + 110;
        y = target_y - 110;
        step_x = -10;
        step_y = 10;
        frames = 11;
        break;
    case SPELL_DOOM_BOLT:
        target_x -= 14;
        target_y -= 25;
        x = target_x;
        y = target_y - 72;
        step_x = 0;
        step_y = 6;
        frames = 13;
        break;
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Draw_Spell_Cast_Message(caster, spell);
    Save_Back_Page_To_Page_2();
    Mark_Space(screen_space);
    Load_Spell_Animation(spell);
    if (spell_sound != -1) {
        Play_Music_Or_Sound(spell_sound);
    }
    for (frame = 0; frame < frames; frame++) {
        Mark_Time();
        if (spell == SPELL_FIREBALL) {
            Set_Picture_Frame(spell_animation, frame);
        } else if (spell == SPELL_DOOM_BOLT) {
            Set_Picture_Frame(spell_animation, frame / 4);
        } else if (frames - 1 == frame) {
            Set_Picture_Frame(spell_animation, 3);      /* the bolt's impact */
        } else {
            Set_Picture_Frame(spell_animation, frame % 3);
        }
        Set_Draw_To_Back_Page();
        Restore_Back_Page_From_Page_2();
        if (frame > 10) {
            Draw_Clipped_Picture(target_x, target_y, spell_animation);
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        } else {
            Draw_Clipped_Picture(x, y, spell_animation);
            x += step_x;
            y += step_y;
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Undo_Space_To_Mark(screen_space);
    Draw_Combat_Background();
}

/*
 * Plays a combat spell's animation (spell_animation, big as Load_Spell_Animation returns it) over combat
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
    if (settings.movement_animations == 0) {
        step = 50;
    } else {
        step = 20;
    }
    old_x = battle_units[unit].x;
    old_y = battle_units[unit].y;
    Mark_Space(world_data_space);
    if (settings.sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        sound = Append_LBX_Entry_To_Space("soundfx", SOUND_TELEPORT, world_data_space);
        Play_Music_Or_Sound(sound);
    }
    Draw_Unit_Figures_Picture(unit);
    battle_units[unit].status = BATTLE_DEAD;      /* not drawn by Draw_Combat_Screen meanwhile */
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
    battle_units[unit].status = BATTLE_ACTIVE;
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
    if (settings.sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        sound = Append_LBX_Entry_To_Space("soundfx", SOUND_TUNNELING, world_data_space);
        Play_Music_Or_Sound(sound);
    }
    Draw_Unit_Figures_Picture(unit);
    Undo_Space_To_Mark(world_data_space);
    battle_units[unit].status = BATTLE_DEAD;      /* not drawn by Draw_Combat_Screen meanwhile */
    /* sinking: 80-20 percent kept, 5-20 pixels down, clipped at the square's foot */
    for (i = 4; i > 0; i--) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Create_Blank_Bitmap(45, 42, work_picture_buf);
        Copy_Bitmap(work_picture_buf, unit_figures_picture);
        Dissolve_Bitmap(work_picture_buf, i * 20);
        Set_Window(0, 0, SCREEN_WIDTH - 1, from_y + 30);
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
        Set_Window(0, 0, SCREEN_WIDTH - 1, to_y + 30);
        Set_Bitmap_Remap_Flag(work_picture_buf);
        Draw_Bitmap_Clipped(to_x, to_y + 20 - i * 5, work_picture_buf);
        Reset_Window();
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    battle_units[unit].status = BATTLE_ACTIVE;
    battle_units[unit].x = x;
    battle_units[unit].y = y;
    battle_units[unit].facing_x = battle_units[unit].facing_x - (old_x - x);
    battle_units[unit].facing_y = battle_units[unit].facing_y - (old_y - y);
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
}

/*
 * Plays a unit summoned, raised or animated in combat appearing on its combat square (x, y): the
 * summoning animation and sound, the unit rising out of it facing the foe, and the
 * message that caster (a battle unit or CASTER_WIZARD + the wizard) cast spell (0: summoned a demon).
 */
void far Animate_Unit_Appearing(int unit, int x, int y, int spell, int caster)
{
    int screen_x;
    int screen_y;
    int unused_x;
    int unused_y;
    int frame;

    tile_spell_x = battle_units[unit].x;
    tile_spell_y = battle_units[unit].y;
    Combat_Square_To_Screen(x, y, 4, 4, &screen_x, &screen_y);
    unused_x = screen_x - 14;
    unused_y = screen_y - 25;
    screen_x -= 13;
    screen_y -= 27;
    Mark_Space(screen_space);
    Load_Spell_Animation(SPELL_FIRE_ELEMENTAL);     /* Fire Elemental's: that of every summoning */
    tile_spell_animation = spell_animation;
    tile_spell_animating = 1;
    Mark_Space(world_data_space);
    if (settings.sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        spell_sound = Append_LBX_Entry_To_Space("SOUNDFX", SOUND_COMBAT_SUMMONING, world_data_space);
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
    battle_units[unit].status = BATTLE_DEAD;      /* not drawn by Draw_Combat_Screen meanwhile */
    if (spell_sound != -1) {
        Play_Music_Or_Sound(spell_sound);
    }
    for (frame = 0; frame < 16; frame++) {
        tile_spell_frame = frame;
        Mark_Time();
        if (frame == 14) {
            battle_units[unit].status = BATTLE_ACTIVE;
        }
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        Draw_Spell_Cast_Message(caster, spell);
        Create_Blank_Bitmap(45, 42, work_picture_buf);
        Copy_Bitmap(work_picture_buf, unit_figures_picture);
        /* rising in frames 7-13: 14-98 percent kept, 18-0 pixels down, clipped at the square's foot */
        if (frame > 6 && frame < 14) {
            Dissolve_Bitmap(work_picture_buf, (frame - 6) * 14);
            Set_Window(0, 0, SCREEN_WIDTH - 1, screen_y + 30);
            Set_Bitmap_Remap_Flag(work_picture_buf);
            Draw_Bitmap_Clipped(screen_x, screen_y + 21 - (frame - 6) * 3, work_picture_buf);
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
 * Call Lightning), with spell_sound and the message that caster (a battle unit or CASTER_WIZARD + the wizard)
 * cast Lightning Bolt; caster -1 (Call Lightning) shows none.
 */
void far Animate_Lightning_Bolt(int x, int y, int caster)
{
    int screen_x;
    int screen_y;
    int i;

    for (i = 0; i < 5; i++) {
        Draw_Combat_Screen();
        if (caster > -1) {
            Draw_Spell_Cast_Message(caster, SPELL_LIGHTNING_BOLT);
        }
        Show_Back_Page();
    }
    for (i = 0; i < 2; i++) {
        Set_Draw_To_Back_Page();
        Draw_Combat_Screen();
        if (caster > -1) {
            Draw_Spell_Cast_Message(caster, SPELL_LIGHTNING_BOLT);
        }
        Combat_Square_To_Screen(x, y, 4, 4, &screen_x, &screen_y);
        if (i == 0 && settings.sound_effects == 1) {
            Play_Music_Or_Sound(spell_sound);
        }
        Set_Picture_Frame(spell_animation, Roll_Die(4) - 1);    /* a random one of the 4 bolts */
        Draw_Clipped_Picture(screen_x, screen_y - 199, spell_animation);
        Show_Back_Page();
    }
    for (i = 0; i < 5; i++) {
        Draw_Combat_Screen();
        if (caster > -1) {
            Draw_Spell_Cast_Message(caster, SPELL_LIGHTNING_BOLT);
        }
        Show_Back_Page();
    }
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
}

/* Adds a Magic Vortex of owner (the casting side's wizard) on combat square (x, y). */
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
   screen, the move cursor on a square next to it that it may move to, else 3. */
void far Set_Vortex_Move_Cursor(int vortex)
{
    int x;
    int pointer_x;
    int pointer_y;
    int y;
    int offset;

    combat_mouse_region->cursor = CURSOR_NOT_ALLOWED;
    offset = 4;
    pointer_x = Get_Pointer_X() + offset;
    pointer_y = Get_Pointer_Y() + offset;
    active_tile_shown = 1;
    active_tile_x = vortexes[vortex].x;
    active_tile_y = vortexes[vortex].y;
    tile_cursor_frame = (tile_cursor_frame + 1) % 3;
    if (pointer_y < offset + 0xA8) {  /* above the combat panel */
        mouse_tile_shown = 0;
        x = Screen_To_Combat_Square_X(pointer_x, pointer_y);
        y = Screen_To_Combat_Square_Y(pointer_x, pointer_y);
        if ((vortexes[vortex].x != x || vortexes[vortex].y != y)
            && combat_map->flying_costs[y][x] != COST_IMPASSABLE
            && abs(x - vortexes[vortex].x) <= 1 && abs(y - vortexes[vortex].y) <= 1) {
            mouse_tile_shown = 1;
            mouse_tile_x = x;
            mouse_tile_y = y;
            combat_mouse_region->cursor = CURSOR_MOVE;
        }
    }
    combat_mouse_region->hotspot = 2;
    combat_mouse_region->x1 = 0;
    combat_mouse_region->y1 = 0;
    combat_mouse_region->x2 = SCREEN_WIDTH - 1;
    combat_mouse_region->y2 = SCREEN_HEIGHT - 1;
    Set_Mouse_Regions(1, combat_mouse_region);
}

/*
 * Lets the human player move their own Magic Vortex vortex one square more, unless in auto combat:
 * waits until they click a square next to it on the map and moves it there.
 * Changed in CP 1.60 (W730FIX): a Magic Vortex may enter the square of the city's central
 * structure.
 */
void far Player_Move_Vortex(int vortex)
{
    int x;
    int done;
    int input;
    int map_control;
    int pointer_x;
    int pointer_y;
    int y;

    if (vortexes[vortex].owner == PLAYER_HUMAN && auto_combat == 0) {
        Clear_Controls();
        map_control = Add_Grid_Control(0, 0, 1, 1, 319, 168, &pointer_x, &pointer_y, -1);
        done = 0;
        active_battle_unit = -1;
        while (!done) {
            Mark_Time();
            input = Get_Input();
            if (input == map_control) {
                x = Screen_To_Combat_Square_X(pointer_x + 4, pointer_y + 4);
                y = Screen_To_Combat_Square_Y(pointer_x + 4, pointer_y + 4);
                if ((vortexes[vortex].x != x || vortexes[vortex].y != y)
                    && combat_map->flying_costs[y][x] != COST_IMPASSABLE
                    && abs(x - vortexes[vortex].x) <= 1 && abs(y - vortexes[vortex].y) <= 1) {
                    Move_Vortex(vortex, x, y);
                    done = 1;
                }
            }
            if (!done) {
                Draw_Combat_Screen();
                Set_Vortex_Move_Cursor(vortex);
                Show_Back_Page();
                Wait_Ticks_After_Mark(2);
            }
        }
    }
}

/*
 * At the start of a combat turn moves each Magic Vortex 3 squares, each to a random square next to
 * it that is not by the one it just left, then lets the human player move their own one more.
 * Changed in CP 1.60 (W730FIX): a Magic Vortex may enter the square of the city's central
 * structure.
 */
void far Move_Vortexes(void)
{
    int i;
    int x;
    int step;
    int y;
    int vortex_x;
    int vortex_y;
    int tries;

    if (settings.sound_effects == 1) {
        Play_Music_Or_Sound(silent_sound);
        Mark_Space(world_data_space);
        spell_sound = Append_LBX_Entry_To_Space("soundfx", SOUND_VORTEX, world_data_space);
        Undo_Space_To_Mark(world_data_space);
    }
    for (i = 0; i < num_vortexes; i++) {
        for (step = 0; step < 3; step++) {
            vortex_x = vortexes[i].x;
            vortex_y = vortexes[i].y;
            x = vortex_x;
            y = vortex_y;
            tries = 0;
            /* not onto or beside the square it last left (on a turn's first step, unless the player
               moved it, the one it stands on, so diagonally), unless 50 tries find no such square */
            /* LATENT BUG: a Magic Vortex would step one square off the map's right or bottom edge.
               The bounds let x reach 21 and y 22, one past the map, and flying_costs is read
               before them; nothing sets it off, as x 21 reads the next row's x 0, always off the
               map (0xFF), and no vortex reaches the off-map bottom row, from which y 22 is rolled */
            while ((x == vortex_x && y == vortex_y) || combat_map->flying_costs[y][x] == COST_IMPASSABLE ||
                   x < 0 || x > 21 || y < 0 || y > 22 ||
                   (abs(x - vortexes[i].prev_x) + abs(y - vortexes[i].prev_y) <= 1 && tries < 50)) {
                tries++;
                x = vortex_x + Roll_Die(3) - 2;
                y = vortex_y + Roll_Die(3) - 2;
            }
            Move_Vortex(i, x, y);
        }
        vortexes[i].prev_x = vortexes[i].x;
        vortexes[i].prev_y = vortexes[i].y;
        Player_Move_Vortex(i);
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
    int damage[NUM_DAMAGE_KINDS];
    unsigned long enchantments;
    int old_x;
    int old_y;
    int i;

    old_x = vortexes[vortex].x;
    old_y = vortexes[vortex].y;
    active_tile_shown = 0;
    vortexes[vortex].prev_x = x;
    vortexes[vortex].prev_y = y;
    if (settings.sound_effects == 1) {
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
    if (x >= CITY_MIN_X && x <= CITY_MAX_X && y >= CITY_MIN_Y && y <= CITY_MAX_Y) {
        collateral_damage += 5;
    }
    vortexes[vortex].prev_x = old_x;
    vortexes[vortex].prev_y = old_y;
    vortexes[vortex].move_frame = 0;
    for (i = 0; i < num_battle_units; i++) {
        enchantments = unit_list[battle_units[i].unit_idx].enchantments |
            battle_units[i].combat_enchantments | battle_units[i].item_enchantments;
        if (battle_units[i].x == x && battle_units[i].y == y &&
            !(battle_units[i].immunities & ABILITY_MAGIC_IMMUNITY) &&
            !(enchantments & ENCHANTMENT_RIGHTEOUSNESS)) {
            damage[DAMAGE_NORMAL] = 5;
            damage[DAMAGE_RAISES_UNDEAD] = 0;
            damage[DAMAGE_IRREVERSIBLE] = 0;
            Apply_Battle_Unit_Damage(i, damage);
        }
        dist_x = abs(battle_units[i].x - x);
        dist_y = abs(battle_units[i].y - y);
        if (dist_x <= 1 && dist_y <= 1 && dist_x + dist_y != 0 && Roll_Die(3) == 1) {
            Roll_Spell_Damage(SPELL_LIGHTNING_BOLT, i, damage, 0);
            Apply_Battle_Unit_Damage(i, damage);
        }
    }
}

/*
 * Casts Call Chaos for caster (a battle unit or CASTER_WIZARD + the wizard): a random effect on each unit of
 * the caster's foes in play, each with its animation, starting a random 0-4 frames late, the
 * effects dealt halfway through; animate 0 is meant to deal them unseen. Returns nothing useful.
 */
int far Cast_Call_Chaos(int caster, int animate)
{
    int frame;
    int longest;
    int frames;
    int player;
    int screen_x;
    int screen_y;
    int effects[MAX_BATTLE_UNITS];
    int effect_animations[NUM_CHAOS_EFFECTS];
    int delays[MAX_BATTLE_UNITS];
    int unit_x[MAX_BATTLE_UNITS];
    int unit_y[MAX_BATTLE_UNITS];
    int i;

    player = caster > CASTER_WIZARD - 1 ? caster - CASTER_WIZARD : battle_units[caster].owner;
    longest = 0;
    if (animate == 0) {
        /* LATENT BUG: Call Chaos cast unseen would deal its foes whatever effects the stack held,
           not random ones. effects[] is passed to Apply_Call_Chaos before it is rolled; nothing
           sets it off, as every call of Apply_Combat_Spell passes animate 1. Fixed in CP 1.60
           (W737FIX). */
        Apply_Call_Chaos(player, effects);
        return 0;
    }
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner != player && battle_units[i].status == BATTLE_ACTIVE) {
            delays[i] = Roll_Die(5) - 1;
            unit_x[i] = battle_units[i].x;
            unit_y[i] = battle_units[i].y;
        } else {
            delays[i] = -1;     /* not affected */
        }
    }
    Draw_Combat_Background();
    Set_Draw_To_Back_Page();
    Draw_Combat_Screen();
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Save_Screen_Space_To_EMM();
    effect_animations[CHAOS_EFFECT_NONE] = Load_LBX_Entry_Into_Space("monster", 47, screen_space);
    effect_animations[CHAOS_EFFECT_HEALING] = Append_LBX_Entry_To_Space("specfx", 3, screen_space);
    effect_animations[CHAOS_EFFECT_CHAOS_CHANNELS] = Append_LBX_Entry_To_Space("specfx", 2, screen_space);
    effect_animations[CHAOS_EFFECT_WARP_CREATURE] = effect_animations[CHAOS_EFFECT_CHAOS_CHANNELS];
    effect_animations[CHAOS_EFFECT_FIRE_BOLT] = Append_LBX_Entry_To_Space("cmbtfx", 33, screen_space);
    effect_animations[CHAOS_EFFECT_WARP_LIGHTNING] = Append_LBX_Entry_To_Space("cmbtfx", 3, screen_space);
    effect_animations[CHAOS_EFFECT_DOOM_BOLT] = effect_animations[CHAOS_EFFECT_CHAOS_CHANNELS];
    effect_animations[CHAOS_EFFECT_DISINTEGRATE] = Append_LBX_Entry_To_Space("cmbtfx", 4, screen_space);
    for (i = 0; i < num_battle_units; i++) {
        effects[i] = Roll_Die(NUM_CHAOS_EFFECTS) - 1;
        frames = Get_Picture_Frame_Count(effect_animations[effects[i]]);
        if (frames > longest) {
            longest = frames;
        }
    }
    if (settings.sound_effects == 1) {
        Load_Combat_Spell_Sound(SPELL_CALL_CHAOS);
        if (spell_sound != -1) {
            Play_Music_Or_Sound(spell_sound);
        }
    }
    for (frame = 0; frame < longest + 4; frame++) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        if ((longest + 4) / 2 == frame) {
            /* the combat pictures the animations displaced come back while the effects are
               dealt; then the animations are loaded over them again */
            Restore_Screen_Space_From_EMM();
            Apply_Call_Chaos(player, effects);
            Set_Draw_To_Back_Page();
            Draw_Combat_Screen();
            Draw_Spell_Cast_Message(caster, SPELL_CALL_CHAOS);
            Save_Back_Page_To_Page_2();
            Save_Screen_Space_To_EMM();
            effect_animations[CHAOS_EFFECT_NONE] = Load_LBX_Entry_Into_Space("monster", 47, screen_space);
            effect_animations[CHAOS_EFFECT_HEALING] = Append_LBX_Entry_To_Space("specfx", 3, screen_space);
            effect_animations[CHAOS_EFFECT_CHAOS_CHANNELS] = Append_LBX_Entry_To_Space("specfx", 2, screen_space);
            effect_animations[CHAOS_EFFECT_WARP_CREATURE] = effect_animations[CHAOS_EFFECT_CHAOS_CHANNELS];
            effect_animations[CHAOS_EFFECT_FIRE_BOLT] = Append_LBX_Entry_To_Space("cmbtfx", 33, screen_space);
            effect_animations[CHAOS_EFFECT_WARP_LIGHTNING] = Append_LBX_Entry_To_Space("cmbtfx", 3, screen_space);
            effect_animations[CHAOS_EFFECT_DOOM_BOLT] = effect_animations[CHAOS_EFFECT_CHAOS_CHANNELS];
            effect_animations[CHAOS_EFFECT_DISINTEGRATE] = Append_LBX_Entry_To_Space("cmbtfx", 4, screen_space);
        }
        Restore_Back_Page_From_Page_2();
        for (i = 0; i < num_battle_units; i++) {
            if (delays[i] > -1) {
                Combat_Square_To_Screen(unit_x[i], unit_y[i], 4, 4, &screen_x, &screen_y);
                /* the large ones */
                if (effects[i] == CHAOS_EFFECT_CHAOS_CHANNELS || effects[i] == CHAOS_EFFECT_WARP_CREATURE ||
                    effects[i] == CHAOS_EFFECT_DOOM_BOLT) {
                    screen_x -= 28;
                    screen_y -= 30;
                } else {
                    screen_x -= 14;
                    screen_y -= 27;
                }
                if (frame - delays[i] < longest && frame - delays[i] >= 0 &&
                    Get_Picture_Frame_Count(effect_animations[effects[i]]) > frame - delays[i]) {
                    Set_Picture_Frame(effect_animations[effects[i]], frame - delays[i]);
                    Draw_Clipped_Picture(screen_x, screen_y, effect_animations[effects[i]]);
                }
            }
        }
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Restore_Screen_Space_From_EMM();
    Draw_Combat_Background();
    /* LATENT BUG: a caller that used Call Chaos's result would get a leftover value. The
       routine falls off the end with no return value, though it returns 0 above; its one
       caller, Cast_Spell_On_All_Units, ignores the result */
}

/*
 * Deals Call Chaos's effects to each unit in play that player does not own: effects[unit] is a
 * CHAOS_EFFECT_ constant.
 */
void far Apply_Call_Chaos(int player, int *effects)
{
    int damage[NUM_DAMAGE_KINDS];
    int result;
    int i;

    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].owner == player) continue;
        if (battle_units[i].status != BATTLE_ACTIVE) continue;
        switch (effects[i]) {
        case CHAOS_EFFECT_NONE:
            break;
        case CHAOS_EFFECT_HEALING:     /* Healing, not of a Death creature */
            if (battle_units[i].race != RACE_DEATH) {
                Heal_Battle_Unit(i, 5, 0);
            }
            break;
        /* BUG: a unit that Call Chaos warps, or gives Chaos Channels, goes on fighting as it was
           until the next combat turn begins, where the Warp Creature spell weakens its target at
           once. The bits are set here, but its stats are not calculated again. */
        case CHAOS_EFFECT_CHAOS_CHANNELS:
            if (Unit_Not_Fantastic_Or_Undead(battle_units[i].unit_idx)) {
                Apply_Chaos_Channels(battle_units[i].unit_idx);
            }
            break;
        case CHAOS_EFFECT_WARP_CREATURE:     /* Warp Creature: resist against Chaos at -1 */
            result = Roll_Resist(battle_units[i], -1, REALM_CHAOS);
            if (result > 0) {
                Apply_Warp_Creature(i);
            }
            break;
        case CHAOS_EFFECT_FIRE_BOLT:
            Roll_Spell_Damage(SPELL_FIRE_BOLT, i, damage, 15);    /* Fire Bolt of strength 15 */
            Apply_Battle_Unit_Damage(i, damage);
            break;
        case CHAOS_EFFECT_WARP_LIGHTNING:
            Roll_Spell_Damage(SPELL_WARP_LIGHTNING, i, damage, 0);
            Apply_Battle_Unit_Damage(i, damage);
            break;
        case CHAOS_EFFECT_DOOM_BOLT:
            Roll_Spell_Damage(SPELL_DOOM_BOLT, i, damage, 0);
            Apply_Battle_Unit_Damage(i, damage);
            break;
        case CHAOS_EFFECT_DISINTEGRATE:     /* Disintegrate: Chaos resistance under 10 */
            if (Battle_Unit_Resistance(battle_units[i], REALM_CHAOS) < 10) {
                damage[DAMAGE_NORMAL] = 0;
                damage[DAMAGE_RAISES_UNDEAD] = 0;
                damage[DAMAGE_IRREVERSIBLE] = 200;
            }
            /* BUG: a unit that resists Call Chaos's Disintegrate still takes damage: the hits an
               earlier unit took from this Call Chaos, or whatever the stack held. damage[] is set
               only below Chaos resistance 10, but is dealt either way. Fixed in CP 1.60 (W177FIX). */
            Apply_Battle_Unit_Damage(i, damage);
            break;
        }
    }
}
