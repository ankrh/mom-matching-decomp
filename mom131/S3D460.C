/*
 * FUN_3D460: runs the screen of city city_list[cur_city] at (0x3C, 0): fills the city_view_units list via List_Owner_Units_At (dropping entries Unit_Has_Invisibility rejects), then loops until input hits the full-screen area (via abs) or a city_view_unit_controls/city_view_area_controls area: dumps fields via FUN_0D0F5/FUN_0D1F0 on hotkey "X", clears via Remove_City_Spell a clicked list name owned by human_player once FUN_CF300 confirms, scrolls the list by 6 on city_spells_up_control/city_spells_down_control and otherwise redraws via FUN_3D97D; finally sets screen_transition to 3.
 * FUN_3D97D: sets the help_regions help entries for city city_list[cur_city] (1 from f_0E, 3 from the city_view_areas label of hovered_city_control, 5.. from Get_City_Spell_Help_Entry of the listed names), then draws its screen at (city_view_x, city_view_y): name city_size_names[f_13] in text_buf, Far_String_Copy text, race_types race name, FUN_3FFED icons, the city_view_units entries of hovered_city_control via FUN_49959 when Square_Is_Visible(f_0F, f_10, f_11) is 1 (else "No Report"), the FUN_3FDDD list, FUN_C60EB and FUN_3DDE0 labels.
 * FUN_3DD5A: allocates the segment's work buffers (text_buf, text_part_buf, city_spell_list, ...) via FUN_07AD2/FUN_07B09.
 * FUN_3DDE0: returns 0 if a is -1; otherwise for each of the num_city_view_area_controls entries i with city_view_area_controls[i] equal to a, draws label city_view_areas[i] at (f_0A + 1, f_0C), highlighted unless f_0A is in (lo, hi] (from b): f_00 >= 100 draws name city_size_names[f_00 - 94] (for 0x68 under player c's name with its possessive suffix), else building_data[f_00] via Draw_Far_String_Centered, with "Destroyed" beside it when city_list[cur_city].f_1F[f_00] is 2.
 * Add_City: adds a blank city at the end of city_list; returns 1, or 0 if there are already 99.
 * FUN_3E4F9: moves city_list[a] from its owner f_12 to owner b, clearing its f_43 marks for the old owner, updating the old owner's wizard_records record and refreshing via FUN_6E000/Explore_Scouting_Range/FUN_95BA0.
 * FUN_3E6F2: if c > 0, for each i (1..0x23) with positive city_list[a].f_1F[i] and FUN_0FFA8(100) <= c, appends i to out when Destroy_Building(i, a) is 1; subtracts b (if > 0) from f_14, sets f_13 to (f_14 + 3) / 4 capped at 5, calls Check_Producing_Buildings(a), and removes the record via FUN_3E82A if f_14 or f_13 drops below 1.
 * FUN_3E82A: removes record a from city_list: calls FUN_C2F67 on its f_0F/f_10/f_11, deletes it through Far_Delete_Record and Remove_City_Production_Reports, decrements city_count and refreshes via FUN_C2D99/FUN_C56FA.
 * FUN_3E8CB: draws n names city_spell_names[names[i]] in two columns of four from (a, b), each in a 6-color palette chosen by the wizard_records f_16 of owners[i] (all 6 for owner 10).
 * Remove_City_Spell: ends a city spell on a city.
 * Get_Nth_City_Building: returns the city's n-th building (from 0) that stands or was sold or destroyed this turn, or 0.
 * Destroy_Building: marks a city's building destroyed this turn, unless a building the city has needs it.
 * Sell_Building: sells a city's building back for the given gold (Destroy_Building, Add_Gold).
 * Can_Sell_Building: tells whether a city's building may be sold: not sold this turn and needed by no building the city has.
 * Building_Unneeded_By_Producing: returns 0 if what the city is producing needs the building, else 1.
 * Check_Producing_Buildings: stops what the city is producing (Stop_Producing) if the city no longer has a building it needs.
 * Stop_Producing: stops what the city is producing: a production report for the human player, a new choice (-4) for the computer.
 * Get_Building_Sell_Price: returns the gold a building sells back for: a third of its cost, half that for City Walls, at least 1.
 * FUN_3EF60: returns 1 if FUN_42BB1(city_list[b].f_1C, b) is at most wizard_records[a].f_356, else 0.
 * FUN_3EFB1: subtracts FUN_3F007(b) from wizard_records[a].f_356 and adds FUN_42BB1(city_list[b].f_1C, b) to city_list[b]'s int at 0x5E.
 * FUN_3F007: returns v = FUN_42BB1(city_list[a].f_1C, a) times 4 if its int at 0x5E is below 1, times 2 if that is at least v / 2, else times 3.
 * FUN_3F079: draws five icon rows of city_list[a] (8 apart from (x, y)) via FUN_3FA07, rows 0 and 2 in two parts (f_14 vs f_64, f_60 vs f_61), storing each part's Add_Click_Area area in city_resource_controls[0..6].
 * FUN_3F5E1: draws the same five icon rows of city_list[a] as FUN_3F079 from (x, y) via FUN_3FA07, without storing their areas.
 * FUN_3FA07: draws b / 10 icons c1 (spacing 14 shrunk to fit a / 10 in 0x4F) then b % 10 icons c2 (spacing 8 shrunk to fit the rest in 0x7D) via FUN_13913 from x = *pos at row y, advancing *pos past them.
 * FUN_3FB79: draws FUN_C1257(a) / 10 (1..) icons from (0x106, 0x97) in rows of 10 spaced 5 (20 spaced 2 past 50), production_filled_picture for the first int-at-0x5E / 10 of city_list[a] and production_empty_picture after, the next one half-filled with production_filled_picture per its remainder via Set_Window/FUN_13A01.
 * List_City_Spells: lists the city spells on a city and their casters (10 for Nightshade), sorted by caster, highest first.
 * Fill_City_Spell_List: fills the shown city spell list for cur_city, shown from the top, scrolling when over 6.
 * FUN_3FDDD: draws num_shown_city_spells names city_spell_names[city_spell_list[first_shown_city_spell + i]] in a column 7 apart from (a, b), each in a 6-color palette chosen by the wizard_records f_16 of owner city_spell_owners[first_shown_city_spell + i] (all 1 for owner 10), setting wizard_records[5].f_16 to 5 when an owner is 5.
 * FUN_3FEF6: sets up the list's click areas at (a, b): scroll-up/down areas city_spells_up_control/city_spells_down_control (FUN_1DB79 with city_spells_up_arrow_picture/city_spells_down_arrow_picture) when city_spells_scroll, else -1000; clamps num_shown_city_spells = num_city_spells - first_shown_city_spell to 6 (resetting first_shown_city_spell when empty) and stores one Add_Click_Area row area per name in city_spell_controls[i].
 * FUN_3FFED: clamps city_list[a].f_15 to between v1 = FUN_C1A99(a) and f_14 - v2 (v2 = City_Rebels(a)), then draws via FUN_13913 from (x, y), indexed by f_0E: f_15 icons farmer_pictures (gap of 4 after the first v1 unless f_14 is 1), f_14 - f_15 - v2 icons worker_pictures, and after a gap of 4, v2 icons rebel_pictures at y - 2, spaced 9 (8 when f_14 > 0x13).
 * FUN_401DF: clamps city_list[a].f_15 like FUN_3FFED, then stores in townsfolk_controls[i] a 9x14 Add_Click_Area area for each of the f_14 - v2 icons from (x, y), spaced 9 (8 when f_14 > 0x13), with one gap of 4 at index v1 or f_15 (none when f_14 is 1).
 * Get_City_Unit_Box: gives the box of a unit in the city screen's grid of units, five to a row.
 * Clear_Sold_Buildings: at a turn's end, lets the human player's cities sell again and takes away the buildings sold or destroyed this turn.
 * Add_Gold: adds to a player's gold, up to 30000.
 * Add_Mana: adds to a player's mana, up to 30000.
 * Get_City_Spell_Help_Entry: returns the help entry for a city spell, -1 for none.
 * Append_Possessive: makes a name possessive, appending "'" or "'s".
 * FUN_4065A: runs the FUN_40A89 screen for page breakdown_page (0..6): allocates text_buf/text_part_buf/breakdown_amounts and the 15 breakdown_labels labels, loads the breakdown_top_picture/breakdown_bottom_picture box images from "HELP" and, per page, labels from "LISTDAT" entries (0, 15, 30, 45 or 60 on) and breakdown_amounts values of city cur_city via FUN_C308C/FUN_C38C0/FUN_C33BD/FUN_C3E0C/FUN_C3CF3, counting nonzero ones in num_breakdown_rows; page 3 lists the f_1F indices 1..0x23 that are 0 or 1, with a "M" area toggling breakdown_first_row between 0 and 0x11 when over 0x11; redraws until the full-screen area is clicked.
 * FUN_40A89: draws a box at (0x32, y) sized for num_breakdown_rows rows (at most 0x11) from breakdown_top_picture/breakdown_bottom_picture, then per page breakdown_page (0..6) a title and, 8 apart, a FUN_41577 value column (resource_ten_pictures/resource_one_pictures row icons) for each nonzero breakdown_amounts[i] (i < 15) followed by its breakdown_labels[i] label, with " (Replaced)" appended when the page's matching city_list[cur_city].f_1F entry is 0; page 3 lists building_data names from breakdown_amounts[breakdown_first_row..] instead.
 * FUN_41577: draws n / 10 icons c1 spaced 8 via FUN_13913 from (x, y), then after a gap of 6 the n % 10 icons c2 spaced 8 (6 when more than 3) with a trailing 4, returning the x past them.
 */
