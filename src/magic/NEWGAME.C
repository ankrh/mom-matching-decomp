/*
 * MAGIC.EXE's load screen and new-game screens (options, Select Wizard, picture, name, banner,
 * race, custom picks and spells), and the start of the game in WIZARDS.EXE.
 */
#include "GLOBALS.H"
struct Starting_Spells starting_spells[6];
int unmet_retort; /* retort whose requirements were not met, for pick error 3 */
int pick_error; /* message to show: 0 none, 1 picks not all made, 2 too many retorts or no picks left in a
                   rarity, 3 retort requirements, 4 Life and Death, 5 no picks left, 6 retort needs more
                   picks */
int portrait_book_variants[11]; /* for each book under the portrait, which of its realm's 3 pictures (0-2) */
int death_book_variants[11]; /* the same for the Death books row of the picks screen */
int life_book_variants[11]; /* the same for the Life books row */
int nature_book_variants[11]; /* the same for the Nature books row */
int sorcery_book_variants[11]; /* the same for the Sorcery books row */
int chaos_book_variants[11]; /* the same for the Chaos books row */
int building_worlds_picture; /* NEWGAME.LBX 53, behind "Building The Worlds..." */
int sorcery_book_slider; /* slider position in pixels; / 8 is the books asked for */
int nature_book_slider; /* slider position in pixels; / 8 is the books asked for */
int chaos_book_slider; /* slider position in pixels; / 8 is the books asked for */
int death_book_slider; /* slider position in pixels; / 8 is the books asked for */
int life_book_slider; /* slider position in pixels; / 8 is the books asked for */
int wizard_screen_mode; /* 8 Select Wizard (with Custom), 7 Select Picture for a custom wizard, 0 a preset
                           wizard once named */
char unused_M8DE4[2];
int new_game_book_pictures[15]; /* NEWGAME.LBX 24-38: 3 pictures each of Life, Sorcery, Nature, Death, Chaos books */
int land_size_setting_control;
int magic_setting_control;
int opponents_setting_control;
int difficulty_setting_control;
int new_game_controls[30];
int shown_wizard; /* preset wizard whose portrait is shown, 14 Custom (none shown) */
int new_game_pictures; /* first of 15 pictures with the next four globals and
                          unused_new_game_pictures_5_to_15: preset wizard buttons, the difficulty button,
                          the race panel, rarity headings */
int opponents_setting_button; /* NEWGAME.LBX 5; also the second of new_game_pictures's pictures */
int land_size_setting_button; /* NEWGAME.LBX 6; also the third of new_game_pictures's pictures */
int magic_setting_button; /* NEWGAME.LBX 7; also the fourth of new_game_pictures's pictures */
int unused_new_game_pictures_5_to_15[11]; /* the fifth to fifteenth of new_game_pictures's pictures;
                                             NEWGAME.LBX 13-23 on Select Wizard */
int new_game_panel; /* each new-game screen's panel picture from NEWGAME.LBX */
int retort_controls[18]; /* one per place on the picks screen; retort_screen_order gives each place's retort */
int back_button; /* LOAD.LBX 2 (Quit) on the load screen, NEWGAME.LBX 3 (Cancel) on the options screen */
int load_screen_load_button; /* LOAD.LBX 1 */
int new_game_ok_control; /* -1000 on the load screen */
int picks_left;
int selection_mark; /* LOAD.LBX 10 on the chosen save slot; NEWGAME.LBX 52 beside chosen retorts and spells */
int last_selection; /* load screen: chosen save slot, -1 none; picks screen: control under the mouse last frame */
char unused_M8E9A[2];
int spell_pick_realm; /* index into spell_books: 0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death */
int load_screen_settings_control;
int load_screen_settings_button; /* LOAD.LBX 12 */
int save_slot_box; /* LOAD.LBX 9, behind each save slot */
int starting_race; /* race of player 0's first city */
char unused_M8EA6[4];
int all_picks_made; /* 1 when no picks are left, enabling OK */
int ok_button_disabled; /* LOAD.LBX 8 or NEWGAME.LBX 43: the greyed OK button */
int save_button_disabled; /* LOAD.LBX 7 */
struct Mouse_Region new_game_mouse_region[] = {{CURSOR_HAND, 0, 0, 0, 319, 199}};
char name_cursor_colors[8] = {0x1F, 0x1E, 0x1D, 0x1C, 0x1B, 0x1A, 0x19, 0x18};
struct Preset_Wizard preset_wizards[15] = {
    {"Merlin", {5, 0, 5, 0, 0}, 7}, {"Raven", {0, 6, 5, 0, 0}, -1}, {"Sharee", {0, 0, 0, 5, 5}, 15},
    {"Lo Pan", {0, 5, 0, 0, 5}, 8}, {"Jafar", {0, 10, 0, 0, 0}, 0}, {"Oberic", {0, 0, 5, 0, 5}, 11},
    {"Rjak", {0, 0, 0, 9, 0}, 5}, {"Sss'ra", {4, 0, 0, 0, 4}, 9}, {"Tauron", {0, 0, 0, 0, 10}, 2},
    {"Freya", {0, 0, 10, 0, 0}, 3}, {"Horus", {5, 5, 0, 0, 0}, 10}, {"Ariel", {10, 0, 0, 0, 0}, 16},
    {"Tlaloc", {0, 0, 4, 5, 0}, 1}, {"Kali", {0, 5, 0, 5, 0}, 17}, {"Custom", {0, 0, 0, 0, 0}, -1}};
