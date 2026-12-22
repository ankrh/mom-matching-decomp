#include "MOM.H"
int save_game_button;
/*
 * Runs the load-game screen: lists SAVE1-8.GAM slots, then loads a save, quits to MAGIC.EXE, opens
 * settings or starts a new game.
 */
void far FUN_EBF00(void)
{
    int done, j, esc, input, x, drawn, load;
    int fields[8];
    char name[16];
    char num[16];
    char ffblk[20];
    int i, y;
    load = 0;
    load_screen_fade_in = 1;
    if (settings_screen_state != 3) {
        Fade_Out_4_Steps();
        VGA_Fill_Rectangle(0, 0, 0x13f, 0xc7, 0);
        Set_Draw_To_Shown_Page();
        VGA_Fill_Rectangle(0, 0, 0x13f, 0xc7, 0);
        Set_Draw_To_Back_Page();
        Load_Palette(1, -1);
    } else if (settings_screen_state != 3) settings_screen_state = -1;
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
        strcpy(name, "SAVE");
        itoa(i, num, 10);
        strcat(name, num);
        strcat(name, ".GAM");
        if (Find_File(name, ffblk) != 0) {
            saved_game_slots[num_saved_game_slots] = i - 1;
            num_saved_game_slots++;
        } else saved_game_slots[num_saved_game_slots] = -1;
    }
    done = 0;
    selected_saved_game = -1;
    selected_save_slot = -1;
    drawn = 0;
    x = 0x2b;
    y = 0xab;
    Set_Mouse_Regions(1, &load_screen_mouse_region);
    Clear_Controls();
    esc = Add_Hotkey("\033");
    quit_game_control = Add_Click_Area(x, y, x + 0x27, y + 0xd, "", -1);
    load_game_control = Add_Click_Area(x + 0x28, y, x + 0x4e, y + 0xd, "", -1);
    save_game_control = Add_Click_Area(0x7a, y, 0x9f, y + 0xd, "", -1);
    ok_control = Add_Click_Area(0xe7, y, 0x10e, y + 0xd, "", -1);
    settings_control = Add_Click_Area(0xac, y, 0xe5, y + 0xd, "", -1);
    Set_Font(3, 1, 3);
    for (i = 0; i < 8; i++)
        fields[i] = Add_Text_Field(x, i * 15 + 0x2f, 0x104, saved_game_names[i], 0x13, 0, save_slot_highlight, -1);
    selected_saved_game = -1;
    done = 0;
    Set_Redraw_Routine(Draw_Load_Save_Screen, 1);
    Set_Load_Save_Screen_Help();
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        for (i = 0; i < 8; i++) {
            if (fields[i] == input) {
                selected_save_slot = i;
                selected_saved_game = -1;
                for (j = 0; j < num_saved_game_slots; j++)
                    if (saved_game_slots[j] == i) selected_saved_game = i;
            }
        }
        if (input == quit_game_control) {
            settings_screen_state = -1;
            FUN_07241();
            Save_Game(8);
            Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
            done = 1;
        }
        if (input == ok_control || input == esc) {
            settings_screen_state = -1;
            done = 1;
        }
        if (input == load_game_control && selected_saved_game >= 0) {
            settings_screen_state = -1;
            Clear_Help_Regions();
            Load_Game(selected_saved_game);
            load = 1;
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
            if (load_screen_fade_in != 0 && drawn == 0) {
                Copy_Shown_Page_To_Back_Page();
                if (settings_screen_state != 3) Fade_In_4_Steps();
                drawn = 1;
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
    if (load == 1) FUN_EC67E();
}

/*
 * Draws the in-game load/save screen (FUN_EBF00's redraw routine): the used save slots' boxes, the
 * buttons (Load greyed until a saved game is chosen, Save until a slot is) and the copyright line.
 */
void far Draw_Load_Save_Screen(void)
{
    int x, y; /* y is set and never read */
    char copyright_colors[2];
    int pressed, i;
    copyright_colors[0] = 0x22;
    copyright_colors[1] = 0x2b;
    pressed = Get_Pressed_Control();
    x = 0x2b;
    y = 0xab;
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
    /* BUG: passes the entry number, 27, as the region count instead of 6: the 21 records after
       the screen's own are left over from an earlier screen's help, so right-clicking where one
       of those lay shows that screen's help text on the load/save screen. */
    Set_Help_Regions(help_regions, 27);
}

/* Initializes game state and clears per-player and record entries. */
void far FUN_EC67E(void)
{
    int i;
    human_player = 0;
    screen_transition = 0;
    Update_City_Areas();
    Init_Loaded_Game();
    Set_Unit_Type_Upkeep_And_Sounds();
    FUN_BFDD7();
    FUN_C1A08();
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
        if (wizard_records[i].enchantments[6] > 0) time_stop_player = i + 1;
}

