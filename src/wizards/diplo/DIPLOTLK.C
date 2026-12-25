/*
 * Talks the computer wizards open: a wizard's proposal to the human player at a turn's end, and the
 * diplomacy of the computer wizards among themselves.
 */
#include "GLOBALS.H"
int war_target; /* the wizard the human asks it to go to war with */
int reply_gold; /* the message's amount of gold */
int reply_spell;
int *right_relation_images;
int *left_relation_images;
char unused_C3CE[4];
int portrait_appear_image;
int cur_music_mode;     /* 0 or 1 plays wizard_music_1, 2 wizard_music_2; -1 none */
int wizard_music_2;     /* the angry wizard's */
int wizard_music_1;     /* the pleased wizard's */
char unused_C3DA[2];
int diplomacy_background;
int drawn_portrait_mood; /* the mood drawn last, -1 none yet */
int portrait_mood;     /* 0-2 portrait appearing, then 3 or 4 (MOODWIZ frame 0 or 1) */
char *message_cache; /* message text already loaded */
unsigned char *message_text;
int requested_target; /* the wizard that a request to break an alliance or go to war is about */
int proposal_message; /* the wizard's proposal, shown after its greeting */
int message_variant;     /* 0-14; -1 picks a variant and reloads the message */
int cur_message; /* MESSAGE_ constants */
int diplomacy_mode;     /* DIPLOMACY_ constants */
char *menu_options[7];
int diplomacy_wizard;
struct Message_Header message_header;    /* the message being shown's */

/*
 * At a turn's end, runs the diplomacy screen that computer wizard diplomacy_wizard opens to give the
 * human its pending message: for a proposal, asks the reply and carries it out (the treaty, peace, the
 * war, the spells and the incentive), then lowers the wizard's interest in proposing it again. Then
 * reloads the overland pictures and music. Returns 0 at once, without opening the screen, for a pending
 * MESSAGE_THANKS_FOR_SPELL or MESSAGE_THANKS_FOR_TRIBUTE; else nothing.
 * Changed in CP 1.60 (W405DIPL): a peace proposal no longer lowers the wizard's peace interest by a
 * further 50 to 99.
 */
