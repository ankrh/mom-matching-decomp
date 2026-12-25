/*
 * The Chancellor's report and the End of Turn Summary, on a scroll.
 */
#include "GLOBALS.H"
#define EVENT_REPORT_HEIGHT 127  /* of the text the scroll shows at once */

int scroll_down_arrow_pic;
int scroll_up_arrow_pic;
int report_scroll_pic;
int report_scroll_down_steps; /* counts scroll steps, for nothing */
int report_min_bottom; /* y the combat report's text reaches at least */
int report_view_height; /* of the part of the text shown */
int report_text_top; /* screen y, unscrolled */
int report_text_height; /* of all the text */
int report_scroll_y; /* added to the text's y: 0 at its top, else negative */

/*
 * The event report's redraw routine: copies the shown page to the back page and draws the scroll's
 * up arrow if the report can scroll up and its down arrow if it can scroll down.
 */
void far Draw_Event_Report_Arrows(void)
{
    Copy_Shown_Page_To_Back_Page();
    if (report_scroll_y < 0) Draw_Picture(156, 13, scroll_up_arrow_pic);
    /* the sum, as EVENT_REPORT_HEIGHT - report_text_height compiles differently */
    if (report_scroll_y > -report_text_height + EVENT_REPORT_HEIGHT) Draw_Picture(156, 172, scroll_down_arrow_pic);
}

/* Loads the event report's scroll and its up and down arrows from SCROLL.LBX into the screen space. */
void far Load_Event_Report_Pictures(void)
{
    Reset_Screen_Space();
    report_scroll_pic = Append_LBX_Entry_To_Space("Scroll", 5, screen_space);
    scroll_up_arrow_pic = Append_LBX_Entry_To_Space("Scroll", 0, screen_space);
    scroll_down_arrow_pic = Append_LBX_Entry_To_Space("Scroll", 1, screen_space);
}

/*
 * The Chancellor (from_advisor 1) or the End of Turn Summary (0): warns of deserted and grown
 * outposts, then unrolls the month's event report on a scroll (with the random events and "NO
 * EVENTS THIS MONTH" only for the Chancellor); the summary returns 1 at once if it has nothing to report.
 */
