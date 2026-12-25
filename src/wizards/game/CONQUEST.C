/*
 * The scenes of a wizard's end: the conquest of a fortress, banishment and the Spell of Return, and
 * the human player's victory or defeat.
 */
#include "GLOBALS.H"
int combat_effect_pictures[NUM_COMBAT_EFFECTS]; /* by COMBAT_EFFECT_ constant */
int active_unit_attack_icons[9]; /* by STAT_ICON_ constant */
int defeat_scaled_picture; /* the scaled and rotated copy of ending_wizard_picture */
int defeat_frame_idx; /* index into defeat_frames */
int ending_wizard_picture; /* victory: WIN portrait + 3; defeat: LOSE portrait + 1 */
int win_overlay_picture;
int conquest_conqueror; /* player index; 5 for raiders */
int conquest_defeated; /* player index */
int conquest_sound;
int scene_frame; /* frames drawn by the conquest, victory, defeat or Spell of Return scene */
int conquest_defeated_animation; /* CONQUEST portrait + 18; Spell of Return: VORTEX 0 */
int conquest_effect_animation; /* CONQUEST 16 */
int conquest_back_picture; /* CONQUEST 15, drawn behind conquest_conqueror_picture */
int conquest_front_picture; /* CONQUEST 14, then 32, drawn in front of conquest_conqueror_picture; Spell of
                               Return: CMBTFX 27 */
int conquest_conqueror_picture;
int conquest_lab_picture;
struct Defeat_Frame defeat_frames[27] = {
    {0, 90, 0, 100},
    {12, 73, 10, 100},
    {25, 57, 20, 100},
    {32, 45, 30, 100},
    {40, 29, 40, 100},
    {42, 15, 50, 100},
    {55, 3, 60, 100},
    {77, -4, 70, 100},
    {119, -10, 80, 95},
    {147, -8, 90, 90},
    {170, -5, 100, 85},
    {190, 7, 110, 80},
    {212, 19, 120, 75},
    {218, 40, 130, 70},
    {227, 59, 140, 65},
    {217, 79, 150, 60},
    {212, 97, 160, 55},
    {196, 106, 170, 50},
    {179, 113, 180, 45},
    {160, 109, 190, 40},
    {145, 105, 200, 35},
    {135, 100, 210, 30},
    {130, 94, 220, 25},
    {135, 87, 230, 20},
    {147, 87, 240, 15},
    {152, 89, 250, 10},
    {159, 98, 260, 5}
};

/*
 * defeated has lost their fortress or their last city (city, -1 none) to conqueror (5: raiders). One who
 * holds another city is banished (Banish_Wizard); one who cannot return, or a human who resigns, is
 * defeated: their cities go neutral, their fantastic units and heroes there and all their units
 * elsewhere are gone, and their nodes, enchantments and treaties end; then the game may end.
 * Changed in CP 1.60 (W103DIPL, W505DIPL): the other wizards' moods with the conqueror fall by 40
 * under a pact or alliance with the defeated, rise by 40 if at war with it and stay with no treaty,
 * instead of falling by 40 for all.
 */
