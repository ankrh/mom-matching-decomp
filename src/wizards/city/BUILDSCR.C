/*
   The city's build screen, where the player chooses what a city is producing, and what a city
   may build: the choices it lists, the terrain and race a building needs, and the production
   and turns left to finish it.
 */
#include "GLOBALS.H"
char *building_description;  /* the BUILDESC record of the chosen building, 200 bytes */
void *unused_build_unused_buf;
struct Ability_List *build_abilities;
int *build_choices;  /* MAX_BUILD_CHOICES entries: a building index, or a unit type + PRODUCING_UNIT */
int city_garrison_full;  /* 1 when the city already holds 9 units */
int num_unit_choices;  /* units come first in build_choices */
int num_supported_choices;  /* choices from here on are refused for lack of population */
int num_build_choices;
int build_item_picture_buf;  /* segment of a 30-paragraph block of screen_space that item pictures are drawn in */
int unused_C004;
int build_ok_control;
int build_cancel_control;
char unused_C00A[4];
int unused_group_list_control;
int group_list_escape_control;
int *build_choice_controls;  /* one per entry of build_choices */
int building_column_y;
int building_column_x;
int build_row_spacing;  /* pixels from one row to the next */
int unit_column_y;
int unit_column_x;
int build_unused_y2;
int build_unused_x2;
int build_unused_y1;
int build_unused_x1;
int build_row_height;  /* pixels */
int build_row_width;  /* pixels */
char unused_C02A[2];
int build_choice_idx;  /* index into build_choices */
char unused_C02E[12];
int build_screen_y;
int build_screen_x;

/* Runs the build screen for city cur_city: lists what it can build, shows the chosen choice, and
   sets the city's producing on Ok or on a second click of the chosen choice.
   Changed in CP 1.60 (W040FIX): a city that already holds 9 units may still choose a unit to build,
   with no warning and units not shown grayed. */
