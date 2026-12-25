/*
 * Whether a combat is over; how a unit's figures look under its banner, enchantments and spells such
 * as Invisibility; and the Auto Unit Information box.
 */
#include "GLOBALS.H"

/*
 * Decides whether the combat is over and returns its winner, or -1 while it goes on: the side with
 * units left in play, the defender after turn 50, or the human side when the computer's side Flees.
 * Changed in CP 1.60 (W759REV): a computer player may flee from the first combat turn on, not only
 * from the second.
 */
int far Check_Combat_End(void)
{
    int i;
    int attacker_units;
    int defender_units;

    attacker_units = 0;
    defender_units = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE) {
            /* a unit Confusion has turned to the enemy counts for the enemy */
            if (battle_units[i].owner == combat_attacker) {
                if (battle_units[i].confusion == CONFUSED_CHANGES_SIDE) {
                    defender_units++;
                } else {
                    attacker_units++;
                }
            } else if (battle_units[i].owner == combat_defender) {
                if (battle_units[i].confusion == CONFUSED_CHANGES_SIDE) {
                    attacker_units++;
                } else {
                    defender_units++;
                }
            }
        }
    }
    if (attacker_units == 0) {
        return combat_defender;
    }
    if (defender_units == 0) {
        return combat_attacker;
    }
    if (combat_turn > 50) {
        return combat_defender;
    }
    if (computer_side != PLAYER_NEUTRAL && wizard_city_combat == 0 && combat_turn > 1 &&
        Computer_Should_Flee_Combat(computer_side) == 1) {
        for (i = 0; i < num_battle_units; i++) {
            if (battle_units[i].owner == computer_side) {
                battle_units[i].action = ACTION_FLEE;
                if (battle_units[i].status == BATTLE_ACTIVE) {
                    battle_units[i].status = BATTLE_FLED;
                }
            }
        }
        opponent_fled = 1;
        return human_side;
    }
    return -1;
}

/* Recolors the figure picture in work_picture_buf to the player's banner: its colors 0xD6-0xDA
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

/* Highlights the figure picture in work_picture_buf (color 1 becomes 0xC6) when the battle unit
   it shows is the one under the mouse. */
void far Highlight_Mouse_Battle_Unit(int unit)
{
    if (mouse_battle_unit == unit) {
        Replace_Bitmap_Color(work_picture_buf, 1, 0xC6);
    }
}

/*
 * Applies a battle unit's picture_effect to its figure picture in work_picture_buf. Each effect but
 * PICTURE_EFFECT_NONE also clears remap color 0xE8.
 */
void far Apply_Picture_Effect(int effect)
{
    Set_Bitmap_Remap_Flag(work_picture_buf);
    switch (effect) {
    case PICTURE_EFFECT_GRAY:
        Clear_Bitmap_Color_Range(work_picture_buf, 0xE8, 0xE8);
        Grayscale_Bitmap(work_picture_buf, 1);
        break;
    case PICTURE_EFFECT_UNUSED_TINT:
        Clear_Bitmap_Color_Range(work_picture_buf, 0xE8, 0xE8);
        Tint_Bitmap(work_picture_buf, 0x68);
        break;
    case PICTURE_EFFECT_WARPED:
        Clear_Bitmap_Color_Range(work_picture_buf, 0xE8, 0xE8);
        Tint_Bitmap(work_picture_buf, 0x28);
        break;
    case PICTURE_EFFECT_SILHOUETTE:
        Clear_Bitmap_Color_Range(work_picture_buf, 0xE8, 0xE8);
        Silhouette_Bitmap(work_picture_buf, 0xE9);
        break;
    case PICTURE_EFFECT_HIDDEN:
        Clear_Bitmap_Color_Range(work_picture_buf, 1, 0xE4);
        Clear_Bitmap_Color_Range(work_picture_buf, 0xE8, 0xE8);
        break;
    }
}

/* Sets the battle unit's enchantment_outline to the realm_glow_colors row (a GLOW_ constant) of the first
   of its unit enchantments, or Haste, in a fixed order; GLOW_NONE if it has none or is invisible. */
