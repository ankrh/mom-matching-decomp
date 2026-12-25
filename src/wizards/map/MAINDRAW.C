/* The overland main screen and its panels: the gold and mana totals, the units drawn with their
 * banners, spell glow, damage, levels and weapons, the group's Moves and move types, whether it
 * can change planes, the city at a square, and whether Planar Seal is in effect. */
#include "GLOBALS.H"
int group_moves;  /* in half moves; the lowest of the group's units, with exceptions */
char unused_C090[2];
int weapon_icon_frame = 0;  /* 0-3 */
int glow_step = 0;  /* 0-7, column of realm_glow_colors */
int glow_delay = 0;  /* 0-1; glow_step advances when it wraps to 0 */
/* by realm: 8 steps of 8 palette colors */
unsigned char realm_glow_colors[5][8][8] = {
    {   /* Chaos */
        {0x2D, 0x2C, 0x2B, 0x2A, 0x29, 0x2A, 0x2B, 0x2C},
        {0x2C, 0x2B, 0x2A, 0x29, 0x2A, 0x2B, 0x2C, 0x2D},
        {0x2B, 0x2A, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2C},
        {0x2A, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2C, 0x2B},
        {0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2C, 0x2B, 0x2A},
        {0x2A, 0x2B, 0x2C, 0x2D, 0x2C, 0x2B, 0x2A, 0x29},
        {0x2B, 0x2C, 0x2D, 0x2C, 0x2B, 0x2A, 0x29, 0x2A},
        {0x2C, 0x2D, 0x2C, 0x2B, 0x2A, 0x29, 0x2A, 0x2B}
    },
    {   /* Death */
        {0x24, 0x23, 0x22, 0x21, 0x20, 0x21, 0x22, 0x23},
        {0x23, 0x22, 0x21, 0x20, 0x21, 0x22, 0x23, 0x24},
        {0x22, 0x21, 0x20, 0x21, 0x22, 0x23, 0x24, 0x23},
        {0x21, 0x20, 0x21, 0x22, 0x23, 0x24, 0x23, 0x22},
        {0x20, 0x21, 0x22, 0x23, 0x24, 0x23, 0x22, 0x21},
        {0x21, 0x22, 0x23, 0x24, 0x23, 0x22, 0x21, 0x20},
        {0x22, 0x23, 0x24, 0x23, 0x22, 0x21, 0x20, 0x21},
        {0x23, 0x24, 0x23, 0x22, 0x21, 0x20, 0x21, 0x22}
    },
    {   /* Life */
        {0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x0E, 0x0D, 0x0C},
        {0x0C, 0x0D, 0x0E, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B},
        {0x0D, 0x0E, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0C},
        {0x0E, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0C, 0x0D},
        {0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0C, 0x0D, 0x0E},
        {0x0E, 0x0D, 0x0C, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F},
        {0x0D, 0x0C, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x0E},
        {0x0C, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x0E, 0x0D}
    },
    {   /* Nature */
        {0x44, 0x43, 0x42, 0x41, 0x40, 0x41, 0x42, 0x43},
        {0x43, 0x42, 0x41, 0x40, 0x41, 0x42, 0x43, 0x44},
        {0x42, 0x41, 0x40, 0x41, 0x42, 0x43, 0x44, 0x43},
        {0x41, 0x40, 0x41, 0x42, 0x43, 0x44, 0x43, 0x42},
        {0x40, 0x41, 0x42, 0x43, 0x44, 0x43, 0x42, 0x41},
        {0x41, 0x42, 0x43, 0x44, 0x43, 0x42, 0x41, 0x40},
        {0x42, 0x43, 0x44, 0x43, 0x42, 0x41, 0x40, 0x41},
        {0x43, 0x44, 0x43, 0x42, 0x41, 0x40, 0x41, 0x42}
    },
    {   /* Sorcery */
        {0x64, 0x63, 0x62, 0x61, 0x60, 0x61, 0x62, 0x63},
        {0x63, 0x62, 0x61, 0x60, 0x61, 0x62, 0x63, 0x64},
        {0x62, 0x61, 0x60, 0x61, 0x62, 0x63, 0x64, 0x63},
        {0x61, 0x60, 0x61, 0x62, 0x63, 0x64, 0x63, 0x62},
        {0x60, 0x61, 0x62, 0x63, 0x64, 0x63, 0x62, 0x61},
        {0x61, 0x62, 0x63, 0x64, 0x63, 0x62, 0x61, 0x60},
        {0x62, 0x63, 0x64, 0x63, 0x62, 0x61, 0x60, 0x61},
        {0x63, 0x64, 0x63, 0x62, 0x61, 0x60, 0x61, 0x62}
    }
};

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
    Draw_Number_Right(265, 68, wizard_records[human_player].gold);
    Draw_Number_Right(303, 68, wizard_records[human_player].mana);
    Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    Draw_String(268, 68, "GP");
    Draw_String(306, 68, "MP");
    Set_Text_Shadow_Color(0);
}

