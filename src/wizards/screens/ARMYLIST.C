/* The Army List: the screen of the human player's groups and heroes, with their upkeep, its
   drawing, click areas, scrolling and work buffers. */
#include "GLOBALS.H"
int army_list_selected; /* position of the framed unit in the grid */
char unused_C0BC[2];
int unused_C0BE;
int num_army_row_controls;
int *unused_army_row_controls;
int army_num_groups;
int num_shown_rows;
int first_shown_row; /* index of the first group or city in the list's top row */
int unused_army_num_units;
int num_army_unit_controls;
int unused_C0CE;
int unused_C0D0;
int army_hero_slots_top;
int army_hero_slots_left;
int *army_hero_units; /* unit_list index per hero slot, -1 when empty */
int num_army_hero_controls;
int *army_hero_controls; /* NO_CONTROL for an empty hero slot */
int *army_unit_controls;
int army_grid_top;
int army_grid_left;
int army_food_upkeep;
int army_mana_upkeep;
int army_gold_upkeep;
char *army_enchantment_names[20];
int *army_list_units;
char *army_group_plane;
signed char *army_row_unit_counts;
char *army_group_y;
char *army_group_x;
char unused_C11A[2];

/* Runs the Army List screen: clicking a unit or hero selects its group and, like OK or Esc, goes
   back to the main screen; Items goes to the hero items screen; a right-click shows a unit's view. */
