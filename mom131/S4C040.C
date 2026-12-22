/*
 * FUN_4C040 runs the armies screen: sets up the unit grid and hero slots, then loops on input to scroll the list, select or inspect a unit or hero, open the info screen, or leave.
 * FUN_4C732 draws the armies screen: "The Armies Of " title, upkeep values, scroll arrows, the six hero slots, the unit grid with the selected unit framed, and the selected unit's name and enchantments.
 * Army_List_Add_Controls adds the armies screen's click areas: one per unit in the grid, one per grid row, and one per hero slot whose hero is alive.
 * Army_List_Unit_Rect gives the rectangle of the unit at a position in the unit grid.
 * FUN_4D060 passes the selected record's first three fields to Draw_Minimap_Marking_Square with a fixed rectangle.
 * Army_List_Scroll_To_Unit returns a unit's position in the grid, first scrolling the list from its top until the unit is shown if it is not.
 * Army_List_Find_Groups counts the human player's units and lists the map squares of their groups.
 * Army_List_Fill_Rows fills the shown rows, one group each, with the human player's units there.
 * Army_List_Set_Shown_Rows sets how many rows are shown: six at most, and no more than there are groups.
 * FUN_4D351 allocates the armies screen's work buffers, loads its ARMYLIST pictures and the portraits of the current player's six heroes, and sets minimap_picture.
 * Army_List_Hero_Rect gives the 32 by 32 rectangle of one of the six hero portraits, three down each side.
 */
