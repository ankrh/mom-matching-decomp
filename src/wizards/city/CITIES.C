/*
 * Cities: founding, capturing, damaging and removing them, their spells, selling buildings and buying
 * production, the rows of resource icons, townsfolk and garrison on the city screen, the window that
 * breaks down a resource, and the view of another wizard's city.
 */
#include "GLOBALS.H"
char *text_part_buf;
char *text_buf;
char *breakdown_labels[NUM_BREAKDOWN_ROWS];
int *breakdown_amounts; /* a row's amount per label; on page 3 building indices */
int num_breakdown_rows;
int breakdown_first_row; /* BREAKDOWN_MAINTENANCE only: 0, or MAX_MAINTENANCE_ROWS after More */
int breakdown_bottom_picture;
int breakdown_top_picture;
int breakdown_page; /* a BREAKDOWN_ constant */
int *city_view_unit_controls;
int *city_view_units; /* unit_list indices */
int num_city_view_units;
int city_view_y;
int city_view_x;

/*
 * Runs the city view of cur_city (another wizard's from the main screen, any city from the spell
 * target screen): its visible units, city spells (the player's own can be turned off) and map.
 * Any other click closes it; "X" shows a debug dump of the city.
 */
void far Run_City_View_Screen(void)
{
    int done;
    int redraw;
    int close_control;
    int debug_hotkey;
    int x;
    int y;
    int input;
    int i;

    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Show_Back_Page();
    Set_Mouse_Regions(1, standard_mouse_regions);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_City_View_Screen, 1);
    city_view_x = 60;
    city_view_y = 0;
    Clear_Help_Regions();
    Set_City_View_Help();
    Allocate_City_View_Buffers();
    List_Owner_Units_At(city_list[cur_city].x, city_list[cur_city].y, city_list[cur_city].plane,
        city_list[cur_city].owner, &num_city_view_units, city_view_units);
    /* invisible units are not shown */
    i = 0;
    while (i < num_city_view_units) {
        if (Unit_Has_Invisibility(city_view_units[i]) == 1) {
            Near_Delete_Record(i, city_view_units, sizeof(int), num_city_view_units);
            num_city_view_units--;
        } else {
            i++;
        }
    }
    city_view_background_picture = Load_LBX_Entry_Into_Space("RELOAD", 26, screen_space);
    Fill_City_Spell_List();
    Update_City_Economy(cur_city);
    hovered_city_control = -1;
    num_city_view_areas = 0;
    Clear_Controls();
    Set_Input_Delay(1);
    redraw = 0;
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_City_Spell_List_Controls(city_view_x + 139, city_view_y + 51);
        Add_City_View_Area_Controls();
        for (i = 0; i < num_city_view_units; i++) {
            x = city_view_x + (i % 6) * 22 + 5;
            y = city_view_y + (i / 6) * 20 + 52;
            city_view_unit_controls[i] = Add_Click_Area(x, y, x + 19, y + 18, "", -1);
        }
        close_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        debug_hotkey = Add_Hotkey("X");
        input = Get_Input();
        hovered_city_control = Get_Hovered_Control();
        /* X, a debugging key: the city's number, place and buildings */
        if (input == debug_hotkey) {
            Draw_Debug_Labeled_Number(0, 0, cur_city, "city");
            Draw_Debug_Labeled_Number(0, 1, city_list[cur_city].x, "X");
            Draw_Debug_Labeled_Number(0, 2, city_list[cur_city].y, "Y");
            Draw_Debug_Labeled_Number(0, 3, city_list[cur_city].plane, "plane");
            for (i = 0; i < 20; i++) {
                Draw_Debug_Number(i, 4, city_list[cur_city].buildings[i]);
            }
            for (i = 20; i < NUM_BUILDINGS; i++) {
                Draw_Debug_Number(i - 20, 5, city_list[cur_city].buildings[i]);
            }
        }
        if (abs(input) == close_control) {
            Play_Click_Sound();
            done = 1;
        }
        for (i = 0; i < num_city_view_units; i++) {
            if (city_view_unit_controls[i] == input) {
                Play_Click_Sound();
                done = -1;
            }
        }
        for (i = 0; i < num_city_view_area_controls; i++) {
            if (city_view_area_controls[i] == input) {
                Play_Click_Sound();
                done = -1;
            }
        }
        /* one of the human player's own spells: offer to turn it off */
        for (i = 0; i < num_shown_city_spells; i++) {
            if (city_spell_controls[i] == input && city_spell_owners[first_shown_city_spell + i] == human_player) {
                Play_Click_Sound();
                Clear_Help_Regions();
                strcpy(text_buf, "Do you wish to turn off the \002");
                strcat(text_buf, city_spell_names[city_spell_list[first_shown_city_spell + i]]);
                strcat(text_buf, "\001 spell?");
                if (Show_Confirm_Box(text_buf) == 1) {
                    Remove_City_Spell(cur_city, city_spell_list[first_shown_city_spell + i]);
                    List_City_Spells(cur_city, city_spell_list, city_spell_owners, &num_city_spells);
                    city_spells_scroll = 0;
                    if (num_city_spells > CITY_SPELL_ROWS) {
                        city_spells_scroll = 1;
                    } else {
                        first_shown_city_spell = 0;
                    }
                }
                Disable_Redraw_Routine();
                Set_Redraw_Routine(Draw_City_View_Screen, 1);
                redraw = 1;
                Reset_Map_Draw();
                Clear_Help_Regions();
                Set_City_View_Help();
                break;
            }
        }
        if (input == city_spells_up_control) {
            Play_Click_Sound();
            first_shown_city_spell -= CITY_SPELL_ROWS;
            /* BUG: with 12 city spells (any multiple of 6), the up arrow on the first page leaves the
               list there instead of turning to the last, as on the outpost screen (OUTPOST.C). */
            if (first_shown_city_spell < 0) {
                first_shown_city_spell = (num_city_spells / CITY_SPELL_ROWS) * CITY_SPELL_ROWS;
            }
            redraw = 1;
        }
        if (input == city_spells_down_control) {
            Play_Click_Sound();
            first_shown_city_spell += CITY_SPELL_ROWS;
            if (first_shown_city_spell >= num_city_spells) {
                first_shown_city_spell = 0;
            }
            redraw = 1;
        }
        if (done == 0 && redraw == 0) {
            Restore_Back_Page_From_Page_2();
            Draw_City_View_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    screen_transition = TRANSITION_DISSOLVE;
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
    Clear_Controls();
}

/*
 * Draws Run_City_View_Screen's view of city cur_city, mostly another wizard's, and sets its help: its size and
 * name, race, townsfolk, the units in it (or "No Report" if its square is not seen), city spells and map.
 */
void far Draw_City_View_Screen(void)
{
    int unit_type;
    char font_colors[6];
    int units_x;
    int units_y;
    int i;

    help_regions[1].help_entry = city_list[cur_city].race + HELP_ON_FIRST_TOWNSFOLK;
    help_regions[2].help_entry = HELP_ON_CITY_ENCHANTMENTS;
    help_regions[3].help_entry = HELP_ON_CITY_SCAPE;
    for (i = 0; i < num_city_view_area_controls; i++) {
        if (city_view_area_controls[i] == hovered_city_control) {
            if (city_view_areas[i].building >= FEATURE_SUMMONING_CIRCLE) {
                help_regions[3].help_entry = city_view_areas[i].building + HELP_ON_SUMMONING_CIRCLE -
                    FEATURE_SUMMONING_CIRCLE;
            } else {
                help_regions[3].help_entry = city_view_areas[i].building + HELP_ON_TRADE_GOODS - BUILDING_TRADE_GOODS;
            }
            break;
        }
    }
    for (i = 0; i < CITY_SPELL_ROWS; i++) {
        help_regions[i + 5].help_entry = HELP_NONE;
    }
    if (num_shown_city_spells > 0) {
        help_regions[2].help_entry = HELP_NONE;
        for (i = 0; i < num_shown_city_spells; i++) {
            help_regions[i + 5].help_entry = Get_City_Spell_Help_Entry(city_spell_list[first_shown_city_spell + i]);
        }
    }
    Reset_Window();
    Set_Draw_To_Back_Page();
    Draw_Picture(city_view_x - 1, city_view_y, city_view_background_picture);
    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    Set_Font_Space_Width(1);
    Set_Text_Shadow_Color(0);
    strcpy(text_buf, city_size_names[city_list[cur_city].size]);
    strcat(text_buf, " of ");
    Far_String_Copy(text_part_buf, 0, city_list[cur_city].name);
    strcat(text_buf, text_part_buf);
    Draw_String_Centered(city_view_x + 106, city_view_y + 3, text_buf);
    font_colors[0] = 0xBE;
    font_colors[1] = 0xB3;
    Set_Font_Colors(0, font_colors);
    Set_Text_Shadow_Color(0x13);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Draw_String(city_view_x + 6, city_view_y + 19, race_types[city_list[cur_city].race].name);
    /* LATENT BUG: "Units" and the hovered unit's name would stay at the top of the screen if the
       city view were drawn lower down. They are drawn at row 43, not city_view_y + 43 like the
       rest; Run_City_View_Screen always sets city_view_y to 0. */
    Draw_String(city_view_x + 6, 43, "Units");
    Draw_Townsfolk(cur_city, city_view_x + 4, city_view_y + 27);
    help_regions[4].help_entry = HELP_ON_CITY_GARRISON;
    Set_Font_Space_Width(1);
    if (Square_Is_Visible(city_list[cur_city].x, city_list[cur_city].y, city_list[cur_city].plane) == 1) {
        for (i = 0; i < num_city_view_units; i++) {
            if (city_view_unit_controls[i] == hovered_city_control) {
                unit_type = unit_list[city_view_units[i]].unit_type;
                Draw_String(city_view_x + 36, 43, unit_types[unit_type].name);
            }
        }
        units_x = city_view_x + 5;
        units_y = city_view_y + 52;
        for (i = 0; i < num_city_view_units; i++) {
            Draw_Unit_Picture(units_x + (i % 6) * 22, units_y + (i / 6) * 20, city_view_units[i], DRAW_UNIT_SELECTED);
        }
        Step_Unit_Glow();
    } else {
        help_regions[4].help_entry = HELP_ON_NO_REPORT;
        Draw_String(city_view_x + 54, city_view_y + 64, "No Report");
    }
    Draw_City_Spell_List(city_view_x + 139, city_view_y + 51);
    Draw_City_View(cur_city, city_view_x + 4, city_view_y + 101, 0, -1);
    Draw_Hovered_Building_Label(hovered_city_control, city_view_x, city_list[cur_city].owner);
}

