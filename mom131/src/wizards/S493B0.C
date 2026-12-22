/* The overland main screen's panels: the gold and mana totals, the group's units with their
 * glow, health and levels, their Moves, and whether they can change planes.
 * Step_Unit_Glow advances the enchanted units' outline glow one frame every second call.
 * Group_At_Astral_Gate checks whether the group stands in a city under the human player's Astral Gate.
 * Selected_Units_Moves sets and returns group_moves, the Moves the group's selected units have left.
 * Update_Group_Moves sets and returns group_moves for the whole group, giving units out of Moves half a move if a Wind Walking unit has Moves left.
 * Find_City_At finds the city at a square of a plane, or returns -1.
 * Planar_Seal_In_Effect checks whether any wizard has Planar Seal in effect.
 */
#include "MOM.H"
int group_moves;	/* in half moves; the lowest of the group's units, with exceptions */
char g_C090[2];
int weapon_icon_frame = 0;	/* 0-3 */
int glow_step = 0;	/* 0-7, column of realm_glow_colors */
int glow_delay = 0;	/* 0-1; glow_step advances when it wraps to 0 */
/* by realm: 0 Chaos, 1 Death, 2 Life, 3 Nature, 4 Sorcery; 8 steps of 8 palette colors */
unsigned char realm_glow_colors[5][8][8] = {{"-,+*)*+,", ",+*)*+,-", "+*)*+,-,", "*)*+,-,+", ")*+,-,+*", "*+,-,+*)", "+,-,+*)*", ",-,+*)*+"}, {"$#\"! !\"#", "#\"! !\"#$", "\"! !\"#$#", "! !\"#$#\"", " !\"#$#\"!", "!\"#$#\"! ", "\"#$#\"! !", "#$#\"! !\""}, {{11, 12, 13, 14, 15, 14, 13, 12}, {12, 13, 14, 15, 14, 13, 12, 11}, {13, 14, 15, 14, 13, 12, 11, 12}, {14, 15, 14, 13, 12, 11, 12, 13}, {15, 14, 13, 12, 11, 12, 13, 14}, {14, 13, 12, 11, 12, 13, 14, 15}, {13, 12, 11, 12, 13, 14, 15, 14}, {12, 11, 12, 13, 14, 15, 14, 13}}, {"DCBA@ABC", "CBA@ABCD", "BA@ABCDC", "A@ABCDCB", "@ABCDCBA", "ABCDCBA@", "BCDCBA@A", "CDCBA@AB"}, {"dcba`abc", "cba`abcd", "ba`abcdc", "a`abcdcb", "`abcdcba", "abcdcba`", "bcdcba`a", "cdcba`ab"}};
/* Draws the human player's gold (GP) and mana (MP) on the main screen, in font style 0
 * instead of 1 when either has five digits. */
void far Draw_Gold_And_Mana(void)
{
    Set_Text_Shadow_Color(0);
    if (wizard_records[human_player].gold > 9999 || wizard_records[human_player].mana > 9999)
        Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    else
        Set_Font_Style_Shadow_Down(1, 0, 0, 0);
    Set_Text_Background_Color(8);
    Draw_Number_Right(0x109, 0x44, wizard_records[human_player].gold);
    Draw_Number_Right(0x12f, 0x44, wizard_records[human_player].mana);
    Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    Draw_String(0x10c, 0x44, "GP");
    Draw_String(0x132, 0x44, "MP");
    Set_Text_Shadow_Color(0);
}

/* Draws the whole overland main screen: the map view of plane, scrolled as Scroll_And_Draw_Map_View does,
 * the minimap, the group's units and orders or else the income and Next Turn panels, the gold and mana,
 * the shown path, the menu bar and the Moves. */
void far Draw_Main_Screen(int *view_x, int *view_y, int plane, int target_x, int target_y, int player)
{
    Reset_Map_Draw();
    Set_Minimap_Size(58, 30);
    Scroll_And_Draw_Map_View(0, 20, 12, 10, view_x, view_y, plane, target_x, target_y, player);
    Draw_Picture(0, 0, main_screen_background_picture);
    Draw_Minimap(251, 21, 58, 30);
    /* the Next Turn panel's help and the income panel's Gold, Food and Mana help, until they are drawn */
    help_regions[11].help_entry = -1;
    help_regions[15].help_entry = -1;
    help_regions[16].help_entry = -1;
    help_regions[24].help_entry = -1;
    if (num_cur_group_units > 0) {
        Draw_Group_Units(group_grid_left, group_grid_top);
        Draw_Group_Order_Buttons();
    } else {
        Draw_Income_Panel();
        Draw_Disabled_Order_Buttons();
        Draw_Next_Turn_Panel();
    }
    Draw_Gold_And_Mana();
    if (path_shown == 1)
        Draw_Path_Markers(num_path_steps, path_x, path_y);
    Draw_Menu_Bar_Buttons();
    Draw_Selected_Units_Moves();
}

