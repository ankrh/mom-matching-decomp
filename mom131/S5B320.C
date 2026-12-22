/*
 * FUN_5B320: founds an outpost (new city_list record) at x, y, plane for owner and race, naming it via the new outpost screen for the human player; returns 1 on success, 0 if the site is invalid or no record is free.
 * FUN_5B593: runs the new outpost screen's input loop: unit and spell clicks, list scrolling and cancel.
 * FUN_5B9BC: draws the new outpost screen, including its units, population and name.
 * FUN_5BC07: allocates the segment's buffers (text_buf, text_part_buf, city_spell_list, city_spell_owners, city_spell_controls) and calls FUN_07D1E(screen_space, 1).
 * Get_Outpost_Unit_Box: gives the box of the idx-th unit in the outpost screen's grid of units.
 * FUN_5BCC9: lets the player type a name for record idx of city_list, keeping the old name if the new one is empty.
 * FUN_5BE73: draws the New Outpost label over its background.
 * City_Site_Problem: whether a city may be built on a square: 0, or why not (water, lair, tower, node, another city within 3 squares).
 * FUN_5C048: updates each record's visibility for the given player.
 */
#include "MOM.H"
int g_C2A6;
int outpost_just_founded; /* 1 just founded (no unit controls), 0 viewing an existing outpost */
int num_outpost_units;
int outpost_units[10]; /* unit_list indices */
int far FUN_5B320(int x, int y, int plane, int race, int owner, int unit)
{
    int result, music;
    int city, i;

    result = City_Site_Problem(x, y, plane);
    if (result == 0) {
        if (Add_City() == 1) {
            Remove_Unit(unit, 1);
            city = city_count - 1;
            cur_city = city;
            city_list[city].population_tens = 3;
            city_list[city].x = x;
            city_list[city].y = y;
            city_list[city].plane = plane;
            city_list[city].owner = owner;
            city_list[city].race = race;
            if (owner == human_player) {
                Fade_Music_And_Stop_Sound();
                if (event_music == 1) {
                    music = FUN_08266("MUSIC", 0x6b, music_buf);
                    FUN_2467B(music);
                }
                FUN_5B593(1, -1, -1);
                FUN_5BCC9(cur_city, owner);
                FUN_45064();
                Explore_Scouting_Range(x, y, plane, 2);
            } else {
                FUN_C5229(city_list[city].race, &city_list[city]);
            }
            for (i = 0; i < num_players; i++) {
                if (wizard_records[i].enchantments[23] > 0) {
                    if (i == human_player)
                        Explore_Scouting_Range(x, y, plane, 1);
                    else
                        Far_Set_Bit(i, &city_list[city].known_to_wizards);
                }
            }
            city_list[city].x = x;
            city_list[city].y = y;
            city_list[city].plane = plane;
            city_list[city].owner = owner;
            city_list[city].race = race;
            FUN_BFDD7();
            FUN_95BA0(city);
            FUN_BFB90(x, y, plane);
            FUN_C2D99();
            FUN_C56FA();
            result = 1;
        } else {
            if (owner == human_player)
                FUN_CF636("No more outposts may be built.");
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}

void far FUN_5B593(int p1, int p2, int p3)
{
    int i, input;
    int done, cancel, x1, y1, x2, y2, x, y, redraw;

    redraw = 0;
    screen_transition = 0;
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    FUN_06DC3();
    Save_Back_Page_To_Page_2();
    x = 30;
    y = 50;
    outpost_just_founded = p1;
    num_outpost_units = 0;
    List_City_Garrison(cur_city, &num_outpost_units, outpost_units);
    FUN_5BC07();
    Fill_City_Spell_List();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_5B9BC, 1);
    Clear_Help_Regions();
    FUN_7B54B();
    g_C2A6 = 0;
    Set_Input_Delay(1);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        for (i = 0; i < 9; i++) group_unit_controls[i] = -100;
        if (outpost_just_founded == 0) {
            for (i = 0; i < num_outpost_units; i++) {
                Get_Outpost_Unit_Box(i, &x1, &y1, &x2, &y2);
                group_unit_controls[i] = Add_Click_Area(x1, y1, x2, y2, "", -1);
            }
        }
        FUN_3FEF6(x + 0x72, y + 0x36);
        cancel = Add_Click_Area(0, 0, 0x13f, 0xc7, "\033", -1);
        input = FUN_1FC38();
        if (input == cancel) {
            FUN_071FF();
            done = -1;
        }
        for (i = 0; i < num_shown_city_spells; i++) {
            if (((int *)city_spell_controls)[i] == input && ((int *)city_spell_owners)[first_shown_city_spell + i] == human_player) {
                FUN_071FF();
                Clear_Help_Regions();
                strcpy(text_buf, "Do you wish to turn off the \002");
                strcat(text_buf, city_spell_names[((int *)city_spell_list)[first_shown_city_spell + i]]);
                strcat(text_buf, "\001 spell?");
                if (FUN_CF300(text_buf) == 1) {
                    Remove_City_Spell(cur_city, ((int *)city_spell_list)[first_shown_city_spell + i]);
                    List_City_Spells(cur_city, city_spell_list, city_spell_owners, &num_city_spells);
                    city_spells_scroll = 0;
                    if (num_city_spells > 6)
                        city_spells_scroll = 1;
                    else
                        first_shown_city_spell = 0;
                }
                Disable_Redraw_Routine();
                Set_Redraw_Routine(FUN_5B9BC, 1);
                redraw = 1;
                Reset_Map_Draw();
                Clear_Help_Regions();
                FUN_7B54B();
                break;
            }
        }
        if (input == city_spells_up_control) {
            FUN_071FF();
            first_shown_city_spell -= 6;
            if (first_shown_city_spell < 0) first_shown_city_spell = num_city_spells / 6 * 6;
            redraw = 1;
        }
        if (input == city_spells_down_control) {
            FUN_071FF();
            first_shown_city_spell += 6;
            if (first_shown_city_spell >= num_city_spells) first_shown_city_spell = 0;
            redraw = 1;
        }
        for (i = 0; i < num_outpost_units; i++) {
            if (group_unit_controls[i] == input) {
                FUN_071FF();
                if (city_list[cur_city].owner == human_player) {
                    map_focus_x = city_list[cur_city].x;
                    map_focus_y = city_list[cur_city].y;
                    FUN_485E9(human_player, &map_view_x, &map_view_y, map_plane, map_focus_x, map_focus_y);
                }
                done = -1;
                break;
            }
        }
        for (i = 0; i < num_outpost_units; i++) {
            if (-group_unit_controls[i] == input) {
                FUN_071FF();
                Clear_Help_Regions();
                Get_Outpost_Unit_Box(i, &x1, &y1, &x2, &y2);
                FUN_49323(outpost_units[i], x1 + 1, y1 + 1, x2 + 1, y2 + 1);
                FUN_5BC07();
                Disable_Redraw_Routine();
                Set_Redraw_Routine(FUN_5B9BC, 1);
                Clear_Help_Regions();
                FUN_7B54B();
                redraw = 1;
                break;
            }
        }
        if (done == 0 && redraw == 0) {
            Restore_Back_Page_From_Page_2();
            FUN_5B9BC();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    screen_transition = 3;
}

void far FUN_5B9BC(void)
{
    int x, y, x1, y1, x2, y2, count, race;
    char colors[6];
    int i;

    x = 30;
    y = 50;
    Reset_Window();
    help_regions[0].help_entry = race_types[city_list[cur_city].race].house_type + 0x1f8;
    Set_Draw_To_Back_Page();
    FUN_13913(x, y, outpost_background_picture);
    FUN_CA3D8(cur_city, x + 185, y + 30);
    Reset_Window();
    if (num_outpost_units > 0) help_regions[1].help_entry = -1;
    else help_regions[1].help_entry = 0x1f6;
    for (i = 0; i < num_outpost_units; i++) {
        Get_Outpost_Unit_Box(i, &x1, &y1, &x2, &y2);
        FUN_49959(x1, y1, outpost_units[i], 1);
    }
    race = race_types[city_list[cur_city].race].house_type;
    count = Outpost_Population(cur_city);
    for (i = 0; i < 10; i++) {
        x1 = x + i * 14 + 8;
        y1 = y + 31;
        if (i < count) FUN_13913(x1, y1, outpost_full_house_pictures[race]);
        else FUN_13913(x1, y1, outpost_empty_house_pictures[race]);
    }
    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    Set_Text_Background_Color(26);
    Set_Text_Shadow_Color(1);
    if (outpost_just_founded == 1) Draw_String_Centered(x + 124, y + 6, "New Outpost Founded");
    else {
        strcpy(text_buf, "Outpost Of ");
        Far_String_Copy(text_part_buf, 0, &city_list[cur_city]);
        strcat(text_buf, text_part_buf);
        Draw_String_Centered(x + 124, y + 6, text_buf);
    }
    FUN_3FDDD(x + 114, y + 54);
    colors[0] = 0xbe;
    colors[1] = 0xb3;
    Set_Font_Colors(0, colors);
    Set_Text_Shadow_Color(19);
    Set_Font_Style_Shadow_Down(1, 15, 0, 0);
    Draw_String(x + 6, y + 23, race_types[city_list[cur_city].race].name);
}

void far FUN_5BC07(void)
{
    int r;

    text_buf = FUN_07AD2(100);
    text_part_buf = FUN_07B09(100);
    city_spell_list = FUN_07B09(52);
    city_spell_owners = FUN_07B09(52);
    city_spell_controls = FUN_07B09(52);
    r = FUN_07D1E(screen_space, 1);
}

/* Gives the box of the idx-th unit in the outpost screen's grid of units, five to a row;
   the screen's window is at 30, 50. */
void far Get_Outpost_Unit_Box(int idx, int *x1, int *y1, int *x2, int *y2)
{
    int x, y;
    x = 30;
    y = 50;
    *x1 = x + (idx % 5) * 20 + 6;
    *y1 = y + (idx / 5) * 24 + 53;
    *x2 = *x1 + 17;
    *y2 = *y1 + 15;
}

void far FUN_5BCC9(int idx)
{
    int result, x, y;
    char name[16];
    char old[16];
    char colors[14];

    screen_transition = 0;
    colors[0] = 'a';
    colors[1] = 'a';
    colors[2] = 'b';
    colors[3] = 'b';
    colors[4] = 'c';
    colors[5] = 'c';
    colors[6] = 'd';
    colors[7] = 'd';
    colors[8] = 'e';
    colors[9] = 'e';
    colors[10] = 'f';
    colors[11] = 'f';
    colors[12] = 'g';
    colors[13] = 'g';
    x = 85;
    y = 100;
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    FUN_06DC3();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    FUN_C5229(city_list[idx].race, &city_list[idx]);
    Far_String_Copy(name, 0, &city_list[idx]);
    strcpy(old, name);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_5BE73, 1);
    Clear_Controls();
    Set_Font(4, 4, 3, 3);
    Set_Font_Space_Width(1);
    Set_Text_Background_Color(0x67);
    result = FUN_1C841(x + 16, y + 21, 0x4b, name, 12, 0, 0, 0, colors, -1);
    Trim_String(name);
    if (strlen(name) < 1) {
        strcpy(name, old);
    }
    Far_String_Copy(&city_list[idx], name, 0);
    Disable_Redraw_Routine();
    Clear_Controls();
}

void far FUN_5BE73(void)
{
    int x, y;
    x = 85;
    y = 100;
    FUN_13913(x, y, name_dialog_picture);
    Set_Font(4, 4, 0, 0);
    Draw_String(x + 10, y + 6, "New Outpost");
}

/* Whether a city may be built on square x, y of a plane: 0 if so, else why not, as the
   Surveyor says it: 1 water, 2 a lair, 3 a tower (on either plane), 4 a node,
   5 within 3 squares of another city. */
int far City_Site_Problem(int x, int y, int plane)
{
    int distance;
    int i;
    if (Square_Is_Sailable(x, y, plane) == 1) return 1;
    for (i = 0; i < 6; i++)
        if (tower_sites[i].x == x && tower_sites[i].y == y) return 3;
    for (i = 0; i < 30; i++)
        if (magic_nodes[i].plane == plane && magic_nodes[i].y == y && magic_nodes[i].x == x) return 4;
    for (i = 0; i < 102; i++)
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1 && lair_sites[i].y == y && lair_sites[i].x == x) return 2;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].plane == plane) {
            distance = Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, 60);
            if (distance <= 3) return 5;
        }
    }
    return 0;
}

void far FUN_5C048(int p1)
{
    int i;
    for (i = 0; i < city_count; i++) {
        if (p1 == human_player)
            Explore_Scouting_Range(city_list[i].x, city_list[i].y, city_list[i].plane, 1);
        else
            Far_Set_Bit(p1, &city_list[i].known_to_wizards);
    }
}

