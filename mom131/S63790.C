#include "MOM.H"
int num_allies;
int *ally_list; /* wizard indexes of the diplomacy wizard's allies */
int *war_target_list; /* wizard indexes the diplomacy wizard may declare war on */
int last_acceptance_score; /* below -75 refused, below 0 a counter-offer, else accepted */
char g_C310[2];
char *g_C312[6];
char *g_C31E;
int g_4C44 = 0;
int num_war_targets = 0;
char *diplomacy_menu_options[7] = {"[ Propose Treaty", "[ Threaten/Break Treaty", "[ Offer Tribute", "[ Exchange Spells", "[ Good Bye", "", ""};
char *treaty_menu_options[7] = {"[ Wizard Pact", "[ Alliance", "[ Peace Treaty", "[ Declaration of War on Another Wizard", "[ Break Alliance With Another Wizard", "[ Forget It", ""};
char *threaten_menu_options[6] = {"[ Break Wizard Pact", "[ Break Alliance", "[ Threaten To Attack", "[ Forget It", "", 0};
char agree_options[48] = {91, 32, 65, 103, 114, 101, 101, 32, 32, 32, 32, 0, 91, 32, 70, 111, 114, 103, 101, 116, 32, 73, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
char *serve_prompt = "How may I serve you:";
char *propose_treaty_prompt = "You propose a treaty: ";
char *your_actions_prompt = "Your actions: ";
/*
 * Runs the diplomacy session with the wizard diplomacy_wizard: returns 0 at once for messages 54
 * and 1; otherwise opens the screen, shows the pending message or the main menu until done, then
 * restores the game screen.
 */
int far FUN_63790(void)
{
    int key;
    register int done, input;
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
    if (cur_message == 54 || cur_message == 1) return 0;
    if (cur_message == 0) {
        diplomacy_mode = 0;
        Choose_Diplomacy_Opening();
    }
    Load_Diplomacy_Screen();
    message_variant = -1;
    if ((cur_message >= 45 && cur_message <= 49) || cur_message == 2 || cur_message == 47) {
        proposal_message = cur_message;
        cur_message = 42;
        diplomacy_mode = 2;
        requested_target = wizard_records[0].war_request_target[diplomacy_wizard];
    }
    key = -1000;
    while (done == 0) {
        Mark_Time();
        input = Get_Input();
        switch (diplomacy_mode) {
        case 6:
            Show_Diplomacy_Reply(cur_message, 3);
            done = 1;
            break;
        case 0:
            if (input == -1) done = 1;
            if (input == key) {
                FUN_63B23();
                done = 1;
            }
            break;
        case 1:
            if (input == -1 || input == key) done = 1;
            break;
        }
        Clear_Controls();
        key = -1000;
        switch (diplomacy_mode) {
        case 0:
        case 1:
        case 2:
            key = Add_Click_Area(0, 0, 319, 199, "", -1);
            break;
        }
        if (done == 0) {
            Draw_Diplomacy_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(3);
        }
    }
    Fade_Music_And_Stop_Sound();
    Disable_Redraw_Routine();
    Clear_Controls();
    cur_screen = 6;
    Fade_Out_4_Steps();
    screen_transition = 2;
    Load_World_Data_Space();
    Replace_Known_Research_Spell(1);
    Load_Pictures_For_Overland();
    Play_Background_Music();
}

/* Redraws the diplomacy screen: the portrait (none in diplomacy_mode 1), its frame, the Relations
   images and, in modes 0 to 2, the wizard's current message cur_message at (38, 140). */
void far Draw_Diplomacy_Screen(void)
{
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    if (diplomacy_mode != 1) Draw_Diplomacy_Portrait();
    Draw_Picture(95, 1, portrait_frame_picture);
    Draw_Relations_Images();
    switch (diplomacy_mode) {
    case 0:
    case 1:
    case 2:
        Set_Font_Style_Shadow_Down(4, 4);
        Set_Text_Shadow_Color(0);
        Set_Text_Background_Color(187);
        Set_Font_Line_Spacing(1);
        Build_Diplomacy_Message(cur_message, diplomacy_wizard);
        Draw_Wrapped_Text(38, 140, 245, message_text, 0);
        break;
    }
}

/* Appends a diplomacy incentive to message_text: "<spell name> spell" if spell (a spell_data
   index) is not 0, else "<gold> gold"; appends nothing when gold is 0, even for a spell. */
int far Append_Incentive_Text(int spell, int gold)
{
    char text[30];

    if (gold == 0) {
        return 0;
    }
    if (spell != 0) {
        Far_String_Copy(text, 0, &spell_data[spell]);  /* the name opens the record */
        strcat(message_text, text);
        strcat(message_text, " spell");
    } else {
        itoa(gold, text, 10);
        strcat(message_text, text);
        strcat(message_text, " gold");
    }
}

/* Redraws the diplomacy screen under a menu: the portrait, its frame, the Relations images and the
   prompt in message_text at (38, 138), closer spaced if it is over 39 pixels tall. */
void far Draw_Diplomacy_Menu_Screen(void)
{
    register int height;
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
    if (height > 39) {
        Set_Font_Line_Spacing(0);
        height = Get_Wrapped_Text_Height(245, message_text);  /* measured again, but never used */
    }
    Draw_Wrapped_Text(38, 138, 245, message_text, 0);
}

/*
 * Runs the diplomacy main menu loop, greying out options by relations, ending with a reply if the
 * wizard is too hostile, and dispatching to the proposal, threat and other submenus until the
 * player leaves.
 */
void far FUN_63B23(void)
{
    int choice;
    int active[10];
    register int i, done;
    done = 0;
    while (done == 0) {
        choice = 0;
        for (i = 0; i < 6; i++) active[i] = 1;
        if (wizard_records[0].treaty[diplomacy_wizard] >= 3) {
            active[1] = 0;
            active[3] = 0;
        }
        List_Exchange_Spells_And_Costs(human_player, diplomacy_wizard, 0);
        if (wizard_records[0].gold < 25 && num_tradable_spells == 0) active[2] = 0;
        if (Lowest_Diplomacy_Interest() < -100) {
            Show_Diplomacy_Reply(71, 3);
            done = 1;
            continue;
        }
        Set_Redraw_Routine(Draw_Diplomacy_Menu_Screen, 3);
        Set_Input_Delay(1);
        strcpy(message_text, serve_prompt);
        for (i = 0; i < 7; i++) strcpy(menu_options[i], diplomacy_menu_options[i]);
        Set_Font(1, 4, 3);
        Set_Text_Background_Color(187);
        choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, active, 15, 11, 0, 0, 0, -1);
        switch (choice) {
        case -1:
        case 4:
            done = 1;
            break;
        case 0:
            FUN_63CC5();
            break;
        case 1:
            FUN_646A2();
            break;
        case 2:
            Offer_Tribute();
            if (cur_message == 71) done = 1;
            break;
        case 3:
            Exchange_Spells();
            break;
        }
    }
    Set_Redraw_Routine(Draw_Diplomacy_Screen, 3);
    Set_Input_Delay(1);
}

