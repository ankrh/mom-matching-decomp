/*
 * The Spell of Mastery's screens, for a wizard starting it and for the end of the game it brings; and
 * the screen of units raised from the dead after combat.
 */
#include "GLOBALS.H"
int casting_wizard_picture;
int spell_of_mastery_winner; /* wizard who won by the Spell of Mastery, -1 none */
int losing_wizard_animation;
int mastery_loss_effect_animation;
int raised_unit_picture;
int raise_near_layer_picture;
int raise_far_layer_picture;
int raise_rise_overlay_picture;
int raise_background_picture;

/*
 * Sets up the screen of the human player's loss to another wizard's Spell of Mastery: draws its
 * background, loads the familiar of the player's realm, the effect the wizard is drawn into
 * (mastery_loss_effect_animation) and portrait's two pictures, and words the winner's message.
 */
void far Load_Mastery_Loss_Screen(int portrait)
{
    background_picture = Load_LBX_Entry_Into_Space("spellose", 28, screen_space);
    familiar_picture = Append_LBX_Entry_To_Space("spellose",
        wizard_records[PLAYER_HUMAN].primary_realm + 30, screen_space);
    Load_Picture_Base_Palette(background_picture);
    Apply_Palette();
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, background_picture);
    Save_Back_Page_To_Page_2();
    strcpy(message_buffer, wizard_records[spell_of_mastery_winner].name);
    strcat(message_buffer, " has cast the");
    mastery_loss_effect_animation = Load_LBX_Entry_Into_Space("spellose", 29, screen_space);
    losing_wizard_animation = Append_LBX_Entry_To_Space("spellose", portrait, screen_space);
    wizard_picture = Append_LBX_Entry_To_Space("spellose", portrait + 14, screen_space);
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 900);
}

/*
 * Draws frame animation_frame of the human player's defeat by another wizard's Spell of Mastery:
 * the winner's message over the effect mastery_loss_effect_animation opening beside the player's wizard, who is then
 * warped, shrunk and drawn into it as losing_wizard_animation fades in there and plays.
 */