int far Run_Wizard_Initiated_Diplomacy(void)
{
    int click_area;
    int proceed;     /* 0 when the player refuses to break an alliance with the wizard's enemy */
    register int input;     /* also holds the reply from Get_Proposal_Reply */
    int done;

    Clamp_Treaty_Interest();
    cur_music_mode = -1;
    drawn_portrait_mood = -1;
    portrait_mood = 0;
    Apply_Palette();
    done = 0;
    Set_Redraw_Routine(Draw_Diplomacy_Screen, 3);
    Set_Input_Delay(1);
    Clear_Controls();
    diplomacy_mode = DIPLOMACY_MESSAGE;
    cur_message = wizard_records[PLAYER_HUMAN].diplomacy_message[diplomacy_wizard];
    screen_transition = TRANSITION_NONE;
    if (cur_message == MESSAGE_THANKS_FOR_SPELL || cur_message == MESSAGE_THANKS_FOR_TRIBUTE)
        return 0;
    if (cur_message == MESSAGE_NONE) {
        diplomacy_mode = DIPLOMACY_MENU;
        Choose_Diplomacy_Opening();
    }
    Load_Diplomacy_Screen();
    message_variant = -1;
    /* a proposal: the screen opens on the wizard's greeting and the proposal follows a click;
       the test of MESSAGE_ASKS_TO_TURN_ON_WIZARD, already in the range, is the game's own */
    if ((cur_message >= MESSAGE_PROPOSES_WIZARD_PACT && cur_message <= MESSAGE_BEGS_FOR_PEACE)
        || cur_message == MESSAGE_OFFERS_GOLD_FOR_WAR || cur_message == MESSAGE_ASKS_TO_TURN_ON_WIZARD) {
        proposal_message = cur_message;
        cur_message = MESSAGE_GREETS_WARMLY;
        diplomacy_mode = DIPLOMACY_PROPOSAL;
        requested_target = wizard_records[PLAYER_HUMAN].war_request_target[diplomacy_wizard];
    }
    click_area = NO_CONTROL;
    /* LATENT BUG: a wizard that refused to talk would leave the player on a diplomacy screen that
       could never be left. With no message pending (cur_message MESSAGE_NONE), Choose_Diplomacy_Opening may set
       DIPLOMACY_REFUSED, for which the loop has no case that sets done; but Deliver_Diplomacy_Messages
       calls this only for a wizard with a message pending. */
    while (!done) {
        Mark_Time();
        input = Get_Input();
        switch (diplomacy_mode) {
        case DIPLOMACY_PROPOSAL:
            if (input == -1 || input == click_area) {
                proceed = Ask_Break_Alliance_With_Enemy();
                if (proceed) {
                    cur_message = proposal_message;
                    message_variant = -1;
                    input = Get_Proposal_Reply();
                    if (input == 0) {
                        if (cur_message == MESSAGE_PROPOSES_WIZARD_PACT)
                            Set_Treaty(PLAYER_HUMAN, diplomacy_wizard, TREATY_WIZARD_PACT);
                        if (cur_message == MESSAGE_PROPOSES_ALLIANCE)
                            Set_Treaty(PLAYER_HUMAN, diplomacy_wizard, TREATY_ALLIANCE);
                        if (cur_message == MESSAGE_PROPOSES_PEACE) {
                            Make_Peace_Treaty(PLAYER_HUMAN, diplomacy_wizard);
                            if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] < 80)
                                wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] += 20;
                            wizard_records[diplomacy_wizard].relations[PLAYER_HUMAN] =
                                wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard];
                            Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
                            Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
                        }
                        if (cur_message == MESSAGE_ASKS_TO_TURN_ON_WIZARD)
                            Declare_War(PLAYER_HUMAN, requested_target);
                        /* BUG: a player who accepts a computer wizard's wizard pact, alliance or peace
                           at once still gets its incentive, gold or a spell that was never offered.
                           Get_Proposal_Reply offers incentive_gold and incentive_spell only after a
                           refusal, but returns 0 for an acceptance either way, and this pays them on
                           any 0. Fixed in CP 1.60 (W077DIPL). */
                        if (cur_message == MESSAGE_PROPOSES_WIZARD_PACT
                            || cur_message == MESSAGE_PROPOSES_ALLIANCE
                            || cur_message == MESSAGE_PROPOSES_PEACE) {
                            Add_Gold(human_player, wizard_records[PLAYER_HUMAN].incentive_gold[diplomacy_wizard]);
                            /* BUG: the player never gets a Life spell from True Light on or a Death
                               spell offered as an incentive. incentive_spell is a signed char, so a
                               number of 128 or more comes out negative, and Learn_Spell marks a byte
                               before the player's spells as known instead. */
                            if (wizard_records[PLAYER_HUMAN].incentive_spell[diplomacy_wizard] != SPELL_NONE)
                                Learn_Diplomacy_Spell(PLAYER_HUMAN,
                                    wizard_records[PLAYER_HUMAN].incentive_spell[diplomacy_wizard]);
                        }
                    } else if (cur_message == MESSAGE_ASKS_TO_TURN_ON_WIZARD) {
                        Break_Treaty(diplomacy_wizard, PLAYER_HUMAN);
                    }
                    /* BUG: a spell exchange a computer wizard proposes gives the player the spell
                       chosen for nothing: the wizard never receives the spell it asked for. For
                       MESSAGE_PROPOSES_SPELL_EXCHANGE only the player is passed to Learn_Diplomacy_Spell; nothing gives
                       diplomacy_wizard its exchange_spell_wanted. Fixed in CP 1.60 (W075DIPL). */
                    if (input > -1 && cur_message == MESSAGE_PROPOSES_SPELL_EXCHANGE)
                        Learn_Diplomacy_Spell(PLAYER_HUMAN,
                            wizard_records[PLAYER_HUMAN].exchange_spells[diplomacy_wizard][input]);
                }
                Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
                if (cur_message == MESSAGE_PROPOSES_WIZARD_PACT || cur_message == MESSAGE_PROPOSES_ALLIANCE)
                    wizard_records[PLAYER_HUMAN].treaty_interest[diplomacy_wizard] -= Roll_Die(30) + 20;
                if (cur_message == MESSAGE_PROPOSES_PEACE)
                    wizard_records[PLAYER_HUMAN].peace_interest[diplomacy_wizard] -= Roll_Die(50) + 50;
                if (cur_message == MESSAGE_PROPOSES_SPELL_EXCHANGE)
                    wizard_records[PLAYER_HUMAN].exchange_interest[diplomacy_wizard] -= Roll_Die(30) + 20;
                done = 1;
            }
            break;
        case DIPLOMACY_MESSAGE:
            Show_Diplomacy_Reply(cur_message, ANSWER_ACCEPTS);
            done = 1;
            break;
        case DIPLOMACY_MENU:
            if (input == -1)
                done = 1;
            if (input == click_area) {
                Run_Diplomacy_Menu();
                done = 1;
            }
            break;
        }
        Clear_Controls();
        click_area = NO_CONTROL;
        switch (diplomacy_mode) {
        case DIPLOMACY_MENU:
        case DIPLOMACY_REFUSED:
        case DIPLOMACY_PROPOSAL:
            click_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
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
    cur_screen = SCREEN_MAGIC;
    Load_World_Data_Space();
    Load_Pictures_For_Overland();
    Play_Background_Music();
}