void far Defeat_Wizard(int defeated, int conqueror, int city)
{
    int k;
    int garrison_count;
    signed char *enchantments;
    signed char far *city_spells;
    int cities_held;
    int banishment;
    int garrison[MAX_STACK_UNITS];
    int i;

    cities_held = 0;
    for (i = 0; i < city_count && cities_held < 2; i++) {
        if (city_list[i].owner == defeated) {
            cities_held++;
        }
    }
    banishment = BANISHED;
    if (cities_held > 1) {
        banishment = Banish_Wizard(defeated, conqueror);
    }
    /* banished */
    if (cities_held >= 2 && banishment < BANISHED_AND_RESIGNED) {
        return;
    }
    if (city != -1) {
        city_list[city].owner = conqueror;
    }
    wizard_fortresses[defeated].active = 0;
    wizard_records[conqueror].fame += 5;
    for (i = 0; i < city_count; i++) {
        /* the city spells defeated cast end */
        city_spells = city_list[i].city_spells;
        for (k = 0; k < NUM_CITY_SPELLS; k++) {
            if (city_spells[k] > 0 && city_spells[k] - 1 == defeated) {
                city_spells[k] = 0;
            }
        }
        if (city_list[i].owner == defeated) {
            List_City_Garrison(i, &garrison_count, garrison);
            for (k = 0; k < garrison_count; k++) {
                if (unit_list[garrison[k]].owner == defeated) {
                    if (unit_types[unit_list[garrison[k]].unit_type].abilities & ABILITY_FANTASTIC) {
                        Remove_Unit(garrison[k], REMOVE_DISMISSED);
                    } else if (unit_list[garrison[k]].hero_idx != -1) {
                        Remove_Unit(garrison[k], REMOVE_DISMISSED);
                    } else {  /* normal units stay, neutral */
                        unit_list[garrison[k]].owner = PLAYER_NEUTRAL;
                    }
                }
            }
            if (city_list[i].owner != human_player) {
                city_list[i].owner = PLAYER_NEUTRAL;
            }
        }
    }
    for (i = 0; i < NUM_NODES; i++) {
        if (magic_nodes[i].owner == defeated) {
            magic_nodes[i].owner = PLAYER_NONE;
            magic_nodes[i].flags = 0;
        }
    }
    Add_Gold(conqueror, wizard_records[defeated].gold / 2);
    Add_Mana(conqueror, wizard_records[defeated].mana / 2);
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == defeated) {
            Remove_Unit(i, REMOVE_DISMISSED);
        }
    }
    /* BUG: a defeated computer wizard goes on casting. Its spell in progress is not cleared, and
       Advance_Spell_Casting pays for it each turn from the mana it keeps. One that was casting the
       Spell of Return, or was too weak to (Banish_Wizard sets the spell first), counts as banished
       and still takes its turns. Fixed in CP 1.60 (W102FIX). */
    enchantments = wizard_records[defeated].enchantments;  /* their overland enchantments */
    for (i = 0; i < NUM_GLOBAL_ENCHANTMENTS; i++) {
        enchantments[i] = 0;
    }
    if (banishment != BANISHED_AND_RESIGNED) {  /* a resigning human has seen it already */
        Show_Conquest_Scene(defeated, conqueror);
    }
    for (i = 0; i < num_players; i++) {
        wizard_records[i].treaty[defeated] = TREATY_NONE;
        wizard_records[defeated].treaty[i] = TREATY_NONE;
        wizard_records[i].contacted[defeated] = 0;
        wizard_records[defeated].contacted[i] = 0;
        if (i != defeated && i != conqueror) {
            Change_Relations(-40, conqueror, i, MESSAGE_WARNS_OF_TROOPS, 0, 0);
        }
    }
    Take_Fallen_Wizard_Spells(conqueror, defeated);
    if (defeated == human_player) {
        Show_Defeat_Scene(defeated);
        Run_Final_Score_Screen();
        Empty_Exit_Hook();
        Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
    } else if (All_Opponents_Defeated() == 1) {
        Show_Victory_Scene(human_player);
        Run_Final_Score_Screen();
        Empty_Exit_Hook();
        Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
    }
}

/*
 * Shows the conquest scene of conqueror (5: raiders) taking defeated's fortress: "X banishes Y" if defeated
 * holds more than one city, else "X defeats Y"; a click, Esc or 31 frames end it. Returns 0, showing nothing,
 * if a wizard takes the raiders' fortress; else nothing.
 */
