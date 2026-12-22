/*
 * FUN_4A5D0: sets minimap_picture to the result of FUN_07D1E(screen_space, 0x12f).
 * FUN_4A5E7: sets minimap_picture to the result of FUN_07D1E(screen_space, 0x12f).
 * FUN_4A5FE: at screen position (58, 30) calls Set_Minimap_Size, gets a map position from Get_Minimap_Origin
 *   for (map_view_x + 6) % 60, map_view_y + 5, and draws it with FUN_D37D3 on plane map_plane with minimap_picture.
 * FUN_4A662: draws gold, food, mana and active global effects, and sets their help regions.
 * FUN_4AB36: sets a help region and draws graphics when all_units_moved is 1.
 * Stop_Shortage_Flash: stops negative gold, food and mana flashing red.
 * Start_Shortage_Flash: lets negative gold, food and mana flash red again.
 * FUN_4AB9F: resets and draws four graphics, choosing the last by special_action.
 * Get_Group_Unit_Box: gives the box of the idx-th unit in the group window, three to a row.
 * FUN_4AC99: if any of the num_cur_group_units units in cur_group_units has f_0B 3, builds a path for unit's stack
 *   into path_x/path_y (FUN_CE51E, or Get_Wrapped_Line_Path toward f_1D, f_1E), drops the steps up to the
 *   unit's own position, and sets path_shown when steps remain; returns 0 when there is none.
 * FUN_4AEA5: transforms coordinate pairs and draws path_marker_picture at each accepted position.
 */
#include "MOM.H"
int shortage_flash; /* 0: negative gold, food and mana cycle red; -1 off (end of turn, hire screens) */
char g_C094[4];
void far FUN_4A5D0(void)
{
    minimap_picture = FUN_07D1E(screen_space, 0x12f);
}

void far FUN_4A5E7(void)
{
    minimap_picture = FUN_07D1E(screen_space, 0x12f);
}

void far FUN_4A5FE(void)
{
    int a;
    int b;
    int x;
    int y;

    x = 58;
    y = 30;
    Set_Minimap_Size(x, y);
    Get_Minimap_Origin(&a, &b, (map_view_x + 6) % 60, map_view_y + 5, x, y);
    FUN_D37D3(a, b, map_plane, minimap_picture, x, y, 0, 0, 0);
}

void far FUN_4A662(void)
{
    int gold, food, mana;
    char colors[4];
    int list[6];
    int selected, i;
    help_regions[15].help_entry = -1;
    help_regions[16].help_entry = -1;
    help_regions[24].help_entry = -1;
    if (num_cur_group_units >= 1) return;
    help_regions[7].help_entry = -1;
    help_regions[8].help_entry = -1;
    help_regions[9].help_entry = -1;
    help_regions[10].help_entry = -1;
    help_regions[15].help_entry = 0xe9;
    help_regions[16].help_entry = 0xea;
    help_regions[24].help_entry = 0xeb;
    FUN_13913(0xf0, 0x4c, income_panel_picture);
    Wizard_Net_Income(human_player, &gold, &food, &mana);
    colors[0] = 0xc6;
    colors[1] = 0xc6;
    colors[2] = 0xc6;
    Set_Font_Colors(0, colors);
    Set_Text_Shadow_Color(0);
    if (gold < 0) {
        if (shortage_flash > -1) Set_Font_Style_Outline(0,15,0,0); else Set_Font_Style_Outline(0,2,0,0);
        Set_Text_Background_Color(0);
    } else { Set_Font_Style_Outline(0,4,0,0); Set_Text_Background_Color(0xb8); }
    Draw_Number_Right(0x111,0x65,gold); Draw_String(0x116,0x65,"Gold");
    if (food < 0) {
        if (shortage_flash > -1) Set_Font_Style_Outline(0,15,0,0); else Set_Font_Style_Outline(0,2,0,0);
        Set_Text_Background_Color(0);
    } else { Set_Font_Style_Outline(0,4,0,0); Set_Text_Background_Color(0xb8); }
    Draw_Number_Right(0x111,0x85,food); Draw_String(0x116,0x85,"Food");
    if (mana < 0) {
        if (shortage_flash > -1) Set_Font_Style_Outline(0,15,0,0); else Set_Font_Style_Outline(0,2,0,0);
        Set_Text_Background_Color(0);
    } else { Set_Font_Style_Outline(0,4,0,0); Set_Text_Background_Color(0xb8); }
    Draw_Number_Right(0x111,0xa5,mana); Draw_String(0x116,0xa5,"Mana");
    Set_Font_Space_Width(1);
    selected = 0;
    for (i = 0; i < 6; i++) list[i] = -1;
    help_regions[18].help_entry = -1; help_regions[19].help_entry = -1;
    help_regions[20].help_entry = -1; help_regions[21].help_entry = -1;
    help_regions[22].help_entry = -1; help_regions[23].help_entry = -1;
    selected = -1;
    if (random_events->blue_conjunction_status == 2) { colors[0]=0; colors[1]=0xac; Set_Font_Colors(0,colors); Set_Text_Shadow_Color(0); Set_Font_Style_Outline(0,15,0,0); Draw_String_Centered(0x118,0x9d,"Conjunction"); selected=0; }
    if (random_events->red_conjunction_status == 2) { colors[0]=0; colors[1]=0xc9; Set_Font_Colors(0,colors); Set_Text_Shadow_Color(0); Set_Font_Style_Outline(0,15,0,0); Draw_String_Centered(0x118,0x9e,"Conjunction"); selected=1; }
    if (random_events->green_conjunction_status == 2) { colors[0]=0; colors[1]=0xd9; Set_Font_Colors(0,colors); Set_Text_Shadow_Color(0); Set_Font_Style_Outline(0,15,0,0); Draw_String_Centered(0x118,0x9e,"Conjunction"); selected=2; }
    if (random_events->bad_moon_status == 2) { colors[0]=0; colors[1]=9; Set_Font_Colors(0,colors); Set_Text_Shadow_Color(0); Set_Font_Style_Outline(0,15,0,0); Draw_String_Centered(0x118,0x9e,"Bad Moon"); selected=3; }
    if (random_events->good_moon_status == 2) { colors[0]=0; colors[1]=15; Set_Font_Colors(0,colors); Set_Text_Shadow_Color(0); Set_Font_Style_Outline(0,15,0,0); Draw_String_Centered(0x118,0x9e,"Good Moon"); selected=4; }
    if (random_events->mana_short_status == 2) { colors[0]=0; colors[1]=0x7b; Set_Font_Colors(0,colors); Set_Text_Shadow_Color(0); Set_Font_Style_Outline(0,15,0,0); Draw_String_Centered(0x118,0x9e,"Mana Short"); selected=5; }
    if (selected > -1) {
        help_regions[selected+18].help_entry = selected + 0x302;
        help_regions[selected+18].x1 = 0x104;
        help_regions[selected+18].y1 = 0x9d;
        help_regions[selected+18].x2 = 0x12c;
        help_regions[selected+18].y2 = 0xa3;
    }
    if (shortage_flash > -1) Cycle_Palette_Color(0xc6,0x28,0,0,0x3f,0,0,3);
}