void far Draw_Spell_Of_Mastery_Loss_Frame(void)
{
    int x;
    int y;
    int w;
    int h;
    int wizard_x;
    int effect_x;
    char font_colors[COLOR_SET_BYTES];
    int i;
    register int lift;

    for (i = 0; i < COLOR_SET_BYTES; i++)
        font_colors[i] = 5;
    Restore_Back_Page_From_Page_2();
    Reset_Picture_Frame(wizard_picture);
    Draw_Picture_To_Bitmap(wizard_picture, work_picture_buf1);
    Get_Bitmap_Solid_Bounds(work_picture_buf1, &x, &y, &w, &h);
    effect_x = x + w / 2 + 35;
    Reset_Picture_Frame(wizard_picture);
    Set_Font_Colors(5, font_colors);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Outline(5, COLOR_SET_CUSTOM, 0, 0);
    Draw_String_Centered(160, 5, message_buffer, 2);
    Draw_String_Centered(160, 25, "Spell of Mastery");
    if (animation_frame < 12) {
        Draw_Picture(61, 68, wizard_picture);
        Set_Picture_Frame(mastery_loss_effect_animation, animation_frame / 2);
        Draw_Picture(effect_x, 34, mastery_loss_effect_animation);
    } else if (animation_frame < 24) {
        Set_Picture_Frame(mastery_loss_effect_animation, 5);
        Draw_Picture(effect_x, 34, mastery_loss_effect_animation);
        wizard_x = 61;  /* unused, but the original stores it */
        lift = -y;
        if ((animation_frame - 12) / 2 < 2) {
            Shear_Bitmap_Columns(x, 0, x + w / 4, lift / 6, work_picture_buf1);
            Shear_Bitmap_Columns(x + w / 4 + 1, lift / 6, x + w / 2, lift / 3, work_picture_buf1);
            Shear_Bitmap_Columns(x + w / 2 + 1, lift / 3, x + w * 3 / 4, lift / 6, work_picture_buf1);
            Shear_Bitmap_Columns(x + w * 3 / 4 + 1, lift / 6, x + w, 0, work_picture_buf1);
        } else if ((animation_frame - 12) / 2 < 4) {
            Shear_Bitmap_Columns(x, 0, x + w / 4, lift / 4, work_picture_buf1);
            Shear_Bitmap_Columns(x + w / 4 + 1, lift / 4, x + w / 2, lift / 2, work_picture_buf1);
            Shear_Bitmap_Columns(x + w / 2 + 1, lift / 2, x + w * 3 / 4, lift / 4, work_picture_buf1);
            Shear_Bitmap_Columns(x + w * 3 / 4 + 1, lift / 4, x + w, 0, work_picture_buf1);
        } else {
            Shear_Bitmap_Columns(x, 0, x + w / 4, lift / 2, work_picture_buf1);
            /* BUG: in the warp's last four frames the second quarter of the player's wizard stays
               down, torn from the lifted pieces beside it, and the column just past its middle is
               lifted half as far again. This piece runs from x + w / 2 + 1 to x + w / 2, not from
               x + w / 4 + 1; Shear_Bitmap_Columns swaps the reversed ends, so it shears only
               columns x + w / 2 and x + w / 2 + 1, and the next piece shears x + w / 2 + 1 again. */
            Shear_Bitmap_Columns(x + w / 2 + 1, lift / 2, x + w / 2, lift, work_picture_buf1);
            Shear_Bitmap_Columns(x + w / 2 + 1, lift, x + w * 3 / 4, lift / 2, work_picture_buf1);
            Shear_Bitmap_Columns(x + w * 3 / 4 + 1, lift / 2, x + w, 0, work_picture_buf1);
        }
        Scale_Bitmap(work_picture_buf1, 100 - (animation_frame - 12) * 6, 100);
        wizard_x = (animation_frame - 12) * 714 / 200 + 61;
        Draw_Bitmap(wizard_x, 68, work_picture_buf1);
        Reset_Picture_Frame(losing_wizard_animation);
        Draw_Picture_To_Bitmap(losing_wizard_animation, work_picture_buf1);
        Dissolve_Bitmap(work_picture_buf1, (animation_frame - 12) * 8);
        Draw_Bitmap(effect_x, 34, work_picture_buf1);
    } else if (animation_frame < 36) {
        Set_Picture_Frame(losing_wizard_animation, (animation_frame - 24) / 2);
        Draw_Picture(effect_x, 34, losing_wizard_animation);
    }
    Draw_Picture(190, 160, familiar_picture);
}

/*
 * Ends the game for the human player, lost to spell_of_mastery_winner's Spell of Mastery: the loss
 * animation, the defeat scene and the Final Score screen, then starts MAGIC.EXE; never returns.
 */
void far Lose_To_Spell_Of_Mastery(void)
{
    Clear_Controls();
    Fade_Music_And_Stop_Sound();
    spell_music = Load_LBX_Entry_Into_Space("music", MUSIC_MASTERY_DEFEAT, music_buf);
    if (settings.background_music == 1)
        Play_Music_Or_Sound(spell_music);
    Fade_Out_4_Steps();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Copy_Shown_Page_To_Back_Page();
    Load_Mastery_Loss_Screen(wizard_records[PLAYER_HUMAN].portrait);
    Set_Redraw_Routine(Draw_Spell_Of_Mastery_Loss_Frame, 2);
    animation_frame = 0;
    screen_transition = TRANSITION_DISSOLVE;
    Set_Draw_To_Back_Page();
    Draw_Spell_Of_Mastery_Loss_Frame();
    Show_Back_Page();
    for (animation_frame = 0; animation_frame < 43; animation_frame++) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Spell_Of_Mastery_Loss_Frame();
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Load_World_Data_Space();
    Show_Defeat_Scene(PLAYER_HUMAN);
    Run_Final_Score_Screen();
    Empty_Exit_Hook();
    Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
}

/*
 * Draws a frame of the screen announcing that a wizard has started casting the Spell of Mastery:
 * the "spellscr" animation one frame on, under message_buffer and "Spell of Mastery"; counts the
 * frames in combat_x. Each animation frame only changes the one before, so all of them are redrawn.
 */