int far Show_Conquest_Scene(int defeated, int conqueror)
{
    int done;
    int input;
    int click_area;
    int music;
    int cities_held;
    char space[4];
    int i; /* also a picture, then a MUSIC entry */

    strcpy(space, " ");
    if (conqueror != PLAYER_NEUTRAL && defeated == PLAYER_NEUTRAL) {
        return 0;
    }
    if (conqueror == human_player) {
        /* the human's record of the wizards they banished or defeated, for the final score */
        Near_Set_Bit(defeated, wizard_records[human_player].banished_wizards);
    }
    conquest_defeated = defeated;
    conquest_conqueror = conqueror;
    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    cities_held = 0;
    for (i = 0; i < city_count && cities_held < 2; i++) {
        if (city_list[i].owner == conquest_defeated) {
            cities_held++;
        }
    }
    Load_Palette(3, -1);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    i = Load_LBX_Entry_Into_Space("WIZLAB", 19, screen_space);
    Draw_Picture(0, 0, i);
    Save_Back_Page_To_Page_2();
    Save_Back_Page_To_Page_3();
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    if (conquest_conqueror != PLAYER_NEUTRAL) {
        strcpy(text_buf, wizard_records[conqueror].name);
        strcat(text_buf, space);
        if (cities_held > 1) {
            strcat(text_buf, "banishes");
        } else {
            strcat(text_buf, "defeats");
        }
        strcat(text_buf, space);
        strcat(text_buf, wizard_records[defeated].name);
    } else {
        strcpy(text_buf, "Raiders");
        strcat(text_buf, space);
        strcat(text_buf, "destroy");
        strcat(text_buf, space);
        strcpy(text_part_buf, wizard_records[defeated].name);
        if (cities_held > 1) {
            Append_Possessive(text_part_buf);
            strcat(text_buf, text_part_buf);
            strcat(text_buf, space);
            strcat(text_buf, "fortress");
        } else {
            strcat(text_buf, text_part_buf);
        }
        strcat(text_buf, ".");
    }
    conquest_lab_picture = Load_LBX_Entry_Into_Space("WIZLAB", wizard_records[defeated].portrait, screen_space);
    conquest_conqueror_picture = Append_LBX_Entry_To_Space("CONQUEST", wizard_records[conqueror].portrait,
        screen_space);
    conquest_front_picture = Append_LBX_Entry_To_Space("CONQUEST", 14, screen_space);
    conquest_back_picture = Append_LBX_Entry_To_Space("CONQUEST", 15, screen_space);
    Open_EMM_Animation("CONQUEST", 17);
    if (settings.background_music == 1) {
        i = MUSIC_VICTORY; /* the victory scene's music; the defeat scene's if the human is defeated */
        if (defeated == human_player) {
            i = MUSIC_DEFEAT;
        }
        music = Load_LBX_Entry_Into_Space("MUSIC", i, music_buf);
        Play_Music_Or_Sound(music);
    }
    Set_Redraw_Routine(Draw_Conquest_Scene_Frame, 6);
    scene_frame = 0;
    done = 0;
    /* frame 0, the defeated wizard's lab, three times */
    for (i = 0; i < 3; i++) {
        Mark_Time();
        Draw_Conquest_Scene_Frame();
        scene_frame = 0;
        Show_Back_Page();
        Wait_Ticks_After_Mark(5);
    }
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        click_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == click_area) {
            done = -1;
        }
        if (scene_frame > 30) {
            done = -1;
        }
        if (done == 0) {
            Draw_Conquest_Scene_Frame();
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
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Set_Mouse_Regions(1, standard_mouse_regions);
    Play_Background_Music();
}

/*
 * Draws the conquest scene's frame scene_frame over the saved background: the conqueror sliding in,
 * then their effect and the conquest animation (raiders: just arrived), under text_buf; advances scene_frame.
 */