#include "MOM.H"
int army_list_selected; /* position of the framed unit in the grid */
char g_C0BC[2];
int g_C0BE;
int num_army_row_controls;
int *army_row_controls;
int army_num_groups;
int num_shown_rows;
int first_shown_row; /* index of the first group or city in the list's top row */
int army_num_units;
int num_army_unit_controls;
int g_C0CE;
int g_C0D0;
int army_hero_slots_top;
int army_hero_slots_left;
int *army_hero_units; /* unit_list index per hero slot, -1 when empty */
int num_army_hero_controls;
int *army_hero_controls; /* -1000 for an empty hero slot */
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
char g_C11A[2];
void far FUN_4C040(void)
{
    int done, hover, upR, downR, upL, downL, upKey, downKey, ok, info, redraw;
    int x1, y1, x2, y2, first, esc;
    register int i, input;
    FUN_4D351();
    army_grid_left = 0x4D;
    army_grid_top = 0x18;
    army_hero_slots_left = 0xC;
    army_hero_slots_top = 5;
    g_C0D0 = 5;
    g_C0CE = 0xA8;
    Army_List_Find_Groups();
    first_shown_row = 0;
    Army_List_Fill_Rows();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_4C732, 1);
    Set_Input_Delay(1);
    first = 0;
    if (num_cur_group_units == 0)
        first = 1;
    FUN_4D060();
    army_gold_upkeep = Army_Gold_Upkeep(human_player);
    army_mana_upkeep = Total_Mana_Upkeep(human_player);
    army_food_upkeep = Army_Food_Upkeep(human_player);
    Load_Picture_Base_Palette(army_list_up_arrow_picture);
    Apply_Palette();
    Unflag_Palette_Range(0, 0xF3);
    Flag_Palette_Range(0, 0xFF);
    Build_Remap_Table_Range(0, 1);
    Clear_Help_Regions();
    FUN_7B253();
    army_list_selected = 0;
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Army_List_Add_Controls();
        info = Add_Button(0x111, 0xA3, "", army_list_info_button_picture, "I", -1);
        ok = Add_Button(0x111, 0xB6, "", army_list_ok_button_picture, "O", -1);
        esc = Add_Hotkey("\033");
        if (first_shown_row == 0) {
            upKey = -1000;
            upR = -1000;
            upL = -1000;
        } else {
            upKey = Add_Hotkey("U");
            upR = Add_Button(0xFA, 0x1A, "", army_list_up_arrow_picture, "", -1);
            upL = Add_Button(0x3C, 0x1A, "", army_list_up_arrow_picture, "", -1);
        }
        if (first_shown_row + 6 == army_num_groups || num_shown_rows == army_num_groups) {
            downKey = -1000;
            downR = -1000;
            downL = -1000;
        } else {
            downKey = Add_Hotkey("D");
            downR = Add_Button(0xFA, 0x8B, "", army_list_down_arrow_picture, "", -1);
            downL = Add_Button(0x3C, 0x8B, "", army_list_down_arrow_picture, "", -1);
        }
        input = FUN_1FC38();
        hover = Get_Hovered_Control();
        if (input == ok || input == esc) {
            Play_Click_Sound();
            done = 1;
            cur_screen = 5;
            FUN_485E0(human_player);
            if (first == 1)
                num_cur_group_units = 0;
            else
                FUN_485E9(human_player, &map_view_x, &map_view_y, map_plane, unit_list[cur_unit].x, unit_list[cur_unit].y);
        }
        if (input == info) {
            Play_Click_Sound();
            done = 1;
            pending_item = -1;
            cur_screen = 9;
        }
        if (input == upR || input == upL || input == upKey) {
            Play_Click_Sound();
            if (first_shown_row != 0) {
                first_shown_row--;
                Army_List_Fill_Rows();
                redraw = 1;
            }
        }
        if (input == downR || input == downL || input == downKey) {
            Play_Click_Sound();
            if (first_shown_row + 6 < army_num_groups) {
                first_shown_row++;
                Army_List_Fill_Rows();
                redraw = 1;
            }
        }
        for (i = 0; i < num_army_unit_controls; i++) {
            if (army_unit_controls[i] == input) {
                Play_Click_Sound();
                cur_unit = army_list_units[i];
                map_plane = unit_list[cur_unit].plane;
                FUN_485E9(human_player, &map_view_x, &map_view_y, map_plane, unit_list[cur_unit].x, unit_list[cur_unit].y);
                if (all_units_moved == 1)
                    all_units_moved = 0;
                map_focus_x = unit_list[cur_unit].x;
                map_focus_y = unit_list[cur_unit].y;
                done = 1;
                cur_screen = 5;
                break;
            }
        }
        for (i = 0; i < num_army_unit_controls; i++) {
            if (-army_unit_controls[i] == input) {
                Clear_Help_Regions();
                Army_List_Unit_Rect(i, &x1, &y1, &x2, &y2);
                Show_Overland_Unit_View(army_list_units[i], x1, y1, x2, y2);
                Set_Redraw_Routine(FUN_4C732, 1);
                FUN_4D351();
                Army_List_Find_Groups();
                Army_List_Fill_Rows();
                FUN_4D060();
                Set_Input_Delay(1);
                army_gold_upkeep = Army_Gold_Upkeep(human_player);
                army_mana_upkeep = Total_Mana_Upkeep(human_player);
                army_food_upkeep = Army_Food_Upkeep(human_player);
                Clear_Help_Regions();
                FUN_7B253();
                redraw = 1;
                Army_List_Set_Shown_Rows();
                break;
            }
        }
        for (i = 0; i < num_army_unit_controls; i++) {
            if (army_unit_controls[i] == hover) {
                army_list_selected = i;
                break;
            }
        }
        for (i = 0; i < num_army_hero_controls; i++) {
            if (army_hero_controls[i] == hover) {
                army_list_selected = Army_List_Scroll_To_Unit(army_hero_units[i]);
                break;
            }
        }
        for (i = 0; i < num_army_hero_controls; i++) {
            if (army_hero_controls[i] == input) {
                Play_Click_Sound();
                cur_unit = wizard_records[human_player].heroes[i].unit_idx;
                map_plane = unit_list[cur_unit].plane;
                FUN_485E9(human_player, &map_view_x, &map_view_y, map_plane, unit_list[cur_unit].x, unit_list[cur_unit].y);
                if (all_units_moved == 1)
                    all_units_moved = 0;
                done = 1;
                cur_screen = 5;
                break;
            }
        }
        for (i = 0; i < num_army_hero_controls; i++) {
            if (-army_hero_controls[i] == input) {
                Clear_Help_Regions();
                Army_List_Hero_Rect(i, &x1, &y1, &x2, &y2);
                Show_Overland_Unit_View(army_hero_units[i], x1, y1, x2, y2);
                Set_Redraw_Routine(FUN_4C732, 1);
                FUN_4D351();
                Army_List_Find_Groups();
                Army_List_Fill_Rows();
                FUN_4D060();
                army_gold_upkeep = Army_Gold_Upkeep(human_player);
                army_mana_upkeep = Total_Mana_Upkeep(human_player);
                army_food_upkeep = Army_Food_Upkeep(human_player);
                Clear_Help_Regions();
                FUN_7B253();
                Army_List_Set_Shown_Rows();
                redraw = 1;
                break;
            }
        }
        if (done == 0 && redraw == 0) {
            FUN_4C732();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Shade_Remap_Table();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
    Clear_Controls();
}