void far Draw_Mastery_Started_Frame(void)
{
    int frame;
    int frames_to_draw;

    frames_to_draw = Get_EMM_Animation_Frame();
    frames_to_draw = frames_to_draw + 1;
    Set_EMM_Animation_Frame(0);
    Set_Draw_To_Back_Page();
    for (frame = 0; frame < frames_to_draw; frame++)
        Draw_EMM_Animation();
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Outline(5, 5, 0, 0);
    Draw_String_Centered(160, 160, message_buffer, 2);
    Draw_String_Centered(160, 180, "Spell of Mastery");
    combat_x++;
}

/*
 * Shows the screen announcing that wizard player has started casting the Spell of Mastery: its
 * music and "spellscr" animations for 200 frames or until a click or escape, then the main screen.
 */
void far Show_Mastery_Started_Screen(int player)
{
    int key;

    Disable_Redraw_Routine();
    Fade_Music_And_Stop_Sound();
    strcpy(message_buffer, wizard_records[player].name);
    strcat(message_buffer, " has started casting the");
    spell_music = Load_LBX_Entry_Into_Space("music", MUSIC_SPELL_OF_MASTERY, music_buf);
    Open_EMM_Animation("spellscr", 67);
    hovered_spell_screen_control = 67;
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Fade_Out_4_Steps();
    Set_Draw_To_Shown_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Copy_Shown_Page_To_Back_Page();
    Draw_Controls_And_Flip();
    Load_Palette(4, -1);
    Set_Draw_To_Back_Page();
    Draw_Mastery_Started_Frame();
    Draw_Controls_And_Flip();
    Fade_In_4_Steps();
    Set_Redraw_Routine(Draw_Mastery_Started_Frame, 2);
    if (settings.background_music == 1)
        Play_Music_Or_Sound(spell_music);
    Clear_Controls();
    key = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    for (combat_x = 0; combat_x < 200 && Get_Input() != key; ) {
        if (combat_x == 17)
            Open_EMM_Animation("spellscr", 68);
        else if (combat_x == 33)
            Open_EMM_Animation("spellscr", 69);
        else if (combat_x == 49)
            Open_EMM_Animation("spellscr", 70);
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Mastery_Started_Frame();
        Draw_Controls_And_Flip();
        Wait_Ticks_After_Mark(3);
    }
    Fade_Music_And_Stop_Sound();
    Play_Background_Music();
    Fade_Out_4_Steps();
    Load_Palette(0, -1);
    Reset_Screen_Space();
    Set_Redraw_Routine(Redraw_Main_Screen, 2);
    /* a computer wizard's casting comes during its turn: back to the wait pointer, not the arrow */
    Set_Mouse_Regions(1, player ? &standard_mouse_regions[2] : &standard_mouse_regions[0]);
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Draw_Controls_And_Flip();
    Copy_Shown_Page_To_Back_Page();
    Fade_In_4_Steps();
}

/*
 * Sets up the Spell of Mastery screen: draws the wizard's lab behind it and loads the casting
 * wizard spell_of_mastery_wizard's portrait and the pictures drawn over the lab.
 */
void far Load_Spell_Of_Mastery_Screen(void)
{
    Set_Draw_To_Back_Page();
    wizlab_background = Load_LBX_Entry_Into_Space("wizlab", 19, screen_space);
    Draw_Picture(0, 0, wizlab_background);
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    lab_overlay_picture = Load_LBX_Entry_Into_Space("splmastr", 29, screen_space);
    casting_wizard_picture = Load_LBX_Entry_Into_Space("splmastr",
        wizard_records[spell_of_mastery_wizard].portrait + 14, world_data_space);
    mastery_transition_animation = Append_LBX_Entry_To_Space("splmastr", 28, world_data_space);
}

/*
 * Draws frame animation_frame of the Spell of Mastery screen: the casting wizard animating in and
 * out each 60 frames, while each wizard from wizard_records[1] on who is not banished is shown in
 * turn in a "splmastr" animation.
 */
