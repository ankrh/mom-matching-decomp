#include "MOM.H"
int crusade_picture;
int holy_arms_picture;
int holy_light_picture;
int charm_of_life_picture;
int chaos_surge_picture;
int dispels_non_chaos_picture;
int chaos_node_aura_picture;
int eternal_night_picture;
int cloud_of_darkness_picture;
int zombie_mastery_picture;
int dispels_non_nature_picture;
int nature_node_aura_picture;
int dispels_non_sorcery_picture;
int sorcery_node_aura_picture;
int active_unit_attack_icons[9]; /* COMPIX 0x1D-0x25, indexed like combat_stat_icons */
int defeat_scaled_picture; /* the scaled and rotated copy of ending_wizard_picture */
int defeat_frame_idx; /* index into defeat_frames */
int ending_wizard_picture; /* victory: WIN portrait + 3; defeat: LOSE portrait + 1 */
int win_overlay_picture;
int conquest_conqueror; /* player index; 5 for raiders */
int conquest_defeated; /* player index */
int conquest_sound;
int scene_frame; /* frames drawn by the conquest, victory, defeat or Spell of Return scene */
int conquest_defeated_animation; /* CONQUEST portrait + 0x12; Spell of Return: VORTEX 0 */
int conquest_effect_animation; /* CONQUEST 0x10 */
int conquest_back_picture; /* CONQUEST 0xF, drawn behind conquest_conqueror_picture */
int conquest_front_picture; /* CONQUEST 0xE, then 0x20, drawn in front of conquest_conqueror_picture; Spell of Return: CMBTFX 0x1B */
int conquest_conqueror_picture;
int conquest_lab_picture;
struct Defeat_Frame defeat_frames[27] = {{0, 90, 0, 100, 0}, {12, 73, 10, 100, 0}, {25, 57, 20, 100, 0}, {32, 45, 30, 100, 0}, {40, 29, 40, 100, 0}, {42, 15, 50, 100, 0}, {55, 3, 60, 100, 0}, {77, -4, 70, 100, 0}, {119, -10, 80, 95, 0}, {147, -8, 90, 90, 0}, {170, -5, 100, 85, 0}, {190, 7, 110, 80, 0}, {212, 19, 120, 75, 0}, {218, 40, 130, 70, 0}, {227, 59, 140, 65, 0}, {217, 79, 150, 60, 0}, {212, 97, 160, 55, 0}, {196, 106, 170, 50, 0}, {179, 113, 180, 45, 0}, {160, 109, 190, 40, 0}, {145, 105, 200, 35, 0}, {135, 100, 210, 30, 0}, {130, 94, 220, 25, 0}, {135, 87, 230, 20, 0}, {147, 87, 240, 15, 0}, {152, 89, 250, 10, 0}, {159, 98, 0x104, 5, 0}};
void far FUN_6E000(int loser, int winner, int city)
{
    int k;
    int n;
    signed char *q;
    signed char far *p;
    int count;
    int r;
    int units[9];
    register int i;

    count = 0;
    for (i = 0; i < city_count && count < 2; i++) {
        if (city_list[i].owner == loser) {
            count++;
        }
    }
    r = 0;
    if (count > 1) {
        r = FUN_6F48A(loser, winner);
    }
    if (count >= 2 && r < 1) {
        return;
    }
    if (city != -1) {
        city_list[city].owner = winner;
    }
    wizard_fortresses[loser].active = 0;
    wizard_records[winner].fame += 5;
    for (i = 0; i < city_count; i++) {
        p = (signed char far *)city_list[i].city_spells;
        for (k = 0; k < 26; k++) {
            if (p[k] > 0 && p[k] - 1 == loser) {
                p[k] = 0;
            }
        }
        if (city_list[i].owner == loser) {
            List_City_Garrison(i, &n, units);
            for (k = 0; k < n; k++) {
                if (unit_list[units[k]].owner == loser) {
                    if (unit_types[unit_list[units[k]].unit_type].abilities & 1) {
                        Remove_Unit(units[k], 1);
                    } else if (unit_list[units[k]].hero_idx != -1) {
                        Remove_Unit(units[k], 1);
                    } else {
                        unit_list[units[k]].owner = 5;
                    }
                }
            }
            if (city_list[i].owner != human_player) {
                city_list[i].owner = 5;
            }
        }
    }
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].owner == loser) {
            magic_nodes[i].owner = -1;
            magic_nodes[i].f_2E = 0;
        }
    }
    Add_Gold(winner, wizard_records[loser].gold / 2);
    Add_Mana(winner, wizard_records[loser].mana / 2);
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == loser) {
            Remove_Unit(i, 1);
        }
    }
    q = wizard_records[loser].enchantments;
    for (i = 0; i < 24; i++) {
        q[i] = 0;
    }
    if (r != 1) {
        FUN_6E3DC(loser, winner);
    }
    for (i = 0; i < num_players; i++) {
        wizard_records[i].treaty[loser] = 0;
        wizard_records[loser].treaty[i] = 0;
        wizard_records[i].contacted[loser] = 0;
        wizard_records[loser].contacted[i] = 0;
        if (i != loser && i != winner) {
            Change_Relations(-40, winner, i, 7, 0, 0);
        }
    }
    FUN_A3D26(winner, loser);
    if (loser == human_player) {
        FUN_6F208(loser);
        FUN_7CDC0();
        FUN_07241();
        Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
    } else if (All_Opponents_Defeated() == 1) {
        FUN_6EE2F(human_player);
        FUN_7CDC0();
        FUN_07241();
        Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
    }
}

