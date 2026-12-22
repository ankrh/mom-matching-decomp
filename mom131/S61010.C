#include "MOM.H"
char *event_message_record;
char *event_message_text;
char *mineral_names[10] = {"", "n iron", " coal", " silver", " gold", " gem", " mithril", "n adamantium", " quork", " crysx"};
/*
 * Shows event event_type (if it concerns player human_player or a wizard they have met): allocates
 * the message buffers, builds the text with FUN_6118C, plays its MUSIC track if music is on, and
 * draws the EVENTS picture with the message; returns 0 if skipped.
 */
int far FUN_61010(void)
{
    int pic;
    int music;
    int song;

    if (event_player != 99 && event_player != human_player && wizard_records[human_player].contacted[event_player] != 1)
        return 0;
    Fade_Music_And_Stop_Sound();
    Reset_Screen_Space();
    Stop_Group_Blink();
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    FUN_B16B3();
    Copy_Shown_Page_To_Back_Page();
    event_message_text = Near_Allocate_First(500);
    event_message_record = Near_Allocate_Next(500);
    FUN_6118C();
    Clear_Controls();
    Set_Input_Delay(1);
    if (event_music == 1) {
        if (event_is_good[event_type] == 1)
            song = 0x6A;
        else
            song = 0x72;
        if (event_type == 13 && wizard_records[0].spell_books[4] > 0)
            song = 0x72;
        if (event_type == 14 && wizard_records[0].spell_books[3] > 0)
            song = 0x72;
        music = FUN_08266("MUSIC", song, music_buf);
        Play_Music_Or_Sound(music);
    }
    pic = FUN_08266("EVENTS", event_type - 1, screen_space);
    FUN_D0CC4(0xA0, 0x46, 2, event_message_text, 1, pic, 0, 8, 0, 0, 0, 1, 1);
    Fade_Music_And_Stop_Sound();
    Unflag_Palette_Range(0, 0xFF);
    Flag_Palette_Range(0, 0xDF);
    Build_Shade_Remap_Table();
    FUN_45064();
    Reset_Screen_Space();
    if (event_type != 2)
        FUN_B16CC();
}

/*
 * Loads event message record (event_type-1)*7+event_message_variant of EVENTMSG into
 * event_message_record and expands its 0x80-0x94 codes (names from
 * city_list/item_list/wizard_records records, numbers, "no", " thousand", plural "s") into
 * event_message_text.
 */
void far FUN_6118C(void)
{
    char num[30];
    int rec;
    int out;
    int in;

    out = 0;
    rec = (event_type - 1) * 7 + event_message_variant;
    Load_LBX_Records_To_Buffer("EVENTMSG", 0, event_message_record, rec, 1, 200);
    for (in = 0; in < 200 && event_message_record[in] != 0; in++) {
        event_message_text[out] = event_message_record[in];
        switch ((unsigned char)event_message_text[out]) {
        case 0x80:
            Far_String_Copy(event_message_text + out, 0, &city_list[event_city]);
            out = strlen(event_message_text);
            break;
        case 0x8B:
            strcpy(event_message_text + out, city_size_names[city_list[event_city].size]);
            out = strlen(event_message_text);
            break;
        case 0x81:
            Far_String_Copy(event_message_text + out, 0, &city_list[event_value]);
            out = strlen(event_message_text);
            break;
        case 0x82:
            strcpy(event_message_text + out, city_size_names[city_list[event_value].size]);
            out = strlen(event_message_text);
            break;
        case 0x8C:
            strcpy(event_message_text + out, wizard_records[event_player].name);
            out = strlen(event_message_text);
            break;
        case 0x83:
            event_message_text[out] = 0;
            itoa(event_value, num, 10);
            strcat(event_message_text, num);
            out = strlen(event_message_text);
            break;
        case 0x89:
            event_message_text[out] = 0;
            strcat(event_message_text, mineral_names[event_value]);
            out = strlen(event_message_text);
            break;
        case 0x8A:
            Far_String_Copy(event_message_text + out, 0, &item_list[event_value]);
            out = strlen(event_message_text);
            break;
        case 0x8F:
            if (event_units_lost > 0) {
                event_message_text[out] = 0;
                itoa(event_units_lost, num, 10);
                strcat(event_message_text, num);
                out = strlen(event_message_text);
            } else {
                event_message_text[out] = 0;
                strcat(event_message_text, "no");
                out = strlen(event_message_text);
            }
            break;
        case 0x90:
            if (event_population_lost > 0) {
                event_message_text[out] = 0;
                itoa(event_population_lost, num, 10);
                strcat(event_message_text, num);
                strcat(event_message_text, " thousand");
                out = strlen(event_message_text);
            } else {
                event_message_text[out] = 0;
                strcat(event_message_text, "no");
                out = strlen(event_message_text);
            }
            break;
        case 0x91:
            if (event_buildings_destroyed > 0) {
                event_message_text[out] = 0;
                itoa(event_buildings_destroyed, num, 10);
                strcat(event_message_text, num);
                out = strlen(event_message_text);
            } else {
                event_message_text[out] = 0;
                strcat(event_message_text, "no");
                out = strlen(event_message_text);
            }
            break;
        case 0x93:
            if (event_units_lost != 1) {
                event_message_text[out] = 0;
                strcat(event_message_text, "s");
                out = strlen(event_message_text);
            } else {
                out++;
            }
            break;
        case 0x94:
            if (event_buildings_destroyed != 1) {
                event_message_text[out] = 0;
                strcat(event_message_text, "s");
                out = strlen(event_message_text);
            } else {
                out++;
            }
            break;
        default:
            out++;
            break;
        }
    }
    event_message_text[out] = 0;
}

/*
 * Randomly selects a wizard weighted by the sum of three record fields, or by 600 minus that sum
 * when requested.
 */
int far FUN_61475(int p1)
{
    int roll;
    int index;
    int done;
    int weights[6];
    register int i;
    register int total;

    for (i = 0; i < 6; i++)
        weights[i] = 0;
    for (i = 0; i < num_players; i++)
        weights[i] = wizard_records[i].astrologer_magic_power + wizard_records[i].astrologer_spell_research + wizard_records[i].astrologer_army_strength;
    if (p1 == 1) {
        for (i = 0; i < num_players; i++) {
            weights[i] = 600 - weights[i];
            if (weights[i] < 1)
                weights[i] = 0;
        }
    }
    done = 0;
    while (done == 0) {
        total = 0;
        for (i = 0; i < num_players; i++)
            total = total + weights[i];
        if (total > 500) {
            for (i = 0; i < num_players; i++)
                weights[i] = weights[i] / 2;
        } else
            done = 1;
    }
    if (total < 1)
        return -1;
    roll = Roll_Die(total) - 1;
    index = 0;
    while (roll >= 0 && index < num_players - 1) {
        roll -= weights[index];
        if (roll >= 0)
            index++;
    }
    return index;
}

/*
 * Searches from a random starting record for one belonging to the player whose corresponding map
 * byte is at most 1.
 */
int far FUN_615C4(int player)
{
    int count;
    int found;
    int index;

    if (city_count < 1)
        return -1;
    index = Roll_Die(city_count) - 1;
    found = -1;
    for (count = 0; count < city_count && found == -1; count++) {
        if (city_list[index].owner == player)
            found = index;
        if (found != -1 && racial_unrest[wizard_records[player].capital_race][city_list[index].race] > 1)
            found = -1;
        index = (index + 1) % city_count;
    }
    return found;
}

