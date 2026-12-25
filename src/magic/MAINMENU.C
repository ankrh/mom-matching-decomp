/*
 * MAGIC.EXE's start and main menu: reading CONFIG.MOM and the settings, starting the drivers, loading
 * the menu's pictures and the wizard portraits, and running the menu until the player quits.
 */
#include "TYPES.H"
/* The globals shared with WIZARDS.EXE, a header for each part of the game. */
#include "MAPDEF.H"
#include "GAMEDEF.H"
#include "WORLDDEF.H"
#include "CITYDEF.H"
#include "SPELLDEF.H"
#include "CMBTDEF.H"
#include "SCRNDEF.H"
struct Terrain_Move_Cost far *terrain_move_costs;
#include "AIDEF.H"
#include "GLOBALS.H"
char *text_part_buf;
char *text_buf;
int load_control;
int screen_background;
int quit_button;
int hall_of_fame_control;
int hall_of_fame_button;
int quit_control;
int load_button;
int menu_selection; /* a MENU_ constant */
int wizard_portraits[15];
int saved_games_exist;
char unused_M52E6[2];
int main_menu_animation;
int new_game_control;
int new_game_button;
int continue_control;
int continue_button;
int continue_save_exists;
int main_menu_background;
char unused_M52F6[2];
int load_button_disabled;
char unused_M52FA[2];
int pending_menu_choice; /* a MENU_ constant */
int num_saved_games;
int unused_save_slots[909]; /* 0-based slot of each SAVE1..8.GAM found */
struct Mouse_Region main_menu_mouse_region[1] = {{CURSOR_HAND, 0, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1}};
int unused_M206A = 0;
int main_menu_frame = 0; /* steps 0-19 with each main menu redraw; nothing reads it */
unsigned _ovrbuffer = 0x1000;

/* MAGIC.EXE's start: reads CONFIG.MOM and MAGIC.SET, starts the sound drivers, plays the intro unless
   WIZARDS.EXE ran it with "JENNY", and runs the main menu; on Quit saves SAVE9.GAM. */