/* Allocates the city view's near buffers anew: its text buffers, the lists of city spells,
   area controls and townsfolk controls, and its units and their controls. */
void far Allocate_City_View_Buffers(void)
{
    int max_view_areas;

    text_buf = Near_Allocate_First(80);
    text_part_buf = Near_Allocate_Next(80);
    city_spell_list = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    city_spell_owners = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    city_spell_controls = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    max_view_areas = MAX_CITY_VIEW_AREAS;
    city_view_area_controls = Near_Allocate_Next(max_view_areas * sizeof(int));
    townsfolk_controls = Near_Allocate_Next(40);
    city_view_units = Near_Allocate_Next(MAX_STACK_UNITS * sizeof(int));
    city_view_unit_controls = Near_Allocate_Next(MAX_STACK_UNITS * sizeof(int));
}

/*
 * Labels the building or feature whose control is hovered (control, -1 for none) on the city map
 * whose left edge is at left (1 on the city screen, taken as 0): its name, "Destroyed" above a
 * building sold or destroyed this turn, the owner's name above the Fortress. A label near the
 * map's left or right edge takes the small font. Returns 0 when nothing is hovered, else nothing
 * in particular.
 */
int far Draw_Hovered_Building_Label(int control, int left, int owner)
{
    int inner_right;
    char buf[26];
    register int inner_left;
    register int i;

    if (control == -1) {
        return 0;
    }
    inner_right = 175;
    if (left == 1) {
        inner_left = 38;
    } else {
        inner_left = left + 38;
        inner_right = left + 175;
    }
    for (i = 0; i < num_city_view_area_controls; i++) {
        if (city_view_area_controls[i] != control) {
            continue;
        }
        if (city_view_areas[i].building >= FEATURE_SUMMONING_CIRCLE) {
            /* a feature: Summoning Circle, Earth Gate, ..., Altar of Battle */
            Set_Font_Style_Outline(1, 0, 0, 0);
            if (city_view_areas[i].label_x <= inner_left || city_view_areas[i].label_x > inner_right) {
                Set_Font_Style_Outline(0, 0, 0, 0);
                Set_Font_Space_Width(1);
            }
            Set_Text_Background_Color(8);
            Set_Text_Shadow_Color(0);
            if (city_view_areas[i].building == FEATURE_FORTRESS) {
                strcpy(buf, wizard_records[owner].name);
                Append_Possessive(buf);
                Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y - 4, buf);
                Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y + 3,
                    city_size_names[city_view_areas[i].building - (FEATURE_SUMMONING_CIRCLE - NUM_CITY_SIZES)]);
            } else {
                Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y,
                    city_size_names[city_view_areas[i].building - (FEATURE_SUMMONING_CIRCLE - NUM_CITY_SIZES)]);
            }
        } else if (city_list[cur_city].buildings[city_view_areas[i].building] == SOLD) {
            if (city_view_areas[i].label_x <= inner_left || city_view_areas[i].label_x > inner_right) {
                Set_Font_Style_Outline(0, 2, 0, 0);
                Set_Font_Space_Width(1);
            } else {
                Set_Font_Style_Outline(1, 2, 0, 0);
            }
            Set_Text_Background_Color(0xA6);
            Set_Text_Shadow_Color(0);
            Draw_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y, "Destroyed");
            Draw_Far_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y + 6,
                building_data[city_view_areas[i].building].name);
        } else {
            if (city_view_areas[i].label_x <= inner_left || city_view_areas[i].label_x > inner_right) {
                Set_Font_Style_Outline(0, 0, 0, 0);
                Set_Font_Space_Width(1);
            } else {
                Set_Font_Style_Outline(1, 0, 0, 0);
            }
            Set_Text_Background_Color(8);
            Set_Text_Shadow_Color(0);
            Draw_Far_String_Centered(city_view_areas[i].label_x + 1, city_view_areas[i].label_y,
                building_data[city_view_areas[i].building].name);
        }
    }
}

/* Adds a blank city at the end of city_list (no owner, no buildings, producing Housing); returns 1,
   or 0 if the list already holds 99 cities. */
int far Add_City(void)
{
    int i;

    if (city_count == MAX_CITIES - 1) {
        return 0;
    }
    city_list[city_count].race = RACE_BARBARIAN;
    city_list[city_count].x = 0;
    city_list[city_count].y = 0;
    city_list[city_count].plane = PLANE_ARCANUS;
    city_list[city_count].owner = PLAYER_NONE;
    city_list[city_count].size = CITY_OUTPOST;
    city_list[city_count].population = 0;
    city_list[city_count].sold_building = 0;
    city_list[city_count].population_tens = 0;
    city_list[city_count].known_to_wizards = 0;
    city_list[city_count].producing = BUILDING_HOUSING;
    city_list[city_count].num_buildings = 0;
    for (i = 0; i < NUM_BUILDINGS; i++) {
        city_list[city_count].buildings[i] = NOT_BUILT;
    }
    city_list[city_count].buildings[BUILDING_NONE] = REPLACED;
    /* each city spell cleared by name in the original, it seems: 24 comes after 25 and 22 twice */
    city_list[city_count].city_spells[CITY_SPELL_WALL_OF_FIRE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_CHAOS_RIFT] = 0;
    city_list[city_count].city_spells[CITY_SPELL_DARK_RITUALS] = 0;
    city_list[city_count].city_spells[CITY_SPELL_EVIL_PRESENCE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_CURSED_LANDS] = 0;
    city_list[city_count].city_spells[CITY_SPELL_PESTILENCE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_CLOUD_OF_SHADOW] = 0;
    city_list[city_count].city_spells[CITY_SPELL_FAMINE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_FLYING_FORTRESS] = 0;
    city_list[city_count].city_spells[CITY_SPELL_NATURE_WARD] = 0;
    city_list[city_count].city_spells[CITY_SPELL_SORCERY_WARD] = 0;
    city_list[city_count].city_spells[CITY_SPELL_CHAOS_WARD] = 0;
    city_list[city_count].city_spells[CITY_SPELL_LIFE_WARD] = 0;
    city_list[city_count].city_spells[CITY_SPELL_DEATH_WARD] = 0;
    city_list[city_count].city_spells[CITY_SPELL_NATURES_EYE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_EARTH_GATE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_STREAM_OF_LIFE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_GAIAS_BLESSING] = 0;
    city_list[city_count].city_spells[CITY_SPELL_INSPIRATIONS] = 0;
    city_list[city_count].city_spells[CITY_SPELL_PROSPERITY] = 0;
    city_list[city_count].city_spells[CITY_SPELL_ASTRAL_GATE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_HEAVENLY_LIGHT] = 0;
    city_list[city_count].city_spells[CITY_SPELL_CONSECRATION] = 0;
    city_list[city_count].city_spells[CITY_SPELL_WALL_OF_DARKNESS] = 0;
    city_list[city_count].city_spells[CITY_SPELL_NIGHTSHADE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_ALTAR_OF_BATTLE] = 0;
    city_list[city_count].city_spells[CITY_SPELL_CONSECRATION] = 0;
    city_list[city_count].production = 0;
    city_list[city_count].production_accumulated = 0;
    city_list[city_count].gold = 0;
    city_list[city_count].power = 0;
    city_list[city_count].food = 0;
    city_count++;
    return 1;
}

