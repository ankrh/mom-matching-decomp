/* FUN_7458C(idx): 1 if battle unit idx's f_1A has bit 1, 2, 4 or 0x10, or its f_18 has 0x1800 or 0x4000; else 0.
   FUN_74621(): g_C586 if its g_C896 entry is greater than g_C584's, else g_C584.
   FUN_7464F(idx): unless idx is g_C436, calls FUN_831CB(idx + 20, g_C480, g_C47E, g_C47C); then if
   FUN_7B750() is -1, calls FUN_744A0 and FUN_8972C(idx).
   FUN_74699(): resets g_C58A, g_927C, g_9282, g_C79A, calls FUN_181FC(1, 0xEE) and FUN_7464F(g_C434) if
   g_C430 is 0; if FUN_7B750() is -1, calls FUN_6C5C7, FUN_7464F for g_C584 (setting g_C430) and g_C436.
   FUN_74727(player): 0 if neither side has battle units with f_34 2; sends player's home (g_C5E0, g_C5DE), then
   settles the other side's (FUN_0FFA8 rolls, FUN_51xxx checks), relocating them around (g_C480, g_C47E) with
   FUN_7518B unless the other side is g_C586, and lists their unit types with FUN_7651F.
   FUN_7510F(a, b, c, d): index of the first of g_BD94 g_9CBC records whose f_0F, f_10, f_11, f_12 are a, b, c, d; else -1.
   FUN_7518B(a, b, c, player): 0 if the units FUN_45534 lists at (a, b, c) are not player's or are 9, or a g_9CC4 entry is at (a, b);
   else moves player's battle units (f_34 2) there with FUN_7555E (filtered by FUN_51xxx checks and g_01B4 counts), returns 1.
   FUN_7555E(a, b, c, idx, n): 0 if 9 - n < 1; else sets g_9EC2[idx]'s f_00, f_01, f_02 to a, b, c and returns 1.
   FUN_755BB(): sets the combat mouse cursor g_C522[0] for the tile under the pointer (g_C524 grid: 3, 7, or by
   distance, FUN_7645F, FUN_87D2D and FUN_7592D against the unit there), records the tile, calls FUN_181FC(1, g_C522).
   FUN_7592D(a, d): 3 unless a's f_02 / 10 is 1-3; then 4 if a's f_3A | f_2C | type f_18 has 0x400000, else if d's has
   0x8000 or d's f_1C has 0x40, 4 if g_C420 is 1 else 3; otherwise 4.
   FUN_75A81(): for up to 4 g_C4C2 / g_C486 pairs from g_C43C / g_C43A, stores FUN_1D6C7(x + i * 17, 0xB3, pair[0],
   g_56CC, pair[1]) in g_C45E / g_C440 (x 0xF7 if g_C586 / g_C584 is g_BD8C, else 8).
   FUN_75B58(idx): by battle unit idx's f_16: 2 if bit 8, else 5 if 4, else 1 if 0x20 or 0x40, else 4 if 2; else 1.
   FUN_75BE4(player, unit, x, y): if g_C588 < 36, adds battle unit g_C588 with FUN_75C69 and increments g_C588;
   else reuses the first battle unit with f_34 > 0 whose unit's f_02 is 9.
   FUN_75C69(idx, player, unit, x, y): fills battle unit idx from unit with FUN_8EAB9, sets its f_0E to
   FUN_F2D72(unit's f_05, FUN_883E4()), its f_35 to player, f_44/f_48 to x, f_46/f_4A to y, and zeroes f_4C-f_54.
   FUN_75D93(count, units): builds the battle units from g_C586's units and g_C584's at (g_C480, g_C47E, g_C47C),
   sets g_C43E/g_C436/g_C434, zeroes f_44-f_62, calls FUN_87823 for both sides; returns g_C584's unit count.
   FUN_762FB(idx): 1 if battle unit idx's f_16 has bit 8, then 0 if its f_22 has 0x1000 or 0x40.
   FUN_76350(idx, unused): 1 if battle unit idx's f_3A | f_2C | its type's f_18 has bit 0x10000 or
   0x20000, or its type's g_01B4 entry or its f_16 has bit 8; then 0 if its f_22 has 0x1000 or 0x40.
   FUN_7645F(a, d): 1 if FUN_76350(a, 1) is 1, else if FUN_76350(d, 1) is 1 then a's f_02 > 0, else 1.
   FUN_764C5(arg): calls FUN_2467B(g_C41A) if g_BD9E is 1, then returns FUN_9EC30(arg) bracketed by
   FUN_07CC2(g_9D20) and FUN_07CF0(g_9D20).
   FUN_76505(): zeroes g_C432, calls FUN_7A80A(g_BD8C), then FUN_6D3EE().
   FUN_7651F(count, ids): builds in g_C7FC a list of the up to 9 distinct ids with their counts ("<n> <g_01B4[id - 1]
   name>", separators by FUN_62B5C, a trailing 's' cut when n is 1 unless id is 8 or 0x1B); g_56CC if count < 1.
   (BCC stores its " " in the tail of "While fleeing you lost: ".)
   FUN_744A0(): for each of 30 g_922E entries that is 1 (entries 20 and 21: > 0), appends the pair
   (g_C4FE[g_50AC[i/2][0]], g_50AC[i/2][1]) to g_C4C2 (even i, count g_C482) or g_C486 (odd i, g_C484). */
