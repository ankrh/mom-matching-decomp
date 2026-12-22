/*
 * FUN_52040: loads the unit's portrait (a hero picture or a PORTRAIT entry), then runs the unit information screen FUN_5219F for it.
 * FUN_520E4: prepares the unit portrait and displays its information screen with the alternate screen setup.
 * FUN_5219F: displays a unit information screen and handles ability selection and unit dismissal.
 * FUN_529D6: draws the unit information screen and its available buttons.
 * FUN_52AB9: draws the information panel for a unit (name, moves, upkeep, combat stats) or, in mode 0, for a city's build choice (cost, maintenance and what a building allows).
 * FUN_538A9: draws three components of a unit's upkeep using their combined total.
 * FUN_539B1: draws a row of stat icons (base plus bonus, wrapping into a second offset row past the width), with lost ones in the alternate icon and bonus ones boxed.
 * FUN_53B82: draws a row of stat icons (total capped at twice the width, overflow drawn in a second offset row), the last `lost` in the alternate icon and the last `marked` boxed.
 * Get_Movement_Icon: gives the Moves icon (walking, flying or water) for a unit's movement flags.
 * FUN_53E75: draws up to 8 entries (4 on the first page when unit_view_is_hero is 1) of an Ability_List list from start in two columns of four: each entry's ability_frame_pictures frame and icon (an item picture via FUN_61AD4/FUN_1530B for -99 entries) and its name.
 * FUN_54033: creates the click areas for the Ability_List list entries FUN_53E75 draws (same paging and two-column layout) and the up/down controls: icon and name areas in item_picture_controls/item_name_controls for -99 entries, else in ability_picture_controls/ability_name_controls with the entry's f_4B0 kept in shown_ability_enchantments.
 * Set_Ability_Help: sets the help regions of the abilities page shown and of its up/down arrows.
 * FUN_54314: initializes and, when enabled, creates the up and down controls.
 * Clear_Ability_Controls: clears the abilities list's controls (ability and item click areas, arrows) to none.
 * FUN_543D4: handles list navigation and determines the number of entries to display.
 * Get_Melee_Icon: gives the Melee icon for a unit's weapon quality (normal, magic, mithril, adamantium).
 * Get_Range_Icon: gives the Range icon for a unit's ranged attack type.
 * FUN_5458B: initializes unit information state and loads a portrait when the unit has one.
 * Init_Build_View_Abilities: sets up the unit view's abilities list for a build choice (no unit, no hero), first page.
 */
#include "MOM.H"
int unit_view_no_zoom;     /* 1 opened in place (combat); 0 zoomed out from a rectangle, its hatching redrawn */
int unit_view_is_hero;     /* 1 for a hero: the first page holds 4 abilities beside the item slots */
int unit_view_first_draw;     /* 1 while drawing the view the first time: the panel is cleared first */
int unit_figure_picture;
int ability_down_control;
int ability_up_control;
int unit_dismiss_control;
int unit_view_ok_control;
int unit_view_screen_control;
int unit_view_button_panel_control;
int unit_view_panel_control;
int first_shown_ability;     /* index of the first ability shown */
int abilities_scroll;     /* 1 when the abilities need more than one page: up and down arrows shown */
int num_abilities;
struct Ability_List *unit_abilities;
long shown_ability_enchantments[8]; /* each shown ability's enchantments entry; -1000 none */
int item_name_controls[3];
int item_picture_controls[3];
int ability_name_controls[8];
int ability_picture_controls[8];
int unit_item_picture_buf;
int unit_view_unit;
int unit_view_mode;     /* 0 a city's build choice, 1 overland (Ok, Dismiss), 2 combat (no buttons) */
int unit_view_y;
int unit_view_x;
void far FUN_52040(int x, int y, int a, int b, int c, int d, int mode, int unit)
{
    FUN_3A64E();
    Mark_Space(screen_space);
    FUN_6A2A4();
    if (unit_list[unit].unit_type > 0x22)
        FUN_6A2D5(unit, 0);
    else
        hero_portrait_pic = FUN_08283("PORTRAIT", unit_types[unit_list[unit].unit_type].building_1_or_portrait, screen_space);
    unit_view_no_zoom = 1;
    FUN_5219F(x, y, a, b, c, d, mode, unit);
    Undo_Space_To_Mark(screen_space);
    FUN_3A681();
}

void far FUN_520E4(int x, int y, int a, int b, int c, int d, int mode, int unit)
{
    int result;
    register int i = unit;
    FUN_3A64E();
    result = FUN_07D1E(screen_space, 1);
    Mark_Space(screen_space);
    FUN_6A2A4();
    unit_view_no_zoom = 0;
    if (unit_list[i].unit_type > 0x22)
        FUN_6A2D5(i, 0);
    else
        hero_portrait_pic = FUN_08283("PORTRAIT", unit_types[unit_list[i].unit_type].building_1_or_portrait, screen_space);
    FUN_5219F(x, y, a, b, c, d, mode, i);
    Undo_Space_To_Mark(screen_space);
    FUN_3A631();
}

