/*
 * FUN_44E70: draws the listed units and advances a cyclic counter when the display is active.
 * Set_Standard_Cursor: sets the standard mouse cursor (standard_mouse_regions[0]: shape 1) over the whole screen.
 * FUN_44F2E: does nothing (called by FUN_46AAC while g_C044 is 0).
 * FUN_44F33: clears g_C044; nothing calls it.
 * FUN_44F3E: periodically checks the music track and updates it when it changes.
 * Pick_Background_Music_Track: picks the MUSIC.LBX background track from the human player's last Historian score against the AI wizards' highest and lowest: 99 within a tenth of the highest, 101 within a tenth of a nonzero lowest (taking precedence), else 100.
 * FUN_45064: calls Fade_Music_And_Stop_Sound; when background_music is 1, also stores Pick_Background_Music_Track's track in background_music_track and plays that "MUSIC" entry (loaded into music_buf) via FUN_2467B.
 * FUN_450AA: selects a location from unit_list, refreshes state and displays it.
 * FUN_45130: selects the current player's stored location, refreshes state and displays it.
 */
#include "MOM.H"
int background_music_track; /* MUSIC.LBX entry last played: 99 leading, 100 middle, 101 trailing */
int music_check_turns = 0; /* turns since the last check, 0..4 */
int far FUN_44E70(void)
{
    int x, y, a, b;
    int i, unit;
    if (cur_unit == -1 || num_cur_group_units == 0)
        return 0;
    for (i = 0; i < num_cur_group_units; i++) {
        unit = cur_group_units[i].unit;
        Get_Group_Unit_Box(i, &x, &y, &a, &b);
        FUN_13913(x - 1, y - 1, group_unit_backdrop_pictures[i]);
        FUN_498CB(x, y, unit, cur_group_units[i].selected);
        FUN_49C64(x, y, unit);
    }
    Step_Unit_Glow();
    weapon_icon_frame = weapon_icon_frame + 1;
    if (weapon_icon_frame > 3)
        weapon_icon_frame = 0;
}

/* Sets the standard mouse cursor, shape 1, over the whole screen; FUN_42F20 calls it to restore
   the cursor after it redraws the map or returns from another screen. */
void far Set_Standard_Cursor(void)
{
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
}

/* Does nothing; FUN_46AAC calls it while g_C044 is 0. */
void far FUN_44F2E(void)
{
}

/* Clears g_C044; nothing calls it. */
void far FUN_44F33(void)
{
    g_C044 = 0;
}

void far FUN_44F3E(void)
{
    int track;
    if (music_check_turns > 3) {
        music_check_turns = 0;
        track = Pick_Background_Music_Track();
        if (track != background_music_track)
            FUN_45064();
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
    track = 100;
    if (game_turn < 0x120)
        turn = game_turn - 1;
    else
        turn = 0x11F;   /* the last entry of historian[] */
    if (turn < 0)
        turn = 0;
    highest = 0;
    lowest = 0xFF;
    for (i = 1; i < num_players; i++) {
        if ((unsigned char)wizard_records[i].historian[turn] > highest)
            highest = (unsigned char)wizard_records[i].historian[turn];
        if ((unsigned char)wizard_records[i].historian[turn] < lowest)
            lowest = (unsigned char)wizard_records[i].historian[turn];
    }
    if (lowest == 0xFF)
        lowest = 0;
    if ((unsigned char)wizard_records[human_player].historian[turn] + highest / 10 >= highest)
        track = 99;
    if (lowest > 0 && (unsigned char)wizard_records[human_player].historian[turn] - lowest / 10 <= lowest)
        track = 101;
    return track;
}

void far FUN_45064(void)
{
    int pic;
    int track;
    if (background_music == 1) {
        Fade_Music_And_Stop_Sound();
        track = Pick_Background_Music_Track();
        background_music_track = track;
        pic = FUN_08266("MUSIC", track, music_buf);
        FUN_2467B(pic);
    } else {
        Fade_Music_And_Stop_Sound();
    }
}

void far FUN_450AA(int i)
{
    FUN_485E0(human_player);
    FUN_485E9(human_player, &map_view_x, &map_view_y, unit_list[i].plane, unit_list[i].x, unit_list[i].y);
    FUN_4E310();
    Clear_Group_Draw_Priority();
    all_units_moved = 0;
    Start_Group_Blink();
    FUN_4DCE7(map_view_x, map_view_y, map_plane);
}

void far FUN_45130(void)
{
    FUN_485E0(human_player);
    FUN_485E9(human_player, &map_view_x, &map_view_y, wizard_records[human_player].summoning_circle_plane, wizard_records[human_player].summoning_circle_x, wizard_records[human_player].summoning_circle_y);
    FUN_4E310();
    Clear_Group_Draw_Priority();
    all_units_moved = 0;
    Start_Group_Blink();
    FUN_4DCE7(map_view_x, map_view_y, map_plane);
}