/*
 * Shows a six-option diplomacy menu, greying out options by the wizards' relations, resolves the
 * chosen proposal, and shows the reply.
 */
void far FUN_63CC5(void)
{
    int choice, msg, unused;
    int active[10];
    register int result, i;
    choice = 0;
    for (i = 0; i < 6; i++) active[i] = 1;
    strcpy(message_text, propose_treaty_prompt);
    if (wizard_records[0].treaty[diplomacy_wizard] != 0) active[0] = 0;
    if (wizard_records[0].treaty[diplomacy_wizard] >= 2) active[1] = 0;
    if (wizard_records[0].treaty[diplomacy_wizard] < 3) active[2] = 0;
    if (wizard_records[0].treaty[diplomacy_wizard] >= 3) active[3] = 0;
    num_war_targets = 0;
    for (i = 1; i < num_players; i++) {
        if (wizard_records[diplomacy_wizard].contacted[i] == 1 && wizard_records[0].contacted[i] == 1 && wizard_records[diplomacy_wizard].treaty[i] < 3 && i != diplomacy_wizard) {
            war_target_list[num_war_targets] = i;
            num_war_targets++;
        }
    }
    if (num_war_targets == 0) active[3] = 0;
    num_allies = 0;
    for (i = 1; i < num_players; i++) {
        if (wizard_records[diplomacy_wizard].contacted[i] == 1 && wizard_records[diplomacy_wizard].treaty[i] == 2 && i != diplomacy_wizard) {
            ally_list[num_allies] = i;
            num_allies++;
        }
    }
    if (num_allies == 0) active[4] = 0;
    for (i = 0; i < 6; i++) strcpy(menu_options[i], treaty_menu_options[i]);
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(2);
    choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, active, 15, 11, 0, 0, 0, -1);
    switch (choice) {
    case 0:
        if (wizard_records[0].relations[diplomacy_wizard] > 10) result = Roll_Proposal_Acceptance(75, 0);
        else result = 0;
        if (result == 1 || result == 2) result = FUN_643DB(result);
        if (result == 3) Set_Treaty(0, diplomacy_wizard, 1);
        msg = 51;
        break;
    case 1:
        if (wizard_records[0].relations[diplomacy_wizard] > 50) result = Roll_Proposal_Acceptance(125, 0);
        else result = 0;
        if (result == 1 || result == 2) result = FUN_643DB(result);
        if (result == 3) Set_Treaty(0, diplomacy_wizard, 2);
        msg = 52;
        break;
    case 2:
        result = Roll_Proposal_Acceptance(60, 0);
        if (result == 1 || result == 2) result = FUN_643DB(result);
        if (result == 3) Make_Peace_Treaty(0, diplomacy_wizard);
        Lower_Diplomacy_Interest(0, diplomacy_wizard);
        Lower_Diplomacy_Interest(0, diplomacy_wizard);
        msg = 53;
        break;
    case 3:
        war_target = Choose_Diplomacy_Target_Wizard(0);
        result = 2;
        msg = 56;
        if (war_target != 0) {
            if (wizard_records[0].treaty[diplomacy_wizard] == 2 && wizard_records[0].treaty[war_target] == 3) {
                if (Roll_Die(8) < 5) result = 3;
                else result = 2;
            } else {
                unused = wizard_records[diplomacy_wizard].treaty[war_target] * 30 + 150;
                result = Roll_Proposal_Acceptance(wizard_records[diplomacy_wizard].relations[war_target] + 150, 0);
            }
            if (result == 1 || result == 2) result = FUN_643DB(result);
            if (result == 3) Declare_War(diplomacy_wizard, war_target);
            msg = 56;
        } else choice = -1;
        break;
    case 4:
        requested_target = Choose_Diplomacy_Target_Wizard(1);
        if (requested_target != 0) {
            if (wizard_records[diplomacy_wizard].relations[0] > 24) {
                result = Roll_Proposal_Acceptance(wizard_records[diplomacy_wizard].relations[requested_target] + 175, 0);
                if (result == 1 || result == 2) result = FUN_643DB(result);
                if (result == 3) Break_Treaty(diplomacy_wizard, requested_target);
            } else result = 2;
            msg = 55;
        } else choice = -1;
        break;
    case 5:
        choice = -1;
        break;
    }
    if (choice != -1 && result != 1) Show_Diplomacy_Reply(msg, result);
}

