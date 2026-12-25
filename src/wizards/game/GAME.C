/*
 * WIZARDS.EXE's start and the loop that runs one screen after another; screen fades, the sounds of
 * buttons and warnings, and random choices by weight. The globals the programs share are defined here.
 */
#include <dos.h>
#include "TYPES.H"
/* The globals the programs share, a header for each part of the game. */
#include "GAMEDEF.H"
#include "WORLDDEF.H"
#include "MAPDEF.H"
#include "SCRNDEF.H"
#include "CITYDEF.H"
#include "CMBTDEF.H"
#include "SPELLDEF.H"
char *personality_names[NUM_PERSONALITIES] = {"Maniacal", "Ruthless", "Aggressive", "Chaotic", "Lawful", "Peaceful"};
/* by personality, added to relations scores */
int personality_relation_bonus[NUM_PERSONALITIES] = {0, 10, 20, 30, 40, 50};
char *objective_names[NUM_OBJECTIVES] = {"Pragmatist", "Militarist", "Theurgist", "Perfectionist", "Expansionist"};
#include "AIDEF.H"
#include "GLOBALS.H"
struct Ai_Landmass_Plan ai_landmass_plans[2][5];  /* [plane][player] */
unsigned _ovrbuffer = 0x1000;

/* WIZARDS.EXE's start: reads CONFIG.MOM and MAGIC.SET, starts the sound drivers, resumes the game
   MAGIC.EXE left in SAVE9.GAM, gives the overlays the free EMS and runs the game's screens until it quits. */
void far main(void)
{
    int free_ems_pages;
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
    Disable_Cancel();
    Allocate_Game_Data(0x11F8);
    Load_Game(AUTOSAVE_SLOT);
    Load_Game_Resources();
    /* Pseudo-registers: EMS function 0x59 called in the routine itself (ASSEMBLY.md). Subfunction 1 gives
       the unallocated raw pages in BX; the overlays get them all, once a handle "OVERXYZ" has taken and
       released them. */
    _AX = 0x5901;
    geninterrupt(0x67);
    free_ems_pages = _BX;
    if (free_ems_pages != 0) {
        emm_overlay_handle = EMM_Allocate_Named_Handle(free_ems_pages, "OVERXYZ");
        EMM_Release_Handle(emm_overlay_handle);
        _OvrInitEms(0, 0, free_ems_pages);
    } else
        emm_overlay_handle = 0;
    Load_Palette(0, -1);
    Build_Remap_Tables();
    Set_Pressed_Text_Offset(1, 1);
    Cycle_Palette_Color(0xC6, 0x28, 0, 0, 0x3F, 0, 0, 1);
    Apply_Palette();
    Fade_In_4_Steps();
    cur_screen = SCREEN_MAIN;
    wizard_records[PLAYER_NEUTRAL].banner = BANNER_NEUTRAL;
    Clear_Controls();
    Init_Resumed_Game();
    spell_of_mastery_winner = -1;
    Run_Game_Screens();
    Empty_Exit_Hook();
    Quit_With_Memory_Report();
}

/* Runs the game: shows the screen cur_screen names, then the one it leaves set, until one quits
   (SCREEN_QUIT); after the load/save screen, starts or stops the music if its setting changed. */