int unused_M2C1A[5] = {2, 3, 4, 5, 6};
char unused_M2C24[8] = {7, 0, 8, 0, 9, 0, 10, 0};
/* spell picks of each rarity by the realm's spell books - 1; 11 books reads on into the next table */
int common_spell_picks[10] = {11, 1, 2, 3, 4, 5, 6, 7, 8, 9};
int uncommon_spell_picks[10] = {10, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int rare_spell_picks[11] = {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
/* Changed in CP 1.60 (IM177): the order in which computer wizards take their starting spells, and
   the player's default picks, is changed in every realm. */
struct Starting_Spells default_starting_spells = {
    {SPELL_WAR_BEARS, SPELL_STONE_SKIN, SPELL_SPRITES, SPELL_WATER_WALKING, SPELL_GIANT_STRENGTH,
     SPELL_WEB, SPELL_EARTH_TO_MUD, SPELL_WALL_OF_STONE, SPELL_RESIST_ELEMENTS, SPELL_EARTH_LORE},
    {SPELL_COCKATRICES, SPELL_CHANGE_TERRAIN, SPELL_GORGONS},
    {SPELL_NAGAS, SPELL_PSIONIC_BLAST, SPELL_PHANTOM_WARRIORS, SPELL_FLOATING_ISLAND, SPELL_CONFUSION,
     SPELL_COUNTER_MAGIC, SPELL_WORD_OF_RECALL, SPELL_DISPEL_MAGIC_TRUE, SPELL_RESIST_MAGIC, SPELL_GUARDIAN_WIND},
    {SPELL_FLIGHT, SPELL_PHANTOM_BEAST, SPELL_STORM_GIANT},
    {SPELL_FIRE_BOLT, SPELL_FIRE_ELEMENTAL, SPELL_ELDRITCH_WEAPON, SPELL_HELL_HOUNDS, SPELL_CORRUPTION,
     SPELL_WARP_CREATURE, SPELL_SHATTER, SPELL_WALL_OF_FIRE, SPELL_DISRUPT, SPELL_WARP_WOOD},
    {SPELL_LIGHTNING_BOLT, SPELL_DOOM_BAT, SPELL_EFREET},
    {SPELL_HEROISM, SPELL_GUARDIAN_SPIRIT, SPELL_HOLY_ARMOR, SPELL_JUST_CAUSE, SPELL_HEALING,
     SPELL_HOLY_WEAPON, SPELL_STAR_FIRES, SPELL_ENDURANCE, SPELL_TRUE_LIGHT, SPELL_BLESS},
    {SPELL_RESURRECTION, SPELL_UNICORNS, SPELL_ANGEL},
    {SPELL_LIFE_DRAIN, SPELL_GHOULS, SPELL_WEAKNESS, SPELL_DARK_RITUALS, SPELL_BLACK_SLEEP,
     SPELL_DARKNESS, SPELL_TERROR, SPELL_SKELETONS, SPELL_MANA_LEAK, SPELL_CLOAK_OF_FEAR},
    {SPELL_BLACK_PRAYER, SPELL_BLACK_CHANNELS, SPELL_WRAITHS}};
/* per retort: picks needed in any realm, realms they span, then picks needed in Life, Death, Chaos, Nature, Sorcery */
int retort_requirements[18][7] = {
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 4, 0, 0},
    {0, 1, 0, 0, 0, 4, 0},
    {0, 1, 0, 0, 0, 0, 4},
    {0, 1, 0, 4, 0, 0, 0},
    {0, 1, 4, 0, 0, 0, 0},
    {1, 2, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {4, 1, 0, 0, 0, 0, 0},
    {4, 1, 0, 0, 0, 0, 0},
    {0, 3, 0, 0, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 0},
    {2, 3, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0}
};
/* retort at each place on the picks screen, three columns of six */
int retort_screen_order[18] = {0, 1, 8, 10, 17, 15, 7, 9, 6, 13, 14, 16, 2, 3, 4, 5, 11, 12};
/* Runs the new-game screens in turn (options, Select Wizard or Select Picture, Wizard's Name, custom
   picks and spells, race, banner), then builds the worlds, saves the new game as slot 8 and starts it
   in WIZARDS.EXE, not returning; returns 0 if cancelled. */
int far Run_New_Game_Screens(void)
{
    int done;
    /* 0 options, 1 Select Wizard, 2 Select Picture, 3 Wizard's Name, 4 picks, 5 spells, 6 race, 7 banner,
       99 done, -1 cancelled */
    register int screen;
    register int custom_wizard;

    land_size = LAND_MEDIUM;
    game_magic = 1;
    num_players = 1;
    game_difficulty = DIFFICULTY_EASY;
    screen = 0;
    done = 0;
    while (done == 0) {
        Clear_Help_Regions();
        switch (screen) {
        case -1:
            return 0;
        case 0:
            screen = Choose_New_Game_Options();
            break;
        case 1:
            screen = Select_Wizard();
            if (screen == 2)
                custom_wizard = 1;
            else
                custom_wizard = 0;
            break;
        case 2:
            screen = Select_Custom_Portrait();
            break;
        case 3:
            screen = Enter_Wizards_Name();
            if (custom_wizard) {
                if (screen == -1)
                    screen = 2;
                else
                    screen = 4;
            } else {
                if (screen == -1)
                    screen = 1;
                else
                    screen = 6;
            }
            break;
        case 4:
            screen = Choose_Custom_Picks();
            break;
        case 5:
            screen = Select_Starting_Spells();
            break;
        case 6:
            screen = Select_Race();
            if (screen == -1) {
                /* BUG: a custom wizard with fewer than 2 books in every realm cannot Esc from Select Race
                   back to the picks screen: Esc always goes to screen 5, and Select_Starting_Spells, with
                   no realm to show, returns 6 at once, back to Select Race. Fixed in CP 1.60 (M786FIX). */
                if (custom_wizard)
                    screen = 5;
                else
                    screen = 3;
            }
            break;
        case 7:
            screen = Select_Banner();
            break;
        case 99:
            done = -1;
            break;
        }
    }
    Build_The_Worlds();
    Init_Random_Events();
    Init_New_Game();
    Save_Game(8);
    Start_Game_From_Save(8);
}

/* Starts the game saved in slot (as in Save_Game) by running WIZARDS.EXE with "JENNY": a slot other
   than 8 is first loaded and saved again as slot 8, the save that WIZARDS.EXE resumes. */
void far Start_Game_From_Save(register int slot)
{
    Fade_Out_4_Steps();
    Stop_Music();
    Shutdown_Sound_Drivers();
    if (slot != 8) {
        Load_Game(slot);
        Save_Game(8);
    }
    Run_Game_Program(wizards_exe_name, wizards_exe_name + 12, wizards_exe_name + 12, wizards_exe_name + 11);
}

/* Runs MAGIC.EXE's load-game screen, from the main menu: lists the saves SAVE1-8.GAM; Load starts the
   chosen one in WIZARDS.EXE, Settings opens the settings screen and comes back here by way of the main
   menu, Quit or Esc goes back to the main menu. */
void far Run_Load_Screen(void)
{
    int j;
    int x;
    int y;
    int escape_hotkey;
    int input;
    int faded;
    int slot_controls[8]; /* click area of each save slot 0-7, -1000 for an empty one */
    char file_name[16];
    char slot_digits[16];
    char found_file[20];
    register int i;
    register int done;

    screen_background = Load_LBX_Entry_Into_Space("LOAD.LBX", 0, screen_space);
    back_button = Append_LBX_Entry_To_Space("LOAD.LBX", 2, screen_space);
    load_screen_load_button = Append_LBX_Entry_To_Space("LOAD.LBX", 1, screen_space);
    load_button_disabled = Append_LBX_Entry_To_Space("LOAD.LBX", 5, screen_space);
    save_button_disabled = Append_LBX_Entry_To_Space("LOAD.LBX", 7, screen_space);
    ok_button_disabled = Append_LBX_Entry_To_Space("LOAD.LBX", 8, screen_space);
    save_slot_box = Append_LBX_Entry_To_Space("LOAD.LBX", 9, screen_space);
    load_screen_settings_button = Append_LBX_Entry_To_Space("LOAD.LBX", 12, screen_space);
    selection_mark = Append_LBX_Entry_To_Space("LOAD.LBX", 10, screen_space);
    fade_in_pending = 0;
    done = 0;
    faded = 0;
    if (settings_screen_state != 3) { /* not back from the settings screen: fade out and in */
        fade_in_pending = 1;
        Fade_Out_4_Steps();
        VGA_Fill_Rectangle(0, 0, 319, 199, 0);
        Set_Draw_To_Shown_Page();
        VGA_Fill_Rectangle(0, 0, 319, 199, 0);
        Set_Draw_To_Back_Page();
        Load_Palette(1, -1);
    }
    x = 43;
    y = 171;
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    escape_hotkey = Add_Hotkey("\x1b");
    quit_control = Add_Click_Area(x, y, x + 39, y + 13, "\x1b", -1);
    load_control = Add_Click_Area(x + 40, y, x + 78, y + 13, "L", -1);
    new_game_ok_control = NO_CONTROL;
    num_saved_games = 0;
    for (i = 1; i < 9; i++) {
        strcpy(file_name, "SAVE");
        itoa(i, slot_digits, 10);
        strcat(file_name, slot_digits);
        strcat(file_name, ".GAM");
        if (Find_File(file_name, found_file)) {
            saved_game_slots[num_saved_games] = i - 1;
            num_saved_games++;
        } else {
            saved_game_slots[num_saved_games] = -1;
        }
    }
    for (i = 0; i < 8; i++)
        slot_controls[i] = NO_CONTROL;
    for (i = 0; i < num_saved_games; i++)
        slot_controls[saved_game_slots[i]] = Add_Click_Area(x, saved_game_slots[i] * 15 + 47, x + 220,
            saved_game_slots[i] * 15 + 56, wizards_exe_name + 11, -1);
    load_screen_settings_control = Add_Click_Area(172, y, 229, y + 13, wizards_exe_name + 11, -1);
    last_selection = -1;
    done = 0;
    Set_Redraw_Routine(Draw_Load_Screen, 1);
    Set_Load_Screen_Help();
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        for (i = 0; i < 8; i++) {
            if (slot_controls[i] == input) {
                for (j = 0; j < num_saved_games; j++) {
                    if (saved_game_slots[j] == i)
                        last_selection = i;
                }
            }
        }
        if (input == quit_control || input == escape_hotkey) {
            done = 1;
            Play_Warning_Sound();
        }
        if (input == load_control && last_selection >= 0) {
            Clear_Help_Regions();
            Start_Game_From_Save(last_selection);
            done = 1;
        }
        if (input == load_screen_settings_control) {
            Clear_Help_Regions();
            Run_Settings_Screen();
            pending_menu_choice = 1; /* the main menu opens this screen again */
            done = 1;
        }
        if (done == 0) {
            Draw_Load_Screen();
            Draw_Controls_And_Flip();
            if (fade_in_pending != 0 && faded == 0) {
                Copy_Shown_Page_To_Back_Page();
                Fade_In_4_Steps();
                faded = 1;
            }
            Wait_Ticks_After_Mark(2);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
}

/*
 * Draws the load-game screen (Run_Load_Screen's redraw routine): the save slots with their names, the
 * chosen one marked, the Quit, Settings and Load buttons (Load greyed until a slot is chosen),
 * the greyed OK and Save buttons, and the copyright line.
 */
void far Draw_Load_Screen(void)
{
    char chosen_colors[4] = { 0x66, 0x66, 0x66, 0x66 };
    char slot_colors[4] = { 0x60, 0x61, 0x60, 0x61 };
    int unused_y; /* set and never read */
    char copyright_colors[2];
    register int i;
    register int x;

    copyright_colors[0] = 0x22;
    copyright_colors[1] = 0x2B;
    menu_selection = Get_Pressed_Control();
    x = 43;
    unused_y = 171;
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Draw_Picture(0, 0, screen_background);
    VGA_Fill_Rectangle(42, 170, 123, 184, 0);
    VGA_Fill_Rectangle(171, 170, 271, 184, 0);
    for (i = 0; i < num_saved_games; i++) {
        Draw_Picture(x, saved_game_slots[i] * 15 + 47, save_slot_box);
        if (saved_game_slots[i] == last_selection) {
            Set_Font_Colors(3, chosen_colors);
            /* the original passes only two of the routine's four arguments */
            Set_Font_Style_Shadow_Up(3, 15);
            Draw_Picture(x, saved_game_slots[i] * 15 + 46, selection_mark);
        } else {
            Set_Font_Colors(3, slot_colors);
            Set_Font_Style_Shadow_Up(3, 15);
        }
        Draw_String(x + 10, saved_game_slots[i] * 15 + 47, save_game_names[saved_game_slots[i]]);
    }
    if (menu_selection == quit_control)
        Draw_Picture(44, 172, back_button);
    else
        Draw_Picture(43, 171, back_button);
    if (menu_selection == load_screen_settings_control)
        Draw_Picture(173, 172, load_screen_settings_button);
    else
        Draw_Picture(172, 171, load_screen_settings_button);
    if (last_selection >= 0) {
        if (menu_selection == load_control)
            Draw_Picture(84, 172, load_screen_load_button);
        else
            Draw_Picture(83, 171, load_screen_load_button);
    } else {
        Draw_Picture(83, 171, load_button_disabled);
    }
    Draw_Picture(231, 171, ok_button_disabled);
    Draw_Picture(122, 171, save_button_disabled);
    Set_Font_Colors(0, copyright_colors);
    Draw_String_Centered(160, 193, "Copyright  Simtex Software, 1995   V1.31");
}

/* The new-game options screen: the player sets difficulty, opponents, land size and magic, which
   MAGIC.SET keeps. Returns 1 on OK, to go on to Select Wizard, or -1 on Cancel. */
int far Choose_New_Game_Options(void)
{
    char found_file[30];
    int faded;
    int done; /* stays 0: the screen is left only by returning */
    register int input;
    register int settings_file;

    fade_in_pending = 1;
    if (fade_in_pending != 0) /* always true */
        Fade_Out_4_Steps();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Set_Draw_To_Back_Page();
    Load_Palette(0, -1);
    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 0, screen_space);
    new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 1, screen_space);
    new_game_ok_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 2, screen_space);
    back_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 3, screen_space);
    new_game_pictures = Append_LBX_Entry_To_Space("NEWGAME.LBX", 4, screen_space);
    opponents_setting_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 5, screen_space);
    land_size_setting_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 6, screen_space);
    magic_setting_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 7, screen_space);
    if (Find_File("MAGIC.SET", found_file) == 0 || Get_File_Size("MAGIC.SET") != 466) {
        Reset_Settings_And_Hall_Of_Fame();
    } else {
        settings_file = fopen("MAGIC.SET", "rb");
        fread(&sound_effects, 466, 1, settings_file);
        fclose(settings_file);
    }
    if (setup_difficulty < DIFFICULTY_INTRO || setup_difficulty > DIFFICULTY_IMPOSSIBLE)
        setup_difficulty = DIFFICULTY_INTRO;
    if (setup_opponents < 1 || setup_opponents > 4)
        setup_opponents = 1;
    if (setup_land_size < LAND_SMALL || setup_land_size > LAND_LARGE)
        setup_land_size = LAND_SMALL;
    if (setup_magic < MAGIC_WEAK || setup_magic > MAGIC_POWERFUL)
        setup_magic = MAGIC_WEAK;
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    new_game_ok_control = Add_Button(252, 179, wizards_exe_name + 11, new_game_ok_button, wizards_exe_name + 11, -1);
    quit_control = Add_Button(171, 179, wizards_exe_name + 11, back_button, "\x1b", -1);
    difficulty_setting_control = Add_Click_Area(250, 38, 315, 54, wizards_exe_name + 11, -1);
    opponents_setting_control = Add_Click_Area(250, 65, 315, 81, wizards_exe_name + 11, -1);
    land_size_setting_control = Add_Click_Area(250, 92, 315, 108, wizards_exe_name + 11, -1);
    magic_setting_control = Add_Click_Area(250, 119, 315, 135, wizards_exe_name + 11, -1);
    done = 0;
    faded = 0;
    Set_Redraw_Routine(Draw_New_Game_Screen, 1);
    Set_New_Game_Screen_Help();
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        if (input == quit_control) {
            Disable_Redraw_Routine();
            Clear_Help_Regions();
            return -1;
        }
        if (input == new_game_ok_control) {
            settings_file = fopen("MAGIC.SET", "wb");
            fwrite(&sound_effects, 466, 1, settings_file);
            fclose(settings_file);
            Disable_Redraw_Routine();
            Clear_Help_Regions();
            Randomize_Spell_Book_Pictures();
            land_size = setup_land_size;
            game_magic = setup_magic;
            num_players = setup_opponents + 1;
            game_difficulty = setup_difficulty;
            return 1;
        }
        if (input == difficulty_setting_control) {
            setup_difficulty++;
            if (setup_difficulty > DIFFICULTY_IMPOSSIBLE)
                setup_difficulty = DIFFICULTY_INTRO;
        }
        if (input == opponents_setting_control) {
            setup_opponents++;
            if (setup_opponents > 4)
                setup_opponents = 1;
        }
        if (input == land_size_setting_control) {
            setup_land_size++;
            if (setup_land_size > LAND_LARGE)
                setup_land_size = LAND_SMALL;
        }
        if (input == magic_setting_control) {
            setup_magic++;
            if (setup_magic > MAGIC_POWERFUL)
                setup_magic = MAGIC_WEAK;
        }
        if (done == 0) {
            Draw_New_Game_Screen();
            Draw_Controls_And_Flip();
            if (fade_in_pending != 0 && faded == 0) {
                Copy_Shown_Page_To_Back_Page();
                Fade_In_4_Steps();
                faded = 1;
            }
            Wait_Ticks_After_Mark(2);
        }
    }
}

/*
 * Draws the new-game options screen (Choose_New_Game_Options's redraw routine): a button with the shadowed
 * setting for difficulty, opponents, land size and magic, each shown pressed while clicked.
 * Changed in CP 1.60 (IM178): the difficulties read Easy, Normal, Hard, Extreme and Impossible, the
 * land sizes Tiny, Small, Fair, Large and Huge, and the magic settings 0.5x to 2.5x.
 */
