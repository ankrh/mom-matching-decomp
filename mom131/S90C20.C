/*
 * FUN_90C20: scans the 6x40 grid wizard_records f_264 and appends to out[g_C926++] each selected cell's
 *            record number (i*40+j+1), negated for kind 2, choosing cells by mode 0/1/2.
 * FUN_90D4E: appends to out[g_C926++] the record numbers row*40+j+1 (j = 0..39) whose
 *            spell_data f_18 is not 1.
 * FUN_90DA1: for each of the g_C926 entries of g_C910, tallies into g_C916..g_C920 the
 *            spell_data f_16 (if spell_book_ordering is 1) or f_17 value (0..5) of its abs record.
 * FUN_90E8B: sets up the unit list: fills g_C910 with FUN_90C20, the limit g_C90A, tallies kinds,
 *            allocates and clears spell_book_pages pages of per units, packs them (and for per 4 two extras).
 * FUN_91158: sets wizard_records[p].f_56 from FUN_9801A, clamps f_2B*f_26/100 - FUN_966A2 + f_25C
 *            to 0..f_28, and returns FUN_9807C(p, arg, 0) divided by it (999 if it is 0).
 * FUN_9122D: builds the unit list for column p into spell_book_pages pages of 6, with limit g_C90A, and
 *            returns 1 if some listed unit is within the limit and allowed (or p's f_41 > 0).
 * FUN_917E0: draws up to six rows of rec.f_10 units (rec.f_1C of them): a bar of value/g_C90A
 *            segments, the unit's name and its value; blanks the unused rows.
 * FUN_91CB6: like FUN_917E0 for column p: a bar of f_1A (p < 19) or FUN_9807C value against
 *            g_C90A (p <= 19) or a FUN_84EAD/wizard_records[0].f_25C limit (p > 19), none for some unit kinds.
 * FUN_921A7: draws at (x, y) the g_946E picture, g_9454[11]/[10] if more records lie before or
 *            after g_C924, then records spell_book_pages[g_C924] and [g_C924 + 1] with FUN_917E0.
 * FUN_923B5: like FUN_921A7 but draws the two records with FUN_91CB6 for column p in g_CA34.
 * FUN_92548: animates in four frames the spell_book_pages record pages turning forward (dir 1) or back,
 *            drawing records with FUN_917E0 (mode 0) or FUN_91CB6 for column p and a page edge.
 * FUN_92D88: packs the count g_C910 units whose f_16 (spell_book_ordering 1) or f_17 is kind (-1: any) into
 *            spell_book_pages records of up to per units titled name, setting g_C924 to wizard_records[0].f_52's slot.
 * FUN_92F8D: packs each nonzero g_C916..g_C920 kind tally with FUN_92D88 in a spell_book_ordering-dependent
 *            order and title, then pads g_C914 to an even count with an empty record.
 */
#include "MOM.H"
struct Spell_Book_Page *spell_book_pages;
int g_C8FC;
int g_C8FE[6];
int g_C90A;
int *g_C90C;
int g_C90E;
int far *g_C910;
int g_C914;
int g_C916;
int g_C918;
int g_C91A;
int g_C91C;
int g_C91E;
int g_C920;

void far FUN_90C20(int mode, int far *out)
{
    register int i;
    register int j;
    register int kind;
    int n;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 40; j++) {
            kind = 0;
            n = i * 40 + j + 1;
            switch (mode) {
            case 0:
                if (wizard_records[0].spell_status[i][j] == 2 && spell_data[n].eligibility > -1 && spell_data[n].eligibility != 5)
                    kind = 1;
                break;
            case 1:
                if (wizard_records[0].spell_status[i][j] == 2 && spell_data[n].eligibility != 1 && spell_data[n].eligibility != 5)
                    kind = 1;
                break;
            case 2:
                if (wizard_records[0].spell_status[i][j] > 0) {
                    if (wizard_records[0].spell_status[i][j] == 2)
                        kind = 1;
                    else
                        kind = 2;
                }
                break;
            }
            if (kind > 0) {
                if (kind == 1)
                    out[g_C926] = n;
                else
                    out[g_C926] = -n;
                g_C926++;
            }
        }
    }
}