void far Run_Build_Screen(void)
{
    int unused_hovered, input, skip_draw, choice, chosen, num_shown, unused_first_frame, escape_control;
    int num_garrison, garrison[MAX_STACK_UNITS];
    register int i, done;

    Load_Pictures_For_Unit_View();
    Clear_Help_Regions();
    build_screen_x = 0;
    build_screen_y = 0;
    build_row_width = 74;
    build_row_height = 11;
    build_row_spacing = 14;
    build_unused_x1 = 90;
    build_unused_y1 = 28;
    build_unused_x2 = 102;
    build_unused_y2 = 55;
    unit_column_x = build_screen_x + 240;
    unit_column_y = build_screen_y + 4;
    building_column_x = build_screen_x;
    building_column_y = build_screen_y + 4;
    Set_Build_Screen_Help();
    Allocate_Build_Screen_Buffers();
    List_Build_Choices(cur_city, &num_build_choices, &num_supported_choices, &num_unit_choices, build_choices);
    List_City_Garrison(cur_city, &num_garrison, garrison);
    city_garrison_full = 0;
    if (num_garrison == MAX_STACK_UNITS)
        city_garrison_full = 1;
    choice = city_list[cur_city].producing;
    /* BUG: a city producing what the build screen no longer offers it, such as a building whose
       terrain it has lost to Corruption, opens the screen with another choice shown chosen, the
       place chosen on the last build screen or an entry past this city's list, and Ok sets the
       city producing that. build_choice_idx is set only when the city's producing is found in
       build_choices, and otherwise keeps its last value. */
    /* a click on a choice shows it, a second click on it builds it */
    for (i = 0; i < num_build_choices; i++) {
        if (build_choices[i] == choice) {
            build_choice_idx = i;
            break;
        }
    }
    chosen = build_choices[build_choice_idx];
    num_abilities = 0;
    if (build_choices[build_choice_idx] >= PRODUCING_UNIT) {
        choice = build_choices[build_choice_idx] - PRODUCING_UNIT;  /* now the unit type */
        Load_Battle_Unit_From_Unit_Type(choice, battle_unit);
        List_Unit_Type_Abilities(choice, build_abilities, &num_abilities);
    } else {
        Load_LBX_Records_To_Buffer("BUILDESC", 0, building_description, build_choices[build_choice_idx], 1,
            TEXT_RECORD_SIZE);
    }
    first_shown_ability = 0;
    abilities_scroll = 0;
    if (num_abilities > 9)
        abilities_scroll = 1;
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Build_Screen, 1);
    Load_Build_Choice_Figure();
    unused_C004 = 0;
    skip_draw = 0;
    unused_first_frame = 1;
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Load_Picture_Base_Palette(build_view_background_picture);
    Apply_Palette();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xFF);
    Build_Remap_Table_Range(0, 1);
    Draw_Rectangle_Effect(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, RECTANGLE_DARKEN);
    Save_Back_Page_To_Page_2();
    Set_Input_Delay(1);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_Build_Screen_Controls();
        escape_control = Add_Hotkey(HOTKEY_ESC);
        input = Get_Input();
        unused_hovered = Get_Hovered_Control();
        if (input == build_cancel_control || input == escape_control) {
            Play_Click_Sound();
            done = 1;
            cur_screen = SCREEN_CITY;
        }
        for (i = 0; i < num_build_choices; i++) {
            if (build_choice_controls[i] == input) {
                Play_Click_Sound();
                Clear_Help_Regions();
                if (i < num_supported_choices) {
                    if (city_garrison_full == 1 && i < num_unit_choices) {
                        strcpy(text_buf, "There are already too many units currently in the city.");
                        Show_Alt_Warning(text_buf);
                        Set_Redraw_Routine(Draw_Build_Screen, 1);
                        skip_draw = 1;
                    } else if (build_choice_idx == i) {
                        city_list[cur_city].producing = build_choices[build_choice_idx];
                        done = 1;
                        cur_screen = SCREEN_CITY;
                        Update_City_Economy(cur_city);
                    } else {
                        build_choice_idx = i;
                        chosen = build_choices[build_choice_idx];
                        skip_draw = 1;
                        Load_Build_Choice_Figure();
                        if (chosen < PRODUCING_UNIT)
                            Load_LBX_Records_To_Buffer("BUILDESC", 0, building_description,
                                build_choices[build_choice_idx], 1, TEXT_RECORD_SIZE);
                    }
                } else {
                    strcpy(text_buf, "There is not enough population to support new construction.");
                    Show_Alt_Warning(text_buf);
                    Set_Redraw_Routine(Draw_Build_Screen, 1);
                    skip_draw = 1;
                }
                Set_Build_Screen_Help();
                break;
            }
        }
        if (input == build_ok_control) {
            Play_Click_Sound();
            city_list[cur_city].producing = build_choices[build_choice_idx];
            done = 1;
            cur_screen = SCREEN_CITY;
            Update_City_Economy(cur_city);
        }
        Scroll_Unit_Abilities(input, &num_shown);
        if (done == 0 && skip_draw == 0) {
            Restore_Back_Page_From_Page_2();
            Draw_Build_Screen();
            Show_Back_Page();
            unused_first_frame = 0;
            Wait_Ticks_After_Mark(2);
        }
        skip_draw = 0;
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Clear_Controls();
    Reset_Window();
    if (build_screen_caller == BUILD_SCREEN_FROM_CITY_LIST)
        cur_screen = SCREEN_CITY_LIST;
    if (build_screen_caller == BUILD_SCREEN_FROM_CITY)
        cur_screen = SCREEN_CITY;
    screen_transition = TRANSITION_DISSOLVE;
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Shade_Remap_Table();
    Load_Pictures_For_Overland();
}

/* Allocates the build screen's buffers from the near heap: text_buf, the chosen unit's abilities,
   unused_build_unused_buf, the choices and their controls, and the chosen building's BUILDESC record. */