/*
 * At each turn's end, the computer wizards' diplomacy among themselves: each pair that has met may,
 * by chance and mood, make a wizard pact or alliance, exchange spells, warm relations, make peace
 * or turn on each other; then each wizard joins its allies' wars. Does nothing while the human is
 * banished (casting the Spell of Return, SPELL_SPELL_OF_RETURN); returns 0 then, else nothing.
 * Changed in CP 1.60 (W076DIPL): each computer wizard considers breaking its treaty with, or
 * declaring war on, each other computer wizard every turn, not only on the turns its talks roll
 * comes up.
 * Changed in CP 1.60 (W079DIPL): a computer wizard no longer reacts to another computer wizard's
 * units near its cities, so they no longer break treaties with each other over them.
 * Changed in CP 1.60 (W080DIPL): a computer wizard no longer declares war on every computer wizard
 * at war with its ally.
 * Changed in CP 1.60 (W452DIPL): a computer wizard allied with two wizards at war with each other
 * no longer breaks one of the alliances.
 * Changed in CP 1.60 (W576DIPL): two computer wizards warm to each other on a roll of 1 in 3
 * instead of 1 in 20, by 9 to 12 instead of 6 to 10.
 * Changed in CP 1.60 (W631FIX): computer wizards keep up their diplomacy with each other while the
 * human player is banished.
 */
