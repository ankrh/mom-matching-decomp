/*
 * The settings screen, and the MAGIC.SET file that holds the settings and the Hall of Fame.
 */
#include "GLOBALS.H"
int settings_control;
char unused_C982[4];
int unused_option_down_marks[3];
int option_off_marks[3];
int option_on_marks[3];
int *settings_options;
int save_game_button_disabled;
int saved_game_slots[NUM_SAVE_SLOTS]; /* slot index of each SAVEn.GAM found, -1 after the last */
int save_game_control;
int quit_game_control;
int ok_control;
int selected_saved_game;
int selected_save_slot;
int load_game_control;
int load_screen_fade_in; /* 1: the screen has yet to fade in */
int load_game_button_disabled;
int save_slot_highlight;
int num_saved_game_slots;
int settings_button;
int saved_game_box;
int ok_button;
int load_game_button;
int quit_game_button;
int load_screen_background; /* LOAD.LBX 0, or 11 on the settings screen */
struct Mouse_Region load_screen_mouse_region = {CURSOR_HAND, 0, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1};
int settings_screen_state = SETTINGS_SCREEN_NOT_USED; /* a SETTINGS_SCREEN_ constant */

/* Runs the settings screen: loads MAGIC.SET (or the defaults), lets the player toggle each option, and
   writes MAGIC.SET back on OK; Esc leaves without writing, though the toggles stay in effect. Opened
   from the game's load/save screen, it goes back to that screen. */
