/*
 * Showing a random event to the human player, and picking the wizard or city that it strikes.
 */
#include "GLOBALS.H"
char *event_message_record;
unsigned char *event_message_text;
/* by mineral, each to follow the message's "a": "an iron", "a coal" */
char *mineral_names[10] = {"", "n iron", " coal", " silver", " gold", " gem", " mithril", "n adamantium",
    " quork", " crysx"};

/*
 * Shows the random event event_type to the human player, with its EVENTS picture, message and
 * Event Music, unless it strikes a wizard they have not met; returns 0 then, else nothing.
 */
int far Show_Random_Event(void)
{
    int event_picture;
    int music;
    int music_track;

    /* event_player 99: the event strikes every wizard */
    if (event_player != EVENT_PLAYER_ALL && event_player != human_player &&
        wizard_records[human_player].contacted[event_player] != 1)
        return 0;
    Fade_Music_And_Stop_Sound();
    Reset_Screen_Space();
    Stop_Group_Blink();
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Redraw_And_Show_Main_Screen();
    Copy_Shown_Page_To_Back_Page();
    event_message_text = Near_Allocate_First(500);
    event_message_record = Near_Allocate_Next(500);
    Build_Event_Message();
    Clear_Controls();
    Set_Input_Delay(1);
    if (settings.event_music == 1) {
        if (event_is_good[event_type] == 1)
            music_track = MUSIC_GOOD_EVENT;
        else
            music_track = MUSIC_BAD_EVENT;
        /* the human player is wizard 0; a Good Moon is bad news to a Death wizard */
        if (event_type == EVENT_GOOD_MOON && wizard_records[PLAYER_HUMAN].spell_books[REALM_DEATH] > 0)
            music_track = MUSIC_BAD_EVENT;
        /* and a Bad Moon to a Life wizard */
        if (event_type == EVENT_BAD_MOON && wizard_records[PLAYER_HUMAN].spell_books[REALM_LIFE] > 0)
            music_track = MUSIC_BAD_EVENT;
        music = Load_LBX_Entry_Into_Space("MUSIC", music_track, music_buf);
        Play_Music_Or_Sound(music);
    }
    event_picture = Load_LBX_Entry_Into_Space("EVENTS", event_type - 1, screen_space);
    Show_Realm_Notice(160, 70, NOTICE_GREEN, event_message_text, 1, event_picture, 0, 8, 0, 0, 0,
        NOTICE_CYCLE_11_COLORS, 1);
    Fade_Music_And_Stop_Sound();
    Unflag_Palette_Range(0, 255);
    Flag_Palette_Range(0, 0xDF);
    Build_Shade_Remap_Table();
    Play_Background_Music();
    Reset_Screen_Space();
    if (event_type != EVENT_THE_GIFT) /* after The Gift the caller shows the item first */
        Dissolve_To_Main_Screen();
}

/*
 * Builds the random event's message in event_message_text from its EVENTMSG text, filling in
 * its EVENTMSG_ codes with city names and sizes, the wizard, item or mineral name, and numbers.
 */