int far FUN_6E3DC(int winner, int loser)
{
    int done;
    int b;
    int a;
    int h;
    int count;
    char buf[4];
    register int i;

    strcpy(buf, " ");
    if (loser != 5 && winner == 5) {
        return 0;
    }
    if (loser == human_player) {
        Near_Set_Bit(winner, wizard_records[human_player].pad354);
    }
    conquest_defeated = winner;
    conquest_conqueror = loser;
    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Draw_Controls_And_Flip();
    count = 0;
    for (i = 0; i < city_count && count < 2; i++) {
        if (city_list[i].owner == conquest_defeated) {
            count++;
        }
    }
    Load_Palette(3, -1);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    i = Load_LBX_Entry_Into_Space("WIZLAB", 0x13, screen_space);
    Draw_Picture(0, 0, i);
    Save_Back_Page_To_Page_2();
    Save_Back_Page_To_Page_3();
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    if (conquest_conqueror != 5) {
        strcpy(text_buf, wizard_records[loser].name);
        strcat(text_buf, buf);
        if (count > 1) {
            strcat(text_buf, "banishes");
        } else {
            strcat(text_buf, "defeats");
        }
        strcat(text_buf, buf);
        strcat(text_buf, wizard_records[winner].name);
    } else {
        strcpy(text_buf, "Raiders");
        strcat(text_buf, buf);
        strcat(text_buf, "destroy");
        strcat(text_buf, buf);
        strcpy(text_part_buf, wizard_records[winner].name);
        if (count > 1) {
            Append_Possessive(text_part_buf);
            strcat(text_buf, text_part_buf);
            strcat(text_buf, buf);
            strcat(text_buf, "fortress");
        } else {
            strcat(text_buf, text_part_buf);
        }
        strcat(text_buf, ".");
    }
    conquest_lab_picture = Load_LBX_Entry_Into_Space("WIZLAB", wizard_records[winner].portrait, screen_space);
    conquest_conqueror_picture = Append_LBX_Entry_To_Space("CONQUEST", wizard_records[loser].portrait, screen_space);
    conquest_front_picture = Append_LBX_Entry_To_Space("CONQUEST", 0xE, screen_space);
    conquest_back_picture = Append_LBX_Entry_To_Space("CONQUEST", 0xF, screen_space);
    Open_EMM_Animation("CONQUEST", 0x11);
    if (background_music == 1) {
        i = 0x6D;
        if (winner == human_player) {
            i = 0x6E;
        }
        h = Load_LBX_Entry_Into_Space("MUSIC", i, music_buf);
        Play_Music_Or_Sound(h);
    }
    Set_Redraw_Routine(FUN_6E80F, 6);
    scene_frame = 0;
    done = 0;
    for (i = 0; i < 3; i++) {
        Mark_Time();
        FUN_6E80F();
        scene_frame = 0;
        Show_Back_Page();
        Wait_Ticks_After_Mark(5);
    }
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        a = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
        b = FUN_1FC38();
        if (b == a) {
            done = -1;
        }
        if (scene_frame > 30) {
            done = -1;
        }
        if (done == 0) {
            FUN_6E80F();
            Show_Back_Page();
            Wait_Ticks_After_Mark(5);
        }
    }
    Fade_Music_And_Stop_Sound();
    Clear_Controls();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Fade_Out_4_Steps();
    Load_Palette(0, -1);
    Reset_Color_Cycle();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Remap_Tables();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Draw_Controls_And_Flip();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Play_Background_Music();
}

