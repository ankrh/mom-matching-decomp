/*
 * The end of the game: the Final Score screen, and the entry of the score into the Hall of Fame.
 */
#include "GLOBALS.H"
int final_score;
int score_spell_of_mastery_picture;
int score_fame_picture;
int banished_wizard_portraits[4];  /* HALOFAM portraits of the wizards the player banished */
int score_year_picture;
int score_spell_picture;
int score_townsfolk_picture;     /* HALOFAM picture of the player's capital race */

/* Shows the Final Score screen until a click or Esc; a score that beats a Hall of Fame entry takes its place,
 *   and the settings and Hall of Fame are saved to MAGIC.SET; then shows the Hall of Fame. */
void far Run_Final_Score_Screen(void)
{
    int done, input, exit_control, banished_count, settings_file;
    int i, j;

    final_score = 0;
    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Disable_Redraw_Routine();
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Set_Draw_To_Back_Page();
    i = Load_LBX_Entry_Into_Space("HALOFAM", 0, screen_space);  /* the background picture */
    Draw_Picture(0, 0, i);
    Apply_Palette();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xFF);
    Build_Remap_Tables();
    Save_Back_Page_To_Page_2();
    Save_Back_Page_To_Page_3();
    Set_Mouse_Regions(1, standard_mouse_regions);
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    score_year_picture = Load_LBX_Entry_Into_Space("HALOFAM", 29, screen_space);
    score_spell_picture = Append_LBX_Entry_To_Space("HALOFAM", 30, screen_space);
    score_fame_picture = Append_LBX_Entry_To_Space("HALOFAM", 31, screen_space);
    score_spell_of_mastery_picture = Append_LBX_Entry_To_Space("HALOFAM", 32, screen_space);
    score_townsfolk_picture = Append_LBX_Entry_To_Space("HALOFAM",
        wizard_records[human_player].capital_race + 15, screen_space);
    Set_Redraw_Routine(Draw_Final_Score_Screen, 2);
    /* casting the Spell of Mastery banishes every rival whose fortress still stands */
    if (spell_of_mastery_winner == human_player)
        for (i = 1; i < num_players; i++)
            if (wizard_fortresses[i].active == 1) Near_Set_Bit(i, wizard_records[human_player].banished_wizards);
    banished_count = 0;
    for (i = 0; i < num_players; i++)
        if (Near_Test_Bit(i, wizard_records[human_player].banished_wizards) == 1) {
            banished_wizard_portraits[banished_count] = Append_LBX_Entry_To_Space("HALOFAM",
                wizard_records[i].portrait + 1, screen_space);
            banished_count++;
        }
    Clear_Help_Regions();
    Set_Final_Score_Help();
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        exit_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == exit_control) done = -1;
        if (done == 0) {
            Draw_Final_Score_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
    }
    Fade_Music_And_Stop_Sound();
    Clear_Controls();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    /* the first of the ten Hall of Fame entries the score beats takes it, the rest move down one */
    for (i = 0; i < NUM_HALL_OF_FAME; i++) {
        if (settings.hall_of_fame_scores[i] < final_score) {
            for (j = 8; j >= i; j--) {
                strcpy(settings.hall_of_fame_names[j + 1], settings.hall_of_fame_names[j]);
                settings.hall_of_fame_scores[j + 1] = settings.hall_of_fame_scores[j];
                settings.hall_of_fame_races[j + 1] = settings.hall_of_fame_races[j];
            }
            settings.hall_of_fame_scores[i] = final_score;
            settings.hall_of_fame_races[i] = wizard_records[human_player].capital_race;
            strcpy(settings.hall_of_fame_names[i], wizard_records[human_player].name);
            settings_file = fopen("MAGIC.SET", "wb");
            fwrite(&settings, sizeof(settings), 1, settings_file);  /* the settings, the Hall of Fame among them */
            fclose(settings_file);
            break;
        }
    }
    Run_Hall_Of_Fame_Screen();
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

/* Redraws the final score screen: the player's known spells, townsfolk, banished wizards, fame, year and
 *   Spell of Mastery, each with its points, and the Final Score, scaled by difficulty, into final_score. */