void far Draw_New_Game_Screen(void)
{
    char shadow_colors[4] = { 0x1F, 0x1F, 0x1F, 0x1F };
    char text_colors[4] = { 0xBB, 0xBB, 0xBB, 0xBB };
    char difficulty_names[5][11] = { "Intro", "Easy", "Normal", "Hard", "Impossible" };
    char land_size_names[3][7] = { "Small", "Medium", "Large" };
    char magic_names[3][9] = { "Weak", "Normal", "Powerful" };
    char opponents_names[4][8] = { "One", "Two", "Three", "Four" };

    Draw_Picture(0, 0, screen_background);
    VGA_Fill_Rectangle(250, 38, 315, 54, 0);
    VGA_Fill_Rectangle(250, 65, 315, 82, 0);
    VGA_Fill_Rectangle(250, 92, 315, 107, 0);
    VGA_Fill_Rectangle(250, 119, 315, 134, 0);
    VGA_Fill_Rectangle(251, 178, 315, 193, 0);
    VGA_Fill_Rectangle(170, 178, 234, 193, 0);
    Draw_Picture(165, 0, new_game_panel);
    menu_selection = Get_Pressed_Control();
    Set_Font(3, 15);
    if (menu_selection != difficulty_setting_control) {
        Draw_Picture(251, 39, new_game_pictures);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(283, 43, difficulty_names[setup_difficulty]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(282, 42, difficulty_names[setup_difficulty]);
    } else {
        Draw_Picture(252, 40, new_game_pictures);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(284, 44, difficulty_names[setup_difficulty]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(283, 43, difficulty_names[setup_difficulty]);
    }
    if (menu_selection != opponents_setting_control) {
        Draw_Picture(251, 66, opponents_setting_button);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(283, 71, opponents_names[setup_opponents - 1]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(282, 70, opponents_names[setup_opponents - 1]);
    } else {
        Draw_Picture(252, 67, opponents_setting_button);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(284, 72, opponents_names[setup_opponents - 1]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(283, 71, opponents_names[setup_opponents - 1]);
    }
    if (menu_selection != land_size_setting_control) {
        Draw_Picture(251, 93, land_size_setting_button);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(283, 97, land_size_names[setup_land_size]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(282, 96, land_size_names[setup_land_size]);
    } else {
        Draw_Picture(252, 94, land_size_setting_button);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(284, 98, land_size_names[setup_land_size]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(283, 97, land_size_names[setup_land_size]);
    }
    if (menu_selection != magic_setting_control) {
        Draw_Picture(251, 120, magic_setting_button);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(283, 124, magic_names[setup_magic]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(282, 123, magic_names[setup_magic]);
    } else {
        Draw_Picture(252, 121, magic_setting_button);
        Set_Font_Colors(3, shadow_colors);
        Draw_String_Centered(284, 125, magic_names[setup_magic]);
        Set_Font_Colors(3, text_colors);
        Draw_String_Centered(283, 124, magic_names[setup_magic]);
    }
}

/* Chooses at random which of its realm's three pictures each spell book shows on the new-game
   screens, for the books under the portrait and each realm's row of the picks screen. */
void far Randomize_Spell_Book_Pictures(void)
{
    long unused_seed; /* worked out from the settings but never used */
    long i;
    unused_seed = (int)((setup_magic * setup_opponents) * (unsigned)(setup_difficulty * setup_land_size) * 123 + 1234);
    for (i = 0; i < 11; i++) {
        chaos_book_variants[i] = Roll_Die(3) - 1;
        sorcery_book_variants[i] = Roll_Die(3) - 1;
        nature_book_variants[i] = Roll_Die(3) - 1;
        death_book_variants[i] = Roll_Die(3) - 1;
        life_book_variants[i] = Roll_Die(3) - 1;
        portrait_book_variants[i] = Roll_Die(3) - 1;
    }
}

/* The Select Wizard screen: the player picks one of the 14 preset wizards, or Custom (not on Intro).
   Returns 3, on to Wizard's Name with that wizard set up, 2 for Custom, on to Select Picture, or 0 on
   Esc, back to the options screen.
   Changed in CP 1.60 (IM182): Custom is offered at every difficulty, the lowest too.
   Changed in CP 1.60 (M797FIX): it loads the book pictures in the game's realm order (Nature,
   Sorcery, Chaos, Life, Death). */
int far Select_Wizard(void)
{
    int faded;
    int done; /* stays 0: the screen is left only by returning */
    int input;
    int esc;
    register int i;
    register int right_column_buttons; /* 7 portraits, or 8 with Custom */

    right_column_buttons = 0;
    if (setup_difficulty < DIFFICULTY_EASY)
        right_column_buttons = 7;
    else
        right_column_buttons = 8;
    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 0, screen_space);
    for (i = 0; i < 15; i++)
        (&new_game_pictures)[i] = Append_LBX_Entry_To_Space("NEWGAME.LBX", i + 9, screen_space);
    /* BUG: right_column_buttons is 7 or 8 here, never 0, so NEWGAME.LBX 8 is never loaded and Select
       Wizard always shows NEWGAME.LBX 39, the Select Picture screen's panel. Fixed in CP 1.60. */
    if (right_column_buttons == 0)
        new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 8, screen_space);
    else
        new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 39, screen_space);
    for (i = 0; i < 15; i++)
        new_game_book_pictures[i] = Append_LBX_Entry_To_Space("NEWGAME.LBX", i + 24, screen_space);
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    done = 0;
    faded = 0;
    shown_wizard = 0;
    wizard_screen_mode = 8;
    new_game_controls[14] = NO_CONTROL;
    for (i = 0; i < 7; i++)
        new_game_controls[i] = Add_Click_Area(168, i * 22 + 26, 237, i * 22 + 42, wizards_exe_name + 11, -1);
    for (i = 0; i < right_column_buttons; i++)
        new_game_controls[i + 7] = Add_Click_Area(244, i * 22 + 26, 313, i * 22 + 42, wizards_exe_name + 11, -1);
    esc = Add_Hotkey("\x1b");
    Set_Redraw_Routine(Draw_Select_Wizard_Screen, 1);
    Set_Select_Wizard_Help(setup_difficulty < DIFFICULTY_EASY ? 0 : 1);
    Set_Input_Delay(2);
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        if (input == esc)
            return 0;
        for (i = 0; i < 14; i++) {
            if (new_game_controls[i] == input) {
                Disable_Redraw_Routine();
                Clear_Help_Regions();
                Set_Up_Preset_Wizard(i);
                return 3;
            }
        }
        if (input == new_game_controls[14]) {
            Disable_Redraw_Routine();
            Clear_Help_Regions();
            return 2;
        }
        if (done == 0) {
            Draw_Select_Wizard_Screen();
            Apply_Palette();
            Draw_Controls_And_Flip();
            if (faded == 0) {
                faded = 1;
                Copy_Shown_Page_To_Back_Page();
            }
            Wait_Ticks_After_Mark(2);
        }
    }
}

/*
 * Draws the Select Wizard screen, or with wizard_screen_mode 7 the Select Picture screen: the 14
 * portraits' name buttons (and Custom), the hovered wizard's portrait and name, and on Select
 * Wizard its retort and spell books.
 * Changed in CP 1.60 (IM182): it shows Custom at every difficulty, the lowest too.
 */
void far Draw_Select_Wizard_Screen(void)
{
    int right_column_buttons; /* 7 portraits, or 8 with Custom */
    char shadow_colors[8] = { 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x00 };
    char text_colors[8] = { 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB };
    char retort_colors[2] = { 0xB7, 0xB2 };
    char retort_text[30];
    register int i;
    register int pressed_control;

    pressed_control = Get_Pressed_Control();
    if (Get_Hovered_Control())
        shown_wizard = Get_Hovered_Control() - 1;
    Draw_Picture(0, 0, screen_background);
    Draw_Picture(165, 17, new_game_panel);
    Set_Font_Style_Shadow_Down(5, 5);
    if (wizard_screen_mode == 8)
        Draw_String_Centered(242, 1, "Select Wizard");
    else
        Draw_String_Centered(242, 1, "Select Picture");
    VGA_Fill_Rectangle(168, 27, 237, 42, 0);
    VGA_Fill_Rectangle(168, 48, 237, 64, 0);
    VGA_Fill_Rectangle(168, 70, 237, 86, 0);
    VGA_Fill_Rectangle(168, 92, 237, 108, 0);
    VGA_Fill_Rectangle(168, 114, 237, 130, 0);
    VGA_Fill_Rectangle(168, 136, 237, 152, 0);
    VGA_Fill_Rectangle(168, 158, 237, 174, 0);
    VGA_Fill_Rectangle(244, 26, 313, 42, 0);
    VGA_Fill_Rectangle(244, 48, 313, 64, 0);
    VGA_Fill_Rectangle(244, 70, 313, 86, 0);
    VGA_Fill_Rectangle(244, 92, 313, 108, 0);
    VGA_Fill_Rectangle(244, 114, 313, 130, 0);
    VGA_Fill_Rectangle(244, 136, 313, 152, 0);
    VGA_Fill_Rectangle(244, 158, 313, 174, 0);
    if (wizard_screen_mode == 8 && setup_difficulty > DIFFICULTY_INTRO)
        VGA_Fill_Rectangle(244, 180, 313, 196, 0);
    if (shown_wizard < 14)
        Draw_Picture(24, 10, wizard_portraits[shown_wizard]);
    Set_Font(3, 15);
    for (i = 0; i < 7; i++) {
        if (new_game_controls[i] != pressed_control) {
            Draw_Picture(169, i * 22 + 27, (&new_game_pictures)[i]);
            Set_Font_Colors(3, shadow_colors);
            Draw_String_Centered(203, i * 22 + 31, preset_wizards[i].name);
            Set_Font_Colors(3, text_colors);
            Draw_String_Centered(202, i * 22 + 30, preset_wizards[i].name);
        } else {
            Draw_Picture(170, i * 22 + 28, (&new_game_pictures)[i]);
            Set_Font_Colors(3, shadow_colors);
            Draw_String_Centered(204, i * 22 + 32, preset_wizards[i].name);
            Set_Font_Colors(3, text_colors);
            Draw_String_Centered(203, i * 22 + 31, preset_wizards[i].name);
        }
    }
    right_column_buttons = wizard_screen_mode;
    if (setup_difficulty < DIFFICULTY_EASY)
        right_column_buttons = 7;
    for (i = 0; i < right_column_buttons; i++) {
        if (new_game_controls[i + 7] != pressed_control) {
            Draw_Picture(245, i * 22 + 27, (&new_game_pictures)[i + 7]);
            Set_Font_Colors(3, shadow_colors);
            Draw_String_Centered(279, i * 22 + 31, preset_wizards[i + 7].name);
            Set_Font_Colors(3, text_colors);
            Draw_String_Centered(278, i * 22 + 30, preset_wizards[i + 7].name);
        } else {
            Draw_Picture(246, i * 22 + 28, (&new_game_pictures)[i + 7]);
            Set_Font_Colors(3, shadow_colors);
            Draw_String_Centered(280, i * 22 + 32, preset_wizards[i + 7].name);
            Set_Font_Colors(3, text_colors);
            Draw_String_Centered(279, i * 22 + 31, preset_wizards[i + 7].name);
        }
    }
    if (preset_wizards[shown_wizard].retort != -1 && wizard_screen_mode == 8 && shown_wizard < 14) {
        Set_Font(0, 15);
        Set_Font_Colors(0, text_colors);
        strcpy(retort_text, magic_exe_retort_names[preset_wizards[shown_wizard].retort]);
        strcat(retort_text, ".");
        Draw_String(13, 181, retort_text);
        Set_Font_Colors(0, retort_colors);
        Draw_String(12, 180, retort_text);
    }
    if (wizard_screen_mode == 8)
        Draw_Preset_Spell_Books(shown_wizard);
    if (shown_wizard < 14) {
        Set_Font(4, 15);
        Set_Font_Colors(4, shadow_colors);
        Draw_String_Centered(78, 120, preset_wizards[shown_wizard].name);
        Draw_String_Centered(77, 120, preset_wizards[shown_wizard].name);
        Set_Font_Colors(4, text_colors);
        Draw_String_Centered(77, 119, preset_wizards[shown_wizard].name);
    }
}

/* The Select Picture screen for a Custom wizard: the player picks one of the 14 portraits, which
   also gives player 0 that wizard's name. Returns 3, on to Wizard's Name, or 1 on Esc, back to Select Wizard. */
int far Select_Custom_Portrait(void)
{
    int input;
    int i;
    int esc;
    register int done;
    register int faded;

    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 0, screen_space);
    for (i = 0; i < 15; i++)
        (&new_game_pictures)[i] = Append_LBX_Entry_To_Space("NEWGAME.LBX", i + 9, screen_space);
    new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 39, screen_space);
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    done = 0;
    faded = 0;
    shown_wizard = 0;
    wizard_screen_mode = 7;
    for (i = 0; i < 7; i++)
        new_game_controls[i] = Add_Click_Area(168, i * 22 + 26, 237, i * 22 + 42, wizards_exe_name + 11, -1);
    for (i = 0; i < 7; i++)
        new_game_controls[i + 7] = Add_Click_Area(244, i * 22 + 26, 313, i * 22 + 42, wizards_exe_name + 11, -1);
    esc = Add_Hotkey("\x1b");
    Set_Redraw_Routine(Draw_Select_Wizard_Screen, 1);
    Set_Select_Picture_Help();
    Set_Input_Delay(2);
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        if (input == esc)
            return 1;
        for (i = 0; i < 14; i++) {
            if (new_game_controls[i] == input) {
                Disable_Redraw_Routine();
                Clear_Help_Regions();
                wizard_records[0].portrait = i;
                strcpy(wizard_records[0].name, preset_wizards[i].name);
                done = 1;
            }
        }
        if (done == 0) {
            Draw_Select_Wizard_Screen();
            Apply_Palette();
            Draw_Controls_And_Flip();
            if (faded == 0) {
                faded = 1;
                Copy_Shown_Page_To_Back_Page();
            }
            Wait_Ticks_After_Mark(2);
        }
    }
    return 3;
}

/* The Wizard's Name screen: lets the player type player 0's name (up to 10 letters; left empty, the
   name stays as it was). Returns -1 if left with Esc, to go back a screen, else 0. */
int far Enter_Wizards_Name(void)
{
    int edit_result;
    char name[16];

    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 0, screen_space);
    new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 40, screen_space);
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    Set_Redraw_Routine(Draw_Wizards_Name_Screen, 1);
    Draw_Wizards_Name_Screen();
    Apply_Palette();
    Draw_Controls_And_Flip();
    Set_Font(3, 8, 8);
    strcpy(name, wizard_records[0].name);
    edit_result = Edit_Text(195, 36, 80, name, 10, 0, 0, 1, name_cursor_colors, -1);
    Trim_String(name);
    if (strlen(name) < 1)
        strcpy(name, wizard_records[0].name);
    strcpy(wizard_records[0].name, name);
    Disable_Redraw_Routine();
    if (edit_result == -1)
        return -1;
    else
        return 0;
}

/*
 * Draws the Wizard's Name screen (Enter_Wizards_Name's redraw routine): player 0's portrait and name and,
 * for a preset wizard rather than a Custom one, its spell books and retorts (setting wizard_screen_mode to 0).
 */
void far Draw_Wizards_Name_Screen(void)
{
    char shadow_colors[8] = { 0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x00 };
    char text_colors[8] = { 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb };

    Draw_Picture(0, 0, screen_background);
    Draw_Picture(181, 17, new_game_panel);
    Set_Font_Style_Shadow_Down(5, 5);
    Draw_String_Centered(242, 1, "Wizard's Name");
    Draw_Picture(24, 10, wizard_portraits[wizard_records[0].portrait]);
    Set_Font(4, 15);
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(78, 120, wizard_records[0].name);
    Draw_String_Centered(77, 120, wizard_records[0].name);
    Set_Font_Colors(4, text_colors);
    Draw_String_Centered(77, 119, wizard_records[0].name);
    if (wizard_screen_mode != 7) {
        wizard_screen_mode = 0;
        Draw_Preset_Spell_Books(wizard_records[0].portrait);
        Draw_Retort_List();
    }
}

/* The Select Banner screen: the player picks player 0's banner. Returns 99, the new-game screens
   done, or 6 on Esc, back to Select Race.
   Changed in CP 1.60 (M797FIX): it loads the book pictures in the game's realm order (Nature,
   Sorcery, Chaos, Life, Death). */