/*
 * Hands a city to new_owner (captured, rebelling to the neutral player, or about to be destroyed): the
 * old owner's city spells on it end, losing their fortress or last city banishes or defeats them
 * (Defeat_Wizard), a summoning circle there returns to their fortress, and the city starts over on
 * Trade Goods.
 * Changed in CP 1.60 (W712FIX): a city with an Oracle that the human captures reveals the map 6
 * squares round it, not 2.
 */
void far Change_City_Owner(int city, int new_owner)
{
    int old_owner;
    signed char far *city_spells;
    int fortress_city;
    int circle_city;
    int cities_held;
    int i;

    old_owner = city_list[city].owner;
    city_spells = city_list[city].city_spells;
    for (i = 0; i < NUM_CITY_SPELLS; i++) {
        /* BUG: a wizard who conquers a city they have cursed keeps their own curse on it, Famine or
           Pestilence say, and goes on paying its upkeep. Only the old owner's city spells end here.
           */
        if (city_spells[i] > 0 && city_spells[i] - 1 == old_owner) {
            city_spells[i] = 0;
        }
    }
    fortress_city = Find_Fortress_City(old_owner);
    circle_city = Find_Summoning_Circle_City(old_owner);
    cities_held = 0;  /* counted up to 2, this city among them */
    for (i = 0; i < city_count && cities_held < 2; i++) {
        if (city_list[i].owner == old_owner) {
            cities_held++;
        }
    }
    if (old_owner != PLAYER_NEUTRAL && (city == fortress_city || cities_held < 2)) {
        Defeat_Wizard(old_owner, new_owner, city);
    }
    if (city == circle_city && fortress_city != -1) {
        wizard_records[old_owner].summoning_circle_plane = city_list[fortress_city].plane;
        wizard_records[old_owner].summoning_circle_x = city_list[fortress_city].x;
        wizard_records[old_owner].summoning_circle_y = city_list[fortress_city].y;
    }
    if (new_owner == human_player) {
        Explore_Scouting_Range(city_list[city].x, city_list[city].y, city_list[city].plane, 2);
    }
    /* BUG: when a city with a Plague or Population Boom under way changes hands, the Chancellor
       goes on reporting it to its old owner, not its new one. plague_player and
       population_boom_player in random_events keep the old owner. */
    city_list[city].owner = new_owner;
    city_list[city].producing = BUILDING_TRADE_GOODS;
    city_list[city].production_accumulated = 0;
    city_list[city].sold_building = 0;
    Update_City_Economy(city);
    Update_Road_Connections();
    Explore_Hook_Near_Human_Cities();
    Update_City_Areas();
}

/* Damages a city: destroys each of its buildings on a destroy_chance percent roll (unless another
   building it has needs it), listing them in destroyed (which the caller zeroes), kills
   population_lost thousand of its people, resizes it, and removes it if none are left (an outpost
   always). */
void far Damage_City(int city, int population_lost, int destroy_chance, int *destroyed)
{
    int num_destroyed;
    int roll;
    int i;

    if (destroy_chance > 0) {
        num_destroyed = 0;
        for (i = 1; i < NUM_BUILDINGS; i++) {
            /* BUG: a building sold or destroyed earlier in the turn can be listed again among the
               buildings a spell or battle destroys. The test >= 1 takes in a building sold or destroyed
               this turn, and Destroy_Building marks it destroyed again and returns 1. */
            if (city_list[city].buildings[i] >= BUILT) {
                roll = Roll_Die(100);
                if (roll <= destroy_chance && Destroy_Building(i, city) == 1) {
                    destroyed[num_destroyed] = i;
                    num_destroyed++;
                }
            }
        }
    }
    if (population_lost > 0) {
        city_list[city].population -= population_lost;
    }
    city_list[city].size = (city_list[city].population + 3) / 4;
    if (city_list[city].size > CITY_CAPITAL) {
        city_list[city].size = CITY_CAPITAL;
    }
    Check_Producing_Buildings(city);
    if (city_list[city].population < 1 || city_list[city].size < CITY_HAMLET) {
        city_list[city].size = CITY_OUTPOST;
        /* BUG: an Earthquake or Call the Void on an outpost razes it, and the relations penalty then goes
           to the owner of the next city in the list, as do the Earthquake's view and the slain heroes'
           items; the message of the random events Earthquake and Meteor names that city too. An
           outpost's population is 0, so Damage_City removes it whatever the damage, moving the later
           cities down in city_list, and the callers go on with the same index.
           Fixed in CP 1.60 (W648FIX). */
        Remove_City(city);
    }
}

/* Removes a city from the game, razed or emptied: its road goes, the later cities move down in
   city_list, and its production reports go with it. */
void far Remove_City(int city)
{
    int done;
    int i;

    done = 0;
    i = 0;
    /* BUG: when a wizard's Summoning Circle stands in a city that is deserted, razed by a spell or
       disaster, or emptied by its own Settlers, the units it summons go on appearing on the bare
       square, though the Magic screen gives "None" as the place it summons to. A fortress moved to
       an outpost that is then deserted or razed likewise stays in play with no city round it, and
       its wizard cannot be banished before losing its last city. Only Change_City_Owner sends the
       circle home and has a fortress's loss banish its wizard; removing a city does neither. */
    Remove_Road(city_list[city].x, city_list[city].y, city_list[city].plane);
    while (i < city_count && done == 0) {
        if (i == city) {
            Far_Delete_Record(i, city_list, sizeof(struct City_Data), city_count);
            /* BUG: once a city is razed, what was noted about a later city in city_list goes to the one
               after it: a Plague or Population Boom under way moves there, and the End of Turn Summary
               and the wizards' messages name it. So a wizard whose city the human razes complains of
               an attack on the next city. Only the production reports are renumbered here, not
               random_events, grown_cities, city_deaths and the like, nor diplomacy_city. */
            Remove_City_Production_Reports(city);
            city_count--;
            done = 1;
            Update_City_Areas();
            Update_Road_Connections();
        } else {
            i++;
        }
    }
}

/*
 * Draws count city spells (city_spell_names indices, with their casters in owners, CITY_SPELL_NATURAL for
 * Nightshade) in two columns of four from (left, top), each in its caster's banner color; the
 * cities screen's list for the selected city. More than four take the small font.
 */
