#include "GLOBALS.H"
int settings_control;
char unused_C982[4];
int unused_settings_pictures[3];
int option_off_marks[3];
int option_on_marks[3];
int *settings_options;
int save_game_button_disabled;
int saved_game_slots[8]; /* slot index of each SAVEn.GAM found, -1 after the last */
int save_game_control;
int quit_game_control;
int ok_control;
int selected_saved_game;
int selected_save_slot;
int load_game_control;
int load_screen_fade_in;
int load_game_button_disabled;
int save_slot_highlight;
int num_saved_game_slots;
int settings_button;
int saved_game_box;
int ok_button;
int load_game_button;
int quit_game_button;
int load_screen_background; /* LOAD.LBX 0, or 11 on the settings screen */
struct Mouse_Region load_screen_mouse_region = {1, 0, 0, 0, 0x13F, 199};
int settings_screen_state = -1; /* -1 none, 2 settings opened from the game's load/save screen, 3 back from settings */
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
    int option_controls[18]; /* one per settings_options entry, in its order */
    /* the top of each option row; rows 7 and 10 are not used */
    int row_tops[13] = { 0x35, 0x40, 0x4B, 0x66, 0x71, 0x7C, 0x87, 0x99, 0x92, 0x9D, 0xA7, 0xA3, 0xAE };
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
        unused_settings_pictures[i] = Append_LBX_Entry_To_Space("LOAD.LBX", i + 19, screen_space);
    if (Find_File("MAGIC.SET", found_name) == 0) {
        Reset_Settings_And_Hall_Of_Fame();
    } else {
        settings_file = fopen("MAGIC.SET", "rb");
        fread(&sound_effects, 0x1D2, 1, settings_file);
        fclose(settings_file);
    }
    settings_options = &sound_effects;
    Set_Mouse_Regions(1, &load_screen_mouse_region);
    Clear_Controls();
    escape_hotkey = Add_Hotkey("\033");
    ok_control = Add_Click_Area(0x109, 0xAF, 0x132, 0xBD, "O", -1);
    /* Sound and Music, then Messages through Raze City */
    for (i = 0; i < 8; i++) {
        row = i;
        if (row == 7)
            row = 8;
        option_controls[i] = Add_Click_Area(0x1F, row_tops[row], 0xAF, row_tops[row] + 9, "", -1);
    }
    /* Random Events and End of Turn Wait */
    option_controls[8] = Add_Click_Area(0x1F, row_tops[11], 0xAF, row_tops[11] + 9, "", -1);
    option_controls[9] = Add_Click_Area(0x1F, row_tops[12], 0xAF, row_tops[12] + 9, "", -1);
    /* Strategic Combat Only and Auto Unit Information, then Display */
    for (i = 0; i < 8; i++) {
        row = i;
        if (i > 5)
            row++;
        if (i > 1)
            row++;
        option_controls[i + 10] = Add_Click_Area(0xC0, row_tops[row], 0x136, row_tops[row] + 9, "", -1);
    }
    movement_animations_control = Add_Click_Area(0xC0, 0x4A, 0x136, 0x53, "", -1);
    done = 0;
    page_copied = 0;
    load_screen_fade_in = 0;
    Set_Redraw_Routine(Draw_Settings_Screen, 1);
    Set_Settings_Screen_Help();
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        /* BUG: leaving the settings with Esc neither cancels nor keeps the changes: they stay in
           effect, but the next visit to this screen, which loads MAGIC.SET again, undoes them. The
           toggles change the settings in use at once, and only OK writes the file. */
        if (input == escape_hotkey)
            done = 1;
        if (input == ok_control) {
            settings_file = fopen("MAGIC.SET", "wb");
            fwrite(&sound_effects, 0x1D2, 1, settings_file);
            fclose(settings_file);
            done = 1;
        }
        for (i = 0; i < 18; i++) {
            if (option_controls[i] == input) {
                if (settings_options[i] == 0)
                    settings_options[i] = 1;
                else
                    settings_options[i] = 0;
            }
            /* toggling Spell Book Ordering turns every spell book back to its first page
               (the original repeats this test for each option; outside the loop the bytes differ) */
            if (input == option_controls[14]) {
                combat_spell_book_page = 0;
                casting_spell_book_page = 0;
                research_spell_book_page = 0;
            }
        }
        if (input == movement_animations_control)
            movement_animations = 1 - movement_animations;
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
    if (settings_screen_state == 2)
        cur_screen = 1;
    settings_screen_state = 3;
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
    VGA_Fill_Rectangle(0x109, 0xAF, 0x132, 0xBD, 0);
    Set_Font_Style_Shadow_Down(2, 2, 0x2D);
    marks_drawn = 0;
    /* Sound and Music */
    for (i = 0; i < 3; i++) {
        if (settings_options[i] == 0)
            Draw_Picture(0x1F, i * 11 + 0x34, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(0x1F, i * 11 + 0x34, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    /* Messages: City Spell Events through Raze City, then Random Events and End of Turn Wait */
    for (i = 0; i < 5; i++) {
        if (settings_options[i + 3] == 0)
            Draw_Picture(0x1F, i * 11 + 0x65, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(0x1F, i * 11 + 0x65, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    if (settings_options[8] == 0)
        Draw_Picture(0x1F, 0xA3, option_off_marks[marks_drawn % 3]);
    else
        Draw_Picture(0x1F, 0xA3, option_on_marks[marks_drawn % 3]);
    marks_drawn++;
    if (settings_options[9] == 0)
        Draw_Picture(0x1F, 0xAE, option_off_marks[marks_drawn % 3]);
    else
        Draw_Picture(0x1F, 0xAE, option_on_marks[marks_drawn % 3]);
    marks_drawn++;
    /* Combat: Strategic Combat Only and Auto Unit Information */
    for (i = 0; i < 2; i++) {
        if (settings_options[i + 10] == 0)
            Draw_Picture(0xC0, i * 11 + 0x34, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(0xC0, i * 11 + 0x34, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    /* Display */
    for (i = 0; i < 6; i++) {
        if (settings_options[i + 12] == 0)
            Draw_Picture(0xC0, i * 11 + 0x65, option_off_marks[marks_drawn % 3]);
        else
            Draw_Picture(0xC0, i * 11 + 0x65, option_on_marks[marks_drawn % 3]);
        marks_drawn++;
    }
    /* Movement Animations, the third Combat option, lies outside settings_options' run */
    if (movement_animations == 0)
        Draw_Picture(0xC0, 0x4A, option_off_marks[0]);
    else
        Draw_Picture(0xC0, 0x4A, option_on_marks[0]);
    if (pressed_control == ok_control)
        Draw_Picture(0x10B, 0xB1, ok_button);
    else
        Draw_Picture(0x10A, 0xB0, ok_button);
    Draw_String(0x2F, 0x36, "Sound Effects");
    Draw_String(0x2F, 0x41, "Background Music");
    Draw_String(0x2F, 0x4C, "Event Music");
    Draw_String(0x2F, 0x67, "City Spell Events");
    Draw_String(0x2F, 0x72, "Overland Spell Events");
    Draw_String(0x2F, 0x7D, "Summoning Events");
    Draw_String(0x2F, 0x88, "End of Turn Summary");
    Draw_String(0x2F, 0x93, "Raze City");
    Draw_String(0x2F, 0xA5, "Random Events");
    Draw_String(0x2F, 0xB0, "End of Turn Wait");
    Draw_String(0xD0, 0x36, "Strategic Combat Only");
    Draw_String(0xD0, 0x41, "Auto Unit Information");
    Draw_String(0xD0, 0x4C, "Movement Animations");
    Draw_String(0xD0, 0x67, "Enemy Moves");
    Draw_String(0xD0, 0x72, "Enemy Spells");
    Draw_String(0xD0, 0x7D, "Spell Book Ordering");
    Draw_String(0xD0, 0x88, "Spell Animations");
    Draw_String(0xD0, 0x93, "Show Node Owners");
    Draw_String(0xD0, 0x9E, "Expanding Help");
    Set_Font_Colors(3, heading_colors);
    Set_Font_Style_Shadow_Down(3, 0xF, 0x2D);
    Draw_String(0x1F, 0x2A, "Sound and Music");
    Draw_String(0x1F, 0x5C, "Messages");
    Draw_String(0xC0, 0x2A, "Combat");
    Draw_String(0xC0, 0x5C, "Display");
}

/* Loads the settings and Hall of Fame from MAGIC.SET, writing the defaults if it is missing or the
   wrong size; turns a bad Movement Animations or Raze City on, and clears the Hall of Fame and
   writes MAGIC.SET again when its top score is 0. */
void far Load_Settings_File(void)
{
    char found_name[30];
    int settings_file;
    int i;

    /* MAGIC.SET is the 0x1D2 bytes from sound_effects through the hall of fame. */
    if (Find_File("MAGIC.SET", found_name) == 0 || Get_File_Size("MAGIC.SET") != 0x1D2L) {
        Reset_Settings_And_Hall_Of_Fame();
        settings_file = fopen("MAGIC.SET", "wb");
        fwrite(&sound_effects, 0x1D2, 1, settings_file);
    } else {
        settings_file = fopen("MAGIC.SET", "rb");
        fread(&sound_effects, 0x1D2, 1, settings_file);
    }
    fclose(settings_file);
    if (movement_animations > 1)
        movement_animations = 1;
    if (movement_animations < 0)
        movement_animations = 1;
    if (raze_city > 1)
        raze_city = 1;
    if (raze_city < 0)
        raze_city = 1;
    if (hall_of_fame_scores[0] == 0) {
        for (i = 0; i < 10; i++) {
            hall_of_fame_scores[i] = 0;
            hall_of_fame_races[i] = 0;
            strcpy(hall_of_fame_names[i], "");
        }
        settings_file = fopen("MAGIC.SET", "wb");
        fwrite(&sound_effects, 0x1D2, 1, settings_file);
        fclose(settings_file);
    }
}

/* Sets MAGIC.SET's settings to their defaults (options on but Strategic Combat Only; Intro,
   4 opponents, medium land, normal magic), marks every save slot empty and clears the Hall of Fame. */
void far Reset_Settings_And_Hall_Of_Fame(void)
{
    int i;
    sound_effects = 1;
    background_music = 1;
    event_music = 1;
    enemy_moves = 1;
    enemy_spells = 1;
    random_events_enabled = 1;
    end_of_turn_wait = 1;
    end_of_turn_summary = 1;
    raze_city = 1;
    spell_book_ordering = 1;
    strategic_combat_only = 0;
    spell_animations = 1;
    unused_city_spell_events = 1;
    unused_overland_spell_events = 1;
    unused_summoning_events = 1;
    auto_unit_information = 1;
    show_node_owners = 1;
    expanding_help = 1;
    movement_animations = 1;
    setup_difficulty = 0;
    setup_opponents = 4;
    setup_magic = 1;
    setup_land_size = 1;
    input_mode = 1;
    sound_mode = 2;
    for (i = 0; i < 8; i++)
        save_slot_used[i] = 0;
    for (i = 0; i < 10; i++) {
        hall_of_fame_scores[i] = 0;
        hall_of_fame_races[i] = 0;
        strcpy(hall_of_fame_names[i], "");
    }
}

/* Sets the settings screen's help: its 21 regions from HLPENTRY.LBX entry 34. */
void far Set_Settings_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", 34,(char *)help_regions, 0, 21, 10);
    Set_Help_Regions(help_regions, 21);
}