#include "MOM.H"
void *text_part_buf;
char *text_buf;
char *breakdown_labels[15];
int *breakdown_amounts; /* a row's amount per label; on page 3 building indices */
int num_breakdown_rows;
int breakdown_first_row; /* page 3 only: 0, or 0x11 after More */
int breakdown_bottom_picture;
int breakdown_top_picture;
int breakdown_page; /* 0/1 food, 2 production, 3 building maintenance, 4 gold, 5 power, 6 research */
int *city_view_unit_controls;
int *city_view_units; /* unit_list indices */
int num_city_view_units;
int city_view_y;
int city_view_x;

void far FUN_3D460(void)
{
    int done;
    int redraw;
    int cancel;
    int key;
    int x;
    int y;
    int input;
    int i;

    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    FUN_06DC3();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_3D97D, 1);
    city_view_x = 0x3C;
    city_view_y = 0;
    Clear_Help_Regions();
    FUN_7B4D1();
    FUN_3DD5A();
    List_Owner_Units_At(city_list[cur_city].x, city_list[cur_city].y, city_list[cur_city].plane,
              city_list[cur_city].owner, &num_city_view_units, (int *)city_view_units);
    i = 0;
    while (i < num_city_view_units) {
        if (Unit_Has_Invisibility(((int *)city_view_units)[i]) == 1) {
            Near_Delete_Record(i, (int *)city_view_units, 2, num_city_view_units);
            num_city_view_units--;
        } else {
            i++;
        }
    }
    city_view_background_picture = FUN_08266("RELOAD", 0x1A, screen_space);
    Fill_City_Spell_List();
    FUN_95BA0(cur_city);
    hovered_city_control = -1;
    num_city_view_areas = 0;
    Clear_Controls();
    Set_Input_Delay(1);
    redraw = 0;
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        FUN_3FEF6(city_view_x + 0x8B, city_view_y + 0x33);
        Add_City_View_Area_Controls();
        for (i = 0; i < num_city_view_units; i++) {
            x = city_view_x + (i % 6) * 0x16 + 5;
            y = city_view_y + (i / 6) * 0x14 + 0x34;
            ((int *)city_view_unit_controls)[i] = Add_Click_Area(x, y, x + 0x13, y + 0x12, "", -1);
        }
        cancel = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
        key = Add_Hotkey("X");
        input = FUN_1FC38();
        hovered_city_control = Get_Hovered_Control();
        if (input == key) {
            FUN_0D0F5(0, 0, cur_city, "city");
            FUN_0D0F5(0, 1, city_list[cur_city].x, "X");
            FUN_0D0F5(0, 2, city_list[cur_city].y, "Y");
            FUN_0D0F5(0, 3, city_list[cur_city].plane, "plane");
            for (i = 0; i < 0x14; i++) {
                FUN_0D1F0(i, 4, city_list[cur_city].buildings[i]);
            }
            for (i = 0x14; i < 0x24; i++) {
                FUN_0D1F0(i - 0x14, 5, city_list[cur_city].buildings[i]);
            }
        }
        if (abs(input) == cancel) {
            FUN_071FF();
            done = 1;
        }
        for (i = 0; i < num_city_view_units; i++) {
            if (((int *)city_view_unit_controls)[i] == input) {
                FUN_071FF();
                done = -1;
            }
        }
        for (i = 0; i < num_city_view_area_controls; i++) {
            if (((int *)city_view_area_controls)[i] == input) {
                FUN_071FF();
                done = -1;
            }
        }
        for (i = 0; i < num_shown_city_spells; i++) {
            if (((int *)city_spell_controls)[i] == input && ((int *)city_spell_owners)[first_shown_city_spell + i] == human_player) {
                FUN_071FF();
                Clear_Help_Regions();
                strcpy(text_buf, "Do you wish to turn off the \002");
                strcat(text_buf, city_spell_names[((int *)city_spell_list)[first_shown_city_spell + i]]);
                strcat(text_buf, "\001 spell?");
                if (FUN_CF300(text_buf) == 1) {
                    Remove_City_Spell(cur_city, ((int *)city_spell_list)[first_shown_city_spell + i]);
                    List_City_Spells(cur_city, city_spell_list, city_spell_owners, &num_city_spells);
                    city_spells_scroll = 0;
                    if (num_city_spells > 6) {
                        city_spells_scroll = 1;
                    } else {
                        first_shown_city_spell = 0;
                    }
                }
                Disable_Redraw_Routine();
                Set_Redraw_Routine(FUN_3D97D, 1);
                redraw = 1;
                Reset_Map_Draw();
                Clear_Help_Regions();
                FUN_7B4D1();
                break;
            }
        }
        if (input == city_spells_up_control) {
            FUN_071FF();
            first_shown_city_spell -= 6;
            if (first_shown_city_spell < 0) {
                first_shown_city_spell = (num_city_spells / 6) * 6;
            }
            redraw = 1;
        }
        if (input == city_spells_down_control) {
            FUN_071FF();
            first_shown_city_spell += 6;
            if (first_shown_city_spell >= num_city_spells) {
                first_shown_city_spell = 0;
            }
            redraw = 1;
        }
        if (done == 0 && redraw == 0) {
            Restore_Back_Page_From_Page_2();
            FUN_3D97D();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    screen_transition = 3;
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
    Clear_Controls();
}
void far FUN_3D97D(void)
{
    int t;
    char buf[6];
    int x;
    int y;
    register int i;

    help_regions[1].help_entry = city_list[cur_city].race + 0x117;
    help_regions[2].help_entry = 0x12D;
    help_regions[3].help_entry = 0x1F5;
    for (i = 0; i < num_city_view_area_controls; i++) {
        if (((int *)city_view_area_controls)[i] == hovered_city_control) {
            if (city_view_areas[i].building >= 100) {
                help_regions[3].help_entry = city_view_areas[i].building + 0x289;
            } else {
                help_regions[3].help_entry = city_view_areas[i].building + 0x2C9;
            }
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        help_regions[i + 5].help_entry = -1;
    }
    if (num_shown_city_spells > 0) {
        help_regions[2].help_entry = -1;
        for (i = 0; i < num_shown_city_spells; i++) {
            help_regions[i + 5].help_entry = Get_City_Spell_Help_Entry(((int *)city_spell_list)[first_shown_city_spell + i]);
        }
    }
    Reset_Window();
    Set_Draw_To_Back_Page();
    FUN_13913(city_view_x - 1, city_view_y, city_view_background_picture);
    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    Set_Font_Space_Width(1);
    Set_Text_Shadow_Color(0);
    strcpy(text_buf, city_size_names[city_list[cur_city].size]);
    strcat(text_buf, " of ");
    Far_String_Copy(text_part_buf, 0, &city_list[cur_city]);
    strcat(text_buf, text_part_buf);
    Draw_String_Centered(city_view_x + 0x6A, city_view_y + 3, text_buf);
    buf[0] = 0xBE;
    buf[1] = 0xB3;
    Set_Font_Colors(0, buf);
    Set_Text_Shadow_Color(0x13);
    Set_Font_Style_Shadow_Down(1, 0xF, 0, 0);
    Draw_String(city_view_x + 6, city_view_y + 0x13, race_types[city_list[cur_city].race].name);
    Draw_String(city_view_x + 6, 0x2B, "Units");
    FUN_3FFED(cur_city, city_view_x + 4, city_view_y + 0x1B);
    help_regions[4].help_entry = 0x1F6;
    Set_Font_Space_Width(1);
    if (Square_Is_Visible(city_list[cur_city].x, city_list[cur_city].y, city_list[cur_city].plane) == 1) {
        for (i = 0; i < num_city_view_units; i++) {
            if (((int *)city_view_unit_controls)[i] == hovered_city_control) {
                t = unit_list[((int *)city_view_units)[i]].unit_type;
                Draw_String(city_view_x + 0x24, 0x2B, unit_types[t].name);
            }
        }
        x = city_view_x + 5;
        y = city_view_y + 0x34;
        for (i = 0; i < num_city_view_units; i++) {
            FUN_49959(x + (i % 6) * 0x16, y + (i / 6) * 0x14, ((int *)city_view_units)[i], 1);
        }
        Step_Unit_Glow();
    } else {
        help_regions[4].help_entry = 0x31B;
        Draw_String(city_view_x + 0x36, city_view_y + 0x40, "No Report");
    }
    FUN_3FDDD(city_view_x + 0x8B, city_view_y + 0x33);
    FUN_C60EB(cur_city, city_view_x + 4, city_view_y + 0x65, 0, -1);
    FUN_3DDE0(hovered_city_control, city_view_x, city_list[cur_city].owner);
}
void far FUN_3DD5A(void)
{
    int n;

    text_buf = FUN_07AD2(80);
    text_part_buf = FUN_07B09(80);
    city_spell_list = FUN_07B09(52);
    city_spell_owners = FUN_07B09(52);
    city_spell_controls = FUN_07B09(52);
    n = 72;
    city_view_area_controls = FUN_07B09(n * 2);
    townsfolk_controls = FUN_07B09(40);
    city_view_units = FUN_07B09(18);
    city_view_unit_controls = FUN_07B09(18);
}

int far FUN_3DDE0(int a, int b, int c)
{
    int hi;
    char buf[26];
    register int lo;
    register int i;

    if (a == -1) {
        return 0;
    }
    hi = 0xAF;
    if (b == 1) {
        lo = 0x26;
    } else {
        lo = b + 0x26;
        hi = b + 0xAF;
    }
    for (i = 0; i < num_city_view_area_controls; i++) {
        if (((int *)city_view_area_controls)[i] != a) {
            continue;
        }
        if (city_view_areas[i].building >= 100) {
            Set_Font_Style_Outline(1, 0, 0, 0);
            if (city_view_areas[i].label_x <= lo || city_view_areas[i].label_x > hi) {
                Set_Font_Style_Outline(0, 0, 0, 0);
                Set_Font_Space_Width(1);
            }
            Set_Text_Background_Color(8);
            Set_Text_Shadow_Color(0);
            if (city_view_areas[i].building == 0x68) {
                strcpy(buf, wizard_records[c].name);
                Append_Possessive(buf);
                Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y - 4, buf);
                Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y + 3, city_size_names[city_view_areas[i].building - 94]);
            } else {
                Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y, city_size_names[city_view_areas[i].building - 94]);
            }
        } else if (city_list[cur_city].buildings[city_view_areas[i].building] == 2) {
            if (city_view_areas[i].label_x <= lo || city_view_areas[i].label_x > hi) {
                Set_Font_Style_Outline(0, 2, 0, 0);
                Set_Font_Space_Width(1);
            } else {
                Set_Font_Style_Outline(1, 2, 0, 0);
            }
            Set_Text_Background_Color(0xA6);
            Set_Text_Shadow_Color(0);
            Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y, "Destroyed");
            Draw_Far_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y + 6, &building_data[city_view_areas[i].building]);
        } else {
            if (city_view_areas[i].label_x <= lo || city_view_areas[i].label_x > hi) {
                Set_Font_Style_Outline(0, 0, 0, 0);
                Set_Font_Space_Width(1);
            } else {
                Set_Font_Style_Outline(1, 0, 0, 0);
            }
            Set_Text_Background_Color(8);
            Set_Text_Shadow_Color(0);
            Draw_Far_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y, &building_data[city_view_areas[i].building]);
        }
    }
}
/* Adds a blank city at the end of city_list (no owner, no buildings, producing Housing); returns 1,
   or 0 if the list already holds 99 cities. */
