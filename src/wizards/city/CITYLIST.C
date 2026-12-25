/*
 * The Cities screen: the list of the human player's cities, with a minimap and the city spells of the
 * row under the mouse.
 */
#include "GLOBALS.H"
int cities_screen_cur_row; /* shown row (0-8) under the mouse, drawn highlighted */
int cities_screen_first_row; /* first_shown_row kept while a city's screen is open */
int cities_screen_num_cities;
int num_cities_screen_row_controls;
int cities_screen_row_controls[CITY_LIST_ROWS]; /* one per shown row; minus the value is a right-click */
int unused_C0B2;
int unused_C0B4;
int *cities_screen_cities; /* city_list indices of the player's cities */
int *cities_screen_shown_cities; /* city_list indices of the shown rows' cities */

/* Runs the cities screen: lists the human player's cities and scrolls them; a click
   on a row goes to that city's screen (an outpost's square on the main screen), a right-click to
   its build screen or outpost screen, and OK or Escape back to the main screen. */
void far Run_Cities_Screen(void)
{
    int done;
    int hovered;
    int up_left_button;
    int down_left_button;
    int up_right_button;
    int down_right_button;
    int up_key;
    int down_key;
    int ok_button;
    int redraw;
    int escape_key;
    int num_garrison;
    int garrison[MAX_STACK_UNITS];
    int i;
    int input;

    Load_Cities_Screen();
    Load_Picture_Base_Palette(cities_screen_background_picture);
    Apply_Palette();
    Unflag_Palette_Range(0, 0xF3);
    Flag_Palette_Range(0, 0xFF);
    Build_Remap_Table_Range(0, 1);
    unused_C0B4 = 16;
    unused_C0B2 = 16;
    List_Player_Cities();
    first_shown_row = cities_screen_first_row;
    List_Shown_Cities();
    /* LATENT BUG: the garrison listed would be that of whichever city's index is the first
       shown row's number, not of a city on the screen. first_shown_row, a row number, is passed
       to List_City_Garrison as a city_list index; nothing sets it off, as num_garrison and
       garrison are never read. */
    List_City_Garrison(first_shown_row, &num_garrison, garrison);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Cities_Screen, 1);
    Set_Input_Delay(1);
    Draw_City_List_Minimap();
    Set_Mouse_Regions(1, standard_mouse_regions);
    Count_Shown_City_Rows();
    cities_screen_cur_row = 0;
    Set_Cities_Screen_Help();
    Set_Input_Delay(2);
    redraw = 0;
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_City_Row_Controls();
        Set_Font(0, 0, 6, COLOR_SET_CUSTOM);
        ok_button = Add_Button(239, 182, "", cities_screen_ok_button_picture, "O", -1);
        escape_key = Add_Hotkey(HOTKEY_ESC);
        if (first_shown_row == 0) {
            help_regions[0].help_entry = HELP_NONE;
            help_regions[2].help_entry = HELP_NONE;
            up_key = NO_CONTROL;
            up_left_button = NO_CONTROL;
            up_right_button = NO_CONTROL;
        } else {
            help_regions[0].help_entry = HELP_ON_UP_ARROW;
            help_regions[2].help_entry = HELP_ON_UP_ARROW;
            up_key = Add_Hotkey("U");
            up_left_button = Add_Button(11, 26, "", cities_screen_up_arrow_picture, "", -1);
            up_right_button = Add_Button(299, 26, "", cities_screen_up_arrow_picture, "", -1);
        }
        if (first_shown_row + CITY_LIST_ROWS == cities_screen_num_cities ||
            num_shown_rows == cities_screen_num_cities) {
            help_regions[1].help_entry = HELP_NONE;
            help_regions[3].help_entry = HELP_NONE;
            down_key = NO_CONTROL;
            down_left_button = NO_CONTROL;
            down_right_button = NO_CONTROL;
        } else {
            help_regions[1].help_entry = HELP_ON_DOWN_ARROW;
            help_regions[3].help_entry = HELP_ON_DOWN_ARROW;
            down_key = Add_Hotkey("D");
            down_left_button = Add_Button(11, 139, "", cities_screen_down_arrow_picture, "", -1);
            down_right_button = Add_Button(299, 139, "", cities_screen_down_arrow_picture, "", -1);
        }
        input = Get_Input();
        hovered = Get_Hovered_Control();
        if (input == -1 || input == ok_button || input == escape_key) {
            Play_Click_Sound();
            done = 1;
            cur_screen = SCREEN_MAIN;
        }
        /* up goes back 5 rows; down goes on 5 rows, or 1 near the end */
        if (input == up_left_button || input == up_right_button || input == up_key) {
            Play_Click_Sound();
            if (first_shown_row != 0) {
                if (first_shown_row - 5 >= 0)
                    first_shown_row -= 5;
                else
                    first_shown_row = 0;
                List_Shown_Cities();
                redraw = 1;
            }
        }
        if (input == down_left_button || input == down_right_button || input == down_key) {
            Play_Click_Sound();
            if (first_shown_row + CITY_LIST_ROWS < cities_screen_num_cities) {
                if (first_shown_row + CITY_LIST_ROWS + 5 < cities_screen_num_cities)
                    first_shown_row += 5;
                else
                    first_shown_row++;
                List_Shown_Cities();
                redraw = 1;
            }
        }
        /* a click on a city goes to its screen, or on an outpost to the map */
        for (i = 0; i < num_cities_screen_row_controls; i++) {
            if (cities_screen_row_controls[i] == input) {
                Play_Click_Sound();
                cur_city = cities_screen_shown_cities[i];
                if (city_list[cur_city].size == CITY_OUTPOST) {
                    map_plane = city_list[cur_city].plane;
                    Center_Map_View(&map_view_x, &map_view_y, city_list[cur_city].x, city_list[cur_city].y,
                        city_list[cur_city].plane);
                    cur_screen = SCREEN_MAIN;
                } else {
                    map_plane = city_list[cur_city].plane;
                    Center_Map_View(&map_view_x, &map_view_y, city_list[cur_city].x, city_list[cur_city].y,
                        city_list[cur_city].plane);
                    cur_screen = SCREEN_CITY;
                }
                done = 1;
                break;
            }
        }
        /* a right-click opens the outpost screen here, or leaves for the city's build screen */
        for (i = 0; i < num_cities_screen_row_controls; i++) {
            if (-cities_screen_row_controls[i] == input) {
                Play_Click_Sound();
                cities_screen_first_row = first_shown_row;
                cur_city = cities_screen_shown_cities[i];
                if (city_list[cur_city].size == CITY_OUTPOST) {
                    Run_Outpost_Screen(0, -1, -1);
                    Set_Redraw_Routine(Draw_Cities_Screen, 1);
                    Load_Cities_Screen();
                    List_Player_Cities();
                    List_Shown_Cities();
                    /* LATENT BUG: the garrison listed would be that of whichever city's index is
                       the first shown row's number, not of a city on the screen. first_shown_row, a
                       row number, is passed to List_City_Garrison as a city_list index; nothing
                       sets it off, as num_garrison and garrison are never read. */
                    List_City_Garrison(first_shown_row, &num_garrison, garrison);
                    Draw_City_List_Minimap();
                    redraw = 1;
                } else {
                    cur_screen = SCREEN_BUILD;
                    build_screen_caller = BUILD_SCREEN_FROM_CITY_LIST;
                    done = 1;
                }
                break;
            }
        }
        /* the city under the pointer is highlighted and described */
        for (i = 0; i < num_cities_screen_row_controls; i++) {
            if (cities_screen_row_controls[i] == hovered) {
                cities_screen_cur_row = i;
                break;
            }
        }
        if (done == 0 && redraw == 0) {
            Draw_Cities_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    Reset_Window();
    Clear_Controls();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Shade_Remap_Table();
}

