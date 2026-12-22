/*
 * FUN_7CDC0 runs the final score screen (HALOFAM pictures) until Esc, then enters final_score into the
 *   top-ten table (hall_of_fame_names/hall_of_fame_scores/hall_of_fame_races) if it beats an entry and saves sound_effects to MAGIC.SET.
 * FUN_7D1A1 displays the final score and its component scores.
 */
#include "MOM.H"
int final_score;
int score_spell_of_mastery_picture;
int score_fame_picture;
int banished_wizard_portraits[4];  /* HALOFAM portraits of the wizards the player banished */
int score_year_picture;
int score_spell_picture;
int score_townsfolk_picture;     /* HALOFAM picture of the player's capital race */
void far FUN_7CDC0(void)
{
    int done, key, hotkey, count, fp;
    register int i, j;

    final_score = 0;
    Fade_Music_And_Stop_Sound();
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
    Disable_Redraw_Routine();
    Clear_Controls();
    Fade_Out_4_Steps();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Draw_Controls_And_Flip();
    Set_Draw_To_Back_Page();
    i = FUN_08266("HALOFAM", 0, screen_space);
    Draw_Picture(0, 0, i);
    Apply_Palette();
    Unflag_Palette_Range(0, 255);
    Flag_Palette_Range(0, 255);
    Build_Remap_Tables();
    Save_Back_Page_To_Page_2();
    Save_Back_Page_To_Page_3();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    score_year_picture = FUN_08266("HALOFAM", 0x1D, screen_space);
    score_spell_picture = FUN_08283("HALOFAM", 0x1E, screen_space);
    score_fame_picture = FUN_08283("HALOFAM", 0x1F, screen_space);
    score_spell_of_mastery_picture = FUN_08283("HALOFAM", 0x20, screen_space);
    score_townsfolk_picture = FUN_08283("HALOFAM", wizard_records[human_player].capital_race + 15, screen_space);
    Set_Redraw_Routine(FUN_7D1A1, 2);
    if (spell_of_mastery_winner == human_player)
        for (i = 1; i < num_players; i++)
            if (wizard_fortresses[i].active == 1) Near_Set_Bit(i, wizard_records[human_player].pad354);
    count = 0;
    for (i = 0; i < num_players; i++)
        if (Near_Test_Bit(i, wizard_records[human_player].pad354) == 1) {
            banished_wizard_portraits[count] = FUN_08283("HALOFAM", wizard_records[i].portrait + 1, screen_space);
            count++;
        }
    Clear_Help_Regions();
    FUN_7B6B0();
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        hotkey = Add_Click_Area(0, 0, 319, 199, "\033", -1);
        key = FUN_1FC38();
        if (key == hotkey) done = -1;
        if (done == 0) {
            FUN_7D1A1();
            FUN_06DC3();
            Wait_Ticks_After_Mark(2);
        }
    }
    Fade_Music_And_Stop_Sound();
    Clear_Controls();
    Reset_Window();
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    for (i = 0; i < 10; i++) {
        if (hall_of_fame_scores[i] < final_score) {
            for (j = 8; j >= i; j--) {
                strcpy(hall_of_fame_names[j + 1], hall_of_fame_names[j]);
                hall_of_fame_scores[j + 1] = hall_of_fame_scores[j];
                hall_of_fame_races[j + 1] = hall_of_fame_races[j];
            }
            hall_of_fame_scores[i] = final_score;
            hall_of_fame_races[i] = wizard_records[human_player].capital_race;
            strcpy(hall_of_fame_names[i], wizard_records[human_player].name);
            fp = fopen("MAGIC.SET", "wb");
            fwrite(&sound_effects, 0x1D2, 1, fp);
            fclose(fp);
            break;
        }
    }
    FUN_7C8F0();
    Fade_Out_4_Steps();
    FUN_0F19E(0, -1);
    Reset_Color_Cycle();
    Unflag_Palette_Range(0, 255);
    Flag_Palette_Range(0, 223);
    Build_Remap_Tables();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Draw_Controls_And_Flip();
    Apply_Palette();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
}