void far FUN_5219F(int x, int y, int a, int b, int c, int d, int mode, int unit)
{
    int done, result, input, secondary, flag, count, redraw, selected, key1, key2;
    register int i;
    unit_view_x = x;
    unit_view_y = y;
    unit_view_mode = mode;
    unit_view_unit = unit;
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_529D6, 1);
    Clear_Help_Regions();
    FUN_7B484(mode);
    num_abilities = 0;
    switch (mode) {
    case 1:
    case 2:
        List_Unit_Abilities(unit_view_unit, unit_abilities, &num_abilities);
        break;
    }
    first_shown_ability = 0;
    abilities_scroll = 0;
    unit_view_is_hero = 0;
    if (unit_list[unit_view_unit].hero_idx != -1)
        unit_view_is_hero = 1;
    if (unit_view_is_hero == 1 && num_abilities > 4)
        abilities_scroll = 1;
    if (num_abilities > 8)
        abilities_scroll = 1;
    flag = 1;
    if (mode == 2)
        flag = 0;
    FUN_138DC(unit_view_background_picture);
    Apply_Palette();
    Flag_Palette_Range(0xf4, 0xff);
    Build_Remap_Tables();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Set_Input_Delay(4);
    unit_view_first_draw = 1;
    Set_Draw_To_Back_Page();
    FUN_529D6();
    if (unit_view_no_zoom == 0)
        FUN_D119D(unit_view_x, unit_view_y, unit_view_x + 0xd9, unit_view_y + 0xb8,
                  unit_view_x, unit_view_y, unit_view_x + 0x11a, unit_view_y + 0xb8,
                  a, b, c, d, 1);
    unit_view_first_draw = 0;
    Set_Ability_Help(unit_abilities, num_abilities, 0);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        FUN_54033(unit_view_x + 8, unit_view_y + 0x6c, unit_abilities, num_abilities, first_shown_ability);
        ((void (far *)(int, int, int, int))Set_Font)(4, 4, 0, 0);
        Set_Text_Background_Color(0xcb);
        unit_view_ok_control = -1000;
        if (mode != 2)
            unit_view_ok_control = FUN_1DB79(unit_view_x + 0xde, unit_view_y + 0xa2,
                               "Ok", blank_button_picture, "O", -1);
        unit_dismiss_control = -1000;
        if (mode == 1)
            unit_dismiss_control = FUN_1DB79(unit_view_x + 0xde, unit_view_y + 0x8f,
                               "Dismiss", blank_button_picture, "D", -1);
        unit_view_panel_control = Add_Click_Area(unit_view_x, unit_view_y, unit_view_x + 0xd9,
                           unit_view_y + 0xb8, "", -1);
        unit_view_button_panel_control = -1000;
        if (mode != 2)
            unit_view_button_panel_control = Add_Click_Area(unit_view_x + 0xd5, unit_view_y + 0x85,
                               unit_view_x + 0x118, unit_view_y + 0xb7, "", -1);
        unit_view_screen_control = Add_Click_Area(0, 0, 0x13f, 0xc7, "", -1);
        key1 = Add_Hotkey("\x1b");
        key2 = Add_Hotkey("X");
        Set_Ability_Help(unit_abilities, num_abilities, 0);
        input = FUN_1FC38();
        secondary = Get_Hovered_Control();
        if (input == key2) {}
        FUN_543D4(input, &count);
        for (i = 0; i < 3; i++) {
            if (-item_picture_controls[i] == input || -item_name_controls[i] == input) {
                FUN_071FF();
                selected = wizard_records[unit_list[unit_view_unit].owner].heroes[unit_list[unit_view_unit].hero_idx].items[i];
                if (selected != -1) {
                    Clear_Help_Regions();
                    FUN_616D0(selected, unit_view_x + 0x10, unit_view_y + 0x74 + (i + 1) * 17);
                    Disable_Redraw_Routine();
                    Set_Redraw_Routine(FUN_529D6, 1);
                    Set_Input_Delay(2);
                    redraw = 1;
                    Undo_Space_To_Mark(screen_space);
                    Mark_Space(screen_space);
                    FUN_6A2A4();
                    if (unit_list[unit_view_unit].unit_type > 0x22)
                        FUN_6A2D5(unit_view_unit, 0);
                    else
                        hero_portrait_pic = FUN_08283("PORTRAIT", unit_types[unit_list[unit_view_unit].unit_type].building_1_or_portrait, screen_space);
                    List_Unit_Abilities(unit_view_unit, unit_abilities, &num_abilities);
                    if (first_shown_ability >= num_abilities)
                        first_shown_ability -= 8;
                    abilities_scroll = 0;
                    if (unit_view_is_hero == 1 && num_abilities > 4)
                        abilities_scroll = 1;
                    if (num_abilities > 8)
                        abilities_scroll = 1;
                    FUN_7B484(mode);
                    Set_Ability_Help(unit_abilities, num_abilities, 0);
                }
                break;
            }
        }
        for (i = 0; i < count && flag == 1; i++) {
            if (ability_picture_controls[i] == input || ability_name_controls[i] == input) {
                if (shown_ability_enchantments[i] != -1L && shown_ability_enchantments[i] != -99L) {
                FUN_071FF();
                Clear_Help_Regions();
                result = FUN_6A7C0(unit_view_unit, shown_ability_enchantments[i], text_buf);
                if (result == 1) {
                    done = -1;
                    FUN_46F75(human_player, &map_view_x, &map_view_y, &map_plane);
                } else {
                    Disable_Redraw_Routine();
                    Set_Redraw_Routine(FUN_529D6, 1);
                    redraw = 1;
                    Undo_Space_To_Mark(screen_space);
                    Mark_Space(screen_space);
                    FUN_6A2A4();
                    if (unit_list[unit_view_unit].unit_type > 0x22)
                        FUN_6A2D5(unit_view_unit, 0);
                    else
                        hero_portrait_pic = FUN_08283("PORTRAIT", unit_types[unit_list[unit_view_unit].unit_type].building_1_or_portrait, screen_space);
                    Load_Battle_Unit(unit_view_unit, battle_unit);
                    List_Unit_Abilities(unit_view_unit, unit_abilities, &num_abilities);
                    if (first_shown_ability >= num_abilities)
                        first_shown_ability -= 8;
                    abilities_scroll = 0;
                    if (unit_view_is_hero == 1 && num_abilities > 4)
                        abilities_scroll = 1;
                    if (num_abilities > 8)
                        abilities_scroll = 1;
                    FUN_7B484(mode);
                    Set_Ability_Help(unit_abilities, num_abilities, 0);
                }
                break;
                }
            }
        }
        if (input == unit_dismiss_control) {
            FUN_071FF();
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
            if (FUN_CF300(text_buf) == 1) {
                done = 1;
                FUN_45A73(unit_view_unit);
                FUN_485E0(human_player);
                FUN_485E9(human_player, &map_view_x, &map_view_y, map_plane,
                          unit_list[unit_view_unit].x, unit_list[unit_view_unit].y);
                FUN_4E310();
                Clear_Group_Draw_Priority();
            }
            Disable_Redraw_Routine();
            Set_Redraw_Routine(FUN_529D6, 1);
            FUN_7B484(mode);
            Set_Ability_Help(unit_abilities, num_abilities, 0);
            redraw = 1;
        }
        if (input == unit_view_screen_control || input == unit_view_ok_control || input == key1) {
            FUN_071FF();
            done = -1;
        }
        if (done == 0 && redraw == 0) {
            Restore_Back_Page_From_Page_2();
            FUN_529D6();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    screen_transition = 3;
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
}