void far Run_Army_List_Screen(void)
{
    int done, hovered, up_right, down_right, up_left, down_left, up_key, down_key, ok_button, items_button, skip_draw;
    int x1, y1, x2, y2, no_group_selected, esc_key;
    int i, input;

    Army_List_Allocate_And_Load();
    army_grid_left = 77;
    army_grid_top = 24;
    army_hero_slots_left = 12;
    army_hero_slots_top = 5;
    unused_C0D0 = 5;
    unused_C0CE = 168;
    Army_List_Find_Groups();
    first_shown_row = 0;
    Army_List_Fill_Rows();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Army_List_Draw, 1);
    Set_Input_Delay(1);
    no_group_selected = 0;
    if (num_cur_group_units == 0)
        no_group_selected = 1;
    Army_List_Draw_Minimap();
    army_gold_upkeep = Army_Gold_Upkeep(human_player);
    army_mana_upkeep = Total_Mana_Upkeep(human_player);
    army_food_upkeep = Army_Food_Upkeep(human_player);
    Load_Picture_Base_Palette(army_list_up_arrow_picture);
    Apply_Palette();
    Unflag_Palette_Range(0, 0xF3);
    Flag_Palette_Range(0, 0xFF);
    Build_Remap_Table_Range(0, 1);
    Clear_Help_Regions();
    Set_Army_List_Help();
    army_list_selected = 0;
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Army_List_Add_Controls();
        items_button = Add_Button(273, 163, "", army_list_info_button_picture, "I", -1);
        ok_button = Add_Button(273, 182, "", army_list_ok_button_picture, "O", -1);
        esc_key = Add_Hotkey(HOTKEY_ESC);
        if (first_shown_row == 0) {
            up_key = NO_CONTROL;
            up_right = NO_CONTROL;
            up_left = NO_CONTROL;
        } else {
            up_key = Add_Hotkey("U");
            up_right = Add_Button(250, 26, "", army_list_up_arrow_picture, "", -1);
            up_left = Add_Button(60, 26, "", army_list_up_arrow_picture, "", -1);
        }
        if (first_shown_row + ARMY_LIST_ROWS == army_num_groups || num_shown_rows == army_num_groups) {
            down_key = NO_CONTROL;
            down_right = NO_CONTROL;
            down_left = NO_CONTROL;
        } else {
            down_key = Add_Hotkey("D");
            down_right = Add_Button(250, 139, "", army_list_down_arrow_picture, "", -1);
            down_left = Add_Button(60, 139, "", army_list_down_arrow_picture, "", -1);
        }
        input = Get_Input();
        hovered = Get_Hovered_Control();
        if (input == ok_button || input == esc_key) {
            Play_Click_Sound();
            done = 1;
            cur_screen = SCREEN_MAIN;
            Empty_Player_Group_Hook(human_player);
            if (no_group_selected == 1)
                num_cur_group_units = 0;
            else
                Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane,
                    unit_list[cur_unit].x, unit_list[cur_unit].y);
        }
        if (input == items_button) {
            Play_Click_Sound();
            done = 1;
            pending_item = -1;
            cur_screen = SCREEN_HERO_ITEMS;
        }
        if (input == up_right || input == up_left || input == up_key) {
            Play_Click_Sound();
            if (first_shown_row != 0) {
                first_shown_row--;
                Army_List_Fill_Rows();
                skip_draw = 1;
            }
        }
        if (input == down_right || input == down_left || input == down_key) {
            Play_Click_Sound();
            if (first_shown_row + ARMY_LIST_ROWS < army_num_groups) {
                first_shown_row++;
                Army_List_Fill_Rows();
                skip_draw = 1;
            }
        }
        /* a click on a unit selects its group on the main screen */
        for (i = 0; i < num_army_unit_controls; i++) {
            if (army_unit_controls[i] == input) {
                Play_Click_Sound();
                cur_unit = army_list_units[i];
                map_plane = unit_list[cur_unit].plane;
                Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane,
                    unit_list[cur_unit].x, unit_list[cur_unit].y);
                if (all_units_moved == 1)
                    all_units_moved = 0;
                map_focus_x = unit_list[cur_unit].x;
                map_focus_y = unit_list[cur_unit].y;
                done = 1;
                cur_screen = SCREEN_MAIN;
                break;
            }
        }
        /* a right-click shows the unit's view, which takes the screen's memory: load it all again */
        for (i = 0; i < num_army_unit_controls; i++) {
            if (-army_unit_controls[i] == input) {
                Clear_Help_Regions();
                Army_List_Unit_Rect(i, &x1, &y1, &x2, &y2);
                Show_Overland_Unit_View(army_list_units[i], x1, y1, x2, y2);
                Set_Redraw_Routine(Army_List_Draw, 1);
                Army_List_Allocate_And_Load();
                Army_List_Find_Groups();
                Army_List_Fill_Rows();
                Army_List_Draw_Minimap();
                Set_Input_Delay(1);
                army_gold_upkeep = Army_Gold_Upkeep(human_player);
                army_mana_upkeep = Total_Mana_Upkeep(human_player);
                army_food_upkeep = Army_Food_Upkeep(human_player);
                Clear_Help_Regions();
                Set_Army_List_Help();
                skip_draw = 1;
                Army_List_Set_Shown_Rows();
                break;
            }
        }
        /* the unit or hero under the pointer is framed and described */
        for (i = 0; i < num_army_unit_controls; i++) {
            if (army_unit_controls[i] == hovered) {
                army_list_selected = i;
                break;
            }
        }
        for (i = 0; i < num_army_hero_controls; i++) {
            if (army_hero_controls[i] == hovered) {
                army_list_selected = Army_List_Scroll_To_Unit(army_hero_units[i]);
                break;
            }
        }
        /* the same clicks on the heroes' portraits */
        for (i = 0; i < num_army_hero_controls; i++) {
            if (army_hero_controls[i] == input) {
                Play_Click_Sound();
                cur_unit = wizard_records[human_player].heroes[i].unit_idx;
                map_plane = unit_list[cur_unit].plane;
                Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane,
                    unit_list[cur_unit].x, unit_list[cur_unit].y);
                if (all_units_moved == 1)
                    all_units_moved = 0;
                done = 1;
                cur_screen = SCREEN_MAIN;
                break;
            }
        }
        for (i = 0; i < num_army_hero_controls; i++) {
            if (-army_hero_controls[i] == input) {
                Clear_Help_Regions();
                Army_List_Hero_Rect(i, &x1, &y1, &x2, &y2);
                Show_Overland_Unit_View(army_hero_units[i], x1, y1, x2, y2);
                Set_Redraw_Routine(Army_List_Draw, 1);
                Army_List_Allocate_And_Load();
                Army_List_Find_Groups();
                Army_List_Fill_Rows();
                Army_List_Draw_Minimap();
                army_gold_upkeep = Army_Gold_Upkeep(human_player);
                army_mana_upkeep = Total_Mana_Upkeep(human_player);
                army_food_upkeep = Army_Food_Upkeep(human_player);
                Clear_Help_Regions();
                Set_Army_List_Help();
                Army_List_Set_Shown_Rows();
                skip_draw = 1;
                break;
            }
        }
        /* skip_draw: after a scroll or a unit's view this pass does not draw; the next one does. */
        /* BUG: the Army List can first be drawn a pass late, the screen before it staying shown
           until then. On the first pass skip_draw is read before anything sets it, so whatever
           the stack holds there can skip that pass's Army_List_Draw. */
        if (done == 0 && skip_draw == 0) {
            Army_List_Draw();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        skip_draw = 0;
    }
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Shade_Remap_Table();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
    Clear_Controls();
}