void far Allocate_Build_Screen_Buffers(void)
{
    text_buf = Near_Allocate_First(80);
    build_abilities = Near_Allocate_Next(sizeof(struct Ability_List));
    unused_build_unused_buf = Near_Allocate_Next(110);
    build_choices = Near_Allocate_Next(MAX_BUILD_CHOICES * sizeof(int));
    build_choice_controls = Near_Allocate_Next(50);
    building_description = Near_Allocate_Next(TEXT_RECORD_SIZE);
}

/* Empties screen_space down to a fresh build_item_picture_buf block and, when the build screen's
   chosen choice is a unit, loads that unit type's figure picture for the unit view to show. */
void far Load_Build_Choice_Figure(void)
{
    int unit_type;

    build_item_picture_buf = Allocate_First_Space_Block(screen_space, 30);
    if (build_choices[build_choice_idx] >= PRODUCING_UNIT) {
        unit_type = build_choices[build_choice_idx] - PRODUCING_UNIT;
        Load_Unit_Figure_Picture(unit_type, 1);
    }
}

/* Adds the build screen's controls: a click area and help for each choice's row (buildings in the
   left column, units in the right), the chosen unit's ability icons, and the Cancel and Ok buttons. */
void far Add_Build_Screen_Controls(void)
{
    int x, y, right, bottom, unused, unit_row;
    register int i, building_row;

    unused = 0;
    building_row = 0;
    unit_row = 0;
    for (i = 0; i < num_build_choices; i++) {
        if (build_choices[i] < PRODUCING_UNIT) {
            x = building_column_x;
            y = building_column_y + building_row * build_row_spacing;
            help_regions[building_row].help_entry = HELP_ON_BUILDING_OPTIONS;
            building_row++;
        } else {
            x = unit_column_x;
            y = unit_column_y + unit_row * build_row_spacing;
            help_regions[unit_row + 13].help_entry = HELP_ON_UNIT_OPTIONS;
            unit_row++;
        }
        right = build_row_width + x - 1;
        bottom = build_row_height + y - 1;
        build_choice_controls[i] = Add_Click_Area(x, y, right, bottom, "", -1);
    }
    Clear_Ability_Controls();
    if (build_choices[build_choice_idx] >= PRODUCING_UNIT) {
        Add_Ability_Controls(build_screen_x + 85, build_screen_y + 108, build_abilities, num_abilities,
            first_shown_ability);
        help_regions[38].help_entry = HELP_NONE;
        help_regions[39].help_entry = HELP_NONE;
        help_regions[40].help_entry = HELP_NONE;
        help_regions[41].help_entry = HELP_NONE;
        /* LATENT BUG: a unit with more than four abilities would, while chosen, give region 42
           the fifth's help instead of its own, and fill regions past the 43 in use with
           the rest. The loop runs to num_abilities, past the four ability regions 38-41, but no
           unit a city can build has more than four (Paladins have four). */
        for (i = 0; i < num_abilities; i++)
            help_regions[i + 38].help_entry = build_abilities->help_entries[i];
    }
    Set_Font(4, 4, 0, 0);
    Set_Text_Background_Color(0xCB);
    build_cancel_control = Add_Button(build_screen_x + 99, build_screen_y + 181, "Cancel",
        blank_button_picture, "C", -1);
    build_ok_control = NO_CONTROL;  /* at once overwritten, as in the original */
    build_ok_control = Add_Button(build_screen_x + 172, build_screen_y + 181, "Ok", blank_button_picture, "O", -1);
}

/* The build screen's redraw routine: draws the build screen on the back page. */
void far Draw_Build_Screen(void)
{
    Set_Draw_To_Back_Page();
    Draw_Build_Screen_Contents();
}

/* Draws the build screen: the chosen choice in the unit view (with its help), then each choice's row,
   buildings in the left column and units in the right, its name colored by whether it can be built. */