void far FUN_90D4E(int far *out, int row)
{
    register int j;
    register int n;
    int i;
    int kind;

    i = row;
    for (j = 0; j < 40; j++) {
        kind = 0;
        n = i * 40 + j + 1;
        if (spell_data[n].eligibility != 1) {
            out[g_C926] = n;
            g_C926++;
        }
    }
}

void far FUN_90DA1(void)
{
    register int i;

    if (spell_book_ordering == 1) {
        for (i = 0; i < g_C926; i++) {
            switch (spell_data[abs(g_C910[i])].section) {
            case 1:
                g_C920++;
                break;
            case 0:
                g_C91E++;
                break;
            case 3:
                g_C91C++;
                break;
            case 2:
                g_C918++;
                break;
            case 4:
                g_C91A++;
                break;
            case 5:
                g_C916++;
                break;
            default:
                break;
            }
        }
    } else {
        for (i = 0; i < g_C926; i++) {
            switch (spell_data[abs(g_C910[i])].realm) {
            case 5:
                g_C920++;
                break;
            case 2:
                g_C91E++;
                break;
            case 4:
                g_C91C++;
                break;
            case 3:
                g_C918++;
                break;
            case 0:
                g_C91A++;
                break;
            case 1:
                g_C916++;
                break;
            }
        }
    }
}

void far FUN_90E8B(int mode, int per)
{
    register int i;
    register int n;
    int base;
    int count;
    int j;
    int extra;

    n = per;
    g_C910 = FUN_07F20(FUN_07D1E(g_998E, 0xD));
    g_C90C = FUN_07AD2(0xC);
    g_C91C = 0;
    g_C91E = 0;
    g_C920 = 0;
    g_C918 = 0;
    g_C91A = 0;
    g_C916 = 0;
    g_C926 = 0;
    g_C914 = 0;
    FUN_95E3B();
    FUN_96F84(&count, &count, &base, 0);
    for (i = 0; i < 6; i++) {
        count = FUN_972A8(0, i * 40 + 1);
        g_C90C[i] = base + (int)((long)base * count / 100L);
    }
    wizard_records[0].skill = FUN_9801A(0);
    g_C90E = wizard_records[0].mana_percent * wizard_records[0].power / 100 - FUN_966A2(0);
    extra = FUN_BDED6(0);
    if (g_C90E + wizard_records[0].mana > wizard_records[0].skill + extra)
        g_C90A = wizard_records[0].skill + extra;
    else if (g_C90E + wizard_records[0].mana > 0)
        g_C90A = g_C90E + wizard_records[0].mana;
    else
        g_C90A = 0;
    FUN_90C20(mode, g_C910);
    FUN_90DA1();
    count = (g_C91C + n - 1) / n;
    count += (g_C91E + n - 1) / n;
    count += (g_C920 + n - 1) / n;
    count += (g_C918 + n - 1) / n;
    count += (g_C91A + n - 1) / n;
    count += (g_C916 + n - 1) / n;
    spell_book_pages = FUN_07B09((count + 3) * 30);
    for (i = 0; i < count + 3; i++) {
        spell_book_pages[i].num_spells = 0;
        strcpy(spell_book_pages[i].title, "");
        for (j = 0; j < n; j++)
            spell_book_pages[i].spells[j] = 0;
    }
    FUN_92F8D(n);
    if (n == 4) {
        g_9448 = g_C914;
        j = 0;
        for (i = 0; i < 4; i++) {
            if (wizard_records[0].research_spells[i] > 0)
                g_C910[i - j] = wizard_records[0].research_spells[i];
            else
                j++;
        }
        FUN_92D88(4 - j, -1, "Research", n);
        j = 0;
        for (i = 0; i < 4; i++) {
            if (wizard_records[0].research_spells[i + 4] > 0)
                g_C910[i - j] = wizard_records[0].research_spells[i + 4];
            else
                j++;
        }
        FUN_92D88(4 - j, -1, "Spells", n);
    }
}
int far FUN_91158(int p, int arg)
{
    register int i;
    register int d;
    int total;
    int net;

    i = p;
    wizard_records[i].skill = FUN_9801A(i);
    net = wizard_records[i].mana_percent * wizard_records[i].power / 100 - FUN_966A2(i);
    if (net + wizard_records[i].mana > wizard_records[i].skill)
        d = wizard_records[i].skill;
    else if (net + wizard_records[i].mana > 0)
        d = net + wizard_records[i].mana;
    else
        d = 0;
    total = FUN_9807C(i, arg, 0);
    if (d == 0)
        return 999;
    else
        return total / d;
}