/*
 * Draws the conquest animation for scene_frame, plays its sound when needed, draws text_buf, and
 * advances the frame.
 */
void far FUN_6E80F(void)
{
    Set_Draw_To_Back_Page();
    Reset_Window();
    Restore_Back_Page_From_Page_2();
    if (scene_frame == 0) {
        Draw_Picture(0x45, 0x4B, conquest_lab_picture);
    }
    if (scene_frame > 0) {
        if (scene_frame < 7) {
            Draw_Conqueror_Approaching();
        } else {
            if (scene_frame == 7) {
                FUN_6E9EA();
            }
            if (scene_frame < 11) {
                Draw_Conquest_Effect(1);
            } else if (scene_frame < 19) {
                if (conquest_conqueror != 5 && scene_frame == 11 && sound_effects == 1) {
                    Play_Music_Or_Sound(conquest_sound);
                }
                Draw_Conquest_Animation();
            } else if (scene_frame < 23) {
                Draw_Conquest_Effect(0);
            }
        }
    }
    if (scene_frame > 6 && conquest_conqueror == 5) {
        Draw_Picture(0x45, 0x4B, conquest_lab_picture);
        Draw_Conqueror_Arrived();
    }
    Set_Font_Style_Outline_Heavy(5, 5, 0, 0);
    Set_Text_Shadow_Color(1);
    Draw_String_Centered(0xA0, 6, text_buf);
    scene_frame++;
}

/*
 * Conquest scene frames 1 to 6: draws the defeated wizard's lab, then the conqueror (none for raiders)
 * and the pictures behind and in front of them, all sliding in toward where they stop.
 */
void far Draw_Conqueror_Approaching(void)
{
    int x_shift; /* each picture's offset from where it stops, by scene_frame */
    int y_shift;

    Draw_Picture(0x45, 0x4B, conquest_lab_picture);
    Set_Window(0, 0, 0x13F, 0xC7);
    x_shift = 0x42 - (scene_frame - 1) * 11;
    y_shift = -(scene_frame + 5);
    Draw_Clipped_Picture(x_shift + 0xFC, y_shift + 0x58, conquest_back_picture);
    if (conquest_conqueror != 5) {
        x_shift = 0x5A - (scene_frame - 1) * 15;
        y_shift = 0x4E - (scene_frame - 1) * 13;
        Draw_Clipped_Picture(x_shift + 0xD0, y_shift + 0x3C, conquest_conqueror_picture);
    }
    x_shift = 0x1E - (scene_frame - 1) * 5;
    y_shift = 0x3C - (scene_frame - 1) * 10;
    Draw_Clipped_Picture(x_shift + 0x64, y_shift + 0x78, conquest_front_picture);
}