void far Draw_Spell_Of_Mastery_Frame(void)
{
    Restore_Back_Page_From_Page_2();
    Draw_Picture(90, 0, lab_overlay_picture);
    if (animation_frame > 6) {
        if ((animation_frame - 6) % 60 < 10)
            Set_Picture_Frame(casting_wizard_picture, ((animation_frame - 6) % 60) / 2);
        else if ((animation_frame - 6) % 60 > 50)
            Set_Picture_Frame(casting_wizard_picture, (60 - (animation_frame - 6) % 60) / 2);
        else
            Set_Picture_Frame(casting_wizard_picture, 4);
        Draw_Picture(69, 75, casting_wizard_picture);
        /* BUG: when the human player casts the Spell of Mastery with any opponent banished, the
         * last 6 frames (5 when every one is) still show the opening of a stray wizard's portrait
         * animation, that of the wizard record after the players': the small orb that starts an
         * opponent's turn, under its flash, no face yet. This test counts banished wizards, which
         * End_Game_By_Spell_Of_Mastery leaves out of its frames, so it still draws the animation
         * that routine opens at frames - 6. */
        if (animation_frame < (num_players - 1) * 60 + 6) {
            Draw_EMM_Animation();
            if ((animation_frame - 6) % 60 < 9)
                Draw_Picture(95, 55, mastery_transition_animation);
        }
    } else {
        Reset_Picture_Frame(casting_wizard_picture);
        Draw_Picture(69, 75, casting_wizard_picture);
    }
}

/*
 * Ends the game by caster's Spell of Mastery: a computer wizard's beats the human player
 * (Lose_To_Spell_Of_Mastery); the human's shows each opponent not banished in turn, then the
 * victory scene, the Final Score screen and MAGIC.EXE; never returns.
 */
void far End_Game_By_Spell_Of_Mastery(int caster)
{
    register int shown_wizard;
    int opponent;
    int key;
    int frames;

    spell_of_mastery_winner = caster;
    Save_World_Data_Space();
    Disable_Redraw_Routine();
    if (caster != PLAYER_HUMAN)
        Lose_To_Spell_Of_Mastery();
    animation_frame = 0;
    spell_of_mastery_wizard = caster;
    Fade_Music_And_Stop_Sound();
    spell_music = Load_LBX_Entry_Into_Space("music", MUSIC_SPELL_OF_MASTERY, music_buf);
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Fade_Out_4_Steps();
    Load_Spell_Of_Mastery_Screen();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Copy_Shown_Page_To_Back_Page();
    Set_Draw_To_Back_Page();
    Draw_Spell_Of_Mastery_Frame();
    Draw_Controls_And_Flip();
    Fade_In_4_Steps();
    if (settings.background_music == 1)
        Play_Music_Or_Sound(spell_music);
    Clear_Controls();
    key = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    /* 60 frames for each opponent not banished (casting the Spell of Return), 12 more */
    frames = (num_players - 1) * 60 + 12;
    for (opponent = 1; opponent < num_players; opponent++)
        if (wizard_records[opponent].casting_spell == SPELL_SPELL_OF_RETURN)
            frames -= 60;
    shown_wizard = 0;
    for (animation_frame = 0; animation_frame < frames && Get_Input() != key; animation_frame++) {
        /* this also comes at frames - 6, past the last opponent shown: see the BUG in
         * Draw_Spell_Of_Mastery_Frame */
        if ((animation_frame - 6) % 60 == 0) {
            while (wizard_records[++shown_wizard].casting_spell == SPELL_SPELL_OF_RETURN)
                ;
            Open_EMM_Animation("splmastr", wizard_records[shown_wizard].portrait);
            Reset_Picture_Frame(mastery_transition_animation);
        }
        if (animation_frame == frames - 6) {
            Undo_Space_To_Mark(screen_space);
            Mark_Space(screen_space);
            lab_overlay_picture = Load_LBX_Entry_Into_Space("splmastr", 31, screen_space);
        }
        /* BUG: when the human player casts the Spell of Mastery with every opponent banished, the
         * closing picture over the lab shows for one frame only, and the one shown while
         * opponents pass takes its place for the last five. frames is then 12, so the closing
         * picture (entry 31) loads at frames - 6 = 6, and entry 30, loaded here at 7,
         * replaces it. */
        if (animation_frame == 7)
            lab_overlay_picture = Load_LBX_Entry_Into_Space("splmastr", 30, screen_space);
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Spell_Of_Mastery_Frame();
        Draw_Controls_And_Flip();
        Wait_Ticks_After_Mark(3);
    }
    Fade_Music_And_Stop_Sound();
    Play_Background_Music();
    Fade_Out_4_Steps();
    Load_Palette(0, -1);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Controls_And_Flip();
    Copy_Shown_Page_To_Back_Page();
    Fade_In_4_Steps();
    Load_World_Data_Space();
    Show_Victory_Scene(PLAYER_HUMAN);
    Run_Final_Score_Screen();
    Empty_Exit_Hook();
    Run_Game_Program("MAGIC.EXE", "JENNY", "", "");
}

