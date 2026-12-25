/*
 * The advisors: the list to pick one from, and the Tax Collector's, Historian's, Astrologer's,
 * Cartographer's and Grand Vizier's screens.
 */
#include "GLOBALS.H"
int cartographer_plane;
int cartographer_map_picture;
int cartographer_map_y;
int cartographer_map_x;
int astrologer_screen_y;
int astrologer_screen_x;
int astrologer_background;
int historian_background;

/*
 * Opens advisor, or for ADVISOR_ASK first asks for one in the
 * "Select An Advisor" list (Grand Vizier starred when on); then returns to the main screen.
 */
void far Run_Advisor(int advisor)
{
    int choice;
    char key[4];
    char *labels[10];
    char names[10][26];
    int i;

    strcpy(key, " (F");
    if (advisor == ADVISOR_ASK) {
        /* each line: the advisor, a tab to pixel 81 (\035 and Q) and its function key */
        strcpy(names[ADVISOR_SURVEYOR], "Surveyor");
        strcat(names[ADVISOR_SURVEYOR], "\035Q");
        strcat(names[ADVISOR_SURVEYOR], key);
        strcat(names[ADVISOR_SURVEYOR], "1)");
        strcpy(names[ADVISOR_CARTOGRAPHER], "Cartographer");
        strcat(names[ADVISOR_CARTOGRAPHER], "\035Q");
        strcat(names[ADVISOR_CARTOGRAPHER], key);
        strcat(names[ADVISOR_CARTOGRAPHER], "2)");
        strcpy(names[ADVISOR_APPRENTICE], "Apprentice");
        strcat(names[ADVISOR_APPRENTICE], "\035Q");
        strcat(names[ADVISOR_APPRENTICE], key);
        strcat(names[ADVISOR_APPRENTICE], "3)");
        strcpy(names[ADVISOR_HISTORIAN], "Historian");
        strcat(names[ADVISOR_HISTORIAN], "\035Q");
        strcat(names[ADVISOR_HISTORIAN], key);
        strcat(names[ADVISOR_HISTORIAN], "4)");
        strcpy(names[ADVISOR_ASTROLOGER], "Astrologer");
        strcat(names[ADVISOR_ASTROLOGER], "\035Q");
        strcat(names[ADVISOR_ASTROLOGER], key);
        strcat(names[ADVISOR_ASTROLOGER], "5)");
        strcpy(names[ADVISOR_CHANCELLOR], "Chancellor");
        strcat(names[ADVISOR_CHANCELLOR], "\035Q");
        strcat(names[ADVISOR_CHANCELLOR], key);
        strcat(names[ADVISOR_CHANCELLOR], "6)");
        strcpy(names[ADVISOR_TAX_COLLECTOR], "Tax Collector");
        strcat(names[ADVISOR_TAX_COLLECTOR], "\035Q");
        strcat(names[ADVISOR_TAX_COLLECTOR], key);
        strcat(names[ADVISOR_TAX_COLLECTOR], "7)");
        strcpy(names[ADVISOR_GRAND_VIZIER], "Grand Vizier");
        if (grand_vizier == 1)
            strcat(names[ADVISOR_GRAND_VIZIER], "*");
        strcat(names[ADVISOR_GRAND_VIZIER], "\035Q");
        strcat(names[ADVISOR_GRAND_VIZIER], key);
        strcat(names[ADVISOR_GRAND_VIZIER], "8)");
        strcpy(names[ADVISOR_MIRROR], "Mirror");
        strcat(names[ADVISOR_MIRROR], "\035Q");
        strcat(names[ADVISOR_MIRROR], key);
        strcat(names[ADVISOR_MIRROR], "9)");
        strcpy(names[9], "");
        for (i = 0; i < 10; i++)
            labels[i] = names[i];
        Set_Advisor_Menu_Help();
        choice = Show_List_Box(9, labels, 0, "Select An Advisor");
        Clear_Help_Regions();
    } else {
        choice = advisor;
    }
    switch (choice) {
    case ADVISOR_SURVEYOR:
        Run_Surveyor_Screen();
        break;
    case ADVISOR_CARTOGRAPHER:
        Run_Cartographer_Screen();
        break;
    case ADVISOR_APPRENTICE:
        Run_Apprentice_Screen();
        break;
    case ADVISOR_HISTORIAN:
        Run_Historian_Screen();
        break;
    case ADVISOR_ASTROLOGER:
        Run_Astrologer_Screen();
        break;
    case ADVISOR_CHANCELLOR:
        Run_Chancellor_Screen(1);
        break;
    case ADVISOR_TAX_COLLECTOR:
        Run_Tax_Collector();
        break;
    case ADVISOR_GRAND_VIZIER:
        Toggle_Grand_Vizier();
        break;
    case ADVISOR_MIRROR:
        Run_Mirror_Screen(PLAYER_HUMAN, 150, 60, 180, 90);
        break;
    }
    screen_transition = TRANSITION_DISSOLVE;
    cur_screen = SCREEN_MAIN;
}