int far Select_Banner(void)
{
    int faded;
    int input;
    char unused_colors[8] = { 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb };
    int esc;
    register int i;
    register int done;

    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 0, screen_space);
    new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 46, screen_space);
    for (i = 0; i < 15; i++)
        new_game_book_pictures[i] = Append_LBX_Entry_To_Space("NEWGAME.LBX", i + 24, screen_space);
    building_worlds_picture = Append_LBX_Entry_To_Space("NEWGAME.LBX", 53, screen_space);
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    done = 0;
    faded = 0;
    new_game_controls[0] = Add_Click_Area(175, 21, 313, 55, wizards_exe_name + 11, -1);
    new_game_controls[1] = Add_Click_Area(175, 56, 313, 93, wizards_exe_name + 11, -1);
    new_game_controls[2] = Add_Click_Area(175, 94, 313, 128, wizards_exe_name + 11, -1);
    new_game_controls[3] = Add_Click_Area(175, 129, 313, 162, wizards_exe_name + 11, -1);
    new_game_controls[4] = Add_Click_Area(175, 163, 313, 199, wizards_exe_name + 11, -1);
    esc = Add_Hotkey("\x1b");
    Set_Redraw_Routine(Draw_Select_Banner_Screen, 1);
    Set_Select_Banner_Help();
    while (done == 0) {
        Mark_Time();
        input = Get_Input();
        if (input == esc)
            return 6;
        for (i = 0; i < 5; i++) {
            if (new_game_controls[i] == input) {
                /* the panel's banners from the top: green, blue, red, purple, yellow;
                   banners: 0 blue, 1 green, 2 purple, 3 red, 4 yellow */
                switch (i) {
                case 0:
                    wizard_records[0].banner = 1;
                    break;
                case 1:
                    wizard_records[0].banner = 0;
                    break;
                case 2:
                    wizard_records[0].banner = 3;
                    break;
                case 3:
                    wizard_records[0].banner = 2;
                    break;
                case 4:
                    wizard_records[0].banner = 4;
                    break;
                }
                done = 1;
            }
        }
        if (done == 0) {
            Draw_Select_Banner_Screen();
            Apply_Palette();
            Draw_Controls_And_Flip();
            if (faded == 0) {
                faded = 1;
                Copy_Shown_Page_To_Back_Page();
            }
            Wait_Ticks_After_Mark(2);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    return 99;
}

/*
 * Draws the Select Banner screen (Select_Banner's redraw routine): player 0's portrait, name, spell
 * books (Life, Sorcery, Nature, Death, Chaos in turn) and retorts beside the banner panel.
 * Changed in CP 1.60 (M797FIX): it draws the wizard's books with Draw_Preset_Spell_Books, in the
 * game's realm order.
 */
void far Draw_Select_Banner_Screen(void)
{
    char shadow_colors[5] = { 0x1f, 0x1f, 0x1f, 0x1f, 0x1f };
    char text_colors[5] = { 0xbb, 0xbb, 0xbb, 0xbb, 0xbb };
    register int i, x;

    Draw_Picture(0, 0, screen_background);
    Draw_Picture(158, 0, new_game_panel);
    Set_Font_Style_Shadow_Down(5, 5);
    Draw_String_Centered(242, 1, "Select Banner");
    Draw_Picture(24, 10, wizard_portraits[wizard_records[0].portrait]);
    Set_Font(4, 15);
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(78, 120, wizard_records[0].name);
    Draw_String_Centered(77, 120, wizard_records[0].name);
    Set_Font_Colors(4, text_colors);
    Draw_String_Centered(77, 119, wizard_records[0].name);
    /* new_game_book_pictures holds 3 pictures each of Life, Sorcery, Nature, Death, Chaos */
    x = 36;
    for (i = 0; i < wizard_records[0].spell_books[REALM_LIFE]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i]]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_SORCERY]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 3]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_NATURE]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 6]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_DEATH]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 9]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_CHAOS]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 12]);
        x += 8;
    }
    Draw_Retort_List();
}

/* The Select Race screen: the player picks starting_race, an Arcanian race or, with the Myrran
   retort, a Myrran one, whose name then blinks. Returns 7, on to Select Banner, or -1 on Esc, back to
   the spells screen for a custom wizard or to Wizard's Name for a preset one.
   Changed in CP 1.60 (M797FIX): it loads the book pictures in the game's realm order (Nature,
   Sorcery, Chaos, Life, Death). */
int far Select_Race(void)
{
    int arcanian_races[9] = { 0, 5, 6, 7, 8, 9, 10, 11, 12 };
    int faded;
    int done;
    int input;
    int myrran_races[5] = { 1, 2, 3, 4, 13 };
    char unused_colors[8] = { 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb };
    char hovered_colors[2] = { 0x14, 0xb0 };
    char race_colors[2] = { 0x19, 0x32 };
    char race_shadow_colors[2] = { 0x02, 0x02 };
    signed char *retorts; /* player 0's 18 retort flags, from alchemy on, in magic_exe_retort_names' order */
    int esc;
    register int i, j;

    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 0, screen_space);
    new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 54, screen_space);
    new_game_pictures = Append_LBX_Entry_To_Space("NEWGAME.LBX", 55, screen_space);
    warning_box_picture = Append_LBX_Entry_To_Space("NEWGAME.LBX", 44, screen_space);
    warning_bottom_picture = Append_LBX_Entry_To_Space("NEWGAME.LBX", 45, screen_space);
    for (i = 0; i < 15; i++)
        new_game_book_pictures[i] = Append_LBX_Entry_To_Space("NEWGAME.LBX", i + 24, screen_space);
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    done = 0;
    faded = 0;
    retorts = &wizard_records[0].alchemy;
    for (i = 0; i < 9; i++)
        new_game_controls[i] = Add_Click_Area(211, i * 10 + 38, 270, i * 10 + 45, wizards_exe_name + 11, -1);
    for (i = 0; i < 5; i++)
        new_game_controls[i + 9] = Add_Click_Area(211, i * 10 + 147, 270, i * 10 + 154, wizards_exe_name + 11, -1);
    esc = Add_Hotkey("\x1b");
    Set_Redraw_Routine(Draw_Select_Race_Screen, 1);
    Set_Select_Race_Help();
    while (done == 0) {
        Mark_Time();
        input = Get_Input();
        if (input == esc)
            return -1;
        for (i = 0; i < 9; i++) {
            if (new_game_controls[i] == input) {
                starting_race = arcanian_races[i];
                done = 1;
            }
        }
        for (i = 9; i < 14; i++) {
            if (retorts[9] == 1) { /* Myrran */
                if (new_game_controls[i] == input) {
                    starting_race = myrran_races[i - 9];
                    done = 1;
                }
            } else if (new_game_controls[i] == input) {
                Disable_Redraw_Routine();
                Clear_Help_Regions();
                Show_Warning("You can not select a Myrran race unless you have the Myrran special.");
                Set_Redraw_Routine(Draw_Select_Race_Screen, 1);
                Set_Help_Regions(help_regions, 14);
            }
        }
        if (done == 0) {
            Draw_Select_Race_Screen();
            Apply_Palette();
            Draw_Controls_And_Flip();
            if (faded == 0) {
                faded = 1;
                Copy_Shown_Page_To_Back_Page();
            }
            Wait_Ticks_After_Mark(2);
        }
    }
    /* blink the chosen race's name for four frames (a Myrran one in the opposite colours first) */
    for (i = 0; i < 4; i++) {
        Mark_Time();
        for (j = 0; j < 9; j++) {
            if (arcanian_races[j] == starting_race) {
                Set_Font_Colors(2, race_shadow_colors);
                Draw_String(221, j * 10 + 39, magic_exe_race_types[arcanian_races[j]].name);
                if (i == 0 || i == 2)
                    Set_Font_Colors(2, race_colors);
                else
                    Set_Font_Colors(2, hovered_colors);
                Draw_String(220, j * 10 + 38, magic_exe_race_types[arcanian_races[j]].name);
                j = 9; /* ends the loop; a break would not compile the same */
            }
        }
        for (j = 9; j < 14; j++) {
            if (myrran_races[j - 9] == starting_race) {
                Set_Font_Colors(2, race_shadow_colors);
                Draw_String(221, (j - 9) * 10 + 148, magic_exe_race_types[myrran_races[j - 9]].name);
                if (i == 0 || i == 2)
                    Set_Font_Colors(2, hovered_colors);
                else
                    Set_Font_Colors(2, race_colors);
                Draw_String(220, (j - 9) * 10 + 147, magic_exe_race_types[myrran_races[j - 9]].name);
                j = 14; /* ends the loop, likewise */
            }
        }
        Apply_Palette();
        Draw_Controls_And_Flip();
        if (faded == 0) {
            faded = 1;
            Copy_Shown_Page_To_Back_Page();
        }
        Wait_Ticks_After_Mark(1);
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    return 7;
}

/*
 * Draws the Select Race screen (Select_Race's redraw routine): player 0's portrait, name, spell
 * books and retorts, and the Arcanian and Myrran race names, the Myrran ones greyed without the
 * Myrran retort.
 * Changed in CP 1.60 (M797FIX): it draws the wizard's books with Draw_Preset_Spell_Books, in the
 * game's realm order.
 */
void far Draw_Select_Race_Screen(void)
{
    int arcanian_races[9] = { 0, 5, 6, 7, 8, 9, 10, 11, 12 };
    int x;
    int hovered_control;
    int myrran_races[5] = { 1, 2, 3, 4, 13 };
    char shadow_colors[5] = { 0x1f, 0x1f, 0x1f, 0x1f, 0x1f };
    char text_colors[5] = { 0xbb, 0xbb, 0xbb, 0xbb, 0xbb };
    char heading_colors[5] = { 0xb4, 0xb4, 0xb4, 0xb4, 0xb4 };
    char hovered_colors[2] = { 0x14, 0xb0 };
    char race_colors[2] = { 0x19, 0x32 };
    char disabled_colors[2] = { 0x19, 0x16 };
    char race_shadow_colors[2] = { 0x02, 0x02 };
    signed char *retorts; /* player 0's 18 retort flags, from alchemy on, in magic_exe_retort_names' order */
    register int i, j;

    Draw_Picture(0, 0, screen_background);
    Draw_Picture(164, 18, new_game_panel);
    Draw_Picture(208, 34, new_game_pictures);
    Set_Font_Style_Shadow_Down(5, 5);
    Draw_String_Centered(242, 1, "Select Race");
    Draw_Picture(24, 10, wizard_portraits[wizard_records[0].portrait]);
    Set_Font(4, 15);
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(78, 120, wizard_records[0].name);
    Draw_String_Centered(77, 120, wizard_records[0].name);
    Set_Font_Colors(4, text_colors);
    Draw_String_Centered(77, 119, wizard_records[0].name);
    hovered_control = Get_Hovered_Control();
    retorts = &wizard_records[0].alchemy;
    /* new_game_book_pictures holds 3 pictures each of Life, Sorcery, Nature, Death, Chaos */
    x = 36;
    for (i = 0; i < wizard_records[0].spell_books[REALM_LIFE]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i]]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_SORCERY]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 3]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_NATURE]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 6]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_DEATH]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 9]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_CHAOS]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 12]);
        x += 8;
    }
    Draw_Retort_List();
    Set_Font_Colors(3, heading_colors);
    Set_Font_Style_Shadow_Down(3, 15);
    Draw_String(198, 25, "Arcanian Races:");
    for (j = 0; j < 9; j++) {
        Set_Font_Colors(2, race_shadow_colors);
        Draw_String(221, j * 10 + 39, magic_exe_race_types[arcanian_races[j]].name);
        if (new_game_controls[j] == hovered_control)
            Set_Font_Colors(2, hovered_colors);
        else
            Set_Font_Colors(2, race_colors);
        Draw_String(220, j * 10 + 38, magic_exe_race_types[arcanian_races[j]].name);
    }
    Set_Font_Colors(3, heading_colors);
    Set_Font_Style_Shadow_Down(3, 15);
    Draw_String(202, 134, "Myrran Races:");
    for (j = 0; j < 5; j++) {
        Set_Font_Colors(2, race_shadow_colors);
        Draw_String(221, j * 10 + 148, magic_exe_race_types[myrran_races[j]].name);
        if (retorts[9] == 1) { /* Myrran */
            if (new_game_controls[j + 9] == hovered_control)
                Set_Font_Colors(2, hovered_colors);
            else
                Set_Font_Colors(2, race_colors);
        } else {
            Set_Font_Colors(2, disabled_colors);
        }
        Draw_String(220, j * 10 + 147, magic_exe_race_types[myrran_races[j]].name);
    }
}

/*
 * Draws player 0's retorts as a shadowed list under the portrait, "A, B and C.", starting two
 * pixels higher when there are more than five.
 */
void far Draw_Retort_List(void)
{
    char shadow_colors[4] = { 0xBB, 0xBB, 0xBB, 0xBB };
    char text_colors[2] = { 0xB7, 0xB2 };
    signed char *retorts; /* player 0's 18 retort flags, from alchemy on, in magic_exe_retort_names' order */
    int unused;
    int listed;
    int y;
    char text[126];
    int unused_list[6] = { -1, -1, -1, -1, -1, -1 };
    register int i, num_retorts;

    unused = 0;
    listed = 0;
    text[0] = 0;
    retorts = &wizard_records[0].alchemy;
    num_retorts = 0;
    for (i = 0; i < 18; i++)
        if (retorts[i] == 1)
            num_retorts++;
    strcpy(text, wizards_exe_name + 11); /* the empty string */
    listed = 0;
    for (i = 0; i < 18; i++) {
        if (retorts[i] == 1) {
            Add_List_Separator(&listed, num_retorts, text);
            strcat(text, magic_exe_retort_names[i]);
        }
    }
    if (num_retorts > 0)
        strcat(text, ".");
    if (num_retorts > 5)
        y = 178;
    else
        y = 180;
    Set_Font(0, 15);
    Set_Font_Colors(0, shadow_colors);
    Set_Font_Line_Spacing(1);
    Draw_Wrapped_Text(13, y + 1, 138, text, 0);
    Set_Font_Colors(0, text_colors);
    Set_Font_Line_Spacing(1);
    Draw_Wrapped_Text(12, y, 138, text, 0);
}

/*
 * Draws a preset wizard's spell books under the portrait: those of its first realm, then those
 * of its second (no preset has more than two). preset is the wizard's index in preset_wizards
 * (also its portrait); 14, Custom, has no books and draws none.
 * Changed in CP 1.60 (M797FIX): it draws the books in the game's realm order (Nature, Sorcery,
 * Chaos, Life, Death), centred at x 80, instead of from x 36.
 */
void far Draw_Preset_Spell_Books(int preset)
{
    int first_realm_pictures, second_realm_pictures, *spell_books, first_realm_books, second_realm_books,
        unused_first_realm, unused_second_realm;
    register int i, x;
    /* new_game_book_pictures holds 3 pictures of each realm in the order of Preset_Wizard's spell_books */
    first_realm_pictures = -1;
    second_realm_pictures = -1;
    first_realm_books = 0;
    second_realm_books = 0;
    x = 36;
    unused_first_realm = REALM_NONE;
    unused_second_realm = REALM_NONE;
    spell_books = preset_wizards[preset].spell_books;
    for (i = 0; i < 5; i++) {
        if (spell_books[i] > 0) {
            if (first_realm_pictures == -1) {
                first_realm_pictures = i * 3;
                first_realm_books += spell_books[i];
                unused_first_realm = i;
            } else {
                second_realm_pictures = i * 3;
                second_realm_books += spell_books[i];
                unused_second_realm = i;
            }
        }
    }
    if (first_realm_pictures != -1) {
        for (i = 0; i < first_realm_books; i++) {
            Draw_Picture(x, 135, new_game_book_pictures[first_realm_pictures + portrait_book_variants[i]]);
            x += 8;
        }
    }
    if (second_realm_pictures != -1) {
        for (i = 0; i < second_realm_books; i++) {
            Draw_Picture(x, 135, new_game_book_pictures[second_realm_pictures + portrait_book_variants[i]]);
            x += 8;
        }
    }
}