int far Run_Chancellor_Screen(int from_advisor)
{
    int j, num_lines, input, done, close_area, scroll_up_area, scroll_down_area, num_random_events;
    char city_name[20];
    int i, num_sections;

    num_sections = 0;
    num_lines = 0;
    num_random_events = 0;
    report_scroll_y = 0;
    report_scroll_down_steps = 0;
    Load_Event_Report_Pictures();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Redraw_And_Show_Main_Screen();
    Copy_Shown_Page_To_Back_Page();
    for (i = 0; i < num_deserted_outposts; i++) {
        strcpy(message_buffer, "The outpost of ");
        strcat(message_buffer, deserted_outpost_names[i]);
        strcat(message_buffer, " has been deserted.");
        Show_Warning(message_buffer);
    }
    for (i = 0; i < num_grown_outposts; i++) {
        strcpy(message_buffer, "The outpost of ");
        Far_String_Copy(city_name, 0, city_list[grown_outposts[i]].name);
        strcat(message_buffer, city_name);
        strcat(message_buffer, " has grown into a hamlet.");
        Show_Warning(message_buffer);
    }
    /* a city that grew is reported only under CITY GROWTH */
    for (i = 0; i < num_grown_cities; i++) {
        for (j = 0; j < num_city_deaths; j++) {
            if (grown_cities[i] == city_deaths[j]) {
                Near_Delete_Record(j, city_deaths, 1, num_city_deaths);
                num_city_deaths = num_city_deaths - 1;
                j--;
            }
        }
    }
    num_lines = num_disbanded_units + num_grown_cities + destroyed_buildings_count +
        num_unit_spells_dissipated + num_city_spells_dissipated + num_killed_units +
        global_spells_dissipated + num_city_deaths;
    if (from_advisor == 1) {
        if (random_events->plague_status == EVENT_STATUS_LASTING && random_events->plague_player == PLAYER_HUMAN)
            num_random_events++;
        if (random_events->population_boom_status == EVENT_STATUS_LASTING &&
            random_events->population_boom_player == PLAYER_HUMAN)
            num_random_events++;
        if (random_events->good_moon_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->bad_moon_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->red_conjunction_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->green_conjunction_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->blue_conjunction_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->mana_short_status == EVENT_STATUS_LASTING) num_random_events++;
        num_lines += num_random_events;
    }
    if (num_lines == 0) {
        if (from_advisor == 1) num_sections++;  /* for "NO EVENTS THIS MONTH" */
        else return 1;
    }
    if (num_random_events > 0) num_sections++;
    if (num_disbanded_units > 0) num_sections++;
    if (num_killed_units > 0) num_sections++;
    if (num_grown_cities > 0) num_sections++;
    if (num_city_deaths > 0) num_sections++;
    if (destroyed_buildings_count > 0) num_sections++;
    if (num_unit_spells_dissipated > 0) num_sections++;
    if (num_city_spells_dissipated > 0) num_sections++;
    if (global_spells_dissipated > 0) num_sections++;
    report_view_height = num_lines * 7 + num_sections * 12;
    report_text_height = report_view_height;
    if (report_view_height > EVENT_REPORT_HEIGHT) report_view_height = EVENT_REPORT_HEIGHT;
    report_text_top = 99 - report_view_height / 2 + 2;
    Clear_Controls();
    Open_EMM_Animation("scroll", 2);
    for (i = 0; i <= (report_view_height + 7) / 8; i++) {
        Set_Draw_To_Back_Page(); Reset_Map_Draw(); Redraw_Main_Screen();
        Set_Window(0, 88 - i * 4, SCREEN_WIDTH - 1, i * 4 + 108);
        Draw_Clipped_Picture(62, 29, report_scroll_pic);
        Draw_Turn_Event_Report(from_advisor);
        Reset_Window(); Draw_EMM_Animation();
        if (i == 0) { Apply_Palette(); Dissolve_To_Back_Page(); }
        else Show_Back_Page();
    }
    Copy_Shown_Page_To_Back_Page();
    Set_Redraw_Routine(Draw_Event_Report_Arrows, 1);
    done = 0;
    if (report_text_height > EVENT_REPORT_HEIGHT) {
        scroll_up_area = Add_Click_Area(28, 9, 288, 25, "U", -1);
        scroll_down_area = Add_Click_Area(28, 170, 288, 190, "D", -1);
    } else { scroll_up_area = NO_CONTROL; scroll_down_area = NO_CONTROL; }  /* no scrolling: matches no input */
    close_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    while (!done) {
        input = Get_Input();
        if (input == close_area) done = 1;
        if (input == scroll_up_area && report_scroll_y < 0) {
            Play_Click_Sound_2(); Open_EMM_Animation("Scroll", 3);
            for (i = 0; i < 5 && report_scroll_y < 0; i++) {
                Mark_Time();
                report_scroll_y = report_scroll_y + 5;
                if (report_scroll_y > 0) report_scroll_y = 0;
                Set_Draw_To_Back_Page(); Reset_Map_Draw(); Redraw_Main_Screen();
                Set_Window(0, 29, SCREEN_WIDTH - 1, report_scroll_y + 156);
                Draw_Clipped_Picture(62, report_scroll_y + 29, report_scroll_pic);
                Set_Window(0, report_scroll_y + 156, SCREEN_WIDTH - 1, 177);
                Draw_Clipped_Picture(62, report_scroll_y + 156, report_scroll_pic);
                Set_Window(0, 22, SCREEN_WIDTH - 1, 176);
                Draw_Turn_Event_Report(from_advisor); Reset_Window(); Draw_EMM_Animation();
                if (report_scroll_y < 0) Draw_Picture(156, 13, scroll_up_arrow_pic);
                if (report_scroll_y > -report_text_height + EVENT_REPORT_HEIGHT)
                    Draw_Picture(156, 172, scroll_down_arrow_pic);
                Show_Back_Page(); Wait_Ticks_After_Mark(2);
            }
            Copy_Shown_Page_To_Back_Page();
        }
        if (input == scroll_down_area && report_scroll_y > -report_text_height + EVENT_REPORT_HEIGHT) {
            Play_Click_Sound_2(); Open_EMM_Animation("Scroll", 4);
            for (i = 0; i < 5 && report_scroll_y > -report_text_height + EVENT_REPORT_HEIGHT; i++) {
                Mark_Time();
                report_scroll_y = report_scroll_y - 6;
                if (report_scroll_y < -report_text_height + EVENT_REPORT_HEIGHT)
                    report_scroll_y = -report_text_height + EVENT_REPORT_HEIGHT;
                else  /* counts the steps scrolled down, mod 7; nothing reads it */
                    report_scroll_down_steps = (report_scroll_down_steps + 1) % 7;
                Set_Draw_To_Back_Page(); Reset_Map_Draw(); Redraw_Main_Screen();
                Set_Window(0, 29, SCREEN_WIDTH - 1, report_scroll_y + 156);
                Draw_Clipped_Picture(62, report_scroll_y + 29, report_scroll_pic);
                Set_Window(0, report_scroll_y + 156, SCREEN_WIDTH - 1, 177);
                Draw_Clipped_Picture(62, report_scroll_y + 156, report_scroll_pic);
                Set_Window(0, 22, SCREEN_WIDTH - 1, 176);
                Draw_Turn_Event_Report(from_advisor); Reset_Window(); Draw_EMM_Animation();
                if (report_scroll_y < 0) Draw_Picture(156, 13, scroll_up_arrow_pic);
                if (report_scroll_y > -report_text_height + EVENT_REPORT_HEIGHT)
                    Draw_Picture(156, 172, scroll_down_arrow_pic);
                Show_Back_Page(); Wait_Ticks_After_Mark(2);
            }
            Copy_Shown_Page_To_Back_Page();
        }
        if (!done) { Set_Draw_To_Back_Page(); Draw_Event_Report_Arrows(); Show_Back_Page(); }
    }
    Disable_Redraw_Routine();
    Undo_Space_To_Mark(screen_space); Redraw_And_Show_Main_Screen(); Copy_Shown_Page_To_Back_Page();
    /* returns no value here; both callers ignore it */
}

