#include "MOM.H"
int war_target;
int reply_gold;
int reply_spell;
int *right_relation_images;
int *left_relation_images;
char g_C3CE[4];
int portrait_appear_image;
int cur_music_mode;     /* 0 or 1 plays MUSIC entry +41, 2 entry +42; -1 none */
int wizard_music_2;     /* MUSIC entry portrait * 2 + 42 */
int wizard_music_1;     /* MUSIC entry portrait * 2 + 41 */
char g_C3DA[2];
int diplomacy_background;
int drawn_portrait_mood;
int portrait_mood;     /* 0-2 portrait appearing, then 3 or 4 (MOODWIZ frame 0 or 1) */
char *message_cache;
char *message_text;
int requested_target;
int proposal_message;
int message_variant;     /* 0-14; -1 picks a variant and reloads the message */
int cur_message;
int diplomacy_mode;     /* 0 main menu, 1 message only, 2 proposal pending, 6 reply only */
char *menu_options[7];
int diplomacy_wizard;
int message_music;
int message_mood;
int num_message_variants;
/*
 * Runs the diplomacy screen with player diplomacy_wizard for its pending message wizard_records
 * f_16A (none for 54 or 1), redirecting treaty/exchange proposals to Get_Proposal_Reply and applying the
 * reply (treaties, gifts, relation penalties), looping until done, then restores the main screen.
 */
int far FUN_67690(void)
{
    int field;
    int ok;
    register int input;
    register int done;

    Clamp_Treaty_Interest();
    cur_music_mode = -1;
    drawn_portrait_mood = -1;
    portrait_mood = 0;
    Apply_Palette();
    done = 0;
    Set_Redraw_Routine(Draw_Diplomacy_Screen, 3);
    Set_Input_Delay(1);
    Clear_Controls();
    diplomacy_mode = 6;
    cur_message = wizard_records[0].diplomacy_message[diplomacy_wizard];
    screen_transition = 0;
    if (cur_message == 54 || cur_message == 1)
        return 0;
    if (cur_message == 0) {
        diplomacy_mode = 0;
        Choose_Diplomacy_Opening();
    }
    Load_Diplomacy_Screen();
    message_variant = -1;
    if ((cur_message >= 45 && cur_message <= 50) || cur_message == 2 || cur_message == 47) {
        proposal_message = cur_message;
        cur_message = 42;
        diplomacy_mode = 2;
        requested_target = wizard_records[0].war_request_target[diplomacy_wizard];
    }
    field = -1000;
    while (!done) {
        Mark_Time();
        input = Get_Input();
        switch (diplomacy_mode) {
        case 2:
            if (input == -1 || input == field) {
                ok = Ask_Break_Alliance_With_Enemy();
                if (ok) {
                    cur_message = proposal_message;
                    message_variant = -1;
                    input = Get_Proposal_Reply();
                    if (input == 0) {
                        if (cur_message == 45)
                            Set_Treaty(0, diplomacy_wizard, 1);
                        if (cur_message == 46)
                            Set_Treaty(0, diplomacy_wizard, 2);
                        if (cur_message == 49) {
                            Make_Peace_Treaty(0, diplomacy_wizard);
                            if (wizard_records[0].relations[diplomacy_wizard] < 80)
                                wizard_records[0].relations[diplomacy_wizard] += 20;
                            wizard_records[diplomacy_wizard].relations[0] = wizard_records[0].relations[diplomacy_wizard];
                            Lower_Diplomacy_Interest(0, diplomacy_wizard);
                            Lower_Diplomacy_Interest(0, diplomacy_wizard);
                        }
                        if (cur_message == 47)
                            Declare_War(0, requested_target);
                        if (cur_message == 45 || cur_message == 46 || cur_message == 49) {
                            Add_Gold(human_player, wizard_records[0].incentive_gold[diplomacy_wizard]);
                            if (wizard_records[0].incentive_spell[diplomacy_wizard] != 0)
                                Learn_Diplomacy_Spell(0, wizard_records[0].incentive_spell[diplomacy_wizard]);
                        }
                    } else {
                        if (cur_message == 47)
                            Break_Treaty(diplomacy_wizard, 0);
                    }
                    if (input > -1 && cur_message == 48)
                        Learn_Diplomacy_Spell(0, wizard_records[0].exchange_spells[diplomacy_wizard][input]);
                }
                Lower_Diplomacy_Interest(0, diplomacy_wizard);
                if (cur_message == 45 || cur_message == 46)
                    wizard_records[0].treaty_interest[diplomacy_wizard] -= Roll_Die(30) + 20;
                if (cur_message == 49)
                    wizard_records[0].peace_interest[diplomacy_wizard] -= Roll_Die(50) + 50;
                if (cur_message == 48)
                    wizard_records[0].exchange_interest[diplomacy_wizard] -= Roll_Die(30) + 20;
                done = 1;
            }
            break;
        case 6:
            Show_Diplomacy_Reply(cur_message, 3);
            done = 1;
            break;
        case 0:
            if (input == -1)
                done = 1;
            if (input == field) {
                FUN_63B23();
                done = 1;
            }
            break;
        }
        Clear_Controls();
        field = -1000;
        switch (diplomacy_mode) {
        case 0:
        case 1:
        case 2:
            field = Add_Click_Area(0, 0, 319, 199, "", -1);
            break;
        }
        if (!done) {
            Draw_Diplomacy_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(3);
        }
    }
    Fade_Music_And_Stop_Sound();
    Disable_Redraw_Routine();
    Clear_Controls();
    cur_screen = 6;
    Load_World_Data_Space();
    Load_Pictures_For_Overland();
    Play_Background_Music();
}