#include "MOM.H"

void far FUN_744A0(void)
{
    int i, j, present;

    g_C482 = 0;
    g_C484 = 0;
    for (i = 0; i < 30; i++) {
        present = 0;
        if (g_922E[i] == 1) present = 1;
        if (i == 20 || i == 21) {
            if (g_922E[i] > 0)
                present = 1;
            else
                present = 0;
        }
        if (present == 1) {
            j = i / 2;
            if (i % 2 == 0) {
                g_C4C2[g_C482][0] = g_C4FE[g_50AC[j][0]];
                g_C4C2[g_C482][1] = g_50AC[j][1];
                g_C482++;
            } else {
                g_C486[g_C484][0] = g_C4FE[g_50AC[j][0]];
                g_C486[g_C484][1] = g_50AC[j][1];
                g_C484++;
            }
        }
    }
}
int far FUN_7458C(int battle_unit_idx)
{
    if (g_922A[battle_unit_idx].f_1A & 1) return 1;
    if (g_922A[battle_unit_idx].f_1A & 2) return 1;
    if (g_922A[battle_unit_idx].f_1A & 4) return 1;
    if (g_922A[battle_unit_idx].f_1A & 0x10) return 1;
    if (g_922A[battle_unit_idx].f_18 & 0x1800) return 1;
    if (g_922A[battle_unit_idx].f_18 & 0x4000) return 1;
    return 0;
}

int far FUN_74621(void)
{
    if (g_C896[g_C586] > g_C896[g_C584])
        return g_C586;
    return g_C584;
}

void far FUN_7464F(int player_idx)
{
    int r;

    if (player_idx == g_C436) {
    } else
        ((int (far *)(int, int, int, int))FUN_831CB)(player_idx + 20, g_C480, g_C47E, g_C47C);
    r = FUN_7B750();
    if (r == -1) {
        FUN_744A0();
        FUN_8972C(player_idx);
    }
}

void far FUN_74699(void)
{
    int r;

    g_C58A = -1;
    g_927C = 0;
    g_9282 = 0;
    FUN_181FC(1, 0xEE);
    g_C79A = 0;
    if (g_C430 == 0) {
        g_927C = 0;
        g_9282 = 0;
        FUN_7464F(g_C434);
    }
    r = FUN_7B750();
    if (r == -1) {
        FUN_6C5C7();
        if (g_C584 == g_C434) {
            FUN_7464F(g_C584);
            g_C430 = 1;
        }
        g_C79A = 1;
        if (g_C432 == 1)
            FUN_7464F(g_C436);
    }
}

