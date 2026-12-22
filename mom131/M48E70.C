#include "MOM.H"
int intro_scene_frame_counts[13] = {15, 12, 30, 18, 25, 32, 24, 32, 30, 37, 30, 11, 32}; /* frames shown of each INTRO.LBX scene of the opening animation */
void far FUN_M48E70(void)
{
    int esc_field;
    int key;
    int skip;
    int music;
    int sound_c;
    int sound_a;
    int sound_b;
    int esc_hotkey;
    char colors[2];
    int scene;
    int frame;

    colors[0] = 0x4F;
    colors[1] = 0xA3;
    music = Load_LBX_Entry_Into_Space("music.lbx", 0x70, screen_space);
    Mark_Space(screen_space);
    sound_a = Append_LBX_Entry_To_Space("soundfx.lbx", 0x73, screen_space);
    if (background_music == 1) Play_Music_Or_Sound(music);
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    esc_field = Add_Click_Area(0, 0, 0x13F, 0xC7, "", -1);
    esc_hotkey = Add_Hotkey("\x1b");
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
        for (frame = 0; intro_scene_frame_counts[scene] > frame; frame++) {
            Mark_Time();
            key = FUN_1FC38();
            if (key == esc_field || key == esc_hotkey) skip = 1;
            Set_Draw_To_Back_Page();
            if (frame == 0) VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
            Draw_EMM_Animation();
            if (scene == 2 && frame > 6) {
                Set_Font_Colors(0, colors);
                Draw_String_Centered(0xA0, 0xC0, "Copyright  Simtex Software, 1995   V1.31");
            }
            if (scene == 4 && frame == 0 && sound_effects == 1) Play_Music_Or_Sound(sound_a);
            if (scene == 5 && frame == 10) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = Append_LBX_Entry_To_Space("soundfx.lbx", 4, screen_space);
                sound_b = Append_LBX_Entry_To_Space("soundfx.lbx", 0x74, screen_space);
                if (sound_effects == 1) Play_Music_Or_Sound(sound_a);
            }
            if (scene == 6 && frame == 0 && sound_effects == 1) Play_Music_Or_Sound(sound_b);
            if (scene == 7 && frame == 2) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = Append_LBX_Entry_To_Space("soundfx.lbx", 1, screen_space);
                sound_c = Append_LBX_Entry_To_Space("soundfx.lbx", 0x1B, screen_space);
                if (sound_effects == 1) Play_Music_Or_Sound(sound_a);
            }
            if (scene == 9 && frame == 0) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = Append_LBX_Entry_To_Space("soundfx.lbx", 0x76, screen_space);
                sound_c = Append_LBX_Entry_To_Space("soundfx.lbx", 0x1B, screen_space);
                if (sound_effects == 1) Play_Music_Or_Sound(sound_a);
            }
            if (scene == 11 && frame == 2) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = Append_LBX_Entry_To_Space("soundfx.lbx", 3, screen_space);
                if (sound_effects == 1) Play_Music_Or_Sound(sound_a);
            }
            if (scene == 8 && frame == 3 && sound_effects == 1) Play_Music_Or_Sound(sound_c);
            if (scene == 8 && frame == 9 && sound_effects == 1) Play_Music_Or_Sound(sound_c);
            if (scene == 10 && frame == 2 && sound_effects == 1) Play_Music_Or_Sound(sound_c);
            Draw_Controls_And_Flip();
            if (frame == 0 && scene > 2) {
                Fade_In_3_Steps();
            } else if (frame == 0 && (scene == 2 || scene == 0 || scene == 1)) {
                Fade_In_51_Steps();
            }
            Copy_Shown_Page_To_Back_Page();
            Wait_Ticks_After_Mark(3);
            if (skip == 1) frame = intro_scene_frame_counts[scene];
        }
        if (skip == 1) scene = 13;
    }
}

/* Fades the whole screen to black in two steps (50% and 100%), one tick each; the intro's quick fade-out. */
void far Fade_Out_2_Steps(void)
{
    int fade_percent;

    for (fade_percent = 50; fade_percent < 101; fade_percent += 50) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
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
        Flag_Palette_Range(0, 255);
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
        Flag_Palette_Range(0, 255);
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
        Flag_Palette_Range(0, 255);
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
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}