/* Draws the Army List: the "The Armies Of" title, the gold, mana and food upkeep, the scroll
   arrows, the hero portraits, the grid of groups with the selected unit framed, and that unit's
   name, enchantments and minimap. */
void far Army_List_Draw(void)
{
    int column, x1, y1, x2, y2, position, unit_type, num_enchantments, unit, hero_unit, race;
    char colors[6], shadow_colors[6];
    int i, n; /* n: the unit's hero, then how many enchantments are listed */

    Army_List_Set_Shown_Rows();
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    strcpy(text_buf, "The Armies Of ");
    strcat(text_buf, wizard_records[human_player].name);
    /* the title in three shades offset round it, then in its own colors on top */
    for (i = 0; i < 5; i++)
        shadow_colors[i] = 0xED;
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(162, 9, text_buf);
    Draw_String_Centered(161, 9, text_buf);
    Draw_String_Centered(162, 8, text_buf);
    for (i = 0; i < 5; i++)
        shadow_colors[i] = 0xEE;
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(161, 7, text_buf);
    Draw_String_Centered(160, 8, text_buf);
    for (i = 0; i < 5; i++)
        shadow_colors[i] = 0xEF;
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(161, 8, text_buf);
    colors[0] = 0xEC;
    colors[1] = 0xB1;
    colors[2] = 0xB2;
    colors[3] = 0xB1;
    colors[4] = 0xB0;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(160, 7, text_buf);
    Set_Text_Shadow_Color(0xE7);
    colors[0] = 0xEC;
    colors[1] = 0x81;
    colors[2] = 0x81;
    Set_Font_Colors(1, colors);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Draw_Number_Centered(45, 173, army_gold_upkeep);
    Draw_Number_Centered(45, 183, army_mana_upkeep);
    Draw_Number_Centered(45, 192, army_food_upkeep);
    Draw_String_Centered(30, 162, "UPKEEP");
    /* each arrow pair: the right one drawn, the same frame set again (the original's redundant
       call), the left one drawn */
    if (first_shown_row == 0 && army_num_groups > ARMY_LIST_ROWS) {
        Set_Picture_Frame(army_list_up_arrow_picture, 1);
        Draw_Picture(250, 26, army_list_up_arrow_picture);
        Set_Picture_Frame(army_list_up_arrow_picture, 1);
    } else {
        Set_Picture_Frame(army_list_up_arrow_picture, 0);
        Draw_Picture(250, 26, army_list_up_arrow_picture);
        Set_Picture_Frame(army_list_up_arrow_picture, 0);
    }
    Draw_Picture(60, 26, army_list_up_arrow_picture);
    if (army_num_groups > ARMY_LIST_ROWS && (first_shown_row + ARMY_LIST_ROWS == army_num_groups ||
        num_shown_rows == army_num_groups)) {
        Set_Picture_Frame(army_list_down_arrow_picture, 1);
        Draw_Picture(250, 139, army_list_down_arrow_picture);
        Set_Picture_Frame(army_list_down_arrow_picture, 1);
    } else {
        Set_Picture_Frame(army_list_down_arrow_picture, 0);
        Draw_Picture(250, 139, army_list_down_arrow_picture);
        Set_Picture_Frame(army_list_down_arrow_picture, 0);
    }
    Draw_Picture(60, 139, army_list_down_arrow_picture);
    Draw_Picture(273, 163, army_list_info_button_picture);
    Draw_Picture(273, 182, army_list_ok_button_picture);
    if (army_num_groups <= ARMY_LIST_ROWS) { /* the list cannot scroll: no help for the four arrows */
        help_regions[12].help_entry = HELP_NONE;
        help_regions[13].help_entry = HELP_NONE;
        help_regions[14].help_entry = HELP_NONE;
        help_regions[15].help_entry = HELP_NONE;
    }
    unit = army_list_units[army_list_selected];
    Set_Text_Shadow_Color(0xF0);
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        hero_unit = wizard_records[human_player].heroes[i].unit_idx;
        if (hero_unit > -1 && unit_list[hero_unit].owner != PLAYER_NONE) {
            Army_List_Hero_Rect(i, &x1, &y1, &x2, &y2);
            Draw_Picture(x1, y1, hero_portrait_pictures[i]);
            colors[0] = 0xEC;
            colors[1] = 0x81;
            colors[2] = 0x81;
            Set_Font_Colors(0, colors);
            Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
            Set_Font_Line_Spacing(0);
            Set_Font_Space_Width(1);
            Draw_String_Centered(x1 + 15, y1 + 37, wizard_records[human_player].heroes[i].name);
            help_regions[i + 6].help_entry = HELP_NONE;
        } else {
            help_regions[i + 6].help_entry = HELP_ON_EMPTY_HERO_SLOT;
        }
    }
    Set_Text_Shadow_Color(0xE7);
    position = 0;
    for (i = 0; i < num_shown_rows; i++) {
        for (column = 0; column < army_row_unit_counts[i]; column++) {
            x1 = army_grid_left + column * 18;
            y1 = army_grid_top + i * 22;
            if (position == army_list_selected)
                Draw_Rectangle_Effect(x1 + 1, y1 + 2, x1 + 19, y1 + 16, RECTANGLE_REMAP, 1);
            Draw_Unit_Picture(x1, y1, army_list_units[position], DRAW_UNIT_SELECTED);
            position++;
        }
    }
    Step_Unit_Glow();
    if (army_num_groups > 0) {
        unit_type = unit_list[unit].unit_type;
        n = unit_list[unit].hero_idx;
        if (n != -1) {
            strcpy(text_buf, wizard_records[human_player]
                .heroes[unit_list[unit].hero_idx].name);
        } else if (unit_types[unit_type].immunities & ABILITY_RACE_IN_NAME) {
            /* the race's adjective first */
            race = unit_types[unit_type].race;
            if (race >= RACE_ARCANE)
                strcpy(text_buf, realm_names[race - RACE_ARCANE + 1]);
            else
                strcpy(text_buf, race_types[race].name);
            strcat(text_buf, " ");
            strcat(text_buf, unit_types[unit_type].name);
        } else {
            strcpy(text_buf, unit_types[unit_type].name);
        }
        Set_Text_Shadow_Color(0xE7);
        colors[0] = 0xEC;
        colors[1] = 0x81;
        colors[2] = 0x81;
        Set_Font_Colors(1, colors);
        Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
        String_To_Upper(text_buf);
        Draw_String_Centered(188, 161, text_buf);
        Get_Unit_Enchantment_Names(unit, army_enchantment_names, &num_enchantments);
        if (num_enchantments > 0) {
            Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
            n = num_enchantments;
            if (n > 4)
                n = 4;
            for (i = 0; i < n; i++) {
                if (n < 4)
                    Draw_String(144, i * 7 + 172, army_enchantment_names[i]);
                else
                    Draw_String(144, i * 6 + 172, army_enchantment_names[i]);
            }
        }
        Set_Text_Shadow_Color(0);
        Army_List_Draw_Minimap();
    }
}