int far FUN_9122D(int p)
{
    register int i;
    register int n;
    int j;
    int result;
    int k;
    int found;
    int val;

    FUN_07AAB();
    FUN_07CC2(g_998E);
    g_C910 = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 0xD));
    g_C91C = 0;
    g_C91E = 0;
    g_C920 = 0;
    g_C918 = 0;
    g_C91A = 0;
    g_C916 = 0;
    g_C926 = 0;
    g_C914 = 0;
    if (p > 0x13) {
        n = FUN_84EAD(0);
        g_C90A = wizard_records[0].combat_skill_left;
        if ((int)(wizard_records[0].mana * 10L / n) < g_C90A)
            g_C90A = (int)(wizard_records[0].mana * 10L / n);
    } else {
        g_C90A = battle_units[p].mana;
    }
    if (p < 0x14) {
        if (battle_units[p].immunities & 0x6000) {
            FUN_90D4E(g_C910, battle_units[p].race - 16);
        } else {
            FUN_90C20(1, g_C910);
            n = unit_list[battle_units[p].unit_idx].unit_type;
            for (i = 0; i < 4; i++) {
                found = 0;
                if (hero_stats[0][n].spells[i] <= 0) {
                    break;
                } else {
                    for (k = 0; k < g_C926; k++) {
                        if (hero_stats[0][n].spells[i] == g_C910[k])
                            found = 1;
                    }
                    if (found == 0) {
                        g_C910[g_C926] = hero_stats[0][n].spells[i];
                        g_C926++;
                    }
                }
            }
            if (battle_units[p].charges > 0) {
                n = unit_list[battle_units[p].unit_idx].hero_idx;
                val = item_list[wizard_records[battle_units[p].owner].heroes[n].items[0]].spell;
                if (val > 0) {
                    found = 0;
                    for (k = 0; k < g_C926; k++) {
                        if (g_C910[k] == val)
                            found = 1;
                    }
                    if (found == 0) {
                        g_C910[g_C926] = val;
                        g_C926++;
                    }
                }
            }
        }
    } else {
        FUN_90C20(1, g_C910);
    }
    result = 0;
    if (p > 0x13) {
        for (i = 0; i < g_C926; i++) {
            if (FUN_9807C(p - 20, abs(g_C910[i]), 1) <= g_C90A &&
                (spell_data[abs(g_C910[i])].type != 0 || g_C520 != 6 ||
                 (unit_types[spell_data[abs(g_C910[i])].f_20.w].movement_flags & 8) != 0 ||
                 (unit_types[spell_data[abs(g_C910[i])].f_20.w].abilities & 0x800)) &&
                (g_C910[i] != 11 || g_C520 != 6))
                result = 1;
        }
    } else if (battle_units[p].charges > 0) {
        result = 1;
    } else {
        for (i = 0; i < g_C926; i++) {
            if (spell_data[abs(g_C910[i])].cost <= g_C90A &&
                (spell_data[abs(g_C910[i])].type != 0 || g_C520 != 6 ||
                 (unit_types[spell_data[abs(g_C910[i])].f_20.w].movement_flags & 8) != 0 ||
                 (unit_types[spell_data[abs(g_C910[i])].f_20.w].abilities & 0x800)) &&
                (g_C910[i] != 11 || g_C520 != 6))
                result = 1;
        }
    }
    FUN_90DA1();
    n = (g_C91C + 5) / 6;
    n += (g_C91E + 5) / 6;
    n += (g_C920 + 5) / 6;
    n += (g_C918 + 5) / 6;
    n += (g_C91A + 5) / 6;
    n += (g_C916 + 5) / 6;
    spell_book_pages = (struct Spell_Book_Page *)combat_path_from_cells;
    for (i = 0; i < n + 3; i++) {
        spell_book_pages[i].num_spells = 0;
        strcpy(spell_book_pages[i].title, "");
        for (j = 0; j < 6; j++)
            spell_book_pages[i].spells[j] = 0;
    }
    FUN_92F8D(6);
    FUN_07CF0(g_998E);
    if (g_944C > g_C914)
        g_944C = g_C914 - 2;
    return result;
}
void far FUN_917E0(struct Spell_Book_Page rec, int color)
{
    register int i;
    register int j;
    char marks[5];
    int unit;
    int val;
    int limit;
    int bars;
    int w;
    char num[10];
    char name[20];

    FUN_13BBB(g_9452, color);
    for (i = 0; i < 6; i++) {
        if (rec.num_spells > i) {
            marks[0] = 0xB8;
            for (j = 1; j < 5; j++)
                marks[j] = 0xBB;
            FUN_0C6BD(1, marks);
            unit = rec.spells[i];
            val = abs(unit) == wizard_records[0].casting_spell ? wizard_records[0].casting_cost_left : FUN_9807C(0, abs(unit), 0);
            if (g_C90A == 0)
                bars = 40;
            else
                bars = val / g_C90A;
            if (bars > 40)
                bars = 40;
            if (bars < 1) {
                bars = 1;
                limit = wizard_records[0].skill_left > wizard_records[0].mana ? wizard_records[0].mana : wizard_records[0].skill_left;
                if (limit >= val) {
                    if (spell_data[abs(unit)].type == 11) {
                        w = FUN_0E26A("Special");
                        FUN_15896(9, i * 22 + 7, w + 12, i * 22 + 12, color);
                        FUN_0D8F9(9, i * 22 + 7, "Special", color);
                    } else {
                        w = FUN_0E26A("Instant");
                        FUN_15896(9, i * 22 + 7, w + 12, i * 22 + 12, color);
                        FUN_0D8F9(9, i * 22 + 7, "Instant", color);
                    }
                }
                FUN_15896(0, i * 22 + 7, 8, i * 22 + 12, color);
                FUN_15438(1, i * 22 + 7, color, g_C8FE[spell_data[abs(unit)].realm]);
            } else {
                if (bars < 20) {
                    FUN_15896(0, i * 22 + 7, bars * 6 + 3, i * 22 + 12, color);
                } else {
                    FUN_15896(0, i * 22 + 7, 0x79, i * 22 + 12, color);
                    FUN_15896(0, i * 22 + 13, (bars - 20) * 6 + 3, i * 22 + 19, color);
                }
                for (j = 0; j < bars; j++) {
                    if (j < 20)
                        FUN_15438(j * 6 + 1, i * 22 + 7, color,
                                  g_C8FE[spell_data[abs(unit)].realm]);
                    else
                        FUN_15438(j % 20 * 6 + 1, i * 22 + 13, color,
                                  g_C8FE[spell_data[abs(unit)].realm]);
                }
            }
            if (abs(unit) == wizard_records[0].casting_spell) {
                for (j = 0; j < 5; j++)
                    marks[j] = 0xC6;
            } else {
                marks[0] = 0xB8;
                for (j = 1; j < 5; j++)
                    marks[j] = 0xBB;
            }
            FUN_0C6BD(1, marks);
            FUN_08211(name, 0, &spell_data[abs(unit)]);
            w = FUN_0E26A(name);
            FUN_15896(0, i * 22, w + 3, i * 22 + 5, color);
            FUN_0D8F9(0, i * 22, name, color);
            val = abs(unit) == wizard_records[0].casting_spell ? wizard_records[0].casting_cost_left : FUN_9807C(0, abs(unit), 0);
            if (val < 0)
                val = 0;
            if (val == 0 && spell_data[abs(unit)].type == 11)
                strcpy(num, "?");
            else
                itoa(val, num, 10);
            strcat(num, " MP");
            w = FUN_0E26A(num);
            FUN_15896(0x76 - w, i * 22, 0x79, i * 22 + 5, color);
            FUN_0DCCC(0x79, i * 22, num, color);
        } else {
            FUN_15896(0, i * 22, 0x79, i * 22 + 17, color);
        }
    }
}

