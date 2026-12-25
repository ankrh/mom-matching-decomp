/* MAGIC.EXE's opening animation, played at start-up, and the palette fades it uses. */
#include "GLOBALS.H"
/* frames shown of each INTRO.LBX scene of the opening animation */
int intro_scene_frame_counts[13] = {15, 12, 30, 18, 25, 32, 24, 32, 30, 37, 30, 11, 32};

/* Plays the opening animation, INTRO.LBX's 13 scenes with their music and sound effects and the
   copyright line; a click anywhere or Esc skips the rest. */
void far Play_Intro_Animation(void)
{
    int screen_area;
    int input;
    int skip;
    int music;
    int repeat_sound;
    int sound;
    int later_sound;
    int escape_hotkey;
    char copyright_colors[2];
    int scene;
    int frame;

    copyright_colors[0] = 0x4F;
    copyright_colors[1] = 0xA3;
    music = Load_LBX_Entry_Into_Space("music.lbx", MUSIC_INTRO, screen_space);
    Mark_Space(screen_space);
    sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_INTRO_SPEECH_1, screen_space);
    if (settings.background_music == 1) Play_Music_Or_Sound(music);
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    screen_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
    escape_hotkey = Add_Hotkey(HOTKEY_ESC);
    for (scene = 0; scene < 13; scene++) {
        Open_EMM_Animation("INTRO.LBX", scene);
        skip = 0;
        if (scene == 0 || scene > 3) {
            Fade_Out_2_Steps();
        } else {
            if (scene == 3) Fade_Out_20_Steps();
            if (scene == 1) Fade_Out_20_Steps();
            if (scene == 2) Fade_Out_10_Steps();
        }
        for (frame = 0; frame < intro_scene_frame_counts[scene]; frame++) {
            Mark_Time();
            input = Get_Input();
            if (input == screen_area || input == escape_hotkey) skip = 1;
            Set_Draw_To_Back_Page();
            if (frame == 0) VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
            Draw_EMM_Animation();
            if (scene == 2 && frame > 6) {
                Set_Font_Colors(0, copyright_colors);
                Draw_String_Centered(160, 192, "Copyright  Simtex Software, 1995   V1.31");
            }
            /* each new batch of sounds replaces the last in screen_space, after the music */
            if (scene == 4 && frame == 0 && settings.sound_effects == 1) Play_Music_Or_Sound(sound);
            if (scene == 5 && frame == 10) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_INTRO_SPEECH_2, screen_space);
                later_sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_INTRO_SPEECH_3, screen_space);
                if (settings.sound_effects == 1) Play_Music_Or_Sound(sound);
            }
            if (scene == 6 && frame == 0 && settings.sound_effects == 1) Play_Music_Or_Sound(later_sound);
            if (scene == 7 && frame == 2) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_INTRO_SPEECH_4, screen_space);
                repeat_sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_LIGHTNING_BOLT, screen_space);
                if (settings.sound_effects == 1) Play_Music_Or_Sound(sound);
            }
            if (scene == 9 && frame == 0) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_INTRO_SPEECH_5, screen_space);
                repeat_sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_LIGHTNING_BOLT, screen_space);
                if (settings.sound_effects == 1) Play_Music_Or_Sound(sound);
            }
            if (scene == 11 && frame == 2) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound = Append_LBX_Entry_To_Space("soundfx.lbx", SOUND_INTRO_SPEECH_6, screen_space);
                if (settings.sound_effects == 1) Play_Music_Or_Sound(sound);
            }
            if (scene == 8 && frame == 3 && settings.sound_effects == 1) Play_Music_Or_Sound(repeat_sound);
            if (scene == 8 && frame == 9 && settings.sound_effects == 1) Play_Music_Or_Sound(repeat_sound);
            if (scene == 10 && frame == 2 && settings.sound_effects == 1) Play_Music_Or_Sound(repeat_sound);
            Draw_Controls_And_Flip();
            if (frame == 0 && scene > 2) {
                Fade_In_3_Steps();
            } else if (frame == 0 && (scene == 2 || scene == 0 || scene == 1)) {
                Fade_In_51_Steps();
            }
            Copy_Shown_Page_To_Back_Page();
            Wait_Ticks_After_Mark(3);
            if (skip == 1) frame = intro_scene_frame_counts[scene];   /* ends the scene */
        }
        if (skip == 1) scene = 13;   /* ends the animation */
    }
}

/* Fades the whole screen to black in two steps (50% and 100%), one tick each; the intro's quick fade-out. */
void far Fade_Out_2_Steps(void)
{
    int fade_percent;

    for (fade_percent = 50; fade_percent < 101; fade_percent += 50) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen to black in ten steps of 10%, one tick each. */
void far Fade_Out_10_Steps(void)
{
    int fade_percent;

    for (fade_percent = 10; fade_percent < 101; fade_percent += 10) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen to black in twenty steps of 5%, one tick each. */
void far Fade_Out_20_Steps(void)
{
    int fade_percent;

    for (fade_percent = 5; fade_percent < 101; fade_percent += 5) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen in from black in three steps (100%, 50%, 0% faded), one tick each. */
void far Fade_In_3_Steps(void)
{
    int fade_percent;

    for (fade_percent = 100; fade_percent >= 0; fade_percent -= 50) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen in from black in 51 steps of 2%, one tick each; the intro's slow fade-in. */
void far Fade_In_51_Steps(void)
{
    int fade_percent;

    for (fade_percent = 100; fade_percent >= 0; fade_percent -= 2) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}
