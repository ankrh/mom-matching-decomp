/* Pick_Spell_Target runs the map view's spell target picker for one selection kind (unit, group, space, city or node), returning the chosen target and its screen position.
   Add_Spell_Target_Controls adds the spell target screen's controls.
   Draw_Spell_Target_Screen draws the spell target screen: map view, main screen frame and casting panel.
   Square_To_Map_View_Position turns a map square into its screen position in the map view, if it is in view.
   Allocate_Spell_Target_Buffers allocates the spell target screen's buffers.
   Build_Spell_Target_Prompt writes the casting prompt naming the target kind and the spell.
   Clamp_Spell_Target_Cell sets a map view cell, moved in off the view's edge (uncalled).
   Clear_Spell_Target clears the spell target.
   Set_Spell_Target_Friendly_Group targets a friendly group.
   Set_Spell_Target_City targets a city.
   Set_Spell_Target_Enemy_Group targets an enemy group.
   Set_Spell_Target_Node targets a magic node.
   Set_Spell_Target_Square targets the map square under a map view cell, if it is explored or the spell is Earth Lore.
   Set_Spell_Target_Mouse_Regions builds the 12 by 10 map view's click regions, marking which cells are valid targets for the current selection kind.
   Draw_Casting_Panel draws the casting prompt and advances its animation counters.
 */
#include "MOM.H"
int spell_target_spell;
int spell_target_start_plane;
int g_C142;
int g_C144;
char g_C146[2];
char *spell_target_prompt;
char g_C14A[22];
int spell_target_row; /* map view row 1..8 */
int spell_target_col; /* map view column 1..10 */
int spell_target_kind; /* 0 friendly unit, 1 friendly group, 2 enemy unit, 3 enemy group, 4 space, 5 friendly city, 6 enemy city, 7 magic node */
int spell_target_plane; /* plane of a target space, else -1 */
int spell_target_y; /* y of a target space, else -1 */
int spell_target; /* unit, city or node index, or x of a target space; -1 none */
int spell_target_cursor; /* mouse cursor over a valid target */
struct Mouse_Region *spell_target_mouse_regions;
int casting_cycle_down; /* counts down 3..0 each draw */
int casting_cycle_up; /* counts up 0..3 each draw */
int spell_target_cancel_control;
int spell_target_cursor_frame = 0; /* 0..4, added to the first target cursor */
/* Runs the map view's spell target screen, where the human player picks a target of the kind (as spell_target_kind) for spell_name;
   returns 1 with the target (*target_y, *target_plane -1 unless a square) and its cell's screen position, or 0 if cancelled. */