/* The Tax Collector: lists the seven tax rates (0 to 3 gold a townsfolk, 0% to 75% unrest) with the
   player's own starred, sets the one chosen unless cancelled, and updates every city's economy. */
void far Run_Tax_Collector(void)
{
    int choice;
    char gold[10];
    char unrest[10];
    char *labels[13];
    char rows[13][30];
    register int i;
    register int rate;

    strcpy(gold, " gold,");
    strcpy(unrest, "% unrest");
    rate = wizard_records[human_player].tax_rate;
    strcpy(rows[0], "0");
    strcat(rows[0], gold);
    strcat(rows[0], "\x1d;");
    strcat(rows[0], "0");
    strcat(rows[0], unrest);
    strcpy(rows[1], ".5");
    strcat(rows[1], gold);
    strcat(rows[1], "\x1d" "6");
    strcat(rows[1], "10");
    strcat(rows[1], unrest);
    strcpy(rows[2], "1");
    strcat(rows[2], gold);
    strcat(rows[2], "\x1d" "4");
    strcat(rows[2], "20");
    strcat(rows[2], unrest);
    strcpy(rows[3], "1.5");
    strcat(rows[3], gold);
    strcat(rows[3], "\x1d" "4");
    strcat(rows[3], "30");
    strcat(rows[3], unrest);
    strcpy(rows[4], "2");
    strcat(rows[4], gold);
    strcat(rows[4], "\x1d" "4");
    strcat(rows[4], "45");
    strcat(rows[4], unrest);
    strcpy(rows[5], "2.5");
    strcat(rows[5], gold);
    strcat(rows[5], "\x1d" "4");
    strcat(rows[5], "60");
    strcat(rows[5], unrest);
    strcpy(rows[6], "3");
    strcat(rows[6], gold);
    strcat(rows[6], "\x1d" "4");
    strcat(rows[6], "75");
    strcat(rows[6], unrest);
    if (rate > 6)
        rate = 6;
    for (i = 0; i < 7; i++) {
        if (i == rate)
            strcat(rows[i], "*");
        labels[i] = rows[i];
    }
    strcpy(rows[7], "");
    labels[7] = rows[7];
    Set_Tax_Collector_Help();
    choice = Show_List_Box(7, labels, 0, " Tax Per Population ");
    Clear_Help_Regions();
    if (choice != -1)
        wizard_records[human_player].tax_rate = choice;
    Update_All_City_Economies();
}

/* The Historian's screen: loads its background (RELOAD 0) and shows the History Of Wizards Power
   graph until Esc or a click anywhere on the screen. */
void far Run_Historian_Screen(void)
{
    int leave_area, input;
    int done;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    historian_background = Load_LBX_Entry_Into_Space("RELOAD", 0, screen_space);
    Set_Draw_To_Back_Page();
    Load_Picture_Base_Palette(historian_background);
    Flag_Palette_Range(0, 0xFF);
    Build_Shade_Remap_Table();
    Set_Redraw_Routine(Draw_Historian_Screen, 1);
    Clear_Help_Regions();
    Set_Historian_Help();
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        leave_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == leave_area) {
            Play_Click_Sound();
            done = 1;
        }
        if (!done) {
            Draw_Historian_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    Reset_Window();
    Clear_Controls();
}

/* The Historian's redraw: the "History Of Wizards Power" graph of the last 24 years, the current
   month and year, a line per met wizard whose fortress stands, and the names in banner colors.
   Changed in CP 1.60 (W428FEAT): the graph is drawn for a wizard whose fortress has fallen too. */
