/*
 * FUN_4E4C0: wraps x to 0..59, sets *px/*py to the view origin around (x, y) (x - 6 wrapped, y - 5 clamped to 0..30), copies it to map_view_target_x/map_view_target_y (and *20/*18 to map_view_pixel_x/map_view_pixel_y), then redraws via FUN_4E310, Clear_Group_Draw_Priority and FUN_4DCE7.
 * FUN_4E57D: like FUN_4E4C0 without the x wrap, for a smaller view: origin at x - 2 (wrapped) and y - 2 (clamped to 0..35), copied to map_view_target_x/map_view_target_y and map_view_pixel_x/map_view_pixel_y, then the same redraw.
 * FUN_4E61C: sets the origin around (x, y) using half the supplied width and height, wrapping nonpositive x origins.
 * FUN_4E66F: draws the map cells in a rectangle, wrapping x and filling cells with no tile.
 * FUN_4E759: for each city_list record on plane p7 whose square is explored in square_explored and lies in the p3 x p4 view at (p5, p6), draws picture walled_city_picture or unwalled_city_picture (by f_42) at frame (f_14 - 1) / 4 (at most 4), recolouring five colours: fixed for type 5, otherwise from banner_city_colors by wizard_records[type].f_16.
 * FUN_4E9B0: explores square_explored square (x, y) on a plane: on row 0 just sets it to 15 and returns 0; otherwise sets it to 15, ORs its 8 neighbours (x wrapping at 60, rows clamped) with edge masks 8, 9, 1, 12, 3, 4, 6, 2, then runs FUN_4EE31 around it and FUN_4EC8E over the surrounding 2x2 blocks.
 * FUN_4EC8E: if the square_explored squares (x, y), (x + 1, y), (x, y + 1) and (x + 1, y + 1) on a plane all hold one of the values 5, 7, 10, 11, 13, 14, ORs them with 8, 1, 4 and 2 respectively.
 * FUN_4EE31: over the 5x5 square_explored squares around (x, y) on a plane (x wrapping at 60, rows clamped to 1..39), applies 38 {tile, neighbour tile, or-mask, neighbour or-mask, direction} rules: where a square's value and its east/south/west neighbour's match a rule, ORs each with its mask.
 * FUN_4F428: advances an eight-step animation flag, computes a view origin, draws the view and updates the display.
 */
#include "MOM.H"
int minimap_mark_blink_count; /* 0..7 each redraw; mark shown while below 4 */
void far FUN_4E4C0(int *px, int *py, int x, int y, int plane)
{
    int tx;
    int ty;

    if (x >= 60)
        x = x - 60;
    if (x < 0)
        x = x + 60;
    ty = y;
    tx = x - 6;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - 5;
    if (ty > 0)
        *py = ty;
    else
        *py = 0;
    if (*py + 10 >= 40)
        *py = 30;
    map_view_target_x = *px;
    map_view_target_y = *py;
    map_view_pixel_x = map_view_target_x * 20;
    map_view_pixel_y = map_view_target_y * 18;
    FUN_4E310();
    Clear_Group_Draw_Priority();
    FUN_4DCE7(*px, *py, plane);
}

void far FUN_4E57D(int *px, int *py, int x, int y, int plane)
{
    int tx;
    int ty;

    ty = y;
    tx = x - 2;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - 2;
    if (ty > 0)
        *py = ty;
    else
        *py = 0;
    if (*py + 5 >= 40)
        *py = 35;
    map_view_target_x = *px;
    map_view_target_y = *py;
    map_view_pixel_x = map_view_target_x * 20;
    map_view_pixel_y = map_view_target_y * 18;
    FUN_4E310();
    Clear_Group_Draw_Priority();
    FUN_4DCE7(*px, *py, plane);
}

void far FUN_4E61C(int *px, int *py, int x, int y, int width, int height)
{
    int tx;
    int ty;

    ty = y;
    tx = x - width / 2;
    if (tx > 0)
        *px = tx;
    else
        *px = (tx + 60) % 60;
    ty = y - height / 2;
    *py = ty;
}