void far Set_Enchantment_Outline(int unit)
{
    unsigned long flags;
    int combat_spells;
    int outline;

    outline = GLOW_NONE;
    flags = battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
    combat_spells = battle_units[unit].combat_spells;
    /* Invisibility, as an enchantment or an ability, shows no outline */
    if ((flags & ENCHANTMENT_INVISIBILITY) != 0 || (battle_units[unit].abilities & ABILITY_INVISIBILITY) != 0) {
        flags = 0;
        combat_spells = 0;
    }
    if (flags != 0 || combat_spells != 0) {
        if ((flags & ENCHANTMENT_REGENERATION) != 0) {
            outline = GLOW_NATURE;
        } else if ((flags & ENCHANTMENT_RESIST_MAGIC) != 0) {
            outline = GLOW_SORCERY;
        } else if ((flags & ENCHANTMENT_RIGHTEOUSNESS) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_PLANAR_TRAVEL) != 0) {
            outline = GLOW_LIFE;
        } else if ((combat_spells & COMBAT_SPELL_HASTE) != 0) {
            outline = GLOW_SORCERY;
        } else if ((flags & ENCHANTMENT_BLACK_CHANNELS) != 0) {
            outline = GLOW_DEATH;
        } else if ((flags & ENCHANTMENT_LIONHEART) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_IRON_SKIN) != 0) {
            outline = GLOW_NATURE;
        } else if ((flags & ENCHANTMENT_MAGIC_IMMUNITY) != 0) {
            outline = GLOW_SORCERY;
        } else if ((flags & ENCHANTMENT_WIND_WALKING) != 0) {
            outline = GLOW_SORCERY;
        } else if ((flags & ENCHANTMENT_ELEMENTAL_ARMOR) != 0) {
            outline = GLOW_NATURE;
        } else if ((flags & ENCHANTMENT_TRUE_SIGHT) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_INVULNERABILITY) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_PATH_FINDING) != 0) {
            outline = GLOW_NATURE;
        } else if ((flags & ENCHANTMENT_FLIGHT) != 0) {
            outline = GLOW_SORCERY;
        } else if ((flags & ENCHANTMENT_ELDRITCH_WEAPON) != 0) {
            outline = GLOW_CHAOS;
        } else if ((flags & ENCHANTMENT_WRAITH_FORM) != 0) {
            outline = GLOW_DEATH;
        } else if ((flags & ENCHANTMENT_GIANT_STRENGTH) != 0) {
            outline = GLOW_NATURE;
        } else if ((flags & ENCHANTMENT_IMMOLATION) != 0) {
            outline = GLOW_CHAOS;
        } else if ((flags & ENCHANTMENT_GUARDIAN_WIND) != 0) {
            outline = GLOW_SORCERY;
        } else if ((flags & ENCHANTMENT_SPELL_LOCK) != 0) {
            outline = GLOW_SORCERY;
        } else if ((flags & ENCHANTMENT_HEROISM) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_BERSERK) != 0) {
            outline = GLOW_DEATH;
        } else if ((flags & ENCHANTMENT_HOLY_ARMOR) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_WATER_WALKING) != 0) {
            outline = GLOW_NATURE;
        } else if ((flags & ENCHANTMENT_ENDURANCE) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_CLOAK_OF_FEAR) != 0) {
            outline = GLOW_DEATH;
        } else if ((flags & ENCHANTMENT_STONE_SKIN) != 0) {
            outline = GLOW_NATURE;
        } else if ((flags & ENCHANTMENT_FLAME_BLADE) != 0) {
            outline = GLOW_CHAOS;
        } else if ((flags & ENCHANTMENT_BLESS) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_HOLY_WEAPON) != 0) {
            outline = GLOW_LIFE;
        } else if ((flags & ENCHANTMENT_RESIST_ELEMENTS) != 0) {
            outline = GLOW_NATURE;
        }
    }
    battle_units[unit].enchantment_outline = outline;
}

/* Outlines the figure picture in work_picture_buf in the shimmering glow of a realm's colors at
   glow_step; realm is a realm_glow_colors row, as a battle unit's enchantment_outline gives it, and
   -1 for none. */
void far Add_Enchantment_Outline(int realm)
{
    if (realm != GLOW_NONE) {
        Outline_Bitmap_Skip_Remaps(work_picture_buf, 0xFF);
        Replace_Bitmap_Color_Scattered(work_picture_buf, 0xFF, realm_glow_colors[realm][glow_step]);
    }
}

/* Sets attacker_sees_invisible or defender_sees_invisible when a unit of that side still in play has
   Illusions Immunity, which lets it see invisible units. */
void far Set_Sees_Invisible(void)
{
    int i;

    attacker_sees_invisible = 0;
    defender_sees_invisible = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE) {
            if (battle_units[i].owner == combat_attacker) {
                if ((battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY) != 0) {
                    attacker_sees_invisible = 1;
                }
            } else if (battle_units[i].owner == combat_defender) {
                if ((battle_units[i].immunities & ABILITY_ILLUSIONS_IMMUNITY) != 0) {
                    defender_sees_invisible = 1;
                }
            }
        }
    }
}

