/* The overland spell target screen: the map view on which the human player picks a unit, group, city,
   magic node or map square as the target of an overland spell, with its controls, its drawing, its
   casting panel and the map view's target cursors. */
#include "GLOBALS.H"
int spell_target_spell;
int unused_spell_target_start_plane;
int unused_C142;
int unused_C144;
char unused_C146[2];
char *spell_target_prompt;
char unused_C14A[22];
int spell_target_row; /* map view row 1..8 */
int spell_target_col; /* map view column 1..10 */
int spell_target_kind; /* a TARGET_ constant */
int spell_target_plane; /* plane of a target space, else -1 */
int spell_target_y; /* y of a target space, else -1 */
int spell_target; /* unit, city or node index, or x of a target space; -1 none */
int spell_target_cursor; /* mouse cursor over a valid target */
struct Mouse_Region *spell_target_mouse_regions;
int casting_cycle_down; /* counts down 3..0 each draw */
int casting_cycle_up; /* counts up 0..3 each draw */
int spell_target_cancel_control;
int spell_target_cursor_frame = 0; /* 0..4, added to the first target cursor */

/* Runs the map view's spell target screen, where the human player picks a target of the kind (as
   spell_target_kind) for spell_name; returns 1 with the target (*target_y, *target_plane -1 unless a
   square) and its cell's screen position, or 0 if cancelled. */