/*
 * Unless conquest_conqueror is 5 (then returns 0), draws conquest_back_picture,
 * conquest_conqueror_picture and conquest_front_picture like Draw_Conqueror_Approaching, calls
 * Save_Back_Page_To_Page_2, then loads the WIZLAB and CONQUEST images for the wizards
 * conquest_defeated and conquest_conqueror and, if sound_effects is 1, the SOUNDFX sound 0x22 or
 * 0x23 picked by conquest_defeated's wizard. Draw_Conquest_Effect(mode): unless conquest_conqueror is 5 (then
 * returns 0), with mode 1 draws conquest_lab_picture at (0x45, 0x4B) and conquest_effect_animation
 * at (0xB1, 0x3E); otherwise draws conquest_effect_animation, sets its frame to its Get_Picture_Frame
 * count - 1, and draws conquest_defeated_animation at (0x42, 0x10) 1 to 4 times by its Get_Picture_Frame
 * count (after Set_Picture_Frame(conquest_defeated_animation, 0) for counts 1-3); then draws
 * conquest_conqueror_picture and conquest_front_picture via Draw_Clipped_Picture. FUN_6E3DC(winner, loser):
 * unless only the winner is 5 (then returns 0), plays the conquest scene: builds the "<loser>
 * banishes/defeats <winner>" or "Raiders destroy <winner> fortress." text in text_buf, loads the
 * WIZLAB/CONQUEST images and MUSIC, animates via FUN_6E80F until a key or scene_frame passes 30,
 * then restores the screen. FUN_6E000(loser, winner, city): eliminates wizard loser (unless they
 * still hold 2+ cities and FUN_6F48A declines): gives city to winner, clears loser's city marks,
 * units, magic_nodes entries, f_482 and diplomacy (f_128/f_158), hands half of loser's f_356/f_25C
 * to winner, plays the FUN_6E3DC scene, and ends the game via FUN_6F208 (player lost) or FUN_6EE2F
 * (all rivals gone) then Run_Game_Program("MAGIC.EXE", "JENNY", "", ""). FUN_6EE2F(player): plays the
 * victory scene: reloads city_list, draws the WIN background and the portrait picked by player's
 * wizard, loads the WIN images into ending_wizard_picture/win_overlay_picture, calls
 * Open_EMM_Animation("WIN", 2) and (if background_music is 1) MUSIC 0x6D, animates via Draw_Victory_Scene_Frame until a
 * key or scene_frame passes 90, then restores the screen. FUN_6F208(player): plays the defeat
 * scene: loads the LOSE image picked by player's wizard into ending_wizard_picture, a screen_space
 * buffer into defeat_scaled_picture, Open_EMM_Animation("LOSE", 0) and (if background_music is 1) MUSIC
 * 0x6E, animates via Draw_Defeat_Scene_Frame until a key or scene_frame passes 45, then restores the screen.
 * FUN_6F48A(player, winner): sets player's f_52 to 0xD6 and f_4E/f_50 via Calculate_Spell_Cost; a
 * non-human player with Calculate_Wizard_Skill + Hero_Caster_Skill_Bonus below 40 or f_25C below 1 returns 99;
 * otherwise clears wizard_fortresses f_03, gives winner 5 f_24, halves player's f_25C and gives it
 * via Add_Mana, plays the FUN_6E3DC scene, sours relations (Change_Relations -20) with the rest, then
 * asks the human player whether to resign ("There are at least N turns remaining...") and returns
 * the answer, or for another non-raider player casts the Spell Of Return (FUN_6F66A, FUN_A3D26)
 * and returns 0.
 */
int far FUN_6E9EA(void)
{
    int x;
    int y;
    int sound;

    if (conquest_conqueror == 5) {
        return 0;
    }
    Set_Window(0, 0, 0x13F, 0xC7);
    x = 0x42 - (scene_frame - 1) * 11;
    y = -(scene_frame + 5);
    Draw_Clipped_Picture(x + 0xFC, y + 0x58, conquest_back_picture);
    x = 0x5A - (scene_frame - 1) * 15;
    y = 0x4E - (scene_frame - 1) * 13;
    Draw_Clipped_Picture(x + 0xD0, y + 0x3C, conquest_conqueror_picture);
    x = 0x1E - (scene_frame - 1) * 5;
    y = 0x3C - (scene_frame - 1) * 10;
    Draw_Clipped_Picture(x + 0x64, y + 0x78, conquest_front_picture);
    Save_Back_Page_To_Page_2();
    conquest_lab_picture = Load_LBX_Entry_Into_Space("WIZLAB", wizard_records[conquest_defeated].portrait, screen_space);
    conquest_conqueror_picture = Append_LBX_Entry_To_Space("CONQUEST", wizard_records[conquest_conqueror].portrait + 0x21, screen_space);
    conquest_defeated_animation = Append_LBX_Entry_To_Space("CONQUEST", wizard_records[conquest_defeated].portrait + 0x12, screen_space);
    conquest_effect_animation = Append_LBX_Entry_To_Space("CONQUEST", 0x10, screen_space);
    conquest_front_picture = Append_LBX_Entry_To_Space("CONQUEST", 0x20, screen_space);
    if (sound_effects == 1) {
        switch (wizard_records[conquest_defeated].portrait) {
        case 2:
        case 9:
        case 11:
        case 13:
            sound = 0x22;
            break;
        default:
            sound = 0x23;
            break;
        }
        conquest_sound = Append_LBX_Entry_To_Space("SOUNDFX", sound, screen_space);
    }
}

/*
 * Conquest scene: draws the conqueror's effect animation (nothing for raiders). forward 1 (frames
 * 7 to 10) plays it forward over the lab; 0 (frames 19 to 22) plays it backward while the defeated
 * wizard's animation plays, each of its frames drawn over those before it.
 */