/* Sets an invisible battle unit's picture_effect: PICTURE_EFFECT_SILHOUETTE when the human player owns it, the
   other side sees invisible units or an enemy unit stands next to it; else PICTURE_EFFECT_HIDDEN. */
void far Set_Invisibility_Effect(int unit)
{
    int i;
    unsigned long enchantments;
    int owner;
    int distance;
    int seen;

    owner = battle_units[unit].owner;
    /* BUG: a hero made invisible by an item is drawn in full, an enemy one not hidden, though
       attacks on it treat it as invisible. enchantments leaves out the battle unit's
       item_enchantments, where Apply_Item_Enchantments puts the item's Invisibility. */
    enchantments = battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
    seen = 1;
    /* Invisibility, as an enchantment or an ability */
    if ((enchantments & ENCHANTMENT_INVISIBILITY) != 0 || (battle_units[unit].abilities & ABILITY_INVISIBILITY) != 0) {
        seen = 0;
        if (owner == combat_defender && attacker_sees_invisible == 1) {
            seen = 1;
            battle_units[unit].picture_effect = PICTURE_EFFECT_SILHOUETTE;
        }
        if (owner == combat_attacker && defender_sees_invisible == 1) {
            seen = 1;
            battle_units[unit].picture_effect = PICTURE_EFFECT_SILHOUETTE;
        }
        if (owner == human_side) {
            seen = 1;
            battle_units[unit].picture_effect = PICTURE_EFFECT_SILHOUETTE;
        }
        if (seen == 0) {
            battle_units[unit].picture_effect = PICTURE_EFFECT_HIDDEN;
            for (i = 0; i < num_battle_units; i++) {
                if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner != owner) {
                    distance = Battle_Unit_Distance(unit, i);
                    if (distance < 2) {
                        seen = 1;
                        battle_units[unit].picture_effect = PICTURE_EFFECT_SILHOUETTE;
                    }
                }
            }
        }
    }
}

/* Sets the battle unit's picture_effect for Black Sleep or Warp Creature, and returns the
   combat_spell_pictures index of its first combat spell shown over it, or -1: Vertigo, Confusion,
   Whirlwind, Mind Storm, Shatter, Weakness, Mind Twist, or Web while it holds. */
int far Set_Combat_Spell_Effect(int unit)
{
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_BLACK_SLEEP) != 0) {
        battle_units[unit].picture_effect = PICTURE_EFFECT_GRAY;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_WARP_MELEE) != 0 ||
        (battle_units[unit].combat_spells & COMBAT_SPELL_WARP_DEFENSE) != 0 ||
        (battle_units[unit].combat_spells & COMBAT_SPELL_WARP_RESISTANCE) != 0) {
        battle_units[unit].picture_effect = PICTURE_EFFECT_WARPED;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_VERTIGO) != 0) {
        return SPELL_PICTURE_VERTIGO;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_CONFUSION) != 0) {
        return SPELL_PICTURE_CONFUSION;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_WHIRLWIND) != 0) {
        return SPELL_PICTURE_WHIRLWIND;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_MIND_STORM) != 0) {
        return SPELL_PICTURE_MIND_STORM;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_SHATTER) != 0) {
        return SPELL_PICTURE_SHATTER;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_WEAKNESS) != 0) {
        return SPELL_PICTURE_WEAKNESS;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_MIND_TWIST) != 0) {
        return SPELL_PICTURE_MIND_TWIST;
    }
    if ((battle_units[unit].combat_spells & COMBAT_SPELL_WEB) != 0 && battle_units[unit].web_hit_points > 0) {
        return SPELL_PICTURE_WEB;
    }
    return SPELL_PICTURE_NONE;
}

/* Sets a battle unit's always_animated (a unit of ABILITY_FLYING_ANIMATION while it flies, a Great
   Wyrm or a Fire Elemental) and animated_moving (a unit of ABILITY_FLYING_ANIMATION shows that
   animation, not walking, as it moves). */
void far Set_Battle_Unit_Animation(int unit)
{
    int animated_moving;
    int always_animated;

    animated_moving = 0;
    always_animated = 0;
    if ((battle_units[unit].immunities & ABILITY_FLYING_ANIMATION) != 0) {
        animated_moving = 1;
        always_animated = Battle_Unit_Has_Flying_Movement(unit, 0);
    }
    /* the units of Great Wyrm and Fire Elemental */
    if (unit_list[battle_units[unit].unit_idx].unit_type == spell_data[SPELL_GREAT_WYRM].effect.w ||
        unit_list[battle_units[unit].unit_idx].unit_type == spell_data[SPELL_FIRE_ELEMENTAL].effect.w) {
        always_animated = 1;
    }
    battle_units[unit].always_animated = always_animated;
    battle_units[unit].animated_moving = animated_moving;
}