/* Draws the city list screen's minimap, centered on the highlighted row's city with its square
   marked. */
void far Draw_City_List_Minimap(void)
{
    int x;
    int y;
    int plane;

    x = city_list[cities_screen_shown_cities[cities_screen_cur_row]].x;
    y = city_list[cities_screen_shown_cities[cities_screen_cur_row]].y;
    plane = city_list[cities_screen_shown_cities[cities_screen_cur_row]].plane;
    Draw_Minimap_Marking_Square(42, 162, 49, 33, plane, x, y);
}

/* Sets up the cities screen: allocates its city lists (100 cities, 9 shown rows), text and city
   spell buffers and minimap picture, and loads its background, OK button and scroll arrow pictures. */
void far Load_Cities_Screen(void)
{
    cities_screen_cities = Near_Allocate_First(MAX_CITIES * sizeof(int));
    cities_screen_shown_cities = Near_Allocate_Next(CITY_LIST_ROWS * sizeof(int));
    text_buf = Near_Allocate_Next(80);
    city_spell_list = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    city_spell_owners = Near_Allocate_Next(NUM_CITY_SPELLS * sizeof(int));
    minimap_picture = Allocate_First_Space_Block(screen_space, 0x99);
    cities_screen_background_picture = Append_LBX_Entry_To_Space("RELOAD", 21, screen_space);
    cities_screen_ok_button_picture = Append_LBX_Entry_To_Space("RELOAD", 22, screen_space);
    cities_screen_up_arrow_picture = Append_LBX_Entry_To_Space("ARMYLIST", 1, screen_space);
    cities_screen_down_arrow_picture = Append_LBX_Entry_To_Space("ARMYLIST", 2, screen_space);
}