int far Pick_Spell_Target(int kind, int *target, int *target_y, int *target_plane, int *target_left, int *target_top, char *spell_name)
{
    int done;
    int input;
    int hovered; /* never read */
    int x; /* a cell's screen position, or the minimap's top left square */
    int y;
    int redraw;
    int result;
    int unused_1, unused_2, unused_3; /* set each pass, never read */
    int garrison_count;
    int garrison[9];
    register int occupant, valid; /* occupant: unit, 1000 + city or 1100 + node, as in map_view_squares */

    screen_transition = 0;
    spell_target_spell = wizard_records[human_player].casting_spell;
    casting_cycle_down = 0;
    casting_cycle_up = 0;
    spell_target_kind = kind;
    result = 1;
    spell_target = -1;
    spell_target_y = -1;
    spell_target_plane = -1;
    g_C144 = 0;
    g_C142 = 1;
    spell_target_start_plane = map_plane;
    Stop_Group_Blink();
    Set_Text_Shadow_Color(0);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
    Allocate_Spell_Target_Buffers();
    Build_Spell_Target_Prompt(spell_target_kind, spell_name);
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Set_Spell_Target_Mouse_Regions();
    Reset_Map_Draw();
    Build_Main_Screen_Minimap();
    Clear_Help_Regions();
    Set_Spell_Target_Help();
    Set_Input_Delay(4);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_Spell_Target_Controls();
        unused_1 = -1000;
        unused_2 = -1000;
        unused_3 = -1000;
        input = Get_Input();
        hovered = Get_Hovered_Control();
        if (input == spell_target_cancel_control) {
            Play_Click_Sound();
            result = 0;
            done = -1;
        }
        if (input == plane_control) {
            Play_Click_Sound();
            Change_Planes(human_player, &map_view_x, &map_view_y, &map_plane);
            Reset_Map_Draw();
            Build_Main_Screen_Minimap();
            Disable_Redraw_Routine();
            Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
            Set_Spell_Target_Mouse_Regions();
        }
        if (input == map_grid_control) {
            valid = 0;
            if (spell_target_kind == 7) {
                occupant = Find_Node_At((map_view_x + map_grid_col) % 60, (map_view_y + map_grid_row) % 40, map_plane);
                if (occupant != -1)
                    occupant += 1100;
            } else {
                occupant = map_view_squares[map_grid_row][map_grid_col];
            }
            if (occupant != -1) {
                Play_Click_Sound();
                occupant = abs(occupant);
                if (spell_target_kind == 4) {
                    done = Set_Spell_Target_Square(map_grid_col, map_grid_row);
                } else {
                    /* a square target (kind 4) never gets here; the tests for it below are dead */
                    if (occupant < 1000) {
                        if (unit_list[occupant].owner == human_player) {
                            if (spell_target_kind == 0 || spell_target_kind == 1 || spell_target_kind == 4)
                                valid = 1;
                        } else if (spell_target_kind == 3 || spell_target_kind == 2 || spell_target_kind == 4) {
                            valid = 1;
                        }
                    } else if (occupant < 1100) {
                        /* a city: a unit or group target is the city's first garrison unit */
                        occupant = occupant - 1000;
                        switch (spell_target_kind) {
                        case 5:
                            if (city_list[occupant].owner == human_player)
                                valid = 1;
                            break;
                        case 6:
                            if (city_list[occupant].owner != human_player)
                                valid = 1;
                            break;
                        case 0:
                        case 1:
                            if (city_list[occupant].owner == human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0) {
                                    occupant = garrison[0];
                                    valid = 1;
                                }
                            }
                            break;
                        case 2:
                        case 3:
                            if (city_list[occupant].owner != human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0) {
                                    occupant = garrison[0];
                                    valid = 1;
                                }
                            }
                            break;
                        }
                    } else if (spell_target_kind == 7) {
                        occupant = occupant - 1100;
                        valid = 1;
                    }
                    if (valid == 1) {
                        spell_target_col = map_grid_col;
                        spell_target_row = map_grid_row;
                        if (spell_target_col == 0) spell_target_col++;
                        if (spell_target_col == 11) spell_target_col--;
                        if (spell_target_row == 0) spell_target_row++;
                        if (spell_target_row == 9) spell_target_row--;
                        switch (spell_target_kind) {
                        case 4:
                            Set_Spell_Target_Square(map_grid_col, map_grid_row);
                            done = 1;
                            break;
                        case 5:
                            Set_Spell_Target_City(occupant);
                            done = 1;
                            break;
                        case 6:
                            Set_Spell_Target_City(occupant);
                            done = 1;
                            break;
                        case 0:
                            /* a unit (here and in case 2): picked from its group's list, which may be cancelled */
                            x = map_grid_col * 20;
                            y = map_grid_row * 18 + 20;
                            spell_target = Show_Group_List(occupant, 1, x, y);
                            if (spell_target != -1) {
                                done = 1;
                            } else {
                                Clear_Help_Regions();
                                Clear_Spell_Target();
                                Allocate_Spell_Target_Buffers();
                                Build_Spell_Target_Prompt(spell_target_kind, spell_name);
                                Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
                                Set_Spell_Target_Mouse_Regions();
                                Clear_Help_Regions();
                                Set_Spell_Target_Help();
                                Reset_Map_Draw();
                                Build_Main_Screen_Minimap();
                                redraw = 1;
                            }
                            break;
                        case 1:
                            Set_Spell_Target_Friendly_Group(occupant);
                            done = 1;
                            break;
                        case 2:
                            x = map_grid_col * 20;
                            y = map_grid_row * 18 + 20;
                            spell_target = Show_Group_List(occupant, 1, x, y);
                            if (spell_target != -1) {
                                done = 1;
                            } else {
                                Clear_Help_Regions();
                                Clear_Spell_Target();
                                Allocate_Spell_Target_Buffers();
                                Build_Spell_Target_Prompt(spell_target_kind, spell_name);
                                Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
                                Set_Spell_Target_Mouse_Regions();
                                Reset_Map_Draw();
                                Build_Main_Screen_Minimap();
                                Clear_Help_Regions();
                                Set_Spell_Target_Help();
                                redraw = 1;
                            }
                            break;
                        case 3:
                            Set_Spell_Target_Enemy_Group(occupant);
                            done = 1;
                            break;
                        case 7:
                            Set_Spell_Target_Node(occupant);
                            done = 1;
                            break;
                        }
                    }
                }
            } else if (spell_target_kind == 4) {
                done = Set_Spell_Target_Square(map_grid_col, map_grid_row);
            }
        }
        if (abs(input) == minimap_control) {
            Play_Click_Sound();
            Get_Minimap_Origin(&x, &y, (map_view_x + 6) % 60, map_view_y + 5, 58, 30);
            map_view_target_x = minimap_grid_col + x;
            map_view_target_y = minimap_grid_row + y;
            Clamp_Map_View_Target();
            Center_Map_View(&map_view_x, &map_view_y, map_view_target_x, map_view_target_y, map_plane);
            Build_Main_Screen_Minimap();
            Set_Spell_Target_Mouse_Regions();
            Reset_Map_Draw();
            redraw = 1;
        }
        if (input == -map_grid_control) {
            /* right click: view the group or city of the target's side, or recentre the view on an empty square */
            occupant = map_view_squares[map_grid_row][map_grid_col];
            if (occupant != -1) {
                Play_Click_Sound();
                occupant = abs(occupant);
                if (occupant < 1000) {
                    if (unit_list[occupant].owner == human_player) {
                        if (spell_target_kind == 0 || spell_target_kind == 1) {
                            x = map_grid_col * 20;
                            y = map_grid_row * 18 + 20;
                            Clear_Help_Regions();
                            Show_Group_List(occupant, 0, x, y);
                            Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
                            Allocate_Spell_Target_Buffers();
                            Build_Spell_Target_Prompt(spell_target_kind, spell_name);
                            Set_Spell_Target_Mouse_Regions();
                            Reset_Map_Draw();
                            Build_Main_Screen_Minimap();
                            Clear_Help_Regions();
                            Set_Spell_Target_Help();
                            redraw = 1;
                        }
                    } else if (spell_target_kind == 2 || spell_target_kind == 3) {
                        x = map_grid_col * 20;
                        y = map_grid_row * 18 + 20;
                        Clear_Help_Regions();
                        Show_Group_List(occupant, 0, x, y);
                        Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
                        Allocate_Spell_Target_Buffers();
                        Build_Spell_Target_Prompt(spell_target_kind, spell_name);
                        Set_Spell_Target_Mouse_Regions();
                        Reset_Map_Draw();
                        Build_Main_Screen_Minimap();
                        Clear_Help_Regions();
                        Set_Spell_Target_Help();
                        redraw = 1;
                    }
                } else if (occupant < 1100) {
                    valid = 0;
                    occupant = occupant - 1000;
                    switch (spell_target_kind) {
                    case 5:
                        if (city_list[occupant].owner == human_player)
                            valid = 1;
                        break;
                    case 6:
                        if (city_list[occupant].owner != human_player)
                            valid = 1;
                        break;
                    case 0:
                    case 1:
                        if (city_list[occupant].owner == human_player)
                            valid = 1;
                        break;
                    case 2:
                    case 3:
                        if (city_list[occupant].owner != human_player)
                            valid = 1;
                        break;
                    }
                    if (valid == 1) {
                        cur_city = occupant;
                        Clear_Help_Regions();
                        Run_City_View_Screen();
                        Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
                        Allocate_Spell_Target_Buffers();
                        Build_Spell_Target_Prompt(spell_target_kind, spell_name);
                        Set_Spell_Target_Mouse_Regions();
                        Reset_Map_Draw();
                        Build_Main_Screen_Minimap();
                        Clear_Help_Regions();
                        Set_Spell_Target_Help();
                        redraw = 1;
                    }
                }
            } else {
                map_view_target_x += map_grid_col - 6;
                map_view_target_y += map_grid_row - 5;
                Clamp_Map_View_Target();
            }
        }
        /* BUG: redraw is not set before the loop, so the first pass draws the screen only if
           the stack happens to hold 0 there; else the first frame is shown a pass late. */
        if (done == 0 && redraw == 0) {
            Draw_Spell_Target_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    Clear_Controls();
    Reset_Window();
    Reset_Map_Draw();
    *target = spell_target;
    *target_y = spell_target_y;
    *target_plane = spell_target_plane;
    *target_left = spell_target_col * 20;
    *target_top = spell_target_row * 18 + 20;
    return result;
}