/* Outlines unit_picture_buf, the unit's figure, in the glow of its first unit spell in the order
 * below, in that spell's realm's colors at glow_step; an invisible unit gets no glow. */
void far Add_Unit_Spell_Glow(int unit)
{
    unsigned long enchantments;
    int realm;	/* -1 none, else as realm_glow_colors */

    enchantments = unit_list[unit].enchantments;
    realm = -1;
    if (Unit_Has_Invisibility(unit) == 1)
        enchantments = 0;
    if (enchantments != 0) {
        if (enchantments & 0x40L)                   /* Regeneration */
            realm = 3;
        else if (enchantments & 0x40000L)           /* Resist Magic */
            realm = 4;
        else if (enchantments & 0x40000000L)        /* Righteousness */
            realm = 2;
        else if (enchantments & 0x10000000L)        /* Planar Travel */
            realm = 2;
        else if (enchantments & 0x10L)              /* Black Channels */
            realm = 1;
        else if (enchantments & 0x4000000L)         /* Lionheart */
            realm = 2;
        else if (enchantments & 0x1000L)            /* Iron Skin */
            realm = 3;
        else if (enchantments & 0x80000L)           /* Magic Immunity */
            realm = 4;
        else if (enchantments & 0x10000L)           /* Wind Walking */
            realm = 4;
        else if (enchantments & 0x400L)             /* Elemental Armor */
            realm = 3;
        else if (enchantments & 0x400000L)          /* True Sight */
            realm = 2;
        else if (enchantments & 0x80000000L)        /* Invulnerability */
            realm = 2;
        else if (enchantments & 0x80L)              /* Path Finding */
            realm = 3;
        else if (enchantments & 0x20000L)           /* Flight */
            realm = 4;
        else if (enchantments & 0x200000L)          /* Eldritch Weapon */
            realm = 0;
        else if (enchantments & 0x20L)              /* Wraith Form */
            realm = 1;
        else if (enchantments & 0x8000000L)         /* Giant Strength */
            realm = 3;
        else if (enchantments & 0x1L)               /* Immolation */
            realm = 0;
        else if (enchantments & 0x2L)               /* Guardian Wind */
            realm = 4;
        else if (enchantments & 0x4000L)            /* Spell Lock */
            realm = 4;
        else if (enchantments & 0x1000000L)         /* Heroism */
            realm = 2;
        else if (enchantments & 0x4L)               /* Berserk */
            realm = 1;
        else if (enchantments & 0x20000000L)        /* Holy Armor */
            realm = 2;
        else if (enchantments & 0x100L)             /* Water Walking */
            realm = 3;
        else if (enchantments & 0x2000L)            /* Endurance */
            realm = 2;
        else if (enchantments & 0x8L)               /* Cloak of Fear */
            realm = 1;
        else if (enchantments & 0x800L)             /* Stone Skin */
            realm = 3;
        else if (enchantments & 0x100000L)          /* Flame Blade */
            realm = 0;
        else if (enchantments & 0x2000000L)         /* Bless */
            realm = 2;
        else if (enchantments & 0x800000L)          /* Holy Weapon */
            realm = 2;
        else if (enchantments & 0x200L)             /* Resist Elements */
            realm = 3;
    }
    if (realm != -1) {
        Outline_Bitmap_Skip_Remaps(unit_picture_buf, 0xFF);
        Replace_Bitmap_Color_Scattered(unit_picture_buf, 0xFF, realm_glow_colors[realm][glow_step]);
        return;	/* needless, but the original's bytes have its jump */
    }
}

/* Advances the enchanted units' outline glow, glow_step, one frame every second call. */
void far Step_Unit_Glow(void)
{
    glow_delay = glow_delay + 1;	/* not ++, here or below: that compiles to other bytes */
    if (glow_delay > 1)
        glow_delay = 0;
    if (glow_delay < 1) {
        glow_step = glow_step + 1;
        if (glow_step > 7)
            glow_step = 0;
    }
}

/* Draws a unit at x, y: its owner's banner square, unless mode is 0, then Draw_Unit_Picture's picture.
 * mode: 0 unselected and 1 selected in the group panel (1 also the human player's in a list or
 * city), 2 on the map, 3 another wizard's in a list. */