/* Asks the player which wizard diplomacy_wizard should declare war on (break_alliance 0, from
   war_target_list) or break its alliance with (1, from ally_list); returns that wizard, 0 for Forget It. */
int far Choose_Diplomacy_Target_Wizard(int break_alliance)
{
    int choice, num_wizards;
    int i;
    num_wizards = break_alliance == 0 ? num_war_targets : num_allies;
    for (i = 0; i < num_wizards; i++) {
        strcpy(menu_options[i], "[ ");
        if (break_alliance == 0) strcat(menu_options[i], wizard_records[war_target_list[i]].name);
        else strcat(menu_options[i], wizard_records[ally_list[i]].name);
    }
    strcpy(menu_options[i], "[ Forget It");
    menu_options[i + 1][0] = 0;
    strcpy(message_text, break_alliance == 0 ? "Who should I declare war on?" : "Who should I break my treaty with?");
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(187);
    /* BUG: choice is never set before the menu reads it as its highlighted entry, so the list may
       open with whichever wizard (or Forget It) a leftover stack value names highlighted, not the first. */
    choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
    if (choice == -1) return 0;
    if (choice == num_wizards) return 0;
    if (break_alliance == 0) return war_target_list[choice];
    else return ally_list[choice];
}

/*
 * Shows diplomacy_wizard's reply message (DIPLOMSG) until the player clicks. For a proposal's reply
 * (51-66) a refusal (result 0-2) shows instead a stored reply, the broken-treaty rebuke (58) or the
 * plain refusal (57); an acceptance (result 3) may instead hand over the wizard's owed tribute spell (54).
 */