/* Adds the spell target screen's controls: the menu bar buttons, the map and minimap click grids while
   the view is not scrolling, and the Cancel (C) button; the other main-screen controls are cleared. */
void far Add_Spell_Target_Controls(void)
{
    map_grid_control = -1000;
    minimap_control = -1000;
    g_C04C = -1000;
    g_C04A = -1000;
    g_C048 = -1000;
    g_C046 = -1000;
    Add_Menu_Bar_Buttons();
    /* the same view test twice: one if around both calls compiles differently */
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        map_grid_control = Add_Grid_Control(0, 20, 20, 18, 12, 10, &map_grid_col, &map_grid_row, -1);
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        minimap_control = Add_Grid_Control(251, 21, 1, 1, 58, 30, &minimap_grid_col, &minimap_grid_row, -1);
    spell_target_cancel_control = Add_Button(263, 181, "", panel_cancel_button_picture, "C", -1);
}

/* Draws the spell target screen to the back page: the scrolled map view, the main screen's frame, minimap,
   buttons, gold and mana, and the casting panel with Cancel; also rebuilds the map view's target regions. */
void far Draw_Spell_Target_Screen(void)
{
    Reset_Window();
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Scroll_And_Draw_Map_View(0, 20, 12, 10, &map_view_x, &map_view_y, map_plane, map_view_target_x, map_view_target_y, human_player);
    Draw_Picture(0, 0, main_screen_background_picture);
    Draw_Minimap(251, 21, 58, 30);
    Draw_Disabled_Order_Buttons();
    Draw_Menu_Bar_Buttons();
    Draw_Gold_And_Mana();
    Draw_Casting_Panel();
    Set_Spell_Target_Mouse_Regions();
    Set_Picture_Frame(panel_cancel_button_picture, 0);
    Draw_Picture(263, 181, panel_cancel_button_picture);
}