/* The custom wizard's picks screen: the player spends 11 picks on spell books (with the sliders) and
   retorts, warned of picks not allowed. Returns 5, on to the spells screen, or 3 on Esc, back to Wizard's Name.
   Changed in CP 1.60 (M797FIX): its rows of books follow the game's realm order (Nature, Sorcery,
   Chaos, Life, Death). */
int far Choose_Custom_Picks(void)
{
    char text[150];
    char realm_names[5][10] = { "Life", "Death", "Chaos", "Nature", "Sorcery" }; /* retort_requirements' order */
    int faded;
    int done; /* also a scratch flag while a retort is picked */
    int input;
    int num_retorts;
    int *requirements; /* retort_requirements as one row of 18 * 7 */
    int realms_listed;
    signed char *retorts; /* player 0's 18 retort flags, from alchemy on, in magic_exe_retort_names' order */
    char number_text[6];
    int two_pick_retorts[5] = { 1, 2, 8, 9, 15 }; /* screen places of the retorts costing 2 picks */
    int esc;
    register int i, j;

    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 41, screen_space);
    new_game_ok_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 42, screen_space);
    ok_button_disabled = Append_LBX_Entry_To_Space("NEWGAME.LBX", 43, screen_space);
    for (i = 0; i < 15; i++)
        new_game_book_pictures[i] = Append_LBX_Entry_To_Space("NEWGAME.LBX", i + 24, screen_space);
    warning_box_picture = Append_LBX_Entry_To_Space("NEWGAME.LBX", 44, screen_space);
    warning_bottom_picture = Append_LBX_Entry_To_Space("NEWGAME.LBX", 45, screen_space);
    selection_mark = Append_LBX_Entry_To_Space("NEWGAME.LBX", 52, screen_space);
    Set_Mouse_Regions(1, new_game_mouse_region);
    Clear_Controls();
    Disable_Cancel();
    retorts = &wizard_records[0].alchemy;
    done = 0;
    faded = 0;
    shown_wizard = 0;
    picks_left = 11;
    all_picks_made = 0;
    new_game_ok_control = Add_Click_Area(251, 181, 282, 196, wizards_exe_name + 11, -1);
    life_book_slider = 0;
    death_book_slider = 0;
    chaos_book_slider = 0;
    nature_book_slider = 0;
    sorcery_book_slider = 0;
    pick_error = 0;
    last_selection = 0;
    requirements = retort_requirements[0];
    for (i = 0; i < 18; i++)
        retorts[i] = 0;
    /* Add_Slider_Control is void; the cast reads the control index it leaves in AX (the bytes need it) */
    new_game_controls[0] = ((t_1E2E5)Add_Slider_Control)(190, 47, 0, 96, 0, 95, 96, 22, &life_book_slider,
        wizards_exe_name + 11, -1);
    new_game_controls[1] = ((t_1E2E5)Add_Slider_Control)(190, 73, 0, 96, 0, 95, 96, 22, &death_book_slider,
        wizards_exe_name + 11, -1);
    new_game_controls[2] = ((t_1E2E5)Add_Slider_Control)(190, 99, 0, 96, 0, 95, 96, 22, &chaos_book_slider,
        wizards_exe_name + 11, -1);
    new_game_controls[3] = ((t_1E2E5)Add_Slider_Control)(190, 125, 0, 96, 0, 95, 96, 22,
        &nature_book_slider, wizards_exe_name + 11, -1);
    new_game_controls[4] = ((t_1E2E5)Add_Slider_Control)(190, 151, 0, 96, 0, 95, 96, 22,
        &sorcery_book_slider, wizards_exe_name + 11, -1);
    for (i = 0; i < 6; i++) {
        retort_controls[i] = Add_Click_Area(164, i * 7 + 5, 202, i * 7 + 10, wizards_exe_name + 11, -1);
        retort_controls[i + 6] = Add_Click_Area(203, i * 7 + 5, 252, i * 7 + 10, wizards_exe_name + 11, -1);
        retort_controls[i + 12] = Add_Click_Area(253, i * 7 + 5, 319, i * 7 + 10, wizards_exe_name + 11, -1);
    }
    esc = Add_Hotkey("\x1b");
    wizard_records[0].spell_books[REALM_NATURE] = 0;
    wizard_records[0].spell_books[REALM_SORCERY] = 0;
    wizard_records[0].spell_books[REALM_CHAOS] = 0;
    wizard_records[0].spell_books[REALM_LIFE] = 0;
    wizard_records[0].spell_books[REALM_DEATH] = 0;
    Set_Redraw_Routine(Draw_Custom_Picks_Screen, 1);
    Set_Custom_Picks_Help();
    while (done == 0) {
        input = Get_Input();
        Mark_Time();
        if (input == esc)
            return 3;
        if (input == new_game_ok_control && all_picks_made != 0)
            done = 1;
        num_retorts = 0;
        for (i = 0; i < 18; i++)
            if (retorts[i] == 1)
                num_retorts++;
        /* the Life slider with Death books, or the Death slider with Life books */
        if ((input == new_game_controls[0] && wizard_records[0].spell_books[REALM_DEATH] != 0)
            || (input == new_game_controls[1] && wizard_records[0].spell_books[REALM_LIFE] != 0))
            pick_error = 4;
        if (pick_error > 0) {
            switch (pick_error) {
            case 1:
                strcpy(text, "You need to make all your picks before you can continue");
                break;
            case 2:
                strcpy(text, "You may not select more than 6 special abilities");
                break;
            case 3:
                strcpy(text, "To select ");
                strcat(text, magic_exe_retort_names[unmet_retort]);
                strcat(text, " you need:   ");
                if (retort_requirements[unmet_retort][1] == 1 && retort_requirements[unmet_retort][0] == 0) {
                    /* picks in one given realm: a Mastery, Infernal or Divine Power */
                    for (i = 0; i < 5; i++) {
                        if (requirements[unmet_retort * 7 + i + 2] > 0) {
                            itoa(requirements[unmet_retort * 7 + i + 2], number_text, 10);
                            strcat(text, number_text);
                            strcat(text, " picks in ");
                            strcat(text, realm_names[i]);
                            strcat(text, " Magic");
                        }
                    }
                } else if (retort_requirements[unmet_retort][0] > 0) {
                    /* picks in any realms */
                    itoa(requirements[unmet_retort * 7], number_text, 10);
                    strcat(text, number_text);
                    strcat(text, " pick");
                    if (requirements[unmet_retort * 7] > 1)
                        strcat(text, "s in any ");
                    else
                        strcat(text, " in any ");
                    if (requirements[unmet_retort * 7 + 1] > 1) {
                        itoa(requirements[unmet_retort * 7 + 1], number_text, 10);
                        strcat(text, number_text);
                        strcat(text, " Realms of Magic");
                    } else
                        strcat(text, "Realm of Magic");
                } else {
                    /* picks in each of several given realms: Node Mastery */
                    realms_listed = 0;
                    for (j = 0; j < 5; j++) {
                        if (requirements[unmet_retort * 7 + j + 2] > 0) {
                            if (realms_listed > 0)
                                strcat(text, ", ");
                            itoa(requirements[unmet_retort * 7 + j + 2], number_text, 10);
                            strcat(text, number_text);
                            strcat(text, " pick in ");
                            strcat(text, realm_names[j]);
                            strcat(text, " Magic");
                            realms_listed++;
                        }
                    }
                }
                break;
            case 4:
                strcpy(text, "You can not select both Life and Death magic");
                break;
            case 5:
                strcpy(text, "You have already made all your picks");
                break;
            case 6:
                strcpy(text, "You don't have enough picks left to make this selection. You need 2 picks");
                break;
            default:
                break;
            }
            Disable_Redraw_Routine();
            Clear_Help_Regions();
            Show_Warning(text);
            Set_Redraw_Routine(Draw_Custom_Picks_Screen, 1);
            Set_Help_Regions(help_regions, 25);
            pick_error = 0;
        }
        for (i = 0; i < 18; i++) {
            if (retort_controls[i] == input) {
                if (retorts[retort_screen_order[i]] == 1) {
                    retorts[retort_screen_order[i]] = 0;
                } else if (picks_left > 0) {
                    if (num_retorts > 5) {
                        pick_error = 2;
                    } else {
                        done = 0; /* here: 1 once the retort's cost is dealt with */
                        for (j = 0; j < 5; j++) {
                            if (two_pick_retorts[j] == i) {
                                if (picks_left < 2)
                                    pick_error = 6;
                                else
                                    retorts[retort_screen_order[i]] = 1;
                                done = 1;
                            }
                        }
                        if (done == 0 && i == 7) { /* Myrran, costing 3 */
                            /* BUG: with 1 or 2 picks left the warning (pick_error 6) says Myrran
                               needs 2 picks, though it costs 3. Fixed in CP 1.60. */
                            if (picks_left < 3)
                                pick_error = 6;
                            else
                                retorts[9] = 1;
                            done = 1;
                        }
                        if (done == 0)
                            retorts[retort_screen_order[i]] = 1;
                        done = 0;
                    }
                } else
                    pick_error = 5;
            }
        }
        if (done == 0) {
            Draw_Custom_Picks_Screen();
            Apply_Palette();
            Draw_Controls_And_Flip();
            if (faded == 0) {
                faded = 1;
                Copy_Shown_Page_To_Back_Page();
            }
            Wait_Ticks_After_Mark(2);
        }
    }
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    return 5;
}

/*
 * Draws the custom wizard's picks screen (Choose_Custom_Picks's redraw routine): sets player 0's spell
 * books from the sliders as far as the 11 picks allow, works out which retorts may be picked,
 * drops those no longer allowed (setting pick_error 3), and draws the books, retorts and picks left.
 * Changed in CP 1.60 (M797FIX): its rows of books follow the game's realm order (Nature, Sorcery,
 * Chaos, Life, Death).
 */
