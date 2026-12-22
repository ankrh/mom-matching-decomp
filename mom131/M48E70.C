/* FUN_M492EE: repeats timed updates, calling Apply_Faded_Palette with values from 100 down to 0 in steps of 2.
   FUN_M4920F: repeats two timed updates, calling Apply_Faded_Palette with 50 and 100.
   FUN_M49247: repeats ten timed updates, calling Apply_Faded_Palette with values from 10 to 100.
   FUN_M4927F: repeats twenty timed updates, calling Apply_Faded_Palette with values from 5 to 100.
   FUN_M492B7: repeats three timed updates, calling Apply_Faded_Palette with 100, 50 and 0.
   FUN_M48E70: plays the intro: loads music.lbx's track and soundfx.lbx, then shows INTRO.LBX's 13 scenes frame by frame (intro_scene_frame_counts frames each), with the copyright line in scene 2 and each scene's sounds, until done or a click/Esc skips it. */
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
    music = FUN_08266("music.lbx", 0x70, screen_space);
    Mark_Space(screen_space);
    sound_a = FUN_08283("soundfx.lbx", 0x73, screen_space);
    if (background_music == 1) FUN_2467B(music);
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    esc_field = Add_Click_Area(0, 0, 0x13F, 0xC7, "", -1);
    esc_hotkey = Add_Hotkey("\x1b");
    for (scene = 0; scene < 13; scene++) {
        FUN_15BC0("INTRO.LBX", scene);
        skip = 0;
        if (scene == 0 || scene > 3) {
            FUN_M4920F();
        } else {
            if (scene == 3) FUN_M4927F();
            if (scene == 1) FUN_M4927F();
            if (scene == 2) FUN_M49247();
        }
        for (frame = 0; intro_scene_frame_counts[scene] > frame; frame++) {
            Mark_Time();
            key = FUN_1FC38();
            if (key == esc_field || key == esc_hotkey) skip = 1;
            Set_Draw_To_Back_Page();
            if (frame == 0) VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
            FUN_15C35();
            if (scene == 2 && frame > 6) {
                Set_Font_Colors(0, colors);
                Draw_String_Centered(0xA0, 0xC0, "Copyright  Simtex Software, 1995   V1.31");
            }
            if (scene == 4 && frame == 0 && sound_effects == 1) FUN_2467B(sound_a);
            if (scene == 5 && frame == 10) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = FUN_08283("soundfx.lbx", 4, screen_space);
                sound_b = FUN_08283("soundfx.lbx", 0x74, screen_space);
                if (sound_effects == 1) FUN_2467B(sound_a);
            }
            if (scene == 6 && frame == 0 && sound_effects == 1) FUN_2467B(sound_b);
            if (scene == 7 && frame == 2) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = FUN_08283("soundfx.lbx", 1, screen_space);
                sound_c = FUN_08283("soundfx.lbx", 0x1B, screen_space);
                if (sound_effects == 1) FUN_2467B(sound_a);
            }
            if (scene == 9 && frame == 0) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = FUN_08283("soundfx.lbx", 0x76, screen_space);
                sound_c = FUN_08283("soundfx.lbx", 0x1B, screen_space);
                if (sound_effects == 1) FUN_2467B(sound_a);
            }
            if (scene == 11 && frame == 2) {
                Undo_Space_To_Mark(screen_space);
                Mark_Space(screen_space);
                sound_a = FUN_08283("soundfx.lbx", 3, screen_space);
                if (sound_effects == 1) FUN_2467B(sound_a);
            }
            if (scene == 8 && frame == 3 && sound_effects == 1) FUN_2467B(sound_c);
            if (scene == 8 && frame == 9 && sound_effects == 1) FUN_2467B(sound_c);
            if (scene == 10 && frame == 2 && sound_effects == 1) FUN_2467B(sound_c);
            FUN_225C1();
            if (frame == 0 && scene > 2) {
                FUN_M492B7();
            } else if (frame == 0 && (scene == 2 || scene == 0 || scene == 1)) {
                FUN_M492EE();
            }
            Copy_Shown_Page_To_Back_Page();
            Wait_Ticks_After_Mark(3);
            if (skip == 1) frame = intro_scene_frame_counts[scene];
        }
        if (skip == 1) scene = 13;
    }
}

void far FUN_M4920F(void)
{
    int i;

    for (i = 50; i < 101; i += 50) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(i);
        Wait_Ticks_After_Mark(1);
    }
}

void far FUN_M49247(void)
{
    int i;

    for (i = 10; i < 101; i += 10) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(i);
        Wait_Ticks_After_Mark(1);
    }
}

void far FUN_M4927F(void)
{
    int i;

    for (i = 5; i < 101; i += 5) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(i);
        Wait_Ticks_After_Mark(1);
    }
}

void far FUN_M492B7(void)
{
    int i;

    for (i = 100; i >= 0; i -= 50) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(i);
        Wait_Ticks_After_Mark(1);
    }
}

void far FUN_M492EE(void)
{
    int i;

    for (i = 100; i >= 0; i -= 2) {
        Mark_Time();
        Flag_Palette_Range(0, 255);
        Apply_Faded_Palette(i);
        Wait_Ticks_After_Mark(1);
    }
}