void far Draw_City_Spell_Columns(int left, int top, int *spells, int *owners, int count)
{
    int unused;
    char colors[6];
    char spell_colors[NUM_BANNERS + 1];  /* by banner, 5 neutral */
    int x;
    int y;
    unsigned char banner;
    int i;
    int j;

    spell_colors[BANNER_BLUE] = 0xDD;
    spell_colors[BANNER_GREEN] = 0xDA;
    spell_colors[BANNER_PURPLE] = 0x7D;
    spell_colors[BANNER_RED] = 0xC9;
    spell_colors[BANNER_YELLOW] = 0xD3;
    spell_colors[BANNER_NEUTRAL] = 0x32;
    unused = 0;
    x = left;
    for (i = 0; i < count; i++) {
        y = top + i * 7;
        if (i > 3) {
            x = left + 63;
            y = top + (i - 4) * 7;
        }
        if (owners[i] == CITY_SPELL_NATURAL) {
            for (j = 0; j < 6; j++) {
                colors[j] = 6;
            }
        } else {
            banner = wizard_records[owners[i]].banner;
            for (j = 0; j < 6; j++) {
                colors[j] = spell_colors[banner];
            }
        }
        Set_Font_Colors(1, colors);
        if (count > 4) {
            Set_Font(0, COLOR_SET_CUSTOM, 0, 0);
        } else {
            Set_Font(1, COLOR_SET_CUSTOM, 0, 0);
        }
        Set_Font_Space_Width(1);
        Set_Text_Background_Color(2);
        Draw_String(x, y, city_spell_names[spells[i]]);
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
int far Unused_Get_Nth_City_Building(int city, int n)
{
    int building;
    int count;
    int i;

    building = BUILDING_NONE;
    count = 0;
    for (i = 1; i < NUM_BUILDINGS; i++) {
        if (city_list[city].buildings[i] >= BUILT) {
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
    for (i = 1; i < NUM_BUILDINGS && needed == 0; i++) {
        if ((city_list[city].buildings[i] == BUILT || city_list[city].buildings[i] == REPLACED) &&
            (building_data[i].building_1_or_terrain == building || building_data[i].building_2 == building)) {
            needed = 1;
        }
    }
    if (needed == 1) {
        return 0;
    }
    city_list[city].buildings[building] = SOLD;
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

    if (city_list[city].buildings[building] == SOLD) {
        *needed_by = -1;
        can_sell = 0;
        return can_sell;
    }
    can_sell = 1;
    for (i = 1; i < NUM_BUILDINGS && can_sell == 1; i++) {
        if ((city_list[city].buildings[i] == BUILT || city_list[city].buildings[i] == REPLACED) &&
            (building_data[i].building_1_or_terrain == building || building_data[i].building_2 == building)) {
            for (j = i; j < NUM_BUILDINGS && city_list[city].buildings[j] == REPLACED; j++) {
            }
            if (j < NUM_BUILDINGS) {
                *needed_by = j;
                can_sell = 0;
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
    if (producing >= PRODUCING_UNIT) {
        producing -= 100;
        if (unit_types[producing].building_1_or_portrait == building ||
            unit_types[producing].building_2_or_slots == building) {
            return 0;
        }
    } else if (building_data[producing].building_1_or_terrain == building ||
        building_data[producing].building_2 == building) {
        return 0;
    }
    return 1;
}

/* Stops what the city is producing (Stop_Producing) if the city no longer has, built or replaced, a
   building it needs; a terrain need (over 100) is not checked. */
void far Check_Producing_Buildings(int city)
{
    int producing;

    producing = city_list[city].producing;
    if (producing >= PRODUCING_UNIT) {
        producing -= 100;
        if ((city_list[city].buildings[unit_types[producing].building_1_or_portrait] == BUILT ||
            city_list[city].buildings[unit_types[producing].building_1_or_portrait] == REPLACED) &&
            (city_list[city].buildings[unit_types[producing].building_2_or_slots] == BUILT ||
            city_list[city].buildings[unit_types[producing].building_2_or_slots] == REPLACED)) {
        } else {
            Stop_Producing(city);
        }
    } else if (building_data[producing].building_1_or_terrain > BUILDING_TERRAIN_NONE) {
        if (city_list[city].buildings[building_data[producing].building_2] == BUILT ||
            city_list[city].buildings[building_data[producing].building_2] == REPLACED) {
        } else {
            Stop_Producing(city);
        }
    } else {
        if ((city_list[city].buildings[building_data[producing].building_1_or_terrain] == BUILT ||
            city_list[city].buildings[building_data[producing].building_1_or_terrain] == REPLACED) &&
            (city_list[city].buildings[building_data[producing].building_2] == BUILT ||
            city_list[city].buildings[building_data[producing].building_2] == REPLACED)) {
        } else {
            Stop_Producing(city);
        }
    }
}

/* Stops what the city is producing: for the human player, a production report says it "can no
   longer produce" it (or, the 20 reports full, it turns to Housing); a computer player chooses
   anew (PRODUCING_COMPUTER_CHOOSES). */
void far Stop_Producing(int city)
{
    if (city_list[city].owner == human_player) {
        if (num_production_reports < MAX_REPORT_ITEMS) {
            production_reports[num_production_reports].city = city;
            production_reports[num_production_reports].producing = -city_list[city].producing;
            num_production_reports += 1;
        } else {
            city_list[city].producing = BUILDING_HOUSING;
        }
    } else {
        city_list[city].producing = PRODUCING_COMPUTER_CHOOSES;
    }
}

/* Returns the gold a building sells back for: a third of its cost, half that for City Walls, at
   least 1. */
int far Get_Building_Sell_Price(int building)
{
    int price;

    price = building_data[building].cost / 3;
    if (building == BUILDING_CITY_WALLS) {
        price /= 2;
    }
    if (price < 1) {
        price = 1;
    }
    return price;
}

/* Returns 1 if the player has at least as much gold as the production the city still needs, else 0.
   Nothing calls it; it compares with the production left, not the Buy price of Get_Buy_Price. */
int far Unused_Can_Afford_Production(int player, int city)
{
    int production_left;
    int gold;
    int can_afford;

    production_left = City_Production_Left(city_list[city].producing, city);
    gold = wizard_records[player].gold;
    if (production_left <= gold) {
        can_afford = 1;
    } else {
        can_afford = 0;
    }
    return can_afford;
}

/* Buys what the city is producing: the player pays the Buy price in gold and the city gains the
   production it still needs, to finish it next turn. */
void far Buy_Production(int player, int city)
{
    int price;

    price = Get_Buy_Price(city);
    wizard_records[player].gold -= price;
    city_list[city].production_accumulated += City_Production_Left(city_list[city].producing, city);
}

/*
 * Returns the gold it costs to Buy what the city is producing: the production it still needs times
 * 4 if it has none accumulated yet, times 2 if what it has is at least half what is left, else times 3.
 */
int far Get_Buy_Price(int city)
{
    int price;

    price = City_Production_Left(city_list[city].producing, city);
    if (city_list[city].production_accumulated < 1) {
        price = price * 4;
    } else if (city_list[city].production_accumulated >= price / 2) {
        price = price * 2;
    } else {
        price = price * 3;
    }
    return price;
}

/*
 * Makes the city screen's rows of food, production, gold, power and research icons clickable, each
 * row 8 below the last from (x, y): city_resource_controls 0 and 1 are the food eaten and the
 * surplus or shortage, 3 and 4 the gold spent on maintenance and the surplus or shortage, 2, 5 and
 * 6 the other rows. It draws the rows as well, to measure them.
 */
void far Add_City_Resource_Controls(int city, int x, int y)
{
    int k;  /* the surplus's left edge; for a one-part row, its city_resource_controls index */
    int food_difference;
    int unused_gold_difference;
    int row_totals[NUM_RESOURCES];
    int icon_x;
    int amount;
    int i;

    food_difference = abs(city_list[city].food - city_list[city].population);
    unused_gold_difference = abs(city_list[city].gold - city_list[city].maintenance);
    row_totals[RESOURCE_FOOD] = city_list[city].food + 1;
    row_totals[RESOURCE_PRODUCTION] = city_list[city].production;
    row_totals[RESOURCE_POWER] = city_list[city].power;
    row_totals[RESOURCE_RESEARCH] = city_list[city].research;
    if (city_list[city].gold >= city_list[city].maintenance) {
        row_totals[RESOURCE_GOLD] = city_list[city].maintenance +
                        abs(city_list[city].gold - city_list[city].maintenance);
    } else {
        row_totals[RESOURCE_GOLD] = city_list[city].gold +
                        abs(city_list[city].gold - city_list[city].maintenance);
    }
    for (i = 0; i < NUM_RESOURCES; i++) {
        switch (i) {
        case RESOURCE_FOOD:  /* food: what the townsfolk eat, then the surplus or shortage */
            if (city_list[city].population >= city_list[city].food) {
                amount = city_list[city].food;
            } else {
                amount = city_list[city].population;
            }
            icon_x = x;
            Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount, resource_ten_pictures[i],
                resource_one_pictures[i]);
            if (amount > 0) {
                icon_x = icon_x + 6;
            }
            city_resource_controls[BREAKDOWN_FOOD_EATEN] = Add_Click_Area(x, y + i * 8, icon_x, y + i * 8 + 7, "", -1);
            k = icon_x;
            if (city_list[city].food >= city_list[city].population) {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], food_difference,
                    resource_ten_pictures[i], resource_one_pictures[i]);
            } else {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], food_difference,
                    food_deficit_ten_picture, food_deficit_one_picture);
            }
            city_resource_controls[BREAKDOWN_FOOD_SURPLUS] = Add_Click_Area(k, y + i * 8, 132, y + i * 8 + 7, "", -1);
            break;
        case RESOURCE_GOLD:  /* gold: what maintenance takes, then the surplus or shortage */
            icon_x = x;
            if (city_list[city].gold >= city_list[city].maintenance) {
                amount = city_list[city].maintenance;
            } else {
                amount = city_list[city].gold;
            }
            Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount, resource_ten_pictures[i],
                resource_one_pictures[i]);
            if (amount > 0) {
                icon_x = icon_x + 5;
            }
            city_resource_controls[BREAKDOWN_MAINTENANCE] = Add_Click_Area(x, y + i * 8, icon_x, y + i * 8 + 7, "", -1);
            amount = abs(city_list[city].gold - city_list[city].maintenance);
            k = icon_x;
            if (city_list[city].gold >= city_list[city].maintenance) {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount, resource_ten_pictures[i],
                    resource_one_pictures[i]);
            } else {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount,
                    resource_ten_pictures[RESOURCE_GOLD_DEFICIT],
                    gold_deficit_one_picture);
            }
            city_resource_controls[BREAKDOWN_GOLD] = Add_Click_Area(k, y + i * 8, 132, y + i * 8 + 7, "", -1);
            break;
        default:  /* production, power, research */
            icon_x = x;
            Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], row_totals[i], resource_ten_pictures[i],
                resource_one_pictures[i]);
            switch (i) {
            case RESOURCE_PRODUCTION:
                k = BREAKDOWN_PRODUCTION;
                break;
            case RESOURCE_POWER:
                k = BREAKDOWN_POWER;
                break;
            case RESOURCE_RESEARCH:
                k = BREAKDOWN_RESEARCH;
                break;
            }
            city_resource_controls[k] = Add_Click_Area(x, y + i * 8, 132, y + i * 8 + 7, "", -1);
            break;
        }
    }
}