void far Run_Game_Screens(void)
{
    int done;
    int old_background_music;

    done = 0;
    while (!done) {
        Clear_Controls();
        Set_Mouse_Regions(1, standard_mouse_regions);
        switch (cur_screen) {
        case SCREEN_CITY:
            Run_City_Screen();
            break;
        case SCREEN_LOAD_SAVE:
            old_background_music = settings.background_music;
            Run_Load_Save_Screen();
            spell_of_mastery_winner = -1;
            city_razed = 0;
            if (old_background_music != settings.background_music) {
                if (settings.background_music == 1)
                    Play_Background_Music();
                else
                    Stop_Music();
            }
            break;
        case SCREEN_QUIT:
            done = 1;
            break;
        case SCREEN_MAIN:
            Run_Main_Screen();
            break;
        case SCREEN_ARMY_LIST:
            Run_Army_List_Screen();
            break;
        case SCREEN_CITY_LIST:
            Run_Cities_Screen();
            break;
        case SCREEN_MAGIC:
            Run_Magic_Screen();
            break;
        case SCREEN_ROAD_BUILDING:
            Run_Road_Building_Screen();
            break;
        case SCREEN_BUILD:
            Run_Build_Screen();
            break;
        case SCREEN_HERO_ITEMS:
            Run_Hero_Items_Screen();
            break;
        case SCREEN_NEXT_TURN:
            Run_Next_Turn();
            break;
        case SCREEN_SPELL_BOOK:
            Run_Overland_Spell_Book();
            break;
        case SCREEN_ADVISOR:
            Run_Advisor(ADVISOR_ASK);
            break;
        case SCREEN_DIPLOMACY:
            Run_Diplomacy_Screen();
            break;
        }
    }
}

/* Shows the back page with the transition screen_transition asks for, then resets it to none. */
void far Show_Back_Page(void)
{
    switch (screen_transition) {
    case TRANSITION_WIPE:
        Left_To_Right_Wipe_To_Back_Page();
        break;
    case TRANSITION_FADE_IN:
        Draw_Controls_And_Flip();
        Fade_In_4_Steps();
        break;
    case TRANSITION_DISSOLVE:
        Apply_Palette();
        Dissolve_To_Back_Page();
        break;
    case TRANSITION_PALETTE_ONLY:
        Apply_Palette();
        break;
    case TRANSITION_ZOOM:
        Zoom_To_Back_Page(transition_zoom_x, transition_zoom_y, transition_zoom_steps, screen_space + 400);
        break;
    default:
        Apply_Palette();
        Draw_Controls_And_Flip();
        break;
    }
    screen_transition = TRANSITION_NONE;
}