void far Show_Diplomacy_Reply(int message, int result)
{
    int done, click_area;
    register int reply, is_proposal_reply;
    reply = message;
    is_proposal_reply = 0;
    if (reply == 57) is_proposal_reply = 1;
    if (reply >= 58 && reply <= 66) is_proposal_reply = 1;
    if (reply >= 51 && reply <= 56) is_proposal_reply = 1;
    cur_message = reply;
    if (is_proposal_reply == 1) {
        switch (result) {
        case 0:
        case 1:
        case 2:
            if (wizard_records[0].reply_message[diplomacy_wizard] != 0 && Roll_Die(2) == 1) {
                cur_message = wizard_records[0].reply_message[diplomacy_wizard];
                wizard_records[0].reply_message[diplomacy_wizard] = 0;
            } else if (wizard_records[0].broken_treaty[diplomacy_wizard] != 0 && Roll_Die(4) == 1) {
                wizard_records[0].broken_treaty[diplomacy_wizard] = 0;
                cur_message = 58;
            } else cur_message = 57;
            break;
        case 3:
            if (Roll_Die(4) == 1 && wizard_records[0].tribute_spell[diplomacy_wizard] != 0) {
                reply_spell = wizard_records[0].tribute_spell[diplomacy_wizard];
                wizard_records[0].tribute_spell[diplomacy_wizard] = 0;
                cur_message = 54;
            } else cur_message = reply;
            break;
        }
    } else cur_message = reply;
    Set_Redraw_Routine(Draw_Diplomacy_Reply_Screen, 3);
    Set_Input_Delay(1);
    message_variant = -1;
    Build_Diplomacy_Message(cur_message, diplomacy_wizard);
    done = 0;
    Clear_Controls();
    click_area = Add_Click_Area(0, 0, 319, 199, "", -1);
    while (done == 0) {
        Mark_Time();
        if (Get_Input()) done = 1;
        if (done == 0) {
            Draw_Diplomacy_Reply_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(3);
        }
    }
    Clear_Controls();
}