int far Add_City(void)
{
    int i;

    if (city_count == 99) {
        return 0;
    }
    city_list[city_count].race = 0;
    city_list[city_count].x = 0;
    city_list[city_count].y = 0;
    city_list[city_count].plane = 0;
    city_list[city_count].owner = -1;
    city_list[city_count].size = 0;
    city_list[city_count].population = 0;
    city_list[city_count].sold_building = 0;
    city_list[city_count].population_tens = 0;
    city_list[city_count].known_to_wizards = 0;
    city_list[city_count].producing = 2;
    city_list[city_count].num_buildings = 0;
    for (i = 0; i < 0x24; i++) {
        city_list[city_count].buildings[i] = -1;
    }
    city_list[city_count].buildings[0] = 0;
    /* each city spell cleared by name in the original, it seems: 24 comes after 25 and 22 twice */
    city_list[city_count].city_spells[0] = 0;
    city_list[city_count].city_spells[1] = 0;
    city_list[city_count].city_spells[2] = 0;
    city_list[city_count].city_spells[3] = 0;
    city_list[city_count].city_spells[4] = 0;
    city_list[city_count].city_spells[5] = 0;
    city_list[city_count].city_spells[6] = 0;
    city_list[city_count].city_spells[7] = 0;
    city_list[city_count].city_spells[8] = 0;
    city_list[city_count].city_spells[9] = 0;
    city_list[city_count].city_spells[10] = 0;
    city_list[city_count].city_spells[11] = 0;
    city_list[city_count].city_spells[12] = 0;
    city_list[city_count].city_spells[13] = 0;
    city_list[city_count].city_spells[14] = 0;
    city_list[city_count].city_spells[15] = 0;
    city_list[city_count].city_spells[16] = 0;
    city_list[city_count].city_spells[17] = 0;
    city_list[city_count].city_spells[18] = 0;
    city_list[city_count].city_spells[19] = 0;
    city_list[city_count].city_spells[20] = 0;
    city_list[city_count].city_spells[21] = 0;
    city_list[city_count].city_spells[22] = 0;
    city_list[city_count].city_spells[23] = 0;
    city_list[city_count].city_spells[25] = 0;
    city_list[city_count].city_spells[24] = 0;
    city_list[city_count].city_spells[22] = 0;
    city_list[city_count].production = 0;
    city_list[city_count].production_accumulated = 0;
    city_list[city_count].gold = 0;
    city_list[city_count].power = 0;
    city_list[city_count].food = 0;
    city_count++;
    return 1;
}