void far Draw_Custom_Picks_Screen(void)
{
    int pressed_control;
    int picks_before;
    int x;
    int num_retorts;
    int realms_over_1_book;
    int realms_with_books;
    int retort_picks;
    int two_pick_retorts[5] = { 1, 2, 8, 9, 15 }; /* screen places of the retorts costing 2 picks */
    char shadow_colors[5] = { 0x1f, 0x1f, 0x1f, 0x1f, 0x1f };
    char text_colors[5] = { 0xbb, 0xbb, 0xbb, 0xbb, 0xbb };
    char retort_colors[2] = { 0x19, 0x32 };
    char disabled_colors[2] = { 0x19, 0x16 };
    char picked_colors[2] = { 0x16, 0xb2 };
    char retort_shadow_colors[2] = { 0x10, 0x10 };
    signed char *retorts; /* player 0's 18 retort flags, from alchemy on, in magic_exe_retort_names' order */
    char text[20];
    /* by screen place: 1 where the retort needs no books, else set below when the books allow it */
    char retort_allowed[18] = { 1, 1, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0 };
    register int i, j;

    retorts = &wizard_records[0].alchemy;
    pressed_control = Get_Pressed_Control();
    x = 36;
    Draw_Picture(0, 0, screen_background);
    Draw_Picture(24, 10, wizard_portraits[wizard_records[0].portrait]);
    VGA_Fill_Rectangle(251, 181, 282, 196, 0);
    num_retorts = 0;
    for (i = 0; i < 18; i++)
        if (retorts[i] == 1)
            num_retorts++;
    retort_picks = num_retorts;
    for (i = 0; i < 5; i++)
        if (retorts[retort_screen_order[two_pick_retorts[i]]] == 1)
            retort_picks++;
    if (retorts[9] == 1) /* Myrran costs 3 */
        retort_picks += 2;
    /* spell_books: Nature, Sorcery, Chaos, Life, Death */
    picks_left = 11 - retort_picks - wizard_records[0].spell_books[REALM_LIFE]
        - wizard_records[0].spell_books[REALM_DEATH] - wizard_records[0].spell_books[REALM_CHAOS]
        - wizard_records[0].spell_books[REALM_NATURE] - wizard_records[0].spell_books[REALM_SORCERY];
    picks_before = picks_left;
    /* a slider moved: give its realm's books back, then take as many as it asks and picks allow */
    for (i = 0; i < 5; i++) {
        if (new_game_controls[i] == pressed_control) {
            switch (i) {
            case 0:
                picks_left = picks_left + wizard_records[0].spell_books[REALM_LIFE];
                for (j = 0; j < life_book_slider / 8; j++) {
                    if (wizard_records[0].spell_books[REALM_DEATH] != 0)
                        break;
                    if (picks_left == 0)
                        break;
                    picks_left--;
                }
                wizard_records[0].spell_books[REALM_LIFE] = j;
                /* -1: the slider got all it asked for, so no "all your picks" error below */
                if (life_book_slider / 8 == j && picks_left == picks_before && picks_left == 0)
                    picks_left = -1;
                break;
            case 1:
                picks_left = picks_left + wizard_records[0].spell_books[REALM_DEATH];
                for (j = 0; j < death_book_slider / 8; j++) {
                    if (wizard_records[0].spell_books[REALM_LIFE] != 0)
                        break;
                    if (picks_left == 0)
                        break;
                    picks_left--;
                }
                wizard_records[0].spell_books[REALM_DEATH] = j;
                if (death_book_slider / 8 == j && picks_left == picks_before && picks_left == 0)
                    picks_left = -1;
                break;
            case 2:
                picks_left = picks_left + wizard_records[0].spell_books[REALM_CHAOS];
                for (j = 0; j < chaos_book_slider / 8; j++) {
                    if (picks_left == 0)
                        break;
                    picks_left--;
                }
                wizard_records[0].spell_books[REALM_CHAOS] = j;
                if (chaos_book_slider / 8 == j && picks_left == picks_before && picks_left == 0)
                    picks_left = -1;
                break;
            case 3:
                picks_left = picks_left + wizard_records[0].spell_books[REALM_NATURE];
                for (j = 0; j < nature_book_slider / 8; j++) {
                    if (picks_left == 0)
                        break;
                    picks_left--;
                }
                wizard_records[0].spell_books[REALM_NATURE] = j;
                if (nature_book_slider / 8 == j && picks_left == picks_before && picks_left == 0)
                    picks_left = -1;
                break;
            case 4:
                picks_left = picks_left + wizard_records[0].spell_books[REALM_SORCERY];
                for (j = 0; j < sorcery_book_slider / 8; j++) {
                    if (picks_left == 0)
                        break;
                    picks_left--;
                }
                wizard_records[0].spell_books[REALM_SORCERY] = j;
                if (sorcery_book_slider / 8 == j && picks_left == picks_before && picks_left == 0)
                    picks_left = -1;
                break;
            }
            if (picks_left == 0 && picks_before == picks_left && last_selection != pressed_control)
                pick_error = 5;
            if (picks_left < 0)
                picks_left = 0;
        }
    }
    last_selection = pressed_control;
    for (i = 0; i < wizard_records[0].spell_books[REALM_LIFE]; i++) {
        Draw_Picture(i * 8 + 197, 49, new_game_book_pictures[life_book_variants[i]]);
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i]]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_DEATH]; i++) {
        Draw_Picture(i * 8 + 197, 75, new_game_book_pictures[death_book_variants[i] + 9]);
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 9]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_CHAOS]; i++) {
        Draw_Picture(i * 8 + 197, 101, new_game_book_pictures[chaos_book_variants[i] + 12]);
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 12]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_NATURE]; i++) {
        Draw_Picture(i * 8 + 197, 127, new_game_book_pictures[nature_book_variants[i] + 6]);
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 6]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_SORCERY]; i++) {
        Draw_Picture(i * 8 + 197, 153, new_game_book_pictures[sorcery_book_variants[i] + 3]);
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 3]);
        x += 8;
    }
    if (all_picks_made != 0) {
        if (pressed_control == new_game_ok_control)
            Draw_Picture(253, 183, new_game_ok_button);
        else
            Draw_Picture(252, 182, new_game_ok_button);
    } else {
        Draw_Picture(252, 182, ok_button_disabled);
        if (pressed_control == new_game_ok_control)
            pick_error = 1;
    }
    /* four books in a realm allow its Mastery (Divine or Infernal Power for Life and Death),
       Archmage and Mana Focusing */
    if (wizard_records[0].spell_books[REALM_NATURE] > 3) {
        retort_allowed[13] = 1;
        retort_allowed[3] = 1;
        retort_allowed[16] = 1;
    }
    if (wizard_records[0].spell_books[REALM_SORCERY] > 3) {
        retort_allowed[14] = 1;
        retort_allowed[3] = 1;
        retort_allowed[16] = 1;
    }
    if (wizard_records[0].spell_books[REALM_CHAOS] > 3) {
        retort_allowed[12] = 1;
        retort_allowed[3] = 1;
        retort_allowed[16] = 1;
    }
    if (wizard_records[0].spell_books[REALM_DEATH] > 3) {
        retort_allowed[15] = 1;
        retort_allowed[3] = 1;
        retort_allowed[16] = 1;
    }
    if (wizard_records[0].spell_books[REALM_LIFE] > 3) {
        retort_allowed[8] = 1;
        retort_allowed[3] = 1;
        retort_allowed[16] = 1;
    }
    realms_with_books = 0;
    realms_over_1_book = 0;
    for (i = 0; i < 5; i++) {
        if (wizard_records[0].spell_books[i] > 0)
            realms_with_books++;
        if (wizard_records[0].spell_books[i] > 1)
            realms_over_1_book++;
    }
    if (realms_with_books > 1)
        retort_allowed[6] = 1;
    if (realms_over_1_book > 2)
        retort_allowed[10] = 1;
    for (i = 0; i < 5; i++)
        if (retorts[retort_screen_order[two_pick_retorts[i]]] != 1 && picks_left < 2)
            retort_allowed[two_pick_retorts[i]] = 0;
    if (retorts[9] != 1 && picks_left < 3) /* Myrran, at screen place 7 */
        retort_allowed[7] = 0;
    if (wizard_records[0].spell_books[REALM_CHAOS] > 0 && wizard_records[0].spell_books[REALM_SORCERY] > 0
        && wizard_records[0].spell_books[REALM_NATURE] > 0)
        retort_allowed[17] = 1;
    /* the first two columns: picked retorts marked, allowed ones bright, the rest greyed */
    Set_Font(0, 15);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 6; i++) {
            if (retorts[retort_screen_order[i + j * 6]] == 1 && retort_allowed[i + j * 6] == 1 && picks_left >= 0) {
                Set_Font_Colors(0, retort_shadow_colors);
                Draw_String(j * 39 + 172, i * 7 + 6, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                Set_Font_Colors(0, picked_colors);
                Draw_String(j * 39 + 171, i * 7 + 5, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                Draw_Picture(j * 39 + 165, i * 7 + 6, selection_mark);
            } else {
                if (retorts[retort_screen_order[i + j * 6]] == 1) {
                    if (retort_allowed[i + j * 6] == 0) {
                        pick_error = 3;
                        unmet_retort = retort_screen_order[i + j * 6];
                    }
                    retorts[retort_screen_order[i + j * 6]] = 0;
                }
                if (retort_allowed[i + j * 6] == 1 && num_retorts < 6 && picks_left > 0) {
                    Set_Font_Colors(0, retort_shadow_colors);
                    Draw_String(j * 39 + 172, i * 7 + 6, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                    Set_Font_Colors(0, retort_colors);
                    Draw_String(j * 39 + 171, i * 7 + 5, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                } else {
                    if (retort_allowed[i + j * 6] == 1)
                        retort_allowed[i + j * 6] = 0;
                    Set_Font_Colors(0, retort_shadow_colors);
                    Draw_String(j * 39 + 172, i * 7 + 6, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                    Set_Font_Colors(0, disabled_colors);
                    Draw_String(j * 39 + 171, i * 7 + 5, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                }
            }
        }
    }
    /* the third column; its shadows index by i + j * 6 with j left at 2, the same place */
    for (i = 0; i < 6; i++) {
        if (retorts[retort_screen_order[12 + i]] == 1 && retort_allowed[12 + i] == 1 && picks_left >= 0) {
            Set_Font_Colors(0, retort_shadow_colors);
            Draw_String(261, i * 7 + 6, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
            Set_Font_Colors(0, picked_colors);
            Draw_String(260, i * 7 + 5, magic_exe_retort_names[retort_screen_order[12 + i]]);
            Draw_Picture(254, i * 7 + 6, selection_mark);
        } else {
            if (retorts[retort_screen_order[12 + i]] == 1) {
                if (retort_allowed[12 + i] == 0) {
                    pick_error = 3;
                    unmet_retort = retort_screen_order[12 + i];
                }
                retorts[retort_screen_order[12 + i]] = 0;
            }
            if (retort_allowed[12 + i] == 1 && num_retorts < 6 && picks_left > 0) {
                Set_Font_Colors(0, retort_shadow_colors);
                Draw_String(261, i * 7 + 6, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                Set_Font_Colors(0, retort_colors);
                Draw_String(260, i * 7 + 5, magic_exe_retort_names[retort_screen_order[12 + i]]);
            } else {
                if (retort_allowed[12 + i] == 1)
                    retort_allowed[12 + i] = 0;
                Set_Font_Colors(0, retort_shadow_colors);
                Draw_String(261, i * 7 + 6, magic_exe_retort_names[retort_screen_order[i + j * 6]]);
                Set_Font_Colors(0, disabled_colors);
                Draw_String(260, i * 7 + 5, magic_exe_retort_names[retort_screen_order[12 + i]]);
            }
        }
    }
    itoa(picks_left, text, 10);
    strcat(text, " picks");
    if (picks_left == 0)
        all_picks_made = 1;
    else
        all_picks_made = 0;
    Set_Font(3, 15);
    Set_Font_Colors(3, text_colors);
    Draw_String_Centered(222, 186, text);
    Set_Font_Colors(3, shadow_colors);
    Draw_String_Centered(221, 185, text);
    Set_Font(4, 15);
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(78, 120, wizard_records[0].name);
    Draw_String_Centered(77, 120, wizard_records[0].name);
    Set_Font_Colors(4, text_colors);
    Draw_String_Centered(77, 119, wizard_records[0].name);
    Draw_Retort_List();
}

/* Runs the custom wizard's Select <realm> Spells screens, in turn Life, Death, Chaos, Nature, Sorcery, for each
   realm of 2 or more books: picks start as the default spells and are toggled by clicking; returns 4 if
   cancelled (back to the picks screen), else 6 (on to Select Race).
   Changed in CP 1.60 (M797FIX): it loads the book pictures in the game's realm order (Nature,
   Sorcery, Chaos, Life, Death). */
int far Select_Starting_Spells(void)
{
    int faded;
    int done;
    int input;
    int j;
    int realm_index;
    int block;
    int picks_index;
    int before_index;
    int realm;
    int spell;
    /* player 0's picks in the realm, in starting_spells[0]: 10 common, 2 uncommon, 1 rare; 0 for none */
    int *picked_spells;
    int found;
    int *default_spells; /* the realm's default picks in default_starting_spells, laid out the same */
    int realm_order[5] = { 3, 4, 2, 0, 1 }; /* Life, Death, Chaos, Nature, Sorcery */
    char text[150];
    register int i, k;

    screen_background = Load_LBX_Entry_Into_Space("NEWGAME.LBX", 0, screen_space);
    new_game_panel = Append_LBX_Entry_To_Space("NEWGAME.LBX", 47, screen_space);
    new_game_pictures = Append_LBX_Entry_To_Space("NEWGAME.LBX", 48, screen_space);
    opponents_setting_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 49, screen_space);
    land_size_setting_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 50, screen_space);
    magic_setting_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 51, screen_space);
    new_game_ok_button = Append_LBX_Entry_To_Space("NEWGAME.LBX", 42, screen_space);
    ok_button_disabled = Append_LBX_Entry_To_Space("NEWGAME.LBX", 43, screen_space);
    for (i = 0; i < 15; i++)
        new_game_book_pictures[i] = Append_LBX_Entry_To_Space("NEWGAME.LBX", i + 24, screen_space);
    warning_box_picture = Append_LBX_Entry_To_Space("NEWGAME.LBX", 44, screen_space);
    warning_bottom_picture = Append_LBX_Entry_To_Space("NEWGAME.LBX", 45, screen_space);
    selection_mark = Append_LBX_Entry_To_Space("NEWGAME.LBX", 52, screen_space);
    picks_left = 0;
    pick_error = 0;
    Set_Redraw_Routine(Draw_Select_Spells_Screen, 1);
    /* 13: each realm's 10 commons run on into its uncommon_rare_spells */
    for (i = 0; i < 13; i++) {
        starting_spells[0].chaos_common_spells[i] = SPELL_NONE;
        starting_spells[0].nature_common_spells[i] = SPELL_NONE;
        starting_spells[0].sorcery_common_spells[i] = SPELL_NONE;
        starting_spells[0].life_common_spells[i] = SPELL_NONE;
        starting_spells[0].death_common_spells[i] = SPELL_NONE;
    }
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_STARTING_SPELLS, (char *)help_regions, 0, 30, 10);
    for (realm_index = 0; realm_index < 5; realm_index++) {
        done = 1; /* a realm with 0 or 1 books has no picks and no screen */
        spell_pick_realm = realm_order[realm_index];
        all_picks_made = 0;
        Clear_Controls();
        quit_control = Add_Hotkey("\x1b");
        new_game_ok_control = Add_Click_Area(251, 181, 282, 196, wizards_exe_name + 11, -1);
        for (i = 0; i < 30; i++)
            new_game_controls[i] = NO_CONTROL;
        if (wizard_records[0].spell_books[spell_pick_realm] > 1) {
            Add_Spell_Pick_Controls();
            done = 0;
            faded = 0;
            /* not realm = spell_pick_realm: the bytes need each realm set on its own */
            if (spell_pick_realm == REALM_CHAOS) {
                picked_spells = starting_spells[0].chaos_common_spells;
                default_spells = default_starting_spells.chaos_common_spells;
                realm = REALM_CHAOS;
            }
            if (spell_pick_realm == REALM_SORCERY) {
                picked_spells = starting_spells[0].sorcery_common_spells;
                default_spells = default_starting_spells.sorcery_common_spells;
                realm = REALM_SORCERY;
            }
            if (spell_pick_realm == REALM_NATURE) {
                picked_spells = starting_spells[0].nature_common_spells;
                default_spells = default_starting_spells.nature_common_spells;
                realm = REALM_NATURE;
            }
            if (spell_pick_realm == REALM_LIFE) {
                picked_spells = starting_spells[0].life_common_spells;
                default_spells = default_starting_spells.life_common_spells;
                realm = REALM_LIFE;
            }
            if (spell_pick_realm == REALM_DEATH) {
                picked_spells = starting_spells[0].death_common_spells;
                default_spells = default_starting_spells.death_common_spells;
                realm = REALM_DEATH;
            }
            picks_index = wizard_records[0].spell_books[spell_pick_realm] - 1;
            /* the tables are read at before_index + 1, not picks_index, as the bytes need */
            before_index = picks_index - 1;
            /* each rarity's picks start as its first default spells */
            for (i = 0; i < common_spell_picks[before_index + 1]; i++)
                picked_spells[i] = default_spells[i];
            for (i = 0; i < uncommon_spell_picks[before_index + 1]; i++)
                picked_spells[i + 10] = default_spells[i + 10];
            for (i = 0; i < rare_spell_picks[before_index + 1]; i++)
                picked_spells[i + 12] = default_spells[i + 12];
        }
        while (done == 0) {
            Mark_Time();
            input = Get_Input();
            if (input == quit_control)
                return 4;
            if (input == new_game_ok_control && all_picks_made != 0)
                done = 1;
            /* a click on a spell: unpick it if picked, else pick it into a free slot of its rarity
               (with a single pick, in place of the one made), else warn that none are left */
            if (picks_index > 0 && faded != 0 && input != 0) {
                block = 0; /* the rarity's 10 controls in new_game_controls, as Add_Spell_Pick_Controls adds them */
                before_index = picks_index - 1;
                if (common_spell_picks[before_index + 1] > 0 && common_spell_picks[before_index + 1] < 10) {
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 5; j++) {
                            spell = realm * 40 + j + i * 5 + 1;
                            if (new_game_controls[j + i * 5] == input) {
                                found = 0;
                                for (k = 0; k < common_spell_picks[before_index + 1]; k++) {
                                    if (picked_spells[k] == spell && found == 0) {
                                        picked_spells[k] = SPELL_NONE;
                                        found = 1;
                                    }
                                }
                                if (found == 0) {
                                    for (k = 0; k < common_spell_picks[before_index + 1]; k++) {
                                        if ((picked_spells[k] == SPELL_NONE && found == 0)
                                            || common_spell_picks[before_index + 1] == 1) {
                                            picked_spells[k] = spell;
                                            found = 1;
                                        }
                                    }
                                }
                                if (found == 0)
                                    pick_error = 2;
                            }
                        }
                    }
                    block++;
                }
                if (uncommon_spell_picks[before_index + 1] > 0) {
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 5; j++) {
                            spell = realm * 40 + j + i * 5 + 11;
                            if (new_game_controls[j + i * 5 + block * 10] == input) {
                                found = 0;
                                for (k = 0; k < uncommon_spell_picks[before_index + 1]; k++) {
                                    if (picked_spells[k + 10] == spell && found == 0) {
                                        picked_spells[k + 10] = SPELL_NONE;
                                        found = 1;
                                    }
                                }
                                if (found == 0) {
                                    for (k = 0; k < uncommon_spell_picks[before_index + 1]; k++) {
                                        if ((picked_spells[k + 10] == SPELL_NONE && found == 0)
                                            || uncommon_spell_picks[before_index + 1] == 1) {
                                            picked_spells[k + 10] = spell;
                                            found = 1;
                                        }
                                    }
                                }
                                if (found == 0)
                                    pick_error = 2;
                            }
                        }
                    }
                    block++;
                }
                if (rare_spell_picks[before_index + 1] > 0) {
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 5; j++) {
                            spell = realm * 40 + j + i * 5 + 21;
                            if (new_game_controls[j + i * 5 + block * 10] == input) {
                                found = 0;
                                for (k = 0; k < rare_spell_picks[before_index + 1]; k++) {
                                    if (picked_spells[k + 12] == spell && found == 0) {
                                        picked_spells[k + 12] = SPELL_NONE;
                                        found = 1;
                                    }
                                }
                                if (found == 0) {
                                    for (k = 0; k < rare_spell_picks[before_index + 1]; k++) {
                                        if ((picked_spells[k + 12] == SPELL_NONE && found == 0)
                                            || rare_spell_picks[before_index + 1] == 1) {
                                            picked_spells[k + 12] = spell;
                                            found = 1;
                                        }
                                    }
                                }
                                if (found == 0)
                                    pick_error = 2;
                            }
                        }
                    }
                    block++;
                }
            }
            if (pick_error > 0) {
                switch (pick_error) {
                case 1:
                    strcpy(text, "You need to make all your picks before you can continue");
                    break;
                case 2:
                    strcpy(text, "You have no picks left in this area, to deselect click on a selected item");
                    break;
                default:
                    break;
                }
                Disable_Redraw_Routine();
                Show_Warning(text);
                Set_Redraw_Routine(Draw_Select_Spells_Screen, 1);
                pick_error = 0;
            }
            if (done == 0) {
                Draw_Select_Spells_Screen();
                Apply_Palette();
                Draw_Controls_And_Flip();
                if (faded == 0) {
                    faded = 1;
                    Copy_Shown_Page_To_Back_Page();
                }
                Wait_Ticks_After_Mark(2);
            }
        }
    }
    Disable_Redraw_Routine();
    return 6;
}