/* Draws the whole overland main screen: the map view of plane, scrolled as Scroll_And_Draw_Map_View does,
 * the minimap, the group's units and orders or else the income and Next Turn panels, the gold and mana,
 * the shown path, the menu bar and the Moves. */
void far Draw_Main_Screen(int *view_x, int *view_y, int plane, int target_x, int target_y, int player)
{
    Reset_Map_Draw();
    Set_Minimap_Size(MINIMAP_WIDTH, MINIMAP_HEIGHT);
    Scroll_And_Draw_Map_View(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, view_x, view_y, plane,
        target_x, target_y, player);
    Draw_Picture(0, 0, main_screen_background_picture);
    Draw_Minimap(MINIMAP_LEFT, MINIMAP_TOP, MINIMAP_WIDTH, MINIMAP_HEIGHT);
    /* the Next Turn panel's help and the income panel's Gold, Food and Mana help, until they are drawn */
    help_regions[11].help_entry = HELP_NONE;
    help_regions[15].help_entry = HELP_NONE;
    help_regions[16].help_entry = HELP_NONE;
    help_regions[24].help_entry = HELP_NONE;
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
    int realm;  /* -1 none, else as realm_glow_colors */

    enchantments = unit_list[unit].enchantments;
    realm = GLOW_NONE;
    if (Unit_Has_Invisibility(unit) == 1)
        enchantments = 0;
    if (enchantments != 0) {
        if (enchantments & ENCHANTMENT_REGENERATION)
            realm = GLOW_NATURE;
        else if (enchantments & ENCHANTMENT_RESIST_MAGIC)
            realm = GLOW_SORCERY;
        else if (enchantments & ENCHANTMENT_RIGHTEOUSNESS)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_PLANAR_TRAVEL)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_BLACK_CHANNELS)
            realm = GLOW_DEATH;
        else if (enchantments & ENCHANTMENT_LIONHEART)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_IRON_SKIN)
            realm = GLOW_NATURE;
        else if (enchantments & ENCHANTMENT_MAGIC_IMMUNITY)
            realm = GLOW_SORCERY;
        else if (enchantments & ENCHANTMENT_WIND_WALKING)
            realm = GLOW_SORCERY;
        else if (enchantments & ENCHANTMENT_ELEMENTAL_ARMOR)
            realm = GLOW_NATURE;
        else if (enchantments & ENCHANTMENT_TRUE_SIGHT)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_INVULNERABILITY)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_PATH_FINDING)
            realm = GLOW_NATURE;
        else if (enchantments & ENCHANTMENT_FLIGHT)
            realm = GLOW_SORCERY;
        else if (enchantments & ENCHANTMENT_ELDRITCH_WEAPON)
            realm = GLOW_CHAOS;
        else if (enchantments & ENCHANTMENT_WRAITH_FORM)
            realm = GLOW_DEATH;
        else if (enchantments & ENCHANTMENT_GIANT_STRENGTH)
            realm = GLOW_NATURE;
        else if (enchantments & ENCHANTMENT_IMMOLATION)
            realm = GLOW_CHAOS;
        else if (enchantments & ENCHANTMENT_GUARDIAN_WIND)
            realm = GLOW_SORCERY;
        else if (enchantments & ENCHANTMENT_SPELL_LOCK)
            realm = GLOW_SORCERY;
        else if (enchantments & ENCHANTMENT_HEROISM)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_BERSERK)
            realm = GLOW_DEATH;
        else if (enchantments & ENCHANTMENT_HOLY_ARMOR)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_WATER_WALKING)
            realm = GLOW_NATURE;
        else if (enchantments & ENCHANTMENT_ENDURANCE)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_CLOAK_OF_FEAR)
            realm = GLOW_DEATH;
        else if (enchantments & ENCHANTMENT_STONE_SKIN)
            realm = GLOW_NATURE;
        else if (enchantments & ENCHANTMENT_FLAME_BLADE)
            realm = GLOW_CHAOS;
        else if (enchantments & ENCHANTMENT_BLESS)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_HOLY_WEAPON)
            realm = GLOW_LIFE;
        else if (enchantments & ENCHANTMENT_RESIST_ELEMENTS)
            realm = GLOW_NATURE;
    }
    if (realm != GLOW_NONE) {
        Outline_Bitmap_Skip_Remaps(unit_picture_buf, 0xFF);
        Replace_Bitmap_Color_Scattered(unit_picture_buf, 0xFF, realm_glow_colors[realm][glow_step]);
        return;  /* needless, but the original's bytes have its jump */
    }
}