int far Draw_Conquest_Effect(int forward)
{
    int frame_count; /* unused */
    int frame;

    if (conquest_conqueror == 5) {
        return 0;
    }
    frame_count = Get_Picture_Frame_Count(conquest_effect_animation);
    frame = Get_Picture_Frame(conquest_effect_animation);
    if (forward == 1) {
        Draw_Picture(0x45, 0x4B, conquest_lab_picture);
        Draw_Picture(0xB1, 0x3E, conquest_effect_animation);
    } else {
        Draw_Picture(0xB1, 0x3E, conquest_effect_animation);
        Set_Picture_Frame(conquest_effect_animation, frame - 1);
        frame = Get_Picture_Frame(conquest_defeated_animation);
        /* draws frames 0 to frame, each over the last; written out case by case as the bytes need */
        switch (frame) {
        case 0:
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            break;
        case 1:
            Set_Picture_Frame(conquest_defeated_animation, 0);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            break;
        case 2:
            Set_Picture_Frame(conquest_defeated_animation, 0);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            break;
        case 3:
            Set_Picture_Frame(conquest_defeated_animation, 0);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            Draw_Picture(0x42, 0x10, conquest_defeated_animation);
            break;
        }
    }
    Draw_Clipped_Picture(0xD0, 0x3C, conquest_conqueror_picture);
    Draw_Clipped_Picture(0x64, 0x78, conquest_front_picture);
}

/*
 * Conquest scene frames 11 to 18: draws the next frame of the conquest animation (CONQUEST 0x11) over
 * the defeated wizard's lab, with the conqueror and the picture in front of them (nothing for raiders).
 */
int far Draw_Conquest_Animation(void)
{
    if (conquest_conqueror == 5) {
        return 0;
    }
    Draw_Picture(0x45, 0x4B, conquest_lab_picture);
    Draw_EMM_Animation();
    Draw_Clipped_Picture(0xD0, 0x3C, conquest_conqueror_picture);
    Draw_Clipped_Picture(0x64, 0x78, conquest_front_picture);
}

/*
 * Conquest scene: draws the conqueror (none for raiders) with the pictures behind and in front of
 * them where they stop after sliding in; for raiders from frame 7 on.
 */
void far Draw_Conqueror_Arrived(void)
{
    Draw_Clipped_Picture(0xFC, 0x58, conquest_back_picture);
    if (conquest_conqueror != 5) {
        Draw_Clipped_Picture(0xD0, 0x3C, conquest_conqueror_picture);
    }
    Draw_Clipped_Picture(0x64, 0x78, conquest_front_picture);
}

/* Returns 1 if every opponent of the human player (players 1 to num_players - 1) is defeated:
   none still has an active fortress or holds a city; otherwise 0. */
int far All_Opponents_Defeated(void)
{
    int city;
    int cities_held;
    register int player;
    register int opponents_left;

    opponents_left = 0;
    for (player = 1; player < num_players; player++) {
        if (wizard_fortresses[player].active == 1) {
            opponents_left++;
        } else {
            cities_held = 0;
            for (city = 0; city < city_count && cities_held < 2; city++) {
                if (city_list[city].owner == player) {
                    cities_held++;
                }
            }
            if (cities_held > 0) {
                opponents_left++;
            }
        }
    }
    if (opponents_left == 0) {
        return 1;
    } else {
        return 0;
    }
}