/*
 * Unless wizard_records[human_player].f_52 is 0xD6 (returns 0), for each active pair i/j
 * (wizard_fortresses f_03 1) with f_128 1, on a 1-in-(15-2*game_difficulty) roll scores
 * f_1A0+f_152+personality_relation_bonus bonus+random and sets f_158 to 2 or 1 via Set_Treaty or
 * trades via List_Exchange_Spells/Learn_Diplomacy_Spell, may call Change_Relations and Make_Peace_Treaty, then Lower_Diplomacy_Interest
 * x3, Break_Conflicting_Alliances, Consider_Treaty_Break_Or_War and React_To_Units_Near_Cities; then for pairs at f_158 2 calls Declare_War(j, k) for each
 * third k at f_158 3 with i but not with j.
 */
int far FUN_67A20(void)
{
    int i;
    int j;
    int base;
    int k;
    int ca;
    int cb;
    int ra;
    int rb;
    int v;

    if (wizard_records[human_player].casting_spell == 0xD6)
        return 0;
    for (i = 1; i < num_players; i++) {
        for (j = 1; j < num_players; j++) {
            if (wizard_fortresses[i].active != 1) continue;
            if (wizard_fortresses[j].active != 1) continue;
            if (i == j) continue;
            if (Roll_Die(15 - game_difficulty * 2) != 1) continue;
            if (wizard_records[i].contacted[j] != 1) continue;
            base = wizard_records[i].hidden_relations[j] + wizard_records[i].relations[j] + personality_relation_bonus[wizard_records[j].personality];
            v = base + Roll_Die(100);
            v = v + (Roll_Die(5) + 3) * game_difficulty;
            if (wizard_records[i].treaty[j] == 1)
                v += 10;
            if (wizard_records[i].treaty[j] == 2)
                v += 20;
            if (v + wizard_records[i].treaty_interest[j] > 150 && wizard_records[i].treaty[j] != 2) {
                Set_Treaty(i, j, 2);
            } else if (v + wizard_records[i].treaty_interest[j] > 150 && wizard_records[i].treaty[j] != 1) {
                Set_Treaty(i, j, 1);
            } else if (wizard_records[i].exchange_interest[j] + 80 < v) {
                ra = List_Exchange_Spells(i, j, 1, tradable_spells);
                ca = tradable_spells[0];
                rb = List_Exchange_Spells(j, i, 1, tradable_spells);
                cb = tradable_spells[0];
                if (ra > 0 && rb > 0) {
                    Learn_Diplomacy_Spell(j, ca);
                    Learn_Diplomacy_Spell(i, cb);
                }
            }
            if (Roll_Die(20) == 1)
                Change_Relations(Roll_Die(5) + 5, i, j, 1, 0, 0);
            if (wizard_records[i].treaty[j] == 3 && message_variant + wizard_records[i].peace_interest[j] > 100)
                Make_Peace_Treaty(i, j);
            Lower_Diplomacy_Interest(i, j);
            Lower_Diplomacy_Interest(i, j);
            Lower_Diplomacy_Interest(i, j);
            Break_Conflicting_Alliances();
            Consider_Treaty_Break_Or_War(i, j);
            if (wizard_records[i].diplomacy_message[j] == 0)
                React_To_Units_Near_Cities(j, i);
        }
    }
    for (i = 1; i < num_players; i++) {
        for (j = 1; j < num_players; j++) {
            if (wizard_fortresses[i].active != 1) continue;
            if (wizard_fortresses[j].active == 1 && wizard_records[i].treaty[j] == 2) {
                for (k = 1; k < num_players; k++) {
                    if (wizard_fortresses[k].active == 1 && k != i && k != j
                        && wizard_records[k].treaty[i] == 3 && wizard_records[k].treaty[j] != 3)
                        Declare_War(j, k);
                }
            }
        }
    }
}