void far FUN_4E66F(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int tile, wrapped, terrain, screen_y, screen_x;
    register int x, y;

    screen_y = p2;
    for (y = p6; y < p6 + p4; y++) {
        screen_x = p1;
        for (x = p5; x < p5 + p3; x++) {
            if (x >= 60)
                wrapped = x - 60;
            else
                wrapped = x;
            terrain = square_terrain[p7][y][wrapped];
            tile = (unsigned char)square_explored[p7][y][wrapped];
            if (tile != 0 && tile != 15)
                FUN_13913(screen_x, screen_y, unexplored_edge_pictures[tile]);
            if (tile == 0)
                FUN_0B2C4(screen_x, screen_y, screen_x + 19, screen_y + 17, 0);
            screen_x += 20;
        }
        screen_y += 18;
    }
}

void far FUN_4E759(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int x, y, type, pic, screen_x, screen_y, frame;
    register int i, j;

    Set_Window(0, 20, 239, 199);
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane != p7)
            continue;
        x = city_list[i].x;
        y = city_list[i].y;
        if (square_explored[p7][y][x] == 0)
            continue;
        x = x - p5;
        if (x < 0)
            x += 60;
        y = y - p6;
        if (y + 1 < 0)
            continue;
        if (y - 1 >= p4)
            continue;
        if (x + 1 < 0)
            continue;
        if (x - 1 >= p3)
            continue;
        type = city_list[i].owner;
        screen_x = x * 20 + p1 - 6;
        screen_y = y * 18 + p2 - 6;
        if (type == 5) {
            pic = city_list[i].buildings[0x42 - 0x1F] ? walled_city_picture : unwalled_city_picture;
            frame = (city_list[i].population - 1) / 4;
            if (frame > 4)
                frame = 4;
            FUN_13D2C(pic, frame);
            FUN_13BBB(pic, scratch_picture);
            for (j = 0; j < 5; j++)
                Replace_Bitmap_Color(scratch_picture, j + 0xD6, j + 0x33);
        } else {
            pic = city_list[i].buildings[0x42 - 0x1F] ? walled_city_picture : unwalled_city_picture;
            frame = (city_list[i].population - 1) / 4;
            if (frame > 4)
                frame = 4;
            FUN_13D2C(pic, frame);
            FUN_13BBB(pic, scratch_picture);
            for (j = 0; j < 5; j++)
                Replace_Bitmap_Color(scratch_picture, j + 0xD6, banner_city_colors[wizard_records[type].banner][j] - 1);
        }
        FUN_1530B(screen_x, screen_y, scratch_picture);
    }
}

int far FUN_4E9B0(int x, int y, int plane)
{
    int xp1, xm1, yp1, ym1, xp2, xm2, yp2, ym2, i;
    char (far *map)[60];

    map = square_explored[plane];
    if (y == 0) {
        map[y][x] = 15;
        return 0;
    }
    if (y == 0) {
        ym1 = 0;
        ym2 = 0;
    } else {
        ym1 = y - 1;
        ym2 = y - 2;
        if (ym2 < 0)
            ym2 = 0;
    }
    if (y == 39) {
        yp1 = 39;
        yp2 = 38;
    } else {
        yp1 = y + 1;
        yp2 = y + 2;
        if (yp2 >= 40)
            yp2 = 39;
    }
    if (x == 0) {
        xm1 = 59;
        xm2 = 58;
    } else {
        xm1 = x - 1;
        xm2 = x - 2;
        if (xm2 < 0)
            xm2 = 59;
    }
    if (x == 59) {
        xp1 = 0;
        xp2 = 1;
    } else {
        xp1 = x + 1;
        xp2 = x + 2;
    }
    map[ym1][xm1] = map[ym1][xm1] | 8;
    map[ym1][x] = map[ym1][x] | 9;
    map[ym1][xp1] = map[ym1][xp1] | 1;
    map[y][xm1] = map[y][xm1] | 12;
    map[y][x] = 15;
    map[y][xp1] = map[y][xp1] | 3;
    map[yp1][xm1] = map[yp1][xm1] | 4;
    map[yp1][x] = map[yp1][x] | 6;
    map[yp1][xp1] = map[yp1][xp1] | 2;
    FUN_4EE31(x, y, plane);
    for (i = xm2; i < xp2; i++)
        FUN_4EC8E(i, ym2, plane);
    FUN_4EC8E(xp1, ym1, plane);
    FUN_4EC8E(xp1, y, plane);
    for (i = xm2; i < xp2; i++)
        FUN_4EC8E(i, yp1, plane);
    FUN_4EC8E(xm2, ym1, plane);
    FUN_4EC8E(xm2, y, plane);
    FUN_4EE31(x, y, plane);
}

