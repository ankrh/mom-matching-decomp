/*
 * FUN_4D7A0 steps the map view position (*px, *py) one square toward (tx, ty), wrapping x by 60 and adjusting map_view_pixel_x/map_view_pixel_y, refreshes the unit grid when it moved, then redraws the map view.
 * FUN_4D970 clamps map_view_target_y, wraps map_view_target_x, and conditionally sets map_view_x.
 * FUN_4D9C7 copies its argument to a local variable, leaving the value in AX.
 * FUN_4D9D7 sets group_blink_frame to -1.
 * FUN_4D9E2 sets group_blink_frame to -2.
 * FUN_4D9ED clears group_blink_frame when all_units_moved is zero and num_cur_group_units is positive, then calls FUN_D24E0.
 * FUN_4DA0B: unless group_blink_frame is -2 or the current unit (unit_list[cur_group_units[0].f_00]) is gone or elsewhere, maps its position with FUN_50C2C, steps the group_blink_frame counter mod 8, and once it passes 3 (or is -1 over an empty map_view_squares cell) draws the first cur_group_units entry with f_02 == 1 by FUN_498CB if visible, then the map view via FUN_D37D3.
 * FUN_4DB8C stores its arguments in minimap_width and minimap_height.
 * FUN_4DB9D draws an image and four corner marks centered within the given dimensions.
 * FUN_4DCE7 fills the 12x10 map_view_squares view grid at (p1, p2) on a plane: -1, then the highest-f_12 visible unit_list unit per cell (wrapping x by 60), then city_list entries with a square_explored flag as index + 1000.
 * FUN_4E10C adds visible magic_nodes entries on the given plane to the map_view_squares view grid as index + 1100, wrapping x by 60.
 * FUN_4E247 computes a bounded map region and passes it to FUN_D2525.
 * FUN_4E310 sets each unit_list entry's f_12 from its type and ownership status.
 * FUN_4E3F2 clears f_12 of each unit_list entry indexed by the cur_group_units list.
 * FUN_4E426 finds a matching pair in tower_sites unless Planar_Seal_In_Effect returns 1.
 */
#include "MOM.H"
int minimap_height; /* in map squares */
int minimap_width; /* in map squares */
int minimap_y; /* map square of the minimap's top row */
int minimap_x; /* map square of the minimap's left column */
char g_C124[2];
void far FUN_4D7A0(int p1, int p2, int p3, int p4, int *px, int *py, int plane, int tx, int ty, int player)
{
    int dir;
    int wrap;
    int moved;
    register int x, y;

    x = *px;
    y = *py;
    moved = 0;
    if (tx != x) {
        moved = 1;
        wrap = 0;
        if (tx < x)
            dir = 0;
        if (tx > x)
            dir = 1;
        if (tx > 50 && x < 20) {
            dir = 0;
            wrap = 1;
        }
        if (x > 50 && tx < 20) {
            dir = 1;
            wrap = 1;
        }
        if (dir == 0) {
            map_view_pixel_x -= 20;
            x--;
            if (x < 0) {
                x = 59;
                map_view_pixel_x = x * 20;
            }
            if (wrap == 0 && x < tx) {
                x = tx;
                map_view_pixel_x = x * 20;
            }
        } else {
            map_view_pixel_x += 20;
            x++;
            if (x == 60) {
                x = 0;
                map_view_pixel_x = 0;
            }
            if (wrap == 0 && x > tx) {
                x = tx;
                map_view_pixel_x = x * 20;
            }
        }
    }
    if (ty != y) {
        moved = 1;
        if (ty < y) {
            map_view_pixel_y -= 18;
            y--;
            if (y < ty)
                y = ty;
        } else {
            map_view_pixel_y += 18;
            y++;
            if (y > ty)
                y = ty;
        }
    }
    if (moved == 1) {
        FUN_4E310();
        FUN_4E3F2();
        FUN_4DCE7(x, y, plane);
        if (player == human_player) {
            map_view_x = x;
            map_view_y = y;
        }
    }
    FUN_4E61C(&minimap_x, &minimap_y, (x + 6) % 60, y + 5, minimap_width, minimap_height);
    FUN_D37D3(minimap_x, minimap_y, plane, minimap_picture, minimap_width, minimap_height, 0, 0, 0);
    FUN_D2525(p1, p2, p3, p4, x, y, plane);
    if (moved == 0)
        FUN_4DA0B(x, y, plane);
    FUN_4E66F(p1, p2, p3, p4, x, y, plane);
    Reset_Window();
    *px = x;
    *py = y;
}

