/*
 * The unit view: its panel of a unit's picture, stats, upkeep and abilities, in combat, overland, on
 * the build screen and for a hero or mercenaries on offer.
 */
#include "GLOBALS.H"
int unit_view_no_zoom;     /* 1 opened in place (combat); 0 zoomed out from a rectangle, its hatching redrawn */
int unit_view_is_hero;     /* 1 for a hero: the first page holds 4 abilities beside the item slots */
int unit_view_first_draw;     /* 1 while drawing the view the first time: the panel is cleared first */
int unit_figure_picture;
int ability_down_control;
int ability_up_control;
int unit_dismiss_control;
int unit_view_ok_control;
int unit_view_screen_control;
int unused_unit_view_button_panel;
int unused_unit_view_panel_control;
int first_shown_ability;     /* index of the first ability shown */
int abilities_scroll;     /* 1 when the abilities need more than one page: up and down arrows shown */
int num_abilities;
struct Ability_List *unit_abilities;
long shown_ability_enchantments[ABILITIES_PER_PAGE]; /* each shown ability's enchantments entry */
int item_name_controls[3];
int item_picture_controls[3];
int ability_name_controls[ABILITIES_PER_PAGE];
int ability_picture_controls[ABILITIES_PER_PAGE];
int unit_item_picture_buf;
int unit_view_unit;
int unit_view_mode;     /* UNIT_VIEW_ constants */
int unit_view_y;
int unit_view_x;

/* Opens the unit view of a unit in combat at screen x, y, in place (left, top, right, bottom go
   unused), with its figure or hero portrait, then loads the combat screen's pictures again. */
void far Run_Combat_Unit_View(int x, int y, int left, int top, int right, int bottom, int mode, int unit)
{
    Load_Pictures_For_Unit_View();
    Mark_Space(screen_space);
    Allocate_Unit_View_Buffers();
    if (unit_list[unit].unit_type > UNIT_HERO_CHOSEN)   /* past the 35 heroes: a normal unit's figure */
        Load_Unit_Figure_Picture(unit, 0);
    else
        hero_portrait_pic = Append_LBX_Entry_To_Space("PORTRAIT",
            unit_types[unit_list[unit].unit_type].building_1_or_portrait, screen_space);
    unit_view_no_zoom = 1;
    Run_Unit_View(x, y, left, top, right, bottom, mode, unit);
    Undo_Space_To_Mark(screen_space);
    Load_Pictures_For_Combat();
}

/* Opens the unit view of a unit on the overland map at screen x, y, zooming out from the
   rectangle left, top, right, bottom, then loads the main screen's pictures again. */
void far Run_Overland_Unit_View(int x, int y, int left, int top, int right, int bottom, int mode, int unit)
{
    int unused_block;

    Load_Pictures_For_Unit_View();
    unused_block = Allocate_First_Space_Block(screen_space, 1); /* the original stores the unused_block segment */
    Mark_Space(screen_space);
    Allocate_Unit_View_Buffers();
    unit_view_no_zoom = 0;
    if (unit_list[unit].unit_type > UNIT_HERO_CHOSEN)   /* past the 35 heroes: a normal unit's figure */
        Load_Unit_Figure_Picture(unit, 0);
    else
        hero_portrait_pic = Append_LBX_Entry_To_Space("PORTRAIT",
            unit_types[unit_list[unit].unit_type].building_1_or_portrait, screen_space);
    Run_Unit_View(x, y, left, top, right, bottom, mode, unit);
    Undo_Space_To_Mark(screen_space);
    Load_Pictures_For_Overland();
}

/* Runs the unit view of a unit at screen x, y (mode as unit_view_mode), zooming out from the rectangle
   left, top, right, bottom unless unit_view_no_zoom: its items' popups, turning off its enchantments,
   Dismiss/Disband. */