void far Draw_Build_Screen_Contents(void)
{
    int y, unused_x1, unused_y1, unused_x2, unused_y2, choice, unit_type, unit_row, building_row;
    char colors[6];
    register int i, x;

    x = build_screen_x;
    y = build_screen_y;
    unused_C004 = 0;
    unused_x1 = x + build_unused_x1;
    unused_y1 = y + build_unused_y1;
    Set_Font(2, 1, 0, 0);
    unused_x2 = x + build_unused_x2;
    unused_y2 = y + build_unused_y2;
    choice = build_choices[build_choice_idx];
    /* help for the unit view's parts: 28-30 a building's, 31-42 a unit's; 32 keeps what
       Set_Build_Screen_Help loaded, for both */
    if (choice >= PRODUCING_UNIT) {
        help_regions[28].help_entry = HELP_NONE;
        help_regions[29].help_entry = HELP_NONE;
        help_regions[30].help_entry = HELP_NONE;
        help_regions[31].help_entry = HELP_ON_UNIT_MOVES;
        help_regions[33].help_entry = HELP_ON_UNIT_MELEE;
        help_regions[34].help_entry = HELP_ON_UNIT_RANGE;
        help_regions[35].help_entry = HELP_ON_UNIT_ARMOR;
        help_regions[36].help_entry = HELP_ON_UNIT_RESISTANCE;
        help_regions[37].help_entry = HELP_ON_UNIT_HITS;
        help_regions[38].help_entry = HELP_NONE;
        help_regions[39].help_entry = HELP_NONE;
        help_regions[40].help_entry = HELP_NONE;
        help_regions[41].help_entry = HELP_NONE;
        help_regions[42].help_entry = HELP_ON_UNIT_UPKEEP;
        unit_type = choice - PRODUCING_UNIT;
        Load_Battle_Unit_From_Unit_Type(unit_type, battle_unit);
        List_Unit_Type_Abilities(unit_type, build_abilities, &num_abilities);
        Init_Build_View_Abilities(num_abilities);
    } else {
        help_regions[28].help_entry = HELP_ON_BUILDING_DESCRIPTION;
        help_regions[29].help_entry = HELP_ON_BUILDING_ALLOWS;
        help_regions[30].help_entry = HELP_ON_BUILDING_MAINTENANCE;
        help_regions[31].help_entry = HELP_NONE;
        help_regions[33].help_entry = HELP_NONE;
        help_regions[34].help_entry = HELP_NONE;
        help_regions[35].help_entry = HELP_NONE;
        help_regions[36].help_entry = HELP_NONE;
        help_regions[37].help_entry = HELP_NONE;
        help_regions[38].help_entry = HELP_NONE;
        help_regions[39].help_entry = HELP_NONE;
        help_regions[40].help_entry = HELP_NONE;
        help_regions[41].help_entry = HELP_NONE;
        help_regions[42].help_entry = HELP_NONE;
        Init_Build_View_Abilities(0);
    }
    Draw_Unit_View(build_screen_x + build_row_width, build_screen_y, UNIT_VIEW_BUILD, choice,
        build_abilities, num_abilities, build_item_picture_buf);
    unit_row = 0;
    building_row = 0;
    for (i = 0; i < num_build_choices; i++) {
        if (build_choices[i] < PRODUCING_UNIT) {
            x = building_column_x;
            y = building_column_y + building_row * build_row_spacing;
            Draw_Picture(x, y, build_building_row_picture);
            building_row++;
        } else {
            x = unit_column_x;
            y = unit_column_y + unit_row * build_row_spacing;
            Draw_Picture(x, y, build_unit_row_picture);
            unit_row++;
        }
        /* supported: the chosen one highlighted, units grayed while the city is full; else grayed */
        if (i < num_supported_choices) {
            colors[0] = 0xFB;
            colors[1] = 0x01;
            Set_Text_Shadow_Color(0xF4);
            if (i == build_choice_idx) {
                colors[0] = 0xF4;
                colors[1] = 0xFF;
                Set_Text_Shadow_Color(0xF8);
            }
            if (city_garrison_full == 1 && i < num_unit_choices) {
                colors[0] = 0x04;
                colors[1] = 0x05;
            }
        } else {
            colors[0] = 0xFB;
            colors[1] = 0x05;
            Set_Text_Shadow_Color(0xF4);
        }
        Set_Font_Colors(2, colors);
        Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
        Set_Font_Space_Width(1);
        if (build_choices[i] >= PRODUCING_UNIT) {
            unit_type = build_choices[i] - PRODUCING_UNIT;
            Draw_String(x + 3, y + 1, unit_types[unit_type].name);
        } else {
            /* its name, the record's first bytes */
            Draw_Far_String(x + 2, y + 1, building_data[build_choices[i]].name);
        }
    }
}