int far FUN_74727(int player_idx)
{
    int count_a, count_b, y, x0, y0, range, x, unit, n, total, found;
    int ids[9];
    int i, other;

    n = 0;
    if (player_idx == g_C586)
        other = g_C584;
    else
        other = g_C586;
    count_a = 0;
    count_b = 0;
    for (i = 0; i < g_C588; i++) {
        if (g_9EC2[g_922A[i].f_30].f_02 == 9)
            g_922A[i].f_34 = 4;
        if (g_922A[i].f_34 == 2) {
            if (g_922A[i].f_35 == g_C586)
                count_a++;
            else if (g_922A[i].f_35 == g_C584)
                count_b++;
        }
    }
    if (count_a == 0 && count_b == 0)
        return 0;
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 3)
            g_922A[i].f_34 = 2;
    }
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == player_idx) {
            unit = g_922A[i].f_30;
            g_9EC2[unit].f_00 = g_C5E0;
            g_9EC2[unit].f_01 = g_C5DE;
            g_922A[i].f_34 = 0;
        }
    }
    if (other == g_C586) {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 2) {
                if (g_9EC2[g_922A[i].f_30].f_1C > -1) {
                    g_9EC2[g_922A[i].f_30].f_0B = 0;
                    g_9EC2[g_922A[i].f_30].f_1C = -1;
                }
                if (g_BD96 > 1 || other != g_BD8C) {
                    if (g_9EC2[g_922A[i].f_30].f_06 == -1) {
                        if (FUN_0FFA8(2) == 1)
                            g_922A[i].f_34 = 0;
                    } else {
                        if (FUN_0FFA8(4) != 1)
                            g_922A[i].f_34 = 0;
                    }
                } else
                    g_922A[i].f_34 = 0;
                if ((g_922A[i].f_22 & 0x40) || (g_922A[i].f_22 & 2)
                    || ((g_922A[i].f_22 & 0x1000) && g_922A[i].f_33 > 0))
                    g_922A[i].f_34 = 2;
            }
        }
        if (FUN_ED6A5(g_C480, g_C47E, g_C47C) == 1) {
            total = 0;
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == other && g_922A[i].f_12 > 0)
                    total = total + g_922A[i].f_12;
            }
            if (total == 0) {
                found = 0;
                for (i = 0; i < g_C588; i++) {
                    if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == other) {
                        unit = g_922A[i].f_30;
                        if (FUN_51C3C(unit) == 1)
                            found = 1;
                    }
                }
                if (found == 1) {
                } else {
                    for (i = 0; i < g_C588; i++) {
                        if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == other) {
                            unit = g_922A[i].f_30;
                            if (FUN_51BBC(unit) == 1 || FUN_51C9B(unit) == 1 || FUN_51E11(unit) == 1
                                || FUN_51DB8(unit) == 1)
                                g_922A[i].f_34 = 0;
                            else
                                g_922A[i].f_34 = 2;
                        }
                    }
                }
            } else {
                found = 0;
                for (i = 0; i < g_C588; i++) {
                    if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == other) {
                        unit = g_922A[i].f_30;
                        if (FUN_51C3C(unit) == 1)
                            found = 1;
                    }
                }
                if (found == 1) {
                } else {
                    x = 0;
                    for (i = 0; i < g_C588; i++) {
                        if (g_922A[i].f_34 == 0 && g_922A[i].f_35 == other && g_922A[i].f_12 < 1) {
                            if (g_9EC2[g_922A[i].f_30].f_05 <= 0x22
                                || FUN_51E11(g_922A[i].f_30) == 1
                                || FUN_51DB8(g_922A[i].f_30) == 1
                                || FUN_51D4D(g_922A[i].f_30) == 1
                                || FUN_51C3C(g_922A[i].f_30) == 1
                                || FUN_51BBC(g_922A[i].f_30) == 1)
                                continue;
                            x++;
                            if (x > total)
                                g_922A[i].f_34 = 2;
                        }
                    }
                }
            }
        }
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == other) {
                ids[n] = g_9EC2[g_922A[i].f_30].f_05;
                n++;
            }
        }
        FUN_7651F(n, ids);
        return 0;
    }
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 2) {
            if (other != g_BD8C) {
                g_9EC2[g_922A[i].f_30].f_0B = 0;
                g_9EC2[g_922A[i].f_30].f_1C = -1;
            }
            if (g_9EC2[g_922A[i].f_30].f_1C > -1) {
                g_9EC2[g_922A[i].f_30].f_0B = 0;
                g_9EC2[g_922A[i].f_30].f_1C = -1;
            }
            if (g_BD96 > 1 || other != g_BD8C) {
                if (g_9EC2[g_922A[i].f_30].f_06 == -1) {
                    if (FUN_0FFA8(2) == 1)
                        g_922A[i].f_34 = 4;
                } else {
                    if (FUN_0FFA8(4) == 1)
                        g_922A[i].f_34 = 4;
                }
            }
            if ((g_922A[i].f_22 & 0x40) || (g_922A[i].f_22 & 2)
                || ((g_922A[i].f_22 & 0x1000) && g_922A[i].f_33 > 0))
                g_922A[i].f_34 = 4;
            if (g_922A[i].f_34 == 4) {
                ids[n] = g_9EC2[g_922A[i].f_30].f_05;
                n++;
            }
        }
    }
    y0 = g_C47E - 1;
    if (y0 < 0)
        y0 = 0;
    x0 = g_C480 - 1;
    if (x0 < 0)
        x0 = x0 + 60;
    range = 3;
    for (y = y0; y < y0 + range; y++) {
        if (y < 40) {
            for (i = x0; i < x0 + range; i++) {
                if (i >= 60)
                    x = i - 60;
                else
                    x = i;
                if (x == g_C480 && y == g_C47E)
                    continue;
                if (FUN_61F20(x, y, g_C47C) == -1 && FUN_7510F(x, y, g_C47C, other) == -1)
                    FUN_7518B(x, y, g_C47C, other);
            }
        }
    }
    for (i = 0; i < g_C588; i++) {
        if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == other) {
            g_922A[i].f_34 = 4;
            ids[n] = g_9EC2[g_922A[i].f_30].f_05;
            n++;
        }
    }
    FUN_7651F(n, ids);
}
int far FUN_7510F(int a, int b, int c, int d)
{
    int found = -1;
    int i;

    for (i = 0; i < g_BD94 && found == -1; i++) {
        if (g_9CBC[i].f_11 == c && g_9CBC[i].f_12 == d && g_9CBC[i].f_10 == b
            && g_9CBC[i].f_0F == a)
            found = i;
    }
    return found;
}
int far FUN_7518B(int a, int b, int c, int player_idx)
{
    int count, placed, found, total, extra;
    int units[9];
    int i, unit;

    FUN_45534(a, b, c, &count, units);
    if (count > 0) {
        if (g_9EC2[units[0]].f_03 != player_idx)
            return 0;
        if (count >= 9)
            return 0;
    }
    found = 0;
    for (i = 0; i < 6 && found == 0; i++) {
        if (g_9CC4[i].f_00 == a && g_9CC4[i].f_01 == b)
            return 0;
    }
    placed = 0;
    if (FUN_ED6A5(a, b, c) == 1) {
        found = 0;
        for (i = 0; i < g_C588 && found == 0; i++) {
            if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == player_idx) {
                unit = g_922A[i].f_30;
                if (unit != -1 && FUN_51C3C(unit) == 1) {
                    placed = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            found = 0;
            for (i = 0; i < count && found == 0; i++) {
                unit = units[i];
                if (unit != -1 && FUN_51C3C(unit) == 1) {
                    placed = 1;
                    found = 1;
                }
            }
        }
        if (placed == 0) {
            total = 0;
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == player_idx) {
                    unit = g_922A[i].f_30;
                    if (((signed char *)&g_01B4[g_9EC2[unit].f_05])[-4] > 0)
                        total = total + ((signed char *)&g_01B4[g_9EC2[unit].f_05])[-4];
                }
            }
            found = 0;
            extra = 0;
            for (i = 0; i < g_C588; i++) {
                if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == player_idx) {
                    unit = g_922A[i].f_30;
                    if (FUN_51BBC(unit) == 1 || FUN_51C9B(unit) == 1 || FUN_51E11(unit) == 1
                        || FUN_51DB8(unit) == 1) {
                        if (FUN_7555E(a, b, c, unit, count) == 1) {
                            count++;
                            g_922A[i].f_34 = 0;
                        }
                    } else {
                        extra++;
                        if (extra <= total) {
                            if (FUN_7555E(a, b, c, unit, count) == 1) {
                                count++;
                                g_922A[i].f_34 = 0;
                            }
                        }
                    }
                }
            }
        }
    } else {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == player_idx) {
                unit = g_922A[i].f_30;
                if (FUN_51D11(unit) == 1)
                    return 0;
            }
        }
        placed = 1;
    }
    if (placed == 1) {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 == 2 && g_922A[i].f_35 == player_idx) {
                unit = g_922A[i].f_30;
                if (FUN_7555E(a, b, c, unit, count) == 1) {
                    count++;
                    g_922A[i].f_34 = 0;
                }
            }
        }
    }
    return 1;
}