void far Draw_Historian_Screen(void)
{
    char font_colors[6], banner_colors[NUM_BANNERS + 1];
    int month, year, i, num_turns, x, y, first_turn;
    char space[4], months[MONTHS_PER_YEAR][12];
    register int first_year, turn;

    strcpy(space, " ");
    strcpy(months[0], "January");
    strcpy(months[1], "February");
    strcpy(months[2], "March");
    strcpy(months[3], "April");
    strcpy(months[4], "May");
    strcpy(months[5], "June");
    strcpy(months[6], "July");
    strcpy(months[7], "August");
    strcpy(months[8], "September");
    strcpy(months[9], "October");
    strcpy(months[10], "November");
    strcpy(months[11], "December");
    banner_colors[0] = 0xAC;
    banner_colors[1] = 0xD8;
    banner_colors[2] = 0x7C;
    banner_colors[3] = 0xC9;
    banner_colors[4] = 0xD3;
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, historian_background);
    for (i = 1; i < 6; i++)
        font_colors[i] = i + 0xB1;
    Set_Font_Colors(4, font_colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Background_Color(0xF6);
    Set_Text_Shadow_Color(0xFE);
    Draw_String_Centered(160, 10, "History Of Wizards Power");
    year = game_turn / MONTHS_PER_YEAR;
    month = game_turn % MONTHS_PER_YEAR;
    strcpy(text_buf, months[month]);
    itoa(year + FIRST_GAME_YEAR, text_part_buf, 10);
    strcat(text_buf, space);
    strcat(text_buf, text_part_buf);
    Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xFE);
    Draw_String_Right(309, 11, text_buf);
    /* the time axis: a tick each year, labelled every fifth year */
    VGA_Draw_Line(16, 183, 303, 183, 0xB4);
    Draw_Rectangle_Effect(16, 184, 303, 184, RECTANGLE_DARKEN);
    first_year = 0;
    first_turn = 0;
    if (year > 23) {
        first_year = year - 23;
        first_turn = 11 - month;
    }
    if ((first_year + 1) % 5 == 0) {
        first_year++;
        first_turn = 23 - month;
    }
    Set_Font_Style_Shadow_Down(1, 0, 0, 0);
    Set_Text_Shadow_Color(0xFE);
    Draw_Number(10, 186, first_year + FIRST_GAME_YEAR);
    turn = 1;
    if (game_turn < HISTORIAN_TURNS)
        num_turns = game_turn;
    else
        num_turns = HISTORIAN_TURNS - 1;
    for (i = 0; i < num_turns; turn++, i++) {
        if (turn % MONTHS_PER_YEAR == 0) {
            x = (turn / MONTHS_PER_YEAR) * 12 + 16;
            y = 182;
            VGA_Draw_Line(x, y, x, y + 2, 0xB4);
            if ((first_year + turn / MONTHS_PER_YEAR) % 5 == 0)
                Draw_Number((turn / MONTHS_PER_YEAR) * 12 + 10, 186,
                    first_year + turn / MONTHS_PER_YEAR + FIRST_GAME_YEAR);
        }
    }
    /* the graph: a line for each wizard, the player's last, on top */
    for (i = 1; i < num_players; i++)
        if (wizard_fortresses[i].active == 1 && wizard_records[human_player].contacted[i] == 1)
            Draw_Historian_Graph_Line(i, num_turns, first_turn);
    Draw_Historian_Graph_Line(human_player, num_turns, first_turn);
    /* the wizards' names in the colors of their lines */
    font_colors[0] = banner_colors[wizard_records[PLAYER_HUMAN].banner];
    font_colors[1] = banner_colors[wizard_records[PLAYER_HUMAN].banner];
    font_colors[2] = banner_colors[wizard_records[PLAYER_HUMAN].banner];
    font_colors[3] = banner_colors[wizard_records[PLAYER_HUMAN].banner];
    font_colors[4] = banner_colors[wizard_records[PLAYER_HUMAN].banner];
    font_colors[5] = banner_colors[wizard_records[PLAYER_HUMAN].banner];
    Set_Font_Colors(3, font_colors);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xFE);
    Draw_String(10, 23, wizard_records[PLAYER_HUMAN].name);
    for (i = 1; i < num_players; i++) {
        if (wizard_records[human_player].contacted[i] == 1) {
            font_colors[0] = banner_colors[wizard_records[i].banner];
            font_colors[1] = banner_colors[wizard_records[i].banner];
            font_colors[2] = banner_colors[wizard_records[i].banner];
            font_colors[3] = banner_colors[wizard_records[i].banner];
            font_colors[4] = banner_colors[wizard_records[i].banner];
            font_colors[5] = banner_colors[wizard_records[i].banner];
            Set_Font_Colors(3, font_colors);
            Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0, 0);
            Set_Text_Shadow_Color(0xFE);
            Draw_String(10, i * 9 + 23, wizard_records[i].name);
        }
    }
}