/* Lists in `list` (*count entries) what `building` allows in city cur_city, for the building view's
   "Allows": buildings needing it that the city's race may build, then normal unit types (+ PRODUCING_UNIT) of
   its race or of none (the ships and Catapult). */
void far List_Building_Allows(int building, int *count, int *list)
{
    int k, race, forbidden, terrain, allowed;
    int i;

    *count = 0;
    race = city_list[cur_city].race;
    for (i = 0; i < NUM_BUILDINGS; i++) {
        forbidden = 0;
        if (building_data[i].building_1_or_terrain == building || building_data[i].building_2 == building) {
            for (k = 0; k < race_types[race].num_forbidden_buildings; k++) {
                if (race_types[race].forbidden_buildings[k] == i) {
                    forbidden = 1;
                    break;
                }
            }
            if (forbidden == 0) {
                if (building_data[i].building_1_or_terrain > BUILDING_TERRAIN_NONE) {
                    /* needs a terrain: listed if the city has it and has not built `building` */
                    terrain = building_data[i].building_1_or_terrain;
                    if (City_Has_Building_Terrain(cur_city, terrain) == 1
                        && city_list[cur_city].buildings[building_data[i].building_2] != BUILT) {
                        list[*count] = i;
                        *count = *count + 1;
                    }
                } else {
                    allowed = Race_May_Build(building, i);
                    if (allowed != -1) {
                        list[*count] = allowed;
                        *count = *count + 1;
                    }
                }
            }
        }
    }
    /* units needing it, if the city has (in any state) one of the two buildings they need */
    for (i = UNIT_TRIREME; i < NUM_UNIT_TYPES; i++) {
        if ((unit_types[i].race == race || unit_types[i].race == RACE_NONE)
            && (unit_types[i].building_1_or_portrait == building || unit_types[i].building_2_or_slots == building)
            && (city_list[cur_city].buildings[unit_types[i].building_1_or_portrait] != NOT_BUILT
                || city_list[cur_city].buildings[unit_types[i].building_2_or_slots] != NOT_BUILT)) {
            list[*count] = i + PRODUCING_UNIT;
            *count = *count + 1;
        }
    }
}

/* Lists in `list` what the city may build: up to 12 normal unit types (+ PRODUCING_UNIT) of its race or of
   none (the ships and Catapult) whose two buildings it has, neither sold nor destroyed this turn, then up
   to 12 buildings it lacks (or lost this turn) that its race may build and whose needs it meets, at most 20
   choices in all. Recounts num_buildings. */