void far main(int unused_argc, char **argv)
{
    int menu_music;
    int file;
    int save_number;
    int music_io;
    int music_irq;
    int digi_drv;
    int digi_io;
    int digi_irq;
    int digi_dma;
    char file_name[40];
    char found_name[30];  /* also the save number's digits */
    register int music_drv;
    int music_dma;

    reserved_emm_left = 0x9E;
    if (!Find_File("CONFIG.MOM", found_name))
        Quit_With_Message("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    file = fopen("CONFIG.MOM", "rb");
    fread(&sound_config, sizeof(sound_config), 1, file);
    fclose(file);
    Load_Settings_File();
    /* CONFIG.MOM's music card goes to the music driver and its other card to the digi driver. Each CARD_ code
       becomes a DRIVER_ number; a -1 setting lets the driver find its own. */
    /* LATENT BUG: a card code not listed here would start the sound drivers with a stray driver number.
       Only the switch's cases set music_drv (and below, digi_drv); INSTALL writes no other code. */
    music_io = sound_config.music_io;
    music_irq = sound_config.music_irq;
    music_dma = -1;
    switch (sound_config.music_driver) {
    case CARD_NONE: music_drv = DRIVER_NONE; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_PC_SPEAKER: music_drv = DRIVER_PC_SPEAKER; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_ADLIB: music_drv = DRIVER_ADLIB; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_SOUND_BLASTER: music_drv = DRIVER_SOUND_BLASTER; music_irq = -1; music_dma = -1; break;
    case CARD_SB_PRO_EARLY: music_drv = DRIVER_SB_PRO_EARLY; music_irq = -1; music_dma = -1; break;
    case CARD_SB_PRO_LATER: music_drv = DRIVER_SB_PRO_LATER; music_irq = -1; music_dma = -1; break;
    case CARD_PRO_AUDIO: music_drv = DRIVER_PRO_AUDIO; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_PRO_AUDIO_PLUS: music_drv = DRIVER_PRO_AUDIO_PLUS; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_ADLIB_GOLD: music_drv = DRIVER_ADLIB_GOLD; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_MT32: music_drv = DRIVER_MT32; music_dma = -1; break;
    case CARD_LAPC1: music_drv = DRIVER_MT32; music_dma = -1; break;
    case CARD_GENERAL_MIDI: music_drv = DRIVER_GENERAL_MIDI; music_dma = -1; break;
    }
    if (music_drv >= DRIVER_MT32) {
        DOS_Print_String("Initializing Roland Drivers...$");
        Mark_Time();
        Wait_Ticks_After_Mark(2);
    }
    digi_io = sound_config.digi_io;
    digi_irq = sound_config.digi_irq;
    digi_dma = sound_config.digi_dma;
    switch (sound_config.digi_driver) {
    case CARD_NONE: digi_drv = DRIVER_NONE; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_PC_SPEAKER: digi_drv = DRIVER_PC_SPEAKER; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_ADLIB: digi_drv = DRIVER_NONE; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_SOUND_BLASTER: digi_drv = DRIVER_SOUND_BLASTER; break;
    case CARD_SB_PRO_EARLY: digi_drv = DRIVER_SB_PRO_EARLY; break;
    /* the music driver gets this card's IRQ and DMA */
    case CARD_SB_PRO_LATER: digi_drv = DRIVER_SB_PRO_LATER; music_irq = digi_irq; music_dma = digi_dma; break;
    case CARD_PRO_AUDIO: digi_drv = DRIVER_PRO_AUDIO; digi_io = -1; break;
    case CARD_PRO_AUDIO_PLUS: digi_drv = DRIVER_PRO_AUDIO_PLUS; digi_io = -1; break;
    case CARD_ADLIB_GOLD: digi_drv = DRIVER_ADLIB_GOLD; break;
    case CARD_MT32: digi_drv = DRIVER_MT32; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_LAPC1: digi_drv = DRIVER_MT32; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_GENERAL_MIDI: digi_drv = DRIVER_GENERAL_MIDI; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    }
    if (music_drv == DRIVER_ADLIB)
        digi_drv = DRIVER_ADLIB;
    /* moot: settings.sound_mode is set to 2 below */
    if (settings.sound_mode > PLAY_MUSIC_AND_SOUNDS || settings.sound_mode < PLAY_NOTHING)
        settings.sound_mode = PLAY_NOTHING;
    settings.input_mode = INPUT_MOUSE;
    /* A save slot whose SAVEn.GAM is gone is freed and its name cleared, in MAGIC.SET too. */
    for (save_number = 1; save_number < NUM_SAVE_SLOTS + 1; save_number++) {
        if (settings.save_slot_used[save_number - 1] != 0) {
            itoa(save_number, found_name, 10);
            strcpy(file_name, "SAVE");
            strcat(file_name, found_name);
            strcat(file_name, ".GAM");
            Find_File(file_name, found_name);
            if (found_name[0] == 0) {
                settings.save_slot_used[save_number - 1] = 0;
                strcpy(settings.save_game_names[save_number - 1], "");
                file = fopen("MAGIC.SET", "wb");
                fwrite(&settings, sizeof(settings), 1, file);
                fclose(file);
            }
        }
    }
    Set_Required_EMM(0xA8C);
    Set_Required_Free_Memory(0x247);
    settings.input_mode = INPUT_MOUSE;
    settings.sound_mode = PLAY_MUSIC_AND_SOUNDS;
    Init_Graphics_Sound_And_Input(settings.input_mode, settings.sound_mode, "FONTS.LBX", music_drv,
        music_io, music_irq, music_dma,
        digi_drv, digi_io, digi_irq, digi_dma);
    Disable_Debug();
    Allocate_Game_Data(0x17D4);
    Disable_Cancel();
    Load_Palette(0, -1);
    Apply_Palette();
    /* LATENT BUG: argc goes unchecked; run with no argument, argv[1] is NULL and this reads DS:0, where
       Borland's null-pointer check area holds zeros, so the intro plays as meant. */
    if (argv[1][0] == 'J' && argv[1][1] == 'E' && argv[1][2] == 'N' && argv[1][3] == 'N' &&
        argv[1][4] == 'Y') {
    } else {
        Play_Intro_Animation();
    }
    Load_Main_Menu_And_Portraits();
    Load_Terrain_Move_Costs();
    Load_Spell_Data();
    Init_Credits();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Set_Draw_To_Back_Page();
    Stop_Music();
    menu_music = Load_LBX_Entry("music", MUSIC_MAIN_MENU);
    if (settings.background_music == 1)
        Play_Music_Or_Sound(menu_music);
    Load_Palette(0, -1);
    Apply_Palette();
    Run_Main_Menu_Until_Quit();
    Save_Game(AUTOSAVE_SLOT);
    Quit_With_Memory_Report();
}

/* Empty: MAGIC.EXE's warning sound plays nothing (its warning box and the load screen's Quit call it). */
void far Play_Warning_Sound(void)
{
}

/*
 * Runs the main menu until the player quits: Continue starts SAVE9.GAM in WIZARDS.EXE, Load, New Game and
 * Hall of Fame run their screens and come back here; Quit ends the game. Rereads CONFIG.MOM first, as main did.
 */
void far Run_Main_Menu_Until_Quit(void)
{
    register int config_file;
    int quit;
    int choice; /* a MENU_ constant */
    char found[30];

    if (!Find_File("CONFIG.MOM", found))
        Quit_With_Message("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    config_file = fopen("CONFIG.MOM", "rb");
    fread(&sound_config, sizeof(sound_config), 1, config_file);
    fclose(config_file);
    quit = 0;
    screen_transition = TRANSITION_DUE;
    pending_menu_choice = MENU_NONE;
    Disable_Cancel();
    while (!quit) {
        Set_Text_Shadow_Color(0);
        Clear_Help_Regions();
        choice = Run_Main_Menu();
        Clear_Help_Regions();
        screen_transition = TRANSITION_NONE;
        switch (choice) {
        case MENU_CONTINUE:
            Stop_Music(); Start_Game_From_Save(AUTOSAVE_SLOT); settings_screen_state = SETTINGS_SCREEN_NOT_USED; break;
        case MENU_LOAD: Run_Load_Screen(); break;
        case MENU_NEW_GAME: Run_New_Game_Screens(); settings_screen_state = SETTINGS_SCREEN_NOT_USED; break;
        case MENU_QUIT: quit = 1; settings_screen_state = SETTINGS_SCREEN_NOT_USED; break;
        case MENU_HALL_OF_FAME: Run_Hall_Of_Fame_Screen(); Init_Credits(); break;
        }
    }
    Quit_With_Message("Thank you for playing Master of Magic!");
}

/*
 * Loads the main menu's pictures (MAINSCRN's title animation and background, VORTEX's five
 * buttons) and the fourteen wizard portraits, and puts MAINSCRN, WIZARDS and SPELLDAT in reserved EMM.
 */
void far Load_Main_Menu_And_Portraits(void)
{
    int i;

    Load_LBX_To_Reserved_EMM("MAINSCRN");
    main_menu_animation = Load_LBX_Entry("MAINSCRN", 0);
    continue_button = Load_LBX_Entry("VORTEX", 1);
    hall_of_fame_button = Load_LBX_Entry("VORTEX", 2);
    load_button = Load_LBX_Entry("VORTEX", 5);
    new_game_button = Load_LBX_Entry("VORTEX", 4);
    quit_button = Load_LBX_Entry("VORTEX", 3);
    main_menu_background = Load_LBX_Entry("MAINSCRN", 5);
    Load_LBX_To_Reserved_EMM("WIZARDS");
    for (i = 0; i < NUM_PORTRAITS; i++)
        wizard_portraits[i] = Load_LBX_Entry("WIZARDS", i);
    Load_LBX_To_Reserved_EMM("SPELLDAT");
}

/*
 * Shows the main menu, with Continue only when SAVE9.GAM exists and Load only when a saved game does, and
 * returns the player's choice as a MENU_ constant; a choice the load screen left in pending_menu_choice instead.
 */
int far Run_Main_Menu(void)
{
    register int input;
    register int done;
    int i; /* the save slot, 1-9; first the pending choice */
    int continue_row; /* 1 when Continue takes the place of a missing Load */
    int continue_hotkey;
    int new_game_hotkey;
    int quit_hotkey;
    int faded_in;
    int escape_hotkey;
    int hall_of_fame_hotkey;
    int load_hotkey;
    char file_name[30];
    char slot_text[30];
    char found[30];

    if (pending_menu_choice != MENU_NONE) {
        i = pending_menu_choice;
        pending_menu_choice = MENU_NONE;
        return i;
    }
    settings_screen_state = SETTINGS_SCREEN_NOT_USED;
    faded_in = 0;
    continue_save_exists = 0;
    menu_selection = MENU_NONE;
    saved_games_exist = 0;
    main_menu_frame = 0;
    done = 0;
    screen_transition = TRANSITION_DUE;
    if (screen_transition != TRANSITION_NONE) /* always true: the flag was just set */
        Fade_Out_4_Steps();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Set_Draw_To_Back_Page();
    Load_Palette(2, -1);
    Load_Settings_File();
    help_regions[0].help_entry = HELP_NONE;
    help_regions[1].help_entry = HELP_NONE;
    help_regions[2].help_entry = HELP_NONE;
    help_regions[3].help_entry = HELP_NONE;
    help_regions[4].help_entry = HELP_NONE;
    num_saved_games = 0;
    for (i = 1; i < AUTOSAVE_SLOT + 2; i++) {
        strcpy(file_name, "SAVE");
        itoa(i, slot_text, 10);
        strcat(file_name, slot_text);
        strcat(file_name, ".GAM");
        if (Find_File(file_name, found)) {
            if (i < AUTOSAVE_SLOT + 1) {
                unused_save_slots[num_saved_games] = i - 1;
                num_saved_games++;
            } else {
                continue_save_exists = 1;
            }
        } else {
            unused_save_slots[num_saved_games] = -1; /* ends the list, until a later slot is found */
        }
    }
    if (num_saved_games > 0)
        saved_games_exist = 1;
    Clear_Controls();
    continue_row = 0;
    if (saved_games_exist != 0) {
        load_control = Add_Click_Area(108, 150, 211, 161, "", -1);
        help_regions[0].help_entry = HELP_ON_LOAD_GAME;
        help_regions[0].x1 = 108;
        help_regions[0].y1 = 148;
        help_regions[0].x2 = 211;
        help_regions[0].y2 = 162;
    } else {
        load_control = NO_CONTROL;
        continue_row = 1;
    }
    if (continue_save_exists != 0) {
        continue_control = Add_Click_Area(108, continue_row * 12 + 138, 211, continue_row * 12 + 149, "", -1);
        help_regions[1].help_entry = HELP_ON_CONTINUE;
        help_regions[1].x1 = 108;
        help_regions[1].y1 = continue_row * 12 + 138;
        help_regions[1].x2 = 211;
        help_regions[1].y2 = continue_row * 12 + 149;
    } else {
        continue_control = NO_CONTROL;
    }
    new_game_control = Add_Click_Area(108, 162, 211, 173, "", -1);
    help_regions[2].help_entry = HELP_ON_NEW_GAME;
    help_regions[2].x1 = 108;
    help_regions[2].y1 = 162;
    help_regions[2].x2 = 211;
    help_regions[2].y2 = 173;
    hall_of_fame_control = Add_Click_Area(108, 174, 211, 185, "", -1);
    help_regions[3].help_entry = HELP_ON_HALL_OF_FAME;
    help_regions[3].x1 = 108;
    help_regions[3].y1 = 174;
    help_regions[3].x2 = 211;
    help_regions[3].y2 = 185;
    quit_control = Add_Click_Area(108, 186, 211, 199, "", -1);
    help_regions[4].help_entry = HELP_ON_QUIT_TO_DOS;
    help_regions[4].x1 = 108;
    help_regions[4].y1 = 186;
    help_regions[4].x2 = 211;
    help_regions[4].y2 = 199;
    if (continue_save_exists != 0)
        continue_hotkey = Add_Hotkey("C", -1);
    else
        continue_hotkey = NO_CONTROL;
    if (saved_games_exist != 0)
        load_hotkey = Add_Hotkey("L", -1);
    else
        load_hotkey = NO_CONTROL;
    new_game_hotkey = Add_Hotkey("N", -1);
    hall_of_fame_hotkey = Add_Hotkey("H", -1);
    quit_hotkey = Add_Hotkey("Q", -1);
    escape_hotkey = Add_Hotkey(HOTKEY_ESC, -1);
    Set_Mouse_Regions(1, main_menu_mouse_region);
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
    Move_Pointer_To_Control(new_game_control);
    Reset_Picture_Frame(main_menu_animation);
    menu_selection = MENU_NONE;
    Set_Redraw_Routine(Draw_Main_Menu, 2);
    Set_Help_Regions(help_regions, 5);
    Set_Input_Delay(4);
    while (done == 0) {
        Mark_Time();
        input = Get_Input();
        if (input != 0)
            done = 1;
        if (input == continue_hotkey || input == continue_control) {
            done = 1;
            menu_selection = MENU_CONTINUE;
        }
        if (input == load_hotkey || input == load_control) {
            done = 1;
            menu_selection = MENU_LOAD;
        }
        if (input == new_game_hotkey || input == new_game_control) {
            done = 1;
            menu_selection = MENU_NEW_GAME;
        }
        if (input == quit_hotkey || input == quit_control || input == escape_hotkey) {
            done = 1;
            menu_selection = MENU_QUIT;
        }
        if (input == hall_of_fame_hotkey || input == hall_of_fame_control) {
            done = 1;
            menu_selection = MENU_HALL_OF_FAME;
        }
        if (menu_selection == MENU_NONE)
            done = 0;
        if (done == 0) {
            Draw_Main_Menu();
            Draw_Controls_And_Flip();
            if (screen_transition != TRANSITION_NONE && faded_in == 0) {
                Fade_In_4_Steps();
                Copy_Shown_Page_To_Back_Page();
                faded_in = 1;
                screen_transition = TRANSITION_NONE;
            }
            Wait_Ticks_After_Mark(2);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    return menu_selection;
}

/*
 * Draws one frame of the main menu: the animated title, the background, the credits once faded in,
 * and the Continue, Load, New Game, Hall of Fame and Quit buttons, the hovered one lit (frame 0).
 */
void far Draw_Main_Menu(void)
{
    register int x = 123;
    int y = 141;
    int hovered;
    int continue_row; /* 1 when Continue takes the place of a missing Load */
    int i;
    int frame;

    hovered = Get_Hovered_Control();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    /* an animation frame draws over the ones before it, so redraw them all up to the current one */
    frame = Get_Picture_Frame(main_menu_animation);
    Set_Picture_Frame(main_menu_animation, 0);
    for (i = 0; i <= frame; i++)
        Draw_Picture(0, 0, main_menu_animation);
    Draw_Picture(0, 41, main_menu_background);
    if (screen_transition == TRANSITION_NONE)
        Draw_Credits_Frame();
    continue_row = 0;
    if (saved_games_exist != 0) {
        if (hovered == load_control)
            Reset_Picture_Frame(load_button);
        else
            Set_Picture_Frame(load_button, 1);
        Draw_Picture(x, y + 12, load_button);
    } else {
        continue_row = 1;
    }
    if (continue_save_exists != 0) {
        if (hovered == continue_control)
            Reset_Picture_Frame(continue_button);
        else
            Set_Picture_Frame(continue_button, 1);
        Draw_Picture(x, y + continue_row * 12, continue_button);
    }
    if (hovered == new_game_control)
        Reset_Picture_Frame(new_game_button);
    else
        Set_Picture_Frame(new_game_button, 1);
    Draw_Picture(x, y + 24, new_game_button);
    if (hovered == hall_of_fame_control)
        Reset_Picture_Frame(hall_of_fame_button);
    else
        Set_Picture_Frame(hall_of_fame_button, 1);
    Draw_Picture(x, y + 36, hall_of_fame_button);
    if (hovered == quit_control)
        Reset_Picture_Frame(quit_button);
    else
        Set_Picture_Frame(quit_button, 1);
    Draw_Picture(x, y + 48, quit_button);
    main_menu_frame = (main_menu_frame + 1) % 20;
}

/* Loads the movement costs of each of the 770 terrain pictures a square can show (TERRSTAT
   entry 0, 6 bytes each) into terrain_move_costs. */
void far Load_Terrain_Move_Costs(void)
{
    terrain_move_costs = Segment_To_Far_Pointer(Load_LBX_Records("TERRSTAT",
        0, 0, 770, 6));
}

/* Loads the 215 spell records (36 bytes each) of SPELLDAT.LBX entry 0 into spell_data. */
void far Load_Spell_Data(void)
{
    spell_data = Segment_To_Far_Pointer(Load_LBX_Records("SPELLDAT", 0, 0, NUM_SPELLS, sizeof(struct Spell_Data)));
}

/* Sets the main menu's help from HLPENTRY.LBX entry 25: 4 regions, most likely an older menu's Continue,
   Load, New Game and Quit, without Hall of Fame. Nothing calls it; Run_Main_Menu builds its five regions itself. */
void far Unused_Set_Main_Menu_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_MAIN_MENU, help_regions, 0, 4, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 4);
}
