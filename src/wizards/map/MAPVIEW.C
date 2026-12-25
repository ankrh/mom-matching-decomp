/*
 * The overland map view: scrolling and drawing it with its minimap, the active group's blink, which
 * unit, city or node each of its squares shows, and the units' draw priorities that decide it.
 */
#include "GLOBALS.H"
int minimap_height; /* in map squares */
int minimap_width; /* in map squares */
int minimap_y; /* map square of the minimap's top row */
int minimap_x; /* map square of the minimap's left column */
char unused_C124[2];

/* Scrolls the map view (*view_x, *view_y) one square toward (target_x, target_y), the short way round
   the 60 columns, then rebuilds its minimap and draws it, width x height squares at (left, top),
   with the active group's blink when it did not move; the human player's view is also kept in
   map_view_x, map_view_y.
   Changed in CP 1.60 (W616FIX): it redraws the map squares and the units' draw order even when the
   view does not move, except while a group moves along its path, and it no longer keeps the human
   player's view in map_view_x, map_view_y. */
void far Scroll_And_Draw_Map_View(int left, int top, int width, int height, int *view_x, int *view_y,
    int plane, int target_x, int target_y, int player)
{
    int east;
    int wraps;
    int moved;
    int x, y;

    x = *view_x;
    y = *view_y;
    moved = 0;
    if (target_x != x) {
        moved = 1;
        wraps = 0;
        if (target_x < x)
            east = 0;
        if (target_x > x)
            east = 1;
        /* across the map's west and east edges */
        if (target_x > 50 && x < 20) {
            east = 0;
            wraps = 1;
        }
        if (x > 50 && target_x < 20) {
            east = 1;
            wraps = 1;
        }
        if (east == 0) {
            unused_map_view_pixel_x -= MAP_SQUARE_WIDTH;
            x--;
            if (x < 0) {
                x = MAP_WIDTH - 1;
                unused_map_view_pixel_x = x * MAP_SQUARE_WIDTH;
            }
            if (wraps == 0 && x < target_x) {
                x = target_x;
                unused_map_view_pixel_x = x * MAP_SQUARE_WIDTH;
            }
        } else {
            unused_map_view_pixel_x += MAP_SQUARE_WIDTH;
            x++;
            if (x == MAP_WIDTH) {
                x = 0;
                unused_map_view_pixel_x = 0;
            }
            if (wraps == 0 && x > target_x) {
                x = target_x;
                unused_map_view_pixel_x = x * MAP_SQUARE_WIDTH;
            }
        }
    }
    if (target_y != y) {
        moved = 1;
        if (target_y < y) {
            unused_map_view_pixel_y -= MAP_SQUARE_HEIGHT;
            y--;
            if (y < target_y)
                y = target_y;
        } else {
            unused_map_view_pixel_y += MAP_SQUARE_HEIGHT;
            y++;
            if (y > target_y)
                y = target_y;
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
    Get_Minimap_Origin(&minimap_x, &minimap_y, (x + MAP_VIEW_WIDTH / 2) % MAP_WIDTH,
        y + MAP_VIEW_HEIGHT / 2, minimap_width, minimap_height);
    Build_Minimap(minimap_x, minimap_y, plane, minimap_picture, minimap_width, minimap_height, 0, 0, 0);
    Draw_Map_Window(left, top, width, height, x, y, plane);
    if (moved == 0)
        Draw_Group_Blink(x, y, plane);
    Draw_Unexplored_Squares(left, top, width, height, x, y, plane);
    Reset_Window();
    *view_x = x;
    *view_y = y;
}

/* Keeps the map view's scroll target on the map: rows 0..30, columns wrapped to 0..59; a view at
   column 0 bound for the far east starts from column 60 instead. */
void far Clamp_Map_View_Target(void)
{
    if (map_view_target_y + MAP_VIEW_HEIGHT >= MAP_HEIGHT)
        map_view_target_y = MAP_HEIGHT - MAP_VIEW_HEIGHT;
    if (map_view_target_x >= MAP_WIDTH)
        map_view_target_x = map_view_target_x - MAP_WIDTH;
    if (map_view_target_x < 0)
        map_view_target_x = map_view_target_x + MAP_WIDTH;
    if (map_view_target_y < 0)
        map_view_target_y = 0;
    if (map_view_x == 0 && map_view_target_x > 49)
        map_view_x = MAP_WIDTH;
}

/* Uncalled: stores its argument in a local and returns nothing, though declared int (AX holds the
   argument on return). */
int far Unused_Copy_Argument(int value)
{
    int unused_copy;

    unused_copy = value;
}

/* Stops the active group blinking: it is drawn steadily on the map view. */
void far Stop_Group_Blink(void)
{
    group_blink_frame = BLINK_STEADY;
}

/* Hides the active group: neither the blink nor the map view draws it. */
void far Hide_Active_Group(void)
{
    group_blink_frame = BLINK_HIDDEN;
}

/* Starts the active group blinking (group_blink_frame 0) while it has units and some are left to
   move, and has the next map view draw redraw every square. */
void far Start_Group_Blink(void)
{
    if (all_units_moved == 0 && num_cur_group_units > 0)
        group_blink_frame = 0;
    Reset_Map_Draw();
}

/* Steps the active group's blink on the map view at (view_x, view_y) and, in its shown frames (4..7,
   or drawn steadily), draws its first selected unit on its square and rebuilds the minimap marking it. */
void far Draw_Group_Blink(int view_x, int view_y, int plane)
{
    int x, y;
    int first_selected;
    int in_view;
    int unit;
    int i;

    if (group_blink_frame == BLINK_HIDDEN)
        return;
    if (unit_list[cur_group_units[0].unit].owner == PLAYER_NONE)
        return;
    unit = cur_group_units[0].unit;
    if (unit_list[unit].plane != plane && unit_list[unit].in_tower != 1)
        return;
    x = unit_list[unit].x;
    y = unit_list[unit].y;
    in_view = Square_To_Map_View_Position(view_x, view_y, &x, &y);
    if (group_blink_frame != BLINK_STEADY)
        group_blink_frame = (group_blink_frame + 1) % 8;
    /* hidden in frames 0..3 */
    if (group_blink_frame != BLINK_STEADY && group_blink_frame <= 3)
        return;
    /* drawn steadily, it is left to the map view's draw unless its square there is empty. The
       roundabout test is the original's: the plain one compiles differently. */
    /* BUG: while the active group is not blinking, it is drawn over what the map view shows on its
       square, or left out where that square is empty, and marked on the minimap or not, as a stray
       word happens to be -1 or not. Square_To_Map_View_Position has made x and y the square's
       screen position in pixels, not its place in the view, so map_view_squares[y - view_y][x]
       reads the wrong word, mostly one outside map_view_squares. Fixed in CP 1.60. */
    if ((group_blink_frame != BLINK_STEADY || map_view_squares[y - view_y][x] != -1) &&
        group_blink_frame == BLINK_STEADY)
        return;
    if (in_view == 1) {
        first_selected = 0;
        for (i = 0; i < num_cur_group_units; i++) {
            if (cur_group_units[i].selected == 1) {
                first_selected = i;
                break;
            }
        }
        unit = cur_group_units[first_selected].unit;
        Draw_Unit_With_Banner(x, y, unit, DRAW_UNIT_ON_MAP);
    }
    unit = cur_group_units[0].unit;
    Build_Minimap(minimap_x, minimap_y, plane, minimap_picture, minimap_width, minimap_height, unit_list[unit].x,
        unit_list[unit].y, 1);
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

    color = 0x0D;
    Reset_Window();
    Draw_Bitmap(left, top, minimap_picture);
    /* the view's top left square on screen, worked out in steps: one expression compiles differently */
    x = width / 2;
    y = height / 2;
    x -= MAP_VIEW_WIDTH / 2;
    y -= MAP_VIEW_HEIGHT / 2;
    x = left + x;
    y = top + y;
    VGA_Draw_Line(x - 1, y - 1, x + 1, y - 1, color);
    VGA_Draw_Line(x - 1, y - 1, x - 1, y + 1, color);
    VGA_Draw_Line(x + (MAP_VIEW_WIDTH - 2), y - 1, x + MAP_VIEW_WIDTH, y - 1, color);
    VGA_Draw_Line(x + MAP_VIEW_WIDTH, y - 1, x + MAP_VIEW_WIDTH, y + 1, color);
    VGA_Draw_Line(x - 1, y + MAP_VIEW_HEIGHT, x - 1, y + (MAP_VIEW_HEIGHT - 2), color);
    VGA_Draw_Line(x - 1, y + MAP_VIEW_HEIGHT, x + 1, y + MAP_VIEW_HEIGHT, color);
    VGA_Draw_Line(x + MAP_VIEW_WIDTH, y + MAP_VIEW_HEIGHT, x + MAP_VIEW_WIDTH, y + (MAP_VIEW_HEIGHT - 2), color);
    VGA_Draw_Line(x + MAP_VIEW_WIDTH, y + MAP_VIEW_HEIGHT, x + (MAP_VIEW_WIDTH - 2), y + MAP_VIEW_HEIGHT, color);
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
    int i;

    for (row = 0; row < MAP_VIEW_HEIGHT; row++)
        for (i = 0; i < MAP_VIEW_WIDTH; i++)
            map_view_squares[row][i] = -1;

    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == PLAYER_NONE)
            continue;
        if (Square_Is_Visible(unit_list[i].x, unit_list[i].y, plane) != 1)
            continue;
        if (unit_list[i].plane != plane && unit_list[i].in_tower != 1)
            continue;
        y = unit_list[i].y;
        if (y < view_y)
            continue;
        if (view_y + MAP_VIEW_HEIGHT <= y)
            continue;
        x = unit_list[i].x;
        /* the unwrapped and wrapped cases each repeat the whole test: the code holds it twice */
        if (x >= view_x && view_x + MAP_VIEW_WIDTH > x) {
            shown = map_view_squares[y - view_y][x - view_x];
            if (shown != -1) {
                if (unit_list[i].draw_priority > unit_list[shown].draw_priority)
                    map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority > 0) {
                map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority == 0 && group_blink_frame == BLINK_STEADY) {
                map_view_squares[y - view_y][x - view_x] = i;
            }
        } else {
            x += MAP_WIDTH;
            if (x < view_x)
                continue;
            if (view_x + MAP_VIEW_WIDTH <= x)
                continue;
            shown = map_view_squares[y - view_y][x - view_x];
            if (shown != -1) {
                if (unit_list[i].draw_priority > unit_list[shown].draw_priority)
                    map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority > 0) {
                map_view_squares[y - view_y][x - view_x] = i;
            } else if (unit_list[i].draw_priority == 0 && group_blink_frame == BLINK_STEADY) {
                map_view_squares[y - view_y][x - view_x] = i;
            }
        }
    }

    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane != plane && city_list[i].plane != PLANE_BOTH)
            continue;
        if (square_explored[city_list[i].plane][city_list[i].y][city_list[i].x] == 0)
            continue;
        y = city_list[i].y;
        if (y < view_y)
            continue;
        if (view_y + MAP_VIEW_HEIGHT <= y)
            continue;
        in_view = 0;
        y = city_list[i].y - view_y;
        x = city_list[i].x;
        if (x >= view_x && view_x + MAP_VIEW_WIDTH > x) {
            x -= view_x;
            in_view = 1;
        } else {
            x += MAP_WIDTH;
            if (x >= view_x && view_x + MAP_VIEW_WIDTH > x) {
                x -= view_x;
                in_view = 1;
            }
        }
        if (in_view == 1)
            map_view_squares[y][x] = i + MAP_VIEW_CITY;
    }
}