void far Draw_Unit_With_Banner(int x, int y, int unit, int mode)
{
    int owner, banner;
    switch (mode) {
    case 0:
        break;
    case 1:
    default:
        owner = unit_list[unit].owner;
        if (owner > -1) {
            if (owner == 5) {	/* the neutral player */
                banner = 5;
                wizard_records[owner].banner = 5;
            } else {
                banner = wizard_records[owner].banner;
            }
            Draw_Picture(x, y, unit_banner_pictures[banner]);
        }
        break;
    }
    Draw_Unit_Picture(x, y, unit, mode);
}

/* Draws a unit's picture at x, y in its owner's banner colors: invisible ones outlined, the human
 * player's patrolling ones grey, with its spell glow; modes 0 and 1 (as Draw_Unit_With_Banner) add the human
 * player's order letter: B build road, P purify, G go to (B if building a road), C casting. */
void far Draw_Unit_Picture(int x, int y, int unit, int mode)
{
    int owner, banner, unit_type;
    char colors[2];
    int i;

    unit_type = unit_list[unit].unit_type;
    Set_Picture_Frame(unit_types[unit_type].picture, 0);
    switch (mode) {
    case 0:
        Set_Picture_Frame(unit_types[unit_type].picture, 1);
        Draw_Picture_To_Bitmap(unit_types[unit_type].picture, unit_picture_buf);
        owner = unit_list[unit].owner;
        if (owner == 5)
            banner = 5;
        else
            banner = wizard_records[owner].banner;
        for (i = 0; i < 5; i++)
            Replace_Bitmap_Color(unit_picture_buf, i + 0xd6, banner_colors[banner][i]);
        break;
    case 1:
    default:
        Set_Picture_Frame(unit_types[unit_type].picture, 1);
        owner = unit_list[unit].owner;
        if (owner == 5)
            banner = 5;
        else
            banner = wizard_records[owner].banner;
        Draw_Picture_To_Bitmap(unit_types[unit_type].picture, unit_picture_buf);
        for (i = 0; i < 5; i++)
            Replace_Bitmap_Color(unit_picture_buf, i + 0xd6, banner_colors[banner][i]);
        break;
    }
    if (mode == 1 || mode == 0 || mode == 2 || mode == 3) {
        if (Unit_Has_Invisibility(unit) == 1) {
            Silhouette_Bitmap(unit_picture_buf, 0xe9);
            Outline_Bitmap(unit_picture_buf, 1);
        }
        if (mode != 3 && unit_list[unit].order == 1 && Unit_Has_Invisibility(unit) == 0 && owner == human_player)
            Greyscale_Bitmap(unit_picture_buf, 1);	/* patrolling */
        Add_Unit_Spell_Glow(unit);
    } else {
    }	/* empty, but the original's bytes have its jump */
    Set_Bitmap_Remap_Flag(unit_picture_buf);
    Draw_Bitmap(x + 1, y + 1, unit_picture_buf);
    if (owner == human_player && (mode == 1 || mode == 0)) {
        colors[0] = 10;
        colors[1] = 15;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(4);
        Set_Font_Style_Shadow_Down(0, 0xf, 0, 0);
        switch (unit_list[unit].order) {
        case 2:	/* build road */
            Draw_String(x + 2, y + 2, "B");
            break;
        case 8:	/* purify */
            Draw_String(x + 2, y + 2, "P");
            break;
        case 3:	/* go to */
            Draw_String(x + 2, y + 2, unit_list[unit].road_turns_left != -1 ? "B" : "G");
            return;
        case 6:	/* casting */
        case 7:
            Draw_String(x + 4, y + 5, "C");
            break;
        }
    }
}

/* Draws over a unit's picture at x, y: when damaged, a bar of the hit points it has left, in one of
 * three colours by how many; its level's pips; its Magic, Mithril or Adamantium Weapon icon. */
