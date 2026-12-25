/*
 * Outposts: founding and naming one, the outpost screen, and where a city may be built; and what the
 * Awareness spell reveals.
 */
#include "GLOBALS.H"
int unused_C2A6;
int outpost_just_founded; /* 1 just founded (no unit controls), 0 viewing an existing outpost */
int num_outpost_units;
int outpost_units[10]; /* unit_list indices */

/* Create Outpost: founds an outpost of race for owner on square x, y of plane in place of the
   settlers unit, which is removed, showing the human player's new outpost and letting them name it;
   returns 1 if founded, 0 if the site or the city count forbids. */
int far Found_Outpost(int x, int y, int plane, int race, int owner, int settlers)
{
    int result, music;
    int city, wizard;

    result = City_Site_Problem(x, y, plane);
    if (result == 0) {
        if (Add_City() == 1) {
            Remove_Unit(settlers, REMOVE_DISMISSED);
            city = city_count - 1;
            cur_city = city;
            city_list[city].population_tens = 3;
            city_list[city].x = x;
            city_list[city].y = y;
            city_list[city].plane = plane;
            city_list[city].owner = owner;
            city_list[city].race = race;
            if (owner == human_player) {
                Fade_Music_And_Stop_Sound();
                if (settings.event_music == 1) {
                    music = Load_LBX_Entry_Into_Space("MUSIC", MUSIC_NEW_OUTPOST, music_buf);
                    Play_Music_Or_Sound(music);
                }
                Run_Outpost_Screen(1, -1, -1);
                Name_New_Outpost(cur_city, owner);
                Play_Background_Music();
                Explore_Scouting_Range(x, y, plane, 2);
            } else {
                Pick_City_Name(city_list[city].race, city_list[city].name);
            }
            for (wizard = 0; wizard < num_players; wizard++) {
                if (wizard_records[wizard].enchantments[GLOBAL_AWARENESS] > 0) {
                    if (wizard == human_player)
                        Explore_Scouting_Range(x, y, plane, 1);
                    else
                        Far_Set_Bit(wizard, &city_list[city].known_to_wizards);
                }
            }
            city_list[city].x = x;  /* stored a second time, as the original does */
            city_list[city].y = y;
            city_list[city].plane = plane;
            city_list[city].owner = owner;
            city_list[city].race = race;
            Explore_Hook_Near_Human_Cities();
            Update_City_Economy(city);
            Build_Road(x, y, plane);
            Update_City_Areas();
            Update_Road_Connections();
            result = 1;
        } else {
            if (owner == human_player)
                Show_Warning("No more outposts may be built.");
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}

/* Runs the outpost screen of cur_city: turning off the human player's city spells, and unless
   just_founded, clicking a unit to select the outpost's units on the map or right-clicking it to
   view it; the callers' zoom origin goes unused. */
void far Run_Outpost_Screen(int just_founded, int unused_zoom_x, int unused_zoom_y)
{
    int i, input;
    int done, close_control, x1, y1, x2, y2, x, y, redraw;

    redraw = 0;
    screen_transition = TRANSITION_NONE;
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Show_Back_Page();
    Save_Back_Page_To_Page_2();
    /* where the outpost window stands */
    x = 30;
    y = 50;
    outpost_just_founded = just_founded;
    num_outpost_units = 0;
    List_City_Garrison(cur_city, &num_outpost_units, outpost_units);
    Allocate_Outpost_Screen_Buffers();
    Fill_City_Spell_List();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Outpost_Screen, 1);
    Clear_Help_Regions();
    Set_Outpost_Screen_Help();
    unused_C2A6 = 0;
    Set_Input_Delay(1);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        for (i = 0; i < MAX_STACK_UNITS; i++) group_unit_controls[i] = -100;
        /* the units can be clicked only when the screen was opened by the player */
        if (outpost_just_founded == 0) {
            for (i = 0; i < num_outpost_units; i++) {
                Get_Outpost_Unit_Box(i, &x1, &y1, &x2, &y2);
                group_unit_controls[i] = Add_Click_Area(x1, y1, x2, y2, "", -1);
            }
        }
        Add_City_Spell_List_Controls(x + 114, y + 54);
        close_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == close_control) {
            Play_Click_Sound();
            done = -1;
        }
        /* a click on one of the player's own city spells offers to turn it off */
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
                    if (num_city_spells > CITY_SPELL_ROWS)
                        city_spells_scroll = 1;
                    else
                        first_shown_city_spell = 0;
                }
                Disable_Redraw_Routine();
                Set_Redraw_Routine(Draw_Outpost_Screen, 1);
                redraw = 1;
                Reset_Map_Draw();
                Clear_Help_Regions();
                Set_Outpost_Screen_Help();
                break;
            }
        }
        /* the spell list turns a page of 6 at a time */
        if (input == city_spells_up_control) {
            Play_Click_Sound();
            first_shown_city_spell -= CITY_SPELL_ROWS;
            /* BUG: with 12 city spells (any multiple of 6), the up arrow on the first page leaves
               the list on the first page instead of turning to the last. Below 0,
               first_shown_city_spell becomes num_city_spells / 6 * 6, one page past the end,
               which Add_City_Spell_List_Controls puts back to 0 before the list is drawn; the
               copy in CITYSCR.C steps back to the last full page. Fixed in CP 1.60. */
            if (first_shown_city_spell < 0)
                first_shown_city_spell = num_city_spells / CITY_SPELL_ROWS * CITY_SPELL_ROWS;
            redraw = 1;
        }
        if (input == city_spells_down_control) {
            Play_Click_Sound();
            first_shown_city_spell += CITY_SPELL_ROWS;
            if (first_shown_city_spell >= num_city_spells) first_shown_city_spell = 0;
            redraw = 1;
        }
        /* a click on a unit selects the outpost's units on the map, a right-click shows its view */
        for (i = 0; i < num_outpost_units; i++) {
            if (group_unit_controls[i] == input) {
                Play_Click_Sound();
                if (city_list[cur_city].owner == human_player) {
                    map_focus_x = city_list[cur_city].x;
                    map_focus_y = city_list[cur_city].y;
                    Select_Group_At_Square(human_player, &map_view_x, &map_view_y, map_plane, map_focus_x, map_focus_y);
                }
                done = -1;
                break;
            }
        }
        for (i = 0; i < num_outpost_units; i++) {
            if (-group_unit_controls[i] == input) {
                Play_Click_Sound();
                Clear_Help_Regions();
                Get_Outpost_Unit_Box(i, &x1, &y1, &x2, &y2);
                Show_Overland_Unit_View(outpost_units[i], x1 + 1, y1 + 1, x2 + 1, y2 + 1);
                Allocate_Outpost_Screen_Buffers();
                Disable_Redraw_Routine();
                Set_Redraw_Routine(Draw_Outpost_Screen, 1);
                Clear_Help_Regions();
                Set_Outpost_Screen_Help();
                redraw = 1;
                break;
            }
        }
        if (done == 0 && redraw == 0) {
            Restore_Back_Page_From_Page_2();
            Draw_Outpost_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    screen_transition = TRANSITION_DISSOLVE;
}

