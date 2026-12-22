/*
 * Load_Battle_Unit_From_Unit_Type: fills a battle unit record with a unit type's own stats, without bonuses or penalties (the build screen's unit view).
 * FUN_6A2A4: allocates buffers text_buf and unit_abilities and a block from screen_space in unit_item_picture_buf.
 * FUN_6A2D5: loads a figure from its numbered FIGURES LBX file into unit_figure_picture.
 * Get_Unit_Enchantment_Names: copies the names of a unit's enchantments and Chaos Channels abilities into a list and stores the count.
 * FUN_6A454: draws a unit's figures at positions in its formation, applying its colors and effects.
 * Get_Figure_Position: gets the x/y offset at which one figure of a unit with 1-8 figures is drawn.
 * FUN_6A7C0: asks whether to turn off a unit's spell flag, warning if units would die, and on yes clears it and kills those units; returns 1 if the unit's f_03 is -1.
 * Toggle_Unit_Enchantment: turns a unit's enchantment on if off, off if on.
 * FUN_6ABAE: checks a unit's stack for units whose type has f_14 > 0 and the Unit_Has_Wind_Walking/Items_Give_Wind_Walking tests, and calls FUN_45A73 on the unit or on stack members past the f_14 total that pass the Unit_Can_Cross_Water/51DB8/51BBC/51E11 tests.
 * FUN_6AEA4: if a unit passes the Unit_Has_Wind_Walking/Items_Give_Wind_Walking tests, Square_Is_Sailable and has type f_14 of 0 or less, and no other unit in its (never-filled) local list passes those tests, lists into out the list members that fail all of Unit_Is_Flying/51E11/51C9B/51DB8 and stores the count; returns 0 for a unit with no owner.
 */
#include "MOM.H"
/* Fills a battle unit record with a unit type's own stats, without bonuses or penalties, for
   the city's build screen to show a unit it can build. */
void far Load_Battle_Unit_From_Unit_Type(int unit_type, struct Battle_Unit far *record)
{
    /* A battle unit's first 0x24 bytes take the unit type's stats from melee on. */
    Far_Copy(record, &unit_types[unit_type].melee, 0x24);
    record->front_figure_damage = 0;
    record->weapon_quality = 0;
    record->melee_bonus = 0;
    record->range_bonus = 0;
    record->defense_bonus = 0;
    record->resistance_bonus = 0;
    record->hit_points_bonus = 0;
    record->melee_penalty = 0;
    record->range_penalty = 0;
    record->defense_penalty = 0;
    record->resistance_penalty = 0;
    record->poison_strength = unit_types[unit_type].ability_strength;
}

void far FUN_6A2A4(void)
{
    text_buf = FUN_07AD2(100);
    unit_abilities = FUN_07B09(0x5F0);
    unit_item_picture_buf = FUN_07E1C(screen_space, 30);
}

void far FUN_6A2D5(int p1, int p2)
{
    int item;
    char number[6];
    char name[20];
    register int index;
    if (p2 == 1)
        index = p1;
    else
        index = unit_list[p1].unit_type;
    itoa(index / 15 + 1, number, 10);
    strcpy(name, "FIGURE");
    if (index / 15 + 1 < 10)
        strcat(name, "S");
    strcat(name, number);
    strcat(name, ".LBX");
    item = (index % 15) * 8 + 2;
    unit_figure_picture = FUN_08283(name, item, screen_space);
}

/* Copies into names the names of a unit's enchantments, then of its Chaos Channels abilities,
   and stores how many in count. */
void far Get_Unit_Enchantment_Names(int unit, char **names, int *count)
{
    long enchantments;
    signed char mutations;
    register int i, n;
    enchantments = unit_list[unit].enchantments;
    n = 0;
    for (i = 0; i < 32; i++) {
        if (enchantments & unit_enchantment_table[i].flag) {
            strcpy(names[n], unit_enchantment_table[i].name);
            n++;
        }
    }
    mutations = unit_list[unit].mutations;
    for (i = 0; i < 3; i++) {
        if (mutations & chaos_channel_abilities[i].flag) {
            strcpy(names[n], chaos_channel_abilities[i].name);
            n++;
        }
    }
    *count = n;
}