void far Run_Unit_View(int x, int y, int left, int top, int right, int bottom, int mode, int unit)
{
    int done, unit_gone, input, unused_hovered, enchantments_clickable, num_shown, skip_draw, item,
        escape_hotkey, debug_hotkey;
    int i;

    unit_view_x = x;
    unit_view_y = y;
    unit_view_mode = mode;
    unit_view_unit = unit;
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Unit_View_Screen, 1);
    Clear_Help_Regions();
    Set_Unit_View_Help(mode);
    num_abilities = 0;
    switch (mode) {
    case UNIT_VIEW_OVERLAND:
    case UNIT_VIEW_COMBAT:
        List_Unit_Abilities(unit_view_unit, unit_abilities, &num_abilities);
        break;
    }
    first_shown_ability = 0;
    abilities_scroll = 0;
    unit_view_is_hero = 0;
    if (unit_list[unit_view_unit].hero_idx != -1)
        unit_view_is_hero = 1;
    if (unit_view_is_hero == 1 && num_abilities > HERO_FIRST_PAGE_ABILITIES)
        abilities_scroll = 1;
    if (num_abilities > ABILITIES_PER_PAGE)
        abilities_scroll = 1;
    enchantments_clickable = 1;
    if (mode == UNIT_VIEW_COMBAT)  /* in combat its enchantments cannot be turned off */
        enchantments_clickable = 0;
    Load_Picture_Base_Palette(unit_view_background_picture);
    Apply_Palette();
    Flag_Palette_Range(0xF4, 0xFF);
    Build_Remap_Tables();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Set_Input_Delay(4);
    unit_view_first_draw = 1;
    Set_Draw_To_Back_Page();
    Draw_Unit_View_Screen();
    if (unit_view_no_zoom == 0)
        Zoom_Window_To(unit_view_x, unit_view_y, unit_view_x + 217, unit_view_y + 184, unit_view_x, unit_view_y,
            unit_view_x + 282, unit_view_y + 184, left, top, right, bottom, 1);
    unit_view_first_draw = 0;
    Set_Ability_Help(unit_abilities, num_abilities, 0);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_Ability_Controls(unit_view_x + 8, unit_view_y + 108, unit_abilities, num_abilities, first_shown_ability);
        Set_Font(4, 4, 0, 0);
        Set_Text_Background_Color(0xCB);
        unit_view_ok_control = NO_CONTROL;
        if (mode != UNIT_VIEW_COMBAT)
            unit_view_ok_control =
                Add_Button(unit_view_x + 222, unit_view_y + 162, "Ok", blank_button_picture, "O", -1);
        unit_dismiss_control = NO_CONTROL;
        if (mode == UNIT_VIEW_OVERLAND)
            unit_dismiss_control =
                Add_Button(unit_view_x + 222, unit_view_y + 143, "Dismiss", blank_button_picture, "D", -1);
        unused_unit_view_panel_control =
            Add_Click_Area(unit_view_x, unit_view_y, unit_view_x + 217, unit_view_y + 184, "", -1);
        unused_unit_view_button_panel = NO_CONTROL;
        if (mode != UNIT_VIEW_COMBAT)
            unused_unit_view_button_panel =
                Add_Click_Area(unit_view_x + 213, unit_view_y + 133, unit_view_x + 280, unit_view_y + 183, "", -1);
        unit_view_screen_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
        escape_hotkey = Add_Hotkey(HOTKEY_ESC);
        debug_hotkey = Add_Hotkey("X");
        Set_Ability_Help(unit_abilities, num_abilities, 0);
        input = Get_Input();
        unused_hovered = Get_Hovered_Control();
        if (input == debug_hotkey) {}  /* the X debug hotkey does nothing here */
        Scroll_Unit_Abilities(input, &num_shown);
        /* a hero's item slot, right-clicked (Get_Input gives the control negated): its item's popup */
        for (i = 0; i < NUM_HERO_ITEMS; i++) {
            if (-item_picture_controls[i] == input || -item_name_controls[i] == input) {
                Play_Click_Sound();
                item = wizard_records[unit_list[unit_view_unit].owner]
                    .heroes[unit_list[unit_view_unit].hero_idx].items[i];
                if (item != -1) {
                    Clear_Help_Regions();
                    Show_Item_Popup(item, unit_view_x + 16, unit_view_y + 116 + (i + 1) * 17);
                    Disable_Redraw_Routine();
                    Set_Redraw_Routine(Draw_Unit_View_Screen, 1);
                    Set_Input_Delay(2);
                    skip_draw = 1;
                    Undo_Space_To_Mark(screen_space);
                    Mark_Space(screen_space);
                    Allocate_Unit_View_Buffers();
                    if (unit_list[unit_view_unit].unit_type > UNIT_HERO_CHOSEN)
                        Load_Unit_Figure_Picture(unit_view_unit, 0);
                    else
                        hero_portrait_pic = Append_LBX_Entry_To_Space("PORTRAIT",
                            unit_types[unit_list[unit_view_unit].unit_type].building_1_or_portrait,
                            screen_space);
                    List_Unit_Abilities(unit_view_unit, unit_abilities, &num_abilities);
                    if (first_shown_ability >= num_abilities)
                        first_shown_ability -= ABILITIES_PER_PAGE;
                    abilities_scroll = 0;
                    if (unit_view_is_hero == 1 && num_abilities > HERO_FIRST_PAGE_ABILITIES)
                        abilities_scroll = 1;
                    if (num_abilities > ABILITIES_PER_PAGE)
                        abilities_scroll = 1;
                    Set_Unit_View_Help(mode);
                    Set_Ability_Help(unit_abilities, num_abilities, 0);
                }
                break;
            }
        }
        /* an enchantment (not an experience level, ability or item slot) clicked: asks to turn it off */
        for (i = 0; i < num_shown && enchantments_clickable == 1; i++) {
            if ((ability_picture_controls[i] == input || ability_name_controls[i] == input) &&
                shown_ability_enchantments[i] != LISTED_ABILITY && shown_ability_enchantments[i] != LISTED_ITEM_SLOT) {
                Play_Click_Sound();
                Clear_Help_Regions();
                unit_gone = Ask_Turn_Off_Unit_Enchantment(unit_view_unit, shown_ability_enchantments[i], text_buf);
                if (unit_gone == 1) {
                    done = -1;
                    Advance_To_Next_Unit(human_player, &map_view_x, &map_view_y, &map_plane);
                } else {
                    Disable_Redraw_Routine();
                    Set_Redraw_Routine(Draw_Unit_View_Screen, 1);
                    skip_draw = 1;
                    Undo_Space_To_Mark(screen_space);
                    Mark_Space(screen_space);
                    Allocate_Unit_View_Buffers();
                    if (unit_list[unit_view_unit].unit_type > UNIT_HERO_CHOSEN)
                        Load_Unit_Figure_Picture(unit_view_unit, 0);
                    else
                        hero_portrait_pic = Append_LBX_Entry_To_Space("PORTRAIT",
                            unit_types[unit_list[unit_view_unit].unit_type].building_1_or_portrait,
                            screen_space);
                    Load_Battle_Unit(unit_view_unit, battle_unit);
                    List_Unit_Abilities(unit_view_unit, unit_abilities, &num_abilities);
                    /* LATENT BUG: turning off the only entry a hero lists past its first page would
                       show a page of whatever lies before the start of its abilities. first_shown_ability
                       steps back 8 from the hero's second page, which starts at 4, to -4. Nothing sets
                       it off: every hero lists a hero ability or Caster past its item slots, so
                       num_abilities never falls to 4. */
                    if (first_shown_ability >= num_abilities)
                        first_shown_ability -= ABILITIES_PER_PAGE;
                    abilities_scroll = 0;
                    if (unit_view_is_hero == 1 && num_abilities > HERO_FIRST_PAGE_ABILITIES)
                        abilities_scroll = 1;
                    if (num_abilities > ABILITIES_PER_PAGE)
                        abilities_scroll = 1;
                    Set_Unit_View_Help(mode);
                    Set_Ability_Help(unit_abilities, num_abilities, 0);
                }
                break;
            }
        }
        if (input == unit_dismiss_control) {
            Play_Click_Sound();
            if (unit_list[unit_view_unit].hero_idx == -1) {
                strcpy(text_buf, "Do you wish to disband the unit of \x02");
                strcat(text_buf, unit_types[unit_list[unit_view_unit].unit_type].name);
                strcat(text_buf, "\x01?");
            } else {
                strcpy(text_buf, "Do you wish to dismiss \x02");
                strcat(text_buf, wizard_records[human_player].heroes[unit_list[unit_view_unit].hero_idx].name);
                strcat(text_buf, "\x01?");
            }
            Clear_Help_Regions();
            if (Show_Confirm_Box(text_buf) == 1) {
                done = 1;
                Disband_Unit(unit_view_unit);
                Empty_Player_Group_Hook(human_player);
                Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane,
                    unit_list[unit_view_unit].x, unit_list[unit_view_unit].y);
                Set_Unit_Draw_Priorities();
                Clear_Group_Draw_Priority();
            }
            Disable_Redraw_Routine();
            Set_Redraw_Routine(Draw_Unit_View_Screen, 1);
            Set_Unit_View_Help(mode);
            Set_Ability_Help(unit_abilities, num_abilities, 0);
            skip_draw = 1;
        }
        /* a click anywhere else, Ok or Esc closes the view */
        if (input == unit_view_screen_control || input == unit_view_ok_control || input == escape_hotkey) {
            Play_Click_Sound();
            done = -1;
        }
        /* BUG: the view may not be drawn on its first pass, so opened in combat it shows a pass
           late. skip_draw is set only by the item, enchantment and Dismiss branches and cleared at
           the end of each pass, so the first pass reads whatever the stack holds. */
        if (done == 0 && skip_draw == 0) {
            Restore_Back_Page_From_Page_2();
            Draw_Unit_View_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        skip_draw = 0;
    }
    screen_transition = TRANSITION_DISSOLVE;
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
}