void far FUN_4EC8E(int x, int y, int plane)
{
    char tiles[6] = { 5, 7, 10, 11, 13, 14 };
    int x1;
    int y1;
    char (far *map)[60];
    register int i, count;

    map = square_explored[plane];
    x1 = x + 1;
    y1 = y + 1;
    count = 0;
    for (i = 0; i < 6; i++) {
        if (map[y][x] == tiles[i]) {
            count++;
            break;
        }
    }
    if (count == 0)
        return;
    for (i = 0; i < 6; i++) {
        if (map[y][x1] == tiles[i]) {
            count++;
            break;
        }
    }
    if (count == 1)
        return;
    for (i = 0; i < 6; i++) {
        if (map[y1][x] == tiles[i]) {
            count++;
            break;
        }
    }
    if (count == 2)
        return;
    for (i = 0; i < 6; i++) {
        if (map[y1][x1] == tiles[i]) {
            count++;
            break;
        }
    }
    if (count != 4)
        return;
    map[y][x] = map[y][x] | 8;
    map[y][x1] = map[y][x1] | 1;
    map[y1][x] = map[y1][x] | 4;
    map[y1][x1] = map[y1][x1] | 2;
}

void far FUN_4EE31(int px, int py, int plane)
{
    int j, k, x0, y2, count, i, t1, t2;
    char (far *map)[60];
    int r[38][5];
    int x2, x, y;

    count = 38;
    r[0][0] = 1; r[0][1] = 8; r[0][2] = 9; r[0][3] = 9; r[0][4] = 0;
    r[1][0] = 11; r[1][1] = 13; r[1][2] = 15; r[1][3] = 15; r[1][4] = 0;
    r[2][0] = 7; r[2][1] = 14; r[2][2] = 15; r[2][3] = 15; r[2][4] = 0;
    r[3][0] = 2; r[3][1] = 12; r[3][2] = 6; r[3][3] = 15; r[3][4] = 0;
    r[4][0] = 7; r[4][1] = 11; r[4][2] = 15; r[4][3] = 15; r[4][4] = 1;
    r[5][0] = 2; r[5][1] = 9; r[5][2] = 3; r[5][3] = 11; r[5][4] = 1;
    r[6][0] = 6; r[6][1] = 9; r[6][2] = 15; r[6][3] = 15; r[6][4] = 1;
    r[7][0] = 15; r[7][1] = 13; r[7][2] = 15; r[7][3] = 15; r[7][4] = 1;
    r[8][0] = 3; r[8][1] = 8; r[8][2] = 11; r[8][3] = 9; r[8][4] = 0;
    r[9][0] = 2; r[9][1] = 8; r[9][2] = 6; r[9][3] = 9; r[9][4] = 0;
    r[10][0] = 7; r[10][1] = 3; r[10][2] = 15; r[10][3] = 3; r[10][4] = 0;
    r[11][0] = 15; r[11][1] = 14; r[11][2] = 15; r[11][3] = 15; r[11][4] = 0;
    r[12][0] = 15; r[12][1] = 13; r[12][2] = 15; r[12][3] = 15; r[12][4] = 0;
    r[13][0] = 11; r[13][1] = 11; r[13][2] = 11; r[13][3] = 15; r[13][4] = 1;
    r[14][0] = 9; r[14][1] = 13; r[14][2] = 9; r[14][3] = 15; r[14][4] = 1;
    r[15][0] = 3; r[15][1] = 15; r[15][2] = 15; r[15][3] = 15; r[15][4] = 0;
    r[16][0] = 4; r[16][1] = 9; r[16][2] = 15; r[16][3] = 15; r[16][4] = 1;
    r[17][0] = 15; r[17][1] = 7; r[17][2] = 15; r[17][3] = 15; r[17][4] = 2;
    r[18][0] = 15; r[18][1] = 13; r[18][2] = 15; r[18][3] = 15; r[18][4] = 1;
    r[19][0] = 15; r[19][1] = 11; r[19][2] = 15; r[19][3] = 15; r[19][4] = 2;
    r[20][0] = 15; r[20][1] = 3; r[20][2] = 15; r[20][3] = 15; r[20][4] = 2;
    r[21][0] = 14; r[21][1] = 15; r[21][2] = 15; r[21][3] = 15; r[21][4] = 1;
    r[22][0] = 7; r[22][1] = 15; r[22][2] = 15; r[22][3] = 15; r[22][4] = 1;
    r[23][0] = 2; r[23][1] = 1; r[23][2] = 3; r[23][3] = 3; r[23][4] = 1;
    r[24][0] = 6; r[24][1] = 1; r[24][2] = 15; r[24][3] = 3; r[24][4] = 1;
    r[25][0] = 11; r[25][1] = 3; r[25][2] = 15; r[25][3] = 3; r[25][4] = 0;
    r[26][0] = 2; r[26][1] = 4; r[26][2] = 6; r[26][3] = 6; r[26][4] = 0;
    r[27][0] = 6; r[27][1] = 8; r[27][2] = 14; r[27][3] = 12; r[27][4] = 1;
    r[28][0] = 4; r[28][1] = 8; r[28][2] = 12; r[28][3] = 12; r[28][4] = 1;
    r[29][0] = 12; r[29][1] = 14; r[29][2] = 12; r[29][3] = 15; r[29][4] = 0;
    r[30][0] = 12; r[30][1] = 13; r[30][2] = 12; r[30][3] = 15; r[30][4] = 0;
    r[31][0] = 3; r[31][1] = 4; r[31][2] = 7; r[31][3] = 6; r[31][4] = 0;
    r[32][0] = 1; r[32][1] = 12; r[32][2] = 9; r[32][3] = 15; r[32][4] = 0;
    r[33][0] = 6; r[33][1] = 15; r[33][2] = 15; r[33][3] = 15; r[33][4] = 1;
    r[34][0] = 9; r[34][1] = 12; r[34][2] = 9; r[34][3] = 15; r[34][4] = 1;
    r[35][0] = 15; r[35][1] = 12; r[35][2] = 15; r[35][3] = 15; r[35][4] = 1;
    r[36][0] = 15; r[36][1] = 2; r[36][2] = 15; r[36][3] = 6; r[36][4] = 1;
    r[37][0] = 15; r[37][1] = 5; r[37][2] = 15; r[37][3] = 15; r[37][4] = 1;
    map = square_explored[plane];
    x0 = px - 2;
    if (x0 < 0)
        x0 = x0 + 60;
    x = x0;
    y = py - 2;
    if (y < 1)
        y = 1;
    for (i = 0; i < 5; i++) {
        for (k = 0; k < 5; k++) {
            x = x0 + k;
            if (x >= 60)
                x = x - 60;
            t1 = (unsigned char)map[y][x];
            for (j = 0; j < count; j++) {
                if (r[j][0] == t1) {
                    y2 = y;
                    x2 = x;
                    switch (r[j][4]) {
                    case 0:
                        x2 = x + 1;
                        if (x2 >= 60)
                            x2 = x2 - 60;
                        break;
                    case 1:
                        y2++;
                        if (y2 >= 40)
                            y2 = 39;
                        break;
                    case 2:
                        x2 = x - 1;
                        if (x2 < 0)
                            x2 = 59;
                        break;
                    }
                    t2 = (unsigned char)map[y2][x2];
                    if (r[j][1] == t2) {
                        map[y][x] = t1 | r[j][2];
                        map[y2][x2] = t2 | r[j][3];
                    }
                }
            }
        }
        y++;
        if (y >= 40)
            y = 39;
    }
}

void far FUN_4F428(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int x, y, flag;
    register int width, height;

    width = p3;
    height = p4;
    minimap_mark_blink_count = (minimap_mark_blink_count + 1) % 8;
    flag = 0;
    if (minimap_mark_blink_count < 4)
        flag = 1;
    FUN_4E61C(&x, &y, p6, p7, width, height);
    FUN_D37D3(x, y, p5, minimap_picture, width, height, p6, p7, flag);
    Reset_Window();
    FUN_152D2(p1, p2, minimap_picture);
}