void far FUN_3E4F9(int a, int b)
{
    int old;
    signed char far *p;
    int x;
    int y;
    int n;
    int i;

    old = city_list[a].owner;
    p = (signed char far *)city_list[a].city_spells;
    for (i = 0; i < 26; i++) {
        if (p[i] > 0 && p[i] - 1 == old) {
            p[i] = 0;
        }
    }
    x = Find_Fortress_City(old);
    y = Find_Summoning_Circle_City(old);
    n = 0;
    for (i = 0; i < city_count && n < 2; i++) {
        if (city_list[i].owner == old) {
            n++;
        }
    }
    if (old != 5 && (a == x || n < 2)) {
        FUN_6E000(old, b, a);
    }
    if (a == y && x != -1) {
        wizard_records[old].summoning_circle_plane = city_list[x].plane;
        wizard_records[old].summoning_circle_x = city_list[x].x;
        wizard_records[old].summoning_circle_y = city_list[x].y;
    }
    if (b == human_player) {
        Explore_Scouting_Range(city_list[a].x, city_list[a].y, city_list[a].plane, 2);
    }
    city_list[a].owner = b;
    city_list[a].producing = 1;
    city_list[a].production_accumulated = 0;
    city_list[a].sold_building = 0;
    FUN_95BA0(a);
    FUN_C56FA();
    FUN_BFDD7();
    FUN_C2D99();
}

void far FUN_3E6F2(int a, int b, int c, int *out)
{
    int n;
    int r;
    int i;

    if (c > 0) {
        n = 0;
        for (i = 1; i < 0x24; i++) {
            if (city_list[a].buildings[i] >= 1) {
                r = FUN_0FFA8(100);
                if (r <= c && Destroy_Building(i, a) == 1) {
                    out[n] = i;
                    n++;
                }
            }
        }
    }
    if (b > 0) {
        city_list[a].population -= b;
    }
    city_list[a].size = (city_list[a].population + 3) / 4;
    if (city_list[a].size > 5) {
        city_list[a].size = 5;
    }
    Check_Producing_Buildings(a);
    if (city_list[a].population < 1 || city_list[a].size < 1) {
        city_list[a].size = 0;
        FUN_3E82A(a);
    }
}
void far FUN_3E82A(int a)
{
    int done;
    int i;

    done = 0;
    i = 0;
    FUN_C2F67(city_list[a].x, city_list[a].y, city_list[a].plane);
    while (i < city_count && done == 0) {
        if (i == a) {
            Far_Delete_Record(i, city_list, 0x72, city_count);
            Remove_City_Production_Reports(a);
            city_count--;
            done = 1;
            FUN_C2D99();
            FUN_C56FA();
        } else {
            i++;
        }
    }
}

void far FUN_3E8CB(int a, int b, int *names, int *owners, int n)
{
    int unused;
    char buf[6];
    char colors[6];
    int x;
    int y;
    unsigned char c;
    int i;
    int j;

    colors[0] = 0xDD;
    colors[1] = 0xDA;
    colors[2] = 0x7D;
    colors[3] = 0xC9;
    colors[4] = 0xD3;
    colors[5] = 0x32;
    unused = 0;
    x = a;
    for (i = 0; i < n; i++) {
        y = b + i * 7;
        if (i > 3) {
            x = a + 0x3F;
            y = b + (i - 4) * 7;
        }
        if (owners[i] == 10) {
            for (j = 0; j < 6; j++) {
                buf[j] = 6;
            }
        } else {
            c = wizard_records[owners[i]].banner;
            for (j = 0; j < 6; j++) {
                buf[j] = colors[c];
            }
        }
        Set_Font_Colors(1, buf);
        /* the call pushes four words, MOM.H declares three */
        if (n > 4) {
            ((void (far *)(int, int, int, int))Set_Font)(0, 0xF, 0, 0);
        } else {
            ((void (far *)(int, int, int, int))Set_Font)(1, 0xF, 0, 0);
        }
        Set_Font_Space_Width(1);
        Set_Text_Background_Color(2);
        Draw_String(x, y, city_spell_names[names[i]]);
    }
    Set_Text_Shadow_Color(0);
}

/* Ends city spell city_spell (a city_spells index) on city city, as when its caster turns it off. */
void far Remove_City_Spell(int city, int city_spell)
{
    unsigned char far *city_spells;

    /* through a far pointer: indexing city_list directly compiles differently */
    city_spells = city_list[city].city_spells;
    city_spells[city_spell] = 0;
}

/* Returns the building_data index of the city's n-th building (from 0) that stands or was sold
   or destroyed this turn, or 0 if it has fewer. */
int far Get_Nth_City_Building(int city, int n)
{
    int building;
    int count;
    int i;

    building = 0;
    count = 0;
    for (i = 1; i < 0x24; i++) {
        if (city_list[city].buildings[i] >= 1) {
            if (count == n) {
                building = i;
                break;
            }
            count++;
        }
    }
    return building;
}

/* Marks the city's building destroyed (sold) this turn and returns 1, unless a building the city
   has, built or replaced, needs it: then returns 0. */
int far Destroy_Building(int building, int city)
{
    int needed;
    int i;

    needed = 0;
    for (i = 1; i < 0x24 && needed == 0; i++) {
        if (city_list[city].buildings[i] == 1 || city_list[city].buildings[i] == 0) {
            if (building_data[i].building_1_or_terrain == building || building_data[i].building_2 == building) {
                needed = 1;
            }
        }
    }
    if (needed == 1) {
        return 0;
    }
    city_list[city].buildings[building] = 2;
    return 1;
}

/* Sells the city's building back for price gold to its owner; returns 1 if sold, 0 if another
   building needs it. */
int far Sell_Building(int building, int city, int price)
{
    if (Destroy_Building(building, city) == 1) {
        Add_Gold(city_list[city].owner, price);
        return 1;
    }
    return 0;
}
/* Returns 1 if the city's building may be sold; 0 if it was sold or destroyed this turn (*needed_by
   -1) or a building the city has needs it (*needed_by that building, or what replaced it). */
int far Can_Sell_Building(int building, int city, int *needed_by)
{
    int can_sell;
    int j;
    int i;

    if (city_list[city].buildings[building] == 2) {
        *needed_by = -1;
        can_sell = 0;  /* stored before returning: the bytes need it */
        return can_sell;
    }
    can_sell = 1;
    for (i = 1; i < 0x24 && can_sell == 1; i++) {
        if (city_list[city].buildings[i] == 1 || city_list[city].buildings[i] == 0) {
            if (building_data[i].building_1_or_terrain == building || building_data[i].building_2 == building) {
                for (j = i; j < 0x24 && city_list[city].buildings[j] == 0; j++) {
                }
                if (j < 0x24) {
                    *needed_by = j;
                    can_sell = 0;
                }
            }
        }
    }
    return can_sell;
}

/* Returns 0 if what the city is producing needs the building, else 1. */
int far Building_Unneeded_By_Producing(int city, int building)
{
    int producing;

    producing = city_list[city].producing;
    if (producing >= 100) {
        producing -= 100;
        if (unit_types[producing].building_1_or_portrait == building || unit_types[producing].building_2_or_slots == building) {
            return 0;
        }
    } else {
        if (building_data[producing].building_1_or_terrain == building || building_data[producing].building_2 == building) {
            return 0;
        }
    }
    return 1;
}

/* Stops what the city is producing (Stop_Producing) if the city no longer has, built or replaced, a
   building it needs; a terrain need (over 100) is not checked. */