void far FUN_6A454(int p1, int p2, int p3, int p4)
{
    int n, count, unused, type, owner, color, x, y;
    register int unit, i;
    unit = p3;
    if (p4 == 0) {
        type = unit;
        count = unit_types[type].figures;
        color = wizard_records[human_player].banner;
    } else {
        type = unit_list[unit].unit_type;
        count = battle_unit->figures;
        owner = unit_list[unit].owner;
        color = wizard_records[owner].banner;
        if (spell_data[111].f_20.w == type)
            count = 1;
    }
    unused = count - 1;
    for (n = 0; n < count; n++) {
        FUN_13D2C(unit_figure_picture, 2);
        FUN_13BBB(unit_figure_picture, unit_picture_buf);
        for (i = 0; i < 5; i++)
            Replace_Bitmap_Color(unit_picture_buf, i + 0xD6, banner_colors[color][i]);
        if (p4 != 0) {
            if (Unit_Has_Invisibility(unit) == 1)
                FUN_1387D(unit_picture_buf, 0xE9);
            FUN_49568(unit);
        } else if (unit_types[type].abilities & 0x40)
            FUN_1387D(unit_picture_buf, 0xE9);
        Set_Bitmap_Remap_Flag(unit_picture_buf);
        Get_Figure_Position(count, n, &x, &y);
        FUN_152D2(p1 + x, p2 + y, unit_picture_buf);
    }
    Step_Unit_Glow();
}

/* Gets where one figure (0 first) of a unit of 1-8 figures is drawn, as an x/y offset from
   the unit's picture position, into x_out and y_out. */
void far Get_Figure_Position(int figures, int figure, int *x_out, int *y_out)
{
    int x;
    int y;
    switch (figures) {
    case 1:
        x = 1; y = 8;
        break;
    case 2:
        if (figure == 0) x = -8; else x = 8;
        y = 9;
        break;
    case 3:
        if (figure == 0) { x = 0; y = 4; }
        else {
            if (figure == 1) x = -7; else x = 8;
            y = 10;
        }
        break;
    case 4:
        if (figure == 0) { x = 1; y = 3; }
        else if (figure == 1) { x = -9; y = 8; }
        else if (figure == 2) { x = 11; y = 8; }
        else { x = 1; y = 13; }
        break;
    case 5:
        if (figure == 0) { x = 1; y = 3; }
        else if (figure == 1) { x = -9; y = 8; }
        else if (figure == 2) { x = 1; y = 8; }
        else if (figure == 3) { x = 9; y = 8; }
        else { x = 1; y = 14; }
        break;
    case 6:
        if (figure == 0) { x = 1; y = 3; }
        else if (figure == 1) { x = 4; y = 7; }
        else if (figure == 2) { x = -10; y = 8; }
        else if (figure == 3) { x = 10; y = 10; }
        else if (figure == 4) { x = -3; y = 11; }
        else { x = 1; y = 15; }
        break;
    case 7:
        if (figure == 0) { x = 1; y = 3; }
        else if (figure == 1) { x = 6; y = 6; }
        else if (figure == 2) { x = -9; y = 8; }
        else if (figure == 3) { x = 1; y = 8; }
        else if (figure == 4) { x = 10; y = 8; }
        else if (figure == 5) { x = -3; y = 11; }
        else { x = 1; y = 14; }
        break;
    case 8:
        if (figure == 0) { x = 1; y = 3; }
        else if (figure == 1) { x = 6; y = 6; }
        else if (figure == 2) { x = -2; y = 7; }
        else if (figure == 3) { x = -10; y = 8; }
        else if (figure == 4) { x = 10; y = 8; }
        else if (figure == 5) { x = 3; y = 9; }
        else if (figure == 6) { x = -5; y = 11; }
        else { x = 1; y = 14; }
        break;
    }
    *x_out = x;
    *y_out = y;
}