/*
 * Draws the city screen's rows of food, production, gold, power and research icons, each row 8
 * below the last from (x, y), as Add_City_Resource_Controls lays them out: food and gold split
 * into what is eaten or spent and the surplus or shortage, a shortage in the deficit icons.
 */
void far Draw_City_Resources(int city, int x, int y)
{
    int food_difference;
    int unused_gold_difference;
    int row_totals[NUM_RESOURCES];
    int icon_x;
    int amount;
    int i;

    food_difference = abs(city_list[city].food - city_list[city].population);
    unused_gold_difference = abs(city_list[city].gold - city_list[city].maintenance);
    row_totals[RESOURCE_FOOD] = city_list[city].food + 1;
    row_totals[RESOURCE_PRODUCTION] = city_list[city].production;
    row_totals[RESOURCE_POWER] = city_list[city].power;
    row_totals[RESOURCE_RESEARCH] = city_list[city].research;
    if (city_list[city].gold >= city_list[city].maintenance) {
        row_totals[RESOURCE_GOLD] = city_list[city].maintenance +
                        abs(city_list[city].gold - city_list[city].maintenance);
    } else {
        row_totals[RESOURCE_GOLD] = city_list[city].gold +
                        abs(city_list[city].gold - city_list[city].maintenance);
    }
    for (i = 0; i < NUM_RESOURCES; i++) {
        switch (i) {
        case RESOURCE_FOOD:  /* food: what the townsfolk eat, then the surplus or shortage */
            if (city_list[city].population >= city_list[city].food) {
                amount = city_list[city].food;
            } else {
                amount = city_list[city].population;
            }
            icon_x = x;
            Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount, resource_ten_pictures[i],
                resource_one_pictures[i]);
            if (amount > 0) {
                icon_x = icon_x + 6;
            }
            if (city_list[city].food >= city_list[city].population) {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], food_difference,
                    resource_ten_pictures[i], resource_one_pictures[i]);
            } else {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], food_difference,
                    food_deficit_ten_picture, food_deficit_one_picture);
            }
            break;
        case RESOURCE_GOLD:  /* gold: what maintenance takes, then the surplus or shortage */
            icon_x = x;
            if (city_list[city].gold >= city_list[city].maintenance) {
                amount = city_list[city].maintenance;
            } else {
                amount = city_list[city].gold;
            }
            Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount, resource_ten_pictures[i],
                resource_one_pictures[i]);
            if (amount > 0) {
                icon_x = icon_x + 5;
            }
            amount = abs(city_list[city].gold - city_list[city].maintenance);
            if (city_list[city].gold >= city_list[city].maintenance) {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount, resource_ten_pictures[i],
                    resource_one_pictures[i]);
            } else {
                Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], amount,
                    resource_ten_pictures[RESOURCE_GOLD_DEFICIT],
                    gold_deficit_one_picture);
            }
            break;
        default:  /* production, power, research */
            icon_x = x;
            Draw_Resource_Icons(&icon_x, y + i * 8, row_totals[i], row_totals[i], resource_ten_pictures[i],
                resource_one_pictures[i]);
            break;
        }
    }
}

/*
 * Draws amount of a resource from (*x_pos, y): ten_picture icons for its tens, one_picture icons
 * for the rest, spaced closer the larger total (the whole row's amount) is, so that the row's tens
 * fit in 79 pixels and the row in 125. *x_pos moves on to where the row's next part goes.
 */
void far Draw_Resource_Icons(int *x_pos, int y, int total, int amount, int ten_picture, int one_picture)
{
    int x;
    int fits;
    int count;
    int i;
    int tens_width;
    int gap;  /* to a full icon's spacing after the ones */
    int step;

    x = *x_pos;
    gap = 0;
    tens_width = 0;
    if (total / 10 > 0) {
        step = 14;
        fits = 0;
        count = total / 10;
        while (fits == 0) {
            if (count * step > 79) {
                step--;
            } else {
                fits = 1;
            }
            if (step < 4) {
                fits = 1;
            }
        }
        for (i = 0; i < amount / 10; i++) {
            Draw_Picture(x + i * step, y, ten_picture);
        }
        if (amount / 10 > 0) {
            x = x + (amount / 10) * step + 1;
            gap = 0;
        }
        count = (amount / 10) * 10;
        total = total - count;
        amount = amount - count;
        tens_width = x - *x_pos;
    }
    if (total > 0) {
        step = 8;
        fits = 0;
        count = total;
        while (fits == 0) {
            if (count * step > 125 - tens_width) {
                step--;
            } else {
                fits = 1;
            }
            if (step < 3) {
                fits = 1;
            }
        }
        for (i = 0; i < amount; i++) {
            Draw_Picture(x + i * step, y, one_picture);
        }
        if (amount > 0) {
            x = x + amount * step;
            gap = 8 - step;
        }
    }
    *x_pos = x + gap;
}

/* Draws the city screen's production progress for the city: one box per 10 production of what it
   is producing, rows of 10 (20, closer, past 50), filled as far as its production has come. */