void far FUN_91CB6(struct Spell_Book_Page rec, int color, int p)
{
    register int i;
    register int j;
    char marks[5];
    int unit;
    int val;
    int bars;
    int w;
    char num[10];
    char name[20];

    FUN_13BBB(g_9452, color);
    for (i = 0; i < 6; i++) {
        if (rec.num_spells > i) {
            unit = rec.spells[i];
            val = p < 0x13 ? spell_data[abs(unit)].cost : FUN_9807C(0, abs(unit), 1);
            if (val == 0) {
                bars = 40;
            } else {
                if (p > 0x13) {
                    bars = FUN_84EAD(0);
                    w = wizard_records[0].combat_skill_left;
                    if ((int)(wizard_records[0].mana * 10L / bars) < w)
                        w = (int)(wizard_records[0].mana * 10L / bars);
                    if (val > w)
                        bars = 0;
                    else
                        bars = w / val;
                } else {
                    if (val > g_C90A)
                        bars = 0;
                    else
                        bars = g_C90A / val;
                    if (battle_units[p].charges > 0 &&
                        item_list[wizard_records[0].heroes[unit_list[battle_units[p].unit_idx].hero_idx].items[0]].spell == unit) {
                        bars = battle_units[p].charges;
                        val = 0x56CE;
                    }
                }
                if (spell_data[abs(unit)].type == 2 || abs(unit) == 3) {
                    if (g_C586 == 0 || combat_target_type != 1)
                        bars = 0;
                }
                if (spell_data[abs(unit)].type == 0 && g_C520 == 6 &&
                    (unit_types[spell_data[abs(unit)].f_20.w].movement_flags & 8) == 0 &&
                    !(unit_types[spell_data[abs(unit)].f_20.w].abilities & 0x800))
                    bars = 0;
                if (unit == 11 && g_C520 == 6)
                    bars = 0;
            }
            if (bars > 40)
                bars = 40;
            if (bars < 1) {
                for (j = 0; j < 5; j++)
                    marks[j] = 0x1A;
            } else {
                if (bars < 20) {
                    FUN_15896(0, i * 22 + 7, bars * 6 + 3, i * 22 + 12, color);
                } else {
                    FUN_15896(0, i * 22 + 7, 0x79, i * 22 + 12, color);
                    FUN_15896(0, i * 22 + 13, (bars - 20) * 6 + 3, i * 22 + 19, color);
                }
                for (j = 0; j < bars; j++) {
                    if (j < 20)
                        FUN_15438(j * 6 + 1, i * 22 + 7, color,
                                  g_C8FE[spell_data[abs(unit)].realm]);
                    else
                        FUN_15438(j % 20 * 6 + 1, i * 22 + 13, color,
                                  g_C8FE[spell_data[abs(unit)].realm]);
                }
                marks[0] = 0xB8;
                for (j = 1; j < 5; j++)
                    marks[j] = 0xBB;
            }
            FUN_0C6BD(1, marks);
            FUN_08211(name, 0, &spell_data[abs(unit)]);
            w = FUN_0E26A(name);
            FUN_15896(0, i * 22, w + 3, i * 22 + 5, color);
            FUN_0D8F9(0, i * 22, name, color);
            if (val == 0) {
                strcpy(num, "?");
            } else if (val == 0x56CE) {
                strcpy(num, "Item");
            } else {
                itoa(val, num, 10);
                strcat(num, " MP");
            }
            w = FUN_0E26A(num);
            FUN_15896(0x76 - w, i * 22, 0x79, i * 22 + 5, color);
            FUN_0DCCC(0x78, i * 22, num, color);
        } else {
            FUN_15896(0, i * 22, 0x79, i * 22 + 17, color);
        }
    }
}

