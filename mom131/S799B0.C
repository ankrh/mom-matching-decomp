/* FUN_799B0: loads the panel's pictures and entries, centres the panel, then redraws it with
   FUN_79C5B until FUN_1DCC9's field is the one FUN_1FC38 returns, and releases them.
   FUN_79C5B: draws the panel sized by g_C7C4 and g_C7C0, the two players' names over their
   columns, and each combat_effects entry's picture and text, recording its hit box in help_regions.
   FUN_79F7B: for two players (g_C43E, g_BD8C), fills combat_effects entries for each of four
   per-player counts that is positive, then sets g_C7C0 to the larger player's entry count.
   FUN_7A10C: clears combat_effects's 14 entries, fills them from game state, pads to even, count in g_C7C4.
   FUN_7A36B: returns how many entries FUN_79F7B and FUN_7A10C would fill, before padding.
   FUN_7A46B: sets g_C7C2 to the f_2D of the first magic_nodes record (of 30) whose f_02 is g_C47C
   and that has an f_05/f_19 pair equal to g_C480/g_C47E, or to -1 if none does.
   FUN_7A50E: unless battle_units[unit].f_34 is set, draws the unit's figure picture (from its f_0E
   table) and its f_0D figures at the FUN_D808B positions for its f_13.
   FUN_7A80A: picks the owner's next unit with FUN_7A8C7 (setting g_C51E if none, else clearing
   g_C406), then makes g_C582 the first unit owned by g_C586 if g_C582 is not g_C436's.
   FUN_7A8C7: passes to FUN_6D18C the owner's live unit nearest unit g_C582 by FUN_10A48, preferring
   ones whose f_54 is not 5 (else clearing every f_54 of 5); returns 1 if there is none.
   FUN_7AAAE: calls FUN_1E9D3, then passes FUN_CF622 the message "You are unable to throw spells at this time." for 2 or "You may only cast once per turn." for 1.
   FUN_7AAD8: tries up to 600 random squares for one whose g_C524 entry is -1 and moves the unit
   there with FUN_6CC78, then sets its f_54 to 4 and its f_07 to 0.
   FUN_7AB77: loads g_998E's tables (battle_units, g_C89E/9A/96, a cleared combat_wide_enchantments) and pictures into
   g_C4FE, g_C42x, g_C5A8, g_C7AA, combat_stat_icons and g_C550, then allocates buffers with FUN_7AF70.
   FUN_7AF70: allocates the buffers g_D148, combat_path_costs, combat_path_from_cells, combat_path_x, combat_path_y, combat_mouse_region, g_C524's 22
   rows and text_buf with FUN_07AD2 and FUN_07B09.
   FUN_7AFEE: if g_C438 is 1, asks with FUN_CF89D (naming the unit's unit_types entry) whether to run
   FUN_831CB for g_BD8C + 20 (clearing g_C438 on 2) or for the unit, else runs it for the unit;
   reports a 0 result with FUN_7AAAE(2), then calls FUN_F2840. */
#include "MOM.H"
int g_C7AA[3];
int g_C7B0;
int g_C7B2;
signed char g_C7B4;
signed char g_C7B5;
signed char g_C7B6;
int g_C7B8;
int g_C7BA;
int g_C7BC;
int g_C7BE;
int g_C7C0;
int g_C7C2;
int g_C7C4;
int g_C7C6;
struct Combat_Effect *combat_effects[14];
int g_C7E4;
int g_C7E6;
char g_5852[6] = "COMPIX";
char g_5858[1] = {0};
char g_5859[2] = {27, 0};
char g_585B[8] = " Spells";
char g_5863[8] = "Crusade";
char g_586B[10] = "Holy Arms";
char g_5875[14] = "Charm Of Life";
char g_5883[15] = "Zombie Mastery";
char g_5892[21] = "Dispells Non-Sorcery";
char g_58A7[19] = "Dispells Non-Chaos";
char g_58BA[20] = "Dispells Non-Nature";
char g_58CE[18] = "Sorcery Node Aura";
char g_58E0[17] = "Nature Node Aura";
char g_58F1[16] = "Chaos Node Aura";