/* Draws the outpost screen of cur_city: its view, units, houses (full ones for its population),
   title ("New Outpost Founded" or "Outpost Of" its name), city spells and race. */
void far Draw_Outpost_Screen(void)
{
    int x, y, x1, y1, x2, y2, population, house_type;
    char colors[6];
    int i;

    x = 30;
    y = 50;
    Reset_Window();
    help_regions[0].help_entry = race_types[city_list[cur_city].race].house_type + HELP_ON_OUTPOST_SIZE;
    Set_Draw_To_Back_Page();
    Draw_Picture(x, y, outpost_background_picture);
    Draw_Outpost_View(cur_city, x + 185, y + 30);
    Reset_Window();
    if (num_outpost_units > 0) help_regions[1].help_entry = HELP_NONE;
    else help_regions[1].help_entry = HELP_ON_CITY_GARRISON;
    for (i = 0; i < num_outpost_units; i++) {
        Get_Outpost_Unit_Box(i, &x1, &y1, &x2, &y2);
        Draw_Unit_Picture(x1, y1, outpost_units[i], DRAW_UNIT_SELECTED);
    }
    house_type = race_types[city_list[cur_city].race].house_type;
    population = Outpost_Population(cur_city);
    for (i = 0; i < 10; i++) {
        x1 = x + i * 14 + 8;
        y1 = y + 31;
        if (i < population) Draw_Picture(x1, y1, outpost_full_house_pictures[house_type]);
        else Draw_Picture(x1, y1, outpost_empty_house_pictures[house_type]);
    }
    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    Set_Text_Background_Color(0x1A);
    Set_Text_Shadow_Color(1);
    if (outpost_just_founded == 1) {
        Draw_String_Centered(x + 124, y + 6, "New Outpost Founded");
    } else {
        strcpy(text_buf, "Outpost Of ");
        Far_String_Copy(text_part_buf, 0, city_list[cur_city].name);
        strcat(text_buf, text_part_buf);
        Draw_String_Centered(x + 124, y + 6, text_buf);
    }
    Draw_City_Spell_List(x + 114, y + 54);
    colors[0] = 0xBE;
    colors[1] = 0xB3;
    Set_Font_Colors(0, colors);
    Set_Text_Shadow_Color(0x13);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Draw_String(x + 6, y + 23, race_types[city_list[cur_city].race].name);
}