void far FUN_921A7(int px, int y)
{
    register int i;
    register int x;
    char marks[5];
    int color;

    x = px;
    FUN_07CC2(g_998E);
    color = ((int (far *)(int, int))FUN_07E1C)(g_998E, 0x41A);
    for (i = 0; i < 6; i++) {
        g_C8FE[i] = ((int (far *)(int, int))FUN_07E1C)(g_998E, 4);
        FUN_13BBB(g_9454[i], g_C8FE[i]);
    }
    FUN_0F4D3(0xC6, 0x29, 0x21, 0x1D, 0x30, 0x2B, 0x2B, 3);
    FUN_13913(x, y, g_946E);
    if (g_C922 == 1) {
        if (g_C924 != 0)
            FUN_13913(x + 0xD, y + 4, g_9454[11]);
        if (g_C924 != g_C914 && g_C914 - 2 > g_C924)
            FUN_13913(x + 0x102, y + 4, g_9454[10]);
    }
    FUN_917E0(spell_book_pages[g_C924], color);
    FUN_152D2(x + 0x10, y + 0x15, color);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0x46, y + 6, spell_book_pages[g_C924].title);
    FUN_13BBB(g_9452, color);
    FUN_917E0(spell_book_pages[g_C924 + 1], color);
    FUN_152D2(x + 0x94, y + 0x15, color);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0xD0, y + 6, spell_book_pages[g_C924 + 1].title);
    FUN_07CF0(g_998E);
}