void far FUN_799B0(void)
{
    int done;
    int key;
    int field;
    register int i;
    register int height;

    g_C7B6 = combat_map->structure;
    g_C7B5 = combat_map->city_enchantments[6];
    g_C7B4 = combat_map->city_enchantments[0x15];
    FUN_1E9D3();
    FUN_22515();
    FUN_224B9(FUN_79C5B, 1);
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_127E3();
    FUN_1291A();
    text_buf = FUN_07AD2(0x50);
    for (i = 0; i < 14; i++) {
        combat_effects[i] = FUN_07B09(0x1E);
    }
    FUN_07CC2(g_9D20);
    FUN_07CC2(g_998E);
    FUN_07E1C(g_998E, 0x3DE);
    g_C7BA = FUN_08283(g_5852, 0x38, g_9D20);
    g_C7BC = FUN_08283(g_5852, 0x39, g_9D20);
    g_C7B8 = FUN_08283(g_5852, 0x3B, g_9D20);
    for (i = 0; i < 14; i++) {
        (&g_C58C)[i] = FUN_08283(g_5852, i + 0x2A, g_9D20);
    }
    g_C7BE = FUN_08283(g_5852, 0x3A, g_998E);
    FUN_79F7B();
    g_C7E6 = 0x32;
    g_C7E4 = 0xA;
    if (g_C7C4 > 0) {
        height = g_C7C4 / 2 * 19 + 9;
    } else {
        height = 4;
    }
    if (g_C7C0 > 0) {
        height = g_C7E4 + g_C7C0 * 20 + height + 0x15;
    } else {
        height = g_C7E4 + g_C7C0 * 20 + height;
    }
    g_C7E4 = 100 - height / 2;
    height = g_C7E4 + height;
    FUN_1A147();
    for (i = 0; i < 20; i++) {
        help_regions[i].help_entry = -1;
        help_regions[i].x1 = 0;
        help_regions[i].y1 = 0;
        help_regions[i].x2 = 0;
        help_regions[i].y2 = 0;
    }
    FUN_1A130(help_regions, 20);
    done = 0;
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        field = FUN_1DCC9(0, 0, 0x13F, 0xC7, g_5859, -1);
        key = FUN_1FC38();
        if (key == field) {
            done = -1;
        }
        if (done == 0) {
            FUN_1295D();
            FUN_79C5B();
            FUN_06DC3();
            FUN_0726C(1);
        }
    }
    FUN_07CF0(g_998E);
    FUN_07CF0(g_9D20);
    FUN_1E9D3();
    FUN_22515();
    g_9C8E = 3;
    FUN_1A147();
}
void far FUN_79C5B(void)
{
    int bottom;
    int x;
    int y;
    int row;
    char str[4];
    int second;
    register int i;
    register int top;

    FUN_1278A();
    if (g_C7C4 > 0) {
        top = g_C7C4 / 2 * 19 + 9;
    } else {
        top = 4;
    }
    top = g_C7E4 + top;
    FUN_0B250(0, 0, 0x13F, top);
    FUN_13A01(g_C7E6, g_C7E4, g_C7BE);
    FUN_0B2A7();
    if (g_C7C0 > 0) {
        bottom = g_C7C0 * 20 + top + 0x15;
    } else {
        bottom = g_C7C0 * 20 + top;
    }
    FUN_0B250(0, 0, 0x13F, bottom);
    FUN_13A01(g_C7E6, top, g_C7BC);
    if (g_C7C0 > 0) {
        FUN_0B2A7();
    } else {
        FUN_0B250(0, bottom, 0x13F, 0xC7);
        bottom -= 2;
    }
    FUN_13A01(g_C7E6, bottom, g_C7BA);
    FUN_0B2A7();
    str[0] = 0xFA;
    str[1] = 0xB1;
    FUN_0C62F(0xFE);
    FUN_0C6BD(2, str);
    FUN_0C54E(2, 0xF, 0, 0);
    FUN_0C662(2);
    if (g_C7C0 > 0) {
        if (g_C7C4 > 0) {
            row = g_C7C4 / 2 * 19 + 0xF;
        } else {
            row = 0xB;
        }
        if (g_C43E < 5) {
            strcpy(text_buf, wizard_records[g_C43E].name);
            strcat(text_buf, g_585B);
            FUN_0CA11(g_C7E6 + 0x36, g_C7E4 + row, text_buf);
        }
        strcpy(text_buf, wizard_records[g_C436].name);
        strcat(text_buf, g_585B);
        FUN_0CA11(g_C7E6 + 0xAA, g_C7E4 + row, text_buf);
    }
    if (g_C7C4 > 0) {
        row = 0xA;
    } else {
        row = 0x1A;
    }
    second = 0;
    for (i = 0; i < g_C7C4 + g_C7C0 * 2; i++) {
        if (i >= g_C7C4 && g_C7C4 > 0 && second == 0) {
            second = 1;
            row = 0x1F;
        }
        x = g_C7E6 + i % 2 * 0x70 + 0xB;
        y = g_C7E4 + row + i / 2 * 19;
        FUN_13913(x - 1, y - 1, g_C7B8);
        if (combat_effects[i]->picture == -1) {
            continue;
        }
        FUN_13913(x, y, combat_effects[i]->picture);
        FUN_0CC63(x + 0x14, y + 5, combat_effects[i]->name);
        help_regions[i].help_entry = combat_effects[i]->help_entry;
        help_regions[i].x1 = x;
        help_regions[i].y1 = y;
        help_regions[i].x2 = x + 100;
        help_regions[i].y2 = y + 0xF;
    }
}
void far FUN_79F7B(void)
{
    int pass;
    int first;
    register int slot;
    register int player;

    FUN_7A10C();
    g_C7C6 = 0;
    slot = g_C7C4;
    first = 0;
    player = g_C43E;
    for (pass = 0; pass < 2; pass++) {
        if (player < 5) {
            if (wizard_records[player].enchantments[17] > 0) {
                combat_effects[slot]->picture = g_C58C;
                combat_effects[slot]->help_entry = 0x26E;
                strcpy(combat_effects[slot]->name, g_5863);
                g_C7C6++;
                slot += 2;
            }
            if (wizard_records[player].enchantments[19] > 0) {
                combat_effects[slot]->picture = g_C58E;
                combat_effects[slot]->help_entry = 0x26F;
                strcpy(combat_effects[slot]->name, g_586B);
                g_C7C6++;
                slot += 2;
            }
            if (wizard_records[player].enchantments[21] > 0) {
                combat_effects[slot]->picture = g_C592;
                combat_effects[slot]->help_entry = 0x270;
                strcpy(combat_effects[slot]->name, g_5875);
                g_C7C6++;
                slot += 2;
            }
            if (wizard_records[player].enchantments[2] > 0) {
                combat_effects[slot]->picture = g_C59E;
                combat_effects[slot]->help_entry = 0x271;
                strcpy(combat_effects[slot]->name, g_5883);
                g_C7C6++;
                slot += 2;
            }
        }
        player = g_BD8C;
        slot = g_C7C4 + 1;
        if (pass == 0) {
            first = g_C7C6;
        }
    }
    g_C7C0 = (g_C7C6 - first > first) ? g_C7C6 - first : first;
}