void far FUN_4C732(void)
{
    int j, x1, y1, x2, y2, k, type, count, unit, slot, race;
    char c2[6], c1[6];
    register int i, n;
    Army_List_Set_Shown_Rows();
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    strcpy(text_buf, "The Armies Of ");
    strcat(text_buf, wizard_records[human_player].name);
    for (i = 0; i < 5; i++)
        c1[i] = 0xED;
    Set_Font_Colors(4, c1);
    Draw_String_Centered(0xA2, 9, text_buf);
    Draw_String_Centered(0xA1, 9, text_buf);
    Draw_String_Centered(0xA2, 8, text_buf);
    for (i = 0; i < 5; i++)
        c1[i] = 0xEE;
    Set_Font_Colors(4, c1);
    Draw_String_Centered(0xA1, 7, text_buf);
    Draw_String_Centered(0xA0, 8, text_buf);
    for (i = 0; i < 5; i++)
        c1[i] = 0xEF;
    Set_Font_Colors(4, c1);
    Draw_String_Centered(0xA1, 8, text_buf);
    c2[0] = 0xEC;
    c2[1] = 0xB1;
    c2[2] = 0xB2;
    c2[3] = 0xB1;
    c2[4] = 0xB0;
    Set_Font_Colors(4, c2);
    Draw_String_Centered(0xA0, 7, text_buf);
    Set_Text_Shadow_Color(0xE7);
    c2[0] = 0xEC;
    c2[1] = 0x81;
    c2[2] = 0x81;
    Set_Font_Colors(1, c2);
    Set_Font_Style_Shadow_Down(1, 0xF, 0, 0);
    Draw_Number_Centered(0x2D, 0xAD, army_gold_upkeep);
    Draw_Number_Centered(0x2D, 0xB7, army_mana_upkeep);
    Draw_Number_Centered(0x2D, 0xC0, army_food_upkeep);
    Draw_String_Centered(0x1E, 0xA2, "UPKEEP");
    Set_Picture_Frame(army_list_up_arrow_picture, (first_shown_row == 0 && army_num_groups > 6) ?
        (Set_Picture_Frame(army_list_up_arrow_picture, 1), Draw_Picture(0xFA, 0x1A, army_list_up_arrow_picture), 1) :
        (Set_Picture_Frame(army_list_up_arrow_picture, 0), Draw_Picture(0xFA, 0x1A, army_list_up_arrow_picture), 0));
    Draw_Picture(0x3C, 0x1A, army_list_up_arrow_picture);
    Set_Picture_Frame(army_list_down_arrow_picture, (army_num_groups > 6 && (first_shown_row + 6 == army_num_groups || num_shown_rows == army_num_groups)) ?
        (Set_Picture_Frame(army_list_down_arrow_picture, 1), Draw_Picture(0xFA, 0x8B, army_list_down_arrow_picture), 1) :
        (Set_Picture_Frame(army_list_down_arrow_picture, 0), Draw_Picture(0xFA, 0x8B, army_list_down_arrow_picture), 0));
    Draw_Picture(0x3C, 0x8B, army_list_down_arrow_picture);
    Draw_Picture(0x111, 0xA3, army_list_info_button_picture);
    Draw_Picture(0x111, 0xB6, army_list_ok_button_picture);
    if (army_num_groups <= 6) {
        help_regions[12].help_entry = -1;
        help_regions[13].help_entry = -1;
        help_region14_entry = -1;
        help_regions[15].help_entry = -1;
    }
    unit = army_list_units[army_list_selected];
    Set_Text_Shadow_Color(0xF0);
    for (i = 0; i < 6; i++) {
        slot = wizard_records[human_player].heroes[i].unit_idx;
        if (slot > -1 && unit_list[slot].owner != -1) {
            Army_List_Hero_Rect(i, &x1, &y1, &x2, &y2);
            Draw_Picture(x1, y1, hero_portrait_pictures[i]);
            c2[0] = 0xEC;
            c2[1] = 0x81;
            c2[2] = 0x81;
            Set_Font_Colors(0, c2);
            Set_Font_Style_Shadow_Down(0, 0xF, 0, 0);
            Set_Font_Line_Spacing(0);
            Set_Font_Space_Width(1);
            Draw_String_Centered(x1 + 0xF, y1 + 0x25, wizard_records[human_player].heroes[i].name);
            help_regions[i + 6].help_entry = -1;
        } else {
            help_regions[i + 6].help_entry = 0xF3;
        }
    }
    Set_Text_Shadow_Color(0xE7);
    k = 0;
    for (i = 0; i < num_shown_rows; i++) {
        for (j = 0; j < army_row_unit_counts[i]; j++) {
            x1 = army_grid_left + j * 18;
            y1 = army_grid_top + i * 22;
            if (k == army_list_selected)
                Draw_Rectangle_Effect(x1 + 1, y1 + 2, x1 + 0x13, y1 + 0x10, 0xF, 1);
            Draw_Unit_Picture(x1, y1, army_list_units[k], 1);
            k++;
        }
    }
    Step_Unit_Glow();
    if (army_num_groups > 0) {
        type = unit_list[unit].unit_type;
        n = unit_list[unit].hero_idx;
        if (n != -1) {
            strcpy(text_buf, wizard_records[human_player].heroes[unit_list[unit].hero_idx].name);
        } else if (unit_types[type].immunities & 0x8000) {
            race = unit_types[type].race;
            if (race >= 15)
                strcpy(text_buf, city_spell_names[race - 21]);
            else
                strcpy(text_buf, race_types[race].name);
            strcat(text_buf, " ");
            strcat(text_buf, unit_types[type].name);
        } else {
            strcpy(text_buf, unit_types[type].name);
        }
        Set_Text_Shadow_Color(0xE7);
        c2[0] = 0xEC;
        c2[1] = 0x81;
        c2[2] = 0x81;
        Set_Font_Colors(1, c2);
        Set_Font_Style_Shadow_Down(1, 0xF, 0, 0);
        String_To_Upper(text_buf);
        Draw_String_Centered(0xBC, 0xA1, text_buf);
        Get_Unit_Enchantment_Names(unit, army_enchantment_names, &count);
        if (count > 0) {
            Set_Font_Style_Shadow_Down(1, 0xF, 0, 0);
            n = count;
            if (n > 4)
                n = 4;
            for (i = 0; i < n; i++) {
                if (n < 4)
                    Draw_String(0x90, i * 7 + 0xAC, army_enchantment_names[i]);
                else
                    Draw_String(0x90, i * 6 + 0xAC, army_enchantment_names[i]);
            }
        }
        Set_Text_Shadow_Color(0);
        FUN_4D060();
    }
}