int far Pick_Spell_Target(int kind, int *target, int *target_y, int *target_plane, int *target_left,
    int *target_top, char *spell_name)
{
    int done;
    int input;
    int unused_hovered;
    int x; /* a cell's screen position, or the minimap's top left square */
    int y;
    int redraw;
    int result;
    int unused_1, unused_2, unused_3;
    int garrison_count;
    int garrison[MAX_STACK_UNITS];
    int occupant, valid; /* occupant: unit, MAP_VIEW_CITY + city or MAP_VIEW_NODE + node, as in map_view_squares */

    screen_transition = TRANSITION_NONE;
    spell_target_spell = wizard_records[human_player].casting_spell;
    casting_cycle_down = 0;
    casting_cycle_up = 0;
    spell_target_kind = kind;
    result = 1;
    spell_target = -1;
    spell_target_y = -1;
    spell_target_plane = -1;
    unused_C144 = 0;
    unused_C142 = 1;
    unused_spell_target_start_plane = map_plane;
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
        unused_1 = NO_CONTROL;
        unused_2 = NO_CONTROL;
        unused_3 = NO_CONTROL;
        input = Get_Input();
        unused_hovered = Get_Hovered_Control();
        if (input == spell_target_cancel_control) {
            Play_Click_Sound();
            result = 0;
            done = -1;
        }
        if (input == plane_control) {
            Play_Click_Sound();
            /* BUG: looking at the other plane for a target takes the units selected on the main screen
               there too, when they can change planes; and where they cannot cross at their square, it
               refuses to show that plane. Change_Planes is the main screen's Plane button, which moves
               the units with the view, as in Run_Surveyor_Screen. */
            Change_Planes(human_player, &map_view_x, &map_view_y, &map_plane);
            Reset_Map_Draw();
            Build_Main_Screen_Minimap();
            Disable_Redraw_Routine();
            Set_Redraw_Routine(Draw_Spell_Target_Screen, 1);
            Set_Spell_Target_Mouse_Regions();
        }
        /* a click on the map picks what stands there, if it is of the kind the spell needs */
        if (input == map_grid_control) {
            valid = 0;
            if (spell_target_kind == TARGET_NODE) {
                /* BUG: a click on unexplored land takes the node hidden there as Warp Node's target,
                   though the cursor shows it is not allowed. Find_Node_At does not test whether the
                   square is explored, as Add_Nodes_To_Map_View_Squares does for the cursor. */
                occupant = Find_Node_At((map_view_x + map_grid_col) % MAP_WIDTH,
                    (map_view_y + map_grid_row) % MAP_HEIGHT, map_plane);
                if (occupant != -1)
                    occupant += MAP_VIEW_NODE;
            } else {
                occupant = map_view_squares[map_grid_row][map_grid_col];
            }
            if (occupant != -1) {
                Play_Click_Sound();
                occupant = abs(occupant);
                if (spell_target_kind == TARGET_SQUARE) {
                    done = Set_Spell_Target_Square(map_grid_col, map_grid_row);
                } else {
                    /* a square target never gets here; the tests for it below are dead */
                    if (occupant < MAP_VIEW_CITY) {
                        if (unit_list[occupant].owner == human_player) {
                            if (spell_target_kind == TARGET_FRIENDLY_UNIT ||
                                spell_target_kind == TARGET_FRIENDLY_GROUP ||
                                spell_target_kind == TARGET_SQUARE)
                                valid = 1;
                        } else if (spell_target_kind == TARGET_ENEMY_GROUP ||
                            spell_target_kind == TARGET_ENEMY_UNIT || spell_target_kind == TARGET_SQUARE) {
                            valid = 1;
                        }
                    } else if (occupant < MAP_VIEW_NODE) {
                        /* a city: a unit or group target is the city's first garrison unit */
                        occupant = occupant - MAP_VIEW_CITY;
                        switch (spell_target_kind) {
                        case TARGET_FRIENDLY_CITY:
                            if (city_list[occupant].owner == human_player)
                                valid = 1;
                            break;
                        case TARGET_ENEMY_CITY:
                            if (city_list[occupant].owner != human_player)
                                valid = 1;
                            break;
                        case TARGET_FRIENDLY_UNIT:
                        case TARGET_FRIENDLY_GROUP:
                            if (city_list[occupant].owner == human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0) {
                                    occupant = garrison[0];
                                    valid = 1;
                                }
                            }
                            break;
                        case TARGET_ENEMY_UNIT:
                        case TARGET_ENEMY_GROUP:
                            if (city_list[occupant].owner != human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0) {
                                    occupant = garrison[0];
                                    valid = 1;
                                }
                            }
                            break;
                        }
                    } else if (spell_target_kind == TARGET_NODE) {
                        occupant = occupant - MAP_VIEW_NODE;
                        valid = 1;
                    }
                    if (valid == 1) {
                        spell_target_col = map_grid_col;
                        spell_target_row = map_grid_row;
                        if (spell_target_col == 0) spell_target_col++;
                        if (spell_target_col == MAP_VIEW_WIDTH - 1) spell_target_col--;
                        if (spell_target_row == 0) spell_target_row++;
                        if (spell_target_row == MAP_VIEW_HEIGHT - 1) spell_target_row--;
                        switch (spell_target_kind) {
                        case TARGET_SQUARE:
                            Set_Spell_Target_Square(map_grid_col, map_grid_row);
                            done = 1;
                            break;
                        case TARGET_FRIENDLY_CITY:
                            Set_Spell_Target_City(occupant);
                            done = 1;
                            break;
                        case TARGET_ENEMY_CITY:
                            Set_Spell_Target_City(occupant);
                            done = 1;
                            break;
                        case TARGET_FRIENDLY_UNIT:
                            /* a unit (here and for TARGET_ENEMY_UNIT): picked from its group's list, which
                               may be cancelled */
                            x = map_grid_col * MAP_SQUARE_WIDTH;
                            y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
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
                        case TARGET_FRIENDLY_GROUP:
                            Set_Spell_Target_Friendly_Group(occupant);
                            done = 1;
                            break;
                        case TARGET_ENEMY_UNIT:
                            x = map_grid_col * MAP_SQUARE_WIDTH;
                            y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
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
                        case TARGET_ENEMY_GROUP:
                            Set_Spell_Target_Enemy_Group(occupant);
                            done = 1;
                            break;
                        case TARGET_NODE:
                            Set_Spell_Target_Node(occupant);
                            done = 1;
                            break;
                        }
                    }
                }
            } else if (spell_target_kind == TARGET_SQUARE) {
                done = Set_Spell_Target_Square(map_grid_col, map_grid_row);
            }
        }
        /* a click on the minimap moves the map view */
        if (abs(input) == minimap_control) {
            Play_Click_Sound();
            Get_Minimap_Origin(&x, &y, (map_view_x + MAP_VIEW_WIDTH / 2) % MAP_WIDTH,
                map_view_y + MAP_VIEW_HEIGHT / 2, MINIMAP_WIDTH, MINIMAP_HEIGHT);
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
            /* right click: view the group or city of the target's side, or recenter the view on an empty square */
            occupant = map_view_squares[map_grid_row][map_grid_col];
            if (occupant != -1) {
                Play_Click_Sound();
                occupant = abs(occupant);
                if (occupant < MAP_VIEW_CITY) {
                    if (unit_list[occupant].owner == human_player) {
                        if (spell_target_kind == TARGET_FRIENDLY_UNIT || spell_target_kind == TARGET_FRIENDLY_GROUP) {
                            x = map_grid_col * MAP_SQUARE_WIDTH;
                            y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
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
                    } else if (spell_target_kind == TARGET_ENEMY_UNIT || spell_target_kind == TARGET_ENEMY_GROUP) {
                        x = map_grid_col * MAP_SQUARE_WIDTH;
                        y = map_grid_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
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
                } else if (occupant < MAP_VIEW_NODE) {
                    valid = 0;
                    occupant = occupant - MAP_VIEW_CITY;
                    switch (spell_target_kind) {
                    case TARGET_FRIENDLY_CITY:
                        if (city_list[occupant].owner == human_player)
                            valid = 1;
                        break;
                    case TARGET_ENEMY_CITY:
                        if (city_list[occupant].owner != human_player)
                            valid = 1;
                        break;
                    case TARGET_FRIENDLY_UNIT:
                    case TARGET_FRIENDLY_GROUP:
                        if (city_list[occupant].owner == human_player)
                            valid = 1;
                        break;
                    case TARGET_ENEMY_UNIT:
                    case TARGET_ENEMY_GROUP:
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
                map_view_target_x += map_grid_col - MAP_VIEW_WIDTH / 2;
                map_view_target_y += map_grid_row - MAP_VIEW_HEIGHT / 2;
                Clamp_Map_View_Target();
            }
        }
        /* redraw is not set before the loop, so a nonzero value left on the stack skips
           Draw_Spell_Target_Screen on the first pass; the next pass draws within microseconds, as
           Get_Input returns at once while input_delay counts down, so no frame is lost. */
        if (done == 0 && redraw == 0) {
            Draw_Spell_Target_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Set_Mouse_Regions(1, standard_mouse_regions);
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    Clear_Controls();
    Reset_Window();
    Reset_Map_Draw();
    *target = spell_target;
    *target_y = spell_target_y;
    *target_plane = spell_target_plane;
    *target_left = spell_target_col * MAP_SQUARE_WIDTH;
    *target_top = spell_target_row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
    return result;
}

/* Adds the spell target screen's controls: the menu bar buttons, the map and minimap click grids while
   the view is not scrolling, and the Cancel (C) button; the other main-screen controls are cleared. */
void far Add_Spell_Target_Controls(void)
{
    map_grid_control = NO_CONTROL;
    minimap_control = NO_CONTROL;
    unused_control_4 = NO_CONTROL;
    unused_control_3 = NO_CONTROL;
    unused_control_2 = NO_CONTROL;
    unused_control_1 = NO_CONTROL;
    Add_Menu_Bar_Buttons();
    /* the same view test twice: one if around both calls compiles differently */
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        map_grid_control = Add_Grid_Control(0, MAP_VIEW_TOP, MAP_SQUARE_WIDTH, MAP_SQUARE_HEIGHT,
            MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, &map_grid_col, &map_grid_row, -1);
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        minimap_control = Add_Grid_Control(MINIMAP_LEFT, MINIMAP_TOP, 1, 1, MINIMAP_WIDTH, MINIMAP_HEIGHT,
            &minimap_grid_col, &minimap_grid_row, -1);
    spell_target_cancel_control = Add_Button(263, 181, "", panel_cancel_button_picture, "C", -1);
}

/* Draws the spell target screen to the back page: the scrolled map view, the main screen's frame, minimap,
   buttons, gold and mana, and the casting panel with Cancel; also rebuilds the map view's target regions. */
void far Draw_Spell_Target_Screen(void)
{
    Reset_Window();
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Scroll_And_Draw_Map_View(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, &map_view_x, &map_view_y, map_plane,
        map_view_target_x, map_view_target_y, human_player);
    Draw_Picture(0, 0, main_screen_background_picture);
    Draw_Minimap(MINIMAP_LEFT, MINIMAP_TOP, MINIMAP_WIDTH, MINIMAP_HEIGHT);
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
    if (row >= view_y && row < view_y + MAP_VIEW_HEIGHT) {
        row = row - view_y;
        col = *x;
        if (col >= view_x && col < view_x + MAP_VIEW_WIDTH) {
            col -= view_x;
            in_view = 1;
        } else {
            col += MAP_WIDTH;
            if (col >= view_x && col < view_x + MAP_VIEW_WIDTH) {
                col -= view_x;
                in_view = 1;
            }
        }
    }
    if (in_view == 1) {
        *x = col * MAP_SQUARE_WIDTH;
        *y = row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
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
    minimap_picture = Allocate_First_Space_Block(screen_space, 0x12F);
    spell_target_mouse_regions = Near_Allocate_First(0x618);
    spell_target_prompt = Near_Allocate_Next(100);
}

/* Writes the casting prompt "Select a <kind> as the target for a <spell_name> spell." into
   spell_target_prompt, kind as in spell_target_kind; \002 and \001 set off the spell's name. */
void far Build_Spell_Target_Prompt(int kind, char *spell_name)
{
    strcpy(spell_target_prompt, "Select a");
    switch (kind) {
    case TARGET_FRIENDLY_UNIT: strcat(spell_target_prompt, " friendly unit "); break;
    case TARGET_FRIENDLY_GROUP: strcat(spell_target_prompt, " friendly group "); break;
    case TARGET_ENEMY_UNIT: strcat(spell_target_prompt, "n enemy unit "); break;
    case TARGET_ENEMY_GROUP: strcat(spell_target_prompt, "n enemy group "); break;
    case TARGET_SQUARE: strcat(spell_target_prompt, " space "); break;
    case TARGET_FRIENDLY_CITY: strcat(spell_target_prompt, " friendly city "); break;
    case TARGET_ENEMY_CITY: strcat(spell_target_prompt, "n enemy city "); break;
    case TARGET_NODE: strcat(spell_target_prompt, " magic node "); break;
    }
    strcat(spell_target_prompt, "as the target for ");
    strcat(spell_target_prompt, Indefinite_Article(spell_name));
    strcat(spell_target_prompt, " \002");
    strcat(spell_target_prompt, spell_name);
    strcat(spell_target_prompt, "\001 spell.");
}

/* Sets *col, *row to the map view cell new_col, new_row, moved in off the view's edge, as
   Pick_Spell_Target keeps spell_target_col and spell_target_row. */
void far Unused_Clamp_Spell_Target_Cell(int *col, int *row, int new_col, int new_row)
{
    *col = new_col;
    *row = new_row;
    if (*col == 0) ++*col;
    if (*col == MAP_VIEW_WIDTH - 1) --*col;
    if (*row == 0) ++*row;
    if (*row == MAP_VIEW_HEIGHT - 1) --*row;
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
   Earth Lore, else 0 and the target is cleared. */
int far Set_Spell_Target_Square(int col, int row)
{
    int result = 0;

    spell_target_col = col;
    spell_target_row = row;
    if (spell_target_col == 0) spell_target_col++;
    if (spell_target_col == MAP_VIEW_WIDTH - 1) spell_target_col--;
    if (spell_target_row == 0) spell_target_row++;
    if (spell_target_row == MAP_VIEW_HEIGHT - 1) spell_target_row--;
    spell_target = map_view_x + col;
    if (spell_target >= MAP_WIDTH) spell_target = spell_target - MAP_WIDTH;
    spell_target_y = map_view_y + row;
    spell_target_plane = map_plane;
    if (square_explored[spell_target_plane][spell_target_y][spell_target] == 0 &&
        spell_target_spell != SPELL_EARTH_LORE) {
        spell_target = -1;
        spell_target_y = -1;
        spell_target_plane = -1;
    } else result = 1;
    return result;
}

/* Gives each cell of the 12 by 10 map view a mouse region: the animated target cursor over a valid target
   for spell_target_kind (a space must be explored, unless for Earth Lore), else CURSOR_NOT_ALLOWED; the
   hand outside. */
void far Set_Spell_Target_Mouse_Regions(void)
{
    int col, row, square_x, square_y, left, top, right, bottom;
    int garrison_count;
    int garrison[MAX_STACK_UNITS];
    int region, occupant; /* occupant: unit, MAP_VIEW_CITY + city or MAP_VIEW_NODE + node, as in map_view_squares */

    if (spell_target_kind == TARGET_NODE)
        Add_Nodes_To_Map_View_Squares(map_view_x, map_view_y, map_plane);
    spell_target_mouse_regions[0].cursor = CURSOR_HAND;
    spell_target_mouse_regions[0].hotspot = 0;
    spell_target_mouse_regions[0].x1 = 0;
    spell_target_mouse_regions[0].y1 = 0;
    spell_target_mouse_regions[0].x2 = SCREEN_WIDTH - 1;
    spell_target_mouse_regions[0].y2 = SCREEN_HEIGHT - 1;
    spell_target_cursor = spell_target_cursor_frame + CURSOR_SPELL_ANIMATION;
    region = 1;
    for (row = 0; row < MAP_VIEW_HEIGHT; row++) {
        for (col = 0; col < MAP_VIEW_WIDTH; col++) {
            left = col * MAP_SQUARE_WIDTH;
            top = row * MAP_SQUARE_HEIGHT + MAP_VIEW_TOP;
            right = left + (MAP_SQUARE_WIDTH - 1);
            bottom = top + (MAP_SQUARE_HEIGHT - 1);
            spell_target_mouse_regions[region].hotspot = 0;
            spell_target_mouse_regions[region].x1 = left;
            spell_target_mouse_regions[region].y1 = top;
            spell_target_mouse_regions[region].x2 = right;
            spell_target_mouse_regions[region].y2 = bottom;
            if (spell_target_kind == TARGET_SQUARE) {
                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                square_x = map_view_x + col;
                if (square_x >= MAP_WIDTH) square_x = square_x - MAP_WIDTH;
                square_y = map_view_y + row;
                if (square_explored[map_plane][square_y][square_x] == 0 && spell_target_spell != SPELL_EARTH_LORE)
                    spell_target_mouse_regions[region].cursor = CURSOR_NOT_ALLOWED;
            } else {
                spell_target_mouse_regions[region].cursor = CURSOR_NOT_ALLOWED;
                occupant = map_view_squares[row][col];
                if (occupant != -1) {
                    occupant = abs(occupant);
                    /* a stack outside a city, or a city with its garrison */
                    if (occupant < MAP_VIEW_CITY) {
                        switch (spell_target_kind) {
                        case TARGET_FRIENDLY_UNIT:
                        case TARGET_FRIENDLY_GROUP:
                            if (unit_list[occupant].owner == human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            else
                                spell_target_mouse_regions[region].cursor = CURSOR_NOT_ALLOWED;
                            break;
                        case TARGET_ENEMY_UNIT:
                        case TARGET_ENEMY_GROUP:
                            if (unit_list[occupant].owner != human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            else
                                spell_target_mouse_regions[region].cursor = CURSOR_NOT_ALLOWED;
                            break;
                        }
                    } else if (occupant < MAP_VIEW_NODE) {
                        occupant = occupant - MAP_VIEW_CITY;
                        switch (spell_target_kind) {
                        case TARGET_FRIENDLY_CITY:
                            if (city_list[occupant].owner == human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            break;
                        case TARGET_ENEMY_CITY:
                            if (city_list[occupant].owner != human_player)
                                spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            break;
                        case TARGET_FRIENDLY_UNIT:
                        case TARGET_FRIENDLY_GROUP:
                            if (city_list[occupant].owner == human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0)
                                    spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            }
                            break;
                        case TARGET_ENEMY_UNIT:
                        case TARGET_ENEMY_GROUP:
                            if (city_list[occupant].owner != human_player) {
                                List_City_Garrison(occupant, &garrison_count, garrison);
                                if (garrison_count > 0)
                                    spell_target_mouse_regions[region].cursor = spell_target_cursor;
                            }
                        }
                    } else if (spell_target_kind == TARGET_NODE) {
                        spell_target_mouse_regions[region].cursor = spell_target_cursor;
                    }
                }
            }
            region++;
        }
    }
    Set_Mouse_Regions(region, spell_target_mouse_regions);
    if (spell_target_kind == TARGET_NODE)
        Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    spell_target_cursor_frame = (spell_target_cursor_frame + 1) % 5;
}

/* Draws the casting panel at the right of the map view: "Casting" over the casting prompt, with the
   Cancel panel below; steps casting_cycle_down and casting_cycle_up on through 0..3. */
void far Draw_Casting_Panel(void)
{
    char unused_cycle_colors[8];
    int first_color, i;
    char font_colors[4];
    int cycle_length;

    Draw_Picture(242, 173, bottom_panel_backdrop_picture);
    first_color = 0x7C;
    cycle_length = 4;
    for (i = 0; i < cycle_length; i++)
        unused_cycle_colors[i] = first_color + i;
    Draw_Picture(240, 76, casting_panel_picture);
    Draw_Picture(240, 173, cancel_panel_picture);
    font_colors[0] = 0x08;
    font_colors[1] = 0xA1;
    font_colors[2] = 0xA1;
    Set_Font_Colors(1, font_colors);
    Set_Font_Style_Shadow_Down(4, 0, 0, 0);
    Set_Text_Shadow_Color(0x94);
    Draw_String_Centered(280, 80, "Casting");
    Set_Font_Style_Shadow_Down(1, 0, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
    Set_Text_Shadow_Color(0x94);
    casting_cycle_down--;
    if (casting_cycle_down < 0) casting_cycle_down = cycle_length - 1;
    casting_cycle_up++;
    if (casting_cycle_up == cycle_length) casting_cycle_up = 0;
    Draw_Wrapped_Text(249, 114, 60, spell_target_prompt, ALIGN_LEFT);
    Set_Text_Shadow_Color(0);
}