/* Adds the Select <realm> Spells screen's controls for spell_pick_realm: for each rarity that player 0's
   books there give picks in, a block of 2x5 spell-name click areas (new_game_controls) and its 10 spells' help. */
void far Add_Spell_Pick_Controls(void)
{
    int picks_index, block, before_index, realm, top, control;
    /* unused: the rarity headings' text and picture tops, as Draw_Spell_Pick_Lists draws them */
    int unused_heading_tops[3] = { 26, 77, 128 };
    int unused_heading_picture_tops[3] = { 37, 88, 139 };
    register int i, j; /* in a block, i is the column and j the row */

    /* not realm = spell_pick_realm: the bytes need each realm set on its own */
    if (spell_pick_realm == REALM_CHAOS) realm = REALM_CHAOS;
    if (spell_pick_realm == REALM_SORCERY) realm = REALM_SORCERY;
    if (spell_pick_realm == REALM_NATURE) realm = REALM_NATURE;
    if (spell_pick_realm == REALM_LIFE) realm = REALM_LIFE;
    if (spell_pick_realm == REALM_DEATH) realm = REALM_DEATH;
    picks_index = wizard_records[0].spell_books[spell_pick_realm] - 1;
    block = 0;
    control = 0;
    top = 39;
    for (i = 0; i < 30; i++)
        help_regions[i].help_entry = -1;
    if (picks_index > 0) {
        /* the tables are read at before_index + 1, not picks_index, as the bytes need */
        before_index = picks_index - 1;
        if (common_spell_picks[before_index + 1] > 0 && common_spell_picks[before_index + 1] < 10) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    new_game_controls[control] = Add_Click_Area(i * 74 + 170, top + j * 7, i * 78 + 240,
                        top + j * 7 + 5, wizards_exe_name + 11, -1);
                    control++;
                }
            }
            /* help entries numbered as the spells are: realm * 40 + 1 on for the commons */
            for (i = 0; i < 10; i++)
                help_regions[i + block * 10].help_entry = realm * 40 + i + 1;
            block++;
        }
        if (uncommon_spell_picks[before_index + 1] > 0) {
            top = block * 51 + 39;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    new_game_controls[control] = Add_Click_Area(i * 74 + 170, top + j * 7, i * 78 + 240,
                        top + j * 7 + 5, wizards_exe_name + 11, -1);
                    control++;
                }
            }
            for (i = 0; i < 10; i++)
                help_regions[i + block * 10].help_entry = realm * 40 + i + 11;
            block++;
        }
        if (rare_spell_picks[before_index + 1] > 0) {
            top = block * 51 + 39;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    new_game_controls[control] = Add_Click_Area(i * 74 + 170, top + j * 7, i * 78 + 240,
                        top + j * 7 + 5, wizards_exe_name + 11, -1);
                    control++;
                }
            }
            for (i = 0; i < 10; i++)
                help_regions[i + block * 10].help_entry = realm * 40 + i + 21;
            block++;
        }
    }
    Set_Help_Regions(help_regions, 30);
}

/*
 * Draws the Select <realm> Spells screen (Select_Starting_Spells's redraw routine): player 0's name, spell
 * books and retorts, the OK button and picks left, and the realm's spell lists (Draw_Spell_Pick_Lists).
 * Changed in CP 1.60 (M797FIX): it draws the wizard's books with Draw_Preset_Spell_Books, in the
 * game's realm order.
 */
void far Draw_Select_Spells_Screen(void)
{
    char shadow_colors[5] = { 0x1f, 0x1f, 0x1f, 0x1f, 0x1f };
    char text_colors[5] = { 0xbb, 0xbb, 0xbb, 0xbb, 0xbb };
    char text[10];
    register int i, x;

    menu_selection = Get_Pressed_Control();
    Draw_Picture(0, 0, screen_background);
    Draw_Picture(181, 18, new_game_panel);
    Draw_Picture(196, 180, magic_setting_button); /* NEWGAME.LBX 51, loaded by Select_Starting_Spells */
    VGA_Fill_Rectangle(251, 181, 282, 196, 0);
    Set_Font(4, 15);
    Set_Font_Colors(4, shadow_colors);
    Draw_String_Centered(78, 120, wizard_records[0].name);
    Draw_String_Centered(77, 120, wizard_records[0].name);
    Set_Font_Colors(4, text_colors);
    Draw_String_Centered(77, 119, wizard_records[0].name);
    /* new_game_book_pictures holds 3 pictures each of Life, Sorcery, Nature, Death, Chaos */
    x = 36;
    for (i = 0; i < wizard_records[0].spell_books[REALM_LIFE]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i]]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_DEATH]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 9]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_CHAOS]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 12]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_NATURE]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 6]);
        x += 8;
    }
    for (i = 0; i < wizard_records[0].spell_books[REALM_SORCERY]; i++) {
        Draw_Picture(x, 135, new_game_book_pictures[portrait_book_variants[i] + 3]);
        x += 8;
    }
    if (all_picks_made != 0) {
        if (menu_selection == new_game_ok_control)
            Draw_Picture(253, 183, new_game_ok_button);
        else
            Draw_Picture(252, 182, new_game_ok_button);
    } else {
        Draw_Picture(252, 182, ok_button_disabled);
        if (menu_selection == new_game_ok_control)
            pick_error = 1;
    }
    itoa(picks_left, text, 10);
    strcat(text, " picks");
    if (picks_left == 0)
        all_picks_made = 1;
    else
        all_picks_made = 0;
    Set_Font(3, 15);
    Set_Font_Colors(3, text_colors);
    Draw_String_Centered(222, 186, text);
    Set_Font_Colors(3, shadow_colors);
    Draw_String_Centered(221, 185, text);
    Draw_Retort_List();
    Draw_Spell_Pick_Lists();
}

/*
 * Draws the Select <realm> Spells screen's lists for spell_pick_realm: its title in the realm's
 * colour, the portrait, and for each rarity player 0's books give picks in, a heading with the
 * number of picks and the 10 spells, those picked marked; sets picks_left to the picks unmade.
 */