void far FUN_923B5(int px, int y, int p)
{
    register int i;
    register int x;
    char marks[5];

    x = px;
    FUN_13913(x, y, g_946E);
    if (g_C922 == 1) {
        if (g_C924 != 0)
            FUN_13913(x + 0xD, y + 4, g_9454[11]);
        if (g_C924 != g_C914 && g_C914 - 2 > g_C924)
            FUN_13913(x + 0x102, y + 4, g_9454[10]);
    }
    FUN_91CB6(spell_book_pages[g_C924], g_CA34, p);
    FUN_152D2(x + 0x10, y + 0x15, g_CA34);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0x46, y + 6, spell_book_pages[g_C924].title);
    FUN_13BBB(g_9452, g_CA34);
    FUN_91CB6(spell_book_pages[g_C924 + 1], g_CA34, p);
    FUN_152D2(x + 0x94, y + 0x15, g_CA34);
    marks[0] = 0x35;
    for (i = 1; i < 5; i++)
        marks[i] = 0x2E;
    FUN_0C6BD(4, marks);
    FUN_0CA11(x + 0xD0, y + 6, spell_book_pages[g_C924 + 1].title);
}

void far FUN_92548(int dir, int mode, int p)
{
    register int color2;
    register int n;
    int color;
    int k;
    int j;
    char marks[5];
    int x;
    int y;
    int pos[4];

    x = 0x10;
    y = 0xA;
    pos[0] = pos[3] = 0x55;
    pos[1] = pos[2] = 0x37;
    FUN_22515();
    FUN_15BC0("book", 0);
    if (mode == 0)
        FUN_4A5D0();
    FUN_07CC2(g_998E);
    color = ((int (far *)(int, int))FUN_07E1C)(g_998E, 0x410);
    color2 = ((int (far *)(int, int))FUN_07E1C)(g_998E, 0x578);
    for (k = 0; k < 6; k++) {
        g_C8FE[k] = ((int (far *)(int, int))FUN_07E1C)(g_998E, 4);
        FUN_13BBB(g_9454[k], g_C8FE[k]);
    }
    FUN_0F4D3(0xC6, 0x27, 0x1F, 0x19, 0x32, 0x2E, 0x2F, 3);
    for (k = 0; k < 4; k++) {
        FUN_1278A();
        FUN_1295D();
        if (dir == 1)
            n = g_C924;
        else
            n = g_C924 - 2;
        if (n != 0 && g_C922 == 1)
            FUN_13913(x + 0xD, y + 4, g_9454[11]);
        if (mode == 0)
            FUN_917E0(spell_book_pages[n], color);
        else
            FUN_91CB6(spell_book_pages[n], color, p);
        FUN_152D2(x + 0x10, y + 0x15, color);
        marks[0] = 0x35;
        for (j = 1; j < 5; j++)
            marks[j] = 0x2E;
        FUN_0C6BD(4, marks);
        FUN_0CA11(x + 0x46, y + 6, spell_book_pages[n].title);
        n = dir == 1 ? g_C924 + 3 : g_C924 + 1;
        if (n < g_C914 && g_C922 == 1)
            FUN_13913(x + 0x102, y + 4, g_9454[10]);
        if (mode == 0)
            FUN_917E0(spell_book_pages[n], color);
        else
            FUN_91CB6(spell_book_pages[n], color, p);
        FUN_152D2(x + 0x94, y + 0x15, color);
        marks[0] = 0x35;
        for (j = 1; j < 5; j++)
            marks[j] = 0x2E;
        FUN_0C6BD(4, marks);
        if (spell_data[spell_book_pages[n - 1].spells[0]].section != spell_data[spell_book_pages[n].spells[0]].section)
            FUN_0CA11(x + 0xD0, y + 6, spell_book_pages[n].title);
        if (dir == 0)
            FUN_15F2C(3 - k);
        FUN_15C35();
        if (k < 2) {
            if (dir == 1)
                n = g_C924 + 1;
            else
                n = g_C924;
        } else {
            n = dir == 1 ? g_C924 + 2 : g_C924 - 1;
        }
        if (mode == 0)
            FUN_917E0(spell_book_pages[n], color);
        else
            FUN_91CB6(spell_book_pages[n], color, p);
        FUN_13176(0x7A, 0xAF, color2);
        FUN_15438(0, 0x30, color2, color);
        marks[0] = 0x35;
        for (j = 1; j < 5; j++)
            marks[j] = 0x2E;
        FUN_0C6BD(4, marks);
        if (abs(n - g_C924) == 2 ||
            spell_data[spell_book_pages[n - 1].spells[0]].section != spell_data[spell_book_pages[n].spells[0]].section)
            FUN_0DD03(0x3E, 0x1E, spell_book_pages[n].title, color2);
        FUN_15AE7(color2, pos[k], 100);
        if ((dir == 1 && k == 0) || (dir == 0 && k == 3)) {
            FUN_131FA(0, 0, 3, -4, color2);
            FUN_131FA(4, -5, 9, -10, color2);
            FUN_131FA(0xA, -0xB, 0x15, -0x10, color2);
            FUN_131FA(0x16, -0x10, 0x20, -0x13, color2);
            FUN_131FA(0x21, -0x13, 0x28, -0x13, color2);
            FUN_131FA(0x29, -0x12, 0x3E, -0xD, color2);
            FUN_131FA(0x3F, -0xC, 0x65, 5, color2);
            FUN_1530B(x + 0x94, y - 0x1C, color2);
        }
        if ((dir == 1 && k == 1) || (dir == 0 && k == 2)) {
            FUN_131FA(0, 0, 5, -8, color2);
            FUN_131FA(6, -0xB, 0x10, -0x15, color2);
            FUN_131FA(0x11, -0x16, 0x1A, -0x1B, color2);
            FUN_131FA(0x1B, -0x1B, 0x26, -0x1D, color2);
            FUN_131FA(0x27, -0x1D, 0x31, -0x1B, color2);
            FUN_131FA(0x32, -0x1A, 0x3D, -0x15, color2);
            FUN_131FA(0x3E, -0x14, 0x46, -0xC, color2);
            FUN_1530B(x + 0x94, y - 0x1E, color2);
        }
        if ((dir == 1 && k == 2) || (dir == 0 && k == 1)) {
            FUN_131FA(0, -0x10, 9, -0x19, color2);
            FUN_131FA(0xA, -0x19, 0x11, -0x1D, color2);
            FUN_131FA(0x12, -0x1D, 0x1D, -0x20, color2);
            FUN_131FA(0x1E, -0x21, 0x28, -0x1E, color2);
            FUN_131FA(0x29, -0x1D, 0x34, -0x19, color2);
            FUN_131FA(0x35, -0x18, 0x3F, -0xE, color2);
            FUN_131FA(0x40, -0xC, 0x46, 0, color2);
            FUN_1530B(x + 0x47, y - 0x1C, color2);
        }
        if ((dir == 1 && k == 3) || (dir == 0 && k == 0)) {
            FUN_131FA(0, 0, 0x1F, -0x10, color2);
            FUN_131FA(0x20, -0x10, 0x2F, -0x16, color2);
            FUN_131FA(0x30, -0x16, 0x44, -0x1B, color2);
            FUN_131FA(0x45, -0x1B, 0x52, -0x17, color2);
            FUN_131FA(0x53, -0x17, 0x5C, -0x12, color2);
            FUN_131FA(0x5D, -0x12, 0x65, -0xA, color2);
            FUN_1530B(x + 0x23, y - 0x16, color2);
        }
        FUN_06DC3();
    }
    FUN_07CF0(g_998E);
    if (mode == 0)
        FUN_224B9(FUN_B072F, 2);
    else
        FUN_224B9(FUN_831AD, 2);
}