/* Advances the enchanted units' outline glow, glow_step, one frame every second call. */
void far Step_Unit_Glow(void)
{
    glow_delay = glow_delay + 1;
    if (glow_delay > 1)
        glow_delay = 0;
    if (glow_delay < 1) {
        glow_step = glow_step + 1;
        if (glow_step > 7)
            glow_step = 0;
    }
}

/* Draws a unit at x, y: its owner's banner square, unless mode is DRAW_UNIT_UNSELECTED, then
 * Draw_Unit_Picture's picture. */
void far Draw_Unit_With_Banner(int x, int y, int unit, int mode)
{
    int owner, banner;

    switch (mode) {
    case DRAW_UNIT_UNSELECTED:
        break;
    case DRAW_UNIT_SELECTED:
    default:
        owner = unit_list[unit].owner;
        if (owner > PLAYER_NONE) {
            if (owner == PLAYER_NEUTRAL) {
                banner = BANNER_NEUTRAL;
                /* already so since the game's start */
                wizard_records[owner].banner = BANNER_NEUTRAL;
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
 * player's patrolling ones gray, with its spell glow; in the group panel (mode) it adds the human
 * player's order letter: B build road, P purify, G go to (B if building a road), C casting. */
void far Draw_Unit_Picture(int x, int y, int unit, int mode)
{
    int owner, banner, unit_type;
    char colors[2];
    int i;

    unit_type = unit_list[unit].unit_type;
    Set_Picture_Frame(unit_types[unit_type].picture, 0);
    switch (mode) {
    case DRAW_UNIT_UNSELECTED:
        Set_Picture_Frame(unit_types[unit_type].picture, 1);
        Draw_Picture_To_Bitmap(unit_types[unit_type].picture, unit_picture_buf);
        owner = unit_list[unit].owner;
        if (owner == PLAYER_NEUTRAL)
            banner = BANNER_NEUTRAL;
        else
            banner = wizard_records[owner].banner;
        for (i = 0; i < 5; i++)
            Replace_Bitmap_Color(unit_picture_buf, i + 0xD6, banner_colors[banner][i]);
        break;
    case DRAW_UNIT_SELECTED:
    default:
        Set_Picture_Frame(unit_types[unit_type].picture, 1);
        owner = unit_list[unit].owner;
        if (owner == PLAYER_NEUTRAL)
            banner = BANNER_NEUTRAL;
        else
            banner = wizard_records[owner].banner;
        Draw_Picture_To_Bitmap(unit_types[unit_type].picture, unit_picture_buf);
        for (i = 0; i < 5; i++)
            Replace_Bitmap_Color(unit_picture_buf, i + 0xD6, banner_colors[banner][i]);
        break;
    }
    if (mode == DRAW_UNIT_SELECTED || mode == DRAW_UNIT_UNSELECTED || mode == DRAW_UNIT_ON_MAP ||
        mode == DRAW_UNIT_OF_OTHER) {
        if (Unit_Has_Invisibility(unit) == 1) {
            Silhouette_Bitmap(unit_picture_buf, 0xE9);
            Outline_Bitmap(unit_picture_buf, 1);
        }
        if (mode != DRAW_UNIT_OF_OTHER && unit_list[unit].order == ORDER_PATROL && Unit_Has_Invisibility(unit) == 0 &&
            owner == human_player)
            Grayscale_Bitmap(unit_picture_buf, 1);  /* patrolling */
        Add_Unit_Spell_Glow(unit);
    } else {
    }  /* empty, but the original's bytes have its jump */
    Set_Bitmap_Remap_Flag(unit_picture_buf);
    Draw_Bitmap(x + 1, y + 1, unit_picture_buf);
    if (owner == human_player && (mode == DRAW_UNIT_SELECTED || mode == DRAW_UNIT_UNSELECTED)) {
        colors[0] = 0x0A;
        colors[1] = 0x0F;
        Set_Font_Colors(0, colors);
        Set_Text_Shadow_Color(4);
        Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
        switch (unit_list[unit].order) {
        case ORDER_BUILD_ROAD:
            Draw_String(x + 2, y + 2, "B");
            break;
        case ORDER_PURIFY:
            Draw_String(x + 2, y + 2, "P");
            break;
        case ORDER_GO_TO:
            Draw_String(x + 2, y + 2, unit_list[unit].road_turns_left != NOT_BUILDING_ROAD ? "B" : "G");
            return;
        case ORDER_CASTING:
        case 7:
            Draw_String(x + 4, y + 5, "C");
            break;
        }
    }
}

/* Draws over a unit's picture at x, y: when damaged, a bar of the hit points it has left, in one of
 * three colors by how many; its level's pips; its Magic, Mithril or Adamantium Weapon icon. */
void far Draw_Unit_Damage_Level_Weapon(int x, int y, int unit)
{
    int bar_color, unit_type, level, pip_x, pip_y, weapon_x, weapon_y, max_hit_points, hit_points, bar_len,
        pip, first_level, weapon;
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
        VGA_Draw_Line(x + 5, y + 19, x + bar_len + 5, y + 19, bar_color);
    }
    if (unit_list[unit].level > 0) {
        /* one pip a level, in the color of its group of three */
        if (unit_list[unit].level > 6) {
            picture = red_medal_picture;
            first_level = 6;
        } else if (unit_list[unit].level > 3) {
            picture = gold_medal_picture;
            first_level = 3;
        } else {
            picture = white_medal_picture;
            first_level = 0;
        }
        for (pip = 0, level = first_level; level < unit_list[unit].level; pip++, level++) {
            pip_x = x + pip * 4 + 2;
            pip_y = y + 21;
            Draw_Picture(pip_x, pip_y, picture);
        }
    }
    weapon = unit_list[unit].mutations & MUTATION_WEAPON;
    if (weapon > WEAPON_NORMAL) {
        weapon_x = x + 13;
        weapon_y = y + 19;
        switch (weapon) {
        case WEAPON_MAGIC:
            picture = magic_weapon_picture;
            break;
        case WEAPON_MITHRIL:
            picture = mithril_weapon_picture;
            break;
        case WEAPON_ADAMANTIUM:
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

    help_regions[17].help_entry = HELP_NONE;
    if (num_cur_group_units <= 0)
        return;
    moves = Selected_Units_Moves();
    if (!moves)
        return;
    help_regions[17].help_entry = HELP_ON_MOVES;
    /* drawn three times, the last over two shadows */
    Set_Font_Style_Shadow_Down(1, 1, 0, 0);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0);
    Draw_String(246, 167, "Moves:");
    Draw_Half_Moves(275, 167, moves, ALIGN_LEFT);
    Set_Font(1, 1, 0, 0);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0);
    Draw_String(246, 168, "Moves:");
    Draw_Half_Moves(275, 168, moves, ALIGN_LEFT);
    Set_Font(1, 0, 0, 0);
    Set_Text_Background_Color(0);
    Draw_String(246, 167, "Moves:");
    Draw_Half_Moves(275, 167, moves, ALIGN_LEFT);
    Draw_Move_Type_Icons(286, 167, -1);
}

/* Draws the icons of a unit's move types, or the selected units' if unit is -1, right-aligned in
 * three places from x, y: planar travel, then flying, sailing or the land ones, else walking.
 * Returns 0 when there is no group to show; otherwise returns no value. */
int far Draw_Move_Type_Icons(int x, int y, int unit)
{
    int icon_x, unit_copy;  /* Get_Group_Move_Types takes a list of units */
    int move_types[9], icons[9];  /* icons: MOVE_ICON_ constants */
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
        move_types[MOVE_TYPE_PLANAR_TRAVEL] = 1;
    num_icons = 0;
    if (move_types[MOVE_TYPE_PLANAR_TRAVEL] == 1)
        icons[num_icons++] = MOVE_ICON_PLANAR_TRAVEL;
    if (move_types[MOVE_TYPE_FLYING] == 1)
        icons[num_icons++] = MOVE_ICON_FLYING;
    else if (move_types[MOVE_TYPE_SAILING] == 1)
        icons[num_icons++] = MOVE_ICON_SAILING;
    else {
        if (move_types[MOVE_TYPE_FORESTER] == 1 && move_types[MOVE_TYPE_MOUNTAINEER] == 1)
            icons[num_icons++] = MOVE_ICON_PATH_FINDING;
        else {
            if (move_types[MOVE_TYPE_FORESTER] == 1)
                icons[num_icons++] = MOVE_ICON_FORESTER;
            if (move_types[MOVE_TYPE_MOUNTAINEER] == 1)
                icons[num_icons++] = MOVE_ICON_MOUNTAINEER;
        }
        if (move_types[MOVE_TYPE_SWIMMING] == 1)
            icons[num_icons++] = MOVE_ICON_SWIMMING;
    }
    if (num_icons == 0)                     /* walking */
        icons[num_icons++] = MOVE_ICON_WALKING;
    x += (3 - num_icons) * 10;
    for (i = 0; i < num_icons; i++) {
        icon_x = x + i * 10;
        Draw_Picture(icon_x, y, move_icon_pictures[icons[i]]);
    }
}

/* Returns 1 if every selected unit of the group (every unit, when none is selected) can change
 * planes: by Planar Travel, its own or its items', by Plane Shift, or through an Astral Gate. */
int far Selected_Units_Can_Change_Planes(void)
{
    int unused, unit, at_astral_gate, can_change;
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
            if ((unit_list[unit].enchantments & ENCHANTMENT_PLANAR_TRAVEL) ||
                (unit_types[unit_list[unit].unit_type].abilities & ABILITY_PLANE_SHIFT) ||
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

/* Returns 1 if the group's first unit stands on the square of a city, on either plane (Arcanus
 * looked at first), under the human player's Astral Gate, letting it change planes; else 0. */
int far Group_At_Astral_Gate(void)
{
    int at_gate, unit, city;

    at_gate = 0;
    unit = cur_group_units[0].unit;
    city = Find_City_At(unit_list[unit].x, unit_list[unit].y, PLANE_ARCANUS);
    if (city == -1)
        city = Find_City_At(unit_list[unit].x, unit_list[unit].y, PLANE_MYRROR);
    /* Astral Gate cast by the human player */
    if (city != -1 && city_list[city].city_spells[CITY_SPELL_ASTRAL_GATE] == 1)
        at_gate = 1;
    return at_gate;
}

/* Sets group_moves to, and returns, the Moves (in half moves) the selected units of the group
 * have left: the lowest of theirs, except that the first transport's are taken outright and a
 * Wind Walking unit's replace those of the units before it; 0 if none is selected. */
int far Selected_Units_Moves(void)
{
    int i, unused_has_wind_walker, unused_wind_walker;
    int moves, unit;

    moves = NO_MOVES_FOUND;
    unused_has_wind_walker = 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        if (cur_group_units[i].selected == 1) {
            if (unit_list[unit].moves < moves)
                moves = unit_list[unit].moves;
            if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
                moves = unit_list[unit].moves;
                break;
            }
            /* BUG: a selected stack with a Wind Walking unit is shown, and held to, fewer Moves
               than the Wind Walker's when a unit listed after it has fewer. The Wind Walker's
               moves replace the lowest so far, but unlike a transport's they do not break the
               loop, so the units after it lower moves again. Fixed in CP 1.60 (IW017). */
            if (Unit_Has_Wind_Walking(unit) == 1) {
                unused_has_wind_walker = 1;
                unused_wind_walker = unit;
                moves = unit_list[unit].moves;
            }
        }
    }
    if (moves == NO_MOVES_FOUND)
        moves = 0;
    group_moves = moves;
    return group_moves;
}

/* Sets group_moves to, and returns, the Moves (in half moves) the whole group has left, as
 * Selected_Units_Moves does; if the last Wind Walking unit before any transport has Moves left,
 * the units out of Moves without Wind Walking get half a move back and are no longer finished. */
int far Update_Group_Moves(void)
{
    int moves, has_wind_walker, wind_walker;
    int unit, i;

    moves = NO_MOVES_FOUND;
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
    if (moves == NO_MOVES_FOUND)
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

/* Returns 1 if any wizard has Planar Seal in effect, else 0. */
int far Planar_Seal_In_Effect(void)
{
    int sealed, i;

    sealed = 0;
    for (i = 0; i < num_players && !sealed; i++) {
        if (wizard_records[i].enchantments[GLOBAL_PLANAR_SEAL] > 0)
            sealed = 1;
    }
    return sealed;
}