/* Allocates the outpost screen's near buffers anew: its text buffers and the lists of city
   spells, their owners and controls; and empties screen_space. */
void far Allocate_Outpost_Screen_Buffers(void)
{
    int unused_block;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    city_spell_list = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    city_spell_owners = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    city_spell_controls = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    unused_block = Allocate_First_Space_Block(screen_space, 1); /* the original stores the unused_block segment */
}

/* Gives the box of the idx-th unit in the outpost screen's grid of units, five to a row;
   the screen's window is at 30, 50. */
void far Get_Outpost_Unit_Box(int idx, int *x1, int *y1, int *x2, int *y2)
{
    int x, y;

    x = 30;
    y = 50;
    *x1 = x + (idx % 5) * 20 + 6;
    *y1 = y + (idx / 5) * 24 + 53;
    *x2 = *x1 + 17;
    *y2 = *y1 + 15;
}

/* Lets the human player name a newly founded outpost, city, in the New Outpost dialog: offers a name
   picked for its race, kept if the player clears it. The owner goes unused. */
void far Name_New_Outpost(int city, int unused_owner)
{
    int unused_result, x, y;  /* result: Edit_Text's -1 for Esc, unused (Esc keeps the typed name too) */
    char name[16];
    char picked_name[16];
    char cursor_colors[14];

    screen_transition = TRANSITION_NONE;
    cursor_colors[0] = 0x61;
    cursor_colors[1] = 0x61;
    cursor_colors[2] = 0x62;
    cursor_colors[3] = 0x62;
    cursor_colors[4] = 0x63;
    cursor_colors[5] = 0x63;
    cursor_colors[6] = 0x64;
    cursor_colors[7] = 0x64;
    cursor_colors[8] = 0x65;
    cursor_colors[9] = 0x65;
    cursor_colors[10] = 0x66;
    cursor_colors[11] = 0x66;
    cursor_colors[12] = 0x67;
    cursor_colors[13] = 0x67;
    x = 85;
    y = 100;
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Show_Back_Page();
    Set_Mouse_Regions(1, standard_mouse_regions);
    Pick_City_Name(city_list[city].race, city_list[city].name);
    Far_String_Copy(name, 0, city_list[city].name);
    strcpy(picked_name, name);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_New_Outpost_Dialog, 1);
    Clear_Controls();
    Set_Font(4, 4, 3, 3);
    Set_Font_Space_Width(1);
    Set_Text_Background_Color(0x67);
    unused_result = Edit_Text(x + 16, y + 21, 75, name, 12, 0, 0, 0, cursor_colors, -1);
    Trim_String(name);
    if (strlen(name) < 1)
        strcpy(name, picked_name);
    Far_String_Copy(city_list[city].name, name, 0);
    Disable_Redraw_Routine();
    Clear_Controls();
}

/* Redraws the New Outpost dialog, in which the player names a newly founded outpost: the dialog's
   picture and its title. */
void far Draw_New_Outpost_Dialog(void)
{
    int x, y;

    x = 85;
    y = 100;
    Draw_Picture(x, y, name_dialog_picture);
    Set_Font(4, 4, 0, 0);
    Draw_String(x + 10, y + 6, "New Outpost");
}

/* Whether a city may be built on square x, y of a plane: 0 if so, else why not, as the
   Surveyor says it: a SITE_PROBLEM_ constant. */
int far City_Site_Problem(int x, int y, int plane)
{
    int distance;
    int i;

    if (Square_Is_Sailable(x, y, plane) == 1) return SITE_PROBLEM_WATER;
    for (i = 0; i < NUM_TOWERS; i++)
        if (tower_sites[i].x == x && tower_sites[i].y == y) return SITE_PROBLEM_TOWER;
    for (i = 0; i < NUM_NODES; i++)
        if (magic_nodes[i].plane == plane && magic_nodes[i].y == y && magic_nodes[i].x == x) return SITE_PROBLEM_NODE;
    for (i = 0; i < NUM_LAIR_SITES; i++)
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1 && lair_sites[i].y == y &&
            lair_sites[i].x == x)
            return SITE_PROBLEM_LAIR;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane) {
            distance = Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, MAP_WIDTH);
            if (distance <= 3) return SITE_PROBLEM_CITY_NEAR;
        }
    }
    return SITE_PROBLEM_NONE;
}

/* Casting Awareness: reveals every city to the wizard, exploring each city's square for the human
   player and marking each city known to a computer wizard. */
void far Awareness_Reveal_Cities(int wizard)
{
    int city;

    for (city = 0; city < city_count; city++) {
        if (wizard == human_player)
            Explore_Scouting_Range(city_list[city].x, city_list[city].y, city_list[city].plane, 1);
        else
            Far_Set_Bit(wizard, &city_list[city].known_to_wizards);
    }
}