/*
 * Shows diplomacy_wizard's proposal cur_message to the human player (a treaty, peace, a war on
 * another wizard or a spell exchange) and asks for the reply, offering the wizard's incentive
 * once if the player refuses. Returns 0 for Accept or Agree, 1 for a refusal, and for a spell
 * exchange the index of the spell taken or -1 for Forget It. Message 2 just stays up until a
 * click and returns 1.
 */
int far Get_Proposal_Reply(void)
{
    int reply;
    int default_reply;
    int screen_field;     /* set but never read */
    int forget_it_reply;     /* the Forget It line of a spell exchange; -1000 for the others */
    int wording;
    char spell_name[80];
    int i;
    int text_height;

    Build_Diplomacy_Message(cur_message, diplomacy_wizard);
    forget_it_reply = -1000;
    for (i = 0; i < 7; i++)
        strcpy(menu_options[i], "[ ");
    switch (cur_message) {
    case 45:
    case 46:
    case 49:
        strcat(menu_options[0], "Accept");
        strcat(menu_options[1], "Reject");
        menu_options[2][0] = 0;
        default_reply = 1;
        break;
    case 47:
        strcat(menu_options[0], "Agree");
        strcat(menu_options[1], "Forget It");
        menu_options[2][0] = 0;
        default_reply = 1;
        break;
    case 48:
        i = 0;     /* a dead store the game has */
        for (i = 0; i < wizard_records[0].num_exchange_spells[diplomacy_wizard] && i < 4; i++) {
            Far_String_Copy(spell_name, 0, spell_data + wizard_records[0].exchange_spells[diplomacy_wizard][i]);
            strcat(menu_options[i], spell_name);
        }
        forget_it_reply = i;
        strcat(menu_options[forget_it_reply], "Forget It");
        menu_options[forget_it_reply + 1][0] = 0;
        default_reply = forget_it_reply;
        Build_Diplomacy_Message(cur_message, diplomacy_wizard);
        break;
    }
    Set_Redraw_Routine(Draw_Diplomacy_Proposal_Screen, 3);
    Set_Input_Delay(1);
    reply = default_reply;
    Set_Font_Style_Shadow_Down(4, 4);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(1);
    text_height = Get_Wrapped_Text_Height(245, message_text);
    if (text_height > 39) {
        Set_Font_Line_Spacing(0);
        text_height = Get_Wrapped_Text_Height(245, message_text);
    }
    if (cur_message == 2 || cur_message == 48) {
        /* the message stays up until a click or key */
        Clear_Controls();
        screen_field = Add_Click_Area(0, 0, 319, 199, "", -1);
        while (!Get_Input()) {
            Mark_Time();
            Draw_Diplomacy_Proposal_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(3);
        }
        reply = 1;
        if (cur_message == 48) {
            strcpy(message_text, "In exchange you will receive:");
            Set_Font(1, 4, 3);
            Set_Text_Background_Color(187);
            reply = Run_List_Menu(38, 147, 245, "", menu_options[0], 100, &reply, 0, 15, 11, 0, 0, 0, -1);
        }
    } else {
        Set_Font(1, 4, 3);
        Set_Text_Background_Color(187);
        reply = Run_List_Menu(38, text_height + 133, 245, "", menu_options[0], 100, &reply, 0, 15, 11, 0, 0, 0, -1);
        if (reply == 1 || reply == -1) {
            if (wizard_records[0].incentive_spell[diplomacy_wizard] != 0 || wizard_records[0].incentive_gold[diplomacy_wizard] != 0) {
                wording = Roll_Die(2);
                if (wording == 1)
                    strcpy(message_text, "What if we were to also offer ");
                else
                    strcpy(message_text, "Perhaps you would reconsider if we also provided ");
                Append_Incentive_Text(wizard_records[0].incentive_spell[diplomacy_wizard], wizard_records[0].incentive_gold[diplomacy_wizard]);
                if (wording == 1)
                    strcat(message_text, " as an incentive");
                strcat(message_text, "?");
                Set_Font_Style_Shadow_Down(4, 4);
                Set_Text_Shadow_Color(0);
                Set_Text_Background_Color(187);
                Set_Font_Line_Spacing(1);
                text_height = Get_Wrapped_Text_Height(245, message_text);
                if (text_height > 39) {
                    Set_Font_Line_Spacing(0);
                    text_height = Get_Wrapped_Text_Height(245, message_text);
                }
                Set_Font(1, 4, 3);
                Set_Text_Background_Color(187);
                if (cur_message == 47)
                    reply = 0;
                else
                    reply = 1;
                reply = Run_List_Menu(38, text_height + 133, 245, "", menu_options[0], 100, &reply, 0, 15, 11, 0, 0, 0, -1);
            }
        }
    }
    if (reply == -1)
        reply = default_reply;
    if (reply == forget_it_reply)
        reply = -1;
    Set_Redraw_Routine(Draw_Diplomacy_Screen, 3);
    Set_Input_Delay(1);
    return reply;
}