/* Offers a spell or gold as an additional bargaining condition and applies the accepted payment. */
int far FUN_643DB(int mode)
{
    register int amount, available;
    int unit, choice, unused, kind, height;
    char text[80], name[30];
    unused = 0;
    amount = ((Roll_Die(8) + Roll_Die(8)) * game_turn / 25) * 25;
    if (amount > wizard_records[0].gold) amount = 0;
    List_Exchange_Spells_And_Costs(0, diplomacy_wizard, game_turn);
    if (num_tradable_spells > 0) unit = tradable_spells[0];
    else available = 0;
    if (!amount && !available) return 0;
    if ((available && mode == 1) || !amount) {
        Far_String_Copy(name, 0, &spell_data[unit]);
        strcpy(text, name);
        strcat(text, " spell");
        kind = 0;
    } else {
        itoa(amount, text, 10);
        strcat(text, " gold");
        kind = 1;
    }
    if (Roll_Die(2) == 1) {
        strcpy(message_text, "Perhaps if you were to throw in ");
        strcat(message_text, text);
        strcat(message_text, " we could deal.");
    } else {
        strcpy(message_text, "If you also offer me ");
        strcat(message_text, text);
        strcat(message_text, " I would accept.");
    }
    Set_Redraw_Routine(Draw_Diplomacy_Reply_Screen, 3);
    Set_Input_Delay(1);
    choice = 0;
    ((void (far *)(int, int))Set_Font)(4, 4);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(1);
    height = Get_Wrapped_Text_Height(245, message_text, 0);
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(187);
    choice = Run_List_Menu(38, height + 142, 245, "", "" - 0x46, 12, &choice, 0, 15, 11, 0, 0, 0, -1);
    if (choice == -1 || choice == 1) return 1;
    if (kind == 0) Learn_Diplomacy_Spell(diplomacy_wizard, unit);
    else {
        wizard_records[0].gold -= amount;
        Add_Gold(diplomacy_wizard, amount);
    }
    return 3;
}

/* Redraws the diplomacy screen under a reply or counter-offer: the portrait, the Relations images,
   the portrait's frame and the message in message_text at (38, 140). */
void far Draw_Diplomacy_Reply_Screen(void)
{
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Draw_Diplomacy_Portrait();
    Draw_Relations_Images();
    Draw_Picture(95, 1, portrait_frame_picture);
    Set_Font_Style_Shadow_Down(4, 4);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(1);
    Draw_Wrapped_Text(38, 140, 245, message_text, 0);
}

/*
 * Shows the treaty-breaking/threat menu; breaks the pact, or rolls a threat whose outcome may
 * declare war, cede a spell or pay gold, then shows the reply.
 */