void far Check_Producing_Buildings(int city)
{
    int producing;

    producing = city_list[city].producing;
    /* each test keeps the empty then-branch: negated, it compiles differently */
    if (producing >= 100) {
        producing -= 100;
        if ((city_list[city].buildings[unit_types[producing].building_1_or_portrait] == 1 || city_list[city].buildings[unit_types[producing].building_1_or_portrait] == 0) &&
            (city_list[city].buildings[unit_types[producing].building_2_or_slots] == 1 || city_list[city].buildings[unit_types[producing].building_2_or_slots] == 0)) {
        } else {
            Stop_Producing(city);
        }
    } else if (building_data[producing].building_1_or_terrain > 100) {
        if (city_list[city].buildings[building_data[producing].building_2] == 1 || city_list[city].buildings[building_data[producing].building_2] == 0) {
        } else {
            Stop_Producing(city);
        }
    } else {
        if ((city_list[city].buildings[building_data[producing].building_1_or_terrain] == 1 || city_list[city].buildings[building_data[producing].building_1_or_terrain] == 0) &&
            (city_list[city].buildings[building_data[producing].building_2] == 1 || city_list[city].buildings[building_data[producing].building_2] == 0)) {
        } else {
            Stop_Producing(city);
        }
    }
}
/* Stops what the city is producing: for the human player, a production report says it "can no
   longer produce" it (or, the 20 reports full, it turns to Housing); a computer player chooses anew (-4). */
void far Stop_Producing(int city)
{
    if (city_list[city].owner == human_player) {
        if (num_production_reports < 20) {
            production_reports[num_production_reports].city = city;
            production_reports[num_production_reports].producing = -city_list[city].producing;
            num_production_reports = num_production_reports + 1;  /* ++ compiles differently */
        } else {
            city_list[city].producing = 2;
        }
    } else {
        city_list[city].producing = -4;
    }
}

/* Returns the gold a building sells back for: a third of its cost, half that for City Walls, at
   least 1. */
int far Get_Building_Sell_Price(int building)
{
    int price;

    price = building_data[building].cost / 3;
    if (building == 0x23) {
        price = price / 2;
    }
    if (price < 1) {
        price = 1;
    }
    return price;
}

int far FUN_3EF60(int a, int b)
{
    int v;
    int limit;
    int ok;

    v = FUN_42BB1(city_list[b].producing, b);
    limit = wizard_records[a].gold;
    if (v <= limit) {
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}

void far FUN_3EFB1(int a, int b)
{
    int cost;

    cost = FUN_3F007(b);
    wizard_records[a].gold -= cost;
    city_list[b].production_accumulated += FUN_42BB1(city_list[b].producing, b);
}
int far FUN_3F007(int a)
{
    int v;

    v = FUN_42BB1(city_list[a].producing, a);
    if (city_list[a].production_accumulated < 1) {
        v = v * 4;
    } else if (city_list[a].production_accumulated >= v / 2) {
        v = v * 2;
    } else {
        v = v * 3;
    }
    return v;
}

void far FUN_3F079(int a, int x, int y)
{
    int k;
    int d1;
    int d2;
    int vals[5];
    int pos;
    int v;
    int i;

    d1 = abs(city_list[a].food - city_list[a].population);
    d2 = abs(city_list[a].gold - city_list[a].maintenance);
    vals[0] = city_list[a].food + 1;
    vals[1] = city_list[a].production;
    vals[3] = city_list[a].power;
    vals[4] = city_list[a].research;
    if (city_list[a].gold >= city_list[a].maintenance) {
        vals[2] = city_list[a].maintenance +
                  abs(city_list[a].gold - city_list[a].maintenance);
    } else {
        vals[2] = city_list[a].gold +
                  abs(city_list[a].gold - city_list[a].maintenance);
    }
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 0:
            if (city_list[a].population >= city_list[a].food) {
                v = city_list[a].food;
            } else {
                v = city_list[a].population;
            }
            pos = x;
            FUN_3FA07(&pos, y + i * 8, vals[i], v, resource_ten_pictures[i], resource_one_pictures[i]);
            if (v > 0) {
                pos = pos + 6;
            }
            city_resource_controls[0] = Add_Click_Area(x, y + i * 8, pos, y + i * 8 + 7, "", -1);
            k = pos;
            if (city_list[a].food >= city_list[a].population) {
                FUN_3FA07(&pos, y + i * 8, vals[i], d1, resource_ten_pictures[i], resource_one_pictures[i]);
            } else {
                FUN_3FA07(&pos, y + i * 8, vals[i], d1, food_deficit_ten_picture, food_deficit_one_picture);
            }
            city_resource_controls[1] = Add_Click_Area(k, y + i * 8, 0x84, y + i * 8 + 7, "", -1);
            break;
        case 2:
            pos = x;
            if (city_list[a].gold >= city_list[a].maintenance) {
                v = city_list[a].maintenance;
            } else {
                v = city_list[a].gold;
            }
            FUN_3FA07(&pos, y + i * 8, vals[i], v, resource_ten_pictures[i], resource_one_pictures[i]);
            if (v > 0) {
                pos = pos + 5;
            }
            city_resource_controls[3] = Add_Click_Area(x, y + i * 8, pos, y + i * 8 + 7, "", -1);
            v = abs(city_list[a].gold - city_list[a].maintenance);
            k = pos;
            if (city_list[a].gold >= city_list[a].maintenance) {
                FUN_3FA07(&pos, y + i * 8, vals[i], v, resource_ten_pictures[i], resource_one_pictures[i]);
            } else {
                FUN_3FA07(&pos, y + i * 8, vals[i], v, gold_deficit_ten_picture, gold_deficit_one_picture);
            }
            city_resource_controls[4] = Add_Click_Area(k, y + i * 8, 0x84, y + i * 8 + 7, "", -1);
            break;
        default:
            pos = x;
            FUN_3FA07(&pos, y + i * 8, vals[i], vals[i], resource_ten_pictures[i], resource_one_pictures[i]);
            switch (i) {
            case 1:
                k = 2;
                break;
            case 3:
                k = 5;
                break;
            case 4:
                k = 6;
                break;
            }
            city_resource_controls[k] = Add_Click_Area(x, y + i * 8, 0x84, y + i * 8 + 7, "", -1);
            break;
        }
    }
}
void far FUN_3F5E1(int a, int x, int y)
{
    int d1;
    int d2;
    int vals[5];
    int pos;
    int v;
    int i;

    d1 = abs(city_list[a].food - city_list[a].population);
    d2 = abs(city_list[a].gold - city_list[a].maintenance);
    vals[0] = city_list[a].food + 1;
    vals[1] = city_list[a].production;
    vals[3] = city_list[a].power;
    vals[4] = city_list[a].research;
    if (city_list[a].gold >= city_list[a].maintenance) {
        vals[2] = city_list[a].maintenance +
                  abs(city_list[a].gold - city_list[a].maintenance);
    } else {
        vals[2] = city_list[a].gold +
                  abs(city_list[a].gold - city_list[a].maintenance);
    }
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 0:
            if (city_list[a].population >= city_list[a].food) {
                v = city_list[a].food;
            } else {
                v = city_list[a].population;
            }
            pos = x;
            FUN_3FA07(&pos, y + i * 8, vals[i], v, resource_ten_pictures[i], resource_one_pictures[i]);
            if (v > 0) {
                pos = pos + 6;
            }
            if (city_list[a].food >= city_list[a].population) {
                FUN_3FA07(&pos, y + i * 8, vals[i], d1, resource_ten_pictures[i], resource_one_pictures[i]);
            } else {
                FUN_3FA07(&pos, y + i * 8, vals[i], d1, food_deficit_ten_picture, food_deficit_one_picture);
            }
            break;
        case 2:
            pos = x;
            if (city_list[a].gold >= city_list[a].maintenance) {
                v = city_list[a].maintenance;
            } else {
                v = city_list[a].gold;
            }
            FUN_3FA07(&pos, y + i * 8, vals[i], v, resource_ten_pictures[i], resource_one_pictures[i]);
            if (v > 0) {
                pos = pos + 5;
            }
            v = abs(city_list[a].gold - city_list[a].maintenance);
            if (city_list[a].gold >= city_list[a].maintenance) {
                FUN_3FA07(&pos, y + i * 8, vals[i], v, resource_ten_pictures[i], resource_one_pictures[i]);
            } else {
                FUN_3FA07(&pos, y + i * 8, vals[i], v, gold_deficit_ten_picture, gold_deficit_one_picture);
            }
            break;
        default:
            pos = x;
            FUN_3FA07(&pos, y + i * 8, vals[i], vals[i], resource_ten_pictures[i], resource_one_pictures[i]);
            break;
        }
    }
}

