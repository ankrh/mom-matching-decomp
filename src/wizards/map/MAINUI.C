/*
 * Small parts of the overland main screen: the group window, the mouse cursor, the background music,
 * and picking a group by its unit or at the Summoning Circle.
 */
#include "GLOBALS.H"
int background_music_track; /* the background music last played, a MUSIC_ constant */
int music_check_turns = 0; /* turns since the last check, 0..4 */

/* Draws each unit of the current group in the main screen's group window, on its backdrop, with its
   banner, damage, level and weapon, then steps the glow and weapon icon animations. Returns 0 when
   there is no group, else nothing. Draw_Main_Screen passes the window's corner, group_grid_left and
   group_grid_top, but the boxes come from Get_Group_Unit_Box, which reads those globals itself. */
int far Draw_Group_Units(int unused_grid_left, int unused_grid_top)
{
    int left, top, right, bottom;
    int i, unit;

    if (cur_unit == -1 || num_cur_group_units == 0)
        return 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        Get_Group_Unit_Box(i, &left, &top, &right, &bottom);
        Draw_Picture(left - 1, top - 1, group_unit_backdrop_pictures[i]);
        Draw_Unit_With_Banner(left, top, unit, cur_group_units[i].selected);
        Draw_Unit_Damage_Level_Weapon(left, top, unit);
    }
    Step_Unit_Glow();
    weapon_icon_frame = weapon_icon_frame + 1;
    if (weapon_icon_frame > 3)
        weapon_icon_frame = 0;
}

/* Sets the standard mouse cursor, shape 1, over the whole screen; Run_Main_Screen calls it to restore
   the cursor after it redraws the map or returns from another screen. */
void far Set_Standard_Cursor(void)
{
    Set_Mouse_Regions(1, standard_mouse_regions);
}

/* Does nothing; Move_Group_To_Square calls it as a group sets off while group_move_started is 0, as it always is:
   nothing sets it to anything else. */
void far Empty_Group_Move_Start_Hook(void)
{
}

/* Clears group_move_started; nothing calls it. */
void far Unused_Rearm_Group_Move_Hook(void)
{
    group_move_started = 0;
}

/* At the end of a turn, every fifth turn, restarts the background music when the player's
   Historian standing calls for another track. */
void far Check_Background_Music(void)
{
    int track;

    if (music_check_turns > 3) {
        music_check_turns = 0;
        track = Pick_Background_Music_Track();
        if (track != background_music_track)
            Play_Background_Music();
    } else {
        music_check_turns++;
    }
}

/* The MUSIC.LBX background track for the human player's last Historian score against the
   AI wizards': 99 within a tenth of the highest, 101 within a tenth of a nonzero lowest
   (taking precedence), else 100. */
int far Pick_Background_Music_Track(void)
{
    int track, highest;
    int i, lowest, turn;

    track = MUSIC_BACKGROUND_NEUTRAL;
    if (game_turn < HISTORIAN_TURNS)
        turn = game_turn - 1;
    else
        turn = HISTORIAN_TURNS - 1;   /* the last entry of historian[] */
    if (turn < 0)
        turn = 0;
    highest = 0;
    lowest = 0xFF;
    for (i = 1; i < num_players; i++) {
        if (wizard_records[i].historian[turn] > highest)
            highest = wizard_records[i].historian[turn];
        if (wizard_records[i].historian[turn] < lowest)
            lowest = wizard_records[i].historian[turn];
    }
    if (lowest == 0xFF)
        lowest = 0;
    if (wizard_records[human_player].historian[turn] + highest / 10 >= highest)
        track = MUSIC_BACKGROUND_GOOD;
    if (lowest > 0 && wizard_records[human_player].historian[turn] - lowest / 10 <= lowest)
        track = MUSIC_BACKGROUND_BAD;
    return track;
}

/* Fades out the music and, with the Background Music option on, plays the background track
   Pick_Background_Music_Track chooses from MUSIC.LBX. */
void far Play_Background_Music(void)
{
    int music;
    int track;

    /* the fade written in both branches: the game's bytes call it twice */
    if (settings.background_music == 1) {
        Fade_Music_And_Stop_Sound();
        track = Pick_Background_Music_Track();
        background_music_track = track;
        music = Load_LBX_Entry_Into_Space("MUSIC", track, music_buf);
        Play_Music_Or_Sound(music);
    } else {
        Fade_Music_And_Stop_Sound();
    }
}

/* Selects the human player's group on the unit's square, brings it into the map view and
   starts it blinking. */
void far Select_Group_Of_Unit(int unit)
{
    Empty_Player_Group_Hook(human_player);
    /* BUG: after the human player summons a unit or gains a hero by Summon Hero, Summon Champion,
       Incarnation or Resurrection, the new unit is not selected: the group selected, and brought
       into the map view, is the player's group on the square of some other unit, or none. Every
       caller (Cast_Summon_Hero_Or_Champion, Cast_Incarnation, Cast_Resurrection, Cast_Overland_Spell)
       sets only map_focus_x, map_focus_y and map_plane and passes no unit, so unit is a stray word
       of the caller's stack. Fixed in CP 1.60 (W564FIX). */
    Select_Group_At_Square(human_player, &map_view_x, &map_view_y, unit_list[unit].plane, unit_list[unit].x,
        unit_list[unit].y);
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    all_units_moved = 0;
    Start_Group_Blink();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
}

/* Selects the human player's group at their Summoning Circle, brings it into the map view and
   starts it blinking; done after units are lost so that no dead group stays selected. */
void far Select_Summoning_Circle_Group(void)
{
    Empty_Player_Group_Hook(human_player);
    Select_Group_At_Square(human_player, &map_view_x, &map_view_y,
        wizard_records[human_player].summoning_circle_plane,
        wizard_records[human_player].summoning_circle_x, wizard_records[human_player].summoning_circle_y);
    Set_Unit_Draw_Priorities();
    Clear_Group_Draw_Priority();
    all_units_moved = 0;
    Start_Group_Blink();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
}