void far FUN_646A2(void)
{
    int choice, result, roll, amount;
    long mine, theirs;
    int pct;
    int active[10];
    register int i, msg;
    choice = 0;
    for (i = 0; i < 6; i++) active[i] = 1;
    strcpy(message_text, your_actions_prompt);
    if (wizard_records[0].treaty[diplomacy_wizard] != 1) active[0] = 0;
    if (wizard_records[0].treaty[diplomacy_wizard] != 2) active[1] = 0;
    for (i = 0; i < 5; i++) strcpy(menu_options[i], threaten_menu_options[i]);
    *menu_options[5] = 0;
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(187);
    choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, active, 15, 11, 0, 0, 0, -1);
    result = 3;
    switch (choice) {
    case 0:
    case 1:
        Break_Treaty(0, diplomacy_wizard);
        msg = 5;
        choice = 0;
        break;
    case 2:
        choice = 0;
        if (!Fortress_Landmass_Unit_Costs(human_player, diplomacy_wizard, &theirs, &mine)) break;
        if (mine > theirs) {
            if (theirs > 0) pct = -(int)(mine * 100 / theirs) - 50;
            else pct = -100;
        } else {
            if (mine > 0) pct = (int)(theirs * 100 / mine) - 50;
            else pct = 100;
        }
        roll = personality_relation_bonus[wizard_records[diplomacy_wizard].personality] + wizard_records[0].hidden_relations[diplomacy_wizard] + pct + Roll_Die(100) + Roll_Die(100);
        wizard_records[0].diplomacy_reaction[diplomacy_wizard] -= Roll_Die(5);
        wizard_records[0].threats[diplomacy_wizard] = wizard_records[0].threats[diplomacy_wizard] + 1;
        wizard_records[0].relations[diplomacy_wizard] = wizard_records[0].relations[diplomacy_wizard] - Roll_Die(15);
        wizard_records[0].treaty_interest[diplomacy_wizard] = -120;
        if (wizard_records[0].relations[diplomacy_wizard] < -100) wizard_records[0].relations[diplomacy_wizard] = -100;
        wizard_records[diplomacy_wizard].relations[0] = wizard_records[0].relations[diplomacy_wizard];
        if (roll < 90) {
            if (roll < 0) {
                Declare_War(0, diplomacy_wizard);
                msg = 39;
            } else msg = 67;
        } else {
            msg = 67;
            if (roll >= 200) {
                List_Exchange_Spells_And_Costs(diplomacy_wizard, 0, 0);
                if (num_tradable_spells > 0) {
                    wizard_records[0].peace_turns[diplomacy_wizard] = Roll_Die(15) + 5;
                    msg = 70;
                    reply_spell = tradable_spells[0];
                    Learn_Diplomacy_Spell(0, reply_spell);
                }
            } else if (roll >= 90) {
                amount = (long)(Roll_Die(8) + 2) * game_turn / 25 * 25;
                if (wizard_records[diplomacy_wizard].gold < amount) {
                    if (wizard_records[diplomacy_wizard].gold > 0) amount = wizard_records[diplomacy_wizard].gold / 4;
                    else amount = 0;
                }
                if (amount != 0) {
                    wizard_records[0].peace_turns[diplomacy_wizard] = Roll_Die(15) + 5;
                    Add_Gold(human_player, amount);
                    msg = 69;
                    reply_gold = amount;
                }
            }
        }
        break;
    default:
        ;
    }
    for (i = 0; i < 10; i++) Lower_Diplomacy_Interest(0, diplomacy_wizard);
    if (choice != -1 && result != 1 && choice != 3) Show_Diplomacy_Reply(msg, result);
}

/*
 * Plays the diplomacy wizard's Music for a diplomacy message's music_mode (DIPLOMSG): 0 or 1 its
 * first MUSIC piece, 2 its second, if Background Music is on; does nothing if that mode already plays.
 */
int far Play_Diplomacy_Music(int music_mode)
{
    if (music_mode == cur_music_mode) return 0;
    if (background_music == 1) {
        switch (music_mode) {
        case 0:  /* 0 and 1 apart, each with its own call: the bytes need it */
            Play_Music_Or_Sound(wizard_music_1);
            break;
        case 1:
            Play_Music_Or_Sound(wizard_music_1);
            break;
        case 2:
            Play_Music_Or_Sound(wizard_music_2);
            break;
        }
    }
    cur_music_mode = music_mode;
}

/*
 * Draws the diplomacy wizard's portrait at (107, 13) by portrait_mood: 0-2 play the DIPLOMAC
 * appearing animation one frame further each redraw, then become 3 or 4, MOODWIZ frame 0 or 1;
 * 7 shows MOODWIZ frame 2, 5 and 6 draw nothing.
 */