/* Draws the wizard player's line on the Historian graph: one pixel to the right per turn, from
   the score at historian[first_turn] up to that at historian[num_turns - 1], in the wizard's
   banner color. */
void far Draw_Historian_Graph_Line(int player, int num_turns, int first_turn)
{
    int prev_x, x, y, last, col;
    unsigned char banner_colors[NUM_BANNERS];
    register int turn, prev_y;

    banner_colors[0] = 0xAC;
    banner_colors[1] = 0xD8;
    banner_colors[2] = 0x7C;
    banner_colors[3] = 0xC9;
    banner_colors[4] = 0xD3;
    last = num_turns;   /* a copy of num_turns */
    for (col = 0, turn = first_turn; turn < last; col++, turn++) {
        x = col + 16;
        y = 181 - wizard_records[player].historian[turn];
        if (y < 22) y = 22;
        if (turn > first_turn) {
            VGA_Draw_Line(prev_x, prev_y, x, y, banner_colors[wizard_records[player].banner]);
            prev_x = x;
            prev_y = y;
        } else {
            /* BUG: from 1424, when the Historian's graph skips its oldest turns to start on a year, each
               wizard's line starts at the height of the oldest kept score, up to 23 turns older than
               the graph's first. The first point's prev_y reads historian[0], not historian[first_turn]. */
            prev_x = 16;
            prev_y = 181 - wizard_records[player].historian[0];
            if (prev_y < 22) prev_y = 22;
        }
    }
}

/* The Astrologer's screen: loads its window (RELOAD 1) over the shown screen and shows the
   Current Status Of Wizards until Esc or a click anywhere on the screen. */
void far Run_Astrologer_Screen(void)
{
    int leave_area, input;
    int done;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    astrologer_background = Load_LBX_Entry_Into_Space("RELOAD", 1, screen_space);
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Show_Back_Page();
    Set_Draw_To_Back_Page();
    Load_Picture_Base_Palette(astrologer_background);
    Flag_Palette_Range(0, 0xFF);
    Build_Shade_Remap_Table();
    Restore_Back_Page_From_Page_2();
    Set_Redraw_Routine(Draw_Astrologer_Screen, 1);
    Clear_Help_Regions();
    Set_Astrologer_Help();
    astrologer_screen_x = 20;
    astrologer_screen_y = 11;
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        leave_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == leave_area) {
            Play_Click_Sound();
            done = 1;
        }
        if (!done) {
            Draw_Astrologer_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
    Clear_Controls();
}

/* The Astrologer's redraw: the "Current Status Of Wizards" window, with a bar in the wizard's
   banner color for each met wizard's Army Strength, Magic Power and Spell Research (capped at 200).
   Changed in CP 1.60 (W428FEAT): the ratings are labelled Power Production and Spell Power, not
   Magic Power and Spell Research. */