/* Adds the Army List's click areas: one per unit in the shown rows, one per shown row, and one
   per hero slot whose hero is alive (-1000 and no unit for an empty slot). */
void far Army_List_Add_Controls(void)
{
    int x1, y1, x2, y2, unit;
    register int i, column; /* i: the row, then the hero slot */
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
        army_row_controls[num_army_row_controls] = Add_Click_Area(x1, y1, x2, y2, "", -1);
        num_army_row_controls++;
    }
    num_army_hero_controls = 6;
    for (i = 0; i < 6; i++) {
        unit = wizard_records[human_player].heroes[i].unit_idx;
        if (unit > -1 && unit_list[unit].owner != -1) {
            Army_List_Hero_Rect(i, &x1, &y1, &x2, &y2);
            army_hero_controls[i] = Add_Click_Area(x1, y1, x2, y2, "", -1);
            army_hero_units[i] = wizard_records[human_player].heroes[i].unit_idx;
        } else {
            army_hero_controls[i] = -1000;
            army_hero_units[i] = -1;
        }
    }
}

/* Gives the rectangle of the unit at a position in the Army List's grid of shown groups. */
void far Army_List_Unit_Rect(int position, int *x1, int *y1, int *x2, int *y2)
{
    int done, column;
    register int total, row;
    row = 0;
    total = army_row_unit_counts[row];
    done = 0;
    while (!done) {
        if (total > position) {
            total = total - army_row_unit_counts[row]; /* not -=, for the bytes */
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

void far FUN_4D060(void)
{
    int a, b, c;
    a = unit_list[army_list_units[army_list_selected]].x;
    b = unit_list[army_list_units[army_list_selected]].y;
    c = unit_list[army_list_units[army_list_selected]].plane;
    Draw_Minimap_Marking_Square(0x56, 0xa4, 0x31, 0x21, c, a, b);
}

/* Returns a unit's (unit_list index) position in the Army List's grid; if it is not shown,
   first scrolls the list down from its top until it is. */
int far Army_List_Scroll_To_Unit(int unit)
{
    int position, started;
    register int i, found;
    started = 0;
    found = 0;
    while (!found) {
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
    register int group, found, unit;
    army_num_units = 0;
    army_num_groups = 0;
    for (unit = 0; unit < unit_count; unit++) {
        if (unit_list[unit].owner == human_player) {
            army_num_units++;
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
    register int row, unit;
    Army_List_Set_Shown_Rows();
    position = 0;
    for (row = 0; row < num_shown_rows; row++) {
        army_row_unit_counts[row] = 0;
        for (unit = 0; unit < unit_count; unit++) {
            if (unit_list[unit].owner == human_player &&
                unit_list[unit].x == army_group_x[row + first_shown_row] &&
                unit_list[unit].y == army_group_y[row + first_shown_row] &&
                unit_list[unit].plane == army_group_plane[row + first_shown_row]) {
                army_list_units[position++] = unit;
                army_row_unit_counts[row] = army_row_unit_counts[row] + 1; /* not ++, for the bytes */
            }
        }
    }
}

/* Sets how many rows the Army List shows: six at most, and no more than there are groups. */
void far Army_List_Set_Shown_Rows(void)
{
    num_shown_rows = first_shown_row + 6;
    if (num_shown_rows > 6)
        num_shown_rows = 6;
    if (num_shown_rows > army_num_groups)
        num_shown_rows = army_num_groups;
}

void far FUN_4D351(void)
{
    register int i, unit;
    army_group_x = Near_Allocate_First(1000);
    army_group_y = Near_Allocate_Next(1000);
    army_group_plane = Near_Allocate_Next(1000);
    army_row_unit_counts = Near_Allocate_Next(0x36);
    army_list_units = Near_Allocate_Next(0x6C);
    text_buf = Near_Allocate_Next(100);
    for (i = 0; i < 20; i++)
        army_enchantment_names[i] = Near_Allocate_Next(20);
    army_unit_controls = Near_Allocate_Next(0x6C);
    army_hero_controls = Near_Allocate_Next(12);
    army_hero_units = Near_Allocate_Next(12);
    army_row_controls = Near_Allocate_Next(12);
    Set_Draw_To_Back_Page();
    item_slot_pictures[0] = FUN_08266("ARMYLIST", 0, screen_space);
    Draw_Picture(0, 0, item_slot_pictures[0]);
    Save_Back_Page_To_Page_2();
    army_list_up_arrow_picture = FUN_08266("ARMYLIST", 1, screen_space);
    army_list_down_arrow_picture = FUN_08283("ARMYLIST", 2, screen_space);
    army_list_info_button_picture = FUN_08283("ARMYLIST", 3, screen_space);
    army_list_ok_button_picture = FUN_08283("ARMYLIST", 4, screen_space);
    for (i = 0; i < 6; i++) {
        unit = wizard_records[human_player].heroes[i].unit_idx;
        if (unit > -1 && unit_list[unit].owner != -1)
            hero_portrait_pictures[i] = FUN_08283("PORTRAIT", unit_types[unit_list[unit].unit_type].building_1_or_portrait, screen_space);
    }
    minimap_picture = Allocate_Next_Space_Block(screen_space, 0x99);
}

/* Draws text wrapped within width; if it cannot be wrapped there at all (a single word too wide),
   draws its first half with a hyphen and its second half line_height lower. Not called. */
void far Draw_Hyphenated_Text(int x, int y, int width, int line_height, int align, char *text)
{
    int text_width, second_len;
    char part[12];
    register int i, first_len;
    text_width = Get_Wrapped_Text_Width(width, text, align);
    if (text_width < 1) {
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