void far Draw_Production_Progress(int city)
{
    int x;
    int i;
    int left;
    int top;
    int step;
    int y;
    int num_boxes;
    int num_filled;
    int remainder;
    int per_box;  /* 10, held in a variable: a constant compiles differently */
    int per_row;

    left = 262;
    top = 151;
    step = 5;
    per_box = 10;
    per_row = 10;
    num_filled = city_list[city].production_accumulated / per_box;
    remainder = city_list[city].production_accumulated % per_box;
    num_boxes = City_Production_Cost(city) / per_box;
    if (num_boxes == 0) {
        num_boxes = 1;
    }
    if (num_boxes > 50) {
        step = 2;
        per_row = 20;
    }
    for (i = 0; i < num_boxes; i++) {
        x = left + (i % per_row) * step;
        y = top + (i / per_row) * 6;
        if (i < num_filled) {
            Draw_Picture(x, y, production_filled_picture);
        } else {
            Draw_Picture(x, y, production_empty_picture);
            if (i == num_filled && remainder > 0) {
                /* the next box filled in part: a pixel for each 2 production */
                remainder /= 2;
                Set_Window(0, 0, x + remainder, SCREEN_HEIGHT - 1);
                Draw_Clipped_Picture(x, y, production_filled_picture);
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
    int unused_city_owner;
    signed char far *casters;
    int i;
    int num_spells;

    unused_city_owner = city_list[city].owner;
    casters = city_list[city].city_spells;
    num_spells = 0;
    for (i = 0; i < NUM_CITY_SPELLS; i++) {
        if (casters[i] > 0) {
            spells[num_spells] = i;
            if (!stricmp(city_spell_names[i], "Nightshade")) {
                owners[num_spells] = CITY_SPELL_NATURAL;
            } else {
                owners[num_spells] = casters[i] - 1;
            }
            num_spells++;
        }
    }
    *count = num_spells;
    for (pass = 0; pass < num_spells; pass++) {
        for (i = 0; i < num_spells - 1; i++) {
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
    if (num_city_spells > CITY_SPELL_ROWS) {
        city_spells_scroll = 1;
    }
}

/*
 * Draws the shown part of the city spell list (city screen, city view and outpost screen) in a
 * column from (left, top), each spell in its caster's banner color (Nightshade, owner 10, in
 * color 1).
 */
void far Draw_City_Spell_List(int left, int top)
{
    char colors[6];
    char spell_colors[NUM_BANNERS + 1];  /* by banner, 5 neutral */
    unsigned char banner;
    int i;
    int j;

    spell_colors[BANNER_BLUE] = 0xDE;
    spell_colors[BANNER_GREEN] = 0x4F;
    spell_colors[BANNER_PURPLE] = 0x7F;
    spell_colors[BANNER_RED] = 0xC9;
    spell_colors[BANNER_YELLOW] = 0xD3;
    spell_colors[BANNER_NEUTRAL] = 0x32;
    for (i = 0; i < num_shown_city_spells; i++) {
        if (city_spell_owners[i + first_shown_city_spell] == CITY_SPELL_NATURAL) {
            for (j = 0; j < 6; j++) {
                colors[j] = 1;
            }
        } else {
            if (city_spell_owners[i + first_shown_city_spell] == PLAYER_NEUTRAL) {
                /* the neutral player's color, set here each time */
                wizard_records[PLAYER_NEUTRAL].banner = BANNER_NEUTRAL;
            }
            banner = wizard_records[city_spell_owners[i + first_shown_city_spell]].banner;
            for (j = 0; j < 6; j++) {
                colors[j] = spell_colors[banner];
            }
        }
        Set_Font_Colors(0, colors);
        Set_Font_Style_Shadow_Up(1, COLOR_SET_CUSTOM, 0, 0);
        Set_Text_Shadow_Color(6);
        Set_Text_Background_Color(7);
        Set_Font_Space_Width(1);
        Draw_String(left, top + i * 7, city_spell_names[city_spell_list[i + first_shown_city_spell]]);
    }
}

/*
 * Makes the city spell list at (left, top) clickable (city screen, city view and outpost screen):
 * its scroll arrows, when it scrolls, and each of the up to 6 spells shown from
 * first_shown_city_spell, which goes back to the top when it is past the end.
 */
void far Add_City_Spell_List_Controls(int left, int top)
{
    int i;

    city_spells_up_control = NO_CONTROL;
    city_spells_down_control = NO_CONTROL;
    if (city_spells_scroll == 1) {
        city_spells_up_control = Add_Button(left + 62, top - 1, "", city_spells_up_arrow_picture, "", -1);
        city_spells_down_control = Add_Button(left + 62, top + 34, "", city_spells_down_arrow_picture, "", -1);
    }
    num_shown_city_spells = 0;
    num_shown_city_spells = num_city_spells - first_shown_city_spell;
    if (num_shown_city_spells > CITY_SPELL_ROWS) {
        num_shown_city_spells = CITY_SPELL_ROWS;
    }
    if (num_shown_city_spells <= 0) {
        first_shown_city_spell = 0;
        num_shown_city_spells = num_city_spells - first_shown_city_spell;
        if (num_shown_city_spells > CITY_SPELL_ROWS) {
            num_shown_city_spells = CITY_SPELL_ROWS;
        }
    }
    for (i = 0; i < num_shown_city_spells; i++) {
        city_spell_controls[i] = Add_Click_Area(left, top + i * 7, left + 60, i * 7 + top + 6, "", -1);
    }
}

/*
 * Draws the city's townsfolk in a row from (x, y), in its race's pictures: the farmers, a gap after
 * those the city needs to feed itself, the workers, a gap, and the rebels. First holds its farmers
 * between that minimum and all who are not rebels.
 */
void far Draw_Townsfolk(int city, int x, int y)
{
    int i;
    int num_farmers;
    int min_farmers;
    int step;
    int gap_done;  /* the gap is drawn once, or never for a population of 1 */
    int num_rebels;
    int dx;

    min_farmers = City_Minimum_Farmers(city);
    num_rebels = City_Rebels(city);
    if (city_list[city].farmers < min_farmers) {
        city_list[city].farmers = min_farmers;
    }
    if (city_list[city].farmers > city_list[city].population - num_rebels) {
        city_list[city].farmers = city_list[city].population - num_rebels;
    }
    num_farmers = city_list[city].farmers;
    step = 9;
    if (city_list[city].population > 19) {
        step = 8;
    }
    dx = 0;
    gap_done = 0;
    if (city_list[city].population == 1) {
        gap_done = 1;
    }
    for (i = 0; i < num_farmers; i++) {
        if (i == min_farmers && gap_done == 0) {
            dx += 4;
            gap_done = 1;
        }
        Draw_Picture(x + dx, y, farmer_pictures[city_list[city].race]);
        dx += step;
    }
    if (gap_done == 0) {
        dx += 4;
    }
    for (i = 0; i < city_list[city].population - num_farmers - num_rebels; i++) {
        Draw_Picture(x + dx, y, worker_pictures[city_list[city].race]);
        dx += step;
    }
    dx += 4;
    for (i = 0; i < num_rebels; i++) {
        Draw_Picture(x + dx, y - 2, rebel_pictures[city_list[city].race]);
        dx += step;
    }
}

/*
 * Makes the city's farmers and workers clickable, laid out as Draw_Townsfolk draws them from (x, y):
 * townsfolk_controls[i] is the control of the i-th. Keeps the farmers in bounds as Draw_Townsfolk does.
 */
void far Add_Townsfolk_Controls(int city, int x, int y)
{
    int i;
    int x1;
    int y1;
    int x2;
    int y2;
    int min_farmers;
    int step;
    int gap_done;
    int num_farmers;
    int num_rebels;
    int dx;

    min_farmers = City_Minimum_Farmers(city);
    num_rebels = City_Rebels(city);
    if (city_list[city].farmers < min_farmers) {
        city_list[city].farmers = min_farmers;
    }
    if (city_list[city].farmers > city_list[city].population - num_rebels) {
        city_list[city].farmers = city_list[city].population - num_rebels;
    }
    step = 9;
    if (city_list[city].population > 19) {
        step = 8;
    }
    dx = 0;
    num_farmers = city_list[city].farmers;
    gap_done = 0;
    if (city_list[city].population == 1) {
        gap_done = 1;
    }
    for (i = 0; i < city_list[city].population - num_rebels; i++) {
        if (i == min_farmers && gap_done == 0) {
            dx += 4;
            gap_done = 1;
        }
        if (i == num_farmers && gap_done == 0) {
            dx += 4;
            gap_done = 1;
        }
        x1 = x + dx;
        y1 = y;
        x2 = x1 + 9;
        y2 = y1 + 14;
        townsfolk_controls[i] = Add_Click_Area(x1, y1, x2, y2, "", -1);
        dx += step;
    }
}

/* Gives the box of the idx-th unit of the group in the city (cur_group_units) in the city screen's
   grid of units, five to a row. */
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
        for (building = 0; building < NUM_BUILDINGS; building++) {
            if (city_list[city].buildings[building] == SOLD) {
                if (building_data[building].replaces != -1) {
                    city_list[city].buildings[building_data[building].replaces] = BUILT;
                }
                city_list[city].buildings[building] = NOT_BUILT;
            }
        }
    }
}

/* Adds amount (or takes away, when negative) to the player's gold, up to 30000. */
void far Add_Gold(int player, int amount)
{
    if (wizard_records[player].gold >= MAX_GOLD) {
        if (amount < 0) {
            wizard_records[player].gold += amount;
        } else {
            wizard_records[player].gold = MAX_GOLD;
        }
    } else if (MAX_GOLD - wizard_records[player].gold < amount) {
        wizard_records[player].gold = MAX_GOLD;
    } else {
        wizard_records[player].gold += amount;
    }
}

/* Adds amount (or takes away, when negative) to the player's mana, up to 30000. */
void far Add_Mana(int player, int amount)
{
    if (wizard_records[player].mana >= MAX_MANA) {
        if (amount < 0) {
            wizard_records[player].mana += amount;
        } else {
            wizard_records[player].mana = MAX_MANA;
        }
    } else if (MAX_MANA - wizard_records[player].mana < amount) {
        wizard_records[player].mana = MAX_MANA;
    } else {
        wizard_records[player].mana += amount;
    }
}

/* Returns the help entry (a record of HELP.LBX entry 2) for a city spell, a CITY_SPELL_ constant;
   -1 for none. A spell's help entry is its SPELL_ constant. */
int far Get_City_Spell_Help_Entry(int city_spell)
{
    switch (city_spell) {
    case CITY_SPELL_WALL_OF_FIRE:
        return SPELL_WALL_OF_FIRE;
    case CITY_SPELL_CHAOS_RIFT:
        return SPELL_CHAOS_RIFT;
    case CITY_SPELL_DARK_RITUALS:
        return SPELL_DARK_RITUALS;
    case CITY_SPELL_EVIL_PRESENCE:
        return SPELL_EVIL_PRESENCE;
    case CITY_SPELL_CURSED_LANDS:
        return SPELL_CURSED_LANDS;
    case CITY_SPELL_PESTILENCE:
        return SPELL_PESTILENCE;
    case CITY_SPELL_CLOUD_OF_SHADOW:
        return SPELL_CLOUD_OF_SHADOW;
    case CITY_SPELL_FAMINE:
        return SPELL_FAMINE;
    case CITY_SPELL_FLYING_FORTRESS:
        return SPELL_FLYING_FORTRESS;
    case CITY_SPELL_NATURE_WARD:
        return SPELL_SPELL_WARD;
    case CITY_SPELL_SORCERY_WARD:
        return SPELL_SPELL_WARD;
    case CITY_SPELL_CHAOS_WARD:
        return SPELL_SPELL_WARD;
    case CITY_SPELL_LIFE_WARD:
        return SPELL_SPELL_WARD;
    case CITY_SPELL_DEATH_WARD:
        return SPELL_SPELL_WARD;
    case CITY_SPELL_NATURES_EYE:
        return SPELL_NATURES_EYE;
    case CITY_SPELL_EARTH_GATE:
        return SPELL_EARTH_GATE;
    case CITY_SPELL_STREAM_OF_LIFE:
        return SPELL_STREAM_OF_LIFE;
    case CITY_SPELL_GAIAS_BLESSING:
        return SPELL_GAIAS_BLESSING;
    case CITY_SPELL_INSPIRATIONS:
        return SPELL_INSPIRATIONS;
    case CITY_SPELL_PROSPERITY:
        return SPELL_PROSPERITY;
    case CITY_SPELL_ASTRAL_GATE:
        return SPELL_ASTRAL_GATE;
    case CITY_SPELL_HEAVENLY_LIGHT:
        return SPELL_HEAVENLY_LIGHT;
    case CITY_SPELL_CONSECRATION:
        return SPELL_CONSECRATION;
    case CITY_SPELL_WALL_OF_DARKNESS:
        return SPELL_WALL_OF_DARKNESS;
    case CITY_SPELL_ALTAR_OF_BATTLE:
        return SPELL_ALTAR_OF_BATTLE;
    case CITY_SPELL_NIGHTSHADE:
        return HELP_ON_NIGHTSHADE;
    default:
        return HELP_NONE;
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

/* Shows the window that breaks down the city's food, production, building maintenance, gold, power
   or research (page, a city_resource_controls index) until the player clicks anywhere. */
void far Run_Resource_Breakdown(int page)
{
    int done;
    int input;
    int close_control;
    int more_control;
    int has_more;  /* 1 when the building maintenance list is longer than the window */
    register int i;
    register int first_label;  /* the page's first LISTDAT record */

    breakdown_page = page;
    text_buf = Near_Allocate_First(80);
    text_part_buf = Near_Allocate_Next(80);
    breakdown_amounts = Near_Allocate_Next(100);
    for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
        breakdown_labels[i] = Near_Allocate_Next(50);
    }
    breakdown_top_picture = Load_LBX_Entry_Into_Space("HELP", 0, screen_space);
    breakdown_bottom_picture = Append_LBX_Entry_To_Space("HELP", 1, screen_space);
    Clear_Controls();
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    /* BUG: while a mouse button is held in the window, each frame of its redraw lasts as many
       timer ticks as a stray word on the stack says (2 unless it is 1 to 9). Set_Redraw_Routine
       is called without its ticks, so it takes that word as redraw_ticks, which Redraw_Screen
       waits each frame of Get_Input's press. Fixed in CP 1.60. */
    Set_Redraw_Routine(Draw_Resource_Breakdown);
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    has_more = 0;
    breakdown_first_row = 0;
    num_breakdown_rows = 0;
    /* LATENT BUG: a breakdown's amounts would be wrong were they read before being worked out.
       Each 200-byte LISTDAT record is read into the 80-byte text_buf, running over text_part_buf
       and the first 20 breakdown_amounts; the City_*_Breakdown routine called next zeroes and
       sets the 15 amounts shown, and nothing here reads text_part_buf. */
    switch (breakdown_page) {
    case BREAKDOWN_FOOD_EATEN:  /* food eaten */
    case BREAKDOWN_FOOD_SURPLUS:  /* food surplus */
        first_label = 0;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            Load_LBX_Records_To_Buffer("LISTDAT", 0, text_buf, first_label + i, 1, TEXT_RECORD_SIZE);
            strcpy(breakdown_labels[i], text_buf);
        }
        City_Food_Breakdown(cur_city, breakdown_amounts);
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case BREAKDOWN_PRODUCTION:  /* production */
        first_label = NUM_BREAKDOWN_ROWS;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            Load_LBX_Records_To_Buffer("LISTDAT", 0, text_buf, first_label + i, 1, TEXT_RECORD_SIZE);
            strcpy(breakdown_labels[i], text_buf);
        }
        City_Production_Breakdown(cur_city, breakdown_amounts);
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case BREAKDOWN_GOLD:  /* gold */
        first_label = 2 * NUM_BREAKDOWN_ROWS;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            Load_LBX_Records_To_Buffer("LISTDAT", 0, text_buf, first_label + i, 1, TEXT_RECORD_SIZE);
            strcpy(breakdown_labels[i], text_buf);
        }
        City_Gold_Breakdown(cur_city, breakdown_amounts);
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case BREAKDOWN_POWER:  /* power */
        first_label = 3 * NUM_BREAKDOWN_ROWS;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            Load_LBX_Records_To_Buffer("LISTDAT", 0, text_buf, first_label + i, 1, TEXT_RECORD_SIZE);
            strcpy(breakdown_labels[i], text_buf);
        }
        City_Power_Breakdown(cur_city, breakdown_amounts);
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    case BREAKDOWN_RESEARCH:  /* research */
        first_label = 4 * NUM_BREAKDOWN_ROWS;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            Load_LBX_Records_To_Buffer("LISTDAT", 0, text_buf, first_label + i, 1, TEXT_RECORD_SIZE);
            strcpy(breakdown_labels[i], text_buf);
        }
        City_Research_Breakdown(cur_city, breakdown_amounts);
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                num_breakdown_rows++;
            }
        }
        break;
    }
    if (breakdown_page == BREAKDOWN_MAINTENANCE) {  /* building maintenance: breakdown_amounts lists the buildings */
        num_breakdown_rows = 0;
        for (i = 1; i < NUM_BUILDINGS; i++) {
            if (city_list[cur_city].buildings[i] == BUILT || city_list[cur_city].buildings[i] == REPLACED) {
                breakdown_amounts[num_breakdown_rows] = i;
                num_breakdown_rows++;
            }
        }
        if (num_breakdown_rows > MAX_MAINTENANCE_ROWS) {
            has_more = 1;
        }
    }
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        more_control = NO_CONTROL;
        if (has_more == 1) {
            more_control = Add_Click_Area(217, 166, 240, 175, "M", -1);
        }
        close_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == close_control) {
            done = 1;
        }
        if (input == more_control) {  /* "More" flips between the first 17 buildings and the rest */
            if (breakdown_first_row == 0) {
                breakdown_first_row = MAX_MAINTENANCE_ROWS;
            } else {
                breakdown_first_row = 0;
            }
        }
        if (done == 0) {
            Draw_Resource_Breakdown();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Controls();
    Clear_Help_Regions();
    Disable_Redraw_Routine();
}