void far FUN_7D1A1(void)
{
    int i, j, x, y, count, base;
    char colors[4], colon[6], space[2];
    register int value, total;

    strcpy(colon, ": +");
    strcpy(space, " ");
    for (i = 0; i < 4; i++) colors[i] = i + 0x75;
    colors[0] = 0xf0;
    base = 47;
    Set_Draw_To_Back_Page();
    Reset_Window();
    Restore_Back_Page_From_Page_2();
    Set_Font_Style_Shadow_Down(3, 4, 0, 0);
    Set_Text_Shadow_Color(250);
    Set_Text_Background_Color(246);
    Draw_String_Centered(160, 3, wizard_records[human_player].name);
    total = 0;
    value = 0;
    for (j = 0; j < 6; j++)
        for (i = 0; i < 40; i++)
            if (wizard_records[human_player].spell_status[j][i] == 2) value++;
    total += value;
    Set_Font_Style_Shadow_Down(2, 4, 0, 0);
    Set_Text_Shadow_Color(250);
    Set_Text_Background_Color(246);
    itoa(value, text_part_buf, 10);
    strcpy(text_buf, text_part_buf);
    strcat(text_buf, space);
    strcat(text_buf, "Spells");
    strcat(text_buf, colon);
    strcat(text_buf, text_part_buf);
    Draw_String(base, 15, text_buf);
    x = base;
    y = 25;
    for (i = 0; i < value && i < 50; i++) {
        Draw_Picture(x, y, score_spell_picture);
        x += 8;
        if (i == 24) {
            x = base + 4;
            y += 3;
        }
    }
    value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == human_player) value = value + city_list[i].population;
    itoa(value, text_part_buf, 10);
    strcpy(text_buf, text_part_buf);
    strcat(text_buf, space);
    strcat(text_buf, "Townsfolk");
    strcat(text_buf, colon);
    value /= 2;
    itoa(value, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_String(base, 37, text_buf);
    total += value;
    x = base;
    y = 46;
    for (i = 0; i < value && i < 100; i++) {
        Draw_Picture(x, y, score_townsfolk_picture);
        x += 9;
        if (i > 0 && (i + 1) % 25 == 0) {
            x = ((i + 1) / 25 == 1 || (i + 1) / 25 == 3) ? base + 4 : base;
            y += 5;
        }
    }
    value = 0;
    count = 0;
    for (i = 0; i < num_players; i++)
        if (Near_Test_Bit(i, wizard_records[human_player].pad354) == 1) count++;
    value = count;
    if (value == 0) strcpy(text_buf, "No");
    else {
        itoa(value, text_part_buf, 10);
        strcpy(text_buf, text_part_buf);
    }
    strcat(text_buf, space);
    strcat(text_buf, "Banished");
    strcat(text_buf, space);
    strcat(text_buf, "Wizards");
    strcat(text_buf, colon);
    value = value * 50;
    itoa(value, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_String(base, 78, text_buf);
    total += value;
    x = base;
    y = 87;
    for (i = 0; i < count; i++) {
        Draw_Picture(x, y, banished_wizard_portraits[i]);
        x += 35;
    }
    value = Wizard_Fame(human_player);
    itoa(value, text_part_buf, 10);
    strcpy(text_buf, text_part_buf);
    strcat(text_buf, space);
    strcat(text_buf, "Fame");
    strcat(text_buf, colon);
    value = value * 2;
    itoa(value, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_Picture(base, 123, score_fame_picture);
    Draw_String(base + 18, 128, text_buf);
    total += value;
    value = game_turn / 12 + 1400;
    strcpy(text_buf, "Year");
    strcat(text_buf, space);
    itoa(value, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, ":");
    strcat(text_buf, space);
    value = 0;
    if (wizard_fortresses[human_player].active == 1 && (spell_of_mastery_winner == -1 || spell_of_mastery_winner == human_player))
        value = 2000 - game_turn * 2;
    if (value >= 0) strcat(text_buf, "+");
    else { }
    itoa(value, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_Picture(base, 142, score_year_picture);
    Draw_String(base + 18, 147, text_buf);
    total = total + value;
    strcpy(text_buf, "Spell");
    strcat(text_buf, space);
    strcat(text_buf, "Of");
    strcat(text_buf, space);
    strcat(text_buf, "Mastery");
    strcat(text_buf, colon);
    value = 0;
    if (spell_of_mastery_winner == human_player) value = 250;
    itoa(value, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_Picture(base, 161, score_spell_of_mastery_picture);
    Draw_String(base + 18, 166, text_buf);
    total += value;
    switch (game_difficulty) {
    case 0: total = total / 2; break;
    case 1: total = total * 3 / 4; break;
    case 2: break;
    case 3: total = total * 2; break;
    case 4: total = total * 3; break;
    }
    strcpy(text_buf, "Final Score:");
    strcat(text_buf, space);
    itoa(total, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    Draw_String(base, 180, text_buf);
    value = total / 40;
    if (value > 200) value = 200;
    Draw_Rectangle_Effect(47, 189, 251, 189, 3);
    Draw_Rectangle_Effect(47, 190, 47, 197, 3);
    Draw_Rectangle_Effect(48, 197, 251, 197, 15, 1);
    Draw_Rectangle_Effect(251, 190, 251, 196, 15, 1);
    VGA_Fill_Rectangle(48, 190, 250, 196, 0);
    VGA_Fill_Rectangle(49, 191, value + 49, 195, 77);
    final_score = total;
}