void far Draw_Diplomacy_Portrait(void)
{
    register int x, y;
    int appear_frame, i;
    x = 107;
    y = 13;
    if (portrait_mood != drawn_portrait_mood) {
        switch (portrait_mood) {
        case 0: Set_Picture_Frame(portrait_appear_image, 0); break;
        case 1: Set_Picture_Frame(portrait_appear_image, 0); break;
        case 2: Set_Picture_Frame(portrait_appear_image, 0); break;
        case 3: Set_Picture_Frame(mood_portrait_picture, 0); break;
        case 4: Set_Picture_Frame(mood_portrait_picture, 1); break;
        case 5: Set_Picture_Frame(portrait_appear_image, 0); break;
        case 6: Set_Picture_Frame(portrait_appear_image, 0); break;
        case 7: Set_Picture_Frame(mood_portrait_picture, 2); break;
        }
    }
    appear_frame = Get_Picture_Frame(portrait_appear_image);
    Set_Draw_To_Back_Page();
    switch (portrait_mood) {
    case 0:
    case 1:
        if (appear_frame < 24) {
            Set_Picture_Frame(portrait_appear_image, 0);
            for (i = 0; i <= appear_frame; i++) Draw_Picture(x, y, portrait_appear_image);
        } else {
            Set_Picture_Frame(mood_portrait_picture, 0);
            Draw_Picture(x, y, mood_portrait_picture);
            portrait_mood = 3;
        }
        break;
    case 2:
        if (appear_frame < 24) {
            Set_Picture_Frame(portrait_appear_image, 0);
            for (i = 0; i <= appear_frame; i++) Draw_Picture(x, y, portrait_appear_image);
        } else {
            portrait_mood = 4;
            Set_Picture_Frame(mood_portrait_picture, 0);
            Draw_Picture(x, y, mood_portrait_picture);
            Draw_Picture(x, y, mood_portrait_picture);
        }
        break;
    case 3:
        Set_Picture_Frame(mood_portrait_picture, 0);
        Draw_Picture(x, y, mood_portrait_picture);
        break;
    case 4:
        Set_Picture_Frame(mood_portrait_picture, 0);
        Draw_Picture(x, y, mood_portrait_picture);
        Draw_Picture(x, y, mood_portrait_picture);
        break;
    case 7:
        Set_Picture_Frame(mood_portrait_picture, 0);
        Draw_Picture(x, y, mood_portrait_picture);
        Draw_Picture(x, y, mood_portrait_picture);
        Draw_Picture(x, y, mood_portrait_picture);
        break;
    case 5: break;
    }
    drawn_portrait_mood = portrait_mood;
}

/*
 * Opens the diplomacy screen: loads the diplomacy wizard's two MUSIC pieces, the DIPLOMAC background
 * and Relations images, draws them on both pages, plays the wizard's opening animation unless
 * diplomacy_mode is 1 (no portrait), then loads the portrait pictures and message buffers.
 */
void far Load_Diplomacy_Screen(void)
{
    int relation_level;  /* computed, never used */
    register int i;
    Fade_Music_And_Stop_Sound();
    Clear_Pictures_For_Diplomacy();
    Save_World_Data_Space();
    city_list = (struct City_Data far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(world_data_space, 0x2CA));
    wizard_music_1 = Append_LBX_Entry_To_Space("MUSIC", wizard_records[diplomacy_wizard].portrait * 2 + 41, world_data_space);
    wizard_music_2 = Append_LBX_Entry_To_Space("MUSIC", wizard_records[diplomacy_wizard].portrait * 2 + 42, world_data_space);
    relation_level = (wizard_records[0].relations[diplomacy_wizard] + 100) / 20;
    left_relation_images = Near_Allocate_First(22);
    right_relation_images = Near_Allocate_Next(22);
    diplomacy_background = Load_LBX_Entry_Into_Space("DIPLOMAC", 0, screen_space);
    for (i = 0; i < 11; i++) left_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 2, screen_space);
    for (i = 0; i < 11; i++) right_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 13, screen_space);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Draw_Picture(0, 0, diplomacy_background);
    Draw_Relations_Images();
    Clear_Controls();
    Apply_Palette();
    Draw_Controls_And_Flip();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    Draw_Picture(0, 0, diplomacy_background);
    Draw_Relations_Images();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    if (diplomacy_mode != 1) Play_Diplomacy_Opening_Animation();
    Load_Diplomacy_Pictures();
}

/* Allocates the diplomacy screen's text buffers and loads the diplomacy wizard's MOODWIZ portrait,
   its frame, its DIPLOMAC appearing animation and the Relations images; again after a spell is learned. */
