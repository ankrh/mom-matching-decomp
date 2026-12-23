#include "GLOBALS.H"
int save_game_button;
/*
 * Runs the in-game load/save screen (the Game button): the 8 save slots, named by the player, with
 * Load, Save, Quit (to MAGIC.EXE), Settings and OK. A game loaded here is set up by Init_Game_After_Load.
 */
void far Run_Load_Save_Screen(void)
{
    int done, j, escape_hotkey, input, x, page_copied, loaded;
    int slot_fields[8];
    char file_name[16];
    char slot_number[16];
    char found_file[20];
    int i, y;
    loaded = 0;
    load_screen_fade_in = 1;
    if (settings_screen_state != 3) {
        Fade_Out_4_Steps();
        VGA_Fill_Rectangle(0, 0, 0x13f, 0xc7, 0);
        Set_Draw_To_Shown_Page();
        VGA_Fill_Rectangle(0, 0, 0x13f, 0xc7, 0);
        Set_Draw_To_Back_Page();
        Load_Palette(1, -1);
    }
    /* this test repeats the one above and can never be true here: back from the settings screen,
       settings_screen_state stays 3, as the fade-in test below needs, until a way off this
       screen sets it. */
    else if (settings_screen_state != 3) settings_screen_state = -1;
    load_screen_background = Load_LBX_Entry_Into_Space("LOAD.LBX", 0, screen_space);
    quit_game_button = Append_LBX_Entry_To_Space("LOAD.LBX", 2, screen_space);
    load_game_button = Append_LBX_Entry_To_Space("LOAD.LBX", 1, screen_space);
    save_game_button = Append_LBX_Entry_To_Space("LOAD.LBX", 3, screen_space);
    ok_button = Append_LBX_Entry_To_Space("LOAD.LBX", 4, screen_space);
    load_game_button_disabled = Append_LBX_Entry_To_Space("LOAD.LBX", 6, screen_space);
    save_game_button_disabled = Append_LBX_Entry_To_Space("LOAD.LBX", 7, screen_space);
    saved_game_box = Append_LBX_Entry_To_Space("LOAD.LBX", 9, screen_space);
    save_slot_highlight = Append_LBX_Entry_To_Space("LOAD.LBX", 10, screen_space);
    settings_button = Append_LBX_Entry_To_Space("LOAD.LBX", 12, screen_space);
    num_saved_game_slots = 0;
    for (i = 1; i < 9; i++) {
        strcpy(file_name, "SAVE");
        itoa(i, slot_number, 10);
        strcat(file_name, slot_number);
        strcat(file_name, ".GAM");
        if (Find_File(file_name, found_file) != 0) {
            saved_game_slots[num_saved_game_slots] = i - 1;
            num_saved_game_slots++;
        } else saved_game_slots[num_saved_game_slots] = -1;
    }
    done = 0;
    selected_saved_game = -1;
    selected_save_slot = -1;
    page_copied = 0;
    x = 0x2b;
    y = 0xab;
    Set_Mouse_Regions(1, &load_screen_mouse_region);
    Clear_Controls();
    escape_hotkey = Add_Hotkey("\033");
    quit_game_control = Add_Click_Area(x, y, x + 0x27, y + 0xd, "", -1);
    load_game_control = Add_Click_Area(x + 0x28, y, x + 0x4e, y + 0xd, "", -1);
    save_game_control = Add_Click_Area(0x7a, y, 0x9f, y + 0xd, "", -1);
    ok_control = Add_Click_Area(0xe7, y, 0x10e, y + 0xd, "", -1);
    settings_control = Add_Click_Area(0xac, y, 0xe5, y + 0xd, "", -1);
    Set_Font(3, 1, 3);
    /* BUG: the save slots' names may be drawn shadowed instead of plain, as chance has it.
       Add_Text_Field is passed no font_style, its last parameter, so the fields take whatever
       word lies above the arguments on the stack: 1 or -1 shadows them, anything else is plain. */
    for (i = 0; i < 8; i++)
        slot_fields[i] = Add_Text_Field(x, i * 15 + 0x2f, 0x104, saved_game_names[i], 0x13, 0, save_slot_highlight, -1);
    selected_saved_game = -1;
    done = 0;
    Set_Redraw_Routine(Draw_Load_Save_Screen, 1);
    Set_Load_Save_Screen_Help();
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        for (i = 0; i < 8; i++) {
            if (slot_fields[i] == input) {
                selected_save_slot = i;
                selected_saved_game = -1;
                for (j = 0; j < num_saved_game_slots; j++)
                    if (saved_game_slots[j] == i) selected_saved_game = i;
            }
        }
        if (input == quit_game_control) {
            settings_screen_state = -1;
            Empty_Exit_Hook();
            Save_Game(8);
            Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
            done = 1;
        }
        if (input == ok_control || input == escape_hotkey) {
            settings_screen_state = -1;
            done = 1;
        }
        if (input == load_game_control && selected_saved_game >= 0) {
            settings_screen_state = -1;
            Clear_Help_Regions();
            Load_Game(selected_saved_game);
            loaded = 1;
            done = 1;
        }
        if (input == save_game_control && selected_save_slot >= 0) {
            settings_screen_state = -1;
            Save_Game(selected_save_slot);
            done = 1;
        }
        if (input == settings_control) {
            settings_screen_state = 2;
            Run_Settings_Screen();
            done = 1;
        }
        if (done == 0) {
            Draw_Load_Save_Screen();
            Draw_Controls_And_Flip();
            if (load_screen_fade_in != 0 && page_copied == 0) {
                Copy_Shown_Page_To_Back_Page();
                if (settings_screen_state != 3) Fade_In_4_Steps();
                page_copied = 1;
            }
            Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    if (settings_screen_state == -1) cur_screen = 5;
    if (cur_screen == 5) {
        screen_transition = 2;
        Fade_Out_4_Steps();
        VGA_Fill_Rectangle(0, 0, 0x13f, 0xc7, 0);
        Set_Draw_To_Shown_Page();
        VGA_Fill_Rectangle(0, 0, 0x13f, 0xc7, 0);
        Set_Draw_To_Back_Page();
        Load_Palette(0, -1);
        Flag_Palette_Range(0, 0xff);
        Build_Remap_Tables();
        Cycle_Palette_Color(0xc6, 0x28, 0, 0, 0x3f, 0, 0, 1);
    }
    if (loaded == 1) Init_Game_After_Load();
}

/*
 * Draws the in-game load/save screen (Run_Load_Save_Screen's redraw routine): the used save slots' boxes, the
 * buttons (Load greyed until a saved game is chosen, Save until a slot is) and the copyright line.
 */
void far Draw_Load_Save_Screen(void)
{
    int x, unused_y; /* y is set and never read */
    char copyright_colors[2];
    int pressed, i;
    copyright_colors[0] = 0x22;
    copyright_colors[1] = 0x2b;
    pressed = Get_Pressed_Control();
    x = 0x2b;
    unused_y = 0xab;
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13f, 0xc7, 0);
    Draw_Picture(0, 0, load_screen_background);
    VGA_Fill_Rectangle(0x2a, 0xaa, 0xa0, 0xb8, 0);
    VGA_Fill_Rectangle(0xab, 0xaa, 0x10f, 0xb8, 0);
    for (i = 0; i < num_saved_game_slots; i++)
        Draw_Picture(x, saved_game_slots[i] * 15 + 0x2f, saved_game_box);
    if (pressed == quit_game_control) Draw_Picture(0x2c, 0xac, quit_game_button);
    else Draw_Picture(0x2b, 0xab, quit_game_button);
    if (pressed == settings_control) Draw_Picture(0xad, 0xac, settings_button);
    else Draw_Picture(0xac, 0xab, settings_button);
    if (selected_saved_game >= 0) {
        if (pressed == load_game_control) Draw_Picture(0x54, 0xac, load_game_button);
        else Draw_Picture(0x53, 0xab, load_game_button);
    } else Draw_Picture(0x53, 0xab, load_game_button_disabled);
    if (selected_save_slot >= 0) {
        if (pressed == save_game_control) Draw_Picture(0x7b, 0xac, save_game_button);
        else Draw_Picture(0x7a, 0xab, save_game_button);
    } else Draw_Picture(0x7a, 0xab, save_game_button_disabled);
    if (pressed == ok_control) Draw_Picture(0xe8, 0xac, ok_button);
    else Draw_Picture(0xe7, 0xab, ok_button);
    Set_Font_Colors(0, copyright_colors);
    Draw_String_Centered(0xa0, 0xc1, "Copyright  Simtex Software, 1995   V1.31");
}