/* Redraws the diplomacy screen under a wizard's proposal: the portrait, its frame, the Relations
   images and the proposal in message_text at (38, 140), closer spaced if over 39 pixels tall. */
void far Draw_Diplomacy_Proposal_Screen(void)
{
    int height;
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Draw_Diplomacy_Portrait();
    Draw_Picture(95, 1, portrait_frame_picture);
    Draw_Relations_Images();
    Set_Font_Style_Shadow_Down(4, 4);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(1);
    height = Get_Wrapped_Text_Height(245, message_text);
    if (height > 39)
        Set_Font_Line_Spacing(0);
    Draw_Wrapped_Text(38, 140, 245, message_text, 0);
}

/*
 * Puts diplomacy message `message` from wizard `player` into message_text. When message_variant is
 * -1, picks a variant of it from DIPLOMSG, fills in its codes (128 and up: names of wizards, cities,
 * spells, units and treaties, gold, the year), caches it, plays its music and sets the portrait's
 * mood; else copies the cache.
 */
void far Build_Diplomacy_Message(int message, int player)
{
    int i;
    int unused;    /* set but never read; the bytes need it */
    int entry;     /* a copy of message, which the bytes need */
    char buf[30];
    register int pos = 0;

    unused = 0;
    entry = message;
    if (message_variant == -1) {
        /* message_music, message_mood and num_message_variants, from the message's 6-byte header */
        Load_LBX_Records_To_Buffer("DIPLOMSG", 0, (char *)&message_music, message, 1, 6);
        if (num_players == 2)
            message_variant = Roll_Die(num_message_variants) - 2;
        else
            message_variant = Roll_Die(num_message_variants) - 1;
        if (message_variant < 0)
            message_variant = 0;
        Load_LBX_Records_To_Buffer("DIPLOMSG", 1, message_cache, message_variant + entry * 15, 1, 200);
        for (i = 0; i < 200 && message_cache[i] != 0; i++) {
            message_text[pos] = message_cache[i];
            switch ((unsigned char)message_text[pos]) {
            case 128:     /* the human player's name */
                message_text[pos] = 0;
                strcat(message_text, wizard_records[0].name);
                pos = strlen(message_text);
                break;
            case 129:     /* the speaking wizard's name */
                message_text[pos] = 0;
                strcat(message_text, wizard_records[player].name);
                pos = strlen(message_text);
                break;
            case 130:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[wizard_records[0].diplomacy_subject[player]].name);
                pos = strlen(message_text);
                break;
            case 131:     /* the city's name */
                Far_String_Copy(message_text + pos, 0, &city_list[wizard_records[0].diplomacy_city[player]]);
                pos = strlen(message_text);
                break;
            case 132:
                strcpy(message_text + pos, city_size_names[city_list[wizard_records[0].diplomacy_city[player]].size]);
                pos = strlen(message_text);
                break;
            case 133:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[wizard_records[0].war_request_target[player]].name);
                pos = strlen(message_text);
                break;
            case 135:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[wizard_records[0].f_194[player]].name);
                pos = strlen(message_text);
                break;
            case 136:
                message_text[pos] = 0;
                itoa(wizard_records[0].f_23C[player], buf, 10);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case 137:
                message_text[pos] = 0;
                Far_String_Copy(buf, 0, &spell_data[wizard_records[0].exchange_spell_wanted[player]]);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case 138:
                message_text[pos] = 0;
                itoa(wizard_records[0].f_23C[player], buf, 10);
                strcat(message_text, buf);
                strcat(message_text, " gold");
                pos = strlen(message_text);
                break;
            case 139:
                message_text[pos] = 0;
                if (wizard_records[0].broken_treaty[player] == 2)
                    strcat(message_text, "Alliance");
                else if (wizard_records[0].broken_treaty[player] == 1)
                    strcat(message_text, "Wizard Pact");
                else
                    strcat(message_text, "treaty");
                pos = strlen(message_text);
                break;
            case 140:
                message_text[pos] = 0;
                Far_String_Copy(buf, 0, &spell_data[wizard_records[0].diplomacy_subject[player]]);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case 141:
                message_text[pos] = 0;
                strcat(message_text, unit_types[wizard_records[0].diplomacy_subject[player]].name);
                pos = strlen(message_text);
                break;
            case 142:
                message_text[pos] = 0;
                strcat(message_text, Indefinite_Article((int)unit_types[wizard_records[0].diplomacy_subject[player]].name));
                pos = strlen(message_text);
                break;
            case 143:
                message_text[pos] = 0;
                if (wizard_records[0].treaty[player] == 2)
                    strcat(message_text, "Alliance");
                else if (wizard_records[0].treaty[player] == 1)
                    strcat(message_text, "Wizard Pact");
                else
                    strcat(message_text, "treaty");
                pos = strlen(message_text);
                break;
            case 144:     /* the year */
                message_text[pos] = 0;
                itoa(game_turn / 12 + 1400, buf, 10);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case 145:
                message_text[pos] = 0;
                Far_String_Copy(buf, 0, &spell_data[reply_spell]);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case 146:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[war_target].name);
                pos = strlen(message_text);
                break;
            case 147:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[requested_target].name);
                pos = strlen(message_text);
                break;
            case 148:
                message_text[pos] = 0;
                itoa(reply_gold, buf, 10);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            default:
                pos++;
                break;
            }
        }
        message_text[pos] = 0;
        strcpy(message_cache, message_text);
        Play_Diplomacy_Music(message_music);
        portrait_mood = message_mood;
    } else {
        strcpy(message_text, message_cache);
    }
}