/* Adds the Army List's click areas: one per unit in the shown rows, one per shown row, and one
   per hero slot whose hero is alive (NO_CONTROL and no unit for an empty slot). */
void far Army_List_Add_Controls(void)
{
    int x1, y1, x2, y2, unit;
    int i, column; /* i: the row, then the hero slot */

    num_army_unit_controls = 0;
    Army_List_Set_Shown_Rows();
    for (i = 0; i < num_shown_rows; i++) {
        for (column = 0; column < army_row_unit_counts[i]; column++) {
            x1 = army_grid_left + column * 18 + 1;
            y1 = army_grid_top + i * 22 + 1;
            x2 = x1 + 18;
            y2 = y1 + 15;
            army_unit_controls[num_army_unit_controls] = Add_Click_Area(x1, y1, x2, y2, "", -1);
            num_army_unit_controls++;
        }
    }
    num_army_row_controls = 0;
    for (i = 0; i < num_shown_rows; i++) {
        x1 = army_grid_left + 1;
        y1 = army_grid_top + i * 22 + 1;
        x2 = x1 + 162;
        y2 = y1 + 15;
        unused_army_row_controls[num_army_row_controls] = Add_Click_Area(x1, y1, x2, y2, "", -1);
        num_army_row_controls++;
    }
    num_army_hero_controls = 6;
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        unit = wizard_records[human_player].heroes[i].unit_idx;
        if (unit > -1 && unit_list[unit].owner != PLAYER_NONE) {
            Army_List_Hero_Rect(i, &x1, &y1, &x2, &y2);
            army_hero_controls[i] = Add_Click_Area(x1, y1, x2, y2, "", -1);
            army_hero_units[i] = wizard_records[human_player].heroes[i].unit_idx;
        } else {
            army_hero_controls[i] = NO_CONTROL;
            army_hero_units[i] = -1;
        }
    }
}