void far Draw_Astrologer_Screen(void)
{
    char font_colors[6];
    int section_top;
    int i;
    int values[3];
    int row;
    unsigned char banner_colors[NUM_BANNERS];
    char space[4];
    register int section, y;

    strcpy(space, " ");
    banner_colors[0] = 0xAC;
    banner_colors[1] = 0xD8;
    banner_colors[2] = 0x7C;
    banner_colors[3] = 0xC9;
    banner_colors[4] = 0xD3;
    Set_Draw_To_Back_Page();
    Draw_Picture(astrologer_screen_x, astrologer_screen_y, astrologer_background);
    for (i = 1; i < 6; i++)
        font_colors[i] = i + 0xB1;
    Set_Font_Colors(4, font_colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Background_Color(0xF6);
    Set_Text_Shadow_Color(0xFE);
    Draw_String_Centered(astrologer_screen_x + 138, astrologer_screen_y + 10, "Current Status Of Wizards");
    Set_Font_Style_Shadow_Down(2, 3, 0, 0);
    Set_Text_Background_Color(0xF6);
    Set_Text_Shadow_Color(0xFE);
    strcpy(text_buf, "Army");
    strcat(text_buf, space);
    strcat(text_buf, "Strength");
    Draw_String_Centered(astrologer_screen_x + 138, astrologer_screen_y + 23, text_buf);
    strcpy(text_buf, "Magic");
    strcat(text_buf, space);
    strcat(text_buf, "Power");
    Draw_String_Centered(astrologer_screen_x + 138, astrologer_screen_y + 72, text_buf);
    strcpy(text_buf, "Spell");
    strcat(text_buf, space);
    strcat(text_buf, "Research");
    Draw_String_Centered(astrologer_screen_x + 138, astrologer_screen_y + 121, text_buf);
    Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Background_Color(0xF6);
    Set_Text_Shadow_Color(0xFE);
    row = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[human_player].contacted[i] == 1) {
            /* one row per met wizard in each of the three sections, 49 pixels apart */
            section_top = 35;
            values[0] = wizard_records[i].astrologer_army_strength;
            values[1] = wizard_records[i].astrologer_magic_power;
            values[2] = wizard_records[i].astrologer_spell_research;
            for (section = 0; section < 3; section_top += 49, section++) {
                if (values[section] > 200)
                    values[section] = 200;
                y = astrologer_screen_y + section_top + row * 7;
                Draw_String(astrologer_screen_x + 14, y, wizard_records[i].name);
                Draw_Rectangle_Effect(astrologer_screen_x + 64, y + 2,
                    astrologer_screen_x + values[section] + 65, y + 3, RECTANGLE_DARKEN);
                VGA_Fill_Rectangle(astrologer_screen_x + 64, y + 1, astrologer_screen_x + values[section] + 64, y + 2,
                                   banner_colors[wizard_records[i].banner]);
            }
            row++;
        }
    }
}

/*
 * The Cartographer's screen: draws both planes' maps, then "N" flips the shown plane, "C" or Esc
 * leaves, and a click on the map centers the main map's view on that square of that plane and leaves.
 */
void far Run_Cartographer_Screen(void)
{
    int close_button;
    int plane_button;
    int map_x;
    int map_y;
    int map_grid;
    int esc_key;
    register int done, input;

    text_buf = Near_Allocate_First(100);
    Set_Redraw_Routine(Draw_Cartographer_Screen, 1);
    Clear_Help_Regions();
    cartographer_plane = map_plane;
    cartographer_map_x = 16;
    cartographer_map_y = 27;
    Set_Cartographer_Help();
    Draw_Cartographer_Map(PLANE_ARCANUS);
    Draw_Cartographer_Map(PLANE_MYRROR);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        plane_button = Add_Click_Area(285, 180, 314, 199, "N", -1);
        close_button = Add_Click_Area(265, 143, 299, 169, "C", -1);
        esc_key = Add_Hotkey(HOTKEY_ESC);
        /* the map: 60 by 40 squares of 4 by 4 pixels */
        map_grid = Add_Grid_Control(cartographer_map_x, cartographer_map_y, 4, 4, 60, 40, &map_x, &map_y, -1);
        input = Get_Input();
        if (input == plane_button) {
            Play_Click_Sound();
            cartographer_plane = 1 - cartographer_plane;
        }
        if (input == close_button || input == esc_key) {
            Play_Click_Sound();
            done = 1;
        }
        if (input == map_grid) {
            done = 1;
            map_plane = cartographer_plane;
            map_view_x = map_x;
            map_view_y = map_y;
            num_cur_group_units = 0;
            Center_Map_View(&map_view_x, &map_view_y, map_x, map_y, map_plane);
            Stop_Group_Blink();
            Set_Unit_Draw_Priorities();
            Clear_Group_Draw_Priority();
            Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
            Reset_Map_Draw();
        }
        if (!done) {
            Draw_Cartographer_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
    Clear_Controls();
    screen_transition = TRANSITION_FADE_IN;
}

/*
 * The Cartographer's redraw: shows the saved map of plane cartographer_plane and, when the mouse
 * is over an explored city's square, that city's name above it in its owner's banner color.
 * Returns 0 when the mouse is off the map, else nothing; as a redraw routine its value is unused.
 */
int far Draw_Cartographer_Screen(void)
{
    int x;
    int y;
    char font_colors[4];
    int square_left;
    int square_top;
    int owner_colors[NUM_PLAYERS];
    int i;

    owner_colors[BANNER_BLUE] = 0xAC;
    owner_colors[BANNER_GREEN] = banner_colors[NUM_BANNERS + 1][1];
    owner_colors[BANNER_PURPLE] = banner_colors[NUM_BANNERS + 1][2];
    owner_colors[BANNER_RED] = 0xC9;
    owner_colors[BANNER_YELLOW] = banner_colors[NUM_BANNERS + 1][4];
    owner_colors[BANNER_NEUTRAL] = neutral_banner_color;
    Set_Draw_To_Back_Page();
    switch (cartographer_plane) {
    case PLANE_ARCANUS:
        Restore_Back_Page_From_Page_2();
        break;
    case PLANE_MYRROR:
        Restore_Back_Page_From_Page_3();
        break;
    }
    /* the mouse's pixel position, then the map square under it (4 pixels a square, 60 by 40) */
    x = Get_Pointer_X();
    y = Get_Pointer_Y();
    if (x < cartographer_map_x)
        return 0;
    if (y < cartographer_map_y)
        return 0;
    if (x > cartographer_map_x + 240)
        return 0;
    if (y > cartographer_map_y + 160)
        return 0;
    x = (x - cartographer_map_x) / 4;
    y = (y - cartographer_map_y) / 4;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == cartographer_plane && city_list[i].x == x && city_list[i].y == y
            && square_explored[city_list[i].plane][city_list[i].y][city_list[i].x] != 0) {
            square_left = cartographer_map_x + x * 4;
            square_top = cartographer_map_y + y * 4;
            font_colors[0] = 0x01;
            font_colors[1] = owner_colors[wizard_records[city_list[i].owner].banner];
            Set_Font_Colors(0, font_colors);
            Set_Text_Shadow_Color(1);
            Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
            /* a city record begins with its name */
            Draw_Far_String_Centered(square_left + 2, square_top - 6, city_list[i].name);
            break;
        }
    }
}