void far FUN_529D6()
{
    if (unit_view_no_zoom == 0)
        FUN_D1503();
    FUN_52AB9(unit_view_x, unit_view_y, unit_view_mode, unit_view_unit, unit_abilities, num_abilities, unit_item_picture_buf);
    if (unit_view_mode != 2) {
        FUN_13D2C(blank_button_picture, 0);
        FUN_13913(unit_view_x + 0xde, unit_view_y + 0xa2, blank_button_picture);
        FUN_13D2C(blank_button_picture, 0);
        FUN_13913(unit_view_x + 0xde, unit_view_y + 0x8f, blank_button_picture);
    }
    if (abilities_scroll == 1) {
        FUN_13D2C(ability_up_arrow_picture, 0);
        FUN_13913(unit_view_x + 0xcc, unit_view_y + 0x69, ability_up_arrow_picture);
        FUN_13D2C(ability_down_arrow_picture, 0);
        FUN_13913(unit_view_x + 0xcc, unit_view_y + 0xa8, ability_down_arrow_picture);
    }
}

void far FUN_52AB9(int x, int y, int mode, int unit, struct Ability_List *a, int b, int c)
{
    int i, k, icon;
    unsigned w;
    int ax, ay, cost, owner, u, u2, count, kind, race, n, px, py;
    char colors[5];
    int color, type, t, off, pw, ph, pic;
    int list[9];
    char buf[20];
    register int xoff;
    register int m = mode;
    unit_view_x = x;
    unit_view_y = y;
    u = unit;
    u2 = unit;
    Set_Draw_To_Back_Page();
    if (unit_view_first_draw == 1)
        VGA_Fill_Rectangle(unit_view_x, unit_view_y, unit_view_x + 0x119, unit_view_y + 0xb7, 0);
    if (m == 0)
        FUN_13913(unit_view_x, unit_view_y, build_view_background_picture);
    else {
        FUN_13913(unit_view_x, unit_view_y, unit_view_background_picture);
        if (m != 2)
            FUN_13913(unit_view_x + 0xd5, unit_view_y + 0x85, unit_view_button_panel_picture);
    }
    kind = m;
    if (m == 0) {
        if (u >= 100) {
            u = u - 100;
            type = u;
            kind = 1;
        } else
            kind = 0;
    } else
        type = unit_list[u].unit_type;
    unit_view_is_hero = 0;
    if (m != 0 && unit_list[u].hero_idx != -1)
        unit_view_is_hero = 1;
    colors[0] = 0xc5;
    colors[1] = 0xff;
    Set_Font_Colors(1, colors);
    Set_Font_Style_Outline(1, 0xf, 0, 0);
    Set_Text_Shadow_Color(0xfb);
    xoff = 0;
    if (m == 0) {
        w = city_list[cur_city].producing;
        city_list[cur_city].producing = unit;
        cost = FUN_C1257(cur_city);
        city_list[cur_city].producing = w;
        xoff = 4;
        Draw_String(xoff + unit_view_x + 0x33, unit_view_y + 0x22, "Cost");
        itoa(cost, message_buffer, 10);
        if (kind == 1) {
            strcat(message_buffer, "(");
            itoa(unit_types[type].cost, buf, 10);
            strcat(message_buffer, buf);
            strcat(message_buffer, ")");
        }
        Draw_String(xoff + unit_view_x + 0x49, unit_view_y + 0x22, message_buffer);
    }
    switch (kind) {
    case 1:
    case 2:
        colors[0] = 0xc5;
        colors[1] = 0x0e;
        colors[2] = 0xff;
        colors[3] = 0x50;
        colors[4] = 0xff;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, 0xf, 0, 0);
        Set_Text_Shadow_Color(0xfb);
        if (m != 0 && unit_list[u].hero_idx != -1) {
            owner = unit_list[u].owner;
            FUN_13913(unit_view_x + 9, unit_view_y + 7, hero_portrait_pic);
            FUN_13913(unit_view_x + 8, unit_view_y + 6, hero_portrait_frame_picture);
            Draw_String(unit_view_x + 0x33, unit_view_y + 6, wizard_records[owner].heroes[unit_list[u].hero_idx].name);
            Draw_String(unit_view_x + 0x33, unit_view_y + 0x11, "The");
            Draw_String(unit_view_x + 0x4b, unit_view_y + 0x11, unit_types[type].name);
        } else {
            if (battle_unit->transport_capacity > 0 || (m == 1 &&
                Square_Is_Sailable(unit_list[u].x, unit_list[u].y, unit_list[u].plane) == 1))
                FUN_13913(xoff + unit_view_x + 6, unit_view_y + 0x12, unit_water_backdrop);
            else {
                FUN_13D2C(unit_land_backdrop, 0);
                FUN_13913(xoff + unit_view_x + 5, unit_view_y + 5, unit_land_backdrop);
            }
            FUN_6A454(xoff + unit_view_x + 0xb, unit_view_y - 3, u, m);
            if (m != 0 && (battle_unit->immunities & 0x8000)) {
                race = battle_unit->race;
                t = type;
                if (race >= 15) {
                    Draw_String(xoff + unit_view_x + 0x33, unit_view_y + 0xb, city_spell_names[race - 21]);
                    w = Get_String_Width(city_spell_names[race - 21]);
                } else {
                    Draw_String(xoff + unit_view_x + 0x33, unit_view_y + 0xb, race_types[race].name);
                    w = Get_String_Width(race_types[race].name);
                }
                Draw_String(xoff + unit_view_x + w + 0x38, unit_view_y + 0xb, unit_types[t].name);
            } else {
                w = type;
                if (m != 0) {}
                off = 0;
                if (m == 0)
                    off = -4;
                Draw_String(xoff + unit_view_x + 0x33, unit_view_y + off + 0xb, unit_types[w].name);
            }
        }
        colors[0] = 0xc5;
        colors[1] = 0xff;
        Set_Font_Colors(1, colors);
        Set_Font_Style_Outline(1, 0xf, 0, 0);
        Set_Text_Shadow_Color(0xfb);
        off = 0;
        if (m == 0)
            off = -7;
        Draw_String(xoff + unit_view_x + 0x33, unit_view_y + off + 0x1b, "Moves");
        Get_Movement_Icon((signed char)battle_unit->movement_flags, &w);
        t = 0;
        for (i = 0; i < battle_unit->moves / 2; i++) {
            FUN_13913(xoff + unit_view_x + t + 0x54, unit_view_y + off + 0x19, stat_icon_pictures[w]);
            t += 8;
        }
        if (m != 0) {
            w = type;
            if (spell_data[111].f_20.w == w) {
                Draw_String(xoff + unit_view_x + 0x79, unit_view_y + 0x1b, "Heads");
                Draw_Number_Right(xoff + unit_view_x + 0x99, unit_view_y + 0x1b, battle_unit->figures);
            }
        }
        switch (m) {
        case 2:
            Draw_String(unit_view_x + 0x33, unit_view_y + 0x22, "Damage");
            Draw_Number_Right(unit_view_x + 0x5a, unit_view_y + 0x22, battle_unit->front_figure_damage);
            break;
        case 0:
        case 1:
            off = 0;
            if (m == 0)
                off = -7;
            Draw_String(xoff + unit_view_x + 0x33, unit_view_y + off + 0x22, "Upkeep");
            if (m == 0)
                FUN_538A9(xoff + unit_view_x + 0x55, unit_view_y + off + 0x21, -type);
            else
                FUN_538A9(xoff + unit_view_x + 0x55, unit_view_y + off + 0x21, u);
            break;
        }
        colors[0] = 0xc5;
        colors[1] = 0x0e;
        colors[2] = 0xff;
        colors[3] = 0x50;
        colors[4] = 0xff;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, 0xf, 0, 0);
        Set_Text_Shadow_Color(0xfb);
        Draw_String(xoff + unit_view_x + 8, unit_view_y + 0x2f, "Melee");
        Get_Melee_Icon(battle_unit->weapon_quality, &icon);
        color = 0xf;
        if (m == 0)
            color = 10;
        FUN_539B1(xoff + unit_view_x + 0x31, unit_view_y + 0x2f, icon, battle_unit->melee, color,
                  battle_unit->melee_bonus, battle_unit->melee_penalty);
        Draw_String(xoff + unit_view_x + 8, unit_view_y + 0x3a, "Range");
        if (battle_unit->ranged_attack_type != -1 && (battle_unit->ranged_attack_type / 10 == 1 ||
            battle_unit->ranged_attack_type / 10 == 2 || battle_unit->ranged_attack_type / 10 == 3)) {
            Get_Range_Icon(battle_unit->ranged_attack_type, &icon);
            FUN_539B1(xoff + unit_view_x + 0x31, unit_view_y + 0x3a, icon, battle_unit->range, color,
                      battle_unit->range_bonus, battle_unit->range_penalty);
        }
        Draw_String(xoff + unit_view_x + 8, unit_view_y + 0x44, "Armor");
        FUN_539B1(xoff + unit_view_x + 0x31, unit_view_y + 0x44, 9, battle_unit->defense, color,
                  battle_unit->defense_bonus, battle_unit->defense_penalty);
        Draw_String(xoff + unit_view_x + 8, unit_view_y + 0x4f, "Resist");
        FUN_539B1(xoff + unit_view_x + 0x31, unit_view_y + 0x4f, 0xe, battle_unit->resistance, color,
                  battle_unit->resistance_bonus, battle_unit->resistance_penalty);
        Draw_String(xoff + unit_view_x + 8, unit_view_y + 0x5a, "Hits");
        FUN_53B82(xoff + unit_view_x + 0x31, unit_view_y + 0x5a, 10, battle_unit->hit_points, battle_unit->front_figure_damage,
                  color, battle_unit->hit_points_bonus);
        FUN_53E75(xoff + unit_view_x + 8, unit_view_y + 0x6c, a, b, first_shown_ability, c);
        break;
    case 0:
        px = unit_view_x + 6;
        py = unit_view_y + 4;
        Mark_Space(screen_space);
        pic = FUN_07E1C(screen_space, 500);
        Undo_Space_To_Mark(screen_space);
        FUN_3CCCF(cur_city, u2, &t, &off, &pw, &ph, pic);
        px = px + ((0x2c - pw) / 2 - t);
        py = py + ((0x24 - ph) / 2 - off);
        Set_Bitmap_Remap_Flag(pic);
        FUN_152D2(px, py, pic);
        colors[0] = 0xc5;
        colors[1] = 0x0e;
        colors[2] = 0xff;
        colors[3] = 0x50;
        colors[4] = 0xff;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, 0xf, 0, 0);
        Set_Text_Shadow_Color(0xfb);
        Set_Font_Space_Width(1);
        Far_String_Copy(message_buffer, 0, &building_data[u2]);
        if (Get_String_Width(message_buffer) > 100)
            FUN_0E3D1(xoff + unit_view_x + 0x33, unit_view_y + 7, 100, message_buffer, 0);
        else
            Draw_String(xoff + unit_view_x + 0x33, unit_view_y + 0xb, message_buffer);
        Draw_String(xoff + unit_view_x + 8, unit_view_y + 0x2f, "Maintenance");
        colors[0] = 0xc5;
        colors[1] = 0xff;
        Set_Font_Colors(2, colors);
        Set_Font_Style_Outline(2, 0xf, 0, 0);
        Set_Text_Shadow_Color(0xfb);
        if (building_data[u2].maintenance == 0)
            Draw_Number_Right(xoff + unit_view_x + 0x5c, unit_view_y + 0x30, building_data[u2].maintenance);
        else {
            n = abs(building_data[u2].maintenance);
            for (i = 0; i < n; i++)
                FUN_13913(xoff + unit_view_x + i * 9 + 0x59, unit_view_y + 0x31, maintenance_gold_picture);
        }
        List_Building_Allows(u2, &count, list);
        colors[0] = 0xc5;
        colors[1] = 0x0e;
        colors[2] = 0xff;
        colors[3] = 0x50;
        colors[4] = 0xff;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, 0xf, 0, 0);
        Set_Text_Shadow_Color(0xfb);
        Draw_String(xoff + unit_view_x + 8, unit_view_y + 0x3a, "Allows");
        ax = xoff + unit_view_x + 0x3c;
        ay = unit_view_y + 0x3b;
        colors[0] = 0xc5;
        colors[1] = 0xff;
        Set_Font_Colors(2, colors);
        Set_Font_Style_Outline(2, 0xf, 0, 0);
        Set_Font_Space_Width(1);
        Set_Font_Line_Spacing(1);
        strcpy(message_buffer, "");
        k = 0;
        for (i = 0; i < count; i++) {
            Add_List_Separator(&k, count, message_buffer);
            if (list[i] < 100) {
                Far_String_Copy(buf, 0, &building_data[list[i]]);
                strcat(message_buffer, buf);
            } else
                strcat(message_buffer, unit_types[list[i] - 100].name);
        }
        if (count > 0)
            strcat(message_buffer, ".");
        FUN_0E3D1(ax, ay, 100, message_buffer, 0);
        colors[0] = 0xc5;
        colors[1] = 0x0e;
        colors[2] = 0xff;
        colors[3] = 0x50;
        colors[4] = 0xff;
        Set_Font_Colors(4, colors);
        Set_Font_Style_Outline(4, 0xf, 0, 0);
        Set_Text_Shadow_Color(0xfb);
        Set_Font_Space_Width(2);
        FUN_0E3D1(xoff + unit_view_x + 9, unit_view_y + 0x6b, 0x93, building_description, 0);
        break;
    }
}