/* Marks each explored node on the plane within the 12x10 map view at (view_x, view_y) in
   map_view_squares, as MAP_VIEW_NODE + its node index; x wraps round the 60 columns. */
void far Add_Nodes_To_Map_View_Squares(int view_x, int view_y, int plane)
{
    int y, in_view;
    int node, x;

    for (node = 0; node < NUM_NODES; node++) {
        if (magic_nodes[node].plane != plane)
            continue;
        if (square_explored[magic_nodes[node].plane][magic_nodes[node].y][magic_nodes[node].x] == 0)
            continue;
        y = magic_nodes[node].y;
        if (y < view_y)
            continue;
        if (view_y + MAP_VIEW_HEIGHT <= y)
            continue;
        in_view = 0;
        y = magic_nodes[node].y - view_y;
        x = magic_nodes[node].x;
        if (x >= view_x && view_x + MAP_VIEW_WIDTH > x) {
            x -= view_x;
            in_view = 1;
        } else {
            x += MAP_WIDTH;
            if (x >= view_x && view_x + MAP_VIEW_WIDTH > x) {
                x -= view_x;
                in_view = 1;
            }
        }
        if (in_view == 1)
            map_view_squares[y][x] = node + MAP_VIEW_NODE;
    }
}

/* Redraws the map in the 3x3 squares round the map view square at screen position (screen_x,
   screen_y), the map view's top left square being (view_x, view_y): it wipes a moving unit's trail. */