void far FUN_7A10C(void)
{
    int n;
    int i;

    for (i = 0; i < 14; i++) {
        combat_effects[i]->picture = -1;
    }
    n = 0;
    switch (g_C7B6) {
    case 9:
        combat_effects[n]->picture = g_C5A4;
        combat_effects[n]->help_entry = 0x264;
        strcpy(combat_effects[n]->name, g_5892);
        n++;
        break;
    case 10:
        combat_effects[n]->picture = g_C596;
        combat_effects[n]->help_entry = 0x265;
        strcpy(combat_effects[n]->name, g_58A7);
        n++;
        break;
    case 11:
        combat_effects[n]->picture = g_C5A0;
        combat_effects[n]->help_entry = 0x266;
        strcpy(combat_effects[n]->name, g_58BA);
        n++;
        break;
    }
    switch (g_C7C2) {
    case 0:
        combat_effects[n]->picture = g_C5A6;
        combat_effects[n]->help_entry = 0x267;
        strcpy(combat_effects[n]->name, g_58CE);
        n++;
        break;
    case 1:
        combat_effects[n]->picture = g_C5A2;
        combat_effects[n]->help_entry = 0x269;
        strcpy(combat_effects[n]->name, g_58E0);
        n++;
        break;
    case 2:
        combat_effects[n]->picture = g_C598;
        combat_effects[n]->help_entry = 0x268;
        strcpy(combat_effects[n]->name, g_58F1);
        n++;
        break;
    }
    if (combat_target_type == 1) {
        if (g_C7B5 > 0) {
            combat_effects[n]->picture = g_C59C;
            combat_effects[n]->help_entry = 0x26A;
            strcpy(combat_effects[n]->name, "Cloud Of Darkness");
            n++;
        }
        if (g_C7B4 > 0) {
            combat_effects[n]->picture = g_C590;
            combat_effects[n]->help_entry = 0x26B;
            strcpy(combat_effects[n]->name, "Holy Light");
            n++;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[10] > 0) {
            combat_effects[n]->picture = g_C594;
            combat_effects[n]->help_entry = 0x26C;
            strcpy(combat_effects[n]->name, "Chaos Surge");
            n++;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[0] > 0) {
            combat_effects[n]->picture = g_C59A;
            combat_effects[n]->help_entry = 0x26D;
            strcpy(combat_effects[n]->name, "Eternal Night");
            n++;
            break;
        }
    }
    if (n % 2) {
        combat_effects[n]->picture = -1;
        n++;
    }
    g_C7C4 = n;
}