void far Draw_Conquest_Scene_Frame(void)
{
    Set_Draw_To_Back_Page();
    Reset_Window();
    Restore_Back_Page_From_Page_2();
    if (scene_frame == 0) {
        Draw_Picture(69, 75, conquest_lab_picture);
    }
    if (scene_frame > 0) {
        if (scene_frame < 7) {
            Draw_Conqueror_Approaching();
        } else {
            if (scene_frame == 7) {
                Start_Conquest_Effect();
            }
            if (scene_frame < 11) {
                Draw_Conquest_Effect(1);
            } else if (scene_frame < 19) {
                if (conquest_conqueror != PLAYER_NEUTRAL && scene_frame == 11 && settings.sound_effects == 1) {
                    Play_Music_Or_Sound(conquest_sound);
                }
                Draw_Conquest_Animation();
            } else if (scene_frame < 23) {
                Draw_Conquest_Effect(0);
            }
        }
    }
    if (scene_frame > 6 && conquest_conqueror == PLAYER_NEUTRAL) {
        Draw_Picture(69, 75, conquest_lab_picture);
        Draw_Conqueror_Arrived();
    }
    Set_Font_Style_Outline_Heavy(5, 5, 0, 0);
    Set_Text_Shadow_Color(1);
    Draw_String_Centered(160, 6, text_buf);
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

    Draw_Picture(69, 75, conquest_lab_picture);
    Set_Window(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);
    x_shift = 66 - (scene_frame - 1) * 11;
    y_shift = -(scene_frame + 5);
    Draw_Clipped_Picture(x_shift + 252, y_shift + 88, conquest_back_picture);
    if (conquest_conqueror != PLAYER_NEUTRAL) {
        x_shift = 90 - (scene_frame - 1) * 15;
        y_shift = 78 - (scene_frame - 1) * 13;
        Draw_Clipped_Picture(x_shift + 208, y_shift + 60, conquest_conqueror_picture);
    }
    x_shift = 30 - (scene_frame - 1) * 5;
    y_shift = 60 - (scene_frame - 1) * 10;
    Draw_Clipped_Picture(x_shift + 100, y_shift + 120, conquest_front_picture);
}

/*
 * Conquest scene frame 7 (nothing for raiders): draws the conqueror where they stop into the saved
 * background, then loads the pictures, animations and sound of the effect stage over the slide-in
 * pictures. Returns 0 for raiders, else nothing.
 */