/*
 * Loads the pictures of the screen of units raised from the dead after combat: its background,
 * the layers rising out of the ground and the "Monster" picture of unit_type (Zombies, or the
 * units' creator; RAISED_BY_ITEM, has its own picture, and the types below 10, which no caller
 * passes, share another). Marks screen_space first, for the caller to free them.
 */
void far Load_Raise_Undead_Pictures(int unit_type)
{
    Mark_Space(screen_space);
    raise_background_picture = Append_LBX_Entry_To_Space("cmbtfx", 27, screen_space);
    raise_rise_overlay_picture = Append_LBX_Entry_To_Space("cmbtfx", 29, screen_space);
    raise_far_layer_picture = Append_LBX_Entry_To_Space("cmbtfx", 30, screen_space);
    raise_near_layer_picture = Append_LBX_Entry_To_Space("cmbtfx", 31, screen_space);
    /* Magic Spirit's unit is the first fantastic unit, Monster entry 0 */
    if (unit_type > RAISED_BY_ITEM)
        raised_unit_picture = Append_LBX_Entry_To_Space("Monster",
            unit_type - spell_data[SPELL_MAGIC_SPIRIT].effect.w, screen_space);
    else if (unit_type == RAISED_BY_ITEM)
        raised_unit_picture = Append_LBX_Entry_To_Space("Monster", 46, screen_space);
    else
        raised_unit_picture = Append_LBX_Entry_To_Space("Monster", 47, screen_space);
}

/*
 * Draws frame animation_frame of fallen units raised as undead after combat: the scene's layers
 * raise_far_layer_picture and raise_near_layer_picture (under raise_rise_overlay_picture) and the raised
 * unit's picture climb out of the ground over rise_frames frames, with message_buffer below.
 */
void far Draw_Raise_Undead_Frame(void)
{
    int x = 70;
    register int y = 14;
    int rise_frames = 40;

    Restore_Back_Page_From_Page_2();
    Draw_Picture(x, y, raise_background_picture);
    Set_Window(0, 0, SCREEN_WIDTH - 1, y + 109);
    if (animation_frame < rise_frames) {
        Draw_Clipped_Picture(x, y + 17 - animation_frame * 17 / rise_frames, raise_far_layer_picture);
        Draw_Clipped_Picture(x, y + 40 - animation_frame * 40 / rise_frames, raise_near_layer_picture);
        Draw_Picture(x, y, raise_rise_overlay_picture);
        Draw_Clipped_Picture(x + 78, y + 110 - animation_frame * 80 / rise_frames, raised_unit_picture);
    } else {
        Draw_Picture(x, y, raise_far_layer_picture);
        Draw_Picture(x, y, raise_near_layer_picture);
        Draw_Picture(x + 78, y + 30, raised_unit_picture);
    }
    Reset_Window();
    Set_Text_Shadow_Color(0x10);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Background_Color(0xBE);
    Draw_Wrapped_Text(x + 7, y + 114, 165, message_buffer, ALIGN_CENTER);
}

/*
 * Shows fallen units rising as undead after combat, message_buffer under unit_type's picture (as
 * for Load_Raise_Undead_Pictures), for 100 frames or until a click or escape, then frees the pictures.
 */
void far Show_Raise_Undead_Screen(int unit_type)
{
    int input;
    int key;
    int done;

    Load_Raise_Undead_Pictures(unit_type);
    animation_frame = 0;  /* the loop sets it again; the original stores it twice */
    Set_Redraw_Routine(Draw_Raise_Undead_Frame, 2);
    Clear_Controls();
    key = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    done = 0;
    for (animation_frame = 0; animation_frame < 100 && !done; animation_frame++) {
        Mark_Time();
        input = Get_Input();
        if (input == key)
            done = 1;
        if (!done) {
            Set_Draw_To_Back_Page();
            Draw_Raise_Undead_Frame();
            Show_Back_Page();
        }
        Wait_Ticks_After_Mark(2);
    }
    Undo_Space_To_Mark(screen_space);
}