void far Draw_Spell_Pick_Lists(void)
{
    int j;
    int k;
    int picks_index;
    int block;
    int before_index;
    int realm;
    int top;
    int spell;
    /* player 0's picks in the realm, in starting_spells[0]: 10 common, 2 uncommon, 1 rare; 0 for none */
    int *picked_spells;
    int num_marked; /* counted but never read */
    int picked;
    int heading_tops[3] = { 26, 77, 128 };
    int heading_picture_tops[3] = { 37, 88, 139 };
    char spell_colors[2] = { 0x19, 0x32 };
    char picked_colors[2] = { 0x16, (char)0xB2 };
    char spell_shadow_colors[2] = { 0x10, 0x10 };
    char num[4];
    char realm_colors[5];
    char realm_color;
    int unmarked_picks[10]; /* a copy of the rarity's picks, -1 for none or once marked */
    char rarity_names[4][10] = { "Common", "Uncommon", "Rare", "Very Rare" };
    char realm_names[5][10] = { "Nature", "Sorcery", "Chaos", "Life", "Death" };
    char text[30];
    register int i;

    if (spell_pick_realm == REALM_CHAOS) {
        picked_spells = starting_spells[0].chaos_common_spells;
        realm_color = 0xC9;
        realm = REALM_CHAOS;
    }
    if (spell_pick_realm == REALM_SORCERY) {
        picked_spells = starting_spells[0].sorcery_common_spells;
        realm_color = 0xAC;
        realm = REALM_SORCERY;
    }
    if (spell_pick_realm == REALM_NATURE) {
        picked_spells = starting_spells[0].nature_common_spells;
        realm_color = 0xD8;
        realm = REALM_NATURE;
    }
    if (spell_pick_realm == REALM_LIFE) {
        picked_spells = starting_spells[0].life_common_spells;
        realm_color = 0x0D;
        realm = REALM_LIFE;
    }
    if (spell_pick_realm == REALM_DEATH) {
        picked_spells = starting_spells[0].death_common_spells;
        realm_color = 0x72;
        realm = REALM_DEATH;
    }
    for (i = 0; i < 5; i++)
        realm_colors[i] = realm_color;
    strcpy(text, "Select ");
    strcat(text, realm_names[realm]);
    strcat(text, " Spells");
    Set_Font_Colors(4, realm_colors);
    Set_Font_Style_Shadow_Down(4, 15);
    Draw_String_Centered(241, 6, text);
    Draw_Picture(24, 10, wizard_portraits[wizard_records[0].portrait]);
    picks_index = wizard_records[0].spell_books[spell_pick_realm] - 1;
    block = 0;
    top = 39;
    picks_left = 0;
    if (picks_index > 0) {
        /* the tables are read at before_index + 1, not picks_index, as the bytes need */
        before_index = picks_index - 1;
        /* the slot past the last pick allowed is cleared, dropping a pick fewer books no longer give */
        if (common_spell_picks[before_index + 1] < 10)
            picked_spells[common_spell_picks[before_index + 1]] = SPELL_NONE;
        for (i = 0; i < 10; i++) {
            unmarked_picks[i] = picked_spells[i];
            if (unmarked_picks[i] == SPELL_NONE)
                unmarked_picks[i] = -1;
        }
        if (common_spell_picks[before_index + 1] > 0 && common_spell_picks[before_index + 1] < 10) {
            picks_left += common_spell_picks[before_index + 1];
            strcpy(text, rarity_names[0]);
            strcat(text, ": ");
            itoa(common_spell_picks[before_index + 1], num, 10);
            strcat(text, num);
            Set_Font_Colors(3, realm_colors);
            Set_Font_Style_Shadow_Down(3, 15);
            Draw_String(167, heading_tops[block], text);
            /* NEWGAME.LBX 48 to 50, which Select_Starting_Spells loads into new_game_pictures and the two
               globals after it */
            Draw_Picture(167, heading_picture_tops[block], (&new_game_pictures)[block]);
            num_marked = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    spell = realm * 40 + j + i * 5 + 1;
                    /* the spell's name begins its record */
                    Set_Font_Colors(0, spell_shadow_colors);
                    Draw_Far_String(i * 74 + 176, top + j * 7 + 1, &spell_data[spell]);
                    picked = -1;
                    for (k = 0; k < common_spell_picks[before_index + 1]; k++) {
                        if (unmarked_picks[k] == spell) {
                            num_marked++;
                            picked = 1;
                            unmarked_picks[k] = -1;
                            k = common_spell_picks[before_index + 1]; /* ends the search */
                        }
                    }
                    if (picked != -1) {
                        Set_Font_Colors(0, picked_colors);
                        Draw_Picture(i * 74 + 169, top + j * 7 + 1, selection_mark);
                        picks_left--;
                    } else {
                        Set_Font_Colors(0, spell_colors);
                    }
                    Draw_Far_String(i * 74 + 175, top + j * 7, &spell_data[spell]);
                }
            }
            block++;
        }
        if (uncommon_spell_picks[before_index + 1] < 2)
            picked_spells[uncommon_spell_picks[before_index + 1] + 10] = SPELL_NONE;
        for (i = 0; i < 2; i++) {
            unmarked_picks[i] = picked_spells[i + 10];
            if (unmarked_picks[i] == SPELL_NONE)
                unmarked_picks[i] = -1;
        }
        if (uncommon_spell_picks[before_index + 1] > 0) {
            picks_left += uncommon_spell_picks[before_index + 1];
            top = block * 51 + 39;
            strcpy(text, rarity_names[1]);
            strcat(text, ": ");
            itoa(uncommon_spell_picks[before_index + 1], num, 10);
            strcat(text, num);
            Set_Font_Colors(3, realm_colors);
            Set_Font_Style_Shadow_Down(3, 15);
            Draw_String(167, heading_tops[block], text);
            Draw_Picture(167, heading_picture_tops[block], (&new_game_pictures)[block]);
            num_marked = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    spell = realm * 40 + j + i * 5 + 11;
                    Set_Font_Colors(0, spell_shadow_colors);
                    Draw_Far_String(i * 74 + 176, top + j * 7 + 1, &spell_data[spell]);
                    picked = -1;
                    for (k = 0; k < uncommon_spell_picks[before_index + 1]; k++) {
                        if (unmarked_picks[k] == spell) {
                            num_marked++;
                            picked = 1;
                            unmarked_picks[k] = -1;
                            k = uncommon_spell_picks[before_index + 1];
                        }
                    }
                    if (picked != -1) {
                        Set_Font_Colors(0, picked_colors);
                        Draw_Picture(i * 74 + 169, top + j * 7 + 1, selection_mark);
                        picks_left--;
                    } else {
                        Set_Font_Colors(0, spell_colors);
                    }
                    Draw_Far_String(i * 74 + 175, top + j * 7, &spell_data[spell]);
                }
            }
            block++;
        }
        if (rare_spell_picks[before_index + 1] < 1)
            picked_spells[rare_spell_picks[before_index + 1] + 12] = SPELL_NONE;
        for (i = 0; i < 1; i++) {
            unmarked_picks[i] = picked_spells[i + 12];
            if (unmarked_picks[i] == SPELL_NONE)
                unmarked_picks[i] = -1;
        }
        if (rare_spell_picks[before_index + 1] > 0) {
            picks_left += rare_spell_picks[before_index + 1];
            top = block * 51 + 39;
            strcpy(text, rarity_names[2]);
            strcat(text, ": ");
            itoa(rare_spell_picks[before_index + 1], num, 10);
            strcat(text, num);
            Set_Font_Colors(3, realm_colors);
            Set_Font_Style_Shadow_Down(3, 15);
            Draw_String(167, heading_tops[block], text);
            Draw_Picture(167, heading_picture_tops[block], (&new_game_pictures)[block]);
            num_marked = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    spell = realm * 40 + j + i * 5 + 21;
                    Set_Font_Colors(0, spell_shadow_colors);
                    Draw_Far_String(i * 74 + 176, top + j * 7 + 1, &spell_data[spell]);
                    picked = -1;
                    for (k = 0; k < rare_spell_picks[before_index + 1]; k++) {
                        if (unmarked_picks[k] == spell) {
                            num_marked++;
                            picked = 1;
                            unmarked_picks[k] = -1;
                            k = rare_spell_picks[before_index + 1];
                        }
                    }
                    if (picked != -1) {
                        Set_Font_Colors(0, picked_colors);
                        Draw_Picture(i * 74 + 169, top + j * 7 + 1, selection_mark);
                        picks_left--;
                    } else {
                        Set_Font_Colors(0, spell_colors);
                    }
                    Draw_Far_String(i * 74 + 175, top + j * 7, &spell_data[spell]);
                }
            }
            block++;
        }
    }
}

char wizards_exe_name[18] = { /* "WIZARDS.EXE", then "JENNY" at +12; +11 also serves as "" */
    0x57, 0x49,
    0x5a, 0x41, 0x52, 0x44, 0x53, 0x2e, 0x45, 0x58, 0x45, 0x00, 0x4a, 0x45, 0x4e, 0x4e, 0x59, 0x00
};

/* Makes player 0 the preset wizard of the given portrait: its spell books (reordered from the
   preset's realm order), its retort if any, its name, and the default starting spells its books allow. */
void far Set_Up_Preset_Wizard(int portrait)
{
    signed char *retorts;
    register int i, books;
    wizard_records[0].portrait = portrait;
    wizard_records[0].spell_books[REALM_NATURE] = preset_wizards[portrait].spell_books[2];
    wizard_records[0].spell_books[REALM_SORCERY] = preset_wizards[portrait].spell_books[1];
    wizard_records[0].spell_books[REALM_CHAOS] = preset_wizards[portrait].spell_books[4];
    wizard_records[0].spell_books[REALM_LIFE] = preset_wizards[portrait].spell_books[0];
    wizard_records[0].spell_books[REALM_DEATH] = preset_wizards[portrait].spell_books[3];
    retorts = &wizard_records[0].alchemy; /* the 18 retort flags, in RETORT_ order */
    for (i = 0; i < 18; i++) {
        if (preset_wizards[portrait].retort == i)
            retorts[i] = 1;
        else
            retorts[i] = 0;
    }
    /* i runs past each realm's 10 common spells to clear its 3 uncommon and rare ones too */
    for (i = 0; i < 13; i++) {
        starting_spells[0].nature_common_spells[i] = SPELL_NONE;
        starting_spells[0].sorcery_common_spells[i] = SPELL_NONE;
        starting_spells[0].chaos_common_spells[i] = SPELL_NONE;
        starting_spells[0].life_common_spells[i] = SPELL_NONE;
        starting_spells[0].death_common_spells[i] = SPELL_NONE;
    }
    /* each realm with 2 or more books gets as many default spells of each rarity as its books pick */
    /* BUG: the tables are read at books, where Select_Starting_Spells reads them at books - 1, so a
       preset wizard starts with the spells of one book more than a custom wizard with the same books:
       one more common spell in each realm of 2 to 9 books, and in a realm of 10 (Jafar, Freya, Tauron,
       Ariel) all 10 commons, 2 uncommons and a rare, as only 11 books give. Fixed in CP 1.60
       (M789). */
    books = wizard_records[0].spell_books[REALM_NATURE];
    if (books > 1) {
        for (i = 0; i < common_spell_picks[books]; i++)
            starting_spells[0].nature_common_spells[i] = default_starting_spells.nature_common_spells[i];
        for (i = 0; i < uncommon_spell_picks[books]; i++)
            starting_spells[0].nature_uncommon_rare_spells[i] = default_starting_spells.nature_uncommon_rare_spells[i];
        if (rare_spell_picks[books] > 0)
            starting_spells[0].nature_uncommon_rare_spells[2] = default_starting_spells.nature_uncommon_rare_spells[2];
    }
    books = wizard_records[0].spell_books[REALM_SORCERY];
    if (books > 1) {
        for (i = 0; i < common_spell_picks[books]; i++)
            starting_spells[0].sorcery_common_spells[i] = default_starting_spells.sorcery_common_spells[i];
        for (i = 0; i < uncommon_spell_picks[books]; i++)
            starting_spells[0].sorcery_uncommon_rare_spells[i] =
                default_starting_spells.sorcery_uncommon_rare_spells[i];
        if (rare_spell_picks[books] > 0)
            starting_spells[0].sorcery_uncommon_rare_spells[2] =
                default_starting_spells.sorcery_uncommon_rare_spells[2];
    }
    books = wizard_records[0].spell_books[REALM_CHAOS];
    if (books > 1) {
        for (i = 0; i < common_spell_picks[books]; i++)
            starting_spells[0].chaos_common_spells[i] = default_starting_spells.chaos_common_spells[i];
        for (i = 0; i < uncommon_spell_picks[books]; i++)
            starting_spells[0].chaos_uncommon_rare_spells[i] = default_starting_spells.chaos_uncommon_rare_spells[i];
        if (rare_spell_picks[books] > 0)
            starting_spells[0].chaos_uncommon_rare_spells[2] = default_starting_spells.chaos_uncommon_rare_spells[2];
    }
    books = wizard_records[0].spell_books[REALM_LIFE];
    if (books > 1) {
        for (i = 0; i < common_spell_picks[books]; i++)
            starting_spells[0].life_common_spells[i] = default_starting_spells.life_common_spells[i];
        for (i = 0; i < uncommon_spell_picks[books]; i++)
            starting_spells[0].life_uncommon_rare_spells[i] = default_starting_spells.life_uncommon_rare_spells[i];
        if (rare_spell_picks[books] > 0)
            starting_spells[0].life_uncommon_rare_spells[2] = default_starting_spells.life_uncommon_rare_spells[2];
    }
    books = wizard_records[0].spell_books[REALM_DEATH];
    if (books > 1) {
        for (i = 0; i < common_spell_picks[books]; i++)
            starting_spells[0].death_common_spells[i] = default_starting_spells.death_common_spells[i];
        for (i = 0; i < uncommon_spell_picks[books]; i++)
            starting_spells[0].death_uncommon_rare_spells[i] = default_starting_spells.death_uncommon_rare_spells[i];
        if (rare_spell_picks[books] > 0)
            starting_spells[0].death_uncommon_rare_spells[2] = default_starting_spells.death_uncommon_rare_spells[2];
    }
    strcpy(wizard_records[0].name, preset_wizards[portrait].name);
}

/* Fades the whole screen to black in four steps of 25%, one tick each. */
void far Fade_Out_4_Steps(void)
{
    register int fade_percent;
    for (fade_percent = 25; fade_percent < 101; fade_percent += 25) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen in from black in four steps (75%, 50%, 25%, 0% faded), one tick each;
   it starts at 75%, as if the screen were already black. */
void far Fade_In_4_Steps(void)
{
    register int fade_percent;
    for (fade_percent = 75; fade_percent >= 0; fade_percent -= 25) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Sets the load screen's help: its 4 regions from HLPENTRY.LBX entry 26. */
void far Set_Load_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_LOAD_SCREEN, (char *)help_regions, 0, 4, 10);
    Set_Help_Regions(help_regions, 4);
}

/* Sets the new-game options screen's help: its 6 regions from HLPENTRY.LBX entry 29. */
void far Set_New_Game_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_OPTIONS, (char *)help_regions, 0, 6, 10);
    Set_Help_Regions(help_regions, 6);
}

/* Sets the Select Banner screen's help: its one region from HLPENTRY.LBX entry 30. */
void far Set_Select_Banner_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_BANNER, (char *)help_regions, 0, 1, 10);
    Set_Help_Regions(help_regions, 1);
}

/* Sets the Select Picture screen's help: its one region from HLPENTRY.LBX entry 31. */
void far Set_Select_Picture_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_PORTRAIT, (char *)help_regions, 0, 1, 10);
    Set_Help_Regions(help_regions, 1);
}

/* Sets the Select Wizard screen's help: its 15 regions from HLPENTRY.LBX entry 32, with the last,
   the Custom button's, set to help record 673 when custom_shown (Custom is offered above Intro). */
void far Set_Select_Wizard_Help(int custom_shown)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_WIZARD, (char *)help_regions, 0, 15, 10);
    if (custom_shown)
        help_regions[14].help_entry = 673;
    Set_Help_Regions(help_regions, 15);
}

/* Sets the custom wizard's picks screen's help: its 25 regions from HLPENTRY.LBX entry 33. */
void far Set_Custom_Picks_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_CUSTOM_PICKS, (char *)help_regions, 0, 25, 10);
    Set_Help_Regions(help_regions, 25);
}

/* Sets the Select Race screen's help: its 14 regions from HLPENTRY.LBX entry 35. */
void far Set_Select_Race_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry.lbx", HELP_RACE, (char *)help_regions, 0, 14, 10);
    Set_Help_Regions(help_regions, 14);
}

/* Counts one more entry of a list of total entries into *listed and appends to text the separator
   that goes before it: none before the first, " and " before the last, ", " otherwise. */
void far Add_List_Separator(int *listed_count, int total, char *list_text)
{
    register int *listed = listed_count;
    register char *text = list_text;
    *listed = *listed + 1;
    if (*listed == total) {
        if (*listed > 1)
            strcat(text, " and ");
    } else {
        if (*listed > 1)
            strcat(text, ", ");
    }
}

/* Empty: called by Zoom_Window_To (Expanding Help's zoom of a window) just before its five steps. */
void far Empty_Window_Zoom_Start_Hook(void)
{
}

/* Empty: called by Zoom_Window_To (Expanding Help's zoom of a window) instead of zooming when Expanding
   Help is off. */
void far Empty_Expanding_Help_Off_Hook(void)
{
}

/* Shows the back page: MAGIC.EXE has no screen transitions, only the plain flip. */
void far Show_Back_Page(void)
{
    Draw_Controls_And_Flip();
}