int far Computer_Wizard_Diplomacy(void)
{
    int wizard;
    int other_wizard;
    int mood;
    int enemy;
    int spell_wizard_lacks;     /* a spell other_wizard knows and wizard does not */
    int spell_other_lacks;     /* a spell wizard knows and other_wizard does not */
    int num_wizard_lacks;
    int num_other_lacks;
    int score;

    if (wizard_records[human_player].casting_spell == SPELL_SPELL_OF_RETURN)
        return 0;
    for (wizard = 1; wizard < num_players; wizard++) {
        for (other_wizard = 1; other_wizard < num_players; other_wizard++) {
            if (wizard_fortresses[wizard].active != 1) continue;
            if (wizard_fortresses[other_wizard].active != 1) continue;
            if (wizard == other_wizard) continue;
            /* talks more often at the harder difficulties */
            if (Roll_Die(15 - game_difficulty * 2) != 1) continue;
            if (wizard_records[wizard].contacted[other_wizard] != 1) continue;
            mood = wizard_records[wizard].hidden_relations[other_wizard]
                + wizard_records[wizard].relations[other_wizard]
                + personality_relation_bonus[wizard_records[other_wizard].personality];
            score = mood + Roll_Die(100);
            score = score + (Roll_Die(5) + 3) * game_difficulty;
            if (wizard_records[wizard].treaty[other_wizard] == TREATY_WIZARD_PACT)
                score += 10;
            if (wizard_records[wizard].treaty[other_wizard] == TREATY_ALLIANCE)
                score += 20;
            /* BUG: two allied computer wizards whose talks go best drop their alliance to a wizard
               pact. With score plus treaty_interest over 150 and an alliance, the first test (treaty !=
               TREATY_ALLIANCE) fails and the second (treaty != TREATY_WIZARD_PACT) passes, so Set_Treaty sets a pact.
               Fixed in CP 1.60 (W078DIPL). */
            if (score + wizard_records[wizard].treaty_interest[other_wizard] > 150
                && wizard_records[wizard].treaty[other_wizard] != TREATY_ALLIANCE) {
                Set_Treaty(wizard, other_wizard, TREATY_ALLIANCE);
            } else if (score + wizard_records[wizard].treaty_interest[other_wizard] > 150
                && wizard_records[wizard].treaty[other_wizard] != TREATY_WIZARD_PACT) {
                Set_Treaty(wizard, other_wizard, TREATY_WIZARD_PACT);
            } else if (wizard_records[wizard].exchange_interest[other_wizard] + 80 < score) {
                num_wizard_lacks = List_Exchange_Spells(wizard, other_wizard, 1, tradable_spells);
                spell_wizard_lacks = tradable_spells[0];
                num_other_lacks = List_Exchange_Spells(other_wizard, wizard, 1, tradable_spells);
                spell_other_lacks = tradable_spells[0];
                if (num_wizard_lacks > 0 && num_other_lacks > 0) {
                    /* BUG: computer wizards' spell exchanges with each other teach neither of them
                       anything. Learn_Diplomacy_Spell gives other_wizard spell_wizard_lacks and wizard
                       spell_other_lacks, each the spell its receiver already knows.
                       Fixed in CP 1.60 (W544DIPL). */
                    Learn_Diplomacy_Spell(other_wizard, spell_wizard_lacks);
                    Learn_Diplomacy_Spell(wizard, spell_other_lacks);
                }
            }
            if (Roll_Die(20) == 1)
                Change_Relations(Roll_Die(5) + 5, wizard, other_wizard, MESSAGE_THANKS_FOR_TRIBUTE, 0, 0);
            /* BUG: two computer wizards at war make peace only on a peace interest over about 100,
               and their mood plays no part. The test adds message_variant, the diplomacy screen's last
               message variant (-1 to 14), to peace_interest where score is meant.
               Fixed in CP 1.60 (W078DIPL). */
            if (wizard_records[wizard].treaty[other_wizard] == TREATY_WAR
                && message_variant + wizard_records[wizard].peace_interest[other_wizard] > 100)
                Make_Peace_Treaty(wizard, other_wizard);
            Lower_Diplomacy_Interest(wizard, other_wizard);
            Lower_Diplomacy_Interest(wizard, other_wizard);
            Lower_Diplomacy_Interest(wizard, other_wizard);
            Break_Conflicting_Alliances();
            Consider_Treaty_Break_Or_War(wizard, other_wizard);
            if (wizard_records[wizard].diplomacy_message[other_wizard] == MESSAGE_NONE)
                React_To_Units_Near_Cities(other_wizard, wizard);
        }
    }
    /* an ally of a wizard declares war on each computer wizard at war with it */
    for (wizard = 1; wizard < num_players; wizard++) {
        for (other_wizard = 1; other_wizard < num_players; other_wizard++) {
            if (wizard_fortresses[wizard].active != 1) continue;
            if (wizard_fortresses[other_wizard].active == 1
                && wizard_records[wizard].treaty[other_wizard] == TREATY_ALLIANCE) {
                for (enemy = 1; enemy < num_players; enemy++) {
                    if (wizard_fortresses[enemy].active == 1 && enemy != wizard && enemy != other_wizard
                        && wizard_records[enemy].treaty[wizard] == TREATY_WAR
                        && wizard_records[enemy].treaty[other_wizard] != TREATY_WAR)
                        Declare_War(other_wizard, enemy);
                }
            }
        }
    }
}

/*
 * Shows diplomacy_wizard's proposal cur_message to the human player (a treaty, peace, a war on
 * another wizard or a spell exchange) and asks for the reply, offering the wizard's incentive
 * once if the player refuses. Returns 0 for Accept or Agree, 1 for a refusal, and for a spell
 * exchange the index of the spell taken or -1 for Forget It. MESSAGE_OFFERS_GOLD_FOR_WAR just stays up until a
 * click and returns 1.
 */