void far FUN_4D970(void)
{
    if (map_view_target_y + 10 >= 40)
        map_view_target_y = 30;
    if (map_view_target_x >= 60)
        map_view_target_x = map_view_target_x - 60;
    if (map_view_target_x < 0)
        map_view_target_x = map_view_target_x + 60;
    if (map_view_target_y < 0)
        map_view_target_y = 0;
    if (map_view_x == 0 && map_view_target_x > 49)
        map_view_x = 60;
}

int far FUN_4D9C7(int p1)
{
    int value;
    value = p1;
}

void far FUN_4D9D7(void)
{
    group_blink_frame = -1;
}

void far FUN_4D9E2(void)
{
    group_blink_frame = -2;
}

void far FUN_4D9ED(void)
{
    if (all_units_moved == 0 && num_cur_group_units > 0)
        group_blink_frame = 0;
    FUN_D24E0();
}

void far FUN_4DA0B(int p1, int p2, int plane)
{
    int x, y;
    int k;
    int r;
    int u;
    int i;

    if (group_blink_frame == -2)
        return;
    if (unit_list[cur_group_units[0].unit].owner == -1)
        return;
    u = cur_group_units[0].unit;
    if (unit_list[u].plane != plane && unit_list[u].in_tower != 1)
        return;
    x = unit_list[u].x;
    y = unit_list[u].y;
    r = FUN_50C2C(p1, p2, &x, &y);
    if (group_blink_frame != -1)
        group_blink_frame = (group_blink_frame + 1) % 8;
    if (group_blink_frame != -1 && group_blink_frame <= 3)
        return;
    if ((group_blink_frame != -1 || map_view_squares[y - p2][x] != -1) && group_blink_frame == -1)
        return;
    if (r == 1) {
        k = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1) {
                k = i;
                break;
            }
        }
        u = cur_group_units[k].unit;
        FUN_498CB(x, y, u, 2);
    }
    u = cur_group_units[0].unit;
    FUN_D37D3(minimap_x, minimap_y, plane, minimap_picture, minimap_width, minimap_height,
              unit_list[u].x, unit_list[u].y, 1);
}

void far FUN_4DB8C(int p1, int p2)
{
    minimap_width = p1;
    minimap_height = p2;
}

void far FUN_4DB9D(int p1, int p2, int p3, int p4)
{
    int color;
    int x, y;
    color = 13;
    Reset_Window();
    FUN_152D2(p1, p2, minimap_picture);
    x = p3 / 2;
    y = p4 / 2;
    x -= 6;
    y -= 5;
    x = p1 + x;
    y = p2 + y;
    VGA_Draw_Line(x - 1, y - 1, x + 1, y - 1, color);
    VGA_Draw_Line(x - 1, y - 1, x - 1, y + 1, color);
    VGA_Draw_Line(x + 10, y - 1, x + 12, y - 1, color);
    VGA_Draw_Line(x + 12, y - 1, x + 12, y + 1, color);
    VGA_Draw_Line(x - 1, y + 10, x - 1, y + 8, color);
    VGA_Draw_Line(x - 1, y + 10, x + 1, y + 10, color);
    VGA_Draw_Line(x + 12, y + 10, x + 12, y + 8, color);
    VGA_Draw_Line(x + 12, y + 10, x + 10, y + 10, color);
}

