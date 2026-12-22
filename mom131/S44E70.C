/*
 * FUN_44E70: draws the listed units and advances a cyclic counter when the display is active.
 * FUN_44F1A: resets input by calling Set_Mouse_Regions(1, &standard_mouse_regions[0]).
 * FUN_44F2E: returns without doing anything.
 * FUN_44F33: resets g_C044 to zero.
 * FUN_44F3E: periodically checks the music track and updates it when it changes.
 * FUN_44F71: at turn index min(game_turn - 1, 0x11F) (at least 0) takes the highest and lowest wizard_records f_362 entry of players 1..num_players-1 and returns 99 if player human_player's is within a tenth of the highest, 101 if within a tenth of a nonzero lowest (taking precedence), else 100.
 * FUN_45064: calls FUN_24A57; when background_music is 1, also stores FUN_44F71's track in background_music_track and plays that "MUSIC" entry (loaded into music_buf) via FUN_2467B.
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
        FUN_4AC47(i, &x, &y, &a, &b);
        FUN_13913(x - 1, y - 1, group_unit_backdrop_pictures[i]);
        FUN_498CB(x, y, unit, cur_group_units[i].selected);
        FUN_49C64(x, y, unit);
    }
    FUN_49897();
    weapon_icon_frame = weapon_icon_frame + 1;
    if (weapon_icon_frame > 3)
        weapon_icon_frame = 0;
}

void far FUN_44F1A(void)
{
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
}

void far FUN_44F2E(void)
{
}

void far FUN_44F33(void)
{
    g_C044 = 0;
}

void far FUN_44F3E(void)
{
    int track;
    if (music_check_turns > 3) {
        music_check_turns = 0;
        track = FUN_44F71();
        if (track != background_music_track)
            FUN_45064();
    } else {
        music_check_turns++;
    }
}

int far FUN_44F71(void)
{
    int result, max;
    int i, min, turn;
    result = 100;
    if (game_turn < 0x120)
        turn = game_turn - 1;
    else
        turn = 0x11F;
    if (turn < 0)
        turn = 0;
    max = 0;
    min = 0xFF;
    for (i = 1; i < num_players; i++) {
        if ((unsigned char)wizard_records[i].historian[turn] > max)
            max = (unsigned char)wizard_records[i].historian[turn];
        if ((unsigned char)wizard_records[i].historian[turn] < min)
            min = (unsigned char)wizard_records[i].historian[turn];
    }
    if (min == 0xFF)
        min = 0;
    if ((unsigned char)wizard_records[human_player].historian[turn] + max / 10 >= max)
        result = 99;
    if (min > 0 && (unsigned char)wizard_records[human_player].historian[turn] - min / 10 <= min)
        result = 101;
    return result;
}

void far FUN_45064(void)
{
    int pic;
    int track;
    if (background_music == 1) {
        FUN_24A57();
        track = FUN_44F71();
        background_music_track = track;
        pic = FUN_08266("MUSIC", track, music_buf);
        FUN_2467B(pic);
    } else {
        FUN_24A57();
    }
}

void far FUN_450AA(int i)
{
    FUN_485E0(human_player);
    FUN_485E9(human_player, &map_view_x, &map_view_y, unit_list[i].plane, unit_list[i].x, unit_list[i].y);
    FUN_4E310();
    FUN_4E3F2();
    all_units_moved = 0;
    FUN_4D9ED();
    FUN_4DCE7(map_view_x, map_view_y, map_plane);
}

void far FUN_45130(void)
{
    FUN_485E0(human_player);
    FUN_485E9(human_player, &map_view_x, &map_view_y, wizard_records[human_player].summoning_circle_plane, wizard_records[human_player].summoning_circle_x, wizard_records[human_player].summoning_circle_y);
    FUN_4E310();
    FUN_4E3F2();
    all_units_moved = 0;
    FUN_4D9ED();
    FUN_4DCE7(map_view_x, map_view_y, map_plane);
}