/*
 * Draws the Cartographer's map screen of plane: the map, a legend of the
 * met wizards' banners and Neutral, the plane's name, dots for its explored nodes, lairs and towers
 * and its visible units, and squares for its explored cities; saves it to page 2 (Arcanus) or 3 (Myrror).
 */
void far Draw_Cartographer_Map(int plane)
{
    int background;
    int x;
    int y;
    int row;            /* the legend's row; below, set to 1 at a neutral city and never read */
    char font_colors[14];
    int legend_pictures[6];
    int owner_colors[NUM_PLAYERS];
    register int i;

    owner_colors[BANNER_BLUE] = 0xAC;
    owner_colors[BANNER_GREEN] = banner_colors[NUM_BANNERS + 1][1];
    owner_colors[BANNER_PURPLE] = banner_colors[NUM_BANNERS + 1][2];
    owner_colors[BANNER_RED] = 0xC9;
    owner_colors[BANNER_YELLOW] = banner_colors[NUM_BANNERS + 1][4];
    owner_colors[BANNER_NEUTRAL] = neutral_banner_color;
    Set_Draw_To_Back_Page();
    background = Load_LBX_Entry_Into_Space("RELOAD", 2, screen_space);
    Draw_Picture(0, 0, background);
    cartographer_map_picture = Allocate_First_Space_Block(screen_space, 0x9C4);
    /* RELOAD 3-8: the legend's swatch for each banner, then Neutral's */
    for (i = 0; i < NUM_PLAYERS; i++)
        legend_pictures[i] = Append_LBX_Entry_To_Space("RELOAD", i + 3, screen_space);
    Build_Cartographer_Map(plane, cartographer_map_picture);
    Draw_Bitmap(cartographer_map_x, cartographer_map_y, cartographer_map_picture + 16);
    Set_Font(1, 1, 0, 0);
    Set_Text_Background_Color(0xEE);
    Set_Text_Shadow_Color(0xFE);
    Set_Font_Space_Width(1);
    row = 0;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[human_player].contacted[i] == 1) {
            Draw_Picture(260, row * 9 + 80, legend_pictures[wizard_records[i].banner]);
            Draw_String(269, row * 9 + 82, wizard_records[i].name);
            row++;
        }
    }
    Draw_Picture(260, row * 9 + 80, legend_pictures[5]);
    Draw_String(269, row * 9 + 82, "Neutral");
    for (i = 1; i < 13; i++)
        font_colors[i] = 1;
    Set_Font_Colors(0, font_colors);
    Set_Text_Background_Color(0x19);
    Set_Font_Style_Outline(5, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Background_Color(0x19);
    Set_Text_Shadow_Color(0xEF);
    if (plane == PLANE_ARCANUS)
        strcpy(text_buf, "Arcanus");
    else
        strcpy(text_buf, "Myrror");
    strcat(text_buf, " Plane");
    Draw_String_Centered(160, 12, text_buf);
    /* one dot inside each map square, 4 pixels a square */
    for (i = 0; i < NUM_NODES; i++) {
        if (magic_nodes[i].plane == plane
            && square_explored[magic_nodes[i].plane][magic_nodes[i].y][magic_nodes[i].x] != 0) {
            x = cartographer_map_x + magic_nodes[i].x * 4 + 2;
            y = cartographer_map_y + magic_nodes[i].y * 4 + 1;
            VGA_Draw_Pixel(x, y, 7);
        }
    }
    for (i = 0; i < NUM_LAIR_SITES; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1
            && square_explored[lair_sites[i].plane][lair_sites[i].y][lair_sites[i].x] != 0) {
            x = cartographer_map_x + lair_sites[i].x * 4 + 2;
            y = cartographer_map_y + lair_sites[i].y * 4 + 1;
            VGA_Draw_Pixel(x, y, 7);
        }
    }
    for (i = 0; i < NUM_TOWERS; i++) {
        if (square_explored[plane][tower_sites[i].y][tower_sites[i].x] != 0) {
            x = cartographer_map_x + tower_sites[i].x * 4 + 2;
            y = cartographer_map_y + tower_sites[i].y * 4 + 1;
            VGA_Draw_Pixel(x, y, 0x8C);
        }
    }
    for (i = 0; i < unit_count; i++) {
        if ((unit_list[i].plane == plane || unit_list[i].in_tower == 1)
            && Square_Is_Visible(unit_list[i].x, unit_list[i].y, unit_list[i].plane) == 1) {
            x = cartographer_map_x + unit_list[i].x * 4 + 2;
            y = cartographer_map_y + unit_list[i].y * 4 + 1;
            /* the player's own units, and other wizards' units that are not invisible; no
               neutral ones */
            if (unit_list[i].owner != PLAYER_NONE) {
                if (unit_list[i].owner == human_player)
                    VGA_Draw_Pixel(x, y, owner_colors[wizard_records[unit_list[i].owner].banner]);
                else {
                    if (unit_list[i].owner == PLAYER_NEUTRAL)
                        continue;
                    if (Unit_Has_Invisibility(i) != 1)
                        VGA_Draw_Pixel(x, y, owner_colors[wizard_records[unit_list[i].owner].banner]);
                }
            }
        }
    }
    row = 0;
    for (i = 0; i < city_count; i++) {
        if ((city_list[i].plane == plane || city_list[i].plane == PLANE_BOTH)
            && square_explored[city_list[i].plane][city_list[i].y][city_list[i].x] != 0) {
            x = cartographer_map_x + city_list[i].x * 4;
            y = cartographer_map_y + city_list[i].y * 4;
            VGA_Fill_Rectangle(x + 1, y + 1, x + 3, y + 3, 1);
            if (city_list[i].owner != PLAYER_NEUTRAL)
                VGA_Fill_Rectangle(x, y, x + 2, y + 2, owner_colors[wizard_records[city_list[i].owner].banner]);
            else {
                VGA_Fill_Rectangle(x, y, x + 2, y + 2, 0x10);
                row = 1;
            }
        }
    }
    switch (plane) {
    case PLANE_ARCANUS:
        Save_Back_Page_To_Page_2();
        break;
    case PLANE_MYRROR:
        Save_Back_Page_To_Page_3();
        break;
    }
}

/* The Grand Vizier: turns the computer's choice of the player's cities' buildings off, or on once
   the player confirms. */
void far Toggle_Grand_Vizier(void)
{
    if (grand_vizier == 0) {
        if (Show_Confirm_Box("Do you wish to allow the Grand Vizier to select what buildings your cities create?") == 1)
            grand_vizier = 1;
    } else {
        grand_vizier = 0;
    }
}