void far FUN_4DCE7(int p1, int p2, int plane)
{
    int j;
    int x, y;
    int found;
    int other;
    register int i;

    for (j = 0; j < 10; j++)
        for (i = 0; i < 12; i++)
            map_view_squares[j][i] = -1;

    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == -1)
            continue;
        if (FUN_6D9A2(unit_list[i].x, unit_list[i].y, plane) != 1)
            continue;
        if (unit_list[i].plane != plane && unit_list[i].in_tower != 1)
            continue;
        y = unit_list[i].y;
        if (y < p2)
            continue;
        if (p2 + 10 <= y)
            continue;
        x = unit_list[i].x;
        if (x >= p1 && p1 + 12 > x) {
            other = map_view_squares[y - p2][x - p1];
            if (other != -1) {
                if (unit_list[i].draw_priority > unit_list[other].draw_priority)
                    map_view_squares[y - p2][x - p1] = i;
            } else if (unit_list[i].draw_priority > 0) {
                map_view_squares[y - p2][x - p1] = i;
            } else if (unit_list[i].draw_priority == 0 && group_blink_frame == -1) {
                map_view_squares[y - p2][x - p1] = i;
            }
        } else {
            x += 60;
            if (x < p1)
                continue;
            if (p1 + 12 <= x)
                continue;
            other = map_view_squares[y - p2][x - p1];
            if (other != -1) {
                if (unit_list[i].draw_priority > unit_list[other].draw_priority)
                    map_view_squares[y - p2][x - p1] = i;
            } else if (unit_list[i].draw_priority > 0) {
                map_view_squares[y - p2][x - p1] = i;
            } else if (unit_list[i].draw_priority == 0 && group_blink_frame == -1) {
                map_view_squares[y - p2][x - p1] = i;
            }
        }
    }

    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane != plane && city_list[i].plane != 2)
            continue;
        if (square_explored[city_list[i].plane][city_list[i].y][city_list[i].x] == 0)
            continue;
        y = city_list[i].y;
        if (y < p2)
            continue;
        if (p2 + 10 <= y)
            continue;
        found = 0;
        y = city_list[i].y - p2;
        x = city_list[i].x;
        if (x >= p1 && p1 + 12 > x) {
            x -= p1;
            found = 1;
        } else {
            x += 60;
            if (x >= p1 && p1 + 12 > x) {
                x -= p1;
                found = 1;
            }
        }
        if (found == 1)
            map_view_squares[y][x] = i + 1000;
    }
}

void far FUN_4E10C(int p1, int p2, int p3)
{
    int y, found;
    register int i, x;
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].plane != p3)
            continue;
        if (square_explored[magic_nodes[i].plane][magic_nodes[i].y][magic_nodes[i].x] == 0)
            continue;
        y = magic_nodes[i].y;
        if (y < p2) continue;
        if (p2 + 10 <= y) continue;
        found = 0;
        y = magic_nodes[i].y - p2;
        x = magic_nodes[i].x;
        if (x >= p1 && p1 + 12 > x) {
            x -= p1;
            found = 1;
        } else {
            x += 60;
            if (x >= p1 && p1 + 12 > x) {
                x -= p1;
                found = 1;
            }
        }
        if (found == 1)
            map_view_squares[y][x] = i + 1100;
    }
}

void far FUN_4E247(int p1, int p2, int p3, int p4, int p5)
{
    int x, y, mapx, width;
    register int height, mapy;
    width = 3;
    height = 3;
    x = p1 - 20;
    y = p2 - 18;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    mapx = (p4 + x / 20) % 60;
    mapy = p5 + (y - 20) / 18;
    if (mapy + height >= 39) height--;
    if (mapy - p5 + height > 10) height--;
    if (mapy + height >= 39) mapy = 40 - (height + 1);
    FUN_D24F1();
    FUN_D24E0();
    if (mapy - map_view_y < 0) {
        mapy++;
        y += 18;
    }
    FUN_D2525(x, y, width, height, mapx, mapy, p3);
    FUN_D250E();
}

void far FUN_4E310(void)
{
    register int i;
    int value;
    for (i = 0; i < unit_count; i++) {
        value = unit_types[unit_list[i].unit_type].melee + unit_types[unit_list[i].unit_type].range;
        if (value == 0) value = 1;
        if (unit_types[unit_list[i].unit_type].transport_capacity > 0) value += 50;
        if (unit_list[i].owner == -1) value = -1;
        if (unit_list[i].owner != human_player && FUN_51E69(i) == 1) value = -1;
        unit_list[i].draw_priority = value;
    }
}

void far FUN_4E3F2(void)
{
    register int i;
    int u;
    for (i = 0; i < num_cur_group_units; i++) {
        u = cur_group_units[i].unit;
        unit_list[u].draw_priority = 0;
    }
}

int far FUN_4E426(int p1, int p2, int p3)
{
    register int i, found;
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        if (tower_sites[i].x == p1 && tower_sites[i].y == p2)
            found = 1;
    }
    if (found == 1 && Planar_Seal_In_Effect() == 1)
        found = 0;
    return found;
}