/* Gives the rectangle of the unit at a position in the Army List's grid of shown groups. */
void far Army_List_Unit_Rect(int position, int *x1, int *y1, int *x2, int *y2)
{
    int done, column;
    int total, row;

    row = 0;
    total = army_row_unit_counts[row];
    done = 0;
    while (!done) {
        if (total > position) {
            total = total - army_row_unit_counts[row];
            column = position - total;
            total = column;
            *x1 = army_grid_left + total * 18 - 1;
            *y1 = army_grid_top + row * 22 - 1;
            *x2 = *x1 + 18;
            *y2 = *y1 + 16;
            done = 1;
        } else {
            row++;
            total += army_row_unit_counts[row];
        }
    }
}

/* Draws the Army List's minimap round the selected unit's square, that square marked. */
void far Army_List_Draw_Minimap(void)
{
    int x, y, plane;

    x = unit_list[army_list_units[army_list_selected]].x;
    y = unit_list[army_list_units[army_list_selected]].y;
    plane = unit_list[army_list_units[army_list_selected]].plane;
    Draw_Minimap_Marking_Square(86, 164, 49, 33, plane, x, y);
}

/* Returns a unit's (unit_list index) position in the Army List's grid; if it is not shown,
   first scrolls the list down from its top until it is. */
int far Army_List_Scroll_To_Unit(int unit)
{
    int position, started;
    int i, found;

    started = 0;
    found = 0;
    while (!found) {
        /* BUG: pointing at the portrait of a hero whose group is not shown can scroll the Army
           List past its last group, and hangs the game if at least as many units come before
           the hero in its group as the list shows. Only the first num_army_unit_controls
           positions of army_list_units are searched, as many as were shown when
           Army_List_Add_Controls added the click areas, not as many as Army_List_Fill_Rows has
           just listed, so the hero is found late or never and first_shown_row rises on. */
        for (i = 0; i < num_army_unit_controls; i++) {
            if (army_list_units[i] == unit) {
                position = i;
                found = 1;
                break;
            }
        }
        if (!found) {
            if (!started) {
                first_shown_row = 0;
                started = 1;
            } else {
                first_shown_row++;
            }
            Army_List_Fill_Rows();
        }
    }
    return position;
}

/* Counts the human player's units and lists the map squares of their groups for the Army List;
   a unit in a Tower joins a group on the same square of either plane. */
void far Army_List_Find_Groups(void)
{
    int group, found, unit;

    unused_army_num_units = 0;
    army_num_groups = 0;
    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].owner == human_player) {
            unused_army_num_units++;
            found = -1;
            for (group = 0; group < army_num_groups; group++) {
                if (unit_list[unit].x == army_group_x[group] &&
                    unit_list[unit].y == army_group_y[group] &&
                    (unit_list[unit].plane == army_group_plane[group] || unit_list[unit].in_tower == 1)) {
                    found = 1;
                    break;
                }
            }
            if (found == -1) {
                army_group_x[army_num_groups] = unit_list[unit].x;
                army_group_y[army_num_groups] = unit_list[unit].y;
                army_group_plane[army_num_groups] = unit_list[unit].plane;
                army_num_groups++;
            }
        }
    }
}

/* Fills the Army List's shown rows, one group each from first_shown_row, with the human player's units there. */
void far Army_List_Fill_Rows(void)
{
    int position;
    int row, unit;

    Army_List_Set_Shown_Rows();
    position = 0;
    for (row = 0; row < num_shown_rows; row++) {
        army_row_unit_counts[row] = 0;
        for (unit = 0; unit < unit_count; unit++) {
            /* BUG: where the player's units in a Tower came from both planes, those of one
               plane are missing from the Army List, and pointing at the portrait of a hero
               among them hangs the game. Army_List_Find_Groups puts the units in a Tower on
               either plane in one group, with the plane of the first of them, but only the
               units of army_group_plane are listed here, so Army_List_Scroll_To_Unit never
               finds such a hero. Fixed in CP 1.60 (W587FIX). */
            if (unit_list[unit].owner == human_player &&
                unit_list[unit].x == army_group_x[row + first_shown_row] &&
                unit_list[unit].y == army_group_y[row + first_shown_row] &&
                unit_list[unit].plane == army_group_plane[row + first_shown_row]) {
                army_list_units[position++] = unit;
                army_row_unit_counts[row] += 1;
            }
        }
    }
}