int far Get_Proposal_Reply(void)
{
    int reply;
    int default_reply;
    int unused_click_area;
    int forget_it_reply;     /* the Forget It line of a spell exchange; NO_CONTROL for the others */
    int wording;
    char spell_name[80];
    int i;
    int text_height;

    Build_Diplomacy_Message(cur_message, diplomacy_wizard);
    forget_it_reply = NO_CONTROL;
    for (i = 0; i < MAX_MENU_OPTIONS; i++)
        strcpy(menu_options[i], "[ ");
    switch (cur_message) {
    case MESSAGE_PROPOSES_WIZARD_PACT:
    case MESSAGE_PROPOSES_ALLIANCE:
    case MESSAGE_PROPOSES_PEACE:
        strcat(menu_options[0], "Accept");
        strcat(menu_options[1], "Reject");
        menu_options[2][0] = 0;
        default_reply = 1;
        break;
    case MESSAGE_ASKS_TO_TURN_ON_WIZARD:
        strcat(menu_options[0], "Agree");
        strcat(menu_options[1], "Forget It");
        menu_options[2][0] = 0;
        default_reply = 1;
        break;
    case MESSAGE_PROPOSES_SPELL_EXCHANGE:
        i = 0;     /* a dead store the game has */
        for (i = 0; i < wizard_records[PLAYER_HUMAN].num_exchange_spells[diplomacy_wizard] && i < 4; i++) {
            Far_String_Copy(spell_name, 0, spell_data
                + wizard_records[PLAYER_HUMAN].exchange_spells[diplomacy_wizard][i]);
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
    Set_Text_Background_Color(0xBB);
    Set_Font_Line_Spacing(1);
    text_height = Get_Wrapped_Text_Height(245, message_text);
    if (text_height > 39) {
        Set_Font_Line_Spacing(0);
        text_height = Get_Wrapped_Text_Height(245, message_text);
    }
    if (cur_message == MESSAGE_OFFERS_GOLD_FOR_WAR || cur_message == MESSAGE_PROPOSES_SPELL_EXCHANGE) {
        /* the message stays up until a click or key */
        Clear_Controls();
        unused_click_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
        while (!Get_Input()) {
            Mark_Time();
            Draw_Diplomacy_Proposal_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(3);
        }
        reply = 1;
        if (cur_message == MESSAGE_PROPOSES_SPELL_EXCHANGE) {
            strcpy(message_text, "In exchange you will receive:");
            Set_Font(1, 4, 3);
            Set_Text_Background_Color(0xBB);
            reply = Run_List_Menu(38, 147, 245, "", menu_options[0], 100, &reply, 0, 15, 11, 0, 0, 0, -1);
        }
    } else {
        Set_Font(1, 4, 3);
        Set_Text_Background_Color(0xBB);
        reply = Run_List_Menu(38, text_height + 133, 245, "", menu_options[0], 100, &reply, 0, 15, 11, 0, 0, 0, -1);
        if ((reply == 1 || reply == -1)
            && (wizard_records[PLAYER_HUMAN].incentive_spell[diplomacy_wizard] != SPELL_NONE
            || wizard_records[PLAYER_HUMAN].incentive_gold[diplomacy_wizard] != 0)) {
            wording = Roll_Die(2);
            if (wording == 1)
                strcpy(message_text, "What if we were to also offer ");
            else
                strcpy(message_text, "Perhaps you would reconsider if we also provided ");
            Append_Incentive_Text(wizard_records[PLAYER_HUMAN].incentive_spell[diplomacy_wizard],
                wizard_records[PLAYER_HUMAN].incentive_gold[diplomacy_wizard]);
            if (wording == 1)
                strcat(message_text, " as an incentive");
            strcat(message_text, "?");
            Set_Font_Style_Shadow_Down(4, 4);
            Set_Text_Shadow_Color(0);
            Set_Text_Background_Color(0xBB);
            Set_Font_Line_Spacing(1);
            text_height = Get_Wrapped_Text_Height(245, message_text);
            if (text_height > 39) {
                Set_Font_Line_Spacing(0);
                text_height = Get_Wrapped_Text_Height(245, message_text);
            }
            Set_Font(1, 4, 3);
            Set_Text_Background_Color(0xBB);
            if (cur_message == MESSAGE_ASKS_TO_TURN_ON_WIZARD)
                reply = 0;
            else
                reply = 1;
            reply = Run_List_Menu(38, text_height + 133, 245, "", menu_options[0], 100, &reply, 0, 15, 11, 0, 0, 0, -1);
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
    Set_Text_Background_Color(0xBB);
    Set_Font_Line_Spacing(1);
    height = Get_Wrapped_Text_Height(245, message_text);
    if (height > 39)
        Set_Font_Line_Spacing(0);
    Draw_Wrapped_Text(38, 140, 245, message_text, ALIGN_LEFT);
}

/*
 * Puts diplomacy message `message` from wizard `wizard` into message_text. When message_variant is
 * -1, picks a variant of it from DIPLOMSG, fills in its codes (names of wizards, cities,
 * spells, units and treaties, gold, the year), caches it, plays its music and sets the portrait's
 * mood; else copies the cache.
 */
void far Build_Diplomacy_Message(int message, int wizard)
{
    int i;
    int unused;
    int entry;     /* a copy of message */
    char buf[30];
    int pos = 0;

    unused = 0;
    entry = message;
    if (message_variant == -1) {
        Load_LBX_Records_To_Buffer("DIPLOMSG", 0, &message_header, message, 1,
            sizeof(struct Message_Header));
        /* against a single opponent the first variant is twice as likely and the last never picked */
        if (num_players == 2)
            message_variant = Roll_Die(message_header.num_variants) - 2;
        else
            message_variant = Roll_Die(message_header.num_variants) - 1;
        if (message_variant < 0)
            message_variant = 0;
        Load_LBX_Records_To_Buffer("DIPLOMSG", 1, message_cache,
            message_variant + entry * DIPLOMSG_VARIANTS, 1, TEXT_RECORD_SIZE);
        for (i = 0; i < TEXT_RECORD_SIZE && message_cache[i] != 0; i++) {
            message_text[pos] = message_cache[i];
            switch (message_text[pos]) {
            case DIPLOMSG_PLAYER:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[PLAYER_HUMAN].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_SPEAKER:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[wizard].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_SUBJECT_WIZARD:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[wizard_records[PLAYER_HUMAN].diplomacy_subject[wizard]].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_CITY:
                Far_String_Copy(message_text + pos, 0,
                    city_list[wizard_records[PLAYER_HUMAN].diplomacy_city[wizard]].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_CITY_SIZE:
                strcpy(message_text + pos,
                    city_size_names[city_list[wizard_records[PLAYER_HUMAN].diplomacy_city[wizard]].size]);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_WAR_TARGET:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[wizard_records[PLAYER_HUMAN].war_request_target[wizard]].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_PROPOSED_ENEMY:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[wizard_records[PLAYER_HUMAN].proposed_enemy[wizard]].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_GOLD:
                message_text[pos] = 0;
                itoa(wizard_records[PLAYER_HUMAN].proposed_gold[wizard], buf, 10);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_WANTED_SPELL:
                message_text[pos] = 0;
                Far_String_Copy(buf, 0, spell_data[wizard_records[PLAYER_HUMAN].exchange_spell_wanted[wizard]].name);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_GOLD_OFFER:
                message_text[pos] = 0;
                itoa(wizard_records[PLAYER_HUMAN].proposed_gold[wizard], buf, 10);
                strcat(message_text, buf);
                strcat(message_text, " gold");
                pos = strlen(message_text);
                break;
            case DIPLOMSG_BROKEN_TREATY:
                message_text[pos] = 0;
                if (wizard_records[PLAYER_HUMAN].broken_treaty[wizard] == TREATY_ALLIANCE)
                    strcat(message_text, "Alliance");
                else if (wizard_records[PLAYER_HUMAN].broken_treaty[wizard] == TREATY_WIZARD_PACT)
                    strcat(message_text, "Wizard Pact");
                else
                    strcat(message_text, "treaty");
                pos = strlen(message_text);
                break;
            case DIPLOMSG_SUBJECT_SPELL:
                message_text[pos] = 0;
                Far_String_Copy(buf, 0, spell_data[wizard_records[PLAYER_HUMAN].diplomacy_subject[wizard]].name);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_SUBJECT_UNIT:
                message_text[pos] = 0;
                strcat(message_text, unit_types[wizard_records[PLAYER_HUMAN].diplomacy_subject[wizard]].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_A_OR_AN:
                message_text[pos] = 0;
                strcat(message_text,
                    Indefinite_Article(unit_types[wizard_records[PLAYER_HUMAN].diplomacy_subject[wizard]].name));
                pos = strlen(message_text);
                break;
            case DIPLOMSG_TREATY:
                message_text[pos] = 0;
                if (wizard_records[PLAYER_HUMAN].treaty[wizard] == TREATY_ALLIANCE)
                    strcat(message_text, "Alliance");
                else if (wizard_records[PLAYER_HUMAN].treaty[wizard] == TREATY_WIZARD_PACT)
                    strcat(message_text, "Wizard Pact");
                else
                    strcat(message_text, "treaty");
                pos = strlen(message_text);
                break;
            case DIPLOMSG_YEAR:
                message_text[pos] = 0;
                itoa(game_turn / MONTHS_PER_YEAR + FIRST_GAME_YEAR, buf, 10);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_REPLY_SPELL:
                message_text[pos] = 0;
                Far_String_Copy(buf, 0, spell_data[reply_spell].name);
                strcat(message_text, buf);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_ASKED_WAR_TARGET:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[war_target].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_REQUESTED_TARGET:
                message_text[pos] = 0;
                strcat(message_text, wizard_records[requested_target].name);
                pos = strlen(message_text);
                break;
            case DIPLOMSG_REPLY_GOLD:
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
        Play_Diplomacy_Music(message_header.music);
        portrait_mood = message_header.mood;
    } else {
        strcpy(message_text, message_cache);
    }
}