void far Draw_Unit_Damage_Level_Weapon(int x, int y, int unit)
{
    int bar_color, unit_type, level, pip_x, pip_y, weapon_x, weapon_y, max_hit_points, hit_points, bar_len, pip, first_level, weapon;
    int picture;

    unit_type = unit_list[unit].unit_type;
    max_hit_points = Unit_Hit_Points(unit) * unit_types[unit_type].figures;
    hit_points = max_hit_points - unit_list[unit].damage;
    if (hit_points != max_hit_points && hit_points > 0) {
        bar_len = hit_points * 10 / max_hit_points - 1;
        if (bar_len >= 6)
            bar_color = 0xD9;
        else if (bar_len >= 3)
            bar_color = 0xD3;
        else
            bar_color = 0xCA;
        VGA_Draw_Line(x + 5, y + 0x13, x + bar_len + 5, y + 0x13, bar_color);
    }
    if (unit_list[unit].level > 0) {
        /* one pip a level, in the colour of its group of three */
        if (unit_list[unit].level > 6) {
            picture = high_level_pip_picture;
            first_level = 6;
        } else if (unit_list[unit].level > 3) {
            picture = mid_level_pip_picture;
            first_level = 3;
        } else {
            picture = low_level_pip_picture;
            first_level = 0;
        }
        for (pip = 0, level = first_level; level < unit_list[unit].level; pip++, level++) {
            pip_x = x + pip * 4 + 2;
            pip_y = y + 0x15;
            Draw_Picture(pip_x, pip_y, picture);
        }
    }
    weapon = unit_list[unit].mutations & 3;	/* 1 Magic, 2 Mithril, 3 Adamantium */
    if (weapon > 0) {
        weapon_x = x + 0x0D;
        weapon_y = y + 0x13;
        switch (weapon) {
        case 1:
            picture = magic_weapon_picture;
            break;
        case 2:
            picture = mithril_weapon_picture;
            break;
        case 3:
            picture = adamantium_weapon_picture;
            break;
        }
        Set_Picture_Frame(picture, weapon_icon_frame);
        Draw_Picture(weapon_x, weapon_y, picture);
    }
}

/* Draws "Moves:" and the Moves the group's selected units have left, with Draw_Move_Type_Icons's icons, in
 * the main screen's panel, and gives it its help entry; nothing when they have no Moves. */
void far Draw_Selected_Units_Moves(void)
{
    int moves;
    help_region17_entry = -1;
    if (num_cur_group_units <= 0)
        return;
    moves = Selected_Units_Moves();
    if (!moves)
        return;
    help_region17_entry = 0xec;
    /* drawn three times, the last over two shadows */
    Set_Font_Style_Shadow_Down(1, 1, 0, 0);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0);
    Draw_String(0xf6, 0xa7, "Moves:");
    Draw_Half_Moves(0x113, 0xa7, moves, 0);
    Set_Font(1, 1, 0, 0);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0);
    Draw_String(0xf6, 0xa8, "Moves:");
    Draw_Half_Moves(0x113, 0xa8, moves, 0);
    Set_Font(1, 0, 0, 0);
    Set_Text_Background_Color(0);
    Draw_String(0xf6, 0xa7, "Moves:");
    Draw_Half_Moves(0x113, 0xa7, moves, 0);
    Draw_Move_Type_Icons(0x11e, 0xa7, -1);
}

/* Draws the icons of a unit's move types, or the selected units' if unit is -1, right-aligned in
 * three places from x, y: planar travel, then flying, sailing or the land ones, else walking.
 * Returns 0 when there is no group to show; otherwise returns no value. */
int far Draw_Move_Type_Icons(int x, int y, int unit)
{
    int icon_x, unit_copy;	/* Get_Group_Move_Types takes a list of units */
    int move_types[9], icons[9];	/* icons index the table from move_sailing_picture */
    int num_icons, i;

    if (num_cur_group_units < 1 && unit == -1)
        return 0;
    for (i = 0; i < 9; i++)
        move_types[i] = 0;
    if (unit == -1)
        Get_Selected_Move_Types(move_types);
    else {
        unit_copy = unit;
        Get_Group_Move_Types(move_types, &unit_copy, 1);
    }
    if (Selected_Units_Can_Change_Planes() == 1)
        move_types[6] = 1;
    num_icons = 0;
    if (move_types[6] == 1)                 /* planar travel */
        icons[num_icons++] = 6;
    if (move_types[5] == 1)                 /* flying */
        icons[num_icons++] = 4;
    else if (move_types[4] == 1)            /* sailing */
        icons[num_icons++] = 0;
    else {
        if (move_types[1] == 1 && move_types[2] == 1)
            icons[num_icons++] = 5;         /* forester and mountaineer: path finding */
        else {
            if (move_types[1] == 1)         /* forester */
                icons[num_icons++] = 3;
            if (move_types[2] == 1)         /* mountaineer */
                icons[num_icons++] = 2;
        }
        if (move_types[3] == 1)             /* swimming */
            icons[num_icons++] = 1;
    }
    if (num_icons == 0)                     /* walking */
        icons[num_icons++] = 8;
    x += (3 - num_icons) * 10;
    for (i = 0; i < num_icons; i++) {
        icon_x = x + i * 10;
        Draw_Picture(icon_x, y, (&move_sailing_picture)[icons[i]]);
    }
}

/* Returns 1 if every selected unit of the group (every unit, when none is selected) can change
 * planes: by Planar Travel, its own or its items', by Plane Shift, or through an Astral Gate. */
