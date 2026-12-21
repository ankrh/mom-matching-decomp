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
int g_C13E;
int g_C140;
int g_C142;
int g_C144;
char g_C146[2];
void *g_C148;
char g_C14A[22];
int g_C160;
int g_C162;
int g_C164;
int g_C166;
int g_C168;
int g_C16A;
int g_C16C;
struct Mouse_Region *spell_target_mouse_regions;
int g_C170;
int g_C172;
int g_C174;
int g_3312 = 0;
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
    g_C13E = wizard_records[g_BD8C].casting_spell;
    g_C170 = 0;
    g_C172 = 0;
    g_C164 = kind;
    result = 1;
    g_C16A = -1;
    g_C168 = -1;
    g_C166 = -1;
    g_C144 = 0;
    g_C142 = 1;
    g_C140 = g_BD86;
    FUN_4D9D7();
    FUN_0C62F(0);
    FUN_22515();
    FUN_224B9(FUN_50B84, 1);
    FUN_50CC9();
    FUN_50CFA(g_C164, spell);
    FUN_4E310();
    FUN_4DCE7(g_BD8A, g_BD88, g_BD86);
    FUN_50F0A();
    FUN_D24E0();
    FUN_4A5FE();
    FUN_1A147();
    FUN_7B57E();
    FUN_1FC82(4);
    done = 0;
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        FUN_50AB2();
        a = -1000;
        b = -1000;
        c = -1000;
        input = FUN_1FC38();
        v6 = FUN_1BDB9();
        if (input == g_C174) {
            FUN_071FF();
            result = 0;
            done = -1;
        }
        if (input == plane_control) {
            FUN_071FF();
            FUN_45BD4(g_BD8C, &g_BD8A, &g_BD88, &g_BD86);
            FUN_D24E0();
            FUN_4A5FE();
            FUN_22515();
            FUN_224B9(FUN_50B84, 1);
            FUN_50F0A();
        }
        if (input == g_9740) {
            ok = 0;
            if (g_C164 == 7) {
                id = FUN_457A2((g_BD8A + g_9750) % 60, (g_BD88 + g_974E) % 40, g_BD86);
                if (id != -1)
                    id += 1100;
            } else {
                id = g_964C[g_974E][g_9750];
            }
            if (id != -1) {
                FUN_071FF();
                id = abs(id);
                if (g_C164 == 4) {
                    done = FUN_50E5B(g_9750, g_974E);
                } else {
                    if (id < 1000) {
                        if (unit_list[id].owner == g_BD8C) {
                            if (g_C164 == 0 || g_C164 == 1 || g_C164 == 4)
                                ok = 1;
                        } else {
                            if (g_C164 == 3 || g_C164 == 2 || g_C164 == 4)
                                ok = 1;
                        }
                    } else if (id < 1100) {
                        id = id - 1000;
                        switch (g_C164) {
                        case 5:
                            if (city_list[id].owner == g_BD8C)
                                ok = 1;
                            break;
                        case 6:
                            if (city_list[id].owner != g_BD8C)
                                ok = 1;
                            break;
                        case 0:
                        case 1:
                            if (city_list[id].owner == g_BD8C) {
                                FUN_4533A(id, &count, list);
                                if (count > 0) {
                                    id = list[0];
                                    ok = 1;
                                }
                            }
                            break;
                        case 2:
                        case 3:
                            if (city_list[id].owner != g_BD8C) {
                                FUN_4533A(id, &count, list);
                                if (count > 0) {
                                    id = list[0];
                                    ok = 1;
                                }
                            }
                            break;
                        }
                    } else if (g_C164 == 7) {
                        id = id - 1100;
                        ok = 1;
                    }
                    if (ok == 1) {
                        g_C162 = g_9750;
                        g_C160 = g_974E;
                        if (g_C162 == 0) g_C162++;
                        if (g_C162 == 11) g_C162--;
                        if (g_C160 == 0) g_C160++;
                        if (g_C160 == 9) g_C160--;
                        switch (g_C164) {
                        case 4:
                            FUN_50E5B(g_9750, g_974E);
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
                            sx = g_9750 * 20;
                            sy = g_974E * 18 + 20;
                            g_C16A = FUN_5EC80(id, 1, sx, sy);
                            if (g_C16A != -1) {
                                done = 1;
                            } else {
                                FUN_1A147();
                                FUN_50DE8();
                                FUN_50CC9();
                                FUN_50CFA(g_C164, spell);
                                FUN_224B9(FUN_50B84, 1);
                                FUN_50F0A();
                                FUN_1A147();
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
                            sx = g_9750 * 20;
                            sy = g_974E * 18 + 20;
                            g_C16A = FUN_5EC80(id, 1, sx, sy);
                            if (g_C16A != -1) {
                                done = 1;
                            } else {
                                FUN_1A147();
                                FUN_50DE8();
                                FUN_50CC9();
                                FUN_50CFA(g_C164, spell);
                                FUN_224B9(FUN_50B84, 1);
                                FUN_50F0A();
                                FUN_D24E0();
                                FUN_4A5FE();
                                FUN_1A147();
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
            } else if (g_C164 == 4) {
                done = FUN_50E5B(g_9750, g_974E);
            }
        }
        if (abs(input) == g_973E) {
            FUN_071FF();
            FUN_4E61C(&sx, &sy, (g_BD8A + 6) % 60, g_BD88 + 5, 58, 30);
            g_974C = g_9744 + sx;
            g_974A = g_9742 + sy;
            FUN_4D970();
            FUN_4E4C0(&g_BD8A, &g_BD88, g_974C, g_974A, g_BD86);
            FUN_4A5FE();
            FUN_50F0A();
            FUN_D24E0();
            redraw = 1;
        }
        if (input == -g_9740) {
            id = g_964C[g_974E][g_9750];
            if (id != -1) {
                FUN_071FF();
                id = abs(id);
                if (id < 1000) {
                    if (unit_list[id].owner == g_BD8C) {
                        if (g_C164 == 0 || g_C164 == 1) {
                            sx = g_9750 * 20;
                            sy = g_974E * 18 + 20;
                            FUN_1A147();
                            FUN_5EC80(id, 0, sx, sy);
                            FUN_224B9(FUN_50B84, 1);
                            FUN_50CC9();
                            FUN_50CFA(g_C164, spell);
                            FUN_50F0A();
                            FUN_D24E0();
                            FUN_4A5FE();
                            FUN_1A147();
                            FUN_7B57E();
                            redraw = 1;
                        }
                    } else {
                        if (g_C164 == 2 || g_C164 == 3) {
                            sx = g_9750 * 20;
                            sy = g_974E * 18 + 20;
                            FUN_1A147();
                            FUN_5EC80(id, 0, sx, sy);
                            FUN_224B9(FUN_50B84, 1);
                            FUN_50CC9();
                            FUN_50CFA(g_C164, spell);
                            FUN_50F0A();
                            FUN_D24E0();
                            FUN_4A5FE();
                            FUN_1A147();
                            FUN_7B57E();
                            redraw = 1;
                        }
                    }
                } else if (id < 1100) {
                    ok = 0;
                    id = id - 1000;
                    switch (g_C164) {
                    case 5:
                        if (city_list[id].owner == g_BD8C)
                            ok = 1;
                        break;
                    case 6:
                        if (city_list[id].owner != g_BD8C)
                            ok = 1;
                        break;
                    case 0:
                    case 1:
                        if (city_list[id].owner == g_BD8C)
                            ok = 1;
                        break;
                    case 2:
                    case 3:
                        if (city_list[id].owner != g_BD8C)
                            ok = 1;
                        break;
                    }
                    if (ok == 1) {
                        g_9644 = id;
                        FUN_1A147();
                        FUN_3D460();
                        FUN_224B9(FUN_50B84, 1);
                        FUN_50CC9();
                        FUN_50CFA(g_C164, spell);
                        FUN_50F0A();
                        FUN_D24E0();
                        FUN_4A5FE();
                        FUN_1A147();
                        FUN_7B57E();
                        redraw = 1;
                    }
                }
            } else {
                g_974C += g_9750 - 6;
                g_974A += g_974E - 5;
                FUN_4D970();
            }
        }
        if (done == 0 && redraw == 0) {
            FUN_50B84();
            FUN_06DC3();
            FUN_0726C(1);
        }
        redraw = 0;
    }
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_1A147();
    FUN_22515();
    FUN_1E9D3();
    FUN_0B2A7();
    FUN_D24E0();
    *p2 = g_C16A;
    *p3 = g_C168;
    *p4 = g_C166;
    *p5 = g_C162 * 20;
    *p6 = g_C160 * 18 + 20;
    return result;
}

void far FUN_50AB2(void)
{
    g_9740 = -1000;
    g_973E = -1000;
    g_C04C = -1000;
    g_C04A = -1000;
    g_C048 = -1000;
    g_C046 = -1000;
    FUN_446DA();
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_9740 = FUN_1E187(0, 20, 20, 18, 12, 10, &g_9750, &g_974E, -1);
    if (g_BD8A == g_974C && g_BD88 == g_974A)
        g_973E = FUN_1E187(251, 21, 1, 1, 58, 30, &g_9744, &g_9742, -1);
    g_C174 = FUN_1DB79(263, 181, "", g_9526, "C", -1);
}

void far FUN_50B84(void)
{
    FUN_0B2A7();
    FUN_1278A();
    FUN_D24E0();
    FUN_4D7A0(0, 20, 12, 10, &g_BD8A, &g_BD88, g_BD86, g_974C, g_974A, g_BD8C);
    FUN_13913(0, 0, g_9922);
    FUN_4DB9D(251, 21, 58, 30);
    FUN_4AB9F();
    FUN_447D4();
    FUN_493B0();
    FUN_512D5();
    FUN_50F0A();
    FUN_13D2C(g_9526, 0);
    FUN_13913(263, 181, g_9526);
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
    minimap_picture = FUN_07D1E(g_998E, 0x12f);
    spell_target_mouse_regions = FUN_07AD2(0x618);
    g_C148 = FUN_07B09(100);
}

void far FUN_50CFA(int kind, char *spell)
{
    strcpy(g_C148, "Select a");
    switch (kind) {
    case 0: strcat(g_C148, " friendly unit "); break;
    case 1: strcat(g_C148, " friendly group "); break;
    case 2: strcat(g_C148, "n enemy unit "); break;
    case 3: strcat(g_C148, "n enemy group "); break;
    case 4: strcat(g_C148, " space "); break;
    case 5: strcat(g_C148, " friendly city "); break;
    case 6: strcat(g_C148, "n enemy city "); break;
    case 7: strcat(g_C148, " magic node "); break;
    }
    strcat(g_C148, "as the target for ");
    strcat(g_C148, FUN_62B9B((int)spell));
    strcat(g_C148, " \002");
    strcat(g_C148, spell);
    strcat(g_C148, "\001 spell.");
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
    g_C16A = -1;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50DFF(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50E16(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50E2D(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

void far FUN_50E44(int value)
{
    g_C16A = value;
    g_C168 = -1;
    g_C166 = -1;
}

int far FUN_50E5B(int x, int y)
{
    int result = 0;
    g_C162 = x;
    g_C160 = y;
    if (g_C162 == 0) g_C162++;
    if (g_C162 == 11) g_C162--;
    if (g_C160 == 0) g_C160++;
    if (g_C160 == 9) g_C160--;
    g_C16A = g_BD8A + x;
    if (g_C16A >= 60) g_C16A = g_C16A - 60;
    g_C168 = g_BD88 + y;
    g_C166 = g_BD86;
    if (square_explored[g_C166][g_C168][g_C16A] == 0 && g_C13E != 10) {
        g_C16A = -1;
        g_C168 = -1;
        g_C166 = -1;
    } else result = 1;
    return result;
}

void far FUN_50F0A(void)
{
    int col, row, mx, my, x, y, x2, y2;
    int count;
    int list[9];
    register int i, id;

    if (g_C164 == 7)
        FUN_4E10C(g_BD8A, g_BD88, g_BD86);
    spell_target_mouse_regions[0].cursor = 1;
    spell_target_mouse_regions[0].hotspot = 0;
    spell_target_mouse_regions[0].x1 = 0;
    spell_target_mouse_regions[0].y1 = 0;
    spell_target_mouse_regions[0].x2 = 319;
    spell_target_mouse_regions[0].y2 = 199;
    g_C16C = g_3312 + 9;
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
            if (g_C164 == 4) {
                spell_target_mouse_regions[i].cursor = g_C16C;
                mx = g_BD8A + col;
                if (mx >= 60) mx = mx - 60;
                my = g_BD88 + row;
                if (square_explored[g_BD86][my][mx] == 0 && g_C13E != 10)
                    spell_target_mouse_regions[i].cursor = 3;
            } else {
                spell_target_mouse_regions[i].cursor = 3;
                id = g_964C[row][col];
                if (id != -1) {
                    id = abs(id);
                    if (id < 1000) {
                        switch (g_C164) {
                        case 0:
                        case 1:
                            if (unit_list[id].owner == g_BD8C)
                                spell_target_mouse_regions[i].cursor = g_C16C;
                            else
                                spell_target_mouse_regions[i].cursor = 3;
                            break;
                        case 2:
                        case 3:
                            if (unit_list[id].owner != g_BD8C)
                                spell_target_mouse_regions[i].cursor = g_C16C;
                            else
                                spell_target_mouse_regions[i].cursor = 3;
                            break;
                        }
                    } else if (id < 1100) {
                        id = id - 1000;
                        switch (g_C164) {
                        case 5:
                            if (city_list[id].owner == g_BD8C)
                                spell_target_mouse_regions[i].cursor = g_C16C;
                            break;
                        case 6:
                            if (city_list[id].owner != g_BD8C)
                                spell_target_mouse_regions[i].cursor = g_C16C;
                            break;
                        case 0:
                        case 1:
                            if (city_list[id].owner == g_BD8C) {
                                FUN_4533A(id, &count, list);
                                if (count > 0)
                                    spell_target_mouse_regions[i].cursor = g_C16C;
                            }
                            break;
                        case 2:
                        case 3:
                            if (city_list[id].owner != g_BD8C) {
                                FUN_4533A(id, &count, list);
                                if (count > 0)
                                    spell_target_mouse_regions[i].cursor = g_C16C;
                            }
                        }
                    } else if (g_C164 == 7) {
                        spell_target_mouse_regions[i].cursor = g_C16C;
                    }
                }
            }
            i++;
        }
    }
    FUN_181FC(i, spell_target_mouse_regions);
    if (g_C164 == 7)
        FUN_4DCE7(g_BD8A, g_BD88, g_BD86);
    g_3312 = (g_3312 + 1) % 5;
}

void far FUN_512D5(void)
{
    char colors[8];
    int base, i;
    char font[4];
    register int count;

    FUN_13913(242, 173, g_9522);
    base = 124;
    count = 4;
    for (i = 0; i < count; i++)
        colors[i] = base + i;
    FUN_13913(240, 76, g_9528);
    FUN_13913(240, 173, g_9524);
    font[0] = 8;
    font[1] = 0xa1;
    font[2] = 0xa1;
    FUN_0C6BD(1, font);
    FUN_0C54E(4, 0, 0, 0);
    FUN_0C62F(0x94);
    FUN_0CA11(280, 80, "Casting");
    FUN_0C54E(1, 0, 15, 15);
    FUN_0C62F(0x94);
    g_C170--;
    if (g_C170 < 0) g_C170 = count - 1;
    g_C172++;
    if (g_C172 == count) g_C172 = 0;
    FUN_0E3D1(249, 114, 60, g_C148, 0);
    FUN_0C62F(0);
}

