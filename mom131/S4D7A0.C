/*
 * FUN_4D7A0 steps the map view position (*px, *py) one square toward (tx, ty), wrapping x by 60 and adjusting map_view_pixel_x/map_view_pixel_y, refreshes the unit grid when it moved, then redraws the map view.
 * Clamp_Map_View_Target keeps the map view's scroll target on the map.
 * FUN_4D9C7, uncalled, copies its argument to a local, leaving it in AX.
 * Stop_Group_Blink stops the active group blinking: it is drawn steadily.
 * Hide_Active_Group hides the active group.
 * Start_Group_Blink starts the active group blinking while it has units left to move, and has the next map view draw redraw every square.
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
        Set_Unit_Draw_Priorities();
        Clear_Group_Draw_Priority();
        Fill_Map_View_Squares(x, y, plane);
        if (player == human_player) {
            map_view_x = x;
            map_view_y = y;
        }
    }
    Get_Minimap_Origin(&minimap_x, &minimap_y, (x + 6) % 60, y + 5, minimap_width, minimap_height);
    Build_Minimap(minimap_x, minimap_y, plane, minimap_picture, minimap_width, minimap_height, 0, 0, 0);
    FUN_D2525(p1, p2, p3, p4, x, y, plane);
    if (moved == 0)
        FUN_4DA0B(x, y, plane);
    Draw_Unexplored_Squares(p1, p2, p3, p4, x, y, plane);
    Reset_Window();
    *px = x;
    *py = y;
}

/* Keeps the map view's scroll target on the map: rows 0..30, columns wrapped to 0..59; a view at
   column 0 bound for the far east starts from column 60 instead. */
void far Clamp_Map_View_Target(void)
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

/* Uncalled: stores its argument in a local and returns nothing, though declared int (AX holds the
   argument on return). */
int far FUN_4D9C7(int value)
{
    int copy;
    copy = value;
}

/* Stops the active group blinking: it is drawn steadily on the map view (group_blink_frame -1). */
void far Stop_Group_Blink(void)
{
    group_blink_frame = -1;
}

/* Hides the active group: neither the blink nor the map view draws it (group_blink_frame -2). */
void far Hide_Active_Group(void)
{
    group_blink_frame = -2;
}

/* Starts the active group blinking (group_blink_frame 0) while it has units and some are left to
   move, and has the next map view draw redraw every square. */
void far Start_Group_Blink(void)
{
    if (all_units_moved == 0 && num_cur_group_units > 0)
        group_blink_frame = 0;
    Reset_Map_Draw();
}

/*
 * Unless group_blink_frame is -2 or the current unit (unit_list[cur_group_units[0].f_00]) is gone
 * or elsewhere, maps its position with Square_To_Map_View_Position, steps the group_blink_frame
 * counter mod 8, and once it passes 3 (or is -1 over an empty map_view_squares cell) draws the
 * first cur_group_units entry with f_02 == 1 by Draw_Unit_With_Banner if visible, then the map view via
 * Build_Minimap. Set_Minimap_Size sets the minimap's size in map squares.
 * Add_Nodes_To_Map_View_Squares marks the explored nodes of a plane in the map_view_squares
 * view grid as 1100 + node index, wrapping x by 60. FUN_4E247 computes a bounded map region and
 * passes it to FUN_D2525. Clear_Group_Draw_Priority gives the active group's units draw
 * priority 0, leaving them to the group blink. Unsealed_Tower_At_Square returns whether a tower
 * stands on the square and Planar Seal is not in effect.
 */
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
    r = Square_To_Map_View_Position(p1, p2, &x, &y);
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
        Draw_Unit_With_Banner(x, y, u, 2);
    }
    u = cur_group_units[0].unit;
    Build_Minimap(minimap_x, minimap_y, plane, minimap_picture, minimap_width, minimap_height,
              unit_list[u].x, unit_list[u].y, 1);
}

/* Sets the minimap's size, in map squares. */
void far Set_Minimap_Size(int width, int height)
{
    minimap_width = width;
    minimap_height = height;
}

/* Draws the minimap at (left, top), width by height pixels, with corner marks round the 12x10
   squares of the map view at its center. */
void far Draw_Minimap(int left, int top, int width, int height)
{
    int color;
    int x, y;
    color = 13;
    Reset_Window();
    Draw_Bitmap(left, top, minimap_picture);
    /* the view's top left square on screen, worked out in steps: one expression compiles differently */
    x = width / 2;
    y = height / 2;
    x -= 6;
    y -= 5;
    x = left + x;
    y = top + y;
    VGA_Draw_Line(x - 1, y - 1, x + 1, y - 1, color);
    VGA_Draw_Line(x - 1, y - 1, x - 1, y + 1, color);
    VGA_Draw_Line(x + 10, y - 1, x + 12, y - 1, color);
    VGA_Draw_Line(x + 12, y - 1, x + 12, y + 1, color);
    VGA_Draw_Line(x - 1, y + 10, x - 1, y + 8, color);
    VGA_Draw_Line(x - 1, y + 10, x + 1, y + 10, color);
    VGA_Draw_Line(x + 12, y + 10, x + 12, y + 8, color);
    VGA_Draw_Line(x + 12, y + 10, x + 10, y + 10, color);
}

/* Fills map_view_squares for the 12x10 map view at (view_x, view_y) on the plane: in each square an
   explored city (1000 + its index), else the visible unit of highest draw priority, else -1; x wraps
   round the 60 columns. The active group's units (priority 0) count only while it is not blinking. */