void far Redraw_Map_Around_Square(int screen_x, int screen_y, int plane, int view_x, int view_y)
{
    int left, top, map_x, width;
    int height, map_y;

    width = 3;
    height = 3;
    left = screen_x - MAP_SQUARE_WIDTH;
    top = screen_y - MAP_SQUARE_HEIGHT;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    map_x = (view_x + left / MAP_SQUARE_WIDTH) % MAP_WIDTH;
    map_y = view_y + (top - MAP_VIEW_TOP) / MAP_SQUARE_HEIGHT;
    /* BUG: with the map view at the bottom of the map, the map round a unit moving on row 39 is
       redrawn a row too low, rows 37 and 38 over rows 38 and 39. The tests map_y + height >= 39
       treat rows 38 and 39 as off the map, whose rows run to 39: a block reaching row 38 or 39 loses its
       last row, and one starting on row 38 is moved up to row 37 (map_y = 40 - (height + 1))
       while top stays where row 38 is on screen. */
    if (map_y + height >= MAP_HEIGHT - 1)
        height--;
    if (map_y - view_y + height > MAP_VIEW_HEIGHT)
        height--;
    if (map_y + height >= MAP_HEIGHT - 1)
        map_y = MAP_HEIGHT - (height + 1);
    Save_Map_Draw_State();
    Reset_Map_Draw();
    /* a square on the view's top row: start the block on that row */
    if (map_y - map_view_y < 0) {
        map_y++;
        top += MAP_SQUARE_HEIGHT;
    }
    Draw_Map_Window(left, top, width, height, map_x, map_y, plane);
    Restore_Map_Draw_State();
}