int far FUN_7A36B(void)
{
    int n;
    int player;
    int i;

    n = 0;
    player = g_C43E;
    for (i = 0; i < 2; i++) {
        if (player < 5) {
            if (wizard_records[player].enchantments[17] > 0) {
                n++;
            }
            if (wizard_records[player].enchantments[19] > 0) {
                n++;
            }
            if (wizard_records[player].enchantments[21] > 0) {
                n++;
            }
            if (wizard_records[player].enchantments[2] > 0) {
                n++;
            }
        }
        player = g_BD8C;
    }
    switch (combat_map->structure) {
    case 9:
        n++;
        break;
    case 10:
        n++;
        break;
    case 11:
        n++;
        break;
    }
    switch (g_C7C2) {
    case 0:
        n++;
        break;
    case 1:
        n++;
        break;
    case 2:
        n++;
        break;
    }
    if (combat_target_type == 1) {
        if (combat_map->city_enchantments[6] > 0) {
            n++;
        }
        if (combat_map->city_enchantments[0x15] > 0) {
            n++;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[10] > 0) {
            n++;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[0] > 0) {
            n++;
            break;
        }
    }
    return n;
}

void far FUN_7A46B(void)
{
    int i;
    int j;
    int found;

    found = -1;
    for (i = 0; i < 30 && found == -1; i++) {
        if (magic_nodes[i].plane == g_C47C) {
            for (j = 0; j < magic_nodes[i].power && found == -1; j++) {
                if (magic_nodes[i].aura_x[j] == g_C480 && magic_nodes[i].aura_y[j] == g_C47E) {
                    found = magic_nodes[i].type;
                }
            }
        }
    }
    g_C7C2 = found;
}