/* Returns the battle unit's Melee icon (a STAT_ICON_ constant), as
   Get_Melee_Icon picks it from its weapon_quality, or -1 if it has no melee attack. */
int far Battle_Unit_Melee_Icon(int unit)
{
    int weapon_quality;
    int icon;

    icon = -1;
    if (battle_units[unit].melee > 0) {
        weapon_quality = battle_units[unit].weapon_quality;
        if (weapon_quality > QUALITY_NORMAL) {
            switch (weapon_quality) {
            case QUALITY_MAGIC:
                icon = STAT_ICON_MAGIC_WEAPON;
                break;
            case QUALITY_MITHRIL:
                icon = STAT_ICON_MITHRIL;
                break;
            case QUALITY_ADAMANTIUM:
                icon = STAT_ICON_ADAMANTIUM;
                break;
            default:
                icon = STAT_ICON_MELEE;
                break;
            }
        } else {
            icon = STAT_ICON_MELEE;
        }
    }
    return icon;
}

/* Returns the battle unit's Range icon (a STAT_ICON_ constant), as
   Get_Range_Icon picks it (1 magical, 6 rocks or bullets, 5 arrows), or -1 unless its
   ranged_attack_type is of the rocks, missile or magic kind.
   Changed in CP 1.60 (W696FEAT): Thrown and Breath attacks get their icons too, so their strength
   shows, and an unlisted ranged attack type gets none. */
int far Battle_Unit_Range_Icon(int unit)
{
    int icon;
    int ranged_attack_type;

    icon = -1;
    ranged_attack_type = battle_units[unit].ranged_attack_type;
    if (ranged_attack_type != RANGED_NONE &&
        (ranged_attack_type / 10 == RANGED_KIND_ROCKS || ranged_attack_type / 10 == RANGED_KIND_MISSILES
            || ranged_attack_type / 10 == RANGED_KIND_MAGIC)) {
        /* Get_Range_Icon's switch: its Thrown, breath and gaze cases never get past the test above */
        switch (ranged_attack_type) {
        case RANGED_THROWN:
            icon = STAT_ICON_THROWN;
            break;
        case RANGED_LIGHTNING:
        case RANGED_FIREBALL:
        case RANGED_ILLUSION:
        case RANGED_DEATH_BOLT:
        case RANGED_ICE_BOLT:
        case RANGED_HOLY:
        case RANGED_DARK_ELF:
        case RANGED_SPRITE:
        case RANGED_NATURE:
            icon = STAT_ICON_MAGICAL;
            break;
        case RANGED_FIRE_BREATH:
        case RANGED_LIGHTNING_BREATH:
        case RANGED_STONING_GAZE:
            icon = STAT_ICON_BREATH;
            break;
        case RANGED_ROCK:
        case RANGED_CANNON:
        case RANGED_SLING:
        case RANGED_MISSILE_22:
            icon = STAT_ICON_ROCK;
            break;
        default:
            icon = STAT_ICON_BOW;
            break;
        }
    }
    return icon;
}

/*
 * Draws the Auto Unit Information box for the battle unit under the mouse (none if it is -1 or not
 * a unit): its name, Melee, Range, moves and how it moves, Hits, Defense, Resistance, mana or Ammo,
 * and one experience icon per level past 0, 3 or 6.
 * Changed in CP 1.60 (W110FEAT): a unit with both mana and Ammo shows both, not its mana alone.
 * Changed in CP 1.60 (W693FEAT): the box also shows the unit's melee and ranged To Hit and its To
 * Block bonuses.
 */
