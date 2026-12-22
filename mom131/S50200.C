/* FUN_50200 runs the map view's spell target picker for one selection kind (unit, group, space, city or node), returning the chosen target and its screen position.
   FUN_50AB2 resets interface handles and creates controls for the current view.
   FUN_50B84 draws the current view and its interface.
   FUN_50C2C converts map coordinates within a 12 by 10 view to screen coordinates.
   FUN_50CC9 allocates a heap block and two buffers.
   FUN_50CFA builds a spell target selection prompt.
   FUN_50DB3 copies two coordinates and moves boundary values inward.
   FUN_50DE8 resets three values to -1.
   FUN_50DFF sets one value and resets the other two to -1.
   FUN_50E16 sets one value and resets the other two to -1.
   FUN_50E2D sets one value and resets the other two to -1.
   FUN_50E44 sets one value and resets the other two to -1.
   FUN_50E5B converts view offsets to map coordinates and checks the map cell.
   FUN_50F0A builds the 12 by 10 map view's click regions, marking which cells are valid targets for the current selection kind.
   FUN_512D5 draws the casting prompt and advances its animation counters.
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
int far FUN_50200(int kind, int *p2, int *p3, int *p4, int *p5, int *p6, char *spell)
{
    int done;
    int input;
    int v6;
    int sx;
    int sy;
    int redraw;
    int result;
    int a, b, c;
    int count;
    int list[9];
    register int id, ok;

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
    FUN_0C62F(0);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_50B84, 1);
    FUN_50CC9();
    FUN_50CFA(spell_target_kind, spell);
    FUN_4E310();
    FUN_4DCE7(map_view_x, map_view_y, map_plane);
    FUN_50F0A();
    FUN_D24E0();
    FUN_4A5FE();
    Clear_Help_Regions();
    FUN_7B57E();
    FUN_1FC82(4);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        FUN_50AB2();
        a = -1000;
        b = -1000;
        c = -1000;
        input = FUN_1FC38();
        v6 = FUN_1BDB9();
        if (input == spell_target_cancel_control) {
            FUN_071FF();
            result = 0;
            done = -1;
        }
        if (input == plane_control) {
            FUN_071FF();
            FUN_45BD4(human_player, &map_view_x, &map_view_y, &map_plane);
            FUN_D24E0();
            FUN_4A5FE();
            Disable_Redraw_Routine();
            Set_Redraw_Routine(FUN_50B84, 1);
            FUN_50F0A();
        }
        if (input == map_grid_control) {
            ok = 0;
            if (spell_target_kind == 7) {
                id = Find_Node_At((map_view_x + map_grid_col) % 60, (map_view_y + map_grid_row) % 40, map_plane);
                if (id != -1)
                    id += 1100;
            } else {
                id = map_view_squares[map_grid_row][map_grid_col];
            }
            if (id != -1) {
                FUN_071FF();
                id = abs(id);
                if (spell_target_kind == 4) {
                    done = FUN_50E5B(map_grid_col, map_grid_row);
                } else {
                    if (id < 1000) {
                        if (unit_list[id].owner == human_player) {
                            if (spell_target_kind == 0 || spell_target_kind == 1 || spell_target_kind == 4)
                                ok = 1;
                        } else {
                            if (spell_target_kind == 3 || spell_target_kind == 2 || spell_target_kind == 4)
                                ok = 1;
                        }
                    } else if (id < 1100) {
                        id = id - 1000;
                        switch (spell_target_kind) {
                        case 5:
                            if (city_list[id].owner == human_player)
                                ok = 1;
                            break;
                        case 6:
                            if (city_list[id].owner != human_player)
                                ok = 1;
                            break;
                        case 0:
                        case 1:
                            if (city_list[id].owner == human_player) {
                                List_City_Garrison(id, &count, list);
                                if (count > 0) {
                                    id = list[0];
                                    ok = 1;
                                }
                            }
                            break;
                        case 2:
                        case 3:
                            if (city_list[id].owner != human_player) {
                                List_City_Garrison(id, &count, list);
                                if (count > 0) {
                                    id = list[0];
                                    ok = 1;
                                }
                            }
                            break;
                        }
                    } else if (spell_target_kind == 7) {
                        id = id - 1100;
                        ok = 1;
                    }
                    if (ok == 1) {
                        spell_target_col = map_grid_col;
                        spell_target_row = map_grid_row;
                        if (spell_target_col == 0) spell_target_col++;
                        if (spell_target_col == 11) spell_target_col--;
                        if (spell_target_row == 0) spell_target_row++;
                        if (spell_target_row == 9) spell_target_row--;
                        switch (spell_target_kind) {
                        case 4:
                            FUN_50E5B(map_grid_col, map_grid_row);
                            done = 1;
                            break;
                        case 5:
                            FUN_50E16(id);
                            done = 1;
                            break;
                        case 6:
                            FUN_50E16(id);
                            done = 1;
                            break;
                        case 0:
                            sx = map_grid_col * 20;
                            sy = map_grid_row * 18 + 20;
                            spell_target = FUN_5EC80(id, 1, sx, sy);
                            if (spell_target != -1) {
                                done = 1;
                            } else {
                                Clear_Help_Regions();
                                FUN_50DE8();
                                FUN_50CC9();
                                FUN_50CFA(spell_target_kind, spell);
                                Set_Redraw_Routine(FUN_50B84, 1);
                                FUN_50F0A();
                                Clear_Help_Regions();
                                FUN_7B57E();
                                FUN_D24E0();
                                FUN_4A5FE();
                                redraw = 1;
                            }
                            break;
                        case 1:
                            FUN_50DFF(id);
                            done = 1;
                            break;
                        case 2:
                            sx = map_grid_col * 20;
                            sy = map_grid_row * 18 + 20;
                            spell_target = FUN_5EC80(id, 1, sx, sy);
                            if (spell_target != -1) {
                                done = 1;
                            } else {
                                Clear_Help_Regions();
                                FUN_50DE8();
                                FUN_50CC9();
                                FUN_50CFA(spell_target_kind, spell);
                                Set_Redraw_Routine(FUN_50B84, 1);
                                FUN_50F0A();
                                FUN_D24E0();
                                FUN_4A5FE();
                                Clear_Help_Regions();
                                FUN_7B57E();
                                redraw = 1;
                            }
                            break;
                        case 3:
                            FUN_50E2D(id);
                            done = 1;
                            break;
                        case 7:
                            FUN_50E44(id);
                            done = 1;
                            break;
                        }
                    }
                }
            } else if (spell_target_kind == 4) {
                done = FUN_50E5B(map_grid_col, map_grid_row);
            }
        }
        if (abs(input) == minimap_control) {
            FUN_071FF();
            Get_Minimap_Origin(&sx, &sy, (map_view_x + 6) % 60, map_view_y + 5, 58, 30);
            map_view_target_x = minimap_grid_col + sx;
            map_view_target_y = minimap_grid_row + sy;
            Clamp_Map_View_Target();
            FUN_4E4C0(&map_view_x, &map_view_y, map_view_target_x, map_view_target_y, map_plane);
            FUN_4A5FE();
            FUN_50F0A();
            FUN_D24E0();
            redraw = 1;
        }
        if (input == -map_grid_control) {
            id = map_view_squares[map_grid_row][map_grid_col];
            if (id != -1) {
                FUN_071FF();
                id = abs(id);
                if (id < 1000) {
                    if (unit_list[id].owner == human_player) {
                        if (spell_target_kind == 0 || spell_target_kind == 1) {
                            sx = map_grid_col * 20;
                            sy = map_grid_row * 18 + 20;
                            Clear_Help_Regions();
                            FUN_5EC80(id, 0, sx, sy);
                            Set_Redraw_Routine(FUN_50B84, 1);
                            FUN_50CC9();
                            FUN_50CFA(spell_target_kind, spell);
                            FUN_50F0A();
                            FUN_D24E0();
                            FUN_4A5FE();
                            Clear_Help_Regions();
                            FUN_7B57E();
                            redraw = 1;
                        }
                    } else {
                        if (spell_target_kind == 2 || spell_target_kind == 3) {
                            sx = map_grid_col * 20;
                            sy = map_grid_row * 18 + 20;
                            Clear_Help_Regions();
                            FUN_5EC80(id, 0, sx, sy);
                            Set_Redraw_Routine(FUN_50B84, 1);
                            FUN_50CC9();
                            FUN_50CFA(spell_target_kind, spell);
                            FUN_50F0A();
                            FUN_D24E0();
                            FUN_4A5FE();
                            Clear_Help_Regions();
                            FUN_7B57E();
                            redraw = 1;
                        }
                    }
                } else if (id < 1100) {
                    ok = 0;
                    id = id - 1000;
                    switch (spell_target_kind) {
                    case 5:
                        if (city_list[id].owner == human_player)
                            ok = 1;
                        break;
                    case 6:
                        if (city_list[id].owner != human_player)
                            ok = 1;
                        break;
                    case 0:
                    case 1:
                        if (city_list[id].owner == human_player)
                            ok = 1;
                        break;
                    case 2:
                    case 3:
                        if (city_list[id].owner != human_player)
                            ok = 1;
                        break;
                    }
                    if (ok == 1) {
                        cur_city = id;
                        Clear_Help_Regions();
                        FUN_3D460();
                        Set_Redraw_Routine(FUN_50B84, 1);
                        FUN_50CC9();
                        FUN_50CFA(spell_target_kind, spell);
                        FUN_50F0A();
                        FUN_D24E0();
                        FUN_4A5FE();
                        Clear_Help_Regions();
                        FUN_7B57E();
                        redraw = 1;
                    }
                }
            } else {
                map_view_target_x += map_grid_col - 6;
                map_view_target_y += map_grid_row - 5;
                Clamp_Map_View_Target();
            }
        }
        if (done == 0 && redraw == 0) {
            FUN_50B84();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    Clear_Controls();
    Reset_Window();
    FUN_D24E0();
    *p2 = spell_target;
    *p3 = spell_target_y;
    *p4 = spell_target_plane;
    *p5 = spell_target_col * 20;
    *p6 = spell_target_row * 18 + 20;
    return result;
}

void far FUN_50AB2(void)
{
    map_grid_control = -1000;
    minimap_control = -1000;
    g_C04C = -1000;
    g_C04A = -1000;
    g_C048 = -1000;
    g_C046 = -1000;
    FUN_446DA();
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        map_grid_control = Add_Grid_Control(0, 20, 20, 18, 12, 10, &map_grid_col, &map_grid_row, -1);
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        minimap_control = Add_Grid_Control(251, 21, 1, 1, 58, 30, &minimap_grid_col, &minimap_grid_row, -1);
    spell_target_cancel_control = FUN_1DB79(263, 181, "", panel_cancel_button_picture, "C", -1);
}

void far FUN_50B84(void)
{
    Reset_Window();
    Set_Draw_To_Back_Page();
    FUN_D24E0();
    FUN_4D7A0(0, 20, 12, 10, &map_view_x, &map_view_y, map_plane, map_view_target_x, map_view_target_y, human_player);
    FUN_13913(0, 0, main_screen_background_picture);
    FUN_4DB9D(251, 21, 58, 30);
    FUN_4AB9F();
    FUN_447D4();
    FUN_493B0();
    FUN_512D5();
    FUN_50F0A();
    FUN_13D2C(panel_cancel_button_picture, 0);
    FUN_13913(263, 181, panel_cancel_button_picture);
}

int far FUN_50C2C(int p1, int p2, int * p3, int * p4)
{
    int y, found;
    int x;

    found = 0;
    y = *p4;
    if (y >= p2 && y < p2 + 10) {
        y = y - p2;
        x = *p3;
        if (x >= p1 && x < p1 + 12) {
            x -= p1;
            found = 1;
        } else {
            x += 60;
            if (x >= p1 && x < p1 + 12) {
                x -= p1;
                found = 1;
            }
        }
    }
    if (found == 1) {
        *p3 = x * 20;
        *p4 = y * 18 + 20;
    } else {
        *p3 = 0;
        *p4 = 0;
    }
    return found;
}

void far FUN_50CC9(void)
{
    minimap_picture = FUN_07D1E(screen_space, 0x12f);
    spell_target_mouse_regions = FUN_07AD2(0x618);
    spell_target_prompt = FUN_07B09(100);
}

void far FUN_50CFA(int kind, char *spell)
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
    strcat(spell_target_prompt, FUN_62B9B((int)spell));
    strcat(spell_target_prompt, " \002");
    strcat(spell_target_prompt, spell);
    strcat(spell_target_prompt, "\001 spell.");
}

void far FUN_50DB3(int *x, int *y, int a, int b)
{
    *x = a;
    *y = b;
    if (*x == 0) ++*x;
    if (*x == 11) --*x;
    if (*y == 0) ++*y;
    if (*y == 9) --*y;
}

void far FUN_50DE8(void)
{
    spell_target = -1;
    spell_target_y = -1;
    spell_target_plane = -1;
}

void far FUN_50DFF(int value)
{
    spell_target = value;
    spell_target_y = -1;
    spell_target_plane = -1;
}

void far FUN_50E16(int value)
{
    spell_target = value;
    spell_target_y = -1;
    spell_target_plane = -1;
}

void far FUN_50E2D(int value)
{
    spell_target = value;
    spell_target_y = -1;
    spell_target_plane = -1;
}

void far FUN_50E44(int value)
{
    spell_target = value;
    spell_target_y = -1;
    spell_target_plane = -1;
}

int far FUN_50E5B(int x, int y)
{
    int result = 0;
    spell_target_col = x;
    spell_target_row = y;
    if (spell_target_col == 0) spell_target_col++;
    if (spell_target_col == 11) spell_target_col--;
    if (spell_target_row == 0) spell_target_row++;
    if (spell_target_row == 9) spell_target_row--;
    spell_target = map_view_x + x;
    if (spell_target >= 60) spell_target = spell_target - 60;
    spell_target_y = map_view_y + y;
    spell_target_plane = map_plane;
    if (square_explored[spell_target_plane][spell_target_y][spell_target] == 0 && spell_target_spell != 10) {
        spell_target = -1;
        spell_target_y = -1;
        spell_target_plane = -1;
    } else result = 1;
    return result;
}

void far FUN_50F0A(void)
{
    int col, row, mx, my, x, y, x2, y2;
    int count;
    int list[9];
    register int i, id;

    if (spell_target_kind == 7)
        Add_Nodes_To_Map_View_Squares(map_view_x, map_view_y, map_plane);
    spell_target_mouse_regions[0].cursor = 1;
    spell_target_mouse_regions[0].hotspot = 0;
    spell_target_mouse_regions[0].x1 = 0;
    spell_target_mouse_regions[0].y1 = 0;
    spell_target_mouse_regions[0].x2 = 319;
    spell_target_mouse_regions[0].y2 = 199;
    spell_target_cursor = spell_target_cursor_frame + 9;
    i = 1;
    for (row = 0; row < 10; row++) {
        for (col = 0; col < 12; col++) {
            x = col * 20;
            y = row * 18 + 20;
            x2 = x + 19;
            y2 = y + 17;
            spell_target_mouse_regions[i].hotspot = 0;
            spell_target_mouse_regions[i].x1 = x;
            spell_target_mouse_regions[i].y1 = y;
            spell_target_mouse_regions[i].x2 = x2;
            spell_target_mouse_regions[i].y2 = y2;
            if (spell_target_kind == 4) {
                spell_target_mouse_regions[i].cursor = spell_target_cursor;
                mx = map_view_x + col;
                if (mx >= 60) mx = mx - 60;
                my = map_view_y + row;
                if (square_explored[map_plane][my][mx] == 0 && spell_target_spell != 10)
                    spell_target_mouse_regions[i].cursor = 3;
            } else {
                spell_target_mouse_regions[i].cursor = 3;
                id = map_view_squares[row][col];
                if (id != -1) {
                    id = abs(id);
                    if (id < 1000) {
                        switch (spell_target_kind) {
                        case 0:
                        case 1:
                            if (unit_list[id].owner == human_player)
                                spell_target_mouse_regions[i].cursor = spell_target_cursor;
                            else
                                spell_target_mouse_regions[i].cursor = 3;
                            break;
                        case 2:
                        case 3:
                            if (unit_list[id].owner != human_player)
                                spell_target_mouse_regions[i].cursor = spell_target_cursor;
                            else
                                spell_target_mouse_regions[i].cursor = 3;
                            break;
                        }
                    } else if (id < 1100) {
                        id = id - 1000;
                        switch (spell_target_kind) {
                        case 5:
                            if (city_list[id].owner == human_player)
                                spell_target_mouse_regions[i].cursor = spell_target_cursor;
                            break;
                        case 6:
                            if (city_list[id].owner != human_player)
                                spell_target_mouse_regions[i].cursor = spell_target_cursor;
                            break;
                        case 0:
                        case 1:
                            if (city_list[id].owner == human_player) {
                                List_City_Garrison(id, &count, list);
                                if (count > 0)
                                    spell_target_mouse_regions[i].cursor = spell_target_cursor;
                            }
                            break;
                        case 2:
                        case 3:
                            if (city_list[id].owner != human_player) {
                                List_City_Garrison(id, &count, list);
                                if (count > 0)
                                    spell_target_mouse_regions[i].cursor = spell_target_cursor;
                            }
                        }
                    } else if (spell_target_kind == 7) {
                        spell_target_mouse_regions[i].cursor = spell_target_cursor;
                    }
                }
            }
            i++;
        }
    }
    Set_Mouse_Regions(i, spell_target_mouse_regions);
    if (spell_target_kind == 7)
        FUN_4DCE7(map_view_x, map_view_y, map_plane);
    spell_target_cursor_frame = (spell_target_cursor_frame + 1) % 5;
}

void far FUN_512D5(void)
{
    char colors[8];
    int base, i;
    char font[4];
    register int count;

    FUN_13913(242, 173, bottom_panel_backdrop_picture);
    base = 124;
    count = 4;
    for (i = 0; i < count; i++)
        colors[i] = base + i;
    FUN_13913(240, 76, casting_panel_picture);
    FUN_13913(240, 173, cancel_panel_picture);
    font[0] = 8;
    font[1] = 0xa1;
    font[2] = 0xa1;
    FUN_0C6BD(1, font);
    FUN_0C54E(4, 0, 0, 0);
    FUN_0C62F(0x94);
    FUN_0CA11(280, 80, "Casting");
    FUN_0C54E(1, 0, 15, 15);
    FUN_0C62F(0x94);
    casting_cycle_down--;
    if (casting_cycle_down < 0) casting_cycle_down = count - 1;
    casting_cycle_up++;
    if (casting_cycle_up == count) casting_cycle_up = 0;
    FUN_0E3D1(249, 114, 60, spell_target_prompt, 0);
    FUN_0C62F(0);
}