int far FUN_7555E(int a, int b, int c, int idx, int n)
{
    int room;

    room = 9 - n;
    if (room < 1)
        return 0;
    g_9EC2[idx].f_00 = a;
    g_9EC2[idx].f_01 = b;
    g_9EC2[idx].f_02 = c;
    return 1;
}
void far FUN_755BB(void)
{
    int target, tx;
    int dist_x, dist_y, mx, my, ty, tier;

    g_C58A = -1;
    g_927C = 0;
    if (g_C582 > -1) {
        g_927C = 1;
        g_927A = g_922A[g_C582].f_44;
        g_9278 = g_922A[g_C582].f_46;
        if (g_C406 == 1 && g_C432 == 0) {
            if (g_922A[g_C582].f_35 != g_C436) {
            } else
                g_927C = 0;
        }
    }
    g_C522[0] = 1;
    mx = FUN_187EA() + 4;
    my = FUN_187F5() + 4;
    g_9282 = 0;
    if (my < 0xA8) {
        tx = FUN_DB9DC(mx, my);
        ty = FUN_DBA05(mx, my);
        switch (g_C524[ty][tx]) {
        case -2:
            g_C522[0] = 3;
            break;
        case -1:
            g_9282 = 1;
            g_9280 = tx;
            g_927E = ty;
            g_C522[0] = 7;
            break;
        case 99:
            g_9282 = 1;
            g_9280 = tx;
            g_927E = ty;
            g_7080 = (g_7080 + 1) % 3;
            target = g_C524[ty][tx];
            dist_x = FUN_02CC8(tx - g_922A[g_C582].f_44);
            dist_y = FUN_02CC8(ty - g_922A[g_C582].f_46);
            g_C522[0] = 3;
            if (g_922A[g_C582].f_07 > 0) {
                if (dist_x <= 1 && dist_y <= 1)
                    g_C522[0] = 5;
                else {
                    tier = g_922A[g_C582].f_02 / 10;
                    if (tier == 1 || tier == 2 || tier == 3)
                        g_C522[0] = 4;
                }
            }
            break;
        default:
            g_9282 = 1;
            g_9280 = tx;
            g_927E = ty;
            g_7080 = (g_7080 + 1) % 3;
            target = g_C524[ty][tx];
            g_C58A = target;
            if (g_C406 == 1 && g_C432 == 0) {
            } else if (g_922A[target].f_35 == g_BD8C) {
            } else {
                dist_x = FUN_02CC8(g_922A[target].f_44 - g_922A[g_C582].f_44);
                dist_y = FUN_02CC8(g_922A[target].f_46 - g_922A[g_C582].f_46);
                g_C522[0] = 3;
                if (g_922A[g_C582].f_07 > 0 && FUN_7645F(g_C582, target) == 1) {
                    if (dist_x <= 1 && dist_y <= 1) {
                        if (FUN_87D2D(g_C582, target) == 1)
                            g_C522[0] = 5;
                        else
                            g_C522[0] = FUN_7592D(g_C582, target);
                    } else
                        g_C522[0] = FUN_7592D(g_C582, target);
                }
            }
            break;
        }
    }
    if (g_C432 == 1) {
        g_927C = 0;
        g_9282 = 0;
    }
    g_C522[1] = 0;
    g_C522[2] = 0;
    g_C522[3] = 0;
    g_C522[4] = 0x13F;
    g_C522[5] = 0xC7;
    FUN_181FC(1, (int)g_C522);
}
int far FUN_7592D(int attacker_idx, int defender_idx)
{
    int r;
    int tier;
    unsigned long attacker_flags, defender_flags;

    r = 3;
    tier = g_922A[attacker_idx].f_02 / 10;
    if (tier == 1 || tier == 2 || tier == 3) {
        r = 4;
        defender_flags = g_922A[defender_idx].f_3A | g_922A[defender_idx].f_2C
            | g_9EC2[g_922A[defender_idx].f_30].f_18;
        attacker_flags = g_922A[attacker_idx].f_3A | g_922A[attacker_idx].f_2C
            | g_9EC2[g_922A[attacker_idx].f_30].f_18;
        if (attacker_flags & 0x400000L)
            r = 4;
        else if ((defender_flags & 0x8000L) || (g_922A[defender_idx].f_1C & 0x40)) {
            if (g_C420 == 1)
                r = 4;
            else
                r = 3;
        }
    } else
        r = 3;
    return r;
}
void far FUN_75A81(void)
{
    int i, x;

    if (g_C586 == g_BD8C)
        x = 0xF7;
    else
        x = 8;
    for (i = 0; i + g_C43C < g_C482 && i < 4; i++)
        g_C45E[i] = FUN_1D6C7(x + i * 17, 0xB3, g_C4C2[i + g_C43C][0], g_56CC,
                              g_C4C2[i + g_C43C][1]);
    if (g_C584 == g_BD8C)
        x = 0xF7;
    else
        x = 8;
    for (i = 0; i + g_C43A < g_C484 && i < 4; i++)
        g_C440[i] = FUN_1D6C7(x + i * 17, 0xB3, g_C486[i + g_C43A][0], g_56CC,
                              g_C486[i + g_C43A][1]);
}
int far FUN_75B58(int battle_unit_idx)
{
    if (g_922A[battle_unit_idx].f_16 & 8)
        return 2;
    else if (g_922A[battle_unit_idx].f_16 & 4)
        return 5;
    else if (g_922A[battle_unit_idx].f_16 & 0x20)
        goto done;
    else if (g_922A[battle_unit_idx].f_16 & 0x40)
        goto done;
    else if (g_922A[battle_unit_idx].f_16 & 2)
        return 4;
done:
    return 1;
}