void far Draw_Auto_Unit_Information(void)
{
    int left;
    int top;
    int idx;            /* the hero slot, then an icon, then the level the icons start from */
    int owner;
    int unit_type;
    int unit_idx;
    int level_icon;
    int move_kind;
    int i;
    int right;
    int bottom;
    int value;
    char colors[2];
    int defense;
    int resistance;

    if (mouse_battle_unit == -1) {
        return;
    }
    if (mouse_battle_unit >= MAX_BATTLE_UNITS) {
        return;
    }
    left = 250;
    top = 4;
    right = 318;
    bottom = 43;
    Draw_Rectangle_Effect(left, top, right, bottom, RECTANGLE_REMAP, 8);
    VGA_Draw_Line(left, top, left, bottom, 0xE6);
    VGA_Draw_Line(left, top, right - 1, top, 0xE6);
    VGA_Draw_Line(right, top, right, bottom, 0xED);
    VGA_Draw_Line(left + 1, bottom, right, bottom, 0xED);
    colors[0] = 0xB6;
    colors[1] = 0xB1;
    Set_Font_Colors(0, colors);
    Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Background_Color(0xB6);
    Set_Text_Shadow_Color(2);
    unit_idx = battle_units[mouse_battle_unit].unit_idx;
    owner = unit_list[unit_idx].owner;
    idx = unit_list[unit_idx].hero_idx;
    unit_type = unit_list[unit_idx].unit_type;
    if (idx != -1) {
        strcpy(text_buf, wizard_records[owner].heroes[idx].name);
    } else {
        strcpy(text_buf, unit_types[unit_type].name);
    }
    Draw_String_Centered(left + (right - left) / 2, top + 2, text_buf);
    idx = Battle_Unit_Melee_Icon(mouse_battle_unit);
    if (idx != -1) {
        value = battle_units[mouse_battle_unit].melee;
        Draw_Number_Right(left + 9, top + 10, value);
        Draw_Picture(left + 11, top + 8, combat_stat_icons[idx]);
    }
    idx = Battle_Unit_Range_Icon(mouse_battle_unit);
    if (idx != -1) {
        value = battle_units[mouse_battle_unit].range;
        Draw_Number_Right(left + 9, top + 17, value);
        Draw_Picture(left + 11, top + 15, combat_stat_icons[idx]);
    }
    if (battle_units[mouse_battle_unit].moves != 0) {
        Draw_Half_Moves(left + 9, top + 24, battle_units[mouse_battle_unit].moves, ALIGN_RIGHT);
    } else {
        Draw_Number_Right(left + 9, top + 24, battle_units[mouse_battle_unit].moves);
    }
    /* the walking, flying or sailing/swimming icon */
    move_kind = Get_Move_Kind(mouse_battle_unit);
    idx = STAT_ICON_WALKING;
    if (move_kind == MOVE_KIND_FLYING) {
        idx = STAT_ICON_FLYING;
    }
    if (move_kind == MOVE_KIND_SAILING || move_kind == MOVE_KIND_SWIMMING) {
        idx = STAT_ICON_SWIMMING;
    }
    Draw_Picture(left + 11, top + 22, combat_stat_icons[idx]);
    Draw_String(left + 3, top + 32, "Hits");
    Draw_Rectangle_Effect(left + 19, top + 34, left + 38, top + 34, RECTANGLE_DARKEN);
    VGA_Draw_Line(left + 19, top + 35, left + 38, top + 35, 1);
    Draw_Damage_Bar(mouse_battle_unit, left + 19, top + 34);
    defense = battle_units[mouse_battle_unit].defense;
    Draw_Number_Right(left + 48, top + 10, defense);
    Draw_Picture(left + 50, top + 8, combat_stat_icons[STAT_ICON_DEFENSE]);
    resistance = battle_units[mouse_battle_unit].resistance;
    Draw_Number_Right(left + 48, top + 17, resistance);
    Draw_Picture(left + 50, top + 15, combat_stat_icons[STAT_ICON_RESISTANCE]);
    if (battle_units[mouse_battle_unit].mana > 0) {
        Draw_Number_Right(left + 48, top + 24, battle_units[mouse_battle_unit].mana);
        Draw_String(left + 51, top + 24, "mp");
    } else if (battle_units[mouse_battle_unit].ammo > 0) {
        Draw_Number_Right(left + 48, top + 24, battle_units[mouse_battle_unit].ammo);
        Draw_String(left + 51, top + 24, "ammo");
    }
    if (unit_list[unit_idx].level > 0) {
        if (unit_list[unit_idx].level > 6) {
            level_icon = combat_stat_icons[STAT_ICON_RED_MEDAL];
            idx = 6;
        } else if (unit_list[unit_idx].level > 3) {
            level_icon = combat_stat_icons[STAT_ICON_GOLD_MEDAL];
            idx = 3;
        } else {
            level_icon = combat_stat_icons[STAT_ICON_WHITE_MEDAL];
            idx = 0;
        }
        for (i = 0, value = idx; value < unit_list[unit_idx].level; i++, value++) {
            Draw_Picture(left + i * 5 + 48, top + 33, level_icon);
        }
    }
}
