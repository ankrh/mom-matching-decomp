/*
 * The Hall of Fame screen: the ten best final scores, with each wizard's name and race.
 */
#include "GLOBALS.H"
/* by race, as wizard_records' capital_race numbers them */
char *hall_of_fame_race_names[NUM_RACES] = {"Barbarians", "Beastmen", "Dark Elves", "Draconians", "Dwarves",
    "Gnolls", "Halflings", "High Elves", "High Men", "Klackons", "Lizardmen", "Nomads", "Orcs", "Trolls"};

/*
 * Shows the Hall of Fame screen (from the main menu, or after the final score) until a click or
 * Esc, with the mouse pointer hidden, then restores the game palette and clears the screen.
 */
void far Run_Hall_Of_Fame_Screen(void)
{
    unsigned picture;
    int input;
    int exit_control;
    int done;

    Disable_Redraw_Routine();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Set_Draw_To_Back_Page();
    picture = Load_LBX_Entry_Into_Space("HALOFAM", 0, screen_space);
    Draw_Picture(0, 0, picture);
    Apply_Palette();
    Save_Back_Page_To_Page_2();
    Save_Back_Page_To_Page_3();
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    Clear_Help_Regions();
    Set_Redraw_Routine(Draw_Hall_Of_Fame, 2);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        exit_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == exit_control)
            done = -1;
        if (!done) {
            Draw_Hall_Of_Fame();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
    }
    Clear_Controls();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Fade_Out_4_Steps();
    Load_Palette(0, -1);
    Reset_Color_Cycle();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Remap_Tables();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Apply_Palette();
    Set_Mouse_Regions(1, standard_mouse_regions);
}

/*
 * Draws the Hall of Fame screen: its title, then for each entry with a score its rank, the
 * wizard's name and race, the score, and the score as a percentage of 8000.
 */
void far Draw_Hall_Of_Fame(void)
{
    int x;
    char space[2];
    int percent;
    char colors[COLOR_SET_BYTES];
    int i;
    int y;

    strcpy(space, " ");
    colors[0] = 0xF6;
    colors[1] = 0x31;
    colors[2] = 0xB0;
    colors[3] = 0xA2;
    colors[4] = 0xB2;
    colors[5] = 0xB3;
    colors[6] = 0x33;
    colors[7] = 0xB4;
    colors[8] = 0xB8;
    colors[9] = 0xB9;
    colors[10] = 0xD5;
    colors[11] = 0xBA;
    colors[12] = 0xF6;
    colors[13] = 0xF6;
    colors[14] = 0xF6;
    colors[15] = 0xF6;
    Set_Draw_To_Back_Page();
    Reset_Window();
    Restore_Back_Page_From_Page_2();
    Set_Font_Colors(2, colors);
    Set_Font_Style_Shadow_Down(5, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xFA);
    strcpy(text_buf, "Hall");
    strcat(text_buf, space);
    strcat(text_buf, "Of");
    strcat(text_buf, space);
    strcat(text_buf, "Fame");
    Draw_String_Centered(160, 7, text_buf);
    for (i = 0; i < COLOR_SET_BYTES; i++)
        colors[i] = 0xB3;
    colors[0] = 0xF6;
    Set_Font_Colors(2, colors);
    Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0xFA);
    x = 72;
    y = 42;
    for (i = 0; i < NUM_HALL_OF_FAME; i++) {
        if (settings.hall_of_fame_scores[i] > 0) {
            if (i == 0) {
                Draw_String_Right(x, y, "Master");
            } else {
                itoa(i + 1, text_part_buf, 10);
                strcpy(text_buf, text_part_buf);
                strcat(text_buf, ")");
                Draw_String_Right(x, y, text_buf);
            }
            strcpy(text_buf, settings.hall_of_fame_names[i]);
            strcat(text_buf, " of the ");
            strcat(text_buf, hall_of_fame_race_names[settings.hall_of_fame_races[i]]);
            Draw_String(x + 9, y, text_buf);
            Draw_Number_Right(x + 170, y, settings.hall_of_fame_scores[i]);
            percent = (long)settings.hall_of_fame_scores[i] * 100 / 8000;
            itoa(percent, text_part_buf, 10);
            strcpy(text_buf, "(");
            strcat(text_buf, text_part_buf);
            strcat(text_buf, "%)");
            Draw_String_Right(x + 198, y, text_buf);
            y += 13;
        }
    }
}