void far FUN_3FA07(int *pos, int y, int a, int b, int c1, int c2)
{
    int x;
    int done;
    int t;
    int i;
    int used;
    int gap;
    int step;

    x = *pos;
    gap = 0;
    used = 0;
    if (a / 10 > 0) {
        step = 14;
        done = 0;
        t = a / 10;
        while (done == 0) {
            if (t * step > 0x4F) {
                step--;
            } else {
                done = 1;
            }
            if (step < 4) {
                done = 1;
            }
        }
        for (i = 0; i < b / 10; i++) {
            FUN_13913(x + i * step, y, c1);
        }
        if (b / 10 > 0) {
            x = x + (b / 10) * step + 1;
            gap = 0;
        }
        t = (b / 10) * 10;
        a = a - t;
        b = b - t;
        used = x - *pos;
    }
    if (a > 0) {
        step = 8;
        done = 0;
        t = a;
        while (done == 0) {
            if (t * step > 0x7D - used) {
                step--;
            } else {
                done = 1;
            }
            if (step < 3) {
                done = 1;
            }
        }
        for (i = 0; i < b; i++) {
            FUN_13913(x + i * step, y, c2);
        }
        if (b > 0) {
            x = x + b * step;
            gap = 8 - step;
        }
    }
    *pos = x + gap;
}

void far FUN_3FB79(int a)
{
    int x;
    int i;
    int x0;
    int y0;
    int step;
    int y;
    int n;
    int full;
    int part;
    int ten;
    int cols;

    x0 = 0x106;
    y0 = 0x97;
    step = 5;
    ten = 10;
    cols = 10;
    full = city_list[a].production_accumulated / ten;
    part = city_list[a].production_accumulated % ten;
    n = FUN_C1257(a) / ten;
    if (n == 0) {
        n = 1;
    }
    if (n > 50) {
        step = 2;
        cols = 20;
    }
    for (i = 0; i < n; i++) {
        x = x0 + (i % cols) * step;
        y = y0 + (i / cols) * 6;
        if (i < full) {
            FUN_13913(x, y, production_filled_picture);
        } else {
            FUN_13913(x, y, production_empty_picture);
            if (i == full && part > 0) {
                part = part / 2;
                Set_Window(0, 0, x + part, 0xC7);
                FUN_13A01(x, y, production_filled_picture);
                Reset_Window();
            }
        }
    }
}

/* Lists the city spells on a city into spells and their casters' wizard indices into owners
   (10 for Nightshade, which no wizard casts), sorted by owner, highest first; *count gets their number. */
void far List_City_Spells(int city, int *spells, int *owners, int *count)
{
    int pass;
    int city_owner; /* unused, but loaded */
    signed char far *casters; /* read signed, as the compare's code shows */
    int i;
    int n;

    city_owner = city_list[city].owner;
    casters = (signed char far *)city_list[city].city_spells;
    n = 0;
    for (i = 0; i < 26; i++) {
        if (casters[i] > 0) {
            spells[n] = i;
            if (!stricmp(city_spell_names[i], "Nightshade")) {
                owners[n] = 10;
            } else {
                owners[n] = casters[i] - 1;
            }
            n++;
        }
    }
    *count = n;
    for (pass = 0; pass < n; pass++) {
        for (i = 0; i < n - 1; i++) {
            if (owners[i] < owners[i + 1]) {
                Swap_Ints(&owners[i], &owners[i + 1]);
                Swap_Ints(&spells[i], &spells[i + 1]);
            }
        }
    }
}

/* Fills the shown list of city spells for cur_city (city, city view and outpost screens),
   showing it from the top, with scroll arrows when it holds more than the 6 shown. */
void far Fill_City_Spell_List(void)
{
    List_City_Spells(cur_city, city_spell_list, city_spell_owners, &num_city_spells);
    first_shown_city_spell = 0;
    city_spells_scroll = 0;
    if (num_city_spells > 6) {
        city_spells_scroll = 1;
    }
}

void far FUN_3FDDD(int a, int b)
{
    char buf[6];
    char colors[6];
    unsigned char c;
    int i;
    int j;

    colors[0] = 0xDE;
    colors[1] = 0x4F;
    colors[2] = 0x7F;
    colors[3] = 0xC9;
    colors[4] = 0xD3;
    colors[5] = 0x32;
    for (i = 0; i < num_shown_city_spells; i++) {
        if (((int *)city_spell_owners)[i + first_shown_city_spell] == 10) {
            for (j = 0; j < 6; j++) {
                buf[j] = 1;
            }
        } else {
            if (((int *)city_spell_owners)[i + first_shown_city_spell] == 5) {
                wizard_records[5].banner = 5;
            }
            c = wizard_records[((int *)city_spell_owners)[i + first_shown_city_spell]].banner;
            for (j = 0; j < 6; j++) {
                buf[j] = colors[c];
            }
        }
        Set_Font_Colors(0, buf);
        Set_Font_Style_Shadow_Up(1, 0xF, 0, 0);
        Set_Text_Shadow_Color(6);
        Set_Text_Background_Color(7);
        Set_Font_Space_Width(1);
        Draw_String(a, b + i * 7, city_spell_names[((int *)city_spell_list)[i + first_shown_city_spell]]);
    }
}

void far FUN_3FEF6(int a, int b)
{
    int i;

    city_spells_up_control = -1000;
    city_spells_down_control = -1000;
    if (city_spells_scroll == 1) {
        city_spells_up_control = FUN_1DB79(a + 0x3E, b - 1, "", city_spells_up_arrow_picture, "", -1);
        city_spells_down_control = FUN_1DB79(a + 0x3E, b + 0x22, "", city_spells_down_arrow_picture, "", -1);
    }
    num_shown_city_spells = 0;
    num_shown_city_spells = num_city_spells - first_shown_city_spell;
    if (num_shown_city_spells > 6) {
        num_shown_city_spells = 6;
    }
    if (num_shown_city_spells <= 0) {
        first_shown_city_spell = 0;
        num_shown_city_spells = num_city_spells - first_shown_city_spell;
        if (num_shown_city_spells > 6) {
            num_shown_city_spells = 6;
        }
    }
    for (i = 0; i < num_shown_city_spells; i++) {
        ((int *)city_spell_controls)[i] = Add_Click_Area(a, b + i * 7, a + 0x3C, i * 7 + b + 6, "", -1);
    }
}

void far FUN_3FFED(int a, int x, int y)
{
    int i;
    int n;
    int v1;
    int step;
    int gap;
    int v2;
    int dx;

    v1 = FUN_C1A99(a);
    v2 = City_Rebels(a);
    if (city_list[a].farmers < v1) {
        city_list[a].farmers = v1;
    }
    if (city_list[a].farmers > city_list[a].population - v2) {
        city_list[a].farmers = city_list[a].population - v2;
    }
    n = city_list[a].farmers;
    step = 9;
    if (city_list[a].population > 0x13) {
        step = 8;
    }
    dx = 0;
    gap = 0;
    if (city_list[a].population == 1) {
        gap = 1;
    }
    for (i = 0; i < n; i++) {
        if (i == v1 && gap == 0) {
            dx += 4;
            gap = 1;
        }
        FUN_13913(x + dx, y, farmer_pictures[city_list[a].race]);
        dx += step;
    }
    if (gap == 0) {
        dx += 4;
    }
    for (i = 0; city_list[a].population - n - v2 > i; i++) {
        FUN_13913(x + dx, y, worker_pictures[city_list[a].race]);
        dx += step;
    }
    dx += 4;
    for (i = 0; i < v2; i++) {
        FUN_13913(x + dx, y - 2, rebel_pictures[city_list[a].race]);
        dx += step;
    }
}