void far FUN_538A9(int x, int y, int unit)
{
    int xpos, ypos, total, base, extra;
    register int i = unit;
    register int bonus;
    if (i > -1) {
        base = Unit_Gold_Upkeep(i);
        extra = Unit_Mana_Upkeep(i);
        bonus = 0;
        if (!(unit_types[unit_list[i].unit_type].abilities & 1) && unit_list[i].unit_type > 0x23)
            bonus = 1;
        if (unit_list[i].mutations & 0x20)
            bonus = 0;
    } else {
        i = abs(i);
        base = unit_types[i].upkeep;
        extra = 0;
        bonus = 1;
    }
    total = base + extra + bonus;
    ypos = y;
    xpos = x;
    FUN_3FA07(&xpos, ypos, total, base, resource_ten_pictures[2], resource_one_pictures[2]);
    FUN_3FA07(&xpos, ypos, total, extra, resource_ten_pictures[3], resource_one_pictures[3]);
    FUN_3FA07(&xpos, ypos, total, bonus, resource_ten_pictures[0], resource_one_pictures[0]);
}

int far FUN_539B1(int x0, int y0, int icon, int base, int width, int lost, int bonus)
{
    int y;
    int rest;
    int total;
    int x;
    int i;

    total = base + bonus;
    if (total < 1)
        return 0;
    if (width * 2 < total) {
        if (width * 2 < base) {
            total = width * 2;
            bonus = 0;
        } else {
            bonus = width * 2 - base;
            total = base + bonus;
        }
    }
    lost = total - lost;
    bonus = total - bonus;
    x = x0;
    y = y0;
    if (total > width) {
        rest = total - width;
        for (i = 0; i < width; i++) {
            if (i >= lost)
                FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
            else
                FUN_13913(x, y, stat_icon_pictures[icon]);
            if (i >= bonus)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, 3);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
        x = x0 + 3;
        y = y0 + 2;
        for (i = 0; i < rest; i++) {
            if (i + width >= lost)
                FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
            else
                FUN_13913(x, y, stat_icon_pictures[icon]);
            if (i + width >= bonus)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, 3);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
    } else {
        for (i = 0; i < total; i++) {
            if (i >= lost)
                FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
            else
                FUN_13913(x, y, stat_icon_pictures[icon]);
            if (i >= bonus)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, 3);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
    }
}