/* Draws the unit view screen of Run_Unit_View, its redraw routine: the zoom beam when it zoomed out,
   the panel, the Ok and Dismiss buttons' backs (none in combat) and the ability arrows when they scroll. */
void far Draw_Unit_View_Screen(void)
{
    if (unit_view_no_zoom == 0)
        Redraw_Zoom_Beam();
    Draw_Unit_View(unit_view_x, unit_view_y, unit_view_mode, unit_view_unit, unit_abilities, num_abilities,
        unit_item_picture_buf);
    if (unit_view_mode != UNIT_VIEW_COMBAT) {
        Set_Picture_Frame(blank_button_picture, 0);
        Draw_Picture(unit_view_x + 222, unit_view_y + 162, blank_button_picture);
        Set_Picture_Frame(blank_button_picture, 0);
        Draw_Picture(unit_view_x + 222, unit_view_y + 143, blank_button_picture);
    }
    if (abilities_scroll == 1) {
        Set_Picture_Frame(ability_up_arrow_picture, 0);
        Draw_Picture(unit_view_x + 204, unit_view_y + 105, ability_up_arrow_picture);
        Set_Picture_Frame(ability_down_arrow_picture, 0);
        Draw_Picture(unit_view_x + 204, unit_view_y + 168, ability_down_arrow_picture);
    }
}

/*
 * Draws the unit view's panel: a unit's picture or hero portrait, name, Moves, Upkeep, stats and
 * abilities (view_mode as unit_view_mode), or in UNIT_VIEW_BUILD a city's build choice
 * (unit is a building, or 100 + a unit type) with its Cost and, for a building, Maintenance and
 * what it Allows. list and count are its abilities; item_picture_buf the bitmap a hero's items glow in.
 * Changed in CP 1.60 (IW001, W642FIX, W644FIX): the unit's bonus To Hit and To Defend are shown in
 * the view's corner, in the production view too, instead of To Hit as an ability.
 * Changed in CP 1.60 (W304FEAT, W306FIX, W336FIX): a bonus to hit for melee or ranged attacks alone
 * is shown as "+x To Melee" or "+x To Range", a negative one as well.
 * Changed in CP 1.60 (W305FEAT): the unit's movement is shown as a number instead of a row of
 * icons.
 * Changed in CP 1.60 (W646FEAT): its hit points are drawn by Draw_Stat_Icons, so health over two
 * rows of icons is shown in full, with its bonus in gold.
 */