int far Selected_Units_Can_Change_Planes(void)
{
    int unused, unit, at_astral_gate, can_change;	/* unused is set but never read */
    int i, none_selected;
    none_selected = 1;
    for (i = 0; i < num_cur_group_units && none_selected == 1; i++)
        if (cur_group_units[i].selected != 0)
            none_selected = 0;
    if (none_selected == 1)
        for (i = 0; i < num_cur_group_units; i++)
            cur_group_units[i].selected = 1;
    can_change = 0;
    at_astral_gate = Group_At_Astral_Gate();
    unused = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        if (cur_group_units[i].selected == 1) {
            if ((unit_list[unit].enchantments & 0x10000000L) ||                  /* Planar Travel */
                (unit_types[unit_list[unit].unit_type].abilities & 4) ||        /* Plane Shift */
                Items_Give_Planar_Travel(unit) == 1 || at_astral_gate != 0)
                can_change = 1;
            else {
                can_change = 0;
                break;
            }
        }
    }
    if (none_selected == 1)
        for (i = 0; i < num_cur_group_units; i++)
            cur_group_units[i].selected = 0;
    return can_change;
}

/* Returns 1 if the group stands in a city, on Arcanus or else Myrror, under the human player's
 * (wizard 0's) Astral Gate, letting it change planes; else 0. */
int far Group_At_Astral_Gate(void)
{
    int at_gate, unit, city;
    at_gate = 0;
    unit = cur_group_units[0].unit;
    city = Find_City_At(unit_list[unit].x, unit_list[unit].y, 0);
    if (city == -1)
        city = Find_City_At(unit_list[unit].x, unit_list[unit].y, 1);
    if (city != -1 && city_list[city].city_spells[0x57 - 0x43] == 1)  /* Astral Gate cast by wizard 0 */
        at_gate = 1;
    return at_gate;
}

/* Sets group_moves to, and returns, the Moves (in half moves) the selected units of the group
 * have left: the lowest of theirs, or a transport ship's or a Wind Walking unit's; 0 if none. */
int far Selected_Units_Moves(void)
{
    int i, has_wind_walker, wind_walker;	/* the last two are set but never read */
    int moves, unit;
    moves = 1000;
    has_wind_walker = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        if (cur_group_units[i].selected == 1) {
            if (unit_list[unit].moves < moves)
                moves = unit_list[unit].moves;
            if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                moves = unit_list[unit].moves;
                break;
            }
            if (Unit_Has_Wind_Walking(unit) == 1) {
                has_wind_walker = 1;
                wind_walker = unit;
                moves = unit_list[unit].moves;
            }
        }
    }
    if (moves == 1000)
        moves = 0;
    group_moves = moves;
    return group_moves;
}

/* Sets group_moves to, and returns, the Moves (in half moves) the whole group has left, as
 * Selected_Units_Moves does; if a Wind Walking unit has Moves left, units out of Moves get half a move back. */
int far Update_Group_Moves(void)
{
    int moves, has_wind_walker, wind_walker;
    int unit, i;
    moves = 1000;
    has_wind_walker = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        if (unit_list[unit].moves < moves)
            moves = unit_list[unit].moves;
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
            moves = unit_list[unit].moves;
            break;
        }
        if (Unit_Has_Wind_Walking(unit) == 1) {
            has_wind_walker = 1;
            moves = unit_list[unit].moves;
            wind_walker = unit;
        }
    }
    if (has_wind_walker == 1 && unit_list[wind_walker].moves > 0) {
        for (i = 0; i < num_cur_group_units; i++) {
            unit = cur_group_units[i].unit;
            if (unit_list[unit].moves < 1 && Unit_Has_Wind_Walking(unit) != 1) {
                unit_list[unit].moves = 1;
                unit_list[unit].finished = 0;
            }
        }
    }
    if (moves == 1000)
        moves = 0;
    group_moves = moves;
    return group_moves;
}

/* Returns the index in city_list of the city at x, y on plane, or -1 if there is none. */
int far Find_City_At(int x, int y, int plane)
{
    int city, i;
    city = -1;
    for (i = 0; i < city_count && city == -1; i++) {
        if (city_list[i].x == x && city_list[i].y == y && city_list[i].plane == plane)
            city = i;
    }
    return city;
}

/* Returns 1 if any wizard has Planar Seal (global enchantment 20) in effect, else 0. */
int far Planar_Seal_In_Effect(void)
{
    int sealed, i;
    sealed = 0;
    for (i = 0; i < num_players && !sealed; i++) {
        if (wizard_records[i].enchantments[20] > 0)
            sealed = 1;
    }
    return sealed;
}