void far FUN_6EE2F(int player)
{
    int done;
    int b;
    int a;
    int h;
    register int n;
    register int pic;

    Save_World_Data_Space();
    city_list = (struct City_Data far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(world_data_space, 0x2CA));
    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Draw_Controls_And_Flip();
    Load_Palette(5, -1);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    pic = Load_LBX_Entry_Into_Space("WIN", 0, screen_space);
    Draw_Picture(0, 0, pic);
    switch (wizard_records[player].portrait) {
    case 1:
        n = 0x14;
        break;
    case 2:
        n = 0x13;
        break;
    case 5:
        n = 0x15;
        break;
    case 7:
        n = 0x16;
        break;
    case 9:
    case 11:
    case 13:
        n = 0x12;
        break;
    default:
        n = 0x11;
        break;
    }
    pic = Load_LBX_Entry_Into_Space("WIN", n, screen_space);
    Draw_Picture(0x16, 0x8F, pic);
    Save_Back_Page_To_Page_2();
    Save_Back_Page_To_Page_3();
    ending_wizard_picture = Load_LBX_Entry_Into_Space("WIN", wizard_records[player].portrait + 3, screen_space);
    win_overlay_picture = Load_LBX_Entry_Into_Space("WIN", 1, world_data_space);
    Open_EMM_Animation("WIN", 2);
    if (background_music == 1) {
        pic = 0x6D;
        h = Load_LBX_Entry_Into_Space("MUSIC", pic, music_buf);
        Play_Music_Or_Sound(h);
    }
    Set_Redraw_Routine(Draw_Victory_Scene_Frame, 4);
    done = 0;
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        a = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
        b = FUN_1FC38();
        if (b == a) {
            done = -1;
        }
        if (scene_frame > 90) {
            done = -1;
        }
        if (done == 0) {
            Draw_Victory_Scene_Frame();
            Show_Back_Page();
            Wait_Ticks_After_Mark(4);
        }
    }
    Fade_Music_And_Stop_Sound();
    Clear_Controls();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Fade_Out_4_Steps();
    Load_Palette(0, -1);
    Reset_Color_Cycle();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Remap_Tables();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Draw_Controls_And_Flip();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Play_Background_Music();
    Load_World_Data_Space();
}

/*
 * Draws one frame of the victory scene over the saved background: the winning wizard's animated portrait,
 * the WIN overlay and animation, and the line of the victory speech for scene_frame; advances it.
 */
void far Draw_Victory_Scene_Frame(void)
{
    int next_frame;
    char space[4]; /* unused */
    register int frame;

    strcpy(space, " ");
    Set_Draw_To_Back_Page();
    Reset_Window();
    Restore_Back_Page_From_Page_2();
    /* draws frames 0 to next_frame, each over the last, so the portrait moves on a frame */
    next_frame = Get_Picture_Frame(ending_wizard_picture);
    Set_Picture_Frame(ending_wizard_picture, 0);
    for (frame = 0; frame <= next_frame; frame++) {
        Draw_Picture(0x5D, 2, ending_wizard_picture);
    }
    Draw_Picture(0, 0, win_overlay_picture);
    Draw_EMM_Animation();
    Set_Font_Style_Outline_Heavy(5, 5, 0, 0);
    Set_Text_Shadow_Color(0);
    if (scene_frame < 15) {
        strcpy(text_buf, "Having conquered both the");
    } else if (scene_frame < 30) {
        strcpy(text_buf, "world of Arcanus and Myrror,");
    } else if (scene_frame < 45) {
        strcpy(text_buf, "I and only I, remain the one");
    } else if (scene_frame < 60) {
        strcpy(text_buf, "and true Master of Magic.");
    }
    Draw_String_Centered(0xA0, 0xB4, text_buf);
    scene_frame++;
}

void far FUN_6F208(int player)
{
    int b;
    int a;
    int h;
    register int done;

    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Draw_Controls_And_Flip();
    Load_Palette(6, -1);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    defeat_frame_idx = 0;
    ending_wizard_picture = Load_LBX_Entry_Into_Space("LOSE", wizard_records[player].portrait + 1, screen_space);
    defeat_scaled_picture = Allocate_Next_Space_Block(screen_space, 0x190);
    Open_EMM_Animation("LOSE", 0);
    if (background_music == 1) {
        h = Load_LBX_Entry_Into_Space("MUSIC", 0x6E, music_buf);
        Play_Music_Or_Sound(h);
    }
    Set_Redraw_Routine(Draw_Defeat_Scene_Frame, 4);
    done = 0;
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        a = Add_Click_Area(0, 0, 0x13F, 0xC7, "", -1);
        b = FUN_1FC38();
        if (b == a) {
            done = -1;
        }
        if (scene_frame > 45) {
            done = -1;
        }
        if (done == 0) {
            Draw_Defeat_Scene_Frame();
            Show_Back_Page();
            Wait_Ticks_After_Mark(4);
        }
    }
    Fade_Music_And_Stop_Sound();
    Clear_Controls();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Fade_Out_4_Steps();
    Load_Palette(0, -1);
    Reset_Color_Cycle();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Remap_Tables();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
    Draw_Controls_And_Flip();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Play_Background_Music();
}