/* Draws the cities screen: scroll arrows, title, column headers, the human player's gold and
   mana, a row per shown city (cities_screen_cur_row's highlighted) and that city's name, city
   spells and minimap. */
void far Draw_Cities_Screen(void)
{
    int city;
    int n;  /* the unit type produced, then the number of city spells shown */
    int producing;
    int production_left;
    int turns;
    char title_colors[6];
    char colors[6];
    int i;
    int top;

    Count_Shown_City_Rows();
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, cities_screen_background_picture);
    if (first_shown_row == 0 && cities_screen_num_cities > CITY_LIST_ROWS) {
        Set_Picture_Frame(cities_screen_up_arrow_picture, 1);
        Draw_Picture(11, 26, cities_screen_up_arrow_picture);
        Set_Picture_Frame(cities_screen_up_arrow_picture, 1);
        Draw_Picture(299, 26, cities_screen_up_arrow_picture);
    } else if (cities_screen_num_cities > CITY_LIST_ROWS) {
        Set_Picture_Frame(cities_screen_up_arrow_picture, 0);
        Draw_Picture(11, 26, cities_screen_up_arrow_picture);
        Set_Picture_Frame(cities_screen_up_arrow_picture, 0);
        Draw_Picture(299, 26, cities_screen_up_arrow_picture);
    }
    if (cities_screen_num_cities > CITY_LIST_ROWS && (first_shown_row + CITY_LIST_ROWS == cities_screen_num_cities ||
        num_shown_rows == cities_screen_num_cities)) {
        Set_Picture_Frame(cities_screen_down_arrow_picture, 1);
        Draw_Picture(11, 139, cities_screen_down_arrow_picture);
        Set_Picture_Frame(cities_screen_down_arrow_picture, 1);
        Draw_Picture(299, 139, cities_screen_down_arrow_picture);
    } else if (cities_screen_num_cities > CITY_LIST_ROWS) {
        Set_Picture_Frame(cities_screen_down_arrow_picture, 0);
        Draw_Picture(11, 139, cities_screen_down_arrow_picture);
        Set_Picture_Frame(cities_screen_down_arrow_picture, 0);
        Draw_Picture(299, 139, cities_screen_down_arrow_picture);
    }
    strcpy(text_buf, "The Cities Of ");
    strcat(text_buf, wizard_records[human_player].name);
    /* the title's outline, in three shades, then the title itself */
    for (i = 0; i < 5; i++)
        colors[i] = 0xED;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(162, 5, text_buf);
    Draw_String_Centered(161, 5, text_buf);
    Draw_String_Centered(162, 4, text_buf);
    for (i = 0; i < 5; i++)
        colors[i] = 0xEE;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(161, 3, text_buf);
    Draw_String_Centered(160, 4, text_buf);
    for (i = 0; i < 5; i++)
        colors[i] = 0xEF;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(161, 4, text_buf);
    title_colors[0] = 0xEC;
    title_colors[1] = 0xB1;
    title_colors[2] = 0xB2;
    title_colors[3] = 0xB1;
    title_colors[4] = 0xB0;
    Set_Font_Colors(4, title_colors);
    Draw_String_Centered(160, 3, text_buf);
    Set_Text_Shadow_Color(0xE7);
    colors[0] = 0xEC;
    colors[1] = 0x81;
    colors[2] = 0x81;
    Set_Font_Colors(1, colors);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Draw_String(32, 17, "Name");
    Draw_String(88, 17, "Race");
    Draw_String(136, 17, "Pop");
    Draw_String(154, 17, "Gold");
    Draw_String(176, 17, "Prd");
    Draw_String(197, 17, "Producing");
    Draw_String(272, 17, "Time");
    itoa(wizard_records[human_player].gold, text_buf, 10);
    strcat(text_buf, "GP");
    Draw_String_Centered(242, 172, text_buf);
    itoa(wizard_records[human_player].mana, text_buf, 10);
    strcat(text_buf, "MP");
    Draw_String_Centered(276, 172, text_buf);
    Set_Font_Space_Width(1);
    for (i = 0; i < num_shown_rows; i++) {
        city = cities_screen_shown_cities[i];
        /* both shadows are the same */
        if (i == cities_screen_cur_row)
            Set_Text_Shadow_Color(0xE7);
        else
            Set_Text_Shadow_Color(0xE7);
        if (i == cities_screen_cur_row) {
            unused_C0BE = 0;
            top = i * 14 + 25;
            Draw_Rectangle_Effect(30, top + 1, 81, top + 9, RECTANGLE_REMAP, 1);
            Draw_Rectangle_Effect(86, top + 1, 130, top + 9, RECTANGLE_REMAP, 1);
            Draw_Rectangle_Effect(135, top + 1, 150, top + 9, RECTANGLE_REMAP, 1);
            Draw_Rectangle_Effect(155, top + 1, 170, top + 9, RECTANGLE_REMAP, 1);
            Draw_Rectangle_Effect(175, top + 1, 190, top + 9, RECTANGLE_REMAP, 1);
            Draw_Rectangle_Effect(195, top + 1, 270, top + 9, RECTANGLE_REMAP, 1);
            Draw_Rectangle_Effect(275, top + 1, 289, top + 9, RECTANGLE_REMAP, 1);
        }
        Draw_Far_String(31, i * 14 + 27, city_list[city].name);  /* the name begins the record */
        Draw_String(87, i * 14 + 27, race_types[city_list[city].race].name);
        Draw_Number_Right(148, i * 14 + 27, city_list[city].population);
        Draw_Number_Right(168, i * 14 + 27, city_list[city].gold - city_list[city].maintenance);
        Draw_Number_Right(188, i * 14 + 27, city_list[city].production);
        producing = city_list[city].producing;
        if (producing >= PRODUCING_UNIT) {
            n = producing - PRODUCING_UNIT;
            strcpy(text_buf, unit_types[n].name);
        } else {
            Far_String_Copy(text_buf, 0, building_data[producing].name);
        }
        Draw_String(196, i * 14 + 27, text_buf);
        production_left = City_Production_Left(producing, city);
        turns = City_Production_Turns(production_left, city);
        Draw_Number_Right(287, i * 14 + 27, turns);
    }
    if (cities_screen_num_cities > 0) {
        city = cities_screen_shown_cities[cities_screen_cur_row];
        Set_Text_Shadow_Color(0xE7);
        colors[0] = 0xEC;
        colors[1] = 0x81;
        colors[2] = 0x81;
        Set_Font_Colors(1, colors);
        Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
        Far_String_Copy(text_buf, 0, city_list[city].name);
        String_To_Upper(text_buf);
        Draw_String(99, 158, text_buf);
        List_City_Spells(city, city_spell_list, city_spell_owners, &num_city_spells);
        n = num_city_spells;
        if (n > CITY_LIST_SPELLS)
            n = CITY_LIST_SPELLS;
        Draw_City_Spell_Columns(100, 168, city_spell_list, city_spell_owners, n);
        Draw_City_List_Minimap();
    }
}