/* Turns the map square *x, *y into the screen position of its cell in the 12 by 10 map view whose
   top left square is view_x, view_y (the view may wrap past x 59); 1 if it is in view, else 0 and 0, 0. */
int far Square_To_Map_View_Position(int view_x, int view_y, int *x, int *y)
{
    int row, in_view;
    int col;

    in_view = 0;
    row = *y;
    if (row >= view_y && row < view_y + 10) {
        row = row - view_y;
        col = *x;
        if (col >= view_x && col < view_x + 12) {
            col -= view_x;
            in_view = 1;
        } else {
            col += 60;
            if (col >= view_x && col < view_x + 12) {
                col -= view_x;
                in_view = 1;
            }
        }
    }
    if (in_view == 1) {
        *x = col * 20;
        *y = row * 18 + 20;
    } else {
        *x = 0;
        *y = 0;
    }
    return in_view;
}

/* Allocates the spell target screen's buffers anew: the main screen's minimap_picture first in
   screen_space, then near the map view's mouse regions and the casting prompt. */
void far Allocate_Spell_Target_Buffers(void)
{
    minimap_picture = Allocate_First_Space_Block(screen_space, 0x12f);
    spell_target_mouse_regions = Near_Allocate_First(0x618);
    spell_target_prompt = Near_Allocate_Next(100);
}

/* Writes the casting prompt "Select a <kind> as the target for a <spell_name> spell." into
   spell_target_prompt, kind as in spell_target_kind; \002 and \001 set off the spell's name. */