void far FUN_4AB36(void)
{
    help_regions[11].help_entry = -1;
    if (all_units_moved == 1) {
        help_regions[11].help_entry = 0xe5;
        FUN_13913(0xf0, 0xad, next_turn_panel_picture);
        Hide_Active_Group();
        if (cur_screen == -1)
            FUN_13913(0xf6, 0xb2, next_turn_pressed_picture);
        else
            Step_Unit_Glow();
    }
}

/* Stops negative gold, food and mana flashing red in the main screen's panel (end of turn, hire screens, spell book). */
void far Stop_Shortage_Flash(void)
{
    shortage_flash = -1;
}

/* Lets negative gold, food and mana flash red in the main screen's panel again. */
void far Start_Shortage_Flash(void)
{
    shortage_flash = 0;
}

void far FUN_4AB9F(void)
{
    FUN_13D2C(group_done_disabled_picture, 0);
    FUN_13913(0xf6, 0xb0, group_done_disabled_picture);
    FUN_13D2C(group_patrol_disabled_picture, 0);
    FUN_13913(0x118, 0xb0, group_patrol_disabled_picture);
    FUN_13D2C(group_wait_disabled_picture, 0);
    FUN_13913(0xf6, 0xba, group_wait_disabled_picture);
    if (special_action != -1) {
        FUN_13D2C(special_action_disabled_picture, 0);
        FUN_13913(0x118, 0xba, special_action_disabled_picture);
    } else {
        FUN_13D2C(no_special_action_picture, 0);
        FUN_13913(0x118, 0xba, no_special_action_picture);
    }
}

/* Gives the box of the idx-th unit in the main screen's group window, three to a row. */
void far Get_Group_Unit_Box(register int idx, register int *x1, register int *y1, int *x2, int *y2)
{
    *x1 = group_grid_left + (idx % 3) * 23;
    *y1 = group_grid_top + (idx / 3) * 29;
    *x2 = *x1 + 22;
    *y2 = *y1 + 28;
}

int far FUN_4AC99(int unit)
{
    int count;
    int x, y, f09, f0A;
    int result, n, f03, f1D, f1E, found;
    int path[6];
    int units[9];
    int buf[9];
    register int i;

    x = unit_list[unit].x;
    y = unit_list[unit].y;
    f09 = unit_list[unit].dest_x;
    f0A = unit_list[unit].dest_y;
    f03 = unit_list[unit].owner;
    n = num_cur_group_units;
    count = 0;
    for (i = 0; i < n; i++) {
        units[i] = cur_group_units[i].unit;
        if (unit_list[units[i]].order == 3)
            count++;
    }
    if (count < 1)
        return 0;
    Get_Group_Move_Types(path, units, n);
    result = FUN_72A63(n, units, buf);
    if (unit_list[unit].road_turns_left == -1) {
        num_path_steps = FUN_CE51E(path[0], path[1], path[2], path[3], path[4], path[5],
            x, y, f09, f0A, map_plane, path_x, path_y, path_move_costs, 1, 0x1e, result, n, f03);
    } else {
        f1D = unit_list[unit].road_from_x;
        f1E = unit_list[unit].road_from_y;
        num_path_steps = Get_Wrapped_Line_Path(f1D, f1E, f09, f0A, path_x, path_y, 0x3c);
        found = -1;
        for (i = 0; i < num_path_steps; i++) {
            if (path_x[i] == x && path_y[i] == y) {
                found = i;
                break;
            }
        }
        if (found != -1) {
            num_path_steps = num_path_steps - found - 1;
            for (i = 0; i < num_path_steps; i++) {
                path_x[i] = path_x[found + i + 1];
                path_y[i] = path_y[found + i + 1];
            }
        }
    }
    if (num_path_steps > 0)
        path_shown = 1;
}

void far FUN_4AEA5(int count, signed char *xs, signed char *ys)
{
    int x, y;
    register int i;
    for (i = 0; i < count; i++) {
        x = xs[i];
        y = ys[i];
        if (Square_To_Map_View_Position(map_view_x, map_view_y, &x, &y) == 1)
            FUN_13913(x + 8, y + 6, path_marker_picture);
    }
}