void far Fill_Map_View_Squares(int view_x, int view_y, int plane)
{
    int row;
    int x, y;
    int in_view;
    int shown;
    register int i;

    for (row = 0; row < 10; row++)
        for (i = 0; i < 12; i++)
            map_view_squares[row][i] = -1;

    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == -1)
            continue;
        if (Square_Is_Visible(unit_list[i].x, unit_list[i].y, plane) != 1)
            continue;
        if (unit_list[i].plane != plane && unit_list[i].in_tower != 1)
            continue;
        y = unit_list[i].y;
        if (y < view_y)
            continue;
        if (view_y + 10 <= y)
            continue;
        x = unit_list[i].x;
        /* the unwrapped and wrapped cases each repeat the whole test: the code holds it twice */
        if (x >= view_x && view_x + 12 > x) {
            shown = map_view_squares[y - view_y][x - view_x];
            if (shown != -1) {
                if (unit_list[i].draw_priority > unit_list[shown].draw_priority)
                    map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority > 0) {
                map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority == 0 && group_blink_frame == -1) {
                map_view_squares[y - view_y][x - view_x] = i;
            }
        } else {
            x += 60;
            if (x < view_x)
                continue;
            if (view_x + 12 <= x)
                continue;
            shown = map_view_squares[y - view_y][x - view_x];
            if (shown != -1) {
                if (unit_list[i].draw_priority > unit_list[shown].draw_priority)
                    map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority > 0) {
                map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority == 0 && group_blink_frame == -1) {
                map_view_squares[y - view_y][x - view_x] = i;
            }
        }
    }

    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane != plane && city_list[i].plane != 2)
            continue;
        if (square_explored[city_list[i].plane][city_list[i].y][city_list[i].x] == 0)
            continue;
        y = city_list[i].y;
        if (y < view_y)
            continue;
        if (view_y + 10 <= y)
            continue;
        in_view = 0;
        y = city_list[i].y - view_y;
        x = city_list[i].x;
        if (x >= view_x && view_x + 12 > x) {
            x -= view_x;
            in_view = 1;
        } else {
            x += 60;
            if (x >= view_x && view_x + 12 > x) {
                x -= view_x;
                in_view = 1;
            }
        }
        if (in_view == 1)
            map_view_squares[y][x] = i + 1000;
    }
}

/* Marks each explored node on the plane within the 12x10 map view at (view_x, view_y) in
   map_view_squares, as 1100 + its node index; x wraps round the 60 columns. */
void far Add_Nodes_To_Map_View_Squares(int view_x, int view_y, int plane)
{
    int y, in_view;
    register int node, x;
    for (node = 0; node < 30; node++) {
        if (magic_nodes[node].plane != plane)
            continue;
        if (square_explored[magic_nodes[node].plane][magic_nodes[node].y][magic_nodes[node].x] == 0)
            continue;
        y = magic_nodes[node].y;
        if (y < view_y)
            continue;
        if (view_y + 10 <= y)
            continue;
        in_view = 0;
        y = magic_nodes[node].y - view_y;
        x = magic_nodes[node].x;
        if (x >= view_x && view_x + 12 > x) {
            x -= view_x;
            in_view = 1;
        } else {
            x += 60;
            if (x >= view_x && view_x + 12 > x) {
                x -= view_x;
                in_view = 1;
            }
        }
        if (in_view == 1)
            map_view_squares[y][x] = node + 1100;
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
    Save_Map_Draw_State();
    Reset_Map_Draw();
    if (mapy - map_view_y < 0) {
        mapy++;
        y += 18;
    }
    FUN_D2525(x, y, width, height, mapx, mapy, p3);
    Restore_Map_Draw_State();
}

/* Sets each unit's draw priority, which decides the unit shown on a crowded square: its type's
   melee plus range (at least 1), 50 more for a transport, -1 for a dead unit or another wizard's
   invisible one. */
void far Set_Unit_Draw_Priorities(void)
{
    register int i;
    int priority;
    for (i = 0; i < unit_count; i++) {
        priority = unit_types[unit_list[i].unit_type].melee + unit_types[unit_list[i].unit_type].range;
        if (priority == 0)
            priority = 1;
        if (unit_types[unit_list[i].unit_type].transport_capacity > 0)
            priority += 50;
        if (unit_list[i].owner == -1)
            priority = -1;
        if (unit_list[i].owner != human_player && Unit_Has_Invisibility(i) == 1)
            priority = -1;
        unit_list[i].draw_priority = priority;
    }
}

/* Gives the active group's units draw priority 0, so the map view leaves them to the group blink. */
void far Clear_Group_Draw_Priority(void)
{
    register int i;
    int unit;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        unit_list[unit].draw_priority = 0;
    }
}

/* Returns 1 if one of the 6 towers stands on square (x, y) and Planar Seal is not in effect, else
   0; the plane is unused, as a tower stands on both. */
int far Unsealed_Tower_At_Square(int x, int y, int plane)
{
    register int tower, found;
    found = 0;
    for (tower = 0; tower < 6 && found == 0; tower++) {
        if (tower_sites[tower].x == x && tower_sites[tower].y == y)
            found = 1;
    }
    if (found == 1 && Planar_Seal_In_Effect() == 1)
        found = 0;
    return found;
}