int far FUN_6A7C0(int unit, long flag, char *msg)
{
    int found;
    int warn;
    int count;
    int ok;
    int other;
    int self;
    int others;
    int list[9];
    register int i;
    found = -1;
    for (i = 0; i < 32; i++) {
        if (unit_enchantment_table[i].flag == flag) {
            found = i;
            break;
        }
    }
    if (found == -1)
        return 0;
    strcpy(msg, "Do you wish to turn off the \002");
    strcat(msg, unit_enchantment_table[found].name);
    strcat(msg, "\001 spell?");
    warn = 0;
    others = 0;
    if ((flag & 0x20000L) || (flag & 0x100L) || (flag & 0x10000L)) {
        ok = Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
            ok = 0;
        if (ok == 1) {
            List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane, unit_list[unit].owner, &count, list);
            for (i = 0; i < count; i++) {
                if (list[i] != unit) {
                    if (unit_types[unit_list[list[i]].unit_type].transport_capacity > 0)
                        ok = 0;
                }
            }
        }
        if (ok == 1) {
            self = 0;
            if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1)
                self = 1;
            other = 0;
            for (i = 0; i < count; i++) {
                if (list[i] != unit) {
                    if (Unit_Has_Wind_Walking(list[i]) == 1 || Items_Give_Wind_Walking(list[i]) == 1)
                        other = 1;
                }
            }
            if (other == 0) {
                warn = 1;
                if (flag & 0x20000L) {
                    if (Unit_Can_Cross_Water(unit) == 1 || Items_Give_Water_Walking(unit) == 1 || self == 1)
                        warn = 0;
                }
                if (flag & 0x100L) {
                    if (Unit_Is_Flying(unit) == 1 || Items_Give_Flight(unit) == 1 || self == 1)
                        warn = 0;
                }
                if (flag & 0x10000L)
                    others = 1;
            }
        }
    }
    if (warn == 1) {
        if (others == 0)
            strcat(msg, "  This unit will die if the spell is removed!");
        else
            strcat(msg, "  This unit and other units will die if the spell is removed!");
    }
    if (FUN_CF300(msg) == 1) {
        Toggle_Unit_Enchantment(unit, flag);
        if (warn == 1) {
            if (others == 0) {
                FUN_45A73(unit);
            } else {
                for (i = 0; i < count; i++) {
                    if (Unit_Is_Flying(list[i]) != 1 && Items_Give_Flight(list[i]) != 1 && Unit_Can_Cross_Water(list[i]) != 1 && Items_Give_Water_Walking(list[i]) != 1)
                        FUN_45A73(list[i]);
                }
            }
            FUN_45130();
        }
    }
    if (unit_list[unit].owner == -1)
        return 1;
    return 0;
}

/* Turns a unit's enchantment (its bit in unit_list enchantments) on if off, off if on. */
void far Toggle_Unit_Enchantment(int unit, long enchantment)
{
    /* written out, not ^=, which compiles to other bytes */
    unit_list[unit].enchantments = unit_list[unit].enchantments ^ enchantment;
}

void far FUN_6ABAE(int unit)
{
    int doit;
    int count;
    int ok;
    int others;
    int self;
    int unused;
    int total;
    int n;
    int units[9];
    int i;

    doit = 0;
    unused = 0;
    ok = Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) ok = 0;
    if (ok == 1) {
        List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane, unit_list[unit].owner, &count, units);
        total = 0;
        for (i = 0; i < count; i++) {
            if (units[i] != unit && unit_types[unit_list[units[i]].unit_type].transport_capacity > 0) {
                ok = 0;
                total += unit_types[unit_list[units[i]].unit_type].transport_capacity;
            }
        }
    }
    if (ok == 1) {
        self = 0;
        if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1) self = 1;
        others = 0;
        for (i = 0; i < count; i++) {
            if (units[i] != unit && (Unit_Has_Wind_Walking(units[i]) == 1 || Items_Give_Wind_Walking(units[i]) == 1)) others = 1;
        }
        if (others == 0 && self == 0) {
            doit = 1;
            if (Unit_Can_Cross_Water(unit) == 1 || Items_Give_Water_Walking(unit) == 1 || Unit_Is_Flying(unit) == 1 || Items_Give_Flight(unit) == 1) doit = 0;
        }
        if (total > 0) {
            n = 0;
            for (i = 0; i < count; i++) {
                if (unit_list[units[i]].unit_type <= 0x22 || unit_types[unit_list[units[i]].unit_type].transport_capacity > 0) continue;
                if (n > total && (Unit_Can_Cross_Water(units[i]) == 1 || Items_Give_Water_Walking(units[i]) == 1 || Unit_Is_Flying(units[i]) == 1 || Items_Give_Flight(units[i]) == 1)) FUN_45A73(units[i]);
                n++;
            }
        }
    }
    if (doit == 1) FUN_45A73(unit);
}

int far FUN_6AEA4(int unit, int *count_out, int *out)
{
    int count;
    int ok;
    int other;
    int self;
    int doit;
    int n;
    int list[9];
    register int i;

    n = 0;
    *count_out = 0;
    if (unit_list[unit].owner == -1)
        return 0;
    doit = 0;
    if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1) {
        ok = Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
            ok = 0;
        if (ok == 1) {
            self = 0;
            if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1)
                self = 1;
            other = 0;
            for (i = 0; i < count; i++) {
                if (list[i] != unit) {
                    if (Unit_Has_Wind_Walking(list[i]) == 1 || Items_Give_Wind_Walking(list[i]) == 1)
                        other = 1;
                }
            }
            if (other == 0 && self == 1)
                doit = 1;
        }
    }
    if (doit == 1) {
        for (i = 0; i < count; i++) {
            if (Unit_Is_Flying(list[i]) != 1 && Items_Give_Flight(list[i]) != 1 && Unit_Can_Cross_Water(list[i]) != 1 && Items_Give_Water_Walking(list[i]) != 1) {
                out[n] = list[i];
                n++;
            }
        }
    }
    *count_out = n;
}