/* Sets the in-game load/save screen's help: its 6 regions from HLPENTRY.LBX entry 27. */
void far Set_Load_Save_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", 27, (char *)help_regions, 0, 6, 10);
    /* BUG: right-clicking the load/save screen outside its own help regions can show the help of
       an earlier screen, such as the main screen. Set_Help_Regions is passed the entry number, 27,
       as the count instead of 6, so the 21 help_regions records after the screen's own, left over
       from that screen, count too. */
    Set_Help_Regions(help_regions, 27);
}

/* Sets up a game loaded on the load/save screen, as Init_Resumed_Game does at startup: recomputes what
   the save does not keep, clears the path cache and the computer wizards' plans, and finds whose Time
   Stop is in effect. */
void far Init_Game_After_Load(void)
{
    int i;
    human_player = 0;
    screen_transition = 0;
    Update_City_Areas();
    Init_Loaded_Game();
    Set_Unit_Type_Upkeep_And_Sounds();
    Explore_Hook_Near_Human_Cities();
    List_Squares_With_Flag_40();
    Update_All_Cities();
    num_cur_group_units = 0;
    Play_Background_Music();
    Load_Pictures_For_Overland();
    Update_Road_Connections();
    Delete_Dead_Units();
    Reset_Computer_Unit_Turns();
    Reset_Overland_View();
    if (game_difficulty == 0) random_events_enabled = 0;
    for (i = 0; i < 100; i++)
        path_cache[i].start_x = -1;
    path_cache_idx = -1;
    Build_Landmass_Square_Lists();
    Build_Coastal_Square_Lists();
    for (i = 0; i < num_players; i++) ai_landmass_plan_countdown[i] = 0;
    time_stop_player = 0;
    for (i = 0; i < num_players; i++)
        if (wizard_records[i].enchantments[6] > 0) time_stop_player = i + 1; /* Time Stop */
}