void far FUN_401DF(int a, int x, int y)
{
    int i;
    int x1;
    int y1;
    int x2;
    int y2;
    int v1;
    int step;
    int gap;
    int n;
    int v2;
    int dx;

    v1 = FUN_C1A99(a);
    v2 = City_Rebels(a);
    if (city_list[a].farmers < v1) {
        city_list[a].farmers = v1;
    }
    if (city_list[a].farmers > city_list[a].population - v2) {
        city_list[a].farmers = city_list[a].population - v2;
    }
    step = 9;
    if (city_list[a].population > 0x13) {
        step = 8;
    }
    dx = 0;
    n = city_list[a].farmers;
    gap = 0;
    if (city_list[a].population == 1) {
        gap = 1;
    }
    for (i = 0; city_list[a].population - v2 > i; i++) {
        if (i == v1 && gap == 0) {
            dx += 4;
            gap = 1;
        }
        if (i == n && gap == 0) {
            dx += 4;
            gap = 1;
        }
        x1 = x + dx;
        y1 = y;
        x2 = x1 + 9;
        y2 = y1 + 14;
        ((int *)townsfolk_controls)[i] = Add_Click_Area(x1, y1, x2, y2, "", -1);
        dx += step;
    }
}

/* Gives the box of the idx-th unit in the city screen's grid of units, five to a row. */
void far Get_City_Unit_Box(int idx, int *x1, int *y1, int *x2, int *y2)
{
    *x1 = city_unit_grid_left + (idx % 5) * 20;
    *y1 = city_unit_grid_top + (idx / 5) * 17;
    *x2 = *x1 + 17;
    *y2 = *y1 + 15;
}

/* At a turn's end: lets the human player's cities sell again, and takes away every building sold
   or destroyed this turn, giving back the building it replaced. */
void far Clear_Sold_Buildings(void)
{
    int city;
    int building;

    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == human_player) {
            city_list[city].sold_building = 0;
        }
        for (building = 0; building < 0x24; building++) {
            if (city_list[city].buildings[building] == 2) {
                if (building_data[building].replaces != -1) {
                    city_list[city].buildings[building_data[building].replaces] = 1;
                }
                city_list[city].buildings[building] = -1;
            }
        }
    }
}

/* Adds amount (or takes away, when negative) to the player's gold, up to 30000. */
void far Add_Gold(int player, int amount)
{
    if (wizard_records[player].gold >= 30000) {
        if (amount < 0) {
            wizard_records[player].gold += amount;
        } else {
            wizard_records[player].gold = 30000;
        }
    } else if (30000 - wizard_records[player].gold < amount) {
        wizard_records[player].gold = 30000;
    } else {
        wizard_records[player].gold += amount;
    }
}

/* Adds amount (or takes away, when negative) to the player's mana, up to 30000. */
void far Add_Mana(int player, int amount)
{
    if (wizard_records[player].mana >= 30000) {
        if (amount < 0) {
            wizard_records[player].mana += amount;
        } else {
            wizard_records[player].mana = 30000;
        }
    } else if (30000 - wizard_records[player].mana < amount) {
        wizard_records[player].mana = 30000;
    } else {
        wizard_records[player].mana += amount;
    }
}

/* Returns the help entry (a record of HELP.LBX entry 2) for a city spell, a city_spells index;
   -1 for none. */
int far Get_City_Spell_Help_Entry(int city_spell)
{
    switch (city_spell) {
    case 0:
        return 0x57;
    case 1:
        return 0x6E;
    case 2:
        return 0xA3;
    case 3:
        return 0xB7;
    case 4:
        return 0xBE;
    case 5:
        return 0xC4;
    case 6:
        return 0xB9;
    case 7:
        return 0xBD;
    case 8:
        return 0x4D;
    /* 9 to 13 share one entry; each case jumps to it, as the bytes show, rather than falling through */
    case 9:
        goto common;
    case 10:
        goto common;
    case 11:
        goto common;
    case 12:
        goto common;
    case 13:
    common:
        return 0x48;
    case 14:
        return 0x0C;
    case 15:
        return 0x25;
    case 16:
        return 0x94;
    case 17:
        return 0x1D;
    case 18:
        return 0x98;
    case 19:
        return 0x91;
    case 20:
        return 0x99;
    case 21:
        return 0x8B;
    case 22:
        return 0x9B;
    case 23:
        return 0xB2;
    case 24:
        return 0x92;
    case 25:
        return 0x2FE;
    default:
        return -1;
    }
}

/* Makes a name possessive: appends "'" after a final s, else "'s". */
void far Append_Possessive(char *name)
{
    int len;

    len = strlen(name);
    if (name[len - 1] == 's' || name[len - 1] == 'S') {
        strcat(name, "'");
    } else {
        strcat(name, "'s");
    }
}