/* Lists the human player's cities for the city list screen; a city producing nothing (0)
   is set to Housing (2). */
void far List_Player_Cities(void)
{
    int city;

    cities_screen_num_cities = 0;
    for (city = 0; city < city_count; city++) {
        if (city_list[city].owner == human_player) {
            cities_screen_cities[cities_screen_num_cities] = city;
            cities_screen_num_cities++;
            if (city_list[city].producing == BUILDING_NONE)
                city_list[city].producing = BUILDING_HOUSING;
        }
    }
}

/* Copies the cities of the shown page, from first_shown_row on, into the shown rows. */
void far List_Shown_Cities(void)
{
    int row;

    Count_Shown_City_Rows();
    for (row = 0; row < num_shown_rows; row++)
        cities_screen_shown_cities[row] = cities_screen_cities[row + first_shown_row];
}

/* Adds a click area over each shown row of the city list, keeping its control in
   cities_screen_row_controls. */
void far Add_City_Row_Controls(void)
{
    int row, left;
    int top, right, bottom;

    num_cities_screen_row_controls = 0;
    Count_Shown_City_Rows();
    for (row = 0; row < num_shown_rows; row++) {
        left = 30;
        top = row * 14 + 26;
        right = left + 259;
        bottom = top + 8;
        cities_screen_row_controls[num_cities_screen_row_controls] = Add_Click_Area(left, top, right, bottom, "", -1);
        num_cities_screen_row_controls++;
    }
}

/* Sets how many rows the city list shows: 9, or all the player's cities if fewer.
   first_shown_row is never negative, so the first cap always leaves 9. */
void far Count_Shown_City_Rows(void)
{
    num_shown_rows = first_shown_row + CITY_LIST_ROWS;
    if (num_shown_rows > CITY_LIST_ROWS)
        num_shown_rows = CITY_LIST_ROWS;
    if (num_shown_rows > cities_screen_num_cities)
        num_shown_rows = cities_screen_num_cities;
}