/*
 * Draws the window of a city's breakdown of food, production, building maintenance, gold, power
 * or research (breakdown_page), as Run_Resource_Breakdown's redraw routine: each amount as icons
 * (a food deficit in its own icons, a minus before the Wizards Guild's power upkeep) and what gives
 * or takes it, "(Replaced)" after a building another has replaced; building maintenance lists up
 * to 17 buildings from breakdown_first_row.
 */
void far Draw_Resource_Breakdown(void)
{
    int draw_x;
    int x;
    int y;
    int height;
    int clip_bottom;
    int icons_right;
    int first_row;
    int labels_x;  /* past the widest icons */
    int n;
    int maintenance;
    register int i;
    int row;

    n = num_breakdown_rows;
    if (n > MAX_MAINTENANCE_ROWS) {
        n = MAX_MAINTENANCE_ROWS;
    }
    height = n * 8 + 15;
    x = 50;
    y = 100 - (height + 48) / 2;
    clip_bottom = y + height + 23;
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    /* the top picture, cut off where the bottom one goes */
    Set_Window(0, 0, SCREEN_WIDTH - 1, clip_bottom);
    Draw_Clipped_Picture(x, y, breakdown_top_picture);
    Reset_Window();
    Draw_Clipped_Picture(x, y + height + 24, breakdown_bottom_picture);
    row = y + 26;
    Set_Font_Colors(4, help_title_colors);
    switch (breakdown_page) {
    case BREAKDOWN_FOOD_EATEN:
    case BREAKDOWN_FOOD_SURPLUS:
        Draw_String_Centered(x + 103, row, "Food");
        row += 12;
        Set_Font_Colors(1, help_text_colors);
        icons_right = 0;
        labels_x = 0;
        first_row = row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = x + 20;
                n = abs(breakdown_amounts[i]);
                if (breakdown_amounts[i] < 0) {
                    icons_right = Draw_Breakdown_Icons(draw_x, row - 1, n, food_deficit_one_picture,
                        food_deficit_ten_picture);
                } else {
                    icons_right = Draw_Breakdown_Icons(draw_x, row - 1, n, resource_one_pictures[RESOURCE_FOOD],
                        resource_ten_pictures[RESOURCE_FOOD]);
                }
                if (icons_right > labels_x) {
                    labels_x = icons_right;
                }
                row += 8;
            }
        }
        row = first_row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = labels_x;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == FOOD_ROW_ANIMISTS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_ANIMISTS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == FOOD_ROW_GRANARY && city_list[cur_city].buildings[BUILDING_GRANARY] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == FOOD_ROW_FARMERS_MARKET &&
                    city_list[cur_city].buildings[BUILDING_FARMERS_MARKET] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == FOOD_ROW_FORESTERS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(draw_x, row, text_buf);
                row += 8;
            }
        }
        break;
    case BREAKDOWN_PRODUCTION:
        Draw_String_Centered(x + 103, row, "Production");
        row += 12;
        Set_Font_Colors(1, help_text_colors);
        icons_right = 0;
        labels_x = 0;
        first_row = row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = x + 20;
                n = abs(breakdown_amounts[i]);
                icons_right = Draw_Breakdown_Icons(draw_x, row - 1, n, resource_one_pictures[RESOURCE_PRODUCTION],
                    resource_ten_pictures[RESOURCE_PRODUCTION]);
                if (icons_right > labels_x) {
                    labels_x = icons_right;
                }
                row += 8;
            }
        }
        row = first_row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = labels_x;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == PRODUCTION_ROW_SAWMILL && city_list[cur_city].buildings[BUILDING_SAWMILL] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == PRODUCTION_ROW_FORESTERS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_FORESTERS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == PRODUCTION_ROW_MINERS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == PRODUCTION_ROW_MECHANICIANS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_MECHANICIANS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(draw_x, row, text_buf);
                row += 8;
            }
        }
        break;
    case BREAKDOWN_MAINTENANCE:
        Draw_String_Centered(x + 103, row, "Building Maintenance");
        row += 12;
        Set_Font_Colors(1, help_text_colors);
        n = num_breakdown_rows;
        if (n > MAX_MAINTENANCE_ROWS) {
            Draw_String(217, 167, "More");
            n = MAX_MAINTENANCE_ROWS;
        }
        icons_right = 0;
        labels_x = 0;
        first_row = row;
        for (i = 0; i < n && breakdown_first_row + i < num_breakdown_rows; i++) {
            draw_x = x + 20;
            maintenance = abs(building_data[breakdown_amounts[breakdown_first_row + i]].maintenance);
            icons_right = Draw_Breakdown_Icons(draw_x, row - 1, maintenance, resource_one_pictures[RESOURCE_GOLD],
                resource_ten_pictures[RESOURCE_GOLD]);
            if (icons_right > labels_x) {
                labels_x = icons_right;
            }
            row += 8;
        }
        row = first_row;
        for (i = 0; i < n && breakdown_first_row + i < num_breakdown_rows; i++) {
            draw_x = labels_x;
            Far_String_Copy(text_part_buf, 0, building_data[breakdown_amounts[breakdown_first_row + i]].name);
            strcpy(text_buf, text_part_buf);
            if (city_list[cur_city].buildings[breakdown_amounts[breakdown_first_row + i]] == REPLACED) {
                strcat(text_buf, " (Replaced)");
            }
            Draw_String(draw_x, row, text_buf);
            row += 8;
        }
        break;
    case BREAKDOWN_GOLD:
        Draw_String_Centered(x + 103, row, "Gold");
        row += 12;
        Set_Font_Colors(1, help_text_colors);
        icons_right = 0;
        labels_x = 0;
        first_row = row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = x + 20;
                n = abs(breakdown_amounts[i]);
                icons_right = Draw_Breakdown_Icons(draw_x, row - 1, n, resource_one_pictures[RESOURCE_GOLD],
                    resource_ten_pictures[RESOURCE_GOLD]);
                if (icons_right > labels_x) {
                    labels_x = icons_right;
                }
                row += 8;
            }
        }
        row = first_row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = labels_x;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == GOLD_ROW_MINERS_GUILD && city_list[cur_city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == GOLD_ROW_MARKETPLACE && city_list[cur_city].buildings[BUILDING_MARKETPLACE] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == GOLD_ROW_BANK && city_list[cur_city].buildings[BUILDING_BANK] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == GOLD_ROW_MERCHANTS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_MERCHANTS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(draw_x, row, text_buf);
                row += 8;
            }
        }
        break;
    case BREAKDOWN_POWER:
        Draw_String_Centered(x + 103, row, "Magical Power");
        row += 12;
        Set_Font_Colors(1, help_text_colors);
        icons_right = 0;
        labels_x = 0;
        first_row = row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = x + 20;
                /* the Wizards Guild's upkeep, as a minus */
                if (i == POWER_ROW_WIZARDS_GUILD &&
                    (city_list[cur_city].buildings[BUILDING_WIZARDS_GUILD] == REPLACED ||
                               city_list[cur_city].buildings[BUILDING_WIZARDS_GUILD] == BUILT)) {
                    Draw_String(draw_x - 4, row, "-");
                }
                n = abs(breakdown_amounts[i]);
                icons_right = Draw_Breakdown_Icons(draw_x, row - 1, n, resource_one_pictures[RESOURCE_POWER],
                    resource_ten_pictures[RESOURCE_POWER]);
                if (icons_right > labels_x) {
                    labels_x = icons_right;
                }
                row += 8;
            }
        }
        row = first_row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = labels_x;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == POWER_ROW_SHRINE && city_list[cur_city].buildings[BUILDING_SHRINE] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == POWER_ROW_TEMPLE && city_list[cur_city].buildings[BUILDING_TEMPLE] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == POWER_ROW_PARTHENON && city_list[cur_city].buildings[BUILDING_PARTHENON] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == POWER_ROW_CATHEDRAL && city_list[cur_city].buildings[BUILDING_CATHEDRAL] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == POWER_ROW_ALCHEMISTS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_ALCHEMISTS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == POWER_ROW_WIZARDS_GUILD && city_list[cur_city].buildings[BUILDING_WIZARDS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == POWER_ROW_MINERS_GUILD && city_list[cur_city].buildings[BUILDING_MINERS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(draw_x, row, text_buf);
                row += 8;
            }
        }
        break;
    case BREAKDOWN_RESEARCH:
        Draw_String_Centered(x + 103, row, "Spell Research");
        row += 12;
        Set_Font_Colors(1, help_text_colors);
        icons_right = 0;
        labels_x = 0;
        first_row = row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = x + 20;
                n = abs(breakdown_amounts[i]);
                icons_right = Draw_Breakdown_Icons(draw_x, row - 1, n, resource_one_pictures[RESOURCE_RESEARCH],
                    resource_ten_pictures[RESOURCE_RESEARCH]);
                if (icons_right > labels_x) {
                    labels_x = icons_right;
                }
                row += 8;
            }
        }
        row = first_row;
        for (i = 0; i < NUM_BREAKDOWN_ROWS; i++) {
            if (breakdown_amounts[i] != 0) {
                draw_x = labels_x;
                strcpy(text_buf, breakdown_labels[i]);
                if (i == RESEARCH_ROW_LIBRARY && city_list[cur_city].buildings[BUILDING_LIBRARY] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == RESEARCH_ROW_SAGES_GUILD && city_list[cur_city].buildings[BUILDING_SAGES_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == RESEARCH_ROW_UNIVERSITY && city_list[cur_city].buildings[BUILDING_UNIVERSITY] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                if (i == RESEARCH_ROW_WIZARDS_GUILD &&
                    city_list[cur_city].buildings[BUILDING_WIZARDS_GUILD] == REPLACED) {
                    strcat(text_buf, " (Replaced)");
                }
                Draw_String(draw_x, row, text_buf);
                row += 8;
            }
        }
        break;
    }
}

/*
 * Draws a breakdown row's amount from (x, y): ten_picture icons for its tens, then one_picture
 * icons for the rest, closer when more than 3; returns the x past them, where the label may go.
 */
int far Draw_Breakdown_Icons(int x, int y, int amount, int one_picture, int ten_picture)
{
    int step;
    int tens;
    int i;

    tens = amount / 10;
    if (tens > 0) {
        step = 8;
        for (i = 0; i < tens; i++) {
            Draw_Picture(x + i * step, y, ten_picture);
        }
        x = x + tens * step + 6;
        amount = amount - tens * 10;
    }
    if (amount > 0) {
        if (amount > 3) {
            step = 6;
        } else {
            step = 8;
        }
        for (i = 0; i < amount; i++) {
            Draw_Picture(x + i * step, y, one_picture);
        }
        x = x + amount * step + 4;
    }
    return x;
}