int far FUN_53B82(int x0, int y0, int icon, int total, int marked, int width, int lost)
{
    int y;
    int thr;
    int w;
    int rest;
    int x;
    int i;

    lost = total - lost;
    if (total < 1)
        return 0;
    if (width * 2 < total)
        total = width * 2;
    x = x0;
    y = y0;
    if (total > width) {
        w = width;
        rest = total - width;
        if (marked < rest) {
            for (i = 0; i < width; i++) {
                if (i >= lost)
                    FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
                else
                    FUN_13913(x, y, stat_icon_pictures[icon]);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
            x = x0 + 3;
            y = y0 + 2;
            thr = rest - marked;
            for (i = 0; i < rest; i++) {
                if (i >= lost - width)
                    FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
                else
                    FUN_13913(x, y, stat_icon_pictures[icon]);
                if (i >= thr)
                    Draw_Rectangle_Effect(x, y, x + 8, y + 7, 3);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
        } else {
            for (i = 0; i < rest; i++) {
                if (i >= lost - width)
                    FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
                else
                    FUN_13913(x, y, stat_icon_pictures[icon]);
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, 3);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
            x = x0 + 3;
            y = y0 + 2;
            thr = w - (marked - rest);
            for (i = 0; i < w; i++) {
                if (i >= lost)
                    FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
                else
                    FUN_13913(x, y, stat_icon_pictures[icon]);
                if (i >= thr)
                    Draw_Rectangle_Effect(x, y, x + 8, y + 7, 3);
                x += 10;
                if ((i + 1) % 5 == 0)
                    x += 2;
            }
        }
    } else {
        thr = total - marked;
        for (i = 0; i < total; i++) {
            if (i >= lost)
                FUN_13913(x, y, bonus_stat_icon_pictures[icon]);
            else
                FUN_13913(x, y, stat_icon_pictures[icon]);
            if (i >= thr)
                Draw_Rectangle_Effect(x, y, x + 8, y + 7, 3);
            x += 10;
            if ((i + 1) % 5 == 0)
                x += 2;
        }
    }
}

/* Sets *icon to the stat_icon_pictures index of the Moves icon for a unit's movement_flags:
   12 for flying (8), 13 for sailing (2) or swimming (4), else 11 for walking. */
void far Get_Movement_Icon(int movement_flags, register int *icon)
{
    int move_icon = 11;
    /* one test per flag bit, even those that keep the walking icon: the game's code has each */
    if (movement_flags & 0) move_icon = 11;
    else if (movement_flags & 1) move_icon = 11;
    else if (movement_flags & 2) move_icon = 13;
    else if (movement_flags & 8) move_icon = 12;
    else if (movement_flags & 4) move_icon = 13;
    else if (movement_flags & 16) move_icon = 11;
    else if (movement_flags & 32) move_icon = 11;
    else if (movement_flags & 64) move_icon = 11;
    else if (movement_flags & 128) move_icon = 11;
    *icon = move_icon;
}

void far FUN_53E75(int x, int y, struct Ability_List *list, int count, int start, int p6)
{
    int n;
    int px;
    int py;
    char colors[5];
    register int i;
    register int s = start;

    n = 8;
    if (s + n > count)
        n = count - s;
    if (s == 0 && unit_view_is_hero == 1)
        n = 4;
    colors[0] = 0xc5;
    colors[1] = 0xff;
    colors[2] = 0x50;
    colors[3] = 0xff;
    Set_Font_Colors(2, colors);
    Set_Font_Style_Outline(2, 0xf, 0, 0);
    Set_Text_Shadow_Color(0xfb);
    Set_Font_Space_Width(1);
    py = y;
    for (i = 0; i < n; i++) {
        px = x;
        if (n > 4 && i > 3) {
            px += 0x6b;
            if (i == 4)
                py = y;
        }
        if (list->pictures[i + s] != -1) {
            FUN_13913(px - 1, py - 1, ability_frame_pictures[i]);
            if (list->enchantments[i + s] == -99L) {
                FUN_13913(px, py, ability_icon_pictures[3]);
                if (list->help_entries[i + s] > 0) {
                    FUN_61AD4(list->help_entries[i + s], p6);
                    FUN_1530B(px - 2, py - 2, p6);
                } else
                    FUN_13913(px, py, list->pictures[i + s]);
            } else
                FUN_13913(px, py, list->pictures[i + s]);
        }
        Draw_String(px + 0x13, py + 5, list->names[i + s]);
        py += 0x11;
    }
    Advance_Item_Glow();
}

void far FUN_54033(int x, int y, struct Ability_List *list, int count, int start)
{
    int n;
    int px;
    int k;
    register int i;
    register int py;

    Clear_Ability_Controls();
    n = 8;
    if (start + n > count)
        n = count - start;
    if (first_shown_ability == 0 && unit_view_is_hero == 1)
        n = 4;
    FUN_54314(x + 0xc4, y - 3);
    k = 0;
    py = y;
    for (i = 0; i < n; i++) {
        px = x;
        if (n > 4 && i > 3) {
            px += 0x6b;
            if (i == 4)
                py = y;
        }
        if (list->enchantments[i + start] == -99L) {
            item_picture_controls[k] = FUN_1D6C7(px, py, list->pictures[i + start], "", -1);
            item_name_controls[k] = Add_Click_Area(px + 0x13, py + 5, px + 0x5d, py + 0xd, "", -1);
            k++;
        } else {
            ability_picture_controls[i] = FUN_1D6C7(px, py, list->pictures[i + start], "",
                list->help_entries[i + start]);
            ability_name_controls[i] = Add_Click_Area(px + 0x13, py + 5, px + 0x5d, py + 0xd, "",
                list->help_entries[i + start]);
            shown_ability_enchantments[i] = list->enchantments[i + start];
        }
        py += 0x11;
    }
}

/* Sets the help of the unit view's abilities page shown, in help_regions counted from first_region:
   its entries at +15 (+11 on a hero's first page), and none for the up/down arrows (+7, +8) unless it scrolls. */
void far Set_Ability_Help(struct Ability_List *list, int count, int first_region)
{
    int num_shown;
    register int i;
    register int region = first_region;
    if (abilities_scroll != 1) {
        help_regions[region + 7].help_entry = -1;
        help_regions[region + 8].help_entry = -1;
    }
    num_shown = 8;
    if (first_shown_ability + num_shown > count)
        num_shown = count - first_shown_ability;
    if (first_shown_ability == 0 && unit_view_is_hero == 1)
        num_shown = 4;
    for (i = 0; i < 12; i++)
        help_regions[region + i + 11].help_entry = -1;
    for (i = 0; i < num_shown; i++) {
        if (list->enchantments[i + first_shown_ability] == -99L) {
            /* an item slot: only an empty one, its help entry negated, gets help here */
            if (list->help_entries[i + first_shown_ability] < 0)
                help_regions[region + i + 11].help_entry = abs(list->help_entries[i + first_shown_ability]);
        } else if (first_shown_ability == 0 && unit_view_is_hero == 1)
            help_regions[region + i + 11].help_entry = list->help_entries[i + first_shown_ability];
        else
            help_regions[region + i + 15].help_entry = list->help_entries[i + first_shown_ability];
    }
}

void far FUN_54314(register int x, register int y)
{
    ability_up_control = -1000;
    ability_down_control = -1000;
    if (abilities_scroll == 1) {
        ability_up_control = FUN_1DB79(x, y, "", ability_up_arrow_picture, "U", -1);
        ability_down_control = FUN_1DB79(x, y + 0x3f, "", ability_down_arrow_picture, "D", -1);
    }
}

/* Clears the abilities list's controls (ability and item click areas, up/down arrows) to -1000, none. */
void far Clear_Ability_Controls(void)
{
    register int i;
    for (i = 0; i < 8; i++) {
        ability_picture_controls[i] = -1000;
        ability_name_controls[i] = -1000;
        shown_ability_enchantments[i] = -1000L;
    }
    ability_up_control = -1000;
    ability_down_control = -1000;
    for (i = 0; i < 3; i++) {
        item_picture_controls[i] = -1000;
        item_name_controls[i] = -1000;
    }
}

void far FUN_543D4(register int input, register int *count)
{
    if (input == ability_down_control) {
        FUN_071FF();
        if (first_shown_ability == 0 && unit_view_is_hero == 1)
            first_shown_ability += 4;
        else
            first_shown_ability += 8;
        if (first_shown_ability >= num_abilities)
            first_shown_ability = 0;
    }
    if (input == ability_up_control) {
        FUN_071FF();
        if (first_shown_ability == 0 && unit_view_is_hero == 1) {
            first_shown_ability = ((num_abilities - 4) / 8) * 8 + 4;
            if (first_shown_ability != 4 && first_shown_ability == num_abilities)
                first_shown_ability -= 8;
        } else
            first_shown_ability -= 8;
        if (first_shown_ability < 0) {
            if (first_shown_ability == -4 && unit_view_is_hero == 1)
                first_shown_ability = 0;
            else
                first_shown_ability = (num_abilities / 8) * 8;
        }
    }
    *count = 8;
    if (first_shown_ability + *count > num_abilities)
        *count = num_abilities - first_shown_ability;
    if (first_shown_ability == 0 && unit_view_is_hero == 1)
        *count = 4;
}

/* Sets *icon to the stat_icon_pictures index of the Melee icon for a unit's weapon_quality:
   2 magic weapon 3, 3 mithril 2, 4 adamantium 4, else 0 (0 normal, 1 a hero's, fantastic or enchanted weapon). */
void far Get_Melee_Icon(int weapon_quality, register int *icon)
{
    int quality = weapon_quality;  /* the copy is in the game's code */
    if (quality > 0) {
        switch (quality) {
        case 2: *icon = 3; break;
        case 3: *icon = 2; break;
        case 4: *icon = 4; break;
        default: *icon = 0; break;
        }
    } else
        *icon = 0;
}

/* Sets *icon to the stat_icon_pictures index of the Range icon for a unit's ranged_attack_type:
   1 a magical attack (30-38), 6 rocks (10, 11) or bullets (21, 22), else 5 (arrows, 20); also
   8 Thrown (100) and 7 Fire Breath, Lightning Breath or Stoning Gaze (101-103), which no caller passes. */
void far Get_Range_Icon(int ranged_attack_type, int *icon)
{
      switch (ranged_attack_type) {
      case 100: *icon = 8; break;
      case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: *icon = 1; break;
      case 101: case 102: case 103: *icon = 7; break;
      case 10: case 11: case 21: case 22: *icon = 6; break;
      default: *icon = 5; break;
      }
}

void far FUN_5458B(int unit, int count)
{
    register int i = unit;
    first_shown_ability = 0;
    abilities_scroll = 0;
    num_abilities = count;
    unit_view_is_hero = 0;
    if (unit_list[i].hero_idx != -1) {
        unit_view_is_hero = 1;
        first_shown_ability = 4;
        hero_portrait_pic = FUN_08283("PORTRAIT", unit_types[unit_list[i].unit_type].building_1_or_portrait, screen_space);
    }
    if (unit_view_is_hero == 1 && num_abilities > 4)
        abilities_scroll = 1;
    if (num_abilities > 8)
        abilities_scroll = 1;
    unit_view_first_draw = 0;
}

/* Sets up the unit view's abilities list for a build choice, no unit (so no hero): count abilities,
   first page, no scrolling; FUN_5458B does it for a unit. */
void far Init_Build_View_Abilities(int ability_count)
{
    first_shown_ability = 0;
    abilities_scroll = 0;
    num_abilities = ability_count;
    unit_view_is_hero = 0;
    unit_view_first_draw = 0;
}