void far List_Build_Choices(int city, int *num_choices, int *num_supported, int *num_units, int *list)
{
    int k, terrain, forbidden, race, unused_num_built, first_building;
    int i, num_listed;

    race = city_list[city].race;
    num_listed = 0;
    city_list[city].num_buildings = 0;
    unused_num_built = 0;
    /* a building's state: NOT_BUILT, REPLACED, BUILT or SOLD */
    for (i = 1; i < NUM_BUILDINGS; i++) {
        if (city_list[city].buildings[i] != NOT_BUILT)
            city_list[city].num_buildings += 1;
        if (city_list[city].buildings[i] == BUILT)
            unused_num_built++;
    }
    for (i = UNIT_TRIREME; i < NUM_UNIT_TYPES && num_listed < MAX_UNIT_BUILD_CHOICES; i++) {
        if ((unit_types[i].race == race || unit_types[i].race == RACE_NONE)
            && unit_types[i].building_1_or_portrait != -1 && unit_types[i].building_2_or_slots != -1
            && city_list[city].buildings[unit_types[i].building_1_or_portrait] != NOT_BUILT
            && city_list[city].buildings[unit_types[i].building_1_or_portrait] != SOLD
            && city_list[city].buildings[unit_types[i].building_2_or_slots] != NOT_BUILT
            && city_list[city].buildings[unit_types[i].building_2_or_slots] != SOLD) {
            list[num_listed] = i + PRODUCING_UNIT;
            num_listed = num_listed + 1;
        }
    }
    if (num_listed > MAX_UNIT_BUILD_CHOICES - 1) {  /* 12 or more: list them again without Spearmen and Swordsmen */
        for (i = 0; i < num_listed; i++)
            list[i] = 0;
        num_listed = 0;
        for (i = UNIT_TRIREME; i < NUM_UNIT_TYPES && num_listed < MAX_UNIT_BUILD_CHOICES; i++) {
            if ((unit_types[i].race == race || unit_types[i].race == RACE_NONE)
                && unit_types[i].building_1_or_portrait != -1 && unit_types[i].building_2_or_slots != -1
                && city_list[city].buildings[unit_types[i].building_1_or_portrait] != NOT_BUILT
                && city_list[city].buildings[unit_types[i].building_1_or_portrait] != SOLD
                && city_list[city].buildings[unit_types[i].building_2_or_slots] != NOT_BUILT
                && city_list[city].buildings[unit_types[i].building_2_or_slots] != SOLD) {
                if (stricmp(unit_types[i].name, "Spearmen") == 0
                    || stricmp(unit_types[i].name, "Swordsmen") == 0)
                    continue;
                list[num_listed] = i + PRODUCING_UNIT;
                num_listed = num_listed + 1;
            }
        }
    }
    *num_supported = num_listed;
    *num_units = num_listed;
    first_building = num_listed;
    for (i = 1; i < NUM_BUILDINGS && num_listed < MAX_BUILD_CHOICES; i++) {
        forbidden = 0;
        if (city_list[city].buildings[i] == NOT_BUILT || city_list[city].buildings[i] == SOLD) {
            for (k = 0; k < race_types[race].num_forbidden_buildings; k++) {
                if (race_types[race].forbidden_buildings[k] == i) {
                    forbidden = 1;
                    break;
                }
            }
            if (forbidden == 0) {
                if (building_data[i].building_1_or_terrain > BUILDING_TERRAIN_NONE) {
                    terrain = building_data[i].building_1_or_terrain;
                    if (City_Has_Building_Terrain(city, terrain) == 1
                        && city_list[city].buildings[building_data[i].building_2] != NOT_BUILT
                        && city_list[city].buildings[building_data[i].building_2] != SOLD) {
                        list[num_listed] = i;
                        num_listed = num_listed + 1;
                    }
                } else {
                    if (city_list[city].buildings[building_data[i].building_1_or_terrain] != NOT_BUILT
                        && city_list[city].buildings[building_data[i].building_1_or_terrain] != SOLD
                        && city_list[city].buildings[building_data[i].building_2] != NOT_BUILT
                        && city_list[city].buildings[building_data[i].building_2] != SOLD) {
                        list[num_listed] = i;
                        num_listed = num_listed + 1;
                    }
                }
            }
        }
    }
    *num_supported = *num_supported + 2;  /* overwritten below: every choice is supported */
    first_building = num_listed - first_building;  /* now the number of buildings listed */
    if (first_building > 12) {
        first_building = first_building - 12;
        num_listed = num_listed - first_building;
    }
    *num_supported = num_listed;
    *num_choices = num_listed;
}

/* Returns 1 if the city has the terrain a building needs: for BUILDING_TERRAIN_WATER,
   ocean or shore on or next to its square; else that terrain on an uncorrupted square of its area. */