void far FUN_92D88(int count, int kind, char *name, int per)
{
    int i;
    int k;
    int sel;

    k = 0;
    strcpy(spell_book_pages[g_C914].title, name);
    for (i = 0; count > 0; i++) {
        sel = 0;
        if (spell_book_ordering == 1) {
            if (spell_data[abs(g_C910[i])].section == kind || kind == -1)
                sel = 1;
        } else {
            if (spell_data[abs(g_C910[i])].realm == kind || kind == -1)
                sel = 1;
        }
        if (sel == 1) {
            k++;
            if (per + 1 == k) {
                spell_book_pages[g_C914].num_spells = per;
                k = 1;
                g_C914++;
                if (g_C914 % 2 == 1) {
                    if (spell_book_ordering == 1) {
                        if (spell_data[spell_book_pages[g_C914 - 1].spells[0]].section != kind)
                            strcpy(spell_book_pages[g_C914].title, name);
                    } else {
                        if (spell_data[spell_book_pages[g_C914 - 1].spells[0]].realm != kind)
                            strcpy(spell_book_pages[g_C914].title, name);
                    }
                } else {
                    strcpy(spell_book_pages[g_C914].title, name);
                }
            }
            count--;
            if (per != 4 && abs(g_C910[i]) == wizard_records[0].casting_spell)
                g_C924 = k;
            spell_book_pages[g_C914].spells[k - 1] = g_C910[i];
        }
    }
    spell_book_pages[g_C914].num_spells = k;
    g_C914++;
}