/* Sets how many rows the Army List shows: six at most, and no more than there are groups. */
void far Army_List_Set_Shown_Rows(void)
{
    num_shown_rows = first_shown_row + ARMY_LIST_ROWS;
    if (num_shown_rows > ARMY_LIST_ROWS)
        num_shown_rows = ARMY_LIST_ROWS;
    if (num_shown_rows > army_num_groups)
        num_shown_rows = army_num_groups;
}

/* Allocates the Army List's buffers anew and loads its pictures: the background (drawn and kept
   on page 2), the arrows and buttons, the portraits of the human player's living heroes, and the
   minimap's bitmap. */
void far Army_List_Allocate_And_Load(void)
{
    int i, hero_unit;

    army_group_x = Near_Allocate_First(1000);
    army_group_y = Near_Allocate_Next(1000);
    army_group_plane = Near_Allocate_Next(1000);
    army_row_unit_counts = Near_Allocate_Next(0x36);
    army_list_units = Near_Allocate_Next(0x6C);
    text_buf = Near_Allocate_Next(100);
    for (i = 0; i < 20; i++)
        army_enchantment_names[i] = Near_Allocate_Next(20);
    army_unit_controls = Near_Allocate_Next(0x6C);
    army_hero_controls = Near_Allocate_Next(MAX_HIRED_HEROES * sizeof(int));
    army_hero_units = Near_Allocate_Next(MAX_HIRED_HEROES * sizeof(int));
    unused_army_row_controls = Near_Allocate_Next(12);
    Set_Draw_To_Back_Page();
    army_list_background_picture = Load_LBX_Entry_Into_Space("ARMYLIST", 0, screen_space);
    Draw_Picture(0, 0, army_list_background_picture);
    Save_Back_Page_To_Page_2();
    army_list_up_arrow_picture = Load_LBX_Entry_Into_Space("ARMYLIST", 1, screen_space);
    army_list_down_arrow_picture = Append_LBX_Entry_To_Space("ARMYLIST", 2, screen_space);
    army_list_info_button_picture = Append_LBX_Entry_To_Space("ARMYLIST", 3, screen_space);
    army_list_ok_button_picture = Append_LBX_Entry_To_Space("ARMYLIST", 4, screen_space);
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        hero_unit = wizard_records[human_player].heroes[i].unit_idx;
        if (hero_unit > -1 && unit_list[hero_unit].owner != PLAYER_NONE)
            hero_portrait_pictures[i] = Append_LBX_Entry_To_Space("PORTRAIT",
                unit_types[unit_list[hero_unit].unit_type].building_1_or_portrait, screen_space);
    }
    minimap_picture = Allocate_Next_Space_Block(screen_space, 0x99);
}

/* Draws text wrapped within width; if it cannot be wrapped there at all (a single word too wide),
   draws its first half with a hyphen and its second half line_height lower. */
void far Unused_Draw_Hyphenated_Text(int x, int y, int width, int line_height, int align, char *text)
{
    int text_width, second_len;
    char part[12];
    int i, first_len;

    text_width = Get_Wrapped_Text_Width(width, text, align);
    if (text_width < 1) {
        /* LATENT BUG: a text of more than 21 characters would overrun the buffer. Its first
           half, the hyphen and the closing 0 go into part, which holds 12 characters; nothing
           calls Unused_Draw_Hyphenated_Text. */
        first_len = strlen(text) / 2;
        second_len = strlen(text) - first_len;
        for (i = 0; i < first_len; i++)
            part[i] = text[i];
        part[first_len] = '-';
        part[first_len + 1] = 0;
        Draw_Wrapped_Text(x, y, width, part, align);
        for (i = 0; i < second_len; i++)
            part[i] = text[first_len + i];
        part[second_len] = 0;
        Draw_Wrapped_Text(x, y + line_height, width, part, align);
    } else {
        Draw_Wrapped_Text(x, y, width, text, align);
    }
}

/* Gives the rectangle of one of the Army List's six hero portraits, three down each side. */
void far Army_List_Hero_Rect(int slot, int *x1, int *y1, int *x2, int *y2)
{
    *x1 = army_hero_slots_left + (slot % 2) * 265;
    *y1 = army_hero_slots_top + (slot / 2) * 51;
    *x2 = *x1 + 32;
    *y2 = *y1 + 32;
}