int far Start_Conquest_Effect(void)
{
    int x_shift; /* each picture's offset from where it stops, by scene_frame */
    int y_shift;
    int sound;   /* SOUNDFX entry: 34 if the defeated wizard is female: Sharee, Freya, Ariel or Kali */

    if (conquest_conqueror == PLAYER_NEUTRAL) {
        return 0;
    }
    Set_Window(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);
    x_shift = 66 - (scene_frame - 1) * 11;
    y_shift = -(scene_frame + 5);
    Draw_Clipped_Picture(x_shift + 252, y_shift + 88, conquest_back_picture);
    x_shift = 90 - (scene_frame - 1) * 15;
    y_shift = 78 - (scene_frame - 1) * 13;
    Draw_Clipped_Picture(x_shift + 208, y_shift + 60, conquest_conqueror_picture);
    x_shift = 30 - (scene_frame - 1) * 5;
    y_shift = 60 - (scene_frame - 1) * 10;
    Draw_Clipped_Picture(x_shift + 100, y_shift + 120, conquest_front_picture);
    /* the loads below reuse screen_space from its start, over the pictures just drawn */
    Save_Back_Page_To_Page_2();
    conquest_lab_picture = Load_LBX_Entry_Into_Space("WIZLAB", wizard_records[conquest_defeated].portrait,
        screen_space);
    conquest_conqueror_picture = Append_LBX_Entry_To_Space("CONQUEST",
        wizard_records[conquest_conqueror].portrait + 33, screen_space);
    conquest_defeated_animation = Append_LBX_Entry_To_Space("CONQUEST",
        wizard_records[conquest_defeated].portrait + 18, screen_space);
    conquest_effect_animation = Append_LBX_Entry_To_Space("CONQUEST", 16, screen_space);
    conquest_front_picture = Append_LBX_Entry_To_Space("CONQUEST", 32, screen_space);
    if (settings.sound_effects == 1) {
        switch (wizard_records[conquest_defeated].portrait) {
        case PORTRAIT_SHAREE:
        case PORTRAIT_FREYA:
        case PORTRAIT_ARIEL:
        case PORTRAIT_KALI:
            sound = SOUND_FEMALE_SCREAM;
            break;
        default:
            sound = SOUND_MALE_SCREAM;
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
    int unused_frame_count;
    int frame;

    if (conquest_conqueror == PLAYER_NEUTRAL) {
        return 0;
    }
    unused_frame_count = Get_Picture_Frame_Count(conquest_effect_animation);
    frame = Get_Picture_Frame(conquest_effect_animation);
    if (forward == 1) {
        Draw_Picture(69, 75, conquest_lab_picture);
        Draw_Picture(177, 62, conquest_effect_animation);
    } else {
        Draw_Picture(177, 62, conquest_effect_animation);
        Set_Picture_Frame(conquest_effect_animation, frame - 1);
        frame = Get_Picture_Frame(conquest_defeated_animation);
        /* draws frames 0 to frame, each over the last */
        switch (frame) {
        case 0:
            Draw_Picture(66, 16, conquest_defeated_animation);
            break;
        case 1:
            Set_Picture_Frame(conquest_defeated_animation, 0);
            Draw_Picture(66, 16, conquest_defeated_animation);
            Draw_Picture(66, 16, conquest_defeated_animation);
            break;
        case 2:
            Set_Picture_Frame(conquest_defeated_animation, 0);
            Draw_Picture(66, 16, conquest_defeated_animation);
            Draw_Picture(66, 16, conquest_defeated_animation);
            Draw_Picture(66, 16, conquest_defeated_animation);
            break;
        case 3:
            Set_Picture_Frame(conquest_defeated_animation, 0);
            Draw_Picture(66, 16, conquest_defeated_animation);
            Draw_Picture(66, 16, conquest_defeated_animation);
            Draw_Picture(66, 16, conquest_defeated_animation);
            Draw_Picture(66, 16, conquest_defeated_animation);
            break;
        }
    }
    Draw_Clipped_Picture(208, 60, conquest_conqueror_picture);
    Draw_Clipped_Picture(100, 120, conquest_front_picture);
}

/*
 * Conquest scene frames 11 to 18: draws the next frame of the conquest animation (CONQUEST 17) over
 * the defeated wizard's lab, with the conqueror and the picture in front of them (nothing for raiders).
 */
int far Draw_Conquest_Animation(void)
{
    if (conquest_conqueror == PLAYER_NEUTRAL) {
        return 0;
    }
    Draw_Picture(69, 75, conquest_lab_picture);
    Draw_EMM_Animation();
    Draw_Clipped_Picture(208, 60, conquest_conqueror_picture);
    Draw_Clipped_Picture(100, 120, conquest_front_picture);
}

/*
 * Conquest scene: draws the conqueror (none for raiders) with the pictures behind and in front of
 * them where they stop after sliding in; for raiders from frame 7 on.
 */
void far Draw_Conqueror_Arrived(void)
{
    Draw_Clipped_Picture(252, 88, conquest_back_picture);
    if (conquest_conqueror != PLAYER_NEUTRAL) {
        Draw_Clipped_Picture(208, 60, conquest_conqueror_picture);
    }
    Draw_Clipped_Picture(100, 120, conquest_front_picture);
}

/* Returns 1 if every opponent of the human player (players 1 to num_players - 1) is defeated:
   none still has an active fortress or holds a city; otherwise 0. */
int far All_Opponents_Defeated(void)
{
    int city;
    int cities_held;
    register int player;
    int opponents_left;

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

/*
 * Shows the victory scene of player, who has won the game: their portrait over the WIN background with
 * the victory speech; a click, Esc or 91 frames end it.
 */
void far Show_Victory_Scene(int player)
{
    int done;
    int input;
    int click_area;
    int music;
    register int entry; /* WIN entry drawn at the bottom left, by player's portrait */
    register int pic;   /* also the MUSIC entry */

    Save_World_Data_Space();
    city_list = (struct City_Data far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(world_data_space, 0x2CA));
    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Load_Palette(5, -1);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    pic = Load_LBX_Entry_Into_Space("WIN", 0, screen_space);
    Draw_Picture(0, 0, pic);
    switch (wizard_records[player].portrait) {
    case PORTRAIT_RAVEN:
        entry = 20;
        break;
    case PORTRAIT_SHAREE:
        entry = 19;
        break;
    case PORTRAIT_OBERIC:
        entry = 21;
        break;
    case PORTRAIT_SSSRA:
        entry = 22;
        break;
    case PORTRAIT_FREYA:
    case PORTRAIT_ARIEL:
    case PORTRAIT_KALI:
        entry = 18;
        break;
    default:
        entry = 17;
        break;
    }
    pic = Load_LBX_Entry_Into_Space("WIN", entry, screen_space);
    Draw_Picture(22, 143, pic);
    Save_Back_Page_To_Page_2();
    Save_Back_Page_To_Page_3();
    ending_wizard_picture = Load_LBX_Entry_Into_Space("WIN", wizard_records[player].portrait + 3, screen_space);
    win_overlay_picture = Load_LBX_Entry_Into_Space("WIN", 1, world_data_space);
    Open_EMM_Animation("WIN", 2);
    if (settings.background_music == 1) {
        pic = MUSIC_VICTORY;
        music = Load_LBX_Entry_Into_Space("MUSIC", pic, music_buf);
        Play_Music_Or_Sound(music);
    }
    Set_Redraw_Routine(Draw_Victory_Scene_Frame, 4);
    done = 0;
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        click_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == click_area) {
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
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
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
        Draw_Picture(93, 2, ending_wizard_picture);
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
    Draw_String_Centered(160, 180, text_buf);
    scene_frame++;
}

/*
 * Shows the defeat scene of player, who has lost the game: their portrait spinning away over the LOSE
 * animation; a click or 46 frames end it.
 */
void far Show_Defeat_Scene(int player)
{
    int input;
    int click_area;
    int music;
    register int done;

    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Load_Palette(6, -1);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    defeat_frame_idx = 0;
    ending_wizard_picture = Load_LBX_Entry_Into_Space("LOSE", wizard_records[player].portrait + 1, screen_space);
    defeat_scaled_picture = Allocate_Next_Space_Block(screen_space, 0x190);
    Open_EMM_Animation("LOSE", 0);
    if (settings.background_music == 1) {
        music = Load_LBX_Entry_Into_Space("MUSIC", MUSIC_DEFEAT, music_buf);
        Play_Music_Or_Sound(music);
    }
    Set_Redraw_Routine(Draw_Defeat_Scene_Frame, 4);
    done = 0;
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        /* no Esc here, unlike the other scenes */
        click_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
        input = Get_Input();
        if (input == click_area) {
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
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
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
        Scale_Bitmap(defeat_scaled_picture, defeat_frames[defeat_frame_idx].scale,
            defeat_frames[defeat_frame_idx].scale);
        Draw_Rotated_Bitmap(x, y, defeat_frames[defeat_frame_idx].angle, defeat_scaled_picture);
    }
    scene_frame++;
    defeat_frame_idx++;
}

/*
 * Banishes defeated, whose fortress conqueror took: they start casting the Spell of Return and lose
 * half their mana to conqueror. Returns BANISHED_FOR_GOOD, having only set the spell, for a computer wizard too weak
 * to return (skill under 40 or no mana), whom Defeat_Wizard then defeats; else 1 if the human resigns,
 * else 0.
 * Changed in CP 1.60 (W103DIPL, W505DIPL): the other wizards' moods with the conqueror fall by 20
 * under a pact or alliance with the banished, rise by 15 if at war with it and stay with no treaty.
 * Changed in CP 1.60 (W104AI): a banished computer wizard gives up returning with a skill under 25
 * instead of 40.
 * Changed in CP 1.60 (W502FIX): the conqueror also takes the spells of a banished human.
 */
int far Banish_Wizard(int defeated, int conqueror)
{
    int i;
    int resigned;
    int turns;      /* the Spell of Return's cost over the casting skill */
    char space[4];  /* unused */
    char turns_text[50];

    strcpy(space, " ");
    wizard_records[defeated].casting_spell = SPELL_SPELL_OF_RETURN;
    wizard_records[defeated].casting_cost_left = Calculate_Spell_Cost(defeated, SPELL_SPELL_OF_RETURN, 0);
    wizard_records[defeated].casting_cost = Calculate_Spell_Cost(defeated, SPELL_SPELL_OF_RETURN, 0);
    turns = wizard_records[defeated].casting_cost_left / wizard_records[defeated].skill;
    if (defeated != human_player
        && (Calculate_Wizard_Skill(defeated) + Hero_Caster_Skill_Bonus(defeated) < 40
        || wizard_records[defeated].mana < 1)) {
        return BANISHED_FOR_GOOD;
    }
    wizard_fortresses[defeated].active = 0;
    wizard_records[conqueror].fame += 5;
    wizard_records[defeated].mana = wizard_records[defeated].mana / 2;
    Add_Mana(conqueror, wizard_records[defeated].mana);
    Show_Conquest_Scene(defeated, conqueror);
    for (i = 0; i < num_players; i++) {
        if (i != defeated && i != conqueror) {
            Change_Relations(-20, conqueror, i, MESSAGE_WARNS_OF_TROOPS, 0, 0);
        }
    }
    resigned = 0;
    Reset_Screen_Space();
    Redraw_And_Show_Main_Screen();
    Copy_Shown_Page_To_Back_Page();
    if (defeated == human_player) {
        itoa(turns, turns_text, 10);
        strcpy(message_buffer, "There are at least ");
        strcat(message_buffer, turns_text);
        strcat(message_buffer, " turns remaining until you may return. Do you wish to resign?");
        resigned = Show_Confirm_Box(message_buffer);
    } else if (defeated != PLAYER_NEUTRAL) {
        Save_Back_Page_To_Page_2();
        Show_Spell_Of_Return_Scene(defeated);
        Take_Fallen_Wizard_Spells(conqueror, defeated);
    }
    return resigned;
}

/*
 * Shows player, a banished computer wizard, beginning to cast the Spell of Return in a box over the
 * saved screen; a click, Esc or 41 frames end it.
 */
void far Show_Spell_Of_Return_Scene(int player)
{
    int input;
    int click_area;
    char space[4]; /* unused */
    register int done;

    strcpy(space, " ");
    text_buf = Near_Allocate_First(100);
    strcpy(text_buf, wizard_records[player].name);
    strcat(text_buf, " begins casting the Spell Of Return.");
    conquest_defeated_animation = Load_LBX_Entry_Into_Space("VORTEX", 0, screen_space);
    conquest_front_picture = Append_LBX_Entry_To_Space("CMBTFX", 27, screen_space);
    Set_Redraw_Routine(Draw_Spell_Of_Return_Frame, 6);
    scene_frame = 0;
    done = 0;
    scene_frame = 0;
    Set_Input_Delay(3);
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        click_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == click_area) {
            done = -1;
        }
        if (scene_frame > 40) {
            done = -1;
        }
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
    register int x = 51;
    int y = 28;

    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Draw_Picture(x, y, conquest_front_picture);
    Draw_Picture(x + 8, y + 8, conquest_defeated_animation);
    Set_Text_Shadow_Color(0x10);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Background_Color(0xBE);
    Draw_Wrapped_Text(x + 7, y + 114, 165, text_buf, ALIGN_CENTER);
    scene_frame++;
}