void far Draw_Final_Score_Screen(void)
{
    int i, realm, x, y, banished_count, left;
    char unused_colors[4], colon_plus[6], space[2];
    int points, total;

    strcpy(colon_plus, ": +");
    strcpy(space, " ");
    for (i = 0; i < 4; i++) unused_colors[i] = i + 0x75;
    unused_colors[0] = 0xF0;
    left = 47;
    Set_Draw_To_Back_Page();
    Reset_Window();
    Restore_Back_Page_From_Page_2();
    Set_Font_Style_Shadow_Down(3, 4, 0, 0);
    Set_Text_Shadow_Color(0xFA);
    Set_Text_Background_Color(0xF6);
    Draw_String_Centered(160, 3, wizard_records[human_player].name);
    total = 0;

    /* Spells: one point for each spell the player knows */
    points = 0;
    for (realm = 0; realm < NUM_REALMS; realm++)
        for (i = 0; i < SPELLS_PER_REALM; i++)
            if (wizard_records[human_player].spell_status[realm][i] == SPELL_STATUS_KNOWN) points++;
    total += points;
    Set_Font_Style_Shadow_Down(2, 4, 0, 0);
    Set_Text_Shadow_Color(0xFA);
    Set_Text_Background_Color(0xF6);
    itoa(points, text_part_buf, 10);
    strcpy(text_buf, text_part_buf);
    strcat(text_buf, space);
    strcat(text_buf, "Spells");
    strcat(text_buf, colon_plus);
    strcat(text_buf, text_part_buf);
    Draw_String(left, 15, text_buf);
    x = left;
    y = 25;
    for (i = 0; i < points && i < 50; i++) {  /* two rows of 25 */
        Draw_Picture(x, y, score_spell_picture);
        x += 8;
        if (i == 24) {
            x = left + 4;
            y += 3;
        }
    }

    /* Townsfolk: half a point for each of the player's townsfolk */
    points = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == human_player) points = points + city_list[i].population;
    itoa(points, text_part_buf, 10);
    strcpy(text_buf, text_part_buf);
    strcat(text_buf, space);
    strcat(text_buf, "Townsfolk");
    strcat(text_buf, colon_plus);
    points /= 2;
    itoa(points, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_String(left, 37, text_buf);
    total += points;
    x = left;
    y = 46;
    for (i = 0; i < points && i < 100; i++) {  /* four rows of 25, the second and fourth indented */
        Draw_Picture(x, y, score_townsfolk_picture);
        x += 9;
        if (i > 0 && (i + 1) % 25 == 0) {
            x = ((i + 1) / 25 == 1 || (i + 1) / 25 == 3) ? left + 4 : left;
            y += 5;
        }
    }

    /* Banished Wizards: 50 points each */
    points = 0;  /* a dead store, but in the code */
    banished_count = 0;
    for (i = 0; i < num_players; i++)
        if (Near_Test_Bit(i, wizard_records[human_player].banished_wizards) == 1) banished_count++;
    points = banished_count;
    if (points == 0) strcpy(text_buf, "No");
    else {
        itoa(points, text_part_buf, 10);
        strcpy(text_buf, text_part_buf);
    }
    strcat(text_buf, space);
    strcat(text_buf, "Banished");
    strcat(text_buf, space);
    strcat(text_buf, "Wizards");
    strcat(text_buf, colon_plus);
    points = points * 50;
    itoa(points, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_String(left, 78, text_buf);
    total += points;
    x = left;
    y = 87;
    for (i = 0; i < banished_count; i++) {
        Draw_Picture(x, y, banished_wizard_portraits[i]);
        x += 35;
    }

    /* Fame: two points each */
    points = Wizard_Fame(human_player);
    itoa(points, text_part_buf, 10);
    strcpy(text_buf, text_part_buf);
    strcat(text_buf, space);
    strcat(text_buf, "Fame");
    strcat(text_buf, colon_plus);
    points = points * 2;
    itoa(points, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_Picture(left, 123, score_fame_picture);
    Draw_String(left + 18, 128, text_buf);
    total += points;

    /* Year: 2000 less two points a turn, if the player's fortress stands and no rival cast the
     *   Spell of Mastery */
    points = game_turn / MONTHS_PER_YEAR + FIRST_GAME_YEAR;
    strcpy(text_buf, "Year");
    strcat(text_buf, space);
    itoa(points, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, ":");
    strcat(text_buf, space);
    points = 0;
    if (wizard_fortresses[human_player].active == 1 &&
        (spell_of_mastery_winner == -1 || spell_of_mastery_winner == human_player))
        points = 2000 - game_turn * 2;
    if (points >= 0) strcat(text_buf, "+");
    else { }  /* the empty else is in the code: a jump over nothing */
    itoa(points, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_Picture(left, 142, score_year_picture);
    Draw_String(left + 18, 147, text_buf);
    total = total + points;

    /* Spell Of Mastery: 250 points if the player cast it */
    strcpy(text_buf, "Spell");
    strcat(text_buf, space);
    strcat(text_buf, "Of");
    strcat(text_buf, space);
    strcat(text_buf, "Mastery");
    strcat(text_buf, colon_plus);
    points = 0;
    if (spell_of_mastery_winner == human_player) points = 250;
    itoa(points, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_Picture(left, 161, score_spell_of_mastery_picture);
    Draw_String(left + 18, 166, text_buf);
    total += points;

    /* Final Score: the sum, scaled by difficulty (Intro, Easy, Normal, Hard, Impossible) */
    switch (game_difficulty) {
    case DIFFICULTY_INTRO: total /= 2; break;
    case DIFFICULTY_EASY: total = total * 3 / 4; break;
    case DIFFICULTY_NORMAL: break;
    case DIFFICULTY_HARD: total = total * 2; break;
    case DIFFICULTY_IMPOSSIBLE: total = total * 3; break;
    }
    strcpy(text_buf, "Final Score:");
    strcat(text_buf, space);
    itoa(total, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_String(left, 180, text_buf);
    /* a framed bar below it, one pixel per 40 points, at most 200 */
    points = total / 40;
    if (points > 200) points = 200;  /* BUG: a Final Score of -80 or less (late years cost points) floods the
                                      *   screen with the bar's color. points = total / 40 is capped at 200
                                      *   but not kept from going below 0, so the bar's right end, points + 49,
                                      *   lies left of its start at 49, and VGA_Fill_Rectangle fills far
                                      *   beyond it */
    Draw_Rectangle_Effect(47, 189, 251, 189, RECTANGLE_DARKEN);
    Draw_Rectangle_Effect(47, 190, 47, 197, RECTANGLE_DARKEN);
    Draw_Rectangle_Effect(48, 197, 251, 197, RECTANGLE_REMAP, 1);
    Draw_Rectangle_Effect(251, 190, 251, 196, RECTANGLE_REMAP, 1);
    VGA_Fill_Rectangle(48, 190, 250, 196, 0);
    VGA_Fill_Rectangle(49, 191, points + 49, 195, 0x4D);
    final_score = total;
}