/* Fades the whole screen to black in four steps of 25%, one tick each. */
void far Fade_Out_4_Steps(void)
{
    int fade_percent;

    for (fade_percent = 25; fade_percent < 101; fade_percent += 25) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen in from black in four steps (75%, 50%, 25%, 0% faded), one tick each;
   it starts at 75%, as if the screen were already black. */
void far Fade_In_4_Steps(void)
{
    int fade_percent;

    for (fade_percent = 75; fade_percent >= 0; fade_percent -= 25) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Sets up the game WIZARDS.EXE resumes from SAVE9.GAM at startup: recomputes what the save does not
   keep, clears the path cache and the computer wizards' plans, and finds whose Time Stop is in effect. */
void far Init_Resumed_Game(void)
{
    int i;

    city_razed = 0;
    human_player = PLAYER_HUMAN;
    screen_transition = TRANSITION_NONE;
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
    for (i = 1; i < num_players; i++)
        wizard_records[i].average_unit_cost = 0;
    Reset_Overland_View();
    if (game_difficulty == DIFFICULTY_INTRO)
        settings.random_events_enabled = 0;
    /* Only the first 100 of the cache's MAX_CACHED_PATHS records are marked free here and in Init_Game_After_Load,
       and only a record so marked is ever filled, so the rest hold what the EMS memory held before and are never used.
       */
    for (i = 0; i < 100; i++)
        path_cache[i].start_x = -1;
    path_cache_idx = -1;
    Build_Landmass_Square_Lists();
    Build_Coastal_Square_Lists();
    for (i = 0; i < num_players; i++)
        ai_landmass_plan_countdown[i] = 0;
    time_stop_player = 0;
    for (i = 0; i < num_players; i++)
        if (wizard_records[i].enchantments[GLOBAL_TIME_STOP] > 0)
            time_stop_player = i + 1;
}

/* Picks one of count choices at random, each as likely as its weight; returns 0 if all weigh
   nothing. Halves every weight, in the caller's array, until they sum to less than 512. */
int far Pick_By_Weight(int *weight_list, int count)
{
    int i, remaining, pick, j;
    register int *weights = weight_list;
    register unsigned total;

restart:
    total = 0;
    for (i = 0; i < count; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < count; j++)
                weights[j] = (unsigned)weights[j] >> 1;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    remaining = Roll_Die(total) - weights[0];
    pick = 0;
    while (remaining > 0 && pick < count - 1) {
        pick++;
        remaining = remaining - weights[pick];
    }
    return pick;
}

/* Pick_By_Weight for long weights: picks one of count choices at random, each as likely as its
   weight; returns 0 if all weigh nothing. Halves every weight until they sum to less than 512. */
int far Pick_By_Long_Weight(long *weight_list, int count)
{
    long total;
    int i, remaining, pick, j;
    long *weights = weight_list;

restart:
    total = 0;
    for (i = 0; i < count; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < count; j++)
                weights[j] = weights[j] / 2;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    remaining = Roll_Die(total) - weights[0];
    pick = 0;
    while (remaining > 0 && pick < count - 1) {
        pick++;
        remaining -= (int)weights[pick];
    }
    return pick;
}

/* Adds a random 1 to amount to each nonzero value, in the caller's array, and returns the index
   of the highest value then (the first, of equals). Nothing calls it. */
int far Unused_Pick_Highest_Plus_Random(unsigned *value_list, int count, int amount)
{
    unsigned best;
    int pick;
    unsigned *values = value_list;
    register int i;

    for (i = 0; i < count; i++)
        if (values[i] != 0)
            values[i] += Roll_Die(amount);
    best = values[0];
    pick = 0;
    for (i = 1; i < count; i++)
        if (values[i] > best) {
            pick = i;
            best = values[i];
        }
    return pick;
}

/* Unused_Pick_Highest_Plus_Random for long values: adds a random 1 to amount to each nonzero value and returns the
   index of the highest value then (the first, of equals). Nothing calls it. */
int far Unused_Pick_Max_Long_Plus_Random(long *values, int count, int amount)
{
    long best;
    int pick;
    int i;

    for (i = 0; i < count; i++)
        if (values[i] != 0)
            values[i] += Roll_Die(amount);
    best = values[0];
    pick = 0;
    for (i = 1; i < count; i++)
        if (values[i] > best) {
            pick = i;
            best = values[i];
        }
    return pick;
}

/* Empty: called by Zoom_Window_To (Expanding Help's zoom of a window) instead of zooming when Expanding
   Help is off. */
void far Empty_Expanding_Help_Off_Hook(void)
{
}

/* Empty: called by Zoom_Window_To (Expanding Help's zoom of a window) just before its five steps. */
void far Empty_Window_Zoom_Start_Hook(void)
{
}

/* Plays the button click sound (SOUNDFX.LBX entry 2) if Sound Effects is on. */
void far Play_Click_Sound(void)
{
    if (settings.sound_effects == 1)
        Play_Music_Or_Sound(button_click_sound);
}

/* Plays the warning sound (SOUNDFX.LBX entry 0, warning_sound) if Sound Effects is on: for the warning
   box, and for a spell that fizzles in auto combat. */
void far Play_Warning_Sound(void)
{
    if (settings.sound_effects == 1)
        Play_Music_Or_Sound(warning_sound);
}

/* Plays the button click sound, the same as Play_Click_Sound; used for the spell book's page turns
   and close, scrolling, Reject on a hero or mercenary offer and picking a unit or item. */
void far Play_Click_Sound_2(void)
{
    if (settings.sound_effects == 1)
        Play_Music_Or_Sound(button_click_sound);
}

/* Empty: called each time WIZARDS.EXE is left, at the end of main and before running MAGIC.EXE
   on quitting, winning or losing. */
void far Empty_Exit_Hook(void)
{
}