/*
 * Draws the text of the turn's event report on the scroll, scrolled by report_scroll_y: the
 * random events (only for the Chancellor, from_advisor; plague and population boom only in the
 * human player's cities), then the units disbanded and killed, city growth and deaths, destroyed
 * buildings and dissipated spells; for the Chancellor "NO EVENTS THIS MONTH" if there are none.
 * Changed in CP 1.60 (W397FEAT): the report of a unit lost at sea reads " drowned in the sea."
 * instead of " drowned because unit carrying it was destroyed.".
 */
void far Draw_Turn_Event_Report(int from_advisor)
{
    int end_x;
    char heading_colors[5];
    char text_colors[5];
    int prefix_end_x;
    int num_random_events;
    char name[20];
    int y;  /* from report_text_top, before scrolling */
    int i;

    num_random_events = 0;
    if (from_advisor != 0) {
        if (random_events->plague_status == EVENT_STATUS_LASTING && random_events->plague_player == PLAYER_HUMAN)
            num_random_events++;
        if (random_events->population_boom_status == EVENT_STATUS_LASTING &&
            random_events->population_boom_player == PLAYER_HUMAN)
            num_random_events++;
        if (random_events->good_moon_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->bad_moon_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->red_conjunction_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->green_conjunction_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->blue_conjunction_status == EVENT_STATUS_LASTING) num_random_events++;
        if (random_events->mana_short_status == EVENT_STATUS_LASTING) num_random_events++;
    }
    for (i = 0; i < 5; i++) heading_colors[i] = 0x2F;
    for (i = 0; i < 5; i++) text_colors[i] = 0x37;
    text_colors[0] = 0xF7;
    heading_colors[0] = 0xF0;
    y = 0;
    if (num_random_events > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(165, report_text_top + report_scroll_y + y, "RANDOM EVENTS");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        if (random_events->plague_status == EVENT_STATUS_LASTING && random_events->plague_player == PLAYER_HUMAN) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Plague in ");
            Draw_Far_String_Clipped(prefix_end_x, report_text_top + report_scroll_y + y,
                city_list[random_events->plague_city].name);
            y += 7;
        }
        if (random_events->population_boom_status == EVENT_STATUS_LASTING &&
            random_events->population_boom_player == PLAYER_HUMAN) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Population Boom in ");
            Draw_Far_String_Clipped(prefix_end_x, report_text_top + report_scroll_y + y,
                city_list[random_events->population_boom_city].name);
            y += 7;
        }
        if (random_events->good_moon_status == EVENT_STATUS_LASTING) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Good Moon");
            y += 7;
        }
        if (random_events->bad_moon_status == EVENT_STATUS_LASTING) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Bad Moon");
            y += 7;
        }
        if (random_events->red_conjunction_status == EVENT_STATUS_LASTING) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Red Conjunction");
            y += 7;
        }
        if (random_events->green_conjunction_status == EVENT_STATUS_LASTING) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Green Conjunction");
            y += 7;
        }
        if (random_events->blue_conjunction_status == EVENT_STATUS_LASTING) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Blue Conjunction");
            y += 7;
        }
        if (random_events->mana_short_status == EVENT_STATUS_LASTING) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y, "Mana Short");
            y += 7;
        }
        y += 2;
    }
    if (num_disbanded_units > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(165, report_text_top + report_scroll_y + y, "UNITS DISBANDED");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        for (i = 0; i < num_disbanded_units; i++) {
            prefix_end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y,
                unit_types[disbanded_units[i].unit_type].name);
            switch (disbanded_units[i].reason) {
            case DISBANDED_NO_FOOD:
                Draw_Clipped_String(prefix_end_x, report_text_top + report_scroll_y + y, " - deserted: lack of food.");
                break;
            case DISBANDED_NO_GOLD:
                Draw_Clipped_String(prefix_end_x, report_text_top + report_scroll_y + y, " - deserted: lack of gold.");
                break;
            case DISBANDED_NO_MANA:
                Draw_Clipped_String(prefix_end_x, report_text_top + report_scroll_y + y, " - dispelled: lack of mana.");
                break;
            case DISBANDED_FOR_ROOM:
                Draw_Clipped_String(prefix_end_x, report_text_top + report_scroll_y + y,
                    " deserted to make room for new units");
                break;
            case DISBANDED_DROWNED:
                Draw_Clipped_String(prefix_end_x, report_text_top + report_scroll_y + y,
                    " drowned because unit carrying it was destroyed.");
                break;
            }
            y += 7;
        }
        y += 2;
    }
    if (num_killed_units > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(165, report_text_top + report_scroll_y + y, "UNITS KILLED");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        for (i = 0; i < num_killed_units; i++) {
            if (killed_units[i].unit_type <= UNIT_HERO_CHOSEN)  /* a hero's unit type */
                Far_String_Copy(message_buffer, 0, player_heroes[killed_units[i].unit_type].name);
            else
                strcpy(message_buffer, unit_types[killed_units[i].unit_type].name);
            strcat(message_buffer, " killed by ");
            Far_String_Copy(name, 0, spell_data[killed_units[i].spell].name);
            strcat(message_buffer, name);
            if (killed_units[i].city >= 0) {
                strcat(message_buffer, " in ");
                Far_String_Copy(name, 0, city_list[killed_units[i].city].name);
                strcat(message_buffer, name);
            }
            Draw_Clipped_String(70, report_text_top + report_scroll_y + y, message_buffer);
            y += 7;
        }
        y += 2;
    }
    if (num_grown_cities > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(158, report_text_top + report_scroll_y + y, "CITY GROWTH");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(1);
        for (i = 0; i < num_grown_cities; i++) {
            end_x = Draw_Far_String_Clipped(70, report_text_top + report_scroll_y + y, city_list[grown_cities[i]].name);
            end_x = Draw_Clipped_String(end_x + 1, report_text_top + report_scroll_y + y,
                " has grown to a population of ");
            Draw_Clipped_Number(end_x + 1, report_text_top + report_scroll_y + y,
                city_list[grown_cities[i]].population);
            y += 7;
        }
        y += 2;
    }
    if (num_city_deaths > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(158, report_text_top + report_scroll_y + y, "CITY DEATHS");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        for (i = 0; i < num_city_deaths; i++) {
            end_x = Draw_Far_String_Clipped(70, report_text_top + report_scroll_y + y, city_list[city_deaths[i]].name);
            end_x = Draw_Clipped_String(end_x + 1, report_text_top + report_scroll_y + y, " now has a population of ");
            Draw_Clipped_Number(end_x + 1, report_text_top + report_scroll_y + y, city_list[city_deaths[i]].population);
            y += 7;
        }
        y += 2;
    }
    if (destroyed_buildings_count > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(158, report_text_top + report_scroll_y + y, "Destroyed Buildings");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        for (i = 0; i < destroyed_buildings_count; i++) {
            end_x = Draw_Far_String_Clipped(70, report_text_top + report_scroll_y + y,
                city_list[destroyed_buildings[i].city].name);
            end_x = Draw_Clipped_String(end_x + 1, report_text_top + report_scroll_y + y, " has lost its ");
            end_x = Draw_Far_String_Clipped(end_x + 1, report_text_top + report_scroll_y + y,
                building_data[destroyed_buildings[i].building].name);
            y += 7;
        }
        y += 2;
    }
    if (num_unit_spells_dissipated > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(158, report_text_top + report_scroll_y + y, "UNIT SPELLS DISSIPATED");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        for (i = 0; i < num_unit_spells_dissipated; i++) {
            /* BUG: under UNIT SPELLS DISSIPATED each unit is listed not by its own name but by that
               of whatever unit type has its unit number, or by stray text for a number past the 198
               unit types. Dissipate_Unit_Spells stores unit_list indices, cut to a byte, in
               unit_spells_dissipated, and they are read here as indices into unit_types.
               Fixed in CP 1.60 (W362FIX). */
            end_x = Draw_Clipped_String(70, report_text_top + report_scroll_y + y,
                unit_types[unit_spells_dissipated[i]].name);
            y += 7;
        }
        y += 2;
    }
    if (num_city_spells_dissipated > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(158, report_text_top + report_scroll_y + y, "CITY SPELLS DISSIPATED");
        y += 11;
        Set_Font_Colors(1, text_colors);
        Set_Font_Space_Width(2);
        for (i = 0; i < num_city_spells_dissipated; i++) {
            end_x = Draw_Far_String_Clipped(70, report_text_top + report_scroll_y + y,
                city_list[city_spells_dissipated[i]].name);
            y += 7;
        }
        y += 2;
    }
    if (global_spells_dissipated > 0) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(158, report_text_top + report_scroll_y + y, "GLOBAL SPELLS DISSIPATED");
        y += 13;
    }
    if (y == 0 && from_advisor == 1) {
        Set_Font_Colors(4, heading_colors);
        Draw_Clipped_String_Centered(158, report_text_top + report_scroll_y + y, "NO EVENTS THIS MONTH");
        y += 11;
    }
    Reset_Window();
}