void far Draw_Unit_View(int x, int y, int view_mode, int unit, struct Ability_List *list, int count,
    unsigned item_picture_buf)
{
    int i, num_listed, icon;
    unsigned temp;  /* the city's producing, a name's width, the Moves icon, the unit type */
    int allows_x, allows_y, cost, owner, who, building, num_allows, kind, race, num_coins, picture_x, picture_y;
    char colors[5];
    int icons_per_row, type, dx, dy, picture_width, picture_height;
    unsigned bitmap;
    int allows[9];
    char text[20];
    register int indent;
    register int mode = view_mode;

    unit_view_x = x;
    unit_view_y = y;
    who = unit;
    building = unit;
    Set_Draw_To_Back_Page();
    if (unit_view_first_draw == 1)
        VGA_Fill_Rectangle(unit_view_x, unit_view_y, unit_view_x + 281, unit_view_y + 183, 0);
    if (mode == UNIT_VIEW_BUILD)
        Draw_Picture(unit_view_x, unit_view_y, build_view_background_picture);
    else {
        Draw_Picture(unit_view_x, unit_view_y, unit_view_background_picture);
        if (mode != UNIT_VIEW_COMBAT)
            Draw_Picture(unit_view_x + 213, unit_view_y + 133, unit_view_button_panel_picture);
    }
    /* kind: 0 for a building to build, else a unit, or a unit type to build (who is then the type) */
    kind = mode;
    if (mode == UNIT_VIEW_BUILD) {
        if (who >= PRODUCING_UNIT) {
            who = who - PRODUCING_UNIT;
            type = who;
            kind = 1;
        } else
            kind = 0;
    } else
        type = unit_list[who].unit_type;
    unit_view_is_hero = 0;
    if (mode != UNIT_VIEW_BUILD && unit_list[who].hero_idx != -1)
        unit_view_is_hero = 1;
    colors[0] = 0xC5;
    colors[1] = 0xFF;
    Set_Font_Colors(1, colors);
    Set_Font_Style_Outline(1, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xFB);
    indent = 0;
    if (mode == UNIT_VIEW_BUILD) {
        /* the choice's cost in this city, as if it were producing it */
        temp = city_list[cur_city].producing;
        city_list[cur_city].producing = unit;
        cost = City_Production_Cost(cur_city);
        city_list[cur_city].producing = temp;
        indent = 4;
        Draw_String(indent + unit_view_x + 51, unit_view_y + 34, "Cost");
        itoa(cost, message_buffer, 10);
        if (kind == 1) {
            strcat(message_buffer, "(");
            itoa(unit_types[type].cost, text, 10);
            strcat(message_buffer, text);
            strcat(message_buffer, ")");
        }
        Draw_String(indent + unit_view_x + 73, unit_view_y + 34, message_buffer);
    }
    switch (kind) {
    case 1:
    case 2:
        colors[0] = 0xC5;
        colors[1] = 0x0E;
        colors[2] = 0xFF;
        colors[3] = 0x50;
        colors[4] = 0xFF;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        if (mode != UNIT_VIEW_BUILD && unit_list[who].hero_idx != -1) {
            owner = unit_list[who].owner;
            Draw_Picture(unit_view_x + 9, unit_view_y + 7, hero_portrait_pic);
            Draw_Picture(unit_view_x + 8, unit_view_y + 6, hero_portrait_frame_picture);
            Draw_String(unit_view_x + 51, unit_view_y + 6, wizard_records[owner]
                .heroes[unit_list[who].hero_idx].name);
            Draw_String(unit_view_x + 51, unit_view_y + 17, "The");
            Draw_String(unit_view_x + 75, unit_view_y + 17, unit_types[type].name);
        } else {
            if (battle_unit->transport_capacity > 0 || (mode == UNIT_VIEW_OVERLAND &&
                Square_Is_Sailable(unit_list[who].x, unit_list[who].y, unit_list[who].plane) == 1))
                Draw_Picture(indent + unit_view_x + 6, unit_view_y + 18, unit_water_backdrop);
            else {
                Set_Picture_Frame(unit_land_backdrop, 0);
                Draw_Picture(indent + unit_view_x + 5, unit_view_y + 5, unit_land_backdrop);
            }
            Draw_Unit_Figures(indent + unit_view_x + 11, unit_view_y - 3, who, mode);
            if (mode != UNIT_VIEW_BUILD && (battle_unit->immunities & ABILITY_RACE_IN_NAME)) {
                /* the race's adjective before the name */
                race = battle_unit->race;
                dx = type;  /* a copy of type the game's code makes */
                if (race >= RACE_ARCANE) {
                    Draw_String(indent + unit_view_x + 51, unit_view_y + 11, realm_names[race - RACE_ARCANE + 1]);
                    temp = Get_String_Width(realm_names[race - RACE_ARCANE + 1]);
                } else {
                    Draw_String(indent + unit_view_x + 51, unit_view_y + 11, race_types[race].name);
                    temp = Get_String_Width(race_types[race].name);
                }
                Draw_String(indent + unit_view_x + temp + 56, unit_view_y + 11, unit_types[dx].name);
            } else {
                temp = type;
                if (mode != UNIT_VIEW_BUILD) {}  /* an empty test the game's code has */
                dy = 0;
                if (mode == UNIT_VIEW_BUILD)
                    dy = -4;
                Draw_String(indent + unit_view_x + 51, unit_view_y + dy + 11, unit_types[temp].name);
            }
        }
        colors[0] = 0xC5;
        colors[1] = 0xFF;
        Set_Font_Colors(1, colors);
        Set_Font_Style_Outline(1, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        dy = 0;
        if (mode == UNIT_VIEW_BUILD)
            dy = -7;
        Draw_String(indent + unit_view_x + 51, unit_view_y + dy + 27, "Moves");
        Get_Movement_Icon(battle_unit->movement_flags, &temp);
        dx = 0;
        for (i = 0; i < battle_unit->moves / 2; i++) {
            Draw_Picture(indent + unit_view_x + dx + 84, unit_view_y + dy + 25, stat_icon_pictures[temp]);
            dx += 8;
        }
        if (mode != UNIT_VIEW_BUILD) {
            temp = type;
            /* Hydra: the unit it summons shows its heads, its figures */
            if (spell_data[SPELL_HYDRA].effect.w == temp) {
                Draw_String(indent + unit_view_x + 121, unit_view_y + 27, "Heads");
                Draw_Number_Right(indent + unit_view_x + 153, unit_view_y + 27, battle_unit->figures);
            }
        }
        switch (mode) {
        case UNIT_VIEW_COMBAT:
            Draw_String(unit_view_x + 51, unit_view_y + 34, "Damage");
            Draw_Number_Right(unit_view_x + 90, unit_view_y + 34, battle_unit->front_figure_damage);
            break;
        case UNIT_VIEW_BUILD:
        case UNIT_VIEW_OVERLAND:
            dy = 0;
            if (mode == UNIT_VIEW_BUILD)
                dy = -7;
            Draw_String(indent + unit_view_x + 51, unit_view_y + dy + 34, "Upkeep");
            if (mode == UNIT_VIEW_BUILD)
                Draw_Unit_Upkeep(indent + unit_view_x + 85, unit_view_y + dy + 33, -type);
            else
                Draw_Unit_Upkeep(indent + unit_view_x + 85, unit_view_y + dy + 33, who);
            break;
        }
        colors[0] = 0xC5;
        colors[1] = 0x0E;
        colors[2] = 0xFF;
        colors[3] = 0x50;
        colors[4] = 0xFF;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        Draw_String(indent + unit_view_x + 8, unit_view_y + 47, "Melee");
        Get_Melee_Icon(battle_unit->weapon_quality, &icon);
        icons_per_row = 15;
        if (mode == UNIT_VIEW_BUILD)
            icons_per_row = 10;
        Draw_Stat_Icons(indent + unit_view_x + 49, unit_view_y + 47, icon, battle_unit->melee, icons_per_row,
            battle_unit->melee_bonus, battle_unit->melee_penalty);
        Draw_String(indent + unit_view_x + 8, unit_view_y + 58, "Range");
        /* only rocks (10s), missiles (20s) and magical attacks (30s) show icons */
        if (battle_unit->ranged_attack_type != RANGED_NONE
            && (battle_unit->ranged_attack_type / 10 == RANGED_KIND_ROCKS
                || battle_unit->ranged_attack_type / 10 == RANGED_KIND_MISSILES
                || battle_unit->ranged_attack_type / 10 == RANGED_KIND_MAGIC)) {
            Get_Range_Icon(battle_unit->ranged_attack_type, &icon);
            Draw_Stat_Icons(indent + unit_view_x + 49, unit_view_y + 58, icon, battle_unit->range, icons_per_row,
                battle_unit->range_bonus, battle_unit->range_penalty);
        }
        Draw_String(indent + unit_view_x + 8, unit_view_y + 68, "Armor");
        Draw_Stat_Icons(indent + unit_view_x + 49, unit_view_y + 68, STAT_ICON_DEFENSE,
            battle_unit->defense, icons_per_row, battle_unit->defense_bonus, battle_unit->defense_penalty);
        Draw_String(indent + unit_view_x + 8, unit_view_y + 79, "Resist");
        Draw_Stat_Icons(indent + unit_view_x + 49, unit_view_y + 79, STAT_ICON_RESISTANCE, battle_unit->resistance,
            icons_per_row, battle_unit->resistance_bonus, battle_unit->resistance_penalty);
        Draw_String(indent + unit_view_x + 8, unit_view_y + 90, "Hits");
        Draw_Hit_Points_Icons(indent + unit_view_x + 49, unit_view_y + 90, STAT_ICON_HITS, battle_unit->hit_points,
            battle_unit->front_figure_damage, icons_per_row, battle_unit->hit_points_bonus);
        Draw_Unit_Abilities(indent + unit_view_x + 8, unit_view_y + 108, list, count, first_shown_ability,
            item_picture_buf);
        break;
    case 0:
        /* the building's picture, centered in the 44 by 36 picture box */
        picture_x = unit_view_x + 6;
        picture_y = unit_view_y + 4;
        Mark_Space(screen_space);
        bitmap = Allocate_Next_Space_Block(screen_space, 500);
        Undo_Space_To_Mark(screen_space);
        Draw_Building_To_Bitmap(cur_city, building, &dx, &dy, &picture_width, &picture_height, bitmap);
        picture_x = picture_x + ((44 - picture_width) / 2 - dx);
        picture_y = picture_y + ((36 - picture_height) / 2 - dy);
        Set_Bitmap_Remap_Flag(bitmap);
        Draw_Bitmap(picture_x, picture_y, bitmap);
        colors[0] = 0xC5;
        colors[1] = 0x0E;
        colors[2] = 0xFF;
        colors[3] = 0x50;
        colors[4] = 0xFF;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        Set_Font_Space_Width(1);
        Far_String_Copy(message_buffer, 0, building_data[building].name);
        if (Get_String_Width(message_buffer) > 100)
            Draw_Wrapped_Text(indent + unit_view_x + 51, unit_view_y + 7, 100, message_buffer, ALIGN_LEFT);
        else
            Draw_String(indent + unit_view_x + 51, unit_view_y + 11, message_buffer);
        Draw_String(indent + unit_view_x + 8, unit_view_y + 47, "Maintenance");
        colors[0] = 0xC5;
        colors[1] = 0xFF;
        Set_Font_Colors(2, colors);
        Set_Font_Style_Outline(2, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        if (building_data[building].maintenance == 0)
            Draw_Number_Right(indent + unit_view_x + 92, unit_view_y + 48, building_data[building].maintenance);
        else {
            num_coins = abs(building_data[building].maintenance);
            for (i = 0; i < num_coins; i++)
                Draw_Picture(indent + unit_view_x + i * 9 + 89, unit_view_y + 49, maintenance_gold_picture);
        }
        List_Building_Allows(building, &num_allows, allows);
        colors[0] = 0xC5;
        colors[1] = 0x0E;
        colors[2] = 0xFF;
        colors[3] = 0x50;
        colors[4] = 0xFF;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        Draw_String(indent + unit_view_x + 8, unit_view_y + 58, "Allows");
        allows_x = indent + unit_view_x + 60;
        allows_y = unit_view_y + 59;
        colors[0] = 0xC5;
        colors[1] = 0xFF;
        Set_Font_Colors(2, colors);
        Set_Font_Style_Outline(2, COLOR_SET_CUSTOM, 0, 0);
        Set_Font_Space_Width(1);
        Set_Font_Line_Spacing(1);
        /* the buildings and unit types (100 + type) it allows, as one sentence */
        strcpy(message_buffer, "");
        num_listed = 0;
        for (i = 0; i < num_allows; i++) {
            Add_List_Separator(&num_listed, num_allows, message_buffer);
            if (allows[i] < PRODUCING_UNIT) {
                Far_String_Copy(text, 0, building_data[allows[i]].name);
                strcat(message_buffer, text);
            } else
                strcat(message_buffer, unit_types[allows[i] - PRODUCING_UNIT].name);
        }
        if (num_allows > 0)
            strcat(message_buffer, ".");
        Draw_Wrapped_Text(allows_x, allows_y, 100, message_buffer, ALIGN_LEFT);
        colors[0] = 0xC5;
        colors[1] = 0x0E;
        colors[2] = 0xFF;
        colors[3] = 0x50;
        colors[4] = 0xFF;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(0xFB);
        Set_Font_Space_Width(2);
        Draw_Wrapped_Text(indent + unit_view_x + 9, unit_view_y + 107, 147, building_description, ALIGN_LEFT);
        break;
    }
}

/*
 * Draws the unit view's Upkeep as gold, mana and food icons in a row, for a unit, or for a unit
 * type that a city can build when unit is the type negated.
 */
void far Draw_Unit_Upkeep(int x, int y, int unit)
{
    int icon_x, icon_y, total, gold, mana;
    register int who = unit;
    int food;

    if (who > -1) {
        gold = Unit_Gold_Upkeep(who);
        mana = Unit_Mana_Upkeep(who);
        /* a normal unit (not fantastic, past the 35 heroes) eats 1 food, unless undead */
        food = 0;
        /* BUG: a Trireme's unit view shows no food in its Upkeep, though it eats 1. The test
           unit_type > UNIT_TRIREME leaves out the Trireme, which Army_Food_Upkeep's > UNIT_HERO_CHOSEN and
           the build screen count. */
        if (!(unit_types[unit_list[who].unit_type].abilities & ABILITY_FANTASTIC) &&
            unit_list[who].unit_type > UNIT_TRIREME)
            food = 1;
        if (unit_list[who].mutations & MUTATION_UNDEAD)
            food = 0;
    } else {
        who = abs(who);
        gold = unit_types[who].upkeep;
        mana = 0;
        food = 1;
    }
    total = gold + mana + food;
    icon_y = y;
    icon_x = x;
    Draw_Resource_Icons(&icon_x, icon_y, total, gold, resource_ten_pictures[RESOURCE_GOLD],
        resource_one_pictures[RESOURCE_GOLD]);
    Draw_Resource_Icons(&icon_x, icon_y, total, mana, resource_ten_pictures[RESOURCE_POWER],
        resource_one_pictures[RESOURCE_POWER]);
    Draw_Resource_Icons(&icon_x, icon_y, total, food, resource_ten_pictures[RESOURCE_FOOD],
        resource_one_pictures[RESOURCE_FOOD]);
}

/*
 * Draws a unit view stat (Melee, Range, Armor, Resist) as a row of icons, per_row to a row and the
 * rest in a second row just below and right: the bonus in gold icons, the penalty's lost points darkened.
 * Changed in CP 1.60 (W646FEAT): a stat of more than two rows of icons is drawn in full instead of
 * cut at two rows.
 */
int far Draw_Stat_Icons(int left, int top, int icon, int value, int per_row, int bonus, int penalty)
{
    int y;
    int second_row;
    int total;
    int x;
    int i;

    total = value + penalty;
    if (total < 1)
        return 0;
    if (per_row * 2 < total) {
        if (per_row * 2 < value) {
            total = per_row * 2;
            penalty = 0;
        } else {
            penalty = per_row * 2 - value;
            total = value + penalty;
        }
    }
    /* from here on bonus and penalty hold the first gold and the first darkened icon */
    bonus = total - bonus;
    penalty = total - penalty;
    x = left;
    y = top;
    if (total > per_row) {
        second_row = total - per_row;
        for (i = 0; i < per_row; i++) {
            if (i >= bonus)
                Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
            else
                Draw_Picture(x, y, stat_icon_pictures[icon]);
            if (i >= penalty)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, RECTANGLE_DARKEN);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
        x = left + 3;
        y = top + 2;
        for (i = 0; i < second_row; i++) {
            if (i + per_row >= bonus)
                Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
            else
                Draw_Picture(x, y, stat_icon_pictures[icon]);
            if (i + per_row >= penalty)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, RECTANGLE_DARKEN);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
    } else {
        for (i = 0; i < total; i++) {
            if (i >= bonus)
                Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
            else
                Draw_Picture(x, y, stat_icon_pictures[icon]);
            if (i >= penalty)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, RECTANGLE_DARKEN);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
    }
}

/*
 * Draws the unit view's Hits as icons, per_row to a row and the rest in a second row just below
 * and right: the bonus in gold icons, the front figure's damage darkened from the end.
 */
int far Draw_Hit_Points_Icons(int left, int top, int icon, int hit_points, int damage, int per_row, int bonus)
{
    int y;
    int first_damaged;
    int row_length;
    int second_row;
    int x;
    int i;

    /* BUG: a unit with more Hits than two rows hold (30) shows fewer of its bonus Hits in gold,
       or none. bonus becomes the first gold icon from hit_points before hit_points is cut to
       per_row * 2, so it falls as many icons later as are cut off. */
    bonus = hit_points - bonus;  /* from here on, the first gold icon */
    if (hit_points < 1)
        return 0;
    if (per_row * 2 < hit_points)
        hit_points = per_row * 2;
    x = left;
    y = top;
    if (hit_points > per_row) {
        row_length = per_row;
        second_row = hit_points - per_row;
        if (damage < second_row) {
            for (i = 0; i < per_row; i++) {
                if (i >= bonus)
                    Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
                else
                    Draw_Picture(x, y, stat_icon_pictures[icon]);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
            x = left + 3;
            y = top + 2;
            first_damaged = second_row - damage;
            for (i = 0; i < second_row; i++) {
                if (i >= bonus - per_row)
                    Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
                else
                    Draw_Picture(x, y, stat_icon_pictures[icon]);
                if (i >= first_damaged)
                    Draw_Rectangle_Effect(x, y, x + 8, y + 7, RECTANGLE_DARKEN);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
        } else {
            /* the damage fills the second row's icons: they go behind, the full row in front */
            for (i = 0; i < second_row; i++) {
                if (i >= bonus - per_row)
                    Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
                else
                    Draw_Picture(x, y, stat_icon_pictures[icon]);
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, RECTANGLE_DARKEN);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
            x = left + 3;
            y = top + 2;
            first_damaged = row_length - (damage - second_row);
            for (i = 0; i < row_length; i++) {
                if (i >= bonus)
                    Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
                else
                    Draw_Picture(x, y, stat_icon_pictures[icon]);
                if (i >= first_damaged)
                    Draw_Rectangle_Effect(x, y, x + 8, y + 7, RECTANGLE_DARKEN);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
        }
    } else {
        first_damaged = hit_points - damage;
        for (i = 0; i < hit_points; i++) {
            if (i >= bonus)
                Draw_Picture(x, y, bonus_stat_icon_pictures[icon]);
            else
                Draw_Picture(x, y, stat_icon_pictures[icon]);
            if (i >= first_damaged)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, RECTANGLE_DARKEN);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
    }
}

/* Sets *icon to the stat_icon_pictures index of the Moves icon for a unit's movement_flags:
   13 for sailing, else 12 for flying, else 13 for swimming, else 11 for walking.
   Changed in CP 1.60 (W538FIX): ships, swimmers, Foresters, Mountaineers and units with Pathfinding
   get their own movement icons, from CP's UNITVIEW.LBX, instead of the walking or swimming one. */
void far Get_Movement_Icon(int movement_flags, int *icon)
{
    int move_icon = STAT_ICON_WALKING;

    /* one test per flag bit, even those that keep the walking icon: the game's code has each */
    if (movement_flags & 0) move_icon = STAT_ICON_WALKING;
    else if (movement_flags & ABILITY_CAVALRY) move_icon = STAT_ICON_WALKING;
    else if (movement_flags & ABILITY_SAILING) move_icon = STAT_ICON_SWIMMING;
    else if (movement_flags & ABILITY_FLYING) move_icon = STAT_ICON_FLYING;
    else if (movement_flags & ABILITY_SWIMMING) move_icon = STAT_ICON_SWIMMING;
    else if (movement_flags & ABILITY_TELEPORTING) move_icon = STAT_ICON_WALKING;
    else if (movement_flags & ABILITY_FORESTER) move_icon = STAT_ICON_WALKING;
    else if (movement_flags & ABILITY_MOUNTAINEER) move_icon = STAT_ICON_WALKING;
    else if (movement_flags & ABILITY_MERGING) move_icon = STAT_ICON_WALKING;
    *icon = move_icon;
}

/*
 * Draws the unit view's page of abilities from start, up to 8 in two columns of four (4 on a hero's
 * first page): each one's frame, picture and name, a hero's item glowing, drawn in item_picture_buf.
 */
void far Draw_Unit_Abilities(int x, int y, struct Ability_List *list, int count, int start, unsigned item_picture_buf)
{
    int num_shown;
    int entry_x;
    int entry_y;
    char colors[5];
    register int i;
    int first = start;

    num_shown = ABILITIES_PER_PAGE;
    if (first + num_shown > count)
        num_shown = count - first;
    if (first == 0 && unit_view_is_hero == 1)
        num_shown = HERO_FIRST_PAGE_ABILITIES;
    colors[0] = 0xC5;
    colors[1] = 0xFF;
    colors[2] = 0x50;
    colors[3] = 0xFF;
    Set_Font_Colors(2, colors);
    Set_Font_Style_Outline(2, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xFB);
    Set_Font_Space_Width(1);
    entry_y = y;
    for (i = 0; i < num_shown; i++) {
        entry_x = x;
        if (num_shown > 4 && i > 3) {
            /* the second column of four */
            entry_x += 107;
            if (i == 4)
                entry_y = y;
        }
        if (list->pictures[i + first] != -1) {
            Draw_Picture(entry_x - 1, entry_y - 1, ability_frame_pictures[i]);
            if (list->enchantments[i + first] == LISTED_ITEM_SLOT) {
                /* a hero's item slot: its item (help_entries holds it) glows over the slot's
                   picture; an empty slot shows its own picture */
                Draw_Picture(entry_x, entry_y, ability_icon_pictures[ICON_ITEM]);
                /* BUG: a hero holding item 0, the first item made, shows it in its slot without
                   its glow. The test help_entries > 0 takes item 0 for an empty slot, whose help
                   entry is negative. */
                if (list->help_entries[i + first] > 0) {
                    Draw_Glowing_Item(list->help_entries[i + first], item_picture_buf);
                    Draw_Bitmap_Clipped(entry_x - 2, entry_y - 2, item_picture_buf);
                } else
                    Draw_Picture(entry_x, entry_y, list->pictures[i + first]);
            } else
                Draw_Picture(entry_x, entry_y, list->pictures[i + first]);
        }
        Draw_String(entry_x + 19, entry_y + 5, list->names[i + first]);
        entry_y += 17;
    }
    Advance_Item_Glow();
}

/*
 * Adds the unit view's controls for the abilities page from start that Draw_Unit_Abilities draws, and its
 * up and down arrows: an item's picture and name controls, or an ability's with its enchantment.
 */
void far Add_Ability_Controls(int x, int y, struct Ability_List *list, int count, int start)
{
    int num_shown;
    int entry_x;
    int item_slot;
    register int i;
    int entry_y;

    Clear_Ability_Controls();
    num_shown = ABILITIES_PER_PAGE;
    if (start + num_shown > count)
        num_shown = count - start;
    if (first_shown_ability == 0 && unit_view_is_hero == 1)
        num_shown = HERO_FIRST_PAGE_ABILITIES;
    Add_Ability_Arrow_Buttons(x + 196, y - 3);
    item_slot = 0;
    entry_y = y;
    for (i = 0; i < num_shown; i++) {
        entry_x = x;
        if (num_shown > 4 && i > 3) {
            /* the second column of four */
            entry_x += 107;
            if (i == 4)
                entry_y = y;
        }
        if (list->enchantments[i + start] == LISTED_ITEM_SLOT) {
            item_picture_controls[item_slot] = Add_Picture_Area(entry_x, entry_y, list->pictures[i + start], "", -1);
            item_name_controls[item_slot] = Add_Click_Area(entry_x + 19, entry_y + 5, entry_x + 93,
                entry_y + 13, "", -1);
            item_slot++;
        } else {
            ability_picture_controls[i] = Add_Picture_Area(entry_x, entry_y, list->pictures[i + start], "",
                list->help_entries[i + start]);
            ability_name_controls[i] = Add_Click_Area(entry_x + 19, entry_y + 5, entry_x + 93, entry_y + 13, "",
                list->help_entries[i + start]);
            shown_ability_enchantments[i] = list->enchantments[i + start];
        }
        entry_y += 17;
    }
}

/* Sets the help of the unit view's abilities page shown, in help_regions counted from first_region:
   its entries at +15 (+11 on a hero's first page), and none for the up/down arrows (+7, +8) unless it scrolls. */
void far Set_Ability_Help(struct Ability_List *list, int count, int first_region)
{
    int num_shown;
    register int i;
    int region = first_region;

    if (abilities_scroll != 1) {
        help_regions[region + 7].help_entry = HELP_NONE;
        help_regions[region + 8].help_entry = HELP_NONE;
    }
    num_shown = ABILITIES_PER_PAGE;
    if (first_shown_ability + num_shown > count)
        num_shown = count - first_shown_ability;
    if (first_shown_ability == 0 && unit_view_is_hero == 1)
        num_shown = HERO_FIRST_PAGE_ABILITIES;
    for (i = 0; i < 12; i++)
        help_regions[region + i + 11].help_entry = HELP_NONE;
    for (i = 0; i < num_shown; i++) {
        if (list->enchantments[i + first_shown_ability] == LISTED_ITEM_SLOT) {
            /* an item slot: only an empty one, its help entry negated, gets help here */
            if (list->help_entries[i + first_shown_ability] < 0)
                help_regions[region + i + 11].help_entry = abs(list->help_entries[i + first_shown_ability]);
        } else if (first_shown_ability == 0 && unit_view_is_hero == 1)
            help_regions[region + i + 11].help_entry = list->help_entries[i + first_shown_ability];
        else
            help_regions[region + i + 15].help_entry = list->help_entries[i + first_shown_ability];
    }
}

/* Adds the up and down arrow buttons of the unit view's abilities, when they scroll; else none. */
void far Add_Ability_Arrow_Buttons(register int x, register int y)
{
    ability_up_control = NO_CONTROL;
    ability_down_control = NO_CONTROL;
    if (abilities_scroll == 1) {
        ability_up_control = Add_Button(x, y, "", ability_up_arrow_picture, "U", -1);
        ability_down_control = Add_Button(x, y + 63, "", ability_down_arrow_picture, "D", -1);
    }
}

/* Clears the unit view's ability controls to NO_CONTROL: each shown ability's picture and name
   controls and its enchantment, the up and down arrows, and the hero's item slots' controls. */
void far Clear_Ability_Controls(void)
{
    int i;

    for (i = 0; i < ABILITIES_PER_PAGE; i++) {
        ability_picture_controls[i] = NO_CONTROL;
        ability_name_controls[i] = NO_CONTROL;
        shown_ability_enchantments[i] = LISTED_NONE;
    }
    ability_up_control = NO_CONTROL;
    ability_down_control = NO_CONTROL;
    for (i = 0; i < NUM_HERO_ITEMS; i++) {
        item_picture_controls[i] = NO_CONTROL;
        item_name_controls[i] = NO_CONTROL;
    }
}

/* Pages the abilities of a unit view (Run_Unit_View's, the build screen's, the hero offer's) down or up, wrapping
   round, when input is its down or up arrow, and sets *num_shown to how many abilities the page shown holds
   (4 on a hero's first page). */
void far Scroll_Unit_Abilities(int input, int *num_shown)
{
    if (input == ability_down_control) {
        Play_Click_Sound();
        if (first_shown_ability == 0 && unit_view_is_hero == 1)
            first_shown_ability += HERO_FIRST_PAGE_ABILITIES;
        else
            first_shown_ability += ABILITIES_PER_PAGE;
        if (first_shown_ability >= num_abilities)
            first_shown_ability = 0;
    }
    if (input == ability_up_control) {
        Play_Click_Sound();
        if (first_shown_ability == 0 && unit_view_is_hero == 1) {
            first_shown_ability = ((num_abilities - HERO_FIRST_PAGE_ABILITIES) / ABILITIES_PER_PAGE) *
                ABILITIES_PER_PAGE +
                HERO_FIRST_PAGE_ABILITIES;
            if (first_shown_ability != HERO_FIRST_PAGE_ABILITIES && first_shown_ability == num_abilities)
                first_shown_ability -= ABILITIES_PER_PAGE;
        } else
            first_shown_ability -= ABILITIES_PER_PAGE;
        if (first_shown_ability < 0) {
            if (first_shown_ability == -HERO_FIRST_PAGE_ABILITIES && unit_view_is_hero == 1)
                first_shown_ability = 0;
            else
                /* BUG: a unit of 16, 24, 32 or 40 abilities, paged up from its first page, shows
                   an empty page past its last. (num_abilities / 8) * 8 is num_abilities itself
                   when it is a multiple of 8; the hero's wrap above steps back 8 for this case.
                   Fixed in CP 1.60. */
                first_shown_ability = (num_abilities / ABILITIES_PER_PAGE) * ABILITIES_PER_PAGE;
        }
    }
    *num_shown = ABILITIES_PER_PAGE;
    if (first_shown_ability + *num_shown > num_abilities)
        *num_shown = num_abilities - first_shown_ability;
    if (first_shown_ability == 0 && unit_view_is_hero == 1)
        *num_shown = HERO_FIRST_PAGE_ABILITIES;
}

/* Sets *icon to the stat_icon_pictures index of the Melee icon for a unit's weapon_quality. */
void far Get_Melee_Icon(int weapon_quality, int *icon)
{
    int quality = weapon_quality;  /* the copy is in the game's code */

    if (quality > QUALITY_NORMAL) {
        switch (quality) {
        case QUALITY_MAGIC: *icon = STAT_ICON_MAGIC_WEAPON; break;
        case QUALITY_MITHRIL: *icon = STAT_ICON_MITHRIL; break;
        case QUALITY_ADAMANTIUM: *icon = STAT_ICON_ADAMANTIUM; break;
        default: *icon = STAT_ICON_MELEE; break;
        }
    } else
        *icon = STAT_ICON_MELEE;
}

/* Sets *icon to the stat_icon_pictures index of the Range icon for a unit's ranged_attack_type:
   a magical attack, rocks or bullets, else a bow; also Thrown and Fire Breath, Lightning Breath or
   Stoning Gaze, which no caller passes. */
void far Get_Range_Icon(int ranged_attack_type, int *icon)
{
    switch (ranged_attack_type) {
    case RANGED_THROWN: *icon = STAT_ICON_THROWN; break;
    case RANGED_LIGHTNING: case RANGED_FIREBALL: case RANGED_ILLUSION: case RANGED_DEATH_BOLT:
    case RANGED_ICE_BOLT: case RANGED_HOLY: case RANGED_DARK_ELF: case RANGED_SPRITE:
    case RANGED_NATURE: *icon = STAT_ICON_MAGICAL; break;
    case RANGED_FIRE_BREATH: case RANGED_LIGHTNING_BREATH: case RANGED_STONING_GAZE: *icon = STAT_ICON_BREATH; break;
    case RANGED_ROCK: case RANGED_CANNON: case RANGED_SLING: case RANGED_MISSILE_22: *icon = STAT_ICON_ROCK; break;
    default: *icon = STAT_ICON_BOW; break;
    }
}

/* Sets up the HIRE panel's unit view of a hero or mercenary on offer: ability_count abilities, scrolling
   if they need it; a hero's portrait is loaded and its list starts past the level and item slots. */
void far Init_Hire_View_Abilities(int unit, int ability_count)
{
    first_shown_ability = 0;
    abilities_scroll = 0;
    num_abilities = ability_count;
    unit_view_is_hero = 0;
    if (unit_list[unit].hero_idx != -1) {
        unit_view_is_hero = 1;
        first_shown_ability = HERO_FIRST_PAGE_ABILITIES;
        hero_portrait_pic = Append_LBX_Entry_To_Space("PORTRAIT",
            unit_types[unit_list[unit].unit_type].building_1_or_portrait, screen_space);
    }
    if (unit_view_is_hero == 1 && num_abilities > HERO_FIRST_PAGE_ABILITIES)
        abilities_scroll = 1;
    if (num_abilities > ABILITIES_PER_PAGE)
        abilities_scroll = 1;
    unit_view_first_draw = 0;
}

/* Sets up the build screen's unit view for the choice shown, no unit (so no hero): ability_count
   abilities (0 for a building), first page, no scrolling; Init_Hire_View_Abilities does it for a unit. */
void far Init_Build_View_Abilities(int ability_count)
{
    first_shown_ability = 0;
    abilities_scroll = 0;
    num_abilities = ability_count;
    unit_view_is_hero = 0;
    unit_view_first_draw = 0;
}