void far Load_Diplomacy_Pictures(void)
{
    int appear_entry, relation_level;  /* relation_level: computed, never used */
    register int i;
    appear_entry = wizard_records[diplomacy_wizard].portrait + 24;
    relation_level = (wizard_records[0].relations[diplomacy_wizard] + 100) / 20;
    message_text = Near_Allocate_First(220);
    message_cache = Near_Allocate_Next(220);
    for (i = 0; i < 7; i++) menu_options[i] = Near_Allocate_Next(100);
    for (i = 0; i < 6; i++) g_C312[i] = Near_Allocate_Next(50);
    g_C31E = Near_Allocate_Next(20);
    war_target_list = Near_Allocate_Next(20);
    ally_list = Near_Allocate_Next(20);
    left_relation_images = Near_Allocate_Next(22);
    right_relation_images = Near_Allocate_Next(22);
    mood_portrait_picture = Load_LBX_Entry_Into_Space("MOODWIZ", wizard_records[diplomacy_wizard].portrait, screen_space);
    portrait_frame_picture = Append_LBX_Entry_To_Space("BACKGRND", 18, screen_space);
    portrait_appear_image = Append_LBX_Entry_To_Space("DIPLOMAC", appear_entry, screen_space);
    for (i = 0; i < 11; i++) left_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 2, screen_space);
    for (i = 0; i < 11; i++) right_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 13, screen_space);
}

/* Draws the two images beside the portrait that show the diplomacy wizard's Relations toward the
   human player, -100 to 100 in eleven steps. */
void far Draw_Relations_Images(void)
{
    register int level;
    level = (wizard_records[diplomacy_wizard].relations[0] + 100) / 20;
    Draw_Picture(64, 58, left_relation_images[level]);
    Draw_Picture(233, 58, right_relation_images[level]);
}

/* Plays the diplomacy wizard's five-frame DIPLOMAC opening animation in the portrait frame, three
   ticks a frame, after a six-tick pause; it replaces what screen_space held. */
void far Play_Diplomacy_Opening_Animation(void)
{
    int animation_entry, animation;
    register int frame;
    animation_entry = wizard_records[diplomacy_wizard].portrait + 38;
    animation = Load_LBX_Entry_Into_Space("DIPLOMAC", animation_entry, screen_space);
    portrait_frame_picture = Append_LBX_Entry_To_Space("BACKGRND", 18, screen_space);
    Mark_Time();
    Wait_Ticks_After_Mark(6);
    for (frame = 0; frame < 5; frame++) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Picture(107, 13, animation);  /* each draw shows the next frame */
        Draw_Picture(95, 1, portrait_frame_picture);
        Show_Back_Page();
        Wait_Ticks_After_Mark(3);
    }
}

/* An empty routine: does nothing, and nothing calls it. */
void far FUN_650AD(void)
{
}

/* Sums the production cost of wizard's and fortress_wizard's units on the landmass of
   fortress_wizard's fortress into *wizard_cost and *fortress_wizard_cost; returns 0 if either is the neutral player (5). */
int far Fortress_Landmass_Unit_Costs(int wizard, int fortress_wizard, long * wizard_cost, long * fortress_wizard_cost)
{
    int landmass;
    int plane;
    int i;

    *wizard_cost = 0;
    *fortress_wizard_cost = 0;
    if (fortress_wizard == 5 || wizard == 5) return 0;
    landmass = square_landmass[wizard_fortresses[fortress_wizard].plane][wizard_fortresses[fortress_wizard].y][wizard_fortresses[fortress_wizard].x];
    plane = wizard_fortresses[fortress_wizard].plane;
    *wizard_cost = 0;  /* zeroed again, as the original does */
    *fortress_wizard_cost = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != wizard && unit_list[i].owner != fortress_wizard) continue;
        if (unit_list[i].plane != plane) continue;
        if (square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == landmass) {
            if (unit_list[i].owner == wizard)
                *wizard_cost = *wizard_cost + unit_types[unit_list[i].unit_type].cost;
            else
                *fortress_wizard_cost = *fortress_wizard_cost + unit_types[unit_list[i].unit_type].cost;
        }
    }
    return 1;
}