void far Build_Spell_Target_Prompt(int kind, char *spell_name)
{
    strcpy(spell_target_prompt, "Select a");
    switch (kind) {
    case 0: strcat(spell_target_prompt, " friendly unit "); break;
    case 1: strcat(spell_target_prompt, " friendly group "); break;
    case 2: strcat(spell_target_prompt, "n enemy unit "); break;
    case 3: strcat(spell_target_prompt, "n enemy group "); break;
    case 4: strcat(spell_target_prompt, " space "); break;
    case 5: strcat(spell_target_prompt, " friendly city "); break;
    case 6: strcat(spell_target_prompt, "n enemy city "); break;
    case 7: strcat(spell_target_prompt, " magic node "); break;
    }
    strcat(spell_target_prompt, "as the target for ");
    strcat(spell_target_prompt, Indefinite_Article((int)spell_name));
    strcat(spell_target_prompt, " \002");
    strcat(spell_target_prompt, spell_name);
    strcat(spell_target_prompt, "\001 spell.");
}

/* Sets *col, *row to the map view cell new_col, new_row, moved in off the view's edge, as
   Pick_Spell_Target keeps spell_target_col and spell_target_row (uncalled). */
void far Clamp_Spell_Target_Cell(int *col, int *row, int new_col, int new_row)
{
    *col = new_col;
    *row = new_row;
    if (*col == 0) ++*col;
    if (*col == 11) --*col;
    if (*row == 0) ++*row;
    if (*row == 9) --*row;
}

/* Clears the spell target: no unit, city, node or square chosen. */
void far Clear_Spell_Target(void)
{
    spell_target = -1;
    spell_target_y = -1;
    spell_target_plane = -1;
}

/* Targets the friendly group of the unit unit_idx. */
void far Set_Spell_Target_Friendly_Group(int unit_idx)
{
    spell_target = unit_idx;
    spell_target_y = -1;
    spell_target_plane = -1;
}

/* Targets the city city_idx, friendly or enemy. */
void far Set_Spell_Target_City(int city_idx)
{
    spell_target = city_idx;
    spell_target_y = -1;
    spell_target_plane = -1;
}

/* Targets the enemy group of the unit unit_idx. */
void far Set_Spell_Target_Enemy_Group(int unit_idx)
{
    spell_target = unit_idx;
    spell_target_y = -1;
    spell_target_plane = -1;
}

/* Targets the magic node node_idx. */
void far Set_Spell_Target_Node(int node_idx)
{
    spell_target = node_idx;
    spell_target_y = -1;
    spell_target_plane = -1;
}

/* Targets the map square under map view cell col, row; 1 if it is explored or the spell is
   Earth Lore (spell 10), else 0 and the target is cleared. */
int far Set_Spell_Target_Square(int col, int row)
{
    int result = 0;
    spell_target_col = col;
    spell_target_row = row;
    if (spell_target_col == 0) spell_target_col++;
    if (spell_target_col == 11) spell_target_col--;
    if (spell_target_row == 0) spell_target_row++;
    if (spell_target_row == 9) spell_target_row--;
    spell_target = map_view_x + col;
    if (spell_target >= 60) spell_target = spell_target - 60;
    spell_target_y = map_view_y + row;
    spell_target_plane = map_plane;
    if (square_explored[spell_target_plane][spell_target_y][spell_target] == 0 && spell_target_spell != 10) {
        spell_target = -1;
        spell_target_y = -1;
        spell_target_plane = -1;
    } else result = 1;
    return result;
}

/* Gives each cell of the 12 by 10 map view a mouse region: the animated target cursor over a valid target
   for spell_target_kind (a space must be explored, unless for Earth Lore), else cursor 3; cursor 1 outside. */