void far Run_Settings_Screen(void)
{
    int done;
    int input;
    int escape_hotkey;
    int page_copied;
    int settings_file;
    int movement_animations_control;
    int option_controls[NUM_SETTINGS_OPTIONS]; /* one per settings_options entry, in its order */
    /* the top of each option row; rows 7 and 10 are not used */
    int row_tops[13] = { 53, 64, 75, 102, 113, 124, 135, 153, 146, 157, 167, 163, 174 };
    char found_name[30];
    int i;
    int row;

    load_screen_background = Load_LBX_Entry_Into_Space("LOAD.LBX", 11, screen_space);
    ok_button = Append_LBX_Entry_To_Space("LOAD.LBX", 4, screen_space);
    for (i = 0; i < 3; i++)
        option_on_marks[i] = Append_LBX_Entry_To_Space("LOAD.LBX", i + 13, screen_space);
    for (i = 0; i < 3; i++)
        option_off_marks[i] = Append_LBX_Entry_To_Space("LOAD.LBX", i + 16, screen_space);
    for (i = 0; i < 2; i++) /* LOAD.LBX 19 and 20, which nothing draws */
        unused_option_down_marks[i] = Append_LBX_Entry_To_Space("LOAD.LBX", i + 19, screen_space);
    if (Find_File("MAGIC.SET", found_name) == 0) {
        Reset_Settings_And_Hall_Of_Fame();
    } else {
        settings_file = fopen("MAGIC.SET", "rb");
        fread(&settings, sizeof(settings), 1, settings_file);
        fclose(settings_file);
    }
    settings_options = &settings.sound_effects;
    Set_Mouse_Regions(1, &load_screen_mouse_region);
    Clear_Controls();
    escape_hotkey = Add_Hotkey(HOTKEY_ESC);
    ok_control = Add_Click_Area(265, 175, 306, 189, "O", -1);
    /* Sound and Music, then Messages through Raze City */
    for (i = 0; i < 8; i++) {
        row = i;
        if (row == 7)
            row = 8;
        option_controls[i] = Add_Click_Area(31, row_tops[row], 175, row_tops[row] + 9, "", -1);
    }
    /* Random Events and End of Turn Wait */
    option_controls[8] = Add_Click_Area(31, row_tops[11], 175, row_tops[11] + 9, "", -1);
    option_controls[9] = Add_Click_Area(31, row_tops[12], 175, row_tops[12] + 9, "", -1);
    /* Strategic Combat Only and Auto Unit Information, then Display */
    for (i = 0; i < 8; i++) {
        row = i;
        if (i > 5)
            row++;
        if (i > 1)
            row++;
        option_controls[i + 10] = Add_Click_Area(192, row_tops[row], 310, row_tops[row] + 9, "", -1);
    }
    movement_animations_control = Add_Click_Area(192, 74, 310, 83, "", -1);
    done = 0;
    page_copied = 0;
    load_screen_fade_in = 0;
    Set_Redraw_Routine(Draw_Settings_Screen, 1);
    Set_Settings_Screen_Help();
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        /* BUG: leaving the settings with Esc neither cancels nor keeps the changes: they stay in
           effect, but the next visit to this screen, which loads MAGIC.SET again, undoes them,
           unless meanwhile a game was saved to a slot or a final score entered the Hall of Fame,
           either of which writes them to MAGIC.SET for good. The toggles change the settings in use
           at once, and only OK, Save_Game to slots 0-7 and Run_Final_Score_Screen write the file. */
        if (input == escape_hotkey)
            done = 1;
        if (input == ok_control) {
            settings_file = fopen("MAGIC.SET", "wb");
            fwrite(&settings, sizeof(settings), 1, settings_file);
            fclose(settings_file);
            done = 1;
        }
        for (i = 0; i < NUM_SETTINGS_OPTIONS; i++) {
            if (option_controls[i] == input) {
                if (settings_options[i] == 0)
                    settings_options[i] = 1;
                else
                    settings_options[i] = 0;
            }
            /* toggling Spell Book Ordering turns every spell book back to its first page
               (tested again for each option) */
            if (input == option_controls[14]) {
                combat_spell_book_page = 0;
                casting_spell_book_page = 0;
                research_spell_book_page = 0;
            }
        }
        if (input == movement_animations_control)
            settings.movement_animations = 1 - settings.movement_animations;
        if (done == 0) {
            Draw_Settings_Screen();
            Draw_Controls_And_Flip();
            if (page_copied == 0) {
                Copy_Shown_Page_To_Back_Page();
                page_copied = 1;
            }
            Wait_Ticks_After_Mark(1);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    if (settings_screen_state == SETTINGS_SCREEN_OPENED)
        cur_screen = SCREEN_LOAD_SAVE;
    settings_screen_state = SETTINGS_SCREEN_CLOSED;
}

/* Draws the settings screen: each option's on or off mark and name, the group headings, and the
   OK button, drawn pressed while it is held. Successive marks take the three drawings in turn.
   Changed in CP 1.60 (M508FEAT): the Show Node Owners option is shown as Backup Saves, a numbered
   save each turn. */
void far Draw_Settings_Screen(void)
{
    int pressed_control;
    char heading_colors[4] = { 0x62, 0x62, 0x62, 0x62 };
    int i;
    int marks_drawn;

    pressed_control = Get_Pressed_Control();
    Draw_Picture(0, 0, load_screen_background);
    VGA_Fill_Rectangle(265, 175, 306, 189, 0);
    Set_Font_Style_Shadow_Down(2, 2, 0x2D);
    marks_drawn = 0;
    /* Sound and Music */
    for (i = 0; i < 3; i++) {
        if (settings_options[i] == 0)
            Draw_Picture(31, i * 11 + 52, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(31, i * 11 + 52, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    /* Messages: City Spell Events through Raze City, then Random Events and End of Turn Wait */
    for (i = 0; i < 5; i++) {
        if (settings_options[i + 3] == 0)
            Draw_Picture(31, i * 11 + 101, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(31, i * 11 + 101, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    if (settings_options[8] == 0)
        Draw_Picture(31, 163, option_off_marks[marks_drawn % 3]);
    else
        Draw_Picture(31, 163, option_on_marks[marks_drawn % 3]);
    marks_drawn++;
    if (settings_options[9] == 0)
        Draw_Picture(31, 174, option_off_marks[marks_drawn % 3]);
    else
        Draw_Picture(31, 174, option_on_marks[marks_drawn % 3]);
    marks_drawn++;
    /* Combat: Strategic Combat Only and Auto Unit Information */
    for (i = 0; i < 2; i++) {
        if (settings_options[i + 10] == 0)
            Draw_Picture(192, i * 11 + 52, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(192, i * 11 + 52, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    /* Display */
    for (i = 0; i < 6; i++) {
        if (settings_options[i + 12] == 0)
            Draw_Picture(192, i * 11 + 101, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(192, i * 11 + 101, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    /* Movement Animations, the third Combat option, lies outside settings_options' run */
    if (settings.movement_animations == 0)
        Draw_Picture(192, 74, option_off_marks[0]);
    else
        Draw_Picture(192, 74, option_on_marks[0]);
    if (pressed_control == ok_control)
        Draw_Picture(267, 177, ok_button);
    else
        Draw_Picture(266, 176, ok_button);
    Draw_String(47, 54, "Sound Effects");
    Draw_String(47, 65, "Background Music");
    Draw_String(47, 76, "Event Music");
    Draw_String(47, 103, "City Spell Events");
    Draw_String(47, 114, "Overland Spell Events");
    Draw_String(47, 125, "Summoning Events");
    Draw_String(47, 136, "End of Turn Summary");
    Draw_String(47, 147, "Raze City");
    Draw_String(47, 165, "Random Events");
    Draw_String(47, 176, "End of Turn Wait");
    Draw_String(208, 54, "Strategic Combat Only");
    Draw_String(208, 65, "Auto Unit Information");
    Draw_String(208, 76, "Movement Animations");
    Draw_String(208, 103, "Enemy Moves");
    Draw_String(208, 114, "Enemy Spells");
    Draw_String(208, 125, "Spell Book Ordering");
    Draw_String(208, 136, "Spell Animations");
    Draw_String(208, 147, "Show Node Owners");
    Draw_String(208, 158, "Expanding Help");
    Set_Font_Colors(3, heading_colors);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0x2D);
    Draw_String(31, 42, "Sound and Music");
    Draw_String(31, 92, "Messages");
    Draw_String(192, 42, "Combat");
    Draw_String(192, 92, "Display");
}

/* Loads the settings and Hall of Fame from MAGIC.SET, writing the defaults if it is missing or the
   wrong size; turns a bad Movement Animations or Raze City on, and clears the Hall of Fame and
   writes MAGIC.SET again when its top score is 0. */
void far Load_Settings_File(void)
{
    char found_name[30];
    int settings_file;
    int i;

    /* MAGIC.SET holds settings. */
    if (Find_File("MAGIC.SET", found_name) == 0 || Get_File_Size("MAGIC.SET") != sizeof(settings)) {
        Reset_Settings_And_Hall_Of_Fame();
        settings_file = fopen("MAGIC.SET", "wb");
        fwrite(&settings, sizeof(settings), 1, settings_file);
    } else {
        settings_file = fopen("MAGIC.SET", "rb");
        fread(&settings, sizeof(settings), 1, settings_file);
    }
    fclose(settings_file);
    if (settings.movement_animations > 1)
        settings.movement_animations = 1;
    if (settings.movement_animations < 0)
        settings.movement_animations = 1;
    if (settings.raze_city > 1)
        settings.raze_city = 1;
    if (settings.raze_city < 0)
        settings.raze_city = 1;
    if (settings.hall_of_fame_scores[0] == 0) {
        for (i = 0; i < NUM_HALL_OF_FAME; i++) {
            settings.hall_of_fame_scores[i] = 0;
            settings.hall_of_fame_races[i] = 0;
            strcpy(settings.hall_of_fame_names[i], "");
        }
        settings_file = fopen("MAGIC.SET", "wb");
        fwrite(&settings, sizeof(settings), 1, settings_file);
        fclose(settings_file);
    }
}

/* Sets MAGIC.SET's settings to their defaults (options on but Strategic Combat Only; Intro,
   4 opponents, medium land, normal magic), marks every save slot empty and clears the Hall of Fame. */
void far Reset_Settings_And_Hall_Of_Fame(void)
{
    int i;

    settings.sound_effects = 1;
    settings.background_music = 1;
    settings.event_music = 1;
    settings.enemy_moves = 1;
    settings.enemy_spells = 1;
    settings.random_events_enabled = 1;
    settings.end_of_turn_wait = 1;
    settings.end_of_turn_summary = 1;
    settings.raze_city = 1;
    settings.spell_book_ordering = 1;
    settings.strategic_combat_only = 0;
    settings.spell_animations = 1;
    settings.unused_city_spell_events = 1;
    settings.unused_overland_spell_events = 1;
    settings.unused_summoning_events = 1;
    settings.auto_unit_information = 1;
    settings.show_node_owners = 1;
    settings.expanding_help = 1;
    settings.movement_animations = 1;
    settings.setup_difficulty = DIFFICULTY_INTRO;
    settings.setup_opponents = 4;
    settings.setup_magic = MAGIC_NORMAL;
    settings.setup_land_size = LAND_MEDIUM;
    settings.input_mode = INPUT_MOUSE;
    settings.sound_mode = PLAY_MUSIC_AND_SOUNDS;
    for (i = 0; i < NUM_SAVE_SLOTS; i++)
        settings.save_slot_used[i] = 0;
    for (i = 0; i < NUM_HALL_OF_FAME; i++) {
        settings.hall_of_fame_scores[i] = 0;
        settings.hall_of_fame_races[i] = 0;
        strcpy(settings.hall_of_fame_names[i], "");
    }
}

/* Sets the settings screen's help: its 21 regions from HLPENTRY.LBX entry 34. */
void far Set_Settings_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_SETTINGS, help_regions, 0, 21, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 21);
}