void far FUN_75BE4(int player_idx, int unit_idx, int x, int y)
{
    int i;

    if (g_C588 < 36) {
        FUN_75C69(g_C588, player_idx, unit_idx, x, y);
        g_C588++;
    } else {
        for (i = 0; i < g_C588; i++) {
            if (g_922A[i].f_34 > 0 && g_9EC2[g_922A[i].f_30].f_02 == 9) {
                FUN_75C69(i, player_idx, unit_idx, x, y);
                break;
            }
        }
    }
}
void far FUN_75C69(int battle_unit_idx, int player_idx, int unit_idx, int x, int y)
{
    int r;

    FUN_8EAB9(unit_idx, &g_922A[battle_unit_idx]);
    r = FUN_883E4();
    g_922A[battle_unit_idx].f_0E = FUN_F2D72(g_9EC2[unit_idx].f_05, r);
    g_922A[battle_unit_idx].f_35 = player_idx;
    g_922A[battle_unit_idx].f_44 = x;
    g_922A[battle_unit_idx].f_46 = y;
    g_922A[battle_unit_idx].f_48 = x;
    g_922A[battle_unit_idx].f_4A = y;
    g_922A[battle_unit_idx].f_4C = 0;
    g_922A[battle_unit_idx].f_50 = 0;
    g_922A[battle_unit_idx].f_4E = 0;
    g_922A[battle_unit_idx].f_52 = 0;
    g_922A[battle_unit_idx].f_54 = 0;
}
int far FUN_75D93(int count, int *units)
{
    int i, n;

    for (i = 0; i < 36; i++) {
        g_922A[i].f_34 = 6;
        g_922A[i].f_0E = -1;
    }
    g_C588 = 0;
    for (i = 0; i < count; i++) {
        FUN_8EAB9(units[i], &g_922A[g_C588]);
        if (g_9EC2[g_922A[g_C588].f_30].f_05 == g_912C[43].f_20.w) {
            g_D382 = 1;
            g_922A[g_C588].f_34 = 3;
        }
        g_922A[g_C588].f_0E = FUN_F2D72(g_9EC2[units[i]].f_05, i);
        g_922A[g_C588].f_35 = g_C586;
        if (g_922A[g_C588].f_35 != g_BD8C) {
            g_9EC2[g_922A[g_C588].f_30].f_0B = 0;
            g_9EC2[g_922A[g_C588].f_30].f_1C = -1;
        }
        g_C588++;
    }
    if (g_C586 != g_BD8C)
        g_C43E = g_C586;
    n = 0;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_00 == g_C480 && g_9EC2[i].f_01 == g_C47E && g_9EC2[i].f_02 == g_C47C
            && g_9EC2[i].f_03 == g_C584) {
            if (g_9EC2[i].f_03 != g_BD8C)
                g_9EC2[i].f_0B = 0;
            FUN_8EAB9(i, &g_922A[g_C588]);
            if (g_9EC2[g_922A[g_C588].f_30].f_05 == g_912C[43].f_20.w) {
                g_D380 = 1;
                g_922A[g_C588].f_34 = 3;
            }
            g_922A[g_C588].f_0E = FUN_F2D72(g_9EC2[i].f_05, g_C588);
            g_922A[g_C588].f_35 = g_C584;
            n++;
            g_C588++;
        }
    }
    if (g_C584 == -1)
        g_C584 = 6;
    if (g_C586 == -1)
        g_C586 = 6;
    if (g_C584 != g_BD8C)
        g_C43E = g_C584;
    if (g_C43E == -1)
        g_C43E = 6;
    if (g_C586 == g_BD8C) {
        g_C436 = g_C586;
        g_C434 = g_C584;
    } else {
        g_C436 = g_C584;
        g_C434 = g_C586;
    }
    for (i = 0; i < g_C588; i++) {
        g_922A[i].f_44 = 0;
        g_922A[i].f_46 = 0;
        g_922A[i].f_48 = 0;
        g_922A[i].f_4A = 0;
        g_922A[i].f_4C = 0;
        g_922A[i].f_50 = 0;
        g_922A[i].f_4E = 0;
        g_922A[i].f_52 = 0;
        g_922A[i].f_54 = 0;
        g_922A[i].f_58 = 0;
        g_922A[i].f_5A = 0;
        g_922A[i].f_5C = 0;
        g_922A[i].f_5E = 0;
        g_922A[i].f_60 = 0;
        g_922A[i].f_62 = 0;
        if (g_9284 == 1 && ((signed char *)&g_01B4[g_9EC2[g_922A[i].f_30].f_05])[-4] > 0
            && (g_922A[i].f_16 & 2) && (g_922A[i].f_16 & 8) == 0)
            g_922A[i].f_34 = 3;
    }
    FUN_87823(g_C586);
    FUN_87823(g_C584);
    if (g_9EF8[g_C586].f_24 == 0xD6)
        g_9EF8[g_C586].f_1E = 0;
    else
        g_9EF8[g_C586].f_1E = g_9EF8[g_C586].f_28;
    if (g_C584 != 6) {
        if (g_9EF8[g_C584].f_24 == 0xD6)
            g_9EF8[g_C584].f_1E = 0;
        else
            g_9EF8[g_C584].f_1E = g_9EF8[g_C584].f_28;
    } else
        g_9EF8[g_C584].f_1E = 0;
    return n;
}
int far FUN_762FB(int battle_unit_idx)
{
    int r = 0;

    if (g_922A[battle_unit_idx].f_16 & 8) r = 1;
    if (g_922A[battle_unit_idx].f_22 & 0x1000) r = 0;
    if (g_922A[battle_unit_idx].f_22 & 0x40) r = 0;
    return r;
}
int far FUN_76350(int battle_unit_idx, int unused_arg)
{
    unsigned long f;
    int r = 0;

    f = g_922A[battle_unit_idx].f_3A | g_9EC2[g_922A[battle_unit_idx].f_30].f_18
        | g_922A[battle_unit_idx].f_2C;
    if (f & 0x10000L) r = 1;
    if (f & 0x20000L) r = 1;
    if (g_01B4[g_9EC2[g_922A[battle_unit_idx].f_30].f_05].f_00 & 8) r = 1;
    if (g_922A[battle_unit_idx].f_16 & 8) r = 1;
    if (g_922A[battle_unit_idx].f_22 & 0x1000) r = 0;
    if (g_922A[battle_unit_idx].f_22 & 0x40) r = 0;
    return r;
}
int far FUN_7645F(int attacker_idx, int defender_idx)
{
    int attacker_flying, defender_flying;
    int result = 0;

    attacker_flying = FUN_76350(attacker_idx, 1);
    defender_flying = FUN_76350(defender_idx, 1);
    if (attacker_flying == 1)
        result = 1;
    else if (defender_flying == 1) {
        if (g_922A[attacker_idx].f_02 > 0)
            result = 1;
        else
            result = 0;
    } else
        result = 1;
    return result;
}
int far FUN_764C5(int arg)
{
    int result;

    if (g_BD9E == 1)
        FUN_2467B(g_C41A);
    FUN_07CC2(g_9D20);
    result = FUN_9EC30(arg);
    FUN_07CF0(g_9D20);
    return result;
}
void far FUN_76505(void)
{
    g_C432 = 0;
    FUN_7A80A(g_BD8C);
    FUN_6D3EE();
}
void far FUN_7651F(int count, int *ids)
{
    int j, found, n;
    char buf[6];
    int len;
    int list[9][2];
    int i;

    if (count > 0) {
        for (i = 0; i < 9; i++)
            list[i][1] = 0;
        n = 0;
        for (i = 0; i < count; i++) {
            found = 0;
            for (j = 0; j < n; j++) {
                if (list[j][0] == ids[i]) {
                    list[j][1] = list[j][1] + 1;
                    found = 1;
                }
            }
            if (found == 0) {
                list[n][0] = ids[i];
                list[n][1] = list[n][1] + 1;
                n++;
            }
        }
        FUN_06637(g_C7FC, "While fleeing you lost: ");
        found = 0;
        for (i = 0; i < n; i++) {
            FUN_62B5C(&found, n, g_C7FC);
            FUN_05CD0(list[i][1], buf, 10);
            FUN_065FE(g_C7FC, buf);
            FUN_065FE(g_C7FC, " ");
            FUN_065FE(g_C7FC, g_01B4[list[i][0] - 1].f_0C);
            if (list[i][1] == 1) {
                if (list[i][0] == 8 || list[i][0] == 0x1B)
                    continue;
                len = FUN_06699(g_C7FC) - 1;
                if (g_C7FC[len] == 's')
                    g_C7FC[len] = 0;
            }
        }
        FUN_065FE(g_C7FC, ".");
    } else
        FUN_06637(g_C7FC, g_56CC);
}