void far FUN_4065A(int page)
{
    int done;
    int input;
    int cancel;
    int toggle;
    int full;
    register int i;
    register int base;

    breakdown_page = page;
    text_buf = FUN_07AD2(80);
    text_part_buf = FUN_07B09(80);
    breakdown_amounts = FUN_07B09(100);
    for (i = 0; i < 0xF; i++) {
        breakdown_labels[i] = FUN_07B09(50);
    }
    breakdown_top_picture = FUN_08266("HELP", 0, screen_space);
    breakdown_bottom_picture = FUN_08283("HELP", 1, screen_space);
    Clear_Controls();
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    ((void (far *)(void (far *)(void)))Set_Redraw_Routine)(FUN_40A89);
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    full = 0;
    breakdown_first_row = 0;
    num_breakdown_rows = 0;
    switch (breakdown_page) {
    case 0:
    case 1:
        base = 0;
        for (i = 0; i < 0xF; i++) {
            FUN_08C3F("LISTDAT", 0, text_buf, base + i, 1, 200);
            strcpy(breakdown_labels[i], text_buf);
        }
        FUN_C308C(cur_city, breakdown_amounts);
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case 2:
        base = 0xF;
        for (i = 0; i < 0xF; i++) {
            FUN_08C3F("LISTDAT", 0, text_buf, base + i, 1, 200);
            strcpy(breakdown_labels[i], text_buf);
        }
        FUN_C38C0(cur_city, breakdown_amounts);
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case 4:
        base = 0x1E;
        for (i = 0; i < 0xF; i++) {
            FUN_08C3F("LISTDAT", 0, text_buf, base + i, 1, 200);
            strcpy(breakdown_labels[i], text_buf);
        }
        FUN_C33BD(cur_city, breakdown_amounts);
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case 5:
        base = 0x2D;
        for (i = 0; i < 0xF; i++) {
            FUN_08C3F("LISTDAT", 0, text_buf, base + i, 1, 200);
            strcpy(breakdown_labels[i], text_buf);
        }
        FUN_C3E0C(cur_city, breakdown_amounts);
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case 6:
        base = 0x3C;
        for (i = 0; i < 0xF; i++) {
            FUN_08C3F("LISTDAT", 0, text_buf, base + i, 1, 200);
            strcpy(breakdown_labels[i], text_buf);
        }
        FUN_C3CF3(cur_city, breakdown_amounts);
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    }
    if (breakdown_page == 3) {
        num_breakdown_rows = 0;
        for (i = 1; i < 0x24; i++) {
            if (city_list[cur_city].buildings[i] == 1 || city_list[cur_city].buildings[i] == 0) {
                breakdown_amounts[num_breakdown_rows] = i;
                num_breakdown_rows++;
            }
        }
        if (num_breakdown_rows > 0x11) {
            full = 1;
        }
    }
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        toggle = -1000;
        if (full == 1) {
            toggle = Add_Click_Area(0xD9, 0xA6, 0xF0, 0xAF, "M", -1);
        }
        cancel = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
        input = FUN_1FC38();
        if (input == cancel) {
            done = 1;
        }
        if (input == toggle) {
            if (breakdown_first_row == 0) {
                breakdown_first_row = 0x11;
            } else {
                breakdown_first_row = 0;
            }
        }
        if (done == 0) {
            FUN_40A89();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Controls();
    Clear_Help_Regions();
    Disable_Redraw_Routine();
}
void far FUN_40A89(void)
{
    int px;
    int x;
    int y;
    int h;
    int y2;
    int cur;
    int save;
    int max;
    int n;
    int v;
    register int i;
    register int row;

    n = num_breakdown_rows;
    if (n > 0x11) {
        n = 0x11;
    }
    h = n * 8 + 0xF;
    x = 0x32;
    y = 100 - (h + 0x30) / 2;
    y2 = y + h + 0x17;
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Set_Window(0, 0, 0x13F, y2);
    FUN_13A01(x, y, breakdown_top_picture);
    Reset_Window();
    FUN_13A01(x, y + h + 0x18, breakdown_bottom_picture);
    row = y + 0x1A;
    Set_Font_Colors(4, help_title_colors);
    switch (breakdown_page) {
    case 0:
    case 1:
        Draw_String_Centered(x + 0x67, row, "Food");
        row += 0xC;
        Set_Font_Colors(1, help_text_colors);
        cur = 0;
        max = 0;
        save = row;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = x + 0x14;
                n = abs(breakdown_amounts[i]);
                if (breakdown_amounts[i] < 0) {
                    cur = FUN_41577(px, row - 1, n, food_deficit_one_picture, food_deficit_ten_picture);
                } else {
                    cur = FUN_41577(px, row - 1, n, resource_one_pictures[0], resource_ten_pictures[0]);
                }
                if (cur > max) {
                    max = cur;
                }
                row += 8;
            }
        }
        row = save;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = max;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == 1 && city_list[cur_city].buildings[0x29 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 2 && city_list[cur_city].buildings[0x3C - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 3 && city_list[cur_city].buildings[0x3D - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 4 && city_list[cur_city].buildings[0x3E - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(px, row, text_buf);
                row += 8;
            }
        }
        break;
    case 2:
        Draw_String_Centered(x + 0x67, row, "Production");
        row += 0xC;
        Set_Font_Colors(1, help_text_colors);
        cur = 0;
        max = 0;
        save = row;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = x + 0x14;
                n = abs(breakdown_amounts[i]);
                cur = FUN_41577(px, row - 1, n, resource_one_pictures[1], resource_ten_pictures[1]);
                if (cur > max) {
                    max = cur;
                }
                row += 8;
            }
        }
        row = save;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = max;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == 3 && city_list[cur_city].buildings[0x2E - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 4 && city_list[cur_city].buildings[0x3E - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 5 && city_list[cur_city].buildings[0x41 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 6 && city_list[cur_city].buildings[0x40 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(px, row, text_buf);
                row += 8;
            }
        }
        break;
    case 3:
        Draw_String_Centered(x + 0x67, row, "Building Maintenance");
        row += 0xC;
        Set_Font_Colors(1, help_text_colors);
        n = num_breakdown_rows;
        if (n > 0x11) {
            Draw_String(0xD9, 0xA7, "More");
            n = 0x11;
        }
        cur = 0;
        max = 0;
        save = row;
        for (i = 0; i < n && breakdown_first_row + i < num_breakdown_rows; i++) {
            px = x + 0x14;
            v = abs(building_data[breakdown_amounts[breakdown_first_row + i]].maintenance);
            cur = FUN_41577(px, row - 1, v, resource_one_pictures[2], resource_ten_pictures[2]);
            if (cur > max) {
                max = cur;
            }
            row += 8;
        }
        row = save;
        for (i = 0; i < n && breakdown_first_row + i < num_breakdown_rows; i++) {
            px = max;
            Far_String_Copy(text_part_buf, 0, &building_data[breakdown_amounts[breakdown_first_row + i]]);
            strcpy(text_buf, text_part_buf);
            if (city_list[cur_city].buildings[breakdown_amounts[breakdown_first_row + i]] == 0) {
                strcat(text_buf, " (Replaced)");
            }
            Draw_String(px, row, text_buf);
            row += 8;
        }
        break;
    case 4:
        Draw_String_Centered(x + 0x67, row, "Gold");
        row += 0xC;
        Set_Font_Colors(1, help_text_colors);
        cur = 0;
        max = 0;
        save = row;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = x + 0x14;
                n = abs(breakdown_amounts[i]);
                cur = FUN_41577(px, row - 1, n, resource_one_pictures[2], resource_ten_pictures[2]);
                if (cur > max) {
                    max = cur;
                }
                row += 8;
            }
        }
        row = save;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = max;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == 5 && city_list[cur_city].buildings[0x41 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 7 && city_list[cur_city].buildings[0x39 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 8 && city_list[cur_city].buildings[0x3A - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 9 && city_list[cur_city].buildings[0x3B - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(px, row, text_buf);
                row += 8;
            }
        }
        break;
    case 5:
        Draw_String_Centered(x + 0x67, row, "Magical Power");
        row += 0xC;
        Set_Font_Colors(1, help_text_colors);
        cur = 0;
        max = 0;
        save = row;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = x + 0x14;
                if (i == 7 && (city_list[cur_city].buildings[0x34 - 0x1F] == 0 ||
                               city_list[cur_city].buildings[0x34 - 0x1F] == 1)) {
                    Draw_String(px - 4, row, "-");
                }
                n = abs(breakdown_amounts[i]);
                cur = FUN_41577(px, row - 1, n, resource_one_pictures[3], resource_ten_pictures[3]);
                if (cur > max) {
                    max = cur;
                }
                row += 8;
            }
        }
        row = save;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = max;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == 2 && city_list[cur_city].buildings[0x35 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 3 && city_list[cur_city].buildings[0x36 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 4 && city_list[cur_city].buildings[0x37 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 5 && city_list[cur_city].buildings[0x38 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 6 && city_list[cur_city].buildings[0x32 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 7 && city_list[cur_city].buildings[0x34 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 0xC && city_list[cur_city].buildings[0x41 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(px, row, text_buf);
                row += 8;
            }
        }
        break;
    case 6:
        Draw_String_Centered(x + 0x67, row, "Spell Research");
        row += 0xC;
        Set_Font_Colors(1, help_text_colors);
        cur = 0;
        max = 0;
        save = row;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = x + 0x14;
                n = abs(breakdown_amounts[i]);
                cur = FUN_41577(px, row - 1, n, resource_one_pictures[4], resource_ten_pictures[4]);
                if (cur > max) {
                    max = cur;
                }
                row += 8;
            }
        }
        row = save;
        for (i = 0; i < 0xF; i++) {
            if (breakdown_amounts[i] != 0) {
                px = max;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == 0 && city_list[cur_city].buildings[0x2F - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 1 && city_list[cur_city].buildings[0x30 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 2 && city_list[cur_city].buildings[0x33 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == 3 && city_list[cur_city].buildings[0x34 - 0x1F] == 0) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(px, row, text_buf);
                row += 8;
            }
        }
        break;
    }
}
int far FUN_41577(int x, int y, int n, int c2, int c1)
{
    int step;
    int tens;
    int i;

    tens = n / 10;
    if (tens > 0) {
        step = 8;
        for (i = 0; i < tens; i++) {
            FUN_13913(x + i * step, y, c1);
        }
        x = x + tens * step + 6;
        n = n - tens * 10;
    }
    if (n > 0) {
        if (n > 3) {
            step = 6;
        } else {
            step = 8;
        }
        for (i = 0; i < n; i++) {
            FUN_13913(x + i * step, y, c2);
        }
        x = x + n * step + 4;
    }
    return x;
}








