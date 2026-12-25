/*
 * A unit's figures as the unit view shows them, the names of its enchantments and turning one off, and
 * the units that drown when a Wind Walking unit no longer carries them.
 */
#include "GLOBALS.H"
/* Fills a battle unit record with a unit type's own stats, without bonuses or penalties, for
   the city's build screen to show a unit it can build. */
void far Load_Battle_Unit_From_Unit_Type(int unit_type, struct Battle_Unit far *record)
{
    /* A battle unit's first 0x22 bytes take the unit type's stats from melee on; the copy's last
       2 bytes lie past the record (the next unit type's name) and fill combat_spells, which
       Load_Battle_Unit clears and this does not. */
    Far_Copy(record, (void far *)&unit_types[unit_type].melee, sizeof(struct Unit_Type));
    record->front_figure_damage = 0;
    record->weapon_quality = QUALITY_NORMAL;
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

/* Allocates the unit view's buffers: its text, its list of abilities and, from screen_space,
   the bitmap a hero's items are drawn in. */
void far Allocate_Unit_View_Buffers(void)
{
    text_buf = Near_Allocate_First(100);
    unit_abilities = Near_Allocate_Next(sizeof(struct Ability_List));
    unit_item_picture_buf = Allocate_Next_Space_Block(screen_space, 30);
}

/* Loads a unit's figure picture (direction 2) into unit_figure_picture, for the unit view, the
   city and build screens and the hire screen to draw; with is_unit_type 1, unit_or_type is a
   unit type, else a unit. */
void far Load_Unit_Figure_Picture(int unit_or_type, int is_unit_type)
{
    int entry;
    char file_number[6];
    char file_name[20];
    int unit_type;

    if (is_unit_type == 1)
        unit_type = unit_or_type;
    else
        unit_type = unit_list[unit_or_type].unit_type;
    /* FIGURES1.LBX to FIGURES9.LBX, then FIGURE10.LBX on, each holding 15 unit types of 8
       directions */
    itoa(unit_type / 15 + 1, file_number, 10);
    strcpy(file_name, "FIGURE");
    if (unit_type / 15 + 1 < 10)
        strcat(file_name, "S");
    strcat(file_name, file_number);
    strcat(file_name, ".LBX");
    entry = (unit_type % 15) * 8 + 2;
    unit_figure_picture = Append_LBX_Entry_To_Space(file_name, entry, screen_space);
}

/* Copies into names the names of a unit's enchantments, then of its Chaos Channels abilities,
   and stores how many in count, for the Army List to show under the unit's name. */
void far Get_Unit_Enchantment_Names(int unit, char **names, int *count)
{
    long enchantments;
    signed char mutations;
    int i, num_names;

    enchantments = unit_list[unit].enchantments;
    num_names = 0;
    for (i = 0; i < NUM_UNIT_ENCHANTMENTS; i++) {
        if (enchantments & unit_enchantment_table[i].flag) {
            strcpy(names[num_names], unit_enchantment_table[i].name);
            num_names++;
        }
    }
    mutations = unit_list[unit].mutations;
    for (i = 0; i < NUM_CHAOS_CHANNEL_ABILITIES; i++) {
        if (mutations & chaos_channel_abilities[i].flag) {
            strcpy(names[num_names], chaos_channel_abilities[i].name);
            num_names++;
        }
    }
    *count = num_names;
}

/* Draws a unit's figures in their formation at x, y, in its owner's banner colors, shown
   invisible and glowing with its enchantments, as the unit view shows it; with is_unit 0 (the
   unit view's mode for a build choice), unit_or_type is a unit type, drawn in the human
   player's banner, as the city and build screens show what is built. */
void far Draw_Unit_Figures(int x, int y, int unit_or_type, int is_unit)
{
    int figure, figures, unused_last_figure, unit_type, owner, banner, figure_x, figure_y;
    register int unit, i;

    unit = unit_or_type;
    if (is_unit == 0) {
        unit_type = unit;
        figures = unit_types[unit_type].figures;
        banner = wizard_records[human_player].banner;
    } else {
        unit_type = unit_list[unit].unit_type;
        figures = battle_unit->figures;
        owner = unit_list[unit].owner;
        banner = wizard_records[owner].banner;
        /* Hydra: its unit is drawn as one figure, its figures being its heads */
        if (spell_data[SPELL_HYDRA].effect.w == unit_type)
            figures = 1;
    }
    unused_last_figure = figures - 1;
    for (figure = 0; figure < figures; figure++) {
        Set_Picture_Frame(unit_figure_picture, 2);
        Draw_Picture_To_Bitmap(unit_figure_picture, unit_picture_buf);
        for (i = 0; i < 5; i++)
            Replace_Bitmap_Color(unit_picture_buf, i + 0xD6, banner_colors[banner][i]);
        if (is_unit != 0) {
            if (Unit_Has_Invisibility(unit) == 1)
                Silhouette_Bitmap(unit_picture_buf, 0xE9);
            Add_Unit_Spell_Glow(unit);
        } else if (unit_types[unit_type].abilities & ABILITY_INVISIBILITY)
            Silhouette_Bitmap(unit_picture_buf, 0xE9);
        Set_Bitmap_Remap_Flag(unit_picture_buf);
        Get_Figure_Position(figures, figure, &figure_x, &figure_y);
        Draw_Bitmap(x + figure_x, y + figure_y, unit_picture_buf);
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

/* Asks, from the unit view, whether to turn off one of a unit's enchantments, warning when
   losing Flight, Water Walking or Wind Walking at sea would kill it or its group, and on Yes
   turns it off and disbands those units; returns 1 if the unit is gone. */
int far Ask_Turn_Off_Unit_Enchantment(int unit, long enchantment, char *message)
{
    int spell_idx;
    int units_die;
    int group_count;
    int at_sea;
    int other_wind_walker;
    int self_wind_walker;
    int group_dies;
    int group[MAX_STACK_UNITS];
    int i;

    spell_idx = -1;
    for (i = 0; i < NUM_UNIT_ENCHANTMENTS; i++) {
        if (unit_enchantment_table[i].flag == enchantment) {
            spell_idx = i;
            break;
        }
    }
    if (spell_idx == -1)
        return 0;
    strcpy(message, "Do you wish to turn off the \002");
    strcat(message, unit_enchantment_table[spell_idx].name);
    strcat(message, "\001 spell?");
    units_die = 0;
    group_dies = 0;
    /* BUG: turning off Wraith Form on a unit that only it carries over the sea gives no warning and
       leaves the unit standing on the water, and turning off Flight, Water Walking or Wind Walking on
       a unit with Wraith Form at sea disbands it, though Wraith Form would carry it. Wraith Form is
       not among the enchantments tested here, and Unit_Can_Cross_Water does not count it. */
    if ((enchantment & ENCHANTMENT_FLIGHT) || (enchantment & ENCHANTMENT_WATER_WALKING)
        || (enchantment & ENCHANTMENT_WIND_WALKING)) {
        /* at sea, and neither a ship itself nor in a group with one */
        at_sea = Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
            at_sea = 0;
        if (at_sea == 1) {
            List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane,
                unit_list[unit].owner, &group_count, group);
            for (i = 0; i < group_count; i++) {
                if (group[i] != unit && unit_types[unit_list[group[i]].unit_type].transport_capacity > 0)
                    at_sea = 0;
            }
        }
        if (at_sea == 1) {
            self_wind_walker = 0;
            if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1)
                self_wind_walker = 1;
            other_wind_walker = 0;
            for (i = 0; i < group_count; i++) {
                if (group[i] != unit && (Unit_Has_Wind_Walking(group[i]) == 1
                    || Items_Give_Wind_Walking(group[i]) == 1))
                    other_wind_walker = 1;
            }
            if (other_wind_walker == 0) {
                units_die = 1;
                /* Unit_Is_Flying counts Flight and Unit_Can_Cross_Water counts Water Walking,
                   the spell being turned off, so each case asks only about the other way */
                if ((enchantment & ENCHANTMENT_FLIGHT)
                    && (Unit_Can_Cross_Water(unit) == 1 || Items_Give_Water_Walking(unit) == 1
                    || self_wind_walker == 1))
                    units_die = 0;
                if ((enchantment & ENCHANTMENT_WATER_WALKING)
                    && (Unit_Is_Flying(unit) == 1 || Items_Give_Flight(unit) == 1 || self_wind_walker == 1))
                    units_die = 0;
                /* BUG: turning off Wind Walking on a unit at sea with no ship or other Wind
                   Walking unit in its group always warns that this unit and other units will die,
                   though Yes disbands only the group's units, this one too, that can neither fly
                   nor cross water, which may be none. For ENCHANTMENT_WIND_WALKING units_die and
                   group_dies are set without asking which units would drown. */
                if (enchantment & ENCHANTMENT_WIND_WALKING)
                    group_dies = 1;
            }
        }
    }
    if (units_die == 1) {
        if (group_dies == 0)
            strcat(message, "  This unit will die if the spell is removed!");
        else
            strcat(message, "  This unit and other units will die if the spell is removed!");
    }
    if (Show_Confirm_Box(message) == 1) {
        Toggle_Unit_Enchantment(unit, enchantment);
        if (units_die == 1) {
            if (group_dies == 0) {
                Disband_Unit(unit);
            } else {
                /* the group's units, this one too, that can neither fly nor cross water */
                for (i = 0; i < group_count; i++) {
                    if (Unit_Is_Flying(group[i]) != 1 && Items_Give_Flight(group[i]) != 1
                        && Unit_Can_Cross_Water(group[i]) != 1 && Items_Give_Water_Walking(group[i]) != 1)
                        Disband_Unit(group[i]);
                }
            }
            Select_Summoning_Circle_Group();
        }
    }
    if (unit_list[unit].owner == PLAYER_NONE)
        return 1;
    return 0;
}

/* Turns a unit's enchantment (its bit in unit_list enchantments) on if off, off if on. */
void far Toggle_Unit_Enchantment(int unit, long enchantment)
{
    unit_list[unit].enchantments = unit_list[unit].enchantments ^ enchantment;
}

/* Disbands a unit left at sea with nothing to carry it: no ship and no Wind Walking unit in
   its group, and it can neither cross water nor fly.
   Changed in CP 1.60 (W397FEAT): it is now called at each turn's end to drown a unit in the sea
   that cannot cross water, by CP's new water-crossing check. */
void far Unused_Disband_Stranded_Unit(int unit)
{
    int stranded;
    int group_count;
    int at_sea;
    int other_wind_walker;
    int self_wind_walker;
    int unused;
    int capacity;
    int passengers;
    int group[MAX_STACK_UNITS];
    int i;

    stranded = 0;
    unused = 0;
    at_sea = Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
        at_sea = 0;
    if (at_sea == 1) {
        List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane,
            unit_list[unit].owner, &group_count, group);
        capacity = 0;
        for (i = 0; i < group_count; i++) {
            if (group[i] != unit && unit_types[unit_list[group[i]].unit_type].transport_capacity > 0) {
                at_sea = 0;
                capacity += unit_types[unit_list[group[i]].unit_type].transport_capacity;
            }
        }
    }
    if (at_sea == 1) {
        self_wind_walker = 0;
        if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1)
            self_wind_walker = 1;
        other_wind_walker = 0;
        for (i = 0; i < group_count; i++) {
            if (group[i] != unit && (Unit_Has_Wind_Walking(group[i]) == 1 || Items_Give_Wind_Walking(group[i]) == 1))
                other_wind_walker = 1;
        }
        if (other_wind_walker == 0 && self_wind_walker == 0) {
            stranded = 1;
            if (Unit_Can_Cross_Water(unit) == 1 || Items_Give_Water_Walking(unit) == 1
                || Unit_Is_Flying(unit) == 1 || Items_Give_Flight(unit) == 1)
                stranded = 0;
        }
        /* LATENT BUG: a group at sea with more units than its ships carry would lose those of
           its non-hero units past the first capacity + 1 that can cross water or fly, which
           would not drown, and keep those that would. The test disbands a unit when one of
           Unit_Can_Cross_Water, Items_Give_Water_Walking, Unit_Is_Flying and Items_Give_Flight
           returns 1, not when none does, and passengers > capacity lets one more stay. Nothing
           sets it off: capacity
           is above 0 only when a ship is in the group, which clears at_sea, so this never
           runs, and nothing calls Unused_Disband_Stranded_Unit. */
        if (capacity > 0) {
            passengers = 0;
            for (i = 0; i < group_count; i++) {
                /* heroes (unit types 0-34) and ships are not passengers */
                if (unit_list[group[i]].unit_type <= UNIT_HERO_CHOSEN
                    || unit_types[unit_list[group[i]].unit_type].transport_capacity > 0)
                    continue;
                if (passengers > capacity && (Unit_Can_Cross_Water(group[i]) == 1
                    || Items_Give_Water_Walking(group[i]) == 1
                    || Unit_Is_Flying(group[i]) == 1 || Items_Give_Flight(group[i]) == 1))
                    Disband_Unit(group[i]);
                passengers++;
            }
        }
    }
    if (stranded == 1)
        Disband_Unit(unit);
}