void far Set_Spell_Target_Mouse_Regions(void)
{
    int col, row, square_x, square_y, left, top, right, bottom;
    int garrison_count;
    int garrison[9];
    register int region, occupant; /* occupant: unit, 1000 + city or 1100 + node, as in map_view_squares */

    if (spell_target_kind == 7)
        Add_Nodes_To_Map_View_Squares(map_view_x, map_view_y, map_plane);
    spell_target_mouse_regions[0].cursor = 1;
    spell_target_mouse_regions[0].hotspot = 0;
    spell_target_mouse_regions[0].x1 = 0;
    spell_target_mouse_regions[0].y1 = 0;
    spell_target_mouse_regions[0].x2 = 319;
    spell_target_mouse_regions[0].y2 = 199;
    spell_target_cursor = spell_target_cursor_frame + 9;
    region = 1;
    for (row = 0; row < 10; row++) {
        for (col = 0; col < 12; col++) {
            left = col * 20;
            top = row * 18 + 20;
            right = left + 19;
            bottom = top + 17;
            spell_target_mouse_regions[region].hotspot = 0;
            spell_target_mouse_regions[region].x1 = left;
            spell_target_mouse_regions[region].y1 = top;
            spell_target_mouse_regions[region].x2 = right;
            spell_target_mouse_regions[region].y2 = bottom;
            if (spell_target_kind == 4) {
                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                square_x = map_view_x + col;
                if (square_x >= 60) square_x = square_x - 60;
                square_y = map_view_y + row;
                if (square_explored[map_plane][square_y][square_x] == 0 && spell_target_spell != 10)
                    spell_target_mouse_regions[region].cursor = 3;
            } else {
                spell_target_mouse_regions[region].cursor = 3;
                occupant = map_view_squares[row][col];
                if (occupant != -1) {
                    occupant = abs(occupant);
                    if (occupant < 1000) {
                        switch (spell_target_kind) {
                        case 0:
                        case 1:
                            if (unit_list[occupant].owner == human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            else
                                spell_target_mouse_regions[region].cursor = 3;
                            break;
                        case 2:
                        case 3:
                            if (unit_list[occupant].owner != human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            else
                                spell_target_mouse_regions[region].cursor = 3;
                            break;
                        }
                    } else if (occupant < 1100) {
                        occupant = occupant - 1000;
                        switch (spell_target_kind) {
                        case 5:
                            if (city_list[occupant].owner == human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            break;
                        case 6:
                            if (city_list[occupant].owner != human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            break;
                        case 0:
                        case 1:
                            if (city_list[occupant].owner == human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0)
                                    spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            }
                            break;
                        case 2:
                        case 3:
                            if (city_list[occupant].owner != human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0)
                                    spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            }
                        }
                    } else if (spell_target_kind == 7) {
                        spell_target_mouse_regions[region].cursor = spell_target_cursor;
                    }
                }
            }
            region++;
        }
    }
    Set_Mouse_Regions(region, spell_target_mouse_regions);
    if (spell_target_kind == 7)
        Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    spell_target_cursor_frame = (spell_target_cursor_frame + 1) % 5;
}

/* Draws the casting panel at the right of the map view: "Casting" over the casting prompt, with the
   Cancel panel below; steps casting_cycle_down and casting_cycle_up on through 0..3. */
void far Draw_Casting_Panel(void)
{
    char cycle_colors[8]; /* filled but never used */
    int first_color, i;
    char font_colors[4];
    register int cycle_length;

    Draw_Picture(242, 173, bottom_panel_backdrop_picture);
    first_color = 124;
    cycle_length = 4;
    for (i = 0; i < cycle_length; i++)
        cycle_colors[i] = first_color + i;
    Draw_Picture(240, 76, casting_panel_picture);
    Draw_Picture(240, 173, cancel_panel_picture);
    font_colors[0] = 8;
    font_colors[1] = 0xa1;
    font_colors[2] = 0xa1;
    Set_Font_Colors(1, font_colors);
    Set_Font_Style_Shadow_Down(4, 0, 0, 0);
    Set_Text_Shadow_Color(0x94);
    Draw_String_Centered(280, 80, "Casting");
    Set_Font_Style_Shadow_Down(1, 0, 15, 15);
    Set_Text_Shadow_Color(0x94);
    casting_cycle_down--;
    if (casting_cycle_down < 0) casting_cycle_down = cycle_length - 1;
    casting_cycle_up++;
    if (casting_cycle_up == cycle_length) casting_cycle_up = 0;
    Draw_Wrapped_Text(249, 114, 60, spell_target_prompt, 0);
    Set_Text_Shadow_Color(0);
}