void far FUN_92F8D(register int per)
{
    if (spell_book_ordering == 1) {
        if (g_C920 > 0)
            FUN_92D88(g_C920, 1, "Summoning", per);
        if (g_C91E > 0)
            FUN_92D88(g_C91E, 0, "Special Spells", per);
        if (g_C91C > 0)
            FUN_92D88(g_C91C, 3, "City Spells", per);
        if (g_C918 > 0)
            FUN_92D88(g_C918, 2, "Enchantment", per);
        if (g_C91A > 0)
            FUN_92D88(g_C91A, 4, "Unit Spells", per);
        if (g_C916 > 0)
            FUN_92D88(g_C916, 5, "Combat Spells", per);
    } else {
        if (g_C920 > 0)
            FUN_92D88(g_C920, 5, "Arcane", per);
        if (g_C91E > 0)
            FUN_92D88(g_C91E, 2, "Chaos", per);
        if (g_C91C > 0)
            FUN_92D88(g_C91C, 4, "Death", per);
        if (g_C918 > 0)
            FUN_92D88(g_C918, 3, "Life", per);
        if (g_C91A > 0)
            FUN_92D88(g_C91A, 0, "Nature", per);
        if (g_C916 > 0)
            FUN_92D88(g_C916, 1, "Sorcery", per);
    }
    if (g_C914 % 2 == 1) {
        spell_book_pages[g_C914].num_spells = 0;
        g_C914++;
    }
}