/* Lists in passengers the units that drown with a Wind Walking unit at sea when upkeep
   disbands it: its group's units that can neither fly nor cross water, when no other unit of
   the group has Wind Walking.
   Changed in CP 1.60 (W368FIX, W397FEAT): its bytes hold CP's new check of whether a unit can cross
   water, which AI_Send_Water_Crossers, Unused_Disband_Stranded_Unit and Heal_All_Units call. */
int far List_Wind_Walking_Passengers(int unit, int *passenger_count, int *passengers)
{
    int group_count;
    int at_sea;
    int other_wind_walker;
    int self_wind_walker;
    int carries_group;
    int num_passengers;
    int group[MAX_STACK_UNITS];
    int i;

    num_passengers = 0;
    *passenger_count = 0;
    if (unit_list[unit].owner == PLAYER_NONE)
        return 0;
    carries_group = 0;
    if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1) {
        at_sea = Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
        if (unit_types[unit_list[unit].unit_type].transport_capacity > 0)
            at_sea = 0;
        if (at_sea == 1) {
            self_wind_walker = 0;
            if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1)
                self_wind_walker = 1;
            other_wind_walker = 0;
            /* BUG: when a Wind Walking unit at sea is disbanded or dissipated for upkeep, which
               units drown with it goes by stray values: its passengers may stay at sea, or
               other units, wherever they are, be removed. group and group_count are read
               uninitialized, this lacking the List_Owner_Units_At call that
               Unused_Disband_Stranded_Unit makes. Fixed in CP 1.60 (W363FIX). */
            for (i = 0; i < group_count; i++) {
                if (group[i] != unit && (Unit_Has_Wind_Walking(group[i]) == 1
                    || Items_Give_Wind_Walking(group[i]) == 1))
                    other_wind_walker = 1;
            }
            if (other_wind_walker == 0 && self_wind_walker == 1)
                carries_group = 1;
        }
    }
    if (carries_group == 1) {
        for (i = 0; i < group_count; i++) {
            if (Unit_Is_Flying(group[i]) != 1 && Items_Give_Flight(group[i]) != 1
                && Unit_Can_Cross_Water(group[i]) != 1 && Items_Give_Water_Walking(group[i]) != 1) {
                passengers[num_passengers] = group[i];
                num_passengers++;
            }
        }
    }
    *passenger_count = num_passengers;
    /* returns a value only for a unit with no owner; the callers ignore it */
}