void far FUN_7A50E(int unit)
{
    int count;
    int frames;
    int x;
    int y;
    int f35;
    int f50;
    int f60;
    int f0E;
    int mode;
    int x1;
    int y1;
    int x2;
    int y2;
    int far *table;
    int handle;
    int offset;
    int i;
    int dir;

    g_C7B2 = ((int (far *)(int, int))FUN_07E1C)(g_9D20, 0x7C);
    if (battle_units[unit].status != 0) {
        return;
    }
    FUN_13176(0x2F, 0x2A, g_C7B2);
    count = battle_units[unit].figures;
    frames = battle_units[unit].max_figures;
    if (unit_list[battle_units[unit].unit_idx].unit_type == spell_data[111].f_20.w) {
        count = 1;
        frames = 1;
    }
    FUN_7B9EA(unit);
    FUN_7C12F(unit);
    FUN_7BE3B(unit);
    f0E = battle_units[unit].figure_pictures_idx;
    f35 = battle_units[unit].owner;
    f50 = battle_units[unit].enchantment_outline;
    f60 = battle_units[unit].picture_effect;
    if (battle_units[unit].always_animated == 1) {
        mode = g_7096;
    } else if (battle_units[unit].moving == 1) {
        mode = (battle_units[unit].f_62 == 1) ? g_7096 : g_7094;
    } else {
        mode = 1;
    }
    x1 = battle_units[unit].x;
    y1 = battle_units[unit].y;
    x2 = battle_units[unit].facing_x;
    y2 = battle_units[unit].facing_y;
    if (x1 > x2) {
        if (y1 > y2) {
            dir = 0;
        } else if (y1 < y2) {
            dir = 6;
        } else {
            dir = 7;
        }
    } else if (x1 < x2) {
        if (y1 > y2) {
            dir = 2;
        } else if (y1 < y2) {
            dir = 4;
        } else {
            dir = 3;
        }
    } else {
        if (y1 > y2) {
            dir = 1;
        } else if (y1 < y2) {
            dir = 5;
        } else {
            dir = 2;
        }
    }
    FUN_D84F1(f0E);
    if ((f0E & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += f0E * 0x38;
    handle = FUN_07D1E(g_760C + offset, 2);
    table = FUN_07F20(handle);
    dir = 7;
    FUN_13D2C(table[dir], mode);
    FUN_13BBB(table[dir], g_998C);
    FUN_7B8A0(f35);
    FUN_7BD5E(f50);
    FUN_7B90E(f60);
    for (i = 0; i < count; i++) {
        FUN_D808B(frames, i, &x, &y);
        FUN_15438(x, y - 4, g_C7B2, g_998C);
    }
}

void far FUN_7A80A(int owner)
{
    int result;
    register int i;
    register int done;

    result = 0;
    done = 0;
    while (done == 0) {
        result = FUN_7A8C7(owner);
        if (result == 1) {
            g_C51E = 1;
        } else {
            g_C406 = 0;
        }
        done = 1;
    }
    if (g_9444 == 0) {
        if (battle_units[g_C582].moves > 0 && battle_units[g_C582].owner == g_C436) {
            g_C406 = 0;
        }
    } else {
    }
    if (battle_units[g_C582].owner != g_C436) {
        for (i = 0; i < g_C588; i++) {
            if (battle_units[i].owner == g_C586) {
                g_C582 = i;
                break;
            }
        }
    }
}
int far FUN_7A8C7(int owner)
{
    int done;
    int result;
    int dist;
    int next;
    int best5;
    int best5Unit;
    int best;
    int bestUnit;
    int count;
    int unused;
    int seen;
    int x;
    int y;
    register int i;
    register int unit;

    x = battle_units[g_C582].x;
    y = battle_units[g_C582].y;
    count = 0;
    for (i = 0; i < g_C588; i++) {
        if (battle_units[i].status == 0 && battle_units[i].owner == owner) {
            count++;
        }
    }
    best5 = 1000;
    best5Unit = -1;
    best = 1000;
    bestUnit = -1;
    unused = -1;
    result = 0;
    done = 0;
    next = 0;
    seen = 0;
    while (done == 0) {
        unit = next;
        if (battle_units[unit].status == 0 && battle_units[unit].owner == owner) {
            if (battle_units[unit].moves > 0) {
                dist = FUN_10A48(x, y, battle_units[unit].x, battle_units[unit].y, 0x3C);
                switch (battle_units[unit].action) {
                case 5:
                    if (best5 > dist) {
                        best5 = dist;
                        best5Unit = unit;
                    }
                    break;
                default:
                    if (best > dist) {
                        best = dist;
                        bestUnit = unit;
                    }
                    break;
                }
            }
            seen++;
        }
        next++;
        if (seen == count) {
            if (bestUnit == -1) {
                if (best5Unit == -1) {
                    done = 1;
                    result = 1;
                } else {
                    FUN_6D18C(best5Unit);
                    done = 1;
                    for (i = 0; i < g_C588; i++) {
                        if (battle_units[i].action == 5) {
                            battle_units[i].action = 0;
                        }
                    }
                }
            } else {
                done = 1;
                FUN_6D18C(bestUnit);
            }
        }
    }
    return result;
}

void far FUN_7AAAE(int which)
{
    FUN_1E9D3();
    switch (which) {
    case 2:
        FUN_CF622("You are unable to throw spells at this time.");
        break;
    case 1:
        FUN_CF622("You may only cast once per turn.");
        break;
    }
}

void far FUN_7AAD8(int unitArg)
{
    int foundX;
    int foundY;
    int y;
    int x;
    int found;
    register int unit;
    register int i;

    unit = unitArg;
    found = 0;
    for (i = 0; i < 600 && found == 0; i++) {
        x = FUN_0FFA8(0x15) - 1;
        y = FUN_0FFA8(0x16) - 1;
        if (g_C524[y][x] == -1) {
            foundX = x;
            foundY = y;
            found = 1;
        }
    }
    if (found == 1) {
        FUN_6CC78(unit, foundX, foundY);
    }
    battle_units[unit].action = 4;
    battle_units[unit].moves = 0;
}

void far FUN_7AB77(void)
{
    register int i;

    battle_units = (struct Battle_Unit far *)FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 0xF9));
    g_C89E = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 6));
    g_C89A = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 6));
    g_C896 = FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 6));
    g_C580 = FUN_08283(g_5852, 1, g_998E);
    g_C57E = FUN_08283(g_5852, 2, g_998E);
    g_C57C = FUN_08283(g_5852, 3, g_998E);
    g_C57A = FUN_08283(g_5852, 4, g_998E);
    g_C576 = FUN_08283(g_5852, 0x14, g_998E);
    g_C578 = FUN_08283(g_5852, 0x15, g_998E);
    combat_wide_enchantments = (signed char far *)FUN_07F20(((int (far *)(int, int))FUN_07E1C)(g_998E, 3));
    for (i = 0; i < 30; i++) {
        combat_wide_enchantments[i] = 0;
    }
    g_C4FE[0] = FUN_08283(g_5852, 5, g_998E);
    g_C4FE[1] = FUN_08283(g_5852, 6, g_998E);
    g_C4FE[2] = FUN_08283(g_5852, 7, g_998E);
    g_C4FE[3] = FUN_08283(g_5852, 8, g_998E);
    g_C4FE[4] = FUN_08283(g_5852, 9, g_998E);
    g_C4FE[5] = FUN_08283(g_5852, 0xA, g_998E);
    g_C4FE[6] = FUN_08283(g_5852, 0xB, g_998E);
    g_C4FE[7] = FUN_08283(g_5852, 0xC, g_998E);
    g_C4FE[8] = FUN_08283(g_5852, 0xD, g_998E);
    g_C4FE[9] = FUN_08283(g_5852, 0xE, g_998E);
    g_C4FE[10] = FUN_08283(g_5852, 0xF, g_998E);
    g_C4FE[11] = FUN_08283(g_5852, 0x29, g_998E);
    g_C4FE[12] = FUN_08283(g_5852, 0x3C, g_998E);
    g_C4FE[13] = FUN_08283(g_5852, 0x4F, g_998E);
    g_C4FE[14] = FUN_08283(g_5852, 0x50, g_998E);
    g_C422 = FUN_08283(g_5852, 0x16, g_998E);
    g_C42E = FUN_08283(g_5852, 0x17, g_998E);
    g_C42C = FUN_08283(g_5852, 0x18, g_998E);
    g_C42A = FUN_08283(g_5852, 0x1C, g_998E);
    g_C428 = FUN_08283(g_5852, 0x1A, g_998E);
    g_C424 = FUN_08283(g_5852, 0x19, g_998E);
    g_C426 = FUN_08283(g_5852, 0x1B, g_998E);
    for (i = 0; i < 9; i++) {
        g_C5A8[i] = FUN_08283(g_5852, i + 0x1D, g_998E);
    }
    for (i = 0; i < 3; i++) {
        g_C7AA[i] = FUN_08283(g_5852, i + 0x26, g_998E);
    }
    for (i = 0; i < 18; i++) {
        combat_stat_icons[i] = FUN_08283(g_5852, i + 0x3D, g_998E);
    }
    g_C7B0 = FUN_08283(g_5852, 0x12, g_998E);
    FUN_07CC2(g_998E);
    for (i = 0; i < 18; i++) {
        g_C550[i] = ((int (far *)(int, int))FUN_07E1C)(g_998E, 0x37);
    }
    FUN_07CF0(g_998E);
    FUN_7AF70();
}
void far FUN_7AF70(void)
{
    register int i;

    g_D148 = FUN_07AD2(0x1F8);
    combat_path_costs = FUN_07B09(0x1F8);
    combat_path_from_cells = FUN_07B09(0x3F0);
    combat_path_x = FUN_07B09(0x3C);
    combat_path_y = FUN_07B09(0x3C);
    combat_mouse_region = FUN_07B09(0xC);
    for (i = 0; i < 22; i++) {
        g_C524[i] = FUN_07B09(0x15);
    }
    text_buf = FUN_07B09(0x14);
}
void far FUN_7AFEE(int unit)
{
    int choice;
    char *list[4];
    register int result;

    if (g_C438 == 1) {
        list[0] = wizard_records[0].name;
        list[1] = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].name;
        list[2] = "Cancel";
        list[3] = g_5858;
        FUN_1E9D3();
        choice = FUN_CF89D(3, list, 0, "Who Will Cast");
        switch (choice) {
        case 0:
            result = ((int (far *)(int, int, int, int))FUN_831CB)(g_BD8C + 0x14, g_C480, g_C47E, g_C47C);
            switch (result) {
            case 2:
                g_C438 = 0;
                break;
            }
            break;
        case 1:
            result = ((int (far *)(int, int, int, int))FUN_831CB)(unit, g_C480, g_C47E, g_C47C);
            break;
        default:
            result = 1;
        }
    } else {
        result = ((int (far *)(int, int, int, int))FUN_831CB)(unit, g_C480, g_C47E, g_C47C);
    }
    if (result == 0) {
        FUN_7AAAE(2);
    }
    FUN_F2840();
}