int far City_Has_Building_Terrain(int city, int terrain)
{
    int y, square_terrain, x, found, square_x, square_y, num_squares, first_x, first_y;
    int xs[MAX_AREA_SQUARES], ys[MAX_AREA_SQUARES];
    int i;

    found = 0;
    if (terrain == BUILDING_TERRAIN_WATER) {
        first_y = city_list[city].y - 1;
        /* BUG: a city on the map's top row counts as by the water with ocean or shore only two rows
           south of it, and may build a Ship Wright's Guild. The first of the three rows is moved from
           -1 to 0, but three are still searched, so row 2 is too. */
        if (first_y < 0) first_y = 0;
        first_x = city_list[city].x - 1;
        if (first_x < 0) first_x = first_x + MAP_WIDTH;
        for (y = first_y; y < first_y + 3; y++) {
            if (y < MAP_HEIGHT) {
                for (i = first_x; i < first_x + 3; i++) {
                    if (i >= MAP_WIDTH) x = i - MAP_WIDTH;
                    else x = i;
                    if (Wrapped_Square_Is_Ocean_Or_Shore(x, y, city_list[city].plane) == 1) {
                        found = 1;
                        break;  /* leaves only this row's loop */
                    }
                }
            }
        }
    } else {
        num_squares = List_Uncorrupted_City_Squares(city_list[city].x, city_list[city].y,
            city_list[city].plane, xs, ys);
        for (i = 0; i < num_squares && found == 0; i++) {
            square_x = xs[i];
            square_y = ys[i];
            square_terrain = Square_Building_Terrain(square_x, square_y, city_list[city].plane);
            if (square_terrain == terrain) found = 1;
        }
    }
    return found;
}

/* Returns the production the city still needs to finish `producing` (a building, or a unit type
   + PRODUCING_UNIT), counting what it has accumulated toward what it is producing now; 0 if that is enough. */
int far City_Production_Left(int producing, int city)
{
    int saved_producing;
    int left;

    left = 0;  /* never read, but in the original */
    saved_producing = city_list[city].producing;
    city_list[city].producing = producing;
    left = City_Production_Cost(city);
    left = left - city_list[city].production_accumulated;
    if (left < 0)
        left = 0;
    city_list[city].producing = saved_producing;
    return left;
}

/* Returns the turns the city needs to produce `left` more production, rounded up and at least 1;
   with no production, 1 if what it is producing is finished, else 999 (never). */
int far City_Production_Turns(int left, int city)
{
    int turns;

    turns = 0;  /* never read, but in the original */
    if (city_list[city].production > 0) {
        turns = left / city_list[city].production;
        if (left % city_list[city].production)
            turns++;
        if (turns == 0)
            turns = 1;
    } else if (City_Production_Left(city_list[city].producing, city) == 0) {
        turns = 1;
    } else {
        turns = 999;
    }
    return turns;
}

/* Returns `building` if the race of city cur_city may build it: neither it nor any building it
   needs, however indirectly, is forbidden to that race. Else -1, also when the city has already
   built both buildings it needs. */
int far Race_May_Build(int unused_need_of, int building)
{
    int result, race, allowed[NUM_BUILDINGS];  /* allowed: per building, 1 while the race may build it */
    int i, j;

    for (i = 0; i < NUM_BUILDINGS; i++)
        allowed[i] = 1;
    race = city_list[cur_city].race;
    result = -1;
    if (city_list[cur_city].buildings[building_data[building].building_1_or_terrain] != BUILT
        || city_list[cur_city].buildings[building_data[building].building_2] != BUILT) {
        for (j = 0; j < race_types[race].num_forbidden_buildings; j++)
            allowed[race_types[race].forbidden_buildings[j]] = 0;
        /* 50 passes carry a forbidden building on to every building that needs it */
        for (i = 0; i < 50; i++) {
            for (j = 0; j < NUM_BUILDINGS; j++) {
                if (building_data[j].building_1_or_terrain > BUILDING_TERRAIN_NONE) {
                    if (allowed[building_data[j].building_2] == 0)
                        allowed[j] = 0;
                } else {
                    if (allowed[building_data[j].building_1_or_terrain] == 0)
                        allowed[j] = 0;
                    if (allowed[building_data[j].building_2] == 0)
                        allowed[j] = 0;
                }
            }
        }
        if (allowed[building] == 1)
            result = building;
    }
    return result;
}