void far Build_Event_Message(void)
{
    char number[30];
    int record;
    int out;
    int in;

    out = 0;
    record = (event_type - 1) * 7 + event_message_variant;
    Load_LBX_Records_To_Buffer("EVENTMSG", 0, event_message_record, record, 1, TEXT_RECORD_SIZE);
    /* copy the message, each EVENTMSG_ code in it replaced by the text it stands for */
    for (in = 0; in < TEXT_RECORD_SIZE && event_message_record[in] != 0; in++) {
        event_message_text[out] = event_message_record[in];
        switch (event_message_text[out]) {
        case EVENTMSG_CITY:
            Far_String_Copy(event_message_text + out, 0, city_list[event_city].name);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_CITY_SIZE:
            strcpy(event_message_text + out, city_size_names[city_list[event_city].size]);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_OTHER_CITY:
            Far_String_Copy(event_message_text + out, 0, city_list[event_value].name);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_OTHER_CITY_SIZE:
            strcpy(event_message_text + out, city_size_names[city_list[event_value].size]);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_WIZARD:
            strcpy(event_message_text + out, wizard_records[event_player].name);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_VALUE:
            event_message_text[out] = 0;
            itoa(event_value, number, 10);
            strcat(event_message_text, number);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_MINERAL:
            event_message_text[out] = 0;
            strcat(event_message_text, mineral_names[event_value]);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_ITEM:
            Far_String_Copy(event_message_text + out, 0, item_list[event_value].name);
            out = strlen(event_message_text);
            break;
        case EVENTMSG_UNITS_LOST:
            if (event_units_lost > 0) {
                event_message_text[out] = 0;
                itoa(event_units_lost, number, 10);
                strcat(event_message_text, number);
                out = strlen(event_message_text);
            } else {
                event_message_text[out] = 0;
                strcat(event_message_text, "no");
                out = strlen(event_message_text);
            }
            break;
        case EVENTMSG_POPULATION_LOST:
            if (event_population_lost > 0) {
                event_message_text[out] = 0;
                itoa(event_population_lost, number, 10);
                strcat(event_message_text, number);
                strcat(event_message_text, " thousand");
                out = strlen(event_message_text);
            } else {
                event_message_text[out] = 0;
                strcat(event_message_text, "no");
                out = strlen(event_message_text);
            }
            break;
        case EVENTMSG_BUILDINGS_DESTROYED:
            if (event_buildings_destroyed > 0) {
                event_message_text[out] = 0;
                itoa(event_buildings_destroyed, number, 10);
                strcat(event_message_text, number);
                out = strlen(event_message_text);
            } else {
                event_message_text[out] = 0;
                strcat(event_message_text, "no");
                out = strlen(event_message_text);
            }
            break;
        case EVENTMSG_UNITS_PLURAL:
            if (event_units_lost != 1) {
                event_message_text[out] = 0;
                strcat(event_message_text, "s");
                out = strlen(event_message_text);
            } else {
                out++;
            }
            break;
        case EVENTMSG_BUILDINGS_PLURAL:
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
 * Picks the wizard a random event strikes, weighted by Astrologer power (magic power, spell
 * research, army strength); a good event favors the weaker. Returns -1 if every weight is 0.
 */
int far Pick_Event_Wizard(int good_event)
{
    int roll;
    int wizard;
    int done;
    int weights[6];
    register int i;
    register int total;

    for (i = 0; i < NUM_PLAYERS; i++)
        weights[i] = 0;
    for (i = 0; i < num_players; i++)
        weights[i] = wizard_records[i].astrologer_magic_power +
            wizard_records[i].astrologer_spell_research + wizard_records[i].astrologer_army_strength;
    if (good_event == 1) {
        for (i = 0; i < num_players; i++) {
            weights[i] = 600 - weights[i];
            if (weights[i] < 1)
                weights[i] = 0;
        }
    }
    /* halve the weights until they total at most 500 */
    done = 0;
    while (done == 0) {
        total = 0;
        for (i = 0; i < num_players; i++)
            total = total + weights[i];
        if (total > 500) {
            for (i = 0; i < num_players; i++)
                weights[i] /= 2;
        } else
            done = 1;
    }
    if (total < 1)
        return -1;
    roll = Roll_Die(total) - 1;
    wizard = 0;
    while (roll >= 0 && wizard < num_players - 1) {
        roll -= weights[wizard];
        if (roll >= 0)
            wizard++;
    }
    return wizard;
}

/*
 * Picks a city of player for a random event to strike, searching from a random one and skipping
 * cities whose race has more than 10% unrest under the capital's race. Returns -1 if none.
 * For player 5, the neutrals, the capital race is read from their record after wizard_records.
 */
int far Pick_Event_City(int player)
{
    int tries;
    int found;
    int city;

    if (city_count < 1)
        return -1;
    city = Roll_Die(city_count) - 1;
    found = -1;
    for (tries = 0; tries < city_count && found == -1; tries++) {
        if (city_list[city].owner == player)
            found = city;
        if (found != -1 && racial_unrest[wizard_records[player].capital_race][city_list[city].race] > 1)
            found = -1;
        city = (city + 1) % city_count;
    }
    return found;
}