/*
 * Draws one frame of the defeat scene: the next frame of the LOSE animation and, for its first 27
 * frames, the losing wizard's portrait spinning and shrinking away by defeat_frames; advances scene_frame.
 */
void far Draw_Defeat_Scene_Frame(void)
{
    int x;
    int y;

    Set_Draw_To_Back_Page();
    Draw_EMM_Animation();
    if (defeat_frame_idx < 27) {
        x = defeat_frames[defeat_frame_idx].x;
        y = defeat_frames[defeat_frame_idx].y;
        Draw_Picture_To_Bitmap(ending_wizard_picture, defeat_scaled_picture);
        Scale_Bitmap(defeat_scaled_picture, defeat_frames[defeat_frame_idx].scale, defeat_frames[defeat_frame_idx].scale);
        Draw_Rotated_Bitmap(x, y, defeat_frames[defeat_frame_idx].angle, defeat_scaled_picture);
    }
    scene_frame++;
    defeat_frame_idx++;
}

int far FUN_6F48A(int player, int winner)
{
    int i;
    int r;
    int turns;
    char buf[4];
    char num[50];

    strcpy(buf, " ");
    wizard_records[player].casting_spell = 0xD6;
    wizard_records[player].casting_cost_left = Calculate_Spell_Cost(player, 0xD6, 0);
    wizard_records[player].casting_cost = Calculate_Spell_Cost(player, 0xD6, 0);
    turns = wizard_records[player].casting_cost_left / wizard_records[player].skill;
    if (player != human_player) {
        if (Calculate_Wizard_Skill(player) + Hero_Caster_Skill_Bonus(player) < 40 || wizard_records[player].mana < 1) {
            return 99;
        }
    }
    wizard_fortresses[player].active = 0;
    wizard_records[winner].fame += 5;
    wizard_records[player].mana = wizard_records[player].mana / 2;
    Add_Mana(winner, wizard_records[player].mana);
    FUN_6E3DC(player, winner);
    for (i = 0; i < num_players; i++) {
        if (i != player && i != winner) {
            Change_Relations(-20, winner, i, 7, 0, 0);
        }
    }
    r = 0;
    Reset_Screen_Space();
    FUN_B16B3();
    Copy_Shown_Page_To_Back_Page();
    if (player == human_player) {
        itoa(turns, num, 10);
        strcpy(message_buffer, "There are at least ");
        strcat(message_buffer, num);
        strcat(message_buffer, " turns remaining until you may return. Do you wish to resign?");
        r = FUN_CF300(message_buffer);
    } else if (player != 5) {
        Save_Back_Page_To_Page_2();
        FUN_6F66A(player);
        FUN_A3D26(winner, player);
    }
    return r;
}

/* Displays the Spell of Return casting animation until a key press or 40 frames pass. */
void far FUN_6F66A(int player)
{
    int b;
    int a;
    char buf[4];
    register int done;

    strcpy(buf, " ");
    text_buf = Near_Allocate_First(100);
    strcpy(text_buf, wizard_records[player].name);
    strcat(text_buf, " begins casting the Spell Of Return.");
    conquest_defeated_animation = Load_LBX_Entry_Into_Space("VORTEX", 0, screen_space);
    conquest_front_picture = Append_LBX_Entry_To_Space("CMBTFX", 0x1B, screen_space);
    Set_Redraw_Routine(Draw_Spell_Of_Return_Frame, 6);
    scene_frame = 0;
    done = 0;
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        a = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
        b = FUN_1FC38();
        if (b == a) done = -1;
        if (scene_frame > 40) done = -1;
        if (done == 0) {
            Draw_Spell_Of_Return_Frame();
            Show_Back_Page();
            Wait_Ticks_After_Mark(5);
        }
    }
    Clear_Controls();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
}

/*
 * Draws one frame of the Spell of Return scene over the saved screen: the CMBTFX box with the
 * VORTEX animation in it and the "begins casting" text in text_buf below; advances scene_frame.
 */
void far Draw_Spell_Of_Return_Frame(void)
{
    register int x = 0x33;
    register int y = 0x1c;

    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Draw_Picture(x, y, conquest_front_picture);
    Draw_Picture(x + 8, y + 8, conquest_defeated_animation);
    Set_Text_Shadow_Color(0x10);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Background_Color(0xbe);
    Draw_Wrapped_Text(x + 7, y + 0x72, 0xa5, text_buf, 2);
    scene_frame++;
}