/* Sets each unit's draw priority, which decides the unit shown on a crowded square: its type's
   melee plus range (at least 1), 50 more for a transport, -1 for a dead unit or another wizard's
   invisible one. */
void far Set_Unit_Draw_Priorities(void)
{
    int i;
    int priority;

    for (i = 0; i < unit_count; i++) {
        priority = unit_types[unit_list[i].unit_type].melee + unit_types[unit_list[i].unit_type].range;
        if (priority == 0)
            priority = 1;
        if (unit_types[unit_list[i].unit_type].transport_capacity > 0)
            priority += 50;
        if (unit_list[i].owner == PLAYER_NONE)
            priority = -1;
        if (unit_list[i].owner != human_player && Unit_Has_Invisibility(i) == 1)
            priority = -1;
        unit_list[i].draw_priority = priority;
    }
}

/* Gives the active group's units draw priority 0, so the map view leaves them to the group blink. */
void far Clear_Group_Draw_Priority(void)
{
    int i;
    int unit;

    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        unit_list[unit].draw_priority = 0;
    }
}

/* Returns 1 if one of the 6 towers stands on square (x, y) and Planar Seal is not in effect, else
   0; the plane is unused, as a tower stands on both. */
int far Unsealed_Tower_At_Square(int x, int y, int unused_plane)
{
    int tower, found;

    found = 0;
    for (tower = 0; tower < NUM_TOWERS && found == 0; tower++) {
        if (tower_sites[tower].x == x && tower_sites[tower].y == y)
            found = 1;
    }
    if (found == 1 && Planar_Seal_In_Effect() == 1)
        found = 0;
    return found;
}
